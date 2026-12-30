#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"
#include "IObject.h"
#include "GO.h"
#include "gameexec.h"
#include "Manager_Object.h"
#include "Manager_Time.h"
#include "TGCoreInterface.h"
#include "GameConsoleDebugDisplays.h"
#include "GObjects/ICameraControl.h"
#include "GObjects/ILetterBox.h"
#include "GObjects/InstanceManager.h"
#include "../../Slayer/Standard/StdRandom.h"
#include "../../Slayer/Standard/StdTimer.h"
#include "../../Slayer/Standard/StdMemory.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdMapSequencer.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"
#include "GObjects/GPhysicsData.h"
#include "GObjects/ICutscene.h"
#include "GameUI.h"
#include "GameMapManager.h"
#include "GObjects/CommandManager.h"
#include "../../Slayer/Engine/eShellManager/gamemanager.h"
#include "GObjects/IStreamedCinematicManager.h"
#include "GObjects/ICharacter.h"
#include "TFontManager.h"
#include "GOPhysics.h"
float TGO::s_streamCinematicTime = 0.0f;
bool TGO::s_hudEnabled = true;
int TGO::s_userCineIsRunningLock = 0;
int TGO::s_nRunningDirectorCount = 0;
TGO_Editor* TGO::s_pEditor = 0;

static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}

namespace
{
	enum { MultiplayerClient = 1, MultiplayerServer = 2 };
}

bool Editor_GetMapName(TString& name);
#include "GObjects/GOTypes.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndClothMeshInterface.h"
#include "../../Slayer/Engine/eShellManager/input/input.h"
#include "../../Slayer/Standard/StdTextReader.h"
#include "../../SrcOptionalLibs/TSaxParser/TSaxParser.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"

#include "../../Slayer/Standard/StdMatrixList.h"
#include "../../Slayer/Engine/eGraphics/particles/FXParticleTemplate.h"
#include "../../Slayer/Engine/eGraphics/particles/FXParticleInstance.h"
#include "../../Slayer/Engine/eGraphics/particles/FXModulatorManager.h"
#include "../../Slayer/Engine/eGraphics/particles/FXTemplate.h"
#include "../../Slayer/Engine/eGraphics/particles/FXMeshTemplate.h"
#include "../../Slayer/Engine/eGraphics/particles/FXStripTemplate.h"
#include "../../Slayer/Engine/eGraphics/particles/FXGroupTemplate.h"
#include "../../Slayer/Engine/eGraphics/particles/FXInstanceManager.h"
#include "GObjects/GAttackCollision.h"
#include "GObjects/ILevelProperties.h"
#include "AIMgr.h"
#include "AIStimulusMgr.h"
#include "AIDatabase.h"
#ifdef GetObject
#undef GetObject
#endif

static bool s_bGOInitialized = false;
static int s_nSpawnCount1 = 0;
static int s_nSpawnCount2 = 0;

#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include <stdio.h>
enum { MAX_SPAWN_RECURSE = 32 };
static IObject* s_SpawnStack[MAX_SPAWN_RECURSE];
static int s_nSpawnStack = 0;

#include "../GHavokPhysics/HavokCollisionTests.h"

























TArray<IObject*> TGO::s_dDummyList;




bool TGO::s_bPlayerOnly = false;

TParticlePool<TFXParticleBasic> TGO::s_MasterParticleList;
TFontManager* TGO::m_spFontManager = 0;
TArray<SaveState> TGO::s_saveStates;






static void PushSpawnStack(IObject* pObject) // FUNCTION: SHH 0x10212d50 static PushSpawnStack
{
	ASSERTMSG(s_nSpawnStack < MAX_SPAWN_RECURSE, "You appear to have an infinite spawn recursion!");
	s_SpawnStack[s_nSpawnStack++] = pObject;
}
static void PopSpawnStack() // FUNCTION: SHH 0x10212e10 static PopSpawnStack // FUNCTION: SHH360 0x82315780 static PopSpawnStack // Xbox symbol L_PopSpawn.
{
	ASSERT(s_nSpawnStack);
	s_nSpawnStack--;
}





void TGO::Init() // FUNCTION: SHH 0x10211190 // FUNCTION: SHH360 0x8231b0d8
{
	s_pEditor = 0;
	s_bGOInitialized = true;
	s_dDummyList.Clear();
	Mem_PushCategory("Particle pool", MEMORYGROUP_PROGRAMMING);
	TFXParticleBasic::s_nFixedParticleCount = 1000;
	s_MasterParticleList.Init(1000);
	TFXParticleBasic::s_pFixedParticlePool = s_MasterParticleList.GetMasterList();
	InitializeParticles(4096);
	TFXModulatorManager::Init();
	TFXTemplate::Setup();
	TFXParticleTemplate::Setup();
	TFXMeshTemplate::Setup();
	TFXStripTemplate::Setup();
	TFXGroupTemplate::Setup();
	TFXModulatorManager::Setup();
	TMatrix4List::InitPool(64);



	TFXEffectsInstanceManager::Init();
	TFXEffectsInstanceManager::InitParticleInstancePool(400);
	TFXEffectsInstanceManager::InitMeshInstancePool(100);
	Mem_PopCategory("Particle pool");
	RecomputeSceneAmbient();
	if (RunningEditor())
		CreateFontManager();
}

















void TGO::CreateFontManager() // FUNCTION: SHH 0x10211290 // FUNCTION: SHH360 0x823157d8
{
	if (!m_spFontManager)
		m_spFontManager = new TFontManager;
}




void TGO::Term() // FUNCTION: SHH 0x10211310 // STUB: SHH360 0x8231b218
{
	s_bGOInitialized = false;
	s_dDummyList.Reset();
	s_nSpawnCount2 = 0;
	s_nSpawnCount1 = 0;
	s_MasterParticleList.Clear();
	TMatrix4List::s_FixedMatrix4PoolMgr.Clear();
	TMatrix4List::s_pFixedMatrix4Pool = 0;
	TMatrix4List::s_nFixedMatrix4Count = 0;
	TMatrix4List::s_nPeakUsed = 0;
	TMatrix4List::s_nActive = 0;
	TFXModulatorManager::Deinit();
	TFXEffectsInstanceManager::Deinit();
	ShutdownParticles();
	delete m_spFontManager;
	s_hudEnabled = true;
	s_userCineIsRunningLock = 0;
	s_nRunningDirectorCount = 0;
	s_bPlayerOnly = false;
	s_pEditor = 0;
}









TGameMapManager* TGO::Interface_GameMapManager() // FUNCTION: SHH 0x10211400 // FUNCTION: SHH360 0x823158a0
{
	return gGame->m_pManager_Map;
}



ICameraControlManager* TGO::Interface_MasterCamera() // FUNCTION: SHH 0x10211410 // FUNCTION: SHH360 0x82319c88
{
	ASSERT( TGO::GetCamera()->IsTypeOf( GETID( ICameraControlManager ) ) );
	return static_cast<ICameraControlManager*>(GetCamera());
}



TDialogueEngine* TGO::Interface_DialogueEngine() // FUNCTION: SHH 0x10211490 // FUNCTION: SHH360 0x823158b0
{
	return gGame ? gGame->m_pDialogueEngine : 0;
}




const char* TGO::Interface_GetGameName() // FUNCTION: SHH 0x102114c0 // FUNCTION: SHH360 0x823158d0
{
	if (gGame && IStandard->base.pIF->pStaticParams)
		return TGCoreInterface::GetGCoreInterface()->GetGameName();
	else
		return "";
}



const char* TGO::Interface_GetVersionNumber() // FUNCTION: SHH 0x10211510 // FUNCTION: SHH360 0x82315920
{
	if (gGame && IStandard->base.pIF->pStaticParams)
		return TGCoreInterface::GetGCoreInterface()->GetVersionNumber();
	else
		return "";
}



const char* TGO::Interface_GetLevelName() // FUNCTION: SHH 0x10211560 // FUNCTION: SHH360 0x82315970
{
	if (gGame && IStandard->base.pIF->pStaticParams)
		return *IStandard->base.pIF->pStaticParams->levelName;
	else
		return "";

}
TMapSequencer* TGO::Interface_GetMapSequencer() // FUNCTION: SHH 0x102115a0 // FUNCTION: SHH360 0x823159b0
{
	return IEngine()->pMapSequencer;
}
unsigned int TGO::GetSceneVersion() // FUNCTION: SHH 0x102115c0 // FUNCTION: SHH360 0x823159c8
{
	return gGame ? gGame->m_sceneVersion : 0;
}
float TGO::QueryTargetLOD() // FUNCTION: SHH 0x102115f0 // FUNCTION: SHH360 0x823159e8
{
	return gGame ? gGame->m_targetLOD : 1.0f;
}





void TGO::UIMessage(const char* message, bool warning, float messageAdjustTime, const TRGBA& color, bool treatAsGameplay) // FUNCTION: SHH 0x10211630 // FUNCTION: SHH360 0x82315a10
{
	if (!gGame || !gGame->m_pUI)
		return;

	if (warning && color == TRGBA(1.0f, 1.0f, 0.0f, 0.0f))
		gGame->m_pUI->Message_Warning(message);
	else
#ifdef _XBOX
		gGame->m_pUI->Message_Timed(message, messageAdjustTime + 2.0f, color, treatAsGameplay);
#else
		gGame->m_pUI->Message_Timed(message, messageAdjustTime + 2.0, color, treatAsGameplay);
#endif
}

void TGO::UIMessage(const TString& message, bool warning, float messageAdjustTime, const TRGBA& color, bool treatAsGameplay) // FUNCTION: SHH 0x102116f0 // FUNCTION: SHH360 0x82315ad8
{
	UIMessage(*message, warning, messageAdjustTime, color, treatAsGameplay);
}




void TGO::UIAddReaction(const TReactionDesc& desc) // FUNCTION: SHH 0x10211720 // FUNCTION: SHH360 0x82315ae0
{
	gGame->m_pUI->AddReaction(desc);
}



TReactionDescDetailed& TGO::GetDetailedReaction() // FUNCTION: SHH 0x10211740 // FUNCTION: SHH360 0x82315af8
{
	return gGame->m_pUI->GetDetailedReaction();
}




void TGO::UIGameInfo(const TString& text, bool add) // FUNCTION: SHH 0x10211750 // FUNCTION: SHH360 0x8231c050
{
	if (add)
		gGame->m_dDisplayGameInfo.Add(const_cast<TString*>(&text));
	else
		gGame->m_dDisplayGameInfo.RemoveItem(const_cast<TString*>(&text));
}



scripting::TSequence* TGO::EnvironmentalAttack(IObject* pTarget, IObject* pAttacker, const TVector& attackPoint, int damageType, float damageOverride, bool haltTargetVelocity) // FUNCTION: SHH 0x102117b0 // FUNCTION: SHH360 0x8231c0a8
{
	ICharacter* pChar = rtti_cast<ICharacter>(pTarget);
	if (!pChar)
		return 0;
	if (pChar->m_health.isDead)
		return 0;

	TAttackCollision data;
	data.m_pAttacker = pAttacker;
	data.m_pDefender = pChar;
	data.m_pAttackSequence = 0;
	if (damageOverride > 0.0f)
		data.m_damageOverride = damageOverride;
	data.m_pSpecialReactionTable = ILevelProperties::GetGlobalInstance()->m_pReactionTable;
	data.m_attackerWorldPoint = attackPoint;
	data.m_damageType = damageType;
	data.m_haltTargetVelocity = haltTargetVelocity;
	data.m_attackerWorldVelocity.Zero();
	data.m_boneData.m_pAttackerCapsule = 0;
	data.m_boneData.m_pDefenderCapsule = 0;

	scripting::TSequence* pSequence = 0;
	pChar->Reaction_Call(0, data, &pSequence);
	return pSequence;
}

scripting::TSequence* TGO::EnvironmentalAttack(IObject* pTarget, IObject* attacker, const char* attackName, const TVector& attackPoint, int damageType, float damageOverride, bool haltTargetVelocity, TAttackCollision* pData) // FUNCTION: SHH 0x10211960 // FUNCTION: SHH360 0x8231bb70
{
	ICharacter* pChar = rtti_cast<ICharacter>(pTarget);
	if (!pChar)
		return 0;

	TAttackCollision data;
	data.m_pAttacker = attacker;
	data.m_pDefender = pChar;
	data.m_forceReactionName = attackName;
	data.m_pAttackSequence = 0;
	if (damageOverride > 0.0f)
		data.m_damageOverride = damageOverride;
	data.m_pSpecialReactionTable = ILevelProperties::GetGlobalInstance()->m_pReactionTable;
	data.m_pUseGrappleTable = 0;
	data.m_attackerWorldPoint = attackPoint;
	data.m_attackerWorldVelocity.Zero();
	if (pData)
		data.m_boneData.Set(pData->m_boneData.m_pAttackerCapsule, pData->m_boneData.m_pDefenderCapsule);
	data.m_damageType = damageType;
	data.m_haltTargetVelocity = haltTargetVelocity;
	pChar->m_unconvertedMomentumAttackerMatrix = m4Identity;
	pChar->m_unconvertedMomentumAttackerMatrix.rl = attackPoint;

	scripting::TSequence* pSequence = 0;
	pChar->Reaction_Call(0, data, &pSequence);
	return pSequence;
}























void TGO::ScaleTime(float timeScale, int rampUpTicks, int holdTicks, int rampDownTicks) // FUNCTION: SHH 0x10211b70 // FUNCTION: SHH360 0x82315b10
{
	ASSERTMSG(timeScale >= 0 && timeScale <= 1000.0f, TErrorString("timeScale has scale %f which must be between 0 and 1000.", timeScale));
	gGame->m_pManagerTime->ScaleTime(timeScale, rampUpTicks, holdTicks, rampDownTicks);
}



