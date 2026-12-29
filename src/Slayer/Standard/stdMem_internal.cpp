#ifdef _XBOX
#include "stdMem_internal.h"
#include <stdio.h>
#include <stdarg.h>

// GLOBAL: SHH360 0x833431c0
unsigned int MIN_ALIGN = 16;

namespace StdMem
{


































unsigned int index_vsmall(unsigned int size) // FUNCTION: SHH360 0x827ddf18
{


	return size >> 3;


}


































unsigned int index_small(unsigned int size) // FUNCTION: SHH360 0x827ddf20
{


	return size >> 3;


}




































































unsigned int index_large(unsigned int size) // STUB: SHH360 0x827ddf28 // The compiler combines the leading-bit shifts in a different order.
{


	if (size >= 0xe00000)
		return 95;

	// Normalize the leading bit, then select one of four subdivisions.
	unsigned int x = size >> 8;
	unsigned int shift = ((x - 256) >> 16) & 8;
	x <<= shift;
	unsigned int n = shift;
	shift = ((x - 4096) >> 16) & 4;
	x <<= shift;
	n += shift;
	shift = ((x - 16384) >> 16) & 2;
	x <<= shift;
	n += shift;
	x >>= 14;
	unsigned int index = 13 - n + (x & ~(x >> 1));
	return ((index + 8) << 2) + ((size >> (index + 6)) & 3);











}



void cache_link_head(THeap* heap, TBlock* block, unsigned int block_size) // STUB: SHH360 0x827ddfa0 // The tagged heap pointer uses a different register.
{



	unsigned int index = index_vsmall(block_size);
	inuse_block_set_type(block, BLOCK_CACHED);
	block->m_pInuseHeap = inuse_heap(heap, 0);
	block->m_inuse.m_pNextVSmall = heap->m_pVSmallCache[index];
	heap->m_pVSmallCache[index] = block;
	++heap->m_cacheCount;




}


TBlock* cache_get_head(THeap* heap, unsigned int block_size) // FUNCTION: SHH360 0x827ddfe0
{
	unsigned int index = index_vsmall(block_size);
	TBlock* block = heap->m_pVSmallCache[index];
	if (block)
	{
		heap->m_pVSmallCache[index] = block->m_inuse.m_pNextVSmall;
		inuse_block_set_type(block, BLOCK_NORMAL);
		--heap->m_cacheCount;
	}

	return block;
}


void cache_unlink(THeap* heap, const TBlock* block) // FUNCTION: SHH360 0x827de020
{



	TBlock** link = &heap->m_pVSmallCache[index_vsmall(block->m_size)];
	while (*link != block)
	{
		link = &(*link)->m_inuse.m_pNextVSmall;
	}

	*link = block->m_inuse.m_pNextVSmall;
	--heap->m_cacheCount;



}


void cache_empty(THeap* heap) // FUNCTION: SHH360 0x827dec90
{
	heap->m_cacheCount = 0;
	for (unsigned int i = 2; i < 11; ++i)
	{
		TBlock* block = heap->m_pVSmallCache[i];
		if (block)
		{
			heap->m_pVSmallCache[i] = 0;
			while (block)
			{
				TBlock* next = block->m_inuse.m_pNextVSmall;
				block_consolidate_free(heap, block);
				block = next;
			}
		}
	}

}


void bucket_unsorted_set(THeap* heap, TBlock* block) // FUNCTION: SHH360 0x827de068
{

	TFree* bucket = &heap->m_unsortedBucket;
	bucket->m_pHeadBlock = block;
	bucket->m_pTailBlock = block;
	block->m_free.m_pNext = bucket;
	block->m_free.m_pPrev = bucket;
	++heap->m_bucketCount;



}


void bucket_link_unsorted_head(THeap* heap, TBlock* block) // FUNCTION: SHH360 0x827de090
{


	TFree* bucket = &heap->m_unsortedBucket;
	bucket->m_pHead->m_pPrevBlock = block;
	block->m_free.m_pNext = bucket->m_pHead;
	block->m_free.m_pPrev = bucket;
	bucket->m_pHeadBlock = block;
	++heap->m_bucketCount;


}


void bucket_link_temp(THeap* heap, TBlock* block, unsigned int block_size) // FUNCTION: SHH360 0x827de0c0
{




	TFree* bucket = &heap->m_tempBucket;
	TFree* next = bucket->m_pHead;
	TFree* prev = bucket;
	if (bucket != next)
	{
		if (block_size < bucket->m_pTailBlock->m_size)
			next = bucket;
		else
			while (block_size < reinterpret_cast<TBlock*>(next)->m_size)
				next = next->m_pNext;
		prev = next->m_pPrev;
	}
	block->m_free.m_pNext = next;
	block->m_free.m_pPrev = prev;
	prev->m_pNextBlock = block;
	next->m_pPrevBlock = block;
	++heap->m_tempCount;









}


void bucket_link_sorted(THeap* heap, TBlock* block, TFree* next, TFree* prev, unsigned int bucket_index) // FUNCTION: SHH360 0x827de128
{







	block->m_free.m_pNext = next;
	block->m_free.m_pPrev = prev;
	prev->m_pNextBlock = block;
	next->m_pPrevBlock = block;
	++heap->m_bucketCount;

	heap->m_sortedMask[sorted_mask_index(bucket_index)] |= sorted_mask_bit(bucket_index);
}


void bucket_unlink(THeap* heap, const TBlock* block) // FUNCTION: SHH360 0x827de170
{


	TFree* prev = block->m_free.m_pPrev;
	TFree* next = block->m_free.m_pNext;

	next->m_pPrev = prev;
	prev->m_pNext = next;

	if (block > heap->m_blocks.m_pHigh)
		--heap->m_tempCount;
	else
		--heap->m_bucketCount;






}


TBlock* bucket_get_tail(THeap* heap, TFree* bucket) // FUNCTION: SHH360 0x827de1b0
{
	TBlock* block = bucket->m_pTailBlock;
	if (&block->m_free != bucket)
	{
		bucket->m_pTail = block->m_free.m_pPrev;
		block->m_free.m_pPrev->m_pNext = bucket;
		--heap->m_bucketCount;
		return block;
	}
	return 0;





}


bool bucket_contains_block(const TFree* bucket, const TBlock* block) // FUNCTION: SHH360 0x827de1e8
{
	for (TFree* p = bucket->m_pTail; p != bucket; p = p->m_pPrev)
	{
		if (p == &block->m_free)
		{
			return true;
		}
	}
	return false;
}


void block_set_last(THeap* heap, TBlock* block, unsigned int block_size, unsigned int prev_block_size) // FUNCTION: SHH360 0x827de218
{









	block->m_size = block_size;
	block->m_freePrevSize = free_prev_size(prev_block_size);
	if (heap->m_blocks.m_pHigh == heap->m_blocks.m_pLast)
		heap->m_blocks.m_pHigh = block;
	heap->m_blocks.m_pLast = block;
}


void block_set_free(TBlock* block, unsigned int block_size, TBlock* next_block, unsigned int prev_block_size) // FUNCTION: SHH360 0x827de240
{






	block->m_size = block_size;
	block->m_freePrevSize = free_prev_size(prev_block_size);
	update_inuse_prev_size(next_block, block_size);
}


void block_set_anchor(THeap* heap, TBlock* block, unsigned int block_size, unsigned int block_efrag, unsigned int prev_block_size) // FUNCTION: SHH360 0x827de260
{







	TBlock** link = &heap->m_pAnchorHead;
	while (*link && block > *link)
		link = &(*link)->m_inuse.m_pNextAnchor;
	block->m_inuse.m_pNextAnchor = *link;
	*link = block;

	block->m_inuse.m_prevSize = inuse_prev_size(prev_block_size, BLOCK_ANCHOR);
	block->m_size = block_size;
	block->m_pInuseHeap = inuse_heap(heap, 0);








}


void block_set_pool(TBlock* block, unsigned int id) // FUNCTION: SHH360 0x827de2b0
{



	block->m_inuse.m_id = id;
	inuse_block_set_type(block, BLOCK_POOL);

}


void block_convert_free_into_inuse(THeap* heap, TBlock* block, unsigned int block_size, unsigned int efrag_status) // FUNCTION: SHH360 0x827de2c8
{




	if (heap->m_blocks.m_pHigh == block)
		heap->m_blocks.m_pHigh = heap->m_blocks.m_pLast;

	block->m_inuse.m_prevSize = inuse_prev_size(free_block_get_prev_size(block), BLOCK_NORMAL);
	block->m_pInuseHeap = inuse_heap(heap, efrag_status);

	update_inuse_prev_size(block_next(block, block_size), block_size);




}


void block_split_last_into_inuse_last(THeap* heap, TBlock* block, unsigned int inuse_block_size) // FUNCTION: SHH360 0x827de310
{






	unsigned int last_size = block->m_size - inuse_block_size;
	block->m_inuse.m_prevSize = inuse_prev_size(free_block_get_prev_size(block), BLOCK_NORMAL);
	block->m_size = inuse_block_size;
	block->m_pInuseHeap = inuse_heap(heap, 0);
	block_set_last(heap, block_next(block, inuse_block_size), last_size, inuse_block_size);
}


TBlock* block_split_last_into_high_inuse_last(THeap* heap, TBlock* block, unsigned int inuse_block_size) // FUNCTION: SHH360 0x827de358
{


	unsigned int block_size = block->m_size;
	unsigned int last_size = sizeof(TBlock);
	unsigned int remaining = block_size - inuse_block_size;
	unsigned int free_size = remaining - last_size;
	TBlock* inuse;
	if (free_size < sizeof(TBlock))
	{
		TBlock* last = block_next(block, inuse_block_size);
		block_set_last(heap, last, remaining, inuse_block_size);
		inuse = block;
		inuse->m_inuse.m_prevSize = inuse_prev_size(free_block_get_prev_size(block), BLOCK_NORMAL);
	}
	else
	{
		TBlock* last = block_next(block, block_size - last_size);
		block_set_last(heap, last, last_size, inuse_block_size);
		block->m_size = free_size;
		inuse = block_next(block, free_size);

		bucket_link_unsorted_head(heap, block);
		heap->m_blocks.m_pHigh = block;
		inuse->m_inuse.m_prevSize = inuse_prev_size(free_size, BLOCK_NORMAL);
	}

	inuse->m_size = inuse_block_size;
	inuse->m_pInuseHeap = inuse_heap(heap, 0);
	return inuse;


}


TBlock* block_split_free_into_inuse_free(THeap* heap, TBlock* block, unsigned int inuse_block_size) // FUNCTION: SHH360 0x827de428
{




	unsigned int free_size = block->m_size - inuse_block_size;
	TBlock* remaining = block_next(block, inuse_block_size);

	block->m_inuse.m_prevSize = inuse_prev_size(free_block_get_prev_size(block), BLOCK_NORMAL);
	block->m_size = inuse_block_size;
	block->m_pInuseHeap = inuse_heap(heap, 0);

	if (heap->m_blocks.m_pHigh == block)
		heap->m_blocks.m_pHigh = remaining;

	block_set_free(remaining, free_size, block_next(remaining, free_size), inuse_block_size);

	return remaining;

}


TBlock* block_split_free_into_free_inuse(THeap* heap, TBlock* block, unsigned int inuse_block_size) // FUNCTION: SHH360 0x827de480
{






	unsigned int free_size = block->m_size - inuse_block_size;
	TBlock* inuse = block_next(block, free_size);
	block->m_size = free_size;
	bucket_link_temp(heap, block, free_size);

	inuse->m_inuse.m_prevSize = inuse_prev_size(free_size, BLOCK_NORMAL);
	inuse->m_size = inuse_block_size;
	inuse->m_pInuseHeap = inuse_heap(heap, 0);
	update_inuse_prev_size(block_next(inuse, inuse_block_size), inuse_block_size);

	return inuse;

}


TBlock* block_split_high_into_high_inuse(THeap* heap, TBlock* block, unsigned int inuse_block_size) // FUNCTION: SHH360 0x827de4e0
{





	unsigned int free_size = block->m_size - inuse_block_size;
	TBlock* inuse = block_next(block, free_size);
	block->m_size = free_size;
	bucket_link_unsorted_head(heap, block);

	inuse->m_inuse.m_prevSize = inuse_prev_size(free_size, BLOCK_NORMAL);
	inuse->m_size = inuse_block_size;
	inuse->m_pInuseHeap = inuse_heap(heap, 0);
	update_inuse_prev_size(block_next(inuse, inuse_block_size), inuse_block_size);

	return inuse;

}


TBlock* block_split_inuse_into_inuse_inuse(const THeap* heap, TBlock* block, unsigned int inuse_block1_size) // FUNCTION: SHH360 0x827dece8
{





	unsigned int size = block->m_size - inuse_block1_size;
	TBlock* next = block_next(block, inuse_block1_size);
	block->m_size = inuse_block1_size;

	next->m_inuse.m_prevSize = inuse_prev_size(inuse_block1_size, BLOCK_NORMAL);
	next->m_size = size;
	next->m_pInuseHeap = inuse_heap(heap, 0);
	unknown_block_set_prev_size(block_next(next, size), size);
	return next;
}


TBlock* block_split_inuse_into_free_inuse(THeap* heap, TBlock* block, unsigned int free_block_size) // FUNCTION: SHH360 0x827ded40
{








	unsigned int size = block->m_size - free_block_size;
	TBlock* next = block_next(block, free_block_size);
	block->m_freePrevSize = free_prev_size(inuse_block_get_prev_size(block));
	block->m_size = free_block_size;
	bucket_link_unsorted_head(heap, block);

	next->m_inuse.m_prevSize = inuse_prev_size(free_block_size, BLOCK_NORMAL);
	next->m_size = size;
	next->m_pInuseHeap = inuse_heap(heap, 0);
	unknown_block_set_prev_size(block_next(next, size), size);
	return next;
}


void block_sort(THeap* heap, TBlock* block, unsigned int block_size) // STUB: SHH360 0x827de548 // The bucket cursor and predecessor use different registers.
{

	unsigned int index;
	TFree* next;
	TFree* prev;
	if (block_size < 256)
	{
		index = index_small(block_size);
		prev = &heap->m_sortedBucket[index];
		next = prev->m_pHead;
	}
	else
	{
		index = index_large(block_size);
		TFree* bucket = &heap->m_sortedBucket[index];
		next = bucket->m_pHead;
		prev = bucket;
		if (bucket != next)
		{
			if (block_size < bucket->m_pTailBlock->m_size)
				next = bucket;
			else
				while (block_size < reinterpret_cast<TBlock*>(next)->m_size)
					next = next->m_pNext;
			prev = next->m_pPrev;
		}
	}

	bucket_link_sorted(heap, block, next, prev, index);




}


TBlock* block_search_temp(THeap* heap, unsigned int cooked_size) // STUB: SHH360 0x827de620 // The temporary block search has different branch and register ordering.
{
	TFree* bucket = &heap->m_tempBucket;
	for (TBlock* block = bucket->m_pTailBlock; &block->m_free != bucket; block = block->m_free.m_pPrevBlock)
	{
		unsigned int size = block->m_size;
		if (size >= cooked_size)
		{
			bucket_unlink(heap, block);
			unsigned int remainder = size - cooked_size;
			if (remainder < sizeof(TBlock))
				block_convert_free_into_inuse(heap, block, size, remainder ? BLOCK_EFRAG : 0);
			else
				block = block_split_free_into_free_inuse(heap, block, cooked_size);

			return block;
		}
	}

	return 0;





}


TBlock* block_find(THeap* heap, unsigned int raw_size) // STUB: SHH360 0x827dedc8 // The cache retry and bucket search still emit four extra instructions.
{
	unsigned int cooked_size = raw_to_cooked(raw_size);
	TBlock* block;
	unsigned int index;
	bool small;
	if (heap->m_bucketCount + heap->m_cacheCount)
	{
		small = cooked_size < 256;
		if (small)
		{
			if (cooked_size <= heap->m_vsmallThreshold && heap->m_cacheCount)
			{
				block = cache_get_head(heap, cooked_size);
				if (block)
					return block;
			}

search_small:
			index = index_small(cooked_size);
			block = bucket_get_tail(heap, &heap->m_sortedBucket[index]);
			if (block)
			{
				block_convert_free_into_inuse(heap, block, cooked_size, 0);
				return block;
			}
		}
		else
		{
			if (heap->m_cacheCount)
				cache_empty(heap);
			index = index_large(cooked_size);
		}

		TFree* unsorted = &heap->m_unsortedBucket;
		while ((block = bucket_get_tail(heap, unsorted)) != 0)
		{
			unsigned int size = block->m_size;

			if (small && block == heap->m_blocks.m_pFrag && block->m_free.m_pPrev == unsorted &&
				size > cooked_size + sizeof(TBlock))
			{
				heap->m_blocks.m_pFrag = block_split_free_into_inuse_free(heap, block, cooked_size);
				bucket_unsorted_set(heap, heap->m_blocks.m_pFrag);
				return block;
			}

			if (size == cooked_size)
			{
				block_convert_free_into_inuse(heap, block, size, 0);
				return block;
			}

			block_sort(heap, block, size);
		}

		if (!small)
		{
			TFree* bucket = &heap->m_sortedBucket[index];
			for (block = bucket->m_pTailBlock; &block->m_free != bucket; block = block->m_free.m_pPrevBlock)
			{
				unsigned int size = block->m_size;
				if (size >= cooked_size)
				{
					bucket_unlink(heap, block);
					unsigned int extra = size - cooked_size;
					if (extra < sizeof(TBlock))
						block_convert_free_into_inuse(heap, block, size, extra ? BLOCK_EFRAG : 0);
					else
					{
						TBlock* remaining = block_split_free_into_inuse_free(heap, block, cooked_size);
						bucket_unsorted_set(heap, remaining);
					}
					return block;
				}
			}
		}

		if (index != 95)
		{
			++index;
			unsigned int mask_index = sorted_mask_index(index);
			TFree* buckets = &heap->m_sortedBucket[round_down2(index, 32)];
			unsigned int mask = heap->m_sortedMask[mask_index] & ~(sorted_mask_bit(index) - 1);

			for (;;)
			{
				while (!mask)
				{
					if (++mask_index == 3)
						break;
					buckets += 32;
					mask = heap->m_sortedMask[mask_index];
				}
				if (!mask)
					break;

				unsigned int bit = ntz(mask);
				block = bucket_get_tail(heap, &buckets[bit]);
				if (block)
				{
					unsigned int size = block->m_size;
					unsigned int extra = size - cooked_size;
					if (extra < sizeof(TBlock))
						block_convert_free_into_inuse(heap, block, size, extra ? BLOCK_EFRAG : 0);
					else
					{
						TBlock* remaining = block_split_free_into_inuse_free(heap, block, cooked_size);
						bucket_unsorted_set(heap, remaining);
						if (small)
							heap->m_blocks.m_pFrag = remaining;
					}
					return block;
				}

				heap->m_sortedMask[mask_index] &= ~sorted_mask_bit(bit);
				mask &= ~sorted_mask_bit(bit);
			}
		}
	}
















































	block = heap->m_blocks.m_pLast;
	if (block->m_size >= cooked_size + sizeof(TBlock))
	{
		block_split_last_into_inuse_last(heap, block, cooked_size);
		return block;
	}

	if (heap->m_cacheCount)
	{
		cache_empty(heap);
		small = true;
		goto search_small;
	}

	if (heap->m_tempCount)
	{
		return block_search_temp(heap, cooked_size);
	}



	return 0;


}


TBlock* block_find(THeap* heap, unsigned int raw_size, unsigned int offset, unsigned int align) // FUNCTION: SHH360 0x827df3a8
{
	if (align >= MIN_ALIGN)
	{
		TBlock* block = block_find(heap, raw_size + align + sizeof(TBlock));
		if (block)
		{
			unsigned int address = reinterpret_cast<unsigned int>(block_to_ptr(block)) + offset;
			if (!is_aligned(address, align))
			{
				unsigned int padding = round_up2(address, align) - address;
				if (padding < sizeof(TBlock))
					padding += align;

				block = block_split_inuse_into_free_inuse(heap, block, padding);
			}

			unsigned int cooked_size = raw_to_cooked(raw_size);
			unsigned int extra = block->m_size - cooked_size;
			if (extra >= sizeof(TBlock))
			{
				TBlock* tail = block_split_inuse_into_inuse_inuse(heap, block, cooked_size);
				block_consolidate_free(heap, tail);
			}
			else if (extra)
			{
				block->m_pInuseHeap = inuse_heap(heap, BLOCK_EFRAG);
			}
		}
		return block;
	}

	return block_find(heap, raw_size);


















}


TBlock* block_find_temp(THeap* heap, unsigned int raw_size) // STUB: SHH360 0x827df4a8 // Temporary allocation emits two extra instructions.
{
	unsigned int cooked_size = raw_to_cooked(raw_size);
	TBlock* block = 0;

	if (heap->m_tempCount)
		block = block_search_temp(heap, cooked_size);

	if (!block)
	{
		TBlock* high = heap->m_blocks.m_pHigh;
		unsigned int size = high->m_size;
		if (high == heap->m_blocks.m_pLast)
		{
			if (size >= cooked_size + sizeof(TBlock))
				block = block_split_last_into_high_inuse_last(heap, high, cooked_size);
		}
		else if (size >= cooked_size)
		{
			bucket_unlink(heap, high);
			unsigned int extra = size - cooked_size;
			if (extra < sizeof(TBlock))
			{
				block_convert_free_into_inuse(heap, high, size, extra ? BLOCK_EFRAG : 0);
				block = high;
			}
			else
				block = block_split_high_into_high_inuse(heap, high, cooked_size);
		}

		if (!block)
			block = block_find(heap, raw_size);
	}

	if (block)
		inuse_block_set_temp(block);

	return block;










}


TBlock* block_find_temp(THeap* heap, unsigned int raw_size, unsigned int offset, unsigned int align) // FUNCTION: SHH360 0x827df660
{
	if (align > MIN_ALIGN)
	{
		TBlock* block = block_find_temp(heap, raw_size + align + sizeof(TBlock));
		if (block)
		{
			unsigned int address = reinterpret_cast<unsigned int>(block_to_ptr(block)) + offset;
			if (!is_aligned(address, align))
			{
				unsigned int padding = round_up2(address, align) - address;
				if (padding < sizeof(TBlock))
					padding += align;

				TBlock* first = block;
				block = block_split_inuse_into_inuse_inuse(heap, first, padding);
				inuse_block_set_temp(block);
				block_consolidate_free(heap, first);
			}

			unsigned int cooked_size = raw_to_cooked(raw_size);
			unsigned int extra = block->m_size - cooked_size;
			if (extra >= sizeof(TBlock))
			{
				TBlock* tail = block_split_inuse_into_inuse_inuse(heap, block, cooked_size);
				block_consolidate_free(heap, tail);
			}
			else if (extra)
			{
				block->m_pInuseHeap = inuse_heap(heap, BLOCK_EFRAG);
			}
		}
		return block;
	}

	return block_find_temp(heap, raw_size);












}


TBlock* block_resize(THeap* heap, TBlock* block, unsigned int cooked_size) // FUNCTION: SHH360 0x827df778
{
	unsigned int size = block->m_size;
	if (size >= cooked_size)
	{
		if (size - cooked_size >= sizeof(TBlock))
		{
			TBlock* tail = block_split_inuse_into_inuse_inuse(heap, block, cooked_size);
			block_consolidate_free(heap, tail);
		}
	}
	else
	{
		TBlock* next = block_next(block, size);
		size += next->m_size;
		unsigned int extra = size - cooked_size;

		if (next == heap->m_blocks.m_pLast)
		{
			if (extra < sizeof(TBlock))
				return 0;

			block->m_size = cooked_size;
			block_set_last(heap, block_next(block, cooked_size), extra, cooked_size);
		}
		else
		{
			if (size < cooked_size)
				return 0;

			if (block_is_free(next))
				bucket_unlink(heap, next);
			else if (inuse_block_get_type(next) == BLOCK_CACHED)
				cache_unlink(heap, next);
			else
				return 0;

			if (extra < sizeof(TBlock))
			{
				block->m_size = size;
				if (next == heap->m_blocks.m_pHigh)
					heap->m_blocks.m_pHigh = heap->m_blocks.m_pLast;

				unknown_block_set_prev_size(block_next(block, size), size);
			}
			else
			{
				TBlock* tail = block_next(block, cooked_size);
				block->m_size = cooked_size;
				tail->m_inuse.m_prevSize = inuse_prev_size(cooked_size, BLOCK_NORMAL);
				tail->m_size = extra;
				if (next == heap->m_blocks.m_pHigh)
					heap->m_blocks.m_pHigh = tail;
				block_consolidate_free(heap, tail);
			}
		}
	}

	block->m_pInuseHeap = inuse_heap(heap, block->m_size != cooked_size ? BLOCK_EFRAG : 0);
	return block;

























}


void block_consolidate_free(THeap* heap, TBlock* block) // STUB: SHH360 0x827de788 // Adjacent free block consolidation emits two extra instructions.
{
	unsigned int size = block->m_size;
	unsigned int prev_size = inuse_block_get_prev_size(block);
	TBlock* next = block_next(block, size);

	if (block != heap->m_blocks.m_pFirst)
	{
		TBlock* prev = block_prev(block, prev_size);
		if (block_is_free(prev))
		{
			size += prev_size;
			if (heap->m_pIter == block)
				heap->m_pIter = prev;

			prev_size = free_block_get_prev_size(prev);
			bucket_unlink(heap, prev);
			block = prev;
		}
		else if (inuse_block_is_efrag(prev))
		{
			prev->m_size -= MIN_ALIGN;
			prev_size -= MIN_ALIGN;
			size += MIN_ALIGN;
			prev->m_pInuseHeap = inuse_heap(heap, 0);
			block = block_next(prev, prev_size);
		}
	}

	if (next == heap->m_blocks.m_pLast)
	{
		block_set_last(heap, block, size + next->m_size, prev_size);
		return;
	}

	if (block_is_free(next))
	{
		size += next->m_size;
		bucket_unlink(heap, next);
		if (next == heap->m_blocks.m_pHigh)
			heap->m_blocks.m_pHigh = block;
		next = block_next(block, size);
	}

	block_set_free(block, size, next, prev_size);

	if (block > heap->m_blocks.m_pHigh)
		bucket_link_temp(heap, block, size);
	else
		bucket_link_unsorted_head(heap, block);






















}






void* block_alloc(THeap* heap, TBlock* block, unsigned int raw_size, unsigned int externalDebugSize) // FUNCTION: SHH360 0x827de940
{




	if (block)
	{
		block->m_inuse.m_id = heap->m_blockCounter;
		++heap->m_blockCounter;
		return block_to_ptr(block);
	}

	++heap->m_numFailedAllocs;
	return 0;











}


void outputf(void (*func)(const char*, void*), void* param, const char* format, ...) // FUNCTION: SHH360 0x827de980
{
	char buffer[133];
	va_list args;

	va_start(args, format);
	vsprintf(buffer, format, args);
	func(buffer, param);
	va_end(args);

}



bool is_valid_heap(const THeap* heap) // FUNCTION: SHH360 0x827dea08
{
	for (THeap* p = THeap::s_HeapHead; p; p = p->m_pNext)
	{
		if (heap == p)
		{
			return true;
		}
	}
	return false;
}


bool is_valid_pool(const TPool* pool) // FUNCTION: SHH360 0x827dea40
{
	for (TPool* p = TPool::s_PoolHead; p; p = p->m_pSystemNext)
	{
		if (pool == p)
		{
			return true;
		}
	}
	return false;
}



bool inuse_item_check(const TItem* item, bool check_crc) // FUNCTION: SHH360 0x827dea78
{

	TPool* pool = item_get_chunk(item)->m_pPool;
	return is_valid_pool(pool) != false;























}


void add_item(TPool* pool, TChunk* chunk, TChunk* prev_tail) // FUNCTION: SHH360 0x827dead8
{

	TItem* item = static_cast<TItem*>(chunk->m_pBase);
	unsigned int count = chunk->m_numItem - 1;

	chunk->m_numInuse = 0;
	unsigned int size = pool->m_itemSize;
	chunk->m_pItemHead = item;
	while (count--)
	{
		item->m_pChunk = free_chunk(chunk);
		item->m_pFreeNext = reinterpret_cast<TItem*>(reinterpret_cast<unsigned char*>(item) + size);
		item = item->m_pFreeNext;
	}

	chunk->m_pItemTail = item;
	if (prev_tail)
	{
		TItem* tail = prev_tail->m_pItemTail;
		item->m_pFreeNext = tail->m_pFreeNext;
		tail->m_pFreeNext = chunk->m_pItemHead;
	}
	else
	{
		item->m_pFreeNext = pool->m_pItemHead;
		pool->m_pItemHead = chunk->m_pItemHead;
	}
	item->m_pChunk = free_chunk(chunk);





}


void remove_chunk(TPool* pool, TChunk* chunk) // FUNCTION: SHH360 0x827deb60
{
	if (chunk == pool->m_pIter)
	{
		pool->m_pIter = chunk->m_pNext;
	}

	TChunk* next = chunk->m_pNext;
	TChunk* prev;
	if (chunk == pool->m_pChunkHead)
	{
		prev = 0;
		pool->m_pChunkHead = next;
	}
	else
	{
		prev = chunk->m_pPrev;
		prev->m_pNext = next;
	}
	if (next)
		next->m_pPrev = prev;
	else
		pool->m_pChunkTail = prev;

	block_consolidate_free(pool->m_pHeap, ptr_to_block(chunk->m_pBase));


}



bool add_chunk(TPool** ppool, unsigned int block_id, unsigned int num_item) // STUB: SHH360 0x827df998 // The first chunk allocation paths use different register assignments.
{
	TPool* pool = *ppool;
	bool first = block_id == 0;
	if (!num_item && !first)
		return false;

	unsigned int chunk_size = round_up2(pool->m_itemSize * (num_item - 1) + pool->m_itemLogSize + sizeof(TItem), 4);
	unsigned int pool_offset = 0;
	unsigned int size, align, offset;
	if (first)
	{
		if (!num_item)
		{
			size = sizeof(TPool);
			align = 4;
			offset = 0;
		}
		else
		{
			pool_offset = round_up2(chunk_size + sizeof(TChunk), 4);
			size = pool_offset + sizeof(TPool);
			align = pool->m_itemAlign;
			offset = sizeof(TItem);
		}
	}
	else
	{
		size = chunk_size + sizeof(TChunk);
		align = pool->m_itemAlign;
		offset = sizeof(TItem);
	}

	TBlock* block = block_find(pool->m_pHeap, size, offset, align);
	if (!block)
		return false;

	block_set_pool(block, block_id);
	unsigned char* base = static_cast<unsigned char*>(block_to_ptr(block));
	if (first)
	{
		TPool* source = pool;
		pool = reinterpret_cast<TPool*>(base + pool_offset);
		*pool = *source;
		*ppool = pool;
	}

	if (num_item)
	{
		TChunk* chunk = reinterpret_cast<TChunk*>(base + chunk_size);
		chunk->m_pPool = pool;
		chunk->m_pBase = base;
		chunk->m_numItem = num_item;
		chunk->m_pNext = 0;
		chunk->m_pPrev = pool->m_pChunkTail;
		if (pool->m_pChunkTail)
			pool->m_pChunkTail->m_pNext = chunk;
		else
			pool->m_pChunkHead = chunk;
		pool->m_pChunkTail = chunk;

		TChunk* prev = chunk->m_pPrev;
		while (prev && !prev->m_pItemTail)
			prev = prev->m_pPrev;
		add_item(pool, chunk, prev);
	}

	return true;





















}


TItem* item_find(TPool* pool) // FUNCTION: SHH360 0x827dfb00
{
	if (!pool->m_pItemHead && !add_chunk(&pool, 1, pool->m_numDynamic))
		return 0;
	TItem* item = pool->m_pItemHead;
	TItem* next = item->m_pFreeNext;
	pool->m_pItemHead = next;
	TChunk* chunk = item_get_chunk(item);
	++chunk->m_numInuse;
	++pool->m_numInuse;
	if (pool->m_numInuse > pool->m_maxInuse)
		pool->m_maxInuse = pool->m_numInuse;

	item->m_pChunk = inuse_chunk(chunk);
	if (chunk->m_pItemHead == chunk->m_pItemTail)
	{
		chunk->m_pItemTail = chunk->m_pItemHead = 0;

	}
	else
		chunk->m_pItemHead = next;

	return item;









}


void item_free(TChunk* chunk, TItem* item) // FUNCTION: SHH360 0x827debc0
{

	TPool* pool = chunk->m_pPool;
	--chunk->m_numInuse;
	--pool->m_numInuse;

	if (!chunk->m_pItemTail)
	{
		chunk->m_pItemTail = chunk->m_pItemHead = item;
		for (TChunk* prev = chunk->m_pPrev; prev; prev = prev->m_pPrev)
		{
			if (prev->m_pItemTail)
			{
				// The predecessor insertion returns before the chunk tag is reset.
				TItem* tail = prev->m_pItemTail;
				item->m_pFreeNext = tail->m_pFreeNext;
				tail->m_pFreeNext = item;
				return;
			}
		}
		item->m_pFreeNext = pool->m_pItemHead;
		pool->m_pItemHead = item;
	}
	else
	{
		TItem* tail = chunk->m_pItemTail;
		item->m_pFreeNext = tail->m_pFreeNext;
		tail->m_pFreeNext = item;
		chunk->m_pItemTail = item;
	}
	item->m_pChunk = free_chunk(chunk);











}
}
#endif
