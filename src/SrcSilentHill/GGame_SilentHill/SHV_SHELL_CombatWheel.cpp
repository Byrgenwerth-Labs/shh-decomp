#include "SHV_SHELL_CombatWheel.h"
#ifdef _XBOX
#include "SHV_SHELL_GameScript.h"
#endif
#include "IWeapon.h"
#include "SHV_TBlurJitter.h"
#include "SHV_ISilentHillGuiManager.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdSimple.h"
#include "GO.h"
#include "CommandManager.h"
#include "StdMathTrig.h"
#include "SHV_IRadio.h"
#include "ICharacter.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
namespace
{
	const unsigned char COMBATWHEEL_COMMAND_RELOAD = 10;
	const int COMBATWHEEL_NUM_NODES = 8;
}
#include "ICinematicsManager.h"
#include "../../Slayer/Engine/eGraphics/MoviePlayer/RndPlaybackInterface.h"
#include "SHV_IInvestigation.h"
#include "IInteractiveMesh.h"
#include "GameCharState.h"
#include "CharScriptImplement.h"
#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_IAlex.h"
#include "SHV_TFlashlight.h"
#include "SHV_TInspectItem.h"
#include "../GScript_SilentHill/SHV_AlexCharacter.h"
#include "CharacterInventory.h"
#include "SHV_WpncomSHVInfo.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "WpnComAmmo.h"









static inline float operator^(const TVector2& a, const TVector2& b) { return b.x * a.x + b.y * a.y; }
_UI::TCombatWheelNode::TCombatWheelNode() // FUNCTION: SHH 0x10d853a0 // FUNCTION: SHH360 0x82abf8c8
	: m_pWeapon(0), m_pWeaponInfo(0)
{
}

void _UI::TCombatWheelNode::Setup(const TString& pickupName, const TIDString& screenItemName, const TIDString& turnOnController, const TIDString& turnOffController, const TIDString& selectController, const TIDString& ammoScreenItemName) // FUNCTION: SHH 0x10d85490 // FUNCTION: SHH360 0x82abe688
{
	m_pickupName = pickupName;
	m_screenItemName = screenItemName;
	m_turnOnControllerName = turnOnController;
	m_turnOffControllerName = turnOffController;
	m_selectControllerName = selectController;
	m_ammoScreenItemName = ammoScreenItemName;
}


void _UI::TCombatWheelNode::SetupUpgrade(const TIDString& screenItemName, const TIDString& turnOnController, const TIDString& turnOffController, const TIDString& selectController, const TIDString& ammoScreenItemName) // FUNCTION: SHH 0x10d85500 // FUNCTION: SHH360 0x82abe6f8
{
	m_upgradedScreenItemName = screenItemName;
	m_upgradedTurnOnControllerName = turnOnController;
	m_upgradedTurnOffControllerName = turnOffController;
	m_upgradedSelectControllerName = selectController;
	m_upgradedAmmoScreenItemName = ammoScreenItemName;
}


void _UI::TCombatWheelNode::SetItem(IWeapon* pWeapon, TWeaponComponentSHVInfo* pWeaponInfo) // FUNCTION: SHH 0x10d85560 // FUNCTION: SHH360 0x82ac1ce0
{
	m_pWeapon = pWeapon;


	m_pWeaponInfo = pWeaponInfo;

	if (IsUpgraded())
	{



		TUITextureScreenItem* pScreenItem = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_upgradedScreenItemName));
		if (pScreenItem)
			pScreenItem->SetVisible(true);
	} else {
		TUITextureScreenItem* pScreenItem = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_screenItemName));
		if (pScreenItem) pScreenItem->SetVisible(true);
	}

	UpdateAmmoCount();
}

void _UI::TCombatWheelNode::Clear() // FUNCTION: SHH 0x10d85700 // FUNCTION: SHH360 0x82abfe48
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_screenItemName));

	if (pScreenItem)
		pScreenItem->SetVisible(false);

	pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_upgradedScreenItemName));

	if (pScreenItem)
		pScreenItem->SetVisible(false);

	m_pWeapon = NULL;
	m_pWeaponInfo = NULL;
}

void _UI::TCombatWheelNode::TurnOn() // FUNCTION: SHH 0x10d85880 // FUNCTION: SHH360 0x82ac0d18
{
	if (IsUpgraded())
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_upgradedTurnOnControllerName));

		if (pController)
			pController->Trigger(0);
	}
	else
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_turnOnControllerName));

		if (pController)
			pController->Trigger(0);
	}
}

void _UI::TCombatWheelNode::TurnOff() // FUNCTION: SHH 0x10d859e0 // FUNCTION: SHH360 0x82ac0df8
{
	if (IsUpgraded())
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_upgradedTurnOffControllerName));

		if (pController)
			pController->Trigger(0);
	}
	else
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_turnOffControllerName));

		if (pController)
			pController->Trigger(0);
	}
}

void _UI::TCombatWheelNode::Select() // FUNCTION: SHH 0x10d85b40 // FUNCTION: SHH360 0x82ac0ed8
{
	if (IsUpgraded())
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_upgradedSelectControllerName));

		if (pController)
			pController->Trigger(0);
	}
	else
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_selectControllerName));

		if (pController)
			pController->Trigger(0);
	}
}

void _UI::TCombatWheelNode::UpdateAmmoCount() // FUNCTION: SHH 0x10d85ca0 // FUNCTION: SHH360 0x82ac0fb8
{


	TUIScreenItem* pAmmoScreenItem = NULL;
	if (IsUpgraded())
	{
		pAmmoScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_upgradedAmmoScreenItemName));
	}
	else
	{
		pAmmoScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_ammoScreenItemName));
	}
	if (pAmmoScreenItem)
	{
		TArray<TWeaponComponentBase *> dComponentList;
		m_pWeapon->GetComponents("Ammo", dComponentList);
#ifdef _XBOX // Keep the distinct __LINE__ values recorded by the two builds.
		ASSERT(dComponentList.Length());
#else

		ASSERT(dComponentList.Length());
#endif
		TWeaponComponentAmmo* pAmmoComponent = static_cast<TWeaponComponentAmmo*>(dComponentList[0]);
		TUINonLocalizedTextScreenItem* pAmmoClip = rtti_cast<TUINonLocalizedTextScreenItem>(pAmmoScreenItem->GetChild(TIDStringLiteral("Clip")));
		TUINonLocalizedTextScreenItem* pAmmoTotal = rtti_cast<TUINonLocalizedTextScreenItem>(pAmmoScreenItem->GetChild(TIDStringLiteral("Total")));
		if (pAmmoComponent && pAmmoClip && pAmmoTotal)
		{
			TString ammoClip("%d", pAmmoComponent->GetCurrentAmmoInClip());
			TString ammoMax("%d", pAmmoComponent->GetUnloadedAmmo());
			pAmmoClip->SetNonLocalizedText(ammoClip);
			pAmmoTotal->SetNonLocalizedText(ammoMax);
		}
	}
}

