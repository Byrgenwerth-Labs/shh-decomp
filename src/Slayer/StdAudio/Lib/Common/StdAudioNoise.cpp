#include "../../StdAudioGenerator.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioMath.h"
#include "../../StdAudioFilter.h"














StdAudio::SA_ERROR StdAudio::StdAudioNoise::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c486f0 // FUNCTION: SHH360 0x82bc9f90
{
	unsigned int nRequestedSamples = DetermineFramesToProcess(timeToWork);
	if (!m_ppOutput)
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(m_ppOutput->Lock()))
		return SA_ERROR_CANNOT_LOCK;

	float* pfNoise;
	unsigned int nActualSamples;
	m_ppOutput->AcquireInputBuffer(nRequestedSamples, &pfNoise, nActualSamples);
	// Unused: retail keeps both stores.
	unsigned int nActualSamplesOriginal = nActualSamples;
	float* pfNoiseOriginal = pfNoise;
	while (nActualSamples--)
	{
		*pfNoise += StdAudioMath::RandomFloat();
		pfNoise++;
	}
	m_ppOutput->ReleaseInputBuffer();
	m_ppOutput->Unlock();
	return StdAudioProcess::Heartbeat(timeToWork);
















}

// FUNCTION: SHH360 0x8319b0d8 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319b118 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319b158 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319b198 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319b1d8 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1118 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1128 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1138 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1148 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
