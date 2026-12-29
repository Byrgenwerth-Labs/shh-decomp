// include: c:\slayer\PC
#ifdef _XBOX
#include "Slayer/Standard/TXMLPropertyFormatter.h" // FUNCTION: SHH360 0x82bb7620 static ValidateName
#endif
#include "../../StdAudioCue.h"
#include "../../StdAudioPositioner.h"
#include "../../StdAudioEffect.h"
#include "../../../Standard/StdMathVector.h"
#include "StdAudioDebug.h"
#include "StdAudioProperty.h"
#include "../../StdAudioContext.h"
#include "../../../Standard/StdMemory.h"
#include <TXMLPropertyFormatter.hpp>












StdAudio::StdAudioCue::StdAudioCue() // FUNCTION: SHH 0x10c2ea60 // FUNCTION: SHH360 0x82bb76f0
{
	m_idPitchGain = 0;
	m_pPitchGain = 0;
	m_idPositioner = 0;
	m_pPositioner = 0;
	m_idInternalTimeline = 0;
	m_pInternalTimeline = 0;
	m_Size = sizeof(StdAudioCue);
	m_Type = SA_ITEM_CUE;
	m_bFermata = true;
}
StdAudio::StdAudioCue::~StdAudioCue() // FUNCTION: SHH 0x10c2eae0 // FUNCTION: SHH360 0x82bb8038
{
	StdAudioCue::DeleteDependents();
}

StdAudio::SA_ERROR StdAudio::StdAudioCue::CreatePossessions() // FUNCTION: SHH 0x10c2eb40 // FUNCTION: SHH360 0x82bb7910
{
	Mem_PushCategory("Cue possessions", MEMORYGROUP_AUDIO);

	if (!m_idInternalTimeline)
	{
		m_pInternalTimeline = new StdAudioTimeline;
		m_pInternalTimeline->Lock();
		m_idInternalTimeline = m_pInternalTimeline->m_Id;
		InsertToPossessions(m_idInternalTimeline);
		m_pInternalTimeline->CreatePossessions();
		m_pInternalTimeline->Unlock();
		InsertLockless(m_idInternalTimeline);
	}

	if (!m_idPitchGain)
	{
		m_pPitchGain = new StdAudioPitchGainStripped;
		m_pPitchGain->Lock();
		m_idPitchGain = m_pPitchGain->m_Id;
		InsertToPossessions(m_idPitchGain);
		m_pPitchGain->CreatePossessions();
		m_pPitchGain->Unlock();
		InsertLockless(m_idPitchGain);
	}

	if (!m_idPositioner)
	{
		m_pPositioner = new StdAudioPositioner;
		m_pPositioner->Lock();
		m_idPositioner = m_pPositioner->m_Id;
		InsertToPossessions(m_idPositioner);
		m_pPositioner->CreatePossessions();
		m_pPositioner->Unlock();
		InsertLockless(m_idPositioner);
	}

	m_pPitchGain = LockTurn<StdAudioPitchGainStripped>(m_idPitchGain);
	if (IsError(m_pPitchGain->AttachTo(m_idPositioner)))








		STDAUDIO_DEBUG("Could not attach pitchgain to positioner");
	m_pPitchGain->Unlock();

	Mem_PopCategory("Cue possessions");
	return StdAudioProcess::CreatePossessions();
}

















