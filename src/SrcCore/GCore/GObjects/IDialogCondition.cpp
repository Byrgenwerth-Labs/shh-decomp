#include "IDialogCondition.h"
#include "InstanceManager.h"





enum { TRIGGER_TOGGLE, TRIGGER_SET_TRUE, TRIGGER_SET_FALSE, TRIGGER_MODE_COUNT }; // Enumerators named for the property choices.
const unsigned int MANAGERFLAG_UNK200000 = 0x200000;




INSTANCE_IMPLEMENT(IDialogCondition, IEntity) // FUNCTION: SHH 0x104d7f60 // FUNCTION: SHH 0x104d7f70 // FUNCTION: SHH 0x104d7f80 // FUNCTION: SHH 0x104d7f90 // FUNCTION: SHH 0x104d7fa0 // FUNCTION: SHH360 0x825077e8 // FUNCTION: SHH360 0x825077f8 // FUNCTION: SHH360 0x82507808 // FUNCTION: SHH360 0x82507810 // FUNCTION: SHH360 0x82507820





IDialogCondition::IDialogCondition() // FUNCTION: SHH 0x104d7fe0 // FUNCTION: SHH360 0x82507850
{
	managerFlags |= MANAGERFLAG_UNK200000;
	m_bState = false;
	m_triggerMode = TRIGGER_TOGGLE;
	m_description = "Untitled";
}

bool IDialogCondition::Init() // FUNCTION: SHH 0x104d8080 // FUNCTION: SHH360 0x825078f0
{
	if (!Parent::Init())
		return false;

	m_instanceName = TIDString(m_description);

	return true;
}

void IDialogCondition::Trigger() // FUNCTION: SHH 0x104d8110 // FUNCTION: SHH360 0x82507968
{
	switch (m_triggerMode)
	{
	case TRIGGER_TOGGLE:
		m_bState = !m_bState;
		break;
	case TRIGGER_SET_TRUE:
		m_bState = true;
		break;
	case TRIGGER_SET_FALSE:
		m_bState = false;
		break;
	}
	Parent::Trigger();
}


void IDialogCondition::UnTrigger() // FUNCTION: SHH 0x104d8180 // FUNCTION: SHH360 0x825079a8
{
	m_bState = false;
	Parent::UnTrigger();
}

void IDialogCondition::Prop_Serialize() // FUNCTION: SHH 0x104d81a0 // FUNCTION: SHH360 0x825079b8
{

	const char* pDescTriggerMode[] = { "Toggle", "Set True", "Set False", 0 };






	GetClassScriptDef()->Prop_AddDrp("Trigger Mode", m_triggerMode, 0, pDescTriggerMode, TRIGGER_MODE_COUNT)->SetHelpText("Choose how a trigger will affect the state.");
	GetClassScriptDef()->Prop_AddBool("State", m_bState, 0)->SetHelpText("Enter the string used by the dialog manager.");
	GetClassScriptDef()->Prop_AddStr("Description", m_description, 0)->SetHelpText("Enter the string used by the dialog manager.");

	Parent::Prop_Serialize();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x104d8470 ??_EIDialogCondition@@UAEPAXI@Z // FUNCTION: SHH360 0x82507e20
// FUNCTION: SHH 0x104d8840 ??_G?$TScriptDefTemplate@UIDialogCondition@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82507c98

// FUNCTION: SHH360 0x825077e0 ??1?$TScriptDefTemplate@UIDialogCondition@@@@UAA@XZ
// FUNCTION: SHH360 0x825078c8 ?GetRTTIName@IDialogCondition@@SAPBDXZ
// FUNCTION: SHH360 0x82507a80 ??0?$TScriptDefTemplate@UIDialogCondition@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82507ce8 ?GetRTTI@IDialogCondition@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x831908e8 static ??__E__s_IDialogConditionScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832deaa0 static ??__F__s_IDialogConditionScriptDef@@YAXXZ
