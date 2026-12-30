#ifndef RNDDRIVER_DX9_HPP
#define RNDDRIVER_DX9_HPP
#include "../../RndAccess.h"
#include "RndDriver_DX9.h"
#include "RndShaderLib_DX9.h"
#include "RndResource_DX9.h"
#ifdef _XBOX
#include "../../material/RndTexture.hpp"
#include "../../ViewportFX/RndVFXManager.h"
#include "StdMathVector.h"
#include <xtl.h>
#else
#include "../../material/RndTexture.h"
#include <d3d9.h>
#endif


extern IDirect3D9* gpD3D;

#include "../../system/rndDeviceManager.h"
extern D3DPRESENT_PARAMETERS gD3DPresentParams;


RND_FORCEINLINE void TRndDriver::BeginScene(bool bEnableAntiAliasing) // STUB: SHH360 0x82962180 // The standalone Xbox body still saves the link register.
{
	if (TRndPlatformDriver::m_sceneDepth == 0)
	{
		m_bRenderingScene = true;
		gpD3DDevice->BeginScene();
	}
	TRndPlatformDriver::m_sceneDepth++;

	enum { FRAMEBUFFER_ANTIALIASING = 0x20 };
	TRndPlatformDriver::m_frameBufferFlags |= FRAMEBUFFER_ANTIALIASING;
	TRndPlatformDriver::m_bAllowAntiAliasing = bEnableAntiAliasing;
	m_currentRenderMode = RND_MODE_NORMAL;
#ifdef _XBOX
	TVector4 offset(0.0f, 0.0f, 0.0f, 0.0f);
	SetPixelShaderConstant(m_vposShaderConstantOffset, &offset.x, 0, 1, 1);
#endif
}

RND_FORCEINLINE void TRndDriver::EnableClipPlane(unsigned int planeID, const TVector4& plane) // FUNCTION: SHH360 0x829618d8 ?EnableClipPlane@TRndDriver@@SAXIABUTVector4@@@Z
{
	TRndPlatformDriver::m_clipPlaneFlags |= 1 << planeID;
	gpD3DDevice->SetRenderState(D3DRS_CLIPPLANEENABLE, TRndPlatformDriver::m_clipPlaneFlags);
	gpD3DDevice->SetClipPlane(planeID, reinterpret_cast<const float*>(&plane));
}

inline void TRndDriver::DisableClipPlane(unsigned int planeID) // FUNCTION: SHH360 0x82961928 ?DisableClipPlane@TRndDriver@@SAXI@Z
{
	TRndPlatformDriver::m_clipPlaneFlags &= ~(1 << planeID);
	gpD3DDevice->SetRenderState(D3DRS_CLIPPLANEENABLE, TRndPlatformDriver::m_clipPlaneFlags);
}

inline void TRndDriver::SetInvertCulling(bool invert) // FUNCTION: SHH360 0x82961890 ?SetInvertCulling@TRndDriver@@SAX_N@Z
{
	TRndPlatformDriver::m_invertCulling = invert;
}





























// The sampler cache index of a texture stage: the vertex texture stages follow the pixel stages. The X360 PDB
// homes both stage helpers here as file statics (rnddriver_dx9.hpp:182 and 198).
static inline unsigned int GetInternalTextureStageIndex(unsigned int samplerStage)
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000, NUM_PIXEL_TEXTURE_STAGES = 16 };
	unsigned int stageIndex = samplerStage;
	if (samplerStage & VERTEX_TEXTURE_STAGE)
	{
		stageIndex = samplerStage & ~VERTEX_TEXTURE_STAGE;
		stageIndex += NUM_PIXEL_TEXTURE_STAGES;
	}
	return stageIndex;
}

// The Direct3D sampler of a texture stage: a vertex texture stage maps through the table.
static inline unsigned int GetDriverTextureStageIndex(unsigned int samplerStage)
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000 };
	static unsigned int driverStageIndices[4] = { D3DVERTEXTEXTURESAMPLER0, D3DVERTEXTEXTURESAMPLER1, D3DVERTEXTEXTURESAMPLER2, D3DVERTEXTEXTURESAMPLER3 };
	unsigned int stageIndex = samplerStage;
	if ((samplerStage & VERTEX_TEXTURE_STAGE) != 0)
		stageIndex = driverStageIndices[samplerStage & ~VERTEX_TEXTURE_STAGE];
	return stageIndex;
}

