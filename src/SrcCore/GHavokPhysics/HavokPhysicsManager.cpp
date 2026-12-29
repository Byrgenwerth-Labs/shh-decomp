#include <GOPhysics.h>
#ifdef _XBOX
#include <StdHash.h>
#endif
#include "HavokPhysicsManager.h"
#include "HavokWorld.h"
#include "../../Slayer/Tools/HavokTools/HavokSystem.h"
#include "../../Slayer/Tools/HavokTools/HavokSerialization.h"
#include "../../Slayer/Engine/EAnimation/HavokAnimationAPI.h"
#include "../GCore/GObjects/GPhysicsData.h"
#include "StdDynArray.hpp"
#include "HavokCollisionTests.h"
#include "HavokPhantom.h"
#include "IObject.h"
#include "../GCore/GObjects/GO.h"
#include "StdMem_Track.h"
#include "HavokCollisionSystem.h"
// include: c:\slayer\PC\SrcCore\GCore
#include "HavokRigidBody.h"
#include "HavokCharacterPhysics.h"
#include "HavokDebugger.h"
#include "../../Slayer/Tools/HavokTools/HavokTimers.h"
// cwd-x360: SrcCore\GHavokPhysics
// include-x360: ..\GCore
// include-x360: ..\..\Slayer\standard


void physics::TPhysicsManager::Initialize() // FUNCTION: SHH 0x10f94a50 // FUNCTION: SHH360 0x829c2998
{
	if (!m_instance)
		m_instance = new TPhysicsManager;
}



void physics::TPhysicsManager::Uninitialize() // FUNCTION: SHH 0x10f94ae0 // FUNCTION: SHH360 0x829c2af0
{
	if (m_instance)
	{
		delete m_instance;
		m_instance = 0;
	}
}







physics::TPhysicsManager::TPhysicsManager() // FUNCTION: SHH 0x10f94b40 // FUNCTION: SHH360 0x829c2658
	: m_simulationActive(true), m_tickCount(0), m_elapsed(0.0f), m_world(0), m_debugger(0), m_numEntities(0)
{
	InitializeBaseSystem();
	SetAllocationMark(4);
	m_instanceTable.SetDivisor(2717);
	ClearAllocationMark();
}
physics::TPhysicsManager::~TPhysicsManager() // FUNCTION: SHH 0x10f94d30 // FUNCTION: SHH360 0x829c2750
{
	if (TGO::RunningEditor())
		return;

	DestroyWorld();
	ReleaseBaseSystem();
}






void physics::TPhysicsManager::CreateWorld() // FUNCTION: SHH 0x10f94dd0 // FUNCTION: SHH360 0x829c1128
{	SetAllocationMark(4);
	m_world = new TWorld;

	if (!TGO::RunningEditor())
		m_debugger = new TVisualDebugger(m_world->GetHavokWorld());

	ClearAllocationMark();
}


void physics::TPhysicsManager::DestroyWorld() // FUNCTION: SHH 0x10f94ed0 // FUNCTION: SHH360 0x829c18c0
{
	delete m_debugger;
	m_debugger = 0;
	delete m_world;
	m_world = 0;
}


void physics::TPhysicsManager::OnMapUnload() // FUNCTION: SHH 0x10f94f80 // FUNCTION: SHH360 0x829c1280
{
	m_world->Cleanup();
	ResetLoader();
	HavokAnimationAPI::OnMapUnload();
	tests::OnMapUnload();
}

void physics::TPhysicsManager::SetLowMemoryCallback(void (*callback)()) // FUNCTION: SHH 0x10f94fb0 // FUNCTION: SHH360 0x829c12b0
{
	physics::SetLowMemoryCallback(callback);
}

void physics::TPhysicsManager::StartSimulation() // FUNCTION: SHH 0x10f94fd0 // FUNCTION: SHH360 0x829c12b8
{
	m_simulationActive = true;
}

void physics::TPhysicsManager::StepSimulation(float elapsed) { // FUNCTION: SHH 0x10f94ff0 // FUNCTION: SHH360 0x829c2228
	ASSERT(m_world);

	++m_tickCount;

	if (!m_simulationActive || m_tickCount <= 4 || elapsed == 0.0)
		return;

	m_elapsed = elapsed;

	if (m_debugger)
		m_debugger->BeginFrame();

	SetAllocationMark(13);
	PreStepSimulation(m_elapsed);

	HAVOK_PUSH_TIMER("WorldSimulation");
	m_world->Tick(m_elapsed);
	HAVOK_POP_TIMER();

	PostStepSimulation(m_elapsed);
	ClearAllocationMark();
}


