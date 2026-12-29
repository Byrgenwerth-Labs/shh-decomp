// include: c:\slayer\PC
#ifdef _XBOX
#include "Slayer/Standard/TXMLPropertyFormatter.h" // FUNCTION: SHH360 0x82bcc818 static ValidateName
#endif
#include "../../StdAudioEffect.h"
#include "../../StdAudioPatch.h"
#include "StdAudioProperty.h"
#include "../../StdAudioMath.h"
#include "../../StdAudioEvent.h"
#include <TXMLPropertyFormatter.hpp>
namespace
{
const float DefaultPitch = 0.0f;
const float DefaultPitchMin = 0.0f;
const float DefaultPitchMax = 0.0f;
}




StdAudio::StdAudioPitchShifter::StdAudioPitchShifter() // FUNCTION: SHH 0x10c4c980 // FUNCTION: SHH360 0x82bcd280
{

	m_fPitch = DefaultPitch;
	m_fPitchMin = DefaultPitchMin;
	m_fPitchMax = DefaultPitchMax;
	m_fRandomPitchMod = 0.0f;
	m_fPitchEnd = 0.0f;
	m_fPitchStart = 0.0f;
	m_fPitchAccel = 0.0f;
	m_ppfPitch = 0;
	m_ppfPitchMax = 0;
	m_ppfPitchMin = 0;
	m_ppfInput = 0;
	m_ppOutput = 0;
	m_Type = SA_ITEM_PITCH;
	m_Size = sizeof(StdAudioPitchShifter);
	Reset();
}

StdAudio::StdAudioPitchShifter::~StdAudioPitchShifter() // FUNCTION: SHH 0x10c4ca90 // FUNCTION: SHH360 0x82bcc8e8
{
}

StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::PollControlPatches() // FUNCTION: SHH 0x10c4cb00 // FUNCTION: SHH360 0x82bcc930
{

	m_fPitchStart = m_fPitch + m_fRandomPitchMod;
	m_fPitchEnd = m_fPitchStart;
	PollControlPatch(m_ppfPitch, m_fPitch);
	PollControlPatch(m_ppfPitchMax, m_fPitchMax);
	PollControlPatch(m_ppfPitchMin, m_fPitchMin);
	m_fPitchStart = m_fPitch + m_fRandomPitchMod;
	return SA_ERROR_OK;
}

StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::Reset() // FUNCTION: SHH 0x10c4cbc0 // FUNCTION: SHH360 0x82bcd0e8
{


	m_fRandomPitchMod = StdAudioMath::RandomFloat(m_fPitchMin, m_fPitchMax);
	for (unsigned int i = 0; i < sizeof(m_fLastSignal) / sizeof(m_fLastSignal[0]); i++)
		m_fLastSignal[i] = 0.0f;
	return SA_ERROR_OK;


}

StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::Attach() // FUNCTION: SHH 0x10c4cc30 // FUNCTION: SHH360 0x82bcd180
{
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;
	m_ppfInput->SetOutputAlignment(1);
	m_ppfInput->Resize(2 * DEFAULT_BUFFER_LENGTH);
	m_ppfPitch = CacheInputPatch<StdAudioPatchFloat>("Pitch");
	m_ppfPitchMax = CacheInputPatch<StdAudioPatchFloat>("PitchVarMax");
	m_ppfPitchMin = CacheInputPatch<StdAudioPatchFloat>("PitchVarMin");
	return StdAudioPipe::Attach();
}











StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::Detach() // FUNCTION: SHH 0x10c4cd30 // FUNCTION: SHH360 0x82bcc9d0
{
	m_ppfPitch = 0;
	m_ppfPitchMax = 0;
	m_ppfPitchMin = 0;
	m_ppfInput = 0;
	return StdAudioPipe::Detach();
}


unsigned int StdAudio::StdAudioPitchShifter::CalculateRequestedInputSamples(unsigned int nActualOutputSamples) // FUNCTION: SHH 0x10c4cd70 // FUNCTION: SHH360 0x82bcc9e8
{
	float fPitchAverage = StdAudioMath::SemitonesToRatio((m_fPitchEnd + m_fPitchStart) / 2.0);
	float fRequestedInputSamples = nActualOutputSamples * fPitchAverage;
	int nRequestedInputSamples = static_cast<int>(fRequestedInputSamples);
	if (static_cast<int>(fRequestedInputSamples) != fRequestedInputSamples)
		nRequestedInputSamples++;
	if (m_fPitchEnd != m_fPitchStart)
	{
		m_fPitchEnd = StdAudioMath::SemitonesToRatio(m_fPitchEnd);
		m_fPitchStart = StdAudioMath::SemitonesToRatio(m_fPitchStart);
		m_fPitchAccel = (m_fPitchStart - m_fPitchEnd) / nActualOutputSamples;
	}
	else
	{
		m_fPitchStart = StdAudioMath::SemitonesToRatio(m_fPitchEnd);
		m_fPitchEnd = m_fPitchStart;
		m_fPitchAccel = 0.0f;
	}
	return nRequestedInputSamples;
}
















