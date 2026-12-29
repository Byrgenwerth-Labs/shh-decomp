#ifndef STDAUDIOSPEAKER360_H
#define STDAUDIOSPEAKER360_H

#include "../Common/StdAudioSpeaker.h"
#include <xtl.h>

namespace StdAudio
{
#include <xaudio.h>
#include <xmp.h>

struct StdAudioSpeaker360XBufferPool;
struct StdAudioTrimmer;
LPFNXAUDIOVOICEPACKETCALLBACK StdAudioSpeaker360PacketCompletionCallback(LPCXAUDIOVOICEPACKETCALLBACK pCallbackData);

struct StdAudioSpeaker360 : public StdAudioSpeaker
{
	StdAudioSpeaker360();
	virtual ~StdAudioSpeaker360();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH360 0x82bedf80
	static const char* XML_GetName() { return "StdAudioSpeaker"; }
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR SetupPatches();
	virtual unsigned int GetPreferredChannels() const;
	virtual unsigned int GetActualChannels() const;
	virtual unsigned int GetHunger();
	virtual SA_ERROR HandleNativeMusicPlayer();
	unsigned int m_nHunger;
protected:
	virtual SA_ERROR SetupXAudio();
	virtual SA_ERROR TeardownXAudio();
	virtual SA_ERROR HeartbeatPatch(const double& timeToWork, StdAudioPatchFloat* ppfInput, unsigned int nChannel);
	virtual SA_ERROR MuteMusic();
	virtual SA_ERROR UnmuteMusic();
	virtual StdAudioTrimmer* GetMusicTrimmer();
	float m_fMusicLevel;
	StdAudioSafeBool m_bIsMusicMuted;
	IXAudioSourceVoice* m_pSourceVoice[8];
	StdAudioSpeaker360XBufferPool* m_vXBufferPool[8];
	unsigned int m_nMusicPlayerPollTimer;
	XMP_STATE m_xmpLastState;
};
}

#endif
