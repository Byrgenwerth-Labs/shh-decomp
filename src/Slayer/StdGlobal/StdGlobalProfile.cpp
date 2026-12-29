// flags: /O2 /Ob2
#include "StdGlobalProfile.h"
#include "../Standard/StdDynArray.hpp"
#include "../Standard/StdSimple.h"
#ifndef _XBOX
#include <intrin.h>
#endif
#include <string.h>

struct TImpProfile : public TDebugProfile
{
	enum { CASE_COUNT = 16 };
	struct TTimer
	{
		const char* pData;
		bool enabled;
		bool isTiming;
		unsigned int count;
		unsigned int cycles;
		int saveTime;
		int disableCount;
		int _case[CASE_COUNT];
	};
	TTimer dummy;
	TArray<TTimer> dTimer;
	TTimer* pActive;

	TImpProfile();
	virtual void Enable(const char* pName);
	virtual void Disable(const char* pName);
	virtual void Case(const char* pName, int x);
	virtual void Begin(const char* pName);
	virtual void End(const char* pName, int abortCount);
	virtual void Summary(const char* pName);
	virtual void Close();
private:
	TTimer* Find(const char* pName, bool create);
};

TImpProfile::TImpProfile() // FUNCTION: SHH 0x10f10fd0 // FUNCTION: SHH360 0x82a16c50
{
	pActive = &dummy; dummy.pData = 0; }
void TImpProfile::Enable(const char* pName) // FUNCTION: SHH 0x10f11980 // FUNCTION: SHH360 0x82a17878
{
	TTimer* pTimer = Find(pName, true);
	pTimer->enabled = true;
}

void TImpProfile::Disable(const char* pName) // FUNCTION: SHH 0x10f119a0 // FUNCTION: SHH360 0x82a178a8
{
	TTimer* pTimer = Find(pName, true);
	++pTimer->disableCount;
	pTimer->enabled = false;
}

void TImpProfile::Case(const char* pName, int x) // FUNCTION: SHH 0x10f119c0 // FUNCTION: SHH360 0x82a178e0
{
	ASSERTMSG(x >= 0 && x < CASE_COUNT, TString("Can only track %d unique cases (you passed in %d)", CASE_COUNT, x));

	TTimer* pTimer = Find(pName, true);
	if (pTimer->enabled)
		++pTimer->_case[x];

}

void TImpProfile::Begin(const char* pName) // FUNCTION: SHH 0x10f11ae0 // ORIGINAL-ASM: original PC inline __asm rdtsc into zero-init local (checked __rdtsc() under /O2 /Ob2: eliminates t=0 and stores eax directly; retail keeps dead mov [esp+4],0 + rdtsc + stack store/reload; X360 skips lines 76-88 and stores literal 0); needs owner ruling on counting ORIGINAL-ASM functions // STUB: SHH360 0x82a179b0
{
	TTimer* pTimer = Find(pName, true);
	int t = 0;
#ifndef _XBOX
	__asm {
		rdtsc
		mov t, eax
	}
#endif
	pTimer->saveTime = t;
	pTimer->isTiming = true;




















}

void TImpProfile::End(const char* pName, int abortCount) // FUNCTION: SHH 0x10f11b20 // ORIGINAL-ASM: original PC inline __asm rdtsc into zero-init local (checked __rdtsc() under /O2 /Ob2: eliminates t=0 and stack round-trip; retail keeps dead mov [esp+18h],0 + rdtsc + stack store/reload; X360 skips lines 108-119 and accumulates 0 - saveTime); needs owner ruling on counting ORIGINAL-ASM functions // STUB: SHH360 0x82a17a08
{
	TTimer* pTimer = Find(pName, true);
	if (pTimer->enabled)
	{
		int t = 0;
#ifndef _XBOX
		__asm {
			rdtsc
			mov t, eax
		}
#endif
		pTimer->cycles += t - pTimer->saveTime;
		if (++pTimer->count == static_cast<unsigned int>(abortCount))
		{
			Close();
			Abort(TErrorString("Timer %s called abort!", pName));
		}
	}


















}

