#include "RndDriver_DX9.hpp"
#include "RndTextureOperator_BlendBlit.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../system/RndCameraState.hpp"
#include "../ViewportFX/RndVFXManager.h"
TRndPShader* TRndTextureOperator_BlendBlit::m_pPxlShader_TextureBlendDiffuse;
TRndPShader* TRndTextureOperator_BlendBlit::m_pPxlShader_TextureBlendAlphaMask;
TRndPShader* TRndTextureOperator_BlendBlit::m_pPxlShader_CopyColorWithMask;
#include "../platform_specific/dx9/RndStateStack_DX9.hpp"
// include: c:\slayer\pc\slayer\engine\egraphics\platform_specific\dx9
















TRndTextureOperator_BlendBlit::TRndTextureOperator_BlendBlit() : m_blitInitialized(false) // FUNCTION: SHH 0x11073ec0 // FUNCTION: SHH360 0x8288c280
{
	m_Type = RND_TEXTUREOPERATOR_BLENDBLIT;
	LoadShaders();
}



void TRndTextureOperator_BlendBlit::LoadShaders() // FUNCTION: SHH 0x11073fa0 // FUNCTION: SHH360 0x8288a138
{
	if (!m_pPxlShader_TextureBlendDiffuse)
	{
		m_pPxlShader_TextureBlendDiffuse = TRndShaderLib::GetPShaderByName("MPT_BlendBlit", "PS_BlendBlitDiffuse");
	}
	if (!m_pPxlShader_TextureBlendAlphaMask)
	{
		m_pPxlShader_TextureBlendAlphaMask = TRndShaderLib::GetPShaderByName("MPT_BlendBlit", "PS_BlendBlitAlphaMask");
	}
	if (!m_pPxlShader_CopyColorWithMask)
	{
		m_pPxlShader_CopyColorWithMask = TRndShaderLib::GetPShaderByName("MPT_BlendBlit", "PS_CopyColorWithMask");
	}
}



void TRndTextureOperator_BlendBlit::UnloadShaders() // FUNCTION: SHH 0x11074010 // FUNCTION: SHH360 0x8288a1d8
{
	if (m_pPxlShader_TextureBlendDiffuse)
	{
		TRndShaderLib::ReleasePShader(m_pPxlShader_TextureBlendDiffuse);
		m_pPxlShader_TextureBlendDiffuse = 0;
	}
	if (m_pPxlShader_TextureBlendAlphaMask)
	{
		TRndShaderLib::ReleasePShader(m_pPxlShader_TextureBlendAlphaMask);
		m_pPxlShader_TextureBlendAlphaMask = 0;
	}
	if (m_pPxlShader_CopyColorWithMask)
	{
		TRndShaderLib::ReleasePShader(m_pPxlShader_CopyColorWithMask);
		m_pPxlShader_CopyColorWithMask = 0;
	}


}



TRndTextureOperator_BlendBlit::~TRndTextureOperator_BlendBlit() // FUNCTION: SHH 0x11074080 // FUNCTION: SHH360 0x8288c1f0
{
	UnloadShaders();
}



void TRndTextureOperator_BlendBlit::SetupBlit(const TRndTextureOperator_BlendBlit::BlitInfo& blitInfo) // FUNCTION: SHH 0x110740d0 // FUNCTION: SHH360 0x8288a250
{
	m_BlitInfo = blitInfo;
	m_blitInitialized = true;
}



TRndTextureOperator* TRndTextureOperator_BlendBlit::CreateInstance() const // FUNCTION: SHH 0x11074100 // FUNCTION: SHH360 0x8288a290
{
	return 0;
}



void TRndTextureOperator_BlendBlit::CopyBufferAlphaMask(TRndTexture* pSrc, TRndTexture* pDest, TRndDynamicTextureMaskChannel colorReadMask, TRndDynamicTextureMaskChannel colorWriteMask) // FUNCTION: SHH 0x11074110 // STUB: SHH360 0x8288a918 // The color mask OR has reversed operands.
{
	TRndCameraState::PushCurrent(0);
	TRndCameraState::BeginContext(0, false);
	TRndDriver::SetTexture(0, pSrc);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);
	TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
	TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
	TRndDriver::SetPixelShader(m_pPxlShader_CopyColorWithMask);


#ifdef _XBOX
	TRndCameraState::SetRenderTarget(pDest, true);
#else
	TRndCameraState::SetRenderTarget(TRndFrameBuffer(pDest, true), true);
#endif


	TRndDriver::BlendEnable_Set(false);
	TRndDriver::AlphaTestEnable_Set(false);
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);
	TRndDriver::DepthTest_Set(false, false);

	float pixelShaderColorReadMask[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
	TRndDynamicTexture::GetPixelShaderMask(colorReadMask, pixelShaderColorReadMask);
	TRndDriver::SetPixelShaderConstant(107, pixelShaderColorReadMask, 0, 1, 1);
	unsigned int driverColorWriteMask = 0;
	TRndDynamicTexture::GetDriverMask(colorWriteMask, driverColorWriteMask);
	TRndDriver::ColorWrite_Set(0, driverColorWriteMask);

	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();







}

