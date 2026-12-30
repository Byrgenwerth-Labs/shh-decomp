// cwd-x360: SrcCore\GCore
// include-x360: ..\GHavokPhysics
#include "ICharacter.h"
#include "ICharacterPhysics.h"
#include "GO.h"
#include "GPhysicsInterface.h"
#include "HavokCharacterPhysics.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "StdRTTI.h"
#ifdef _XBOX
#include "StdBitField.h"
#endif
// include: c:\slayer\PC\SrcCore\GHavokPhysics
#include "CharScriptImplement.h"
#include "../GCoreTimers.h"
#include "ICollisionPrimitive.h"
#include "StdMathTrig.h"
#include "GameCharState.h"
#include "HavokCharacterProxyApi.h"
#include "HavokUtilities.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "GCharGrappling.h"
#include "ICharacterParameters.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "ICharacterProfile.h"
#include "TMeshInfo.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "TargetFinder.h"
#include "IInteractiveMesh.h"
#include "ICharacterCapsules.h"
#include "IStatic.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "GCoreReal.h"
#include "../../../SrcSilentHill/GGame_SilentHill/SHV_Platform.h"






































void ResetScriptFlags(unsigned int& flags) // FUNCTION: SHH 0x10566990 // FUNCTION: SHH360 0x82569b50
{
	flags &= ~0x2;
	flags &= ~0x80;
}


void ICharacter::UpdateDistanceToGround() // FUNCTION: SHH 0x105669c0 // FUNCTION: SHH360 0x8256b290
{
	TVector Movement(0.0f, 0.0f, 0.0f);
	Movement_Drop(Movement);
}















bool ICharacter::Movement_Drop(TVector& Movement) // FUNCTION: SHH 0x10566a10 // FUNCTION: SHH360 0x8256b2d8
{
	Movement.Set(0.0f, 0.0f, 0.0f);
	const TMatrix4& world = Mtx_GetWorld();
	float traceDist = m_characterParams.fMovement_Drop_Trace_Dist + GCORE_REAL(20.0);
	TVector Start = world.rl + world.ry * 20.0f;
	TVector End = world.rl + world.ry * -m_characterParams.fMovement_Drop_Trace_Dist;
	TCollision CollisionInfo;
	IObject* pHitObject = 0;
	m_onSceneGeometryLastFrame = false;
	pScriptData->flags &= ~0x1;
	float radius = MClamp(static_cast<float>(GetPrimaryBoundRadius() - GCORE_REAL(4.0)), 0.0f, 15.0f);
	unsigned int flags = 0xC;
	if (!pScriptData->m_grappleManager->IsGrappling())
		flags |= 0x20000;
	if (TGO::TestCollision_LineTrace(CollisionInfo, Start, End, radius, flags, &pHitObject, 0))
	{
		if (!m_worldCollisionRep->IsSupported())
		{
			m_DistanceToGround = world.rl.y - CollisionInfo.contactPoint.y;
			m_DistanceToGround = MClamp(m_DistanceToGround, 0.0f, 1e38f);
		}
		m_floorNormal = CollisionInfo.normal;
		m_lastGroundContactPoint = CollisionInfo.contactPoint;
		bool bValidSlope = m_floorNormal.y > m_characterParams.fMinSlopeCosine;
		if (Phys_GetStickToGround())
		{
			if (pHitObject && pHitObject != this && !pHitObject->Ghosted())
			{
				if (pHitObject != TGO::Hier_GetParent(this))
					TGO::Hier_SetParent(pHitObject, this);
			}
			else
			{
				m_onSceneGeometryLastFrame = true;
				if (TGO::Hier_GetParent(this))
					TGO::Hier_SetParent(0, this);
			}
			if ((m_applyGravity || pScriptData->m_grappleManager->IsDriver()) && m_DistanceToGround > 0.0)
			{
				Movement.Set(0.0f, -m_DistanceToGround, 0.0f);
			}
			pScriptData->flags |= 0x1;
			m_DistanceToGround = 0.0f;
			return true;
		}
	}
	else
	{
		m_DistanceToGround = 1e38f;
		if (TGO::Hier_GetParent(this))
			TGO::Hier_SetParent(0, this);
	}
	return false;


























































































}


void ICharacter::Event_LoseParent(const TEventParams_LoseParent& params) // FUNCTION: SHH 0x10566fa0 // FUNCTION: SHH360 0x82569b68
{
	IObject::Event_LoseParent(params);
	if (pScriptData)
	{
		pScriptData->flags &= ~0x1;
		pScriptData->flags &= ~0x400;
	}


}

void ICharacter::SnapFriction() // FUNCTION: SHH 0x10567000 // FUNCTION: SHH360 0x82569bc0
{
	m_bFrictionSnap = true;
}

void ICharacter::SetFriction(float friction) // FUNCTION: SHH 0x10567020 // FUNCTION: SHH360 0x82569bd0
{
	m_friction = friction;
	m_bFrictionSnap = false;
}

bool ICharacter::VerticalIntersection(ICharacter* pCharacter, TVector& horizontalDelta) // FUNCTION: SHH 0x10567050 // FUNCTION: SHH360 0x82569be0
{


	SHV_XBOX_ONLY(ASSERT(pCharacter);)
	SHV_PC_ONLY(ASSERT(pCharacter);)





















	return false;

}









void ICharacter::Event_ProxyObjectInteraction(const hkpCharacterObjectInteractionEvent& input, hkpCharacterObjectInteractionResult& output) // FUNCTION: SHH 0x10567090 // FUNCTION: SHH360 0x82569c20
{
}

void ICharacter::EnablePhysicsDebugMode(bool enable) // FUNCTION: SHH 0x105670a0 // FUNCTION: SHH360 0x8256d7b0
{
	if (m_debugInputMode == enable)
		return;
	m_debugInputMode = enable;
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer)
	{
		if (enable)
			pPlayer->m_worldCollisionRep->Disable();
		else
			pPlayer->m_worldCollisionRep->Enable();
	}




}

void ICharacter::Event_ProcessProxyConstraints(const hkArray<hkpRootCdPoint>& manifold, hkpSimplexSolverInput& input) // FUNCTION: SHH 0x10567130 // FUNCTION: SHH360 0x8256d820
{
	m_physics.m_allowStepUp = false;
	m_physics.m_blockedByWall = false;
	bool bAHOActive = m_pMesh->IsAHOActive();
	int numManifold = manifold.getSize();
	for (int i = numManifold - 1; i >= 0; --i)
	{
		const hkpRootCdPoint& contact = manifold[i];
		bool bIgnore = false;
		TEventParams_Bump params;
		physics::TCollisionRep* otherRep = physics::GetRep(contact.m_rootCollidableB);
		if (!otherRep)
			continue;
		params.m_contactPoint = physics::ToSlayerVector(contact.m_contact.getPosition());
		params.m_normal = physics::CastVector(contact.m_contact.getNormal());
		params.m_incomingVelocity = physics::ToSlayerVector(input.m_velocity);
		params.m_rep = m_worldCollisionRep;
		params.m_otherRep = otherRep;
		params.m_time = contact.m_contact.getDistance();
		params.m_pTouched = otherRep->GetOwner();
		TEventOutput_Bump output;
		Event_Bump(params, output);
		if (output.m_ignoreCollision)
		{
			bIgnore = true;
		}
		else if (params.m_pTouched)
		{
			TEventParams_Bump otherBump(params);
			otherBump.m_rep = otherRep;
			otherBump.m_otherRep = m_worldCollisionRep;
			otherBump.m_pTouched = this;
			otherRep->GetOwner()->Event_Bump(otherBump, output);
			if (output.m_ignoreCollision)
				bIgnore = true;
		}
		if (bIgnore)
		{
			if (i < input.m_numConstraints - 1)
				input.m_constraints[i] = input.m_constraints[i + 1];
			input.m_numConstraints--;
		}
	}











}

void ICharacter::Event_PreProxyPhysics(float elapsed, TVector& desiredVelocity, TVector& deltaVelocity) // FUNCTION: SHH 0x10567570 // FUNCTION: SHH360 0x8256dad8
{
	TVector Movement(0.0f, 0.0f, 0.0f);

	SHV_XBOX_ONLY(GCORE_PUSH_TIMER("Movement_Drop");)
	SHV_PC_ONLY(GCORE_PUSH_TIMER("Movement_Drop");)
	Movement_Drop(Movement); SHV_XBOX_ONLY(GCORE_POP_TIMER();)
	SHV_PC_ONLY(GCORE_POP_TIMER();)

	if (m_characterBoundsFilter != PHYSICS_CLASS_DISABLED_CHARACTER)
		deltaVelocity += Movement;

	IObject* pParent = Hier_GetParent();
	if (pParent)
	{
		if (Cine_IsPlaying())
		{
			Hier_SetParent(0);
		}
		else if (pParent->Cine_IsPlaying())
		{
			float fTime = pParent->Cine_GetTime();
			float fPrevTime = fTime - elapsed;
			TMatrix4 lastPosition = pParent->Mtx_GetKeyframeWorld(fPrevTime);
			TVector vDelta = pParent->Mtx_GetWorld().rl - lastPosition.rl;
			deltaVelocity += vDelta;
		}
	}




}

void ICharacter::Event_PostProxyPhysics(float elapsed, TVector& pos) // FUNCTION: SHH 0x105676e0 // FUNCTION: SHH360 0x82569c68
{
}


