#include "ICharacterCapsules.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdMemory.h"
#include "StdTime.h"
#include "../../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "../GCoreTimers.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "ICharacter.h"
#include "GameCharState.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../../GHavokPhysics/HavokCollisionTests.h"
#include "PC/StdMathMatrix_pc.hpp"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "ILevelProperties.h"
// cwd-x360: SrcCore\GCore
// include-x360: ..\GHavokPhysics
#ifdef _XBOX
#include "HavokPhysicsManager.h"
#else
#include "SrcCore\GHavokPhysics\HavokPhysicsManager.h"
#endif
#include "../../GHavokPhysics/HavokWorld.h"
#include "../../GHavokPhysics/HavokShapes.h"
#include "../../GHavokPhysics/HavokRigidBodyApi.h"
// include: c:\slayer\PC
#include "GCoreMatrix.h"
#include "CharScriptImplement.h"
#include "TargetFinder.h"
#include "AttackTable.h"
#include "GAttackCollision.h"


















TRegisterCapsule::TRegisterCapsule() // FUNCTION: SHH 0x1055eca0 // FUNCTION: SHH360 0x82563610
	: index(-1), valid(false), boneIndex(-1), enabledOffensive(false), enabledDefensive(false), pCreatedFrom(0), m_scriptDef(0)
{
}

INSTANCE_IMPLEMENT(ICharacterCapsules, IObject) // FUNCTION: SHH 0x1055ecf0 // FUNCTION: SHH 0x1055ed00 // FUNCTION: SHH 0x1055ed10 // FUNCTION: SHH 0x1055ed20 // FUNCTION: SHH 0x1055ed30 // FUNCTION: SHH360 0x82563640 // FUNCTION: SHH360 0x82563650 // FUNCTION: SHH360 0x82563660 // FUNCTION: SHH360 0x82563668 // FUNCTION: SHH360 0x82563678
ICharacterCapsules::ICharacterCapsules() : m_offensiveEnabled(0), m_defensiveEnabled(0), m_homingEnabled(0) // FUNCTION: SHH 0x1055ed70 // FUNCTION: SHH360 0x82566298
{
	managerFlags |= MANAGERFLAG_UNK8 | MANAGERFLAG_UNK40;
	m_canDeleteIfStatic = true;
	managerSortOrder = 2;
	m_timerGroup = 2;
	m_enableGravity = false;
	Sleep_Allow(false);
}

ICharacterCapsules::~ICharacterCapsules() // FUNCTION: SHH 0x1055ee90 // FUNCTION: SHH360 0x82566538
{







}



bool ICharacterCapsules::Init() // FUNCTION: SHH 0x1055ef70 // FUNCTION: SHH360 0x825684a0
{
	if (!IObject::Init())
		return false;


	if (m_defensiveCapsules.Length() && Mem_DataIsInGlobalHeap(this))
		return true;

	if (ILevelProperties::GetGlobalInstance() && ILevelProperties::GetGlobalInstance()->m_noActionLevel)
		return false;

	const TArray<const TMeshCapsuleInfo::TCapsule*>& meshCapsules = m_pOwner->m_pMesh->GetMeshCapsules();
	TArray<const TMeshCapsuleInfo::TCapsule*> loadedCapsules;
	loadedCapsules.Clear();
	loadedCapsules.Reserve(meshCapsules.Length());
	const TArray<scripting::TCollisionDef>& collisionList = m_pOwner->m_script->GetCapsuleCollisionList();
	for (int i = 0; i < collisionList.Length(); i++)
	{
		for (int j = 0; j < meshCapsules.Length(); j++)
		{
			if (meshCapsules[j]->m_name == collisionList[i].m_name)
			{
				loadedCapsules.Add(meshCapsules.At(j));
				break;
			}
		}
	}



	int count = loadedCapsules.Length();
	if (count)
	{
		float scale = m_pOwner->Render_GetScale();




		Mem_PushCategory("Character capsules", MEMORYGROUP_PROGRAMMING);
		m_dList.SetLength(count, TRegisterCapsule());
		m_offensiveCapsuleDefs.SetLength(count, TCapsuleDef());
		m_defensiveCapsuleDefs.SetLength(count, TCapsuleDef());
		Mem_PopCategory("Character capsules");

		for (int i = 0; i < count; i++)
		{
			const TMeshCapsuleInfo::TCapsule* capsule = loadedCapsules.At(i);

			TRegisterCapsule& capReg = m_dList[i];
			TCapsuleDef& offensiveDef = m_offensiveCapsuleDefs[i];
			TCapsuleDef& defensiveDef = m_defensiveCapsuleDefs[i];

			capReg.pCreatedFrom = capsule;
			capReg.radiusScale = 1.0f;
			capReg.lengthScale = 1.0f;
			capReg.boneIndex = -1;
			capReg.m_bhomingTarget = false;
			capReg.m_scriptDef = m_pOwner->m_script->FindCollisionDef(capsule->m_name);
			capReg.m_stickyDef = m_pOwner->m_script->FindStickyCapDef(capsule->m_name);
			offensiveDef.m_endPoint1 = capsule->m_endPoint1;
			offensiveDef.m_endPoint2 = capsule->m_endPoint2;
			defensiveDef.m_endPoint1 = capsule->m_endPoint1;
			defensiveDef.m_endPoint2 = capsule->m_endPoint2;


			ASSERTMSG(capReg.m_scriptDef, "Unknown capsule loading error! Tell Dave.");

			capReg.enabledOffensive = false;
			capReg.enabledDefensive = false;
			capReg.index = i;

			capReg.boneIndex = TAnimationAPI::Skel_GetBoneIndex(m_pOwner->m_pMesh->GetSkelInst(), capsule->m_boneName);
			capReg.valid = capReg.boneIndex != -1;

			offensiveDef.m_radius = defensiveDef.m_radius = capsule->m_radius * scale;
			offensiveDef.m_enabled = false;
			defensiveDef.m_enabled = false;
		}
	}
	else
	{
		Warning(WARNING_Scripting, TErrorString("Character '%s' has not loaded any capsules.", m_pOwner->GetScriptName()));
	}


	physics::TObjectParams params;
	params.m_updateOwnerPosition = false;
	physics::InitPhysics(this, params);

	physics::TRigidBodyProps capsuleProps;
	capsuleProps.m_motionType = physics::TRigidBodyProps::Keyframed;
	capsuleProps.m_data.m_options = physics::TRigidBodyData::CalculateMass;

	m_offensiveCapsules.Reserve(m_offensiveCapsuleDefs.Length());
	for (int i = 0; i < m_offensiveCapsuleDefs.Length(); i++)
	{
		const TCapsuleDef& def = m_offensiveCapsuleDefs[i];
		TOffensiveCapsuleState capState;


		capState.m_radius = def.m_radius;
		capState.m_length = (def.m_endPoint1 - def.m_endPoint2).Length() + def.m_radius * 2.0f;
		m_offensiveCapsules.Add(capState);
	}

	capsuleProps.m_myClass = PHYSICS_CLASS_DEFENSIVECAPSULE; // The group filter replaces this initial class value.
	const int systemGroup = physics::TPhysicsManager::Instance()->GetWorld()->GetWorldCollisionFilter()->getNewSystemGroup();
	capsuleProps.m_myClass = static_cast<PHYSICS_CLASS>(hkpGroupFilter::calcFilterInfo(PHYSICS_CLASS_DEFENSIVECAPSULE, systemGroup));
	capsuleProps.m_debugColor.r = 1.0f;
	capsuleProps.m_debugColor.g = 1.0f;
	capsuleProps.m_debugColor.b = 2.0f;
	capsuleProps.m_debugColor.a = 0.5f;

	m_defensiveCapsules.Reserve(m_defensiveCapsuleDefs.Length());
	for (int i = 0; i < m_defensiveCapsuleDefs.Length(); i++)
	{
		const TCapsuleDef& def = m_defensiveCapsuleDefs[i];
		const TRegisterCapsule& capReg = m_dList[i];
		if (capReg.valid)
		{
			physics::TCapsuleProps cap(def.m_endPoint1, def.m_endPoint2, def.m_radius);
			capsuleProps.m_userData = &m_dList[i];
			physics::TRigidBody* rep = physics::collision::CreateRigidBody(this, capsuleProps, physics::CreateShape(cap));
			m_defensiveCapsules.Add(rep);
		}
		else
		{
			m_defensiveCapsules.Add(0);
		}
	}


	for (int i = 0; i < m_dList.Length(); i++)
	{
		const TRegisterCapsule& capReg = m_dList[i];
		TCapsuleDef& defensiveDef = m_defensiveCapsuleDefs[i];
		TCapsuleDef& offensiveDef = m_offensiveCapsuleDefs[i];
		// Retail retrieves the offensive state before placing the defensive body.
		const TOffensiveCapsuleState& capState = m_offensiveCapsules[i];
		physics::TRigidBody* rep = m_defensiveCapsules.At(i);
		if (rep)
		{
			GCORE_UNINITIALIZED_MATRIX(transform);
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pOwner->m_pMesh->GetSkelInst(), capReg.boneIndex, transform);
			defensiveDef.m_transform = transform;
			offensiveDef.m_transform = transform;
			rep->SetWorldTarget(transform);
		}
	}

	Cap_DefenseStatusAll(true);

	return true;
}




