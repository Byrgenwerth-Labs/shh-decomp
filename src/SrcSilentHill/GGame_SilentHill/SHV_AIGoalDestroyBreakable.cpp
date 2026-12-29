#include "SHV_AIGoalDestroyBreakable.h"
#include "AI.h"
#include "GO.h"
#include "IBreakable.h"
#include "SHV_AIEnumValues.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "../../SrcCore/GCore/AIDatabase.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/AIWorldState.h"
#include "ICharacter.h"
#ifdef _XBOX
#include "StdBitField.h"
#endif
#undef GetObject
#include "GCoreReal.h"













TAIGoalDestroyBreakable::TAIGoalDestroyBreakable() // FUNCTION: SHH 0x10e02e00 // FUNCTION: SHH360 0x82b105c8
	: m_hBestBreakable(0), m_distanceThreshold(0.0f), m_maxAcceptableAngle(45.0f), m_maxAcceptableDistance(360.0f)
{
}

TAIGoalDestroyBreakable::~TAIGoalDestroyBreakable() // FUNCTION: SHH 0x10e02e60 // FUNCTION: SHH360 0x82b10630
{

}

void TAIGoalDestroyBreakable::InitGoal(TAI* pAI, EAIGoalType eGoalType, TAIDB_GoalRecord* pRecord) // FUNCTION: SHH 0x10e02e80 // FUNCTION: SHH360 0x82b11208
{
	Parent::InitGoal(pAI, eGoalType, pRecord);
	GetCustomXMLData();
}

void TAIGoalDestroyBreakable::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x10e02eb0 // FUNCTION: SHH360 0x82b11240
{
	Parent::NotifyDatabaseRefreshed();
	GetCustomXMLData();
}

void TAIGoalDestroyBreakable::GetCustomXMLData() // FUNCTION: SHH 0x10e02ed0 // FUNCTION: SHH360 0x82b11038
{
	const TXMLCustomField* pFieldDistanceThreshold = m_pGoalRecord->GetCustomField(TIDStringLiteral("DistanceThreshold"));
	const TXMLCustomField* pFieldMaxAcceptableAngle = m_pGoalRecord->GetCustomField(TIDStringLiteral("MaxAcceptableAngle"));
	const TXMLCustomField* pFieldMaxAcceptableDistance = m_pGoalRecord->GetCustomField(TIDStringLiteral("MaxAcceptableDistance"));

	if (pFieldDistanceThreshold)
	{
		m_distanceThreshold = pFieldDistanceThreshold->GetAsFloat();
	}

	if (pFieldMaxAcceptableAngle)
	{
		m_maxAcceptableAngle = pFieldMaxAcceptableAngle->GetAsFloat();
	}

	if (pFieldMaxAcceptableDistance)
	{
		m_maxAcceptableDistance = pFieldMaxAcceptableDistance->GetAsFloat();
	}
}

void TAIGoalDestroyBreakable::ActivateGoal() // FUNCTION: SHH 0x10e03100 // FUNCTION: SHH360 0x82b10640
{
	Parent::ActivateGoal();

	m_pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);
	m_pAI->GetBrain()->Set_ScriptedTargetObject(m_hBestBreakable);
	m_pAI->GetBrain()->Set_DestDistanceThreshold(m_distanceThreshold);
	m_pAI->GetBrain()->Set_InvalidateTarget(true);
}

void TAIGoalDestroyBreakable::DeactivateGoal() // FUNCTION: SHH 0x10e03190 // FUNCTION: SHH360 0x82b106b0
{
	Parent::DeactivateGoal();

	m_pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_None);
	m_pAI->GetBrain()->Set_ScriptedTargetObject(0);
	m_pAI->GetBrain()->Set_InvalidateTarget(true);
}

void TAIGoalDestroyBreakable::CalculateGoalRelevance() // FUNCTION: SHH 0x10e031f0 // FUNCTION: SHH360 0x82b117a0
{
	IBreakable* pBreakable = GetBestBlockingBreakable();


	if (!pBreakable)
	{
		m_fGoalRelevance = 0.0f;
	}
	else
	{
		m_hBestBreakable = pBreakable->GetID();
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_eGoalType);
	}
}

void TAIGoalDestroyBreakable::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10e03270 // FUNCTION: SHH360 0x82b10708
{
	worldState.SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_BreakableDestroyed), 0, WST_HObject, m_hBestBreakable);
}

bool TAIGoalDestroyBreakable::ReplanRequired() // FUNCTION: SHH 0x10e032a0 // FUNCTION: SHH360 0x82b10c90
{



	if (Parent::ReplanRequired())
		return true;

	if (!m_hBestBreakable)
		return true;
	IBreakable* pBreakable = rtti_cast<IBreakable>(TGO::GetObject(m_hBestBreakable, false));
	if (!pBreakable)
		return true;
	if (pBreakable->IsDead())
		return true;

	if (!IsBreakableBlockingTarget(pBreakable))
		return true;

	return false;
}

