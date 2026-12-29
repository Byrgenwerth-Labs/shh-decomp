#include "HavokRigidBody.h"
#include "HavokRigidBodyApi.h"
#include "HavokUtilities.h"
#include "HavokConstraints.h"
#include "HavokPhysicsManager.h"
#include "../GCore/GObjects/IObject.h"
#include "StdDynArray.hpp"
#include "StdString.h"
#include "../../Slayer/Tools/HavokTools/HavokStandard.h"
#include "HavokWorld.h"
#include "HavokWorldApi.h"
#include "HavokCharacterProxyApi.h"
#include "StdAssert.h"
#include "../../Slayer/Tools/HavokTools/HavokFactory.h"
#include "HavokDebugger.h"
#include "StdFile.h"
#include <stdio.h>























































void _CreateHavokNativeFile(int type, TString nonNativeFileName, TString nativeFileName, bool bTargetXbox360, bool bTargetPS3) // FUNCTION: SHH 0x10f9ab60 // STUB: SHH360 0x829c6260
{
	int nonNativeDataSize = StdFile::Length(nonNativeFileName.GetBufPtr());
	char* pNonNativeData = new char[nonNativeDataSize];




	{
		FILE* nonNativeFile = NULL;
		nonNativeFile = fopen(nonNativeFileName.GetBufPtr(), "rb");
		fread(pNonNativeData, 1, nonNativeDataSize, nonNativeFile);
		fclose(nonNativeFile);











		hkBinaryPackfileReader reader;
		reader.loadEntireFileInplace(pNonNativeData, nonNativeDataSize);


		if (hkVersionUtil::updateToCurrentVersion(reader, hkVersionRegistry::getInstance()) != HK_SUCCESS)
			HK_WARN(0, "Couldn't update version, skipping...");

		hkRootLevelContainer* container = static_cast<hkRootLevelContainer*>(reader.getContents(hkRootLevelContainerClass.getName()));

		hkOstream nativeFile(nativeFileName.GetBufPtr());
		hkBinaryPackfileWriter writer;
		hkPackfileWriter::Options options;
		options.m_writeMetaInfo = false;

		if (bTargetXbox360)
			options.m_layout = hkStructureLayout::Xbox360LayoutRules;
		else if (bTargetPS3)
			options.m_layout = hkStructureLayout::GccPs3LayoutRules;

		if (type == RESOURCETYPE_SKELETON_ANIM)
		{
			hkaAnimationContainer* ac = static_cast<hkaAnimationContainer*>(container->findObjectByType(hkaAnimationContainerClass.getName()));
			writer.setContents(ac, hkaAnimationContainerClass);
		}
		else if (type == RESOURCETYPE_SKELETON_MODEL)
		{
			hkaAnimationContainer* ac = static_cast<hkaAnimationContainer*>(container->findObjectByType(hkaAnimationContainerClass.getName()));
			writer.setContents(ac, hkaAnimationContainerClass);
		}


		writer.save(nativeFile.getStreamWriter(), options);
	}

	delete[] pNonNativeData;


}













namespace physics
{
struct TEntityActivationListener : public hkpEntityActivationListener
{






	virtual void entityDeactivatedCallback(hkpEntity* pEntity) // FUNCTION: SHH 0x10f9e110 // FUNCTION: SHH360 0x829c7ab0
	{
		TRigidBody* rb = (TRigidBody*)pEntity->getUserData();
		if (rb)
		{
			rb->GetOwner()->Event_DeactivatedByPhysics();
			rb->UpdateLists();
			hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0x55, 0xff, 0x55, 0xff), (hkUlong)pEntity->getCollidableRw(), 0);
		}
	}







	virtual void entityActivatedCallback(hkpEntity* pEntity) // FUNCTION: SHH 0x10f9e1b0 // FUNCTION: SHH360 0x829c7b40
	{
		TRigidBody* rb = (TRigidBody*)pEntity->getUserData();
		if (rb)
		{
			rb->GetOwner()->Event_ActivatedByPhysics();
			rb->UpdateLists();
			hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0xff, 0x55, 0x55, 0xff), (hkUlong)pEntity->getCollidableRw(), 0);
		}
	}
};

TEntityActivationListener g_EntityActivationListener;
int g_numBodies;
}








