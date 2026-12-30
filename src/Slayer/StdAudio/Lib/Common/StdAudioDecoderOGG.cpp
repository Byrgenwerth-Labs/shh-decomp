#include "../../StdAudioCoder.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioPlug.h"
#include "StdAudioDebug.h"
#include "StdAudioMemory.h"
#include "StdAudioDecoderOGGPool.h"
#include "../../../Standard/StdTrivialMemoryPool.h"
#include "../../../Standard/StdMemory.h"
#include "../../../Standard/StdMem_Track.h"
#include <stdio.h>
#include <string.h>
#include "../../StdAudioContext.h"
#include "StdAudioSpeaker.h"
#include "../../StdAudioPlayer.h"
#include "../../StdAudioFilter.h"
namespace StdAudio
{
#include "tremorlowmem/ivorbisfile.h"
// GLOBAL: SHH 0x118f35d4
ov_callbacks StdAudioDecoderOGGCallbacks =
{
	StdAudioDecoderOGGCallbackRead,
	StdAudioDecoderOGGCallbackFseek,
	StdAudioDecoderOGGCallbackFclose,
	StdAudioDecoderOGGCallbackFtell,
};
// GLOBAL: SHH 0x118f35e4
float s_fDelayNewDecodeHunger = 84.0f;
}

namespace
{
// GLOBAL: SHH 0x11b7c128
volatile unsigned int s_nOggPoolsAllocated; // volatile: the Xbox 360 PDB records this qualifier
// GLOBAL: SHH 0x11b7c12c
TTrivialMemoryPool* s_pFreePools;
// GLOBAL: SHH 0x11b7c138
const double SA_DECODER_TO_DAC_LATENCY = 0.21f; double s_fDecoderToDACLatency = SA_DECODER_TO_DAC_LATENCY;
const double s_UnknownTime = -1.0;
}
unsigned int StdAudio::StdAudioDecoderOGGCallbackRead(void* ptr, unsigned int size, unsigned int count, void* stream) // FUNCTION: SHH 0x10c32970 // MATCH-PENDING: R17, two code-free statements (lines 98-99) at X360 _d lines 90-99 (no code there; owner ruling 2026-12-11) // FUNCTION: SHH360 0x82bbb3f8
{
	if (!ptr)
	{
		STDAUDIO_DEBUG("Invalid Ogg Vorbis callback read");
		return 0;
	}

	unsigned int nRequestedInputSamples = size * count;
	StdAudioDecoderOGG* pSelf = static_cast<StdAudioDecoderOGG*>(stream);
	if (pSelf->m_nBytesInSource && pSelf->m_nBytesInSource == pSelf->m_nBytesProcessed)
		return 0;

	if (pSelf->m_pbInput->HasReaders())
		pSelf->m_pbInput->ReleaseOutputBuffer();

	if (pSelf->m_nBytesInSource && nRequestedInputSamples + pSelf->m_nBytesProcessed > pSelf->m_nBytesInSource)
		nRequestedInputSamples = pSelf->m_nBytesInSource - pSelf->m_nBytesProcessed;

	pSelf->KickInputPatch();
	pSelf->m_pbInput->AcquireOutputBuffer(nRequestedInputSamples, &pSelf->m_pbCurrentInput, pSelf->m_nActualInputSamples);
	if (!pSelf->m_nActualInputSamples)
	{



















		STDAUDIO_DEBUG("OGG stream empty");
		pSelf->m_pbInput->ReleaseOutputBuffer();
		return 0;
	}

	pSelf->m_nBytesProcessed += pSelf->m_nActualInputSamples;








#ifndef _XBOX
	if (0) {}
	if (0) {}
#endif
	memcpy(ptr, pSelf->m_pbCurrentInput, pSelf->m_nActualInputSamples);

	return pSelf->m_nActualInputSamples;
}
































int StdAudio::StdAudioDecoderOGGCallbackFseek(void* stream, __int64 offset, int origin) // FUNCTION: SHH 0x10c32b00 // FUNCTION: SHH360 0x82bba320
{
	return -1;

}















int StdAudio::StdAudioDecoderOGGCallbackFclose(void* stream) // FUNCTION: SHH 0x10c32b10 // FUNCTION: SHH360 0x82bba328
{
	return 0;
}















