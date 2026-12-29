// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
// include: c:\slayer\PC
#include "Slayer\standard\TXMLPropertyFormatter.h"
#include "SHV_SHELL_PopupMessage.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "SHV_SHELL_GameScript.h"
#include "../../SrcCore/GCore/IUIManager.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "GO.h"
#include "CommandManager.h"
// GLOBAL: SHH 0x118f9344
const char* UI_POPUP_MESSAGE_STATES[] = { "Confirmed", "Denied", NULL };
// GLOBAL: SHH 0x118f93bc
const char* UI_POPUP_MESSAGE_TYPES[] = { "Automatic", "Confirmation", "Decision", NULL };
#include "SHV_SHELL_GameScript.h"
// FUNCTION: SHH 0x10db8d30 ??$ClearAndDelete@U?$TArray@PAUTPopupMessageData@@@@@@YAXAAU?$TArray@PAUTPopupMessageData@@@@@Z // FUNCTION: SHH360 0x82add800
template void ClearAndDelete<TArray<TPopupMessageData*> >(TArray<TPopupMessageData*>&);
const char* _UI::TUIControllerPopupMessageTrigger::XML_GetInstName() const // FUNCTION: SHH 0x10db8690 // FUNCTION: SHH360 0x82adb8c0
{
	return "PopupMessageTrigger";
}

// FUNCTION: SHH 0x10db87b0 ??_ETUIControllerPopupMessageTrigger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82adbe98
#ifndef _XBOX
void _UI::TUIPopupMessageScript::OnMapUnload() // FUNCTION: SHH 0x10db6860
{
	ClearOutAllPopups();
}
#endif
#include "SHV_Main.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include <TXMLPropertyFormatter.h>
#include "TXMLPropertyFormatter.hpp"

namespace
{
	const TCommandId COMMAND_UI_UP = TCommandId(40);
	const TCommandId COMMAND_UI_DOWN = TCommandId(41);
	const TCommandId COMMAND_UI_STICK_UP = TCommandId(44);
	const TCommandId COMMAND_UI_STICK_DOWN = TCommandId(45);
	const TCommandId COMMAND_UI_SELECT = TCommandId(46);
	const unsigned char COMMAND_MOUSE_LEFT_CLICK = 79;
}










_UI::TUIPopupMessageScript::TUIPopupMessageScript(_UI::TUIScriptInterface* pScriptInterface) // FUNCTION: SHH 0x10db5880 // FUNCTION: SHH360 0x82add268
	: TUIScript(pScriptInterface), m_pCurrentMessageData(0), m_cooldownBetweenMessages(0.0f)
{
}

_UI::TUIPopupMessageScript::~TUIPopupMessageScript() // FUNCTION: SHH 0x10db5900 // FUNCTION: SHH360 0x82add480
{

}

bool _UI::TUIPopupMessageScript::IsActive() const // FUNCTION: SHH 0x10db5960 // FUNCTION: SHH360 0x82adbde0
{
	if (GetCurrentPopupMessage())
		return true;

	return m_dPopupMessageDataList.Length() > 0;
}

bool _UI::TUIPopupMessageScript::IsCurrent(TIDString textTag) const // FUNCTION: SHH 0x10db59a0 // FUNCTION: SHH360 0x82adb7b8
{
	if (!GetCurrentPopupMessage())
		return false;

	return GetCurrentPopupMessage()->textTag == textTag;
}

bool _UI::TUIPopupMessageScript::IsInQueue(TIDString textTag) const // FUNCTION: SHH 0x10db5a90 // FUNCTION: SHH360 0x82adc020
{
	for (int i = 0; i < m_dPopupMessageDataList.Length(); ++i)
	{
		if (m_dPopupMessageDataList[i]->textTag == textTag)
			return true;
	}

	return false;
}

TPopupMessageData* _UI::TUIPopupMessageScript::GetPopupMessage(TIDString textTag) const // FUNCTION: SHH 0x10db5bb0 // FUNCTION: SHH360 0x82adc130
{
	if (GetCurrentPopupMessage())
	{
		if (GetCurrentPopupMessage()->textTag == textTag)
			return GetCurrentPopupMessage();
	}

	for (int i = 0; i < m_dPopupMessageDataList.Length(); ++i)
	{
		if (m_dPopupMessageDataList[i]->textTag == textTag)
			return m_dPopupMessageDataList[i];
	}

	return NULL;
}


