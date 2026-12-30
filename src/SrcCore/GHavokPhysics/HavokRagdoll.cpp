#include "HavokRagdoll.h"
#include "HavokRigidBodyApi.h"
#include "../GCore/GObjects/IObject.h"
#include "../GMesh/GMMesh.h"
#include "../../Slayer/Engine/EAnimation/HavokAnimationAPI.h"
#include "StdMathVector.h"
#include "StdMemory.h"
#include "StdAssert.h"
#include "HavokPhysicsManager.h"
#include "HavokWorld.h"
#include "HavokWorldApi.h"
#include "../GCore/THavokRagdollManager.h"
#include "HavokMapper.h"
#include "HavokConstraintApi.h"
static const float INCH_TO_METER = 0.0254f;
static const float METER_TO_INCH = 39.37007874f;

physics::TRagdoll::TGlobalMotorSettings physics::TRagdoll::m_globalMotorSettings;















physics::TRagdoll::TRagdoll(hkaRagdollInstance* hvkRagdoll) // FUNCTION: SHH 0x10f96c20 // FUNCTION: SHH360 0x829c2cc8
	: m_RagdollSetup(false), m_Owner(0), m_RagdollMgr(0), m_bActive(false)
{
	if (!hvkRagdoll) { ASSERTMSG(hvkRagdoll, TString("Ragdoll will not be created")); }
	else
	{
		m_RagdollInstance = hvkRagdoll;
		m_RagdollInstance->addReference();
	}







}

physics::TRagdoll::~TRagdoll() // FUNCTION: SHH 0x10f96d70 // FUNCTION: SHH360 0x829c3240
{
	if (m_RagdollInstance)
	{
		if (m_RagdollInstance->getWorld())
			m_RagdollInstance->removeFromWorld();
		delete m_RagdollInstance;
	}
	m_RagdollInstance = 0;






}















unsigned int physics::TRagdoll::GetNumRigidBodies() // FUNCTION: SHH 0x10f96e50 // FUNCTION: SHH360 0x829c2d88
{
	return m_RagdollInstance->getNumBones();
}

void physics::TRagdoll::GetReferencePoseInLocalSpace(hkLocalBuffer<hkQsTransform>& pose) // FUNCTION: SHH 0x10f96e70 // FUNCTION: SHH360 0x829c35b8
{
	MemCpy(pose.begin(), m_RagdollInstance->m_skeleton->m_referencePose, m_RagdollInstance->m_skeleton->m_numBones * sizeof(hkQsTransform));
}


void physics::TRagdoll::GetAnimationPoseInLocalSpace(hkLocalBuffer<hkQsTransform>& pose) // FUNCTION: SHH 0x10f96eb0 // FUNCTION: SHH360 0x829c3c10
{
	hkaPose* pPose = m_hvkSkel->GetCurrentPose();
	const hkaSkeleton* pSkel = pPose->getSkeleton();
	MemCpy(pose.begin(), pPose->getPoseLocalSpace().begin(), pSkel->m_numBones * sizeof(hkQsTransform));
	ConvertPoseToMeters(pose, pPose->getSkeleton()->m_numBones);
}

void physics::TRagdoll::GetReferencePose(hkLocalBuffer<hkQsTransform>& localPose, hkLocalBuffer<hkQsTransform>& modelPose) // FUNCTION: SHH 0x10f96f30 // FUNCTION: SHH360 0x829c35e0
{
	GetReferencePoseInLocalSpace(localPose);
	hkaSkeletonUtils::transformLocalPoseToModelPose(m_RagdollInstance->m_skeleton->m_numBones, m_RagdollInstance->m_skeleton->m_parentIndices, localPose.begin(), modelPose.begin());
}

void physics::TRagdoll::GetAnimationPose(hkLocalBuffer<hkQsTransform>& localPose, hkLocalBuffer<hkQsTransform>& modelPose) // FUNCTION: SHH 0x10f96f90 // FUNCTION: SHH360 0x829c3c78
{
	hkaPose* pPose = m_hvkSkel->GetCurrentPose();
	GetAnimationPoseInLocalSpace(localPose);
	hkaSkeletonUtils::transformLocalPoseToModelPose(pPose->getSkeleton()->m_numBones, pPose->getSkeleton()->m_parentIndices, localPose.begin(), modelPose.begin());
}

