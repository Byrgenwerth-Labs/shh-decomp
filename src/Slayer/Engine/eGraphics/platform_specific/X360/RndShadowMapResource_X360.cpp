#ifdef _XBOX
#include "../../system/RndShadowMapResource.h"
#include "../../material/RndTexture.h"
#include "../../Scene/RndLight.h"
#include "StdMemory.h"
#include <xtl.h>
#include <xgraphics.h>
// GLOBAL: SHH360 0x835defe0
static TRndTexture* s_pSharedDepthBuffer = NULL;
// GLOBAL: SHH360 0x835defe4
static TRndTexture* s_pSunAtlasBuffer = NULL;
// GLOBAL: SHH360 0x835defe8
static TRndTexture* s_pRotatedNoiseKernel = NULL;
// GLOBAL: SHH360 0x835defec
static unsigned int s_refCounter = 0;
// GLOBAL: SHH360 0x835deff0
static TRndTexture* s_pSunAtlasBufferData[4] = {};
// GLOBAL: SHH360 0x835df000
static unsigned int s_sunAtlasBufferIndex = 0;
// GLOBAL: SHH360 0x835df004
static unsigned int s_totalAllocated = 0;
struct TRndAtlasData
{
	TVector4 m_atlasMap;
	TVector4 m_atlasClamp;
	TVector4 m_zOffsetScale;
};

// GLOBAL: SHH360 0x835df010
static TRndAtlasData s_atlasData[10];



#include "../../material/RndDynamicTexture.h"
#include <stdio.h>
// Allocate formats a name in a 32-byte stack buffer without a security cookie.
// flags-x360: /GS-







void TRndShadowMapResource::Create(unsigned int numTextures, unsigned short width, unsigned short height) // FUNCTION: SHH360 0x82992178
{
	bool bReinit = false;
	if (!m_texturePool.IsValid())
	{
		Mem_PushCategory("ShadowMapping", MEMORYGROUP_RENDERER_SYSTEM);
		m_texturePool.Init(numTextures * 2, 0);
		Mem_PopCategory("ShadowMapping");
	}
	else
	{
		bReinit = true;
	}

	if (m_width != width || m_height != height)
	{
		m_width = width;
		m_height = height;
		if (bReinit)
		{
			TRndShadowMap* pShadowMap = m_texturePool.GetHead();
			while (pShadowMap)
			{
				if (pShadowMap->m_texture)
					pShadowMap->m_texture->ReAllocate(m_width, m_height);
				pShadowMap = m_texturePool.GetNext(pShadowMap);
			}
		}
	}
}









