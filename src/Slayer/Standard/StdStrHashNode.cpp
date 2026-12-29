#include "StdStrHashNode.h"
#include "StdTrivialMemoryPool.h"
#include "StdAssert.h"
#include "StdCriticalSection.h"
#include "StdMem_Track.h"
#include "StdMem_Helper.h"
#include "StdMemory.h"
#include "../StdOS/StdThreading.h"
#include <new>

namespace StringsManager
{
	enum EBlockSize { BLK_None, BLK_Large, BLK_Med, BLK_Small };
	enum { LARGE_BLOCK_PAYLOAD = 60, MEDIUM_BLOCK_PAYLOAD = 28, SMALL_BLOCK_PAYLOAD = 12 };
	enum { BLOCK_POOL_BYTES = 16 * 1024 * 1024, LARGE_STRING_POOL_BYTES = 5 * 1024 * 1024 };

	template <int N>
	struct TDynBlock
	{
		char pData[N];
		TDynBlock* pNextBlock;
	};

	// GLOBAL: SHH 0x11b7e78c
	TTrivialMemoryPool* g_pLargeStringPool;
	// GLOBAL: SHH 0x11b7e790
	unsigned int s_nStringBytesInUse;
	// GLOBAL: SHH 0x11b7e794
	unsigned int s_nNumAllocationsActive;
	// GLOBAL: SHH 0x11b7e798
	unsigned int s_nLargeBlocksActive;
	// GLOBAL: SHH 0x11b7e79c
	unsigned int s_nMedBlocksActive;
	// GLOBAL: SHH 0x11b7e7a0
	unsigned int s_nSmallBlocksActive;
	// GLOBAL: SHH 0x11b7e7a4
	unsigned int s_nLargeBlocksAllocated;
	// GLOBAL: SHH 0x11b7e7a8
	unsigned int s_nMedBlocksAllocated;
	// GLOBAL: SHH 0x11b7e7ac
	unsigned int s_nSmallBlocksAllocated;
	// GLOBAL: SHH 0x11b7e7b0
	unsigned int s_nNumDirectlyAllocated;
	// GLOBAL: SHH 0x11b7e7b4
	unsigned int s_nMedFreesSinceConsolidation;
	// GLOBAL: SHH 0x11b7e7b8
	unsigned int s_nSmallFreesSinceConsolidation;
	// GLOBAL: SHH 0x11b7e7bc
	unsigned int s_nAllocID;
	// GLOBAL: SHH 0x11b7e7c0
	unsigned int s_nLargeStringBytes;
	// GLOBAL: SHH 0x11b7e7c4
	unsigned int s_nBlockBoundary;
	// GLOBAL: SHH 0x11b7e7c8
	bool s_bBlocksAllocated;
	// GLOBAL: SHH 0x11b7e7cc
	TDynBlock<LARGE_BLOCK_PAYLOAD>* s_pFreeBlocksLg;
	// GLOBAL: SHH 0x11b7e7d0
	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* s_pFreeBlocksMed;
	// GLOBAL: SHH 0x11b7e7d4
	TDynBlock<SMALL_BLOCK_PAYLOAD>* s_pFreeBlocksSm;
	void* Allocate(unsigned int s);
	void Deallocate(void* p, unsigned int size);
	EBlockSize DetermineAllocationBlockSize(unsigned int s);
	void SplitLargeBlock();
	void SplitMediumBlock();
	void ConsolidateMediumBlocks();
	void ConsolidateSmallBlocks();
	void* AllocateLargeBlock(unsigned int s);
	void AddLargeBlockToFreeList(TDynBlock<LARGE_BLOCK_PAYLOAD>* pBlock);
	void FreeLargeBlock(void* p);
	void* AllocateMediumBlock(unsigned int s);
	void AddMediumBlockToFreeList(TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pBlock);
	void FreeMediumBlock(void* p);
	void* AllocateSmallBlock(unsigned int s);
	void AddSmallBlockToFreeList(TDynBlock<SMALL_BLOCK_PAYLOAD>* pBlock);
	void FreeSmallBlock(void* p);

	namespace
	{
		void SetupMemoryPool();
		void* AllocateRawMemoryForStrHashNode(int length);
		void FreeRawMemoryForStrHashNode(void* p, int length);
	}
}



















