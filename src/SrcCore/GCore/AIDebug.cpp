#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"
#include "StdMap.h"
#include <stdio.h>
#include <time.h>
#include "IAIHint.h"
#include "AIMgr.h"
#include "AIDebug.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "AITools.h"
#include "AI.h"
#include "GObjects/GO.h"
#include "GObjects/TNavMeshRenderer.h"
#include "AIDebugCommands.h"
#include <string.h>
inline TAIDebugMsg::TAIDebugMsg(int nDebugLevel, TAI* pAI, char* category, char* msg, char* fileName, int lineNum) : m_pNext(0)
{
	m_category = category;
	m_debugMsg = msg;
	m_fileName = fileName;
	m_lineNum = lineNum;
	m_debugLevel = nDebugLevel;
	m_pAI = pAI;
	m_fTime = TAITools::GetElapsedTime();
}
inline TAIDebugMsg::TAIDebugMsg(int nDebugLevel, TAI* pAI, char* category, const TString& msg, char* fileName, int lineNum) : m_pNext(0)
{
	m_category = category;
	m_debugMsg = msg;
	m_fileName = fileName;
	m_lineNum = lineNum;
	m_debugLevel = nDebugLevel;
	m_pAI = pAI;
	m_fTime = TAITools::GetElapsedTime();
}
void TAIDebugMgr::Cleanup() // FUNCTION: SHH 0x1066d710 // FUNCTION: SHH360 0x826234e0
{
	ClearMessages();

	if (m_pMessageStorage)
	{
		delete m_pMessageStorage;
		m_pMessageStorage = 0;
	}
}

void TAIDebugMgr::OnMapUnload() // FUNCTION: SHH 0x1066d7b0 // FUNCTION: SHH360 0x82623540
{ ClearMessages();
}


void TAIDebugMgr::Initialize(unsigned int msgHashSize, char* logFileName) // FUNCTION: SHH 0x1066d7c0 // FUNCTION: SHH360 0x82621cd8
{


	m_pMessageStorage = new TMap<TAI*, TAIDebugMsg*>;

	m_logFilename = logFileName;
}

void TAIDebugMgr::Update() // FUNCTION: SHH 0x1066d860 // FUNCTION: SHH360 0x82622418
{
	IObject* pCamera = TGO::GetCamera(); // original dead store: the camera is not used

	if (m_nRenderDebugFlags & AIDEBUGRND_SHOWHINTS)
	{


		static TArray<IInstancePtr<IAIHint> > dHints;
		dHints.Reserve(128);
		dHints.Clear();
		TGO::List_GetNearObject(reinterpret_cast<TArray<IInstancePtr<IObject> >&>(dHints), TProximity(), IAIHint::GetClassScriptDef(), true, (unsigned int)-1, false);

		for (int i = 0; i < dHints.Length(); ++i)
		{
			dHints[i]->RenderDebug();
		}
	}




	if (m_nRenderDebugFlags & AIDEBUGRND_NAVMESH)
	{


		TAIMgr::GetNavMeshRenderer()->RenderFlag_Set(NMRENDER_SHOWEDGES);
		TAIMgr::GetNavMeshRenderer()->RenderFlag_Set(NMRENDER_SHOWNODES);
		TAIMgr::GetNavMeshRenderer()->RenderFlag_Set(NMRENDER_SHOWBLOCKED);
		TAIMgr::GetNavMeshRenderer()->SetHighCostThreshold(101);
		TAIMgr::GetNavMeshRenderer()->Render();
	}

	TAIDebugCommandMgr::GetInstance()->RenderPrimitives();
}











void TAIDebugMgr::AddMessage(unsigned int debugLevel, TAI* pAI, char* category, const TString& msg, char* fileName, int lineNum) // FUNCTION: SHH 0x1066da30 // FUNCTION: SHH360 0x82622b58
{
	if (!(m_nDebugLevelFlags & debugLevel))
		return;

	Mem_PushCategory("AI_AI_MEMCAT_DEBUG", MEMORYGROUP_PROGRAMMING);
	int nAIObjectID = pAI ? TAITools::GetAIObjectID(pAI) : 0; // original dead store: the ID is not used
	TAIDebugMsg* pNewMsg = new TAIDebugMsg(debugLevel, pAI, category, msg, fileName, lineNum);
	InsertMessage(pNewMsg);
	Mem_PopCategory("AI_AI_MEMCAT_DEBUG");


}

