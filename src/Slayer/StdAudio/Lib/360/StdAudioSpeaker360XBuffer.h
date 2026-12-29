#ifndef STDAUDIOSPEAKER360XBUFFER_H
#define STDAUDIOSPEAKER360XBUFFER_H

#include "../../StdAudioItem.h"
#include <xtl.h>

namespace StdAudio
{
#include <xaudio.h>

struct StdAudioSpeaker360;
struct StdAudioSpeaker360XBufferPool;

struct StdAudioSpeaker360XBuffer : public XAUDIOSOURCEBUFFER
{
	StdAudioSpeaker360XBuffer(StdAudioSpeaker360XBufferPool* pPool);
	~StdAudioSpeaker360XBuffer();
	XAUDIOSOURCEBUFFER* Get();
	void Reset();
	SA_ERROR SetSize(unsigned int newSize);
	unsigned int GetSize();
	bool IsInUse();
	StdAudioSpeaker360XBufferPool* GetPool();
	char* GetBuffer();
protected:
	StdAudioSpeaker360XBufferPool* m_pPool;
	char m_Buffer[32768];
	volatile bool m_bInUse; // volatile: cleared by the packet completion callback
};

struct StdAudioSpeaker360XBufferPool : public StdAudioItem
{
	StdAudioSpeaker360XBufferPool();
	virtual ~StdAudioSpeaker360XBufferPool();
	StdAudioSpeaker360XBuffer* Acquire();
	SA_ERROR Release(StdAudioSpeaker360XBuffer* pXBuffer);
	unsigned int GetHunger();
	unsigned int m_nChannels;
	StdAudioSpeaker360* m_pSpeaker360;
protected:
	// Inferred name for the fixed number of source packets.
	enum { BUFFER_COUNT = 16 };
	StdAudioSpeaker360XBuffer* m_pXBuffer[BUFFER_COUNT];
	unsigned int m_PacketsAcquired;
	unsigned int m_PacketsReleased;
};
}

#endif