void StringsManager::GetDebugInfo(unsigned int& numBytesInUse, unsigned int& numStringsInUse, unsigned int& lgBlockCount, unsigned int& medBlockCount, unsigned int& smBlockCount, unsigned int& lgBlocksAllocated, unsigned int& medBlocksAllocated, unsigned int& smBlocksAllocated, unsigned int& bytesWasted, unsigned int& largeStringBytes) // FUNCTION: SHH 0x10c96f30 // FUNCTION: SHH360 0x827cda00
{
	numBytesInUse = s_nStringBytesInUse;
	numStringsInUse = s_nNumAllocationsActive;
	lgBlockCount = s_nLargeBlocksActive;
	medBlockCount = s_nMedBlocksActive;
	smBlockCount = s_nSmallBlocksActive;
	lgBlocksAllocated = s_nLargeBlocksAllocated;
	medBlocksAllocated = s_nMedBlocksAllocated;
	smBlocksAllocated = s_nSmallBlocksAllocated;
	bytesWasted = 0;
	bytesWasted += s_nLargeBlocksAllocated * LARGE_BLOCK_PAYLOAD;
	bytesWasted += s_nMedBlocksAllocated * MEDIUM_BLOCK_PAYLOAD;
	bytesWasted += s_nSmallBlocksAllocated * SMALL_BLOCK_PAYLOAD;
	bytesWasted -= s_nStringBytesInUse;
	largeStringBytes = 0;
	if (g_pLargeStringPool)
		largeStringBytes = g_pLargeStringPool->m_overview.m_bytesUsed_IncludingAlignment;



}
namespace StringsManager
{
	namespace
	{
		void SetupMemoryPool() // FUNCTION: SHH 0x10c97000
		{
			Mem_Cat_SetStrings(true);
			TDynBlock<LARGE_BLOCK_PAYLOAD>* pBlock = static_cast<TDynBlock<LARGE_BLOCK_PAYLOAD>*>(
				__Mem_Allocate(BLOCK_POOL_BYTES, 16, __FILE__, __LINE__));
			s_pFreeBlocksLg = pBlock;
			s_nLargeBlocksActive = BLOCK_POOL_BYTES / sizeof(*pBlock);
			s_nBlockBoundary = reinterpret_cast<unsigned int>(pBlock);

			const unsigned int nLargeBlockSize = sizeof(TDynBlock<LARGE_BLOCK_PAYLOAD>);
			const unsigned int nMedBlockSize = sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>);
			const unsigned int nSmallBlockSize = sizeof(TDynBlock<SMALL_BLOCK_PAYLOAD>);
			for (unsigned int i = 0; i < BLOCK_POOL_BYTES / nLargeBlockSize; ++i)
			{
				if (i < BLOCK_POOL_BYTES / nLargeBlockSize - 1)
					pBlock->pNextBlock = pBlock + 1;
				else
					pBlock->pNextBlock = 0;
				++pBlock;
			}
			s_bBlocksAllocated = true;
			g_pLargeStringPool = new TTrivialMemoryPool(0, LARGE_STRING_POOL_BYTES, 0, PoolUse_Strings);
			g_pLargeStringPool->Init();
			Mem_Cat_SetStrings(false);
		}

		void* AllocateRawMemoryForStrHashNode(int length) // FUNCTION: SHH 0x10c97140
		{
			TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_STRINGHASHNODEMODIFY));
			if (!s_bBlocksAllocated)
				SetupMemoryPool();

			Threading_GetCurrentThreadIndex();
			Mem_Cat_SetStrings(true);
			unsigned int size = TStrHashNode::ComputeRawMemorySize(length);
			void* p = Allocate(size);
			Mem_Cat_SetStrings(false);
			return p;
		}

		void FreeRawMemoryForStrHashNode(void* p, int length) // FUNCTION: SHH 0x10c971f0
		{
			TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_STRINGHASHNODEMODIFY));
			unsigned int size = TStrHashNode::ComputeRawMemorySize(length);
			Deallocate(p, size);
		}
	}
}







































StringsManager::EBlockSize StringsManager::DetermineAllocationBlockSize(unsigned int s) // FUNCTION: SHH 0x10c97270 // FUNCTION: SHH360 0x827cdbd8
{
	if (s > LARGE_BLOCK_PAYLOAD)
		return BLK_None;
	if (s > MEDIUM_BLOCK_PAYLOAD)
		return BLK_Large;
	if (s > SMALL_BLOCK_PAYLOAD)
		return BLK_Med;
	return BLK_Small;

}


