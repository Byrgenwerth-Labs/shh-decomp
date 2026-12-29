#include "SHV_AIActionRushPosition.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIStateBase.h"
#include "../../SrcCore/GCore/AIStateGoto.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/AIMgr.h"
#include "../../SrcCore/GCore/AIPathFinder.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"



















TIDString TAIActionRushPosition::AGGRESSIVE_ID = TIDStringLiteral("Aggressive"); // GLOBAL: SHH 0x11debee8








TAIActionRushPosition::TAIActionRushPosition() // FUNCTION: SHH 0x10e02900 // FUNCTION: SHH360 0x82b101e8
{

}

TAIActionRushPosition::~TAIActionRushPosition() // FUNCTION: SHH 0x10e02920 // FUNCTION: SHH360 0x82b10228
{

}










void TAIActionRushPosition::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e02940 // FUNCTION: SHH360 0x82b10238
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Bool, 1);










}









void TAIActionRushPosition::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10e02970 // FUNCTION: SHH360 0x82b10280
{
	Parent::ActivateAction(pAI, worldState);

	pAI->SetState(STATE_Goto);
	TAIStateGoto* pState = (TAIStateGoto*)pAI->GetActiveState(STATE_Goto);
	if (pState)
	{
		pState->SetDestPosition(pAI->GetBrain()->Get_TargetPosition(), TVector::ZERO, false);
		pState->SetDistanceThreshold(120.0f);
		pAI->GetBrain()->Set_HeadTrackTarget(true);
		pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);
	}




}









bool TAIActionRushPosition::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e02a10 // FUNCTION: SHH360 0x82b10318
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	if (TAITools::AllowCover(pAI))
		return false;

	if (pAI->GetBrain()->Get_Awareness() < AWARE_Alert)
		return false;

	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	if (pAI->GetWorkingMemory()->FindWMFact(factQuery))
		return false;

#ifdef _XBOX
	if (TAITools::CanMoveTo(pAI, pAI->GetBrain()->Get_TargetPosition()))
#else
	if (TAITools::CanMoveTo(pAI, pAI->GetBrain()->Get_TargetPosition(), 6.0f))
#endif
	{
		if (TAIMgr::GetPathFinder()->HasPath(pAI, pAI->GetBrain()->Get_TargetPosition(), PATHTYPE_INVALID))
			return true;
	}
	return false;

















}









bool TAIActionRushPosition::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e02bc0 // FUNCTION: SHH360 0x82b10418
{
	if (!Parent::ValidateAction(pAI))
		return false;

	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Failed)
		return false;

	return true;








}









bool TAIActionRushPosition::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e02c10 // FUNCTION: SHH360 0x82b10490
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;

	if (pAI->GetBrain()->Get_TargetVisibleFromWeapon())
		return true;

	return false;








}









void TAIActionRushPosition::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10e02c70 // FUNCTION: SHH360 0x82b10508
{
	Parent::DeactivateAction(pAI);
	if (!pAI)
		return;

	pAI->GetBrain()->Set_HeadTrackTarget(false);
	if (pAI->GetBrain()->Get_TargetVisibleFromWeapon())
		pAI->ClearState(STATE_Goto);








}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e02dc0 ??_GTAIActionRushPosition@@UAEPAXI@Z // FUNCTION: SHH360 0x82b10568

// FUNCTION: SHH360 0x83197228 static ??__E?AGGRESSIVE_ID@TAIActionRushPosition@@2UTIDString@@A@@YAXXZ
// FUNCTION: SHH360 0x832e0738 static ??__F?AGGRESSIVE_ID@TAIActionRushPosition@@2UTIDString@@A@@YAXXZ
