// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\StdHash.h>
#include <Slayer\standard\StdRTTI.h>
#include <Slayer\standard\StdHashString.h>
#else
#include "StdHashString.h"
#include "Slayer/standard/StdRTTI.h"
#endif
// include: c:\slayer\PC
#include "InstanceManager.h"
#include "TInstancePropertyTemplate.h"
#include "../../../SrcSilentHill/GGame_SilentHill/SHV_Platform.h"
#include "StdHash.h"
#include "TProperty.h"
#include "StdContainerManager.h"
#include "StdDynArray.hpp"
#include "InstanceProperties.h"
#include "../../GMesh/GMMeshSpec.h"
#include "../IInstancePtr.hpp"
#include "IInstance.h"
#include "StdSequenceOptimizers.hpp"
#include "StdSimple.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../GCoreTimers.h"
#include "TCine_EventsDef.h"
struct TProperty;
struct TGMMeshSpec;
struct TTypeInfoPrim;
struct TProperty_FlagBit;
struct IInstance;
#include "StdFile.h"
#include "IObject.h"
// include: c:\slayer\PC\Slayer\standard
TScriptDef* TInstanceManager::sm_pScriptDefRoot = 0;
TScriptDef* TInstanceManager::sm_pScriptDefLast = 0;
THashString<TProperty*, 1513>* TInstanceManager::sm_property = 0;
THash<TScriptDef*>* TInstanceManager::sm_scriptDefLookup = 0;
THashString<TScriptDef*, 237>* TInstanceManager::sm_scriptDefStringLookup = 0;
TArray<TScriptDef*>* TInstanceManager::sm_dAllScriptDef = 0;
TScriptDef* TScriptDef::sm_pScriptDefProp = 0;
int TScriptDef::sm_nPropertyCount = 0;
TProperty* TScriptDef::sm_pPropertyFirst = 0;
TScriptDef* TInstanceManager::GetScriptDefRoot() { // FUNCTION: SHH 0x10310ae0 // FUNCTION: SHH360 0x823d7cf0
	return sm_pScriptDefRoot;
}
void TInstanceManager::AddScriptDef(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10310af0 // FUNCTION: SHH360 0x823d7d00
{
	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefLast->m_pScriptDefNextSibling = pScriptDef;
		sm_pScriptDefLast = pScriptDef;
	}
	else
	{
		sm_pScriptDefRoot = pScriptDef;
		sm_pScriptDefLast = pScriptDef;
	}
}
IInstance* TInstanceManager::DuplicateInstance(IInstance* pInstance) { // FUNCTION: SHH 0x10310b30 // Awaiting byte verification of the local scopes. // FUNCTION: SHH360 0x823e78b0
	IInstance* pDuplicate = CreateInstance(pInstance->GetTypeInfo());
	if (pDuplicate)
	{
		int nSize;
		unsigned char* data = GetInstanceData(pInstance, nSize);
		if (data)
			SetInstanceData(pDuplicate, data, nSize);
	}
	return pDuplicate;
}

unsigned char* TInstanceManager::GetInstanceData(IInstance* pInstance, int& nSize) // FUNCTION: SHH 0x10310b90 // FUNCTION: SHH360 0x823d7d38
{


	unsigned char* pReturn = 0;
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);

	if (!StdFile::GetError(fileHandle))
	{
		TArchiveWriteFile aArchive(fileHandle, false);
		pInstance->Serialize(aArchive);

		nSize = StdFile::Length(fileHandle);

		StdFile::MemoryFileGetData(fileHandle, pReturn, (unsigned int&)nSize);
		StdFile::MemoryFileClose(fileHandle);
	}
	return pReturn;
}

bool TInstanceManager::SetInstanceData(IInstance* pInstance, unsigned char* pData, int nSize) // FUNCTION: SHH 0x10310c60 // FUNCTION: SHH360 0x823d7df0
{


	bool bSuccess = false;
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, pData, nSize);

	if (!StdFile::GetError(fileHandle))
	{
		TArchiveReadFile aArchive(fileHandle, false);
#ifdef _XBOX
		aArchive.SetRequiresEndianSwap(true);
#endif
		pInstance->Serialize(aArchive);

		bSuccess = true;
		StdFile::MemoryFileClose(fileHandle);
	}
	return bSuccess;
}

unsigned char* TInstanceManager::GetInstanceDataForTransmission(IInstance* pInstance, int& nSize) // FUNCTION: SHH 0x10310d10 // FUNCTION: SHH360 0x823d7e90
{


	unsigned char* pReturn = 0;
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);

	if (!StdFile::GetError(fileHandle))
	{
		TArchiveWriteFile aArchive(fileHandle, false);
		aArchive << pInstance;

		nSize = StdFile::Length(fileHandle);

		StdFile::MemoryFileGetData(fileHandle, pReturn, (unsigned int&)nSize);
		StdFile::MemoryFileClose(fileHandle);
	}
	return pReturn;
}

IInstance* TInstanceManager::CreateInstanceFromTransmissionData(unsigned char* pData, int nSize) // FUNCTION: SHH 0x10310de0 // FUNCTION: SHH360 0x823d7f38
{


	IInstance* pNewInst = 0;
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, pData, nSize);

	if (!StdFile::GetError(fileHandle))
	{

		TArchiveReadFile aArchive(fileHandle, false);
#ifdef _XBOX
		aArchive.SetRequiresEndianSwap(true);
#endif

		aArchive << pNewInst;
		StdFile::MemoryFileClose(fileHandle);
	}
	return pNewInst;
}


IInstance* TInstanceManager::CreateInstance(const char* pszScript) // FUNCTION: SHH 0x10310e90 // FUNCTION: SHH360 0x823e9650
{

	IInstance* pInstance = 0;
	TScriptDef* pScriptDef = FindScriptDef(pszScript);

	if (pScriptDef)
		pInstance = pScriptDef->CreateInstance();
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to create IInstance - unknown type: %s", pszScript));
	}

	return pInstance;
}

IInstance* TInstanceManager::CreateInstance(TTypeInfoPrim nRuntimeID) // FUNCTION: SHH 0x10310f90 // FUNCTION: SHH360 0x823e6440
{

	IInstance* pInstance = 0;
	TScriptDef* pScriptDef = FindScriptDef(nRuntimeID);

	if (pScriptDef)
	{
		pInstance = pScriptDef->CreateInstance();
	}
	else if (nRuntimeID != TTypeInfoPrim())
	{
		Warning(WARNING_Programming, TString("Unable to create IInstance - unknown runtime ID: %d", nRuntimeID));
	}


	return pInstance;
}


IInstance* TInstanceManager::CreateInstance(TScriptDef* pDef) // FUNCTION: SHH 0x103110d0 // FUNCTION: SHH360 0x823d7fb8
{
	if (pDef)
		return pDef->CreateInstance();
	else
	{
		if (pDef->GetTypeInfo() != TTypeInfoPrim())
		{
			Warning(WARNING_Programming, TString("Unable to create IInstance - unknown runtime ID: %d", pDef->GetTypeInfo()));
		}
	}

	return 0;
}


static bool S_GatherAll(TScriptDef* pDef, int depth, void* pAppData) // FUNCTION: SHH 0x10311350 static S_GatherAll // FUNCTION: SHH360 0x823e4158 static S_GatherAll
{
	TArray<TScriptDef*>& dAll = *(TArray<TScriptDef*>*)pAppData;
	dAll.Add(pDef);
	return true;
}

TScriptDef* TInstanceManager::FindScriptDef(const char* pszScript) // FUNCTION: SHH 0x10311210 // FUNCTION: SHH360 0x823e81f0
{
	if (!sm_scriptDefStringLookup)
	{
		TArray<TScriptDef*> dAll;
		TScriptDef::ForEachScriptDef(S_GatherAll, &dAll, 0, 0);

		sm_scriptDefStringLookup = new THashString<TScriptDef*, 237>(false, dAll.Length());
		for (int i = 0; i < dAll.Length(); ++i)

			sm_scriptDefStringLookup->Insert(dAll[i]->m_szScript, dAll[i]);

	}

	return sm_scriptDefStringLookup->Find(pszScript);
}


TScriptDef* TInstanceManager::FindEstimatedScriptDef(const char* pszScript, const TArray<TTypeInfoPrim>& dTypes) // FUNCTION: SHH 0x10311370 // FUNCTION: SHH360 0x823d80b8
{
	TScriptDef* pBestDef = 0;
	int bestScore = 0;
	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefRoot->FindEstimatedScriptDef(pszScript, &bestScore, &pBestDef, dTypes);
	}
	return pBestDef;
}


void TInstanceManager::BuildScriptDefLookup() // FUNCTION: SHH 0x103113c0 // Awaiting comparison of allocation and unwind code. // FUNCTION: SHH360 0x823e0de0
{
	if (!sm_scriptDefLookup)
	{
		sm_scriptDefLookup = new THash<TScriptDef*>(1009);
		if (sm_pScriptDefRoot)
		{
			for (TScriptDef* pDef = sm_pScriptDefRoot; pDef; pDef = pDef->m_pScriptDefNextSibling)
			{
				FillScriptDefLookup(pDef);
			}
		}
	}
}

void TInstanceManager::FillScriptDefLookup(TScriptDef* pDef) // FUNCTION: SHH 0x10311480 // FUNCTION: SHH360 0x823dda88
{
	sm_scriptDefLookup->Insert(reinterpret_cast<unsigned int>(pDef->GetTypeInfo().m_nID), pDef);
	if (pDef->m_pScriptDefChild)
	{
		for (TScriptDef* pChild = pDef->m_pScriptDefChild; pChild; pChild = pChild->m_pScriptDefNextSibling)
		{
			FillScriptDefLookup(pChild);
		}
	}
}
TScriptDef* TInstanceManager::FindScriptDef(TTypeInfoPrim nRuntimeID) // FUNCTION: SHH 0x103114f0 // FUNCTION: SHH360 0x823e4188
{
	if (nRuntimeID != TTypeInfoPrim())
	{

		if (!sm_scriptDefLookup)
			BuildScriptDefLookup();


		TScriptDef* pRetVal = sm_scriptDefLookup->Find(reinterpret_cast<unsigned int>(nRuntimeID.m_nID));

		if (pRetVal)
			return pRetVal;


		ASSERTMSG(pRetVal != NULL, TErrorString("Unable to create IInstance - unknown runtime ID: %d", nRuntimeID));
		return 0;
	}
	return 0;
}

void TInstanceManager::ReassembleScriptDefTree() // FUNCTION: SHH 0x103115e0 // FUNCTION: SHH360 0x823e83d8
{
	for (TScriptDef* pScriptDef = sm_pScriptDefRoot; pScriptDef; pScriptDef = pScriptDef->m_pScriptDefNextSibling)
	{
		if (!pScriptDef->m_pScriptDefParent && pScriptDef->m_szScriptParent[0])
		{
			pScriptDef->m_pScriptDefParent = FindScriptDef(pScriptDef->m_szScriptParent);
			ASSERTMSG(pScriptDef->m_pScriptDefParent, TErrorString("Couldn't find parent '%s' (for class %s)", pScriptDef->m_szScriptParent, pScriptDef->m_szScript));
		}
	}

	TScriptDef* pScriptDefRoot = 0;

	for (TScriptDef* pScriptDef = sm_pScriptDefRoot; pScriptDef; )
	{
		TScriptDef* pScriptDefNext = pScriptDef->m_pScriptDefNextSibling;
		if (pScriptDef->m_pScriptDefParent)
		{
			InsertScriptDef(pScriptDef->m_pScriptDefParent->m_pScriptDefChild, pScriptDef);
		}
		else
		{

			ASSERTMSG(!pScriptDefRoot, TErrorString("There are evidently two scriptdefs that have no parents, thus that may be the 'root'.  Class names are %s and %s", pScriptDefRoot->m_szScript, pScriptDef->m_szScript));
			InsertScriptDef(pScriptDefRoot, pScriptDef);
		}

		pScriptDef = pScriptDefNext;
	}

	sm_pScriptDefRoot = pScriptDefRoot;

	for (sm_pScriptDefLast = sm_pScriptDefRoot; sm_pScriptDefLast; sm_pScriptDefLast = sm_pScriptDefLast->m_pScriptDefNextSibling)
	{
		if (!sm_pScriptDefLast->m_pScriptDefNextSibling)
			break;
	}
}



void TInstanceManager::InsertScriptDef(TScriptDef*& pScriptDefFirst, TScriptDef* pScriptDef) // FUNCTION: SHH 0x10311800 // FUNCTION: SHH360 0x823d8120
{
	pScriptDef->m_pScriptDefNextSibling = 0;

	TScriptDef* pPrev = 0;

	for (TScriptDef* pCur = pScriptDefFirst; pCur; pPrev = pCur, pCur = pCur->m_pScriptDefNextSibling)
	{
		if (StrICmp(pScriptDef->m_szScript, pCur->m_szScript) < 0)
		{
			pScriptDef->m_pScriptDefNextSibling = pCur;
			break;
		}
	}

	if (pPrev)
	{
		pPrev->m_pScriptDefNextSibling = pScriptDef;
	}
	else
	{
		pScriptDefFirst = pScriptDef;
	}
}


void TInstanceManager::UpdateScriptDefProperties(bool dynamicsOnly) // FUNCTION: SHH 0x10311890 // FUNCTION: SHH360 0x823e0e70
{
	delete sm_property;
	sm_property = new THashString<TProperty*, 1513>(false, 2600);
	sm_property->m_hashPointersOnly = true;

	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefRoot->UpdateScriptDefProperties(dynamicsOnly);
	}
}




void TInstanceManager::ClearScriptDefProperties() // FUNCTION: SHH 0x10311970 // Awaiting comparison of property cleanup and destruction. // FUNCTION: SHH360 0x823ddb08
{
	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefRoot->ClearProperties(true);
	}

	delete sm_property;
	sm_property = 0;

	TScriptDef::ClearAllProperties();
}

void TInstanceManager::ClearDefaultInstances(bool forceDelete) // FUNCTION: SHH 0x103119e0 // FUNCTION: SHH360 0x823d8198
{
	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefRoot->ClearDefaultInstances(forceDelete);
	}
}
void TInstanceManager::OnMapUnload() // FUNCTION: SHH 0x10311a10 // FUNCTION: SHH360 0x823e4248
{
#ifdef _XBOX
	if (sm_pScriptDefRoot && !Mem_DataIsInGlobalHeap(sm_pScriptDefRoot))
		delete sm_pScriptDefRoot;
	else
#endif
	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefRoot->OnMapUnload(true);
	}
	if (sm_property && !Mem_DataIsInGlobalHeap(sm_property))
	{
		delete sm_property;
		sm_property = 0;
	}

	else if (sm_property)
	{
		sm_property->OnMapUnload();
	}

	if (sm_scriptDefLookup && !Mem_DataIsInGlobalHeap(sm_scriptDefLookup))
	{
		delete sm_scriptDefLookup;
		sm_scriptDefLookup = 0;
	}

	else if (sm_scriptDefLookup)
	{
		sm_scriptDefLookup->OnMapUnload();
	}

}


void TInstanceManager::RemoveNonPersistentData() { // FUNCTION: SHH 0x10311b10 // FUNCTION: SHH360 0x823e0f90
	GCORE_PUSH_TIMER("ReleaseMemory");
	Mem_PushCategory("InstanceManager", MEMORYGROUP_PROGRAMMING);




	ClearScriptDefProperties();
	UpdateScriptDefProperties(true);
	ClearDefaultInstances(false);








	Mem_PopCategory("InstanceManager");
	GCORE_POP_TIMER();
}


TProperty* TInstanceManager::ShareProperty(TProperty* pInput) // FUNCTION: SHH 0x10311b80 // FUNCTION: SHH360 0x823e1030
{
	bool bShared = false;
	return ShareProperty(pInput, bShared);
}


TProperty* TInstanceManager::ShareProperty(TProperty* pProperty, bool& bShared) // FUNCTION: SHH 0x10311ba0 // FUNCTION: SHH360 0x823ddb80
{
	bShared = false;

	if (!(pProperty->flags & 0x8000))
	{
		pProperty->Register();
	}

	if (pProperty->flags & 0x40)
	{
		if (pProperty->flags & 0x8000)
		{
			pProperty = pProperty->DuplicateProperty();
		}
	}
	else
	{
		TProperty* pFirst = sm_property->Find(pProperty->pszDesc);
		for (TProperty* pNext = pFirst; pNext; pNext = pNext->pHashNext)
		{
			if (pNext->Equals(pProperty, false))
			{
				if (!(pProperty->flags & 0x8000))
				{
					pProperty->Unregister();
				}
				pNext->Register();
				pProperty = pNext;
				bShared = true;
				break;
			}
		}

		if (!bShared)
		{
			if (pProperty->flags & 0x8000)
			{
				pProperty = pProperty->DuplicateProperty();
			}

			if (!pFirst)
			{
				sm_property->Insert(pProperty->pszDesc, pProperty);
			}
			else
			{
				pProperty->pHashNext = pFirst->pHashNext;
				pFirst->pHashNext = pProperty;
			}
		}
	}

	return pProperty;
}
















TScriptDef::TScriptDef(const char* pszScript, const char* pszScriptParent, unsigned int nScriptSize, int isMultiplayerInstance) // FUNCTION: SHH 0x10311ce0 // FUNCTION: SHH360 0x823e8550
{
	ASSERT(StrLen(pszScript) < sizeof(m_szScript));
	StrCpy(m_szScript, pszScript);
	if (pszScriptParent)
		StrCpy(m_szScriptParent, pszScriptParent);
	else
		m_szScriptParent[0] = 0;

	m_nScriptSize = nScriptSize;
	m_treeDepth = 0;
	m_spawnCount = 0;
	m_disabledByGameMode = false;
	m_initInLevelTime = 0.0f;
	m_initTime = 0.0f;
	m_initCount = 0;
	m_fileBytes = 0;
	m_fileCount = 0;
	m_memFrees = 0;
	m_memAllocs = 0;
	m_pScriptDefParent = 0;
	m_pScriptDefNextSibling = 0;
	m_pScriptDefChild = 0;
	m_isMultiplayerInstance = isMultiplayerInstance;
	m_pInstanceDefault = 0;
#ifdef _XBOX
	m_pObjectFirst = 0;
	m_pObjectLast = 0;
#endif
	m_bMayContainPropertyInstances = false;
	m_bIsPersistent = false;
}














