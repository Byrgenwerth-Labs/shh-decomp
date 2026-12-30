// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#include "AIEvents.h"
#include "StdDynArray.hpp"
#include "TProperty.h"
#include <Slayer\standard\TPropertySystem.h>
#include "AITriggers.h"
#include "AIConditions.h"
#include "AIConfidence.h"
#include "StdSequenceOptimizers.hpp"
#include "StdRTTI.h"
#include "GObjects/AI.h"
#include "GObjects/ICharacter.h"
#include "AIBrain.h"
#include "AIWorkingMemory.h"
#include "AIAttributes.h"
#include "GObjects/InstanceManager.h"
// include: c:\slayer\PC
#include "AIConditionMgr.h"
#include "GObjects/GO.h"
#define _AI_NAME_ARRAY_LENGTH(names) (sizeof(names) / sizeof((names)[0]) - 1)

// GLOBAL: SHH 0x118e61b8
const char* s_AIEventNamesCore[] =
{
	"First Threat Detected",
	"First Threat Spotted",
	"Damage Taken",
	"Squad Member Took Damage",
	"Squad Member Died",
	"Suppressed",
	"Heard Enemy",
	"Damaged Enemy",
	"Attacked Enemy via Melee",
	"Weapon Acquired",
	"New Threat Spotted",
	"New Threat Detected",
	"Heard Noise",
	"Every Frame",
	"Can't Path To Enemy",
	0
};















TAIEvents::TAIEvents() : m_pAI(0) // FUNCTION: SHH 0x105f6ad0 // FUNCTION: SHH360 0x825cd978
{
	ASSERTMSG(AIEVENT_MAX_CORE == _AI_NAME_ARRAY_LENGTH(s_AIEventNamesCore), "Events enumeration and events name array are out of sync!");


	for (unsigned int i = 0; i < AIEVENT_MAX_CORE; i++)
	{
		m_dEventDefs[i].idsEventName = TIDString(s_AIEventNamesCore[i]);
	}
}









bool TAIEvents::Initialize(TAI* pAI) // FUNCTION: SHH 0x105f6c20 // FUNCTION: SHH360 0x825c8f88
{
	ASSERTMSG(pAI, "Invalid AI ptr sent to AI events.");



	m_pAI = pAI;

	m_dEventDefs[0].szDlgType = "FSE";
	return true;
}








void TAIEvents::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x105f6cd0 // FUNCTION: SHH360 0x825cf3b0
{


	for (unsigned int i = 0; i < 15; i++)
	{
		pScriptDef->Prop_AddGrpList_(s_AIEventNamesCore[i], m_dEventHandlerArrays[i], 0x100, 0, __FILE__, __LINE__);
	}
}










void TAIEvents::HandleEvent(int eEvent, void* pScriptData) // FUNCTION: SHH 0x105f6d40 // FUNCTION: SHH360 0x825caba8
{


	ASSERTMSG(eEvent >= 0, "TAIEvents::NotifyEvent(): Invalid event.");
	if (eEvent < 15)
	{

		ApplyConfidenceEffects(m_dEventDefs[eEvent]);



		TriggerObject(m_dEventDefs[eEvent].pTriggerObject);
		TriggerScript(m_dEventDefs[eEvent].sScriptName, pScriptData);
		TriggerDialog(m_dEventDefs[eEvent].szDlgType);



		TArray<TAIEventHandler>& dHandlers = m_dEventHandlerArrays[eEvent];
		for (unsigned int i = 0; i < dHandlers.Length(); i++)
		{
			dHandlers[i].ExecuteIfValid(m_pAI);
		}
	}

	HandleEventSpecial(eEvent, pScriptData);
}










void TAIEvents::ApplyConfidenceEffects(const TAIEventDef& eventDef) // FUNCTION: SHH 0x105f6ec0 // FUNCTION: SHH360 0x825ca2c0
{






	const TArray<TEventConfidenceEffect>& dEffects = m_pAI->GetAttributes()->Get_EventConfidenceEffect().m_dConfidenceEffects;

	for (unsigned int i = 0; i < dEffects.Length(); i++)
	{
		const TEventConfidenceEffect& effect = dEffects[i];
		if (effect.m_eventName == eventDef.idsEventName)
			effect.Apply(m_pAI);
	}
}









void TAIEvents::AttachScript(int eEvent, const TIDString& scriptName) // FUNCTION: SHH 0x105f6f50 // FUNCTION: SHH360 0x825c9010
{
	ASSERTMSG(eEvent >= 0, "TAIEvents::AttachScript(): Invalid event.");
	if (eEvent < 15)
	{
		m_dEventDefs[eEvent].sScriptName = scriptName;
	}
}









void TAIEvents::HandleEventSpecial(int eEvent, void* pScriptData) // FUNCTION: SHH 0x105f7010 // FUNCTION: SHH360 0x825cad18
{
	IAIHint* pHint = GetDestinationHint();
	bool bClearHint = false;

	switch (eEvent)
	{
	case AIEVENT_FirstThreatDetected:
	case AIEVENT_NewThreatDetected:
		{
			if (pHint && pHint->CancelIfEnemyDetected())
				bClearHint = true;
		}
		break;

	case AIEVENT_FirstThreatSpotted:
	case AIEVENT_NewThreatSpotted:
		{
			if (pHint && pHint->CancelIfEnemySpotted())
				bClearHint = true;
		}
		break;

	case AIEVENT_SquadMemberDied:
		{
			if (pHint && pHint->CancelIfSquadMemberDies())
				bClearHint = true;
		}
		break;

	case AIEVENT_TookDamage:
		{
			if (pHint && pHint->CancelIfAttacked())
				bClearHint = true;
		}
		break;

	case AIEVENT_Suppressed:
		{
			if (pHint && pHint->CancelIfAttacked())
				bClearHint = true;
		}
		break;

	case AIEVENT_HeardEnemy:
		{
			if (pHint && pHint->CancelIfEnemyHeard())
				bClearHint = true;
		}
		break;

	case AIEVENT_HeardNoise:
		{
			TAIStimulusRecord* pStimRecord = (TAIStimulusRecord*)pScriptData;
			if (pStimRecord)
			{
				TEventParams_HearNoise params;
				params.m_location = pStimRecord->m_vStimulusPos;
				params.m_noiseMaker = TGO::GetObject(pStimRecord->m_hStimulusSource, false);
				params.m_eStimType = pStimRecord->m_eStimulusType;
				params.m_volume = 1.0f;
				m_pAI->m_pCharacter->Event_HearNoise(params);
			}
		}
		break;
	}
	if (bClearHint)
	{
		ClearHintTasks();
	}
}









