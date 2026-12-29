// cwd-x360: SrcCore\GCore
// include-x360: ..
#ifdef _XBOX
#include <GHavokPhysics\HavokPhysicsManager.h>
#include <GHavokPhysics\HavokCollisionSystem.h>
#else
#include <HavokPhysicsManager.h>
#include <HavokCollisionSystem.h>
#endif
#include "StdDynArray.hpp"
#include "GOPhysics.h"
#include "../GHavokPhysics/HavokWorld.h"
#include "../GHavokPhysics/HavokCollisionTests.h"
#include "../../Slayer/Engine/eGraphics/system/rndDeviceManager.h"
#include "IObject.h"
#include "StdMem_Track.h"
// include: c:\slayer\PC\SrcCore\GHavokPhysics
#include "../GHavokPhysics/HavokRigidBody.h"
#include "GObjects/GPhysicsInterface.h"
#include "../GHavokPhysics/HavokRigidBodyApi.h"
#include "../GHavokPhysics/HavokWorldApi.h"
#include "THavokRagdollManager.h"
#include "../GHavokPhysics/HavokRagdoll.h"
#include "../GHavokPhysics/HavokCharacterPhysics.h"
#include "GObjects/ICharacter.h"
#include "../GMesh/GMMesh.h"
#include "../GHavokPhysics/HavokCharacterProxyApi.h"
namespace physics { namespace sim { bool GetCharacterProxyVelocity(IObject* pObject, TVector& vVelocity); } }
static bool SimpleSceneRayTrace(const TVector& from, const TVector& to) // FUNCTION: SHH 0x102233b0 static SimpleSceneRayTrace // FUNCTION: SHH360 0x82321110 static SimpleSceneRayTrace
{
	physics::tests::TWorldTraceOutput output;
	return physics::tests::LineTrace(output, from, to, 1 << PHYSICS_CLASS_SCENE, 0);
}


void physics::InitPhysics(IObject* object, const physics::TObjectParams& params) // FUNCTION: SHH 0x10223190 // FUNCTION: SHH360 0x82320a30
{
	if (!object->m_physicsRep)
	{
		object->m_physicsRep = new TObjectInterface(object, params);
	}
}

void physics::ReleasePhysics(IObject* object) // FUNCTION: SHH 0x10223220 // FUNCTION: SHH360 0x82321198
{
	delete object->m_physicsRep;
	object->m_physicsRep = 0;
}



void physics::system::Init() // FUNCTION: SHH 0x10223280 // FUNCTION: SHH360 0x82320af8
{
	TPhysicsManager::Initialize();
}

void physics::system::UnInit() // FUNCTION: SHH 0x10223290 // FUNCTION: SHH360 0x82320b00
{
	TPhysicsManager::Uninitialize();
}

void physics::system::StartSimulation() // FUNCTION: SHH 0x102232a0 // FUNCTION: SHH360 0x82320b08
{
	TPhysicsManager::Instance()->StartSimulation();
}




void physics::world::PreCache(const TString& map) // FUNCTION: SHH 0x102232e0 // FUNCTION: SHH360 0x82320b60
{
	TPhysicsManager::Instance()->GetWorld()->PreCache(map);
}

void physics::world::Init(const TString& map) // FUNCTION: SHH 0x10223340 // FUNCTION: SHH360 0x823211f0
{
	TPhysicsManager::Instance()->GetWorld()->Init(map);
	TRndDeviceManager::SetRayTraceCallback(SimpleSceneRayTrace);
}


TVector physics::world::GetGravity() // FUNCTION: SHH 0x10223400 // FUNCTION: SHH360 0x82321268
{
	return ToSlayerVector(TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->getGravity());
}




physics::TRigidBody* physics::collision::CreateRigidBody(IObject* object, const physics::TRigidBodyProps& props, const physics::TShape& shape) // FUNCTION: SHH 0x10223470 // FUNCTION: SHH360 0x82320bc8
{
	return object->m_physicsRep->CreateRigidBody(props, shape);
}
physics::TPhantom* physics::collision::CreatePhantom(IObject* object, const physics::TPhantomProps& props, const physics::TShape& shape) // FUNCTION: SHH 0x10223490 // FUNCTION: SHH360 0x82320bd0
{
	return object->m_physicsRep->CreatePhantom(props, shape);
}