void physics::TRagdoll::ConvertPoseToMeters(hkLocalBuffer<hkQsTransform>& pose, unsigned int numBones) // FUNCTION: SHH 0x10f97000 // Verify the three inch-to-meter constant relocations. // FUNCTION: SHH360 0x829c3640
{

	for (unsigned int i = 0; i < numBones; ++i)
	{
		pose.begin()[i].m_translation(0) *= INCH_TO_METER;
		pose.begin()[i].m_translation(1) *= INCH_TO_METER;
		pose.begin()[i].m_translation(2) *= INCH_TO_METER;
	}
}

void physics::TRagdoll::ConvertPoseToInches(hkLocalBuffer<hkQsTransform>& pose, unsigned int numBones) // FUNCTION: SHH 0x10f970f0 // Verify the three meter-to-inch constant relocations. // FUNCTION: SHH360 0x829c37a0
{

	for (unsigned int i = 0; i < numBones; ++i)
	{
		pose.begin()[i].m_translation(0) *= METER_TO_INCH;
		pose.begin()[i].m_translation(1) *= METER_TO_INCH;
		pose.begin()[i].m_translation(2) *= METER_TO_INCH;
	}
}

int physics::TRagdoll::GetNumAnimBones() // FUNCTION: SHH 0x10f971e0 // FUNCTION: SHH360 0x829c2d98
{
	return m_hvkSkel->GetCurrentPose()->getSkeleton()->m_numBones;



}

int physics::TRagdoll::GetNumRagdollBones() // FUNCTION: SHH 0x10f97210 // FUNCTION: SHH360 0x829c2db0
{
	return m_RagdollInstance->m_skeleton->m_numBones;
}

void physics::TRagdoll::GetRagdollPoseInLocalSpace(hkLocalBuffer<hkQsTransform>& pose) // FUNCTION: SHH 0x10f97230 // FUNCTION: SHH360 0x829c2dc0
{

}

physics::TRagdoll::TGlobalMotorSettings::TGlobalMotorSettings() // FUNCTION: SHH 0x10f97240 // FUNCTION: SHH360 0x829c2dc8
{
	m_maxForce = 40.0f;
	m_tau = 0.8f;
	m_proportionalRecoveryVelocity = 2.0f;
	m_constantRecoveryVelocity = 1.0f;
}

void physics::TRagdoll::SetKeyframedBonesFromAnim(float elapsed, const TMatrix4& modelToWorld) // FUNCTION: SHH 0x10f97290 // FUNCTION: SHH360 0x829c3cf8
{
	hkLocalBuffer<hkQsTransform> ragdollModelSpace(GetNumRagdollBones());
	hkLocalBuffer<hkQsTransform> ragdollLocalSpace(GetNumRagdollBones());
	hkLocalBuffer<hkQsTransform> animPose_ModelSpace(GetNumAnimBones());
	hkLocalBuffer<hkQsTransform> animPose_LocalSpace(GetNumAnimBones());

	TRagdollMapper* pMapper = m_RagdollMgr->GetMapper();

	hkQsTransform worldFromModel;
	worldFromModel.set4x4ColumnMajor(&modelToWorld.rx.x);
	worldFromModel.m_translation(0) *= INCH_TO_METER;
	worldFromModel.m_translation(1) *= INCH_TO_METER;
	worldFromModel.m_translation(2) *= INCH_TO_METER;

	GetReferencePose(ragdollLocalSpace, ragdollModelSpace);
	GetAnimationPose(animPose_LocalSpace, animPose_ModelSpace);
	pMapper->MapPoseStoR(animPose_ModelSpace.begin(), ragdollLocalSpace.begin(), ragdollModelSpace.begin());

	for (int i = 0; i < GetNumRagdollBones(); ++i)
	{
		if (!m_RagdollInstance->m_rigidBodies[i]->isFixedOrKeyframed())
		{
			hkpRigidBody* rbody = m_RagdollInstance->m_rigidBodies[i];
			hkQsTransform rbTransform;
			rbTransform.setMul(worldFromModel, ragdollModelSpace[i]);
			rbTransform.m_rotation.normalize();
			rbody->setPositionAndRotation(rbTransform.getTranslation(), rbTransform.getRotation());
			rbody->setLinearVelocity(hkVector4::getZero());
			rbody->setAngularVelocity(hkVector4::getZero());
		}
	}

}