void TAIDebugMgr::AddMessage(unsigned int debugLevel, TAI* pAI, char* category, char* pMsg, char* fileName, int lineNum) // FUNCTION: SHH 0x1066db60 // FUNCTION: SHH360 0x82622c20
{

	if (!(m_nDebugLevelFlags & debugLevel))
		return;

	Mem_PushCategory("AI_AI_MEMCAT_DEBUG", MEMORYGROUP_PROGRAMMING);
	int nAIObjectID = pAI ? TAITools::GetAIObjectID(pAI) : 0; // original dead store: the ID is not used
	TAIDebugMsg* pNewMsg = new TAIDebugMsg(debugLevel, pAI, category, pMsg, fileName, lineNum);
	InsertMessage(pNewMsg);
	Mem_PopCategory("AI_AI_MEMCAT_DEBUG");


}


void TAIDebugMgr::InsertMessage(TAIDebugMsg* pMsg) // FUNCTION: SHH 0x1066dc90 // FUNCTION: SHH360 0x82622628
{
	if (pMsg)
	{
		TAIDebugMsg* pHeadMsg = 0;


		if (m_pMessageStorage->Get(pMsg->m_pAI, pHeadMsg))
		{
			pMsg->m_pNext = pHeadMsg;
			pHeadMsg = pMsg;


			m_pMessageStorage->Set(pMsg->m_pAI, pHeadMsg);
		}
		else
		{
			m_pMessageStorage->Add(pMsg->m_pAI, pMsg);
		}
	}
}









void TAIDebugMgr::ClearMessages() // FUNCTION: SHH 0x1066dd20 // FUNCTION: SHH360 0x82622ce8
{



	TArray<TAIDebugMsg*> dMessages(m_pMessageStorage->EnumerateData());
	for (int i = 0; i < dMessages.Length(); ++i)
	{



		TAIDebugMsg* pDeleteMsg = 0;
		TAIDebugMsg* pMsg = dMessages.At(i);


		while (pMsg)
		{
			pDeleteMsg = pMsg;
			pMsg = pMsg->m_pNext;

			delete pDeleteMsg;
		}
	}


	m_pMessageStorage->Clear();
}









void TAIDebugMgr::ClearMessages(TAI* pAI) // FUNCTION: SHH 0x1066de30 // FUNCTION: SHH360 0x82621d48
{
	unsigned int hAIObject = pAI ? pAI->GetHOBJECT() : 0; // original dead store: the handle is not used





	TAIDebugMsg* pDeleteMsg = 0;
	TAIDebugMsg* pMsg = 0;
	if (m_pMessageStorage->Get(pAI, pMsg))
	{
		while (pMsg)
		{
			pDeleteMsg = pMsg;
			pMsg = pMsg->m_pNext;
			delete pDeleteMsg;
		}

		m_pMessageStorage->ClearAt(pAI);
	}












}










int TAIDebugMgr::GetNumMessages(TAI* pAI) // FUNCTION: SHH 0x1066df00 // FUNCTION: SHH360 0x826216a0
{
	int nCount = 0;
	TAIDebugMsg* pMsg = 0;




	if (m_pMessageStorage->Get(pAI, pMsg))
	{
		while (pMsg)
		{

			nCount++;
			pMsg = pMsg->m_pNext;
		}
	}
	return nCount;

}









TAIDebugMsg* TAIDebugMgr::GetMessages(TAI* pAI) // FUNCTION: SHH 0x1066df50 // FUNCTION: SHH360 0x82621710
{
	TAIDebugMsg* pMsg = 0;



	if (m_pMessageStorage->Get(pAI, pMsg))
	{
		return pMsg;
	}

	return 0;
}