RND_FORCEINLINE void TRndDriver::SetTexture(unsigned int samplerStage, TRndTexture* pTexture) // FUNCTION: SHH 0x11067320 // FUNCTION: SHH360 0x82877d88
{
	TRndPlatformDriver::m_samplers[GetInternalTextureStageIndex(samplerStage)].m_pTexture = pTexture;

	if (pTexture)
	{
		pTexture->CalculateCurrentFrame();
#ifdef _XBOX
		pTexture->m_platformSpecific.SetActiveHandle(pTexture->m_curFrame);
		if ((pTexture->m_flags & (RND_TEXTUREUSAGE_RENDERTARGET_BOUND | RND_TEXTUREUSAGE_CANRESOLVE)) &&
			!(pTexture->m_flags & RND_TEXTUREUSAGE_DISABLEAUTOFLUSH))
			TRndPlatformDriver::AttemptResolve(pTexture, pTexture, 0, 0);
		gpD3DDevice->SetTexture(GetDriverTextureStageIndex(samplerStage), pTexture->m_platformSpecific.m_ActivepDX9Handle->GetResource());
#else
		if (pTexture->m_platformSpecific.m_pDX9Handle)
			pTexture->m_platformSpecific.m_ActivepDX9Handle = pTexture->m_platformSpecific.m_pDX9Handle[pTexture->m_curFrame];
		gpD3DDevice->SetTexture(GetDriverTextureStageIndex(samplerStage), pTexture->m_platformSpecific.m_ActivepDX9Handle);
#endif
		return;
	}
	gpD3DDevice->SetTexture(GetDriverTextureStageIndex(samplerStage), 0);
}

