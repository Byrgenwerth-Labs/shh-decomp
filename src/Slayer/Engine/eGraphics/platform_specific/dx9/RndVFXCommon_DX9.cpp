#include "../../ViewportFX/RndVFXManager.h"
#include "RndShaderLib_DX9.h"
#include "../../Geometry/RndIMM.h"
#include "RndDriver_DX9.hpp"
#include "RndStateStack_DX9.hpp"
#ifdef _XBOX
#include "../../system/RndCameraState.hpp"
#else
#include "../../system/RndCameraState.h"
#endif
#include "../../material/RndTexture.h"

enum
{
	PIXEL_CORRECTION_OFFSET = 194,
	VFX_UV_MATRIX = 195,
	VFX_QUAD_ARRAY_SIZE = 16
};

#ifdef _XBOX
static TRndImmGeometry* s_pQuadArray[VFX_QUAD_ARRAY_SIZE] = {};
static TRndVShader* s_pVtxShader = NULL;
static TRndPShader* s_pPxlShaderCol = NULL;
static TRndPShader* s_pPxlShaderDepth = NULL;
static TRndImmGeometry* s_pQuad = NULL;
#else
static TRndVShader* s_pVtxShader;
static TRndPShader* s_pPxlShaderCol;
static TRndPShader* s_pPxlShaderDepth;
static TRndImmGeometry* s_pQuad;
static TRndImmGeometry* s_pQuadArray[VFX_QUAD_ARRAY_SIZE];
#endif












void TRndVFX::InitCommon() // FUNCTION: SHH 0x11173110 // FUNCTION: SHH360 0x82983ce0
{
	LoadShaders();
	if (!s_pQuad)
	{
		s_pQuad = TRndImmGeometry::Create(1, 4, 0, 2, static_cast<eRndCoordSystem>(0));
		if (s_pQuad)
		{
			TRndImmStream& vtx = s_pQuad->GetStream(IMMSTREAM_VERTEX);
			if (vtx.Lock(0, -1))
			{
				vtx.SetPosition(TVector(-1.0f, 1.0f, 0.0f));
				vtx.SetUV(0.0f, 0.0f);
				vtx.Next();

				vtx.SetPosition(TVector(-1.0f, -1.0f, 0.0f));
				vtx.SetUV(0.0f, 1.0f);
				vtx.Next();

				vtx.SetPosition(TVector(1.0f, 1.0f, 0.0f));
				vtx.SetUV(1.0f, 0.0f);
				vtx.Next();

				vtx.SetPosition(TVector(1.0f, -1.0f, 0.0f));
				vtx.SetUV(1.0f, 1.0f);
				vtx.Next();

				vtx.Unlock();
			}
			s_pQuad->SynchronizeForMultiThreading();
		}
	}

	for (unsigned int j = 0; j < 4; ++j)
	{
		for (unsigned int i = 0; i < 4; ++i)
		{
			s_pQuadArray[j * 4 + i] = TRndImmGeometry::Create(1, 4, 0, 2, static_cast<eRndCoordSystem>(0));
			TRndImmGeometry* pQuad = s_pQuadArray[j * 4 + i];
			if (pQuad)
			{
				TRndImmStream& vtx = pQuad->GetStream(IMMSTREAM_VERTEX);
				if (vtx.Lock(0, -1))
				{
					float PosLengthX = 0.5f;
					float PosLengthY = 0.5f;
#ifdef _XBOX
					TVector PosUpperLeft(-1.0f + i * PosLengthX, 1.0f - j * PosLengthY, 0.0f);
					TVector PosLowerRight(-1.0f + (i + 1) * PosLengthX, 1.0f - (j + 1) * PosLengthY, 0.0f);
#else
					TVector PosUpperLeft(static_cast<float>(-1.0 + i * PosLengthX), static_cast<float>(1.0 - j * PosLengthX), 0.0f);
					TVector PosLowerRight(static_cast<float>(-1.0 + (i + 1) * PosLengthX), static_cast<float>(1.0 - (j + 1) * PosLengthX), 0.0f);
#endif
					float UVLengthX = 0.25f;
					float UVLengthY = 0.25f;
					TVector UVUpperLeft(i * UVLengthX, j * UVLengthY, 0.0f);
					TVector UVLowerRight((i + 1) * UVLengthX, (j + 1) * UVLengthY, 0.0f);

					vtx.SetPosition(PosUpperLeft.x, PosUpperLeft.y, 0.0f);
					vtx.SetUV(UVUpperLeft.x, UVUpperLeft.y);
					vtx.Next();

					vtx.SetPosition(PosUpperLeft.x, PosLowerRight.y, 0.0f);
					vtx.SetUV(UVUpperLeft.x, UVLowerRight.y);
					vtx.Next();

					vtx.SetPosition(PosLowerRight.x, PosUpperLeft.y, 0.0f);
					vtx.SetUV(UVLowerRight.x, UVUpperLeft.y);
					vtx.Next();

					vtx.SetPosition(PosLowerRight.x, PosLowerRight.y, 0.0f);
					vtx.SetUV(UVLowerRight.x, UVLowerRight.y);
					vtx.Next();

					vtx.Unlock();
				}
				pQuad->SynchronizeForMultiThreading();
			}
		}
	}















































































}

