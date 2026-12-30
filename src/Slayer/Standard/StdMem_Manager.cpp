// StdMem_Manager.cpp -- memory system state and heap transition.
#include "StdMem_Manager.h"

// GLOBAL: SHH 0x11de52d4
EStdMemState gStdMemState;
#ifdef _XBOX
#include <xtl.h>
#include <stdMem_internal.h>
#include "StdAssert.h"
#include "StdCriticalSection.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "StdMem_Helper.h"
#include "stdMem_smallheap.h"
#include <stdio.h>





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



	void HeapIter(THeap* heap, bool (*func)(void*, unsigned int, void*), void* param, unsigned int id, unsigned int mask);
	void PoolDestroy(TPool* pool, bool (*func)(void*, unsigned int, void*), void* param);
	void PoolIter(TPool* pool, bool (*func)(void*, unsigned int, void*), void* param, unsigned int id, unsigned int mask);
	bool HeapExpand(THeap* heap, void* low, void* high);
	void HeapReset(THeap* heap, bool (*func)(void*, unsigned int, void*), void* param);
	bool MemIsValid(const void* ptr);
	void PoolInfo(const TPool* pool, unsigned int* numInuse, unsigned int* numFree, unsigned int* maxInuse, unsigned int* numFailedAllocs);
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


StdMem::TSmallHeapManager StdMem::THeap::s_smallHeap;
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


void MemResetAll() // STUB: SHH360 0x82c47a88 // The inlined small-heap reset reverses the indexed store operands.
{
	for (unsigned int i = 0; i < gMmeAllocationManager.m_unitCount; ++i)
	{
		THeap* heap = static_cast<THeap*>(gMmeAllocationManager.m_unit[i].m_pHeap);
		if (heap)
		{
			HeapReset(heap, NULL, NULL);
		}
	}

	THeap::s_smallHeap.Reset(NULL);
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


void HeapDestroy(THeap* heap, bool (*func)(void*, unsigned int, void*), void* param) // FUNCTION: SHH360 0x82c46c98
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_heap(heap));
	ASSERT(heap->m_pIter == NULL);
	ASSERT(heap != THeap::s_DefaultHeap);

	TPool* pool = heap->m_pPoolHead;
	while (pool)
	{
		TPool* next = pool->m_pHeapNext;
		PoolDestroy(pool, func, param);
		pool = next;
	}
	if (func)
	{
		HeapIter(heap, func, param, 0, 0);
	}


	THeap* next = heap->m_pNext;
	THeap* prev;
	if (heap == THeap::s_HeapHead)
	{
		prev = NULL;
		THeap::s_HeapHead = next;
	}
	else
	{
		prev = heap->m_pPrev;
		prev->m_pNext = next;
	}
	if (next)
		next->m_pPrev = prev;
}


void HeapReset(THeap* heap, bool (*func)(void*, unsigned int, void*), void* param) // FUNCTION: SHH360 0x82c46dc0
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_heap(heap));
	ASSERT(heap->m_pIter == NULL);

	TPool* pool = heap->m_pPoolHead;
	while (pool)
	{
		TPool* next = pool->m_pHeapNext;
		PoolDestroy(pool, func, param);
		pool = next;
	}
	if (func)
	{
		HeapIter(heap, func, param, 0, 0);
	}
	heap->m_bucketCount = 0;
	heap->m_cacheCount = 0;
	heap->m_tempCount = 0;
	for (unsigned int i = 0; i < 3; ++i)
	{
		heap->m_sortedMask[i] = 0;
	}


	for (unsigned int i = 2; i < 96; ++i)
	{
		heap->m_sortedBucket[i].m_pHead = &heap->m_sortedBucket[i];
		heap->m_sortedBucket[i].m_pTail = &heap->m_sortedBucket[i];
	}

	heap->m_unsortedBucket.m_pHead = &heap->m_unsortedBucket;
	heap->m_unsortedBucket.m_pTail = &heap->m_unsortedBucket;
	for (unsigned int i = 2; i < 11; ++i)
	{
		heap->m_pVSmallCache[i] = NULL;
	}

	heap->m_tempBucket.m_pHead = &heap->m_tempBucket;
	heap->m_tempBucket.m_pTail = &heap->m_tempBucket;
	heap->m_blockCounter = 0;
	heap->m_numFailedAllocs = 0;
	heap->m_blocks.m_pFrag = NULL;

	TBlock* block = heap->m_blocks.m_pFirst;
	unsigned int prev_block_size = 0;
	for (TBlock* anchor = heap->m_pAnchorHead; anchor; anchor = anchor->m_inuse.m_pNextAnchor)
	{
		if (block != anchor)
		{
			unsigned int block_size = (unsigned int)anchor - (unsigned int)block;
			block->m_freePrevSize = free_prev_size(prev_block_size);
			block->m_size = block_size;
			bucket_link_unsorted_head(heap, block);
			anchor->m_inuse.m_prevSize = inuse_prev_size(block_size, BLOCK_ANCHOR);
		}
		prev_block_size = anchor->m_size;
		block = block_next(anchor, anchor->m_size);
	}

	TBlock* last = heap->m_blocks.m_pLast;
	unsigned int size = (unsigned int)block_next(last, last->m_size) - (unsigned int)block;
	block_set_last(heap, block, size, prev_block_size);
	heap->m_blocks.m_pHigh = heap->m_blocks.m_pLast;







}