void _UI::TUIPopupMessageScript::TickCurrentPopupMessage(float elapsed) // FUNCTION: SHH 0x10db5da0 // FUNCTION: SHH360 0x82adda90
{
	TPopupMessageData* pPopupMessage = GetCurrentPopupMessage();

	if (!pPopupMessage)
		return;

	if (pPopupMessage->activeTime > 0.0)
	{
		pPopupMessage->activeTime -= elapsed;

		if (pPopupMessage->activeTime <= 0.0)
			EndCurrentPopupMessage(false);
	}
}


void _UI::TUIPopupMessageScript::CheckCurrentPopupInput() // FUNCTION: SHH 0x10db5e10 // FUNCTION: SHH360 0x82addad0
{
	TPopupMessageData* pCurrentPopupMessage = GetCurrentPopupMessage();
	if (!pCurrentPopupMessage)
		return;

	TInputStreamId inputStream = static_cast<TInputStreamId>(GetScriptInterface()->GetPlayerInputStream());
#ifndef _XBOX
	TUICursorHoverController* pHoverYes = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessageHover_Yes"));
	TUICursorHoverController* pHoverNo = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessageHover_No"));
#endif
	if (pCurrentPopupMessage->eType != PopupType_Automatic)
	{
#ifdef _XBOX
		if (TGO::GetButton(COMMAND_UI_SELECT, inputStream, true))
#else
		if (TGO::GetButton(COMMAND_UI_SELECT, inputStream, true) || ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && TGO::GetButton(COMMAND_MOUSE_LEFT_CLICK, inputStream, false) && (pCurrentPopupMessage->eType == PopupType_Confirmation || (pHoverNo && pHoverNo->IsHovering()) || (pHoverYes && pHoverYes->IsHovering()))))
#endif
			EndCurrentPopupMessage(false);
	}
#ifdef _XBOX
	if (pCurrentPopupMessage->eType == PopupType_Decision && pCurrentPopupMessage->eState == PopupState_Confirmed &&
		(TGO::GetButton(COMMAND_UI_DOWN, inputStream, true) || TGO::GetButton(COMMAND_UI_STICK_DOWN, inputStream, true)))
	{
		pCurrentPopupMessage->eState = PopupState_Denied;
		TurnYesOff();
		TurnNoOn();
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Vertical_Sound"));
		if (pController) pController->Trigger(0);
	}
	else if (pCurrentPopupMessage->eType == PopupType_Decision && pCurrentPopupMessage->eState == PopupState_Denied &&
		(TGO::GetButton(COMMAND_UI_UP, inputStream, true) || TGO::GetButton(COMMAND_UI_STICK_UP, inputStream, true)))
	{
		pCurrentPopupMessage->eState = PopupState_Confirmed;
		TurnYesOn();
		TurnNoOff();
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Vertical_Sound"));
		if (pController) pController->Trigger(0);
	}
#else
	if (pCurrentPopupMessage->eType == PopupType_Decision)
	{
		if (pCurrentPopupMessage->eState == PopupState_Confirmed)
		{
			if (TGO::GetButton(COMMAND_UI_DOWN, inputStream, true) || TGO::GetButton(COMMAND_UI_STICK_DOWN, inputStream, true))
			{
				pCurrentPopupMessage->eState = PopupState_Denied; TurnYesOff(); TurnNoOn();
				TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Vertical_Sound"));
				if (pController) pController->Trigger(0);
			}
			else if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && pHoverNo && pHoverNo->IsHovering()) { pCurrentPopupMessage->eState = PopupState_Denied; TurnYesOff(); TurnNoOn(); }
		}
		else if (pCurrentPopupMessage->eState == PopupState_Denied)
		{
			if (TGO::GetButton(COMMAND_UI_UP, inputStream, true) || TGO::GetButton(COMMAND_UI_STICK_UP, inputStream, true))
			{
				pCurrentPopupMessage->eState = PopupState_Confirmed; TurnYesOn(); TurnNoOff();
				TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Vertical_Sound"));
				if (pController) pController->Trigger(0);
			}
			else if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && pHoverYes && pHoverYes->IsHovering()) { pCurrentPopupMessage->eState = PopupState_Confirmed; TurnYesOn(); TurnNoOff(); }
		}
	}
#endif
}

