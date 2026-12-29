#ifdef _XBOX
#include "Xbox_SessionStorageImpl.h"
// flags-x360: /GS-
#include "StdAlg.h"
namespace Sessions
{
static const char* saveRoot = "save";
static int nextProcessId;

const unsigned long TXboxAchievementsManager::ACHIEVEMENT_COUNT = 5;
static const DWORD profileSettings[] =
{
	XPROFILE_GAMERCARD_ACHIEVEMENTS_EARNED,
	XPROFILE_GAMERCARD_REGION,
	XPROFILE_GAMERCARD_REP,
	XPROFILE_GAMERCARD_TITLES_PLAYED,
	XPROFILE_GAMERCARD_ZONE,
	XPROFILE_OPTION_VOICE_MUTED,
	XPROFILE_OPTION_VOICE_THRU_SPEAKERS,
	XPROFILE_OPTION_VOICE_VOLUME,
	XPROFILE_GAMER_DIFFICULTY,
	XPROFILE_GAMER_ACTION_AUTO_AIM,
	XPROFILE_GAMER_ACTION_AUTO_CENTER,
	XPROFILE_GAMER_ACTION_MOVEMENT_CONTROL,
	XPROFILE_GAMER_YAXIS_INVERSION,
	XPROFILE_GAMERCARD_TITLE_ACHIEVEMENTS_EARNED,
	XPROFILE_GAMERCARD_TITLE_CRED_EARNED,
	XPROFILE_OPTION_CONTROLLER_VIBRATION,
	XPROFILE_GAMERCARD_PICTURE_KEY
};











TXboxPresenceManager::TXboxPresenceManager(TLoadSaveInterface* pInterface) : m_dwUserIndex(-1), m_lastPresence(0), m_lastLocation(0), m_bNightmare(false), m_pInterface(pInterface) // FUNCTION: SHH360 0x82c56848
{
}


TXboxPresenceManager::~TXboxPresenceManager() // FUNCTION: SHH360 0x82c56868
{
}

void TXboxPresenceManager::Init(unsigned long dwUserIndex) // FUNCTION: SHH360 0x82c591a8
{
	m_dwUserIndex = dwUserIndex;
	Set(m_lastPresence, m_lastLocation, m_bNightmare);
}

void TXboxPresenceManager::Set(unsigned long presenceId, unsigned int locationID, bool bNightmare) // FUNCTION: SHH360 0x82c56870
{
	switch (presenceId)
	{
	case 0:
		m_lastPresence = 0;
		m_lastLocation = 0;
		XUserSetContext(m_dwUserIndex, 0, 0);
		XUserSetContext(m_dwUserIndex, X_CONTEXT_PRESENCE, 0);
		m_bNightmare = false;
		break;
	// Both active presence IDs set the context from the nightmare flag.
	case 1:
		m_lastPresence = 0;
		m_lastLocation = locationID;
		m_bNightmare = bNightmare;
		XUserSetContext(m_dwUserIndex, 0, locationID);
		if (!bNightmare)
		{
			XUserSetContext(m_dwUserIndex, X_CONTEXT_PRESENCE, 1);
		}
		else
		{
			XUserSetContext(m_dwUserIndex, X_CONTEXT_PRESENCE, 2);
		}
		break;

	case 2:
		m_lastPresence = 0;
		m_lastLocation = locationID;
		m_bNightmare = bNightmare;
		XUserSetContext(m_dwUserIndex, 0, locationID);
		if (!bNightmare)
		{
			XUserSetContext(m_dwUserIndex, X_CONTEXT_PRESENCE, 1);
		}
		else
		{
			XUserSetContext(m_dwUserIndex, X_CONTEXT_PRESENCE, 2);
		}
		break;
	}
}









































TXboxAchievementsManager::TXboxAchievementsManager(TLoadSaveInterface* pInterface) : m_dwUserIndex(-1), m_pEnumOverlappedIOStruct(0), m_hEnumerator(0), m_hEnumComplete(0), m_pWriteOverlappedIOStruct(0), m_hWriter(0), m_hWriteComplete(0), m_dwAchievementCount(0), m_nAchievementsQueueCount(0) // FUNCTION: SHH360 0x82c56938
{
	m_pInterface = pInterface;
	for (unsigned int i = 0; i < ACHIEVEMENT_COUNT; ++i)
		m_AchievementsQueue[i] = -1;

	MemSet(m_Achievements, 0, sizeof(m_Achievements));



}

TXboxAchievementsManager::~TXboxAchievementsManager() // FUNCTION: SHH360 0x82c591c0
{
	BlockUntilWriteIsDone();
	BlockUntilEnumIsDone();
}

void TXboxAchievementsManager::Init(unsigned long dwUserIndex) // FUNCTION: SHH360 0x82c5a3f8
{
	BlockUntilWriteIsDone();
	BlockUntilEnumIsDone();

	m_dwUserIndex = dwUserIndex;
	m_hEnumerator = 0;
	m_hEnumComplete = 0;
	m_pEnumOverlappedIOStruct = 0;
	m_pWriteOverlappedIOStruct = 0;
	m_hWriter = 0;
	m_hWriteComplete = 0;
	m_dwAchievementCount = 0;

	ReadAchievements();
	BlockUntilEnumIsDone();


}

void TXboxAchievementsManager::Tick() // FUNCTION: SHH360 0x82c5a4c0
{


	if (m_nAchievementsQueueCount && !m_pWriteOverlappedIOStruct && !m_pEnumOverlappedIOStruct)
	{
		WriteAchievements();
	}




	if (m_pWriteOverlappedIOStruct)
	{
		if (XHasOverlappedIoCompleted(m_pWriteOverlappedIOStruct))
		{
			DWORD dwResult;
			DWORD dwStatus = XGetOverlappedResult(m_pWriteOverlappedIOStruct, &dwResult, TRUE);

			switch (dwStatus)
			{
			case ERROR_IO_PENDING:
			case ERROR_IO_INCOMPLETE:
				{
					// RULE-EXCEPTION: R17, the debug build stores 1 in a at +0xB4.
					// The write remains pending.
					int a = 1;
				}
				break;
			case ERROR_SUCCESS:
				StopWriting();
				break;

			default:
				{
					DWORD dwExStatus = XGetOverlappedExtendedError(m_pWriteOverlappedIOStruct);
					StopWriting();
				}
				break;
			}
		}
	}
	if (m_pEnumOverlappedIOStruct)
	{

		DWORD dwReturnCount;

		if (XGetOverlappedResult(m_pEnumOverlappedIOStruct, &dwReturnCount, FALSE) == ERROR_SUCCESS)
		{
			m_dwAchievementCount = dwReturnCount;

			StopEnumerating();
		}
	}
}

void TXboxAchievementsManager::ShowAchievements() const // FUNCTION: SHH360 0x82c569c0
{
	if (m_dwUserIndex != -1)
		XShowAchievementsUI(m_dwUserIndex);
}

void TXboxAchievementsManager::ReadAchievements() // FUNCTION: SHH360 0x82c59220
{
	if (m_dwUserIndex == -1)
		return;

	m_dwAchievementCount = 0;
	m_hEnumComplete = CreateEvent(0, FALSE, FALSE, 0);
	m_pEnumOverlappedIOStruct = new XOVERLAPPED;
	ZeroMemory(m_pEnumOverlappedIOStruct, sizeof(XOVERLAPPED));
	m_pEnumOverlappedIOStruct->hEvent = m_hEnumComplete;

	DWORD cbBufferSize;
	DWORD dwStatus = XUserCreateAchievementEnumerator(0, m_dwUserIndex, 0, XACHIEVEMENT_DETAILS_ALL,
		0, ACHIEVEMENT_COUNT, &cbBufferSize, &m_hEnumerator);
	if (dwStatus != ERROR_SUCCESS)
	{
		CloseHandle(m_hEnumComplete);
		return;
	}

























	ASSERT(cbBufferSize == sizeof(m_Achievements));
	dwStatus = XEnumerate(m_hEnumerator, m_Achievements, cbBufferSize, 0, m_pEnumOverlappedIOStruct);
	if (dwStatus != ERROR_IO_PENDING)
		StopEnumerating();








}

void TXboxAchievementsManager::WriteAchievements() // FUNCTION: SHH360 0x82c59350
{
	m_hWriteComplete = CreateEvent(0, FALSE, FALSE, 0);
	m_pWriteOverlappedIOStruct = new XOVERLAPPED;
	ZeroMemory(m_pWriteOverlappedIOStruct, sizeof(XOVERLAPPED));
	m_pWriteOverlappedIOStruct->hEvent = m_hWriteComplete;

	m_nAchievementsWriteCount = 0;
	for (unsigned int i = 0; i < m_nAchievementsQueueCount; ++i)
	{
		m_AchievementsWriteBuffer[m_nAchievementsWriteCount].dwUserIndex = m_dwUserIndex;
		m_AchievementsWriteBuffer[m_nAchievementsWriteCount].dwAchievementId = m_AchievementsQueue[i];
		m_AchievementsQueue[i] = -1;
		++m_nAchievementsWriteCount;
	}
	m_nAchievementsQueueCount = 0;

	DWORD dwStatus = XUserWriteAchievements(m_nAchievementsWriteCount, m_AchievementsWriteBuffer, m_pWriteOverlappedIOStruct);


















	ASSERT(dwStatus == ERROR_IO_PENDING);
	if (dwStatus != ERROR_IO_PENDING)
		StopWriting();




}

void TXboxAchievementsManager::AchievementSuccess(unsigned long achievementId) // FUNCTION: SHH360 0x82c569d8
{
	XACHIEVEMENT_DETAILS* details = reinterpret_cast<XACHIEVEMENT_DETAILS*>(m_Achievements);
	if (m_dwAchievementCount)
	{
		for (unsigned int i = 0; i < ACHIEVEMENT_COUNT; ++i)
		{
			if (details[i].dwId == achievementId &&
				(details[i].dwFlags & (XACHIEVEMENT_DETAILS_ACHIEVED | XACHIEVEMENT_DETAILS_ACHIEVED_ONLINE)))
				return;
		}
	}

	m_AchievementsQueue[m_nAchievementsQueueCount] = achievementId;
	++m_nAchievementsQueueCount;


}

void TXboxAchievementsManager::StopEnumerating() // FUNCTION: SHH360 0x82c56a38
{
	if (m_hEnumerator)
	{
		CloseHandle(m_hEnumerator);
		m_hEnumerator = 0;
	}

	if (m_hEnumComplete)
	{
		CloseHandle(m_hEnumComplete);
		m_hEnumComplete = 0;
	}

	if (m_pEnumOverlappedIOStruct)
	{
		delete m_pEnumOverlappedIOStruct;
		m_pEnumOverlappedIOStruct = 0;
	}


}

void TXboxAchievementsManager::BlockUntilEnumIsDone() // FUNCTION: SHH360 0x82c56aa8
{
	if (m_pEnumOverlappedIOStruct)
	{
		DWORD count;
		if (XGetOverlappedResult(m_pEnumOverlappedIOStruct, &count, TRUE) == ERROR_SUCCESS)
			m_dwAchievementCount = count;

		StopEnumerating();
	}




}

void TXboxAchievementsManager::StopWriting() // FUNCTION: SHH360 0x82c56b00
{
	if (m_hWriteComplete)
	{
		CloseHandle(m_hWriteComplete);
		m_hWriteComplete = 0;
	}

	if (m_pWriteOverlappedIOStruct)
	{
		delete m_pWriteOverlappedIOStruct;
		m_pWriteOverlappedIOStruct = 0;
	}

}

void TXboxAchievementsManager::BlockUntilWriteIsDone() // FUNCTION: SHH360 0x82c56b60
{
	if (m_pWriteOverlappedIOStruct)
	{
		XGetOverlappedResult(m_pWriteOverlappedIOStruct, 0, TRUE);
		StopWriting();
	}






}









TXboxUserManager::TXboxUserManager(TLoadSaveInterface* pInterface) : m_bShowingUserSelection(false), m_waitFramesBeforeUserUpdate(0), m_achievements(pInterface), m_presence(pInterface) // FUNCTION: SHH360 0x82c594a8
{
	m_pInterface = pInterface;
	ZeroMemory(m_dUsers, sizeof(m_dUsers));
	StrCpy(m_lastActiveUserName, "");




}

TXboxUserManager::~TXboxUserManager() // FUNCTION: SHH360 0x82c59518
{
	XOnlineCleanup();
	CloseHandle(m_hNotification);





}

void TXboxUserManager::SetActiveUser(int userId) // FUNCTION: SHH360 0x82c59588
{
	if (IsUserSignedIn(userId))
	{
		char activeUserName[XUSER_NAME_SIZE - 1];
		XUserGetName(userId, activeUserName, sizeof(activeUserName));
		StrCpy(m_lastActiveUserName, activeUserName);
	}


}

void TXboxUserManager::UpdateUsers(bool bNotifyOfLogin, bool bNotifyOfLogout) // FUNCTION: SHH360 0x82c56bd8
{
	for (DWORD i = 0; i < XUSER_MAX_COUNT; ++i)
	{
		XUSER_SIGNIN_STATE state = XUserGetSigninState(i);
		XUSER_SIGNIN_STATE old = m_dUsers[i];
		m_dUsers[i] = state;
		if (old == eXUserSigninState_NotSignedIn)
		{
			if (m_dUsers[i] != eXUserSigninState_NotSignedIn && bNotifyOfLogin)
				m_pInterface->OnUserSignedIn(i);
		}
		else if (m_dUsers[i] == eXUserSigninState_NotSignedIn && bNotifyOfLogout)
			m_pInterface->OnUserSignedOut(i);

		if (i == m_pInterface->GetActiveUser())
		{
			char activeUserName[XUSER_NAME_SIZE - 1];
			XUserGetName(i, activeUserName, sizeof(activeUserName));
			if (!StrLen(m_lastActiveUserName))
				StrCpy(m_lastActiveUserName, activeUserName);
			else if (StrCmp(m_lastActiveUserName, activeUserName))
			{
				m_pInterface->OnUserSignedOut(i);
				StrCpy(m_lastActiveUserName, "");
			}
		}
	}



















}

void TXboxUserManager::Init() // FUNCTION: SHH360 0x82c56cf8
{
	m_hNotification = XNotifyCreateListener(XNOTIFY_SYSTEM | XNOTIFY_LIVE | XNOTIFY_XMP);

	ASSERT(m_pInterface->GetNumberPlayers() <= XUSER_MAX_COUNT);
	UpdateUsers(true, false);
}



void TXboxUserManager::Tick() // FUNCTION: SHH360 0x82c5a588
{
	DWORD dwNotificationID;
	ULONG_PTR ulParam;

	if (m_waitFramesBeforeUserUpdate > 0)
	{
		--m_waitFramesBeforeUserUpdate;

		if (!m_waitFramesBeforeUserUpdate)
			UpdateUsers(true, true);
	}


	if (XNotifyGetNext(m_hNotification, 0, &dwNotificationID, &ulParam))
	{
		switch (dwNotificationID)
		{




		case XN_SYS_SIGNINCHANGED:
			if (!m_waitFramesBeforeUserUpdate)
			{
				m_waitFramesBeforeUserUpdate = 5;
			}
			else
			{
				m_waitFramesBeforeUserUpdate = 0;
				UpdateUsers(true, true);
			}

			break;

		case XN_SYS_UI:
			{
				BOOL fShow = (BOOL)ulParam;

				if (fShow)
				{
					m_bShowingUserSelection = true;
					m_pInterface->OnGuideActivated();
				}
				else
				{
					m_bShowingUserSelection = false;
					m_pInterface->OnGuideDeactivated();
				}
			}
			break;

		case XN_LIVE_LINK_STATE_CHANGED:
			{
				BOOL bLiveState = (BOOL)ulParam;
				int a = 1; // RULE-EXCEPTION: R17, the debug build stores 1 in a at +0x1AC.
			}
			break;

		case XN_XMP_STATECHANGED:
			{
				BOOL fCustomMusicActive = (BOOL)ulParam;

				if (fCustomMusicActive)
				{
					m_pInterface->OnCustomMusicStarted();
				}
				else
				{
					m_pInterface->OnCustomMusicStopped();
				}
			}
			break;
		case XN_LIVE_CONNECTIONCHANGED:
			{
				HRESULT hrLiveConnection = (HRESULT)ulParam;
				int a = XONLINE_S_LOGON_CONNECTION_ESTABLISHED; // RULE-EXCEPTION: R17, the debug build records this status at +0x21C.
			}
			break;
		}
	}

	m_achievements.Tick();
}

TSessionReturnCode TXboxUserManager::ShowUserSelection() // FUNCTION: SHH360 0x82c59600
{
	if (IsShowingUserSelection() == true)
		return SRC_Pending;

	return XShowSigninUI(m_pInterface->GetNumberPlayers(), 0) == ERROR_SUCCESS ? SRC_Success : SRC_Failed;
}






bool TXboxUserManager::IsUserSignedIn(unsigned long userIndex) const // FUNCTION: SHH360 0x82c56d78
{
	if (userIndex < XUSER_MAX_COUNT)
		return m_dUsers[userIndex] != eXUserSigninState_NotSignedIn;
	return false;
}


bool TXboxUserManager::IsShowingUserSelection() const // FUNCTION: SHH360 0x82c56da0
{
	return m_bShowingUserSelection;
}






TXboxStorageDeviceManager::TXboxStorageDeviceManager(TLoadSaveInterface* pInterface) : m_selectedDeviceId(-1), m_bShowingDeviceSelection(false) // FUNCTION: SHH360 0x82c56da8
{
	m_pInterface = pInterface;
	ZeroMemory(&m_XOverlapped, sizeof(OVERLAPPED)); // R36: only the first five words of XOVERLAPPED are cleared.
}


TXboxStorageDeviceManager::~TXboxStorageDeviceManager() // FUNCTION: SHH360 0x82c56de0
{
	CloseHandle(m_hNotification);
	CloseHandle(m_XOverlapped.hEvent);
}

TSessionReturnCode TXboxStorageDeviceManager::ShowDeviceSelection(int userIndex, unsigned int bytesRequested, bool bForceXboxUI) // FUNCTION: SHH360 0x82c56e28
{
	if (IsShowingDeviceSelection() == true)
		return SRC_Pending;

	ULARGE_INTEGER iBytesRequested;
	iBytesRequested.LowPart = bytesRequested;
	iBytesRequested.HighPart = 0;
	DWORD flags = 0;


	if (bForceXboxUI == true)
		flags = XCONTENTFLAG_FORCE_SHOW_UI;

	m_XOverlapped.hEvent = CreateEvent(0, FALSE, FALSE, 0);

	m_selectedDeviceId = -1;

	if (XShowDeviceSelectorUI(userIndex, XCONTENTTYPE_SAVEDGAME, flags, iBytesRequested, &m_selectedDeviceId, &m_XOverlapped) == ERROR_IO_PENDING)
	{
		m_bShowingDeviceSelection = true;
		return SRC_Success;
	}

	return SRC_Failed;
}

void TXboxStorageDeviceManager::Init() // FUNCTION: SHH360 0x82c56ed8
{
	m_hNotification = XNotifyCreateListener(XNOTIFY_SYSTEM);
}


void TXboxStorageDeviceManager::Tick() // FUNCTION: SHH360 0x82c5a6e0
{
	DWORD notification;
	if (XNotifyGetNext(m_hNotification, 0, &notification, 0))
	{
		if (notification == XN_SYS_STORAGEDEVICESCHANGED)
			m_pInterface->OnStorageDeviceChanged();
	}

	if (m_bShowingDeviceSelection == true && XHasOverlappedIoCompleted(&m_XOverlapped))
	{
		m_bShowingDeviceSelection = false;
		if (IsDeviceConnected(m_selectedDeviceId))
			m_pInterface->OnStorageDeviceSelected(m_selectedDeviceId);
	}








}

bool TXboxStorageDeviceManager::IsDeviceConnected(int deviceId) // FUNCTION: SHH360 0x82c59668
{
	if (deviceId == XCONTENTDEVICE_ANY)
		return false;

	XDEVICE_DATA deviceData;

	if (GetDeviceData(deviceId, deviceData) == SRC_Success)
		return true;

	return false;
}

TSessionReturnCode TXboxStorageDeviceManager::GetDeviceFreeSpace(int deviceId, int& freeSpace) // FUNCTION: SHH360 0x82c596b0
{
	XDEVICE_DATA deviceData;

	TSessionReturnCode result = GetDeviceData(deviceId, deviceData);
	if (result != SRC_Success)
		return result;


	freeSpace = (int)deviceData.ulDeviceFreeBytes;

	return SRC_Success;
}

TSessionReturnCode TXboxStorageDeviceManager::GetDeviceName(int deviceId, unsigned short* const deviceName, int maxDeviceNameLength) // FUNCTION: SHH360 0x82c59738
{
	XDEVICE_DATA deviceData;

	TSessionReturnCode result = GetDeviceData(deviceId, deviceData);
	if (result != SRC_Success)
		return result;


	MemCpy(deviceName, deviceData.wszFriendlyName, maxDeviceNameLength);

	return SRC_Success;
}

TSessionReturnCode TXboxStorageDeviceManager::GetDeviceData(int deviceId, XDEVICE_DATA& deviceData) // FUNCTION: SHH360 0x82c56f10
{
	if (deviceId == XCONTENTDEVICE_ANY)
		return SRC_DeviceNotAttached;

	DWORD result = XContentGetDeviceData(deviceId, &deviceData);
	if (result == ERROR_DEVICE_NOT_CONNECTED)
		return SRC_DeviceNotAttached;
	if (result != ERROR_SUCCESS)
		return SRC_Failed;
	return SRC_Success;
}




void TXboxStorageDeviceManager::OnUserSignedOut(int userId) // FUNCTION: SHH360 0x82c56f68
{
	if (userId == m_pInterface->GetActiveUser())
		m_selectedDeviceId = -1;
}






TXboxSettingsManager::TXboxSettingsManager() : m_pSettingResults(0), m_dwSettingSizeMax(0) // FUNCTION: SHH360 0x82c56fc0
{
	ZeroMemory(m_Settings, sizeof(m_Settings));

	if (!m_dwSettingSizeMax)
	{
		XUserReadProfileSettings(0, 0, _countof(profileSettings), profileSettings, &m_dwSettingSizeMax, 0, 0);
		m_pSettingResults = reinterpret_cast<XUSER_READ_PROFILE_SETTING_RESULT*>(new unsigned char[m_dwSettingSizeMax]);
	}












}

TXboxSettingsManager::~TXboxSettingsManager() // FUNCTION: SHH360 0x82c57060
{
	if (m_pSettingResults)
	{
		delete[] m_pSettingResults;
		m_pSettingResults = 0;
	}
}

void TXboxSettingsManager::UpdateSettings(int userIndex) // FUNCTION: SHH360 0x82c570a0
{
	XUserReadProfileSettings(0, userIndex, _countof(profileSettings), profileSettings, &m_dwSettingSizeMax, m_pSettingResults, 0);







}


int TXboxSettingsManager::GetUserSetting(int userIndex, TUserSetting settingIndex) // FUNCTION: SHH360 0x82c597b8
{
	if (settingIndex == Setting_YAxis_Inversion)
		return IsYAxisInverted(userIndex);
	if (settingIndex == Setting_Game_Difficulty)
		return GetGameDifficulty(userIndex);
	if (settingIndex == Setting_Thumbstick_Control)
		return GetThumbstickControl(userIndex);
	return 0;

}

bool TXboxSettingsManager::IsYAxisInverted(int userIndex) // FUNCTION: SHH360 0x82c570c0
{
	UpdateSettings(userIndex);
	return m_pSettingResults->pSettings[Setting_YAxis_Inversion].data.nData != 0;



}

int TXboxSettingsManager::GetGameDifficulty(int userIndex) // FUNCTION: SHH360 0x82c57120
{
	UpdateSettings(userIndex);
	return m_pSettingResults->pSettings[Setting_Game_Difficulty].data.nData;



}

int TXboxSettingsManager::GetThumbstickControl(int userIndex) // FUNCTION: SHH360 0x82c57178
{
	UpdateSettings(userIndex);
	return m_pSettingResults->pSettings[Setting_Thumbstick_Control].data.nData;



}







TXboxSessionStorageProcess::TXboxSessionStorageProcess(TXboxSessionStorageManager* pManager) : m_eReturnCode(SRC_Ready), m_lastError(0) // FUNCTION: SHH360 0x82c571d0
{

	++nextProcessId;

	m_processId = nextProcessId;
	m_pManager = pManager;
}

void TXboxSessionStorageProcess::OnProcessStart() // FUNCTION: SHH360 0x82c57208
{
	m_eReturnCode = SRC_Pending;
}

void TXboxSessionStorageProcess::OnProcessFail(TSessionReturnCode eReturnCode, int lastError) // FUNCTION: SHH360 0x82c57218
{
	PostProcessCleanup();
	m_eReturnCode = eReturnCode;
	m_lastError = lastError;
}

void TXboxSessionStorageProcess::OnProcessSuccess() // FUNCTION: SHH360 0x82c57250
{
	PostProcessCleanup();
	m_eReturnCode = SRC_Success;
}

bool TXboxSessionStorageProcess::IsUserSignedIn(int userId) // FUNCTION: SHH360 0x82c57290
{
	return m_pManager->IsUserSignedIn(userId);
}

bool TXboxSessionStorageProcess::IsDeviceConnected(int deviceId) // FUNCTION: SHH360 0x82c572a8
{
	return m_pManager->IsDeviceConnected(deviceId);
}

bool TXboxSessionStorageProcess::IsDataSizeValid(int dataSize) // FUNCTION: SHH360 0x82c572c0
{
	if (dataSize % 512)
		return false;
	return true;


}

void TXboxSessionStorageProcess::CreateXContentFromGameData(XCONTENT_DATA& contentData, const TSaveGameData* gameData, int deviceId) // FUNCTION: SHH360 0x82c5a7b8
{
	CreateXContentFromFileName(contentData, gameData->GetFileName(), gameData->GetDisplayName(), deviceId);
}

void TXboxSessionStorageProcess::CreateXContentFromFileName(XCONTENT_DATA& contentData, const char* fileName, const unsigned short* displayName, int deviceId) // FUNCTION: SHH360 0x82c59880
{
	strcpy_s(contentData.szFileName, fileName);
	wcscpy_s(contentData.szDisplayName, reinterpret_cast<const wchar_t*>(displayName));
	contentData.dwContentType = XCONTENTTYPE_SAVEDGAME;
	contentData.DeviceID = deviceId;
}




TXboxSessionStorageManager::TXboxSessionStorageManager(TLoadSaveInterface* pInterface) : TSessionStorageManager(pInterface) // FUNCTION: SHH360 0x82c5b3d8
{
	m_pUserManager = new TXboxUserManager(pInterface);
	m_pStorageDeviceManager = new TXboxStorageDeviceManager(pInterface);
	m_pSettingsManager = new TXboxSettingsManager;
}

TXboxSessionStorageManager::~TXboxSessionStorageManager() // FUNCTION: SHH360 0x82c5b500
{
	delete m_pUserManager;
	delete m_pStorageDeviceManager;
	delete m_pSettingsManager;
}

void TXboxSessionStorageManager::Init() // FUNCTION: SHH360 0x82c573b0
{
	m_pUserManager->Init();
	m_pStorageDeviceManager->Init();
}

void TXboxSessionStorageManager::HandleFinishedProcess(TXboxSessionStorageProcess* pFinishedProcess) // FUNCTION: SHH360 0x82c573f0
{
	pFinishedProcess->ReportToInterface(m_pInterface);
}

void TXboxSessionStorageManager::RemoveFinishedProcess(TXboxSessionStorageProcess* pFinishedProcess) // FUNCTION: SHH360 0x82c5b9d0
{
	m_dProcessList.Erase(Std::Find(m_dProcessList.Begin(), m_dProcessList.End(), pFinishedProcess));
	delete pFinishedProcess;
}


void TXboxSessionStorageManager::Tick() // FUNCTION: SHH360 0x82c5ba60
{
	m_pUserManager->Tick();
	m_pStorageDeviceManager->Tick();

	for (int i = m_dProcessList.Length() - 1; i >= 0; --i)
	{
		if (m_dProcessList[i]->IsProcessPending())
		{
			m_dProcessList[i]->Tick();
		}

		if (m_dProcessList[i]->IsProcessFinished())
		{
			HandleFinishedProcess(m_dProcessList[i]);
			RemoveFinishedProcess(m_dProcessList[i]);
		}
	}
}



void TXboxSessionStorageManager::GetSaveFileName(TString& fileName) // FUNCTION: SHH360 0x82c57410
{
	fileName = TString(saveRoot);
	fileName.Append(":\\");
	fileName.Append(TString("save.txt"));
}

void TXboxSessionStorageManager::GetThumbnailFileName(TString& thumbnailFileName) // FUNCTION: SHH360 0x82c574a8
{
	thumbnailFileName = TString("game");
	thumbnailFileName.Append(":\\");
	thumbnailFileName.Append(m_pInterface->Xbox_GetThumbnailFileName());
}

TSessionReturnCode TXboxSessionStorageManager::SignInCurrentUser() // FUNCTION: SHH360 0x82c59918
{
	return m_pUserManager->ShowUserSelection();
}

void TXboxSessionStorageManager::OnUserSignedOut(int userId) // FUNCTION: SHH360 0x82c57558
{
	if (m_pStorageDeviceManager)
		m_pStorageDeviceManager->OnUserSignedOut(userId);
}

TSessionReturnCode TXboxSessionStorageManager::SelectDevice(int userId, unsigned int bytesRequested, bool bForceShowUI) // FUNCTION: SHH360 0x82c57580
{
	if (!m_pUserManager->IsUserSignedIn(userId))
		return SRC_UserNotSignedIn;
	return m_pStorageDeviceManager->ShowDeviceSelection(userId, bytesRequested, bForceShowUI);
}




void TXboxSessionStorageManager::SaveGame(TSaveGameData* gameData, int userId, int deviceId) // FUNCTION: SHH360 0x82c5bed8
{
	TXboxSaveProcess* pProcess = new TXboxSaveProcess(this);

	if (pProcess->Start(userId, deviceId, gameData) == true)
	{
		m_dProcessList.Add(pProcess);
	}
	else
	{
		HandleFinishedProcess(pProcess);
		delete pProcess;
	}
}

void TXboxSessionStorageManager::LoadGame(TSaveGameData* gameData, int userId, int deviceId) // FUNCTION: SHH360 0x82c5bf98
{
	TXboxLoadProcess* pProcess = new TXboxLoadProcess(this);

	if (pProcess->Start(userId, deviceId, gameData) == true)
	{
		m_dProcessList.Add(pProcess);
	}
	else
	{
		HandleFinishedProcess(pProcess);
		delete pProcess;
	}
}

void TXboxSessionStorageManager::DeleteGame(const char* fileName, int userId, int deviceId) // FUNCTION: SHH360 0x82c5c058
{
	TXBoxDeleteProcess* pProcess = new TXBoxDeleteProcess(this);

	if (pProcess->Start(userId, deviceId, fileName) == true)
	{
		m_dProcessList.Add(pProcess);
	}
	else
	{
		HandleFinishedProcess(pProcess);
		delete pProcess;
	}
}

void TXboxSessionStorageManager::GetPreviews(int userId, int deviceId) // FUNCTION: SHH360 0x82c5c118
{
	TXboxGetPreviewsProcess* pProcess = new TXboxGetPreviewsProcess(this);

	if (pProcess->Start(userId, deviceId) == true)
	{
		m_dProcessList.Add(pProcess);
	}
	else
	{
		HandleFinishedProcess(pProcess);
		delete pProcess;
	}
}

bool TXboxSessionStorageManager::IsDeviceConnected(int deviceId) // FUNCTION: SHH360 0x82c59980
{
	return m_pStorageDeviceManager->IsDeviceConnected(deviceId);
}

bool TXboxSessionStorageManager::IsUserSignedIn(int userId) // FUNCTION: SHH360 0x82c575c8
{
	return m_pUserManager->IsUserSignedIn(userId);
}

void TXboxSessionStorageManager::SetActiveUser(int userId) // FUNCTION: SHH360 0x82c5a808
{
	m_pUserManager->GetAchievementManager()->Init(userId);
	m_pUserManager->GetPresenceManager()->Init(userId);
	m_pUserManager->SetActiveUser(userId);
}

void TXboxSessionStorageManager::RegisterAchievement(unsigned int achievementId) // FUNCTION: SHH360 0x82c575f8
{
	m_pUserManager->GetAchievementManager()->AchievementSuccess(achievementId);
}

void TXboxSessionStorageManager::RichPresence(unsigned int presenceId, unsigned int locationID, bool bNightmare) // FUNCTION: SHH360 0x82c57608
{
	m_pUserManager->GetPresenceManager()->Set(presenceId, locationID, bNightmare);
}

TSessionReturnCode TXboxSessionStorageManager::GetDeviceFreeSpace(int deviceId, int& freeSpace) // FUNCTION: SHH360 0x82c599c8
{
	return m_pStorageDeviceManager->GetDeviceFreeSpace(deviceId, freeSpace);
}

TSessionReturnCode TXboxSessionStorageManager::GetDeviceName(int deviceId, unsigned short* const deviceName, int maxDeviceNameLength) // FUNCTION: SHH360 0x82c599d0
{
	return m_pStorageDeviceManager->GetDeviceName(deviceId, deviceName, maxDeviceNameLength);
}

void TXboxSessionStorageManager::GetCurrentDateAndTime(TSessionDateTime& dateTime) // FUNCTION: SHH360 0x82c57618
{
	SYSTEMTIME systemTime;
	GetLocalTime(&systemTime);

	dateTime.year = systemTime.wYear;
	dateTime.month = (unsigned char)systemTime.wMonth;
	dateTime.day = (unsigned char)systemTime.wDay;
	dateTime.hour = (unsigned char)systemTime.wHour;
	dateTime.minute = (unsigned char)systemTime.wMinute;
	dateTime.second = (unsigned char)systemTime.wSecond;
}

int TXboxSessionStorageManager::GetUserSetting(int userId, TUserSetting settingIndex) // FUNCTION: SHH360 0x82c599d8
{
	return m_pSettingsManager->GetUserSetting(userId, settingIndex);
}

TSessionStorageManager* CreateSessionStorageManager(TLoadSaveInterface* pInterface) // FUNCTION: SHH360 0x82c5b5c0
{
	return new TXboxSessionStorageManager(pInterface);
}






TXboxWriteProcess::TXboxWriteProcess(TXboxSessionStorageManager* pManager) : TXboxSessionStorageProcess(pManager), m_fileHandle(0) // FUNCTION: SHH360 0x82c57678
{
	ZeroMemory(&m_overlappedData, sizeof(m_overlappedData));
}

bool TXboxWriteProcess::Start(const char* fileName, const unsigned char* data, int dataSize) // FUNCTION: SHH360 0x82c576d8
{
	OnProcessStart();
	m_dataSize = dataSize;
	if (IsDataSizeValid(dataSize) == false)
	{
		OnProcessFail(SRC_InvalidDataSize);
		return false;
	}

	m_fileHandle = CreateFile(fileName, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING, 0);
	if (m_fileHandle == INVALID_HANDLE_VALUE)
	{
		OnProcessFail(SRC_CreateFileFailed, GetLastError());
		return false;
	}

	m_overlappedData.hEvent = CreateEvent(0, FALSE, FALSE, 0);
	if (!m_overlappedData.hEvent)
	{
		OnProcessFail(SRC_CreateEventFailed, GetLastError());
		return false;
	}

	SetFilePointer(m_fileHandle, dataSize + 512, 0, FILE_BEGIN);
	if (!SetEndOfFile(m_fileHandle))
	{
		OnProcessFail(SRC_Failed, GetLastError());
		return false;
	}

	if (!WriteFile(m_fileHandle, data, dataSize, 0, &m_overlappedData) &&
		GetLastError() != ERROR_IO_PENDING && GetLastError() != ERROR_SUCCESS)
	{
		OnProcessFail(SRC_Failed, GetLastError());
		return false;
	}
	return true;













}

void TXboxWriteProcess::Tick() // FUNCTION: SHH360 0x82c57888
{
	if (HasOverlappedIoCompleted(&m_overlappedData))
	{
		DWORD written;
		if (!GetOverlappedResult(m_fileHandle, &m_overlappedData, &written, TRUE))
			OnProcessFail(SRC_Failed, GetLastError());
		else if (written > m_dataSize)
			OnProcessFail(SRC_DataSizeMismatch);
		else
			OnProcessSuccess();
	}








}

void TXboxWriteProcess::PostProcessCleanup() // FUNCTION: SHH360 0x82c57940
{
	if (m_overlappedData.hEvent)
		CloseHandle(m_overlappedData.hEvent);

	if (m_fileHandle)
		CloseHandle(m_fileHandle);
}





TXboxReadProcess::TXboxReadProcess(TXboxSessionStorageManager* pManager) : TXboxSessionStorageProcess(pManager), m_fileHandle(0) // FUNCTION: SHH360 0x82c57988
{
	ZeroMemory(&m_overlappedData, sizeof(m_overlappedData));
}

bool TXboxReadProcess::Start(const char* fileName, const unsigned char* data, int dataSize) // FUNCTION: SHH360 0x82c579e8
{
	OnProcessStart();
	m_dataSize = dataSize;
	if (IsDataSizeValid(dataSize) == false)
	{
		OnProcessFail(SRC_InvalidDataSize);
		return false;
	}

	m_fileHandle = CreateFile(fileName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
	if (m_fileHandle == INVALID_HANDLE_VALUE)
	{
		OnProcessFail(SRC_CreateFileFailed, GetLastError());
		return false;
	}

	m_overlappedData.hEvent = CreateEvent(0, FALSE, FALSE, 0);
	if (!m_overlappedData.hEvent)
	{
		OnProcessFail(SRC_CreateEventFailed, GetLastError());
		return false;
	}

	DWORD bytesRead = 0;
	if (!ReadFile(m_fileHandle, const_cast<unsigned char*>(data), m_dataSize, &bytesRead, 0))
	{
		int error = GetLastError();
		if (error == ERROR_DISK_CORRUPT)
		{
			OnProcessFail(SRC_CorruptData, error);
			return false;
		}
		if (GetLastError() != ERROR_IO_PENDING && GetLastError() != ERROR_SUCCESS)
		{
			OnProcessFail(SRC_Failed, error);
			return false;
		}
	}
	return true;









}

void TXboxReadProcess::Tick() // FUNCTION: SHH360 0x82c57bb0
{
	if (HasOverlappedIoCompleted(&m_overlappedData))
	{
		DWORD bytesRead;
		if (!GetOverlappedResult(m_fileHandle, &m_overlappedData, &bytesRead, TRUE))
		{
			int error = GetLastError();
			if (error == ERROR_DISK_CORRUPT)
				OnProcessFail(SRC_CorruptData, error);
			else
				OnProcessFail(SRC_Failed, error);
		}
		else if (bytesRead > m_dataSize)
			OnProcessFail(SRC_DataSizeMismatch);
		else
			OnProcessSuccess();
	}








}

void TXboxReadProcess::PostProcessCleanup() // FUNCTION: SHH360 0x82c57cb0
{
	if (m_overlappedData.hEvent)
		CloseHandle(m_overlappedData.hEvent);

	if (m_fileHandle)
		CloseHandle(m_fileHandle);
}





TXboxGetContentListProcess::TXboxGetContentListProcess(TXboxSessionStorageManager* pManager) : TXboxSessionStorageProcess(pManager), m_handle(0) // FUNCTION: SHH360 0x82c57cf8
{
	ZeroMemory(&m_overlappedData, sizeof(m_overlappedData));
}

bool TXboxGetContentListProcess::Start(int userId, int deviceId, XCONTENT_DATA dContentList[], unsigned int maxListSize, unsigned int* listSize) // FUNCTION: SHH360 0x82c57d60
{
	OnProcessStart();
	m_listSize = listSize;

	if (!IsUserSignedIn(userId))
	{
		OnProcessFail(SRC_UserNotSignedIn);
		return false;
	}

	if (deviceId != XCONTENTDEVICE_ANY && !IsDeviceConnected(deviceId))
	{
		OnProcessFail(SRC_DeviceNotAttached);
		return false;
	}

	if (XContentCreateEnumerator(userId, deviceId, XCONTENTTYPE_SAVEDGAME, 0, maxListSize, 0, &m_handle) != ERROR_SUCCESS)
	{
		OnProcessFail(SRC_Failed, GetLastError());
		return false;
	}

	m_overlappedData.hEvent = CreateEvent(0, FALSE, FALSE, 0);
	if (!m_overlappedData.hEvent)
	{
		OnProcessFail(SRC_CreateEventFailed, GetLastError());
		return false;
	}

	// The prototype passes the size of the pointer here.
	if (XEnumerate(m_handle, dContentList, sizeof(dContentList), 0, &m_overlappedData) != ERROR_IO_PENDING)
	{
		OnProcessFail(SRC_Failed, GetLastError());
		return false;
	}

	return true;





}

void TXboxGetContentListProcess::Tick() // FUNCTION: SHH360 0x82c57f08
{
	if (XHasOverlappedIoCompleted(&m_overlappedData))
	{
		if (XGetOverlappedResult(&m_overlappedData, reinterpret_cast<DWORD*>(m_listSize), TRUE) != ERROR_SUCCESS)
			OnProcessFail(SRC_Failed, GetLastError());
		else
			OnProcessSuccess();
	}




}

void TXboxGetContentListProcess::PostProcessCleanup() // FUNCTION: SHH360 0x82c57f98
{
	if (m_overlappedData.hEvent)
		CloseHandle(m_overlappedData.hEvent);

	if (m_handle)
		CloseHandle(m_handle);
}





TXboxGetContentProcess::TXboxGetContentProcess(TXboxSessionStorageManager* pManager) : TXboxSessionStorageProcess(pManager), m_pContentData(0), m_listSize(0) // FUNCTION: SHH360 0x82c57fe0
{
	m_pContentListProcess = new TXboxGetContentListProcess(pManager);
}

TXboxGetContentProcess::~TXboxGetContentProcess() // FUNCTION: SHH360 0x82c580b0
{
	delete m_pContentListProcess;
}

bool TXboxGetContentProcess::Start(int userId, int deviceId, const char* gameName, XCONTENT_DATA* contentData) // FUNCTION: SHH360 0x82c58110
{
	OnProcessStart();
	m_gameName = gameName;
	m_pContentData = contentData;

	if (!m_pContentListProcess->Start(userId, deviceId, m_dContentDataList, _countof(m_dContentDataList), &m_listSize))
	{
		OnProcessFail(m_pContentListProcess->GetReturnCode(), m_pContentListProcess->AccessLastError());
		return false;
	}
	return true;

}

void TXboxGetContentProcess::Tick() // FUNCTION: SHH360 0x82c581a8
{
	if (m_pContentListProcess->IsProcessPending())
	{
		m_pContentListProcess->Tick();
		if (m_pContentListProcess->IsProcessFinished())
		{
			if (!m_pContentListProcess->IsProcessSuccess())
			{
				OnProcessFail(m_pContentListProcess->GetReturnCode(), m_pContentListProcess->AccessLastError());
				return;
			}

			for (unsigned int i = 0; i < m_listSize; ++i)
			{
				if (!_stricmp(m_gameName, m_dContentDataList[i].szFileName))
				{
					m_pContentData->DeviceID = m_dContentDataList[i].DeviceID;
					m_pContentData->dwContentType = m_dContentDataList[i].dwContentType;
					MemCpy(m_pContentData->szDisplayName, m_dContentDataList[i].szDisplayName, sizeof(m_pContentData->szDisplayName));
					StrCpy(m_pContentData->szFileName, m_dContentDataList[i].szFileName);
					OnProcessSuccess();
					return;
				}
			}
			OnProcessFail(SRC_ContentNotFound);
		}
	}



}





TXboxGetPreviewsProcess::TXboxGetPreviewsProcess(TXboxSessionStorageManager* pManager) : TXboxSessionStorageProcess(pManager), m_listSize(0) // FUNCTION: SHH360 0x82c5b628
{
	m_pContentListProcess = new TXboxGetContentListProcess(pManager);
}

TXboxGetPreviewsProcess::~TXboxGetPreviewsProcess() // FUNCTION: SHH360 0x82c5b720
{
	delete m_pContentListProcess;
}

bool TXboxGetPreviewsProcess::Start(int userId, int deviceId) // FUNCTION: SHH360 0x82c58300
{
	OnProcessStart();
	m_deviceId = deviceId;
	m_userId = userId;

	if (!m_pContentListProcess->Start(userId, deviceId, m_dContentDataList, _countof(m_dContentDataList), &m_listSize))
	{
		OnProcessFail(m_pContentListProcess->GetReturnCode(), m_pContentListProcess->AccessLastError());
		return false;
	}
	return true;

}

void TXboxGetPreviewsProcess::Tick() // FUNCTION: SHH360 0x82c5c298
{
	if (m_pContentListProcess->IsProcessPending())
	{
		m_pContentListProcess->Tick();

		if (m_pContentListProcess->IsProcessFinished())
		{
			if (!m_pContentListProcess->IsProcessSuccess())
			{
				OnProcessFail(m_pContentListProcess->GetReturnCode(), m_pContentListProcess->AccessLastError());
				return;
			}

			FILETIME dummyTime;
			FILETIME lastWriteTime;
			FILETIME localFileTime;
			SYSTEMTIME systemTime;
			unsigned char headerData[1024];
			DWORD bytesRead;
			XCONTENT_DATA contentData;


			TSessionDateTime dateTime;
			TString saveFileName;
			GetManager()->GetSaveFileName(saveFileName);

			for (unsigned int i = 0; i < m_listSize; ++i)
			{
				CreateXContentFromFileName(contentData, m_dContentDataList[i].szFileName,
					reinterpret_cast<const unsigned short*>(m_dContentDataList[i].szDisplayName), m_deviceId);
				if (XContentCreate(m_userId, saveRoot, &contentData, XCONTENTFLAG_OPENEXISTING, 0, 0, 0) == ERROR_SUCCESS)
				{
					HANDLE file = CreateFile(*saveFileName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
					if (file != INVALID_HANDLE_VALUE)
					{
						if (GetFileTime(file, &dummyTime, &dummyTime, &lastWriteTime) == TRUE)
						{
							FileTimeToLocalFileTime(&lastWriteTime, &localFileTime);
							FileTimeToSystemTime(&localFileTime, &systemTime);

							dateTime.year = systemTime.wYear;
							dateTime.month = (unsigned char)systemTime.wMonth;
							dateTime.day = (unsigned char)systemTime.wDay;
							dateTime.hour = (unsigned char)systemTime.wHour;
							dateTime.minute = (unsigned char)systemTime.wMinute;
							dateTime.second = (unsigned char)systemTime.wSecond;
						}

						ReadFile(file, headerData, sizeof(headerData), &bytesRead, 0);
						CloseHandle(file);
					}
					XContentClose(saveRoot, 0);
				}

				TSessionPreview sessionPreview(m_dContentDataList[i].szFileName, reinterpret_cast<const unsigned short*>(m_dContentDataList[i].szDisplayName), MAX_DISPLAY_NAME_LENGTH, m_dContentDataList[i].DeviceID, dateTime, headerData);
				m_dPreviewList.Add(sessionPreview);
			}

			OnProcessSuccess();
		}
	}



}

void TXboxGetPreviewsProcess::ReportToInterface(TLoadSaveInterface* pInterface) // FUNCTION: SHH360 0x82c58390
{

	if (GetReturnCode() == SRC_Success)
		pInterface->OnGetPreviewsSuccess(m_dPreviewList);
	else
		pInterface->OnGetPreviewsFailed(GetReturnCode(), GetLastError());
}



TXBoxDeleteProcess::TXBoxDeleteProcess(TXboxSessionStorageManager* pManager) : TXboxSessionStorageProcess(pManager) // FUNCTION: SHH360 0x82c583f8
{
	m_pContentProcess = new TXboxGetContentProcess(pManager);
	ZeroMemory(&m_XOverlappedData, sizeof(m_XOverlappedData));
}

TXBoxDeleteProcess::~TXBoxDeleteProcess() // FUNCTION: SHH360 0x82c584b8
{
	delete m_pContentProcess;
}

bool TXBoxDeleteProcess::Start(int userId, int deviceId, const char* gameName) // FUNCTION: SHH360 0x82c58518
{
	OnProcessStart();
	m_userId = userId;

	if (!m_pContentProcess->Start(userId, deviceId, gameName, &m_contentData))
	{
		OnProcessFail(m_pContentProcess->GetReturnCode(), m_pContentProcess->AccessLastError());
		return false;
	}
	return true;

}

void TXBoxDeleteProcess::Tick() // FUNCTION: SHH360 0x82c585a8
{
	if (m_pContentProcess->IsProcessPending())
	{
		m_pContentProcess->Tick();
		if (m_pContentProcess->IsProcessFinished())
		{
			if (!m_pContentProcess->IsProcessSuccess())
			{
				OnProcessFail(m_pContentProcess->GetReturnCode(), m_pContentProcess->AccessLastError());
				return;
			}

			m_XOverlappedData.hEvent = CreateEvent(0, FALSE, FALSE, 0);
			if (!m_XOverlappedData.hEvent)
			{
				OnProcessFail(SRC_CreateEventFailed, GetLastError());
				return;
			}
			if (XContentDelete(m_userId, &m_contentData, &m_XOverlappedData) != ERROR_IO_PENDING)
				OnProcessFail(SRC_Failed, GetLastError());
		}
	}
	else if (XHasOverlappedIoCompleted(&m_XOverlappedData))
	{
		if (XGetOverlappedResult(&m_XOverlappedData, 0, TRUE) != ERROR_SUCCESS)
			OnProcessFail(SRC_Failed, GetLastError());
		else
			OnProcessSuccess();
	}













}

void TXBoxDeleteProcess::PostProcessCleanup() // FUNCTION: SHH360 0x82c58708
{
	CloseHandle(m_XOverlappedData.hEvent);
}

void TXBoxDeleteProcess::ReportToInterface(TLoadSaveInterface* pInterface) // FUNCTION: SHH360 0x82c58710
{

	if (GetReturnCode() == SRC_Success)
		pInterface->OnDeleteGameSuccess();
	else
		pInterface->OnGetPreviewsFailed(GetReturnCode(), GetLastError()); // Original calls the preview failure slot on delete.
}



TXboxAttachThumbnailProcess::TXboxAttachThumbnailProcess(TXboxSessionStorageManager* pManager) : TXboxSessionStorageProcess(pManager) // FUNCTION: SHH360 0x82c58770
{
	m_pReadProcess = new TXboxReadProcess(pManager);
	m_thumbnailData = 0;
	ZeroMemory(&m_overlappedData, sizeof(m_overlappedData));
}

TXboxAttachThumbnailProcess::~TXboxAttachThumbnailProcess() // FUNCTION: SHH360 0x82c58858
{
	delete m_pReadProcess;
	if (m_thumbnailData)
		delete[] m_thumbnailData;

}

bool TXboxAttachThumbnailProcess::Start(int userId, int deviceId, TSaveGameData* gameData) // FUNCTION: SHH360 0x82c59c18
{
	OnProcessStart();
	m_userId = userId;
	m_deviceId = deviceId;
	m_gameData = gameData;

	TString thumbnailFileName;
	GetManager()->GetThumbnailFileName(thumbnailFileName);
	HANDLE fileHandle = CreateFile(*thumbnailFileName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
	if (fileHandle == INVALID_HANDLE_VALUE)
	{
		OnProcessFail(SRC_ThumbnailFileNotFound, GetLastError());
		return false;
	}

	m_thumbnailSize = GetFileSize(fileHandle, 0);
	CloseHandle(fileHandle);

	if (m_thumbnailSize % 512)
		m_thumbnailSize += 512 - m_thumbnailSize % 512;

	m_thumbnailData = new unsigned char[m_thumbnailSize];
	if (!m_pReadProcess->Start(*thumbnailFileName, m_thumbnailData, m_thumbnailSize))
	{
		OnProcessFail(m_pReadProcess->GetReturnCode(), m_pReadProcess->AccessLastError());
		return false;
	}
	return true;









}

void TXboxAttachThumbnailProcess::TickReadProcess() // FUNCTION: SHH360 0x82c5a870
{
	m_pReadProcess->Tick();
	if (m_pReadProcess->IsProcessFinished())
	{
		if (!m_pReadProcess->IsProcessSuccess())
		{
			OnProcessFail(m_pReadProcess->GetReturnCode(), m_pReadProcess->AccessLastError());
			return;
		}

		m_overlappedData.hEvent = CreateEvent(0, FALSE, FALSE, 0);
		if (!m_overlappedData.hEvent)
		{
			OnProcessFail(SRC_CreateEventFailed, GetLastError());
			return;
		}

		XCONTENT_DATA contentData = { 0 };
		CreateXContentFromGameData(contentData, m_gameData, m_deviceId);
		if (XContentSetThumbnail(m_userId, &contentData, m_thumbnailData, m_thumbnailSize, &m_overlappedData) != ERROR_IO_PENDING)
			OnProcessFail(SRC_Failed, GetLastError());
	}






}

void TXboxAttachThumbnailProcess::Tick() // FUNCTION: SHH360 0x82c5a9b0
{
	if (m_pReadProcess->IsProcessPending())
		TickReadProcess();
	else if (XHasOverlappedIoCompleted(&m_overlappedData))
	{
		if (XGetOverlappedResult(&m_overlappedData, 0, TRUE) != ERROR_SUCCESS)
			OnProcessFail(SRC_Failed, GetLastError());
		else
			OnProcessSuccess();
	}







}

void TXboxAttachThumbnailProcess::PostProcessCleanup() // FUNCTION: SHH360 0x82c588c8
{
	if (m_overlappedData.hEvent)
		CloseHandle(m_overlappedData.hEvent);
}




TXboxSaveProcess::TXboxSaveProcess(TXboxSessionStorageManager* pManager) : TXboxSessionStorageProcess(pManager) // FUNCTION: SHH360 0x82c588e0
{
	m_pWriteProcess = new TXboxWriteProcess(pManager);
	m_pThumbnailProcess = new TXboxAttachThumbnailProcess(pManager);
	ZeroMemory(&m_overlappedData, sizeof(m_overlappedData));
}

TXboxSaveProcess::~TXboxSaveProcess() // FUNCTION: SHH360 0x82c589f0
{
	delete m_pWriteProcess;
	delete m_pThumbnailProcess;
}

bool TXboxSaveProcess::Start(int userId, int deviceId, TSaveGameData* gameData) // FUNCTION: SHH360 0x82c5aa58
{
	OnProcessStart();
	m_userId = userId;
	m_deviceId = deviceId;
	m_gameData = gameData;

	if (!IsUserSignedIn(userId))
	{
		OnProcessFail(SRC_UserNotSignedIn);
		return false;
	}
	if (!IsDeviceConnected(deviceId))
	{
		OnProcessFail(SRC_DeviceNotAttached);
		return false;
	}
	if (IsDataSizeValid(gameData->GetDataSize()) == false)
	{
		OnProcessFail(SRC_InvalidDataSize);
		return false;
	}

	m_overlappedData.hEvent = CreateEvent(0, FALSE, FALSE, 0);
	if (!m_overlappedData.hEvent)
	{
		OnProcessFail(SRC_CreateEventFailed, GetLastError());
		return false;
	}

	XCONTENT_DATA contentData = { 0 };
	CreateXContentFromGameData(contentData, gameData, deviceId);
	if (XContentCreate(userId, saveRoot, &contentData, XCONTENTFLAG_CREATEALWAYS, 0, 0, &m_overlappedData) != ERROR_IO_PENDING)
	{
		OnProcessFail(SRC_Failed, GetLastError());
		return false;
	}
	return true;







}

void TXboxSaveProcess::StartThumbnailProcess() // FUNCTION: SHH360 0x82c59dd8
{
	if (!m_pThumbnailProcess->Start(m_userId, m_deviceId, m_gameData))
		OnProcessFail(m_pThumbnailProcess->GetReturnCode(), m_pThumbnailProcess->AccessLastError());



}

void TXboxSaveProcess::StartWriteProcess() // FUNCTION: SHH360 0x82c59e40
{
	TString fileName;
	GetManager()->GetSaveFileName(fileName);
	m_gameData->WriteToDataBuffer();
	if (!m_pWriteProcess->Start(*fileName, m_gameData->GetData(), m_gameData->GetDataSize()))
		OnProcessFail(m_pWriteProcess->GetReturnCode(), m_pWriteProcess->AccessLastError());





}

void TXboxSaveProcess::TickThumbnailProcess() // FUNCTION: SHH360 0x82c58a70
{
	m_pThumbnailProcess->Tick();
	if (m_pThumbnailProcess->IsProcessFinished())
	{
		if (!m_pThumbnailProcess->IsProcessSuccess())
			OnProcessFail(m_pThumbnailProcess->GetReturnCode(), m_pThumbnailProcess->AccessLastError());
		else
			OnProcessSuccess();
	}




}

void TXboxSaveProcess::TickWriteProcess() // FUNCTION: SHH360 0x82c59ed0
{
	m_pWriteProcess->Tick();
	if (m_pWriteProcess->IsProcessFinished())
	{
		if (!m_pWriteProcess->IsProcessSuccess())
			OnProcessFail(m_pWriteProcess->GetReturnCode(), m_pWriteProcess->AccessLastError());
		else
			StartThumbnailProcess();
	}




}

void TXboxSaveProcess::Tick() // FUNCTION: SHH360 0x82c59f80
{
	if (m_pThumbnailProcess->IsProcessPending())
		TickThumbnailProcess();
	else if (m_pWriteProcess->IsProcessPending())
		TickWriteProcess();
	else if (XHasOverlappedIoCompleted(&m_overlappedData))
	{
		if (XGetOverlappedResult(&m_overlappedData, 0, TRUE) != ERROR_SUCCESS)
			OnProcessFail(SRC_Failed, GetLastError());
		else
			StartWriteProcess();
	}











}

void TXboxSaveProcess::PostProcessCleanup() // FUNCTION: SHH360 0x82c58b28
{
	if (m_overlappedData.hEvent)
		CloseHandle(m_overlappedData.hEvent);
	XContentClose(saveRoot, 0);

}

void TXboxSaveProcess::ReportToInterface(TLoadSaveInterface* pInterface) // FUNCTION: SHH360 0x82c58b68
{

	if (GetReturnCode() == SRC_Success)
		pInterface->OnSaveGameSuccess();
	else
		pInterface->OnSaveGameFailed(GetReturnCode(), GetLastError());
}



TXboxLoadProcess::TXboxLoadProcess(TXboxSessionStorageManager* pManager) : TXboxSessionStorageProcess(pManager) // FUNCTION: SHH360 0x82c58bc8
{
	m_pReadProcess = new TXboxReadProcess(pManager);
	ZeroMemory(&m_overlappedData, sizeof(m_overlappedData));

}

TXboxLoadProcess::~TXboxLoadProcess() // FUNCTION: SHH360 0x82c58ca8
{
	delete m_pReadProcess;
}

bool TXboxLoadProcess::Start(int userId, int deviceId, TSaveGameData* gameData) // FUNCTION: SHH360 0x82c5ac60
{
	OnProcessStart();
	m_userId = userId;
	m_deviceId = deviceId;
	m_gameData = gameData;

	if (!IsUserSignedIn(userId))
	{
		OnProcessFail(SRC_UserNotSignedIn);
		return false;
	}
	if (!IsDeviceConnected(deviceId))
	{
		OnProcessFail(SRC_DeviceNotAttached);
		return false;
	}
	if (IsDataSizeValid(gameData->GetDataSize()) == false)
	{
		OnProcessFail(SRC_InvalidDataSize);
		return false;
	}

	m_overlappedData.hEvent = CreateEvent(0, FALSE, FALSE, 0);
	if (!m_overlappedData.hEvent)
	{
		OnProcessFail(SRC_CreateEventFailed, GetLastError());
		return false;
	}

	CreateXContentFromGameData(m_contentData, m_gameData, m_deviceId);
	if (XContentCreate(m_userId, saveRoot, &m_contentData, XCONTENTFLAG_OPENEXISTING, 0, 0, &m_overlappedData) != ERROR_IO_PENDING)
	{
		OnProcessFail(SRC_Failed, GetLastError());
		return false;
	}
	return true;






}

void TXboxLoadProcess::StartReadProcess() // FUNCTION: SHH360 0x82c5a0c0
{
	TString fileName;
	GetManager()->GetSaveFileName(fileName);

	if (!m_pReadProcess->Start(*fileName, m_gameData->GetData(), m_gameData->GetDataSize()))
		OnProcessFail(m_pReadProcess->GetReturnCode(), m_pReadProcess->AccessLastError());



}

void TXboxLoadProcess::TickReadProcess() // FUNCTION: SHH360 0x82c58d08
{
	m_pReadProcess->Tick();
	if (m_pReadProcess->IsProcessFinished())
	{
		if (!m_pReadProcess->IsProcessSuccess())
			OnProcessFail(m_pReadProcess->GetReturnCode(), m_pReadProcess->AccessLastError());
		else
			OnProcessSuccess();
	}




}

void TXboxLoadProcess::Tick() // FUNCTION: SHH360 0x82c5a148
{
	if (m_pReadProcess->IsProcessPending())
	{
		TickReadProcess();
		return;
	}

	DWORD count;
	int result = XGetOverlappedResult(&m_overlappedData, &count, FALSE);
	if (result == ERROR_IO_PENDING || result == ERROR_IO_INCOMPLETE)
		return;

	if (result != ERROR_SUCCESS)
	{
		int lastError = GetLastError();
		DWORD error = XGetOverlappedExtendedError(&m_overlappedData);
		if (error == HRESULT_FROM_WIN32(ERROR_PATH_NOT_FOUND))
			OnProcessFail(SRC_ContentNotFound, lastError);
		else if (error == HRESULT_FROM_WIN32(ERROR_FILE_CORRUPT))
			OnProcessFail(SRC_CorruptData, lastError);
		else
			OnProcessFail(SRC_Failed, lastError);
	}
	else
		StartReadProcess();



















}

void TXboxLoadProcess::PostProcessCleanup() // FUNCTION: SHH360 0x82c58dc0
{
	if (m_overlappedData.hEvent)
		CloseHandle(m_overlappedData.hEvent);
	XContentClose(saveRoot, 0);

}

void TXboxLoadProcess::ReportToInterface(TLoadSaveInterface* pInterface) // FUNCTION: SHH360 0x82c58e00
{
	if (IsProcessSuccess())
		m_gameData->ReadFromDataBuffer();

	if (GetReturnCode() == SRC_Success)
		pInterface->OnLoadGameSuccess();
	else
		pInterface->OnLoadGameFailed(GetReturnCode(), GetLastError());
}
}

// FUNCTION: SHH360 0x82c56700 ?GetFileName@TSaveGameData@Sessions@@QBAPBDXZ
// FUNCTION: SHH360 0x82c56708 ?GetDisplayName@TSaveGameData@Sessions@@QBAPBGXZ
// FUNCTION: SHH360 0x82c56710 ?GetData@TSaveGameData@Sessions@@QBAPBEXZ
// FUNCTION: SHH360 0x82c56718 ?GetDataSize@TSaveGameData@Sessions@@QBAIXZ
// FUNCTION: SHH360 0x82c56800 ??_ETXboxSessionStorageProcess@Sessions@@UAAPAXI@Z
// FUNCTION: SHH360 0x82c572e0 ??_GTXboxStorageDeviceManager@Sessions@@QAAPAXI@Z
// FUNCTION: SHH360 0x82c57348 ??_GTXboxSettingsManager@Sessions@@QAAPAXI@Z
// FUNCTION: SHH360 0x82c576c8 ??1TXboxWriteProcess@Sessions@@UAA@XZ
// FUNCTION: SHH360 0x82c579d8 ??1TXboxReadProcess@Sessions@@UAA@XZ
// FUNCTION: SHH360 0x82c57d50 ??1TXboxGetContentListProcess@Sessions@@UAA@XZ
// FUNCTION: SHH360 0x82c58e78 ??0?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@QAA@XZ
// FUNCTION: SHH360 0x82c58ed0 ?OnHeapSwitch@?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@UAAXXZ
// FUNCTION: SHH360 0x82c58ef0 ?Length@?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@QBAHXZ
// FUNCTION: SHH360 0x82c58ef8 ?Begin@?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@QAAPAPAUTXboxSessionStorageProcess@Sessions@@XZ
// FUNCTION: SHH360 0x82c58f00 ?End@?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@QAAPAPAUTXboxSessionStorageProcess@Sessions@@XZ
// FUNCTION: SHH360 0x82c58f18 ??0?$TArray@UTSessionPreview@Sessions@@@@QAA@XZ
// FUNCTION: SHH360 0x82c58f70 ?OnHeapSwitch@?$TArray@UTSessionPreview@Sessions@@@@UAAXXZ
// FUNCTION: SHH360 0x82c58f90 ??$strcpy_s@$0CK@@@YAHAAY0CK@DPBD@Z
// FUNCTION: SHH360 0x82c58fa0 ??$wcscpy_s@$0IA@@@YAHAAY0IA@_WPB_W@Z
// FUNCTION: SHH360 0x82c58fb0 ?IsPtrType@?$type_utils@PAUTXboxSessionStorageProcess@Sessions@@@@SA_NXZ
// FUNCTION: SHH360 0x82c58fb8 ?IsInGlobalHeap@?$type_utils@PAUTXboxSessionStorageProcess@Sessions@@@@SA_NPBUTXboxSessionStorageProcess@Sessions@@@Z
// FUNCTION: SHH360 0x82c58fc0 ?IsPtrType@?$type_utils@UTSessionPreview@Sessions@@@@SA_NXZ
// FUNCTION: SHH360 0x82c58fc8 ?IsInGlobalHeap@?$type_utils@UTSessionPreview@Sessions@@@@SA_NABUTSessionPreview@Sessions@@@Z
// FUNCTION: SHH360 0x82c58fd0 ?At@?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@QAAAAPAUTXboxSessionStorageProcess@Sessions@@H@Z
// FUNCTION: SHH360 0x82c59058 ?Begin@?$TArray@UTSessionPreview@Sessions@@@@QAAPAUTSessionPreview@Sessions@@XZ
// FUNCTION: SHH360 0x82c59060 ?Allocate@?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@CAPAPAUTXboxSessionStorageProcess@Sessions@@H@Z
// FUNCTION: SHH360 0x82c59088 ??$DestroyOpt@PAPAUTXboxSessionStorageProcess@Sessions@@@detail@opt@@YAXPAPAUTXboxSessionStorageProcess@Sessions@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c59090 ?Length@?$TArray@UTSessionPreview@Sessions@@@@QBAHXZ
// FUNCTION: SHH360 0x82c59098 ?Allocate@?$TArray@UTSessionPreview@Sessions@@@@CAPAUTSessionPreview@Sessions@@H@Z
// FUNCTION: SHH360 0x82c590c0 ??$DestroyOpt@PAUTSessionPreview@Sessions@@@detail@opt@@YAXPAUTSessionPreview@Sessions@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82c590c8 ??$_Find@PAPAUTXboxSessionStorageProcess@Sessions@@PAU12@@std@@YAPAPAUTXboxSessionStorageProcess@Sessions@@PAPAU12@0ABQAU12@@Z
// FUNCTION: SHH360 0x82c590f0 ??$_Checked_assign_from_base@PAPAUTXboxSessionStorageProcess@Sessions@@@std@@YAXAAPAPAUTXboxSessionStorageProcess@Sessions@@ABQAPAU12@@Z
// FUNCTION: SHH360 0x82c59100 ??$UninitializedCopyOpt@PAPAUTXboxSessionStorageProcess@Sessions@@PAPAU12@@detail@opt@@YAXPAPAUTXboxSessionStorageProcess@Sessions@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c59128 ??$_Checked_base@PAPAUTXboxSessionStorageProcess@Sessions@@@std@@YAPAPAUTXboxSessionStorageProcess@Sessions@@AAPAPAU12@U_Unchanged_checked_iterator_base_type_tag@0@@Z
// FUNCTION: SHH360 0x82c59130 ??$MoveOpt@PAUTXboxSessionStorageProcess@Sessions@@@detail@opt@@YAXPAPAUTXboxSessionStorageProcess@Sessions@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c59150 ??$placement_new@UTSessionPreview@Sessions@@U12@@@YAPAUTSessionPreview@Sessions@@PAXABU01@@Z
// FUNCTION: SHH360 0x82c598c8 ??_GTXboxUserManager@Sessions@@QAAPAXI@Z
// FUNCTION: SHH360 0x82c599e0 ??_ETXboxWriteProcess@Sessions@@UAAPAXI@Z
// FUNCTION: SHH360 0x82c59a28 ??_ETXboxReadProcess@Sessions@@UAAPAXI@Z
// FUNCTION: SHH360 0x82c59a70 ??_GTXboxGetContentListProcess@Sessions@@UAAPAXI@Z
// FUNCTION: SHH360 0x82c59ab8 ??_ETXboxGetContentProcess@Sessions@@UAAPAXI@Z
// FUNCTION: SHH360 0x82c59b40 ??_GTXBoxDeleteProcess@Sessions@@UAAPAXI@Z
// FUNCTION: SHH360 0x82c59bc8 ??_GTXboxAttachThumbnailProcess@Sessions@@UAAPAXI@Z
// FUNCTION: SHH360 0x82c59d88 ??_ETXboxSaveProcess@Sessions@@UAAPAXI@Z
// FUNCTION: SHH360 0x82c5a038 ??_GTXboxLoadProcess@Sessions@@UAAPAXI@Z
// FUNCTION: SHH360 0x82c5a238 ??A?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@QAAAAPAUTXboxSessionStorageProcess@Sessions@@H@Z
// FUNCTION: SHH360 0x82c5a240 ??$Destroy@PAPAUTXboxSessionStorageProcess@Sessions@@@opt@@YAXPAPAUTXboxSessionStorageProcess@Sessions@@0@Z
// FUNCTION: SHH360 0x82c5a248 ?End@?$TArray@UTSessionPreview@Sessions@@@@QAAPAUTSessionPreview@Sessions@@XZ
// FUNCTION: SHH360 0x82c5a260 ??$Destroy@PAUTSessionPreview@Sessions@@@opt@@YAXPAUTSessionPreview@Sessions@@0@Z
// FUNCTION: SHH360 0x82c5a268 ??$UninitializedCopy@PAPAUTXboxSessionStorageProcess@Sessions@@PAPAU12@@opt@@YAXPAPAUTXboxSessionStorageProcess@Sessions@@00@Z
// FUNCTION: SHH360 0x82c5a290 ??$_Checked_base@PAPAUTXboxSessionStorageProcess@Sessions@@@std@@YAPAPAUTXboxSessionStorageProcess@Sessions@@AAPAPAU12@@Z
// FUNCTION: SHH360 0x82c5a298 ??$Move@PAPAUTXboxSessionStorageProcess@Sessions@@PAPAU12@@opt@@YAXPAPAUTXboxSessionStorageProcess@Sessions@@00@Z
// FUNCTION: SHH360 0x82c5a2b8 ?Erase@?$TArray@UTSessionPreview@Sessions@@@@QAAXPAUTSessionPreview@Sessions@@0@Z
// FUNCTION: SHH360 0x82c5a358 ??$UninitializedCopyOpt@PAUTSessionPreview@Sessions@@PAU12@@detail@opt@@YAXPAUTSessionPreview@Sessions@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82c5a3a8 ??$MoveOpt@PAUTSessionPreview@Sessions@@PAU12@@detail@opt@@YAXPAUTSessionPreview@Sessions@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82c5ae60 ??1?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@UAA@XZ
// FUNCTION: SHH360 0x82c5aed8 ?OnHeapReset@?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@UAAXXZ
// FUNCTION: SHH360 0x82c5af40 ??1?$TArray@UTSessionPreview@Sessions@@@@UAA@XZ
// FUNCTION: SHH360 0x82c5afb8 ?OnHeapReset@?$TArray@UTSessionPreview@Sessions@@@@UAAXXZ
// FUNCTION: SHH360 0x82c5b020 ??_G?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82c5b070 ??_E?$TArray@UTSessionPreview@Sessions@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82c5b0c0 ?Erase@?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@QAAXPAPAUTXboxSessionStorageProcess@Sessions@@0@Z
// FUNCTION: SHH360 0x82c5b168 ?MoveToNewBuffer@?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@AAAXXZ
// FUNCTION: SHH360 0x82c5b1f8 ??$find@PAPAUTXboxSessionStorageProcess@Sessions@@PAU12@@std@@YAPAPAUTXboxSessionStorageProcess@Sessions@@PAPAU12@0ABQAU12@@Z
// FUNCTION: SHH360 0x82c5b220 ?SetAllocLength@?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@QAAXH@Z
// FUNCTION: SHH360 0x82c5b338 ??$UninitializedCopy@PAUTSessionPreview@Sessions@@PAU12@@opt@@YAXPAUTSessionPreview@Sessions@@00@Z
// FUNCTION: SHH360 0x82c5b388 ??$Move@PAUTSessionPreview@Sessions@@PAU12@@opt@@YAXPAUTSessionPreview@Sessions@@00@Z
// FUNCTION: SHH360 0x82c5b788 ?Erase@?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@QAAXPAPAUTXboxSessionStorageProcess@Sessions@@@Z
// FUNCTION: SHH360 0x82c5b790 ??$Find@PAPAUTXboxSessionStorageProcess@Sessions@@PAU12@@Std@@YAPAPAUTXboxSessionStorageProcess@Sessions@@PAPAU12@0ABQAU12@@Z
// FUNCTION: SHH360 0x82c5b7b8 ?Expand@?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@AAAXH@Z
// FUNCTION: SHH360 0x82c5b860 ?MoveToNewBuffer@?$TArray@UTSessionPreview@Sessions@@@@AAAXXZ
// FUNCTION: SHH360 0x82c5b8e0 ?SetAllocLength@?$TArray@UTSessionPreview@Sessions@@@@QAAXH@Z
// FUNCTION: SHH360 0x82c5bcc0 ??_ETXboxGetPreviewsProcess@Sessions@@UAAPAXI@Z
// FUNCTION: SHH360 0x82c5bd50 ?Add@?$TArray@PAUTXboxSessionStorageProcess@Sessions@@@@QAAHABQAUTXboxSessionStorageProcess@Sessions@@@Z
// FUNCTION: SHH360 0x82c5be30 ?Expand@?$TArray@UTSessionPreview@Sessions@@@@AAAXH@Z
// FUNCTION: SHH360 0x82c5c1d0 ?Add@?$TArray@UTSessionPreview@Sessions@@@@QAAHABUTSessionPreview@Sessions@@@Z
#endif
