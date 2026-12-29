#ifdef _XBOX
#include "../dx9/RndDriver_DX9.hpp"
#include "../../system/RndMemory.h"
#include "../../../../StdOS/StdThreading.h"
#include "StdMemory.h"
#include "../../material/RndTexture.h"
struct TRndEDRAMCache
{
	TRndTexture* m_pTexture;
	D3DSurface* m_pSurface;
	TRndPool* m_pPool;
	unsigned short m_mipLevel;
	unsigned short m_faceID;
};

enum { RND_RECYCLABLE_SURFACES_MAX = 128 };

// GLOBAL: SHH360 0x835deb38
static TRndEDRAMCache s_liveSurfaces[32] = {};
// GLOBAL: SHH360 0x835ded38
static D3DSurface* s_pDeadSurfaces[RND_RECYCLABLE_SURFACES_MAX] = {};
// GLOBAL: SHH360 0x835def38
static TRndHeap* s_pEDRAMHeap = NULL;
// GLOBAL: SHH360 0x835def3c
static unsigned int s_numDeadSurfaces = 0;
// GLOBAL: SHH360 0x835def40
static unsigned int s_numLiveSurfaces = 0;
#include <xgraphics.h>


inline void TRndPlatformDriver::FlagAsDirty(TRndTexture* pTexture, const unsigned int renderTargetIndex) // FUNCTION: SHH360 0x8298e8c8
{
	if (m_frameBufferFlags & (1 << renderTargetIndex))
	{
		pTexture->m_flags &= ~RND_TEXTUREUSAGE_RENDERTARGET_CACHED;
		pTexture->m_flags |= RND_TEXTUREUSAGE_CANRESOLVE;
	}
}




void TRndPlatformDriver::InitEDRAM() // FUNCTION: SHH360 0x8298ea28
{
	s_pEDRAMHeap = new TRndHeap;
	s_pEDRAMHeap->Init(0, 2048, 3600);

	InitSurfacePool(RND_RECYCLABLE_SURFACES_MAX);
}

void TRndPlatformDriver::ShutdownEDRAM() // FUNCTION: SHH360 0x8298ebb8
{
	ShutdownSurfacePool();

	delete s_pEDRAMHeap;
	s_pEDRAMHeap = 0;
}



bool TRndPlatformDriver::FreeOldSurfaces() // FUNCTION: SHH360 0x8298ea98
{

	int threadIndex = Threading_GetCurrentThreadIndex();
	g_bAllocatingSurface[threadIndex] = true;


	bool bFreed = false;

	for (unsigned int i = 0; i < s_numDeadSurfaces; ++i)
	{
		D3DSurface* pDeadSurface = s_pDeadSurfaces[i];

		if (!pDeadSurface->IsSet(gpD3DDevice) && !pDeadSurface->IsBusy())
		{
			ASSERTMSG(pDeadSurface->ReferenceCount <= 1, "Surface is referenced!");

			pDeadSurface->Release();

			// The replacement surface waits until the next sweep.


			s_pDeadSurfaces[i] = s_pDeadSurfaces[--s_numDeadSurfaces];

			bFreed = true;
		}
	}

	g_bAllocatingSurface[threadIndex] = false;

	return bFreed;
}


bool TRndPlatformDriver::AttemptResolve(TRndTexture* pSrcTexture, TRndTexture* pDestTexture, TRectangle* pSrcArea, TRectangle* pDestArea) // FUNCTION: SHH360 0x8298ef28
{

	if (m_bTiledRendering)
		return false;

	if (pSrcTexture->m_flags & RND_TEXTUREUSAGE_DEPTHTEXTURECONTAINER)
		pSrcTexture = pSrcTexture->m_pSharedDepth;


	TRndEDRAMCache* pLocation = pSrcTexture->m_platformSpecific.m_pEDRAMLocation;


	if (pLocation)
	{

		if (pSrcTexture->m_flags & RND_TEXTUREUSAGE_RENDERTARGET_BOUND)
		{
			unsigned int index = pSrcTexture->m_platformSpecific.m_renderTargetIndex;

			FlagAsDirty(pSrcTexture, index);


			return Resolve(index, pSrcTexture, pDestTexture, pLocation->m_mipLevel, pLocation->m_faceID, pSrcArea, pDestArea);
		}



		if ((pSrcTexture->m_flags & RND_TEXTUREUSAGE_CANRESOLVE) && !(pDestTexture->m_flags & RND_TEXTUREUSAGE_RENDERTARGET_CACHED))
		{







			TRndTexture* pColor = m_frameBuffer.m_buffer[0].m_pTexture;
			TRndTexture* pDepth = m_frameBuffer.m_buffer[4].m_pTexture;
			D3DSurface* pSurface = pSrcTexture->m_platformSpecific.m_pRenderTargetSurfaceHandle;

			bool bDepth = false;
			if (pSrcTexture->m_flags & RND_TEXTUREUSAGE_COLORBUFFER)
			{
				gpD3DDevice->SetRenderTarget(0, pSurface);
			}
			else
			{

				gpD3DDevice->SetRenderTarget(0, 0);
				gpD3DDevice->SetDepthStencilSurface(pSurface);
				bDepth = true;
			}


			bool bResolved = Resolve(0, pSrcTexture, pDestTexture, pLocation->m_mipLevel, pLocation->m_faceID, pSrcArea, pDestArea);


			gpD3DDevice->SetRenderTarget(0, pColor ? pColor->m_platformSpecific.m_pRenderTargetSurfaceHandle : 0);

			if (bDepth)
			{
				gpD3DDevice->SetDepthStencilSurface(pDepth ? pDepth->m_platformSpecific.m_pRenderTargetSurfaceHandle : 0);
			}




			return bResolved;
		}
	}


	return false;
}



