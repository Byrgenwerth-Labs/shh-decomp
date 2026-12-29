#ifdef _XBOX
#include "../../material/RndTexture.h"
#include "../../../../StdGlobal/EGInterface.h"
#include "../../../../StdGlobal/StdGlobalStream.h"
#include "StdAssert.h"
#include <xtl.h>
#include <d3dx9.h>
#include "../../system/RndResourceManager.h"
#include "../dx9/RndDriver_DX9.h"
#include "../../system/rndDeviceManager.h"
#include "../../material/RndSTImageBase.h"
#include <xgraphics.h>
// flags-x360: /GS-
// GLOBAL: SHH360 0x83344b80
D3DFORMAT gD3dCompressionFormat[ST_TEXTURECOMPRESSION_NUMTYPES] = { D3DFMT_A8R8G8B8, D3DFMT_DXT1, D3DFMT_DXT2, D3DFMT_DXT3, D3DFMT_DXT4, D3DFMT_DXT5 };
// GLOBAL: SHH360 0x835deb2c
static unsigned int s_textureMemory;
// GLOBAL: SHH360 0x835deb30
static unsigned int s_renderTargetMemory;
// LoadFromTGA has a 256-byte stack buffer and no security cookie.
bool TRndTexture_PlatformSpecific::LoadFromArchive(TArchiveReadFile& archive, TSYTImageHeader& header, void* pFileMemoryBlock) // FUNCTION: SHH360 0x8298cc10
{
	D3DFORMAT d3dFormat = gD3dCompressionFormat[header.m_DataType];
	unsigned int fullSize = 0;


	ASSERTMSG((header.m_Dim!=ST_TEXTUREDIMENSION_3D)&&(header.m_Dim!=ST_TEXTUREDIMENSION_1D), "1D and 3D texture are not supported yet!");

	for (unsigned int frame = 0; frame < header.m_NumFrames; ++frame)
	{
		unsigned int baseSize, mipSize;

		unsigned int width = header.m_Width;
		unsigned int height = header.m_Height;
		unsigned int numMipmaps = header.m_NumMipmap;

		eRndTextureType texType;

		switch (header.m_Dim)
		{
		case ST_TEXTUREDIMENSION_3D:
			texType = RND_TEXTURETYPE_3D;
			break;

		case ST_TEXTUREDIMENSION_CUBE:
			texType = RND_TEXTURETYPE_CUBE;
			break;
		default:
			texType = RND_TEXTURETYPE_2D;
			break;
		}

		if (numMipmaps > 1 && texType == RND_TEXTURETYPE_2D)
		{


			if (IStandard->base.pIF->Stream())
				TRndDeviceManager::s_clientParams.m_autoDownResTextures = IStandard->base.pIF->Stream()->GetAutoDownResSetting(TRndDeviceManager::s_clientParams.m_autoDownResTextures);


			if (TRndDeviceManager::s_clientParams.m_autoDownResTextures > 0)
			{
				while (numMipmaps > 1 && (width > TRndDeviceManager::s_clientParams.m_autoDownResTextures || height > TRndDeviceManager::s_clientParams.m_autoDownResTextures))
				{

					TRndResourceManager::GetTextureSize(width, height, header.m_Depth, numMipmaps, d3dFormat, texType, baseSize, mipSize);

					if (!mipSize || archive.Pos() + baseSize > archive.Length())
						break;


					fullSize += baseSize;


					archive.SeekPosition(archive.Pos() + baseSize);

					--numMipmaps;
					width >>= 1;
					height >>= 1;
				}
			}
			else if (header.m_Width >= TRndDeviceManager::s_clientParams.m_skipFirstTextureMIP || header.m_Height >= TRndDeviceManager::s_clientParams.m_skipFirstTextureMIP)
			{

				TRndResourceManager::GetTextureSize(header.m_Width, header.m_Height, header.m_Depth, header.m_NumMipmap, d3dFormat, texType, baseSize, mipSize);


				fullSize += baseSize;


				archive.SeekPosition(archive.Pos() + baseSize);

				width >>= 1;
				height >>= 1;
				--numMipmaps;
			}
		}



		unsigned int memFlags = 1;
		if (pFileMemoryBlock)
			memFlags = 0;


		m_pDX9Handle[frame] = TRndResourceManager::CreateTexture(width, height, 1, numMipmaps, 0, d3dFormat, texType, memFlags, baseSize, mipSize);




		unsigned int frameSize = baseSize + mipSize;
		fullSize += frameSize;


		if (!pFileMemoryBlock)
		{
			archive.Serialize(m_pDX9Handle[frame]->GetAddress(), frameSize);
		}
		else
		{

			unsigned char* pData = static_cast<unsigned char*>(pFileMemoryBlock) + archive.Pos();


			m_pDX9Handle[frame]->m_address = pData;
			XGOffsetResourceAddress(m_pDX9Handle[frame]->GetResource(), m_pDX9Handle[frame]->GetAddress());


			m_pDX9Handle[frame]->m_flags |= RND_TEXTUREUSAGE_DATABLOCKEXTERNALLYALLOCATED;
		}


		s_textureMemory += frameSize;
		m_memorySize = frameSize;
	}

	m_ActivepDX9Handle = m_pDX9Handle[0];

	if (IStandard->base.pIF->Stream())
		IStandard->base.pIF->Stream()->AddSizeToStreamGroup(IStandard->base.pIF->Res()->QueryStreamingGroup(), fullSize);

	return true;
}

