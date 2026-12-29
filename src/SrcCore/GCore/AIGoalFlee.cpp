#include "AIGoalFlee.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "IAIHint.h"
#include "GObjects/AI.h"
#include "AIWorkingMemory.h"
#include "AIBrain.h"
#include "AIDatabase.h"




















TAIGoalFlee::TAIGoalFlee() : m_pFleeHint(0) // FUNCTION: SHH 0x10687140 // FUNCTION: SHH360 0x82633100
{

}

TAIGoalFlee::~TAIGoalFlee() // FUNCTION: SHH 0x10687170 // FUNCTION: SHH360 0x82633158
{

}

void TAIGoalFlee::CalculateGoalRelevance() // FUNCTION: SHH 0x10687190 // FUNCTION: SHH360 0x82633340
{




	bool bFleeDesire = false;
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Desire, 1.0f);
	factQuery.SetDesireType(DESIRE_Flee, 1.0f);
	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (pFact)
		bFleeDesire = true;




	if (bFleeDesire)
	{
		IAIHint* pHint = FindValidFleeHint();
		if (!pHint)
		{

			ClearGoalRelevance();
			return;
		}


		m_pFleeHint = pHint;
		m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;
		return;
	}



	ClearGoalRelevance();
}

void TAIGoalFlee::ActivateGoal() // FUNCTION: SHH 0x106872f0 // FUNCTION: SHH360 0x82633168
{
	Parent::ActivateGoal();

	if (m_pFleeHint)
	{
		m_pAI->GetBrain()->Set_MovementUrgency(m_pFleeHint->GetMoveUrgency());
		m_pAI->GetBrain()->Set_PathType(PATHTYPE_PenalizeUnsafe);
	}
}

void TAIGoalFlee::DeactivateGoal() // FUNCTION: SHH 0x10687350 // FUNCTION: SHH360 0x826331c0
{
	Parent::DeactivateGoal();
}

void TAIGoalFlee::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10687370 // FUNCTION: SHH360 0x826331c8
{
	TAI* pAI = m_pAI;
	unsigned int subjectID = TAITools::GetAIObjectID(pAI);
	worldState.SetWSProp(WSK_UsingNode, subjectID, WST_HObject, m_pFleeHint->id);
}
bool TAIGoalFlee::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x106873c0 // FUNCTION: SHH360 0x82633220
{
	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_UsingNode);
#ifdef _XBOX
	if (m_pFleeHint && pProp && pProp->m_hWSValue == m_pFleeHint->id)
#else
	if (m_pFleeHint && pProp && pProp->m_nWSValue == m_pFleeHint->id)
#endif
		return true;
	return false;


}

IAIHint* TAIGoalFlee::FindValidFleeHint() // FUNCTION: SHH 0x10687410 // FUNCTION: SHH360 0x82633280
{
	TAIWMFact* pHintFact = m_pAI->GetWorkingMemory()->FindFactHintMax(m_pAI, HINTTYPE_FleeToRegion, 0, TACTICS_Standard, 0);
	if (pHintFact)
	{
		IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(pHintFact->GetTargetObject()));
		return pHint;
	}
	return 0;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10687550 ??_GTAIGoalFlee@@UAEPAXI@Z // FUNCTION: SHH360 0x826332e0

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x826330f8 ?GetMoveUrgency@IAIHint@@QBA?AW4EAIMoveUrgency@@XZ
