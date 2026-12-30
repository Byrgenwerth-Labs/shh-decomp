#ifdef _XBOX
#include <xtl.h>
#else
#include <d3d9.h>
#endif
#include "../../system/RndDisplayManager.h"
#include "../../system/rndDeviceManager.h"
#include "../../material/RndDynamicTexture.h"
#include "RndDriver_DX9.hpp"
#include "RndShaderLib_DX9.h"
#include "../../material/RndTexture.h"
#include "../../system/RndResourceManager.h"
#include "../../../../Standard/StdAssert.h"
#include "../../../../Standard/StdCriticalSection.h"
#include "../../../../Standard/StdSimple.h"
#ifndef _XBOX
bool GetValidFullscreenMode(float width, float height, IDirect3D9* pD3D, unsigned int adapter, D3DDISPLAYMODE* pMode) // FUNCTION: SHH 0x1116c540
{
	const D3DFORMAT formats[] = { D3DFMT_X8R8G8B8 };
	const unsigned int formatCount = sizeof(formats) / sizeof(formats[0]);
	bool modeFound = false; // RULE-EXCEPTION: R36, retail initializes this unused search result.
	D3DDISPLAYMODE displayMode = { 0 };
	for (unsigned int i = 0; i < formatCount; ++i)
	{
		D3DFORMAT format = formats[i];
		unsigned int modeCount = pD3D->GetAdapterModeCount(adapter, format);
		for (unsigned int j = 0; j < modeCount; ++j)
		{
			pD3D->EnumAdapterModes(adapter, format, j, &displayMode);
			if (displayMode.Width == width && displayMode.Height == height && displayMode.Format == format)
			{
				*pMode = displayMode;
				return true;
			}
		}
	}
	return false;
}
bool GetValidFullscreenMode(IDirect3D9* pD3D, unsigned int adapter, D3DDISPLAYMODE* pMode) // FUNCTION: SHH 0x1116c660
{
	D3DDISPLAYMODE mode;
	pD3D->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &mode);
	return GetValidFullscreenMode(float(mode.Width), float(mode.Height), pD3D, adapter, pMode);
}
#endif

#include "../../system/RndCameraState.hpp"
#include "../../VisualHints/RndVisualHint.h"
#include "../../../../StdOS/StdThreading.h"
#include "../../../../StdGlobal/EGInterface.h"
#include "../../../../StdGlobal/StdGlobalParams.h"





#ifdef _XBOX
#include <xgraphics.h>
#else
enum { MAX_NUM_CACHED_TEXTURES = 1024 };
static TRndTexture* gCachedTextures[MAX_NUM_CACHED_TEXTURES];
static bool gDisableTextureCaching;
static bool gTextureCacheInitialized;
static unsigned int gNumCachedTextures;
#endif
void* gDisplayWindow = NULL;

static IDirect3DSurface9* gpD3DHardwareColorBuffer = NULL;
#ifdef _XBOX
static IDirect3DSurface9* gpD3DHardwareDepthBuffer = NULL;
#endif

static void* s_pVRAMHeap = NULL;
static unsigned int s_VRAMSize = 0;



