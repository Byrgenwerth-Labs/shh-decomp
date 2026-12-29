#ifdef _XBOX
#include "../../system/RndResourceManager.h"
#include "../dx9/RndDriver_DX9.h"
#include "StdTrivialMemoryPool.h"
#include "StdMem_util.h"
#include "StdSimple.h"
#include "StdAssert.h"

#include "../../material/RndTexture.h"
#include <xgraphics.h>





















void TRndResourceManager::Init(void* pHeapBaseAddress, unsigned int heapSize, void* pMainBaseAddress, unsigned int mainHeapSize) // FUNCTION: SHH360 0x82990178
{
}


void TRndResourceManager::Shutdown() // FUNCTION: SHH360 0x82990180
{
}


void TRndResourceManager::OnMapUnload() // FUNCTION: SHH360 0x82990188
{
}



D3DVertexBuffer* TRndResourceManager::CreateVertexBuffer(unsigned int size, unsigned int usageFlags, unsigned int memFlags) // FUNCTION: SHH360 0x82990190
{
	D3DVertexBuffer* handle;

	TTrivialMemoryPool::Enable();
	gpD3DDevice->CreateVertexBuffer(size, usageFlags, 0, static_cast<D3DPOOL>(memFlags), &handle, 0);
	TTrivialMemoryPool::Disable();


	return handle;
}


void TRndResourceManager::Destroy(D3DVertexBuffer* handle) // FUNCTION: SHH360 0x829901d0
{
	StdSystemMemTracker::UnRegister(handle);


	ASSERTMSG(handle->IsSet(gpD3DDevice)==FALSE, "Vertex buffer bound to D3D device!");


	if (handle->IsBusy())
	{
		Log("Vertex Buffer still in use... blocking until it is freed.");
	}

	handle->BlockUntilNotBusy();

	handle->Release();
}



D3DIndexBuffer* TRndResourceManager::CreateIndexBuffer(unsigned int size, unsigned int usageFlags, unsigned int stride, unsigned int memFlags) // FUNCTION: SHH360 0x829902c0
{
	D3DIndexBuffer* handle;

	TTrivialMemoryPool::Enable();
	gpD3DDevice->CreateIndexBuffer(size, usageFlags, static_cast<D3DFORMAT>(stride), static_cast<D3DPOOL>(memFlags), &handle, 0);
	TTrivialMemoryPool::Disable();


	return handle;
}


void TRndResourceManager::Destroy(D3DIndexBuffer* handle) // FUNCTION: SHH360 0x82990308
{
	StdSystemMemTracker::UnRegister(handle);


	ASSERTMSG(handle->IsSet(gpD3DDevice)==FALSE, "Index buffer bound to D3D device!");


	if (handle->IsBusy())
	{
		Log("Index Buffer still in use... blocking until it is freed.");
	}

	handle->BlockUntilNotBusy();

	handle->Release();
}



void TRndResourceManager::GetTextureSize(unsigned int width, unsigned int height, unsigned int depth, unsigned int levels, const D3DFORMAT format, eRndTextureType texType, unsigned int& baseSize, unsigned int& mipSize) // FUNCTION: SHH360 0x829903f8
{
	bool bCompressed;
	switch (format)
	{
	case D3DFMT_DXT1: case D3DFMT_DXT3: case D3DFMT_DXT5: case D3DFMT_DXN:
		bCompressed = true;
		break;
	default:
		bCompressed = false;
		break;
	}
	unsigned int flags = (levels > 1 || bCompressed) ? 0 : XGHEADEREX_NONPACKED;
	switch (texType)
	{


	case RND_TEXTURETYPE_2D: {
		D3DTexture tmpTexture;

		XGSetTextureHeaderEx(width, height, levels, 0, format, 0, flags, 0, XGHEADER_CONTIGUOUS_MIP_OFFSET, 0, &tmpTexture, &baseSize, &mipSize);
		break;
	}
	case RND_TEXTURETYPE_CUBE: {
		D3DCubeTexture tmpTexture;

		XGSetCubeTextureHeaderEx(width, levels, 0, format, 0, flags, 0, XGHEADER_CONTIGUOUS_MIP_OFFSET, &tmpTexture, &baseSize, &mipSize);
		break;
	}


	case RND_TEXTURETYPE_3D: {
		D3DVolumeTexture tmpTexture;

		XGSetVolumeTextureHeaderEx(width, height, depth, levels, 0, format, 0, flags, 0, XGHEADER_CONTIGUOUS_MIP_OFFSET, &tmpTexture, &baseSize, &mipSize);
		break;
	}




	case RND_TEXTURETYPE_ARRAY:
		Abort("Texture format not supported!!");
		break;
	}






}


