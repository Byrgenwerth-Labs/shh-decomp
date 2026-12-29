#ifndef XBOX_SESSIONSTORAGEIMPL_H
#define XBOX_SESSIONSTORAGEIMPL_H

#include <xtl.h>
#include "../StdGlobalSessionStorage.h"
#include "../../Standard/StdDynArray.hpp"

namespace Sessions
{
struct TXboxSessionStorageProcess;

struct TXboxPresenceManager {
	TXboxPresenceManager(TLoadSaveInterface* pInterface);
	~TXboxPresenceManager();
	void Init(unsigned long dwUserIndex);
	void Set(unsigned long presenceId, unsigned int locationID, bool bNightmare);
private:
	unsigned long m_dwUserIndex; /* +0x000 */
	unsigned long m_lastPresence; /* +0x004 */
	unsigned long m_lastLocation; /* +0x008 */
	bool m_bNightmare; /* +0x00C */
	TLoadSaveInterface* m_pInterface; /* +0x010 */
};

struct TXboxAchievementsManager {
	static const unsigned long ACHIEVEMENT_COUNT;
	TXboxAchievementsManager(TLoadSaveInterface* pInterface);
	~TXboxAchievementsManager();
	void Init(unsigned long dwUserIndex);
	void Tick();
	void ShowAchievements() const;
	void ReadAchievements();
	void WriteAchievements();
	void AchievementSuccess(unsigned long achievementId);
	void BlockUntilEnumIsDone();
	void BlockUntilWriteIsDone();
private:
	unsigned long m_dwUserIndex; /* +0x000 */
	XOVERLAPPED* m_pEnumOverlappedIOStruct; /* +0x004 */
	void* m_hEnumerator; /* +0x008 */
	void* m_hEnumComplete; /* +0x00C */
	XOVERLAPPED* m_pWriteOverlappedIOStruct; /* +0x010 */
	void* m_hWriter; /* +0x014 */
	void* m_hWriteComplete; /* +0x018 */
	unsigned long m_dwAchievementCount; /* +0x01C */
	unsigned char m_Achievements[2500]; /* +0x020 */
	unsigned int m_nAchievementsQueueCount; /* +0x9E4 */
	unsigned long m_AchievementsQueue[5]; /* +0x9E8 */
	XUSER_ACHIEVEMENT m_AchievementsWriteBuffer[5]; /* +0x9FC */
	int m_nAchievementsWriteCount; /* +0xA24 */
	TLoadSaveInterface* m_pInterface; /* +0xA28 */
	void StopEnumerating();
	void StopWriting();
};

struct TXboxUserManager {
	TXboxUserManager(TLoadSaveInterface* pInterface);
	~TXboxUserManager();
	void Init();
	void Tick();
	bool IsUserSignedIn(unsigned long userIndex) const;
	TSessionReturnCode ShowUserSelection();
	bool IsShowingUserSelection() const;
	TXboxAchievementsManager* GetAchievementManager() { return &m_achievements; } // FUNCTION: SHH360 0x82c56748
	TXboxPresenceManager* GetPresenceManager() { return &m_presence; } // FUNCTION: SHH360 0x82c56750
	void SetActiveUser(int userId);
protected:
	void UpdateUsers(bool bNotifyOfLogin, bool bNotifyOfLogout);
private:
	XUSER_SIGNIN_STATE m_dUsers[4]; /* +0x000 */
	void* m_hNotification; /* +0x010 */
	char m_lastActiveUserName[15]; /* +0x014 */
	TLoadSaveInterface* m_pInterface; /* +0x024 */
	bool m_bShowingUserSelection; /* +0x028 */
	short m_waitFramesBeforeUserUpdate; /* +0x02A */
	TXboxAchievementsManager m_achievements; /* +0x02C */
	TXboxPresenceManager m_presence; /* +0xA58 */
};

struct TXboxStorageDeviceManager {
	TXboxStorageDeviceManager(TLoadSaveInterface* pInterface);
	~TXboxStorageDeviceManager();
	void Init();
	void Tick();
	TSessionReturnCode ShowDeviceSelection(int userIndex, unsigned int bytesRequested, bool bForceXboxUI);
	bool IsShowingDeviceSelection() const { return m_bShowingDeviceSelection; } // FUNCTION: SHH360 0x82c56758
	bool IsDeviceConnected(int deviceId);
	TSessionReturnCode GetDeviceFreeSpace(int deviceId, int& freeSpace);
	TSessionReturnCode GetDeviceName(int deviceId, unsigned short* const deviceName, int maxDeviceNameLength);
	virtual void OnUserSignedOut(int userId);
protected:
	TSessionReturnCode GetDeviceData(int deviceId, XDEVICE_DATA& deviceData);
private:
	XOVERLAPPED m_XOverlapped; /* +0x004 */
	unsigned long m_selectedDeviceId; /* +0x020 */
	void* m_hNotification; /* +0x024 */
	TLoadSaveInterface* m_pInterface; /* +0x028 */
	bool m_bShowingDeviceSelection; /* +0x02C */
};

struct TXboxSettingsManager {
	TXboxSettingsManager();
	~TXboxSettingsManager();
	int GetUserSetting(int userIndex, TUserSetting settingIndex);
private:
	void UpdateSettings(int userIndex);
	bool IsYAxisInverted(int userIndex);
	int GetGameDifficulty(int userIndex);
	int GetThumbstickControl(int userIndex);
	XUSER_PROFILE_SETTING m_Settings[17]; /* +0x000 */
	XUSER_READ_PROFILE_SETTING_RESULT* m_pSettingResults; /* +0x2A8 */
	unsigned long m_dwSettingSizeMax; /* +0x2AC */
};

struct TXboxSessionStorageManager : public TSessionStorageManager {
	TXboxSessionStorageManager(TLoadSaveInterface* pInterface);
	~TXboxSessionStorageManager();
	virtual void Init();
	virtual void Tick();
	virtual void GetPreviews(int userId, int deviceId);
	virtual void SaveGame(TSaveGameData* gameData, int userId, int deviceId);
	virtual void LoadGame(TSaveGameData* gameData, int userId, int deviceId);
	virtual void DeleteGame(const char* fileName, int userId, int deviceId);
	virtual bool IsDeviceConnected(int deviceId);
	virtual bool IsUserSignedIn(int userId);
	virtual void SetActiveUser(int userId);
	virtual void RegisterAchievement(unsigned int achievementId);
	virtual void RichPresence(unsigned int presenceId, unsigned int locationID, bool bNightmare);
	virtual TSessionReturnCode GetDeviceFreeSpace(int deviceId, int& freeSpace);
	virtual TSessionReturnCode GetDeviceName(int deviceId, unsigned short* const deviceName, int maxDeviceNameLength);
	virtual TSessionReturnCode SelectDevice(int userId, unsigned int bytesRequested, bool bForceShowUI);
	virtual TSessionReturnCode SignInCurrentUser();
	virtual void OnUserSignedOut(int userId);
	virtual void GetCurrentDateAndTime(TSessionDateTime& dateTime);
	virtual int GetUserSetting(int userId, TUserSetting settingIndex);
	void GetSaveFileName(TString& fileName);
	void GetThumbnailFileName(TString& thumbnailFileName);
protected:
	void HandleFinishedProcess(TXboxSessionStorageProcess* pFinishedProcess);
	void RemoveFinishedProcess(TXboxSessionStorageProcess* pFinishedProcess);
private:
	TArray<TXboxSessionStorageProcess*> m_dProcessList; /* +0x008 */
	TXboxUserManager* m_pUserManager; /* +0x028 */
	TXboxStorageDeviceManager* m_pStorageDeviceManager; /* +0x02C */
	TXboxSettingsManager* m_pSettingsManager; /* +0x030 */
};
}

#endif