void TRndDisplayManager::Init(unsigned short xResolution, unsigned short yResolution, TRndPixelFormat bufferFmt, bool windowed, void* hWnd) // FUNCTION: SHH 0x1116c6c0 // FUNCTION: SHH360 0x82981798
{ ASSERTMSG(gpD3D==NULL, TString("Error while trying to initialize Direct3D more than once!"));
	ASSERTMSG(gpD3DDevice==NULL, TString("Error while trying to initialize Direct3D more than once!"));

	gpD3D = Direct3DCreate9(D3D_SDK_VERSION);
#ifndef _XBOX
	ASSERTMSG(gpD3D, TString("Failed to create D3D9 object"));
	if (!gpD3D)
		Abort("D3D device could not be created. Please make sure the latest DirectX and display drivers are installed.");

	D3DFORMAT format = D3DFMT_A8R8G8B8;
	unsigned int refreshRate = 60;

	if (!windowed)
	{
		unsigned int adapter = D3DADAPTER_DEFAULT;
		D3DDISPLAYMODE mode;
		if (!GetValidFullscreenMode(xResolution, yResolution, gpD3D, adapter, &mode))
		{
			if (!GetValidFullscreenMode(gpD3D, adapter, &mode))
			{





				ASSERTMSG(false, TString("Couldn't get valid fullscreen mode."));
			}
		}
		xResolution = (unsigned short)mode.Width;
		yResolution = (unsigned short)mode.Height;
		format = mode.Format;
		refreshRate = mode.RefreshRate;
	}
#endif
#ifdef _XBOX
	unsigned int refreshRate = 60;
	unsigned int createDeviceFlags = D3DCREATE_BUFFER_2_FRAMES;
#else
	unsigned int createDeviceFlags = D3DCREATE_HARDWARE_VERTEXPROCESSING;
#endif
	D3DPRESENT_PARAMETERS d3dpp;
	memset(&d3dpp, 0, sizeof(d3dpp));
	d3dpp.BackBufferWidth = xResolution;
	d3dpp.BackBufferHeight = yResolution;
#ifdef _XBOX
	if (bufferFmt == RND_PIXELFORMAT_32BIT_HDR)
		d3dpp.FrontBufferFormat = d3dpp.BackBufferFormat = D3DFMT_LE_A2R10G10B10;
	else
		d3dpp.FrontBufferFormat = d3dpp.BackBufferFormat = D3DFMT_LE_X8R8G8B8;
#else
	d3dpp.BackBufferFormat = format;
#endif
	d3dpp.Windowed = windowed;
	d3dpp.hDeviceWindow = (HWND)hWnd;
	d3dpp.MultiSampleType = D3DMULTISAMPLE_NONE;
	d3dpp.MultiSampleQuality = 0;
	d3dpp.SwapEffect = D3DSWAPEFFECT_COPY;
	d3dpp.BackBufferCount = 1;
#ifdef _XBOX
	d3dpp.DisableAutoBackBuffer = TRUE;
	d3dpp.DisableAutoFrontBuffer = TRUE;
#endif
	d3dpp.EnableAutoDepthStencil = FALSE;
	d3dpp.AutoDepthStencilFormat = D3DFMT_D24S8;
	d3dpp.PresentationInterval = TRndDeviceManager::s_clientParams.m_disableVSync ? D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_DEFAULT;
	if (windowed)
		d3dpp.FullScreen_RefreshRateInHz = 0;
	else
		d3dpp.FullScreen_RefreshRateInHz = refreshRate;
#ifndef _XBOX
	gD3DPresentParams = d3dpp;
	HRESULT result;
	if (windowed)
		result = gpD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, NULL, createDeviceFlags, &d3dpp, &gpD3DDevice);
	else
		result = gpD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, (HWND)hWnd, createDeviceFlags, &d3dpp, &gpD3DDevice);
	SendMessage((HWND)hWnd, WM_SETFOCUS, 0, 0);
#else
	HRESULT result = gpD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, NULL, createDeviceFlags, &d3dpp, &gpD3DDevice);
#endif








#ifdef _XBOX
	ASSERTMSG(result!=D3DERR_DEVICELOST, TString("Failed to create D3D9 device (Device lost)"));
	ASSERTMSG(result!=D3DERR_INVALIDCALL, TString("Failed to create D3D9 device (Invalid call)"));
	ASSERTMSG(result!=D3DERR_NOTAVAILABLE, TString("Failed to create D3D9 device (Not available)"));
	ASSERTMSG(result!=D3DERR_OUTOFVIDEOMEMORY, TString("Failed to create D3D9 device (Out of video memory)"));


	gpD3DDevice->SetRenderState(D3DRS_ZENABLE, TRUE);
	gpD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);


	gpD3DDevice->SetShaderGPRAllocation(0, 32, 96);








	TRndResourceManager::Init(s_pVRAMHeap, s_VRAMSize, 0, 0);