bool TRndPlatformDriver::Evict(TRndTexture* pTexture, bool bPreserveContents, bool bIgnoreReferenceCounting) // FUNCTION: SHH360 0x8298f0e0
{
	TRndTexture_PlatformSpecific& platform = pTexture->m_platformSpecific;
	TRndEDRAMCache* pLocation = platform.m_pEDRAMLocation;


	if (pLocation)
	{

		if (bIgnoreReferenceCounting)
			platform.m_renderTargetRefCounter = 0;


		if (platform.m_renderTargetRefCounter)
			return false;

		if (bPreserveContents && !(pTexture->m_flags & RND_TEXTUREUSAGE_DISABLEAUTOFLUSH))
			AttemptResolve(pTexture, pTexture, 0, 0);


		pLocation->m_pPool->Free();
		pLocation->m_pPool = 0;


		ASSERTMSG(s_numDeadSurfaces < RND_RECYCLABLE_SURFACES_MAX, "Too many dead surfaces!");

		s_pDeadSurfaces[s_numDeadSurfaces++] = platform.m_pRenderTargetSurfaceHandle;
		if (platform.m_pZPrePassSurfaceHandle && platform.m_pZPrePassSurfaceHandle != platform.m_pRenderTargetSurfaceHandle)
			s_pDeadSurfaces[s_numDeadSurfaces++] = platform.m_pZPrePassSurfaceHandle;









		platform.m_pRenderTargetSurfaceHandle = 0;
		platform.m_pZPrePassSurfaceHandle = 0;


		TRndEDRAMCache& last = s_liveSurfaces[--s_numLiveSurfaces];
		last.m_pTexture->m_platformSpecific.m_pEDRAMLocation = platform.m_pEDRAMLocation;
		*platform.m_pEDRAMLocation = last;

		platform.m_pEDRAMLocation = 0;

		if (pTexture->m_flags & RND_TEXTUREUSAGE_RENDERTARGET_BOUND)
		{
			m_frameBuffer.m_bufferSetFlags &= ~(1 << platform.m_renderTargetIndex);
			m_frameBuffer.m_buffer[platform.m_renderTargetIndex].Clear();
		}

		if (pTexture->m_pSharedDepth)
		{
			unsigned short& refCount = pTexture->m_pSharedDepth->m_platformSpecific.m_renderTargetRefCounter;
			if (refCount)
				refCount--;
		}

		pTexture->m_flags &= ~RND_TEXTUREUSAGE_RENDERTARGET_BOUND;
		pTexture->m_flags &= ~RND_TEXTUREUSAGE_CANRESOLVE;

		return true;
	}





	else if (pTexture->m_flags & RND_TEXTUREUSAGE_DEPTHTEXTURECONTAINER)
		return Evict(pTexture->m_pSharedDepth, true, false);


	return false;
}


void TRndPlatformDriver::EvictAll(bool bPreserveContents) // FUNCTION: SHH360 0x8298f2f0
{
	for (unsigned int i = 0; i < s_numLiveSurfaces; ++i)
	{
		if (Evict(s_liveSurfaces[i].m_pTexture, bPreserveContents, true))
			--i;
	}
}



























































































































































































