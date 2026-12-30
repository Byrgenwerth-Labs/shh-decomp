#include "AIGoalUseHint.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "AITools.h"
#include "IAIHint.h"
#include "AIStateBase.h"
#include "AIBrain.h"
#include "GObjects/ICharacter.h"
#include "StdSimple.h"
#include "IContainmentRegion.h"
#include "AIAttributes.h"
#include "AIDatabase.h"







































TAIGoalUseHint::TAIGoalUseHint() : m_pTaskHint(0), m_pCurrentHint(0), m_pPrimaryHint(0), m_bScripted(false) // FUNCTION: SHH 0x1068b030 // FUNCTION: SHH360 0x82635a80
{

}

TAIGoalUseHint::~TAIGoalUseHint() // FUNCTION: SHH 0x1068b090 // FUNCTION: SHH360 0x82635ad0
{

}









void TAIGoalUseHint::Save() // FUNCTION: SHH 0x1068b0b0 // FUNCTION: SHH360 0x826359d0
{

}

void TAIGoalUseHint::Load() // FUNCTION: SHH 0x1068b0c0 // FUNCTION: SHH360 0x826359d8
{

}









void TAIGoalUseHint::CalculateGoalRelevance() // FUNCTION: SHH 0x1068b0d0 // FUNCTION: SHH360 0x82635fb8
{



	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindFactHintTask(m_pAI, 0);
	if (pFact && (pFact->GetTargetObject() || !pFact->GetPos().IsZero()) && pFact->GetConfidence(TAIWMFact::FACTMASK_TaskType) == 1.0f)
	{
		unsigned int hHint = pFact->GetTargetObject();
		IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(hHint));
		if (!pHint)
		{
			m_pAI->GetWorkingMemory()->ClearWMFact(pFact);
			ClearGoalRelevance();
			return;
		}

		m_pPrimaryHint = pHint;
		IAIHint* pDelegate = pHint->SelectDelegateHint(m_pAI, 0, 0, false);
		if (pDelegate)
		{
			pHint = pDelegate;
		}

		if (pHint->GetHintType() != m_pGoalRecord->eHintType)
		{
			ClearGoalRelevance();
			return;
		}
		if (m_pAI->GetCurrentHint(true) == pHint)
		{
			ClearTasks(true);
			ClearGoalRelevance();
			return;
		}
		const TVector& vHintPos = pHint->GetHintUsePosition(m_pAI);
#ifdef _XBOX
		if (m_pAI->GetBrain()->Get_ContainmentRegion() && !TAITools::CanMoveToHint(m_pAI, pHint))
#else
		if (m_pAI->GetBrain()->Get_ContainmentRegion() && !TAITools::CanMoveToHint(m_pAI, pHint, 6.0f))
#endif
		{
			Warning(WARNING_LevelDesign, TString("AI %d was sent to hint %d, which is outside containment region %d.", m_pAI->GetHOBJECT(), pHint->GetID(), m_pAI->GetBrain()->Get_ContainmentRegion()->GetID()));
			m_pAI->GetWorkingMemory()->ClearWMFact(pFact);
			ClearGoalRelevance();
			return;
		}
#ifdef _XBOX
		if (m_pAI->GetCurrentHint(false) != pHint && !TAITools::CanMoveToHint(m_pAI, pHint))
#else
		if (m_pAI->GetCurrentHint(false) != pHint && !TAITools::CanMoveToHint(m_pAI, pHint, 6.0f))
#endif
		{
			ClearGoalRelevance();
			return;
		}
		if (!IsHintValid(pHint))
		{
			Warning(WARNING_Programming, TString("AI %d was ordered to hint %d, which failed tactics tests.", m_pAI->GetHOBJECT(), pHint->GetID()));
			ClearTasks(false);
			ClearGoalRelevance();
			return;
		}
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
		m_pTaskHint = pHint;
		m_bScripted = pFact->GetFactFlags() & FLAG_Scripted;
		return;
	}
	ClearGoalRelevance();
































}

bool TAIGoalUseHint::IsHintValid(IAIHint* pHint) // FUNCTION: SHH 0x1068b6e0 // FUNCTION: SHH360 0x826359e0
{
	if (pHint)
		return pHint->IsTacticallyValid(m_pAI, 0, 0, TACTICS_Standard);

	return false;
}









bool TAIGoalUseHint::ReplanRequired() // FUNCTION: SHH 0x1068b720 // FUNCTION: SHH360 0x82635c28
{


	if (m_pTaskHint != m_pCurrentHint)
	{
		return true;
	}



	if (m_pCurrentHint && !IsHintValid(m_pCurrentHint))
	{
		return true;
	}



	return false;

}