#else



	ASSERTMSG(result!=D3DERR_DEVICELOST, TString("Failed to create D3D9 device (Device lost)"));
	ASSERTMSG(result!=D3DERR_INVALIDCALL, TString("Failed to create D3D9 device (Invalid call)"));
	ASSERTMSG(result!=D3DERR_NOTAVAILABLE, TString("Failed to create D3D9 device (Not available)"));
	ASSERTMSG(result!=D3DERR_OUTOFVIDEOMEMORY, TString("Failed to create D3D9 device (Out of video memory)"));
	if (result != D3D_OK)
		Abort("D3D device could not be created. Please make sure the latest DirectX and display drivers are installed.");

	gpD3DDevice->SetRenderState(D3DRS_ZENABLE, TRUE);
	gpD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
	TRndResourceManager::Init(s_pVRAMHeap, s_VRAMSize, 0, 0);
#endif
#ifndef _XBOX
	gpD3DDevice->GetRenderTarget(0, &gpD3DHardwareColorBuffer);
	int backBufferHeight = xResolution * 9 / 16;
	m_pDefaultDepthBuffer = new TRndTexture;
	m_pDefaultDepthBuffer->Allocate("Depth Buffer", xResolution, backBufferHeight, 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_D24S8, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_DEPTHBUFFER, 1);

	m_pDefaultBackBuffer = new TRndTexture;
	StrCpy(m_pDefaultBackBuffer->m_pName, "Default Back Buffer");
	m_pDefaultBackBuffer->m_flags = RND_TEXTUREUSAGE_COLORBUFFER | RND_TEXTUREUSAGE_NORELEASEONDEACTIVATE;
	m_pDefaultBackBuffer->m_width = xResolution;
	m_pDefaultBackBuffer->m_height = yResolution;
	m_pDefaultBackBuffer->m_depth = 1;
	m_pDefaultBackBuffer->m_pixelFormat = RND_PIXELFORMAT_32BIT_INTEGER;
	m_pDefaultBackBuffer->m_platformSpecific.AllocHandles(1);
	m_pDefaultBackBuffer->m_platformSpecific.m_pDX9ColorSurfaceHandle = gpD3DHardwareColorBuffer;

	m_pBackBufferRenderTarget = new TRndTexture;
	m_pBackBufferRenderTarget->Allocate("HDR Backbuffer", xResolution, backBufferHeight, 0, ST_TEXTUREDIMENSION_2D, bufferFmt, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);
	m_pBackBufferRenderTarget->BindDepth(m_pDefaultDepthBuffer);
	if (!m_pBackBufferRenderTarget)
		m_pBackBufferRenderTarget = m_pDefaultBackBuffer;

	TRndDeviceManager::s_clientParams.m_screenWidth = xResolution;
	TRndDeviceManager::s_clientParams.m_screenHeight = backBufferHeight;
	IStandard->base.pIF->pDynamicParams->ScreenResWidth = xResolution;
#else
	TRndPlatformDriver::InitEDRAM();





	const unsigned int usage = RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_ALLOC_PERSISTENT |
		RND_TEXTUREUSAGE_MULTISAMPLE_2 | RND_TEXTUREUSAGE_CLEARFIRSTUSE;

	m_pDefaultDepthBuffer = new TRndTexture;
	m_pDefaultDepthBuffer->Allocate("Depth Buffer", xResolution, yResolution, 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_D24FS8, usage | RND_TEXTUREUSAGE_DEPTHBUFFER, 1);

	m_pDefaultBackBuffer = new TRndTexture;
	m_pDefaultBackBuffer->Allocate("Back Buffer", xResolution, yResolution, 0, ST_TEXTUREDIMENSION_2D, bufferFmt, usage | RND_TEXTUREUSAGE_COLORBUFFER, 1);

	m_pBackBufferRenderTarget = m_pDefaultBackBuffer;
	m_pBackBufferRenderTarget->BindDepth(m_pDefaultDepthBuffer);

	m_pDefaultFrontBuffer = new TRndTexture;
	if (bufferFmt == RND_PIXELFORMAT_32BIT_HDR)
		m_pDefaultFrontBuffer->Allocate("Front Buffer", xResolution, yResolution, 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_FRONTBUFFER_101010, RND_TEXTUREUSAGE_TEXTURE, 1);
	else
		m_pDefaultFrontBuffer->Allocate("Front Buffer", xResolution, yResolution, 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_FRONTBUFFER_INTEGER, RND_TEXTUREUSAGE_TEXTURE, 1);

	D3DTexture* pResource = static_cast<D3DTexture*>(m_pDefaultFrontBuffer->GetPlatformSpecific().m_pDX9Handle[0]->GetResource());
	XGTEXTURE_DESC textureDesc;
	XGGetTextureDesc(pResource, 0, &textureDesc);

	unsigned int offset = XGGetMipLevelOffset(pResource, 0, 0);
	D3DLOCKED_RECT lock;
	pResource->LockRect(0, &lock, NULL, 0);
	unsigned char* pData = static_cast<unsigned char*>(lock.pBits) + offset;
	for (unsigned int y = 0; y < yResolution; ++y)
	{
		MemSet(pData, 0, textureDesc.RowPitch);
		pData += textureDesc.RowPitch;
	}
	pResource->UnlockRect(0);

	gpD3DHardwareColorBuffer = m_pDefaultBackBuffer->m_platformSpecific.m_pDX9ColorSurfaceHandle;
	gpD3DHardwareDepthBuffer = m_pDefaultBackBuffer->m_platformSpecific.m_pDX9DepthSurfaceHandle;
	gpD3DDevice->SetRenderState(D3DRS_PRESENTIMMEDIATETHRESHOLD, 8);
