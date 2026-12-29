// XMLSaxParser.cpp -- SAX parsing for text held in memory.
#include "XMLSaxParser.h"
#include "StdTextReader.h"
#include "TXMLAttribute.h"
#include "TSaxNode.h"
#include <string.h>

// GLOBAL: SHH 0x11de5060
char xml::TEMP_BUF[xml::TEMP_BUF_SIZE];

const char* const xml::END_COMMENT = "-->";
const char EQUALS_CHAR = '=';
const char PARAN_CHAR = '"';
const char OPEN_TAG = '<';
const char CLOSE_TAG = '>';
















void xml::TInputReader::Reset() // FUNCTION: SHH 0x10caeb20 // FUNCTION: SHH360 0x82c400c0
{
	m_pos = 0;
}

char xml::TInputReader::PeekChar() // FUNCTION: SHH 0x10caeb40 // FUNCTION: SHH360 0x82c40950
{
	int pos = GetPosition();
	char ch = ReadChar();
	SetPosition(pos);
	return ch;
}

char xml::TInputReader::ReadChar() // FUNCTION: SHH 0x10caeb70 // FUNCTION: SHH360 0x82c400d0
{
	if (IsEOF())
		return 0;

	return m_buffer[m_pos++];
}

int xml::TInputReader::PeekString(char* buf, int maxLen) // FUNCTION: SHH 0x10caebc0 // FUNCTION: SHH360 0x82c40fd0
{
	int pos = GetPosition();
	int len = ReadString(buf, maxLen);
	SetPosition(pos);
	return len;
}

int xml::TInputReader::ReadString(char* buf, int maxLen) // FUNCTION: SHH 0x10caec00 // FUNCTION: SHH360 0x82c409a0
{
	SkipSpaces();

	int len = 0;
	while (!IsEOF() && m_buffer[m_pos] != ' ' && (!maxLen || len < maxLen))
	{
		buf[len++] = m_buffer[m_pos++];
	}

	buf[len] = '\0';
	return len;
}
void xml::TInputReader::SkipSpaces() // FUNCTION: SHH 0x10caeca0 // FUNCTION: SHH360 0x82c40118
{

	while (!IsEOF() && (m_buffer[m_pos] == ' ' || m_buffer[m_pos] == '\t' || m_buffer[m_pos] == '\r' || m_buffer[m_pos] == '\n' || m_buffer[m_pos] == '\0'))
		++m_pos;
}

void xml::TInputReader::SkipOver(const char* str) // FUNCTION: SHH 0x10caed40 // FUNCTION: SHH360 0x82c401b0
{
	const char* found = strstr(m_buffer + m_pos, str);
	if (found) m_pos += found + strlen(str) - (m_buffer + m_pos);
}


























inline xml::TTag::TTag() : m_type(Meta) // FUNCTION: SHH 0x10cb0500 // FUNCTION: SHH360 0x82c41998
{
}




bool xml::IsValidNameCharacter(char ch) // FUNCTION: SHH 0x10caedc0 // FUNCTION: SHH360 0x82c40230
{
	return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == ':' || ch == '_';
}

TString xml::ReadName(xml::TInputReader& reader) // FUNCTION: SHH 0x10caee30 // FUNCTION: SHH360 0x82c40a38
{
	int pos = 0;
	char ch;
	while ((ch = reader.PeekChar()) != 0)
	{
		if (!IsValidNameCharacter(ch)) break;

		ch = reader.ReadChar();
		TEMP_BUF[pos++] = ch;
	}

	TEMP_BUF[pos] = '\0';
	return TString(static_cast<const char*>(TEMP_BUF));
}

TString xml::ReadAttrValue(xml::TInputReader& reader) // FUNCTION: SHH 0x10caeec0 // FUNCTION: SHH360 0x82c40288
{
	reader.SkipSpaces();
	int pos;
	char ch = reader.ReadChar();
	ASSERTMSG(ch == EQUALS_CHAR, TString("XML Parser Error: Expected '=' but found '%c' instead.", ch));

	reader.SkipSpaces();
	ch = reader.ReadChar();
	ASSERTMSG(ch == PARAN_CHAR, TString("XML Parser Error: Expected '\"' but found '%c' instead.", ch));
	pos = 0;
	while ((ch = reader.ReadChar()) != PARAN_CHAR)
	{

		TEMP_BUF[pos++] = ch;
	}
	TEMP_BUF[pos] = '\0';
	return TString(static_cast<const char*>(TEMP_BUF));
}