IInstancePtr<IWeapon> _UI::TCombatWheelNode::GetUpgradedWeapon() const // FUNCTION: SHH 0x10d86060 // FUNCTION: SHH360 0x82abffa8
{
	return rtti_cast<IWeapon>(m_pWeapon->m_pUpgrade);
}

TWeaponComponentSHVInfo* _UI::TCombatWheelNode::GetUpgradedWeaponInfo() const // FUNCTION: SHH 0x10d860e0 // FUNCTION: SHH360 0x82ac1288
{
	IInstancePtr<IWeapon> pUpgradedWeapon = GetUpgradedWeapon();

	TArray<TWeaponComponentBase *> dComponentList;
	pUpgradedWeapon->GetComponents("SHVInfo", dComponentList);

	return rtti_cast<TWeaponComponentSHVInfo>(dComponentList[0]);
}

bool _UI::TCombatWheelNode::IsAvailable() const // FUNCTION: SHH 0x10d86190 // FUNCTION: SHH360 0x82abf958
{
#ifdef _XBOX
	return m_pWeapon != 0;
#else
	return m_pWeapon.GetPtr() != 0;
#endif
}

bool _UI::TCombatWheelNode::IsUpgraded() const // FUNCTION: SHH 0x10d861b0 // FUNCTION: SHH360 0x82ac0048
{
	if (m_pWeapon.GetPtr())
		return m_pWeapon->m_bIsUpgraded;

	return false;
}

_UI::TUIScriptInterface* _UI::TCombatWheelNode::GetScriptInterface() const // FUNCTION: SHH 0x10d861f0 // FUNCTION: SHH360 0x82abe758
{
	return static_cast<ISilentHillUIManager*>(ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript();
}









_UI::TUICombatWheelScript::TUICombatWheelScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d86210 // FUNCTION: SHH360 0x82ac00a8
	: TUISilentHillScript(pMasterScript), m_pInspectItem(0), m_wheelButtonHeldElapsed(0.0f),
	  m_timeUntilNextDpadPress(0.0f), m_currentSelectedIndex(-1), m_wheelDisabledCounter(0),
	  m_bWheelActive(false), m_bLockedOn(false)
{
}

_UI::TUICombatWheelScript::~TUICombatWheelScript() // FUNCTION: SHH 0x10d862e0 // FUNCTION: SHH360 0x82ac2740
{
	if (m_pInspectItem)
	{
		delete m_pInspectItem;
		m_pInspectItem = NULL;
	}
}

void _UI::TUICombatWheelScript::InitInLevel() // FUNCTION: SHH 0x10d863d0 // FUNCTION: SHH360 0x82ac20d0
{
	SetupNodeList();
	PopulateNodeList();
}

void _UI::TUICombatWheelScript::DisableWheel(bool bDisable) // FUNCTION: SHH 0x10d863f0 // FUNCTION: SHH360 0x82abe780
{
	if (bDisable)
		++m_wheelDisabledCounter;
	else
		--m_wheelDisabledCounter;

	if (m_wheelDisabledCounter < 0)
		Log(TString("UIError: Input Disable Count reduced below 0"));

}

bool _UI::TUICombatWheelScript::IsWheelDisabled() const // FUNCTION: SHH 0x10d864e0 // FUNCTION: SHH360 0x82abe820
{
	return m_wheelDisabledCounter > 0;
}

void _UI::TUICombatWheelScript::Activate() // FUNCTION: SHH 0x10d86500 // FUNCTION: SHH360 0x82ac24b0
{
	TurnOnWheel(true);
}

bool _UI::TUICombatWheelScript::ShouldWheelTick() const // FUNCTION: SHH 0x10d86520 // FUNCTION: SHH360 0x82ac03e0
{
	if (!GetSilentHillScriptInterface()->IsHUDActive())
		return false;

	if (IsWheelDisabled())
		return false;

	if (TGO::Cine_IsCutsceneRunning())
		return false;


	if (static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().IsFading())
		return false;

	if (TRndPlaybackInterface::GetFullscreenPlaybackInterface())
		return false;

	if (IInvestigation::AnInvestigationIsActive() && !IInvestigation::IsCurrentInvestigationInviting())
		return false;

	if (IInteractiveMesh::IsPlayerInInteractiveMesh())
		return false;

	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());

	if (!pCharacter)
		return false;

	if (pCharacter->m_health.isDead || pCharacter->m_health.current <= 0.0f || pCharacter->m_isDeathInitiated)
		return false;

	if (pCharacter->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted))
		return false;

	if (pCharacter->m_script->GetCurrentState()->GetScore() == 5)
		return false;

	if (GetSilentHillScriptInterface()->QuickInventory_IsActive())
		return false;

	if (GetSilentHillScriptInterface()->Reticule_IsActive())
		return false;

	return true;
}