void ICharacterCapsules::Ghost() // FUNCTION: SHH 0x1055ff80 // FUNCTION: SHH360 0x82564948
{
	Parent::Ghost();

	for (int i = 0, iEnd = m_defensiveCapsules.Length(); i < iEnd; i++)
	{
		physics::TRigidBody* body = m_defensiveCapsules.At(i);
		if (body)
			body->Disable();
	}
}


void ICharacterCapsules::UnGhost() // FUNCTION: SHH 0x1055fff0 // FUNCTION: SHH360 0x82569280
{
	Parent::UnGhost();



	TGTickParams params;
	params.elapsed = TTickTime::m_tickTime;
	UpdateCapsules(params, false);

	for (int i = 0, iEnd = m_defensiveCapsules.Length(); i < iEnd; i++)
	{
		physics::TRigidBody* body = m_defensiveCapsules.At(i);
		if (body)
			body->Enable();
	}
}


void ICharacterCapsules::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10560090 // FUNCTION: SHH360 0x82569370
{
	if (m_pOwner->IsHordeManaged()) return;
	if (m_pOwner->m_sleepData.Asleep()) return;
	if (m_pOwner->m_bTickDisabledViaCinematics) return;
	GCORE_PUSH_TIMER("ICharacterCapsules");
	UpdateCapsules(params, true);

	TMatrix4 world;
	m_pOwner->Mtx_GetCapsuleMatrix(world);
	Mtx_SetWorld(world, false);

	TDebugDrawOptions drawOptions;

	Render_Debug(drawOptions);
	GCORE_POP_TIMER();
}




void ICharacterCapsules::UpdateCapsules(const TGTickParams& params, bool bUpdateOffensive) // FUNCTION: SHH 0x10560190 // FUNCTION: SHH360 0x82568138
{
	if (m_pOwner->Disabled())
		return;

	GCORE_UNINITIALIZED_MATRIX(world);
	m_pOwner->Mtx_GetCapsuleMatrix(world);
	GCORE_UNINITIALIZED_MATRIX(ownerInverse);
	Matrix4Inverse(&ownerInverse, &world);

	float scale = m_pOwner->Render_GetScale();

	int boneCount = TAnimationAPI::Skel_GetBoneCount(m_pOwner->m_pMesh->GetSkelInst());

	for (int i = 0; i < m_dList.Length(); i++)
	{
		TRegisterCapsule& capsule = m_dList.At(i);
		TCapsuleDef& defensiveDef = m_defensiveCapsuleDefs.At(i);
		TOffensiveCapsuleState& offensive = m_offensiveCapsules.At(i);

		TCapsuleDef& offensiveDef = m_offensiveCapsuleDefs.At(i);
		physics::TRigidBody* body = m_defensiveCapsules.At(i);
		if (body)
		{
			GCORE_UNINITIALIZED_MATRIX(transform);
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pOwner->m_pMesh->GetSkelInst(), capsule.boneIndex, transform);
			defensiveDef.m_transform = transform;
			offensiveDef.m_transform = transform;
			body->SetWorldTarget(transform);

			offensive.m_lastPosition = offensive.m_position;
			offensive.m_position = transform.rl;
			offensive.m_dirty = true;

			if (offensive.m_enabled)
				offensive.m_radius = MathMax(defensiveDef.m_radius * capsule.radiusScale, offensive.m_length * capsule.lengthScale * 0.5f);
		}
	}

	if (bUpdateOffensive)
		UpdateOffensive(params);
}
void ICharacterCapsules::UpdateOffensive(const TGTickParams& params) // FUNCTION: SHH 0x105604c0 // STUB: SHH360 0x825672c0
{
	for (int i = 0; i < m_offensiveCapsules.Length(); i++)
	{
		TOffensiveCapsuleState& state = m_offensiveCapsules.At(i);
		TCapsuleDef& def = m_offensiveCapsuleDefs.At(i);

		if (state.m_enabled && state.m_dirty)
		{
			state.m_dirty = false;

			physics::tests::TWorldTraceOutput output;
			static TArray<IObject*> ignoreList;
			ignoreList.Clear();
			ignoreList.Add(this);

			TVector vEp1 = *def.m_transform.Get_Matrix3() * def.m_endPoint1;
			TVector vEp2 = *def.m_transform.Get_Matrix3() * def.m_endPoint2;

			int hits = 0;
			unsigned int testAgainstClass = (1 << PHYSICS_CLASS_SCENE) | (1 << PHYSICS_CLASS_KEYFRAMED) | (1 << PHYSICS_CLASS_DYNAMIC) | (1 << PHYSICS_CLASS_DEFENSIVECAPSULE) | (1 << PHYSICS_CLASS_ALL_CHARACTERS_SOLID) | (1 << PHYSICS_CLASS_ALL_CHARACTERS_INVISIBLE);
			while (hits < 3)
			{
				if (physics::tests::CapsuleTrace(output, state.m_lastPosition, state.m_position, vEp1, vEp2, state.m_radius, testAgainstClass, &ignoreList))
				{
					TEventParams_Bump params;
					params.m_contactPoint = output.m_details.contactPoint;
					params.m_normal = output.m_details.normal;
					params.m_incomingVelocity = TVector(0.0f, 0.0f, 0.0f);
					params.m_rep = 0;
					params.m_otherRep = output.m_rep;
					params.m_time = output.m_details.t;
					params.m_pTouched = output.m_hitObject;
					params.m_surfaceMaterialId = output.m_details.m_surfaceMaterialId;
					TRegisterCapsule& capsule = m_dList.At(i);
					Event_HitDefensiveCapsule(&capsule, params);
					if (output.m_hitObject)
						ignoreList.Add(output.m_hitObject);
					else
						testAgainstClass &= ~(1 << PHYSICS_CLASS_SCENE);
					hits++;
				}
				else
				{
					break;
				}
			}
		}
	}
}







