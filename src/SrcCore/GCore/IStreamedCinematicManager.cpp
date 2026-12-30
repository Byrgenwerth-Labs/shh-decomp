// include-x360: c:\slayer\main\slayer\stdglobal
// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
// flags-x360: /D RND_EXTERNAL
// flags: /D RND_EXTERNAL
// include: c:\slayer\pc
#ifdef _XBOX
#include <StdGlobalResource.h>
#else
#include <slayer\stdglobal\StdGlobalResource.h>
#endif
#include "../../Slayer/Engine/EAnimation/CineCameraNode.h"
#include "GObjects/IStreamedCinematicManager.h"
#include "StdDynArray.hpp"
#include "../../Slayer/StdGlobal/StdCinematics.h"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "TXMLPropertyTextStream.hpp"
#include "CinEventManager.h"
#include "ICinematicsManager.h"
#include "InstanceManager.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "../GMesh/GMMesh.h"
TArray<IStreamedCinematicManager*> IStreamedCinematicManager::s_dCurrentlyPlaying;
TArray<TGMMesh*> IStreamedCinematicManager::s_dpMeshesToDelete; // GLOBAL: SHH 0x11aa1bec
#include "IAudioManager.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdMathTrig.h"
#include "IFXHandleManager.h"
#include "../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "StdTime.h"
#include "ILetterBox.h"
#include "ICameraControl.h"
#include "XMLSpecialFXManager.h"
#include "StdTimer.h"
#undef GetObject
#include "GObjects/GO.h"
#include <limits.h>
#include "ISectorInfo.h"
#include "ICinematicsPlayer.h"
#include "ICharacter.h"
#include "IAnimatedMesh.h"
#include "IUIManager.h"
#include "UIControllers.h"
#include "TGCoreInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "../../Slayer/StdGlobal/StdGlobalLocalizedText.h"
#include "../GMesh/GMAnimMeshAHO.h"
#include "IFXGroup.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "ICinematicLoader.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_Texture.h"
#include "../../Slayer/Standard/PC/StdMathMatrix_pc.hpp"
int IStreamedCinematicManager::m_cameraControlledCineCount = 0;
#include "StdPlatformGuard.h"













static void Object_SetVisible(IObject* obj, bool visible) // FUNCTION: SHH 0x1076c8e0 static Object_SetVisible
{
	if (visible && obj->Ghosted())
		obj->UnGhost();
	else if (!visible && !obj->Ghosted())
		obj->Ghost();
}








void IStreamedCinematicManager::ClearDeletableMeshes() // FUNCTION: SHH 0x10768620 // Verify the mesh-list storage, deletion slot, and clear call. // FUNCTION: SHH360 0x826d2ae8
{
	for (int i = 0; i < s_dpMeshesToDelete.Length(); ++i)
	{
		delete s_dpMeshesToDelete.At(i);
	}
	s_dpMeshesToDelete.Clear();
}















TStreamedCinematicObject::TStreamedCinematicObject() // FUNCTION: SHH 0x107686a0 // FUNCTION: SHH360 0x826d4800
	: m_pCharacter(0), m_pObject(0), m_mesh(0), m_pAnimMesh(0), m_idxAnim(-1),
	  m_startGhosted(false), m_startAnimGhosted(false), m_endGhosted(false), m_renderDisabled(false),
	  m_loadedFromFile(false), m_setPositionAtStartup(false), m_savedScale(1.0f), m_headerIndex(-1), m_hAnim(0) {}
TStreamedCinematicObject::~TStreamedCinematicObject() // FUNCTION: SHH 0x10768780 // FUNCTION: SHH360 0x826d48d0
{}





void TCinMeshRenderLink::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x107687e0 // Needs the original XML formatter expansion and property call sequence. // FUNCTION: SHH360 0x826d5a18
{
	formatter.XML_Attr("Name", m_subMeshName);
}





INSTANCE_IMPLEMENT(IStreamedCinematicManager, IEntity) // FUNCTION: SHH 0x10768810 // FUNCTION: SHH 0x10768820 // FUNCTION: SHH 0x10768830 // FUNCTION: SHH 0x10768840 // FUNCTION: SHH 0x10768850 // FUNCTION: SHH360 0x826cf648 // FUNCTION: SHH360 0x826cf658 // FUNCTION: SHH360 0x826cf668 // FUNCTION: SHH360 0x826cf670 // FUNCTION: SHH360 0x826cf680































IStreamedCinematicManager::IStreamedCinematicManager() // FUNCTION: SHH 0x10768890 // FUNCTION: SHH360 0x826d5d38
	: m_bMuteMusicBus(true), m_bMuteAmbianceBus(true), m_bMuteExplosionsBus(true),
	  m_bMuteImpactsBus(true), m_bMuteAllOtherBusses(true), m_streamLevelDataWhilePlaying(false),
	  m_skipStream(false), m_isCinematicLoaded(false),
#ifndef _XBOX
	  unk230(false),
#endif
	  m_pStreamingCinToSkipIfSkipped(0), m_abortedCinematicByPredecessor(false),
	  m_LastFOV(0.0f), m_WasGodModeOn(false),
#ifndef _XBOX
	  m_cineSize(-1),
#endif
	  m_iTick(0), m_iTime(0.0f), m_fracTick(0.0f), m_iTime_LastFrame(0.0f), m_iTime_ThisShot(0.0f), m_iShotIndex(-1),
	  m_audioTimeElapsedLastFrame(0.0f), m_ghostNonActors(false), m_dynamicLoad(false),
	  m_dynamicLoadPredecessorWaitTime(0.0f), m_directorToLoadAfter(0), m_retriggerable(true),
	  m_looping(false), m_rFOV(0.0f), m_played(false), m_playingIndex(0), m_cine_ticks(0),
	  m_bAutoPlaySoundTrack(true), m_bMuteGameAudio(false), m_resetCameraOnEnd(false),
	  m_cinematicOrder(0), m_bWaitingForStreams(false), m_fTimeWaitedForStreamedCinematicToLoad(0.0f),
	  m_WasPaused(false), m_pEventManager(0), m_isPlaying(false), m_cameraControlledCine(false)
{
	m_bShouldControlCamera = true;
	managerFlags |= MANAGERFLAG_UNK8;
	m_cameraTransform.Identity();
	m_cameraTransformIsSet = false;
	m_timerGroup = 18;
}
IStreamedCinematicManager::~IStreamedCinematicManager() // FUNCTION: SHH 0x10768bc0 // FUNCTION: SHH360 0x826d7488
{
	StopStreamedCinematic(true, false, true);
	ClearStreamedCinematic();
	if (m_pEventManager)
		delete m_pEventManager;
	m_dObject.Clear();
}

void IStreamedCinematicManager::Prop_Serialize() // FUNCTION: SHH 0x10768d40 // FUNCTION: SHH360 0x826cf700
{
	IObject::Prop_Serialize();

#ifdef _XBOX
	GetClassScriptDef()->Prop_AddStr("Cinematic Stream Name", m_strCinematicStream, 0)
		->SetHelpText("Name of cinematic stream to be played")
		->nSlayEdPropType = 2;

	if (GetClassScriptDef()->Prop_AddGrpBegin_(this, "Audio Settings", 0, __FILE__, __LINE__))
#else

	GetClassScriptDef()->Prop_AddStr(
		"Cinematic Stream Name", m_strCinematicStream, 0)
		->SetHelpText("Name of cinematic stream to be played")
		->nSlayEdPropType = 2;

	GetClassScriptDef()->Prop_AddStr(
		"Cinematic Audio Name Override", m_strCinematicAudioOverride, 0)
		->SetHelpText("The name of the audio stream. If this is not set the "
					  "\"Cinematic Stream Name\" is used.");




	if (GetClassScriptDef()->Prop_AddGrpBegin_(this, "Audio Settings", 0, __FILE__, __LINE__))
#endif
	{
		m_cineMusic.mSound.Prop_Serialize(GetClassScriptDef(), 0);
		GetClassScriptDef()->Prop_AddBool("Mute Game Audio?", m_bMuteGameAudio, 0x10)
			->SetHelpText("NOT SUPPORTED - LEGACY - Old Audio Engine - If TRUE all game SFX playing prior to start are muted. Music, Dialogue or SFX played after start will still be heard.");
		GetClassScriptDef()->Prop_AddGrpEnd();
	}

	GetClassScriptDef()->Prop_AddBool("Retriggerable?", m_retriggerable, 0);
	GetClassScriptDef()->Prop_AddBool("Looping?", m_looping, 0);
	GetClassScriptDef()->Prop_AddBool("Ghost All NPCs not in Cinematic?", m_ghostNonActors, 0)
		->SetHelpText("If set, all NPCs not involved in the cinematic will be ghosted during play.");
	GetClassScriptDef()->Prop_AddInt("Cinematic Order", m_cinematicOrder, 0, INT_MIN, INT_MAX)
		->SetHelpText("Specifiy the cinematic in the order they will play");
}




void IStreamedCinematicManager::PreCache() // FUNCTION: SHH 0x10768f10 // STUB: SHH360 0x826d51f0
{
	Mem_PushCategory("PreCacheCinematic", MEMORYGROUP_CINEMATIC);
	TTimerManager::PushTimer(__FILE__, __LINE__, "PreCacheCinematic");
	IStandard->base.pIF->pRes->PreCache(m_assetData, *m_strCinematicStream, RESOURCETYPE_CINEMATIC);
	TFileName xmlFile(m_strCinematicStream, LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_XML, 0);
		if (StrICmp("m07_030_010", *m_strCinematicStream) == 0)
		{
			IStandard->base.pIF->pRes->PreCache("m07_030_010_German", RESOURCETYPE_BINARY_XML, 0);
		}
	}
	else
	{
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_XML, 0);
		if (StrICmp("m07_030_010", *m_strCinematicStream) == 0)
		{
			IStandard->base.pIF->pRes->PreCache("m07_030_010_German", RESOURCETYPE_XML, 0);
		}
	}

	SetDependencyFlags(m_assetData.GetResourceBase(), 0x2000);
	PreCacheStreamedCinematic();








	TTimerManager::PopTimer(__FILE__, __LINE__);
	Mem_PopCategory("PreCacheCinematic");
}

int IStreamedCinematicManager::GetAnimSize() // FUNCTION: SHH 0x107691c0 // The reconstructed body still differs from retail in the compiler comparison. // FUNCTION: SHH360 0x826d0e70
{
	return m_assetData->GetAnimSize();
}


void IStreamedCinematicManager::PreCacheStreamedCinematic() // FUNCTION: SHH 0x107691f0 // STUB: SHH360 0x826d1958
{
	if (!m_strCinematicStream.IsEmpty())
	{
		TTimerManager::PushTimer(__FILE__, __LINE__, "InitCinematic_LoadXML");
		PreCacheEventManager(m_strCinematicStream);
		if (StrICmp("m07_030_010", *m_strCinematicStream) == 0)
		{
			PreCacheEventManager(TString("m07_030_010_German"));
		}


		TTimerManager::PopTimer(__FILE__, __LINE__);
	}
}

bool IStreamedCinematicManager::Init() // FUNCTION: SHH 0x10769300 // STUB: SHH360 0x826d2bd0
{
	if (!IObject::Init())
		return false;

	if (m_tieToSector && !m_tieToStreamGroup)
	{
		ISectorInfo* pSector = rtti_cast<ISectorInfo>((IObject*)m_tieToSector);
		if (pSector)
			m_tieToStreamGroup = pSector->m_tieToStreamGroup;
	}

	if (!m_strCinematicStream.IsEmpty())
	{
		Mem_PushCategory("Cinematic", MEMORYGROUP_CINEMATIC);

		TTimerManager::PushTimer(__FILE__, __LINE__, "LoadCinematic");
		IStandard->base.pIF->pRes->GetResource(m_assetData, *m_strCinematicStream, RESOURCETYPE_CINEMATIC);
		IStandard->base.pIF->Res()->Lock(m_assetData.m_pResBase, 0);
		TTimerManager::PopTimer(__FILE__, __LINE__);
		Mem_PopCategory("Cinematic");

		if (!m_assetData.IsPtrValid())
			return false;

		TTimerManager::PushTimer(__FILE__, __LINE__, "InitCinematic_LoadXML");
		LoadEventManager(m_strCinematicStream);









		TTimerManager::PopTimer(__FILE__, __LINE__);
	}
	else
	{
		m_assetData = 0;
	}

	return true;
}
void IStreamedCinematicManager::InitInLevel() // FUNCTION: SHH 0x107695d0 // FUNCTION: SHH360 0x826d8800
{
	InitCinematic();
	if (m_cinematicOrder == 0)
	{
		LoadAnims();
		InitializeObjects();
	}
}
void IStreamedCinematicManager::CleanData() // FUNCTION: SHH 0x10769600 // FUNCTION: SHH360 0x826d0e98
{
	if (m_assetData.IsPtrValid())
	{
		if (IStandard->base.pIF->pRes)
		{
#ifdef _XBOX
			IStandard->base.pIF->pRes->Unlock(m_assetData.m_pResBase, false, false);
#else
			IStandard->base.pIF->Res()->Unlock(m_assetData.m_pResBase, false, false);
#endif
			m_assetData = 0;
		}
	}
}
bool IStreamedCinematicManager::LoadAnims() // FUNCTION: SHH 0x10769690 // STUB: SHH360 0x826d0f20
{
	if (m_assetData.IsPtrValid())
	{
		Mem_PushCategory("CinematicAnims", MEMORYGROUP_CINEMATIC);
		TTimerManager::PushTimer(__FILE__, __LINE__, "LoadCinematicAnims");

		bool loaded = m_assetData->LoadAnims();

		TTimerManager::PopTimer(__FILE__, __LINE__);
		Mem_PopCategory("CinematicAnims");
		if (!loaded)
			return false;

		m_isCinematicLoaded = true;
	}
	return true;
}