#include "../../material/RndDynamicTexture.h"
#pragma intrinsic(strcpy, strlen)
bool TRndTexture::LoadFromTGA(const char* filename) // FUNCTION: SHH360 0x8298de00
{

	m_numFrames = 1;

	m_platformSpecific.AllocHandles(1);


	// This path stores a raw D3D texture in the handle array.
	D3DXCreateTextureFromFileA(gpD3DDevice, filename, reinterpret_cast<D3DTexture**>(&m_platformSpecific.m_pDX9Handle[0]));

	if (m_platformSpecific.m_pDX9Handle[0])
	{
		D3DSURFACE_DESC sd;
		reinterpret_cast<D3DTexture*>(m_platformSpecific.m_pDX9Handle[0])->GetLevelDesc(0, &sd);
		m_width = static_cast<unsigned short>(sd.Width);
		m_height = static_cast<unsigned short>(sd.Height);
		m_depth = 1;
		m_pixelFormat = RND_PIXELFORMAT_32BIT_INTEGER;
		m_platformSpecific.m_ActivepDX9Handle = m_platformSpecific.m_pDX9Handle[0];
	}


	char strippedFilename[256];

	strcpy(strippedFilename, filename);
	strippedFilename[strlen(filename) - 4] = 0;


	int curIdx = 0;
	int lastSlash = 0;
	while (strippedFilename[curIdx])
	{
		if (strippedFilename[curIdx] == '\\' || strippedFilename[curIdx] == '/')
			lastSlash = curIdx;

		++curIdx;
	}

	if (strippedFilename[lastSlash] == '\\' || strippedFilename[lastSlash] == '/')
		++lastSlash;

	filename = &strippedFilename[lastSlash];
	unsigned int length = strlen(filename) + 1;
	if (length > ST_IMAGE_NAME_LEN)
		length = ST_IMAGE_NAME_LEN;

	StrNCpy(m_pName, filename, length);
	if (length < ST_IMAGE_NAME_LEN)
		m_pName[length] = 0;
	return true;
}
#include "StdDynArray.hpp"
#include "../../ViewportFX/RndVFXManager.h"

void TRndTexture::RawCopyToBuffer(unsigned int* destBuffer) // FUNCTION: SHH360 0x8298cfc8
{
	ASSERTMSG(NULL, "Not supported on Xenon");
}