void _UI::TUIPopupMessageScript::Tick(float elapsed) // FUNCTION: SHH 0x10db6350 // FUNCTION: SHH360 0x82ade168
{
	if (GetCurrentPopupMessage())
	{
		TickCurrentPopupMessage(elapsed);
		CheckCurrentPopupInput();
	}
	else
	{
		if (m_dPopupMessageDataList.Length() > 0)
		{
			m_cooldownBetweenMessages -= elapsed;
			if (m_cooldownBetweenMessages > 0.0)
				return;

			StartPopupMessage();
		}
	}
}


void _UI::TUIPopupMessageScript::ForceRender() // FUNCTION: SHH 0x10db63d0 // FUNCTION: SHH360 0x82adc2b8
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessageContainer"));

	if (pScreenItem)
	{
		pScreenItem->Render();
		pScreenItem->RenderChildren();
	}
}

void _UI::TUIPopupMessageScript::QueueMessage(const TPopupMessageData& popupData, bool bForceAsCurrent) // FUNCTION: SHH 0x10db6490 // FUNCTION: SHH360 0x82ade2b0
{
	if (GetCurrentPopupMessage() && bForceAsCurrent)
	{
		TurnOffPopupUI();

		if (m_pCurrentMessageData->bDisableInput)
			GetScriptInterface()->GetManager()->SetInputEnabled(true);

		m_dPopupMessageDataList.InsertAtIndex(0, m_pCurrentMessageData);
		m_dPopupMessageDataList.InsertAtIndex(0, new TPopupMessageData(popupData));

		m_pCurrentMessageData = NULL;
		return;
	}


	m_dPopupMessageDataList.Add(new TPopupMessageData(popupData));
}

void _UI::TUIPopupMessageScript::StartPopupMessage() // FUNCTION: SHH 0x10db65b0 // STUB: SHH360 0x82addc70 // TArray::Front expands here, the prototype calls its checked implementation.
{
	TPopupMessageData* pPopupData = m_pCurrentMessageData;


	if (pPopupData) return;
#ifdef _XBOX
	m_pCurrentMessageData = m_dPopupMessageDataList.Front();
#else
	m_pCurrentMessageData = m_dPopupMessageDataList[0];
#endif

	m_dPopupMessageDataList.Remove(0);

	TurnOnPopupUI();
	if (m_pCurrentMessageData->bDisableInput)
	{
		GetScriptInterface()->GetManager()->SetInputEnabled(false);
	}
	if (m_pCurrentMessageData->bPauseGame)
		if (!TGO::IsGameFrozen())
			TGO::OverrideFreezeState(true, true, true, false);
		else
			m_pCurrentMessageData->bPauseGame = false;
}

void _UI::TUIPopupMessageScript::RemoveMessage(TIDString textTag) // FUNCTION: SHH 0x10db6660 // FUNCTION: SHH360 0x82addd48
{
	if (GetCurrentPopupMessage())
	{
		if (GetCurrentPopupMessage()->textTag == textTag)
		{
			EndCurrentPopupMessage(false);
			return;
		}
	}

	for (int i = 0; i < m_dPopupMessageDataList.Length(); ++i)
	{
		if (m_dPopupMessageDataList[i]->textTag == textTag)
		{
			m_dPopupMessageDataList.Remove(i);
			return;
		}
	}
}

void _UI::TUIPopupMessageScript::ClearOutAllPopups() // FUNCTION: SHH 0x10db6830 // FUNCTION: SHH360 0x82addee8
{
	ClearAndDelete(m_dPopupMessageDataList);

	EndCurrentPopupMessage(true);
}

void _UI::TUIPopupMessageScript::TurnOnPopupUI() // FUNCTION: SHH 0x10db6880 // FUNCTION: SHH360 0x82add4c8
{
	TPopupMessageData* pPopupData = m_pCurrentMessageData;

	if (!pPopupData)
		return;

	TUIController* pController = GetPopupActivateController();

	if (pController)
		pController->Trigger(0);

	TUIWordWrappedTextScreenItem* pTextScreenItem = GetTextScreenItem();

	if (pTextScreenItem)
		pTextScreenItem->SetText(pPopupData->textTag);

	TUITextScreenItem* pButtonTextScreenItem = GetButtonTextScreenItem();

	if (pPopupData->eType == PopupType_Automatic)
	{
		DeactivateDecisionContainer();
		DeactivateButtonPrompt();
	}
	else if (pPopupData->eType == PopupType_Confirmation)
	{
		DeactivateDecisionContainer();
		ActivateButtonPrompt();

		if (pButtonTextScreenItem)
			pButtonTextScreenItem->SetText(TIDStringLiteral("IDS_SHELL_OK"));
	}
	else if (pPopupData->eType == PopupType_Decision)
	{
		ActivateDecisionContainer();
#ifdef _XBOX
		ActivateButtonPrompt();
		if (pButtonTextScreenItem)
			pButtonTextScreenItem->SetText(TIDStringLiteral("IDS_SHELL_SELECT"));
#else
		DeactivateButtonPrompt();
#endif

		if (pPopupData->eState == PopupState_Confirmed)
			TurnYesOn();
		else if (pPopupData->eState == PopupState_Denied)
			TurnNoOn();
	}


#ifndef _XBOX
	if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && pPopupData->eType != PopupType_Automatic)
	{
		unk030 = static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled();
		IUIManager::Instance()->EnableCursor();
	}
