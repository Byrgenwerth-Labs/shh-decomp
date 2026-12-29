// flags: /O2 /Ob2
#include "MXML.h"
#include "StdAssert.h"
#include "StdDynArray.hpp"
#include "StdFile.h"
#include "StdFileName.h"






CXMLTree::CXMLTree() : m_pParent(0), m_nChildID(0), m_nLevel(0), m_bConvertToSpaces(true) // FUNCTION: SHH 0x10cb7140 // FUNCTION: SHH360 0x827e3b78
{
	m_data.tag = "CollectiveSlayEd"; m_data.value = "";
}

CXMLTree::~CXMLTree() // FUNCTION: SHH 0x10cb75e0 // STUB: SHH360 0x827e4170
{
	RemoveChildren();
}

CXMLTree::CXMLTree(const CXMLTree& xmltree) // FUNCTION: SHH 0x10cb85b0 // FUNCTION: SHH360 0x827e5248
{
	CopyTree(xmltree);
}

CXMLTree& CXMLTree::operator=(const CXMLTree& aXMLTree) // FUNCTION: SHH 0x10cb53c0 // FUNCTION: SHH360 0x827e1df0
{
	CopyTree(aXMLTree);
	return *this;
}

void CXMLTree::CopyTree(const CXMLTree& aXMLTree) // FUNCTION: SHH 0x10cb84f0 // STUB: SHH360 0x827e50c8
{
	m_data.tag = aXMLTree.m_data.tag;
	m_data.value = aXMLTree.m_data.value;
	m_pParent = aXMLTree.m_pParent;
	m_nLevel = aXMLTree.m_nLevel;
	m_nChildID = aXMLTree.m_nChildID;
	m_bConvertToSpaces = aXMLTree.m_bConvertToSpaces;
	RemoveChildren();
	for (int i = 0, nCount = aXMLTree.m_node.Length(); i < nCount; ++i)
	{
		m_node.Push(aXMLTree.m_node[i]);

		m_node.Back().m_pParent = this;
	}

	m_Schemas = aXMLTree.m_Schemas;

}
bool CXMLTree::IsConvertToSpacesEnabled() // FUNCTION: SHH 0x10cb53e0 // FUNCTION: SHH360 0x827e1e20
{
	return m_pParent ? m_pParent->IsConvertToSpacesEnabled() : m_bConvertToSpaces;
}

void CXMLTree::EnableConvertToSpaces(bool bEnable) // FUNCTION: SHH 0x10cb5400 // FUNCTION: SHH360 0x827e1e40
{
	ASSERT(!m_pParent);
	m_bConvertToSpaces = bEnable;
}

void CXMLTree::ToSpaces(char* pszString) // FUNCTION: SHH 0x10cb5460 // FUNCTION: SHH360 0x827e1ea0
{
	ASSERT(pszString);

	if (IsConvertToSpacesEnabled() && *pszString)
	{
		char* p = pszString;
		do
		{
			if (*p == '_')
				*p = ' ';
			++p;
		} while (*p);
	}
}

void CXMLTree::ToUnderscores(char* pszString) // FUNCTION: SHH 0x10cb54e0 // FUNCTION: SHH360 0x827e1f50
{
	ASSERT(pszString);
	if (*pszString)
	{
		char* p = pszString;
		do {
			if (*p == ' ')
				*p = '_';
			++p;
		} while (*p);
	}
}
void CXMLTree::SetKey(const char* pszKey) // FUNCTION: SHH 0x10cb5540 // FUNCTION: SHH360 0x827e1fd0
{
	if (pszKey && *pszKey)
	{
		char* pszString = new char[StrLen(pszKey) + 1];

		StrCpy(pszString, pszKey);
		ToUnderscores(pszString);

		m_data.tag = pszString;
		delete[] pszString;
	}
	else
	{
		m_data.tag = "New_Key";
	}
}

TString CXMLTree::GetKey() // FUNCTION: SHH 0x10cb5da0 // FUNCTION: SHH360 0x827e2830
{
	TString sKey;
	char* pszString = new char[m_data.tag.Length() + 1];

	StrCpy(pszString, *m_data.tag);
	ToSpaces(pszString);
	sKey = TString(pszString);
	delete[] pszString;
	return sKey;
}





bool CXMLTree::IsKey(const char* pszCompareKey) // FUNCTION: SHH 0x10cb5e90 // FUNCTION: SHH360 0x827e28b8
{
	bool bReturn = false;
	TString strKey(m_data.tag);
	strKey.ReplaceCharacter('_', ' ');
	if (StrCmp(*m_data.tag, pszCompareKey) == 0 || StrCmp(*strKey, pszCompareKey) == 0)
		bReturn = true;
	return bReturn;
}





