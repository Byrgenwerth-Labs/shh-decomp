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




































































unsigned int index_large(unsigned int size) // FUNCTION: SHH360 0x827ddf28
{

	if (size >= 0xe00000)
	{
		return 95;
	}
	else
	{
		unsigned int bit_pos;
		unsigned int bucket_index;
		unsigned int n;
		unsigned int x = size >> 8;




		// Normalize the leading bit, then select one of four subdivisions.
		n = ((x - 256) >> 16) & 8;
		x <<= n;
		bit_pos = ((x - 4096) >> 16) & 4;
		n += bit_pos;
		x <<= bit_pos;
		bit_pos = ((x - 16384) >> 16) & 2;
		n += bit_pos;
		x = (x << bit_pos) >> 14;
		bit_pos = 13 - n + (x & ~(x >> 1));

		bucket_index = (bit_pos << 2) + 32 + ((size >> (bit_pos + 6)) & 3);

		return bucket_index;
	}
}



void cache_link_head(THeap* heap, TBlock* block, unsigned int block_size) // FUNCTION: SHH360 0x827ddfa0
{
	inuse_block_set_type(block, BLOCK_CACHED);

	block->m_pInuseHeap = inuse_heap(heap, 0);
	unsigned int bucket_index = index_vsmall(block_size);
	TBlock** vsmall_bucket = &heap->m_pVSmallCache[bucket_index];
	block->m_inuse.m_pNextVSmall = *vsmall_bucket;





	*vsmall_bucket = block;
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




	TFree* prev = &heap->m_tempBucket;
	TFree* next = prev->m_pHead;
	if (prev != next)
	{
		if (block_size < prev->m_pTailBlock->m_size)
		{
			next = prev;
		}
		else
		{

			while (block_size < reinterpret_cast<TBlock*>(next)->m_size)
			{
				next = next->m_pNext;
			}
		}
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
	unsigned int mask_index = sorted_mask_index(bucket_index);
	unsigned int mask_bit = sorted_mask_bit(bucket_index);

	heap->m_sortedMask[mask_index] |= mask_bit;
}


void bucket_unlink(THeap* heap, const TBlock* block) // FUNCTION: SHH360 0x827de170
{

	TBlock* next_block = block->m_free.m_pNextBlock;
	TBlock* prev_block = block->m_free.m_pPrevBlock;

	next_block->m_free.m_pPrevBlock = prev_block;
	prev_block->m_free.m_pNextBlock = next_block;


	if (block > heap->m_blocks.m_pHigh)
	{

		--heap->m_tempCount;
	}
	else
	{

		--heap->m_bucketCount;
	}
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





	TBlock* free_block = block;
	unsigned int free_block_size = free_block->m_size - inuse_block_size;
	TBlock* inuse_block = block_next(free_block, free_block_size);
	free_block->m_size = free_block_size;
	bucket_link_temp(heap, free_block, free_block_size);
	inuse_block->m_inuse.m_prevSize = inuse_prev_size(free_block_size, BLOCK_NORMAL);
	inuse_block->m_size = inuse_block_size;
	inuse_block->m_pInuseHeap = inuse_heap(heap, 0);
	TBlock* next_block = block_next(inuse_block, inuse_block_size);

	update_inuse_prev_size(next_block, inuse_block_size);

	return inuse_block;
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


void block_sort(THeap* heap, TBlock* block, unsigned int block_size) // FUNCTION: SHH360 0x827de548
{
	unsigned int bucket_index;
	TFree* next;
	TFree* prev;
	if (block_size < 256)
	{
		bucket_index = index_small(block_size);
		prev = &heap->m_sortedBucket[bucket_index];
		next = prev->m_pHead;
	}
	else
	{
		bucket_index = index_large(block_size);
		prev = &heap->m_sortedBucket[bucket_index];
		next = prev->m_pHead;
		if (prev != next)
		{
			if (block_size < prev->m_pTailBlock->m_size)
			{
				next = prev;
			}
			else
			{

				while (block_size < reinterpret_cast<TBlock*>(next)->m_size)
				{
					next = next->m_pNext;
				}
			}
			prev = next->m_pPrev;
		}
	}
	bucket_link_sorted(heap, block, next, prev, bucket_index);
}


TBlock* block_search_temp(THeap* heap, unsigned int cooked_size) // FUNCTION: SHH360 0x827de620
{
	TFree* temp_bucket = &heap->m_tempBucket;
	for (TBlock* temp_block = temp_bucket->m_pTailBlock; &temp_block->m_free != temp_bucket; temp_block = temp_block->m_free.m_pPrevBlock)
	{
		unsigned int temp_block_size = temp_block->m_size;
		if (temp_block_size >= cooked_size)
		{
			unsigned int free_block_size = temp_block_size - cooked_size;
			bucket_unlink(heap, temp_block);
			if (free_block_size < sizeof(TBlock))
			{

				unsigned int efrag_status = (free_block_size != 0) * BLOCK_EFRAG;
				block_convert_free_into_inuse(heap, temp_block, temp_block_size, efrag_status);
			}
			else
			{

				temp_block = block_split_free_into_free_inuse(heap, temp_block, cooked_size);
			}
			return temp_block;
		}
	}
	return 0;
}


TBlock* block_find(THeap* heap, unsigned int raw_size) // FUNCTION: SHH360 0x827dedc8
{

	unsigned int cooked_size = raw_to_cooked(raw_size);
	bool is_small_request;
	if (heap->m_bucketCount + heap->m_cacheCount)
	{
		unsigned int bucket_index;
		is_small_request = cooked_size < 256;
		if (is_small_request)
		{
			if (cooked_size <= heap->m_vsmallThreshold && heap->m_cacheCount)
			{

				TBlock* vsmall_block = cache_get_head(heap, cooked_size);
				if (vsmall_block)
				{

					return vsmall_block;
				}
			}

retry_small_request:
			bucket_index = index_small(cooked_size);
			TFree* small_bucket = &heap->m_sortedBucket[bucket_index];
			TBlock* small_block = bucket_get_tail(heap, small_bucket);
			if (small_block)
			{
				block_convert_free_into_inuse(heap, small_block, cooked_size, 0);

				return small_block;
			}

		}
		else
		{
			if (heap->m_cacheCount)
			{
				cache_empty(heap);
			}
			bucket_index = index_large(cooked_size);
		}


		TBlock* unsorted_block;
		while ((unsorted_block = bucket_get_tail(heap, &heap->m_unsortedBucket)) != 0)
		{
			unsigned int unsorted_block_size = unsorted_block->m_size;
			if (is_small_request && unsorted_block == heap->m_blocks.m_pFrag &&
				unsorted_block->m_free.m_pPrev == &heap->m_unsortedBucket &&
				unsorted_block_size > cooked_size + sizeof(TBlock))
			{
				// Split the last remainder while it is alone in the unsorted bucket.

				TBlock* free_block = block_split_free_into_inuse_free(heap, unsorted_block, cooked_size);
				heap->m_blocks.m_pFrag = free_block;
				bucket_unsorted_set(heap, free_block);
				return unsorted_block;
			}

			if (unsorted_block_size == cooked_size)
			{

				block_convert_free_into_inuse(heap, unsorted_block, unsorted_block_size, 0);
				return unsorted_block;
			}
			else
			{

				block_sort(heap, unsorted_block, unsorted_block_size);
			}
		}

		if (!is_small_request)
		{



			TFree* large_bucket = &heap->m_sortedBucket[bucket_index];
			for (TBlock* large_block = large_bucket->m_pTailBlock; &large_block->m_free != large_bucket; large_block = large_block->m_free.m_pPrevBlock)
			{
				unsigned int large_block_size = large_block->m_size;
				if (large_block_size >= cooked_size)
				{
					unsigned int free_block_size = large_block_size - cooked_size;
					bucket_unlink(heap, large_block);
					if (free_block_size < sizeof(TBlock))
					{

						unsigned int efrag_status = (free_block_size != 0) * BLOCK_EFRAG;
						block_convert_free_into_inuse(heap, large_block, large_block_size, efrag_status);
					}
					else
					{

						TBlock* free_block = block_split_free_into_inuse_free(heap, large_block, cooked_size);
						bucket_unsorted_set(heap, free_block);
					}
					return large_block;
				}
			}
		}

		if (bucket_index != 95)
		{
			// Search the nonempty buckets above the requested size.

			++bucket_index;
			unsigned int mask_index = sorted_mask_index(bucket_index);
			unsigned int* mask_ptr = &heap->m_sortedMask[mask_index];

			unsigned int mask = *mask_ptr & ~(sorted_mask_bit(bucket_index) - 1);
			TFree* bucket_base = &heap->m_sortedBucket[round_down2(bucket_index, 32)];
			for (;;)
			{
				while (!mask)
				{
					++mask_index;
					if (mask_index == 3)
					{
						break;
					}
					++mask_ptr;
					mask = *mask_ptr;
					bucket_base += 32;
				}
				if (!mask)
				{

					break;
				}
				else
				{
					unsigned int base_offset = ntz(mask);
					TBlock* block = bucket_get_tail(heap, &bucket_base[base_offset]);
					if (block)
					{
						unsigned int block_size = block->m_size;
						unsigned int free_block_size = block_size - cooked_size;
						if (free_block_size < sizeof(TBlock))
						{

							unsigned int efrag_status = (free_block_size != 0) * BLOCK_EFRAG;
							block_convert_free_into_inuse(heap, block, block_size, efrag_status);
						}
						else
						{

							TBlock* free_block = block_split_free_into_inuse_free(heap, block, cooked_size);
							bucket_unsorted_set(heap, free_block);
							if (is_small_request)
							{
								heap->m_blocks.m_pFrag = free_block;
							}
						}
						return block;
					}
					else
					{

						unsigned int clear_mask = ~(1U << base_offset);
						*mask_ptr &= clear_mask;
						mask &= clear_mask;
					}
				}
			}
		}
	}
	TBlock* last_block = heap->m_blocks.m_pLast;
	if (last_block->m_size >= cooked_size + sizeof(TBlock))
	{

		block_split_last_into_inuse_last(heap, last_block, cooked_size);
		return last_block;
	}
	else if (heap->m_cacheCount)
	{

		cache_empty(heap);
		is_small_request = true;
		goto retry_small_request;
	}
	else if (heap->m_tempCount)
	{

		return block_search_temp(heap, cooked_size);
	}
	else
	{

		return 0;
	}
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


TBlock* block_find_temp(THeap* heap, unsigned int raw_size) // FUNCTION: SHH360 0x827df4a8
{
	unsigned int cooked_size = raw_to_cooked(raw_size);
	if (heap->m_tempCount)
	{
		TBlock* temp_block = block_search_temp(heap, cooked_size);
		if (temp_block)
		{
			inuse_block_set_temp(temp_block);
			return temp_block;
		}
	}
	TBlock* high_block = heap->m_blocks.m_pHigh;

	unsigned int high_block_size = high_block->m_size;
	if (high_block == heap->m_blocks.m_pLast)
	{

		if (high_block_size >= cooked_size + sizeof(TBlock))
		{
			TBlock* block = block_split_last_into_high_inuse_last(heap, high_block, cooked_size);
			inuse_block_set_temp(block);
			return block;
		}
	}
	else if (high_block_size >= cooked_size)
	{
		unsigned int free_block_size = high_block_size - cooked_size;
		bucket_unlink(heap, high_block);
		if (free_block_size < sizeof(TBlock))
		{
			unsigned int efrag_status = (free_block_size != 0) * BLOCK_EFRAG;
			block_convert_free_into_inuse(heap, high_block, high_block_size, efrag_status);
		}
		else
		{
			high_block = block_split_high_into_high_inuse(heap, high_block, cooked_size);
		}
		inuse_block_set_temp(high_block);
		return high_block;
	}

	TBlock* block = block_find(heap, raw_size);
	if (block)
	{
		inuse_block_set_temp(block);
	}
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


void block_consolidate_free(THeap* heap, TBlock* block) // FUNCTION: SHH360 0x827de788
{
	unsigned int block_size = block->m_size;
	TBlock* next_block = block_next(block, block_size);
	unsigned int prev_block_size = inuse_block_get_prev_size(block);


	if (block != heap->m_blocks.m_pFirst)
	{
		TBlock* prev_block = block_prev(block, prev_block_size);
		if (block_is_free(prev_block))
		{



			block_size += prev_block_size;
			if (block == heap->m_pIter)
			{
				heap->m_pIter = prev_block;
			}
			prev_block_size = free_block_get_prev_size(prev_block);
			bucket_unlink(heap, prev_block);
			block = prev_block;
		}
		else if (inuse_block_is_efrag(prev_block))
		{
			// Return the extra alignment fragment to the free block.



			unsigned int efrag_size = MIN_ALIGN;

			prev_block->m_size -= efrag_size;

			prev_block->m_pInuseHeap = inuse_heap(heap, 0);



			prev_block_size -= efrag_size;
			block_size += efrag_size;
			block = block_next(prev_block, prev_block_size);
		}
	}
	unsigned int next_block_size = next_block->m_size;
	if (next_block == heap->m_blocks.m_pLast)
	{


		block_set_last(heap, block, block_size + next_block_size, prev_block_size);

		return;
	}
	if (block_is_free(next_block))
	{


		block_size += next_block_size;
		bucket_unlink(heap, next_block);
		if (next_block == heap->m_blocks.m_pHigh)
		{
			heap->m_blocks.m_pHigh = block;
		}

		next_block = block_next(block, block_size);
	}
	block_set_free(block, block_size, next_block, prev_block_size);
	if (block > heap->m_blocks.m_pHigh)
	{
		bucket_link_temp(heap, block, block_size);
	}
	else
	{
		bucket_link_unsorted_head(heap, block);
	}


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



bool add_chunk(TPool** ppool, unsigned int block_id, unsigned int num_item) // FUNCTION: SHH360 0x827df998
{
	TPool* pool = *ppool;
	bool is_prealloc = block_id == 0;
	if (num_item || is_prealloc)
	{

		unsigned int item_size = (num_item - 1) * pool->m_itemSize + (pool->m_itemLogSize + sizeof(TItem));
		unsigned int chunk_offset = round_up2(item_size, 4);
		unsigned int pool_offset = 0;
		unsigned int mem_align_offset, mem_align, mem_size;
		if (is_prealloc)
		{
			if (!num_item)
			{

				mem_align_offset = 0;
				mem_align = 4;
				mem_size = sizeof(TPool);
			}
			else
			{

				pool_offset = round_up2(chunk_offset + sizeof(TChunk), 4);
				mem_align_offset = sizeof(TItem);
				mem_align = pool->m_itemAlign;
				mem_size = pool_offset + sizeof(TPool);
			}
		}
		else
		{

			mem_align_offset = sizeof(TItem);
			mem_align = pool->m_itemAlign;
			mem_size = chunk_offset + sizeof(TChunk);
		}
		TBlock* block = block_find(pool->m_pHeap, mem_size, mem_align_offset, mem_align);
		if (block)
		{
			// The initial allocation holds the pool after the first chunk.




			block_set_pool(block, block_id);
			void* ptr = block_to_ptr(block);
			if (is_prealloc)
			{

				TPool* tmp_pool = pool;
				pool = reinterpret_cast<TPool*>(static_cast<unsigned char*>(ptr) + pool_offset);
				*pool = *tmp_pool;
				*ppool = pool;
			}
			if (num_item)
			{

				TChunk* chunk = reinterpret_cast<TChunk*>(static_cast<unsigned char*>(ptr) + chunk_offset);
				chunk->m_pPool = pool;
				chunk->m_pBase = ptr;
				chunk->m_numItem = num_item;

				chunk->m_pNext = 0;
				chunk->m_pPrev = pool->m_pChunkTail;
				if (pool->m_pChunkTail)
				{
					pool->m_pChunkTail->m_pNext = chunk;
				}
				else
				{
					pool->m_pChunkHead = chunk;
				}
				pool->m_pChunkTail = chunk;
				TChunk* prev_tail = chunk->m_pPrev;
				while (prev_tail)
				{
					if (prev_tail->m_pItemTail)
					{
						break;
					}
					prev_tail = prev_tail->m_pPrev;
				}

				add_item(pool, chunk, prev_tail);
			}
			return true;
		}
	}
	return false;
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