void TGO::TimeScaleReset() // FUNCTION: SHH 0x10211c50 // FUNCTION: SHH360 0x82315bc8
{
	gGame->m_pManagerTime->ResetTimeScale();
}



void TGO::TimeScalePush(int nInterpTicks, float scaleTimeSpeed) // FUNCTION: SHH 0x10211c70 // FUNCTION: SHH360 0x8231c1e8
{
	ASSERTMSG(scaleTimeSpeed >= 0 && scaleTimeSpeed <= 1000.0f, TErrorString("TimeScalePush has scale %f which must be between 0 and 1000.", scaleTimeSpeed));
	gGame->m_pManagerTime->TimeScalePush(nInterpTicks, scaleTimeSpeed);
}



void TGO::TimeScalePop(int nInterpTicks) // FUNCTION: SHH 0x10211d50 // FUNCTION: SHH360 0x8231bd08
{
	gGame->m_pManagerTime->TimeScalePop(nInterpTicks);
}



void TGO::TimeScaleSetOneTick(float fScale) // FUNCTION: SHH 0x10211d70 // FUNCTION: SHH360 0x82315bd8
{
	gGame->m_pManagerTime->TimeScaleSetOneTick(fScale);
}


float TGO::TimeScaleGet() // FUNCTION: SHH 0x10211da0 // FUNCTION: SHH360 0x82315bf8
{
	if (gGame && gGame->m_pManagerTime)
		return gGame->m_pManagerTime->QueryApplyTimescale();
	return 1.0f;
}


float TGO::TimeGetTotalElapsed() // FUNCTION: SHH 0x10211de0 // FUNCTION: SHH360 0x82315c28
{
	if (gGame && gGame->m_pManagerTime)
		return gGame->m_pManagerTime->totalElapsedGameTime;
	return 1.0f;
}


float TGO::TimeGetTotalElapsedWithPause() // FUNCTION: SHH 0x10211e10 // FUNCTION: SHH360 0x82315c60
{
	if (gGame && gGame->m_pManagerTime)
		return gGame->m_pManagerTime->totalElapsedGameTimeWithPause;
	return 1.0f;
}






bool TGO::InShellMode() // FUNCTION: SHH 0x10211e40 // FUNCTION: SHH360 0x82315c98
{
	if (IEngine()->pMapSequencer)
		return IEngine()->pMapSequencer->InShellMode();
	return true;
}


bool TGO::Map_IsValid() // FUNCTION: SHH 0x10211e80 // STUB: SHH360 0x82315cc0
{
	if (RunningEditor())
	{
		TString name;
		return Editor_GetMapName(name);
	}


	return gGame->m_pManager_Map->Query_IsValid();
}


bool TGO::Map_QueryName(TString& dst) // FUNCTION: SHH 0x10211f00 // STUB: SHH360 0x82315cd8
{
	if (RunningEditor())
		return Editor_GetMapName(dst);




	return gGame->m_pManager_Map->Query_Name(dst);
}

bool TGO::Map_Set(const TParamsMapSet& params) // FUNCTION: SHH 0x10211f60 // FUNCTION: SHH360 0x82315d18
{
	((TCommandManager*)TCommandManager::GetSingleton())->StopAllRumble();
	if (params.mapCompleted)
	{
		gGame->Map_Completed();
	}
	bool ignoreSequencer = false;
	if (params.pNewName && StrLen(params.pNewName))
	{
		ignoreSequencer = true;
	}
	return gGame->m_pManager_Map->Queue_MapChange(
		params.nextInSequence ? "" : params.pNewName,
		true, true, "", ignoreSequencer);
}






TArray<TString>& TGO::GetCurrentLaunchParameterList() // FUNCTION: SHH 0x10212060 // FUNCTION: SHH360 0x82315de0
{
	return IEngine()->Game()->GetCurrentParameterList();
}




void TGO::WakeObject(IObject* pObject) // FUNCTION: SHH 0x10212080 // FUNCTION: SHH360 0x82315df0
{
	if (pObject->m_sleepData.Asleep())
	{
		pObject->m_sleepData.asleep = false;
		if (gGame && gGame->m_pManagerObject) gGame->m_pManagerObject->AddToDirtySectorList(pObject);
	}
}




bool TGO::PlayerDeathReload(const char* message) // FUNCTION: SHH 0x102120e0 // FUNCTION: SHH360 0x82315e30
{
	TString curName;
	if (gGame->m_pManager_Map->Query_Name(curName))
	{
		gGame->m_pManager_Map->m_sameMap = true;
		if (!gGame->m_pManager_Map->Queue_MapChange(curName, false, false, message, true))
		{
			return false;
		}
		return true;
	}
	else
	{
		return false;
	}
}




bool TGO::RunningEngine() // FUNCTION: SHH 0x10212210 // FUNCTION: SHH360 0x82315ef0
{
	return !IEngine()->bSlayEd;
}


bool TGO::RunningEditor() // FUNCTION: SHH 0x10212240 // FUNCTION: SHH360 0x82315f10
{
	return IEngine()->bSlayEd;
}

bool TGO::GameShuttingDown() // FUNCTION: SHH 0x10212260 // Awaiting byte verification through the compile junction. // FUNCTION: SHH360 0x82315f28
{
	if (IEngine()->bSlayEd)
		return false;
	return !gGame->m_pManagerObject || gGame->m_pManagerObject->m_shuttingDown;
}

bool TGO::IsMapUnloading() // FUNCTION: SHH 0x102122c0 // Awaiting byte verification through the compile junction. // FUNCTION: SHH360 0x82315f80
{
	if (IEngine()->bSlayEd)
		return false;
	return !gGame->m_pManagerObject || gGame->m_pManagerObject->m_isMapUnloading;
}








void TGO::RandSeed(unsigned int seed) // FUNCTION: SHH 0x10212320 // FUNCTION: SHH360 0x82315fd8
{
	TRandom::Seed(seed);
}



float TGO::Rand(float max) // FUNCTION: SHH 0x10212340 // FUNCTION: SHH360 0x82315fe0
{
	return TRandom::Rand(max);
}


float TGO::RandUnit() // FUNCTION: SHH 0x10212360 // FUNCTION: SHH360 0x82315fe8
{
	return TRandom::RandUnit();
}


int TGO::RandInt(int max) // FUNCTION: SHH 0x10212370 // FUNCTION: SHH360 0x82315ff0
{
	return TRandom::RandInt(max);
}



float TGO::RandInRange(float min, float max) // FUNCTION: SHH 0x10212390 // FUNCTION: SHH360 0x82315ff8
{
	return TRandom::RandInRange(min, max);
}



float TGO::RandPlusMinus(float baseline, float percent) // FUNCTION: SHH 0x102123b0 // FUNCTION: SHH360 0x82316000
{
	return TRandom::RandPlusMinus(baseline, percent);
}



TVector TGO::RandInRange(const TVector& min, const TVector& max) // FUNCTION: SHH 0x102123d0 // FUNCTION: SHH360 0x82316008
{
	return TRandom::RandInRange(min, max);
}


TVector2 TGO::RandNormal2() // FUNCTION: SHH 0x102123f0 // FUNCTION: SHH360 0x82316038
{
	return TRandom::RandNormal2();
}


TVector TGO::RandNormal() // FUNCTION: SHH 0x10212410 // FUNCTION: SHH360 0x82316068
{
	return TRandom::RandNormal();
}



TVector2 TGO::RandInUnitCircle() // FUNCTION: SHH 0x10212430 // FUNCTION: SHH360 0x82316098
{
	return TRandom::RandInUnitCircle();
}




TVector TGO::RandInUnitSphere() // FUNCTION: SHH 0x10212450 // FUNCTION: SHH360 0x823160c8
{
	return TRandom::RandInUnitSphere();
}



TVector TGO::InterpolateNormal(const TVector& normal1, const TVector& normal2, float t) // FUNCTION: SHH 0x10212470 // FUNCTION: SHH360 0x82319d40
{
	TVector cross = normal1 % normal2;
	if (cross.IsZero())
		return normal2;

	TVector n1 = Normal(normal1);
	TVector n2 = Normal(normal2);
	float dot = n1 ^ n2;
	float angle = MACos(dot);

	TAxisAngle axisAng(Normal(cross), -angle * t);
	TQuat quat = MQuatFromAxisAng(axisAng);
	TMatrix3 matrix = MMatrix3FromQuat(quat);

	return matrix * n1;
}


void TGO::Transform_GetDelta(const TMatrix4& matrixFrom, const TMatrix4& matrixTo, TVector& output_delta, TRotation& output_rotation) // FUNCTION: SHH 0x10212640 // FUNCTION: SHH360 0x823187a8
{
	TMatrix3 matrix3PrevInverse;
	TMatrix3 matrix3Current = *matrixTo.Get_Matrix3();
	Matrix3Inverse(&matrix3PrevInverse, matrixFrom.Get_Matrix3());
	TMatrix3 matrix3Delta = matrix3PrevInverse * matrix3Current;

	output_rotation.Set(matrix3Delta);
	output_delta = matrixTo.rl - matrixFrom.rl;
}






float TGO::GetElapsedTimeThisFrame() // FUNCTION: SHH 0x10212790 // FUNCTION: SHH360 0x823160f8
{
	if (gGame)
		return gGame->m_elapsed;
	return 0.0f;
}


float TGO::GetTotalElapsedGameTime() // FUNCTION: SHH 0x102127b0 // FUNCTION: SHH360 0x82316120
{
	if (gGame)
		return gGame->m_pManagerTime->totalElapsedGameTime;
	return 0.0f;
}


float TGO::GetTotalElapsedGameTimeWithPause() // FUNCTION: SHH 0x102127d0 // FUNCTION: SHH360 0x82316148
{
	if (gGame)
		return gGame->m_pManagerTime->totalElapsedGameTimeWithPause;
	return 0.0f;
}


bool TGO::InTimeFreezeMode() // FUNCTION: SHH 0x102127f0 // FUNCTION: SHH360 0x82316170
{
	if (gGame)
		return gGame->m_pManagerTime->inTimeFreezeMode;
	return false;
}


void TGO::SetTimeFreezeMode(bool bOn) // FUNCTION: SHH 0x10212810 // FUNCTION: SHH360 0x82316198
{
	if (gGame)
		gGame->m_pManagerTime->inTimeFreezeMode = bOn;
}


float TGO::Time_GetTrueElapsed() // FUNCTION: SHH 0x10212830 // FUNCTION: SHH360 0x823161b8
{
	if (gGame)
		return gGame->m_pManagerTime->GetTrueElapsed();
	return 0.0f;
}


bool TGO::FullFrameHasElapsed() // FUNCTION: SHH 0x10212860 // FUNCTION: SHH360 0x823161e0
{
	return gGame->m_fullFrameElapsed;
}


float TGO::Time_GetModifiedElapsed() // FUNCTION: SHH 0x10212870 // FUNCTION: SHH360 0x823161f0
{
	if (gGame)
		return gGame->m_pManagerTime->GetModifiedElapsed();
	return 0.0f;
}


TIMER_HANDLE TGO::TimerBegin() // FUNCTION: SHH 0x102128a0 // FUNCTION: SHH360 0x82316218
{
	TIMER_HANDLE handle;
	handle.mark = TTimerManager::GetClocks();
	return handle;
}





float TGO::TimerElapsed(const TIMER_HANDLE& handle) // FUNCTION: SHH 0x102128c0 // FUNCTION: SHH360 0x82316220
{
	return TTimerManager::GetClocksDeltaAndConvertMs(handle.mark);
}



float TGO::TimerElapsedAndReset(TIMER_HANDLE& handle) // FUNCTION: SHH 0x102128e0 // FUNCTION: SHH360 0x82316228
{

	unsigned __int64 prev = handle.mark;


	handle.mark = TTimerManager::GetClocks();


	return TTimerManager::ConvertDeltaClocksToMs(handle.mark, prev);
}


void TGO::CreateObjectTimer(IObject* pObject, int handle, int milisecondDelay, bool continuallyRepeat) // FUNCTION: SHH 0x10212920 // FUNCTION: SHH360 0x82316270
{
	TManager_Object::CreateObjectTimer(pObject, handle, milisecondDelay, continuallyRepeat);
}


bool TGO::DestroyObjectTimer(IObject* pObject, int handle) // FUNCTION: SHH 0x10212940 // FUNCTION: SHH360 0x82316278
{
	return TManager_Object::DestroyObjectTimer(pObject, handle);
}






bool TGO::Object_IsPersistent(IObject* pObject) // FUNCTION: SHH 0x10212960 // FUNCTION: SHH360 0x82316280
{
	return gGame->m_pManagerObject->IsObjectPersistent(pObject);
}


void TGO::Object_UpdateManagerFlags(IObject* pObject, bool bForceUpdate) // FUNCTION: SHH 0x10212980 // FUNCTION: SHH360 0x82316298
{
	if (gGame && gGame->m_pManagerObject)
		gGame->m_pManagerObject->UpdateInstanceManagerFlags(pObject, bForceUpdate);
}


IObject* TGO::Object_Spawn(TTypeInfoPrim id, IObject* pOwner, const TMatrix4& matrix) // FUNCTION: SHH 0x102129c0 // FUNCTION: SHH360 0x823188b8
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(id);
	if (!pDef)
	{
		if (id != TTypeInfoPrim())
		{
			Warning(WARNING_Programming, TString("Unable to create IInstance - unknown runtime ID: %d", id));
		}
		return 0;
	}
	return Object_Spawn(pDef, pOwner, matrix);
}