void CXMLTree::RemoveChildren() // FUNCTION: SHH 0x10cb7250 // STUB: SHH360 0x827e3c50
{
	if (m_node.Length() > 0)
		m_node.Clear();
}



bool CXMLTree::RemoveChild(int nChild) // FUNCTION: SHH 0x10cb7690 // FUNCTION: SHH360 0x827e41f0
{
	if (nChild >= 0 && m_node.Length())
	{
		// Retail reports success even when Remove rejects an index past the last child.
		m_node.Remove(nChild);
		return true;
	}
	return false;
}
CXMLTree* CXMLTree::FindChildKey(const char* pszKey) // FUNCTION: SHH 0x10cb7270 // FUNCTION: SHH360 0x827e3c80
{
	return GetChild(HasChildKey(pszKey));
}

CXMLTree* CXMLTree::FindDescendentKey(const char* pszKey, bool bDepthFirst) // FUNCTION: SHH 0x10cb72b0 // FUNCTION: SHH360 0x827e3ce8
{
	CXMLTree* pNode = 0;

	if (bDepthFirst)
	{

		for (int i = 0; i < m_node.Length(); ++i)
		{
			if (m_node[i].IsKey(pszKey))
			{
				pNode = &m_node[i];
				break;
			}
			pNode = m_node[i].FindDescendentKey(pszKey, bDepthFirst);
			if (pNode)
				break;
		}
	}
	else
	{

		pNode = FindChildKey(pszKey);

		if (!pNode)
		{
			for (int i = 0; i < m_node.Length(); ++i)
			{
#ifdef _XBOX
				pNode = m_node[i].FindDescendentKey(pszKey, bDepthFirst);
#else
				pNode = m_node[i].FindDescendentKey(pszKey, false);
#endif
				if (pNode)
					break;
			}
		}
	}

	return pNode;
}

CXMLTree* CXMLTree::FindKey(const char* pszKey, bool bDepthFirst) // FUNCTION: SHH 0x10cb73a0 // FUNCTION: SHH360 0x827e3ea0
{
	return IsKey(pszKey) ? this : FindDescendentKey(pszKey, bDepthFirst);
}

CXMLTree* CXMLTree::FindKeyPath(const char* pszKeyPath) // FUNCTION: SHH 0x10cb76d0 // FUNCTION: SHH360 0x827e4240
{
	CXMLTree* pParent = this;
	CXMLTree* pNode = 0;
	TString strKeyPath(pszKeyPath);
	TArray<TString> aPathArray;
	strKeyPath.GetDelimited(aPathArray, '/', true);

	for (int i = 0, nCount = aPathArray.Length(); i < nCount; ++i)
	{
		pNode = pParent->FindChildKey(*aPathArray.At(i));
		if (!pNode)
			break;
		pParent = pNode;
	}
	return pNode;
}






CXMLTree* CXMLTree::Add(const char* pszKey) // FUNCTION: SHH 0x10cb8430 // STUB: SHH360 0x827e4f88
{
	CXMLTree* pNode = FindChildKey(pszKey);
	if (!pNode)
		pNode = Push(pszKey, 0);
	return pNode;
}





CXMLTree* CXMLTree::Push(const char* pszKey, const char* pszValue) // FUNCTION: SHH 0x10cb7c70 // STUB: SHH360 0x827e47d8
{
	CXMLTree node;
	node.m_pParent = this;
	node.m_nLevel = m_nLevel + 1;
	node.m_nChildID = m_node.Length();
	m_node.Add(node);

	CXMLTree* pNode = &m_node.At(m_node.Length() - 1);
	pNode->SetKey(pszKey);
	if (pszValue)
		pNode->SetValue(pszValue);
	else
		pNode->SetValue("");
	return pNode;
}











CXMLTree* CXMLTree::Pop() // FUNCTION: SHH 0x10cb7800 // FUNCTION: SHH360 0x827e4390
{
	CXMLTree* pParent = m_pParent;
	int nChild = m_nChildID;
	if (nChild < 0 || nChild >= pParent->m_node.Length())
		return 0;

	pParent->m_node.Remove(nChild);
	return pParent;
}




int CXMLTree::ChildCount() // FUNCTION: SHH 0x10cb5f40 // FUNCTION: SHH360 0x827e2930
{
	return m_node.Length();
}

