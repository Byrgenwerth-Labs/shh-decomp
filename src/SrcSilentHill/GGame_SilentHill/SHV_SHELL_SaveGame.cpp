#include "SHV_SHELL_SaveGame.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../Slayer/StdOS/StdGlobalSessionStorage.h"
#include "SHV_Main.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "SHV_AchievementSystem.h"
namespace
{
#ifndef _XBOX
	const float POPUP_MESSAGE_DURATION = 3.5f;
#endif
	const float ATTRACT_MODE_COUNTDOWN = 30.0f;
	const float TIME_UNTIL_CAN_END_ATTRACT = 2.0f;
}
// include: c:\slayer\PC\Slayer\StdOs
void GetTextTagNameFromLevelName(TIDString& textTag, const TString& levelName) // FUNCTION: SHH 0x10dc1920 // FUNCTION: SHH360 0x82ae4228
{
	if (StrICmp(levelName.GetBufPtr(), "M01_Nightmare") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_ONE");
	else if (StrICmp(levelName.GetBufPtr(), "M02_SGTown1") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TWO");
	else if (StrICmp(levelName.GetBufPtr(), "M03_Alex1") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_THREE");
	else if (StrICmp(levelName.GetBufPtr(), "M04_SGTown2") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOUR");
	else if (StrICmp(levelName.GetBufPtr(), "M05_Hotel") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FIVE");
	else if (StrICmp(levelName.GetBufPtr(), "M06_SGTown3") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_SIX");
	else if (StrICmp(levelName.GetBufPtr(), "M06_SGTown3b") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_SIX_B");
	else if (StrICmp(levelName.GetBufPtr(), "M07_Descent") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_SEVEN");
	else if (StrICmp(levelName.GetBufPtr(), "M08_SGTown4") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_EIGHT");
	else if (StrICmp(levelName.GetBufPtr(), "M08B_SGTown4") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_EIGHT_B");
	else if (StrICmp(levelName.GetBufPtr(), "M09_Alex2") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_NINE");
	else if (StrICmp(levelName.GetBufPtr(), "M10A_SHTown1") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TEN");
	else if (StrICmp(levelName.GetBufPtr(), "M10B_SHTown2") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TEN");
	else if (StrICmp(levelName.GetBufPtr(), "M11_Prison") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_ELEVEN");
	else if (StrICmp(levelName.GetBufPtr(), "M12_SHTown3") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TWELVE");
	else if (StrICmp(levelName.GetBufPtr(), "M13_Church") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_THIRTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "M14_Lair") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "m15_010_010") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "m15_020") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "m15_030_010") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "m15_040") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "m15_045_010") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "m15_060") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (levelName.IsEmpty())
		textTag = TIDStringLiteral("IDS_SHELL_EMPTY_MISSION");
	else
		textTag = TIDStringLiteral("IDS_SHELL_UNKNOWN_MISSION");
}

void GetDescTagNameFromLevelName(TIDString& textTag, const TString& levelName) // FUNCTION: SHH 0x10dc2490 // FUNCTION: SHH360 0x82ae45a8
{
	if (StrICmp(levelName.GetBufPtr(), "M01_Nightmare") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_ONE_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M02_SGTown1") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TWO_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M03_Alex1") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_THREE_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M04_SGTown2") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOUR_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M05_Hotel") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FIVE_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M06_SGTown3") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_SIX_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M06_SGTown3b") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_SIX_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M07_Descent") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_SEVEN_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M08_SGTown4") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_EIGHT_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M08B_SGTown4") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_EIGHT_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M09_Alex2") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_NINE_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M10A_SHTown1") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TEN_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M10B_SHTown2") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TEN_B_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M11_Prison") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_ELEVEN_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M12_SHTown3") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TWELVE_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M13_Church") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_THIRTEEN_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M14_Lair") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN_DESC");
	else if (levelName.IsEmpty())
		textTag = TIDStringLiteral("IDS_SHELL_EMPTY_MISSION");
	else
		textTag = TIDStringLiteral("IDS_SHELL_UNKNOWN_MISSION_DESC");
}

void ConvertDateTimeToString(const Sessions::TSessionDateTime& dateTime, TString& dateTimeString) // FUNCTION: SHH 0x10dc2d40 // FUNCTION: SHH360 0x82ae33a8
{
	if (dateTime.year == 0)
		return;

	const char* pszAMPM;
	if (dateTime.hour < 12)
		pszAMPM = "a.m.";
	else
		pszAMPM = "p.m.";

	unsigned char hour;
	if (dateTime.hour == 0)
		hour = 12;
	else if (dateTime.hour > 12)
		hour = dateTime.hour - 12;
	else
		hour = dateTime.hour;

	if (dateTime.minute < 10)
		dateTimeString = TString("%d/%d/%d  %d:0%d %s", dateTime.month, dateTime.day, dateTime.year, hour, dateTime.minute, pszAMPM);
	else
		dateTimeString = TString("%d/%d/%d  %d:%d %s", dateTime.month, dateTime.day, dateTime.year, hour, dateTime.minute, pszAMPM);
}






























































#include "SHV_TSilentHillLoadSaveInterface.h"
#include "SHV_SHELL_GameScript.h"
#define QUEUE_POPUP_MESSAGE(textTagName, time, type, startState, scriptOnConfirmed, scriptOnDenied, messageOnConfirmed, messageOnDenied) { TPopupMessageData popupMessage; popupMessage.textTag = TIDStringLiteral(textTagName); popupMessage.activeTime = time; popupMessage.eType = type; popupMessage.eState = startState; popupMessage.triggerScriptOnConfirmed = TIDStringLiteral(scriptOnConfirmed); popupMessage.triggerScriptOnDenied = TIDStringLiteral(scriptOnDenied); popupMessage.triggerScriptMessageOnConfirmed = TIDStringLiteral(messageOnConfirmed); popupMessage.triggerScriptMessageOnDenied = TIDStringLiteral(messageOnDenied); GetSilentHillScriptInterface()->PopupMessage_Queue(popupMessage, false); ResetPopupTimer(); }

#include "CommandManager.h"
namespace
{
	const TCommandId COMMAND_UI_LEFT = TCommandId(38);
	const TCommandId COMMAND_UI_RIGHT = TCommandId(39);
	const TCommandId COMMAND_UI_UP = TCommandId(40);
	const TCommandId COMMAND_UI_DOWN = TCommandId(41);
	const TCommandId COMMAND_UI_SELECT = TCommandId(46);
	const TCommandId COMMAND_UI_BACK = TCommandId(49);
	const TCommandId COMMAND_UI_X = TCommandId(54);
	const TCommandId COMMAND_UI_Y = TCommandId(55);
}

void _UI::TCheatCodeChecker::Update() // FUNCTION: SHH 0x10dc2f00 // FUNCTION: SHH360 0x82ae6340
{
	if (IsEntered())
		return;

	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputStream(static_cast<TInputStreamId>(m_inputStream)))
		return;

	if (TGO::GetButton(static_cast<TCommandId>(m_dCheatStack[0]), static_cast<TInputStreamId>(m_inputStream), true))
	{
		m_dCheatStack.Remove(0);
	}
	else if (TGO::GetButton(COMMAND_UI_DOWN, static_cast<TInputStreamId>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_UP, static_cast<TInputStreamId>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_LEFT, static_cast<TInputStreamId>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_RIGHT, static_cast<TInputStreamId>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_SELECT, static_cast<TInputStreamId>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_BACK, static_cast<TInputStreamId>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_X, static_cast<TInputStreamId>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_Y, static_cast<TInputStreamId>(m_inputStream), true))
	{
		m_bFailed = true;
	}
}


void _UI::TUISaveGameScript::StartLoadGame() // FUNCTION: SHH 0x10dc47d0 // FUNCTION: SHH360 0x82ae3600
{
	if (m_eSaveGameState == SaveGameState_Loading)
		return;

	int currentDeviceId = Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId();

	if (currentDeviceId != -1 && !Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(currentDeviceId))
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();

		QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_GENERIC", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "RetryLoadGame", "");
		return;
	}

	m_eSaveGameState = SaveGameState_Loading;

#ifdef _XBOX
	if (Sessions::TSilentHillLoadSaveInterface::Instance()->LoadCurrentGame(IsShellVersion()) != Sessions::SRC_Pending)
#else
	if (Sessions::TSilentHillLoadSaveInterface::Instance()->LoadCurrentGame(IsShellVersion() && !m_bSelectedNewGame) != Sessions::SRC_Pending)
#endif
		return;

	if (m_eSaveGameState == SaveGameState_Loading)
		QUEUE_POPUP_MESSAGE("IDS_SHELL_ACCESSING_SAVE_GAME", -1.0f, PopupType_Automatic, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "FinishLoadGame", "");
}















































