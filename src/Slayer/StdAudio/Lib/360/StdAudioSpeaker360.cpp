#ifdef _XBOX
#include "StdAudioSpeaker360.h"
#include "StdAudioSpeaker360XBuffer.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioFilter.h"
#include "../../StdAudioPatch.h"
#include "../../Compat/TSoundAPI.h"

using namespace StdAudio;

// Inline XDK voice methods emitted by this unit.
// FUNCTION: SHH360 0x82bedb50 ?Release@IXAudioVoice@StdAudio@@QAAKXZ
// FUNCTION: SHH360 0x82bedb58 ?FlushPackets@IXAudioSourceVoice@StdAudio@@QAAJXZ
// FUNCTION: SHH360 0x82bedb60 ?SubmitSourceBuffer@IXAudioSourceVoice@StdAudio@@QAAJPBUXAUDIOSOURCEBUFFER@2@E@Z
// FUNCTION: SHH360 0x82bedb68 ?Start@IXAudioSourceVoice@StdAudio@@QAAJE@Z
// FUNCTION: SHH360 0x82bedb70 ?Stop@IXAudioSourceVoice@StdAudio@@QAAJE@Z
// FUNCTION: SHH360 0x82bedef0 ??$LockTurn@UStdAudioTrimmer@StdAudio@@@StdAudioItem@StdAudio@@QAAPAUStdAudioTrimmer@1@H@Z





















StdAudio::StdAudioSpeaker360::StdAudioSpeaker360() // FUNCTION: SHH360 0x82bee408
{
	m_nHunger = 63;
	SetupPatches();
	SetupXAudio();
	m_nMusicPlayerPollTimer = 0;
	m_fMusicLevel = 1.0f;
	m_bIsMusicMuted.Set(false);
}

StdAudio::StdAudioSpeaker360::~StdAudioSpeaker360() // FUNCTION: SHH360 0x82bedf38
{


	TeardownXAudio();
}



unsigned int StdAudio::StdAudioSpeaker360::GetPreferredChannels() const // FUNCTION: SHH360 0x82bedb78
{
	return 6;
}

unsigned int StdAudio::StdAudioSpeaker360::GetActualChannels() const // FUNCTION: SHH360 0x82bedb80
{
	static unsigned int nChannels = 0;
	if (nChannels)
		return nChannels;

	DWORD config;
	XAudioGetSpeakerConfig(&config);

	if (config == XAUDIOSPEAKERCONFIG_ANALOG_SURROUND)
		nChannels = 2;
	else
		nChannels = 6;

	return nChannels;
}






























StdAudio::SA_ERROR StdAudio::StdAudioSpeaker360::SetupPatches() // FUNCTION: SHH360 0x82bedbd8
{
	for (unsigned int t = 0; t < 8; ++t)
	{
		m_pSourceVoice[t] = NULL;
		m_vXBufferPool[t] = NULL;
	}
	return StdAudioSpeaker::SetupPatches();
}


StdAudio::SA_ERROR StdAudio::StdAudioSpeaker360::HandleNativeMusicPlayer() // FUNCTION: SHH360 0x82bedf90
{

	if (++m_nMusicPlayerPollTimer < 50)
		return SA_ERROR_OK;

	m_nMusicPlayerPollTimer = 0;
	SA_ERROR result = SA_ERROR_OK;
	XMP_STATE xmpState;
	XMPGetStatus(&xmpState);



	bool bMuted = m_bIsMusicMuted.Get();

	if (xmpState == XMP_STATE_PLAYING && !bMuted)
		MuteMusic();

	if (xmpState != XMP_STATE_PLAYING && bMuted)
		UnmuteMusic();

	if (xmpState != m_xmpLastState)
	{
		switch (xmpState)
		{
		case XMP_STATE_PLAYING:
			result = MuteMusic();
			break;
		case XMP_STATE_PAUSED:
			result = UnmuteMusic();
			break;
		}
	}
	m_xmpLastState = xmpState;




	return result;
}

StdAudio::SA_ERROR StdAudio::StdAudioSpeaker360::MuteMusic() // FUNCTION: SHH360 0x82bee090
{
	if (m_bIsMusicMuted.Get())
		return SA_ERROR_OK;

	StdAudioTrimmer* pTrimmer = GetMusicTrimmer();

	if (!pTrimmer)
		return SA_ERROR_NOT_FOUND;

	m_fMusicLevel = pTrimmer->Get();

	pTrimmer->Set(0.0f);

	m_bIsMusicMuted.Set(true);

	return SA_ERROR_OK;
}

