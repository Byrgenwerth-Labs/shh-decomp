#include "SHV_AIActionFollow.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIStateGoto.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/AIMgr.h"
#include "../../SrcCore/GCore/AIPathFinder.h"






















TAIActionFollow::TAIActionFollow() // FUNCTION: SHH 0x10e01a30 // FUNCTION: SHH360 0x82b0f560
{

}

TAIActionFollow::~TAIActionFollow() // FUNCTION: SHH 0x10e01a50 // FUNCTION: SHH360 0x82b0f5a0
{

}










void TAIActionFollow::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e01a70 // FUNCTION: SHH360 0x82b0f5b0
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(WSK_AtObjectPos, 0, WST_Variable, WSK_AtObjectPos);











}









void TAIActionFollow::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10e01aa0 // FUNCTION: SHH360 0x82b0f5f8
{
	Parent::ActivateAction(pAI, worldState);

	unsigned int hPartner = worldState.GetWSProp(WSK_AtObjectPos)->m_hWSValue;
	pAI->SetState(STATE_Goto);
	TAIStateGoto* pStateGoto = (TAIStateGoto*)pAI->GetActiveState(STATE_Goto);
	if (pStateGoto)
	{
		pStateGoto->SetDestObject(hPartner, TVector::ZERO);
		pAI->GetBrain()->Set_DestIsDynamic(true);
	}

}









void TAIActionFollow::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10e01b10 // FUNCTION: SHH360 0x82b0f680
{
	Parent::DeactivateAction(pAI);

	pAI->GetBrain()->Set_DestIsDynamic(false);
}









bool TAIActionFollow::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e01b40 // FUNCTION: SHH360 0x82b0f6b8
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	unsigned int hPartner = worldStateGoal.GetWSProp(WSK_AtObjectPos)->m_hWSValue;
	TVector vPartnerPos;
	if (TAITools::GetObjectPosition(hPartner, vPartnerPos))
	{
#ifdef _XBOX
		if (!TAITools::CanMoveTo(pAI, pAI->GetBrain()->Get_TargetPosition()))
#else
		if (!TAITools::CanMoveTo(pAI, pAI->GetBrain()->Get_TargetPosition(), 6.0f))
#endif
			return false;
		if (!TAIMgr::GetPathFinder()->HasPath(pAI, vPartnerPos, PATHTYPE_INVALID))
			return false;
	}
	else
	{
		return false;
	}
	return true;







}









bool TAIActionFollow::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e01c10 // FUNCTION: SHH360 0x82b0f770
{
	if (!Parent::ValidateAction(pAI))
		return false;
	if (StateFailed(pAI, STATE_Goto))
		return false;
	return true;








}










bool TAIActionFollow::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e01c50 // FUNCTION: SHH360 0x82b0f7d8
{
	if (StateComplete(pAI, STATE_Goto))
		return true;
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e01d10 ??_ETAIActionFollow@@UAEPAXI@Z // FUNCTION: SHH360 0x82b0f810