_UI::TCheatCodeChecker::TCheatCodeChecker() // FUNCTION: SHH 0x10dc2ea0 // FUNCTION: SHH360 0x82ae55e8
{
	m_bFailed = false;
}








bool _UI::TUISaveGameScript::IsShellVersion() const // FUNCTION: SHH 0x10dc3360 // FUNCTION: SHH360 0x82ae3580
{
	return TManager_SilentHill::GameMode() == GAMEMODE_Shell;
}



































void _UI::TCheatCodeChecker::Init(int inputStream, const TArray<int> cheatStack) // FUNCTION: SHH 0x10dc30b0 // FUNCTION: SHH360 0x82ae7fe0
{
	m_inputStream = inputStream;
	m_dCheatStack = cheatStack;
	m_dOriginalCheatStack = m_dCheatStack;
}

void _UI::TCheatCodeChecker::Reset() // FUNCTION: SHH 0x10dc3120 // FUNCTION: SHH360 0x82ae8038
{
	m_dCheatStack = m_dOriginalCheatStack;
	m_bFailed = false;
}

bool _UI::TCheatCodeChecker::IsEntered() // FUNCTION: SHH 0x10dc3150 // FUNCTION: SHH360 0x82ae4d28
{
	return m_dCheatStack.IsEmpty();
}

bool _UI::TCheatCodeChecker::IsFailed() // FUNCTION: SHH 0x10dc3170 // FUNCTION: SHH360 0x82ae3468
{
	return m_bFailed;
}







_UI::TUISaveGameScript::TUISaveGameScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dc3190 // FUNCTION: SHH360 0x82ae3470
	: TUISilentHillScript(pMasterScript), m_bDeviceWasRemoved(false), m_bDeviceWasSelected(false), m_bSelectedNewGame(false)
{
}

_UI::TUISaveGameScript::~TUISaveGameScript() // FUNCTION: SHH 0x10dc31d0 // FUNCTION: SHH360 0x82ae3518
{
}


void _UI::TUISaveGameScript::Init() // FUNCTION: SHH 0x10dc3200 // FUNCTION: SHH360 0x82ae48d0
{
	ClearSaveGameState();
}


bool _UI::TUISaveGameScript::Call(TIDString message) // FUNCTION: SHH 0x10dc3220 // FUNCTION: SHH360 0x82ae8070
{
	ParseScriptMessage(message);
	return true;
}

void _UI::TUISaveGameScript::Tick(float elapsed) // FUNCTION: SHH 0x10dc3290 // FUNCTION: SHH360 0x82ae48f8
{
	DecrementPopupTimer(elapsed);
}









void _UI::TUISaveGameScript::ResetPopupTimer() // FUNCTION: SHH 0x10dc32b0 // FUNCTION: SHH360 0x82ae3528
{
#ifdef _XBOX
	m_popupMessageTimer = 3.5f;
#else
	m_popupMessageTimer = POPUP_MESSAGE_DURATION;
#endif
}
void _UI::TUISaveGameScript::DecrementPopupTimer(float elapsed) // FUNCTION: SHH 0x10dc32d0 // FUNCTION: SHH360 0x82ae3538
{
	if (m_popupMessageTimer - elapsed > 0.0)
	{
		m_popupMessageTimer -= elapsed;
	}
}

