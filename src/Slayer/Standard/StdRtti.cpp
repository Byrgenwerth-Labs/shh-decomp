// StdRtti.cpp -- compare the PC engine's type identifiers.
// flags: /O2 /Ob2
#include "StdRTTI.h"
#include "StdMem_Helper.h"





























































TTypeInfoPrim::TTypeInfoPrim() // FUNCTION: SHH 0x10cacb00 // FUNCTION: SHH360 0x82c3c578
#ifdef _XBOX
	: m_nID(0)
#else
	: unk0(0), unk4(0), m_nID(0)
#endif
{
}
TTypeInfoPrim::TTypeInfoPrim(const TTypeInfoPrim& aTypeInfo) // FUNCTION: SHH 0x10cacb10 // FUNCTION: SHH360 0x82c3c588
#ifdef _XBOX
	: m_nID(aTypeInfo.m_nID)
#else
	: unk0(aTypeInfo.unk0), unk4(aTypeInfo.unk4), m_nID(aTypeInfo.m_nID)
#endif
{
}
#ifdef _XBOX
TTypeInfoPrim::TTypeInfoPrim(unsigned char* nID) // FUNCTION: SHH360 0x82c3c598
	: m_nID(nID)
#else
TTypeInfoPrim::TTypeInfoPrim(const char* name, unsigned int length, unsigned char* nID) // FUNCTION: SHH 0x10cacb30
	: unk0(name), unk4(length), m_nID(nID)
#endif
{
}
bool TTypeInfoPrim::operator==(const TTypeInfoPrim& aTypeInfo) const // FUNCTION: SHH 0x10cacb50 // FUNCTION: SHH360 0x82c3c5a0
{
#ifdef _XBOX
	return m_nID == aTypeInfo.m_nID;
#else
	bool bEqual = false;
	if (m_nID && aTypeInfo.m_nID == m_nID)
	{
		bEqual = true;
	}
	else if (aTypeInfo.unk4 == unk4)
	{
		if (aTypeInfo.unk0)
		{
			if (unk0 && StrCmp(aTypeInfo.unk0, unk0) == 0)
			{
				bEqual = true;
			}
		}
		else if (!unk0)
		{
			bEqual = true;
		}
	}
	return bEqual;
#endif
}
bool TTypeInfoPrim::operator!=(const TTypeInfoPrim& aTypeInfo) const // FUNCTION: SHH 0x10cacbb0 // FUNCTION: SHH360 0x82c3c5b8
{
	return !(*this == aTypeInfo);
}
bool TTypeInfoPrim::operator<(const TTypeInfoPrim& aTypeInfo) const // FUNCTION: SHH 0x10cacc10 // FUNCTION: SHH360 0x82c3c5d8
{
#ifdef _XBOX
	return m_nID < aTypeInfo.m_nID;
#else
	int diff = unk0 - aTypeInfo.unk0;
	return diff < 0 || (diff == 0 && m_nID - aTypeInfo.m_nID < 0);
#endif
}
