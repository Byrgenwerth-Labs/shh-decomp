#include "RndMotionBlurAgent.h"
#ifdef _XBOX
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdAssert.h"
#include "../system/RndRenderTargetGroup.h"
#include "../system/RndDisplayManager.h"
#include <string.h>


static const char* gpMotionBlurVShaderNames[] =
{
	"VS_CalculateMotionS",
	"VS_CalculateMotionU"
};

static const char* gpMotionBlurPShaderNames[] =
{
	"PS_AddCameraVectors",
	"PS_ApplyTextureBlur",
	"PS_ApplyTexBlurNoCam",
	"PS_RenderModelVel",
	"PS_CopyBBufferAndMask",
	"PS_OverlayBlurAlpha"
};

static TRndVShader* gpMotionBlurVShaders[2] = {};
static TRndTexture* s_pMotionBlurBuffer = NULL;
static TRndTexture* s_pBlurRenderTarget = NULL;
static TRndTexture* s_pBackBufferCopy = NULL;
static TRndPShader* gpMotionBlurPShaders[6] = {};
static TRndVShader* gpPassThruVertexShader = NULL;
static TRndPShader* gpPassThruPixelShader = NULL;
float g_MotionBlurCorrectionFactor = 0.0f;
static int s_ActiveVelocityBuffer = 0;
static TRndRenderTargetGroup* s_pRenderTargetGroup = NULL;
static unsigned int gRefCounter = 0;
#endif



























void TRndMotionBlurAgent::PreAllocateTextures() // FUNCTION: SHH 0x1110daa0 // STUB: SHH360 0x8292f690 // Half-resolution texture arguments still schedule differently.
{
#ifdef _XBOX
	ASSERTMSG(!s_pRenderTargetGroup, "We already have a texture group!");

	s_pRenderTargetGroup = TRndRenderTargetGroup::CreateAndOpen();
	if (s_pRenderTargetGroup)
	{
		TRndTexture* pBackBuffer = TRndDisplayManager::GetBackBufferRenderTarget();
		unsigned int width = pBackBuffer->Width();
		unsigned int height = pBackBuffer->Height();

		s_pMotionBlurBuffer = s_pRenderTargetGroup->PreAllocate("Motion blur buffer",
			width, height, 1, ST_TEXTUREDIMENSION_2D,
			RND_PIXELFORMAT_32BIT_INTEGER,
			RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);

		unsigned short halfWidth = width / 2;
		unsigned short halfHeight = height / 2;
		s_pBackBufferCopy = s_pRenderTargetGroup->PreAllocate("Motion blur backbuffer copy",
			halfWidth, halfHeight, 1, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_INTEGER,
			RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);

		s_pBlurRenderTarget = s_pRenderTargetGroup->PreAllocate("Motion blur target",
			halfWidth, halfHeight, 1, ST_TEXTUREDIMENSION_2D,
			RND_PIXELFORMAT_32BIT_INTEGER,
			RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);

		s_pRenderTargetGroup->Close();
	}
#endif
}










TRndMotionBlurAgent::TRndMotionBlurAgent() // FUNCTION: SHH 0x1110dab0 // FUNCTION: SHH360 0x8292fe78
{
#ifdef _XBOX
	m_matrixCache = NULL;
	m_matrixCacheCount = 0;
	m_nextFreeMatrixCacheMatrix = 0;
	m_matrixCacheEntries = NULL;
	m_matrixCacheEntriesCount = 0;
	m_nextFreeMatrixCacheMatrixEntry = 0;
	m_enabled = false;
	m_cameraBlurMultiplier = 1.0f;
#endif
	InitLists(1, 0, 1);
#ifdef _XBOX
	if (!gRefCounter)
		LoadShaders();
	++gRefCounter;

	m_matrixCacheCount = 1024;
	m_matrixCache = new TMatrix4[m_matrixCacheCount];

	m_matrixCacheEntriesCount = 64;
	m_matrixCacheEntries = new MatrixCacheEntry[m_matrixCacheEntriesCount];
#endif
}


TRndMotionBlurAgent::~TRndMotionBlurAgent() // FUNCTION: SHH 0x1110db10 // FUNCTION: SHH360 0x8292ff58
{
#ifdef _XBOX
	m_matrixCacheCount = m_matrixCacheEntriesCount = 0;
	delete[] m_matrixCacheEntries;
	delete[] m_matrixCache;

	--gRefCounter;
	if (!gRefCounter)
	{
		UnloadShaders();

		delete s_pRenderTargetGroup;
		s_pRenderTargetGroup = NULL;
	}
#endif
}

