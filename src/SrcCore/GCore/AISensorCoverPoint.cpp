#include "AISensorCoverPoint.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "IAIHint.h"
#include "AIAttributes.h"


































TAISensorCoverPoint::TAISensorCoverPoint() : m_bUseFOV(false) // FUNCTION: SHH 0x1068ecf0 // FUNCTION: SHH360 0x82638150
{

}









void TAISensorCoverPoint::Save() // FUNCTION: SHH 0x1068ed20 // FUNCTION: SHH360 0x826381a0
{

}

void TAISensorCoverPoint::Load() // FUNCTION: SHH 0x1068ed30 // FUNCTION: SHH360 0x826381a8
{

}

bool TAISensorCoverPoint::SetupValidator(TAIHintValidatorStruct& validator) // FUNCTION: SHH 0x1068ed40 // FUNCTION: SHH360 0x826382d8
{
	if (!Parent::SetupValidator(validator))
		return false;
	if (!m_pAI->CanUseCover())
		return false;
	if (!m_pAI->GetBrain()->Get_TargetObject())
		return false;
	validator.validatorCallback = HintValidatorCallback;
	return true;














}

bool TAISensorCoverPoint::HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint) // FUNCTION: SHH 0x1068edb0 // FUNCTION: SHH360 0x82638200
{
	if (!pHint->IsCombatHint())
		return false;

	float fMaxDistSq = pAI->GetAttributes()->Get_SightRadius() * pAI->GetAttributes()->Get_SightRadius();
	if ((pHint->GetHintUsePosition(pAI) - pAI->GetPosition()).LengthSquared() > fMaxDistSq)
		return false;

	if (!TAISensorHintBase::HintValidatorCallback(pAI, pSensor, pHint))
		return false;

	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068eef0 ??_GTAISensorCoverPoint@@UAEPAXI@Z // FUNCTION: SHH360 0x826381b0

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82638198 ??1TAISensorCoverPoint@@UAA@XZ