TScriptDef::~TScriptDef() // FUNCTION: SHH 0x10311f00 // FUNCTION: SHH360 0x823e7938
{











#ifdef _XBOX
	m_pObjectFirst = 0;
	m_pObjectLast = 0;
#endif
}


static TScriptDef* dScriptStack[16];
static unsigned __int64 dClockStack[16];
static __int64 dRemoveClocks[16];
static int nClockStack = 0;

static void L_AssignFileStats(TScriptDef* pDef) // FUNCTION: SHH 0x10312020 static L_AssignFileStats // FUNCTION: SHH360 0x823d81c8 static L_AssignFileStats
{
	if (pDef)
	{
		pDef->m_fileBytes += *IStandard->base.m_memBytesLoaded_2;
		pDef->m_fileCount += *IStandard->base.m_memAtomsLoaded_2;
		pDef->m_memAllocs += *IStandard->base.m_memAllocs;
		pDef->m_memFrees += *IStandard->base.m_memFrees;
	}
	*IStandard->base.m_memBytesLoaded_2 = 0;
	*IStandard->base.m_memAtomsLoaded_2 = 0;
	*IStandard->base.m_memAllocs = 0;
	*IStandard->base.m_memFrees = 0;
}

void TScriptDef::Begin_Init() // FUNCTION: SHH 0x10311f90 // FUNCTION: SHH360 0x823d8270
{
	L_AssignFileStats(nClockStack ? dScriptStack[nClockStack - 1] : 0);
	dScriptStack[nClockStack] = this;
	dRemoveClocks[nClockStack] = 0;
	dClockStack[nClockStack] = TTimerManager::GetClocks();
	nClockStack++;
}

void TScriptDef::EndTime_Init() // FUNCTION: SHH 0x103120e0 // FUNCTION: SHH360 0x823d82f8
{
	L_AssignFileStats(dScriptStack[nClockStack - 1]);
	m_initCount++;
	nClockStack--;
	__int64 deltaClocks = TTimerManager::GetClocks() - dClockStack[nClockStack];
	m_initTime += TTimerManager::ConvertClocksToMs(deltaClocks - dRemoveClocks[nClockStack]);
	for (int i = 0; i < nClockStack; i++)
		dRemoveClocks[i] += deltaClocks;
}

void TScriptDef::Begin_InitInLevel() // FUNCTION: SHH 0x103121c0 // FUNCTION: SHH360 0x823d83a0
{
	L_AssignFileStats(nClockStack ? dScriptStack[nClockStack - 1] : 0);
	dScriptStack[nClockStack] = this;
	dRemoveClocks[nClockStack] = 0;
	dClockStack[nClockStack] = TTimerManager::GetClocks();
	nClockStack++;
}

void TScriptDef::EndTime_InitInLevel() // FUNCTION: SHH 0x10312250 // FUNCTION: SHH360 0x823d8428
{
	L_AssignFileStats(dScriptStack[nClockStack - 1]);
	nClockStack--;
	__int64 deltaClocks = TTimerManager::GetClocks() - dClockStack[nClockStack];
	m_initInLevelTime += TTimerManager::ConvertClocksToMs(deltaClocks - dRemoveClocks[nClockStack]);
	for (int i = 0; i < nClockStack; i++)
		dRemoveClocks[i] += deltaClocks;
}
static bool AccumInitTimers(TScriptDef* pDef, int depth, void* pData);
static int SortInitTimers(TScriptDef* const* a, TScriptDef* const* b);
void TScriptDef::LogInitTimers() // FUNCTION: SHH 0x10312320 // FUNCTION: SHH360 0x823e8770
{
	TArray<TScriptDef*> dTimerInfo;
	ForEachScriptDef(AccumInitTimers, &dTimerInfo, 0, 0);
	dTimerInfo.Sort(SortInitTimers);
	float fTotalInit = 0.0f;
	float fTotalInitInLevel = 0.0f;
	for (int i = 0; i < dTimerInfo.Length(); ++i)
	{
		fTotalInit += dTimerInfo[i]->m_initTime;
		fTotalInitInLevel += dTimerInfo[i]->m_initInLevelTime;
	}
	Log(TString("================================"));
	Log(TString(" INIT TIME"));
	Log(TString("================================"));
	Log(TString("Total init time          : %6.3f", fTotalInit * 0.001f));
	Log(TString("Total init-in-level time : %6.3f", fTotalInitInLevel * 0.001f));
	Log(TString("================================"));
	Log(TString("                                                                          -Total-        -Average-   "));
	Log(TString("  Class(count)                        Alloc Free   File# LoadK BytPr   Init   IILvl    Init   IILvl   Prcnt"));
	Log(TString("  ---------------------------         ----- -----  ----- ----- ----- | ------ ------ | ------ ------ | -----"));
	for (int i = 0; i < dTimerInfo.Length(); ++i)
	{
		TString display("%s(%d)", dTimerInfo[i]->m_szScript, dTimerInfo[i]->m_initCount);
		Log(TString("  %-34s  %5d %5d %6d %4dk %5d |%6.3f %6.3f  | %6.3f %6.3f | %5.3f", *display, dTimerInfo[i]->m_memAllocs, dTimerInfo[i]->m_memFrees, dTimerInfo[i]->m_fileCount, dTimerInfo[i]->m_fileBytes >> 10, dTimerInfo[i]->m_fileCount ? dTimerInfo[i]->m_fileBytes / dTimerInfo[i]->m_fileCount : 0, dTimerInfo[i]->m_initTime * 0.001f, dTimerInfo[i]->m_initInLevelTime * 0.001f, (dTimerInfo[i]->m_initTime * 0.001f) / (float)dTimerInfo[i]->m_initCount, (dTimerInfo[i]->m_initInLevelTime * 0.001f) / (float)dTimerInfo[i]->m_initCount, (dTimerInfo[i]->m_initInLevelTime + dTimerInfo[i]->m_initTime) / (fTotalInit + fTotalInitInLevel)));
	}
	Log(TString("================================"));
	Log(TString("================================"));
}
static bool AccumInitTimers(TScriptDef* pDef, int depth, void* pData) // FUNCTION: SHH 0x10312e70 static AccumInitTimers // FUNCTION: SHH360 0x823e4388 static AccumInitTimers
{
	TArray<TScriptDef*>* pList = (TArray<TScriptDef*>*)pData;
	if (pDef->m_initCount)
		pList->Add(pDef);
	return true;
}
static int SortInitTimers(TScriptDef* const* a, TScriptDef* const* b) // FUNCTION: SHH 0x10312ea0 static SortInitTimers
{
	float totalA = (*a)->m_initTime + (*a)->m_initInLevelTime;
	float totalB = (*b)->m_initTime + (*b)->m_initInLevelTime;
	if (totalA > totalB)
		return -1;
	if (totalA < totalB)
		return 1;
	return 0;
}












int TScriptDef::NameMatchScore(const char* pszScript) // FUNCTION: SHH 0x10312f20 // FUNCTION: SHH360 0x823d8508
{
	TString myName(static_cast<const char*>(m_szScript));
	TString testName(pszScript);
	myName.ToLower();
	testName.ToLower();

	int score = 0;
	bool bInSynch = true;

	for (int n = 1; n < testName.Length(); n++)
	{
		if (bInSynch && n < myName.Length() && myName[n] == testName[n])
			score += 15;
		else
			bInSynch = false;

		if (!bInSynch)
		{
			for (int i = 1, end = myName.Length(); i < end; i++)
			{
				if (myName[i] == testName[n])
				{
					int diff = i - n;
					if (diff < 0)
						diff *= -1;
					if (diff < 4)
						score += 3 - diff;
				}
			}
		}
	}

	return score;
}

void TScriptDef::FindEstimatedScriptDef(const char* pszScript, int* pBestScore, TScriptDef** pBestDef, const TArray<TTypeInfoPrim>& dTypes) // FUNCTION: SHH 0x10313090 // FUNCTION: SHH360 0x823ddd00
{
	bool bMatchType = false;

	for (TScriptDef* pDef = this; pDef; pDef = pDef->m_pScriptDefParent)
	{
		for (int n = 0; n < dTypes.Length(); n++)
		{
			if (dTypes[n] == pDef->GetTypeInfo())
				bMatchType = true;
		}
	}

	if (bMatchType)
	{
		int score = NameMatchScore(pszScript);
		if (score > *pBestScore)
		{
			*pBestScore = score;
			*pBestDef = this;
		}
	}

	if (m_pScriptDefChild)
		m_pScriptDefChild->FindEstimatedScriptDef(pszScript, pBestScore, pBestDef, dTypes);

	if (m_pScriptDefNextSibling)
		m_pScriptDefNextSibling->FindEstimatedScriptDef(pszScript, pBestScore, pBestDef, dTypes);
}
void TScriptDef::RemoveNonPersistentData() // FUNCTION: SHH 0x103131d0 // FUNCTION: SHH360 0x823d8650
{
	if (!m_bIsPersistent)

		ClearProperties(false);


	if (m_pScriptDefNextSibling)

		m_pScriptDefNextSibling->RemoveNonPersistentData();


	if (m_pScriptDefChild)

		m_pScriptDefChild->RemoveNonPersistentData();


	delete sm_property;
	sm_property = 0;
}
bool TScriptDef::ForEachScriptDef(bool (*callback)(TScriptDef*, int, void*), void* pAppData, TScriptDef* pRoot, int depth) // FUNCTION: SHH 0x10313290 // FUNCTION: SHH360 0x823e7998
{
	if (sm_dAllScriptDef)
	{
		ASSERT(!pRoot || pRoot == GetScriptDefRoot());
		int count = sm_dAllScriptDef->Length();
		TScriptDef** pData = sm_dAllScriptDef->Begin();
		while (count)
		{
			TScriptDef* pEntry = *pData;
			if (!pEntry->m_disabledByGameMode && !callback(*pData, pEntry->m_treeDepth, pAppData))
				return false;
			pData++;
			count--;
		}
		return true;
	}
	else if (!pRoot)
	{
		TArray<TScriptDef*> dAll;
		ForEachScriptDef(S_GatherAll, &dAll, GetScriptDefRoot(), 0);
		sm_dAllScriptDef = new TArray<TScriptDef*>();
		*sm_dAllScriptDef = dAll;
		return ForEachScriptDef(callback, pAppData, 0, 0);
	}

	pRoot->m_treeDepth = depth;




	ASSERT(pRoot);
	if (!pRoot->m_disabledByGameMode && !callback(pRoot, depth, pAppData))
		return false;

	if (pRoot->m_pScriptDefChild)
		ForEachScriptDef(callback, pAppData, pRoot->m_pScriptDefChild, depth + 1);

	if (pRoot->m_pScriptDefNextSibling)
		ForEachScriptDef(callback, pAppData, pRoot->m_pScriptDefNextSibling, depth);

	return true;
}


TScriptDef* TScriptDef::Find(const char* pszScript) // FUNCTION: SHH 0x10313500 // FUNCTION: SHH360 0x823d8708
{

	for (TScriptDef* pDef = this; pDef; pDef = pDef->m_pScriptDefNextSibling)
	{
		if (StrICmp(pDef->m_szScript, pszScript) == 0)
			return pDef;

		if (pDef->m_pScriptDefChild)
		{
			TScriptDef* pFound = pDef->m_pScriptDefChild->Find(pszScript);
			if (pFound)
				return pFound;
		}
	}
	return 0;






















}

TScriptDef* TScriptDef::Find(TTypeInfoPrim nRuntimeID) // FUNCTION: SHH 0x10313590 // FUNCTION: SHH360 0x823d87a0
{

	for (TScriptDef* pDef = this; pDef; pDef = pDef->m_pScriptDefNextSibling)
	{
		if (pDef->GetTypeInfo() == nRuntimeID)
			return pDef;

		if (pDef->m_pScriptDefChild)
		{
			TScriptDef* pFound = pDef->m_pScriptDefChild->Find(nRuntimeID);
			if (pFound)
				return pFound;
		}
	}
	return 0;




















}


int TScriptDef::GetPropertyCount() { // FUNCTION: SHH 0x10313640 // FUNCTION: SHH360 0x823d8848
	return sm_nPropertyCount;
}

void TScriptDef::UpdateScriptDefProperties(bool dynamicsOnly) // FUNCTION: SHH 0x10313650 // FUNCTION: SHH360 0x823ddea0
{
	bool create = false;
	if (!m_disabledByGameMode)
	{
		if (dynamicsOnly)
		{
			create = m_bIsPersistent;
		}
		else
		{
			create = true;
			m_pInstanceDefault = CreateDefaultInstance();
			if (m_pInstanceDefault->managerFlags & MANAGERFLAG_SINGLETON)
				m_spawnCount++;
		}
	}

	if (create)
	{
		UpdateProperties(m_pInstanceDefault);
		m_pInstanceDefault->Script_Setup();

		bool bValid = false;
		TArray<TProperty*>& aPropertyArray = GetPropertyArray();
		for (int ii = 0, nTotal = aPropertyArray.Length(); ii < nTotal; ii++)
		{
			TProperty* pProperty = aPropertyArray.At(ii);
			if (StrCmp(pProperty->pszDesc, "ID") == 0)
			{
				bValid = true;
				break;
			}
		}








		ASSERTMSG(bValid, TString("Invalid property serialization for %s!  IInstance::Prop_Serialize() was not called.", m_szScript));
	}



























	if (m_pScriptDefNextSibling)
		m_pScriptDefNextSibling->UpdateScriptDefProperties(dynamicsOnly);

	if (m_pScriptDefChild)
		m_pScriptDefChild->UpdateScriptDefProperties(dynamicsOnly);
}

void TScriptDef::OnMapUnload(bool bRecursive) // FUNCTION: SHH 0x103138a0 // FUNCTION: SHH360 0x823d8858
{
#ifdef _XBOX
	if (!Mem_DataIsInGlobalHeap(this))
#else
	if (m_pInstanceDefault->GetScriptDef() != this)
#endif
		ClearProperties(bRecursive);
	if (bRecursive)
	{
		if (m_pScriptDefNextSibling)

			m_pScriptDefNextSibling->OnMapUnload(bRecursive);


		if (m_pScriptDefChild)

			m_pScriptDefChild->OnMapUnload(bRecursive);
	}

}

void TScriptDef::ClearProperties(bool bRecursive) // FUNCTION: SHH 0x10313950 // FUNCTION: SHH360 0x823e1060
{
	m_aPropertyStack.Reset();
	TProperty::UnregisterPropertyArray(m_aPropertyArray);
	m_aPropertyArray.Reset();

	if (bRecursive)
	{

		if (m_pScriptDefNextSibling)

			m_pScriptDefNextSibling->ClearProperties(true);


		if (m_pScriptDefChild)

			m_pScriptDefChild->ClearProperties(true);
	}

}
void TScriptDef::ClearDefaultInstances(bool forceDelete) // FUNCTION: SHH 0x103139f0 // FUNCTION: SHH360 0x823d8908
{
	if (forceDelete || (!m_bIsPersistent && m_pInstanceDefault && !(m_pInstanceDefault->managerFlags & MANAGERFLAG_SINGLETON)))
	{
		delete m_pInstanceDefault;
		m_pInstanceDefault = 0;
	}


	if (m_pScriptDefNextSibling)

		m_pScriptDefNextSibling->ClearDefaultInstances(forceDelete);


	if (m_pScriptDefChild)

		m_pScriptDefChild->ClearDefaultInstances(forceDelete);

}


IInstance* TScriptDef::GetDefaultInstance() { // FUNCTION: SHH 0x10313ad0 // FUNCTION: SHH360 0x823d89d8
	return m_pInstanceDefault;
}


void TScriptDef::ClearAllProperties() // FUNCTION: SHH 0x10313af0 // FUNCTION: SHH360 0x823dbfd0
{
	while (GetFirstInstanceProperty())
	{
		TProperty* pNext = 0;
		for (TProperty* pProperty = GetFirstInstanceProperty(); pProperty; pProperty = pNext)
		{
			pNext = pProperty->m_pPropertyNext;
			pProperty->Unregister();
		}
	}
}

void TScriptDef::Object_Add(IObject* pObject) // FUNCTION: SHH 0x10313b40 // FUNCTION: SHH360 0x823d89e0
{

	SHV_XBOX_ONLY(ASSERT(!pObject->m_pObjectPrev);)
	SHV_PC_ONLY(ASSERT(!pObject->m_pObjectPrev);) SHV_XBOX_ONLY(ASSERT(!pObject->m_pObjectNext);)
	SHV_PC_ONLY(ASSERT(!pObject->m_pObjectNext);)

	if (!m_pObjectFirst)
		m_pObjectFirst = pObject;

	if (m_pObjectLast)
	{
		m_pObjectLast->m_pObjectNext = pObject;
		pObject->m_pObjectPrev = m_pObjectLast;
	}

	m_pObjectLast = pObject;
}

