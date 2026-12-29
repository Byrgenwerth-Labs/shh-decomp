#include "AISensorCoverRegion.h"
#include "AIWorldState.h"
#include "AISensorCoverPoint.h"
#include "GObjects/AI.h"

































TAISensorCoverRegion::TAISensorCoverRegion() : m_bUseFOV(false) // FUNCTION: SHH 0x1068ef30 // FUNCTION: SHH360 0x82638360
{

}









void TAISensorCoverRegion::Save() // FUNCTION: SHH 0x1068ef60 // FUNCTION: SHH360 0x826383b0
{

}

void TAISensorCoverRegion::Load() // FUNCTION: SHH 0x1068ef70 // FUNCTION: SHH360 0x826383b8
{

}


bool TAISensorCoverRegion::SetupValidator(TAIHintValidatorStruct& validator) // FUNCTION: SHH 0x1068ef80 // FUNCTION: SHH360 0x826383c0
{
	if (!Parent::SetupValidator(validator))
		return false;
	if (!m_pAI->CanUseCover())
		return false;
	if (!m_pAI->GetBrain()->Get_TargetObject())
		return false;
	validator.validatorCallback = TAISensorCoverPoint::HintValidatorCallback;
	return true;
















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068f020 ??_GTAISensorCoverRegion@@UAEPAXI@Z // FUNCTION: SHH360 0x82638448

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x826383a8 ??1TAISensorCoverRegion@@UAA@XZ