void physics::TRagdoll::SetKeyframedBonesFromRagdoll(const TMatrix4& modelToWorld) // FUNCTION: SHH 0x10f97730 // FUNCTION: SHH360 0x829c41d8
{
	hkLocalBuffer<hkQsTransform> ragdollModelSpace(GetNumRagdollBones());
	hkLocalBuffer<hkQsTransform> ragdollLocalSpace(GetNumRagdollBones());
	hkLocalBuffer<hkQsTransform> animPose_ModelSpace(GetNumAnimBones());
	hkLocalBuffer<hkQsTransform> animPose_LocalSpace(GetNumAnimBones());

	GetReferencePose(ragdollLocalSpace, ragdollModelSpace);
	GetAnimationPose(animPose_LocalSpace, animPose_ModelSpace);

	TRagdollMapper* pMapper = m_RagdollMgr->GetMapper();
	hkaPose* pSkelPose = m_hvkSkel->GetCurrentPose();

	hkQsTransform worldFromModel;
	worldFromModel.set4x4ColumnMajor(&modelToWorld.rx.x);
	worldFromModel.m_translation(0) *= INCH_TO_METER;
	worldFromModel.m_translation(1) *= INCH_TO_METER;
	worldFromModel.m_translation(2) *= INCH_TO_METER;

	m_RagdollInstance->getPoseModelSpace(ragdollModelSpace.begin(), worldFromModel);
	pMapper->MapPoseRtoS(ragdollModelSpace.begin(), animPose_LocalSpace.begin(), animPose_ModelSpace.begin());
	ConvertPoseToInches(animPose_ModelSpace, GetNumAnimBones());

	hkArray<hkQsTransform> poseArray(animPose_ModelSpace.begin(), GetNumAnimBones(), GetNumAnimBones());
	pSkelPose->setPoseModelSpace(poseArray);
#ifdef _XBOX
	pSkelPose->syncAll();
#else
	pSkelPose->syncLocalSpace();
	pSkelPose->syncModelSpace();
#endif

	for (int i = 0; i < GetNumRagdollBones(); ++i)
	{
		if (m_RagdollInstance->m_rigidBodies[i]->getMotionType() == hkpMotion::MOTION_KEYFRAMED)
		{
			hkpRigidBody* rbody = m_RagdollInstance->m_rigidBodies[i];
			rbody->setLinearVelocity(hkVector4::getZero());
			rbody->setAngularVelocity(hkVector4::getZero());
		}
	}


}

