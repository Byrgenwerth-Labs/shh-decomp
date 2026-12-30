// include: c:\slayer\PC
#ifdef _XBOX
#include "Slayer/Standard/TXMLPropertyFormatter.h" // FUNCTION: SHH360 0x82bd8440 static ValidateName
#endif
#include "../../StdAudioEffect.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioPatch.h"
#include "StdAudioProperty.h"
#include "StdAudioDebug.h"
#include <TXMLPropertyFormatter.hpp>
namespace
{
// Inferred name for the XML enumeration table.
const float defaultFrequency = 0.85f;
const float defaultQ = 0.5f;
const char* s_FilterTypeNames[] = { "LowPass", "BandPass", "HighPass", "Notch", 0 };
}















StdAudio::StdAudioStateVariableFilter::StdAudioStateVariableFilter() // FUNCTION: SHH 0x10c5e720 // FUNCTION: SHH360 0x82bd8510
{
	m_fLow = 0.0f;
	m_fBand = 0.0f;
	m_fHigh = 0.0f;
	m_fNotch = 0.0f;
	m_fFrequency = defaultFrequency;
	m_fQ = defaultQ;
	m_fDelay1 = 0.0f;
	m_fDelay2 = 0.0f;
	m_ppfInput = 0;
	m_ppOutput = 0;
	m_ppfFrequency = 0;
	m_ppfQ = 0;
	m_Type = SA_ITEM_STATE_VARIABLE_FILTER;
	m_FilterType = FilterType_Band;
	m_Size = sizeof(StdAudioStateVariableFilter);
}

StdAudio::StdAudioStateVariableFilter::~StdAudioStateVariableFilter() // FUNCTION: SHH 0x10c5e830 // FUNCTION: SHH360 0x82bd85c0
{
}

StdAudio::SA_ERROR StdAudio::StdAudioStateVariableFilter::PollControlPatches() // FUNCTION: SHH 0x10c5e8a0 // FUNCTION: SHH360 0x82bd8608
{
	PollControlPatch(m_ppfFrequency, m_fFrequency);
	PollControlPatch(m_ppfQ, m_fQ);

	if (m_fFrequency > 1.0)
		m_fFrequency = 1.0f;

	if (m_fFrequency < 0.0)
		m_fFrequency = 0.0f;

	STD_XBOX_ONLY(if (m_fQ < defaultQ) m_fQ = defaultQ;)
	STD_PC_ONLY(if (m_fQ < 0.5) m_fQ = 0.5f;)

	return SA_ERROR_OK;
}

StdAudio::SA_ERROR StdAudio::StdAudioStateVariableFilter::Attach() // FUNCTION: SHH 0x10c5e980 // FUNCTION: SHH360 0x82bd86a8
{
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;

	m_ppfFrequency = CacheInputPatch<StdAudioPatchFloat>("Frequency");
	m_ppfQ = CacheInputPatch<StdAudioPatchFloat>("Q");
	return StdAudioPipe::Attach();
}

StdAudio::SA_ERROR StdAudio::StdAudioStateVariableFilter::Detach() // FUNCTION: SHH 0x10c5ea20 // FUNCTION: SHH360 0x82bd8768
{
	m_ppfFrequency = 0;
	m_ppfQ = 0;
	m_ppfInput = 0;
	return StdAudioPipe::Detach();
}

StdAudio::SA_ERROR StdAudio::StdAudioStateVariableFilter::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c5ea60 // FUNCTION: SHH360 0x82bd8780
{
	switch (pCurrentEvent->m_EventType)
	{
		case SA_EVENT_START:
			m_fDelay1 = 0.0f;
			m_fDelay2 = 0.0f;
			break;
	}

	return StdAudioEffect::ProcessEvent(pCurrentEvent);

}


unsigned int StdAudio::StdAudioStateVariableFilter::CalculateRequestedInputSamples(unsigned int nActualOutputSamples) // FUNCTION: SHH 0x10c5eac0 // FUNCTION: SHH360 0x82bd87a0
{
	return nActualOutputSamples;
}


void StdAudio::StdAudioStateVariableFilter::Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c5ead0 // FUNCTION: SHH360 0x82bd87a8
{
	while (nActualInputSamples)
	{
		m_fLow = m_fDelay2 + m_fFrequency * m_fDelay1;
		m_fHigh = *pfInput - m_fLow - m_fQ * m_fDelay1;
		++pfInput;
		m_fBand = m_fFrequency * m_fHigh + m_fDelay1;
		m_fNotch = m_fHigh + m_fLow;
		m_fDelay1 = m_fBand;
		m_fDelay2 = m_fLow;
		if (IsError(m_fDelay1))
			m_fDelay1 = 0.0f;
		if (IsError(m_fDelay2))
			m_fDelay2 = 0.0f;
		switch (m_FilterType)
		{
			case FilterType_High:
				*pfOutput += m_fHigh;
				++pfOutput;
				break;
			case FilterType_Low:
				*pfOutput += m_fLow;
				++pfOutput;
				break;
			case FilterType_Band:
				*pfOutput += m_fBand;
				++pfOutput;
				break;
			case FilterType_Notch:
				*pfOutput += m_fNotch;
				++pfOutput;
				break;
			default: STDAUDIO_DEBUG("Unknown filter type");
				break;
		}

		--nActualInputSamples;
		--nActualOutputSamples;
	}
}