void physics::TPhysicsManager::EndFrame(float elapsed) // FUNCTION: SHH 0x10f95100 // FUNCTION: SHH360 0x829c12c8
{	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_HAVOK);
	HAVOK_PUSH_TIMER("Debugger");
	if (m_debugger)
		m_debugger->EndFrame(elapsed);
	HAVOK_POP_TIMER();
	TTimerManager::PopGroup(TIMERCAT_HAVOK);
}


void physics::TPhysicsManager::RenderDebug(int eRenderFlags) // FUNCTION: SHH 0x10f95170 // FUNCTION: SHH360 0x829c1358
{
	if (m_debugger)
		m_debugger->Render(eRenderFlags);
}

void physics::TPhysicsManager::DumpObjectsToLog() const // FUNCTION: SHH 0x10f951a0 // FUNCTION: SHH360 0x829c1920
{	Log("*** Objects registered with physics engine ***");
	Log("==============================");
	for (TEntityNode<TObjectInterface>* walk = m_entityList.GetNext(); walk; walk = walk->GetNext())
	{
		TObjectInterface* pObjectInterface = walk->GetEntityNodeData();
		IObject* inst = pObjectInterface->m_parent;
		const char* status = "active";
		if (inst->Ghosted())
			status = "ghosted";
		else if (inst->Disabled())
			status = "disabled";

		int proxies = pObjectInterface->m_characterProxy != 0 ? 1 : 0;
		int rigidBodies = pObjectInterface->m_rigidBodies.Length();
		int phantoms = pObjectInterface->m_phantoms.Length();

		Log(TString("%s_%d (%s) rigidbodies: %d, phantoms: %d, proxys: %d",
			inst->GetScriptName(), inst->GetID(), status, rigidBodies, phantoms, proxies));
	}
}

void physics::TPhysicsManager::PreStepSimulation(float elapsed) // FUNCTION: SHH 0x10f953a0 // FUNCTION: SHH360 0x829c1b28
{	if (elapsed == 0.0) return;
#ifdef _XBOX
	float invElapsed = (float)(1.0f / elapsed);
#else
	float invElapsed = (float)(1.0 / elapsed);
#endif
	HAVOK_PUSH_TIMER("PreStepSimulation");
	for (TEntityNode<TObjectInterface>* pNode = m_entityList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TObjectInterface* pEntity = pNode->GetEntityNodeData();
		pEntity->PreStepSimulation(invElapsed);
	}
	HAVOK_POP_TIMER();

	HAVOK_PUSH_TIMER("PreStep_RigidBodies");
	for (TEntityNode<TRigidBody>* pNode = m_PreStepRigidBodyList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TRigidBody* pBody = pNode->GetEntityNodeData();
		pBody->PreStep(invElapsed);
	}
	HAVOK_POP_TIMER();

	HAVOK_PUSH_TIMER("PreStep_Proxies");
	for (TEntityNode<TCharacterProxy>* pNode = m_proxyList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TCharacterProxy* pProxy = pNode->GetEntityNodeData();
		pProxy->PreStep(elapsed);
	}
	HAVOK_POP_TIMER();
}


void physics::TPhysicsManager::PostStepSimulation(float elapsed) // FUNCTION: SHH 0x10f95500 // FUNCTION: SHH360 0x829c1c48
{	if (elapsed == 0.0) return;


	HAVOK_PUSH_TIMER("PostStepSimulation");
	for (TEntityNode<TObjectInterface>* pNode = m_entityList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TObjectInterface* pEntity = pNode->GetEntityNodeData();
		pEntity->PostStepSimulation(elapsed);
	}
	HAVOK_POP_TIMER();

	HAVOK_PUSH_TIMER("PostStep_Phantoms");
	for (TEntityNode<TPhantom>* pNode = m_activePhantomList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TPhantom* pPhantom = pNode->GetEntityNodeData();
		pPhantom->PostStep(elapsed);
	}
	HAVOK_POP_TIMER();

	HAVOK_PUSH_TIMER("PostStep_RigidBodies");
	for (TEntityNode<TRigidBody>* pNode = m_PostStepRigidBodyList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TRigidBody* pBody = pNode->GetEntityNodeData();
		pBody->PostStep(elapsed);
	}
	HAVOK_POP_TIMER();

	HAVOK_PUSH_TIMER("PostStep_Proxies");
	for (TEntityNode<TCharacterProxy>* pNode = m_proxyList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TCharacterProxy* pProxy = pNode->GetEntityNodeData();
		pProxy->PostStep(elapsed);
	}
	HAVOK_POP_TIMER();
}


