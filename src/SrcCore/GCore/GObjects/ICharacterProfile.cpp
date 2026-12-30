#include "ICharacterProfile.h"
#include "ICharacter.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdAssert.h"
#include "GO.h"














#ifndef _XBOX
static const char* pActiveProfilerDesc[ACTIVEPROF_COUNT + 1] =
{
	"Tick", "FixedTick", "CapsuleTick", "Render", 0,
};
#endif

static const char* pProfilerDesc[PROFILER_MAX + 1] =
{
	"WaterCheck", "Drop", "SnapUp", "LedgeCheck", "SlideOff", "Bumping", "Collide", 0,
};
#ifdef _XBOX
static const char* pActiveProfilerDesc[ACTIVEPROF_COUNT + 1] =
{
	"Tick", "FixedTick", "CapsuleTick", "Render", 0,
};
#endif



INSTANCE_IMPLEMENT(IActiveCharacterProfileManager, IEntity) // FUNCTION: SHH 0x10575640 // FUNCTION: SHH 0x10575650 // FUNCTION: SHH 0x10575660 // FUNCTION: SHH 0x10575670 // FUNCTION: SHH 0x10575680 // FUNCTION: SHH360 0x82571c20 // FUNCTION: SHH360 0x82571c30 // FUNCTION: SHH360 0x82571c40 // FUNCTION: SHH360 0x82571c48 // FUNCTION: SHH360 0x82571c58

IActiveCharacterProfileManager::IActiveCharacterProfileManager() // FUNCTION: SHH 0x105756c0 // FUNCTION: SHH360 0x825727e0
{
	managerFlags |= MANAGERFLAG_SINGLETON;
}

void IActiveCharacterProfileManager::Add(TCharacterProfile* pProfiler) // FUNCTION: SHH 0x10575740 // FUNCTION: SHH360 0x82572e40
{
	m_profilers.Add(pProfiler);
}

void IActiveCharacterProfileManager::Remove(TCharacterProfile* pProfiler) // FUNCTION: SHH 0x10575760 // FUNCTION: SHH360 0x82572bf8
{
	for (int i = 0, iEnd = m_profilers.Length(); i < iEnd; ++i)
	{
		if (pProfiler == m_profilers[i])
		{
			m_profilers.Remove(i);
			break;
		}
	}
}
const TArray<TCharacterProfile*>& IActiveCharacterProfileManager::GetActiveProfilers() // FUNCTION: SHH 0x105757d0 // FUNCTION: SHH360 0x82572e70
{
	m_inplayCharacters.Clear();

	for (int i = 0; i < m_profilers.Length(); ++i)
	{
		TCharacterProfile* prof = m_profilers[i];
		ICharacter* targetCharacter = prof->m_pCharacter;
		if (targetCharacter->Ghosted() || targetCharacter->m_sleepData.Asleep())
			continue;

		m_inplayCharacters.Add(prof);
	}

	return m_inplayCharacters;
}
void IActiveCharacterProfileManager::AdvanceFrame() // FUNCTION: SHH 0x10575880 // FUNCTION: SHH360 0x82572498
{
	for (int i = 0, iEnd = m_profilers.Length(); i < iEnd; ++i)
	{
		m_profilers[i]->NextActiveProfilerFrame();
	}
}
TCharacterProfile::TCharacterProfile(ICharacter* pCharacter) // FUNCTION: SHH 0x105758e0 // FUNCTION: SHH360 0x825722d8
{
	m_pCharacter = pCharacter;
	for (int i = 0; i < PROFILER_MAX; ++i)
	{
		ASSERT(pProfilerDesc[i]);
		TProfiler& profiler = m_dProfiler[i];
		profiler.pDesc = pProfilerDesc[i];
		profiler.manualAdvance = true;
	}


	// The assertion checks movement descriptions even for active timers.
	for (int i = 0; i < ACTIVEPROF_COUNT; ++i)
	{
		ASSERT(pProfilerDesc[i]);
		TProfiler& profiler = m_activeCharProfilers[i];
		profiler.pDesc = pActiveProfilerDesc[i];
		profiler.manualAdvance = true;
	}
}



void TCharacterProfile::Init() // FUNCTION: SHH 0x10575ab0 // FUNCTION: SHH360 0x82572f70
{
	static_cast<IActiveCharacterProfileManager*>(IActiveCharacterProfileManager::GetSingleton())->Add(this);
}