void IStreamedCinematicManager::FreeAnims() // FUNCTION: SHH 0x10769750 // STUB: SHH360 0x826d0fe0
{
	if (m_assetData.IsPtrValid())
	{
		Mem_PushCategory("CinematicAnims", MEMORYGROUP_CINEMATIC);
		TTimerManager::PushTimer(__FILE__, __LINE__, "FreeCinematicAnims");
		m_assetData->FreeAnims();
		TTimerManager::PopTimer(__FILE__, __LINE__);
		Mem_PopCategory("CinematicAnims");

		m_isCinematicLoaded = false;
	}
}

void IStreamedCinematicManager::SetDependencyFlags(TResource_Base* resource, unsigned int flags) // FUNCTION: SHH 0x10769800 // FUNCTION: SHH360 0x826d4d58
{
	if (!resource)
		return;
	TArray<TFileDependency> dependencies;
	IStandard->base.pIF->pRes->GetDependencies(resource, dependencies);
	for (int i = 0; i < dependencies.Length(); ++i)
	{
		TFileDependency& dep = dependencies.At(i);
		if (dep.m_iFileType == RESOURCETYPE_SKELETON_ANIM)
		{
			TResource_Base* pDepRes = IStandard->base.pIF->pRes->GetResource(dep.m_strFileName, RESOURCETYPE_SKELETON_ANIM);
			if (pDepRes)
				pDepRes->m_flags |= flags;
		}
		else if (dep.m_iFileType == RESOURCETYPE_CINEMATIC)
		{
			TResource_Base* pDepRes = IStandard->base.pIF->pRes->GetResource(dep.m_strFileName, RESOURCETYPE_CINEMATIC);
			if (pDepRes)
				SetDependencyFlags(pDepRes, flags);
		}
	}
}

bool IStreamedCinematicManager::InitFinal() // FUNCTION: SHH 0x10769930 // FUNCTION: SHH360 0x826d4910
{
	LoadAnims();
	InitializeObjects();
	return true;
}






void IStreamedCinematicManager::InitCinematic() // FUNCTION: SHH 0x10769950 // STUB: SHH360 0x826d8768
{
	Mem_PushCategory("StreamedCinematic", MEMORYGROUP_CINEMATIC);
	if (m_strCinematicStream.Length())
	{
		TTimerManager::PushTimer(__FILE__, __LINE__, "InitStreamedCinematic");
		InitStreamedCinematic();
		TTimerManager::PopTimer(__FILE__, __LINE__);
	}
#ifndef _XBOX
	if (!m_strCinematicAudioOverride.IsEmpty())
		m_cineMusic.Init(this, *m_strCinematicAudioOverride, m_bAutoPlaySoundTrack);
	else
#endif
		m_cineMusic.Init(this, *m_strCinematicStream, m_bAutoPlaySoundTrack);
	IObject::InitInLevel();
	Mem_PopCategory("StreamedCinematic");
}
void IStreamedCinematicManager::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10769a60
{
	IEntity::SlayEd_QueryDrawInfo(dList);
}
TStreamedCinematicObject* IStreamedCinematicManager::FindObject(const TIDString& meshName) const // FUNCTION: SHH 0x10769a80 // FUNCTION: SHH360 0x826d19d8
{
	for (int i = 0; i < m_dObject.Length(); ++i)
	{
		const TStreamedCinematicObject& object = m_dObject[i];
		if (meshName == object.m_name)
			return const_cast<TStreamedCinematicObject*>(&object);
	}
	return 0;
}

void IStreamedCinematicManager::HideObject(const TIDString& meshName, bool hide) // FUNCTION: SHH 0x10769af0 // Verify the PC ghost and unghost virtual slots. // FUNCTION: SHH360 0x826d1ac8
{
	TStreamedCinematicObject* pObject = FindObject(meshName);
	if (pObject && pObject->m_pObject)
	{
		if (hide)
			pObject->m_pObject->Ghost();
		else
			pObject->m_pObject->UnGhost();
	}
}











void IStreamedCinematicManager::InitializeObjects() // FUNCTION: SHH 0x10769b60 // STUB: SHH360 0x826d2d98
{
	for (int i = 0, n = m_dObject.Length(); i < n; ++i)
	{
		TStreamedCinematicObject& obj = m_dObject.At(i);
		if (obj.m_setPositionAtStartup)
		{
			IObject* pObject = obj.m_pObject;
			if (pObject)
			{
				for (int shot = 0; shot < m_assetData->GetShotCount(); ++shot)
				{
					if (m_assetData->GetObjectAnim(obj.m_headerIndex, shot).IsPtrValid())
					{


						TTimerManager::PushTimer(__FILE__, __LINE__, "CinLoad_SkelSTuff");
						TGMAnimMesh* pAnimMesh = obj.m_pAnimMesh;
						if (pAnimMesh && !pAnimMesh->m_validBoneanimState && pAnimMesh->GetSkelInst())
						{
							TAnimationAPI::Skel_SetBoneTRSInLocalSpace(pAnimMesh->GetSkelInst(), 0, TVector(0.0f, 0.0f, 0.0f), TQuat(0.0f, 0.0f, 0.0f, 1.0f), TVector(1.0f, 1.0f, 1.0f));
						}



						TTimerManager::PopTimer(__FILE__, __LINE__);
						TMatrix4 targetMat;
						QueryObjectTargetMatrix(obj.m_headerIndex, shot, 0.0f, pAnimMesh != 0, targetMat);
						pObject->Mtx_SetWorld(targetMat, true);
						if (pAnimMesh)
						{
							float shotStart = m_assetData->GetShotStartTime(shot);
							TTimerManager::PushTimer(__FILE__, __LINE__, "CinLoad_SetAnim");
							pAnimMesh->CinematicMode_SetAnimation(m_assetData->GetObjectAnim(obj.m_headerIndex, shot), 0.0f);
							TTimerManager::PopTimer(__FILE__, __LINE__);
							TTimerManager::PushTimer(__FILE__, __LINE__, "CinLoad_UpdateBase");
							pAnimMesh->SetCinematicRenderboundUpdateSkip(true);
							pAnimMesh->Update_Base(targetMat, 1.0f, 1.0f, TVector::ZERO);
							pAnimMesh->SetCinematicRenderboundUpdateSkip(false);
							TTimerManager::PopTimer(__FILE__, __LINE__);
						}
						break;
					}
				}
			}
		}
	}
}















bool IStreamedCinematicManager::ReserveMeshInstance(const TIDString& meshName, bool setPositionAtStartup, const TString& instanceName) // FUNCTION: SHH 0x1076a030 // FUNCTION: SHH360 0x826d7718
{
	if (FindObject(meshName))
		return false;
	for (int i = 0; i < m_assetData->ObjectCount(); ++i)
	{
		if (meshName != TIDString(m_assetData->ObjectName(i)))
			continue;
		TGMMesh* pMesh = 0;
		IObject* pObject = TGO::GetObjectByName(TIDString(instanceName));
		if (pObject)
		{
			if (rtti_cast<ICinematicsPlayer>(pObject))
				pObject = TGO::GetPlayer();
			pMesh = pObject->Mesh();
		}
		TStreamedCinematicObject obj;
		obj.m_name = meshName;
		obj.m_startGhosted = false;
		obj.m_startAnimGhosted = false;
		obj.m_endGhosted = false;
		obj.m_idxAnim = 0;
		obj.m_pCharacter = rtti_cast<ICharacter>(pObject);
		obj.m_pObject = pObject;
		obj.m_headerIndex = i;
		obj.m_loadedFromFile = false;
		obj.m_pAnimMesh = rtti_cast<TGMAnimMesh>(pMesh);
		obj.m_mesh = pMesh;
		obj.m_setPositionAtStartup = setPositionAtStartup;
		obj.m_hAnim = pMesh ? pMesh->GetSkelInst() : 0;
		m_dObject.Add(obj);
		return true;
	}
	return false;
}


bool IStreamedCinematicManager::SetMeshInstanceToFinalPosition(const TIDString& meshName, const TString& instanceName) // FUNCTION: SHH 0x1076a360 // FUNCTION: SHH360 0x826d31a0
{
	TMatrix4 matrix;
	for (int i = 0; i < m_assetData->ObjectCount(); ++i)
	{
		if (meshName == TIDString(m_assetData->ObjectName(i)))
		{
			IObject* pObject = TGO::GetObjectByName(TIDString(instanceName));
			if (pObject)
			{
				if (m_assetData->GetShotCount() > 0)
				{
					for (int shot = m_assetData->GetShotCount() - 1; shot > 0; --shot)
					{
						if (m_assetData->GetObjectAnim(i, shot).IsPtrValid())
						{
							TGMMesh* pMesh = pObject->Mesh();
							float shotDuration = m_assetData->GetShotEndTime(shot) - m_assetData->GetShotStartTime(shot);
							QueryObjectTargetMatrix(i, shot, shotDuration, pMesh != 0, matrix);
							pObject->Mtx_SetWorld(matrix, true);
							if (pMesh)
							{
								TGMAnimMesh* pAnimMesh = rtti_cast<TGMAnimMesh>(pMesh);
								if (pAnimMesh)
								{
									pAnimMesh->CinematicMode_SetAnimation(m_assetData->GetObjectAnim(i, shot), shotDuration);
									pAnimMesh->Update_Base(matrix, 1.0f, 1.0f, TVector::ZERO);
									pAnimMesh->CinematicMode_Stop();
								}
								else
								{
									pMesh->Update_Base(matrix, 1.0f, 1.0f, TVector::ZERO);
								}
							}
							break;
						}
					}
				}
			}
			else
			{
				Warning(WARNING_Cinematics, TString("Couldn't 'snap' linked instance '%s' to start position, because it coulnd't be found!", *instanceName));
			}
			return true;
		}
	}
	return false;
}











bool IStreamedCinematicManager::AssignMeshInstance(const TIDString& meshName, IObject* pInstance, bool endGhosted) // FUNCTION: SHH 0x1076a9b0 // FUNCTION: SHH360 0x826d1b30
{
	TStreamedCinematicObject* pObj = FindObject(meshName);
	if (pObj)
	{
		ICharacter* pCharacter = 0;
		TGMMesh* pMesh = 0;
		TGMAnimMesh* pAnimMesh = 0;
		if (rtti_cast<ICinematicsPlayer>(pInstance))
			pInstance = TGO::GetPlayer();
		pMesh = pInstance->Mesh();
		if (pMesh)
		{
			ASSERT(pMesh);
			pAnimMesh = rtti_cast<TGMAnimMesh>(pMesh);
			pCharacter = rtti_cast<ICharacter>(pInstance);
			if (pCharacter)
				pAnimMesh = pCharacter->m_pMesh;
			pObj->m_pCharacter = pCharacter;
			pObj->m_pObject = pInstance;
			pObj->m_pAnimMesh = pAnimMesh;
			pObj->m_mesh = pMesh;
			pObj->m_hAnim = pMesh->GetSkelInst();
			pObj->m_endGhosted = endGhosted;
			return true;
		}
		else
		{
			Warning(WARNING_LevelDesign, TString("Cinematic trying to bind to mesh '%s', found object id=%d, but this mesh looks to be 'deleted/killed'", meshName.ToCharPtr(), pInstance->id));
			return false;
		}
	}
	return false;
}

