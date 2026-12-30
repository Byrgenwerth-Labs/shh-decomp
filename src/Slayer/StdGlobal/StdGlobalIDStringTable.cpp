#include "../Standard/StdFile.h"
#include "../Standard/StdFileName.h"
#include "../Standard/StdTimer.h"
#include "StdGlobalResource.h"
#include "StdGlobalIDStringTable.h"
#include "StdGlobalLocalizedText.h"
#include "EGInterface.h"
#include "../Standard/StdAssert.h"
#include "../Standard/StdDynArray.hpp"
#include "../Standard/StdIDString.hpp"
#include "../Standard/StdSimple.h"
#include "../Standard/StdTextReader.h"
#include "../Standard/StdAlg.h"
namespace localization
{
struct TTextTable
{
	static TTextTable* Create(TArchive& a, int length, const TFileName& fn);
	static void Destroy(TTextTable* t);
	void Append(TArchive& a, int length, const TFileName& fn);
	TText operator[](const TIDString& id) const;
private:
	TTextTable();
	TTextTable(const TTextTable&);
	~TTextTable();
	TTextTable& operator=(const TTextTable&);
	struct TRecord
	{
		TIDString id;
		int text;
		int lineNum;
		TRecord(const TIDString& theID, int theText, int num) : id(theID), text(theText), lineNum(num) {}
		friend bool operator<(const TRecord& x, const TRecord& y)
		{
			if (x.id == y.id)
				return x.lineNum < y.lineNum;
			return x.id < y.id;
		}
	};
	TArray<TRecord> m_Text;
	TArray<unsigned short> m_Data;
};
namespace
{
void ParseLine(const unsigned short* const lineBegin, const unsigned short* const end, const unsigned short*& lineEnd, const unsigned short*& nextLineBegin) // FUNCTION: SHH 0x10ef1fa0
{
	lineEnd = lineBegin;
	nextLineBegin = end;
	for (;;)
	{
		if (lineEnd == end)
			return;
		if (*lineEnd == '\r' || *lineEnd == '\n')
			break;
		++lineEnd;
	}

	nextLineBegin = lineEnd;
	for (;;)
	{
		if (nextLineBegin == end)
			return;
		if (*nextLineBegin == '\n')
			break;
		++nextLineBegin;
	}
	++nextLineBegin;
}

void SkipWhiteSpace(const unsigned short*& i, const unsigned short* end) // FUNCTION: SHH 0x10ef2030
{
	// Retail tests the tab case even when the pointer reaches end.
	while ((i != end && *i == ' ') || *i == '\t')
		++i;
}
}

TTextTable::TTextTable() // FUNCTION: SHH 0x10ef2360 // FUNCTION: SHH360 0x82a03388
{
}

TTextTable::~TTextTable() // FUNCTION: SHH 0x10ef23b0 // FUNCTION: SHH360 0x82a03400
{
}

void SwapEndian(unsigned short& var) // FUNCTION: SHH 0x10ef2400 // FUNCTION: SHH360 0x829fedb0
{
	unsigned char* bytes = reinterpret_cast<unsigned char*>(&var);
	unsigned char temp = bytes[1];
	bytes[1] = bytes[0];
	bytes[0] = temp;
}

TTextTable* TTextTable::Create(TArchive& a, int length, const TFileName& fn) // FUNCTION: SHH 0x10ef2dd0 // FUNCTION: SHH360 0x82a05140
{
	TTextTable* t = new TTextTable;
	if (length)
		t->Append(a, length, fn);
	return t;
}
void TTextTable::Destroy(TTextTable* t) // FUNCTION: SHH 0x10ef2e60 // FUNCTION: SHH360 0x82a03d78
{
	delete t;
}

void* ResourceSerializeTextTable(TArchive& a, int archiveLength, const TFileName& fn, void*) // FUNCTION: SHH 0x10ef3150 // FUNCTION: SHH360 0x82a051b0
{
	TTextTable* t = TTextTable::Create(a, archiveLength, fn);
	return t;
}

void ResourceFreeTextTable(void* p) // FUNCTION: SHH 0x10ef3180 // FUNCTION: SHH360 0x82a03dc0
{
	TTextTable::Destroy(static_cast<TTextTable*>(p));
}
}

namespace
{
struct TStringTable_Implementation : public TStringTable
{
	~TStringTable_Implementation();

private:
	virtual int LoadLanguageTable(const char* pszFile, int tableID);
	virtual void UnloadLanguageTable(int tableID);
	virtual localization::TText GetLocalText(const TIDString& key, int tableID) const;
	virtual int LoadNameTable(const char* pszFile, int tableID);
	virtual const char* GetName(const TIDString& key, int tableID) const;
	virtual void GetNameIDList(TArray<TIDString>& dst, int tableID) const;
	virtual void GetNameTableNames(TArray<const char*>& dst) const;

	struct TNameTable
	{
		TNameTable(TTextReader& r);
	private:
		TNameTable(const TNameTable&);

	public:
		void Append(TTextReader& r);
		const char* operator[](const TIDString& key) const;
		void AccumulateKeys(TArray<TIDString>& result);
		const char* m_tableFile;

	private:
		TNameTable& operator=(const TNameTable&);

		struct TEntry
		{
			TIDString key;
			int idx;

			TEntry(const TIDString& k) : key(k), idx(0) {}
			TEntry(const TIDString& k, int i) : key(k), idx(i) {}
			friend bool operator<(const TEntry& l, const TEntry& r) { return l.key < r.key; }
		};

		static const char* m_NotFound();
		TArray<TEntry> m_Index;
		TArray<char> m_Data;
		void ReserveMemory(TTextReader& r);
		static bool L_ReadString(TTextReader& r, char* pOutput, char* outputTag, int& dataLen, unsigned int& scanLine);
	};

	TArray<TNameTable*> m_NameTables;
	TArray<localization::TTextTable*> m_LanguageTables;
};



inline void TStringTable_Implementation::TNameTable::AccumulateKeys(TArray<TIDString>& result) // FUNCTION: SHH 0x10ef5330
{
	result.Reserve(result.Length() + m_Index.Length());
	for (int i = 0, end = m_Index.Length(); i != end; ++i)
		result.Add(m_Index[i].key);
}

void TStringTable_Implementation::UnloadLanguageTable(int tableID) // FUNCTION: SHH 0x10ef31a0
{
	if (tableID >= 0 && m_LanguageTables.Length() > tableID && m_LanguageTables[tableID])
	{
		if (!Mem_DataIsInGlobalHeap(m_LanguageTables[tableID]))
		{
			localization::TTextTable::Destroy(m_LanguageTables[tableID]);
			m_LanguageTables[tableID] = 0;
		}
	}
}
}

