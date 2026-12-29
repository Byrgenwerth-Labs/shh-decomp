// StdMem_Manager.cpp -- memory system state and heap transition.
#include "StdMem_Manager.h"

// GLOBAL: SHH 0x11de52d4
EStdMemState gStdMemState;
#ifdef _XBOX
#include <xtl.h>
#include "stdMem_internal.h"
#include "StdAssert.h"
#include "StdCriticalSection.h"
#include "StdMemory.h"
#include "StdMem_Track.h"








enum MEMORY_ALLOCATION_STATE
{
	MEMORY_ALLOCATION_NORMAL,
	MEMORY_ALLOCATION_TEMP,
	MEMORY_ALLOCATION_SEQUENTIAL,
	MEMORY_ALLOCATION_MAXSTATE
};

enum { MAX_MEMORYSTATE_INSTACK = 16 };

static bool g_autoExpand = true;
static bool g_isInitialized;
static MEMORY_ALLOCATION_STATE gMemStateStack[MAX_MEMORYSTATE_INSTACK];
static int gMemCurStackIndex = -1;

namespace StdMem
{


	void MemStateStackInit();
}























enum { MAX_ALLOCATION_POINTER = 64 };
struct TMemAllocationUnit
{
	void* m_pPhysicPointer;
	void* m_pHeap;
};

struct TMemAllocationManager
{
	TMemAllocationUnit m_unit[MAX_ALLOCATION_POINTER];
	unsigned int m_unitCount;
	void Init();
	void Add(void* ptr, void* heap);
	void Clear(void* heap);
};

TMemAllocationManager gMmeAllocationManager;

void TMemAllocationManager::Init() // FUNCTION: SHH360 0x82c43a18
{
	m_unitCount = 0;
}
void TMemAllocationManager::Add(void* ptr, void* heap) // FUNCTION: SHH360 0x82c43a28
{
	ASSERTMSG(m_unitCount<MAX_ALLOCATION_POINTER, "Too many allocations called for the memory manager!!! Inform William");

	for (unsigned int i = 0; i < m_unitCount; ++i)
	{
		if (m_unit[i].m_pPhysicPointer == ptr)
		{
			return;
		}
	}

	m_unit[m_unitCount].m_pPhysicPointer = ptr;
	m_unit[m_unitCount].m_pHeap = heap;

	++m_unitCount;
}

void TMemAllocationManager::Clear(void* heap) // FUNCTION: SHH360 0x82c43af8
{
	if (heap)
	{
		for (int i = 0; i < m_unitCount; ++i)
		{
			if (m_unit[i].m_pHeap == heap)
			{
				if (m_unit[i].m_pPhysicPointer)
				{



					free(m_unit[i].m_pPhysicPointer);

					m_unit[i].m_pPhysicPointer = 0;
				}

				for (int j = i; j < m_unitCount - 1; ++j)
				{
					m_unit[j].m_pPhysicPointer = m_unit[j + 1].m_pPhysicPointer;
					m_unit[j].m_pHeap = m_unit[j + 1].m_pHeap;
				}
				--m_unitCount;

				break;
			}
		}
	}
	else
	{
		for (int i = 0; i < m_unitCount; ++i)
		{
			if (m_unit[i].m_pPhysicPointer)
			{



				free(m_unit[i].m_pPhysicPointer);

				m_unit[i].m_pPhysicPointer = 0;
			}
		}

		m_unitCount = 0;
	}
}



StdMem::THeap* StdMem::THeap::s_DefaultHeap;
StdMem::THeap* StdMem::THeap::s_PersistentHeap;
StdMem::THeap* StdMem::THeap::s_HeapHead;
StdMem::TPool* StdMem::TPool::s_PoolHead;






namespace StdMem
{

void MemFreeAll(THeap* heap) // FUNCTION: SHH360 0x82c43c08
{
	gMmeAllocationManager.Clear(heap);
}


















THeap* MemGetPersistentHeap() // FUNCTION: SHH360 0x82c43c18
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	return THeap::s_PersistentHeap;
}


THeap* MemGetDefaultHeap() // FUNCTION: SHH360 0x82c43c60
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	return THeap::s_DefaultHeap;
}


THeap* MemSetDefaultHeap(THeap* heap) // FUNCTION: SHH360 0x82c43ca8
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(!heap || is_valid_heap(heap));
	THeap* curr_default_heap = THeap::s_DefaultHeap;
	THeap::s_DefaultHeap = heap;
	return curr_default_heap;
}


void MemSetPersistentHeap(THeap* heap) // FUNCTION: SHH360 0x82c43d38
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	THeap::s_PersistentHeap = heap;
}



void HeapAutoCreate() // FUNCTION: SHH360 0x82c46c48
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));

	MemSystemInit(64 * 1024 * 1024, true, 16);
}


