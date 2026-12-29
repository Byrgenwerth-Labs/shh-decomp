// include-x360: c:\slayer\main
#ifdef _XBOX
#include <Slayer\Standard\StdHash.h>
#endif
#include "RndMoviePlayer.h"
#include "../Geometry/RndIMM.h"
#include "../material/RndMaterial_MoviePlayback.h"
#include "StdAssert.h"
#include "StdFile.h"
#include "StdHash.h"
#include "StdList.h"
#include "StdMem_Track.h"
#include "StdTrivialMemoryPool.h"
#include "StdDynArray.hpp"
#include "RndMovieFile.h"






enum { PLAY_ALL_MOVIES = 1, PAUSE_ALL_MOVIES = 2 };

THash<TRndPlaybackInterface*>* TRndPlaybackInterface::m_pDataHash;
TSList<TRndPlaybackInterface*>* TRndPlaybackInterface::m_pDataToBeAdded;
TSList<TRndPlaybackInterface*>* TRndPlaybackInterface::m_pDataToBeDeleted;
TRndPlaybackInterface* TRndPlaybackInterface::m_pFullscreenMovieInterface;
TRndImmGeometry* TRndPlaybackInterface::m_pFullscreenMovieQuad;
TRndMaterial_MoviePlayback* TRndPlaybackInterface::m_pFullscreenMovieMaterial;
unsigned int TRndPlaybackInterface::m_globalPlaybackInterfaceFlags;
TResource<TRndMaterial> TRndPlaybackInterface::m_pFullscreenMovieMaterialResource;
#include "../../../StdGlobal/EGInterface.h"




TRndMovieFile::TRndMovieFile() // FUNCTION: SHH 0x1117a280 // FUNCTION: SHH360 0x82997e90
{
	m_pMovieFileData = 0;
	m_movieFileSize = 0;
}
TRndMovieFile::~TRndMovieFile() // FUNCTION: SHH 0x1117a2b0 // FUNCTION: SHH360 0x82997ea0
{
	if (m_pMovieFileData)
	{
		void* pMovieFileData = m_pMovieFileData;
		Mem_Free(pMovieFileData);
	}
}
void TRndMovieFile::LoadFromArchive(TArchiveReadFile& archive, int archiveLength) // FUNCTION: SHH 0x1117a2e0 // FUNCTION: SHH360 0x82997eb8
{
	m_movieFileSize = archiveLength;
	void* pMovieFileData = operator new(m_movieFileSize);
	m_pMovieFileData = pMovieFileData;
	archive.Serialize(m_pMovieFileData, m_movieFileSize);
}
void* TRndMovieFile::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x1117a340 // FUNCTION: SHH360 0x829987e0
{
	TMemoryGroup group;
	bool bHeapPushed = false; // R36: Retail sets this flag for FX/UI resources and never reads it.
	const bool bPushNewGroup = IStandard->base.pIF->Res()->QueryResourceMemCategory(filename.GetPath(), "Movies", group);
	if (bPushNewGroup) Mem_PushCategory("Movies", group);
	switch (group) { case MEMORYGROUP_FX_UI: bHeapPushed = true; break; }
	TRndMovieFile* movieFile = pool_new<TRndMovieFile>();
	movieFile->LoadFromArchive(static_cast<TArchiveReadFile&>(archive), archiveLength);
	if (bPushNewGroup) Mem_PopCategory("Movies");
	return movieFile;
}
void TRndMovieFile::Resource_Unload(void* pData) // FUNCTION: SHH 0x1117a3e0 // FUNCTION: SHH360 0x829988e0
{
	if (pData)
	{
		delete static_cast<TRndMovieFile*>(pData);
	}
}
void TRndPlaybackInterface::CreateMoviePlaybackQuadAndMaterial() // FUNCTION: SHH 0x1117a430 // FUNCTION: SHH360 0x82998f08
{
	if (!m_pFullscreenMovieMaterial)
	{
		m_pFullscreenMovieMaterial = new TRndMaterial_MoviePlayback;
		m_pFullscreenMovieMaterialResource.Allocate(m_pFullscreenMovieMaterial, RESOURCETYPE_MATERIAL);
		m_pFullscreenMovieMaterial->m_zWrite = false;
	}
	if (!m_pFullscreenMovieQuad)
	{
		m_pFullscreenMovieQuad = TRndImmGeometry::Create(1, 4, 0, 2, static_cast<eRndCoordSystem>(0));
		if (m_pFullscreenMovieQuad)
		{
			TRndImmStream& vtx = m_pFullscreenMovieQuad->GetStream(IMMSTREAM_VERTEX);
			if (vtx.Lock(0, -1))
			{
				vtx.SetPosition(TVector(-1.0f, 1.0f, 0.0f)); vtx.SetUV(0.0f, 0.0f); vtx.Next();
				vtx.SetPosition(TVector(-1.0f, -1.0f, 0.0f)); vtx.SetUV(0.0f, 1.0f); vtx.Next();
				vtx.SetPosition(TVector(1.0f, 1.0f, 0.0f)); vtx.SetUV(1.0f, 0.0f); vtx.Next();
				vtx.SetPosition(TVector(1.0f, -1.0f, 0.0f)); vtx.SetUV(1.0f, 1.0f); vtx.Next();
				vtx.Unlock();
			}
			m_pFullscreenMovieQuad->SynchronizeForMultiThreading();
			m_pFullscreenMovieQuad->SetMaterial(m_pFullscreenMovieMaterialResource);
			m_pFullscreenMovieQuad->m_stateFlags += 0x20000000;
			m_pFullscreenMovieQuad->DisableFrustumCulling();
			m_pFullscreenMovieQuad->DisableSectorable();
		}
	}
























}



