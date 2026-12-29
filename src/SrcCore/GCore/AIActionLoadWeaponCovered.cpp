#include "AIActionLoadWeaponCovered.h"
#include "IAIHint.h"



























TAIActionLoadWeaponCovered::TAIActionLoadWeaponCovered() // FUNCTION: SHH 0x1067cd70 // FUNCTION: SHH360 0x8262c6e8
{

}

TAIActionLoadWeaponCovered::~TAIActionLoadWeaponCovered() // FUNCTION: SHH 0x1067cd90 // FUNCTION: SHH360 0x8262c728
{

}









bool TAIActionLoadWeaponCovered::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067cdb0 // FUNCTION: SHH360 0x8262c738
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!AtValidCoverHint(pAI, 0, true, TACTICS_Standard))
	{
		return false;
	}

	return true;
}









bool TAIActionLoadWeaponCovered::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067ce00 // FUNCTION: SHH360 0x8262c7b0
{



	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!AtValidCoverHint(pAI, 0, true, TACTICS_Standard))
	{
		return false;
	}

	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067ce80 ??_ETAIActionLoadWeaponCovered@@UAEPAXI@Z // FUNCTION: SHH360 0x8262c828