TString xml::ReadValue(xml::TInputReader& reader) // FUNCTION: SHH 0x10caf0d0 // FUNCTION: SHH360 0x82c40b80
{
	int len = 0;
	while (!reader.IsEOF())
	{
		if (reader.PeekChar() == '<') break;

		TEMP_BUF[len++] = reader.ReadChar();
	}

	TEMP_BUF[len] = '\0';
	return TString(static_cast<const char*>(TEMP_BUF));
}

bool xml::ParseAttr(xml::TNameValue& attr, xml::TInputReader& reader) // FUNCTION: SHH 0x10caf160 // FUNCTION: SHH360 0x82c40c80
{
	reader.SkipSpaces();

	attr.m_name = ReadName(reader);
	if (attr.m_name.IsEmpty())
		return false;

	attr.m_value = ReadAttrValue(reader);
	return true;
}

bool xml::ParseTag(xml::TTag& tag, xml::TInputReader& reader, bool lookAhead) // FUNCTION: SHH 0x10caf250 // STUB: SHH360 0x82c41eb8
{

	tag.m_type = TTag::Meta;
	tag.m_attrs.Clear();


	int pos = reader.GetPosition();

	reader.SkipSpaces();
	char ch = reader.ReadChar();

	while (ch != OPEN_TAG)
	{
		if (reader.IsEOF())
			return false;

		ch = reader.ReadChar();
	}

	ch = reader.PeekChar();


	if (ch == '?')
	{
		while ((ch = reader.ReadChar()) != CLOSE_TAG) {}

		tag.m_type = TTag::Meta;

		if (lookAhead)
			reader.SetPosition(pos);
		return true;
	}
	else if (ch == '!')
	{
		reader.SkipOver(END_COMMENT);

		tag.m_type = TTag::Meta;
		if (lookAhead)
			reader.SetPosition(pos);

		return true;
	}
	else if (ch == '/')
	{
		tag.m_type = TTag::Close;
		reader.ReadChar();
	}

	tag.m_name = ReadName(reader);

	if (tag.m_type != TTag::Close)
	{
		tag.m_type = TTag::Open;
		TNameValue attr;
		while (ParseAttr(attr, reader))
			tag.m_attrs.Add(attr);
	}
	reader.SkipSpaces();
	ch = reader.ReadChar();
	if (ch == '/')
	{ tag.m_type = TTag::OpenClose; reader.SkipSpaces(); ch = reader.ReadChar(); }
	ASSERTMSG(ch == CLOSE_TAG || reader.IsEOF(), TString("XML Parser Error: Expected close tag but found '%c' instead in buffer '%s' at pos '%d'.", ch, reader.GetBuffer(), reader.GetPosition()));

	if (lookAhead)
		reader.SetPosition(pos);

	return true;
}










bool xml::TSaxParserImpl::Parse(TSaxXMLHandlerInterface* eventHandler, TTextReader* textReader) // FUNCTION: SHH 0x10caf560 // FUNCTION: SHH360 0x82c404f8
{
	return Parse(eventHandler, textReader->pBuffer, textReader->nBuffer);
}

bool xml::TSaxParserImpl::Parse(TSaxXMLHandlerInterface* eventHandler, const char* data, int len) // FUNCTION: SHH 0x10caf590 // FUNCTION: SHH360 0x82c42628
{
	TInputReader reader(data, len);

	eventHandler->Event_StartDocument();

	TTag tag;
	while (ParseTag(tag, reader, false))
		ParseNode(eventHandler, tag, reader);



	ASSERTMSG(m_elementStack.IsEmpty(), TString("XML Parser Error: Elements still on stack, last element not closed was '%s'", *m_elementStack.Back()));

	eventHandler->Event_EndDocument();

	return true;
}

