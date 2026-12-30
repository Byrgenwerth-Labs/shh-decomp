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
namespace StdMem { struct TBlock; }

struct TFragReport
{
	struct TBlockInfo
	{
		const StdMem::TBlock* block;
		unsigned int position;
		unsigned int sizeBytes;
		const StdMem::TBlock* priorSameClassBlock;
		const StdMem::TBlock* nextSameClassBlock;
		unsigned int numBytesToPriorSameClassBlock;
		unsigned int numBytesToNextSameClassBlock;
		unsigned int numBlocksToPriorSameClassBlock;
		unsigned int numBlocksToNextSameClassBlock;
		unsigned int sequence;
	};

	TBlockInfo m_largestFreeBlocks[20];
	TBlockInfo m_largestUsedBlocks[20];
	unsigned int m_nHeapAllocBytes;
	unsigned int m_nHeapSize;
	unsigned int m_nHeapFree;
	unsigned int m_nBlocksInUse;
	unsigned int m_nBlocksFree;
	unsigned int m_nHeapFrag;
	unsigned int m_nHeapStart;
	float m_fFragFactor;
};

enum EFragReportSortResults
{
	SORT_LargeToSmall,
	SORT_SmallToLarge,
	SORT_Sequence
};

void Mem_GetFragReport(TFragReport& report, EFragReportSortResults eSort);
void Mem_LogFragReport(TFragReport& report);

void Mem_SetBaseMemory(unsigned int size);
void Mem_SetHeapBounds(unsigned int low, unsigned int high);
void Mem_PushIgnoreOutOfMemory();
void Mem_PopIgnoreOutOfMemory();
extern bool g_bAllocatingLevelHeap;
extern void* g_SpecialD3DAllocation;
#endif

namespace StdMem
{
#ifdef _XBOX
	struct THeap;
	THeap* MemGetDefaultHeap();
	THeap* MemGetPersistentHeap();
	void HeapTune(THeap* heap, bool empty_cache, bool empty_unsorted, bool refresh_bucket_mask, unsigned int* vsmall_threshold, unsigned int* next_block_id);
	void HeapInfo(const THeap* heap, unsigned int* numInuse, unsigned int* inuseBytes, unsigned int* freeBytes, unsigned int* maxFreeBytes, unsigned int* numFailedAllocs);
#endif
	bool MemSystemInit(unsigned int systemSize, bool autoExpand, unsigned int miniAlign);
	void* MemSwitchFromPersistentToDynamicHeap(unsigned int* outActualDynamicHeapSize, unsigned int* outWastedPersistentHeap);
}

#endif
