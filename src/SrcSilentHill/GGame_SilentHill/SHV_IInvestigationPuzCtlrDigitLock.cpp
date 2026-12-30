#include "SHV_IInvestigationPuzCtlrDigitLock.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "StdDynArray.hpp"
INSTANCE_IMPLEMENT(IInvestigationPuzzle_DigitLock, IInvestigationPuzzleController) // FUNCTION: SHH 0x10e81070 // FUNCTION: SHH 0x10e81080 // FUNCTION: SHH 0x10e81090 // FUNCTION: SHH 0x10e810a0 // FUNCTION: SHH 0x10e810b0 // FUNCTION: SHH360 0x82b65558 // FUNCTION: SHH360 0x82b65568 // FUNCTION: SHH360 0x82b65578 // FUNCTION: SHH360 0x82b65580 // FUNCTION: SHH360 0x82b65590




void IInvestigationPuzzle_DigitLock::Prop_Serialize() // FUNCTION: SHH 0x10e810f0 // FUNCTION: SHH360 0x82b664c8
{
	IInvestigationPuzzleController::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Is this the master puzzle", m_bIsMasterPuzzle, 0)->SetHelpText("Is this the digit lock puzzle that will query the others for success");
	GetClassScriptDef()->Prop_AddInstPtrList("Other digit lock puzzles", m_dDigitPuzzles, 255, 0)->SetHelpText("If this is the master puzzle then all other digit lock puzzles in this list must be solved for this one to be solved");
}

void IInvestigationPuzzle_DigitLock::Tick() // FUNCTION: SHH 0x10e81170 // FUNCTION: SHH360 0x82b655c0
{
}


void IInvestigationPuzzle_DigitLock::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e81180 // FUNCTION: SHH360 0x82b65ed8
{
	if (m_bSolved && !m_bAlreadySolved)
	{
		if (m_bDisableOnSuccess)
			for (int i = m_dDigitPuzzles.Length() - 1; i >= 0; --i)
			{
				m_dDigitPuzzles.At(i)->SetAllSolved();
			}

		if (m_bIsMasterPuzzle)
			SendSuccessTriggers();
	}
	IInvestigationPuzzleController::Tick(params);

	if (!IInvestigation::GetActiveInvestigation())
	{
		End();
	}
}

bool IInvestigationPuzzle_DigitLock::ProcessInterrupt() // FUNCTION: SHH 0x10e81260 // FUNCTION: SHH360 0x82b655c8
{
	return true;
}

bool IInvestigationPuzzle_DigitLock::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10e81270 // FUNCTION: SHH360 0x82b655d0
{
	return false;
}




bool IInvestigationPuzzle_DigitLock::TestForSolution() // FUNCTION: SHH 0x10e81280 // FUNCTION: SHH360 0x82b65af0
{
	if (m_dDigitPuzzles.Length() == 0 && !m_bIsMasterPuzzle)
		m_bIsMasterPuzzle = true;

	if (m_bIsMasterPuzzle)
	{
		for (int i = m_dDigitPuzzles.Length() - 1; i >= 0; --i)
		{
			if (m_dDigitPuzzles[i] && !m_dDigitPuzzles.At(i)->TestForSolution())
			{
				return false;
			}
		}
	}
	else if (m_bSolved)
	{
		ASSERTMSG(m_dDigitPuzzles[0], TString("Digit lock puzzle has no master puzzle controllers."));
		m_dDigitPuzzles[0]->RequestSolutionTest();
	}
	return m_bIsMasterPuzzleFocusPointSolved;
}

void IInvestigationPuzzle_DigitLock::PuzzleStateMachineMessage(TPuzzleStateMachineMessage* pMessage) // FUNCTION: SHH 0x10e81490 // FUNCTION: SHH360 0x82b66548
{
	TPuzzleDigitLockStateMachineMessage* pDigitMessage = rtti_cast<TPuzzleDigitLockStateMachineMessage>(pMessage);
	TPuzzleDigitLockStateMachineMessageRequestID* pRequestMessage;
	if (pDigitMessage)
	{
		m_dSolutionTrackers[pDigitMessage->m_id] = pDigitMessage->m_bSolved;
		if (pDigitMessage->m_bSolved || m_bSolved)
		{
			m_bSolved = true;
			for (int i = m_dSolutionTrackers.Length() - 1; i >= 0; --i)
			{
				if (!m_dSolutionTrackers[i])
				{
					m_bSolved = false;
					break;
				}
			}
			m_bIsMasterPuzzleFocusPointSolved = m_bSolved;
			m_bSolved = TestForSolution();
		}
	}
	else
	{
		pRequestMessage = rtti_cast<TPuzzleDigitLockStateMachineMessageRequestID>(pMessage);
		if (pRequestMessage)
		{
			m_dSolutionTrackers.Add(pRequestMessage->m_bSolved);
			pRequestMessage->m_id = m_dSolutionTrackers.Length() - 1;
		}
	}
}