void physics::TRagdoll::SetupRagdoll() // FUNCTION: SHH 0x10f97c50 // STUB: SHH360 0x829c45f0
{
	if (m_RagdollSetup)
		return;

	InitSkel();
	hkpWorld* world = Instance()->GetWorld()->GetHavokWorld();

	for (int i = 0; i < m_RagdollInstance->m_rigidBodies.getSize(); ++i)
	{
		hkpRigidBody* pRigidBody = m_RagdollInstance->m_rigidBodies[i];
		pRigidBody->setMotionType(hkpMotion::MOTION_STABILIZED_BOX_INERTIA, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
		hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0xff, 0x15, 0x15, 0xff), (hkUlong)m_RagdollInstance->m_rigidBodies[i]->getCollidable(), 0);
	}

	hkLocalArray<hkpPositionConstraintMotor*> allMotors(m_RagdollInstance->m_skeleton->m_numBones);
	for (int i = 1; i < m_RagdollInstance->getNumBones(); ++i)
	{
		hkpConstraintInstance* constraintInst = m_RagdollInstance->getConstraintOfBone(i);
		hkpConstraintData* constraint = constraintInst->getData();
		constraintInst->setPriority(hkpConstraintInstance::PRIORITY_TOI);

		switch (constraint->getType())
		{
		case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
			{
				hkpLimitedHingeConstraintData* hinge = (hkpLimitedHingeConstraintData*)constraint;
				hkpPositionConstraintMotor* motor = (hkpPositionConstraintMotor*)hinge->getMotor();
				if (motor && allMotors.indexOf(motor) == -1)
					allMotors.pushBack(motor);
			}
			break;

		case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
			{
				hkpRagdollConstraintData* ragdoll = (hkpRagdollConstraintData*)constraint;
				hkpPositionConstraintMotor* motor = (hkpPositionConstraintMotor*)ragdoll->getPlaneMotor();
				if (motor && allMotors.indexOf(motor) == -1)
					allMotors.pushBack(motor);

				motor = (hkpPositionConstraintMotor*)ragdoll->getConeMotor();
				if (motor && allMotors.indexOf(motor) == -1)
					allMotors.pushBack(motor);

				motor = (hkpPositionConstraintMotor*)ragdoll->getTwistMotor();
				if (motor && allMotors.indexOf(motor) == -1)
					allMotors.pushBack(motor);
			}
			break;
		}
	}

	for (int i = 0; i < allMotors.getSize(); ++i)
	{
		allMotors[i]->m_maxForce = m_globalMotorSettings.m_maxForce;
		allMotors[i]->m_tau = m_globalMotorSettings.m_tau;
		allMotors[i]->m_proportionalRecoveryVelocity = m_globalMotorSettings.m_proportionalRecoveryVelocity;
		allMotors[i]->m_constantRecoveryVelocity = m_globalMotorSettings.m_constantRecoveryVelocity;
	}

	for (int i = 0; i < m_RagdollInstance->m_rigidBodies.getSize(); ++i)
	{
		m_RagdollInstance->m_rigidBodies[i]->setCollisionFilterInfo(0xe);
		m_RagdollInstance->m_rigidBodies[i]->getCollidableRw()->setAllowedPenetrationDepth(0.05f);
	}

	hkpInertiaTensorComputer::optimizeInertiasOfConstraintTree(m_RagdollInstance->getConstraintArray().begin(), m_RagdollInstance->getConstraintArray().getSize(), m_RagdollInstance->getRigidBodyArray()[0], 1.5f);
	hkpGroupFilterUtil::disableCollisionsBetweenConstraintBodies((const hkpConstraintInstance* const*)m_RagdollInstance->getConstraintArray().begin(), m_RagdollInstance->getConstraintArray().getSize(), TPhysicsManager::Instance()->GetWorld()->GetWorldCollisionFilter()->getNewSystemGroup());

	m_RagdollSetup = true;

	TRagdollMapper* pMapper = m_RagdollMgr->GetMapper();
	hkaPose* pSkelPose = m_hvkSkel->GetCurrentPose();
	pSkelPose->syncModelSpace();

	hkLocalBuffer<hkQsTransform> ragdollModelSpace(m_RagdollInstance->m_skeleton->m_numBones);
	hkLocalBuffer<hkQsTransform> ragdollLocalSpace(m_RagdollInstance->m_skeleton->m_numBones);

	GetReferencePoseInLocalSpace(ragdollLocalSpace);
	hkaSkeletonUtils::transformLocalPoseToModelPose(m_RagdollInstance->m_skeleton->m_numBones, m_RagdollInstance->m_skeleton->m_parentIndices, ragdollLocalSpace.begin(), ragdollModelSpace.begin());

	pMapper->MapPoseStoR(pSkelPose->getPoseModelSpace().begin(), ragdollLocalSpace.begin(), ragdollModelSpace.begin());
	hkaSkeletonUtils::transformModelPoseToLocalPose(m_RagdollInstance->m_skeleton->m_numBones, m_RagdollInstance->m_skeleton->m_parentIndices, ragdollModelSpace.begin(), ragdollLocalSpace.begin());

	ragdollLocalSpace[0].m_translation(0) *= INCH_TO_METER;
	ragdollLocalSpace[0].m_translation(1) *= INCH_TO_METER;
	ragdollLocalSpace[0].m_translation(2) *= INCH_TO_METER;

	hkaSkeletonUtils::transformLocalPoseToModelPose(m_RagdollInstance->m_skeleton->m_numBones, m_RagdollInstance->m_skeleton->m_parentIndices, ragdollLocalSpace.begin(), ragdollModelSpace.begin());

	TMatrix4 mtxWorld(true);
	mtxWorld = m_Owner->Mtx_GetWorld();
	hkVector4 position = ToHavokVector(mtxWorld.rl);
	mtxWorld.rl = TVector::ZERO;
	hkRotation r = ToHavokRotation(mtxWorld);
	hkQuaternion rotation;
	rotation.set(r);
	hkQsTransform worldFromModel(position, rotation);
	m_RagdollInstance->setPoseModelSpace(ragdollModelSpace.begin(), worldFromModel);




































}

