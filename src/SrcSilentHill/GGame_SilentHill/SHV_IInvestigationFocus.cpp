#include "SHV_IInvestigationFocus.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "InstanceManager.h"
#include "SHV_IInvestigation.h"
#include "SHV_IInvestigationPuzzleController.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndModel.h"
// flags: /D RND_EXTERNAL







INSTANCE_IMPLEMENT(IInvestigationFocusPoint, IEntity) // FUNCTION: SHH 0x10e5f580 // FUNCTION: SHH 0x10e5f590 // FUNCTION: SHH 0x10e5f5a0 // FUNCTION: SHH 0x10e5f5b0 // FUNCTION: SHH 0x10e5f5c0 // FUNCTION: SHH360 0x82b4f770 // FUNCTION: SHH360 0x82b4f780 // FUNCTION: SHH360 0x82b4f790 // FUNCTION: SHH360 0x82b4f798 // FUNCTION: SHH360 0x82b4f7a8




















IInvestigationFocusPoint::IInvestigationFocusPoint() // FUNCTION: SHH 0x10e5f600 // FUNCTION: SHH360 0x82b50998
	: m_input(INPUT_NONE), m_eAction(TYPE_EXAMINE), m_bActive(false), m_bSwitchedStates(false),
	  m_bPerformingAction(false), m_pInvestigationObject(0), m_pStateMachine(0), m_nDisplayCount(0)
{
	m_dActionTriggerList.Clear();
}



void IInvestigationFocusPoint::Prop_Serialize() // FUNCTION: SHH 0x10e5f7d0 // FUNCTION: SHH360 0x82b50dc0
{
	IObject::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;

	pProperty = pDef->Prop_AddBool("Active", m_bActive, 0);
	pProperty->SetHelpText("Is this focus initially active.");

	pProperty = pDef->Prop_AddInstPtrList("Action Triggers", m_dActionTriggerList, 256, 0);
	pProperty->SetHelpText("List of object to trigger when the user takes action.");



	pProperty = pDef->Prop_AddFltrGrpBegin_("Action Type", (int&)m_eAction, 0, __FILE__, __LINE__);
	if (pProperty)
	{
		pProperty->SetHelpText("The action of this focus point.");
		m_InspectStateMachine.Prop_Serialize(pDef);
		m_InspectStateMachine.SetFocusPoint(this);
		m_ExamineStateMachine.Prop_Serialize(pDef);
		m_ExamineStateMachine.SetFocusPoint(this);
		m_MovementStateMachine.Prop_Serialize(pDef);
		m_MovementStateMachine.SetFocusPoint(this);
		m_TakeStateMachine.Prop_Serialize(pDef);
		m_TakeStateMachine.SetFocusPoint(this);
		m_PlacementStateMachine.Prop_Serialize(pDef);
		m_PlacementStateMachine.SetFocusPoint(this);
		pDef->Prop_AddFltrGrp_Label("Interact");
		m_puzzleKeyPadStateMachine.Prop_Serialize(pDef);
		m_puzzleKeyPadStateMachine.SetFocusPoint(this);
		m_puzzleDigitLockStateMachine.Prop_Serialize(pDef);
		m_puzzleDigitLockStateMachine.SetFocusPoint(this);
		m_puzzleBlockSliderStateMachine.Prop_Serialize(pDef);
		m_puzzleBlockSliderStateMachine.SetFocusPoint(this);
		m_puzzleWireSwapStateMachine.Prop_Serialize(pDef);
		m_puzzleWireSwapStateMachine.SetFocusPoint(this);
		GetScriptDef()->Prop_AddFltrGrp_End();
	}
}



void IInvestigationFocusPoint::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10e5fa30 // FUNCTION: SHH360 0x82b4fe70
{
	IObject::Serialize(aArchive);

	if (aArchive.IsReading())
		CreateStateMachine();
}

