// flags-x360: /GS-
#include "RndMoviePlayer.h"
#include "../material/RndTexture.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "StdAssert.h"
#include "StdList.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "../RndTimers.h"
#include <stddef.h>
#include "StdSimple.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../StdGlobal/StdGlobalResource.h"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../platform_specific/dx9/RndStateStack_DX9.hpp"
#include "../system/RndCameraState.h"
#include "../system/RndDisplayManager.h"
#include "../ViewportFX/RndVFXManager.h"
#include "../system/RndCameraState.hpp"
enum { PS_MOVIE_ADJUSTMENTS = 104, PS_MOVIE_TINT = 105 };
enum
{
	RND_MOVIEPLAYER_COMMAND_OPEN = 0x1,
	RND_MOVIEPLAYER_COMMAND_CLOSE = 0x2,
	RND_MOVIEPLAYER_COMMAND_PLAY = 0x4,
	RND_MOVIEPLAYER_COMMAND_PAUSE = 0x8,
	RND_MOVIEPLAYER_COMMAND_SEEK = 0x10,
	RND_MOVIEPLAYER_COMMAND_COMPOSITE = 0x20,
	RND_MOVIEPLAYER_COMMAND_SETVOLUME = 0x40
};
enum
{
	RND_PLATFORMMOVIE_STATUS_CLOSED = 0x1,
	RND_PLATFORMMOVIE_STATUS_OPEN = 0x2, RND_PLATFORMMOVIEPLAYER_STATUS_OPENED = 0x2,
	RND_PLATFORMMOVIE_STATUS_PLAYING = 0x8,
	RND_PLATFORMMOVIE_STATUS_PAUSED = 0x10,
	RND_PLATFORMMOVIE_STATUS_DONE = 0x20,
	RND_PLATFORMMOVIE_STATUS_FRAME_READY = 0x40,
	RND_PLATFORMMOVIE_STATUS_FRAME_DECODED = 0x80,
	RND_BINKSOUNDTRACK_NUMTRACKS = 6
};

inline TRndMoviePlayerTextureFrame::TRndMoviePlayerTextureFrame()
{
	for (unsigned int i = 0; i < 4; ++i)
		RenderedFrame[i] = 0;
}

TRndPShader* TRndMoviePlayer::m_pPxlShader_RenderCompositeMovieFrame;
TRndPShader* TRndMoviePlayer::m_pPxlShader_RenderCompositeMovieFrameNoAlpha;
TSList<TRndMoviePlayer*>* TRndMoviePlayer::m_pMoviePlayerList;
TSList<TRndMoviePlayerPlatformSpecificData*>* TRndMoviePlayer::m_pPlatformSpecficDataList;
TSList<TRndTexture*>* TRndMoviePlayer::m_pTexturesToBeDeletedList;
#ifdef _XBOX
#include "../../../StdAudio/Compat/TSoundAPI.h"
#else
bool TRndMoviePlayer::m_bAllIOIsSuspended;
#endif






TRndMoviePlayerPlatformSpecificData::TRndMoviePlayerPlatformSpecificData() // FUNCTION: SHH 0x111757c0 // FUNCTION: SHH360 0x82993108
{
	m_bHasAlpha = false;
	m_BinkHandle = NULL;
	for (unsigned int i = 0; i < 4; ++i)
	{
		m_PtrMovieFrame[0][i] = NULL;
		m_PtrMovieFrame[1][i] = NULL;
	}
	m_Status = 0;
	m_ReferenceCount = 0;
	m_pParent = NULL;
#ifndef _XBOX
	for (unsigned int i = 0; i < 4; ++i)
		m_pDecodeTextures[i] = NULL;
#endif
	m_Status |= RND_PLATFORMMOVIE_STATUS_CLOSED;
	m_Status &= ~RND_PLATFORMMOVIE_STATUS_OPEN;
}









TRndMoviePlayerPlatformSpecificData::~TRndMoviePlayerPlatformSpecificData() // FUNCTION: SHH 0x111758a0 // FUNCTION: SHH360 0x82996f78
{
	Close();
}

void TRndMoviePlayerPlatformSpecificData::Open(const char* pFilename, bool bSoundEnabled, bool bOpenFromMemoryFile) // FUNCTION: SHH 0x111758c0 // MATCH-PENDING: R17, one code-free statement (line 242) at X360 _d lines 169-224 (no code there; owner ruling 2026-12-11) // FUNCTION: SHH360 0x82993148
{
#ifdef _XBOX
	ASSERT(m_BinkHandle == NULL);


	ASSERT(! ( m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ));
#else

	ASSERT(m_BinkHandle == NULL);


	ASSERT(! ( m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ));
#endif
	if (bSoundEnabled)
	{
		unsigned int trackIDsToPlay[RND_BINKSOUNDTRACK_NUMTRACKS] = { 0, 1, 2, 3, 4, 5 };
#ifdef _XBOX


		int retVal = BinkSetSoundSystem(BinkOpenXAudio, 0);
		ASSERT(retVal != 0);



		BinkSetSoundTrack(RND_BINKSOUNDTRACK_NUMTRACKS, trackIDsToPlay);



#else
		int retVal = BinkSetSoundSystem(BinkOpenDirectSound, 0);
		ASSERT(retVal != 0);
#endif
	}
	else
	{
		BinkSetSoundTrack(0, NULL);
	}
	unsigned int flags = 0x104400;
	if (bOpenFromMemoryFile)
		m_BinkHandle = BinkOpen(pFilename, flags | BINKFROMMEMORY);
	else
		m_BinkHandle = BinkOpen(pFilename, flags);




	// Tracks are ordered front, surround, low-frequency and center.

#ifdef _XBOX
	ASSERTMSG(m_BinkHandle != NULL, "Unable to open movie!");
	if (bSoundEnabled)
	{
		unsigned int bins[2];
		bins[0] = 0;
		BinkSetMixBins(m_BinkHandle, 0, bins, 1);
		bins[0] = 1;
		BinkSetMixBins(m_BinkHandle, 1, bins, 1);
		bins[0] = 4;
		BinkSetMixBins(m_BinkHandle, 2, bins, 1);
		bins[0] = 5;
		BinkSetMixBins(m_BinkHandle, 3, bins, 1);
		bins[0] = 3;
		BinkSetMixBins(m_BinkHandle, 4, bins, 1);
		bins[0] = 2;
		BinkSetMixBins(m_BinkHandle, 5, bins, 1);
	}
#else
	ASSERTMSG(m_BinkHandle != NULL, "Unable to open movie!");
#endif
























































#ifdef _XBOX
	// Xbox decodes directly into the two registered texture sets.
	BinkGetFrameBuffersInfo(m_BinkHandle, &m_BinkBuffers);

	ASSERT(m_BinkBuffers.TotalFrames == 2);



	AllocateTexturesForBink();



	BinkRegisterFrameBuffers(m_BinkHandle, &m_BinkBuffers);


	BinkControlBackgroundIO(m_BinkHandle, BINKBGIORESUME);
#else

	if (0) {}


	BinkGetFrameBuffersInfo(m_BinkHandle, &m_BinkBuffers);
	ASSERT(m_BinkBuffers.TotalFrames == 2);
	AllocateTexturesForBink();
	BinkRegisterFrameBuffers(m_BinkHandle, &m_BinkBuffers);
	BinkControlBackgroundIO(m_BinkHandle, BINKBGIOSUSPEND);
#endif
	m_Status |= RND_PLATFORMMOVIE_STATUS_OPEN;
	m_Status &= ~RND_PLATFORMMOVIE_STATUS_CLOSED;
	m_Status |= RND_PLATFORMMOVIE_STATUS_FRAME_READY;
	m_Status &= ~RND_PLATFORMMOVIE_STATUS_DONE;
}
void TRndMoviePlayerPlatformSpecificData::OpenPreview(const char* pFilename, unsigned int& width, unsigned int& height, unsigned int& numFrames, float& frameRate, bool bOpenFromMemoryFile) // FUNCTION: SHH 0x11175b40 // FUNCTION: SHH360 0x829933a8
{
	BinkSetSoundTrack(0, NULL);
	enum { RND_BINK_PREVIEW_FLAGS = 0x08204400 };
	const unsigned int flags = RND_BINK_PREVIEW_FLAGS;
	BINK* binkHandle;
	if (bOpenFromMemoryFile)
		binkHandle = BinkOpen(pFilename, flags | BINKFROMMEMORY);
	else
		binkHandle = BinkOpen(pFilename, flags);



#ifdef _XBOX
	ASSERTMSG(binkHandle != NULL, "Bink was unable to load movie! Make sure the movie you're trying to load exists on disk!");
#else






























	ASSERTMSG(binkHandle != NULL, "Bink was unable to load movie! Make sure the movie you're trying to load exists on disk!");
	if (binkHandle)
#endif
	{
		width = binkHandle->Width;
		height = binkHandle->Height;
		numFrames = binkHandle->Frames;
		frameRate = static_cast<float>(binkHandle->FrameRate / binkHandle->FrameRateDiv);
		BinkClose(binkHandle);
	}





}