void TRndTextureOperator_BlendBlit::Execute() // FUNCTION: SHH 0x11074320 // FUNCTION: SHH360 0x8288b330
{
	ASSERTMSG(m_blitInitialized == TRUE, "You need to setup the blit before calling execute!");


	TRndCameraState::PushCurrent(0);
	TRndCameraState::BeginContext(0, false);


	TRndTexture* pRenderTarget = m_BlitInfo.PtrResultRenderTarget->GetTexture();
	TRndTexture* pSrcTexture = m_BlitInfo.PtrSrcReadTexture->GetTexture();
	TRndTexture* pDstTexture = m_BlitInfo.PtrDestReadTexture->GetTexture();


	if (m_BlitInfo.AlphaMaskBlit)
	{

		CopyBufferAlphaMask(pDstTexture, pRenderTarget, m_BlitInfo.DestinationReadMask, m_BlitInfo.ResultRenderWriteMask);
	}
	else
	{

		TRndVFX::CopyBuffer(pDstTexture, pRenderTarget, 0, 0, 0);
	}


	TRndDriver::SetTexture(0, pSrcTexture);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_POINT);
	TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_POINT);
	TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);

	TRndDriver::SetTexture(1, pDstTexture);
	TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(1, RND_SMP_MAGFILTER, D3DTEXF_POINT);
	TRndDriver::SetSamplerState(1, RND_SMP_MINFILTER, D3DTEXF_POINT);
	TRndDriver::SetSamplerState(1, RND_SMP_MIPFILTER, D3DTEXF_NONE);




	if (m_BlitInfo.AlphaMaskBlit)
	{
		TRndDriver::SetPixelShader(m_pPxlShader_TextureBlendAlphaMask);
	}
	else
	{
		TRndDriver::SetPixelShader(m_pPxlShader_TextureBlendDiffuse);
	}

	float uvOffsets[4];
	{

		const TRectangle* pSrcRect = &m_BlitInfo.Source;
		const TRectangle* pDstRect = &m_BlitInfo.Destination;

		uvOffsets[0] = pSrcRect->x;
		uvOffsets[1] = pSrcRect->y;

		uvOffsets[2] = pDstRect->x;
		uvOffsets[3] = pDstRect->y;
	}

	float uvScale[2];
	{


		const TRectangle* pSrcRect = &m_BlitInfo.Source;
		const TRectangle* pDstRect = &m_BlitInfo.Destination;



		uvScale[0] = pSrcRect->width / pDstRect->width;
		uvScale[1] = pSrcRect->height / pDstRect->height;
	}


	TRndDriver::SetPixelShaderConstant(104, &m_BlitInfo.BlendAmount, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(105, uvOffsets, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(106, uvScale, 0, 1, 1);


#ifdef _XBOX
	TRndCameraState::SetRenderTarget(pRenderTarget, false);
#else
	TRndCameraState::SetRenderTarget(TRndFrameBuffer(pRenderTarget, true), false);
#endif


	TRndDriver::BlendEnable_Set(false);
	TRndDriver::AlphaTestEnable_Set(false);
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);
	TRndDriver::DepthTest_Set(false, false);


	unsigned int driverResultRenderWriteMask = 0xf;
	if (m_BlitInfo.AlphaMaskBlit)
	{

		TRndDynamicTexture::GetDriverMask(m_BlitInfo.ResultRenderWriteMask, driverResultRenderWriteMask);
	}
	TRndDriver::ColorWrite_Set(0, driverResultRenderWriteMask);


	if (m_BlitInfo.AlphaMaskBlit)
	{
		float pixelShaderColorSrcReadMask[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
		TRndDynamicTexture::GetPixelShaderMask(m_BlitInfo.SourceReadMask, pixelShaderColorSrcReadMask);
		TRndDriver::SetPixelShaderConstant(107, pixelShaderColorSrcReadMask, 0, 1, 1);

		float pixelShaderColorDstReadMask[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
		TRndDynamicTexture::GetPixelShaderMask(m_BlitInfo.DestinationReadMask, pixelShaderColorDstReadMask);
		TRndDriver::SetPixelShaderConstant(108, pixelShaderColorDstReadMask, 0, 1, 1);
	}




	TRectangle destRect(m_BlitInfo.Destination);

	destRect.x *= pRenderTarget->Width();
	destRect.width *= pRenderTarget->Width();
	destRect.y *= pRenderTarget->Height();
	destRect.height *= pRenderTarget->Height();
	TRndCameraState::SetViewport(destRect, false, 0.0f, 1.0f);


	{

		const TRectangle* pDstRect = &m_BlitInfo.Destination;
		TRndVFX::DrawQuad(pDstRect->x, pDstRect->y, pDstRect->x + pDstRect->width, pDstRect->y + pDstRect->height);
	}


	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();
}




















































































// Compiler-generated in this object:
// FUNCTION: SHH 0x11074d50 ??_GTRndTextureOperator@@UAEPAXI@Z // FUNCTION: SHH360 0x8288c180
// FUNCTION: SHH 0x11074d90 ??_GTRndTextureOperator_BlendBlit@@UAEPAXI@Z // FUNCTION: SHH360 0x8288c2f8

// Header-owned functions emitted by this unit.
// FUNCTION: SHH 0x11074c50 ??1TRndTextureOperator@@UAE@XZ // FUNCTION: SHH360 0x8288c130
// FUNCTION: SHH 0x11074cf0 ??1TRndTextureProcedureDataList@@QAE@XZ // FUNCTION: SHH360 0x8288c0f8
// FUNCTION: SHH 0x11075c30 ??1?$TSList@PAUTRndTextureProcedureData@@@@QAE@XZ // FUNCTION: SHH360 0x8288c0f0

// FUNCTION: SHH 0x11074dd0 ??0TRenderTarget@TRndFrameBuffer@@QAE@XZ // FUNCTION: SHH360 0x82889880
// FUNCTION: SHH 0x11074e00 ?Clear@TRndFrameBuffer@@QAEXXZ // FUNCTION: SHH360 0x82889890
// FUNCTION: SHH 0x11074e90 ?PushCurrent@TRndCameraState@@SAXPAUTRndCameraBase@@@Z // FUNCTION: SHH360 0x828898d0
// FUNCTION: SHH 0x11074f10 ?PopCurrent@TRndCameraState@@SAXXZ // FUNCTION: SHH360 0x82889958
// FUNCTION: SHH 0x11074f80 ?SetRenderTarget@TRndCameraState@@SAXABUTRndFrameBuffer@@_N@Z // FUNCTION: SHH360 0x8288a3f0
// FUNCTION: SHH 0x11075120 ?SetViewport@TRndCameraState@@SAXABUTRectangle@@_NMM@Z // FUNCTION: SHH360 0x828899c8

// FUNCTION: SHH 0x11075420 ?SetRenderTarget@TRndFrameBuffer@@QAEXIPAUTRndTexture@@IW4eRndCubeFaceID@@_N@Z // FUNCTION: SHH360 0x82889b68
// FUNCTION: SHH 0x11075540 ?SetPixelShaderConstant@TRndDriver@@SAXIPBMHHH@Z
// FUNCTION: SHH 0x110755a0 ?GetFrameBufferDimension@TRndDriver@@SA_NAAI0@Z // FUNCTION: SHH360 0x82889ce8
// FUNCTION: SHH 0x11075630 ?SetFrameBuffer@TRndDriver@@CAXABUTRndFrameBuffer@@@Z // FUNCTION: SHH360 0x82889d40
// FUNCTION: SHH 0x11075a10 ?StencilTestEnable_Set@TRndDriver@@SAXI@Z // FUNCTION: SHH360 0x82889ae0
// FUNCTION: SHH 0x11075af0 ?SetPixelShader@TRndDriver@@SAXPAUTRndPShader@@@Z // FUNCTION: SHH360 0x8288a0c8
// FUNCTION: SHH 0x11075b60 ??0TRectangle@@QAE@ABU0@@Z

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x828897e8 ?SetRenderTarget@D3DDevice@@QAAJKPAUD3DSurface@@@Z
// FUNCTION: SHH360 0x82889810 ?SetDepthStencilSurface@D3DDevice@@QAAJPAUD3DSurface@@@Z
// FUNCTION: SHH360 0x82889838 ?SetPixelShader@D3DDevice@@QAAJPAUD3DPixelShader@@@Z
// FUNCTION: SHH360 0x82889860 ?GetPlatformSpecific@TRndTexture@@QBAABUTRndTexture_PlatformSpecific@@XZ
// FUNCTION: SHH360 0x82889870 ?Clear@TRenderTarget@TRndFrameBuffer@@QAAXXZ
// FUNCTION: SHH360 0x8288a110 ??0BlitInfo@TRndTextureOperator_BlendBlit@@QAA@XZ
// FUNCTION: SHH360 0x8288a298 ??0?$TSList@PAUTRndTextureProcedureData@@@@QAA@XZ
// FUNCTION: SHH360 0x8288c1e0 ??0TRndTextureProcedureDataList@@QAA@XZ
// FUNCTION: SHH360 0x8288c258 ??0TRndTextureOperator@@QAA@XZ
// FUNCTION: SHH360 0x82889cb0 static GetInternalTextureStageIndex

// FUNCTION: SHH360 0x828893e8 static D3DTag_Index
// FUNCTION: SHH360 0x82889448 static D3DTag_SamplerMask
// FUNCTION: SHH360 0x82889478 static D3DDevice_SetSamplerState_AddressU_Inline
// FUNCTION: SHH360 0x828897b8 static D3DDevice_SetPixelShaderConstantF
