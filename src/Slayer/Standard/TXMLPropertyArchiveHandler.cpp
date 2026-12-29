#include "TXMLPropertyArchiveHandler.h"
#include "TXMLPropertyLinks.h"
#include "TXMLAttribute.h"
#include "TSaxNode.h"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
#ifdef _XBOX
#include <xtl.h>
#else
#include <windows.h>
#endif










TXMLPropertyArchiveHandler::TXMLPropertyArchiveHandler() : m_fatalError(false), m_pRoot(0) // FUNCTION: SHH 0x10cb1e30 // FUNCTION: SHH360 0x82c42fc0
{
}



TXMLPropertyArchiveHandler::~TXMLPropertyArchiveHandler() // FUNCTION: SHH 0x10cb1eb0 // FUNCTION: SHH360 0x82c43030
{
	Cleanup();
}



void TXMLPropertyArchiveHandler::Cleanup() // FUNCTION: SHH 0x10cb1f30 // FUNCTION: SHH360 0x82c427c8
{
	delete m_pRoot;
	m_pRoot = 0;
}



bool TXMLPropertyArchiveHandler::Event_StartDocument() // FUNCTION: SHH 0x10cb1f80 // FUNCTION: SHH360 0x82c43320
{
	m_nodeStack.Clear();
	ASSERTMSG(!m_pRoot, TString("Serializing new XML doc and previous tree in memory was never deallocated!"));
	m_pRoot = new TXMLPropNodeLink("Root");
	m_nodeStack.Add(m_pRoot);
	m_fatalError = false;
	return true;
}



bool TXMLPropertyArchiveHandler::Event_EndDocument() // FUNCTION: SHH 0x10cb2110 // FUNCTION: SHH360 0x82c42818
{
	return !m_fatalError;
}



bool TXMLPropertyArchiveHandler::Event_StartElement(const TSaxNode& node) // FUNCTION: SHH 0x10cb2130 // FUNCTION: SHH360 0x82c43450
{
	TXMLPropNodeLink* pNode = new TXMLPropNodeLink(node.GetQualifiedName());
	m_nodeStack.Back()->AddChild(pNode);
	m_nodeStack.Add(pNode);

	for (int i = 0, n = node.GetAttributeMap().Length(); i < n; ++i)
	{
		const TXMLAttribute* pAttr = node.GetAttributeMap().GetAttribute(i);
		pNode->AddAttr(new TXMLPropAttrLink(pAttr->GetQualifiedName(), pAttr->GetValue()));
	}
	return !m_fatalError;
}



bool TXMLPropertyArchiveHandler::Event_EndElement(const TString& name) // FUNCTION: SHH 0x10cb2400 // FUNCTION: SHH360 0x82c431e8
{
	m_nodeStack.Pop();

	return !m_fatalError;
}



bool TXMLPropertyArchiveHandler::Event_StringLiteral(const TString& stringLiteral) // FUNCTION: SHH 0x10cb2430 // FUNCTION: SHH360 0x82c42a40
{
	m_nodeStack.Back()->SetValue(new TXMLPropValueLink(stringLiteral));

	return !m_fatalError;
}



