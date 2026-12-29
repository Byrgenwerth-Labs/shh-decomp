#include "StdSimpleMemoryImageManager.h"
#include "../Standard/StdDynArray.hpp"
#include "../Standard/StdFile.h"
#include "../Standard/StdFileName.h"
#include "../Standard/StdMem_Track.h"

// GLOBAL: SHH 0x11df47b4
TMemoryImageAsset_Base* TMemoryImageAsset_Base::s_pAllList;









TSimpleMemoryImageManager::TSimpleMemoryImageManager() // FUNCTION: SHH 0x10f41960 // FUNCTION: SHH360 0x82a36910
{
	m_pBuffer = 0;
	m_allocLength = 0;
	m_length = 0;
	m_address.blockLen = 0;
	m_address.addressBegin = 0;
	m_address.imageBegin = 0;
}


TSimpleMemoryImageManager::~TSimpleMemoryImageManager() // FUNCTION: SHH 0x10f419f0 // FUNCTION: SHH360 0x82a369a8
{
	delete m_pBuffer;
}


void* TSimpleMemoryImageManager::ReadFile(TArchive& archive, int length) // FUNCTION: SHH 0x10f41a60 // FUNCTION: SHH360 0x82a364e0
{
	unsigned char* pStart = new unsigned char[length];
	archive.Serialize(pStart, length);
	BufferPointerFixup(pStart, length);
	return pStart;
}


unsigned int TSimpleMemoryImageManager::GenerateChecksum(void* pStart, int length) // FUNCTION: SHH 0x10f41ac0 // FUNCTION: SHH360 0x82a36178
{
	unsigned short* pWords = static_cast<unsigned short*>(pStart);
	int nCount = length / (int)sizeof(unsigned short);

	unsigned int dwCheckSum = 0;
	unsigned int wordShift = 1;

	while (nCount)
	{
		dwCheckSum += *pWords << wordShift;
		if (++wordShift >= 15)
			wordShift = 0;

		++pWords;
		--nCount;
	}

	return dwCheckSum;
}


void TSimpleMemoryImageManager::BufferPointerFixup(void* pStart, int length) // FUNCTION: SHH 0x10f41b30 // FUNCTION: SHH360 0x82a361c8
{
	int nOffsets = *reinterpret_cast<int*>(static_cast<unsigned char*>(pStart) + length - sizeof(int));
	int* pOffset = reinterpret_cast<int*>(static_cast<unsigned char*>(pStart) + length - sizeof(int)) - nOffsets;

	for (int i = 0; i < nOffsets; ++i)
	{
		*reinterpret_cast<int*>(static_cast<unsigned char*>(pStart) + pOffset[i]) += reinterpret_cast<int>(pStart);
	}
}



void TSimpleMemoryImageManager::PrepareFileImage() // FUNCTION: SHH 0x10f41ba0 // FUNCTION: SHH360 0x82a36578
{
	MemOutput(m_dOffsetToPointer.Begin(), m_dOffsetToPointer.Length() * sizeof(int), sizeof(int));

	int length = m_dOffsetToPointer.Length(); MemOutput(&length, sizeof(length), sizeof(length));
}


void TSimpleMemoryImageManager::Block_Range_Begin(void** ptr) // FUNCTION: SHH 0x10f41c00 // FUNCTION: SHH360 0x82a36f48
{
	m_dStack.Push(m_address);
	int offsetInBlock = (long)ptr - m_address.addressBegin;
	ASSERT(offsetInBlock >= 0 && offsetInBlock < m_address.blockLen);
	int offsetInImage = offsetInBlock + m_address.imageBegin;

	m_dOffsetToPointer.Add(offsetInImage);

	*reinterpret_cast<int*>(m_pBuffer + m_address.imageBegin + offsetInBlock) = m_length;
	m_address.imageBegin = m_length;
}


void TSimpleMemoryImageManager::Block_Range_Define(void* pAddress, int len) // FUNCTION: SHH 0x10f41cb0 // FUNCTION: SHH360 0x82a365d0
{
	m_address.addressBegin = reinterpret_cast<int>(pAddress);
	m_address.blockLen = len;
	MemOutput(pAddress, len, 16);
}



void TSimpleMemoryImageManager::Block_Range_End() // FUNCTION: SHH 0x10f41cf0 // FUNCTION: SHH360 0x82a36c88
{
	m_address = m_dStack.Pop();
}


void TSimpleMemoryImageManager::Entry_DefineSelfPointer(void** pAddr) // FUNCTION: SHH 0x10f41d80 // FUNCTION: SHH360 0x82a36d88
{
	AssertValidAddress(pAddr);
	AssertValidAddress(*pAddr);
	int offsetInBlock = (long)*pAddr - m_address.addressBegin;
	ASSERT(offsetInBlock >= 0 && offsetInBlock < m_address.blockLen);
	m_dOffsetToPointer.Add(offsetInBlock + m_address.imageBegin);
}


void TSimpleMemoryImageManager::MemOutput(void* pSrc, int bytes, int align) // FUNCTION: SHH 0x10f41e10 // FUNCTION: SHH360 0x82a36210
{
	int alignedBytes = (bytes + align - 1) & ~(align - 1);

	if (alignedBytes + m_length > m_allocLength)
	{
		while (m_allocLength < alignedBytes + m_length)
		{
			if (m_allocLength == 0)
				m_allocLength = 4096;
			else
				m_allocLength *= 2;
		}

		unsigned char* pNewBuffer = new unsigned char[m_allocLength];
		MemSet(pNewBuffer, 0, m_allocLength);
		MemCpy(pNewBuffer, m_pBuffer, m_length);
		delete[] m_pBuffer;
		m_pBuffer = pNewBuffer;
	}

	MemCpy(m_pBuffer + m_length, pSrc, bytes);
	m_length += alignedBytes;





}


