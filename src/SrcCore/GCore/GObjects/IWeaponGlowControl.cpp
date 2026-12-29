#include "IWeaponGlowControl.h"
#include "InstanceManager.h"
#include "IWeapon.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
INSTANCE_IMPLEMENT(IWeaponGlowControl, IEntity) // FUNCTION: SHH 0x1044da00 // FUNCTION: SHH 0x1044da10 // FUNCTION: SHH 0x1044da20 // FUNCTION: SHH 0x1044da30 // FUNCTION: SHH 0x1044da40 // FUNCTION: SHH360 0x824ad8c8 // FUNCTION: SHH360 0x824ad8d8 // FUNCTION: SHH360 0x824ad8e8 // FUNCTION: SHH360 0x824ad8f0 // FUNCTION: SHH360 0x824ad900

IWeaponGlowControl::IWeaponGlowControl() // FUNCTION: SHH 0x1044da80 // FUNCTION: SHH360 0x824adf58
{
	m_dPickups.Clear();
}


void IWeaponGlowControl::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1044db00
{
	dList.Add(new TInstRenderDataSprite("InterestPoints", 32.0f));
	if (m_dPickups.Length())
	{
		for (int i = 0; i < m_dPickups.Length(); ++i)
		{
			dList.Add(new TInstRenderDataLink(this, m_dPickups[i], g_colorBlue, true, 1.0f, false));
		}
	}
	Parent::SlayEd_QueryDrawInfo(dList);
}

void IWeaponGlowControl::Prop_Serialize() // FUNCTION: SHH 0x1044dd80 // FUNCTION: SHH360 0x824ae6d0
{
	Parent::Prop_Serialize();

	TScriptDef* pScriptDef = GetClassScriptDef();

	TProperty* pProp = pScriptDef->Prop_AddInstPtrList("Pickup Objects", m_dPickups, 50, 0);
	pProp->SetHelpText("The IWeapon (pickup) object(s) that you want to control. Max of 50 objects.\n Trigger = toggle the glow state\n Untrigger = restore to previous glow state.");
}


void IWeaponGlowControl::Trigger() // FUNCTION: SHH 0x1044ddd0 // FUNCTION: SHH360 0x824ae300
{
	if (m_dPickups.Length())
	{
		m_dSaveBlockingState.Clear();
		for (int i = 0; i < m_dPickups.Length(); ++i)
		{
			m_dSaveBlockingState.Add(m_dPickups[i]->GlowDisabled());
			if (m_dPickups[i]->Weapon_GeneralComponentQuestion(WEAPON_QUESTION_SUPPORTS_GLOW, 0))
			{
				m_dPickups[i]->GlowDisabled(false);
				m_dPickups[i]->BeginAction(WEAPON_ACTION_GLOW_TOGGLE, 0);
			}
		}
	}
}


void IWeaponGlowControl::UnTrigger() // FUNCTION: SHH 0x1044df30 // FUNCTION: SHH360 0x824add08
{
	if (m_dPickups.Length())
	{
		for (int i = 0; i < m_dPickups.Length(); ++i)
		{
			if (m_dPickups[i]->Weapon_GeneralComponentQuestion(WEAPON_QUESTION_SUPPORTS_GLOW, 0))
			{
				m_dPickups[i]->GlowDisabled(m_dSaveBlockingState[i]);
				m_dPickups[i]->EndAction(WEAPON_ACTION_GLOW_TOGGLE);
			}
		}
		m_dSaveBlockingState.Clear();
	}
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x1044e320 ??_GIWeaponGlowControl@@UAEPAXI@Z // FUNCTION: SHH360 0x824ae668
// FUNCTION: SHH 0x1044e8b0 ??_G?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1044ed30 ??_E?$TScriptDefTemplate@UIWeaponGlowControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824ada60

// FUNCTION: SHH 0x1044e3c0 ?Clear@?$TArray@_N@@QAEXXZ // FUNCTION: SHH360 0x824adc38
// FUNCTION: SHH 0x1044e440 ??0?$TArray@U?$IInstancePtr@UIWeapon@@@@@@QAE@XZ // FUNCTION: SHH360 0x824adab0
// FUNCTION: SHH 0x1044e4c0 ??1?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAE@XZ
// FUNCTION: SHH 0x1044e5f0 ?Clear@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@QAEXXZ // FUNCTION: SHH360 0x824adf10
// FUNCTION: SHH 0x1044e6b0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAEXXZ
// FUNCTION: SHH 0x1044e6f0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAEXXZ
// FUNCTION: SHH 0x1044e8f0 ?At@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@QAEAAU?$IInstancePtr@UIWeapon@@@@H@Z // FUNCTION: SHH360 0x824adb28

// FUNCTION: SHH360 0x824ad8b0 ?GlowDisabled@IWeapon@@QBA_NXZ
// FUNCTION: SHH360 0x824ad8b8 ?GlowDisabled@IWeapon@@QAAX_N@Z
// FUNCTION: SHH360 0x824ad8c0 ??1?$TScriptDefTemplate@UIWeaponGlowControl@@@@UAA@XZ
// FUNCTION: SHH360 0x824ad930 ??0?$TScriptDefTemplate@UIWeaponGlowControl@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x824ad978 ?GetRTTIName@IWeaponGlowControl@@SAPBDXZ
// FUNCTION: SHH360 0x824adb08 ??$?0UIWeapon@@@?$IInstancePtr@UIInstance@@@@QAA@ABU?$IInstancePtr@UIWeapon@@@@@Z
// FUNCTION: SHH360 0x824adb18 ?IsPtrType@?$type_utils@_N@@SA_NXZ
// FUNCTION: SHH360 0x824adb20 ?IsInGlobalHeap@?$type_utils@_N@@SA_NAB_N@Z
// FUNCTION: SHH360 0x824adbb0 ?GetPtr@?$IInstancePtr@UIWeapon@@@@QBAPAUIWeapon@@XZ
// FUNCTION: SHH360 0x824adbb8 ?GetRTTI@IWeaponGlowControl@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824adc28 ??A?$TArray@U?$IInstancePtr@UIWeapon@@@@@@QAAAAU?$IInstancePtr@UIWeapon@@@@H@Z
// FUNCTION: SHH360 0x824adc30 ??C?$IInstancePtr@UIWeapon@@@@QBAPAUIWeapon@@XZ
// FUNCTION: SHH360 0x824adc80 ?MoveToNewBuffer@?$TArray@_N@@AAAXXZ
// FUNCTION: SHH360 0x824ade60 ?Add@?$TArray@_N@@QAAHAB_N@Z
// FUNCTION: SHH360 0x824ae120 ?SlayEd_QueryDrawInfo@IWeaponGlowControl@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z

// FUNCTION: SHH360 0x8318fed8 static ??__E__s_IWeaponGlowControlScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de8b0 static ??__F__s_IWeaponGlowControlScriptDef@@YAXXZ