bool IInvestigationPuzzle_DigitLock::IsCursorInBounds(IInvestigationFocusPoint* pFocusPoint) // FUNCTION: SHH 0x10e815d0
{
	int i = 0; // the original counts and discards; the test itself is not written
	i++;
	return false;
}

bool IInvestigationPuzzle_DigitLock::Init() // FUNCTION: SHH 0x10e81600 // FUNCTION: SHH360 0x82b66750
{
	if (!IInvestigationPuzzleController::Init())
		return false;
	if (!m_bIsMasterPuzzle)
	{
		m_bDisableOnSuccess = false;
	}
#ifdef _XBOX
	else
	{
		for (int i = m_dDigitPuzzles.Length() - 1; i >= 0; --i)
		{
			ASSERTMSG(!m_dDigitPuzzles[i]->IsMasterPuzzle(), TString("Digit lock puzzle has multiple master puzzles this can lead to unexpected behavior please choose a single master puzzle"));
			m_dDigitPuzzles.At(i)->AddMasterPuzzle(this);
		}
#else
	else
	{
		for (int i = m_dDigitPuzzles.Length() - 1; i >= 0; --i)
		{
			ASSERTMSG(!m_dDigitPuzzles[i]->IsMasterPuzzle(), TString("Digit lock puzzle has multiple master puzzles this can lead to unexpected behavior please choose a single master puzzle"));
			m_dDigitPuzzles.At(i)->AddMasterPuzzle(this);
		}
#endif
	}
	return true;
}

void IInvestigationPuzzle_DigitLock::SetAllSolved() // FUNCTION: SHH 0x10e817a0 // FUNCTION: SHH360 0x82b65d28
{
	for (int i = m_dPuzzleFPList.Length() - 1; i >= 0; --i)
	{
		m_dPuzzleFPList.At(i)->Deactivate();
	}
}

void IInvestigationPuzzle_DigitLock::AddMasterPuzzle(IInvestigationPuzzle_DigitLock* pMasterPuzzle) // FUNCTION: SHH 0x10e81800 // FUNCTION: SHH360 0x82b666c0
{
	m_dDigitPuzzles.Clear();
	m_dDigitPuzzles.Add(IInstancePtr<IInvestigationPuzzle_DigitLock>(pMasterPuzzle));
}

void IInvestigationPuzzle_DigitLock::RequestSolutionTest() // FUNCTION: SHH 0x10e81890 // FUNCTION: SHH360 0x82b655d8
{
	if (m_bTestingForSolution)
		return;


	if (m_bIsMasterPuzzle)
	{

		m_bTestingForSolution = true;


		m_bSolved = TestForSolution();
		if (m_bSolved)
			SendSuccessTriggers();
	}
	m_bTestingForSolution = false;
}

// FUNCTION: SHH 0x10e82590 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b656a8
// FUNCTION: SHH 0x10e82710 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b65930
// FUNCTION: SHH 0x10e82740 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@MAEPAUIInstance@@XZ // Open. The declined default object constructor reserves a different frame in retail. // FUNCTION: SHH360 0x82b661b8
// FUNCTION: SHH 0x10e82ad0 ??_GIInvestigationPuzzle_DigitLock@@UAEPAXI@Z
// FUNCTION: SHH 0x10e82b70 ??_E?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b65780

// FUNCTION: SHH 0x10e81bf0 ?Add@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEHABU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@Z // FUNCTION: SHH360 0x82b66360
template int TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Add(IInstancePtr<IInvestigationPuzzle_DigitLock> const&);
// FUNCTION: SHH 0x10e820d0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@AAEXXZ // FUNCTION: SHH360 0x82b65fe8
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10e821b0 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEXH@Z // FUNCTION: SHH360 0x82b66080
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::SetAllocLength(int);

// FUNCTION: SHH 0x10e81b30 ?Clear@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEXXZ // FUNCTION: SHH360 0x82b65fa0
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Clear();
// FUNCTION: SHH 0x10e81e50 ??1?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@QAE@XZ
template IInstancePtr<IInvestigationPuzzle_DigitLock>::~IInstancePtr();
// FUNCTION: SHH 0x10e81f40 ?At@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEAAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@H@Z // FUNCTION: SHH360 0x82b65838
template IInstancePtr<IInvestigationPuzzle_DigitLock>& TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::At(int);
// FUNCTION: SHH 0x10e82030 ?Expand@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@AAEXH@Z // FUNCTION: SHH360 0x82b662b0
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Expand(int);
// FUNCTION: SHH 0x10e82380 ?Allocate@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@CAPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@H@Z // FUNCTION: SHH360 0x82b658d8
template IInstancePtr<IInvestigationPuzzle_DigitLock>* TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Allocate(int);
// FUNCTION: SHH 0x10e823d0 ?Erase@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEXPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@0@Z // FUNCTION: SHH360 0x82b65e00
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Erase(IInstancePtr<IInvestigationPuzzle_DigitLock>*, IInstancePtr<IInvestigationPuzzle_DigitLock>*);
// FUNCTION: SHH 0x10e82bc0 ??0?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAE@XZ
template TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::TArray();
// FUNCTION: SHH 0x10e82c40 ??1?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAE@XZ
template TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::~TArray();
// FUNCTION: SHH 0x10e82d70 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAEXXZ
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::OnHeapSwitch();
// FUNCTION: SHH 0x10e82db0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAEXXZ
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::OnHeapReset();
// FUNCTION: SHH 0x10e82eb0 ??_E?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e81d90 ??$Prop_AddInstPtrList@UIInvestigationPuzzle_DigitLock@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@FG@Z // FUNCTION: SHH360 0x82b66418

// FUNCTION: SHH 0x10e824f0 ??$Move@PAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@00@Z // FUNCTION: SHH360 0x82b65ea8

#include "SHV_IInvestigationFocusState_Puzzles.h"
#include "StdRTTI.h"

// FUNCTION: SHH 0x10e81e60 ??$rtti_cast@UTPuzzleDigitLockStateMachineMessage@@@@YAPAUTPuzzleDigitLockStateMachineMessage@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82b659b0
template TPuzzleDigitLockStateMachineMessage* rtti_cast<TPuzzleDigitLockStateMachineMessage>(TRTTI*);
// FUNCTION: SHH 0x10e81ed0 ??$rtti_cast@UTPuzzleDigitLockStateMachineMessageRequestID@@@@YAPAUTPuzzleDigitLockStateMachineMessageRequestID@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82b65a20
template TPuzzleDigitLockStateMachineMessageRequestID* rtti_cast<TPuzzleDigitLockStateMachineMessageRequestID>(TRTTI*);

// FUNCTION: SHH360 0x82b65548 ?IsMasterPuzzle@IInvestigationPuzzle_DigitLock@@QAA_NXZ
// FUNCTION: SHH360 0x82b65550 ??1?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@UAA@XZ
// FUNCTION: SHH360 0x82b65660 ??0?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b657d0 ??0?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@QAA@PAUIInvestigationPuzzle_DigitLock@@@Z
// FUNCTION: SHH360 0x82b65828 ?IsPtrType@?$type_utils@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@SA_NXZ
// FUNCTION: SHH360 0x82b65830 ?IsInGlobalHeap@?$type_utils@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@SA_NABU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@Z
// FUNCTION: SHH360 0x82b658c0 ??0?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82b658d0 ?GetPtr@?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@QBAPAUIInvestigationPuzzle_DigitLock@@XZ
// FUNCTION: SHH360 0x82b65900 ??4?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82b65910 ??$placement_new@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@U1@@@YAPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b65968 ??A?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAAAAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@H@Z
// FUNCTION: SHH360 0x82b65970 ??B?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@QBAPAUIInvestigationPuzzle_DigitLock@@XZ
// FUNCTION: SHH360 0x82b659a8 ??C?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@QBAPAUIInvestigationPuzzle_DigitLock@@XZ
// FUNCTION: SHH360 0x82b65a90 ??$UninitializedCopyOpt@PAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@PAU1@@detail@opt@@YAXPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b65ac0 ??$MoveOpt@PAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@PAU1@@detail@opt@@YAXPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b65dd0 ??$UninitializedCopy@PAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@00@Z

// FUNCTION: SHH360 0x83198290 static ??__E__s_IInvestigationPuzzle_DigitLockScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0a48 static ??__F__s_IInvestigationPuzzle_DigitLockScriptDef@@YAXXZ

#ifdef _XBOX
// FUNCTION: SHH360 0x82b66358 ?Push@?$TArray@_N@@QAAXAB_N@Z
template void TArray<bool>::Push(bool const&);
#endif
