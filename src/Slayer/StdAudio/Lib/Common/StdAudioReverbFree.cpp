// include: c:\slayer\PC
#ifdef _XBOX
#include "Slayer/Standard/TXMLPropertyFormatter.h" // FUNCTION: SHH360 0x82bd3f98 static ValidateName
#endif
#include "../../StdAudioEffect.h"
#include "../../StdAudioPatch.h"
#include "../../../Standard/StdMemory.h"
#include "../../../Standard/StdMem_Track.h"
#include "StdAudioMemory.h"
#include "StdAudioProperty.h"
#include "freeverb/components/revmodel.h"
#include <string.h>
#include <TXMLPropertyFormatter.hpp>





StdAudio::StdAudioReverbFree::StdAudioReverbFree() // FUNCTION: SHH 0x10c57940 // FUNCTION: SHH360 0x82bd4f98
{
	m_ppfInput = 0;
	m_ppOutput = 0;
	m_Type = SA_ITEM_REVERB_FREE;
	m_Size = sizeof(StdAudioReverbFree);

#ifdef _XBOX
	m_nStereoSize = 3072 * sizeof(float);
#else
	m_nStereoSize = 4096 * sizeof(float);
#endif
	m_pfStereoIn = static_cast<float*>(StdAudioMemory::Malloc(m_nStereoSize));
	m_pfStereoOut = static_cast<float*>(StdAudioMemory::Malloc(m_nStereoSize));
	if (m_pfStereoIn)
		memset(m_pfStereoIn, 0, m_nStereoSize);
	if (m_pfStereoOut)
		memset(m_pfStereoOut, 0, m_nStereoSize);

	Mem_PushCategory("StdAudioReverbFree engine", MEMORYGROUP_AUDIO);
	pReverbEngine = new revmodel;
	Mem_PopCategory("StdAudioReverbFree engine");



}

StdAudio::StdAudioReverbFree::~StdAudioReverbFree() // FUNCTION: SHH 0x10c57ac0 // FUNCTION: SHH360 0x82bd4068
{
	if (pReverbEngine)
		delete pReverbEngine;
	if (m_pfStereoIn)
		StdAudioMemory::Free(m_pfStereoIn);
	if (m_pfStereoOut)
		StdAudioMemory::Free(m_pfStereoOut);



}

StdAudio::SA_ERROR StdAudio::StdAudioReverbFree::Attach() // FUNCTION: SHH 0x10c57ba0 // FUNCTION: SHH360 0x82bd40f8
{
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;
	m_ppfDry = CacheInputPatch<StdAudioPatchFloat>("Dry");
	m_ppfWet = CacheInputPatch<StdAudioPatchFloat>("Wet");
	m_ppfWidth = CacheInputPatch<StdAudioPatchFloat>("Width");
	m_ppfMode = CacheInputPatch<StdAudioPatchFloat>("Mode");
	m_ppfRoomSize = CacheInputPatch<StdAudioPatchFloat>("RoomSize");
	m_ppfDamp = CacheInputPatch<StdAudioPatchFloat>("Damp");
	return StdAudioPipe::Attach();


}

