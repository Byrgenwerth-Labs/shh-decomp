#include "RndVtxFormat.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdArchive.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMemory.h"
#include "../../../Standard/StdTrivialMemoryPool.h"

enum { MAX_REGISTERED_FORMATS = 256 };
#ifdef _XBOX
static TRndVtxFormat* s_vtxFormatDB[MAX_REGISTERED_FORMATS] = {};
static unsigned int s_vtxFormatCnt = 0;
static unsigned short s_currentAttributeID = 0;
static unsigned short s_numVtxAttributes = 0;
#else
static TRndVtxFormat* s_vtxFormatDB[MAX_REGISTERED_FORMATS];
static unsigned int s_vtxFormatCnt;
static unsigned short s_currentAttributeID;
static unsigned short s_numVtxAttributes;
#endif

enum { MAX_VTX_ATTRIBUTES = 64 };
static TRndVtxAttribute s_pVtxAttributes[MAX_VTX_ATTRIBUTES];

// GLOBAL: SHH 0x11900924
unsigned short gpVtxAttributeByteSizesLookupTable[RND_VTXATTRIBUTESIZE_NUMTYPES] =
{
	2, 4, 6, 8, 4, 8, 12, 16, 1, 2,
	3, 4, 2, 4, 6, 8, 4, 4, 4, 8
};

// GLOBAL: SHH 0x119008a4
const char* s_vtxAttribUsageName[RND_VTXATTRIBUTEUSAGE_NUMTYPES] =
{
	"SD", "XX", "PN", "CR", "TD", "SI", "SW", "NL", "BL", "TT", "AF", "AV", "SM"
};

// GLOBAL: SHH 0x119008d8
const char* s_vtxAttribSizeName[] =
{
	"H1", "H2", "H3", "H4", "F1", "F2", "F3", "F4", "B1", "B2",
	"B3", "B4", "S1", "S2", "S3", "S4", "DCB4N", "S2N", "S4N"
};
static TIDString s_vtxFormatName;































void TRndVtxFormat::Init() // FUNCTION: SHH 0x1105bb90 // FUNCTION: SHH360 0x828759f0
{
	s_vtxFormatCnt = 0;
	s_currentAttributeID = 0;
	s_numVtxAttributes = 0;
}



void TRndVtxFormat::ShutDown() // FUNCTION: SHH 0x1105bbc0 // FUNCTION: SHH360 0x82876a40
{
	for (unsigned int i = 0; i < s_vtxFormatCnt; ++i)
	{
		delete s_vtxFormatDB[i];
		s_vtxFormatDB[i] = 0;
	}
	s_vtxFormatCnt = 0;
	s_currentAttributeID = 0;
	s_numVtxAttributes = 0;
}




TRndVtxFormat::TRndVtxFormat() // FUNCTION: SHH 0x1105bc60 // FUNCTION: SHH360 0x82875a10
{
	m_refCount = 0;
	m_numVtxAttributes = 0;
	m_pVtxAttributes = 0;
#ifndef _XBOX
	unk1C = 0;
#endif
	InitPlatformSpecific();
}



TRndVtxFormat::TRndVtxFormat(unsigned short numAttributes) // FUNCTION: SHH 0x1105bce0 // FUNCTION: SHH360 0x82875a58
{
	m_refCount = 0;
	m_numVtxAttributes = numAttributes;
	m_pVtxAttributes = new TRndVtxAttribute[numAttributes];
#ifndef _XBOX
	unk1C = 0;
#endif
	InitPlatformSpecific();
}



TRndVtxFormat::~TRndVtxFormat() // FUNCTION: SHH 0x1105bd90 // FUNCTION: SHH360 0x82876808
{
	UnRegister(this);
	ShutdownPlatformSpecific();
	if (m_pVtxAttributes)
	{
		delete[] m_pVtxAttributes;
	}
#ifndef _XBOX
	Destroy(unk1C);
#endif
}





