void ICharacterCapsules::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x105608f0 // FUNCTION: SHH360 0x82564a10
{
	TMatrix4 mWorld(true);
	if (IStandard->base.pIF->pDynamicParams->drawPhysics)
	{
		for (int i = 0; i < m_offensiveCapsules.Length(); i++)
		{
			TOffensiveCapsuleState& state = m_offensiveCapsules[i];
			if (state.m_enabled)
			{
				physics::TRigidBody*& body = m_defensiveCapsules[i];
				if (!body)
					continue;

				TCapsuleDef& def = m_offensiveCapsuleDefs[i];
				TVector vEp1World = def.m_transform * def.m_endPoint1;
				TVector vEp2World = def.m_transform * def.m_endPoint2;

				TMatrix4 mCapsuleWorld;
				mCapsuleWorld.ry = (vEp2World - vEp1World).Normal();
				mCapsuleWorld.rx = mCapsuleWorld.ry % TVector::UNITZ;
				mCapsuleWorld.rz = mCapsuleWorld.rx % mCapsuleWorld.ry;

				mCapsuleWorld.rl = state.m_lastPosition;
				TRnd3DPrim::Cylinder(mCapsuleWorld, state.m_radius, state.m_length, TRGBA(0.1f, 1.0f, 1.0f, 0.0f), 8, 8, false, true, -1);

				mCapsuleWorld.rl = state.m_position;
				TRnd3DPrim::Cylinder(mCapsuleWorld, state.m_radius, state.m_length, TRGBA(0.5f, 1.0f, 0.0f, 0.0f), 8, 8, false, true, -1);

				TRnd3DPrim::Sphere(vEp1World, state.m_radius, TRGBA(0.2f, 1.0f, 1.0f, 0.0f), 8, 8, false, true, -1);
				TRnd3DPrim::Sphere(vEp2World, state.m_radius, TRGBA(0.5f, 1.0f, 0.0f, 0.0f), 8, 8, false, true, -1);
			}
		}
	}
}






void ICharacterCapsules::Event_HitDefensiveCapsule(TRegisterCapsule* attacker, const TEventParams_Bump& params) // FUNCTION: SHH 0x10560d80 // FUNCTION: SHH360 0x82567790
{
	ICharacterCapsules* other = rtti_cast<ICharacterCapsules>(params.m_pTouched);

	TGTargetProspect aProspect;
	aProspect.type = GTARGETTYPE_NONE;


	if (params.m_pTouched)
	{
		TGTargeterTransform aTransform;

		aTransform.invRotation = TMatrix3::IDENTITY;
		aTransform.pos = TVector::ZERO;

		params.m_pTouched->GetAsTarget(aProspect, m_pOwner, aTransform);
	}

	if (aProspect.type == GTARGETTYPE_BREAKABLE)
	{
		if (m_pOwner->pScriptData->pState->SeqCollision_CanHit(params.m_pTouched))
		{
			TAttackInfo attackInfo;
			bool bExitEarly = false;
			scripting::TScrSequenceInstanceData* pSequenceData = m_pOwner->m_script->GetSequenceData(m_pOwner->m_script->GetPrimarySequence()->GetSeqIndex());



			if (pSequenceData->attackTableEntry == -1 && pSequenceData->tableIndex == 0)
			{



				bExitEarly = true;
			}
			int nAttackIndex = pSequenceData->attackTableEntry;
			const scripting::TScriptCharacter* pScrAttacker = m_pOwner->m_script;



			if (!pScrAttacker->m_attackTable[pSequenceData->tableIndex]->Get(attackInfo, nAttackIndex))
			{



				bExitEarly = true;
			}
			// The breakable branch computes bExitEarly and never reads it (R36).
			m_pOwner->pScriptData->pState->SeqCollision_MarkForDisable(params.m_pTouched);
			TGDamage damage;
			damage.damage = attackInfo.damage;
			damage.pObject = params.m_pTouched;
			damage.pObjectAttacker = m_pOwner;
			damage.vImpactPoint = params.m_contactPoint;
			damage.vImpactVelocity = params.m_incomingVelocity;
			TGO::Object_Damage(params.m_pTouched, damage);
		}
		return;
	}

	if (!other)
		return;

	int defSubIndex = -1;
	for (int i = 0; i < other->m_defensiveCapsules.Length(); i++)
		if (other->m_defensiveCapsules[i] == params.m_otherRep)
			defSubIndex = i;

	if (defSubIndex != -1)
	{
		if (m_pOwner->pScriptData->pState->SeqCollision_CanHit(other->m_pOwner))
		{
			TAttackInfo attackInfo;
			bool bExitEarly = false;
			scripting::TScrSequenceInstanceData* pSequenceData = m_pOwner->m_script->GetSequenceData(m_pOwner->m_script->GetPrimarySequence()->GetSeqIndex());



			if (pSequenceData->attackTableEntry == -1 && pSequenceData->tableIndex == 0)
			{


				bExitEarly = true;
			}
			int nAttackIndex = pSequenceData->attackTableEntry;
			const scripting::TScriptCharacter* pScrAttacker = m_pOwner->m_script;



			if (!pScrAttacker->m_attackTable[pSequenceData->tableIndex]->Get(attackInfo, nAttackIndex))
			{


				bExitEarly = true;
			}

			m_pOwner->pScriptData->pState->SeqCollision_MarkForDisable(other->m_pOwner);
			if (bExitEarly)
			{
				m_pOwner->pScriptData->pState->SeqCollision_ClearDisable();
				return;
			}

			ICharacter* defender = other->m_pOwner;
			TRegisterCapsule* defenderCapsule = &other->m_dList.At(defSubIndex);



			// pCap is never read (R36).
			const TMeshCapsuleInfo::TCapsule* pCap = defenderCapsule->pCreatedFrom;

			if (!(attackInfo.flags & 1) || m_pOwner->pScriptData->m_pTargetFinder->GetTarget() == defender->GetID())
			{
				scripting::TSequence* attackSequenceToReactFrom = m_pOwner->pState->GetCurrentSequence();
				TAttackCollision data;
				data.m_pAttacker = m_pOwner;
				data.m_pDefender = defender;
				data.m_attackerLabel = m_pOwner->pState->m_label;
				data.m_pAttackSequence = attackSequenceToReactFrom;
				data.m_pUseWeaponTable = NULL;
				data.m_pUseGrappleTable = m_pOwner->pScriptData->interact.pGrappleTable;


				data.m_attackerWorldPoint = params.m_contactPoint;

				TVector attackLineZ = defender->Mtx_GetPosition() - m_pOwner->Mtx_GetPosition();
				attackLineZ.y = 0.0f;
				attackLineZ.Normalize();
				m_pOwner->pScriptData->pState->GetForcedVelocityDir(data.m_attackerWorldVelocity, attackLineZ, attackLineZ);
				data.m_boneData.m_pAttackerCapsule = attacker; data.m_boneData.m_pDefenderCapsule = defenderCapsule;

				m_pOwner->Event_PreHitReactingCharacter(params, data, defender);

				defender->pScriptData->Activate();
				defender->Reaction_Call(&params, data, NULL);
				m_pOwner->pScriptData->Activate();

				m_pOwner->Event_HitReactingCharacter(params, data, defender);
			}
		}
	}
}