void _UI::TUISaveGameScript::ClearSaveGameState() // FUNCTION: SHH 0x10dc3320 // FUNCTION: SHH360 0x82ae3558
{
	m_eSaveGameState = SaveGameState_None;
	m_bDeviceWasRemoved = false;
	m_bDeviceWasSelected = false;

	TUIControllerInputListener::SetTimeUntilNextScane(0.5f);
}



void _UI::TUISaveGameScript::OnUserSignedIn() // FUNCTION: SHH 0x10dc3380 // FUNCTION: SHH360 0x82ae4918
{
	if (m_eSaveGameState == SaveGameState_Loading)
	{
		ClearSaveGameState();
		StartLoadGame();
	}
}

void _UI::TUISaveGameScript::OnDeviceSelected() // FUNCTION: SHH 0x10dc33b0 // FUNCTION: SHH360 0x82ae4950
{
	if (m_eSaveGameState == SaveGameState_Loading)
	{
		ClearSaveGameState();
		m_bDeviceWasSelected = true;
		StartLoadGame();
	}
}


void _UI::TUISaveGameScript::OnDeviceChanged() // FUNCTION: SHH 0x10dc33e0 // FUNCTION: SHH360 0x82ae3598
{
	if (m_eSaveGameState == SaveGameState_Saving)
	{
		if (!Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId()))
			m_bDeviceWasRemoved = true;
	}
	else if (m_eSaveGameState == SaveGameState_Loading)
	{
		if (!Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId()))
			m_bDeviceWasRemoved = true;
	}
}
































void _UI::TUISaveGameScript::StartSaveGame() // FUNCTION: SHH 0x10dc4c90 // FUNCTION: SHH360 0x82ae3828
{
	m_eSaveGameState = SaveGameState_Saving;

	QUEUE_POPUP_MESSAGE("IDS_SHELL_SAVING", -1.0f, PopupType_Automatic, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");

	Sessions::TSilentHillLoadSaveInterface::Instance()->SaveCurrentGame();
}













































void _UI::TUISaveGameScript::OnContinueWithoutSaving() // FUNCTION: SHH 0x10dc46f0 // FUNCTION: SHH360 0x82ae5660
{
	if (m_bSelectedNewGame)
	{
		GetScriptInterface()->GetManager()->GetScreenList()->ChangeCurrentScreen(TIDStringLiteral("DifficultyScreen"));
		ClearSaveGameState();
	}
	else
	{
		ForceExitSaveGameScreen();
	}
}

void _UI::TUISaveGameScript::OnTryToLoadAgain() // FUNCTION: SHH 0x10dc47b0 // FUNCTION: SHH360 0x82ae4c00
{
	ClearSaveGameState();
	StartLoadGame();
}










































void _UI::TUISaveGameScript::OnLoadGameSuccess() // FUNCTION: SHH 0x10dc6e30 // FUNCTION: SHH360 0x82ae39a0
{
	GetSilentHillScriptInterface()->PopupMessage_AdjustTime(TIDStringLiteral("IDS_SHELL_ACCESSING_SAVE_GAME"), m_popupMessageTimer);


	if (!Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->VerifyHash())
	{
		if (m_bSelectedNewGame)
		{
#ifdef _XBOX
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_NEW_GAME", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
#else
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_NEW_GAME", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "ConfirmCorruptLoad");
#endif
			ClearSaveGameState();
			return;
		}
#ifndef _XBOX
		else if (IsShellVersion()) { QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", ""); }
#endif
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_OVERWRITE", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ConfirmCorruptLoadOverwrite", "ContinueWithoutSaving");
			ClearSaveGameState();
		}
	}
}

void _UI::TUISaveGameScript::FinishLoadGame() // FUNCTION: SHH 0x10dc74f0 // FUNCTION: SHH360 0x82ae70c8
{
	if (m_eSaveGameState != SaveGameState_Loading)
		return;

	if (m_bSelectedNewGame)
	{
		GetScriptInterface()->GetManager()->GetScreenList()->ChangeCurrentScreen(TIDStringLiteral("DifficultyScreen"));
		ClearSaveGameState();


		if (TUIStartScreenScript::m_bYoungAlexUnlocked)
			Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->SetCostume(0, true);
#ifndef _XBOX
		Sessions::TSilentHillLoadSaveInterface::Instance()->CopyGameDataToCostumeData();
#endif
	}
	else
	{
		GetScriptInterface()->GetManager()->GetScreenList()->ChangeCurrentScreen(TIDStringLiteral("SaveGameScreen"));
		PopulateSaveGameList();
		ActivateSaveGameList();
		ActivateCorrectInputListener();
		ClearSaveGameState();
	}
}

void _UI::TUISaveGameScript::OnSaveGameFailed(int returnCode) // FUNCTION: SHH 0x10dc7680 // FUNCTION: SHH360 0x82ae5bc8
{
	GetSilentHillScriptInterface()->PopupMessage_AdjustTime(TIDStringLiteral("IDS_SHELL_SAVING"), m_popupMessageTimer);

	if (returnCode == Sessions::SRC_DeviceNotAttached)
	{
		QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
		ClearSaveGameState();
		return;
	}
	else if (m_bDeviceWasRemoved == true)
	{
		QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
		ClearSaveGameState();
		return;
	}
	else if (!Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId()))
	{
		QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
		ClearSaveGameState();
		return;
	}
	else
	{
		QUEUE_POPUP_MESSAGE("IDS_SHELL_SAVING_FAILED", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");
	}

	ForceExitSaveGameScreen();
}

