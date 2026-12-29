#ifndef RNDMATERIAL_HPP
#define RNDMATERIAL_HPP
#ifdef _XBOX
#include <xtl.h>
#else
#include <d3d9.h>
#endif
#include "RndMaterial.h"
#include "../RndColor.h"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../Geometry/RndIMM.h"
#include "../system/RndCameraState.h"
inline bool TRndMaterial::PreProcessVisualHints(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11066ee0 // FUNCTION: SHH360 0x8287afa0
{
	return !pRenderable->IsInvisible();
}
#include "../system/rndDeviceManager.h"
RND_FORCEINLINE void TRndMaterial::SetBlendMode(const TRndFinalBlendType blendMode) // FUNCTION: SHH 0x11067770 // FUNCTION: SHH360 0x82879978
{
	const TRndMaterialBlendParams& blendParams = s_blendParams[blendMode];
	TRndDriver::BlendEnable_Set(blendMode != RND_FINALBLEND_REPLACE);
	TRndDriver::BlendFunc_Set(blendParams.srcColBlend, blendParams.colBlendOp, blendParams.destColBlend, D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO);
}

#include <math.h>


RND_FORCEINLINE void TRndMaterial::ProcessUVModMapper() // FUNCTION: SHH 0x110677d0 // STUB: SHH360 0x82879b30
{
	float time = TRndDeviceManager::s_currentTimeMs * 0.001f;








	for (unsigned int i = 0; i < 4; ++i)
	{
		float u = time * m_uvVelocity[i * 2] - floor(time * m_uvVelocity[i * 2]);
		float v = time * m_uvVelocity[i * 2 + 1] - floor(time * m_uvVelocity[i * 2 + 1]);
		s_uvMtx[i * 2] = TVector4(1.0f, 0.0f, u, 0.0f);
		s_uvMtx[i * 2 + 1] = TVector4(0.0f, 1.0f, v, 0.0f);
	}






}

#include "../Scene/RndCamera.hpp"
#include "../system/RndCameraState.hpp"

RND_FORCEINLINE void TRndMaterial::PrepareForShadowMappingRender(const unsigned int mode, const unsigned int const_shadowScale, const unsigned int const_shadowBias, const unsigned int const_shadowPixTest, const unsigned int const_uvBias) // FUNCTION: SHH 0x1107ff80 // FUNCTION: SHH360 0x828994f8
{
#ifndef _XBOX
	TRndDriver::DisableTexture(14);
	TRndDriver::DisableTexture(15);

	if (mode >= RND_MODE_SHADOWMAP_BEGIN && mode < RND_MODE_SHADOWMAP_END)
	{
		if (mode == RND_MODE_SHADOWMAP_DYNAMIC || mode == RND_MODE_SHADOWMAP_ALPHA_DYNAMIC)
		{
			TRectangle* pSrcArea = s_pSrcShadowArea;
			TRectangle* pDstArea = s_pDstShadowArea;
			TRndTexture* pSrcShadowmap = s_pSrcShadowmap;
			const TRndTexture* pDstShadowmap = TRndCameraState::GetRenderTarget(0);
			float srcWidth = pSrcShadowmap->Width();
			float srcHeight = pSrcShadowmap->Height();
			float dstWidth = pDstShadowmap->Width();
			float dstHeight = pDstShadowmap->Height();
			float dstU = pDstArea ? pDstArea->x / static_cast<double>(dstWidth) : 0.0;
			float dstV = pDstArea ? pDstArea->y / static_cast<double>(dstHeight) : 0.0;
			float srcU = pSrcArea ? pSrcArea->x / static_cast<double>(srcWidth) : 0.0;
			float srcV = pSrcArea ? pSrcArea->y / static_cast<double>(srcHeight) : 0.0;

			// Retail uses the destination width as the numerator on both axes.
			TVector4 shadowScale(dstWidth / ((dstWidth - 1.0) * srcWidth),
				dstWidth / ((dstHeight - 1.0) * srcHeight),
				srcU - (static_cast<double>(dstU) * dstWidth) / srcWidth,
				srcV - (static_cast<double>(dstV) * dstHeight) / srcHeight);
			TRndDriver::SetPixelShaderConstant(const_shadowScale, &shadowScale.x, 0, 1, 1);
			SetStaticShadowmap(1, pSrcShadowmap);
		}

		float shadowBias[4];
		shadowBias[0] = TRndCameraState::GetCurrent()->GetSlopeBias();
		shadowBias[1] = 0.0f;
		TRndDriver::SetPixelShaderConstant(const_shadowBias, shadowBias, 0, 1, 1);
	}
#endif




	if (mode == RND_MODE_ZPREPASS_ALPHA || mode == RND_MODE_SHADOWMAP_ALPHA || mode == RND_MODE_SHADOWMAP_ALPHA_DYNAMIC)
	{

		s_pLastTexture = m_pTextures[0].GetPtr();

		SetTexture2D(0, m_pTextures[0].GetPtr(), m_pUAddressModes[0], m_pVAddressModes[0]);


		float pixTest[4];
		if (mode == RND_MODE_ZPREPASS_ALPHA) pixTest[0] = m_alphaTestThreshold;
		else pixTest[0] = m_shadowmapAlphaTestThreshold;

		TRndDriver::SetVertexShaderConstant(const_uvBias, &s_uvMtx[0].x, 0, 1, 2);
		TRndDriver::SetPixelShaderConstant(const_shadowPixTest, pixTest, 0, 1, 1);
	}
}





RND_FORCEINLINE void TRndMaterial::SetCommonDepthCoefficients(const unsigned int commonDepthCoefficientsReg) // FUNCTION: SHH 0x110806a0 // FUNCTION: SHH360 0x82898ba0
{
	float depthCoefficients[4];
	TRndCameraState::GetDepthCoefficientsForDepthTextureRendering(depthCoefficients[0], depthCoefficients[1], depthCoefficients[2], depthCoefficients[3]);
	TRndDriver::SetPixelShaderConstant(commonDepthCoefficientsReg, depthCoefficients, 0, 1, 1);
}




RND_FORCEINLINE TRndMaterialGeomHint TRndMaterial::ObjectMode(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110807d0 // FUNCTION: SHH360 0x82899968
{
	// Name inferred from the flag's precedence over geometry type.
	enum { FORCE_DYNAMIC_LIGHTING = 0x800 };
	if (pRenderable->m_stateFlags & FORCE_DYNAMIC_LIGHTING)
	{
		return RND_MATERIALGEOM_UNSKINNED_DYNAMIC;
	}
	else if (pRenderable->m_type == RND_RENDERABLE_GEOMETRY)
	{
		if (!pRenderable->IsStatic())
		{
			if (pRenderable->GetBoneGroupID() != static_cast<unsigned int>(-1))
				return RND_MATERIALGEOM_SKINNED_DYNAMIC;
		}
		else
		{
			return RND_MATERIALGEOM_UNSKINNED_STATIC;
		}
	}
	else if (pRenderable->m_type == RND_RENDERABLE_IMMBATCH)
	{
		TRndImmGeometry* pImmGeometry = static_cast<TRndImmGeometry*>(pRenderable);
		if (pImmGeometry->IsLightAsStatic())
			return RND_MATERIALGEOM_UNSKINNED_STATIC;
	}
	return RND_MATERIALGEOM_UNSKINNED_DYNAMIC;
}







RND_FORCEINLINE void TRndMaterial::ApplyDebugLighting(const bool bDisableLighting, const unsigned int ambientTintAndLerp,
	const unsigned int ambientAdd, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels) // FUNCTION: SHH 0x11080890 // FUNCTION: SHH360 0x82898c40
{
	if (bDisableLighting)
	{
		bUseSunlight = false;
		numProjectors = 0;
		numPerPixels = 0;

		const TRndColor fullBrightLight[2] =
		{
			TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f),
			TRndColorConvert(1.0f, 1.0f, 1.0f, 0.0f)
		};
		TRndDriver::SetPixelShaderConstant(ambientTintAndLerp, &fullBrightLight[0].r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(ambientAdd, &fullBrightLight[1].r, 0, 1, 1);
	}
}


#ifdef _XBOX
#include <xtl.h>
#else
#include <d3d9.h>
#endif
#include "RndTexture.hpp"
#include "../system/RndDisplayManager.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"



























// The Direct3D address mode of each TRndUVAddressType; RND_UVADDRESS_NONE clamps. Defined in RndMaterial.cpp.
extern unsigned int gpUVAddressConversionTable[RND_UVADDRESS_NUMTYPES];

RND_FORCEINLINE void TRndMaterial::SetTexture2D(unsigned int textureID, TRndTexture* pTexture, TRndUVAddressType uAddressType, TRndUVAddressType vAddressType)
{
	TRndDriver::SetTexture(textureID, pTexture);
	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSU, gpUVAddressConversionTable[uAddressType]);
	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSV, gpUVAddressConversionTable[vAddressType]);

	if (TRndDisplayManager::s_overrideSamplerFiltering)
	{
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAGFILTER, TRndDisplayManager::s_samplerStateMag);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MINFILTER, TRndDisplayManager::s_samplerStateMin);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPFILTER, TRndDisplayManager::s_samplerStateMip);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPLODBIAS, static_cast<int>(TRndDisplayManager::s_samplerMIPLODBias));
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAXANISOTROPY, TRndDisplayManager::s_samplerAnisotropy);
	}
	else if (pTexture != NULL)
	{
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAGFILTER, pTexture->m_magFilter);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MINFILTER, pTexture->m_minFilter);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPFILTER, pTexture->m_mipFilter);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPLODBIAS, static_cast<int>(pTexture->m_mipLODBias));
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAXANISOTROPY, pTexture->m_maxAnistropy);
	}
}


















































































