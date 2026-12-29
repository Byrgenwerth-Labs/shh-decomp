// cwd-x360: SrcCore\GCore
// include-x360: .
#ifdef _XBOX
#include <GObjects\AI.h>
#else
#include "SrcCore/GCore/GObjects/AI.h"
#endif
// include: c:\slayer\PC
#include "AIGoalAcquireWeapon.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "GObjects/GO.h"
#include "GObjects/IWeapon.h"
#undef GetObject
#include "AIWorkingMemory.h"
#include "AIWeaponTools.h"
#include "GObjects/ICharacter.h"
#include "GObjects/CharacterInventory.h"
#include "AIDatabase.h"
#include "AIAttributes.h"
#include "AITriggers.h"
#include "AIEvents.h"










TAIGoalAcquireWeapon::TAIGoalAcquireWeapon() : m_pTask(0), m_bScripted(false) // FUNCTION: SHH 0x10683e70 // FUNCTION: SHH360 0x82631160
{

}

TAIGoalAcquireWeapon::~TAIGoalAcquireWeapon() // FUNCTION: SHH 0x10683ee0 // FUNCTION: SHH360 0x826311d8
{

}

void TAIGoalAcquireWeapon::CalculateGoalRelevance() // FUNCTION: SHH 0x10683f40 // FUNCTION: SHH360 0x826315f0
{



	if (m_pAI->GetCurrentHint(false) && TAIWeaponTools::HasRangedWeapon(m_pAI, false))
	{
		ClearGoalRelevance();
		return;
	}



	TAIWMFact taskQuery;
	taskQuery.SetFactType(FACT_Task, 1.0f);
	taskQuery.SetTaskType(TASK_PickupWeapon, 1.0f);
	TAIWMFact* pTask = m_pAI->GetWorkingMemory()->FindWMFact(taskQuery);
	if (pTask)
	{

		m_pTask = pTask;
		m_hWeaponToPickup = pTask->GetTargetObject();
		m_bScripted = (pTask->GetFactFlags() & FLAG_Scripted) > 0;
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
		return;
	}



	TAIWMFact* pWeaponFact = FindBetterWeapon();
	if (pWeaponFact)
	{
		m_pTask = 0;
		m_hWeaponToPickup = pWeaponFact->GetTargetObject();
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
		return;
	}

	ClearGoalRelevance();
}

bool TAIGoalAcquireWeapon::ReplanRequired() // FUNCTION: SHH 0x10684180 // FUNCTION: SHH360 0x82630fd8
{


	if (m_hWeaponToPickup && IsWeaponOwned(m_hWeaponToPickup))


	{
		return true;
	}


	return false;
}

void TAIGoalAcquireWeapon::ActivateGoal() // FUNCTION: SHH 0x106841b0 // FUNCTION: SHH360 0x82631018
{
	Parent::ActivateGoal();


	m_pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);

	m_pAI->GetBrain()->Set_DestDistanceThreshold(24.0f);
	ClaimWeapon(m_hWeaponToPickup);
}
void TAIGoalAcquireWeapon::DeactivateGoal() // FUNCTION: SHH 0x10684210 // FUNCTION: SHH360 0x82631098
{
	Parent::DeactivateGoal();


	m_pTask = 0;
	m_bScripted = false;

	ReleaseWeapon(m_hWeaponToPickup);
}

void TAIGoalAcquireWeapon::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10684250 // FUNCTION: SHH360 0x82630c78
{
	TAI* pAI = m_pAI;
	unsigned int subjectID = TAITools::GetAIObjectID(pAI);
	worldState.SetWSProp(WSK_ObjectUsed, subjectID, WST_HObject, m_hWeaponToPickup);
}
bool TAIGoalAcquireWeapon::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10684290 // FUNCTION: SHH360 0x82630cd0
{
	if (TAIWeaponTools::HasWeaponOfSameType(m_pAI, m_hWeaponToPickup))
	{
		m_pAI->GetEvents()->HandleEvent(AIEVENT_WeaponAcquired, 0);
		return true;
	}

	return false;
}

void TAIGoalAcquireWeapon::UpdateTaskStatus() // FUNCTION: SHH 0x10684320 // FUNCTION: SHH360 0x826310f0
{
	if (IsWSSatisfied(*m_pAI->GetWorldState()))
	{

		ClearTasks(true);
	}
}

void TAIGoalAcquireWeapon::HandleBuildPlanFailure() // FUNCTION: SHH 0x10684360 // FUNCTION: SHH360 0x82631148
{
	m_fGoalRelevance = 0.0f;
	ClearTasks(true);

}


void TAIGoalAcquireWeapon::ClearTasks(bool bForceClear) // FUNCTION: SHH 0x10684390 // FUNCTION: SHH360 0x82630d70
{
	if (bForceClear || !m_bScripted)
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);
		factQuery.SetTaskType(TASK_PickupWeapon, 1.0f);
		m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
	}
}

