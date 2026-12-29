#include "RndMaterial_ReflCubeNormalMapWithBRDF.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"




#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "../Scene/RndCamera.hpp"
#include "../system/RndDisplayManager.h"






TRndMaterial_ReflCubeNormalMapWithBRDF::TRndMaterial_ReflCubeNormalMapWithBRDF() // FUNCTION: SHH 0x110cb3c0 // FUNCTION: SHH360 0x828f6120
{
	m_type = RND_MATERIAL_REFLCUBENORMALMAPWITHBRDF;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
	m_bUseDynamicCubemaps = false;


}



TRndMaterial_ReflCubeNormalMapWithBRDF::~TRndMaterial_ReflCubeNormalMapWithBRDF() // FUNCTION: SHH 0x110cb530 // FUNCTION: SHH360 0x828f61d0
{

}



void TRndMaterial_ReflCubeNormalMapWithBRDF::LoadShaders() // FUNCTION: SHH 0x110cb550 // FUNCTION: SHH360 0x828f69c0
{
	LoadMaterialShaders("M_RCNMWBRDF");
}




void TRndMaterial_ReflCubeNormalMapWithBRDF::UnloadShaders() // FUNCTION: SHH 0x110cc100 // FUNCTION: SHH360 0x828f61e0
{
	UnloadMaterialShaders();
}



void TRndMaterial_ReflCubeNormalMapWithBRDF::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110cc300 // FUNCTION: SHH360 0x828f61e8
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

	if (m_classVersion > 1)
		m_bUseDynamicCubemaps = *reinterpret_cast<const bool*>(pData);

	delete[] static_cast<char*>(pParameterBlock);
}

void TRndMaterial_ReflCubeNormalMapWithBRDF::Enable() // FUNCTION: SHH 0x110cc510 // FUNCTION: SHH360 0x828f69d0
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
		SetTexture2D(4, m_pTextures[4].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		SetTexture2D(5, m_pTextures[5].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &m_specularMultiplier.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(106, &m_cubeMultiplier.r, 0, 1, 1);

		normalAndParallaxScale[0] = m_normalMapScale;
		normalAndParallaxScale[1] = m_parallaxScale;
		TRndDriver::SetPixelShaderConstant(107, normalAndParallaxScale, 0, 1, 1);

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
		TRndDriver::DisableTexture(4);
		TRndDriver::DisableTexture(5);
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}




















void TRndMaterial_ReflCubeNormalMapWithBRDF::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110cc9d0 // FUNCTION: SHH360 0x828f6318
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_ReflCubeNormalMapWithBRDF::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110cc9f0 // FUNCTION: SHH360 0x828f6320
{

}



inline void TRndMaterial_ReflCubeNormalMapWithBRDF::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x110cd310 // FUNCTION: SHH360 0x828f8380
{
#include "RndVisualHintProcess.hpp"
}



void TRndMaterial_ReflCubeNormalMapWithBRDF::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110cca00 // FUNCTION: SHH360 0x828f9560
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



























































// FUNCTION: SHH 0x110cd2d0 ??_ETRndMaterial_ReflCubeNormalMapWithBRDF@@UAEPAXI@Z // FUNCTION: SHH360 0x828f6960

// FUNCTION: SHH 0x110cb570 static LoadMaterialShaders // FUNCTION: SHH360 0x828f6328 static CreateShaderLookupTables
// FUNCTION: SHH 0x110cc110 static UnloadMaterialShaders // FUNCTION: SHH360 0x828f5eb8 static DeleteShaderLookupTables
// FUNCTION: SHH 0x110ccbc0 static SetMaterialShaders // FUNCTION: SHH360 0x828f5fb0 static EnableShaders
// FUNCTION: SHH360 0x828f5e80 static GetInternalTextureStageIndex

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x828f5a50 static D3DTag_SamplerMask
// FUNCTION: SHH360 0x828f5a80 static D3DDevice_SetSamplerState_AddressU_Inline
// FUNCTION: SHH360 0x828f5dc0 static D3DDevice_SetPixelShaderConstantF1
// FUNCTION: SHH360 0x828f5e20 static D3DDevice_SetVertexShaderConstantF
// FUNCTION: SHH360 0x828f5e50 static D3DDevice_SetPixelShaderConstantF