bool IStreamedCinematicManager::LoadMesh(const TIDString& meshName, const char* targetName, const char* subMesh,
	const char* textureSuffix, bool isMesh, const TArray<TCinMeshRenderLink>& renderLinks,
	bool startGhosted, bool startAnimGhosted, bool endGhosted, bool disableStreaming, TString strDialogueID) // FUNCTION: SHH 0x1076aba0 // FUNCTION: SHH360 0x826d79c8
{
	bool success = false;
	for (int i = 0; i < m_assetData->ObjectCount(); ++i)
	{
		if (meshName == TIDString(m_assetData->ObjectName(i)))
		{
			for (int j = 0; j < m_dObject.Length(); ++j)
			{
				if (m_dObject[j].m_name == meshName)
				{
					m_dObject.Remove(j);
					continue;
				}
			}

			IObject* pObj = 0;
			IAnimatedMesh* pAnimObj = 0;
			ICharacter* pCharacter = 0;
			TGMMesh* pMesh = 0;
			TGMAnimMesh* pAnimMesh = 0;
			if (isMesh)
			{
				int streamGroupIndex = GetStreamGroupIndexForObject(this);
				IStandard->base.pIF->pRes->BeginStreamGroup(streamGroupIndex);
				pAnimObj = rtti_cast<IAnimatedMesh>(TGO::Object_SpawnBegin(IAnimatedMesh::GetClassScriptDef()));
				pAnimObj->mesh.m_file = targetName;
				if (subMesh && StrLen(subMesh))
					pAnimObj->mesh.m_baseMeshName = TIDString(subMesh);
				if (textureSuffix && StrLen(textureSuffix))
					pAnimObj->m_textureVariationOverride = textureSuffix;
				bool accepted; // R36: Retail records the spawn result without reading it.
				if (TGO::Object_SpawnEnd(pAnimObj, 0, m4Identity, true))
				{
					pObj = pAnimObj;
					pMesh = pAnimObj->m_pMesh;
					pAnimMesh = rtti_cast<TGMAnimMesh>(pAnimObj->m_pMesh);
					accepted = true;
				}
				else
				{
					Warning(WARNING_Cinematics, TString("[IStreamedCinematicManager::LoadMesh] Could not load mesh ('%s') Cinematic file %s, object id = %d", targetName, *m_strCinematicStream, id));
					accepted = false;
				}
				IStandard->base.pIF->pRes->EndStreamGroup();
			}
			else
			{
				TScriptDef* pDef = TInstanceManager::FindScriptDef(targetName);
				if (pDef)
				{
					pObj = TGO::Object_SpawnBegin(pDef->GetTypeInfo());
					if (pObj && TGO::Object_SpawnEnd(pObj, 0, m4Identity, true))
					{
						pMesh = pObj->Mesh();
						pCharacter = rtti_cast<ICharacter>(pObj);
					}
					else
					{
						Warning(WARNING_Cinematics, TString("[IStreamedCinematicManager::LoadMesh] Could not load instance ('%s')", targetName));
					}
				}
				else
				{
					Warning(WARNING_Cinematics, TString("[IStreamedCinematicManager::LoadMesh] Could not find instance ('%s')", targetName));
				}
			}

			if (!pObj)
				break;

			if (!strDialogueID.IsEmpty())
				pObj->m_SpeakerTag = strDialogueID;
			if (startGhosted)
				pObj->Ghost();
			pObj->m_instanceName = meshName;
			TResource<TRndModel> pIF = pMesh->m_pModel;
			if (pIF.IsPtrValid())
			{
				for (int j = 0; j < renderLinks.Length(); ++j)
				{
					unsigned short idx;
					if (pIF->GetMesh(renderLinks[j].GetSubMeshName(), idx))
						pIF->RenderMeshLink(pMesh->m_baseMesh, idx);
				}
			}
			TStreamedCinematicObject cinObj;
			cinObj.m_name = meshName;
			cinObj.m_startGhosted = startGhosted;
			cinObj.m_startAnimGhosted = startAnimGhosted;
			cinObj.m_endGhosted = endGhosted;
			cinObj.m_idxAnim = 0;
			cinObj.m_pCharacter = pCharacter;
			cinObj.m_pObject = pObj;
			cinObj.m_headerIndex = i;
			cinObj.m_loadedFromFile = true;
			cinObj.m_pAnimMesh = pAnimMesh;
			cinObj.m_hAnim = pMesh->GetSkelInst();
			if (!startGhosted && !m_dynamicLoad)
			{
				// R36: Retail initializes world before unghosting the object.
				TMatrix4 world(true);
				pObj->UnGhost();
			}
			m_dObject.Add(cinObj);
			success = true;
			break;
		}
	}
	if (!success)
		Warning(WARNING_Cinematics, TString("Cinematic %s: Object %s refers to auto-load-mesh named %s, but this could not be found!", *m_strCinematicStream, meshName.ToCharPtr(), targetName));
	return success;
}

void L_SetOffset(IFXGroup* pGroup, const TVector& position, const TVector& rotation) // FUNCTION: SHH 0x1076b840 // FUNCTION: SHH360 0x826cf890
{
	TRotation rotX(g_vX, rotation.x);
	TRotation rotY(g_vY, rotation.y);
	TRotation rotZ(g_vZ, rotation.z);
	TMatrix3 mat;
	mat.Identity();
	mat = rotX.ToMatrix() * mat;
	mat = rotY.ToMatrix() * mat;
	mat = rotZ.ToMatrix() * mat;
	TMatrix4 mat4(mat, position);
	pGroup->UpdatePosition(mat4);
}
void IStreamedCinematicManager::LoadFX(const TIDString& meshName, TFXHandle* pFX, const char* refID, const TVector& offset, const TVector& rotationDegrees, const TIDString& attachmentName) // FUNCTION: SHH 0x1076bc60 // FUNCTION: SHH360 0x826d5340
{
	if (!pFX)
		return;
	TVector rotation = rotationDegrees * 0.017453292f;
	TStreamedCinematicObject* pObj = FindObject(meshName);
	if (pObj && pObj->m_pObject)
	{
		if (!attachmentName.IsEmpty())
		{
			if (pObj->m_pObject->Attachment_Get(attachmentName, false))
			{
				pFX->GetFXGroup()->Attach_Attachment(pObj->m_pObject->GetID(), attachmentName);
			}
			else
			{
				TGMMesh* pMesh = pObj->m_pObject->Mesh();
				if (pMesh)
				{
					if (pMesh->GetSkelInst())
					{
						short boneIdx = TAnimationAPI::Skel_GetBoneIndex(pMesh->GetSkelInst(), attachmentName);
						if (boneIdx != -1)
						{
							pFX->GetFXGroup()->Attach_Bone(pObj->m_pObject->GetID(), boneIdx, true);
							pFX->GetFXGroup()->SetOffset(offset, rotation);
						}
					}
					else
					{
						pFX->GetFXGroup()->Attach_Mesh(pObj->m_pObject->GetID(), meshName, pObj->m_pObject->Mesh(), true);
						pFX->GetFXGroup()->SetOffset(offset, rotation);
					}
				}
			}
			pFX->GetFXGroup()->m_tieToSector = pObj->m_pObject->m_tieToSector;
		}
		else
		{
			L_SetOffset(pFX->GetFXGroup(), offset, rotation);
		}
		pObj->m_fxList.Add(TFXRecord(refID, pFX));
	}
	else
	{
		Warning(WARNING_Cinematics, TString("Could not find mesh named ('%s') in cinematic data", *meshName.ToString()));
	}
}
void IStreamedCinematicManager::TriggerFX(const TIDString& meshName, const char* refID, EParticleEventMsg msg) // FUNCTION: SHH 0x1076c0b0 // FUNCTION: SHH360 0x826d1c68
{
	TStreamedCinematicObject* pObject = FindObject(meshName);
	if (pObject)
	{
		for (int i = 0, count = pObject->m_fxList.Length(); i < count; ++i)
		{
			if (StrICmp(*pObject->m_fxList[i].m_refID, refID) == 0)
			{
				pObject->m_fxList[i].m_pFX->ProcEvent(TFXEvent(msg));
				break;
			}
		}
	}
}
bool IStreamedCinematicManager::ContainsCameraData() // FUNCTION: SHH 0x1076c170 // FUNCTION: SHH360 0x826d1080
{
#ifdef _XBOX
	return m_assetData->ContainsCameraData();
#else
	return m_assetData.IsPtrValid() && m_assetData->ContainsCameraData();
#endif
}
IStreamedCinematicManager* IStreamedCinematicManager::IsStreamingCinePlaying() // FUNCTION: SHH 0x1076c1f0 // FUNCTION: SHH360 0x826d1d58
{
	for (int i = 0; i < s_dCurrentlyPlaying.Length(); ++i)
		if (s_dCurrentlyPlaying[i]->ContainsCameraData())
			return s_dCurrentlyPlaying[i];
	return 0;
}
bool IStreamedCinematicManager::IsSubtitleActive() { return false; } // FUNCTION: SHH 0x1076c260 // FUNCTION: SHH360 0x826cfa80
void IStreamedCinematicManager::CinObjects_SetShot(int shotIndex) // FUNCTION: SHH 0x1076c270 // FUNCTION: SHH360 0x826d3618
{
	ElapseCamera(shotIndex, 0.0f);
	for (int i = 0; i < m_dObject.Length(); ++i)
	{
		TStreamedCinematicObject& obj = m_dObject.At(i);
		if (obj.m_pObject)
		{
			STD_XBOX_ONLY(ASSERTMSG(!obj.m_pObject->WaitingForDeletion(), TErrorString("Cinematic object '%s' is supposed to be in cinematic but its instance has been deleted!", m_assetData->ObjectName(obj.m_headerIndex)));)











































			STD_PC_ONLY(ASSERTMSG(!obj.m_pObject->WaitingForDeletion(), TErrorString("Cinematic object '%s' is supposed to be in cinematic but its instance has been deleted!", m_assetData->ObjectName(obj.m_headerIndex)));)
		}
		if (obj.m_headerIndex >= m_assetData->ObjectCount())
		{
			ObjLog(TString("IStreamedCinematicManager::CinObjects_SetShot obj.m_headerIndex is not valid %d", obj.m_headerIndex));
			return;
		}
		bool bHide = true;
		if (!m_assetData->ValidObjectShot(obj.m_headerIndex, shotIndex))
			ObjLog(TString("IStreamedCinematicManager::CinObjects_SetShot shotIndex is not valid %d", shotIndex));
		else if (m_assetData->GetObjectAnim(obj.m_headerIndex, shotIndex) != 0)
			bHide = false;
		if (bHide != obj.m_renderDisabled)
		{
			obj.m_renderDisabled = bHide;
			if (obj.m_pObject)
				Object_SetVisible(obj.m_pObject, !bHide);
		}
		if (bHide)
			continue;
		TVector position;
		TQuat rotation;
		m_assetData->GetObjectShotStartingPos(obj.m_headerIndex, shotIndex, position, rotation);
		TMatrix4 matrix;
		matrix = MMatrixFromQuat(rotation);
		matrix.rl = position;
		if (obj.m_pObject)
		{
			if (obj.m_pCharacter)
				obj.m_pCharacter->Mtx_SetWorldNoInterp(matrix, true);
			else if (!obj.m_pObject->m_fTeleportedDuringCinematic)
				obj.m_pObject->Mtx_SetWorld(matrix, true);
			TGTickParams params;
			params.elapsed = 0.0f;
			obj.m_pObject->Tick(params);
		}
	}
	TRndWeatherParticleFog::OnCameraCut(TGO::GetCamera()->Mtx_GetWorld().rl);
}

























TResource<HavokAnimationAPI::THavokAnimData> IStreamedCinematicManager::QueryObjectTargetMatrix(int iObjectIndex, int iShotIndex, float time, bool isSkinned, TMatrix4& matrix) // FUNCTION: SHH 0x1076c950 // STUB: SHH360 0x826d1e70
{
	TMatrix4 transform_start(true);
	m_assetData->GetObjectShotStartingPos(iObjectIndex, iShotIndex, transform_start);
	TMatrix4 transform_relative(true);
	ASSERTMSG(m_assetData->ValidObjectShot(iObjectIndex, iShotIndex), TErrorString("QueryObjectTargetMatrix failed for object %s using shot index %d", m_assetData->ObjectName(iObjectIndex), iShotIndex));
	TResource<HavokAnimationAPI::THavokAnimData> animation = m_assetData->GetObjectAnim(iObjectIndex, iShotIndex);
	TAnimationAPI::Skel_GetOriginTransformForAnimInModelSpace(animation, time, transform_relative, !isSkinned);
	matrix = transform_relative * transform_start;
	return animation;
}


