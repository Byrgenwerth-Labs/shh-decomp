#include "StdDynArray.hpp"
#include "HavokCollisionSystem.h"
#include "HavokCharacterPhysics.h"
#include "HavokPhysicsManager.h"
#include "HavokRigidBody.h"
#include "HavokUtilities.h"
#include "HavokRigidBodyApi.h"
#include "IObject.h"
#include "HavokPhantom.h"
#include "HavokShapes.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "HavokCharacterProxyApi.h"
#include "HavokRagdoll.h"
#include "HavokCollisionProcessor.h"
#include "HavokConstraints.h"
#include "HavokConstraintApi.h"
#include "HavokWorld.h"
#include "PC/StdMathMatrix_pc.hpp"
#include "../../Slayer/Tools/HavokTools/HavokSerialization.h"











physics::TObjectInterface::TObjectInterface(IObject* parent, const TObjectParams& params) // FUNCTION: SHH 0x10f79240 // FUNCTION: SHH360 0x829b0508
	: m_allowInterEntityCollision(false), m_initialized(false), m_updating(false), m_linearDelta(0.0f, 0.0f, 0.0f), m_desiredVelocity(0.0f, 0.0f, 0.0f), m_params(params), m_characterProxy(NULL), m_parent(parent)
{
	SetEntityNodeData(this);
}
physics::TObjectInterface::~TObjectInterface() // FUNCTION: SHH 0x10f79370 // FUNCTION: SHH360 0x829b0608
{
	DestroyAllCollision();
	TPhysicsManager::Instance()->RemoveEntity(this);
}

void physics::TObjectInterface::DestroyAllCollision() // FUNCTION: SHH 0x10f79420 // FUNCTION: SHH360 0x829af4d8
{
	for (int i = 0; i < m_rigidBodies.Length(); ++i)
		delete m_rigidBodies[i];
	for (int i = 0; i < m_phantoms.Length(); ++i)
		delete m_phantoms[i];
	delete m_characterProxy;
	m_characterProxy = NULL;
}

void physics::TObjectInterface::Init() // FUNCTION: SHH 0x10f79530 // FUNCTION: SHH360 0x829b0688
{
	for (int i = 0; i < m_rigidBodies.Length(); ++i)
		m_rigidBodies[i]->Init();
	for (int i = 0; i < m_rigidBodies.Length(); ++i)
		m_rigidBodies[i]->EnableConstraints();
	for (int i = 0; i < m_phantoms.Length(); ++i)
		m_phantoms[i]->Init();
	if (m_characterProxy)
		m_characterProxy->Init();

	if (m_parent->Ghosted())
		EnableAllCollision(false);


	m_initialized = true;
}


void physics::TObjectInterface::EnableAllCollision(bool enable) // FUNCTION: SHH 0x10f79640 // FUNCTION: SHH360 0x829af660
{
	if (enable)
	{
		for (int i = 0; i < m_rigidBodies.Length(); ++i)
			m_rigidBodies[i]->Enable();
		for (int i = 0; i < m_rigidBodies.Length(); ++i)
			m_rigidBodies[i]->EnableConstraints();
		for (int i = 0; i < m_phantoms.Length(); ++i)
			m_phantoms[i]->Enable();
		if (m_characterProxy)
			m_characterProxy->Enable();
	}
	else
	{
		for (int i = 0; i < m_rigidBodies.Length(); ++i)
			m_rigidBodies[i]->DisableConstraints();
		for (int i = 0; i < m_rigidBodies.Length(); ++i)
			m_rigidBodies[i]->Disable();
		for (int i = 0; i < m_phantoms.Length(); ++i)
			m_phantoms[i]->Disable();
		if (m_characterProxy)
			m_characterProxy->Disable();
	}

}
bool physics::TObjectInterface::IsCollisionEnabled() const // FUNCTION: SHH 0x10f79850 // FUNCTION: SHH360 0x829afa28
{
	bool enabled = false;
	for (int i = 0; i < m_rigidBodies.Length(); ++i)
	{
		if (m_rigidBodies[i]->IsEnabled())
			enabled = true;
	}
	return enabled;
}


void physics::TObjectInterface::Teleport(const TMatrix4& transform, bool translation) // FUNCTION: SHH 0x10f798c0 // FUNCTION: SHH360 0x829ae908
{
	if (m_updating)
		return;

	if (m_characterProxy)
		m_characterProxy->UpdatePosition(ToHavokVector(transform.rl));
}