void _UI::TUISaveGameScript::OnSaveGameSuccess() // FUNCTION: SHH 0x10dc7f70 // FUNCTION: SHH360 0x82ae7208
{
	GetSilentHillScriptInterface()->PopupMessage_AdjustTime(TIDStringLiteral("IDS_SHELL_SAVING"), m_popupMessageTimer);

	QUEUE_POPUP_MESSAGE("IDS_SHELL_SAVE_SUCCESSFUL", 2.0f, PopupType_Automatic, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");

	PopulateSaveGameList();
	ActivateSaveGameList();
	ActivateCorrectInputListener();
	ClearSaveGameState();
}

void _UI::TUISaveGameScript::GetMapNameToLaunch(int slotIndex, TString& mapToLaunch) // FUNCTION: SHH 0x10dc8210 // FUNCTION: SHH360 0x82ae6518
{
	TArray<TString> dSlotLevelNameList;
	Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->GetSlotLevelNameList(dSlotLevelNameList);

	if (slotIndex < dSlotLevelNameList.Length())
		mapToLaunch = dSlotLevelNameList[slotIndex];
}
#include "SHV_IPersistentData.h"
void _UI::TUISaveGameScript::LaunchGame(int slotIndex) // FUNCTION: SHH 0x10dc82a0 // FUNCTION: SHH360 0x82ae65c0
{
	if (Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsSlotEmpty(slotIndex))
	{
		QUEUE_POPUP_MESSAGE("IDS_SHELL_LOADING_EMPTY", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");
		return;
	}

	TParamsMapSet mapParams;
	TString mapToLaunch;

	GetMapNameToLaunch(slotIndex, mapToLaunch);


	GetSilentHillScriptInterface()->CallScript(TIDStringLiteral("ExitShell"), TIDStringLiteral(""));

	mapParams.pNewName = mapToLaunch.GetBufPtr();
	mapParams.nextInSequence = false;

	TGO::Map_Set(mapParams);
}

bool _UI::TUISaveGameScript::CopyCurrentDataToSlot(int slotIndex, bool bVerifiedOverwrite) // FUNCTION: SHH 0x10dc8610 // FUNCTION: SHH360 0x82ae3c30
{
	if (!bVerifiedOverwrite && !Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsSlotEmpty(slotIndex))
	{
		m_currentSlotIndex = slotIndex;

		QUEUE_POPUP_MESSAGE("IDS_SHELL_OVERWRITE_SESSION", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "OverwriteConfirmed", "");
		return false;
	}

	const unsigned char* pPersistentData = TSilentHillPersistentDataManager::GetInstance()->GetPersistentData();

	Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->CopyPersistentDataIntoSlotData(slotIndex, pPersistentData);

	Sessions::TSilentHillLoadSaveInterface::Instance()->CopyCostumeDataToGameData();

	return true;
}
#include "SHV_ControllerRemap.h"
bool _UI::TUISaveGameScript::CopySlotToCurrentData(int slotIndex) // FUNCTION: SHH 0x10dc88b0 // FUNCTION: SHH360 0x82ae3db0
{
	if (Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsSlotEmpty(slotIndex))
		return false;

	const unsigned char* pSlotData = Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->GetSlotData(slotIndex);

	static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->ResetAllCommandsToDefault();

	TSilentHillPersistentDataManager::GetInstance()->CopySaveGameDataIntoPersistentData(pSlotData);
	TSilentHillPersistentDataManager::GetInstance()->DistributePersistentData();

	static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->UpdateManager();

	return true;
}




































void _UI::TUISaveGameScript::PopulateSaveGameList() // FUNCTION: SHH 0x10dc8bc0 // FUNCTION: SHH360 0x82ae6db8
{
	TIDString textTag;
	TArray<TString> dSlotLevelNameList;
	TArray<TUITextScreenItem *> dSaveGameScreenItemList;
	TArray<TUINonLocalizedTextScreenItem *> dDateAndTimeScreenItemList;

	Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->GetSlotLevelNameList(dSlotLevelNameList);
	GetSaveGameScreenItemList(dSaveGameScreenItemList);
	GetDateAndTimeScreenItemList(dDateAndTimeScreenItemList);

	for (int i = 0; i < dSaveGameScreenItemList.Length(); ++i)
	{
		if (dSlotLevelNameList.Length() <= i)
			continue;

		GetTextTagNameFromLevelName(textTag, dSlotLevelNameList[i]);
		dSaveGameScreenItemList[i]->SetText(textTag);

		Sessions::TSessionDateTime lastSaveTime;
		TString lastSaveTimeString;
		Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->GetSlotSaveTime(i, lastSaveTime);
		ConvertDateTimeToString(lastSaveTime, lastSaveTimeString);

		if (dDateAndTimeScreenItemList.Length() <= i)
			continue;

		dDateAndTimeScreenItemList[i]->SetNonLocalizedText(lastSaveTimeString);
	}
}









void _UI::TUISaveGameScript::ActivateCorrectInputListener() // FUNCTION: SHH 0x10dc8f60 // FUNCTION: SHH360 0x82ae4e18
{
	int currentSlotIndex = Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->GetCurrentSlotIndex();
	TIDString inputListenerName;

	switch (currentSlotIndex)
	{
	case 0: inputListenerName = TIDStringLiteral("FirstSlotListenerOn"); break;
	case 1: inputListenerName = TIDStringLiteral("SecondSlotListenerOn"); break;
	case 2: inputListenerName = TIDStringLiteral("ThirdSlotListenerOn"); break;
	case 3: inputListenerName = TIDStringLiteral("FourthSlotListenerOn"); break;
	case 4: inputListenerName = TIDStringLiteral("FifthSlotListenerOn");
	}

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SaveGameScreen"))->GetController(inputListenerName));

	if (pController)
		pController->Trigger(NULL);
}





















void _UI::TUISaveGameScript::ParseScriptMessage(TIDString scriptMessage) // FUNCTION: SHH 0x10dc93a0 // STUB: SHH360 0x82ae73d8 // Six PPC or instructions still have reversed inputs.
{
	if (scriptMessage == TIDStringLiteral("StartLoadGame"))
	{
		m_bSelectedNewGame = false;
		StartLoadGame();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("StartNewGame"))
	{
#ifndef _XBOX
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
#endif
		m_bSelectedNewGame = true;
		StartLoadGame();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("SaveLoadEnterOSUI"))
	{
	}
	else if (scriptMessage == TIDStringLiteral("SaveLoadExitOSUI"))
	{
	}
	else if (scriptMessage == TIDStringLiteral("StartScreenSignInAgain"))
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->StartScreenSignIn();
		Sessions::TSilentHillLoadSaveInterface::Instance()->ForceUserSignIn();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("PlayerSignedOut"))
	{
		TParamsMapSet params;
		params.pNewName = "shell";
		params.nextInSequence = false;
		TGO::ResumeFreezeState();
		TGO::Map_Set(params);
	}
	else if (scriptMessage == TIDStringLiteral("RetryLoadGame"))
	{
		StartLoadGame();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("ConfirmCorruptLoad"))
	{
		ForceExitSaveGameScreen();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("ConfirmCorruptLoadOverwrite"))
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->DestroyCurrentGame();
		m_eSaveGameState = SaveGameState_Loading;
		FinishLoadGame();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("PlayerWantedToSave"))
	{
		StartLoadGame();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("PlayerDidntWantToSave"))
	{
		TGO::ResumeFreezeState();
		ParseScriptMessage(TIDStringLiteral("LeaveSaveGameScreen"));
		return;
	}
	else if (scriptMessage == TIDStringLiteral("LeaveSaveGameScreen"))
	{
		if (ISilentHillTriggerSavePrompt::m_sCurrentTriggerSavePrompt)
		{
			ISilentHillTriggerSavePrompt::m_sCurrentTriggerSavePrompt->FinishSavePrompt();
		}
	}

	if (scriptMessage == TIDStringLiteral("SaveFirstSlot"))
	{
		if (CopyCurrentDataToSlot(0, false))
		{
			StartSaveGame();
		}
	}
	else if (scriptMessage == TIDStringLiteral("SaveSecondSlot"))
	{
		if (CopyCurrentDataToSlot(1, false))
		{
			StartSaveGame();
		}
	}
	else if (scriptMessage == TIDStringLiteral("SaveThirdSlot"))
	{
		if (CopyCurrentDataToSlot(2, false))
		{
			StartSaveGame();
		}
	}
	else if (scriptMessage == TIDStringLiteral("SaveFourthSlot"))
	{
		if (CopyCurrentDataToSlot(3, false))
		{
			StartSaveGame();
		}
	}
	else if (scriptMessage == TIDStringLiteral("SaveFifthSlot"))
	{
		if (CopyCurrentDataToSlot(4, false))
		{
			StartSaveGame();
		}
	}
	else if (scriptMessage == TIDStringLiteral("LaunchFirstSlot"))
	{
		CopySlotToCurrentData(0);
		LaunchGame(0);
	}
	else if (scriptMessage == TIDStringLiteral("LaunchSecondSlot"))
	{
		CopySlotToCurrentData(1);
		LaunchGame(1);
	}
	else if (scriptMessage == TIDStringLiteral("LaunchThirdSlot"))
	{
		CopySlotToCurrentData(2);
		LaunchGame(2);
	}
	else if (scriptMessage == TIDStringLiteral("LaunchFourthSlot"))
	{
		CopySlotToCurrentData(3);
		LaunchGame(3);
	}
	else if (scriptMessage == TIDStringLiteral("LaunchFifthSlot"))
	{
		CopySlotToCurrentData(4);
		LaunchGame(4);
	}
	else if (scriptMessage == TIDStringLiteral("OverwriteConfirmed"))
	{
		if (CopyCurrentDataToSlot(m_currentSlotIndex, true))
		{
			StartSaveGame();
		}
	}
	else if (scriptMessage == TIDStringLiteral("FinishLoadGame"))
	{
		FinishLoadGame();
	}
	else if (scriptMessage == TIDStringLiteral("ContinueWithoutSaving"))
	{
		OnContinueWithoutSaving();
	}
	else if (scriptMessage == TIDStringLiteral("TryToSaveAgain"))
	{
		OnTryToLoadAgain();
	}
}