void TScriptDef::Object_Remove(IObject* pObject) // FUNCTION: SHH 0x10313c10 // FUNCTION: SHH360 0x823d8a70
{

	if (m_pObjectFirst == pObject)
	{
		m_pObjectFirst = pObject->m_pObjectNext;
	}

	if (m_pObjectLast == pObject)
	{
		m_pObjectLast = pObject->m_pObjectPrev;
	}

	if (pObject->m_pObjectNext)
	{
		pObject->m_pObjectNext->m_pObjectPrev = pObject->m_pObjectPrev;
	}

	if (pObject->m_pObjectPrev)
	{
		pObject->m_pObjectPrev->m_pObjectNext = pObject->m_pObjectNext;
	}

	pObject->m_pObjectNext = 0;
	pObject->m_pObjectPrev = 0;
}


void TScriptDef::Object_QueryList(TArray<IObject *>& aObjectList, bool bIncludeChildren) // FUNCTION: SHH 0x10313cb0 // FUNCTION: SHH360 0x823e43c8
{
	enum { MAX_SCRIPTDEF = 256 };
	TScriptDef* dStack[MAX_SCRIPTDEF];
	int nStack = 0;

	dStack[nStack++] = this;

	while (nStack)
	{
		TScriptDef* pDef = dStack[--nStack];
		for (IObject* pObject = pDef->m_pObjectFirst; pObject; pObject = pObject->m_pObjectNext)
			aObjectList.Add(pObject);

		for (TScriptDef* pScriptDef = pDef->m_pScriptDefChild; pScriptDef; pScriptDef = pScriptDef->m_pScriptDefNextSibling)
		{
			dStack[nStack++] = pScriptDef;

			SHV_XBOX_ONLY(ASSERT(nStack < MAX_SCRIPTDEF);)
			SHV_PC_ONLY(ASSERT(nStack < MAX_SCRIPTDEF);)
		}
	}
}


void TScriptDef::Prop_DefineType(void* aPropertyDataPtr) { // FUNCTION: SHH 0x10313df0 // FUNCTION: SHH360 0x823d8ad0
	sm_pScriptDefProp = this;
	TPropertySystem::Prop_DefineType(aPropertyDataPtr);
}


void TScriptDef::Prop_UndefineType() // FUNCTION: SHH 0x10313e20 // FUNCTION: SHH360 0x823d8ae0
{
	TPropertySystem::Prop_UndefineType();
	sm_pScriptDefProp = 0;
}

void TScriptDef::Prop_Log(int indent, const TProperty* pProperty, void* aPropertyDataPtr) // FUNCTION: SHH 0x10313e40 // FUNCTION: SHH360 0x823de0d8
{
	Abort("!?!?");

	if (pProperty && pProperty->maxItem)
	{
		if (pProperty->GetListLength(aPropertyDataPtr))
			aPropertyDataPtr = reinterpret_cast<TArray<char>*>(static_cast<char*>(aPropertyDataPtr) + pProperty->offset)->Begin();
		else
			return;
	}

	if (!pProperty)
		return;

	TArray<TProperty*>* pChildren = const_cast<TProperty*>(pProperty)->GetChildren();
	if (pChildren)
	{
		const TProperty_Controller* pController = rtti_cast<const TProperty_Controller>(pProperty);
		if (pController)
		{
			for (int i = 0; i < pChildren->Length(); i++)
			{
				void* aPropertyDataPtr = 0;
				if (pController->dControllerHandlers[i].aConstructor)
					aPropertyDataPtr = pController->dControllerHandlers[i].aConstructor();

				Prop_Log(indent + 1, (*pChildren)[i], aPropertyDataPtr);

				if (aPropertyDataPtr && pController->dControllerHandlers[i].aDestructor)
					pController->dControllerHandlers[i].aDestructor(aPropertyDataPtr);
			}
		}
		else
		{
			for (int i = 0; i < pChildren->Length(); i++)
				Prop_Log(indent + 1, (*pChildren)[i], aPropertyDataPtr);
		}
	}
}





















const char* TScriptDef::GetScriptName() { // FUNCTION: SHH 0x10314070 // FUNCTION: SHH360 0x823d8b10
	return m_szScript;
}


TProperty* TScriptDef::DuplicateProperty(TProperty* pProperty) { // FUNCTION: SHH 0x10314090 // FUNCTION: SHH360 0x823e1158
	return ShareProperty(pProperty);
}

bool TScriptDef::Prop_StandardPropertyAddData(TProperty*& pProperty, void* pItemData) // FUNCTION: SHH 0x103140b0 // FUNCTION: SHH360 0x823d8b18
{
	switch (pProperty->GetPropType())
	{
	case 0x17: // the Instance property type (TInstancePropertyTemplate.h)

		GetWorkingScriptDef()->m_bMayContainPropertyInstances = true;
		break;
	}



	sm_nPropertyCount++;
	return TPropertySystem::Prop_StandardPropertyAddData(pProperty, pItemData);
}


TScriptDef* TScriptDef::GetWorkingScriptDef() { // FUNCTION: SHH 0x10314120 // FUNCTION: SHH360 0x823d8b90
	return sm_pScriptDefProp ? sm_pScriptDefProp : this;
}


TArray<TPropertyInstanceInfo>& TScriptDef::GetPropertyStack() { // FUNCTION: SHH 0x10314150 // FUNCTION: SHH360 0x823d8ba8
	return GetWorkingScriptDef()->m_aPropertyStack;
}


TPropertySystem* TScriptDef::GetParentPropertySystem() { // FUNCTION: SHH 0x10314170 // FUNCTION: SHH360 0x823d8bd8
	return m_pScriptDefParent;
}


TArray<TProperty *>& TScriptDef::GetPropertyArray() { // FUNCTION: SHH 0x10314190 // FUNCTION: SHH360 0x823d8be0
	return GetWorkingScriptDef()->m_aPropertyArray;
}


TProperty* TScriptDef::GetFirstInstanceProperty() { // FUNCTION: SHH 0x103141b0 // FUNCTION: SHH360 0x823d8c10
	return sm_pPropertyFirst;
}


TProperty* TScriptDef::GetFirstProperty() { // FUNCTION: SHH 0x103141c0 // FUNCTION: SHH360 0x823d8c20
	return sm_pPropertyFirst;
}


void TScriptDef::SetFirstProperty(TProperty* pProperty) { // FUNCTION: SHH 0x103141d0 // FUNCTION: SHH360 0x823d8c30
	sm_pPropertyFirst = pProperty;
}


bool TScriptDef::IgnoreDropListAsserts() { // FUNCTION: SHH 0x103141f0 // Awaiting byte verification of the pointer-to-bool conversion. // FUNCTION: SHH360 0x823d8c40
	return static_cast<bool>(IStandard->base.pIF->pStaticParams);
}
#define ASSERT_PROPERTY_DEFINITION() ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!")) // Reconstructed property registration check.
TProperty* TScriptDef::Prop_AddTfmInst(const char* pFieldName, TMatrix4& matrix, unsigned short flags) // FUNCTION: SHH 0x10314210 // Retail expands the transform-property destructor inline. // FUNCTION: SHH360 0x823e4480
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_TransformInstance aProperty;
	TProperty* pProperty = &aProperty;
	Prop_StandardPropertyAdd(pProperty, &matrix, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddTfmInstList(const char* pFieldName, TArray<TMatrix4>& matrix, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x10314350 // Retail expands the transform-property destructor inline. // FUNCTION: SHH360 0x823e4588
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_TransformInstance aProperty;
	TProperty* pProperty = &aProperty;
	Prop_StandardPropertyAdd(pProperty, &matrix, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddInst__(const char* pFieldName, int& field, bool bID, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList) // FUNCTION: SHH 0x10314490 // FUNCTION: SHH360 0x823e1188
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_Instance aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Instance*>(pProperty)->SetConstraints(aRuntimeIDList, bID);
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddInstList__(const char* pFieldName, TArray<int>& field, bool bID, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList) // FUNCTION: SHH 0x10314610 // FUNCTION: SHH360 0x823e12b0
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_Instance aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Instance*>(pProperty)->SetConstraints(aRuntimeIDList, bID);
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}


TProperty* TScriptDef::Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags) // FUNCTION: SHH 0x10314790 // FUNCTION: SHH360 0x823e13d8
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	return Prop_AddClass(pFieldName, field, flags, aRuntimeIDList);
}


TProperty* TScriptDef::Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags, TTypeInfoPrim typeInfo) // FUNCTION: SHH 0x10314810 // FUNCTION: SHH360 0x823e6520
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	aRuntimeIDList.Add(typeInfo);
	return Prop_AddClass(pFieldName, field, flags, aRuntimeIDList);
}



TProperty* TScriptDef::Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x10314890 // FUNCTION: SHH360 0x823e1460
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	return Prop_AddClassList(pFieldName, field, nMaxItems, flags, aRuntimeIDList);
}


TProperty* TScriptDef::Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags, TTypeInfoPrim typeInfo) // FUNCTION: SHH 0x10314910 // FUNCTION: SHH360 0x823e65b8
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	aRuntimeIDList.Add(typeInfo);
	return Prop_AddClassList(pFieldName, field, nMaxItems, flags, aRuntimeIDList);
}


TProperty* TScriptDef::Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList) // FUNCTION: SHH 0x103149a0 // FUNCTION: SHH360 0x823e4690
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_Class aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Class*>(pProperty)->SetConstraints(aRuntimeIDList);
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList) // FUNCTION: SHH 0x10314b00 // FUNCTION: SHH360 0x823e47b0
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_Class aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Class*>(pProperty)->SetConstraints(aRuntimeIDList);
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddMesh(const char* pFieldName, const char* pszPath, TGMMeshSpec& field, unsigned short flags) // FUNCTION: SHH 0x10314c60 // The mesh-property constructor and destructor boundaries differ. // FUNCTION: SHH360 0x823e14f0
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_Mesh aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Mesh*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_Mesh*>(pProperty)->pszInitialFolder = "";
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddMeshList(const char* pFieldName, const char* pszPath, TArray<TGMMeshSpec>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x10314dd0 // The mesh-property constructor and destructor boundaries differ. // FUNCTION: SHH360 0x823e1628
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_Mesh aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Mesh*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_Mesh*>(pProperty)->pszInitialFolder = "";
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddMapMesh(const char* pFieldName, const char* pszPath, TGMMeshSpec& field, unsigned short flags) // FUNCTION: SHH 0x10314f40 // The map-mesh property constructor and destructor boundaries differ. // FUNCTION: SHH360 0x823e1768
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_MapMesh aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_MapMesh*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_MapMesh*>(pProperty)->pszInitialFolder = "";
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddSnd(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TString& field, unsigned short flags) // FUNCTION: SHH 0x103150c0 // The sound-property constructor and destructor boundaries differ. // FUNCTION: SHH360 0x823e6658
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_Sound aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Sound*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_Sound*>(pProperty)->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddSndList(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TArray<TString>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x10315220 // The sound-property constructor and destructor boundaries differ. // FUNCTION: SHH360 0x823e6790
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_Sound aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Sound*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_Sound*>(pProperty)->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddMusic(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TString& field, unsigned short flags) // FUNCTION: SHH 0x10315380 // The music-property constructor and destructor boundaries differ. // FUNCTION: SHH360 0x823e68c8
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_Music aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Music*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_Music*>(pProperty)->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddMusicList(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TArray<TString>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x103154e0 // The music-property constructor and destructor boundaries differ. // FUNCTION: SHH360 0x823e6a00
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_Music aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Music*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_Music*>(pProperty)->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddRes(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, const char* pszExt, TString& field, unsigned short flags) // FUNCTION: SHH 0x10315640 // The resource-string property cleanup differs. // FUNCTION: SHH360 0x823e6b38
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_ResourceString aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_ResourceString*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_ResourceString*>(pProperty)->pszInitialFolder = pszInitialFolder;
	static_cast<TInstanceProperty_ResourceString*>(pProperty)->pszExt = pszExt;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddResList(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, const char* pszExt, TArray<TString>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x103157a0 // The resource-string property cleanup differs. // FUNCTION: SHH360 0x823e6c68
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_ResourceString aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_ResourceString*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_ResourceString*>(pProperty)->pszInitialFolder = pszInitialFolder;
	static_cast<TInstanceProperty_ResourceString*>(pProperty)->pszExt = pszExt;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddComp(const char* pFieldName, TString& field, unsigned short flags, ESceneComponentType eSceneComponentType) // FUNCTION: SHH 0x10315900 // FUNCTION: SHH360 0x823e48d0
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_Component aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Component*>(pProperty)->m_eSceneComponentType = eSceneComponentType;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddCompList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, ESceneComponentType eSceneComponentType) // FUNCTION: SHH 0x10315a40 // FUNCTION: SHH360 0x823e49e0
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_Component aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Component*>(pProperty)->m_eSceneComponentType = eSceneComponentType;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddPNG(const char* pFieldName, int& field, unsigned short flags) // FUNCTION: SHH 0x10315b90 // FUNCTION: SHH360 0x823e4af0
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_PathNodeGroups aProperty;
	TProperty* pProperty = &aProperty;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddPNGList(const char* pFieldName, TArray<int>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x10315cd0 // FUNCTION: SHH360 0x823e4bf0
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TInstanceProperty_PathNodeGroups aProperty;
	TProperty* pProperty = &aProperty;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}


TProperty* TScriptDef::Prop_AddFlgBit(const char* pFieldName, unsigned int& field, unsigned short flags, unsigned int nMask) // FUNCTION: SHH 0x10315e10 // FUNCTION: SHH360 0x823e18a0
{
	if (m_ignoreFlagAdds)
	{ SHV_XBOX_ONLY(ASSERT(m_flagsQuickProp);)
		SHV_PC_ONLY(ASSERT(m_flagsQuickProp);)
		return verify_cast<TProperty_Flags>(m_flagsQuickProp)->dBitList[m_flagsQuickIdx++];
	}
	return TPropertySystem::Prop_AddFlgBit(pFieldName, field, flags, nMask);
}

TProperty* TScriptDef::Prop_AddFlg_Begin_(const char* pFieldName, unsigned int& field, unsigned short flags, const char* pFile, int line) // FUNCTION: SHH 0x10315f00 // FUNCTION: SHH360 0x823e7b68
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TProperty_Flags aProperty(pFile, line);
	TProperty* pProperty = &aProperty;
	if (Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0))
	{
		GetPropertyStack().Push(TPropertyInstanceInfo(pProperty, Prop_GetBeginOffset()));
		m_ignoreFlagAdds = false;
	}
	else
	{
		m_ignoreFlagAdds = true;
		m_flagsQuickProp = pProperty;
		m_flagsQuickIdx = 0;
	}
	return pProperty;
}


TProperty* TScriptDef::Prop_AddFlgList_Begin_(const char* pFieldName, TArray<unsigned int>& field, short nMaxItems, unsigned short flags, const char* pFile, int line) // FUNCTION: SHH 0x10316110 // FUNCTION: SHH360 0x823e7d30
{
	SHV_XBOX_ONLY(ASSERT_PROPERTY_DEFINITION();)
	SHV_PC_ONLY(ASSERT_PROPERTY_DEFINITION();)
	TProperty_Flags aProperty(pFile, line);
	TProperty* pProperty = &aProperty;
	if (Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems))
	{
		GetPropertyStack().Push(TPropertyInstanceInfo(pProperty, Prop_GetBeginOffset()));
		m_ignoreFlagAdds = false;
	}
	else
	{
		m_ignoreFlagAdds = true;
		m_flagsQuickProp = pProperty;
		m_flagsQuickIdx = 0;
	}
	return pProperty;
}
#undef ASSERT_PROPERTY_DEFINITION


void TScriptDef::Prop_AddFlg_End() // FUNCTION: SHH 0x10316320 // FUNCTION: SHH360 0x823d8c60
{
	if (!m_ignoreFlagAdds)
	{
		TPropertySystem::Prop_AddFlg_End();
	}
}





























































































extern "C" void Inst_Init() // FUNCTION: SHH 0x10316350 // FUNCTION: SHH360 0x823e95f0
{
	Mem_PushCategory("InstanceManager", MEMORYGROUP_PROGRAMMING);
	TCine_Event::Init();
	TInstanceManager::ReassembleScriptDefTree();
	TInstanceManager::UpdateScriptDefProperties(false);
	Mem_PopCategory("InstanceManager");
}

extern "C" void Inst_Term() // FUNCTION: SHH 0x10316390 // FUNCTION: SHH360 0x823de2e0
{
	TCine_Event::ReleaseEventMap();
	TCine_Event::Deinit();
	TInstanceManager::ClearScriptDefProperties();
	TInstanceManager::ClearDefaultInstances(true);
}

