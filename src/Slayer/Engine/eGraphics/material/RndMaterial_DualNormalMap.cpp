#include "RndMaterial_DualNormalMap.h"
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







TRndMaterial_DualNormalMap::TRndMaterial_DualNormalMap() // FUNCTION: SHH 0x11085ed0 // FUNCTION: SHH360 0x828a0e40
{
	m_type = RND_MATERIAL_DUALNORMALMAP;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMap1Scale = 1.0f;
	m_normalMap2Scale = 1.0f;
	m_parallaxScale = 1.0f;
}





TRndMaterial_DualNormalMap::~TRndMaterial_DualNormalMap() // FUNCTION: SHH 0x11086040 // FUNCTION: SHH360 0x828a0ee8
{
}




void TRndMaterial_DualNormalMap::LoadShaders() // FUNCTION: SHH 0x11086060 // FUNCTION: SHH360 0x828a16a0
{
	LoadMaterialShaders("M_DNM");
}




void TRndMaterial_DualNormalMap::UnloadShaders() // FUNCTION: SHH 0x11086c10 // FUNCTION: SHH360 0x828a0ef8
{
	UnloadMaterialShaders();
}



void TRndMaterial_DualNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x11086e10 // FUNCTION: SHH360 0x828a0f00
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
	m_normalMap1Scale = *pData++;
	m_normalMap2Scale = *pData++;
	m_parallaxScale = *pData++;
	m_specularPower = *pData;

	delete[] static_cast<char*>(pParameterBlock);
}




void TRndMaterial_DualNormalMap::Enable() // FUNCTION: SHH 0x11086fd0 // FUNCTION: SHH360 0x828a16b0
{
	const TRndMode mode = TRndDriver::GetRenderMode();
	float normalAndParallaxScale[3];
	float mEnableParallaxSelfIllum[4];

	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL && m_pTextures)
	{
		s_pLastTexture = m_pTextures[0].GetPtr();

		SetTexture2D(0, m_pTextures[0].GetPtr(), m_pUAddressModes[0], m_pVAddressModes[0]);
		SetTexture2D(1, m_pTextures[1].GetPtr(), m_pUAddressModes[1], m_pVAddressModes[1]);
		SetTexture2D(2, m_pTextures[2].GetPtr(), m_pUAddressModes[2], m_pVAddressModes[2]);
		SetTexture2D(3, m_pTextures[3].GetPtr(), m_pUAddressModes[3], m_pVAddressModes[3]);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &m_specularMultiplier.r, 0, 1, 1);

		normalAndParallaxScale[0] = m_normalMap1Scale;
		normalAndParallaxScale[1] = m_normalMap2Scale;
		normalAndParallaxScale[2] = m_parallaxScale;
		TRndDriver::SetPixelShaderConstant(106, normalAndParallaxScale, 0, 1, 1);
#ifndef _XBOX
		if (m_specularPower < 1.0)
			m_specularPower = 1.0f;
#endif
		TRndDriver::SetPixelShaderConstant(107, &m_specularPower, 0, 1, 1);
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















void TRndMaterial_DualNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110873e0 // FUNCTION: SHH360 0x828a0ff8
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_DualNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11087400 // FUNCTION: SHH360 0x828a1000
{
}


inline void TRndMaterial_DualNormalMap::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x11087c00 // FUNCTION: SHH360 0x828a2a08
{
#include "RndVisualHintProcess.hpp"
}





void TRndMaterial_DualNormalMap::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11087410 // FUNCTION: SHH360 0x828a3be8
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


// FUNCTION: SHH 0x11087bc0 ??_GTRndMaterial_DualNormalMap@@UAEPAXI@Z // FUNCTION: SHH360 0x828a1640

// FUNCTION: SHH 0x11086080 static LoadMaterialShaders // FUNCTION: SHH360 0x828a1008 static CreateShaderLookupTables
// FUNCTION: SHH 0x11086c20 static UnloadMaterialShaders // FUNCTION: SHH360 0x828a0bd8 static DeleteShaderLookupTables
// FUNCTION: SHH 0x11087520 static SetMaterialShaders // FUNCTION: SHH360 0x828a0cd0 static EnableShaders
// FUNCTION: SHH360 0x828a0ba0 static GetInternalTextureStageIndex

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x828a0770 static D3DTag_SamplerMask
// FUNCTION: SHH360 0x828a07a0 static D3DDevice_SetSamplerState_AddressU_Inline
// FUNCTION: SHH360 0x828a0ae0 static D3DDevice_SetPixelShaderConstantF1
// FUNCTION: SHH360 0x828a0b40 static D3DDevice_SetVertexShaderConstantF
// FUNCTION: SHH360 0x828a0b70 static D3DDevice_SetPixelShaderConstantF