physics::TCharacterProxy* physics::collision::CreateCharacterProxy(IObject* object, const physics::TCharacterProxyProps& props) // FUNCTION: SHH 0x102234b0 // FUNCTION: SHH360 0x82320bd8
{
	return object->m_physicsRep->CreateCharacterProxy(props);
}












void physics::collision::DeletePhysicsEntity(physics::TCollisionRep* rep) // FUNCTION: SHH 0x102234d0 // FUNCTION: SHH360 0x82320be0
{

	rep->GetOwner()->GetPhysics()->DeleteCollision(rep);
}



void physics::sim::AllowInterEntityCollision(IObject* object, bool allow) // FUNCTION: SHH 0x10223500 // FUNCTION: SHH360 0x82320bf0
{
	if (!object || !object->m_physicsRep) return;
	object->m_physicsRep->AllowInterEntityCollision(allow);
}
void physics::sim::SetPostVelocityDelta(IObject* object, const TVector& linearDelta) // FUNCTION: SHH 0x10223540 // FUNCTION: SHH360 0x82320c10
{
	if (!object || !object->m_physicsRep) return;
	object->m_physicsRep->SetPostVelocityDelta(linearDelta);
}
void physics::sim::SetPostVelocityDelta(IObject* object, const TRotation& angularDelta) // FUNCTION: SHH 0x10223570 // FUNCTION: SHH360 0x82320c30
{
	if (!object || !object->m_physicsRep) return;
	object->m_physicsRep->SetPostAngularDelta(angularDelta);
}

void physics::sim::ApplyLinearImpulse(IObject* object, const TVector& impulse) { // FUNCTION: SHH 0x102235a0 // FUNCTION: SHH360 0x823213e0
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyLinearImpulse(impulse);
}

void physics::sim::ApplyPointImpulse(IObject* object, const TVector& impulse, const TVector& point) { // FUNCTION: SHH 0x10223610 // FUNCTION: SHH360 0x82321448
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyPointImpulse(impulse, point);
}

void physics::sim::ApplyAngularImpulse(IObject* object, const TRotation& impulse) { // FUNCTION: SHH 0x10223690 // FUNCTION: SHH360 0x823214b8
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyAngularImpulse(impulse);
}

void physics::sim::ApplyForce(IObject* object, float elapsed, const TVector& force) { // FUNCTION: SHH 0x10223700 // FUNCTION: SHH360 0x82321520
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyForce(elapsed, force);
}

void physics::sim::ApplyForce(IObject* object, float elapsed, const TVector& force, const TVector& point) { // FUNCTION: SHH 0x10223780 // FUNCTION: SHH360 0x82321598
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyForce(elapsed, force, point);
}

void physics::sim::ApplyTorque(IObject* object, float elapsed, const TRotation& torque) { // FUNCTION: SHH 0x10223800 // FUNCTION: SHH360 0x82321618
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyTorque(elapsed, torque);
}
void physics::sim::SetupRagdoll(IObject* object) // FUNCTION: SHH 0x10223880 // FUNCTION: SHH360 0x82320c50
{
	if (!object || !object->m_physicsRep)
		return;
	if (object->Mesh()->GetRagdollMgr())
	{
		THavokRagdollManager* ragdollMgr = object->Mesh()->GetRagdollMgr();
		physics::TRagdoll* pRagdoll = ragdollMgr->GetRagdoll();
		if (pRagdoll)
		{
			pRagdoll->SetOwner(object);
			if (!pRagdoll->IsRagdollSetup())
				pRagdoll->SetupRagdoll();
		}
	}
}
void physics::sim::StartRagdoll(IObject* object, float elapsed) // FUNCTION: SHH 0x10223920 // FUNCTION: SHH360 0x82320d10
{
	if (!object || !object->m_physicsRep)
		return;
	if (object->Mesh()->GetRagdollMgr())
	{
		THavokRagdollManager* ragdollMgr = object->Mesh()->GetRagdollMgr();
		physics::TRagdoll* pRagdoll = ragdollMgr->GetRagdoll();
		if (pRagdoll)
			pRagdoll->StartRagdoll(elapsed);
	}
}




















































