RND_FORCEINLINE void TRndDriver::SetDepthTexture(unsigned int samplerStage, TRndTexture* pTexture, bool bPS3UseRawTexture) // FUNCTION: SHH 0x1109cc80 // FUNCTION: SHH360 0x828bac68
{
	SetTexture(samplerStage, pTexture);
	if (pTexture)
	{
		SetSamplerState(samplerStage, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		SetSamplerState(samplerStage, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		SetSamplerState(samplerStage, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		SetSamplerState(samplerStage, RND_SMP_MINFILTER, D3DTEXF_POINT);
		SetSamplerState(samplerStage, RND_SMP_MIPFILTER, D3DTEXF_NONE);
	}
}

RND_FORCEINLINE void TRndDriver::DisableTexture(unsigned int stage) // FUNCTION: SHH 0x110684c0 // FUNCTION: SHH360 0x82877f98
{
	TRndPlatformDriver::m_samplers[GetInternalTextureStageIndex(stage)].m_pTexture = 0;
	gpD3DDevice->SetTexture(GetDriverTextureStageIndex(stage), 0);
}

RND_FORCEINLINE void TRndDriver::SetSamplerState(unsigned int samplerStage, TRndSamplerState samplerState, int stateVal) // FUNCTION: SHH 0x11068330 // FUNCTION: SHH360 0x82877ef8
{
	enum { SAMPLER_STATE_INDEX_MASK = 0xF, SAMPLER_STATE_D3D_SHIFT = 4 };
	TRndSampler& sampler = TRndPlatformDriver::m_samplers[GetInternalTextureStageIndex(samplerStage)];
	unsigned int& currentVal = sampler.m_state[samplerState & SAMPLER_STATE_INDEX_MASK];
	if (currentVal != stateVal)
	{
		currentVal = stateVal;
		gpD3DDevice->SetSamplerState(GetDriverTextureStageIndex(samplerStage), D3DSAMPLERSTATETYPE(samplerState >> SAMPLER_STATE_D3D_SHIFT), stateVal);
	}
}









inline void TRndDriver::SetVertexTexture(unsigned int stage, TRndTexture* pTexture) // FUNCTION: SHH360 0x828985c8
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000 };
	SetTexture(stage | VERTEX_TEXTURE_STAGE, pTexture);
}
RND_FORCEINLINE void TRndDriver::SetVertexShaderConstant(const unsigned int registerID, const float* pConstantData,
	const int offset, const int count, const int elementSize) // FUNCTION: SHH 0x110765c0 // FUNCTION: SHH360 0x82877c80
{
	const int registerOffset = offset * elementSize;
	const int registerCount = count * elementSize;
	gpD3DDevice->SetVertexShaderConstantF(registerID + registerOffset, pConstantData, registerCount);
}

RND_FORCEINLINE void TRndDriver::SetPixelShaderConstant(const unsigned int registerID, const float* pConstantData,
	const int offset, const int count, const int elementSize)
{
	const int registerOffset = offset * elementSize;
	const int registerCount = count * elementSize;
	gpD3DDevice->SetPixelShaderConstantF(registerID + registerOffset, pConstantData, registerCount);
}

RND_FORCEINLINE void TRndDriver::EndScene() // FUNCTION: SHH 0x11145bc0 // FUNCTION: SHH360 0x829619c0
{
	if (--TRndPlatformDriver::m_sceneDepth == 0)
	{
		gpD3DDevice->SetIndices(0);
		for (unsigned int i = 0; i < 8; ++i)
			gpD3DDevice->SetStreamSource(i, 0, 0, 0);
		TRndPlatformDriver::m_pVtxDecl = 0;
		TRndPlatformDriver::m_pVShader = 0;
		gpD3DDevice->SetVertexShader(0);
		TRndPlatformDriver::m_pPShader = 0;
		gpD3DDevice->SetPixelShader(0);
#ifndef _XBOX
		gpD3DDevice->SetVertexDeclaration(0);
#endif
		m_bRenderingScene = false;
		gpD3DDevice->EndScene();
	}

	enum { FRAMEBUFFER_ANTIALIASING = 0x20, VERTEX_TEXTURE_STAGE = 0x80000000 };
	TRndPlatformDriver::m_frameBufferFlags &= ~FRAMEBUFFER_ANTIALIASING;
	TRndPlatformDriver::m_bAllowAntiAliasing = false;
	for (int j = 0; j < 16; ++j)
		DisableTexture(j);
	for (int k = 0; k < 4; ++k)
		DisableTexture(k | VERTEX_TEXTURE_STAGE);
#ifdef _XBOX
	gpD3DDevice->InsertFence();
#endif
}

inline void TRndDriver::EnqueueGammaRampChange(const TRndGammaRamp& ramp)
{
	TRndPlatformDriver::m_lastGammaRamp = ramp;
	TRndPlatformDriver::m_gammaRampChanged = true;
}

RND_FORCEINLINE void TRndDriver::SetPixelShader(TRndPShader* pPShader)
{
	if (TRndPlatformDriver::m_pPShader != pPShader)
	{
		TRndPlatformDriver::m_pPShader = pPShader;
		if (pPShader)
			gpD3DDevice->SetPixelShader(pPShader->m_pDX9Handle);
		else
			gpD3DDevice->SetPixelShader(0);
	}
}

RND_FORCEINLINE void TRndFrameBuffer::SetRenderTarget(unsigned int idx, TRndTexture* pTexture, unsigned int mipLevel,
	eRndCubeFaceID faceID, bool bUseBoundDepth)
{
	if (pTexture)
	{
		if (idx == 0)
		{
			if (pTexture->m_flags & 2)
			{
				m_bufferSetFlags |= (1 << idx);
				m_buffer[0].m_pTexture = pTexture;
				m_buffer[0].m_mipLevel = (unsigned short)mipLevel;
				m_buffer[0].m_faceID = (unsigned short)faceID;
			}
			if ((pTexture->m_flags & 4) && bUseBoundDepth)
			{
				TRndTexture* pDepth;
				if (pTexture->m_pSharedDepth)
					pDepth = pTexture->m_pSharedDepth;
				else
					pDepth = pTexture;
				SetRenderTarget(4, pDepth, 0, RND_CUBEFACE_FIRST, true);
			}
		}
		else
		{
			m_bufferSetFlags |= (1 << idx);
			m_buffer[idx].m_pTexture = pTexture;
			m_buffer[idx].m_mipLevel = (unsigned short)mipLevel;
			m_buffer[idx].m_faceID = (unsigned short)faceID;
		}
#ifdef _XBOX
		TRndTexture* pTarget = m_buffer[idx].m_pTexture;
		if (pTarget && !(pTarget->m_flags & (RND_TEXTUREUSAGE_CANRESOLVE | RND_TEXTUREUSAGE_DISABLEAUTOFLUSH | RND_TEXTUREUSAGE_DISCARD))
			&& (pTarget->m_flags & RND_TEXTUREUSAGE_RENDERTARGET_CACHED) && !pTarget->GetPlatformSpecific().m_pEDRAMLocation)
		{
			TRndVFX::CopyBuffer(pTarget, pTarget, NULL, NULL, 0);
			pTarget->m_flags |= RND_TEXTUREUSAGE_RENDERTARGET_CACHED;
			TRndPlatformDriver::ClearFrameBufferDirtyFlag(idx);
		}
#endif
	}
}

#include "RndStateStack_DX9.hpp"

RND_FORCEINLINE bool TRndDriver::GetFrameBufferDimension(unsigned int& width, unsigned int& height)
{
	TRndTexture* pTex = TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_pTexture ? TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_pTexture : TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture;
	if (pTex)
	{
		width = pTex->Width() >> TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_mipLevel;
		height = pTex->Height() >> TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_mipLevel;
		return true;
	}
	return false;
}

RND_FORCEINLINE void TRndDriver::SetFrameBuffer(const TRndFrameBuffer& newFrameBuffer)
{

	unsigned int colorMaskBit = 1;
	TRndPlatformDriver::m_depthEnableMask = 0;
	TRndPlatformDriver::m_colourEnableMask = 0;
#ifdef _XBOX
	TRndPlatformDriver::AllocateEDRAMForRenderTargets(newFrameBuffer);
#endif

	for (unsigned int rtIdx = 0; rtIdx < 4; ++rtIdx)
	{
		const TRndFrameBuffer::TRenderTarget& renderTarget = newFrameBuffer.m_buffer[rtIdx];
		TRndTexture* pTexture = renderTarget.m_pTexture;
#ifndef _XBOX
		IDirect3DSurface9* pColorSurface = 0;
		IDirect3DSurface9* pOldColorSurface = 0;
		TRndFrameBuffer::TRenderTarget& oldTarget = TRndPlatformDriver::m_frameBuffer.m_buffer[rtIdx];
		TRndTexture* pOldTexture = oldTarget.m_pTexture;
		if (pOldTexture && (pOldTexture->m_dimensionType == ST_TEXTUREDIMENSION_CUBE || oldTarget.m_mipLevel > 0))
		{
			gpD3DDevice->GetRenderTarget(rtIdx, &pOldColorSurface);
		}

		if (pTexture)
		{
			if (pTexture->m_dimensionType == ST_TEXTUREDIMENSION_CUBE)
			{
				((IDirect3DCubeTexture9*)pTexture->GetPlatformSpecific().m_ActivepDX9Handle)->GetCubeMapSurface((D3DCUBEMAP_FACES)renderTarget.m_faceID, 0, &pColorSurface);
			}
			else if (renderTarget.m_mipLevel > 0)
			{
				((IDirect3DTexture9*)pTexture->GetPlatformSpecific().m_ActivepDX9Handle)->GetSurfaceLevel(renderTarget.m_mipLevel, &pColorSurface);
			}
			else
			{
				pColorSurface = pTexture->m_platformSpecific.m_pDX9ColorSurfaceHandle;
			}
		}
#else
		IDirect3DSurface9* pColorSurface = pTexture ? pTexture->GetPlatformSpecific().m_pRenderTargetSurfaceHandle : NULL;


#endif
		if (pColorSurface)
		{
#ifdef _XBOX
			ASSERTMSG(pTexture->m_flags & RND_TEXTUREUSAGE_COLORBUFFER, "Render target is not a color buffer!");
#else




			ASSERTMSG(pTexture->m_flags & RND_TEXTUREUSAGE_COLORBUFFER, "Render target is not a color buffer!");
#endif
			gpD3DDevice->SetRenderTarget(rtIdx, pColorSurface);
			TRndPlatformDriver::m_colourEnableMask |= colorMaskBit;
		}
#ifdef _XBOX
		else
		{
			gpD3DDevice->SetRenderTarget(rtIdx, NULL);
		}
#else
		if (pOldColorSurface)
			pOldColorSurface->Release();
#endif
		ColorWrite_Set(rtIdx, Current(RND_STID_REQUESTED_COLORWRITEENABLE0 + rtIdx).iValue);
		colorMaskBit <<= 1;
	}
	TRndPlatformDriver::m_frameBuffer = newFrameBuffer;
	TRndTexture* pDepthTexture = TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture;
	if (pDepthTexture)
	{
#ifdef _XBOX
		gpD3DDevice->SetDepthStencilSurface(pDepthTexture->m_platformSpecific.m_pRenderTargetSurfaceHandle);
#else
		gpD3DDevice->SetDepthStencilSurface(pDepthTexture->m_platformSpecific.m_pDX9DepthSurfaceHandle);
#endif
		TRndPlatformDriver::m_depthEnableMask = ~0U;
	}
	else
	{
		gpD3DDevice->SetDepthStencilSurface(0);
		TRndPlatformDriver::m_depthEnableMask = 0;
	}
	DepthTest_Set(Current(RND_STID_REQUESTED_ZTESTENABLE).iValue, Current(RND_STID_REQUESTED_ZWRITEENABLE).iValue);
	StencilTestEnable_Set(Current(RND_STID_REQUESTED_STENCILENABLE).iValue);
}





RND_FORCEINLINE void TRndDriver::SetVertexShader(TRndVShader* pVShader)
{
	if (TRndPlatformDriver::m_pVShader != pVShader)
	{
		TRndPlatformDriver::m_pVShader = pVShader;
		if (pVShader)
			gpD3DDevice->SetVertexShader(pVShader->m_pDX9Handle);
		else
			gpD3DDevice->SetVertexShader(0);
	}
}
inline void TRndDriver::SetViewport(const int x, const int y, const int width, const int height, const float minz, const float maxz) // FUNCTION: SHH360 0x82961950 ?SetViewport@TRndDriver@@CAXHHHHMM@Z
{
	TRndPlatformDriver::m_currentViewport.MinZ = minz;
	TRndPlatformDriver::m_currentViewport.MaxZ = maxz;
	TRndPlatformDriver::m_currentViewport.X = x;
	TRndPlatformDriver::m_currentViewport.Y = y;
	TRndPlatformDriver::m_currentViewport.Width = width;
	TRndPlatformDriver::m_currentViewport.Height = height;
	gpD3DDevice->SetViewport(&TRndPlatformDriver::m_currentViewport);
}
inline void TRndDriver::SetScissor(const int x, const int y, const int width, const int height) // FUNCTION: SHH360 0x82961988 ?SetScissor@TRndDriver@@CAXHHHH@Z
{
	TRndPlatformDriver::m_currentScissor.left = x;
	TRndPlatformDriver::m_currentScissor.top = y;
	TRndPlatformDriver::m_currentScissor.right = x + width;
	TRndPlatformDriver::m_currentScissor.bottom = y + height;
	gpD3DDevice->SetScissorRect(&TRndPlatformDriver::m_currentScissor);
}
#ifdef _XBOX
RND_FORCEINLINE void TRndDriver::SetStreamSource(const unsigned char streamNum, D3DVertexBuffer* pVB, unsigned int offset, unsigned short stride)
{
	gpD3DDevice->SetStreamSource(streamNum, pVB, offset, stride);
}
inline void TRndDriver::SetIndices(D3DIndexBuffer* handle, TRndIndexStride idxType)
{
	gpD3DDevice->SetIndices(handle);
}
#else
inline void TRndDriver::SetStreamSource(const unsigned char streamNum, TRndVertexBufferResource* pVB, unsigned int offset, unsigned short stride)
{
	gpD3DDevice->SetStreamSource(streamNum, pVB ? pVB->GetBuffer() : 0, offset, stride);
}
inline void TRndDriver::SetStreamSourceFreq(const unsigned char streamNum, unsigned int freq)
{
	gpD3DDevice->SetStreamSourceFreq(streamNum, freq);
}
inline void TRndDriver::SetIndices(TRndIndexBufferResource* pIB)
{
	gpD3DDevice->SetIndices(pIB ? pIB->GetBuffer() : 0);
}
#endif
inline void TRndDriver::SetVertexDeclaration(IDirect3DVertexDeclaration9* pVtxDecl) // FUNCTION: SHH360 0x8285ef60 ?SetVertexDeclaration@TRndDriver@@SAXPAUD3DVertexDeclaration@@@Z
{
	if (TRndPlatformDriver::m_pVtxDecl != pVtxDecl)
	{
		TRndPlatformDriver::m_pVtxDecl = pVtxDecl;
		gpD3DDevice->SetVertexDeclaration(pVtxDecl);
	}
}
#ifdef _XBOX
__forceinline void TRndDriver::DrawPrimitive(TRndPrimitiveType primType, int offset, int count)
{
	TRndPlatformDriver::m_frameBufferFlags |= TRndPlatformDriver::m_frameBufferWriteable;
	gpD3DDevice->DrawPrimitive(static_cast<D3DPRIMITIVETYPE>(primType), offset, count);
}
__forceinline void TRndDriver::DrawIndexedPrimitive(TRndPrimitiveType primType, unsigned int baseVertex, unsigned int minVertex, unsigned int maxVertex, unsigned int startIdx, int count)
{
	TRndPlatformDriver::m_frameBufferFlags |= TRndPlatformDriver::m_frameBufferWriteable;
	gpD3DDevice->DrawIndexedPrimitive(static_cast<D3DPRIMITIVETYPE>(primType), baseVertex, minVertex, maxVertex, startIdx, count);
}









inline unsigned int TRndDriver::InsertFence() // FUNCTION: SHH360 0x8293fe80
{

	if (!m_bTiledRendering)
		return gpD3DDevice->InsertFence();

	return 0;

}
#else
inline void TRndDriver::DrawPrimitive(unsigned int primType, unsigned int startVertex, unsigned int primCount)
{
	TRndPlatformDriver::m_frameBufferFlags |= TRndPlatformDriver::m_frameBufferWriteable;
	gpD3DDevice->DrawPrimitive(static_cast<D3DPRIMITIVETYPE>(primType), startVertex, primCount);
}
inline void TRndDriver::DrawIndexedPrimitive(unsigned int primType, int baseVertexIndex, unsigned int minVertexIndex, unsigned int numVertices, unsigned int startIndex, unsigned int primCount)
{
	TRndPlatformDriver::m_frameBufferFlags |= TRndPlatformDriver::m_frameBufferWriteable;
	gpD3DDevice->DrawIndexedPrimitive(static_cast<D3DPRIMITIVETYPE>(primType), baseVertexIndex, minVertexIndex, numVertices, startIndex, primCount);
}
#endif

#ifdef _XBOX
inline void TRndDriver::BlockOnFence(unsigned int fenceId) // FUNCTION: SHH360 0x8293fea8
{
	gpD3DDevice->BlockOnFence(fenceId);
}
#endif



























inline void TRndDriver::ApplyQueuedGammaChangeIfAny() // FUNCTION: SHH 0x1116e900 // STUB: SHH360 0x82981660
{
	if (!TRndPlatformDriver::m_gammaRampChanged)
		return;
	D3DGAMMARAMP d3dRamp;
	for (int i = 0; i < 256; ++i)
	{
		d3dRamp.red[i] = TRndPlatformDriver::m_lastGammaRamp.m_red[i >> 1].m_base;
		d3dRamp.green[i] = TRndPlatformDriver::m_lastGammaRamp.m_green[i >> 1].m_base;
		d3dRamp.blue[i] = TRndPlatformDriver::m_lastGammaRamp.m_blue[i >> 1].m_base;
	}
	gpD3DDevice->SetGammaRamp(0, 0, &d3dRamp);
	Log(TString("TRndDriver::ApplyQueuedGammaChangeIfAny: new gamma ramp set from gamma=%0.2f.", TRndPlatformDriver::m_lastGammaRamp.GetGeneratedFromGamma()));
	TRndPlatformDriver::m_gammaRampChanged = false;
}

inline TRndTexture* TRndDriver::GetTexture(unsigned int samplerStage) // FUNCTION: SHH360 0x828b5010 ?GetTexture@TRndDriver@@SAPAUTRndTexture@@I@Z
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000, NUM_PIXEL_TEXTURE_STAGES = 16 };
	unsigned int cacheIndex = samplerStage;
	if (samplerStage & VERTEX_TEXTURE_STAGE)
	{
		cacheIndex = samplerStage & ~VERTEX_TEXTURE_STAGE;
		cacheIndex += NUM_PIXEL_TEXTURE_STAGES;
	}
	return TRndPlatformDriver::m_samplers[cacheIndex].m_pTexture;
}

