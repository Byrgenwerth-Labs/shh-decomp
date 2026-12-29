#include "AIGoalIdle.h"
#include "AIWorldState.h"
#include "AIDatabase.h"
#include "AITools.h"


























TAIGoalIdle::TAIGoalIdle() // FUNCTION: SHH 0x10687590 // FUNCTION: SHH360 0x82633430
{

}

TAIGoalIdle::~TAIGoalIdle() // FUNCTION: SHH 0x106875b0 // FUNCTION: SHH360 0x82633470
{

}









void TAIGoalIdle::CalculateGoalRelevance() // FUNCTION: SHH 0x106875d0 // FUNCTION: SHH360 0x82633480
{
	m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;




}









void TAIGoalIdle::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x106875f0 // FUNCTION: SHH360 0x82633490
{
	TAI* pAI = m_pAI;
	worldState.SetWSProp(WSK_Idling, TAITools::GetAIObjectID(pAI), WST_Int, 1);
}








bool TAIGoalIdle::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10687630 // FUNCTION: SHH360 0x826334d8
{


	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10687670 ??_GTAIGoalIdle@@UAEPAXI@Z // FUNCTION: SHH360 0x826334e0
