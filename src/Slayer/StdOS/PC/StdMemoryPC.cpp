#include "StdMemoryPC.h"
#include <windows.h>














bool TStdOSMemory::SetHeapFeatures(unsigned int iFeature, bool bEnable) // FUNCTION: SHH 0x10c166d0 // STUB: SHH360 0x82c4fd90
{
	bool bFailed = false;
	if (bEnable)
	{
		ULONG heapInformation = iFeature;
		if (!HeapSetInformation(GetProcessHeap(), HeapCompatibilityInformation, &heapInformation, sizeof(heapInformation)))
			bFailed = true;
	}

	return bFailed;










}

bool TStdOSMemory::IsBadReadPtr(void* pData, unsigned char* nCount) // FUNCTION: SHH 0x10c16710 // STUB: SHH360 0x82c4fd98
{
	return ::IsBadReadPtr(pData, reinterpret_cast<UINT_PTR>(nCount));





}
