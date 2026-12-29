#include "RndMaterial_SingleTexture.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"

#include "../Geometry/RndRenderable.h"

#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "../system/RndDisplayManager.h"
#include "RndMaterial.hpp"
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "../Scene/RndCamera.hpp"





TRndMaterial_SingleTexture::TRndMaterial_SingleTexture() // FUNCTION: SHH 0x110ce680 // FUNCTION: SHH360 0x828fa5e0
{
	m_type = RND_MATERIAL_SINGLETEXTURE;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;


}



TRndMaterial_SingleTexture::~TRndMaterial_SingleTexture() // FUNCTION: SHH 0x110ce770 // FUNCTION: SHH360 0x828fa670
{

}



void TRndMaterial_SingleTexture::LoadShaders() // FUNCTION: SHH 0x110ce790 // FUNCTION: SHH360 0x828fadc0
{
	LoadMaterialShaders("M_ST");
}




void TRndMaterial_SingleTexture::UnloadShaders() // FUNCTION: SHH 0x110cf340 // FUNCTION: SHH360 0x828fa680
{
	UnloadMaterialShaders();
}



void TRndMaterial_SingleTexture::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110cf540 // FUNCTION: SHH360 0x828fa688
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	m_diffuseMultiplier = TRndColorConvert(pData);
	m_diffuseMultiplier.a = 1.0f;

	delete[] static_cast<char*>(pParameterBlock);
}




void TRndMaterial_SingleTexture::Enable() // FUNCTION: SHH 0x110cf610 // FUNCTION: SHH360 0x828fadd0
{
	const TRndMode mode = TRndDriver::GetRenderMode();

	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL)
	{
		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier.r, 0, 1, 1);

		if (m_pTextures)
		{
			s_pLastTexture = m_pTextures[0].GetPtr();
			if (s_pLastTexture)
				SetTexture2D(0, m_pTextures[0].GetPtr(), m_pUAddressModes[0], m_pVAddressModes[0]);
			else
				SetTexture2D(0, TRndDisplayManager::m_pWhiteTexture.GetPtr(), m_pUAddressModes[0], m_pVAddressModes[0]);
		}
		else if (!m_pTextures)
		{
			s_pLastTexture = 0;
			SetTexture2D(0, TRndDisplayManager::m_pWhiteTexture.GetPtr(), RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP);
		}
	}
	else
	{
		s_pLastTexture = 0;
		TRndDriver::DisableTexture(0);
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}










void TRndMaterial_SingleTexture::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110cf860 // FUNCTION: SHH360 0x828fa718
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_SingleTexture::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110cf880 // FUNCTION: SHH360 0x828fa720
{

}



inline void TRndMaterial_SingleTexture::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x110cffb0 // FUNCTION: SHH360 0x828fbd80
{
#include "RndVisualHintProcess.hpp"
}



void TRndMaterial_SingleTexture::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110cf890 // FUNCTION: SHH360 0x828fcf60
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

















// FUNCTION: SHH 0x110cff70 ??_ETRndMaterial_SingleTexture@@UAEPAXI@Z // FUNCTION: SHH360 0x828fad60

// FUNCTION: SHH 0x110ce7b0 static LoadMaterialShaders // FUNCTION: SHH360 0x828fa728 static CreateShaderLookupTables
// FUNCTION: SHH 0x110cf350 static UnloadMaterialShaders // FUNCTION: SHH360 0x828fa378 static DeleteShaderLookupTables
// FUNCTION: SHH 0x110cf9a0 static SetMaterialShaders // FUNCTION: SHH360 0x828fa470 static EnableShaders
// FUNCTION: SHH360 0x828fa340 static GetInternalTextureStageIndex

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x828f9f10 static D3DTag_SamplerMask
// FUNCTION: SHH360 0x828f9f40 static D3DDevice_SetSamplerState_AddressU_Inline
// FUNCTION: SHH360 0x828fa280 static D3DDevice_SetPixelShaderConstantF1
// FUNCTION: SHH360 0x828fa2e0 static D3DDevice_SetVertexShaderConstantF
// FUNCTION: SHH360 0x828fa310 static D3DDevice_SetPixelShaderConstantF