void physics::TPhysicsManager::RegisterEntity(physics::TRigidBody* rb) // FUNCTION: SHH 0x10f956a0 // FUNCTION: SHH360 0x829c27e8
{
	RegisterRep(rb);
}

void physics::TPhysicsManager::UnregisterEntity(physics::TRigidBody* rb) // FUNCTION: SHH 0x10f956c0 // FUNCTION: SHH360 0x829c2810
{
	UnregisterRep(rb);
}

void physics::TPhysicsManager::RegisterEntity(physics::TPhantom* phantom) // FUNCTION: SHH 0x10f956e0 // FUNCTION: SHH360 0x829c2820
{
	m_passivePhantomList.AddToList(phantom);
	RegisterRep(phantom);
}

void physics::TPhysicsManager::UnregisterEntity(physics::TPhantom* phantom) // FUNCTION: SHH 0x10f95730 // FUNCTION: SHH360 0x829c2898
{
	phantom->RemoveFromList();
	UnregisterRep(phantom);
}


void physics::TPhysicsManager::RegisterEntity(physics::TCharacterProxy* proxy) // FUNCTION: SHH 0x10f95760 // FUNCTION: SHH360 0x829c28d8
{
	RegisterRep(proxy);
}

void physics::TPhysicsManager::UnregisterEntity(physics::TCharacterProxy* proxy) // FUNCTION: SHH 0x10f95780 // FUNCTION: SHH360 0x829c2900
{
	UnregisterRep(proxy);
}

void physics::TPhysicsManager::RegisterRep(physics::TCollisionRep* rep) // FUNCTION: SHH 0x10f957a0 // FUNCTION: SHH360 0x829c2320
{
	static int nextId = 1;
	rep->m_id = nextId;
	++nextId;
	m_instanceTable.Insert(rep->m_id, rep);
}
void physics::TPhysicsManager::UnregisterRep(physics::TCollisionRep* rep) // FUNCTION: SHH 0x10f957e0 // FUNCTION: SHH360 0x829c2348
{
	m_instanceTable.Remove(rep->m_id);
}

void physics::TPhysicsManager::MoveToActiveList(physics::TPhantom* pPhantom) // FUNCTION: SHH 0x10f95810 // FUNCTION: SHH360 0x829c2358
{
	m_activePhantomList.AddToList(pPhantom);
}

void physics::TPhysicsManager::MoveToPassiveList(physics::TPhantom* pPhantom) // FUNCTION: SHH 0x10f95850 // FUNCTION: SHH360 0x829c2370
{
	m_passivePhantomList.AddToList(pPhantom);
}

void physics::TPhysicsManager::MoveToPreStepList(physics::TRigidBody* pBody) // FUNCTION: SHH 0x10f95890 // FUNCTION: SHH360 0x829c2388
{
	m_PreStepRigidBodyList.AddToList(&pBody->m_PreStepNode);
}

void physics::TPhysicsManager::MoveToPostStepList(physics::TRigidBody* pBody) // FUNCTION: SHH 0x10f958c0 // FUNCTION: SHH360 0x829c2398
{
	m_PostStepRigidBodyList.AddToList(&pBody->m_PostStepNode);
}

void physics::TPhysicsManager::MoveToActiveList(physics::TCharacterProxy* pProxy) // FUNCTION: SHH 0x10f958f0 // FUNCTION: SHH360 0x829c23a8
{
	m_proxyList.AddToList(pProxy);
}

void physics::TPhysicsManager::RemoveFromActiveList(physics::TCharacterProxy* pProxy) // FUNCTION: SHH 0x10f95930 // FUNCTION: SHH360 0x829c23c0
{
	pProxy->RemoveFromList();
}

physics::TCollisionRep* physics::TPhysicsManager::GetInstance(int id) // FUNCTION: SHH 0x10f95950 // FUNCTION: SHH360 0x829c2b48
{
	return m_instanceTable.Find(id);
}

void physics::TPhysicsManager::NotifyEntityAdded(physics::TObjectInterface* entity) // FUNCTION: SHH 0x10f95970 // FUNCTION: SHH360 0x829c23f8
{
	if (!entity->IsInList() && entity->RequiresSimulationUpdate())
	{
		AddEntity(entity);
	}
}



void physics::TPhysicsManager::NotifyEntityRemoved(physics::TObjectInterface* entity) // FUNCTION: SHH 0x10f959b0 // FUNCTION: SHH360 0x829c2468
{
	if (!entity->RequiresSimulationUpdate())
	{
		RemoveEntity(entity);
	}
}