void TRndPlatformDriver::AllocateEDRAMForRenderTargets(const TRndFrameBuffer& newFrameBuffer) // STUB: SHH360 0x8298f6b0 // The XDK merges the color and depth surface creation exit paths.
{

	unsigned int currentBufferFlags = m_frameBuffer.m_bufferSetFlags;
	unsigned int idx = 0;

	while (currentBufferFlags)
	{
		if (currentBufferFlags & 1)
		{
			TRndFrameBuffer::TRenderTarget& currentBuffer = m_frameBuffer.m_buffer[idx];
			TRndTexture* pCurrentTexture = currentBuffer.m_pTexture;


			FlagAsDirty(pCurrentTexture, idx);

			bool bRefDecrement = true;


			if (!(pCurrentTexture->m_flags & RND_TEXTUREUSAGE_ALLOC_PERSISTENT))
			{
				const TRndFrameBuffer::TRenderTarget& newBuffer = newFrameBuffer.m_buffer[idx];
				TRndTexture* pNewTexture = newBuffer.m_pTexture;


				if (pCurrentTexture != pNewTexture)
				{
					Evict(pCurrentTexture, true, false);
					bRefDecrement = false;
				}
				else if (currentBuffer.m_description != newBuffer.m_description)
				{
					if (!(pCurrentTexture->m_flags & RND_TEXTUREUSAGE_DISABLEAUTOFLUSH))
						AttemptResolve(pCurrentTexture, pCurrentTexture, NULL, NULL);
				}
			}
			TRndTexture* pDepthTexture = pCurrentTexture->m_pSharedDepth;
			if (pDepthTexture && bRefDecrement)
			{
				unsigned short& refCount = pDepthTexture->m_platformSpecific.m_renderTargetRefCounter;
				if (refCount)
					--refCount;
			}

			pCurrentTexture->m_flags &= ~RND_TEXTUREUSAGE_RENDERTARGET_BOUND;
		}

		currentBufferFlags >>= 1;
		++idx;
	}
	enum { RENDER_TARGET_MASK = 0x1f };
	m_frameBufferWriteable &= ~RENDER_TARGET_MASK;
	m_frameBufferFlags &= ~RENDER_TARGET_MASK;


	unsigned int newIdx = 0;

	unsigned int newBufferFlags = newFrameBuffer.m_bufferSetFlags;

	while (newBufferFlags)
	{
		if (newBufferFlags & 1)
		{

			const TRndFrameBuffer::TRenderTarget& renderTarget = newFrameBuffer.m_buffer[newIdx];
			TRndTexture* pTexture = renderTarget.m_pTexture;
			TRndTexture_PlatformSpecific& platformData = pTexture->m_platformSpecific;
			TRndEDRAMCache* pCache = platformData.m_pEDRAMLocation;
			pTexture->m_flags &= ~RND_TEXTUREUSAGE_DISCARD;
			pTexture->m_flags |= RND_TEXTUREUSAGE_RENDERTARGET_BOUND;



			if (pCache || !(pTexture->m_flags & RND_TEXTUREUSAGE_DEPTHTEXTURECONTAINER))
			{
				if (!pCache)
				{
					unsigned int surfaceHeight = pTexture->Height();
					D3DMULTISAMPLE_TYPE multiSampleType = D3DMULTISAMPLE_NONE;



					if (m_bAllowAntiAliasing)
					{
						multiSampleType = (D3DMULTISAMPLE_TYPE)platformData.m_multiSampleFormat;


						if (multiSampleType == D3DMULTISAMPLE_2_SAMPLES)
						{

							surfaceHeight = XGNextMultiple(pTexture->Height() / 2, 32);
						}
					}

					unsigned int colorTileSize = XGSurfaceSize(pTexture->Width(), surfaceHeight, (D3DFORMAT)platformData.m_renderTargetFormat, multiSampleType);
					unsigned int hizTileSize = XGHierarchicalZSize(pTexture->Width(), pTexture->Height(), multiSampleType);
					unsigned int bIsColorBuffer = pTexture->m_flags & RND_TEXTUREUSAGE_COLORBUFFER;
					eRndAllocationPolicy allocPolicy = bIsColorBuffer ? RND_MEM_ALLOC_FROMTOP : RND_MEM_ALLOC_FROMBOTTOM;
					bool bAllocHiZ = !bIsColorBuffer;
					TRndPool* pAllocation = s_pEDRAMHeap->AllocEDRAM(colorTileSize, hizTileSize, allocPolicy, bAllocHiZ);


					if (!pAllocation)
					{
						EvictIfNotUsed(colorTileSize, allocPolicy);


						pAllocation = s_pEDRAMHeap->AllocEDRAM(colorTileSize, hizTileSize, allocPolicy, bAllocHiZ);

						ASSERTMSG(pAllocation, "Out of EDRAM for color surface!");
					}




					unsigned int colorTile, hiZTile;
					pAllocation->GetEDRAMAddress(colorTile, hiZTile);
					if (!bAllocHiZ)
						hiZTile = 0;


					pCache = &s_liveSurfaces[s_numLiveSurfaces++];

					pCache->m_pTexture = pTexture;
					pCache->m_pPool = pAllocation;
					platformData.m_pEDRAMLocation = pCache;


					unsigned int retVal;

					if (pTexture->m_flags & RND_TEXTUREUSAGE_COLORBUFFER)
						retVal = CreateRenderTarget(pTexture->Width(), surfaceHeight, platformData.m_renderTargetFormat, multiSampleType, 0, &platformData.m_pRenderTargetSurfaceHandle, colorTile);
					else
						retVal = CreateDepthStencil(pTexture->Width(), surfaceHeight, platformData.m_renderTargetFormat, multiSampleType, 0, &platformData.m_pRenderTargetSurfaceHandle, colorTile, hiZTile);

					if (retVal != D3D_OK)
					{

						while (!FreeOldSurfaces()) {}

						if (pTexture->m_flags & RND_TEXTUREUSAGE_COLORBUFFER)
							retVal = CreateRenderTarget(pTexture->Width(), surfaceHeight, platformData.m_renderTargetFormat, multiSampleType, 0, &platformData.m_pRenderTargetSurfaceHandle, colorTile);
						else
							retVal = CreateDepthStencil(pTexture->Width(), surfaceHeight, platformData.m_renderTargetFormat, multiSampleType, 0, &platformData.m_pRenderTargetSurfaceHandle, colorTile, hiZTile);

						ASSERTMSG(retVal == D3D_OK, "Couldn't allocate D3D surface!!!");
					}

					if (!(pTexture->m_flags & RND_TEXTUREUSAGE_COLORBUFFER))
					{
						if (retVal == D3D_OK)
						{

							if (surfaceHeight != pTexture->Height())
							{
								retVal = CreateDepthStencil(pTexture->Width(), pTexture->Height(), platformData.m_renderTargetFormat, multiSampleType, 0, &platformData.m_pZPrePassSurfaceHandle, colorTile, hiZTile);

								if (retVal != D3D_OK)
								{

									while (!FreeOldSurfaces()) {}

									retVal = CreateDepthStencil(pTexture->Width(), pTexture->Height(), platformData.m_renderTargetFormat, multiSampleType, 0, &platformData.m_pZPrePassSurfaceHandle, colorTile, hiZTile);

									ASSERTMSG(retVal == D3D_OK, "Couldn't allocate D3D surface!!!");
								}
							}
							else
							{
								platformData.m_pZPrePassSurfaceHandle = platformData.m_pRenderTargetSurfaceHandle;
							}
						}
					}




					pTexture->m_flags &= ~RND_TEXTUREUSAGE_RENDERTARGET_CACHED;
					pTexture->m_flags &= ~RND_TEXTUREUSAGE_CANRESOLVE;
				}



				pCache->m_mipLevel = renderTarget.m_mipLevel;
				pCache->m_faceID = renderTarget.m_faceID;
			}

			TRndTexture* pSharedDepth = pTexture->m_pSharedDepth;
			if (pSharedDepth)
			{

				pSharedDepth->m_platformSpecific.m_renderTargetRefCounter++;
			}

			platformData.m_renderTargetIndex = newIdx;
		}

		newBufferFlags >>= 1;
		++newIdx;
	}
}


// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x8298e6b8 ?CreateRenderTarget@D3DDevice@@QAAJIIW4_D3DFORMAT@@W4_D3DMULTISAMPLE_TYPE@@KHPAPAUD3DSurface@@PBU_D3DSURFACE_PARAMETERS@@@Z
// FUNCTION: SHH360 0x8298e728 ?CreateDepthStencilSurface@D3DDevice@@QAAJIIW4_D3DFORMAT@@W4_D3DMULTISAMPLE_TYPE@@KHPAPAUD3DSurface@@PBU_D3DSURFACE_PARAMETERS@@@Z
// FUNCTION: SHH360 0x8298e7d0 ?IsBusy@D3DResource@@QAAHXZ
// FUNCTION: SHH360 0x8298e7d8 ?IsSet@D3DResource@@QAAHPAUD3DDevice@@@Z
// FUNCTION: SHH360 0x8298e7e0 XGNextMultiple
// FUNCTION: SHH360 0x8298e7f8 XGSurfaceSize
// FUNCTION: SHH360 0x8298e870 XGHierarchicalZSize

#endif