long StdAudio::StdAudioDecoderOGGCallbackFtell(void* stream) // FUNCTION: SHH 0x10c32b20 // FUNCTION: SHH360 0x82bba330
{
	return -1;

}
StdAudio::StdAudioDecoderOGG::StdAudioDecoderOGG() // FUNCTION: SHH 0x10c32b30 // FUNCTION: SHH360 0x82bbb550
{
	m_pbInput = 0;
	m_pfOutput = 0;
	m_pMemoryPool = 0;
	m_pVorbisFile = 0;
	m_pVorbisBuffer = 0;
	StdAudioDecoderOGG::Reset();
}
StdAudio::StdAudioDecoderOGG::~StdAudioDecoderOGG() // FUNCTION: SHH 0x10c32bc0 // FUNCTION: SHH360 0x82bbb5c0
{
	StdAudioDecoderOGG::Reset();
}
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::Reset() // FUNCTION: SHH 0x10c32c20 // STUB: SHH360 0x82bbab80
{
	m_bIsOpening = true;
	m_pbCurrentInput = 0;
	m_tOffset = s_UnknownTime;
	ReleaseMemoryPool();
	m_bZombie.Set(false);
	return StdAudioProcess::Reset();
}
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::CheckType() // FUNCTION: SHH 0x10c32c80 // FUNCTION: SHH360 0x82bbac18
{
	vorbis_info* pvi = ov_info(m_pVorbisFile, -1);
	if (!pvi)
		return SA_ERROR_CANNOT_ATTACH;
	if (pvi->rate != 44100)
	{
		STDAUDIO_DEBUG(*TString("Sample rate of %s is not default of %d Hz; please resample", *m_pParentPlayer->GetFileName(), 44100));
		if (true) // R36: The original tests a constant before returning from the sample-rate diagnostic.
			return SA_ERROR_CANNOT_ATTACH;
	}
	SA_PATCH_MAJOR_TYPE* pMajor;
	StdAudioPatchMinorType* pMinor;
	if (IsError(GetOutputType(&pMajor, &pMinor)))
		return SA_ERROR_CANNOT_ATTACH;

	bool bFormatChanged = pMinor->m_NumChannels != pvi->channels || pMinor->m_SampleRate != pvi->rate;
	pMinor->m_NumChannels = static_cast<unsigned char>(pvi->channels);
	pMinor->m_SampleRate = static_cast<unsigned short>(pvi->rate);

	long lBitrateGuess = pvi->bitrate_nominal;
	if (!lBitrateGuess)
		lBitrateGuess = pvi->bitrate_lower;

	m_tLength = static_cast<double>(m_nBytesInSource * 8) / lBitrateGuess;

	if (bFormatChanged)
	{
		if (m_pfOutput)
			return m_pfOutput->ChangeImpedance(pMajor, pMinor);
		else
		{











#ifdef _XBOX
			// X360 diagnostic sits at line 249.
			STDAUDIO_DEBUG("Impedance change without connected patch -- request will not propagate");
			return SA_INFORMATION_IMPEDANCE_CHANGED;
		}
	}
	return SA_ERROR_OK;
#else
			// PC diagnostic sits eleven lines below X360.
			// Keep the two retail __LINE__ values aligned via platform guards.
			// First, check that the output patch is detached before warning.
			// Then emit the retail diagnostic at line 260.
			// Finally report SA_INFORMATION_IMPEDANCE_CHANGED.
			STDAUDIO_DEBUG("Impedance change without connected patch -- request will not propagate");
			return SA_INFORMATION_IMPEDANCE_CHANGED;
		}
	}
	return SA_ERROR_OK;
#endif
}



void StdAudio::StdAudioDecoderOGG::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c32ee0 // FUNCTION: SHH360 0x82bba338
{
	StdAudioProcess::XML_Serialize(f);
}

StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::ReleasePatches() // FUNCTION: SHH 0x10c32f00 // FUNCTION: SHH360 0x82bbae18
{
	StdAudioPoolSet(0);
	if (m_pbInput->HasReaders())
		m_pbInput->ReleaseOutputBuffer();
	if (m_ppOutput->HasWriters())
		m_pfOutput->ReleaseInputBuffer();
	m_pfOutput->Unlock();
	return SA_ERROR_OK;

}




StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::AcquireMemoryPool() // FUNCTION: SHH 0x10c32f70 // STUB: SHH360 0x82bba340
{
	if (!m_pMemoryPool)
	{
		++s_nOggPoolsAllocated;
		if (s_nOggPoolsAllocated > 32)
		{
			--s_nOggPoolsAllocated;
			return SA_ERROR_OUT_OF_MEMORY;
		}
		Mem_PushCategory("Ogg Vorbis pool", MEMORYGROUP_AUDIO);
		if (s_pFreePools)
		{
			m_pMemoryPool = s_pFreePools;
			s_pFreePools = reinterpret_cast<TTrivialMemoryPool*>(m_pMemoryPool->m_userData);
			m_pMemoryPool->Reset();
		}
		else
		{
			m_pMemoryPool = new TTrivialMemoryPool(reinterpret_cast<int>(this), 192 * 1024, 96 * 1024, PoolUse_AudioMisc);
			m_pMemoryPool->Init();
		}
		StdAudioPoolSet(m_pMemoryPool);
		m_pVorbisFile = static_cast<OggVorbis_File*>(StdAudioPoolMalloc(sizeof(OggVorbis_File)));
		m_pVorbisBuffer = static_cast<short*>(StdAudioPoolMalloc(32768));
		Mem_PopCategory("Ogg Vorbis pool");
		StdAudioPoolSet(0);
	}
	return SA_ERROR_OK;
}


















StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::ReleaseMemoryPool() // FUNCTION: SHH 0x10c33100 // STUB: SHH360 0x82bba460
{
	if (m_pMemoryPool)
	{
		m_pMemoryPool->m_userData = reinterpret_cast<int>(s_pFreePools);
		s_pFreePools = m_pMemoryPool;
		m_pMemoryPool = 0;
		m_pVorbisFile = 0;
		m_pVorbisBuffer = 0;
		--s_nOggPoolsAllocated;
	}
	return SA_ERROR_OK;
}
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::ReleaseAllMemoryPools() // FUNCTION: SHH 0x10c33170 // FUNCTION: SHH360 0x82bbae80
{
	while (s_pFreePools)
	{
		TTrivialMemoryPool* pNext = reinterpret_cast<TTrivialMemoryPool*>(s_pFreePools->m_userData);
		delete s_pFreePools;
		s_pFreePools = pNext;
	}
	return SA_ERROR_OK;
}


StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::ValidateOggVorbisOpen(unsigned int eResult) // FUNCTION: SHH 0x10c331e0 // FUNCTION: SHH360 0x82bba4b0
{
	switch (eResult)
	{
		// Keep X360 (368..383) and PC (379..394) case diagnostics at their retail lines.
		STD_XBOX_ONLY(case OV_EREAD: STDAUDIO_DEBUG("Media returned error");)
			STD_XBOX_ONLY(break;)
		STD_XBOX_ONLY(case OV_ENOTVORBIS:)
			STD_XBOX_ONLY(STDAUDIO_DEBUG("Not a Vorbis bitstream");)
			STD_XBOX_ONLY(break;)
		STD_XBOX_ONLY(case OV_EVERSION:)
			STD_XBOX_ONLY(STDAUDIO_DEBUG("Vorbis version mismatch");)
			STD_XBOX_ONLY(break;)
		STD_XBOX_ONLY(case OV_EBADHEADER:)
			STD_XBOX_ONLY(STDAUDIO_DEBUG("Invalid bitstream header");)
			STD_XBOX_ONLY(break;)
		STD_PC_ONLY(case OV_EREAD: STDAUDIO_DEBUG("Media returned error"); break;)
		STD_XBOX_ONLY(case OV_EFAULT: STDAUDIO_DEBUG("Internal stack corruption"); break;)
		STD_PC_ONLY(case OV_ENOTVORBIS:)
			STD_PC_ONLY(STDAUDIO_DEBUG("Not a Vorbis bitstream");)
		STD_XBOX_ONLY(default: STDAUDIO_DEBUG("Undocumented Ogg Vorbis error"); break;)
			STD_PC_ONLY(break;)
		STD_PC_ONLY(case OV_EVERSION: STDAUDIO_DEBUG("Vorbis version mismatch");)
			STD_PC_ONLY(break;)
		STD_PC_ONLY(case OV_EBADHEADER:)
			STD_PC_ONLY(STDAUDIO_DEBUG("Invalid bitstream header");)
			STD_PC_ONLY(break;)
		STD_PC_ONLY(case OV_EFAULT:)
			STD_PC_ONLY(STDAUDIO_DEBUG("Internal stack corruption");)
			STD_PC_ONLY(break;)
		STD_PC_ONLY(default:)
			STD_PC_ONLY(STDAUDIO_DEBUG("Undocumented Ogg Vorbis error");)
			STD_PC_ONLY(break;)
	}
	return SA_ERROR_PATCH_EMPTY;
}
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::ValidateOggVorbisRead(unsigned int nBytesDecoded) // FUNCTION: SHH 0x10c333c0 // FUNCTION: SHH360 0x82bba650
{
	switch (nBytesDecoded)
	{
		case 0:
			if (m_pParentPlayer && !m_pParentPlayer->WillLoop()) GiveUp();
			return SA_INFORMATION_OGG_END_OF_SOURCE;
#ifdef _XBOX
		case OV_HOLE: ReleasePatches();
			if (m_pParentPlayer && !m_pParentPlayer->WillLoop()) GiveUp();
			STDAUDIO_DEBUG("OGG: Interruption in the data stream");
			return SA_WARNING_OGG_HOLE;
		case OV_EBADLINK:
			// X360 OV_EBADLINK diagnostic sits at line 414.
			// Keep the two retail __LINE__ values aligned via platform guards.
			STDAUDIO_DEBUG("OGG: Invalid or corrupt stream section");
			GiveUp();
			return SA_ERROR_PATCH_EMPTY;
#else
		case OV_HOLE: ReleasePatches();
			if (m_pParentPlayer && !m_pParentPlayer->WillLoop()) GiveUp();
			STDAUDIO_DEBUG("OGG: Interruption in the data stream");
			return SA_WARNING_OGG_HOLE;
		case OV_EBADLINK:
			// PC OV_EBADLINK diagnostic sits at line 425.
			// Keep the two retail __LINE__ values aligned via platform guards.
			STDAUDIO_DEBUG("OGG: Invalid or corrupt stream section");
			GiveUp();
			return SA_ERROR_PATCH_EMPTY;
#endif
	}
	return SA_ERROR_OK;
}
namespace
{
// Inferred name: retail and the X360 build both load this factor from the object's own constant data, not from a pooled literal.
const float s_fInt16ToFloatVoltage = 1.0f / 32768.0f;
}

StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c33520 // MATCH-PENDING: R17, one code-free statement (line 523) at X360 _d lines 541-546 (no code there; owner ruling 2026-12-11) // FUNCTION: SHH360 0x82bbb600
{
	unsigned int nLogicalBitstream;
	SA_PATCH_MAJOR_TYPE* pMajor = 0;
	float* pfOut;
	unsigned int nRequestedOutputSamples;
	unsigned int nBytesDecoded;
	unsigned int eResult;
	unsigned int nSamplesDecoded;
	SA_ERROR eCheck;
	unsigned int nActualOutputSamples;
	StdAudioPatchMinorType* pMinor = 0;
	unsigned int nRequestedInputSamples;
#ifdef _XBOX
	GetOutputType(&pMajor, &pMinor);
	if (!pMajor || !pMinor) return SA_ERROR_CANNOT_ATTACH;
	nRequestedOutputSamples = DetermineFramesToProcess(timeToWork) * pMinor->m_NumChannels;
	if (!m_pbInput || !m_pfOutput)
		return SA_ERROR_CANNOT_ATTACH;
	if (m_bZombie.Get())
		return SA_WARNING_ZOMBIE_PROCESS;
	if (IsError(m_pfOutput->Lock()))
	{
		STDAUDIO_DEBUG("Ogg output not lockable");
		return SA_ERROR_CANNOT_LOCK; }
#else
	GetOutputType(&pMajor, &pMinor);
	if (!pMajor || !pMinor) return SA_ERROR_CANNOT_ATTACH;
	nRequestedOutputSamples = DetermineFramesToProcess(timeToWork) * pMinor->m_NumChannels;
	if (!m_pbInput || !m_pfOutput) return SA_ERROR_CANNOT_ATTACH;
	if (m_bZombie.Get())
		return SA_WARNING_ZOMBIE_PROCESS;
	if (IsError(m_pfOutput->Lock()))
	{
		STDAUDIO_DEBUG("Ogg output not lockable");
		return SA_ERROR_CANNOT_LOCK; }
#endif
	m_pfOutput->AcquireInputBuffer(nRequestedOutputSamples, &pfOut, nActualOutputSamples);
	if (!nActualOutputSamples)
	{
		ReleasePatches();
		return SA_INFORMATION_PATCH_FULL;
	}

	if (IsError(AcquireMemoryPool()))
	{
		ReleasePatches();
		GiveUp();
		return SA_ERROR_OUT_OF_MEMORY;
	}

	nRequestedInputSamples = nActualOutputSamples;
	if (nRequestedInputSamples > 1024)
		nRequestedInputSamples = 1024;

	while (nActualOutputSamples)
	{
		StdAudioPoolSet(m_pMemoryPool);

		if (m_bIsOpening)
		{
			if (m_pParentPlayer && !m_pParentPlayer->WillLoop() &&
				m_pContext->m_pDefaultOutput->GetHunger() < s_fDelayNewDecodeHunger &&
				m_nDelayedHeartbeats++ < 100)
			{
				ReleasePatches();
				return SA_INFORMATION_PROCESSING_DELAYED;
			}
			if (IsError(KickInputPatch()))
			{
				ReleasePatches();
				return SA_ERROR_CANNOT_LOCK;
			}

			m_pbInput->AcquireOutputBuffer(1024, &m_pbCurrentInput, m_nActualInputSamples);
			if (!m_nActualInputSamples)
			{
				ReleasePatches();
				return SA_ERROR_PATCH_EMPTY;
			}

			m_nBytesInSource = GetSourceLength();
			if (IsError(m_nBytesInSource))
				m_nBytesInSource = 0;
			m_nBytesProcessed = m_nActualInputSamples;
#ifndef _XBOX
			if (0) {}
#endif






















			STD_XBOX_ONLY(if (!*reinterpret_cast<unsigned int*>(m_pbCurrentInput)))
				STD_XBOX_ONLY(STDAUDIO_DEBUG(*TString("Ogg decoder %d received an empty opening buffer from upstream", m_Id));)
			STD_XBOX_ONLY(eResult = ov_open_callbacks(
				this,
				m_pVorbisFile,
				m_pbCurrentInput,
				m_nActualInputSamples,
				StdAudioDecoderOGGCallbacks);)
			STD_XBOX_ONLY(if (eResult))
			STD_XBOX_ONLY({)
			// Keep X360 and PC opening diagnostics at their retail lines.
			STD_PC_ONLY(if (!*reinterpret_cast<unsigned int*>(m_pbCurrentInput)))
				STD_PC_ONLY(STDAUDIO_DEBUG(*TString("Ogg decoder %d received an empty opening buffer from upstream", m_Id));)
				STD_XBOX_ONLY(STDAUDIO_DEBUG(*TString("Decoder %d cannot parse OGG file", m_Id)); ValidateOggVorbisOpen(eResult); ReleasePatches(); GiveUp(); return SA_ERROR_PATCH_EMPTY; })
#ifndef _XBOX
			eResult = ov_open_callbacks(
				this,
				m_pVorbisFile,
				m_pbCurrentInput,
				m_nActualInputSamples,
				StdAudioDecoderOGGCallbacks);
			if (eResult)
			{
				// PC parse-failure diagnostic sits at line 572.
				STDAUDIO_DEBUG(*TString("Decoder %d cannot parse OGG file", m_Id));
				ValidateOggVorbisOpen(eResult);
				ReleasePatches();
				GiveUp();
				return SA_ERROR_PATCH_EMPTY;
			}
#endif
			m_tOffset = 0.0;
			eCheck = CheckType();
			switch (eCheck)
			{
				case SA_INFORMATION_IMPEDANCE_CHANGED:
					ReleasePatches();
					Attach();
					m_bIsOpening = false;
					return eCheck;
					break;
				case SA_ERROR_OK:
					m_bIsOpening = false;
					break;
				default:
					// Keep X360 (594/603) and PC (605/614) diagnostics at their retail lines.
					STD_XBOX_ONLY(STDAUDIO_DEBUG("Ogg type check failed");)
					STD_XBOX_ONLY(ReleasePatches();)
					STD_XBOX_ONLY(GiveUp();)
					STD_XBOX_ONLY(return eCheck;)
			STD_XBOX_ONLY(})
		STD_XBOX_ONLY(})
		STD_XBOX_ONLY(if (nActualOutputSamples % pMinor->m_NumChannels))
		STD_XBOX_ONLY({)
			// X360 sample-alignment diagnostic sits at line 603.
			STD_XBOX_ONLY(STDAUDIO_DEBUG(*TString("Ogg sample output not alignable; aborting playback on %s", m_pParentPlayer->GetFileName())); ReleasePatches(); GiveUp(); })
					// PC default branch of switch(eCheck) sits at line 605.
					STD_PC_ONLY(STDAUDIO_DEBUG("Ogg type check failed");)
					STD_PC_ONLY(ReleasePatches();)
					STD_PC_ONLY(GiveUp();)
					STD_PC_ONLY(return eCheck;)
			STD_PC_ONLY(})
		STD_PC_ONLY(})
		STD_PC_ONLY(if (nActualOutputSamples % pMinor->m_NumChannels))
		STD_PC_ONLY({)
			// PC sample-alignment diagnostic sits at line 614.
			STD_PC_ONLY(STDAUDIO_DEBUG(*TString("Ogg sample output not alignable; aborting playback on %s", m_pParentPlayer->GetFileName()));)
			STD_PC_ONLY(ReleasePatches();)
			STD_PC_ONLY(GiveUp();)
		STD_PC_ONLY(})
		nBytesDecoded = ov_read(m_pVorbisFile, m_pVorbisBuffer, nActualOutputSamples * sizeof(short), reinterpret_cast<int*>(&nLogicalBitstream));
		StdAudioPoolSet(0);
		eCheck = ValidateOggVorbisRead(nBytesDecoded);
		if (eCheck == SA_INFORMATION_OGG_END_OF_SOURCE && m_pParentPlayer && m_pParentPlayer->WillLoop())
		{
			m_bIsOpening = true;
			m_nBytesProcessed = 0;
			m_tOffset = 0.0;
			if (m_pbInput->HasReaders())
				m_pbInput->ReleaseOutputBuffer();
			ReleaseMemoryPool();
			if (IsError(AcquireMemoryPool()))
			{






















				STD_XBOX_ONLY(STDAUDIO_DEBUG("Out of pool memory");)
				STD_XBOX_ONLY(GiveUp();)
			STD_XBOX_ONLY(})
			STD_XBOX_ONLY(m_pParentPlayer->DecoderLooped();)
			STD_XBOX_ONLY(continue;)
		STD_XBOX_ONLY(})
		STD_XBOX_ONLY(if (eCheck == SA_INFORMATION_OGG_END_OF_SOURCE))
		STD_XBOX_ONLY({)
			STD_XBOX_ONLY(if (m_pParentPlayer))
				STD_XBOX_ONLY(m_pParentPlayer->Stop();)
			STD_XBOX_ONLY(break; })
				STD_PC_ONLY(STDAUDIO_DEBUG("Out of pool memory");)
				STD_PC_ONLY(GiveUp();)
			STD_PC_ONLY(})
			STD_PC_ONLY(m_pParentPlayer->DecoderLooped();)
			STD_PC_ONLY(continue;)
		STD_PC_ONLY(})
		STD_PC_ONLY(if (eCheck == SA_INFORMATION_OGG_END_OF_SOURCE))
		STD_PC_ONLY({)
			STD_PC_ONLY(if (m_pParentPlayer))
				STD_PC_ONLY(m_pParentPlayer->Stop();)
			STD_PC_ONLY(break;)
		STD_PC_ONLY(})
		if (IsError(eCheck))
		{
			STD_XBOX_ONLY(STDAUDIO_DEBUG("Ogg read check failed");)
			STD_XBOX_ONLY(ReleasePatches();)
			STD_XBOX_ONLY(return SA_ERROR_PATCH_EMPTY;)
		STD_XBOX_ONLY(})
		STD_XBOX_ONLY(if (nBytesDecoded > nActualOutputSamples * sizeof(short) * pMinor->m_NumChannels))
		STD_XBOX_ONLY({)
			// X360 huge-buffer diagnostic sits at line 685.
			STD_XBOX_ONLY(STDAUDIO_DEBUG(*TString("Huge buffer returned from OGG: %d bytes requested, giving up on this source", nBytesDecoded));)
			STD_XBOX_ONLY(ReleasePatches();)
			STD_XBOX_ONLY(GiveUp();)
			STD_XBOX_ONLY(return SA_ERROR_PATCH_EMPTY; })
			STD_PC_ONLY(STDAUDIO_DEBUG("Ogg read check failed");)
			STD_PC_ONLY(ReleasePatches();)
			STD_PC_ONLY(return SA_ERROR_PATCH_EMPTY;)
		STD_PC_ONLY(})
		STD_PC_ONLY(if (nBytesDecoded > nActualOutputSamples * sizeof(short) * pMinor->m_NumChannels))
		STD_PC_ONLY({)
			// PC huge-buffer diagnostic sits at line 696.
			STD_PC_ONLY(STDAUDIO_DEBUG(*TString("Huge buffer returned from OGG: %d bytes requested, giving up on this source", nBytesDecoded));)
			STD_PC_ONLY(ReleasePatches();)
			STD_PC_ONLY(GiveUp();)
			STD_PC_ONLY(return SA_ERROR_PATCH_EMPTY;)
		STD_PC_ONLY(})

		nSamplesDecoded = nBytesDecoded / sizeof(short);
		float fConvertInt16ToFloatVoltage = s_fInt16ToFloatVoltage;
		if (nSamplesDecoded % 2 == 0)
		{
			unsigned int nDualSamples = nSamplesDecoded / 2;
			long* pCurrent = reinterpret_cast<long*>(m_pVorbisBuffer);
			int nTwoSamples; short nFirstSample, nSecondSample;
			// The PC path adds the high half of each packed pair first.
			for (int t = 0; t < nDualSamples; ++t)
			{
				nTwoSamples = *pCurrent++;
				nFirstSample = static_cast<short>(nTwoSamples >> 16);
				*pfOut += nFirstSample * fConvertInt16ToFloatVoltage;
				++pfOut;
				nSecondSample = static_cast<short>(nTwoSamples & 0xFFFF);
				*pfOut += nSecondSample * fConvertInt16ToFloatVoltage;
				++pfOut;
			}
		}
		else
		{
			short* pCurrent = m_pVorbisBuffer;
			for (int t = 0; t < nSamplesDecoded; ++t)
			{
				*pfOut += *pCurrent * fConvertInt16ToFloatVoltage;
				++pCurrent;
				++pfOut;
			}
		}

		nActualOutputSamples -= nSamplesDecoded;
		m_tOffset += static_cast<double>(nSamplesDecoded) / pMinor->m_NumChannels / 44100.0;
		if (m_tOffset > m_tLength)
			m_tLength = m_tOffset;
	}

	ReleasePatches();
	return StdAudioProcess::Heartbeat(timeToWork);
}



























































































































StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c34280 // STUB: SHH360 0x82bba7f8
{
	switch (pCurrentEvent->m_EventType)
	{
		case SA_EVENT_START:
			break;
		case SA_EVENT_STOP:
			ReleaseMemoryPool();
			break;
	}
	return StdAudioDecoder::ProcessEvent(pCurrentEvent);





}


StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::Attach() // FUNCTION: SHH 0x10c342c0 // FUNCTION: SHH360 0x82bbaed0
{
	if (CountInputPlugs() != 1)
		return SA_ERROR_CANNOT_ATTACH;

	SA_PATCH_MAJOR_TYPE* pMajor;
	StdAudioPatchMinorType* pMinor;
	if (IsError(GetInputType(&pMajor, &pMinor)))
		return SA_ERROR_CANNOT_ATTACH;
	if (*pMajor != SA_PATCH_AUDIO)
		return SA_ERROR_CANNOT_ATTACH;
	if (pMinor->m_Format != SA_PATCH_OGG)
		return SA_ERROR_CANNOT_ATTACH;

	m_pbInput = GetInputPatch<StdAudioPatchByte>();
	if (IsError(m_pbInput))
	{
		m_pbInput = 0;
		return SA_ERROR_CANNOT_ATTACH;
	}
	if (m_pbInput->GetSize() < 32768)
		m_pbInput->Resize(32768);
	m_pbInput->SetOutputAlignment(1);
	m_pbInput->Unlock();

	if (IsError(StdAudioDecoder::Attach()))
		return SA_ERROR_CANNOT_ATTACH;
	if (CountOutputPlugs() != 1)
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(GetOutputType(&pMajor, &pMinor)))
		return SA_ERROR_CANNOT_ATTACH;
	if (*pMajor != SA_PATCH_AUDIO)
		return SA_ERROR_CANNOT_ATTACH;
	if (pMinor->m_Format != SA_PATCH_RAW)
		return SA_ERROR_CANNOT_ATTACH;
	if (pMinor->m_Intrinsic != SA_INTRINSIC_FLOAT)
		return SA_ERROR_CANNOT_ATTACH;

	m_pfOutput = GetOutputPatch<StdAudioPatchFloat>();
	if (IsError(m_pfOutput))
	{
		m_pfOutput = 0;
		m_pbInput = 0;
		return SA_ERROR_CANNOT_ATTACH;
	}
	m_pfOutput->Unlock();
	return SA_ERROR_OK;
}












StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::Detach() // FUNCTION: SHH 0x10c344c0 // FUNCTION: SHH360 0x82bba848
{
	m_pbInput = 0;
	m_pfOutput = 0;
	m_tLength = s_UnknownTime;
	Reset();
	return StdAudioDecoder::Detach();



}




double StdAudio::StdAudioDecoderOGG::GetOffset() // FUNCTION: SHH 0x10c34510 // FUNCTION: SHH360 0x82bba8a0
{
	return m_tOffset - s_fDecoderToDACLatency;
}


double StdAudio::StdAudioDecoderOGG::GetLength() // FUNCTION: SHH 0x10c34530 // FUNCTION: SHH360 0x82bba8b8
{
	return m_tLength;
}

bool StdAudio::StdAudioDecoderOGG::IsPlaying() // FUNCTION: SHH 0x10c34550 // FUNCTION: SHH360 0x82bba8c0
{
	return StdAudioProcess::IsPlaying();
}

bool StdAudio::StdAudioDecoderOGG::IsPrerolling() // FUNCTION: SHH 0x10c34570 // FUNCTION: SHH360 0x82bba8c8
{
	return IsPlaying() && m_nBytesProcessed == 0;
}

bool StdAudio::StdAudioDecoderOGG::IsPaused() // FUNCTION: SHH 0x10c345b0 // FUNCTION: SHH360 0x82bba928
{
	return m_State == SA_PROCESS_PAUSE;
}