void TRndTexture::RawCopyTextureToVolumeSlice(const TRndTexture* pSourceTexture, TRndTexture* pDestTexture, unsigned short slice) // FUNCTION: SHH360 0x8298d038
{

	ASSERTMSG(pDestTexture->m_dimensionType == ST_TEXTUREDIMENSION_3D, "You can only call this on volume textures!");


	ASSERTMSG(slice < pDestTexture->m_depth, "Invalid volume slice specified!");


	ASSERT(pSourceTexture->Width() == pDestTexture->Width());
	ASSERT(pSourceTexture->Height() == pDestTexture->Height());
	ASSERT(pSourceTexture->m_pixelFormat == pDestTexture->m_pixelFormat);


	ASSERT(pSourceTexture->MipCount() == pDestTexture->MipCount());


	D3DVolumeTexture* pDestVolume = static_cast<D3DVolumeTexture*>(pDestTexture->m_platformSpecific.m_pDX9Handle[0]->GetResource());


	for (unsigned int mip = 0; mip < pSourceTexture->MipCount(); ++mip)
	{

		D3DLOCKED_BOX destBox;

		pDestVolume->LockBox(mip, &destBox, 0, 0);


		D3DLOCKED_RECT sourceRect;
		D3DTexture* pTexture = static_cast<D3DTexture*>(pSourceTexture->m_platformSpecific.m_pDX9Handle[0]->GetResource());
		pTexture->LockRect(mip, &sourceRect, 0, D3DLOCK_READONLY);


		ASSERT(sourceRect.Pitch == destBox.RowPitch);


		unsigned int size = destBox.SlicePitch;


		unsigned char* pSource = new unsigned char[size];
		XGTEXTURE_DESC srcTextureDesc;
		XGGetTextureDesc(pTexture, mip, &srcTextureDesc);
		XGUntileTextureLevel(pSourceTexture->Width(), pSourceTexture->Height(), mip, XGGetGpuFormat(srcTextureDesc.Format),
			XGTILE_NONPACKED, pSource, sourceRect.Pitch, 0, sourceRect.pBits, 0);

		unsigned char* pDest = new unsigned char[size * pDestTexture->Depth()];
		XGTEXTURE_DESC dstTextureDesc;
		XGGetTextureDesc(pDestVolume, mip, &dstTextureDesc);
		XGUntileVolumeTextureLevel(pDestTexture->Width(), pDestTexture->Height(), pDestTexture->Depth(), mip,
			XGGetGpuFormat(dstTextureDesc.Format), XGTILE_NONPACKED, pDest, destBox.RowPitch, destBox.SlicePitch, 0, destBox.pBits, 0);


		unsigned char* pDestSlice = pDest + slice * size;
		MemCpy(pDestSlice, pSource, size);


		XGTileVolumeTextureLevel(pDestTexture->Width(), pDestTexture->Height(), pDestTexture->Depth(), mip,
			XGGetGpuFormat(dstTextureDesc.Format), XGTILE_NONPACKED, destBox.pBits, 0, pDest, destBox.RowPitch, destBox.SlicePitch, 0);
		// Both unlocks use level zero even when copying a lower mip.
		pTexture->UnlockRect(0);
		pDestVolume->UnlockBox(0);


		delete[] pSource;
		delete[] pDest;
	}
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






void TRndTexture::CopyBuffer(TRndTexture* pSource, TRectangle* pSrcArea, TRectangle* pDestArea) // FUNCTION: SHH360 0x8298d380
{
	ASSERTMSG(this, "No texture to copy to!");
	ASSERTMSG(pSource, "No texture to copy from!");


	bool bResolveSource = false;



	if ((pSource->m_flags & RND_TEXTUREUSAGE_RENDERTARGET_BOUND) && pSource != this)
	{
		if (pSrcArea)
		{
			if (pDestArea)
			{
				if (pDestArea->width != pSrcArea->width || pDestArea->height != pSrcArea->height)
				{
					ASSERTMSG(pSource->m_flags & RND_TEXTUREUSAGE_TEXTURE, "Source is not a texture!");
					bResolveSource = true;
				}
			}
			else
			{
				if (pSrcArea->width != Width() || pSrcArea->height != Height())
				{

					ASSERTMSG(pSource->m_flags & RND_TEXTUREUSAGE_TEXTURE, "Source is not a texture!");
					bResolveSource = true;
				}
			}
		}
		else
		{
			if (pDestArea)
			{

				if (pDestArea->width != pSource->Width() || pDestArea->height != pSource->Height())
				{
					ASSERTMSG(pSource->m_flags & RND_TEXTUREUSAGE_TEXTURE, "Source is not a texture!");
					bResolveSource = true;
				}
			}
			else
			{
				if (pSource->Width() != Width() || pSource->Height() != Height())
				{

					ASSERTMSG(pSource->m_flags & RND_TEXTUREUSAGE_TEXTURE, "Source is not a texture!");
					bResolveSource = true;
				}
			}
		}
	}


	bool bResolveSucceeded = false;
	bool bCopy = false;


	if (pSrcArea || pDestArea || pSource != this)
	{
		m_flags &= ~RND_TEXTUREUSAGE_RENDERTARGET_CACHED;

		bCopy = true;
	}

	m_flags &= ~RND_TEXTUREUSAGE_DISCARD;

	if (bResolveSource)
	{

		TRndPlatformDriver::AttemptResolve(pSource, pSource, pSrcArea, pSrcArea);
	}
	else
	{
		bResolveSucceeded = TRndPlatformDriver::AttemptResolve(pSource, this, pSrcArea, pDestArea);
	}


	if (!bResolveSucceeded && bCopy)
	{
		if (!IsRenderTarget())
		{

			TRndVFX::CopyBuffer(pSource, pSource, pSrcArea, pDestArea, 0);

			bResolveSucceeded = TRndPlatformDriver::AttemptResolve(pSource, this, pSrcArea, pDestArea);

			ASSERTMSG(bResolveSucceeded, "Dumb copy failed!");
		}
		else
			TRndVFX::CopyBuffer(pSource, this, pSrcArea, pDestArea, 0);
	}
}



void TRndTexture::SaveToFilename(const char* filename) // FUNCTION: SHH360 0x8298d750
{
	D3DXSaveSurfaceToFileA(filename, D3DXIFF_BMP, m_platformSpecific.m_pDX9ColorSurfaceHandle, 0, 0);
}











void TRndTexture::SaveCubemapToDisk(const char* pRootPath, const char* pBaseName) // FUNCTION: SHH360 0x8298d770
{
}




void TRndTexture::AllocateResources(unsigned int& currentColOffset, unsigned int& currentZOffset) // FUNCTION: SHH360 0x8298d778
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

	m_platformSpecific.m_multiSampleFormat = D3DMULTISAMPLE_NONE;
	if (m_flags & RND_TEXTUREUSAGE_MULTISAMPLE_2)
		m_platformSpecific.m_multiSampleFormat = D3DMULTISAMPLE_2_SAMPLES;

	if (m_flags & RND_TEXTUREUSAGE_TEXTURE)
	{
		unsigned int baseSize, mipSize;
		unsigned int memFlags = 1;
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


void TRndTexture::CreateFromDataBlock(const char* pName, const void* pDataBlock, unsigned short width, unsigned short height, unsigned short depth, unsigned short numMips, TImageDimensionType dimType, TImageCompressionType format, bool bSrcDataBlockIsLinear) // FUNCTION: SHH360 0x8298e168
{

	ASSERTMSG((dimType!=ST_TEXTUREDIMENSION_3D) && (dimType!=ST_TEXTUREDIMENSION_1D) && (depth == 1), "1D and 3D texture are not supported yet!");

	if (pName)
	{
		ASSERTMSG(StrLen(pName) < ST_IMAGE_NAME_LEN, TString("Texture name too long"));
		StrCpy(m_pName, pName);
	}

	m_flags = RND_TEXTUREUSAGE_TEXTURE;
	m_width = width;
	m_height = height;
	m_depth = depth;
	m_pixelFormat = RND_PIXELFORMAT_32BIT_INTEGER;
	m_curFrame = 0;
	m_compressionType = format;
	m_numFrames = 1;

	m_platformSpecific.AllocHandles(1);

	m_dimensionType = dimType;
	m_numMipmaps = numMips;

	eRndTextureType texType;
	switch (dimType)
	{
	case ST_TEXTUREDIMENSION_3D:
		texType = RND_TEXTURETYPE_3D;
		break;

	case ST_TEXTUREDIMENSION_CUBE:
		texType = RND_TEXTURETYPE_CUBE;
		break;

	default:
		texType = RND_TEXTURETYPE_2D;
		break;
	}

	D3DFORMAT d3dFormat = gD3dCompressionFormat[format];
	unsigned int baseSize = 0, mipSize = 0;
	m_platformSpecific.m_pDX9Handle[0] = TRndResourceManager::CreateTexture(m_width, m_height, 1, m_numMipmaps,
		RND_TEXTUREUSAGE_WRITECOMBINED_MEMORY, d3dFormat, texType, 1, baseSize, mipSize);

	m_platformSpecific.m_ActivepDX9Handle = m_platformSpecific.m_pDX9Handle[0];

	bool bDestDataBlockIsLinear = !XGIsTiledFormat(d3dFormat);


	if (!bSrcDataBlockIsLinear && !bDestDataBlockIsLinear)
	{

		ASSERT(m_platformSpecific.m_pDX9Handle[ 0 ] != NULL);
		ASSERT(m_platformSpecific.m_pDX9Handle[ 0 ]->m_address != NULL);

		MemCpy(m_platformSpecific.m_pDX9Handle[0]->m_address, pDataBlock, baseSize + mipSize);
	}

	else if (bSrcDataBlockIsLinear && !bDestDataBlockIsLinear)
	{
		unsigned int flags = XGTILE_NONPACKED;

		if (XGIsBorderTexture(m_platformSpecific.m_pDX9Handle[0]->GetResource()))
			flags |= XGTILE_BORDER;
		if (XGIsPackedTexture(m_platformSpecific.m_pDX9Handle[0]->GetResource()))
			flags &= ~XGTILE_NONPACKED;


		const unsigned char* pSource = static_cast<const unsigned char*>(pDataBlock);

		unsigned int mipWidth = m_width;
		unsigned int mipHeight = m_height;

		for (unsigned int mip = 0; mip < numMips; ++mip)
		{
			D3DLOCKED_RECT destRect;

			D3DTexture* pTexture = static_cast<D3DTexture*>(m_platformSpecific.m_pDX9Handle[0]->GetResource());
			pTexture->LockRect(mip, &destRect, 0, 0);



			XGTileTextureLevel(m_width, m_height, mip, XGGetGpuFormat(d3dFormat), flags, destRect.pBits,
				0, pSource, destRect.Pitch, 0);

			pTexture->UnlockRect(mip);


			mipWidth >>= 1;
			if (!mipWidth) mipWidth = 1;
			mipHeight >>= 1;
			if (!mipHeight) mipHeight = 1;

			// The advance uses the dimensions of the next mip.
			pSource += mipWidth * mipHeight * 4;
		}
	}


	ASSERTMSG(bDestDataBlockIsLinear == FALSE, "Creation of linear/non-tiled textures are not supported!");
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

// FUNCTION: SHH360 0x8298cb80 ?LockBox@D3DVolumeTexture@@QAAJIPAU_D3DLOCKED_BOX@@PBU_D3DBOX@@K@Z
// FUNCTION: SHH360 0x8298cba8 ?UnlockBox@D3DVolumeTexture@@QAAJI@Z
// FUNCTION: SHH360 0x8298cbd0 XGGetGpuFormat
// FUNCTION: SHH360 0x8298cc00 ?GetAddress@TRndTextureResource@@QAAPAXXZ
// FUNCTION: SHH360 0x8298cc08 ?Depth@TRndTexture@@QBAGXZ
// FUNCTION: SHH360 0x8298cb58 ?GetLevelDesc@D3DTexture@@QAAJIPAU_D3DSURFACE_DESC@@@Z
// FUNCTION: SHH360 0x8298cbd8 XGIsTiledFormat
// FUNCTION: SHH360 0x8298cbe0 XGIsPackedTexture
// FUNCTION: SHH360 0x8298cbf0 XGIsBorderTexture
#endif