void ICharacter::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x105676f0 // FUNCTION: SHH360 0x8256ee28
{




	if (m_pPhysicsControl)
	{




		if (m_pPhysicsControl->Event_Bump(params, output))
		{
			Phys_RemoveController();
		}
	}

	if (IStandard->base.pIF->pStaticParams->dumpData)
	{
		if (!pScriptData)
			return;

		if (params.m_pTouched && params.m_pTouched->WaitingForDeletion())
			return;
	}

























	if (pState->IsCurCategory(7) && params.m_pTouched == TGO::GetObject(pScriptData->m_pTargetFinder->GetTarget(), false))
	{
		ICharacter* pChar = rtti_cast<ICharacter>(params.m_pTouched);
		if (pChar && pChar->pState->IsCurCategory(14, 17))
		{
			output.m_ignoreCollision = true;
			return;
		}
	}















































	ICharacter* pCharacter = rtti_cast<ICharacter>(params.m_pTouched);
	if (params.m_pTouched && !pCharacter)
	{
		Event_BumpObject(params, output);
		if (output.m_ignoreCollision)
			return;
	}

	bool bHitWall = false;
	bool isGround = false;

	if (!params.m_pTouched)
	{
		isGround = params.m_normal.y >= m_characterParams.fMinSlopeCosine;

		if (MAbs(params.m_normal.y) < m_characterParams.fMinSlopeCosine)
		{
			bHitWall = true;
			pScriptData->flags |= 2;
			SHV_XBOX_ONLY(GCORE_PUSH_TIMER("HitWorld");)
			SHV_PC_ONLY(GCORE_PUSH_TIMER("HitWorld");)
			HandleBumpWorld(params, output, bHitWall); SHV_XBOX_ONLY(GCORE_POP_TIMER();)
			SHV_PC_ONLY(GCORE_POP_TIMER();)
		}
		else if (isGround)
		{
			if (pState->IsCurCategory(5))
			{
#ifdef _XBOX
				TVector normal = params.m_normal.Normal();
				float speed = normal ^ GetVelocity();
				normal *= speed;
				pScriptData->pState->pLocals->impactSpeed = normal.Length();
#else
				pScriptData->pState->pLocals->impactSpeed = (GetVelocity() | params.m_normal).Length();
#endif
			}
			if (m_bFallingDeath)
			{
				Health_Change(Health_Get() * -1.0f, false, NULL);
				if (!TGO::GodMode() || TGO::GetPlayer() != this)
					InstantKill(this);
				pScriptData->pState->pLocals->impactSpeed = 100000.0f;
			}
		}
	}
	else if (pState->IsCurCategory(5) && params.m_pTouched->IsTypeOf(GETID(IStatic)) && MAbs(params.m_normal.y) >= m_characterParams.fMinSlopeCosine)
	{
#ifdef _XBOX
		TVector normal = params.m_normal.Normal();
		normal *= (normal ^ GetVelocity());
		pScriptData->pState->pLocals->impactSpeed = normal.Length();
#else
		pScriptData->pState->pLocals->impactSpeed = (GetVelocity() | params.m_normal).Length();
#endif
	}
	if (pCharacter)
	{
		if ((pScriptData->flags & 0x300) || (pCharacter->pScriptData->flags & 0x300))
		{
			if (pScriptData->m_grappleManager->IsPartner(pCharacter->GetID()))
			{
				output.m_ignoreCollision = true;
				return;
			}
		}
		if (!GetInteractiveMesh() && pCharacter->GetInteractiveMesh() && pCharacter->GetInteractiveMesh()->m_pType && pCharacter->GetInteractiveMesh()->m_pType->m_bPushOthersOutOfTheWay)
		{
#ifdef _XBOX
			const float push = 0.5f;
			TArray<IObject*> collIgnoreList;
			unsigned int TestPhysicsClass = 0x2e007c;
			TMatrix4 charWorldMat = Mtx_GetWorld();
#else
			const float push = 1.5f;
			static TArray<IObject*> collIgnoreList;
			collIgnoreList.Clear();
			collIgnoreList.Add(this);
			collIgnoreList.Add(pCapsules);
			unsigned int TestPhysicsClass = 0x2e007c;
			TMatrix4 charWorldMat;
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pMesh->GetSkelInst(), 0, charWorldMat);
			TMatrix4 CharRootTM;
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pCharacter->m_pMesh->GetSkelInst(), 0, CharRootTM);
#endif
			float charBoundHeight = SHV_XBOX_ONLY(m_fPrimaryBoundHeight) SHV_PC_ONLY(GetPrimaryBoundHeight());
			float charCylHeight = charBoundHeight * 0.4f;
			float charCylRadius = GetPrimaryBoundRadius();
			if (IsGrowingBoundActive())
				charCylRadius = GetGrowingBoundRadius();
			float charCylVertOffset = charBoundHeight * 0.5f;
			TVector charStartPoint = charWorldMat.rl;
			charStartPoint.y += charCylVertOffset;
			// The original names this TCollision "output", shadowing the parameter, and never reads WallDetected/FloorDetected (R36).
			TCollision output;
			TCollision outputFloor;
#ifdef _XBOX
			TVector charDelta = charWorldMat.rz * -push;
#else
			TVector charDelta = charWorldMat.rl - CharRootTM.rl;
			charDelta.y = 0.0f;
			charDelta.Normalize();
			charDelta *= push;
#endif
			TVector charEndPoint = charStartPoint + charDelta;
			TVector charEndFloorPoint = charEndPoint;
			charEndFloorPoint.y -= charCylVertOffset + 5.0f;
			output.detected = false;
			outputFloor.detected = false;
			bool WallDetected = TGO::TestCollision_CylinderTrace(output, charStartPoint, charEndPoint, charCylRadius, charCylHeight, TestPhysicsClass, NULL, &collIgnoreList);
			bool FloorDetected = TGO::TestCollision_LineTrace(outputFloor, charEndPoint, charEndFloorPoint, 0.0f, TestPhysicsClass, NULL, &collIgnoreList);
			if (SHV_PC_ONLY(charDelta.IsNonZero() &&) !output.detected && outputFloor.detected)
			{
				charWorldMat.rl += charDelta;
				Mtx_SetWorldNoInterp(charWorldMat, true);
			}
			else
			{
				if (IStandard->base.pIF->pDynamicParams && IStandard->base.pIF->pDynamicParams->interactiveMesh)
				{
					TRnd3DPrim::Line(TMatrix4::IDENTITY, charStartPoint, charEndPoint, 3.0f, SHV_XBOX_ONLY(TRGBA::White()) SHV_PC_ONLY(TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f))), false, -1);
					TRnd3DPrim::Sphere(output.contactPoint, 3.0f, SHV_XBOX_ONLY(TRGBA::White()) SHV_PC_ONLY(TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f))), 1, 1, true, false, -1);
				}
				charDelta = SHV_XBOX_ONLY(charWorldMat.rx) SHV_PC_ONLY(charWorldMat.rz);
				charDelta *= SHV_XBOX_ONLY(push) SHV_PC_ONLY(-push);
				charEndPoint = charStartPoint + charDelta;
				charEndFloorPoint = charEndPoint;
				charEndFloorPoint.y -= charCylVertOffset + 5.0f;
				output.detected = false;
				outputFloor.detected = false;
				bool WallDetected = TGO::TestCollision_CylinderTrace(output, charStartPoint, charEndPoint, charCylRadius, charCylHeight, TestPhysicsClass, NULL, &collIgnoreList);
				bool FloorDetected = TGO::TestCollision_LineTrace(outputFloor, charEndPoint, charEndFloorPoint, 0.0f, TestPhysicsClass, NULL, &collIgnoreList);
				if (SHV_PC_ONLY(charDelta.IsNonZero() &&) !output.detected && outputFloor.detected)
				{
					charWorldMat.rl += charDelta;
					Mtx_SetWorldNoInterp(charWorldMat, true);
				}
				else
				{
					if (IStandard->base.pIF->pDynamicParams && IStandard->base.pIF->pDynamicParams->interactiveMesh)
					{
						TRnd3DPrim::Line(TMatrix4::IDENTITY, charStartPoint, charEndPoint, 3.0f, SHV_XBOX_ONLY(TRGBA::White()) SHV_PC_ONLY(TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f))), false, -1);
						TRnd3DPrim::Sphere(output.contactPoint, 3.0f, SHV_XBOX_ONLY(TRGBA::White()) SHV_PC_ONLY(TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f))), 1, 1, true, false, -1);
					}
					charDelta = charWorldMat.rx;
					charDelta *= SHV_XBOX_ONLY(-push) SHV_PC_ONLY(push);
					charEndPoint = charStartPoint + charDelta;
					charEndFloorPoint = charEndPoint;
					charEndFloorPoint.y -= charCylVertOffset + 5.0f;
					output.detected = false;
					outputFloor.detected = false;
					bool WallDetected = TGO::TestCollision_CylinderTrace(output, charStartPoint, charEndPoint, charCylRadius, charCylHeight, TestPhysicsClass, NULL, &collIgnoreList);
					bool FloorDetected = TGO::TestCollision_LineTrace(outputFloor, charEndPoint, charEndFloorPoint, 0.0f, TestPhysicsClass, NULL, &collIgnoreList);
					if (SHV_PC_ONLY(charDelta.IsNonZero() &&) !output.detected && outputFloor.detected)
					{
						charWorldMat.rl += charDelta;
						Mtx_SetWorldNoInterp(charWorldMat, true);
					}
					else
					{
						if (IStandard->base.pIF->pDynamicParams && IStandard->base.pIF->pDynamicParams->interactiveMesh)
						{
							TRnd3DPrim::Line(TMatrix4::IDENTITY, charStartPoint, charEndPoint, 3.0f, SHV_XBOX_ONLY(TRGBA::White()) SHV_PC_ONLY(TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f))), false, -1);
							TRnd3DPrim::Sphere(output.contactPoint, 3.0f, SHV_XBOX_ONLY(TRGBA::White()) SHV_PC_ONLY(TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f))), 1, 1, true, false, -1);
						}
						charDelta = SHV_XBOX_ONLY(charWorldMat.rz) SHV_PC_ONLY(charWorldMat.rx);
						charDelta *= SHV_XBOX_ONLY(push) SHV_PC_ONLY(-push);
						charEndPoint = charStartPoint + charDelta;
						charEndFloorPoint = charEndPoint;
						charEndFloorPoint.y -= charCylVertOffset + 5.0f;
						output.detected = false;
						outputFloor.detected = false;
						bool WallDetected = TGO::TestCollision_CylinderTrace(output, charStartPoint, charEndPoint, charCylRadius, charCylHeight, TestPhysicsClass, NULL, &collIgnoreList);
						bool FloorDetected = TGO::TestCollision_LineTrace(outputFloor, charEndPoint, charEndFloorPoint, 0.0f, TestPhysicsClass, NULL, &collIgnoreList);
						if (SHV_PC_ONLY(charDelta.IsNonZero() &&) !output.detected && outputFloor.detected)
						{
							charWorldMat.rl += charDelta;
							Mtx_SetWorldNoInterp(charWorldMat, true);
						}
						else
#ifdef _XBOX
						{
							if (IStandard->base.pIF->pDynamicParams && IStandard->base.pIF->pDynamicParams->interactiveMesh)
							{
								TRnd3DPrim::Line(TMatrix4::IDENTITY, charStartPoint, charEndPoint, 3.0f, TRGBA::White(), false, -1);
								TRnd3DPrim::Sphere(output.contactPoint, 3.0f, TRGBA::White(), 1, 1, true, false, -1);
							}
							TMatrix4 CharRootTM;
							int boneIndex = TAnimationAPI::Skel_GetBoneIndex(pCharacter->m_pMesh->GetSkelInst(), TIDStringLiteral("bind_root"));
							if (boneIndex < 0)
								boneIndex = TAnimationAPI::Skel_GetBoneIndex(pCharacter->m_pMesh->GetSkelInst(), TIDStringLiteral("bind_base"));
							if (boneIndex < 0)
								CharRootTM = Mtx_GetWorld();
							else
							{
								TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pCharacter->m_pMesh->GetSkelInst(), boneIndex, CharRootTM);
								ASSERT(CharRootTM.ValidNumbers());
							}
							TVector away;
							away = charWorldMat.rl - CharRootTM.rl;
							away.y = 0.0f;
							away.Normalize();
							away *= push;
							charWorldMat.rl += away;
							Mtx_SetWorldNoInterp(charWorldMat, true);
						}
#else
							pCharacter->Phys_SetCharacterCollisions(false);
#endif
					}
				}
			}
		}
	}

}