inline void TRndDriver::DisableVertexTexture(unsigned int stage) // FUNCTION: SHH360 0x828b5040 ?DisableVertexTexture@TRndDriver@@SAXI@Z
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000 };
	DisableTexture(stage | VERTEX_TEXTURE_STAGE);
}

inline void TRndDriver::SetVertexSamplerState(unsigned int samplerStage, TRndSamplerState samplerState, int stateVal) // FUNCTION: SHH360 0x828b50b0
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000 };
	SetSamplerState(samplerStage | VERTEX_TEXTURE_STAGE, samplerState, stateVal);
}











RND_FORCEINLINE unsigned int TRndDriver::GetNewQueryIndex() // FUNCTION: SHH 0x1113f4f0 // FUNCTION: SHH360 0x82956810
{
	unsigned short queryIndex = TRndPlatformDriver::m_queryIndex;

#ifdef _XBOX
	ASSERTMSG(queryIndex < RND_MAX_QUERIES, "Out of queries!");
#else
	// The PC driver records this check at line 602, the Xbox driver at 588.











	ASSERTMSG(queryIndex < RND_MAX_QUERIES, "Out of queries!");
#endif
	TRndPlatformDriver::m_queryIndex++;
	return queryIndex;
}




#include "../../../../Standard/StdColor.h"
RND_FORCEINLINE void TRndDriver::ClearFrameBuffer(unsigned int clearFlags, TColor color, float depth, unsigned int stencil)
{
	unsigned int d3dFlags = 0;
	unsigned int dirtyFlags = 0;
	if ((clearFlags & 1) && TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_pTexture && (TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_pTexture->m_flags & 2))
	{
#ifdef _XBOX
		d3dFlags |= D3DCLEAR_TARGET0;
#else
		d3dFlags |= D3DCLEAR_TARGET;
#endif
		dirtyFlags |= 1;
		TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_pTexture->m_flags &= ~0x40;
	}
	if ((clearFlags & 2) && TRndPlatformDriver::m_frameBuffer.m_buffer[1].m_pTexture && (TRndPlatformDriver::m_frameBuffer.m_buffer[1].m_pTexture->m_flags & 2))
	{
#ifdef _XBOX
		d3dFlags |= D3DCLEAR_TARGET1;
#else
		d3dFlags |= D3DCLEAR_TARGET;
#endif
		dirtyFlags |= 2;
		TRndPlatformDriver::m_frameBuffer.m_buffer[1].m_pTexture->m_flags &= ~0x40;
	}
	if ((clearFlags & 4) && TRndPlatformDriver::m_frameBuffer.m_buffer[2].m_pTexture && (TRndPlatformDriver::m_frameBuffer.m_buffer[2].m_pTexture->m_flags & 2))
	{
#ifdef _XBOX
		d3dFlags |= D3DCLEAR_TARGET2;
#else
		d3dFlags |= D3DCLEAR_TARGET;
#endif
		dirtyFlags |= 4;
		TRndPlatformDriver::m_frameBuffer.m_buffer[2].m_pTexture->m_flags &= ~0x40;
	}
	if ((clearFlags & 8) && TRndPlatformDriver::m_frameBuffer.m_buffer[3].m_pTexture && (TRndPlatformDriver::m_frameBuffer.m_buffer[3].m_pTexture->m_flags & 2))
	{
#ifdef _XBOX
		d3dFlags |= D3DCLEAR_TARGET3;
#else
		d3dFlags |= D3DCLEAR_TARGET;
#endif
		dirtyFlags |= 8;
		TRndPlatformDriver::m_frameBuffer.m_buffer[3].m_pTexture->m_flags &= ~0x40;
	}
	if ((clearFlags & 0x10) && TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture && (TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture->m_flags & 4))
	{
		d3dFlags |= D3DCLEAR_ZBUFFER;
		dirtyFlags |= 0x10;
		TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture->m_flags &= ~0x40;
	}
	if ((clearFlags & 0x20) && TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture && (TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture->m_flags & 4))
	{
		d3dFlags |= D3DCLEAR_STENCIL;
		dirtyFlags |= 0x10;
		TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture->m_flags &= ~0x40;
	}
	if (d3dFlags)
	{
#ifdef _XBOX
		depth = 1.0f - depth;
		if (TRndPlatformDriver::m_bAllowAntiAliasing)
		{
			TRndPlatformDriver::m_tileClearColor.x = color.r * (1.0f / 255.0f);
			TRndPlatformDriver::m_tileClearColor.y = color.g * (1.0f / 255.0f);
			TRndPlatformDriver::m_tileClearColor.z = color.b * (1.0f / 255.0f);
			TRndPlatformDriver::m_tileClearColor.w = color.a * (1.0f / 255.0f);
			TRndPlatformDriver::m_tileClearDepth = depth;
			TRndPlatformDriver::m_tileClearStencil = stencil;
			if ((d3dFlags & D3DCLEAR_TARGET0) && (TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_pTexture->m_flags & RND_TEXTUREUSAGE_MULTISAMPLE_2))
			{
				TRndPlatformDriver::m_bCleartile = true;
				d3dFlags &= ~D3DCLEAR_ALLTARGETS;
			}
			if ((d3dFlags & (D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL)) && (TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_pTexture->m_flags & RND_TEXTUREUSAGE_MULTISAMPLE_2))
			{
				TRndPlatformDriver::m_bCleartile = true;
				d3dFlags &= ~(D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL);
			}
		}
#endif
		if (d3dFlags)
			gpD3DDevice->Clear(0, 0, d3dFlags, color.GetUlong(), depth, stencil);
		TRndPlatformDriver::m_frameBufferFlags |= dirtyFlags & TRndPlatformDriver::m_frameBufferWriteable;
	}
}