void TAIGoalDestroyBreakable::GetBreakableFactList(TArray<TAIWMFact *>& dBreakableFactList) // FUNCTION: SHH 0x10e03320 // FUNCTION: SHH360 0x82b11358
{
	const TArray<TAIWMFact *>& dFacts = m_pAI->GetWorkingMemory()->GetFactList();

	for (int i = 0, nFacts = dFacts.Length(); i < nFacts; ++i)
	{
		if (dFacts[i]->IsSet(TAIWMFact::FACTMASK_KnowledgeType) && dFacts[i]->GetKnowledgeType() == KNOWLEDGE_Breakable)
		{
			dBreakableFactList.Add(dFacts.At(i));
		}
	}
}

void TAIGoalDestroyBreakable::GetBlockingBreakableList(TArray<IBreakable *>& dBlockingBreakableList) // FUNCTION: SHH 0x10e033d0 // FUNCTION: SHH360 0x82b11498
{

	TArray<TAIWMFact *> dBreakableFactList;
	GetBreakableFactList(dBreakableFactList);


	if (dBreakableFactList.Length() == 0)
		return;

	for (int i = 0, nFacts = dBreakableFactList.Length(); i < nFacts; ++i)
	{
		IBreakable* pBreakable = GetBreakableFromFact(dBreakableFactList[i]);
		if (pBreakable && IsBreakableBlockingTarget(pBreakable))
		{
			dBlockingBreakableList.Add(pBreakable);
		}
	}
}
IBreakable* TAIGoalDestroyBreakable::GetBestBlockingBreakable() // FUNCTION: SHH 0x10e034b0 // FUNCTION: SHH360 0x82b11678
{

	if (!m_pAI->GetBrain()->Get_TargetObject())
		return NULL;

	TArray<IBreakable *> dBlockingBreakableList;
	GetBlockingBreakableList(dBlockingBreakableList);


	if (dBlockingBreakableList.Length() == 0)
		return NULL;

	float bestScore = INT_MAX;
	int bestIndex = 0;

	for (int i = 0, nBreakables = dBlockingBreakableList.Length(); i < nBreakables; ++i)
	{
		int breakableScore = GetBreakableScore(dBlockingBreakableList[i]);

		if (breakableScore < bestScore)
		{
			bestScore = breakableScore;
			bestIndex = i;
		}
	}

	return dBlockingBreakableList.At(bestIndex);
}

IBreakable* TAIGoalDestroyBreakable::GetBreakableFromFact(TAIWMFact* pFact) // FUNCTION: SHH 0x10e03600 // FUNCTION: SHH360 0x82b10d18
{
	unsigned int hObject = pFact->GetTargetObject();

	if (!hObject)
		return NULL;

	return rtti_cast<IBreakable>(TGO::GetObject(hObject, false));
}

bool TAIGoalDestroyBreakable::IsBreakableBlockingTarget(IBreakable* pBreakable) // FUNCTION: SHH 0x10e03640 // FUNCTION: SHH360 0x82b10938
{
	ASSERT(pBreakable);

	TVector vPos = m_pAI->GetCharacter()->Mtx_GetWorld().rl;
	TVector vTargetPos = m_pAI->GetBrain()->Get_TargetPosition();
	TVector vBreakablePos = pBreakable->Mtx_GetWorld().rl;

	TVector vToTarget = vPos - vTargetPos;




	TVector vToBreakable = vPos - vBreakablePos;


	float targetDistance = vToTarget.Length();
	float breakableDistance = vToBreakable.Length();


	float maxDistance = m_maxAcceptableDistance;
	if (targetDistance < breakableDistance)
		return false;
	if (breakableDistance > maxDistance)
		return false;

	vToTarget.Normalize();
	vToBreakable.Normalize();

	float angle = MACos((vToTarget ^ vToBreakable) / (vToTarget.Length() * vToBreakable.Length())) * 57.29578f;
	float maxAngle = (maxDistance - breakableDistance) / maxDistance * m_maxAcceptableAngle;


	if (angle > 180.0)
		angle = GCORE_REAL(360.0) - angle;

	if (angle > maxAngle)
		return false;
	return true;
}
float TAIGoalDestroyBreakable::GetBreakableScore(IBreakable* pBreakable) // FUNCTION: SHH 0x10e03900 // FUNCTION: SHH360 0x82b10b00
{
	TVector vPos = m_pAI->GetCharacter()->Mtx_GetWorld().rl;
	TVector vBreakablePos = pBreakable->Mtx_GetWorld().rl;

	TVector vToBreakable = vPos - vBreakablePos;

	return vToBreakable.Length();
}


// FUNCTION: SHH 0x10e03cb0 ??_GTAIGoalDestroyBreakable@@UAEPAXI@Z // FUNCTION: SHH360 0x82b108d8