void ICharacter::Event_BumpObject(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10569190 // FUNCTION: SHH360 0x8256dc68
{
	TGDamage damage;
	damage.pObject = params.m_pTouched;
	damage.pObjectAttacker = this;
	damage.vImpactPoint = params.m_contactPoint;

	ICollisionPrimitive* pCollisionPrim = rtti_cast<ICollisionPrimitive>(params.m_pTouched);
	if (pCollisionPrim)
		return;

	damage.vImpactVelocity *= (-params.m_normal) ^ GetVelocity();
	damage.damage = damage.vImpactVelocity.Length() * 0.05f;

	bool bKnockdown = pState->IsCurCategory(2) && !pState->IsCurCategory(4);
	if (m_lastReactionPowerLevel >= 3 && bKnockdown)
	{
		damage.damage += static_cast<float>(m_lastReactionPowerLevel) * GCORE_REAL(20.0);
	}
	else
	{
		bool bCat9 = pState->IsCurCategory(9);
		bool bCat18 = pState->IsCurCategory(18);
		bool bCat17 = pState->IsCurCategory(17);
		bool bCat14 = pState->IsCurCategory(14);
		if (bCat9 && (bKnockdown || bCat18))
			damage.damage += GCORE_REAL(70.0);
		else if (bKnockdown && (bCat17 || bCat14))
			damage.damage += GCORE_REAL(50.0);
		else if (bKnockdown && bCat18)
			damage.damage += GCORE_REAL(30.0);
	}

	if (damage.damage >= GCORE_REAL(1.0))
	{
		if (TGO::Object_Damage(params.m_pTouched, damage))
			output.m_ignoreCollision = true;
	}







}

void ICharacter::HandleBumpWorld(const TEventParams_Bump& params, TEventOutput_Bump& output, bool bHitWall) // FUNCTION: SHH 0x105694d0 // FUNCTION: SHH360 0x8256b690
{
	TVector wallNormal = params.m_normal;
	wallNormal.y = 0.0f;
	wallNormal.Normalize();

	float wallAngle = MATan(-wallNormal.x, -wallNormal.z);
	float charAngle = MATan(Mtx_GetAbsolute().rz.x, Mtx_GetAbsolute().rz.z);
	pScriptData->hitWallAngle = charAngle - wallAngle;
#ifdef _XBOX
	while (pScriptData->hitWallAngle > 3.14159265358979323846f)
		pScriptData->hitWallAngle -= 6.28318530717958647692f;
	while (pScriptData->hitWallAngle < -3.14159265358979323846f)
		pScriptData->hitWallAngle += 6.28318530717958647692f;
#else
	while (pScriptData->hitWallAngle > (double)3.14159265358979323846f)
		pScriptData->hitWallAngle -= (double)6.28318530717958647692f;
	while (pScriptData->hitWallAngle < -(double)3.14159265358979323846f)
		pScriptData->hitWallAngle += (double)6.28318530717958647692f;
#endif

	pScriptData->hitWallNormal = wallNormal;
	if (bHitWall && !pState->IsCurCategory(18))
		Event_WallSplat(params, output, 12.0f);

	pScriptData->lastHitWallLocation = Mtx_GetPosition();
	pScriptData->lastHitWallFacing = Mtx_GetWorld().rz;






}

TVector ICharacter::Phys_GetGroundPosition(const TVector& p) // FUNCTION: SHH 0x105697c0 // FUNCTION: SHH360 0x8256b8a0
{
	return p;


















}

bool ICharacter::Phys_GetAABB(TBoundBox& bound) const // FUNCTION: SHH 0x10569800 // FUNCTION: SHH360 0x82569c70
{
	return physics::helpers::GetCharacterAABB(bound, this);
}


void ICharacter::Event_WallSplat(const TEventParams_Bump& params, TEventOutput_Bump& output, float distanceToWall) // FUNCTION: SHH 0x10569820 // MATCH-PENDING: R17, six code-free statements (lines 907-912) at X360 _d lines 905-914 (no code there; owner ruling 2026-12-11) // FUNCTION: SHH360 0x8256b8c0
{






	if (pState->IsCurCategory(2) && !pState->IsCurCategory(18) && !pState->IsCurCategory(16))
	{
		TVector facing = Mtx_GetWorld().rz;
		unsigned int whichWallSplat = 0; // Original quirk (R36): set and never read.
		float impactAngle = facing ^ params.m_normal;



		if (impactAngle < 0.35 && impactAngle > -0.35)
			return;



		static const float railThickness = 18.0f;
		static const float testLength = 10.0f;
		static const float rayRadius = 3.0f;
		static const float width = 12.0f;
		static const float highHeight = 45.0f;
		static const float lowHeight = 20.0f;
		static const float startPadding = 5.0f;



		TPlane wallPlane(params.m_normal, params.m_contactPoint);

		TVector charWallPoint;
		wallPlane.PointOnPlane(charWallPoint, Mtx_GetWorld().rl);


#ifndef _XBOX
		if (0) {}
		if (0) {}
		if (0) {}
		if (0) {}
		if (0) {}
		if (0) {}
#endif
		TVector wallUp(0.0f, 1.0f, 0.0f);

		TVector wallRight = params.m_normal % wallUp;
		wallRight.Normalize();

		TVector lowCenter = charWallPoint + wallUp * lowHeight + params.m_normal * startPadding;
		TVector highCenter = charWallPoint + wallUp * highHeight + params.m_normal * startPadding;
		TVector lowLeft = lowCenter - wallRight * width + params.m_normal * startPadding;
		TVector lowRight = lowCenter + wallRight * width + params.m_normal * startPadding;

		TCollision wallInfo;



		bool hit = TGO::TestCollision_LineTrace(wallInfo, lowCenter, lowCenter - params.m_normal * testLength, rayRadius, 0x6001c, 0, 0);

		if (hit)
		{


			hit = TGO::TestCollision_LineTrace(wallInfo, highCenter, highCenter - params.m_normal * testLength, rayRadius, 0x6001c, 0, 0);
			if (hit)
			{
				m_script->wallSplat = 1;

				if (impactAngle >= 0.0)

					m_script->wallSplat = 2;

			}
			else
			{


				hit = TGO::TestCollision_LineTrace(wallInfo, highCenter - params.m_normal * railThickness, lowCenter - params.m_normal * railThickness, rayRadius, 0x6001c, 0, 0);
				if (hit)
				{
					m_script->wallSplat = 5;

					if (impactAngle >= 0.0)

						m_script->wallSplat = 6;
				}
				else
				{

					m_script->wallSplat = 3;

					if (impactAngle >= 0.0)

						m_script->wallSplat = 4;
				}
			}





		}
		else
		{
			m_script->wallSplat = 0;
		}
	}
}



void ICharacter::Event_PostPhysics(TEventParams_PostPhysics& physics) // FUNCTION: SHH 0x10569e00 // FUNCTION: SHH360 0x82569c80
{
	if (m_pPhysicsControl)
		m_pPhysicsControl->Event_PostPhysics(physics);
	pScriptData->physical.onBrushLastFrame = TGO::Hier_GetParent(this) != 0;







}


int ICharacter::CreateBoundToAttachmentCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TIDString& idsAttachmentName, const TVector& offset) // FUNCTION: SHH 0x10569e60 // FUNCTION: SHH360 0x8256bca8
{
	if (!m_worldCollisionRep)
		return -1;
	TMatrix4 m(true);
	m.rl = offset;
	physics::TBoundSphereSetupData* pSetupData;
	if (bCharacterBound)
		pSetupData = new physics::TBoundSphereSetupData(0, m, radius, true, idsAttachmentName, this, m_characterBoundsFilter, true);
	else
		pSetupData = new physics::TBoundSphereSetupData(1, m, radius, true, idsAttachmentName, this, m_combatBoundFilter, true);
	pSetupData->Init();
	return m_worldCollisionRep->AddBoundShape(pSetupData);







}

int ICharacter::CreateBoundToBoneCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TIDString& idsBoneName, const TVector& offset) // FUNCTION: SHH 0x1056a250 // FUNCTION: SHH360 0x8256be10
{
	if (!m_worldCollisionRep)
		return -1;
	TMatrix4 m(true);
	m.rl = offset;
	physics::TBoundSphereSetupData* pSetupData;
	if (bCharacterBound)
		pSetupData = new physics::TBoundSphereSetupData(0, m, radius, false, idsBoneName, this, m_characterBoundsFilter, true);
	else
		pSetupData = new physics::TBoundSphereSetupData(1, m, radius, false, idsBoneName, this, m_combatBoundFilter, true);
	pSetupData->Init();
	return m_worldCollisionRep->AddBoundShape(pSetupData);







}

int ICharacter::CreateBoundToOffsetCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TVector& offset) // FUNCTION: SHH 0x1056a640 // FUNCTION: SHH360 0x8256bf78
{
	if (!m_worldCollisionRep)
		return -1;
	TMatrix4 m(true);
	m.rl = offset;
	physics::TBoundSphereSetupData* pSetupData;
	if (bCharacterBound)
		pSetupData = new physics::TBoundSphereSetupData(0, radius, m, this, m_characterBoundsFilter, true);
	else
		pSetupData = new physics::TBoundSphereSetupData(1, radius, m, this, m_combatBoundFilter, true);
	pSetupData->Init();
	return m_worldCollisionRep->AddBoundShape(pSetupData);







}

int ICharacter::CreateBoundToAttachmentCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsAttachmentName, const TVector& offset) // FUNCTION: SHH 0x1056a840 // FUNCTION: SHH360 0x8256c0a8
{
	if (!m_worldCollisionRep)
		return -1;
	TMatrix4 m(true);
	m.rl = offset;
	physics::TBoundCylinderSetupData* pSetupData;
	if (bCharacterBound)
		pSetupData = new physics::TBoundCylinderSetupData(true, idsAttachmentName, 0, radius, m, endPoint1, endPoint2, this, m_characterBoundsFilter, true);
	else
		pSetupData = new physics::TBoundCylinderSetupData(true, idsAttachmentName, 1, radius, m, endPoint1, endPoint2, this, m_combatBoundFilter, true);
	pSetupData->Init();
	return m_worldCollisionRep->AddBoundShape(pSetupData);








}

int ICharacter::CreateBoundToBoneCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsBoneName, const TVector& offset) // FUNCTION: SHH 0x1056aaf0 // FUNCTION: SHH360 0x8256c218
{
	if (!m_worldCollisionRep)
		return -1;
	TMatrix4 m(true);
	m.rl = offset;
	physics::TBoundCylinderSetupData* pSetupData;
	if (bCharacterBound)
		pSetupData = new physics::TBoundCylinderSetupData(false, idsBoneName, 0, radius, m, endPoint1, endPoint2, this, m_characterBoundsFilter, true);
	else
		pSetupData = new physics::TBoundCylinderSetupData(false, idsBoneName, 1, radius, m, endPoint1, endPoint2, this, m_combatBoundFilter, true);
	pSetupData->Init();
	return m_worldCollisionRep->AddBoundShape(pSetupData);








}

int ICharacter::CreateBoundToOffsetCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TVector& offset) // FUNCTION: SHH 0x1056ada0 // FUNCTION: SHH360 0x8256c388
{
	if (!m_worldCollisionRep)
		return -1;
	TMatrix4 m(true);
	m.rl = offset;
	physics::TBoundCylinderSetupData* pSetupData;
	if (bCharacterBound)
		pSetupData = new physics::TBoundCylinderSetupData(0, radius, m, endPoint1, endPoint2, this, m_characterBoundsFilter, true);
	else
		pSetupData = new physics::TBoundCylinderSetupData(1, radius, m, endPoint1, endPoint2, this, m_combatBoundFilter, true);
	pSetupData->Init();
	return m_worldCollisionRep->AddBoundShape(pSetupData);









}

int ICharacter::CreateCharacterProxyBoundCylinderByAttachment(bool bCharacterBound, float radius, const TIDString& idsAttachment1Name, const TIDString& idsAttachment2Name, const TVector& offset) // FUNCTION: SHH 0x1056af90 // FUNCTION: SHH360 0x8256c4e8
{
	if (!m_worldCollisionRep)
		return -1;
	TMatrix4 m(true);
	m.rl = offset;
	physics::TBoundCylinderSetupData* pSetupData;
	if (bCharacterBound)
		pSetupData = new physics::TBoundCylinderSetupData(0, m, radius, true, idsAttachment1Name, idsAttachment2Name, this, m_characterBoundsFilter, true);
	else
		pSetupData = new physics::TBoundCylinderSetupData(1, m, radius, true, idsAttachment1Name, idsAttachment2Name, this, m_combatBoundFilter, true);
	pSetupData->Init();
	return m_worldCollisionRep->AddBoundShape(pSetupData);









}

int ICharacter::CreateCharacterProxyBoundCylinderByBone(bool bCharacterBound, float radius, const TIDString& idsBone1Name, const TIDString& idsBone2Name, const TVector& offset) // FUNCTION: SHH 0x1056b240 // FUNCTION: SHH360 0x8256c660
{
	if (!m_worldCollisionRep)
		return -1;
	TMatrix4 m(true);
	m.rl = offset;
	physics::TBoundCylinderSetupData* pSetupData;
	if (bCharacterBound)
		pSetupData = new physics::TBoundCylinderSetupData(0, m, radius, false, idsBone1Name, idsBone2Name, this, m_characterBoundsFilter, true);
	else
		pSetupData = new physics::TBoundCylinderSetupData(1, m, radius, false, idsBone1Name, idsBone2Name, this, m_combatBoundFilter, true);
	pSetupData->Init();
	return m_worldCollisionRep->AddBoundShape(pSetupData);









}

int ICharacter::CreateBoundToAttachmentCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsAttachmentName, const TVector& offset) // FUNCTION: SHH 0x1056b4f0 // FUNCTION: SHH360 0x8256c7d8
{
	if (!m_worldCollisionRep)
		return -1;
	TMatrix4 m(true);
	m.rl = offset;
	physics::TBoundCapsuleSetupData* pSetupData;
	if (bCharacterBound)
		pSetupData = new physics::TBoundCapsuleSetupData(true, idsAttachmentName, 0, radius, m, endPoint1, endPoint2, this, m_characterBoundsFilter, true);
	else
		pSetupData = new physics::TBoundCapsuleSetupData(true, idsAttachmentName, 1, radius, m, endPoint1, endPoint2, this, m_combatBoundFilter, true);
	pSetupData->Init();
	return m_worldCollisionRep->AddBoundShape(pSetupData);








}

int ICharacter::CreateBoundToBoneCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsBoneName, const TVector& offset) // FUNCTION: SHH 0x1056b7a0 // FUNCTION: SHH360 0x8256c948
{
	if (!m_worldCollisionRep)
		return -1;
	TMatrix4 m(true);
	m.rl = offset;
	physics::TBoundCapsuleSetupData* pSetupData;
	if (bCharacterBound)
		pSetupData = new physics::TBoundCapsuleSetupData(false, idsBoneName, 0, radius, m, endPoint1, endPoint2, this, m_characterBoundsFilter, true);
	else
		pSetupData = new physics::TBoundCapsuleSetupData(false, idsBoneName, 1, radius, m, endPoint1, endPoint2, this, m_combatBoundFilter, true);
	pSetupData->Init();
	return m_worldCollisionRep->AddBoundShape(pSetupData);








}

int ICharacter::CreateBoundToOffsetCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TVector& offset) // FUNCTION: SHH 0x1056ba50 // FUNCTION: SHH360 0x8256cab8
{
	if (!m_worldCollisionRep)
		return -1;
	TMatrix4 m(true);
	m.rl = offset;
	physics::TBoundCapsuleSetupData* pSetupData;
	if (bCharacterBound)
		pSetupData = new physics::TBoundCapsuleSetupData(0, radius, m, endPoint1, endPoint2, this, m_characterBoundsFilter, true);
	else
		pSetupData = new physics::TBoundCapsuleSetupData(1, radius, m, endPoint1, endPoint2, this, m_combatBoundFilter, true);
	pSetupData->Init();
	return m_worldCollisionRep->AddBoundShape(pSetupData);









}

int ICharacter::CreateCharacterProxyBoundCapsuleByAttachment(bool bCharacterBound, float radius, const TIDString& idsAttachment1Name, const TIDString& idsAttachment2Name, const TVector& offset) // FUNCTION: SHH 0x1056bc40 // FUNCTION: SHH360 0x8256cc18
{
	if (!m_worldCollisionRep)
		return -1;
	TMatrix4 m(true);
	m.rl = offset;
	physics::TBoundCapsuleSetupData* pSetupData;
	if (bCharacterBound)
		pSetupData = new physics::TBoundCapsuleSetupData(0, m, radius, true, idsAttachment1Name, idsAttachment2Name, this, m_characterBoundsFilter, true);
	else
		pSetupData = new physics::TBoundCapsuleSetupData(1, m, radius, true, idsAttachment1Name, idsAttachment2Name, this, m_combatBoundFilter, true);
	pSetupData->Init();
	return m_worldCollisionRep->AddBoundShape(pSetupData);









}

int ICharacter::CreateCharacterProxyBoundCapsuleByBone(bool bCharacterBound, float radius, const TIDString& idsBone1Name, const TIDString& idsBone2Name, const TVector& offset) // FUNCTION: SHH 0x1056bef0 // FUNCTION: SHH360 0x8256cd90
{
	if (!m_worldCollisionRep)
		return -1;
	TMatrix4 m(true);
	m.rl = offset;
	physics::TBoundCapsuleSetupData* pSetupData;
	if (bCharacterBound)
		pSetupData = new physics::TBoundCapsuleSetupData(0, m, radius, false, idsBone1Name, idsBone2Name, this, m_characterBoundsFilter, true);
	else
		pSetupData = new physics::TBoundCapsuleSetupData(1, m, radius, false, idsBone1Name, idsBone2Name, this, m_combatBoundFilter, true);
	pSetupData->Init();
	return m_worldCollisionRep->AddBoundShape(pSetupData);









}

void ICharacter::AddBoundToWorld(int boundHandle) // FUNCTION: SHH 0x1056c1a0 // FUNCTION: SHH360 0x8256fc60
{
	if (!m_worldCollisionRep)
		return;
	m_worldCollisionRep->AddBoundShapeToPhantom(boundHandle);
	UpdatePrimaryBoundDimensions();



}

void ICharacter::RemoveBoundFromWorld(int boundHandle) // FUNCTION: SHH 0x1056c1e0 // FUNCTION: SHH360 0x8256fca0
{
	if (!BoundExists(boundHandle))
		return;
	m_worldCollisionRep->RemoveBoundShapeFromPhantom(boundHandle);
	UpdatePrimaryBoundDimensions();



}

void ICharacter::SetBoundIsUpdating(int boundHandle, bool bUpdating) // FUNCTION: SHH 0x1056c220 // FUNCTION: SHH360 0x8256dea8
{
	if (!BoundExists(boundHandle))
		return;
	m_worldCollisionRep->SetBoundUpdating(boundHandle, bUpdating);



}

void ICharacter::DestroyBound(int boundHandle) // FUNCTION: SHH 0x1056c270 // FUNCTION: SHH360 0x8256df08
{
	if (!BoundExists(boundHandle))
		return;
	m_worldCollisionRep->RemoveBoundShape(boundHandle);



}

bool ICharacter::BoundUpdating(int boundHandle) const // FUNCTION: SHH 0x1056c2c0 // FUNCTION: SHH360 0x8256df78
{
	if (!m_worldCollisionRep)
		return false;
	return m_worldCollisionRep->BoundUpdating(boundHandle);


}


bool ICharacter::BoundInWorld(int boundHandle) const // FUNCTION: SHH 0x1056c300 // FUNCTION: SHH360 0x8256df98
{
	if (!BoundExists(boundHandle))
		return false;
	return m_worldCollisionRep->BoundShapeInPhantom(boundHandle);



}

bool ICharacter::BoundExists(int boundHandle) const // FUNCTION: SHH 0x1056c350 // FUNCTION: SHH360 0x82569ce8
{
	if (!m_worldCollisionRep)
		return false;
	return m_worldCollisionRep->BoundShapeExists(boundHandle);


}


EBoundType ICharacter::GetBoundType(int boundHandle) const // FUNCTION: SHH 0x1056c390 // FUNCTION: SHH360 0x8256e010
{
	if (!BoundExists(boundHandle))
		return BOUND_TYPE_INVALID;
	return m_worldCollisionRep->GetBoundType(boundHandle);



}

float ICharacter::GetBoundRadius(int boundHandle) const // FUNCTION: SHH 0x1056c3e0 // FUNCTION: SHH360 0x82569d08
{
	if (!BoundExists(boundHandle))
		return 0.0f;
	return m_worldCollisionRep->GetBoundRadius(boundHandle);



}

float ICharacter::GetBoundHeight(int boundHandle) const // FUNCTION: SHH 0x1056c420 // FUNCTION: SHH360 0x8256e088
{
	if (!BoundExists(boundHandle))
		return 0.0f;
	TVector ep1;
	m_worldCollisionRep->GetBoundEndPoint1(boundHandle, ep1);
	TVector ep2;
	m_worldCollisionRep->GetBoundEndPoint2(boundHandle, ep2);
	if (GetBoundType(boundHandle) == BOUND_TYPE_CAPSULE)
		return (ep2 - ep1).Length() + GCORE_REAL(2.0) * GetBoundRadius(boundHandle);
	return (ep2 - ep1).Length();






}

TVector ICharacter::GetBoundEndPoint1(int boundHandle) const // FUNCTION: SHH 0x1056c4f0 // FUNCTION: SHH360 0x8256cf08
{
	if (!BoundExists(boundHandle))
		return TVector::ZERO;
	TVector ep1;
	m_worldCollisionRep->GetBoundEndPoint1(boundHandle, ep1);
	return ep1;



}

TVector ICharacter::GetBoundEndPoint2(int boundHandle) const // FUNCTION: SHH 0x1056c590 // FUNCTION: SHH360 0x8256cfb0
{
	if (!BoundExists(boundHandle))
		return TVector::ZERO;
	TVector ep2;
	m_worldCollisionRep->GetBoundEndPoint2(boundHandle, ep2);
	return ep2;



}

int ICharacter::GetNumberOfBoundsInWorld() const // FUNCTION: SHH 0x1056c630 // FUNCTION: SHH360 0x8256d058
{
	if (!m_worldCollisionRep)
		return 0;
	return m_worldCollisionRep->NumberOfBoundShapes();



}

bool ICharacter::CharacterHasCombatBounds() const // FUNCTION: SHH 0x1056c670 // FUNCTION: SHH360 0x82569d80
{
	if (m_worldCollisionRep)
		return m_worldCollisionRep->GroupIDExists(1);
	return false;

}


void ICharacter::SetCombatBoundsEnabled(bool enable) // FUNCTION: SHH 0x1056c6b0 // FUNCTION: SHH360 0x82569da0
{
	if (enable)
	{
		m_combatBoundFilter = PHYSICS_CLASS_COMBATBOUND;
		if (m_worldCollisionRep)
			m_worldCollisionRep->ChangeGroupFilterInfo(1, m_combatBoundFilter);
	}
	else
	{
		m_combatBoundFilter = PHYSICS_CLASS_DEAD_CHARACTER;
		if (m_worldCollisionRep)
			m_worldCollisionRep->ChangeGroupFilterInfo(1, m_combatBoundFilter);
	}



}




void ICharacter::SetCharacterBoundsEnabled(bool enable) // FUNCTION: SHH 0x1056c760 // FUNCTION: SHH360 0x82569df8
{
	if (enable)
	{
		m_characterBoundsFilter = PHYSICS_CLASS_AI;
		if (!IsAIControlled())
			m_characterBoundsFilter = PHYSICS_CLASS_PLAYER;
		m_objectBoundsFilter = PHYSICS_CLASS_DYNAMICBOUND;
	}
	else
	{
		m_characterBoundsFilter = PHYSICS_CLASS_DISABLED_CHARACTER;
		m_objectBoundsFilter = PHYSICS_CLASS_NONE;
	}
	if (m_worldCollisionRep)
	{
		m_worldCollisionRep->ChangeGroupFilterInfo(0, m_characterBoundsFilter);
		m_worldCollisionRep->ChangeFilterInfo(m_objectBoundsHandle, m_objectBoundsFilter);
	}


}

void ICharacter::SetDynamicBoundsEnabled(bool enable) // FUNCTION: SHH 0x1056c840 // FUNCTION: SHH360 0x82569e98
{
	if (enable)
		m_objectBoundsFilter = PHYSICS_CLASS_DYNAMICBOUND;
	else
		m_objectBoundsFilter = PHYSICS_CLASS_NONE;
	if (m_worldCollisionRep)
		m_worldCollisionRep->ChangeFilterInfo(m_objectBoundsHandle, m_objectBoundsFilter);





}



void ICharacter::UpdateBoundOffset(int boundHandle, const TVector& offset) // FUNCTION: SHH 0x1056c8c0 // FUNCTION: SHH360 0x8256e1c8
{
	if (m_worldCollisionRep)
	{
		TMatrix4 m(true);
		m.rl = offset;
		m_worldCollisionRep->UpdateBoundOffset(boundHandle, m);
	}
}


void ICharacter::OffsetCharacterProxy(const TVector& offset, float timeToOffset) // FUNCTION: SHH 0x1056c940 // FUNCTION: SHH360 0x82569ed8
{
	if (m_worldCollisionRep)
		m_worldCollisionRep->OffsetProxy(offset, timeToOffset);


}


