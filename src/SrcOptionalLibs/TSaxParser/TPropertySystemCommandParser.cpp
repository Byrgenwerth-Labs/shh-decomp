#include "TPropertySystemCommandParser.h"
#include "TSaxParser.h"
#include "../../Slayer/Standard/StdAssert.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
#include "../../Slayer/Standard/StdTextReader.h"
#include "../../Slayer/Standard/TSaxNode.h"
#ifdef _XBOX
#include <xtl.h>
#else
#include <windows.h>
#endif







TPropertySystemCommandParser::TPropertySystemXMLParser::TPropertySystemXMLParser(TArray<TPropertyPair>& dProps) : m_dProps(dProps) // FUNCTION: SHH 0x10cc0660 // FUNCTION: SHH360 0x829d5278
{
}




TPropertySystemCommandParser::TPropertySystemXMLParser::~TPropertySystemXMLParser() // FUNCTION: SHH 0x10cc06f0 // FUNCTION: SHH360 0x829d4f48
{
}




bool TPropertySystemCommandParser::TPropertySystemXMLParser::Event_StartDocument() // FUNCTION: SHH 0x10cc0770 // FUNCTION: SHH360 0x829d4fb0
{
	m_bIgnoreNextElement = true;
	return true;
}



bool TPropertySystemCommandParser::TPropertySystemXMLParser::Event_EndDocument() // FUNCTION: SHH 0x10cc0790 // FUNCTION: SHH360 0x829d4fc8
{
	return true;
}



bool TPropertySystemCommandParser::TPropertySystemXMLParser::Event_StartElement(const TSaxNode& node) // FUNCTION: SHH 0x10cc07a0 // FUNCTION: SHH360 0x829d4fd0
{
	if (m_bIgnoreNextElement)
		m_bIgnoreNextElement = false;
	else
	{
		m_currentPair.name = node.GetQualifiedName();
		m_currentPair.value.Empty();
		m_currentElementString.Empty();
	}

	return true;
}



bool TPropertySystemCommandParser::TPropertySystemXMLParser::Event_EndElement(const TString& qName) // FUNCTION: SHH 0x10cc0800 // FUNCTION: SHH360 0x829d5978
{
	if (m_currentPair.name == qName)
	{
		m_currentPair.value = m_currentElementString;
		m_dProps.Add(m_currentPair);
	}

	return true;
}



bool TPropertySystemCommandParser::TPropertySystemXMLParser::Event_StringLiteral(const TString& stringLiteral) // FUNCTION: SHH 0x10cc0880 // FUNCTION: SHH360 0x829d5038
{
	m_currentElementString.Append(stringLiteral);
	return true;
}

void TPropertySystemCommandParser::TPropertySystemXMLParser::Event_Error(TSaxXMLHandlerInterface::ErrorCodes errorCode, const TString& errorString) // FUNCTION: SHH 0x10cc08a0 // FUNCTION: SHH360 0x829d5060
{
	ASSERTMSG(FALSE, errorString);
}




bool TPropertySystemCommandParser::ParseCommandLine(unsigned int argc, const char** argv, TArray<TPropertyPair>& dProps) // FUNCTION: SHH 0x10cc0950 // FUNCTION: SHH360 0x829d59e8
{
	for (unsigned int i = 0; i < argc; i++)
	{
		TString thisStr(argv[i]);
		int separator = thisStr.InStr("=");
		if (separator != -1)
		{
			TPropertyPair propPair;
			propPair.name = thisStr.Left(separator);
			propPair.value = thisStr.GetSubStr(separator + 1);
			dProps.Add(propPair);
		}
	}
	return dProps.Length() > 0;
}




