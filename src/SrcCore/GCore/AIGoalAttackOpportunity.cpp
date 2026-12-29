#include "AIGoalAttackOpportunity.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "IAttackOpportunity.h"
#include "AITools.h"
#include "AIWorkingMemory.h"
#include "GObjects/GO.h"





























TAIGoalAttackOpportunity::TAIGoalAttackOpportunity() : m_pAttackOpportunity(0), m_hPrimaryTarget(0), m_hAttackObj(0) // FUNCTION: SHH 0x10685060 // FUNCTION: SHH360 0x82631b20
{

}









void TAIGoalAttackOpportunity::CalculateGoalRelevance() // FUNCTION: SHH 0x106850a0 // FUNCTION: SHH360 0x82631e78
{


	if (m_pAI->GetBrain()->Get_CurrentGoal() == this)
	{
		if (!OpportunityStillExists())
		{

			ClearGoalRelevance();
			return;
		}
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_eGoalType);
		return;
	}



	m_pAttackOpportunity = FindBestAttackOpportunity();
	if (m_pAttackOpportunity)
	{
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_eGoalType);
		return;
	}

	ClearGoalRelevance();
}

bool TAIGoalAttackOpportunity::ReplanRequired() // FUNCTION: SHH 0x10685180 // FUNCTION: SHH360 0x82631f48
{
	if (!OpportunityStillExists())
		return true;
	return false;





}









void TAIGoalAttackOpportunity::ActivateGoal() // FUNCTION: SHH 0x106851a0 // FUNCTION: SHH360 0x82631f78
{
	Parent::ActivateGoal();






	m_hPrimaryTarget = m_pAI->GetBrain()->Get_TargetObject();

	if (m_pAttackOpportunity && m_pAttackOpportunity->GetMode() == IAttackOpportunity::MODE_AttackObject)
	{
		m_pAI->GetBrain()->Set_ScriptedTargetObject(m_pAttackOpportunity->GetAttackObject()->GetID());
		m_pAI->GetBrain()->Set_InvalidateTarget(true);
	}
}







void TAIGoalAttackOpportunity::DeactivateGoal() // FUNCTION: SHH 0x10685290 // FUNCTION: SHH360 0x82631b80
{
	Parent::DeactivateGoal();

	m_pAI->GetBrain()->Set_ScriptedTargetObject(0);
}









void TAIGoalAttackOpportunity::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x106852c0 // FUNCTION: SHH360 0x82632008
{
	if (m_pAttackOpportunity)
	{
		if (m_pAttackOpportunity->GetMode() == IAttackOpportunity::MODE_UseHint)
		{
			worldState.SetWSProp(WSK_UsingNode, m_pAI->GetHOBJECT(), WST_HObject, m_pAttackOpportunity->GetID());
		}
		else
		{
			m_hAttackObj = m_pAttackOpportunity->GetAttackObject()->GetID();
			worldState.SetWSProp(WSK_ObjectDestroyed, m_pAI->GetHOBJECT(), WST_HObject, m_hAttackObj);
		}
	}
}





bool TAIGoalAttackOpportunity::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x106853d0 // FUNCTION: SHH360 0x82631bc0
{



	if ((m_hPrimaryTarget && TAITools::ObjectIsDead(m_hPrimaryTarget)) || (m_hAttackObj && TAITools::ObjectIsDead(m_hAttackObj)))
	{
		return true;

	}
	else if (m_pAttackOpportunity && (m_pAttackOpportunity->GetMode() & IAttackOpportunity::MODE_UseHint))
	{


		TAIStateBase* pActiveState = m_pAI->GetActiveState(STATE_UseHint);
		bool bUseHintComplete = !pActiveState || pActiveState->GetStatus() == STATESTATUS_Complete;

		TAIWorldStateProperty* pUsingNodeProp = worldState.GetWSProp(WSK_UsingNode);


		if (m_pAttackOpportunity && pUsingNodeProp && pUsingNodeProp->m_hWSValue == m_pAttackOpportunity->GetID() && bUseHintComplete)
		{
			return true;
		}
	}

	return false;
}









IAttackOpportunity* TAIGoalAttackOpportunity::FindBestAttackOpportunity() // FUNCTION: SHH 0x106854e0 // FUNCTION: SHH360 0x82631cc0
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Hint, 1.0f);
	factQuery.SetHintType(HINTTYPE_AttackOpportunity, 1.0f);

	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (pFact)
	{

		IAttackOpportunity* pOpportunity = static_cast<IAttackOpportunity*>(TGO::GetObject(pFact->GetTargetObject(), false));
		return pOpportunity;
	}

	return 0;
}









bool TAIGoalAttackOpportunity::OpportunityStillExists() // FUNCTION: SHH 0x106855e0 // FUNCTION: SHH360 0x82631d68
{
	if (m_pAttackOpportunity)
	{
		TAIWMFact factQuery;
		factQuery.SetHintType(HINTTYPE_AttackOpportunity, 1.0f);
		factQuery.SetTargetObject(m_pAttackOpportunity->GetID(), 1.0f);
		if (m_pAI->GetWorkingMemory()->FindWMFact(factQuery))
		{
			return true;
		}
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106858c0 ??_ETAIGoalAttackOpportunity@@UAEPAXI@Z // FUNCTION: SHH360 0x82631e28

// FUNCTION: SHH 0x10685880 ?HandleBuildPlanFailure@TAIGoalBase@@UAEXXZ
// FUNCTION: SHH 0x106858b0 ?UpdateTaskStatus@TAIGoalBase@@UAEXXZ // FUNCTION: SHH360 0x82631b70
// FUNCTION: SHH 0x10685900 ?GetAttackObject@IAttackOpportunity@@QAE?AU?$IInstancePtr@UIObject@@@@XZ // FUNCTION: SHH360 0x82631e18

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82631b10 ?Set_ScriptedTargetObject@TAIBrain@@QAAXI@Z
// FUNCTION: SHH360 0x82631b18 ?GetMode@IAttackOpportunity@@QAA?AW4EAIAttackOpMode@1@XZ
// FUNCTION: SHH360 0x82631b78 ??1TAIGoalAttackOpportunity@@UAA@XZ
