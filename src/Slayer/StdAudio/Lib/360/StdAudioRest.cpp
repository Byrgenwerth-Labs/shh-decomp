#include "../Common/StdAudioRest.h"
#ifdef _XBOX
#include <xtl.h>
#else
#include <windows.h>
#endif
#include "../../StdAudioFilter.h"
















void StdAudio::StdAudioRest::Rest() // FUNCTION: SHH 0x10c7e070 // FUNCTION: SHH360 0x82beda68
{
#ifndef _XBOX
	Sleep(0);
#endif








}