// FUNCTION: SHH 0x10317ac0 ?GetTypeInfo@TInstanceProperty_TransformInstance@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e39c0
// FUNCTION: SHH 0x10317af0 ?IsTypeOf@TInstanceProperty_TransformInstance@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x823e39f8
// FUNCTION: SHH 0x10317b70 ?GetParentTypeInfo@TInstanceProperty_TransformInstance@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e3a88
// FUNCTION: SHH 0x10317ba0 ?GetTypeName@TInstanceProperty_TransformInstance@@UAEPBDXZ // FUNCTION: SHH360 0x823e3960
// FUNCTION: SHH 0x10317bc0 ?NewProperty@TInstanceProperty_TransformInstance@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823e5bf8
// FUNCTION: SHH 0x10317cb0 ?GetPropTypeName@TInstanceProperty_TransformInstance@@UBEPBDXZ // FUNCTION: SHH360 0x823e3970
// FUNCTION: SHH 0x10317cd0 ?GetPropType@TInstanceProperty_TransformInstance@@UBEIXZ // FUNCTION: SHH360 0x823e3980
// FUNCTION: SHH 0x10317cf0 ??_ETInstanceProperty_TransformInstance@@UAEPAXI@Z // FUNCTION: SHH360 0x823e5c70
// FUNCTION: SHH 0x10317d40 ??1TInstanceProperty_TransformInstance@@UAE@XZ // FUNCTION: SHH360 0x823e3ac0
// FUNCTION: SHH 0x10317d70 ?GetTypeInfo@TInstanceProperty_Instance@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e0378
// FUNCTION: SHH 0x10317da0 ?IsTypeOf@TInstanceProperty_Instance@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x823e03b0
// FUNCTION: SHH 0x10317e20 ?GetParentTypeInfo@TInstanceProperty_Instance@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e0440
// FUNCTION: SHH 0x10317e50 ?GetTypeName@TInstanceProperty_Instance@@UAEPBDXZ // FUNCTION: SHH360 0x823e0350
// FUNCTION: SHH 0x10317e70 ??0TInstanceProperty_Instance@@QAE@XZ // FUNCTION: SHH360 0x823e02d0
// FUNCTION: SHH 0x10317f10 ??1TInstanceProperty_Instance@@UAE@XZ // FUNCTION: SHH360 0x823e0488
// FUNCTION: SHH 0x10317f80 ?GetPropTypeName@TInstanceProperty_Instance@@UBEPBDXZ // FUNCTION: SHH360 0x823e0360
// FUNCTION: SHH 0x10317fa0 ?GetPropType@TInstanceProperty_Instance@@UBEIXZ // FUNCTION: SHH360 0x823e0370
// FUNCTION: SHH 0x10317fc0 ?GetUninitValue@TInstanceProperty_Instance@@UBE?AU?$IInstancePtr@UIInstance@@@@XZ // FUNCTION: SHH360 0x823e0478
// FUNCTION: SHH 0x10318030 ??_GTInstanceProperty_Instance@@UAEPAXI@Z // FUNCTION: SHH360 0x823e04d0
// FUNCTION: SHH 0x103180c0 ??1?$TPropertyTemplateValue@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAE@XZ // FUNCTION: SHH360 0x823dd7a8
// FUNCTION: SHH 0x103180e0 ??_G?$TPropertyTemplateValue@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x823dd7b0
// FUNCTION: SHH 0x10318120 ??_G?$TPropertyValueTemplate@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823db730
// FUNCTION: SHH 0x10318160 ??0TInstanceProperty_Class@@QAE@XZ // FUNCTION: SHH360 0x823e3ad0
// FUNCTION: SHH 0x10318210 ?GetTypeInfo@TInstanceProperty_Class@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e3ba8
// FUNCTION: SHH 0x10318240 ?IsTypeOf@TInstanceProperty_Class@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x823e3be0
// FUNCTION: SHH 0x103182c0 ?GetParentTypeInfo@TInstanceProperty_Class@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e3c70
// FUNCTION: SHH 0x103182f0 ?GetTypeName@TInstanceProperty_Class@@UAEPBDXZ // FUNCTION: SHH360 0x823e3b50
// FUNCTION: SHH 0x10318310 ??1TInstanceProperty_Class@@UAE@XZ // FUNCTION: SHH360 0x823e3ca8
// FUNCTION: SHH 0x10318380 ?GetPropTypeName@TInstanceProperty_Class@@UBEPBDXZ // FUNCTION: SHH360 0x823e3b60
// FUNCTION: SHH 0x103183a0 ?GetPropType@TInstanceProperty_Class@@UBEIXZ // FUNCTION: SHH360 0x823e3b70
// FUNCTION: SHH 0x103183c0 ?GetUninitValue@TInstanceProperty_Class@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e3b78
// FUNCTION: SHH 0x103183e0 ??_ETInstanceProperty_Class@@UAEPAXI@Z // FUNCTION: SHH360 0x823e3cf0
// FUNCTION: SHH 0x10318470 ??1?$TPropertyTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAE@XZ // FUNCTION: SHH360 0x823e24f8
// FUNCTION: SHH 0x10318490 ??_G?$TPropertyTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x823e2500
// FUNCTION: SHH 0x103184d0 ??_E?$TPropertyValueTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823e0688
// FUNCTION: SHH 0x10318510 ??_G?$TPropertyTemplateSerialize@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x823dd848
// FUNCTION: SHH 0x10318550 ??_G?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823db8f8
// FUNCTION: SHH 0x10318590 ?GetTypeInfo@TInstanceProperty_Mesh@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e0760
// FUNCTION: SHH 0x103185c0 ?IsTypeOf@TInstanceProperty_Mesh@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x823e0798
// FUNCTION: SHH 0x10318640 ?GetParentTypeInfo@TInstanceProperty_Mesh@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e0828
// FUNCTION: SHH 0x10318670 ?GetTypeName@TInstanceProperty_Mesh@@UAEPBDXZ // FUNCTION: SHH360 0x823e0738
// FUNCTION: SHH 0x10318690 ??1TInstanceProperty_Mesh@@UAE@XZ // FUNCTION: SHH360 0x823e0860
// FUNCTION: SHH 0x103186c0 ?GetPropTypeName@TInstanceProperty_Mesh@@UBEPBDXZ // FUNCTION: SHH360 0x823e0748
// FUNCTION: SHH 0x103186e0 ?GetPropType@TInstanceProperty_Mesh@@UBEIXZ // FUNCTION: SHH360 0x823e0758
// FUNCTION: SHH 0x10318700 ??_ETInstanceProperty_Mesh@@UAEPAXI@Z // FUNCTION: SHH360 0x823e0870
// FUNCTION: SHH 0x10318750 ??_E?$TPropertyTemplateSerialize@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823dd8f8
// FUNCTION: SHH 0x103187a0 ??0?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@QAE@XZ // FUNCTION: SHH360 0x823db980
// FUNCTION: SHH 0x10318810 ??_G?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823dbbe8
// FUNCTION: SHH 0x10318860 ?GetTypeInfo@TInstanceProperty_MapMesh@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e0990
// FUNCTION: SHH 0x10318890 ?IsTypeOf@TInstanceProperty_MapMesh@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x823e09c8
// FUNCTION: SHH 0x10318910 ?GetParentTypeInfo@TInstanceProperty_MapMesh@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e0a58
// FUNCTION: SHH 0x10318940 ?GetTypeName@TInstanceProperty_MapMesh@@UAEPBDXZ // FUNCTION: SHH360 0x823e0940
// FUNCTION: SHH 0x10318960 ?NewProperty@TInstanceProperty_MapMesh@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823e2550
// FUNCTION: SHH 0x10318a30 ??0?$TPropertyTemplateSerialize@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@QAE@XZ // FUNCTION: SHH360 0x823dd898
// FUNCTION: SHH 0x10318aa0 ?RemapMesh@TInstanceProperty_MapMesh@@UAEXAAUTGMMeshSpec@@@Z // FUNCTION: SHH360 0x823e0950
// FUNCTION: SHH 0x10318ab0 ??_ETInstanceProperty_MapMesh@@UAEPAXI@Z // FUNCTION: SHH360 0x823e25e8
// FUNCTION: SHH 0x10318b00 ??1TInstanceProperty_MapMesh@@UAE@XZ // FUNCTION: SHH360 0x823e0a90
// FUNCTION: SHH 0x10318b30 ??0TInstanceProperty_ResourceString@@QAE@XZ // FUNCTION: SHH360 0x823e5cd0
// FUNCTION: SHH 0x10318b90 ?GetTypeInfo@TInstanceProperty_ResourceString@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e5d80
// FUNCTION: SHH 0x10318bc0 ?IsTypeOf@TInstanceProperty_ResourceString@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x823e5db8
// FUNCTION: SHH 0x10318c40 ?GetParentTypeInfo@TInstanceProperty_ResourceString@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e5e48
// FUNCTION: SHH 0x10318c70 ?GetTypeName@TInstanceProperty_ResourceString@@UAEPBDXZ // FUNCTION: SHH360 0x823e5d30
// FUNCTION: SHH 0x10318c90 ?NewProperty@TInstanceProperty_ResourceString@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823e77c8
// FUNCTION: SHH 0x10318d60 ?GetResourceManagerType@TInstanceProperty_ResourceString@@UAEHXZ // FUNCTION: SHH360 0x823e5d40
// FUNCTION: SHH 0x10318d80 ??_GTInstanceProperty_ResourceString@@UAEPAXI@Z // FUNCTION: SHH360 0x823e7850
// FUNCTION: SHH 0x10318dd0 ?GetTypeInfo@TInstanceProperty_Sound@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e5f60
// FUNCTION: SHH 0x10318e00 ?IsTypeOf@TInstanceProperty_Sound@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x823e5f98
// FUNCTION: SHH 0x10318e90 ?GetParentTypeInfo@TInstanceProperty_Sound@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e6028
// FUNCTION: SHH 0x10318ec0 ?GetTypeName@TInstanceProperty_Sound@@UAEPBDXZ // FUNCTION: SHH360 0x823e5f00
// FUNCTION: SHH 0x10318ee0 ??1TInstanceProperty_Sound@@UAE@XZ // FUNCTION: SHH360 0x823e6060
// FUNCTION: SHH 0x10318f10 ?NewProperty@TInstanceProperty_Sound@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823e6070
// FUNCTION: SHH 0x10318fa0 ??0TInstanceProperty_Sound@@QAE@XZ // FUNCTION: SHH360 0x823e5e90
// FUNCTION: SHH 0x10319020 ?GetPropTypeName@TInstanceProperty_Sound@@UBEPBDXZ // FUNCTION: SHH360 0x823e5f10
// FUNCTION: SHH 0x10319040 ?GetPropType@TInstanceProperty_Sound@@UBEIXZ // FUNCTION: SHH360 0x823e5f20
// FUNCTION: SHH 0x10319060 ??_ETInstanceProperty_Sound@@UAEPAXI@Z // FUNCTION: SHH360 0x823e6108
// FUNCTION: SHH 0x103190b0 ?GetTypeInfo@TInstanceProperty_Music@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e6238
// FUNCTION: SHH 0x103190e0 ?IsTypeOf@TInstanceProperty_Music@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x823e6270
// FUNCTION: SHH 0x10319170 ?GetParentTypeInfo@TInstanceProperty_Music@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e6300
// FUNCTION: SHH 0x103191a0 ?GetTypeName@TInstanceProperty_Music@@UAEPBDXZ // FUNCTION: SHH360 0x823e61d8
// FUNCTION: SHH 0x103191c0 ??1TInstanceProperty_Music@@UAE@XZ // FUNCTION: SHH360 0x823e6338
// FUNCTION: SHH 0x103191f0 ?NewProperty@TInstanceProperty_Music@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823e6348
// FUNCTION: SHH 0x10319280 ??0TInstanceProperty_Music@@QAE@XZ // FUNCTION: SHH360 0x823e6168
// FUNCTION: SHH 0x10319300 ?GetPropTypeName@TInstanceProperty_Music@@UBEPBDXZ // FUNCTION: SHH360 0x823e61e8
// FUNCTION: SHH 0x10319320 ?GetPropType@TInstanceProperty_Music@@UBEIXZ // FUNCTION: SHH360 0x823e61f8
// FUNCTION: SHH 0x10319340 ??_ETInstanceProperty_Music@@UAEPAXI@Z // FUNCTION: SHH360 0x823e63e0
// FUNCTION: SHH 0x10319390 ??1TInstanceProperty_ResourceString@@UAE@XZ // FUNCTION: SHH360 0x823e5e80
// FUNCTION: SHH 0x103193c0 ?GetTypeInfo@TInstanceProperty_Component@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e3fe8
// FUNCTION: SHH 0x103193f0 ?IsTypeOf@TInstanceProperty_Component@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x823e4020
// FUNCTION: SHH 0x10319470 ?GetParentTypeInfo@TInstanceProperty_Component@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e40b0
// FUNCTION: SHH 0x103194a0 ?GetTypeName@TInstanceProperty_Component@@UAEPBDXZ // FUNCTION: SHH360 0x823e3f88
// FUNCTION: SHH 0x103194c0 ??0TInstanceProperty_Component@@QAE@XZ // FUNCTION: SHH360 0x823e3f40
// FUNCTION: SHH 0x10319530 ??1TInstanceProperty_Component@@UAE@XZ // FUNCTION: SHH360 0x823e40e8
// FUNCTION: SHH 0x10319560 ?GetPropTypeName@TInstanceProperty_Component@@UBEPBDXZ // FUNCTION: SHH360 0x823e3f98
// FUNCTION: SHH 0x10319580 ?GetPropType@TInstanceProperty_Component@@UBEIXZ // FUNCTION: SHH360 0x823e3fa8
// FUNCTION: SHH 0x103195a0 ?GetUninitValue@TInstanceProperty_Component@@UBE?AUTString@@XZ // FUNCTION: SHH360 0x823e3fb0
// FUNCTION: SHH 0x103195e0 ??_ETInstanceProperty_Component@@UAEPAXI@Z // FUNCTION: SHH360 0x823e40f8
// FUNCTION: SHH 0x10319630 ??_G?$TPropertyTemplate@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x823e2728
// FUNCTION: SHH 0x10319670 ??_E?$TPropertyValueTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823e0d90
// FUNCTION: SHH 0x103196b0 ??_G?$TPropertyTemplateSerialize@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x823dda38
// FUNCTION: SHH 0x103196f0 ??_G?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823dbf80
// FUNCTION: SHH 0x10319730 ?GetTypeInfo@TInstanceProperty_PathNodeGroups@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e3dd0
// FUNCTION: SHH 0x10319760 ?IsTypeOf@TInstanceProperty_PathNodeGroups@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x823e3e08
// FUNCTION: SHH 0x103197e0 ?GetParentTypeInfo@TInstanceProperty_PathNodeGroups@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823e3e98
// FUNCTION: SHH 0x10319810 ?GetTypeName@TInstanceProperty_PathNodeGroups@@UAEPBDXZ // FUNCTION: SHH360 0x823e3d98
// FUNCTION: SHH 0x10319830 ??0TInstanceProperty_PathNodeGroups@@QAE@XZ // FUNCTION: SHH360 0x823e3d58
// FUNCTION: SHH 0x10319890 ??1TInstanceProperty_PathNodeGroups@@UAE@XZ // FUNCTION: SHH360 0x823e3ed0
// FUNCTION: SHH 0x103198c0 ?GetPropTypeName@TInstanceProperty_PathNodeGroups@@UBEPBDXZ // FUNCTION: SHH360 0x823e3da8
// FUNCTION: SHH 0x103198e0 ?GetPropType@TInstanceProperty_PathNodeGroups@@UBEIXZ // FUNCTION: SHH360 0x823e3db8
// FUNCTION: SHH 0x10319900 ?Equals@TInstanceProperty_PathNodeGroups@@UBE_NPBUTProperty@@_N@Z // FUNCTION: SHH360 0x823e3dc0
// FUNCTION: SHH 0x10319920 ?GetUninitValue@TInstanceProperty_PathNodeGroups@@UBEHXZ // FUNCTION: SHH360 0x823e3dc8
// FUNCTION: SHH 0x10319940 ??_GTInstanceProperty_PathNodeGroups@@UAEPAXI@Z // FUNCTION: SHH360 0x823e3ee0
// FUNCTION: SHH 0x10319990 ??_E?$TPropertyTemplate@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEPAXI@Z // FUNCTION: SHH360 0x823e2690
// FUNCTION: SHH 0x103199d0 ??_G?$TPropertyValueTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateSerialize@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823e0bd0
// FUNCTION: SHH 0x10319a10 ??_E?$TPropertyTemplateSerialize@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEPAXI@Z // FUNCTION: SHH360 0x823dd9a0
// FUNCTION: SHH 0x10319a50 ??_E?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823dbdc0
// FUNCTION: SHH 0x10319a90 ?GetValue@?$TPropertyValueTemplate@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UBE?AU?$IInstancePtr@UIInstance@@@@QAXF@Z // FUNCTION: SHH360 0x823dc0c8
// FUNCTION: SHH 0x10319bd0 ?SetValue@?$TPropertyValueTemplate@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UAEXPAXABU?$IInstancePtr@UIInstance@@@@F@Z // FUNCTION: SHH360 0x823dc198
// FUNCTION: SHH 0x1031a1d0 ?GetValue@?$TPropertyValueTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@UBE?AUTTypeInfoPrim@@QAXF@Z // FUNCTION: SHH360 0x823e0578
// FUNCTION: SHH 0x1031a2a0 ?SetValue@?$TPropertyValueTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@UAEXPAXABUTTypeInfoPrim@@F@Z // FUNCTION: SHH360 0x823e0638
// FUNCTION: SHH 0x1031a2f0 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTTypeInfoPrim@@@@@Z // FUNCTION: SHH360 0x823e7f08
// FUNCTION: SHH 0x1031a320 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x823db7f8
// FUNCTION: SHH 0x1031a350 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x823db808
// FUNCTION: SHH 0x1031a3a0 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823db850
// FUNCTION: SHH 0x1031a3f0 ?ConstrainItem@?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x823db8a0
// FUNCTION: SHH 0x1031a8f0 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@MAEXAAUTArchive@@AAU?$TArray@UTGMMeshSpec@@@@@Z // FUNCTION: SHH360 0x823e9640
// FUNCTION: SHH 0x1031a920 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@MAEXAAUTArchive@@AAUTGMMeshSpec@@@Z // FUNCTION: SHH360 0x823dbae0
// FUNCTION: SHH 0x1031aac0 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x823dbaf0
// FUNCTION: SHH 0x1031ab10 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823dbb38
// FUNCTION: SHH 0x1031ab60 ?ConstrainItem@?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x823dbb88
// FUNCTION: SHH 0x1031b1e0 ?GetValue@?$TPropertyValueTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateSerialize@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@UBEHQAXF@Z // FUNCTION: SHH360 0x823e0ae0
// FUNCTION: SHH 0x1031b290 ?SetValue@?$TPropertyValueTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateSerialize@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@UAEXPAXABHF@Z // FUNCTION: SHH360 0x823e0b80
// FUNCTION: SHH 0x1031b2d0 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@MAEXAAUTArchive@@AAU?$TArray@H@@@Z // FUNCTION: SHH360 0x823e6f10
// FUNCTION: SHH 0x1031b300 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@MAEXAAUTArchive@@AAH@Z // FUNCTION: SHH360 0x823dbcc0
// FUNCTION: SHH 0x1031b330 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x823dbcd8
// FUNCTION: SHH 0x1031b380 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823dbd20
// FUNCTION: SHH 0x1031b3d0 ?ConstrainItem@?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x823dbd70
// FUNCTION: SHH 0x1031b920 ?GetValue@?$TPropertyValueTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@UBE?AUTString@@QAXF@Z // FUNCTION: SHH360 0x823e0c60
// FUNCTION: SHH 0x1031ba70 ?SetValue@?$TPropertyValueTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@UAEXPAXABUTString@@F@Z // FUNCTION: SHH360 0x823e0d40
// FUNCTION: SHH 0x1031bab0 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTString@@@@@Z // FUNCTION: SHH360 0x823e7fc8
// FUNCTION: SHH 0x1031bae0 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTString@@@Z // FUNCTION: SHH360 0x823dbe88
// FUNCTION: SHH 0x1031bb10 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x823dbe98
// FUNCTION: SHH 0x1031bb60 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823dbee0
// FUNCTION: SHH 0x1031bbb0 ?ConstrainItem@?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x823dbf30
// FUNCTION: SHH 0x1031cb60 ??_E?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x823d9e00
// FUNCTION: SHH 0x1031cba0 ??_G?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x823d9e50
// FUNCTION: SHH 0x1031cbe0 ??_G?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823d9ea0
// FUNCTION: SHH 0x1031cc30 ??_E?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEPAXI@Z // FUNCTION: SHH360 0x823d9f00
// FUNCTION: SHH 0x1031cc70 ??_G?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x823d9f50