void TAIEvents::TriggerScript(const TIDString& scriptName, void* pScriptData) // FUNCTION: SHH 0x105f7230 // FUNCTION: SHH360 0x825c90a0
{
	if (!scriptName.IsEmpty())
		m_pAI->m_pCharacter->ExecuteScript(scriptName, 0.0f, pScriptData);
}











void TAIEvents::TriggerObject(IObject* pObject) // FUNCTION: SHH 0x105f7290 // FUNCTION: SHH360 0x825c90e8
{
	if (pObject)
		m_pAI->m_pCharacter->SendTrigger(pObject, false);
}











void TAIEvents::TriggerDialog(char* dlgType) // FUNCTION: SHH 0x105f72d0 // FUNCTION: SHH360 0x825c9110
{
	if (dlgType)
		TAITools::OfferDialog(m_pAI, dlgType);
}











void TAIEvents::ClearHintTasks() // FUNCTION: SHH 0x105f7300 // FUNCTION: SHH360 0x825c9128
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(TASK_UseHint, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
}









IAIHint* TAIEvents::GetDestinationHint() // FUNCTION: SHH 0x105f73b0 // FUNCTION: SHH360 0x825ca3b8
{
	IAIHint* pHint = m_pAI->GetBrain()->Get_DestinationHint();
	return pHint;
}









IAIHint* TAIEvents::GetCurrentHint() // FUNCTION: SHH 0x105f73f0 // FUNCTION: SHH360 0x825c91a0
{
	return m_pAI->GetCurrentHint(false);
}

void TAIEvents::UpdateProperties() // FUNCTION: SHH 0x105f7410 // FUNCTION: SHH360 0x825caeb8
{


	for (unsigned int i = 0; i < 15; i++)
	{

		TArray<TAIEventHandler>& dHandlers = m_dEventHandlerArrays[i];

		for (unsigned int j = 0; j < dHandlers.Length(); j++)
			dHandlers.At(j).UpdateProperties();
	}
}











TAIEventHandler::TAIEventHandler() : m_bExecuteOnce(false), m_bExecuted(false) // FUNCTION: SHH 0x105f7490 // FUNCTION: SHH360 0x825caf80
{

}

void TAIEventHandler::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x105f7500 // FUNCTION: SHH360 0x825ce668
{
	pScriptDef->Prop_AddGrpList_("Conditions", m_dConditionProps, 0x100, 0, __FILE__, __LINE__)->SetHelpText("Conditions that must be TRUE for this trigger to fire.");
	pScriptDef->Prop_AddGrpList_("Triggers", m_dTriggers, 0x100, 0, __FILE__, __LINE__)->SetHelpText("Triggers to fire when all conditions are met.");
	pScriptDef->Prop_AddBool("Execute Only Once", m_bExecuteOnce, 0)->SetHelpText("If true, the event handlers will only execute once.");
}

void TAIEventHandler::UpdateProperties() // FUNCTION: SHH 0x105f75b0 // FUNCTION: SHH360 0x825ca3c8
{


	for (unsigned int i = 0; i < m_dTriggers.Length(); i++)
	{
		m_dTriggers.At(i).UpdateProperties();
	}
}

void TAIConditionProps::UpdateProps() // FUNCTION: SHH 0x105f9110 // FUNCTION: SHH360 0x825c9bf8
{
	if (GetData())
	{
		GetData()->UpdateProps();
	}
}

void TAIEventHandler::ExecuteIfValid(TAI* pAI) // FUNCTION: SHH 0x105f7610 // FUNCTION: SHH360 0x825ca488
{


	if (m_bExecuteOnce && m_bExecuted)
		return;



	TAIConditionMgr* pConditionMgr = TAIConditionMgr::GetInstance();
	ASSERT(pConditionMgr);

	for (unsigned int i = 0; i < m_dConditionProps.Length(); i++)
	{
		TAIConditionProps& conditionProps = m_dConditionProps[i];
		if (!pConditionMgr->EvaluateCondition(pAI, &conditionProps))
			return;
	}





	for (unsigned int i = 0; i < m_dTriggers.Length(); i++)
	{
		TAITriggerBase& trigger = m_dTriggers[i];
		ASSERT(trigger.GetData());
		if (trigger.GetData())
			trigger.GetData()->Execute(pAI);
	}

	m_bExecuted = true;
}
// FUNCTION: SHH 0x105f8a40 ??$Prop_AddGrpList__@UTAIEventHandler@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTAIEventHandler@@@@FG0H@Z // FUNCTION: SHH360 0x825cf000
// FUNCTION: SHH 0x105f8da0 ??$Prop_AddGrpList__@UTAIConditionProps@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTAIConditionProps@@@@FG0H@Z // FUNCTION: SHH360 0x825cda60
// FUNCTION: SHH 0x105f91a0 ??$Prop_AddGrpList__@UTAITriggerBase@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTAITriggerBase@@@@FG0H@Z // FUNCTION: SHH360 0x825cdc88
// FUNCTION: SHH 0x105f7ba0 ?GetInstance@TAIConditionMgr@@SAPAU1@XZ // FUNCTION: SHH360 0x825c8e80
// Compiler-generated in this object:
// FUNCTION: SHH 0x105f7b30 ??1TAIEventDef@@QAE@XZ // FUNCTION: SHH360 0x825c9ca0
// FUNCTION: SHH 0x105f83e0 ??_G?$TArray@UTAIEventHandler@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825cc638
// FUNCTION: SHH 0x105f8420 ??_E?$TArray@UTAITriggerBase@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825ca8e0
// FUNCTION: SHH 0x105f8460 ??_G?$TArray@UTAIConditionProps@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825ca930
// FUNCTION: SHH 0x105f9160 ??_GTAIConditionProps@@UAEPAXI@Z // FUNCTION: SHH360 0x825c99c0
// FUNCTION: SHH 0x105f9530 ??_GTAITriggerBase@@UAEPAXI@Z // FUNCTION: SHH360 0x825c9938
// FUNCTION: SHH 0x105f9570 ??1?$TProperty_GroupList@UTAIEventHandler@@@@UAE@XZ // FUNCTION: SHH360 0x825cc688
template TProperty_GroupList<TAIEventHandler>::~TProperty_GroupList();
// FUNCTION: SHH 0x105f9590 ??1TAIEventHandler@@QAE@XZ // FUNCTION: SHH360 0x825ca980
// FUNCTION: SHH 0x105f9600 ??1?$TProperty_GroupList@UTAIConditionProps@@@@UAE@XZ // FUNCTION: SHH360 0x825cc6e0
template TProperty_GroupList<TAIConditionProps>::~TProperty_GroupList();
// FUNCTION: SHH 0x105f9620 ??1?$TProperty_GroupList@UTAITriggerBase@@@@UAE@XZ // FUNCTION: SHH360 0x825cc738
template TProperty_GroupList<TAITriggerBase>::~TProperty_GroupList();
// FUNCTION: SHH 0x105fb810 ??_G?$TProperty_GroupList@UTAIEventHandler@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825cd250
// FUNCTION: SHH 0x105fb850 ??4TAIEventHandler@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x825ce6f8
// FUNCTION: SHH 0x105fb8b0 ??_G?$TProperty_GroupList@UTAIConditionProps@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825cd2d0
// FUNCTION: SHH 0x105fb8f0 ??_G?$TProperty_GroupList@UTAITriggerBase@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825cd350
// FUNCTION: SHH 0x105fb930 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x825cc1f8
// FUNCTION: SHH 0x105fb970 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x825cc278
// FUNCTION: SHH 0x105fb9b0 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x825cc2f8
// FUNCTION: SHH 0x105fc920 ??0TAIEventHandler@@QAE@ABU0@@Z // FUNCTION: SHH360 0x825ce758