bool HeapExpand(THeap* heap, void* low, void* high) // FUNCTION: SHH360 0x82c455e8
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_heap(heap));
	ASSERT(heap->m_pIter == NULL);
	low = round_up2(low, MIN_ALIGN);
	high = (void*)round_down2((unsigned int)high + 1, MIN_ALIGN);
	if (low >= high)
	{
		ASSERTMSG(NULL, "Something really wrong, Should not be here!");
		return false;
	}



	TBlock* block = static_cast<TBlock*>(low);

	unsigned int block_size = (unsigned int)high - (unsigned int)low;
	TBlock* first = heap->m_blocks.m_pFirst;

	if (high <= (first < (TBlock*)heap ? (void*)first : (void*)heap))
	{
		if (high == first)
		{
			unsigned int free_size = block_size;

			if (block_is_free(first))
			{
				bucket_unlink(heap, first);

				free_size += first->m_size;
			}














			block_set_free(block, free_size, block_next(block, free_size), 0);
			bucket_link_unsorted_head(heap, block);
		}
		else
		{
			if (block_size < sizeof(TBlock))
			{
				return false;
			}

			unsigned int free_size = block_size - sizeof(TBlock);

			if (free_size < sizeof(TBlock))
			{
				unsigned int anchor_size = (unsigned int)first - (unsigned int)block;

				block_set_anchor(heap, block, anchor_size, free_size, 0);
				unknown_block_set_prev_size(block_next(block, anchor_size), anchor_size);
			}
			else
			{
				block->m_size = free_size;
				block->m_freePrevSize = 0;

				bucket_link_unsorted_head(heap, block);

				TBlock* anchor = block_next(block, free_size);
				unsigned int anchor_size = (unsigned int)first - (unsigned int)anchor;

				block_set_anchor(heap, anchor, anchor_size, 0, free_size);
				unknown_block_set_prev_size(block_next(anchor, anchor_size), anchor_size);
			}
		}

		heap->m_blocks.m_pFirst = block;
	}
	else
	{



		TBlock* last = heap->m_blocks.m_pLast;
		unsigned int last_size = last->m_size;
		if (block_size < sizeof(TBlock))
		{
			return false;
		}
		if (block == block_next(last, last_size))
		{

			last->m_size += block_size;
		}
		else
		{
			unsigned int anchor_size;

			unsigned int free_size = last_size - sizeof(TBlock);


			if (free_size < sizeof(TBlock))
			{
				// The last free block becomes the anchor when it cannot be split.
				anchor_size = (unsigned int)block - (unsigned int)last;
				if (block < block_next(last, free_size))
				{
					anchor_size = 0;
				}

				block_set_anchor(heap, last, anchor_size, free_size, free_block_get_prev_size(last));
			}
			else
			{
				last->m_size = free_size;

				if (heap->m_blocks.m_pHigh != last)
				{
					bucket_link_temp(heap, last, free_size);
				}
				else
				{
					bucket_link_unsorted_head(heap, last);
				}

				TBlock* anchor = block_next(last, free_size);

				if (block >= anchor)
					anchor_size = (unsigned int)block - (unsigned int)anchor;
				else
					anchor_size = 0;

				block_set_anchor(heap, anchor, anchor_size, 0, free_size);
			}






			block_set_last(heap, block, block_size, anchor_size);
		}
	}
	return true;
}


void HeapIter(THeap* heap, bool (*func)(void*, unsigned int, void*), void* param, unsigned int id, unsigned int mask) // FUNCTION: SHH360 0x82c43f00
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_heap(heap));
	ASSERT(heap->m_pIter == NULL);
	ASSERT(func != NULL);

	heap->m_pIter = heap->m_blocks.m_pFirst;
	for (;;)
	{
		TBlock* block = heap->m_pIter;
		unsigned int block_id = block->m_inuse.m_id;
		if (block_is_inuse(block) && inuse_block_get_type(block) == BLOCK_NORMAL &&
			(block_id & mask) == id)
		{
			if (!func(block_to_ptr(block), block_id, param))
			{
				break;
			}
			block = heap->m_pIter;
		}
		if (block == heap->m_blocks.m_pLast)
		{
			break;
		}
		heap->m_pIter = block_next(block, block->m_size);
	}
	heap->m_pIter = NULL;

}


void HeapTune(THeap* heap, bool empty_cache, bool empty_unsorted, bool refresh_bucket_mask, unsigned int* vsmall_threshold, unsigned int* next_block_id) // FUNCTION: SHH360 0x82c44028
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_heap(heap));
	if (vsmall_threshold)
	{
		unsigned int threshold = *vsmall_threshold + sizeof(TBlock);
		*vsmall_threshold = heap->m_vsmallThreshold - sizeof(TBlock);

		if (threshold <= 80)
		{
			heap->m_vsmallThreshold = threshold;
		}
	}
	if (empty_cache && heap->m_cacheCount)
	{
		cache_empty(heap);
	}
	if (empty_unsorted)
	{
		while (TBlock* block = bucket_get_tail(heap, &heap->m_unsortedBucket))
		{
			block_sort(heap, block, block->m_size);
		}
	}

	if (refresh_bucket_mask)
	{
		for (unsigned int i = 2; i < 96; ++i)
		{
			if (heap->m_sortedBucket[i].m_pTail == &heap->m_sortedBucket[i])
			{
				unsigned int index = sorted_mask_index(i);
				unsigned int bit = sorted_mask_bit(i);
				heap->m_sortedMask[index] &= ~bit;
			}
		}
	}




	if (next_block_id)
	{
		unsigned int id = heap->m_blockCounter;
		heap->m_blockCounter = *next_block_id;
		*next_block_id = id;
	}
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

static void HeapStats(const THeap* heap, THeapStats* stats) // FUNCTION: SHH360 0x82c44318 static StdMem::HeapStats
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_heap(heap));
	stats->m_numPhysicalBytes = 0;
	const TBlock* last = heap->m_blocks.m_pLast;
	stats->m_numLogBytes = (unsigned int)block_next(last, last->m_size) - (unsigned int)heap->m_blocks.m_pFirst;
	stats->m_numInuseBlocks = 0;
	stats->m_numCachedBlocks = 0;
	stats->m_numAnchorBlocks = 0;
	stats->m_numSmallFreeBlocks = 0;
	stats->m_numLargeFreeBlocks = 0;
	stats->m_numUnsortedFreeBlocks = 0;
	stats->m_numTempFreeBlocks = 0;
	stats->m_numOverheadBytes = 0;
	stats->m_numInuseBytes = 0;
	stats->m_numCachedBytes = 0;
	stats->m_numFreeBytes = 0;
	stats->m_maxFreeBlocks = 0;
	stats->m_numInternalFragBytes = 0;
	stats->m_numExternalFragBytes = 0;
	stats->m_numFailedAllocs = heap->m_numFailedAllocs;


	for (const TFree* p = heap->m_unsortedBucket.m_pTail; p != &heap->m_unsortedBucket; p = p->m_pPrev)
	{
		++stats->m_numUnsortedFreeBlocks;
	}
	for (const TFree* p = heap->m_tempBucket.m_pTail; p != &heap->m_tempBucket; p = p->m_pPrev)
	{
		++stats->m_numTempFreeBlocks;
	}

	const TBlock* block = heap->m_blocks.m_pFirst;
	for (;;)
	{
		unsigned int block_size = block->m_size;
		if (block_is_inuse(block))
		{
			switch (inuse_block_get_type(block))
			{
			case BLOCK_POOL:
			case BLOCK_NORMAL:
				++stats->m_numInuseBlocks;
				stats->m_numPhysicalBytes += block_size;
				stats->m_numOverheadBytes += sizeof(TBlock);
				stats->m_numInuseBytes += block_size - sizeof(TBlock);
				if (inuse_block_is_efrag(block))
				{
					stats->m_numExternalFragBytes += MIN_ALIGN;
				}
				break;
			case BLOCK_CACHED:
				++stats->m_numCachedBlocks;
				stats->m_numPhysicalBytes += block_size;
				stats->m_numOverheadBytes += sizeof(TBlock);
				stats->m_numCachedBytes += block_size - sizeof(TBlock);
				break;
			case BLOCK_ANCHOR:
				++stats->m_numAnchorBlocks;
				stats->m_numPhysicalBytes += sizeof(TBlock);
				stats->m_numOverheadBytes += sizeof(TBlock);
				break;
			}
		}
		else
		{
			stats->m_numPhysicalBytes += block_size;
			stats->m_numOverheadBytes += sizeof(TBlock);
			if (block_size < 256)
			{
				++stats->m_numSmallFreeBlocks;
			}
			else
			{
				++stats->m_numLargeFreeBlocks;
			}
			stats->m_numFreeBytes += block_size - sizeof(TBlock);
			if (block_size >= sizeof(TBlock))
			{
				unsigned int usable_size = block_size - sizeof(TBlock);
				if (usable_size > stats->m_maxFreeBlocks)
				{
					stats->m_maxFreeBlocks = usable_size;
				}
			}
		}
		if (block == last)
			break;
		block = block_next(block, block_size);
	}









}