void physics::TRagdoll::SetRagdollPosition(TMatrix4& worldTM) // FUNCTION: SHH 0x10f98940 // STUB: SHH360 0x829c4e18
{
	hkLocalBuffer<hkQsTransform> poseModelSpace(m_RagdollInstance->m_skeleton->m_numBones);
	hkaSkeletonUtils::transformLocalPoseToModelPose(m_RagdollInstance->m_skeleton->m_numBones, m_RagdollInstance->m_skeleton->m_parentIndices, m_RagdollInstance->m_skeleton->m_referencePose, poseModelSpace.begin());
	TMatrix4 tm(true);
	tm = worldTM;
	hkVector4 trans = ToHavokVector(tm.rl);
	tm.rl = TVector::ZERO;
	hkRotation rot = ToHavokRotation(tm);
	hkQuaternion q;
	q.set(rot);
	hkQsTransform worldFromModel(trans, q);
	m_RagdollInstance->setPoseModelSpace(poseModelSpace.begin(), worldFromModel);





}

void physics::TRagdoll::Tick(float elapsed, const TMatrix4& modelToWorld) // FUNCTION: SHH 0x10f98b20 // FUNCTION: SHH360 0x829c4fc8
{
	if (!m_RagdollInstance || !m_bActive)
		return;

	if (elapsed == 0.0)
		return;

	for (int b = 0; b < m_RagdollInstance->getNumBones(); ++b)
	{
		hkpRigidBody* rb = m_RagdollInstance->getRigidBodyOfBone(b);
		hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0xff, 0x15, 0x15, 0xff), (hkUlong)rb->getCollidable(), 0);
	}


	hkLocalBuffer<hkQsTransform> ragdollModelSpace(GetNumRagdollBones());
	hkLocalBuffer<hkQsTransform> ragdollLocalSpace(GetNumRagdollBones());
	hkLocalBuffer<hkQsTransform> animPose_ModelSpace(GetNumAnimBones());
	hkLocalBuffer<hkQsTransform> animPose_LocalSpace(GetNumAnimBones());

	GetReferencePose(ragdollLocalSpace, ragdollModelSpace);
	GetAnimationPose(animPose_LocalSpace, animPose_ModelSpace);


	hkQsTransform worldFromModel;
	worldFromModel.set4x4ColumnMajor(&modelToWorld.rx.x);
	worldFromModel.m_translation(0) *= INCH_TO_METER;
	worldFromModel.m_translation(1) *= INCH_TO_METER;
	worldFromModel.m_translation(2) *= INCH_TO_METER;

	m_RagdollInstance->getPoseModelSpace(ragdollModelSpace.begin(), worldFromModel);
	m_RagdollMgr->GetMapper()->MapPoseRtoS(ragdollModelSpace.begin(), animPose_LocalSpace.begin(), animPose_ModelSpace.begin());
	ConvertPoseToInches(animPose_ModelSpace, GetNumAnimBones());

	hkArray<hkQsTransform> poseArray(animPose_ModelSpace.begin(), GetNumAnimBones(), GetNumAnimBones());


	for (unsigned int i = 0; i < (unsigned int)poseArray.getSize(); ++i)
	{
		poseArray[i].fastRenormalize(1.0f);
	}

	hkaPose* pSkelPose = m_hvkSkel->GetCurrentPose();
	pSkelPose->setPoseModelSpace(poseArray);