// FUNCTION: SHH 0x1031c3b0 ?Find@?$THashString@PAUTScriptDef@@$0ON@@@QBEPAUTScriptDef@@PBD@Z // FUNCTION: SHH360 0x823dc328
// FUNCTION: SHH 0x1031c8e0 ?Find@?$THashString@PAUTProperty@@$0FOJ@@@QBEPAUTProperty@@PBD@Z // FUNCTION: SHH360 0x823dc578
// FUNCTION: SHH 0x1031ccb0 ??_E?$THashString@PAUTScriptDef@@$0ON@@@UAEPAXI@Z // FUNCTION: SHH360 0x823df510
// FUNCTION: SHH 0x1031ccf0 ??1?$THashString@PAUTScriptDef@@$0ON@@@UAE@XZ // FUNCTION: SHH360 0x823df138
// FUNCTION: SHH 0x1031cdb0 ??_E?$THashString@PAUTProperty@@$0FOJ@@@UAEPAXI@Z // FUNCTION: SHH360 0x823df560
// FUNCTION: SHH 0x1031cdf0 ??1?$THashString@PAUTProperty@@$0FOJ@@@UAE@XZ // FUNCTION: SHH360 0x823df490
// FUNCTION: SHH 0x1031ceb0 ?HashKey@?$THashString@PAUTScriptDef@@$0ON@@@QBEIPBD@Z // FUNCTION: SHH360 0x823d9fa0
// FUNCTION: SHH 0x1031cf80 ?Clear@?$THashString@PAUTScriptDef@@$0ON@@@QAEXXZ // FUNCTION: SHH360 0x823df030
// FUNCTION: SHH 0x1031d0d0 ?HashKey@?$THashString@PAUTProperty@@$0FOJ@@@QBEIPBD@Z // FUNCTION: SHH360 0x823da0a0
// FUNCTION: SHH 0x1031d1a0 ?Clear@?$THashString@PAUTProperty@@$0FOJ@@@QAEXXZ // FUNCTION: SHH360 0x823df388
// FUNCTION: SHH 0x1031d2f0 ??1?$THashAllocator@PAUTScriptDef@@@@QAE@XZ // FUNCTION: SHH360 0x823def20
// FUNCTION: SHH 0x1031d410 ??1?$THashAllocator@PAUTProperty@@@@QAE@XZ // FUNCTION: SHH360 0x823df278
// FUNCTION: SHH 0x1031d530 ?Free@?$THashAllocator@PAUTScriptDef@@@@QAEPAU?$THashNode@PAUTScriptDef@@@@PAU2@@Z // FUNCTION: SHH360 0x823def78
// FUNCTION: SHH 0x1031d7b0 ?Free@?$THashAllocator@PAUTProperty@@@@QAEPAU?$THashNode@PAUTProperty@@@@PAU2@@Z // FUNCTION: SHH360 0x823df2d0
// FUNCTION: SHH 0x1031da30 ?Reset@?$TArray@PAUTProperty@@@@QAEXXZ // FUNCTION: SHH360 0x823df5b0
// FUNCTION: SHH 0x1031dae0 ??0?$TArray@UTPropertyInstanceInfo@@@@QAE@XZ // FUNCTION: SHH360 0x823da538
// FUNCTION: SHH 0x1031db60 ??1?$TArray@UTPropertyInstanceInfo@@@@UAE@XZ // FUNCTION: SHH360 0x823df618
// FUNCTION: SHH 0x1031dc70 ?Reset@?$TArray@UTPropertyInstanceInfo@@@@QAEXXZ // FUNCTION: SHH360 0x823df690
// FUNCTION: SHH 0x1031dd40 ?OnHeapSwitch@?$TArray@UTPropertyInstanceInfo@@@@UAEXXZ // FUNCTION: SHH360 0x823da590
// FUNCTION: SHH 0x1031dd80 ?OnHeapReset@?$TArray@UTPropertyInstanceInfo@@@@UAEXXZ // FUNCTION: SHH360 0x823df6f8
// FUNCTION: SHH 0x1031de60 ??0?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAE@XZ // FUNCTION: SHH360 0x823da5b0
// FUNCTION: SHH 0x1031dee0 ??1?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@UAE@XZ // FUNCTION: SHH360 0x823e6fa8
// FUNCTION: SHH 0x1031e000 ?OnHeapSwitch@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@UAEXXZ // FUNCTION: SHH360 0x823da608
// FUNCTION: SHH 0x1031e040 ?OnHeapReset@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@UAEXXZ // FUNCTION: SHH360 0x823e7048
// FUNCTION: SHH 0x1031e130 ?Remove@?$TArray@UTTypeInfoPrim@@@@QAE_NH@Z // FUNCTION: SHH360 0x823e1a80
// FUNCTION: SHH 0x1031e280 ?Sort@?$TArray@PAUTScriptDef@@@@QAEXP6AHPBQAUTScriptDef@@0@Z@Z // FUNCTION: SHH360 0x823dc7c0
// FUNCTION: SHH 0x1031e670 ?Add@?$TArray@UTGMMeshSpec@@@@QAEHABUTGMMeshSpec@@@Z // FUNCTION: SHH360 0x823e7168
// FUNCTION: SHH 0x1031e8a0 ?Remove@?$TArray@UTGMMeshSpec@@@@QAE_NH@Z // FUNCTION: SHH360 0x823e2df8
// FUNCTION: SHH 0x1031eab0 ?Remove@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAE_NH@Z // FUNCTION: SHH360 0x823e2e58
// FUNCTION: SHH 0x1031f010 ??_G?$TArray@UTPropertyInstanceInfo@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823df8c0
// FUNCTION: SHH 0x1031f090 ??0iterator@?$THash@PAUTScriptDef@@@@QAE@PBU1@@Z // FUNCTION: SHH360 0x823df960
// FUNCTION: SHH 0x1031f0e0 ??Eiterator@?$THash@PAUTScriptDef@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x823dce48
// FUNCTION: SHH 0x1031f150 ??Eiterator@?$THash@PAUTScriptDef@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x823da760
// FUNCTION: SHH 0x1031f220 ?SetLength@?$TArray@UTTypeInfoPrim@@@@QAEXHABUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x823e5828
// FUNCTION: SHH 0x1031f360 ?At@?$TArray@UTTypeInfoPrim@@@@QAEAAUTTypeInfoPrim@@H@Z // FUNCTION: SHH360 0x823da7f8
// FUNCTION: SHH 0x1031f450 ?At@?$TArray@PAUTProperty_FlagBit@@@@QAEAAPAUTProperty_FlagBit@@H@Z // FUNCTION: SHH360 0x823da890
// FUNCTION: SHH 0x1031f540 ?Reset@?$TArray@PAUTScriptDef@@@@QAEXXZ // FUNCTION: SHH360 0x823df9a8
// FUNCTION: SHH 0x1031f680 ?Sort@?$TArray@PAUTScriptDef@@@@QAEXHHP6AHPBQAUTScriptDef@@0@Z@Z // FUNCTION: SHH360 0x823da9c0
// FUNCTION: SHH 0x1031f790 ?SetDivisor@?$THash@PAUTScriptDef@@@@QAEXI@Z // FUNCTION: SHH360 0x823daa70
// FUNCTION: SHH 0x1031fab0 ?SetLength@?$TArray@UTGMMeshSpec@@@@QAEXHABUTGMMeshSpec@@@Z // FUNCTION: SHH360 0x823e76c8
// FUNCTION: SHH 0x1031fbf0 ?At@?$TArray@UTGMMeshSpec@@@@QAEAAUTGMMeshSpec@@H@Z // FUNCTION: SHH360 0x823dac00
// FUNCTION: SHH 0x1031fdd0 ?Expand@?$TArray@UTGMMeshSpec@@@@AAEXH@Z // FUNCTION: SHH360 0x823e5938
// FUNCTION: SHH 0x1031fe70 ?MoveToNewBuffer@?$TArray@UTGMMeshSpec@@@@AAEXXZ // FUNCTION: SHH360 0x823e2eb8
// FUNCTION: SHH 0x1031fef0 ??$Destroy@PAUTGMMeshSpec@@@opt@@YAXPAUTGMMeshSpec@@0@Z // FUNCTION: SHH360 0x823dfaf8
// FUNCTION: SHH 0x1031ff90 ?At@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEAAU?$IInstancePtr@UIInstance@@@@H@Z // FUNCTION: SHH360 0x823daca8
// FUNCTION: SHH 0x10320080 ?Erase@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEXPAU?$IInstancePtr@UIInstance@@@@0@Z // FUNCTION: SHH360 0x823e1df0
// FUNCTION: SHH 0x103201a0 ?Expand@?$TArray@U?$IInstancePtr@UIInstance@@@@@@AAEXH@Z // FUNCTION: SHH360 0x823e2f48
// FUNCTION: SHH 0x103204a0 ??$Add@PBQAUTScriptDef@@@?$TArray@PAUTScriptDef@@@@QAEXPBQAUTScriptDef@@0@Z // FUNCTION: SHH360 0x823e3098
// FUNCTION: SHH 0x103204e0 ?Clear@?$THash@PAUTScriptDef@@@@QAEXXZ // FUNCTION: SHH360 0x823dd2c0
// FUNCTION: SHH 0x10320730 ?Allocate@?$TArray@UTGMMeshSpec@@@@CAPAUTGMMeshSpec@@H@Z // FUNCTION: SHH360 0x823dad70
// FUNCTION: SHH 0x10320a10 ?Allocate@?$TArray@U?$IInstancePtr@UIInstance@@@@@@CAPAU?$IInstancePtr@UIInstance@@@@H@Z // FUNCTION: SHH360 0x823dad98
// FUNCTION: SHH 0x10320a60 ?FreeNode@?$THash@PAUTScriptDef@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x823dae80

template TScriptDef* THashString<TScriptDef*, 237>::Find(char const*)const ;
template TProperty* THashString<TProperty*, 1513>::Find(char const*)const ;
template THashString<TScriptDef*, 237>::~THashString();
template THashString<TProperty*, 1513>::~THashString();
template unsigned int THashString<TScriptDef*, 237>::HashKey(char const*)const ;
template void THashString<TScriptDef*, 237>::Clear();
template unsigned int THashString<TProperty*, 1513>::HashKey(char const*)const ;
template void THashString<TProperty*, 1513>::Clear();
template THashAllocator<TScriptDef*>::~THashAllocator();
template THashAllocator<TProperty*>::~THashAllocator();
template THashNode<TScriptDef*>* THashAllocator<TScriptDef*>::Free(THashNode<TScriptDef*>*);
template THashNode<TProperty*>* THashAllocator<TProperty*>::Free(THashNode<TProperty*>*);
template void TArray<TProperty*>::Reset();
template TArray<TPropertyInstanceInfo>::TArray();
template TArray<TPropertyInstanceInfo>::~TArray();
template void TArray<TPropertyInstanceInfo>::Reset();
template void TArray<TPropertyInstanceInfo>::OnHeapSwitch();
template void TArray<TPropertyInstanceInfo>::OnHeapReset();
template TArray<InstanceTemplates::TXMLPropertyTemplate>::TArray();
template TArray<InstanceTemplates::TXMLPropertyTemplate>::~TArray();
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::OnHeapSwitch();
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::OnHeapReset();
template bool TArray<TTypeInfoPrim>::Remove(int);
template void TArray<TScriptDef*>::Sort(int (__cdecl*)(TScriptDef* const*, TScriptDef* const*));
template int TArray<TGMMeshSpec>::Add(TGMMeshSpec const&);
template bool TArray<TGMMeshSpec>::Remove(int);
template bool TArray<IInstancePtr<IInstance> >::Remove(int);
template THash<TScriptDef*>::iterator::iterator(THash<TScriptDef*> const*);
template THash<TScriptDef*>::iterator THash<TScriptDef*>::iterator::operator++(int);
template THash<TScriptDef*>::iterator& THash<TScriptDef*>::iterator::operator++();
template void TArray<TTypeInfoPrim>::SetLength(int, TTypeInfoPrim const&);
template TTypeInfoPrim& TArray<TTypeInfoPrim>::At(int);
template TProperty_FlagBit*& TArray<TProperty_FlagBit*>::At(int);
template void TArray<TScriptDef*>::Reset();
template void TArray<TScriptDef*>::Sort(int, int, int (__cdecl*)(TScriptDef* const*, TScriptDef* const*));
template void THash<TScriptDef*>::SetDivisor(unsigned int);
template void TArray<TGMMeshSpec>::SetLength(int, TGMMeshSpec const&);
template TGMMeshSpec& TArray<TGMMeshSpec>::At(int);
template void TArray<TGMMeshSpec>::Expand(int);
template void TArray<TGMMeshSpec>::MoveToNewBuffer();
template void opt::Destroy<TGMMeshSpec*>(TGMMeshSpec*, TGMMeshSpec*);
template IInstancePtr<IInstance>& TArray<IInstancePtr<IInstance> >::At(int);
template void TArray<IInstancePtr<IInstance> >::Erase(IInstancePtr<IInstance>*, IInstancePtr<IInstance>*);
template void TArray<IInstancePtr<IInstance> >::Expand(int);
template void TArray<TScriptDef*>::Add<TScriptDef* const*>(TScriptDef* const*, TScriptDef* const*);
template void THash<TScriptDef*>::Clear();
template TGMMeshSpec* TArray<TGMMeshSpec>::Allocate(int);
template IInstancePtr<IInstance>* TArray<IInstancePtr<IInstance> >::Allocate(int);
template void THash<TScriptDef*>::FreeNode(THash<TScriptDef*>::THashNode*);
// FUNCTION: SHH 0x1031f050 ??_E?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823e7678
// FUNCTION: SHH 0x1031f5f0 ?Add@?$TArray@PAUTScriptDef@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x823e58d0
template void TArray<TScriptDef*>::Add(TArray<TScriptDef*> const&);
// FUNCTION: SHH 0x1031e1a0 ??4?$TArray@PAUTScriptDef@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x823e70d8
template TArray<TScriptDef*>& TArray<TScriptDef*>::operator=(TArray<TScriptDef*> const&);

// FUNCTION: SHH 0x1031e910 ?Add@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEHABU?$IInstancePtr@UIInstance@@@@@Z // FUNCTION: SHH360 0x823e56b0
template int TArray<IInstancePtr<IInstance> >::Add(IInstancePtr<IInstance> const&);
// FUNCTION: SHH 0x1031fce0 ?Erase@?$TArray@UTGMMeshSpec@@@@QAEXPAUTGMMeshSpec@@0@Z // FUNCTION: SHH360 0x823e1cf8
template void TArray<TGMMeshSpec>::Erase(TGMMeshSpec*, TGMMeshSpec*);
// FUNCTION: SHH 0x10320240 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIInstance@@@@@@AAEXXZ // FUNCTION: SHH360 0x823e1e98
template void TArray<IInstancePtr<IInstance> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10320840 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEXH@Z // FUNCTION: SHH360 0x823e2018
template void TArray<IInstancePtr<IInstance> >::SetAllocLength(int);
// FUNCTION: SHH 0x10320af0 ??$Move@PAU?$IInstancePtr@UIInstance@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIInstance@@@@00@Z // FUNCTION: SHH360 0x823dfc40
template void opt::Move<IInstancePtr<IInstance>*, IInstancePtr<IInstance>*>(IInstancePtr<IInstance>*, IInstancePtr<IInstance>*, IInstancePtr<IInstance>*);

// FUNCTION: SHH 0x1031e2b0 ??0?$THash@PAUTScriptDef@@@@QAE@I@Z // FUNCTION: SHH360 0x823dc7d0
template THash<TScriptDef*>::THash(unsigned int);

