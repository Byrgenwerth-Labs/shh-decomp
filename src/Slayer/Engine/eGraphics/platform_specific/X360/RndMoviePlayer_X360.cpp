#ifdef _XBOX
#include "../../system/RndResourceManager.h"
#include "../../MoviePlayer/RndMoviePlayer.h"
#include "../../material/RndTexture.h"
#include "../../material/RndDynamicTexture.h"
#include "StdAssert.h"
#include "StdMemory.h"
#include <ppcintrinsics.h>

static inline void FlushPlaneForGPU(void* pBuffer, unsigned int size)
{
	unsigned char* p = static_cast<unsigned char*>(pBuffer);
	for (unsigned int offset = 0; offset < size; offset += 128, p += 128)
		__dcbst(0, p);
}


void TRndMoviePlayerPlatformSpecificData::AllocateTexturesForBink() // FUNCTION: SHH360 0x82992718
{
	unsigned int yaBufferWidth = m_BinkBuffers.YABufferWidth;
	unsigned int yaBufferHeight = m_BinkBuffers.YABufferHeight;
	unsigned int cRcBWidth = m_BinkBuffers.cRcBBufferWidth;
	unsigned int cRcBHeight = m_BinkBuffers.cRcBBufferHeight;



	for (unsigned int i = 0; i < 2; ++i)
	{

		ASSERT( m_BinkBuffers.Frames[ i ].YPlane.Allocate != FALSE );
		ASSERT( m_BinkBuffers.Frames[ i ].cRPlane.Allocate != FALSE );
		ASSERT( m_BinkBuffers.Frames[ i ].cBPlane.Allocate != FALSE );

		m_bHasAlpha = (m_BinkBuffers.Frames[i].APlane.Allocate == 1);



		m_PtrMovieFrame[i][0] = new TRndTexture;
		m_PtrMovieFrame[i][0]->Allocate("_YTex_", static_cast<unsigned short>(yaBufferWidth), static_cast<unsigned short>(yaBufferHeight), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_8BIT_INTEGER, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_READWRITE_MEMORY, 1);


		m_PtrMovieFrame[i][1] = new TRndTexture;
		m_PtrMovieFrame[i][1]->Allocate("_cRTex_", static_cast<unsigned short>(cRcBWidth), static_cast<unsigned short>(cRcBHeight), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_8BIT_INTEGER, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_READWRITE_MEMORY, 1);


		m_PtrMovieFrame[i][2] = new TRndTexture;
		m_PtrMovieFrame[i][2]->Allocate("_cBTex_", static_cast<unsigned short>(cRcBWidth), static_cast<unsigned short>(cRcBHeight), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_8BIT_INTEGER, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_READWRITE_MEMORY, 1);


		if (m_bHasAlpha)
		{
			m_PtrMovieFrame[i][3] = new TRndTexture;
			m_PtrMovieFrame[i][3]->Allocate("_alpTex_", static_cast<unsigned short>(yaBufferWidth), static_cast<unsigned short>(yaBufferHeight), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_8BIT_INTEGER, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_READWRITE_MEMORY, 1);
		}





		m_BinkBuffers.Frames[i].YPlane.Buffer = m_PtrMovieFrame[i][0]->m_platformSpecific.m_pDX9Handle[0]->GetAddress();



		m_BinkBuffers.Frames[i].cRPlane.Buffer = m_PtrMovieFrame[i][1]->m_platformSpecific.m_pDX9Handle[0]->GetAddress();



		m_BinkBuffers.Frames[i].cBPlane.Buffer = m_PtrMovieFrame[i][2]->m_platformSpecific.m_pDX9Handle[0]->GetAddress();



		if (m_bHasAlpha)
		{
			m_BinkBuffers.Frames[i].APlane.Buffer = m_PtrMovieFrame[i][3]->m_platformSpecific.m_pDX9Handle[0]->GetAddress();

		}




		D3DTexture* pTexture;
		D3DLOCKED_RECT sourceRect;

		pTexture = static_cast<D3DTexture*>(m_PtrMovieFrame[i][0]->m_platformSpecific.m_pDX9Handle[0]->GetResource());
		pTexture->LockRect(0, &sourceRect, 0, D3DLOCK_READONLY);
		m_BinkBuffers.Frames[i].YPlane.BufferPitch = sourceRect.Pitch;
		pTexture->UnlockRect(0);


		pTexture = static_cast<D3DTexture*>(m_PtrMovieFrame[i][1]->m_platformSpecific.m_pDX9Handle[0]->GetResource());
		pTexture->LockRect(0, &sourceRect, 0, D3DLOCK_READONLY);
		m_BinkBuffers.Frames[i].cRPlane.BufferPitch = sourceRect.Pitch;
		pTexture->UnlockRect(0);


		pTexture = static_cast<D3DTexture*>(m_PtrMovieFrame[i][2]->m_platformSpecific.m_pDX9Handle[0]->GetResource());
		pTexture->LockRect(0, &sourceRect, 0, D3DLOCK_READONLY);
		m_BinkBuffers.Frames[i].cBPlane.BufferPitch = sourceRect.Pitch;
		pTexture->UnlockRect(0);


		if (m_bHasAlpha)
		{
			pTexture = static_cast<D3DTexture*>(m_PtrMovieFrame[i][3]->m_platformSpecific.m_pDX9Handle[0]->GetResource());
			pTexture->LockRect(0, &sourceRect, 0, D3DLOCK_READONLY);
			m_BinkBuffers.Frames[i].APlane.BufferPitch = sourceRect.Pitch;
			pTexture->UnlockRect(0);
		}
	}


	unsigned int baseSize = 0, mipSize = 0;
	TRndResourceManager::GetTextureSize(yaBufferWidth, yaBufferHeight, 0, 1, D3DFMT_LIN_L8, RND_TEXTURETYPE_2D, baseSize, mipSize);
	m_textureSizes[0] = m_textureSizes[3] = baseSize + mipSize;

	TRndResourceManager::GetTextureSize(cRcBWidth, cRcBHeight, 0, 1, D3DFMT_LIN_L8, RND_TEXTURETYPE_2D, baseSize, mipSize);
	m_textureSizes[1] = m_textureSizes[2] = baseSize + mipSize;
}














void TRndMoviePlayerPlatformSpecificData::FlushCacheForGPU() // FUNCTION: SHH360 0x82992ba8
{


	unsigned int frameID = GetFinishedFrameID();
	FlushPlaneForGPU(m_BinkBuffers.Frames[frameID].YPlane.Buffer, m_textureSizes[0]);
	FlushPlaneForGPU(m_BinkBuffers.Frames[frameID].cRPlane.Buffer, m_textureSizes[1]);
	FlushPlaneForGPU(m_BinkBuffers.Frames[frameID].cBPlane.Buffer, m_textureSizes[2]);

	if (m_bHasAlpha)
	{
		FlushPlaneForGPU(m_BinkBuffers.Frames[frameID].APlane.Buffer, m_textureSizes[3]);
	}
}
#endif