physics::TRigidBody::TRigidBody(IObject* owner, const physics::TRigidBodyProps& props, hkpRigidBody* rb) // FUNCTION: SHH 0x10f9aec0 // FUNCTION: SHH360 0x829c7bd0
	: TCollisionRep(owner), m_keyframeTarget(true), m_keyframeDirty(false), m_linkedObject(0), m_meshRefIndex(0), m_props(props), m_identityTransform(false), m_ToSlayerTransform(true), m_InitialOffset(true), m_rigidBody(0), m_shape(0)
{
	m_PreStepNode.SetEntityNodeData(this);
	m_PostStepNode.SetEntityNodeData(this);
	SetAllocationMark(11);
	m_pSurfaceMaterial = props.m_pSurfaceMaterial;
	++g_numBodies;
	Instance()->RegisterEntity(this);
	rb->addReference();
	m_rigidBody = rb;
	m_rigidBody->setUserData(reinterpret_cast<unsigned long>(this));
	m_shape = rb->getCollidable()->getShape();
	const_cast<hkpShape*>(m_shape)->setUserData(reinterpret_cast<unsigned long>(this));
	m_rigidBody->m_collidable.setCollisionFilterInfo(m_props.m_myClass);
	m_rigidBody->addEntityActivationListener(&g_EntityActivationListener);
	if (owner)
	{
		m_InitialOffset = ToSlayerTransform(m_rigidBody->getTransform());
		m_identityTransform = Matrix4Compare(m_InitialOffset, TMatrix4::IDENTITY, 0.01f);
		if (m_identityTransform)
			m_InitialOffset.Identity();
		else
			Matrix4Inverse(&m_ToSlayerTransform, &m_InitialOffset);
		TMatrix4 RigidBodyWorld;
		CreateRigidBodyTransform(RigidBodyWorld, owner->Mtx_GetWorld());
		m_rigidBody->setPositionAndRotation(ToHavokVector(RigidBodyWorld.rl), ToHavokRotation(RigidBodyWorld));
	}
	UpdateProps(m_props);
#ifdef _XBOX
	if (!m_rigidBody->isFixedOrKeyframed())
	{
		m_props.m_motionType = TRigidBodyProps::Dynamic;
		m_rigidBody->m_collidable.setAllowedPenetrationDepth(0.05f);
	}
#else
	if (m_props.m_motionType == TRigidBodyProps::Dynamic && !m_rigidBody->isFixedOrKeyframed())
		m_rigidBody->m_collidable.setAllowedPenetrationDepth(0.05f);
#endif
	SetMotionType(m_props.m_motionType);
	ClearAllocationMark();
}



physics::TRigidBody::TRigidBody(IObject* owner, const physics::TRigidBodyProps& props, const hkpShape* shape) // FUNCTION: SHH 0x10f9b410 // FUNCTION: SHH360 0x829c7f98
	: TCollisionRep(owner), m_keyframeTarget(true), m_keyframeDirty(false), m_linkedObject(0), m_meshRefIndex(0), m_props(props), m_identityTransform(false), m_ToSlayerTransform(true), m_InitialOffset(true), m_rigidBody(0), m_shape(shape)
{
	m_PreStepNode.SetEntityNodeData(this);
	m_PostStepNode.SetEntityNodeData(this);
	SetAllocationMark(11);
	m_pSurfaceMaterial = props.m_pSurfaceMaterial;
	++g_numBodies;
	if (this == reinterpret_cast<TRigidBody*>(0xf1c8f260))
	{
		int i = 1; // RULE-EXCEPTION: R36, retail leaves a debug address breakpoint guard
	}
	TPhysicsManager::Instance()->RegisterEntity(this);
	shape->addReference();
	Construct(shape, owner);
	if (owner)
	{
		TMatrix4 RigidBodyWorld;
		CreateRigidBodyTransform(RigidBodyWorld, owner->Mtx_GetWorld());
		m_rigidBody->setPositionAndRotation(ToHavokVector(RigidBodyWorld.rl), ToHavokRotation(RigidBodyWorld));
	}
	m_rigidBody->m_collidable.setCollisionFilterInfo(m_props.m_myClass);
	m_rigidBody->addEntityActivationListener(&g_EntityActivationListener);
	ClearAllocationMark();
}