namespace localization
{
namespace
{
#ifdef _XBOX
TIDString ParseTextTableEntry(const unsigned short* const lineBegin, const unsigned short* const lineEnd, const unsigned short*& textBegin);
#else
TIDString ParseTextTableEntry(const unsigned short* const lineBegin, const unsigned short* const lineEnd, const unsigned short*& textBegin, bool& bReplace);
#endif
}

void TTextTable::Append(TArchive& a, int length, const TFileName& fn) // FUNCTION: SHH 0x10ef2430 // STUB: SHH360 0x82a04a08
{
	ASSERT(a.IsReading());

	// The table is UTF-16 text; a file without the byte-order mark is 8-bit text and is widened.
	TArray<unsigned short> buffer;
	unsigned short tag;
	a << tag;
	if (tag == 0xfeff)
	{
		if ((length -= 2) == 0)
			return;
		buffer.SetLength(length / 2, 0);
		a.Serialize(&buffer[0], buffer.Length() * 2);
	}
	else
	{
		buffer.SetLength(length, 0);
		TArray<unsigned char> tmp(length);
		tmp[0] = static_cast<unsigned char>(tag & 0xff);
		tmp[1] = static_cast<unsigned char>((tag >> 8) & 0xff);
		a.Serialize(&tmp[2], length - 2);
		for (int i = 0, end = tmp.Length(); i != end; ++i)
		{
			buffer[i] = tmp[i];
		}
	}
	// First pass: count the records and the text they need.
	int tableEntriesCount = 0;
	int numBytes = 0;
	{
		const unsigned short* const end = buffer.End();
		const unsigned short* lineBegin = buffer.Begin();
		const unsigned short* lineEnd;
		const unsigned short* nextLineBegin;
		for (; lineBegin != end; lineBegin = nextLineBegin)
		{
			ParseLine(lineBegin, end, lineEnd, nextLineBegin);
			SkipWhiteSpace(lineBegin, end);
			if (lineBegin == lineEnd)
				continue;
			if (*lineBegin == '#')
				continue;
			++tableEntriesCount;
			const unsigned short* textBegin;
#ifdef _XBOX
			TIDString id = ParseTextTableEntry(lineBegin, lineEnd, textBegin);
#else
			bool bReplace = false;
			TIDString id = ParseTextTableEntry(lineBegin, lineEnd, textBegin, bReplace);
#endif
			if (id.IsEmpty())
				continue;
			if (*textBegin == '#')
				++textBegin;
			++numBytes; // length
			numBytes += lineEnd - textBegin;
			++numBytes; // terminator
		}
	}
	m_Text.Reserve(tableEntriesCount);
	m_Data.Reserve(numBytes);
	// Second pass: store the records.
	int lineCounter = 0;
	{
		const unsigned short* const end = buffer.End();
		const unsigned short* lineBegin = buffer.Begin();
		const unsigned short* lineEnd;
		const unsigned short* nextLineBegin;
		for (; lineBegin != end; lineBegin = nextLineBegin, ++lineCounter)
		{
			ParseLine(lineBegin, end, lineEnd, nextLineBegin);
			SkipWhiteSpace(lineBegin, end);
			if (lineBegin == lineEnd)
				continue;
			if (*lineBegin == '#')
				continue;
			const unsigned short* textBegin;
#ifdef _XBOX
			TIDString id = ParseTextTableEntry(lineBegin, lineEnd, textBegin);
#else
			bool bReplace = false;
			TIDString id = ParseTextTableEntry(lineBegin, lineEnd, textBegin, bReplace);
#endif
			if (id.IsEmpty())
			{
				printf("bad tag at line %d\n", lineCounter + 1);


				ASSERTMSG(0, TErrorString("Bad text table entry line %d, %s, %s", lineCounter + 1, TErrorString(lineEnd - lineBegin, reinterpret_cast<const char*>(lineBegin)).GetBuffer(), fn.GetAllComponents()));
				continue;
			}

			if (*textBegin == '#')
				++textBegin;

			// On PC a replacement tag overwrites the earlier record.
			TRecord record(id, m_Data.Length(), lineCounter);
			for (int i = 0; i < m_Text.Length(); ++i)
			{
				if (m_Text[i].id == record.id)
				{
#ifndef _XBOX
					if (bReplace)
						m_Text[i] = record;
					else
#endif
						record = m_Text[i];
					break;
				}
			}
			m_Text.Add(record);
			m_Data.Add(static_cast<unsigned short>(lineEnd - textBegin));
			m_Data.Add(textBegin, lineEnd);
			m_Data.Add(0);
		}
	}

	m_Text.SetAllocLength(m_Text.Length());
	m_Data.SetAllocLength(m_Data.Length());
#ifdef _XBOX
	Std::Sort(m_Text.Begin(), m_Text.End());
#else
	std::sort(m_Text.Begin(), m_Text.End());
#endif
}

TText TTextTable::operator[](const TIDString& id) const // FUNCTION: SHH 0x10ef2eb0 // FUNCTION: SHH360 0x82a00b80
{
	unsigned int length = m_Text.Length();
	unsigned int i = 0;
	for (unsigned int i = 0; i < length; ++i)
	{
		const TRecord* record = &m_Text[i];
		if (record->id == id)
			return TText(const_cast<unsigned short*>(&m_Data[record->text]));

		int half = (length - i) / 2 + i;
		record = &m_Text[half];
		if (record->id == id)
			return TText(const_cast<unsigned short*>(&m_Data[record->text]));

		if (record->id < id)
			i = half;
		else
			length = half;
	}
	return TText();
}
namespace
{
// Reads the "[tag]" that starts a text table line. A tag ending in "_PC" replaces the entry of the plain tag.
#ifdef _XBOX
TIDString ParseTextTableEntry(const unsigned short* const lineBegin, const unsigned short* const lineEnd, const unsigned short*& textBegin) // FUNCTION: SHH360 0x829fec08
#else
TIDString ParseTextTableEntry(const unsigned short* const lineBegin, const unsigned short* const lineEnd, const unsigned short*& textBegin, bool& bReplace) // FUNCTION: SHH 0x10ef2070
#endif
{
	TIDString result;
	if (*lineBegin != '[')
		return TIDString();
	const unsigned short* const idBegin = lineBegin + 1;
	if (idBegin == lineEnd || *idBegin == ']')
		return TIDString();

	const unsigned short* i = idBegin;
	while (*i != ']')
	{
		if (*i > 0xff || i == lineEnd)
			return TIDString();
		++i;
	}
	if (i - idBegin >= 256)
		return TIDString();

	char tag[256];
	char* conv = tag;
	for (const unsigned short* j = idBegin; j != i; ++j, ++conv)
		*conv = static_cast<char>(*j);
	*conv = 0;

#ifdef _XBOX
	char* pUnderscore = StrRChr(tag, '_');
	if (pUnderscore)
	{
		XVIDEO_MODE mode;
		XGetVideoMode(&mode);
		if ((mode.VideoStandard == XC_VIDEO_STANDARD_PAL_I && StrCmp(pUnderscore, "_UKXBOX") == 0) ||
			StrCmp(pUnderscore, "_XBOX360") == 0)
			*pUnderscore = 0;
	}
#else
	bReplace = false;
	char* pUnderscore = StrRChr(tag, '_');
	if (pUnderscore && StrCmp(pUnderscore, "_PC") == 0)
	{
		*pUnderscore = 0;
		bReplace = true;
	}
#endif

	++i;
	SkipWhiteSpace(i, lineEnd);
	textBegin = i;
	result = TIDString(tag);
	return result;
}
}
}
namespace
{

inline TStringTable_Implementation::TNameTable::TNameTable(TTextReader& r) // FUNCTION: SHH 0x10ef46e0
{
	m_Data.Add('\0');
	Append(r);
}

inline void TStringTable_Implementation::TNameTable::Append(TTextReader& r) // FUNCTION: SHH 0x10ef47a0 // FUNCTION: SHH360 0x82a05220
{
	int appendPosition = m_Data.Length();
	ReserveMemory(r);

	for (unsigned int i = 0, end = r.nLines; i != end;)
	{
		char contents[4096];
		int len;
		char tag[256];
		if (!L_ReadString(r, contents, tag, len, i))
			continue;
		char* pUnderscore = StrRChr(tag, '_');
		if (pUnderscore)
		{
#ifdef _XBOX
			if (StrCmp(pUnderscore, "_XBOX360") == 0)
#else
			if (StrCmp(pUnderscore, "_PC") == 0)
#endif
			{
				*pUnderscore = '\0';
			}
		}
#ifdef _XBOX
		m_Index.Add(TEntry(TIDString(tag), appendPosition));
#else
		TEntry entry(TIDString(tag), appendPosition);
		m_Index.Add(entry);
#endif
		StrCpy(&m_Data[appendPosition], contents);
		appendPosition += StrLen(contents);
		m_Data[appendPosition] = '\0';
		++appendPosition;
	}
#ifdef _XBOX
	Std::Sort(m_Index.Begin(), m_Index.End());
#else
	std::sort(m_Index.Begin(), m_Index.End());
#endif
}

inline const char* TStringTable_Implementation::TNameTable::operator[](const TIDString& key) const // FUNCTION: SHH 0x10ef5120
{
	const TEntry* i = Std::LowerBound(m_Index.Begin(), m_Index.End(), TEntry(key));
	if (m_Index.End() == i)
		return &m_Data[0];
	if (i->key != key)
		return &m_Data[0];
	return &m_Data[i->idx];
}

inline void TStringTable_Implementation::TNameTable::ReserveMemory(TTextReader& r) // FUNCTION: SHH 0x10ef4a80
{
	int nString = 0;
	int nByteValue = 0;
	for (unsigned int i = 0, end = r.nLines; i != end;)
	{
		int len;
		if (L_ReadString(r, 0, 0, len, i))
		{
			++nString;
			nByteValue += len + 1;
		}
	}

	m_Data.SetLength(m_Data.Length() + nByteValue, '\0');
	m_Index.Reserve(m_Index.Length() + nString);

}


inline bool TStringTable_Implementation::TNameTable::L_ReadString(TTextReader& r, char* pOutput, char* outputTag, int& dataLen, unsigned int& scanLine) // FUNCTION: SHH 0x10ef4bb0 // FUNCTION: SHH360 0x829fee50
{
	const char* pc0 = r.GetLineString(scanLine, 0);
	if (!pc0 || *pc0 == '#' || *pc0 != '[')
	{
		++scanLine;
		return false;
	}

	++pc0;
	char szID[1024];
	char* pcTmp = szID;
	while (*pc0 && *pc0 != ']')
	{
		*pcTmp = *pc0;
		++pcTmp;
		++pc0;
	}
	*pcTmp = '\0';
	enum { MAX_TAG_LEN = 256 };
	enum { MAX_DATA_LEN = 4096 };
	int len = pcTmp - szID;


#ifdef _XBOX
	ASSERTMSG(len < MAX_TAG_LEN, TErrorString("String table tags can't be longer than %d bytes, but found string '%s'", len, szID));
	if (outputTag)
		StrCpy(outputTag, szID);

	++pc0;
	while (*pc0 == ' ' || *pc0 == '\t')
		++pc0;
	if (pOutput)
	{
		StrCpy(pOutput, pc0);
		++scanLine;
		for (;;)
		{
			const char* pData = r.GetLineString(scanLine, 0);
			if (!pData || !StrLen(pData))
				break;
			if (*pData != ' ' && *pData != '\t')
				break;
			while (*pData == ' ' || *pData == '\t')
				++pData;







			ASSERTMSG(StrLen(pData) + StrLen(pOutput) < MAX_DATA_LEN, TErrorString("String table data can't exceed %d bytes, but limit is exceeded by '%s'", MAX_DATA_LEN, pOutput));
#else


	ASSERTMSG(len < MAX_TAG_LEN, TErrorString("String table tags can't be longer than %d bytes, but found string '%s'", len, szID));
	if (outputTag)
		StrCpy(outputTag, szID);

	++pc0;
	while (*pc0 == ' ' || *pc0 == '\t')
		++pc0;
	if (pOutput)
	{
		StrCpy(pOutput, pc0);
		++scanLine;
		for (;;)
		{
			const char* pData = r.GetLineString(scanLine, 0);
			if (!pData || !StrLen(pData))
				break;
			if (*pData != ' ' && *pData != '\t')
				break;
			while (*pData == ' ' || *pData == '\t')
				++pData;







			ASSERTMSG(StrLen(pData) + StrLen(pOutput) < MAX_DATA_LEN, TErrorString("String table data can't exceed %d bytes, but limit is exceeded by '%s'", MAX_DATA_LEN, pOutput));
#endif
			StrCat(pOutput, pData);
			++scanLine;
		}
		dataLen = StrLen(pOutput);
	}
	else
	{
		dataLen = StrLen(pc0);
		++scanLine;
		for (;;)
		{
			const char* pData = r.GetLineString(scanLine, 0);
			if (!pData || !StrLen(pData))
				break;
			if (*pData != ' ' && *pData != '\t')
				break;
			while (*pData == ' ' || *pData == '\t')
				++pData;
			dataLen += StrLen(pData);
			++scanLine;
		}
	}
	return true;
}




















int TStringTable_Implementation::LoadLanguageTable(const char* pszFile, int tableID) // FUNCTION: SHH 0x10ef3240
{
	TTimerManager::PushTimer(const_cast<char*>(__FILE__), __LINE__, "LoadStringTables");

	TString strLangFile(pszFile);
	strLangFile.Append(IStandard->base.pIF->pLanguageString);
	// R36: strLangFile is built and never read; the X360 build does the same.
	Mem_PushCategory("String tables", MEMORYGROUP_PROGRAMMING);


	TString english("GameInfo\\Strings\\%s", pszFile);
	TString localized(english);
	localized.Append(IStandard->base.pIF->pLanguageString);
	english.Append(".str");
	localized.Append(".str");

	int returnValue = tableID;
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, *localized, false);
	if (StdFile::GetError(fileHandle))
	{
		fileHandle = StdFile::Open(ReadAccess, *english, false);
		if (StdFile::GetError(fileHandle))
		{
			returnValue = -1;
		}
	}

	if (returnValue != -1)
	{
		if (m_LanguageTables.Length() > tableID)
		{
			TArchiveReadFile a(fileHandle, false);
			if (localization::TTextTable*& t = m_LanguageTables[tableID])
				t->Append(a, StdFile::Length(fileHandle), StdFile::GetFilePath(fileHandle));
			else
				t = localization::TTextTable::Create(a, StdFile::Length(fileHandle), StdFile::GetFilePath(fileHandle));
		}
		else
		{
			while (m_LanguageTables.Length() != tableID)
				m_LanguageTables.Add(0);

			TArchiveReadFile a(fileHandle, false);
			m_LanguageTables.Add(localization::TTextTable::Create(a, StdFile::Length(fileHandle), StdFile::GetFilePath(fileHandle)));
		}

		StdFile::Close(fileHandle);
	}

	Mem_PopCategory("String tables");

	TTimerManager::PopTimer(const_cast<char*>(__FILE__), __LINE__);

	return returnValue;
}

localization::TText TStringTable_Implementation::GetLocalText(const TIDString& key, int tableID) const // FUNCTION: SHH 0x10ef3650
{
	ASSERT(m_LanguageTables[tableID]);
	return (*m_LanguageTables[tableID])[key];
}



TStringTable_Implementation::~TStringTable_Implementation() // FUNCTION: SHH 0x10ef36e0
{
	for (int i = 0, end = m_NameTables.Length(); i < end; ++i)
		delete m_NameTables[i];
}

int TStringTable_Implementation::LoadNameTable(const char* pszFile, int tableID) // FUNCTION: SHH 0x10ef37e0
{
	TTimerManager::PushTimer(const_cast<char*>(__FILE__), __LINE__, "LoadStringTables");

	TResource<TTextReader> pReader;
	TTextReaderParams params(0, 0, 0, 0);
	int ret = -1;
	TString strFile(pszFile);
	Mem_PushCategory("String tables", MEMORYGROUP_PROGRAMMING);
	enum { TextReaderResource = 15, KeepLoaded = 0x1000 };
	IStandard->base.pIF->pRes->PreCache(pReader, strFile, TextReaderResource, KeepLoaded);
	IStandard->base.pIF->Res()->Lock(pReader.m_pResBase, &params);

	if (m_NameTables.Length() > tableID)
	{
		if (m_NameTables[tableID])
			m_NameTables[tableID]->Append(*pReader);
		else
			m_NameTables[tableID] = new TNameTable(*pReader);
	}
	else
	{
		while (m_NameTables.Length() != tableID)
			m_NameTables.Add(0);

		m_NameTables.Add(new TNameTable(*pReader));
	}
	m_NameTables[tableID]->m_tableFile = pszFile;
	IStandard->base.pIF->Res()->Unlock(pReader.m_pResBase, false, false);
	ret = tableID;
	Mem_PopCategory("String tables");











	TTimerManager::PopTimer(const_cast<char*>(__FILE__), __LINE__);
	return ret;
}


const char* TStringTable_Implementation::GetName(const TIDString& key, int tableID) const // FUNCTION: SHH 0x10ef3b50
{
	ASSERT(m_NameTables[tableID]);
	return (*m_NameTables[tableID])[key];
}

void TStringTable_Implementation::GetNameIDList(TArray<TIDString>& dst, int tableID) const // FUNCTION: SHH 0x10ef3bd0
{
	ASSERT(m_NameTables[tableID]);
	dst.Clear();
	m_NameTables[tableID]->AccumulateKeys(dst);
}


void TStringTable_Implementation::GetNameTableNames(TArray<const char*>& dst) const // FUNCTION: SHH 0x10ef3c50
{
	for (int i = 0; i < m_NameTables.Length(); ++i)
	{
		if (m_NameTables[i])
			dst.Add(m_NameTables[i]->m_tableFile);
	}
}

}



TStringTable::~TStringTable() // FUNCTION: SHH 0x10ef3cc0 // FUNCTION: SHH360 0x829ff198
{
}



void TStringTable::Init() // FUNCTION: SHH 0x10ef3ce0 // FUNCTION: SHH360 0x82a034d0
{
	IStandard->base.pIF->pStringTable = new TStringTable_Implementation;

	const int tableID = 0;
#ifdef _XBOX
	if (IStandard->base.pIF->pStringTable->LoadLanguageTable("strings", tableID) != tableID)
		IStandard->base.ErrorToUser(ERROR_BADDISK_CANTCONTINUE, false, "Default string table corrupted!");
#else
	IStandard->base.pIF->pStringTable->LoadLanguageTable("strings", tableID);
#endif
}

void TStringTable::Reload() // FUNCTION: SHH 0x10ef3dc0 // FUNCTION: SHH360 0x82a03598
{
	TArray<const char*> dst;
	IStandard->base.pIF->pStringTable->GetNameTableNames(dst);
	if (IStandard->base.pIF->pStringTable)
		delete IStandard->base.pIF->pStringTable;
	Init();
	for (int i = 0; i < dst.Length(); ++i)
		IStandard->base.pIF->pStringTable->LoadNameTable(dst[i], i + 1);
}























template void TArray<localization::TTextTable*>::OnHeapSwitch();
template void TArray<localization::TTextTable*>::OnHeapReset();
template int TArray<localization::TTextTable*>::Add(localization::TTextTable* const&);
template localization::TTextTable*& TArray<localization::TTextTable*>::At(int);
template localization::TTextTable* const& TArray<localization::TTextTable*>::At(int) const;
template void TArray<localization::TTextTable*>::Expand(int);
template void TArray<localization::TTextTable*>::MoveToNewBuffer();
template void TArray<localization::TTextTable*>::SetAllocLength(int);
template localization::TTextTable** TArray<localization::TTextTable*>::Allocate(int);
template void TArray<localization::TTextTable*>::Erase(localization::TTextTable**, localization::TTextTable**);
template void TArray<char>::OnHeapSwitch();
template void TArray<char>::OnHeapReset();
template void TArray<char>::SetLength(int, char const&);
template int TArray<char>::Add(char const&);
template char& TArray<char>::At(int);
template char const& TArray<char>::At(int) const;
template void TArray<char>::Erase(char*, char*);
template void TArray<char>::Expand(int);
template void TArray<char>::MoveToNewBuffer();
template void TArray<char>::SetAllocLength(int);
template char* TArray<char>::Allocate(int);


// FUNCTION: SHH 0x10ef46c0 ??1TRecord@TTextTable@localization@@QAE@XZ // FUNCTION: SHH360 0x829fedc8
// FUNCTION: SHH 0x10ef5100 ??1TEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@QAE@XZ
// FUNCTION: SHH 0x10ef53d0 ??D?$TResource@UTTextReader@@@@QAEAAUTTextReader@@XZ // The shared TResource dereference template still needs its canonical definition and PC assertion site.
// FUNCTION: SHH 0x10ef5480 ??0?$TArray@E@@QAE@H@Z // FUNCTION: SHH360 0x82a04410
// FUNCTION: SHH 0x10ef5560 ??0?$TArray@UTRecord@TTextTable@localization@@@@QAE@XZ // FUNCTION: SHH360 0x829ff200
// FUNCTION: SHH 0x10ef55e0 ??1?$TArray@UTRecord@TTextTable@localization@@@@UAE@XZ // FUNCTION: SHH360 0x82a01b70
// FUNCTION: SHH 0x10ef56e0 ?OnHeapSwitch@?$TArray@UTRecord@TTextTable@localization@@@@UAEXXZ // FUNCTION: SHH360 0x829ff258
// FUNCTION: SHH 0x10ef5720 ?OnHeapReset@?$TArray@UTRecord@TTextTable@localization@@@@UAEXXZ // FUNCTION: SHH360 0x82a01c18
// FUNCTION: SHH 0x10ef57f0 ?Add@?$TArray@UTRecord@TTextTable@localization@@@@QAEHABUTRecord@TTextTable@localization@@@Z // FUNCTION: SHH360 0x82a044a0
// FUNCTION: SHH 0x10ef59d0 ?SetAllocLength@?$TArray@UTRecord@TTextTable@localization@@@@QAEXH@Z // FUNCTION: SHH360 0x82a03720
// FUNCTION: SHH 0x10ef5bb0 ??0?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAE@XZ
// FUNCTION: SHH 0x10ef5c30 ??1?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAE@XZ
// FUNCTION: SHH 0x10ef5d20 ?OnHeapSwitch@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEXXZ
// FUNCTION: SHH 0x10ef5d60 ?OnHeapReset@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEXXZ
// FUNCTION: SHH 0x10ef5e20 ?Add@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEHABQAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@Z
// FUNCTION: SHH 0x10ef5f80 ??0?$TArray@PAUTTextTable@localization@@@@QAE@XZ // FUNCTION: SHH360 0x829ff328
// FUNCTION: SHH 0x10ef6000 ??1?$TArray@PAUTTextTable@localization@@@@UAE@XZ // FUNCTION: SHH360 0x82a00f00
// FUNCTION: SHH 0x10ef60f0 ?OnHeapSwitch@?$TArray@PAUTTextTable@localization@@@@UAEXXZ // FUNCTION: SHH360 0x829ff380
// FUNCTION: SHH 0x10ef6130 ?OnHeapReset@?$TArray@PAUTTextTable@localization@@@@UAEXXZ // FUNCTION: SHH360 0x82a00f78
// FUNCTION: SHH 0x10ef61f0 ?Add@?$TArray@PAUTTextTable@localization@@@@QAEHABQAUTTextTable@localization@@@Z // FUNCTION: SHH360 0x82a03968
// FUNCTION: SHH 0x10ef6350 ??0?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAE@XZ
// FUNCTION: SHH 0x10ef63d0 ??1?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAE@XZ
// FUNCTION: SHH 0x10ef64d0 ?OnHeapSwitch@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEXXZ
// FUNCTION: SHH 0x10ef6510 ?OnHeapReset@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEXXZ
// FUNCTION: SHH 0x10ef65e0 ?Add@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEHABUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@Z
// FUNCTION: SHH 0x10ef67a0 ??0?$TArray@D@@QAE@XZ
// FUNCTION: SHH 0x10ef6820 ??1?$TArray@D@@UAE@XZ
// FUNCTION: SHH 0x10ef6910 ?OnHeapSwitch@?$TArray@D@@UAEXXZ
// FUNCTION: SHH 0x10ef6950 ?OnHeapReset@?$TArray@D@@UAEXXZ
// FUNCTION: SHH 0x10ef6a00 ?SetLength@?$TArray@D@@QAEXHABD@Z // FUNCTION: SHH360 0x82a03b78
// FUNCTION: SHH 0x10ef6af0 ?Add@?$TArray@D@@QAEHABD@Z
// FUNCTION: SHH 0x10ef6c20 ??_E?$TArray@UTRecord@TTextTable@localization@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a01de0
// FUNCTION: SHH 0x10ef6c60 ??_E?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef6ca0 ??_G?$TArray@PAUTTextTable@localization@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a01030
// FUNCTION: SHH 0x10ef6ce0 ??_G?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef6d20 ??_G?$TArray@D@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef6d60 ?At@?$TArray@UTRecord@TTextTable@localization@@@@QAEAAUTRecord@TTextTable@localization@@H@Z
// FUNCTION: SHH 0x10ef6e50 ?At@?$TArray@UTRecord@TTextTable@localization@@@@QBEABUTRecord@TTextTable@localization@@H@Z // FUNCTION: SHH360 0x829ff4a8
// FUNCTION: SHH 0x10ef6f40 ?Erase@?$TArray@UTRecord@TTextTable@localization@@@@QAEXPAUTRecord@TTextTable@localization@@0@Z // FUNCTION: SHH360 0x82a01e80
// FUNCTION: SHH 0x10ef7040 ?Expand@?$TArray@UTRecord@TTextTable@localization@@@@AAEXH@Z // FUNCTION: SHH360 0x82a03c18
// FUNCTION: SHH 0x10ef70e0 ?Allocate@?$TArray@UTRecord@TTextTable@localization@@@@CAPAUTRecord@TTextTable@localization@@H@Z // FUNCTION: SHH360 0x829ff538
// FUNCTION: SHH 0x10ef7130 ?MoveToNewBuffer@?$TArray@UTRecord@TTextTable@localization@@@@AAEXXZ // FUNCTION: SHH360 0x82a01f78
// FUNCTION: SHH 0x10ef7220 ??$Destroy@PAUTRecord@TTextTable@localization@@@opt@@YAXPAUTRecord@TTextTable@localization@@0@Z // FUNCTION: SHH360 0x82a01080
// FUNCTION: SHH 0x10ef7280 ??$Move@PAUTRecord@TTextTable@localization@@PAU123@@opt@@YAXPAUTRecord@TTextTable@localization@@00@Z // FUNCTION: SHH360 0x82a01100
// FUNCTION: SHH 0x10ef7340 ?At@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEAAPAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@H@Z
// FUNCTION: SHH 0x10ef7430 ?At@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QBEABQAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@H@Z
// FUNCTION: SHH 0x10ef7520 ?Expand@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@AAEXH@Z
// FUNCTION: SHH 0x10ef75c0 ?MoveToNewBuffer@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@AAEXXZ
// FUNCTION: SHH 0x10ef7670 ?At@?$TArray@PAUTTextTable@localization@@@@QAEAAPAUTTextTable@localization@@H@Z // FUNCTION: SHH360 0x829ff6b8
// FUNCTION: SHH 0x10ef7760 ?At@?$TArray@PAUTTextTable@localization@@@@QBEABQAUTTextTable@localization@@H@Z // FUNCTION: SHH360 0x829ff740
// FUNCTION: SHH 0x10ef7850 ?Expand@?$TArray@PAUTTextTable@localization@@@@AAEXH@Z // FUNCTION: SHH360 0x82a020e0
// FUNCTION: SHH 0x10ef78f0 ?MoveToNewBuffer@?$TArray@PAUTTextTable@localization@@@@AAEXXZ // FUNCTION: SHH360 0x82a011c0
// FUNCTION: SHH 0x10ef79a0 ?At@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEAAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@H@Z
// FUNCTION: SHH 0x10ef7a90 ?SetAllocLength@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEXH@Z
// FUNCTION: SHH 0x10ef7c70 ?Expand@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@AAEXH@Z
// FUNCTION: SHH 0x10ef7d10 ?MoveToNewBuffer@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@AAEXXZ
// FUNCTION: SHH 0x10ef7e00 ??$Destroy@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@opt@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10ef7e60 ?At@?$TArray@D@@QAEAADH@Z // FUNCTION: SHH360 0x829ff850
// FUNCTION: SHH 0x10ef7f50 ?At@?$TArray@D@@QBEABDH@Z
// FUNCTION: SHH 0x10ef8040 ?Erase@?$TArray@D@@QAEXPAD0@Z
// FUNCTION: SHH 0x10ef8110 ?Expand@?$TArray@D@@AAEXH@Z
// FUNCTION: SHH 0x10ef81b0 ?MoveToNewBuffer@?$TArray@D@@AAEXXZ
// FUNCTION: SHH 0x10ef8260 ??$_Sort@PAUTRecord@TTextTable@localization@@H@std@@YAXPAUTRecord@TTextTable@localization@@0H@Z // FUNCTION: SHH360 0x82a047a8
// FUNCTION: SHH 0x10ef83d0 ?SetAllocLength@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEXH@Z
// FUNCTION: SHH 0x10ef8580 ?Allocate@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@CAPAPAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@H@Z
// FUNCTION: SHH 0x10ef85d0 ?SetAllocLength@?$TArray@PAUTTextTable@localization@@@@QAEXH@Z // FUNCTION: SHH360 0x82a01398
// FUNCTION: SHH 0x10ef8780 ?Allocate@?$TArray@PAUTTextTable@localization@@@@CAPAPAUTTextTable@localization@@H@Z // FUNCTION: SHH360 0x829ff958
// FUNCTION: SHH 0x10ef87d0 ?Erase@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10ef88c0 ?Allocate@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@CAPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@H@Z
// FUNCTION: SHH 0x10ef8910 ??$Move@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PAU1234@@opt@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z
// FUNCTION: SHH 0x10ef89d0 ?SetAllocLength@?$TArray@D@@QAEXH@Z
// FUNCTION: SHH 0x10ef8b70 ?Allocate@?$TArray@D@@CAPADH@Z
// FUNCTION: SHH 0x10ef8bc0 ??$_Sort@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@H@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0H@Z
// FUNCTION: SHH 0x10ef8d10 ??$_Lower_bound@PBUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@U1234@H@std@@YAPBUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PBU1234@0ABU1234@PAH@Z
// FUNCTION: SHH 0x10ef8e80 ??$_Unguarded_partition@PAUTRecord@TTextTable@localization@@@std@@YA?AU?$pair@PAUTRecord@TTextTable@localization@@PAU123@@0@PAUTRecord@TTextTable@localization@@0@Z // FUNCTION: SHH360 0x82a02420
// FUNCTION: SHH 0x10ef9760 ??4TRecord@TTextTable@localization@@QAEAAU012@ABU012@@Z // FUNCTION: SHH360 0x829ff8d8
// FUNCTION: SHH 0x10ef97b0 ??$make_heap@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@0@Z // FUNCTION: SHH360 0x82a02af8
// FUNCTION: SHH 0x10ef9910 ?Erase@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEXPAPAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10ef99f0 ?Erase@?$TArray@PAUTTextTable@localization@@@@QAEXPAPAUTTextTable@localization@@0@Z // FUNCTION: SHH360 0x82a00310
// FUNCTION: SHH 0x10ef9ad0 ??$_Unguarded_partition@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YA?AU?$pair@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PAU1234@@0@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10ef9f10 ??$make_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10efa050 ??$_Median@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@00@Z // FUNCTION: SHH360 0x82a01680
// FUNCTION: SHH 0x10efa170 ??$_Sort_heap@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@0@Z // FUNCTION: SHH360 0x82a03cd0
// FUNCTION: SHH 0x10efa1f0 ??$_Insertion_sort1@PAUTRecord@TTextTable@localization@@U123@@std@@YAXPAUTRecord@TTextTable@localization@@00@Z // FUNCTION: SHH360 0x82a03008
// FUNCTION: SHH 0x10efa3a0 ??Mlocalization@@YA_NABUTRecord@TTextTable@0@0@Z // FUNCTION: SHH360 0x829fead8
// FUNCTION: SHH 0x10efa400 ??$_Median@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z
// FUNCTION: SHH 0x10efa510 ??$_Sort_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10efa580 ??$_Insertion_sort1@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@U1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z
// FUNCTION: SHH 0x10efa850 ??$_Med3@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@00@Z // FUNCTION: SHH360 0x82a004c8
// FUNCTION: SHH 0x10efa9b0 ??$swap@UTRecord@TTextTable@localization@@@std@@YAXAAUTRecord@TTextTable@localization@@0@Z // FUNCTION: SHH360 0x829ffc50
// FUNCTION: SHH 0x10efaa80 ??$_Adjust_heap@PAUTRecord@TTextTable@localization@@HU123@@std@@YAXPAUTRecord@TTextTable@localization@@HHU123@@Z // FUNCTION: SHH360 0x82a00650
// FUNCTION: SHH 0x10efac40 ??$unchecked_copy_backward@PAUTRecord@TTextTable@localization@@PAU123@@stdext@@YAPAUTRecord@TTextTable@localization@@PAU123@00@Z // FUNCTION: SHH360 0x82a01900
// FUNCTION: SHH 0x10efaca0 ??$_Med3@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z
// FUNCTION: SHH 0x10efad40 ??$swap@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXAAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10efadf0 ??$_Adjust_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@HU1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@HHU1234@@Z
// FUNCTION: SHH 0x10efb020 ??$_Push_heap@PAUTRecord@TTextTable@localization@@HU123@@std@@YAXPAUTRecord@TTextTable@localization@@HHU123@@Z // FUNCTION: SHH360 0x829ffd68
// FUNCTION: SHH 0x10efb150 ??$_Pop_heap_0@PAUTRecord@TTextTable@localization@@U123@@std@@YAXPAUTRecord@TTextTable@localization@@00@Z // FUNCTION: SHH360 0x82a01970
// FUNCTION: SHH 0x10efb2c0 ??$_Copy_backward_opt@PAUTRecord@TTextTable@localization@@PAU123@@std@@YAPAUTRecord@TTextTable@localization@@PAU123@00Urandom_access_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z // FUNCTION: SHH360 0x82a009d0
// FUNCTION: SHH 0x10efb370 ??$_Push_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@HU1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@HHU1234@@Z
// FUNCTION: SHH 0x10efb510 ??$_Pop_heap_0@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@U1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z
// FUNCTION: SHH 0x10efb650 ??$_Copy_backward_opt@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PAU1234@@std@@YAPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PAU1234@00Urandom_access_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z

template TArray<unsigned char>::TArray(int);
template void TArray<localization::TTextTable::TRecord>::Expand(int);
// FUNCTION: SHH360 0x829feab0 ??0TRecord@TTextTable@localization@@QAA@ABUTIDString@@HH@Z
// FUNCTION: SHH360 0x829feb40 ?ParseLine@?A0xff0c44ab@localization@@YAXQBG0AAPBG1@Z
// FUNCTION: SHH360 0x829febd0 ?SkipWhiteSpace@?A0xff0c44ab@localization@@YAXAAPBGPBG@Z
// FUNCTION: SHH360 0x829fedd0 ??0TEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@QAA@ABUTIDString@@@Z
// FUNCTION: SHH360 0x829fedf8 ??0TEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@QAA@ABUTIDString@@H@Z
// FUNCTION: SHH360 0x829ff190 ??1TEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@QAA@XZ
// FUNCTION: SHH360 0x829ff1a8 ??0TStringTable@@QAA@XZ
// FUNCTION: SHH360 0x829ff1b8 ??_GTStringTable@@IAAPAXI@Z
// FUNCTION: SHH360 0x829ff278 ?Length@?$TArray@UTRecord@TTextTable@localization@@@@QBAHXZ
// FUNCTION: SHH360 0x829ff280 ?Begin@?$TArray@UTRecord@TTextTable@localization@@@@QAAPAUTRecord@TTextTable@localization@@XZ
// FUNCTION: SHH360 0x829ff288 ?End@?$TArray@UTRecord@TTextTable@localization@@@@QAAPAUTRecord@TTextTable@localization@@XZ
// FUNCTION: SHH360 0x829ff2a8 ??0?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAA@XZ
// FUNCTION: SHH360 0x829ff300 ?OnHeapSwitch@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@UAAXXZ
// FUNCTION: SHH360 0x829ff320 ?Length@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QBAHXZ
// FUNCTION: SHH360 0x829ff3a0 ?Length@?$TArray@PAUTTextTable@localization@@@@QBAHXZ
// FUNCTION: SHH360 0x829ff3a8 ??0?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAA@XZ
// FUNCTION: SHH360 0x829ff400 ?OnHeapSwitch@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@UAAXXZ
// FUNCTION: SHH360 0x829ff420 ?Length@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QBAHXZ
// FUNCTION: SHH360 0x829ff428 ?Begin@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@XZ
// FUNCTION: SHH360 0x829ff430 ?Begin@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QBAPBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@XZ
// FUNCTION: SHH360 0x829ff438 ?End@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@XZ
// FUNCTION: SHH360 0x829ff450 ?End@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QBAPBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@XZ
// FUNCTION: SHH360 0x829ff468 ?IsPtrType@?$type_utils@UTRecord@TTextTable@localization@@@@SA_NXZ
// FUNCTION: SHH360 0x829ff470 ?IsInGlobalHeap@?$type_utils@UTRecord@TTextTable@localization@@@@SA_NABUTRecord@TTextTable@localization@@@Z
// FUNCTION: SHH360 0x829ff478 ?IsPtrType@?$type_utils@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@SA_NXZ
// FUNCTION: SHH360 0x829ff480 ?IsInGlobalHeap@?$type_utils@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@SA_NPBUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@Z
// FUNCTION: SHH360 0x829ff488 ?IsPtrType@?$type_utils@PAUTTextTable@localization@@@@SA_NXZ
// FUNCTION: SHH360 0x829ff490 ?IsInGlobalHeap@?$type_utils@PAUTTextTable@localization@@@@SA_NPBUTTextTable@localization@@@Z
// FUNCTION: SHH360 0x829ff498 ?IsPtrType@?$type_utils@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@SA_NXZ
// FUNCTION: SHH360 0x829ff4a0 ?IsInGlobalHeap@?$type_utils@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@SA_NABUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@Z
// FUNCTION: SHH360 0x829ff568 ?Begin@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAPAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@XZ
// FUNCTION: SHH360 0x829ff570 ?End@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAPAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@XZ
// FUNCTION: SHH360 0x829ff588 ?At@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAAAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@Z
// FUNCTION: SHH360 0x829ff610 ?At@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QBAABQAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@Z
// FUNCTION: SHH360 0x829ff698 ?Begin@?$TArray@PAUTTextTable@localization@@@@QAAPAPAUTTextTable@localization@@XZ
// FUNCTION: SHH360 0x829ff6a0 ?End@?$TArray@PAUTTextTable@localization@@@@QAAPAPAUTTextTable@localization@@XZ
// FUNCTION: SHH360 0x829ff7c8 ?At@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAAAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@Z
// FUNCTION: SHH360 0x829ff928 ?Allocate@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@CAPAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@Z
// FUNCTION: SHH360 0x829ff950 ??$DestroyOpt@PAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@detail@opt@@YAXPAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829ff980 ??$DestroyOpt@PAPAUTTextTable@localization@@@detail@opt@@YAXPAPAUTTextTable@localization@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829ff988 ?Allocate@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@CAPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@Z
// FUNCTION: SHH360 0x829ff9b0 ??$_Dist_type@PBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAPAHPBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@Z
// FUNCTION: SHH360 0x829ff9b8 ??$_Checked_assign_from_base@PBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAXAAPBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@ABQBU1234@@Z
// FUNCTION: SHH360 0x829ff9c8 ??_GTRecord@TTextTable@localization@@QAAPAXI@Z
// FUNCTION: SHH360 0x829ffa18 ??4TEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@QAAAAU0123@ABU0123@@Z
// FUNCTION: SHH360 0x829ffa60 ??_GTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@QAAPAXI@Z
// FUNCTION: SHH360 0x829ffab0 ??$placement_new@UTRecord@TTextTable@localization@@U123@@@YAPAUTRecord@TTextTable@localization@@PAXABU012@@Z
// FUNCTION: SHH360 0x829ffae8 ??$_Checked_base@PAUTRecord@TTextTable@localization@@@std@@YAPAUTRecord@TTextTable@localization@@AAPAU123@U_Unchanged_checked_iterator_base_type_tag@0@@Z
// FUNCTION: SHH360 0x829ffaf0 ??$UninitializedCopyOpt@PAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAPAU123@@detail@opt@@YAXPAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829ffb18 ??$UninitializedCopyOpt@PAPAUTTextTable@localization@@PAPAU12@@detail@opt@@YAXPAPAUTTextTable@localization@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829ffb40 ??$_Checked_base@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@AAPAU1234@U_Unchanged_checked_iterator_base_type_tag@0@@Z
// FUNCTION: SHH360 0x829ffb48 ??$_Checked_base@PBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAPBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@AAPBU1234@U_Unchanged_checked_iterator_base_type_tag@0@@Z
// FUNCTION: SHH360 0x829ffb50 ??0?$pair@PAUTRecord@TTextTable@localization@@PAU123@@std@@QAA@ABQAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH360 0x829ffb68 ??0?$pair@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@@std@@QAA@ABQAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x829ffb80 ??$_Dist_type@PAUTRecord@TTextTable@localization@@@std@@YAPAHPAUTRecord@TTextTable@localization@@@Z
// FUNCTION: SHH360 0x829ffb88 ??$_Val_type@PAUTRecord@TTextTable@localization@@@std@@YAPAUTRecord@TTextTable@localization@@PAU123@@Z
// FUNCTION: SHH360 0x829ffb90 ??$MoveOpt@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@detail@opt@@YAXPAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829ffbb0 ??$MoveOpt@PAUTTextTable@localization@@@detail@opt@@YAXPAPAUTTextTable@localization@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829ffbd0 ??$placement_new@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@U1234@@@YAPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAXABU0123@@Z
// FUNCTION: SHH360 0x829ffc08 ??$_Dist_type@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAPAHPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@Z
// FUNCTION: SHH360 0x829ffc10 ??$_Val_type@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@@Z
// FUNCTION: SHH360 0x829ffc18 ??$_Iter_cat@PBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YA?AUrandom_access_iterator_tag@0@ABQBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@Z
// FUNCTION: SHH360 0x829ffc20 ??$_Distance2@PBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@std@@YAXPBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0AAHUrandom_access_iterator_tag@0@@Z
// FUNCTION: SHH360 0x829ffc38 ??$_Advance@PBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@std@@YAXAAPBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@HUrandom_access_iterator_tag@0@@Z
// FUNCTION: SHH360 0x829ffce8 ??$swap@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAXAAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x829ffea0 ??$_Iter_random@PAUTRecord@TTextTable@localization@@PAU123@@std@@YA?AUrandom_access_iterator_tag@0@ABQAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH360 0x829ffea8 ??$_Ptr_cat@PAUTRecord@TTextTable@localization@@PAU123@@std@@YA?AU_Nonscalar_ptr_iterator_tag@0@AAPAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH360 0x829ffeb0 ??$_Push_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@HU1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@HHU1234@@Z
// FUNCTION: SHH360 0x829fff88 ??$_Iter_random@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@@std@@YA?AUrandom_access_iterator_tag@0@ABQAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x829fff90 ??$_Ptr_cat@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@@std@@YA?AU_Nonscalar_ptr_iterator_tag@0@AAPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x829fff98 ??$_Copy_backward_opt@PAUTRecord@TTextTable@localization@@PAU123@Uforward_iterator_tag@std@@@std@@YAPAUTRecord@TTextTable@localization@@PAU123@00Uforward_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z
// FUNCTION: SHH360 0x829ffff0 ??$_Copy_backward_opt@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@Uforward_iterator_tag@std@@@std@@YAPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@00Uforward_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z
// FUNCTION: SHH360 0x82a00040 ??A?$TArray@UTRecord@TTextTable@localization@@@@QBAABUTRecord@TTextTable@localization@@H@Z
// FUNCTION: SHH360 0x82a00048 ??A?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAAAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@Z
// FUNCTION: SHH360 0x82a00050 ??A?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QBAABQAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@Z
// FUNCTION: SHH360 0x82a00058 ??A?$TArray@PAUTTextTable@localization@@@@QAAAAPAUTTextTable@localization@@H@Z
// FUNCTION: SHH360 0x82a00060 ??A?$TArray@PAUTTextTable@localization@@@@QBAABQAUTTextTable@localization@@H@Z
// FUNCTION: SHH360 0x82a00068 ??A?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAAAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@Z
// FUNCTION: SHH360 0x82a00070 ??A?$TArray@D@@QAAAADH@Z
// FUNCTION: SHH360 0x82a00078 ??$Destroy@PAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@opt@@YAXPAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x82a00080 ??$Destroy@PAPAUTTextTable@localization@@@opt@@YAXPAPAUTTextTable@localization@@0@Z
// FUNCTION: SHH360 0x82a00088 ??$DestroyOpt@PAUTRecord@TTextTable@localization@@@detail@opt@@YAXPAUTRecord@TTextTable@localization@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a000d8 ??$UninitializedCopyOpt@PAUTRecord@TTextTable@localization@@PAU123@@detail@opt@@YAXPAUTRecord@TTextTable@localization@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a00120 ??$MoveOpt@PAUTRecord@TTextTable@localization@@PAU123@@detail@opt@@YAXPAUTRecord@TTextTable@localization@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a00190 ??$_Checked_base@PAUTRecord@TTextTable@localization@@@std@@YAPAUTRecord@TTextTable@localization@@AAPAU123@@Z
// FUNCTION: SHH360 0x82a00198 ??$UninitializedCopy@PAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAPAU123@@opt@@YAXPAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@00@Z
// FUNCTION: SHH360 0x82a001c0 ??$UninitializedCopy@PAPAUTTextTable@localization@@PAPAU12@@opt@@YAXPAPAUTTextTable@localization@@00@Z
// FUNCTION: SHH360 0x82a001e8 ??$DestroyOpt@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@detail@opt@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a00238 ??$_Checked_base@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@AAPAU1234@@Z
// FUNCTION: SHH360 0x82a00240 ??$_Checked_base@PBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAPBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@AAPBU1234@@Z
// FUNCTION: SHH360 0x82a00248 ?Erase@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAXPAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x82a002f0 ??$Move@PAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAPAU123@@opt@@YAXPAPAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@00@Z
// FUNCTION: SHH360 0x82a003b8 ??$Move@PAPAUTTextTable@localization@@PAPAU12@@opt@@YAXPAPAUTTextTable@localization@@00@Z
// FUNCTION: SHH360 0x82a003d8 ??$UninitializedCopyOpt@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@@detail@opt@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a00420 ??$MoveOpt@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@@detail@opt@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a00488 ??$_Distance@PBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@std@@YAXPBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0AAH@Z
// FUNCTION: SHH360 0x82a004a0 ??$advance@PBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@std@@YAXAAPBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@Z
// FUNCTION: SHH360 0x82a004b8 ??$iter_swap@PAUTRecord@TTextTable@localization@@PAU123@@std@@YAXPAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH360 0x82a004c0 ??$iter_swap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x82a007d0 ??$_Med3@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@00@Z
// FUNCTION: SHH360 0x82a008c8 ??$_Adjust_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@HU1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@HHU1234@@Z
// FUNCTION: SHH360 0x82a00a48 ??$_Copy_backward_opt@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@@std@@YAPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@00Urandom_access_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z
// FUNCTION: SHH360 0x82a00aa8 ??$_Pop_heap@PAUTRecord@TTextTable@localization@@HU123@@std@@YAXPAUTRecord@TTextTable@localization@@00U123@PAH@Z
// FUNCTION: SHH360 0x82a00b20 ??$_Pop_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@HU1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@00U1234@PAH@Z
// FUNCTION: SHH360 0x82a00e20 ??1?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@UAA@XZ
// FUNCTION: SHH360 0x82a00e98 ?OnHeapReset@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@UAAXXZ
// FUNCTION: SHH360 0x82a00fe0 ??_G?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82a010b0 ??$UninitializedCopy@PAUTRecord@TTextTable@localization@@PAU123@@opt@@YAXPAUTRecord@TTextTable@localization@@00@Z
// FUNCTION: SHH360 0x82a01130 ?MoveToNewBuffer@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@AAAXXZ
// FUNCTION: SHH360 0x82a01250 ??$Destroy@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@opt@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x82a01280 ?SetAllocLength@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a014b0 ?Erase@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x82a01580 ??$UninitializedCopy@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@@opt@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@00@Z
// FUNCTION: SHH360 0x82a015d0 ??$Move@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@@opt@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@00@Z
// FUNCTION: SHH360 0x82a01600 ??$_Lower_bound@PBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@U1234@H@std@@YAPBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PBU1234@0ABU1234@PAH@Z
// FUNCTION: SHH360 0x82a01730 ??$_Make_heap@PAUTRecord@TTextTable@localization@@HU123@@std@@YAXPAUTRecord@TTextTable@localization@@0PAH0@Z
// FUNCTION: SHH360 0x82a017d8 ??$_Median@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@00@Z
// FUNCTION: SHH360 0x82a01870 ??$_Make_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@HU1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0PAH0@Z
// FUNCTION: SHH360 0x82a01938 ??$unchecked_copy_backward@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@@stdext@@YAPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@00@Z
// FUNCTION: SHH360 0x82a01a30 ??$_Pop_heap_0@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@U1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@00@Z
// FUNCTION: SHH360 0x82a01ae0 ??0TStringTable_Implementation@?A0xff0c44ab@@QAA@XZ
// FUNCTION: SHH360 0x82a01cb0 ??1?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@UAA@XZ
// FUNCTION: SHH360 0x82a01d50 ?OnHeapReset@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@UAAXXZ
// FUNCTION: SHH360 0x82a01e30 ??_G?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82a02038 ?Expand@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@AAAXH@Z
// FUNCTION: SHH360 0x82a02188 ?SetAllocLength@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a022c0 ?Expand@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@AAAXH@Z
// FUNCTION: SHH360 0x82a02368 ?MoveToNewBuffer@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@AAAXXZ
// FUNCTION: SHH360 0x82a02418 ??$lower_bound@PBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@U1234@@std@@YAPBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PBU1234@0ABU1234@@Z
// FUNCTION: SHH360 0x82a02b20 ??$_Unguarded_partition@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YA?AU?$pair@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PAU1234@@0@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x82a02fe8 ??$make_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x82a031e8 ??$_Insertion_sort1@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@U1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@00@Z
// FUNCTION: SHH360 0x82a03348 ??$pop_heap@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH360 0x82a03368 ??$pop_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x82a03438 ??_GTTextTable@localization@@AAAPAXI@Z
// FUNCTION: SHH360 0x82a03498 ??1TNameTable@TStringTable_Implementation@?A0xff0c44ab@@QAA@XZ
// FUNCTION: SHH360 0x82a03888 ?Add@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAHABQAUTNameTable@TStringTable_Implementation@?A0xff0c44ab@@@Z
// FUNCTION: SHH360 0x82a03a48 ?Reserve@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a03a60 ?Add@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@@QAAHABUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@Z
// FUNCTION: SHH360 0x82a03c10 ??$LowerBound@PBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@U1234@@Std@@YAPBUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@PBU1234@0ABU1234@@Z
// FUNCTION: SHH360 0x82a03cc0 ??$_Insertion_sort@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH360 0x82a03cc8 ??$_Insertion_sort@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x82a03d28 ??$_Sort_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x82a03e08 ??ATNameTable@TStringTable_Implementation@?A0xff0c44ab@@QBAPBDABUTIDString@@@Z
// FUNCTION: SHH360 0x82a03f90 ?AccumulateKeys@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@QAAXAAU?$TArray@UTIDString@@@@@Z
// FUNCTION: SHH360 0x82a04068 ?ReserveMemory@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@AAAXAAUTTextReader@@@Z
// FUNCTION: SHH360 0x82a04118 ?UnloadLanguageTable@TStringTable_Implementation@?A0xff0c44ab@@EAAXH@Z
// FUNCTION: SHH360 0x82a041c0 ??_GTNameTable@TStringTable_Implementation@?A0xff0c44ab@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a042f8 ?GetNameTableNames@TStringTable_Implementation@?A0xff0c44ab@@EBAXAAU?$TArray@PBD@@@Z
// FUNCTION: SHH360 0x82a04488 ?Reserve@?$TArray@UTRecord@TTextTable@localization@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a045c8 ??$sort_heap@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH360 0x82a045d0 ??$sort_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x82a045d8 ??1TStringTable_Implementation@?A0xff0c44ab@@QAA@XZ
// FUNCTION: SHH360 0x82a048b8 ??$_Sort@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@H@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0H@Z
// FUNCTION: SHH360 0x82a049c8 ??$sort@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH360 0x82a049d8 ??$sort@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
// FUNCTION: SHH360 0x82a056f0 ??0TNameTable@TStringTable_Implementation@?A0xff0c44ab@@QAA@AAUTTextReader@@@Z
// FUNCTION: SHH360 0x82a049e8 ??$Sort@PAUTRecord@TTextTable@localization@@@Std@@YAXPAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH360 0x82a049f8 ??$Sort@PAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@@Std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0xff0c44ab@@0@Z
