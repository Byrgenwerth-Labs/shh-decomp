// include: c:\slayer\PC
#ifdef _XBOX
#include "Slayer/Standard/TXMLPropertyFormatter.h" // FUNCTION: SHH360 0x82bca0b0 static ValidateName
#endif
#include "../../StdAudioGenerator.h"
#include "../../StdAudioKnob.h"
#include "../../StdAudioPatch.h"
#include <math.h>
#include <TXMLPropertyFormatter.hpp>
#include "../../StdAudioFilter.h"











StdAudio::SA_ERROR StdAudio::StdAudioTriangle::Attach() // FUNCTION: SHH 0x10c48860 // FUNCTION: SHH360 0x82bca180
{
	m_pkFrequency = 0;
	return StdAudioPipe::Attach();
}

StdAudio::SA_ERROR StdAudio::StdAudioTriangle::Detach() // FUNCTION: SHH 0x10c48880 // FUNCTION: SHH360 0x82bca190
{
	m_pkFrequency = 0;
	return StdAudioPipe::Detach();
}

StdAudio::SA_ERROR StdAudio::StdAudioTriangle::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c488a0 // STUB: SHH360 0x82bca238
{ // pfTriangleOriginal, fVolume and fFreqAccel are declared ahead of their first use: the X360 _d frame keeps that declaration order (one hash bucket).
#ifdef _XBOX
	unsigned int nRequestedSamples = DetermineFramesToProcess(timeToWork);
#else
	unsigned int nRequestedSamples = 1024;
#endif
	if (!m_ppOutput)
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(m_ppOutput->Lock()))
		return SA_ERROR_CANNOT_LOCK;

	float* pfTriangle;
	float* pfTriangleOriginal;
	unsigned int nActualSamples;
	float fVolume;
	float fFreqAccel;
	m_ppOutput->AcquireInputBuffer(nRequestedSamples, &pfTriangle, nActualSamples);
	unsigned int nSampleRate = static_cast<float>(m_MinorType.m_SampleRate); // The original converts the stored rate through floating point.

	float fFreqStart = 440.0f;
	float fFreqEnd = 440.0f;
	if (m_pkFrequency)
	{
		fFreqStart = m_pkFrequency->Get();
		fFreqEnd = m_pkFrequency->GetNext();
	}

	float fFreqStepStart, fFreqStepEnd;
	float fVolStart = 1.0f;
	float fVolEnd = 1.0f;
	fFreqStepStart = fVolStart / (nSampleRate / fFreqStart / 4.0f);
	if (m_fStep < 0)
		m_fStep = -fFreqStepStart;
	else
		m_fStep = fFreqStepStart;
	fFreqStepEnd = fVolEnd / (nSampleRate / fFreqEnd / 4.0f);
	if (m_fStep < 0)
		fFreqStepEnd = -fFreqStepEnd;

	fFreqAccel = (fFreqStepEnd - m_fStep) / nActualSamples;
	float fVolAccel = (fVolEnd - fVolStart) / nActualSamples;
	fVolume = fVolStart;
	// The PC code preserves the input range for the original diagnostics.
	unsigned int nActualSamplesOriginal = nActualSamples;
	pfTriangleOriginal = pfTriangle;
	while (nActualSamples--)
	{
		if (fabsf(m_fCurrent + m_fStep) > 1.0)
		{
			if (m_fCurrent > 0)
				m_fCurrent = static_cast<float>(2.0 - m_fCurrent - m_fStep);
			else
				m_fCurrent = static_cast<float>(-2.0 - m_fCurrent - m_fStep);
			m_fStep = -m_fStep;
			fFreqAccel = -fFreqAccel;
		}
		else
			m_fCurrent += m_fStep;
		m_fStep += fFreqAccel;
		fVolume += fVolAccel;
		*pfTriangle += fVolume * m_fCurrent;
		pfTriangle++;
	}

	m_ppOutput->ReleaseInputBuffer();
	m_ppOutput->Unlock();
	return StdAudioProcess::Heartbeat(timeToWork);
}



















































































void StdAudio::StdAudioOscillator::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c48cc0 // The existing XML_Attr dispatch expands differently from the retail stream helpers. // FUNCTION: SHH360 0x82bca438
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Current", m_fCurrent);
	f.XML_Attr("Max", m_fMax);
	f.XML_Attr("Step", m_fStep);
}

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82bca1a0 ?Get@?$StdAudioKnobBase@M@StdAudio@@QAAMXZ

// FUNCTION: SHH360 0x8319b438 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319b478 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319b4b8 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319b4f8 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319b538 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1198 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e11a8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e11b8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e11c8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