StdAudio::SA_ERROR StdAudio::StdAudioCue::SetLowFrequencyEffectChannel(bool bIsLFE) // FUNCTION: SHH 0x10c2ee60 // FUNCTION: SHH360 0x82bb7770
{
	if (!m_pPositioner && IsError(Attach()))
		return SA_ERROR_CANNOT_ATTACH;
	if (m_pPositioner)
		return m_pPositioner->SetLowFrequencyEffectChannel(bIsLFE);
	return SA_ERROR_OK;

}
bool StdAudio::StdAudioCue::GetLowFrequencyEffectChannel() // FUNCTION: SHH 0x10c2eed0 // FUNCTION: SHH360 0x82bb7808
{
	if (!m_pPositioner && IsError(Attach()))
		return false;
	if (m_pPositioner)
		return m_pPositioner->GetLowFrequencyEffectChannel();
	return false;
}
#ifdef _XBOX
void StdAudio::StdAudioCue::DeleteDependents() // FUNCTION: SHH360 0x82bb7b50
#else
StdAudio::SA_ERROR StdAudio::StdAudioCue::DeleteDependents() // FUNCTION: SHH 0x10c2ef30
#endif
{
#ifndef _XBOX
	SA_ERROR error = SA_ERROR_CANNOT_LOCK;
#endif
	if (m_idInternalTimeline)
	{
		StdAudioTimeline* pTimeline = LockTurn<StdAudioTimeline>(m_idInternalTimeline);
		if (!IsError(pTimeline))
		{
#ifdef _XBOX
			pTimeline->DeleteDependents();
#else
			error = pTimeline->DeleteDependents();
#endif
			pTimeline->Unlock();
		}
	}
#ifndef _XBOX
	return error;
#endif
}
void StdAudio::StdAudioCue::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c2efb0 // The existing XML_Attr dispatch expands differently from the retail stream helpers. // FUNCTION: SHH360 0x82bb80e0
{
	StdAudioTimeline::XML_Serialize(f);
	f.XML_Attr("Timeline", m_idInternalTimeline);
	f.XML_Attr("PitchGain", m_idPitchGain);
	f.XML_Attr("Positioner", m_idPositioner);
}



void StdAudio::StdAudioCue::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c2f010 // FUNCTION: SHH360 0x82bb8158
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	if (bReadOrBinary || GetPriority() != 127)
		f.XML_Attr("Priority", m_nPriority);

	bool bLowFrequencyEffect = GetLowFrequencyEffectChannel();
	if (bReadOrBinary || bLowFrequencyEffect)
		f.XML_Attr("LFEChannel", bLowFrequencyEffect);
	SetLowFrequencyEffectChannel(bLowFrequencyEffect);

	StdAudioPitchGainStripped* pPitchGain = LockTurn<StdAudioPitchGainStripped>(m_idPitchGain);
	if (!IsError(pPitchGain))
	{
		pPitchGain->SerializeProperties(f);
		pPitchGain->Unlock();
	}

	StdAudioPositioner* pPositioner = LockTurn<StdAudioPositioner>(m_idPositioner);
	if (!IsError(pPositioner))
	{
		pPositioner->SerializeProperties(f);
		pPositioner->Unlock();
	}

	StdAudioTimeline* pTimeline = LockTurn<StdAudioTimeline>(m_idInternalTimeline);
	if (!IsError(pTimeline))
	{
		pTimeline->SerializeProperties(f);
		pTimeline->Unlock();
	}
}






long StdAudio::StdAudioCue::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c2f210 // FUNCTION: SHH360 0x82bb7be0
{
	const StdAudioConfigCueParams* pParams = reinterpret_cast<const StdAudioConfigCueParams*>(pProperties);
	SetPriority(pParams->nPriority);
	SetLowFrequencyEffectChannel(static_cast<bool>(pParams->bLowFrequencyChannel));

	StdAudioPitchGainStripped* pPitchGain = LockTurn<StdAudioPitchGainStripped>(m_idPitchGain);
	if (!IsError(pPitchGain))
	{
		pPitchGain->SetProperties(reinterpret_cast<const char*>(&pParams->pitchgainParams));
		pPitchGain->Unlock();
	}
	StdAudioPositioner* pPositioner = LockTurn<StdAudioPositioner>(m_idPositioner);
	if (!IsError(pPositioner))
	{
		pPositioner->SetProperties(reinterpret_cast<const char*>(&pParams->falloffCurveId));
		pPositioner->Unlock();
	}
	return sizeof(StdAudioConfigCueParams);
}