bool IInvestigationFocusPoint::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e5fa70 // FUNCTION: SHH360 0x82b511e8
{
	unsigned int startPos = aArchive.Pos();
	IObject::SerializePersistentData(aArchive);

	if (aArchive.IsReading())
	{
		unsigned char action;
		aArchive << action;
		m_eAction = static_cast<TIPActionEnum>(action);
	}
	else
	{
		unsigned char action = static_cast<unsigned char>(m_eAction);
		aArchive << action;
	}

	aArchive << m_bActive;

	if (aArchive.IsReading())
		CreateStateMachine();

	m_pStateMachine->SerializePersistentData(aArchive);

	if (m_eAction == TYPE_TAKE)
	{
		bool bSwitch = m_TakeStateMachine.WillSwitchToPlaceWhenDone();
		if (bSwitch)
		{
			m_PlacementStateMachine.SerializePersistentData(aArchive);
			if (aArchive.IsReading())
			{
				m_eAction = TYPE_PLACE;
				ConvertToAction(TYPE_TAKE, true);
			}
		}
	}

	return !aArchive.errorMessage;
}

void IInvestigationFocusPoint::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e5fbc0 // FUNCTION: SHH360 0x82b4f7d8
{
	IEntity::SlayEd_QueryDrawInfo(dList);

	switch (m_eAction)
	{
	case TYPE_EXAMINE:
		m_ExamineStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_INSPECT:
		m_InspectStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_MOVE:
		m_MovementStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_PLACE:
		m_PlacementStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_TAKE:
		m_TakeStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_PUZZLE_KEYPAD:
		m_puzzleKeyPadStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_PUZZLE_BLOCK_SLIDER:
		m_puzzleBlockSliderStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_PUZZLE_LOCK_DIGIT:
		m_puzzleDigitLockStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_PUZZLE_WIRE_SWAP:
		m_puzzleWireSwapStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	}
}

void IInvestigationFocusPoint::CreateStateMachine() // FUNCTION: SHH 0x10e5fd40 // FUNCTION: SHH360 0x82b4f8c8
{
	switch (m_eAction)
	{
	case TYPE_EXAMINE:
		m_pStateMachine = &m_ExamineStateMachine;
		break;
	case TYPE_INSPECT:
		m_pStateMachine = &m_InspectStateMachine;
		break;
	case TYPE_MOVE:
		m_pStateMachine = &m_MovementStateMachine;
		break;
	case TYPE_PLACE:
		m_pStateMachine = &m_PlacementStateMachine;
		break;
	case TYPE_TAKE:
		m_pStateMachine = &m_TakeStateMachine;
		break;
	case TYPE_PUZZLE_KEYPAD:
		m_pStateMachine = &m_puzzleKeyPadStateMachine;
		break;
	case TYPE_PUZZLE_BLOCK_SLIDER:
		m_pStateMachine = &m_puzzleBlockSliderStateMachine;
		break;
	case TYPE_PUZZLE_LOCK_DIGIT:
		m_pStateMachine = &m_puzzleDigitLockStateMachine;
		break;
	case TYPE_PUZZLE_WIRE_SWAP:
		m_pStateMachine = &m_puzzleWireSwapStateMachine;
		break;
	}
	Sleep();
}

void IInvestigationFocusPoint::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e5fe60 // VisualHint_Tint missing inline body in RndRenderable.h:484 (120 bytes frame reserve) // FUNCTION: SHH360 0x82b502a8
{
	if (!m_pInvestigationObject || m_pInvestigationObject != IInvestigation::GetActiveInvestigation())
		return;

	if (IInvestigation::AnInvestigationIsActive() && !IInvestigation::GetActiveInvestigation()->IsOverInteractionTarget())
		return;

	if (m_bPerformingAction)
	{
		bool bExternalAction = false;
		if (CheckForExternalActions())
			bExternalAction = true;

		if (IsPuzzle() && m_pInvestigationObject->GetPuzzleController())
		{
			if (!m_pInvestigationObject->GetPuzzleController()->ProcessState(m_input, params.elapsed))
			{
				if (m_pStateMachine && !bExternalAction)
					m_pStateMachine->ProcessState(INPUT_NONE, params.elapsed);
			}
		}
		else
		{
			if (m_pStateMachine && !bExternalAction)
				m_pStateMachine->ProcessState(m_input, params.elapsed);
		}

		if (m_bSwitchedStates || IsActionDone() || bExternalAction)
		{
			if (m_pInvestigationObject.GetPtr())
				m_pInvestigationObject->Trigger();
			if (!bExternalAction)
				CompleteAction();
		}
	}

	if (m_pStateMachine && m_pInvestigationObject->GetActiveFocusPoint() == this)
	{
		TRGB color(0.996f, 0.9098f, 0.4196f);
		if (m_pStateMachine->HasObjectAttached())
		{
			TGMMesh* pMesh = m_pStateMachine->m_pObject->Mesh();
			if (pMesh && pMesh->m_pModel.IsResourceValid())
			{
				pMesh->m_pModel->VisualHint_Tint(1.0f, color, TRGB(0.0f, 0.0f, 0.0f), false);
			}
		}
		m_pStateMachine->HighlightAdditionalObjects(params.elapsed, color);
	}

	m_input = INPUT_NONE;
}






















































































































































