StdAudio::SA_ERROR StdAudio::StdAudioSpeaker360::UnmuteMusic() // FUNCTION: SHH360 0x82bee140
{
	if (!m_bIsMusicMuted.Get())
		return SA_ERROR_OK;

	StdAudioTrimmer* pTrimmer = GetMusicTrimmer();

	if (!pTrimmer)
		return SA_ERROR_NOT_FOUND;

	pTrimmer->Set(m_fMusicLevel);

	m_bIsMusicMuted.Set(false);

	return SA_ERROR_OK;
}

StdAudio::StdAudioTrimmer* StdAudio::StdAudioSpeaker360::GetMusicTrimmer() // FUNCTION: SHH360 0x82bee1e0
{
	StdAudioString sMusicTrimmer("Music Volume");



	int id = m_pContext->Find(sMusicTrimmer);

	if (IsError(id))
		return NULL;

	StdAudioTrimmer* pTrimmer = m_pContext->LockTurn<StdAudioTrimmer>(id);

	if (IsError(pTrimmer))
		return NULL;

	pTrimmer->Unlock();

	if (pTrimmer->m_Type != SA_ITEM_TRIMMER)
		return NULL;

	return pTrimmer;


}

StdAudio::SA_ERROR StdAudio::StdAudioSpeaker360::SetupXAudio() // FUNCTION: SHH360 0x82bee2c0
{

	Lock();


	TSoundAPI::GetSingleton()->InitializeLowLevelAudio();






	XAUDIOSOURCEVOICEINIT SourceVoice = {0};
	SourceVoice.Format.SampleType = XAUDIOSAMPLETYPE_FLOAT;
	SourceVoice.Format.SampleRate = 44100;
	SourceVoice.MaxPacketCount = 32;
	// The original callback returns a function pointer, which XAudio ignores.
	SourceVoice.pfnPacketCompletionCallback = reinterpret_cast<LPFNXAUDIOVOICEPACKETCALLBACK>(StdAudioSpeaker360PacketCompletionCallback);



	const unsigned int* pnChannel = saiLegalChannels;
	while (*pnChannel)
	{

		SourceVoice.Format.ChannelCount = static_cast<XAUDIOCHANNEL>(*pnChannel);


		HRESULT hr = XAudioCreateSourceVoice(&SourceVoice, &m_pSourceVoice[*pnChannel]);

		if (FAILED(hr))
		{
			STDAUDIO_DEBUG("Could not create audio source voice");
			return static_cast<SA_ERROR>(hr); // The original leaves the speaker locked here.
		}

		m_vXBufferPool[*pnChannel] = new StdAudioSpeaker360XBufferPool;
		m_vXBufferPool[*pnChannel]->m_nChannels = *pnChannel;
		m_vXBufferPool[*pnChannel]->m_pSpeaker360 = this;

		++pnChannel;
	}

	Unlock();

	return SA_ERROR_OK;
}

StdAudio::SA_ERROR StdAudio::StdAudioSpeaker360::TeardownXAudio() // FUNCTION: SHH360 0x82bedc00
{

	for (unsigned int t = 0; t < 8; ++t)
	{
		if (m_pSourceVoice[t])
		{
			m_pSourceVoice[t]->FlushPackets();
			m_pSourceVoice[t]->Release();
			m_pSourceVoice[t] = NULL;
		}
		if (m_vXBufferPool[t])
		{
			delete m_vXBufferPool[t];
			m_vXBufferPool[t] = NULL;
		}
	}


	TSoundAPI::GetSingleton()->ShutdownLowLevelAudio();

	return SA_ERROR_OK;

}

unsigned int StdAudio::StdAudioSpeaker360::GetHunger() // FUNCTION: SHH360 0x82bedc80
{
	return m_nHunger;
}



LPFNXAUDIOVOICEPACKETCALLBACK StdAudio::StdAudioSpeaker360PacketCompletionCallback(LPCXAUDIOVOICEPACKETCALLBACK pCallbackData) // FUNCTION: SHH360 0x82bedc88
{



	if (pCallbackData->Status != XAUDIOPACKETSTATUS_SUCCESS)
	{
		if (pCallbackData->Status == XAUDIOPACKETSTATUS_FLUSHED)
			return NULL;




		STDAUDIO_DEBUG("Packet not processed correctly");
		return NULL;
	}

	StdAudioSpeaker360XBuffer* pXBuffer = static_cast<StdAudioSpeaker360XBuffer*>(pCallbackData->pPacketContext);
	StdAudioSpeaker360XBufferPool* pPool = pXBuffer->GetPool();

	pPool->Release(pXBuffer);

	if (pPool->m_nChannels == 6)
		pPool->m_pSpeaker360->m_nHunger = pPool->GetHunger();

	return NULL;
}