CXMLTree* CXMLTree::GetChild(int nIndex) // FUNCTION: SHH 0x10cb61c0 // FUNCTION: SHH360 0x827e2bb8
{
	return nIndex >= 0 && nIndex < m_node.Length() ? &m_node.At(nIndex) : 0;
}

bool CXMLTree::IsParentKey(const char* pszParentKey) // FUNCTION: SHH 0x10cb5f50 // FUNCTION: SHH360 0x827e2938
{
	bool bReturn = false;


	if (m_pParent && m_pParent->IsKey(pszParentKey))
		bReturn = true;

	return bReturn;
}






int CXMLTree::HasChildKey(const char* pszChildKey) // FUNCTION: SHH 0x10cb61f0 // FUNCTION: SHH360 0x827e2be0
{
	int result = -1;
	int nCount = m_node.Length();
	for (int i = 0; i < nCount; ++i)
	{
		if (m_node[i].IsKey(pszChildKey))
		{
			result = i;
			break;
		}
	}

	return result;
}

void CXMLTree::BindToSchema(const char* pszURI, const char* pszXSDFile, const char* pszNamespaceQualifier) // FUNCTION: SHH 0x10cb7d50 // FUNCTION: SHH360 0x827e4870
{
	m_Schemas.Add(MXMLSchemaSpecifier(pszURI, pszXSDFile, pszNamespaceQualifier));
}

TString CXMLTree::CreateSchemasString() // FUNCTION: SHH 0x10cb6250 // FUNCTION: SHH360 0x827e2d00
{
	TString strThis;

	for (TArray<MXMLSchemaSpecifier>::iterator schema = m_Schemas.Begin(); schema != m_Schemas.End(); ++schema)
	{
		TString strSchema;
		if (schema->GetNamespaceQualifier().IsEmpty())
		{
			strSchema.Set("xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns=\"%s\" xsi:schemaLocation=\"%s %s\" ",
				*schema->GetURI(), *schema->GetURI(), *schema->GetXSD());
		}
		else
		{
			strSchema.Set("xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:%s=\"%s\" xsi:schemaLocation=\"%s %s\" ",
				*schema->GetNamespaceQualifier(), *schema->GetURI(), *schema->GetURI(), *schema->GetXSD());
		}

		strThis += strSchema;
	}
	return strThis;
}



bool CXMLTree::SaveNode(const TStdFileHandle*& fileHandle, int nLevel) // FUNCTION: SHH 0x10cb6510 // STUB: SHH360 0x827e2eb0
{

	bool bReturn = false;
	m_data.tag.Length(); // R36: The original queries the key length but discards it.


	TString strTabs;

	for (int i = 0; i < nLevel; ++i)
	{
		strTabs += "\t";
	}
	TString strSchema = CreateSchemasString();

	TString strTagBegin;

	if (strSchema.IsEmpty())

		strTagBegin.Set("%s<%s>", *strTabs, *m_data.tag);
	else
		strTagBegin.Set("%s<%s %s>", *strTabs, *m_data.tag, *strSchema);

	StdFile::Serialize(fileHandle, strTagBegin.Length(), const_cast<char*>(*strTagBegin));

	if (StdFile::GetError(fileHandle) == 0)
	{
		char pszLineBreak[2] = { '\r', '\n' };

		bool bSuccess = false;



		if (m_node.Length() > 0)
		{
			StdFile::Serialize(fileHandle, sizeof(pszLineBreak), pszLineBreak);
			if (StdFile::GetError(fileHandle) == 0)
			{
				bSuccess = true;

				for (int i = 0, nCount = m_node.Length(); i < nCount; ++i)
				{
					if (!m_node[i].SaveNode(fileHandle, nLevel + 1))
					{
						bSuccess = false;
						break;
					}
				}
			}
		}
		else
		{
			StdFile::Serialize(fileHandle, m_data.value.Length(), const_cast<char*>(*m_data.value));
			bSuccess = StdFile::GetError(fileHandle) == 0;
		}

		if (bSuccess)
		{

			TString strTagEnd;

			if (m_node.Length() <= 0)
			{
				strTagEnd.Set("</%s>", *m_data.tag);
			}
			else
			{
				strTagEnd.Set("%s</%s>", *strTabs, *m_data.tag);
			}

			StdFile::Serialize(fileHandle, strTagEnd.Length(), const_cast<char*>(*strTagEnd));
			if (StdFile::GetError(fileHandle) == 0)
			{
				StdFile::Serialize(fileHandle, sizeof(pszLineBreak), pszLineBreak);
				if (StdFile::GetError(fileHandle) == 0)
				{
					bReturn = true;
				}
			}
		}
	}

	return bReturn;
}