void TRndVFX::DrawQuad(float minU, float minV, float maxU, float maxV) // FUNCTION: SHH 0x11173800 // FUNCTION: SHH360 0x82984a58
{
	float uScale = maxU - minU;
	float vScale = maxV - minV;
	TVector4 uvMtx[2] = {
		TVector4(uScale, 0.0f, minU, 0.0f),
		TVector4(0.0f, vScale, minV, 0.0f)
	};
	unsigned int frameWidth, frameHeight;
	TRndDriver::GetFrameBufferDimension(frameWidth, frameHeight);
	TVector4 pixelCorrectionOffset(0.0f, 0.0f, 0.0f, 0.0f);
#ifdef _XBOX
	pixelCorrectionOffset = TVector4(-1.0f / frameWidth, 1.0f / frameHeight, 0.0f, 0.0f);
#else
	pixelCorrectionOffset = TVector4(static_cast<float>(-1.0 / frameWidth), static_cast<float>(1.0 / frameHeight), 0.0f, 0.0f);
#endif
	TRndDriver::SetVertexShader(s_pVtxShader);
	TRndDriver::SetVertexShaderConstant(PIXEL_CORRECTION_OFFSET, &pixelCorrectionOffset.x, 0, 1, 1);
	TRndDriver::SetVertexShaderConstant(VFX_UV_MATRIX, &uvMtx[0].x, 0, 1, 2);
#ifdef _XBOX
	TRndDriver::DepthTest_PushAndSet(0, 0);
#else
	TRndDriver::DepthTest_Push();
	TRndDriver::DepthTest_Set(0, 0);
#endif
	static_cast<TRndRenderable*>(s_pQuad)->Render();
	TRndDriver::DepthTest_Pop();























}


void TRndVFX::DrawQuadArray(float minU, float minV, float maxU, float maxV) // FUNCTION: SHH 0x11173a40 // FUNCTION: SHH360 0x82984d10
{
	float uScale = maxU - minU;
	float vScale = maxV - minV;
	TVector4 uvMtx[2] = {
		TVector4(uScale, 0.0f, minU, 0.0f),
		TVector4(0.0f, vScale, minV, 0.0f)
	};
	unsigned int frameWidth, frameHeight;
	TRndDriver::GetFrameBufferDimension(frameWidth, frameHeight);
#ifdef _XBOX
	float pixelCorrectionOffset[4] = { -1.0f / frameWidth, 1.0f / frameHeight, 0.0f, 0.0f };
#else
	float pixelCorrectionOffset[4] = { static_cast<float>(-1.0 / frameWidth), static_cast<float>(1.0 / frameHeight), 0.0f, 0.0f };
#endif
	TRndDriver::SetVertexShader(s_pVtxShader);
	TRndDriver::SetVertexShaderConstant(PIXEL_CORRECTION_OFFSET, pixelCorrectionOffset, 0, 1, 1);
	TRndDriver::SetVertexShaderConstant(VFX_UV_MATRIX, &uvMtx[0].x, 0, 1, 2);
#ifdef _XBOX
	TRndDriver::DepthTest_PushAndSet(0, 0);
#else
	TRndDriver::DepthTest_Push();
	TRndDriver::DepthTest_Set(0, 0);
#endif
	for (unsigned int i = 0; i < VFX_QUAD_ARRAY_SIZE; ++i)
		static_cast<TRndRenderable*>(s_pQuadArray[i])->Render();
	TRndDriver::DepthTest_Pop();






















}



