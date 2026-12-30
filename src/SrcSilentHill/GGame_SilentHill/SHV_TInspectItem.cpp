#include "SHV_TInspectItem.h"

TInspectItem::TInspectItem() : // FUNCTION: SHH 0x10ee3e20 // FUNCTION: SHH360 0x82ba5640
#ifndef _XBOX
	m_input(INPUT_NONE),
#endif
	m_bPerformingAction(false)
{
}

void TInspectItem::Init(IInstancePtr<IObject> pItem, float depth, float xRotation, float yRotation, float zRotation, bool bInspectFromInventory) // FUNCTION: SHH 0x10ee3e50 // FUNCTION: SHH360 0x82ba5598
{
	m_InspectStateMachine.SetFocusPoint(0);
	m_InspectStateMachine.SetObject(pItem);
	m_InspectStateMachine.Init();
	m_InspectStateMachine.SetToRunOutsideOfInvestigation();
	m_InspectStateMachine.SetUIMode(true);
	m_InspectStateMachine.SetInspectFromInventory(bInspectFromInventory);
	m_InspectStateMachine.SetObjectDistance(depth);
	m_InspectStateMachine.SetObjectRotation(xRotation, yRotation);
}

bool TInspectItem::Tick(float elapsed) // FUNCTION: SHH 0x10ee3f20 // FUNCTION: SHH360 0x82ba54d0
{
	if (m_bPerformingAction)
	{
		bool bExternalAction = false;
		if (CheckForExternalActions())
			bExternalAction = true;

		if (!bExternalAction)
			m_InspectStateMachine.ProcessState(m_input, elapsed);

		if (IsActionDone() || bExternalAction)
		{
			if (!bExternalAction)
				CompleteAction();
		}

	}



	m_input = INPUT_NONE;
	return m_bPerformingAction;
}

bool TInspectItem::IsPerformingAction() const // FUNCTION: SHH 0x10ee3fb0 // FUNCTION: SHH360 0x82ba5410
{
	return m_bPerformingAction;
}

void TInspectItem::StartInspect() // FUNCTION: SHH 0x10ee3fd0 // FUNCTION: SHH360 0x82ba5418
{
	m_InspectStateMachine.StartState();
	m_bPerformingAction = true;
}

void TInspectItem::PlayerInput_Action() // FUNCTION: SHH 0x10ee4000 // FUNCTION: SHH360 0x82ba5460
{
	m_input = INPUT_ACTION;
}

void TInspectItem::PlayerInput_Back() // FUNCTION: SHH 0x10ee4020 // FUNCTION: SHH360 0x82ba5470
{
	m_input = INPUT_BACK;
}

void TInspectItem::SystemInput_Interrupt() // FUNCTION: SHH 0x10ee4040 // FUNCTION: SHH360 0x82ba5480
{
	m_input = INPUT_INTERRUPT;
}



bool TInspectItem::IsActionDone() // FUNCTION: SHH 0x10ee4060 // FUNCTION: SHH360 0x82ba5490
{
	bool bDone = m_InspectStateMachine.IsDone();
	return bDone;
}

void TInspectItem::CompleteAction() // FUNCTION: SHH 0x10ee4090 // FUNCTION: SHH360 0x82ba54a8
{
	m_bPerformingAction = false;
}

bool TInspectItem::CheckForExternalActions() // FUNCTION: SHH 0x10ee40b0 // FUNCTION: SHH360 0x82ba54b8
{
	return m_InspectStateMachine.CheckForExternalActions();
}
// FUNCTION: SHH360 0x82ba53d8 ?SetToRunOutsideOfInvestigation@IInvestigationFocusState_Inspect@@QAAXXZ
// FUNCTION: SHH360 0x82ba53e8 ?SetObjectDistance@IInvestigationFocusState_Inspect@@QAAXM@Z
// FUNCTION: SHH360 0x82ba53f0 ?SetObjectRotation@IInvestigationFocusState_Inspect@@QAAXMM@Z
// FUNCTION: SHH360 0x82ba5400 ?SetUIMode@IInvestigationFocusState_Inspect@@QAAX_N@Z
// FUNCTION: SHH360 0x82ba5408 ?SetInspectFromInventory@IInvestigationFocusState_Inspect@@QAAX_N@Z
