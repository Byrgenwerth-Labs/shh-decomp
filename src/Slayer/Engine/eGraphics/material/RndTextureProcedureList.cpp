#include "RndTextureProcedureList.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "RndTextureProcedure_TextureHint.h"
#include "RndTextureProcedure_Damage.h"
#include "RndTextureProcedure_ProjectedDamage.h"
#include "RndTextureProcedure_DynamicWater.h"
#include "XMLDataLoader.hpp"
#include "StdTextReader.h"
#include "Standard.h"
static inline TResourceManager* IResource() { return IStandard->base.pIF->pRes; }
#include "../../../../SrcOptionalLibs/TSaxParser/TSaxParser.h"










TRndTextureProcedure* TRndTextureProcedureList::FindProcedure(TRndTextureProcedure::ProcedureType type) // FUNCTION: SHH 0x1106ea10 // FUNCTION: SHH360 0x828844a0
{
	for (int i = 0; i < m_ProcedureList.Length(); ++i)
	{
		TRndTextureProcedure* pProcedure = m_ProcedureList[i];
		if (pProcedure->GetType() == type)
			return pProcedure;
	}
	return 0;
}


TRndTextureProcedure* TRndTextureProcedureList::FindProcedure(const TIDString& idsName) // FUNCTION: SHH 0x1106ea70 // FUNCTION: SHH360 0x82884560
{
	for (int i = 0; i < m_ProcedureList.Length(); ++i)
	{
		TRndTextureProcedure* pProcedure = m_ProcedureList[i];
		if (pProcedure->GetName() == idsName)
			return pProcedure;
	}
	return 0;
}



void TRndTextureProcedureList::AddProcedure(TRndTextureProcedure* pProcedure) // FUNCTION: SHH 0x1106eb60 // FUNCTION: SHH360 0x828851a8
{
	ASSERT(!m_ProcedureList.Contains( pProcedure ));

	if (m_ProcedureList.Contains(pProcedure))
		return;

#ifdef _XBOX
	m_AddList.Add(pProcedure);
#else
	m_ProcedureList.Add(pProcedure);
	pProcedure->ReferenceCountIncrement();
#endif
}

void TRndTextureProcedureList::RemoveProcedure(TRndTextureProcedure* pProcedure) // FUNCTION: SHH 0x1106ebf0 // FUNCTION: SHH360 0x82885298
{
	ASSERT(m_ProcedureList.Contains( pProcedure ));

	if (!m_ProcedureList.Contains(pProcedure))
		return;

#ifdef _XBOX
	m_RemoveList.Add(pProcedure);
#else
	m_ProcedureList.RemoveItem(pProcedure);
	pProcedure->ReferenceCountDecrement();
#endif
}
void TRndTextureProcedureList::ClearList() // FUNCTION: SHH 0x1106ec80 // STUB: SHH360 0x82885388
{
	for (int i = m_ProcedureList.Length() - 1; i >= 0; --i)
		RemoveProcedure(m_ProcedureList[i]);
}




inline TRndTextureProcedure* TRndTextureProcedureConstructor::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x1106fe60 // FUNCTION: SHH360 0x82883e48
{
	if (StrICmp(name, "TRndTextureProcedure") == 0)
	{
		TRndTextureProcedure_TextureHint* pProc = new TRndTextureProcedure_TextureHint(); pProc->XML_Serialize(f); return pProc;
	}
	if (StrICmp(name, "TRndTextureProcedure") == 0)
	{
		TRndTextureProcedure_Damage* pProc = new TRndTextureProcedure_Damage(); pProc->XML_Serialize(f); return pProc;
	}
	if (StrICmp(name, "TRndTextureProcedure") == 0)
	{
		TRndTextureProcedure_ProjectedDamage* pProc = new TRndTextureProcedure_ProjectedDamage(); pProc->XML_Serialize(f); return pProc;
	}
	if (StrICmp(name, "TRndTextureProcedure_DynamicWater") == 0)
	{
		TRndTextureProcedure_DynamicWater* pProc = new TRndTextureProcedure_DynamicWater(); pProc->XML_Serialize(f); return pProc;
	}
	return 0;
}void TRndTextureProcedureList::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1106ece0 // FUNCTION: SHH360 0x82885790
{







	f.XML_ElementInstanceList(TRndTextureProcedureConstructor(), loadedProcedures, INT_MAX);
	if (f.XML_IsReading())
		for (int i = 0; i < loadedProcedures.Length(); ++i)
			AddProcedure(loadedProcedures[i]);
}