void TRndVFX::CopyBuffer(TRndTexture* pSrc, TRndTexture* pDest, TRectangle* pSrcRect, TRectangle* pDestRect, unsigned int rtIdx) // FUNCTION: SHH 0x11173c30 // STUB: SHH360 0x82984fc0 // Operand order differs in the inlined color and depth masks.
{
#ifdef _XBOX
	TRndPlatformDriver::PushCopyStates();
#endif
	TRndCameraState::PushCurrent(0);
	TRndCameraState::BeginContext(0, false);

	bool bAutoViewport = (pDestRect == 0);
	TRndDriver::BlendEnable_Set(0);
	TRndDriver::AlphaTestEnable_Set(0);
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);
	TRndDriver::SetVertexShader(s_pVtxShader);
	TRndDriver::SetTexture(0, pSrc);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);

	float vpWidth, vpHeight, vpX, vpY;
	if (bAutoViewport)
	{
		pDest->SetDiscardFlag();
		vpWidth = static_cast<float>(pDest->Width());
		vpHeight = static_cast<float>(pDest->Height());
		vpX = 0.0f;
		vpY = 0.0f;
	}
	else
	{
		vpWidth = pDestRect->width;
		vpHeight = pDestRect->height;
		vpX = pDestRect->x;
		vpY = pDestRect->y;
	}

	if (!(pDest->m_flags & RND_TEXTUREUSAGE_RENDERTARGET))
	{
#ifdef _XBOX
		TRndCameraState::SetRenderTarget(pDest, bAutoViewport);
#else
		TRndCameraState::SetRenderTarget(TRndFrameBuffer(pDest, true), bAutoViewport);
#endif
		TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_POINT);
		TRndDriver::SetPixelShader(s_pPxlShaderDepth);
		TRndDriver::ColorWrite_Set(0, 0);
		TRndDriver::DepthTest_Set(1, 1);
	}
	else
	{
		TRndCameraState::SetRenderTarget(TRndFrameBuffer(pDest, false), bAutoViewport);
		if ((pDestRect && pSrc->Width() == pDestRect->width && pSrc->Height() == pDestRect->height) ||
			(pSrc->Width() == pDest->Width() && pSrc->Height() == pDest->Height()))
		{
			TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_POINT);
			TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_POINT);
		}
		else
		{
			TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
			TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
		}
		TRndDriver::SetPixelShader(s_pPxlShaderCol);
		TRndDriver::ColorWrite_Set(0, 0xF);
		TRndDriver::DepthTest_Set(0, 0);
	}

	if (!bAutoViewport)
		TRndCameraState::SetViewport(*pDestRect, false, 0.0f, 1.0f);

	TVector4 uvMtx[2];
	if (pSrcRect)
	{
#ifdef _XBOX
		float fWidth = 1.0f / pSrc->Width();
		float fHeight = 1.0f / pSrc->Height();
#else
		float fWidth = static_cast<float>(1.0 / static_cast<float>(pSrc->Width()));
		float fHeight = static_cast<float>(1.0 / static_cast<float>(pSrc->Height()));
#endif
		float scaleX = pSrcRect->width * fWidth;
		float scaleY = pSrcRect->height * fHeight;
		float offsetX = pSrcRect->x * fWidth;
		float offsetY = pSrcRect->y * fHeight;
		uvMtx[0] = TVector4(scaleX, 0.0f, offsetX, 0.0f);
		uvMtx[1] = TVector4(0.0f, scaleY, offsetY, 0.0f);
	}
	else
	{
		uvMtx[0] = TVector4(1.0f, 0.0f, 0.0f, 0.0f);
		uvMtx[1] = TVector4(0.0f, 1.0f, 0.0f, 0.0f);
	}

#ifdef _XBOX
	float pixelCorrectionOffset[4] = { -1.0f / vpWidth, 1.0f / vpHeight, 0.0f, 0.0f };
#else
	float pixelCorrectionOffset[4] = { static_cast<float>(-1.0 / vpWidth), static_cast<float>(1.0 / vpHeight), 0.0f, 0.0f };
#endif
	TRndDriver::SetVertexShaderConstant(PIXEL_CORRECTION_OFFSET, pixelCorrectionOffset, 0, 1, 1);
#ifdef _XBOX
	TRndDriver::SetVertexShaderMatrix4x2(VFX_UV_MATRIX, &uvMtx[0].x, 0, 1);
#else
	TRndDriver::SetVertexShaderConstant(VFX_UV_MATRIX, &uvMtx[0].x, 0, 1, 2);
#endif
	static_cast<TRndRenderable*>(s_pQuad)->Render();
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();
#ifdef _XBOX
	TRndPlatformDriver::PopCopyStates();
#endif

































































































































}


void TRndVFX::ReleaseCommon() // FUNCTION: SHH 0x11174320 // FUNCTION: SHH360 0x82986650
{
	UnloadShaders();
	if (s_pQuad)
	{
		s_pQuad->MarkForDeletion();
		s_pQuad = 0;
	}

}

void TRndVFX::LoadShaders() // FUNCTION: SHH 0x11174350 // FUNCTION: SHH360 0x82983898
{
	if (!s_pVtxShader && !s_pPxlShaderCol && !s_pPxlShaderDepth)
	{
		s_pVtxShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_Thru");
		s_pPxlShaderCol = TRndShaderLib::GetPShaderByName("M_Common", "PS_CopyCol");
		s_pPxlShaderDepth = TRndShaderLib::GetPShaderByName("M_Common", "PS_CopyDepth");
	}




}

void TRndVFX::UnloadShaders() // FUNCTION: SHH 0x111743c0 // FUNCTION: SHH360 0x82983938
{
	if (s_pVtxShader)
	{
		TRndShaderLib::ReleaseVShader(s_pVtxShader);
		s_pVtxShader = 0;
	}
	if (s_pPxlShaderCol)
	{
		TRndShaderLib::ReleasePShader(s_pPxlShaderCol);
		s_pPxlShaderCol = 0;
	}
	if (s_pPxlShaderDepth)
	{
		TRndShaderLib::ReleasePShader(s_pPxlShaderDepth);
		s_pPxlShaderDepth = 0;
	}





}
// FUNCTION: SHH360 0x82983860 static GetInternalTextureStageIndex

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x829833d8 static D3DTag_Index
// FUNCTION: SHH360 0x82983438 static D3DTag_SamplerMask
// FUNCTION: SHH360 0x82983468 static D3DDevice_SetSamplerState_AddressU_Inline
// FUNCTION: SHH360 0x829837a8 static D3DDevice_SetVertexShaderConstantF
