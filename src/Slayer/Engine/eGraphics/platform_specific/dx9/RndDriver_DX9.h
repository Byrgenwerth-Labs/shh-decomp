#ifndef RNDDRIVER_DX9_H
#define RNDDRIVER_DX9_H

#include "../../RndMode.h"
#ifdef _XBOX
#include <xtl.h>
enum eRndAllocationPolicy;
extern bool g_bAllocatingSurface[16];
void InitSurfacePool(unsigned int numSurfaces);
void ShutdownSurfacePool();
#endif
struct TRndVShader; struct TRndPShader;
struct TRndTexture;
struct TVector4;
struct TRndColor; struct TColor;
struct TRndStateValue;
union _StateVal;
enum TRndSamplerState;
#ifdef _XBOX
#include "RndResource_DX9.h"
enum TRndIndexStride
{
	RND_INDEX_UNKNOWN = 0,
	RND_INDEX_16 = 1,
	RND_INDEX_32 = 2
};
enum TRndPrimitiveType
{
	RND_PRIMITIVE_TRILIST = D3DPT_TRIANGLELIST,
	RND_PRIMITIVE_TRISTRIP = D3DPT_TRIANGLESTRIP,
	RND_PRIMITIVE_TRIFAN = D3DPT_TRIANGLEFAN,
	RND_PRIMITIVE_LINELIST = D3DPT_LINELIST,
	RND_PRIMITIVE_LINESTRIP = D3DPT_LINESTRIP,
	RND_PRIMITIVE_POINTLIST = D3DPT_POINTLIST,
	RND_PRIMITIVE_NUMTYPES = 6,
	RND_PRIMITIVE_MAXNUM = -1
};
#else
struct TRndVertexBufferResource; struct TRndIndexBufferResource;
#endif
struct _D3DVIEWPORT9; struct tagRECT;
// Static shader interface used by materials.
struct IDirect3DVertexDeclaration9;
struct TRndFrameBuffer;
struct TRndSampler;
struct TRndXBoxCopyStates;
struct IDirect3DDevice9;
extern IDirect3DDevice9* gpD3DDevice;
struct TRndGammaRamp;
struct TRndPlatformDriver
{
	friend struct TRndDriver; friend struct TRndCameraState;
	friend struct TRndDeviceManager;
protected:
	static IDirect3DVertexDeclaration9* m_pVtxDecl;
	static TRndVShader* m_pVShader;
	static TRndPShader* m_pPShader;
	static unsigned int m_depthEnableMask;
	static unsigned int m_colourEnableMask;
	static TRndFrameBuffer m_frameBuffer;
	static unsigned int m_frameBufferFlags;
	static unsigned int m_frameBufferWriteable;
	static IDirect3DDevice9* m_pDriverStack[4];
	static unsigned int m_curDriver;
	static unsigned int m_sceneDepth;
	static bool m_bAllowAntiAliasing;
#ifdef _XBOX
	static __vector4 m_tileClearColor;
	static float m_tileClearDepth;
	static unsigned int m_tileClearStencil;
	static bool m_bCleartile;
#endif
	static unsigned int m_queryIndex;
	static unsigned int m_clipPlaneFlags;
	static TRndGammaRamp m_lastGammaRamp;
	static bool m_gammaRampChanged; static bool m_invertCulling;
	static TRndSampler m_samplers[20];
	static TRndXBoxCopyStates m_copyStates;
	static _D3DVIEWPORT9 m_currentViewport;
	static tagRECT m_currentScissor;
#ifdef _XBOX
	static bool m_bTiledRendering;
	static bool m_wasTileRendered;
	static unsigned int m_vposShaderConstantOffset;
	enum { RND_MAX_DEFERRED_FENCES = 128 };
	static volatile unsigned int* m_deferredFences[RND_MAX_DEFERRED_FENCES]; // volatile: Slayer_r.pdb TRndPlatformDriver::m_deferredFences
	static unsigned int m_numDeferredFences;
	static bool Resolve(unsigned int idx, TRndTexture* pSrcTexture, TRndTexture* pDestTexture, unsigned int mipLevel, unsigned int sliceID, struct TRectangle* pSrcArea, TRectangle* pDestArea);
private:
	static void FlagAsDirty(TRndTexture* pTexture, unsigned int renderTargetIndex);
protected:
	static void EvictIfNotUsed(unsigned int requiredColorTileSize, eRndAllocationPolicy allocPolicy);
	static void AllocateEDRAMForRenderTargets(const TRndFrameBuffer& newFrameBuffer);
public:
	static void AddDeferredFence(volatile unsigned int* pDeferredFence); // volatile: Slayer_r.pdb TRndPlatformDriver::AddDeferredFence
	static unsigned int CreateRenderTarget(unsigned int width, unsigned int height, unsigned int format, unsigned int sampleFormat, unsigned int sampleQuality, D3DSurface** ppSurface, unsigned int colorLocation);
	static unsigned int CreateDepthStencil(unsigned int width, unsigned int height, unsigned int format, unsigned int sampleFormat, unsigned int sampleQuality, D3DSurface** ppSurface, unsigned int colorLocation, unsigned int hiZLocation);
	static void PushCopyStates();
	static void PopCopyStates();
	static void InitEDRAM();
	static void EnableTiling();
	static void DisableTiling();
	static void ClearFrameBufferDirtyFlag(const unsigned int renderTargetIndex) // FUNCTION: SHH360 0x828898b0
	{
		m_frameBufferFlags &= ~(1 << renderTargetIndex);
	}
	static void ShutdownEDRAM();
	static bool FreeOldSurfaces();
	static bool Evict(TRndTexture* pTexture, bool bPreserveContents, bool bIgnoreReferenceCounting);
	static void EvictAll(bool bPreserveContents);
	static bool AttemptResolve(TRndTexture* pSource, TRndTexture* pDest, struct TRectangle* pSourceRect, TRectangle* pDestRect);
#else
	static void CheckRenderTargetsAgainstTextures();
#endif
public:
	static void ResetQueryCount() { m_queryIndex = 0; } // FUNCTION: SHH360 0x82981650 ?ResetQueryCount@TRndPlatformDriver@@SAXXZ
};
#ifdef _XBOX
struct TRndDriver : public TRndPlatformDriver
#else
struct TRndDriver
#endif
{
private:
	static TRndMode m_currentRenderMode;
	static void ResetPlatform();
	static void InitPlatform(); static void EnqueueGammaRampChange(const struct TRndGammaRamp& ramp);
#ifdef _XBOX
	static void BeginAntiAliasRendering();
	static void EndAntiAliasRendering();
#endif
	static void BeginScene(bool bEnableAntiAliasing); static void EndScene(); static void SetFrameBuffer(const struct TRndFrameBuffer& newFrameBuffer);
	static void SetViewport(const int x, const int y, const int width, const int height, const float minz, const float maxz);
	static void SetScissor(const int x, const int y, const int width, const int height);
	static bool m_bRenderingScene;
	friend struct TRndCameraState;
	static TRndStateValue m_states[];
	static void InternalPush(unsigned int state);
	static bool InternalPop(unsigned int state);
	static bool InternalSet(unsigned int state, unsigned int value);
	static const _StateVal& Current(unsigned int state);
public:
#ifdef _XBOX
	static unsigned int InsertFence(); static void BlockOnFence(unsigned int fenceId);
	static bool IsFencePending(unsigned int fenceId) // FUNCTION: SHH360 0x8298b2f0
	{
		return gpD3DDevice->IsFencePending(fenceId) != FALSE;
	}
#endif
	static void ClearFrameBuffer(unsigned int clearFlags, TColor color, float depth, unsigned int stencil);
	static void ApplyQueuedGammaChangeIfAny();
	static bool Init();
	static void Reset();
	static void RenderStates_SetToDefault();
	static void RenderStates_PushAll();
	static void DepthFunc_Pop();
	static void BlendFunc_Push();
	static void BlendFunc_Pop();
	static void BlendFunc_Set(unsigned int srcColEquation, unsigned int colOp, unsigned int destColEquation, unsigned int srcAlphaEquation, unsigned int alphaOp, unsigned int destAlphaEquation);
	static void SeparateAlphaBlendEnable_Set(unsigned int isEnabled);
	static void SeparateAlphaBlendEnable_Pop();
	static void BlendColor_Set(const TRndColor& color);
	static void BlendColor_Pop();
	static void AlphaFunc_Pop();
	static void AlphaFunc_Set(unsigned int compareMode, float ref);
	static void ColorWrite_Pop();
	static void ColorWrite_Set(unsigned int rtidx, unsigned int mask);
	static void FillMode_Push(); static void FillMode_Pop();
	static void CullMode_Pop();
	static void CullMode_Set(unsigned int mode);
	static void ZBias_Pop();
	static void ZBias_Set(float offset, float slope);
	static void StencilFunc_Pop();
	static void StencilFunc_Set(unsigned int testFunc, unsigned int ref, unsigned int refMask);
	static void StencilOp_Pop();
	static void StencilOp_Set(unsigned int stencilFail, unsigned int stencilPassZFail, unsigned int zPass);
	static void StencilWriteMask_Pop();
	static void DepthFunc_Set(unsigned int val);
	static void FillMode_Set(unsigned int mode);
	static void StencilWriteMask_Set(unsigned int writeMask);
	static void EnableClipPlane(unsigned int planeID, const TVector4& plane); static void DisableClipPlane(unsigned int planeID); static void SetInvertCulling(bool invert);
	static void BlendEnable_Push(); static void BlendEnable_Pop();
	static void BlendEnable_Set(unsigned int isEnabled);
	static void AlphaTestEnable_Push(); static void AlphaTestEnable_Pop();
	static void AlphaTestEnable_Set(unsigned int isEnabled);
	static void StencilTestEnable_Pop();
	static void StencilTestEnable_Set(unsigned int isEnabled); static void PointSpriteEnable_Set(const unsigned int isEnabled);
	static void ShutDown(); static unsigned int GetNewQueryIndex();
	static TRndMode GetRenderMode() { return m_currentRenderMode; } static TRndTexture* GetRenderTarget(unsigned int rtIdx); // FUNCTION: SHH360 0x8285eed0 ?GetRenderMode@TRndDriver@@SA?AW4TRndMode@@XZ
#ifdef _XBOX
	static void SetRenderMode(TRndMode renderMode);
#else
	static void SetRenderMode(TRndMode mode) { m_currentRenderMode = mode; }
#endif
	static void SetVertexShader(TRndVShader* pShader);
	static void SetPixelShader(TRndPShader* pShader);
	static void SetStreamSource(const unsigned char streamNum, TRndVertexBufferResource* pVB, unsigned int offset, unsigned short stride);
#ifdef _XBOX
	static void SetIndices(D3DIndexBuffer* handle, TRndIndexStride idxType);
	static void SetPixelShaderMatrix4x4(const unsigned int registerID, const float* pConstantData, const int offset, const int count) // FUNCTION: SHH360 0x82879910 ?SetPixelShaderMatrix4x4@TRndDriver@@SAXIPBMHH@Z
	{
		SetPixelShaderConstant(registerID, pConstantData, offset, count, 4);
	}
#else
	static void SetStreamSourceFreq(const unsigned char streamNum, unsigned int freq);
	static void SetIndices(TRndIndexBufferResource* pIB);
#endif
	static void SetVertexDeclaration(IDirect3DVertexDeclaration9* pVtxDecl);
#ifdef _XBOX
	static void DrawPrimitive(TRndPrimitiveType primType, int offset, int count);
	static void DrawIndexedPrimitive(TRndPrimitiveType primType, unsigned int baseVertex, unsigned int minVertex, unsigned int maxVertex, unsigned int startIdx, int count);
#else
	static void DrawPrimitive(unsigned int primType, unsigned int startVertex, unsigned int primCount);
	static void DrawIndexedPrimitive(unsigned int primType, int baseVertexIndex, unsigned int minVertexIndex, unsigned int numVertices, unsigned int startIndex, unsigned int primCount);
#endif
	static void DisableTexture(unsigned int stage); static void DisableVertexTexture(unsigned int stage);
	static void SetTexture(unsigned int stage, TRndTexture* pTexture); static void SetVertexTexture(unsigned int stage, TRndTexture* pTexture); static void SetDepthTexture(unsigned int samplerStage, TRndTexture* pTexture, bool bPS3UseRawTexture); static TRndTexture* GetTexture(unsigned int samplerStage);
	static void SetSamplerState(unsigned int stage, TRndSamplerState state, int value); static void SetVertexSamplerState(unsigned int stage, TRndSamplerState state, int value);
	static void DepthTest_Push();
#ifdef _XBOX
	static void DepthFunc_Push();
	static void AlphaFunc_Push();
	static void ColorWrite_Push();
	static void CullMode_Push();
	static void ZBias_Push();
	static void BlendColor_Push();
	static void StencilFunc_Push();
	static void StencilOp_Push();
	static void SeparateAlphaBlendEnable_Push();
	static void StencilTestEnable_Push();
	static void StencilWriteMask_Push();
	static void DepthTest_PushAndSet(unsigned int isEnabled, unsigned int isWritable);
#endif
	static void DepthTest_Set(unsigned int enable, unsigned int compare);
	static void DepthTest_Pop();
	static void RenderStates_PopAll();
	static bool GetFrameBufferDimension(unsigned int& width, unsigned int& height);
	static void SetPixelShaderConstant(unsigned int registerID, const float* pConstantData, int offset, int count, int elementSize); static void SetPixelShaderMatrix4x3(const unsigned int registerID, const float* pConstantData, const int offset, const int count) { SetPixelShaderConstant(registerID, pConstantData, offset, count, 3); } // FUNCTION: SHH360 0x828b5658 ?SetPixelShaderMatrix4x3@TRndDriver@@SAXIPBMHH@Z
	static void SetVertexShaderConstant(unsigned int registerID, const float* pConstantData, int offset, int count, int elementSize); static void SetVertexShaderMatrix4x4(const unsigned int registerID, const float* pConstantData, const int offset, const int count) { SetVertexShaderConstant(registerID, pConstantData, offset, count, 4); } static void SetVertexShaderMatrix4x3(const unsigned int registerID, const float* pConstantData, const int offset, const int count) { SetVertexShaderConstant(registerID, pConstantData, offset, count, 3); }
#ifdef _XBOX
	static void SetVertexShaderMatrix4x2(const unsigned int registerID, const float* pConstantData, const int offset, const int count) // FUNCTION: SHH360 0x82898b38
	{
		SetVertexShaderConstant(registerID, pConstantData, offset, count, 2);
	}
#endif
	static void SetPixelShaderVPOSToUVScaleConstant(unsigned int registerID, unsigned int bufferHeight,
		unsigned int windowWidth, unsigned int windowHeight);
};