THeap* HeapCreate(void* low, void* high) // FUNCTION: SHH360 0x82c43d88
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));

	// The heap header precedes the first aligned block.
	unsigned int heap_align = 8;
	if (heap_align < sizeof(void*))
	{
		heap_align = sizeof(void*);
	}
	THeap* heap = static_cast<THeap*>(round_up2(low, heap_align));
	low = round_up2(heap + 1, MIN_ALIGN);
	high = (void*)round_down2((unsigned int)high + 1, MIN_ALIGN);
	ASSERT(low < high);
	heap->m_vsmallThreshold = 80;
	heap->m_bucketCount = 0;
	heap->m_cacheCount = 0;
	heap->m_tempCount = 0;
	for (unsigned int i = 0; i < 3; ++i)
	{
		heap->m_sortedMask[i] = 0;
	}
	TBlock* block = static_cast<TBlock*>(low);
	unsigned int block_size = (unsigned int)high - (unsigned int)low;
	block_set_last(heap, block, block_size, 0);
	heap->m_blocks.m_pFirst = block;
	heap->m_blocks.m_pFrag = 0;
	heap->m_blocks.m_pHigh = block;

	// The first two buckets share storage with m_blocks.
	for (unsigned int i = 2; i < 96; ++i)
	{
		heap->m_sortedBucket[i].m_pHead = &heap->m_sortedBucket[i];
		heap->m_sortedBucket[i].m_pTail = &heap->m_sortedBucket[i];
	}
	heap->m_unsortedBucket.m_pHead = &heap->m_unsortedBucket;
	heap->m_unsortedBucket.m_pTail = &heap->m_unsortedBucket;

	for (unsigned int i = 2; i < 11; ++i)
	{
		heap->m_pVSmallCache[i] = 0;
	}
	heap->m_tempBucket.m_pHead = &heap->m_tempBucket;
	heap->m_tempBucket.m_pTail = &heap->m_tempBucket;
	heap->m_blockCounter = 0;
	heap->m_pIter = 0;
	heap->m_pAnchorHead = 0;
	heap->m_pPoolHead = 0;
	heap->m_numFailedAllocs = 0;
	heap->m_pNext = THeap::s_HeapHead;
	heap->m_pPrev = 0;
	if (THeap::s_HeapHead)
	{
		THeap::s_HeapHead->m_pPrev = heap;
	}
	THeap::s_HeapHead = heap;


	if (!THeap::s_DefaultHeap)
	{

		THeap::s_DefaultHeap = heap;
	}

	g_isInitialized = true;




	return heap;
}




























































































































































































































































































































































void HeapInfo(const THeap* heap, unsigned int* numInuse, unsigned int* inuseBytes, unsigned int* freeBytes, unsigned int* maxFreeBytes, unsigned int* numFailedAllocs) // FUNCTION: SHH360 0x82c441c8
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_heap(heap));
	unsigned int tmp_num_inuse = 0;
	unsigned int tmp_inuse_bytes = 0;
	unsigned int tmp_free_bytes = 0;
	unsigned int tmp_max_free_bytes = 0;
	const TBlock* last_block = heap->m_blocks.m_pLast;
	for (const TBlock* block = heap->m_blocks.m_pFirst; ; )
	{
		unsigned int block_size = block->m_size;
		bool is_inuse = block_is_inuse(block);
		if (is_inuse && (inuse_block_get_type(block) == BLOCK_NORMAL || inuse_block_get_type(block) == BLOCK_POOL))
		{
			++tmp_num_inuse;
			tmp_inuse_bytes += block_size - sizeof(TBlock);
		}
		else if (!is_inuse || inuse_block_get_type(block) == BLOCK_CACHED)
		{
			tmp_free_bytes += block_size - sizeof(TBlock);
			if (block_size > sizeof(TBlock))
			{
				unsigned int usable_size = block_size - sizeof(TBlock);
				if (usable_size > tmp_max_free_bytes)
				{
					tmp_max_free_bytes = usable_size;
				}
			}
		}
		if (block == last_block)
		{
			break;
		}
		block = block_next(block, block_size);
	}

	if (numInuse)
	{
		*numInuse = tmp_num_inuse;
	}
	if (inuseBytes)
	{
		*inuseBytes = tmp_inuse_bytes;
	}
	if (freeBytes)
	{
		*freeBytes = tmp_free_bytes;
	}
	if (maxFreeBytes)
	{
		*maxFreeBytes = tmp_max_free_bytes;
	}
	if (numFailedAllocs)
	{
		*numFailedAllocs = heap->m_numFailedAllocs;
	}
}



















































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































void MemReportSmallAllocations(unsigned int& AttemptedAllocations, unsigned int& CompletedAllocations) // FUNCTION: SHH360 0x82c44c68
{
	AttemptedAllocations = 0;
	CompletedAllocations = 0;
}

































































































































unsigned int MemAllocationOverhead() // FUNCTION: SHH360 0x82c44c78
{
	return sizeof(TBlock);
}

}
#endif
















































































