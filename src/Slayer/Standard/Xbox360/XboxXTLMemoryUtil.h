#ifndef XBOXXTLMEMORYUTIL_H
#define XBOXXTLMEMORYUTIL_H
#ifdef _XBOX
#include <xtl.h>

struct _XboxAllocatorIDHelper
{
	XALLOC_ALLOCATOR_IDS id;
	const char* m_pName;
};

void Mem_TrackForHidden(int size);
void InitSurfacePool(unsigned int numSurfaces);
void ShutdownSurfacePool();
unsigned long Slayer_XMemSize(void* pAddress, unsigned long dwAllocAttributes);
void* Slayer_XMemAlloc(unsigned long dwSize, unsigned long dwAllocAttributes);
void Slayer_XMemFree(void* pBaseAddress, unsigned long dwAllocAttributes);
#endif
#endif