static IObject* Object_Spawn_Internal(TScriptDef* pDef, IObject* pOwner, const TMatrix4& matrix) // FUNCTION: SHH 0x10212c80 static Object_Spawn_Internal // FUNCTION: SHH360 0x823162c8 static Object_Spawn_Internal // Xbox symbol L_ObjectSpawn.
{
	IObject* pObject = (IObject*)TInstanceManager::CreateInstance(pDef);
	if (!pObject)
		return 0;
	pObject->Mtx_SetWorld(matrix, true);
	if (gGame)
	{
		if (pOwner)
		{
			PushSpawnStack(pObject);
			bool status = gGame->m_pManagerObject->Add_Owned(pObject, pOwner);
			PopSpawnStack();
			if (!status)
				return 0;
		}
		else
		{
			PushSpawnStack(pObject);
			bool status = gGame->m_pManagerObject->Add_Dynamic(pObject, true, true);
			PopSpawnStack();
			if (!status)
				return 0;
		}
	}
	return pObject;
}





IObject* TGO::Object_Spawn(TScriptDef* pDef, IObject* pOwner, const TMatrix4& matrix) // FUNCTION: SHH 0x10212af0 // FUNCTION: SHH360 0x82316398
{
	Mem_PushCategory("Game Objects: Initialized", MEMORYGROUP_PROGRAMMING);
	char desc[256];
	sprintf(desc, "Spawn %s (from %s)", pDef->m_szScript, pOwner ? pOwner->GetScriptName() : "unowned");
	TCrashDataContext save = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, pOwner ? pOwner->id : 0, desc));
	IObject* pReturn = Object_Spawn_Internal(pDef, pOwner, matrix);
	IStandard->base.pIF->PopCrashDataContext(save);
	Mem_PopCategory("Game Objects: Initialized");
	return pReturn;
}
IObject* TGO::Object_SpawnBegin(TTypeInfoPrim id) // FUNCTION: SHH 0x10212e60 // FUNCTION: SHH360 0x82318988
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(id);
	if (!pDef)
	{
		if (id != TTypeInfoPrim())
		{
			Warning(WARNING_Programming, TString("Unable to create IInstance - unknown runtime ID: %d", id));
		}
		return 0;
	}
	return Object_SpawnBegin(pDef);
}




IObject* TGO::Object_SpawnBegin(TScriptDef* pDef) // FUNCTION: SHH 0x10212f90 // FUNCTION: SHH360 0x82316498
{
	Mem_PushCategory("Game Objects: Initialized", MEMORYGROUP_PROGRAMMING);
	IObject* pObject = (IObject*)TInstanceManager::CreateInstance(pDef);
	Mem_PopCategory("Game Objects: Initialized");
	return pObject;
}


bool TGO::Object_SpawnAbort(IObject* pObject) // FUNCTION: SHH 0x10212fd0 // FUNCTION: SHH360 0x823164f8
{
	delete pObject;
	return true;
}









bool TGO::Object_SpawnEnd(IObject* pObject, IObject* pOwner, const TMatrix4& matrix, bool allowInitInLevel) // FUNCTION: SHH 0x10213010 // FUNCTION: SHH360 0x82316538
{
	if (!gGame)
		return false;
	ASSERTMSG(matrix.ValidNumbers(), TErrorString("Object_SpawnEnd on object of type %s, id 0x%08x (owner name = %s, id = 0x%08x) [<%.2f %.2f %.2f> <%.2f %.2f %.2f> <%.2f %.2f %.2f> <%.2f %.2f %.2f>]", pObject->GetScriptName(), pObject->id, pOwner ? pOwner->GetScriptName() : "(no owner)", pOwner ? pOwner->id : -1, matrix.rx.x, matrix.rx.y, matrix.rx.z, matrix.ry.x, matrix.ry.y, matrix.ry.z, matrix.rz.x, matrix.rz.y, matrix.rz.z, matrix.rl.x, matrix.rl.y, matrix.rl.z));
	pObject->Mtx_SetWorld(matrix, true);
	if (pOwner)
	{
		PushSpawnStack(pObject);
		Mem_PushCategory("Game Objects: Initialized", MEMORYGROUP_PROGRAMMING);
		char desc[256];
		sprintf(desc, "SpawnEnd %s (from %s)", pObject->GetScriptName(), pOwner->GetScriptName());
		TCrashDataContext save = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, pOwner->id, desc));
		bool status = gGame->m_pManagerObject->Add_Owned(pObject, pOwner);
		IStandard->base.pIF->PopCrashDataContext(save);
		Mem_PopCategory("Game Objects: Initialized");
		PopSpawnStack();
		if (!status)
			return false;
	}
	else
	{
		PushSpawnStack(pObject);
		Mem_PushCategory("Game Objects: Initialized", MEMORYGROUP_PROGRAMMING);
		char desc[256];
		sprintf(desc, "SpawnEnd %s (unowned)", pObject->GetScriptName());
		TCrashDataContext save = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, pObject->id, desc));
		bool status = gGame->m_pManagerObject->Add_Dynamic(pObject, true, allowInitInLevel);
		IStandard->base.pIF->PopCrashDataContext(save);
		Mem_PopCategory("Game Objects: Initialized");
		PopSpawnStack();
		if (!status)
			return false;
	}
	return true;
}








bool TGO::Object_Damage(IObject* pObject, const TGDamage& damage) // FUNCTION: SHH 0x102134f0 // FUNCTION: SHH360 0x82319f80
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "Object_Damage"));
	TConsoleDebugDisplayDamage::AddDamageInfo(damage);
	bool bDestroyed = false;
	TGHealth after = pObject->m_health;
	after.current -= damage.damage;
	TEventParams_TakeDamage params;
	params.m_pAttacker = damage.pObjectAttacker;
	params.m_pDamage = &damage;
	params.m_healthBefore = &pObject->m_health;
	params.m_healthAfter = &after;
	params.m_bDestroyObject = after.current <= 0.0f;
	params.m_vImpactPoint = &damage.vImpactPoint;
	float damageAmount = pObject->m_health.current - after.current;
	pObject->Event_TakeDamage(params);
	pObject->m_health = after;
	TEventParams_CausedDamage CausedParams;
	CausedParams.m_pVictim = pObject;
	CausedParams.m_pDamage = &damage;
	CausedParams.m_amount = damageAmount;
	if (params.m_bDestroyObject)
	{
		Object_Destroy(pObject, damage.pObject, damage, false);
		bDestroyed = true;
	}
	return bDestroyed;
}
















bool TGO::Object_Destroy(IObject* pObject, IObject* pKilledBy, const TGDamage& damage, bool forceDeath) // FUNCTION: SHH 0x102136e0 // FUNCTION: SHH360 0x82318ad0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "Object_Destroy"));

	pObject->Event_ObjectRemoved();



	TEventParams_Die die;
	die.m_allowDeath = true;
	die.m_pKilledBy = pKilledBy;
	die.m_pDamage = &damage;
	if (!pObject->Disabled())
		pObject->Event_Die(die);
	if (forceDeath || die.m_allowDeath)
	{
		Object_Delete(pObject);
		return true;
	}
	return false;
}


void TGO::Object_Delete(IObject* pObject) // FUNCTION: SHH 0x102137e0 // FUNCTION: SHH360 0x823168e0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "Object_Delete"));

	pObject->Event_Delete();









	gGame->m_pManagerObject->Delete(pObject);
}


bool TGO::Object_DestroyDelayed(IObject* pObject, float time, const TGDamage& damage) // FUNCTION: SHH 0x102138a0 // FUNCTION: SHH360 0x82318bb8
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "Object_DestroyDelayed"));

	TEventParams_InitiateDeath params;
	params.m_delayTime = time;
	params.m_disallow = false;
	params.m_pDamage = &damage;
	if (!params.m_disallow)
	{
		if (params.m_delayTime <= 0.0f)
			Object_Destroy(pObject, 0, damage, false);
		else
#ifdef _XBOX
			TManager_Object::CreateDeathTimer(pObject, (int)(params.m_delayTime * 1000.0f), damage);
#else
			TManager_Object::CreateDeathTimer(pObject, (int)(params.m_delayTime * 1000.0), damage);
#endif
		return true;
	}
	return false;
}

bool TGO::Object_DestroyAllOwned(IObject* pObject) // FUNCTION: SHH 0x102139a0 // FUNCTION: SHH360 0x82316988
{
	if (gGame && gGame->m_pManagerObject)
		gGame->m_pManagerObject->DestroyAllOwned(pObject);
	return true;
}

inline void TypeQuery_GetClassNames_Recursive(TArray<TString>& dOutput, TScriptDef* pRoot) // FUNCTION: SHH 0x1021bd40 // FUNCTION: SHH360 0x8231e028
{
	if (!pRoot)
		return;
	for (TScriptDef* pScan = pRoot; pScan; pScan = pScan->m_pScriptDefNextSibling)
	{
		dOutput.Add(TString(pScan->m_szScript));
		TypeQuery_GetClassNames_Recursive(dOutput, pScan->m_pScriptDefChild);
	}
}

bool TGO::TypeQuery_GetClassNames(TArray<TString>& dList, TTypeInfoPrim idRoot, bool sortOutput) // FUNCTION: SHH 0x102139e0 // FUNCTION: SHH360 0x8231e0a0
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(idRoot);
	if (!pDef)
		return false;
	dList.Add(TString(pDef->m_szScript));
	TypeQuery_GetClassNames_Recursive(dList, pDef->m_pScriptDefChild);
	if (sortOutput)
	{
		for (int i = 0; i < dList.Length() - 1; i++)
		{
			for (int j = i + 1; j < dList.Length(); j++)
			{
				if (StrICmp(*dList[i], *dList[j]) > 0)
				{
					TString tmp = dList[i];
					dList[i] = dList[j];
					dList[j] = tmp;
				}
			}
		}
	}
	return true;
}










TVector TGO::GetEyeLocation(IObject* pObject) // FUNCTION: SHH 0x10213bb0 // FUNCTION: SHH360 0x8231a0c0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "GetEyeLocation"));


	ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
	if (pCharacter)
	{
		TMatrix4 headMat(true);
		pCharacter->GetHeadBoneWorldMatrix(headMat);




#ifdef _XBOX
		headMat.rl.y += 1.0f;
#else
		headMat.rl.y += 1.0;
#endif
		ASSERTMSG((headMat.rl).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", headMat.rl.x, headMat.rl.y, headMat.rl.z, __LINE__, __FILE__));
		return headMat.rl;
	}

	ASSERTMSG((pObject->Mtx_GetPosition()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", pObject->Mtx_GetPosition().x, pObject->Mtx_GetPosition().y, pObject->Mtx_GetPosition().z, __LINE__, __FILE__));
	return pObject->Mtx_GetPosition();

}


TVector TGO::GetEyeDirection(IObject* pObject) // FUNCTION: SHH 0x10213e80 // FUNCTION: SHH360 0x8231a368
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "GetEyeLocation"));


	ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
	if (pCharacter)
	{
		TMatrix4 headMat(true);
		pCharacter->GetHeadBoneWorldMatrix(headMat);
		ASSERTMSG((headMat.rz).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", headMat.rz.x, headMat.rz.y, headMat.rz.z, __LINE__, __FILE__));
		return headMat.rz;
	}

	ASSERTMSG((pObject->Mtx_GetWorld().rz).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", pObject->Mtx_GetWorld().rz.x, pObject->Mtx_GetWorld().rz.y, pObject->Mtx_GetWorld().rz.z, __LINE__, __FILE__));
	return pObject->Mtx_GetWorld().rz;
}


float TGO::GetChestOffset(IObject* pObject) // FUNCTION: SHH 0x10214140 // FUNCTION: SHH360 0x8231a640
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "GetChestOffset"));

	TMatrix4 mat;
	mat = pObject->Mtx_GetWorld();

	ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);

	if (pCharacter)
	{
		pCharacter->GetChestBoneWorldMatrix(mat);
		if (mat.rl.IsZero())
#ifdef _XBOX
			mat.rl.y = pCharacter->GetPrimaryBoundHeight() * 0.5f + pObject->Mtx_GetPosition().y;
#else
			mat.rl.y = pCharacter->GetPrimaryBoundHeight() * 0.5 + pObject->Mtx_GetPosition().y;
#endif
	}
	return mat.rl.y - pObject->Mtx_GetPosition().y;

}

TVector TGO::GetChestLocation(IObject* pObject) // FUNCTION: SHH 0x102142b0 // FUNCTION: SHH360 0x8231a7a0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "GetChestLocation"));

	TVector location = pObject->Mtx_GetPosition();
	location.y += GetChestOffset(pObject);
	return location;
}

TVector TGO::GetCenter(IObject* pObject) // FUNCTION: SHH 0x102143d0 // FUNCTION: SHH360 0x82318c88
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "GetCenter"));
	return pObject->Mtx_GetPosition();
}


void TGO::GetBoundBox(IObject* pObject, TBoundBox& box) // FUNCTION: SHH 0x102144a0 // FUNCTION: SHH360 0x823169d0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "GetBoundBox"));

	box.m_vMin.Set(-1.0f, -1.0f, -1.0f);
	box.m_vMax.Set(1.0f, 1.0f, 1.0f);
}



IObject* TGO::GetCamera() // FUNCTION: SHH 0x102145a0 // FUNCTION: SHH360 0x82318d10
{
	return (IObject*)GetCameraManager();
}



ICameraControlManager* TGO::GetCameraManager() // FUNCTION: SHH 0x102145b0 // FUNCTION: SHH360 0x82316a78
{
	TStandardPersistent* p = TStandardPersistent::Get(false);
	if (p)
		return p->m_pCameraManager;
	return 0;
}

