#ifndef STDAUDIOBUFFER_H
#define STDAUDIOBUFFER_H

#include "Lib/Common/StdAudioMemory.h"
#include "../Standard/StdMemory.h"

namespace StdAudio
{
// Inferred names for the mixer period and double-buffered sample count.
#ifdef _XBOX
const unsigned int DEFAULT_PROCESS_FRAMES = 384;
#else
const unsigned int DEFAULT_PROCESS_FRAMES = 512;
#endif
const unsigned int DEFAULT_BUFFER_LENGTH = 2 * DEFAULT_PROCESS_FRAMES;

template <class T>
struct StdAudioBuffer : public StdAudioObject
{
	StdAudioBuffer(unsigned int);
	StdAudioBuffer();
	StdAudioBuffer(const StdAudioBuffer&);
	~StdAudioBuffer()
	{
		if (m_Buffer)
			StdAudioMemory::Free(m_Buffer);
	}
	void Resize(unsigned int newSize);
	unsigned int Length()
	{
		if (!m_Buffer)
			return 0;
		return m_Length;
	}
	T* GetElement(unsigned int offset)
	{
		if (!m_Buffer)
			return 0;
		if (offset >= m_Length)
			return reinterpret_cast<T*>(SA_ERROR_INDEX_OUT_OF_BOUNDS);
		else
			return m_Buffer + offset;
	}
	// FUNCTION: SHH360 0x82baea40 ??A?$StdAudioBuffer@M@StdAudio@@QAAPAMI@Z
	// FUNCTION: SHH360 0x82baec58 ??A?$StdAudioBuffer@F@StdAudio@@QAAPAFI@Z
	// FUNCTION: SHH360 0x82baee60 ??A?$StdAudioBuffer@D@StdAudio@@QAAPADI@Z
	T* operator[](unsigned int offset) { return GetElement(offset); }
	T* Begin() { return m_Buffer; }
	T* End();
protected:
	unsigned int m_Length;
	T* m_Buffer;
};

template <class T>
inline StdAudioBuffer<T>::StdAudioBuffer()
{
	m_Length = DEFAULT_BUFFER_LENGTH;
	Mem_PushCategory("StdAudioBuffer", MEMORYGROUP_AUDIO);
	m_Buffer = static_cast<T*>(StdAudioMemory::Malloc(m_Length * sizeof(T)));
	Mem_PopCategory("StdAudioBuffer");
	if (m_Buffer)
	{
		for (unsigned int i = 0; i < m_Length; ++i)
			m_Buffer[i] = T();
	}
}

template <class T>
inline void StdAudioBuffer<T>::Resize(unsigned int newSize)
{
	if (newSize == m_Length)
		return;
	m_Length = 0;
	if (m_Buffer)
		StdAudioMemory::Free(m_Buffer);
	m_Length = newSize;
	if (newSize)
	{
		Mem_PushCategory("StdAudioBuffer", MEMORYGROUP_AUDIO);
		m_Buffer = static_cast<T*>(StdAudioMemory::Malloc(newSize * sizeof(T)));
		Mem_PopCategory("StdAudioBuffer");
		if (m_Buffer)
		{
			for (unsigned int i = 0; i < m_Length; ++i)
				m_Buffer[i] = T();
		}
	}
	else
	{
		m_Buffer = 0;
	}
}
}

#endif
