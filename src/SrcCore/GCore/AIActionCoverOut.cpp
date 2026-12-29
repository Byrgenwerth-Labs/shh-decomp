#include "AIActionCoverOut.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"

























TAIActionCoverOut::TAIActionCoverOut() // FUNCTION: SHH 0x1067a780 // FUNCTION: SHH360 0x8262a980
{

}

TAIActionCoverOut::~TAIActionCoverOut() // FUNCTION: SHH 0x1067a7a0 // FUNCTION: SHH360 0x8262a9c0
{

}

void TAIActionCoverOut::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067a7c0 // FUNCTION: SHH360 0x8262a9d0
{
	Parent::InitAction(pActionRecord);





	m_worldStateEffects.SetWSProp(WSK_CoverStatus, 0, WST_EnumCoverStatus, WS_CS_Uncovered);
	m_worldStateEffects.SetWSProp(WSK_UsingNode, 0, WST_HObject, 0);

}


bool TAIActionCoverOut::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067a800 // FUNCTION: SHH360 0x8262aa30
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	TAIWorldStateProperty* pUsingNode = pAI->GetWorldState()->GetWSProp(WSK_UsingNode);
	if (!pUsingNode)
	{
		return false;
	}

	IObject* pUsedObject = TAITools::GetObject(pUsingNode->m_hWSValue);
	if (!pUsedObject)
	{
		return false;
	}





































	return true;
}

bool TAIActionCoverOut::ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK) // FUNCTION: SHH 0x1067a870 // FUNCTION: SHH360 0x8262aaa8
{
	if (!Parent::ValidateWSPreconditions(pAI, worldStateCur, worldStateGoal, pFailedWSK))
		return false;
	return true;







}

void TAIActionCoverOut::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067a8b0 // FUNCTION: SHH360 0x8262aad8
{
	Parent::ActivateAction(pAI, worldStateGoal);
	pAI->SetState(STATE_Sequence);















}

void TAIActionCoverOut::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067a8e0 // FUNCTION: SHH360 0x8262ab10
{
	Parent::DeactivateAction(pAI);
}


bool TAIActionCoverOut::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067a900 // FUNCTION: SHH360 0x8262ab18
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}

bool TAIActionCoverOut::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067a940 // FUNCTION: SHH360 0x8262ab60
{
	if (!Parent::ValidateAction(pAI))
		return false;
	return true;



}

void TAIActionCoverOut::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x1067a970 // FUNCTION: SHH360 0x8262ab90
{
	ApplyWSEffect(pAI, pWorldStateCur, pWorldStateGoal);

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067aa20 ??_ETAIActionCoverOut@@UAEPAXI@Z // FUNCTION: SHH360 0x8262aba0