#ifdef _XBOX
#include "../../../../StdOS/StdThreading.h"

__forceinline unsigned int TRndPlatformDriver::CreateRenderTarget(unsigned int width, unsigned int height, unsigned int format, unsigned int sampleFormat, unsigned int sampleQuality, D3DSurface** ppSurface, unsigned int colorLocation) // FUNCTION: SHH360 0x8298e8f8
{


	int threadIndex = Threading_GetCurrentThreadIndex();
	g_bAllocatingSurface[threadIndex] = true;


	D3DSURFACE_PARAMETERS allocParams;
	allocParams.Base = colorLocation;
	allocParams.HierarchicalZBase = 0;
	allocParams.ColorExpBias = 0;
	unsigned int retVal = gpD3DDevice->CreateRenderTarget(width, height, (D3DFORMAT)format, (D3DMULTISAMPLE_TYPE)sampleFormat, sampleQuality, FALSE, ppSurface, &allocParams);

	g_bAllocatingSurface[threadIndex] = false;
	return retVal;
}

__forceinline unsigned int TRndPlatformDriver::CreateDepthStencil(unsigned int width, unsigned int height, unsigned int format, unsigned int sampleFormat, unsigned int sampleQuality, D3DSurface** ppSurface, unsigned int colorLocation, unsigned int hiZLocation) // FUNCTION: SHH360 0x8298e990
{


	int threadIndex = Threading_GetCurrentThreadIndex();
	g_bAllocatingSurface[threadIndex] = true;


	D3DSURFACE_PARAMETERS allocParams;
	allocParams.Base = colorLocation;
	allocParams.HierarchicalZBase = hiZLocation;
	allocParams.ColorExpBias = 0;
	unsigned int retVal = gpD3DDevice->CreateDepthStencilSurface(width, height, (D3DFORMAT)format, (D3DMULTISAMPLE_TYPE)sampleFormat, sampleQuality, FALSE, ppSurface, &allocParams);

	g_bAllocatingSurface[threadIndex] = false;
	return retVal;
}





































































































































































































