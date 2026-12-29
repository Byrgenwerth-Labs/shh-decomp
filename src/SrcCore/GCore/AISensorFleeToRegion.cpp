#include "AISensorFleeToRegion.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "IAIHint.h"

































TAISensorFleeToRegion::TAISensorFleeToRegion() : m_bUseFOV(false) // FUNCTION: SHH 0x1068f950 // FUNCTION: SHH360 0x82638a38
{

}









void TAISensorFleeToRegion::Save() // FUNCTION: SHH 0x1068f980 // FUNCTION: SHH360 0x82638a88
{

}

void TAISensorFleeToRegion::Load() // FUNCTION: SHH 0x1068f990 // FUNCTION: SHH360 0x82638a90
{

}

bool TAISensorFleeToRegion::SetupValidator(TAIHintValidatorStruct& validator) // FUNCTION: SHH 0x1068f9a0 // FUNCTION: SHH360 0x82638b50
{
	if (!Parent::SetupValidator(validator))
		return false;
	validator.validatorCallback = HintValidatorCallback;
	return true;




}

bool TAISensorFleeToRegion::HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint) // FUNCTION: SHH 0x1068f9d0 // FUNCTION: SHH360 0x82638a98
{
	if (pAI->GetBrain()->Get_TargetObject())
	{
		if (!pHint->IsTacticallyValid(pAI, 0, 0, (EAITacticsStrictnessLevel)1))
			return false;
	}
	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068fa50 ??_ETAISensorFleeToRegion@@UAEPAXI@Z // FUNCTION: SHH360 0x82638b00

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82638a80 ??1TAISensorFleeToRegion@@UAA@XZ