unsigned int TRndMoviePlayerPlatformSpecificData::GetFinishedFrameID() // FUNCTION: SHH 0x11175c70 // FUNCTION: SHH360 0x829934a0
{
	return m_BinkBuffers.FrameNum;
}



void TRndMoviePlayerPlatformSpecificData::Play() // FUNCTION: SHH 0x11175c90 // FUNCTION: SHH360 0x829934a8
{
	if (!(m_Status & RND_PLATFORMMOVIE_STATUS_PLAYING))
		BinkPause(m_BinkHandle, 0);

	m_Status |= RND_PLATFORMMOVIE_STATUS_PLAYING;
	m_Status &= ~RND_PLATFORMMOVIE_STATUS_PAUSED;


}



void TRndMoviePlayerPlatformSpecificData::Pause() // FUNCTION: SHH 0x11175cf0 // FUNCTION: SHH360 0x82993500
{
	if (!(m_Status & RND_PLATFORMMOVIE_STATUS_PAUSED))
		BinkPause(m_BinkHandle, 1);

	m_Status |= RND_PLATFORMMOVIE_STATUS_PAUSED;
	m_Status &= ~RND_PLATFORMMOVIE_STATUS_PLAYING;


}



void TRndMoviePlayerPlatformSpecificData::Seek(unsigned int frameNum) // FUNCTION: SHH 0x11175d50 // FUNCTION: SHH360 0x82993558
{
	BinkGoto(m_BinkHandle, frameNum + 1, 0);

	m_Status &= ~RND_PLATFORMMOVIE_STATUS_DONE;




}

void TRndMoviePlayerPlatformSpecificData::SetVolume(unsigned int track, float volume) // FUNCTION: SHH 0x11175d90 // STUB: SHH360 0x829935a0 // Xbox and PC embed different assertion or timer lines.
{


















	ASSERT(track <= RND_BINKSOUNDTRACK_NUMTRACKS);



	const unsigned int fullVolume = 32768;
	unsigned int scaledVolume = static_cast<unsigned int>(volume * fullVolume);
	BinkSetVolume(m_BinkHandle, track, scaledVolume);
}


void TRndMoviePlayerPlatformSpecificData::Close() // FUNCTION: SHH 0x11175e10 // FUNCTION: SHH360 0x82994a78
{

	PrintUsageInformation();
	if (m_BinkHandle)
	{
		BinkClose(m_BinkHandle);
		m_BinkHandle = NULL;
	}

	for (unsigned int i = 0; i < 2; ++i)
	{
		for (unsigned int j = 0; j < 4; ++j)
		{
			if (m_PtrMovieFrame[i][j])
			{
				delete m_PtrMovieFrame[i][j];
				m_PtrMovieFrame[i][j] = NULL;
			}
		}
	}
#ifndef _XBOX
	for (unsigned int i = 0; i < 4; ++i)
	{
		if (m_pDecodeTextures[i])
		{
			delete m_pDecodeTextures[i];
			m_pDecodeTextures[i] = NULL;
		}
	}
#endif
	m_Status = 0;
	m_Status |= RND_PLATFORMMOVIE_STATUS_CLOSED;
	m_Status &= ~RND_PLATFORMMOVIE_STATUS_OPEN;
	m_Status |= RND_PLATFORMMOVIE_STATUS_DONE;













}
void TRndMoviePlayerPlatformSpecificData::DecodeNextFrame() // FUNCTION: SHH 0x11175fb0 // STUB: SHH360 0x82993628 // Xbox and PC embed different assertion or timer lines.
{







	RND_PUSH_TIMER("MovieDecodeNextFrame");

	if (m_BinkHandle->FrameNum == m_BinkHandle->Frames)
	{
		m_Status |= RND_PLATFORMMOVIE_STATUS_DONE;
		m_Status &= ~RND_PLATFORMMOVIE_STATUS_PLAYING;
		m_Status &= ~RND_PLATFORMMOVIE_STATUS_PAUSED;
	}
	else if (!(m_Status & RND_PLATFORMMOVIE_STATUS_DONE))
	{
		if (!BinkWait(m_BinkHandle))
			m_Status |= RND_PLATFORMMOVIE_STATUS_FRAME_READY;

		if (m_Status & RND_PLATFORMMOVIE_STATUS_FRAME_READY)
		{
#ifndef _XBOX
			LockTexturesForBink();
#endif
			BinkDoFrame(m_BinkHandle);
			while (BinkShouldSkip(m_BinkHandle))
			{
				if (m_BinkHandle->FrameNum != m_BinkHandle->Frames)
				{
					BinkNextFrame(m_BinkHandle);
					BinkDoFrame(m_BinkHandle);
				}
				else
					break;
			}
#ifdef _XBOX
			FlushCacheForGPU();
#else
			UnlockTexturesForBink();
			CopyDecompressedFrameToRenderableFrame();
#endif
			if (m_BinkHandle->FrameNum != m_BinkHandle->Frames)
				BinkNextFrame(m_BinkHandle);
			m_Status &= ~RND_PLATFORMMOVIE_STATUS_FRAME_READY;
			m_Status |= RND_PLATFORMMOVIE_STATUS_FRAME_DECODED;
		}
	}




























	RND_POP_TIMER();
}