void physics::TObjectInterface::SetPostAngularDelta(const TRotation& angularDelta) // FUNCTION: SHH 0x10f79910 // STUB: SHH360 0x829af0a0
{
	if (angularDelta.angle == 0.0f)
		return;

	if (m_characterProxy && m_characterProxy->IsEnabled() && angularDelta.angle != 0.0f)
	{
		TMatrix4 world(m_parent->Mtx_GetWorld());
		*world.Get_Matrix3() *= angularDelta.ToMatrix();
		m_updating = true;
		m_parent->Mtx_SetWorld(world, true);
		m_updating = false;
	}
}













































static physics::TRigidBody* FindRigidBodyByName(const char* name, const TArray<physics::TRigidBody*>& rbs) // FUNCTION: SHH 0x10f79f60 static FindRigidBodyByName // FUNCTION: SHH360 0x829afb00 static FindRigidBodyByName // Xbox symbol physics::FindRigidBody.
{
	for (int i = 0; i < rbs.Length(); ++i)
	{
		if (StrICmp(rbs[i]->GetRigidBody()->getName(), name) == 0)
			return rbs[i];
	}
	return 0;
}

bool physics::TObjectInterface::LoadPhysicsData(const physics::TRigidBodyProps& props, const physics::TMeshCollisionData* data, TArray<physics::TCollisionRep*>* entityList) // FUNCTION: SHH 0x10f79a80 // FUNCTION: SHH360 0x829b1668
{
	memory::TScopeMemTracker __scope_mem_tracker("Havok_Physics", MEMORYGROUP_PROGRAMMING);
	TArray<TRigidBody*> loadedRBs;
	const TArray<hkpPhysicsSystem*>& systems = data->m_physicsSystems;
	for (int i = 0; i < systems.Length(); ++i)
	{
		hkpPhysicsSystem* sys = systems[i];
		const hkArray<hkpRigidBody*>& rbs = sys->getRigidBodies();
		if (rbs.getSize() > 1)
		{
			int SystemGroup = Instance()->GetWorld()->GetWorldCollisionFilter()->getNewSystemGroup();
			const_cast<TRigidBodyProps&>(props).m_myClass = (PHYSICS_CLASS)(hkpGroupFilter::calcFilterInfo(0, SystemGroup, 0, 0) | props.m_myClass);
			break;
		}
	}
	for (int i = 0; i < systems.Length(); ++i)
	{
		hkpPhysicsSystem* sys = systems[i];
		const hkArray<hkpRigidBody*>& rbs = sys->getRigidBodies();
		for (int j = 0; j < rbs.getSize(); ++j)
		{
			hkpRigidBody* pRigidBody = rbs[j];
			TRigidBodyProps::TMotionType TempType = props.m_motionType;
			hkpMotion::MotionType CurrentType = pRigidBody->getMotionType();
			if (CurrentType == hkpMotion::MOTION_FIXED)
				const_cast<TRigidBodyProps&>(props).m_motionType = TRigidBodyProps::Fixed;
			if (CurrentType == hkpMotion::MOTION_KEYFRAMED)
				const_cast<TRigidBodyProps&>(props).m_motionType = TRigidBodyProps::Keyframed;
			hkpRigidBody* pBodyClone = pRigidBody->clone();
			TRigidBody* body = new TRigidBody(m_parent, props, pBodyClone);
			pBodyClone->removeReference();
			if (entityList)
				entityList->Add(body);
			loadedRBs.Add(body);
			AddRigidBody(body);
			body->Init();
			const_cast<TRigidBodyProps&>(props).m_motionType = TempType;
		}
		const hkArray<hkpConstraintInstance*>& constraints = sys->getConstraints();
		for (int j = 0; j < constraints.getSize(); ++j)
		{
			hkpConstraintInstance* ci = constraints[j];
			TRigidBody* rb1 = 0;
			TRigidBody* rb2 = 0;
			if (ci->getEntityA())
				rb1 = FindRigidBodyByName(ci->getEntityA()->getName(), loadedRBs);
			if (ci->getEntityB())
				rb2 = FindRigidBodyByName(ci->getEntityB()->getName(), loadedRBs);
			TConstraint* c = new TConstraint(rb1, rb2, ci->getData());
			if (rb1)
				rb1->AddConstraint(c);
			if (rb2)
				rb2->AddConstraint(c);
		}
	}
	return true;
}


