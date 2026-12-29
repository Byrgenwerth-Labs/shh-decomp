#include "AIActionSearchFromCover.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AISensorMgr.h"
#include "AISensorSeeCharacter.h"



















TIDString TAIActionSearchFromCover::PASSIVE_ID = TIDStringLiteral("Passive");









TAIActionSearchFromCover::TAIActionSearchFromCover() // FUNCTION: SHH 0x1067fc20 // FUNCTION: SHH360 0x8262e400
{

}

TAIActionSearchFromCover::~TAIActionSearchFromCover() // FUNCTION: SHH 0x1067fc40 // FUNCTION: SHH360 0x8262e440
{

}









void TAIActionSearchFromCover::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067fc60 // FUNCTION: SHH360 0x8262e450
{
	Parent::InitAction(pActionRecord);









	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Int, 1);

}










bool TAIActionSearchFromCover::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067fc90 // FUNCTION: SHH360 0x8262e498
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}




	bool bAggressive = (pAI->GetBrain()->Get_AggressionLevelName() != PASSIVE_ID);
#ifdef _XBOX
	if (bAggressive && !pAI->GetBrain()->Get_TargetVisibleRecently() && TAITools::GetElapsedTime() - pAI->GetBrain()->Get_LastHintUseTime() > 2.0 && TAITools::CanMoveTo(pAI, pAI->GetBrain()->Get_TargetPosition()))
#else
	if (bAggressive && !pAI->GetBrain()->Get_TargetVisibleRecently() && TAITools::GetElapsedTime() - pAI->GetBrain()->Get_LastHintUseTime() > 2.0 && TAITools::CanMoveTo(pAI, pAI->GetBrain()->Get_TargetPosition(), 6.0f))
#endif
	{
		return false;
	}



	if (!AtValidCoverHint(pAI, 0, true, TACTICS_Standard))
		return false;

	return true;



}

bool TAIActionSearchFromCover::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067fe10 // FUNCTION: SHH360 0x8262e5b0
{


	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}




	bool bAggressive = (pAI->GetBrain()->Get_AggressionLevelName() != PASSIVE_ID);
#ifdef _XBOX
	if (bAggressive && !pAI->GetBrain()->Get_TargetVisibleRecently() && TAITools::GetElapsedTime() - pAI->GetBrain()->Get_LastHintUseTime() > 2.0 && TAITools::CanMoveTo(pAI, pAI->GetBrain()->Get_TargetPosition()))
#else
	if (bAggressive && !pAI->GetBrain()->Get_TargetVisibleRecently() && TAITools::GetElapsedTime() - pAI->GetBrain()->Get_LastHintUseTime() > 2.0 && TAITools::CanMoveTo(pAI, pAI->GetBrain()->Get_TargetPosition(), 6.0f))
#endif
	{
		return false;
	}



	if (!AtValidCoverHint(pAI, 0, true, TACTICS_Standard))
		return false;

	return true;


}

bool TAIActionSearchFromCover::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067ff80 // FUNCTION: SHH360 0x8262e6c8
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}

void TAIActionSearchFromCover::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067ffc0 // FUNCTION: SHH360 0x8262e7b0
{


	RefreshHintFlags(pAI);



	pAI->SetState(STATE_Sequence);

	SetSearchTarget(pAI, pAI->GetBrain()->Get_TargetObject());

	Parent::ActivateAction(pAI, worldState);
}










void TAIActionSearchFromCover::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10680020 // FUNCTION: SHH360 0x8262e810
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->GetBrain()->Set_HeadTrackTarget(false);
	SetSearchTarget(pAI, 0);
}









void TAIActionSearchFromCover::SetSearchTarget(TAI* pAI, unsigned int hTarget) // FUNCTION: SHH 0x10680070 // FUNCTION: SHH360 0x8262e710
{

	TAISensorSeeCharacter* pSensor = static_cast<TAISensorSeeCharacter*>(pAI->GetSensorMgr()->FindSensor(SENSORTYPE_SeeCharacter));

	if (pSensor)
	{
		pSensor->SetForceNoCacheObject(hTarget);
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106801c0 ??_ETAIActionSearchFromCover@@UAEPAXI@Z // FUNCTION: SHH360 0x8262e750

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x8262e3f8 ?Get_LastHintUseTime@TAIBrain@@QBAMXZ

// FUNCTION: SHH360 0x831919a0 static ??__E?PASSIVE_ID@TAIActionSearchFromCover@@2UTIDString@@A@@YAXXZ
// FUNCTION: SHH360 0x832deff0 static ??__F?PASSIVE_ID@TAIActionSearchFromCover@@2UTIDString@@A@@YAXXZ
