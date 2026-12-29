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