void IInvestigationFocusPoint::WakeUp() // FUNCTION: SHH 0x10e602e0 // FUNCTION: SHH360 0x82b4f970
{

	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}

void IInvestigationFocusPoint::Sleep() // FUNCTION: SHH 0x10e60300 // FUNCTION: SHH360 0x82b4f980
{

	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}

void IInvestigationFocusPoint::PerformAction() // FUNCTION: SHH 0x10e60320 // FUNCTION: SHH360 0x82b50608
{
	m_bSwitchedStates = false;



	SendActionTriggers();

	if (m_pStateMachine)
		m_pStateMachine->StartState();

	m_bPerformingAction = true;
}

bool IInvestigationFocusPoint::IsPreformingAction() // FUNCTION: SHH 0x10e60370 // FUNCTION: SHH360 0x82b4fed0
{
	if (IsPuzzle())
	{
		return !m_pStateMachine->IsDone();
	}
	else
	{
		if (m_bSwitchedStates)
		{
			m_bSwitchedStates = false;
			return false;
		}

		return IsActive();
	}
}

bool IInvestigationFocusPoint::IsActionDone() // FUNCTION: SHH 0x10e603e0 // FUNCTION: SHH360 0x82b4f990
{
	bool result = false;

	if (m_pStateMachine)
		result = m_pStateMachine->IsDone();

	return result;
}


void IInvestigationFocusPoint::CompleteAction() // FUNCTION: SHH 0x10e60420 // FUNCTION: SHH360 0x82b4f9c0
{
	m_bPerformingAction = false;
}
bool IInvestigationFocusPoint::CheckForExternalActions() // FUNCTION: SHH 0x10e60440 // FUNCTION: SHH360 0x82b4f9d0
{
	if (m_pStateMachine)
		return m_pStateMachine->CheckForExternalActions();

	return false;
}


void IInvestigationFocusPoint::Trigger() // FUNCTION: SHH 0x10e60480 // FUNCTION: SHH360 0x82b4ff90
{
	Parent::Trigger();
	Activate();
}
void IInvestigationFocusPoint::UnTrigger() // FUNCTION: SHH 0x10e604a0 // FUNCTION: SHH360 0x82b4ffc8
{
	Parent::UnTrigger();
	Deactivate();
}
void IInvestigationFocusPoint::Ghost() // FUNCTION: SHH 0x10e604c0 // FUNCTION: SHH360 0x82b50000
{
	Deactivate();
}
void IInvestigationFocusPoint::UnGhost() // FUNCTION: SHH 0x10e604e0 // FUNCTION: SHH360 0x82b50010
{
	Activate();

	if (m_pInvestigationObject.GetPtr())
	{
		m_pInvestigationObject->UnGhost();
	}
}


void IInvestigationFocusPoint::Deactivate() // FUNCTION: SHH 0x10e60530 // FUNCTION: SHH360 0x82b4f9f8
{
	m_bActive = false;
}

void IInvestigationFocusPoint::Activate() // FUNCTION: SHH 0x10e60550 // FUNCTION: SHH360 0x82b4fa08
{
	m_bActive = true;
}

bool IInvestigationFocusPoint::IsActive() // FUNCTION: SHH 0x10e60570 // FUNCTION: SHH360 0x82b4fa18
{
	return m_bActive;
}

bool IInvestigationFocusPoint::IsPerformingAction() // FUNCTION: SHH 0x10e60590 // FUNCTION: SHH360 0x82b4fa20
{
	return m_bPerformingAction;
}
void IInvestigationFocusPoint::AttachItem(IInstancePtr<IObject> pItem) // FUNCTION: SHH 0x10e605b0 // FUNCTION: SHH360 0x82b50118
{
	if (m_pStateMachine)
		m_pStateMachine->SetObject(pItem);
}