void _UI::TUICombatWheelScript::Tick(float elapsed) // FUNCTION: SHH 0x10d86740 // FUNCTION: SHH360 0x82ac2840
{
	if (elapsed == 0.0f)
		return;

	TInputStreamId inputStream = TInputStreamId(GetSilentHillScriptInterface()->GetPlayerInputStream());
	bool bWheelButtonOn = TGO::GetButton(TCommandId(0xa), inputStream, false);
	bool bDpadUpOn = TGO::GetButton(TCommandId(0x1a), inputStream, false);
	bool bDpadLeftOn = TGO::GetButton(TCommandId(0x1c), inputStream, false);
	bool bDpadRightOn = TGO::GetButton(TCommandId(0x1d), inputStream, false);

#ifndef _XBOX
	int quickSlot = -1;
	if (TGO::GetButton(0x51, inputStream, false))
		quickSlot = 0;
	else if (TGO::GetButton(0x52, inputStream, false))
		quickSlot = 1;
	else if (TGO::GetButton(0x53, inputStream, false))
		quickSlot = 2;
	else if (TGO::GetButton(0x54, inputStream, false))
		quickSlot = 3;
	else if (TGO::GetButton(0x55, inputStream, false))
		quickSlot = 4;
	else if (TGO::GetButton(0x56, inputStream, false))
		quickSlot = 5;
	else if (TGO::GetButton(0x57, inputStream, false))
		quickSlot = 6;
	else if (TGO::GetButton(0x58, inputStream, false))
		quickSlot = 7;
#endif

	if (m_timeUntilNextDpadPress >= 0.0f)
		m_timeUntilNextDpadPress -= elapsed;

#ifdef _XBOX
	if (!bWheelButtonOn && !bDpadUpOn && !bDpadLeftOn && !bDpadRightOn && !IsWheelActive() && m_wheelButtonHeldElapsed <= 0.0f)
#else
	if (!bWheelButtonOn && !bDpadUpOn && !bDpadLeftOn && !bDpadRightOn && quickSlot == -1 && !IsWheelActive() && m_wheelButtonHeldElapsed <= 0.0f)
#endif
		return;

	if (!ShouldWheelTick())
	{
		if (IsWheelActive())
			TurnOffWheel(false);
		m_wheelButtonHeldElapsed = 0.0f;
		return;
	}

	if (!IsWheelActive() && !GetScriptInterface()->GetManager()->IsInputEnabled())
		return;

	if (!IsWheelActive() && m_timeUntilNextDpadPress < 0.0f)
	{
		if (bDpadUpOn)
		{
			ToggleFlashlight();
			m_timeUntilNextDpadPress = 0.5f;
			return;
		}
		if (bDpadLeftOn)
		{
			DecrementCurrentWeapon();
			m_timeUntilNextDpadPress = 0.5f;
			return;
		}
		if (bDpadRightOn)
		{
			IncrementCurrentWeapon();
			m_timeUntilNextDpadPress = 0.5f;
			return;
		}
#ifndef _XBOX
		if (quickSlot != -1)
		{
			ClearNodeList();
			PopulateNodeList();
			ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
			if (pPlayer)
			{
				IAlex* pAlex = rtti_cast<IAlex>(pPlayer);
				if (pAlex)
				{
					char_script_Alex* pAlexScript = rtti_cast<char_script_Alex>(pAlex->m_script);
					if (!(pAlexScript && pAlexScript->IV.Reloading))
					{
						if (m_dNodeList[quickSlot].IsAvailable())
						{
							bool bDummy = false;
							SendEquipMessageToScript(quickSlot, bDummy);
							m_timeUntilNextDpadPress = 0.5f;
							return;
						}
					}
				}
			}
		}
#endif
	}

	if (InInspectionMode())
	{
		m_pInspectItem->Tick(elapsed);
		if (TGO::GetButton(TCommandId(0x31), inputStream, true))
		{
			ClearInspectionMode();
			UpdateCurrentItemTitle();
			return;
		}
		if (TGO::GetButton(TCommandId(0x44), inputStream, true))
		{
			ClearInspectionMode();
			UpdateCurrentItemTitle();
			return;
		}
		if (TGO::GetButton(TCommandId(0x2e), inputStream, true))
		{
			ClearInspectionMode();
			UpdateCurrentItemTitle();
			TurnOffWheel(true);
			return;
		}
		return;
	}

	if (IsWheelActive())
	{
#ifndef _XBOX
		bool bMousePressed = TGO::GetButton(0x4f, inputStream, true);
#endif
		if (TGO::GetButton(TCommandId(8), inputStream, true) == true)
		{
			TurnOffWheel(false);
			GetSilentHillScriptInterface()->QuickInventory_Activate();
			return;
		}
		if (TGO::GetButton(TCommandId(0x31), inputStream, true))
		{
			TurnOffWheel(false);
			return;
		}
#ifdef _XBOX
		if (TGO::GetButton(TCommandId(0x36), inputStream, true))
#else
		TUICursorHoverController* pFlashlightHover = static_cast<TUICursorHoverController*>(IUIManager::Instance()->GetController(TIDStringLiteral("CombatWheelHover_Flashlight")));
		if (TGO::GetButton(TCommandId(0x36), inputStream, true) || ((!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMousePressed && pFlashlightHover && pFlashlightHover->IsHovering()))
#endif
		{
			ToggleFlashlight();
			UpdateFlashlight();
			return;
		}
#ifdef _XBOX
		if (TGO::GetButton(TCommandId(0x37), inputStream, true))
#else
		TUICursorHoverController* pRadio = static_cast<TUICursorHoverController*>(IUIManager::Instance()->GetController(TIDStringLiteral("CombatWheelHover_Radio")));
		if (TGO::GetButton(TCommandId(0x37), inputStream, true) || ((!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMousePressed && pRadio && pRadio->IsHovering()))
#endif
		{
			ToggleRadio();
			UpdateRadio();
			return;
		}
		int selectedIndex = GetSelectedIndex();
		if (selectedIndex != -1 && !m_dNodeList[selectedIndex].IsAvailable())
			selectedIndex = GetClosestSelectedIndex(selectedIndex);
#ifdef _XBOX
		if (m_currentSelectedIndex == -1 && selectedIndex != -1)
		{
			TArray<TUIHelpButtonData> dButtonList;
			dButtonList.Add(TUIHelpButtonData(0x2e, TIDStringLiteral("IDS_SHELL_EQUIP")));
			dButtonList.Add(TUIHelpButtonData(0x44, TIDStringLiteral("IDS_SHELL_INSPECT")));
			dButtonList.Add(TUIHelpButtonData(0x31, TIDStringLiteral("IDS_SHELL_BACK")));
			GetSilentHillScriptInterface()->HelpButton_Activate(dButtonList);
		}
#else
		if (IStandard->base.pIF->pDynamicParams->inputstream && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
#endif
		{
			if (m_currentSelectedIndex != -1 && selectedIndex == -1)
				selectedIndex = m_currentSelectedIndex;
		}
		if (selectedIndex == m_currentSelectedIndex)
		{
			if (selectedIndex != -1 && TGO::GetButton(TCommandId(0x44), inputStream, true))
			{
				EnterInspectionMode();
				UpdateCurrentItemTitle();
				return;
			}
#ifdef _XBOX
			if (selectedIndex != -1 && TGO::GetButton(TCommandId(0x2e), inputStream, true))
#else
			if (selectedIndex != -1 && (TGO::GetButton(TCommandId(0x2e), inputStream, true) || ((!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMousePressed)))
#endif
			{
				TurnOffWheel(true);
				return;
			}
		}
		else
		{
			if (selectedIndex != -1 && m_dNodeList[selectedIndex].IsAvailable())
			{
				TurnOffController(m_currentSelectedIndex);
				TurnOnController(selectedIndex);
#ifdef _XBOX
				m_currentSelectedIndex = selectedIndex;
				UpdateCurrentItemTitle();
#endif
			}
#ifndef _XBOX
			m_currentSelectedIndex = selectedIndex;
			UpdateCurrentItemTitle();
#endif
		}
	}

	if (bWheelButtonOn)
	{
		if (IsWheelLockedOn())
		{
			TurnOffWheel(true);
			return;
		}
		m_wheelButtonHeldElapsed += elapsed;
		if (!IsWheelActive() && m_wheelButtonHeldElapsed > 0.25f)
		{
			TurnOnWheel(false);
			return;
		}
	}
	else
	{
		if (IsWheelActive() && !IsWheelLockedOn())
		{
			TurnOffWheel(true);
			return;
		}
		else if (m_wheelButtonHeldElapsed > 0.0f)
		{
			TurnOnWheel(true);
		}
	}
}




































































































































































































void _UI::TUICombatWheelScript::OnMapUnload() // FUNCTION: SHH 0x10d87210 // FUNCTION: SHH360 0x82ac2ef8
{

	if (IsWheelActive())
	{
		TurnOffWheel(false);
	}

	ClearNodeList();
}


void _UI::TUICombatWheelScript::EnterInspectionMode() // FUNCTION: SHH 0x10d87250 // FUNCTION: SHH360 0x82ac13c0
{
	m_pInspectItem = new TInspectItem;




	IInstancePtr<IWeapon> pWeapon;
	TWeaponComponentSHVInfo* pWeaponInfo;
	if (m_dNodeList[m_currentSelectedIndex].IsUpgraded()) {
		pWeapon = m_dNodeList[m_currentSelectedIndex].GetWeapon();

		pWeaponInfo = m_dNodeList[m_currentSelectedIndex].GetUpgradedWeaponInfo();
	}
	else {
		pWeapon = m_dNodeList[m_currentSelectedIndex].GetWeapon();
		pWeaponInfo = m_dNodeList[m_currentSelectedIndex].GetWeaponInfo();
	}



	float inspectionDepth = pWeaponInfo->GetInspectionDepth();
	float inspectionXRotation = pWeaponInfo->GetInspectionXRotation();
	float inspectionYRotation = pWeaponInfo->GetInspectionYRotation();
	float inspectionZRotation = pWeaponInfo->GetInspectionZRotation();

	m_pInspectItem->Init(pWeapon, inspectionDepth, inspectionXRotation, inspectionYRotation, inspectionZRotation, true);
	m_pInspectItem->StartInspect();

	TUIWordWrappedTextScreenItem* pItemTitle = rtti_cast<TUIWordWrappedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("InspectionText_ItemName"));
	TUIWordWrappedTextScreenItem* pItemDescription = rtti_cast<TUIWordWrappedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("InspectionText_ItemDescription"));

	if (pItemTitle)
		pItemTitle->SetText(pWeaponInfo->GetTitleTextTag());

	if (pItemDescription) pItemDescription->SetText(pWeaponInfo->GetDescriptionTextTag());

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("InspectionText_TurnOn"));
	if (pController) pController->Trigger(0);
}

void _UI::TUICombatWheelScript::ClearInspectionMode() // FUNCTION: SHH 0x10d876e0 // FUNCTION: SHH360 0x82ac24b8
{
	if (m_pInspectItem)
	{
		m_pInspectItem->PlayerInput_Back();


		while (m_pInspectItem->Tick(TGO::Time_GetTrueElapsed()))
		{
			m_pInspectItem->PlayerInput_Back();
		}

		delete m_pInspectItem;
		m_pInspectItem = NULL;
	}

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("InspectionText_TurnOff"));

	if (pController)
		pController->Trigger(0);
}

