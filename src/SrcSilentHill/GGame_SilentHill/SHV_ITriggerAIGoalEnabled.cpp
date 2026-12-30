// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..\Slayer
#include <standard\TPropertySystem.h>
#include "SHV_ITriggerAIGoalEnabled.h"
#include "StdDynArray.hpp"
#include "TProperty.h"
#include "StdRTTI.h"
#include "InstanceManager.h"
struct TArchive;
struct TProperty;
struct TRTTI;
#include "../../SrcCore/GCore/TGCoreInterface.h"
#include "../../SrcCore/GCore/AITools.h"
#include "ICharacter.h"
// include: c:\slayer\PC\Slayer
#include "TInstRenderData.h"
#include "StdMem_Helper.h"
#include "../../SrcCore/GCore/GObjects/AI.h"
#include "../../SrcCore/GCore/AIGoalMgr.h"
// GLOBAL: SHH 0x11dedb60
TArray<const char*> ITriggerAIGoalEnabled::TGoalSwitch::s_dGoalNames;
INSTANCE_IMPLEMENT(ITriggerAIGoalEnabled, IEntity) // FUNCTION: SHH 0x10e355e0 // FUNCTION: SHH 0x10e355f0 // FUNCTION: SHH 0x10e35600 // FUNCTION: SHH 0x10e35610 // FUNCTION: SHH 0x10e35620 // FUNCTION: SHH360 0x82b30d90 // FUNCTION: SHH360 0x82b30da0 // FUNCTION: SHH360 0x82b30db0 // FUNCTION: SHH360 0x82b30db8 // FUNCTION: SHH360 0x82b30dc8

ITriggerAIGoalEnabled::ITriggerAIGoalEnabled() // FUNCTION: SHH 0x10e35660 // FUNCTION: SHH360 0x82b31940
{

}

ITriggerAIGoalEnabled::~ITriggerAIGoalEnabled() // FUNCTION: SHH 0x10e356d0 // FUNCTION: SHH360 0x82b31ae8
{

}

void ITriggerAIGoalEnabled::Prop_Serialize() // FUNCTION: SHH 0x10e35740 // FUNCTION: SHH360 0x82b32cf0
{
	IObject::Prop_Serialize();
#ifndef _XBOX
	CheckGoalNamesLoaded();
#endif




	GetClassScriptDef()->Prop_AddInstPtrList("Characters", m_dCharacters, 16, 0)->SetHelpText("The characters whose goals will be changed.")->nSlayEdPropType = 2;

	GetClassScriptDef()->Prop_AddGrpList_("Goal Switches", m_dGoalSwitches, 64, 0, __FILE__, __LINE__)->SetHelpText("Specifies the changes to the attached characters goals.")->nSlayEdPropType = 2;


}

void ITriggerAIGoalEnabled::Trigger() // FUNCTION: SHH 0x10e357f0 // FUNCTION: SHH360 0x82b313c0
{
	Parent::Trigger();

	for (unsigned int iSwitch = 0, nSwitches = m_dGoalSwitches.Length(); iSwitch < nSwitches; ++iSwitch)
	{
		TGoalSwitch& goalSwitch = m_dGoalSwitches[iSwitch];
		for (unsigned int iChar = 0, nChars = m_dCharacters.Length(); iChar < nChars; ++iChar)
		{
			ICharacter* pChar = m_dCharacters.At(iChar);
			if (pChar && pChar->GetAI())
			{
				TAIGoalMgr* pGoalMgr = pChar->GetAI()->GetGoalMgr();
				if (goalSwitch.m_bEnable)
					pGoalMgr->AddGoal(static_cast<EAIGoalType>(goalSwitch.m_eGoalType), 0.0f);
				else
					pGoalMgr->RemoveGoal(static_cast<EAIGoalType>(goalSwitch.m_eGoalType));
			}
			// Original dereferences pChar->GetAI() outside the null check above.
			pChar->GetAI()->GetBrain()->Set_SelectAction(true);
		}
	}
}

void ITriggerAIGoalEnabled::SlayEd_Init() // FUNCTION: SHH 0x10e35930
{
	CheckGoalNamesLoaded();

}


