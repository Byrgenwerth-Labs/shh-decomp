#include "AIActionFaceTarget.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
#include "IContainmentRegion.h"

























TAIActionFaceTarget::TAIActionFaceTarget() // FUNCTION: SHH 0x1067aa60 // FUNCTION: SHH360 0x8262ac00
{

}

TAIActionFaceTarget::~TAIActionFaceTarget() // FUNCTION: SHH 0x1067aa80 // FUNCTION: SHH360 0x8262ac40
{

}










void TAIActionFaceTarget::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067aaa0 // FUNCTION: SHH360 0x8262ac50
{
	Parent::InitAction(pActionRecord);









	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Int, 1);

}










void TAIActionFaceTarget::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067aad0 // FUNCTION: SHH360 0x8262ac98
{
	Parent::ActivateAction(pAI, worldState);
	pAI->SetState(STATE_Sequence);

}









bool TAIActionFaceTarget::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067ab00 // FUNCTION: SHH360 0x8262acd0
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	if (!TAITools::TargetVisibleFrom(pAI, 0, 0, 0, 0))
		return false;

	if (!(pAI->GetBrain()->Get_TargetType() & TARGET_Character))
		return false;
#ifndef _XBOX
	if (pAI->GetBrain()->Get_ContainmentRegion())
	{
		IContainmentRegion* pRegion = pAI->GetBrain()->Get_ContainmentRegion();
		if (pRegion->ContainsSenses() && !pRegion->PointInRegion(pAI->GetBrain()->Get_TargetPosition(), 6.0f))
			return false;
	}
#endif
	return true;
















}









bool TAIActionFaceTarget::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067abf0 // FUNCTION: SHH360 0x8262ad50
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!TAITools::CanAttackMelee(pAI))
	{
		return false;
	}



	if (!(pAI->GetBrain()->Get_TargetType() & TARGET_Character))
	{
		return false;
	}
	return true;




}









bool TAIActionFaceTarget::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067ac50 // FUNCTION: SHH360 0x8262adc0
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067ad10 ??_GTAIActionFaceTarget@@UAEPAXI@Z // FUNCTION: SHH360 0x8262ae08
