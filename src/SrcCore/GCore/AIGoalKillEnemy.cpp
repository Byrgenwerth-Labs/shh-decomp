#include "AIGoalKillEnemy.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "AITools.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AIDatabase.h"






















TAIGoalKillEnemy::TAIGoalKillEnemy() // FUNCTION: SHH 0x10687e70 // FUNCTION: SHH360 0x82633958
{

}

TAIGoalKillEnemy::~TAIGoalKillEnemy() // FUNCTION: SHH 0x10687e90 // FUNCTION: SHH360 0x82633998
{

}









void TAIGoalKillEnemy::CalculateGoalRelevance() // FUNCTION: SHH 0x10687eb0 // FUNCTION: SHH360 0x826339a8
{



	if (m_pAI->GetBrain()->Get_TargetObject() && m_pAI->GetBrain()->Get_TargetType() != TARGET_Disturbance)
	{
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
	}
	else
	{
		ClearGoalRelevance();
	}

}









bool TAIGoalKillEnemy::ReplanRequired() // FUNCTION: SHH 0x10687f40 // FUNCTION: SHH360 0x82633a30
{







	return false;
}









void TAIGoalKillEnemy::ActivateGoal() // FUNCTION: SHH 0x10687f50 // FUNCTION: SHH360 0x82633a38
{
	Parent::ActivateGoal();
	m_pAI->ClearState(STATE_Goto);




}

void TAIGoalKillEnemy::DeactivateGoal() // FUNCTION: SHH 0x10687f70 // FUNCTION: SHH360 0x82633a70
{
	Parent::DeactivateGoal();
}









void TAIGoalKillEnemy::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10687f90 // FUNCTION: SHH360 0x82633a78
{
	worldState.SetWSProp(WSK_TargetIsDead, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);


}










bool TAIGoalKillEnemy::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10687fc0 // FUNCTION: SHH360 0x82633ac0
{
	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_TargetIsDead, TAITools::GetAIObjectID(m_pAI));
	if (pProp && pProp->m_nWSValue > 0)
		return true;
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10688070 ??_ETAIGoalKillEnemy@@UAEPAXI@Z // FUNCTION: SHH360 0x82633b20