void TRndShadowMapResource::Init(unsigned int numAtlasGrids, unsigned int maxWidth, unsigned int maxHeight) // FUNCTION: SHH360 0x82990fa8
{
	if (!s_refCounter)
	{
		s_totalAllocated = 0;

		if (!s_pSharedDepthBuffer)
		{
			s_pSharedDepthBuffer = new TRndTexture;
			s_pSharedDepthBuffer->Allocate("SMRT_D", 1024, 1024, 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_D24FS8, RND_TEXTUREUSAGE_DEPTHBUFFER | RND_TEXTUREUSAGE_ALLOC_PERSISTENT, 1);
			s_pSharedDepthBuffer->SetAutoFlush(false);
		}

		if (!s_pSunAtlasBuffer)
		{
			s_pSunAtlasBuffer = new TRndTexture;
			s_pSunAtlasBuffer->Allocate("Sun Atlas", numAtlasGrids, numAtlasGrids, 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_128BIT_FLOAT, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_NORELEASEONDEACTIVATE, 1);
		}


		struct TRndSplat
		{
			float m_atlasOffset;
			float m_clampOffset;
			float m_filterScale;
			float m_pad;

			TRndSplat(float val) // FUNCTION: SHH360 0x82990a78
			{
				m_pad = 0.0f;

				if (val == 0.0f)
					m_filterScale = 1.0f;
				else if (val < 5.0f)
					m_filterScale = 0.5f;
				else
					m_filterScale = 0.25f;

				float atlasIndex = (val + 1.0f) * 3.0f;
				m_atlasOffset = atlasIndex / 30.0f;
			}
		};











		static TRndSplat s_data[81] =
		{
			8.0f, 8.0f, 8.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f,
			8.0f, 8.0f, 8.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f,
			8.0f, 8.0f, 8.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f,
			8.0f, 8.0f, 8.0f, 4.0f, 1.0f, 1.0f, 6.0f, 6.0f, 6.0f,
			8.0f, 8.0f, 8.0f, 4.0f, 0.0f, 2.0f, 6.0f, 6.0f, 6.0f,
			8.0f, 8.0f, 8.0f, 3.0f, 3.0f, 2.0f, 6.0f, 6.0f, 6.0f,
			7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 6.0f, 6.0f, 6.0f,
			7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 6.0f, 6.0f, 6.0f,
			7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 6.0f, 6.0f, 6.0f
		};

		D3DTexture* pResource = static_cast<D3DTexture*>(s_pSunAtlasBuffer->GetPlatformSpecific().m_pDX9Handle[0]->GetResource());

		XGTEXTURE_DESC textureDesc;


		XGGetTextureDesc(pResource, 0, &textureDesc);

		unsigned int offset = XGGetMipLevelOffset(pResource, 0, 0);

		D3DLOCKED_RECT lock;
		pResource->LockRect(0, &lock, 0, 0);

		unsigned char* pData = static_cast<unsigned char*>(lock.pBits) + offset;


		XGTileTextureLevel(9, 9, 0, XGGetGpuFormat(textureDesc.Format), XGTILE_NONPACKED, pData, 0, s_data, 9 * sizeof(TRndSplat), 0);

		pResource->UnlockRect(0);


		for (int i = 0; i < 4; ++i)
		{
			if (!s_pSunAtlasBufferData[i])
			{
				s_pSunAtlasBufferData[i] = new TRndTexture;
				s_pSunAtlasBufferData[i]->Allocate("Sun Atlas Data", sizeof(s_atlasData) / sizeof(TVector4), 1, 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_128BIT_FLOAT, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_NORELEASEONDEACTIVATE, 1);
			}
		}



		if (!s_pRotatedNoiseKernel)
		{
			s_pRotatedNoiseKernel = new TRndTexture;
			s_pRotatedNoiseKernel->Allocate("Rotated Noise Kernel", 32, 32, 8, ST_TEXTUREDIMENSION_3D, RND_PIXELFORMAT_32BIT_INTEGER, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_NORELEASEONDEACTIVATE, 1);
		}

		{
			D3DVolumeTexture* pResource = static_cast<D3DVolumeTexture*>(s_pRotatedNoiseKernel->GetPlatformSpecific().m_pDX9Handle[0]->GetResource());

			XGTEXTURE_DESC textureDesc;


			XGGetTextureDesc(pResource, 0, &textureDesc);

			unsigned int offset = XGGetMipLevelOffset(pResource, 0, 0);

			D3DLOCKED_BOX lock;
			pResource->LockBox(0, &lock, 0, 0);

			ASSERT(lock.RowPitch == 32 * sizeof(Ulong));

			unsigned char* pData = static_cast<unsigned char*>(lock.pBits) + offset;


			Ulong* pKernel = new Ulong[32 * 32 * 8];


			for (unsigned int x = 0; x < 32; ++x)
			{
				for (unsigned int y = 0; y < 32; ++y)
				{
					TVector2 taps[4][4];
					for (unsigned int i = 0; i < 4; ++i)
					{
						for (unsigned int j = 0; j < 4; ++j)
						{







							taps[i][j].x = i + 0.5f;
							taps[i][j].y = j + 0.5f;
							taps[i][j].x *= 255.0f / 4.0f;
							taps[i][j].y *= 255.0f / 4.0f;

							if (taps[i][j].x < 0.0f)
								taps[i][j].x = 0.0f;
							if (taps[i][j].x > 255.0f)
								taps[i][j].x = 255.0f;

							if (taps[i][j].y < 0.0f)
								taps[i][j].y = 0.0f;
							if (taps[i][j].y > 255.0f)
								taps[i][j].y = 255.0f;
						}
					}







					// Build the inner taps from the four corners.
					taps[1][0] = taps[0][0] + TVector2(1, 0);
					taps[0][1] = taps[0][0] + TVector2(0, 1);
					taps[1][1] = taps[0][0] + TVector2(1, 1);
					taps[2][0] = taps[3][0] + TVector2(-1, 0);
					taps[2][1] = taps[3][0] + TVector2(-1, 1);
					taps[3][1] = taps[3][0] + TVector2(0, 1);
					taps[0][2] = taps[0][3] + TVector2(0, -1);
					taps[1][2] = taps[0][3] + TVector2(1, -1);
					taps[1][3] = taps[0][3] + TVector2(1, 0);
					taps[2][2] = taps[3][3] + TVector2(-1, -1);
					taps[2][3] = taps[3][3] + TVector2(1, 0); // The original offsets this tap outward.
					taps[3][2] = taps[3][3] + TVector2(0, -1);

					Ulong* pPixel = pKernel + y * 32 + x;
					pPixel[0 * 32 * 32] = D3DCOLOR_ARGB((BYTE)taps[3][0].y, (BYTE)taps[0][0].x, (BYTE)taps[0][0].y, (BYTE)taps[3][0].x);
					pPixel[1 * 32 * 32] = D3DCOLOR_ARGB((BYTE)taps[3][3].y, (BYTE)taps[0][3].x, (BYTE)taps[0][3].y, (BYTE)taps[3][3].x);
					pPixel[2 * 32 * 32] = D3DCOLOR_ARGB((BYTE)taps[2][0].y, (BYTE)taps[1][0].x, (BYTE)taps[1][0].y, (BYTE)taps[2][0].x);
					pPixel[3 * 32 * 32] = D3DCOLOR_ARGB((BYTE)taps[1][1].y, (BYTE)taps[0][1].x, (BYTE)taps[0][1].y, (BYTE)taps[1][1].x);
					pPixel[4 * 32 * 32] = D3DCOLOR_ARGB((BYTE)taps[3][1].y, (BYTE)taps[2][1].x, (BYTE)taps[2][1].y, (BYTE)taps[3][1].x);
					pPixel[5 * 32 * 32] = D3DCOLOR_ARGB((BYTE)taps[1][2].y, (BYTE)taps[0][2].x, (BYTE)taps[0][2].y, (BYTE)taps[1][2].x);
					pPixel[6 * 32 * 32] = D3DCOLOR_ARGB((BYTE)taps[3][2].y, (BYTE)taps[2][2].x, (BYTE)taps[2][2].y, (BYTE)taps[3][2].x);
					pPixel[7 * 32 * 32] = D3DCOLOR_ARGB((BYTE)taps[2][3].y, (BYTE)taps[1][3].x, (BYTE)taps[1][3].y, (BYTE)taps[2][3].x);
				}
			}












			XGTileVolumeTextureLevel(32, 32, 8, 0, XGGetGpuFormat(textureDesc.Format), XGTILE_NONPACKED, pData, 0, pKernel, lock.RowPitch, lock.SlicePitch, 0);
			delete[] pKernel;


			pResource->UnlockBox(0);
		}

		s_sunAtlasBufferIndex = 0;
	}

	++s_refCounter;
}