void TAIDebugMgr::DeleteOldMessages(float fSecondsOld, TAI* pAI, unsigned int nMaxNumMessages) // FUNCTION: SHH 0x1066df90 // FUNCTION: SHH360 0x826226b8
{
	TAIDebugMsg* pMsg = 0;
	TAIDebugMsg* pLastMsg = 0;
	unsigned int nNumMessages = 0;
	unsigned int debugLevelFlags = m_nDebugLevelFlags; // original dead store: the copy is not used




	if (m_pMessageStorage->Get(pAI, pMsg))
	{
		bool bAllDeleted = true;
		while (pMsg)
		{






			if (TAITools::GetElapsedTime() - pMsg->m_fTime > fSecondsOld || (nNumMessages && nNumMessages >= nMaxNumMessages) || !(m_nDebugLevelFlags & pMsg->m_debugLevel))
			{
				if (pLastMsg)
				{

					pLastMsg->m_pNext = pMsg->m_pNext;
					delete pMsg;

					pMsg = pLastMsg->m_pNext;
				}
				else
				{
					pLastMsg = pMsg->m_pNext;
					delete pMsg;

					pMsg = pLastMsg;
					pLastMsg = 0;
					m_pMessageStorage->Set(pAI, pMsg);
				}
			}
			else
			{
				bAllDeleted = false;
				pLastMsg = pMsg;

				pMsg = pMsg->m_pNext;
				nNumMessages++;
			}
		}


		if (bAllDeleted)
		{
			m_pMessageStorage->ClearAt(pAI);
		}
	}

}






void TAIDebugMgr::DumpMessagesToFile(TAI* pAI) // FUNCTION: SHH 0x1066e120 // STUB: SHH360 0x82622e88
{
	unsigned int hAIObject = pAI ? pAI->GetHOBJECT() : 0;



	if (!m_logFilename)
	{
		ASSERTMSG(0, TErrorString("AI: Unable to log debug messages because no log file was specified.", m_logFilename));
		return;
	}



	FILE* pFileHandle = fopen(m_logFilename, "a+");
	if (!pFileHandle)
	{
		ASSERTMSG(0, TErrorString("AI: Unable to log debug messages because the log file \"%s\" could not be opened for writing.", m_logFilename));
	}








	__time64_t now = 0;
	_time64(&now);



	TAIDebugMsg* pMsg = 0;
	m_pMessageStorage->Get(pAI, pMsg);

	TString dumpMsgHeader("==============================================\nID: %d\nDumping Messages @ %s\n==============================================\n", hAIObject, TimeAsString(now, false).GetBufPtr());



	TString dumpMsgStr;

	while (pMsg)
	{
		dumpMsgStr = TString("%.2f", pMsg->m_fTime) + ": " + pMsg->m_debugMsg + "\n" + dumpMsgStr;
		pMsg = pMsg->m_pNext;
	}




	dumpMsgStr = dumpMsgHeader + dumpMsgStr;

	const char* pszBuffer = dumpMsgStr.GetBufPtr();



	fwrite(pszBuffer, strlen(pszBuffer), 1, pFileHandle);



	fclose(pFileHandle);
	if (pAI)
		ClearMessages(pAI);
	else
		ClearMessages();

}
void TAIDebugMgr::RegisterDebugRenderObject(TAIObjectBase* pObject) // FUNCTION: SHH 0x1066e580 // FUNCTION: SHH360 0x826227e8
{
	TAIObjectBase* pTmp;
	if (!m_dDebugRenderObjects.Get(pObject, pTmp))
	{
		m_dDebugRenderObjects.Add(pObject, pObject);
	}
}

void TAIDebugMgr::RegisterDebugTextObject(TAIObjectBase* pObject) // FUNCTION: SHH 0x1066e5d0 // FUNCTION: SHH360 0x82622860
{
	TAIObjectBase* pTmp;
	if (!m_dDebugTextObjects.Get(pObject, pTmp))
	{
		m_dDebugTextObjects.Add(pObject, pObject);
	}
}

void TAIDebugMgr::UnregisterDebugRenderObject(TAIObjectBase* pObject) // FUNCTION: SHH 0x1066e620 // FUNCTION: SHH360 0x82621dd0
{
	TAIObjectBase* pTmp;
	if (m_dDebugRenderObjects.Get(pObject, pTmp))
	{
		m_dDebugRenderObjects.ClearAt(pObject);
	}
}

void TAIDebugMgr::UnregisterDebugTextObject(TAIObjectBase* pObject) // FUNCTION: SHH 0x1066e660 // FUNCTION: SHH360 0x82621e38
{
	TAIObjectBase* pTmp;
	if (m_dDebugTextObjects.Get(pObject, pTmp))
	{
		m_dDebugTextObjects.ClearAt(pObject);
	}
}

TString TAIDebugMgr::GetAIDebugSummary() // FUNCTION: SHH 0x1066e6a0 // FUNCTION: SHH360 0x82623140
{


	TString summary;
	TArray<TString> dDebugMessages;
	TAIObjectBase* pObject;



	TArray<TAIObjectBase*> dObjects(m_dDebugTextObjects.EnumerateData());
	for (int i = 0; i < dObjects.Length(); ++i)
	{
		pObject = dObjects.At(i); // original dead store: the debug text call is compiled out of this build
	}




	for (int i = 0; i < dDebugMessages.Length(); ++i)
	{
		summary += dDebugMessages[i] + "\n";
	}

	return summary;
}