void ICharacterCapsules::Cap_DefenseStatus(int index, bool enabled) // FUNCTION: SHH 0x105616e0 // FUNCTION: SHH360 0x82564dd0
{
	Mem_PushCategory("ICharacterCapsules::Cap_DefenseStatus", MEMORYGROUP_PROGRAMMING);

	TCapsuleDef& def = m_defensiveCapsuleDefs.At(index);

	if (def.m_enabled != enabled)
		m_defensiveEnabled += enabled ? 1 : -1;
	def.m_enabled = enabled;


	physics::TRigidBody* body = m_defensiveCapsules.At(index);
	if (body)
	{
		body->SetWorldTransform(def.m_transform);
		if (enabled)
			body->Enable();
		else
			body->Disable();
	}

	Mem_PopCategory("ICharacterCapsules::Cap_DefenseStatus");
}

void ICharacterCapsules::Cap_OffenseStatus(int index, bool enabled) // FUNCTION: SHH 0x105617b0 // FUNCTION: SHH360 0x82564e98
{
	if (m_offensiveCapsuleDefs[index].m_enabled != enabled)
		m_offensiveEnabled += enabled ? 1 : -1;
	m_offensiveCapsuleDefs.At(index).m_enabled = enabled;
	m_offensiveCapsules.At(index).m_enabled = enabled;
}

void ICharacterCapsules::Cap_DefenseStatusAll(bool enabled) // FUNCTION: SHH 0x10561840 // FUNCTION: SHH360 0x82564f18
{
	for (int i = 0; i < m_defensiveCapsules.Length(); i++)
		Cap_DefenseStatus(i, enabled);
}

void ICharacterCapsules::Cap_OffenseStatusAll(bool enabled) // FUNCTION: SHH 0x10561890 // FUNCTION: SHH360 0x82564f68
{
	for (int i = 0; i < m_offensiveCapsules.Length(); i++)
		Cap_OffenseStatus(i, enabled);
}

void ICharacterCapsules::Cap_SetPermanent(TRegisterCapsule* capsule, bool enabled) // FUNCTION: SHH 0x105618e0 // FUNCTION: SHH360 0x825636b0
{

}

void ICharacterCapsules::Cap_EnablePermanent(TRegisterCapsule* capsule) // FUNCTION: SHH 0x105618f0 // FUNCTION: SHH360 0x825636b8
{

}

void ICharacterCapsules::Cap_DisablePermanent(TRegisterCapsule* capsule) // FUNCTION: SHH 0x10561900 // FUNCTION: SHH360 0x825636c0
{

}

TRegisterCapsule* ICharacterCapsules::GetRegisterCapsule(const physics::TCollisionRep* rep) // FUNCTION: SHH 0x10561910 // Open. Confirm the property reference and cast with match.exe. // FUNCTION: SHH360 0x825650f8
{
	const physics::TRigidBody* body = rtti_cast<const physics::TRigidBody>(rep);
	if (body)
	{
		const physics::TRigidBodyProps& props = body->GetProps();
		return static_cast<TRegisterCapsule*>(props.m_userData);
	}
	return 0;
}
void ICharacterCapsules::Cap_HomingState(int index, bool enabled) // FUNCTION: SHH 0x10561950 // FUNCTION: SHH360 0x82567ca0
{
	if (m_dList[index].m_bhomingTarget != enabled)
	{
		m_homingEnabled += enabled ? 1 : -1;
		m_dList.At(index).m_bhomingTarget = enabled;

		int found = -1;
		for (int i = 0; i < m_homingCapsules.Length(); i++)
		{
			if (m_homingCapsules[i] == &m_dList[index])
			{
				found = index;
				break;
			}
		}

		if (found != -1)
		{
			if (enabled)
				m_homingCapsules.Add(&m_dList.At(found));
			else
				m_homingCapsules.Remove(found);
		}
	}
}

int ICharacterCapsules::GetHomingCapsule(const TVector& v, const TAITrans& trans) const // FUNCTION: SHH 0x10561a80 // FUNCTION: SHH360 0x825665a8
{
	if (m_homingCapsules.Length() == 0)
		return -1;
	if (m_homingCapsules.Length() == 1)
		return m_homingCapsules[0]->index;

	float bestDistanceSquared = 1.0e38f;
	int bestIndex = -1;
	float minRangeSquared = trans.minRange * trans.minRange;
	float maxRangeSquared = trans.maxRange * trans.maxRange;

	for (int i = 0; i < m_homingCapsules.Length(); ++i)
	{
		const TRegisterCapsule* capsule = m_homingCapsules[i];
		TVector delta = GetCapsuleCenter(i) - v;
		float distanceSquared = delta.LengthSquared();
		float height = Mtx_GetWorld().rl.y - v.y;
		delta.y = 0.0f;
		float horizontalDistanceSquared = delta.LengthSquared();
		if (distanceSquared < bestDistanceSquared && horizontalDistanceSquared > minRangeSquared && horizontalDistanceSquared < maxRangeSquared
			&& height > trans.minVertRange && height < trans.maxVertRange)
		{
			bestIndex = i; // The multi-capsule search returns the list position.
			bestDistanceSquared = distanceSquared;
		}
	}
	return bestIndex;
}
int ICharacterCapsules::GetCapsuleIndex(const physics::TCollisionRep* rep) // FUNCTION: SHH 0x10561c70 // FUNCTION: SHH360 0x825636c8
{
	void* userData = rep->GetUserData();


	if (userData)
	{
		TRegisterCapsule* reg = (TRegisterCapsule*)userData;
		return reg->index;
	}
	return -1;
}

int ICharacterCapsules::GetCapsuleIndex(short BoneIndex) // FUNCTION: SHH 0x10561cb0 // FUNCTION: SHH360 0x82565178
{
	for (unsigned int i = 0, iEnd = m_dList.Length(); i < iEnd; i++)
	{
		if (m_dList[i].boneIndex == BoneIndex)
			return i;
	}
	return -1;
}