physics::TRigidBody::~TRigidBody() // FUNCTION: SHH 0x10f9b7a0 // FUNCTION: SHH360 0x829c71d0
{
	--g_numBodies;
	if (this == reinterpret_cast<TRigidBody*>(0xf1c8f260))
	{
		int i = 1; // RULE-EXCEPTION: R36, retail leaves a debug address breakpoint guard
	}
	RemoveFromWorld();
	if (m_rigidBody->getEntityActivationListeners().indexOf(&g_EntityActivationListener) >= 0)
		m_rigidBody->removeEntityActivationListener(&g_EntityActivationListener);
	for (int i = 0; i < m_constraints.Length(); ++i)
		m_constraints[i]->RemoveReference(this);
	m_constraints.Clear();
	Disable();
	TPhysicsManager::Instance()->UnregisterEntity(this);
	m_rigidBody->removeReference();
	if (m_shape)
		m_shape->removeReference();
	m_shape = 0;
	m_rigidBody = 0;
}

void physics::TRigidBody::Teleport(const TMatrix4& transform) // FUNCTION: SHH 0x10f9b9b0 // FUNCTION: SHH360 0x829c6cc0
{
	SetWorldTransform(transform);
}

float physics::TRigidBody::GetMass() const // FUNCTION: SHH 0x10f9b9d0 // FUNCTION: SHH360 0x829c5a90
{
	return m_rigidBody->getMass();
}

void physics::TRigidBody::Init() // FUNCTION: SHH 0x10f9ba00 // FUNCTION: SHH360 0x829c6d00
{
	if (m_enabled)
		AddToWorld();
	UpdateLinkedObject();



}

void physics::TRigidBody::PreStep(float invElapsed) // FUNCTION: SHH 0x10f9ba30 // FUNCTION: SHH360 0x829c6d80
{
	ApplyKeyframe(invElapsed);
}

void physics::TRigidBody::PostStep(float elapsed) // FUNCTION: SHH 0x10f9ba50 // FUNCTION: SHH360 0x829c6d88
{
	UpdateLinkedObject();
}

void physics::TRigidBody::UpdateLists() // FUNCTION: SHH 0x10f9ba70 // FUNCTION: SHH360 0x829c7570
{
	DisablePreStep();
	DisablePostStep();
	if (!IsEnabled() || !m_rigidBody->getWorld() || (m_props.m_motionType == TRigidBodyProps::Dynamic && !m_rigidBody->isActive()))
		return;
	if (m_props.m_motionType == TRigidBodyProps::Keyframed)
		EnablePreStep();
	if ((m_props.m_motionType == TRigidBodyProps::Dynamic && m_rigidBody->isActive()) || (m_linkedObject && m_linkedObject != m_owner && m_props.m_motionType == TRigidBodyProps::Keyframed))
		EnablePostStep();
}

void physics::TRigidBody::Event_AddedToWorld() // FUNCTION: SHH 0x10f9bb60 // FUNCTION: SHH360 0x829c76a8
{
	UpdateLists();
}


void physics::TRigidBody::Event_RemovedFromWorld() // FUNCTION: SHH 0x10f9bb80 // FUNCTION: SHH360 0x829c76b0
{
	UpdateLists();
}


void physics::TRigidBody::AddToWorld() // FUNCTION: SHH 0x10f9bba0 // FUNCTION: SHH360 0x829c5aa0
{
	physics::SetAllocationMark(11);
	physics::AddToWorld(m_rigidBody);
	physics::ClearAllocationMark();
}

void physics::TRigidBody::RemoveFromWorld() // FUNCTION: SHH 0x10f9bbd0 // FUNCTION: SHH360 0x829c6560
{
	physics::RemoveFromWorld(m_rigidBody);
	hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0x55, 0xff, 0x55, 0xff), (hkUlong)m_rigidBody->getCollidableRw(), 0);

}

void physics::TRigidBody::Enable() // FUNCTION: SHH 0x10f9bc30 // FUNCTION: SHH360 0x829c5ae0
{
	m_enabled = true;
	AddToWorld();
}

void physics::TRigidBody::EnableConstraints() // FUNCTION: SHH 0x10f9bc50 // FUNCTION: SHH360 0x829c6de0
{
	for (int i = 0; i < m_constraints.Length(); i++)
		m_constraints[i]->Enable();
}

void physics::TRigidBody::Disable() // FUNCTION: SHH 0x10f9bcb0 // FUNCTION: SHH360 0x829c65d0
{
	m_enabled = false;
	RemoveFromWorld();
}