IObject* TGO::GetPlayer() // FUNCTION: SHH 0x102145e0 // FUNCTION: SHH360 0x82316ac0
{
	IObject* pRet = 0;
	if (IStandard->base.pIF->pStaticParams && !gGame->m_bNoPlayer)
	{
		TStandardPersistent* p = TStandardPersistent::Get(false);
		if (p)
			pRet = (IObject*)p->pCharacter;
	}
	return pRet;



}


ICharacter* TGO::GetPrimaryCharacter() // FUNCTION: SHH 0x10214630 // FUNCTION: SHH360 0x82316b40
{
	return gGame->GetPrimaryCharacter();
}



ICharacter* TGO::GetSecondaryCharacter() // FUNCTION: SHH 0x10214640 // FUNCTION: SHH360 0x82316b50
{
	return gGame->GetSecondaryCharacter();
}



void TGO::SetPlayer(ICharacter* player) // FUNCTION: SHH 0x10214650 // STUB: SHH360 0x82316b60
{
	ICharacter* pOldPlayer = TStandardPersistent::Get(false)->pCharacter;


	TStandardPersistent::Get(false)->pCharacter = player;

	gGame->m_bNoPlayer = player == 0;
	if (player)
	{
		IInstance::SetPlayerTransform(&player->Mtx_GetWorld());
	}



	if (pOldPlayer)
	{
		player->SetInputStreamId(pOldPlayer->inputId);
	}
	else
	{

		player->SetInputStreamId(static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream));
	}
}



IObject* TGO::GetObject(int id, bool bIncludeDisabled) // FUNCTION: SHH 0x102146e0 // STUB: SHH360 0x82316c08
{






	if (RunningEditor())
		return s_pEditor->GetObject(id);
	else if (gGame && gGame->m_pManagerObject)
		return gGame->m_pManagerObject->ObjectById(id, bIncludeDisabled);
	else
		return 0;
}




bool TGO::AIDisabled() // FUNCTION: SHH 0x10214740 // FUNCTION: SHH360 0x82316c48
{
	return IStandard->base.pIF->pDynamicParams->aiDisabled;
}


void TGO::ToggleAI() // FUNCTION: SHH 0x10214760 // FUNCTION: SHH360 0x82316c60
{
	if (gGame)
		gGame->ToggleAllAICharsFreeze();
}


int TGO::GetMaxLights() // FUNCTION: SHH 0x10214780 // FUNCTION: SHH360 0x82316c78
{
	return IStandard->base.pIF->pDynamicParams->maxLights;
}


bool TGO::GodMode() // FUNCTION: SHH 0x102147a0 // FUNCTION: SHH360 0x82316c90
{
	return IStandard->base.pIF->pDynamicParams->godMode;
}


bool TGO::UseAttackRanges() // FUNCTION: SHH 0x102147c0 // FUNCTION: SHH360 0x82316ca8
{
	return IStandard->base.pIF->pDynamicParams->useRanges;
}



void TGO::RecomputeSceneAmbient() // FUNCTION: SHH 0x102147e0 // FUNCTION: SHH360 0x82316cc0
{

}

bool TGO::PlayCinematics() // FUNCTION: SHH 0x102147f0 // FUNCTION: SHH360 0x82316cc8
{
	return true;

}
bool TGO::ParticlesEnabled() // FUNCTION: SHH 0x10214800 // FUNCTION: SHH360 0x82316cd0
{
	if (RunningEditor())
		return true;
	return IStandard->base.pIF->pDynamicParams->conRenderOptions.particles;
}

bool TGO::MPServer() // FUNCTION: SHH 0x10214830 // FUNCTION: SHH360 0x82316d00
{
	if (RunningEditor())
		return false;
	return (IStandard->base.pIF->pStaticParams->multiplayerMode & MultiplayerServer) != 0;
}
bool TGO::MPClient() // FUNCTION: SHH 0x10214860 // FUNCTION: SHH360 0x82316d30
{
	if (RunningEditor())
		return false;
	return (IStandard->base.pIF->pStaticParams->multiplayerMode & MultiplayerClient) != 0;
}
bool TGO::MPDedicatedClient() // FUNCTION: SHH 0x10214890 // FUNCTION: SHH360 0x82316d60
{
	if (RunningEditor())
		return false;
	return IStandard->base.pIF->pStaticParams->multiplayerMode == MultiplayerClient;
}
bool TGO::MPDedicatedServer() // FUNCTION: SHH 0x102148c0 // FUNCTION: SHH360 0x82316d98
{
	if (RunningEditor())
		return false;
	return IStandard->base.pIF->pStaticParams->multiplayerMode == MultiplayerServer;
}
bool TGO::MPServerOrClient() // FUNCTION: SHH 0x102148f0 // FUNCTION: SHH360 0x82316dd0
{
	if (RunningEditor())
		return false;
	return MPClient() || MPServer();
}
bool TGO::MPServerAndClient() // FUNCTION: SHH 0x10214940 // FUNCTION: SHH360 0x82316e20
{
	if (RunningEditor())
		return false;
	return MPClient() && MPServer();
}
bool TGO::DisableDefaultPlayerSpawn() // FUNCTION: SHH 0x10214990 // FUNCTION: SHH360 0x82316e70
{
	if (IStandard->base.pIF->pStaticParams)
		return IStandard->base.pIF->pStaticParams->disableDefaultPlayerSpawn;
	return false;
}
bool TGO::ShouldLogPackets() // FUNCTION: SHH 0x102149c0 // FUNCTION: SHH360 0x82316e98
{
	if (IStandard->base.pIF->pStaticParams)
		return IStandard->base.pIF->pStaticParams->logPackets;
	return false;
}
TNetworkManager* TGO::NetworkManager() // FUNCTION: SHH 0x102149f0 // FUNCTION: SHH360 0x82316ec0
{
	return gGame->m_pNetworkManager;
}

bool TGO::GetWorldBoundBox(TBoundBox& aWorldBound) // FUNCTION: SHH 0x10214a00 // FUNCTION: SHH360 0x82316ed0
{
	return false;
}





bool TGO::InViewFrustum(const TVector& position, float radius) // FUNCTION: SHH 0x10214a10 // FUNCTION: SHH360 0x82316ed8
{
	if (!TRndCamera::GetCurrent()) return false;


	TBoundSphere bound;
	bound.m_center = position;
	bound.m_radius = radius;
	return TRndCamera::GetCurrent()->GetSphereVisibility(bound) != VISIBILITY_INVISIBLE;
}


bool TGO::InViewFrustum(const TBoundBox& box) // FUNCTION: SHH 0x10214ac0 // STUB: SHH360 0x82316fa0
{
	if (!TRndCamera::GetCurrent()) return false;
	return TRndCamera::GetCurrent()->GetBoxVisibility(box) != VISIBILITY_INVISIBLE;
}


bool TGO::InViewFrustumEntirely(const TVector& position, float radius) // FUNCTION: SHH 0x10214b00 // FUNCTION: SHH360 0x82317030
{
	if (!TRndCamera::GetCurrent()) return false;


	TBoundSphere bound;
	bound.m_center = position;
	bound.m_radius = radius;
	return TRndCamera::GetCurrent()->GetSphereVisibility(bound) == VISIBILITY_FULL;
}


bool TGO::WorldToScreen(TVector2& screen, const TVector& world, const bool ignoreFrustrum) // FUNCTION: SHH 0x10214bb0 // FUNCTION: SHH360 0x823170f8
{
	if (!TRndCamera::GetCurrent()) return false;
	ASSERT(TRndCamera::GetCurrent());

	return TRndCamera::GetCurrent()->ProjectWorld2Screen(screen, world, ignoreFrustrum);
}


bool TGO::ScreenToWorld(TVector& world, const TVector2& screen, const bool clipNearDepth, const float depth) // FUNCTION: SHH 0x10214c20 // FUNCTION: SHH360 0x82317128
{
	if (!TRndCamera::GetCurrent()) return false;
	ASSERT(TRndCamera::GetCurrent());

	TRndCamera::GetCurrent()->ProjectScreen2World(world, screen, clipNearDepth, depth);

	return true;
}






bool TGO::Cine_IsCutsceneRunning() // FUNCTION: SHH 0x10214c90 // STUB: SHH360 0x82317180
{
	bool bLetterBox = false;
	ILetterBox* pLetterbox = static_cast<ILetterBox*>(ILetterBox::GetSingleton());

	if (pLetterbox)
		bLetterBox = pLetterbox->IsClosed();


	bool bInCutscene = ICutscene::GetCurrent() != 0;
	bool bUser = s_userCineIsRunningLock > 0;
	bool bStreamingCinematic = IStreamedCinematicManager::IsStreamingCinePlaying() != 0; return bLetterBox || bInCutscene || bUser || bStreamingCinematic;
}



void TGO::Cine_UserCutSceneRunning_Lock() // FUNCTION: SHH 0x10214d20 // FUNCTION: SHH360 0x82317228
{
	s_userCineIsRunningLock++;
}



void TGO::Cine_UserCutSceneRunning_UnLock() // FUNCTION: SHH 0x10214d40 // FUNCTION: SHH360 0x82317240
{
	if (--s_userCineIsRunningLock < 0)
		Warning(WARNING_Programming, "TGO::Cine_UserCutSceneRunning_UnLock() called more than TGO::Cine_UserCutSceneRunning_Lock()");
}




bool TGO::Cine_IsCutsceneSkipping() // FUNCTION: SHH 0x10214de0 // FUNCTION: SHH360 0x823172d8
{
	return ICutscene::IsCurrentSkipping();
}



bool TGO::Cine_IsCutsceneFastForwarding() // FUNCTION: SHH 0x10214df0 // FUNCTION: SHH360 0x823172e0
{
	return ICutscene::IsCurrentFastForwarding();
}



bool TGO::Cine_WasLastCutsceneSkipped() // FUNCTION: SHH 0x10214e00 // FUNCTION: SHH360 0x823172e8
{
	return ICutscene::WasLastCutsceneSkipped();
}



bool TGO::Cine_GetStreamingStatus(TStreamCinematicStatus* pOutputData) // FUNCTION: SHH 0x10214e10 // FUNCTION: SHH360 0x8231e3a8
{
	if (!IStreamedCinematicManager::IsStreamingCinePlaying())
		return false;

	if (!pOutputData)
		return true;

	TArray<IStreamedCinematicManager*> dManager;
	List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dManager), TProximity(), IStreamedCinematicManager::GetClassScriptDef(), true, -1, false);
	for (int i = 0; i < dManager.Length(); ++i)
	{
		IStreamedCinematicManager* pManager = dManager.At(i);
		if (pManager->IsPlaying())
		{
			pManager->GetPlayInfo(*pOutputData);
			return true;
		}
	}
	return false;
}


void TGO::Cine_SetStreamTime(float t) // FUNCTION: SHH 0x10214f30 // FUNCTION: SHH360 0x823172f8
{
	s_streamCinematicTime = t;
}



void TGO::DumpTimerHierarchy() // FUNCTION: SHH 0x10214f50 // FUNCTION: SHH360 0x82317308
{

	TConsoleDebugDisplayTimer::s_bLogNextFrame = true;

}



bool TGO::WasRenderedThisFrame(IObject* pObject) // FUNCTION: SHH 0x10214f60 // FUNCTION: SHH360 0x82317318
{

	return false;
}


bool TGO::WasRenderedLastFrame(IObject* pObject) // FUNCTION: SHH 0x10214f70 // FUNCTION: SHH360 0x82317320
{

	return false;
}


bool TGO::ConsideredOnscreen(IObject* pObject) // FUNCTION: SHH 0x10214f80 // FUNCTION: SHH360 0x82317328
{

	return false;
}










void TGO::OverrideFreezeState(bool bPauseGame, bool bPauseSound, bool bPauseDialog, bool bPauseMusic) // FUNCTION: SHH 0x10214f90 // FUNCTION: SHH360 0x8231e480
{
	s_saveStates.Add(SaveState(gGame->m_bFrozen, gGame->m_bSoundFrozen, gGame->m_bDialogFrozen, gGame->m_bMusicFrozen));
	FreezeGame(bPauseGame, bPauseSound, bPauseDialog, bPauseMusic);
}





void TGO::ResumeFreezeState() // FUNCTION: SHH 0x10215010 // FUNCTION: SHH360 0x8231e4f0
{
	if (s_saveStates.Length())
	{
		SaveState save = s_saveStates.Back();
		FreezeGame(save.Game, save.Sound, save.Dialog, save.Music);
		s_saveStates.Erase(s_saveStates.End() - 1);
	}
}




