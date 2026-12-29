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