void TRndMoviePlayerPlatformSpecificData::PrintUsageInformation() // FUNCTION: SHH 0x11176140 // FUNCTION: SHH360 0x82993750
{
	BINKSUMMARY summary;
	BinkGetSummary(m_BinkHandle, &summary);

	Log("Bink playback summary:");
	Log(TErrorString("Width:\t%u", summary.Width));
	Log(TErrorString("Height:\t%u", summary.Height));
	Log(TErrorString("TotalTime:\t%u", summary.TotalTime));
	Log(TErrorString("FileFrameRate:\t%u", summary.FileFrameRate));
	Log(TErrorString("FrameRate:\t%u", summary.FrameRate));
	Log(TErrorString("FrameRateDiv:\t%u", summary.FrameRateDiv));
	Log(TErrorString("TotalOpenTime:\t%u", summary.TotalOpenTime));
	Log(TErrorString("TotalFrames:\t%u", summary.TotalFrames));
	Log(TErrorString("TotalPlayedFrames:\t%u", summary.TotalPlayedFrames));
	Log(TErrorString("SkippedFrames:\t%u", summary.SkippedFrames));
	Log(TErrorString("SkippedBlits:\t%u", summary.SkippedBlits));
	Log(TErrorString("SoundSkips:\t%u", summary.SoundSkips));
	Log(TErrorString("TotalBlitTime:\t%u", summary.TotalBlitTime));
	Log(TErrorString("TotalReadTime:\t%u", summary.TotalReadTime));
	Log(TErrorString("TotalVideoDecompTime:\t%u", summary.TotalVideoDecompTime));
	Log(TErrorString("TotalIdleReadTime:\t%u", summary.TotalIdleReadTime));
	Log(TErrorString("TotalBackReadTime:\t%u", summary.TotalBackReadTime));
	Log(TErrorString("TotalReadSpeed:\t%u", summary.TotalReadSpeed));
	Log(TErrorString("SlowestFrameTime:\t%u", summary.SlowestFrameTime));
	Log(TErrorString("Slowest2FrameTime:\t%u", summary.Slowest2FrameTime));
	Log(TErrorString("SlowestFrameNum:\t%u", summary.SlowestFrameNum));
	Log(TErrorString("Slowest2FrameNum:\t%u", summary.Slowest2FrameNum));
	Log(TErrorString("AverageDataRate:\t%u", summary.AverageDataRate));
	Log(TErrorString("AverageFrameSize:\t%u", summary.AverageFrameSize));
	Log(TErrorString("HighestMemAmount:\t%u", summary.HighestMemAmount));
	Log(TErrorString("TotalIOMemory:\t%u", summary.TotalIOMemory));
	Log(TErrorString("HighestIOUsed:\t%u", summary.HighestIOUsed));
	Log(TErrorString("Highest1SecRate:\t%u", summary.Highest1SecRate));
	Log(TErrorString("Highest1SecFrame:\t%u", summary.Highest1SecFrame));
	Log("");


}



unsigned int TRndMoviePlayerPlatformSpecificData::GetWidth() const // FUNCTION: SHH 0x11176b80 // FUNCTION: SHH360 0x829940c8
{
	return m_BinkHandle->Width;
}



unsigned int TRndMoviePlayerPlatformSpecificData::GetHeight() const // FUNCTION: SHH 0x11176ba0 // FUNCTION: SHH360 0x829940d8
{
	return m_BinkHandle->Height;
}



unsigned int TRndMoviePlayerPlatformSpecificData::GetNumFrames() const // FUNCTION: SHH 0x11176bc0 // FUNCTION: SHH360 0x829940e8
{
	return m_BinkHandle->Frames;
}



float TRndMoviePlayerPlatformSpecificData::GetFrameRate() const // FUNCTION: SHH 0x11176be0 // FUNCTION: SHH360 0x829940f8
{
	return static_cast<float>(m_BinkHandle->FrameRate / m_BinkHandle->FrameRateDiv);
}



unsigned int TRndMoviePlayerPlatformSpecificData::GetCurrentFrameNumber() const // FUNCTION: SHH 0x11176c10 // FUNCTION: SHH360 0x82994128
{
	return m_BinkHandle->FrameNum;
}







void TRndMoviePlayer::DecodeNextFrame() // FUNCTION: SHH 0x11176c30 // FUNCTION: SHH360 0x82996f80
{
#ifndef _XBOX
	if (m_pPlatformSpecficDataList)
#endif
	{
		for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator it = m_pPlatformSpecficDataList->begin();
		     it != m_pPlatformSpecficDataList->end(); ++it)
		{
			TRndMoviePlayerPlatformSpecificData* pData = *it;
			if (pData->m_Status & RND_PLATFORMMOVIE_STATUS_PLAYING)
				pData->DecodeNextFrame();
		}
	}

}


static void GetMovieFilePath(const char* pMovieFilename, TString& outPath) // FUNCTION: SHH 0x11177690 static GetMovieFilePath // FUNCTION: SHH360 0x82994b00 static GetMovieFilePath
{
	TFileName absoluteFileName;
	IStandard->base.pIF->Res()->QueryPath(pMovieFilename, RESOURCETYPE_BINK_MOVIE, absoluteFileName);















	outPath = absoluteFileName.GetFullFilePath();


}



