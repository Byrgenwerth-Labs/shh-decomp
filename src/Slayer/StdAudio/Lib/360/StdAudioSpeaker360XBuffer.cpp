#ifdef _XBOX
#include "StdAudioSpeaker360XBuffer.h"
#include "../Common/StdAudioDebug.h"
#include "../../../Standard/StdMem_Track.h"




















StdAudio::StdAudioSpeaker360XBuffer::StdAudioSpeaker360XBuffer(StdAudio::StdAudioSpeaker360XBufferPool* pPool) // FUNCTION: SHH360 0x82beeab8
{
	XMemSet(this, 0, sizeof(*this));
	Reset();
	m_pPool = pPool;
}

StdAudio::StdAudioSpeaker360XBuffer::~StdAudioSpeaker360XBuffer() // FUNCTION: SHH360 0x82bee7e8
{

}

StdAudio::XAUDIOSOURCEBUFFER* StdAudio::StdAudioSpeaker360XBuffer::Get() // FUNCTION: SHH360 0x82bee7f0
{
	if (m_bInUse)
		return NULL;

	m_bInUse = true;
	return this;
}

void StdAudio::StdAudioSpeaker360XBuffer::Reset() // FUNCTION: SHH360 0x82bee818
{
	pBuffer = m_Buffer;
	BufferSize = sizeof(m_Buffer);
	pContext = this;
	m_bInUse = false;
}

StdAudio::SA_ERROR StdAudio::StdAudioSpeaker360XBuffer::SetSize(unsigned int newSize) // FUNCTION: SHH360 0x82bee848
{
	if (newSize <= sizeof(m_Buffer))
	{
		BufferSize = newSize;
		return SA_ERROR_OK;
	}
	STDAUDIO_DEBUG("Buffer too big");
	return SA_ERROR_BUFFER_TOO_BIG;
}

unsigned int StdAudio::StdAudioSpeaker360XBuffer::GetSize() // FUNCTION: SHH360 0x82bee8c8
{
	return BufferSize;
}

bool StdAudio::StdAudioSpeaker360XBuffer::IsInUse() // FUNCTION: SHH360 0x82bee8d0
{
	return m_bInUse;
}

StdAudio::StdAudioSpeaker360XBufferPool* StdAudio::StdAudioSpeaker360XBuffer::GetPool() // FUNCTION: SHH360 0x82bee8e0
{
	return m_pPool;
}

char* StdAudio::StdAudioSpeaker360XBuffer::GetBuffer() // FUNCTION: SHH360 0x82bee8e8
{
	return m_Buffer;
}





StdAudio::StdAudioSpeaker360XBufferPool::StdAudioSpeaker360XBufferPool() // FUNCTION: SHH360 0x82beeb30
{
	m_bSerializeInContext = false;

	Lock();

	m_PacketsAcquired = m_PacketsReleased = 0;

	for (unsigned int t = 0; t < BUFFER_COUNT; ++t)
	{
		m_pXBuffer[t] = new StdAudioSpeaker360XBuffer(this);
	}

	Unlock();
}

StdAudio::StdAudioSpeaker360XBufferPool::~StdAudioSpeaker360XBufferPool() // FUNCTION: SHH360 0x82beec10
{
	Lock();

	for (unsigned int t = 0; t < BUFFER_COUNT; ++t)
	{
		delete m_pXBuffer[t];
	}

	Unlock();
}

StdAudio::StdAudioSpeaker360XBuffer* StdAudio::StdAudioSpeaker360XBufferPool::Acquire() // FUNCTION: SHH360 0x82bee930
{
	Lock();

	for (unsigned int t = 0; t < BUFFER_COUNT; ++t)
	{
		StdAudioSpeaker360XBuffer* pXBuffer = m_pXBuffer[t];

		if (pXBuffer->Get())
		{
			m_PacketsAcquired++;

			Unlock();

			return pXBuffer;
		}
	}

	Unlock();
	return reinterpret_cast<StdAudioSpeaker360XBuffer*>(SA_ERROR_SPEAKER_OUT_OF_BUFFERS);
}

StdAudio::SA_ERROR StdAudio::StdAudioSpeaker360XBufferPool::Release(StdAudio::StdAudioSpeaker360XBuffer* pXBuffer) // FUNCTION: SHH360 0x82bee9c8
{
	Lock();

	if (!pXBuffer->IsInUse())
	{
		m_Lock.Unlock();
		STDAUDIO_DEBUG("Buffer not in use");
		return SA_ERROR_BUFFER_NOT_IN_USE;
	}
	pXBuffer->Reset();
	m_PacketsReleased++;









	Unlock();
	return SA_ERROR_OK;
}

unsigned int StdAudio::StdAudioSpeaker360XBufferPool::GetHunger() // FUNCTION: SHH360 0x82beea98
{
	// The original increases hunger by seven for each outstanding packet.
	return BUFFER_COUNT - 1 + 7 * (m_PacketsAcquired - m_PacketsReleased);
}


// Compiler-generated in this object:
// FUNCTION: SHH360 0x82bee8f0 ??_GStdAudioSpeaker360XBuffer@StdAudio@@QAAPAXI@Z
// FUNCTION: SHH360 0x82beec70 ??_EStdAudioSpeaker360XBufferPool@StdAudio@@UAAPAXI@Z
#endif

// FUNCTION: SHH360 0x8319f358 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f398 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f3d8 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f418 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1af8 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1b08 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1b18 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1b28 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