void TAIDebugMgr::RenderDebug() // FUNCTION: SHH 0x1066e800 // FUNCTION: SHH360 0x826233c0
{


	TAIObjectBase* pObject;
	TArray<TAIObjectBase*> dObjects(m_dDebugRenderObjects.EnumerateData());
	for (int i = 0; i < dObjects.Length(); ++i)
	{
		pObject = dObjects.At(i); // original dead store: the render call is compiled out of this build
	}

}


TString TAIDebugMgr::TimeAsString(__int64 time, bool bIncludeDate) // FUNCTION: SHH 0x1066e880 // FUNCTION: SHH360 0x82620850
{


	char* pTime = _ctime64(&time);
	TString returnStr;

	char szDayName[4] = { 0 };
	char szMonthName[4] = { 0 };
	char szDayNum[3] = { 0 };
	char szTime[9] = { 0 };
	char szYearNum[5] = { 0 };
	sscanf(pTime, "%s %s %s %s %s\n", szDayName, szMonthName, szDayNum, szTime, szYearNum);



	if (bIncludeDate)
	{
		returnStr.Set("%s %s %s ", szMonthName, szTime, szYearNum);
	}
	returnStr += szTime;







	returnStr = "(Time N/A)"; // original: the formatted time is always replaced



	return returnStr;
}



void TAIDebugMgr::IncrementPathCounter(TAI* pAI) // FUNCTION: SHH 0x1066e9b0 // FUNCTION: SHH360 0x826228d8
{
	unsigned int nExisting = 0;
	m_dPathCounts.Get(pAI, nExisting);
	m_dPathCounts.Set(pAI, nExisting + 1);
}

void TAIDebugMgr::IncrementPlanCounter(TAI* pAI) // FUNCTION: SHH 0x1066e9f0 // FUNCTION: SHH360 0x82622940
{
	unsigned int nExisting = 0;
	m_dPlanCounts.Get(pAI, nExisting);
	m_dPlanCounts.Set(pAI, nExisting + 1);
}

void TAIDebugMgr::IncrementClosestNodesCounter(TAI* pAI) // FUNCTION: SHH 0x1066ea30 // FUNCTION: SHH360 0x826229a8
{
	unsigned int nExisting = 0;
	m_dCloseNodeCounts.Get(pAI, nExisting);
	m_dCloseNodeCounts.Set(pAI, nExisting + 1);
}

void TAIDebugMgr::IncrementWalkableCounter(TAI* pAI) // FUNCTION: SHH 0x1066ea70 // FUNCTION: SHH360 0x82622a10
{
	unsigned int nExisting = 0;
	m_dWalkableCounts.Get(pAI, nExisting);
	m_dWalkableCounts.Set(pAI, nExisting + 1);
}

unsigned int TAIDebugMgr::GetNumClosestNodes(TAI* pAI) // FUNCTION: SHH 0x1066eab0 // FUNCTION: SHH360 0x82620f08
{
	unsigned int nExisting = 0;
	m_dCloseNodeCounts.Get(pAI, nExisting);
	return nExisting;
}

unsigned int TAIDebugMgr::GetNumPaths(TAI* pAI) // FUNCTION: SHH 0x1066eae0 // FUNCTION: SHH360 0x82620f48
{
	unsigned int nExisting = 0;
	m_dPathCounts.Get(pAI, nExisting);
	return nExisting;
}

unsigned int TAIDebugMgr::GetNumPlans(TAI* pAI) // FUNCTION: SHH 0x1066eb10 // FUNCTION: SHH360 0x82620f88
{
	unsigned int nExisting = 0;
	m_dPlanCounts.Get(pAI, nExisting);
	return nExisting;
}

unsigned int TAIDebugMgr::GetNumWalkable(TAI* pAI) // FUNCTION: SHH 0x1066eb40 // FUNCTION: SHH360 0x82620fc8
{
	unsigned int nExisting = 0;
	m_dWalkableCounts.Get(pAI, nExisting);
	return nExisting;

}