#ifdef _XBOX
	pSkelPose->syncAll();
#else
	pSkelPose->syncLocalSpace();
	pSkelPose->syncModelSpace();
#endif
}

void physics::TRagdoll::StartRagdoll(float elapsed) // FUNCTION: SHH 0x10f990d0 // FUNCTION: SHH360 0x829c54c8
{
	if (m_bActive)
		return;
	m_RagdollInstance->addToWorld(TPhysicsManager::Instance()->GetWorld()->GetHavokWorld(), false);
	SetKeyframedBonesFromAnim(0.0f, m_Owner->Mtx_GetWorld());
	m_bActive = true;
















}

void physics::TRagdoll::SetOwner(IObject* pOwner) // FUNCTION: SHH 0x10f99180 // FUNCTION: SHH360 0x829c2e00
{
	m_Owner = pOwner;
	m_RagdollMgr = 0;
	if (m_Owner && m_Owner->Mesh())
		m_RagdollMgr = m_Owner->Mesh()->GetRagdollMgr();



}

void physics::TRagdoll::InitSkel() // FUNCTION: SHH 0x10f99200 // FUNCTION: SHH360 0x829c2e80
{
	if (m_Owner && m_Owner->Mesh())
		m_hvkSkel = (HavokAnimationAPI::THavokSkeletonInst*)m_Owner->Mesh()->GetSkelInst();


}

int physics::TRagdoll::GetRagdollBoneByName(const TIDString& name) // FUNCTION: SHH 0x10f99260 // FUNCTION: SHH360 0x829c2ef8
{
	for (unsigned int i = 0; i < (unsigned int)m_RagdollInstance->m_skeleton->m_numBones; ++i)
	{
		if (TIDString(m_RagdollInstance->m_skeleton->m_bones[i]->m_name) == name)
			return i;
	}
	return -1;
}

const char* physics::TRagdoll::GetRagdollBoneName(int index) // FUNCTION: SHH 0x10f99350 // Open. Verify the assertion file and static relocations. // FUNCTION: SHH360 0x829c2fc0
{
	ASSERT(index > 0 && index < m_RagdollInstance->m_skeleton->m_numBones);
	return m_RagdollInstance->m_skeleton->m_bones[index]->m_name;
}

const TIDString& physics::TRagdoll::GetOwnerInstanceName() const // FUNCTION: SHH 0x10f993c0 // FUNCTION: SHH360 0x829c3040
{
	return m_Owner->m_instanceName;
}

TVector physics::TRagdoll::GetPositionOfRagdollBone(int bone) // FUNCTION: SHH 0x10f993e0 // FUNCTION: SHH360 0x829c32d8
{
	ASSERT(bone >= 0 && bone < m_RagdollInstance->m_skeleton->m_numBones);
	return ToSlayerVector(m_RagdollInstance->m_rigidBodies[bone]->getTransform().getTranslation());

}

void physics::TRagdoll::SetTranslationOfFrozenRagdollBone(const TIDString& boneName, const TMatrix4& modelToWorld) // FUNCTION: SHH 0x10f99470 // FUNCTION: SHH360 0x829c3900
{
	hkpRigidBody* pRigidBody = GetRidigBodyByBoneName(boneName);
	if (pRigidBody)
	{
		hkQsTransform boneTM;
		boneTM.set4x4ColumnMajor(&modelToWorld.rx.x);
		boneTM.m_translation(0) *= INCH_TO_METER;
		boneTM.m_translation(1) *= INCH_TO_METER;
		boneTM.m_translation(2) *= INCH_TO_METER;
		hkTransform hkTM(boneTM.getRotation(), boneTM.getTranslation());
		pRigidBody->setTransform(hkTM);
		for (int i = 0; i < m_RagdollInstance->getNumBones(); ++i)
		{
			hkpRigidBody* rb = m_RagdollInstance->getRigidBodyOfBone(i);
			if (!rb->isFixedOrKeyframed())
				rb->activate();
		}
	}

}