void xml::TSaxParserImpl::ParseNode(TSaxXMLHandlerInterface* eventHandler, const xml::TTag& tag, xml::TInputReader& reader) // FUNCTION: SHH 0x10caf760 // FUNCTION: SHH360 0x82c42250
{
	switch (tag.m_type)
	{
	case TTag::Meta:
		break;


	case TTag::Open:
	case TTag::OpenClose:
		{
			TSaxNode node;

			TXMLLeafData data(0, *tag.m_name, *tag.m_name);
			TArray<TXMLAttribute> attrs;
			attrs.Reserve(tag.m_attrs.Length());


			for (int i = 0; i < tag.m_attrs.Length(); ++i)
			{
				const char* name = *tag.m_attrs[i].m_name;
				const char* attributeValue = *tag.m_attrs[i].m_value;
				attrs.Add(TXMLAttribute(0, name, name, attributeValue));
			}
			node.m_pData = &data;
			TSaxNameAttribMap attrMap;
			attrMap.m_dataMap = &attrs;
			node.m_pAttributes = &attrMap;
			eventHandler->Event_StartElement(node);

			TString value;
			if (tag.m_type == TTag::Open)
			{
				m_elementStack.Add(tag.m_name);

				TTag nextTag;
				if (ParseTag(nextTag, reader, true) && nextTag.m_type == TTag::Close)
				{

					ASSERTMSG(!StrICmp(*nextTag.m_name, *tag.m_name), TString("XML Parser Error: Expected close element named '%s' but found '%s'.", *tag.m_name, *nextTag.m_name));
					value = ReadValue(reader);
					if (!value.IsEmpty())
						eventHandler->Event_StringLiteral(value);
				}
			}


			else
				eventHandler->Event_EndElement(tag.m_name);

			break;

		}



	case TTag::Close:

		ASSERTMSG(!m_elementStack.IsEmpty(), TString("XML Parser Error: Close element found, but not expected."));
		ASSERTMSG(!StrICmp(*m_elementStack.Back(), *tag.m_name), TString("XML Parser Error: Expected close element named '%s' but found '%s'.", *m_elementStack.Back(), *tag.m_name));
		m_elementStack.Pop();
		eventHandler->Event_EndElement(tag.m_name);
		break;
	}
}

TSaxParserInterface* xml::CreateSaxParser() // FUNCTION: SHH 0x10cafe50 // FUNCTION: SHH360 0x82c41ae8
{
	return new TSaxParserImpl;
}

