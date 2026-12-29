#ifdef _XBOX
#include "../../material/RndTexture.h"
#include "../../../../StdGlobal/EGInterface.h"
#include "StdDynArray.hpp"
#include "StdAssert.h"
#include <xtl.h>
#include <d3dx9.h>
#include "../../system/RndResourceManager.h"
#include "../dx9/RndDriver_DX9.h"
#include "StdSimple.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "StdString.h"
#include "../../material/RndDynamicTexture.h"

// GLOBAL: SHH360 0x835deb30
static unsigned int s_renderTargetMemory;
























































































































































































void TRndTexture::RawCopyToBuffer(unsigned int* destBuffer) // FUNCTION: SHH360 0x8298cfc8
{
	ASSERTMSG(NULL, "Not supported on Xenon");
}








































































void TRndTexture::CreateVolumeFromAssets(TArray<TString>& fileNames, TRndTexture* pVolumeTexture) // FUNCTION: SHH360 0x8298e5a0
{
	for (int i = 0; i < fileNames.Length(); ++i)
	{
		TResource<TRndTexture> texture = CreateFromAsset(fileNames.At(i).GetBufPtr());
		RawCopyTextureToVolumeSlice(texture.GetPtr(), pVolumeTexture, static_cast<unsigned short>(i));
		IStandard->base.pIF->Res()->Unlock(texture.m_pResBase, false, false);
	}
}








































































































void TRndTexture::SaveToFilename(const char* filename) // FUNCTION: SHH360 0x8298d750
{
	D3DXSaveSurfaceToFileA(filename, D3DXIFF_BMP, m_platformSpecific.m_pDX9ColorSurfaceHandle, 0, 0);
}











void TRndTexture::SaveCubemapToDisk(const char* pRootPath, const char* pBaseName) // FUNCTION: SHH360 0x8298d770
{
}




void TRndTexture::AllocateResources(unsigned int& currentColOffset, unsigned int& currentZOffset) // STUB: SHH360 0x8298d778 // Depth and format selection use different registers.
{
	D3DFORMAT rtFormat, texFormat;

	unsigned int bIsColorBuffer = m_flags & RND_TEXTUREUSAGE_COLORBUFFER;
	unsigned int bIsDepthBuffer = m_flags & RND_TEXTUREUSAGE_DEPTHBUFFER;


	ASSERTMSG((!bIsColorBuffer && !bIsDepthBuffer)||(bIsColorBuffer && !bIsDepthBuffer)||(!bIsColorBuffer && bIsDepthBuffer), "Cannot be both a colour buffer and depth buffer!");


	unsigned int usageFlags = RND_TEXTUREUSAGE_WRITECOMBINED_MEMORY;
	if (m_flags & RND_TEXTUREUSAGE_READWRITE_MEMORY)
		usageFlags = RND_TEXTUREUSAGE_READWRITE_MEMORY;



	switch (m_pixelFormat)
	{

	case RND_PIXELFORMAT_64BIT_INTEGER:
		rtFormat = D3DFMT_A16B16G16R16_EDRAM;
		texFormat = D3DFMT_A16B16G16R16;
		break;
	case RND_PIXELFORMAT_32BIT_INTEGER:
		texFormat = rtFormat = D3DFMT_A8R8G8B8;
		break;

	case RND_PIXELFORMAT_16BIT_INTEGER:
		texFormat = rtFormat = D3DFMT_R5G6B5;
		break;

	case RND_PIXELFORMAT_8BIT_INTEGER:
		texFormat = rtFormat = D3DFMT_LIN_L8;
		break;

	case RND_PIXELFORMAT_FRONTBUFFER_INTEGER:
		texFormat = rtFormat = D3DFMT_LE_X8R8G8B8;
		break;

	case RND_PIXELFORMAT_FRONTBUFFER_101010:
		texFormat = rtFormat = D3DFMT_LE_A2R10G10B10;
		break;

	case RND_PIXELFORMAT_16BIT_HALF:
		texFormat = rtFormat = D3DFMT_R16F;
		break;


	case RND_PIXELFORMAT_32BIT_HALF:
		rtFormat = D3DFMT_G16R16_EDRAM;
		texFormat = D3DFMT_G16R16F_EXPAND;
		break;

	case RND_PIXELFORMAT_64BIT_HALF:
		rtFormat = D3DFMT_A16B16G16R16_EDRAM;
		texFormat = D3DFMT_A16B16G16R16F_EXPAND;
		break;

	case RND_PIXELFORMAT_32BIT_FLOAT:
		texFormat = rtFormat = D3DFMT_R32F;
		break;

	case RND_PIXELFORMAT_64BIT_FLOAT:
		texFormat = rtFormat = D3DFMT_G32R32F;
		break;

	case RND_PIXELFORMAT_128BIT_FLOAT:
		texFormat = rtFormat = D3DFMT_A32B32G32R32F;
		break;

	case RND_PIXELFORMAT_32BIT_HDR:
		rtFormat = D3DFMT_A2B10G10R10F_EDRAM;
		texFormat = D3DFMT_A16B16G16R16F_EXPAND;
		break;

	case RND_PIXELFORMAT_16BIT_D16:
		texFormat = rtFormat = D3DFMT_D16;
		break;

	case RND_PIXELFORMAT_32BIT_D24S8:
		texFormat = rtFormat = D3DFMT_D24S8;
		break;

	case RND_PIXELFORMAT_32BIT_D24FS8:
		texFormat = rtFormat = D3DFMT_D24FS8;
		break;


	default:
		ASSERTMSG(NULL, TString("You cannot create a render target with this format"));
		break;
	}


	m_platformSpecific.m_renderTargetFormat = rtFormat;
	unsigned int memFlags = 1;
	m_platformSpecific.m_multiSampleFormat = D3DMULTISAMPLE_NONE;
	if (m_flags & RND_TEXTUREUSAGE_MULTISAMPLE_2)
		m_platformSpecific.m_multiSampleFormat = D3DMULTISAMPLE_2_SAMPLES;

	if (m_flags & RND_TEXTUREUSAGE_TEXTURE)
	{
		unsigned int baseSize, mipSize;
		eRndTextureType texType;
		unsigned short depth = 1;
		switch (m_dimensionType)
		{
		case ST_TEXTUREDIMENSION_1D:
		case ST_TEXTUREDIMENSION_2D:
			texType = RND_TEXTURETYPE_2D;
			break;

		case ST_TEXTUREDIMENSION_3D:
			texType = RND_TEXTURETYPE_3D;
			depth = m_depth;
			break;
		case ST_TEXTUREDIMENSION_CUBE:
			texType = RND_TEXTURETYPE_CUBE;
			break;
		}


		if (m_flags & RND_TEXTUREUSAGE_JUSTALLOCATEHEADER)
			memFlags = 0;

		m_platformSpecific.m_pDX9Handle[0] = TRndResourceManager::CreateTexture(m_width, m_height, depth, m_numMipmaps, usageFlags, texFormat, texType, memFlags, baseSize, mipSize);




		s_renderTargetMemory += baseSize + mipSize;
		m_platformSpecific.m_ActivepDX9Handle = m_platformSpecific.m_pDX9Handle[0];
		m_platformSpecific.m_memorySize = baseSize + mipSize;
	}

}


