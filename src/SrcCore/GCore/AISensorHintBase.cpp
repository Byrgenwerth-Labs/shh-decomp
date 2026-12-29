#include "AISensorHintBase.h"
#include "StdDynArray.hpp"
#include "StdDynArray.hpp"
#include "IAIHint.h"
#include "GObjects/AI.h"
#include "AIWorkingMemory.h"
#include "AIDatabase.h"
#include "AITools.h"





























TAISensorHintBase::TAISensorHintBase() : m_nKnownNodes(0) // FUNCTION: SHH 0x10690760 // FUNCTION: SHH360 0x826397c0
{
	m_dHints.Reserve(128);
}

TAISensorHintBase::~TAISensorHintBase() // FUNCTION: SHH 0x106907f0 // FUNCTION: SHH360 0x82639650
{

}









void TAISensorHintBase::Load() // FUNCTION: SHH 0x10690850 // FUNCTION: SHH360 0x82639398
{
	Parent::Load();
}

void TAISensorHintBase::Save() // FUNCTION: SHH 0x10690870 // FUNCTION: SHH360 0x826393a0
{
	Parent::Save();
}









bool TAISensorHintBase::UpdateSensor() // FUNCTION: SHH 0x10690890 // FUNCTION: SHH360 0x82639698
{
	if (!Parent::UpdateSensor())
	{
		return false;
	}

	// Forget the hints of this type; the valid ones are remembered again below.

	TAIWMFact hintFact;
	hintFact.SetFactType(FACT_Hint, 1.0f);
	hintFact.SetHintType(m_pSensorRecord->eHintType, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(hintFact);

	TAIHintValidatorStruct validator;




	if (!SetupValidator(validator))
	{
		return false;
	}



	m_dHints.Clear();
	TAITools::FindHints(m_pAI, m_pSensorRecord->eHintType, m_dHints, &validator, 0.0f);



	if (m_dHints.Length() == 0)
	{
		return false;
	}





	m_nKnownNodes = m_dHints.Length();
	CreateHintMemories(m_dHints);
	return false;
}

bool TAISensorHintBase::SetupValidator(TAIHintValidatorStruct& validator) // FUNCTION: SHH 0x10690a60 // FUNCTION: SHH360 0x826393d0
{
	validator.pSensor = this;
	validator.pAI = m_pAI;
	validator.validatorCallback = HintValidatorCallback;
	return true;

}

bool TAISensorHintBase::HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint) // FUNCTION: SHH 0x10690a90 // FUNCTION: SHH360 0x826393a8
{
	if (!pHint)
	{
		return false;
	}



	if (!pHint->CanUseAutonomously())
	{
		return false;
	}

	return true;
}









void TAISensorHintBase::CreateHintMemories(TArray<IInstancePtr<IAIHint> >& dValidNodes) // FUNCTION: SHH 0x10690ac0 // FUNCTION: SHH360 0x826393f8
{
	IAIHint* pHint = 0;
	float fDistSq = 0.0f;
	float fMaxDistSq = 0.0f;
	float fConfidence = 0.0f;
	TAIWMFact* pFact = 0;
	TVector vToHint;

	// The farthest hint sets the scale for the confidence of the others.


	for (int iNode = 0; iNode < dValidNodes.Length(); ++iNode)
	{
		pHint = dValidNodes.At(iNode).GetPtr();
		if (pHint)
		{

			const TVector& vHintPos = pHint->Mtx_GetPosition();
			vToHint = vHintPos - m_pAI->GetPosition();
			fDistSq = vToHint.LengthSquared();
			if (fDistSq > fMaxDistSq)
			{
				fMaxDistSq = fDistSq;
			}
		}
	}





	fMaxDistSq += 0.1f;

	for (int iNode = 0; iNode < dValidNodes.Length(); ++iNode)
	{
		pHint = dValidNodes.At(iNode).GetPtr();

		if (pHint)
		{
			pFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Hint);
			if (pFact)
			{
				pFact->SetHintType(pHint->GetHintType(), 1.0f);


				pFact->SetTargetObject(pHint->id, 1.0f);



				const TVector& vHintPos = pHint->Mtx_GetPosition();
				vToHint = vHintPos - m_pAI->GetPosition();
				fDistSq = vToHint.LengthSquared();
				fConfidence = (fMaxDistSq - fDistSq) / fMaxDistSq;
				pFact->SetPos(vHintPos, fConfidence);
			}
		}
	}

	if (dValidNodes.Length())
		m_pAI->GetBrain()->Set_SelectAction(true);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10690f70 ??_GTAISensorHintBase@@UAEPAXI@Z // FUNCTION: SHH360 0x82639840

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82639390 ?CanUseAutonomously@IAIHint@@QBA_NXZ