void _UI::TUICombatWheelScript::UpdateCurrentItemTitle() // FUNCTION: SHH 0x10d87840 // FUNCTION: SHH360 0x82ac16d0
{
	TUITextScreenItem* pTitleScreenItem = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("CombatWheel_CurrentItem_Title"));

	if (pTitleScreenItem)
	{
		if (GetNumberOfActiveNodes() == 0)
		{
			pTitleScreenItem->SetVisible(true);
			pTitleScreenItem->SetText(TIDStringLiteral("IDS_SHELL_NO_WEAPONS"));
		}
		else if (InInspectionMode())
		{
			pTitleScreenItem->SetVisible(false);
		}
		else if (m_currentSelectedIndex == -1 || !m_dNodeList[m_currentSelectedIndex].IsAvailable())
		{
			pTitleScreenItem->SetVisible(false);
		}
		else
		{
			pTitleScreenItem->SetVisible(true);

			if (m_dNodeList[m_currentSelectedIndex].IsUpgraded())
				pTitleScreenItem->SetText(m_dNodeList[m_currentSelectedIndex].GetUpgradedWeaponInfo()->GetTitleTextTag());
			else
				pTitleScreenItem->SetText(m_dNodeList[m_currentSelectedIndex].GetWeaponInfo()->GetTitleTextTag());
		}
	}
}

void _UI::TUICombatWheelScript::UpdateFlashlight() // FUNCTION: SHH 0x10d87ac0 // FUNCTION: SHH360 0x82ac18e8
{
	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());

	if (!pAlex) return;


	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("CombatWheel_Flashlight"));

	if (!IsFlashlightAvailable())
	{
		pScreenItem->SetBaseAlpha(0.0f);
	}
	else
	{
		pScreenItem->SetBaseAlpha(1.0f);
	}

	pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("CombatWheel_Flashlight_On"));

	if (pScreenItem)
	{
		if (!TFlashlight::m_bOn || !IsFlashlightAvailable())
			pScreenItem->SetVisible(false);
		else
			pScreenItem->SetVisible(true);
	}
}

void _UI::TUICombatWheelScript::UpdateRadio() // FUNCTION: SHH 0x10d87c50 // FUNCTION: SHH360 0x82ac0590
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("CombatWheel_Radio"));

	if (!IsRadioAvailable())
	{
		pScreenItem->SetBaseAlpha(0.0f);
	}
	else
	{
		pScreenItem->SetBaseAlpha(1.0f);
	}

	pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("CombatWheel_Radio_On"));

	if (pScreenItem)
	{
		if (!ISilentHillRadio::s_bToggledOn || !IsRadioAvailable())
			pScreenItem->SetVisible(false);
		else
			pScreenItem->SetVisible(true);
	}
}

void _UI::TUICombatWheelScript::ToggleFlashlight() // FUNCTION: SHH 0x10d87dd0 // FUNCTION: SHH360 0x82ac0720
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

	if (pPlayer)
		pPlayer->ExecuteScript(TIDStringLiteral("Flashlight_ToggleOnOffState"), 0.0f, 0);
}

void _UI::TUICombatWheelScript::ToggleRadio() // FUNCTION: SHH 0x10d87e60 // FUNCTION: SHH360 0x82ac07c8
{
	if (ISilentHillRadio::s_bToggledOn == true) ISilentHillRadio::s_bToggledOn = false; else ISilentHillRadio::s_bToggledOn = true;




	if (IsRadioAvailable())
	{
		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

		if (pPlayer)
			pPlayer->ExecuteScript(TIDStringLiteral("Radio_ToggleOnOffState"), 0.0f, 0);
	}

}

bool _UI::TUICombatWheelScript::IsFlashlightAvailable() // FUNCTION: SHH 0x10d87f20 // FUNCTION: SHH360 0x82ac0868
{
	TSlongMessage lightMessage(0, 0);

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

	if (pPlayer)
		pPlayer->ExecuteScript(TIDStringLiteral("Flashlight_IsPlayerInputAllowed"), 0.0f, &lightMessage);

	if (lightMessage.m_Value == 1)
		return true;

	return false;
}

