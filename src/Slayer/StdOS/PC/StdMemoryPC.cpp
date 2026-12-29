#include "StdMemoryPC.h"
#ifdef _XBOX
#include <xtl.h>
#else
#include <windows.h>
#endif









bool TStdOSMemory::SetHeapFeatures(unsigned int iFeature, bool bEnable) // FUNCTION: SHH 0x10c166d0 // FUNCTION: SHH360 0x82c4fd90
{
	bool bFailed = false;
#ifndef _XBOX
	if (bEnable)
	{
		ULONG heapInformation = iFeature;
		if (!HeapSetInformation(GetProcessHeap(), HeapCompatibilityInformation, &heapInformation, sizeof(heapInformation)))
			bFailed = true;
	}
#endif

	return bFailed;









}

bool TStdOSMemory::IsBadReadPtr(void* pData, unsigned char* nCount) // FUNCTION: SHH 0x10c16710 // FUNCTION: SHH360 0x82c4fd98
{
#ifdef _XBOX
	return false;
#else
	return ::IsBadReadPtr(pData, reinterpret_cast<UINT_PTR>(nCount));
#endif

}