void physics::TPhysicsManager::AddEntity(physics::TObjectInterface* entity) // FUNCTION: SHH 0x10f959e0 // FUNCTION: SHH360 0x829c1d98
{
	m_entityList.AddToList(entity);
	++m_numEntities;
}

void physics::TPhysicsManager::RemoveEntity(physics::TObjectInterface* entity) // FUNCTION: SHH 0x10f95a10 // FUNCTION: SHH360 0x829c1dd8
{
	entity->RemoveFromList();
	--m_numEntities;
}


// Compiler-generated in this object:


physics::TPhysicsManager* physics::TPhysicsManager::m_instance;


namespace physics { struct TObjectInterface; }

// FUNCTION: SHH 0x10f962f0 ??0?$TArray@PAUTObjectInterface@physics@@@@QAE@XZ // FUNCTION: SHH360 0x829c1508
// FUNCTION: SHH 0x10f96370 ??1?$TArray@PAUTObjectInterface@physics@@@@UAE@XZ // FUNCTION: SHH360 0x829c24e8
// FUNCTION: SHH 0x10f96460 ?OnHeapSwitch@?$TArray@PAUTObjectInterface@physics@@@@UAEXXZ // FUNCTION: SHH360 0x829c1560
// FUNCTION: SHH 0x10f964a0 ?OnHeapReset@?$TArray@PAUTObjectInterface@physics@@@@UAEXXZ // FUNCTION: SHH360 0x829c2560

template TArray<physics::TObjectInterface*>::TArray();
template TArray<physics::TObjectInterface*>::~TArray();
template void TArray<physics::TObjectInterface*>::OnHeapSwitch();
template void TArray<physics::TObjectInterface*>::OnHeapReset();
// FUNCTION: SHH 0x10f96970 ??_G?$TArray@PAUTObjectInterface@physics@@@@UAEPAXI@Z // FUNCTION: SHH360 0x829c2608

namespace physics { struct TCollisionRep; }

// FUNCTION: SHH 0x10f96560 ??1?$THash@PAUTCollisionRep@physics@@@@QAE@XZ // FUNCTION: SHH360 0x829c25c8
template THash<physics::TCollisionRep*>::~THash();
// FUNCTION: SHH 0x10f965b0 ?SetDivisor@?$THash@PAUTCollisionRep@physics@@@@QAEXI@Z // FUNCTION: SHH360 0x829c15a8
template void THash<physics::TCollisionRep*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10f96790 ?Insert@?$THash@PAUTCollisionRep@physics@@@@QAE_NIPAUTCollisionRep@physics@@@Z // FUNCTION: SHH360 0x829c2058
template bool THash<physics::TCollisionRep*>::Insert(unsigned int, physics::TCollisionRep*);
// FUNCTION: SHH 0x10f968b0 ?Remove@?$THash@PAUTCollisionRep@physics@@@@QAE_NI@Z // FUNCTION: SHH360 0x829c2108
template bool THash<physics::TCollisionRep*>::Remove(unsigned int);
// FUNCTION: SHH 0x10f96af0 ?FreeNode@?$THash@PAUTCollisionRep@physics@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x829c1750
template void THash<physics::TCollisionRep*>::FreeNode(THash<physics::TCollisionRep*>::THashNode*);
// FUNCTION: SHH 0x10f96b80 ?Clear@?$THash@PAUTCollisionRep@physics@@@@QAEXXZ // FUNCTION: SHH360 0x829c17f8
template void THash<physics::TCollisionRep*>::Clear();