TCharacterProfile::~TCharacterProfile() // FUNCTION: SHH 0x10575ad0 // FUNCTION: SHH360 0x82572ce0
{
	if (IActiveCharacterProfileManager::GetSingleton())
		static_cast<IActiveCharacterProfileManager*>(IActiveCharacterProfileManager::GetSingleton())->Remove(this);
}

float TCharacterProfile::GetTotalActiveTime() // FUNCTION: SHH 0x10575b30 // FUNCTION: SHH360 0x82571cc8
{
	float elapsed = 0.0f;
	for (int i = 0; i < ACTIVEPROF_COUNT; ++i)
		elapsed += m_activeCharProfilers[i].GetMicroseconds();
	return elapsed;
}

void TCharacterProfile::NextTick() // FUNCTION: SHH 0x10575b90 // FUNCTION: SHH360 0x82571d30
{
	for (int i = 0; i < PROFILER_MAX; ++i) m_dProfiler[i].Advance();
}

void TCharacterProfile::Begin(TCharacterProfiler idx) { // FUNCTION: SHH 0x10575bd0 // FUNCTION: SHH360 0x82571d80
	ASSERT((Ulong)idx < PROFILER_MAX);
	m_dProfiler[idx].Begin();
}

void TCharacterProfile::End(TCharacterProfiler idx) { // FUNCTION: SHH 0x10575c20 // FUNCTION: SHH360 0x82571df0
	ASSERT((Ulong)idx < PROFILER_MAX);
	m_dProfiler[idx].End(true);
}


void TCharacterProfile::NextActiveProfilerFrame() // FUNCTION: SHH 0x10575c70 // FUNCTION: SHH360 0x82571e60
{
	if (TGO::IsGameFrozen()) return;
	for (int i = 0; i < ACTIVEPROF_COUNT; ++i)
		m_activeCharProfilers[i].Advance();
}
void TCharacterProfile::Begin(EActiveCharacterProfiler type) { // FUNCTION: SHH 0x10575cc0 // FUNCTION: SHH360 0x82571ec0
	ASSERT((Ulong)type < ACTIVEPROF_COUNT);
	if (TGO::IsGameFrozen()) return;
	m_activeCharProfilers[type].Begin();
}

void TCharacterProfile::End(EActiveCharacterProfiler type) { // FUNCTION: SHH 0x10575d20 // FUNCTION: SHH360 0x82571f40
	if (TGO::IsGameFrozen()) return;
	ASSERT((Ulong)type < ACTIVEPROF_COUNT);
	m_activeCharProfilers[type].End(true);
}

// FUNCTION: SHH 0x10576080 ??_GIActiveCharacterProfileManager@@UAEPAXI@Z // FUNCTION: SHH360 0x82572b90
// FUNCTION: SHH 0x10576120 ??0?$TArray@PAUTCharacterProfile@@@@QAE@XZ // FUNCTION: SHH360 0x82572140
// FUNCTION: SHH 0x105761a0 ??1?$TArray@PAUTCharacterProfile@@@@UAE@XZ
// FUNCTION: SHH 0x10576290 ?Clear@?$TArray@PAUTCharacterProfile@@@@QAEXXZ // FUNCTION: SHH360 0x82572548
// FUNCTION: SHH 0x10576310 ?OnHeapSwitch@?$TArray@PAUTCharacterProfile@@@@UAEXXZ
// FUNCTION: SHH 0x10576350 ?OnHeapReset@?$TArray@PAUTCharacterProfile@@@@UAEXXZ
// FUNCTION: SHH 0x10576410 ?Add@?$TArray@PAUTCharacterProfile@@@@QAEHABQAUTCharacterProfile@@@Z // FUNCTION: SHH360 0x82572d60
// FUNCTION: SHH 0x10576570 ?Remove@?$TArray@PAUTCharacterProfile@@@@QAE_NH@Z // FUNCTION: SHH360 0x82572a88
// FUNCTION: SHH 0x105765e0 ??_E?$TArray@PAUTCharacterProfile@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10576620 ?At@?$TArray@PAUTCharacterProfile@@@@QAEAAPAUTCharacterProfile@@H@Z // FUNCTION: SHH360 0x825721a8
// FUNCTION: SHH 0x10576710 ?Erase@?$TArray@PAUTCharacterProfile@@@@QAEXPAPAUTCharacterProfile@@0@Z // FUNCTION: SHH360 0x82572590
// FUNCTION: SHH 0x105767f0 ?Expand@?$TArray@PAUTCharacterProfile@@@@AAEXH@Z // FUNCTION: SHH360 0x82572ae8
// FUNCTION: SHH 0x10576890 ?MoveToNewBuffer@?$TArray@PAUTCharacterProfile@@@@AAEXXZ // FUNCTION: SHH360 0x82572638
// FUNCTION: SHH 0x10576940 ?SetAllocLength@?$TArray@PAUTCharacterProfile@@@@QAEXH@Z // FUNCTION: SHH360 0x825726c8
// FUNCTION: SHH 0x10576af0 ?Allocate@?$TArray@PAUTCharacterProfile@@@@CAPAPAUTCharacterProfile@@H@Z // FUNCTION: SHH360 0x82572230

