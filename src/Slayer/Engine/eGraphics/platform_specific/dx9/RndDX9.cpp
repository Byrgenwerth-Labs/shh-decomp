#include "RndDriver_DX9.hpp"
#include "../../system/rndDeviceManager.h"
#include "../../material/RndTexture.h"
// path: Slayer\Engine\eGraphics\platform_specific\Dx9\RndDX9.cpp
D3DPRESENT_PARAMETERS gD3DPresentParams;
D3DVIEWPORT9 TRndPlatformDriver::m_currentViewport;
RECT TRndPlatformDriver::m_currentScissor;
IDirect3D9* gpD3D;
IDirect3DDevice9* gpD3DDevice;
bool TRndPlatformDriver::m_bAllowAntiAliasing;
bool TRndPlatformDriver::m_invertCulling;
#ifdef _XBOX
__vector4 TRndPlatformDriver::m_tileClearColor;
float TRndPlatformDriver::m_tileClearDepth = 1.0f;
unsigned int TRndPlatformDriver::m_tileClearStencil;
bool TRndPlatformDriver::m_bCleartile;
bool TRndPlatformDriver::m_bTiledRendering;
bool TRndPlatformDriver::m_wasTileRendered;
unsigned int TRndPlatformDriver::m_vposShaderConstantOffset;
volatile unsigned int* TRndPlatformDriver::m_deferredFences[RND_MAX_DEFERRED_FENCES]; // volatile: Slayer_r.pdb TRndPlatformDriver::m_deferredFences
unsigned int TRndPlatformDriver::m_numDeferredFences;
#include <xgraphics.h>
#include <xboxmath.h>
#include "StdColor.h"
#endif











