void physics::TRigidBody::DisableConstraints() // FUNCTION: SHH 0x10f9bcd0 // FUNCTION: SHH360 0x829c6e90
{
	for (int i = 0; i < m_constraints.Length(); i++)
		m_constraints[i]->Disable();
}




void physics::TRigidBody::CreateWorldTransform(TMatrix4& transform) const // FUNCTION: SHH 0x10f9bd30 // FUNCTION: SHH360 0x829c65e0
{
	if (m_identityTransform)
		transform = ToSlayerTransform(m_rigidBody->getTransform());
	else
	{
		TMatrix4 rigidBodyTransform = ToSlayerTransform(m_rigidBody->getTransform());
		transform = m_ToSlayerTransform * rigidBodyTransform;
	}
}

void physics::TRigidBody::CreateRigidBodyTransform(TMatrix4& rigidBodyTransform, const TMatrix4& FromSlayerObject) const // FUNCTION: SHH 0x10f9be10 // FUNCTION: SHH360 0x829c6698
{
	if (m_identityTransform)
		rigidBodyTransform = FromSlayerObject;
	else
		rigidBodyTransform = m_InitialOffset * FromSlayerObject;
}


void physics::TRigidBody::UpdateLinkedObject() // FUNCTION: SHH 0x10f9be90 // FUNCTION: SHH360 0x829c6738
{
	if (m_linkedObject)
	{
		TMatrix4 tm;
		CreateWorldTransform(tm);
		m_linkedObject->Mtx_SetWorld(tm, false);
	}
}





























































void physics::TRigidBody::GetAABB(TBoundBox& output) // FUNCTION: SHH 0x10f9bee0 // FUNCTION: SHH360 0x829c6790
{
#ifdef _XBOX
	ASSERT(m_shape);
#else




	ASSERT(m_shape);
#endif
	hkAabb aabb;
	m_shape->getAabb(m_rigidBody->getTransform(), 0.0f, aabb);
	output.m_vMin = ToSlayerVector(aabb.m_min);
	output.m_vMax = ToSlayerVector(aabb.m_max);
}

void physics::TRigidBody::SetLinkedObject(IObject* object) // FUNCTION: SHH 0x10f9c020 // FUNCTION: SHH360 0x829c76b8
{
	m_linkedObject = object;
	UpdateLists();
}

const char* physics::TRigidBody::GetName() const // FUNCTION: SHH 0x10f9c040 // FUNCTION: SHH360 0x829c5b28
{
	return m_rigidBody->getName();
}

void physics::TRigidBody::ApplyKeyframe(float invElapsed) // FUNCTION: SHH 0x10f9c060 // FUNCTION: SHH360 0x829c68b8
{
	if (!m_keyframeDirty)
		return;
	m_keyframeDirty = false;
	hkTransform tm;
	tm.setRotation(ToHavokRotation(m_keyframeTarget));
	tm.getTranslation() = ToHavokVector(m_keyframeTarget.rl);
	const hkTransform& current = m_rigidBody->getTransform();
	hkQuaternion q;
	q.set(tm.getRotation());
	hkpKeyFrameUtility::applyHardKeyFrame(tm.getTranslation(), q, invElapsed, m_rigidBody);
}