bool IInvestigationFocusPoint::HasItemAttached() // FUNCTION: SHH 0x10e60620 // FUNCTION: SHH360 0x82b50068
{
	return m_pStateMachine->HasObjectAttached();
}

IInvestigationFocusState* IInvestigationFocusPoint::GetState() // FUNCTION: SHH 0x10e60650 // FUNCTION: SHH360 0x82b4fa28
{
	return m_pStateMachine;
}

void IInvestigationFocusPoint::PlayerInput(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e60670 // FUNCTION: SHH360 0x82b4fa30
{
	m_input = input;
}

void IInvestigationFocusPoint::SystemInput_Interrupt() // FUNCTION: SHH 0x10e60690 // FUNCTION: SHH360 0x82b4fa38
{
	m_input = INPUT_INTERRUPT;
}
void IInvestigationFocusPoint::SendActionTriggers() // FUNCTION: SHH 0x10e606b0 // FUNCTION: SHH360 0x82b50160
{
	for (int i = 0; i < m_dActionTriggerList.Length(); ++i)
	{
		if (m_dActionTriggerList.At(i) == this)
			Trigger();
		else
			SendTrigger(m_dActionTriggerList.At(i), false);
	}
}


bool IInvestigationFocusPoint::IsPuzzle() // FUNCTION: SHH 0x10e60760 // FUNCTION: SHH360 0x82b4fa48
{
	if (m_eAction == TYPE_PUZZLE_LOCK_DIGIT || m_eAction == TYPE_PUZZLE_BOOK
		|| m_eAction == TYPE_PUZZLE_BLOCK_SLIDER || m_eAction == TYPE_PUZZLE_WIRE_SWAP
		|| m_eAction == TYPE_PUZZLE_KEYPAD)
		return true;
	return false;
}




bool IInvestigationFocusPoint::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e607b0 // FUNCTION: SHH360 0x82b4fa80
{

	if (input == INPUT_BACK)
		return false;



	return m_pStateMachine->IsThisInputConsumed(input);
}

void IInvestigationFocusPoint::ConvertToAction(TIPActionEnum eNewAction, bool bSetForTransitionBack) // FUNCTION: SHH 0x10e607f0 // FUNCTION: SHH360 0x82b50fb0
{
	IInvestigationFocusState* pNewState = 0;

	switch (eNewAction)
	{
	case TYPE_INSPECT:
		pNewState = &m_InspectStateMachine;
		break;
	case TYPE_EXAMINE:
		pNewState = &m_ExamineStateMachine;
		break;
	case TYPE_MOVE:
		pNewState = &m_MovementStateMachine;
		break;
	case TYPE_TAKE:
		if (bSetForTransitionBack && m_eAction == TYPE_PLACE)
		{
			m_TakeStateMachine.SetHoldInHand(false);
			m_TakeStateMachine.SwitchToPlaceWhenDone();
			if (!m_TakeStateMachine.m_SndTake.IsValid() && !m_PlacementStateMachine.m_takeSound.IsEmpty())
				m_TakeStateMachine.m_SndTake.Init(m_PlacementStateMachine.m_takeSound);
			m_TakeStateMachine.ReplicateTriggerList(m_PlacementStateMachine.GetTakeTriggers());
		}
		pNewState = &m_TakeStateMachine;
		break;
	case TYPE_PLACE:
		pNewState = &m_PlacementStateMachine;
		break;
	}

	if (pNewState)
	{
		pNewState->SetObject(m_pStateMachine->m_pObject.GetPtr());
		pNewState->m_dAdditionalHighlightObjects.Clear();
		for (int i = 0; i < m_pStateMachine->m_dAdditionalHighlightObjects.Length(); ++i)
			pNewState->m_dAdditionalHighlightObjects.Add(m_pStateMachine->m_dAdditionalHighlightObjects[i]);
		pNewState->m_pAttachTo = m_pStateMachine->m_pAttachTo;
		pNewState->m_idsAttachPntName = m_pStateMachine->m_idsAttachPntName;
		m_pStateMachine = pNewState;
	}

	m_pStateMachine->SetFocusPoint(this);
	m_eAction = eNewAction;
	m_bSwitchedStates = true;
	Activate();
}












































































void IInvestigationFocusPoint::SetAction(TIPActionEnum action) // FUNCTION: SHH 0x10e60a50 // FUNCTION: SHH360 0x82b4faa8
{
	m_eAction = action;
}
void IInvestigationFocusPoint::HandleTakePlaceSerialize() // FUNCTION: SHH 0x10e60a70 // FUNCTION: SHH360 0x82b511c8
{
	m_eAction = TYPE_PLACE;
	m_pStateMachine = &m_PlacementStateMachine;
	ConvertToAction(TYPE_TAKE, true);
}

void IInvestigationFocusPoint::SetActionDelay(float actionDelay) // FUNCTION: SHH 0x10e60ab0 // FUNCTION: SHH360 0x82b4fab0
{
	m_InspectStateMachine.SetActionDelay(actionDelay);
	m_MovementStateMachine.SetActionDelay(actionDelay);
	m_TakeStateMachine.SetActionDelay(actionDelay);
	m_PlacementStateMachine.SetActionDelay(actionDelay);
	m_ExamineStateMachine.SetActionDelay(actionDelay);
	m_puzzleKeyPadStateMachine.SetActionDelay(actionDelay);
	m_puzzleBlockSliderStateMachine.SetActionDelay(actionDelay);
	m_puzzleDigitLockStateMachine.SetActionDelay(actionDelay);
	m_puzzleWireSwapStateMachine.SetActionDelay(actionDelay);
}

void IInvestigationFocusPoint::SetExitDelay(float exitDelay) // FUNCTION: SHH 0x10e60c30 // FUNCTION: SHH360 0x82b4fb00
{


	m_InspectStateMachine.SetExitDelay(exitDelay);
	m_MovementStateMachine.SetExitDelay(exitDelay);
	m_TakeStateMachine.SetExitDelay(exitDelay);
	m_PlacementStateMachine.SetExitDelay(exitDelay);
	m_ExamineStateMachine.SetExitDelay(exitDelay);
	m_puzzleKeyPadStateMachine.SetExitDelay(exitDelay);
	m_puzzleBlockSliderStateMachine.SetExitDelay(exitDelay);
	m_puzzleDigitLockStateMachine.SetExitDelay(exitDelay);
	m_puzzleWireSwapStateMachine.SetExitDelay(exitDelay);
}

bool IInvestigationFocusPoint::DoesThisInputActivateThisFocusPoint() // FUNCTION: SHH 0x10e60db0 // FUNCTION: SHH360 0x82b4fb50
{
	return m_pStateMachine->DoesThisInputActivateThisFocusPoint();
}




const char* IInvestigationFocusPoint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e60de0
{
	return "TriggerBound";
}

void IInvestigationFocusPoint::UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes) // FUNCTION: SHH 0x10e60df0 // FUNCTION: SHH360 0x82b4fb78
{
	Parent::UpdateIDLinks(aIDLinkHash, nUpdateTypes);
}
void IInvestigationFocusPoint::InitInLevel() // FUNCTION: SHH 0x10e60e10 // FUNCTION: SHH360 0x82b4fb80
{
	IObject::InitInLevel();
	if (m_pStateMachine)
	{
		m_pStateMachine->SetFocusPoint(this);
		m_pStateMachine->Init();
	}
}