void TRndPlaybackInterface::DeleteMoviePlaybackQuadAndMaterial() // FUNCTION: SHH 0x1117a7a0 // FUNCTION: SHH360 0x82999e30
{
	if (m_pFullscreenMovieMaterial)
	{
		delete m_pFullscreenMovieMaterial;
		m_pFullscreenMovieMaterial = 0;
		m_pFullscreenMovieMaterialResource.SetPtr(0);
		m_pFullscreenMovieMaterialResource.Free(true);
	}

	if (m_pFullscreenMovieQuad)
	{
		m_pFullscreenMovieQuad->MarkForDeletion();
		m_pFullscreenMovieQuad = 0;
	}

}



TRndPlaybackInterface::TRndPlaybackInterface() // FUNCTION: SHH 0x1117a830 // FUNCTION: SHH360 0x82997f88
{
	m_bIsFullScreen = false;
	m_bPlayBehindUI = false;
	m_bSoundEnabled = false;
	m_tintAmount = 0.0f;
	m_brightness = 0.0f;
	m_contrast = 1.0f;
	m_tintColor = TRGBA(0.0f, 0.0f, 0.0f, 0.0f);
	m_alpha = 1.0f;
	m_enableAlphaBlend = false;
}
TRndPlaybackInterface::~TRndPlaybackInterface() // FUNCTION: SHH 0x1117a900 // FUNCTION: SHH360 0x82998010
{
}



void TRndPlaybackInterface::Init() // FUNCTION: SHH 0x1117a920 // FUNCTION: SHH360 0x829996d8
{
	m_pDataHash = new THash<TRndPlaybackInterface*>;
	m_pDataHash->SetDivisor(1001);
	m_pDataToBeAdded = new TSList<TRndPlaybackInterface*>;
	m_pDataToBeDeleted = new TSList<TRndPlaybackInterface*>;
	CreateMoviePlaybackQuadAndMaterial();
	m_globalPlaybackInterfaceFlags = 0;


}