void TRndShadowMapResource::CreateSunAtlasBufferData(unsigned int numSegments, TVector4* pSegments, TVector4* pSegmentsClamp) // FUNCTION: SHH360 0x82991af8
{

	for (int i = 0; i < numSegments; ++i)
	{
		s_atlasData[i].m_atlasMap = pSegments[i];
		s_atlasData[i].m_atlasClamp = pSegmentsClamp[i];
		s_atlasData[i].m_zOffsetScale = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
	}


	for (int i = 0; i < 4; ++i)
	{
		TRndTexture* pTexture = s_pSunAtlasBufferData[i];
		D3DTexture* pResource = static_cast<D3DTexture*>(pTexture->GetPlatformSpecific().m_pDX9Handle[0]->GetResource());


		XGTEXTURE_DESC textureDesc;
		XGGetTextureDesc(pResource, 0, &textureDesc);

		unsigned int offset = XGGetMipLevelOffset(pResource, 0, 0);

		D3DLOCKED_RECT lock;
		pResource->LockRect(0, &lock, 0, 0);


		unsigned char* pData = static_cast<unsigned char*>(lock.pBits) + offset;


		XGTileTextureLevel(sizeof(s_atlasData) / sizeof(TVector4), 1, 0, XGGetGpuFormat(textureDesc.Format), XGTILE_NONPACKED, pData, 0, s_atlasData, sizeof(s_atlasData), 0);

		pResource->UnlockRect(0);
	}

}


