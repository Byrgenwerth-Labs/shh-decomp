#include "IContainmentRegion.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "GO.h"
#include "AIBrain.h"
#include "GObjects/AI.h"
#include "StdArchive.h"
#include "AIAttributes.h"
#include "GObjects/TInstRenderData.h"

// macro expansion (lines 28-28): IContainmentRegion::GetClassScriptDef, IContainmentRegion::GetScriptDef, IContainmentRegion::GetScriptSize, IContainmentRegion::GetScriptName, IContainmentRegion::GetSingleton
INSTANCE_IMPLEMENT(IContainmentRegion, IAIHintRegion) // FUNCTION: SHH 0x106bf020 // FUNCTION: SHH 0x106bf030 // FUNCTION: SHH 0x106bf040 // FUNCTION: SHH 0x106bf050 // FUNCTION: SHH 0x106bf060 // FUNCTION: SHH360 0x826560b0 // FUNCTION: SHH360 0x826560c0 // FUNCTION: SHH360 0x826560d0 // FUNCTION: SHH360 0x826560d8 // FUNCTION: SHH360 0x826560e8

int ShuffleHints(const THintSortInfo* pHint1, const THintSortInfo* pHint2) // FUNCTION: SHH 0x106bf0a0 // FUNCTION: SHH360 0x82656118
{
	if (pHint1->fRandValue < pHint2->fRandValue)
	{
		return -1;
	}
	else
	{
		return 1;
	}
}

IContainmentRegion::IContainmentRegion() // FUNCTION: SHH 0x106bf0d0 // FUNCTION: SHH360 0x82656f50
	: m_bIgnoreAfterCombat(false), m_bFirstTick(true), m_bEnableInitially(true),
	  m_bContainSenses(true), m_bSelectRandomHint(true)
{
	m_eBoundType = HINTBOUND_Box;
	m_fWidth = 180.0f;
	m_fHeight = 180.0f;
	m_fDepth = 180.0f;
	m_fOffset = 72.0f;
	m_bObeyFacing = false;
	m_bEnabled = false;
	m_eHintType = HINTTYPE_ContainmentRegion;
	m_eUrgency = MOVEURGENCY_Run;
	m_taskFlags |= TASKFLAG_CancelIfAttacked | TASKFLAG_CancelIfEnemyDetected;
}

IContainmentRegion::~IContainmentRegion() // FUNCTION: SHH 0x106bf210 // FUNCTION: SHH360 0x82657158
{
}

bool IContainmentRegion::Init() // FUNCTION: SHH 0x106bf280 // FUNCTION: SHH360 0x826571a8
{
	if (!Parent::Init())
		return false;
	if (m_dHintList.Length() == 0)
		Warning(WARNING_LevelDesign, TString("Containment regions require delegates, but region %d has no assigned hints.", GetID()));
	for (unsigned int i = 0; i < m_dAssignedChars.Length(); i++)
		m_dCharactersUsingNode.Add(m_dAssignedChars[i]->GetID());
	return true;
}

void IContainmentRegion::InitInLevel() // FUNCTION: SHH 0x106bf3f0 // FUNCTION: SHH360 0x82656138
{
	Parent::InitInLevel();
	if (m_bEnableInitially || m_bEnabled)
		Trigger();
}

bool IContainmentRegion::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x106bf430 // FUNCTION: SHH360 0x82656190
{
	if (!Parent::SerializePersistentData(aArchive))
		return false;

	aArchive << m_bEnabled;
	return aArchive.errorMessage == 0;
}

void IContainmentRegion::Trigger() // FUNCTION: SHH 0x106bf480 // FUNCTION: SHH360 0x82656d00
{
	if (Ghosted())
		UnGhost();
	m_bEnabled = true;
	SetEnabledForCharacters(IsEnabled());
}

void IContainmentRegion::UnTrigger() // FUNCTION: SHH 0x106bf4e0 // FUNCTION: SHH360 0x82656d58
{
	m_bEnabled = false;
	SetEnabledForCharacters(IsEnabled());
}