void TRndMoviePlayer::SynchronizeAndUpdateMovies() // FUNCTION: SHH 0x11176cb0 // STUB: SHH360 0x82997450 // Xbox and PC embed different assertion or timer lines.
{	RND_PUSH_TIMER("SynchronizeAndUpdateMovies");









	for (TSList<TRndMoviePlayer*>::iterator iter = m_pMoviePlayerList->begin(); iter != m_pMoviePlayerList->end(); ++iter)
	{

		TRndMoviePlayer* pMoviePlayer = *iter;


		TRndMoviePlayerPlatformSpecificData* pPlatformSpecificData = pMoviePlayer->m_pPlatformSpecficData;
		ASSERT(pPlatformSpecificData != NULL);


		if (pMoviePlayer->m_playerCommand & RND_MOVIEPLAYER_COMMAND_OPEN)
		{

			ASSERT( ! ( pPlatformSpecificData->m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ) );

			if (pMoviePlayer->m_bOpenFromMemory)

				pPlatformSpecificData->Open((const char*)pMoviePlayer->m_pMemoryFile, pMoviePlayer->IsSoundEnabled(), true);

			else
			{


				TString moviePath;
				GetMovieFilePath(pMoviePlayer->m_movieFilename, moviePath);
				pPlatformSpecificData->Open(*moviePath, pMoviePlayer->IsSoundEnabled(), false);
			}



			pPlatformSpecificData->DecodeNextFrame();


			pMoviePlayer->m_movieWidth = pPlatformSpecificData->GetWidth();
			pMoviePlayer->m_movieHeight = pPlatformSpecificData->GetHeight();
			pMoviePlayer->m_movieNumFrames = pPlatformSpecificData->GetNumFrames();
			pMoviePlayer->m_movieFramerate = pPlatformSpecificData->GetFrameRate();
			pMoviePlayer->m_movieCurrentFrameNum = pPlatformSpecificData->GetCurrentFrameNumber();


			if (pMoviePlayer->m_pFinalCompositeTexture)
			{
				pMoviePlayer->m_pFinalCompositeTexture->Deallocate();
				delete pMoviePlayer->m_pFinalCompositeTexture;
			}


			if (!pMoviePlayer->m_bIsFullScreen)
			{

				pMoviePlayer->m_pFinalCompositeTexture = new TRndTexture;
				pMoviePlayer->m_pFinalCompositeTexture->Allocate("MOV_FRM", pMoviePlayer->m_movieWidth, pMoviePlayer->m_movieHeight, 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_INTEGER, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_COLORBUFFER | RND_TEXTUREUSAGE_DISABLETILING | RND_TEXTUREUSAGE_ALLOC_TEMPORARY, 1);
			}


			ASSERT( ! m_pPlatformSpecficDataList->Contains( pPlatformSpecificData ) );
			m_pPlatformSpecficDataList->PushBack(pPlatformSpecificData);


			pMoviePlayer->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_OPEN;
		}

		if (pMoviePlayer->m_playerCommand & RND_MOVIEPLAYER_COMMAND_CLOSE)
		{

			ASSERT( ( pPlatformSpecificData->m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ) );


			pPlatformSpecificData->Close();


			ASSERT( m_pPlatformSpecficDataList->Contains( pPlatformSpecificData ) );
			m_pPlatformSpecficDataList->Remove(pPlatformSpecificData);


			if (pMoviePlayer->m_pFinalCompositeTexture)
			{
				pMoviePlayer->m_pFinalCompositeTexture->Deallocate();
				delete pMoviePlayer->m_pFinalCompositeTexture;
				pMoviePlayer->m_pFinalCompositeTexture = 0;
			}


			pMoviePlayer->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_CLOSE;
		}

		if (pMoviePlayer->m_playerCommand & RND_MOVIEPLAYER_COMMAND_PLAY)
		{

			ASSERT( ( pPlatformSpecificData->m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ) );


			ASSERT( m_pPlatformSpecficDataList->Contains( pPlatformSpecificData ) );


			pPlatformSpecificData->Play();


			if (pPlatformSpecificData->m_Status & RND_PLATFORMMOVIE_STATUS_DONE)
			{

				if (pMoviePlayer->m_bLoop)
				{
					pPlatformSpecificData->Seek(0);
					pPlatformSpecificData->Play();
				}
				else
				{

					pMoviePlayer->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_PLAY;
				}
			}


			pMoviePlayer->m_movieCurrentFrameNum = pPlatformSpecificData->GetCurrentFrameNumber();
		}

		if (pMoviePlayer->m_playerCommand & RND_MOVIEPLAYER_COMMAND_PAUSE)
		{

			ASSERT( ( pPlatformSpecificData->m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ) );


			ASSERT( m_pPlatformSpecficDataList->Contains( pPlatformSpecificData ) );


			if (pPlatformSpecificData->m_Status & RND_PLATFORMMOVIE_STATUS_DONE)
			{

				pMoviePlayer->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_PAUSE;
			}
			else
			{

				pPlatformSpecificData->Pause();
			}
		}


		if (pMoviePlayer->m_playerCommand & RND_MOVIEPLAYER_COMMAND_SEEK)
		{

			ASSERT( ( pPlatformSpecificData->m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ) );


			ASSERT( m_pPlatformSpecficDataList->Contains( pPlatformSpecificData ) );


			pPlatformSpecificData->Seek(pMoviePlayer->m_seekToFrameNumber);


			pMoviePlayer->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_SEEK;
		}


		if (pMoviePlayer->m_playerCommand & RND_MOVIEPLAYER_COMMAND_SETVOLUME)
		{

			ASSERT( ( pPlatformSpecificData->m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ) );
			for (unsigned int i = 0; i < 6; i++)
				pPlatformSpecificData->SetVolume(i, pMoviePlayer->m_currentVolume);
			pMoviePlayer->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_SETVOLUME;
		}
	}
	for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator iter = m_pPlatformSpecficDataList->begin(); iter != m_pPlatformSpecficDataList->end(); ++iter)
	{
		TRndMoviePlayerPlatformSpecificData* pPlatformSpecificData = *iter;
		TRndMoviePlayer* pParentMoviePlayer = pPlatformSpecificData->m_pParent;
#ifdef _XBOX
		unsigned int frameID = pPlatformSpecificData->GetFinishedFrameID();
		for (unsigned int i = 0; i < 4; i++)
			pParentMoviePlayer->m_currentFrame.RenderedFrame[i] = pPlatformSpecificData->m_PtrMovieFrame[frameID][i];
#else
		for (unsigned int i = 0; i < 4; i++)
			pParentMoviePlayer->m_currentFrame.RenderedFrame[i] = pPlatformSpecificData->m_pDecodeTextures[i];
#endif
	}
	for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator iter = m_pPlatformSpecficDataList->begin(); iter != m_pPlatformSpecficDataList->end(); ++iter)
	{
		TRndMoviePlayerPlatformSpecificData* pPlatformSpecificData = *iter;
		TRndMoviePlayer* pParentMoviePlayer = pPlatformSpecificData->m_pParent;
		if (pPlatformSpecificData->m_Status & RND_PLATFORMMOVIE_STATUS_FRAME_DECODED)
		{
			pParentMoviePlayer->m_playerCommand |= RND_MOVIEPLAYER_COMMAND_COMPOSITE;
			pPlatformSpecificData->m_Status &= ~RND_PLATFORMMOVIE_STATUS_FRAME_DECODED;
		}
	}
#ifdef _XBOX
	RND_POP_TIMER();
}

void TRndMoviePlayer::RenderFinalCompositeFrame(TRndMoviePlayerTextureFrame& componentFrames, TRndTexture* pOutputCompositeFrame, bool bHasAlpha) // FUNCTION: SHH360 0x82994b80
{
	TRndCameraState::PushCurrent(NULL);
	TRndCameraState::BeginContext(0, false);
	for (unsigned int i = 0; i < 4; ++i)
	{
		TRndDriver::SetTexture(i, componentFrames.RenderedFrame[i]);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(i, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetSamplerState(i, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(i, RND_SMP_MINFILTER, D3DTEXF_POINT);
	}
	pOutputCompositeFrame->SetDiscardFlag();
	TRndCameraState::SetRenderTarget(pOutputCompositeFrame, true);
	TRndDriver::BlendEnable_Set(false);
	TRndDriver::AlphaTestEnable_Set(false);
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);
	if (!bHasAlpha)
		TRndDriver::SetPixelShader(m_pPxlShader_RenderCompositeMovieFrameNoAlpha);
	else
		TRndDriver::SetPixelShader(m_pPxlShader_RenderCompositeMovieFrame);
	DrawMovieQuad();
	TRndCameraState::SetRenderTarget(NULL, true);
	TRndCameraState::PopCurrent();
}
#else


	RND_POP_TIMER();
}
#endif
#ifdef _XBOX
void TRndMoviePlayer::RenderAllCompositeFrames() // FUNCTION: SHH360 0x82996fe0
{


	RND_PUSH_TIMER("RenderAllCompositeFrames");
	for (TSList<TRndMoviePlayer*>::iterator it = m_pMoviePlayerList->begin(); it != m_pMoviePlayerList->end(); ++it)
	{
		TRndMoviePlayer* pMovie = *it;
		if (!pMovie->m_bIsFullScreen && (pMovie->m_playerCommand & RND_MOVIEPLAYER_COMMAND_COMPOSITE))
		{
			pMovie->RenderFinalCompositeFrame(pMovie->m_currentFrame, pMovie->m_pFinalCompositeTexture, pMovie->m_pPlatformSpecficData->m_bHasAlpha);
			pMovie->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_COMPOSITE;
		}
	}











	RND_POP_TIMER();
}