void TRndShadowMapResource::UpdateStaticAtlasScaleAndOffset(unsigned int numSegments, TVector4* pSegments, TVector4* pSegmentsClamp, const TVector4& scaleAndOffset, const TVector4& zScaleOffsetCam, const TVector4& zScaleOffsetWorld) // FUNCTION: SHH360 0x82990ae8
{

	for (unsigned int i = 0; i < numSegments; ++i)
	{
		s_atlasData[i].m_atlasMap = pSegments[i];
		s_atlasData[i].m_atlasClamp = pSegmentsClamp[i];
		s_atlasData[i].m_zOffsetScale = zScaleOffsetCam;
	}


	s_atlasData[0].m_atlasMap = scaleAndOffset;
	s_atlasData[0].m_zOffsetScale = zScaleOffsetWorld;


	s_sunAtlasBufferIndex = (s_sunAtlasBufferIndex + 1) % 4;
	TRndTexture* pTexture = s_pSunAtlasBufferData[s_sunAtlasBufferIndex];
	D3DTexture* pResource = static_cast<D3DTexture*>(pTexture->GetPlatformSpecific().m_pDX9Handle[0]->GetResource());


	XGTEXTURE_DESC textureDesc;

	XGGetTextureDesc(pResource, 0, &textureDesc);

	unsigned int offset = XGGetMipLevelOffset(pResource, 0, 0);

	D3DLOCKED_RECT lock;
	pResource->LockRect(0, &lock, 0, 0);


	unsigned char* pData = static_cast<unsigned char*>(lock.pBits) + offset;

	XGTileTextureLevel(sizeof(s_atlasData) / sizeof(TVector4), 1, 0, XGGetGpuFormat(textureDesc.Format), XGTILE_NONPACKED, pData, 0, s_atlasData, sizeof(s_atlasData), 0);

	pResource->UnlockRect(0);

}


void TRndShadowMapResource::ShutDown() // FUNCTION: SHH360 0x82990c50
{
	--s_refCounter;
	if (!s_refCounter)
	{
		if (s_pSharedDepthBuffer && !Mem_DataIsInGlobalHeap(s_pSharedDepthBuffer))
		{
			delete s_pSharedDepthBuffer;
			s_pSharedDepthBuffer = 0;
		}

		if (s_pSunAtlasBuffer && !Mem_DataIsInGlobalHeap(s_pSunAtlasBuffer))
		{
			delete s_pSunAtlasBuffer;
			s_pSunAtlasBuffer = 0;
		}

		for (int i = 0; i < 4; ++i)
		{
			if (s_pSunAtlasBufferData[i] && !Mem_DataIsInGlobalHeap(s_pSunAtlasBufferData[i]))
			{
				delete s_pSunAtlasBufferData[i];
				s_pSunAtlasBufferData[i] = 0;
			}
		}
	}
}