void ITriggerAIGoalEnabled::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e35950 // FUNCTION: SHH360 0x82b30df8
{
#ifndef _XBOX
	Parent::SlayEd_QueryDrawInfo(dList);
	for (unsigned int i = 0, nCharacters = m_dCharacters.Length(); i < nCharacters; i++)
	{
		ICharacter* pCharacter = m_dCharacters.At(i);
		if (pCharacter)
			dList.Add(new TInstRenderDataLink(this, pCharacter, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	}



#endif
}

void ITriggerAIGoalEnabled::TGoalSwitch::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e35b30 // FUNCTION: SHH360 0x82b30e00
{

	pScriptDef->Prop_AddDrp("Goal Type", m_eGoalType, 0, s_dGoalNames)->SetHelpText("The goal to enable or disable.");

	pScriptDef->Prop_AddBool("Enabled?", m_bEnable, 0)->SetHelpText("Whether the goal should be enabled or disabled on trigger.");
}

void ITriggerAIGoalEnabled::CheckGoalNamesLoaded() // FUNCTION: SHH 0x10e35b90 // FUNCTION: SHH360 0x82b32280
{
	if (TGoalSwitch::s_dGoalNames.Length() == 0)
	{
		unsigned int numGoals = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfGoals();
		for (unsigned int i = 0; i < numGoals; ++i)
		{
			const char* szGoalName = TAITools::GoalTypeNameFromEnum(static_cast<EAIGoalType>(i));
			TGoalSwitch::s_dGoalNames.Add(szGoalName);
		}
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e35eb0 ??_GITriggerAIGoalEnabled@@UAEPAXI@Z // FUNCTION: SHH360 0x82b32210
// FUNCTION: SHH 0x10e361a0 ??_G?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b31628
// FUNCTION: SHH 0x10e362d0 ??$Prop_AddGrpList__@UTGoalSwitch@ITriggerAIGoalEnabled@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@FG0H@Z // FUNCTION: SHH360 0x82b32910
// FUNCTION: SHH 0x10e365b0 ??1?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAE@XZ // FUNCTION: SHH360 0x82b322f8
// FUNCTION: SHH 0x10e36f50 ??_E?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b326d8
// FUNCTION: SHH 0x10e36f90 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b320e8
// FUNCTION: SHH 0x10e37b70 ??_E?$TScriptDefTemplate@UITriggerAIGoalEnabled@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b30fb8

// FUNCTION: SHH 0x10e35ef0 ??0?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAE@XZ // FUNCTION: SHH360 0x82b31008
template TArray<ITriggerAIGoalEnabled::TGoalSwitch>::TArray();
// FUNCTION: SHH 0x10e35f70 ??1?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAE@XZ // FUNCTION: SHH360 0x82b31548
template TArray<ITriggerAIGoalEnabled::TGoalSwitch>::~TArray();
// FUNCTION: SHH 0x10e36080 ?OnHeapSwitch@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAEXXZ // FUNCTION: SHH360 0x82b31060
template void TArray<ITriggerAIGoalEnabled::TGoalSwitch>::OnHeapSwitch();
// FUNCTION: SHH 0x10e360c0 ?OnHeapReset@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAEXXZ // FUNCTION: SHH360 0x82b315c0
template void TArray<ITriggerAIGoalEnabled::TGoalSwitch>::OnHeapReset();
// FUNCTION: SHH 0x10e361e0 ?At@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAEAAUTGoalSwitch@ITriggerAIGoalEnabled@@H@Z // FUNCTION: SHH360 0x82b310a8
template ITriggerAIGoalEnabled::TGoalSwitch& TArray<ITriggerAIGoalEnabled::TGoalSwitch>::At(int);
// FUNCTION: SHH 0x10e365d0 ?GetTypeInfo@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b325a0
template TTypeInfoPrim TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10e36600 ?IsTypeOf@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82b325d8
template bool TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10e36680 ?GetParentTypeInfo@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b32568
template TTypeInfoPrim TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10e366b0 ?GetTypeName@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAEPBDXZ // FUNCTION: SHH360 0x82b32390
template char const* TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>::GetTypeName();
// FUNCTION: SHH 0x10e366d0 ?NewProperty@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82b32668
template TProperty* TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>::NewProperty()const ;
// FUNCTION: SHH 0x10e367b0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x82b323a0
template void* TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10e367e0 ?GetValue@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UBEPAUTGoalSwitch@ITriggerAIGoalEnabled@@QAXF@Z // FUNCTION: SHH360 0x82b323b0
template ITriggerAIGoalEnabled::TGoalSwitch* TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10e36880 ?SetValue@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAEXPAXABQAUTGoalSwitch@ITriggerAIGoalEnabled@@F@Z // FUNCTION: SHH360 0x82b32448
template void TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>::SetValue(void*, ITriggerAIGoalEnabled::TGoalSwitch* const&, short);
// FUNCTION: SHH 0x10e36900 ?SerializeList@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x82b32b10
template void TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10e369e0 ?SerializeItem@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82b324b0
template void TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e36a40 ?ConstrainItem@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x82b32520
template void TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10e36a80 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82b32c00
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>, ITriggerAIGoalEnabled::TGoalSwitch, TProperty_GroupInterface, ITriggerAIGoalEnabled::TGoalSwitch*>::NewProperty()const ;
// FUNCTION: SHH 0x10e36b30 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z // FUNCTION: SHH360 0x82b32c78
template int TPropertyTemplateBase<TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>, ITriggerAIGoalEnabled::TGoalSwitch, TProperty_GroupInterface, ITriggerAIGoalEnabled::TGoalSwitch*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10e36ba0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z // FUNCTION: SHH360 0x82b32088
template void TPropertyTemplateBase<TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>, ITriggerAIGoalEnabled::TGoalSwitch, TProperty_GroupInterface, ITriggerAIGoalEnabled::TGoalSwitch*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10e36be0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z // FUNCTION: SHH360 0x82b31cc8
template int TPropertyTemplateBase<TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>, ITriggerAIGoalEnabled::TGoalSwitch, TProperty_GroupInterface, ITriggerAIGoalEnabled::TGoalSwitch*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10e36c20 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x82b31cf8
template void TPropertyTemplateBase<TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>, ITriggerAIGoalEnabled::TGoalSwitch, TProperty_GroupInterface, ITriggerAIGoalEnabled::TGoalSwitch*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10e36c80 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82b31d58
template void TPropertyTemplateBase<TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>, ITriggerAIGoalEnabled::TGoalSwitch, TProperty_GroupInterface, ITriggerAIGoalEnabled::TGoalSwitch*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e36d00 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z // FUNCTION: SHH360 0x82b31d90
template void TPropertyTemplateBase<TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>, ITriggerAIGoalEnabled::TGoalSwitch, TProperty_GroupInterface, ITriggerAIGoalEnabled::TGoalSwitch*>::Constrain(void*, short);
// FUNCTION: SHH 0x10e36db0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAX@Z // FUNCTION: SHH360 0x82b31e30
template TArray<ITriggerAIGoalEnabled::TGoalSwitch>& TPropertyTemplateBase<TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>, ITriggerAIGoalEnabled::TGoalSwitch, TProperty_GroupInterface, ITriggerAIGoalEnabled::TGoalSwitch*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10e36e10 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTGoalSwitch@ITriggerAIGoalEnabled@@QAXF@Z // FUNCTION: SHH360 0x82b31eb0
template ITriggerAIGoalEnabled::TGoalSwitch& TPropertyTemplateBase<TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>, ITriggerAIGoalEnabled::TGoalSwitch, TProperty_GroupInterface, ITriggerAIGoalEnabled::TGoalSwitch*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10e36ed0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x82b31fd8
template bool TPropertyTemplateBase<TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>, ITriggerAIGoalEnabled::TGoalSwitch, TProperty_GroupInterface, ITriggerAIGoalEnabled::TGoalSwitch*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10e36fd0 ?SetLength@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAEXHABUTGoalSwitch@ITriggerAIGoalEnabled@@@Z // FUNCTION: SHH360 0x82b32798
template void TArray<ITriggerAIGoalEnabled::TGoalSwitch>::SetLength(int, ITriggerAIGoalEnabled::TGoalSwitch const&);
// FUNCTION: SHH 0x10e370e0 ?Add@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAEHABUTGoalSwitch@ITriggerAIGoalEnabled@@@Z // FUNCTION: SHH360 0x82b32848
template int TArray<ITriggerAIGoalEnabled::TGoalSwitch>::Add(ITriggerAIGoalEnabled::TGoalSwitch const&);
// FUNCTION: SHH 0x10e37240 ?Remove@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAE_NH@Z // FUNCTION: SHH360 0x82b31678
template bool TArray<ITriggerAIGoalEnabled::TGoalSwitch>::Remove(int);
// FUNCTION: SHH 0x10e372b0 ??$rtti_cast@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@@@YAPAU?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82b31f68
template TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch>* rtti_cast<TProperty_GroupList<ITriggerAIGoalEnabled::TGoalSwitch> >(TRTTI*);
// FUNCTION: SHH 0x10e37320 ?Erase@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAEXPAUTGoalSwitch@ITriggerAIGoalEnabled@@0@Z // FUNCTION: SHH360 0x82b312a0
template void TArray<ITriggerAIGoalEnabled::TGoalSwitch>::Erase(ITriggerAIGoalEnabled::TGoalSwitch*, ITriggerAIGoalEnabled::TGoalSwitch*);
// FUNCTION: SHH 0x10e37420 ?Expand@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@AAEXH@Z // FUNCTION: SHH360 0x82b32168
template void TArray<ITriggerAIGoalEnabled::TGoalSwitch>::Expand(int);
// FUNCTION: SHH 0x10e374c0 ?MoveToNewBuffer@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@AAEXXZ // FUNCTION: SHH360 0x82b31758
template void TArray<ITriggerAIGoalEnabled::TGoalSwitch>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e375a0 ?SetAllocLength@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAEXH@Z // FUNCTION: SHH360 0x82b317f8
template void TArray<ITriggerAIGoalEnabled::TGoalSwitch>::SetAllocLength(int);
// FUNCTION: SHH 0x10e377d0 ?Allocate@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@CAPAUTGoalSwitch@ITriggerAIGoalEnabled@@H@Z // FUNCTION: SHH360 0x82b311d0
template ITriggerAIGoalEnabled::TGoalSwitch* TArray<ITriggerAIGoalEnabled::TGoalSwitch>::Allocate(int);
// FUNCTION: SHH 0x10e37820 ?CreateInstance@?$TScriptDefTemplate@UITriggerAIGoalEnabled@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b30ee0
template IInstance* TScriptDefTemplate<ITriggerAIGoalEnabled>::CreateInstance();
// FUNCTION: SHH 0x10e379a0 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerAIGoalEnabled@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b31258
template TTypeInfoPrim TScriptDefTemplate<ITriggerAIGoalEnabled>::GetTypeInfo();
// FUNCTION: SHH 0x10e379d0 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerAIGoalEnabled@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b31b38
template IInstance* TScriptDefTemplate<ITriggerAIGoalEnabled>::CreateDefaultInstance();

// FUNCTION: SHH 0x10e35d90 ?GetTypeInfo@ITriggerAIGoalEnabled@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b319e8
// FUNCTION: SHH 0x10e35dc0 ?IsTypeOf@ITriggerAIGoalEnabled@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82b31a20
// FUNCTION: SHH 0x10e35e50 ?GetParentTypeInfo@ITriggerAIGoalEnabled@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b31ab0
// FUNCTION: SHH 0x10e35e80 ?GetTypeName@ITriggerAIGoalEnabled@@UAEPBDXZ // FUNCTION: SHH360 0x82b319d0
// FUNCTION: SHH 0x10e35ea0 ?IsEditorType@ITriggerAIGoalEnabled@@UBE_NXZ // FUNCTION: SHH360 0x82b319e0

// FUNCTION: SHH360 0x82b30d80 ?GetGoalMgr@TAI@@QBAPAUTAIGoalMgr@@XZ
// FUNCTION: SHH360 0x82b30d88 ??1?$TScriptDefTemplate@UITriggerAIGoalEnabled@@@@UAA@XZ
// FUNCTION: SHH360 0x82b30e88 ??0?$TScriptDefTemplate@UITriggerAIGoalEnabled@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b30ed0 ?GetRTTIName@ITriggerAIGoalEnabled@@SAPBDXZ
// FUNCTION: SHH360 0x82b31080 ?Length@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QBAHXZ
// FUNCTION: SHH360 0x82b31088 ?Begin@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAAPAUTGoalSwitch@ITriggerAIGoalEnabled@@XZ
// FUNCTION: SHH360 0x82b31090 ?End@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAAPAUTGoalSwitch@ITriggerAIGoalEnabled@@XZ
// FUNCTION: SHH360 0x82b311b8 ??$DestroyOpt@PAUTGoalSwitch@ITriggerAIGoalEnabled@@@detail@opt@@YAXPAUTGoalSwitch@ITriggerAIGoalEnabled@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b311c0 ?IsPtrType@?$type_utils@UTGoalSwitch@ITriggerAIGoalEnabled@@@@SA_NXZ
// FUNCTION: SHH360 0x82b311c8 ?IsInGlobalHeap@?$type_utils@UTGoalSwitch@ITriggerAIGoalEnabled@@@@SA_NABUTGoalSwitch@ITriggerAIGoalEnabled@@@Z
// FUNCTION: SHH360 0x82b311f8 ??$placement_new@UTGoalSwitch@ITriggerAIGoalEnabled@@U12@@@YAPAUTGoalSwitch@ITriggerAIGoalEnabled@@PAXABU01@@Z
// FUNCTION: SHH360 0x82b31220 ?GetRTTI@ITriggerAIGoalEnabled@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b31290 ??A?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAAAAUTGoalSwitch@ITriggerAIGoalEnabled@@H@Z
// FUNCTION: SHH360 0x82b31298 ??$Destroy@PAUTGoalSwitch@ITriggerAIGoalEnabled@@@opt@@YAXPAUTGoalSwitch@ITriggerAIGoalEnabled@@0@Z
// FUNCTION: SHH360 0x82b31350 ??$UninitializedCopyOpt@PAUTGoalSwitch@ITriggerAIGoalEnabled@@PAU12@@detail@opt@@YAXPAUTGoalSwitch@ITriggerAIGoalEnabled@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b31388 ??$MoveOpt@PAUTGoalSwitch@ITriggerAIGoalEnabled@@PAU12@@detail@opt@@YAXPAUTGoalSwitch@ITriggerAIGoalEnabled@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b316d8 ??$UninitializedCopy@PAUTGoalSwitch@ITriggerAIGoalEnabled@@PAU12@@opt@@YAXPAUTGoalSwitch@ITriggerAIGoalEnabled@@00@Z
// FUNCTION: SHH360 0x82b31718 ??$Move@PAUTGoalSwitch@ITriggerAIGoalEnabled@@PAU12@@opt@@YAXPAUTGoalSwitch@ITriggerAIGoalEnabled@@00@Z
// FUNCTION: SHH360 0x82b31c30 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UAA@XZ
// FUNCTION: SHH360 0x82b31c88 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@QAA@XZ
// FUNCTION: SHH360 0x82b31ea0 ?GetRTTIName@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@SAPBDXZ
// FUNCTION: SHH360 0x82b31f30 ?GetRTTI@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b32350 ??0?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x82b32758 ??0?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAA@XZ
// FUNCTION: SHH360 0x82b32908 ?SlayEd_Init@ITriggerAIGoalEnabled@@QAAXXZ
// FUNCTION: SHH360 0x82b32ce8 ??$Prop_AddGrpList_@UTGoalSwitch@ITriggerAIGoalEnabled@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@FG0H@Z

// FUNCTION: SHH360 0x831979d8 static ??__E__s_ITriggerAIGoalEnabledScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83197a48 static ??__E?s_dGoalNames@TGoalSwitch@ITriggerAIGoalEnabled@@2U?$TArray@PBD@@A@@YAXXZ
// FUNCTION: SHH360 0x832e08a8 static ??__F__s_ITriggerAIGoalEnabledScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e08b8 static ??__F?s_dGoalNames@TGoalSwitch@ITriggerAIGoalEnabled@@2U?$TArray@PBD@@A@@YAXXZ