physics::TRigidBody* physics::TObjectInterface::CreateRigidBodyFromData(const char* entityName, const physics::TRigidBodyProps& props, const physics::TMeshCollisionData* data) // FUNCTION: SHH 0x10f79fe0 // FUNCTION: SHH360 0x829b1af8
{
	const TArray<hkpPhysicsSystem*>& systems = data->m_physicsSystems;
	for (int i = 0; i < systems.Length(); ++i)
	{
		hkpPhysicsSystem* sys = systems[i];
		const hkArray<hkpRigidBody*>& rbs = sys->getRigidBodies();
		for (int j = 0; j < rbs.getSize(); ++j)
		{
			if (StrIStr(rbs[j]->getName(), entityName))
			{
				TRigidBody* body = new TRigidBody(m_parent, props, rbs[j]->clone());
				hkpRigidBody* rb = body->GetRigidBody();
				if (!rb->isFixedOrKeyframed())
				{
					rb->setMotionType(hkpMotion::MOTION_DYNAMIC, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
					rb->setAllowedPenetrationDepth(0.05f);
				}
				AddRigidBody(body);
				body->Init();
				return body;
			}
		}
	}
	return 0;
}

physics::TRigidBody* physics::TObjectInterface::CreateRigidBody(const TRigidBodyProps& props, const TShape& shape) // FUNCTION: SHH 0x10f7a1a0 // FUNCTION: SHH360 0x829b1cc0
{
	memory::TScopeMemTracker memTracker("Havok_Physics", MEMORYGROUP_PROGRAMMING);
	TRigidBody* pBody = new TRigidBody(m_parent, props, shape.GetShape());
	AddRigidBody(pBody);
	return pBody;
}

physics::TPhantom* physics::TObjectInterface::CreatePhantom(const TPhantomProps& props, const TShape& shape) // FUNCTION: SHH 0x10f7a280 // FUNCTION: SHH360 0x829b1d48
{
	memory::TScopeMemTracker memTracker("Havok_Physics", MEMORYGROUP_PROGRAMMING);
	TPhantom* pPhysicsPhantom = new TPhantom(m_parent, props, shape.GetShape());
	AddPhantom(pPhysicsPhantom);
	ASSERT(shape.GetShape()->m_referenceCount == 1);

	return pPhysicsPhantom;
}


physics::TCharacterProxy* physics::TObjectInterface::CreateCharacterProxy(const TCharacterProxyProps& props) // FUNCTION: SHH 0x10f7a3a0 // FUNCTION: SHH360 0x829ae990
{
	memory::TScopeMemTracker memTracker("Havok_Physics", MEMORYGROUP_PROGRAMMING);
	m_characterProxy = new TCharacterProxy(m_parent, props);
	if (m_parent->m_initialized)
		m_characterProxy->Init();
	return m_characterProxy;
}























void physics::TObjectInterface::SetCharacterProxy(TCharacterProxy* proxy) // FUNCTION: SHH 0x10f7a490 // FUNCTION: SHH360 0x829aea20
{
	ASSERTMSG(!m_characterProxy || !proxy, "Character proxy already exists!");
	m_characterProxy = proxy;
}

void physics::TObjectInterface::CreateRagdollSystem(const TRagdoll* ragdoll, const TRigidBodyProps& props) // FUNCTION: SHH 0x10f7a540 // FUNCTION: SHH360 0x829b1090
{
	memory::TScopeMemTracker __scope_mem_tracker("Havok_Physics", MEMORYGROUP_PROGRAMMING);
	for (int i = 0; i < ragdoll->m_RagdollInstance->m_rigidBodies.getSize(); ++i)
	{
		TRigidBody* body = new TRigidBody(m_parent, props, ragdoll->m_RagdollInstance->m_rigidBodies[i]);
		m_rigidBodies.Add(body);
		Instance()->NotifyEntityAdded(this);
		ragdoll->m_RagdollInstance->m_rigidBodies[i]->addCollisionListener(TRagdollCollisionListener::Instance(Instance()->GetWorld()));
	}
	for (int i = 0; i < ragdoll->m_RagdollInstance->m_constraints.getSize(); ++i)
	{
		hkpConstraintInstance* curConstraint = static_cast<hkpConstraintInstance*>(ragdoll->m_RagdollInstance->m_constraints[i]);
		hkpRigidBody* bodyA = static_cast<hkpRigidBody*>(curConstraint->getEntityA());
		hkpRigidBody* bodyB = static_cast<hkpRigidBody*>(curConstraint->getEntityB());
		int indexA = -1;
		int indexB = -1;
		for (int j = 0; j < m_rigidBodies.Length(); ++j)
		{
			if (m_rigidBodies[j]->GetRigidBody() == bodyA)
				indexA = j;
			else if (m_rigidBodies[j]->GetRigidBody() == bodyB)
				indexB = j;
			if (indexA != -1 && indexB != -1)
			{
				TConstraint* constraint = new TConstraint(m_rigidBodies[indexA], m_rigidBodies[indexB], curConstraint->getData(), curConstraint);
				m_rigidBodies[indexB]->AddConstraint(constraint);
				m_rigidBodies[indexA]->AddConstraint(constraint);
				curConstraint->addReference();
				m_ragdollConstraints.Add(constraint);
				break;
			}
		}
	}
}

void physics::TObjectInterface::DeleteCollision(TCollisionRep* rep) // FUNCTION: SHH 0x10f7a920 // FUNCTION: SHH360 0x829b0b28
{
	for (int i = m_rigidBodies.Length() - 1; i >= 0; --i)
	{
		if (m_rigidBodies[i] == rep)
			m_rigidBodies.Remove(i);
	}
	for (int i = m_phantoms.Length() - 1; i >= 0; --i)
	{
		if (m_phantoms[i] == rep)
			m_phantoms.Remove(i);
	}
	if (m_characterProxy == rep)
		m_characterProxy = NULL;
	for (int i = 0; i < m_ragdollConstraints.Length(); ++i)
		delete m_ragdollConstraints[i];
	m_ragdollConstraints.Clear();
	delete rep;
	TPhysicsManager::Instance()->NotifyEntityRemoved(this);
}

unsigned int physics::TObjectInterface::AddRigidBody(TRigidBody* body) // FUNCTION: SHH 0x10f7aad0 // FUNCTION: SHH360 0x829b1520
{
	TMatrix4 transform(m_parent->Mtx_GetWorld()); // The original fetches the transform and leaves the copy unused.






	if (m_rigidBodies.Length() == 0)
	{
		body->SetLinkedObject(m_parent);
	}
	if (m_parent->m_initialized)
		body->Init();

	unsigned int index = m_rigidBodies.Add(body);
	TPhysicsManager::Instance()->NotifyEntityAdded(this);
	return index;
}
unsigned int physics::TObjectInterface::AddPhantom(TPhantom* phantom) // FUNCTION: SHH 0x10f7aba0 // FUNCTION: SHH360 0x829b15c0
{
	phantom->GetPhantom()->setTransform(ToHavokTransform(m_parent->Mtx_GetWorld()));
	if (m_parent->m_initialized)
		phantom->Init();
	unsigned int index = m_phantoms.Add(phantom);
	TPhysicsManager::Instance()->NotifyEntityAdded(this);
	return index;
}
void physics::TObjectInterface::PreStepSimulation(float invElapsed) // FUNCTION: SHH 0x10f7ac60 // FUNCTION: SHH360 0x829af208
{
	m_desiredVelocity = m_parent->m_velocity + m_linearDelta * invElapsed;
}

void physics::TObjectInterface::PostStepSimulation(float elapsed) // FUNCTION: SHH 0x10f7acd0 // FUNCTION: SHH360 0x829aeaf0
{
	m_linearDelta.Zero();
}


bool physics::TObjectInterface::RequiresSimulationUpdate() const // FUNCTION: SHH 0x10f7ad20 // FUNCTION: SHH360 0x829afc28
{
	if (!m_phantoms.IsEmpty() || m_characterProxy)
		return true;

	for (int i = 0; i < m_rigidBodies.Length(); ++i)
	{
		if (m_rigidBodies[i]->GetProps().m_motionType != TRigidBodyProps::Fixed)
			return true;
	}
	return false;
}
void physics::TObjectInterface::NotifyUpdate() // FUNCTION: SHH 0x10f7ada0 // FUNCTION: SHH360 0x829aeb08
{
	TPhysicsManager::Instance()->NotifyEntityAdded(this);
}


void physics::TObjectInterface::DeactivateRigidBodies() // FUNCTION: SHH 0x10f7adf0
{
	for (int i = 0; i < m_rigidBodies.Length(); ++i)
		m_rigidBodies[i]->Deactivate();
}

namespace physics { struct TRigidBody; }
namespace physics { struct TPhantom; }
namespace physics { struct TConstraint; }
namespace physics { struct TCollisionRep; }
class hkpPhysicsSystem;

// FUNCTION: SHH 0x10f7b5e0 ?Remove@?$TArray@PAUTRigidBody@physics@@@@QAE_NH@Z // FUNCTION: SHH360 0x829b0870
// FUNCTION: SHH 0x10f7b650 ??0?$TArray@PAUTPhantom@physics@@@@QAE@XZ // FUNCTION: SHH360 0x829aec08
// FUNCTION: SHH 0x10f7b6d0 ??1?$TArray@PAUTPhantom@physics@@@@UAE@XZ // FUNCTION: SHH360 0x829afcc0
// FUNCTION: SHH 0x10f7b7c0 ?OnHeapSwitch@?$TArray@PAUTPhantom@physics@@@@UAEXXZ // FUNCTION: SHH360 0x829aec60
// FUNCTION: SHH 0x10f7b800 ?OnHeapReset@?$TArray@PAUTPhantom@physics@@@@UAEXXZ // FUNCTION: SHH360 0x829afd38
// FUNCTION: SHH 0x10f7b8c0 ?Add@?$TArray@PAUTPhantom@physics@@@@QAEHABQAUTPhantom@physics@@@Z // FUNCTION: SHH360 0x829b0dc0
// FUNCTION: SHH 0x10f7ba20 ?Remove@?$TArray@PAUTPhantom@physics@@@@QAE_NH@Z // FUNCTION: SHH360 0x829b08d0
// FUNCTION: SHH 0x10f7ba90 ??0?$TArray@PAUTConstraint@physics@@@@QAE@XZ // FUNCTION: SHH360 0x829aec80
// FUNCTION: SHH 0x10f7bb10 ??1?$TArray@PAUTConstraint@physics@@@@UAE@XZ // FUNCTION: SHH360 0x829afda0
// FUNCTION: SHH 0x10f7bc00 ?Clear@?$TArray@PAUTConstraint@physics@@@@QAEXXZ // FUNCTION: SHH360 0x829afe18
// FUNCTION: SHH 0x10f7bc80 ?OnHeapSwitch@?$TArray@PAUTConstraint@physics@@@@UAEXXZ // FUNCTION: SHH360 0x829aecd8
// FUNCTION: SHH 0x10f7bcc0 ?OnHeapReset@?$TArray@PAUTConstraint@physics@@@@UAEXXZ // FUNCTION: SHH360 0x829afe60
// FUNCTION: SHH 0x10f7bd80 ?Add@?$TArray@PAUTConstraint@physics@@@@QAEHABQAUTConstraint@physics@@@Z // FUNCTION: SHH360 0x829b0ea0
// FUNCTION: SHH 0x10f7bee0 ?Add@?$TArray@PAUTCollisionRep@physics@@@@QAEHABQAUTCollisionRep@physics@@@Z // FUNCTION: SHH360 0x829b0f80
// FUNCTION: SHH 0x10f7c0c0 ?At@?$TArray@PAUTPhantom@physics@@@@QAEAAPAUTPhantom@physics@@H@Z // FUNCTION: SHH360 0x829aed50
// FUNCTION: SHH 0x10f7c1b0 ?Erase@?$TArray@PAUTPhantom@physics@@@@QAEXPAPAUTPhantom@physics@@0@Z // FUNCTION: SHH360 0x829aff68
// FUNCTION: SHH 0x10f7c290 ?Expand@?$TArray@PAUTPhantom@physics@@@@AAEXH@Z // FUNCTION: SHH360 0x829b0930
// FUNCTION: SHH 0x10f7c330 ?MoveToNewBuffer@?$TArray@PAUTPhantom@physics@@@@AAEXXZ // FUNCTION: SHH360 0x829b0010
// FUNCTION: SHH 0x10f7c3e0 ?At@?$TArray@PAUTConstraint@physics@@@@QAEAAPAUTConstraint@physics@@H@Z // FUNCTION: SHH360 0x829aedf8
// FUNCTION: SHH 0x10f7c4d0 ?Expand@?$TArray@PAUTConstraint@physics@@@@AAEXH@Z // FUNCTION: SHH360 0x829b09d8
// FUNCTION: SHH 0x10f7c570 ?MoveToNewBuffer@?$TArray@PAUTConstraint@physics@@@@AAEXXZ // FUNCTION: SHH360 0x829b00a0
// FUNCTION: SHH 0x10f7c620 ?At@?$TArray@PAVhkpPhysicsSystem@@@@QBEABQAVhkpPhysicsSystem@@H@Z // FUNCTION: SHH360 0x829aee80
// FUNCTION: SHH 0x10f7c710 ?Expand@?$TArray@PAUTCollisionRep@physics@@@@AAEXH@Z // FUNCTION: SHH360 0x829b0a80
// FUNCTION: SHH 0x10f7c7b0 ?MoveToNewBuffer@?$TArray@PAUTCollisionRep@physics@@@@AAEXXZ // FUNCTION: SHH360 0x829b0130
// FUNCTION: SHH 0x10f7c860 ?SetAllocLength@?$TArray@PAUTPhantom@physics@@@@QAEXH@Z // FUNCTION: SHH360 0x829b01c0
// FUNCTION: SHH 0x10f7ca10 ?Allocate@?$TArray@PAUTPhantom@physics@@@@CAPAPAUTPhantom@physics@@H@Z // FUNCTION: SHH360 0x829aef08
// FUNCTION: SHH 0x10f7ca60 ?SetAllocLength@?$TArray@PAUTConstraint@physics@@@@QAEXH@Z // FUNCTION: SHH360 0x829b02d8
// FUNCTION: SHH 0x10f7cc10 ?Allocate@?$TArray@PAUTConstraint@physics@@@@CAPAPAUTConstraint@physics@@H@Z // FUNCTION: SHH360 0x829aef38
// FUNCTION: SHH 0x10f7cc60 ?SetAllocLength@?$TArray@PAUTCollisionRep@physics@@@@QAEXH@Z // FUNCTION: SHH360 0x829b03f0
// FUNCTION: SHH 0x10f7ce10 ?Allocate@?$TArray@PAUTCollisionRep@physics@@@@CAPAPAUTCollisionRep@physics@@H@Z // FUNCTION: SHH360 0x829aef68
// FUNCTION: SHH 0x10f7ce60 ?Erase@?$TArray@PAUTConstraint@physics@@@@QAEXPAPAUTConstraint@physics@@0@Z // FUNCTION: SHH360 0x829af348
// FUNCTION: SHH 0x10f7cf40 ?Erase@?$TArray@PAUTCollisionRep@physics@@@@QAEXPAPAUTCollisionRep@physics@@0@Z // FUNCTION: SHH360 0x829af410

template bool TArray<physics::TRigidBody*>::Remove(int);
template TArray<physics::TPhantom*>::TArray();
template TArray<physics::TPhantom*>::~TArray();
template void TArray<physics::TPhantom*>::OnHeapSwitch();
template void TArray<physics::TPhantom*>::OnHeapReset();
template int TArray<physics::TPhantom*>::Add(physics::TPhantom* const&);
template bool TArray<physics::TPhantom*>::Remove(int);
template TArray<physics::TConstraint*>::TArray();
template TArray<physics::TConstraint*>::~TArray();
template void TArray<physics::TConstraint*>::Clear();
template void TArray<physics::TConstraint*>::OnHeapSwitch();
template void TArray<physics::TConstraint*>::OnHeapReset();
template int TArray<physics::TConstraint*>::Add(physics::TConstraint* const&);
template int TArray<physics::TCollisionRep*>::Add(physics::TCollisionRep* const&);
template physics::TPhantom*& TArray<physics::TPhantom*>::At(int);
template void TArray<physics::TPhantom*>::Erase(physics::TPhantom**, physics::TPhantom**);
template void TArray<physics::TPhantom*>::Expand(int);
template void TArray<physics::TPhantom*>::MoveToNewBuffer();
template physics::TConstraint*& TArray<physics::TConstraint*>::At(int);
template void TArray<physics::TConstraint*>::Expand(int);
template void TArray<physics::TConstraint*>::MoveToNewBuffer();
template hkpPhysicsSystem* const& TArray<hkpPhysicsSystem*>::At(int)const ;
template void TArray<physics::TCollisionRep*>::Expand(int);
template void TArray<physics::TCollisionRep*>::MoveToNewBuffer();
template void TArray<physics::TPhantom*>::SetAllocLength(int);
template physics::TPhantom** TArray<physics::TPhantom*>::Allocate(int);
template void TArray<physics::TConstraint*>::SetAllocLength(int);
template physics::TConstraint** TArray<physics::TConstraint*>::Allocate(int);
template void TArray<physics::TCollisionRep*>::SetAllocLength(int);
template physics::TCollisionRep** TArray<physics::TCollisionRep*>::Allocate(int);
template void TArray<physics::TConstraint*>::Erase(physics::TConstraint**, physics::TConstraint**);
template void TArray<physics::TCollisionRep*>::Erase(physics::TCollisionRep**, physics::TCollisionRep**);
// FUNCTION: SHH 0x10f7c040 ??_G?$TArray@PAUTPhantom@physics@@@@UAEPAXI@Z // FUNCTION: SHH360 0x829afec8
// FUNCTION: SHH 0x10f7c080 ??_G?$TArray@PAUTConstraint@physics@@@@UAEPAXI@Z // FUNCTION: SHH360 0x829aff18

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x829ae8b8 ?getName@hkpWorldObject@@QBAPBDXZ
// FUNCTION: SHH360 0x829ae8c0 ?getEntityA@hkpConstraintInstance@@QBAPAVhkpEntity@@XZ
// FUNCTION: SHH360 0x829ae8c8 ?getEntityB@hkpConstraintInstance@@QBAPAVhkpEntity@@XZ
// FUNCTION: SHH360 0x829ae8e0 ?getData@hkpConstraintInstance@@QBAPAVhkpConstraintData@@XZ
// FUNCTION: SHH360 0x829ae8e8 ?getRigidBodies@hkpPhysicsSystem@@QBAABV?$hkArray@PAVhkpRigidBody@@@@XZ
// FUNCTION: SHH360 0x829ae8f0 ?getConstraints@hkpPhysicsSystem@@QBAABV?$hkArray@PAVhkpConstraintInstance@@@@XZ
// FUNCTION: SHH360 0x829ae8f8 ?GetShape@TShape@physics@@QBAPAVhkpShape@@XZ
// FUNCTION: SHH360 0x829ae900 ?GetPhantom@TPhantom@physics@@QBAPAVhkpShapePhantom@@XZ
// FUNCTION: SHH360 0x829aeaa0 ??_GTConstraint@physics@@QAAPAXI@Z
// FUNCTION: SHH360 0x829aeb98 ??0?$TEntityNode@UTObjectInterface@physics@@@@QAA@XZ
// FUNCTION: SHH360 0x829aebb0 ?SetEntityNodeData@?$TEntityNode@UTObjectInterface@physics@@@@QAAXPAUTObjectInterface@physics@@@Z
// FUNCTION: SHH360 0x829aebb8 ??A?$hkArray@PAVhkpConstraintInstance@@@@QBAABQAVhkpConstraintInstance@@H@Z
// FUNCTION: SHH360 0x829aebc8 ??A?$hkArray@PAVhkpConstraintInstance@@@@QAAAAPAVhkpConstraintInstance@@H@Z
// FUNCTION: SHH360 0x829aebd8 ?getSize@?$hkArray@PAVhkpConstraintInstance@@@@QBAHXZ
// FUNCTION: SHH360 0x829aebe0 ??A?$hkArray@PAVhkpRigidBody@@@@QBAABQAVhkpRigidBody@@H@Z
// FUNCTION: SHH360 0x829aebf0 ??A?$hkArray@PAVhkpRigidBody@@@@QAAAAPAVhkpRigidBody@@H@Z
// FUNCTION: SHH360 0x829aec00 ?getSize@?$hkArray@PAVhkpRigidBody@@@@QBAHXZ
// FUNCTION: SHH360 0x829aecf8 ?Length@?$TArray@PAUTConstraint@physics@@@@QBAHXZ
// FUNCTION: SHH360 0x829aed00 ?IsPtrType@?$type_utils@PAUTPhantom@physics@@@@SA_NXZ
// FUNCTION: SHH360 0x829aed08 ?IsInGlobalHeap@?$type_utils@PAUTPhantom@physics@@@@SA_NPBUTPhantom@physics@@@Z
// FUNCTION: SHH360 0x829aed10 ?IsPtrType@?$type_utils@PAUTConstraint@physics@@@@SA_NXZ
// FUNCTION: SHH360 0x829aed18 ?IsInGlobalHeap@?$type_utils@PAUTConstraint@physics@@@@SA_NPBUTConstraint@physics@@@Z
// FUNCTION: SHH360 0x829aed20 ?IsPtrType@?$type_utils@PAUTCollisionRep@physics@@@@SA_NXZ
// FUNCTION: SHH360 0x829aed28 ?IsInGlobalHeap@?$type_utils@PAUTCollisionRep@physics@@@@SA_NPBUTCollisionRep@physics@@@Z
// FUNCTION: SHH360 0x829aed30 ?Begin@?$TArray@PAUTPhantom@physics@@@@QAAPAPAUTPhantom@physics@@XZ
// FUNCTION: SHH360 0x829aed38 ?End@?$TArray@PAUTPhantom@physics@@@@QAAPAPAUTPhantom@physics@@XZ
// FUNCTION: SHH360 0x829aedd8 ?Begin@?$TArray@PAUTConstraint@physics@@@@QAAPAPAUTConstraint@physics@@XZ
// FUNCTION: SHH360 0x829aede0 ?End@?$TArray@PAUTConstraint@physics@@@@QAAPAPAUTConstraint@physics@@XZ
// FUNCTION: SHH360 0x829aef30 ??$DestroyOpt@PAPAUTPhantom@physics@@@detail@opt@@YAXPAPAUTPhantom@physics@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829aef60 ??$DestroyOpt@PAPAUTConstraint@physics@@@detail@opt@@YAXPAPAUTConstraint@physics@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829aef90 ??$UninitializedCopyOpt@PAPAUTPhantom@physics@@PAPAU12@@detail@opt@@YAXPAPAUTPhantom@physics@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829aefb8 ??$UninitializedCopyOpt@PAPAUTConstraint@physics@@PAPAU12@@detail@opt@@YAXPAPAUTConstraint@physics@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829aefe0 ??$UninitializedCopyOpt@PAPAUTCollisionRep@physics@@PAPAU12@@detail@opt@@YAXPAPAUTCollisionRep@physics@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829af008 ??$MoveOpt@PAUTPhantom@physics@@@detail@opt@@YAXPAPAUTPhantom@physics@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829af028 ??$MoveOpt@PAUTConstraint@physics@@@detail@opt@@YAXPAPAUTConstraint@physics@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829af048 ??$MoveOpt@PAUTCollisionRep@physics@@@detail@opt@@YAXPAPAUTCollisionRep@physics@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829af068 ?getType@hkpMotion@@QBA?AW4MotionType@1@XZ
// FUNCTION: SHH360 0x829af098 ?getMotionType@hkpRigidBody@@QBA?AW4MotionType@hkpMotion@@XZ
// FUNCTION: SHH360 0x829af268 ?IsEmpty@?$TArray@PAUTPhantom@physics@@@@QBA_NXZ
// FUNCTION: SHH360 0x829af288 ??A?$TArray@PAUTPhantom@physics@@@@QAAAAPAUTPhantom@physics@@H@Z
// FUNCTION: SHH360 0x829af290 ??A?$TArray@PAUTConstraint@physics@@@@QAAAAPAUTConstraint@physics@@H@Z
// FUNCTION: SHH360 0x829af298 ??A?$TArray@PAVhkpPhysicsSystem@@@@QBAABQAVhkpPhysicsSystem@@H@Z
// FUNCTION: SHH360 0x829af2a0 ??$Destroy@PAPAUTPhantom@physics@@@opt@@YAXPAPAUTPhantom@physics@@0@Z
// FUNCTION: SHH360 0x829af2a8 ??$Destroy@PAPAUTConstraint@physics@@@opt@@YAXPAPAUTConstraint@physics@@0@Z
// FUNCTION: SHH360 0x829af2b0 ??$UninitializedCopy@PAPAUTPhantom@physics@@PAPAU12@@opt@@YAXPAPAUTPhantom@physics@@00@Z
// FUNCTION: SHH360 0x829af2d8 ??$UninitializedCopy@PAPAUTConstraint@physics@@PAPAU12@@opt@@YAXPAPAUTConstraint@physics@@00@Z
// FUNCTION: SHH360 0x829af300 ??$UninitializedCopy@PAPAUTCollisionRep@physics@@PAPAU12@@opt@@YAXPAPAUTCollisionRep@physics@@00@Z
// FUNCTION: SHH360 0x829af328 ??$Move@PAPAUTPhantom@physics@@PAPAU12@@opt@@YAXPAPAUTPhantom@physics@@00@Z
// FUNCTION: SHH360 0x829af3f0 ??$Move@PAPAUTConstraint@physics@@PAPAU12@@opt@@YAXPAPAUTConstraint@physics@@00@Z
// FUNCTION: SHH360 0x829af4b8 ??$Move@PAPAUTCollisionRep@physics@@PAPAU12@@opt@@YAXPAPAUTCollisionRep@physics@@00@Z
// FUNCTION: SHH360 0x829b1060 ?AddConstraint@TRigidBody@physics@@QAAXPAUTConstraint@2@@Z
// FUNCTION: SHH360 0x829aeb70 ??B?$hkEnum@W4MotionType@hkpMotion@@E@@QBA?AW4MotionType@hkpMotion@@XZ
// FUNCTION: SHH360 0x829aeb78 ??8?$hkEnum@W4MotionType@hkpMotion@@E@@QBA?AVhkBool@@W4MotionType@hkpMotion@@@Z