void StdAudio::StdAudioPitchShifter::Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c4cee0 // FUNCTION: SHH360 0x82bccb30
{
	float fInputPatchOffset = 0.0f;
	float fFirstSampleAmount;
	float fSecondSampleAmount;
	float fPitch = m_fPitchEnd;
	while (nActualOutputSamples)
	{
		fPitch += m_fPitchAccel;
		fSecondSampleAmount = fInputPatchOffset - static_cast<unsigned int>(fInputPatchOffset);
		fFirstSampleAmount = 1.0 - fSecondSampleAmount;
		if (static_cast<unsigned int>(fInputPatchOffset) + 1.0 >= nActualInputSamples)
			*pfOutput++ += pfInput[static_cast<unsigned int>(fInputPatchOffset)];
		else
			*pfOutput++ += fFirstSampleAmount * pfInput[static_cast<unsigned int>(fInputPatchOffset)] +
#ifdef _XBOX
				fSecondSampleAmount * pfInput[static_cast<unsigned int>(fInputPatchOffset + 1.0f)];
#else
				fSecondSampleAmount * pfInput[static_cast<unsigned int>(fInputPatchOffset + 1.0)];
#endif

		fInputPatchOffset += fPitch;
		nActualOutputSamples--;
		if (static_cast<unsigned int>(fInputPatchOffset) >= nActualInputSamples)
			break;
	}
}























StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::CreatePatches() // FUNCTION: SHH 0x10c4d110 // FUNCTION: SHH360 0x82bccc50
{
	SA_ERROR error = StdAudioPipe::CreatePatches();
	if (IsError(error))
		return error;
	m_ppfPitch = ProvideInputPatch("Pitch");
	if (IsError(m_ppfPitch))
		return SA_ERROR_CANNOT_ATTACH;
	m_ppfPitchMax = ProvideInputPatch("PitchVarMax");
	if (IsError(m_ppfPitchMax))
		return SA_ERROR_CANNOT_ATTACH;
	m_ppfPitchMin = ProvideInputPatch("PitchVarMin");
	if (IsError(m_ppfPitchMin))
		return SA_ERROR_CANNOT_ATTACH;
	return SA_ERROR_OK;
}







StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c4d220 // FUNCTION: SHH360 0x82bccd40
{
	switch (pCurrentEvent->m_EventType)
	{
	case SA_EVENT_START:
		Reset();
		break;
	}
	return StdAudioEffect::ProcessEvent(pCurrentEvent);



}

StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::CreatePlugs() // FUNCTION: SHH 0x10c4d260 // FUNCTION: SHH360 0x82bccda0
{
	SA_ERROR error = StdAudioPipe::CreatePlugs();
	if (IsError(error))
		return error;
	if (IsError(ProvideInputPlug("Pitch")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("PitchVarMax")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("PitchVarMin")))
		return SA_ERROR_CANNOT_ATTACH;
	return SA_ERROR_OK;
}








float StdAudio::StdAudioPitchShifter::GetPlugControlVariable(StdAudio::StdAudioString sPlugName) const // FUNCTION: SHH 0x10c4d340 // FUNCTION: SHH360 0x82bcce88
{
	if (sPlugName == "Pitch")
		return m_fPitch;
	else if (sPlugName == "PitchVarMax")
		return m_fPitchMax;
	else if (sPlugName == "PitchVarMin")
		return m_fPitchMin;
	return StdAudioProcess::GetPlugControlVariable(sPlugName);
}




void StdAudio::StdAudioPitchShifter::SetPlugControlVariable(StdAudio::StdAudioString sPlugName, float fValue) // FUNCTION: SHH 0x10c4d460 // FUNCTION: SHH360 0x82bccf58
{
	if (sPlugName == "Pitch")
		m_fPitch = fValue;
	else if (sPlugName == "PitchVarMax")
		m_fPitchMax = fValue;
	else if (sPlugName == "PitchVarMin")
		m_fPitchMin = fValue;
	else
		StdAudioProcess::SetPlugControlVariable(sPlugName, fValue);
}



void StdAudio::StdAudioPitchShifter::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c4d530 // The existing XML_Attr dispatch expands differently from the retail stream helpers. // FUNCTION: SHH360 0x82bcd388
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Pitch", m_fPitch);
	f.XML_Attr("PitchVarMax", m_fPitchMax);
	f.XML_Attr("PitchVarMin", m_fPitchMin);
}


void StdAudio::StdAudioPitchShifter::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c4d590 // The existing XML_Attr dispatch expands differently from the retail stream helpers. // FUNCTION: SHH360 0x82bcd400
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	if (bReadOrBinary || m_fPitch != DefaultPitch)
		f.XML_Attr("Pitch", m_fPitch);
	if (bReadOrBinary || m_fPitchMin != DefaultPitchMin)
		f.XML_Attr("PitchVarMin", m_fPitchMin);
	if (bReadOrBinary || m_fPitchMax != DefaultPitchMax)
		f.XML_Attr("PitchVarMax", m_fPitchMax);
}




long StdAudio::StdAudioPitchShifter::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c4d6b0 // FUNCTION: SHH360 0x82bcd028
{

	const float* pValues = reinterpret_cast<const float*>(pProperties);
	m_fPitch = pValues[0];
	m_fPitchMin = pValues[1];
	m_fPitchMax = pValues[2];
	return 3 * sizeof(float);
}

long StdAudio::StdAudioPitchShifter::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c4d6f0 // FUNCTION: SHH360 0x82bcd050
{
	float* pValues = reinterpret_cast<float*>(pProperties);
	pValues[0] = m_fPitch;
	pValues[1] = m_fPitchMin;
	pValues[2] = m_fPitchMax;
	if (bSwapEndian)
	{
		SA_SWAP_PROPERTY_ENDIAN(reinterpret_cast<char*>(pValues));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 1));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 2));
	}
	return 3 * sizeof(float);
}






// Compiler-generated in this object:
// FUNCTION: SHH 0x10c4dd30 ??_GStdAudioPitchShifter@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bcd320

// FUNCTION: SHH360 0x8319bca8 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319bce8 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319bd28 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319bd68 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319bda8 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e12d8 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e12e8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e12f8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1308 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
