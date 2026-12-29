#include "AIActionAttackObject.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"

#include "AIWeaponTools.h"
#include "AIAttributes.h"

























void TAIActionAttackObject::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10678740 // FUNCTION: SHH360 0x826291b0
{
	Parent::InitAction(pActionRecord);







	m_worldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);
	m_worldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);







	m_worldStateEffects.SetWSProp(WSK_ObjectDestroyed, 0, WST_Variable, WSK_ObjectDestroyed);
}









void TAIActionAttackObject::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x106787a0 // FUNCTION: SHH360 0x82629230
{
	Parent::ActivateAction(pAI, worldState);

	TAITools::HandleAIInCombat(pAI);

	pAI->GetBrain()->Set_LastAttackTimeRanged(TAITools::GetElapsedTime());

	pAI->LayerState(STATE_Sequence);

}









void TAIActionAttackObject::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10678800 // FUNCTION: SHH360 0x82629288
{
	Parent::DeactivateAction(pAI);
}









bool TAIActionAttackObject::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10678820 // FUNCTION: SHH360 0x82629290
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	TAIWorldStateProperty* pProp = worldStateGoal.GetWSProp(WSK_ObjectDestroyed);
#ifdef _XBOX
	if (!pProp || pProp->m_hWSValue == 0)
#else
	if (!pProp || pProp->m_nWSValue == 0)
#endif
	{
		return false;
	}



	if (!TAIWeaponTools::CanShoot(pAI))
	{
		return false;
	}
	if (pAI->GetBrain()->Get_DistanceToEnemy() < pAI->GetAttributes()->Get_MinDistForRangedAttacks())
	{
		return false;
	}

	return true;
}









bool TAIActionAttackObject::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x106788d0 // FUNCTION: SHH360 0x82629328
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}




	if (pAI->GetBrain()->Get_DistanceToEnemy() < pAI->GetAttributes()->Get_MinDistForRangedAttacks())
	{
		return false;
	}



	if (!TAIWeaponTools::CanShoot(pAI))
	{
		return false;
	}
	return true;



}









bool TAIActionAttackObject::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10678960 // FUNCTION: SHH360 0x826293a8
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (!pState || pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;



}