void _UI::TUISaveGameScript::OnGuideDeactivated() // FUNCTION: SHH 0x10dc3470 // FUNCTION: SHH360 0x82ae4988
{
	if (m_eSaveGameState == SaveGameState_Loading)
	{
		if (!Sessions::TSilentHillLoadSaveInterface::Instance()->IsUserSignedIn(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentUserId()))
		{
			if (IsShellVersion())
			{
				if (m_bSelectedNewGame)
				{
					QUEUE_POPUP_MESSAGE("IDS_SHELL_NOT_SIGNED_IN_START", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
				}
				else
				{
					QUEUE_POPUP_MESSAGE("IDS_SHELL_NOT_SIGNED_IN_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
				}
			}
			else
			{
				QUEUE_POPUP_MESSAGE("IDS_SHELL_NOT_SIGNED_IN_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
			}

			ClearSaveGameState();
		}
		else if (!Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId()))
		{
			if (m_bDeviceWasSelected)
			{
				if (IsShellVersion())
				{
					if (m_bSelectedNewGame)
					{
						QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_NEW_GAME", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
					}
					else
					{
						QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
					}
				}
				else
				{
					QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
				}
			}
			else
			{
				if (IsShellVersion())
				{
					if (m_bSelectedNewGame)
					{
						QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_NEW_GAME", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
					}
					else
					{
						QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
					}
				}
				else
				{
					QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
				}
			}

			ClearSaveGameState();
		}
	}
}
void _UI::TUIStartScreenScript::Tick(float elapsed) // FUNCTION: SHH 0x10dcb1d0 // FUNCTION: SHH360 0x82ae82c8
{
#ifdef _XBOX
	const COMMAND COMMAND_UI_SELECT = (COMMAND)46;
	const COMMAND COMMAND_UI_START = (COMMAND)48;
#endif
	if (!GetSilentHillScriptInterface()->IsScreenActive(TIDStringLiteral("SplashScreen")))
		return;
	if (m_bDisabled)
		return;

	if (m_bAttractActive)
	{
		m_timeUntilCanEndAttract -= elapsed;
		if (m_timeUntilCanEndAttract < 0.0)
		{
#ifdef _XBOX
			for (int i = 0; i < 4; ++i)
			{
				INPUT_STREAM stream = (INPUT_STREAM)i;
				if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetActive(stream))
					continue;
				if (TGO::GetButton(COMMAND_UI_START, stream, true) || TGO::GetButton(COMMAND_UI_SELECT, stream, true))
				{
					EndAttractMode();
					return;
				}
			}
#else
			if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyKeyboardKeyDown() ||
				static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyMouseButtonDown() ||
				static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyControllerButtonDown())
			{
				EndAttractMode();
				return;
			}
#endif
		}
		return;
	}

	m_attractCountdown -= elapsed;
	if (m_attractCountdown < 0.0)
	{
		StartAttractMode();
		return;
	}

	for (int i = 0; i < 4; ++i)
	{
		if (!m_bYoungAlexUnlocked)
		{
			m_cheatCodeChecker[i].Update();
			if (m_cheatCodeChecker[i].IsFailed())
			{
				m_cheatCodeChecker[i].Reset();
			}
			else if (m_cheatCodeChecker[i].IsEntered())
			{
				TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Select_Sound"));
				if (pController)
					pController->Trigger(0);
				m_bYoungAlexUnlocked = true;
			}
		}
	}

	for (int i = 0; i < 4; ++i)
	{
#ifdef _XBOX
		INPUT_STREAM stream = (INPUT_STREAM)i;
		if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetActive(stream))
			continue;

		if (TGO::GetButton(COMMAND_UI_START, stream, true))
		{
#else
		if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetActive(i))
			continue;

		if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyKeyboardKeyDown() ||
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyMouseButtonDown() ||
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyControllerButtonDown())
		{
			unsigned char devIdx = 0;
			unsigned char binding = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetKeyboardKeyDown(devIdx);
			if (binding == 0xcb || binding == 0xcd || binding == 0xc8 || binding == 0xd0)
				continue;
#endif

			if (IStandard->base.pIF->pStaticParams->SpecialDemoMode != 0)
			{
				if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 1 || IStandard->base.pIF->pStaticParams->SpecialDemoMode == 2)
				{
					TGO::Map_Set(TParamsMapSet("M01_Nightmare", -1));
					return;
				}
#ifndef _XBOX
				else if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 5)
				{
					TGO::Map_Set(TParamsMapSet("M05_Hotel", -1));
					return;
				}