#include "../../../../Standard/StdAssert.h"
void TRndDriver::ResetPlatform() // FUNCTION: SHH 0x11160b40 // FUNCTION: SHH360 0x82980138
{
	TRndPlatformDriver::m_pVtxDecl = 0;
	TRndPlatformDriver::m_pVShader = 0;
	TRndPlatformDriver::m_pPShader = 0;
	TRndPlatformDriver::m_depthEnableMask = unsigned(-1);
	TRndPlatformDriver::m_colourEnableMask = unsigned(-1);
	TRndPlatformDriver::m_frameBuffer.Clear();
	TRndPlatformDriver::m_frameBufferFlags = 0;
	TRndPlatformDriver::m_frameBufferWriteable = 0;
	TRndPlatformDriver::m_pDriverStack[0] = gpD3DDevice;
	TRndPlatformDriver::m_curDriver = 0;
	TRndPlatformDriver::m_sceneDepth = 0;
	TRndPlatformDriver::m_queryIndex = 0;
	TRndPlatformDriver::m_clipPlaneFlags = 0;
	EnqueueGammaRampChange(TRndGammaRamp(1.0f));
}
void TRndDriver::InitPlatform() // FUNCTION: SHH 0x11160c70 // FUNCTION: SHH360 0x82980220
{
	ResetPlatform();
#ifdef _XBOX
	m_vposShaderConstantOffset = 100;
#endif
}
#ifdef _XBOX
void TRndPlatformDriver::EnableTiling() // FUNCTION: SHH360 0x82980250
{
	ASSERTMSG(!m_bTiledRendering, "Can't call BeginTiling() before EndTiling()!");
#else
void TRndPlatformDriver::CheckRenderTargetsAgainstTextures() { // FUNCTION: SHH 0x11160c80
	for (unsigned int i = 0; i < RND_MAX_TEXTURE_SAMPLERS; ++i) {
		for (unsigned int j = 0; j < RND_MAX_FRAMEBUFFER_TARGETS; ++j) {
			if (m_samplers[i].m_pTexture && m_frameBuffer.m_buffer[j].m_pTexture) {
				IDirect3DBaseTexture9* pColSurface0 = m_samplers[i].m_pTexture->m_platformSpecific.m_ActivepDX9Handle;
				IDirect3DBaseTexture9* pColSurface1 = m_frameBuffer.m_buffer[j].m_pTexture->m_platformSpecific.m_ActivepDX9Handle;
				if (pColSurface0 && pColSurface1) ASSERT(pColSurface0 != pColSurface1);
			}
		}
	}
}
#endif

#ifdef _XBOX

	TRndTexture* pColor = m_frameBuffer.m_buffer[0].m_pTexture;
	TRndTexture* pDepth = m_frameBuffer.m_buffer[4].m_pTexture;
	unsigned int tileHeight = XGNextMultiple(pColor->Height() / 2, 32);
	unsigned int flags = D3DTILING_ONE_PASS_ZPASS | D3DTILING_FIRST_TILE_INHERITS_DEPTH_BUFFER;

	AttemptResolve(pDepth, pDepth, NULL, NULL);

	D3DRECT tileDimensions[2] =
	{
		{ 0, 0, pColor->Width(), tileHeight },
		{ 0, tileHeight, pColor->Width(), pColor->Height() }
	};

	gpD3DDevice->SetRenderTarget(0, pColor->m_platformSpecific.m_pRenderTargetSurfaceHandle);
	gpD3DDevice->SetDepthStencilSurface(pDepth->m_platformSpecific.m_pRenderTargetSurfaceHandle);

	gpD3DDevice->SetViewport(&m_currentViewport);
	gpD3DDevice->SetScissorRect(&m_currentScissor);

	if (m_bCleartile)
	{
		TColor color((unsigned char)(m_tileClearColor.w * 255.0f), (unsigned char)(m_tileClearColor.x * 255.0f),
			(unsigned char)(m_tileClearColor.y * 255.0f), (unsigned char)(m_tileClearColor.z * 255.0f));
		gpD3DDevice->Clear(0, NULL, D3DCLEAR_TARGET0, color.Data(), m_tileClearDepth, m_tileClearStencil);
	}
	else
	{
		flags |= D3DTILING_SKIP_FIRST_TILE_CLEAR;
	}

	gpD3DDevice->BeginTiling(flags, 2, tileDimensions, &m_tileClearColor, m_tileClearDepth, m_tileClearStencil);

	gpD3DDevice->GpuOwnPixelShaderConstantF(m_vposShaderConstantOffset, 4);
	for (unsigned int i = 0; i < 2; ++i)
	{
		gpD3DDevice->SetPredication(D3DPRED_TILE(i));

		D3DVECTOR4* pConstants;
		if (SUCCEEDED(gpD3DDevice->GpuBeginPixelShaderConstantF4(m_vposShaderConstantOffset, &pConstants, 4)))
		{
			memset(pConstants, 0, 4 * sizeof(D3DVECTOR4));
			pConstants[0] = XMVectorSet((float)tileDimensions[i].x1, (float)tileDimensions[i].y1, 0.0f, 0.0f);
			gpD3DDevice->GpuEndPixelShaderConstantF4();
		}
	}
	gpD3DDevice->SetPredication(0);

	m_bTiledRendering = true;
	m_wasTileRendered = true;
	m_bCleartile = false;
}

void TRndPlatformDriver::DisableTiling() // FUNCTION: SHH360 0x82980578
{
	TRndTexture* pColor = m_frameBuffer.m_buffer[0].m_pTexture;
	unsigned int tileHeight = XGNextMultiple(pColor->Height() / 2, 32);

	D3DRECT tileDimensions[2] =
	{
		{ 0, 0, pColor->Width(), tileHeight },
		{ 0, tileHeight, pColor->Width(), pColor->Height() }
	};

	gpD3DDevice->EndTiling(0, tileDimensions, pColor->m_platformSpecific.m_pDX9Handle[0]->GetResource(),
		&m_tileClearColor, m_tileClearDepth, m_tileClearStencil, NULL);

	ClearFrameBufferDirtyFlag(0);
	pColor->m_flags |= RND_TEXTUREUSAGE_RENDERTARGET_CACHED;

	unsigned int fence = gpD3DDevice->InsertFence();
	if (m_numDeferredFences)
	{
		for (unsigned int i = 0; i < m_numDeferredFences; ++i)
			*m_deferredFences[i] = fence;

		m_numDeferredFences = 0;
	}

	gpD3DDevice->GpuDisownAll();

	TVector4 offset(0.0f, 0.0f, 0.0f, 0.0f);
	gpD3DDevice->SetPixelShaderConstantF(m_vposShaderConstantOffset, &offset.x, 1);

	m_bTiledRendering = false;
}
#endif

