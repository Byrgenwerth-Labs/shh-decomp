// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#include "TProperty.h"
#include <Slayer\standard\TPropertySystem.h>
#include "AIConditions.h"
#include "StdRTTI.h"
#include "StdDynArray.hpp"
struct TArchive;
struct TProperty;
struct TRTTI;
#include "AIConditionMgr.h"
#include "GObjects/InstanceManager.h"
#include <limits.h>
// include: c:\slayer\PC





// GLOBAL: SHH 0x118e6494
const char* s_conditionOpFloat_Names[5] =
{
	"Greater Than",
	"Less Than",
	"Equal To",
	"Not Equal To",
	0
};
TAIConditionProps::~TAIConditionProps() // FUNCTION: SHH 0x10626c80 // FUNCTION: SHH360 0x825ed080
{

	delete GetData();
	m_pData = 0;
	m_nTrait = 0;
}

void TAIConditionProps::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10626d40 // FUNCTION: SHH360 0x825ec498
{
	pScriptDef->Prop_Controller_Begin_("Condition Type", *GetController(), 0, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_AddNull("None");


	TAIConditionMgr::GetInstance()->SerializeConditionControllers(pScriptDef);

	pScriptDef->Prop_Controller_End();
}

void TAIConditionControllerBase::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10626dc0 // FUNCTION: SHH360 0x825eddf8
{

	pScriptDef->Prop_AddGrpList_("Arguments", m_dArguments, 0x100, 0, __FILE__, __LINE__)->SetHelpText("Arguments to pass to AICondition.");
}

void TAIConditionControllerBase::TAIConditionArg::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10626e10 // FUNCTION: SHH360 0x825ed688
{
	if (pScriptDef->Prop_AddFltrGrpBegin_("Variable Type", m_eArgumentType, 0, __FILE__, __LINE__))
	{
		pScriptDef->Prop_AddFltrGrp_Label("[None]");
		pScriptDef->Prop_AddFltrGrp_Label("Boolean");
		pScriptDef->Prop_AddBool("Bool Value", m_bValue, 0);
		pScriptDef->Prop_AddFltrGrp_Label("Float");
		pScriptDef->Prop_AddFlt("Float Value", m_fValue, 0, -1.0e38f, 1.0e38f);
		pScriptDef->Prop_AddFltrGrp_Label("Integer");
		pScriptDef->Prop_AddInt("Integer Value", m_nValue, 0, INT_MIN, INT_MAX);
		pScriptDef->Prop_AddFltrGrp_Label("String");
		pScriptDef->Prop_AddStr("String Value", m_sValue, 0);
		pScriptDef->Prop_AddFltrGrp_Label("Object");
		pScriptDef->Prop_AddInstPtr("Object Value", m_pValue, 0);

		pScriptDef->Prop_AddFltrGrp_End();
	}
}










void TAIConditionController_Bool::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10626f80 // FUNCTION: SHH360 0x825ede28
{
	Parent::Prop_Serialize(pScriptDef);

	pScriptDef->Prop_AddBool("Value", m_bValue, 0);
}










void TAIConditionController_Float::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10626fc0 // FUNCTION: SHH360 0x825edea8
{
	Parent::Prop_Serialize(pScriptDef);

	pScriptDef->Prop_AddDrp("Op", m_eOp, 0, s_conditionOpFloat_Names, 4);
	pScriptDef->Prop_AddFlt("Value", m_fValue, 0, -1.0e38f, 1.0e38f);
}










void TAIConditionController_Var::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10627030 // FUNCTION: SHH360 0x825edf68
{
	Parent::Prop_Serialize(pScriptDef);

	m_variable.Prop_Serialize(pScriptDef);
}

void TAIConditionController_Var::UpdateProps() // FUNCTION: SHH 0x10627060 // FUNCTION: SHH360 0x825ec378
{
	m_variable.UpdateProps();
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x106274d0 ??1?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UAE@XZ // FUNCTION: SHH360 0x825ed0e8
template TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>::~TProperty_GroupList();
// FUNCTION: SHH 0x106274f0 ??1TAIConditionArg@TAIConditionControllerBase@@QAE@XZ
// FUNCTION: SHH 0x10627ff0 ??_E?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825ed520
// FUNCTION: SHH 0x10628030 ??4TAIConditionArg@TAIConditionControllerBase@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x825ec538
// FUNCTION: SHH 0x106280b0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z // FUNCTION: SHH360 0x825ece78
// FUNCTION: SHH 0x106284d0 ??0TAIConditionArg@TAIConditionControllerBase@@QAE@ABU01@@Z // FUNCTION: SHH360 0x825ec630
// FUNCTION: SHH 0x10627190 ??$Prop_AddGrpList__@UTAIConditionArg@TAIConditionControllerBase@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@FG0H@Z // FUNCTION: SHH360 0x825eda50
// FUNCTION: SHH 0x10627180 ??1?$TControllerInterface@IUTAIConditionControllerBase@@@@QAE@XZ
template TControllerInterface<unsigned int, TAIConditionControllerBase>::~TControllerInterface();
// FUNCTION: SHH 0x10627510 ?GetTypeInfo@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x825ed328
template TTypeInfoPrim TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10627540 ?IsTypeOf@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x825ed360
template bool TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x106275c0 ?GetParentTypeInfo@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x825ed2f0
template TTypeInfoPrim TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x106275f0 ?GetTypeName@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UAEPBDXZ // FUNCTION: SHH360 0x825ed180
template char const* TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>::GetTypeName();
// FUNCTION: SHH 0x10627610 ?NewProperty@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x825ed4b0
template TProperty* TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>::NewProperty()const ;
// FUNCTION: SHH 0x106276f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x825ed190
template void* TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10627720 ?GetValue@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UBEPAUTAIConditionArg@TAIConditionControllerBase@@QAXF@Z // FUNCTION: SHH360 0x825ed1a0
template TAIConditionControllerBase::TAIConditionArg* TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x106277c0 ?SetValue@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UAEXPAXABQAUTAIConditionArg@TAIConditionControllerBase@@F@Z // FUNCTION: SHH360 0x825ed3f0
template void TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>::SetValue(void*, TAIConditionControllerBase::TAIConditionArg* const&, short);
// FUNCTION: SHH 0x106278c0 ?SerializeList@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x825edc60
template void TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10627a10 ?SerializeItem@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x825ed238
template void TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10627a70 ?ConstrainItem@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x825ed2a8
template void TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10627ab0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x825ed860
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>, TAIConditionControllerBase::TAIConditionArg, TProperty_GroupInterface, TAIConditionControllerBase::TAIConditionArg*>::NewProperty()const ;
// FUNCTION: SHH 0x10627b60 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z // FUNCTION: SHH360 0x825edd60
template int TPropertyTemplateBase<TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>, TAIConditionControllerBase::TAIConditionArg, TProperty_GroupInterface, TAIConditionControllerBase::TAIConditionArg*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10627c40 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z // FUNCTION: SHH360 0x825ece18
template void TPropertyTemplateBase<TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>, TAIConditionControllerBase::TAIConditionArg, TProperty_GroupInterface, TAIConditionControllerBase::TAIConditionArg*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10627c80 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z // FUNCTION: SHH360 0x825ecc08
template int TPropertyTemplateBase<TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>, TAIConditionControllerBase::TAIConditionArg, TProperty_GroupInterface, TAIConditionControllerBase::TAIConditionArg*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10627cc0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x825eca50
template void TPropertyTemplateBase<TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>, TAIConditionControllerBase::TAIConditionArg, TProperty_GroupInterface, TAIConditionControllerBase::TAIConditionArg*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10627d20 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x825ecab0
template void TPropertyTemplateBase<TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>, TAIConditionControllerBase::TAIConditionArg, TProperty_GroupInterface, TAIConditionControllerBase::TAIConditionArg*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10627da0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z // FUNCTION: SHH360 0x825ecae8
template void TPropertyTemplateBase<TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>, TAIConditionControllerBase::TAIConditionArg, TProperty_GroupInterface, TAIConditionControllerBase::TAIConditionArg*>::Constrain(void*, short);
// FUNCTION: SHH 0x10627e50 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAX@Z // FUNCTION: SHH360 0x825ecb88
template TArray<TAIConditionControllerBase::TAIConditionArg>& TPropertyTemplateBase<TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>, TAIConditionControllerBase::TAIConditionArg, TProperty_GroupInterface, TAIConditionControllerBase::TAIConditionArg*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10627eb0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTAIConditionArg@TAIConditionControllerBase@@QAXF@Z // FUNCTION: SHH360 0x825ecce8
template TAIConditionControllerBase::TAIConditionArg& TPropertyTemplateBase<TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>, TAIConditionControllerBase::TAIConditionArg, TProperty_GroupInterface, TAIConditionControllerBase::TAIConditionArg*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10627f70 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x825ecd68
template bool TPropertyTemplateBase<TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>, TAIConditionControllerBase::TAIConditionArg, TProperty_GroupInterface, TAIConditionControllerBase::TAIConditionArg*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x106280f0 ?SetLength@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAEXHABUTAIConditionArg@TAIConditionControllerBase@@@Z // FUNCTION: SHH360 0x825ed8d8
template void TArray<TAIConditionControllerBase::TAIConditionArg>::SetLength(int, TAIConditionControllerBase::TAIConditionArg const&);
// FUNCTION: SHH 0x10628230 ?Add@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAEHABUTAIConditionArg@TAIConditionControllerBase@@@Z // FUNCTION: SHH360 0x825ed980
template int TArray<TAIConditionControllerBase::TAIConditionArg>::Add(TAIConditionControllerBase::TAIConditionArg const&);
// FUNCTION: SHH 0x106283f0 ?Remove@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAE_NH@Z // FUNCTION: SHH360 0x825ec8a0
template bool TArray<TAIConditionControllerBase::TAIConditionArg>::Remove(int);
// FUNCTION: SHH 0x10628460 ??$rtti_cast@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@@@YAPAU?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x825ecc78
template TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg>* rtti_cast<TProperty_GroupList<TAIConditionControllerBase::TAIConditionArg> >(TRTTI*);
// FUNCTION: SHH 0x10628550 ?At@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAEAAUTAIConditionArg@TAIConditionControllerBase@@H@Z // FUNCTION: SHH360 0x825ec398
template TAIConditionControllerBase::TAIConditionArg& TArray<TAIConditionControllerBase::TAIConditionArg>::At(int);
// FUNCTION: SHH 0x10628640 ?Erase@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAEXPAUTAIConditionArg@TAIConditionControllerBase@@0@Z // FUNCTION: SHH360 0x825ec6b8
template void TArray<TAIConditionControllerBase::TAIConditionArg>::Erase(TAIConditionControllerBase::TAIConditionArg*, TAIConditionControllerBase::TAIConditionArg*);
// FUNCTION: SHH 0x10628720 ?Expand@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@AAEXH@Z // FUNCTION: SHH360 0x825ed5e0
template void TArray<TAIConditionControllerBase::TAIConditionArg>::Expand(int);
// FUNCTION: SHH 0x106287c0 ?MoveToNewBuffer@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@AAEXXZ // FUNCTION: SHH360 0x825ecef8
template void TArray<TAIConditionControllerBase::TAIConditionArg>::MoveToNewBuffer();
// FUNCTION: SHH 0x10628840 ?SetAllocLength@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAEXH@Z // FUNCTION: SHH360 0x825ecf88
template void TArray<TAIConditionControllerBase::TAIConditionArg>::SetAllocLength(int);
// FUNCTION: SHH 0x106289b0 ?Allocate@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@CAPAUTAIConditionArg@TAIConditionControllerBase@@H@Z // FUNCTION: SHH360 0x825ec420
template TAIConditionControllerBase::TAIConditionArg* TArray<TAIConditionControllerBase::TAIConditionArg>::Allocate(int);

// FUNCTION: SHH 0x10628a00 ??$UninitializedCopy@PAUTAIConditionArg@TAIConditionControllerBase@@PAU12@@opt@@YAXPAUTAIConditionArg@TAIConditionControllerBase@@00@Z // FUNCTION: SHH360 0x825ec900
// FUNCTION: SHH 0x10628ac0 ??$MoveOpt@PAUTAIConditionArg@TAIConditionControllerBase@@PAU12@@detail@opt@@YAXPAUTAIConditionArg@TAIConditionControllerBase@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x825ec820

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x825ec380 ?GetController@?$TControllerInterface@IUTAIConditionControllerBase@@@@QAAPAU?$TControllerInterface@HX@@XZ
// FUNCTION: SHH360 0x825ec388 ?IsPtrType@?$type_utils@UTAIConditionArg@TAIConditionControllerBase@@@@SA_NXZ
// FUNCTION: SHH360 0x825ec390 ?IsInGlobalHeap@?$type_utils@UTAIConditionArg@TAIConditionControllerBase@@@@SA_NABUTAIConditionArg@TAIConditionControllerBase@@@Z
// FUNCTION: SHH360 0x825ec448 ??0TAIConditionArg@TAIConditionControllerBase@@QAA@XZ
// FUNCTION: SHH360 0x825ec6a0 ??$placement_new@UTAIConditionArg@TAIConditionControllerBase@@U12@@@YAPAUTAIConditionArg@TAIConditionControllerBase@@PAXABU01@@Z
// FUNCTION: SHH360 0x825ec7a8 ??$UninitializedCopyOpt@PAUTAIConditionArg@TAIConditionControllerBase@@PAU12@@detail@opt@@YAXPAUTAIConditionArg@TAIConditionControllerBase@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825ec930 ??$Move@PAUTAIConditionArg@TAIConditionControllerBase@@PAU12@@opt@@YAXPAUTAIConditionArg@TAIConditionControllerBase@@00@Z
// FUNCTION: SHH360 0x825ec960 ??_GTAIConditionControllerBase@@QAAPAXI@Z
// FUNCTION: SHH360 0x825ec9b8 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UAA@XZ
// FUNCTION: SHH360 0x825eca10 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@QAA@XZ
// FUNCTION: SHH360 0x825ecbf8 ?GetRTTIName@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@SAPBDXZ
// FUNCTION: SHH360 0x825ecc38 ?GetRTTI@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x825ecc70 ??A?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAAAAUTAIConditionArg@TAIConditionControllerBase@@H@Z
// FUNCTION: SHH360 0x825ed140 ??0?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x825ed5a0 ??0?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@QAA@XZ
// FUNCTION: SHH360 0x825eddf0 ??$Prop_AddGrpList_@UTAIConditionArg@TAIConditionControllerBase@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@FG0H@Z
