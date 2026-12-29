// flags-x360: /GS-
#include "RndSTImageBase.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdString.h"
#ifdef _XBOX
#include <xtl.h>
#else
#include <d3d9.h>
#endif
#include "RndDynamicTexture.h"
#include <stdio.h>
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdFile.h"
#include "../../../Standard/StdMem_Helper.h"
#include "../system/RndDirectory.h"
TRndTexture::TRndTexture() // FUNCTION: SHH 0x110686b0 // FUNCTION: SHH360 0x8287f6d0
{
	m_flags = 0x200;
	m_curFrame = 0;
	m_numFrames = 0;
	m_prevFrame = 0;
	m_bSharesDepth = false;
	m_bAutoplayAnimation = true;
	m_platformSpecific.Clear();
	m_width = 0;
	m_depth = 0;
	m_height = 0;
	m_numMipmaps = 1;
	m_pixelFormat = RND_PIXELFORMAT_32BIT_INTEGER;
	m_compressionType = ST_TEXTURECOMPRESSION_NONE;
	m_dimensionType = ST_TEXTUREDIMENSION_2D;
	m_mipLODBias = 0.0f;
	m_maxAnistropy = 1;
	m_magFilter = D3DTEXF_LINEAR;
	m_minFilter = D3DTEXF_LINEAR;
	m_mipFilter = D3DTEXF_LINEAR;
	m_containsOnlyColor = true;
	m_pSharedDepth = 0;
	m_pFileMemoryBlock = 0;
	m_pName[0] = 0;

}
TRndTexture::~TRndTexture() // FUNCTION: SHH 0x110687b0 // FUNCTION: SHH360 0x8287f7b0
{
	Deallocate();
	if (m_pFileMemoryBlock)
	{
		ASSERT(( m_flags & RND_TEXTUREUSAGE_DATABLOCKEXTERNALLYALLOCATED ));
		delete m_pFileMemoryBlock;
	}
}
#include "../../../StdGlobal/EGInterface.h"

void* TRndTexture::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x11068830 // FUNCTION: SHH360 0x828807e0
{
	bool bUsePool = false;
	TMemoryGroup group;
	bool bHasGroup = IStandard->base.pIF->Res()->QueryResourceMemCategory(filename.GetPath(), "Textures", group);
	if (bHasGroup) Mem_PushCategory("Textures", group);
	switch (group) { case MEMORYGROUP_FX_UI: bUsePool = true; break; }
	TRndTexture* pTexture = pool_new<TRndTexture>();
	pTexture->LoadFromArchive(static_cast<TArchiveReadFile&>(archive));
	if (bHasGroup) Mem_PopCategory("Textures");
	return pTexture;
}
void TRndTexture::Resource_Unload(void* pData) // FUNCTION: SHH 0x110688c0 // FUNCTION: SHH360 0x8287f828
{
	if (pData)
	{
		delete static_cast<TRndTexture*>(pData);
	}
}
const char* TRndTexture::Resource_Stat(void* pData, int bytes, int iter, char* output) // FUNCTION: SHH 0x11068900 // FUNCTION: SHH360 0x8287f848
{
	TRndTexture* pTexture = static_cast<TRndTexture*>(pData);
	switch (iter)
	{
	case 1:
		sprintf(output, "%d", pTexture->Width());
		return "Width";
	case 2:
		sprintf(output, "%d", pTexture->Height());
		return "Height";
	case 3:
		sprintf(output, "%d", pTexture->MipCount());
		return "MipCount";
	case 4:
		TImageCompressionType compression = pTexture->GetCompressionType();
		if (compression == ST_TEXTURECOMPRESSION_NONE)
			StrCpy(output, "Uncompressed");
		else
			sprintf(output, "DXT%c", compression + '0');
		return "Format";
	}
	return 0;
}
bool TRndTexture::LoadFromFileMemoryBlock(void* pFileMemoryBlock, unsigned int memBlockSize) // FUNCTION: SHH 0x11068a10 // FUNCTION: SHH360 0x82880110
{
#ifdef _XBOX
	ASSERT(pFileMemoryBlock != NULL);



	m_pFileMemoryBlock = pFileMemoryBlock;
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, static_cast<const unsigned char*>(pFileMemoryBlock), memBlockSize);


	if (StdFile::GetError(fileHandle) == 0)
	{




		TArchiveReadFile aArchive(fileHandle, false);
		aArchive.SetRequiresEndianSwap(true);

		bool success = LoadFromArchivePrivate(aArchive, true);

		StdFile::MemoryFileClose(fileHandle);
		return success;
	}

	return false;
