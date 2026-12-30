#ifndef STDMEM_SMALLHEAP_H
#define STDMEM_SMALLHEAP_H

#ifdef _XBOX
namespace StdMem
{
struct TSmallHeap
{
private:
	unsigned int m_blockSize;
	unsigned int m_totalBlocks;
	unsigned int m_allocBlocks;
	unsigned int m_peakAllocBlocks;
	unsigned char* m_pHeap;
	unsigned int m_heapTop;
	unsigned int m_heapBottom;
	int m_nextFreeListIndex;
	int* m_nextFreeListPtr;

public:
	TSmallHeap() // FUNCTION: SHH360 0x82c43830
	{
		m_totalBlocks = 0;
		m_pHeap = 0;
		m_nextFreeListPtr = 0;
		m_heapBottom = 0;
		m_heapTop = 0;
	}

	void Reset() // FUNCTION: SHH360 0x82c43850
	{
		m_allocBlocks = 0;
		m_nextFreeListIndex = 0;
		for (unsigned int i = 0; i < m_totalBlocks; ++i)
		{
			if (i < m_totalBlocks - 1)
				m_nextFreeListPtr[i] = i + 1;
			else
				m_nextFreeListPtr[i] = -1;
		}
	}
};

struct TSmallHeapManager // FUNCTION: SHH360 0x82c45590
{
	TSmallHeap m_smallHeaps[4];
	unsigned int m_heapTop;
	unsigned int m_heapBottom;
	unsigned int m_allocsAttempted;
	unsigned int m_allocsFailed;

	void Reset(TSmallHeap* heap) // FUNCTION: SHH360 0x82c438b0
	{
		if (heap)
		{
			heap->Reset();
		}
		else
		{
			for (unsigned int i = 0; i < 4; ++i)
			{
				m_smallHeaps[i].Reset();
			}
		}
	}
};
}
#endif

#endif