void TRndMoviePlayer::RenderIntoBackBuffer() // FUNCTION: SHH360 0x82995c68
{
	ASSERT(m_bIsFullScreen == TRUE);

	RND_PUSH_TIMER("RenderIntoBackBuffer");
#else
void TRndMoviePlayer::RenderFinalCompositeFrame(TRndMoviePlayerTextureFrame& componentFrames, TRndTexture* pOutputCompositeFrame, bool bHasAlpha) // FUNCTION: SHH 0x11177710
{
	float tintBrightnessContrastAlphaAmounts[4], tintColor[4];
	TRndCameraState::PushCurrent(NULL);
	TRndCameraState::BeginContext(0, false);
	for (unsigned int i = 0; i < 4; ++i)
	{
		TRndDriver::SetTexture(i, componentFrames.RenderedFrame[i]);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(i, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetSamplerState(i, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(i, RND_SMP_MINFILTER, D3DTEXF_POINT);
	}
	pOutputCompositeFrame->SetDiscardFlag();
	TRndCameraState::SetRenderTarget(pOutputCompositeFrame, true);
	TRndDriver::BlendEnable_Set(false);
	TRndDriver::AlphaTestEnable_Set(false);
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);
	if (!bHasAlpha)
		TRndDriver::SetPixelShader(m_pPxlShader_RenderCompositeMovieFrameNoAlpha);
	else
		TRndDriver::SetPixelShader(m_pPxlShader_RenderCompositeMovieFrame);
	tintBrightnessContrastAlphaAmounts[0] = m_tintAmount;
	tintBrightnessContrastAlphaAmounts[1] = m_brightness;
	tintBrightnessContrastAlphaAmounts[2] = m_contrast;
	tintBrightnessContrastAlphaAmounts[3] = m_alpha;
	TRndDriver::SetPixelShaderConstant(PS_MOVIE_ADJUSTMENTS, tintBrightnessContrastAlphaAmounts, 0, 1, 1);
	tintColor[0] = m_tintColor.r;
	tintColor[1] = m_tintColor.g;
	tintColor[2] = m_tintColor.b;
	tintColor[3] = 1.0f;
	TRndDriver::SetPixelShaderConstant(PS_MOVIE_TINT, tintColor, 0, 1, 1);
	TRndDriver::DepthTest_Set(false, false);
	TRndDriver::ColorWrite_Set(0, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);
	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	TRndCameraState::EndContext();
	TRndCameraState::SetRenderTarget(NULL, true);
	TRndCameraState::PopCurrent();
}
void TRndMoviePlayer::RenderAllCompositeFrames() // FUNCTION: SHH 0x111779b0
{
	RND_PUSH_TIMER("RenderAllCompositeFrames");
	for (TSList<TRndMoviePlayer*>::iterator it = m_pMoviePlayerList->begin(); it != m_pMoviePlayerList->end(); ++it)
	{
		TRndMoviePlayer* pMovie = *it;
		if (!pMovie->m_bIsFullScreen && (pMovie->m_playerCommand & RND_MOVIEPLAYER_COMMAND_COMPOSITE))
		{
			pMovie->RenderFinalCompositeFrame(pMovie->m_currentFrame, pMovie->m_pFinalCompositeTexture, pMovie->m_pPlatformSpecficData->m_bHasAlpha);
			pMovie->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_COMPOSITE;
		}
	}











	RND_POP_TIMER();


}


void TRndMoviePlayer::RenderIntoBackBuffer() // FUNCTION: SHH 0x11177a90
{
	ASSERT(m_bIsFullScreen == TRUE);

	RND_PUSH_TIMER("RenderIntoBackBuffer");
#endif
#ifdef _XBOX
	TRndTexture* pBackBufferRenderTarget = TRndDisplayManager::GetBackBufferRenderTarget();
	TRndCameraState::PushCurrent(NULL);
	TRndCameraState::BeginContext(0, false);
	TRndCameraState::SetRenderTarget(pBackBufferRenderTarget, true);

	DrawBackBufferQuad();
	TRndCameraState::PopCurrent();
	m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_COMPOSITE;
	RND_POP_TIMER();
#else
	float tintBrightnessContrastAlphaAmounts[4];
	float tintColor[4];




	TRndTexture* pBackBufferRenderTarget = TRndDisplayManager::GetBackBufferRenderTarget();
	TRndCameraState::PushCurrent(NULL);
	TRndCameraState::BeginContext(0, false);

	TRndCameraState::SetRenderTarget(pBackBufferRenderTarget, true);


	for (unsigned int i = 0; i < 4; ++i)
	{
		TRndDriver::SetTexture(i, m_currentFrame.RenderedFrame[i]);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(i, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetSamplerState(i, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(i, RND_SMP_MINFILTER, D3DTEXF_POINT);
	}

	if (m_enableAlphaBlend)
	{
		TRndDriver::BlendEnable_Set(true);
		TRndDriver::BlendFunc_Set(D3DBLEND_SRCALPHA, D3DBLENDOP_ADD, D3DBLEND_INVSRCALPHA,
			D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO);
	}
	else
	{
		TRndDriver::BlendEnable_Set(false);
		TRndDriver::AlphaTestEnable_Set(false);
	}
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);

	if (!m_pPlatformSpecficData->m_bHasAlpha)
		TRndDriver::SetPixelShader(m_pPxlShader_RenderCompositeMovieFrameNoAlpha);
	else
		TRndDriver::SetPixelShader(m_pPxlShader_RenderCompositeMovieFrame);


	tintBrightnessContrastAlphaAmounts[0] = m_tintAmount;
	tintBrightnessContrastAlphaAmounts[1] = m_brightness;
	tintBrightnessContrastAlphaAmounts[2] = m_contrast;
	tintBrightnessContrastAlphaAmounts[3] = m_alpha;
	TRndDriver::SetPixelShaderConstant(PS_MOVIE_ADJUSTMENTS, tintBrightnessContrastAlphaAmounts, 0, 1, 1);


	tintColor[0] = m_tintColor.r;
	tintColor[1] = m_tintColor.g;
	tintColor[2] = m_tintColor.b;
	tintColor[3] = 1.0f;
	TRndDriver::SetPixelShaderConstant(PS_MOVIE_TINT, tintColor, 0, 1, 1);

	TRndDriver::DepthTest_Set(false, false);
	TRndDriver::ColorWrite_Set(0, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN |
		D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);
	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();
	m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_COMPOSITE;











	RND_POP_TIMER();
#endif
}






static inline unsigned int BinkPercentageFull(BINK* bink) // FUNCTION: SHH360 0x82994138 static BinkPercentageFull
{
	BINKREALTIME rt;
	BinkGetRealtime(bink, &rt, 0);
	if (rt.ReadBufferSize == 0)
		return 100;
	else
		return rt.ReadBufferUsed * 100 / rt.ReadBufferSize;
}

unsigned int TRndMoviePlayer::GetLowestFilledIOBufferPercentage() // FUNCTION: SHH 0x11177e00 // FUNCTION: SHH360 0x82997080
{
	unsigned int lowest = 100;
	for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator it = m_pPlatformSpecficDataList->begin();
	     it != m_pPlatformSpecficDataList->end(); ++it)
	{
		TRndMoviePlayerPlatformSpecificData* pData = *it;
		unsigned int percent = BinkPercentageFull(pData->m_BinkHandle);
		if (percent < lowest)
			lowest = percent;
	}
	return lowest;



}

void TRndMoviePlayer::SetSuspendAllMovieIO(bool bSuspend) // FUNCTION: SHH 0x11177ec0 // FUNCTION: SHH360 0x82997118
{
	unsigned int command = BINKBGIOSUSPEND;
	if (!bSuspend)
		command = BINKBGIORESUME;
#ifndef _XBOX
	m_bAllIOIsSuspended = bSuspend;
	if (m_pPlatformSpecficDataList)
#endif
	{
		for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator it = m_pPlatformSpecficDataList->begin();
		     it != m_pPlatformSpecficDataList->end(); ++it)
		{
			TRndMoviePlayerPlatformSpecificData* pData = *it;
			BinkControlBackgroundIO(pData->m_BinkHandle, command);
		}
	}
}
#ifdef _XBOX
static void* BinkMalloc(unsigned int num_bytes) // FUNCTION: SHH360 0x82994190 static BinkMalloc
{
	Mem_PushCategory("Bink", MEMORYGROUP_FIXED_OVERHEAD);
	void* ptr = __Mem_Allocate(num_bytes, 32, __FILE__, __LINE__);
	Mem_PopCategory("Bink");

	return ptr;
}
#endif


bool TRndMoviePlayer::AreThereActiveMoviesPlaying() // FUNCTION: SHH 0x11177f60 // FUNCTION: SHH360 0x82997188
{
	bool playing = false;
#ifndef _XBOX
	if (m_pPlatformSpecficDataList)
#endif
	{
		for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator it = m_pPlatformSpecficDataList->begin();
		     it != m_pPlatformSpecficDataList->end(); ++it)
		{
			TRndMoviePlayerPlatformSpecificData* pData = *it;
			if ((pData->m_Status & RND_PLATFORMMOVIE_STATUS_PLAYING) &&
			    !(pData->m_Status & RND_PLATFORMMOVIE_STATUS_DONE))
			{
				playing = true;
				break;
			}
		}
	}
	return playing;
}