void physics::TRigidBody::Construct(const hkpShape* shape, IObject* owner) // FUNCTION: SHH 0x10f9c170 // FUNCTION: SHH360 0x829c76c0
{
	hkpRigidBodyCinfo info;
	info.m_shape = shape;
	info.m_linearDamping = m_props.m_data.m_linearDamping;
	info.m_angularDamping = m_props.m_data.m_angularDamping;
	info.m_friction = m_props.m_data.m_friction;
	info.m_restitution = m_props.m_data.m_restitution;
	info.m_maxLinearVelocity = ToHavokUnits(m_props.m_data.m_maxLinearVelocity);
	if (m_props.IsKeyframed())
		info.m_maxLinearVelocity = 5000.0f;
#ifdef _XBOX
	if (0.0f == m_props.m_data.m_mass)
#else
	if (0.0 == m_props.m_data.m_mass)
#endif
	{
		info.m_mass = m_props.m_data.m_mass;
	}
	else
	{
		hkpMassProperties massProps;
		hkpInertiaTensorComputer::computeShapeVolumeMassProperties(shape, m_props.m_data.m_mass, massProps);
		info.m_inertiaTensor = massProps.m_inertiaTensor;
		info.m_mass = massProps.m_mass;
		info.m_centerOfMass = massProps.m_centerOfMass;
		float a = info.m_inertiaTensor(0, 0);
		float b = info.m_inertiaTensor(1, 1);
		float c = info.m_inertiaTensor(2, 2);
		float max = MMax(a, MMax(b, c));
		float min = MMin(a, MMin(b, c));
		if (min <= max * 0.1f)
		{
			if (min == a)
				info.m_inertiaTensor(0, 0) = (max + min) * 0.2f;
			else if (min == b)
				info.m_inertiaTensor(1, 1) = (max + min) * 0.2f;
			else
				info.m_inertiaTensor(2, 2) = (max + min) * 0.2f;
		}
	}
	switch (m_props.m_motionType)
	{
	case TRigidBodyProps::Dynamic:
		info.m_motionType = hkpMotion::MOTION_DYNAMIC;
		info.m_qualityType = HK_COLLIDABLE_QUALITY_MOVING;
		break;
	case TRigidBodyProps::Fixed:
		info.m_motionType = hkpMotion::MOTION_FIXED;
		info.m_qualityType = HK_COLLIDABLE_QUALITY_FIXED;
		break;
	case TRigidBodyProps::Projectile:
		info.m_motionType = hkpMotion::MOTION_DYNAMIC;
		info.m_qualityType = HK_COLLIDABLE_QUALITY_BULLET;
		break;
	case TRigidBodyProps::Keyframed:
		info.m_motionType = hkpMotion::MOTION_KEYFRAMED;
		info.m_qualityType = HK_COLLIDABLE_QUALITY_KEYFRAMED;
		break;
	default:
		info.m_motionType = hkpMotion::MOTION_DYNAMIC;
		info.m_qualityType = HK_COLLIDABLE_QUALITY_DEBRIS;
		break;
	}
	m_rigidBody = factory::InstantiateHavokClass<hkpRigidBody>(info);
	m_rigidBody->setName(*m_props.m_data.m_name);
	m_rigidBody->setUserData(reinterpret_cast<unsigned long>(this));
	const_cast<hkpShape*>(m_shape)->setUserData(reinterpret_cast<unsigned long>(this));
	UpdateLists();
}

bool physics::TRigidBody::IsFixedOrKeyframed() const // FUNCTION: SHH 0x10f9c640 // FUNCTION: SHH360 0x829c69a8
{
	return m_rigidBody->isFixedOrKeyframed();
}