StdAudio::SA_ERROR StdAudio::StdAudioSpeaker360::HeartbeatPatch(const double& timeToWork, StdAudio::StdAudioPatchFloat* ppfInput, unsigned int nChannel) // FUNCTION: SHH360 0x82bee510
{



	static bool bReceivedAudio = false;
	bool bSilence = false;
	float* pFloatSample;
	unsigned int nActualSamples;
	unsigned int nRequestedSamples = (DetermineFramesToProcess(timeToWork) * nChannel) / 2;










	if (nChannel == 6 && bReceivedAudio)
	{
		m_nHunger = m_vXBufferPool[nChannel]->GetHunger();
	}






	StdAudioSpeaker360XBuffer* pXBuffer = m_vXBufferPool[nChannel]->Acquire();
	if (IsError(pXBuffer))
		return SA_INFORMATION_PATCH_FULL;

	SA_ERROR result = ppfInput->Lock();




	if (IsError(result))
	{
		STDAUDIO_DEBUG("Input not lockable");
		return result;
	}


	ppfInput->Heartbeat(0.0);

	ppfInput->AcquireOutputBuffer(nRequestedSamples, &pFloatSample, nActualSamples);











	if (!nActualSamples)
	{
		bSilence = true;
		nActualSamples = nRequestedSamples;
	}
	else
		bReceivedAudio = true;

	unsigned int nBytes = nActualSamples * sizeof(float);

	if (IsError(pXBuffer->SetSize(nBytes)))
	{
		ppfInput->ReleaseOutputBuffer();
		ppfInput->Unlock();
		m_vXBufferPool[nChannel]->Release(pXBuffer);
		STDAUDIO_DEBUG("XAudio buffer too small!");
		return SA_ERROR_BUFFER_TOO_BIG;
	}

	float* pfTarget = reinterpret_cast<float*>(pXBuffer->GetBuffer());
	if (bSilence)
	{
		XMemSet(pfTarget, 0, nBytes);
	}
	else
	{










		if (nChannel == 6)
		{
			if (GetActualChannels() == 2)
				CopyAndDownmix5_1ToStereo(pfTarget, pFloatSample, nActualSamples / 6);
			else
				CopyAndConvertToWAVOrder(pfTarget, pFloatSample, nActualSamples / 6);
		}
		else
		{
			XMemCpy(pfTarget, pFloatSample, nBytes);
		}
	}



	if (FAILED(m_pSourceVoice[nChannel]->SubmitSourceBuffer(pXBuffer, 0)))
	{
		ppfInput->ReleaseOutputBuffer();
		ppfInput->Unlock();
		m_vXBufferPool[nChannel]->Release(pXBuffer);
		STDAUDIO_DEBUG("Couldn't submit source buffer!");
		return SA_INFORMATION_PATCH_FULL;
	}



	ppfInput->ReleaseOutputBuffer();
	ppfInput->Unlock();

	return SA_ERROR_OK;
}

StdAudio::SA_ERROR StdAudio::StdAudioSpeaker360::Heartbeat(const double& timeToWork) // FUNCTION: SHH360 0x82bedd40
{
	HandleNativeMusicPlayer();

	SA_ERROR result = SA_ERROR_OK;


	const unsigned int* pnChannel = saiLegalChannels;
	while (*pnChannel)
	{




		SA_ERROR status = HeartbeatPatch(timeToWork, m_pPatch[*pnChannel], *pnChannel);



		if (IsError(status))
			result = status;


		++pnChannel;
	}



	return result;
}

StdAudio::SA_ERROR StdAudio::StdAudioSpeaker360::Attach() // FUNCTION: SHH360 0x82bedde0
{


	const unsigned int* pnChannel = saiLegalChannels;
	while (*pnChannel)
	{
		HRESULT hr = m_pSourceVoice[*pnChannel]->Start(0);

		if (FAILED(hr))
			return SA_ERROR_DAC_REFUSED_START;

		++pnChannel;
	}

	return StdAudioSpeaker::Attach();

}

StdAudio::SA_ERROR StdAudio::StdAudioSpeaker360::Detach() // FUNCTION: SHH360 0x82bede68
{


	const unsigned int* pnChannel = saiLegalChannels;
	while (*pnChannel)
	{
		HRESULT hr = m_pSourceVoice[*pnChannel]->Stop(0);

		if (FAILED(hr))
			return SA_ERROR_DAC_REFUSED_START;

		++pnChannel;
	}

	return StdAudioSpeaker::Detach();
}


// Compiler-generated in this object:
// FUNCTION: SHH360 0x82bee4a0 ??_EStdAudioSpeaker360@StdAudio@@UAAPAXI@Z
#endif

// FUNCTION: SHH360 0x8319f1a8 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f1e8 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f228 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f268 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f2a8 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1ab8 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1ac8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1ad8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1ae8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
