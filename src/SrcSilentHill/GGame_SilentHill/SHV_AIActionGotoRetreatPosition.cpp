#include "SHV_AIActionGotoRetreatPosition.h"
#include "AI.h"
#include "SHV_AIEnumValues.h"
#include "SHV_AIBrainSHV.h"
#include "../../SrcCore/GCore/AIStateGoto.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/AIMgr.h"
#include "../../SrcCore/GCore/AIPathFinder.h"
#include "StdDynArray.hpp"





















TAIActionGotoRetreatPosition::TAIActionGotoRetreatPosition() // FUNCTION: SHH 0x10e02310 // FUNCTION: SHH360 0x82b0fc90
{

}

TAIActionGotoRetreatPosition::~TAIActionGotoRetreatPosition() // FUNCTION: SHH 0x10e02330 // FUNCTION: SHH360 0x82b0fcd0
{

}









void TAIActionGotoRetreatPosition::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e02350 // FUNCTION: SHH360 0x82b0fce0
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_AtRetreatPosition), 0, WST_Bool, 1);











}









bool TAIActionGotoRetreatPosition::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e02380 // FUNCTION: SHH360 0x82b0fd28
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	TAIBrainSHV* pBrain = (TAIBrainSHV*)pAI->GetBrain();
	if (pBrain->Get_IsRetreatPositionValid())
	{
#ifdef _XBOX
		if (!TAITools::CanMoveTo(pAI, pBrain->Get_RetreatPosition()))
#else
		if (!TAITools::CanMoveTo(pAI, pBrain->Get_RetreatPosition(), 6.0f))
#endif
			return false;
		if (TAIMgr::GetPathFinder()->HasSafePath(pAI, pBrain->Get_RetreatPosition()))
			return true;
	}
	return false;











}









void TAIActionGotoRetreatPosition::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10e02480 // FUNCTION: SHH360 0x82b0fdf0
{
	TAIBrainSHV* pBrain = (TAIBrainSHV*)pAI->GetBrain();
	pAI->SetState(STATE_Goto);
	TAIStateGoto* pStateGoto = (TAIStateGoto*)pAI->GetActiveState(STATE_Goto);
	if (pStateGoto)
	{
		pStateGoto->SetDestPosition(pBrain->Get_RetreatPosition(), TVector::ZERO, false);
	}
	Parent::ActivateAction(pAI, worldState);

}










bool TAIActionGotoRetreatPosition::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e024e0 // FUNCTION: SHH360 0x82b0fe58
{
	if (!Parent::ValidateAction(pAI))
		return false;
	if (StateFailed(pAI, STATE_Goto))
		return false;
	return true;







}









bool TAIActionGotoRetreatPosition::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e02520 // FUNCTION: SHH360 0x82b0fec0
{
	if (StateComplete(pAI, STATE_Goto))
		return true;
	return false;



}









void TAIActionGotoRetreatPosition::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10e02550 // FUNCTION: SHH360 0x82b0ff58
{
	Parent::DebugText(debugText, pAI);

	TAIBrainSHV* pBrain = (TAIBrainSHV*)pAI->GetBrain();
	const TVector& vPos = pBrain->Get_RetreatPosition();
	debugText.Add(TString("Retreating to %.2f,%.2f,%.2f", vPos.x, vPos.y, vPos.z));
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e026d0 ??_ETAIActionGotoRetreatPosition@@UAEPAXI@Z // FUNCTION: SHH360 0x82b0fef8

// FUNCTION: SHH360 0x82b0fc48 ?Get_RetreatPosition@TAIBrainSHV@@QBAABUTVector@@XZ
// FUNCTION: SHH360 0x82b0fc50 ?Get_IsRetreatPositionValid@TAIBrainSHV@@QBA_NXZ