void HeapDump(const THeap* heap, void (*func)(const char*, void*), void* param) // FUNCTION: SHH360 0x82c45900
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_heap(heap));
	ASSERT(func != NULL);

	const TBlock* last_block = heap->m_blocks.m_pLast;
	THeapStats stats;
	HeapStats(heap, &stats);
	outputf(func, param, "HEAP INFO\n");
	outputf(func, param, "LOW                        0x%08X\n", heap->m_blocks.m_pFirst);
	outputf(func, param, "HIGH                       0x%08X\n", (unsigned int)block_next(last_block, last_block->m_size) - 1);
	outputf(func, param, "PHY_SIZE                   %10u\n", stats.m_numPhysicalBytes);
	outputf(func, param, "LOG_SIZE                   %10u\n", stats.m_numLogBytes);
	outputf(func, param, "NUM_INUSE_BLOCKS           %10u\n", stats.m_numInuseBlocks);
	outputf(func, param, "NUM_CACHED_BLOCKS          %10u\n", stats.m_numCachedBlocks);
	outputf(func, param, "NUM_ANCHOR_BLOCKS          %10u\n", stats.m_numAnchorBlocks);
	outputf(func, param, "NUM_SMALL_FREE_BLOCKS      %10u\n", stats.m_numSmallFreeBlocks);
	outputf(func, param, "NUM_LARGE_FREE_BLOCKS      %10u\n", stats.m_numLargeFreeBlocks);
	outputf(func, param, "NUM_UNSORTED_FREE_BLOCKS   %10u\n", stats.m_numUnsortedFreeBlocks);
	outputf(func, param, "NUM_TEMP_FREE_BLOCKS       %10u\n", stats.m_numTempFreeBlocks);
	outputf(func, param, "NUM_OVERHEAD_BYTES         %10u\n", stats.m_numOverheadBytes);
	outputf(func, param, "NUM_INUSE_BYTES            %10u\n", stats.m_numInuseBytes);
	outputf(func, param, "NUM_CACHED_BYTES           %10u\n", stats.m_numCachedBytes);
	outputf(func, param, "NUM_FREE_BYTES             %10u\n", stats.m_numFreeBytes);
	outputf(func, param, "MAX_FREE_BLOCKS            %10u\n", stats.m_maxFreeBlocks);
	outputf(func, param, "NUM_IFRAG_BYTES            %10u\n", stats.m_numInternalFragBytes);
	outputf(func, param, "NUM_EFRAG_BYTES            %10u\n", stats.m_numExternalFragBytes);
	outputf(func, param, "NUM_FAILED_ALLOCS          %10u\n", stats.m_numFailedAllocs);

	outputf(func, param, "\nHEAP CONTENTS\n");
	outputf(func, param, "BLOCK      PTR/POOL   TYPE                           SIZE   LOG_SIZE BUCKET              ID\n");
	for (const TBlock* block = heap->m_blocks.m_pFirst; ; )
	{
		unsigned int block_size = block->m_size;
		char bucket_str[12];
		if (block_is_inuse(block))
		{
			static const char* inuse_block_str;
			static const char* const normal_block_str[] =
			{
				"INUSE                   ",
				"INUSE (EFRAG)           ",
				"INUSE (TEMP)            ",
				"INUSE (TEMP/EFRAG)      "
			};
			static const char* const pool_block_str[] =
			{
				"POOL                    ", "POOL (DYNAMIC)          ", "POOL (USER)             "
			};
			char inuse_ptr_str[11], inuse_id_str[11];
			char phy_size_str[12], log_size_str[12];
			StrCpy(inuse_ptr_str, "          ");
			StrCpy(inuse_id_str, "          ");
			sprintf(phy_size_str, "%10u", block_size);
			StrCpy(log_size_str, "           ");
			StrCpy(bucket_str, "           ");
			switch (inuse_block_get_type(block))
			{
			case BLOCK_NORMAL:
				{
					unsigned int index = inuse_block_is_efrag(block);
					index += 2 * inuse_block_is_temp(block);
					inuse_block_str = normal_block_str[index];
					sprintf(inuse_ptr_str, "0x%08X", block_to_ptr(block));
					sprintf(inuse_id_str, "%10u", block->m_inuse.m_id);
					break;
				}

			case BLOCK_CACHED:
				inuse_block_str = "FREE (CACHED)           ";
				sprintf(bucket_str, "CACHE %2u   ", index_vsmall(block_size));
				break;

			case BLOCK_ANCHOR:
				inuse_block_str = "ANCHOR                  ";
				sprintf(phy_size_str, "0x%08X", block_to_ptr(block));
				sprintf(log_size_str, "-0x%08X", (unsigned int)block_next(block, block_size) - 1);
				break;

			case BLOCK_POOL:
			{
				inuse_block_str = pool_block_str[block->m_inuse.m_id];
				const void* ptr = block_to_ptr(block);
				for (const TPool* pool = heap->m_pPoolHead; pool; pool = pool->m_pHeapNext)
				{
					const TChunk* chunk;
					for (chunk = pool->m_pChunkHead; chunk; chunk = chunk->m_pNext)
					{
						if (ptr == chunk->m_pBase)
						{
							break;
						}
					}

					if (chunk || ptr == pool)
					{
						sprintf(inuse_ptr_str, "0x%08X", pool);
						break;
					}
				}
				break;
			}
			}
			outputf(func, param, "0x%08X %s %s %s%s %s %s\n", block, inuse_ptr_str, inuse_block_str,
				phy_size_str, log_size_str, bucket_str, inuse_id_str);
		}
		else
		{
			static const char* const free_block_str[] =
			{
				"           ", "(HIGH)     ", "(FRAG)     ", "(HIGH/FRAG)"
			};
			if (block == last_block)
			{
				StrCpy(bucket_str, "LAST       ");
			}
			else if (bucket_contains_block(&heap->m_unsortedBucket, block))
			{
				StrCpy(bucket_str, "UNSORTED   ");
			}
			else if (bucket_contains_block(&heap->m_tempBucket, block))
			{
				StrCpy(bucket_str, "TEMP       ");
			}
			else
			{
				unsigned int index;
				const char* type;
				if (block_size < 256)
				{
					index = index_small(block_size);
					type = "SMALL";
				}
				else
				{
					index = index_large(block_size);
					type = "LARGE";
				}
				if (bucket_contains_block(&heap->m_sortedBucket[index], block))
				{
					sprintf(bucket_str, "%s %2u   ", type, index);
				}
				else
				{
					StrCpy(bucket_str, "**UNKNOWN**");
				}
			}
			unsigned int index = (block == heap->m_blocks.m_pHigh) + 2 * (block == heap->m_blocks.m_pFrag);
			outputf(func, param, "0x%08X            FREE %s         %10u            %s\n", block, free_block_str[index], block_size, bucket_str);
		}
		if (block == last_block)
		{
			break;
		}
		block = block_next(block, block_size);
	}

	for (const TPool* pool = heap->m_pPoolHead; pool; pool = pool->m_pHeapNext)
	{
		unsigned int numFree;
		PoolInfo(pool, NULL, &numFree, NULL, NULL);
		outputf(func, param, "\nPOOL INFO\n");
		outputf(func, param, "POOL                0x%08X\n", pool);
		outputf(func, param, "ITEM_ALIGN          %10u\n", pool->m_itemAlign);
		outputf(func, param, "ITEM_SIZE           %10u\n", pool->m_itemLogSize);
		outputf(func, param, "NUM_DYNAMIC         %10u\n", pool->m_numDynamic);
		outputf(func, param, "NUM_INUSE           %10u\n", pool->m_numInuse);
		outputf(func, param, "NUM_FREE            %10u\n", numFree);
		outputf(func, param, "MAX_INUSE           %10u\n", pool->m_maxInuse);
		outputf(func, param, "NUM_FAILED_ALLOCS   %10u\n", pool->m_numFailedAllocs);
		if (pool->m_pChunkHead)
		{
			static const char* const pool_chunk_str[] =
			{
				"PREALLOC", "DYNAMIC ", "USER    "
			};
			outputf(func, param, "\nTYPE     BASE         NUM_ITEM  NUM_INUSE\n");
			for (const TChunk* chunk = pool->m_pChunkHead; chunk; chunk = chunk->m_pNext)
			{
				unsigned int id = ptr_to_block(chunk->m_pBase)->m_inuse.m_id;
				outputf(func, param, "%s 0x%08X %10u %10u\n", pool_chunk_str[id], chunk->m_pBase, chunk->m_numItem, chunk->m_numInuse);
			}
			outputf(func, param, "\nPOOL CONTENTS\n");
			outputf(func, param, "ITEM       PTR        TYPE                  ID\n");
			for (const TChunk* chunk = pool->m_pChunkHead; chunk; chunk = chunk->m_pNext)
			{
				const TItem* item = static_cast<const TItem*>(chunk->m_pBase);
				unsigned int count = chunk->m_numItem;
				unsigned int item_size = pool->m_itemSize;
				do
				{
					if (item_is_inuse(item))
					{
						static const char* const inuse_item_str[2] = { "       " };
						unsigned int index = 0; // Only the first entry is populated for pool items.









						outputf(func, param, "0x%08X 0x%08X INUSE %s %10u\n", item, item_to_ptr(item), inuse_item_str[index], item->m_inuseID);
					}
					else
					{
						outputf(func, param, "0x%08X            FREE\n", item);
					}

					item = reinterpret_cast<const TItem*>(reinterpret_cast<const unsigned char*>(item) + item_size);
				} while (--count);
			}
		}
	}

	outputf(func, param, "\n\n\n");
}


