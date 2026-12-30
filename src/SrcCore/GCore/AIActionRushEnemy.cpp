// include: c:\slayer\PC
#include "AIActionRushEnemy.h"
#include "SrcCore/GCore/GObjects/AI.h"
#include "AIStateBase.h"
#include "AIStateGoto.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AITools.h"
#include "GObjects/ICharacter.h"
#include "AIMgr.h"
#include "AITriggers.h"
#include "AIEvents.h"
#include "AIPathFinder.h"
#include "../../SrcSilentHill/GGame_SilentHill/SHV_AIEnumValues.h"
























TAIActionRushEnemy::TAIActionRushEnemy() : m_eApproachType(APPROACH_Target) // FUNCTION: SHH 0x1067e5d0 // FUNCTION: SHH360 0x8262d668
{
	m_vPositionToUse.Set(0.0f, 0.0f, 0.0f);
}

TAIActionRushEnemy::~TAIActionRushEnemy() // FUNCTION: SHH 0x1067e640 // FUNCTION: SHH360 0x8262d6c0
{

}










void TAIActionRushEnemy::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067e660 // FUNCTION: SHH360 0x8262d6d0
{
	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);










	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);

}











void TAIActionRushEnemy::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067e6a0 // FUNCTION: SHH360 0x8262d730
{
	pAI->UpdateStalkTarget(pAI->GetBrain()->Get_TargetObject());



	pAI->SetState(STATE_Goto);
	TAIStateGoto* pGoto = static_cast<TAIStateGoto*>(pAI->GetActiveState(STATE_Goto));

	if (pGoto)
	{


		pGoto->SetDynamicRepathThreshold(pAI->GetCharacter()->GetPrimaryBoundRadius());

		if (m_eApproachType == APPROACH_Target)
		{
			pGoto->SetDestObject(pAI->GetBrain()->Get_TargetObject(), TVector::ZERO);

			if (pAI->GetBrain()->Get_CanAttackMelee())
			{
				pGoto->SetDistanceThreshold(pAI->GetAttributes()->Get_OuterAttackZoneRadius() * 0.9f);
			}
			else
			{
				pGoto->SetDistanceThreshold(pAI->GetAttributes()->Get_OuterWaitRadius() * 0.9f);
			}



		}
		else
		{
			pGoto->SetDestPosition(m_vPositionToUse, TVector::ZERO, false);
			pGoto->SetDistanceThreshold(pAI->GetCharacter()->GetPrimaryBoundRadius() * 2.0f);
		}



		pAI->GetBrain()->Set_DestIsDynamic(true);
		pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);
	}


	TAITools::OfferDialog(pAI, "BAT");

	Parent::ActivateAction(pAI, worldState);


}









bool TAIActionRushEnemy::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067e880 // FUNCTION: SHH360 0x8262da20
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!TAITools::CanAttackMelee(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}



	if (pAI->GetBrain()->Get_TargetType() == TARGET_None)
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetVisibleFromEye())
	{
		return false;
	}



	if (!TAITools::CanMoveToTarget(pAI))
	{
		return false;
	}




	m_eApproachType = APPROACH_Target;
	m_vPositionToUse = pAI->GetBrain()->Get_TargetPosition();
	if (!TAIMgr::GetPathFinder()->HasPath(pAI, m_vPositionToUse, PATHTYPE_INVALID))
	{




		if (pAI->GetAttributes()->Get_CharClass() != CHARCLASS_Lurker)
		{
			TVector vDirToEnemy = (pAI->GetBrain()->Get_TargetPosition() - pAI->GetPosition()).Normal();
			float fInnerRadius = pAI->GetAttributes()->Get_InnerAttackZoneRadius();
			float fOuterRadius = pAI->GetAttributes()->Get_OuterAttackZoneRadius();
#ifndef _XBOX
			float fMaxRadius = pAI->GetBrain()->Get_DistanceToEnemy() - pAI->GetCharacter()->GetPrimaryBoundRadius() * 4.0;
#endif

			m_eApproachType = APPROACH_InnerRadius;
			m_vPositionToUse -= vDirToEnemy * fInnerRadius;
#ifdef _XBOX
			if (!TAIMgr::GetPathFinder()->HasPath(pAI, m_vPositionToUse, PATHTYPE_INVALID))
#else
			if (fMaxRadius < fInnerRadius || !TAIMgr::GetPathFinder()->HasPath(pAI, m_vPositionToUse, PATHTYPE_INVALID))
#endif
			{
				m_eApproachType = APPROACH_OuterRadius;
				m_vPositionToUse -= vDirToEnemy * (fOuterRadius - fInnerRadius);
#ifdef _XBOX
				if (!TAIMgr::GetPathFinder()->HasPath(pAI, m_vPositionToUse, PATHTYPE_INVALID))
#else
				if (fMaxRadius < fOuterRadius || !TAIMgr::GetPathFinder()->HasPath(pAI, m_vPositionToUse, PATHTYPE_INVALID))
#endif
				{
					pAI->GetEvents()->HandleEvent(AIEVENT_CantPathToEnemy, 0);
					m_vPositionToUse = TVector::ZERO;

					return false;
				}
			}
		}
	}



	else if (TargetInMeleeRange(pAI))
	{
		return false;
	}


	return true;
}









bool TAIActionRushEnemy::TargetInMeleeRange(TAI* pAI) // FUNCTION: SHH 0x1067ecd0 // FUNCTION: SHH360 0x8262d870
{

	float fRange = pAI->GetBrain()->Get_CanAttackMelee() ? pAI->GetAttributes()->Get_OuterAttackZoneRadius() : pAI->GetAttributes()->Get_OuterWaitRadius();

	if (pAI->GetBrain()->Get_DistanceToEnemy() > fRange)
	{
		return false;
	}

	return true;
}









bool TAIActionRushEnemy::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067ed90 // FUNCTION: SHH360 0x8262d8a8
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}

	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Failed)
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}


	return true;

}









bool TAIActionRushEnemy::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067ee00 // FUNCTION: SHH360 0x8262d930
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;









}









void TAIActionRushEnemy::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067ee40 // FUNCTION: SHH360 0x8262d978
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->UpdateStalkTarget(0);

}

void TAIActionRushEnemy::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x1067ee70 // FUNCTION: SHH360 0x8262d9b8
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1067f0c0 ??_GTAIActionRushEnemy@@UAEPAXI@Z // FUNCTION: SHH360 0x8262d9c0
