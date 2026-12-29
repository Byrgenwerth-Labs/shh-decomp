// TXMLPropertyLinks.cpp -- linked XML properties and node serialization.
#include "TXMLPropertyLinks.h"
#include "StdArchive.h"
#include "StdDynArray.hpp"
#include "StdMem_Helper.h"

// GLOBAL: SHH 0x11de52d1
bool TXMLPropNodeLink::sm_bAttrsOnSeparateLines;











TXMLPropNodeLink::~TXMLPropNodeLink() // FUNCTION: SHH 0x10cb3320 // FUNCTION: SHH360 0x827dcdf8
{
	TXMLPropNodeLink* pChild = m_pChild;
	while (pChild)
	{
		TXMLPropNodeLink* pNext = pChild->m_pSibling;
		delete pChild;
		pChild = pNext;
	}
	delete m_pValue;
	for (int i = 0; i < m_attrList.Length(); ++i)
		delete m_attrList[i];
	m_attrList.Clear();
}

static void L_WriteString(TArchive& archive, const char* str) // FUNCTION: SHH 0x10cb3890 static L_WriteString // FUNCTION: SHH360 0x827dc630 static L_WriteString
{
	for (const char* p = str; *p; ++p)
	{
		archive << const_cast<char&>(*p);
	}
}

void TXMLPropNodeLink::Serialize(TArchive& archive, int indent) // FUNCTION: SHH 0x10cb34a0 // FUNCTION: SHH360 0x827dc8e0
{
	if (!archive.IsReading())
	{
		TString buf;
		TString indentString;
		TString attrIndentString;

		for (int tab = 0; tab < indent; ++tab)
		{
			indentString.Append('\t');
		}
		L_WriteString(archive, *indentString);
		buf.Set("<%s", *m_name);
		L_WriteString(archive, *buf);
		int numAttrs = m_attrList.Length();
		bool bMultilineAttrs = sm_bAttrsOnSeparateLines && numAttrs > 0;

		if (bMultilineAttrs)
		{
			L_WriteString(archive, "\n");
			for (int tab = 0; tab <= indent; ++tab)
			{
				attrIndentString.Append('\t');
			}
			for (int i = 0; i < numAttrs; ++i)
			{
				buf.Set("%s%s=\"%s\"\n", *attrIndentString,
					*m_attrList[i]->GetName(), *m_attrList[i]->GetValue());
				L_WriteString(archive, *buf);
			}
		}
		else
		{
			for (int i = 0; i < numAttrs; ++i)
			{
				buf.Set(" %s=\"%s\"", *m_attrList[i]->GetName(), *m_attrList[i]->GetValue());
				L_WriteString(archive, *buf);
			}
		}

		if (m_pChild)
		{
			if (bMultilineAttrs)
			{
				buf.Set("%s>\n", *attrIndentString);
				L_WriteString(archive, *buf);
			}
			else
			{
				L_WriteString(archive, ">\n");
			}
			for (TXMLPropNodeLink* pScan = m_pChild; pScan; pScan = pScan->m_pSibling)
			{
				pScan->Serialize(archive, indent + 1);
			}
			L_WriteString(archive, *indentString);
			buf.Set("</%s>\n", *m_name);
			L_WriteString(archive, *buf);
		}
		else
		{
			if (bMultilineAttrs)
			{
				L_WriteString(archive, *indentString);
			}
			if (m_pValue)
			{
				L_WriteString(archive, ">");
				L_WriteString(archive, *m_pValue->GetValue());
				buf.Set("</%s>\n", *m_name);
				L_WriteString(archive, *buf);
			}
			else
			{
				L_WriteString(archive, "/>\n");
			}
		}
	}
}



bool TXMLPropNodeLink::MeetsCriteria(const char* name, const char* selectAttrValue, const char* selectAttrName) const // FUNCTION: SHH 0x10cb38d0 // FUNCTION: SHH360 0x827dcd28
{
	if (StrICmp(name, *m_name) != 0)
		return false;

	if (selectAttrValue && selectAttrName)
	{
		TXMLPropAttrLink* pAttr = FindAttr(selectAttrName);
		if (pAttr)
			return StrCmp(*pAttr->GetValue(), selectAttrValue) == 0;
		return false;
	}
	return true;
}





TXMLPropAttrLink* TXMLPropNodeLink::FindAttr(const char* name) const // FUNCTION: SHH 0x10cb3950 // FUNCTION: SHH360 0x827dc7f0
{
	for (TXMLPropAttrLink* const* it = m_attrList.Begin(); it != m_attrList.End(); ++it)
	{
		if (StrICmp(*(*it)->GetName(), name) == 0)
			return *it;
	}
	return 0;
}





const TXMLPropNodeLink* TXMLPropNodeLink::GetSibling(const char* name) const // FUNCTION: SHH 0x10cb39d0 // FUNCTION: SHH360 0x827dc870
{
	for (const TXMLPropNodeLink* pSibling = m_pSibling; pSibling; pSibling = pSibling->m_pSibling)
	{
		if (StrICmp(*pSibling->m_name, name) == 0)
			return pSibling;
	}
	return 0;
}

// FUNCTION: SHH 0x10cb3be0 ?Clear@?$TArray@PAUTXMLPropAttrLink@@@@QAEXXZ // FUNCTION: SHH360 0x827dcdb0
// FUNCTION: SHH 0x10cb3c60 ?At@?$TArray@PAUTXMLPropAttrLink@@@@QAEAAPAUTXMLPropAttrLink@@H@Z // FUNCTION: SHH360 0x827dc6b8
// FUNCTION: SHH360 0x827dc5e8 ?GetName@TXMLPropAttrLink@@QBAABUTString@@XZ
// FUNCTION: SHH360 0x827dc5f0 ??1TXMLPropValueLink@@QAA@XZ
// FUNCTION: SHH360 0x827dc5f8 ??1TXMLPropAttrLink@@QAA@XZ
// FUNCTION: SHH360 0x827dc698 ?Begin@?$TArray@PAUTXMLPropAttrLink@@@@QBAPBQAUTXMLPropAttrLink@@XZ
// FUNCTION: SHH360 0x827dc6a0 ?End@?$TArray@PAUTXMLPropAttrLink@@@@QBAPBQAUTXMLPropAttrLink@@XZ
// FUNCTION: SHH360 0x827dc740 ??_GTXMLPropValueLink@@QAAPAXI@Z
// FUNCTION: SHH360 0x827dc790 ??_GTXMLPropAttrLink@@QAAPAXI@Z
// FUNCTION: SHH360 0x827dc8d8 ??A?$TArray@PAUTXMLPropAttrLink@@@@QAAAAPAUTXMLPropAttrLink@@H@Z