// FUNCTION: SHH 0x10319c20 ?NewProperty@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823e1930
template TProperty* TPropertyTemplateBase<TInstanceProperty_Instance, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::NewProperty()const ;
// FUNCTION: SHH 0x10319cb0 ?AddItem@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x823e6e28
template int TPropertyTemplateBase<TInstanceProperty_Instance, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10319d60 ?RemoveItem@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x823e4f20
template void TPropertyTemplateBase<TInstanceProperty_Instance, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10319da0 ?GetListLength@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UBEHQAX@Z // FUNCTION: SHH360 0x823dc1e0
template int TPropertyTemplateBase<TInstanceProperty_Instance, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10319de0 ?SetToDefault@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x823dc210
template void TPropertyTemplateBase<TInstanceProperty_Instance, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10319e80 ?Serialize@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823d93d0
template void TPropertyTemplateBase<TInstanceProperty_Instance, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10319f00 ?Constrain@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x823d9408
template void TPropertyTemplateBase<TInstanceProperty_Instance, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::Constrain(void*, short);
// FUNCTION: SHH 0x10319fb0 ?GetList@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MBEAAU?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAX@Z // FUNCTION: SHH360 0x823d94a8
template TArray<IInstancePtr<IInstance> >& TPropertyTemplateBase<TInstanceProperty_Instance, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::GetList(void* const)const ;
// FUNCTION: SHH 0x1031a010 ?GetData@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MBEAAU?$IInstancePtr@UIInstance@@@@QAXF@Z // FUNCTION: SHH360 0x823de7f8
template IInstancePtr<IInstance>& TPropertyTemplateBase<TInstanceProperty_Instance, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::GetData(void* const, short)const ;
// FUNCTION: SHH 0x1031a0d0 ?IsEqualItem@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x823de878
template bool TPropertyTemplateBase<TInstanceProperty_Instance, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x1031a440 ?NewProperty@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823e4f80
template TProperty* TPropertyTemplateBase<TInstanceProperty_Class, TTypeInfoPrim, TProperty, TTypeInfoPrim>::NewProperty()const ;
// FUNCTION: SHH 0x1031a4d0 ?AddItem@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x823e6e98
template int TPropertyTemplateBase<TInstanceProperty_Class, TTypeInfoPrim, TProperty, TTypeInfoPrim>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x1031a540 ?RemoveItem@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x823e2910
template void TPropertyTemplateBase<TInstanceProperty_Class, TTypeInfoPrim, TProperty, TTypeInfoPrim>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x1031a580 ?GetListLength@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UBEHQAX@Z // FUNCTION: SHH360 0x823dc268
template int TPropertyTemplateBase<TInstanceProperty_Class, TTypeInfoPrim, TProperty, TTypeInfoPrim>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x1031a5c0 ?SetToDefault@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x823d9568
template void TPropertyTemplateBase<TInstanceProperty_Class, TTypeInfoPrim, TProperty, TTypeInfoPrim>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x1031a620 ?Serialize@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823d95c0
template void TPropertyTemplateBase<TInstanceProperty_Class, TTypeInfoPrim, TProperty, TTypeInfoPrim>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x1031a6a0 ?Constrain@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x823d95f8
template void TPropertyTemplateBase<TInstanceProperty_Class, TTypeInfoPrim, TProperty, TTypeInfoPrim>::Constrain(void*, short);
// FUNCTION: SHH 0x1031a750 ?GetList@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@MBEAAU?$TArray@UTTypeInfoPrim@@@@QAX@Z // FUNCTION: SHH360 0x823d9698
template TArray<TTypeInfoPrim>& TPropertyTemplateBase<TInstanceProperty_Class, TTypeInfoPrim, TProperty, TTypeInfoPrim>::GetList(void* const)const ;
// FUNCTION: SHH 0x1031a7b0 ?GetData@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@MBEAAUTTypeInfoPrim@@QAXF@Z // FUNCTION: SHH360 0x823de948
template TTypeInfoPrim& TPropertyTemplateBase<TInstanceProperty_Class, TTypeInfoPrim, TProperty, TTypeInfoPrim>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x1031a870 ?IsEqualItem@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x823de9c8
template bool TPropertyTemplateBase<TInstanceProperty_Class, TTypeInfoPrim, TProperty, TTypeInfoPrim>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x1031abb0 ?NewProperty@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823e1988
template TProperty* TPropertyTemplateBase<TInstanceProperty_Mesh, TGMMeshSpec, TProperty_Resource, TString>::NewProperty()const ;
// FUNCTION: SHH 0x1031ac70 ?AddItem@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEHQAX0@Z // FUNCTION: SHH360 0x823e7f18
template int TPropertyTemplateBase<TInstanceProperty_Mesh, TGMMeshSpec, TProperty_Resource, TString>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x1031ad40 ?RemoveItem@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEXQAXF@Z // FUNCTION: SHH360 0x823e4fd8
template void TPropertyTemplateBase<TInstanceProperty_Mesh, TGMMeshSpec, TProperty_Resource, TString>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x1031ad80 ?GetListLength@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UBEHQAX@Z // FUNCTION: SHH360 0x823dc298
template int TPropertyTemplateBase<TInstanceProperty_Mesh, TGMMeshSpec, TProperty_Resource, TString>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x1031adc0 ?SetToDefault@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x823d9768
template void TPropertyTemplateBase<TInstanceProperty_Mesh, TGMMeshSpec, TProperty_Resource, TString>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x1031ae70 ?Serialize@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823d97c8
template void TPropertyTemplateBase<TInstanceProperty_Mesh, TGMMeshSpec, TProperty_Resource, TString>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x1031aef0 ?Constrain@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEXPAXF@Z // FUNCTION: SHH360 0x823d9800
template void TPropertyTemplateBase<TInstanceProperty_Mesh, TGMMeshSpec, TProperty_Resource, TString>::Constrain(void*, short);
// FUNCTION: SHH 0x1031afa0 ?GetList@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@MBEAAU?$TArray@UTGMMeshSpec@@@@QAX@Z // FUNCTION: SHH360 0x823d98a0
template TArray<TGMMeshSpec>& TPropertyTemplateBase<TInstanceProperty_Mesh, TGMMeshSpec, TProperty_Resource, TString>::GetList(void* const)const ;
// FUNCTION: SHH 0x1031b000 ?GetData@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@MBEAAUTGMMeshSpec@@QAXF@Z // FUNCTION: SHH360 0x823dea80
template TGMMeshSpec& TPropertyTemplateBase<TInstanceProperty_Mesh, TGMMeshSpec, TProperty_Resource, TString>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x1031b0c0 ?IsEqualItem@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x823deb00
template bool TPropertyTemplateBase<TInstanceProperty_Mesh, TGMMeshSpec, TProperty_Resource, TString>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x1031b420 ?NewProperty@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823e5038
template TProperty* TPropertyTemplateBase<TInstanceProperty_PathNodeGroups, int, TProperty, int>::NewProperty()const ;
// FUNCTION: SHH 0x1031b500 ?AddItem@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEHQAX0@Z // FUNCTION: SHH360 0x823e50b0
template int TPropertyTemplateBase<TInstanceProperty_PathNodeGroups, int, TProperty, int>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x1031b570 ?RemoveItem@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEXQAXF@Z // FUNCTION: SHH360 0x823e2970
template void TPropertyTemplateBase<TInstanceProperty_PathNodeGroups, int, TProperty, int>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x1031b5b0 ?GetListLength@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UBEHQAX@Z // FUNCTION: SHH360 0x823dc2c8
template int TPropertyTemplateBase<TInstanceProperty_PathNodeGroups, int, TProperty, int>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x1031b5f0 ?SetToDefault@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEXPAX0F@Z // FUNCTION: SHH360 0x823d9960
template void TPropertyTemplateBase<TInstanceProperty_PathNodeGroups, int, TProperty, int>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x1031b650 ?Serialize@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823d99c0
template void TPropertyTemplateBase<TInstanceProperty_PathNodeGroups, int, TProperty, int>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x1031b6d0 ?Constrain@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEXPAXF@Z // FUNCTION: SHH360 0x823d99f8
template void TPropertyTemplateBase<TInstanceProperty_PathNodeGroups, int, TProperty, int>::Constrain(void*, short);
// FUNCTION: SHH 0x1031b780 ?GetList@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@MBEAAU?$TArray@H@@QAX@Z // FUNCTION: SHH360 0x823d9a98
template TArray<int>& TPropertyTemplateBase<TInstanceProperty_PathNodeGroups, int, TProperty, int>::GetList(void* const)const ;
// FUNCTION: SHH 0x1031b7e0 ?GetData@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@MBEAAHQAXF@Z // FUNCTION: SHH360 0x823debd8
template int& TPropertyTemplateBase<TInstanceProperty_PathNodeGroups, int, TProperty, int>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x1031b8a0 ?IsEqualItem@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x823dec58
template bool TPropertyTemplateBase<TInstanceProperty_PathNodeGroups, int, TProperty, int>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x1031bc00 ?NewProperty@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823e5120
template TProperty* TPropertyTemplateBase<TInstanceProperty_Component, TString, TProperty, TString>::NewProperty()const ;
// FUNCTION: SHH 0x1031bcf0 ?AddItem@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x823e6f20
template int TPropertyTemplateBase<TInstanceProperty_Component, TString, TProperty, TString>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x1031bdb0 ?RemoveItem@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x823e51a0
template void TPropertyTemplateBase<TInstanceProperty_Component, TString, TProperty, TString>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x1031bdf0 ?GetListLength@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UBEHQAX@Z // FUNCTION: SHH360 0x823dc2f8
template int TPropertyTemplateBase<TInstanceProperty_Component, TString, TProperty, TString>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x1031be30 ?SetToDefault@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x823d9b58
template void TPropertyTemplateBase<TInstanceProperty_Component, TString, TProperty, TString>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x1031bee0 ?Serialize@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823d9bb8
template void TPropertyTemplateBase<TInstanceProperty_Component, TString, TProperty, TString>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x1031bf60 ?Constrain@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x823d9bf0
template void TPropertyTemplateBase<TInstanceProperty_Component, TString, TProperty, TString>::Constrain(void*, short);
// FUNCTION: SHH 0x1031c010 ?GetList@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@MBEAAU?$TArray@UTString@@@@QAX@Z // FUNCTION: SHH360 0x823d9c90
template TArray<TString>& TPropertyTemplateBase<TInstanceProperty_Component, TString, TProperty, TString>::GetList(void* const)const ;
// FUNCTION: SHH 0x1031c070 ?GetData@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@MBEAAUTString@@QAXF@Z // FUNCTION: SHH360 0x823ded08
template TString& TPropertyTemplateBase<TInstanceProperty_Component, TString, TProperty, TString>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x1031c130 ?IsEqualItem@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x823ded88
template bool TPropertyTemplateBase<TInstanceProperty_Component, TString, TProperty, TString>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x1031e330 ?Insert@?$THash@PAUTScriptDef@@@@QAE_NIPAUTScriptDef@@@Z // FUNCTION: SHH360 0x823dc828
template bool THash<TScriptDef*>::Insert(unsigned int, TScriptDef*);
// FUNCTION: SHH 0x1031eb20 ??$rtti_cast@UTInstanceProperty_Instance@@@@YAPAUTInstanceProperty_Instance@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823dcc18
template TInstanceProperty_Instance* rtti_cast<TInstanceProperty_Instance>(TRTTI*);
// FUNCTION: SHH 0x1031ecb0 ??$rtti_cast@UTInstanceProperty_Class@@@@YAPAUTInstanceProperty_Class@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823dcc88
template TInstanceProperty_Class* rtti_cast<TInstanceProperty_Class>(TRTTI*);
// FUNCTION: SHH 0x1031eec0 ??$rtti_cast@UTInstanceProperty_Mesh@@@@YAPAUTInstanceProperty_Mesh@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823dccf8
template TInstanceProperty_Mesh* rtti_cast<TInstanceProperty_Mesh>(TRTTI*);
// FUNCTION: SHH 0x1031ef30 ??$rtti_cast@UTInstanceProperty_PathNodeGroups@@@@YAPAUTInstanceProperty_PathNodeGroups@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823dcd68
template TInstanceProperty_PathNodeGroups* rtti_cast<TInstanceProperty_PathNodeGroups>(TRTTI*);
// FUNCTION: SHH 0x1031efa0 ??$rtti_cast@UTInstanceProperty_Component@@@@YAPAUTInstanceProperty_Component@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823dcdd8
template TInstanceProperty_Component* rtti_cast<TInstanceProperty_Component>(TRTTI*);
// FUNCTION: SHH 0x10320580 ?SetAllocLength@?$TArray@UTGMMeshSpec@@@@QAEXH@Z // FUNCTION: SHH360 0x823e30d8
template void TArray<TGMMeshSpec>::SetAllocLength(int);
// FUNCTION: SHH 0x103179f0 ??_G?$THash@PAUTScriptDef@@@@QAEPAXI@Z // FUNCTION: SHH360 0x823e2778

// FUNCTION: SHH 0x10320320 ??$WriteArrayHeader@UTTypeInfoPrim@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTTypeInfoPrim@@@@@Z // FUNCTION: SHH360 0x823dd130
// FUNCTION: SHH 0x103203e0 ??$WriteArrayHeader@UTGMMeshSpec@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTGMMeshSpec@@@@@Z // FUNCTION: SHH360 0x823dd1f8
// FUNCTION: SHH 0x10320780 ??$UninitializedCopy@PAUTGMMeshSpec@@PAU1@@opt@@YAXPAUTGMMeshSpec@@00@Z // FUNCTION: SHH360 0x823e1fe8
// FUNCTION: SHH 0x10320b90 ??$MoveOpt@PAUTGMMeshSpec@@PAU1@@detail@opt@@YAXPAUTGMMeshSpec@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x823dfcb0
#include "TPropertyTemplates.h"
// FUNCTION: SHH 0x1031e600 ??$rtti_cast@$$CBUTProperty_Controller@@@@YAPBUTProperty_Controller@@PBUTRTTI@@@Z // FUNCTION: SHH360 0x823dc9f8
template TProperty_Controller const* rtti_cast<TProperty_Controller const >(TRTTI const*);

// FUNCTION: SHH 0x1031c790 ?OnMapUnload@?$THashString@PAUTProperty@@$0FOJ@@@QAEXXZ // FUNCTION: SHH360 0x823dc4b8
template void THashString<TProperty*, 1513>::OnMapUnload();
// FUNCTION: SHH 0x10317a60 ??_GTScriptDef@@UAEPAXI@Z // FUNCTION: SHH360 0x823e86e8

// FUNCTION: SHH 0x1031c250 ??0?$THashString@PAUTScriptDef@@$0ON@@@QAE@_NH@Z // FUNCTION: SHH360 0x823dee60
template THashString<TScriptDef*, 237>::THashString(bool, int);
// FUNCTION: SHH 0x1031c630 ??0?$THashString@PAUTProperty@@$0FOJ@@@QAE@_NH@Z // FUNCTION: SHH360 0x823df1b8
template THashString<TProperty*, 1513>::THashString(bool, int);
// FUNCTION: SHH 0x1031d350 ?Allocate@?$THashAllocator@PAUTScriptDef@@@@QAEPAU?$THashNode@PAUTScriptDef@@@@XZ // FUNCTION: SHH360 0x823da1a8
template THashNode<TScriptDef*>* THashAllocator<TScriptDef*>::Allocate();
// FUNCTION: SHH 0x1031d470 ?Allocate@?$THashAllocator@PAUTProperty@@@@QAEPAU?$THashNode@PAUTProperty@@@@XZ // FUNCTION: SHH360 0x823da238
template THashNode<TProperty*>* THashAllocator<TProperty*>::Allocate();
// FUNCTION: SHH 0x1031d5b0 ?PreAllocate@?$THashAllocator@PAUTScriptDef@@@@QAEXH@Z // FUNCTION: SHH360 0x823da2b8
template void THashAllocator<TScriptDef*>::PreAllocate(int);
// FUNCTION: SHH 0x1031d830 ?PreAllocate@?$THashAllocator@PAUTProperty@@@@QAEXH@Z // FUNCTION: SHH360 0x823da3f8
template void THashAllocator<TProperty*>::PreAllocate(int);
// FUNCTION: SHH 0x1031e3c0 ?Find@?$THash@PAUTScriptDef@@@@QAEPAUTScriptDef@@I@Z // FUNCTION: SHH360 0x823e2bf0
template TScriptDef* THash<TScriptDef*>::Find(unsigned int);
// FUNCTION: SHH 0x1031f970 ?FindItem@?$THash@PAUTScriptDef@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x823e1c70
template THash<TScriptDef*>::iterator THash<TScriptDef*>::FindItem(unsigned int)const ;
// FUNCTION: SHH 0x1031fa30 ?AllocNode@?$THash@PAUTScriptDef@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x823dab98
template THash<TScriptDef*>::THashNode* THash<TScriptDef*>::AllocNode();
// FUNCTION: SHH 0x10317aa0 ??1TXMLPropertyTemplateContainer@InstanceTemplates@@QAE@XZ // FUNCTION: SHH360 0x823e7930
// FUNCTION: SHH 0x1031c470 ?Insert@?$THashString@PAUTScriptDef@@$0ON@@@QAEXPBDPAUTScriptDef@@@Z // FUNCTION: SHH360 0x823dc3b0
// FUNCTION: SHH 0x1031c9a0 ?Insert@?$THashString@PAUTProperty@@$0FOJ@@@QAEXPBDPAUTProperty@@@Z // FUNCTION: SHH360 0x823dc600
// FUNCTION: SHH 0x1031e450 ?OnMapUnload@?$THash@PAUTScriptDef@@@@QAEXXZ // FUNCTION: SHH360 0x823dc8d8
// FUNCTION: SHH 0x1031eb90 ??$?6UTTypeInfoPrim@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTTypeInfoPrim@@@@@Z // FUNCTION: SHH360 0x823e7468
// FUNCTION: SHH 0x1031ed20 ??$?6UTGMMeshSpec@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTGMMeshSpec@@@@@Z // FUNCTION: SHH360 0x823e7fd8
// FUNCTION: SHH 0x10320c70 ??$placement_new@UTGMMeshSpec@@U1@@@YAPAUTGMMeshSpec@@PAXABU0@@Z // FUNCTION: SHH360 0x823dd4f8