#ifdef _XBOX
RND_FORCEINLINE void TRndMaterial::SetTextureDepth(unsigned int textureID, TRndTexture* pTexture) // FUNCTION: SHH360 0x828bb480 ?SetTextureDepth@TRndMaterial@@SAXIPAUTRndTexture@@@Z
{
	TRndDriver::SetDepthTexture(textureID, pTexture, false);
}
#endif

RND_FORCEINLINE void TRndMaterial::SetTextureCube(unsigned int textureID, TRndTexture* pTexture, TRndUVAddressType uAddressType, TRndUVAddressType vAddressType, TRndUVAddressType wAddressType)
{
#ifdef _XBOX
	TRndDriver::SetTexture(textureID, pTexture);
#else
	TRndTexture* pCubeTexture = (pTexture->m_dimensionType == ST_TEXTUREDIMENSION_CUBE) ? pTexture : TRndDisplayManager::m_pBlackCubeMap.GetPtr();
	TRndDriver::SetTexture(textureID, pCubeTexture);
#endif
	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSW, D3DTADDRESS_CLAMP);

	if (TRndDisplayManager::s_overrideSamplerFiltering)
	{
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAGFILTER, TRndDisplayManager::s_samplerStateMag);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MINFILTER, TRndDisplayManager::s_samplerStateMin);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPFILTER, TRndDisplayManager::s_samplerStateMip);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPLODBIAS, static_cast<int>(TRndDisplayManager::s_samplerMIPLODBias));
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAXANISOTROPY, TRndDisplayManager::s_samplerAnisotropy);
	}
	else if (pTexture)
	{
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAGFILTER, pTexture->m_magFilter);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MINFILTER, pTexture->m_minFilter);
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPFILTER, pTexture->m_mipFilter);
#ifdef _XBOX
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPLODBIAS, static_cast<int>(pTexture->m_mipLODBias));
#else
		TRndDriver::SetSamplerState(textureID, RND_SMP_MIPLODBIAS, static_cast<int>(TRndDisplayManager::s_samplerMIPLODBias));