#else

	ASSERTMSG(FALSE, "Platform currently unsupported!");
	return false;
#endif
}


bool TRndTexture::LoadFromArchive(TArchiveReadFile& archive) // FUNCTION: SHH 0x11068ab0 // FUNCTION: SHH360 0x828801c0
{
	return LoadFromArchivePrivate(archive, false);
}



bool TRndTexture::LoadFromArchivePrivate(TArchiveReadFile& archive, bool bReadingFromFileMemoryBlock) // FUNCTION: SHH 0x11068ad0 // FUNCTION: SHH360 0x8287fbd8
{
	ASSERT((bReadingFromFileMemoryBlock == FALSE && m_pFileMemoryBlock == NULL) || (bReadingFromFileMemoryBlock == TRUE && m_pFileMemoryBlock != NULL));
	TSYTImageHeader header;
	archive.Serialize(&header, sizeof(header));
	if (archive.GetRequiresEndianSwap())
	{
		header.SwapEndian();
	}


	ASSERTMSG(header.ValidateHeader(), TString("Texture %s format is not valid\n", header.m_CreationName));
	m_flags = header.m_flags;
	m_width = static_cast<unsigned short>(header.m_Width);
	m_height = static_cast<unsigned short>(header.m_Height);
	m_depth = 1;
	m_fps = header.m_Fps;
	m_CreationWidth = header.m_CreationWidth;
	m_CreationHeight = header.m_CreationHeight;
	m_numFrames = static_cast<unsigned short>(header.m_NumFrames);
	m_numMipmaps = static_cast<unsigned short>(header.m_NumMipmap);



	ASSERTMSG(header.m_NumFrames>=1, TString("Error::No Frame is associated with the texture %s!!!!\n", m_pName));
	ASSERTMSG(header.m_NumMipmap>=1, TString("Error::No Mipmap is associated with the texture %s!!!!\n", m_pName));
	m_pixelFormat = RND_PIXELFORMAT_32BIT_INTEGER;
	m_dimensionType = header.m_Dim;
	m_compressionType = header.m_DataType;

	ASSERTMSG(m_compressionType<ST_TEXTURECOMPRESSION_NUMTYPES, TString("Error::Invalid Texture Compression Type with texture %s\n", m_pName));
	m_mipLODBias = header.m_fMipLODBias;
	m_maxAnistropy = 1;
	switch (header.m_nMagnificationFilter)
	{
	case 0:
	case 2:
		m_magFilter = D3DTEXF_LINEAR;
		break;
	case 1:
		m_magFilter = D3DTEXF_POINT;
		// Original bug: missing break falls through to default.
	default:
		m_magFilter = D3DTEXF_LINEAR;
	}
	switch (header.m_nMinificationFilter)
	{
	case 1:
	case 2:
		m_minFilter = D3DTEXF_LINEAR;
		m_mipFilter = D3DTEXF_POINT;
		break;
	case 0:
	case 3:
		m_minFilter = D3DTEXF_LINEAR;
		m_mipFilter = D3DTEXF_LINEAR;
		break;
	case 4:
		m_magFilter = D3DTEXF_ANISOTROPIC;
		m_minFilter = D3DTEXF_ANISOTROPIC;
		m_mipFilter = D3DTEXF_LINEAR;
		m_maxAnistropy = 2;
		break;
	case 5:
		m_magFilter = D3DTEXF_ANISOTROPIC;
		m_minFilter = D3DTEXF_ANISOTROPIC;
		m_mipFilter = D3DTEXF_LINEAR;
		m_maxAnistropy = 4;
		break;
	case 6:
		m_magFilter = D3DTEXF_ANISOTROPIC;
		m_minFilter = D3DTEXF_ANISOTROPIC;
		m_mipFilter = D3DTEXF_LINEAR;
		m_maxAnistropy = 6;
		break;
	case 7:
		m_magFilter = D3DTEXF_ANISOTROPIC;
		m_minFilter = D3DTEXF_ANISOTROPIC;
		m_mipFilter = D3DTEXF_LINEAR;
		m_maxAnistropy = 8;
		break;
	default:
		m_minFilter = D3DTEXF_LINEAR;
		m_mipFilter = D3DTEXF_LINEAR;
	}
	enum { IMAGE_COLOR_ONLY = 0x10 };
	if (header.m_flags & IMAGE_COLOR_ONLY)
	{
		m_containsOnlyColor = true;
	}
	else
	{
		m_containsOnlyColor = false;
	}
	m_flags = 1;
	m_prevFrame = 0;
	m_platformSpecific.AllocHandles(m_numFrames);
#ifdef _XBOX
	bool success = m_platformSpecific.LoadFromArchive(archive, header, m_pFileMemoryBlock);
	if (bReadingFromFileMemoryBlock)
		m_flags |= RND_TEXTUREUSAGE_DATABLOCKEXTERNALLYALLOCATED;
#else
	bool success = m_platformSpecific.LoadFromArchive(archive, header);
#endif
	if (m_numMipmaps <= 1)
	{
		m_mipFilter = D3DTEXF_NONE;
	}
	return success;
}