void TGO::FreezeGame(bool bPauseGame, bool bPauseSound, bool bPauseDialog, bool bPauseMusic) // FUNCTION: SHH 0x102150a0 // STUB: SHH360 0x8231c2a8
{
	if (!gGame)
		return;
	if (bPauseGame && !gGame->m_bFrozen)
	{
		TimeScalePush(0, 0.0f);
	}
	else if (!bPauseGame && gGame->m_bFrozen)
	{
		TimeScalePop(0);
	}
	if (bPauseSound && !gGame->m_bSoundFrozen)
	{
		TSoundAPI::GetSingleton()->PauseCategory("SFX Gain", true);
		TSoundAPI::GetSingleton()->PauseCategory("Cinematic Gain", true);
	}
	else if (!bPauseSound && gGame->m_bSoundFrozen)
	{
		TSoundAPI::GetSingleton()->PauseCategory("SFX Gain", false);
		TSoundAPI::GetSingleton()->PauseCategory("Cinematic Gain", false);
	}
	if (bPauseDialog && !gGame->m_bDialogFrozen)
	{
		TSoundAPI::GetSingleton()->PauseCategory("Dialog Gain", true);
	}
	else if (!bPauseDialog && gGame->m_bDialogFrozen)
	{
		TSoundAPI::GetSingleton()->PauseCategory("Dialog Gain", false);
	}
	if (bPauseMusic && !gGame->m_bMusicFrozen)
	{
		TSoundAPI::GetSingleton()->PauseCategory("Music Gain", true);
	}
	else if (!bPauseMusic && gGame->m_bMusicFrozen)
	{
		TSoundAPI::GetSingleton()->PauseCategory("Music Gain", false);
	}
	gGame->m_bFrozen = bPauseGame;
	gGame->m_bSoundFrozen = bPauseSound;
	gGame->m_bDialogFrozen = bPauseDialog;
	gGame->m_bMusicFrozen = bPauseMusic;
	TRndClothMeshInterface::SetEnabledAllClothMeshes(!gGame->m_bFrozen);
#ifdef _XBOX
	unsigned char device;
#else
	INPUT_DEVICE device;
#endif
	unsigned char devID;
	((TCommandManager*)TCommandManager::GetSingleton())->GetStreamDeviceInfo(0, &device, &devID);
#ifdef _XBOX
	IEngine()->Input()->SetMotorSpeed(static_cast<INPUT_DEVICE>(device), devID, 0.0f, 0.0f);
#else
	IEngine()->Input()->SetMotorSpeed(device, devID, 0.0f, 0.0f);
#endif
}







bool TGO::IsGameFrozen() // FUNCTION: SHH 0x102152c0 // FUNCTION: SHH360 0x82317330
{
	return gGame->m_bFrozen || gGame->m_pManagerTime->inTimeFreezeMode;
}


bool TGO::IsSoundFrozen() // FUNCTION: SHH 0x10215300 // FUNCTION: SHH360 0x82317368
{
	return gGame->m_bSoundFrozen;
}


bool TGO::IsMusicFrozen() // FUNCTION: SHH 0x10215310 // FUNCTION: SHH360 0x82317378
{
	return gGame->m_bMusicFrozen;
}


bool TGO::IsFrozenTimeStepped() // FUNCTION: SHH 0x10215320 // FUNCTION: SHH360 0x82317388
{
	return IsGameFrozen() && gGame->m_pManagerTime->IsDebugTimeStepped();
}


void TGO::EnableHUD(bool enabled) // FUNCTION: SHH 0x10215370 // FUNCTION: SHH360 0x823173e0
{
	s_hudEnabled = enabled;
}


bool TGO::IsHUDEnabled() // FUNCTION: SHH 0x10215380 // FUNCTION: SHH360 0x823173f0
{
	return s_hudEnabled;
}



bool TGO::SetRelativeObjectTickOrder(IObject* pTickFirst, IObject* pTickAfter) // FUNCTION: SHH 0x10215390 // FUNCTION: SHH360 0x82317400
{
	if (!pTickFirst || !pTickAfter || pTickFirst == pTickAfter || pTickFirst->managerSortOrder != pTickAfter->managerSortOrder)
		return false;
	return gGame->m_pManagerObject->SetTickOrder(pTickFirst, pTickAfter);
}





void TGO::ResetCamera(float resetTime) // FUNCTION: SHH 0x102153e0 // Awaiting byte verification through the compile junction. // FUNCTION: SHH360 0x8231a838
{
	Interface_MasterCamera()->Reset(resetTime);
}
















bool TGO::TestCollision_LineTrace(physics::tests::TWorldTraceOutput& output, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TArray<IObject*>* pdpIgnore) // FUNCTION: SHH 0x10215400 // FUNCTION: SHH360 0x82317448
{
	ASSERTMSG((p1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p1).x, (p1).y, (p1).z, __LINE__, __FILE__));
	ASSERTMSG((p2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p2).x, (p2).y, (p2).z, __LINE__, __FILE__));

	bool ret = false;
	if (radius > 0.0f)
		ret = physics::tests::SphereTrace(output, p1, p2, radius, physicsClass, pdpIgnore);
	else
		ret = physics::tests::LineTrace(output, p1, p2, physicsClass, pdpIgnore);

	if (ret)
	{
		if (pHitObject)
			*pHitObject = output.m_hitObject;
		return true;
	}
	return false;
}



bool TGO::ProjectileLineTrace(TArray<physics::tests::TWorldTraceOutput>& dOutputs, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, TArray<IObject*>* pdpObjectsHits, TArray<IObject*>* pdpIgnore) // FUNCTION: SHH 0x10215600 // FUNCTION: SHH360 0x8231c4f8
{
	ASSERTMSG((p1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p1).x, (p1).y, (p1).z, __LINE__, __FILE__));
	ASSERTMSG((p2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p2).x, (p2).y, (p2).z, __LINE__, __FILE__));

	bool ret = false;
	if (radius > 0.0f)
		ret = physics::tests::SphereTrace(dOutputs, p1, p2, radius, physicsClass, pdpIgnore);
	else
		ret = physics::tests::LineTrace(dOutputs, p1, p2, physicsClass, pdpIgnore);

	if (pdpObjectsHits)
	{
		pdpObjectsHits->Clear();
		for (int i = 0, numHits = dOutputs.Length(); i < numHits; ++i)
		{
			if (dOutputs[i].m_hitObject)
				pdpObjectsHits->Add(dOutputs.At(i).m_hitObject);
		}
	}
	return ret;
}








bool TGO::TestCollision_LineTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TArray<IObject*>* pdpIgnore) // FUNCTION: SHH 0x10215840 // FUNCTION: SHH360 0x82318d58
{
	ASSERTMSG((p1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p1).x, (p1).y, (p1).z, __LINE__, __FILE__));
	ASSERTMSG((p2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p2).x, (p2).y, (p2).z, __LINE__, __FILE__));

	physics::tests::TWorldTraceOutput output;
	bool ret = false;
	if (radius > 0.0f)
		ret = physics::tests::SphereTrace(output, p1, p2, radius, physicsClass, pdpIgnore);
	else
		ret = physics::tests::LineTrace(output, p1, p2, physicsClass, pdpIgnore);

	if (ret)
	{
		if (pHitObject)
			*pHitObject = output.m_hitObject;
		coll = output.m_details;
		return true;
	}
	return false;
}










bool TGO::TestCollision_LineTrace(IObject* pTestAgainst, physics::tests::TWorldTraceOutput& output, const TVector& p1, const TVector& p2, float radius, unsigned int nPhysicsClassesToTestFor, bool bCollideIfGhosted) // FUNCTION: SHH 0x10215aa0 // FUNCTION: SHH360 0x82317658
{
	ASSERTMSG((p1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p1).x, (p1).y, (p1).z, __LINE__, __FILE__));
	ASSERTMSG((p2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p2).x, (p2).y, (p2).z, __LINE__, __FILE__));

	bool ret = false;
	if (radius > 0.0f)
		ret = physics::tests::SphereTrace(output, pTestAgainst, p1, p2, radius, nPhysicsClassesToTestFor, bCollideIfGhosted);
	else
		ret = physics::tests::LineTrace(output, pTestAgainst, p1, p2, nPhysicsClassesToTestFor, bCollideIfGhosted);
	return ret;
}





bool TGO::TestCollision_LineTrace(IObject* pTestAgainst, TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int nPhysicsClassesToTestFor, bool bCollideIfGhosted) // FUNCTION: SHH 0x10215c80 // FUNCTION: SHH360 0x82318fd8
{
	ASSERTMSG((p1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p1).x, (p1).y, (p1).z, __LINE__, __FILE__));
	ASSERTMSG((p2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p2).x, (p2).y, (p2).z, __LINE__, __FILE__));

	physics::tests::TWorldTraceOutput output;
	bool ret = false;
	if (radius > 0.0f)
		ret = physics::tests::SphereTrace(output, pTestAgainst, p1, p2, radius, nPhysicsClassesToTestFor, bCollideIfGhosted);
	else
		ret = physics::tests::LineTrace(output, pTestAgainst, p1, p2, nPhysicsClassesToTestFor, bCollideIfGhosted);

	if (ret)
	{
		coll = output.m_details;
		return true;
	}
	return false;
}



bool TGO::TestCollision_CylinderTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, float height, unsigned int physicsClass, IObject** pHitObject, TArray<IObject*>* pdpIgnore) // FUNCTION: SHH 0x10215ed0 // FUNCTION: SHH360 0x82319248
{
	ASSERTMSG((p2 - p1).Length() < 100000.0f, TErrorString("TestCollision_CylinderTrace distance exceeds 100,000 inches.  Movement from (%.2f %.2f %.2f) to (%.2f %.2f %.2f)", p1.x, p1.y, p1.z, p2.x, p2.y, p2.z));

	ASSERTMSG((p1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p1).x, (p1).y, (p1).z, __LINE__, __FILE__));
	ASSERTMSG((p2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p2).x, (p2).y, (p2).z, __LINE__, __FILE__));

	physics::tests::TWorldTraceOutput output;
	if (physics::tests::CylinderTrace(output, p1, p2, radius, height, physicsClass, pdpIgnore))
	{
		if (pHitObject)
			*pHitObject = output.m_hitObject;
		coll = output.m_details;
		return true;
	}
	return false;
}



IObject* TGO::GetObjectByName(const TIDString& name) // FUNCTION: SHH 0x10216290 // FUNCTION: SHH360 0x8231a870
{
	TArray<IObject*>& dObjects = gGame->m_pManagerObject->QueryObjects();
	for (int i = 0, n = dObjects.Length(); i != n; ++i)
		if (dObjects[i]->m_instanceName == name)
			return dObjects.At(i);
	return 0;
}void TGO::GetObjectsByName(TArray<IObject *> dpObjects, const TArray<TIDString>& names) // FUNCTION: SHH 0x10216310 // FUNCTION: SHH360 0x8231edd0
{
	TArray<IObject *> dpAll;
	List_GetAllObjects(dpAll);
	dpObjects.SetLength(names.Length(), 0);
	for (int i = 0, nNames = names.Length(); i < nNames; i++)
	{
		dpObjects.At(i) = 0;
		for (int j = 0, m = dpAll.Length(); j < m; j++)
		{
			if (names[i] == dpAll[j]->m_instanceName)
			{
				dpObjects.At(i) = dpAll[j];
				dpAll.Remove(j);
				break;
			}
		}
	}
}









IObject* TGO::Hier_GetParent(IObject* pObject) // FUNCTION: SHH 0x102164f0 // FUNCTION: SHH360 0x8231a9c8
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "Hier_GetParent"));
	return pObject->Hier_GetParent();
}



bool TGO::Hier_SetParent(IObject* pParent, IObject* pChild) // FUNCTION: SHH 0x102165a0 // FUNCTION: SHH360 0x8231e570
{
	ASSERTMSG(pChild, "Invalid child pointer!");
	ASSERT(pParent != pChild);

	if (pChild->m_pParent == pParent && (!pParent || (pParent && Hier_IsChildOf(pParent, pChild))))
		return true;




	ASSERTMSG(!pParent || !pChild->m_waitingForDeletion, TErrorString("You are trying to make a parent-child pairing with child being deleted. type: %s, id: %d", pChild->GetScriptName(), pChild->GetID()));


	if (pChild->m_waitingForDeletion)
	{
		if (pChild->m_pParent)
			pChild->m_pParent->m_dChildren.RemoveItem(pChild);
		return false;
	}

	if (pParent)
	{
		ASSERTMSG(!pParent->m_waitingForDeletion, TErrorString("You are trying to make a parent-child pairing with parent being deleted. type: %s, id: %d", pParent->GetScriptName(), pParent->GetID()));
		if (pParent->m_waitingForDeletion)
			return false;
	}

	ASSERTMSG(!pChild->m_dChildren.Contains(pParent), TErrorString("You are trying to make a parent-child pairing out of a child-parent pairing"));

	if (pChild->m_pParent)
	{
		IObject* pOldParent = pChild->m_pParent;
		{
			TEventParams_LoseParent params;
			params.m_pObject = pChild->m_pParent;
			pChild->Event_LoseParent(params);
		}
		{
			TEventParams_LoseChild params;
			params.m_pObject = pChild;
			pOldParent->Event_LoseChild(params);
		}
		while (pOldParent->m_dChildren.Contains(pChild))
		{
			pOldParent->m_dChildren.RemoveItem(pChild);
		}
		pChild->m_pParent = 0;
	}

	if (pParent)
	{
		{
			TEventParams_GainParent params;
			params.m_pObject = pParent;
			if (!pChild->Event_GainParent(params))
				return false;
		}
		{
			TEventParams_GainChild params;
			params.m_pObject = pChild;
			pParent->Event_GainChild(params);
			if (false) // Original dead rollback branch after Event_GainChild became void.
			{
				TEventParams_LoseParent params;
				params.m_pObject = pParent;
				pChild->Event_LoseParent(params);
				return false;
			}
		}
		if (!pParent->m_dChildren.Contains(pChild))
		{
			pParent->m_dChildren.Add(pChild);
		}
	}

	pChild->m_pParent = pParent;
	return true;
}










void TGO::Hier_FreeChildren(IObject* pObject) // FUNCTION: SHH 0x10216ce0 // FUNCTION: SHH360 0x8231e968
{








	for (int i = pObject->Hier_GetChildren().Length() - 1; i >= 0; i = MMin(i - 1, pObject->Hier_GetChildren().Length() - 1))
	{
		Hier_SetParent(0, pObject->Hier_GetChildren().At(i).GetPtr());
	}
}


bool TGO::Hier_IsChildOf(IObject* pParent, IObject* pChild) // FUNCTION: SHH 0x10216d70 // FUNCTION: SHH360 0x8231aa50
{
	return pParent->Hier_GetChildren().Contains(pChild);
}