bool TPropertySystemCommandParser::ParsePropertyXML(TTextReader* pPropertyText, TArray<TPropertyPair>& dProps) // FUNCTION: SHH 0x10cc0aa0 // FUNCTION: SHH360 0x829d5330
{
	if (!pPropertyText || !pPropertyText->nBuffer)
		return false;

	TSaxParserInterface* pParser = TSaxParser::CreateParser(SAX_PARSIFAL);
	if (!pParser)
		return false;

	TPropertySystemXMLParser propertyParser(dProps);
	if (!pParser->Parse(&propertyParser, pPropertyText))
		return false;

	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10cc0c90 ??_ETPropertySystemXMLParser@TPropertySystemCommandParser@@UAEPAXI@Z // FUNCTION: SHH360 0x829d52c8
// FUNCTION: SHH 0x10cc0cd0 ??1TPropertyPair@@QAE@XZ // FUNCTION: SHH360 0x829d4f10
// FUNCTION: SHH 0x10cc0d30 ?Add@?$TArray@UTPropertyPair@@@@QAEHABUTPropertyPair@@@Z // FUNCTION: SHH360 0x829d5880
// FUNCTION: SHH 0x10cc0f70 ?Expand@?$TArray@UTPropertyPair@@@@AAEXH@Z // FUNCTION: SHH360 0x829d57d8
// FUNCTION: SHH 0x10cc1010 ?MoveToNewBuffer@?$TArray@UTPropertyPair@@@@AAEXXZ // FUNCTION: SHH360 0x829d5650
// FUNCTION: SHH 0x10cc1090 ?SetAllocLength@?$TArray@UTPropertyPair@@@@QAEXH@Z // FUNCTION: SHH360 0x829d56e0
// FUNCTION: SHH 0x10cc1200 ?Allocate@?$TArray@UTPropertyPair@@@@CAPAUTPropertyPair@@H@Z // FUNCTION: SHH360 0x829d5150
// FUNCTION: SHH 0x10cc1250 ??$UninitializedCopy@PAUTPropertyPair@@PAU1@@opt@@YAXPAUTPropertyPair@@00@Z // FUNCTION: SHH360 0x829d5518
// FUNCTION: SHH 0x10cc1330 ?Erase@?$TArray@UTPropertyPair@@@@QAEXPAUTPropertyPair@@0@Z // FUNCTION: SHH360 0x829d5548
// FUNCTION: SHH 0x10cc1430 ??$Destroy@PAUTPropertyPair@@@opt@@YAXPAUTPropertyPair@@0@Z // FUNCTION: SHH360 0x829d54e8
// FUNCTION: SHH 0x10cc14e0 ??$MoveOpt@PAUTPropertyPair@@PAU1@@detail@opt@@YAXPAUTPropertyPair@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x829d5478
// FUNCTION: SHH360 0x829d4e58 ?GetQualifiedName@TSaxNode@@QBAPBDXZ
// FUNCTION: SHH360 0x829d4e68 ??0TSaxXMLHandlerInterface@@QAA@XZ
// FUNCTION: SHH360 0x829d4e90 ??_GTSaxXMLHandlerInterface@@UAAPAXI@Z
// FUNCTION: SHH360 0x829d4ed8 ??0TPropertyPair@@QAA@XZ
// FUNCTION: SHH360 0x829d50d0 ?Length@?$TArray@UTPropertyPair@@@@QBAHXZ
// FUNCTION: SHH360 0x829d50d8 ??0TPropertyPair@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x829d5120 ?IsPtrType@?$type_utils@UTPropertyPair@@@@SA_NXZ
// FUNCTION: SHH360 0x829d5128 ?IsInGlobalHeap@?$type_utils@UTPropertyPair@@@@SA_NABUTPropertyPair@@@Z
// FUNCTION: SHH360 0x829d5130 ?Begin@?$TArray@UTPropertyPair@@@@QAAPAUTPropertyPair@@XZ
// FUNCTION: SHH360 0x829d5138 ?End@?$TArray@UTPropertyPair@@@@QAAPAUTPropertyPair@@XZ
// FUNCTION: SHH360 0x829d5178 ??_GTPropertyPair@@QAAPAXI@Z
// FUNCTION: SHH360 0x829d51d8 ??4TPropertyPair@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x829d5220 ??$placement_new@UTPropertyPair@@U1@@@YAPAUTPropertyPair@@PAXABU0@@Z
// FUNCTION: SHH360 0x829d53c8 ??$DestroyOpt@PAUTPropertyPair@@@detail@opt@@YAXPAUTPropertyPair@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829d5420 ??$UninitializedCopyOpt@PAUTPropertyPair@@PAU1@@detail@opt@@YAXPAUTPropertyPair@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829d5620 ??$Move@PAUTPropertyPair@@PAU1@@opt@@YAXPAUTPropertyPair@@00@Z
