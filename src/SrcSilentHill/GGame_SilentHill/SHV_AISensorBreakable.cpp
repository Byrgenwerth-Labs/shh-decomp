#include "SHV_AISensorBreakable.h"
#include "AI.h"
#include "GO.h"
#include "IBreakable.h"
#include "SHV_AIEnumValues.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "../../SrcCore/GCore/AITools.h"
#include <math.h>


















TAISensorBreakables::TAISensorBreakables() // FUNCTION: SHH 0x10df96a0 // FUNCTION: SHH360 0x82b0b090
{

}

TAISensorBreakables::~TAISensorBreakables() // FUNCTION: SHH 0x10df9700 // FUNCTION: SHH360 0x82b0b108
{

}








bool TAISensorBreakables::UpdateSensor() // FUNCTION: SHH 0x10df9760 // FUNCTION: SHH360 0x82b0b2f8
{
	m_dListTemp.Reserve(8);

	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Knowledge, 1.0f);
	factQuery.SetKnowledgeType(static_cast<EAIMemoryFactKnowledge>(KNOWLEDGE_Breakable), 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);

	TProximity sightProximity(m_pAI->GetPosition(), m_pAI->GetAttributes()->Get_SightRadius());
	TGO::List_GetNearObject(m_dListTemp, sightProximity, IBreakable::GetClassScriptDef(), true, static_cast<unsigned int>(-1), false);
	FilterBreakables(m_dListTemp);

	CreateBreakableMemoryFacts(m_dListTemp);

	m_dListTemp.Clear();

	return true;

}








void TAISensorBreakables::CreateBreakableMemoryFacts(const TArray<IObject *>& dList) // FUNCTION: SHH 0x10df9910 // FUNCTION: SHH360 0x82b0ae60
{
	IBreakable* pBreakable = 0;
	float fMaxDistSq = 0.0f;
	float fDistSq = 0.0f;

	for (int i = 0, maxLength = dList.Length(); i < maxLength; ++i)
	{
		pBreakable = (IBreakable*)dList[i];
		fDistSq = (pBreakable->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared();
		if (fDistSq > fMaxDistSq)
		{
			fMaxDistSq = fDistSq;
		}
	}

	for (int i = 0, maxLength = dList.Length(); i < maxLength; ++i)
	{
		pBreakable = (IBreakable*)dList[i];
		fDistSq = (pBreakable->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared();

		TAIWMFact* pBreakableFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Knowledge);
		if (pBreakableFact)
		{
			pBreakableFact->SetKnowledgeType(static_cast<EAIMemoryFactKnowledge>(KNOWLEDGE_Breakable), 1.0f);
			pBreakableFact->SetTargetObject(pBreakable->GetID(), 1.0f);
			pBreakableFact->SetPos(pBreakable->Mtx_GetPosition(), (fMaxDistSq - fDistSq) / fMaxDistSq);
			pBreakableFact->SetUpdateTime(TAITools::GetElapsedTime());
		}
	}
}









void TAISensorBreakables::FilterBreakables(TArray<IObject *>& dList) // FUNCTION: SHH 0x10df9af0 // FUNCTION: SHH360 0x82b0b1b8
{
	IBreakable* pBreakable = 0;
	float fSenseDistSq = powf(m_pAI->GetAttributes()->Get_HintSenseDistance_Other(), 2.0f);

	for (int i = dList.Length() - 1; i >= 0; --i)
	{
		pBreakable = (IBreakable*)dList[i];

		if ((pBreakable->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared() > fSenseDistSq)
		{
#ifdef _XBOX
			dList.RemoveItem(pBreakable);
#else
			dList.Remove(dList.Idx(pBreakable));
#endif
			continue;
		}

		if (pBreakable->IsDead() == true)
		{
#ifdef _XBOX
			dList.RemoveItem(pBreakable);
#else
			dList.Remove(dList.Idx(pBreakable));
#endif
			continue;
		}

#ifdef _XBOX
		if (!TAITools::CanMoveTo(m_pAI, pBreakable->Mtx_GetPosition()))
#else
		if (!TAITools::CanMoveTo(m_pAI, pBreakable->Mtx_GetPosition(), 6.0f))
#endif
		{
#ifdef _XBOX
			dList.RemoveItem(pBreakable);
#else
			dList.Remove(dList.Idx(pBreakable));
#endif
			continue;
		}
	}

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10df9de0 ??_ETAISensorBreakables@@UAEPAXI@Z // FUNCTION: SHH360 0x82b0b150