void TGO::MoveRelative(IObject* pObject, float dynamicsTime, const TVector& worldDelta, const TRotation* pExtraRotation, bool checkForCollisions) // FUNCTION: SHH 0x10216df0 // STUB: SHH360 0x8231c758
{




	ASSERTMSG(worldDelta.ValidNumbers(), TErrorString("Invalid delta passed to TGO::MoveRelative (object name %s, id %d)", pObject->GetScriptName(), pObject->id));
	ASSERTMSG((pObject->m_velocity).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", pObject->m_velocity.x, pObject->m_velocity.y, pObject->m_velocity.z, __LINE__, __FILE__));



	TVector velocityDelta(0.0f, 0.0f, 0.0f);

	TRotation rotation;
	if (pExtraRotation)
		rotation = *pExtraRotation;


	TVector parentDelta(worldDelta);
	const float closeToZero = 0.0001f;

	float sum = MAbs(parentDelta.x) + MAbs(parentDelta.y) + MAbs(parentDelta.z);
	bool updateRotationOnly = false;

	if (sum < closeToZero)
	{
		updateRotationOnly = true;
	}


	TRotation parentRotation = rotation;




	physics::sim::SetPostVelocityDelta(pObject, parentDelta);

	if (rotation.angle != 0.0f)
		physics::sim::SetPostVelocityDelta(pObject, rotation);






	if (pObject->Hier_GetChildren().Length())
	{




		const TVector& parentLocation = pObject->Mtx_GetWorld().rl;


		TMatrix3 rotMatrix;
		bool identityRotation = false;

		if (parentRotation.angle != 0.0f)
		{
			rotMatrix = parentRotation.ToMatrix();
		}
		else
		{
			rotMatrix.Identity();
			identityRotation = true;
		}



		static TArray<int> validationList;

		int start = validationList.Length();
		for (int i = 0; i < pObject->Hier_GetChildren().Length(); ++i)
			validationList.Add(pObject->Hier_GetChildren().At(i).GetPtr()->GetID());
		int end = validationList.Length();

		for (int i = start; i < end; ++i)
		{
			IObject* child = GetObject(validationList[i]);
			if (child)
			{
				ASSERT(child != pObject);
				if (pObject->Hier_GetChildren().Contains(child))
				{
					TVector relative = child->Mtx_GetWorld().rl - TVector(parentLocation.x - parentDelta.x, parentLocation.y - parentDelta.y, parentLocation.z - parentDelta.z);

					TVector newRelative;
					if (!identityRotation)
						newRelative = (rotMatrix * relative) + parentDelta;
					else
						newRelative = relative + parentDelta;

					TVector delta = newRelative - relative;

					child->m_beingMovedByParent = true;

					MoveRelative(child, dynamicsTime, delta, &rotation, checkForCollisions);

					child->m_beingMovedByParent = false;
				}
			}
		}

		for (int i = end - 1; i >= start; --i)
			validationList.Remove(i);
	}
}

void TGO::MoveRotate(IObject* pObject, const TRotation& rotation) // FUNCTION: SHH 0x10217800 // FUNCTION: SHH360 0x8231cdb0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "MoveRotate"));

	MoveRelative(pObject, 0.0f, TVector(0.0f, 0.0f, 0.0f), &rotation, false);
}


void TGO::MoveRotatePan(IObject* pObject, float angle) // FUNCTION: SHH 0x102178f0 // FUNCTION: SHH360 0x8231ce40
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "MoveRotatePan"));
	MoveRotate(pObject, TRotation(TVector(0.0f, 1.0f, 0.0f), angle));
}



void TGO::MoveTo(IObject* pObject, float dynamicsTime, const TMatrix4& matrix, bool checkForCollisions) // FUNCTION: SHH 0x10217a00 // FUNCTION: SHH360 0x8231cf10
{
	TRotation rotation;
	TVector vDelta;
	Transform_GetDelta(pObject->Mtx_GetWorld(), matrix, vDelta, rotation);

	MoveRelative(pObject, dynamicsTime, vDelta, &rotation, checkForCollisions);
}


void TGO::MoveTo(IObject* pObject, float dynamicsTime, const TVector& worldPos, const TRotation& rotation, bool checkForCollisions) // FUNCTION: SHH 0x10217a90 // FUNCTION: SHH360 0x8231cf90
{
	const TMatrix4& oldMatrix = pObject->Mtx_GetWorld();

	TMatrix3 newMatrix = rotation.ToMatrix();
	TMatrix3 oldMatrixInverse;
	Matrix3Inverse(&oldMatrixInverse, oldMatrix.Get_Matrix3());

	TMatrix3 deltaRot = oldMatrixInverse * newMatrix;

	TRotation rot(deltaRot);

	TVector t = worldPos - oldMatrix.rl;

	MoveRelative(pObject, dynamicsTime, t, rot.angle != 0 ? &rot : 0, checkForCollisions);
}






bool TGO::RenderEnabled(IObject* pObject) // FUNCTION: SHH 0x10217bd0 // FUNCTION: SHH360 0x82317840
{
	if (pObject->Disabled() || pObject->m_waitingForDeletion)
		return false;
	if (pObject->Ghosted())
		return false;
	if (IStandard->base.pIF->pDynamicParams->conRenderOptions.idOnly)
		return pObject->id == IStandard->base.pIF->pDynamicParams->conRenderOptions.idOnly;
	bool bRender = true;
	bool bCheckMesh = false;
	switch (pObject->m_renderClassify)
	{

		break; // original quirk: unreachable break before first case (likely a disabled/commented case label)
	case 1:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.standardMeshes;
		bCheckMesh = true;
		break;
	case 2:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.skinnedMeshes;
		bCheckMesh = true;
		break;
	case 3:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.skinnedMeshes;
		bCheckMesh = true;
		break;
	case 4:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.instanceMeshes;
		bCheckMesh = true;
		break;
	case 5:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.particles;
		break;
	case 12:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.particleSynth;
		break;
	case 6:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.stripFX;
		break;
	}
	if (bRender && bCheckMesh)
	{
		TGMMeshSpec* pSpec;
		TGMMesh* pMesh;
		bRender = pObject->Mesh_Get(pSpec, pMesh);
	}
	return bRender;
}



















bool TGO::RenderHUDEnabled() // FUNCTION: SHH 0x10217da0 // Awaiting byte verification through the compile junction. // FUNCTION: SHH360 0x823179a0
{
	return IStandard->base.pIF->pDynamicParams->drawHUD != 0.0
		&& s_hudEnabled
		&& !static_cast<ILetterBox*>(ILetterBox::GetSingleton())->IsClosed();
}






void TGO::List_SortByDistance(TArray<IObject*>& dList, const TVector& location) // FUNCTION: SHH 0x10217e00 // FUNCTION: SHH360 0x8231d090
{
	TArray<float> dDist;
	for (int i = 0; i < dList.Length(); ++i)
	{
		float distSq = (dList[i]->Mtx_GetPosition() - location).LengthSquared();
		dDist.Add(distSq);
	}
	for (int i = 0; i < dList.Length() - 1; ++i)
	{
		for (int j = i + 1; j < dList.Length(); ++j)
		{
			if (dDist[i] > dDist[j])
			{
				IObject* pTemp = dList[i];
				dList[i] = dList[j];
				dList[j] = pTemp;

				float fTemp = dDist[i];
				dDist[i] = dDist[j];
				dDist[j] = fTemp;
			}
		}
	}
}





void TGO::List_GetNearObject(TArray<IInstancePtr<IObject> >& dList, const TProximity& proximity, TScriptDef* pScriptDef, bool includeChildren, unsigned int requiredManagerFlags, bool bIncludeGhosted) // FUNCTION: SHH 0x102180f0 // FUNCTION: SHH360 0x8231ea28
{
	s_dDummyList.Clear();
	IObject::Object_QueryList(s_dDummyList, pScriptDef, includeChildren);
	IObject** ppObj = s_dDummyList.Begin();
	int nCount = s_dDummyList.Length();
	if (requiredManagerFlags == 0xffffffff)
	{
		while (nCount)
		{
			if (!(*ppObj)->m_waitingForDeletion && !(*ppObj)->Disabled() && proximity.InProximity((*ppObj)->Mtx_GetPosition()) && (bIncludeGhosted || !(*ppObj)->Ghosted()))
				dList.Add(*ppObj);
			nCount--;
			ppObj++;
		}
	}
	else
	{
		while (nCount)
		{
			if (!(*ppObj)->m_waitingForDeletion && !(*ppObj)->Disabled() && ((*ppObj)->managerFlags & requiredManagerFlags) && proximity.InProximity((*ppObj)->Mtx_GetPosition()) && (bIncludeGhosted || !(*ppObj)->Ghosted()))
				dList.Add(*ppObj);
			nCount--;
			ppObj++;
		}
	}
}
















void TGO::List_GetNearObject(TArray<IObject*>& dList, const TProximity& proximity, TScriptDef* pScriptDef, bool includeChildren, unsigned int requiredManagerFlags, bool bIncludeGhosted) // FUNCTION: SHH 0x10218350 // FUNCTION: SHH360 0x8231d5a0
{
	s_dDummyList.Clear();
	IObject::Object_QueryList(s_dDummyList, pScriptDef, includeChildren);
	IObject** ppObj = s_dDummyList.Begin();
	int nCount = s_dDummyList.Length();
	if (requiredManagerFlags == 0xffffffff)
	{
		while (nCount)
		{
			if (!(*ppObj)->m_waitingForDeletion && !(*ppObj)->Disabled() && proximity.InProximity((*ppObj)->Mtx_GetPosition()) && (bIncludeGhosted || !(*ppObj)->Ghosted()))
				dList.Add(*ppObj);
			nCount--;
			ppObj++;
		}
	}
	else
	{
		while (nCount)
		{
			if (!(*ppObj)->m_waitingForDeletion && !(*ppObj)->Disabled() && ((*ppObj)->managerFlags & requiredManagerFlags) && proximity.InProximity((*ppObj)->Mtx_GetPosition()) && (bIncludeGhosted || !(*ppObj)->Ghosted()))
				dList.Add(*ppObj);
			nCount--;
			ppObj++;
		}
	}
}

void TGO::List_GetNearObject(TArray<IObject*>& dList, const TProximity& proximity, unsigned int managerFlag) // FUNCTION: SHH 0x102184d0 // FUNCTION: SHH360 0x8231d710
{
	IObject* const* pIter;
	const TArray<IObject*>& dGroup = gGame->m_pManagerObject->QueryGroup(managerFlag);
	int nCount;
	if (proximity.ignoreProximity)
	{
		for (int i = 0; i < dGroup.Length(); ++i)
		{
			IObject* pObj = dGroup[i];
			if (!pObj->m_waitingForDeletion && !pObj->Disabled() && !pObj->Ghosted())
				dList.Add(dGroup[i]);
		}
	}
	else
	{
		s_dDummyList.Clear();
		pIter = dGroup.Begin();
		nCount = dGroup.Length();
		while (nCount)
		{
			if (!(*pIter)->m_waitingForDeletion && !(*pIter)->Disabled() && proximity.InProximity((*pIter)->Mtx_GetPosition()) && !(*pIter)->Ghosted())
				dList.Add(*pIter);
			nCount--;
			pIter++;
		}
	}
}


























void TGO::List_GetTypeNames(TArray<TString>& dName, TTypeInfoPrim runTimeId, bool includeSlayerOnlyInstances) // FUNCTION: SHH 0x10218630 // FUNCTION: SHH360 0x8231ebd0
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(runTimeId);
	if (!pDef)
		return;
	TArray<TScriptDef*> dSearch;
	dSearch.Add(pDef);
	while (dSearch.Length())
	{
		TScriptDef* pPop = dSearch.Pop();
		if (includeSlayerOnlyInstances || pPop->GetDefaultInstance()->IsEditorType())
		{
			dName.Add(TString(pPop->m_szScript));
		}
		for (TScriptDef* pScan = pPop->m_pScriptDefChild; pScan; pScan = pScan->m_pScriptDefNextSibling)
		{
			dSearch.Add(pScan);
		}
	}
}


void TGO::List_GetTypeNames(TArray<const char*>& dName, TTypeInfoPrim runTimeId, bool includeSlayerOnlyInstances) // FUNCTION: SHH 0x10218760 // FUNCTION: SHH360 0x8231d8b8
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(runTimeId);
	if (!pDef)
		return;
	TArray<TScriptDef*> dSearch;
	dSearch.Add(pDef);
	while (dSearch.Length())
	{
		TScriptDef* pPop = dSearch.Pop();
		if (includeSlayerOnlyInstances || pPop->GetDefaultInstance()->IsEditorType())
		{
			dName.Add(pPop->m_szScript);
		}
		for (TScriptDef* pScan = pPop->m_pScriptDefChild; pScan; pScan = pScan->m_pScriptDefNextSibling)
		{
			dSearch.Add(pScan);
		}
	}
}

void TGO::List_GetAllObjects(TArray<IObject *>& dOutput) // FUNCTION: SHH 0x10218870 // FUNCTION: SHH360 0x8231ed48
{
	dOutput.Add(gGame->m_pManagerObject->QueryObjects());
}




void TGO::List_DeleteAllObjects(const char* pName) // FUNCTION: SHH 0x10218890 // FUNCTION: SHH360 0x82317a10
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(pName);
#ifdef _XBOX
	if (pDef)
	{
		for (IObject* pObject = pDef->m_pObjectFirst; pObject; pObject = pObject->m_pObjectNext)
		{
			pObject->Ghost();
			Object_Delete(pObject);
		}
	}
#endif
}


void TGO::UpdateTouchList(IObject* pObject) // FUNCTION: SHH 0x102188b0 // FUNCTION: SHH360 0x82317a78
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "UpdateTouchList"));

}