MXML::MXML() : m_pNode(0), m_pFile(0), m_nFilePos(0), m_nTextLength(0), m_nFileSize(0) // FUNCTION: SHH 0x10cb7840 // FUNCTION: SHH360 0x827e43f8
{
}

MXML::~MXML() // FUNCTION: SHH 0x10cb7870 // STUB: SHH360 0x827e4440
{
	if (m_pFile)
		delete[] m_pFile;
	m_pFile = 0;
}

unsigned int MXML::SeekChar(char aCharacter, unsigned int startPos) // FUNCTION: SHH 0x10cb55d0 // STUB: SHH360 0x827e2068
{
	bool bFound = false;
	unsigned int nPos;

	for (nPos = startPos; nPos < m_nFileSize; ++nPos)
	{
		if (m_pFile[nPos] == aCharacter) {
			bFound = true;
			break;
		}
	}
	if (!bFound) return -1;
	return nPos;
}

int MXML::SeekAlphaChar(unsigned int startPos) // FUNCTION: SHH 0x10cb5600 // STUB: SHH360 0x827e20c8
{
	for (unsigned int nPos = startPos; nPos < m_nFileSize; ++nPos)
	{
		if (m_pFile[nPos] > ' ' && m_pFile[nPos] < '{')
		{
			if (m_pFile[nPos] == '<')
				return -1;
			return nPos;
		}
	}
	return -1;
}








ETokenType MXML::ReadToken() // FUNCTION: SHH 0x10cb5650 // STUB: SHH360 0x827e2148
{

	ETokenType token = TokenError;
	unsigned int startPos = SeekChar('<', m_nFilePos);
	unsigned int endPos = SeekChar('>', startPos);

	m_nTextLength = endPos - startPos - 1;
	if (m_nTextLength > 0)
	{
		m_nFilePos = startPos + 1;
		switch (m_pFile[startPos + 1])
		{
		case '!':
			token = TokenComment;
			break;
		case '/':
			token = TokenEnd;
			break;
		case '?':
			token = TokenID;
			break;
		default:
			// Retail skips self-closing tags through the comment path.
			token = m_pFile[endPos - 1] == '/' ? TokenComment : TokenBegin;
			break;
		}
	}

	return token;
}
























int MXML::ReadValue(unsigned int startPos) // FUNCTION: SHH 0x10cb5710 // STUB: SHH360 0x827e2248
{
	int endPos = static_cast<int>(SeekChar('<', startPos));
	int valuePos = SeekAlphaChar(startPos);

	m_nTextLength = 0;


	if (endPos > valuePos && valuePos != -1)
	{
		m_nTextLength = endPos - valuePos;
		if (m_nTextLength > 0)
			return valuePos;
	}
	return -1;
}

bool MXML::ReadNodes() // FUNCTION: SHH 0x10cb7dd0 // STUB: SHH360 0x827e48f8
{

	int nLevel = 0;
	// Retail constructs this pair of strings for the duration of the parse.
	TXMLData xmlData;
	m_pNode = &m_XMLTree;
	bool bReadRoot = false;
	m_nTextLength = 0;

	ETokenType token;
	do
	{
		if (nLevel < 0)
			break;
		token = ReadToken();
		if (token == TokenBegin)
		{
			// The first opening tag names the existing root.
			ASSERT(m_pNode);
			if (bReadRoot)
				m_pNode = m_pNode->Push(0, 0);
			else
				m_pNode = &m_XMLTree;
			bReadRoot = true;

			char* pszKey = new char[m_nTextLength + 1];
			MemSet(pszKey, 0, m_nTextLength);
			MemCpy(pszKey, m_pFile + m_nFilePos, m_nTextLength);
			pszKey[m_nTextLength] = 0;
			m_pNode->SetKey(pszKey);
			delete[] pszKey;
			m_nFilePos += m_nTextLength;

			int nValue = ReadValue(m_nFilePos + 1);
			if (nValue >= 0)
			{
				char* pszValue = new char[m_nTextLength + 1];
				MemSet(pszValue, 0, m_nTextLength);
				MemCpy(pszValue, m_pFile + nValue, m_nTextLength);
				pszValue[m_nTextLength] = 0;
				m_pNode->SetValue(pszValue);
				delete[] pszValue;
			}
			++nLevel;
		}
		else if (token == TokenEnd)
		{
			if (m_pNode)
				m_pNode = m_pNode->GetParent();
			--nLevel;
		}
		m_nFilePos += m_nTextLength;
	}
	while (token != TokenError);

	bool bReturn = nLevel == 0;





















	ASSERTMSG(bReturn, TString("MXML::ReadNodes() - Failed to load XML properly: %d - last value: %s - last key: %s", nLevel, m_pNode ? *m_pNode->GetValue() : "", m_pNode ? *m_pNode->GetKey() : ""));


	m_pNode = &m_XMLTree;
	return bReturn;
}
bool MXML::Load(const char* pszFilename) // FUNCTION: SHH 0x10cb8280 // STUB: SHH360 0x827e4de0
{

	bool bReturn = false;
	if (m_pFile)
	{
		delete[] m_pFile;
		m_pFile = 0;
	}

	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, TFileName(pszFilename, DONT_MODIFYCASE).GetFullFilePath(), false);
	if (StdFile::GetError(fileHandle) == 0)
	{
		m_nFileSize = StdFile::Length(fileHandle);
		m_pFile = new char[m_nFileSize];

		ASSERT(m_pFile);

		if (m_pFile)
		{
			StdFile::Serialize(fileHandle, m_nFileSize, m_pFile);
			if (StdFile::GetError(fileHandle) == 0)
			{
				MakeString();

				m_nFilePos = 0;
				m_XMLTree.RemoveChildren();
				if (ReadNodes())
					bReturn = true;

				delete[] m_pFile;
				m_pFile = 0;
			}
		}

		StdFile::Close(fileHandle);
	}

	return bReturn;
}