#ifdef _XBOX
static const char s_textureExtension[] = ".x2_syt";
#else
static const char s_textureExtension[] = ".syt";
#endif
bool TRndTexture::LoadFromFilename(const char* filename) // FUNCTION: SHH 0x11069230 // FUNCTION: SHH360 0x828801c8
{
	bool bSuccess = false;
	enum { NAMEBUFFERLENGTH = 256 };
	char texture_name[NAMEBUFFERLENGTH];
	texture_name[NAMEBUFFERLENGTH - 1] = 0;
	StrNCpy(texture_name, filename, NAMEBUFFERLENGTH - 1);
	ASSERT(StrLen( texture_name ) < ( NAMEBUFFERLENGTH - 3 ));
	StrCat(texture_name, s_textureExtension);
	TString returnedPath;
	if (TRndDirectory::GetPathOfFilename(returnedPath, TString(texture_name)))
	{
		returnedPath = returnedPath + TString(texture_name);


		ASSERT(returnedPath.Length() < NAMEBUFFERLENGTH);
		StrCpy(texture_name, *returnedPath);
		const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, texture_name, false);

		ASSERTMSG(StdFile::GetError(fileHandle) == 0, TString("Couldnt open texture file %s", texture_name));
		TArchiveReadFile tArchive(fileHandle, false);
		bSuccess = LoadFromArchive(tArchive);
		StdFile::Close(fileHandle);
		return bSuccess;
	}
	return false;
}















