bool AutoExpandHeap(THeap* pHeap, unsigned int attemptedAllocSize) // FUNCTION: SHH360 0x82c46238
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));

	ASSERT(g_autoExpand);

	enum { MB = 1024 * 1024, EXPAND_SIZE = 64 * MB };
	unsigned int idealSize = (attemptedAllocSize / EXPAND_SIZE + 1) * EXPAND_SIZE;

	bool found = false;
	while (!found && idealSize >= attemptedAllocSize)
	{
		void* ptr = malloc(idealSize);
		if (ptr)
		{
			found = true;
			free(ptr);
		}
		else
		{
			idealSize -= MB;
		}
	}









	ASSERTMSG(idealSize>=attemptedAllocSize, TErrorString("Could not allocate a block for %ld bytes", attemptedAllocSize));






	void* pHeapAddition = malloc(idealSize);


	ASSERT(pHeapAddition);


	gMmeAllocationManager.Add(pHeapAddition, pHeap);

	return HeapExpand(pHeap, pHeapAddition, static_cast<unsigned char*>(pHeapAddition) + idealSize - 1);
}


void* HeapMalloc(unsigned int size, unsigned int externalDebugSize) // FUNCTION: SHH360 0x82c46f78
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	if (!g_isInitialized)
	{
		HeapAutoCreate();
	}















	size = round_up2(size, 16);
	TBlock* block = block_find(THeap::s_DefaultHeap, size);
	if (!block && g_autoExpand)
	{
		if (AutoExpandHeap(THeap::s_DefaultHeap, size))
		{
			block = block_find(THeap::s_DefaultHeap, size);
		}
	}





	void* ptr = block_alloc(THeap::s_DefaultHeap, block, size, externalDebugSize);





	return ptr;
}


