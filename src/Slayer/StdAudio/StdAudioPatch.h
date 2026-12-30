#ifndef STDAUDIOPATCH_H
#define STDAUDIOPATCH_H
#include <string.h>
#include "StdAudioProcess.h"
#include "StdAudioPatchType.h"
#include "StdAudioBuffer.h"
#include "Lib/Common/StdAudioDebug.h"
#include <limits.h>
#include "StdAudioEvent.h"
#include <TXMLPropertyFormatter.h>
#include "StdAudioContext.h"
namespace StdAudio
{
template <class T>
struct StdAudioPatchBase : public StdAudioProcess
{
	SA_PATCH_MAJOR_TYPE m_MajorType;
	StdAudioPatchMinorType m_MinorType;
#ifndef _XBOX
	StdAudioSafeBool m_bBufferEnabled;
	StdAudioSafeBool unk5C;
#endif
protected:
	unsigned int m_nWriters;
	unsigned int m_nReaders;
	int m_idReader;
	unsigned int m_InputRangeBegin;
	unsigned int m_InputRangeEnd;
	// Like the input range, Begin advances ahead of End until the next heartbeat.
	unsigned int m_OutputRangeBegin;
	unsigned int m_OutputRangeEnd;
	unsigned int m_BufferLengthThisCycle;
	unsigned int m_BufferLengthNextCycle;
	unsigned short m_nInputAlignment;
	unsigned short m_nOutputAlignment;
	volatile bool m_bInputJustReceivedHeartbeat; // volatile: producer and consumer heartbeat flags
	volatile bool m_bOutputJustReceivedHeartbeat; // volatile: producer and consumer heartbeat flags
	StdAudioBuffer<T> m_Buffer;
	StdAudioLock m_LockBufferResize;
	unsigned int m_nActualBufferLength;
#ifdef _XBOX
	StdAudioSafeBool m_bBufferEnabled;
#endif
public:
	StdAudioPatchBase();
	StdAudioPatchBase(SA_PATCH_MAJOR_TYPE*, StdAudioPatchMinorType*);
	void SetInputAlignment(const unsigned int newAlignment) { m_nInputAlignment = static_cast<unsigned short>(newAlignment); }
	void SetOutputAlignment(const unsigned int newAlignment) { m_nOutputAlignment = static_cast<unsigned short>(newAlignment); }
	unsigned short GetInputAlignment() { return m_nInputAlignment; }
	unsigned short GetOutputAlignment() { return m_nOutputAlignment; }
	SA_ERROR AcquireInputBuffer(unsigned int requestedSize, T** inputBuffer, unsigned int& actualSize);
	SA_ERROR QueryInputBuffer(unsigned int, T**, unsigned int&, bool&);
	SA_ERROR ReleaseInputBuffer();
	SA_ERROR AcquireOutputBuffer(const unsigned int requestedSize, T** outputBuffer, unsigned int& actualSize);
	SA_ERROR QueryOutputBuffer(const unsigned int, T**, unsigned int&, bool);
	SA_ERROR ReleaseOutputBuffer();
	unsigned int GetHunger();
	bool HasWriters(); bool HasReaders();
	bool IsSendingOutput(); bool IsReceivingInput();
	SA_ERROR Dump();
	virtual ~StdAudioPatchBase()
	{
#ifndef _XBOX
		if (unk5C) {
			STDAUDIO_DEBUG("Patch destroyed while I/O operation is pending:");
			DumpToDebug();
		}
#endif
	}
	virtual SA_ERROR Reset();
	virtual SA_ERROR AddReader(int idReader);
	virtual SA_ERROR ChangeImpedance(SA_PATCH_MAJOR_TYPE* pMajorType, StdAudioPatchMinorType* pMinorType);
	virtual SA_ERROR RemoveReader(int idReader);
	virtual unsigned int GetSize();
	virtual SA_ERROR Resize(unsigned int newSize);
	virtual SA_ERROR EnableBuffer();
	virtual SA_ERROR DisableBuffer();
	virtual bool IsBufferEnabled();
	virtual unsigned int Length();
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual SA_ERROR Purge();
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual SA_ERROR Detach();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};






enum { SA_MAX_PATCH_READERS = 16 };

template <class T>
inline SA_ERROR StdAudioPatchBase<T>::AcquireOutputBuffer(const unsigned int requestedSize, T** outputBuffer, unsigned int& actualSize) // FUNCTION: SHH 0x10c384f0 // MATCH-PENDING: R17, one code-free statement (line 91) at X360 _d lines 506-509 (no code there; owner ruling 2026-12-11) // FUNCTION: SHH360 0x82bbe110
{
#ifdef _XBOX
	m_nReaders++;
#else
	m_nReaders++; if (0) {}
#endif
	if (!IsBufferEnabled())
		EnableBuffer();

	if (m_bOutputJustReceivedHeartbeat == false)
	{
		unsigned int nOutputRangeSize = m_OutputRangeBegin - m_OutputRangeEnd;
		actualSize = nOutputRangeSize;
		if (outputBuffer != NULL)
			*outputBuffer = m_Buffer.Begin() + m_InputRangeEnd;
		if (m_nReaders >= SA_MAX_PATCH_READERS)
			return SA_WARNING_TOO_MANY_OUTPUTS;
	}
	else
	{
		m_bOutputJustReceivedHeartbeat = false;
		m_OutputRangeBegin += requestedSize;
		if (m_OutputRangeBegin > m_BufferLengthThisCycle)
			m_OutputRangeBegin = m_BufferLengthThisCycle;
		if (m_OutputRangeEnd <= m_InputRangeEnd && m_OutputRangeBegin >= m_InputRangeEnd)
			m_OutputRangeBegin = m_InputRangeEnd;
		m_OutputRangeBegin = (m_OutputRangeBegin / m_nOutputAlignment) * m_nOutputAlignment;
		if (m_OutputRangeBegin < m_OutputRangeEnd)
			m_OutputRangeBegin = m_OutputRangeEnd;
		actualSize = m_OutputRangeBegin - m_OutputRangeEnd;
		if (outputBuffer != NULL)
			*outputBuffer = m_Buffer.Begin() + m_OutputRangeEnd;
	}

	if (!actualSize)
		return SA_ERROR_PATCH_EMPTY;
	return SA_ERROR_OK;
}










































































































































#ifdef _XBOX
template <class T> inline SA_ERROR StdAudioPatchBase<T>::AcquireInputBuffer(unsigned int requestedSize, T** inputBuffer, unsigned int& actualSize) {
	++m_nWriters;
	if (m_nWriters > SA_MAX_PATCH_READERS) STDAUDIO_DEBUG("Maximum patch writers exceeded");
#else
template <class T>
inline SA_ERROR StdAudioPatchBase<T>::AcquireInputBuffer(unsigned int requestedSize, T** inputBuffer, unsigned int& actualSize)
{
	++m_nWriters; if (m_nWriters > SA_MAX_PATCH_READERS)
		STDAUDIO_DEBUG("Maximum patch writers exceeded");
#endif

	if (!IsBufferEnabled())
		EnableBuffer();

	if (!m_bInputJustReceivedHeartbeat)
	{
		unsigned int nInputRangeSize = m_InputRangeBegin - m_InputRangeEnd;
		actualSize = nInputRangeSize;
		if (inputBuffer)
			*inputBuffer = m_Buffer.Begin() + m_InputRangeEnd;
		if (m_nWriters >= SA_MAX_PATCH_READERS)
			return SA_WARNING_TOO_MANY_INPUTS;
	}
	else
	{
		m_bInputJustReceivedHeartbeat = false;
		m_InputRangeBegin += requestedSize;
		if (m_InputRangeBegin >= m_Buffer.Length())
			m_InputRangeBegin = m_Buffer.Length() - 1;
		if (m_InputRangeEnd < m_OutputRangeEnd && m_InputRangeBegin >= m_OutputRangeEnd)
			m_InputRangeBegin = m_OutputRangeEnd - 1;
		m_InputRangeBegin = (m_InputRangeBegin / m_nInputAlignment) * m_nInputAlignment;
		if (m_InputRangeBegin < m_InputRangeEnd)
			m_InputRangeBegin = m_InputRangeEnd;
		actualSize = m_InputRangeBegin - m_InputRangeEnd;
		if (inputBuffer)
			*inputBuffer = m_Buffer.Begin() + m_InputRangeEnd;
	}

	if (!actualSize)
		return SA_INFORMATION_PATCH_FULL;
	return SA_ERROR_OK;
}
























































































































































#ifdef _XBOX
template <class T> inline SA_ERROR StdAudioPatchBase<T>::ReleaseInputBuffer() {
	m_nWriters--;
	if (m_nWriters > SA_MAX_PATCH_READERS) STDAUDIO_DEBUG("Maximum patch writers exceeded");
#else
template <class T>
inline SA_ERROR StdAudioPatchBase<T>::ReleaseInputBuffer()
{
	m_nWriters--; if (m_nWriters > SA_MAX_PATCH_READERS)
		STDAUDIO_DEBUG("Maximum patch writers exceeded");
#endif
	return SA_ERROR_OK;
}



















































































































































































template <class T> inline SA_ERROR StdAudioPatchBase<T>::ReleaseOutputBuffer() // FUNCTION: SHH 0x10c386e0 // FUNCTION: SHH360 0x82bbdad8
{
	m_nReaders--;
	STD_XBOX_ONLY(if (m_nReaders == UINT_MAX) { STDAUDIO_DEBUG("Spurious ReleaseOutputBuffer() -- ignored"); m_nReaders = 0; return SA_ERROR_OK; })
#ifdef _XBOX
	if (m_nReaders > SA_MAX_PATCH_READERS) {
#else
	if (m_nReaders == UINT_MAX) {
#endif
		STD_PC_ONLY(STDAUDIO_DEBUG("Spurious ReleaseOutputBuffer() -- ignored"); m_nReaders = 0; return SA_ERROR_OK; })
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Maximum patch readers exceeded"); })
#ifdef _XBOX
	return SA_ERROR_OK;
#else
	if (m_nReaders > SA_MAX_PATCH_READERS)
	{
		STDAUDIO_DEBUG("Maximum patch readers exceeded");
	}
	return SA_ERROR_OK;
#endif
}


struct StdAudioPatchFloat : public StdAudioPatchBase<float>
{
	StdAudioPatchFloat()
	{
		m_Type = SA_ITEM_PATCH;
		m_Size = sizeof(StdAudioPatchFloat);
		m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
		m_MinorType.m_Format = SA_PATCH_RAW;
		m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
		m_MinorType.m_BitsPerSample = 32;
		m_MinorType.m_NumChannels = 1;
		m_MinorType.m_SampleRate = 44100;
	}
	virtual ~StdAudioPatchFloat() {}
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioPatchFloat"; } // FUNCTION: SHH360 0x82bad2a8
};
struct StdAudioPatchByte : public StdAudioPatchBase<char>
{
	StdAudioPatchByte()
	{
		m_Type = SA_ITEM_PATCH;
		m_Size = sizeof(StdAudioPatchByte);
		m_MinorType.m_Intrinsic = SA_INTRINSIC_BYTE;
		m_MinorType.m_BitsPerSample = 8;
	}
	virtual ~StdAudioPatchByte() {}
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioPatchByte"; } // FUNCTION: SHH360 0x82bad2c8
};

struct StdAudioPatchInt16 : public StdAudioPatchBase<short>
{
	StdAudioPatchInt16()
	{
		m_Type = SA_ITEM_PATCH;
		m_Size = sizeof(StdAudioPatchInt16);
		m_MinorType.m_Intrinsic = SA_INTRINSIC_INT16;
		m_MinorType.m_BitsPerSample = 16;
	}
	virtual ~StdAudioPatchInt16() {}
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioPatchInt16"; } // FUNCTION: SHH360 0x82bad2b8
};

// FUNCTION: SHH360 0x82bbaa80 ?HasWriters@?$StdAudioPatchBase@M@StdAudio@@QAA_NXZ
template <class T>
inline bool StdAudioPatchBase<T>::HasWriters()
{
	return m_nWriters > 0;
}

// FUNCTION: SHH360 0x82bbab58 ?HasReaders@?$StdAudioPatchBase@D@StdAudio@@QAA_NXZ
template <class T>
inline bool StdAudioPatchBase<T>::HasReaders()
{
	return m_nReaders > 0;
}
// FUNCTION: SHH360 0x82bb0240 ?IsSendingOutput@?$StdAudioPatchBase@M@StdAudio@@QAA_NXZ
// FUNCTION: SHH360 0x82bb0b88 ?IsSendingOutput@?$StdAudioPatchBase@F@StdAudio@@QAA_NXZ
// FUNCTION: SHH360 0x82bb14d0 ?IsSendingOutput@?$StdAudioPatchBase@D@StdAudio@@QAA_NXZ
template <class T>
inline bool StdAudioPatchBase<T>::IsSendingOutput()
{
	return m_OutputRangeBegin != m_OutputRangeEnd || m_nReaders != 0;
}
// FUNCTION: SHH360 0x82bb0210 ?IsReceivingInput@?$StdAudioPatchBase@M@StdAudio@@QAA_NXZ
// FUNCTION: SHH360 0x82bb0b58 ?IsReceivingInput@?$StdAudioPatchBase@F@StdAudio@@QAA_NXZ
// FUNCTION: SHH360 0x82bb14a0 ?IsReceivingInput@?$StdAudioPatchBase@D@StdAudio@@QAA_NXZ
template <class T>
inline bool StdAudioPatchBase<T>::IsReceivingInput()
{
	return m_InputRangeBegin != m_InputRangeEnd || m_nWriters != 0;
}

template <class T>
inline StdAudioPatchBase<T>::StdAudioPatchBase()
{
	m_idReader = 0;
	m_MajorType = SA_PATCH_AUDIO;
	m_MinorType.m_Format = SA_PATCH_RAW;
	m_MinorType.m_NumChannels = 1;
	m_nInputAlignment = 4;
	m_nOutputAlignment = 4;
	m_nActualBufferLength = m_Buffer.Length();
	m_Buffer.Resize(0);
	m_bBufferEnabled.Set(false);
#ifndef _XBOX
	unk5C.Set(false);
#endif
	Reset();
}

template <class T>
inline SA_ERROR StdAudioPatchBase<T>::Reset()
{
	m_InputRangeBegin = 0;
	m_InputRangeEnd = 0;
	m_OutputRangeBegin = 0;
	m_OutputRangeEnd = 0;
	m_nWriters = 0;
	m_nReaders = 0;
	m_bInputJustReceivedHeartbeat = false;
	m_bOutputJustReceivedHeartbeat = false;
	m_BufferLengthThisCycle = m_Buffer.Length();
	m_BufferLengthNextCycle = m_Buffer.Length();
	if (m_BufferLengthThisCycle)
	{
		for (unsigned int i = 0; i < m_BufferLengthThisCycle; ++i)
#ifdef _XBOX
			*m_Buffer[i] = T();
#else
			*m_Buffer.GetElement(i) = T();
#endif
	}
	return StdAudioProcess::Reset();
}

template <class T>
SA_ERROR StdAudioPatchBase<T>::AddReader(int idReader)
{
	if (!m_idReader || m_idReader == idReader)
	{
		m_idReader = idReader;
		return SA_ERROR_OK;
	}
	return SA_WARNING_NOT_IMPLEMENTED;
}

template <class T>
SA_ERROR StdAudioPatchBase<T>::ChangeImpedance(SA_PATCH_MAJOR_TYPE* pMajorType, StdAudioPatchMinorType* pMinorType)
{
	unsigned int nLengthPerChannel = m_nActualBufferLength / m_MinorType.m_NumChannels;
	if (IsReceivingInput() || IsSendingOutput())
	{
	}
	if (GetName() != "")
	{
	}
	if (IsBufferEnabled())
		DisableBuffer();
	Reset();
	if (pMajorType)
		m_MajorType = *pMajorType;
	if (pMinorType)
		memcpy(&m_MinorType, pMinorType, sizeof(StdAudioPatchMinorType));
	if (m_MinorType.m_NumChannels > 4u)
	{
		SetInputAlignment(m_MinorType.m_NumChannels);
		SetOutputAlignment(m_MinorType.m_NumChannels);
	}
	else
	{
		SetInputAlignment(4);
		SetOutputAlignment(m_MinorType.m_NumChannels);
	}
	SA_ERROR result = SA_ERROR_OK;
	if (m_idReader)
	{
		StdAudioProcess* pReader = m_pContext->LockTurn<StdAudioProcess>(m_idReader);
		if (IsError(pReader))
			return SA_ERROR_CANNOT_LOCK;
		result = pReader->ChangeImpedance(pMajorType, pMinorType);
		pReader->Unlock();
	}
	if (pMinorType->m_NumChannels)
		Resize(pMinorType->m_NumChannels * nLengthPerChannel);
	return result;
}

template <class T>
SA_ERROR StdAudioPatchBase<T>::Heartbeat(const double& timeToWork)
{
	if (m_bInputJustReceivedHeartbeat && m_bOutputJustReceivedHeartbeat)
	{
	}
	m_bInputJustReceivedHeartbeat = true;
	m_bOutputJustReceivedHeartbeat = true;
	if (!IsBufferEnabled())
		EnableBuffer();
	if (!m_nWriters)
	{
		if (m_InputRangeBegin >= m_Buffer.Length() - m_nInputAlignment && m_OutputRangeEnd != 0 && m_OutputRangeEnd <= m_InputRangeEnd)
		{
			m_BufferLengthThisCycle = m_InputRangeBegin;
			m_InputRangeBegin = 0;
		}
		m_InputRangeEnd = m_InputRangeBegin;
	}
	if (!m_nReaders)
	{
		if (m_OutputRangeEnd != m_OutputRangeBegin)
		{
			unsigned int nLastToClear = m_OutputRangeBegin;
			if (m_OutputRangeBegin == m_Buffer.Length())
				nLastToClear--;
			// Original names pStart/pEnd are swapped relative to begin/end.
			char* pStart = reinterpret_cast<char*>(m_Buffer.GetElement(nLastToClear));
			char* pEnd = reinterpret_cast<char*>(m_Buffer.GetElement(m_OutputRangeEnd));
			unsigned int nBytes = pStart - pEnd;
			StdAudioMemory::Memset(m_Buffer.GetElement(m_OutputRangeEnd), 0, nBytes);
		}
		if (m_OutputRangeBegin >= m_BufferLengthThisCycle && m_InputRangeBegin < m_OutputRangeBegin)
			m_OutputRangeBegin = 0;
		m_OutputRangeEnd = m_OutputRangeBegin;
	}
	return StdAudioProcess::Heartbeat(timeToWork);
}

template <class T>
SA_ERROR StdAudioPatchBase<T>::RemoveReader(int)
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

template <class T>
unsigned int StdAudioPatchBase<T>::GetSize()
{
	return m_nActualBufferLength;
}

template <class T>
SA_ERROR StdAudioPatchBase<T>::Resize(unsigned int newSize)
{
	m_nActualBufferLength = newSize;
	if (IsPlaying())
		m_Buffer.Resize(newSize);
	if (!m_Buffer.Length())
		return SA_ERROR_OUT_OF_MEMORY;
	Reset();
	return SA_ERROR_OK;
}

#ifdef _XBOX
template <class T>







inline SA_ERROR StdAudioPatchBase<T>::Dump() // FUNCTION: SHH360 0x82bd6130 ?Dump@?$StdAudioPatchBase@D@StdAudio@@QAA?AW4SA_ERROR@2@XZ
{



	return SA_ERROR_OK;
}
#endif

template <class T>
SA_ERROR StdAudioPatchBase<T>::EnableBuffer()
{
	SA_ERROR status;
	while ((status = m_LockBufferResize.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	if (IsError(status))
		return status;

	// The PC checks the buffer size's sign bit before resizing.
	if (m_nActualBufferLength & (1u << 31))
	{
		m_bBufferEnabled.Set(false);
		m_LockBufferResize.Unlock();
	}
	m_Buffer.Resize(m_nActualBufferLength);
	m_bInputJustReceivedHeartbeat = true;
	m_bOutputJustReceivedHeartbeat = true;
	m_BufferLengthThisCycle = m_nActualBufferLength;
	m_BufferLengthNextCycle = m_nActualBufferLength;
	m_bBufferEnabled.Set(true);
	m_LockBufferResize.Unlock();
	return SA_ERROR_OK;
}

template <class T>
SA_ERROR StdAudioPatchBase<T>::DisableBuffer()
{
	SA_ERROR status;
	while ((status = m_LockBufferResize.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	if (IsError(status))
		return status;
	m_bBufferEnabled.Set(false);
	m_Buffer.Resize(0);
	m_LockBufferResize.Unlock();
	return SA_ERROR_OK;
}

template <class T>
bool StdAudioPatchBase<T>::IsBufferEnabled()
{
	return m_bBufferEnabled.Get();
}

template <class T>
unsigned int StdAudioPatchBase<T>::Length()
{
	return m_nActualBufferLength;
}

template <class T>
SA_ERROR StdAudioPatchBase<T>::Purge()
{
	Reset();
	return SA_ERROR_OK;
}

template <class T>
SA_ERROR StdAudioPatchBase<T>::ProcessEvent(StdAudioEvent* pCurrentEvent)
{
	switch (pCurrentEvent->m_EventType)
	{
	case SA_EVENT_STOP:
#ifndef _XBOX
		if (unk5C)
			break;
#endif
		if (IsBufferEnabled())
			DisableBuffer();
		break;
	case SA_EVENT_START:
		if (IsPlaying())
			break;
		if (!IsBufferEnabled())
			EnableBuffer();
		break;
	}
	return StdAudioProcess::ProcessEvent(pCurrentEvent);
}

template <class T>
SA_ERROR StdAudioPatchBase<T>::Detach()
{
	DisableBuffer();
	Reset();
	m_idReader = 0;
	return StdAudioProcess::Detach();
}

template <class T>
void StdAudioPatchBase<T>::XML_Serialize(TXMLPropertyFormatter& f)
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_EnumAttr("MajorType", reinterpret_cast<unsigned int&>(m_MajorType), g_MajorPatchTypeMap);
	f.XML_EnumAttr("MinorFormatType", reinterpret_cast<unsigned int&>(m_MinorType.m_Format), g_MinorPatchFormatTypeMap);
	f.XML_EnumAttr("IntrinsicType", reinterpret_cast<unsigned int&>(m_MinorType.m_Intrinsic), g_IntrinsicTypeMap);
	f.XML_Attr("InputAlignment", m_nInputAlignment);
	f.XML_Attr("OutputAlignment", m_nOutputAlignment);
	f.XML_Attr("BitsPerSample", m_MinorType.m_BitsPerSample);
	f.XML_Attr("NumChannels", m_MinorType.m_NumChannels);
	f.XML_Attr("SampleRate", m_MinorType.m_SampleRate);
}
}

#endif
