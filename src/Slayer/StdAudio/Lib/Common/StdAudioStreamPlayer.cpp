#include "../../StdAudioPlayer.h"
#include "../../StdAudioFilter.h"
















StdAudio::StdAudioStreamPlayer::StdAudioStreamPlayer() // FUNCTION: SHH 0x10c62430 // FUNCTION: SHH360 0x82bda420
{
	m_Type = SA_ITEM_PLAYER;
	m_Size = sizeof(StdAudioStreamPlayer);
	m_bIsStreaming = true;
}

StdAudio::StdAudioStreamPlayer::~StdAudioStreamPlayer() // FUNCTION: SHH 0x10c62470 // FUNCTION: SHH360 0x82bda488
{

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c624d0 ??_GStdAudioStreamPlayer@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bda498

// FUNCTION: SHH360 0x8319d990 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d9d0 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319da10 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319da50 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319da90 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1728 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1738 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1748 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1758 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