template TArray<TCharacterProfile*>::TArray();
template TArray<TCharacterProfile*>::~TArray();
template void TArray<TCharacterProfile*>::Clear();
template void TArray<TCharacterProfile*>::OnHeapSwitch();
template void TArray<TCharacterProfile*>::OnHeapReset();
template int TArray<TCharacterProfile*>::Add(TCharacterProfile* const&);
template bool TArray<TCharacterProfile*>::Remove(int);
template TCharacterProfile*& TArray<TCharacterProfile*>::At(int);
template void TArray<TCharacterProfile*>::Erase(TCharacterProfile**, TCharacterProfile**);
template void TArray<TCharacterProfile*>::Expand(int);
template void TArray<TCharacterProfile*>::MoveToNewBuffer();
template void TArray<TCharacterProfile*>::SetAllocLength(int);
template TCharacterProfile** TArray<TCharacterProfile*>::Allocate(int);

// FUNCTION: SHH 0x10576b40 ?CreateInstance@?$TScriptDefTemplate@UIActiveCharacterProfileManager@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82572018
template IInstance* TScriptDefTemplate<IActiveCharacterProfileManager>::CreateInstance();
// FUNCTION: SHH 0x10576cc0 ?GetTypeInfo@?$TScriptDefTemplate@UIActiveCharacterProfileManager@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82572410
template TTypeInfoPrim TScriptDefTemplate<IActiveCharacterProfileManager>::GetTypeInfo();
// FUNCTION: SHH 0x10576cf0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIActiveCharacterProfileManager@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82572990
template IInstance* TScriptDefTemplate<IActiveCharacterProfileManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x10576e90 ??_G?$TScriptDefTemplate@UIActiveCharacterProfileManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825720f0

// FUNCTION: SHH360 0x82571be0 ??0TProfiler@@QAA@PBD_N@Z
// FUNCTION: SHH360 0x82571c18 ??1?$TScriptDefTemplate@UIActiveCharacterProfileManager@@@@UAA@XZ
// FUNCTION: SHH360 0x82571c88 ??_FTProfiler@@QAAXXZ
// FUNCTION: SHH360 0x82571fc0 ??0?$TScriptDefTemplate@UIActiveCharacterProfileManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82572008 ?GetRTTIName@IActiveCharacterProfileManager@@SAPBDXZ
// FUNCTION: SHH360 0x82572198 ?IsPtrType@?$type_utils@PAUTCharacterProfile@@@@SA_NXZ
// FUNCTION: SHH360 0x825721a0 ?IsInGlobalHeap@?$type_utils@PAUTCharacterProfile@@@@SA_NPBUTCharacterProfile@@@Z
// FUNCTION: SHH360 0x82572258 ??$UninitializedCopyOpt@PAPAUTCharacterProfile@@PAPAU1@@detail@opt@@YAXPAPAUTCharacterProfile@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82572280 ??$MoveOpt@PAUTCharacterProfile@@@detail@opt@@YAXPAPAUTCharacterProfile@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825722a0 ?GetRTTI@IActiveCharacterProfileManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82572448 ??A?$TArray@PAUTCharacterProfile@@@@QAAAAPAUTCharacterProfile@@H@Z
// FUNCTION: SHH360 0x82572450 ??$UninitializedCopy@PAPAUTCharacterProfile@@PAPAU1@@opt@@YAXPAPAUTCharacterProfile@@00@Z
// FUNCTION: SHH360 0x82572478 ??$Move@PAPAUTCharacterProfile@@PAPAU1@@opt@@YAXPAPAUTCharacterProfile@@00@Z

// FUNCTION: SHH360 0x831913e0 static ??__E__s_IActiveCharacterProfileManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832dec70 static ??__F__s_IActiveCharacterProfileManagerScriptDef@@YAXXZ