bool physics::sim::GetCharacterProxyVelocity(IObject* pObject, TVector& vVelocity) // FUNCTION: SHH 0x102239b0 // FUNCTION: SHH360 0x82321310
{
	if (pObject->m_physicsRep && pObject->m_physicsRep->GetCharacterProxy())
	{
		hkpCharacterProxy* pProxy = pObject->m_physicsRep->GetCharacterProxy()->GetProxy();
		if (pProxy)
		{
			vVelocity = physics::ToSlayerVector(pProxy->getLinearVelocity());
			return true;
		}
	}
	return false;
}


bool physics::helpers::GetObjectAABB(TBoundBox& bound, const IObject* pObj) // FUNCTION: SHH 0x10223a40 // FUNCTION: SHH360 0x82321690
{
	ASSERT(pObj);
	ASSERT(pObj->m_physicsRep);
	bool bValidBound = false;


	bound.Reset();


	hkTransform identityMtx;

	identityMtx.setIdentity();
	TArray<physics::TRigidBody*>& dRigidBodies = pObj->m_physicsRep->GetRigidBodies();
	for (unsigned int iBody = 0; iBody < (unsigned int)dRigidBodies.Length(); ++iBody)
	{
		physics::TRigidBody* pBody = dRigidBodies[iBody];

		hkTransform worldMtx(pBody->GetRigidBody()->getTransform());
		hkAabb AABB;
		pBody->GetShape()->getAabb(worldMtx, 0.0f, AABB);

		bound.AddPoint(physics::ToSlayerVector(AABB.m_min));
		bound.AddPoint(physics::ToSlayerVector(AABB.m_max));

		bValidBound = true;
	}


	return bValidBound;
}


bool physics::helpers::GetCharacterAABB(TBoundBox& bound, const ICharacter* pCharacter) // FUNCTION: SHH 0x10223cf0 // FUNCTION: SHH360 0x82320db8
{
	ASSERT(pCharacter);
	ASSERT(pCharacter->m_physicsRep);
	bound.Reset();

	const TCharacterProxy* pProxy = pCharacter->m_physicsRep->GetCharacterProxy();
	ASSERT(pProxy);

	pProxy->GetBoundShapeManager().CalculateGroupBound(0, bound);

	return true;
}






void physics::debug::RenderScene(int eRenderFlags) // FUNCTION: SHH 0x10223e20 // FUNCTION: SHH360 0x82320e78
{
	TPhysicsManager::Instance()->RenderDebug(eRenderFlags);
}
void physics::debug::DumpObjectsToLog() // FUNCTION: SHH 0x10223e70 // FUNCTION: SHH360 0x82320ee0
{
	TPhysicsManager::Instance()->DumpObjectsToLog();
}
bool physics::debug::SnapshotWorld() // FUNCTION: SHH 0x10223eb0 // FUNCTION: SHH360 0x82320f38
{
	return TPhysicsManager::Instance()->GetWorld()->SnapshotWorld();
}



// FUNCTION: SHH 0x102244a0 (no PDB evidence: ??0hkMatrix3@@QAE@XZ)

// FUNCTION: SHH 0x102244c0 ??4hkVector4@@QAEXABV0@@Z

namespace physics { struct TRigidBody; }

// FUNCTION: SHH 0x10224a40 ?At@?$TArray@PAUTRigidBody@physics@@@@QAEAAPAUTRigidBody@physics@@H@Z // FUNCTION: SHH360 0x82320f98
// FUNCTION: SHH 0x10224b30 ?At@?$TArray@PAUTRigidBody@physics@@@@QBEABQAUTRigidBody@physics@@H@Z // FUNCTION: SHH360 0x82321020

template physics::TRigidBody*& TArray<physics::TRigidBody*>::At(int);
template physics::TRigidBody* const& TArray<physics::TRigidBody*>::At(int)const ;

// FUNCTION: SHH 0x10224430 ?SetPostVelocityDelta@TObjectInterface@physics@@QAEXABUTVector@@@Z // FUNCTION: SHH360 0x82320910




// FUNCTION: SHH 0x10224710 ??0hkTransform@@QAE@ABV0@@Z // FUNCTION: SHH360 0x82320800

// FUNCTION: SHH 0x10224260 ?ToSlayerVector@physics@@YA?AUTVector@@ABVhkVector4@@@Z // FUNCTION: SHH360 0x823210d0