#endif
			}

			if (!Sessions::TSilentHillLoadSaveInterface::Instance()->IsUserSignedIn(i))
			{
				Sessions::TSilentHillLoadSaveInterface::Instance()->StartScreenSignIn();
				Sessions::TSilentHillLoadSaveInterface::Instance()->ForceUserSignIn();
			}

			Sessions::TSilentHillLoadSaveInterface::Instance()->SetUserAsCurrent(i);
#ifdef _XBOX
			IStandard->base.pIF->pDynamicParams->inputstream = i;
#endif

			TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SplashScreen"))->GetController("SwitchToStartScreen"));
			if (pController)
				pController->Trigger(0);

			m_bDisabled = true;
			break;
		}
	}
}

void _UI::TUISaveGameScript::GetSaveGameScreenItemList(TArray<TUITextScreenItem*>& dSaveGameScreenItemList) // FUNCTION: SHH 0x10dc8940 // FUNCTION: SHH360 0x82ae69a8
{
	TUIScreenItem* pList = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SaveGameScreen"))->GetScreenItem("SaveSlotList"));
	if (pList)
	{
		TArray<TUIScreenItem*> dChildren;
		pList->GetChildren(dChildren, false);
		for (int i = 0; i < dChildren.Length(); ++i)
		{
			TUITextScreenItem* pTextItem = rtti_cast<TUITextScreenItem>(dChildren[i]);
			if (pTextItem)
				dSaveGameScreenItemList.Add(pTextItem);
		}
	}
}

void _UI::TUISaveGameScript::GetDateAndTimeScreenItemList(TArray<TUINonLocalizedTextScreenItem*>& dDateAndTimeScreenItemList) // FUNCTION: SHH 0x10dc8a80 // FUNCTION: SHH360 0x82ae6bb0
{
	TUIScreenItem* pList = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SaveGameScreen"))->GetScreenItem("DateAndTimeList"));
	if (pList)
	{
		TArray<TUIScreenItem*> dChildren;
		pList->GetChildren(dChildren, false);
		for (int i = 0; i < dChildren.Length(); ++i)
		{
			TUINonLocalizedTextScreenItem* pTextItem = rtti_cast<TUINonLocalizedTextScreenItem>(dChildren[i]);
			if (pTextItem)
				dDateAndTimeScreenItemList.Add(pTextItem);
		}
	}
}

void _UI::TUISaveGameScript::ActivateSaveGameList() // FUNCTION: SHH 0x10dc8ea0 // FUNCTION: SHH360 0x82ae4d48
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SaveGameScreen"))->GetController("ActivateSaveSlotList"));
	if (pController)
		pController->Trigger(0);
}

void _UI::TUISaveGameScript::ForceExitSaveGameScreen() // FUNCTION: SHH 0x10dc91f0 // FUNCTION: SHH360 0x82ae4ff0
{
	if (GetSilentHillScriptInterface()->IsScreenActive(TIDStringLiteral("SaveGameScreen")))
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SaveGameScreen"))->GetController(TIDStringLiteral("LeaveSaveGameScreen")));
		if (pController)
			pController->Trigger(0);
	}
	else
	{
		if (!IsShellVersion())
			TGO::ResumeFreezeState();
		ParseScriptMessage(TIDStringLiteral("LeaveSaveGameScreen"));
	}
	ClearSaveGameState();
}