physics::TRigidBody* ICharacterCapsules::GetCapsuleRigidBody(int capsuleIndex) // FUNCTION: SHH 0x10561d20 // FUNCTION: SHH360 0x82565248
{
	if (capsuleIndex > -1 && capsuleIndex < m_defensiveCapsules.Length())
		return m_defensiveCapsules.At(capsuleIndex);
	return 0;
}

TVector ICharacterCapsules::GetCapsuleCenter(int index) const // FUNCTION: SHH 0x10561d70 // FUNCTION: SHH360 0x82565298
{
	const TCapsuleDef& cap = m_defensiveCapsuleDefs.At(index);

	TVector ep1 = cap.m_transform * cap.m_endPoint1;
	TVector ep2 = cap.m_transform * cap.m_endPoint2;
	return (ep1 + ep2) * 0.5f;
}


// Template instances and compiler-generated functions in this object:
// FUNCTION: SHH 0x10562bc0 ??_EICharacterCapsules@@UAEPAXI@Z // FUNCTION: SHH360 0x82566cb8
// FUNCTION: SHH 0x10562cf0 ??0?$TArray@UTRegisterCapsule@@@@QAE@XZ // FUNCTION: SHH360 0x82563890
// FUNCTION: SHH 0x10562d70 ??1?$TArray@UTRegisterCapsule@@@@UAE@XZ // FUNCTION: SHH360 0x825653b8
// FUNCTION: SHH 0x10562e80 ?OnHeapSwitch@?$TArray@UTRegisterCapsule@@@@UAEXXZ // FUNCTION: SHH360 0x825638e8
// FUNCTION: SHH 0x10562ec0 ?OnHeapReset@?$TArray@UTRegisterCapsule@@@@UAEXXZ // FUNCTION: SHH360 0x82565430
// FUNCTION: SHH 0x10562fa0 ?SetLength@?$TArray@UTRegisterCapsule@@@@QAEXHABUTRegisterCapsule@@@Z // FUNCTION: SHH360 0x82567e68
// FUNCTION: SHH 0x105630b0 ??0?$TArray@UTCapsuleDef@@@@QAE@XZ // FUNCTION: SHH360 0x82563908
// FUNCTION: SHH 0x10563130 ??1?$TArray@UTCapsuleDef@@@@UAE@XZ // FUNCTION: SHH360 0x82565498
// FUNCTION: SHH 0x10563240 ?OnHeapSwitch@?$TArray@UTCapsuleDef@@@@UAEXXZ // FUNCTION: SHH360 0x82563960
// FUNCTION: SHH 0x10563280 ?OnHeapReset@?$TArray@UTCapsuleDef@@@@UAEXXZ // FUNCTION: SHH360 0x82565510
// FUNCTION: SHH 0x10563360 ?SetLength@?$TArray@UTCapsuleDef@@@@QAEXHABUTCapsuleDef@@@Z // FUNCTION: SHH360 0x825683e0
// FUNCTION: SHH 0x105634f0 ??0?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAE@XZ // FUNCTION: SHH360 0x82563988
// FUNCTION: SHH 0x10563570 ??1?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@UAE@XZ // FUNCTION: SHH360 0x82565578
// FUNCTION: SHH 0x10563680 ?OnHeapSwitch@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@UAEXXZ // FUNCTION: SHH360 0x825639e0
// FUNCTION: SHH 0x105636c0 ?OnHeapReset@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@UAEXXZ // FUNCTION: SHH360 0x825655f0
// FUNCTION: SHH 0x105637a0 ?Add@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAEHABUTOffensiveCapsuleState@ICharacterCapsules@@@Z // FUNCTION: SHH360 0x82567f40
// FUNCTION: SHH 0x10563990 ??0?$TArray@PAUTRigidBody@physics@@@@QAE@XZ // FUNCTION: SHH360 0x82563a08
// FUNCTION: SHH 0x10563a10 ??0?$TArray@PAUTRegisterCapsule@@@@QAE@XZ // FUNCTION: SHH360 0x82563a60
// FUNCTION: SHH 0x10563a90 ??1?$TArray@PAUTRegisterCapsule@@@@UAE@XZ // FUNCTION: SHH360 0x82565658
// FUNCTION: SHH 0x10563b80 ?OnHeapSwitch@?$TArray@PAUTRegisterCapsule@@@@UAEXXZ // FUNCTION: SHH360 0x82563ab8
// FUNCTION: SHH 0x10563bc0 ?OnHeapReset@?$TArray@PAUTRegisterCapsule@@@@UAEXXZ // FUNCTION: SHH360 0x825656d0
// FUNCTION: SHH 0x10563c80 ?Add@?$TArray@PAUTRegisterCapsule@@@@QAEHABQAUTRegisterCapsule@@@Z // FUNCTION: SHH360 0x82566d48
// FUNCTION: SHH 0x10563de0 ?Remove@?$TArray@PAUTRegisterCapsule@@@@QAE_NH@Z // FUNCTION: SHH360 0x82566848
// FUNCTION: SHH 0x10563e50 ??1?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@UAE@XZ // FUNCTION: SHH360 0x82565738
// FUNCTION: SHH 0x10563f40 ?Clear@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEXXZ // FUNCTION: SHH360 0x825657b0
// FUNCTION: SHH 0x10563fc0 ?OnHeapSwitch@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@UAEXXZ // FUNCTION: SHH360 0x82563b38
// FUNCTION: SHH 0x10564000 ?OnHeapReset@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@UAEXXZ // FUNCTION: SHH360 0x825657f8
// FUNCTION: SHH 0x105640c0 ?Add@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEHABQBUTCapsule@TMeshCapsuleInfo@@@Z // FUNCTION: SHH360 0x825668c0
// FUNCTION: SHH 0x10564220 ??$rtti_cast@$$CBUTRigidBody@physics@@@@YAPBUTRigidBody@physics@@PBUTRTTI@@@Z // FUNCTION: SHH360 0x82564370
// FUNCTION: SHH 0x10564290 ??_E?$TArray@UTRegisterCapsule@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82565860
// FUNCTION: SHH 0x105642d0 ??_E?$TArray@UTCapsuleDef@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825658b0
// FUNCTION: SHH 0x10564310 ??0TCapsuleDef@@QAE@ABU0@@Z // FUNCTION: SHH360 0x825643e0
// FUNCTION: SHH 0x10564610 ??_G?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82565900
// FUNCTION: SHH 0x10564650 ??0TOffensiveCapsuleState@ICharacterCapsules@@QAE@ABU01@@Z // FUNCTION: SHH360 0x825645a8
// FUNCTION: SHH 0x10564730 ??_G?$TArray@PAUTRegisterCapsule@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82565950
// FUNCTION: SHH 0x10564770 ??_G?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825659a0
// FUNCTION: SHH 0x105647b0 ?At@?$TArray@UTCollisionDef@scripting@@@@QBEABUTCollisionDef@scripting@@H@Z // FUNCTION: SHH360 0x82563b90
// FUNCTION: SHH 0x105648a0 ?Erase@?$TArray@UTRegisterCapsule@@@@QAEXPAUTRegisterCapsule@@0@Z // FUNCTION: SHH360 0x825659f0
// FUNCTION: SHH 0x105649a0 ?Expand@?$TArray@UTRegisterCapsule@@@@AAEXH@Z // FUNCTION: SHH360 0x82566e28
// FUNCTION: SHH 0x10564a40 ?At@?$TArray@UTCapsuleDef@@@@QAEAAUTCapsuleDef@@H@Z // FUNCTION: SHH360 0x82563c60
// FUNCTION: SHH 0x10564b40 ?Erase@?$TArray@UTCapsuleDef@@@@QAEXPAUTCapsuleDef@@0@Z // FUNCTION: SHH360 0x82565ab0
// FUNCTION: SHH 0x10564c60 ?Expand@?$TArray@UTCapsuleDef@@@@AAEXH@Z // FUNCTION: SHH360 0x82568090
// FUNCTION: SHH 0x10564d00 ?At@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAEAAUTOffensiveCapsuleState@ICharacterCapsules@@H@Z // FUNCTION: SHH360 0x82563d18
// FUNCTION: SHH 0x10564df0 ?SetAllocLength@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAEXH@Z // FUNCTION: SHH360 0x82566ed0
// FUNCTION: SHH 0x10564f50 ?Expand@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@AAEXH@Z // FUNCTION: SHH360 0x82566ff0
// FUNCTION: SHH 0x10564ff0 ?MoveToNewBuffer@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@AAEXXZ // FUNCTION: SHH360 0x82567098
// FUNCTION: SHH 0x10565070 ?At@?$TArray@PAUTRegisterCapsule@@@@QAEAAPAUTRegisterCapsule@@H@Z // FUNCTION: SHH360 0x82563dc8
// FUNCTION: SHH 0x10565160 ?At@?$TArray@PAUTRegisterCapsule@@@@QBEABQAUTRegisterCapsule@@H@Z // FUNCTION: SHH360 0x82563e50
// FUNCTION: SHH 0x10565250 ?Erase@?$TArray@PAUTRegisterCapsule@@@@QAEXPAPAUTRegisterCapsule@@0@Z // FUNCTION: SHH360 0x82565b60
// FUNCTION: SHH 0x10565330 ?Expand@?$TArray@PAUTRegisterCapsule@@@@AAEXH@Z // FUNCTION: SHH360 0x825669a0
// FUNCTION: SHH 0x105653d0 ?MoveToNewBuffer@?$TArray@PAUTRegisterCapsule@@@@AAEXXZ // FUNCTION: SHH360 0x82565c08
// FUNCTION: SHH 0x10565480 ?At@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEAAPBUTCapsule@TMeshCapsuleInfo@@H@Z // FUNCTION: SHH360 0x82563ef8
// FUNCTION: SHH 0x10565570 ?At@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QBEABQBUTCapsule@TMeshCapsuleInfo@@H@Z // FUNCTION: SHH360 0x82563f80
// FUNCTION: SHH 0x10565660 ?SetAllocLength@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x82565c98
// FUNCTION: SHH 0x10565810 ?Expand@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x82565db0
// FUNCTION: SHH 0x105658b0 ?MoveToNewBuffer@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@AAEXXZ // FUNCTION: SHH360 0x82565e58
// FUNCTION: SHH 0x10565960 ?SetAllocLength@?$TArray@UTRegisterCapsule@@@@QAEXH@Z // FUNCTION: SHH360 0x82566a48
// FUNCTION: SHH 0x10565b90 ?SetAllocLength@?$TArray@UTCapsuleDef@@@@QAEXH@Z // FUNCTION: SHH360 0x82567138
// FUNCTION: SHH 0x10565d40 ?Erase@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAEXPAUTOffensiveCapsuleState@ICharacterCapsules@@0@Z // FUNCTION: SHH360 0x82564628
// FUNCTION: SHH 0x10565e50 ?Allocate@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@CAPAUTOffensiveCapsuleState@ICharacterCapsules@@H@Z // FUNCTION: SHH360 0x82564018
// FUNCTION: SHH 0x10565ea0 ??$UninitializedCopy@PAUTOffensiveCapsuleState@ICharacterCapsules@@PAU12@@opt@@YAXPAUTOffensiveCapsuleState@ICharacterCapsules@@00@Z // FUNCTION: SHH360 0x82566bb8
// FUNCTION: SHH 0x10565f60 ??$Move@PAUTOffensiveCapsuleState@ICharacterCapsules@@PAU12@@opt@@YAXPAUTOffensiveCapsuleState@ICharacterCapsules@@00@Z // FUNCTION: SHH360 0x82566be8
// FUNCTION: SHH 0x10566020 ?SetAllocLength@?$TArray@PAUTRegisterCapsule@@@@QAEXH@Z // FUNCTION: SHH360 0x82565ee8
// FUNCTION: SHH 0x105661d0 ?Allocate@?$TArray@PAUTRegisterCapsule@@@@CAPAPAUTRegisterCapsule@@H@Z // FUNCTION: SHH360 0x82564050
// FUNCTION: SHH 0x10566220 ?Erase@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEXPAPBUTCapsule@TMeshCapsuleInfo@@0@Z // FUNCTION: SHH360 0x82564728
// FUNCTION: SHH 0x10566300 ?Allocate@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@CAPAPBUTCapsule@TMeshCapsuleInfo@@H@Z // FUNCTION: SHH360 0x82564080
// FUNCTION: SHH 0x10566350 ?Allocate@?$TArray@UTRegisterCapsule@@@@CAPAUTRegisterCapsule@@H@Z // FUNCTION: SHH360 0x825640b0
// FUNCTION: SHH 0x105663a0 ?Allocate@?$TArray@UTCapsuleDef@@@@CAPAUTCapsuleDef@@H@Z // FUNCTION: SHH360 0x825640d8
// FUNCTION: SHH 0x105663f0 ??$UninitializedCopy@PAUTCapsuleDef@@PAU1@@opt@@YAXPAUTCapsuleDef@@00@Z // FUNCTION: SHH360 0x82566c18
// FUNCTION: SHH 0x105664f0 ??$Move@PAUTCapsuleDef@@PAU1@@opt@@YAXPAUTCapsuleDef@@00@Z // FUNCTION: SHH360 0x82566c68
// FUNCTION: SHH 0x105665f0 ?CreateInstance@?$TScriptDefTemplate@UICharacterCapsules@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82563760
// FUNCTION: SHH 0x10566770 ?GetTypeInfo@?$TScriptDefTemplate@UICharacterCapsules@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82564300
// FUNCTION: SHH 0x105667a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharacterCapsules@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82566750
// FUNCTION: SHH 0x10566940 ??_G?$TScriptDefTemplate@UICharacterCapsules@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82563838