void TXMLPropertyArchiveHandler::Event_Error(TSaxXMLHandlerInterface::ErrorCodes errorCode, const TString& errorString) // FUNCTION: SHH 0x10cb24f0 // FUNCTION: SHH360 0x82c42ab8
{
	TString trace("XML Serialization failed: '%s'\n\nLast File: '%s'\nNode stack trace: \n", *errorString, *m_debugLastFile);
	for (int i = m_nodeStack.Length() - 1; i >= 0; --i)
		trace.Append(TString("\t%s\n", *m_nodeStack[i]->GetName()));

	ASSERTMSG(FALSE, trace);
	m_fatalError = true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10cb2890 ??_ETSaxXMLHandlerInterface@@UAEPAXI@Z
// FUNCTION: SHH 0x10cb28d0 ??_ETXMLPropertyArchiveHandler@@UAEPAXI@Z // FUNCTION: SHH360 0x82c43198
// FUNCTION: SHH 0x10cb2c60 ??_G?$TArray@PAUTXMLPropNodeLink@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c42d20

// FUNCTION: SHH 0x10cb2910 ??0?$TArray@PAUTXMLPropNodeLink@@@@QAE@XZ // FUNCTION: SHH360 0x82c42828
// FUNCTION: SHH 0x10cb2990 ??1?$TArray@PAUTXMLPropNodeLink@@@@UAE@XZ // FUNCTION: SHH360 0x82c42bf8
// FUNCTION: SHH 0x10cb2a80 ?Clear@?$TArray@PAUTXMLPropNodeLink@@@@QAEXXZ // FUNCTION: SHH360 0x82c42c70
// FUNCTION: SHH 0x10cb2b00 ?OnHeapSwitch@?$TArray@PAUTXMLPropNodeLink@@@@UAEXXZ // FUNCTION: SHH360 0x82c42880
// FUNCTION: SHH 0x10cb2b40 ?OnHeapReset@?$TArray@PAUTXMLPropNodeLink@@@@UAEXXZ // FUNCTION: SHH360 0x82c42cb8
// FUNCTION: SHH 0x10cb2c00 ?Pop@?$TArray@PAUTXMLPropNodeLink@@@@QAEPAUTXMLPropNodeLink@@XZ // FUNCTION: SHH360 0x82c430a8
// FUNCTION: SHH 0x10cb2ca0 ?At@?$TArray@PAUTXMLPropNodeLink@@@@QAEAAPAUTXMLPropNodeLink@@H@Z // FUNCTION: SHH360 0x82c428c8
// FUNCTION: SHH 0x10cb2d90 ?Add@?$TArray@PAUTXMLPropNodeLink@@@@QAEHABQAUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82c43238
// FUNCTION: SHH 0x10cb2ef0 ?Erase@?$TArray@PAUTXMLPropNodeLink@@@@QAEXPAPAUTXMLPropNodeLink@@0@Z // FUNCTION: SHH360 0x82c42d70
// FUNCTION: SHH 0x10cb2fd0 ?Expand@?$TArray@PAUTXMLPropNodeLink@@@@AAEXH@Z // FUNCTION: SHH360 0x82c430f0
// FUNCTION: SHH 0x10cb3070 ?MoveToNewBuffer@?$TArray@PAUTXMLPropNodeLink@@@@AAEXXZ // FUNCTION: SHH360 0x82c42e18
// FUNCTION: SHH 0x10cb3120 ?SetAllocLength@?$TArray@PAUTXMLPropNodeLink@@@@QAEXH@Z // FUNCTION: SHH360 0x82c42ea8
// FUNCTION: SHH 0x10cb32d0 ?Allocate@?$TArray@PAUTXMLPropNodeLink@@@@CAPAPAUTXMLPropNodeLink@@H@Z // FUNCTION: SHH360 0x82c42968
// FUNCTION: SHH360 0x82c427b0 ?SetValue@TXMLPropNodeLink@@QAAXPAUTXMLPropValueLink@@@Z
// FUNCTION: SHH360 0x82c427b8 ?GetValue@TXMLAttribute@@QBAPBDXZ
// FUNCTION: SHH360 0x82c427c0 ?GetAttributeMap@TSaxNode@@QBAABUTSaxNameAttribMap@@XZ
// FUNCTION: SHH360 0x82c428a0 ?Length@?$TArray@PAUTXMLPropNodeLink@@@@QBAHXZ
// FUNCTION: SHH360 0x82c428a8 ?Begin@?$TArray@PAUTXMLPropNodeLink@@@@QAAPAPAUTXMLPropNodeLink@@XZ
// FUNCTION: SHH360 0x82c428b0 ?End@?$TArray@PAUTXMLPropNodeLink@@@@QAAPAPAUTXMLPropNodeLink@@XZ
// FUNCTION: SHH360 0x82c42950 ?IsPtrType@?$type_utils@PAUTXMLPropNodeLink@@@@SA_NXZ
// FUNCTION: SHH360 0x82c42958 ?IsInGlobalHeap@?$type_utils@PAUTXMLPropNodeLink@@@@SA_NPBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82c42960 ??$DestroyOpt@PAPAUTXMLPropNodeLink@@@detail@opt@@YAXPAPAUTXMLPropNodeLink@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c42990 ??$UninitializedCopyOpt@PAPAUTXMLPropNodeLink@@PAPAU1@@detail@opt@@YAXPAPAUTXMLPropNodeLink@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c429b8 ??$MoveOpt@PAUTXMLPropNodeLink@@@detail@opt@@YAXPAPAUTXMLPropNodeLink@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c429d8 ?Back@?$TArray@PAUTXMLPropNodeLink@@@@QAAAAPAUTXMLPropNodeLink@@XZ
// FUNCTION: SHH360 0x82c429e8 ??A?$TArray@PAUTXMLPropNodeLink@@@@QAAAAPAUTXMLPropNodeLink@@H@Z
// FUNCTION: SHH360 0x82c429f0 ??$Destroy@PAPAUTXMLPropNodeLink@@@opt@@YAXPAPAUTXMLPropNodeLink@@0@Z
// FUNCTION: SHH360 0x82c429f8 ??$UninitializedCopy@PAPAUTXMLPropNodeLink@@PAPAU1@@opt@@YAXPAPAUTXMLPropNodeLink@@00@Z
// FUNCTION: SHH360 0x82c42a20 ??$Move@PAPAUTXMLPropNodeLink@@PAPAU1@@opt@@YAXPAPAUTXMLPropNodeLink@@00@Z