void TRndPlaybackInterface::Shutdown() // FUNCTION: SHH 0x1117aa60 // FUNCTION: SHH360 0x8299a0f0
{
	if (m_pDataHash)
	{
		for (THash<TRndPlaybackInterface*>::iterator iter = m_pDataHash->begin(); iter != m_pDataHash->end(); ++iter)
		{
			TRndPlaybackInterface* pData = iter.second();
			delete pData;
		}
		m_pDataHash->Clear();
		delete m_pDataHash;
		m_pDataHash = 0;
	}
	if (m_pDataToBeAdded)
	{
		m_pDataToBeAdded->Clear();
		delete m_pDataToBeAdded;
		m_pDataToBeAdded = 0;
	}
	if (m_pDataToBeDeleted)
	{
		m_pDataToBeDeleted->Clear();
		delete m_pDataToBeDeleted;
		m_pDataToBeDeleted = 0;
	}
	m_pFullscreenMovieInterface = 0;
	DeleteMoviePlaybackQuadAndMaterial();
	m_globalPlaybackInterfaceFlags = 0;



}



static inline unsigned int GetHashKey(const TRndPlaybackInterface* pPlayerInterface)
{
	return reinterpret_cast<unsigned int>(pPlayerInterface) >> 2;
}



TRndPlaybackInterface* TRndPlaybackInterface::GetFullscreenPlaybackInterface() // FUNCTION: SHH 0x1117ac90 // FUNCTION: SHH360 0x82998028
{
	return m_pFullscreenMovieInterface;
}



TRndImmGeometry* TRndPlaybackInterface::GetFullscreenQuadGeometry() // FUNCTION: SHH 0x1117aca0 // FUNCTION: SHH360 0x82998038
{
	return m_pFullscreenMovieQuad;
}



TRndMoviePlayer* TRndPlaybackInterface::CreateMovieInterfacePrivate(bool bLoadFullScreenMovie, bool bPlayBehindUI) // FUNCTION: SHH 0x1117acb0 // FUNCTION: SHH360 0x82998970
{
	TRndMoviePlayer* pMoviePlayer = new TRndMoviePlayer;
	if (bLoadFullScreenMovie)
	{



		ASSERTMSG(m_pFullscreenMovieInterface == NULL, "You must unload previous fullscreen movie before loading a new one!");

		if (m_pFullscreenMovieInterface == NULL)
		{
			m_pFullscreenMovieInterface = pMoviePlayer;
			m_pFullscreenMovieInterface->m_bPlayBehindUI = bPlayBehindUI;
			m_pFullscreenMovieInterface->m_bIsFullScreen = true;
			m_pFullscreenMovieMaterial->SetMoviePlayer(pMoviePlayer);
		}
	}
	m_pDataToBeAdded->PushBack(pMoviePlayer);
	return pMoviePlayer;





}



void TRndPlaybackInterface::PrepareMemoryFileMovie(void* pMemoryFile, unsigned int fileSize) // FUNCTION: SHH 0x1117ae00 // STUB: SHH360 0x82998048
{
	ASSERT(pMemoryFile != NULL);
	ASSERT(( fileSize % 4 ) == 0);










}



TRndPlaybackInterface* TRndPlaybackInterface::LoadMovie(const char* pMovieFilename, bool bLoadFullScreenMovie, bool bPlayBehindUI) // FUNCTION: SHH 0x1117ae70 // FUNCTION: SHH360 0x82998a50
{
	TRndMoviePlayer* pMoviePlayer = CreateMovieInterfacePrivate(bLoadFullScreenMovie, bPlayBehindUI);
	pMoviePlayer->SetFilenameToOpen(pMovieFilename);
	pMoviePlayer->OpenPreview();
	return pMoviePlayer;






}



TRndPlaybackInterface* TRndPlaybackInterface::LoadMovieFromMemoryFile(const void* pMemoryFile, bool bLoadFullScreenMovie, bool bPlayBehindUI) // FUNCTION: SHH 0x1117aeb0 // FUNCTION: SHH360 0x82998aa8
{
	TRndMoviePlayer* pMoviePlayer = CreateMovieInterfacePrivate(bLoadFullScreenMovie, bPlayBehindUI);
	pMoviePlayer->SetMemoryFileToOpen(pMemoryFile);
	pMoviePlayer->OpenPreview();
	return pMoviePlayer;






}