void IContainmentRegion::TriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106bf510 // FUNCTION: SHH360 0x82656200
{
	m_bEnabled = true;
	pCharacter->GetAI()->GetBrain()->Set_ContainmentRegion(this);
}

void IContainmentRegion::UnTriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106bf550 // FUNCTION: SHH360 0x82656218
{
	m_bEnabled = false;
	pCharacter->GetAI()->GetBrain()->Set_ContainmentRegion(0);
}

void IContainmentRegion::AssignCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106bf590 // FUNCTION: SHH360 0x82657318
{
	if (!pCharacter)
		return;

	unsigned int hCharacter = pCharacter->GetID();
	if (!m_dCharactersUsingNode.Contains(hCharacter))
		m_dCharactersUsingNode.Add(hCharacter);
}
#ifndef _XBOX
void IContainmentRegion::UnclaimHint(TAI* pAI) // FUNCTION: SHH 0x106bf5f0
{
}
#endif
void IContainmentRegion::SetEnabledForCharacters(bool bEnabled) // FUNCTION: SHH 0x106bf600 // STUB: SHH360 0x82656850
{
	for (int i = m_dCharactersUsingNode.Length() - 1; i >= 0; i--)
	{
		ICharacter* pCharacter = (ICharacter*)TGO::GetObject(m_dCharactersUsingNode[i], false);
		if (!pCharacter || !pCharacter->GetAI() || !pCharacter->GetAI()->GetBrain())
		{
			m_dCharactersUsingNode.Remove(i);
			continue;
		}
		if (bEnabled)
			pCharacter->GetAI()->GetBrain()->Set_ContainmentRegion(this);
		else
			pCharacter->GetAI()->GetBrain()->Set_ContainmentRegion(0);
	}
}

bool IContainmentRegion::ValidForCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106bf700 // FUNCTION: SHH360 0x82656230
{
	return Parent::ValidForCharacter(pCharacter);
}

void IContainmentRegion::NotifyAIInCombat(TAI* pAI) // FUNCTION: SHH 0x106bf720 // FUNCTION: SHH360 0x826573b8
{
	if (!pAI)
		return;
	if (pAI->GetAttributes()->Get_BreakFromRegionAfterCombat() || m_bIgnoreAfterCombat)
	{
		int index = 0;
		for (unsigned int* it = m_dCharactersUsingNode.Begin(); it != m_dCharactersUsingNode.End(); it++)
		{
			ICharacter* pCharacter = (ICharacter*)TGO::GetObject(*it, false);
			if (pCharacter && pCharacter->GetAI() == pAI)
			{
				pAI->GetBrain()->Set_ContainmentRegion(0);
				m_dCharactersUsingNode.Erase(it);
				return;
			}
		}
	}
}

void IContainmentRegion::ShuffleHintList() // FUNCTION: SHH 0x106bf810 // FUNCTION: SHH360 0x82657748
{
	TArray<THintSortInfo> dSortList;
	for (unsigned int i = 0, count = m_dHintList.Length(); i < count; i++)
	{
		THintSortInfo info;
		info.fRandValue = TGO::Rand(1.0f);
		info.pHint = m_dHintList[i];
		dSortList.Add(info);
	}
	dSortList.Sort(ShuffleHints);
	m_dHintList.Clear();
	for (unsigned int j = 0, count = dSortList.Length(); j < count; j++)
		m_dHintList.Add(dSortList[j].pHint);
}

IAIHint* IContainmentRegion::GetCurrentlySelectedDelegate(TAI* pAI) // FUNCTION: SHH 0x106bf990 // FUNCTION: SHH360 0x82656948
{
	IAIHint* pDelegate = pAI->GetBrain()->Get_DestinationHint();
	if (!pDelegate)
		pDelegate = pAI->GetCurrentHint(false);
	bool bInList = m_dHintList.Contains(pDelegate);
	if (bInList)
		return pDelegate;
	return 0;
}