template void TArray<TRegisterCapsule>::SetLength(int, TRegisterCapsule const&);
template void TArray<TCapsuleDef>::SetLength(int, TCapsuleDef const&);
template int TArray<ICharacterCapsules::TOffensiveCapsuleState>::Add(ICharacterCapsules::TOffensiveCapsuleState const&);
template TArray<TMeshCapsuleInfo::TCapsule const*>::~TArray();
template void TArray<TMeshCapsuleInfo::TCapsule const*>::Clear();
template void TArray<TMeshCapsuleInfo::TCapsule const*>::OnHeapSwitch();
template void TArray<TMeshCapsuleInfo::TCapsule const*>::OnHeapReset();
template int TArray<TMeshCapsuleInfo::TCapsule const*>::Add(TMeshCapsuleInfo::TCapsule const* const&);
template scripting::TCollisionDef const& TArray<scripting::TCollisionDef>::At(int)const ;
template TRegisterCapsule* const& TArray<TRegisterCapsule*>::At(int)const ;
template TMeshCapsuleInfo::TCapsule const*& TArray<TMeshCapsuleInfo::TCapsule const*>::At(int);
template TMeshCapsuleInfo::TCapsule const* const& TArray<TMeshCapsuleInfo::TCapsule const*>::At(int)const ;
template void TArray<TMeshCapsuleInfo::TCapsule const*>::SetAllocLength(int);
template void TArray<TMeshCapsuleInfo::TCapsule const*>::Expand(int);
template void TArray<TMeshCapsuleInfo::TCapsule const*>::MoveToNewBuffer();
template void TArray<TMeshCapsuleInfo::TCapsule const*>::Erase(TMeshCapsuleInfo::TCapsule const**, TMeshCapsuleInfo::TCapsule const**);
template TMeshCapsuleInfo::TCapsule const** TArray<TMeshCapsuleInfo::TCapsule const*>::Allocate(int);

