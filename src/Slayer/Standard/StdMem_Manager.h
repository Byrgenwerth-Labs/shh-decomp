#ifndef STDMEM_MANAGER_H
#define STDMEM_MANAGER_H

enum EStdMemState
{
	StdMemState_Uninitialized,
	StdMemState_Running,
	StdMemState_Finished
};

extern EStdMemState gStdMemState;

#ifdef _XBOX
void Mem_SetBaseMemory(unsigned int size);
void Mem_SetHeapBounds(unsigned int low, unsigned int high);
void Mem_PushIgnoreOutOfMemory();
void Mem_PopIgnoreOutOfMemory();
extern bool g_bAllocatingLevelHeap;
extern void* g_SpecialD3DAllocation;
#endif

namespace StdMem
{
	bool MemSystemInit(unsigned int systemSize, bool autoExpand, unsigned int miniAlign);
	void* MemSwitchFromPersistentToDynamicHeap(unsigned int* outActualDynamicHeapSize, unsigned int* outWastedPersistentHeap);
}

#endif
