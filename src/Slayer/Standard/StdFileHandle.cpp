#include "StdFileHandle.h"
#include "StdFileSystem.h"
#include "StdDynArray.hpp"
#include "StdSimple.h"
#ifdef _XBOX
#include <xtl.h>
#else
#include <windows.h>
#endif
#include "StdPlatformGuard.h"
// GLOBAL: SHH 0x11a513f0
TStdFileHandle TFileHandleMgr::m_pool[32];



























TStdFileHandle::TStdFileHandle() // FUNCTION: SHH 0x100b4ac0 // FUNCTION: SHH360 0x82c12098
{


	m_uncompressedBlock = 0;
	m_pNext = 0;
	m_pPrev = 0;
	Reset();
}





bool TStdFileHandle::IsValid() // FUNCTION: SHH 0x100b4b40 // FUNCTION: SHH360 0x82c11430
{
	return m_fileReferenceId != -1 && m_requestId != -1;
}





void TStdFileHandle::Reset() // FUNCTION: SHH 0x100b4b80 // The field stores agree, but the retail frame reserves twenty additional bytes. // FUNCTION: SHH360 0x82c11e30
{
	m_syncFullPath[0] = 0;
	m_pSyncHandle = 0;
	m_syncReadMode = false;
	m_syncWriteMode = false;

	m_fileReferenceId = -1;
	m_requestId = -1;
	m_pMemoryFile = 0;
	m_syncError = 0;
	m_bIsMemoryFile = false;
	m_memoryFileReading = false;
	m_memoryFileReadPos = 0;
	m_pMemoryFileReadSource = 0;
	m_memoryFileReadLength = 0;
	m_dMemoryFile.Reset();

	m_totalBytesSerialized = 0;
	m_bInUse = false;

	m_bIsPakFile = false;
#ifndef _XBOX
	m_bIsStreamed = false;
#endif
	m_bIsCompressed = false;
	m_pCompressedData = 0;
	m_uncompressedFileReadPos = 0;
	m_numCompressedBlocks = 0;
	m_compressedBlockNum = 0;
	m_uncompressedBlockOffset = 0;
	m_CompressionType = COMP_NONE;

	if (m_uncompressedBlock)
	{
		SlayerFileSystem().m_fileHandleMgr.FreeUncompressedBlock(m_uncompressedBlock);
		m_uncompressedBlock = 0;
	}
}





TFileHandleMgr::TFileHandleMgr() : m_bInitialized(false) // FUNCTION: SHH 0x100b4ce0 // FUNCTION: SHH360 0x82c11f08
{

}


void TFileHandleMgr::InitializePool() // FUNCTION: SHH 0x100b4d00 // FUNCTION: SHH360 0x82c11458
{
	STD_XBOX_ONLY(ASSERT(!m_bInitialized);)
	STD_PC_ONLY(ASSERT(!m_bInitialized);)
	m_pFreeList = m_pool;
	m_pActiveList = 0;
	TStdFileHandle* pCurrPoolEntry = m_pool; // The last link is cleared after linking the pool.
	pCurrPoolEntry->m_pPrev = 0;

	for (int i = 0; i < (int)(sizeof(m_pool) / sizeof(*m_pool)); ++i, ++pCurrPoolEntry)
	{
		pCurrPoolEntry->m_pNext = &m_pool[1] + i;
		if (pCurrPoolEntry->m_pNext)
			pCurrPoolEntry->m_pNext->m_pPrev = pCurrPoolEntry;
	}
	--pCurrPoolEntry;
	pCurrPoolEntry->m_pNext = 0;
}






const TStdFileHandle* TFileHandleMgr::RequestHandle() // FUNCTION: SHH 0x100b4dd0 // FUNCTION: SHH360 0x82c11738
{
	if (!m_bInitialized)
	{
		InitializePool();
		m_bInitialized = true;
	}

	if (!m_pFreeList)
	{
		IStandard->base.pLog("File handle limit hit! Listing active handles:");
		TStdFileHandle* pHandle = m_pActiveList;
		while (pHandle)
		{
			IStandard->base.pLog(pHandle->m_syncFullPath);
			pHandle = pHandle->m_pNext;
		}

		STD_XBOX_ONLY(ASSERTMSG(0, "File handle limit hit!");)
		STD_PC_ONLY(ASSERTMSG(0, "File handle limit hit!");)
		return 0;
	}

	TStdFileHandle* pHandle = m_pFreeList;
	pHandle->m_bInUse = true;
	MoveToActiveList(pHandle);

	return pHandle;


}