inline void TRndDriver::SetRenderMode(TRndMode renderMode) // FUNCTION: SHH360 0x82947760
{
	m_currentRenderMode = renderMode;

	// Only the normal pass draws into the multisampled tiles.
	if (TRndPlatformDriver::m_bAllowAntiAliasing)
	{
		if (renderMode == RND_MODE_NORMAL && !TRndPlatformDriver::m_bTiledRendering)
		{
			TRndPlatformDriver::EnableTiling();
		}
	}
}









































RND_FORCEINLINE void TRndPlatformDriver::PushCopyStates() // FUNCTION: SHH360 0x829837d8
{
	enum { FRAMEBUFFER_ANTIALIASING = 0x20 };
	if (m_frameBufferFlags & FRAMEBUFFER_ANTIALIASING)
	{
		m_copyStates.m_samplerStates = m_samplers[0];
		m_copyStates.m_pVtxDecl = m_pVtxDecl;
		m_copyStates.m_pVShader = m_pVShader;
		m_copyStates.m_pPShader = m_pPShader;
		m_copyStates.m_prevFrameBufferFlags = m_frameBufferFlags;
	}
}

RND_FORCEINLINE void TRndPlatformDriver::PopCopyStates() // FUNCTION: SHH360 0x82983aa8
{
	enum { FRAMEBUFFER_ANTIALIASING = 0x20 };
	m_frameBufferFlags |= m_copyStates.m_prevFrameBufferFlags & FRAMEBUFFER_ANTIALIASING;
	if (m_frameBufferFlags & FRAMEBUFFER_ANTIALIASING)
	{
		TRndDriver::SetTexture(0, m_copyStates.m_samplerStates.m_pTexture);
		for (int i = 0; i < 10; ++i)
			if (m_copyStates.m_samplerStates.m_state[i] != unsigned(-1))
				TRndDriver::SetSamplerState(0, m_copyStates.m_stateName[i], m_copyStates.m_samplerStates.m_state[i]);
		TRndDriver::SetVertexDeclaration(m_copyStates.m_pVtxDecl);
		TRndDriver::SetVertexShader(m_copyStates.m_pVShader);
		TRndDriver::SetPixelShader(m_copyStates.m_pPShader);
		m_copyStates.m_prevFrameBufferFlags = 0;
	}
}

