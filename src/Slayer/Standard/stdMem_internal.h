#ifndef STDMEM_INTERNAL_H
#define STDMEM_INTERNAL_H
#ifdef _XBOX
#include "StdAssert.h"
extern unsigned int MIN_ALIGN;

namespace StdMem
{
struct THeap;
struct TPool;
struct TBlock;
struct TChunk;
struct TSmallHeapManager;

struct TFree
{
	union
	{
		TFree* m_pHead;
		TBlock* m_pHeadBlock;
		TFree* m_pNext;
		TBlock* m_pNextBlock;
	};
	union
	{
		TFree* m_pTail;
		TBlock* m_pTailBlock;
		TFree* m_pPrev;
		TBlock* m_pPrevBlock;
	};
};

struct TInuse
{
	union
	{
		unsigned int m_id;
		TBlock* m_pNextVSmall;
		TBlock* m_pNextAnchor;
	};
	unsigned int m_prevSize;
};

struct TBlock
{
	union
	{
		TFree m_free;
		TInuse m_inuse;
	};
	unsigned int m_size;
	union
	{
		unsigned int m_freePrevSize;
		THeap* m_pInuseHeap;
	};
};

struct THeap
{
	struct TBlocks
	{
		TBlock* m_pFirst;
		TBlock* m_pLast;
		TBlock* m_pFrag;
		TBlock* m_pHigh;
	};

	unsigned int m_vsmallThreshold;
	unsigned int m_bucketCount;
	unsigned int m_cacheCount;
	unsigned int m_tempCount;
	unsigned int m_sortedMask[3];
	union
	{
		TBlocks m_blocks;
		TFree m_sortedBucket[96];
	};
	union
	{
		TFree m_unsortedBucket;
		TBlock* m_pVSmallCache[11];
	};
	TFree m_tempBucket;
	unsigned int m_blockCounter;
	TBlock* m_pIter;
	TBlock* m_pAnchorHead;
	TPool* m_pPoolHead;
	unsigned int m_numFailedAllocs;
	THeap* m_pNext;
	THeap* m_pPrev;

	static THeap* s_DefaultHeap;
	static THeap* s_PersistentHeap;
	static THeap* s_HeapHead;
	static TSmallHeapManager s_smallHeap;
};

struct TItem
{
	union
	{
		unsigned int m_inuseID;
		TItem* m_pFreeNext;
	};
	TChunk* m_pChunk;
};

struct TChunk
{
	TPool* m_pPool;
	TChunk* m_pNext;
	TChunk* m_pPrev;
	void* m_pBase;
	unsigned int m_numItem;
	unsigned int m_numInuse;
	TItem* m_pItemHead;
	TItem* m_pItemTail;
};

struct TPool
{
	THeap* m_pHeap;
	unsigned int m_itemAlign;
	unsigned int m_itemSize;
	unsigned int m_itemLogSize;
	TItem* m_pItemHead;
	TChunk* m_pChunkHead;
	TChunk* m_pChunkTail;
	TChunk* m_pIter;
	unsigned int m_numDynamic;
	unsigned int m_numInuse;
	unsigned int m_maxInuse;
	unsigned int m_itemCounter;
	unsigned int m_numFailedAllocs;
	TPool* m_pSystemNext;
	TPool* m_pSystemPrev;
	TPool* m_pHeapNext;
	TPool* m_pHeapPrev;