bool StdAudio::StdAudioDecoderOGG::IsStopped() // FUNCTION: SHH 0x10c345d0 // FUNCTION: SHH360 0x82bba940
{
	return !IsPlaying();
}

StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::CreatePlugs() // FUNCTION: SHH 0x10c34600 // FUNCTION: SHH360 0x82bba978
{
	if (IsError(StdAudioDecoder::CreatePlugs()))
		return SA_ERROR_CANNOT_ATTACH;
	StdAudioPlug* ppInput = GetInputPlug();
	if (IsError(ppInput))
		return SA_ERROR_CANNOT_ATTACH;
	ppInput->m_MinorType.m_Format = SA_PATCH_OGG;
	ppInput->Unlock();
	return SA_ERROR_OK;

}

StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::CreatePatches() // FUNCTION: SHH 0x10c34670 // FUNCTION: SHH360 0x82bbaa10
{
	return StdAudioDecoder::CreatePatches();
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10c34df0 ??_GStdAudioDecoderOGG@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bbc1d8

// FUNCTION: SHH 0x10c34e30 ?AcquireInputBuffer@?$StdAudioPatchBase@M@StdAudio@@QAE?AW4SA_ERROR@2@IPAPAMAAI@Z // FUNCTION: SHH360 0x82bbb0e0
// Recover the float patch's input-buffer template.
// FUNCTION: SHH 0x10c350d0 ?ReleaseInputBuffer@?$StdAudioPatchBase@M@StdAudio@@QAE?AW4SA_ERROR@2@XZ // FUNCTION: SHH360 0x82bbaa18
// Recover the float patch's release template.
// FUNCTION: SHH 0x10c35150 ?AcquireOutputBuffer@?$StdAudioPatchBase@D@StdAudio@@QAE?AW4SA_ERROR@2@IPAPADAAI@Z
// MATCH-PENDING: R17, one code-free statement (StdAudioPatch.h line 91) at X360 _d lines 506-509 (no code there; owner ruling 2026-12-11)
// FUNCTION: SHH360 0x82bbb2a0
// FUNCTION: SHH 0x10c35340 ?ReleaseOutputBuffer@?$StdAudioPatchBase@D@StdAudio@@QAE?AW4SA_ERROR@2@XZ // FUNCTION: SHH360 0x82bbaa98
// Recover the byte patch's release template in this unit.

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82bba318 ??DStdAudioString@StdAudio@@QBAPBDXZ
// FUNCTION: SHH360 0x82bbab70 ?Begin@?$StdAudioBuffer@M@StdAudio@@QAAPAMXZ
// FUNCTION: SHH360 0x82bbab78 ?Begin@?$StdAudioBuffer@D@StdAudio@@QAAPADXZ

// FUNCTION: SHH360 0x831993f0 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83199430 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83199470 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x831994b0 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0cc8 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0cd8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0ce8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0cf8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
