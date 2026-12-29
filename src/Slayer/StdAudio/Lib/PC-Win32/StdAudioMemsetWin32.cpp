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
