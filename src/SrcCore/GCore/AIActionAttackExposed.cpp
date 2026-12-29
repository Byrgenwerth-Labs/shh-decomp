#include "AIActionAttackExposed.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
#include "AIWeaponTools.h"
#include "AIAttributes.h"



























TAIActionAttackExposed::TAIActionAttackExposed() // FUNCTION: SHH 0x10677250 // FUNCTION: SHH360 0x82628260
{

}

TAIActionAttackExposed::~TAIActionAttackExposed() // FUNCTION: SHH 0x10677270 // FUNCTION: SHH360 0x826282a0
{

}










void TAIActionAttackExposed::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10677290 // FUNCTION: SHH360 0x826282b0
{
	Parent::InitAction(pActionRecord);







	m_worldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);
	m_worldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);







	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);
	m_worldStateEffects.SetWSProp(WSK_TargetIsSuppressed, 0, WST_Int, 1);

}










void TAIActionAttackExposed::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10677300 // FUNCTION: SHH360 0x82628350
{
	Parent::ActivateAction(pAI, worldState);

	TAITools::HandleAIInCombat(pAI);

	pAI->GetBrain()->Set_LastAttackTimeRanged(TAITools::GetElapsedTime());

	pAI->LayerState(STATE_Sequence);

	TAITools::OfferDialog(pAI, "HIT");





}









bool TAIActionAttackExposed::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10677370 // FUNCTION: SHH360 0x826284a0
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetVisibleFromWeapon())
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









	if (TooCloseToDestination(pAI))
		return false;
	return true;
}







bool TAIActionAttackExposed::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10677460 // FUNCTION: SHH360 0x82628540
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetVisibleFromWeapon())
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










	if (TooCloseToDestination(pAI))
	{
		return false;
	}

	if (!TAIWeaponTools::CurrentWeaponHasAmmo(pAI))
		return false;
	return true;
}









bool TAIActionAttackExposed::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10677540 // FUNCTION: SHH360 0x826283b8
{
	if (!Parent::IsActionComplete(pAI))
	{
		return false;
	}

	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (!pState || pState->GetStatus() == STATESTATUS_Complete)
	{
		return true;
	}

	return false;
}

void TAIActionAttackExposed::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10677590 // FUNCTION: SHH360 0x82628430
{
	Parent::DebugText(debugText, pAI);
}

bool TAIActionAttackExposed::TooCloseToDestination(TAI* pAI) // FUNCTION: SHH 0x106775b0 // FUNCTION: SHH360 0x82628438
{

















	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10677690 ??_GTAIActionAttackExposed@@UAEPAXI@Z // FUNCTION: SHH360 0x82628440

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82628250 ?Set_LastAttackTimeRanged@TAIBrain@@QAAXM@Z
// FUNCTION: SHH360 0x82628258 ?Get_MinDistForRangedAttacks@TAIAttributes@@QAAMXZ
