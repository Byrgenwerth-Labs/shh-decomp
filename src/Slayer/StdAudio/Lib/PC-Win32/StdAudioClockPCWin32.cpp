#include "StdAudioClockPCWin32.h"
#include <windows.h>
#include "../../StdAudioFilter.h"


















StdAudio::StdAudioClock::StdAudioClock() // FUNCTION: SHH 0x10c7d910 // STUB: SHH360 0x82bed498
{
	LARGE_INTEGER frequency;
	QueryPerformanceFrequency(&frequency);
	m_fTicksPerMicrosecond = frequency.QuadPart * 0.000001;

}

StdAudio::StdAudioClock::~StdAudioClock() // FUNCTION: SHH 0x10c7d950 // STUB: SHH360 0x82bed4f8
{

}

double StdAudio::StdAudioClock::Get() // FUNCTION: SHH 0x10c7d990 // STUB: SHH360 0x82bed510
{
	LARGE_INTEGER counter;
	QueryPerformanceCounter(&counter);

	return counter.QuadPart / m_fTicksPerMicrosecond;
}
