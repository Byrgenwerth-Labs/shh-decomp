// StdFileReadBuffer.cpp -- free list for asynchronous read buffers.
#include "StdFileReadBuffer.h"
#include "StdAssert.h"
#include <stdio.h>


















// GLOBAL: SHH 0x11b7e860
TDiscAccessBufferBlock TDiscAccessBufferPool::m_pool[BUFFER_NUM_BLOCKS];














TDiscAccessBufferBlock::TDiscAccessBufferBlock() // FUNCTION: SHH 0x10c9e870 // FUNCTION: SHH360 0x827d72e8
	: m_pNextFree(0), m_id(-1)
{
}





void TDiscAccessBufferBlock::Reserve(unsigned int id) // FUNCTION: SHH 0x10c9e8a0 // FUNCTION: SHH360 0x827d7300
{
	m_id = id;
}





void TDiscAccessBufferBlock::Release() // FUNCTION: SHH 0x10c9e8c0 // FUNCTION: SHH360 0x827d7308
{
	m_id = -1;
}






TDiscAccessBufferPool::TDiscAccessBufferPool() // FUNCTION: SHH 0x10c9e8e0 // STUB: SHH360 0x827d7318
{
	m_pFreeList = m_pool;
	TDiscAccessBufferBlock* block = m_pool;
	for (int blockIdx = 0; blockIdx < BUFFER_NUM_BLOCKS; ++blockIdx, ++block)
	{
		block->m_pNextFree = m_pool + 1 + blockIdx;
	}

	m_pLastFree = &m_pool[BUFFER_NUM_BLOCKS - 1];
	m_pLastFree->m_pNextFree = 0;
	m_blockIdCounter = 0;
}






unsigned char* TDiscAccessBufferPool::RequestBlock(int& id) // FUNCTION: SHH 0x10c9e960 // STUB: SHH360 0x827d7378
{

	ASSERTMSG(m_pFreeList!=NULL, "Hit free block limit, increase BUFFER_POOL_SIZE!");
	if (m_pFreeList == 0)
	{
		printf("Out of async file buffers!\n");
	}
	TDiscAccessBufferBlock* block = m_pFreeList;
	m_pFreeList = m_pFreeList->m_pNextFree;
	block->Reserve(m_blockIdCounter++);
	id = block->m_id;
	return block->m_data;
}




void TDiscAccessBufferPool::ReleaseBlock(int id) // FUNCTION: SHH 0x10c9ea60 // STUB: SHH360 0x827d7410
{
	if (id == -1)
	{
		return;
	}

	int blockIdx;
	TDiscAccessBufferBlock* pTargetBlock = m_pool;
	for (blockIdx = 0; blockIdx < BUFFER_NUM_BLOCKS; ++blockIdx, ++pTargetBlock)
	{
		if (pTargetBlock->m_id == id)
		{
			break;
		}
	}







	ASSERTMSG(blockIdx!=BUFFER_NUM_BLOCKS, "Block not found in TDiscAccessBufferPool::ReleaseBlock()!");
	pTargetBlock->Release();
	pTargetBlock->m_pNextFree = 0;
	m_pLastFree->m_pNextFree = pTargetBlock;
	m_pLastFree = pTargetBlock;
	if (!m_pFreeList)
	{
		m_pFreeList = m_pLastFree;
		m_pFreeList->m_pNextFree = 0;
	}
}
