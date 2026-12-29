#include "../../StdAudioError.h"
#include "../../StdAudioFilter.h"
namespace StdAudio
{
const unsigned int SA_ERROR_MASK = 0xFFFF0000;
const unsigned int SA_ERROR_SIGNATURE = 0xDEAF0000;
const unsigned int FLOAT_EXPONENT_MASK = 0x7F800000;
}










bool StdAudio::IsError(void* ptr) // FUNCTION: SHH 0x10c38810 // FUNCTION: SHH360 0x82bbea38
{
	return (reinterpret_cast<unsigned int>(ptr) & SA_ERROR_MASK) == SA_ERROR_SIGNATURE || ptr == 0;
}

bool StdAudio::IsError(int id) // FUNCTION: SHH 0x10c38840 // FUNCTION: SHH360 0x82bbea60
{
	return (id & SA_ERROR_MASK) == SA_ERROR_SIGNATURE;
}

bool StdAudio::IsError(unsigned int id) // FUNCTION: SHH 0x10c38860 // FUNCTION: SHH360 0x82bbea78
{
	return (id & SA_ERROR_MASK) == SA_ERROR_SIGNATURE;
}

bool StdAudio::IsError(float fSignal) // FUNCTION: SHH 0x10c38880 // FUNCTION: SHH360 0x82bbea90
{
	const unsigned int bits = reinterpret_cast<const unsigned int&>(fSignal);
	return (bits & FLOAT_EXPONENT_MASK) == FLOAT_EXPONENT_MASK;
}

bool StdAudio::IsOK(void* ptr) // FUNCTION: SHH 0x10c388b0 // FUNCTION: SHH360 0x82bbeab0
{
	return !IsError(ptr);
}

bool StdAudio::IsOK(int id) // FUNCTION: SHH 0x10c388d0 // FUNCTION: SHH360 0x82bbeae0
{
	return !IsError(id);
}

bool StdAudio::IsOK(unsigned int id) // FUNCTION: SHH 0x10c388f0 // FUNCTION: SHH360 0x82bbeb00
{
	return !IsError(id);
}

bool StdAudio::IsOK(float fSignal) // FUNCTION: SHH 0x10c38910 // FUNCTION: SHH360 0x82bbeb20
{
	return !IsError(fSignal);
}

// FUNCTION: SHH360 0x83199c60 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83199ca0 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83199ce0 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83199d20 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83199d60 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0e08 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0e18 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0e28 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0e38 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