void TRndPlaybackInterface::Free(TRndPlaybackInterface* pPlaybackInterfaceToFree) // FUNCTION: SHH 0x1117aef0 // FUNCTION: SHH360 0x8299a458
{
	unsigned int hashKey = GetHashKey(pPlaybackInterfaceToFree);

	ASSERT(m_pDataHash->Contains( hashKey ));
	TRndPlaybackInterface* pPlaybackInterface = m_pDataHash->Find(hashKey);
	m_pDataToBeDeleted->PushBack(pPlaybackInterface);

}



void TRndPlaybackInterface::FreePrivate(TRndPlaybackInterface* pPlaybackInterfaceToFree) // FUNCTION: SHH 0x1117af70 // FUNCTION: SHH360 0x82999840
{

	unsigned int hashKey = GetHashKey(pPlaybackInterfaceToFree);
	m_pDataHash->Remove(hashKey);
	if (pPlaybackInterfaceToFree == m_pFullscreenMovieInterface)
	{
		m_pFullscreenMovieInterface = 0;
		m_pFullscreenMovieMaterial->SetMoviePlayer(0);
	}
	delete pPlaybackInterfaceToFree;







}


void TRndPlaybackInterface::OnMapUnload() // FUNCTION: SHH 0x1117aff0 // FUNCTION: SHH360 0x8299a558
{
	DeleteDeferredData();

	TArray<TRndPlaybackInterface*> dItems;
	m_pDataHash->Accumulate(dItems);
	m_pDataHash->Clear();
	for (unsigned int i = 0, n = dItems.Length(); i < n; ++i)
	{
		TRndPlaybackInterface* pInterface = dItems[i];
		FreePrivate(pInterface);
	}

	DeleteDeferredData();
	m_pDataToBeDeleted->Clear();
	m_pDataToBeAdded->Clear();
	dItems.Reset();
	m_globalPlaybackInterfaceFlags = 0;



}


void TRndPlaybackInterface::AddDeferredData() // FUNCTION: SHH 0x1117b0d0 // FUNCTION: SHH360 0x829998c0
{
	for (TSList<TRndPlaybackInterface*>::iterator it = m_pDataToBeAdded->begin(); it != m_pDataToBeAdded->end(); ++it)
	{
		TRndPlaybackInterface* pPlaybackInterface = *it;
		pPlaybackInterface->Open();
		m_pDataHash->Insert(GetHashKey(pPlaybackInterface), pPlaybackInterface);
	}
	m_pDataToBeAdded->Clear();








}



void TRndPlaybackInterface::DeleteDeferredData() // FUNCTION: SHH 0x1117b160 // FUNCTION: SHH360 0x82999928
{
	for (TSList<TRndPlaybackInterface*>::iterator it = m_pDataToBeDeleted->begin(); it != m_pDataToBeAdded->end(); ++it)
	{
		TRndPlaybackInterface* pPlaybackInterface = *it;
		FreePrivate(pPlaybackInterface);
		pPlaybackInterface = 0; // NOTE: The original clears the local after freeing the player.
	}
	m_pDataToBeDeleted->Clear();





}



void TRndPlaybackInterface::SetEnabledPlaybackForAllMovies(bool enable) // FUNCTION: SHH 0x1117b1e0 // FUNCTION: SHH360 0x829980f0
{
	if (enable)
	{
		m_globalPlaybackInterfaceFlags |= PLAY_ALL_MOVIES;
		m_globalPlaybackInterfaceFlags &= ~PAUSE_ALL_MOVIES;
	}
	else
	{
		m_globalPlaybackInterfaceFlags |= PAUSE_ALL_MOVIES;
		m_globalPlaybackInterfaceFlags &= ~PLAY_ALL_MOVIES;
	}
}



