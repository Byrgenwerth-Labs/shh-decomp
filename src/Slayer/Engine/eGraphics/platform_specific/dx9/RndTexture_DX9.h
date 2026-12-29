#ifndef RNDTEXTURE_DX9_H
#define RNDTEXTURE_DX9_H
#ifdef _XBOX
struct D3DBaseTexture;
struct D3DSurface;
struct TRndEDRAMCache;
struct TRndTextureResource
{
	D3DBaseTexture* m_pResource;
	void* m_address;
	unsigned int m_allocType;
	unsigned int m_flags;
	void* GetAddress() { return m_address; }
	D3DBaseTexture* GetResource() { return m_pResource; } // FUNCTION: SHH360 0x82877100
};
#else
struct IDirect3DBaseTexture9;
struct IDirect3DSurface9;
#endif
struct TArchiveReadFile;
struct TSYTImageHeader;
struct TRndTexture_PlatformSpecific
{
#ifdef _XBOX
	TRndTextureResource** m_pDX9Handle;
	TRndTextureResource* m_ActivepDX9Handle;
	D3DSurface* m_pDX9ColorSurfaceHandle;
	D3DSurface* m_pDX9DepthSurfaceHandle;
	D3DSurface* m_pRenderTargetSurfaceHandle;
	D3DSurface* m_pZPrePassSurfaceHandle;
#else
	IDirect3DBaseTexture9** m_pDX9Handle;
	IDirect3DBaseTexture9* m_ActivepDX9Handle;
	IDirect3DSurface9* m_pDX9ColorSurfaceHandle;
	IDirect3DSurface9* m_pDX9DepthSurfaceHandle;
	IDirect3DSurface9* m_pRenderTargetSurfaceHandle;
	IDirect3DSurface9* m_pZPrePassSurfaceHandle;
#endif
	unsigned char** m_pDataAddress;
	unsigned int m_allocType;
	unsigned int m_multiSampleFormat;
	unsigned short m_renderTargetRefCounter;
	unsigned short m_renderTargetIndex;
	unsigned int m_memorySize;
#ifdef _XBOX
	unsigned int m_renderTargetFormat;
	TRndEDRAMCache* m_pEDRAMLocation;
#endif
	void Clear(); void SetActiveHandle(unsigned int index) { if (m_pDX9Handle) m_ActivepDX9Handle = m_pDX9Handle[index]; }
	void AllocHandles(unsigned int numHandles);
#ifdef _XBOX
	bool LoadFromArchive(TArchiveReadFile& archive, TSYTImageHeader& header, void* pFileMemoryBlock);
#else
	bool LoadFromArchive(TArchiveReadFile& archive, TSYTImageHeader& header);
#endif
};
inline void TRndTexture_PlatformSpecific::Clear() // FUNCTION: SHH 0x1106a100 // FUNCTION: SHH360 0x8287f1c0
{
	m_pDX9Handle = 0;
	m_pDX9ColorSurfaceHandle = 0;
	m_pDX9DepthSurfaceHandle = 0;
	m_pRenderTargetSurfaceHandle = 0;
	m_pZPrePassSurfaceHandle = 0;
	m_ActivepDX9Handle = 0;
	m_pDataAddress = 0;
	m_allocType = 0;
	m_multiSampleFormat = 0;
	m_renderTargetRefCounter = 0;
	m_renderTargetIndex = 0;
#ifdef _XBOX
	m_renderTargetFormat = 0;
	m_pEDRAMLocation = 0;
#endif
	m_memorySize = 0;
}

#include "StdTrivialMemoryPool.h"

inline void TRndTexture_PlatformSpecific::AllocHandles(unsigned int numHandles)
{
#ifdef _XBOX
	m_pDX9Handle = array_pool_new<TRndTextureResource*>(numHandles);
#else
	m_pDX9Handle = array_pool_new<IDirect3DBaseTexture9*>(numHandles);
#endif
	m_pDataAddress = array_pool_new<unsigned char*>(numHandles);
	for (unsigned int i = 0; i < numHandles; ++i)
	{
		m_pDX9Handle[i] = 0;
		m_pDataAddress[i] = 0;
	}
}
#endif
