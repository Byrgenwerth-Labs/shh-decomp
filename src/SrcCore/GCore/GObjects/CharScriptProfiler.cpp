// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\StdHash.h>
#endif
#include "CharScriptProfiler.h"
#include "StdDynArray.hpp"
#include "StdTimer.h"
#include "StdAssert.h"

enum { INVALID_HASHID = -1 };









TCharScriptProfiler::TCharScriptProfiler() : m_entryIDHash(101) // FUNCTION: SHH 0x10593040 // FUNCTION: SHH360 0x82584f10
{
}



TCharScriptProfiler::~TCharScriptProfiler() // FUNCTION: SHH 0x105930a0 // FUNCTION: SHH360 0x82584f88
{
	ClearAndDelete(m_profilers);
}



int TCharScriptProfiler::BeginProfiler(const char* name) // FUNCTION: SHH 0x10593130 // FUNCTION: SHH360 0x82585140
{



	int id = Find(name, true);
	ASSERT(id != INVALID_HASHID);
	m_profilers[id]->Begin();

	return id;
}




void TCharScriptProfiler::EndProfiler(const char* name) // FUNCTION: SHH 0x105931a0 // FUNCTION: SHH360 0x825851b8
{



	int id = Find(name, false);
	if (id != INVALID_HASHID)
		m_profilers[id]->End(true);
}




void TCharScriptProfiler::EndProfiler(int idx) // FUNCTION: SHH 0x105931f0 // FUNCTION: SHH360 0x82584d48
{



	m_profilers[idx]->End(true);
}




int TCharScriptProfiler::Find(const char* key, bool insertIfNotFound) // FUNCTION: SHH 0x10593220 // FUNCTION: SHH360 0x82585078
{
	int id = INVALID_HASHID;
	if (!m_entryIDHash.Find(id, reinterpret_cast<unsigned int>(key)) && insertIfNotFound)
	{
		TProfiler* pProfiler = new TProfiler(key, false);
		id = m_profilers.Add(pProfiler);
		m_entryIDHash.Insert(reinterpret_cast<unsigned int>(key), id);
	}
	return id;
}


// FUNCTION: SHH 0x105933c0 ??0?$THash@H@@QAE@I@Z // FUNCTION: SHH360 0x82584b28
// FUNCTION: SHH 0x10593490 ?Insert@?$THash@H@@QAE_NIH@Z // FUNCTION: SHH360 0x82584b80
// FUNCTION: SHH 0x10593520 ?Find@?$THash@H@@QAE_NAAHI@Z // FUNCTION: SHH360 0x82584fe8
// FUNCTION: SHH 0x10593680 ??Eiterator@?$THash@H@@QAE?AU01@H@Z // FUNCTION: SHH360 0x82584c30
// FUNCTION: SHH 0x105937c0 ?SetDivisor@?$THash@H@@QAEXI@Z // FUNCTION: SHH360 0x82584920
// FUNCTION: SHH 0x105939a0 ?FindItem@?$THash@H@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x82584e88
// FUNCTION: SHH 0x10593a60 ?AllocNode@?$THash@H@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x82584a48
template THash<int>::THash(unsigned int);
template bool THash<int>::Insert(unsigned int, int);
template bool THash<int>::Find(int&, unsigned int);
template THash<int>::iterator THash<int>::iterator::operator++(int);
template void THash<int>::SetDivisor(unsigned int);
template THash<int>::iterator THash<int>::FindItem(unsigned int) const;
template THash<int>::THashNode* THash<int>::AllocNode();

// FUNCTION: SHH 0x10593440 ??1?$THash@H@@QAE@XZ // FUNCTION: SHH360 0x82584e00
// FUNCTION: SHH 0x105935b0 ??0?$TArray@PAUTProfiler@@@@QAE@XZ
// FUNCTION: SHH 0x10593630 ??0iterator@?$THash@H@@QAE@PBU1@@Z // FUNCTION: SHH360 0x82584d78
// FUNCTION: SHH 0x105936f0 ??Eiterator@?$THash@H@@QAEAAU01@XZ // FUNCTION: SHH360 0x82584890
// FUNCTION: SHH 0x10593ae0 ?Clear@?$THash@H@@QAEXXZ // FUNCTION: SHH360 0x82584c80
// FUNCTION: SHH 0x10593b80 ?FreeNode@?$THash@H@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x82584aa0

template THash<int>::~THash();
template TArray<TProfiler*>::TArray();
template THash<int>::iterator::iterator(THash<int> const*);
template THash<int>::iterator& THash<int>::iterator::operator++();
template void THash<int>::Clear();
template void THash<int>::FreeNode(THash<int>::THashNode*);

// FUNCTION: SHH360 0x82584830 ?second@iterator@?$THash@H@@QBAAAHXZ
// FUNCTION: SHH360 0x82584840 ??9iterator@?$THash@H@@QBA_NU01@@Z
// FUNCTION: SHH360 0x82584870 ??0iterator@?$THash@H@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82584a90 ??0iterator@?$THash@H@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x82584dc0 ?Purge@?$THash@H@@QAAXXZ
// FUNCTION: SHH360 0x82584e40 ?end@?$THash@H@@QBA?AUiterator@1@XZ