void* HeapMalloc(unsigned int size, unsigned int align, unsigned int externalDebugSize) // FUNCTION: SHH360 0x82c47060
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	if (!g_isInitialized)
	{
		HeapAutoCreate();
	}













	if (align < MIN_ALIGN)
	{
		align = MIN_ALIGN;
	}
	size = round_up2(size, 16);
	TBlock* block = block_find(THeap::s_DefaultHeap, size, 0, align);
	if (!block && g_autoExpand)
	{
		if (AutoExpandHeap(THeap::s_DefaultHeap, size))
		{
			block = block_find(THeap::s_DefaultHeap, size, 0, align);
		}
	}



	void* ptr = block_alloc(THeap::s_DefaultHeap, block, size, externalDebugSize);












	return ptr;
}




void* HeapMalloc(THeap* heap, unsigned int size, unsigned int externalDebugSize) // FUNCTION: SHH360 0x82c46378
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_heap(heap));















	size = round_up2(size, 16);
	TBlock* block = block_find(heap, size);
	if (!block && g_autoExpand)
	{
		if (AutoExpandHeap(heap, size))
		{
			block = block_find(heap, size);
		}
	}





	void* ptr = block_alloc(heap, block, size, externalDebugSize);





	return ptr;
}


void* HeapMalloc(THeap* heap, unsigned int size, unsigned int align, unsigned int externalDebugSize) // FUNCTION: SHH360 0x82c46450
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_heap(heap));













	if (align < MIN_ALIGN)
	{
		align = MIN_ALIGN;
	}
	size = round_up2(size, 16);
	TBlock* block = block_find(heap, size, 0, align);
	if (!block && g_autoExpand)
	{
		if (AutoExpandHeap(heap, size))
		{
			block = block_find(heap, size, 0, align);
		}
	}



	void* ptr = block_alloc(heap, block, size, externalDebugSize);





	return ptr;
}


void* HeapTempMalloc(unsigned int size, unsigned int externalDebugSize) // FUNCTION: SHH360 0x82c47170
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	if (!g_isInitialized)
	{
		HeapAutoCreate();
	}











	size = round_up2(size, 16);
	TBlock* block = block_find_temp(THeap::s_DefaultHeap, size);
	if (!block && g_autoExpand)
	{
		if (AutoExpandHeap(THeap::s_DefaultHeap, size))
		{
			block = block_find_temp(THeap::s_DefaultHeap, size);
		}
	}





	void* ptr = block_alloc(THeap::s_DefaultHeap, block, size, externalDebugSize);





	return ptr;
}


void* HeapTempMalloc(unsigned int size, unsigned int align, unsigned int externalDebugSize) // FUNCTION: SHH360 0x82c47258
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	if (!g_isInitialized)
	{
		HeapAutoCreate();
	}










	if (align < MIN_ALIGN)
	{
		align = MIN_ALIGN;
	}
	size = round_up2(size, 16);
	TBlock* block = block_find_temp(THeap::s_DefaultHeap, size, 0, align);
	if (!block && g_autoExpand)
	{
		if (AutoExpandHeap(THeap::s_DefaultHeap, size))
		{
			block = block_find_temp(THeap::s_DefaultHeap, size, 0, align);
		}
	}



	void* ptr = block_alloc(THeap::s_DefaultHeap, block, size, externalDebugSize);





	return ptr;
}


void* HeapTempMalloc(THeap* heap, unsigned int size, unsigned int externalDebugSize) // FUNCTION: SHH360 0x82c46550
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_heap(heap));











	size = round_up2(size, 16);
	TBlock* block = block_find_temp(heap, size);
	if (!block && g_autoExpand)
	{
		if (AutoExpandHeap(heap, size))
		{
			block = block_find_temp(heap, size);
		}
	}





	void* ptr = block_alloc(heap, block, size, externalDebugSize);





	return ptr;
}


void* HeapTempMalloc(THeap* heap, unsigned int size, unsigned int align, unsigned int externalDebugSize) // FUNCTION: SHH360 0x82c46628
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_heap(heap));










	if (align < MIN_ALIGN)
	{
		align = MIN_ALIGN;
	}
	size = round_up2(size, 16);
	TBlock* block = block_find_temp(heap, size, 0, align);
	if (!block && g_autoExpand)
	{
		if (AutoExpandHeap(heap, size))
		{
			block = block_find_temp(heap, size, 0, align);
		}
	}



	void* ptr = block_alloc(heap, block, size, externalDebugSize);





	return ptr;
}


void* HeapResize(void* ptr, unsigned int newSize) // FUNCTION: SHH360 0x82c47368
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	if (ptr && ptr_is_heap_block(ptr))
	{

		ASSERT(MemIsValid(ptr));

		TBlock* block = ptr_to_block(ptr);
		unsigned int cooked_size = raw_to_cooked(newSize);
		if (block->m_size != cooked_size)
		{
			THeap* heap = inuse_block_get_heap(block);
			if (!block_resize(heap, block, cooked_size))
			{
				++heap->m_numFailedAllocs;
				return NULL;
			}
		}















		return ptr;
	}

	return NULL;



}


void* HeapRealloc(void* ptr, unsigned int newSize) // FUNCTION: SHH360 0x82c47468
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	if (!ptr)
	{
		return HeapMalloc(newSize, 0);
	}
	if (ptr_is_heap_block(ptr))
	{

		ASSERT(MemIsValid(ptr));

		TBlock* block = ptr_to_block(ptr);
		unsigned int cooked_size = raw_to_cooked(newSize);
		if (block->m_size != cooked_size)
		{
			THeap* heap = inuse_block_get_heap(block);
			if (!block_resize(heap, block, cooked_size))
			{
				TBlock* new_block = block_find(heap, newSize);
				if (new_block)
				{
					MemCpy(block_to_ptr(new_block), ptr, block->m_size - sizeof(TBlock));
					new_block->m_inuse.m_id = block->m_inuse.m_id;
					block_consolidate_free(heap, block);
					block = new_block;
				}
				else
				{
					++heap->m_numFailedAllocs;
					return NULL;
				}
			}
		}


















		return block_to_ptr(block);
	}

	return NULL;



}