_UI::TUIStartScreenScript::TUIStartScreenScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dcac10 // FUNCTION: SHH360 0x82ae67c8
	: TUISilentHillScript(pMasterScript), m_bDisabled(false), m_bAttractActive(false)
{
}

_UI::TUIStartScreenScript::~TUIStartScreenScript() // FUNCTION: SHH 0x10dcac90 // FUNCTION: SHH360 0x82ae6020
{
}

void _UI::TUIStartScreenScript::Init() // FUNCTION: SHH 0x10dcad10 // FUNCTION: SHH360 0x82ae80b0
{
	m_attractCountdown = ATTRACT_MODE_COUNTDOWN;

	TArray<int> dCheatCode;
	dCheatCode.Add(40);
	dCheatCode.Add(40);
	dCheatCode.Add(41);
	dCheatCode.Add(41);
	dCheatCode.Add(38);
	dCheatCode.Add(39);
	dCheatCode.Add(38);
	dCheatCode.Add(39);

	for (int i = 0; i < 4; ++i)
		m_cheatCodeChecker[i].Init(i, dCheatCode);
}

bool _UI::TUIStartScreenScript::Call(TIDString scriptMessage) // FUNCTION: SHH 0x10dcae50 // FUNCTION: SHH360 0x82ae3e40
{
	if (scriptMessage == TIDStringLiteral("ResetSplashScreen"))
	{
		m_bDisabled = false;
		return true;
	}
	else if (scriptMessage == TIDStringLiteral("EndAttractMode"))
	{
		m_bAttractActive = false;
		m_attractCountdown = ATTRACT_MODE_COUNTDOWN;
		return true;
	}
	return true;
}

void _UI::TUIStartScreenScript::StartAttractMode() // FUNCTION: SHH 0x10dcb030 // FUNCTION: SHH360 0x82ae5140
{
	m_bAttractActive = true;
	m_timeUntilCanEndAttract = TIME_UNTIL_CAN_END_ATTRACT;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SplashScreen"))->GetController("StartAttractMode"));
	if (pController)
		pController->Trigger(0);
}

void _UI::TUIStartScreenScript::EndAttractMode() // FUNCTION: SHH 0x10dcb100 // FUNCTION: SHH360 0x82ae5228
{
	m_bAttractActive = false;
	m_attractCountdown = ATTRACT_MODE_COUNTDOWN;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SplashScreen"))->GetController("EndAttractMode"));
	if (pController)
		pController->Trigger(0);
}

void _UI::TUISaveGameScript::OnLoadGameFailed(int returnCode) // FUNCTION: SHH 0x10dc4ea0 // FUNCTION: SHH360 0x82ae5708
{
	GetSilentHillScriptInterface()->PopupMessage_AdjustTime(TIDStringLiteral("IDS_SHELL_ACCESSING_SAVE_GAME"), m_popupMessageTimer);

	if (m_bDeviceWasRemoved == true)
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
		if (IsShellVersion())
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}

		ClearSaveGameState();
		return;
	}
	else if (m_bDeviceWasSelected && !Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId()))
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
		if (IsShellVersion())
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}

		ClearSaveGameState();
		return;
	}
	else if (returnCode == Sessions::SRC_DeviceNotAttached || !Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId()))
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
		if (IsShellVersion())
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}

		ClearSaveGameState();
		return;
	}
	else if (returnCode == Sessions::SRC_ContentNotFound || returnCode == Sessions::SRC_CreateFileFailed)
	{
		if (IsShellVersion() && !m_bSelectedNewGame)
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_SAVED_GAMES_FOUND", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");
		}
		else
		{
			return;
		}
	}
	else if (returnCode == Sessions::SRC_CorruptData)
	{
		if (m_bSelectedNewGame)
		{
#ifdef _XBOX
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_NEW_GAME", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
#else
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_NEW_GAME", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "ConfirmCorruptLoad");
#endif
			ClearSaveGameState();
			return;
		}
#ifndef _XBOX
		else if (IsShellVersion())
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");
		}
#endif
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_OVERWRITE", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ConfirmCorruptLoadOverwrite", "ContinueWithoutSaving");
			ClearSaveGameState();
			return;
		}
	}
	else if (returnCode == Sessions::SRC_DataSizeMismatch)
	{
		if (m_bSelectedNewGame)
		{
#ifdef _XBOX
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_NEW_GAME", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
#else
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_NEW_GAME", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "ConfirmCorruptLoad");
#endif
			ClearSaveGameState();
			return;
		}
#ifndef _XBOX
		else if (IsShellVersion())
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");
		}
#endif
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_OVERWRITE", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ConfirmCorruptLoadOverwrite", "ContinueWithoutSaving");
			ClearSaveGameState();
			return;
		}
	}
	else if (returnCode == Sessions::SRC_UserNotSignedIn)
	{
		if (IsShellVersion())
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}

		ClearSaveGameState();
		return;
	}

	ForceExitSaveGameScreen();
}

#include "StdDynArray.hpp"

namespace _UI { struct TUINonLocalizedTextScreenItem; }

// FUNCTION: SHH 0x10dce250 ??1?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAE@XZ // FUNCTION: SHH360 0x82ae5310
// FUNCTION: SHH 0x10dce340 ?OnHeapSwitch@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x82ae3f98
// FUNCTION: SHH 0x10dce380 ?OnHeapReset@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x82ae5388
// FUNCTION: SHH 0x10dce440 ?Add@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEHABQAUTUINonLocalizedTextScreenItem@_UI@@@Z // FUNCTION: SHH360 0x82ae68c8
// FUNCTION: SHH 0x10dce5e0 ?At@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEAAPAUTUINonLocalizedTextScreenItem@_UI@@H@Z // FUNCTION: SHH360 0x82ae3ff0
// FUNCTION: SHH 0x10dce6d0 ?Expand@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@AAEXH@Z // FUNCTION: SHH360 0x82ae6298
// FUNCTION: SHH 0x10dce770 ?MoveToNewBuffer@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@AAEXXZ // FUNCTION: SHH360 0x82ae5440
// FUNCTION: SHH 0x10dce820 ?SetAllocLength@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEXH@Z // FUNCTION: SHH360 0x82ae54d0
// FUNCTION: SHH 0x10dce9d0 ?Allocate@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@CAPAPAUTUINonLocalizedTextScreenItem@_UI@@H@Z // FUNCTION: SHH360 0x82ae4078
// FUNCTION: SHH 0x10dcea20 ?Erase@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEXPAPAUTUINonLocalizedTextScreenItem@_UI@@0@Z // FUNCTION: SHH360 0x82ae4c60