TRndShadowMap* TRndShadowMapResource::Allocate(bool bIsRenderTarget) // FUNCTION: SHH360 0x82991df0
{
	Mem_PushCategory("ShadowMapping", MEMORYGROUP_RENDERER_SYSTEM);

	TRndShadowMap* pShadowMap = m_texturePool.Alloc();
	if (pShadowMap)
	{

		if (!pShadowMap->m_texture)
		{


			TRndTexture* pStencil = new TRndTexture;
			unsigned int usageFlags = bIsRenderTarget ? RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_DEPTHBUFFER : RND_TEXTUREUSAGE_TEXTURE;


			char textureName[32];
			sprintf(textureName, "SMContainer %d", s_totalAllocated);

			pShadowMap->m_texture = new TRndTexture;
			pShadowMap->m_texture->Allocate(textureName, m_width, m_height, 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_D24FS8, usageFlags, 1);
			pShadowMap->m_texture->SetAutoFlush(false);
			pShadowMap->m_stencilTexture = pStencil;

			if (!bIsRenderTarget)
				pShadowMap->m_texture->BindDepth(s_pSharedDepthBuffer);


			pStencil->Allocate(textureName, m_width, m_height, 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_INTEGER, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_JUSTALLOCATEHEADER, 1);


			D3DBaseTexture* pStencilResource = pStencil->GetPlatformSpecific().m_pDX9Handle[0]->GetResource();
			D3DBaseTexture* pDepthResource = pShadowMap->m_texture->GetPlatformSpecific().m_pDX9Handle[0]->GetResource();
			pStencilResource->Format.BaseAddress = pDepthResource->Format.BaseAddress;


			++s_totalAllocated;
		}
	}

	Mem_PopCategory("ShadowMapping");

	return pShadowMap;
}



bool TRndShadowMapResource::Allocate(TRndShadowMapCache& shadowMapData, unsigned int updateFlags, bool bIsRenderTarget) // FUNCTION: SHH360 0x82991fc0
{
	Mem_PushCategory("ShadowMapping", MEMORYGROUP_RENDERER_SYSTEM);
	TRndShadowMap** ppShadowMaps = shadowMapData.m_pShadowMap;
	bool bSuccess = true;
	if ((updateFlags & RND_LIGHT_FLAG_SM_UPDATESTATIC) && !ppShadowMaps[RND_SHADOWMAP_STATIC])
	{
		bSuccess = false;
		TRndShadowMap* pShadowMap = Allocate(bIsRenderTarget);
		if (pShadowMap)
		{
			ppShadowMaps[RND_SHADOWMAP_STATIC] = pShadowMap;
			if (!ppShadowMaps[RND_SHADOWMAP_DYNAMIC])
				ppShadowMaps[RND_SHADOWMAP_DYNAMIC] = pShadowMap;
			bSuccess = true;
		}
	}
	if ((updateFlags & RND_LIGHT_FLAG_SM_UPDATEDYNAMIC) && (!ppShadowMaps[RND_SHADOWMAP_DYNAMIC] || ppShadowMaps[RND_SHADOWMAP_DYNAMIC] == ppShadowMaps[RND_SHADOWMAP_STATIC]))
	{
		bSuccess = false;
		TRndShadowMap* pShadowMap = Allocate(bIsRenderTarget);
		if (pShadowMap)
		{
			ppShadowMaps[RND_SHADOWMAP_DYNAMIC] = pShadowMap;
			bSuccess = true;
		}
	}
	Mem_PopCategory("ShadowMapping");
	return bSuccess;
}



























void TRndShadowMapResource::Destroy() // FUNCTION: SHH360 0x82992330
{
	m_texturePool.Reset();
	TRndShadowMap* pShadowMap = m_texturePool.Alloc();
	while (pShadowMap)
	{
		delete pShadowMap->m_texture;
		pShadowMap->m_texture = 0;
		pShadowMap = m_texturePool.Alloc();
	}
	m_texturePool.Shutdown();
}