void TFileHandleMgr::ReleaseHandle(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b4f00 // FUNCTION: SHH360 0x82c11f60
{
	TStdFileHandle* pHandle = const_cast<TStdFileHandle*>(fileHandle);
	pHandle->Reset();
	MoveToFreeList(pHandle);

}

unsigned char* TFileHandleMgr::AllocUncompressedBlock() // FUNCTION: SHH 0x100b4f30 // FUNCTION: SHH360 0x82c121f8
{

	TUncompressedBlock* block = 0;

	for (int i = 0; i < m_uncompressedBlocks.Length(); ++i)
	{
		if (!m_uncompressedBlocks[i]->m_inUse)
		{
			block = m_uncompressedBlocks[i];
			break;
		}
	}
	if (!block)
	{
		block = new TUncompressedBlock;
		m_uncompressedBlocks.Add(block);
		STD_XBOX_ONLY(ASSERT(m_uncompressedBlocks.Length() <= 8);)
		STD_PC_ONLY(ASSERT(m_uncompressedBlocks.Length() <= 8);)
	}
	STD_XBOX_ONLY(ASSERT(block);)
	STD_PC_ONLY(ASSERT(block);)
	block->m_inUse = true;
	return block->m_data;
}
void TFileHandleMgr::FreeUncompressedBlock(unsigned char* data) // FUNCTION: SHH 0x100b5080 // FUNCTION: SHH360 0x82c11950
{
	for (int i = 0; i < m_uncompressedBlocks.Length(); ++i)
	{
		if (m_uncompressedBlocks[i]->m_data == data)
		{
			STD_XBOX_ONLY(ASSERT(m_uncompressedBlocks[i]->m_inUse);)
			STD_PC_ONLY(ASSERT(m_uncompressedBlocks[i]->m_inUse);)
			m_uncompressedBlocks[i]->m_inUse = false;
			return;
		}
	}
	STD_XBOX_ONLY(ASSERTMSG(FALSE, TString("Block not found in uncompressed list."));)
	STD_PC_ONLY(ASSERTMSG(FALSE, TString("Block not found in uncompressed list."));)
}

void TFileHandleMgr::MoveToActiveList(TStdFileHandle* pHandle) // FUNCTION: SHH 0x100b5210 // FUNCTION: SHH360 0x82c114f0
{
	if (m_pFreeList == pHandle)
		m_pFreeList = m_pFreeList->m_pNext;

	pHandle->m_pNext = m_pActiveList;
	pHandle->m_pPrev = 0;
	if (m_pActiveList)
		m_pActiveList->m_pPrev = pHandle;
	m_pActiveList = pHandle;


}

void TFileHandleMgr::MoveToFreeList(TStdFileHandle* pHandle) // FUNCTION: SHH 0x100b5270 // FUNCTION: SHH360 0x82c11530
{
	if (pHandle->m_pPrev)
		pHandle->m_pPrev->m_pNext = pHandle->m_pNext;
	if (pHandle->m_pNext)
		pHandle->m_pNext->m_pPrev = pHandle->m_pPrev;
	if (m_pActiveList == pHandle)
	{
		m_pActiveList = pHandle->m_pNext;
		pHandle->m_pNext = 0;
	}

	pHandle->m_pNext = m_pFreeList;
	m_pFreeList = pHandle;


}

// FUNCTION: SHH 0x100b54f0 ??0?$TArray@E@@QAE@XZ

// FUNCTION: SHH 0x100b5570 ??1?$TArray@E@@UAE@XZ

// FUNCTION: SHH 0x100b5710 ?OnHeapSwitch@?$TArray@E@@UAEXXZ

// FUNCTION: SHH 0x100b5750 ?OnHeapReset@?$TArray@E@@UAEXXZ


// Compiler-generated in this object:
// FUNCTION: SHH 0x100b5ae0 ??_E?$TArray@E@@UAEPAXI@Z
// FUNCTION: SHH 0x100b5b20 ??_G?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c11c30
// FUNCTION: SHH 0x100b6170 ??1TStdFileHandle@@QAE@XZ // FUNCTION: SHH360 0x82c11e28

// FUNCTION: SHH 0x100b5660 ?Reset@?$TArray@E@@QAEXXZ
// FUNCTION: SHH 0x100b5800 ??0?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QAE@XZ // FUNCTION: SHH360 0x82c11588
// FUNCTION: SHH 0x100b5880 ?OnHeapSwitch@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@UAEXXZ // FUNCTION: SHH360 0x82c115e0
// FUNCTION: SHH 0x100b58c0 ?OnHeapReset@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@UAEXXZ // FUNCTION: SHH360 0x82c11bc8
// FUNCTION: SHH 0x100b5980 ?Add@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QAEHABQAUTUncompressedBlock@TFileHandleMgr@@@Z // FUNCTION: SHH360 0x82c12118
// FUNCTION: SHH 0x100b5b60 ??1?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@UAE@XZ // FUNCTION: SHH360 0x82c11b50
// FUNCTION: SHH 0x100b5c50 ?At@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QAEAAPAUTUncompressedBlock@TFileHandleMgr@@H@Z // FUNCTION: SHH360 0x82c11638
// FUNCTION: SHH 0x100b5d40 ?Expand@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@AAEXH@Z // FUNCTION: SHH360 0x82c11ff0
// FUNCTION: SHH 0x100b5de0 ?MoveToNewBuffer@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@AAEXXZ // FUNCTION: SHH360 0x82c11c80
// FUNCTION: SHH 0x100b5e90 ?SetAllocLength@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QAEXH@Z // FUNCTION: SHH360 0x82c11d10
// FUNCTION: SHH 0x100b6040 ?Allocate@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@CAPAPAUTUncompressedBlock@TFileHandleMgr@@H@Z // FUNCTION: SHH360 0x82c116c0
// FUNCTION: SHH 0x100b6090 ?Erase@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QAEXPAPAUTUncompressedBlock@TFileHandleMgr@@0@Z // FUNCTION: SHH360 0x82c11888
// FUNCTION: SHH360 0x82c11420 ??0TUncompressedBlock@TFileHandleMgr@@QAA@XZ
// FUNCTION: SHH360 0x82c11600 ?Length@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QBAHXZ
// FUNCTION: SHH360 0x82c11608 ?IsPtrType@?$type_utils@PAUTUncompressedBlock@TFileHandleMgr@@@@SA_NXZ
// FUNCTION: SHH360 0x82c11610 ?IsInGlobalHeap@?$type_utils@PAUTUncompressedBlock@TFileHandleMgr@@@@SA_NPBUTUncompressedBlock@TFileHandleMgr@@@Z
// FUNCTION: SHH360 0x82c11618 ?Begin@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QAAPAPAUTUncompressedBlock@TFileHandleMgr@@XZ
// FUNCTION: SHH360 0x82c11620 ?End@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QAAPAPAUTUncompressedBlock@TFileHandleMgr@@XZ
// FUNCTION: SHH360 0x82c116e8 ??$DestroyOpt@PAPAUTUncompressedBlock@TFileHandleMgr@@@detail@opt@@YAXPAPAUTUncompressedBlock@TFileHandleMgr@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c116f0 ??$UninitializedCopyOpt@PAPAUTUncompressedBlock@TFileHandleMgr@@PAPAU12@@detail@opt@@YAXPAPAUTUncompressedBlock@TFileHandleMgr@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c11718 ??$MoveOpt@PAUTUncompressedBlock@TFileHandleMgr@@@detail@opt@@YAXPAPAUTUncompressedBlock@TFileHandleMgr@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c11850 ??A?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QAAAAPAUTUncompressedBlock@TFileHandleMgr@@H@Z
// FUNCTION: SHH360 0x82c11858 ??$Destroy@PAPAUTUncompressedBlock@TFileHandleMgr@@@opt@@YAXPAPAUTUncompressedBlock@TFileHandleMgr@@0@Z
// FUNCTION: SHH360 0x82c11860 ??$UninitializedCopy@PAPAUTUncompressedBlock@TFileHandleMgr@@PAPAU12@@opt@@YAXPAPAUTUncompressedBlock@TFileHandleMgr@@00@Z
// FUNCTION: SHH360 0x82c11930 ??$Move@PAPAUTUncompressedBlock@TFileHandleMgr@@PAPAU12@@opt@@YAXPAPAUTUncompressedBlock@TFileHandleMgr@@00@Z

// FUNCTION: SHH360 0x8319f8c8 static ??__E?m_pool@TFileHandleMgr@@0PAUTStdFileHandle@@A@@YAXXZ
// FUNCTION: SHH360 0x832e1bc8 static ??__F?m_pool@TFileHandleMgr@@0PAUTStdFileHandle@@A@@YAXXZ