template TArray<_UI::TUINonLocalizedTextScreenItem*>::~TArray();
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::OnHeapReset();
template int TArray<_UI::TUINonLocalizedTextScreenItem*>::Add(_UI::TUINonLocalizedTextScreenItem* const&);
template _UI::TUINonLocalizedTextScreenItem*& TArray<_UI::TUINonLocalizedTextScreenItem*>::At(int);
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::Expand(int);
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::MoveToNewBuffer();
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::SetAllocLength(int);
template _UI::TUINonLocalizedTextScreenItem** TArray<_UI::TUINonLocalizedTextScreenItem*>::Allocate(int);
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::Erase(_UI::TUINonLocalizedTextScreenItem**, _UI::TUINonLocalizedTextScreenItem**);
// FUNCTION: SHH 0x10dce5a0 ??_G?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ae53f0

// FUNCTION: SHH 0x10dce030 ??_GTUISaveGameScript@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82ae4888
// FUNCTION: SHH 0x10dce1b0 ??_GTUIStartScreenScript@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82ae6878
// FUNCTION: SHH 0x10dce1f0 ??1TCheatCodeChecker@_UI@@QAE@XZ // FUNCTION: SHH360 0x82ae5fe8

// GLOBAL: SHH 0x11deb89f
bool _UI::TUIStartScreenScript::m_bYoungAlexUnlocked = false;

// FUNCTION: SHH360 0x82ae3340 ??0TSessionDateTime@Sessions@@QAA@XZ
// FUNCTION: SHH360 0x82ae3360 ?GetPersistentData@TSilentHillPersistentDataManager@@QBAPBEXZ
// FUNCTION: SHH360 0x82ae3368 ?GetCurrentSlotIndex@TSilentHillSaveGameData@Sessions@@QBAHXZ
// FUNCTION: SHH360 0x82ae3370 ?GetCurrentDeviceId@TSilentHillLoadSaveInterface@Sessions@@QBAHXZ
// FUNCTION: SHH360 0x82ae3380 ?ResetCurrentDeviceId@TSilentHillLoadSaveInterface@Sessions@@QAAXXZ
// FUNCTION: SHH360 0x82ae3390 ?StartScreenSignIn@TSilentHillLoadSaveInterface@Sessions@@QAAXXZ
// FUNCTION: SHH360 0x82ae33a0 ?GetGameData@TSilentHillLoadSaveInterface@Sessions@@QBAPAUTSilentHillSaveGameData@2@XZ
// FUNCTION: SHH360 0x82ae34f8 ?GetRTTIName@TUISaveGameScript@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82ae3f40 ??0?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAA@XZ
// FUNCTION: SHH360 0x82ae3fb8 ?Length@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QBAHXZ
// FUNCTION: SHH360 0x82ae3fc0 ?IsPtrType@?$type_utils@PAUTUINonLocalizedTextScreenItem@_UI@@@@SA_NXZ
// FUNCTION: SHH360 0x82ae3fc8 ?IsInGlobalHeap@?$type_utils@PAUTUINonLocalizedTextScreenItem@_UI@@@@SA_NPBUTUINonLocalizedTextScreenItem@_UI@@@Z
// FUNCTION: SHH360 0x82ae3fd0 ?Begin@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAAPAPAUTUINonLocalizedTextScreenItem@_UI@@XZ
// FUNCTION: SHH360 0x82ae3fd8 ?End@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAAPAPAUTUINonLocalizedTextScreenItem@_UI@@XZ
// FUNCTION: SHH360 0x82ae40a0 ??$DestroyOpt@PAPAUTUINonLocalizedTextScreenItem@_UI@@@detail@opt@@YAXPAPAUTUINonLocalizedTextScreenItem@_UI@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82ae40a8 ??$UninitializedCopyOpt@PAPAUTUINonLocalizedTextScreenItem@_UI@@PAPAU12@@detail@opt@@YAXPAPAUTUINonLocalizedTextScreenItem@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82ae40d0 ??$MoveOpt@PAUTUINonLocalizedTextScreenItem@_UI@@@detail@opt@@YAXPAPAUTUINonLocalizedTextScreenItem@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82ae40f0 ?GetRTTI@TUISaveGameScript@_UI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82ae4c28 ??A?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAAAAPAUTUINonLocalizedTextScreenItem@_UI@@H@Z
// FUNCTION: SHH360 0x82ae4c30 ??$Destroy@PAPAUTUINonLocalizedTextScreenItem@_UI@@@opt@@YAXPAPAUTUINonLocalizedTextScreenItem@_UI@@0@Z
// FUNCTION: SHH360 0x82ae4c38 ??$UninitializedCopy@PAPAUTUINonLocalizedTextScreenItem@_UI@@PAPAU12@@opt@@YAXPAPAUTUINonLocalizedTextScreenItem@_UI@@00@Z
// FUNCTION: SHH360 0x82ae4d08 ??$Move@PAPAUTUINonLocalizedTextScreenItem@_UI@@PAPAU12@@opt@@YAXPAPAUTUINonLocalizedTextScreenItem@_UI@@00@Z
// FUNCTION: SHH360 0x82ae6140 ?GetRTTIName@TUIStartScreenScript@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82ae6160 ?GetRTTI@TUIStartScreenScript@_UI@@SA?AUTTypeInfoPrim@@XZ
