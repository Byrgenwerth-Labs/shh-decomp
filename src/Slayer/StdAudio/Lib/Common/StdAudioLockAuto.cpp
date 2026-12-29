#include "StdAudioLockAuto.h"
#include "../../StdAudioLock.h"
#include "StdAudioRest.h"
#include "StdAudioDebug.h"
#include "../../StdAudioFilter.h"













StdAudio::StdAudioLockAuto::StdAudioLockAuto(StdAudio::StdAudioLock& lock)
	: m_pLock(&lock) // FUNCTION: SHH 0x10c48590 // FUNCTION: SHH360 0x82bc9e50
{


	SA_ERROR error;
	while ((error = m_pLock->Lock(reinterpret_cast<int>(m_pLock))) == SA_ERROR_CANNOT_LOCK)
	{
		StdAudioRest::Rest();
	}
	if (IsError(error))
		STDAUDIO_DEBUG("Auto-lock failed");
}

StdAudio::StdAudioLockAuto::~StdAudioLockAuto() // FUNCTION: SHH 0x10c48650 // FUNCTION: SHH360 0x82bc9f08
{
	if (m_pLock)
	{
		m_pLock->Unlock();
	}
}

// FUNCTION: SHH360 0x8319ad78 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319adb8 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319adf8 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319ae38 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319ae78 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1098 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e10a8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e10b8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e10c8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