void TRndShadowMapResource::Free(TRndShadowMapCache& shadowMapData, const bool bDeleteTexture) // FUNCTION: SHH360 0x82992408
{
	TRndShadowMap* pStatic = shadowMapData.m_pShadowMap[RND_SHADOWMAP_STATIC];
	TRndShadowMap* pDynamic = shadowMapData.m_pShadowMap[RND_SHADOWMAP_DYNAMIC];
	if (pStatic)
	{
		--pStatic->m_refCount;
		if (pStatic->m_refCount == 0)
		{
			if (bDeleteTexture)
				m_texturePool.Delete(pStatic);
			else
				m_texturePool.Free(pStatic);
		}
	}
	if (pStatic != pDynamic && pDynamic)
	{
		--pDynamic->m_refCount;
		if (pDynamic->m_refCount == 0)
		{
			if (bDeleteTexture)
				m_texturePool.Delete(pDynamic);
			else
				m_texturePool.Free(pDynamic);
		}
	}
	shadowMapData.m_pShadowMap[RND_SHADOWMAP_STATIC] = 0;
	shadowMapData.m_pShadowMap[RND_SHADOWMAP_DYNAMIC] = 0;
}






TRndTexture* TRndShadowMapResource::GetSunAtlasBuffer() // FUNCTION: SHH360 0x82990d68
{
	return s_pSunAtlasBuffer;
}


TRndTexture* TRndShadowMapResource::GetSunAtlasBufferData() // FUNCTION: SHH360 0x82990d78
{
	return s_pSunAtlasBufferData[s_sunAtlasBufferIndex];
}


TRndTexture* TRndShadowMapResource::GetRotatedNoiseKernel() // FUNCTION: SHH360 0x82990d98
{
	return s_pRotatedNoiseKernel;
}




void TRndShadowMap::CopyBuffer(TRndShadowMap* pBuffer, eRndSurfaceUsage destUsage, eRndSurfaceUsage srcUsage, TRectangle* pSrcArea, TRectangle* pDestArea) // FUNCTION: SHH360 0x82990da8
{
	// The original checks for a null receiver.
	if (this && pBuffer && destUsage != srcUsage && m_texture && pBuffer->m_texture)
	{
		m_texture->CopyBuffer(pBuffer->m_texture, pSrcArea, pDestArea);
	}
}

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82990a70 ??0TRndAtlasData@@QAA@XZ
// FUNCTION: SHH360 0x82990a58 ??0TRndShadowMap@@QAA@XZ
// FUNCTION: SHH360 0x82990df0 ?GetHead@?$TRndStructPool@UTRndShadowMap@@@@QAAPAUTRndShadowMap@@XZ
// FUNCTION: SHH360 0x82990df8 ?GetNext@?$TRndStructPool@UTRndShadowMap@@@@QAAPAUTRndShadowMap@@PAU2@@Z
// FUNCTION: SHH360 0x82990e18 ?Alloc@?$TRndStructPool@UTRndShadowMap@@@@QAAPAUTRndShadowMap@@XZ
// FUNCTION: SHH360 0x82990e50 ?Free@?$TRndStructPool@UTRndShadowMap@@@@QAAXPAUTRndShadowMap@@@Z
// FUNCTION: SHH360 0x82990f28 ?IsValid@?$TRndStructPool@UTRndShadowMap@@@@QAA_NXZ
// FUNCTION: SHH360 0x82990f40 ?Reset@?$TRndStructPool@UTRndShadowMap@@@@QAAXXZ
// FUNCTION: SHH360 0x82990f88 ??0TRndElement@?$TRndStructPool@UTRndShadowMap@@@@QAA@XZ
// FUNCTION: SHH360 0x82990fa0 ??2TRndElement@?$TRndStructPool@UTRndShadowMap@@@@SAPAXIPAU01@@Z
// FUNCTION: SHH360 0x82992098 ?Init@?$TRndStructPool@UTRndShadowMap@@@@QAAXII@Z
// FUNCTION: SHH360 0x82992248 ?Delete@?$TRndStructPool@UTRndShadowMap@@@@QAAXPAUTRndShadowMap@@@Z

#endif
