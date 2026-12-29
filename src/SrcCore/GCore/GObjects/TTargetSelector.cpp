#include "TTargetSelector.h"
#include "TTargetConditionBase.h"
#include "GO.h"
#include "IObject.h"
#include "StdDynArray.hpp"
#include "StdMem_Helper.h"

TTargetSelector::TTargetSelector() : m_lastValidCondition(0), m_targetID(-1) // FUNCTION: SHH 0x106f20e0 // FUNCTION: SHH360 0x82678d68
{
	m_dConditions.Clear();
}



void TTargetSelector::Reset() // FUNCTION: SHH 0x106f2150 // FUNCTION: SHH360 0x82678748
{
	TTargetConditionBase** Condition = m_dConditions.Begin();

	while (Condition != m_dConditions.End())
	{
		(*Condition)->Reset();
		++Condition;
	}
	m_lastValidCondition = 0;
}



void TTargetSelector::AddCondition(TTargetConditionBase* pCondition) // FUNCTION: SHH 0x106f21b0 // FUNCTION: SHH360 0x826790d8
{
	if (m_dConditions.Contains(pCondition))
		return;

	m_dConditions.Add(pCondition);
}



void TTargetSelector::InsertBeforeLastCondition(TTargetConditionBase* pCondition) // FUNCTION: SHH 0x106f21e0 // FUNCTION: SHH360 0x82679148
{
	if (m_dConditions.Contains(pCondition))
		return;

	if (m_dConditions.Length() > 0)
	{
		TTargetConditionBase** locationToAddAt = m_dConditions.End();
		--locationToAddAt;
		m_dConditions.Insert(locationToAddAt, pCondition);
	}
	else
		m_dConditions.Add(pCondition);
}



void TTargetSelector::RunConditions(ICharacter* pChar, float elapsed) // FUNCTION: SHH 0x106f2260 // FUNCTION: SHH360 0x82678a68
{
	bool bSuccess = false;

	TTargetConditionBase** Condition = m_dConditions.Begin();

	while (Condition != m_dConditions.End() && !bSuccess)
	{
		(*Condition)->UpdateCondition(pChar, elapsed);
		if ((*Condition)->IsConditionGood())
		{
			if (m_lastValidCondition != *Condition)
			{
				InformAllConditionsOfChange(*Condition);
				m_lastValidCondition = *Condition;
			}

			IObject* pTarget = (*Condition)->GetTarget(pChar);
			if (pTarget)
				m_targetID = pTarget->GetID();
			else
				m_targetID = -1;

			bSuccess = true;
		}

		++Condition;
	}

}


IObject* TTargetSelector::GetTarget() // FUNCTION: SHH 0x106f2360 // FUNCTION: SHH360 0x826785c0
{
	return TGO::GetObject(m_targetID, false);
}


void TTargetSelector::RenderDebug(int nDebugLine) // FUNCTION: SHH 0x106f2380 // FUNCTION: SHH360 0x826785d0
{
	if (m_lastValidCondition)
		m_lastValidCondition->RenderDebug(nDebugLine);








}


void TTargetSelector::InformAllConditionsOfChange(TTargetConditionBase* pCondition) // FUNCTION: SHH 0x106f23b0 // FUNCTION: SHH360 0x826787c8
{
	TTargetConditionBase** Condition = m_dConditions.Begin();

	while (Condition != m_dConditions.End())
	{
		(*Condition)->ActiveConditionChanged(pCondition);
		++Condition;
	}
}

TTargetConditionBase* TTargetSelector::GetConditionOfType(TTypeInfoPrim aTypeInfo) // FUNCTION: SHH 0x106f2410 // FUNCTION: SHH360 0x82678830
{
	TTargetConditionBase** Condition = m_dConditions.Begin();

	while (Condition != m_dConditions.End())
	{
		if ((*Condition)->IsTypeOf(aTypeInfo))
			return *Condition;

		++Condition;
	}

	return 0;
}

TTargetConditionBase* TTargetSelector::GetConditionWithName(const char* name) // FUNCTION: SHH 0x106f2480 // FUNCTION: SHH360 0x826788c8
{
	TTargetConditionBase** Condition = m_dConditions.Begin();

	while (Condition != m_dConditions.End())
	{
		if (StrICmp((*Condition)->GetTypeName(), name) == 0)
			return *Condition;

		++Condition;
	}

	return 0;
}






