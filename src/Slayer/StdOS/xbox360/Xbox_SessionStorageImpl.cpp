#ifdef _XBOX
#include "Xbox_SessionStorageImpl.h"
// flags-x360: /GS-
namespace Sessions
{




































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



















































































































































































void TXboxAchievementsManager::ShowAchievements() const // FUNCTION: SHH360 0x82c569c0
{
	if (m_dwUserIndex != -1)
		XShowAchievementsUI(m_dwUserIndex);
}




























































































































































































































































































void TXboxUserManager::Init() // FUNCTION: SHH360 0x82c56cf8
{
	m_hNotification = XNotifyCreateListener(XNOTIFY_SYSTEM | XNOTIFY_LIVE | XNOTIFY_XMP);

	ASSERT(m_pInterface->GetNumberPlayers() <= XUSER_MAX_COUNT);
	UpdateUsers(true, false);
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





























TXboxSettingsManager::~TXboxSettingsManager() // FUNCTION: SHH360 0x82c57060
{
	if (m_pSettingResults)
	{
		delete[] m_pSettingResults;
		m_pSettingResults = 0;
	}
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
}
#endif
