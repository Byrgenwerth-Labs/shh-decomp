// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
// include: c:\slayer\PC
#include <Slayer\standard\TPropertySystem.h>
#ifdef _XBOX
#include <SrcCore\GCore\GObjects\InstanceManager.h>
#else
#include "SrcCore/GCore/GObjects/InstanceManager.h"
#endif
#include "SHV_ISilentHillQuickInventoryBound.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRTTI.h"
struct TArchive;
struct TProperty;
struct TRTTI;
#include "GO.h"
#include "GOTypes.h"
#include "TWeaponManager.h"
#include "IWeapon.h"
#include "TInstRenderData.h"


TQuickInventoryBoundData::TQuickInventoryBoundData() // FUNCTION: SHH 0x10d57740 // FUNCTION: SHH360 0x82a9ad08
{
}


TQuickInventoryBoundData::~TQuickInventoryBoundData() // FUNCTION: SHH 0x10d57790 // FUNCTION: SHH360 0x82a9ad48
{
}


void TQuickInventoryBoundData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d577e0 // FUNCTION: SHH360 0x82a9c660
{
#ifndef _XBOX
	if (TGO::RunningEditor())
	{
		pScriptDef->Prop_AddDynDrpStr("Usable Pickup Name", m_usablePickupName, 0, TWeaponManager::GetInstance()->GetAllWeaponsList())->SetHelpText("The name of the item that can be used.");
	}
	else
#endif
	{
		pScriptDef->Prop_AddStr("Usable Pickup Name", m_usablePickupName, 0);
	}


	pScriptDef->Prop_AddInstPtr("Trigger On Use", m_pTriggerOnUse, 0)->SetHelpText("The object to trigger when the player uses the correct item.");
}


// GLOBAL: SHH 0x11de9dd0
ISilentHillQuickInventoryBound* ISilentHillQuickInventoryBound::s_pActiveBound;
INSTANCE_IMPLEMENT(ISilentHillQuickInventoryBound, IBound) // FUNCTION: SHH 0x10d57880 // FUNCTION: SHH 0x10d57890 // FUNCTION: SHH 0x10d578a0 // FUNCTION: SHH 0x10d578b0 // FUNCTION: SHH 0x10d578c0 // FUNCTION: SHH360 0x82a9a800 // FUNCTION: SHH360 0x82a9a810 // FUNCTION: SHH360 0x82a9a820 // FUNCTION: SHH360 0x82a9a828 // FUNCTION: SHH360 0x82a9a838



bool ISilentHillQuickInventoryBound::CanUseItemNow() // FUNCTION: SHH 0x10d57900 // FUNCTION: SHH360 0x82a9a868
{
	return s_pActiveBound != 0;
}

bool ISilentHillQuickInventoryBound::UseItem(IWeapon* pWeapon) // FUNCTION: SHH 0x10d57920 // FUNCTION: SHH360 0x82a9aec8
{
	if (!s_pActiveBound)
		return false;

	if (!pWeapon)
		return false;

	for (int i = 0; i < s_pActiveBound->m_dUsablePickupList.Length(); ++i)
	{
		if (!pWeapon->GetName())
			continue;

		if (!s_pActiveBound->m_dUsablePickupList[i].Length())
			continue;

		if (StrICmp(pWeapon->GetName(), *s_pActiveBound->m_dUsablePickupList[i]) == 0)
		{
			if (s_pActiveBound->m_pTriggerOnSuccess)
				GlobalSendTrigger(s_pActiveBound->m_pTriggerOnSuccess, false, false, false, 0, false);

			return true;
		}
	}

	for (int i = 0; i < s_pActiveBound->m_dBoundData.Length(); ++i)
	{
		if (!pWeapon->GetName())
			continue;

		if (!s_pActiveBound->m_dBoundData[i].m_usablePickupName.Length())
			continue;

		if (StrICmp(pWeapon->GetName(), *s_pActiveBound->m_dBoundData[i].m_usablePickupName) == 0)
		{
			if (s_pActiveBound->m_dBoundData[i].m_pTriggerOnUse.GetPtr())
				GlobalSendTrigger(s_pActiveBound->m_dBoundData[i].m_pTriggerOnUse.GetPtr(), false, false, false, 0, false);

			return true;
		}
	}

	return false;
}