TRndMoviePlayer::TRndMoviePlayer() // FUNCTION: SHH 0x11178000 // FUNCTION: SHH360 0x82996a50
{
	m_playerCommand = 0;
	m_movieFilename = NULL;
	m_seekToFrameNumber = 0;
	m_pFinalCompositeTexture = NULL;
	m_bLoop = false;
	m_movieWidth = 0;
	m_movieHeight = 0;
	m_movieNumFrames = 0;
	m_movieFramerate = 0.0f;
	m_movieCurrentFrameNum = 0;
	m_pPlatformSpecficData = NULL;
	m_bOpenFromMemory = false;
	m_pMemoryFile = NULL;
	m_currentVolume = 1.0f;
	bDoNotRemoveFromGlobalList = false;

	m_pMoviePlayerList->PushBack(this);
	m_pPlatformSpecficData = new TRndMoviePlayerPlatformSpecificData;
	m_pPlatformSpecficData->m_pParent = this;


}

TRndMoviePlayer::~TRndMoviePlayer() // FUNCTION: SHH 0x11178190 // STUB: SHH360 0x82997ba8 // Xbox and PC embed different assertion or timer lines.
{
	ASSERT(m_pPlatformSpecficDataList->Contains(m_pPlatformSpecficData));
	m_pPlatformSpecficDataList->Remove(m_pPlatformSpecficData);



	delete m_pPlatformSpecficData;

	if (!bDoNotRemoveFromGlobalList)
		m_pMoviePlayerList->Remove(this);

	if (m_pFinalCompositeTexture)
	{
		m_pTexturesToBeDeletedList->PushBack(m_pFinalCompositeTexture);
		m_pFinalCompositeTexture = NULL;
	}
	if (m_movieFilename)
	{
		delete[] m_movieFilename;
		m_movieFilename = NULL;
	}
}

#ifndef _XBOX

static void* __stdcall BinkMalloc(unsigned int num_bytes) // FUNCTION: SHH 0x11178430 static BinkMalloc
{
	Mem_PushCategory("Bink", MEMORYGROUP_FIXED_OVERHEAD);
	void* ptr = __Mem_Allocate(num_bytes, 32, __FILE__, __LINE__);
	Mem_PopCategory("Bink");
	return ptr;
}
#endif
static void __stdcall BinkFree(void* ptr) // FUNCTION: SHH 0x11178480 static BinkFree // FUNCTION: SHH360 0x82994200 static BinkFree
{
	Mem_Free(ptr);
}



void TRndMoviePlayer::Init() // FUNCTION: SHH 0x11178320 // FUNCTION: SHH360 0x82996b78
{
	m_pMoviePlayerList = new TSList<TRndMoviePlayer*>;
	m_pPlatformSpecficDataList = new TSList<TRndMoviePlayerPlatformSpecificData*>;
	m_pTexturesToBeDeletedList = new TSList<TRndTexture*>;
	LoadShaders();
	BinkSetMemory(BinkMalloc, BinkFree);





}
void TRndMoviePlayer::LoadShaders() // FUNCTION: SHH 0x111784a0 // FUNCTION: SHH360 0x82994208
{
	m_pPxlShader_RenderCompositeMovieFrame = TRndShaderLib::GetPShaderByName("Movie", "PS_RenderCompositeMovieFrame");
	m_pPxlShader_RenderCompositeMovieFrameNoAlpha = TRndShaderLib::GetPShaderByName("Movie", "PS_RenderMovieFrameNoAlpha");

}

void TRndMoviePlayer::UnloadShaders() // FUNCTION: SHH 0x111784e0 // FUNCTION: SHH360 0x82994268
{
	if (m_pPxlShader_RenderCompositeMovieFrame)
		TRndShaderLib::ReleasePShader(m_pPxlShader_RenderCompositeMovieFrame);
	if (m_pPxlShader_RenderCompositeMovieFrameNoAlpha)
		TRndShaderLib::ReleasePShader(m_pPxlShader_RenderCompositeMovieFrameNoAlpha);


}

void TRndMoviePlayer::Shutdown() // FUNCTION: SHH 0x11178520 // FUNCTION: SHH360 0x82997ca8
{
#ifndef _XBOX
	SetSuspendAllMovieIO(true);
#endif
	if (m_pMoviePlayerList)
	{
		for (TSList<TRndMoviePlayer*>::iterator it = m_pMoviePlayerList->begin(); it != m_pMoviePlayerList->end(); ++it)
		{
			TRndMoviePlayer* pMovie = *it;
			pMovie->bDoNotRemoveFromGlobalList = true;
			delete pMovie;
		}
		m_pMoviePlayerList->Clear();
		delete m_pMoviePlayerList;
		m_pMoviePlayerList = NULL;
	}
	if (m_pPlatformSpecficDataList)
	{
		for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator it = m_pPlatformSpecficDataList->begin();
		     it != m_pPlatformSpecficDataList->end(); ++it)
		{
			TRndMoviePlayerPlatformSpecificData* pData = *it;
			pData->Close();
			delete pData;
		}
		m_pPlatformSpecficDataList->Clear();
		delete m_pPlatformSpecficDataList;
		m_pPlatformSpecficDataList = NULL;
	}
	if (m_pTexturesToBeDeletedList)
	{
		DeleteDeferredTextures();
		m_pTexturesToBeDeletedList->Clear();
		delete m_pTexturesToBeDeletedList;
		m_pTexturesToBeDeletedList = NULL;
	}
	UnloadShaders();


}


void TRndMoviePlayer::OnMapLoad() // FUNCTION: SHH 0x111788e0 // FUNCTION: SHH360 0x829942b0
{
#ifdef _XBOX
	TSoundAPI::GetSingleton()->InitializeLowLevelAudio();
#endif
}
void TRndMoviePlayer::OnMapUnload() // FUNCTION: SHH 0x111788f0 // FUNCTION: SHH360 0x82997e10
{
	DeleteDeferredTextures();
#ifdef _XBOX
	TSoundAPI::GetSingleton()->ShutdownLowLevelAudio();
#endif
}
void TRndMoviePlayer::BinkDummyOpen() // FUNCTION: SHH 0x111787d0
{
	TString path;
	GetMovieFilePath("Start_Loop", path);
	BinkSetSoundTrack(0, NULL);
	const unsigned int flags = 0x4400;
	BINK* binkHandle = BinkOpen(*path, flags);
	ASSERTMSG(binkHandle != NULL, "Bink was unable to load movie! Make sure the movie you're trying to load exists on disk!");
	BinkClose(binkHandle);
}
void TRndMoviePlayer::DeleteDeferredTextures() // FUNCTION: SHH 0x11178900 // FUNCTION: SHH360 0x82997318
{
	for (TSList<TRndTexture*>::iterator it = m_pTexturesToBeDeletedList->begin();
	     it != m_pTexturesToBeDeletedList->end(); ++it)
	{
		TRndTexture* pTexture = *it;
		pTexture->Deallocate();
		delete pTexture;
	}
	m_pTexturesToBeDeletedList->Clear();
}