// FUNCTION: SHH 0x1105beb0 static MakeVtxFormatName
static TIDString MakeVtxFormatName(const TRndVtxAttribute* pAttributes, int numAttributes)
{
	char name[512];
	name[0] = 0;
	while (numAttributes--)
	{
		StrCat(name, s_vtxAttribUsageName[pAttributes->m_usage]);
		if (pAttributes->m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			StrCat(name, s_vtxAttribSizeName[pAttributes->a.m_streamID]);
		}
		else
		{
			StrCat(name, s_vtxAttribSizeName[pAttributes->m_size]);
		}
		++pAttributes;
	}
	return TIDString(name);
}

TRndVtxFormat* TRndVtxFormat::MemoryImagePostLoad() // FUNCTION: SHH 0x1105be20 // FUNCTION: SHH360 0x82876858
{
	s_vtxFormatName = MakeVtxFormatName(m_pVtxAttributes, m_numVtxAttributes);
#ifdef _XBOX
	return Register(true, m_pVtxAttributes, m_numVtxAttributes);
#else
	return Register(true, m_pVtxAttributes, m_numVtxAttributes, true);
#endif
}






void TRndVtxFormat::Begin(unsigned short numAttributes) // FUNCTION: SHH 0x1105bf70 // FUNCTION: SHH360 0x82875b70
{
	s_numVtxAttributes = numAttributes;
	s_currentAttributeID = 0;
}






void TRndVtxFormat::Destroy(TRndVtxFormat* pVtxFormat) // FUNCTION: SHH 0x1105c040 // FUNCTION: SHH360 0x828769b0
{
	if (!pVtxFormat)
	{
		return;
	}
	if (Mem_DataIsInGlobalHeap(pVtxFormat))
	{
		return;
	}
	pVtxFormat->RemoveReference();
	if (!pVtxFormat->GetRefCount())
	{
		delete pVtxFormat;
	}
}


void TRndVtxFormat::UnRegister(TRndVtxFormat* pVtxFormat) // FUNCTION: SHH 0x1105c0d0 // FUNCTION: SHH360 0x82875b88
{
	for (unsigned int i = 0; i < MAX_REGISTERED_FORMATS; ++i)
	{
		if (pVtxFormat == s_vtxFormatDB[i])
		{
			for (unsigned int j = i; j < MAX_REGISTERED_FORMATS - 1; ++j)
			{
				s_vtxFormatDB[j] = s_vtxFormatDB[j + 1];
			}
			s_vtxFormatDB[MAX_REGISTERED_FORMATS - 1] = 0;
			--s_vtxFormatCnt;
			break;
		}
	}
}