void StringsManager::SplitLargeBlock() // FUNCTION: SHH 0x10c972a0 // FUNCTION: SHH360 0x827cdc08
{



	ASSERTMSG(!s_pFreeBlocksMed, "Shouldn't split large blocks when mediums are available!");
	if (!s_pFreeBlocksLg)
		return;

	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pSplitBlock = reinterpret_cast<TDynBlock<MEDIUM_BLOCK_PAYLOAD>*>(s_pFreeBlocksLg);
	s_pFreeBlocksLg = s_pFreeBlocksLg->pNextBlock;

	unsigned int numMedBlocks = sizeof(TDynBlock<LARGE_BLOCK_PAYLOAD>) / sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>);

	ASSERT(numMedBlocks);

	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pBlock = pSplitBlock;
	for (unsigned int i = 0; i < numMedBlocks - 1; ++i)
	{
		pBlock->pNextBlock = pBlock + 1;
		pBlock = pBlock->pNextBlock;
	}
	pBlock->pNextBlock = 0;
	s_pFreeBlocksMed = pSplitBlock;
	--s_nLargeBlocksActive;
	s_nMedBlocksActive += sizeof(TDynBlock<LARGE_BLOCK_PAYLOAD>) / sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>);




}

void StringsManager::SplitMediumBlock() // FUNCTION: SHH 0x10c97400 // FUNCTION: SHH360 0x827cdce0
{
	ASSERTMSG(!s_pFreeBlocksSm, "Shouldn't split medium blocks when smalls are available!");
	if (!s_pFreeBlocksMed)
	{
		SplitLargeBlock();
		if (!s_pFreeBlocksMed)
			return;
	}

	TDynBlock<SMALL_BLOCK_PAYLOAD>* pSplitBlock = reinterpret_cast<TDynBlock<SMALL_BLOCK_PAYLOAD>*>(s_pFreeBlocksMed);
	s_pFreeBlocksMed = s_pFreeBlocksMed->pNextBlock;

	unsigned int numSmallBlocks = sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>) / sizeof(TDynBlock<SMALL_BLOCK_PAYLOAD>);


	ASSERT(numSmallBlocks);

	TDynBlock<SMALL_BLOCK_PAYLOAD>* pBlock = pSplitBlock;
	for (unsigned int i = 0; i < numSmallBlocks - 1; ++i)
	{
		pBlock->pNextBlock = pBlock + 1;
		pBlock = pBlock->pNextBlock;
	}
	pBlock->pNextBlock = 0;
	s_pFreeBlocksSm = pSplitBlock;
	--s_nMedBlocksActive;
	s_nSmallBlocksActive += sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>) / sizeof(TDynBlock<SMALL_BLOCK_PAYLOAD>);






}
void* StringsManager::AllocateLargeBlock(unsigned int s) // FUNCTION: SHH 0x10c97570 // FUNCTION: SHH360 0x827cddc8
{
	if (s_pFreeBlocksLg)
	{
		TDynBlock<LARGE_BLOCK_PAYLOAD>* pBlock = s_pFreeBlocksLg;
		s_pFreeBlocksLg = s_pFreeBlocksLg->pNextBlock;
		++s_nLargeBlocksAllocated;
		ASSERT((s_nLargeBlocksAllocated + s_nMedBlocksAllocated + s_nSmallBlocksAllocated + s_nNumDirectlyAllocated) == s_nNumAllocationsActive+1);
		return pBlock;
	}
	return 0;



}


void* StringsManager::AllocateMediumBlock(unsigned int s) // FUNCTION: SHH 0x10c97600 // FUNCTION: SHH360 0x827cde88
{
	if (!s_pFreeBlocksMed)
		SplitLargeBlock();

	if (s_pFreeBlocksMed)
	{
		TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pBlock = s_pFreeBlocksMed;
		s_pFreeBlocksMed = s_pFreeBlocksMed->pNextBlock;
		++s_nMedBlocksAllocated;


		ASSERT((s_nLargeBlocksAllocated + s_nMedBlocksAllocated + s_nSmallBlocksAllocated + s_nNumDirectlyAllocated) == s_nNumAllocationsActive+1);
		return pBlock;
	}
	return 0;





}