void* HeapRealloc(void* ptr, unsigned int newSize, unsigned int align) // FUNCTION: SHH360 0x82c475d8
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_align(align));

	if (align < MIN_ALIGN)
		align = MIN_ALIGN;
	if (!ptr)
	{
		return HeapMalloc(newSize, align, 0);
	}
	if (ptr_is_heap_block(ptr))
	{

		ASSERT(MemIsValid(ptr));
		bool realign = !is_aligned(ptr, align);
		TBlock* block = ptr_to_block(ptr);
		unsigned int cooked_size = raw_to_cooked(newSize);
		if (realign || block->m_size != cooked_size)
		{
			THeap* heap = inuse_block_get_heap(block);
			if (realign || !block_resize(heap, block, cooked_size))
			{
				TBlock* new_block = block_find(heap, newSize, 0, align);
				if (new_block)
				{
					MemCpy(block_to_ptr(new_block), ptr, block->m_size - sizeof(TBlock));
					new_block->m_inuse.m_id = block->m_inuse.m_id;
					block_consolidate_free(heap, block);
					block = new_block;
				}
				else
				{
					++heap->m_numFailedAllocs;
					return NULL;
				}
			}
		}


















		return block_to_ptr(block);
	}

	return NULL;



}


TPool* PoolCreate(THeap* heap, unsigned int size, unsigned int align, unsigned int num_initial, unsigned int num_dynamic) // FUNCTION: SHH360 0x82c445b0
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_heap(heap));
	ASSERT(is_valid_align(align));

	TPool pool;
	pool.m_pHeap = heap;
	if (align < MIN_ALIGN)
	{
		align = MIN_ALIGN;
	}
	pool.m_itemAlign = align > sizeof(void*) ? align : sizeof(void*);
	pool.m_itemSize = round_up2(size + sizeof(TItem), pool.m_itemAlign);
	pool.m_itemLogSize = size;
	pool.m_pItemHead = NULL;
	pool.m_pChunkHead = NULL;
	pool.m_pChunkTail = NULL;
	pool.m_pIter = NULL;
	pool.m_numDynamic = num_dynamic;
	pool.m_numInuse = 0;
	pool.m_maxInuse = 0;
	pool.m_itemCounter = 0;
	pool.m_numFailedAllocs = 0;

	TPool* ppool = &pool;




	if (add_chunk(&ppool, 0, num_initial))
	{
		ppool->m_pHeapNext = heap->m_pPoolHead;
		ppool->m_pHeapPrev = NULL;
		if (heap->m_pPoolHead)
		{
			heap->m_pPoolHead->m_pHeapPrev = ppool;
		}
		heap->m_pPoolHead = ppool;

		ppool->m_pSystemNext = TPool::s_PoolHead;
		ppool->m_pSystemPrev = NULL;
		if (TPool::s_PoolHead)
		{
			TPool::s_PoolHead->m_pSystemPrev = ppool;
		}
		TPool::s_PoolHead = ppool;

		return ppool;
	}

	return NULL;


}


void PoolDestroy(TPool* pool, bool (*func)(void*, unsigned int, void*), void* param) // FUNCTION: SHH360 0x82c46728
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_pool(pool));
	ASSERT(pool->m_pIter == NULL);
	if (func)
	{
		PoolIter(pool, func, param, 0, 0);
	}

	THeap* heap = pool->m_pHeap;

	TPool* heapnext = pool->m_pHeapNext;
	TPool* heapprev;
	if (pool == heap->m_pPoolHead)
	{
		heap->m_pPoolHead = heapnext;
		heapprev = NULL;
	}
	else
	{
		heapprev = pool->m_pHeapPrev;
		heapprev->m_pHeapNext = heapnext;
	}
	if (heapnext)
		heapnext->m_pHeapPrev = heapprev;



	TPool* systemnext = pool->m_pSystemNext;
	TPool* systemprev;
	if (pool == TPool::s_PoolHead)
	{
		systemprev = NULL;
		TPool::s_PoolHead = systemnext;
	}
	else
	{
		systemprev = pool->m_pSystemPrev;
		systemprev->m_pSystemNext = systemnext;
	}
	if (systemnext)
		systemnext->m_pSystemPrev = systemprev;


	TChunk* chunk = pool->m_pChunkHead;
	if (chunk)
	{
		bool contains_pool = chunk_contains_pool(chunk, pool);
		do
		{
			TChunk* next = chunk->m_pNext;
			block_consolidate_free(heap, ptr_to_block(chunk->m_pBase));
			chunk = next;
		} while (chunk);
		if (contains_pool)
		{
			return;
		}
	}

	block_consolidate_free(heap, ptr_to_block(pool));

}


void PoolReset(TPool* pool, bool (*func)(void*, unsigned int, void*), void* param) // FUNCTION: SHH360 0x82c46890
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_pool(pool));
	ASSERT(pool->m_pIter == NULL);
	if (func)
	{
		PoolIter(pool, func, param, 0, 0);
	}
	pool->m_pItemHead = NULL;
	pool->m_numInuse = 0;
	pool->m_maxInuse = 0;
	pool->m_itemCounter = 0;
	pool->m_numFailedAllocs = 0;
	TChunk* prev_tail = NULL;
	for (TChunk* chunk = pool->m_pChunkHead; chunk; chunk = chunk->m_pNext)
	{
		add_item(pool, chunk, prev_tail);
		prev_tail = chunk;
	}
}


bool PoolExpand(TPool* pool, unsigned int numItem) // FUNCTION: SHH360 0x82c44770
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_pool(pool));
	return add_chunk(&pool, 2, numItem);
}


void PoolCompact(TPool* pool) // FUNCTION: SHH360 0x82c44800
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_pool(pool));
	TChunk* chunk = pool->m_pChunkHead;
	if (!chunk)
		return;

	TChunk* prev = NULL;
	if (chunk_contains_pool(chunk, pool))
	{
		if (chunk->m_pItemTail)
		{
			prev = chunk;
		}
		chunk = chunk->m_pNext;
	}
	while (chunk)
	{
		TChunk* next = chunk->m_pNext;
		if (!chunk->m_numInuse)
		{
			if (!prev)
			{
				pool->m_pItemHead = chunk->m_pItemTail->m_pFreeNext;
			}
			else
			{
				prev->m_pItemTail->m_pFreeNext = chunk->m_pItemTail->m_pFreeNext;
			}

			remove_chunk(pool, chunk);
		}
		else if (chunk->m_pItemTail)
		{
			prev = chunk;
		}

		chunk = next;
	}

}