// FUNCTION: SHH 0x1066f080 ??0?$TArray@PAUTAIObjectBase@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82622a78
// FUNCTION: SHH 0x1066f3b0 ??0?$TArray@PAUTAIDebugMsg@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82622ae8
// FUNCTION: SHH 0x1066f710 ?Add@?$TArray@PAX@@QAEHABQAX@Z // FUNCTION: SHH360 0x82621ee8
// FUNCTION: SHH 0x1066f870 ?Remove@?$TArray@PAX@@QAE_NH@Z // FUNCTION: SHH360 0x826212d8
// FUNCTION: SHH 0x1066f970 ?Remove@?$TArray@PAUTAIObjectBase@@@@QAE_NH@Z // FUNCTION: SHH360 0x82621338
// FUNCTION: SHH 0x1066f9e0 ?Clear@?$TArray@PAUTAI@@@@QAEXXZ // FUNCTION: SHH360 0x82621398
// FUNCTION: SHH 0x1066fa60 ?Clear@?$TArray@PAUTAIDebugMsg@@@@QAEXXZ // FUNCTION: SHH360 0x826213e0
// FUNCTION: SHH 0x1066fb70 ?Remove@?$TArray@PAUTAIDebugMsg@@@@QAE_NH@Z // FUNCTION: SHH360 0x82621428
// FUNCTION: SHH 0x1066fbe0 ?At@?$TArray@PAX@@QAEAAPAXH@Z // FUNCTION: SHH360 0x82620a88
// FUNCTION: SHH 0x1066fcd0 ?Erase@?$TArray@PAX@@QAEXPAPAX0@Z // FUNCTION: SHH360 0x82620e18
// FUNCTION: SHH 0x1066fdb0 ?Expand@?$TArray@PAX@@AAEXH@Z // FUNCTION: SHH360 0x82621ba0
// FUNCTION: SHH 0x1066fe50 ?MoveToNewBuffer@?$TArray@PAX@@AAEXXZ // FUNCTION: SHH360 0x82621488
// FUNCTION: SHH 0x1066ff00 ?At@?$TArray@PAUTAIObjectBase@@@@QBEABQAUTAIObjectBase@@H@Z // FUNCTION: SHH360 0x82620b38
// FUNCTION: SHH 0x1066fff0 ??$Add@PBQAUTAIObjectBase@@@?$TArray@PAUTAIObjectBase@@@@QAEXPBQAUTAIObjectBase@@0@Z // FUNCTION: SHH360 0x82621fc8
// FUNCTION: SHH 0x10670030 ?At@?$TArray@PAUTAIDebugMsg@@@@QBEABQAUTAIDebugMsg@@H@Z // FUNCTION: SHH360 0x82620be0
// FUNCTION: SHH 0x10670120 ??$Add@PBQAUTAIDebugMsg@@@?$TArray@PAUTAIDebugMsg@@@@QAEXPBQAUTAIDebugMsg@@0@Z // FUNCTION: SHH360 0x82622008
// FUNCTION: SHH 0x10670160 ?SetAllocLength@?$TArray@PAX@@QAEXH@Z // FUNCTION: SHH360 0x82621518
// FUNCTION: SHH 0x10670310 ?Allocate@?$TArray@PAX@@CAPAPAXH@Z // FUNCTION: SHH360 0x82620c68
// FUNCTION: SHH 0x10670360 ??0?$TArray@PAX@@QAE@XZ // FUNCTION: SHH360 0x826209b8
// FUNCTION: SHH 0x106703e0 ??1?$TArray@PAX@@UAE@XZ // FUNCTION: SHH360 0x82621008
// FUNCTION: SHH 0x106704d0 ?OnHeapSwitch@?$TArray@PAX@@UAEXXZ // FUNCTION: SHH360 0x82620a10
// FUNCTION: SHH 0x10670510 ?OnHeapReset@?$TArray@PAX@@UAEXXZ // FUNCTION: SHH360 0x82621080
// FUNCTION: SHH 0x106705d0 ??_E?$TArray@PAX@@UAEPAXI@Z // FUNCTION: SHH360 0x82621288