bool physics::TRagdoll::UnfreezeTranslationOfRagdollBone(const TIDString& boneName) // FUNCTION: SHH 0x10f99630 // FUNCTION: SHH360 0x829c3a18
{
	hkpRigidBody* rb = GetRidigBodyByBoneName(boneName);
	if (rb)
		rb->setMotionType(hkpMotion::MOTION_STABILIZED_BOX_INERTIA, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
	return false;


}

bool physics::TRagdoll::FreezeTranslationOfRagdollBone(const TIDString& boneName) // FUNCTION: SHH 0x10f99670 // FUNCTION: SHH360 0x829c3a58
{
	hkpRigidBody* rb = GetRidigBodyByBoneName(boneName);
	if (rb)
		rb->setMotionType(hkpMotion::MOTION_FIXED, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
	return false;


}

hkpRigidBody* physics::TRagdoll::GetRidigBodyByBoneName(const TIDString& boneName) // FUNCTION: SHH 0x10f996b0 // FUNCTION: SHH360 0x829c3380
{
	for (int i = 0; i < m_RagdollInstance->m_skeleton->m_numBones; ++i)
	{
		if (boneName == TIDString(m_RagdollInstance->m_skeleton->m_bones[i]->m_name))
			return m_RagdollInstance->getRigidBodyOfBone(i);
	}
	return 0;
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10f9a2c0 ??_GTRagdoll@physics@@UAEPAXI@Z // FUNCTION: SHH360 0x829c3568

class hkpPositionConstraintMotor;

// FUNCTION: SHH 0x10f9a7c0 ??0?$hkLocalArray@PAVhkpPositionConstraintMotor@@@@QAE@H@Z // FUNCTION: SHH360 0x829c3a98
template hkLocalArray<hkpPositionConstraintMotor*>::hkLocalArray(int);
// FUNCTION: SHH 0x10f9a890 ??1?$hkLocalArray@PAVhkpPositionConstraintMotor@@@@QAE@XZ // FUNCTION: SHH360 0x829c3b20
template hkLocalArray<hkpPositionConstraintMotor*>::~hkLocalArray();
// FUNCTION: SHH 0x10f9a900 ??1?$hkArray@VhkQsTransform@@@@QAE@XZ
template hkArray<hkQsTransform>::~hkArray();
// FUNCTION: SHH 0x10f9a950 ??1?$hkArray@PAVhkpPositionConstraintMotor@@@@QAE@XZ // FUNCTION: SHH360 0x829c34c0
template hkArray<hkpPositionConstraintMotor*>::~hkArray();
// FUNCTION: SHH 0x10f9a970 ?pushBack@?$hkArray@PAVhkpPositionConstraintMotor@@@@QAEXABQAVhkpPositionConstraintMotor@@@Z // FUNCTION: SHH360 0x829c34f0
template void hkArray<hkpPositionConstraintMotor*>::pushBack(hkpPositionConstraintMotor* const&);
// FUNCTION: SHH 0x10f9a9e0 ??$hkDeallocateStack@PAVhkpPositionConstraintMotor@@@@YAXPAPAVhkpPositionConstraintMotor@@@Z // FUNCTION: SHH360 0x829c3128
template void hkDeallocateStack<hkpPositionConstraintMotor*>(hkpPositionConstraintMotor**);
// FUNCTION: SHH 0x10f9aa30 ?releaseMemory@?$hkArray@VhkQsTransform@@@@IAEXXZ
template void hkArray<hkQsTransform>::releaseMemory();
// FUNCTION: SHH 0x10f9aaa0 ??$hkDeallocateStack@VhkQsTransform@@@@YAXPAVhkQsTransform@@@Z
template void hkDeallocateStack<hkQsTransform>(hkQsTransform*);
// FUNCTION: SHH 0x10f9aaf0 ?releaseMemory@?$hkArray@PAVhkpPositionConstraintMotor@@@@IAEXXZ // FUNCTION: SHH360 0x829c3190
template void hkArray<hkpPositionConstraintMotor*>::releaseMemory();
// FUNCTION: SHH 0x10f9a920 ??1?$hkLocalBuffer@VhkQsTransform@@@@QAE@XZ // FUNCTION: SHH360 0x829c3488

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x829c2bc0 ?setLinearVelocity@hkpRigidBody@@QAAXABVhkVector4@@@Z
// FUNCTION: SHH360 0x829c2c10 ?setAngularVelocity@hkpRigidBody@@QAAXABVhkVector4@@@Z
// FUNCTION: SHH360 0x829c2c60 ?setCollisionFilterInfo@hkpRigidBody@@QAAXI@Z
// FUNCTION: SHH360 0x829c2c68 ?getMotor@hkpLimitedHingeConstraintData@@QBAPAVhkpConstraintMotor@@XZ
// FUNCTION: SHH360 0x829c2c70 ?getNumBones@hkaRagdollInstance@@QBAHXZ
// FUNCTION: SHH360 0x829c2c80 ?getSkeleton@hkaPose@@QBAPBVhkaSkeleton@@XZ
// FUNCTION: SHH360 0x829c2cc0 ?GetMapper@THavokRagdollManager@@QBAPAUTRagdollMapper@physics@@XZ
// FUNCTION: SHH360 0x829c3050 ??A?$hkArray@H@@QBAABHH@Z
// FUNCTION: SHH360 0x829c3060 ?begin@?$hkArray@PAVhkpConstraintInstance@@@@QBAPBQAVhkpConstraintInstance@@XZ
// FUNCTION: SHH360 0x829c3068 ??0?$hkArray@PAVhkpPositionConstraintMotor@@@@QAA@XZ
// FUNCTION: SHH360 0x829c3080 ??A?$hkArray@PAVhkpPositionConstraintMotor@@@@QAAAAPAVhkpPositionConstraintMotor@@H@Z
// FUNCTION: SHH360 0x829c3090 ?getSize@?$hkArray@PAVhkpPositionConstraintMotor@@@@QBAHXZ
// FUNCTION: SHH360 0x829c3098 ?indexOf@?$hkArray@PAVhkpPositionConstraintMotor@@@@QBAHABQAVhkpPositionConstraintMotor@@@Z
// FUNCTION: SHH360 0x829c3160 ??4?$hkPadSpu@PAVhkQsTransform@@@@QAAXPAVhkQsTransform@@@Z
// FUNCTION: SHH360 0x829c3170 ??B?$hkPadSpu@PAVhkQsTransform@@@@QBAPAVhkQsTransform@@XZ
// FUNCTION: SHH360 0x829c3178 ??0?$hkPadSpu@PAVhkQsTransform@@@@QAA@XZ
// FUNCTION: SHH360 0x829c3180 ?getCapacity@?$hkArray@PAVhkpPositionConstraintMotor@@@@QBAHXZ
// FUNCTION: SHH360 0x829c31c0 ?getRigidBodyOfBone@hkaRagdollInstance@@QBAPAVhkpRigidBody@@H@Z
// FUNCTION: SHH360 0x829c31f0 ?getConstraintOfBone@hkaRagdollInstance@@QBAPAVhkpConstraintInstance@@H@Z
// FUNCTION: SHH360 0x829c3220 ?getWorld@hkaRagdollInstance@@QBAPAVhkpWorld@@XZ
// FUNCTION: SHH360 0x829c3468 ??A?$hkFixedArray@VhkQsTransform@@@@QAAAAVhkQsTransform@@H@Z
// FUNCTION: SHH360 0x829c3480 ?begin@?$hkFixedArray@VhkQsTransform@@@@QAAPAVhkQsTransform@@XZ
// FUNCTION: SHH360 0x829c30e0 ??$hkAllocateStack@PAVhkpPositionConstraintMotor@@@@YAPAPAVhkpPositionConstraintMotor@@HPBD@Z
// FUNCTION: SHH360 0x829c3b90 ??0?$hkLocalBuffer@VhkQsTransform@@@@QAA@HPBD@Z
// FUNCTION: SHH360 0x829c2c88 ?syncAll@hkaPose@@QBAXXZ