void PoolIter(TPool* pool, bool (*func)(void*, unsigned int, void*), void* param, unsigned int id, unsigned int mask) // FUNCTION: SHH360 0x82c448f8
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_pool(pool));
	ASSERT(pool->m_pIter == NULL);
	ASSERT(func != NULL);
	if (!pool->m_numInuse)
		return;

	unsigned int item_size = pool->m_itemSize;
	TChunk* next;
	for (TChunk* chunk = pool->m_pChunkHead; chunk; chunk = next)
	{
		next = chunk->m_pNext;
		if (!chunk->m_numInuse)
			continue;
		pool->m_pIter = chunk;
		TItem* item = static_cast<TItem*>(chunk->m_pBase);
		unsigned int count = chunk->m_numItem;
		do
		{
			if (item_is_inuse(item) && (item->m_inuseID & mask) == id)
			{
				if (!func(item_to_ptr(item), item->m_inuseID, param))
				{
					goto done;
				}
				if (pool->m_pIter != chunk)
				{
					next = pool->m_pIter;
					break;
				}
			}
			item = reinterpret_cast<TItem*>(reinterpret_cast<unsigned char*>(item) + item_size);
		} while (--count);
	}




done:
	pool->m_pIter = NULL;

}


void PoolTune(TPool* pool, unsigned int* num_dynamic, unsigned int* next_item_id) // FUNCTION: SHH360 0x82c44a50
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_pool(pool));
	if (num_dynamic)
	{
		unsigned int n = pool->m_numDynamic;
		pool->m_numDynamic = *num_dynamic;
		*num_dynamic = n;
	}
	if (next_item_id)
	{
		unsigned int id = pool->m_itemCounter;
		pool->m_itemCounter = *next_item_id;
		*next_item_id = id;
	}
}


void PoolInfo(const TPool* pool, unsigned int* numInuse, unsigned int* numFree, unsigned int* maxInuse, unsigned int* numFailedAllocs) // FUNCTION: SHH360 0x82c44ae8
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_pool(pool));
	if (numInuse)
	{
		*numInuse = pool->m_numInuse;
	}
	if (numFree)
	{
		unsigned int count = 0;
		for (TChunk* chunk = pool->m_pChunkHead; chunk; chunk = chunk->m_pNext)
		{
			count += chunk->m_numItem - chunk->m_numInuse;
		}
		*numFree = count;
	}
	if (maxInuse)
	{
		*maxInuse = pool->m_maxInuse;
	}
	if (numFailedAllocs)
	{
		*numFailedAllocs = pool->m_numFailedAllocs;
	}
}


void* PoolMalloc(TPool* pool) // FUNCTION: SHH360 0x82c44bc0
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(is_valid_pool(pool));
	TItem* item = item_find(pool);
	if (item)
	{
		item->m_inuseID = pool->m_itemCounter++;






		return item_to_ptr(item);
	}
	else
	{
		++pool->m_numFailedAllocs;
		return NULL;
	}
}


void MemFree(void* ptr) // FUNCTION: SHH360 0x82c477d0
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));

	if (!ptr || !MemIsValid(ptr))
	{
		return;
	}








	if (ptr_is_heap_block(ptr))
	{

		TBlock* block = ptr_to_block(ptr);
		THeap* heap = inuse_block_get_heap(block);
		unsigned int block_size = block->m_size;

		if (block_size <= heap->m_vsmallThreshold && !inuse_block_is_temp(block) &&
			block_next(block, block_size) < heap->m_blocks.m_pHigh)
		{
			cache_link_head(heap, block, block_size);
		}
		else
		{
			block_consolidate_free(heap, block);
		}
	}
	else
	{
		TItem* item = ptr_to_item(ptr);
		TChunk* chunk = item_get_chunk(item);
		item_free(chunk, item);
	}









}


void MemReportSmallAllocations(unsigned int& AttemptedAllocations, unsigned int& CompletedAllocations) // FUNCTION: SHH360 0x82c44c68
{
	AttemptedAllocations = 0;
	CompletedAllocations = 0;
}






void MemInfo(const void* ptr, THeap** heap, TPool** pool, unsigned int* phySize, unsigned int* id) // FUNCTION: SHH360 0x82c478a8
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));

	ASSERT(MemIsValid(ptr));















	THeap* tmp_heap;
	TPool* tmp_pool;
	unsigned int tmp_size;
	unsigned int tmp_id;
	if (ptr_is_heap_block(ptr))
	{
		const TBlock* block = ptr_to_block(ptr);
		tmp_pool = NULL;
		tmp_heap = inuse_block_get_heap(block);
		tmp_size = block->m_size - sizeof(TBlock);
		tmp_id = block->m_inuse.m_id;
	}
	else
	{
		const TItem* item = ptr_to_item(ptr);
		tmp_heap = NULL;
		tmp_pool = item_get_chunk(item)->m_pPool;
		tmp_size = tmp_pool->m_itemLogSize;
		tmp_id = item->m_inuseID;
	}




	if (heap)
	{
		*heap = tmp_heap;
	}
	if (pool)
	{
		*pool = tmp_pool;
	}
	if (phySize)
	{
		*phySize = tmp_size;
	}
	if (id)
	{
		*id = tmp_id;
	}
}



void MemSetId(const void* ptr, unsigned int* id) // FUNCTION: SHH360 0x82c479a8
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	ASSERT(MemIsValid(ptr));
	ASSERT(id != NULL);





	if (ptr_is_heap_block(ptr))
	{
		TBlock* block = ptr_to_block(ptr);
		unsigned int old_id = block->m_inuse.m_id;
		block->m_inuse.m_id = *id;
		*id = old_id;
	}
	else
	{
		TItem* item = ptr_to_item(ptr);
		unsigned int old_id = item->m_inuseID;
		item->m_inuseID = *id;
		*id = old_id;
	}




}



bool MemIsValid(const void* ptr) // FUNCTION: SHH360 0x82c46980
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));





	if (ptr && is_aligned(ptr, 16))
	{
		if (ptr_is_heap_block(ptr))
		{
			const TBlock* block = ptr_to_block(ptr);

			return is_aligned(ptr, MIN_ALIGN) && block_is_inuse(block) && inuse_block_check(block, true);
		}
		else
		{
			const TItem* item = ptr_to_item(ptr);
			return item_is_inuse(item) && inuse_item_check(item, true);
		}
	}
	return false;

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