TRndSampler TRndPlatformDriver::m_samplers[20];
TRndXBoxCopyStates TRndPlatformDriver::m_copyStates;

IDirect3DVertexDeclaration9* TRndPlatformDriver::m_pVtxDecl;
TRndVShader* TRndPlatformDriver::m_pVShader;
TRndPShader* TRndPlatformDriver::m_pPShader;
unsigned int TRndPlatformDriver::m_depthEnableMask = unsigned(-1);
unsigned int TRndPlatformDriver::m_colourEnableMask = unsigned(-1);
TRndFrameBuffer TRndPlatformDriver::m_frameBuffer;
unsigned int TRndPlatformDriver::m_frameBufferFlags;
unsigned int TRndPlatformDriver::m_frameBufferWriteable;
IDirect3DDevice9* TRndPlatformDriver::m_pDriverStack[4];
unsigned int TRndPlatformDriver::m_curDriver;
unsigned int TRndPlatformDriver::m_sceneDepth;
unsigned int TRndPlatformDriver::m_queryIndex;
unsigned int TRndPlatformDriver::m_clipPlaneFlags;
TRndGammaRamp TRndPlatformDriver::m_lastGammaRamp(1.0f);
bool TRndPlatformDriver::m_gammaRampChanged;

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82980088 ??0TRndSampler@@QAA@XZ

// FUNCTION: SHH360 0x83195610 static ??__E?m_copyStates@TRndPlatformDriver@@1UTRndXBoxCopyStates@@A@@YAXXZ
// FUNCTION: SHH360 0x8297fde0 static D3DTag_Index
// FUNCTION: SHH360 0x8297fe40 static D3DTagCollection_Set
// FUNCTION: SHH360 0x8297fe58 static D3DTagCollection_Clear
// FUNCTION: SHH360 0x8297fe70 static D3DDevice_SetPixelShaderConstantF1
// FUNCTION: SHH360 0x8297fed0 static D3DDevice_SetPixelShaderConstantF
// FUNCTION: SHH360 0x8297ff00 static D3DDevice_GpuOwnPixelShaderConstantF
// FUNCTION: SHH360 0x8297ff40 ?SetPredication@D3DDevice@@QAAJK@Z
// FUNCTION: SHH360 0x8297ff68 ?BeginTiling@D3DDevice@@QAAJKKPBU_D3DRECT@@PBU__vector4@@MK@Z
// FUNCTION: SHH360 0x8297ff90 ?EndTiling@D3DDevice@@QAAJKPBU_D3DRECT@@PAUD3DBaseTexture@@PBU__vector4@@MKPBU_D3DRESOLVE_PARAMETERS@@@Z
// FUNCTION: SHH360 0x8297ff98 ?GpuOwnPixelShaderConstantF@D3DDevice@@QAAXKK@Z
// FUNCTION: SHH360 0x8297ffd0 ?GpuDisownAll@D3DDevice@@QAAXXZ
// FUNCTION: SHH360 0x8297ffd8 ?GpuBeginPixelShaderConstantF4@D3DDevice@@QAAJIPAPAU__vector4@@K@Z
// FUNCTION: SHH360 0x82980038 ?GpuEndPixelShaderConstantF4@D3DDevice@@QAAXXZ
// FUNCTION: SHH360 0x82980040 ?XMVectorSet@@YA?AU__vector4@@MMMM@Z