template TArray<TAIObjectBase*>::TArray(TArray<TAIObjectBase*> const&);
template TArray<TAIDebugMsg*>::TArray(TArray<TAIDebugMsg*> const&);
template int TArray<void*>::Add(void* const&);
template bool TArray<void*>::Remove(int);
template bool TArray<TAIObjectBase*>::Remove(int);
template void TArray<TAI*>::Clear();
template void TArray<TAIDebugMsg*>::Clear();
template bool TArray<TAIDebugMsg*>::Remove(int);
template void*& TArray<void*>::At(int);
template void TArray<void*>::Erase(void**, void**);
template void TArray<void*>::Expand(int);
template void TArray<void*>::MoveToNewBuffer();
template TAIObjectBase* const& TArray<TAIObjectBase*>::At(int)const ;
template void TArray<TAIObjectBase*>::Add<TAIObjectBase* const*>(TAIObjectBase* const*, TAIObjectBase* const*);
template TAIDebugMsg* const& TArray<TAIDebugMsg*>::At(int)const ;
template void TArray<TAIDebugMsg*>::Add<TAIDebugMsg* const*>(TAIDebugMsg* const*, TAIDebugMsg* const*);
template void TArray<void*>::SetAllocLength(int);
template void** TArray<void*>::Allocate(int);
template TArray<void*>::TArray();
template TArray<void*>::~TArray();
template void TArray<void*>::OnHeapSwitch();
template void TArray<void*>::OnHeapReset();
// FUNCTION: SHH 0x1066f650 ?Clear@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEXXZ // FUNCTION: SHH360 0x82621ea0
template void TArray<IInstancePtr<IAIHint> >::Clear();
// FUNCTION: SHH 0x1066f8e0 ?Add@?$TArray@PAUTAIObjectBase@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82622348
template void TArray<TAIObjectBase*>::Add(TArray<TAIObjectBase*> const&);
// FUNCTION: SHH 0x1066fae0 ?Add@?$TArray@PAUTAIDebugMsg@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x826223b0
template void TArray<TAIDebugMsg*>::Add(TArray<TAIDebugMsg*> const&);
// GLOBAL: SHH 0x11a9d800
TMap<TAI*, unsigned int> TAIDebugMgr::m_dPathCounts;

// GLOBAL: SHH 0x11a9d840
TMap<TAI*, unsigned int> TAIDebugMgr::m_dPlanCounts;

// GLOBAL: SHH 0x11a9d7c0
TMap<TAI*, unsigned int> TAIDebugMgr::m_dCloseNodeCounts;

// GLOBAL: SHH 0x11a9d900
TMap<TAI*, unsigned int> TAIDebugMgr::m_dWalkableCounts;
// GLOBAL: SHH 0x11a9d7b0
TMap<TAI*, TAIDebugMsg*>* TAIDebugMgr::m_pMessageStorage;

// GLOBAL: SHH 0x118e65b8
char* TAIDebugMgr::m_logFilename = "AI_log.txt";

// GLOBAL: SHH 0x11a9d7b4
unsigned int TAIDebugMgr::m_nDebugLevelFlags;

// GLOBAL: SHH 0x11a9d7b8
unsigned int TAIDebugMgr::m_nRenderDebugFlags;

// GLOBAL: SHH 0x11a9d880
TMap<void*, TAIObjectBase*> TAIDebugMgr::m_dDebugRenderObjects;

// GLOBAL: SHH 0x11a9d8c0
TMap<void*, TAIObjectBase*> TAIDebugMgr::m_dDebugTextObjects;