// FUNCTION: SHH360 0x82563588 ??0TDebugDrawOptions@@QAA@XZ
// FUNCTION: SHH360 0x825635b8 ?GetCapsuleCollisionList@TScriptCharacter@scripting@@QBAABU?$TArray@UTCollisionDef@scripting@@@@XZ
// FUNCTION: SHH360 0x825635c0 ?IsHordeManaged@ICharacter@@QAA_NXZ
// FUNCTION: SHH360 0x825635c8 ?GetMeshCapsules@TGMMesh@@QBAABU?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@XZ
// FUNCTION: SHH360 0x825635d0 ?GetWorldCollisionFilter@TWorld@physics@@QAAPAVhkpGroupFilter@@XZ
// FUNCTION: SHH360 0x825635d8 ?getNewSystemGroup@hkpGroupFilter@@QAAHXZ
// FUNCTION: SHH360 0x825635f0 ?calcFilterInfo@hkpGroupFilter@@SAIHHHH@Z
// FUNCTION: SHH360 0x82563638 ??1?$TScriptDefTemplate@UICharacterCapsules@@@@UAA@XZ
// FUNCTION: SHH360 0x825636a8 ??0TGTargeterTransform@@QAA@XZ
// FUNCTION: SHH360 0x82563718 ??0?$TScriptDefTemplate@UICharacterCapsules@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82563888 ?Length@?$TArray@UTCollisionDef@scripting@@@@QBAHXZ
// FUNCTION: SHH360 0x82563980 ?Length@?$TArray@UTCapsuleDef@@@@QBAHXZ
// FUNCTION: SHH360 0x82563a00 ?Length@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QBAHXZ
// FUNCTION: SHH360 0x82563ad8 ?Length@?$TArray@PAUTRegisterCapsule@@@@QBAHXZ
// FUNCTION: SHH360 0x82563ae0 ??0?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAA@XZ
// FUNCTION: SHH360 0x82563b58 ?Length@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x82563b60 ?IsPtrType@?$type_utils@UTOffensiveCapsuleState@ICharacterCapsules@@@@SA_NXZ
// FUNCTION: SHH360 0x82563b68 ?IsInGlobalHeap@?$type_utils@UTOffensiveCapsuleState@ICharacterCapsules@@@@SA_NABUTOffensiveCapsuleState@ICharacterCapsules@@@Z
// FUNCTION: SHH360 0x82563b70 ?IsPtrType@?$type_utils@PAUTRegisterCapsule@@@@SA_NXZ
// FUNCTION: SHH360 0x82563b78 ?IsInGlobalHeap@?$type_utils@PAUTRegisterCapsule@@@@SA_NPBUTRegisterCapsule@@@Z
// FUNCTION: SHH360 0x82563b80 ?IsPtrType@?$type_utils@PBUTCapsule@TMeshCapsuleInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x82563b88 ?IsInGlobalHeap@?$type_utils@PBUTCapsule@TMeshCapsuleInfo@@@@SA_NPBUTCapsule@TMeshCapsuleInfo@@@Z
// FUNCTION: SHH360 0x82563c18 ?Begin@?$TArray@UTRegisterCapsule@@@@QAAPAUTRegisterCapsule@@XZ
// FUNCTION: SHH360 0x82563c20 ?End@?$TArray@UTRegisterCapsule@@@@QAAPAUTRegisterCapsule@@XZ
// FUNCTION: SHH360 0x82563c38 ?Begin@?$TArray@UTCapsuleDef@@@@QAAPAUTCapsuleDef@@XZ
// FUNCTION: SHH360 0x82563c40 ?End@?$TArray@UTCapsuleDef@@@@QAAPAUTCapsuleDef@@XZ
// FUNCTION: SHH360 0x82563cf0 ?Begin@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAAPAUTOffensiveCapsuleState@ICharacterCapsules@@XZ
// FUNCTION: SHH360 0x82563cf8 ?End@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAAPAUTOffensiveCapsuleState@ICharacterCapsules@@XZ
// FUNCTION: SHH360 0x82563da8 ?Begin@?$TArray@PAUTRegisterCapsule@@@@QAAPAPAUTRegisterCapsule@@XZ
// FUNCTION: SHH360 0x82563db0 ?End@?$TArray@PAUTRegisterCapsule@@@@QAAPAPAUTRegisterCapsule@@XZ
// FUNCTION: SHH360 0x82563ed8 ?Begin@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAAPAPBUTCapsule@TMeshCapsuleInfo@@XZ
// FUNCTION: SHH360 0x82563ee0 ?End@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAAPAPBUTCapsule@TMeshCapsuleInfo@@XZ
// FUNCTION: SHH360 0x82564008 ??$DestroyOpt@PAUTRegisterCapsule@@@detail@opt@@YAXPAUTRegisterCapsule@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82564010 ??$DestroyOpt@PAUTCapsuleDef@@@detail@opt@@YAXPAUTCapsuleDef@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82564048 ??$DestroyOpt@PAUTOffensiveCapsuleState@ICharacterCapsules@@@detail@opt@@YAXPAUTOffensiveCapsuleState@ICharacterCapsules@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82564078 ??$DestroyOpt@PAPAUTRegisterCapsule@@@detail@opt@@YAXPAPAUTRegisterCapsule@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825640a8 ??$DestroyOpt@PAPBUTCapsule@TMeshCapsuleInfo@@@detail@opt@@YAXPAPBUTCapsule@TMeshCapsuleInfo@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82564108 ??$UninitializedCopyOpt@PAPAUTRegisterCapsule@@PAPAU1@@detail@opt@@YAXPAPAUTRegisterCapsule@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82564130 ??$UninitializedCopyOpt@PAPBUTCapsule@TMeshCapsuleInfo@@PAPBU12@@detail@opt@@YAXPAPBUTCapsule@TMeshCapsuleInfo@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82564158 ??$MoveOpt@PBUTCapsule@TMeshCapsuleInfo@@@detail@opt@@YAXPAPBUTCapsule@TMeshCapsuleInfo@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82564178 ??$MoveOpt@PAUTRegisterCapsule@@@detail@opt@@YAXPAPAUTRegisterCapsule@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82564198 ??$placement_new@UTRegisterCapsule@@U1@@@YAPAUTRegisterCapsule@@PAXABU0@@Z
// FUNCTION: SHH360 0x82564240 ??0TCapsuleProps@physics@@QAA@ABUTVector@@0M@Z
// FUNCTION: SHH360 0x82564278 ??0TOffensiveCapsuleState@ICharacterCapsules@@QAA@XZ
// FUNCTION: SHH360 0x825642a8 ?SeqCollision_CanHit@TCharState@@QAA_NPAUIObject@@@Z
// FUNCTION: SHH360 0x82564338 ??A?$TArray@UTCollisionDef@scripting@@@@QBAABUTCollisionDef@scripting@@H@Z
// FUNCTION: SHH360 0x82564340 ??A?$TArray@UTCapsuleDef@@@@QAAAAUTCapsuleDef@@H@Z
// FUNCTION: SHH360 0x82564348 ??A?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAAAAUTOffensiveCapsuleState@ICharacterCapsules@@H@Z
// FUNCTION: SHH360 0x82564350 ??A?$TArray@PAUTRegisterCapsule@@@@QAAAAPAUTRegisterCapsule@@H@Z
// FUNCTION: SHH360 0x82564358 ??A?$TArray@PAUTRegisterCapsule@@@@QBAABQAUTRegisterCapsule@@H@Z
// FUNCTION: SHH360 0x82564368 ??A?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QBAABQBUTCapsule@TMeshCapsuleInfo@@H@Z
// FUNCTION: SHH360 0x82564600 ??$Destroy@PAUTRegisterCapsule@@@opt@@YAXPAUTRegisterCapsule@@0@Z
// FUNCTION: SHH360 0x82564608 ??$Destroy@PAUTCapsuleDef@@@opt@@YAXPAUTCapsuleDef@@0@Z
// FUNCTION: SHH360 0x82564610 ??$Destroy@PAUTOffensiveCapsuleState@ICharacterCapsules@@@opt@@YAXPAUTOffensiveCapsuleState@ICharacterCapsules@@0@Z
// FUNCTION: SHH360 0x82564618 ??$Destroy@PAPAUTRegisterCapsule@@@opt@@YAXPAPAUTRegisterCapsule@@0@Z
// FUNCTION: SHH360 0x82564620 ??$Destroy@PAPBUTCapsule@TMeshCapsuleInfo@@@opt@@YAXPAPBUTCapsule@TMeshCapsuleInfo@@0@Z
// FUNCTION: SHH360 0x82564700 ??$UninitializedCopy@PAPAUTRegisterCapsule@@PAPAU1@@opt@@YAXPAPAUTRegisterCapsule@@00@Z
// FUNCTION: SHH360 0x825647d0 ??$UninitializedCopy@PAPBUTCapsule@TMeshCapsuleInfo@@PAPBU12@@opt@@YAXPAPBUTCapsule@TMeshCapsuleInfo@@00@Z
// FUNCTION: SHH360 0x825647f8 ??$Move@PAPBUTCapsule@TMeshCapsuleInfo@@PAPBU12@@opt@@YAXPAPBUTCapsule@TMeshCapsuleInfo@@00@Z
// FUNCTION: SHH360 0x82564818 ??$Move@PAPAUTRegisterCapsule@@PAPAU1@@opt@@YAXPAPAUTRegisterCapsule@@00@Z
// FUNCTION: SHH360 0x82564838 ??$UninitializedCopyOpt@PAUTRegisterCapsule@@PAU1@@detail@opt@@YAXPAUTRegisterCapsule@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82564880 ??$MoveOpt@PAUTRegisterCapsule@@PAU1@@detail@opt@@YAXPAUTRegisterCapsule@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825648c8 ??$placement_new@UTOffensiveCapsuleState@ICharacterCapsules@@U12@@@YAPAUTOffensiveCapsuleState@ICharacterCapsules@@PAXABU01@@Z
// FUNCTION: SHH360 0x82564930 ??$placement_new@UTCapsuleDef@@U1@@@YAPAUTCapsuleDef@@PAXABU0@@Z
// FUNCTION: SHH360 0x82566000 ??$UninitializedCopy@PAUTRegisterCapsule@@PAU1@@opt@@YAXPAUTRegisterCapsule@@00@Z
// FUNCTION: SHH360 0x82566050 ??$Move@PAUTRegisterCapsule@@PAU1@@opt@@YAXPAUTRegisterCapsule@@00@Z
// FUNCTION: SHH360 0x825660a0 ??$UninitializedCopyOpt@PAUTOffensiveCapsuleState@ICharacterCapsules@@PAU12@@detail@opt@@YAXPAUTOffensiveCapsuleState@ICharacterCapsules@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82566128 ??$MoveOpt@PAUTOffensiveCapsuleState@ICharacterCapsules@@PAU12@@detail@opt@@YAXPAUTOffensiveCapsuleState@ICharacterCapsules@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825661b0 ??$UninitializedCopyOpt@PAUTCapsuleDef@@PAU1@@detail@opt@@YAXPAUTCapsuleDef@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82566200 ??$MoveOpt@PAUTCapsuleDef@@PAU1@@detail@opt@@YAXPAUTCapsuleDef@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82566250 ?SeqCollision_ClearDisable@TCharState@@QAAXXZ
// FUNCTION: SHH360 0x825668a8 ?Reserve@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAAXH@Z
// FUNCTION: SHH360 0x82567290 ?SeqCollision_MarkForDisable@TCharState@@QAAXPAUIObject@@@Z
// FUNCTION: SHH360 0x82567f28 ?Reserve@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAAXH@Z

// FUNCTION: SHH360 0x83191370 static ??__E__s_ICharacterCapsulesScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832dec50 static ??__F__s_ICharacterCapsulesScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832dec60 static ??__FignoreList@?6??UpdateOffensive@ICharacterCapsules@@AAAXABUTGTickParams@@@Z@YAXXZ

#ifdef _XBOX
// FUNCTION: SHH360 0x82564360 ??A?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAAAAPBUTCapsule@TMeshCapsuleInfo@@H@Z
template const TMeshCapsuleInfo::TCapsule*& TArray<const TMeshCapsuleInfo::TCapsule*>::operator[](int);
#endif
