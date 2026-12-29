#include "AIActionLoadWeapon.h"
#include "GObjects/AI.h"
#include "AIWeaponTools.h"






























TAIActionLoadWeapon::TAIActionLoadWeapon() // FUNCTION: SHH 0x1067cb60 // FUNCTION: SHH360 0x8262c490
{

}

TAIActionLoadWeapon::~TAIActionLoadWeapon() // FUNCTION: SHH 0x1067cb80 // FUNCTION: SHH360 0x8262c4d0
{

}










void TAIActionLoadWeapon::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067cba0 // FUNCTION: SHH360 0x8262c4e0
{
	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);







	m_worldStateEffects.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);

}










void TAIActionLoadWeapon::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067cbe0 // FUNCTION: SHH360 0x8262c540
{
	Parent::ActivateAction(pAI, worldState);
	pAI->LayerState(STATE_Sequence);








}









bool TAIActionLoadWeapon::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067cc10 // FUNCTION: SHH360 0x8262c578
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!TAIWeaponTools::HasRangedWeapon(pAI, true))
	{
		return false;
	}

	return true;
}









bool TAIActionLoadWeapon::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067cc60 // FUNCTION: SHH360 0x8262c5e8
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}

	if (StateFailed(pAI, STATE_Sequence))
	{
		return false;
	}



	return true;
}










bool TAIActionLoadWeapon::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067cca0 // FUNCTION: SHH360 0x8262c650
{
	if (StateComplete(pAI, STATE_Sequence))
		return true;
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067cd30 ??_ETAIActionLoadWeapon@@UAEPAXI@Z // FUNCTION: SHH360 0x8262c688