void IStreamedCinematicManager::ElapseCamera(int iShotIndex, float fElapsed) // FUNCTION: SHH 0x1076cc50 // STUB: SHH360 0x826d2078
{
	if (m_assetData->ContainsCameraData())
	{
		bool status = false;
		if (!m_assetData->ContainsCameraData())
		{
			ObjLog(TString("IStreamedCinematicManager::ElapseCamera '%s' assetData does not contain a camera!", m_instanceName.ToCharPtr()));
			return;
		}
		if (!m_assetData->ValidCameraShot(m_iShotIndex))
		{
			ObjLog(TString("IStreamedCinematicManager::ElapseCamera '%s' assetData camera anim does not contain a shot with the requested index %d!", m_instanceName.ToCharPtr(), m_iShotIndex));
			return;
		}
		TCineCameraNode nodeData;
		status = TAnimationAPI::Anim_GetCameraData(m_assetData->GetCameraAnim(m_iShotIndex), fElapsed, nodeData, 0);









		ASSERT(status);
		TQuat q(nodeData.rotation.x, nodeData.rotation.y, nodeData.rotation.z, nodeData.rotation.w);
		TMatrix4 mCam;
		mCam = MMatrixFromQuat(q);
		mCam.rl = TVector(nodeData.translation.x, nodeData.translation.y, nodeData.translation.z);
		float width, height;
		TRndDeviceManager::GetCanvasResolution(width, height, NULL);
		float InvAspectRatio = height / width;
		float radians = nodeData.fov * 0.5f * (3.14159265358979323846f / 180.0f);
		float vertFOVradians = MATan(1.0f, tanf(radians) * InvAspectRatio);
		float camFOV = vertFOVradians * 2.0f * static_cast<float>(180.0 / 3.14159265358979323846);
		mCam.rx *= -1.0f; mCam.rz *= -1.0f;
		if (m_cameraTransformIsSet)
			mCam = mCam * m_cameraTransform;
		ICameraControlManager* pCamera = TGO::Interface_MasterCamera();
		if (!pCamera->IsCameraLocked()) {
			pCamera->SetCameraLocked(true);
			TSoundAPI::GetSingleton()->StartDuck();
		}
		pCamera->SetLockedCameraMatrix(mCam); pCamera->SetLockedFOV(camFOV);
	}
}
void IStreamedCinematicManager::CinObjects_Elapse(float& startFrameShotElapsed, float thisFrameElapsed, float thisTickOnly) { // FUNCTION: SHH 0x1076d350 // FUNCTION: SHH360 0x826d39d8
	float newElapsed = startFrameShotElapsed + thisFrameElapsed;
	ElapseCamera(m_iShotIndex, newElapsed);
	for (int i = 0; i < m_dObject.Length(); ++i) {
		TStreamedCinematicObject& obj = m_dObject.At(i);
		if (obj.m_renderDisabled) continue;
		if (obj.m_pObject) {
			STD_XBOX_ONLY(ASSERTMSG(!obj.m_pObject->WaitingForDeletion(), TErrorString("Cinematic object '%s' is supposed to be in cinematic but its instance has been deleted!", m_assetData->ObjectName(obj.m_headerIndex)));)











































			STD_PC_ONLY(ASSERTMSG(!obj.m_pObject->WaitingForDeletion(), TErrorString("Cinematic object '%s' is supposed to be in cinematic but its instance has been deleted!", m_assetData->ObjectName(obj.m_headerIndex)));)
		}
		TGMAnimMesh* pAnimMesh = obj.m_pAnimMesh;
		TMatrix4 transform;
		TResource<HavokAnimationAPI::THavokAnimData> animation = QueryObjectTargetMatrix(obj.m_headerIndex, m_iShotIndex, newElapsed, pAnimMesh != 0, transform);
		if (obj.m_pObject)
		{
			if (obj.m_pCharacter)
				obj.m_pCharacter->Mtx_SetWorldNoInterp(transform, true);
			else if (!obj.m_pObject->m_fTeleportedDuringCinematic)
				obj.m_pObject->Mtx_SetWorld(transform, true);
		}
		if (pAnimMesh)
		{
			pAnimMesh->CinematicMode_SetAnimation(animation, newElapsed);
			pAnimMesh->CinematicMode_TickFacial(thisTickOnly);
		}
		if (obj.m_mesh)
		{
			obj.m_mesh->Update_Base(transform, 0.0f, 1.0f, TVector::ZERO);
			for (int j = 0; j < obj.m_textureHints.Length(); ++j)
			{
				TTextureHintRecord& hint = obj.m_textureHints.At(j);
				if (obj.m_mesh->m_pModel.IsResourceValid())
					obj.m_mesh->m_pModel->VisualHint_Texture(hint.m_texture, hint.m_material, hint.m_TextureIndex, false);
			}
		}
		if (obj.m_pObject)
		{
			TGTickParams params;
			params.elapsed = thisFrameElapsed;
			obj.m_pObject->Tick(params);
		}
	}
	startFrameShotElapsed = newElapsed;
}






























































































void IStreamedCinematicManager::Tick(const TGTickParams& __params) // FUNCTION: SHH 0x1076d820 // STUB: SHH360 0x826d3d18
{
#ifndef _XBOX
	if (unk230)
	{
		_UI::IUIManager* pUI = _UI::IUIManager::Instance();
		if (pUI->GetScreenList()->GetCurrentScreen()->GetName() == TIDStringLiteral("HUD"))
		{
			unk230 = false;
			PlayStreamedCinematic();
		}
		return;
	}
#endif
	if (m_iTime < 1.0 && IsPlaying())
	{
		if (!m_strCinematicStream.IsEmpty() && ContainsCameraData())
		{
			_UI::IUIManager* pUI = _UI::IUIManager::Instance();
			if (pUI->GetScreenList()->GetCurrentScreen()->GetName() != TIDStringLiteral("HUD"))
			{
				_UI::TUIController* pController = pUI->GetScreenList()->GetCurrentScreen()->GetController("SwitchToHUD");
				if (pController)
					pController->Trigger(0);
				else
					m_skipStream = true;
			}
		}
	}

	TGTickParams params = __params;
	HavokAnimationAPI::g_bHackMakeAllTrackWeights1 = IsPlaying();
	if (!TGO::FullFrameHasElapsed())
		params.elapsed = 0.001f;
	if (m_bWaitingForStreams)
		UpdateStreamCheck(params.elapsed);
	if (static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->IsPaused())
	{
		TGTickParams pausedParams = __params;
		pausedParams.elapsed = 0.0f;
		IObject::Tick(pausedParams);
		return;
	}

	m_iTime_LastFrame = m_iTime;
	if (IsPlaying() && TGO::IsGameFrozen())
		m_WasPaused = true;

	if (HasCinematic() && IsPlaying() &&
		!static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->IsPaused())
	{
		if (!m_WasPaused)
			m_cineMusic.AdjustElapsed(m_iTime, params.elapsed, m_audioTimeElapsedLastFrame);
		m_iTime += params.elapsed;
	}

	bool tick2DItems = false; // R36: The PC build sets this flag without ticking 2D items.
	if (IsPlaying() && HasCinematic())
	{
		TMatrix4 mOrigin, mRoot; // R36: The PC build leaves the shot matrices unused.
		if (m_skipStream)
		{
			StopStreamedCinematic(true, false, false);
			m_skipStream = false;
			return;
		}
		float fTick = m_iTime * static_cast<float>(TTickTime::m_tps);
		m_iTick = static_cast<int>(fTick);
		m_fracTick = fTick - static_cast<float>(m_iTick);
		TGO::Cine_SetStreamTime(m_iTime);

		if (m_iTime_LastFrame != 0.0 && m_iTick + 1 >= m_assetData->Duration())
		{
			StopStreamedCinematic(false, true, false);
			goto exitTick;
		}

		if (m_subtitleLines.Length() && m_currentSubtitleNdx < m_subtitleLines.Length())
		{
			if (m_iTime > m_subtitleLines[m_currentSubtitleNdx].m_startTime)
			{
				TMovieSubtitleManager::TLineEntry& thisLine = m_subtitleLines[m_currentSubtitleNdx];
				TGCoreInterface::GetGCoreInterface()->DisplayDialogText(0,
					IStandard->base.pIF->pStringTable->GetLocalText(TIDString(IStandard->base.pIF->pMovieSubtitleManager->String(thisLine.m_speaker)), 0),
					IStandard->base.pIF->pStringTable->GetLocalText(thisLine.m_stringID, 0),
					0, 0, 0, thisLine.m_duration);
				++m_currentSubtitleNdx;
			}
		}
		if (m_charPlayingCinematicDelay)
			--m_charPlayingCinematicDelay;
		int nIter = 0;
		for (;;)
		{
			ASSERT(++nIter < 10);


			int iShotIndex = m_assetData->GetShotIndex(m_iTime * static_cast<float>(TTickTime::m_tps));
			ASSERT(iShotIndex >= 0 && iShotIndex < m_assetData->GetShotCount());
			if (iShotIndex != m_iShotIndex)
			{
				++m_iShotIndex;
				CinObjects_SetShot(m_iShotIndex);
				m_iTime_ThisShot = 0.0f;
			}
			CinObjects_Elapse(m_iTime_ThisShot, m_iTime - m_iTime_LastFrame, params.elapsed);
			break;
		}
		if (m_pEventManager)
			m_pEventManager->Tick(params.elapsed);
		tick2DItems = true;
	}

exitTick:
	IObject::Tick(params);
	const int nSubtitles = m_subtitleLines.Length(); // R36: The PC build leaves the subtitle count unused.
}

void IStreamedCinematicManager::Pre_ElapseDirector() // FUNCTION: SHH 0x1076e510 // FUNCTION: SHH360 0x826d2370
{
	if (!IsPlaying())
		return;
	for (int i = 0; i < m_dObject.Length(); ++i)
	{
		TStreamedCinematicObject& obj = m_dObject.At(i);
		if (obj.m_pObject)
		{
			TMatrix4 mat;
			obj.m_pObject->Mtx_SetWorld(mat, true);
		}
	}
}

void IStreamedCinematicManager::ClearStreamedCinematic() // FUNCTION: SHH 0x1076e5b0 // FUNCTION: SHH360 0x826d4948
{
	if (s_dCurrentlyPlaying.Contains(this))
#ifdef _XBOX
		s_dCurrentlyPlaying.RemoveItem(this);
#else
		s_dCurrentlyPlaying.Remove(s_dCurrentlyPlaying.Idx(this));
#endif
}
void IStreamedCinematicManager::InitStreamedCinematic() // FUNCTION: SHH 0x1076e600 // FUNCTION: SHH360 0x826d8300
{
	m_cine_ticks = static_cast<int>(m_assetData->Duration());
	if (m_pEventManager)
	{
		m_pEventManager->Init();
		m_pEventManager->InitInLevel();
	}
	m_currentSubtitleNdx = 0;
	m_subtitleLines.Clear();
	if (IStandard->base.pIF->pMovieSubtitleManager)
		IStandard->base.pIF->pMovieSubtitleManager->Query(*m_strCinematicStream, m_subtitleLines);
	int count = m_assetData->ObjectCount();
	TGMAnimMesh* pMeshAnim;
	IObject* pObject;
	ICharacter* pCharacter;
	for (int i = 0; i < count; ++i)
	{
		const char* pName = m_assetData->ObjectName(i);
		TIDString idName(pName);
		bool isDuplicate = false;
		for (int j = 0, n = m_dObject.Length(); j < n; ++j)
			if (m_dObject[j].m_name == idName)
			{
				isDuplicate = true;
				break;
			}
		if (isDuplicate)
			continue;
		pObject = TGO::GetObjectByName(idName);
		if (rtti_cast<ICinematicsPlayer>(pObject))
			pObject = TGO::GetPlayer();
		if (pObject && pObject->Disabled())
			pObject = 0;
		if (!pObject)
		{
			m_dUnfoundObjects.Add(TUnfoundObject(i, pName));
			continue;
		}
		pMeshAnim = 0;
		pCharacter = rtti_cast<ICharacter>(pObject);
		TGMMeshSpec* pSpec;
		TGMMesh* pMesh;
		if (pObject->Mesh_Get(pSpec, pMesh))
		{
			pMeshAnim = rtti_cast<TGMAnimMesh>(pMesh);
			if (pMeshAnim && !pMeshAnim->GetSkelInst())
				pMeshAnim = 0;
		}
		TStreamedCinematicObject cinObj;
		cinObj.m_name = idName;
		cinObj.m_startAnimGhosted = false;
		cinObj.m_endGhosted = pObject->Ghosted();
		cinObj.m_idxAnim = 0;
		cinObj.m_mesh = pMesh;
		cinObj.m_pAnimMesh = pMeshAnim;
		cinObj.m_pCharacter = pCharacter;
		cinObj.m_pObject = pObject;
		cinObj.m_headerIndex = i;
		if (cinObj.m_pCharacter)
			cinObj.m_hAnim = pCharacter->m_pMesh->GetSkelInst();
		else if (pMeshAnim)
			cinObj.m_hAnim = pMeshAnim->GetSkelInst();
		m_dObject.Add(cinObj);
	}
}