StdAudio::SA_ERROR StdAudio::StdAudioStateVariableFilter::CreatePatches() // FUNCTION: SHH 0x10c5edc0 // FUNCTION: SHH360 0x82bd8998
{
	SA_ERROR error = StdAudioPipe::CreatePatches();
	if (IsError(error))
		return error;

	m_ppfFrequency = ProvideInputPatch("Frequency");
	if (IsError(m_ppfFrequency))
		return SA_ERROR_CANNOT_ATTACH;

	m_ppfQ = ProvideInputPatch("Q");
	if (IsError(m_ppfQ))
		return SA_ERROR_CANNOT_ATTACH;

	return SA_ERROR_OK;



}

StdAudio::SA_ERROR StdAudio::StdAudioStateVariableFilter::CreatePlugs() // FUNCTION: SHH 0x10c5ee90 // FUNCTION: SHH360 0x82bd8a58
{
	SA_ERROR error = StdAudioPipe::CreatePlugs();
	if (IsError(error))
		return error;

	if (IsError(ProvideInputPlug("Frequency")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("Q")))
		return SA_ERROR_CANNOT_ATTACH;
	return SA_ERROR_OK;



}

float StdAudio::StdAudioStateVariableFilter::GetPlugControlVariable(StdAudio::StdAudioString plugName) const // FUNCTION: SHH 0x10c5ef40 // FUNCTION: SHH360 0x82bd8b10
{
	if (plugName == "Frequency")
		return m_fFrequency;
	else if (plugName == "Q")
		return m_fQ;

	return StdAudioProcess::GetPlugControlVariable(plugName);
}

void StdAudio::StdAudioStateVariableFilter::SetPlugControlVariable(StdAudio::StdAudioString plugName, float fValue) // FUNCTION: SHH 0x10c5f020 // FUNCTION: SHH360 0x82bd8bc0
{
	if (plugName == "Frequency")
		m_fFrequency = fValue;
	else if (plugName == "Q")
		m_fQ = fValue;
	else
		StdAudioProcess::SetPlugControlVariable(plugName, fValue);
}

void StdAudio::StdAudioStateVariableFilter::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c5f0e0 // The existing XML_Attr dispatch expands differently from the retail stream helpers. // FUNCTION: SHH360 0x82bd8db8
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Frequency", m_fFrequency);
	f.XML_Attr("Q", m_fQ);
	f.XML_EnumAttr("FilterType", reinterpret_cast<unsigned int&>(m_FilterType), s_FilterTypeNames);
}

void StdAudio::StdAudioStateVariableFilter::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c5f150 // The existing XML_Attr dispatch expands differently from the retail stream helpers. // FUNCTION: SHH360 0x82bd8e38
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	if (bReadOrBinary || m_fFrequency != defaultFrequency)
		f.XML_Attr("Frequency", m_fFrequency);
	if (bReadOrBinary || m_fQ != defaultQ)
		f.XML_Attr("Q", m_fQ);
	if (bReadOrBinary || m_FilterType != FilterType_Band)
		f.XML_EnumAttr("FilterType", reinterpret_cast<unsigned int&>(m_FilterType), s_FilterTypeNames);
}



long StdAudio::StdAudioStateVariableFilter::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c5f270 // FUNCTION: SHH360 0x82bd8c70
{

	const float* pValues = reinterpret_cast<const float*>(pProperties);
	m_fFrequency = pValues[0];
	m_fQ = pValues[1];
	m_FilterType = reinterpret_cast<const FilterType*>(pProperties)[2];
	return 2 * sizeof(float) + sizeof(FilterType);
}

long StdAudio::StdAudioStateVariableFilter::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c5f2c0 // FUNCTION: SHH360 0x82bd8c98
{
	float* pValues = reinterpret_cast<float*>(pProperties);
	pValues[0] = m_fFrequency;
	pValues[1] = m_fQ;
	FilterType* pFilterType = reinterpret_cast<FilterType*>(pValues + 2);
	*pFilterType = m_FilterType;

	if (bSwapEndian)
	{
		SA_SWAP_PROPERTY_ENDIAN(reinterpret_cast<char*>(pValues));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 1));
		SwapPropertyEndian(reinterpret_cast<char*>(pFilterType));
	}

	return 2 * sizeof(float) + sizeof(FilterType);

}

void StdAudio::StdAudioStateVariableFilter::SetFilterType(StdAudio::StdAudioStateVariableFilter::FilterType FType) // FUNCTION: SHH 0x10c5f3d0 // FUNCTION: SHH360 0x82bd8d30
{
	m_FilterType = FType;
}

StdAudio::StdAudioStateVariableFilter::FilterType StdAudio::StdAudioStateVariableFilter::GetFilterType() const // FUNCTION: SHH 0x10c5f3f0 // FUNCTION: SHH360 0x82bd8d38
{
	return m_FilterType;
}


const char* const* StdAudio::StdAudioStateVariableFilter::GetFilterTypeNames() // FUNCTION: SHH 0x10c5f410 // FUNCTION: SHH360 0x82bd8d40
{
	return s_FilterTypeNames;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c5f8f0 ??_EStdAudioStateVariableFilter@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bd8d50

// FUNCTION: SHH360 0x8319d5f8 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d638 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d678 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d6b8 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d6f8 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1698 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e16a8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e16b8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e16c8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