bool MXML::Save(const char* pszFilename, const char* pszFileComment) // FUNCTION: SHH 0x10cb6870 // FUNCTION: SHH360 0x827e31d8
{
	bool bReturn = false;

	if (pszFilename && *pszFilename)
	{
		if (m_pFile)
		{
			delete[] m_pFile;
			m_pFile = 0;
		}

		const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, TFileName(pszFilename, DONT_MODIFYCASE).GetFilePath(KEEP_EXT), false);
		if (StdFile::GetError(fileHandle) == 0)
		{
			const char pszID[] = "<?xml version='1.0' encoding='us-ascii' ?>";
			const char pszCommentBegin[] = "<!-- ";
			const char pszCommentEnd[] = " -->";
			const char pszLineBreak[2] = { '\r', '\n' };

			StdFile::Serialize(fileHandle, StrLen(pszID), const_cast<char*>(pszID));
			StdFile::Serialize(fileHandle, sizeof(pszLineBreak), const_cast<char*>(pszLineBreak));
			StdFile::Serialize(fileHandle, StrLen(pszCommentBegin), const_cast<char*>(pszCommentBegin));
			if (pszFileComment)
				StdFile::Serialize(fileHandle, StrLen(pszFileComment), const_cast<char*>(pszFileComment));

			StdFile::Serialize(fileHandle, StrLen(pszCommentEnd), const_cast<char*>(pszCommentEnd));
			StdFile::Serialize(fileHandle, sizeof(pszLineBreak), const_cast<char*>(pszLineBreak));

			if (m_XMLTree.SaveNode(fileHandle, 0))
				bReturn = true;

			StdFile::Close(fileHandle);
		}
	}

	return bReturn;
}






