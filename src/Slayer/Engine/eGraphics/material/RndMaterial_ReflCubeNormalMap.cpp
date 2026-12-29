#include "RndMaterial_ReflCubeNormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "../Scene/RndCamera.hpp"
#include "../system/RndDisplayManager.h"


















TRndMaterial_ReflCubeNormalMap::TRndMaterial_ReflCubeNormalMap() // FUNCTION: SHH 0x110c81c0 // FUNCTION: SHH360 0x828f2258
{
	m_type = RND_MATERIAL_REFLCUBENORMALMAP;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
	m_bUseDynamicCubemaps = false;
}






TRndMaterial_ReflCubeNormalMap::~TRndMaterial_ReflCubeNormalMap() // FUNCTION: SHH 0x110c8330 // FUNCTION: SHH360 0x828f2308
{
}




void TRndMaterial_ReflCubeNormalMap::LoadShaders() // FUNCTION: SHH 0x110c8350 // FUNCTION: SHH360 0x828f2b08
{
	LoadMaterialShaders("M_RCNM");
}




void TRndMaterial_ReflCubeNormalMap::UnloadShaders() // FUNCTION: SHH 0x110c8f00 // FUNCTION: SHH360 0x828f2318
{
	UnloadMaterialShaders();
}



void TRndMaterial_ReflCubeNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110c9100 // FUNCTION: SHH360 0x828f2320
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	m_diffuseMultiplier = TRndColorConvert(pData);
	m_diffuseMultiplier.a = 1.0f;
	pData += 4;
	m_specularMultiplier = TRndColorConvert(pData);
	m_specularMultiplier.a = 1.0f;
	pData += 4;
	m_cubeMultiplier = TRndColorConvert(pData);
	pData += 4;
	m_normalMapScale = *pData++;
	m_parallaxScale = *pData++;
	m_specularPower = *pData++;

	if (m_classVersion > 1)
		m_bUseDynamicCubemaps = *reinterpret_cast<const bool*>(pData);

	delete[] static_cast<char*>(pParameterBlock);
}

void TRndMaterial_ReflCubeNormalMap::Enable() // FUNCTION: SHH 0x110c9330 // FUNCTION: SHH360 0x828f2b18
{
	const TRndMode mode = TRndDriver::GetRenderMode();
	float normalAndParallaxScale[2];
	float mEnableParallaxSelfIllum[4];

	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL && m_pTextures)
	{
		s_pLastTexture = m_pTextures[0].GetPtr();

		SetTexture2D(0, m_pTextures[0].GetPtr(), m_pUAddressModes[0], m_pVAddressModes[0]);
		SetTexture2D(1, m_pTextures[1].GetPtr(), m_pUAddressModes[1], m_pVAddressModes[1]);
		SetTexture2D(2, m_pTextures[2].GetPtr(), m_pUAddressModes[2], m_pVAddressModes[2]);
		SetTextureCube(3, m_pTextures[3].GetPtr(), RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &m_specularMultiplier.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(106, &m_cubeMultiplier.r, 0, 1, 1);

		normalAndParallaxScale[0] = m_normalMapScale;
		normalAndParallaxScale[1] = m_parallaxScale;
		TRndDriver::SetPixelShaderConstant(107, normalAndParallaxScale, 0, 1, 1);
#ifndef _XBOX
		if (m_specularPower < 1.0)
			m_specularPower = 1.0f;
#endif
		TRndDriver::SetPixelShaderConstant(108, &m_specularPower, 0, 1, 1);
		if (!m_pTextures[1]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[0] = 1.0f;
		else
			mEnableParallaxSelfIllum[0] = 0.0f;
		TRndDriver::SetPixelShaderConstant(99, mEnableParallaxSelfIllum, 0, 1, 1);
	}
	else
	{
		s_pLastTexture = 0;
		TRndDriver::DisableTexture(0);
		TRndDriver::DisableTexture(1);
		TRndDriver::DisableTexture(2);
		TRndDriver::DisableTexture(3);
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}


















void TRndMaterial_ReflCubeNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c9740 // FUNCTION: SHH360 0x828f2460
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_ReflCubeNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c9760 // FUNCTION: SHH360 0x828f2468
{
}


inline void TRndMaterial_ReflCubeNormalMap::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x110ca050 // FUNCTION: SHH360 0x828f3ec0
{
#include "RndVisualHintProcess.hpp"
}

void TRndMaterial_ReflCubeNormalMap::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c9770 // FUNCTION: SHH360 0x828f50a0
{
	const TRndRenderableType renderableType = pRenderable->GetRenderableType();
	const TRndMode mode = TRndDriver::GetRenderMode();

	bool bUseSunlight = false;
	unsigned int numProjectors = 0;
	unsigned int numPerPixels = 0;
	bool bUseLightmaps = false;
	bool bLightAsStatic = false;

	if (mode == RND_MODE_NORMAL)
	{
		ProcessVisualHints(pRenderable, bUseSunlight, numProjectors, numPerPixels, bUseLightmaps, bLightAsStatic);
		PrepareForLightmapping(pRenderable, renderableType, bUseLightmaps);
	}

	if (m_bUseDynamicCubemaps)
		SetTextureDynamicCubemap(3, pRenderable);
	else
		SetTextureCube(3, m_pTextures[3].GetPtr(), RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP);

	bool bDisableLighting = false;
	if (ApplyDebugHints(pRenderable, bDisableLighting))
	{
		ApplyDebugLighting(bDisableLighting, MATERIAL_PS_AMBIENT_TINT_AND_LERP, MATERIAL_PS_AMBIENT_ADD,
			bUseSunlight, numProjectors, numPerPixels);

		const TRndMaterialGeomHint geomMode = ObjectMode(pRenderable);
		SetMaterialShaders(mode, geomMode, bUseSunlight, numProjectors, numPerPixels, bUseLightmaps, bLightAsStatic);

		CommonRender(pRenderable, MATERIAL_VS_WORLD_VIEW_PROJ, MATERIAL_VS_WORLD,
			MATERIAL_VS_SKINNING, MATERIAL_VS_FOG);
		pRenderable->Render();
	}

	ResetDebugHints(pRenderable);
}

// FUNCTION: SHH 0x110ca010 ??_GTRndMaterial_ReflCubeNormalMap@@UAEPAXI@Z // FUNCTION: SHH360 0x828f2aa8
// FUNCTION: SHH 0x110c8370 static LoadMaterialShaders // FUNCTION: SHH360 0x828f2470 static CreateShaderLookupTables
// FUNCTION: SHH 0x110c8f10 static UnloadMaterialShaders // FUNCTION: SHH360 0x828f1ff0 static DeleteShaderLookupTables
// FUNCTION: SHH 0x110c9930 static SetMaterialShaders // FUNCTION: SHH360 0x828f20e8 static EnableShaders
// FUNCTION: SHH360 0x828f1fb8 static GetInternalTextureStageIndex

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x828f1b28 static D3DTag_Index
// FUNCTION: SHH360 0x828f1b88 static D3DTag_SamplerMask
// FUNCTION: SHH360 0x828f1bb8 static D3DDevice_SetSamplerState_AddressU_Inline
// FUNCTION: SHH360 0x828f1ef8 static D3DDevice_SetPixelShaderConstantF1
// FUNCTION: SHH360 0x828f1f58 static D3DDevice_SetVertexShaderConstantF
// FUNCTION: SHH360 0x828f1f88 static D3DDevice_SetPixelShaderConstantF