TTypeInfoPrim TGO::TypeIdFromString(const char* string) // FUNCTION: SHH 0x10218950 // FUNCTION: SHH360 0x82317ae8
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(string);
	if (!pDef)
	{
		return TTypeInfoPrim();
	}

	IInstance* pInstance = pDef->GetDefaultInstance();
	if (!pInstance)
	{
		return TTypeInfoPrim();
	}

	return pInstance->GetTypeInfo();
}




















































































void TGO::MakeNoise(IObject* pNoiseMaker, const TVector& location, const float volume, EAIStimulusType eStimType, unsigned int nDetectionFlags) // FUNCTION: SHH 0x102189c0 // FUNCTION: SHH360 0x82319568
{
	if (IStandard->base.pIF->pDynamicParams->noMakeNoise)
		return;

	unsigned int hSource = pNoiseMaker ? pNoiseMaker->GetID() : 0;
	TAIStimulusRecordCreateStruct createStruct(eStimType, location, hSource);
	createStruct.m_hStimulusTarget = hSource;
	createStruct.m_hStimulusSource = hSource;
	createStruct.m_fRadiusScalar = volume * 0.01f;
	createStruct.m_dwDynamicPosFlags = 0;
	createStruct.m_dwDetectionFlags = nDetectionFlags;
	unsigned int id = TAIMgr::GetStimulusMgr()->RegisterStimulus(createStruct);
	float fRadius = 1200.0f;
	TAIDB_StimulusRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetStimulusRecord(eStimType);
	if (pRecord)
		fRadius = pRecord->fDistance;
	fRadius *= volume * 0.01f;
	float fRadiusSq = fRadius * fRadius;
	TEventParams_HearNoise params;
	params.m_location = location;
	params.m_noiseMaker = pNoiseMaker;
	params.m_eStimType = eStimType;
	params.m_volume = volume;
}











void TGO::SetEditorInterface(TGO_Editor* pInterface) // FUNCTION: SHH 0x10218b50 // FUNCTION: SHH360 0x82317b68
{
	s_pEditor = pInterface;
}


TGO_Editor* TGO::GetEditorInterface() // FUNCTION: SHH 0x10218b60 // FUNCTION: SHH360 0x82317b78
{
	return s_pEditor;
}






unsigned int TGO::AddNewTriggerEvent(const TTriggerInfo& aInfo) // FUNCTION: SHH 0x10218b70 // FUNCTION: SHH360 0x82317b88
{
	if (IStandard->base.pIF->pStaticParams)
		return TConsoleDebugDisplayTrigger::AddNewTriggerEvent(aInfo);
	return 0;

}











bool TGO::GetButton(unsigned char com, unsigned char is, bool debounce) // FUNCTION: SHH 0x10218ba0
{
	if (is >= INPUT_STREAM_COUNT)
		is = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);

	const TCommandState& state = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(is, com, false, 0);

	if (state.m_Info.m_on)
	{
		if (debounce)
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(is, com, true);

		return true;
	}

	return false;
}



float TGO::GetControl(unsigned char com, unsigned char is) // FUNCTION: SHH 0x10218c20
{
	if (is >= INPUT_STREAM_COUNT)
		is = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);

	const TCommandState& state = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(is, com, false, 0);
	return state.m_Info.m_value;
}







void TGO::SceneShutdown() // FUNCTION: SHH 0x10218c70 // FUNCTION: SHH360 0x82317cb0
{



	s_nRunningDirectorCount = 0;
}




void TGO::PostRender() // FUNCTION: SHH 0x10218c80 // FUNCTION: SHH360 0x8231f158
{
	bool bDebugRender = false;
	int countLine = (reinterpret_cast<unsigned char*>(&IStandard->base.pIF->pDynamicParams->drawDebug.dummyAlwaysLast) - reinterpret_cast<unsigned char*>(&IStandard->base.pIF->pDynamicParams->drawDebug)) + 1;
	unsigned char* pCompare = reinterpret_cast<unsigned char*>(&IStandard->base.pIF->pDynamicParams->drawDebug);
	while (countLine)
	{
		if (*pCompare++)
		{
			bDebugRender = true;
			break;
		}
		countLine--;
	}
	if (bDebugRender)
	{
		TArray<IObject*> dSrcObject = gGame->m_pManagerObject->QueryGroup(8);
		for (int i = 0; i < dSrcObject.Length(); ++i)
		{
			IObject* pObject = dSrcObject.At(i);
			if (pObject->Ghosted())
				continue;
			IStandard->base.pIF->SetCrashInfo(CRASH_POSTRENDER, pObject->GetScriptName(), pObject->id);
			unsigned __int64 clocks = TTimerManager::GetClocks();
			pObject->Render_Debug(IStandard->base.pIF->pDynamicParams->drawDebug);
			if (!gGame->m_pManagerTime->IsFrozen())
				pObject->GetScriptDef()->m_renderProfile.Accum(TTimerManager::ConvertClocksToMs(TTimerManager::GetClocks() - clocks) * 1000.0f, pObject->id);
			IStandard->base.pIF->SetCrashInfo(CRASH_UNDEFINED, "", 0);
		}
	}
	if (IStandard->base.pIF->pDynamicParams->showAwakeCharacters)
		RenderAwakeCharacters();
}




















void TGO::RenderCollisionInfo() // FUNCTION: SHH 0x10218f50 // FUNCTION: SHH360 0x82317cc0
{
}


void TGO::RenderAwakeCharacters() // FUNCTION: SHH 0x10218f60 // FUNCTION: SHH360 0x8231da28
{
	TArray<ICharacter*> dCharacter;
	List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dCharacter), TProximity(), ICharacter::GetClassScriptDef(), true, 0xFFFFFFFF, false);
	TMatrix4 mat(true);
	for (int i = 0; i < dCharacter.Length(); ++i)
	{
		ICharacter* pChar = dCharacter[i];
		if (pChar->m_health.isDead)
			continue;
		float percent = 1.0f;
		float radius = static_cast<float>(pChar->pBaseInformation->m_characterBoundDefaultRadius);
		float height = static_cast<float>(pChar->pBaseInformation->m_characterBoundDefaultHeight);
		mat.rl = pChar->m_matrix.rl;
		mat.rl.y += height * 0.5f;
		TRnd3DPrim::Box(mat, radius * 2.0f, height, radius * 2.0f, TRGBA(1.0f, 1.0f, 1.0f, percent), true, true, -1);
	}
	if (GetPlayer())
	{
		TArray<TVector> dVector;
		for (int i = 0; i < dCharacter.Length(); ++i)
		{
			ICharacter* pChar = dCharacter[i];
			if (pChar->m_health.isDead)
				continue;
			float percent = 1.0f;
			dVector.Clear();
			dVector.Add(GetPlayer()->Mtx_GetPosition());
			dVector.Add(pChar->m_matrix.rl + RandNormal());
			TRGBA color(1.0f, 1.0f, 1.0f, percent);
			if (pChar->m_sleepData.Asleep())
				color.Set(1.0f, 0.0f, 1.0f, 0.0f);
			TRnd3DPrim::List(m4Identity, dVector, CONTEXTPRIM_LINELIST, color, 0.0f, true, -1);
		}
	}
}







THash<IObject *>* TGO::HashedInstances() // FUNCTION: SHH 0x10219410 // FUNCTION: SHH360 0x82317cc8
{
	if (gGame->m_pManagerObject)
		return gGame->m_pManagerObject->HashedInstances();
	return 0;
}

void TGO::AppendLanguageString(TString& strFile) // FUNCTION: SHH 0x10219440 // FUNCTION: SHH360 0x82317cf0
{
	if (IStandard->base.pIF)
		strFile.Append(IStandard->base.pIF->pLanguageString);
}








bool TGO::ParseXMLFile(const TFileName& xmlFileName, TSaxXMLHandlerInterface* pParseHandler) // FUNCTION: SHH 0x102194b0 // FUNCTION: SHH360 0x82317d50
{
	TTextReaderParams textReaderParams("", "", "", "#");
	textReaderParams.bLeaveNewLinesInBuffer = true;

	TTextReader* pReader = IEngine()->pRes->Lock_Ext(xmlFileName, RESOURCETYPE_XML, 0, textReaderParams);
	ASSERTMSG(pReader != NULL, TErrorString("Failed in locking resource %s required to parse xml file", xmlFileName.GetFilePath()));

	if (!pReader)
	{
		return false;
	}
	TSaxParserInterface* pParser = TSaxParser::CreateParser(SAX_PARSIFAL);
	bool parsed = pParser->Parse(pParseHandler, pReader);
	IEngine()->pRes->Unlock(pReader);
	TSaxParser::DestroyParser(pParser);
	return parsed;
}










// FUNCTION: SHH 0x1021c9f0 ?Add@?$TArray@PAUTString@@@@QAEHABQAUTString@@@Z // FUNCTION: SHH360 0x8231bd20
// FUNCTION: SHH 0x1021cb50 ??0?$TArray@PAUIObject@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8231ed60
// FUNCTION: SHH 0x1021cc20 ?Pop@?$TArray@M@@QAEMXZ // FUNCTION: SHH360 0x8231b428
// FUNCTION: SHH 0x1021cd10 ?Add@?$TArray@USaveState@@@@QAEHABUSaveState@@@Z // FUNCTION: SHH360 0x8231df58
// FUNCTION: SHH 0x1021ce60 ??0?$TArray@PAUTScriptDef@@@@QAE@XZ
// FUNCTION: SHH 0x1021cee0 ?Pop@?$TArray@PAUTScriptDef@@@@QAEPAUTScriptDef@@XZ // FUNCTION: SHH360 0x8231b478
// FUNCTION: SHH 0x1021cf40 ?Remove@?$TArray@PAUTString@@@@QAE_NH@Z // FUNCTION: SHH360 0x8231ac60
// FUNCTION: SHH 0x1021cfb0 ?Idx@?$TArray@PAUTString@@@@QBEHABQAUTString@@@Z // FUNCTION: SHH360 0x823181a0
// FUNCTION: SHH 0x1021d010 ?Expand@?$TArray@PAUTString@@@@AAEXH@Z // FUNCTION: SHH360 0x8231b4c0
// FUNCTION: SHH 0x1021d0b0 ?MoveToNewBuffer@?$TArray@PAUTString@@@@AAEXXZ // FUNCTION: SHH360 0x8231acc0
// FUNCTION: SHH 0x1021d160 ?At@?$TArray@PAUIObject@@@@QBEABQAUIObject@@H@Z // FUNCTION: SHH360 0x823181e8
// FUNCTION: SHH 0x1021d250 ?Remove@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAE_NH@Z // FUNCTION: SHH360 0x8231b568
// FUNCTION: SHH 0x1021d350 ?At@?$TArray@USaveState@@@@QAEAAUSaveState@@H@Z // FUNCTION: SHH360 0x823182d8
// FUNCTION: SHH 0x1021d440 ?Erase@?$TArray@USaveState@@@@QAEXPAUSaveState@@0@Z // FUNCTION: SHH360 0x8231ad50
// FUNCTION: SHH 0x1021d540 ?Expand@?$TArray@USaveState@@@@AAEXH@Z // FUNCTION: SHH360 0x8231bf28
// FUNCTION: SHH 0x1021d5e0 ?MoveToNewBuffer@?$TArray@USaveState@@@@AAEXXZ // FUNCTION: SHH360 0x8231b660
// FUNCTION: SHH 0x1021d6b0 ?At@?$TArray@UTWorldTraceOutput@tests@physics@@@@QAEAAUTWorldTraceOutput@tests@physics@@H@Z // FUNCTION: SHH360 0x82318360
// FUNCTION: SHH 0x1021d7a0 ?Erase@?$TArray@PAUTString@@@@QAEXPAPAUTString@@0@Z // FUNCTION: SHH360 0x823199e8
// FUNCTION: SHH 0x1021d880 ?SetAllocLength@?$TArray@PAUTString@@@@QAEXH@Z // FUNCTION: SHH360 0x8231ae18
// FUNCTION: SHH 0x1021da30 ?Allocate@?$TArray@PAUTString@@@@CAPAPAUTString@@H@Z // FUNCTION: SHH360 0x823183f0
// FUNCTION: SHH 0x1021da80 ?SetAllocLength@?$TArray@USaveState@@@@QAEXH@Z // FUNCTION: SHH360 0x8231b848
// FUNCTION: SHH 0x1021dca0 ?Allocate@?$TArray@USaveState@@@@CAPAUSaveState@@H@Z // FUNCTION: SHH360 0x82318440
// FUNCTION: SHH 0x1021dcf0 ??0?$TArray@USaveState@@@@QAE@XZ // FUNCTION: SHH360 0x823180d0
// FUNCTION: SHH 0x1021dd70 ?OnHeapSwitch@?$TArray@USaveState@@@@UAEXXZ // FUNCTION: SHH360 0x82318128
// FUNCTION: SHH 0x1021ddb0 ?OnHeapReset@?$TArray@USaveState@@@@UAEXXZ // FUNCTION: SHH360 0x8231aba8
// FUNCTION: SHH 0x1021de90 ??_G?$TArray@USaveState@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8231ac10
// FUNCTION: SHH 0x1021ded0 ??1?$TArray@USaveState@@@@UAE@XZ // FUNCTION: SHH360 0x8231ab30