void TRndPlaybackInterface::SynchronizeForMultithreading() // FUNCTION: SHH 0x1117b230 // FUNCTION: SHH360 0x829999c0
{
	AddDeferredData();
	DeleteDeferredData();
	for (TSList<TRndMoviePlayer*>::iterator it = TRndMoviePlayer::m_pMoviePlayerList->begin(); it != TRndMoviePlayer::m_pMoviePlayerList->end(); ++it)
	{
		TRndMoviePlayer* pMoviePlayer = *it;
		if (m_globalPlaybackInterfaceFlags & PLAY_ALL_MOVIES)
		{
			pMoviePlayer->Play();
		}
		if (m_globalPlaybackInterfaceFlags & PAUSE_ALL_MOVIES)
		{
			pMoviePlayer->Pause();
		}
	}
	m_globalPlaybackInterfaceFlags = 0;







}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1117b700 ??_ETRndPlaybackInterface@@MAEPAXI@Z // FUNCTION: SHH360 0x82998928
// FUNCTION: SHH 0x1117b740 ??_G?$THash@PAUTRndPlaybackInterface@@@@QAEPAXI@Z // FUNCTION: SHH360 0x82999ec8
// FUNCTION: SHH 0x1117c370 ??_G?$TArray@PAUTRndPlaybackInterface@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82999c38

void TRndPlaybackInterface::RenderIntoBackBuffer() // FUNCTION: SHH 0x1117b6f0 // FUNCTION: SHH360 0x82998008
{
}


// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x1117b7b0 ??Eiterator@?$THash@PAUTRndPlaybackInterface@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x82998150
// FUNCTION: SHH 0x1117b880 ??Eiterator@?$THash@PAUTRndPlaybackInterface@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x82998b38
// FUNCTION: SHH 0x1117b8f0 ??$pool_new@UTRndMovieFile@@@@YAPAUTRndMovieFile@@XZ // FUNCTION: SHH360 0x82998278
// FUNCTION: SHH 0x1117b990 ?SetDivisor@?$THash@PAUTRndPlaybackInterface@@@@QAEXI@Z // FUNCTION: SHH360 0x82998308
// FUNCTION: SHH 0x1117bb70 ?Insert@?$THash@PAUTRndPlaybackInterface@@@@QAE_NIPAUTRndPlaybackInterface@@@Z // FUNCTION: SHH360 0x82998b88
// FUNCTION: SHH 0x1117bc00 ?Contains@?$THash@PAUTRndPlaybackInterface@@@@QAE_NI@Z // FUNCTION: SHH360 0x8299a268
// FUNCTION: SHH 0x1117bc80 ??0iterator@?$THash@PAUTRndPlaybackInterface@@@@QAE@PBU1@@Z // FUNCTION: SHH360 0x82999a68
// FUNCTION: SHH 0x1117bcd0 ?Find@?$THash@PAUTRndPlaybackInterface@@@@QAEPAUTRndPlaybackInterface@@I@Z // FUNCTION: SHH360 0x8299a2e8
// FUNCTION: SHH 0x1117bd60 ?Remove@?$THash@PAUTRndPlaybackInterface@@@@QAE_NI@Z // FUNCTION: SHH360 0x82998c38
// FUNCTION: SHH 0x1117be20 ?Clear@?$THash@PAUTRndPlaybackInterface@@@@QAEXXZ // FUNCTION: SHH360 0x82998cf8
// FUNCTION: SHH 0x1117bec0 ?Accumulate@?$THash@PAUTRndPlaybackInterface@@@@QBEHAAU?$TArray@PAUTRndPlaybackInterface@@@@@Z // FUNCTION: SHH360 0x8299a4e0
// FUNCTION: SHH 0x1117bf50 ?Clear@?$TSList@PAUTRndPlaybackInterface@@@@QAEXXZ // FUNCTION: SHH360 0x82998440
// FUNCTION: SHH 0x1117bfc0 ?PushBack@?$TSList@PAUTRndPlaybackInterface@@@@QAEXABQAUTRndPlaybackInterface@@@Z // FUNCTION: SHH360 0x829984a8
// FUNCTION: SHH 0x1117c050 ??0?$TArray@PAUTRndPlaybackInterface@@@@QAE@XZ // FUNCTION: SHH360 0x82998520
// FUNCTION: SHH 0x1117c0d0 ??1?$TArray@PAUTRndPlaybackInterface@@@@UAE@XZ // FUNCTION: SHH360 0x82999af0
// FUNCTION: SHH 0x1117c1c0 ?Reset@?$TArray@PAUTRndPlaybackInterface@@@@QAEXXZ // FUNCTION: SHH360 0x82999b68
// FUNCTION: SHH 0x1117c270 ?OnHeapSwitch@?$TArray@PAUTRndPlaybackInterface@@@@UAEXXZ // FUNCTION: SHH360 0x82998578
// FUNCTION: SHH 0x1117c2b0 ?OnHeapReset@?$TArray@PAUTRndPlaybackInterface@@@@UAEXXZ // FUNCTION: SHH360 0x82999bd0
// FUNCTION: SHH 0x1117c3b0 ?FindItem@?$THash@PAUTRndPlaybackInterface@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x82999fc0
// FUNCTION: SHH 0x1117c470 ?AllocNode@?$THash@PAUTRndPlaybackInterface@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x829985d0
// FUNCTION: SHH 0x1117c4f0 ?FreeNode@?$THash@PAUTRndPlaybackInterface@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x82998618
// FUNCTION: SHH 0x1117c580 ?At@?$TArray@PAUTRndPlaybackInterface@@@@QAEAAPAUTRndPlaybackInterface@@H@Z // FUNCTION: SHH360 0x829986c0
// FUNCTION: SHH 0x1117c670 ?Add@?$TArray@PAUTRndPlaybackInterface@@@@QAEHABQAUTRndPlaybackInterface@@@Z // FUNCTION: SHH360 0x8299a378
// FUNCTION: SHH 0x1117c7d0 ?Expand@?$TArray@PAUTRndPlaybackInterface@@@@AAEXH@Z // FUNCTION: SHH360 0x8299a048
// FUNCTION: SHH 0x1117c870 ?MoveToNewBuffer@?$TArray@PAUTRndPlaybackInterface@@@@AAEXXZ // FUNCTION: SHH360 0x82999c88
// FUNCTION: SHH 0x1117c920 ?SetAllocLength@?$TArray@PAUTRndPlaybackInterface@@@@QAEXH@Z // FUNCTION: SHH360 0x82999d18
// FUNCTION: SHH 0x1117cad0 ?Allocate@?$TArray@PAUTRndPlaybackInterface@@@@CAPAPAUTRndPlaybackInterface@@H@Z // FUNCTION: SHH360 0x82998770
// FUNCTION: SHH 0x1117cb20 ?Erase@?$TArray@PAUTRndPlaybackInterface@@@@QAEXPAPAUTRndPlaybackInterface@@0@Z // FUNCTION: SHH360 0x82998e40

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82997f28 ??_GTRndMovieFile@@QAAPAXI@Z
// FUNCTION: SHH360 0x82998130 ?SetPtr@?$TResource@UTRndMaterial@@@@QAAXPAUTRndMaterial@@@Z
// FUNCTION: SHH360 0x82998140 ?second@iterator@?$THash@PAUTRndPlaybackInterface@@@@QBAAAPAUTRndPlaybackInterface@@XZ
// FUNCTION: SHH360 0x829981e0 ??9iterator@?$THash@PAUTRndPlaybackInterface@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x82998210 ??Diterator@?$TSList@PAUTRndPlaybackInterface@@@@QBAPAUTRndPlaybackInterface@@XZ
// FUNCTION: SHH360 0x82998220 ??9iterator@?$TSList@PAUTRndPlaybackInterface@@@@QBAHU01@@Z
// FUNCTION: SHH360 0x82998240 ??0iterator@?$TSList@PAUTRndPlaybackInterface@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82998250 ??0iterator@?$TSList@PAUTRndPlaybackInterface@@@@QAA@PAU?$TNodeS_@PAUTRndPlaybackInterface@@@@@Z
// FUNCTION: SHH360 0x82998258 ??0iterator@?$THash@PAUTRndPlaybackInterface@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x829982e0 ??0?$THash@PAUTRndPlaybackInterface@@@@QAA@XZ
// FUNCTION: SHH360 0x82998430 ??0?$TSList@PAUTRndPlaybackInterface@@@@QAA@XZ
// FUNCTION: SHH360 0x82998598 ?Length@?$TArray@PAUTRndPlaybackInterface@@@@QBAHXZ
// FUNCTION: SHH360 0x829985a0 ??8iterator@?$THash@PAUTRndPlaybackInterface@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x829986a0 ?Begin@?$TArray@PAUTRndPlaybackInterface@@@@QAAPAPAUTRndPlaybackInterface@@XZ
// FUNCTION: SHH360 0x829986a8 ?End@?$TArray@PAUTRndPlaybackInterface@@@@QAAPAPAUTRndPlaybackInterface@@XZ
// FUNCTION: SHH360 0x82998748 ??0iterator@?$THash@PAUTRndPlaybackInterface@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x82998758 ?IsPtrType@?$type_utils@PAUTRndPlaybackInterface@@@@SA_NXZ
// FUNCTION: SHH360 0x82998760 ?IsInGlobalHeap@?$type_utils@PAUTRndPlaybackInterface@@@@SA_NPBUTRndPlaybackInterface@@@Z
// FUNCTION: SHH360 0x82998768 ??$DestroyOpt@PAPAUTRndPlaybackInterface@@@detail@opt@@YAXPAPAUTRndPlaybackInterface@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82998798 ??$UninitializedCopyOpt@PAPAUTRndPlaybackInterface@@PAPAU1@@detail@opt@@YAXPAPAUTRndPlaybackInterface@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829987c0 ??$MoveOpt@PAUTRndPlaybackInterface@@@detail@opt@@YAXPAPAUTRndPlaybackInterface@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82998b00 ?begin@?$TSList@PAUTRndPlaybackInterface@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82998b10 ?end@?$TSList@PAUTRndPlaybackInterface@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82998b20 ??Eiterator@?$TSList@PAUTRndPlaybackInterface@@@@QAA?AU01@XZ
// FUNCTION: SHH360 0x82998dc0 ??1?$TSList@PAUTRndPlaybackInterface@@@@QAA@XZ
// FUNCTION: SHH360 0x82998dc8 ??A?$TArray@PAUTRndPlaybackInterface@@@@QAAAAPAUTRndPlaybackInterface@@H@Z
// FUNCTION: SHH360 0x82998dd0 ?Purge@?$THash@PAUTRndPlaybackInterface@@@@QAAXXZ
// FUNCTION: SHH360 0x82998e10 ??$Destroy@PAPAUTRndPlaybackInterface@@@opt@@YAXPAPAUTRndPlaybackInterface@@0@Z
// FUNCTION: SHH360 0x82998e18 ??$UninitializedCopy@PAPAUTRndPlaybackInterface@@PAPAU1@@opt@@YAXPAPAUTRndPlaybackInterface@@00@Z
// FUNCTION: SHH360 0x82998ee8 ??$Move@PAPAUTRndPlaybackInterface@@PAPAU1@@opt@@YAXPAPAUTRndPlaybackInterface@@00@Z
// FUNCTION: SHH360 0x829997f0 ??_G?$TSList@PAUTRndPlaybackInterface@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82999ab0 ??1?$THash@PAUTRndPlaybackInterface@@@@QAA@XZ
// FUNCTION: SHH360 0x82999f30 ?begin@?$THash@PAUTRndPlaybackInterface@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82999f78 ?end@?$THash@PAUTRndPlaybackInterface@@@@QBA?AUiterator@1@XZ