long StdAudio::StdAudioCue::GetProperties(char* pProperties, bool bSwapEndian) // FUNCTION: SHH 0x10c2f310 // FUNCTION: SHH360 0x82bb7d10
{
	StdAudioConfigCueParams* pParams = reinterpret_cast<StdAudioConfigCueParams*>(pProperties);
	pParams->nPriority = m_nPriority;
	if (bSwapEndian)
		SwapPropertyEndian(reinterpret_cast<char*>(&pParams->nPriority));
	pParams->bLowFrequencyChannel = GetLowFrequencyEffectChannel();

	StdAudioPitchGainStripped* pPitchGain = m_pContext->LockTurn<StdAudioPitchGainStripped>(m_idPitchGain);
	if (!IsError(pPitchGain))
	{
		pPitchGain->GetProperties(reinterpret_cast<char*>(&pParams->pitchgainParams), bSwapEndian);
		pPitchGain->Unlock();
	}
	StdAudioPositioner* pPositioner = m_pContext->LockTurn<StdAudioPositioner>(m_idPositioner);
	if (!IsError(pPositioner))
	{
		pPositioner->GetProperties(reinterpret_cast<char*>(&pParams->falloffCurveId), bSwapEndian);
		pPositioner->Unlock();
	}
	return sizeof(StdAudioConfigCueParams);
}





StdAudio::SA_ERROR StdAudio::StdAudioCue::Attach() // FUNCTION: SHH 0x10c2f470 // FUNCTION: SHH360 0x82bb7e70
{
	m_pInternalTimeline = LockTurn<StdAudioTimeline>(m_idInternalTimeline);
	if (IsError(m_pInternalTimeline))
		return SA_ERROR_CANNOT_ATTACH;
	m_pInternalTimeline->Unlock();

	m_pPitchGain = LockTurn<StdAudioPitchGainStripped>(m_idPitchGain);
	if (IsError(m_pPitchGain))
		return SA_ERROR_CANNOT_ATTACH;
	m_pPitchGain->Unlock();

	m_pPositioner = LockTurn<StdAudioPositioner>(m_idPositioner);
	if (IsError(m_pPositioner))
		return SA_ERROR_CANNOT_ATTACH;
	m_pPositioner->Unlock();

	CreatePossessions();
	if (m_OutputPlugs && !m_pPositioner->m_OutputPlugs)
		m_pPositioner->m_OutputPlugs = m_OutputPlugs;

	return StdAudioTimeline::Attach();
}





StdAudio::SA_ERROR StdAudio::StdAudioCue::Detach() // FUNCTION: SHH 0x10c2f5d0 // FUNCTION: SHH360 0x82bb7898
{
	m_pInternalTimeline = 0;
	m_pPitchGain = 0;
	m_pPositioner = 0;
	return StdAudioTimeline::Detach();
}


StdAudio::SA_ERROR StdAudio::StdAudioCue::Set3D(bool bIs3D) // FUNCTION: SHH 0x10c2f610 // FUNCTION: SHH360 0x82bb78b0
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

bool StdAudio::StdAudioCue::Get3D() // FUNCTION: SHH 0x10c2f630 // FUNCTION: SHH360 0x82bb78c0
{
	return true;
}

int StdAudio::StdAudioCue::GetPitchGain() // FUNCTION: SHH 0x10c2f640 // FUNCTION: SHH360 0x82bb78c8
{
	return m_idPitchGain;
}

int StdAudio::StdAudioCue::GetPositioner() // FUNCTION: SHH 0x10c2f660 // FUNCTION: SHH360 0x82bb78d0
{
	return m_idPositioner;
}

int StdAudio::StdAudioCue::GetInternalTimeline() // FUNCTION: SHH 0x10c2f680 // FUNCTION: SHH360 0x82bb78d8
{
	return m_idInternalTimeline;
}

StdAudio::SA_ERROR StdAudio::StdAudioCue::SetPosition(const TVector& position) // FUNCTION: SHH 0x10c2f6a0 // FUNCTION: SHH360 0x82bb78e0
{
	if (!m_pPositioner)
		return SA_ERROR_CANNOT_ATTACH;
	return m_pPositioner->SetPosition(position);
}


TVector StdAudio::StdAudioCue::GetPosition() // FUNCTION: SHH 0x10c2f6e0 // FUNCTION: SHH360 0x82bb7fc0
{
	if (!m_pPositioner)
	{
		TVector position(0.0f, 0.0f, 0.0f);
		return position;
	}
	return m_pPositioner->GetPosition();
}








// Compiler-generated in this object:
// FUNCTION: SHH 0x10c2fc60 ??_EStdAudioCue@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bb8078

// FUNCTION: SHH360 0x83198ee0 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83198f20 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83198f60 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83198fa0 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83198fe0 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0c08 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0c18 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0c28 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0c38 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