void ICharacter::OverridePrimaryBoundRadius(float radius) // FUNCTION: SHH 0x1056c9b0 // FUNCTION: SHH360 0x82569f10
{
	m_bOverridePrimaryBoundRadius = true;
	m_fPrimaryBoundRadius = radius;
}

void ICharacter::RemoveCharacterBoundFromWorld() // FUNCTION: SHH 0x1056c9e0 // FUNCTION: SHH360 0x8256fd18
{
	if (m_bUsingSecondaryCharacterHandle && BoundInWorld(m_characterBoundSecondaryHandle))
		RemoveBoundFromWorld(m_characterBoundSecondaryHandle);
	else if (BoundInWorld(m_characterBoundHandle))
		RemoveBoundFromWorld(m_characterBoundHandle);




}

void ICharacter::RemoveCombatBoundFromWorld() // FUNCTION: SHH 0x1056ca60 // FUNCTION: SHH360 0x8256fd90
{
	if (m_bUsingSecondaryCombatHandle && BoundInWorld(m_combatBoundSecondaryHandle))
		RemoveBoundFromWorld(m_combatBoundSecondaryHandle);
	else if (BoundExists(m_combatBoundHandle))
		RemoveBoundFromWorld(m_combatBoundHandle);




}

void ICharacter::AddCharacterBoundToWorld() // FUNCTION: SHH 0x1056cae0 // FUNCTION: SHH360 0x8256fe18
{
	if (m_bUsingSecondaryCharacterHandle && !BoundInWorld(m_characterBoundSecondaryHandle))
		AddBoundToWorld(m_characterBoundSecondaryHandle);
	else if (!BoundInWorld(m_characterBoundHandle))
		AddBoundToWorld(m_characterBoundHandle);




}

void ICharacter::AddCombatBoundToWorld() // FUNCTION: SHH 0x1056cb60 // FUNCTION: SHH360 0x8256fea8
{
	if (m_bUsingSecondaryCombatHandle && !BoundInWorld(m_combatBoundSecondaryHandle))
		AddBoundToWorld(m_combatBoundSecondaryHandle);
	else if (!BoundInWorld(m_combatBoundHandle))
		AddBoundToWorld(m_combatBoundHandle);




}
float ICharacter::GetCombatBoundRadius() const // FUNCTION: SHH 0x1056cbe0 // Verify the primary and secondary handle branches against retail. // FUNCTION: SHH360 0x8256e248
{
	if (!m_worldCollisionRep || (m_bUsingSecondaryCombatHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCombatHandle && !BoundInWorld(m_characterBoundHandle)) ||
		m_combatBoundType == BOUND_TYPE_INVALID || m_combatBoundType == BOUND_TYPE_NONE)
		return m_characterPhantomRadius;

	if (m_bUsingSecondaryCombatHandle)
		return m_worldCollisionRep->GetBoundRadius(m_combatBoundSecondaryHandle);
	else if (BoundExists(m_characterBoundHandle))
		return m_worldCollisionRep->GetBoundRadius(m_combatBoundHandle);

	return m_characterPhantomRadius;



}

float ICharacter::GetCombatBoundHeight() const // FUNCTION: SHH 0x1056ccd0 // FUNCTION: SHH360 0x8256e350
{
	if (!m_worldCollisionRep || (m_bUsingSecondaryCombatHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) || (!m_bUsingSecondaryCombatHandle && !BoundInWorld(m_characterBoundHandle)) || m_combatBoundType == BOUND_TYPE_INVALID || m_combatBoundType == BOUND_TYPE_NONE)
		return m_primaryBoundHeight;

	TVector ep1;
	TVector ep2;
	if (m_bUsingSecondaryCombatHandle)
	{
		m_worldCollisionRep->GetBoundEndPoint1(m_combatBoundSecondaryHandle, ep1);
		m_worldCollisionRep->GetBoundEndPoint2(m_combatBoundSecondaryHandle, ep2);
	}
	else
	{
		m_worldCollisionRep->GetBoundEndPoint1(m_combatBoundHandle, ep1);
		m_worldCollisionRep->GetBoundEndPoint2(m_combatBoundHandle, ep2);
	}
	return (ep2 - ep1).Length();

}

const TVector ICharacter::GetCombatBoundEndPoint1() const // FUNCTION: SHH 0x1056ce20 // Verify the return buffer copy and the zero-vector fallback. // FUNCTION: SHH360 0x8256e468
{
	if (!m_worldCollisionRep || (m_bUsingSecondaryCombatHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCombatHandle && !BoundInWorld(m_characterBoundHandle)) ||
		m_combatBoundType == BOUND_TYPE_INVALID || m_combatBoundType == BOUND_TYPE_NONE)
		return TVector(0.0f, 0.0f, 0.0f);

	TVector ep1;
	if (m_bUsingSecondaryCombatHandle)
		m_worldCollisionRep->GetBoundEndPoint1(m_combatBoundSecondaryHandle, ep1);
	else
		m_worldCollisionRep->GetBoundEndPoint1(m_combatBoundHandle, ep1);
	return ep1;




}

const TVector ICharacter::GetCombatBoundEndPoint2() const // FUNCTION: SHH 0x1056cf60 // Verify the return buffer copy and the zero-vector fallback. // FUNCTION: SHH360 0x8256e558
{
	if (!m_worldCollisionRep || (m_bUsingSecondaryCombatHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCombatHandle && !BoundInWorld(m_characterBoundHandle)) ||
		m_combatBoundType == BOUND_TYPE_INVALID || m_combatBoundType == BOUND_TYPE_NONE)
		return TVector(0.0f, 0.0f, 0.0f);

	TVector ep2;
	if (m_bUsingSecondaryCombatHandle)
		m_worldCollisionRep->GetBoundEndPoint2(m_combatBoundSecondaryHandle, ep2);
	else
		m_worldCollisionRep->GetBoundEndPoint2(m_combatBoundHandle, ep2);
	return ep2;





}

bool ICharacter::CombatBoundExists() // FUNCTION: SHH 0x1056d0a0 // FUNCTION: SHH360 0x8256e648
{
	if (!m_worldCollisionRep || (m_bUsingSecondaryCombatHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) || (!m_bUsingSecondaryCombatHandle && !BoundInWorld(m_characterBoundHandle)) || m_combatBoundType == BOUND_TYPE_INVALID || m_combatBoundType == BOUND_TYPE_NONE)
		return false;
	return m_worldCollisionRep->GroupIDExists(1);



}

float ICharacter::GetPrimaryBoundRadius() const // FUNCTION: SHH 0x1056d140 // FUNCTION: SHH360 0x82569f20
{
	return m_fPrimaryBoundRadius;
}

float ICharacter::GetPrimaryBoundHeight() const // FUNCTION: SHH 0x1056d160 // FUNCTION: SHH360 0x82569f28
{
	return m_fPrimaryBoundHeight;
}

void ICharacter::UpdatePrimaryBoundDimensions() // FUNCTION: SHH 0x1056d180 // FUNCTION: SHH360 0x8256e700
{
	m_fPrimaryBoundRadius = 0.0f;
	m_fPrimaryBoundHeight = 0.0f;

	if (m_bUsingSecondaryCharacterHandle && BoundInWorld(m_characterBoundSecondaryHandle))
	{
		if (!m_bOverridePrimaryBoundRadius)
			m_fPrimaryBoundRadius = GetBoundRadius(m_characterBoundSecondaryHandle);
		m_fPrimaryBoundHeight = GetBoundHeight(m_characterBoundSecondaryHandle);
	}
	else if (BoundInWorld(m_characterBoundHandle))
	{
		if (!m_bOverridePrimaryBoundRadius)
			m_fPrimaryBoundRadius = GetBoundRadius(m_characterBoundHandle);
		m_fPrimaryBoundHeight = GetBoundHeight(m_characterBoundHandle);
	}
	else
	{
		float largestRadius = 0.0f;
		float largestHeight = 0.0f;
		if (m_physicsRep && m_physicsRep->GetCharacterProxy())
		{
			const physics::TBoundShapeManager& manager = m_physicsRep->GetCharacterProxy()->GetBoundShapeManager();
			unsigned int numBounds = manager.NumberOfBoundShapes();
			for (unsigned int i = 0; i < numBounds; ++i)
			{
				if (!BoundInWorld(i))
					continue;
				float radius = GetBoundRadius(i);
				float height = GetBoundRadius(i); // original bug: calls GetBoundRadius instead of GetBoundHeight
				if (radius > largestRadius)
					largestRadius = radius;
				if (height > largestHeight)
					largestHeight = height;
			}
			m_fPrimaryBoundRadius = largestRadius;
			m_fPrimaryBoundHeight = largestHeight;
		}
	}

	if (m_fPrimaryBoundRadius < 10.0)
		m_fPrimaryBoundRadius = 10.0f;
	if (m_fPrimaryBoundHeight < 10.0)
		m_fPrimaryBoundHeight = 69.0f;














}

const TVector ICharacter::GetPrimaryBoundEndPoint1() const // FUNCTION: SHH 0x1056d3f0 // FUNCTION: SHH360 0x8256e898
{
	if (m_bUsingSecondaryCharacterHandle && BoundInWorld(m_characterBoundSecondaryHandle))
		return GetBoundEndPoint1(m_characterBoundSecondaryHandle);
	else if (BoundInWorld(m_characterBoundHandle))
		return GetBoundEndPoint1(m_characterBoundHandle);
	return TVector::ZERO;




}

const TVector ICharacter::GetPrimaryBoundEndPoint2() const // FUNCTION: SHH 0x1056d4b0 // FUNCTION: SHH360 0x8256e958
{
	if (m_bUsingSecondaryCharacterHandle && BoundInWorld(m_characterBoundSecondaryHandle))
		return GetBoundEndPoint2(m_characterBoundSecondaryHandle);
	else if (BoundInWorld(m_characterBoundHandle))
		return GetBoundEndPoint2(m_characterBoundHandle);
	return TVector::ZERO;




}