void FindNeighborBlocks(StdMem::THeap* heap, TFragReport::TBlockInfo* pBlocks, bool bFree) // FUNCTION: SHH360 0x82c44f10
{
	using namespace StdMem;
	const TBlock* last = heap->m_blocks.m_pLast;

	for (unsigned int i = 0; i < 20; ++i)
	{
		TFragReport::TBlockInfo& info = pBlocks[i];
		const TBlock* target = ptr_to_block((const void*)info.position);
		const TBlock* prior = 0;
		bool found = false;

		const TBlock* block = heap->m_blocks.m_pFirst;
		for (;;)
		{
			unsigned int block_size = block->m_size;
			if (bFree == !(block_is_inuse(block) &&
				(inuse_block_get_type(block) == BLOCK_NORMAL || inuse_block_get_type(block) == BLOCK_POOL)))
			{
				if (block == target)
				{
					found = true;
					info.priorSameClassBlock = prior;
				}
				else if (found)
				{
					info.nextSameClassBlock = block;
					break;
				}

				if (!found)
				{
					prior = block;
					info.numBlocksToPriorSameClassBlock = 0;
				}
			}
			else if (found)
				++info.numBlocksToNextSameClassBlock;
			else
				++info.numBlocksToPriorSameClassBlock;

			if (block == last)
				break;
			block = block_next(block, block_size);
		}


		if (info.numBlocksToNextSameClassBlock)
			++info.numBlocksToNextSameClassBlock;

		if (info.numBlocksToPriorSameClassBlock)
			++info.numBlocksToPriorSameClassBlock;


		const TBlock* prev = info.priorSameClassBlock;
		const TBlock* next = info.nextSameClassBlock;
		if (prev)
			info.numBytesToPriorSameClassBlock = (unsigned int)info.block - prev->m_size - (unsigned int)prev - sizeof(TBlock);

		if (next)
			info.numBytesToNextSameClassBlock = (unsigned int)next - info.block->m_size - (unsigned int)info.block - sizeof(TBlock);
	}
}






void Mem_GetFragReport(TFragReport& report, EFragReportSortResults eSort) // FUNCTION: SHH360 0x82c45078
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	using namespace StdMem;
	THeap* heap = THeap::s_DefaultHeap;
	ASSERT(is_valid_heap(heap));

	MemSet(&report, 0, sizeof(report));
	report.m_nHeapStart = (unsigned int)heap->m_blocks.m_pFirst;

	unsigned int numInUse = 0;
	unsigned int numFree = 0;
	unsigned int allocBytes = 0;
	unsigned int freeBytes = 0;
	unsigned int largestFree = 0;
	unsigned int heapSize = 0;

	const TBlock* last = heap->m_blocks.m_pLast;
	const TBlock* block = heap->m_blocks.m_pFirst;
	for (unsigned int sequence = 0; ; ++sequence)
	{
		unsigned int block_size = block->m_size;
		bool is_inuse = block_is_inuse(block);
		heapSize += block_size;

		if (is_inuse && (inuse_block_get_type(block) == BLOCK_NORMAL || inuse_block_get_type(block) == BLOCK_POOL))
		{
			++numInUse;
			allocBytes += block_size - sizeof(TBlock);

			for (unsigned int i = 0; i < 20; ++i)
			{
				if (block_size > report.m_largestUsedBlocks[i].sizeBytes)
				{
					for (unsigned int j = 19; j > i; --j)
						report.m_largestUsedBlocks[j] = report.m_largestUsedBlocks[j - 1];


					report.m_largestUsedBlocks[i].sequence = sequence;
					report.m_largestUsedBlocks[i].block = block;
					report.m_largestUsedBlocks[i].sizeBytes = block_size;
					report.m_largestUsedBlocks[i].position = (unsigned int)block_to_ptr(block);
					break;
				}
			}
		}

		else if (!is_inuse || inuse_block_get_type(block) == BLOCK_CACHED)
		{
			++numFree;
			freeBytes += block_size - sizeof(TBlock);


			if (block_size > sizeof(TBlock))
			{
				unsigned int usable_size = block_size - sizeof(TBlock);
				if (usable_size > largestFree)
					largestFree = usable_size;
				for (unsigned int i = 0; i < 20; ++i)

				{
					if (block_size > report.m_largestFreeBlocks[i].sizeBytes)
					{
						for (unsigned int j = 19; j > i; --j)
							report.m_largestFreeBlocks[j] = report.m_largestFreeBlocks[j - 1];



						report.m_largestFreeBlocks[i].sequence = sequence;
						report.m_largestFreeBlocks[i].block = block;
						report.m_largestFreeBlocks[i].sizeBytes = block_size;
						report.m_largestFreeBlocks[i].position = (unsigned int)block_to_ptr(block);
						break;

					}
				}
			}
		}

		if (block == last)
			break;

		block = block_next(block, block_size);
	}


	report.m_nHeapAllocBytes = allocBytes;
	report.m_nHeapFree = freeBytes;
	report.m_nHeapSize = heapSize;
	report.m_nBlocksInUse = numInUse;
	report.m_nBlocksFree = numFree;

	report.m_fFragFactor = 0.0f;
	report.m_nHeapFrag = freeBytes - largestFree;
	FindNeighborBlocks(heap, report.m_largestFreeBlocks, true);

	FindNeighborBlocks(heap, report.m_largestUsedBlocks, false);



	for (int i = 0; i < 20; ++i)
	{
		for (int j = i + 1; j < 20; ++j)
		{
			TFragReport::TBlockInfo& a = report.m_largestFreeBlocks[i];
			TFragReport::TBlockInfo& b = report.m_largestFreeBlocks[j];
			bool swap = false;

			switch (eSort)
			{
			case SORT_LargeToSmall:
				swap = a.sizeBytes < b.sizeBytes;
				break;

			case SORT_SmallToLarge:
				swap = a.sizeBytes > b.sizeBytes;
				break;

			case SORT_Sequence:
				swap = a.sequence > b.sequence;
				break;
			}

			if (swap)
			{
				TFragReport::TBlockInfo temp = a;
				a = b;
				b = temp;
			}
		}
	}

	for (int i = 0; i < 20; ++i)
	{
		for (int j = i + 1; j < 20; ++j)
		{
			TFragReport::TBlockInfo& a = report.m_largestUsedBlocks[i];
			TFragReport::TBlockInfo& b = report.m_largestUsedBlocks[j];
			bool swap = false;

			switch (eSort)
			{
			case SORT_LargeToSmall:
				swap = a.sizeBytes < b.sizeBytes;
				break;

			case SORT_SmallToLarge:
				swap = a.sizeBytes > b.sizeBytes;
				break;

			case SORT_Sequence:
				swap = a.sequence > b.sequence;
				break;
			}

			if (swap)
			{
				TFragReport::TBlockInfo temp = a;
				a = b;
				b = temp;
			}
		}
	}
}
#endif