void TRndTexture::Allocate(const char* name, unsigned short width, unsigned short height, unsigned short depth, TImageDimensionType dimType, TRndPixelFormat pixelFormat, unsigned int usageFlags, unsigned short mipLevels) // FUNCTION: SHH360 0x8298dff8
{
	if (name)
	{
		ASSERTMSG(StrLen(name) < ST_IMAGE_NAME_LEN, TString("Texture name too long"));
		StrCpy(m_pName, name);
	}

	m_flags |= usageFlags & 0x03DDE03F;
	m_width = width;
	m_height = height;
	m_depth = depth;
	m_pixelFormat = pixelFormat;
	m_numFrames = 1;
	m_platformSpecific.AllocHandles(1);

	m_dimensionType = dimType;
	m_numMipmaps = mipLevels;


	unsigned int colOffset = 0;
	unsigned int zoffset = 0;


	Mem_PushCategory(name, MEMORYGROUP_FIXED_OVERHEAD);
	AllocateResources(colOffset, zoffset);
	Mem_PopCategory(name);
}











































































































void TRndTexture::ReAllocate(unsigned short width, unsigned short height) // FUNCTION: SHH360 0x8298dae0
{
	m_width = width;
	m_height = height;


	ASSERTMSG(!(m_flags & RND_TEXTUREUSAGE_RENDERTARGET_BOUND), "Texture is bound to device! Cannot delete.");


	if ((m_flags & RND_TEXTUREUSAGE_TEXTURE) && m_platformSpecific.m_pDX9Handle[0])
		TRndResourceManager::Destroy(m_platformSpecific.m_pDX9Handle[0]);


	TRndPlatformDriver::Evict(this, true, false);


	unsigned int colOffset = 0;
	unsigned int zoffset = 0;



	Mem_PushCategory(m_pName, MEMORYGROUP_FIXED_OVERHEAD);
	AllocateResources(colOffset, zoffset);
	Mem_PopCategory(m_pName);
}



void TRndTexture::Deallocate() // FUNCTION: SHH360 0x8298dbe0
{
	if (m_platformSpecific.m_pDX9Handle)
	{
		for (unsigned int i = 0; i < m_numFrames; ++i)
		{
			if (m_platformSpecific.m_pDX9Handle[i])
			{
				TRndResourceManager::Destroy(m_platformSpecific.m_pDX9Handle[i]);

				m_platformSpecific.m_pDX9Handle[i] = 0;
			}
		}

		delete[] m_platformSpecific.m_pDX9Handle;
		delete[] m_platformSpecific.m_pDataAddress;

		m_platformSpecific.m_pDX9Handle = 0;
		m_platformSpecific.m_pDataAddress = 0;
		m_platformSpecific.m_ActivepDX9Handle = 0;
	}

	ASSERTMSG(!(m_flags & RND_TEXTUREUSAGE_RENDERTARGET_BOUND), "Texture is bound to device! Cannot delete.");


	TRndPlatformDriver::Evict(this, true, false);
}













































void TRndTexture::BindDepth(TRndTexture* pTexture) // FUNCTION: SHH360 0x8298dcd8
{
	ASSERTMSG(pTexture && (pTexture->m_flags & RND_TEXTUREUSAGE_DEPTHBUFFER) && !(pTexture->m_flags & (RND_TEXTUREUSAGE_COLORBUFFER|RND_TEXTUREUSAGE_DEPTHTEXTURECONTAINER)), "No depth texture!");
	ASSERTMSG((((m_bSharesDepth==FALSE) && (m_platformSpecific.m_pDX9DepthSurfaceHandle==NULL)) || (m_bSharesDepth==TRUE)), "Depth buffer already allocated!");


	m_pSharedDepth = pTexture;
	m_bSharesDepth = true;
	m_flags |= RND_TEXTUREUSAGE_DEPTHBUFFER;


	if (!(m_flags & RND_TEXTUREUSAGE_COLORBUFFER))
		m_flags |= RND_TEXTUREUSAGE_DEPTHTEXTURECONTAINER;
}

#endif