void MXML::MakeString() // FUNCTION: SHH 0x10cb5780 // FUNCTION: SHH360 0x827e22b8
{
	if (m_pFile)
	{
		for (unsigned int i = 0; i < m_nFileSize; ++i)
		{
			if (m_pFile[i] == '\n' || m_pFile[i] == '\r')
				m_pFile[i] = 0;
		}
	}
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x10cb52c0 ??_GMXMLSchemaSpecifier@@UAEPAXI@Z // FUNCTION: SHH360 0x827e1cc8
// FUNCTION: SHH 0x10cb5300 ??0TXMLData@@QAE@XZ // FUNCTION: SHH360 0x827e1d80
// FUNCTION: SHH 0x10cb5360 ??1TXMLData@@QAE@XZ // FUNCTION: SHH360 0x827e1db8
// FUNCTION: SHH 0x10cb5880 ??0MXMLSchemaSpecifier@@QAE@ABV0@@Z // FUNCTION: SHH360 0x827e2410
// FUNCTION: SHH 0x10cb5b00 ??4MXMLSchemaSpecifier@@QAEAAV0@ABV0@@Z // FUNCTION: SHH360 0x827e25e0
// FUNCTION: SHH 0x10cb6d10 ??_G?$TArray@VCXMLTree@@@@UAEPAXI@Z // FUNCTION: SHH360 0x827e3690
// FUNCTION: SHH 0x10cb6d40 ??_G?$TArray@VMXMLSchemaSpecifier@@@@UAEPAXI@Z // FUNCTION: SHH360 0x827e36e0
// FUNCTION: SHH 0x10cb7a80 ??_ECXMLTree@@UAEPAXI@Z // STUB: SHH360 0x827e4618

// Header-owned functions emitted by this object.
// FUNCTION: SHH 0x10cb57c0 ??0?$TArray@VCXMLTree@@@@QAE@XZ // FUNCTION: SHH360 0x827e2310
// FUNCTION: SHH 0x10cb57f0 ?OnHeapSwitch@?$TArray@VCXMLTree@@@@UAEXXZ // FUNCTION: SHH360 0x827e2368
// FUNCTION: SHH 0x10cb5810 ?Length@?$TArray@VCXMLTree@@@@QBEHXZ // FUNCTION: SHH360 0x827e2388
// FUNCTION: SHH 0x10cb5820 ??0?$TArray@VMXMLSchemaSpecifier@@@@QAE@XZ // FUNCTION: SHH360 0x827e2390
// FUNCTION: SHH 0x10cb5850 ?OnHeapSwitch@?$TArray@VMXMLSchemaSpecifier@@@@UAEXXZ // FUNCTION: SHH360 0x827e23e8
// FUNCTION: SHH 0x10cb5870 ?Begin@?$TArray@VMXMLSchemaSpecifier@@@@QAEPAVMXMLSchemaSpecifier@@XZ // FUNCTION: SHH360 0x827e2408
// FUNCTION: SHH 0x10cb5910 ?IsPtrType@?$type_utils@VMXMLSchemaSpecifier@@@@SA_NXZ // FUNCTION: SHH360 0x827e2478
// FUNCTION: SHH 0x10cb5920 ?IsInGlobalHeap@?$type_utils@VMXMLSchemaSpecifier@@@@SA_NABVMXMLSchemaSpecifier@@@Z // FUNCTION: SHH360 0x827e2480
// FUNCTION: SHH 0x10cb5930 ?Begin@?$TArray@VCXMLTree@@@@QAEPAVCXMLTree@@XZ // FUNCTION: SHH360 0x827e2488
// FUNCTION: SHH 0x10cb5940 ?End@?$TArray@VCXMLTree@@@@QAEPAVCXMLTree@@XZ // FUNCTION: SHH360 0x827e2490
// FUNCTION: SHH 0x10cb5950 ?At@?$TArray@VCXMLTree@@@@QAEAAVCXMLTree@@H@Z // FUNCTION: SHH360 0x827e24a8
// FUNCTION: SHH 0x10cb5a10 ?At@?$TArray@VCXMLTree@@@@QBEABVCXMLTree@@H@Z // FUNCTION: SHH360 0x827e2530
// FUNCTION: SHH 0x10cb5ad0 ?Length@?$TArray@VMXMLSchemaSpecifier@@@@QBEHXZ // FUNCTION: SHH360 0x827e25b8
// FUNCTION: SHH 0x10cb5ae0 ?Begin@?$TArray@VMXMLSchemaSpecifier@@@@QBEPBVMXMLSchemaSpecifier@@XZ // FUNCTION: SHH360 0x827e25c0
// FUNCTION: SHH 0x10cb5af0 ?End@?$TArray@VMXMLSchemaSpecifier@@@@QBEPBVMXMLSchemaSpecifier@@XZ // FUNCTION: SHH360 0x827e25c8
// FUNCTION: SHH 0x10cb5b40 ?IsPtrType@?$type_utils@VCXMLTree@@@@SA_NXZ // FUNCTION: SHH360 0x827e2640
// FUNCTION: SHH 0x10cb5b50 ?IsInGlobalHeap@?$type_utils@VCXMLTree@@@@SA_NABVCXMLTree@@@Z // FUNCTION: SHH360 0x827e2648
// FUNCTION: SHH 0x10cb5b60 ??$DestroyOpt@PAVCXMLTree@@@detail@opt@@YAXPAVCXMLTree@@0U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x827e2650
// FUNCTION: SHH 0x10cb5b90 ?Allocate@?$TArray@VMXMLSchemaSpecifier@@@@CAPAVMXMLSchemaSpecifier@@H@Z // FUNCTION: SHH360 0x827e26b0
// FUNCTION: SHH 0x10cb5bc0 ??$DestroyOpt@PAVMXMLSchemaSpecifier@@@detail@opt@@YAXPAVMXMLSchemaSpecifier@@0U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x827e26d8
// FUNCTION: SHH 0x10cb5bf0 ?Allocate@?$TArray@VCXMLTree@@@@CAPAVCXMLTree@@H@Z // FUNCTION: SHH360 0x827e2738
// FUNCTION: SHH 0x10cb5c20 ??$UninitializedCopyOpt@PAVCXMLTree@@PAV1@@detail@opt@@YAXPAVCXMLTree@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x827e2760
// FUNCTION: SHH 0x10cb5cb0 ??$placement_new@VMXMLSchemaSpecifier@@V1@@@YAPAVMXMLSchemaSpecifier@@PAXABV0@@Z // FUNCTION: SHH360 0x827e27b0
// FUNCTION: SHH 0x10cb5d00 ??$MoveOpt@PAVCXMLTree@@PAV1@@detail@opt@@YAXPAVCXMLTree@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x827e27c8
// FUNCTION: SHH 0x10cb5f80 ?IsEmpty@?$TArray@VCXMLTree@@@@QBE_NXZ // FUNCTION: SHH360 0x827e2988
// FUNCTION: SHH 0x10cb5f90 ??A?$TArray@VCXMLTree@@@@QAEAAVCXMLTree@@H@Z // FUNCTION: SHH360 0x827e29a8
// FUNCTION: SHH 0x10cb5fa0 ??A?$TArray@VCXMLTree@@@@QBEABVCXMLTree@@H@Z // FUNCTION: SHH360 0x827e29b0
// FUNCTION: SHH 0x10cb5fb0 ?End@?$TArray@VMXMLSchemaSpecifier@@@@QAEPAVMXMLSchemaSpecifier@@XZ // FUNCTION: SHH360 0x827e29b8
// FUNCTION: SHH 0x10cb5fc0 ?Back@?$TArray@VCXMLTree@@@@QAEAAVCXMLTree@@XZ // FUNCTION: SHH360 0x827e29d0
// FUNCTION: SHH 0x10cb5fd0 ??$Destroy@PAVCXMLTree@@@opt@@YAXPAVCXMLTree@@0@Z // FUNCTION: SHH360 0x827e29e0
// FUNCTION: SHH 0x10cb6000 ??$Destroy@PAVMXMLSchemaSpecifier@@@opt@@YAXPAVMXMLSchemaSpecifier@@0@Z // FUNCTION: SHH360 0x827e2a10
// FUNCTION: SHH 0x10cb6030 ??$UninitializedCopy@PAVCXMLTree@@PAV1@@opt@@YAXPAVCXMLTree@@00@Z // FUNCTION: SHH360 0x827e2a40
// FUNCTION: SHH 0x10cb6060 ??$UninitializedCopyOpt@PAVMXMLSchemaSpecifier@@PAV1@@detail@opt@@YAXPAVMXMLSchemaSpecifier@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x827e2a90
// FUNCTION: SHH 0x10cb60f0 ??$Move@PAVCXMLTree@@PAV1@@opt@@YAXPAVCXMLTree@@00@Z // FUNCTION: SHH360 0x827e2b00
// FUNCTION: SHH 0x10cb6120 ??$MoveOpt@PAVMXMLSchemaSpecifier@@PAV1@@detail@opt@@YAXPAVMXMLSchemaSpecifier@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x827e2b30
// FUNCTION: SHH 0x10cb6a40 ??1?$TArray@VCXMLTree@@@@UAE@XZ // FUNCTION: SHH360 0x827e33a8
// FUNCTION: SHH 0x10cb6b10 ?Clear@?$TArray@VCXMLTree@@@@QAEXXZ // FUNCTION: SHH360 0x827e3448
// FUNCTION: SHH 0x10cb6b80 ?OnHeapReset@?$TArray@VCXMLTree@@@@UAEXXZ // FUNCTION: SHH360 0x827e34d0
// FUNCTION: SHH 0x10cb6be0 ??1?$TArray@VMXMLSchemaSpecifier@@@@UAE@XZ // FUNCTION: SHH360 0x827e3560
// FUNCTION: SHH 0x10cb6cb0 ?OnHeapReset@?$TArray@VMXMLSchemaSpecifier@@@@UAEXXZ // FUNCTION: SHH360 0x827e3600
// FUNCTION: SHH 0x10cb6d70 ?Erase@?$TArray@VCXMLTree@@@@QAEXPAVCXMLTree@@0@Z // FUNCTION: SHH360 0x827e3730
// FUNCTION: SHH 0x10cb6e30 ?Reset@?$TArray@VMXMLSchemaSpecifier@@@@QAEXXZ // FUNCTION: SHH360 0x827e3800
// FUNCTION: SHH 0x10cb6eb0 ?Erase@?$TArray@VMXMLSchemaSpecifier@@@@QAEXPAVMXMLSchemaSpecifier@@0@Z // FUNCTION: SHH360 0x827e3890
// FUNCTION: SHH 0x10cb6f80 ?MoveToNewBuffer@?$TArray@VCXMLTree@@@@AAEXXZ // FUNCTION: SHH360 0x827e3970
// FUNCTION: SHH 0x10cb6ff0 ??$UninitializedCopy@PAVMXMLSchemaSpecifier@@PAV1@@opt@@YAXPAVMXMLSchemaSpecifier@@00@Z // FUNCTION: SHH360 0x827e3a00
// FUNCTION: SHH 0x10cb7020 ?SetAllocLength@?$TArray@VCXMLTree@@@@QAEXH@Z // FUNCTION: SHH360 0x827e3a30
// FUNCTION: SHH 0x10cb7110 ??$Move@PAVMXMLSchemaSpecifier@@PAV1@@opt@@YAXPAVMXMLSchemaSpecifier@@00@Z // FUNCTION: SHH360 0x827e3b48
// FUNCTION: SHH 0x10cb73e0 ?Remove@?$TArray@VCXMLTree@@@@QAE_NH@Z // FUNCTION: SHH360 0x827e3ee0
// FUNCTION: SHH 0x10cb7410 ?MoveToNewBuffer@?$TArray@VMXMLSchemaSpecifier@@@@AAEXXZ // FUNCTION: SHH360 0x827e3f40
// FUNCTION: SHH 0x10cb7480 ?Expand@?$TArray@VCXMLTree@@@@AAEXH@Z // FUNCTION: SHH360 0x827e3fd0
// FUNCTION: SHH 0x10cb74f0 ?SetAllocLength@?$TArray@VMXMLSchemaSpecifier@@@@QAEXH@Z // FUNCTION: SHH360 0x827e4078
// FUNCTION: SHH 0x10cb78a0 ?Add@?$TArray@VCXMLTree@@@@QAEHABVCXMLTree@@@Z // FUNCTION: SHH360 0x827e4488
// FUNCTION: SHH 0x10cb79f0 ?Expand@?$TArray@VMXMLSchemaSpecifier@@@@AAEXH@Z // FUNCTION: SHH360 0x827e4558
// FUNCTION: SHH 0x10cb7a60 ?Reserve@?$TArray@VMXMLSchemaSpecifier@@@@QAEXH@Z // FUNCTION: SHH360 0x827e4600
// FUNCTION: SHH 0x10cb7ab0 ?AddAndGet@?$TArray@VCXMLTree@@@@QAEAAVCXMLTree@@ABV2@@Z // FUNCTION: SHH360 0x827e4668
// FUNCTION: SHH 0x10cb7ae0 ?Push@?$TArray@VCXMLTree@@@@QAEXABVCXMLTree@@@Z // FUNCTION: SHH360 0x827e46a8
// FUNCTION: SHH 0x10cb7af0 ?Add@?$TArray@VMXMLSchemaSpecifier@@@@QAEHABVMXMLSchemaSpecifier@@@Z // FUNCTION: SHH360 0x827e46b0
// FUNCTION: SHH 0x10cb7c40 ??$Add@PBVMXMLSchemaSpecifier@@@?$TArray@VMXMLSchemaSpecifier@@@@QAEXPBVMXMLSchemaSpecifier@@0@Z // FUNCTION: SHH360 0x827e4798
// FUNCTION: SHH 0x10cb83d0 ?Add@?$TArray@VMXMLSchemaSpecifier@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x827e4f20
// FUNCTION: SHH 0x10cb8470 ??4?$TArray@VMXMLSchemaSpecifier@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x827e5038
// FUNCTION: SHH 0x10cb86a0 ??$placement_new@VCXMLTree@@V1@@@YAPAVCXMLTree@@PAXABV0@@Z // FUNCTION: SHH360 0x827e52f8

template CXMLTree& TArray<CXMLTree>::operator[](int _idx);
template const CXMLTree& TArray<CXMLTree>::operator[](int _idx) const;
template CXMLTree& TArray<CXMLTree>::Back();
template void TArray<MXMLSchemaSpecifier>::Reserve(int lengthToReserve);
template CXMLTree& TArray<CXMLTree>::AddAndGet(const CXMLTree& value);
template void TArray<CXMLTree>::Push(const CXMLTree& value);

template bool TArray<CXMLTree>::IsEmpty() const;