StdAudio::SA_ERROR StdAudio::StdAudioReverbFree::Detach() // FUNCTION: SHH 0x10c57cf0 // FUNCTION: SHH360 0x82bd4248
{
	m_ppfInput = 0;
	m_ppfDamp = 0;
	m_ppfRoomSize = 0;
	m_ppfMode = 0;
	m_ppfWidth = 0;
	m_ppfWet = 0;
	m_ppfDry = 0;
	return StdAudioPipe::Detach();
}
StdAudio::SA_ERROR StdAudio::StdAudioReverbFree::PollControlPatches() // FUNCTION: SHH 0x10c57d60 // FUNCTION: SHH360 0x82bd4270
{
	if (PollControlPatch(m_ppfDry, m_Params.m_fDry))
		pReverbEngine->setdry(m_Params.m_fDry);

	if (PollControlPatch(m_ppfWet, m_Params.m_fWet))
		pReverbEngine->setwet(m_Params.m_fWet);

	if (PollControlPatch(m_ppfWidth, m_Params.m_fWidth))
		pReverbEngine->setwidth(m_Params.m_fWidth);

	if (PollControlPatch(m_ppfMode, m_Params.m_fMode))
		; // setmode not called in retail

	if (PollControlPatch(m_ppfRoomSize, m_Params.m_fRoomSize))
		pReverbEngine->setroomsize(m_Params.m_fRoomSize);

	if (PollControlPatch(m_ppfDamp, m_Params.m_fDamp))
		pReverbEngine->setdamp(m_Params.m_fDamp);
	return SA_ERROR_OK;














}
unsigned int StdAudio::StdAudioReverbFree::CalculateRequestedInputSamples(unsigned int nActualOutputSamples) // FUNCTION: SHH 0x10c57ed0 // FUNCTION: SHH360 0x82bd43d8
{
	return nActualOutputSamples;
}
unsigned int StdAudio::StdAudioReverbFree::CalculateRequestedOutputSamples(const double& timeToWork) // FUNCTION: SHH 0x10c57ee0 // FUNCTION: SHH360 0x82bd43e0
{
	if (!m_bIsBusProcess)
		return DetermineFramesToProcess(timeToWork) * m_MinorType.m_NumChannels;
	return DetermineFramesToProcess(timeToWork) * m_MinorType.m_NumChannels * 5 / 8;
}
void StdAudio::StdAudioReverbFree::Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c58770 // FUNCTION: SHH360 0x82bd4458
{
#ifdef _XBOX
	if (m_MinorType.m_NumChannels == 1)
	{
		pReverbEngine->processmixmono(pfInput, pfOutput, nActualInputSamples, 1);
		pfInput += nActualInputSamples;
		pfOutput += nActualInputSamples;
		nActualOutputSamples -= nActualInputSamples;
		nActualInputSamples = 0;
	}
	else if (m_MinorType.m_NumChannels == 2)
	{
		int nInputSamples = nActualInputSamples;
		float* pfTempInput = pfInput;
		float* pfTempOutput = pfOutput;
		while (nInputSamples--)
		{
			*pfTempOutput += *pfTempInput;
			++pfTempInput;
			++pfTempOutput;
		}
		pfInput += nActualInputSamples;
		pfOutput += nActualInputSamples;
		nActualOutputSamples -= nActualInputSamples;
		nActualInputSamples = 0;
	}
	else if (m_MinorType.m_NumChannels == 6)
	{
		unsigned int nOriginalIncomingMultiSamples = nActualInputSamples / 6;
		unsigned int nIncomingMultiSamples = nOriginalIncomingMultiSamples;
		float* pfStereoSignal = m_pfStereoIn;
		float* pfInputTemp = pfInput;
		while (nIncomingMultiSamples--)
		{
			*pfStereoSignal++ = pfInputTemp[0] * 0.7f + pfInputTemp[6] * -0.7f + pfInputTemp[1] * 0.9;
			*pfStereoSignal++ = pfInputTemp[2] * 0.7f + pfInputTemp[7] * -0.7f + pfInputTemp[1] * 0.9;
			pfInputTemp += 6;
		}

		pReverbEngine->processreplace(m_pfStereoIn, m_pfStereoIn + 1, m_pfStereoOut, m_pfStereoOut + 1, nOriginalIncomingMultiSamples, 2);
		if (IsError(*m_pfStereoOut))
		{
			pReverbEngine->mute();
			return;
		}

		nIncomingMultiSamples = nOriginalIncomingMultiSamples;
		pfStereoSignal = m_pfStereoOut;
		float fFrontMix = m_Params.m_fMode * 1.0;
		float fBackMix = (1.0f - m_Params.m_fMode) * -1.0f;
		while (nIncomingMultiSamples--)
		{
			pfOutput[1] += pfInput[1];
			pfOutput[5] += pfInput[5];
			pfOutput[0] += pfInput[0] + *pfStereoSignal * fFrontMix;
			pfOutput[3] += pfInput[3] + *pfStereoSignal * fBackMix;
			++pfStereoSignal;
			pfOutput[2] += pfInput[2] + *pfStereoSignal * fFrontMix;
			pfOutput[4] += pfInput[4] + *pfStereoSignal * fBackMix;
			++pfStereoSignal;
			pfInput += 6;
			pfOutput += 6;
			nActualInputSamples -= 6;
			nActualOutputSamples -= 6;
		}
	}
	else
		StdAudioEffect::Render(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
#else
	switch (m_MinorType.m_NumChannels)
	{
		case 1:
			RenderMono(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
			break;
		case 2:
			RenderStereo(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
			break;
		case 6:
			Render6Channel(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
			break;
		case 8:
			Render8Channel(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
			break;
		default:
			StdAudioEffect::Render(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
			break;
	}
#endif











































}
StdAudio::SA_ERROR StdAudio::StdAudioReverbFree::CreatePatches() // FUNCTION: SHH 0x10c58850 // FUNCTION: SHH360 0x82bd4760
{
	SA_ERROR error = StdAudioPipe::CreatePatches();
	if (IsError(error))
		return error;

	m_ppfDry = ProvideInputPatch("Dry");
	if (IsError(m_ppfDry))
		return error;

	m_ppfWet = ProvideInputPatch("Wet");
	if (IsError(m_ppfWet))
		return error;

	m_ppfWidth = ProvideInputPatch("Width");
	if (IsError(m_ppfWidth))
		return error;

	m_ppfMode = ProvideInputPatch("Mode");
	if (IsError(m_ppfMode))
		return error;

	m_ppfRoomSize = ProvideInputPatch("RoomSize");
	if (IsError(m_ppfRoomSize))
		return error;

	m_ppfDamp = ProvideInputPatch("Damp");
	if (IsError(m_ppfDamp))
		return error;

	return SA_ERROR_OK;
}
StdAudio::SA_ERROR StdAudio::StdAudioReverbFree::CreatePlugs() // FUNCTION: SHH 0x10c58a30 // FUNCTION: SHH360 0x82bd48d8
{
	SA_ERROR error = StdAudioPipe::CreatePlugs();
	if (IsError(error))
		return error;

	if (IsError(ProvideInputPlug("Dry")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("Wet")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("Width")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("Mode")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("RoomSize")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("Damp")))
		return SA_ERROR_CANNOT_ATTACH;
	return SA_ERROR_OK;







}

float StdAudio::StdAudioReverbFree::GetPlugControlVariable(StdAudio::StdAudioString plugName) const // FUNCTION: SHH 0x10c58bc0 // FUNCTION: SHH360 0x82bd4a40
{
	if (plugName == "Dry")
		return m_Params.m_fDry;
	if (plugName == "Wet")
		return m_Params.m_fWet;
	if (plugName == "Width")
		return m_Params.m_fWidth;
	if (plugName == "Mode")
		return m_Params.m_fMode;
	if (plugName == "RoomSize")
		return m_Params.m_fRoomSize;
	if (plugName == "Damp")
		return m_Params.m_fDamp;
	return StdAudioProcess::GetPlugControlVariable(plugName);

}

void StdAudio::StdAudioReverbFree::SetPlugControlVariable(StdAudio::StdAudioString plugName, float fValue) // FUNCTION: SHH 0x10c58d80 // FUNCTION: SHH360 0x82bd4b80
{
	if (plugName == "Dry")
	{
		m_Params.m_fDry = fValue;
		pReverbEngine->setdry(m_Params.m_fDry);
	}
	else if (plugName == "Wet")
	{
		m_Params.m_fWet = fValue;
		pReverbEngine->setwet(m_Params.m_fWet);
	}
	else if (plugName == "Width")
	{
		m_Params.m_fWidth = fValue;
		pReverbEngine->setwidth(m_Params.m_fWidth);
	}
	else if (plugName == "Mode")
	{
		m_Params.m_fMode = fValue;
	}
	else if (plugName == "RoomSize")
	{
		m_Params.m_fRoomSize = fValue;
		pReverbEngine->setroomsize(m_Params.m_fRoomSize);
	}
	else if (plugName == "Damp")
	{
		m_Params.m_fDamp = fValue;
		pReverbEngine->setdamp(m_Params.m_fDamp);
	}
	else
		StdAudioProcess::SetPlugControlVariable(plugName, fValue);
}

void StdAudio::StdAudioReverbFree::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c58f40 // FUNCTION: SHH360 0x82bd5178
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Dry", m_Params.m_fDry);
	f.XML_Attr("Wet", m_Params.m_fWet);
	f.XML_Attr("Width", m_Params.m_fWidth);
	f.XML_Attr("Mode", m_Params.m_fMode);
	f.XML_Attr("RoomSize", m_Params.m_fRoomSize);
	f.XML_Attr("Damp", m_Params.m_fDamp);

	if (f.XML_IsReading())
	{
		pReverbEngine->setdry(m_Params.m_fDry);
		pReverbEngine->setwet(m_Params.m_fWet);
		pReverbEngine->setwidth(m_Params.m_fWidth);
		pReverbEngine->setroomsize(m_Params.m_fRoomSize);
		pReverbEngine->setdamp(m_Params.m_fDamp);
	}
}
void StdAudio::StdAudioReverbFree::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c59080 // FUNCTION: SHH360 0x82bd5288
{
	bool bSerializeDefaults = f.XML_IsReading() || f.XML_IsBinary();

	if (bSerializeDefaults || m_Params.m_fDry != initialdry)
		f.XML_Attr("Dry", m_Params.m_fDry);
	if (bSerializeDefaults || m_Params.m_fWet != initialwet)
		f.XML_Attr("Wet", m_Params.m_fWet);
	if (bSerializeDefaults || m_Params.m_fWidth != initialwidth)
		f.XML_Attr("Width", m_Params.m_fWidth);
	if (bSerializeDefaults || m_Params.m_fMode != initialmode)
		f.XML_Attr("Mode", m_Params.m_fMode);
	if (bSerializeDefaults || m_Params.m_fRoomSize != initialroom)
		f.XML_Attr("RoomSize", m_Params.m_fRoomSize);
	if (bSerializeDefaults || m_Params.m_fDamp != initialdamp)
		f.XML_Attr("Damp", m_Params.m_fDamp);

	if (f.XML_IsReading())
	{
		pReverbEngine->setdry(m_Params.m_fDry);
		pReverbEngine->setwet(m_Params.m_fWet);
		pReverbEngine->setwidth(m_Params.m_fWidth);
		pReverbEngine->setroomsize(m_Params.m_fRoomSize);
		pReverbEngine->setdamp(m_Params.m_fDamp);
	}
}

long StdAudio::StdAudioReverbFree::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c592e0 // FUNCTION: SHH360 0x82bd4cf8
{
	const StdAudioReverbParams* pParams = reinterpret_cast<const StdAudioReverbParams*>(pProperties);
	m_Params = *pParams;
	pReverbEngine->mute();
	pReverbEngine->setdry(m_Params.m_fDry);
	pReverbEngine->setwet(m_Params.m_fWet);
	pReverbEngine->setwidth(m_Params.m_fWidth);
	pReverbEngine->setroomsize(m_Params.m_fRoomSize);
	pReverbEngine->setdamp(m_Params.m_fDamp);
	return sizeof(StdAudioReverbParams);



}

long StdAudio::StdAudioReverbFree::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c593b0 // FUNCTION: SHH360 0x82bd5118
{
	StdAudioReverbParams* pParams = reinterpret_cast<StdAudioReverbParams*>(pProperties);
	*pParams = m_Params;
	if (bSwapEndian)
		pParams->SwapEndian();
	return sizeof(StdAudioReverbParams);


}


StdAudio::StdAudioReverbParams::StdAudioReverbParams() // FUNCTION: SHH 0x10c59410 // FUNCTION: SHH360 0x82bd4d98
{
	m_fWet = initialwet;
	m_fDry = initialdry;
	m_fWidth = initialwidth;
	m_fMode = initialmode;
	m_fRoomSize = initialroom;
	m_fDamp = initialdamp;
}

bool StdAudio::StdAudioReverbParams::operator==(const StdAudio::StdAudioReverbParams& ref) const // FUNCTION: SHH 0x10c59480 // FUNCTION: SHH360 0x82bd4dd8
{
	return m_fDry == ref.m_fDry &&
		m_fWet == ref.m_fWet &&
		m_fWidth == ref.m_fWidth &&
		m_fMode == ref.m_fMode &&
		m_fRoomSize == ref.m_fRoomSize &&
		m_fDamp == ref.m_fDamp;
}
bool StdAudio::StdAudioReverbParams::operator!=(const StdAudio::StdAudioReverbParams& ref) const // FUNCTION: SHH 0x10c59540 // FUNCTION: SHH360 0x82bd4e48
{
	return !(*this == ref);
}

void StdAudio::StdAudioReverbParams::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10c59570 // The existing XML_Attr dispatch expands differently from the retail stream helpers. // FUNCTION: SHH360 0x82bd54a0
{
	formatter.XML_Attr("Dry", m_fDry);
	formatter.XML_Attr("Wet", m_fWet);
	formatter.XML_Attr("Width", m_fWidth);
	formatter.XML_Attr("Mode", m_fMode);
	formatter.XML_Attr("RoomSize", m_fRoomSize);
	formatter.XML_Attr("Damp", m_fDamp);
}

void StdAudio::StdAudioReverbParams::SwapEndian() // FUNCTION: SHH 0x10c59600 // FUNCTION: SHH360 0x82bd4ec0
{
	SA_SWAP_PROPERTY_ENDIAN(reinterpret_cast<char*>(&m_fDry));
	SwapPropertyEndian(reinterpret_cast<char*>(&m_fWet));
	SwapPropertyEndian(reinterpret_cast<char*>(&m_fWidth));
	SwapPropertyEndian(reinterpret_cast<char*>(&m_fMode));
	SwapPropertyEndian(reinterpret_cast<char*>(&m_fRoomSize));
	SwapPropertyEndian(reinterpret_cast<char*>(&m_fDamp));
}

#ifndef _XBOX
void StdAudio::StdAudioReverbFree::RenderMono(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c57f40
{
	pReverbEngine->processmixmono(pfInput, pfOutput, nActualInputSamples, 1);
	pfInput += nActualInputSamples;
	pfOutput += nActualInputSamples;
	nActualOutputSamples -= nActualInputSamples;
	nActualInputSamples = 0;
}

void StdAudio::StdAudioReverbFree::RenderStereo(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c57fb0
{
	unsigned int nInputSamples = nActualInputSamples;
	float* pfTempInput = pfInput;
	float* pfTempOutput = pfOutput;
	while (nInputSamples--)
	{
		*pfTempOutput += *pfTempInput;
		++pfTempInput;
		++pfTempOutput;
	}
	pReverbEngine->processmix(pfInput, pfInput + 1, pfOutput, pfOutput + 1, nActualInputSamples / 2, 2);
	pfInput += nActualInputSamples;
	pfOutput += nActualInputSamples;
	nActualOutputSamples -= nActualInputSamples;
	nActualInputSamples = 0;
}

void StdAudio::StdAudioReverbFree::Render6Channel(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c58090
{
	unsigned int nOriginalIncomingMultiSamples = nActualInputSamples / 6;
	unsigned int nIncomingMultiSamples = nOriginalIncomingMultiSamples;
	float* pfStereoSignal = m_pfStereoIn;
	float* pfInputTemp = pfInput;
	while (nIncomingMultiSamples--)
	{
		*pfStereoSignal++ = pfInputTemp[0] * 0.7f + pfInputTemp[6] * -0.7f + pfInputTemp[1] * 0.9;
		*pfStereoSignal++ = pfInputTemp[2] * 0.7f + pfInputTemp[7] * -0.7f + pfInputTemp[1] * 0.9;
		pfInputTemp += 6;
	}

	pReverbEngine->processreplace(m_pfStereoIn, m_pfStereoIn + 1, m_pfStereoOut, m_pfStereoOut + 1, nOriginalIncomingMultiSamples, 2);
	if (IsError(*m_pfStereoOut))
	{
		pReverbEngine->mute();
		return;
	}

	nIncomingMultiSamples = nOriginalIncomingMultiSamples;
	pfStereoSignal = m_pfStereoOut;
	float fFrontMix = m_Params.m_fMode * 1.0;
	float fBackMix = (1.0 - m_Params.m_fMode) * -1.0;
	while (nIncomingMultiSamples--)
	{
		pfOutput[1] += pfInput[1];
		pfOutput[5] += pfInput[5];
		pfOutput[0] += pfInput[0] + fFrontMix * *pfStereoSignal;
		pfOutput[3] += pfInput[3] + fBackMix * *pfStereoSignal;
		++pfStereoSignal;
		pfOutput[2] += pfInput[2] + fFrontMix * *pfStereoSignal;
		pfOutput[4] += pfInput[4] + fBackMix * *pfStereoSignal;
		++pfStereoSignal;
		pfInput += 6;
		pfOutput += 6;
		nActualInputSamples -= 6;
		nActualOutputSamples -= 6;
	}
}

void StdAudio::StdAudioReverbFree::Render8Channel(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c583e0
{
	unsigned int nOriginalIncomingMultiSamples = nActualInputSamples / m_MinorType.m_NumChannels;
	unsigned int nIncomingMultiSamples = nOriginalIncomingMultiSamples;
	float* pfStereoSignal = m_pfStereoIn;
	float* pfInputTemp = pfInput;
	while (nIncomingMultiSamples--)
	{
		*pfStereoSignal++ = pfInputTemp[0] * 0.7f + pfInputTemp[1] * 0.9;
		*pfStereoSignal++ = pfInputTemp[2] * 0.7f + pfInputTemp[1] * 0.9;
		pfInputTemp += 8;
	}

	pReverbEngine->processreplace(m_pfStereoIn, m_pfStereoIn + 1, m_pfStereoOut, m_pfStereoOut + 1, nOriginalIncomingMultiSamples, 2);
	if (IsError(*m_pfStereoOut))
	{
		pReverbEngine->mute();
		return;
	}

	nIncomingMultiSamples = nOriginalIncomingMultiSamples;
	pfStereoSignal = m_pfStereoOut;
	float fFrontMix = m_Params.m_fMode * 1.0;
	float fBackMix = (1.0 - m_Params.m_fMode) * -1.0;
	while (nIncomingMultiSamples--)
	{
		pfOutput[1] += pfInput[1];
		pfOutput[5] += pfInput[5];
		pfOutput[0] += pfInput[0] + fFrontMix * *pfStereoSignal;
		pfOutput[3] += pfInput[3] + fBackMix * *pfStereoSignal;
		pfOutput[6] += pfInput[6] + fBackMix * *pfStereoSignal;
		++pfStereoSignal;
		pfOutput[2] += pfInput[2] + fFrontMix * *pfStereoSignal;
		pfOutput[4] += pfInput[4] + fBackMix * *pfStereoSignal;
		pfOutput[7] += pfInput[7] + fBackMix * *pfStereoSignal;
		++pfStereoSignal;
		pfInput += 8;
		pfOutput += 8;
		nActualInputSamples -= 8;
		nActualOutputSamples -= 8;
	}
}

#endif
// Compiler-generated in this object:
// FUNCTION: SHH 0x10c5a0d0 ??_GStdAudioReverbFree@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bd50c8

// FUNCTION: SHH360 0x8319cbd8 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319cc18 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319cc58 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319cc98 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1518 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1528 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1538 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1548 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
