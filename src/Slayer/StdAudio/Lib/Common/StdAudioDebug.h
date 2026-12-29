#ifndef STDAUDIODEBUG_H
#define STDAUDIODEBUG_H

#ifdef _XBOX
#include <xtl.h>
#else
#include <windows.h>
#endif
#include "../../../Standard/StdString.h"

// Inferred name for the shared file-and-line diagnostic used by the PC audio library.
#define STDAUDIO_DEBUG(message) OutputDebugStringA(TString("%s(%d) : [StdAudio] %s\n", __FILE__, __LINE__, message).GetBufPtr())

#endif
