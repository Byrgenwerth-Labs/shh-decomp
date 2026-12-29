#include "AIActionArmWeapon.h"
#include "GObjects/AI.h"
#include "AIWeaponTools.h"
#include "AIStateBase.h"


























TAIActionArmWeapon::TAIActionArmWeapon() // FUNCTION: SHH 0x10676770 // FUNCTION: SHH360 0x826279d8
{

}

TAIActionArmWeapon::~TAIActionArmWeapon() // FUNCTION: SHH 0x10676790 // FUNCTION: SHH360 0x82627a18
{

}










void TAIActionArmWeapon::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x106767b0 // FUNCTION: SHH360 0x82627a28
{
	Parent::InitAction(pActionRecord);











	m_worldStateEffects.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);

}










void TAIActionArmWeapon::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x106767e0 // FUNCTION: SHH360 0x82627a70
{
	Parent::ActivateAction(pAI, worldState);
	pAI->SetState(STATE_Sequence);




}









bool TAIActionArmWeapon::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10676810 // FUNCTION: SHH360 0x82627aa8
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!TAIWeaponTools::HasAnyWeapon(pAI))
	{
		return false;
	}

	return true;
}









bool TAIActionArmWeapon::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10676860 // FUNCTION: SHH360 0x82627b10
{



	return true;
}









bool TAIActionArmWeapon::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10676870 // FUNCTION: SHH360 0x82627b18
{


	TAIWorldStateProperty* pProp = pAI->GetWorldState()->GetWSProp(WSK_WeaponArmed); // R36: The original looks up weapon state before checking the sequence.

	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
	{
		return true;
	}

	return false;

}


void TAIActionArmWeapon::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x106768c0 // FUNCTION: SHH360 0x82627b78
{
	Parent::DebugText(debugText, pAI);
}


void TAIActionArmWeapon::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x106768e0 // FUNCTION: SHH360 0x82627b80
{

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10676950 ??_ETAIActionArmWeapon@@UAEPAXI@Z // FUNCTION: SHH360 0x82627b88