template int TArray<TString*>::Add(TString* const&);
template TArray<IObject*>::TArray(TArray<IObject*> const&);
template float TArray<float>::Pop();
template int TArray<SaveState>::Add(SaveState const&);
template TArray<TScriptDef*>::TArray();
template TScriptDef* TArray<TScriptDef*>::Pop();
template bool TArray<TString*>::Remove(int);
template int TArray<TString*>::Idx(TString* const&)const ;
template void TArray<TString*>::Expand(int);
template void TArray<TString*>::MoveToNewBuffer();
template IObject* const& TArray<IObject*>::At(int)const ;
template bool TArray<IInstancePtr<IObject> >::Remove(int);
template SaveState& TArray<SaveState>::At(int);
template void TArray<SaveState>::Erase(SaveState*, SaveState*);
template void TArray<SaveState>::Expand(int);
template void TArray<SaveState>::MoveToNewBuffer();
template physics::tests::TWorldTraceOutput& TArray<physics::tests::TWorldTraceOutput>::At(int);
template void TArray<TString*>::Erase(TString**, TString**);
template void TArray<TString*>::SetAllocLength(int);
template TString** TArray<TString*>::Allocate(int);
template void TArray<SaveState>::SetAllocLength(int);
template SaveState* TArray<SaveState>::Allocate(int);
template TArray<SaveState>::TArray();
template void TArray<SaveState>::OnHeapSwitch();
template void TArray<SaveState>::OnHeapReset();
template TArray<SaveState>::~TArray();

// FUNCTION: SHH 0x1021cc80 ?Contains@?$TArray@U?$IInstancePtr@UIObject@@@@@@QBE_NABU?$IInstancePtr@UIObject@@@@@Z // FUNCTION: SHH360 0x82319888
template bool TArray<IInstancePtr<IObject> >::Contains(IInstancePtr<IObject> const&)const ;
// FUNCTION: SHH 0x1021d2c0 ?Idx@?$TArray@U?$IInstancePtr@UIObject@@@@@@QBEHABU?$IInstancePtr@UIObject@@@@@Z // FUNCTION: SHH360 0x82319968
template int TArray<IInstancePtr<IObject> >::Idx(IInstancePtr<IObject> const&)const ;
// FUNCTION: SHH 0x1021b730 ??8TRGBA@@QBE_NABU0@@Z

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82315078 ??0TVectorP@@QAA@XZ
// FUNCTION: SHH360 0x82315080 ??0TVectorP@@QAA@MMM@Z
// FUNCTION: SHH360 0x82315090 ?LengthHorizSquared@TVector@@QBAMXZ
// FUNCTION: SHH360 0x823152d8 ??0TAxisAngle@@QAA@ABUTVector@@M@Z
// FUNCTION: SHH360 0x823152f8 ??0TRotation@@QAA@XZ
// FUNCTION: SHH360 0x82315320 ??0TRotation@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x823154a0 ?Game@TEInterface@@QAAPAUTGameManager@@XZ
// FUNCTION: SHH360 0x823154a8 ?SetPlayerTransform@IInstance@@SAXPBUTMatrix4@@@Z
// FUNCTION: SHH360 0x823154b8 ?GetDetailedReaction@TGameInterface@@QAAAAUTReactionDescDetailed@@XZ
// FUNCTION: SHH360 0x823154c0 ?Accum@TTimeProfile@TScriptDef@@QAAXMH@Z
// FUNCTION: SHH360 0x823154f0 ??0SaveState@@QAA@_N000@Z
// FUNCTION: SHH360 0x82315630 ??0TRFNormal@@QAA@XZ
// FUNCTION: SHH360 0x82315650 ?SetNextIndex@TParticle@@QAAXG@Z
// FUNCTION: SHH360 0x82315668 ?WasLastCutsceneSkipped@ICutscene@@SA_NXZ
// FUNCTION: SHH360 0x82315678 ?GetTrueElapsed@TManager_Time@@QAAMXZ
// FUNCTION: SHH360 0x82315680 ?GetModifiedElapsed@TManager_Time@@QAAMXZ
// FUNCTION: SHH360 0x82315688 ?IsDebugTimeStepped@TManager_Time@@QAA_NXZ
// FUNCTION: SHH360 0x82315690 ?TimeScaleSetOneTick@TManager_Time@@QAAXM@Z
// FUNCTION: SHH360 0x823156a0 ?HashedInstances@TManager_Object@@QAAPAU?$THash@PAUIObject@@@@XZ
// FUNCTION: SHH360 0x823156a8 ?GetCurrentParameterList@TGameManager@@SAAAU?$TArray@UTString@@@@XZ
// FUNCTION: SHH360 0x823156b8 ??0TAttackCollisionBoneData@@QAA@XZ
// FUNCTION: SHH360 0x823156c8 ?Set@TAttackCollisionBoneData@@QAAXPAUTRegisterCapsule@@0@Z
// FUNCTION: SHH360 0x823156d8 ?SetNextIndex@TMatrix4Data@TMatrix4List@@QAAXH@Z
// FUNCTION: SHH360 0x823156e0 ?GetPoolPointerMgr@TMatrix4List@@SAPAU?$TParticlePool@UTMatrix4Data@TMatrix4List@@@@XZ
// FUNCTION: SHH360 0x82315850 ??_GTFontManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x823168c8 ??0TPropertyGroupInterface@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x823168d8 ??4TPropertyGroupInterface@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82317b60 ??0TEventParams_HearNoise@@QAA@XZ
// FUNCTION: SHH360 0x82317f38 ??0TFXParticleBasic@@QAA@XZ
// FUNCTION: SHH360 0x82317f98 ??0TMatrix4Data@TMatrix4List@@QAA@XZ
// FUNCTION: SHH360 0x82318078 ??0?$IInstancePtr@UIObject@@@@QAA@PAUIObject@@@Z
// FUNCTION: SHH360 0x82318148 ?Length@?$TArray@USaveState@@@@QBAHXZ
// FUNCTION: SHH360 0x82318150 ?End@?$TArray@USaveState@@@@QAAPAUSaveState@@XZ
// FUNCTION: SHH360 0x82318168 ?Length@?$TArray@UTWorldTraceOutput@tests@physics@@@@QBAHXZ
// FUNCTION: SHH360 0x82318170 ?IsPtrType@?$type_utils@PAUTString@@@@SA_NXZ
// FUNCTION: SHH360 0x82318178 ?IsInGlobalHeap@?$type_utils@PAUTString@@@@SA_NPBUTString@@@Z
// FUNCTION: SHH360 0x82318180 ?IsPtrType@?$type_utils@U?$IInstancePtr@UIObject@@@@@@SA_NXZ
// FUNCTION: SHH360 0x82318188 ?IsInGlobalHeap@?$type_utils@U?$IInstancePtr@UIObject@@@@@@SA_NABU?$IInstancePtr@UIObject@@@@@Z
// FUNCTION: SHH360 0x82318190 ?IsPtrType@?$type_utils@USaveState@@@@SA_NXZ
// FUNCTION: SHH360 0x82318198 ?IsInGlobalHeap@?$type_utils@USaveState@@@@SA_NABUSaveState@@@Z
// FUNCTION: SHH360 0x82318270 ??0?$IInstancePtr@UIObject@@@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82318280 ??$?8UIObject@@U0@@@YA_NABU?$IInstancePtr@UIObject@@@@0@Z
// FUNCTION: SHH360 0x823182d0 ?Begin@?$TArray@USaveState@@@@QAAPAUSaveState@@XZ
// FUNCTION: SHH360 0x82318418 ?Allocate@?$TArray@U?$IInstancePtr@UIObject@@@@@@CAPAU?$IInstancePtr@UIObject@@@@H@Z
// FUNCTION: SHH360 0x82318468 ??$DestroyOpt@PAUSaveState@@@detail@opt@@YAXPAUSaveState@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82318470 ??$UninitializedCopyOpt@PAPAUTString@@PAPAU1@@detail@opt@@YAXPAPAUTString@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82318498 ??4?$IInstancePtr@UIObject@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x823184a8 ??$MoveOpt@PAUTString@@@detail@opt@@YAXPAPAUTString@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x823184c8 ??$placement_new@U?$IInstancePtr@UIObject@@@@U1@@@YAPAU?$IInstancePtr@UIObject@@@@PAXABU0@@Z
// FUNCTION: SHH360 0x823184e8 ??$placement_new@USaveState@@U1@@@YAPAUSaveState@@PAXABU0@@Z
// FUNCTION: SHH360 0x82318548 ??0TWorldTraceOutput@tests@physics@@QAA@XZ
// FUNCTION: SHH360 0x82318a88 ??0TGHealth@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82318ab0 ??4TGHealth@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82319680 ??1?$TParticlePool@UTFXParticleBasic@@@@QAA@XZ
// FUNCTION: SHH360 0x82319880 ??A?$TArray@PAUIObject@@@@QBAABQAUIObject@@H@Z
// FUNCTION: SHH360 0x82319900 ??B?$IInstancePtr@UIObject@@@@QBAPAUIObject@@XZ
// FUNCTION: SHH360 0x82319908 ??C?$IInstancePtr@UIObject@@@@QBAPAUIObject@@XZ
// FUNCTION: SHH360 0x82319910 ?Back@?$TArray@USaveState@@@@QAAAAUSaveState@@XZ
// FUNCTION: SHH360 0x82319920 ??A?$TArray@UTWorldTraceOutput@tests@physics@@@@QAAAAUTWorldTraceOutput@tests@physics@@H@Z
// FUNCTION: SHH360 0x82319928 ??$?8UIObject@@@@YA_NABU?$IInstancePtr@UIObject@@@@PAUIObject@@@Z
// FUNCTION: SHH360 0x823199e0 ??$Destroy@PAUSaveState@@@opt@@YAXPAUSaveState@@0@Z
// FUNCTION: SHH360 0x82319a90 ??$UninitializedCopy@PAPAUTString@@PAPAU1@@opt@@YAXPAPAUTString@@00@Z
// FUNCTION: SHH360 0x82319ab8 ??$Move@PAPAUTString@@PAPAU1@@opt@@YAXPAPAUTString@@00@Z
// FUNCTION: SHH360 0x82319ad8 ??$UninitializedCopyOpt@PAU?$IInstancePtr@UIObject@@@@PAU1@@detail@opt@@YAXPAU?$IInstancePtr@UIObject@@@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82319b08 ??$UninitializedCopyOpt@PAUSaveState@@PAU1@@detail@opt@@YAXPAUSaveState@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82319b50 ??$MoveOpt@PAU?$IInstancePtr@UIObject@@@@PAU1@@detail@opt@@YAXPAU?$IInstancePtr@UIObject@@@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82319b80 ??$MoveOpt@PAUSaveState@@PAU1@@detail@opt@@YAXPAUSaveState@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82319bc8 ?Normal@@YA?AUTVector@@ABU1@@Z
// FUNCTION: SHH360 0x82319c28 ?InitPool@TMatrix4List@@SA_NG@Z
// FUNCTION: SHH360 0x8231aab0 ??0?$TParticlePool@UTFXParticleBasic@@@@QAA@H@Z
// FUNCTION: SHH360 0x8231aae8 ?Clear@?$TArray@UTVector@@@@QAAXXZ
// FUNCTION: SHH360 0x8231af30 ?Erase@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAAXPAU?$IInstancePtr@UIObject@@@@0@Z
// FUNCTION: SHH360 0x8231afd8 ??$UninitializedCopy@PAU?$IInstancePtr@UIObject@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIObject@@@@00@Z
// FUNCTION: SHH360 0x8231b008 ??$UninitializedCopy@PAUSaveState@@PAU1@@opt@@YAXPAUSaveState@@00@Z
// FUNCTION: SHH360 0x8231b058 ??$Move@PAU?$IInstancePtr@UIObject@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIObject@@@@00@Z
// FUNCTION: SHH360 0x8231b088 ??$Move@PAUSaveState@@PAU1@@opt@@YAXPAUSaveState@@00@Z
// FUNCTION: SHH360 0x8231b338 ?RemoveItem@?$TArray@PAUTString@@@@QAA_NABQAUTString@@@Z
// FUNCTION: SHH360 0x8231b3c8 ?Remove@?$TArray@H@@QAA_NH@Z
// FUNCTION: SHH360 0x8231b470 ?Erase@?$TArray@USaveState@@@@QAAXPAUSaveState@@@Z
// FUNCTION: SHH360 0x8231b5c8 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIObject@@@@@@AAAXXZ
// FUNCTION: SHH360 0x8231b710 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAAXH@Z
// FUNCTION: SHH360 0x8231be08 ?RemoveItem@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAA_NABU?$IInstancePtr@UIObject@@@@@Z
// FUNCTION: SHH360 0x8231be80 ?Expand@?$TArray@U?$IInstancePtr@UIObject@@@@@@AAAXH@Z
// FUNCTION: SHH360 0x8231dea0 ?Add@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAAHABU?$IInstancePtr@UIObject@@@@@Z

// FUNCTION: SHH360 0x8318d3e8 static ??__E?s_dDummyList@TGO@@1U?$TArray@PAUIObject@@@@A@@YAXXZ
// FUNCTION: SHH360 0x8318d458 static ??__E?s_MasterParticleList@TGO@@0U?$TParticlePool@UTFXParticleBasic@@@@A@@YAXXZ
// FUNCTION: SHH360 0x8318d468 static ??__E?s_saveStates@TGO@@1U?$TArray@USaveState@@@@A@@YAXXZ
// FUNCTION: SHH360 0x832ddef8 static ??__F?s_MasterParticleList@TGO@@0U?$TParticlePool@UTFXParticleBasic@@@@A@@YAXXZ
// FUNCTION: SHH360 0x832ddf60 static ??__F?s_saveStates@TGO@@1U?$TArray@USaveState@@@@A@@YAXXZ
// FUNCTION: SHH360 0x832ddf70 static ??__FvalidationList@?BH@??MoveRelative@TGO@@SAXPAUIObject@@MABUTVector@@PBUTRotation@@_N@Z@YAXXZ
