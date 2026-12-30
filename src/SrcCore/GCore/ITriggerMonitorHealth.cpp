#include "ITriggerMonitorHealth.h"
#include "ICharacter.h"
#include "InstanceManager.h"
#include "StdSimple.h"
#include "TInstRenderData.h"
#include "StdMem_Track.h"
#include "StdDynArray.hpp"














INSTANCE_IMPLEMENT(ITriggerMonitorHealth, IEntity) // FUNCTION: SHH 0x106d49d0 // FUNCTION: SHH 0x106d49e0 // FUNCTION: SHH 0x106d49f0 // FUNCTION: SHH 0x106d4a00 // FUNCTION: SHH 0x106d4a10 // FUNCTION: SHH360 0x82665060 // FUNCTION: SHH360 0x82665070 // FUNCTION: SHH360 0x82665080 // FUNCTION: SHH360 0x82665088 // FUNCTION: SHH360 0x82665098

// GLOBAL: SHH 0x11a9f6c8
int ITriggerMonitorHealth::s_MonitorCharacterID = 0;





ITriggerMonitorHealth::ITriggerMonitorHealth() : m_pEnableCharacter(0) // FUNCTION: SHH 0x106d4a50 // FUNCTION: SHH360 0x82665290
{

}

bool ITriggerMonitorHealth::Init() // FUNCTION: SHH 0x106d4a90 // FUNCTION: SHH360 0x82665580
{


	if (!m_pEnableCharacter)
	{
		Warning(WARNING_LevelDesign, "An ITriggerMonitorHealth is Init'ing with no character specified.");
		return false;
	}

	return true;
}

void ITriggerMonitorHealth::Trigger() // FUNCTION: SHH 0x106d4b40 // FUNCTION: SHH360 0x82665630
{
	if (m_pEnableCharacter != 0)
	{
		s_MonitorCharacterID = m_pEnableCharacter->GetID();
	}
}

void ITriggerMonitorHealth::UnTrigger() // FUNCTION: SHH 0x106d4ba0 // FUNCTION: SHH360 0x826650c8
{
	s_MonitorCharacterID = 0;
}

void ITriggerMonitorHealth::Prop_Serialize() // FUNCTION: SHH 0x106d4bc0 // FUNCTION: SHH360 0x82665758
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddInstPtr("Monitor Character", m_pEnableCharacter, 0)->SetHelpText("The character whose health to monitor.");
}

void ITriggerMonitorHealth::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106d4c00 // FUNCTION: SHH360 0x82665688
{
	Parent::SlayEd_QueryDrawInfo(dList);


	dList.Add(new TInstRenderDataLink(this, m_pEnableCharacter, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106d4f60 ??_EITriggerMonitorHealth@@UAEPAXI@Z // FUNCTION: SHH360 0x82665530
// FUNCTION: SHH 0x106d4fa0 ?CreateInstance@?$TScriptDefTemplate@UITriggerMonitorHealth@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82665130
// FUNCTION: SHH 0x106d5120 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerMonitorHealth@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826653f0
// FUNCTION: SHH 0x106d5150 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerMonitorHealth@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82665428
// FUNCTION: SHH 0x106d52f0 ??_E?$TScriptDefTemplate@UITriggerMonitorHealth@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82665208

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82665058 ??1?$TScriptDefTemplate@UITriggerMonitorHealth@@@@UAA@XZ
// FUNCTION: SHH360 0x826650d8 ??0?$TScriptDefTemplate@UITriggerMonitorHealth@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82665120 ?GetRTTIName@ITriggerMonitorHealth@@SAPBDXZ
// FUNCTION: SHH360 0x82665258 ?GetRTTI@ITriggerMonitorHealth@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x83192240 static ??__E__s_ITriggerMonitorHealthScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df1a0 static ??__F__s_ITriggerMonitorHealthScriptDef@@YAXXZ
