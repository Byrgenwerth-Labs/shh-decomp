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






void TRndShadowMapResource::Free(TRndShadowMapCache& shadowMapData, const bool bDeleteTexture) // STUB: SHH360 0x82992408 // The pool free path is not fully inlined.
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