// FUNCTION: SHH 0x1066f150 ?Get@?$TMap@PAXPAUTAIObjectBase@@@@QBE_NABQAXAAPAUTAIObjectBase@@@Z // FUNCTION: SHH360 0x826210e8
template bool TMap<void*, TAIObjectBase*>::Get(void* const&, TAIObjectBase*&) const;
// FUNCTION: SHH 0x1066f1e0 ?ClearAt@?$TMap@PAXPAUTAIObjectBase@@@@QAEXABQAX@Z // FUNCTION: SHH360 0x82621900
template void TMap<void*, TAIObjectBase*>::ClearAt(void* const&);
// FUNCTION: SHH 0x1066f270 ?Get@?$TMap@PAUTAI@@I@@QBE_NABQAUTAI@@AAI@Z // FUNCTION: SHH360 0x82620d28
template bool TMap<TAI*, unsigned int>::Get(TAI* const&, unsigned int&) const;
// FUNCTION: SHH 0x1066f300 ?Set@?$TMap@PAUTAI@@I@@QAEXABQAUTAI@@ABI@Z // FUNCTION: SHH360 0x82622090
template void TMap<TAI*, unsigned int>::Set(TAI* const&, unsigned int const&);
// FUNCTION: SHH 0x1066f480 ?Get@?$TMap@PAUTAI@@PAUTAIDebugMsg@@@@QBE_NABQAUTAI@@AAPAUTAIDebugMsg@@@Z // FUNCTION: SHH360 0x826211b8
template bool TMap<TAI*, TAIDebugMsg*>::Get(TAI* const&, TAIDebugMsg*&) const;
// FUNCTION: SHH 0x1066f510 ?Set@?$TMap@PAUTAI@@PAUTAIDebugMsg@@@@QAEXABQAUTAI@@ABQAUTAIDebugMsg@@@Z // FUNCTION: SHH360 0x82622210
template void TMap<TAI*, TAIDebugMsg*>::Set(TAI* const&, TAIDebugMsg* const&);
// FUNCTION: SHH 0x1066f5c0 ?ClearAt@?$TMap@PAUTAI@@PAUTAIDebugMsg@@@@QAEXABQAUTAI@@@Z // FUNCTION: SHH360 0x82621a18
template void TMap<TAI*, TAIDebugMsg*>::ClearAt(TAI* const&);

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82620768 ??0TAIDebugMsg@@QAA@HPAUTAI@@PAD11H@Z
// FUNCTION: SHH360 0x826207d0 ??0TAIDebugMsg@@QAA@HPAUTAI@@PADABUTString@@1H@Z
// FUNCTION: SHH360 0x82620838 ?SetHighCostThreshold@TNavMeshRenderer@@QAAXI@Z
// FUNCTION: SHH360 0x82620848 ??1TAIDebugMsg@@QAA@XZ
// FUNCTION: SHH360 0x82620a30 ?EnumerateData@?$TMap@PAXPAUTAIObjectBase@@@@QBAABU?$TArray@PAUTAIObjectBase@@@@XZ
// FUNCTION: SHH360 0x82620a38 ?EnumerateData@?$TMap@PAUTAI@@PAUTAIDebugMsg@@@@QBAABU?$TArray@PAUTAIDebugMsg@@@@XZ
// FUNCTION: SHH360 0x82620a40 ?Length@?$TArray@PAX@@QBAHXZ
// FUNCTION: SHH360 0x82620a48 ?Begin@?$TArray@PAX@@QAAPAPAXXZ
// FUNCTION: SHH360 0x82620a50 ?End@?$TArray@PAX@@QAAPAPAXXZ
// FUNCTION: SHH360 0x82620a78 ?IsPtrType@?$type_utils@PAX@@SA_NXZ
// FUNCTION: SHH360 0x82620a80 ?IsInGlobalHeap@?$type_utils@PAX@@SA_NPBX@Z
// FUNCTION: SHH360 0x82620b10 ??$DestroyOpt@PAPAX@detail@opt@@YAXPAPAX0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82620b18 ?Begin@?$TArray@PAUTAIObjectBase@@@@QBAPBQAUTAIObjectBase@@XZ
// FUNCTION: SHH360 0x82620b20 ?End@?$TArray@PAUTAIObjectBase@@@@QBAPBQAUTAIObjectBase@@XZ
// FUNCTION: SHH360 0x82620bc0 ?Begin@?$TArray@PAUTAIDebugMsg@@@@QBAPBQAUTAIDebugMsg@@XZ
// FUNCTION: SHH360 0x82620bc8 ?End@?$TArray@PAUTAIDebugMsg@@@@QBAPBQAUTAIDebugMsg@@XZ
// FUNCTION: SHH360 0x82620c90 ??$UninitializedCopyOpt@PAPAXPAPAX@detail@opt@@YAXPAPAX00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82620cb8 ??$MoveOpt@PAX@detail@opt@@YAXPAPAX00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82620cd8 ??_GTAIDebugMsg@@QAAPAXI@Z
// FUNCTION: SHH360 0x82620df8 ??A?$TArray@PAX@@QAAAAPAXH@Z
// FUNCTION: SHH360 0x82620e00 ??$Destroy@PAPAX@opt@@YAXPAPAX0@Z
// FUNCTION: SHH360 0x82620e08 ??A?$TArray@PAUTAIObjectBase@@@@QBAABQAUTAIObjectBase@@H@Z
// FUNCTION: SHH360 0x82620e10 ??A?$TArray@PAUTAIDebugMsg@@@@QBAABQAUTAIDebugMsg@@H@Z
// FUNCTION: SHH360 0x82620ec0 ??$UninitializedCopy@PAPAXPAPAX@opt@@YAXPAPAX00@Z
// FUNCTION: SHH360 0x82620ee8 ??$Move@PAPAXPAPAX@opt@@YAXPAPAX00@Z
// FUNCTION: SHH360 0x82621630 ??1?$TMap@PAXPAUTAIObjectBase@@@@QAA@XZ
// FUNCTION: SHH360 0x82621668 ??1?$TMap@PAUTAI@@PAUTAIDebugMsg@@@@QAA@XZ
// FUNCTION: SHH360 0x82621760 ??1?$TMap@PAUTAI@@I@@QAA@XZ
// FUNCTION: SHH360 0x82621798 ??0?$TMap@PAXPAUTAIObjectBase@@@@QAA@XZ
// FUNCTION: SHH360 0x82621810 ??0?$TMap@PAUTAI@@I@@QAA@XZ
// FUNCTION: SHH360 0x82621888 ??0?$TMap@PAUTAI@@PAUTAIDebugMsg@@@@QAA@XZ
// FUNCTION: SHH360 0x82621b30 ?Clear@?$TMap@PAUTAI@@PAUTAIDebugMsg@@@@QAAXXZ
// FUNCTION: SHH360 0x82621c48 ?Reserve@?$TArray@PAUTAIObjectBase@@@@QAAXH@Z
// FUNCTION: SHH360 0x82621c60 ?Reserve@?$TArray@PAUTAIDebugMsg@@@@QAAXH@Z
// FUNCTION: SHH360 0x82621c78 ??_G?$TMap@PAUTAI@@PAUTAIDebugMsg@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82622048 ?Add@?$TMap@PAXPAUTAIObjectBase@@@@QAAXABQAXABQAUTAIObjectBase@@@Z
// FUNCTION: SHH360 0x826221c8 ?Add@?$TMap@PAUTAI@@PAUTAIDebugMsg@@@@QAAXABQAUTAI@@ABQAUTAIDebugMsg@@@Z