IAIHint* IContainmentRegion::GetFirstValidDelegate(TAI* pAI, bool bClaimAutomatically) // FUNCTION: SHH 0x106bfa50 // FUNCTION: SHH360 0x826569d8
{
	TArray<IInstancePtr<IAIHint> >& dHints = m_dHintList;
	for (unsigned int i = 0; i < dHints.Length(); i++)
	{
		IAIHint* pHint = dHints[i];
		if (pHint && PointInRegion(pHint->GetHintUsePosition(pAI), 6.0f) && pHint->IsTacticallyValid(pAI, 0, 0, TACTICS_Standard))
		{
			if (bClaimAutomatically && !pHint->ClaimHint(pAI))
				continue;
			return pHint;
		}
	}
	return 0;
}

IAIHint* IContainmentRegion::SelectDelegateHint(TAI* pAI, const TVector* pAttractPos, const TVector* pRepelPos, bool bClaimAutomatically) // FUNCTION: SHH 0x106bfb40 // FUNCTION: SHH360 0x82657a40
{
	IAIHint* pHint = GetCurrentlySelectedDelegate(pAI);
	if (!pHint)
	{
		if (SelectHintRandomly())
			ShuffleHintList();
		pHint = GetFirstValidDelegate(pAI, bClaimAutomatically);
	}
	return pHint;
}

void IContainmentRegion::Script_Setup() // FUNCTION: SHH 0x106bfba0 // FUNCTION: SHH360 0x82656238
{
}

