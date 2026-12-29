#include "AIActionApproachEnemy.h"
#include "GObjects/AI.h"
#include "AIStateBase.h"
#include "AIStateGoto.h"
#include "AIBrain.h"
#include "AITools.h"
#include "GObjects/ICharacter.h"
#include "AIMgr.h"
#include "AIPathFinder.h"


























TAIActionApproachEnemy::TAIActionApproachEnemy() // FUNCTION: SHH 0x106760c0 // FUNCTION: SHH360 0x826274f0
{

}

TAIActionApproachEnemy::~TAIActionApproachEnemy() // FUNCTION: SHH 0x106760e0 // FUNCTION: SHH360 0x82627540
{

}










void TAIActionApproachEnemy::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10676100 // FUNCTION: SHH360 0x82627550
{
	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);









	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);
}









void TAIActionApproachEnemy::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10676140 // FUNCTION: SHH360 0x826275b0
{
	pAI->UpdateStalkTarget(pAI->GetBrain()->Get_TargetObject());

	pAI->SetState(STATE_Goto);
	TAIStateGoto* pGoto = static_cast<TAIStateGoto*>(pAI->GetActiveState(STATE_Goto));

	if (pGoto)
	{



		pGoto->SetDestObject(pAI->GetBrain()->Get_TargetObject(), TVector::ZERO);




		float fThreshold = pAI->GetCharacter()->GetPrimaryBoundRadius() * 2.0f;

		pGoto->SetDistanceThreshold(fThreshold);
		pAI->GetBrain()->Set_DestIsDynamic(true);
		pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Jog);
	}

	Parent::ActivateAction(pAI, worldState);
}









bool TAIActionApproachEnemy::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10676230 // FUNCTION: SHH360 0x82627668
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	if (!TAITools::CanAttackMelee(pAI))
		return false;

	if (!pAI->GetBrain()->Get_TargetObject())
		return false;

	if (pAI->GetBrain()->Get_TargetType() == TARGET_None)
		return false;

	if (!pAI->GetBrain()->Get_TargetVisibleFromEye())
		return false;

	if (TargetInMeleeRange(pAI) && pAI->GetBrain()->Get_TargetIsWalkable())
		return false;

	if (!TAITools::CanMoveToTarget(pAI))
		return false;

	if (!TAIMgr::GetPathFinder()->HasPath(pAI, pAI->GetBrain()->Get_TargetPosition(), PATHTYPE_INVALID))
		return false;

	return true;





















































}









bool TAIActionApproachEnemy::TargetInMeleeRange(TAI* pAI) // FUNCTION: SHH 0x10676370 // FUNCTION: SHH360 0x82627768
{

	float fRange = pAI->GetCharacter()->GetPrimaryBoundRadius() * 2.0f;

#ifdef _XBOX
	if (pAI->GetBrain()->Get_TargetIsWalkable())
#else
	if (pAI->GetBrain()->Get_TargetVisibleFromEye())
#endif
	{
		ICharacter* pTarget = TAITools::FastCharacterCast(pAI->GetBrain()->Get_TargetObject());
		if (pTarget)
			fRange += pTarget->GetPrimaryBoundRadius() * 2.0f;
	}

	if (pAI->GetBrain()->Get_DistanceToEnemy() > fRange)
	{
		return false;
	}

	return true;
}







bool TAIActionApproachEnemy::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10676440 // FUNCTION: SHH360 0x82627810
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}

	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Failed)
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetVisibleRecently())
	{
		return false;
	}



	if (TargetInMeleeRange(pAI) && pAI->GetBrain()->Get_TargetIsWalkable())
	{
		return false;
	}



	return true;
}









bool TAIActionApproachEnemy::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10676510 // FUNCTION: SHH360 0x826278d8
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;






}









void TAIActionApproachEnemy::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10676550 // FUNCTION: SHH360 0x82627920
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->UpdateStalkTarget(0);

}

void TAIActionApproachEnemy::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10676580 // FUNCTION: SHH360 0x82627960
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10676730 ??_ETAIActionApproachEnemy@@UAEPAXI@Z // FUNCTION: SHH360 0x82627978
// FUNCTION: SHH 0x106766e0 ?FailActionProbability@TAIActionBase@@UAEXPAUTAI@@@Z // FUNCTION: SHH360 0x82627530
// FUNCTION: SHH 0x106766f0 ?SetDynPlanWSPreconditions@TAIActionBase@@UAEXPAUTAI@@AAUTAIWorldState@@@Z // FUNCTION: SHH360 0x82627968
// FUNCTION: SHH 0x10676720 ?ApplyContextEffect@TAIActionBase@@UAEXPAUTAI@@PAUTAIWorldState@@1@Z // FUNCTION: SHH360 0x82627538

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x826274e0 ?Set_DestIsDynamic@TAIBrain@@QAAX_N@Z
// FUNCTION: SHH360 0x826274e8 ?Set_MovementUrgency@TAIBrain@@QAAXW4EAIMoveUrgency@@@Z
