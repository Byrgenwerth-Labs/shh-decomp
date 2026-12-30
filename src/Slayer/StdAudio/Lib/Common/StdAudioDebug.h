#ifndef STDAUDIODEBUG_H
#define STDAUDIODEBUG_H

#ifdef _XBOX
#include <xtl.h>
#else
#include <windows.h>
#endif
#include "../../../Standard/StdString.h"
#include "../../../Standard/StdPlatformGuard.h"

// Inferred name for the shared file-and-line diagnostic used by the audio library.
#define STDAUDIO_DEBUG(message) OutputDebugStringA(TString("%s(%d) : [StdAudio] %s\n", __FILE__, __LINE__, message).GetBufPtr())

#ifdef _XBOX
#define STDAUDIO_PUSH_TIMER(name) TTimerManager::XboxPushTimer(__FILE__, __LINE__, name)
#define STDAUDIO_POP_TIMER() TTimerManager::XboxPopTimer(__FILE__, __LINE__)
#else
#define STDAUDIO_PUSH_TIMER(name) TTimerManager::PushTimer(__FILE__, __LINE__, name)
#define STDAUDIO_POP_TIMER() TTimerManager::PopTimer(__FILE__, __LINE__)
#endif

#endif