// FUNCTION: SHH 0x105f7ca0 ??0?$TArray@UTAIEventHandler@@@@QAE@XZ // FUNCTION: SHH360 0x825c91f8
template TArray<TAIEventHandler>::TArray();
// FUNCTION: SHH 0x105f7d20 ??1?$TArray@UTAIEventHandler@@@@UAE@XZ // FUNCTION: SHH360 0x825cc4f8
template TArray<TAIEventHandler>::~TArray();
// FUNCTION: SHH 0x105f7e20 ?OnHeapSwitch@?$TArray@UTAIEventHandler@@@@UAEXXZ // FUNCTION: SHH360 0x825c9250
template void TArray<TAIEventHandler>::OnHeapSwitch();
// FUNCTION: SHH 0x105f7e60 ?OnHeapReset@?$TArray@UTAIEventHandler@@@@UAEXXZ // FUNCTION: SHH360 0x825cc5a0
template void TArray<TAIEventHandler>::OnHeapReset();
// FUNCTION: SHH 0x105f7f30 ??0?$TArray@UTAITriggerBase@@@@QAE@XZ // FUNCTION: SHH360 0x825c9278
template TArray<TAITriggerBase>::TArray();
// FUNCTION: SHH 0x105f7fb0 ??1?$TArray@UTAITriggerBase@@@@UAE@XZ // FUNCTION: SHH360 0x825ca660
template TArray<TAITriggerBase>::~TArray();
// FUNCTION: SHH 0x105f80e0 ?OnHeapSwitch@?$TArray@UTAITriggerBase@@@@UAEXXZ // FUNCTION: SHH360 0x825c92d0
template void TArray<TAITriggerBase>::OnHeapSwitch();
// FUNCTION: SHH 0x105f8120 ?OnHeapReset@?$TArray@UTAITriggerBase@@@@UAEXXZ // FUNCTION: SHH360 0x825ca708
template void TArray<TAITriggerBase>::OnHeapReset();
// FUNCTION: SHH 0x105f8220 ??0?$TArray@UTAIConditionProps@@@@QAE@XZ // FUNCTION: SHH360 0x825c92f8
template TArray<TAIConditionProps>::TArray();
// FUNCTION: SHH 0x105f82a0 ?OnHeapSwitch@?$TArray@UTAIConditionProps@@@@UAEXXZ // FUNCTION: SHH360 0x825c9350
template void TArray<TAIConditionProps>::OnHeapSwitch();
// FUNCTION: SHH 0x105f82e0 ?OnHeapReset@?$TArray@UTAIConditionProps@@@@UAEXXZ // FUNCTION: SHH360 0x825ca848
template void TArray<TAIConditionProps>::OnHeapReset();
// FUNCTION: SHH 0x105f84a0 ??1?$TArray@UTAIConditionProps@@@@UAE@XZ // FUNCTION: SHH360 0x825ca7a0
template TArray<TAIConditionProps>::~TArray();
// FUNCTION: SHH 0x105f85d0 ?At@?$TArray@UTEventConfidenceEffect@@@@QBEABUTEventConfidenceEffect@@H@Z // FUNCTION: SHH360 0x825c9378
template TEventConfidenceEffect const& TArray<TEventConfidenceEffect>::At(int)const ;
// FUNCTION: SHH 0x105f86c0 ?At@?$TArray@UTAIEventHandler@@@@QAEAAUTAIEventHandler@@H@Z // FUNCTION: SHH360 0x825c9428
template TAIEventHandler& TArray<TAIEventHandler>::At(int);
// FUNCTION: SHH 0x105f87b0 ??$Destroy@PAUTAIEventHandler@@@opt@@YAXPAUTAIEventHandler@@0@Z // FUNCTION: SHH360 0x825cb3f0
template void opt::Destroy<TAIEventHandler*>(TAIEventHandler*, TAIEventHandler*);
// FUNCTION: SHH 0x105f8860 ?At@?$TArray@UTAITriggerBase@@@@QAEAAUTAITriggerBase@@H@Z // FUNCTION: SHH360 0x825c94e0
template TAITriggerBase& TArray<TAITriggerBase>::At(int);
// FUNCTION: SHH 0x105f8950 ?At@?$TArray@UTAIConditionProps@@@@QAEAAUTAIConditionProps@@H@Z // FUNCTION: SHH360 0x825c9598
template TAIConditionProps& TArray<TAIConditionProps>::At(int);
// FUNCTION: SHH 0x105f9640 ?GetTypeInfo@?$TProperty_GroupList@UTAIEventHandler@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x825cc978
template TTypeInfoPrim TProperty_GroupList<TAIEventHandler>::GetTypeInfo()const ;
// FUNCTION: SHH 0x105f9670 ?IsTypeOf@?$TProperty_GroupList@UTAIEventHandler@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x825cc9b0
template bool TProperty_GroupList<TAIEventHandler>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x105f96f0 ?GetParentTypeInfo@?$TProperty_GroupList@UTAIEventHandler@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x825cc940
template TTypeInfoPrim TProperty_GroupList<TAIEventHandler>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x105f9720 ?GetTypeName@?$TProperty_GroupList@UTAIEventHandler@@@@UAEPBDXZ // FUNCTION: SHH360 0x825cc7d0
template char const* TProperty_GroupList<TAIEventHandler>::GetTypeName();
// FUNCTION: SHH 0x105f9740 ?NewProperty@?$TProperty_GroupList@UTAIEventHandler@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x825cca40
template TProperty* TProperty_GroupList<TAIEventHandler>::NewProperty()const ;
// FUNCTION: SHH 0x105f9820 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTAIEventHandler@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x825cc7e0
template void* TProperty_GroupList<TAIEventHandler>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x105f9850 ?GetValue@?$TProperty_GroupList@UTAIEventHandler@@@@UBEPAUTAIEventHandler@@QAXF@Z // FUNCTION: SHH360 0x825cc7f0
template TAIEventHandler* TProperty_GroupList<TAIEventHandler>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x105f98f0 ?SetValue@?$TProperty_GroupList@UTAIEventHandler@@@@UAEXPAXABQAUTAIEventHandler@@F@Z // FUNCTION: SHH360 0x825ce928
template void TProperty_GroupList<TAIEventHandler>::SetValue(void*, TAIEventHandler* const&, short);
// FUNCTION: SHH 0x105f9a20 ?SerializeList@?$TProperty_GroupList@UTAIEventHandler@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x825cf220
template void TProperty_GroupList<TAIEventHandler>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x105f9b90 ?SerializeItem@?$TProperty_GroupList@UTAIEventHandler@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x825cc888
template void TProperty_GroupList<TAIEventHandler>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105f9bf0 ?ConstrainItem@?$TProperty_GroupList@UTAIEventHandler@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x825cc8f8
template void TProperty_GroupList<TAIEventHandler>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x105f9c30 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x825cdec0
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::NewProperty()const ;
// FUNCTION: SHH 0x105f9ce0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x825cf320
template int TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x105f9de0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x825ceae8
template void TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x105f9e20 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x825cb568
template int TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x105f9e60 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x825cb598
template void TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x105f9ec0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x825cb5f8
template void TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105f9f40 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x825cb630
template void TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::Constrain(void*, short);
// FUNCTION: SHH 0x105f9ff0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTAIEventHandler@@@@QAX@Z // FUNCTION: SHH360 0x825cb6d0
template TArray<TAIEventHandler>& TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::GetList(void* const)const ;
// FUNCTION: SHH 0x105fa050 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTAIEventHandler@@QAXF@Z // FUNCTION: SHH360 0x825cb750
template TAIEventHandler& TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x105fa110 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x825cb878
template bool TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x105fa190 ?GetTypeInfo@?$TProperty_GroupList@UTAIConditionProps@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x825ccd38
template TTypeInfoPrim TProperty_GroupList<TAIConditionProps>::GetTypeInfo()const ;
// FUNCTION: SHH 0x105fa1c0 ?IsTypeOf@?$TProperty_GroupList@UTAIConditionProps@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x825ccd70
template bool TProperty_GroupList<TAIConditionProps>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x105fa240 ?GetParentTypeInfo@?$TProperty_GroupList@UTAIConditionProps@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x825ccc60
template TTypeInfoPrim TProperty_GroupList<TAIConditionProps>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x105fa270 ?GetTypeName@?$TProperty_GroupList@UTAIConditionProps@@@@UAEPBDXZ // FUNCTION: SHH360 0x825ccaf0
template char const* TProperty_GroupList<TAIConditionProps>::GetTypeName();
// FUNCTION: SHH 0x105fa290 ?NewProperty@?$TProperty_GroupList@UTAIConditionProps@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x825cce00
template TProperty* TProperty_GroupList<TAIConditionProps>::NewProperty()const ;
// FUNCTION: SHH 0x105fa370 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTAIConditionProps@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x825ccb00
template void* TProperty_GroupList<TAIConditionProps>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x105fa3a0 ?GetValue@?$TProperty_GroupList@UTAIConditionProps@@@@UBEPAUTAIConditionProps@@QAXF@Z // FUNCTION: SHH360 0x825ccb10
template TAIConditionProps* TProperty_GroupList<TAIConditionProps>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x105fa440 ?SetValue@?$TProperty_GroupList@UTAIConditionProps@@@@UAEXPAXABQAUTAIConditionProps@@F@Z // FUNCTION: SHH360 0x825ccc98
template void TProperty_GroupList<TAIConditionProps>::SetValue(void*, TAIConditionProps* const&, short);
// FUNCTION: SHH 0x105fa570 ?SerializeList@?$TProperty_GroupList@UTAIConditionProps@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x825cdf38
template void TProperty_GroupList<TAIConditionProps>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x105fa6c0 ?SerializeItem@?$TProperty_GroupList@UTAIConditionProps@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x825ccba8
template void TProperty_GroupList<TAIConditionProps>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105fa720 ?ConstrainItem@?$TProperty_GroupList@UTAIConditionProps@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x825ccc18
template void TProperty_GroupList<TAIConditionProps>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x105fa760 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x825ce038
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::NewProperty()const ;
// FUNCTION: SHH 0x105fa810 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x825ce0b0
template int TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x105fa8f0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x825cbd28
template void TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x105fa930 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x825cb968
template int TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x105fa970 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x825cb998
template void TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x105fa9d0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x825cb9f8
template void TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105faa50 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x825cba30
template void TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::Constrain(void*, short);
// FUNCTION: SHH 0x105fab00 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTAIConditionProps@@@@QAX@Z // FUNCTION: SHH360 0x825cbad0
template TArray<TAIConditionProps>& TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::GetList(void* const)const ;
// FUNCTION: SHH 0x105fab60 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTAIConditionProps@@QAXF@Z // FUNCTION: SHH360 0x825cbb50
template TAIConditionProps& TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x105fac20 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x825cbc78
template bool TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x105faca0 ?GetTypeInfo@?$TProperty_GroupList@UTAITriggerBase@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x825cd118
template TTypeInfoPrim TProperty_GroupList<TAITriggerBase>::GetTypeInfo()const ;
// FUNCTION: SHH 0x105facd0 ?IsTypeOf@?$TProperty_GroupList@UTAITriggerBase@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x825cd150
template bool TProperty_GroupList<TAITriggerBase>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x105fad50 ?GetParentTypeInfo@?$TProperty_GroupList@UTAITriggerBase@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x825cd020
template TTypeInfoPrim TProperty_GroupList<TAITriggerBase>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x105fad80 ?GetTypeName@?$TProperty_GroupList@UTAITriggerBase@@@@UAEPBDXZ // FUNCTION: SHH360 0x825cceb0
template char const* TProperty_GroupList<TAITriggerBase>::GetTypeName();
// FUNCTION: SHH 0x105fada0 ?NewProperty@?$TProperty_GroupList@UTAITriggerBase@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x825cd1e0
template TProperty* TProperty_GroupList<TAITriggerBase>::NewProperty()const ;
// FUNCTION: SHH 0x105fae80 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTAITriggerBase@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x825ccec0
template void* TProperty_GroupList<TAITriggerBase>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x105faeb0 ?GetValue@?$TProperty_GroupList@UTAITriggerBase@@@@UBEPAUTAITriggerBase@@QAXF@Z // FUNCTION: SHH360 0x825cced0
template TAITriggerBase* TProperty_GroupList<TAITriggerBase>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x105faf50 ?SetValue@?$TProperty_GroupList@UTAITriggerBase@@@@UAEXPAXABQAUTAITriggerBase@@F@Z // FUNCTION: SHH360 0x825cd058
template void TProperty_GroupList<TAITriggerBase>::SetValue(void*, TAITriggerBase* const&, short);
// FUNCTION: SHH 0x105fb0c0 ?SerializeList@?$TProperty_GroupList@UTAITriggerBase@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x825ce138
template void TProperty_GroupList<TAITriggerBase>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x105fb220 ?SerializeItem@?$TProperty_GroupList@UTAITriggerBase@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x825ccf68
template void TProperty_GroupList<TAITriggerBase>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105fb280 ?ConstrainItem@?$TProperty_GroupList@UTAITriggerBase@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x825ccfd8
template void TProperty_GroupList<TAITriggerBase>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x105fb2c0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x825ce248
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::NewProperty()const ;
// FUNCTION: SHH 0x105fb370 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x825ce2c0
template int TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x105fb460 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x825cc190
template void TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x105fb4a0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x825cbdd0
template int TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x105fb4e0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x825cbe00
template void TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x105fb540 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x825cbe60
template void TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105fb5c0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x825cbe98
template void TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::Constrain(void*, short);
// FUNCTION: SHH 0x105fb670 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTAITriggerBase@@@@QAX@Z // FUNCTION: SHH360 0x825cbf38
template TArray<TAITriggerBase>& TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::GetList(void* const)const ;
// FUNCTION: SHH 0x105fb6d0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTAITriggerBase@@QAXF@Z // FUNCTION: SHH360 0x825cbfb8
template TAITriggerBase& TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x105fb790 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x825cc0e0
template bool TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x105fb9f0 ?SetLength@?$TArray@UTAIEventHandler@@@@QAEXHABUTAIEventHandler@@@Z // FUNCTION: SHH360 0x825cee58
template void TArray<TAIEventHandler>::SetLength(int, TAIEventHandler const&);
// FUNCTION: SHH 0x105fbb30 ?Add@?$TArray@UTAIEventHandler@@@@QAEHABUTAIEventHandler@@@Z // FUNCTION: SHH360 0x825cef18
template int TArray<TAIEventHandler>::Add(TAIEventHandler const&);
// FUNCTION: SHH 0x105fbd70 ?Remove@?$TArray@UTAIEventHandler@@@@QAE_NH@Z // FUNCTION: SHH360 0x825ce9d0
template bool TArray<TAIEventHandler>::Remove(int);
// FUNCTION: SHH 0x105fbde0 ??4?$TArray@UTAITriggerBase@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x825ce448
template TArray<TAITriggerBase>& TArray<TAITriggerBase>::operator=(TArray<TAITriggerBase> const&);
// FUNCTION: SHH 0x105fbec0 ?SetLength@?$TArray@UTAITriggerBase@@@@QAEXHABUTAITriggerBase@@@Z // FUNCTION: SHH360 0x825cd490
template void TArray<TAITriggerBase>::SetLength(int, TAITriggerBase const&);
// FUNCTION: SHH 0x105fc030 ?Add@?$TArray@UTAITriggerBase@@@@QAEHABUTAITriggerBase@@@Z // FUNCTION: SHH360 0x825cd590
template int TArray<TAITriggerBase>::Add(TAITriggerBase const&);
// FUNCTION: SHH 0x105fc2c0 ?Remove@?$TArray@UTAITriggerBase@@@@QAE_NH@Z // FUNCTION: SHH360 0x825ca9b8
template bool TArray<TAITriggerBase>::Remove(int);
// FUNCTION: SHH 0x105fc330 ??4?$TArray@UTAIConditionProps@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x825ce4e8
template TArray<TAIConditionProps>& TArray<TAIConditionProps>::operator=(TArray<TAIConditionProps> const&);
// FUNCTION: SHH 0x105fc410 ?SetLength@?$TArray@UTAIConditionProps@@@@QAEXHABUTAIConditionProps@@@Z // FUNCTION: SHH360 0x825cd6f0
template void TArray<TAIConditionProps>::SetLength(int, TAIConditionProps const&);
// FUNCTION: SHH 0x105fc550 ?Add@?$TArray@UTAIConditionProps@@@@QAEHABUTAIConditionProps@@@Z // FUNCTION: SHH360 0x825cd7d8
template int TArray<TAIConditionProps>::Add(TAIConditionProps const&);
// FUNCTION: SHH 0x105fc760 ?Remove@?$TArray@UTAIConditionProps@@@@QAE_NH@Z // FUNCTION: SHH360 0x825caa20
template bool TArray<TAIConditionProps>::Remove(int);
// FUNCTION: SHH 0x105fc7d0 ??$rtti_cast@U?$TProperty_GroupList@UTAIEventHandler@@@@@@YAPAU?$TProperty_GroupList@UTAIEventHandler@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x825cb808
template TProperty_GroupList<TAIEventHandler>* rtti_cast<TProperty_GroupList<TAIEventHandler> >(TRTTI*);
// FUNCTION: SHH 0x105fc840 ??$rtti_cast@U?$TProperty_GroupList@UTAIConditionProps@@@@@@YAPAU?$TProperty_GroupList@UTAIConditionProps@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x825cbc08
template TProperty_GroupList<TAIConditionProps>* rtti_cast<TProperty_GroupList<TAIConditionProps> >(TRTTI*);
// FUNCTION: SHH 0x105fc8b0 ??$rtti_cast@U?$TProperty_GroupList@UTAITriggerBase@@@@@@YAPAU?$TProperty_GroupList@UTAITriggerBase@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x825cc070
template TProperty_GroupList<TAITriggerBase>* rtti_cast<TProperty_GroupList<TAITriggerBase> >(TRTTI*);
// FUNCTION: SHH 0x105fc9d0 ?Erase@?$TArray@UTAIEventHandler@@@@QAEXPAUTAIEventHandler@@0@Z // FUNCTION: SHH360 0x825ce810
template void TArray<TAIEventHandler>::Erase(TAIEventHandler*, TAIEventHandler*);
// FUNCTION: SHH 0x105fcac0 ?Expand@?$TArray@UTAIEventHandler@@@@AAEXH@Z // FUNCTION: SHH360 0x825cedb0
template void TArray<TAIEventHandler>::Expand(int);
// FUNCTION: SHH 0x105fcb60 ?MoveToNewBuffer@?$TArray@UTAIEventHandler@@@@AAEXXZ // FUNCTION: SHH360 0x825cebd0
template void TArray<TAIEventHandler>::MoveToNewBuffer();
// FUNCTION: SHH 0x105fcbe0 ??0?$TArray@UTAITriggerBase@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x825ce588
template TArray<TAITriggerBase>::TArray(TArray<TAITriggerBase> const&);
// FUNCTION: SHH 0x105fccb0 ?Reset@?$TArray@UTAITriggerBase@@@@QAEXXZ // FUNCTION: SHH360 0x825c9d58
template void TArray<TAITriggerBase>::Reset();
// FUNCTION: SHH 0x105fcda0 ?Add@?$TArray@UTAITriggerBase@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x825ce358
template void TArray<TAITriggerBase>::Add(TArray<TAITriggerBase> const&);
// FUNCTION: SHH 0x105fce30 ?Erase@?$TArray@UTAITriggerBase@@@@QAEXPAUTAITriggerBase@@0@Z // FUNCTION: SHH360 0x825c9df0
template void TArray<TAITriggerBase>::Erase(TAITriggerBase*, TAITriggerBase*);
// FUNCTION: SHH 0x105fcfa0 ?Expand@?$TArray@UTAITriggerBase@@@@AAEXH@Z // FUNCTION: SHH360 0x825cc378
template void TArray<TAITriggerBase>::Expand(int);
// FUNCTION: SHH 0x105fd040 ?MoveToNewBuffer@?$TArray@UTAITriggerBase@@@@AAEXXZ // FUNCTION: SHH360 0x825cb070
template void TArray<TAITriggerBase>::MoveToNewBuffer();
// FUNCTION: SHH 0x105fd100 ??0?$TArray@UTAIConditionProps@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x825ce5f8
template TArray<TAIConditionProps>::TArray(TArray<TAIConditionProps> const&);
// FUNCTION: SHH 0x105fd1d0 ?Reset@?$TArray@UTAIConditionProps@@@@QAEXXZ // FUNCTION: SHH360 0x825c9f18
template void TArray<TAIConditionProps>::Reset();
// FUNCTION: SHH 0x105fd2c0 ?Add@?$TArray@UTAIConditionProps@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x825ce3c8
template void TArray<TAIConditionProps>::Add(TArray<TAIConditionProps> const&);
// FUNCTION: SHH 0x105fd350 ?Erase@?$TArray@UTAIConditionProps@@@@QAEXPAUTAIConditionProps@@0@Z // FUNCTION: SHH360 0x825c9fb0
template void TArray<TAIConditionProps>::Erase(TAIConditionProps*, TAIConditionProps*);
// FUNCTION: SHH 0x105fd490 ?Expand@?$TArray@UTAIConditionProps@@@@AAEXH@Z // FUNCTION: SHH360 0x825cc420
template void TArray<TAIConditionProps>::Expand(int);
// FUNCTION: SHH 0x105fd530 ?MoveToNewBuffer@?$TArray@UTAIConditionProps@@@@AAEXXZ // FUNCTION: SHH360 0x825cb110
template void TArray<TAIConditionProps>::MoveToNewBuffer();
// FUNCTION: SHH 0x105fd5b0 ?SetAllocLength@?$TArray@UTAIEventHandler@@@@QAEXH@Z // FUNCTION: SHH360 0x825cec70
template void TArray<TAIEventHandler>::SetAllocLength(int);
// FUNCTION: SHH 0x105fd720 ?Allocate@?$TArray@UTAIEventHandler@@@@CAPAUTAIEventHandler@@H@Z // FUNCTION: SHH360 0x825c9a98
template TAIEventHandler* TArray<TAIEventHandler>::Allocate(int);
// FUNCTION: SHH 0x105fd830 ?SetAllocLength@?$TArray@UTAITriggerBase@@@@QAEXH@Z // FUNCTION: SHH360 0x825cb1b0
template void TArray<TAITriggerBase>::SetAllocLength(int);
// FUNCTION: SHH 0x105fd9d0 ?Allocate@?$TArray@UTAITriggerBase@@@@CAPAUTAITriggerBase@@H@Z // FUNCTION: SHH360 0x825c9ac8
template TAITriggerBase* TArray<TAITriggerBase>::Allocate(int);
// FUNCTION: SHH 0x105fda20 ??$Add@PBUTAITriggerBase@@@?$TArray@UTAITriggerBase@@@@QAEXPBUTAITriggerBase@@0@Z // FUNCTION: SHH360 0x825cd8f8
template void TArray<TAITriggerBase>::Add<TAITriggerBase const*>(TAITriggerBase const*, TAITriggerBase const*);
// FUNCTION: SHH 0x105fda60 ?SetAllocLength@?$TArray@UTAIConditionProps@@@@QAEXH@Z // FUNCTION: SHH360 0x825cb2d0
template void TArray<TAIConditionProps>::SetAllocLength(int);
// FUNCTION: SHH 0x105fdbc0 ?Allocate@?$TArray@UTAIConditionProps@@@@CAPAUTAIConditionProps@@H@Z // FUNCTION: SHH360 0x825c9af8
template TAIConditionProps* TArray<TAIConditionProps>::Allocate(int);
// FUNCTION: SHH 0x105fdc10 ??$Add@PBUTAIConditionProps@@@?$TArray@UTAIConditionProps@@@@QAEXPBUTAIConditionProps@@0@Z // FUNCTION: SHH360 0x825cd938
template void TArray<TAIConditionProps>::Add<TAIConditionProps const*>(TAIConditionProps const*, TAIConditionProps const*);