#ifdef _XBOX
void TRndMotionBlurAgent::LoadShaders() // FUNCTION: SHH360 0x8292f830
{
	for (int i = 0; i < 6; ++i)
		gpMotionBlurPShaders[i] = TRndShaderLib::GetPShaderByName("BFX_FSMOTIONBLUR", gpMotionBlurPShaderNames[i]);

	for (int j = 0; j < 2; ++j)
		gpMotionBlurVShaders[j] = TRndShaderLib::GetVShaderByName("BFX_FSMOTIONBLUR", gpMotionBlurVShaderNames[j]);

	gpPassThruVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_Thru");
	gpPassThruPixelShader = TRndShaderLib::GetPShaderByName("M_Common", "PS_CopyCol");
}






void TRndMotionBlurAgent::UnloadShaders() // FUNCTION: SHH360 0x8292f8d8
{
	for (int i = 0; i < 6; ++i)
	{
		TRndShaderLib::ReleasePShader(gpMotionBlurPShaders[i]);
		gpMotionBlurPShaders[i] = NULL;
	}
	for (int j = 0; j < 2; ++j)
	{
		TRndShaderLib::ReleaseVShader(gpMotionBlurVShaders[j]);
		gpMotionBlurVShaders[j] = NULL;
	}

	TRndShaderLib::ReleaseVShader(gpPassThruVertexShader);
	gpPassThruVertexShader = NULL;
	TRndShaderLib::ReleasePShader(gpPassThruPixelShader);
	gpPassThruPixelShader = NULL;
}
#endif


void TRndMotionBlurAgent::ReadCameraData() // FUNCTION: SHH 0x1110db30 // STUB: SHH360 0x8292ffe0
{
}






















































void TRndMotionBlurAgent::Execute() // FUNCTION: SHH 0x1110db40 // STUB: SHH360 0x82933d98
{
}












































void TRndMotionBlurAgent::ExecuteVelocityBufferConstruction() // FUNCTION: SHH 0x1110db50 // STUB: SHH360 0x829327f8
{
}








































































































































































































void TRndMotionBlurAgent::ExecuteMatrixCopy() // FUNCTION: SHH 0x1110db60 // STUB: SHH360 0x82930358
{
}


































































void TRndMotionBlurAgent::ExecuteFullScreenPass() // FUNCTION: SHH 0x1110db70 // STUB: SHH360 0x82930758
{
}





































































































































































TRndMotionBlurAgent::MatrixCacheEntry* TRndMotionBlurAgent::GetNewEntry() // FUNCTION: SHH 0x1110db80 // FUNCTION: SHH360 0x8292f960
{
#ifdef _XBOX
	if (m_nextFreeMatrixCacheMatrixEntry >= m_matrixCacheEntriesCount) {
		Warning(WARNING_Programming, "Ran out of space in the motion blur matrix cache entry pool. You're either rendering too many motion blurred models, or the pool size is too conservative");
		return NULL;
	}
	m_matrixCacheEntries[m_nextFreeMatrixCacheMatrixEntry].m_associatedRenderable = NULL;
	m_matrixCacheEntries[m_nextFreeMatrixCacheMatrixEntry].m_matrixCacheCount = 0;
	m_matrixCacheEntries[m_nextFreeMatrixCacheMatrixEntry].m_offsetIntoMatrixCache = -1;
	++m_nextFreeMatrixCacheMatrixEntry;
	return &m_matrixCacheEntries[m_nextFreeMatrixCacheMatrixEntry - 1];
#else
	return 0;
#endif
}
void TRndMotionBlurAgent::PushMatrixOntoCache(const TMatrix4* data, const int count) // FUNCTION: SHH 0x1110db90 // FUNCTION: SHH360 0x8292fa80
{
#ifdef _XBOX
	if (m_nextFreeMatrixCacheMatrix + count > m_matrixCacheCount)
	{
		Warning(WARNING_Programming, "Ran out of space in the motion blur matrix cache. You're either rendering too many motion blurred skinned models, or the pool size is too conservative");
		return;
	}
	memcpy(&m_matrixCache[m_nextFreeMatrixCacheMatrix], data, count * sizeof(TMatrix4));
	m_nextFreeMatrixCacheMatrix += count;
#endif
}
TRndMotionBlurAgent::MatrixCacheEntry* TRndMotionBlurAgent::GetEntryByRenderable(const TRndRenderable* renderable) // FUNCTION: SHH 0x1110dba0 // FUNCTION: SHH360 0x8292fb48
{
#ifdef _XBOX
	for (int i = 0; i < m_nextFreeMatrixCacheMatrixEntry; ++i)
		if (m_matrixCacheEntries[i].m_associatedRenderable == renderable)
			return &m_matrixCacheEntries[i];

#endif
	return 0;
}
// FUNCTION: SHH 0x1110dc00 // FUNCTION: SHH360 0x829327a8

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x8292f7d0 ??0CameraInfo@TRndMotionBlurAgent@@QAA@XZ