void* StringsManager::AllocateSmallBlock(unsigned int s) // FUNCTION: SHH 0x10c976a0 // FUNCTION: SHH360 0x827cdf50
{
	if (!s_pFreeBlocksSm)
		SplitMediumBlock();

	if (s_pFreeBlocksSm)
	{
		TDynBlock<SMALL_BLOCK_PAYLOAD>* pBlock = s_pFreeBlocksSm;
		s_pFreeBlocksSm = s_pFreeBlocksSm->pNextBlock;
		++s_nSmallBlocksAllocated;
		ASSERT((s_nLargeBlocksAllocated + s_nMedBlocksAllocated + s_nSmallBlocksAllocated + s_nNumDirectlyAllocated) == s_nNumAllocationsActive+1);
		return pBlock;
	}
	return 0;





}





void StringsManager::AddLargeBlockToFreeList(StringsManager::TDynBlock<60>* pBlock) // FUNCTION: SHH 0x10c97740 // FUNCTION: SHH360 0x827ce018
{
	TDynBlock<LARGE_BLOCK_PAYLOAD>* pRunner = s_pFreeBlocksLg;
	TDynBlock<LARGE_BLOCK_PAYLOAD>* pPrev = 0;

	while (pRunner)
	{
		if (pRunner > pBlock)
			break;
		pPrev = pRunner;
		pRunner = pRunner->pNextBlock;
	}

	if (pPrev)
	{
		pBlock->pNextBlock = pPrev->pNextBlock;
		pPrev->pNextBlock = pBlock;
	}
	else
	{
		pBlock->pNextBlock = s_pFreeBlocksLg;
		s_pFreeBlocksLg = pBlock;
	}
}


void StringsManager::AddMediumBlockToFreeList(StringsManager::TDynBlock<28>* pBlock) // FUNCTION: SHH 0x10c977b0 // FUNCTION: SHH360 0x827ce070
{
	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pRunner = s_pFreeBlocksMed;
	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pPrev = 0;

	while (pRunner)
	{
		if (pRunner > pBlock)
			break;
		pPrev = pRunner;
		pRunner = pRunner->pNextBlock;
	}

	if (pPrev)
	{
		pBlock->pNextBlock = pPrev->pNextBlock;
		pPrev->pNextBlock = pBlock;
	}
	else
	{
		pBlock->pNextBlock = s_pFreeBlocksMed;
		s_pFreeBlocksMed = pBlock;
	}
}


void StringsManager::AddSmallBlockToFreeList(StringsManager::TDynBlock<12>* pBlock) // FUNCTION: SHH 0x10c97820 // FUNCTION: SHH360 0x827ce0c8
{
	TDynBlock<SMALL_BLOCK_PAYLOAD>* pRunner = s_pFreeBlocksSm;
	TDynBlock<SMALL_BLOCK_PAYLOAD>* pPrev = 0;

	while (pRunner)
	{
		if (pRunner > pBlock)
			break;
		pPrev = pRunner;
		pRunner = pRunner->pNextBlock;
	}

	if (pPrev)
	{
		pBlock->pNextBlock = pPrev->pNextBlock;
		pPrev->pNextBlock = pBlock;
	}
	else
	{
		pBlock->pNextBlock = s_pFreeBlocksSm;
		s_pFreeBlocksSm = pBlock;
	}
}
void StringsManager::FreeLargeBlock(void* p) // FUNCTION: SHH 0x10c97890 // FUNCTION: SHH360 0x827ce120
{
	TDynBlock<LARGE_BLOCK_PAYLOAD>* pBlock = static_cast<TDynBlock<LARGE_BLOCK_PAYLOAD>*>(p);
	AddLargeBlockToFreeList(pBlock);
	--s_nLargeBlocksAllocated;
	ASSERT((s_nLargeBlocksAllocated + s_nMedBlocksAllocated + s_nSmallBlocksAllocated + s_nNumDirectlyAllocated) == s_nNumAllocationsActive-1);

}


void StringsManager::FreeMediumBlock(void* p) // FUNCTION: SHH 0x10c97910 // FUNCTION: SHH360 0x827ce5a0
{
	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pBlock = static_cast<TDynBlock<MEDIUM_BLOCK_PAYLOAD>*>(p);
	AddMediumBlockToFreeList(pBlock);
	--s_nMedBlocksAllocated;
	ASSERT((s_nLargeBlocksAllocated + s_nMedBlocksAllocated + s_nSmallBlocksAllocated + s_nNumDirectlyAllocated) == s_nNumAllocationsActive-1);

	++s_nMedFreesSinceConsolidation;
	if (s_nMedFreesSinceConsolidation > 128)
	{
		ConsolidateMediumBlocks();
	}
}