bool _UI::TUICombatWheelScript::IsRadioAvailable() // FUNCTION: SHH 0x10d87fd0 // FUNCTION: SHH360 0x82abfa08
{
	TVariableDefinition variableDef;

	if (!TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("RadioEnabled"), variableDef))
	{
		Warning(WARNING_LevelDesign, TString("The radio enabled variable '%s' was not found in the Variables.xml file.", TIDStringLiteral("RadioEnabled").ToCharPtr()));
		return false;
	}

	return variableDef.m_bValue;
}

int _UI::TUICombatWheelScript::GetClosestSelectedIndex(int index) const // FUNCTION: SHH 0x10d88190 // FUNCTION: SHH360 0x82abfb88
{
	if (m_dNodeList[index].IsAvailable())
		return index;

	int minDist = COMBATWHEEL_NUM_NODES;
	int closestIndex = -1;

	for (int i = 0; i < COMBATWHEEL_NUM_NODES; ++i)
	{
		if (!m_dNodeList[i].IsAvailable())
			continue;

		int dist = MAbs(index - i);
		int wrapDist = MAbs(index - i - COMBATWHEEL_NUM_NODES);

		if (dist < minDist)
		{
			minDist = dist;
			closestIndex = i;
		}
		if (wrapDist < minDist)
		{
			minDist = wrapDist;
			closestIndex = i;
		}
	}

	return closestIndex;
}int _UI::TUICombatWheelScript::GetSelectedIndex() const // FUNCTION: SHH 0x10d882b0 // FUNCTION: SHH360 0x82abe840
{
#ifndef _XBOX
	if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		TIDString hoverNames[14] = {
			TIDString("CombatWheelHover_Knife"),
			TIDString("CombatWheelHover_Dagger"),
			TIDString("CombatWheelHover_Pipe"),
			TIDString("CombatWheelHover_CrowBar"),
			TIDString("CombatWheelHover_Axe"),
			TIDString("CombatWheelHover_PulaskiAxe"),
			TIDString("CombatWheelHover_Saw"),
			TIDString("CombatWheelHover_HandGun"),
			TIDString("CombatWheelHover_LaserGun"),
			TIDString("CombatWheelHover_ShotGun"),
			TIDString("CombatWheelHover_Rifle"),
			TIDString("CombatWheelHover_HandGun_Upgrade"),
			TIDString("CombatWheelHover_ShotGun_Upgrade"),
			TIDString("CombatWheelHover_Rifle_Upgrade")
		};
		const int numItems = 14;
		int indexMap[14] = { 0, 0, 1, 1, 2, 2, 3, 4, 5, 6, 7, 4, 6, 7 };
		int index = -1;
		for (int i = 0; i < numItems; ++i)
		{
			TUICursorHoverController* pController = static_cast<TUICursorHoverController*>(IUIManager::Instance()->GetController(hoverNames[i]));
			if (pController && pController->IsHovering())
			{
				index = indexMap[i];
				break;
			}
		}
		return index;
	}
	else
#endif
	{
		float x = TGO::GetControl(TCommandId(3), TInputStreamId(INPUT_STREAM_INVALID)) + TGO::GetControl(TCommandId(2), TInputStreamId(INPUT_STREAM_INVALID));
		float y = TGO::GetControl(TCommandId(0), TInputStreamId(INPUT_STREAM_INVALID)) + TGO::GetControl(TCommandId(1), TInputStreamId(INPUT_STREAM_INVALID));
		if (MAbs(x) < 0.1f && MAbs(y) < 0.1f)
		{
			x = TGO::GetControl(TCommandId(0x13), TInputStreamId(INPUT_STREAM_INVALID));
			y = TGO::GetControl(TCommandId(0x14), TInputStreamId(INPUT_STREAM_INVALID));
		}
		if (MAbs(x) < 0.1f && MAbs(y) < 0.1f)
		{
			return -1;
		}

		TVector2 point1(0.0f, 1.0f);
		TVector2 point(x, y);
		point.Normalize();
		float angle = point1 ^ point;
		float degrees = MACos(angle) * 57.29578f;
		if (x < 0.0f)
		{
			degrees = 360.0f - degrees;
		}
		degrees = (float)((int)degrees % 360);
		int sizeofArc = 360 / COMBATWHEEL_NUM_NODES;
		float selection = degrees / (float)sizeofArc;
#ifdef _XBOX
		return (int)(selection + 0.5f) % COMBATWHEEL_NUM_NODES;
#else
		return (int)(selection + 0.5) % COMBATWHEEL_NUM_NODES;
#endif
	}
}

int _UI::TUICombatWheelScript::GetIndexOfWeapon(IInstancePtr<IWeapon> pWeapon) const // FUNCTION: SHH 0x10d88930 // FUNCTION: SHH360 0x82abfc60
{
	if (!pWeapon.GetPtr())
		return -1;

	for (int i = 0; i < COMBATWHEEL_NUM_NODES; ++i)
	{
		if (m_dNodeList[i].GetWeapon() == pWeapon)
			return i;
	}

	return -1;
}

int _UI::TUICombatWheelScript::GetNumberOfActiveNodes() const // FUNCTION: SHH 0x10d88a30 // FUNCTION: SHH360 0x82abfcd0
{
	int count = 0;

	for (int i = 0; i < static_cast<int>(sizeof(m_dNodeList) / sizeof(m_dNodeList[0])); ++i)
	{
		if (m_dNodeList[i].IsAvailable())
			++count;
	}

	return count;
}


void _UI::TUICombatWheelScript::TurnOnWheel(bool bLockOn) // FUNCTION: SHH 0x10d88a90 // FUNCTION: SHH360 0x82ac2108
{
	if (IsWheelActive())
		return;

	if (!ShouldWheelTick())
		return;

	m_bWheelActive = true;
	m_bLockedOn = bLockOn;
	m_currentSelectedIndex = -1;

	ClearNodeList();
	PopulateNodeList();
	UpdateCurrentItemTitle();
	UpdateFlashlight();
	UpdateRadio();

	GetSilentHillScriptInterface()->HealthBar_Activate(0.5f);
	GetSilentHillScriptInterface()->GetManager()->SetInputEnabled(false);
#ifdef _XBOX
	TGO::FreezeGame(true, false, true, false);
#else
	TGO::OverrideFreezeState(true, false, true, false);
#endif

	TUIController* pTurnOnController = GetWheelTurnOnController();
	if (pTurnOnController)
		pTurnOnController->Trigger(0);
}

