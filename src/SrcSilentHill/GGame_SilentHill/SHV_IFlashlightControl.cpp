// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <SrcCore\GCore\GObjects\InstanceManager.h>
#else
#include "InstanceManager.h"
#endif
#include "SHV_IFlashlightControl.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "GO.h"
#include "ICharacter.h"
#include "SHV_TFlashlight.h"
// GLOBAL: SHH 0x11ded020
bool IFlashlightControl::m_bSave = false;
INSTANCE_IMPLEMENT(IFlashlightControl, IEntity) // FUNCTION: SHH 0x10e28750 // FUNCTION: SHH 0x10e28760 // FUNCTION: SHH 0x10e28770 // FUNCTION: SHH 0x10e28780 // FUNCTION: SHH 0x10e28790 // FUNCTION: SHH360 0x82b27000 // FUNCTION: SHH360 0x82b27010 // FUNCTION: SHH360 0x82b27020 // FUNCTION: SHH360 0x82b27028 // FUNCTION: SHH360 0x82b27038

IFlashlightControl::IFlashlightControl() : m_triggerAction(No_Action), m_untriggerAction(No_Action) // FUNCTION: SHH 0x10e287d0 // FUNCTION: SHH360 0x82b27068
{
}

void IFlashlightControl::Prop_Serialize() // FUNCTION: SHH 0x10e28810 // FUNCTION: SHH360 0x82b270d8
{
	Parent::Prop_Serialize();

	TScriptDef* pScriptDef = GetClassScriptDef();

	const char* actions[] =
	{
		"None",
		"Block Player Control",
		"Unblock Player Control",
		"Turn Flashlight On",
		"Turn Flashlight Off",
		"Force Flashlight Off",
		"Force Flashlight On",
		"Force Flashlight On And Save",
		"Force Flashlight Off And Save",
		"Force Flashlight Restore",
		0
	};

	enum { ACTION_COUNT = sizeof(actions) / sizeof(actions[0]) - 1 };
	TProperty* pProperty = pScriptDef->Prop_AddDrp("Action on Trigger", reinterpret_cast<unsigned int&>(m_triggerAction), 0, actions, ACTION_COUNT);
	pProperty->SetHelpText("Action to take when this controller is triggered.");

	pProperty = pScriptDef->Prop_AddDrp("Action on Untrigger", reinterpret_cast<unsigned int&>(m_untriggerAction), 0, actions, ACTION_COUNT);
	pProperty->SetHelpText("Action to take when this controller is untriggered.");


}

void IFlashlightControl::Trigger() // FUNCTION: SHH 0x10e288f0 // FUNCTION: SHH360 0x82b27850
{
	HandleAction(m_triggerAction);
}


void IFlashlightControl::UnTrigger() // FUNCTION: SHH 0x10e28910 // FUNCTION: SHH360 0x82b27858
{
	HandleAction(m_untriggerAction);
}



void IFlashlightControl::HandleAction(IFlashlightControl::E_ACTION eAction) // FUNCTION: SHH 0x10e28930 // FUNCTION: SHH360 0x82b275e0
{
	static TIDString s_block = TIDStringLiteral("Flashlight_BlockPlayerInput");
	static TIDString s_restore = TIDStringLiteral("Flashlight_RestorePlayerInput");
	static TIDString s_turnOn = TIDStringLiteral("Flashlight_TurnOn");
	static TIDString s_turnOff = TIDStringLiteral("Flashlight_TurnOff");

	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());

	switch (eAction)
	{
	case Blocking_On:
		pPlayer->ExecuteScript(s_block, 0.0f, 0);
		break;
	case Blocking_Off:
		pPlayer->ExecuteScript(s_restore, 0.0f, 0);
		break;
	case Turn_On:
		pPlayer->ExecuteScript(s_turnOn, 0.0f, 0);
		break;
	case Turn_Off:
		pPlayer->ExecuteScript(s_turnOff, 0.0f, 0);
		break;
	case Turn_Off_And_Block:
		pPlayer->ExecuteScript(s_turnOff, 0.0f, 0);
		pPlayer->ExecuteScript(s_block, 0.0f, 0);
		break;
	case Turn_On_And_Block:
		pPlayer->ExecuteScript(s_turnOn, 0.0f, 0);
		pPlayer->ExecuteScript(s_block, 0.0f, 0);
		break;
	case Turn_On_And_Save:
		m_bSave = TFlashlight::m_bOn;
		pPlayer->ExecuteScript(s_turnOn, 0.0f, 0);
		break;
	case Turn_Off_And_Save:
		m_bSave = TFlashlight::m_bOn;
		pPlayer->ExecuteScript(s_turnOff, 0.0f, 0);
		break;
	case Restore:
		if (m_bSave)
			pPlayer->ExecuteScript(s_turnOn, 0.0f, 0);
		else
			pPlayer->ExecuteScript(s_turnOff, 0.0f, 0);
		break;
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e28e60 ??_GIFlashlightControl@@UAEPAXI@Z // FUNCTION: SHH360 0x82b27590
// FUNCTION: SHH 0x10e291f0 ??_G?$TScriptDefTemplate@UIFlashlightControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b27408
// FUNCTION: SHH 0x10e28ea0 ?CreateInstance@?$TScriptDefTemplate@UIFlashlightControl@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b27220
// FUNCTION: SHH 0x10e29020 ?GetTypeInfo@?$TScriptDefTemplate@UIFlashlightControl@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b27818
// FUNCTION: SHH 0x10e29050 ?CreateDefaultInstance@?$TScriptDefTemplate@UIFlashlightControl@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b272f8

// FUNCTION: SHH360 0x82b26ff8 ??1?$TScriptDefTemplate@UIFlashlightControl@@@@UAA@XZ
// FUNCTION: SHH360 0x82b270b0 ?GetRTTIName@IFlashlightControl@@SAPBDXZ
// FUNCTION: SHH360 0x82b271d8 ??0?$TScriptDefTemplate@UIFlashlightControl@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b27458 ?GetRTTI@IFlashlightControl@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x831976c8 static ??__E__s_IFlashlightControlScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e07f8 static ??__Fs_turnOff@?1??HandleAction@IFlashlightControl@@AAAXW4E_ACTION@1@@Z@YAXXZ
// FUNCTION: SHH360 0x832e0808 static ??__Fs_turnOn@?1??HandleAction@IFlashlightControl@@AAAXW4E_ACTION@1@@Z@YAXXZ
// FUNCTION: SHH360 0x832e0818 static ??__Fs_restore@?1??HandleAction@IFlashlightControl@@AAAXW4E_ACTION@1@@Z@YAXXZ
// FUNCTION: SHH360 0x832e0828 static ??__Fs_block@?1??HandleAction@IFlashlightControl@@AAAXW4E_ACTION@1@@Z@YAXXZ
// FUNCTION: SHH360 0x832e0838 static ??__F__s_IFlashlightControlScriptDef@@YAXXZ