void StringsManager::FreeSmallBlock(void* p) // FUNCTION: SHH 0x10c979b0 // FUNCTION: SHH360 0x827ce640
{
	TDynBlock<SMALL_BLOCK_PAYLOAD>* pBlock = static_cast<TDynBlock<SMALL_BLOCK_PAYLOAD>*>(p);
	AddSmallBlockToFreeList(pBlock);
	--s_nSmallBlocksAllocated;
	ASSERT((s_nLargeBlocksAllocated + s_nMedBlocksAllocated + s_nSmallBlocksAllocated + s_nNumDirectlyAllocated) == s_nNumAllocationsActive-1);

	++s_nSmallFreesSinceConsolidation;
	if (s_nSmallFreesSinceConsolidation > 128)
	{
		ConsolidateSmallBlocks();
		ConsolidateMediumBlocks();
	}
}


void StringsManager::ConsolidateMediumBlocks() // FUNCTION: SHH 0x10c97a50 // FUNCTION: SHH360 0x827ce1a0
{
	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pBlock = s_pFreeBlocksMed;
	TDynBlock<MEDIUM_BLOCK_PAYLOAD>* pPrev = 0;
	while (pBlock)
	{
		bool bAligned = (reinterpret_cast<unsigned int>(pBlock) - s_nBlockBoundary) % sizeof(TDynBlock<LARGE_BLOCK_PAYLOAD>) == 0;
		if (bAligned && pBlock->pNextBlock &&
			reinterpret_cast<const char*>(pBlock->pNextBlock) - reinterpret_cast<const char*>(pBlock) == sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>))
		{
			if (pPrev)
				pPrev->pNextBlock = pBlock->pNextBlock->pNextBlock;
			else
				s_pFreeBlocksMed = pBlock->pNextBlock->pNextBlock;

			++s_nLargeBlocksActive;
			s_nMedBlocksActive -= sizeof(TDynBlock<LARGE_BLOCK_PAYLOAD>) / sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>);
			AddLargeBlockToFreeList(reinterpret_cast<TDynBlock<LARGE_BLOCK_PAYLOAD>*>(pBlock));
			pPrev = 0;
			pBlock = s_pFreeBlocksMed;
			continue;
		}
		pPrev = pBlock;
		pBlock = pBlock->pNextBlock;
	}
	s_nMedFreesSinceConsolidation = 0;







}

void StringsManager::ConsolidateSmallBlocks() // FUNCTION: SHH 0x10c97b30 // FUNCTION: SHH360 0x827ce268
{
	TDynBlock<SMALL_BLOCK_PAYLOAD>* pBlock = s_pFreeBlocksSm;
	TDynBlock<SMALL_BLOCK_PAYLOAD>* pPrev = 0;
	while (pBlock)
	{
		bool bAligned = (reinterpret_cast<unsigned int>(pBlock) - s_nBlockBoundary) % sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>) == 0;
		if (bAligned && pBlock->pNextBlock &&
			reinterpret_cast<const char*>(pBlock->pNextBlock) - reinterpret_cast<const char*>(pBlock) == sizeof(TDynBlock<SMALL_BLOCK_PAYLOAD>))
		{
			if (pPrev)
				pPrev->pNextBlock = pBlock->pNextBlock->pNextBlock;
			else
				s_pFreeBlocksSm = pBlock->pNextBlock->pNextBlock;

			++s_nMedBlocksActive;
			s_nSmallBlocksActive -= sizeof(TDynBlock<MEDIUM_BLOCK_PAYLOAD>) / sizeof(TDynBlock<SMALL_BLOCK_PAYLOAD>);
			AddMediumBlockToFreeList(reinterpret_cast<TDynBlock<MEDIUM_BLOCK_PAYLOAD>*>(pBlock));
			pPrev = 0;
			pBlock = s_pFreeBlocksSm;
			continue;
		}
		pPrev = pBlock;
		pBlock = pBlock->pNextBlock;
	}
	s_nSmallFreesSinceConsolidation = 0;







}

