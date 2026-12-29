#include "ITriggerExecuteScript.h"
#include "ICharacter.h"
#include "InstanceManager.h"
#include "GO.h"
#include "StdAssert.h"
#include "StdDynArray.hpp"
#include "TInstRenderData.h"




INSTANCE_IMPLEMENT(ITriggerExecuteScript, IEntity) // FUNCTION: SHH 0x1084c450 // FUNCTION: SHH 0x1084c460 // FUNCTION: SHH 0x1084c470 // FUNCTION: SHH 0x1084c480 // FUNCTION: SHH 0x1084c490 // FUNCTION: SHH360 0x82771d20 // FUNCTION: SHH360 0x82771d30 // FUNCTION: SHH360 0x82771d40 // FUNCTION: SHH360 0x82771d48 // FUNCTION: SHH360 0x82771d58












ITriggerExecuteScript::ITriggerExecuteScript() : m_pCharacter(0) // FUNCTION: SHH 0x1084c4d0 // FUNCTION: SHH360 0x82771f40
{
}





void ITriggerExecuteScript::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x1084c550 // FUNCTION: SHH360 0x82772310
{
	Parent::SlayEd_QueryDrawInfo(dList);

	if (m_pCharacter)
		dList.Add(new TInstRenderDataLink(this, m_pCharacter, TRGB(1.0f, 1.0f, 1.0f), true, 1.0f, false));
}





void ITriggerExecuteScript::Prop_Serialize() // FUNCTION: SHH 0x1084c6d0 // FUNCTION: SHH360 0x827723d8
{
	Parent::Prop_Serialize();

	GetScriptDef()->Prop_AddStr("ScriptName", m_ScriptName, 0);
	TProperty* pProp = GetScriptDef()->Prop_AddInstPtr("Character", m_pCharacter, 0);
	pProp->SetHelpText("Character to ExecuteScript on. Leave empty for the player.");
	pProp->nSlayEdPropType = 2;
}





void ITriggerExecuteScript::Trigger() // FUNCTION: SHH 0x1084c760 // FUNCTION: SHH360 0x82772250
{
	ICharacter* pChar = m_pCharacter;

	ASSERT(TGO::GetPlayer()->IsTypeOf( GETID( ICharacter ) ));

	if (!pChar)
		pChar = static_cast<ICharacter*>(TGO::GetPlayer());

	pChar->ExecuteScript(TIDString(m_ScriptName), 0.0f, 0);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1084ca80 ??_GITriggerExecuteScript@@UAEPAXI@Z // FUNCTION: SHH360 0x827721f0
// FUNCTION: SHH 0x1084ce60 ??_G?$TScriptDefTemplate@UITriggerExecuteScript@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82771eb8
// FUNCTION: SHH 0x1084cb10 ?CreateInstance@?$TScriptDefTemplate@UITriggerExecuteScript@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82771de0
// FUNCTION: SHH 0x1084cc90 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerExecuteScript@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x827720a8
// FUNCTION: SHH 0x1084ccc0 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerExecuteScript@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x827720e0

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82771d18 ??1?$TScriptDefTemplate@UITriggerExecuteScript@@@@UAA@XZ
// FUNCTION: SHH360 0x82771d88 ??0?$TScriptDefTemplate@UITriggerExecuteScript@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82771dd0 ?GetRTTIName@ITriggerExecuteScript@@SAPBDXZ
// FUNCTION: SHH360 0x82771f08 ?GetRTTI@ITriggerExecuteScript@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x831937b0 static ??__E__s_ITriggerExecuteScriptScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df5a0 static ??__F__s_ITriggerExecuteScriptScriptDef@@YAXXZ