// FUNCTION: SHH 0x10e03cf0 ??0?$TArray@PAUIBreakable@@@@QAE@XZ // FUNCTION: SHH360 0x82b10728
// FUNCTION: SHH 0x10e03d70 ??1?$TArray@PAUIBreakable@@@@UAE@XZ // FUNCTION: SHH360 0x82b10d60
// FUNCTION: SHH 0x10e03e60 ?OnHeapSwitch@?$TArray@PAUIBreakable@@@@UAEXXZ // FUNCTION: SHH360 0x82b10780
// FUNCTION: SHH 0x10e03ea0 ?OnHeapReset@?$TArray@PAUIBreakable@@@@UAEXXZ // FUNCTION: SHH360 0x82b10dd8
// FUNCTION: SHH 0x10e03f60 ?Add@?$TArray@PAUIBreakable@@@@QAEHABQAUIBreakable@@@Z // FUNCTION: SHH360 0x82b11278
// FUNCTION: SHH 0x10e040c0 ??_E?$TArray@PAUIBreakable@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b10e40
// FUNCTION: SHH 0x10e04100 ?At@?$TArray@PAUIBreakable@@@@QAEAAPAUIBreakable@@H@Z // FUNCTION: SHH360 0x82b107d8
// FUNCTION: SHH 0x10e041f0 ?Expand@?$TArray@PAUIBreakable@@@@AAEXH@Z // FUNCTION: SHH360 0x82b11160
// FUNCTION: SHH 0x10e04290 ?MoveToNewBuffer@?$TArray@PAUIBreakable@@@@AAEXXZ // FUNCTION: SHH360 0x82b10e90
// FUNCTION: SHH 0x10e04340 ?SetAllocLength@?$TArray@PAUIBreakable@@@@QAEXH@Z // FUNCTION: SHH360 0x82b10f20
// FUNCTION: SHH 0x10e044f0 ?Allocate@?$TArray@PAUIBreakable@@@@CAPAPAUIBreakable@@H@Z // FUNCTION: SHH360 0x82b10860
// FUNCTION: SHH 0x10e04540 ?Erase@?$TArray@PAUIBreakable@@@@QAEXPAPAUIBreakable@@0@Z // FUNCTION: SHH360 0x82b10bc8

template TArray<IBreakable*>::TArray();
template TArray<IBreakable*>::~TArray();
template void TArray<IBreakable*>::OnHeapSwitch();
template void TArray<IBreakable*>::OnHeapReset();
template int TArray<IBreakable*>::Add(IBreakable* const&);
template IBreakable*& TArray<IBreakable*>::At(int);
template void TArray<IBreakable*>::Expand(int);
template void TArray<IBreakable*>::MoveToNewBuffer();
template void TArray<IBreakable*>::SetAllocLength(int);
template IBreakable** TArray<IBreakable*>::Allocate(int);
template void TArray<IBreakable*>::Erase(IBreakable**, IBreakable**);

// FUNCTION: SHH360 0x82b107a0 ?Length@?$TArray@PAUIBreakable@@@@QBAHXZ
// FUNCTION: SHH360 0x82b107a8 ?IsPtrType@?$type_utils@PAUIBreakable@@@@SA_NXZ
// FUNCTION: SHH360 0x82b107b0 ?IsInGlobalHeap@?$type_utils@PAUIBreakable@@@@SA_NPBUIBreakable@@@Z
// FUNCTION: SHH360 0x82b107b8 ?Begin@?$TArray@PAUIBreakable@@@@QAAPAPAUIBreakable@@XZ
// FUNCTION: SHH360 0x82b107c0 ?End@?$TArray@PAUIBreakable@@@@QAAPAPAUIBreakable@@XZ
// FUNCTION: SHH360 0x82b10888 ??$DestroyOpt@PAPAUIBreakable@@@detail@opt@@YAXPAPAUIBreakable@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b10890 ??$UninitializedCopyOpt@PAPAUIBreakable@@PAPAU1@@detail@opt@@YAXPAPAUIBreakable@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b108b8 ??$MoveOpt@PAUIBreakable@@@detail@opt@@YAXPAPAUIBreakable@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b10b90 ??A?$TArray@PAUIBreakable@@@@QAAAAPAUIBreakable@@H@Z
// FUNCTION: SHH360 0x82b10b98 ??$Destroy@PAPAUIBreakable@@@opt@@YAXPAPAUIBreakable@@0@Z
// FUNCTION: SHH360 0x82b10ba0 ??$UninitializedCopy@PAPAUIBreakable@@PAPAU1@@opt@@YAXPAPAUIBreakable@@00@Z
// FUNCTION: SHH360 0x82b10c70 ??$Move@PAPAUIBreakable@@PAPAU1@@opt@@YAXPAPAUIBreakable@@00@Z