// FUNCTION: SHH 0x10f95e30 ?RemoveFromList@?$TEntityNode@UTObjectInterface@physics@@@@QAEXXZ // FUNCTION: SHH360 0x829c1388
template void TEntityNode<physics::TObjectInterface>::RemoveFromList();
// FUNCTION: SHH 0x10f95eb0 ?AddToList@?$TEntityNode@UTObjectInterface@physics@@@@QAEXPAU1@@Z // FUNCTION: SHH360 0x829c13b8
template void TEntityNode<physics::TObjectInterface>::AddToList(TEntityNode<physics::TObjectInterface>*);
// FUNCTION: SHH 0x10f95f60 ?AddToList@?$TEntityNode@UTRigidBody@physics@@@@QAEXPAU1@@Z // FUNCTION: SHH360 0x829c1e18
template void TEntityNode<physics::TRigidBody>::AddToList(TEntityNode<physics::TRigidBody>*);
// FUNCTION: SHH 0x10f96010 ?RemoveFromList@?$TEntityNode@UTPhantom@physics@@@@QAEXXZ // FUNCTION: SHH360 0x829c1eb8
template void TEntityNode<physics::TPhantom>::RemoveFromList();
// FUNCTION: SHH 0x10f96090 ?AddToList@?$TEntityNode@UTPhantom@physics@@@@QAEXPAU1@@Z // FUNCTION: SHH360 0x829c1ee8
template void TEntityNode<physics::TPhantom>::AddToList(TEntityNode<physics::TPhantom>*);
// FUNCTION: SHH 0x10f96140 ?RemoveFromList@?$TEntityNode@UTCharacterProxy@physics@@@@QAEXXZ // FUNCTION: SHH360 0x829c1f88
template void TEntityNode<physics::TCharacterProxy>::RemoveFromList();
// FUNCTION: SHH 0x10f961c0 ?AddToList@?$TEntityNode@UTCharacterProxy@physics@@@@QAEXPAU1@@Z // FUNCTION: SHH360 0x829c1fb8
template void TEntityNode<physics::TCharacterProxy>::AddToList(TEntityNode<physics::TCharacterProxy>*);
// FUNCTION: SHH 0x10f96270 ?RemoveFromList@?$TEntityNode@UTRigidBody@physics@@@@QAEXXZ // FUNCTION: SHH360 0x829c14a8
template void TEntityNode<physics::TRigidBody>::RemoveFromList();
// FUNCTION: SHH 0x10f96820 ?Find@?$THash@PAUTCollisionRep@physics@@@@QAEPAUTCollisionRep@physics@@I@Z // FUNCTION: SHH360 0x829c2a60
template physics::TCollisionRep* THash<physics::TCollisionRep*>::Find(unsigned int);

// FUNCTION: SHH 0x10f969b0 ?FindItem@?$THash@PAUTCollisionRep@physics@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x829c2910
template THash<physics::TCollisionRep*>::iterator THash<physics::TCollisionRep*>::FindItem(unsigned int) const;
// FUNCTION: SHH 0x10f96a70 ?AllocNode@?$THash@PAUTCollisionRep@physics@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x829c1708
template THash<physics::TCollisionRep*>::THashNode* THash<physics::TCollisionRep*>::AllocNode();

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x829c11e0 ??_GTVisualDebugger@physics@@QAAPAXI@Z
// FUNCTION: SHH360 0x829c1230 ??_GTWorld@physics@@QAAPAXI@Z
// FUNCTION: SHH360 0x829c1458 ??0?$TEntityNode@UTRigidBody@physics@@@@QAA@XZ
// FUNCTION: SHH360 0x829c1470 ?GetNext@?$TEntityNode@UTRigidBody@physics@@@@QBAPAU1@XZ
// FUNCTION: SHH360 0x829c1478 ?GetEntityNodeData@?$TEntityNode@UTRigidBody@physics@@@@QBAPAUTRigidBody@physics@@XZ
// FUNCTION: SHH360 0x829c1480 ?GetNext@?$TEntityNode@UTPhantom@physics@@@@QBAPAU1@XZ
// FUNCTION: SHH360 0x829c1488 ?GetEntityNodeData@?$TEntityNode@UTPhantom@physics@@@@QBAPAUTPhantom@physics@@XZ
// FUNCTION: SHH360 0x829c1580 ??0?$THash@PAUTCollisionRep@physics@@@@QAA@XZ
// FUNCTION: SHH360 0x829c16d0 ??8iterator@?$THash@PAUTCollisionRep@physics@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x829c1700 ?Begin@?$TArray@PAUTObjectInterface@physics@@@@QAAPAPAUTObjectInterface@physics@@XZ
// FUNCTION: SHH360 0x829c17d8 ??0iterator@?$THash@PAUTCollisionRep@physics@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x829c17e8 ?Length@?$TArray@PAUTObjectInterface@physics@@@@QBAHXZ
// FUNCTION: SHH360 0x829c17f0 ??$DestroyOpt@PAPAUTObjectInterface@physics@@@detail@opt@@YAXPAPAUTObjectInterface@physics@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829c21c8 ?End@?$TArray@PAUTObjectInterface@physics@@@@QAAPAPAUTObjectInterface@physics@@XZ
// FUNCTION: SHH360 0x829c21e0 ??$Destroy@PAPAUTObjectInterface@physics@@@opt@@YAXPAPAUTObjectInterface@physics@@0@Z
// FUNCTION: SHH360 0x829c21e8 ?Purge@?$THash@PAUTCollisionRep@physics@@@@QAAXXZ
// FUNCTION: SHH360 0x829c2a10 ??_GTPhysicsManager@physics@@AAAPAXI@Z