void _UI::TUICombatWheelScript::TurnOffWheel(bool bEquipSelectedItem) // FUNCTION: SHH 0x10d88b80 // FUNCTION: SHH360 0x82ac2618
{
	ClearInspectionMode();

	m_bWheelActive = false;
#ifndef _XBOX
	m_timeUntilNextDpadPress = 0.5f;
#endif
	m_bLockedOn = false;
	m_wheelButtonHeldElapsed = 0.0f;

	TInputStreamId inputStream = static_cast<TInputStreamId>(GetSilentHillScriptInterface()->GetPlayerInputStream());
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(inputStream, TCommandId(COMBATWHEEL_COMMAND_RELOAD), true);

	GetSilentHillScriptInterface()->GetManager()->SetInputEnabled(true);
#ifdef _XBOX
	TGO::FreezeGame(false, false, false, false);
#else
	TGO::ResumeFreezeState();
#endif

	TurnOffController(m_currentSelectedIndex);

	TUIController* pTurnOffController = GetWheelTurnOffController();
	if (pTurnOffController)
		pTurnOffController->Trigger(0);

	if (bEquipSelectedItem)
	{
		SendEquipMessageToScript(m_currentSelectedIndex, bEquipSelectedItem);
		AnimateSelectedWeapon(m_currentSelectedIndex);
	}
}

void _UI::TUICombatWheelScript::TurnOnController(int nodeIndex) // FUNCTION: SHH 0x10d88c80 // FUNCTION: SHH360 0x82ac1a40
{
	if (nodeIndex < 0 || !m_dNodeList[nodeIndex].IsAvailable())
		return;

	m_dNodeList[nodeIndex].TurnOn();
}

void _UI::TUICombatWheelScript::TurnOffController(int nodeIndex) // FUNCTION: SHH 0x10d88cd0 // FUNCTION: SHH360 0x82ac1a90
{
	if (nodeIndex < 0 || !m_dNodeList[nodeIndex].IsAvailable())
		return;

	m_dNodeList[nodeIndex].TurnOff();
}

void _UI::TUICombatWheelScript::AnimateSelectedWeapon(int nodeIndex) // FUNCTION: SHH 0x10d88d20 // FUNCTION: SHH360 0x82ac1ae0
{
	if (nodeIndex < 0 || !m_dNodeList[nodeIndex].IsAvailable())
		return;

	m_dNodeList[nodeIndex].Select();
}







void _UI::TUICombatWheelScript::SendEquipMessageToScript(int nodeIndex, bool& bAlreadyEquipped) // FUNCTION: SHH 0x10d88d70 // FUNCTION: SHH360 0x82ac0940
{
	if (nodeIndex < 0 || !m_dNodeList[nodeIndex].IsAvailable())
		return;

	TSlongMessage equipMessage(0, m_dNodeList[nodeIndex].GetWeapon()->GetPickupID());

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

	if (pPlayer)
		pPlayer->ExecuteScript(TIDStringLiteral("GUI_EquipEvent"), 0.0f, &equipMessage);

	if (equipMessage.m_Value == -1)
		bAlreadyEquipped = true;
	else
		bAlreadyEquipped = false;
}

void _UI::TUICombatWheelScript::IncrementCurrentWeapon() // FUNCTION: SHH 0x10d88ea0 // FUNCTION: SHH360 0x82ac2200
{
	ClearNodeList();
	PopulateNodeList();

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	bool bDummy = false;

	if (pPlayer)
	{
#ifndef _XBOX
		IAlex* pAlex = rtti_cast<IAlex>(pPlayer);
		if (pAlex)
		{
			char_script_Alex* pAlexScript = rtti_cast<char_script_Alex>(pAlex->m_script);
			if (pAlexScript && pAlexScript->IV.Reloading) return;
		}
#endif
		IWeapon* pCurrentWeapon = rtti_cast<IWeapon>(pPlayer->Inventory()->HeldItem());
		int currentWeaponIndex = GetIndexOfWeapon(pCurrentWeapon);
		int index = currentWeaponIndex + 1;

		for (int i = 0; i < COMBATWHEEL_NUM_NODES; ++i)
		{
			if (index >= COMBATWHEEL_NUM_NODES) index = 0;

			if (m_dNodeList[index].IsAvailable())
			{ SendEquipMessageToScript(index, bDummy); return; }
			else
				++index;
		}
	}

}