#endif
}

void _UI::TUIPopupMessageScript::TurnOffPopupUI() // FUNCTION: SHH 0x10db6a60 // FUNCTION: SHH360 0x82add658
{
	TPopupMessageData* pPopupData = m_pCurrentMessageData;

	if (!pPopupData)
		return;
#ifndef _XBOX
	if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && pPopupData->eType != PopupType_Automatic && !unk030) IUIManager::Instance()->DisableCursor();
#endif
	TUIController* pController = GetPopupDeactivateController();

	if (pController)
		pController->Trigger(0);

	if (pPopupData->eState == PopupState_Confirmed)
	{
		TurnYesOff();
	}
	else if (pPopupData->eState == PopupState_Denied)
	{
		TurnNoOff();
	}

	m_cooldownBetweenMessages = 0.35f;
}

void _UI::TUIPopupMessageScript::SendTriggers() // FUNCTION: SHH 0x10db6b30 // FUNCTION: SHH360 0x82adc398
{
	TPopupMessageData* pPopupData = GetCurrentPopupMessage();

	if (!pPopupData)
		return;

	TUIController* pController = NULL;

	if (pPopupData->eState == PopupState_Confirmed)
	{
		pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(GetScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetName())->GetController(pPopupData->triggerOnConfirmed));

		if (!pPopupData->triggerScriptOnConfirmed.IsEmpty())
			GetScriptInterface()->CallScript(pPopupData->triggerScriptOnConfirmed, pPopupData->triggerScriptMessageOnConfirmed);
	}
	else
	{
		pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(GetScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetName())->GetController(pPopupData->triggerOnDenied));

		if (!pPopupData->triggerScriptOnDenied.IsEmpty())
			GetScriptInterface()->CallScript(pPopupData->triggerScriptOnDenied, pPopupData->triggerScriptMessageOnDenied);
	}

	if (pController)
		pController->Trigger(NULL);
}

void _UI::TUIPopupMessageScript::EndCurrentPopupMessage(bool bIgnoreTriggers) // FUNCTION: SHH 0x10db6e40 // FUNCTION: SHH360 0x82add6e8
{


	TPopupMessageData* pPopupData = m_pCurrentMessageData;


	if (!pPopupData)
		return;
	TurnOffPopupUI();
	if (m_pCurrentMessageData->bDisableInput)
		GetScriptInterface()->GetManager()->SetInputEnabled(true);

	TUIControllerInputListener::SetTimeUntilNextScane(0.5f);

	if (m_pCurrentMessageData->bPauseGame)
		TGO::ResumeFreezeState();

	if (!bIgnoreTriggers)
		SendTriggers();

	delete m_pCurrentMessageData;
	m_pCurrentMessageData = 0;
}

void _UI::TUIPopupMessageScript::AdjustMessageTime(TIDString textTag, float newTime) // FUNCTION: SHH 0x10db6f20 // FUNCTION: SHH360 0x82adc510
{
	TPopupMessageData* pPopupData = GetPopupMessage(textTag);

	if (pPopupData)
		pPopupData->activeTime = newTime;
}

void _UI::TUIPopupMessageScript::ActivateDecisionContainer() // FUNCTION: SHH 0x10db6fa0 // FUNCTION: SHH360 0x82adc560
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessage_DecisionContainer"));
	if (pScreenItem)
		pScreenItem->SetVisible(true);
}


void _UI::TUIPopupMessageScript::DeactivateDecisionContainer() // FUNCTION: SHH 0x10db7050 // FUNCTION: SHH360 0x82adc628
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessage_DecisionContainer"));
	if (pScreenItem)
		pScreenItem->SetVisible(false);
}