#ifdef _XBOX
TRndVtxFormat* TRndVtxFormat::Register(bool createPlatformData, const TRndVtxAttribute* pAttributes, int numAttributes) // FUNCTION: SHH360 0x82875c30
#else
TRndVtxFormat* TRndVtxFormat::Register(bool createPlatformData, const TRndVtxAttribute* pAttributes, int numAttributes, bool streamOffsets) // FUNCTION: SHH 0x1105c160
#endif
{
	unsigned int lower = 0;
	unsigned int limit = s_vtxFormatCnt;
	unsigned int pos = 0;
	if (s_vtxFormatCnt)
	{
		TRndVtxFormat* curFormat;
		while (limit - lower)
		{
			unsigned int mid = (limit + lower) >> 1;
			curFormat = s_vtxFormatDB[mid];
			pos = mid;
			if (s_vtxFormatName == curFormat->m_name)
			{
				TRndVtxFormat* pFound = s_vtxFormatDB[mid];
				if (!pFound->m_platformSpecificHandle && createPlatformData)
				{
					pFound->ConvertToPlatformSpecific();
				}
				++pFound->m_refCount;
				return pFound;
			}
			if (s_vtxFormatName < curFormat->m_name)
				limit = mid;
			else
				lower = mid + 1;
		}
		if (s_vtxFormatDB[pos]->m_name < s_vtxFormatName)
			++pos;
		for (unsigned int i = s_vtxFormatCnt; i > pos; --i)
			s_vtxFormatDB[i] = s_vtxFormatDB[i - 1];
	}
	TTrivialMemoryPool::PushMemoryPool(0);
	TRndVtxFormat* pVtxFormat = new TRndVtxFormat((unsigned short)numAttributes);
#ifdef _XBOX
	ASSERT(pVtxFormat);
#else





	ASSERT(pVtxFormat);
	unsigned int stream0Count = 0;
	unsigned int stream0Inc = 1;
#endif
	pVtxFormat->m_name = s_vtxFormatName;
	for (unsigned short i = 0; i < numAttributes; ++i)
	{
		pVtxFormat->m_pVtxAttributes[i].m_usage = pAttributes[i].m_usage;
		if (pVtxFormat->m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			pVtxFormat->m_pVtxAttributes[i].a.m_streamID = pAttributes[i].a.m_streamID;
#ifndef _XBOX
			if (pAttributes[i].a.m_streamID > 0)
				stream0Inc = 0;
#endif
		}
		else
		{
			pVtxFormat->m_pVtxAttributes[i].m_size = pAttributes[i].m_size;
		}
#ifndef _XBOX
		stream0Count += stream0Inc;
#endif
	}
	if (createPlatformData)
		pVtxFormat->ConvertToPlatformSpecific();
	++pVtxFormat->m_refCount;
	s_vtxFormatDB[pos] = pVtxFormat;
	++s_vtxFormatCnt;
	TTrivialMemoryPool::PopMemoryPool();
#ifndef _XBOX
	if (streamOffsets && stream0Count < (unsigned int)numAttributes)
	{
		s_vtxFormatName = MakeVtxFormatName(pAttributes, stream0Count);
		pVtxFormat->unk1C = Register(createPlatformData, pAttributes, stream0Count, false);
	}
#endif
	return pVtxFormat;
}