void xml::DestroySaxParser(TSaxParserInterface* pParser) // FUNCTION: SHH 0x10cafef0 // FUNCTION: SHH360 0x82c40510
{
	delete pParser;
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10cb0430 ??1TNameValue@xml@@QAE@XZ // FUNCTION: SHH360 0x82c404c0
// FUNCTION: SHH 0x10cb0490 ??1TTag@xml@@QAE@XZ // FUNCTION: SHH360 0x82c41ab0
// FUNCTION: SHH 0x10cb0570 ??_GTSaxParserInterface@@UAEPAXI@Z // FUNCTION: SHH360 0x82c3ffe8
// FUNCTION: SHH 0x10cb05f0 ??_ETSaxParser@xml@@UAEPAXI@Z // FUNCTION: SHH360 0x82c40908
// FUNCTION: SHH 0x10cb0630 ??1TSaxParser@xml@@UAE@XZ // FUNCTION: SHH360 0x82c40040
// FUNCTION: SHH 0x10cb0650 ??_GTSaxParserImpl@xml@@UAEPAXI@Z // FUNCTION: SHH360 0x82c41d60
// FUNCTION: SHH 0x10cb10a0 ??_E?$TArray@UTXMLAttribute@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c410f0
// FUNCTION: SHH 0x10cb10e0 ??_E?$TArray@UTNameValue@xml@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c41500
// FUNCTION: SHH 0x10cb06d0 ?Pop@?$TArray@UTString@@@@QAE?AUTString@@XZ // FUNCTION: SHH360 0x82c41b40
// FUNCTION: SHH 0x10cb0790 ??1?$TArray@UTXMLAttribute@@@@UAE@XZ // FUNCTION: SHH360 0x82c41010
// FUNCTION: SHH 0x10cb08a0 ?OnHeapSwitch@?$TArray@UTXMLAttribute@@@@UAEXXZ // FUNCTION: SHH360 0x82c40588
// FUNCTION: SHH 0x10cb08e0 ?OnHeapReset@?$TArray@UTXMLAttribute@@@@UAEXXZ // FUNCTION: SHH360 0x82c41088
// FUNCTION: SHH 0x10cb09c0 ?Add@?$TArray@UTXMLAttribute@@@@QAEHABUTXMLAttribute@@@Z // FUNCTION: SHH360 0x82c41ba8
// FUNCTION: SHH 0x10cb0b40 ??0?$TArray@UTNameValue@xml@@@@QAE@XZ // FUNCTION: SHH360 0x82c405a8
// FUNCTION: SHH 0x10cb0bc0 ??1?$TArray@UTNameValue@xml@@@@UAE@XZ // FUNCTION: SHH360 0x82c41348
// FUNCTION: SHH 0x10cb0cc0 ?Clear@?$TArray@UTNameValue@xml@@@@QAEXXZ // FUNCTION: SHH360 0x82c413e8
// FUNCTION: SHH 0x10cb0d50 ?OnHeapSwitch@?$TArray@UTNameValue@xml@@@@UAEXXZ // FUNCTION: SHH360 0x82c40600
// FUNCTION: SHH 0x10cb0d90 ?OnHeapReset@?$TArray@UTNameValue@xml@@@@UAEXXZ // FUNCTION: SHH360 0x82c41470
// FUNCTION: SHH 0x10cb0e60 ?Add@?$TArray@UTNameValue@xml@@@@QAEHABUTNameValue@xml@@@Z // FUNCTION: SHH360 0x82c41dc0
// FUNCTION: SHH 0x10cb1120 ?SetAllocLength@?$TArray@UTXMLAttribute@@@@QAEXH@Z // FUNCTION: SHH360 0x82c41550
// FUNCTION: SHH 0x10cb1370 ?Expand@?$TArray@UTXMLAttribute@@@@AAEXH@Z // FUNCTION: SHH360 0x82c416b8
// FUNCTION: SHH 0x10cb1410 ?MoveToNewBuffer@?$TArray@UTXMLAttribute@@@@AAEXXZ // FUNCTION: SHH360 0x82c41760
// FUNCTION: SHH 0x10cb1500 ?At@?$TArray@UTNameValue@xml@@@@QBEABUTNameValue@xml@@H@Z // FUNCTION: SHH360 0x82c406d0
// FUNCTION: SHH 0x10cb15f0 ?Expand@?$TArray@UTNameValue@xml@@@@AAEXH@Z // FUNCTION: SHH360 0x82c41cb8
// FUNCTION: SHH 0x10cb1690 ?MoveToNewBuffer@?$TArray@UTNameValue@xml@@@@AAEXXZ // FUNCTION: SHH360 0x82c41810
// FUNCTION: SHH 0x10cb1710 ??$Destroy@PAUTNameValue@xml@@@opt@@YAXPAUTNameValue@xml@@0@Z // FUNCTION: SHH360 0x82c41140
// FUNCTION: SHH 0x10cb17c0 ?Erase@?$TArray@UTXMLAttribute@@@@QAEXPAUTXMLAttribute@@0@Z // FUNCTION: SHH360 0x82c40d58
// FUNCTION: SHH 0x10cb18d0 ?Allocate@?$TArray@UTXMLAttribute@@@@CAPAUTXMLAttribute@@H@Z // FUNCTION: SHH360 0x82c40758
// FUNCTION: SHH 0x10cb1920 ?SetAllocLength@?$TArray@UTNameValue@xml@@@@QAEXH@Z // FUNCTION: SHH360 0x82c418a0
// FUNCTION: SHH 0x10cb1a90 ?Allocate@?$TArray@UTNameValue@xml@@@@CAPAUTNameValue@xml@@H@Z // FUNCTION: SHH360 0x82c40788
// FUNCTION: SHH 0x10cb1ae0 ??$UninitializedCopy@PAUTNameValue@xml@@PAU12@@opt@@YAXPAUTNameValue@xml@@00@Z // FUNCTION: SHH360 0x82c41210
// FUNCTION: SHH 0x10cb1bc0 ?Erase@?$TArray@UTNameValue@xml@@@@QAEXPAUTNameValue@xml@@0@Z // FUNCTION: SHH360 0x82c41240
// FUNCTION: SHH 0x10cb1cc0 ??$MoveOpt@PAUTNameValue@xml@@PAU12@@detail@opt@@YAXPAUTNameValue@xml@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82c40f60





// FUNCTION: SHH360 0x82c3ffd8 ??1TSaxParserInterface@@UAA@XZ
// FUNCTION: SHH360 0x82c40030 ??0TSaxParserInterface@@QAA@XZ
// FUNCTION: SHH360 0x82c40050 ??0TSaxNameAttribMap@@AAA@XZ
// FUNCTION: SHH360 0x82c40060 ??0TSaxNode@@AAA@XZ
// FUNCTION: SHH360 0x82c40070 ??0TInputReader@xml@@QAA@PBDH@Z
// FUNCTION: SHH360 0x82c40088 ?SetPosition@TInputReader@xml@@QAAXH@Z
// FUNCTION: SHH360 0x82c40090 ?GetPosition@TInputReader@xml@@QBAHXZ
// FUNCTION: SHH360 0x82c40098 ?IsEOF@TInputReader@xml@@QBA_NXZ
// FUNCTION: SHH360 0x82c400b8 ?GetBuffer@TInputReader@xml@@QBAPBDXZ
// FUNCTION: SHH360 0x82c40488 ??0TNameValue@xml@@QAA@XZ
// FUNCTION: SHH360 0x82c40530 ??0?$TArray@UTXMLAttribute@@@@QAA@XZ
// FUNCTION: SHH360 0x82c40620 ?Length@?$TArray@UTNameValue@xml@@@@QBAHXZ
// FUNCTION: SHH360 0x82c40628 ??0TNameValue@xml@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82c40670 ?IsPtrType@?$type_utils@UTXMLAttribute@@@@SA_NXZ
// FUNCTION: SHH360 0x82c40678 ?IsInGlobalHeap@?$type_utils@UTXMLAttribute@@@@SA_NABUTXMLAttribute@@@Z
// FUNCTION: SHH360 0x82c40680 ?IsPtrType@?$type_utils@UTNameValue@xml@@@@SA_NXZ
// FUNCTION: SHH360 0x82c40688 ?IsInGlobalHeap@?$type_utils@UTNameValue@xml@@@@SA_NABUTNameValue@xml@@@Z
// FUNCTION: SHH360 0x82c40690 ?Begin@?$TArray@UTXMLAttribute@@@@QAAPAUTXMLAttribute@@XZ
// FUNCTION: SHH360 0x82c40698 ?End@?$TArray@UTXMLAttribute@@@@QAAPAUTXMLAttribute@@XZ
// FUNCTION: SHH360 0x82c406b0 ?Begin@?$TArray@UTNameValue@xml@@@@QAAPAUTNameValue@xml@@XZ
// FUNCTION: SHH360 0x82c406b8 ?End@?$TArray@UTNameValue@xml@@@@QAAPAUTNameValue@xml@@XZ
// FUNCTION: SHH360 0x82c40780 ??$DestroyOpt@PAUTXMLAttribute@@@detail@opt@@YAXPAUTXMLAttribute@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82c407b0 ??_GTNameValue@xml@@QAAPAXI@Z
// FUNCTION: SHH360 0x82c40810 ??4TNameValue@xml@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82c40858 ??$placement_new@UTXMLAttribute@@U1@@@YAPAUTXMLAttribute@@PAXABU0@@Z
// FUNCTION: SHH360 0x82c40890 ??$placement_new@UTNameValue@xml@@U12@@@YAPAUTNameValue@xml@@PAXABU01@@Z
// FUNCTION: SHH360 0x82c408e8 ??0TSaxParser@xml@@IAA@XZ
// FUNCTION: SHH360 0x82c40d38 ?Back@?$TArray@UTString@@@@QAAAAUTString@@XZ
// FUNCTION: SHH360 0x82c40d48 ??A?$TArray@UTNameValue@xml@@@@QBAABUTNameValue@xml@@H@Z
// FUNCTION: SHH360 0x82c40d50 ??$Destroy@PAUTXMLAttribute@@@opt@@YAXPAUTXMLAttribute@@0@Z
// FUNCTION: SHH360 0x82c40e20 ??$DestroyOpt@PAUTNameValue@xml@@@detail@opt@@YAXPAUTNameValue@xml@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82c40e78 ??$UninitializedCopyOpt@PAUTXMLAttribute@@PAU1@@detail@opt@@YAXPAUTXMLAttribute@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82c40ec0 ??$MoveOpt@PAUTXMLAttribute@@PAU1@@detail@opt@@YAXPAUTXMLAttribute@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82c40f08 ??$UninitializedCopyOpt@PAUTNameValue@xml@@PAU12@@detail@opt@@YAXPAUTNameValue@xml@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82c41170 ??$UninitializedCopy@PAUTXMLAttribute@@PAU1@@opt@@YAXPAUTXMLAttribute@@00@Z
// FUNCTION: SHH360 0x82c411c0 ??$Move@PAUTXMLAttribute@@PAU1@@opt@@YAXPAUTXMLAttribute@@00@Z
// FUNCTION: SHH360 0x82c41318 ??$Move@PAUTNameValue@xml@@PAU12@@opt@@YAXPAUTNameValue@xml@@00@Z
// FUNCTION: SHH360 0x82c419f8 ??0TSaxParserImpl@xml@@QAA@XZ
// FUNCTION: SHH360 0x82c41a70 ??1TSaxParserImpl@xml@@UAA@XZ
// FUNCTION: SHH360 0x82c41b90 ?Reserve@?$TArray@UTXMLAttribute@@@@QAAXH@Z