void IInvestigationFocusPoint::DisplayInvitation() // FUNCTION: SHH 0x10e60e60 // FUNCTION: SHH360 0x82b4fbd8
{
}





void IInvestigationFocusPoint::RemoveInvitation() // FUNCTION: SHH 0x10e60e70 // FUNCTION: SHH360 0x82b4fbe0
{
}






void IInvestigationFocusPoint::RemoveAllMessages() // FUNCTION: SHH 0x10e60e80 // FUNCTION: SHH360 0x82b4fbe8
{
}





// FUNCTION: SHH 0x10e61aa0 ??_GIInvestigationFocusPoint@@UAEPAXI@Z // FUNCTION: SHH360 0x82b50c78
// FUNCTION: SHH 0x10e61ed0 ??1IInvestigationFocusPoint@@UAE@XZ


// FUNCTION: SHH 0x10e61ae0 ??1IInvestigationFocusState_Inspect@@QAE@XZ
// FUNCTION: SHH 0x10e61b10 ??1IInvestigationFocusState_Move@@QAE@XZ
// FUNCTION: SHH 0x10e61bb0 ??1IInvestigationFocusState_Take@@QAE@XZ
// FUNCTION: SHH 0x10e61c50 ??1IInvestigationFocusState_Place@@QAE@XZ
// FUNCTION: SHH 0x10e61d80 ??1IInvestigationFocusState_Examine@@QAE@XZ
// FUNCTION: SHH 0x10e61db0 ??1TInvestigationFocusState_PuzzleKeyPad@@QAE@XZ
// FUNCTION: SHH 0x10e61de0 ??1TInvestigationFocusState_PuzzleBlockSlider@@QAE@XZ
// FUNCTION: SHH 0x10e61e10 ??1TInvestigationFocusState_PuzzleDigitLock@@QAE@XZ
// FUNCTION: SHH 0x10e61ea0 ??1TInvestigationFocusState_PuzzleWirePlacement@@QAE@XZ