// FUNCTION: SHH 0x102242f0 ?mul4@hkVector4@@QAEXM@Z








// FUNCTION: SHH 0x102243a0 ?CastVector@physics@@YA?AUTVector@@ABVhkVector4@@@Z // FUNCTION: SHH360 0x823210b0




// FUNCTION: SHH 0x10224510 ?setIdentity@hkMatrix3@@QAEXXZ // FUNCTION: SHH360 0x823207c8








// FUNCTION: SHH 0x102245a0 // FUNCTION: SHH360 0x823207a0

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82320758 ?GetOwner@TCollisionRep@physics@@QAAPAUIObject@@XZ
// FUNCTION: SHH360 0x82320760 ?GetPhysics@IObject@@QBAPAUTObjectInterface@physics@@XZ
// FUNCTION: SHH360 0x82320768 ?getColumn@hkMatrix3@@QAAAAVhkVector4@@H@Z
// FUNCTION: SHH360 0x82320778 ?getColumn@hkMatrix3@@QBAABVhkVector4@@H@Z
// FUNCTION: SHH360 0x82320788 ??RhkMatrix3@@QAAAAMHH@Z
// FUNCTION: SHH360 0x82320830 ?setIdentity@hkTransform@@QAAXXZ
// FUNCTION: SHH360 0x82320878 ??0hkAabb@@QAA@XZ
// FUNCTION: SHH360 0x82320880 ?getGravity@hkpWorld@@QBAABVhkVector4@@XZ
// FUNCTION: SHH360 0x82320888 ?getAabb@hkpShape@@QBAXABVhkTransform@@MAAVhkAabb@@@Z
// FUNCTION: SHH360 0x823208a0 ?getTransform@hkpMotion@@QBAABVhkTransform@@XZ
// FUNCTION: SHH360 0x823208b0 ?getTransform@hkpRigidBody@@QBAABVhkTransform@@XZ
// FUNCTION: SHH360 0x823208b8 ?GetWorld@TPhysicsManager@physics@@QAAPAUTWorld@2@XZ
// FUNCTION: SHH360 0x823209e0 ?AllowInterEntityCollision@TObjectInterface@physics@@QAAX_N@Z
// FUNCTION: SHH360 0x823209e8 ?GetRigidBodies@TObjectInterface@physics@@QAAAAU?$TArray@PAUTRigidBody@physics@@@@XZ
// FUNCTION: SHH360 0x823209f0 ?GetCharacterProxy@TObjectInterface@physics@@QAAPAUTCharacterProxy@2@XZ
// FUNCTION: SHH360 0x823209f8 ?GetProxy@TCharacterProxy@physics@@QBAPAVhkpCharacterProxy@@XZ
// FUNCTION: SHH360 0x82320a00 ?GetBoundShapeManager@TCharacterProxy@physics@@QBAABUTBoundShapeManager@2@XZ
// FUNCTION: SHH360 0x82320a08 ?GetRigidBody@TRigidBody@physics@@QAAPAVhkpRigidBody@@XZ
// FUNCTION: SHH360 0x82320a10 ?GetShape@TRigidBody@physics@@QBAPBVhkpShape@@XZ
// FUNCTION: SHH360 0x82320a18 ?GetHavokWorld@TWorld@physics@@QAAPAVhkpWorld@@XZ
// FUNCTION: SHH360 0x82320a20 ?IsRagdollSetup@TRagdoll@physics@@QBA_NXZ
// FUNCTION: SHH360 0x82320a28 ?GetRagdoll@THavokRagdollManager@@QBAPAUTRagdoll@physics@@XZ
// FUNCTION: SHH360 0x82320aa8 ??_GTObjectInterface@physics@@QAAPAXI@Z
// FUNCTION: SHH360 0x82320f90 ?Length@?$TArray@PAUTRigidBody@physics@@@@QBAHXZ
// FUNCTION: SHH360 0x823210a8 ??0hkTransform@@QAA@XZ
// FUNCTION: SHH360 0x823213d0 ??A?$TArray@PAUTRigidBody@physics@@@@QAAAAPAUTRigidBody@physics@@H@Z
// FUNCTION: SHH360 0x823213d8 ??A?$TArray@PAUTRigidBody@physics@@@@QBAABQAUTRigidBody@physics@@H@Z