ISilentHillQuickInventoryBound::ISilentHillQuickInventoryBound() // FUNCTION: SHH 0x10d57b90 // FUNCTION: SHH360 0x82a9bbe8
{
}


bool ISilentHillQuickInventoryBound::Init() // FUNCTION: SHH 0x10d57c30 // FUNCTION: SHH360 0x82a9c740
{
	if (!IBound::Init())
		return false;

	if (m_usablePickup.Length() && !m_dUsablePickupList.Contains(m_usablePickup))
		m_dUsablePickupList.Add(m_usablePickup);

	return true;
}



void ISilentHillQuickInventoryBound::Object_Remove() // FUNCTION: SHH 0x10d57ca0 // FUNCTION: SHH360 0x82a9a888
{
	IObject::Object_Remove();

	if (s_pActiveBound == this)
		s_pActiveBound = 0;
}



void ISilentHillQuickInventoryBound::Prop_Serialize() // FUNCTION: SHH 0x10d57cd0 // FUNCTION: SHH360 0x82a9cd80
{
	IBound::Prop_Serialize();

#ifndef _XBOX
	if (TGO::RunningEditor())
	{
		GetClassScriptDef()->Prop_AddDynDrpStr("Usable Pickup", m_usablePickup, 0, TWeaponManager::GetInstance()->GetAllWeaponsList())->SetHelpText("The name of the item that can be used.");
		GetClassScriptDef()->Prop_AddDynDrpStrList("Usable Pickup List", m_dUsablePickupList, 16, 0, TWeaponManager::GetInstance()->GetAllWeaponsList())->SetHelpText("The list of items that can be used.");
	}
	else
#endif
	{
		GetClassScriptDef()->Prop_AddStr("Usable Pickup", m_usablePickup, 0);
		GetClassScriptDef()->Prop_AddStrList("Usable Pickup List", m_dUsablePickupList, 16, 0);
	}





	GetClassScriptDef()->Prop_AddGrpList_("Bound Data List", m_dBoundData, 16, 0, __FILE__, __LINE__)->SetHelpText("A list of usable pickups linked to the objects they trigger when used. If you use this you don't need to use the 'Usable Pickup' or 'Usable Pickup List' fields.");

	GetClassScriptDef()->Prop_AddInstPtr("Trigger On Success", m_pTriggerOnSuccess, 0)->SetHelpText("The object to trigger when the player uses the correct item.");
}

void ISilentHillQuickInventoryBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10d57e70 // FUNCTION: SHH360 0x82a9bec0
{
	IBound::SlayEd_QueryDrawInfo(dList);

	if (m_pTriggerOnSuccess.GetPtr())
	{
		dList.Add(new TInstRenderDataLink(this, m_pTriggerOnSuccess, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
	}
}

void ISilentHillQuickInventoryBound::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x10d57ff0 // FUNCTION: SHH360 0x82a9a8d0
{
	IBound::Event_Touch(params);

	if (params.m_pObject != TGO::GetPlayer())
		return;

	s_pActiveBound = this;
}

void ISilentHillQuickInventoryBound::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x10d58020 // FUNCTION: SHH360 0x82a9a920
{
	IBound::Event_UnTouch(params);

	if (params.m_pObject != TGO::GetPlayer())
		return;

	s_pActiveBound = 0;
}



// FUNCTION: SHH 0x10d58560 ??0?$TArray@UTQuickInventoryBoundData@@@@QAE@XZ // FUNCTION: SHH360 0x82a9aae8
template TArray<TQuickInventoryBoundData>::TArray();
// FUNCTION: SHH 0x10d585e0 ??1?$TArray@UTQuickInventoryBoundData@@@@UAE@XZ // FUNCTION: SHH360 0x82a9b3a8
template TArray<TQuickInventoryBoundData>::~TArray();
// FUNCTION: SHH 0x10d586e0 ?OnHeapSwitch@?$TArray@UTQuickInventoryBoundData@@@@UAEXXZ // FUNCTION: SHH360 0x82a9ab40
template void TArray<TQuickInventoryBoundData>::OnHeapSwitch();
// FUNCTION: SHH 0x10d58720 ?OnHeapReset@?$TArray@UTQuickInventoryBoundData@@@@UAEXXZ // FUNCTION: SHH360 0x82a9b448
template void TArray<TQuickInventoryBoundData>::OnHeapReset();
// FUNCTION: SHH 0x10d58830 ?At@?$TArray@UTQuickInventoryBoundData@@@@QAEAAUTQuickInventoryBoundData@@H@Z // FUNCTION: SHH360 0x82a9ab88
template TQuickInventoryBoundData& TArray<TQuickInventoryBoundData>::At(int);
// FUNCTION: SHH 0x10d58920 ??$Destroy@PAUTQuickInventoryBoundData@@@opt@@YAXPAUTQuickInventoryBoundData@@0@Z // FUNCTION: SHH360 0x82a9b248
template void opt::Destroy<TQuickInventoryBoundData*>(TQuickInventoryBoundData*, TQuickInventoryBoundData*);
// FUNCTION: SHH 0x10d59b60 ?Remove@?$TArray@UTQuickInventoryBoundData@@@@QAE_NH@Z // FUNCTION: SHH360 0x82a9ba00
template bool TArray<TQuickInventoryBoundData>::Remove(int);
// FUNCTION: SHH 0x10d59c40 ?Erase@?$TArray@UTQuickInventoryBoundData@@@@QAEXPAUTQuickInventoryBoundData@@0@Z // FUNCTION: SHH360 0x82a9b278
template void TArray<TQuickInventoryBoundData>::Erase(TQuickInventoryBoundData*, TQuickInventoryBoundData*);
// FUNCTION: SHH 0x10d59d30 ?Expand@?$TArray@UTQuickInventoryBoundData@@@@AAEXH@Z // FUNCTION: SHH360 0x82a9c5b8
template void TArray<TQuickInventoryBoundData>::Expand(int);
// FUNCTION: SHH 0x10d59dd0 ?MoveToNewBuffer@?$TArray@UTQuickInventoryBoundData@@@@AAEXXZ // FUNCTION: SHH360 0x82a9ba60
template void TArray<TQuickInventoryBoundData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d59e50 ?SetAllocLength@?$TArray@UTQuickInventoryBoundData@@@@QAEXH@Z // FUNCTION: SHH360 0x82a9baf0
template void TArray<TQuickInventoryBoundData>::SetAllocLength(int);
// FUNCTION: SHH 0x10d59fc0 ?Allocate@?$TArray@UTQuickInventoryBoundData@@@@CAPAUTQuickInventoryBoundData@@H@Z // FUNCTION: SHH360 0x82a9aca8
template TQuickInventoryBoundData* TArray<TQuickInventoryBoundData>::Allocate(int);
// FUNCTION: SHH 0x10d587f0 ??_E?$TArray@UTQuickInventoryBoundData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a9b4d8

// FUNCTION: SHH 0x10d58c90 ??1?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UAE@XZ // FUNCTION: SHH360 0x82a9c088
template TProperty_GroupList<TQuickInventoryBoundData>::~TProperty_GroupList();
// FUNCTION: SHH 0x10d58cb0 ?GetTypeInfo@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a9c2c8
template TTypeInfoPrim TProperty_GroupList<TQuickInventoryBoundData>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10d58ce0 ?IsTypeOf@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82a9c300
template bool TProperty_GroupList<TQuickInventoryBoundData>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10d58d60 ?GetParentTypeInfo@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a9c290
template TTypeInfoPrim TProperty_GroupList<TQuickInventoryBoundData>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10d58d90 ?GetTypeName@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UAEPBDXZ // FUNCTION: SHH360 0x82a9c120
template char const* TProperty_GroupList<TQuickInventoryBoundData>::GetTypeName();
// FUNCTION: SHH 0x10d58db0 ?NewProperty@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82a9c428
template TProperty* TProperty_GroupList<TQuickInventoryBoundData>::NewProperty()const ;
// FUNCTION: SHH 0x10d58e90 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x82a9c130
template void* TProperty_GroupList<TQuickInventoryBoundData>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10d58ec0 ?GetValue@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBEPAUTQuickInventoryBoundData@@QAXF@Z // FUNCTION: SHH360 0x82a9c140
template TQuickInventoryBoundData* TProperty_GroupList<TQuickInventoryBoundData>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10d58f60 ?SetValue@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UAEXPAXABQAUTQuickInventoryBoundData@@F@Z // FUNCTION: SHH360 0x82a9c390
template void TProperty_GroupList<TQuickInventoryBoundData>::SetValue(void*, TQuickInventoryBoundData* const&, short);
// FUNCTION: SHH 0x10d59060 ?SerializeList@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x82a9cbf0
template void TProperty_GroupList<TQuickInventoryBoundData>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10d59190 ?SerializeItem@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82a9c1d8
template void TProperty_GroupList<TQuickInventoryBoundData>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d591f0 ?ConstrainItem@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x82a9c248
template void TProperty_GroupList<TQuickInventoryBoundData>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10d59230 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82a9c7c8
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::NewProperty()const ;
// FUNCTION: SHH 0x10d592e0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x82a9ccf0
template int TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10d593a0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x82a9c498
template void TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10d593e0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x82a9b5c0
template int TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10d59420 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x82a9b5f0
template void TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10d59480 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82a9b650
template void TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d59500 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x82a9b688
template void TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::Constrain(void*, short);
// FUNCTION: SHH 0x10d595b0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTQuickInventoryBoundData@@@@QAX@Z // FUNCTION: SHH360 0x82a9b728
template TArray<TQuickInventoryBoundData>& TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10d59610 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTQuickInventoryBoundData@@QAXF@Z // FUNCTION: SHH360 0x82a9b7a8
template TQuickInventoryBoundData& TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10d596d0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x82a9b8d0
template bool TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10d59bd0 ??$rtti_cast@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@@@YAPAU?$TProperty_GroupList@UTQuickInventoryBoundData@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82a9b860
template TProperty_GroupList<TQuickInventoryBoundData>* rtti_cast<TProperty_GroupList<TQuickInventoryBoundData> >(TRTTI*);
// FUNCTION: SHH 0x10d59750 ??_E?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a9c4f8

// FUNCTION: SHH 0x10d597d0 ?SetLength@?$TArray@UTQuickInventoryBoundData@@@@QAEXHABUTQuickInventoryBoundData@@@Z // FUNCTION: SHH360 0x82a9c840
template void TArray<TQuickInventoryBoundData>::SetLength(int, TQuickInventoryBoundData const&);
// FUNCTION: SHH 0x10d59940 ?Add@?$TArray@UTQuickInventoryBoundData@@@@QAEHABUTQuickInventoryBoundData@@@Z // FUNCTION: SHH360 0x82a9c8f8
template int TArray<TQuickInventoryBoundData>::Add(TQuickInventoryBoundData const&);

// FUNCTION: SHH 0x10d58460 ??_EISilentHillQuickInventoryBound@@UAEPAXI@Z // FUNCTION: SHH360 0x82a9c6d0
// FUNCTION: SHH 0x10d584c0 ??1ISilentHillQuickInventoryBound@@UAE@XZ // FUNCTION: SHH360 0x82a9be78
// FUNCTION: SHH 0x10d5a530 ??_G?$TScriptDefTemplate@UISilentHillQuickInventoryBound@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a9aa98
// FUNCTION: SHH 0x10d5a1e0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillQuickInventoryBound@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a9a9c0
template IInstance* TScriptDefTemplate<ISilentHillQuickInventoryBound>::CreateInstance();
// FUNCTION: SHH 0x10d5a360 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillQuickInventoryBound@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a9ad50
template TTypeInfoPrim TScriptDefTemplate<ISilentHillQuickInventoryBound>::GetTypeInfo();
// FUNCTION: SHH 0x10d5a390 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillQuickInventoryBound@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a9bf90
template IInstance* TScriptDefTemplate<ISilentHillQuickInventoryBound>::CreateDefaultInstance();

// Compiler-generated in this object:
// FUNCTION: SHH 0x10d584a0 ??1IBound@@UAE@XZ // FUNCTION: SHH360 0x82a9a880
// FUNCTION: SHH 0x10d59790 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a9b980

// Template instances and helpers emitted by this object:
// FUNCTION: SHH 0x10d58370 ?IsTypeOf@IBound@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82a9bce8
// FUNCTION: SHH 0x10d5a010 ??$UninitializedCopy@PAUTQuickInventoryBoundData@@PAU1@@opt@@YAXPAUTQuickInventoryBoundData@@00@Z // FUNCTION: SHH360 0x82a9b348
// FUNCTION: SHH 0x10d5a0f0 ??$MoveOpt@PAUTQuickInventoryBoundData@@PAU1@@detail@opt@@YAXPAUTQuickInventoryBoundData@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82a9b1e0
// FUNCTION: SHH 0x10d58980 ??$Prop_AddGrpList__@UTQuickInventoryBoundData@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTQuickInventoryBoundData@@@@FG0H@Z // FUNCTION: SHH360 0x82a9c9e8

// FUNCTION: SHH360 0x82a9a7f8 ??1?$TScriptDefTemplate@UISilentHillQuickInventoryBound@@@@UAA@XZ
// FUNCTION: SHH360 0x82a9a968 ??0?$TScriptDefTemplate@UISilentHillQuickInventoryBound@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82a9a9b0 ?GetRTTIName@ISilentHillQuickInventoryBound@@SAPBDXZ
// FUNCTION: SHH360 0x82a9ab60 ?Length@?$TArray@UTQuickInventoryBoundData@@@@QBAHXZ
// FUNCTION: SHH360 0x82a9ab68 ?Begin@?$TArray@UTQuickInventoryBoundData@@@@QAAPAUTQuickInventoryBoundData@@XZ
// FUNCTION: SHH360 0x82a9ab70 ?End@?$TArray@UTQuickInventoryBoundData@@@@QAAPAUTQuickInventoryBoundData@@XZ
// FUNCTION: SHH360 0x82a9ac98 ?IsPtrType@?$type_utils@UTQuickInventoryBoundData@@@@SA_NXZ
// FUNCTION: SHH360 0x82a9aca0 ?IsInGlobalHeap@?$type_utils@UTQuickInventoryBoundData@@@@SA_NABUTQuickInventoryBoundData@@@Z
// FUNCTION: SHH360 0x82a9acd0 ?GetRTTI@ISilentHillQuickInventoryBound@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a9ad88 ??A?$TArray@UTQuickInventoryBoundData@@@@QAAAAUTQuickInventoryBoundData@@H@Z
// FUNCTION: SHH360 0x82a9ad90 ??4TQuickInventoryBoundData@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82a9add0 ??0TQuickInventoryBoundData@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82a9ae10 ??_GTQuickInventoryBoundData@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a9ae68 ??$placement_new@UTQuickInventoryBoundData@@U1@@@YAPAUTQuickInventoryBoundData@@PAXABU0@@Z
// FUNCTION: SHH360 0x82a9b138 ??$DestroyOpt@PAUTQuickInventoryBoundData@@@detail@opt@@YAXPAUTQuickInventoryBoundData@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a9b188 ??$UninitializedCopyOpt@PAUTQuickInventoryBoundData@@PAU1@@detail@opt@@YAXPAUTQuickInventoryBoundData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a9b378 ??$Move@PAUTQuickInventoryBoundData@@PAU1@@opt@@YAXPAUTQuickInventoryBoundData@@00@Z
// FUNCTION: SHH360 0x82a9b528 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x82a9b580 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x82a9b798 ?GetRTTIName@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@SAPBDXZ
// FUNCTION: SHH360 0x82a9b828 ?GetRTTI@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a9bc88 ?GetRTTIName@IBound@@SAPBDXZ
// FUNCTION: SHH360 0x82a9bcb0 ?GetRTTI@IBound@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a9c0e0 ??0?$TProperty_GroupList@UTQuickInventoryBoundData@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x82a9c578 ??0?$TProperty_GroupList@UTQuickInventoryBoundData@@@@QAA@XZ
// FUNCTION: SHH360 0x82a9cd78 ??$Prop_AddGrpList_@UTQuickInventoryBoundData@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTQuickInventoryBoundData@@@@FG0H@Z

// FUNCTION: SHH360 0x83196978 static ??__E__s_ISilentHillQuickInventoryBoundScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0500 static ??__F__s_ISilentHillQuickInventoryBoundScriptDef@@YAXXZ
