#include "AISensorInterestPoint.h"
#include "AIWorldState.h"





























TAISensorInterestPoint::TAISensorInterestPoint() : m_bUseFOV(false) // FUNCTION: SHH 0x106913f0 // FUNCTION: SHH360 0x82639b88
{

}









void TAISensorInterestPoint::Save() // FUNCTION: SHH 0x10691420 // FUNCTION: SHH360 0x82639bd8
{

}

void TAISensorInterestPoint::Load() // FUNCTION: SHH 0x10691430 // FUNCTION: SHH360 0x82639be0
{

}

bool TAISensorInterestPoint::SetupValidator(TAIHintValidatorStruct& validator) // FUNCTION: SHH 0x10691440 // FUNCTION: SHH360 0x82639c68
{
	if (!Parent::SetupValidator(validator))
		return false;
	validator.validatorCallback = HintValidatorCallback;
	return true;




}

bool TAISensorInterestPoint::HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint) // FUNCTION: SHH 0x10691470 // FUNCTION: SHH360 0x82639be8
{
	if (!Parent::HintValidatorCallback(pAI, pSensor, pHint))
		return false;
	return true;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106914c0 ??_ETAISensorInterestPoint@@UAEPAXI@Z // FUNCTION: SHH360 0x82639c18

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82639bd0 ??1TAISensorInterestPoint@@UAA@XZ