void _UI::TUICombatWheelScript::DecrementCurrentWeapon() // FUNCTION: SHH 0x10d89010 // FUNCTION: SHH360 0x82ac2320
{
	ClearNodeList();
	PopulateNodeList();

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	bool bDummy = false;

	if (pPlayer)
	{
#ifndef _XBOX
		IAlex* pAlex = rtti_cast<IAlex>(pPlayer);
		if (pAlex)
		{
			char_script_Alex* pAlexScript = rtti_cast<char_script_Alex>(pAlex->m_script);
			if (pAlexScript && pAlexScript->IV.Reloading) return;
		}
#endif
		IWeapon* pCurrentWeapon = rtti_cast<IWeapon>(pPlayer->Inventory()->HeldItem());
		int currentWeaponIndex = GetIndexOfWeapon(pCurrentWeapon);
		int index = currentWeaponIndex - 1;

		for (int i = 0; i < COMBATWHEEL_NUM_NODES; ++i)
		{
			if (index < 0) index = COMBATWHEEL_NUM_NODES - 1;

			if (m_dNodeList[index].IsAvailable())
			{ SendEquipMessageToScript(index, bDummy); return; }
			else
				--index;
		}
	}

}void _UI::TUICombatWheelScript::SetupNodeList() // FUNCTION: SHH 0x10d89180 // FUNCTION: SHH360 0x82abea10
{
	m_dNodeList[0].Setup("largeknife", TIDStringLiteral("CombatWheel_Knife_Container"), TIDStringLiteral("CombatWheel_Knife_TurnOn"), TIDStringLiteral("CombatWheel_Knife_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[1].Setup("pipe", TIDStringLiteral("CombatWheel_Pipe_Container"), TIDStringLiteral("CombatWheel_Pipe_TurnOn"), TIDStringLiteral("CombatWheel_Pipe_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[4].Setup("pistol", TIDStringLiteral("CombatWheel_HandGun_Container"), TIDStringLiteral("CombatWheel_HandGun_TurnOn"), TIDStringLiteral("CombatWheel_HandGun_TurnOff"), TIDStringLiteral(""), TIDStringLiteral("CombatWheel_HandGun_Ammo"));
	m_dNodeList[2].Setup("axe", TIDStringLiteral("CombatWheel_Axe_Container"), TIDStringLiteral("CombatWheel_Axe_TurnOn"), TIDStringLiteral("CombatWheel_Axe_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[3].Setup("saw", TIDStringLiteral("CombatWheel_Saw_Container"), TIDStringLiteral("CombatWheel_Saw_TurnOn"), TIDStringLiteral("CombatWheel_Saw_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[5].Setup("laser", TIDStringLiteral("CombatWheel_LaserGun_Container"), TIDStringLiteral("CombatWheel_LaserGun_TurnOn"), TIDStringLiteral("CombatWheel_LaserGun_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[7].Setup("rifle", TIDStringLiteral("CombatWheel_Rifle_Container"), TIDStringLiteral("CombatWheel_Rifle_TurnOn"), TIDStringLiteral("CombatWheel_Rifle_TurnOff"), TIDStringLiteral(""), TIDStringLiteral("CombatWheel_Rifle_Ammo"));
	m_dNodeList[6].Setup("shotgun", TIDStringLiteral("CombatWheel_ShotGun_Container"), TIDStringLiteral("CombatWheel_ShotGun_TurnOn"), TIDStringLiteral("CombatWheel_ShotGun_TurnOff"), TIDStringLiteral(""), TIDStringLiteral("CombatWheel_ShotGun_Ammo"));


	m_dNodeList[0].SetupUpgrade(TIDStringLiteral("CombatWheel_Dagger_Container"), TIDStringLiteral("CombatWheel_Dagger_TurnOn"), TIDStringLiteral("CombatWheel_Dagger_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[1].SetupUpgrade(TIDStringLiteral("CombatWheel_CrowBar_Container"), TIDStringLiteral("CombatWheel_CrowBar_TurnOn"), TIDStringLiteral("CombatWheel_CrowBar_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[2].SetupUpgrade(TIDStringLiteral("CombatWheel_PulaskiAxe_Container"), TIDStringLiteral("CombatWheel_PulaskiAxe_TurnOn"), TIDStringLiteral("CombatWheel_PulaskiAxe_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));

	m_dNodeList[4].SetupUpgrade(TIDStringLiteral("CombatWheel_HandGun_Upgrade_Container"), TIDStringLiteral("CombatWheel_HandGun_Upgrade_TurnOn"), TIDStringLiteral("CombatWheel_HandGun_Upgrade_TurnOff"), TIDStringLiteral(""), TIDStringLiteral("CombatWheel_HandGun_Upgrade_Ammo"));
	m_dNodeList[7].SetupUpgrade(TIDStringLiteral("CombatWheel_Rifle_Upgrade_Container"), TIDStringLiteral("CombatWheel_Rifle_Upgrade_TurnOn"), TIDStringLiteral("CombatWheel_Rifle_Upgrade_TurnOff"), TIDStringLiteral(""), TIDStringLiteral("CombatWheel_Rifle_Upgrade_Ammo"));
	m_dNodeList[6].SetupUpgrade(TIDStringLiteral("CombatWheel_ShotGun_Upgrade_Container"), TIDStringLiteral("CombatWheel_ShotGun_Upgrade_TurnOn"), TIDStringLiteral("CombatWheel_ShotGun_Upgrade_TurnOff"), TIDStringLiteral(""), TIDStringLiteral("CombatWheel_ShotGun_Upgrade_Ammo"));
}

void _UI::TUICombatWheelScript::ClearNodeList() // FUNCTION: SHH 0x10d8a580 // FUNCTION: SHH360 0x82ac0a00
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dNodeList) / sizeof(m_dNodeList[0])); ++i)
	{
		m_dNodeList[i].Clear();
	}
}

void _UI::TUICombatWheelScript::PopulateNodeList() // FUNCTION: SHH 0x10d8a5c0 // FUNCTION: SHH360 0x82ac1e30
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

	if (!pPlayer)
		return;


	TVariableDefinition variableDef;

	if (TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("HideAllWeapons"), variableDef))
	{
		if (variableDef.m_bValue)
			return;
	}

	for (int i = 0; i < COMBATWHEEL_NUM_NODES; ++i)
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(pPlayer->Inventory()->FindByName(m_dNodeList[i].GetPickupName()));

		if (!pWeapon)
			continue;

		TArray<TWeaponComponentBase *> dComponents;
		pWeapon->GetComponents("SHVInfo", dComponents);

		if (dComponents.Length() == 0)
			continue;

		TWeaponComponentSHVInfo* pWeaponInfo = rtti_cast<TWeaponComponentSHVInfo>(dComponents[0]);

		if (!pWeaponInfo)
			continue;

		m_dNodeList[i].SetItem(pWeapon, pWeaponInfo);
	}
}

_UI::TUIController* _UI::TUICombatWheelScript::GetWheelTurnOnController() const // FUNCTION: SHH 0x10d8a810 // FUNCTION: SHH360 0x82ac0a50
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("CombatWheel_TurnOn"));
}

_UI::TUIController* _UI::TUICombatWheelScript::GetWheelTurnOffController() const // FUNCTION: SHH 0x10d8a8c0 // FUNCTION: SHH360 0x82ac0b08
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("CombatWheel_TurnOff"));
}

#include "StdDynArray.hpp"
struct IInvestigationFocusPoint;

// FUNCTION: SHH 0x10d8c600 ??1?$IInstancePtr@UIWeapon@@@@QAE@XZ

template IInstancePtr<IWeapon>::~IInstancePtr();
// FUNCTION: SHH 0x10d8c840 ??1?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAE@XZ // FUNCTION: SHH360 0x82ac1b30
template TArray<IInstancePtr<IInvestigationFocusPoint> >::~TArray();
// FUNCTION: SHH 0x10d8c970 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAEXXZ // FUNCTION: SHH360 0x82ac1ba8
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::OnHeapSwitch();
// FUNCTION: SHH 0x10d8c9b0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAEXXZ // FUNCTION: SHH360 0x82ac1bc8
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::OnHeapReset();
// FUNCTION: SHH 0x10d8cbd0 ??_E?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ac1c30

// Explicit instantiations emitted by this unit.
// FUNCTION: SHH 0x10d8c610 ??1?$TArray@UTBlurJitter@@@@UAE@XZ // FUNCTION: SHH360 0x82ac0bc0
template TArray<TBlurJitter>::~TArray();
// FUNCTION: SHH 0x10d8c720 ?OnHeapSwitch@?$TArray@UTBlurJitter@@@@UAEXXZ // FUNCTION: SHH360 0x82ac0c38
template void TArray<TBlurJitter>::OnHeapSwitch();
// FUNCTION: SHH 0x10d8c760 ?OnHeapReset@?$TArray@UTBlurJitter@@@@UAEXXZ // FUNCTION: SHH360 0x82ac0c58
template void TArray<TBlurJitter>::OnHeapReset();
// FUNCTION: SHH 0x10d8cb90 ??_E?$TArray@UTBlurJitter@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ac0cc0

// FUNCTION: SHH 0x10d8cab0 ??$rtti_cast@UTUINonLocalizedTextScreenItem@_UI@@@@YAPAUTUINonLocalizedTextScreenItem@_UI@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82abfd20
template _UI::TUINonLocalizedTextScreenItem* rtti_cast<_UI::TUINonLocalizedTextScreenItem>(TRTTI*);
// FUNCTION: SHH 0x10d8c1a0 ??_GTUICombatWheelScript@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82ac2f40
// FUNCTION: SHH 0x10d8c1e0 ??1TCombatWheelNode@_UI@@QAE@XZ // FUNCTION: SHH360 0x82abf988
// FUNCTION: SHH 0x10d8c010 ??_ETUISilentHillScript@_UI@@UAEPAXI@Z