inline void TRndPlatformDriver::AddDeferredFence(volatile unsigned int* pDeferredFence) // FUNCTION: SHH360 0x8298b320 // volatile: Slayer_r.pdb TRndPlatformDriver::AddDeferredFence
{

	ASSERTMSG(m_numDeferredFences < RND_MAX_DEFERRED_FENCES, TString("Out of deferred fences! %d is not enough. Increase.", RND_MAX_DEFERRED_FENCES));

	m_deferredFences[m_numDeferredFences++] = pDeferredFence;

}

inline void TRndDriver::BeginAntiAliasRendering() // FUNCTION: SHH360 0x82961b80
{
	m_bTiledRendering = false;
	m_wasTileRendered = false;

	if (m_bAllowAntiAliasing)
	{
		TRndTexture* pDepthTexture = m_frameBuffer.m_buffer[4].m_pTexture;
		gpD3DDevice->SetRenderTarget(0, NULL);
		gpD3DDevice->SetDepthStencilSurface(pDepthTexture->m_platformSpecific.m_pZPrePassSurfaceHandle);
		if (m_bCleartile)
		{
			gpD3DDevice->Clear(0, NULL, D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL, 0, m_tileClearDepth, m_tileClearStencil);
			m_frameBufferFlags |= 1 << 4;
		}
		gpD3DDevice->SetViewport(&m_currentViewport);
		gpD3DDevice->SetScissorRect(&m_currentScissor);
	}
}

inline void TRndDriver::EndAntiAliasRendering() // FUNCTION: SHH360 0x82961c68
{
	if (m_bAllowAntiAliasing)
	{
		TRndTexture* pDepthTexture = m_frameBuffer.m_buffer[4].m_pTexture;
		TRndTexture* pRenderTarget = m_frameBuffer.m_buffer[0].m_pTexture;
		if (m_bTiledRendering)
			DisableTiling();
		else
			AttemptResolve(pDepthTexture, pDepthTexture, NULL, NULL);

		Evict(pRenderTarget, false, false);
		Evict(pDepthTexture, false, false);
	}
}
#endif

#endif
