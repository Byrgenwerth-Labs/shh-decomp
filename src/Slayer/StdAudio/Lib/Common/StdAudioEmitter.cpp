#include "StdAudioEmitter.h"
#include "../../StdAudioFilter.h"
















StdAudio::SA_ERROR StdAudio::StdAudioEmitter::CreatePatches() // FUNCTION: SHH 0x10c387d0 // FUNCTION: SHH360 0x82bbea28
{
	return StdAudioProcess::CreatePatches();
}


StdAudio::SA_ERROR StdAudio::StdAudioEmitter::CreatePlugs() // FUNCTION: SHH 0x10c387f0 // FUNCTION: SHH360 0x82bbea30
{
	return StdAudioPipe::CreateOutputPlug();
}

// FUNCTION: SHH360 0x83199ab0 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83199af0 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83199b30 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83199b70 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83199bb0 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0dc8 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0dd8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0de8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0df8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
