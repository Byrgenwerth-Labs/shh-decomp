#ifndef RNDRESOURCEMANAGER_H
#define RNDRESOURCEMANAGER_H

#ifdef _XBOX
#include "../platform_specific/dx9/RndResource_DX9.h"
#include <xtl.h>
struct TRndTextureResource;
enum eRndTextureType
{
	RND_TEXTURETYPE_2D,
	RND_TEXTURETYPE_CUBE,
	RND_TEXTURETYPE_3D,
	RND_TEXTURETYPE_ARRAY
};
#else
struct TRndVertexBufferResource;
struct TRndIndexBufferResource;
#endif

namespace TRndResourceManager
{
	void Init(void* pHeapBaseAddress, unsigned int heapSize, void* pMainBaseAddress, unsigned int mainHeapSize);
	void Destroy(TRndVertexBufferResource* pResource);
	void Destroy(TRndIndexBufferResource* pResource);
#ifdef _XBOX
	void GetTextureSize(unsigned int width, unsigned int height, unsigned int depth, unsigned int levels, D3DFORMAT format, eRndTextureType texType, unsigned int& baseSize, unsigned int& mipSize);
	TRndTextureResource* CreateTexture(unsigned int width, unsigned int height, unsigned int depth, unsigned int levels, unsigned int usageFlags, D3DFORMAT format, eRndTextureType texType, unsigned int memFlags, unsigned int& baseSize, unsigned int& mipSize);
	void Destroy(TRndTextureResource* handle);
	D3DVertexBuffer* CreateVertexBuffer(unsigned int length, unsigned int usage, unsigned int pool);
	D3DIndexBuffer* CreateIndexBuffer(unsigned int length, unsigned int usage, unsigned int format, unsigned int pool);
#else
	TRndVertexBufferResource* CreateVertexBuffer(unsigned int length, unsigned int usage, unsigned int pool, bool bMapLocal);
	TRndIndexBufferResource* CreateIndexBuffer(unsigned int length, unsigned int usage, unsigned int format, unsigned int pool, bool bMapLocal);
#endif
	void Shutdown();
	void OnMapUnload();
}

#endif
