// gate -- the byte gate. From a clean rebuild of every unit into a fresh build\gate, splice the expected bytes of
// every claimed function ("// FUNCTION:" markers, the "static <name>" ones included; stubs are never spliced) into a
// copy of the retail DLL, and compare the copy's SHA-256 with the contract (config/target.tsv). Prints "GATE OK" or
// "GATE RED" with the functions that made it red. Refuses a dirty tree unless --allow-dirty (then the result is
// never "banked").
//   gate [--allow-dirty]
#include "unitrun.h"

#include <stdlib.h>
#include <string.h>

typedef struct {
    uint32_t va, len;
    const char *unit;
    char *name;
    bool pending;
} Spliced;

int main(int argc, char **argv)
{
    set_tool_name("gate");
    bool allow_dirty = false;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--allow-dirty")) allow_dirty = true;
        else { fprintf(stderr, "usage: gate [--allow-dirty]\n"); return 2; }
    }
    Project p;
    project_load(&p);
    p.lock_orig_root = true; // the authority compiles at the original paths themselves
    char *cmd = xsprintf("git -C \"%s\" status --porcelain -- src include config tools", p.root);
    int code;
    char *st = run_capture(cmd, NULL, &code);
    free(cmd);
    bool dirty = code != 0 || *trim(st);
    if (dirty && !allow_dirty) {
        printf("GATE REFUSED: the tree is dirty (commit first):\n%s\n", st);
        return 1;
    }
    free(st);
    PeImage pe;
    MapFile map;
    project_load_retail(&p, &pe, &map); // verifies the retail DLL and map against the contract
    uint8_t *img = xmalloc(pe.size);
    memcpy(img, pe.data, pe.size);
    char *bdir = project_path(&p, "build\\gate");
    if (dir_exists(bdir)) remove_tree(bdir);
    make_dirs(bdir);
    RunContext c;
    runctx_init(&c, &p, &pe, &map, bdir);
    StrVec all_units = {0}, units = {0};
    project_units(&p, &all_units);
    size_t skipped_unclaimed = 0;
    if (p.is_ppc) {
        // On a dual-platform tree (X360), gate every unit that owns at least one FUNCTION claim (in its .cpp or a header).
        StrMap hdr_claimed_objs = {0};
        for (size_t i = 0; i < c.header_anns.len; i++) {
            const Annotation *a = &c.header_anns.data[i];
            if (a->kind != ANN_FUNCTION) continue;
            const MapSym *ms = map_func_at(&map, a->va);
            if (!ms) {
                int64_t fi = a->static_name ? map_floor(&map, a->va) : map_find_va(&map, a->va);
                if (fi >= 0) ms = &map.sym[fi];
            }
            if (ms) {
                char *lo = xstrdup(ms->owner);
                for (char *q = lo; *q; q++) if (*q >= 'A' && *q <= 'Z') *q = (char)(*q + 32);
                strmap_put(&hdr_claimed_objs, lo, 1);
                free(lo);
            }
        }
        for (size_t i = 0; i < all_units.len; i++) {
            char *obj = unit_obj_name(all_units.data[i]);
            char *lo = xstrdup(obj);
            for (char *q = lo; *q; q++) if (*q >= 'A' && *q <= 'Z') *q = (char)(*q + 32);
            bool has = strmap_get(&hdr_claimed_objs, lo, NULL);
            free(lo);
            free(obj);
            if (!has) {
                AnnVec ua = {0};
                char *abs = project_path(&p, all_units.data[i]);
                annotations_scan(&p, abs, &ua);
                free(abs);
                for (size_t k = 0; k < ua.len; k++)
                    if (ua.data[k].kind == ANN_FUNCTION) { has = true; break; }
                for (size_t k = 0; k < ua.len; k++) { free(ua.data[k].file); free(ua.data[k].signature); free(ua.data[k].pending); free(ua.data[k].static_name); }
                VEC_FREE(ua);
            }
            if (has) VEC_PUSH(units, all_units.data[i]);
            else skipped_unclaimed++;
        }
        strmap_free(&hdr_claimed_objs);
    } else {
        units = all_units;
    }
    VEC(Spliced) sp = {0};
    StrMap seen = {0};
    int red = 0, pending = 0;
    uint64_t bytes = 0;
    static UnitRun runs[UNIT_WINDOW];
    for (size_t i = 0; i < units.len; i++) {
        if (i % UNIT_WINDOW == 0) unit_run_window(&c, &units, i, runs);
        UnitRun u = runs[i % UNIT_WINDOW];
        if (u.compile_code) { printf("RED compile error: %s (log %s)\n", u.unit, u.log_path); red++; }
        for (size_t k = 0; k < u.funcs.len; k++) {
            UnitFunc *f = &u.funcs.data[k];
            if (f->ann.kind != ANN_FUNCTION) continue;
            char key[16];
            snprintf(key, sizeof(key), "%08x", f->ann.va);
            if (strmap_get(&seen, key, NULL)) { printf("RED 0x%08x claimed twice (%s)\n", f->ann.va, u.unit); red++; continue; }
            strmap_put(&seen, key, 1);
            if (!f->res.expected) {
                printf("RED 0x%08x %s: %s (%s:%d)\n", f->ann.va, f->res.name ? f->res.name : "?", f->res.note,
                       f->ann.file, f->ann.line);
                red++;
                continue;
            }
            if (f->res.status != CMP_MATCH) {
                // Referent and extent checks belong to the gate too: equal bytes with a wrong referent are red.
                printf("RED 0x%08x %s: %s (%s:%d)\n", f->ann.va, f->res.name, *f->res.note ? f->res.note : "bytes differ",
                       f->ann.file, f->ann.line);
                red++;
            }
            int64_t off = pe_va_to_off(&pe, f->ann.va);
            memcpy(img + off, f->res.expected, f->res.len);
            Spliced s = {f->ann.va, f->res.len, NULL, xstrdup(f->res.name), f->ann.pending != NULL};
            s.unit = xstrdup(u.unit);
            VEC_PUSH(sp, s);
            bytes += f->res.len;
            pending += s.pending;
        }
        unit_run_free(&u);
    }
    char *h = sha256_hex(img, pe.size);
    bool hash_ok = !strcmp(h, p.binary_sha256);
    if (!hash_ok)
        for (size_t i = 0; i < sp.len; i++) {
            int64_t off = pe_va_to_off(&pe, sp.data[i].va);
            if (memcmp(img + off, pe.data + off, sp.data[i].len)) {
                uint32_t k = 0;
                while (img[off + k] == pe.data[off + k]) k++;
                printf("RED 0x%08x %s (%s): first differing byte at +0x%x\n", sp.data[i].va, sp.data[i].name,
                       sp.data[i].unit, k);
            }
        }
    // Coverage: of the game's own functions (objects linked directly), by map extent.
    uint64_t game_bytes = 0;
    size_t game_funcs = 0;
    for (size_t i = 0; i < map.nsym; i++)
        if (map.sym[i].is_func && map_owner_is_game(map.sym[i].owner) && pe_is_code(&pe, map.sym[i].va) &&
            (i == 0 || map.sym[i - 1].va != map.sym[i].va)) {
            game_bytes += map_func_extent(&map, &pe, i);
            game_funcs++;
        }
    if (red || !hash_ok) {
        printf("GATE RED: %d problem(s); image sha256 %s\n", red + !hash_ok, h);
        return 1;
    }
    printf("%sGATE OK: %zu functions from source (%d of them MATCH-PENDING), %llu bytes; game code %zu functions, "
           "%llu bytes (%.3f%% of bytes)%s\n",
           dirty ? "DIRTY TREE, NOT BANKED: " : "", sp.len, pending, (unsigned long long)bytes, game_funcs,
           (unsigned long long)game_bytes, game_bytes ? 100.0 * (double)bytes / (double)game_bytes : 0.0,
           skipped_unclaimed ? " (unclaimed/PC-only units skipped)" : "");
    return dirty ? 1 : 0;
}
