#include "StdGlobalMovieSubtitles.h"
#include "EGInterface.h"
#include "StdGlobalResource.h"
#include "../Standard/StdDynArray.hpp"
#include "../Standard/StdTextReader.h"
#include "../Standard/StdSimple.h"
// include: c:\slayer\PC\Slayer\Standard
bool TMovieSubtitleManager::Query(const char* pMovieName, TArray<TMovieSubtitleManager::TLineEntry>& dEntry) // FUNCTION: SHH 0x10f091d0 // FUNCTION: SHH360 0x82a13238
{
	TMovieData* pDst;
	if (!m_hMovie.Find(pDst, pMovieName))
		return false;

	dEntry = pDst->m_dEntry;
	return true;
}


const char* TMovieSubtitleManager::String(unsigned short idx) // FUNCTION: SHH 0x10f09210 // FUNCTION: SHH360 0x82a121a0
{
	return m_stringTable[idx];
}



void TMovieSubtitleManager::PreCache() // FUNCTION: SHH 0x10f09270 // FUNCTION: SHH360 0x82a116a0
{
	IStandard->base.pIF->pRes->PreCache("cinematic_dialog.csv", RESOURCETYPE_CSVFILE, 0);


}


TMovieSubtitleManager* TMovieSubtitleManager::Create() // FUNCTION: SHH 0x10f092d0 // FUNCTION: SHH360 0x82a12d10
{
	TTextReaderParams textParams(",", "'\"", " 	", "#");
	textParams.strSeparators = ",";
	textParams.bReturnSeparators = false;
	textParams.bReturnDelimiters = false;
	textParams.bReturnBlankEntries = true;

	TResource<TTextReader> pReader;
	IStandard->base.pIF->pRes->GetResource(pReader, TString("%s\\%s", "GameInfo", "cinematic_dialog.csv"), RESOURCETYPE_CSVFILE);
	IStandard->base.pIF->Res()->Lock(pReader.m_pResBase, &textParams);

	if (!pReader.IsPtrValid())
		return 0;

	TMovieSubtitleManager* pDst = new TMovieSubtitleManager;

	for (int i = 1; i < pReader->nLines; ++i)
	{
		if (!pReader->dLine[i].indexStringCount)
			continue;

		ASSERTMSG(pReader->dLine[i].indexStringCount >= 5, TErrorString("Line %d in your cinematic_dialog.csv file contains fewer than 5 entries!", i));

		const char* pCinematic = pReader->GetLineString(i, 0);

		TMovieData* pData;
		if (!pDst->m_hMovie.Find(pData, pCinematic))
		{
			pData = new TMovieData;
			pDst->m_hMovie.Insert(pCinematic, pData);
		}

		TLineEntry entry;
		entry.m_startTime = TOpCharArray::ToFloat(pReader->GetLineString(i, 1));
		entry.m_duration = TOpCharArray::ToFloat(pReader->GetLineString(i, 2));
		if (StrLen(pReader->GetLineString(i, 3)) < 2)
		{
			entry.m_bHasSpeaker = false;
		}
		else
		{
			if (!pDst->m_stringTable.Find(pReader->GetLineString(i, 3), entry.m_speaker))
			{
				const char* pSpeaker = pReader->GetLineString(i, 3);
				entry.m_speaker = pDst->m_stringTable.Insert(pSpeaker, false);
				entry.m_bHasSpeaker = true;
			}
		}
		entry.m_stringID = TIDString(pReader->GetLineString(i, 4));

		bool inserted = false;
		for (int j = 0; j < pData->m_dEntry.Length(); ++j)
		{
			if (pData->m_dEntry[j].m_startTime > entry.m_startTime)
			{
				pData->m_dEntry.InsertAtIndex(j, entry);
				inserted = true;
				break;
			}
		}
		if (!inserted)
			pData->m_dEntry.Add(entry);
	}

	IStandard->base.pIF->Res()->Unlock(pReader.m_pResBase, false, false);

	return pDst;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f09b00 ??0TMovieSubtitleManager@@QAE@XZ // FUNCTION: SHH360 0x82a127c8
// FUNCTION: SHH 0x10f09c50 ??1TLineEntry@TMovieSubtitleManager@@QAE@XZ
// FUNCTION: SHH 0x10f0a070 ??_G?$THashString@PAUTMovieSpeakerData@TMovieSubtitleManager@@$0CF@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a12308
// FUNCTION: SHH 0x10f0a0b0 ??_G?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a12358
// FUNCTION: SHH 0x10f0b0c0 ??4TLineEntry@TMovieSubtitleManager@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x82a11b08
// FUNCTION: SHH 0x10f09c70 ??1?$THashString@PAUTMovieSpeakerData@TMovieSubtitleManager@@$0CF@@@UAE@XZ // FUNCTION: SHH360 0x82a12208
// FUNCTION: SHH 0x10f09d30 ??1?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@UAE@XZ // FUNCTION: SHH360 0x82a12288
// FUNCTION: SHH 0x10f09df0 ?Find@?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@QBE_NAAPAUTMovieData@TMovieSubtitleManager@@PBD@Z // FUNCTION: SHH360 0x82a11bd8
// FUNCTION: SHH 0x10f09eb0 ?Insert@?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@QAEXPBDPAUTMovieData@TMovieSubtitleManager@@@Z // FUNCTION: SHH360 0x82a11c70
// FUNCTION: SHH 0x10f0a0f0 ?Clear@?$THashString@PAUTMovieSpeakerData@TMovieSubtitleManager@@$0CF@@@QAEXXZ // FUNCTION: SHH360 0x82a11e68
// FUNCTION: SHH 0x10f0a240 ?HashKey@?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@QBEIPBD@Z // FUNCTION: SHH360 0x82a11818
// FUNCTION: SHH 0x10f0a310 ?Clear@?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@QAEXXZ // FUNCTION: SHH360 0x82a11f70
// FUNCTION: SHH 0x10f0a460 ??1?$THashAllocator@PAUTMovieSpeakerData@TMovieSubtitleManager@@@@QAE@XZ // FUNCTION: SHH360 0x82a11918
// FUNCTION: SHH 0x10f0a4c0 ??1?$THashAllocator@PAUTMovieData@TMovieSubtitleManager@@@@QAE@XZ // FUNCTION: SHH360 0x82a11988
// FUNCTION: SHH 0x10f0a520 ?Allocate@?$THashAllocator@PAUTMovieData@TMovieSubtitleManager@@@@QAEPAU?$THashNode@PAUTMovieData@TMovieSubtitleManager@@@@XZ // FUNCTION: SHH360 0x82a119e0
// FUNCTION: SHH 0x10f0a5e0 ?Free@?$THashAllocator@PAUTMovieSpeakerData@TMovieSubtitleManager@@@@QAEPAU?$THashNode@PAUTMovieSpeakerData@TMovieSubtitleManager@@@@PAU2@@Z // FUNCTION: SHH360 0x82a11a58
// FUNCTION: SHH 0x10f0a660 ?Free@?$THashAllocator@PAUTMovieData@TMovieSubtitleManager@@@@QAEPAU?$THashNode@PAUTMovieData@TMovieSubtitleManager@@@@PAU2@@Z // FUNCTION: SHH360 0x82a11a98
// FUNCTION: SHH 0x10f0a6e0 ??4?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEAAU0@ABU0@@Z // The current caller and inline paths do not emit this template instance out of line. // FUNCTION: SHH360 0x82a131a8
// FUNCTION: SHH 0x10f0a7c0 ?Add@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEHABUTLineEntry@TMovieSubtitleManager@@@Z // FUNCTION: SHH360 0x82a12980
// FUNCTION: SHH 0x10f0a950 ?InsertAtIndex@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXHABUTLineEntry@TMovieSubtitleManager@@@Z // FUNCTION: SHH360 0x82a12c10
// FUNCTION: SHH 0x10f0aa50 ?Reset@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXXZ // FUNCTION: SHH360 0x82a12458
// FUNCTION: SHH 0x10f0ab10 ?Add@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXABU1@@Z // The current caller and inline paths do not emit this template instance out of line. // FUNCTION: SHH360 0x82a12ca8
// FUNCTION: SHH 0x10f0aba0 ?Insert@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEPAUTLineEntry@TMovieSubtitleManager@@PAU23@ABU23@@Z // FUNCTION: SHH360 0x82a12a98
// FUNCTION: SHH 0x10f0ae50 ?Erase@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXPAUTLineEntry@TMovieSubtitleManager@@0@Z // FUNCTION: SHH360 0x82a124e8
// FUNCTION: SHH 0x10f0af40 ?Expand@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@AAEXH@Z // FUNCTION: SHH360 0x82a128c0
// FUNCTION: SHH 0x10f0afe0 ?MoveToNewBuffer@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@AAEXXZ // FUNCTION: SHH360 0x82a125d8
// FUNCTION: SHH 0x10f0b130 ?SetAllocLength@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXH@Z // FUNCTION: SHH360 0x82a12688
// FUNCTION: SHH 0x10f0b300 ?Allocate@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@CAPAUTLineEntry@TMovieSubtitleManager@@H@Z // FUNCTION: SHH360 0x82a11b78
// FUNCTION: SHH 0x10f0b350 ??$Add@PBUTLineEntry@TMovieSubtitleManager@@@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXPBUTLineEntry@TMovieSubtitleManager@@0@Z // FUNCTION: SHH360 0x82a12bd0
// FUNCTION: SHH 0x10f0b390 ??$MoveBackwards@PAUTLineEntry@TMovieSubtitleManager@@PAU12@@opt@@YAXPAUTLineEntry@TMovieSubtitleManager@@00@Z // FUNCTION: SHH360 0x82a123a8
// FUNCTION: SHH 0x10f0b440 ??$Move@PAUTLineEntry@TMovieSubtitleManager@@PAU12@@opt@@YAXPAUTLineEntry@TMovieSubtitleManager@@00@Z // FUNCTION: SHH360 0x82a12428
// FUNCTION: SHH360 0x82a116f0 ??0TLineEntry@TMovieSubtitleManager@@QAA@XZ
// FUNCTION: SHH360 0x82a11728 ??0?$THashString@PAUTMovieSpeakerData@TMovieSubtitleManager@@$0CF@@@QAA@_NPAU?$THashAllocator@PAUTMovieSpeakerData@TMovieSubtitleManager@@@@@Z
// FUNCTION: SHH360 0x82a117a0 ??0?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@QAA@_NPAU?$THashAllocator@PAUTMovieData@TMovieSubtitleManager@@@@@Z
// FUNCTION: SHH360 0x82a118b8 ?Compare@?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@QBA_NPBD0@Z
// FUNCTION: SHH360 0x82a11970 ??0?$THashNode@PAUTMovieData@TMovieSubtitleManager@@@@QAA@XZ
// FUNCTION: SHH360 0x82a11ad8 ?IsPtrType@?$type_utils@UTLineEntry@TMovieSubtitleManager@@@@SA_NXZ
// FUNCTION: SHH360 0x82a11ae0 ?IsInGlobalHeap@?$type_utils@UTLineEntry@TMovieSubtitleManager@@@@SA_NABUTLineEntry@TMovieSubtitleManager@@@Z
// FUNCTION: SHH360 0x82a11ae8 ?Begin@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QBAPBUTLineEntry@TMovieSubtitleManager@@XZ
// FUNCTION: SHH360 0x82a11af0 ?End@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QBAPBUTLineEntry@TMovieSubtitleManager@@XZ
// FUNCTION: SHH360 0x82a11b70 ?Capacity@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QBAHXZ
// FUNCTION: SHH360 0x82a11ba0 ??$placement_new@UTLineEntry@TMovieSubtitleManager@@U12@@@YAPAUTLineEntry@TMovieSubtitleManager@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a11d78 ??_G?$THashAllocator@PAUTMovieSpeakerData@TMovieSubtitleManager@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a11df0 ??_G?$THashAllocator@PAUTMovieData@TMovieSubtitleManager@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a12078 ??$MoveBackwardsOpt@PAUTLineEntry@TMovieSubtitleManager@@PAU12@@detail@opt@@YAXPAUTLineEntry@TMovieSubtitleManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a120e8 ??$UninitializedCopyOpt@PAUTLineEntry@TMovieSubtitleManager@@PAU12@@detail@opt@@YAXPAUTLineEntry@TMovieSubtitleManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a12130 ??$MoveOpt@PAUTLineEntry@TMovieSubtitleManager@@PAU12@@detail@opt@@YAXPAUTLineEntry@TMovieSubtitleManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a123d8 ??$UninitializedCopy@PAUTLineEntry@TMovieSubtitleManager@@PAU12@@opt@@YAXPAUTLineEntry@TMovieSubtitleManager@@00@Z
// FUNCTION: SHH360 0x82a12868 ??0TMovieData@TMovieSubtitleManager@@QAA@XZ
// FUNCTION: SHH360 0x82a12968 ?Reserve@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAAXH@Z