void TRndMoviePlayer::SetFilenameToOpen(const char* pFilename) // FUNCTION: SHH 0x111789a0 // FUNCTION: SHH360 0x829942d8
{
	m_bOpenFromMemory = false;
	if (m_movieFilename)
		delete[] m_movieFilename;

	const unsigned int length = StrLen(pFilename) + 1;
	m_movieFilename = new char[length];
	StrCpy(m_movieFilename, pFilename);





}

void TRndMoviePlayer::SetMemoryFileToOpen(const void* pMemoryFile) // FUNCTION: SHH 0x11178a20 // FUNCTION: SHH360 0x82994350
{
	m_bOpenFromMemory = true;
	m_pMemoryFile = pMemoryFile;

}


void TRndMoviePlayer::Open() // FUNCTION: SHH 0x11178a40 // FUNCTION: SHH360 0x82994360
{
	m_playerCommand |= RND_MOVIEPLAYER_COMMAND_OPEN;
}



void TRndMoviePlayer::OpenPreview() // FUNCTION: SHH 0x11178a60 // FUNCTION: SHH360 0x82996ca8
{
	if (m_bOpenFromMemory)
	{
		TRndMoviePlayerPlatformSpecificData::OpenPreview(static_cast<const char*>(m_pMemoryFile),
			m_movieWidth, m_movieHeight, m_movieNumFrames, m_movieFramerate, true);
	}
	else
	{
		TString path;
		GetMovieFilePath(m_movieFilename, path);
		TRndMoviePlayerPlatformSpecificData::OpenPreview(*path, m_movieWidth, m_movieHeight,
			m_movieNumFrames, m_movieFramerate, false);
	}
}

void TRndMoviePlayer::Close() // FUNCTION: SHH 0x11178b30 // FUNCTION: SHH360 0x82994370
{
	m_playerCommand |= RND_MOVIEPLAYER_COMMAND_CLOSE;
}



void TRndMoviePlayer::Play() // FUNCTION: SHH 0x11178b50 // FUNCTION: SHH360 0x82994380
{
	m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_PAUSE;
	m_playerCommand |= RND_MOVIEPLAYER_COMMAND_PLAY;
}



void TRndMoviePlayer::Pause() // FUNCTION: SHH 0x11178b80 // FUNCTION: SHH360 0x82994398
{
	m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_PLAY;
	m_playerCommand |= RND_MOVIEPLAYER_COMMAND_PAUSE;
}



void TRndMoviePlayer::Seek(unsigned int frameNum) // FUNCTION: SHH 0x11178bb0 // STUB: SHH360 0x829943b0 // Xbox and PC embed different assertion or timer lines.
{




































	ASSERTMSG(frameNum < GetNumFrames(), "Requested seek frame number exceeds number of frames in the movie!");
	m_playerCommand |= RND_MOVIEPLAYER_COMMAND_SEEK;
	m_seekToFrameNumber = frameNum;

}


void TRndMoviePlayer::Seek(float time) // FUNCTION: SHH 0x11178c70 // FUNCTION: SHH360 0x82994440
{
	unsigned int frameNum = static_cast<unsigned int>(time * GetFrameRate());
	Seek(frameNum);
}



void TRndMoviePlayer::Loop(bool enable) // FUNCTION: SHH 0x11178cc0 // FUNCTION: SHH360 0x829944b0
{
	m_bLoop = enable;
}



bool TRndMoviePlayer::IsPlaying() // FUNCTION: SHH 0x11178ce0 // FUNCTION: SHH360 0x829944b8
{
	return (m_playerCommand & RND_MOVIEPLAYER_COMMAND_PLAY) != 0;
}



bool TRndMoviePlayer::IsPaused() // FUNCTION: SHH 0x11178d00 // FUNCTION: SHH360 0x829944c8
{
	if (m_pPlatformSpecficData)
		return (m_playerCommand & RND_MOVIEPLAYER_COMMAND_PAUSE) && !IsPlaybackDone();
	else
		return false;



}


bool TRndMoviePlayer::IsPlaybackDone() // FUNCTION: SHH 0x11178d50 // FUNCTION: SHH360 0x82994540
{
	return GetCurrentFrameNumber() == GetNumFrames();
}



void TRndMoviePlayer::SetVolumeAllTracks(float volume) // FUNCTION: SHH 0x11178d90 // FUNCTION: SHH360 0x829945a8
{
	m_playerCommand |= RND_MOVIEPLAYER_COMMAND_SETVOLUME;
	m_currentVolume = volume;
}



unsigned int TRndMoviePlayer::GetWidth() const // FUNCTION: SHH 0x11178dc0 // FUNCTION: SHH360 0x829945c0
{
	return m_movieWidth;
}



unsigned int TRndMoviePlayer::GetHeight() const // FUNCTION: SHH 0x11178de0 // FUNCTION: SHH360 0x829945c8
{
	return m_movieHeight;
}



unsigned int TRndMoviePlayer::GetNumFrames() const // FUNCTION: SHH 0x11178e00 // FUNCTION: SHH360 0x829945d0
{
	return m_movieNumFrames;
}



float TRndMoviePlayer::GetFrameRate() const // FUNCTION: SHH 0x11178e20 // FUNCTION: SHH360 0x829945d8
{
	return m_movieFramerate;
}



unsigned int TRndMoviePlayer::GetCurrentFrameNumber() const // FUNCTION: SHH 0x11178e40 // FUNCTION: SHH360 0x829945e0
{
	return m_movieCurrentFrameNum;
}



TRndTexture* TRndMoviePlayer::GetCurrentFrame() // FUNCTION: SHH 0x11178e60 // FUNCTION: SHH360 0x829945e8
{
	return m_pFinalCompositeTexture;
}