void ICharacter::InitCharacterAndCombatBounds() // FUNCTION: SHH 0x1056d570 // FUNCTION: SHH360 0x8256ff38
{
	physics::InitPhysics(this);


	if (pBaseInformation)
	{
		if (static_cast<float>(pBaseInformation->m_combatBoundDefualtHeight) > 0.0 && static_cast<float>(pBaseInformation->m_combatBoundDefualtRadius) > 0.0
			&& m_combatBoundType != BOUND_TYPE_CAPSULE && m_combatBoundType != BOUND_TYPE_CYLINDER)
			m_combatBoundType = BOUND_TYPE_CYLINDER;

		m_characterPhantomRadius = static_cast<float>(pBaseInformation->m_characterPhantomRadius);

	}
	else
		m_characterPhantomRadius = 20.0f;



	if ((m_combatBoundType == BOUND_TYPE_CYLINDER || m_combatBoundType == BOUND_TYPE_CAPSULE) && pBaseInformation)

		if (static_cast<float>(pBaseInformation->m_combatBoundDefualtHeight) <= 0.0 || static_cast<float>(pBaseInformation->m_combatBoundDefualtRadius) <= 0.0)
			m_combatBoundType = BOUND_TYPE_INVALID;





	if (!IsAIControlled())
		m_characterBoundsFilter = PHYSICS_CLASS_PLAYER;

	if (Ghosted())
		m_combatBoundFilter = PHYSICS_CLASS_NONE;



	physics::TCharacterProxyProps proxyProps(m_characterBoundsFilter);
	m_worldCollisionRep = physics::collision::CreateCharacterProxy(this, proxyProps);


	if (pBaseInformation)
	{


		if (m_characterBoundType == BOUND_TYPE_CAPSULE)
		{
			TVector ep1(0.0f, pBaseInformation->m_characterBoundDefaultRadius + m_worldCollisionRep->GetVerticalOffset(), 0.0f);
			TVector ep2(0.0f, pBaseInformation->m_characterBoundDefaultHeight - pBaseInformation->m_characterBoundDefaultRadius + m_worldCollisionRep->GetVerticalOffset(), 0.0f);
			m_characterBoundHandle = CreateBoundToOffsetCharacterProxyBoundCapsule(true, static_cast<float>(pBaseInformation->m_characterBoundDefaultRadius), ep1, ep2, g_initialCharacterBoundOffset);
		}


		else
		{
			TVector ep1(0.0f, 0.0f, 0.0f);
			TVector ep2(0.0f, static_cast<float>(pBaseInformation->m_characterBoundDefaultHeight), 0.0f);

			m_characterBoundHandle = CreateBoundToOffsetCharacterProxyBoundCylinder(true, static_cast<float>(pBaseInformation->m_characterBoundDefaultRadius), ep1, ep2, g_initialCharacterBoundOffset);
		}
	}

	else if (m_characterBoundType == BOUND_TYPE_CAPSULE)
	{
		TVector ep1(0.0f, 10.0f, 0.0f);
		TVector ep2(0.0f, 59.0f, 0.0f);
		m_characterBoundHandle = CreateBoundToOffsetCharacterProxyBoundCapsule(true, 10.0f, ep1, ep2, g_initialCharacterBoundOffset);
	}
	else
	{
		TVector ep1(0.0f, 0.0f, 0.0f);
		TVector ep2(0.0f, 69.0f, 0.0f);
		m_characterBoundHandle = CreateBoundToOffsetCharacterProxyBoundCapsule(true, 10.0f, ep1, ep2, g_initialCharacterBoundOffset);
	}
	AddBoundToWorld(m_characterBoundHandle);
	physics::TBoundCylinderSetupData* pSetupData = new physics::TBoundCylinderSetupData(2, 17.0f, TMatrix4(true), TVector(0.0f, -5.0f, 0.0f), TVector(0.0f, 69.0f, 0.0f), this, m_objectBoundsFilter, true);
	pSetupData->Init();
	m_objectBoundsHandle = m_worldCollisionRep->AddBoundShape(pSetupData);
	AddBoundToWorld(m_objectBoundsHandle);

	if ((m_combatBoundType == BOUND_TYPE_CAPSULE || m_combatBoundType == BOUND_TYPE_CYLINDER) && pBaseInformation)
	{



		if (m_combatBoundType == BOUND_TYPE_CAPSULE)
		{
			TVector ep1(0.0f, static_cast<float>(pBaseInformation->m_combatBoundDefualtRadius), 0.0f);
			TVector ep2(0.0f, static_cast<float>(pBaseInformation->m_combatBoundDefualtHeight - pBaseInformation->m_combatBoundDefualtRadius), 0.0f);
			m_combatBoundHandle = CreateBoundToOffsetCharacterProxyBoundCapsule(false, static_cast<float>(pBaseInformation->m_combatBoundDefualtRadius), ep1, ep2, TVector::ZERO);
		}
		else
		{
			TVector ep1(0.0f, 0.0f, 0.0f);
			TVector ep2(0.0f, static_cast<float>(pBaseInformation->m_combatBoundDefualtHeight), 0.0f);
			m_combatBoundHandle = CreateBoundToOffsetCharacterProxyBoundCylinder(false, static_cast<float>(pBaseInformation->m_combatBoundDefualtRadius), ep1, ep2, TVector::ZERO);
		}
		if (m_bCombatBoundEnabled)
			AddBoundToWorld(m_combatBoundHandle);
	}


	if (Ghosted())
		m_worldCollisionRep->Disable();
	else m_worldCollisionRep->Enable();
}
#ifdef _XBOX
void ICharacter::SetCombatBoundRadius(float radius) // FUNCTION: SHH360 0x82570490
{
	if (!m_worldCollisionRep || (m_bUsingSecondaryCombatHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCombatHandle && !BoundInWorld(m_characterBoundHandle)) ||
		m_combatBoundType == BOUND_TYPE_INVALID || m_combatBoundType == BOUND_TYPE_NONE)
		return;

	ASSERTMSG((radius>0), "Combat bound radius must be greater than 0");
#else











void ICharacter::SetCombatBoundRadius(float radius) // FUNCTION: SHH 0x1056e010
{
	if (!m_worldCollisionRep || (m_bUsingSecondaryCombatHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCombatHandle && !BoundInWorld(m_characterBoundHandle)) ||
		m_combatBoundType == BOUND_TYPE_INVALID || m_combatBoundType == BOUND_TYPE_NONE)
		return;

	ASSERTMSG((radius>0), "Combat bound radius must be greater than 0");
#endif
	TVector ep1, ep2;
	if (m_bUsingSecondaryCombatHandle)
	{
		ep1 = GetBoundEndPoint1(m_combatBoundSecondaryHandle);
		ep2 = GetBoundEndPoint2(m_combatBoundSecondaryHandle);
		RemoveBoundFromWorld(m_combatBoundSecondaryHandle);
		DestroyBound(m_combatBoundSecondaryHandle);
	}
	else
	{
		ep1 = GetBoundEndPoint1(m_combatBoundHandle);
		ep2 = GetBoundEndPoint2(m_combatBoundHandle);
		RemoveBoundFromWorld(m_combatBoundHandle);
	}

	if (m_combatBoundType == BOUND_TYPE_CYLINDER)
	{
		m_combatBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCylinder(false, radius, ep1, ep2, TVector::ZERO);
	}
	else
	{
		m_combatBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCapsule(false, radius, ep1, ep2, TVector::ZERO);
	}

	AddBoundToWorld(m_combatBoundSecondaryHandle);
	m_bUsingSecondaryCombatHandle = true;
}

void ICharacter::SetCombatBound(const TVector& ep1, const TVector& ep2, float radius) // FUNCTION: SHH 0x1056e2f0 // STUB: SHH360 0x82570698
{
	if (!m_worldCollisionRep || (m_bUsingSecondaryCombatHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCombatHandle && !BoundInWorld(m_characterBoundHandle)) ||
		m_combatBoundType == BOUND_TYPE_INVALID || m_combatBoundType == BOUND_TYPE_NONE)
		return;

	ASSERTMSG((radius>0), "Combat bound radius must be greater than 0");

	if (m_bUsingSecondaryCombatHandle)
	{
		RemoveBoundFromWorld(m_combatBoundSecondaryHandle);
		DestroyBound(m_combatBoundSecondaryHandle);
	}
	else
	{
		RemoveBoundFromWorld(m_combatBoundHandle);
	}

	if (m_combatBoundType == BOUND_TYPE_CYLINDER)
	{
		m_combatBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCylinder(false, radius, ep1, ep2, TVector::ZERO);
	}
	else
	{
		m_combatBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCapsule(false, radius, ep1, ep2, TVector::ZERO);
	}

	AddBoundToWorld(m_combatBoundSecondaryHandle);
	m_bUsingSecondaryCombatHandle = true;
}

void ICharacter::SetCombatBound(float height, float radius, bool useOldRadius) // FUNCTION: SHH 0x1056e4d0 // STUB: SHH360 0x825707f8
{
	if (!m_worldCollisionRep || (m_bUsingSecondaryCombatHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCombatHandle && !BoundInWorld(m_characterBoundHandle)) ||
		m_combatBoundType == BOUND_TYPE_INVALID || m_combatBoundType == BOUND_TYPE_NONE)
		return;

	if (useOldRadius && m_bUsingSecondaryCombatHandle)
	{
		radius = GetBoundRadius(m_combatBoundSecondaryHandle);
	}
	else if (useOldRadius && !m_bUsingSecondaryCombatHandle)
	{
		radius = GetBoundRadius(m_combatBoundHandle);
	}

	ASSERTMSG((radius>0), "Combat bound radius must be greater than 0");

	if (m_bUsingSecondaryCombatHandle)
	{
		RemoveBoundFromWorld(m_combatBoundSecondaryHandle);
		DestroyBound(m_combatBoundSecondaryHandle);
	}
	else
	{
		RemoveBoundFromWorld(m_combatBoundHandle);
	}

	TVector ep1, ep2;
	if (m_combatBoundType == BOUND_TYPE_CYLINDER)
	{
		ep1.Set(0.0f, 0.0f, 0.0f);
		ep2.Set(0.0f, height, 0.0f);
		m_combatBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCylinder(false, radius, ep1, ep2, TVector::ZERO);
	}
	else
	{
		ep1.Set(0.0f, radius, 0.0f);
		ep2.Set(0.0f, height - radius, 0.0f);
		m_combatBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCapsule(false, radius, ep1, ep2, TVector::ZERO);
	}

	AddBoundToWorld(m_combatBoundSecondaryHandle);
	m_bUsingSecondaryCombatHandle = true;
}

void ICharacter::CombatBound_Scale(float scaleRadius, float scaleHeight) // FUNCTION: SHH 0x1056e7e0 // FUNCTION: SHH360 0x825709e8
{
	if (!m_worldCollisionRep || (m_bUsingSecondaryCombatHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCombatHandle && !BoundInWorld(m_characterBoundHandle)) ||
		m_combatBoundType == BOUND_TYPE_INVALID || m_combatBoundType == BOUND_TYPE_NONE)
		return;
	float radius;
	TVector ep1, ep2;
	if (m_bUsingSecondaryCombatHandle)
	{
		radius = GetBoundRadius(m_combatBoundSecondaryHandle);
		ep1 = GetBoundEndPoint1(m_combatBoundSecondaryHandle);
		ep2 = GetBoundEndPoint2(m_combatBoundSecondaryHandle);
		RemoveBoundFromWorld(m_combatBoundSecondaryHandle);
		DestroyBound(m_combatBoundSecondaryHandle);
	}
	else
	{
		radius = GetBoundRadius(m_combatBoundHandle);
		ep1 = GetBoundEndPoint1(m_combatBoundHandle);
		ep2 = GetBoundEndPoint2(m_combatBoundHandle);
		RemoveBoundFromWorld(m_combatBoundHandle);
	}
	TVector dir = ep2 - ep1;
	float length = dir.Normalize() * scaleHeight;
	radius *= scaleRadius;
	ep2 = ep1 + dir * length;
	if (m_combatBoundType == BOUND_TYPE_CYLINDER)
		m_combatBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCylinder(false, radius, ep1, ep2, TVector::ZERO);
	else
		m_combatBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCapsule(false, radius, ep1, ep2, TVector::ZERO);
	AddBoundToWorld(m_combatBoundSecondaryHandle);
	m_bUsingSecondaryCombatHandle = true;









}

void ICharacter::ResetCombatBound() // FUNCTION: SHH 0x1056eb80 // FUNCTION: SHH360 0x82570c80
{
	if (!m_worldCollisionRep || (m_bUsingSecondaryCombatHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCombatHandle && !BoundInWorld(m_characterBoundHandle)) ||
		m_combatBoundType == BOUND_TYPE_INVALID || m_combatBoundType == BOUND_TYPE_NONE)
		return;

	if (m_bUsingSecondaryCombatHandle)
	{
		RemoveBoundFromWorld(m_combatBoundSecondaryHandle);
		DestroyBound(m_combatBoundSecondaryHandle);
		AddBoundToWorld(m_combatBoundHandle);
		m_bUsingSecondaryCombatHandle = false;
	}
}

void ICharacter::SetPrimaryBoundRadius(float radius) // FUNCTION: SHH 0x1056ec50 // STUB: SHH360 0x82570d58
{
	if (!m_worldCollisionRep ||
		(m_bUsingSecondaryCharacterHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCharacterHandle && !BoundInWorld(m_characterBoundHandle)))
		return;

	ASSERTMSG((radius>0), "Character bound radius must be greater than 0");

	TVector ep1, ep2;
	if (m_bUsingSecondaryCharacterHandle)
	{
		ep1 = GetBoundEndPoint1(m_characterBoundSecondaryHandle);
		ep2 = GetBoundEndPoint2(m_characterBoundSecondaryHandle);
		RemoveBoundFromWorld(m_characterBoundSecondaryHandle);
		DestroyBound(m_characterBoundSecondaryHandle);
	}
	else
	{
		ep1 = GetBoundEndPoint1(m_characterBoundHandle);
		ep2 = GetBoundEndPoint2(m_characterBoundHandle);
		RemoveBoundFromWorld(m_characterBoundHandle);
	}

	if (m_characterBoundType == BOUND_TYPE_CYLINDER)
	{
		m_characterBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCylinder(true, radius, ep1, ep2, TVector::ZERO);
	}
	else
	{
		m_characterBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCapsule(true, radius, ep1, ep2, TVector::ZERO);
	}

	AddBoundToWorld(m_characterBoundSecondaryHandle);
	m_bUsingSecondaryCharacterHandle = true;
}

void ICharacter::SetPrimaryBound(const TVector& ep1, const TVector& ep2, float radius) // FUNCTION: SHH 0x1056ef10 // STUB: SHH360 0x82570f50
{
	if (!m_worldCollisionRep ||
		(m_bUsingSecondaryCharacterHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCharacterHandle && !BoundInWorld(m_characterBoundHandle)))
		return;

	ASSERTMSG((radius>0), "Character bound radius must be greater than 0");

	if (m_bUsingSecondaryCharacterHandle)
	{
		RemoveBoundFromWorld(m_characterBoundSecondaryHandle);
		DestroyBound(m_characterBoundSecondaryHandle);
	}
	else
	{
		RemoveBoundFromWorld(m_characterBoundHandle);
	}

	if (m_characterBoundType == BOUND_TYPE_CYLINDER)
	{
		m_characterBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCylinder(true, radius, ep1, ep2, TVector::ZERO);
	}
	else
	{
		m_characterBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCapsule(true, radius, ep1, ep2, TVector::ZERO);
	}
	AddBoundToWorld(m_characterBoundSecondaryHandle);
	m_bUsingSecondaryCharacterHandle = true;
}

void ICharacter::SetPrimaryBound(float height, float radius, bool useOldRadius) // FUNCTION: SHH 0x1056f0d0 // STUB: SHH360 0x825710a0
{
	if (!m_worldCollisionRep ||
		(m_bUsingSecondaryCharacterHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCharacterHandle && !BoundInWorld(m_characterBoundHandle)))
		return;

	if (useOldRadius && m_bUsingSecondaryCharacterHandle)
	{
		radius = GetBoundRadius(m_characterBoundSecondaryHandle);
	}
	else if (useOldRadius && !m_bUsingSecondaryCharacterHandle)
	{
		radius = GetBoundRadius(m_characterBoundHandle);
	}

	ASSERTMSG((radius>0), "Character bound radius must be greater than 0");

	if (m_bUsingSecondaryCharacterHandle)
	{
		RemoveBoundFromWorld(m_characterBoundSecondaryHandle);
		DestroyBound(m_characterBoundSecondaryHandle);
	}
	else
	{
		RemoveBoundFromWorld(m_characterBoundHandle);
	}

	TVector ep1, ep2;
	if (m_characterBoundType == BOUND_TYPE_CYLINDER)
	{
		ep1.Set(0.0f, 0.0f, 0.0f);
		ep2.Set(0.0f, height, 0.0f);
		m_characterBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCylinder(true, radius, ep1, ep2, TVector::ZERO);
	}
	else
	{
		ep1.Set(0.0f, radius, 0.0f);
		ep2.Set(0.0f, height - radius, 0.0f);
		m_characterBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCapsule(true, radius, ep1, ep2, TVector::ZERO);
	}

	AddBoundToWorld(m_characterBoundSecondaryHandle);
	m_bUsingSecondaryCharacterHandle = true;
}

void ICharacter::ResetPrimaryBound() // FUNCTION: SHH 0x1056f3d0 // FUNCTION: SHH360 0x82571280
{
	// The original tests the secondary combat bound before restoring the primary bound.
	if (!m_worldCollisionRep ||
		(m_bUsingSecondaryCharacterHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCharacterHandle && !BoundInWorld(m_characterBoundHandle)))
		return;
	if (m_bUsingSecondaryCharacterHandle)
	{
		RemoveBoundFromWorld(m_characterBoundSecondaryHandle);
		DestroyBound(m_characterBoundSecondaryHandle);
		AddBoundToWorld(m_characterBoundHandle);
		m_bUsingSecondaryCharacterHandle = false;
	}
}

void ICharacter::PrimaryBound_Scale(float scaleRadius, float scaleHeight) // FUNCTION: SHH 0x1056f490 // FUNCTION: SHH360 0x82571340
{
	if (!m_worldCollisionRep || (m_bUsingSecondaryCharacterHandle && !BoundInWorld(m_combatBoundSecondaryHandle)) ||
		(!m_bUsingSecondaryCharacterHandle && !BoundInWorld(m_characterBoundHandle)))
		return;
	float radius;
	TVector ep1, ep2;
	if (m_bUsingSecondaryCharacterHandle)
	{
		radius = GetBoundRadius(m_characterBoundSecondaryHandle);
		ep1 = GetBoundEndPoint1(m_characterBoundSecondaryHandle);
		ep2 = GetBoundEndPoint2(m_characterBoundSecondaryHandle);
		RemoveBoundFromWorld(m_characterBoundSecondaryHandle);
		DestroyBound(m_characterBoundSecondaryHandle);
	}
	else
	{
		radius = GetBoundRadius(m_characterBoundHandle);
		ep1 = GetBoundEndPoint1(m_characterBoundHandle);
		ep2 = GetBoundEndPoint2(m_characterBoundHandle);
		RemoveBoundFromWorld(m_characterBoundHandle);
	}
	TVector dir = ep2 - ep1;
	float length = dir.Normalize() * scaleHeight;
	radius *= scaleRadius;
	ep2 = ep1 + dir * length;
	if (m_combatBoundType == BOUND_TYPE_CYLINDER)
		m_characterBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCylinder(true, radius, ep1, ep2, TVector::ZERO);
	else
		m_characterBoundSecondaryHandle = CreateBoundToOffsetCharacterProxyBoundCapsule(true, radius, ep1, ep2, TVector::ZERO);
	AddBoundToWorld(m_characterBoundSecondaryHandle);
	m_bUsingSecondaryCharacterHandle = true;











}





TVector ICharacter::GameAdjustQueuedMotion(const TVector& incoming, float elapsed) // FUNCTION: SHH 0x1056f810 // FUNCTION: SHH360 0x8256d070
{
	return incoming;
}

void ICharacter::ResetPhysics(const TGTickParams& params) // FUNCTION: SHH 0x1056f850 // STUB: SHH360 0x8256d090
{
	if (m_linearDamping != 0.0)
	{
		float damping = expf(-m_linearDamping * params.elapsed);
		SetVelocity(GetVelocity() * damping);
	}
	if (m_bFrictionSnap)
	{
		SetVelocity(TVector(0.0f, GetVelocity().y, 0.0f));
	}
	else
	{
		TVector newVelocity = GetVelocity();
		newVelocity.y = 0.0f;
		float speed = newVelocity.Length();
		speed -= (m_bFrictionSnap ? 0.0f : m_friction) * params.elapsed;
		if (speed <= 0.0)
		{
			speed = 0.0f;
			newVelocity = TVector(0.0f, 0.0f, 0.0f);
		}
		else
		{
			newVelocity.Normalize();
			newVelocity.x *= speed;
			newVelocity.y *= speed;
			newVelocity.z *= speed;
		}
		newVelocity.y = GetVelocity().y;
		SetVelocity(newVelocity);





		ASSERTMSG((GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (GetVelocity()).x, (GetVelocity()).y, (GetVelocity()).z, __LINE__, __FILE__));

	}
}


void ICharacter::TickPhysics(const TGTickParams& params) // FUNCTION: SHH 0x1056fca0 // STUB: SHH360 0x825716d8
{


	ASSERTMSG((GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (GetVelocity()).x, (GetVelocity()).y, (GetVelocity()).z, __LINE__, __FILE__));

	const bool bInputDebugMode = IsInputDebugMode();
	// The original snapshots both flags before resetting them.
	bool bWasOnGround = (pScriptData->flags & 0x1) != 0;
	bool bWasScriptFlag80Set = (pScriptData->flags & 0x80) != 0;

	ResetScriptFlags(pScriptData->flags);


	if (pScriptData->m_grappleManager->IsFollower())
		pScriptData->flags |= 0x100;
	else
		pScriptData->flags &= ~0x100;

	if (pScriptData->m_grappleManager->IsDriver())
		pScriptData->flags |= 0x200;
	else
		pScriptData->flags &= ~0x200;




	m_enableGravity = !bInputDebugMode && !(pScriptData->flags & 0x100);
	if (pState->IsCurCategory(_sqcat_suspended))
		m_enableGravity = false;



	if (pScriptData->physical.dQueuedMomentum.Length())
	{
		const TVector momentum = pScriptData->physical.dQueuedMomentum.Pop();
		pScriptData->physical.queuedMotion += momentum;
		ASSERT(pScriptData->physical.queuedMotion.ValidNumbers());
	}

	ASSERTMSG((GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (GetVelocity()).x, (GetVelocity()).y, (GetVelocity()).z, __LINE__, __FILE__));






	m_applyGravity = m_enableGravity && m_scaleGravity != 0.0;


	GCORE_PUSH_TIMER("Movement");
	TVector totalDelta = pScriptData->physical.queuedMotion + pScriptData->physical.queuedDeltas;
	pScriptData->physical.queuedMotion.Zero();
	pScriptData->physical.queuedDeltas.Zero();





	if (!GetVelocity().IsZero() || !totalDelta.IsZero())
	{
		pScriptData->flags &= ~0x1;
		pScriptData->flags &= ~0x400;
	}



	physics::sim::SetPostVelocityDelta(this, GameAdjustQueuedMotion(totalDelta, params.elapsed));

	if (m_pPhysicsControl)
		m_pPhysicsControl->PostAnimTranslation();





	GCORE_POP_TIMER();



	m_enableGravity = m_applyGravity;
	pScriptData->physical.onGroundLastFrame = (pScriptData->flags & 0x1) != 0;

	m_profile->Begin(PROFILER_BUMPING);
	if (Phys_GetEnvironCollisions())
		m_profile->End(PROFILER_BUMPING);



}

void ICharacter::Phys_RemoveController() // FUNCTION: SHH 0x10570540 // FUNCTION: SHH360 0x82569f30
{
	if (m_pPhysicsControl)
	{
		if (!m_AllowPhysicsControllerToDelete)
		{
			m_DeletePhysicsController = true;
			return;
		}
		m_PrevPhysicsControl = m_pPhysicsControl->GetType();
		if (m_pPhysicsControl->Removed())
		{
			TCommitCharacterPhysics* pTemp = m_pPhysicsControl;
			m_pPhysicsControl = 0;
			delete pTemp;
		}
		m_pPhysicsControl = 0;
		m_DeletePhysicsController = false;
	}
	m_physicsControlDone = false;
}

bool ICharacter::Phys_SetEnvironCollisions(bool enabled) // FUNCTION: SHH 0x10570630 // FUNCTION: SHH360 0x825715c0
{
	if (!m_worldCollisionRep)
		return false;
	SetCharacterBoundsEnabled(enabled);
	physics::TCharacterProxyProps props = m_worldCollisionRep->GetProps();
	props.m_myClass = m_characterBoundsFilter;
	m_enabledEnvironCollisions = enabled;
	m_worldCollisionRep->UpdateProps(props);
	return true;
}
bool ICharacter::Phys_GetEnvironCollisions() // FUNCTION: SHH 0x105706b0 // FUNCTION: SHH360 0x82569ff0
{
	return m_enabledEnvironCollisions;
}


bool ICharacter::Phys_SetCharacterCollisions(bool enabled) // FUNCTION: SHH 0x105706d0 // FUNCTION: SHH360 0x8256ea68
{
	if (!m_worldCollisionRep)
		return false;
	if (CharacterHasCombatBounds())
	{
		SetCombatBoundsEnabled(enabled);
	}
	else
	{
		physics::TCharacterProxyProps props = m_worldCollisionRep->GetProps();
		if (enabled)
			props.m_myClass = m_characterBoundsFilter;
		else
			props.m_myClass = PHYSICS_CLASS_RAGDOLL;
		m_worldCollisionRep->UpdateProps(props);
	}
	SetDynamicBoundsEnabled(enabled);
	m_enabledCharacterCollisions = enabled;
	return true;











}

bool ICharacter::Phys_TurnOffAllCollisions() // FUNCTION: SHH 0x10570790 // FUNCTION: SHH360 0x8256eb80
{
	if (!m_worldCollisionRep)
		return false;
	m_enabledCharacterCollisions = false;
	SetCombatBoundsEnabled(false);
	SetCharacterBoundsEnabled(false);
	physics::TCharacterProxyProps props = m_worldCollisionRep->GetProps();
	props.m_myClass = PHYSICS_CLASS_NONE;
	m_worldCollisionRep->UpdateProps(props);
	return true;








}

bool ICharacter::Phys_RestoreCollisions() // FUNCTION: SHH 0x10570810 // FUNCTION: SHH360 0x8256ec58
{
	if (!m_worldCollisionRep)
		return false;
	m_enabledCharacterCollisions = true;
	SetCombatBoundsEnabled(true);
	SetCharacterBoundsEnabled(true);
	physics::TCharacterProxyProps props = m_worldCollisionRep->GetProps();
	props.m_myClass = m_characterBoundsFilter;
	m_worldCollisionRep->UpdateProps(props);
	return true;









}

bool ICharacter::Phys_GetCharacterCollisions() // FUNCTION: SHH 0x105708a0 // FUNCTION: SHH360 0x82569ff8
{
	return m_enabledCharacterCollisions;
}

bool ICharacter::Phys_SetDeathCollision(bool enabled) // FUNCTION: SHH 0x105708c0 // FUNCTION: SHH360 0x8256ed30
{
	if (enabled)
	{
		Phys_SetCharacterCollisions(false);
		SetCombatBoundsEnabled(false);
	}
	else
	{
		Phys_SetCharacterCollisions(true);
		SetCombatBoundsEnabled(true);
	}
	return true;













}

void ICharacter::Phys_SetTranslationEnabled(bool bEnable) // FUNCTION: SHH 0x10570910 // FUNCTION: SHH360 0x8256a000
{
	if (m_worldCollisionRep)
		m_worldCollisionRep->SetTranslationEnabled(bEnable);


}

void ICharacter::SetRigidBodiesKeyframed(bool Keyframed) // FUNCTION: SHH 0x10570950 // FUNCTION: SHH360 0x8256edb8
{
	if (m_physicsRep)
	{
		const TArray<physics::TRigidBody*>& rigidBodies = m_physicsRep->GetRigidBodies();
		int numRigidBodies = rigidBodies.Length();
		for (int i = 0; i < numRigidBodies; ++i)
		{
			if (Keyframed)
				rigidBodies[i]->SetMotionType(physics::TRigidBodyProps::Keyframed);
			else
				rigidBodies[i]->SetMotionType(physics::TRigidBodyProps::Dynamic);
		}
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10573200 ??0TEventParams_Bump@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8256b618
// FUNCTION: SHH 0x10573310 ??4hkpSurfaceConstraintInfo@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82569c28
// FUNCTION: SHH 0x10573520 ??_GTBoundShapeSetupData@physics@@UAEPAXI@Z // FUNCTION: SHH360 0x82569520
// FUNCTION: SHH 0x105736d0 ??_ETBoundSphereSetupData@physics@@UAEPAXI@Z // FUNCTION: SHH360 0x8256a690
// FUNCTION: SHH 0x10573a10 ??1TBoundSphereSetupData@physics@@UAE@XZ // FUNCTION: SHH360 0x82569a28
// FUNCTION: SHH 0x10573ba0 ??_ETBoundCapsuleCylinderSetupData@physics@@UAEPAXI@Z // FUNCTION: SHH360 0x8256aaf0
// FUNCTION: SHH 0x10573be0 ??1TBoundCapsuleCylinderSetupData@physics@@UAE@XZ // FUNCTION: SHH360 0x82569a80
// FUNCTION: SHH 0x10573d90 ??_ETBoundCylinderSetupData@physics@@UAEPAXI@Z // FUNCTION: SHH360 0x8256b200
// FUNCTION: SHH 0x105743f0 ??_GTBoundCapsuleSetupData@physics@@UAEPAXI@Z // FUNCTION: SHH360 0x8256ae78
// FUNCTION: SHH 0x10575410 ??0TEntityProps@physics@@QAE@ABU01@@Z // FUNCTION: SHH360 0x8256d298
// FUNCTION: SHH 0x105754e0 ??$rtti_cast@UICollisionPrimitive@@@@YAPAUICollisionPrimitive@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x8256d2f0
// FUNCTION: SHH 0x10575550 ?At@?$TArray@UTBoundTransform@physics@@@@QAEAAUTBoundTransform@physics@@H@Z // FUNCTION: SHH360 0x8256a040

// FUNCTION: SHH360 0x82569438 expf
// FUNCTION: SHH360 0x82569488 ?getPosition@hkContactPoint@@QBAABVhkVector4@@XZ
// FUNCTION: SHH360 0x82569490 ?getNormal@hkContactPoint@@QBAABVhkVector4@@XZ
// FUNCTION: SHH360 0x82569498 ?getDistance@hkContactPoint@@QBAMXZ
// FUNCTION: SHH360 0x825694a0 ?Phys_GetStickToGround@ICharacter@@QAA_NXZ
// FUNCTION: SHH360 0x825694a8 ??1TBoundShapeSetupData@physics@@UAA@XZ
// FUNCTION: SHH360 0x82569500 ?GetRTTIName@TBoundShapeSetupData@physics@@SAPBDXZ
// FUNCTION: SHH360 0x82569880 ?BoundInPhantom@TBoundTransform@physics@@QBA_NXZ
// FUNCTION: SHH360 0x82569ae8 ?GetProps@TCharacterProxy@physics@@QBAABUTCharacterProxyProps@2@XZ
// FUNCTION: SHH360 0x82569af0 ?AddBoundShape@TCharacterProxy@physics@@QAAHPAUTBoundShapeSetupData@2@@Z
// FUNCTION: SHH360 0x82569af8 ?ChangeFilterInfo@TCharacterProxy@physics@@QAAXHW4PHYSICS_CLASS@@@Z
// FUNCTION: SHH360 0x82569b00 ?ChangeGroupFilterInfo@TCharacterProxy@physics@@QAAXIW4PHYSICS_CLASS@@@Z
// FUNCTION: SHH360 0x82569b08 ?BoundShapeExists@TCharacterProxy@physics@@QAA_NH@Z
// FUNCTION: SHH360 0x82569b10 ?GroupIDExists@TCharacterProxy@physics@@QAA_NI@Z
// FUNCTION: SHH360 0x82569b18 ?OffsetProxy@TCharacterProxy@physics@@QAAXABUTVector@@M@Z
// FUNCTION: SHH360 0x82569b40 ?SetTranslationEnabled@TCharacterProxy@physics@@QAAX_N@Z
// FUNCTION: SHH360 0x82569b48 ?IsSupported@TCharacterProxy@physics@@QAA_NXZ
// FUNCTION: SHH360 0x8256a018 ??A?$hkArray@UhkpRootCdPoint@@@@QBAABUhkpRootCdPoint@@H@Z
// FUNCTION: SHH360 0x8256a030 ?getSize@?$hkArray@UhkpRootCdPoint@@@@QBAHXZ
// FUNCTION: SHH360 0x8256a038 ?Length@?$TArray@UTBoundTransform@physics@@@@QBAHXZ
// FUNCTION: SHH360 0x8256a0d0 ??0TCharacterProxyProps@physics@@QAA@W4PHYSICS_CLASS@@@Z
// FUNCTION: SHH360 0x8256a110 ?IsPartner@TGrappleManager@@QBA_NH@Z
// FUNCTION: SHH360 0x8256a150 ?GetRTTI@TBoundShapeSetupData@physics@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8256a290 ??0TBoundShapeSetupData@physics@@QAA@IABUTMatrix4@@_NUTIDString@@PAUIObject@@W4PHYSICS_CLASS@@1@Z
// FUNCTION: SHH360 0x8256a450 ?NumberOfBoundShapes@TBoundShapeManager@physics@@QBAHXZ
// FUNCTION: SHH360 0x8256a458 ??0TBoundSphereSetupData@physics@@QAA@IABUTMatrix4@@M_NUTIDString@@PAUIObject@@W4PHYSICS_CLASS@@1@Z
// FUNCTION: SHH360 0x8256a4d8 ?GetRTTIName@TBoundSphereSetupData@physics@@SAPBDXZ
// FUNCTION: SHH360 0x8256a4f8 ?GetRTTI@TBoundSphereSetupData@physics@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8256a630 ??0TBoundSphereSetupData@physics@@QAA@IMABUTMatrix4@@PAUIObject@@W4PHYSICS_CLASS@@_N@Z
// FUNCTION: SHH360 0x8256a818 ?GetRTTIName@TBoundCapsuleCylinderSetupData@physics@@SAPBDXZ
// FUNCTION: SHH360 0x8256a838 ?GetRTTI@TBoundCapsuleCylinderSetupData@physics@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8256abf8 ?GetRTTIName@TBoundCapsuleSetupData@physics@@SAPBDXZ
// FUNCTION: SHH360 0x8256ac18 ??1TBoundCapsuleSetupData@physics@@UAA@XZ
// FUNCTION: SHH360 0x8256ac80 ?GetRTTI@TBoundCapsuleSetupData@physics@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8256ae00 ??0TBoundCapsuleSetupData@physics@@QAA@_NUTIDString@@IMABUTMatrix4@@ABUTVector@@3PAUIObject@@W4PHYSICS_CLASS@@0@Z
// FUNCTION: SHH360 0x8256af80 ?GetRTTIName@TBoundCylinderSetupData@physics@@SAPBDXZ
// FUNCTION: SHH360 0x8256afa0 ??1TBoundCylinderSetupData@physics@@UAA@XZ
// FUNCTION: SHH360 0x8256b008 ?GetRTTI@TBoundCylinderSetupData@physics@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8256b188 ??0TBoundCylinderSetupData@physics@@QAA@_NUTIDString@@IMABUTMatrix4@@ABUTVector@@3PAUIObject@@W4PHYSICS_CLASS@@0@Z
// FUNCTION: SHH360 0x8256b288 ?NumberOfBoundShapes@TCharacterProxy@physics@@QAAHXZ
// FUNCTION: SHH360 0x8256d2e8 ??A?$TArray@UTBoundTransform@physics@@@@QAAAAUTBoundTransform@physics@@H@Z
// FUNCTION: SHH360 0x8256d780 ?RemoveBoundShape@TCharacterProxy@physics@@QAAXH@Z
// FUNCTION: SHH360 0x8256d788 ?SetBoundUpdating@TCharacterProxy@physics@@QAAXH_N@Z
// FUNCTION: SHH360 0x8256d790 ?BoundShapeInPhantom@TCharacterProxy@physics@@QAA_NH@Z
// FUNCTION: SHH360 0x8256d798 ?GetBoundType@TCharacterProxy@physics@@QAA?AW4EBoundType@@H@Z
// FUNCTION: SHH360 0x8256d7a0 ?BoundUpdating@TCharacterProxy@physics@@QAA_NH@Z
// FUNCTION: SHH360 0x8256d7a8 ?UpdateBoundOffset@TCharacterProxy@physics@@QAAXHABUTMatrix4@@@Z
// FUNCTION: SHH360 0x8256ea18 ??0TCharacterProxyProps@physics@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82571678 ?Pop@?$TArray@UTVector@@@@QAA?AUTVector@@XZ
