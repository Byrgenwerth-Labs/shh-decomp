#include "AIActionIdle.h"
#include "GObjects/AI.h"

































TAIActionIdle::TAIActionIdle() // FUNCTION: SHH 0x1067c990 // FUNCTION: SHH360 0x8262c318
{

}

TAIActionIdle::~TAIActionIdle() // FUNCTION: SHH 0x1067c9b0 // FUNCTION: SHH360 0x8262c358
{

}









void TAIActionIdle::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067c9d0 // FUNCTION: SHH360 0x8262c368
{
	Parent::InitAction(pActionRecord);















	m_worldStateEffects.SetWSProp(WSK_Idling, 0, WST_Int, 1);

}










void TAIActionIdle::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067ca00 // FUNCTION: SHH360 0x8262c3b0
{
	Parent::ActivateAction(pAI, worldState);
}









bool TAIActionIdle::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067ca20 // FUNCTION: SHH360 0x8262c3b8
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;
	return true;





}









bool TAIActionIdle::UpdateAction(TAI* pAI, float fElapsed) // FUNCTION: SHH 0x1067ca50 // FUNCTION: SHH360 0x8262c3e8
{
	Parent::UpdateAction(pAI, fElapsed);
	TAITools::OfferDialog(pAI, "AMB");
#ifndef _XBOX
	if (pAI->GetBrain()->Get_TargetType() == TARGET_Character)
		pAI->GetBrain()->Set_SelectAction(true);
#endif
	return true;

}


void TAIActionIdle::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x1067cab0 // FUNCTION: SHH360 0x8262c428
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1067cb20 ??_GTAIActionIdle@@UAEPAXI@Z // FUNCTION: SHH360 0x8262c430