#endif
		TRndDriver::SetSamplerState(textureID, RND_SMP_MAXANISOTROPY, pTexture->m_maxAnistropy);
	}
}

#include "../Scene/RndPortalAgent.h"
#include "../Scene/RndSector.h"

RND_FORCEINLINE void TRndMaterial::SetTextureDynamicCubemap(unsigned int textureID, TRndRenderable* pRenderable) // FUNCTION: SHH 0x11094700 // FUNCTION: SHH360 0x828b1168
{
	TRndDynamicRenderable* pParent = const_cast<TRndDynamicRenderable*>(pRenderable->GetTransformParent());
	if (pParent && !pParent->IsStatic())
	{
		for (unsigned int i = 0; i < 8; ++i)
		{
			TRndSector* pSector = TRndPortalAgent::GetSector(pParent->m_currentSectors, i);
			if (pSector && pSector->GetNumSectorCubemapProbes() > 0)
			{
				const TMatrix4& worldTransform = pParent->GetWorldTransform();
				const TResource<TRndTexture>& pCubemap = pSector->GetClosestCubemap(worldTransform.rl);
				if (pCubemap != TResource<TRndTexture>::Null)
				{
					SetTextureCube(textureID, const_cast<TRndTexture*>(pCubemap.GetPtr()), RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP);
					break;
				}
			}
		}
	}
}

#endif