TResource<TRndTexture> TRndTexture::CreateFromAsset(const char* assetName) // FUNCTION: SHH 0x110695a0 // FUNCTION: SHH360 0x82880390
{
	TResource<TRndTexture> pNewTexture;
	bool bSuccess = true;
	TString fullTextureNameSYT = TString(assetName) + TString(const_cast<char*>(s_textureExtension));
	if (TResourceManager::s_bUseResourceManager)
	{
		IStandard->base.pIF->Res()->GetResource(pNewTexture, fullTextureNameSYT, RESOURCETYPE_TEXTURE);
		IStandard->base.pIF->Res()->Lock(pNewTexture);
	}
	else
	{
		bSuccess = pNewTexture.Allocate(RESOURCETYPE_TEXTURE);
		if (bSuccess)
			bSuccess = pNewTexture->LoadFromFilename(assetName);
	}
	if (!pNewTexture.IsPtrValid() || !bSuccess)
	{
		Warning(WARNING_MiscArt, TString("Missing texture: %s", assetName));
		TString fullTextureNameSYT = TString("__missingTexture") + TString(const_cast<char*>(s_textureExtension));
		if (TResourceManager::s_bUseResourceManager)
		{
			IStandard->base.pIF->Res()->BeginStreamGroup(-1);
			IStandard->base.pIF->Res()->GetResource(pNewTexture, fullTextureNameSYT, RESOURCETYPE_TEXTURE);
			IStandard->base.pIF->Res()->Lock(pNewTexture);
			IStandard->base.pIF->Res()->EndStreamGroup();
		}
		else
		{
			bSuccess = pNewTexture->LoadFromFilename("__missingTexture");
		}
	}
	return pNewTexture;
}














































TRndTexture* TRndTexture::CreateFromFile(const char* filename) // FUNCTION: SHH 0x110699c0 // FUNCTION: SHH360 0x82880668
{
	TRndTexture* pNewTexture = new TRndTexture;
	bool bSuccess = true; // RULE-EXCEPTION: R36, the shipped function initializes this unused result.
	TString extension(filename);
	TString baseName(filename);
	baseName.Path_GetName();
	extension.Path_GetExt();
	extension.ToLower();
	if (extension == ".tga" ? !pNewTexture->LoadFromTGA(filename) : !pNewTexture->LoadFromFilename(*baseName))
	{
		Warning(WARNING_MiscArt, TString((char*)"Missing texture: %s", filename));
		pNewTexture->LoadFromFilename("__missingTexture");
	}
	return pNewTexture;
}

















void TRndTexture::Resource_MapUnload(void* pData) // FUNCTION: SHH 0x11069b90 // FUNCTION: SHH360 0x8287f978
{
	if (!pData)
		return;
	TRndTexture* pTexture = static_cast<TRndTexture*>(pData);
	pTexture->m_prevFrame = 0;
	pTexture->m_curFrame = 0;
}

// FUNCTION: SHH 0x1106a780 ??$array_pool_new@PAUIDirect3DBaseTexture9@@@@YAPAPAUIDirect3DBaseTexture9@@I@Z // FUNCTION: SHH360 0x8287f990


// Compiler-generated in this object:
// FUNCTION: SHH 0x1106a1a0 ??_ETRndTexture@@UAEPAXI@Z // FUNCTION: SHH360 0x8287fb88
// FUNCTION: SHH 0x1106a1e0 ?AllocHandles@TRndTexture_PlatformSpecific@@QAEXI@Z // FUNCTION: SHH360 0x8287fac0
// FUNCTION: SHH 0x1106a5a0 ?Allocate@?$TResource@UTRndTexture@@@@QAE_NW4RESOURCETYPE@@@Z // STUB: SHH360 0x8287fff8
// FUNCTION: SHH 0x1106a7e0 ??$array_pool_new@PAE@@YAPAPAEI@Z // FUNCTION: SHH360 0x8287f9f8
// FUNCTION: SHH 0x1106a840 ??$pool_new@UTRndTexture@@@@YAPAUTRndTexture@@XZ // FUNCTION: SHH360 0x8287fa60

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x8287f200 ?SwapEndian@TSYTImageHeader@@QAAXXZ
// FUNCTION: SHH360 0x8287f4e0 ?IsPowerOf2Texture@TSYTImageHeader@@QBA_NXZ
// FUNCTION: SHH360 0x8287f518 ?IsDivisibleBy4@TSYTImageHeader@@QBA_NI@Z