// FUNCTION: SHH 0x105fd770 ??$UninitializedCopy@PAUTAIEventHandler@@PAU1@@opt@@YAXPAUTAIEventHandler@@00@Z // FUNCTION: SHH360 0x825ceb50
// FUNCTION: SHH 0x105fdc50 ??$UninitializedCopy@PAUTAIConditionProps@@PAU1@@opt@@YAXPAUTAIConditionProps@@00@Z // FUNCTION: SHH360 0x825cab18
// FUNCTION: SHH 0x105fdd00 ??$Move@PAUTAITriggerBase@@PAU1@@opt@@YAXPAUTAITriggerBase@@00@Z // FUNCTION: SHH360 0x825cab48
// FUNCTION: SHH 0x105fdd80 ??$Move@PAUTAIConditionProps@@PAU1@@opt@@YAXPAUTAIConditionProps@@00@Z // FUNCTION: SHH360 0x825cab78
// FUNCTION: SHH 0x105fde40 ??$MoveOpt@PAUTAIEventHandler@@PAU1@@detail@opt@@YAXPAUTAIEventHandler@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x825cea88
// FUNCTION: SHH 0x105fdf30 ??$placement_new@UTAITriggerBase@@U1@@@YAPAUTAITriggerBase@@PAXABU0@@Z // FUNCTION: SHH360 0x825c9b28

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x825c8e78 ?Get_EventConfidenceEffect@TAIAttributes@@QAAABUTEventConfidenceEffectList@@XZ
// FUNCTION: SHH360 0x825c8f10 ?CancelIfAttacked@IAIHint@@QBA_NXZ
// FUNCTION: SHH360 0x825c8f28 ?CancelIfEnemySpotted@IAIHint@@QBA_NXZ
// FUNCTION: SHH360 0x825c8f40 ?CancelIfEnemyDetected@IAIHint@@QBA_NXZ
// FUNCTION: SHH360 0x825c8f58 ?CancelIfSquadMemberDies@IAIHint@@QBA_NXZ
// FUNCTION: SHH360 0x825c8f70 ?CancelIfEnemyHeard@IAIHint@@QBA_NXZ
// FUNCTION: SHH360 0x825c91b0 ??0?$TControllerInterface@IUTAIConditionControllerBase@@@@QAA@XZ
// FUNCTION: SHH360 0x825c91c8 ??1?$TControllerInterface@IUTAIConditionControllerBase@@@@QAA@XZ
// FUNCTION: SHH360 0x825c91d0 ??0?$TControllerInterface@IUTAITriggerBase@@@@QAA@XZ
// FUNCTION: SHH360 0x825c91e8 ??1?$TControllerInterface@IUTAITriggerBase@@@@QAA@XZ
// FUNCTION: SHH360 0x825c91f0 ?GetData@?$TControllerInterface@IUTAITriggerBase@@@@QAAPAUTAITriggerBase@@XZ
// FUNCTION: SHH360 0x825c9270 ?Length@?$TArray@UTAIEventHandler@@@@QBAHXZ
// FUNCTION: SHH360 0x825c92f0 ?Length@?$TArray@UTAITriggerBase@@@@QBAHXZ
// FUNCTION: SHH360 0x825c9370 ?Length@?$TArray@UTAIConditionProps@@@@QBAHXZ
// FUNCTION: SHH360 0x825c9400 ?Begin@?$TArray@UTAIEventHandler@@@@QAAPAUTAIEventHandler@@XZ
// FUNCTION: SHH360 0x825c9408 ?End@?$TArray@UTAIEventHandler@@@@QAAPAUTAIEventHandler@@XZ
// FUNCTION: SHH360 0x825c94b8 ?Begin@?$TArray@UTAITriggerBase@@@@QAAPAUTAITriggerBase@@XZ
// FUNCTION: SHH360 0x825c94c0 ?End@?$TArray@UTAITriggerBase@@@@QAAPAUTAITriggerBase@@XZ
// FUNCTION: SHH360 0x825c9570 ?Begin@?$TArray@UTAIConditionProps@@@@QAAPAUTAIConditionProps@@XZ
// FUNCTION: SHH360 0x825c9578 ?End@?$TArray@UTAIConditionProps@@@@QAAPAUTAIConditionProps@@XZ
// FUNCTION: SHH360 0x825c9628 ??4TAIConditionProps@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825c9650 ??4TAITriggerBase@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825c97a0 ??$DestroyOpt@PAUTAITriggerBase@@@detail@opt@@YAXPAUTAITriggerBase@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c9888 ??$DestroyOpt@PAUTAIConditionProps@@@detail@opt@@YAXPAUTAIConditionProps@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c98e8 ??0TAITriggerBase@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x825c9988 ??0TAIConditionProps@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x825c9a10 ?GetData@?$TControllerInterface@IUTAIConditionControllerBase@@@@QAAPAUTAIConditionControllerBase@@XZ
// FUNCTION: SHH360 0x825c9a18 ?IsPtrType@?$type_utils@UTAIEventHandler@@@@SA_NXZ
// FUNCTION: SHH360 0x825c9a20 ?IsInGlobalHeap@?$type_utils@UTAIEventHandler@@@@SA_NABUTAIEventHandler@@@Z
// FUNCTION: SHH360 0x825c9a28 ?IsPtrType@?$type_utils@UTAITriggerBase@@@@SA_NXZ
// FUNCTION: SHH360 0x825c9a30 ?IsInGlobalHeap@?$type_utils@UTAITriggerBase@@@@SA_NABUTAITriggerBase@@@Z
// FUNCTION: SHH360 0x825c9a38 ?IsPtrType@?$type_utils@UTAIConditionProps@@@@SA_NXZ
// FUNCTION: SHH360 0x825c9a40 ?IsInGlobalHeap@?$type_utils@UTAIConditionProps@@@@SA_NABUTAIConditionProps@@@Z
// FUNCTION: SHH360 0x825c9a48 ?Begin@?$TArray@UTAITriggerBase@@@@QBAPBUTAITriggerBase@@XZ
// FUNCTION: SHH360 0x825c9a50 ?End@?$TArray@UTAITriggerBase@@@@QBAPBUTAITriggerBase@@XZ
// FUNCTION: SHH360 0x825c9a70 ?Begin@?$TArray@UTAIConditionProps@@@@QBAPBUTAIConditionProps@@XZ
// FUNCTION: SHH360 0x825c9a78 ?End@?$TArray@UTAIConditionProps@@@@QBAPBUTAIConditionProps@@XZ
// FUNCTION: SHH360 0x825c9b88 ??$placement_new@UTAIConditionProps@@U1@@@YAPAUTAIConditionProps@@PAXABU0@@Z
// FUNCTION: SHH360 0x825c9bd0 ??0TAIConditionProps@@QAA@XZ
// FUNCTION: SHH360 0x825c9cd8 ??A?$TArray@UTEventConfidenceEffect@@@@QBAABUTEventConfidenceEffect@@H@Z
// FUNCTION: SHH360 0x825c9ce0 ??A?$TArray@UTAIEventHandler@@@@QAAAAUTAIEventHandler@@H@Z
// FUNCTION: SHH360 0x825c9ce8 ??A?$TArray@UTAITriggerBase@@@@QAAAAUTAITriggerBase@@H@Z
// FUNCTION: SHH360 0x825c9cf0 ??A?$TArray@UTAIConditionProps@@@@QAAAAUTAIConditionProps@@H@Z
// FUNCTION: SHH360 0x825c9cf8 ??$Destroy@PAUTAITriggerBase@@@opt@@YAXPAUTAITriggerBase@@0@Z
// FUNCTION: SHH360 0x825c9d28 ??$Destroy@PAUTAIConditionProps@@@opt@@YAXPAUTAIConditionProps@@0@Z
// FUNCTION: SHH360 0x825ca0c8 ??$UninitializedCopyOpt@PAUTAITriggerBase@@PAU1@@detail@opt@@YAXPAUTAITriggerBase@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825ca138 ??$UninitializedCopyOpt@PAUTAIConditionProps@@PAU1@@detail@opt@@YAXPAUTAIConditionProps@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825ca190 ??$MoveOpt@PAUTAITriggerBase@@PAU1@@detail@opt@@YAXPAUTAITriggerBase@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825ca230 ??$MoveOpt@PAUTAIConditionProps@@PAU1@@detail@opt@@YAXPAUTAIConditionProps@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825caa88 ??_GTAIEventHandler@@QAAPAXI@Z
// FUNCTION: SHH360 0x825caae8 ??$UninitializedCopy@PAUTAITriggerBase@@PAU1@@opt@@YAXPAUTAITriggerBase@@00@Z
// FUNCTION: SHH360 0x825cb018 ??$DestroyOpt@PAUTAIEventHandler@@@detail@opt@@YAXPAUTAIEventHandler@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825cb420 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x825cb478 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x825cb4d0 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x825cb528 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x825cb740 ?GetRTTIName@?$TProperty_GroupList@UTAIEventHandler@@@@SAPBDXZ
// FUNCTION: SHH360 0x825cb7d0 ?GetRTTI@?$TProperty_GroupList@UTAIEventHandler@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x825cb928 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x825cbb40 ?GetRTTIName@?$TProperty_GroupList@UTAIConditionProps@@@@SAPBDXZ
// FUNCTION: SHH360 0x825cbbd0 ?GetRTTI@?$TProperty_GroupList@UTAIConditionProps@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x825cbd90 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x825cbfa8 ?GetRTTIName@?$TProperty_GroupList@UTAITriggerBase@@@@SAPBDXZ
// FUNCTION: SHH360 0x825cc038 ?GetRTTI@?$TProperty_GroupList@UTAITriggerBase@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x825cc4c8 ?Reserve@?$TArray@UTAITriggerBase@@@@QAAXH@Z
// FUNCTION: SHH360 0x825cc4e0 ?Reserve@?$TArray@UTAIConditionProps@@@@QAAXH@Z
// FUNCTION: SHH360 0x825cc790 ??0?$TProperty_GroupList@UTAIEventHandler@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x825ccab0 ??0?$TProperty_GroupList@UTAIConditionProps@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x825cce70 ??0?$TProperty_GroupList@UTAITriggerBase@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x825cd3d0 ??0?$TProperty_GroupList@UTAIEventHandler@@@@QAA@XZ
// FUNCTION: SHH360 0x825cd410 ??0?$TProperty_GroupList@UTAIConditionProps@@@@QAA@XZ
// FUNCTION: SHH360 0x825cd450 ??0?$TProperty_GroupList@UTAITriggerBase@@@@QAA@XZ
// FUNCTION: SHH360 0x825ce438 ??$Prop_AddGrpList_@UTAIConditionProps@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTAIConditionProps@@@@FG0H@Z
// FUNCTION: SHH360 0x825ce440 ??$Prop_AddGrpList_@UTAITriggerBase@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTAITriggerBase@@@@FG0H@Z
// FUNCTION: SHH360 0x825ce910 ??$placement_new@UTAIEventHandler@@U1@@@YAPAUTAIEventHandler@@PAXABU0@@Z
// FUNCTION: SHH360 0x825cea38 ??$UninitializedCopyOpt@PAUTAIEventHandler@@PAU1@@detail@opt@@YAXPAUTAIEventHandler@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825ceba0 ??$Move@PAUTAIEventHandler@@PAU1@@opt@@YAXPAUTAIEventHandler@@00@Z
// FUNCTION: SHH360 0x825cf3a8 ??$Prop_AddGrpList_@UTAIEventHandler@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTAIEventHandler@@@@FG0H@Z