TRndTextureResource* TRndResourceManager::CreateTexture(unsigned int width, unsigned int height, unsigned int depth, unsigned int levels, unsigned int usageFlags, const D3DFORMAT format, eRndTextureType texType, unsigned int memFlags, unsigned int& baseSize, unsigned int& mipSize) // FUNCTION: SHH360 0x82990780
{
	TRndTextureResource* handle = pool_new<TRndTextureResource>();

	bool bCompressed;
	switch (format)
	{
	case D3DFMT_DXT1: case D3DFMT_DXT3: case D3DFMT_DXT5: case D3DFMT_DXN:
		bCompressed = true;
		break;
	default:
		bCompressed = false;
		break;
	}
	unsigned int flags = (levels > 1 || bCompressed) ? 0 : XGHEADEREX_NONPACKED;

	unsigned int usage = 0;
	if (usageFlags & RND_TEXTUREUSAGE_READWRITE_MEMORY)
		usage = D3DUSAGE_CPU_CACHED_MEMORY;







	D3DBaseTexture* pResource;
	switch (texType)
	{
	case RND_TEXTURETYPE_2D:
	{
		D3DTexture* pTexture = pool_new<D3DTexture>();
		pResource = pTexture;

		XGSetTextureHeaderEx(width, height, levels, usage, format, 0, flags, 0, XGHEADER_CONTIGUOUS_MIP_OFFSET, 0, pTexture, &baseSize, &mipSize);

		break;
	}
	case RND_TEXTURETYPE_CUBE:
	{
		D3DCubeTexture* pTexture = pool_new<D3DCubeTexture>();
		pResource = pTexture;

		XGSetCubeTextureHeaderEx(width, levels, usage, format, 0, flags, 0, XGHEADER_CONTIGUOUS_MIP_OFFSET, pTexture, &baseSize, &mipSize);

		break;
	}

	case RND_TEXTURETYPE_3D:
	{
		D3DVolumeTexture* pTexture = new D3DVolumeTexture;
		pResource = pTexture;

		XGSetVolumeTextureHeaderEx(width, height, depth, levels, usage, format, 0, flags, 0, XGHEADER_CONTIGUOUS_MIP_OFFSET, pTexture, &baseSize, &mipSize);

		break;
	}

	case RND_TEXTURETYPE_ARRAY:
		Abort("Texture format not supported!!");
		break;
	}

	unsigned int protection = XALLOC_MEMPROTECT_WRITECOMBINE;
	if (usageFlags & RND_TEXTUREUSAGE_READWRITE_MEMORY)
		protection = XALLOC_MEMPROTECT_READWRITE;





	handle->m_flags = 0;

	if (memFlags)
	{
		unsigned int size = baseSize + mipSize;

		TTrivialMemoryPool::Enable();
		void* pDataAddress = XMemAlloc(size, MAKE_XALLOC_ATTRIBUTES(0, FALSE, FALSE, FALSE, 127, XALLOC_PHYSICAL_ALIGNMENT_4K, protection, FALSE, XALLOC_MEMTYPE_PHYSICAL));
		TTrivialMemoryPool::Disable();

		ASSERTMSG(pDataAddress, "Could not allocate resource memory!");

		if (pDataAddress)
		{

			XGOffsetResourceAddress(pResource, pDataAddress);
		}



		handle->m_address = pDataAddress;
	}
	else
	{
		handle->m_address = 0;
	}


	handle->m_pResource = pResource;
	handle->m_allocType = MAKE_XALLOC_ATTRIBUTES(0, FALSE, FALSE, FALSE, 127, XALLOC_PHYSICAL_ALIGNMENT_4K, protection, FALSE, XALLOC_MEMTYPE_PHYSICAL);

	return handle;
}


void TRndResourceManager::Destroy(TRndTextureResource* handle) // FUNCTION: SHH360 0x82990580
{
	ASSERTMSG(handle->m_pResource->IsSet(gpD3DDevice)==FALSE, "Texture buffer bound to D3D device!");


	if (handle->m_pResource->IsBusy())
	{
		Log("Texture buffer still in use... blocking until it is freed.");
	}

	handle->m_pResource->BlockUntilNotBusy();


	if (!(handle->m_flags & RND_TEXTUREUSAGE_DATABLOCKEXTERNALLYALLOCATED))
		XMemFree(handle->m_address, handle->m_allocType);


	delete handle->m_pResource;
	delete handle;
}

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x829900a0 ?CreateVertexBuffer@D3DDevice@@QAAJIKKKPAPAUD3DVertexBuffer@@PAPAX@Z
// FUNCTION: SHH360 0x82990108 ?CreateIndexBuffer@D3DDevice@@QAAJIKW4_D3DFORMAT@@KPAPAUD3DIndexBuffer@@PAPAX@Z
// FUNCTION: SHH360 0x82990170 ?BlockUntilNotBusy@D3DResource@@QAAXXZ

// FUNCTION: SHH360 0x82990690 ??$pool_new@UTRndTextureResource@@@@YAPAUTRndTextureResource@@XZ
// FUNCTION: SHH360 0x829906e0 ??$pool_new@UD3DTexture@@@@YAPAUD3DTexture@@XZ
// FUNCTION: SHH360 0x82990730 ??$pool_new@UD3DCubeTexture@@@@YAPAUD3DCubeTexture@@XZ

#endif