// FUNCTION: SHH 0x10e62160 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b4fc38
template IInstance* TScriptDefTemplate<IInvestigationFocusPoint>::CreateInstance();
// FUNCTION: SHH 0x10e622e0 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b500a0
template TTypeInfoPrim TScriptDefTemplate<IInvestigationFocusPoint>::GetTypeInfo();
// FUNCTION: SHH 0x10e62310 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b50cc8
template IInstance* TScriptDefTemplate<IInvestigationFocusPoint>::CreateDefaultInstance();

#include "SHV_TBlurJitter.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10e620e0 ??0?$TArray@UTBlurJitter@@@@QAE@XZ // FUNCTION: SHH360 0x82b4fd60
template TArray<TBlurJitter>::TArray();

// FUNCTION: SHH 0x10e624b0 ??_G?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b4fd10

// FUNCTION: SHH360 0x82b4f708 ??0TXML2DGridLocation@@QAA@XZ
// FUNCTION: SHH360 0x82b4f718 ?SetFocusPoint@IInvestigationFocusState@@QAAXPAUIInvestigationFocusPoint@@@Z
// FUNCTION: SHH360 0x82b4f768 ??1?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@UAA@XZ
// FUNCTION: SHH360 0x82b4fbf0 ??0?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b4fdb8 ??$?9UIInvestigation@@@@YA_NABU?$IInstancePtr@UIInvestigation@@@@PAUIInvestigation@@@Z
// FUNCTION: SHH360 0x82b4fe68 ?GetPuzzleController@IInvestigation@@QAAPAUIInvestigationPuzzleController@@XZ
// FUNCTION: SHH360 0x82b50110 ??C?$IInstancePtr@UIInvestigation@@@@QBAPAUIInvestigation@@XZ
// FUNCTION: SHH360 0x82b50ac0 ?SetInvitationTID@IInvestigationFocusState@@QAAXUTIDString@@@Z
// FUNCTION: SHH360 0x82b4f720 ?SetActionDelay@IInvestigationFocusState@@QAAXM@Z
// FUNCTION: SHH360 0x82b4f730 ?SetExitDelay@IInvestigationFocusState@@QAAXM@Z
// FUNCTION: SHH360 0x82b4f740 ?GetTakeTriggers@IInvestigationFocusState_Place@@QAAAAU?$TArray@U?$IInstancePtr@UIObject@@@@@@XZ
// FUNCTION: SHH360 0x82b4f748 ?SwitchToPlaceWhenDone@IInvestigationFocusState_Take@@QAAXXZ
// FUNCTION: SHH360 0x82b4f758 ?WillSwitchToPlaceWhenDone@IInvestigationFocusState_Take@@QAA_NXZ
// FUNCTION: SHH360 0x82b4f760 ?SetHoldInHand@IInvestigationFocusState_Take@@QAAX_N@Z
// FUNCTION: SHH360 0x82b4fb68 ?SlayEd_QueryDrawSpriteID@IInvestigationFocusPoint@@QAAPBDXZ
// FUNCTION: SHH360 0x82b507f8 ??0TInvestigationFocusState_PuzzleWirePlacement@@QAA@XZ
// FUNCTION: SHH360 0x82b50840 ??0TInvestigationFocusState_PuzzleBlockSlider@@QAA@XZ
// FUNCTION: SHH360 0x82b50890 ??0TInvestigationFocusState_PuzzleKeyPad@@QAA@XZ

// FUNCTION: SHH360 0x831980f0 static ??__E__s_IInvestigationFocusPointScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e09f8 static ??__F__s_IInvestigationFocusPointScriptDef@@YAXXZ