#ifdef _XBOX
void IStreamedCinematicManager::LoadEventManager(const TString& resource) // STUB: SHH360 0x826d10b8
{
	if (!m_pEventManager)
	{
		m_pEventManager = TCinEventManager::Create(resource, this);
		ASSERTMSG(m_pEventManager, TErrorString("Failed to load queried CinEvent XML file '%s'", *resource));
	}
}
void IStreamedCinematicManager::PreCacheEventManager(const TString& resource) // STUB: SHH360 0x826d1160
{
	m_pEventManager = TCinEventManager::Create(resource, this);
	ASSERTMSG(m_pEventManager, TErrorString("Failed to load queried CinEvent XML file '%s' during precache", *resource));
}
bool IStreamedCinematicManager::PlayStreamedCinematic() // FUNCTION: SHH360 0x826d65a8
{
	if (m_cinematicOrder > 0)
		static_cast<ICinematicLoader*>(ICinematicLoader::GetSingleton())->EnsureLoaded(m_cinematicOrder - 1);
	if (!HasCinematic())
		return true;
	m_iTick = 0;
	m_cineMusic.Reset();
	if (m_assetData.IsPtrValid())
	{
		if (!m_looping)
		{
			if (IsStreamingCinePlaying() && !m_playingIndex)
				return false;
			ASSERT(!IsStreamingCinePlaying() || m_playingIndex);
		}
#else















void IStreamedCinematicManager::LoadEventManager(const TString& resource) // FUNCTION: SHH 0x1076eb30
{
	if (!m_pEventManager)
	{
		m_pEventManager = TCinEventManager::Create(resource, this);

		ASSERTMSG(m_pEventManager, TErrorString("Failed to load queried CinEvent XML file '%s'", *resource));
	}
}
void IStreamedCinematicManager::PreCacheEventManager(const TString& resource) // FUNCTION: SHH 0x1076ec20
{
	m_pEventManager = TCinEventManager::Create(resource, this);

	ASSERTMSG(m_pEventManager, TErrorString("Failed to load queried CinEvent XML file '%s' during precache", *resource));
}




























































bool IStreamedCinematicManager::PlayStreamedCinematic() // FUNCTION: SHH 0x1076ed00
{

	if (!m_strCinematicStream.IsEmpty() && ContainsCameraData())
	{
		_UI::IUIManager* pUI = _UI::IUIManager::Instance();
		if (pUI->GetScreenList()->GetCurrentScreen()->GetName() != TIDStringLiteral("HUD"))
		{
			unk230 = true;
			return false;
		}
	}

	if (m_cinematicOrder > 0)
		static_cast<ICinematicLoader*>(ICinematicLoader::GetSingleton())->EnsureLoaded(m_cinematicOrder - 1);

	if (!HasCinematic())
		return true;
	m_iTick = 0;
	m_cineMusic.Reset();
	if (m_assetData.IsPtrValid())
	{
		if (!m_looping)
		{
			if (IsStreamingCinePlaying() && !m_playingIndex)
				return false;
			ASSERT(!IsStreamingCinePlaying() || m_playingIndex);
		}
#endif
		if (m_played && !m_retriggerable)
			return false;

		m_played = true;
		int nStreamGroup = GetStreamGroupIndexForObject(this);
		IStandard->base.pIF->pRes->BeginStreamGroup(nStreamGroup);
		if (m_pEventManager && !m_looping)
			m_pEventManager->Event_StartPlaying();
		IStandard->base.pIF->pRes->EndStreamGroup();

		IStandard->base.pIF->pDynamicParams->timeScale = 1.0f;
		m_charPlayingCinematicDelay = 2;
		for (int i = m_dObject.Length() - 1; i >= 0; --i)
		{
			TStreamedCinematicObject& cinObj = m_dObject[i];
			if (cinObj.m_pObject && (cinObj.m_pObject->WaitingForDeletion() || cinObj.m_pObject->Disabled()))
				m_dObject.Remove(i);
		}
		for (int i = 0; i < m_dObject.Length(); ++i)
		{
			TStreamedCinematicObject& cinObj = m_dObject[i];
			if (cinObj.m_pObject)
			{
				if (!cinObj.m_startAnimGhosted)
					cinObj.m_pObject->UnGhost();
				cinObj.m_pObject->SetPlayingCinematic(true);
				cinObj.m_pObject->m_fTeleportedDuringCinematic = false;
				cinObj.m_savedScale = cinObj.m_pObject->Render_GetScale();
				cinObj.m_pObject->Event_CineStart(this);
			}
			if (cinObj.m_pCharacter)
			{
				cinObj.m_pCharacter->Event_PlayStreamedCinematic();
				cinObj.m_pObject->Render_SetScale(1.0f);
			}
		}
		m_rFOV = IStandard->base.pIF->pDynamicParams->fov;
		m_isPlaying = true;
		if (!s_dCurrentlyPlaying.Contains(this))
			s_dCurrentlyPlaying.Add(this);

		for (int i = 0; i < m_dObject.Length(); ++i)
		{
			TStreamedCinematicObject& cinObj = m_dObject[i];
			if (cinObj.m_pCharacter)
				cinObj.m_pCharacter->m_bTickDisabledViaCinematics = true;
		}
		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->AddStreamedCinematic(this);
	}

	m_ghostedNPCs.Clear();
	if (m_ghostNonActors)
	{
		TArray<IObject*> npcList;
		TGO::List_GetNearObject(npcList, TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
		for (int i = 0; i < npcList.Length(); ++i)
		{
			if (npcList[i]->Ghosted())
				continue;

			bool found = false;
			for (int j = 0; j < m_dObject.Length(); ++j)
			{
				if (m_dObject[j].m_pObject == npcList[i])
				{
					found = true;
					break;
				}
			}
			if (!found)
			{
				npcList[i]->Ghost();
				m_ghostedNPCs.Add(npcList[i]->GetID());
			}
		}
	}
	IAudioManager::GetSingleton()->SetTriggeringItem(IAudioManager::NONE);
	m_cineMusic.Play();
	if (!m_strCinematicStream.IsEmpty() && ContainsCameraData())
	{
		m_WasGodModeOn = IStandard->base.pIF->pDynamicParams->godMode;
		IStandard->base.pIF->pDynamicParams->godMode = true;
	}
	return true;
}



void IStreamedCinematicManager::SetCameraTransformOffset(const TMatrix4& offset) // FUNCTION: SHH 0x1076f790 // FUNCTION: SHH360 0x826cfa90
{
	m_cameraTransform = offset;
	m_cameraTransformIsSet = true;
}



void IStreamedCinematicManager::StopStreamedCinematic(bool skipAll, bool allowLoop, bool bDeleting) // FUNCTION: SHH 0x1076f7c0 // FUNCTION: SHH360 0x826d6d88
{
	if (HasCinematic() && m_isPlaying)
	{
		if (s_dCurrentlyPlaying.Contains(this))
#ifdef _XBOX
			s_dCurrentlyPlaying.RemoveItem(this);
#else
			s_dCurrentlyPlaying.Remove(s_dCurrentlyPlaying.Idx(this));
#endif
		m_iShotIndex = -1;
		m_iTime_LastFrame = 0.0f;
		m_iTime = 0.0f;
		m_playingIndex = 0;
		m_isPlaying = false;
		if (m_cameraControlledCine)
		{
			if (--m_cameraControlledCineCount < 0)
				m_cameraControlledCineCount = 0;
		}
		if (allowLoop && m_looping && m_assetData.IsPtrValid() && !bDeleting)
		{
			if (m_pEventManager)
				m_pEventManager->OnLoopBackToBeginning();
			PlayStreamedCinematic();
			return;
		}
		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->RemoveStreamedCinematic(this);
		for (int i = 0; i < m_dObject.Length(); ++i)
		{
			TStreamedCinematicObject& obj = m_dObject.At(i);
			for (int j = 0; j < obj.m_fxList.Length(); ++j)
			{
				IFXHandleManager::ReleaseHandle(obj.m_fxList.At(j).m_pFX, false);
			}
			if (!bDeleting || (obj.m_pCharacter && Mem_DataIsInGlobalHeap(obj.m_pCharacter)))
			{
				if (obj.m_renderDisabled)
				{
					obj.m_renderDisabled = true;
					if (obj.m_pObject)
						Object_SetVisible(obj.m_pObject, true);
				}
				if (obj.m_pCharacter)
					obj.m_pCharacter->m_bTickDisabledViaCinematics = false;
#ifdef _XBOX
				if (obj.m_endGhosted && obj.m_pObject && obj.m_pObject != TGO::GetPlayer())
					obj.m_pObject->Ghost();
#endif
				if (obj.m_pObject)
				{
					obj.m_pObject->SetPlayingCinematic(false);
					obj.m_pObject->Event_CineEnd();
					obj.m_pObject->Render_SetScale(obj.m_savedScale);
					if (obj.m_pAnimMesh)
						obj.m_pAnimMesh->CinematicMode_Stop();
				}
#ifndef _XBOX
				if (obj.m_endGhosted && obj.m_pObject && obj.m_pObject != TGO::GetPlayer())
					obj.m_pObject->Ghost();
#endif
			}
		}
		TGO::Cine_SetStreamTime(0.0f);
		if (m_pEventManager)
			m_pEventManager->Event_StopPlaying();
		for (int i = 0; i < m_ghostedNPCs.Length(); ++i)
		{
			IObject* pObj = TGO::GetObject(m_ghostedNPCs[i], false);
			if (pObj)
				pObj->UnGhost();
		}
		m_ghostedNPCs.Clear();
		OnStreamsStop();
		if (m_assetData.IsPtrValid() && m_assetData->ContainsCameraData())
			m_resetCameraOnEnd = true;
		if (m_cinematicOrder && !bDeleting)
			static_cast<ICinematicLoader*>(ICinematicLoader::GetSingleton())->LoadNext(m_cinematicOrder, true);
		if (!m_strCinematicStream.IsEmpty() && m_assetData.IsPtrValid() && ContainsCameraData())
			IStandard->base.pIF->pDynamicParams->godMode = m_WasGodModeOn;
		if (bDeleting)
			Event_CineEnd();
	}
}


































void IStreamedCinematicManager::Event_CineEnd() // FUNCTION: SHH 0x1076fd10 // FUNCTION: SHH360 0x826d11f8
{
	if ((m_assetData.IsPtrValid() && m_assetData->ContainsCameraData()) || m_resetCameraOnEnd)
	{
		m_resetCameraOnEnd = false;
		TGO::ResetCamera(0.0f);
		static_cast<ILetterBox*>(ILetterBox::GetSingleton())->Activate(false, 0.25f, 0.217f);
		TSoundAPI::GetSingleton()->StopDuck();
		TGO::Interface_MasterCamera()->SetCameraLocked(false);
	}
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SHVDOFHackFunction(0.0f, 0.0f, 0.0f, 0.0f, false, 0.0f, 6);
}





bool IStreamedCinematicManager::IsCinematicLoaded() const // FUNCTION: SHH 0x1076fe10 // FUNCTION: SHH360 0x826cfac0
{
	return m_isCinematicLoaded;
}



void IStreamedCinematicManager::GetPlayInfo(TStreamCinematicStatus& status) // FUNCTION: SHH 0x1076fe30 // FUNCTION: SHH360 0x826d5608
{
	status.dynamicLoading = false;
	status.dynamicLoad = m_cinematicOrder > 0;
	status.inMemory = IsCinematicLoaded();

	if (m_isPlaying)
	{
#ifdef _XBOX
		status.totalTime = m_assetData->Duration() * TTickTime::m_tickTime;
#else
		status.totalTime = m_assetData->Duration() * static_cast<double>(TTickTime::m_tickTime);
#endif
		status.nObject = m_assetData->ObjectCount();
		status.iSegment = m_iShotIndex;
		status.nTotalSegment = m_assetData.IsPtrValid() ? m_assetData->GetShotCount() : 0;
		status.nObjectsInSegment = 0;
		status.elapsed = m_iTime;
		if (m_iShotIndex >= 0)
		{
			for (int i = 0; i < m_assetData->ObjectCount(); ++i)
			{
				if (m_assetData->GetObjectAnim(i, m_iShotIndex).IsPtrValid())
					++status.nObjectsInSegment;
			}
			status.elapsedInSegment = status.elapsed - m_assetData->GetShotStartTime(status.iSegment) * TTickTime::m_tickTime;
		}
		else
			status.elapsedInSegment = 0.0f;

		for (int i = 0; i < m_dUnfoundObjects.Length(); ++i)
			status.dUnfoundObjects.Add(TIDString(m_dUnfoundObjects[i].m_name));
	}
}

int IStreamedCinematicManager::GetStreamedCinematicLength() // FUNCTION: SHH 0x107701b0 // FUNCTION: SHH360 0x826cfac8
{
	int length = 0;
	length += m_cine_ticks;
	return length;
}



void IStreamedCinematicManager::UpdateStreamCheck(float fElapsed) // FUNCTION: SHH 0x107701e0 // FUNCTION: SHH360 0x826d12f8
{
	if (m_fileSeek)
	{
		m_fTimeWaitedForStreamedCinematicToLoad += fElapsed;
		if (m_fTimeWaitedForStreamedCinematicToLoad < 1.0f)
			return;
		else
		{
			Log(TString("IDirector: Timout waiting for streamed cinematic to start, starting anyway."));
			OnStreamsBegin();
			return;
		}
	}
	if (m_cineMusic.ReadyToStart(fElapsed))
	{
		OnStreamsBegin();
	}
}













#ifdef _XBOX
int IStreamedCinematicManager::GetCineSize() const // FUNCTION: SHH360 0x826d2450
{
	return m_assetData->GetAnimSize();
}
#else
int IStreamedCinematicManager::GetCineSize() // FUNCTION: SHH 0x10770320 // The reconstructed body still differs from retail in the compiler comparison.
{
	if (m_cineSize == -1)
		m_cineSize = m_assetData->GetAnimSize();
	return m_cineSize;
}
#endif
void IStreamedCinematicManager::OnStreamsBegin() // FUNCTION: SHH 0x10770360 // FUNCTION: SHH360 0x826cfad0
{
	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Pause(false);
	m_bWaitingForStreams = false;
}


void IStreamedCinematicManager::OnStreamsStop() // FUNCTION: SHH 0x107703a0 // FUNCTION: SHH360 0x826d13a8
{
	m_cineMusic.Stop();
	TSoundAPI::GetSingleton()->StopDuck();
}









TCineMusic::TCineMusic() // FUNCTION: SHH 0x107703d0 // FUNCTION: SHH360 0x826cfb18
{
	m_MusicStarted = false;
	m_fTimeWaitedForMusic = 0.0f;
	m_fSavedVolumeMusic = 0.0f;
}






TCineMusic::~TCineMusic() // FUNCTION: SHH 0x10770410 // FUNCTION: SHH360 0x826cfb68
{}




void TCineMusic::Init(IStreamedCinematicManager* manager, const char* name, bool bAutoPlay) // FUNCTION: SHH 0x10770430 // FUNCTION: SHH360 0x826cfb70
{
	m_manager = manager;
	m_name = name;
	m_bAutoPlay = bAutoPlay;

	if (bAutoPlay && !mSound.Init())
	{
		mSound.Init(TString(name));
	}
}











void TCineMusic::Reset() // FUNCTION: SHH 0x107704d0 // FUNCTION: SHH360 0x826cfbf0
{
	m_fTimeWaitedForMusic = 0.0f;
}




void TCineMusic::Play() // FUNCTION: SHH 0x107704f0 // Verify the sound and audio-manager call boundaries. // FUNCTION: SHH360 0x826cfc00
{
	if (m_bAutoPlay && mSound.IsValid())
	{
		IAudioManager::GetSingleton()->SetTriggeringItem(IAudioManager::NONE);
		mSound.Play();
		m_MusicStarted = true;
	}

}



bool TCineMusic::ReadyToStart(float elapsed) // FUNCTION: SHH 0x10770540 // Verify the sound validity and playback referents. // FUNCTION: SHH360 0x826cfc70
{
	if (mSound.IsValid())
	{
		m_fTimeWaitedForMusic += elapsed;
		return mSound.IsPlaying();
	}

	return true;
}



void TCineMusic::Stop() // FUNCTION: SHH 0x10770590 // Verify the stream-skip flag and playback stop sequence. // FUNCTION: SHH360 0x826cfce0
{
	IAudioManager::GetSingleton()->SetTriggeringItem(IAudioManager::PLAYER);
	if (mSound.IsValid())
	{

		if (m_manager->m_skipStream)
			mSound.Stop();

		m_MusicStarted = false;
	}




}
void TCineMusic::StoreVolume() // FUNCTION: SHH 0x107705e0 // FUNCTION: SHH360 0x826cfd58
{
	m_fSavedVolumeMusic = IStandard->base.pIF->pDynamicParams->soundVolumeMusic;
	TSoundAPI::GetSingleton()->SetMasterVolume(0.0f);
	const float fVolume = MMax(IStandard->base.pIF->pDynamicParams->soundVolumeFX, m_fSavedVolumeMusic);
	IStandard->base.pIF->pDynamicParams->soundVolumeMusic = fVolume;
}



void TCineMusic::RestoreVolume() // FUNCTION: SHH 0x10770680 // Verify the dynamic music-volume member and master-volume call. // FUNCTION: SHH360 0x826cfde8
{

	TSoundAPI::GetSingleton()->SetMasterVolume(1.0f);
	IStandard->base.pIF->pDynamicParams->soundVolumeMusic = m_fSavedVolumeMusic;
}


// FUNCTION: SHH 0x10772bc0 ??1TFXRecord@@QAE@XZ // FUNCTION: SHH360 0x826cfa78
// FUNCTION: SHH 0x10774290 ??0TStreamedCinematicObject@@QAE@ABU0@@Z // FUNCTION: SHH360 0x826d60d8
// FUNCTION: SHH 0x107755b0 ??4TStreamedCinematicObject@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x826d6208

// FUNCTION: SHH 0x107737d0 ?Clear@?$TArray@PAUTGMMesh@@@@QAEXXZ // FUNCTION: SHH360 0x826d24f0
template void TArray<TGMMesh*>::Clear();
// FUNCTION: SHH 0x10773f80 ??0?$TArray@UTFileDependency@@@@QAE@XZ // FUNCTION: SHH360 0x826d04b8
template TArray<TFileDependency>::TArray();
// FUNCTION: SHH 0x10774000 ??1?$TArray@UTFileDependency@@@@UAE@XZ // FUNCTION: SHH360 0x826d49c8
template TArray<TFileDependency>::~TArray();
// FUNCTION: SHH 0x10774100 ?OnHeapSwitch@?$TArray@UTFileDependency@@@@UAEXXZ // FUNCTION: SHH360 0x826d0510
template void TArray<TFileDependency>::OnHeapSwitch();
// FUNCTION: SHH 0x10774140 ?OnHeapReset@?$TArray@UTFileDependency@@@@UAEXXZ // FUNCTION: SHH360 0x826d4a68
template void TArray<TFileDependency>::OnHeapReset();
// FUNCTION: SHH 0x10774ba0 ?At@?$TArray@PAUTGMMesh@@@@QAEAAPAUTGMMesh@@H@Z // FUNCTION: SHH360 0x826d07c0
template TGMMesh*& TArray<TGMMesh*>::At(int);
// FUNCTION: SHH 0x10775370 ?At@?$TArray@UTFileDependency@@@@QAEAAUTFileDependency@@H@Z
template TFileDependency& TArray<TFileDependency>::At(int);
// FUNCTION: SHH 0x10775460 ??$Destroy@PAUTFileDependency@@@opt@@YAXPAUTFileDependency@@0@Z
template void opt::Destroy<TFileDependency*>(TFileDependency*, TFileDependency*);
// FUNCTION: SHH 0x107767e0 ??0?$TArray@PAUTGMMesh@@@@QAE@XZ // FUNCTION: SHH360 0x826d0320
template TArray<TGMMesh*>::TArray();
// FUNCTION: SHH 0x10776860 ?OnHeapSwitch@?$TArray@PAUTGMMesh@@@@UAEXXZ // FUNCTION: SHH360 0x826d0378
template void TArray<TGMMesh*>::OnHeapSwitch();
// FUNCTION: SHH 0x107768a0 ?OnHeapReset@?$TArray@PAUTGMMesh@@@@UAEXXZ // FUNCTION: SHH360 0x826d2538
template void TArray<TGMMesh*>::OnHeapReset();
// FUNCTION: SHH 0x107769a0 ??1?$TArray@PAUTGMMesh@@@@UAE@XZ // FUNCTION: SHH360 0x826d2478
template TArray<TGMMesh*>::~TArray();
// FUNCTION: SHH 0x10774490 ??_E?$TArray@UTFileDependency@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826d4af8
// FUNCTION: SHH 0x10776960 ??_E?$TArray@PAUTGMMesh@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826d26f8

// FUNCTION: SHH 0x107731f0 ??0?$TArray@UTStreamedCinematicObject@@@@QAE@XZ // FUNCTION: SHH360 0x826d02a0
template TArray<TStreamedCinematicObject>::TArray();
// FUNCTION: SHH 0x10773270 ??1?$TArray@UTStreamedCinematicObject@@@@UAE@XZ // FUNCTION: SHH360 0x826d5a30
template TArray<TStreamedCinematicObject>::~TArray();
// FUNCTION: SHH 0x10773370 ?Clear@?$TArray@UTStreamedCinematicObject@@@@QAEXXZ // FUNCTION: SHH360 0x826d5ad0
template void TArray<TStreamedCinematicObject>::Clear();
// FUNCTION: SHH 0x10773400 ?OnHeapSwitch@?$TArray@UTStreamedCinematicObject@@@@UAEXXZ // FUNCTION: SHH360 0x826d02f8
template void TArray<TStreamedCinematicObject>::OnHeapSwitch();
// FUNCTION: SHH 0x10773440 ?OnHeapReset@?$TArray@UTStreamedCinematicObject@@@@UAEXXZ // FUNCTION: SHH360 0x826d5b58
template void TArray<TStreamedCinematicObject>::OnHeapReset();
// FUNCTION: SHH 0x10773510 ?Add@?$TArray@UTStreamedCinematicObject@@@@QAEHABUTStreamedCinematicObject@@@Z // FUNCTION: SHH360 0x826d7638
template int TArray<TStreamedCinematicObject>::Add(TStreamedCinematicObject const&);
// FUNCTION: SHH 0x10773760 ?Remove@?$TArray@UTStreamedCinematicObject@@@@QAE_NH@Z // FUNCTION: SHH360 0x826d64c8
template bool TArray<TStreamedCinematicObject>::Remove(int);
// FUNCTION: SHH 0x10773850 ??0?$TArray@UTFXRecord@@@@QAE@XZ // FUNCTION: SHH360 0x826d0398
template TArray<TFXRecord>::TArray();
// FUNCTION: SHH 0x107738d0 ??1?$TArray@UTFXRecord@@@@UAE@XZ // FUNCTION: SHH360 0x826d4308
template TArray<TFXRecord>::~TArray();
// FUNCTION: SHH 0x107739d0 ?OnHeapSwitch@?$TArray@UTFXRecord@@@@UAEXXZ // FUNCTION: SHH360 0x826d03f0
template void TArray<TFXRecord>::OnHeapSwitch();
// FUNCTION: SHH 0x10773a10 ?OnHeapReset@?$TArray@UTFXRecord@@@@UAEXXZ // FUNCTION: SHH360 0x826d43a8
template void TArray<TFXRecord>::OnHeapReset();
// FUNCTION: SHH 0x10773ae0 ?Add@?$TArray@UTFXRecord@@@@QAEHABUTFXRecord@@@Z // FUNCTION: SHH360 0x826d4fb8
template int TArray<TFXRecord>::Add(TFXRecord const&);
// FUNCTION: SHH 0x10773cd0 ??0?$TArray@UTTextureHintRecord@@@@QAE@XZ // FUNCTION: SHH360 0x826d0418
template TArray<TTextureHintRecord>::TArray();
// FUNCTION: SHH 0x10773d50 ??1?$TArray@UTTextureHintRecord@@@@UAE@XZ // FUNCTION: SHH360 0x826d25a0
template TArray<TTextureHintRecord>::~TArray();
// FUNCTION: SHH 0x10773e60 ?OnHeapSwitch@?$TArray@UTTextureHintRecord@@@@UAEXXZ // FUNCTION: SHH360 0x826d0470
template void TArray<TTextureHintRecord>::OnHeapSwitch();
// FUNCTION: SHH 0x10773ea0 ?OnHeapReset@?$TArray@UTTextureHintRecord@@@@UAEXXZ // FUNCTION: SHH360 0x826d2618
template void TArray<TTextureHintRecord>::OnHeapReset();
// FUNCTION: SHH 0x10774750 ?At@?$TArray@UTStreamedCinematicObject@@@@QAEAAUTStreamedCinematicObject@@H@Z // FUNCTION: SHH360 0x826d06b0
template TStreamedCinematicObject& TArray<TStreamedCinematicObject>::At(int);
// FUNCTION: SHH 0x10774840 ?At@?$TArray@UTStreamedCinematicObject@@@@QBEABUTStreamedCinematicObject@@H@Z // FUNCTION: SHH360 0x826d0738
template TStreamedCinematicObject const& TArray<TStreamedCinematicObject>::At(int)const ;
// FUNCTION: SHH 0x10774930 ?Erase@?$TArray@UTStreamedCinematicObject@@@@QAEXPAUTStreamedCinematicObject@@0@Z // FUNCTION: SHH360 0x826d62f0
template void TArray<TStreamedCinematicObject>::Erase(TStreamedCinematicObject*, TStreamedCinematicObject*);
// FUNCTION: SHH 0x10774a20 ?Expand@?$TArray@UTStreamedCinematicObject@@@@AAEXH@Z // FUNCTION: SHH360 0x826d7540
template void TArray<TStreamedCinematicObject>::Expand(int);
// FUNCTION: SHH 0x10774ac0 ?MoveToNewBuffer@?$TArray@UTStreamedCinematicObject@@@@AAEXXZ // FUNCTION: SHH360 0x826d72e0
template void TArray<TStreamedCinematicObject>::MoveToNewBuffer();
// FUNCTION: SHH 0x10774b40 ??$Destroy@PAUTStreamedCinematicObject@@@opt@@YAXPAUTStreamedCinematicObject@@0@Z // FUNCTION: SHH360 0x826d5870
template void opt::Destroy<TStreamedCinematicObject*>(TStreamedCinematicObject*, TStreamedCinematicObject*);
// FUNCTION: SHH 0x10774c90 ??0?$TArray@UTFXRecord@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x826d5c38
template TArray<TFXRecord>::TArray(TArray<TFXRecord> const&);
// FUNCTION: SHH 0x10774d60 ?At@?$TArray@UTFXRecord@@@@QAEAAUTFXRecord@@H@Z // FUNCTION: SHH360 0x826d0868
template TFXRecord& TArray<TFXRecord>::At(int);
// FUNCTION: SHH 0x10774e50 ?Expand@?$TArray@UTFXRecord@@@@AAEXH@Z // FUNCTION: SHH360 0x826d4bf0
template void TArray<TFXRecord>::Expand(int);
// FUNCTION: SHH 0x10774ef0 ?MoveToNewBuffer@?$TArray@UTFXRecord@@@@AAEXXZ // FUNCTION: SHH360 0x826d4568
template void TArray<TFXRecord>::MoveToNewBuffer();
// FUNCTION: SHH 0x10774f70 ??$Destroy@PAUTFXRecord@@@opt@@YAXPAUTFXRecord@@0@Z // FUNCTION: SHH360 0x826d27c8
template void opt::Destroy<TFXRecord*>(TFXRecord*, TFXRecord*);
// FUNCTION: SHH 0x10774fd0 ??0?$TArray@UTTextureHintRecord@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x826d58a0
template TArray<TTextureHintRecord>::TArray(TArray<TTextureHintRecord> const&);
// FUNCTION: SHH 0x107750a0 ?At@?$TArray@UTTextureHintRecord@@@@QAEAAUTTextureHintRecord@@H@Z // FUNCTION: SHH360 0x826d08f0
template TTextureHintRecord& TArray<TTextureHintRecord>::At(int);
// FUNCTION: SHH 0x10775190 ?At@?$TArray@UTShot@TAnimatedCinematicData@@@@QBEABUTShot@TAnimatedCinematicData@@H@Z // FUNCTION: SHH360 0x826d0980
// FUNCTION: SHH 0x10775280 ?At@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QBEABQAUTCinematicObject@TAnimatedCinematicData@@H@Z // FUNCTION: SHH360 0x826d0a08
// FUNCTION: SHH 0x107754c0 ?At@?$TArray@UTCinMeshRenderLink@@@@QBEABUTCinMeshRenderLink@@H@Z // FUNCTION: SHH360 0x826d0b08
template TCinMeshRenderLink const& TArray<TCinMeshRenderLink>::At(int)const ;
// FUNCTION: SHH 0x10775980 ?SetAllocLength@?$TArray@UTStreamedCinematicObject@@@@QAEXH@Z // FUNCTION: SHH360 0x826d7370
template void TArray<TStreamedCinematicObject>::SetAllocLength(int);
// FUNCTION: SHH 0x10775af0 ?Allocate@?$TArray@UTStreamedCinematicObject@@@@CAPAUTStreamedCinematicObject@@H@Z // FUNCTION: SHH360 0x826d0bb8
template TStreamedCinematicObject* TArray<TStreamedCinematicObject>::Allocate(int);
// FUNCTION: SHH 0x10775c00 ??4?$TArray@UTFXRecord@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x826d5ca8
template TArray<TFXRecord>& TArray<TFXRecord>::operator=(TArray<TFXRecord> const&);
// FUNCTION: SHH 0x10775ce0 ?Add@?$TArray@UTFXRecord@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x826d5910
template void TArray<TFXRecord>::Add(TArray<TFXRecord> const&);
// FUNCTION: SHH 0x10775d70 ?SetAllocLength@?$TArray@UTFXRecord@@@@QAEXH@Z // FUNCTION: SHH360 0x826d46f0
template void TArray<TFXRecord>::SetAllocLength(int);
// FUNCTION: SHH 0x10775ee0 ?Allocate@?$TArray@UTFXRecord@@@@CAPAUTFXRecord@@H@Z // FUNCTION: SHH360 0x826d0be0
template TFXRecord* TArray<TFXRecord>::Allocate(int);
// FUNCTION: SHH 0x10776000 ??4?$TArray@UTTextureHintRecord@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x826d5978
template TArray<TTextureHintRecord>& TArray<TTextureHintRecord>::operator=(TArray<TTextureHintRecord> const&);
// FUNCTION: SHH 0x107760e0 ?Add@?$TArray@UTTextureHintRecord@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x826d5140
template void TArray<TTextureHintRecord>::Add(TArray<TTextureHintRecord> const&);
// FUNCTION: SHH 0x10776260 ?Reset@?$TArray@UTFXRecord@@@@QAEXXZ // FUNCTION: SHH360 0x826d2958
template void TArray<TFXRecord>::Reset();
// FUNCTION: SHH 0x10776320 ?Erase@?$TArray@UTFXRecord@@@@QAEXPAUTFXRecord@@0@Z // FUNCTION: SHH360 0x826d29e8
template void TArray<TFXRecord>::Erase(TFXRecord*, TFXRecord*);
// FUNCTION: SHH 0x10776410 ??$Add@PBUTFXRecord@@@?$TArray@UTFXRecord@@@@QAEXPBUTFXRecord@@0@Z // FUNCTION: SHH360 0x826d51b0
template void TArray<TFXRecord>::Add<TFXRecord const*>(TFXRecord const*, TFXRecord const*);
// FUNCTION: SHH 0x10776450 ?Reset@?$TArray@UTTextureHintRecord@@@@QAEXXZ // FUNCTION: SHH360 0x826d16e8
template void TArray<TTextureHintRecord>::Reset();
// FUNCTION: SHH 0x10776520 ??$Add@PBUTTextureHintRecord@@@?$TArray@UTTextureHintRecord@@@@QAEXPBUTTextureHintRecord@@0@Z // FUNCTION: SHH360 0x826d4d18
template void TArray<TTextureHintRecord>::Add<TTextureHintRecord const*>(TTextureHintRecord const*, TTextureHintRecord const*);
// FUNCTION: SHH 0x10774250 ??_G?$TArray@UTStreamedCinematicObject@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826d5be8
// FUNCTION: SHH 0x10774410 ??_G?$TArray@UTFXRecord@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826d4488
// FUNCTION: SHH 0x10774450 ??_E?$TArray@UTTextureHintRecord@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826d2748

// FUNCTION: SHH 0x10772ab0 ?GetTypeInfo@IStreamedCinematicManager@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826d5f70
// FUNCTION: SHH 0x10772ae0 ?GetParentTypeInfo@IStreamedCinematicManager@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826d5fa8
// FUNCTION: SHH 0x10772b10 ?GetTypeName@IStreamedCinematicManager@@UAEPBDXZ // FUNCTION: SHH360 0x826d5f58
// FUNCTION: SHH 0x10772b30 ?IsEditorType@IStreamedCinematicManager@@UBE_NXZ // FUNCTION: SHH360 0x826d5f68
// FUNCTION: SHH 0x10776a90 ?CreateInstance@?$TScriptDefTemplate@UIStreamedCinematicManager@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826d00a8
// FUNCTION: SHH 0x10776c10 ?GetTypeInfo@?$TScriptDefTemplate@UIStreamedCinematicManager@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826d1458
// FUNCTION: SHH 0x10776c40 ?CreateDefaultInstance@?$TScriptDefTemplate@UIStreamedCinematicManager@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826d5fe0
// FUNCTION: SHH 0x10776de0 ??_E?$TScriptDefTemplate@UIStreamedCinematicManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826d0180
// FUNCTION: SHH 0x10772be0 ??1TUnfoundObject@IStreamedCinematicManager@@QAE@XZ // Needs the original member call site to emit the protected record instantiation. // FUNCTION: SHH360 0x826cfa88
// FUNCTION: SHH 0x10772d60 ??0?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAE@XZ // FUNCTION: SHH360 0x826d0220
// FUNCTION: SHH 0x10772de0 ??1?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@UAE@XZ // FUNCTION: SHH360 0x826d41d8
// FUNCTION: SHH 0x10772ee0 ?OnHeapSwitch@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@UAEXXZ // FUNCTION: SHH360 0x826d0278
// FUNCTION: SHH 0x10772f20 ?OnHeapReset@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@UAEXXZ // FUNCTION: SHH360 0x826d4278
// FUNCTION: SHH 0x10772ff0 ?Add@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAEHABUTUnfoundObject@IStreamedCinematicManager@@@Z // Needs the original member call site to emit the protected record instantiation. // FUNCTION: SHH360 0x826d4ec8
template int TArray<IStreamedCinematicManager::TUnfoundObject>::Add(const IStreamedCinematicManager::TUnfoundObject&);
// FUNCTION: SHH 0x10774210 ??_E?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826d4438
// FUNCTION: SHH 0x107744d0 ?At@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAEAAUTUnfoundObject@IStreamedCinematicManager@@H@Z // FUNCTION: SHH360 0x826d0608
// FUNCTION: SHH 0x107745c0 ?Expand@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@AAEXH@Z // Needs the original member call site to emit the protected record instantiation. // FUNCTION: SHH360 0x826d4b48
template void TArray<IStreamedCinematicManager::TUnfoundObject>::Expand(int);
// FUNCTION: SHH 0x10774660 ?MoveToNewBuffer@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@AAEXXZ // Needs the original member call site to emit the protected record instantiation. // FUNCTION: SHH360 0x826d44d8
template void TArray<IStreamedCinematicManager::TUnfoundObject>::MoveToNewBuffer();
// FUNCTION: SHH 0x107746e0 ??$Destroy@PAUTUnfoundObject@IStreamedCinematicManager@@@opt@@YAXPAUTUnfoundObject@IStreamedCinematicManager@@0@Z // FUNCTION: SHH360 0x826d2798
// FUNCTION: SHH 0x107756e0 ?SetAllocLength@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAEXH@Z // Needs the original member call site to emit the protected record instantiation. // FUNCTION: SHH360 0x826d45f8
template void TArray<IStreamedCinematicManager::TUnfoundObject>::SetAllocLength(int);
// FUNCTION: SHH 0x10775850 ?Allocate@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@CAPAUTUnfoundObject@IStreamedCinematicManager@@H@Z // VC8 requires the original member call site to emit this protected record allocator. // FUNCTION: SHH360 0x826d0b90
// FUNCTION: SHH 0x107758a0 ??$UninitializedCopy@PAUTUnfoundObject@IStreamedCinematicManager@@PAU12@@opt@@YAXPAUTUnfoundObject@IStreamedCinematicManager@@00@Z // Needs the original member call site to emit the protected record instantiation. // FUNCTION: SHH360 0x826d27f8
template void opt::UninitializedCopy<IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*>(IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*);
// FUNCTION: SHH 0x10776170 ?Erase@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAEXPAUTUnfoundObject@IStreamedCinematicManager@@0@Z // Needs the original member call site to emit the protected record instantiation. // FUNCTION: SHH360 0x826d2858
template void TArray<IStreamedCinematicManager::TUnfoundObject>::Erase(IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*);
// FUNCTION: SHH 0x10776560 ??$MoveOpt@PAUTUnfoundObject@IStreamedCinematicManager@@PAU12@@detail@opt@@YAXPAUTUnfoundObject@IStreamedCinematicManager@@00U?$IsPODTag@$0A@@01@@Z // Verify the record copy and destructor calls in the relocation loop. // FUNCTION: SHH360 0x826d1750
template void opt::detail::MoveOpt<IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*>(IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*, opt::detail::IsPODTag<false>);

























// FUNCTION: SHH 0x10772b40 ??_GIStreamedCinematicManager@@UAEPAXI@Z // FUNCTION: SHH360 0x826d75e8
// FUNCTION: SHH 0x10772c00 ??C?$TResource@UTAnimatedCinematicData@@@@QAEPAUTAnimatedCinematicData@@XZ // FUNCTION: SHH360 0x826cff88
// FUNCTION: SHH 0x10775b40 ??$UninitializedCopy@PAUTStreamedCinematicObject@@PAU1@@opt@@YAXPAUTStreamedCinematicObject@@00@Z // FUNCTION: SHH360 0x826d6528
// FUNCTION: SHH 0x10775f30 ??$UninitializedCopy@PAUTFXRecord@@PAU1@@opt@@YAXPAUTFXRecord@@00@Z // FUNCTION: SHH360 0x826d2828
// FUNCTION: SHH 0x10776640 ??$MoveOpt@PAUTStreamedCinematicObject@@PAU1@@detail@opt@@YAXPAUTStreamedCinematicObject@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x826d6410
// FUNCTION: SHH 0x10776700 ??$MoveOpt@PAUTFXRecord@@PAU1@@detail@opt@@YAXPAUTFXRecord@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x826d17b8

void TCineMusic::AdjustElapsed(float time, float& elapsed, float& m_audioTimeElapsedLastFrame) // FUNCTION: SHH 0x107706c0 // FUNCTION: SHH360 0x826cfe48
{
	if (!mSound.IsValid())
		return;
	float audioTime = 0.0f;
	if (mSound.IsPlaying())
		audioTime = mSound.GetElapsedTimeSincePlay();
	else if (m_MusicStarted)
		return;

	if (audioTime > 0.0f)
	{
		float delta = audioTime - time;
		if (delta < 0.0f)
			delta = 0.0f;
		elapsed += delta;
	}
	else
	{
		elapsed = 0.0f;
		Warning(WARNING_Programming, TErrorString("Streamed Cinematic music not loaded and cinematic is trying to play"));
	}

	if (elapsed < 0.0f)
	{
		Warning(WARNING_Programming, TErrorString("Streamed Cinematic adjusting by negative time"));
	}
}

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x826cf548 ??0TUnfoundObject@IStreamedCinematicManager@@QAA@HABUTString@@@Z
// FUNCTION: SHH360 0x826cf588 ??0TFXRecord@@QAA@PBDPAUTFXHandle@@@Z
// FUNCTION: SHH360 0x826cf5c8 ?ContainsCameraData@TAnimatedCinematicData@@QBA_NXZ
// FUNCTION: SHH360 0x826cf5e0 ?Duration@TAnimatedCinematicData@@QBAMXZ
// FUNCTION: SHH360 0x826cf5e8 ?SetCinematicRenderboundUpdateSkip@TGMAnimMesh@@QAAX_N@Z
// FUNCTION: SHH360 0x826cf640 ??1?$TScriptDefTemplate@UIStreamedCinematicManager@@@@UAA@XZ
// FUNCTION: SHH360 0x826cf6b0 ??_GTCinEventManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x826cff80 ??0?$TResource@UTAnimatedCinematicData@@@@QAA@PAUTResource_Base@@@Z
// FUNCTION: SHH360 0x826d0058 ?GetResourceBase@?$TResource@UTAnimatedCinematicData@@@@QAAPAUTResource_Base@@XZ
// FUNCTION: SHH360 0x826d0060 ??0?$TScriptDefTemplate@UIStreamedCinematicManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x826d0210 ??4?$IInstancePtr@UIStreamGroup@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x826d0298 ?Length@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QBAHXZ
// FUNCTION: SHH360 0x826d0318 ?Length@?$TArray@UTStreamedCinematicObject@@@@QBAHXZ
// FUNCTION: SHH360 0x826d0410 ?Length@?$TArray@UTFXRecord@@@@QBAHXZ
// FUNCTION: SHH360 0x826d0490 ?Length@?$TArray@UTShot@TAnimatedCinematicData@@@@QBAHXZ
// FUNCTION: SHH360 0x826d0498 ?Length@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QBAHXZ
// FUNCTION: SHH360 0x826d0530 ??0TUnfoundObject@IStreamedCinematicManager@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x826d0570 ??0TFXRecord@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x826d05b8 ?IsPtrType@?$type_utils@UTUnfoundObject@IStreamedCinematicManager@@@@SA_NXZ
// FUNCTION: SHH360 0x826d05c0 ?IsInGlobalHeap@?$type_utils@UTUnfoundObject@IStreamedCinematicManager@@@@SA_NABUTUnfoundObject@IStreamedCinematicManager@@@Z
// FUNCTION: SHH360 0x826d05c8 ?IsPtrType@?$type_utils@UTStreamedCinematicObject@@@@SA_NXZ
// FUNCTION: SHH360 0x826d05d0 ?IsInGlobalHeap@?$type_utils@UTStreamedCinematicObject@@@@SA_NABUTStreamedCinematicObject@@@Z
// FUNCTION: SHH360 0x826d05d8 ?IsPtrType@?$type_utils@UTFXRecord@@@@SA_NXZ
// FUNCTION: SHH360 0x826d05e0 ?IsInGlobalHeap@?$type_utils@UTFXRecord@@@@SA_NABUTFXRecord@@@Z
// FUNCTION: SHH360 0x826d05e8 ?Begin@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAAPAUTUnfoundObject@IStreamedCinematicManager@@XZ
// FUNCTION: SHH360 0x826d05f0 ?End@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAAPAUTUnfoundObject@IStreamedCinematicManager@@XZ
// FUNCTION: SHH360 0x826d0690 ?Begin@?$TArray@UTStreamedCinematicObject@@@@QAAPAUTStreamedCinematicObject@@XZ
// FUNCTION: SHH360 0x826d0698 ?End@?$TArray@UTStreamedCinematicObject@@@@QAAPAUTStreamedCinematicObject@@XZ
// FUNCTION: SHH360 0x826d0848 ?Begin@?$TArray@UTFXRecord@@@@QAAPAUTFXRecord@@XZ
// FUNCTION: SHH360 0x826d0850 ?End@?$TArray@UTFXRecord@@@@QAAPAUTFXRecord@@XZ
// FUNCTION: SHH360 0x826d0a90 ??$PreCache@UTAnimatedCinematicData@@@TResourceManager@@QAAXAAU?$TResource@UTAnimatedCinematicData@@@@ABUTIDString@@II@Z
// FUNCTION: SHH360 0x826d0ad0 ??$GetResource@UTAnimatedCinematicData@@@TResourceManager@@QAAXAAU?$TResource@UTAnimatedCinematicData@@@@ABUTIDString@@I@Z
// FUNCTION: SHH360 0x826d0c08 ??_GTUnfoundObject@IStreamedCinematicManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x826d0c60 ??_GTFXRecord@@QAAPAXI@Z
// FUNCTION: SHH360 0x826d0cb0 ?Begin@?$TArray@UTFXRecord@@@@QBAPBUTFXRecord@@XZ
// FUNCTION: SHH360 0x826d0cb8 ?End@?$TArray@UTFXRecord@@@@QBAPBUTFXRecord@@XZ
// FUNCTION: SHH360 0x826d0cd0 ?Begin@?$TArray@UTTextureHintRecord@@@@QBAPBUTTextureHintRecord@@XZ
// FUNCTION: SHH360 0x826d0cd8 ?End@?$TArray@UTTextureHintRecord@@@@QBAPBUTTextureHintRecord@@XZ
// FUNCTION: SHH360 0x826d0cf8 ??4TUnfoundObject@IStreamedCinematicManager@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x826d0d38 ??4TFXRecord@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x826d0d80 ??$placement_new@UTUnfoundObject@IStreamedCinematicManager@@U12@@@YAPAUTUnfoundObject@IStreamedCinematicManager@@PAXABU01@@Z
// FUNCTION: SHH360 0x826d0de0 ??$placement_new@UTFXRecord@@U1@@@YAPAUTFXRecord@@PAXABU0@@Z
// FUNCTION: SHH360 0x826d0e38 ?ObjectCount@TAnimatedCinematicData@@QBAHXZ
// FUNCTION: SHH360 0x826d0e40 ?GetShotCount@TAnimatedCinematicData@@QBAHXZ
// FUNCTION: SHH360 0x826d0e48 ?ValidCameraShot@TAnimatedCinematicData@@QBA_NH@Z
// FUNCTION: SHH360 0x826d1490 ??A?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAAAAUTUnfoundObject@IStreamedCinematicManager@@H@Z
// FUNCTION: SHH360 0x826d1498 ??A?$TArray@UTStreamedCinematicObject@@@@QAAAAUTStreamedCinematicObject@@H@Z
// FUNCTION: SHH360 0x826d14a0 ??A?$TArray@UTStreamedCinematicObject@@@@QBAABUTStreamedCinematicObject@@H@Z
// FUNCTION: SHH360 0x826d14b0 ??A?$TArray@UTFXRecord@@@@QAAAAUTFXRecord@@H@Z
// FUNCTION: SHH360 0x826d14c0 ??A?$TArray@UTShot@TAnimatedCinematicData@@@@QBAABUTShot@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH360 0x826d14c8 ??A?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QBAABQAUTCinematicObject@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH360 0x826d14d0 ??$PreCache@UTAnimatedCinematicData@@@TResourceManager@@QAAXAAU?$TResource@UTAnimatedCinematicData@@@@ABUTFileName@@II@Z
// FUNCTION: SHH360 0x826d1530 ??$GetResource@UTAnimatedCinematicData@@@TResourceManager@@QAAXAAU?$TResource@UTAnimatedCinematicData@@@@ABUTFileName@@I@Z
// FUNCTION: SHH360 0x826d1590 ??A?$TArray@UTCinMeshRenderLink@@@@QBAABUTCinMeshRenderLink@@H@Z
// FUNCTION: SHH360 0x826d1598 ??$DestroyOpt@PAUTUnfoundObject@IStreamedCinematicManager@@@detail@opt@@YAXPAUTUnfoundObject@IStreamedCinematicManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x826d15e8 ??$DestroyOpt@PAUTFXRecord@@@detail@opt@@YAXPAUTFXRecord@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x826d1638 ??$UninitializedCopyOpt@PAUTUnfoundObject@IStreamedCinematicManager@@PAU12@@detail@opt@@YAXPAUTUnfoundObject@IStreamedCinematicManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x826d1690 ??$UninitializedCopyOpt@PAUTFXRecord@@PAU1@@detail@opt@@YAXPAUTFXRecord@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x826d1818 ?ObjectName@TAnimatedCinematicData@@QBAPBDH@Z
// FUNCTION: SHH360 0x826d1848 ?GetShotStartTime@TAnimatedCinematicData@@QBAMH@Z
// FUNCTION: SHH360 0x826d1870 ?GetShotEndTime@TAnimatedCinematicData@@QBAMH@Z
// FUNCTION: SHH360 0x826d1898 ?ValidObjectShot@TAnimatedCinematicData@@QBA_NHH@Z
// FUNCTION: SHH360 0x826d1908 ?GetCameraAnim@TAnimatedCinematicData@@QBAAAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@H@Z
// FUNCTION: SHH360 0x826d1918 ?GetObjectAnim@TAnimatedCinematicData@@QBAAAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@HH@Z
// FUNCTION: SHH360 0x826d2928 ??$Move@PAUTUnfoundObject@IStreamedCinematicManager@@PAU12@@opt@@YAXPAUTUnfoundObject@IStreamedCinematicManager@@00@Z
// FUNCTION: SHH360 0x826d2ab8 ??$Move@PAUTFXRecord@@PAU1@@opt@@YAXPAUTFXRecord@@00@Z
// FUNCTION: SHH360 0x826d47e8 ?Reserve@?$TArray@UTFXRecord@@@@QAAXH@Z
// FUNCTION: SHH360 0x826d4c98 ??_GTStreamedCinematicObject@@QAAPAXI@Z
// FUNCTION: SHH360 0x826d4d00 ?Reserve@?$TArray@UTTextureHintRecord@@@@QAAXH@Z
// FUNCTION: SHH360 0x826d50a0 ??$DestroyOpt@PAUTStreamedCinematicObject@@@detail@opt@@YAXPAUTStreamedCinematicObject@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x826d62d8 ??$placement_new@UTStreamedCinematicObject@@U1@@@YAPAUTStreamedCinematicObject@@PAXABU0@@Z
// FUNCTION: SHH360 0x826d63c0 ??$UninitializedCopyOpt@PAUTStreamedCinematicObject@@PAU1@@detail@opt@@YAXPAUTStreamedCinematicObject@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x826d6578 ??$Move@PAUTStreamedCinematicObject@@PAU1@@opt@@YAXPAUTStreamedCinematicObject@@00@Z

// FUNCTION: SHH360 0x83193120 static ??__E?s_dCurrentlyPlaying@IStreamedCinematicManager@@2U?$TArray@PAUIStreamedCinematicManager@@@@A@@YAXXZ
// FUNCTION: SHH360 0x83193190 static ??__E?s_dpMeshesToDelete@IStreamedCinematicManager@@0U?$TArray@PAUTGMMesh@@@@A@@YAXXZ
// FUNCTION: SHH360 0x83193200 static ??__E__s_IStreamedCinematicManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df4b0 static ??__F__s_IStreamedCinematicManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df4c0 static ??__F?s_dCurrentlyPlaying@IStreamedCinematicManager@@2U?$TArray@PAUIStreamedCinematicManager@@@@A@@YAXXZ
// FUNCTION: SHH360 0x832df4d0 static ??__F?s_dpMeshesToDelete@IStreamedCinematicManager@@0U?$TArray@PAUTGMMesh@@@@A@@YAXXZ
// FUNCTION: SHH360 0x826d01d0 ?GetPtr@?$TResource@UTAnimatedCinematicData@@@@QBAPBUTAnimatedCinematicData@@XZ
// FUNCTION: SHH360 0x826d13d8 ??C?$TResource@UTAnimatedCinematicData@@@@QBAPBUTAnimatedCinematicData@@XZ
// FUNCTION: SHH360 0x826cf448 static ValidateName
