#ifndef RNDRESOURCEMANAGER_H
#define RNDRESOURCEMANAGER_H

#ifdef _XBOX
#include "../platform_specific/dx9/RndResource_DX9.h"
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