#endif



























	CreateBlurredBackBufferBands();


	TRndShaderLib::Init();

	TRndDriver::Init();


	gDisplayWindow = hWnd;

}



void TRndDisplayManager::ShutDown() // FUNCTION: SHH 0x1116d2b0 // FUNCTION: SHH360 0x82981da8
{
#ifdef _XBOX
	gpD3DDevice->UnsetAll();
#endif


	DeleteBlurredBackBufferBands();

#ifdef _XBOX
	m_pDefaultBackBuffer->m_platformSpecific.m_pDX9ColorSurfaceHandle = NULL;
	m_pBackBufferRenderTarget->m_platformSpecific.m_pDX9ColorSurfaceHandle = NULL;
#endif
	if (m_pBackBufferRenderTarget != m_pDefaultBackBuffer)
	{
		delete m_pBackBufferRenderTarget;
		m_pBackBufferRenderTarget = 0;
	}

#ifdef _XBOX
	TRndPlatformDriver::EvictAll(false);
#endif



	delete m_pDefaultBackBuffer;
	m_pDefaultBackBuffer = 0;

	delete m_pDefaultDepthBuffer;
	m_pDefaultDepthBuffer = 0;

#ifdef _XBOX
	TRndPlatformDriver::ShutdownEDRAM();
#endif

	TRndResourceManager::Shutdown();
	TRndShaderLib::Shutdown();
	TRndDriver::ShutDown();

#ifdef _XBOX
	gpD3DDevice->BlockUntilIdle();
#else
	gpD3DDevice->Release();
#endif
	gpD3D->Release();

	gpD3DDevice = 0;
	gpD3D = 0;
}




