TRndVtxFormat* TRndVtxFormat::LoadFromArchive(TArchive& archive, bool addToDB) // FUNCTION: SHH 0x1105c610 // FUNCTION: SHH360 0x82875eb0
{
	unsigned short numAttributes;
	archive << numAttributes;
	s_numVtxAttributes = numAttributes;
	for (unsigned short i = 0; i < numAttributes; ++i)
	{
		int usage;
		int attributeSize;
		archive << usage;
		archive << attributeSize;
		s_pVtxAttributes[i].m_usage = static_cast<TRndVtxAttributeUsage>(usage);
		if (s_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
			s_pVtxAttributes[i].a.m_streamID = static_cast<unsigned char>(attributeSize);
		else
			s_pVtxAttributes[i].m_size = static_cast<TRndVtxAttributeSize>(attributeSize);
	}
	TRndVtxFormat* pFormat = 0;
	if (addToDB)
	{
		s_vtxFormatName = MakeVtxFormatName(s_pVtxAttributes, s_numVtxAttributes);
#ifdef _XBOX
		pFormat = Register(true, s_pVtxAttributes, s_numVtxAttributes);
#else
		pFormat = Register(true, s_pVtxAttributes, s_numVtxAttributes, true);
#endif
	}
	return pFormat;
}
#ifdef _XBOX
void TRndVtxFormat::AddVtxAttribute(TRndVtxAttributeUsage usage, TRndVtxAttributeSize size) // FUNCTION: SHH360 0x82875fc0
{
	ASSERTMSG(s_numVtxAttributes, TString("Cannot set vertex attribute - attributes not allocated"));
	ASSERTMSG(s_currentAttributeID < s_numVtxAttributes, TString("Tried to add too many attributes"));
	s_pVtxAttributes[s_currentAttributeID].m_usage = usage;
	s_pVtxAttributes[s_currentAttributeID].m_size = size;
	++s_currentAttributeID;
}



void TRndVtxFormat::AddStreamDelimiter(unsigned short streamIdx) // FUNCTION: SHH360 0x828760f0
{
	ASSERTMSG(s_numVtxAttributes, TString("Cannot set vertex attribute - attributes not allocated"));
	ASSERTMSG(s_currentAttributeID < s_numVtxAttributes, TString("Tried to add too many attributes"));
	s_pVtxAttributes[s_currentAttributeID].m_usage = RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER;
	s_pVtxAttributes[s_currentAttributeID].a.m_streamID = static_cast<unsigned char>(streamIdx);
	s_pVtxAttributes[s_currentAttributeID].a.m_sizeBytes = 0;
	++s_currentAttributeID;
}
#else










void TRndVtxFormat::AddVtxAttribute(TRndVtxAttributeUsage usage, TRndVtxAttributeSize size) // FUNCTION: SHH 0x1105c750
{
	ASSERTMSG(s_numVtxAttributes, TString("Cannot set vertex attribute - attributes not allocated"));
	ASSERTMSG(s_currentAttributeID < s_numVtxAttributes, TString("Tried to add too many attributes"));
	s_pVtxAttributes[s_currentAttributeID].m_usage = usage;
	s_pVtxAttributes[s_currentAttributeID].m_size = size;
	++s_currentAttributeID;
}



void TRndVtxFormat::AddStreamDelimiter(unsigned short streamIdx) // FUNCTION: SHH 0x1105c910
{
	ASSERTMSG(s_numVtxAttributes, TString("Cannot set vertex attribute - attributes not allocated"));
	ASSERTMSG(s_currentAttributeID < s_numVtxAttributes, TString("Tried to add too many attributes"));
	s_pVtxAttributes[s_currentAttributeID].m_usage = RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER;
	s_pVtxAttributes[s_currentAttributeID].a.m_streamID = static_cast<unsigned char>(streamIdx);
	s_pVtxAttributes[s_currentAttributeID].a.m_sizeBytes = 0;
	++s_currentAttributeID;
}
#endif





































unsigned short TRndVtxFormat::CalculateVtxSizeForStream(unsigned short streamIdx) // FUNCTION: SHH 0x1105cae0 // FUNCTION: SHH360 0x82876228
{
	unsigned short vtxSize = 0;
	unsigned short delimiterIdx = 0;
	for (; delimiterIdx < m_numVtxAttributes; ++delimiterIdx)
	{
		if (m_pVtxAttributes[delimiterIdx].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER && m_pVtxAttributes[delimiterIdx].a.m_streamID == streamIdx)
		{
			break;
		}
	}
	unsigned short attribIdx = delimiterIdx + 1;
	while (attribIdx < m_numVtxAttributes && m_pVtxAttributes[attribIdx].m_usage != RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
	{
		vtxSize += m_pVtxAttributes[attribIdx].GetByteLengthOfVtxAttributeSize();
		++attribIdx;
	}
	m_pVtxAttributes[delimiterIdx].a.m_sizeBytes = static_cast<unsigned char>(vtxSize);
	return vtxSize;
}















bool TRndVtxFormat::StreamContainsSkinningMatrices(unsigned short streamIdx) // FUNCTION: SHH 0x1105cbc0 // FUNCTION: SHH360 0x828762f0
{
	unsigned short currentStream = 0;
	bool bContainsMatrices = false;
	for (unsigned int i = 0; i < m_numVtxAttributes; ++i)
	{
		if (m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			if (currentStream == streamIdx && m_pVtxAttributes[i + 1].m_usage == RND_VTXATTRIBUTEUSAGE_SKINNINGMATRICES)
			{
				bContainsMatrices = true;
				break;
			}
			++currentStream;
		}
	}
	return bContainsMatrices;
}







unsigned int TRndVtxFormat::GetByteOffsetForUsage(TRndVtxAttributeUsage usage, unsigned short streamID, unsigned short ordinal) const // FUNCTION: SHH 0x1105cc40 // FUNCTION: SHH360 0x82876360
{
	unsigned int i = 0;
	unsigned int usageCount = 0;
	for (i = 0; i < m_numVtxAttributes; ++i)
	{
		if (m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER && m_pVtxAttributes[i].a.m_streamID == streamID)
		{
			break;
		}
		else if (m_pVtxAttributes[i].m_usage == usage)
		{
			++usageCount;
		}
	}
	++i;
	unsigned int offset = 0;
	for (; i < m_numVtxAttributes; ++i)
	{
		if (m_pVtxAttributes[i].m_usage == usage)
		{
			if (usageCount == ordinal)
			{
				return offset;
			}
			else
			{
				++usageCount;
			}
		}
		else if (m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			return -1;
		}
		offset += m_pVtxAttributes[i].GetByteLengthOfVtxAttributeSize();
	}
	return -1;
}







unsigned int TRndVtxFormat::GetByteOffsetForUsageLastOrdinal(TRndVtxAttributeUsage usage, unsigned int& lastOrdinalCount, unsigned short streamID) const // FUNCTION: SHH 0x1105cd50 // FUNCTION: SHH360 0x82876448
{
	unsigned int i = 0;
	unsigned int usageCount = 0;
	for (i = 0; i < m_numVtxAttributes; ++i)
	{
		if (m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER && m_pVtxAttributes[i].a.m_streamID == streamID)
		{
			break;
		}
		else if (m_pVtxAttributes[i].m_usage == usage)
		{
			++usageCount;
		}
	}
	++i;
	unsigned int lastOffset = -1;
	unsigned int offset = 0;
	for (; i < m_numVtxAttributes; ++i)
	{
		if (m_pVtxAttributes[i].m_usage == usage)
		{
			lastOffset = offset;
			++usageCount;
		}
		else if (m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			break;
		}
		offset += m_pVtxAttributes[i].GetByteLengthOfVtxAttributeSize();
	}
	if (lastOffset != static_cast<unsigned int>(-1))
	{
		lastOrdinalCount = usageCount - 1;
	}
	return lastOffset;
}











TRndVtxFormat* TRndVtxFormat::CreateStaticVtxFormat(const TRndVtxFormat* pSrcVtxFormat) // FUNCTION: SHH 0x1105ce70 // FUNCTION: SHH360 0x82876528
{
	s_numVtxAttributes = static_cast<unsigned short>(pSrcVtxFormat->m_numVtxAttributes + 2);
	unsigned short i = 0;
	for (i = 0; i < pSrcVtxFormat->m_numVtxAttributes; ++i)
	{
		s_pVtxAttributes[i].m_usage = pSrcVtxFormat->m_pVtxAttributes[i].m_usage;
		if (s_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			s_pVtxAttributes[i].a.m_streamID = pSrcVtxFormat->m_pVtxAttributes[i].a.m_streamID;
		}
		else
		{
			s_pVtxAttributes[i].m_size = pSrcVtxFormat->m_pVtxAttributes[i].m_size;
		}
	}
	s_pVtxAttributes[i].m_usage = RND_VTXATTRIBUTEUSAGE_COLOR;
	s_pVtxAttributes[i].m_size = RND_VTXATTRIBUTESIZE_D3DCOLOR;
	s_pVtxAttributes[i + 1].m_usage = RND_VTXATTRIBUTEUSAGE_NORMAL;
	s_pVtxAttributes[i + 1].m_size = RND_VTXATTRIBUTESIZE_BYTE_4;
	TRndVtxFormat* pFormat = 0;
	s_vtxFormatName = MakeVtxFormatName(s_pVtxAttributes, s_numVtxAttributes);
#ifdef _XBOX
	pFormat = Register(true, s_pVtxAttributes, s_numVtxAttributes);
#else
	pFormat = Register(true, s_pVtxAttributes, s_numVtxAttributes, true);
#endif
	return pFormat;
}



























TRndVtxFormat* TRndVtxFormat::CreateStaticLightmappedVtxFormat(const TRndVtxFormat* pSrcVtxFormat) // FUNCTION: SHH 0x1105cfe0 // FUNCTION: SHH360 0x82876620
{
	s_numVtxAttributes = static_cast<unsigned short>(pSrcVtxFormat->m_numVtxAttributes + 1);
	unsigned short i = 0;
	for (i = 0; i < pSrcVtxFormat->m_numVtxAttributes; ++i)
	{
		s_pVtxAttributes[i].m_usage = pSrcVtxFormat->m_pVtxAttributes[i].m_usage;
		if (s_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			s_pVtxAttributes[i].a.m_streamID = pSrcVtxFormat->m_pVtxAttributes[i].a.m_streamID;
		}
		else
		{
			s_pVtxAttributes[i].m_size = pSrcVtxFormat->m_pVtxAttributes[i].m_size;
		}
	}
	s_pVtxAttributes[i].m_usage = RND_VTXATTRIBUTEUSAGE_TEXCOORD;
	s_pVtxAttributes[i].m_size = RND_VTXATTRIBUTESIZE_FLOAT32_2;
	TRndVtxFormat* pFormat = 0;
	s_vtxFormatName = MakeVtxFormatName(s_pVtxAttributes, s_numVtxAttributes);
#ifdef _XBOX
	pFormat = Register(true, s_pVtxAttributes, s_numVtxAttributes);
#else
	pFormat = Register(true, s_pVtxAttributes, s_numVtxAttributes, true);
#endif
	return pFormat;
}

























TRndVtxFormat* TRndVtxFormat::CreateSkinnedVtxFormat(const TRndVtxFormat* pSrcVtxFormat) // FUNCTION: SHH 0x1105d130 // FUNCTION: SHH360 0x82876710
{
	s_numVtxAttributes = static_cast<unsigned short>(pSrcVtxFormat->m_numVtxAttributes + 2);
	unsigned short i = 0;
	for (i = 0; i < pSrcVtxFormat->m_numVtxAttributes; ++i)
	{
		s_pVtxAttributes[i].m_usage = pSrcVtxFormat->m_pVtxAttributes[i].m_usage;
		if (s_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			s_pVtxAttributes[i].a.m_streamID = pSrcVtxFormat->m_pVtxAttributes[i].a.m_streamID;
		}
		else
		{
			s_pVtxAttributes[i].m_size = pSrcVtxFormat->m_pVtxAttributes[i].m_size;
		}
	}
	s_pVtxAttributes[i].m_usage = RND_VTXATTRIBUTEUSAGE_SKINNINGINDICES;
	s_pVtxAttributes[i].m_size = RND_VTXATTRIBUTESIZE_FLOAT32_4;
	s_pVtxAttributes[i + 1].m_usage = RND_VTXATTRIBUTEUSAGE_SKINNINGWEIGHTS;
	s_pVtxAttributes[i + 1].m_size = RND_VTXATTRIBUTESIZE_FLOAT32_4;
	TRndVtxFormat* pFormat = 0;
	s_vtxFormatName = MakeVtxFormatName(s_pVtxAttributes, s_numVtxAttributes);
#ifdef _XBOX
	pFormat = Register(true, s_pVtxAttributes, s_numVtxAttributes);
#else
	pFormat = Register(true, s_pVtxAttributes, s_numVtxAttributes, true);
#endif
	return pFormat;
}
























#ifdef _XBOX
TRndVtxFormat* TRndVtxFormat::EndAndRegister(bool createPlatformData) // FUNCTION: SHH360 0x828768c0
#else
TRndVtxFormat* TRndVtxFormat::EndAndRegister(bool createPlatformData, bool streamOffsets) // FUNCTION: SHH 0x1105bf90
#endif
{
	Mem_PushCategory("VtxFormat", MEMORYGROUP_RENDERER_SYSTEM);
	s_vtxFormatName = MakeVtxFormatName(s_pVtxAttributes, s_numVtxAttributes);
#ifdef _XBOX
	TRndVtxFormat* pFormat = Register(createPlatformData, s_pVtxAttributes, s_numVtxAttributes);
#else
	TRndVtxFormat* pFormat = Register(createPlatformData, s_pVtxAttributes, s_numVtxAttributes, streamOffsets);
#endif
	Mem_PopCategory("VtxFormat");
	return pFormat;
}



// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82876940 ??_GTRndVtxFormat@@AAAPAXI@Z
