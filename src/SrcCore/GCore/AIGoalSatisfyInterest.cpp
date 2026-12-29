#include "AIGoalSatisfyInterest.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AIDatabase.h"
#include "AIWorkingMemory.h"


























TAIGoalSatisfyInterest::TAIGoalSatisfyInterest() : m_nBestHintID(0), m_nCurrentHintID(0) // FUNCTION: SHH 0x10689f00 // FUNCTION: SHH360 0x82634ea8
{

}

TAIGoalSatisfyInterest::~TAIGoalSatisfyInterest() // FUNCTION: SHH 0x10689f40 // FUNCTION: SHH360 0x82634ef0
{

}









void TAIGoalSatisfyInterest::CalculateGoalRelevance() // FUNCTION: SHH 0x10689f60 // FUNCTION: SHH360 0x82635130
{

#ifdef _XBOX
	if (m_pAI->GetBrain()->Get_CurrentGoal() == this && m_nBestHintID != -1 && m_nBestHintID != m_pAI->GetWorldState()->GetWSProp(WSK_AtNode)->m_nWSValue)
#else
	if (m_pAI->GetBrain()->Get_CurrentGoal() == this && m_nBestHintID != -1 && m_nBestHintID != m_pAI->GetWorldState()->GetWSProp(WSK_AtNode)->m_hWSValue)
#endif
	{

		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
		return;
	}
	m_nBestHintID = -1;
	if (!FindBestHint())
	{
		ClearGoalRelevance();
		return;
	}
	m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
}









void TAIGoalSatisfyInterest::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x1068a050 // FUNCTION: SHH360 0x82634f00
{
	TAI* pAI = m_pAI;
	unsigned int subjectID = TAITools::GetAIObjectID(pAI);
	worldState.SetWSProp(WSK_UsingNode, subjectID, WST_HObject, m_nBestHintID);
}








bool TAIGoalSatisfyInterest::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x1068a090 // FUNCTION: SHH360 0x82634f58
{
	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_UsingNode, TAITools::GetAIObjectID(m_pAI));
#ifdef _XBOX
	if (pProp && pProp->m_hWSValue && pProp->m_hWSValue == m_nCurrentHintID)
#else
	if (pProp && pProp->m_nWSValue && pProp->m_nWSValue == m_nCurrentHintID)
#endif
		return true;
	return false;

}

bool TAIGoalSatisfyInterest::FindBestHint() // FUNCTION: SHH 0x1068a0e0 // FUNCTION: SHH360 0x82634fd0
{


	unsigned int hExclude = 0;

	TAIWorldStateProperty* pProp = m_pAI->GetWorldState()->GetWSProp(WSK_AtNode);
	if (pProp)
	{
		hExclude = pProp->m_hWSValue;
	}



	TAIWMFact* pInterestFact = m_pAI->GetWorkingMemory()->FindFactHintMax(m_pAI, HINTTYPE_InterestPoint, hExclude, TACTICS_Standard, 0);

	if (!pInterestFact)
	{

		m_nBestHintID = 0;
		return false;
	}


	m_nBestHintID = pInterestFact->GetTargetObject();
	return true;
}

void TAIGoalSatisfyInterest::ActivateGoal() // FUNCTION: SHH 0x1068a170 // FUNCTION: SHH360 0x82635060
{
	Parent::ActivateGoal();
	m_nCurrentHintID = m_nBestHintID;

}

void TAIGoalSatisfyInterest::DeactivateGoal() // FUNCTION: SHH 0x1068a190 // FUNCTION: SHH360 0x82635098
{
	Parent::DeactivateGoal();
	m_nCurrentHintID = 0;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068a260 ??_ETAIGoalSatisfyInterest@@UAEPAXI@Z // FUNCTION: SHH360 0x826350d0