void TRndDisplayManager::EndRendering(void* pHWnd, TRectangle* pSourceRect, TRectangle* pDestRect) // FUNCTION: SHH 0x1116d3d0 // FUNCTION: SHH360 0x82981f20
{
#ifdef _XBOX
	if (DebugRenderModeEnabled(RND_DEBUGMODE_DISABLEVSYNC))
		gpD3DDevice->SetRenderState(D3DRS_PRESENTINTERVAL, D3DPRESENT_INTERVAL_IMMEDIATE);
	else
		gpD3DDevice->SetRenderState(D3DRS_PRESENTINTERVAL, D3DPRESENT_INTERVAL_DEFAULT);
#else
	if (m_pDefaultBackBuffer != m_pBackBufferRenderTarget)
	{
		TRectangle destArea;
		TRectangle* pDestArea = 0;
		if (m_pBackBufferRenderTarget->Width() != m_pDefaultBackBuffer->Width() || m_pBackBufferRenderTarget->Height() != m_pDefaultBackBuffer->Height())
		{
			// Fit the render target across the back buffer at its own aspect ratio, centred, on black.
			pDestArea = &destArea;
			destArea.x = 0.0f;
			destArea.width = m_pDefaultBackBuffer->Width();
			float aspectRatio = (float)m_pBackBufferRenderTarget->Height() / (float)m_pBackBufferRenderTarget->Width();
			float height = destArea.width * aspectRatio;
			destArea.y = (m_pDefaultBackBuffer->Height() - height) * 0.5f;
			destArea.height = height;
			TRndCameraState::PushCurrent(0);
			TRndCameraState::BeginContext(0, false);
			TRndCameraState::SetRenderTarget(m_pDefaultBackBuffer, true);
			TRndDriver::ClearFrameBuffer(1, TColor(255, 0, 0, 0), 1.0f, 0);
			TRndCameraState::EndContext();
			TRndCameraState::PopCurrent();
		}
		m_pDefaultBackBuffer->CopyBuffer(m_pBackBufferRenderTarget, 0, pDestArea);
	}
#endif
	TRndDriver::ApplyQueuedGammaChangeIfAny();
	TRndVisualHintManager::Clean();
#ifdef _XBOX
	m_pDefaultBackBuffer->SetDiscardFlag();
	m_pDefaultFrontBuffer->SetDiscardFlag();
	m_pDefaultDepthBuffer->SetDiscardFlag();

	gpD3DDevice->SynchronizeToPresentationInterval();
	const bool canResolve = (m_pDefaultBackBuffer->m_flags & RND_TEXTUREUSAGE_CANRESOLVE) != 0;
	const bool cached = (m_pDefaultBackBuffer->m_flags & RND_TEXTUREUSAGE_RENDERTARGET_CACHED) != 0;
	const bool bound = (m_pDefaultBackBuffer->m_flags & RND_TEXTUREUSAGE_RENDERTARGET_BOUND) != 0;
	if (canResolve || cached || bound)
	{
		m_pDefaultFrontBuffer->CopyBuffer(m_pDefaultBackBuffer, NULL, NULL);
	}

	gpD3DDevice->SetShaderGPRAllocation(0, 0, 0);
	gpD3DDevice->Swap(m_pDefaultFrontBuffer->m_platformSpecific.m_pDX9Handle[0]->GetResource(), NULL);
	gpD3DDevice->SetShaderGPRAllocation(0, 32, 96);
#else
	HRESULT hr;
	if (!pHWnd)
	{
		hr = gpD3DDevice->Present(0, 0, (HWND)gDisplayWindow, 0);
	}
	else
	{
		RECT rcSrc;
		RECT* prcSrc;
		if (pSourceRect)
		{
			prcSrc = &rcSrc;
			prcSrc->left = (LONG)pSourceRect->x;
			prcSrc->top = (LONG)pSourceRect->y;
			prcSrc->right = (LONG)(pSourceRect->x + pSourceRect->width);
			prcSrc->bottom = (LONG)(pSourceRect->y + pSourceRect->height);
		}
		else
			prcSrc = 0;
		RECT rcDst;
		RECT* prcDst;
		if (pDestRect)
		{
			prcDst = &rcDst;
			prcDst->left = (LONG)pDestRect->x;
			prcDst->top = (LONG)pDestRect->y;
			prcDst->right = (LONG)(pDestRect->x + pDestRect->width);
			prcDst->bottom = (LONG)(pDestRect->y + pDestRect->height);
		}
		else
			prcDst = 0;
		hr = gpD3DDevice->Present(prcSrc, prcDst, (HWND)pHWnd, 0);
	}
	if (hr == D3DERR_DEVICELOST)
	{
		TRndDeviceManager::OnDeactivate();
		TRndDeviceManager::OnActivate(true);
		m_pDefaultBackBuffer->m_platformSpecific.m_pDX9ColorSurfaceHandle = gpD3DHardwareColorBuffer;
	}
	if (hr != D3D_OK)
		Abort("Driver internal error detected. If the problem persists please double check all drivers are the latest or reduce graphic settings.");
#endif

	s_bIsRendering = false;
	TRndPlatformDriver::ResetQueryCount();
	static bool s_bShaderReload = false;
	if (s_bShaderReload)
	{
		TRndShaderLib::Reload();
		s_bShaderReload = false;
	}
}



