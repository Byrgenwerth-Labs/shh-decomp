#ifdef _XBOX
#include "../../system/RndShadowMapResource.h"
#include "../../material/RndTexture.h"
#include "../../Scene/RndLight.h"
#include "StdMemory.h"

// GLOBAL: SHH360 0x835defe4
static TRndTexture* s_pSunAtlasBuffer;
// GLOBAL: SHH360 0x835defe8
static TRndTexture* s_pRotatedNoiseKernel;
// GLOBAL: SHH360 0x835deff0
static TRndTexture* s_pSunAtlasBufferData[4];
// GLOBAL: SHH360 0x835df000
static unsigned int s_sunAtlasBufferIndex;






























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