enum eRndCubeFaceID
{
	RND_CUBEFACE_FIRST = 0,
	RND_CUBEFACE_POSITIVE_X = 0,
	RND_CUBEFACE_NEGATIVE_X = 1,
	RND_CUBEFACE_POSITIVE_Y = 2,
	RND_CUBEFACE_NEGATIVE_Y = 3,
	RND_CUBEFACE_POSITIVE_Z = 4,
	RND_CUBEFACE_NEGATIVE_Z = 5,
	RND_CUBEFACE_ALIGN = -1
};

struct TRndFrameBuffer
{
	friend struct TRndPlatformDriver; friend struct TRndDriver; friend struct TRndCameraState;
	union TRenderTarget
	{
		struct
		{
			TRndTexture* m_pTexture;
			unsigned short m_faceID;
			unsigned short m_mipLevel;
		};
		unsigned __int64 m_description;

		void Clear() { m_description = 0; }
		TRenderTarget() { m_description = 0; }
	};

private:
	unsigned int m_bufferSetFlags;
	TRenderTarget m_buffer[5];

public:
	void Clear()
	{
		m_bufferSetFlags = 0;
		m_buffer[0].Clear();
		m_buffer[1].Clear();
		m_buffer[2].Clear();
		m_buffer[3].Clear();
		m_buffer[4].Clear();
	}