bool StdMem::MemSystemInit(unsigned int systemSize, bool autoExpand, unsigned int miniAlign) // FUNCTION: SHH 0x10cb3d50 // STUB: SHH360 0x82c46a90 // The static data pair is addressed relative to g_autoExpand instead of gMemCurStackIndex.
{

	gStdMemState = StdMemState_Running;
#ifdef _XBOX

	unsigned char* pHeapMemory = 0;
	THeap* pHeap = 0;



	g_autoExpand = autoExpand;

	ASSERT(is_valid_align(miniAlign));
	ASSERT(systemSize>=32);

	ASSERTMSG(!g_isInitialized, "System has already been initialized. Continue with this will invalidate all the allocations before!!!");

	MIN_ALIGN = miniAlign;

	if (MIN_ALIGN < 16)
		MIN_ALIGN = 16;

	gMmeAllocationManager.Init();


	Mem_SetBaseMemory(systemSize);





	systemSize -= 2 * 1024 * 1024;
	pHeapMemory = static_cast<unsigned char*>(XPhysicalAlloc(systemSize, MAXULONG_PTR, 4096, PAGE_READWRITE));
	g_SpecialD3DAllocation = XPhysicalAlloc(2 * 1024 * 1024, MAXULONG_PTR, 4096, PAGE_READWRITE | PAGE_WRITECOMBINE | MEM_LARGE_PAGES);
	XPhysicalProtect(g_SpecialD3DAllocation, 2 * 1024 * 1024, PAGE_READWRITE | PAGE_WRITECOMBINE);




































	pHeap = HeapCreate(pHeapMemory, pHeapMemory + systemSize - 1);

	MemSetDefaultHeap(pHeap);
	Mem_SetHeapBounds((unsigned int)pHeap, (unsigned int)pHeap + systemSize - 1);

	MemStateStackInit();

	gMmeAllocationManager.Add(pHeapMemory, pHeap);










	return pHeap != 0;
#else
	return true;
#endif
}




void* StdMem::MemSwitchFromPersistentToDynamicHeap(unsigned int* outActualDynamicHeapSize, unsigned int* outWastedPersistentHeap) // FUNCTION: SHH 0x10cb3d70 // STUB: SHH360 0x82c44c80 // MemSetPersistentHeap is still inlined.
{
#ifdef _XBOX
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));

	static bool bFirstTime = true;


	THeap* pOldHeap = 0;
	THeap* pHeap = 0;
	unsigned char* pHeapMemory = 0;
	unsigned int dynamicHeapSize = 0, wastedHeap = 0;

	if (bFirstTime)
	{
		bFirstTime = false;


		HeapInfo(MemGetDefaultHeap(), 0, 0, 0, &dynamicHeapSize, 0);


		dynamicHeapSize -= 128;





		g_bAllocatingLevelHeap = true;
		Mem_PushIgnoreOutOfMemory();
		dynamicHeapSize += 1024 * 1024;
		do
		{
			dynamicHeapSize -= 1024 * 1024;
			pHeapMemory = new unsigned char[dynamicHeapSize];
		} while (!pHeapMemory);
		Mem_PopIgnoreOutOfMemory();
		Mem_ActivateLevelHeap();
		g_bAllocatingLevelHeap = false;

		HeapInfo(MemGetDefaultHeap(), 0, 0, &wastedHeap, 0, 0);






		pHeap = HeapCreate(pHeapMemory + 48, pHeapMemory + dynamicHeapSize - 48 - 1);
		pOldHeap = MemSetDefaultHeap(pHeap);
		MemSetPersistentHeap(pOldHeap);
		Mem_SetHeapBounds((unsigned int)pHeapMemory, (unsigned int)pHeapMemory + dynamicHeapSize - 1);
	}







	if (outActualDynamicHeapSize)

		*outActualDynamicHeapSize = dynamicHeapSize;

	if (outWastedPersistentHeap)

		*outWastedPersistentHeap = wastedHeap;


	return pOldHeap;
#else
	return 0;
#endif
}

#ifdef _XBOX
namespace StdMem
{


void MemStateStackInit() // FUNCTION: SHH360 0x82c44df8
{
	gMemCurStackIndex = -1;
}

void MemPushState(MEMORY_ALLOCATION_STATE state) // FUNCTION: SHH360 0x82c44e08
{
	ASSERTMSG(gMemCurStackIndex<MAX_MEMORYSTATE_INSTACK, "Can not push more memory state! Limit is 16!!!");

	if (state < MEMORY_ALLOCATION_MAXSTATE && gMemCurStackIndex < MAX_MEMORYSTATE_INSTACK)
	{
		if (gMemCurStackIndex < 0)
			gMemCurStackIndex = 0;

		gMemStateStack[gMemCurStackIndex] = state;
	}

	// The stack depth advances even when the state could not be stored.
	++gMemCurStackIndex;
}


void MemPopState() // FUNCTION: SHH360 0x82c44eb8
{
	if (gMemCurStackIndex >= 0)
		--gMemCurStackIndex;
}


MEMORY_ALLOCATION_STATE MemGetState() // FUNCTION: SHH360 0x82c44ed8
{
	if (gMemCurStackIndex <= 0)
		return MEMORY_ALLOCATION_NORMAL;
	if (gMemCurStackIndex >= MAX_MEMORYSTATE_INSTACK)
		return MEMORY_ALLOCATION_NORMAL;

	return gMemStateStack[gMemCurStackIndex - 1];
}

}
#endif
