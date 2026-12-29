#include "../Common/StdAudioMemory.h"
#ifdef _XBOX
#include <xtl.h>
#else
#include <string.h>
#endif
#include "../../StdAudioFilter.h"





















void* StdAudio::StdAudioMemory::Memset(void* s, int c, unsigned int n) // FUNCTION: SHH 0x10c7e050 // FUNCTION: SHH360 0x82beda60
{
#ifdef _XBOX
	return XMemSet(s, c, n);
#else
	return memset(s, c, n);
#endif
}

// FUNCTION: SHH360 0x8319eae8 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319eb28 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319eb68 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319eba8 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319ebe8 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e19b8 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e19c8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e19d8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e19e8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