void TImpProfile::Summary(const char* pName) // FUNCTION: SHH 0x10f11c00 // FUNCTION: SHH360 0x82a17ac0
{
	TTimer* pTimer = Find(pName, false);
	if (pTimer->count)
	{
		IStandard->base.pLog(TString("	%6d [%7d avg_cyc] [%4d disabled/enabled] : %s", pTimer->count,
			pTimer->cycles / pTimer->count, pTimer->disableCount, pTimer->pData).GetBufPtr());
		for (int i = 0; i < CASE_COUNT; ++i)
			if (pTimer->_case[i])
				IStandard->base.pLog(TString("		[case %d] %d count", i, pTimer->_case[i]).GetBufPtr());
	}


}

void TImpProfile::Close() // FUNCTION: SHH 0x10f11280 // FUNCTION: SHH360 0x82a16f30
{
	if (dTimer.Length() != 0)
	{
	IStandard->base.pLog(TString("==> Logging all timers").GetBufPtr());

	for (int i = 0; i < dTimer.Length() - 1; ++i)
		for (int j = i + 1; j < dTimer.Length(); ++j)
			if (StrCmp(dTimer[i].pData, dTimer[j].pData) > 0)
			{
				TTimer tmp = dTimer[i];
				dTimer[i] = dTimer[j];
				dTimer[j] = tmp;
			}

	for (int i = 0; i < dTimer.Length(); ++i)
		Summary(dTimer[i].pData);
	}




}



TImpProfile::TTimer* TImpProfile::Find(const char* pName, bool create) // FUNCTION: SHH 0x10f11820 // STUB: SHH360 0x82a17680
{
	for (int i = 0; i < dTimer.Length(); ++i)
		if (strcmp(dTimer[i].pData, pName) == 0)
			return &dTimer[i];

	if (!create)
		Abort(TErrorString("Couldn't find timer '%s'", pName));

	TTimer timer;
	timer.pData = pName;
	timer.enabled = true;
	timer.isTiming = false;
	timer.count = 0;
	timer.cycles = 0;
	timer.disableCount = 0;
	MemSet(timer._case, 0, sizeof(timer._case));
	return &dTimer.At(dTimer.Add(timer));







}