void* StringsManager::Allocate(unsigned int s) // FUNCTION: SHH 0x10c97c10 // FUNCTION: SHH360 0x827ce330
{
	void* pBlock = 0;

	TTrivialMemoryPool::PushMemoryPool(0);
	switch (DetermineAllocationBlockSize(s))
	{
	case BLK_Large:
		pBlock = AllocateLargeBlock(s);
		break;
	case BLK_Med:
		pBlock = AllocateMediumBlock(s);
		break;
	case BLK_Small:
		pBlock = AllocateSmallBlock(s);
		break;
	default:
		pBlock = g_pLargeStringPool->AllocateFromPool(s, 16);
		s_nLargeStringBytes += s;
		++s_nNumDirectlyAllocated;
		break;
	}

	s_nStringBytesInUse += s;
	++s_nNumAllocationsActive;
	++s_nAllocID;
	TTrivialMemoryPool::PopMemoryPool();

	return pBlock;













































}

void StringsManager::Deallocate(void* p, unsigned int size) // FUNCTION: SHH 0x10c97cf0 // FUNCTION: SHH360 0x827ce6e0
{
	switch (DetermineAllocationBlockSize(size))
	{
	case BLK_Large:
		FreeLargeBlock(p);
		break;
	case BLK_Med:
		FreeMediumBlock(p);
		break;
	case BLK_Small:
		FreeSmallBlock(p);
		break;
	default:
		g_pLargeStringPool->FreeFromPool(p);
		s_nLargeStringBytes -= size;
		--s_nNumDirectlyAllocated;
		break;
	}
	s_nStringBytesInUse -= size;
	--s_nNumAllocationsActive;










}

inline StringsManager::TStrHashNode::TStrHashNode(const char* value, int length)
{
	m_Next = 0;
	m_RefCount = 1;
	m_Length = (unsigned short)length;
	MemCpy(m_Value, value, length + 1);
}

inline StringsManager::TStrHashNode::~TStrHashNode()
{










	ASSERT(!m_Next);
}











unsigned int StringsManager::TStrHashNode::ComputeRawMemorySize(int length) // FUNCTION: SHH 0x10c97d90 // FUNCTION: SHH360 0x827ce490
{
	return sizeof(TStrHashNode) + length;
}




void StringsManager::DestroyStrHashNode(StringsManager::TStrHashNode** p) // FUNCTION: SHH 0x10c97da0 // FUNCTION: SHH360 0x827ce8c0
{
	TStrHashNode* s = *p;
	*p = s->m_Next;
	int nLen = s->m_Length;
	s->m_Next = 0;
	s->~TStrHashNode();
	FreeRawMemoryForStrHashNode(s, nLen);


}









StringsManager::TStrHashNode::TStrHashNode(StringsManager::TStrHashNode::empty_ctor_helper) // FUNCTION: SHH 0x10c97e30 // FUNCTION: SHH360 0x827ce508
{
	m_Next = 0;
	m_RefCount = 0;
	m_Length = 0;
	m_Value[0] = 0;
}


StringsManager::TStrHashNode& StringsManager::TStrHashNode::MSVC_BugWorkaround() // FUNCTION: SHH 0x10c97e70 // FUNCTION: SHH360 0x827ce788
{
	static TStrHashNode n((empty_ctor_helper()));
	return n;
}


StringsManager::TStrHashNode& StringsManager::EmptyStrHashNode() // FUNCTION: SHH 0x10c97ef0 // FUNCTION: SHH360 0x827ce810
{
	return TStrHashNode::MSVC_BugWorkaround();
}




void StringsManager::CreateStrHashNode(StringsManager::TStrHashNode** p, const char* value, int length) // FUNCTION: SHH 0x10c97f00 // FUNCTION: SHH360 0x827ce818
{
	void* rawMemory = AllocateRawMemoryForStrHashNode(length);
	TStrHashNode* s = new (rawMemory) TStrHashNode(value, length);
	*p = s;






}
// FUNCTION: SHH360 0x827ce418 ??0TStrHashNode@StringsManager@@AAA@PBDH@Z
// FUNCTION: SHH360 0x827ce468 ??1TStrHashNode@StringsManager@@AAA@XZ
// FUNCTION: SHH360 0x827ce498 ??_GTStrHashNode@StringsManager@@AAAPAXI@Z
// FUNCTION: SHH360 0x827ce520 ?AllocateRawMemoryForStrHashNode@?A0x5d4de0af@StringsManager@@YAPAXH@Z
// FUNCTION: SHH360 0x827ce880 ?FreeRawMemoryForStrHashNode@?A0x5d4de0af@StringsManager@@YAXPAXH@Z

// FUNCTION: SHH360 0x832df710 static ??__Fn@?1??MSVC_BugWorkaround@TStrHashNode@StringsManager@@CAAAU12@XZ@YAXXZ