#ifdef _XBOX
__forceinline void TRndMoviePlayer::DrawBackBufferQuad()
{
	for (unsigned int i = 0; i < 4; ++i)
	{
		TRndDriver::SetTexture(i, m_currentFrame.RenderedFrame[i]);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(i, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetSamplerState(i, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(i, RND_SMP_MINFILTER, D3DTEXF_POINT);
	}

	if (m_enableAlphaBlend)
	{
		TRndDriver::BlendEnable_Set(true);
		TRndDriver::BlendFunc_Set(D3DBLEND_SRCALPHA, D3DBLENDOP_ADD, D3DBLEND_INVSRCALPHA,
			D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO);
	}
	else
	{
		TRndDriver::BlendEnable_Set(false);
		TRndDriver::AlphaTestEnable_Set(false);
	}
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);

	if (!m_pPlatformSpecficData->m_bHasAlpha)
		TRndDriver::SetPixelShader(m_pPxlShader_RenderCompositeMovieFrameNoAlpha);
	else
		TRndDriver::SetPixelShader(m_pPxlShader_RenderCompositeMovieFrame);
	DrawMovieQuad();
}

__forceinline void TRndMoviePlayer::DrawMovieQuad()
{
	float tintBrightnessContrastAlphaAmounts[4];
	float tintColor[4];
	tintBrightnessContrastAlphaAmounts[0] = m_tintAmount;
	tintBrightnessContrastAlphaAmounts[1] = m_brightness;
	tintBrightnessContrastAlphaAmounts[2] = m_contrast;
	tintBrightnessContrastAlphaAmounts[3] = m_alpha;
	TRndDriver::SetPixelShaderConstant(PS_MOVIE_ADJUSTMENTS, tintBrightnessContrastAlphaAmounts, 0, 1, 1);


	tintColor[0] = m_tintColor.r;
	tintColor[1] = m_tintColor.g;
	tintColor[2] = m_tintColor.b;
	tintColor[3] = 1.0f;
	TRndDriver::SetPixelShaderConstant(PS_MOVIE_TINT, tintColor, 0, 1, 1);

	TRndDriver::DepthTest_Set(false, false);
	TRndDriver::ColorWrite_Set(0, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN |
		D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);
	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	TRndCameraState::EndContext();
}
#endif



void TRndMoviePlayer::FreeGlobals() // FUNCTION: SHH 0x111788d0
{
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11179c20 ??_GTRndMoviePlayer@@UAEPAXI@Z // FUNCTION: SHH360 0x82997e38

// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x11179c60 ?Clear@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAEXXZ // FUNCTION: SHH360 0x829946d8
// FUNCTION: SHH 0x11179cd0 ?Remove@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAE?AUiterator@1@ABQAUTRndMoviePlayerPlatformSpecificData@@@Z // FUNCTION: SHH360 0x82997380
// FUNCTION: SHH 0x11179d50 ?PushBack@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAEXABQAUTRndMoviePlayerPlatformSpecificData@@@Z // FUNCTION: SHH360 0x82994740
// FUNCTION: SHH 0x11179de0 ?Clear@?$TSList@PAUTRndMoviePlayer@@@@QAEXXZ // FUNCTION: SHH360 0x829947c8
// FUNCTION: SHH 0x11179e50 ?Remove@?$TSList@PAUTRndMoviePlayer@@@@QAE?AUiterator@1@ABQAUTRndMoviePlayer@@@Z // FUNCTION: SHH360 0x829973e8
// FUNCTION: SHH 0x11179ed0 ?PushBack@?$TSList@PAUTRndMoviePlayer@@@@QAEXABQAUTRndMoviePlayer@@@Z // FUNCTION: SHH360 0x82994830
// FUNCTION: SHH 0x11179f60 ?Clear@?$TSList@PAUTRndTexture@@@@QAEXXZ // FUNCTION: SHH360 0x829948b8
// FUNCTION: SHH 0x11179fd0 ?PushBack@?$TSList@PAUTRndTexture@@@@QAEXABQAUTRndTexture@@@Z // FUNCTION: SHH360 0x82994920
// FUNCTION: SHH 0x1117a060 ?Remove@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAE?AUiterator@1@U21@@Z // FUNCTION: SHH360 0x82996e48
// FUNCTION: SHH 0x1117a170 ?Remove@?$TSList@PAUTRndMoviePlayer@@@@QAE?AUiterator@1@U21@@Z // FUNCTION: SHH360 0x82996ee0

template void TSList<TRndMoviePlayerPlatformSpecificData*>::PushBack(TRndMoviePlayerPlatformSpecificData* const&);

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x829930b8 ??0TRndMoviePlayerTextureFrame@@QAA@XZ
// FUNCTION: SHH360 0x829945f0 ??Diterator@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QBAPAUTRndMoviePlayerPlatformSpecificData@@XZ
// FUNCTION: SHH360 0x82994600 ??9iterator@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QBAHU01@@Z
// FUNCTION: SHH360 0x82994620 ??Diterator@?$TSList@PAUTRndMoviePlayer@@@@QBAPAUTRndMoviePlayer@@XZ
// FUNCTION: SHH360 0x82994630 ??9iterator@?$TSList@PAUTRndMoviePlayer@@@@QBAHU01@@Z
// FUNCTION: SHH360 0x82994650 ??Diterator@?$TSList@PAUTRndTexture@@@@QBAPAUTRndTexture@@XZ
// FUNCTION: SHH360 0x82994660 ??9iterator@?$TSList@PAUTRndTexture@@@@QBAHU01@@Z
// FUNCTION: SHH360 0x82994680 ??0iterator@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82994690 ??0iterator@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAA@PAU?$TNodeS_@PAUTRndMoviePlayerPlatformSpecificData@@@@@Z
// FUNCTION: SHH360 0x82994698 ??0iterator@?$TSList@PAUTRndMoviePlayer@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x829946a8 ??0iterator@?$TSList@PAUTRndMoviePlayer@@@@QAA@PAU?$TNodeS_@PAUTRndMoviePlayer@@@@@Z
// FUNCTION: SHH360 0x829946b0 ??0iterator@?$TSList@PAUTRndTexture@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x829946c0 ??0iterator@?$TSList@PAUTRndTexture@@@@QAA@PAU?$TNodeS_@PAUTRndTexture@@@@@Z
// FUNCTION: SHH360 0x829946c8 ??0?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAA@XZ
// FUNCTION: SHH360 0x829947b8 ??0?$TSList@PAUTRndMoviePlayer@@@@QAA@XZ
// FUNCTION: SHH360 0x829948a8 ??0?$TSList@PAUTRndTexture@@@@QAA@XZ
// FUNCTION: SHH360 0x82994998 ?GetNodeOf@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QBAPAU?$TNodeS_@PAUTRndMoviePlayerPlatformSpecificData@@@@ABQAUTRndMoviePlayerPlatformSpecificData@@@Z
// FUNCTION: SHH360 0x829949c8 ?GetNodeOf@?$TSList@PAUTRndMoviePlayer@@@@QBAPAU?$TNodeS_@PAUTRndMoviePlayer@@@@ABQAUTRndMoviePlayer@@@Z
// FUNCTION: SHH360 0x829949f8 ?GetNodeOfPrev@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QBAPAU?$TNodeS_@PAUTRndMoviePlayerPlatformSpecificData@@@@PAU2@@Z
// FUNCTION: SHH360 0x82994a38 ?GetNodeOfPrev@?$TSList@PAUTRndMoviePlayer@@@@QBAPAU?$TNodeS_@PAUTRndMoviePlayer@@@@PAU2@@Z
// FUNCTION: SHH360 0x82996d48 ?begin@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82996d58 ?end@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82996d68 ??Eiterator@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAA?AU01@XZ
// FUNCTION: SHH360 0x82996d80 ?begin@?$TSList@PAUTRndMoviePlayer@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82996d90 ?end@?$TSList@PAUTRndMoviePlayer@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82996da0 ??Eiterator@?$TSList@PAUTRndMoviePlayer@@@@QAA?AU01@XZ
// FUNCTION: SHH360 0x82996db8 ?begin@?$TSList@PAUTRndTexture@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82996dc8 ?end@?$TSList@PAUTRndTexture@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82996dd8 ??Eiterator@?$TSList@PAUTRndTexture@@@@QAA?AU01@XZ
// FUNCTION: SHH360 0x82996df0 ??1?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAA@XZ
// FUNCTION: SHH360 0x82996df8 ?Contains@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QBA_NABQAUTRndMoviePlayerPlatformSpecificData@@@Z
// FUNCTION: SHH360 0x82996e38 ??1?$TSList@PAUTRndMoviePlayer@@@@QAA@XZ
// FUNCTION: SHH360 0x82996e40 ??1?$TSList@PAUTRndTexture@@@@QAA@XZ
// FUNCTION: SHH360 0x829971d8 ??_GTRndMoviePlayerPlatformSpecificData@@QAAPAXI@Z
// FUNCTION: SHH360 0x82997228 ??_G?$TSList@PAUTRndMoviePlayer@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82997278 ??_G?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x829972c8 ??_G?$TSList@PAUTRndTexture@@@@QAAPAXI@Z

// FUNCTION: SHH360 0x82992d10 static D3DTag_SamplerMask
// FUNCTION: SHH360 0x82992d40 static D3DDevice_SetSamplerState_AddressU_Inline
// FUNCTION: SHH360 0x82993080 static D3DDevice_SetPixelShaderConstantF