void TRndDisplayManager::EnableConditionalNode(TRndConditionalNode* pNode) // FUNCTION: SHH 0x1116d7f0 // FUNCTION: SHH360 0x82981e98
{
#ifdef _XBOX
	if (TRndDriver::GetRenderMode() == RND_MODE_CONDITIONALPASS || TRndDriver::GetRenderMode() == RND_MODE_NORMAL)
	{
		if (pNode->m_bSurvey)
		{












			if (pNode->m_bBegin)
				gpD3DDevice->BeginConditionalSurvey(pNode->m_id, D3DSURVEYBEGIN_CULLGEOMETRY);
			else
				gpD3DDevice->EndConditionalSurvey(0);
		}
		else
		{









			if (pNode->m_bBegin)
				gpD3DDevice->BeginConditionalRendering(pNode->m_id);
			else
				gpD3DDevice->EndConditionalRendering();
		}
	}
#endif
}






void TRndDisplayManager::RestoreHiDepthAndStencil() // FUNCTION: SHH 0x1116d800 // FUNCTION: SHH360 0x82981f18
{
}











































































#ifndef _XBOX
void TRndDeviceManager::AddManagedTexture(TRndTexture* texture) // FUNCTION: SHH 0x1116d810
{
	if (!gDisableTextureCaching)
	{
		if (!gTextureCacheInitialized)
		{
			gNumCachedTextures = 0;
			for (unsigned int i = 0; i < MAX_NUM_CACHED_TEXTURES; ++i)
			{
				gCachedTextures[i] = 0;
			}
			gTextureCacheInitialized = true;
		}
		bool found = false;
		for (unsigned int j = 0; j < gNumCachedTextures; ++j)
		{
			if (gCachedTextures[j] == texture)
			{
				found = true;
			}
		}
		if (!found)
		{
			ASSERT(gNumCachedTextures < MAX_NUM_CACHED_TEXTURES);
			if (gNumCachedTextures < MAX_NUM_CACHED_TEXTURES)
			{
				gCachedTextures[gNumCachedTextures] = texture;
				++gNumCachedTextures;
			}
		}
	}
}













































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































void TRndDeviceManager::RemoveManagedTexture(TRndTexture* texture) // FUNCTION: SHH 0x1116d910
{
	if (!gDisableTextureCaching)
	{
		for (unsigned int i = 0; i < gNumCachedTextures; ++i)
		{
			if (gCachedTextures[i] == texture)
			{
				gCachedTextures[i] = 0;
				if (i == gNumCachedTextures - 1)
				{
					--gNumCachedTextures;
				}
			}
		}
	}
}






static void ReleaseCachedResources() // FUNCTION: SHH 0x1116de40 static ReleaseCachedResources
{
	TRndResource::ReleaseManaged();
	for (unsigned int i = 0; i < gNumCachedTextures; ++i)
	{
		gDisableTextureCaching = true;
		if (gCachedTextures[i])
		{
			Trace(TErrorString("\tDeallocating %s", gCachedTextures[i]->GetName()));
			gCachedTextures[i]->Deallocate();
			Trace("\tDone deallocating");
		}
		gDisableTextureCaching = false;
	}
	if (gpD3DHardwareColorBuffer)
	{
		TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16));
		gpD3DHardwareColorBuffer->Release();
		gpD3DHardwareColorBuffer = 0;
	}
}

void TRndDeviceManager::OnDeactivate() // FUNCTION: SHH 0x1116dd70
{
	Trace("eGraphics: Application lost focus...");
	if (!IsActivated())
		return;
	ReleaseCachedResources();
	s_bActivated = false;
	Trace("eGraphics: Done deactivating");
}

void TRndDeviceManager::ScanManagedTexturesForConsistency() // FUNCTION: SHH 0x1116dfb0
{
	// Original bug: non-static local resets to 0 on every call.
	unsigned int lastScanTime = 0;
	unsigned int currentTime = static_cast<unsigned int>(s_currentTimeMs);
	if (IsActivated() && currentTime - lastScanTime > 2000)
	{
		bool bNeedReset = false;
		for (unsigned int i = 0; i < gNumCachedTextures; ++i)
		{
			if (gCachedTextures[i])
			{
				if ((gCachedTextures[i]->m_flags & RND_TEXTUREUSAGE_RENDERTARGET) && !gCachedTextures[i]->m_platformSpecific.m_pDX9ColorSurfaceHandle)
				{
					bNeedReset = true;
				}
				if ((gCachedTextures[i]->m_flags & RND_TEXTUREUSAGE_DEPTHBUFFER) && !gCachedTextures[i]->m_platformSpecific.m_pDX9DepthSurfaceHandle)
				{
					bNeedReset = true;
				}
			}
		}
		if (bNeedReset)
		{
			Log("eGraphics Info: Some render targets could not be reallocated on app activate. Will retry every 2 secs...");
			Log("Deactivating...");
			OnDeactivate();
			Log("Activating...");
			OnActivate(false);
			Log("Done!");
		}
		lastScanTime = currentTime;
	}
}