void TRndTextureProcedureList::PopulateFromXML(const char* filename) // FUNCTION: SHH 0x1106ed80 // FUNCTION: SHH360 0x82885ae0
{



	TXMLTextReaderParams params;
	TResource<TTextReader> textReader;
	IResource()->GetResource(textReader, TFileName(filename), 0x15);
	IResource()->Lock(textReader, &params);

	if (textReader.IsPtrValid())
	{
		TXMLPropertyArchiveHandler xmlReader;
		TSaxParserInterface* xmlParser = xml::CreateSaxParser();

		if (xmlParser)
		{
			if (xmlParser->Parse(&xmlReader, textReader.GetPtr()))
			{
				xmlReader.XML_DeserializeText(0, *this, *textReader.GetPtr(), xmlParser);
			}
			TSaxParser::DestroyParser(xmlParser);
		}
	}

	IResource()->Unlock(textReader);

}
void TRndTextureProcedureList::SynchronizeForMultithreading() // FUNCTION: SHH 0x1106f010 // FUNCTION: SHH360 0x82885450
{
#ifdef _XBOX



	for (int i = 0; i < m_AddList.Length(); ++i)
	{
		m_ProcedureList.Add(m_AddList[i]);
		m_AddList[i]->ReferenceCountIncrement();
	}
	m_AddList.Clear();

	for (int i = 0; i < m_RemoveList.Length(); ++i)
	{
		m_ProcedureList.RemoveItem(m_RemoveList[i]);
		m_RemoveList[i]->ReferenceCountDecrement();
	}
	m_RemoveList.Clear();
#endif
}
TRndTextureProcedureList::~TRndTextureProcedureList() // FUNCTION: SHH 0x1106f020 // FUNCTION: SHH360 0x82884a18
{


	for (int i = 0; i < m_ProcedureList.Length(); ++i)
		m_ProcedureList[i]->ReferenceCountDecrement();
	m_ProcedureList.Clear();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1106fa20 ??_E?$TArray@PAVTRndTextureProcedure@@@@UAEPAXI@Z // FUNCTION: SHH360 0x828847c0
// FUNCTION: SHH 0x1106f270 ?GetName@TRndTextureProcedure@@QBE?AUTIDString@@XZ // FUNCTION: SHH360 0x82883d50
// FUNCTION: SHH 0x1106f2c0 ?ReferenceCountDecrement@TRndTextureProcedure@@QAEXXZ // FUNCTION: SHH360 0x82883d90
// FUNCTION: SHH 0x1106f3a0 ??1?$TArray@PAVTRndTextureProcedure@@@@UAE@XZ // FUNCTION: SHH360 0x82884678
// FUNCTION: SHH 0x1106f490 ?Clear@?$TArray@PAVTRndTextureProcedure@@@@QAEXXZ // FUNCTION: SHH360 0x82884710
// FUNCTION: SHH 0x1106f510 ?OnHeapSwitch@?$TArray@PAVTRndTextureProcedure@@@@UAEXXZ // FUNCTION: SHH360 0x828846f0
// FUNCTION: SHH 0x1106f550 ?OnHeapReset@?$TArray@PAVTRndTextureProcedure@@@@UAEXXZ // FUNCTION: SHH360 0x82884758
// FUNCTION: SHH 0x1106f610 ?Add@?$TArray@PAVTRndTextureProcedure@@@@QAEHABQAVTRndTextureProcedure@@@Z // FUNCTION: SHH360 0x82884f60
// FUNCTION: SHH 0x1106f770 ?Contains@?$TArray@PAVTRndTextureProcedure@@@@QBE_NABQAVTRndTextureProcedure@@@Z // FUNCTION: SHH360 0x82884028
// FUNCTION: SHH 0x1106f7d0 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyFormatter@@QAEXABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z // FUNCTION: SHH360 0x828856f0
// FUNCTION: SHH 0x1106f930 ??$XML_DeserializeText@UTRndTextureProcedureList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTRndTextureProcedureList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82885a20
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TRndTextureProcedureList>(char const*, TRndTextureProcedureList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x1106fa60 ?At@?$TArray@PAVTRndTextureProcedure@@@@QAEAAPAVTRndTextureProcedure@@H@Z // FUNCTION: SHH360 0x828840a0
// FUNCTION: SHH 0x1106fb50 ?Remove@?$TArray@PAVTRndTextureProcedure@@@@QAE_NH@Z // FUNCTION: SHH360 0x82884810
// FUNCTION: SHH 0x1106fbc0 ?Idx@?$TArray@PAVTRndTextureProcedure@@@@QBEHABQAVTRndTextureProcedure@@@Z // FUNCTION: SHH360 0x82884128
// FUNCTION: SHH 0x1106fc20 ?Expand@?$TArray@PAVTRndTextureProcedure@@@@AAEXH@Z // FUNCTION: SHH360 0x82884ca8
// FUNCTION: SHH 0x1106fcc0 ?MoveToNewBuffer@?$TArray@PAVTRndTextureProcedure@@@@AAEXXZ // FUNCTION: SHH360 0x82884870
// FUNCTION: SHH 0x1106fd70 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z // FUNCTION: SHH360 0x82885040
// FUNCTION: SHH 0x11070100 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z // FUNCTION: SHH360 0x828850f0
// FUNCTION: SHH 0x11070220 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z // FUNCTION: SHH360 0x82884d50
// FUNCTION: SHH 0x11070420 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z // FUNCTION: SHH360 0x82884240
// FUNCTION: SHH 0x11070550 ??$Deserialize@UTRndTextureProcedureList@@@TXMLPropertyFormatter@@AAEXPBDAAUTRndTextureProcedureList@@PBUTXMLPropNodeLink@@@Z // Recover the formatter's node-linked Deserialize template. // FUNCTION: SHH360 0x828858f0
template void TXMLPropertyFormatter::Deserialize<TRndTextureProcedureList>(char const*, TRndTextureProcedureList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x11070730 ?Erase@?$TArray@PAVTRndTextureProcedure@@@@QAEXPAPAVTRndTextureProcedure@@0@Z // FUNCTION: SHH360 0x828843b0
// FUNCTION: SHH 0x11070810 ?SetAllocLength@?$TArray@PAVTRndTextureProcedure@@@@QAEXH@Z // FUNCTION: SHH360 0x82884900
// FUNCTION: SHH 0x110709c0 ?Allocate@?$TArray@PAVTRndTextureProcedure@@@@CAPAPAVTRndTextureProcedure@@H@Z // FUNCTION: SHH360 0x82884170

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82883fa0 ?GetPtr@?$TResource@UTTextReader@@@@QAAPAUTTextReader@@XZ
// FUNCTION: SHH360 0x82884020 ?Length@?$TArray@PAVTRndTextureProcedure@@@@QBAHXZ
// FUNCTION: SHH360 0x82884070 ?IsPtrType@?$type_utils@PAVTRndTextureProcedure@@@@SA_NXZ
// FUNCTION: SHH360 0x82884078 ?IsInGlobalHeap@?$type_utils@PAVTRndTextureProcedure@@@@SA_NPBVTRndTextureProcedure@@@Z
// FUNCTION: SHH360 0x82884080 ?Begin@?$TArray@PAVTRndTextureProcedure@@@@QAAPAPAVTRndTextureProcedure@@XZ
// FUNCTION: SHH360 0x82884088 ?End@?$TArray@PAVTRndTextureProcedure@@@@QAAPAPAVTRndTextureProcedure@@XZ
// FUNCTION: SHH360 0x82884198 ??$DestroyOpt@PAPAVTRndTextureProcedure@@@detail@opt@@YAXPAPAVTRndTextureProcedure@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x828841a0 ??$Deserialize@UTRndTextureProcedureList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRndTextureProcedureList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x828841b8 ??$Deserialize@UTRndTextureProcedureList@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRndTextureProcedureList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x828841d0 ??$Deserialize@UTRndTextureProcedureList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRndTextureProcedureList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x828841e8 ??$UninitializedCopyOpt@PAPAVTRndTextureProcedure@@PAPAV1@@detail@opt@@YAXPAPAVTRndTextureProcedure@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82884210 ??$MoveOpt@PAVTRndTextureProcedure@@@detail@opt@@YAXPAPAVTRndTextureProcedure@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82884230 ??A?$TArray@PAVTRndTextureProcedure@@@@QAAAAPAVTRndTextureProcedure@@H@Z
// FUNCTION: SHH360 0x82884238 ??$Destroy@PAPAVTRndTextureProcedure@@@opt@@YAXPAPAVTRndTextureProcedure@@0@Z
// FUNCTION: SHH360 0x82884458 ??$UninitializedCopy@PAPAVTRndTextureProcedure@@PAPAV1@@opt@@YAXPAPAVTRndTextureProcedure@@00@Z
// FUNCTION: SHH360 0x82884480 ??$Move@PAPAVTRndTextureProcedure@@PAPAV1@@opt@@YAXPAPAVTRndTextureProcedure@@00@Z
// FUNCTION: SHH360 0x82884c18 ?RemoveItem@?$TArray@PAVTRndTextureProcedure@@@@QAA_NABQAVTRndTextureProcedure@@@Z
// FUNCTION: SHH360 0x82885888 ??$Deserialize@UTRndTextureProcedureList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRndTextureProcedureList@@PBUTXMLPropNodeLink@@@Z