// FUNCTION: SHH360 0x831915a0 static ??__E?m_dDebugRenderObjects@TAIDebugMgr@@1U?$TMap@PAXPAUTAIObjectBase@@@@A@@YAXXZ
// FUNCTION: SHH360 0x83191640 static ??__E?m_dDebugTextObjects@TAIDebugMgr@@1U?$TMap@PAXPAUTAIObjectBase@@@@A@@YAXXZ
// FUNCTION: SHH360 0x831916e0 static ??__E?m_dPathCounts@TAIDebugMgr@@2U?$TMap@PAUTAI@@I@@A@@YAXXZ
// FUNCTION: SHH360 0x83191780 static ??__E?m_dCloseNodeCounts@TAIDebugMgr@@2U?$TMap@PAUTAI@@I@@A@@YAXXZ
// FUNCTION: SHH360 0x83191820 static ??__E?m_dPlanCounts@TAIDebugMgr@@2U?$TMap@PAUTAI@@I@@A@@YAXXZ
// FUNCTION: SHH360 0x831918c0 static ??__E?m_dWalkableCounts@TAIDebugMgr@@2U?$TMap@PAUTAI@@I@@A@@YAXXZ
// FUNCTION: SHH360 0x832ded90 static ??__F?m_dDebugTextObjects@TAIDebugMgr@@1U?$TMap@PAXPAUTAIObjectBase@@@@A@@YAXXZ
// FUNCTION: SHH360 0x832dedd0 static ??__F?m_dCloseNodeCounts@TAIDebugMgr@@2U?$TMap@PAUTAI@@I@@A@@YAXXZ
// FUNCTION: SHH360 0x832dee10 static ??__F?m_dPlanCounts@TAIDebugMgr@@2U?$TMap@PAUTAI@@I@@A@@YAXXZ
// FUNCTION: SHH360 0x832dee50 static ??__F?m_dWalkableCounts@TAIDebugMgr@@2U?$TMap@PAUTAI@@I@@A@@YAXXZ
// FUNCTION: SHH360 0x832dee90 static ??__F?m_dDebugRenderObjects@TAIDebugMgr@@1U?$TMap@PAXPAUTAIObjectBase@@@@A@@YAXXZ
// FUNCTION: SHH360 0x832deed0 static ??__F?m_dPathCounts@TAIDebugMgr@@2U?$TMap@PAUTAI@@I@@A@@YAXXZ
// FUNCTION: SHH360 0x832def10 static ??__FdHints@?4??Update@TAIDebugMgr@@SAXXZ@YAXXZ