void TRndDeviceManager::OnActivate(bool bForce) // FUNCTION: SHH 0x1116d980
{
	Trace("eGraphics: Application gained focus...");
	if (IsActivated())
		return;
	s_bActivated = true;
	HRESULT hr = gpD3DDevice->TestCooperativeLevel();
	if (hr == D3D_OK)
		return;
	while (hr != D3DERR_DEVICENOTRESET)
	{
		Threading_Sleep(0.0f, false);
		hr = gpD3DDevice->TestCooperativeLevel();
	}
	TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Enter();
	if (gpD3DDevice)
		gpD3DDevice->EvictManagedResources();
	gpD3DDevice->Reset(&gD3DPresentParams);
	gpD3DDevice->GetRenderTarget(0, &gpD3DHardwareColorBuffer);
	TCriticalSection::StdCriticalSection(STD_CRITSEC_unk16).Exit();
	Mem_PushCategory("TextureBuffers", MEMORYGROUP_PROGRAMMING);
	for (unsigned int i = 0; i < gNumCachedTextures; ++i)
	{
		if (gCachedTextures[i])
		{
			unsigned int usageFlags = gCachedTextures[i]->UsageFlags();
			unsigned int allocFlags;
			if (gCachedTextures[i]->m_bSharesDepth)
				allocFlags = usageFlags & ~RND_TEXTUREUSAGE_DEPTHBUFFER;
			else if (usageFlags & RND_TEXTUREUSAGE_DEPTHBUFFER)
				allocFlags = usageFlags & ~RND_TEXTUREUSAGE_COLORBUFFER;
			else
				allocFlags = usageFlags;
			gDisableTextureCaching = true;
			Trace(TErrorString("\tAllocating %s", gCachedTextures[i]->GetName()));
			gCachedTextures[i]->Allocate(gCachedTextures[i]->m_pName, gCachedTextures[i]->Width(), gCachedTextures[i]->Height(), gCachedTextures[i]->Depth(), gCachedTextures[i]->Dimension(), gCachedTextures[i]->PixelFormat(), allocFlags, 1);
			Trace("\tDone allocating");
			gDisableTextureCaching = false;
			gCachedTextures[i]->m_flags = usageFlags;
		}
	}
	for (unsigned int j = 0; j < gNumCachedTextures; ++j)
	{
		if (gCachedTextures[j] && gCachedTextures[j]->m_bSharesDepth)
		{
			TRndTexture* pSharedDepth = gCachedTextures[j]->m_pSharedDepth;
			gCachedTextures[j]->m_platformSpecific.m_pDX9DepthSurfaceHandle = pSharedDepth->m_platformSpecific.m_pDX9DepthSurfaceHandle;
		}
	}
	Mem_PopCategory("TextureBuffers");
	TRndResource::RestoreManaged();
	s_resetRenderTargets = bForce;
	s_renderTargetsWereReset = true;
	Trace("eGraphics: Done activating");
}
#endif

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82981480 ?Release@Direct3D@@SAKXZ
// FUNCTION: SHH360 0x82981488 ?CreateDevice@Direct3D@@SAJIW4_D3DDEVTYPE@@PAXKPAU_D3DPRESENT_PARAMETERS_@@PAPAUD3DDevice@@@Z
// FUNCTION: SHH360 0x829814a8 ?SetGammaRamp@D3DDevice@@QAAXIKPBU_D3DGAMMARAMP@@@Z

// FUNCTION: SHH360 0x82981470 static Direct3DCreate9
// FUNCTION: SHH360 0x82981490 static D3DDevice_SetRenderState