bool physics::TRigidBody::IsFixed() const // FUNCTION: SHH 0x10f9c670 // FUNCTION: SHH360 0x829c69e0
{
	return m_rigidBody->isFixed();
}
bool physics::TRigidBody::IsActive() const // FUNCTION: SHH 0x10f9c6b0 // FUNCTION: SHH360 0x829c5b38
{
	return m_rigidBody->isActive();
}
void physics::TRigidBody::UpdateProps(const physics::TRigidBodyProps& props) // FUNCTION: SHH 0x10f9c6e0 // FUNCTION: SHH360 0x829c6f40
{
	m_props = props;
	if (props.m_overrideData && !m_rigidBody->isFixedOrKeyframed())
	{
		m_rigidBody->setMass(props.m_data.m_mass);
		m_rigidBody->setLinearDamping(props.m_data.m_linearDamping);
		m_rigidBody->setAngularDamping(ToHavokUnits(props.m_data.m_angularDamping));
		m_rigidBody->getMaterial().setFriction(props.m_data.m_friction);
		m_rigidBody->getMaterial().setRestitution(props.m_data.m_restitution);
		if (m_rigidBody->getWorld())
		{
#ifdef _XBOX
			physics::Instance()->GetWorld()->GetHavokWorld()->updateCollisionFilterOnEntity(m_rigidBody, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
#else
			TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->updateCollisionFilterOnEntity(m_rigidBody, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
#endif
		}
	}
}

void physics::TRigidBody::SetWorldTarget(const TMatrix4& world) // FUNCTION: SHH 0x10f9c8d0 // FUNCTION: SHH360 0x829c5b78
{
	m_keyframeDirty = true;
	m_keyframeTarget = world;
}

TMatrix4 physics::TRigidBody::GetWorldTransform() const // FUNCTION: SHH 0x10f9c900 // FUNCTION: SHH360 0x829c6a78
{
	return ToSlayerTransform(m_rigidBody->getTransform());
}

TVector physics::TRigidBody::GetLinearVelocity() const // FUNCTION: SHH 0x10f9c940 // FUNCTION: SHH360 0x829c6ab0
{
	return ToSlayerVector(m_rigidBody->getLinearVelocity());
}

TVector physics::TRigidBody::GetAngularVelocity() const // FUNCTION: SHH 0x10f9c970 // FUNCTION: SHH360 0x829c6af8
{
	return ToSlayerVector(m_rigidBody->getAngularVelocity());
}

void physics::TRigidBody::SetWorldTransform(const TMatrix4& world) // FUNCTION: SHH 0x10f9c9a0 // FUNCTION: SHH360 0x829c6b40
{
	m_rigidBody->setTransform(ToHavokTransform(world));
}

void physics::TRigidBody::SetLinearVelocity(const TVector& velocity) // FUNCTION: SHH 0x10f9c9e0 // FUNCTION: SHH360 0x829c5ba8
{
	m_rigidBody->setLinearVelocity(ToHavokVector(velocity));
}

void physics::TRigidBody::SetAngularVelocity(const TVector& velocity) // FUNCTION: SHH 0x10f9ca50 // Verify the Havok activation and angular-velocity call sites. // FUNCTION: SHH360 0x829c5c38
{
	m_rigidBody->setAngularVelocity(hkVector4(velocity.x, velocity.y, velocity.z, 0.0f));
}

void physics::TRigidBody::ApplyLinearImpulse(const TVector& impulse) // FUNCTION: SHH 0x10f9cb00 // FUNCTION: SHH360 0x829c5cb8
{
	m_rigidBody->applyLinearImpulse(ToHavokVector(impulse));
}

void physics::TRigidBody::ApplyPointImpulse(const TVector& impulse, const TVector& point) // FUNCTION: SHH 0x10f9cb70 // FUNCTION: SHH360 0x829c5d48
{
	m_rigidBody->applyPointImpulse(ToHavokVector(impulse), ToHavokVector(point));
}

void physics::TRigidBody::ApplyAngularImpulse(const TRotation& impulse) // FUNCTION: SHH 0x10f9cbf0 // FUNCTION: SHH360 0x829c5e18
{
	m_rigidBody->applyAngularImpulse(ToHavokVector(impulse));
}

void physics::TRigidBody::ApplyForce(float elapsed, const TVector& force) // FUNCTION: SHH 0x10f9cc60 // FUNCTION: SHH360 0x829c5e78
{
	m_rigidBody->applyForce(elapsed, ToHavokVector(force));
}

void physics::TRigidBody::ApplyForce(float elapsed, const TVector& force, const TVector& point) // FUNCTION: SHH 0x10f9ccd0 // FUNCTION: SHH360 0x829c5f18
{
	m_rigidBody->applyForce(elapsed, ToHavokVector(force), ToHavokVector(point));
}

void physics::TRigidBody::ApplyTorque(float elapsed, const TRotation& torque) // FUNCTION: SHH 0x10f9cd60 // FUNCTION: SHH360 0x829c5ff8
{
	m_rigidBody->applyTorque(elapsed, ToHavokVector(torque));
}

physics::TRigidBodyProps::TMotionType physics::TRigidBody::GetMotionType() // FUNCTION: SHH 0x10f9cdd0 // FUNCTION: SHH360 0x829c6b80
{
	if (m_rigidBody)
	{
		switch (m_rigidBody->getMotionType())
		{
		case hkpMotion::MOTION_FIXED:
			return TRigidBodyProps::Fixed;
		case hkpMotion::MOTION_KEYFRAMED:
			return TRigidBodyProps::Keyframed;
		}
	}
	return TRigidBodyProps::Dynamic;
}



















void physics::TRigidBody::SetMotionType(physics::TRigidBodyProps::TMotionType eMotionType) // FUNCTION: SHH 0x10f9ce20 // FUNCTION: SHH360 0x829c7968
{
	switch (eMotionType)
	{
	case TRigidBodyProps::Fixed:
		m_rigidBody->setQualityType(HK_COLLIDABLE_QUALITY_FIXED);
		m_rigidBody->setMotionType(hkpMotion::MOTION_FIXED, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
		break;
	case TRigidBodyProps::Keyframed:
		m_rigidBody->setQualityType(HK_COLLIDABLE_QUALITY_KEYFRAMED);
		m_rigidBody->setMotionType(hkpMotion::MOTION_KEYFRAMED, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
		break;
	case TRigidBodyProps::Dynamic:
		if (m_rigidBody->getMotionType() == hkpMotion::MOTION_FIXED)
		{
			Warning(WARNING_Programming, "Attempting to set fixed body to dynamic");
			break;
		}
		m_rigidBody->setQualityType(HK_COLLIDABLE_QUALITY_MOVING);
		m_rigidBody->setMotionType(hkpMotion::MOTION_DYNAMIC, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
		break;
	default:
#ifdef _XBOX
		ASSERTMSG(NULL, TString("Bad motion type for %s.", m_owner->m_instanceName.ToCharPtr()));
#else




		ASSERTMSG(NULL, TString("Bad motion type for %s.", m_owner->m_instanceName.ToCharPtr()));
#endif
		break;
	}
	m_props.m_motionType = eMotionType;
	UpdateLists();
}

unsigned int physics::TRigidBody::GetActualPhysClass() const // FUNCTION: SHH 0x10f9d040 // FUNCTION: SHH360 0x829c6070
{
	if (!m_rigidBody)
		return 0;
	return hkpGroupFilter::getLayerFromFilterInfo(m_rigidBody->getCollisionFilterInfo());


}


void physics::TRigidBody::EnablePreStep() // FUNCTION: SHH 0x10f9d080 // FUNCTION: SHH360 0x829c6090
{
	TPhysicsManager::Instance()->MoveToPreStepList(this);
}


void physics::TRigidBody::DisablePreStep() // FUNCTION: SHH 0x10f9d0d0 // FUNCTION: SHH360 0x829c7028
{
	m_PreStepNode.RemoveFromList();
}


void physics::TRigidBody::EnablePostStep() // FUNCTION: SHH 0x10f9d0f0 // FUNCTION: SHH360 0x829c60f8
{
	TPhysicsManager::Instance()->MoveToPostStepList(this);
}


void physics::TRigidBody::DisablePostStep() // FUNCTION: SHH 0x10f9d140 // FUNCTION: SHH360 0x829c7060
{
	m_PostStepNode.RemoveFromList();
}

void physics::TRigidBody::Deactivate() // FUNCTION: SHH 0x10f9d160
{
	if (m_rigidBody && m_rigidBody->isActive())
		m_rigidBody->deactivate();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f9db50 ??1hkErrStream@@UAE@XZ // FUNCTION: SHH360 0x829c5a68
// FUNCTION: SHH 0x10f9dcb0 ??_ETRigidBody@physics@@UAEPAXI@Z // FUNCTION: SHH360 0x829c7f48
// FUNCTION: SHH 0x10f9dcf0 ??0TRigidBodyProps@physics@@QAE@ABU01@@Z // FUNCTION: SHH360 0x829c6c18
// FUNCTION: SHH 0x10f9dd70 ??0TRigidBodyData@physics@@QAE@ABU01@@Z // FUNCTION: SHH360 0x829c64c8
// FUNCTION: SHH 0x10f9e0d0 ??_EhkpEntityActivationListener@@UAEPAXI@Z // FUNCTION: SHH360 0x829c59d0
// FUNCTION: SHH 0x10f9e250 ??_GTEntityActivationListener@physics@@UAEPAXI@Z // FUNCTION: SHH360 0x829c6480
// FUNCTION: SHH 0x10f9df10 ??0hkpMassProperties@@QAE@XZ // hkVector4::setZero4 inlined in retail // FUNCTION: SHH360 0x829c5920
// FUNCTION: SHH 0x10f9dfc0 ??$InstantiateHavokClass@VhkpRigidBody@@VhkpRigidBodyCinfo@@@factory@physics@@YAPAVhkpRigidBody@@AAVhkpRigidBodyCinfo@@@Z // FUNCTION: SHH360 0x829c61f0
// FUNCTION: SHH 0x10f9e080 ??3hkpEntity@@SAXPAX@Z

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x829c5558 ?getTranslation@hkTransform@@QAAAAVhkVector4@@XZ
// FUNCTION: SHH360 0x829c5568 ?setUserData@hkpShape@@QAAXK@Z
// FUNCTION: SHH360 0x829c5580 ?setName@hkpWorldObject@@QAAXPBD@Z
// FUNCTION: SHH360 0x829c5598 ?getAngularVelocity@hkpMotion@@QBAABVhkVector4@@XZ
// FUNCTION: SHH360 0x829c5750 ?getMass@hkpRigidBody@@QBAMXZ
// FUNCTION: SHH360 0x829c5758 ?getAngularVelocity@hkpRigidBody@@QBAABVhkVector4@@XZ
// FUNCTION: SHH360 0x829c5760 ?applyPointImpulse@hkpRigidBody@@QAAXABVhkVector4@@0@Z
// FUNCTION: SHH360 0x829c57a0 ?applyAngularImpulse@hkpRigidBody@@QAAXABVhkVector4@@@Z
// FUNCTION: SHH360 0x829c57f0 ?applyForce@hkpRigidBody@@QAAXMABVhkVector4@@@Z
// FUNCTION: SHH360 0x829c5850 ?applyForce@hkpRigidBody@@QAAXMABVhkVector4@@0@Z
// FUNCTION: SHH360 0x829c58a0 ?applyTorque@hkpRigidBody@@QAAXMABVhkVector4@@@Z
// FUNCTION: SHH360 0x829c5900 ?setLinearDamping@hkpRigidBody@@QAAXM@Z
// FUNCTION: SHH360 0x829c5908 ?setAngularDamping@hkpRigidBody@@QAAXM@Z
// FUNCTION: SHH360 0x829c5910 ?getCollisionFilterInfo@hkpRigidBody@@QBAIXZ
// FUNCTION: SHH360 0x829c5918 ?setQualityType@hkpRigidBody@@QAAXW4hkpCollidableQualityType@@@Z
// FUNCTION: SHH360 0x829c59a8 ?IsKeyframed@TRigidBodyProps@physics@@QBA_NXZ
// FUNCTION: SHH360 0x829c59c0 ??1hkpEntityActivationListener@@UAA@XZ
// FUNCTION: SHH360 0x829c5a18 ??0Options@hkPackfileWriter@@QAA@XZ
// FUNCTION: SHH360 0x829c5a70 ??1TEntityActivationListener@physics@@UAA@XZ
// FUNCTION: SHH360 0x829c5a80 ??0hkpEntityActivationListener@@QAA@XZ
// FUNCTION: SHH360 0x829c6170 ?SetEntityNodeData@?$TEntityNode@UTRigidBody@physics@@@@QAAXPAUTRigidBody@physics@@@Z
// FUNCTION: SHH360 0x829c6178 ??0?$hkSmallArray@PAVhkpEntityActivationListener@@@@QAA@XZ
// FUNCTION: SHH360 0x829c6190 ?indexOf@?$hkSmallArray@PAVhkpEntityActivationListener@@@@QBAHABQAVhkpEntityActivationListener@@@Z
// FUNCTION: SHH360 0x829c61d8 ??0?$hkSmallArray@PAVhkpEntityListener@@@@QAA@XZ
// FUNCTION: SHH360 0x829c6470 ??0TEntityActivationListener@physics@@QAA@XZ
// FUNCTION: SHH360 0x829c69f8 ??4TRigidBodyProps@physics@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x829c70f8 ??0ExtendedListeners@hkpEntity@@QAA@XZ
// FUNCTION: SHH360 0x829c55b0 ??2hkpEntity@@SAPAXI@Z
// FUNCTION: SHH360 0x829c5570 ?getCollisionFilterInfo@hkpTypedBroadPhaseHandle@@QBAIXZ
// FUNCTION: SHH360 0x829c5578 ?getBroadPhaseHandle@hkpCollidable@@QBAPBVhkpTypedBroadPhaseHandle@@XZ
// FUNCTION: SHH360 0x829c55a0 ?setLinearDamping@hkpMotion@@QAAXM@Z
// FUNCTION: SHH360 0x829c55a8 ?setAngularDamping@hkpMotion@@QAAXM@Z
// FUNCTION: SHH360 0x829c6160 ??4?$hkEnum@W4MotionType@hkpMotion@@C@@QAAXW4MotionType@hkpMotion@@@Z
// FUNCTION: SHH360 0x829c6168 ??4?$hkEnum@W4hkpCollidableQualityType@@C@@QAAXW4hkpCollidableQualityType@@@Z
// FUNCTION: SHH360 0x829c55f8 ??2ExtendedListeners@hkpEntity@@SAPAXI@Z

// FUNCTION: SHH360 0x831956f8 static ??__Eg_EntityActivationListener@physics@@YAXXZ
// FUNCTION: SHH360 0x832e0150 static ??__Fg_EntityActivationListener@physics@@YAXXZ