void TAIGoalUseHint::ActivateGoal() // FUNCTION: SHH 0x1068b7a0 // FUNCTION: SHH360 0x82635cd8
{
	Parent::ActivateGoal();

	if (m_pTaskHint)
	{



		if (m_bScripted)
		{
			m_pAI->GetBrain()->Set_ScriptedHint(m_pTaskHint->GetID());
		}


		m_pAI->GetBrain()->Set_TaskStatus(TASKSTATUS_Set);


		m_pAI->GetBrain()->Set_MovementUrgency(m_pTaskHint->GetMoveUrgency());


		m_pAI->GetBrain()->Set_PathType(PATHTYPE_PenalizeUnsafe);


		m_pCurrentHint = m_pTaskHint;
	}

}









void TAIGoalUseHint::DeactivateGoal() // FUNCTION: SHH 0x1068b890 // FUNCTION: SHH360 0x82636328
{
	Parent::DeactivateGoal();






	if (m_pCurrentHint && m_pCurrentHint == m_pPrimaryHint && !IsHintValid(m_pCurrentHint))
	{
		ClearTasks(true);
	}



	m_pAI->GetBrain()->Set_ScriptedHint(0);



	m_pAI->GetBrain()->Set_DestinationHint(0);
	m_pAI->GetBrain()->Set_NavStatus(NAV_Unset);
	m_pCurrentHint = 0;
}









void TAIGoalUseHint::OnMapUnload() // FUNCTION: SHH 0x1068b9d0 // FUNCTION: SHH360 0x82635ae0
{
	Parent::OnMapUnload();

	m_pCurrentHint = 0;
	m_pTaskHint = 0;
}









void TAIGoalUseHint::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x1068ba60 // FUNCTION: SHH360 0x82635d88
{
	IAIHint* pNode = m_pTaskHint.GetPtr();
	TAI* pAI = m_pAI;
	unsigned int subjectID = TAITools::GetAIObjectID(pAI);
	worldState.SetWSProp(WSK_UsingNode, subjectID, WST_HObject, pNode->id);
}






bool TAIGoalUseHint::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x1068bab0 // FUNCTION: SHH360 0x82635df0
{


	TAIStateBase* pState = m_pAI->GetActiveState(STATE_UseHint);
	bool bComplete = (!pState || pState->GetStatus() == STATESTATUS_Complete);

	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_UsingNode);


	if (m_pCurrentHint && pProp && pProp->m_hWSValue == m_pCurrentHint->id && bComplete)
	{
		return true;
	}

	return false;
}

void TAIGoalUseHint::UpdateTaskStatus() // FUNCTION: SHH 0x1068bb50 // FUNCTION: SHH360 0x826363f0
{
	if (IsWSSatisfied(*m_pAI->GetWorldState()))
	{


		ClearTasks(false);
	}
}

void TAIGoalUseHint::HandleBuildPlanFailure() // FUNCTION: SHH 0x1068bb90 // FUNCTION: SHH360 0x82636448
{


	ClearGoalRelevance();

	TString errorMessage;
	errorMessage.Set("Character %d is unable to fulfill goto task.  He cannot path to hint %d.", m_pAI->m_pCharacter->id, m_pTaskHint ? m_pTaskHint->id : 0);

	Warning(WARNING_LevelDesign, *errorMessage); AI_DEBUG_MSG(0xffffffff, m_pAI, "HintTask", TString(errorMessage));


	ClearTasks(true);
}

void TAIGoalUseHint::ClearTasks(bool bForceClear) // FUNCTION: SHH 0x1068bd00 // FUNCTION: SHH360 0x82635e88
{


	if (bForceClear || !m_bScripted)
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);



		if (m_pPrimaryHint)
		{
			if (m_pPrimaryHint->IsClaimedBy(m_pAI))
			{
				m_pPrimaryHint->UnclaimHint(m_pAI);
			}

			factQuery.SetTaskType(TASK_UseHint, 1.0f);
			factQuery.SetTargetObject(m_pPrimaryHint->GetID(), 1.0f);
			m_pAI->GetWorkingMemory()->ClearWMFact(factQuery);
		}

		factQuery.SetTaskType(TASK_Cover, 1.0f);
		m_pAI->GetWorkingMemory()->ClearWMFact(factQuery);
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068c260 ??_ETAIGoalUseHint@@UAEPAXI@Z // FUNCTION: SHH360 0x82635bc8

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x826359c0 ?Set_TaskStatus@TAIBrain@@QAAXW4EAIMemoryFactTaskStatus@@@Z
// FUNCTION: SHH360 0x826359c8 ?Set_ScriptedHint@TAIBrain@@QAAXH@Z
// FUNCTION: SHH360 0x82635a18 ?Set_DestinationHint@TAIBrain@@QAAXPAUIAIHint@@@Z
// FUNCTION: SHH360 0x82635b18 ??C?$IInstancePtr@UIAIHint@@@@QBAPAUIAIHint@@XZ
// FUNCTION: SHH360 0x82635b20 ??$?9UIAIHint@@U0@@@YA_NABU?$IInstancePtr@UIAIHint@@@@0@Z
// FUNCTION: SHH360 0x82635b78 ??$?8UIAIHint@@U0@@@YA_NABU?$IInstancePtr@UIAIHint@@@@0@Z