static TAI* __pAI = 0;

int CompareWeaponConfidence(TAIWMFact* const* ppFact1, TAIWMFact* const* ppFact2) // FUNCTION: SHH 0x10684450 // FUNCTION: SHH360 0x82630e00
{
	if (!ppFact1 || !ppFact2)
	{
		return 0;
	}

	float fConf1 = (*ppFact1)->GetConfidence(TAIWMFact::FACTMASK_Position);
	float fConf2 = (*ppFact2)->GetConfidence(TAIWMFact::FACTMASK_Position);

	if (fConf1 > fConf2)
	{
		return -1;
	}

	return 1;
}

TAIWMFact* TAIGoalAcquireWeapon::FindBetterWeapon() // FUNCTION: SHH 0x106844b0 // FUNCTION: SHH360 0x826312a0
{




	TAIWMFact* pFact = 0;
	TAIWMFact* pBestFact = 0;


	float fBestRank = TAIWeaponTools::GetCurrentWeaponRank(m_pAI);
	m_dWeaponFactList.Reserve(8);


	m_dWeaponFactList.Clear();

	const TArray<TAIWMFact*>& dFacts = m_pAI->GetWorkingMemory()->GetFactList();

	for (unsigned int i = 0; i < dFacts.Length(); i++)
	{


		pFact = dFacts.At(i);




		if (pFact->GetFactType() == FACT_Knowledge && pFact->GetKnowledgeType() == KNOWLEDGE_WeaponItem)
		{

































			if (IsWeaponOwned(pFact->GetTargetObject()))
			{


				continue;
			}



#ifdef _XBOX
			if (!TAITools::CanMoveTo(m_pAI, pFact->GetPos()))
#else
			if (!TAITools::CanMoveTo(m_pAI, pFact->GetPos(), 6.0f))
#endif
			{

				continue;
			}
			m_dWeaponFactList.Add(pFact);
		}
	}

	if (m_dWeaponFactList.Length() == 0)
		return 0;
	__pAI = m_pAI;
	m_dWeaponFactList.Sort(CompareWeaponConfidence);
	for (unsigned int j = 0; j < m_dWeaponFactList.Length(); j++)
	{
		pFact = m_dWeaponFactList.At(j);
		float fRank = TAIWeaponTools::GetWeaponRank(m_pAI, pFact->GetTargetObject());
		if (fRank > fBestRank)
		{
			pBestFact = pFact;
			fBestRank = fRank;
		}
	}
	if (pBestFact)
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(m_pAI->m_pCharacter->Inventory()->HeldItem());
		if (!pWeapon || TAIWeaponTools::CompareWeapons(m_pAI, pWeapon->GetID(), pBestFact->GetTargetObject()) > 0)
		{
			return pBestFact;
		}
	}
	return 0;
}

void TAIGoalAcquireWeapon::ClaimWeapon(unsigned int hWeapon) // FUNCTION: SHH 0x106846f0 // FUNCTION: SHH360 0x82630e78
{
	IWeapon* pWeapon = static_cast<IWeapon*>(TGO::GetObject(hWeapon, false));
	if (!pWeapon)
	{
		return;
	}

	pWeapon->m_ClaimedID = TAITools::GetAIObjectID(m_pAI);
}

void TAIGoalAcquireWeapon::ReleaseWeapon(unsigned int hWeapon) // FUNCTION: SHH 0x10684730 // FUNCTION: SHH360 0x82630ed0
{
	IWeapon* pWeapon = static_cast<IWeapon*>(TGO::GetObject(hWeapon, false));
	if (!pWeapon)
	{
		return;
	}

	pWeapon->m_ClaimedID = 0;
}

bool TAIGoalAcquireWeapon::IsWeaponOwned(unsigned int hWeapon) // FUNCTION: SHH 0x10684770 // FUNCTION: SHH360 0x82630f08
{
	IWeapon* pWeapon = static_cast<IWeapon*>(TGO::GetObject(hWeapon, false));
	if (!pWeapon)
	{
		return false;
	}


	if (pWeapon->GetOwnerID() && pWeapon->GetOwnerID() != TAITools::GetAIObjectID(m_pAI))
	{
		return true;
	}



	if (pWeapon->m_ClaimedID && pWeapon->m_ClaimedID != TAITools::GetAIObjectID(m_pAI) && !TAITools::ObjectIsDead(pWeapon->m_ClaimedID))
	{
		return true;
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10684ab0 ??_ETAIGoalAcquireWeapon@@UAEPAXI@Z // FUNCTION: SHH360 0x82631238

// FUNCTION: SHH 0x10684a90 ?GetNextRecalcTime@TAIGoalBase@@UAEMXZ // FUNCTION: SHH360 0x826311c8

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82630c70 ?Set_DestDistanceThreshold@TAIBrain@@QAAXM@Z
// FUNCTION: SHH360 0x82631220 ?Reserve@?$TArray@PAUTAIWMFact@@@@QAAXH@Z