void _UI::TUIPopupMessageScript::ActivateButtonPrompt() // FUNCTION: SHH 0x10db7100 // FUNCTION: SHH360 0x82adc6f0
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessage_ButtonPrompt"));
	if (pScreenItem)
		pScreenItem->SetVisible(true);
}


void _UI::TUIPopupMessageScript::DeactivateButtonPrompt() // FUNCTION: SHH 0x10db71b0 // FUNCTION: SHH360 0x82adc7b8
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessage_ButtonPrompt"));
	if (pScreenItem)
		pScreenItem->SetVisible(false);
}


void _UI::TUIPopupMessageScript::TurnYesOn() // FUNCTION: SHH 0x10db7260 // FUNCTION: SHH360 0x82adc880
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessage_YesOn"));
	if (pController)
		pController->Trigger(0);
}


void _UI::TUIPopupMessageScript::TurnYesOff() // FUNCTION: SHH 0x10db7320 // FUNCTION: SHH360 0x82adc950
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessage_YesOff"));
	if (pController)
		pController->Trigger(0);
}


void _UI::TUIPopupMessageScript::TurnNoOn() // FUNCTION: SHH 0x10db73e0 // FUNCTION: SHH360 0x82adca20
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessage_NoOn"));
	if (pController)
		pController->Trigger(0);
}


void _UI::TUIPopupMessageScript::TurnNoOff() // FUNCTION: SHH 0x10db74a0 // FUNCTION: SHH360 0x82adcaf0
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessage_NoOff"));
	if (pController)
		pController->Trigger(0);
}


_UI::TUIWordWrappedTextScreenItem* _UI::TUIPopupMessageScript::GetTextScreenItem() const // FUNCTION: SHH 0x10db7560 // FUNCTION: SHH360 0x82adcbc0
{
	return rtti_cast<TUIWordWrappedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessageText"));
}

_UI::TUITextScreenItem* _UI::TUIPopupMessageScript::GetButtonTextScreenItem() const // FUNCTION: SHH 0x10db7610 // FUNCTION: SHH360 0x82adcc78
{
	return rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessage_Button_Text"));
}

_UI::TUIController* _UI::TUIPopupMessageScript::GetPopupActivateController() const // FUNCTION: SHH 0x10db76c0 // FUNCTION: SHH360 0x82adcd30
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessageActivate"));
}

_UI::TUIController* _UI::TUIPopupMessageScript::GetPopupDeactivateController() const // FUNCTION: SHH 0x10db7770 // FUNCTION: SHH360 0x82adcde8
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessageDeactivate"));
}






_UI::TUIControllerPopupMessageTrigger::TUIControllerPopupMessageTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x10db7820 // FUNCTION: SHH360 0x82adb850
	: TUIController(pParent, pScreen), m_eStartState(PopupState_Denied), m_ePopupType(PopupType_Decision), m_activeTime(-1.0f)
{
}

_UI::TUIControllerPopupMessageTrigger::~TUIControllerPopupMessageTrigger() // FUNCTION: SHH 0x10db78d0 // FUNCTION: SHH360 0x82adb8f0
{

}

void _UI::TUIControllerPopupMessageTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10db7950 // FUNCTION: SHH360 0x82ade3d8
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("TextTag", m_messageTextTag);
	f.XML_Attr("TriggerOnConfirmed", m_triggerOnConfirmed);
	f.XML_Attr("TriggerOnDenied", m_triggerOnDenied);
	f.XML_Attr("ActiveTime", m_activeTime);
	f.XML_EnumAttr("PopupType", reinterpret_cast<int&>(m_ePopupType), UI_POPUP_MESSAGE_TYPES);
	f.XML_EnumAttr("StartState", reinterpret_cast<int&>(m_eStartState), UI_POPUP_MESSAGE_STATES);
}

void _UI::TUIControllerPopupMessageTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x10db7a00 // FUNCTION: SHH360 0x82adb948
{
	TUIController::Trigger(pCaller);

	TPopupMessageData popupData;
	popupData.textTag = m_messageTextTag;
	popupData.triggerOnConfirmed = m_triggerOnConfirmed;
	popupData.triggerOnDenied = m_triggerOnDenied;
	popupData.activeTime = m_activeTime;
	popupData.eState = m_eStartState;
	popupData.eType = m_ePopupType;
	if (TManager_SilentHill::GameMode() == GAMEMODE_Shell) { if (ISilentHillShellManager::GetSingleton()) static_cast<ISilentHillShellManager*>(ISilentHillShellManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_Queue(popupData, false); }
	else if (ISilentHillUIManager::GetSingleton()) static_cast<ISilentHillUIManager*>(ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_Queue(popupData, false);
}

// FUNCTION: SHH 0x10db8650 ??_GTUIPopupMessageScript@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82adda20
// FUNCTION: SHH 0x10db90b0 ?Insert@?$TArray@PAUTPopupMessageData@@@@QAEPAPAUTPopupMessageData@@PAPAU2@ABQAU2@@Z // FUNCTION: SHH360 0x82ade008

// FUNCTION: SHH 0x10db87f0 ??0?$TArray@PAUTPopupMessageData@@@@QAE@XZ // FUNCTION: SHH360 0x82adba40
// FUNCTION: SHH 0x10db8870 ??1?$TArray@PAUTPopupMessageData@@@@UAE@XZ // FUNCTION: SHH360 0x82adcea0
// FUNCTION: SHH 0x10db8960 ?OnHeapSwitch@?$TArray@PAUTPopupMessageData@@@@UAEXXZ // FUNCTION: SHH360 0x82adba98
// FUNCTION: SHH 0x10db89a0 ?OnHeapReset@?$TArray@PAUTPopupMessageData@@@@UAEXXZ // FUNCTION: SHH360 0x82adcf18
// FUNCTION: SHH 0x10db8a60 ?Add@?$TArray@PAUTPopupMessageData@@@@QAEHABQAUTPopupMessageData@@@Z // FUNCTION: SHH360 0x82addf28
// FUNCTION: SHH 0x10db8bc0 ?InsertAtIndex@?$TArray@PAUTPopupMessageData@@@@QAEXHABQAUTPopupMessageData@@@Z // FUNCTION: SHH360 0x82ade218
// FUNCTION: SHH 0x10db8cc0 ?Remove@?$TArray@PAUTPopupMessageData@@@@QAE_NH@Z // FUNCTION: SHH360 0x82add7a0
// FUNCTION: SHH 0x10db8e10 ??_G?$TArray@PAUTPopupMessageData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82adcf80
// FUNCTION: SHH 0x10db8e50 ?Clear@?$TArray@PAUTPopupMessageData@@@@QAEXXZ // FUNCTION: SHH360 0x82adcfd0
// FUNCTION: SHH 0x10db8ed0 ?At@?$TArray@PAUTPopupMessageData@@@@QAEAAPAUTPopupMessageData@@H@Z // FUNCTION: SHH360 0x82adbaf0
// FUNCTION: SHH 0x10db8fc0 ?At@?$TArray@PAUTPopupMessageData@@@@QBEABQAUTPopupMessageData@@H@Z // FUNCTION: SHH360 0x82adbb78
// FUNCTION: SHH 0x10db9370 ?Erase@?$TArray@PAUTPopupMessageData@@@@QAEXPAPAUTPopupMessageData@@0@Z // FUNCTION: SHH360 0x82add018
// FUNCTION: SHH 0x10db9450 ?Expand@?$TArray@PAUTPopupMessageData@@@@AAEXH@Z // FUNCTION: SHH360 0x82add978
// FUNCTION: SHH 0x10db94f0 ?MoveToNewBuffer@?$TArray@PAUTPopupMessageData@@@@AAEXXZ // FUNCTION: SHH360 0x82add0c0
// FUNCTION: SHH 0x10db95a0 ?SetAllocLength@?$TArray@PAUTPopupMessageData@@@@QAEXH@Z // FUNCTION: SHH360 0x82add150
// FUNCTION: SHH 0x10db9750 ?Allocate@?$TArray@PAUTPopupMessageData@@@@CAPAPAUTPopupMessageData@@H@Z // FUNCTION: SHH360 0x82adbc08
// FUNCTION: SHH 0x10db7b00 static ValidateName // FUNCTION: SHH360 0x82adb6d0 static ValidateName

template TArray<TPopupMessageData*>::TArray();
template TArray<TPopupMessageData*>::~TArray();
template void TArray<TPopupMessageData*>::OnHeapSwitch();
template void TArray<TPopupMessageData*>::OnHeapReset();
template int TArray<TPopupMessageData*>::Add(TPopupMessageData* const&);
template void TArray<TPopupMessageData*>::InsertAtIndex(int, TPopupMessageData* const&);
template bool TArray<TPopupMessageData*>::Remove(int);
template void TArray<TPopupMessageData*>::Clear();
template TPopupMessageData*& TArray<TPopupMessageData*>::At(int);
template TPopupMessageData* const& TArray<TPopupMessageData*>::At(int)const ;
template void TArray<TPopupMessageData*>::Erase(TPopupMessageData**, TPopupMessageData**);
template void TArray<TPopupMessageData*>::Expand(int);
template void TArray<TPopupMessageData*>::MoveToNewBuffer();
template void TArray<TPopupMessageData*>::SetAllocLength(int);
template TPopupMessageData** TArray<TPopupMessageData*>::Allocate(int);

// FUNCTION: SHH360 0x82adb7a0 ?SetTimeUntilNextScane@TUIControllerInputListener@_UI@@SAXM@Z
// FUNCTION: SHH360 0x82adb7b0 ?GetCurrentPopupMessage@TUIPopupMessageScript@_UI@@QBAPAUTPopupMessageData@@XZ
// FUNCTION: SHH360 0x82adb8d0 ?GetRTTIName@TUIControllerPopupMessageTrigger@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82adbab8 ?Length@?$TArray@PAUTPopupMessageData@@@@QBAHXZ
// FUNCTION: SHH360 0x82adbac0 ?IsPtrType@?$type_utils@PAUTPopupMessageData@@@@SA_NXZ
// FUNCTION: SHH360 0x82adbac8 ?IsInGlobalHeap@?$type_utils@PAUTPopupMessageData@@@@SA_NPBUTPopupMessageData@@@Z
// FUNCTION: SHH360 0x82adbad0 ?Begin@?$TArray@PAUTPopupMessageData@@@@QAAPAPAUTPopupMessageData@@XZ
// FUNCTION: SHH360 0x82adbad8 ?End@?$TArray@PAUTPopupMessageData@@@@QAAPAPAUTPopupMessageData@@XZ
// FUNCTION: SHH360 0x82adbc00 ?Capacity@?$TArray@PAUTPopupMessageData@@@@QBAHXZ
// FUNCTION: SHH360 0x82adbc30 ??$DestroyOpt@PAPAUTPopupMessageData@@@detail@opt@@YAXPAPAUTPopupMessageData@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82adbc38 ??$MoveBackwardsOpt@PAUTPopupMessageData@@@detail@opt@@YAXPAPAUTPopupMessageData@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82adbc60 ??$UninitializedCopyOpt@PAPAUTPopupMessageData@@PAPAU1@@detail@opt@@YAXPAPAUTPopupMessageData@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82adbc88 ??$MoveOpt@PAUTPopupMessageData@@@detail@opt@@YAXPAPAUTPopupMessageData@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82adbca8 ?GetRTTI@TUIControllerPopupMessageTrigger@_UI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82adbe10 ??_GTPopupMessageData@@QAAPAXI@Z
// FUNCTION: SHH360 0x82adbf98 ??A?$TArray@PAUTPopupMessageData@@@@QAAAAPAUTPopupMessageData@@H@Z
// FUNCTION: SHH360 0x82adbfa0 ??A?$TArray@PAUTPopupMessageData@@@@QBAABQAUTPopupMessageData@@H@Z
// FUNCTION: SHH360 0x82adbfa8 ??$Destroy@PAPAUTPopupMessageData@@@opt@@YAXPAPAUTPopupMessageData@@0@Z
// FUNCTION: SHH360 0x82adbfb0 ??$MoveBackwards@PAPAUTPopupMessageData@@PAPAU1@@opt@@YAXPAPAUTPopupMessageData@@00@Z
// FUNCTION: SHH360 0x82adbfd8 ??$UninitializedCopy@PAPAUTPopupMessageData@@PAPAU1@@opt@@YAXPAPAUTPopupMessageData@@00@Z
// FUNCTION: SHH360 0x82adc000 ??$Move@PAPAUTPopupMessageData@@PAPAU1@@opt@@YAXPAPAUTPopupMessageData@@00@Z
// FUNCTION: SHH360 0x82add328 ?GetRTTIName@TUIPopupMessageScript@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82add348 ?GetRTTI@TUIPopupMessageScript@_UI@@SA?AUTTypeInfoPrim@@XZ
