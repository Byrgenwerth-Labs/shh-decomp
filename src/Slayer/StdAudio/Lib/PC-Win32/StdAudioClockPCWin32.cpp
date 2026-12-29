#include "StdAudioClockPCWin32.h"
#ifdef _XBOX
#include <xtl.h>
#else
#include <windows.h>
#endif
#include "../../StdAudioFilter.h"


















StdAudio::StdAudioClock::StdAudioClock() // FUNCTION: SHH 0x10c7d910 // FUNCTION: SHH360 0x82bed498
{
	LARGE_INTEGER frequency;
	QueryPerformanceFrequency(&frequency);
	m_fTicksPerMicrosecond = frequency.QuadPart * 0.000001;

}

StdAudio::StdAudioClock::~StdAudioClock() // FUNCTION: SHH 0x10c7d950 // FUNCTION: SHH360 0x82bed4f8
{

}

double StdAudio::StdAudioClock::Get() // FUNCTION: SHH 0x10c7d990 // FUNCTION: SHH360 0x82bed510
{
	LARGE_INTEGER counter;
	QueryPerformanceCounter(&counter);

	return counter.QuadPart / m_fTicksPerMicrosecond;
}

// FUNCTION: SHH360 0x8319e5a0 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319e5e0 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319e620 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319e660 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319e6a0 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e18e8 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e18f8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1908 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1918 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