// FUNCTION: SHH 0x106f25f0 ??0?$TArray@PAUTTargetConditionBase@@@@QAE@XZ // FUNCTION: SHH360 0x826785f8
// FUNCTION: SHH 0x106f2670 ?Clear@?$TArray@PAUTTargetConditionBase@@@@QAEXXZ // FUNCTION: SHH360 0x82678b78
// FUNCTION: SHH 0x106f26f0 ?Add@?$TArray@PAUTTargetConditionBase@@@@QAEHABQAUTTargetConditionBase@@@Z // FUNCTION: SHH360 0x82678e98
// FUNCTION: SHH 0x106f2850 ?Insert@?$TArray@PAUTTargetConditionBase@@@@QAEPAPAUTTargetConditionBase@@PAPAU2@ABQAU2@@Z // FUNCTION: SHH360 0x82678f78
// FUNCTION: SHH 0x106f2b10 ?Contains@?$TArray@PAUTTargetConditionBase@@@@QBE_NABQAUTTargetConditionBase@@@Z // FUNCTION: SHH360 0x82678650
// FUNCTION: SHH 0x106f2b70 ?Expand@?$TArray@PAUTTargetConditionBase@@@@AAEXH@Z // FUNCTION: SHH360 0x82678df0
// FUNCTION: SHH 0x106f2c10 ?MoveToNewBuffer@?$TArray@PAUTTargetConditionBase@@@@AAEXXZ // FUNCTION: SHH360 0x82678bc0
// FUNCTION: SHH 0x106f2cc0 ?SetAllocLength@?$TArray@PAUTTargetConditionBase@@@@QAEXH@Z // FUNCTION: SHH360 0x82678c50
// FUNCTION: SHH 0x106f2e70 ?Allocate@?$TArray@PAUTTargetConditionBase@@@@CAPAPAUTTargetConditionBase@@H@Z // FUNCTION: SHH360 0x826786b0
// FUNCTION: SHH 0x106f2ec0 ?Erase@?$TArray@PAUTTargetConditionBase@@@@QAEXPAPAUTTargetConditionBase@@0@Z // FUNCTION: SHH360 0x826789a0

template TArray<TTargetConditionBase*>::TArray();
template void TArray<TTargetConditionBase*>::Clear();
template int TArray<TTargetConditionBase*>::Add(TTargetConditionBase* const&);
template TTargetConditionBase** TArray<TTargetConditionBase*>::Insert(TTargetConditionBase**, TTargetConditionBase* const&);
template bool TArray<TTargetConditionBase*>::Contains(TTargetConditionBase* const&)const ;
template void TArray<TTargetConditionBase*>::Expand(int);
template void TArray<TTargetConditionBase*>::MoveToNewBuffer();
template void TArray<TTargetConditionBase*>::SetAllocLength(int);
template TTargetConditionBase** TArray<TTargetConditionBase*>::Allocate(int);
template void TArray<TTargetConditionBase*>::Erase(TTargetConditionBase**, TTargetConditionBase**);

// FUNCTION: SHH360 0x82678698 ?IsPtrType@?$type_utils@PAUTTargetConditionBase@@@@SA_NXZ
// FUNCTION: SHH360 0x826786a0 ?IsInGlobalHeap@?$type_utils@PAUTTargetConditionBase@@@@SA_NPBUTTargetConditionBase@@@Z
// FUNCTION: SHH360 0x826786a8 ?Capacity@?$TArray@PAUTTargetConditionBase@@@@QBAHXZ
// FUNCTION: SHH360 0x826786d8 ??$MoveBackwardsOpt@PAUTTargetConditionBase@@@detail@opt@@YAXPAPAUTTargetConditionBase@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82678700 ??$UninitializedCopyOpt@PAPAUTTargetConditionBase@@PAPAU1@@detail@opt@@YAXPAPAUTTargetConditionBase@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82678728 ??$MoveOpt@PAUTTargetConditionBase@@@detail@opt@@YAXPAPAUTTargetConditionBase@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82678950 ??$MoveBackwards@PAPAUTTargetConditionBase@@PAPAU1@@opt@@YAXPAPAUTTargetConditionBase@@00@Z
// FUNCTION: SHH360 0x82678978 ??$UninitializedCopy@PAPAUTTargetConditionBase@@PAPAU1@@opt@@YAXPAPAUTTargetConditionBase@@00@Z
// FUNCTION: SHH360 0x82678a48 ??$Move@PAPAUTTargetConditionBase@@PAPAU1@@opt@@YAXPAPAUTTargetConditionBase@@00@Z