TDebugProfile* TDebugProfile::Init() // FUNCTION: SHH 0x10f114b0 // FUNCTION: SHH360 0x82a17348
{
	return new TImpProfile;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f10e00 ??0TDebugProfile@@QAE@XZ // FUNCTION: SHH360 0x82a16a60
// FUNCTION: SHH 0x10f10fa0 ??_G?$TArray@UTTimer@TImpProfile@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a16c00
// FUNCTION: SHH 0x10f10e10 ??0?$TArray@UTTimer@TImpProfile@@@@QAE@XZ // FUNCTION: SHH360 0x82a16a70
// FUNCTION: SHH 0x10f10e40 ?OnHeapSwitch@?$TArray@UTTimer@TImpProfile@@@@UAEXXZ // FUNCTION: SHH360 0x82a16ac8
// FUNCTION: SHH 0x10f10e60 ?Length@?$TArray@UTTimer@TImpProfile@@@@QBEHXZ // FUNCTION: SHH360 0x82a16ae8
// FUNCTION: SHH 0x10f10e70 ?Begin@?$TArray@UTTimer@TImpProfile@@@@QAEPAUTTimer@TImpProfile@@XZ // FUNCTION: SHH360 0x82a16af0
// FUNCTION: SHH 0x10f10e80 ?End@?$TArray@UTTimer@TImpProfile@@@@QAEPAUTTimer@TImpProfile@@XZ // FUNCTION: SHH360 0x82a16af8
// FUNCTION: SHH 0x10f10e90 ??$DestroyOpt@PAUTTimer@TImpProfile@@@detail@opt@@YAXPAUTTimer@TImpProfile@@0U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82a16b10
// FUNCTION: SHH 0x10f10ea0 ??$Destroy@PAUTTimer@TImpProfile@@@opt@@YAXPAUTTimer@TImpProfile@@0@Z // FUNCTION: SHH360 0x82a16b18
// FUNCTION: SHH 0x10f10eb0 ??1?$TArray@UTTimer@TImpProfile@@@@UAE@XZ // FUNCTION: SHH360 0x82a16b20
// FUNCTION: SHH 0x10f10f50 ?OnHeapReset@?$TArray@UTTimer@TImpProfile@@@@UAEXXZ // FUNCTION: SHH360 0x82a16b98
// FUNCTION: SHH 0x10f11020 ?IsPtrType@?$type_utils@UTTimer@TImpProfile@@@@SA_NXZ // FUNCTION: SHH360 0x82a16cd0
// FUNCTION: SHH 0x10f11030 ?IsInGlobalHeap@?$type_utils@UTTimer@TImpProfile@@@@SA_NABUTTimer@TImpProfile@@@Z // FUNCTION: SHH360 0x82a16cd8
// FUNCTION: SHH 0x10f11040 ?At@?$TArray@UTTimer@TImpProfile@@@@QAEAAUTTimer@TImpProfile@@H@Z // FUNCTION: SHH360 0x82a16ce0
// FUNCTION: SHH 0x10f11100 ?Allocate@?$TArray@UTTimer@TImpProfile@@@@CAPAUTTimer@TImpProfile@@H@Z // FUNCTION: SHH360 0x82a16d68
// FUNCTION: SHH 0x10f11130 ??$placement_new@UTTimer@TImpProfile@@U12@@@YAPAUTTimer@TImpProfile@@PAXABU01@@Z // FUNCTION: SHH360 0x82a16d90
// FUNCTION: SHH 0x10f11160 ??A?$TArray@UTTimer@TImpProfile@@@@QAEAAUTTimer@TImpProfile@@H@Z // FUNCTION: SHH360 0x82a16de8
// FUNCTION: SHH 0x10f11170 ?Erase@?$TArray@UTTimer@TImpProfile@@@@QAEXPAUTTimer@TImpProfile@@0@Z // FUNCTION: SHH360 0x82a16df0
// FUNCTION: SHH 0x10f11200 ??$UninitializedCopyOpt@PAUTTimer@TImpProfile@@PAU12@@detail@opt@@YAXPAUTTimer@TImpProfile@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82a16e90
// FUNCTION: SHH 0x10f11240 ??$MoveOpt@PAUTTimer@TImpProfile@@PAU12@@detail@opt@@YAXPAUTTimer@TImpProfile@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82a16ee0
// FUNCTION: SHH 0x10f11450 ??$UninitializedCopy@PAUTTimer@TImpProfile@@PAU12@@opt@@YAXPAUTTimer@TImpProfile@@00@Z // FUNCTION: SHH360 0x82a172a8
// FUNCTION: SHH 0x10f11480 ??$Move@PAUTTimer@TImpProfile@@PAU12@@opt@@YAXPAUTTimer@TImpProfile@@00@Z // FUNCTION: SHH360 0x82a172f8
// FUNCTION: SHH 0x10f11570 ?MoveToNewBuffer@?$TArray@UTTimer@TImpProfile@@@@AAEXXZ // FUNCTION: SHH360 0x82a173a0
// FUNCTION: SHH 0x10f115e0 ?SetAllocLength@?$TArray@UTTimer@TImpProfile@@@@QAEXH@Z // FUNCTION: SHH360 0x82a17420
// FUNCTION: SHH 0x10f116d0 ?Expand@?$TArray@UTTimer@TImpProfile@@@@AAEXH@Z // FUNCTION: SHH360 0x82a17510
// FUNCTION: SHH 0x10f11740 ?Add@?$TArray@UTTimer@TImpProfile@@@@QAEHABUTTimer@TImpProfile@@@Z // FUNCTION: SHH360 0x82a175b8