// Compiler-generated in this object:
// FUNCTION: SHH 0x10d8c2f0 ??1IInvestigationFocusState@@QAE@XZ // FUNCTION: SHH360 0x82ac1c80
// FUNCTION: SHH 0x10d8c560 ?GetTitleTextTag@TWeaponComponentSHVInfo@@QBE?AUTIDString@@XZ // FUNCTION: SHH360 0x82abe578
// FUNCTION: SHH 0x10d8c5b0 ?GetDescriptionTextTag@TWeaponComponentSHVInfo@@QBE?AUTIDString@@XZ // FUNCTION: SHH360 0x82abe598
// FUNCTION: SHH 0x10d8cb20 ??$rtti_cast@UTWeaponComponentSHVInfo@@@@YAPAUTWeaponComponentSHVInfo@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82abfd90

// FUNCTION: SHH360 0x82abe518 ?GetScriptInterface@TUIScript@_UI@@QBAPAUTUIScriptInterface@2@XZ
// FUNCTION: SHH360 0x82abe530 ?GetWeaponInfo@TCombatWheelNode@_UI@@QBAPAUTWeaponComponentSHVInfo@@XZ
// FUNCTION: SHH360 0x82abe538 ?GetPickupName@TCombatWheelNode@_UI@@QBAPBDXZ
// FUNCTION: SHH360 0x82abe540 ?IsWheelLockedOn@TUICombatWheelScript@_UI@@QBA_NXZ
// FUNCTION: SHH360 0x82abe548 ?IsWheelActive@TUICombatWheelScript@_UI@@QBA_NXZ
// FUNCTION: SHH360 0x82abe550 ?InInspectionMode@TUICombatWheelScript@_UI@@QBA_NXZ
// FUNCTION: SHH360 0x82abe568 ?GetRTTIName@TWeaponComponentSHVInfo@@SAPBDXZ
// FUNCTION: SHH360 0x82abe5b8 ?GetInspectionDepth@TWeaponComponentSHVInfo@@QBAMXZ
// FUNCTION: SHH360 0x82abe5c0 ?GetInspectionXRotation@TWeaponComponentSHVInfo@@QBAMXZ
// FUNCTION: SHH360 0x82abe5c8 ?GetInspectionYRotation@TWeaponComponentSHVInfo@@QBAMXZ
// FUNCTION: SHH360 0x82abe5d0 ?GetInspectionZRotation@TWeaponComponentSHVInfo@@QBAMXZ
// FUNCTION: SHH360 0x82abe5e8 ?InvitationActive@IInvestigation@@QAA_NXZ
// FUNCTION: SHH360 0x82abe600 ?PreInvitationActive@IInvestigation@@QAA_NXZ
// FUNCTION: SHH360 0x82abe618 ?IsInviting@IInvestigation@@QAA_NXZ
// FUNCTION: SHH360 0x82abf5f0 ??0?$IInstancePtr@UIWeapon@@@@QAA@H@Z
// FUNCTION: SHH360 0x82abf5f8 ??0?$IInstancePtr@UIWeapon@@@@QAA@PAUIWeapon@@@Z
// FUNCTION: SHH360 0x82abf650 ??0?$IInstancePtr@UIWeapon@@@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82abf660 ??0?$IInstancePtr@UIWeapon@@@@QAA@XZ
// FUNCTION: SHH360 0x82abf670 ??4?$IInstancePtr@UIWeapon@@@@QAAAAU0@PAUIWeapon@@@Z
// FUNCTION: SHH360 0x82abf6c8 ??4?$IInstancePtr@UIWeapon@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82abf6d8 ??1?$IInstancePtr@UIInvestigationFocusPoint@@@@QAA@XZ
// FUNCTION: SHH360 0x82abf6e0 ?GetFirstItem@?$TSList@PAUIInvestigation@@@@QBAABQAUIInvestigation@@XZ
// FUNCTION: SHH360 0x82abf730 ??$?0UIWeapon@@@?$IInstancePtr@UIObject@@@@QAA@ABU?$IInstancePtr@UIWeapon@@@@@Z
// FUNCTION: SHH360 0x82abf740 ??$?8UIWeapon@@U0@@@YA_NABU?$IInstancePtr@UIWeapon@@@@0@Z
// FUNCTION: SHH360 0x82abf790 ?Begin@?$TArray@UTBlurJitter@@@@QAAPAUTBlurJitter@@XZ
// FUNCTION: SHH360 0x82abf798 ?Begin@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAAPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@XZ
// FUNCTION: SHH360 0x82abf7a0 ?Length@?$TArray@UTBlurJitter@@@@QBAHXZ
// FUNCTION: SHH360 0x82abf7a8 ??$DestroyOpt@PAUTBlurJitter@@@detail@opt@@YAXPAUTBlurJitter@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82abf7b0 ?Length@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QBAHXZ
// FUNCTION: SHH360 0x82abf7b8 ??_G?$IInstancePtr@UIInvestigationFocusPoint@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82abf808 ?GetRTTI@TWeaponComponentSHVInfo@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82abfe00 ?End@?$TArray@UTBlurJitter@@@@QAAPAUTBlurJitter@@XZ
// FUNCTION: SHH360 0x82abfe20 ??$Destroy@PAUTBlurJitter@@@opt@@YAXPAUTBlurJitter@@0@Z
// FUNCTION: SHH360 0x82abfe28 ?End@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAAPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@XZ
// FUNCTION: SHH360 0x82abfe40 ??$DestroyOpt@PAU?$IInstancePtr@UIInvestigationFocusPoint@@@@@detail@opt@@YAXPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82ac0178 ?GetRTTIName@TUISilentHillScript@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82ac01c0 ?GetRTTIName@TUICombatWheelScript@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82ac01e0 ?GetRTTI@TUISilentHillScript@_UI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82ac02a8 ?GetRTTI@TUICombatWheelScript@_UI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82ac0d10 ??$Destroy@PAU?$IInstancePtr@UIInvestigationFocusPoint@@@@@opt@@YAXPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@0@Z
// FUNCTION: SHH360 0x82ac1dd0 ??1IInvestigationFocusState_Inspect@@QAA@XZ
// FUNCTION: SHH360 0x82ac2070 ??1TInspectItem@@QAA@XZ
// FUNCTION: SHH360 0x82ac2440 ??_GTInspectItem@@QAAPAXI@Z
// FUNCTION: SHH360 0x82abf6f0 ??$?9UIWeapon@@@@YA_NABU?$IInstancePtr@UIWeapon@@@@H@Z
