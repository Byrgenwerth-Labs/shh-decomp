
#include "../../StdAudioEffect.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioMath.h"
#include <math.h>

















StdAudio::StdAudioPitchGainStripped::StdAudioPitchGainStripped() // FUNCTION: SHH 0x10c4c510 // FUNCTION: SHH360 0x82bcc538
{
	m_Type = SA_ITEM_PITCH_GAIN;
	m_Size = sizeof(StdAudioPitchGainStripped);
}

StdAudio::StdAudioPitchGainStripped::~StdAudioPitchGainStripped() // FUNCTION: SHH 0x10c4c550 // FUNCTION: SHH360 0x82bcc598
{
}

StdAudio::SA_ERROR StdAudio::StdAudioPitchGainStripped::PollControlPatches() // FUNCTION: SHH 0x10c4c570 // FUNCTION: SHH360 0x82bcc5a8
{
	float fOriginalPitch = m_fPitch;
	float fOriginalVolume = m_fVolume;

	m_fPitchStart = StdAudioMath::SemitonesToRatio(m_fPitch + m_fRandomPitchMod);
	m_fPitchEnd = m_fPitch == fOriginalPitch
		? m_fPitchStart
		: StdAudioMath::SemitonesToRatio(m_fPitch + m_fRandomPitchMod);

	m_fVolumeStart = m_fVolumeScalar * StdAudioMath::DecibelsToVoltage(m_fVolume + m_fRandomVolMod);
	m_fVolumeEnd = m_fVolume == fOriginalVolume
		? m_fVolumeStart
		: m_fVolumeScalar * StdAudioMath::DecibelsToVoltage(m_fVolume + m_fRandomVolMod);
	return SA_ERROR_OK;
}





















StdAudio::SA_ERROR StdAudio::StdAudioPitchGainStripped::Attach() // FUNCTION: SHH 0x10c4c730 // FUNCTION: SHH360 0x82bcc768
{
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;

	m_ppfInput->AddReader(m_Id);
	m_ppfInput->SetOutputAlignment(1);
	m_ppfInput->Resize(2 * DEFAULT_BUFFER_LENGTH);
	return StdAudioPipe::Attach();
}
















StdAudio::SA_ERROR StdAudio::StdAudioPitchGainStripped::CreatePatches() // FUNCTION: SHH 0x10c4c7d0 // FUNCTION: SHH360 0x82bcc6b0
{
	SA_ERROR error = StdAudioPipe::CreatePatches();
	if (IsError(error))
		return error;
	return SA_ERROR_OK;



}

StdAudio::SA_ERROR StdAudio::StdAudioPitchGainStripped::CreatePlugs() // FUNCTION: SHH 0x10c4c810 // FUNCTION: SHH360 0x82bcc6f8
{
	return StdAudioPipe::CreatePlugs();
}

void StdAudio::StdAudioPitchGainStripped::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c4c830 // FUNCTION: SHH360 0x82bcc700
{
	StdAudioPitchGain::XML_Serialize(f);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10c4c940 ??_GStdAudioPitchGainStripped@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bcc708

// FUNCTION: SHH360 0x8319baf8 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319bb38 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319bb78 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319bbb8 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319bbf8 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1298 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e12a8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e12b8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e12c8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