// FUNCTION: SHH360 0x823d7b40 ??0TPropertyInstanceInfo@@QAA@PAUTProperty@@PAX@Z
// FUNCTION: SHH360 0x823d7b50 ??0TTimeProfile@TScriptDef@@QAA@XZ
// FUNCTION: SHH360 0x823d7b68 ?GetRTTIName@TProperty_Flags@@SAPBDXZ
// FUNCTION: SHH360 0x823d7b78 ??1?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAA@XZ
// FUNCTION: SHH360 0x823d7b90 ??1?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAA@XZ
// FUNCTION: SHH360 0x823d7b98 ??0TProperty_Resource@@QAA@XZ
// FUNCTION: SHH360 0x823d7c08 ?GetRTTIName@TProperty_Resource@@SAPBDXZ
// FUNCTION: SHH360 0x823d7c18 ?GetTypeName@TProperty_Resource@@UAAPBDXZ
// FUNCTION: SHH360 0x823d7c28 ??1TProperty_Resource@@UAA@XZ
// FUNCTION: SHH360 0x823d7c38 ?GetPropTypeName@TProperty_Resource@@UBAPBDXZ
// FUNCTION: SHH360 0x823d7c48 ?GetPropType@TProperty_Resource@@UBAIXZ
// FUNCTION: SHH360 0x823d7c50 ??_GTProperty_Resource@@UAAPAXI@Z
// FUNCTION: SHH360 0x823d7cb0 ??1?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAA@XZ
// FUNCTION: SHH360 0x823d7cc0 ??1?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAA@XZ
// FUNCTION: SHH360 0x823d7cc8 ??1?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAA@XZ
// FUNCTION: SHH360 0x823d7cd0 ??1?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAA@XZ
// FUNCTION: SHH360 0x823d7ce0 ??1?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAA@XZ
// FUNCTION: SHH360 0x823d7ce8 ??1?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAA@XZ
// FUNCTION: SHH360 0x823d8c78 ??0?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@QAA@XZ
// FUNCTION: SHH360 0x823d8cb8 ?GetTypeName@TProperty@@UAAPBDXZ
// FUNCTION: SHH360 0x823d8cc8 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAAXPAX0F@Z
// FUNCTION: SHH360 0x823d8d28 ?Serialize@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAAXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH360 0x823d8d60 ?Constrain@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAAXPAXF@Z
// FUNCTION: SHH360 0x823d8e70 ??0?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823d8eb0 ??8TMatrix4@@QBA_NABU0@@Z
// FUNCTION: SHH360 0x823d8fc8 ?GetRTTIName@TProperty_Transform@@SAPBDXZ
// FUNCTION: SHH360 0x823d8fd8 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAAXPAX0F@Z
// FUNCTION: SHH360 0x823d9030 ?Serialize@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAAXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH360 0x823d9068 ?Constrain@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAAXPAXF@Z
// FUNCTION: SHH360 0x823d9178 ??0?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823d91c8 ?GetRTTIName@TProperty_ResourceString@@SAPBDXZ
// FUNCTION: SHH360 0x823d91d8 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAAXPAX0F@Z
// FUNCTION: SHH360 0x823d9238 ?Serialize@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAAXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH360 0x823d9270 ?Constrain@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAAXPAXF@Z
// FUNCTION: SHH360 0x823d9380 ??0?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823d93c0 ?GetRTTIName@TInstanceProperty_Instance@@SAPBDXZ
// FUNCTION: SHH360 0x823d9518 ??0?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823d9558 ?GetRTTIName@TInstanceProperty_Class@@SAPBDXZ
// FUNCTION: SHH360 0x823d9708 ??0?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@QAA@XZ
// FUNCTION: SHH360 0x823d9758 ?GetRTTIName@TInstanceProperty_Mesh@@SAPBDXZ
// FUNCTION: SHH360 0x823d9910 ??0?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@QAA@XZ
// FUNCTION: SHH360 0x823d9950 ?GetRTTIName@TInstanceProperty_PathNodeGroups@@SAPBDXZ
// FUNCTION: SHH360 0x823d9b08 ??0?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823d9b48 ?GetRTTIName@TInstanceProperty_Component@@SAPBDXZ
// FUNCTION: SHH360 0x823d9d00 ??_E?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAAPAXI@Z
// FUNCTION: SHH360 0x823d9d50 ??_G?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823d9da0 ??_E?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823da040 ?Compare@?$THashString@PAUTScriptDef@@$0ON@@@QBA_NPBD0@Z
// FUNCTION: SHH360 0x823da130 ?Compare@?$THashString@PAUTProperty@@$0FOJ@@@QBA_NPBD0@Z
// FUNCTION: SHH360 0x823da190 ??0?$THashNode@PAUTScriptDef@@@@QAA@XZ
// FUNCTION: SHH360 0x823da220 ??0?$THashNode@PAUTProperty@@@@QAA@XZ
// FUNCTION: SHH360 0x823da628 ??0?$IInstancePtr@UIInstance@@@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x823da638 ??0?$TArray@PAUTProperty_FlagBit@@@@QAA@XZ
// FUNCTION: SHH360 0x823da690 ?OnHeapSwitch@?$TArray@PAUTProperty_FlagBit@@@@UAAXXZ
// FUNCTION: SHH360 0x823da6c0 ?Length@?$TArray@UTGMMeshSpec@@@@QBAHXZ
// FUNCTION: SHH360 0x823da6c8 ?Length@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QBAHXZ
// FUNCTION: SHH360 0x823da6d0 ?second@iterator@?$THash@PAUTScriptDef@@@@QBAAAPAUTScriptDef@@XZ
// FUNCTION: SHH360 0x823da6e0 ??8iterator@?$THash@PAUTScriptDef@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x823da710 ?IsPtrType@?$type_utils@UTMatrix4@@@@SA_NXZ
// FUNCTION: SHH360 0x823da718 ?IsInGlobalHeap@?$type_utils@UTMatrix4@@@@SA_NABUTMatrix4@@@Z
// FUNCTION: SHH360 0x823da720 ?IsPtrType@?$type_utils@UTGMMeshSpec@@@@SA_NXZ
// FUNCTION: SHH360 0x823da728 ?IsInGlobalHeap@?$type_utils@UTGMMeshSpec@@@@SA_NABUTGMMeshSpec@@@Z
// FUNCTION: SHH360 0x823da730 ?IsPtrType@?$type_utils@U?$IInstancePtr@UIInstance@@@@@@SA_NXZ
// FUNCTION: SHH360 0x823da738 ?IsInGlobalHeap@?$type_utils@U?$IInstancePtr@UIInstance@@@@@@SA_NABU?$IInstancePtr@UIInstance@@@@@Z
// FUNCTION: SHH360 0x823da740 ??0iterator@?$THash@PAUTScriptDef@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x823da7f0 ?Begin@?$TArray@UTPropertyInstanceInfo@@@@QAAPAUTPropertyInstanceInfo@@XZ
// FUNCTION: SHH360 0x823da880 ?GetPtr@?$IInstancePtr@UIInstance@@@@QBAPAUIInstance@@XZ
// FUNCTION: SHH360 0x823da888 ?Begin@?$TArray@PAUTProperty_FlagBit@@@@QAAPAPAUTProperty_FlagBit@@XZ
// FUNCTION: SHH360 0x823da918 ?At@?$TArray@UTControllerHandler@@@@QBAABUTControllerHandler@@H@Z
// FUNCTION: SHH360 0x823da9a0 ?Begin@?$TArray@PAUTScriptDef@@@@QBAPBQAUTScriptDef@@XZ
// FUNCTION: SHH360 0x823da9a8 ?End@?$TArray@PAUTScriptDef@@@@QBAPBQAUTScriptDef@@XZ
// FUNCTION: SHH360 0x823dabe0 ?Begin@?$TArray@UTGMMeshSpec@@@@QAAPAUTGMMeshSpec@@XZ
// FUNCTION: SHH360 0x823dabe8 ?End@?$TArray@UTGMMeshSpec@@@@QAAPAUTGMMeshSpec@@XZ
// FUNCTION: SHH360 0x823dac88 ?Begin@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAAPAU?$IInstancePtr@UIInstance@@@@XZ
// FUNCTION: SHH360 0x823dac90 ?End@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAAPAU?$IInstancePtr@UIInstance@@@@XZ
// FUNCTION: SHH360 0x823dad30 ??0iterator@?$THash@PAUTScriptDef@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x823dad40 ?IsPtrType@?$type_utils@UTPropertyInstanceInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x823dad48 ?IsInGlobalHeap@?$type_utils@UTPropertyInstanceInfo@@@@SA_NABUTPropertyInstanceInfo@@@Z
// FUNCTION: SHH360 0x823dad50 ?Length@?$TArray@UTPropertyInstanceInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x823dad58 ??$DestroyOpt@PAUTPropertyInstanceInfo@@@detail@opt@@YAXPAUTPropertyInstanceInfo@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823dad60 ?Length@?$TArray@PAUTProperty_FlagBit@@@@QBAHXZ
// FUNCTION: SHH360 0x823dad68 ??$DestroyOpt@PAPAUTProperty_FlagBit@@@detail@opt@@YAXPAPAUTProperty_FlagBit@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x823dadc0 ??_GTGMMeshSpec@@QAAPAXI@Z
// FUNCTION: SHH360 0x823dae18 ??_G?$IInstancePtr@UIInstance@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x823dae58 ?Allocate@?$TArray@UTPropertyInstanceInfo@@@@CAPAUTPropertyInstanceInfo@@H@Z
// FUNCTION: SHH360 0x823daf08 ??$placement_new@U?$IInstancePtr@UIInstance@@@@U1@@@YAPAU?$IInstancePtr@UIInstance@@@@PAXABU0@@Z
// FUNCTION: SHH360 0x823daf28 ??$placement_new@UTPropertyInstanceInfo@@U1@@@YAPAUTPropertyInstanceInfo@@PAXABU0@@Z
// FUNCTION: SHH360 0x823daf50 ?GetTypeInfo@TProperty@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823daf88 ?GetParentTypeInfo@TProperty@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823daff8 ??0?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@QAA@XZ
// FUNCTION: SHH360 0x823db038 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@MAAXAAUTArchive@@AAI@Z
// FUNCTION: SHH360 0x823db050 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@MAAXAAUTArchive@@PAX1@Z
// FUNCTION: SHH360 0x823db098 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@MAAXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH360 0x823db0e8 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@MAAXPAXF@Z
// FUNCTION: SHH360 0x823db130 ?Capacity@?$TArray@I@@QBAHXZ
// FUNCTION: SHH360 0x823db138 ??1?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@UAA@XZ
// FUNCTION: SHH360 0x823db140 ??_G?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823db200 ??0?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x823db240 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@MAAXAAUTArchive@@AAUTMatrix4@@@Z
// FUNCTION: SHH360 0x823db248 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@MAAXAAUTArchive@@PAX1@Z
// FUNCTION: SHH360 0x823db290 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@MAAXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH360 0x823db2e0 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@MAAXPAXF@Z
// FUNCTION: SHH360 0x823db328 ?Capacity@?$TArray@UTMatrix4@@@@QBAHXZ
// FUNCTION: SHH360 0x823db330 ??1?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@UAA@XZ
// FUNCTION: SHH360 0x823db338 ??_E?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823db488 ?GetParentTypeInfo@TProperty_Resource@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823db4f8 ??0?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x823db548 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@MAAXAAUTArchive@@AAUTString@@@Z
// FUNCTION: SHH360 0x823db558 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@MAAXAAUTArchive@@PAX1@Z
// FUNCTION: SHH360 0x823db5a0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@MAAXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH360 0x823db5f0 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@MAAXPAXF@Z
// FUNCTION: SHH360 0x823db638 ?Capacity@?$TArray@UTString@@@@QBAHXZ
// FUNCTION: SHH360 0x823db640 ??1?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@UAA@XZ
// FUNCTION: SHH360 0x823db650 ??_E?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823db6b0 ?GetRTTI@TInstanceProperty_Instance@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823db6e8 ??0?$TPropertyValueTemplate@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x823db728 ??1?$TPropertyValueTemplate@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UAA@XZ
// FUNCTION: SHH360 0x823db780 ?GetRTTI@TInstanceProperty_Class@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823db7b8 ??0?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x823db8e8 ?Capacity@?$TArray@UTTypeInfoPrim@@@@QBAHXZ
// FUNCTION: SHH360 0x823db8f0 ??1?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@UAA@XZ
// FUNCTION: SHH360 0x823db948 ?GetRTTI@TInstanceProperty_Mesh@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823dbbd0 ?Capacity@?$TArray@UTGMMeshSpec@@@@QBAHXZ
// FUNCTION: SHH360 0x823dbbd8 ??1?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@UAA@XZ
// FUNCTION: SHH360 0x823dbc48 ?GetRTTI@TInstanceProperty_PathNodeGroups@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823dbc80 ??0?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@QAA@XZ
// FUNCTION: SHH360 0x823dbdb8 ??1?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@UAA@XZ
// FUNCTION: SHH360 0x823dbe10 ?GetRTTI@TInstanceProperty_Component@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823dbe48 ??0?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x823dbf78 ??1?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@UAA@XZ
// FUNCTION: SHH360 0x823dc038 ?GetListLength@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UBAHQAX@Z
// FUNCTION: SHH360 0x823dc068 ?GetListLength@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UBAHQAX@Z
// FUNCTION: SHH360 0x823dc098 ?GetListLength@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UBAHQAX@Z
// FUNCTION: SHH360 0x823dc708 ??0?$THashAllocator@PAUTScriptDef@@@@QAA@H@Z
// FUNCTION: SHH360 0x823dc758 ??0?$THashAllocator@PAUTProperty@@@@QAA@H@Z
// FUNCTION: SHH360 0x823dc7a8 ??A?$TArray@UTTypeInfoPrim@@@@QAAAAUTTypeInfoPrim@@H@Z
// FUNCTION: SHH360 0x823dc7b0 ??A?$TArray@PAUTProperty_FlagBit@@@@QAAAAPAUTProperty_FlagBit@@H@Z
// FUNCTION: SHH360 0x823dc7b8 ??A?$TArray@UTControllerHandler@@@@QBAABUTControllerHandler@@H@Z
// FUNCTION: SHH360 0x823dca68 ??A?$TArray@UTGMMeshSpec@@@@QAAAAUTGMMeshSpec@@H@Z
// FUNCTION: SHH360 0x823dcbc0 ??A?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAAAAU?$IInstancePtr@UIInstance@@@@H@Z
// FUNCTION: SHH360 0x823dcbc8 ??$?8UIInstance@@U0@@@YA_NABU?$IInstancePtr@UIInstance@@@@0@Z
// FUNCTION: SHH360 0x823dce98 ?End@?$TArray@UTPropertyInstanceInfo@@@@QAAPAUTPropertyInstanceInfo@@XZ
// FUNCTION: SHH360 0x823dceb0 ??$Destroy@PAUTPropertyInstanceInfo@@@opt@@YAXPAUTPropertyInstanceInfo@@0@Z
// FUNCTION: SHH360 0x823dceb8 ??$WriteArrayHeader@I@detail@@YAXAAUTArchive@@ABU?$TArray@I@@@Z
// FUNCTION: SHH360 0x823dcf80 ?End@?$TArray@PAUTProperty_FlagBit@@@@QAAPAPAUTProperty_FlagBit@@XZ
// FUNCTION: SHH360 0x823dcf98 ??$Destroy@PAPAUTProperty_FlagBit@@@opt@@YAXPAPAUTProperty_FlagBit@@0@Z
// FUNCTION: SHH360 0x823dcfa0 ??$WriteArrayHeader@UTString@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTString@@@@@Z
// FUNCTION: SHH360 0x823dd068 ??$WriteArrayHeader@UTMatrix4@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTMatrix4@@@@@Z
// FUNCTION: SHH360 0x823dd388 ??$DestroyOpt@PAUTGMMeshSpec@@@detail@opt@@YAXPAUTGMMeshSpec@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823dd3d8 ??$DestroyOpt@PAU?$IInstancePtr@UIInstance@@@@@detail@opt@@YAXPAU?$IInstancePtr@UIInstance@@@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823dd3e0 ??$UninitializedCopyOpt@PAU?$IInstancePtr@UIInstance@@@@PAU1@@detail@opt@@YAXPAU?$IInstancePtr@UIInstance@@@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823dd410 ?Erase@?$TArray@UTPropertyInstanceInfo@@@@QAAXPAUTPropertyInstanceInfo@@0@Z
// FUNCTION: SHH360 0x823dd4c0 ??$UninitializedCopyOpt@PAUTPropertyInstanceInfo@@PAU1@@detail@opt@@YAXPAUTPropertyInstanceInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823dd510 ??$MoveOpt@PAU?$IInstancePtr@UIInstance@@@@PAU1@@detail@opt@@YAXPAU?$IInstancePtr@UIInstance@@@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823dd540 ??$MoveOpt@PAUTPropertyInstanceInfo@@PAU1@@detail@opt@@YAXPAUTPropertyInstanceInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823dd578 ??0?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@QAA@XZ
// FUNCTION: SHH360 0x823dd5b8 ??1?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@UAA@XZ
// FUNCTION: SHH360 0x823dd5c0 ??_E?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@UAAPAXI@Z
// FUNCTION: SHH360 0x823dd610 ??0?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823dd650 ??1?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAA@XZ
// FUNCTION: SHH360 0x823dd658 ??_E?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823dd6a8 ??0?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823dd6f8 ??1?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAA@XZ
// FUNCTION: SHH360 0x823dd708 ??_E?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823dd768 ??0?$TPropertyTemplateValue@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823dd800 ??0?$TPropertyTemplateSerialize@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823dd840 ??1?$TPropertyTemplateSerialize@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAA@XZ
// FUNCTION: SHH360 0x823dd8e8 ??1?$TPropertyTemplateSerialize@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAA@XZ
// FUNCTION: SHH360 0x823dd958 ??0?$TPropertyTemplateSerialize@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@QAA@XZ
// FUNCTION: SHH360 0x823dd998 ??1?$TPropertyTemplateSerialize@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAA@XZ
// FUNCTION: SHH360 0x823dd9f0 ??0?$TPropertyTemplateSerialize@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823dda30 ??1?$TPropertyTemplateSerialize@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAA@XZ
// FUNCTION: SHH360 0x823defb8 ??_G?$THashAllocator@PAUTScriptDef@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x823df310 ??_G?$THashAllocator@PAUTProperty@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x823df760 ??1?$TArray@PAUTProperty_FlagBit@@@@UAA@XZ
// FUNCTION: SHH360 0x823df7d8 ?OnHeapReset@?$TArray@PAUTProperty_FlagBit@@@@UAAXXZ
// FUNCTION: SHH360 0x823df910 ??_G?$TArray@PAUTProperty_FlagBit@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823dfa10 ?Purge@?$THash@PAUTScriptDef@@@@QAAXXZ
// FUNCTION: SHH360 0x823dfa50 ?MoveToNewBuffer@?$TArray@UTMatrix4@@@@AAAXXZ
// FUNCTION: SHH360 0x823dfb28 ??$Destroy@PAU?$IInstancePtr@UIInstance@@@@@opt@@YAXPAU?$IInstancePtr@UIInstance@@@@0@Z
// FUNCTION: SHH360 0x823dfb30 ??$UninitializedCopy@PAU?$IInstancePtr@UIInstance@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIInstance@@@@00@Z
// FUNCTION: SHH360 0x823dfb60 ??$UninitializedCopy@PAUTPropertyInstanceInfo@@PAU1@@opt@@YAXPAUTPropertyInstanceInfo@@00@Z
// FUNCTION: SHH360 0x823dfba0 ??$UninitializedCopyOpt@PAUTGMMeshSpec@@PAU1@@detail@opt@@YAXPAUTGMMeshSpec@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823dfc70 ??$Move@PAUTPropertyInstanceInfo@@PAU1@@opt@@YAXPAUTPropertyInstanceInfo@@00@Z
// FUNCTION: SHH360 0x823dfd58 ??0?$TPropertyValueTemplate@UTProperty_Flags@@IU?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@@@QAA@XZ
// FUNCTION: SHH360 0x823dfd98 ?GetValue@?$TPropertyValueTemplate@UTProperty_Flags@@IU?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@@@UBAIQAXF@Z
// FUNCTION: SHH360 0x823dfe38 ?SetValue@?$TPropertyValueTemplate@UTProperty_Flags@@IU?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@@@UAAXPAXABIF@Z
// FUNCTION: SHH360 0x823dfe80 ??1?$TPropertyValueTemplate@UTProperty_Flags@@IU?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@@@UAA@XZ
// FUNCTION: SHH360 0x823dfe88 ??_G?$TPropertyValueTemplate@UTProperty_Flags@@IU?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823dfed8 ??0?$TPropertyValueTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x823dff18 ?SetValue@?$TPropertyValueTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@UAAXPAXABUTMatrix4@@F@Z
// FUNCTION: SHH360 0x823dff78 ?GetValue@?$TPropertyValueTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@UBA?AUTMatrix4@@QAXF@Z
// FUNCTION: SHH360 0x823e0090 ??1?$TPropertyValueTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@UAA@XZ
// FUNCTION: SHH360 0x823e0098 ??_E?$TPropertyValueTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823e00e8 ??0?$TPropertyValueTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x823e0138 ?GetValue@?$TPropertyValueTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@UBA?AUTString@@QAXF@Z
// FUNCTION: SHH360 0x823e0218 ?SetValue@?$TPropertyValueTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@UAAXPAXABUTString@@F@Z
// FUNCTION: SHH360 0x823e0260 ??1?$TPropertyValueTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@UAA@XZ
// FUNCTION: SHH360 0x823e0270 ??_E?$TPropertyValueTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823e0538 ??0?$TPropertyValueTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x823e0680 ??1?$TPropertyValueTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@UAA@XZ
// FUNCTION: SHH360 0x823e06d8 ??0TInstanceProperty_Mesh@@QAA@XZ
// FUNCTION: SHH360 0x823e08d0 ??0TInstanceProperty_MapMesh@@QAA@XZ
// FUNCTION: SHH360 0x823e0930 ?GetRTTIName@TInstanceProperty_MapMesh@@SAPBDXZ
// FUNCTION: SHH360 0x823e0958 ?GetRTTI@TInstanceProperty_MapMesh@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823e0aa0 ??0?$TPropertyValueTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateSerialize@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@QAA@XZ
// FUNCTION: SHH360 0x823e0bc8 ??1?$TPropertyValueTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateSerialize@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@UAA@XZ
// FUNCTION: SHH360 0x823e0c20 ??0?$TPropertyValueTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x823e0d88 ??1?$TPropertyValueTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@UAA@XZ
// FUNCTION: SHH360 0x823e1a20 ?Remove@?$TArray@I@@QAA_NH@Z
// FUNCTION: SHH360 0x823e1ae0 ??1?$THash@PAUTScriptDef@@@@QAA@XZ
// FUNCTION: SHH360 0x823e1b20 ?Remove@?$TArray@UTMatrix4@@@@QAA_NH@Z
// FUNCTION: SHH360 0x823e1b80 ?end@?$THash@PAUTScriptDef@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x823e1bc8 ?SetLength@?$TArray@I@@QAAXHABI@Z
// FUNCTION: SHH360 0x823e1f30 ?MoveToNewBuffer@?$TArray@UTPropertyInstanceInfo@@@@AAAXXZ
// FUNCTION: SHH360 0x823e1fd0 ?Reserve@?$TArray@PAUTScriptDef@@@@QAAXH@Z
// FUNCTION: SHH360 0x823e2150 ?SetAllocLength@?$TArray@UTPropertyInstanceInfo@@@@QAAXH@Z
// FUNCTION: SHH360 0x823e2298 ??$Move@PAUTGMMeshSpec@@PAU1@@opt@@YAXPAUTGMMeshSpec@@00@Z
// FUNCTION: SHH360 0x823e22c8 ??0?$TPropertyTemplate@UTProperty_Flags@@IUTProperty@@I@@QAA@XZ
// FUNCTION: SHH360 0x823e2308 ??1?$TPropertyTemplate@UTProperty_Flags@@IUTProperty@@I@@UAA@XZ
// FUNCTION: SHH360 0x823e2310 ??_E?$TPropertyTemplate@UTProperty_Flags@@IUTProperty@@I@@UAAPAXI@Z
// FUNCTION: SHH360 0x823e2360 ??0?$TPropertyTemplate@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823e23a0 ??1?$TPropertyTemplate@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAA@XZ
// FUNCTION: SHH360 0x823e23a8 ??_E?$TPropertyTemplate@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823e23f8 ??0?$TPropertyTemplate@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823e2448 ??1?$TPropertyTemplate@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAA@XZ
// FUNCTION: SHH360 0x823e2458 ??_G?$TPropertyTemplate@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823e24b8 ??0?$TPropertyTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823e2648 ??0?$TPropertyTemplate@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@QAA@XZ
// FUNCTION: SHH360 0x823e2688 ??1?$TPropertyTemplate@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAA@XZ
// FUNCTION: SHH360 0x823e26e0 ??0?$TPropertyTemplate@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823e2720 ??1?$TPropertyTemplate@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAA@XZ
// FUNCTION: SHH360 0x823e27e0 ?AddItem@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAAHQAX0@Z
// FUNCTION: SHH360 0x823e2850 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAAXQAXF@Z
// FUNCTION: SHH360 0x823e28b0 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAAXQAXF@Z
// FUNCTION: SHH360 0x823e29d0 ??$?6I@@YAAAUTArchive@@AAU0@AAU?$TArray@I@@@Z
// FUNCTION: SHH360 0x823e2c80 ?Add@?$TArray@UTMatrix4@@@@QAAHABUTMatrix4@@@Z
// FUNCTION: SHH360 0x823e2ff0 ?Expand@?$TArray@UTPropertyInstanceInfo@@@@AAAXH@Z
// FUNCTION: SHH360 0x823e31d0 ??0TProperty_Flags@@QAA@XZ
// FUNCTION: SHH360 0x823e3250 ?GetTypeName@TProperty_Flags@@UAAPBDXZ
// FUNCTION: SHH360 0x823e3260 ?GetPropType@TProperty_Flags@@UBAIXZ
// FUNCTION: SHH360 0x823e3268 ?GetPropTypeName@TProperty_Flags@@UBAPBDXZ
// FUNCTION: SHH360 0x823e3278 ?GetBits@TProperty_Flags@@UAAPAU?$TArray@PAUTProperty_FlagBit@@@@XZ
// FUNCTION: SHH360 0x823e3280 ?GetUninitValue@TProperty_Flags@@UBAIXZ
// FUNCTION: SHH360 0x823e3350 ?GetParentTypeInfo@TProperty_Flags@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823e3388 ??0TProperty_Flags@@QAA@PBDH@Z
// FUNCTION: SHH360 0x823e3400 ??1TProperty_Flags@@UAA@XZ
// FUNCTION: SHH360 0x823e3458 ??_ETProperty_Flags@@UAAPAXI@Z
// FUNCTION: SHH360 0x823e34d8 ??0TProperty_Transform@@QAA@XZ
// FUNCTION: SHH360 0x823e3518 ?GetTypeName@TProperty_Transform@@UAAPBDXZ
// FUNCTION: SHH360 0x823e3528 ?GetPropType@TProperty_Transform@@UBAIXZ
// FUNCTION: SHH360 0x823e3530 ?GetPropTypeName@TProperty_Transform@@UBAPBDXZ
// FUNCTION: SHH360 0x823e3608 ?GetParentTypeInfo@TProperty_Transform@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823e3640 ?GetUninitValue@TProperty_Transform@@UBA?AUTMatrix4@@XZ
// FUNCTION: SHH360 0x823e3688 ??1TProperty_Transform@@UAA@XZ
// FUNCTION: SHH360 0x823e3698 ??_ETProperty_Transform@@UAAPAXI@Z
// FUNCTION: SHH360 0x823e36f8 ??0TProperty_ResourceString@@QAA@XZ
// FUNCTION: SHH360 0x823e3748 ?GetTypeName@TProperty_ResourceString@@UAAPBDXZ
// FUNCTION: SHH360 0x823e3758 ?GetPropType@TProperty_ResourceString@@UBAIXZ
// FUNCTION: SHH360 0x823e3760 ?GetUninitValue@TProperty_ResourceString@@UBA?AUTString@@XZ
// FUNCTION: SHH360 0x823e3798 ?RemapResource@TProperty_ResourceString@@MAAXAAUTString@@@Z
// FUNCTION: SHH360 0x823e38a0 ??1TProperty_ResourceString@@UAA@XZ
// FUNCTION: SHH360 0x823e38b0 ??_ETProperty_ResourceString@@UAAPAXI@Z
// FUNCTION: SHH360 0x823e3910 ??0TInstanceProperty_TransformInstance@@QAA@XZ
// FUNCTION: SHH360 0x823e3950 ?GetRTTIName@TInstanceProperty_TransformInstance@@SAPBDXZ
// FUNCTION: SHH360 0x823e3988 ?GetRTTI@TInstanceProperty_TransformInstance@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823e4cf0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@MAAXAAUTArchive@@AAU?$TArray@I@@@Z
// FUNCTION: SHH360 0x823e4d00 ?NewProperty@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UBAPAUTProperty@@XZ
// FUNCTION: SHH360 0x823e4d58 ?NewProperty@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UBAPAUTProperty@@XZ
// FUNCTION: SHH360 0x823e4dd0 ?AddItem@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAAHQAX0@Z
// FUNCTION: SHH360 0x823e4e38 ?NewProperty@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UBAPAUTProperty@@XZ
// FUNCTION: SHH360 0x823e4ec0 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAAXQAXF@Z
// FUNCTION: SHH360 0x823e5768 ?Add@?$TArray@UTPropertyInstanceInfo@@@@QAAHABUTPropertyInstanceInfo@@@Z
// FUNCTION: SHH360 0x823e59e0 ??0TProperty_EngineResource@@QAA@XZ
// FUNCTION: SHH360 0x823e5a30 ?GetRTTIName@TProperty_EngineResource@@SAPBDXZ
// FUNCTION: SHH360 0x823e5a40 ?GetTypeName@TProperty_EngineResource@@UAAPBDXZ
// FUNCTION: SHH360 0x823e5b88 ??1TProperty_EngineResource@@UAA@XZ
// FUNCTION: SHH360 0x823e5b98 ??_GTProperty_EngineResource@@UAAPAXI@Z
// FUNCTION: SHH360 0x823e5d20 ?GetRTTIName@TInstanceProperty_ResourceString@@SAPBDXZ
// FUNCTION: SHH360 0x823e5d48 ?GetRTTI@TInstanceProperty_ResourceString@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823e5ef0 ?GetRTTIName@TInstanceProperty_Sound@@SAPBDXZ
// FUNCTION: SHH360 0x823e5f28 ?GetRTTI@TInstanceProperty_Sound@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823e61c8 ?GetRTTIName@TInstanceProperty_Music@@SAPBDXZ
// FUNCTION: SHH360 0x823e6200 ?GetRTTI@TInstanceProperty_Music@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823e6d98 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@MAAXAAUTArchive@@AAU?$TArray@UTMatrix4@@@@@Z
// FUNCTION: SHH360 0x823e6da8 ?AddItem@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAAHQAX0@Z
// FUNCTION: SHH360 0x823e6fa0 ?Push@?$TArray@UTPropertyInstanceInfo@@@@QAAXABUTPropertyInstanceInfo@@@Z
// FUNCTION: SHH360 0x823e7250 ??$?6UTString@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTString@@@@@Z
// FUNCTION: SHH360 0x823e7770 ??0TXMLPropertyTemplateContainer@InstanceTemplates@@QAA@XZ
// FUNCTION: SHH360 0x823e7ef8 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@MAAXAAUTArchive@@AAU?$TArray@UTString@@@@@Z
// FUNCTION: SHH360 0x823d7b80 ?GetRTTIName@TProperty_Controller@@SAPBDXZ
// FUNCTION: SHH360 0x823d8e00 ?GetList@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@MBAAAU?$TArray@I@@QAX@Z
// FUNCTION: SHH360 0x823d9108 ?GetList@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@MBAAAU?$TArray@UTMatrix4@@@@QAX@Z
// FUNCTION: SHH360 0x823d9310 ?GetList@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@MBAAAU?$TArray@UTString@@@@QAX@Z
// FUNCTION: SHH360 0x823dafc0 ?GetRTTI@TProperty_Flags@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823db190 ?GetRTTI@TProperty_Controller@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823db1c8 ?GetRTTI@TProperty_Transform@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823db388 ?GetRTTI@TProperty_Resource@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823db3c0 ?GetTypeInfo@TProperty_Resource@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823db3f8 ?IsTypeOf@TProperty_Resource@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x823db4c0 ?GetRTTI@TProperty_ResourceString@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823dca70 ??$rtti_cast@UTProperty_Flags@@@@YAPAUTProperty_Flags@@PAUTRTTI@@@Z
// FUNCTION: SHH360 0x823dcae0 ??$rtti_cast@UTProperty_Transform@@@@YAPAUTProperty_Transform@@PAUTRTTI@@@Z
// FUNCTION: SHH360 0x823dcb50 ??$rtti_cast@UTProperty_ResourceString@@@@YAPAUTProperty_ResourceString@@PAUTRTTI@@@Z
// FUNCTION: SHH360 0x823de330 ?GetData@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@MBAAAIQAXF@Z
// FUNCTION: SHH360 0x823de3b0 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@MAA_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH360 0x823de460 ?GetData@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@MBAAAUTMatrix4@@QAXF@Z
// FUNCTION: SHH360 0x823de6a0 ?GetData@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@MBAAAUTString@@QAXF@Z
// FUNCTION: SHH360 0x823de720 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@MAA_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH360 0x823e3288 ?GetTypeInfo@TProperty_Flags@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823e32c0 ?IsTypeOf@TProperty_Flags@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x823e3540 ?GetTypeInfo@TProperty_Transform@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823e3578 ?IsTypeOf@TProperty_Transform@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x823e37a0 ?GetTypeInfo@TProperty_ResourceString@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823e37d8 ?IsTypeOf@TProperty_ResourceString@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x823e3868 ?GetParentTypeInfo@TProperty_ResourceString@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823e5a50 ?GetRTTI@TProperty_EngineResource@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823e5a88 ?GetTypeInfo@TProperty_EngineResource@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823e5ac0 ?IsTypeOf@TProperty_EngineResource@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x823e5b50 ?GetParentTypeInfo@TProperty_EngineResource@@UBA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x823de4e0 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@MAA_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH360 0x823e5200 ??$?6UTMatrix4@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTMatrix4@@@@@Z

// FUNCTION: SHH360 0x823df840 ??$verify_cast@UTProperty_Flags@@@@YAPAUTProperty_Flags@@PAUTRTTI@@@Z

#ifdef _XBOX
// FUNCTION: SHH360 0x823da6b0 ?Data@?$TArray@PAUTScriptDef@@@@QAAPAPAUTScriptDef@@XZ
template TScriptDef** TArray<TScriptDef*>::Data();
// FUNCTION: SHH360 0x823da6b8 ?Data@?$TArray@PAE@@QAAPAPAEXZ
template unsigned char** TArray<unsigned char*>::Data();
#endif
