#ifndef STDAUDIOITEM_H
#define STDAUDIOITEM_H

#include "Lib/Common/StdAudioObject.h"
#include "Lib/Common/StdAudioRest.h"
#include "StdAudioError.h"
#include "StdAudioString.h"
#include "StdAudioLock.h"

namespace StdAudio { struct StdAudioContext; }
template <class T> struct THashMulti;
struct TXMLPropertyFormatter;

namespace StdAudio
{
enum SA_ITEM_TYPE
{
	SA_ITEM_NONE = 0,
	SA_ITEM_ITEM = 1,
	SA_ITEM_PROCESS = 2,
	SA_ITEM_CONTEXT = 3,
	SA_ITEM_KNOB = 4,
	SA_ITEM_CURVE = 5,
	SA_ITEM_GROUP = 6,
	SA_ITEM_POSSESSIONS = 7,
	SA_ITEM_LIST = 8,
	SA_ITEM_PATCH = 9,
	SA_ITEM_PLUG = 10,
	SA_ITEM_EVENT = 11,
	SA_ITEM_FUNCTION = 12,
	SA_ITEM_SAMPLE = 13,
	SA_ITEM_STREAM = 14,
	SA_ITEM_SELECTOR = 15,
	SA_ITEM_PLAYER = 16,
	SA_ITEM_GAIN = 17,
	SA_ITEM_PITCH = 18,
	SA_ITEM_PITCH_GAIN = 19,
	SA_ITEM_TRIMMER = 20,
	SA_ITEM_REVERB_SIMPLE = 21,
	SA_ITEM_REVERB_FREE = 22,
	SA_ITEM_POSITIONER_MANUAL = 23,
	SA_ITEM_POSITIONER = 24,
	SA_ITEM_REAPER = 25,
	SA_ITEM_TIMELINE = 26,
	SA_ITEM_CUE = 27,
	SA_ITEM_LISTENER = 28,
	SA_ITEM_STATE_VARIABLE_FILTER = 29,
	SA_ITEM_SPEAKER = 30,
	SA_ITEM_CLOCK = 31,
	SA_ITEM_LOGGER = 32,
	SA_ITEM_USER_DEFINED = 33,
};

struct StdAudioItem : public StdAudioObject
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c31010 // FUNCTION: SHH360 0x82bb8ba0
	static const char* XML_GetName() { return "StdAudioItem"; } // FUNCTION: SHH360 0x82bad0f8
	StdAudioItem();
	virtual ~StdAudioItem();
	virtual int MoveToContext(StdAudioContext& context, THashMulti<int>& idHash);
	virtual SA_ERROR CreatePossessions();
	virtual bool PossessionsExist();
#ifdef _XBOX
	virtual void DeleteDependents();
#else
	virtual SA_ERROR DeleteDependents();
	virtual unsigned int CalculateChecksum();
	virtual SA_ERROR UpdateChecksum();
	virtual SA_ERROR VerifyChecksum();
	unsigned int m_Checksum; // PC checksum stored by UpdateChecksum.
	StdAudioLock m_Lock;
#endif
	int m_Id;
	unsigned short m_Size;
	SA_ITEM_TYPE m_Type;
	SA_ERROR SetName(StdAudioString);
	StdAudioString GetName();
	SA_ERROR SetPriority(unsigned int nPriority);
	unsigned int GetPriority();
	SA_ERROR SetID(int id);
#ifdef _XBOX
	StdAudioLock m_Lock;
#endif
	unsigned char m_nPriority;
	bool m_bIsProcess : 1;
	bool m_bSerializeInContext : 1;
	bool m_bPossessionsCreated : 1;
	template <class T> T* Lock(int id);
	template <class T> T* LockTurn(int id);
#ifdef _XBOX
	template <class T> T* LockTry(int idToFind);
#else
	template <class T> T* LockTurn(int id, unsigned int maxRetries);
#endif
	SA_ERROR Lock();
	SA_ERROR Lock(const StdAudioString);
	SA_ERROR LockTurn();
	SA_ERROR Unlock();
	virtual int Find(const int idToFind);
	virtual int Find(const StdAudioString);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SerializeProperties(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian) const;
	void DumpToDebug();
	StdAudioContext* m_pContext;
protected:
	StdAudioString m_Name;
};

#ifndef _XBOX
unsigned long StdAudioAdlerChecksum(const char* pData, unsigned int length);
#endif
template <class T>
inline T* StdAudioItem::LockTurn(int id)
{
	T* pItem;
	while ((pItem = Lock<T>(id)) == reinterpret_cast<T*>(SA_ERROR_CANNOT_LOCK))
		StdAudioRest::Rest();
	return pItem;
}












































































































#ifdef _XBOX
// FUNCTION: SHH360 0x82bb4510 ??$LockTry@UStdAudioItem@StdAudio@@@StdAudioItem@StdAudio@@QAAPAU01@H@Z
// FUNCTION: SHH360 0x82befaf0 ??$LockTry@UStdAudioCue@StdAudio@@@StdAudioItem@StdAudio@@QAAPAUStdAudioCue@1@H@Z
template <class T>
inline T* StdAudioItem::LockTry(int idToFind)
{
	T* pItem;
	unsigned int retries = 0;
	while ((pItem = Lock<T>(idToFind)) == reinterpret_cast<T*>(SA_ERROR_CANNOT_LOCK) && retries++ < 0x4000)
		StdAudioRest::Rest();

	return pItem;
}
#else
template <class T>
inline T* StdAudioItem::LockTurn(int id, unsigned int maxRetries)
{
	T* pItem;
	unsigned int retries = 0;
	while ((pItem = Lock<T>(id)) == reinterpret_cast<T*>(SA_ERROR_CANNOT_LOCK) && retries++ < maxRetries)
		StdAudioRest::Rest();
	return pItem;
}
#endif
}

#endif