void TSimpleMemoryImageManager::AssertValidAddress(void* pAddr) // FUNCTION: SHH 0x10f41f20 // FUNCTION: SHH360 0x82a362f0
{
	ASSERT((Slong)pAddr >= m_address.addressBegin && (Slong)pAddr < m_address.addressBegin + m_address.blockLen);
}










void* TMemoryImageAsset_Base::LoadStandard(const TFileName& filename) // FUNCTION: SHH 0x10f41f80 // FUNCTION: SHH360 0x82a36328
{
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, filename.GetFilePath(KEEP_EXT), false);
	if (StdFile::GetError(fileHandle))
	{
		return 0;
	}

	TArchiveReadFile archive(fileHandle, false);
	void* pImage = LoadStandard(archive);

	StdFile::Close(fileHandle);
	return pImage;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f424b0 ??_E?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a36768

// FUNCTION: SHH 0x10f42200 ??0?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@QAE@XZ // FUNCTION: SHH360 0x82a363e0
// FUNCTION: SHH 0x10f42280 ??1?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@UAE@XZ // FUNCTION: SHH360 0x82a36688
// FUNCTION: SHH 0x10f42390 ?OnHeapSwitch@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@UAEXXZ // FUNCTION: SHH360 0x82a36438
// FUNCTION: SHH 0x10f423d0 ?OnHeapReset@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@UAEXXZ // FUNCTION: SHH360 0x82a36700
// FUNCTION: SHH 0x10f424f0 ?Add@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@QAEHABUTStackEntry@TSimpleMemoryImageManager@@@Z // FUNCTION: SHH360 0x82a36e60
// FUNCTION: SHH 0x10f42660 ?Erase@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@QAEXPAUTStackEntry@TSimpleMemoryImageManager@@0@Z // FUNCTION: SHH360 0x82a367b8
// FUNCTION: SHH 0x10f42770 ?Expand@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@AAEXH@Z // FUNCTION: SHH360 0x82a36ce0
// FUNCTION: SHH 0x10f42810 ?MoveToNewBuffer@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@AAEXXZ // FUNCTION: SHH360 0x82a36a50
// FUNCTION: SHH 0x10f428f0 ?SetAllocLength@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@QAEXH@Z // FUNCTION: SHH360 0x82a36b08
// FUNCTION: SHH 0x10f42b30 ?Allocate@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@CAPAUTStackEntry@TSimpleMemoryImageManager@@H@Z // FUNCTION: SHH360 0x82a36480
// FUNCTION: SHH360 0x82a36458 ?Begin@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@QAAPAUTStackEntry@TSimpleMemoryImageManager@@XZ
// FUNCTION: SHH360 0x82a36460 ?IsPtrType@?$type_utils@UTStackEntry@TSimpleMemoryImageManager@@@@SA_NXZ
// FUNCTION: SHH360 0x82a36468 ?IsInGlobalHeap@?$type_utils@UTStackEntry@TSimpleMemoryImageManager@@@@SA_NABUTStackEntry@TSimpleMemoryImageManager@@@Z
// FUNCTION: SHH360 0x82a36470 ?Length@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@QBAHXZ
// FUNCTION: SHH360 0x82a36478 ??$DestroyOpt@PAUTStackEntry@TSimpleMemoryImageManager@@@detail@opt@@YAXPAUTStackEntry@TSimpleMemoryImageManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a364b0 ??$placement_new@UTStackEntry@TSimpleMemoryImageManager@@U12@@@YAPAUTStackEntry@TSimpleMemoryImageManager@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a365e0 ?End@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@QAAPAUTStackEntry@TSimpleMemoryImageManager@@XZ
// FUNCTION: SHH360 0x82a36600 ??$Destroy@PAUTStackEntry@TSimpleMemoryImageManager@@@opt@@YAXPAUTStackEntry@TSimpleMemoryImageManager@@0@Z
// FUNCTION: SHH360 0x82a36608 ??$UninitializedCopyOpt@PAUTStackEntry@TSimpleMemoryImageManager@@PAU12@@detail@opt@@YAXPAUTStackEntry@TSimpleMemoryImageManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a36648 ??$MoveOpt@PAUTStackEntry@TSimpleMemoryImageManager@@PAU12@@detail@opt@@YAXPAUTStackEntry@TSimpleMemoryImageManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a36880 ??$UninitializedCopy@PAUTStackEntry@TSimpleMemoryImageManager@@PAU12@@opt@@YAXPAUTStackEntry@TSimpleMemoryImageManager@@00@Z
// FUNCTION: SHH360 0x82a368c8 ??$Move@PAUTStackEntry@TSimpleMemoryImageManager@@PAU12@@opt@@YAXPAUTStackEntry@TSimpleMemoryImageManager@@00@Z
// FUNCTION: SHH360 0x82a369e8 ?Pop@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@QAA?AUTStackEntry@TSimpleMemoryImageManager@@XZ
// FUNCTION: SHH360 0x82a36f40 ?Push@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@QAAXABUTStackEntry@TSimpleMemoryImageManager@@@Z