	void SetRenderTarget(unsigned int idx, TRndTexture* pTexture, unsigned int mipLevel,
		eRndCubeFaceID faceID, bool bUseBoundDepth);
	TRndFrameBuffer() { Clear(); }
	TRndFrameBuffer(TRndTexture* pTexture, const bool bUseBoundDepth = true);
};
























































inline TRndFrameBuffer::TRndFrameBuffer(TRndTexture* pTexture, const bool bUseBoundDepth) // FUNCTION: SHH 0x11076410 // FUNCTION: SHH360 0x8288a2a8
{
	Clear();
	SetRenderTarget(0, pTexture, 0, RND_CUBEFACE_FIRST, bUseBoundDepth);
}
enum TRndSamplerState
{
#ifdef _XBOX
	RND_SMP_ADDRESSU = 0,
	RND_SMP_ADDRESSV = 65,
	RND_SMP_ADDRESSW = 130,
	RND_SMP_BORDERCOLOR = 195,
	RND_SMP_MAGFILTER = 260,
	RND_SMP_MINFILTER = 325,
	RND_SMP_MIPFILTER = 390,
	RND_SMP_MIPLODBIAS = 455,
	RND_SMP_MAXMIPLEVEL = 520,
	RND_SMP_MAXANISOTROPY = 585,
	RND_SMP_NUM_STATES = 586
#else
	RND_SMP_ADDRESSU = 0x10,
	RND_SMP_ADDRESSV = 0x21,
	RND_SMP_ADDRESSW = 0x32,
	RND_SMP_BORDERCOLOR = 0x43,
	RND_SMP_MAGFILTER = 0x54,
	RND_SMP_MINFILTER = 0x65,
	RND_SMP_MIPFILTER = 0x76,
	RND_SMP_MIPLODBIAS = 0x87,
	RND_SMP_MAXMIPLEVEL = 0x98,
	RND_SMP_MAXANISOTROPY = 0xa9
#endif
};
struct TRndTexture;
struct TRndSampler
{
	TRndTexture* m_pTexture;
	unsigned int m_state[10];
	TRndSampler() : m_pTexture(0)
	{
		for (int i = 0; i < int(sizeof(m_state) / sizeof(m_state[0])); ++i)
			m_state[i] = unsigned(-1);
	}
};
struct IDirect3DVertexDeclaration9;
struct TRndVShader;
struct TRndPShader;
struct TRndXBoxCopyStates
{
	TRndSampler m_samplerStates;
	TRndSamplerState m_stateName[10];
	IDirect3DVertexDeclaration9* m_pVtxDecl;
	TRndVShader* m_pVShader;
	TRndPShader* m_pPShader;
	unsigned int m_prevFrameBufferFlags;
	TRndXBoxCopyStates();
};
inline TRndXBoxCopyStates::TRndXBoxCopyStates() // FUNCTION: SHH 0x11160dc0 // FUNCTION: SHH360 0x829800b0
	: m_pVtxDecl(0), m_pVShader(0), m_pPShader(0), m_prevFrameBufferFlags(0)
{
	m_stateName[0] = RND_SMP_ADDRESSU;
	m_stateName[1] = RND_SMP_ADDRESSV;
	m_stateName[2] = RND_SMP_ADDRESSW;
	m_stateName[3] = RND_SMP_BORDERCOLOR;
	m_stateName[4] = RND_SMP_MAGFILTER;
	m_stateName[5] = RND_SMP_MINFILTER;
	m_stateName[6] = RND_SMP_MIPFILTER;
	m_stateName[7] = RND_SMP_MIPLODBIAS;
	m_stateName[8] = RND_SMP_MAXMIPLEVEL;
	m_stateName[9] = RND_SMP_MAXANISOTROPY;
}

enum
{
	RND_MAX_TEXTURE_SAMPLERS = 20,
	RND_MAX_FRAMEBUFFER_TARGETS = 5, RND_MAX_QUERIES = 64
};

#endif