void IContainmentRegion::Prop_Serialize() // FUNCTION: SHH 0x106bfbb0 // FUNCTION: SHH360 0x82657a90
{
	Parent::Prop_Serialize();

	TProperty* pProp1 = GetClassScriptDef()->Prop_AddInstPtrList("Assigned Characters", m_dAssignedChars, 256, 0);
	pProp1->SetHelpText("The characters to contain within this region once it's enabled.");
	pProp1->nSlayEdPropType = 2;

	TProperty* pProp2 = GetClassScriptDef()->Prop_AddBool("Ignore After Combat", m_bIgnoreAfterCombat, 0);
	pProp2->SetHelpText("If TRUE, AIs will no longer use this cover region after they've engaged in combat.");

	TProperty* pProp3 = GetClassScriptDef()->Prop_AddBool("Select Hint Randomly", m_bSelectRandomHint, 0);
	pProp3->SetHelpText("If True, AIs will select from \"Hints List\" randomly.  If False, hints will be selected in order.");

	TProperty* pProp4 = GetClassScriptDef()->Prop_AddBool("Enable On Startup", m_bEnableInitially, 0);
	pProp3->SetHelpText("If True, Assigned AIs will be contained on level startup."); // BUG: Retail sets help text on the previous property.

	TProperty* pProp5 = GetClassScriptDef()->Prop_AddInstPtrList("Delegate Hints", m_dHintList, 256, 0);
	pProp5->SetHelpText("A list of hints from which AIs will select randomly when entering the region.");
	pProp5->nSlayEdPropType = 2;
	TProperty* pProp6 = GetClassScriptDef()->Prop_AddBool("Contain Senses", m_bContainSenses, 0);
	pProp6->SetHelpText("When Set, characters will be unaware of stimuli outside their current containment region.");
}
void IContainmentRegion::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106bfd50 // FUNCTION: SHH360 0x82656240
{
#ifndef _XBOX
	for (unsigned int i = 0; i < m_dHintList.Length(); i++)
	{
		dList.Add(new TInstRenderDataLink(this, m_dHintList[i], TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	}
	for (unsigned int i = 0; i < m_dCharactersUsingNode.Length(); i++) // BUG: Retail iterates to m_dCharactersUsingNode.Length() while indexing m_dAssignedChars.
	{
		dList.Add(new TInstRenderDataLink(this, m_dAssignedChars[i], TRGB(1.0f, 1.0f, 0.0f), true, 1.0f, false));
	}
#endif
	Parent::SlayEd_QueryDrawInfo(dList);
}

const char* IContainmentRegion::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106c0090 // FUNCTION: SHH360 0x82656248
{
	return "containment_region";
}

// FUNCTION: SHH 0x106c05f0 ??_EIContainmentRegion@@UAEPAXI@Z // FUNCTION: SHH360 0x82657618

// FUNCTION: SHH 0x106c1240 ?CreateInstance@?$TScriptDefTemplate@UIContainmentRegion@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826562a0
// FUNCTION: SHH 0x106c13c0 ?GetTypeInfo@?$TScriptDefTemplate@UIContainmentRegion@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82656660
// FUNCTION: SHH 0x106c13f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIContainmentRegion@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82657478
// FUNCTION: SHH 0x106c1590 ??_G?$TScriptDefTemplate@UIContainmentRegion@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82656378

// FUNCTION: SHH 0x106c06c0 ??0?$TArray@UTHintSortInfo@@@@QAE@XZ // FUNCTION: SHH360 0x82656420
// FUNCTION: SHH 0x106c0740 ??1?$TArray@UTHintSortInfo@@@@UAE@XZ // FUNCTION: SHH360 0x82656b50
// FUNCTION: SHH 0x106c0850 ?OnHeapSwitch@?$TArray@UTHintSortInfo@@@@UAEXXZ // FUNCTION: SHH360 0x82656478
// FUNCTION: SHH 0x106c0890 ?OnHeapReset@?$TArray@UTHintSortInfo@@@@UAEXXZ // FUNCTION: SHH360 0x82656bc8
// FUNCTION: SHH 0x106c0970 ?Add@?$TArray@UTHintSortInfo@@@@QAEHABUTHintSortInfo@@@Z // FUNCTION: SHH360 0x82657688
// FUNCTION: SHH 0x106c0ad0 ?Sort@?$TArray@UTHintSortInfo@@@@QAEXP6AHPBUTHintSortInfo@@0@Z@Z // FUNCTION: SHH360 0x82656718
// FUNCTION: SHH 0x106c0b00 ??_G?$TArray@UTHintSortInfo@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82656c30
// FUNCTION: SHH 0x106c0b40 ?At@?$TArray@UTHintSortInfo@@@@QAEAAUTHintSortInfo@@H@Z // FUNCTION: SHH360 0x826564d0
// FUNCTION: SHH 0x106c0c30 ?Sort@?$TArray@UTHintSortInfo@@@@QAEXHHP6AHPBUTHintSortInfo@@0@Z@Z // FUNCTION: SHH360 0x82656558
// FUNCTION: SHH 0x106c0d40 ?Expand@?$TArray@UTHintSortInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x82657570
// FUNCTION: SHH 0x106c0de0 ?MoveToNewBuffer@?$TArray@UTHintSortInfo@@@@AAEXXZ // FUNCTION: SHH360 0x82656d68
// FUNCTION: SHH 0x106c0ec0 ?SetAllocLength@?$TArray@UTHintSortInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x82656e08
// FUNCTION: SHH 0x106c10f0 ?Allocate@?$TArray@UTHintSortInfo@@@@CAPAUTHintSortInfo@@H@Z // FUNCTION: SHH360 0x82656608
// FUNCTION: SHH 0x106c1140 ?Erase@?$TArray@UTHintSortInfo@@@@QAEXPAUTHintSortInfo@@0@Z // FUNCTION: SHH360 0x82656730

template TArray<THintSortInfo>::TArray();
template TArray<THintSortInfo>::~TArray();
template void TArray<THintSortInfo>::OnHeapSwitch();
template void TArray<THintSortInfo>::OnHeapReset();
template int TArray<THintSortInfo>::Add(THintSortInfo const&);
template void TArray<THintSortInfo>::Sort(int (*)(THintSortInfo const*, THintSortInfo const*));
template THintSortInfo& TArray<THintSortInfo>::At(int);
template void TArray<THintSortInfo>::Sort(int, int, int (*)(THintSortInfo const*, THintSortInfo const*));
template void TArray<THintSortInfo>::Expand(int);
template void TArray<THintSortInfo>::MoveToNewBuffer();
template void TArray<THintSortInfo>::SetAllocLength(int);
template THintSortInfo* TArray<THintSortInfo>::Allocate(int);
template void TArray<THintSortInfo>::Erase(THintSortInfo*, THintSortInfo*);

// FUNCTION: SHH 0x106c0630 ?Contains@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QBE_NABU?$IInstancePtr@UIAIHint@@@@@Z // FUNCTION: SHH360 0x82656698
template bool TArray<IInstancePtr<IAIHint> >::Contains(IInstancePtr<IAIHint> const&) const;

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82656078 ?Set_ContainmentRegion@TAIBrain@@QAAXPAUIContainmentRegion@@@Z
// FUNCTION: SHH360 0x82656080 ?Get_BreakFromRegionAfterCombat@TAIAttributes@@QAA_NXZ
// FUNCTION: SHH360 0x82656088 ?IsEnabled@IAIHint@@QAA_NXZ
// FUNCTION: SHH360 0x82656098 ?SelectHintRandomly@IContainmentRegion@@QBA_NXZ
// FUNCTION: SHH360 0x826560a8 ??1?$TScriptDefTemplate@UIContainmentRegion@@@@UAA@XZ
// FUNCTION: SHH360 0x82656258 ??0?$TScriptDefTemplate@UIContainmentRegion@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x826563c8 ??0?$IInstancePtr@UIAIHint@@@@QAA@PAUIAIHint@@@Z
// FUNCTION: SHH360 0x82656498 ?Length@?$TArray@UTHintSortInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x826564a0 ?IsPtrType@?$type_utils@UTHintSortInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x826564a8 ?IsInGlobalHeap@?$type_utils@UTHintSortInfo@@@@SA_NABUTHintSortInfo@@@Z
// FUNCTION: SHH360 0x826564b0 ?Begin@?$TArray@UTHintSortInfo@@@@QAAPAUTHintSortInfo@@XZ
// FUNCTION: SHH360 0x826564b8 ?End@?$TArray@UTHintSortInfo@@@@QAAPAUTHintSortInfo@@XZ
// FUNCTION: SHH360 0x82656630 ??$DestroyOpt@PAUTHintSortInfo@@@detail@opt@@YAXPAUTHintSortInfo@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82656638 ??$placement_new@UTHintSortInfo@@U1@@@YAPAUTHintSortInfo@@PAXABU0@@Z
// FUNCTION: SHH360 0x82656710 ??A?$TArray@UTHintSortInfo@@@@QAAAAUTHintSortInfo@@H@Z
// FUNCTION: SHH360 0x82656728 ??$Destroy@PAUTHintSortInfo@@@opt@@YAXPAUTHintSortInfo@@0@Z
// FUNCTION: SHH360 0x826567e0 ??$UninitializedCopyOpt@PAUTHintSortInfo@@PAU1@@detail@opt@@YAXPAUTHintSortInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82656818 ??$MoveOpt@PAUTHintSortInfo@@PAU1@@detail@opt@@YAXPAUTHintSortInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82656c80 ??$UninitializedCopy@PAUTHintSortInfo@@PAU1@@opt@@YAXPAUTHintSortInfo@@00@Z
// FUNCTION: SHH360 0x82656cc0 ??$Move@PAUTHintSortInfo@@PAU1@@opt@@YAXPAUTHintSortInfo@@00@Z

// FUNCTION: SHH360 0x83191c10 static ??__E__s_IContainmentRegionScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df0b0 static ??__F__s_IContainmentRegionScriptDef@@YAXXZ