	static TPool* s_PoolHead;
};

void MemCrc(const void* ptr, bool* enableCRC);
void MemDebugInfo(const void* ptr, bool* is_crced, void** externalDebugTrack);
void HeapCheck(const THeap* heap);

enum
{
	CHUNK_TAG = 1,
	BLOCK_INUSE = 2,
	BLOCK_EFRAG = 4,
	BLOCK_TYPE_MASK = 3,
	BLOCK_TEMP = 4,
	BLOCK_NORMAL = 0,
	BLOCK_CACHED = 1,
	BLOCK_ANCHOR = 2,
	BLOCK_POOL = 3
};































unsigned int index_vsmall(unsigned int size);
unsigned int index_small(unsigned int size);
unsigned int index_large(unsigned int size);
void cache_link_head(THeap* heap, TBlock* block, unsigned int block_size);
TBlock* cache_get_head(THeap* heap, unsigned int block_size);
void cache_unlink(THeap* heap, const TBlock* block);
void bucket_unsorted_set(THeap* heap, TBlock* block);
void bucket_link_unsorted_head(THeap* heap, TBlock* block);
void bucket_link_temp(THeap* heap, TBlock* block, unsigned int block_size);
void bucket_link_sorted(THeap* heap, TBlock* block, TFree* next, TFree* prev, unsigned int bucket_index);
void bucket_unlink(THeap* heap, const TBlock* block);
TBlock* bucket_get_tail(THeap* heap, TFree* bucket);
bool bucket_contains_block(const TFree* bucket, const TBlock* block);
void block_set_last(THeap* heap, TBlock* block, unsigned int block_size, unsigned int prev_block_size);
void block_set_free(TBlock* block, unsigned int block_size, TBlock* next_block, unsigned int prev_block_size);
void block_set_anchor(THeap* heap, TBlock* block, unsigned int block_size, unsigned int block_efrag, unsigned int prev_block_size);
void block_set_pool(TBlock* block, unsigned int id);
void block_convert_free_into_inuse(THeap* heap, TBlock* block, unsigned int block_size, unsigned int efrag_status);
void block_split_last_into_inuse_last(THeap* heap, TBlock* block, unsigned int inuse_block_size);
TBlock* block_split_last_into_high_inuse_last(THeap* heap, TBlock* block, unsigned int inuse_block_size);
TBlock* block_split_free_into_inuse_free(THeap* heap, TBlock* block, unsigned int inuse_block_size);
TBlock* block_split_free_into_free_inuse(THeap* heap, TBlock* block, unsigned int inuse_block_size);
TBlock* block_split_high_into_high_inuse(THeap* heap, TBlock* block, unsigned int inuse_block_size);
void block_sort(THeap* heap, TBlock* block, unsigned int block_size);
TBlock* block_search_temp(THeap* heap, unsigned int cooked_size);
void block_consolidate_free(THeap* heap, TBlock* block);
void* block_alloc(THeap* heap, TBlock* block, unsigned int raw_size, unsigned int externalDebugSize);
void outputf(void (*func)(const char*, void*), void* param, const char* format, ...);
bool is_valid_heap(const THeap* heap);
bool is_valid_pool(const TPool* pool);
bool inuse_item_check(const TItem* item, bool check_crc);
void add_item(TPool* pool, TChunk* chunk, TChunk* prev_tail);
void remove_chunk(TPool* pool, TChunk* chunk);
void item_free(TChunk* chunk, TItem* item);
inline bool block_is_inuse(const TBlock* block);
void cache_empty(THeap* heap);
TBlock* block_split_inuse_into_inuse_inuse(const THeap* heap, TBlock* block, unsigned int inuse_block1_size);
TBlock* block_split_inuse_into_free_inuse(THeap* heap, TBlock* block, unsigned int free_block_size);
TBlock* block_find(THeap* heap, unsigned int raw_size);
TBlock* block_find(THeap* heap, unsigned int raw_size, unsigned int offset, unsigned int align);
TBlock* block_find_temp(THeap* heap, unsigned int raw_size);
TBlock* block_find_temp(THeap* heap, unsigned int raw_size, unsigned int offset, unsigned int align);
TBlock* block_resize(THeap* heap, TBlock* block, unsigned int cooked_size);
bool add_chunk(TPool** ppool, unsigned int block_id, unsigned int num_item);
TItem* item_find(TPool* pool);












struct THeapStats
{
	unsigned int m_numPhysicalBytes;
	unsigned int m_numLogBytes;
	unsigned int m_numInuseBlocks;
	unsigned int m_numCachedBlocks;
	unsigned int m_numAnchorBlocks;
	unsigned int m_numSmallFreeBlocks;
	unsigned int m_numLargeFreeBlocks;
	unsigned int m_numUnsortedFreeBlocks;
	unsigned int m_numTempFreeBlocks;
	unsigned int m_numOverheadBytes;
	unsigned int m_numInuseBytes;
	unsigned int m_numCachedBytes;
	unsigned int m_numFreeBytes;
	unsigned int m_maxFreeBlocks;
	unsigned int m_numInternalFragBytes;
	unsigned int m_numExternalFragBytes;
	unsigned int m_numFailedAllocs;
};

































































































































inline bool is_aligned(const void* ptr, unsigned int align);
inline TBlock* ptr_to_block(const void* ptr);
inline unsigned int inuse_block_get_type(const TBlock* block);

inline bool ptr_is_heap_block(const void* ptr) // FUNCTION: SHH360 0x82c45530
{
	ASSERT(is_aligned(ptr, __alignof(size_t)));
	return inuse_block_get_type(ptr_to_block(ptr)) == BLOCK_NORMAL;
}


















inline THeap* inuse_heap(const THeap* heap, unsigned int block_efrag) // FUNCTION: SHH360 0x827ddbb8
{



	return reinterpret_cast<THeap*>(reinterpret_cast<unsigned int>(heap) | BLOCK_INUSE | block_efrag);
}

inline unsigned int inuse_prev_size(unsigned int prev_block_size, unsigned int block_type) // FUNCTION: SHH360 0x827ddbc8
{



	return prev_block_size | block_type;
}

inline unsigned int free_prev_size(unsigned int prev_block_size) // FUNCTION: SHH360 0x827ddbd0
{


	return prev_block_size;
}

inline void update_inuse_prev_size(TBlock* block, unsigned int prev_block_size) // FUNCTION: SHH360 0x827ddbd8
{



	block->m_inuse.m_prevSize = (block->m_inuse.m_prevSize & (BLOCK_TYPE_MASK | BLOCK_TEMP)) | prev_block_size;
}

inline void unknown_block_set_prev_size(TBlock* block, unsigned int prev_block_size) // FUNCTION: SHH360 0x827dec60
{

	if (block_is_inuse(block))
	{
		update_inuse_prev_size(block, prev_block_size);
	}
	else
	{
		block->m_freePrevSize = free_prev_size(prev_block_size);
	}


}

inline unsigned int round_up2(unsigned int value, unsigned int mult) // FUNCTION: SHH360 0x827ddbf0
{

	return (value + mult - 1) & ~(mult - 1);
}

inline void* round_up2(const void* ptr, unsigned int mult) // FUNCTION: SHH360 0x82c43910
{
	return reinterpret_cast<void*>(round_up2(reinterpret_cast<unsigned int>(ptr), mult));

}

inline unsigned int round_down2(unsigned int value, unsigned int mult) // FUNCTION: SHH360 0x827ddc08
{

	return value & ~(mult - 1);
}







inline unsigned int ntz(unsigned int x) // FUNCTION: SHH360 0x827ddc18
{






	unsigned char table[64] =
	{
		32, 0, 1, 12, 2, 6, 255, 13, 3, 255, 7, 255, 255, 255, 255, 14,
		10, 4, 255, 255, 8, 255, 255, 25, 255, 255, 255, 255, 255, 21, 27, 15,
		31, 11, 5, 255, 255, 255, 255, 255, 9, 255, 255, 24, 255, 255, 20, 26,
		30, 255, 255, 255, 255, 23, 255, 19, 29, 255, 22, 18, 28, 17, 16, 255,
	};

	return table[((x & -x) * 0x0450fbafU) >> 26];
}

inline unsigned int raw_to_cooked(unsigned int raw_size) // FUNCTION: SHH360 0x827dde00
{
	return round_up2(raw_size + sizeof(TBlock), MIN_ALIGN);
}

inline bool is_aligned(unsigned int address, unsigned int align) // FUNCTION: SHH360 0x827dde20
{
	return (address & (align - 1)) == 0;
}

inline bool is_aligned(const void* ptr, unsigned int align) // FUNCTION: SHH360 0x82c43928
{
	return is_aligned(reinterpret_cast<unsigned int>(ptr), align);
}


























inline bool is_valid_align(unsigned int align) // FUNCTION: SHH360 0x82c43940
{
	return align && !(align & (align - 1));
}

inline unsigned int sorted_mask_index(unsigned int bucket_index) // FUNCTION: SHH360 0x827dde38
{
	return bucket_index >> 5;

}
inline unsigned int sorted_mask_bit(unsigned int bucket_index) // FUNCTION: SHH360 0x827dde40
{
	return 1U << (bucket_index & 31);

}

inline void* block_to_ptr(const TBlock* block) // FUNCTION: SHH360 0x827dde50
{
	return const_cast<TBlock*>(block + 1);
}

inline TBlock* ptr_to_block(const void* ptr) // FUNCTION: SHH360 0x827dde58
{
	return static_cast<TBlock*>(const_cast<void*>(ptr)) - 1;
}

inline TBlock* block_next(const TBlock* block, unsigned int offset) // FUNCTION: SHH360 0x827dde60
{
	return reinterpret_cast<TBlock*>(reinterpret_cast<unsigned char*>(const_cast<TBlock*>(block)) + offset);

}

inline TBlock* block_prev(const TBlock* block, unsigned int offset) // FUNCTION: SHH360 0x827dde68
{
	return reinterpret_cast<TBlock*>(reinterpret_cast<unsigned char*>(const_cast<TBlock*>(block)) - offset);

}

inline bool block_is_free(const TBlock* block) // FUNCTION: SHH360 0x827dde70
{
	return !(block->m_freePrevSize & BLOCK_INUSE);
}

inline bool block_is_inuse(const TBlock* block) // FUNCTION: SHH360 0x827dde80
{
	return (block->m_freePrevSize & BLOCK_INUSE) != 0;
}

inline bool inuse_block_is_efrag(const TBlock* block) // FUNCTION: SHH360 0x827dde90
{
	return (block->m_freePrevSize & BLOCK_EFRAG) != 0;

}

inline THeap* inuse_block_get_heap(const TBlock* block) // FUNCTION: SHH360 0x82c43968
{
	return reinterpret_cast<THeap*>(block->m_freePrevSize & ~(CHUNK_TAG | BLOCK_INUSE | BLOCK_EFRAG));
}


inline unsigned int inuse_block_get_prev_size(const TBlock* block) // FUNCTION: SHH360 0x827ddea0
{
	return block->m_inuse.m_prevSize & ~(BLOCK_TYPE_MASK | BLOCK_TEMP);

}

inline unsigned int free_block_get_prev_size(const TBlock* block) // FUNCTION: SHH360 0x827ddeb0
{
	return block->m_freePrevSize & ~(CHUNK_TAG | BLOCK_INUSE);

}

inline unsigned int inuse_block_get_type(const TBlock* block) // FUNCTION: SHH360 0x827ddec0
{
	return block->m_inuse.m_prevSize & BLOCK_TYPE_MASK;

}

inline void inuse_block_set_type(TBlock* block, unsigned int block_type) // FUNCTION: SHH360 0x827dded0
{
	block->m_inuse.m_prevSize = (block->m_inuse.m_prevSize & ~BLOCK_TYPE_MASK) | block_type;


}

inline void inuse_block_set_temp(TBlock* block) // FUNCTION: SHH360 0x827ddee8
{
	block->m_inuse.m_prevSize |= BLOCK_TEMP;


}

inline bool inuse_block_is_temp(const TBlock* block) // FUNCTION: SHH360 0x82c43978
{
	return (block->m_inuse.m_prevSize & BLOCK_TEMP) != 0;
}



inline bool inuse_block_check(const TBlock* block, bool check_crc) // FUNCTION: SHH360 0x82c43988
{
	if (is_valid_heap(inuse_block_get_heap(block)) && inuse_block_get_type(block) == BLOCK_NORMAL)
	{
		return true;
	}
	return false;
}

















inline void* item_to_ptr(const TItem* item) // FUNCTION: SHH360 0x82c439e0
{
	return const_cast<TItem*>(item + 1);
}

inline TItem* ptr_to_item(const void* ptr) // FUNCTION: SHH360 0x82c439e8
{
	return static_cast<TItem*>(const_cast<void*>(ptr)) - 1;
}

inline bool item_is_inuse(const TItem* item) // FUNCTION: SHH360 0x82c439f0
{
	return (reinterpret_cast<unsigned int>(item->m_pChunk) & BLOCK_INUSE) != 0;
}

inline bool chunk_contains_pool(const TChunk* chunk, const TPool* pool) // FUNCTION: SHH360 0x82c43a00
{
	return pool == round_up2(chunk + 1, __alignof(TPool));
}












inline TChunk* inuse_chunk(const TChunk* chunk) // FUNCTION: SHH360 0x827ddef8
{
	return reinterpret_cast<TChunk*>(reinterpret_cast<unsigned int>(chunk) | CHUNK_TAG | BLOCK_INUSE);


}

inline TChunk* free_chunk(const TChunk* chunk) // FUNCTION: SHH360 0x827ddf00
{
	return reinterpret_cast<TChunk*>(reinterpret_cast<unsigned int>(chunk) | CHUNK_TAG);


}

inline TChunk* item_get_chunk(const TItem* item) // FUNCTION: SHH360 0x827ddf08
{
	return reinterpret_cast<TChunk*>(reinterpret_cast<unsigned int>(item->m_pChunk) & ~(CHUNK_TAG | BLOCK_INUSE));
}
}
#endif
#endif
