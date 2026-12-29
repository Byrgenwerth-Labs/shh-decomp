// include: c:\slayer\PC
#ifdef _XBOX
#include "Slayer/Standard/TXMLPropertyFormatter.h" // FUNCTION: SHH360 0x82bd04b0 static ValidateName
#endif
#include "../../StdAudioPositioner.h"
#include <stdio.h>
#include <TXMLPropertyFormatter.hpp>












StdAudio::StdAudioPositionerManual::StdAudioPositionerManual() // FUNCTION: SHH 0x10c52910 // FUNCTION: SHH360 0x82bd09c0
{
	for (unsigned int i = 0; i < sizeof(m_ppfScale) / sizeof(m_ppfScale[0]); i++)
		m_ppfScale[i] = 0;
}

StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::Attach() // FUNCTION: SHH 0x10c52960 // FUNCTION: SHH360 0x82bd0580
{
	StdAudioString sPatchName;
	for (unsigned int t = 0; t < m_nChannels; t++)
	{
		sPatchName.Set(SA_STRINGS_SCALE[t]);
		m_ppfScale[t] = CacheInputPatch<StdAudioPatchFloat>(sPatchName);
		if (IsError(m_ppfScale[t]))
			return SA_ERROR_CANNOT_ATTACH;
	}
	return StdAudioPositionerBase::Attach();
}











StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::Detach() // FUNCTION: SHH 0x10c52a60 // FUNCTION: SHH360 0x82bd0640
{
	for (unsigned int i = 0; i < m_nChannels; i++)
		m_ppfScale[i] = 0;
	return StdAudioPositionerBase::Detach();
}


StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::PollControlPatches() // FUNCTION: SHH 0x10c52ab0 // FUNCTION: SHH360 0x82bd0678
{
	for (unsigned int i = 0; i < m_nChannels; i++)
		PollControlPatch(m_ppfScale[i], m_fScale[i]);
	return SA_ERROR_OK;

}

StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::CreatePatches() // FUNCTION: SHH 0x10c52b10 // FUNCTION: SHH360 0x82bd06d8
{
	SA_ERROR eResult = StdAudioPositionerBase::CreatePatches();
	if (IsError(eResult))
		return eResult;
	for (int t = 0; t < m_nChannels; t++)
	{
		if (IsError(ProvideInputPatch(SA_STRINGS_SCALE[t])))
			return SA_ERROR_CANNOT_ATTACH;
	}
	return SA_ERROR_OK;
}
















StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::CreatePlugs() // FUNCTION: SHH 0x10c52bb0 // FUNCTION: SHH360 0x82bd0780
{
	SA_ERROR eResult = StdAudioPositionerBase::CreatePlugs();
	if (IsError(eResult))
		return eResult;
	for (int t = 0; t < m_nChannels; t++)
	{
		if (IsError(ProvideInputPlug(SA_STRINGS_SCALE[t])))
			return SA_ERROR_CANNOT_ATTACH;
	}
	return SA_ERROR_OK;
}

















StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::Set(unsigned int nTrimmerIndex, float fNewValue) // FUNCTION: SHH 0x10c52c50 // FUNCTION: SHH360 0x82bd0828
{
	if (nTrimmerIndex < 0 || nTrimmerIndex >= m_nChannels)
		return SA_ERROR_OUT_OF_RANGE;
	m_fScale[nTrimmerIndex] = fNewValue;
	return SA_ERROR_OK;

}


float StdAudio::StdAudioPositionerManual::Get(unsigned int nTrimmerIndex) const // FUNCTION: SHH 0x10c52c90 // FUNCTION: SHH360 0x82bd0858
{
	if (nTrimmerIndex < 0 || nTrimmerIndex >= m_nChannels)
		return static_cast<float>(SA_ERROR_OUT_OF_RANGE);
	return m_fScale[nTrimmerIndex];

}

void StdAudio::StdAudioPositionerManual::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c52cd0 // Manual positioner XML name scopes still differ in their emitted frame. // FUNCTION: SHH360 0x82bd0ad8
{
	StdAudioProcess::XML_Serialize(f);
	for (unsigned int i = 0; i < m_nChannels; ++i)
		f.XML_Attr(SA_STRINGS_SCALE[i], m_fScale[i]);
}





void StdAudio::StdAudioPositionerManual::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c52d40 // FUNCTION: SHH360 0x82bd0b40
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	TString sScaleName;
	for (unsigned int i = 0; i < m_nChannels; ++i)
	{
		float fScale = m_fScale[i];
		if (bReadOrBinary || fScale != 1.0)
		{
			sScaleName.Set("Scale%d", i);
			f.XML_Attr(sScaleName.GetBufPtr(), fScale);
		}
	}
}






float StdAudio::StdAudioPositionerManual::GetPlugControlVariable(StdAudioString plugName) const // FUNCTION: SHH 0x10c52e70 // FUNCTION: SHH360 0x82bd0880
{
	unsigned int nChannel;
	if (sscanf(*plugName, "Scale%d", &nChannel) == 1)
		return Get(nChannel);
	return StdAudioProcess::GetPlugControlVariable(plugName);
}








void StdAudio::StdAudioPositionerManual::SetPlugControlVariable(StdAudio::StdAudioString plugName, float fValue) // FUNCTION: SHH 0x10c52f30 // FUNCTION: SHH360 0x82bd0920
{
	unsigned int nChannel;
	if (sscanf(*plugName, "Scale%d", &nChannel) == 1)
		Set(nChannel, fValue);
	else
		StdAudioProcess::SetPlugControlVariable(plugName, fValue);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10c53320 ??_GStdAudioPositionerManual@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bd0a70

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82bd0a28 ??1StdAudioPositionerManual@StdAudio@@UAA@XZ

// FUNCTION: SHH360 0x8319c518 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c558 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c598 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c5d8 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c618 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1418 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1428 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1438 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1448 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
