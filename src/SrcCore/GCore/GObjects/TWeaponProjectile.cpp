// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdGlobalResource.h"
#include "TWeaponProjectile.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripSupport.h"
#include "../../../Slayer/Engine/eGraphics/material/RndTexture.h"
#include "../../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndLight.h"
#include "InstanceManager.h"
#include "IBreakable.h"
#include "ICharacter.h"
#ifdef _XBOX
#include "StdBitField.h"
#endif
#undef GetObject
#include "GO.h"
// include: c:\slayer\pc\slayer\stdglobal
#include "ICharacterCapsules.h"
#include "../AIMgr.h"
#include "../AIStimulusMgr.h"
#include "TFXStripTracer.h"
#include "IFXHandleManager.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#ifdef _XBOX
static const float DEGREES_TO_RADIANS = 0.017453292f;
#else
static const double DEGREES_TO_RADIANS = 0.017453292f;
#endif
// GLOBAL: SHH 0x118e4eec
const char* ExplosionTriggerTypeStrings[3] = { "contact", "timer", "proximity" };
#include "IWeapon.h"
#include "IProjectileManager.h"
#include "GAttackCollision.h"
#include "GameCharState.h"
#include "../../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "IExplosion.h"
#include "IScreenShake.h"
#include "GPhysicsInterface.h"
#include "../../GHavokPhysics/HavokShapes.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "StdTimer.h"
#include "../../GMesh/GMAttachment.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../AIDatabase.h"
#include "../AITools.h"
#include "AI.h"
#include "../AIBrain.h"
#include "GameDecalManager.h"
#include "../../GHavokPhysics/HavokRigidBodyApi.h"
#include "../../GHavokPhysics/HavokCharacterProxyApi.h"
#include "GCoreReal.h"
#include "../GCoreTimers.h"
#include "StdPlatformGuard.h"










TWeaponProjectileTemplate::TWeaponProjectileTemplate() // FUNCTION: SHH 0x104c2ec0 // FUNCTION: SHH360 0x824fde78
	: m_numRoundsPerShot(1), m_SpreadEffect(false), m_MaxSpreadConeAngle(0.0f),
	  m_MuzzleVelocity(1000.0f), coneAngle(0.0f)
{
	m_decalClassId = TIDStringLiteral("bullet");
}



TWeaponProjectileTemplate::~TWeaponProjectileTemplate() // FUNCTION: SHH 0x104c2fd0 // FUNCTION: SHH360 0x824fdf50
{
}


bool TWeaponProjectileTemplate::PreCache() // FUNCTION: SHH 0x104c3050 // FUNCTION: SHH360 0x824fc4f8
{
	m_RoundInfo.PreCache();
	return true;
}






TProjectile* TWeaponProjectileTemplate::Spawn(IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion) // FUNCTION: SHH 0x104c3070 // FUNCTION: SHH360 0x824fc520
{
	TWeaponProjectile* pProj = NULL;
#ifdef _XBOX
	TVector dir;
#endif
	TProjectileInfo actualTarget(target);
	IWeapon* pWeapon = rtti_cast<IWeapon>(pobjOrigin);
	for (int iRound = 0; iRound < m_numRoundsPerShot; iRound++)
	{
#ifdef _XBOX
		dir = target.vDirection;
		if (m_SpreadEffect)
		{
			if (pWeapon)
			{
				pWeapon->ApplyAccuracy(dir, GCORE_REAL(1.0) - m_MaxSpreadConeAngle);
			}
			actualTarget.vDirection = dir;
		}

		pProj = TProjectileManager::GetInstance()->GetNewProjectile();
		ASSERT(pProj);
#else
		TVector dir;
		dir = target.vDirection;
		if (m_SpreadEffect)
		{
			if (pWeapon) pWeapon->ApplyAccuracy(dir, GCORE_REAL(1.0) - m_MaxSpreadConeAngle);
			actualTarget.vDirection = dir;
		}
		pProj = TProjectileManager::GetInstance()->GetNewProjectile();
		ASSERT(pProj);
#endif
		pProj->SetData(this, pobjOrigin, origin, pobjTarget, actualTarget, lFXType, pobjOwner);
	}
	return pProj;
}
void TWeaponProjectileTemplate::UpdateProjectile(TWeaponProjectile* proj, float elapsed) const // FUNCTION: SHH 0x104c3250 // FUNCTION: SHH360 0x824ff410
{
	m_RoundInfo.UpdateProjectile(proj, elapsed);
}
void TWeaponProjectileTemplate::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104c3280 // FUNCTION: SHH360 0x82504300
{



	f.XML_Attr("Name", m_strName);
	if (f.XML_IsReading())
		m_idsName = TIDString(m_strName);
	f.XML_Attr("RoundsPerShot", m_numRoundsPerShot);
	f.XML_Attr("Spread", m_SpreadEffect);
	f.XML_Attr("MaxSpreadConeAngle", coneAngle);
	if (f.XML_IsReading())
		m_MaxSpreadConeAngle = sin((float)(coneAngle * DEGREES_TO_RADIANS));
	f.XML_Element("RoundInformation", m_RoundInfo);
	f.XML_Attr("MuzzleVelocity", m_MuzzleVelocity);
	f.XML_Attr("DecalClassId", m_decalClassId);
}
TWeaponProjectile::TWeaponProjectile() // FUNCTION: SHH 0x104c3400 // FUNCTION: SHH360 0x824fbc50
	: m_id(-1)
	, m_ownerID(0), m_characterOwnerID(0), m_health(0.0f)
	, m_homingTarget(0), m_stickID(0), m_currentlyStuck(false)
	, m_currentSpeed(0.0f), m_growElapsedTime(0.0f), m_numObjectsHit(0)
	, m_lifetimeElapsedTime(0.0f), m_lightFadeElapsedTime(0.0f), m_lightLifetimeElapsedTime(0.0f)
	, m_lightFadeUp(true), m_primaryBlastElapsedTime(0.0f), m_secondaryBlastElapsedTime(0.0f)
	, m_explosiveArmed(false), m_proximityArmed(false)
	, m_pFXEvent(0), m_trailDrawn(false), m_Mesh(0), m_collisionRep(0)
	, m_pLight(0), m_deleteLight(false), m_attackerSequence(0)
{
}


TWeaponProjectile::~TWeaponProjectile() // FUNCTION: SHH 0x104c35b0 // FUNCTION: SHH360 0x824fa928
{
	if (m_Mesh)
	{
		delete m_Mesh;
		m_Mesh = 0;
	}
#ifndef _XBOX
	if (m_pLight)
	{
		m_pLight->MarkForDeletion();
		m_pLight = 0;
	}
#endif
}

void TWeaponProjectile::Reset() // FUNCTION: SHH 0x104c3680 // FUNCTION: SHH360 0x824fa990
{





	if (m_Mesh)
	{
		delete m_Mesh;
		m_Mesh = 0;
	}


	if (m_pFXEvent)
	{
		if (m_pFXEvent->IsActive())
			m_pFXEvent->ProcEvent(TFXEvent(PEM_UNTRIGGER));
		IFXHandleManager::ReleaseHandle(m_pFXEvent, false);
		m_pFXEvent = 0;
	}

	m_ownerID = 0;
	m_attackerSequence = 0;
	m_characterOwnerID = 0;
	m_lifetimeElapsedTime = 0.0f;
	m_explosiveArmed = false;
	m_homingTarget = 0;
	m_stickID = 0;
	m_currentlyStuck = false;
	m_currentSpeed = 0.0f;
	m_growElapsedTime = 0.0f;
	m_numObjectsHit = 0;
	m_lightFadeElapsedTime = 0.0f;
	m_lightLifetimeElapsedTime = 0.0f;
	m_primaryBlastElapsedTime = 0.0f;
	m_secondaryBlastElapsedTime = 0.0f;
	m_proximityArmed = false;
	m_trailDrawn = false;
	m_collisionRep = 0;
	m_deleteLight = false;
}

void TWeaponProjectile::BroadcastAILineEvent(const TVector& start, const TVector& end) // FUNCTION: SHH 0x104c3870 // FUNCTION: SHH360 0x824fbd80
{



	unsigned int sourceID = m_ownerID;
	if (m_characterOwnerID)
		sourceID = m_characterOwnerID;
	TAIStimulusRecordCreateStruct dangerStruct(STIMTYPE_ProjectileVisible, start, m_ownerID);
	dangerStruct.m_eDangerType = DANGERTYPE_Bullet;
	dangerStruct.m_vStimulusPos2 = end;
	dangerStruct.m_hStimulusTarget = m_ownerID;
	dangerStruct.m_hStimulusSource = sourceID;



	TAIMgr::GetStimulusMgr()->RegisterStimulus(dangerStruct);
}




void TWeaponProjectile::Detonate() // FUNCTION: SHH 0x104c3930 // FUNCTION: SHH360 0x824feb68
{
	if (m_proximityArmed || m_explosiveArmed)
	{
		m_templateData->m_RoundInfo.m_explosiveBehavior->BeginUpdate(this);
	}
}





void TWeaponProjectile::DoImpactMesh(ICharacter* pChar, TRegisterCapsule* capsuleHit, const TVector& vPoint) // FUNCTION: SHH 0x104c3970 // FUNCTION: SHH360 0x824faa60
{

}

void TWeaponProjectile::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x104c3980 // FUNCTION: SHH360 0x824feb98
{
	if (m_bDeleteMe)
		return;




	if (Ignores(params.m_pTouched))
	{
		output.m_ignoreCollision = true;
		return;
	}


	if (m_explosiveArmed)
		m_templateData->m_RoundInfo.m_explosiveBehavior->BeginUpdate(this);


	TRegisterCapsule* pCapsule = NULL;
	ICharacterCapsules* pCapsules = rtti_cast<ICharacterCapsules>(params.m_pTouched);
	if (pCapsules)
	{
		if (pCapsules->m_pOwner->GetID() == m_characterOwnerID)
		{
			output.m_ignoreCollision = true;
			return;
		}









		pCapsule = pCapsules->GetRegisterCapsule(params.m_otherRep);

		TMatrix4 boneWorldTM; // filled below and never read
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pCapsules->m_pOwner->m_pMesh->GetSkelInst(), pCapsule->boneIndex, boneWorldTM);


		ExecuteHitCharacter(pCapsules->m_pOwner, pCapsule, NULL);
	}



	if (m_templateData->m_RoundInfo.m_lifeTime == 0.0)
	{


		if (!m_templateData->m_RoundInfo.m_explosiveBehavior)
			m_bDeleteMe = true;

		Detonate();
	}
}




void TWeaponProjectile::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x104c3b00 // FUNCTION: SHH360 0x824fecf8
{
	if (m_proximityArmed || m_explosiveArmed)
	{
		m_templateData->m_RoundInfo.m_explosiveBehavior->BeginUpdate(this);
	}
}










void TWeaponProjectile::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x104c3b40 // FUNCTION: SHH360 0x824fc718
{
	if (m_bDeleteMe)
		return;





	if (Ignores(params.m_pObject))
		return;



	TRegisterCapsule* pCapsule = NULL;
	ICharacterCapsules* pCapsules = rtti_cast<ICharacterCapsules>(params.m_pObject);
	if (pCapsules && params.m_subIndex >= 0)
	{
		pCapsule = &pCapsules->m_dList[params.m_otherSubIndex]; // the capsule is looked up but never used
	}
}


















































void TWeaponProjectile::ExecuteHitCharacter(ICharacter* pCharacter, TRegisterCapsule* pCapsule, const char* pUseLabel) // FUNCTION: SHH 0x104c3bc0 // FUNCTION: SHH360 0x824fed28
{
	TAttackCollision data;

	int ownerID = 0;
	if (m_characterOwnerID)
		ownerID = m_characterOwnerID;
	else
		ownerID = m_ownerID;

	ICharacter* pAttacker = rtti_cast<ICharacter>(TGO::GetObject(ownerID, false));

	if (!pCharacter->pState->IsCurCategory(2))
	{
		data.m_pAttacker = TProjectileManager::GetInstance();
		TProjectileManager::GetInstance()->SetCollidingProjectile(this);
		TProjectileManager::GetInstance()->SetCollidingProjectileTemplate(m_templateData);
		TProjectileManager::GetInstance()->SetCollidingObject(pCharacter);
		data.m_pAttackerCharacter = pAttacker;
		data.m_pDefender = pCharacter;
		data.m_pAttackSequence = m_attackerSequence;
		data.m_forceReactionName = m_templateData->m_strName;
		data.m_pSpecialReactionTable = TProjectileManager::GetInstance()->GetReactionTable();
		data.m_pUseWeaponTable = NULL;
		if (pUseLabel)
			data.m_attackerLabel = pUseLabel;
		data.m_attackerWorldPoint = m_position;
		data.m_attackPowerLevel = 0;
		data.m_attackRankFlags = 0;
		data.m_boneData.m_pAttackerCapsule = NULL;
		data.m_boneData.m_pDefenderCapsule = pCapsule;

		pCharacter->Reaction_Call(NULL, data, NULL);

		TProjectileManager::GetInstance()->SetCollidingProjectile(NULL);
		TProjectileManager::GetInstance()->SetCollidingProjectileTemplate(NULL);
		TProjectileManager::GetInstance()->SetCollidingObject(NULL);
	}
}

void TWeaponProjectile::ExecuteHitObject(IObject* pObject) // FUNCTION: SHH 0x104c3e50 // FUNCTION: SHH360 0x824fc798
{
	IBreakable* pBreakable = rtti_cast<IBreakable>(pObject);
	if (pBreakable)
	{
		TGDamage damage;
		damage.pObject = pObject;
		damage.pObjectAttacker = TGO::GetObject(m_ownerID, false);
		if (damage.damage > 0.0f)
			TGO::Object_Damage(pObject, damage);
	}
}























void TWeaponProjectile::FadeLight() // FUNCTION: SHH 0x104c3ec0 // FUNCTION: SHH360 0x824faa68
{
	if (!m_pLight)
		return;

	if (m_lightFadeUp)
	{
		m_lightFadeUp = false;
		m_lightFadeElapsedTime = 0.0f;
	}
}



void TWeaponProjectile::Fizzle() // FUNCTION: SHH 0x104c3f10 // FUNCTION: SHH360 0x824faa98
{




}
ICharacter* TWeaponProjectile::GetAttackOwningCharacter() const // FUNCTION: SHH 0x104c3f20 // FUNCTION: SHH360 0x824fc870
{
	if (m_characterOwnerID)
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(m_characterOwnerID, false));
		if (pCharacter)
			return pCharacter;
	}
	else
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
		if (pCharacter)
			return pCharacter;
	}
	return 0;
}


void TWeaponProjectile::HitTarget(const TMatrix4& collMat, const TVector& collNormal, IObject* pTarget, TRegisterCapsule* pCapsule, int SubIndex) // FUNCTION: SHH 0x104c3f90 // FUNCTION: SHH360 0x824faaa0
{
























































































































































































}

void TWeaponProjectile::HitWall(const TVector& hitPoint, const TVector& hitNormal, const TVector& hitVelocity, const TIDString& materialType) // FUNCTION: SHH 0x104c3fa0 // FUNCTION: SHH360 0x824faaa8
{











































































































}

void TWeaponProjectile::HitWater(const TVector& hitPoint, const TVector& hitNormal, int surfaceID) // FUNCTION: SHH 0x104c3fb0 // FUNCTION: SHH360 0x824faab0
{



























}
bool TWeaponProjectile::Ignores(IObject* pObject) // FUNCTION: SHH 0x104c3fc0 // FUNCTION: SHH360 0x824fc8d8
{




	if (!pObject)
		return false;


	if (pObject->GetID() == m_ownerID)
		return true;

	if (pObject->GetID() == m_characterOwnerID)
		return true;









	ICharacterCapsules* pCapsules = rtti_cast<ICharacterCapsules>(pObject);


	if (pCapsules && pCapsules->m_pOwner->GetID() == m_ownerID)
		return true;
	if (pCapsules && pCapsules->m_pOwner->GetID() == m_characterOwnerID)
		return true;

	return false;
}

bool TWeaponProjectile::Init() // FUNCTION: SHH 0x104c4090 // FUNCTION: SHH360 0x824faab8
{
	m_health.Init();
	return true;
}




void TWeaponProjectile::InitImpact(const TEventParams_ProjImpact& params) // FUNCTION: SHH 0x104c40c0 // FUNCTION: SHH360 0x824faad0
{






















































}


bool TWeaponProjectile::IsLightOff() // FUNCTION: SHH 0x104c40d0 // FUNCTION: SHH360 0x824faad8
{
	if (!m_pLight)
		return true;
	return false;


}

bool TWeaponProjectile::IsTargeting(IObject* pTarget) // FUNCTION: SHH 0x104c40f0 // FUNCTION: SHH360 0x824faae8
{



	return false;
}

bool TWeaponProjectile::LineTrace(TCollision& output, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TSurfaceMini* pOutput, TArray<IObject *>* pdpIgnore) // FUNCTION: SHH 0x104c4100 // FUNCTION: SHH360 0x824faaf0
{

	return false;
}

void TWeaponProjectile::UpdateTracerTrail(TVector& v1, TVector& v2) // FUNCTION: SHH 0x104c4110 // FUNCTION: SHH360 0x824ff478
{
	if (!m_trailDrawn)
	{
		m_trailDrawn = true;

		TResource<TFXStripTracerTemplate> props;
		props.Allocate(RESOURCETYPE_STRIPFX_TEMPLATE);
		if (props.IsPtrValid())
		{
			props->m_stripWidth = m_templateData->m_RoundInfo.m_tracerWidth;
			props->m_numSegments = (int)m_templateData->m_RoundInfo.m_tracerNumSegments;
			props->m_texLength.SetMaximum(m_templateData->m_RoundInfo.m_tracerTexLength);
			props->m_segLifetime = m_templateData->m_RoundInfo.m_tracerLifetime;
			props->m_baseAlpha.SetMaximum(m_templateData->m_RoundInfo.m_tracerBaseAlphaMax);
			props->m_baseAlpha.SetMinimum(m_templateData->m_RoundInfo.m_tracerBaseAlphaMin);
			props->m_useSimpleTextureNamingConventions = true;
			props->m_startPos = v1;
			props->m_endPos = v2;
			props->m_addMode = false;
			if (m_templateData->m_RoundInfo.m_tracerTexture.Length())
				props->m_texturePath = m_templateData->m_RoundInfo.m_tracerTexture;

			IBulletTracerStripFX* pTracer = (IBulletTracerStripFX*)TGO::Object_SpawnBegin(IBulletTracerStripFX::GetClassScriptDef());
			pTracer->m_props = props;
			if (TGO::Object_SpawnEnd(pTracer, NULL, m4Identity, true))
			{
				pTracer->Trigger();
				pTracer->MoveToNewPositions(v1, v2);
			}
		}
	}
}


#ifdef _XBOX
void TWeaponProjectile::OnHitSomething(TVector& v1, TVector& v2, physics::tests::TWorldTraceOutput& coll, IObject* pObject, TArray<IObject*>& dpIgnore, float rElapsed) // FUNCTION: SHH360 0x824ff670
{
	GCORE_PUSH_TIMER("OnHitSomething");
#else












void TWeaponProjectile::OnHitSomething(TVector& v1, TVector& v2, physics::tests::TWorldTraceOutput& coll, IObject* pObject, TArray<IObject*>& dpIgnore, float rElapsed) // FUNCTION: SHH 0x104c4350
{
	GCORE_PUSH_TIMER("OnHitSomething");
#endif
	ICharacter* pChar = 0;
	ICharacterCapsules* pCaps = 0;
	if (m_templateData->m_RoundInfo.m_TracerRate > 0.0f)
	{
		TVector location = v1 - m_spawnPosition;
		location = m_gunMuzzleMatrix.rl + m_gunMuzzleMatrix.rz * (location ^ m_gunMuzzleMatrix.rz);
		UpdateTracerTrail(location, coll.m_details.contactPoint);
	}
	if (pObject)
	{
		int rangeInc = -1;
		TVector distanceVec = coll.m_details.contactPoint - m_spawnPosition;
		for (int i = 0; i < m_templateData->m_RoundInfo.m_RoundRangeData.Length(); i++)
		{
			if (distanceVec.LengthSquared() < m_templateData->m_RoundInfo.m_RoundRangeData[i].m_RangeLimit * m_templateData->m_RoundInfo.m_RoundRangeData[i].m_RangeLimit)
			{
				rangeInc = i;
				break;
			}
		}
		float dmgToApply = 0.0f;
		if (rangeInc != -1)
			dmgToApply = m_templateData->m_RoundInfo.m_RoundRangeData[rangeInc].m_DamageInRange;
		pCaps = rtti_cast<ICharacterCapsules>(pObject);
		if (pCaps)
			pChar = pCaps->m_pOwner;
		else
			pChar = rtti_cast<ICharacter>(pObject);
		int boundIndex = -1;
		float impulseForce = 0.0f;
		if (rangeInc != -1)
			impulseForce = m_templateData->m_RoundInfo.m_RoundRangeData[rangeInc].m_ImpulseInRange;
		TVector impulse = (v2 - v1).Normal() * impulseForce;
		if (pCaps)
		{
			physics::tests::TWorldTraceOutput ragdollColl;
			physics::tests::LineTrace(ragdollColl, v1, v2, 1 << PHYSICS_CLASS_RAGDOLL, 0);
			physics::TRigidBody* rb = rtti_cast<physics::TRigidBody>(ragdollColl.m_rep);
			if (rb)
				rb->ApplyLinearImpulse(impulse);
			else
				physics::sim::ApplyPointImpulse(pObject, impulse, v2);
		}
		else
		{
			physics::TRigidBody* rb = rtti_cast<physics::TRigidBody>(coll.m_rep);
			if (rb)
				rb->ApplyLinearImpulse(impulse);
			else
				physics::sim::ApplyPointImpulse(pObject, impulse, v2);
			if (pChar)
			{
				if (!physics::tests::LineTrace(coll, v1, v2, 1 << PHYSICS_CLASS_DEFENSIVECAPSULE, 0))
				{




















#ifdef _XBOX
					GCORE_POP_TIMER();
					return;
				}
			}
		}
		GCORE_POP_TIMER();

		GCORE_PUSH_TIMER("OnHitSomething_SecondHalf");
#else







					GCORE_POP_TIMER();
					return;
				}
			}
		}
		GCORE_POP_TIMER();
#endif
		STD_PC_ONLY(GCORE_PUSH_TIMER("OnHitSomething_SecondHalf");)
		TProjectileManager::GetInstance()->SetCollidingObject(pObject);
		if (pChar) {
			TProjectileManager::GetInstance()->SetCollidingObject(pChar);
			IObject* pOwner = TGO::GetObject(m_ownerID, false);
			if (pChar->Health_Get() > 0.0f) {
				TAttackCollision data;
				data.m_pAttacker = pOwner;
				data.m_pDefender = pChar;
				ICharacter* pCharOwner = rtti_cast<ICharacter>(data.m_pAttacker);
				data.m_pAttackSequence = m_attackerSequence;
				data.m_pSpecialReactionTable = TProjectileManager::GetInstance()->GetReactionTable();
				data.m_pUseWeaponTable = 0;
				data.m_dReactionEntryNames.Add(m_templateData->m_strName);
				data.m_damageOverride = dmgToApply;
				data.m_attackerWorldPoint = coll.m_details.contactPoint;
				data.m_attackerWorldVelocity = m_direction;
				data.m_attackRankFlags = 0; data.m_attackPowerLevel = 0;
				TRegisterCapsule* cap = pChar->QueryCapsule(coll.m_rep);
#ifdef _XBOX
				ASSERTMSG(!pCaps || cap, "Projectile hit capsules but could not retrieve hit capsule");
				data.m_boneData.Set(0, cap);
				pChar->Reaction_Call(0, data, 0);
			}
		} else {
			if (dmgToApply > 0.0f) {
				TGDamage damage;
				damage.pObject = pObject;
				damage.pObjectAttacker = TGO::GetObject(m_ownerID, false);
				damage.damage = dmgToApply;
				damage.vImpactPoint = coll.m_details.contactPoint;
				damage.vImpactVelocity = impulse;
				damage.m_physicsRep = coll.m_rep;
				TGO::Object_Damage(pObject, damage);
			}
#else
				ASSERTMSG(!pCaps || cap, "Projectile hit capsules but could not retrieve hit capsule");
				data.m_boneData.Set(0, cap);
				pChar->Reaction_Call(0, data, 0);
			}
		} else {
			if (dmgToApply > 0.0f) {
				TGDamage damage;
#endif
#ifdef _XBOX
			TEventParams_ProjImpact params;
			params.typeId = m_templateData->m_TypeId;
			params.impactNormal = coll.m_details.normal;
			params.impactLocation = coll.m_details.contactPoint;
			params.impactSurfaceMaterialId = coll.m_details.m_surfaceMaterialId;
			GCORE_PUSH_TIMER("EventImpact");
			TProjectileManager::GetInstance()->Event_Impact(params);
			GCORE_POP_TIMER();
#else
				damage.pObject = pObject; damage.pObjectAttacker = TGO::GetObject(m_ownerID, false);
				damage.damage = dmgToApply;
				damage.vImpactPoint = coll.m_details.contactPoint;
				damage.vImpactVelocity = impulse;
				damage.m_physicsRep = coll.m_rep;
				TGO::Object_Damage(pObject, damage);
			}
			TEventParams_ProjImpact params;
			params.typeId = m_templateData->m_TypeId;
			params.impactNormal = coll.m_details.normal;
			params.impactLocation = coll.m_details.contactPoint;
			params.impactSurfaceMaterialId = coll.m_details.m_surfaceMaterialId;
			GCORE_PUSH_TIMER("EventImpact");
			TProjectileManager::GetInstance()->Event_Impact(params);
			GCORE_POP_TIMER();
#endif
		}
		dpIgnore.Add(pObject);
	}
	else if (coll.m_pRidigBody)
	{
		int rangeInc = -1;
		TVector distanceVec = coll.m_details.contactPoint - m_spawnPosition;
		for (int i = 0; i < m_templateData->m_RoundInfo.m_RoundRangeData.Length(); i++)
		{
			if (distanceVec.LengthSquared() < m_templateData->m_RoundInfo.m_RoundRangeData[i].m_RangeLimit * m_templateData->m_RoundInfo.m_RoundRangeData[i].m_RangeLimit)
			{
				rangeInc = i;
				break;
			}
		}
		float dmgToApply = 0.0f;
		if (rangeInc != -1)
			dmgToApply = m_templateData->m_RoundInfo.m_RoundRangeData[rangeInc].m_DamageInRange;
		pCaps = rtti_cast<ICharacterCapsules>(pObject);
		if (pCaps)
			pChar = pCaps->m_pOwner;
		else
			pChar = rtti_cast<ICharacter>(pObject);
		int boundIndex = -1;
		float impulseForce = 0.0f;
		if (rangeInc != -1)
			impulseForce = m_templateData->m_RoundInfo.m_RoundRangeData[rangeInc].m_ImpulseInRange;
		TVector impulse = (v2 - v1).Normal() * impulseForce;
		coll.m_pRidigBody->applyLinearImpulse(physics::ToHavokVector(impulse));
	}
	else
	{
		TEventParams_ProjImpact params;
		params.typeId = m_templateData->m_TypeId;
		params.impactNormal = coll.m_details.normal;
		params.impactLocation = coll.m_details.contactPoint;
		params.impactSurfaceMaterialId = coll.m_details.m_surfaceMaterialId;



#ifdef _XBOX
		GCORE_PUSH_TIMER("EventImpact");
		TProjectileManager::GetInstance()->Event_Impact(params);
		GCORE_POP_TIMER();
#else












		GCORE_PUSH_TIMER("EventImpact");
		TProjectileManager::GetInstance()->Event_Impact(params);
		GCORE_POP_TIMER();
#endif
	}
	if (!pObject) {
		physics::TRigidBody* pRigidBody = rtti_cast<physics::TRigidBody>(coll.m_rep);
		if (pRigidBody && pRigidBody->GetProps().m_motionType == physics::TRigidBodyProps::Fixed) {
			if (!m_templateData->m_decalClassId.IsEmpty())
				((IGameDecalManager*)IGameDecalManager::GetSingleton())->CreateDecal(
					m_templateData->m_decalClassId, coll.m_details.contactPoint, coll.m_details.normal,
					coll.m_details.m_surfaceMaterialId, 0, TVector(0.0f, 0.0f, 0.0f));
		}
	}
	Detonate();
	if (m_pFXEvent)
		m_pFXEvent->ProcEvent(TFXEvent(PEM_UNTRIGGER));
	if (pObject == TGO::GetPlayer())
	{
		TRGBA color(0.4f, 1.0f, 0.0f, 0.0f);
		int ticks_fadein = 4;
		int ticks_hold = 4;
		int ticks_fadeout = 4;
	}
	STD_XBOX_ONLY(GCORE_POP_TIMER();)















	STD_PC_ONLY(GCORE_POP_TIMER();)
}
bool TWeaponProjectile::QueryAttackerClassify(TArray<TString>& dList) const // FUNCTION: SHH 0x104c5710 // Awaiting byte comparison for the classifier's array insertion. // FUNCTION: SHH360 0x82500070
{
	dList.Add(m_templateData->m_strName);
	return true;
}
bool TWeaponProjectile::QueryReactionClassify(TArray<TString>& dList) const // FUNCTION: SHH 0x104c5740 // Awaiting byte comparison for the classifier's array insertion. // FUNCTION: SHH360 0x825000a8
{
	dList.Add(m_templateData->m_strName);
	return true;
}
void TWeaponProjectile::Render_Debug() // FUNCTION: SHH 0x104c5770 // FUNCTION: SHH360 0x824faaf8
{}
void TWeaponProjectile::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x104c5780 // FUNCTION: SHH360 0x824fab00
{}
void GetRBBounds(TArray<TMeshBoundInfo::TBound const *>& dBound, const TMeshBoundInfo::TRigidBodySerialized* rigidBody) // FUNCTION: SHH 0x104c5790 // FUNCTION: SHH360 0x824feeb8
{
	for (int i = 0; i < rigidBody->m_boundingBoxes.Length(); i++)
		dBound.Add(&rigidBody->m_boundingBoxes[i]);
	for (int i = 0; i < rigidBody->m_boundingCylinders.Length(); i++)
		dBound.Add(&rigidBody->m_boundingCylinders[i]);
	for (int i = 0; i < rigidBody->m_boundingCapsules.Length(); i++)
		dBound.Add(&rigidBody->m_boundingCapsules[i]);
	for (int i = 0; i < rigidBody->m_boundingSpheres.Length(); i++)
		dBound.Add(&rigidBody->m_boundingSpheres[i]);
	for (int i = 0; i < rigidBody->m_boundingMeshes.Length(); i++)
		dBound.Add(&rigidBody->m_boundingMeshes[i]);
	for (int i = 0; i < rigidBody->m_boundingHulls.Length(); i++)
		dBound.Add(&rigidBody->m_boundingHulls[i]);
}
void TWeaponProjectile::SetData(const TWeaponProjectileTemplate* data, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner) { // FUNCTION: SHH 0x104c5940 // FUNCTION: SHH360 0x824fd288
#ifdef _XBOX
	GCORE_PUSH_TIMER("ProjectileSetData");
	TMatrix4 mOrigin;
	if (pobjOrigin)
	{
		TProjectileManager::GetOrigin(&mOrigin, pobjOrigin, origin);
	}
	else
	{
		mOrigin.Identity();
		mOrigin.rl = origin.offset;



		ASSERT(!origin.m_pAttach && !target.bAngledShot && !(target.bUseDirection && !target.m_bWorldDirection));
#else

	GCORE_PUSH_TIMER("ProjectileSetData");

	TMatrix4 mOrigin;
	if (pobjOrigin)
	{
		TProjectileManager::GetOrigin(&mOrigin, pobjOrigin, origin);
	}
	else
	{
		mOrigin.Identity();
		mOrigin.rl = origin.offset;


		ASSERT(!origin.m_pAttach && !target.bAngledShot && !(target.bUseDirection && !target.m_bWorldDirection));
#endif
	}
	TVector vAxis;
	TProjectileManager::GetAxis(&vAxis, mOrigin, pobjTarget, target);
	m_templateData = data;
	m_spawnPosition = mOrigin.rl;
	m_ownerID = pobjOrigin ? pobjOrigin->GetID() : 0;
	m_characterOwnerID = pobjOwner ? pobjOwner->GetID() : 0;
	m_direction = vAxis;
	m_position = mOrigin.rl;
	m_trailDrawn = false;

	if (origin.m_pAttach)
		m_gunMuzzleMatrix = origin.m_pAttach->GetWorld();
	else
		m_gunMuzzleMatrix = mOrigin;

	ICharacter* pCharOwner = rtti_cast<ICharacter>(pobjOwner);
	m_attackerSequence = pCharOwner ? pCharOwner->pState->GetCurrentSequence() : 0;

	m_physClass = PHYSICS_CLASS_PROJECTILE;
	m_physClassTest = data->m_RoundInfo.m_collisionBehavior ? data->m_RoundInfo.m_collisionBehavior->m_testAgainstFlags : 0x451c;

	bool status = false;
	if (data->m_RoundInfo.m_MeshInfo.m_file.GetFileLen() > 0)
	{
		m_Mesh = new TGMMesh();
		status = m_Mesh->Load(data->m_RoundInfo.m_MeshInfo);
		if (status)
		{
			m_Mesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 1);
			m_Mesh->Update_Base(mOrigin, 0.0f, 1.0f, TVector::ZERO);
		}
	}

	physics::TRigidBody* projectileBody = 0;
	if (data->m_RoundInfo.m_motionBehavior && data->m_RoundInfo.m_motionBehavior->m_Mass != 0.0f)
	{
		if (status)
		{
			TArray<physics::TCollisionRep*> repList;
			physics::TRigidBodyProps props(m_physClass);
			props.m_motionType = physics::TRigidBodyProps::Projectile;
			props.m_userData = this;
			if (m_Mesh->m_pCollisionFileData.IsPtrValid())
			{
				TProjectileManager::GetInstance()->GetPhysics()->LoadPhysicsData(props, m_Mesh->m_pCollisionFileData.GetPtr(), &repList);
			}
			for (int i = 0; i < repList.Length(); i++)
			{
				projectileBody = rtti_cast<physics::TRigidBody>(repList[i]);
				if (projectileBody)
					break;
			}
		}

		if (!projectileBody)
		{
			physics::TShapeCreator* customShape = physics::BeginCustomShape();
			customShape->AddShape(physics::CreateShape(physics::TSphereProps(2.0f), physics::TShapeProps()), TMatrix4::IDENTITY);
			physics::TRigidBodyProps props(m_physClass);
			props.m_motionType = physics::TRigidBodyProps::Projectile;
			projectileBody = physics::collision::CreateRigidBody(TProjectileManager::GetInstance(), props, physics::EndCustomShape(customShape));
		}
	}

	if (projectileBody)
	{
		projectileBody->Disable();
		projectileBody->SetWorldTransform(mOrigin);
		projectileBody->SetLinearVelocity(vAxis * data->m_MuzzleVelocity);
		projectileBody->Enable();
		m_collisionRep = projectileBody;
	}

	if (!data->m_RoundInfo.m_bulletTrailFXName.IsEmpty())
	{
		m_pFXEvent = IFXHandleManager::SpawnHandle(data->m_RoundInfo.m_bulletTrailFXName, 0);
		m_pFXEvent->ProcEvent(TFXEvent(PEM_TRIGGER));
	}

	if (data->m_RoundInfo.m_lightBehavior)
	{
		data->m_RoundInfo.m_lightBehavior->BeginUpdate(this);
	}










#ifdef _XBOX
	GCORE_POP_TIMER();
#else














	GCORE_POP_TIMER();
#endif
}









bool TWeaponProjectile::Tick(float elapsed) // FUNCTION: SHH 0x104c6390 // STUB: SHH360 0x825000e0
{
	if (m_pLight && !m_deleteLight)
		m_pLight->AddToRenderList(TRndScene::GetDefaultWorldListID());
	if (elapsed == 0.0f)
		return true;
	m_templateData->UpdateProjectile(this, elapsed);
	TTimerManager::PushTimer(__FILE__, __LINE__, "Projectile_Tick");
	if (m_templateData->m_RoundInfo.m_lifeTime != 0.0f)
	{
		m_lifetimeElapsedTime += elapsed;
		if (m_lifetimeElapsedTime > m_templateData->m_RoundInfo.m_lifeTime)
		{
			if (m_templateData->m_RoundInfo.m_explosiveBehavior)
				m_templateData->m_RoundInfo.m_explosiveBehavior->BeginUpdate(this);
			m_bDeleteMe = true;







			TTimerManager::PopTimer(__FILE__, __LINE__);
			return true;
		}
	}
	int maxRangeInc = m_templateData->m_RoundInfo.m_RoundRangeData.Length();
	float maxDist = 0.0f;
	TMatrix4 worldMatrix;
	if (m_collisionRep)
	{
		worldMatrix = m_collisionRep->GetWorldTransform();
		m_position = worldMatrix.rl;
		m_direction = worldMatrix.rz;
	}
	else
	{
		worldMatrix.rz = m_direction;
		worldMatrix.rx = TVector::UNITY % m_direction;
		worldMatrix.rx.Normalize();
		worldMatrix.ry = worldMatrix.rz % worldMatrix.rx;
		worldMatrix.ry.Normalize();
		worldMatrix.rl = m_position;
	}
	TVector distanceVec;
	distanceVec = worldMatrix.rl - m_spawnPosition;
	if (maxRangeInc != 0)
	{
		--maxRangeInc;
		maxDist = m_templateData->m_RoundInfo.m_RoundRangeData[maxRangeInc].m_RangeLimit;
		if (distanceVec.LengthSquared() + 0.01f >= maxDist * maxDist)
		{
			m_bDeleteMe = true;
			Detonate();


















			TTimerManager::PopTimer(__FILE__, __LINE__);
			return true;
		}
	}
	else
	{
		Warning(WARNING_Programming, TString("Potential Error, no range information exists for %s", *m_templateData->m_strName));
		maxDist = 70.0f;
		if (distanceVec.LengthSquared() + 0.01f >= maxDist * maxDist)
		{
			m_bDeleteMe = true;
			Detonate();



			TTimerManager::PopTimer(__FILE__, __LINE__);
			return true;
		}
	}
	if (m_numObjectsHit >= m_templateData->m_RoundInfo.m_maxNumCanHit)
	{
		m_bDeleteMe = true;



		TTimerManager::PopTimer(__FILE__, __LINE__);
		return true;
	}
	TMatrix4 fxLocation;
	fxLocation = m_gunMuzzleMatrix;
	fxLocation.rl = fxLocation.rl + fxLocation.rz * (distanceVec ^ fxLocation.rz);
	if (m_pFXEvent && m_pFXEvent->IsActive())
		m_pFXEvent->UpdatePosition(fxLocation);
	if (m_pLight)
		m_pLight->SetMatrix(fxLocation);
	if (!m_templateData->m_RoundInfo.m_motionBehavior || m_templateData->m_RoundInfo.m_motionBehavior->m_Mass == 0.0f)
	{
		TVector origPosition = m_position;
		TArray<physics::tests::TWorldTraceOutput> coll;
		TArray<IObject*> dpObjectsHit;
		TVector v2;
		TArray<IObject*> dpIgnore;
		ICharacter* pChar = 0;
		TVector v1; v1 = m_position;
		if (m_templateData->m_MuzzleVelocity != 0.0f)
		{
			v2 = m_position + m_direction * m_templateData->m_MuzzleVelocity * elapsed;
		}
		else
		{
			v2 = m_spawnPosition + m_direction * (maxDist + 5.0f);
		}
		IObject* pOwner = TGO::GetObject(m_ownerID, false);
		if (m_characterOwnerID)
			pChar = rtti_cast<ICharacter>(TGO::GetObject(m_characterOwnerID, false));
		else
			pChar = rtti_cast<ICharacter>(pOwner);
		if (pChar)
		{
			dpIgnore.Add(pChar);
			dpIgnore.Add(pChar->pCapsules);
		}
		if (pOwner)
		{
			dpIgnore.Add(pOwner);
		}
		int maxCanHit = m_templateData->m_RoundInfo.m_maxNumCanHit;
		while (maxCanHit != 0)
		{
			int lSubHandleIndex = -1;
			bool bCollision = false;
			float radius = m_templateData->m_RoundInfo.m_collisionBehavior->m_collisionRadius;
			bCollision = TGO::ProjectileLineTrace(coll, v1, v2, radius, m_physClassTest, &dpObjectsHit, &dpIgnore);
			if (IStandard->base.pIF->pDynamicParams->drawPhysics)
			{
				TRnd3DPrim::Sphere(v1, radius, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), 8, 8, true, false, -1);
				TRnd3DPrim::Sphere(v2, radius, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 8, 8, true, false, -1);
				TRnd3DPrim::Line(v1, v2, 1.0f, bCollision ? TRGBA(1.0f, 1.0f, 0.0f, 0.0f) : TRGBA(1.0f, 0.0f, 1.0f, 0.0f), false, -1);
			}
			if (bCollision)
			{
			}
			else
			{
				m_position = v2;
			}
			TAIDB_StimulusRecord* pDBGunshotStimulus = TAIDatabaseMgr::GetInstance()->GetStimulusRecord(static_cast<EAIStimulusType>(2));
			float fExpirationTime = pDBGunshotStimulus ? pDBGunshotStimulus->fDuration : 2.0f;
			if (pChar && (TGO::GetPlayer() == pChar || (TAITools::GetElapsedTime() - fExpirationTime) > pChar->GetAI()->GetBrain()->Get_LastFireTime()))
			{
				if (bCollision)
					BroadcastAILineEvent(v1, coll[0].m_details.contactPoint);
				else
					BroadcastAILineEvent(v1, v2);
				pChar->GetAI()->GetBrain()->Set_LastFireTime(TAITools::GetElapsedTime());
			}
			if (bCollision)
			{
				IObject* pObject = 0;
				int i = 0;
				for (int numObjectsHit = coll.Length(); i < numObjectsHit; ++i)
				{
					if (coll[i].m_hitObject && StrICmp(coll[i].m_hitObject->GetTypeName(), "IWaterRippleTrigger") == 0)
					{
						TGDamage damage;
						damage.pObject = coll[i].m_hitObject;
						damage.pObjectAttacker = TGO::GetObject(m_ownerID, false);
						damage.damage = 0.0f;
						damage.vImpactPoint = coll[i].m_details.contactPoint;
						damage.vImpactVelocity = TVector(0.0f, 1.0f, 0.0f);
						damage.m_physicsRep = coll[i].m_rep;
						TGO::Object_Damage(coll[i].m_hitObject, damage);
					}
					else
					{
						pObject = coll[i].m_hitObject;
						break;
					}
				}
				if (i < coll.Length())
				{
					TProjectileManager::GetInstance()->SetCollidingProjectileTemplate(m_templateData);
					m_collisionPoint = coll[i].m_details.contactPoint;
					OnHitSomething(v1, v2, coll[i], pObject, dpIgnore, elapsed);
					TProjectileManager::GetInstance()->SetCollidingProjectileTemplate(0);
					TProjectileManager::GetInstance()->SetCollidingObject(0);
					v1 = coll[i].m_details.contactPoint;
					--maxCanHit;
					++m_numObjectsHit;
				}
				else
				{
					m_position = v2;
					maxCanHit = 0;
					break;
				}
			}
			else
			{
				TVector location = v1 - m_spawnPosition;
				location = m_gunMuzzleMatrix.rl + m_gunMuzzleMatrix.rz * (location ^ m_gunMuzzleMatrix.rz);
				if (m_templateData->m_RoundInfo.m_TracerRate > 0.0f)
					UpdateTracerTrail(location, v2);
				m_position = v2;
				maxCanHit = 0;
				break;
			}
		}
		m_position = v2;
		if (((m_characterOwnerID && TGO::GetObject(m_characterOwnerID, false) != TGO::GetPlayer()) || (!m_characterOwnerID && TGO::GetObject(m_ownerID, false) != TGO::GetPlayer())) && m_templateData->m_RoundInfo.m_TracerRate > 0.0f)
		{
			UpdateTracerTrail(m_gunMuzzleMatrix.rl, fxLocation.rl);
		}
	}
	if (m_Mesh)
	{
		m_Mesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 1);
		m_Mesh->Update_Base(worldMatrix, elapsed, 1.0f, TVector::ZERO);
	}






























































































































	TTimerManager::PopTimer(__FILE__, __LINE__);
	return true;
}









TRoundTemplate::TRoundTemplate() // FUNCTION: SHH 0x104c8030 // FUNCTION: SHH360 0x824fd868
	: m_lifeTime(0.0f), m_maxNumCanHit(1), m_RoundDamageType(0), m_motionBehavior(0), m_bHasHoming(false), m_homingBehavior(0), m_bHasStick(false), m_stickBehavior(0), m_bHasExplosive(false), m_explosiveBehavior(0)
	, m_bHasCollision(false), m_collisionBehavior(0), m_bHasGrow(false), m_growBehavior(0), m_bHasLight(false), m_lightBehavior(0), m_TracerRate(0.0f), m_tracerWidth(1.0f), m_tracerLifetime(0.4f), m_tracerTexLength(30.0f)
	, m_tracerNumSegments(5.0f), m_tracerBaseAlphaMax(1.0f), m_tracerBaseAlphaMin(0.0f), m_traceFromActualPos(false)
{ m_MeshInfo.m_file.Set(""); }
TRoundTemplate::~TRoundTemplate() // FUNCTION: SHH 0x104c8210 // FUNCTION: SHH360 0x824fd9a8
{

	delete m_Mesh;
	m_Mesh = 0;

	delete m_motionBehavior;
	m_motionBehavior = 0;

	delete m_homingBehavior;
	m_homingBehavior = 0;

	delete m_stickBehavior;
	m_stickBehavior = 0;

	delete m_explosiveBehavior;
	m_explosiveBehavior = 0;

	delete m_collisionBehavior;
	m_collisionBehavior = 0;

	delete m_growBehavior;
	m_growBehavior = 0;

	delete m_lightBehavior;
	m_lightBehavior = 0;
}

bool TRoundTemplate::PreCache() // FUNCTION: SHH 0x104c8400 // FUNCTION: SHH360 0x824fbeb8
{
	if (m_MeshInfo.m_file.GetFileLen() > 0)
	{
		m_Mesh = new TGMMesh();
		m_Mesh->Load(m_MeshInfo);
	}
	if (!m_bulletTrailFXName.IsEmpty())
		IFXHandleManager::PreCacheEffect(m_bulletTrailFXName);
	if (m_tracerTexture.Length())
	{
		TResource<TRndTexture> tex = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_tracerTexture, true);
		if (!tex.IsPtrValid())
		{
			Warning(WARNING_FXArt, TString("couldn't precache texture %s for bullet tracer effect", *m_tracerTexture));
		}
	}
	if (m_explosiveBehavior)
		m_explosiveBehavior->PreCache();
	return true;
}

void TRoundTemplate::UpdateProjectile(TWeaponProjectile* proj, float elapsed) const // FUNCTION: SHH 0x104c8620 // FUNCTION: SHH360 0x824ff230
{
















	if (m_motionBehavior)
		m_motionBehavior->UpdateProjectile(proj, elapsed);
	if (m_homingBehavior)
		m_homingBehavior->UpdateProjectile(proj, elapsed);
	if (m_stickBehavior)
		m_stickBehavior->UpdateProjectile(proj, elapsed);
	if (m_explosiveBehavior)
		m_explosiveBehavior->UpdateProjectile(proj, elapsed);
	if (m_collisionBehavior)
		m_collisionBehavior->UpdateProjectile(proj, elapsed);
	if (m_growBehavior)
		m_growBehavior->UpdateProjectile(proj, elapsed);
	if (m_lightBehavior)
		m_lightBehavior->UpdateProjectile(proj, elapsed);
}














void TRoundTemplate::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104c8720 // FUNCTION: SHH360 0x825034d8
{
	f.XML_Attr("Mesh", meshFile);
	if (f.XML_IsReading())
	{
		m_MeshInfo.m_file.Set(meshFile);
	}

	f.XML_Attr("DamageType", m_RoundDamageType);
	f.XML_Attr("TracerRate", m_TracerRate);
	f.XML_Attr("TracerLifetime", m_tracerLifetime);
	f.XML_Attr("TracerTexture", m_tracerTexture);
	f.XML_Attr("TracerWidth", m_tracerWidth);
	f.XML_Attr("TracerTexLength", m_tracerTexLength);
	f.XML_Attr("TracerNumSegments", m_tracerNumSegments);
	f.XML_Attr("TracerBaseAlphaMax", m_tracerBaseAlphaMax);
	f.XML_Attr("TracerBaseAlphaMin", m_tracerBaseAlphaMin);
	f.XML_Attr("TraceFromActualPos", m_traceFromActualPos);
	f.XML_Attr("Lifetime", m_lifeTime);
	f.XML_ElementList("RangeInformation", m_RoundRangeData);
	f.XML_Attr("TrailFX", m_bulletTrailFXName);

	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasMotion", m_bHasMotion);
			if (m_bHasMotion)
			{
				m_motionBehavior = new TRoundBehaviorMotion();
				f.XML_Element("MotionInfo", *m_motionBehavior);
			}
		}
		else if (f.XML_ChildValueExists("MotionInfo"))
		{
			f.XML_Attr("HasMotion", m_bHasMotion);
			m_bHasMotion = true;
			m_motionBehavior = new TRoundBehaviorMotion();
			f.XML_Element("MotionInfo", *m_motionBehavior);
		}
	}
	else
	{
		if (m_motionBehavior)
		{
			m_bHasMotion = true;
			f.XML_Attr("HasMotion", m_bHasMotion);
			m_motionBehavior->XML_Serialize(f);
		}
		else
		{
			m_bHasMotion = false;
			f.XML_Attr("HasMotion", m_bHasMotion);
		}
	}

	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasHoming", m_bHasHoming);
			if (m_bHasHoming)
			{
				m_homingBehavior = new TRoundBehaviorHoming();
				f.XML_Element("HomingInfo", *m_homingBehavior);
			}
		}
		else if (f.XML_ChildValueExists("HomingInfo"))
		{
			f.XML_Attr("HasHoming", m_bHasHoming);
			m_bHasHoming = true;
			m_homingBehavior = new TRoundBehaviorHoming();
			f.XML_Element("HomingInfo", *m_homingBehavior);
		}
	}
	else
	{
		if (m_homingBehavior)
		{
			m_bHasHoming = true;
			f.XML_Attr("HasHoming", m_bHasHoming);
			m_homingBehavior->XML_Serialize(f);
		}
		else
		{
			m_bHasHoming = false;
			f.XML_Attr("HasHoming", m_bHasHoming);
		}
	}

	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasExplosive", m_bHasExplosive);
			if (m_bHasExplosive)
			{
				m_explosiveBehavior = new TRoundBehaviorExplosive();
				f.XML_Element("ExplosiveInfo", *m_explosiveBehavior);
			}
		}
		else if (f.XML_ChildValueExists("ExplosiveInfo"))
		{
			f.XML_Attr("HasExplosive", m_bHasExplosive);
			m_bHasExplosive = true;
			m_explosiveBehavior = new TRoundBehaviorExplosive();
			f.XML_Element("ExplosiveInfo", *m_explosiveBehavior);
		}
	}
	else
	{
		if (m_explosiveBehavior)
		{
			m_bHasExplosive = true;
			f.XML_Attr("HasExplosive", m_bHasExplosive);
			m_explosiveBehavior->XML_Serialize(f);
		}
		else
		{
			m_bHasExplosive = false;
			f.XML_Attr("HasExplosive", m_bHasExplosive);
		}
	}

	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasCollision", m_bHasCollision);
			if (m_bHasCollision)
			{
				m_collisionBehavior = new TRoundBehaviorCollision();
				f.XML_Element("CollisionInfo", *m_collisionBehavior);
			}
		}
		else if (f.XML_ChildValueExists("CollisionInfo"))
		{
			f.XML_Attr("HasCollision", m_bHasCollision);
			m_bHasCollision = true;
			m_collisionBehavior = new TRoundBehaviorCollision();
			f.XML_Element("CollisionInfo", *m_collisionBehavior);
		}
	}
	else
	{
		if (m_collisionBehavior)
		{
			m_bHasCollision = true;
			f.XML_Attr("HasCollision", m_bHasCollision);
			m_collisionBehavior->XML_Serialize(f);
		}
		else
		{
			m_bHasCollision = false;
			f.XML_Attr("HasCollision", m_bHasCollision);
		}
	}

	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasGrow", m_bHasGrow);
			if (m_bHasGrow)
			{
				m_growBehavior = new TRoundBehaviorGrow();
				f.XML_Element("GrowInfo", *m_growBehavior);
			}
		}
		else if (f.XML_ChildValueExists("GrowInfo"))
		{
			f.XML_Attr("HasGrow", m_bHasGrow);
			m_bHasGrow = true;
			m_growBehavior = new TRoundBehaviorGrow();
			f.XML_Element("GrowInfo", *m_growBehavior);
		}
	}
	else
	{
		if (m_growBehavior)
		{
			m_bHasGrow = true;
			f.XML_Attr("HasGrow", m_bHasGrow);
			m_growBehavior->XML_Serialize(f);
		}
		else
		{
			m_bHasGrow = false;
			f.XML_Attr("HasGrow", m_bHasGrow);
		}
	}

	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasLight", m_bHasLight);
			if (m_bHasLight)
			{
				m_lightBehavior = new TRoundBehaviorLight;
				f.XML_Element("LightInfo", *m_lightBehavior);
			}
		}
		else if (f.XML_ChildValueExists("LightInfo"))
		{
			f.XML_Attr("HasLight", m_bHasLight);
			m_bHasLight = true;
			m_lightBehavior = new TRoundBehaviorLight;
			f.XML_Element("LightInfo", *m_lightBehavior);
		}
	}
	else
	{
		if (m_lightBehavior)
		{
			m_bHasLight = true;
			f.XML_Attr("HasLight", m_bHasLight);
			m_lightBehavior->XML_Serialize(f);
		}
		else
		{
			m_bHasLight = false;
			f.XML_Attr("HasLight", m_bHasLight);
		}
	}
}





















void TRoundRangeInformation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104c96e0 // The XML attribute helpers reserve less stack space than retail. // FUNCTION: SHH360 0x82500e70
{
	f.XML_Attr("RangeLimit", m_RangeLimit);
	f.XML_Attr("DamageInRange", m_DamageInRange);
	f.XML_Attr("ImpulseInRange", m_ImpulseInRange);
}







void TAreaInformation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104c9730 // The XML attribute helpers reserve less stack space than retail. // FUNCTION: SHH360 0x82500ee0
{
	f.XML_Attr("Damage", m_Damage);
	f.XML_Attr("DamageType", m_DamageType);
	f.XML_Attr("Radius", m_Radius);
	f.XML_Attr("RadiusFalloff", m_RadiusFalloff);
	f.XML_Attr("FalloffMinDamage", m_FalloffMinDamage);
	f.XML_Attr("Duration", m_Duration);
	f.XML_Attr("ExplosionFX", m_Explosion);
	f.XML_Attr("ShakeScreen", m_ShakeScreen);
	f.XML_Attr("Sound", m_SoundName);
	f.XML_Attr("Force", m_Force);
	f.XML_Attr("Opacity", m_Opacity);
}

void TRoundBehaviorLight::BeginUpdate(TWeaponProjectile* proj) // FUNCTION: SHH 0x104c9820 // FUNCTION: SHH360 0x824fab58
{
	if (!proj->GetLight())
	{
		proj->SetLight(new TRndPixelLight());
	}
	float fade = 1.0f;
	if (m_lightFadeInTime > 0.0f)
		fade = 0.0f;
	proj->GetLight()->SetColor(m_lightColor * m_lightIntensity * fade);
	proj->GetLight()->SetRange(m_lightRange);
}











void TRoundBehaviorLight::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104c9aa0 // FUNCTION: SHH360 0x824facc8
{
	if (proj->GetLightFadeUp())
	{
		if (proj->GetLightFadeElapsed() < m_lightFadeInTime)
		{
			proj->SetLightFadeElapsed(proj->GetLightFadeElapsed() + elapsed);
		}
		else if (proj->GetLightFadeElapsed() >= m_lightFadeInTime)
		{
			if (proj->GetLightLifetimeElapsed() < m_lightLifetime)
			{
				proj->SetLightLifetimeElapsed(proj->GetLightLifetimeElapsed() + elapsed);
			}
			else if (m_lightLifetime > 0.0f && proj->GetLightLifetimeElapsed() >= m_lightLifetime)
			{
				proj->SetLightFadeUp(false);
				proj->SetLightFadeElapsed(0.0f);
			}
		}
		float intensity = m_lightIntensity * MathMin(proj->GetLightFadeElapsed() / m_lightFadeInTime, 1.0f);
		if (proj->GetLight())
		{
			proj->GetLight()->SetColor(m_lightColor * intensity);
		}
	}
	else
	{
		if (proj->GetLightFadeElapsed() < m_lightFadeOutTime)
		{
			proj->SetLightFadeElapsed(proj->GetLightFadeElapsed() + elapsed);
			float intensity = m_lightIntensity * (1.0f - MathMin(proj->GetLightFadeElapsed() / m_lightFadeOutTime, 1.0f));
			if (proj->GetLight())
			{
				proj->GetLight()->SetColor(m_lightColor * intensity);
			}
		}
		else if (proj->GetLight())
		{
			if (!proj->GetDeleteLight())
			{
				proj->SetDeleteLight(true);
			}
			else
			{
				proj->GetLight()->MarkForDeletion();
				proj->SetLight(0);
			}
		}
	}
}








void TRoundBehaviorLight::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104c9f80 // The XML attribute helpers reserve less stack space than retail. // FUNCTION: SHH360 0x82500ff0
{
	f.XML_Attr("Lifetime", m_lightLifetime);
	f.XML_Attr("Range", m_lightRange);
	f.XML_Attr("Intensity", m_lightIntensity);
	f.XML_Attr("FadeInTime", m_lightFadeInTime);
	f.XML_Attr("FadeOutTime", m_lightFadeOutTime);
	f.XML_Attr("ColorR", m_lightColor.r);
	f.XML_Attr("ColorG", m_lightColor.g);
	f.XML_Attr("ColorB", m_lightColor.b);
}








TRoundBehaviorExplosive::TRoundBehaviorExplosive() // FUNCTION: SHH 0x104ca030 // FUNCTION: SHH360 0x824faee8
	: triggertype(0)
{
}













void TRoundBehaviorExplosive::BeginUpdate(TWeaponProjectile* proj) // FUNCTION: SHH 0x104ca090 // FUNCTION: SHH360 0x824fdfa8
{
	if (proj->m_bDeleteMe)
		return;
	IExplosion* pExplosion = static_cast<IExplosion*>(TGO::Object_SpawnBegin(IExplosion::GetClassScriptDef()));
	if (pExplosion)
	{
		TExplosionProperties explosionProps;
		const TAreaInformation& blastInfo = proj->GetData()->m_RoundInfo.m_explosiveBehavior->m_PrimaryBlast;
		explosionProps.m_fxID = blastInfo.m_Explosion;
		explosionProps.mSound.Init(IExplosion::GetClassScriptDef(), *blastInfo.m_SoundName);
		explosionProps.m_startRadius = blastInfo.m_Radius;
		explosionProps.m_endRadius = blastInfo.m_RadiusFalloff + blastInfo.m_Radius;
		explosionProps.m_explosionForce = blastInfo.m_Force;
		explosionProps.m_maxDamage = blastInfo.m_Damage;
		explosionProps.m_minDamage = blastInfo.m_FalloffMinDamage;
		explosionProps.m_lifetime = blastInfo.m_Duration;
		explosionProps.m_explodeOnce = true;
		explosionProps.m_hitReactingCharacters = true;
		explosionProps.m_attenuateDamage = true;
		explosionProps.m_attenuateForce = false;
		pExplosion->m_props = explosionProps;
		pExplosion->OnlyCauseDamageTo(0);
		if (TGO::Object_SpawnEnd(pExplosion, 0, m4Identity, true))
		{
			TMatrix4 world(true);
			world.rl = proj->GetPosition();
			pExplosion->Mtx_SetWorld(world, true);
			pExplosion->Trigger();
			if (blastInfo.m_ShakeScreen)
			{
				IScreenShake* newShake = static_cast<IScreenShake*>(TGO::Object_Spawn(IScreenShake::GetClassScriptDef(), 0, world));
				if (newShake)
				{
					float dist = (TVector(world.rl) - TGO::GetCamera()->Mtx_GetPosition()).Length();
					if (dist <= 1000.0f)
					{
						newShake->m_fDuration = 0.3f;
						newShake->m_fMagnitude = (1.0f - dist / 1000.0f) * 9.0f;
						newShake->m_fRadius = 1200.0f;
						newShake->m_fFallOff = 0.5f;
						newShake->m_bSpawnedDynamically = true;
						newShake->m_bRumble = false;
						newShake->m_bUseDirectionBias = false;
						newShake->m_directionBias.Zero();
						newShake->m_directionMagnitude.Zero();
						newShake->m_directionBiasRotation = *world.Get_Matrix3();
					}
				}
			}
		}
	}
	proj->SetExplosiveArmed(false);
	proj->DeleteNextTick();
}













bool TRoundBehaviorExplosive::PreCache() // FUNCTION: SHH 0x104ca580 // FUNCTION: SHH360 0x824faf30
{
	if (!m_PrimaryBlast.m_Explosion.IsEmpty())

		IFXHandleManager::PreCacheEffect(m_PrimaryBlast.m_Explosion);


	if (!m_SecondaryBlast.m_Explosion.IsEmpty())

		IFXHandleManager::PreCacheEffect(m_SecondaryBlast.m_Explosion);

	return true;
}

void TRoundBehaviorExplosive::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104ca620 // FUNCTION: SHH360 0x824fe258
{
	TMatrix4 world(true);
	switch (m_ExplosionTriggerType)
	{
	case EXPLOSION_TRIGGER_CONTACT:
		if (!proj->GetExplosiveArmed())
		{
			TVector distVec = world.rl - proj->GetSpawnPosition();
			if (distVec.LengthSquared() > m_ExplosionTriggerParameter.m_ExplosionMinDistArmed)
				proj->SetExplosiveArmed(true);
		}
		break;
	case EXPLOSION_TRIGGER_TIMER:
		if (proj->GetLifeTimeElapsed() > m_ExplosionTriggerParameter.m_ExplosionFuseTime)
			BeginUpdate(proj);
		break;
	case EXPLOSION_TRIGGER_PROXIMITY:
		if (!proj->GetProximityArmed())
		{
			if (proj->GetLifeTimeElapsed() > m_placeDelayArmTime)
				proj->SetProximityArmed(true);
		}
		if (proj->GetProximityArmed())
		{
			TProximity proxy(world.rl, m_ExplosionTriggerParameter.m_ExplosionProximitySensorDistance);
			TArray<IObject*> listOObjects;
			TGO::List_GetNearObject(listOObjects, proxy, ICharacter::GetClassScriptDef(), true, -1, false);
			if (!listOObjects.IsEmpty())
				BeginUpdate(proj);
		}
		break;
	}
}






























void TRoundBehaviorExplosive::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104ca8d0 // FUNCTION: SHH360 0x82503020
{




	f.XML_EnumAttr("ExplosionTriggerType", triggertype, ExplosionTriggerTypeStrings);
	if (f.XML_IsReading())
		m_ExplosionTriggerType = (eExplosionTriggerType)triggertype;
	f.XML_Attr("FuseTime", m_ExplosionTriggerParameter.m_ExplosionFuseTime);
	f.XML_Attr("MinDistanceArmed", m_ExplosionTriggerParameter.m_ExplosionMinDistArmed);
	f.XML_Attr("ProxySensorDist", m_ExplosionTriggerParameter.m_ExplosionProximitySensorDistance);
	f.XML_Attr("PlaceDelayArmTime", m_placeDelayArmTime);
	f.XML_Element("PrimaryBlast", m_PrimaryBlast);
	f.XML_Element("SecondaryBlast", m_SecondaryBlast);
	if (f.XML_IsReading())
	{
		if (f.XML_ChildValueExists("LightInfo"))
		{
			m_LightInfo = new TRoundBehaviorLight;
			f.XML_Element("LightInfo", *m_LightInfo);
		}
	}
	else if (m_LightInfo)
	{
		m_LightInfo->XML_Serialize(f);
	}
}










void TRoundBehaviorMotion::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104caaa0 // FUNCTION: SHH360 0x824fafc8
{

}

void TRoundBehaviorMotion::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104caab0 // The XML attribute helpers reserve less stack space than retail. // FUNCTION: SHH360 0x825010c8
{
	f.XML_Attr("GravityScale", m_GravityScale);
	f.XML_Attr("Mass", m_Mass);
	f.XML_Attr("CtrlAcceleration", m_controlAcceleration);
	f.XML_Attr("CtrlDeceleration", m_controlDeceleration);
	f.XML_Attr("CtrlMaxTurn", m_controlMaxTurn);
	f.XML_Attr("SelfPropelledAccel", m_SelfPropelledAcceleration);
	f.XML_Attr("MinSpeed", m_MinSpeed);
	f.XML_Attr("MaxSpeed", m_MaxSpeed);
	f.XML_Attr("StartSpeed", m_StartSpeed);
}







void TRoundBehaviorStick::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104cab70 // FUNCTION: SHH360 0x824fafd0
{

}

void TRoundBehaviorStick::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104cab80 // FUNCTION: SHH360 0x824fafd8
{
}







void TRoundBehaviorHoming::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104cab90 // FUNCTION: SHH360 0x824fafe0
{





}

void TRoundBehaviorHoming::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104caba0 // The XML attribute helpers reserve less stack space than retail. // FUNCTION: SHH360 0x825011b0
{
	f.XML_Attr("MaxHomingAngle", m_MaxHomingAngle);
	f.XML_Attr("MaxTurningSpeed", m_MaxTurningSpeed);
	f.XML_Attr("MaxTrackDistance", m_MaxTrackDistance);
}







void TRoundBehaviorGrow::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104cabf0 // FUNCTION: SHH360 0x824fafe8
{



}

void TRoundBehaviorGrow::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104cac00 // The XML attribute helpers reserve less stack space than retail. // FUNCTION: SHH360 0x82501220
{
	f.XML_Attr("GrowTime", m_growTime);
	f.XML_Attr("StartScale", m_startScale);
	f.XML_Attr("FinalScale", m_finalScale);
}











TRoundBehaviorCollision::TRoundBehaviorCollision() // FUNCTION: SHH 0x104cac50 // FUNCTION: SHH360 0x824faff0
	: hitObjects(false), hitScene(false), hitPickups(false)
	, hitProjectiles(false), hitCharacters(false), hitGenericBounds(false)
	, m_testAgainstFlags(1U << PHYSICS_CLASS_PROJECTILEBLOCKER), m_collisionRadius(0.0f)
{
}


void TRoundBehaviorCollision::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104cacb0 // FUNCTION: SHH360 0x824fb028
{

}

void TRoundBehaviorCollision::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104cacc0 // FUNCTION: SHH360 0x82501290
{















	f.XML_Attr("HitScene", hitScene);
	f.XML_Attr("HitObjects", hitObjects);
	f.XML_Attr("HitCharacters", hitCharacters);
	f.XML_Attr("HitPickups", hitPickups);
	f.XML_Attr("HitProjectiles", hitProjectiles);
	f.XML_Attr("Radius", m_collisionRadius);

	if (f.XML_IsReading())
	{
		if (hitScene)
			m_testAgainstFlags |= 1 << PHYSICS_CLASS_SCENE;
		if (hitCharacters)
			m_testAgainstFlags |= 1 << PHYSICS_CLASS_DEFENSIVECAPSULE;
		if (hitProjectiles)
			m_testAgainstFlags |= 1 << PHYSICS_CLASS_PROJECTILE;
		if (hitObjects)
			m_testAgainstFlags |= (1 << PHYSICS_CLASS_KEYFRAMED) | (1 << PHYSICS_CLASS_DYNAMIC) | (1 << PHYSICS_CLASS_PROJECTILEBLOCKER) | (1 << PHYSICS_CLASS_RAGDOLL);
	}



	f.XML_Attr("HitOnlyPlayer", m_hitPlayerOnly);
	f.XML_Attr("HitReactingChar", m_hitReactingCharacters);
	f.XML_Attr("CauseReactOnReacting", m_causeReactionOnReactingCharacters);
}

INSTANCE_IMPLEMENT(IBulletTracerStripFX, IStripFX) // FUNCTION: SHH 0x104cae20 // FUNCTION: SHH 0x104cae30 // FUNCTION: SHH 0x104cae40 // FUNCTION: SHH 0x104cae50 // FUNCTION: SHH 0x104cae60 // FUNCTION: SHH360 0x824fb038 // FUNCTION: SHH360 0x824fb048 // FUNCTION: SHH360 0x824fb058 // FUNCTION: SHH360 0x824fb060 // FUNCTION: SHH360 0x824fb070
bool IBulletTracerStripFX::Init() // FUNCTION: SHH 0x104caea0 // FUNCTION: SHH360 0x824fc030
{
	m_pTemplate = (TResource<TFXStripTemplate>&)m_props;
	m_pInstance = m_props->CreateInstance(m_pTemplate);

	if (!IStripFX::Init())
		return false;
	return true;
}
void IBulletTracerStripFX::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104caf10 // FUNCTION: SHH360 0x824fb0a0
{
	IStripFX::Tick(params);
	if (!m_pInstance->IsActive())
	{
		TGO::Object_Delete(this);
	}
}
// FUNCTION: SHH 0x104d2e00 ??_GIBulletTracerStripFX@@UAEPAXI@Z
// FUNCTION: SHH 0x104cd590 ??1TRoundBehaviorExplosive@@QAE@XZ // FUNCTION: SHH360 0x824fbe60
// FUNCTION: SHH 0x104cd2b0 ??0TProjectileInfo@@QAE@ABU0@@Z // FUNCTION: SHH360 0x824fbbc0


// FUNCTION: SHH 0x104ce080 ??1?$TArray@UTStripFXSineWave@@@@UAE@XZ // FUNCTION: SHH360 0x824fca18
// FUNCTION: SHH 0x104ce190 ?OnHeapSwitch@?$TArray@UTStripFXSineWave@@@@UAEXXZ // FUNCTION: SHH360 0x824fca90
// FUNCTION: SHH 0x104ce1d0 ?OnHeapReset@?$TArray@UTStripFXSineWave@@@@UAEXXZ // FUNCTION: SHH360 0x824fcab0
// FUNCTION: SHH 0x104ce2b0 ??1?$TArray@U?$TResource@UTRndTexture@@@@@@UAE@XZ // FUNCTION: SHH360 0x824fcb18
// FUNCTION: SHH 0x104ce3c0 ?OnHeapSwitch@?$TArray@U?$TResource@UTRndTexture@@@@@@UAEXXZ // FUNCTION: SHH360 0x824fcb90
// FUNCTION: SHH 0x104ce400 ?OnHeapReset@?$TArray@U?$TResource@UTRndTexture@@@@@@UAEXXZ // FUNCTION: SHH360 0x824fcbb0
// FUNCTION: SHH 0x104ceb00 ?Add@?$TArray@PBUTBound@TMeshBoundInfo@@@@QAEHABQBUTBound@TMeshBoundInfo@@@Z // FUNCTION: SHH360 0x824fe3c8
// FUNCTION: SHH 0x104cec60 ??0?$TArray@PAUTCollisionRep@physics@@@@QAE@XZ // FUNCTION: SHH360 0x824fb488
// FUNCTION: SHH 0x104cece0 ??1?$TArray@PAUTCollisionRep@physics@@@@UAE@XZ // FUNCTION: SHH360 0x824fcdd8
// FUNCTION: SHH 0x104cedd0 ?OnHeapSwitch@?$TArray@PAUTCollisionRep@physics@@@@UAEXXZ // FUNCTION: SHH360 0x824fb4e0
// FUNCTION: SHH 0x104cee10 ?OnHeapReset@?$TArray@PAUTCollisionRep@physics@@@@UAEXXZ // FUNCTION: SHH360 0x824fce50
// FUNCTION: SHH 0x104cf990 ??_E?$TArray@UTStripFXSineWave@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824fceb8
// FUNCTION: SHH 0x104cf9d0 ??_E?$TArray@U?$TResource@UTRndTexture@@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824fcf08
// FUNCTION: SHH 0x104cfad0 ?At@?$TArray@UTSphere@TMeshBoundInfo@@@@QBEABUTSphere@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x824fb518
// FUNCTION: SHH 0x104cfbc0 ?At@?$TArray@UTCylinder@TMeshBoundInfo@@@@QBEABUTCylinder@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x824fb5a0
// FUNCTION: SHH 0x104cfcb0 ?At@?$TArray@UTBox@TMeshBoundInfo@@@@QBEABUTBox@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x824fb628
// FUNCTION: SHH 0x104cfda0 ?At@?$TArray@UTCapsule@TMeshBoundInfo@@@@QBEABUTCapsule@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x824fb6b8
// FUNCTION: SHH 0x104cfe90 ?At@?$TArray@UTMesh@TMeshBoundInfo@@@@QBEABUTMesh@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x824fb748
// FUNCTION: SHH 0x104cff90 ?At@?$TArray@UTHull@TMeshBoundInfo@@@@QBEABUTHull@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x824fb7d8
// FUNCTION: SHH 0x104d0410 ?Expand@?$TArray@PBUTBound@TMeshBoundInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x824fda98
// FUNCTION: SHH 0x104d04b0 ?MoveToNewBuffer@?$TArray@PBUTBound@TMeshBoundInfo@@@@AAEXXZ // FUNCTION: SHH360 0x824fd048
// FUNCTION: SHH 0x104d0560 ?At@?$TArray@PAUTCollisionRep@physics@@@@QAEAAPAUTCollisionRep@physics@@H@Z // FUNCTION: SHH360 0x824fb980
// FUNCTION: SHH 0x104d1e00 ?SetAllocLength@?$TArray@PBUTBound@TMeshBoundInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x824fd0d8
// FUNCTION: SHH 0x104d1fb0 ?Allocate@?$TArray@PBUTBound@TMeshBoundInfo@@@@CAPAPBUTBound@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x824fba40
// FUNCTION: SHH 0x104d2650 ?Erase@?$TArray@PBUTBound@TMeshBoundInfo@@@@QAEXPAPBUTBound@TMeshBoundInfo@@0@Z // FUNCTION: SHH360 0x824fc3b0

template TArray<TStripFXSineWave>::~TArray();
template void TArray<TStripFXSineWave>::OnHeapSwitch();
template void TArray<TStripFXSineWave>::OnHeapReset();
template TArray<TResource<TRndTexture> >::~TArray();
template void TArray<TResource<TRndTexture> >::OnHeapSwitch();
template void TArray<TResource<TRndTexture> >::OnHeapReset();
template int TArray<TMeshBoundInfo::TBound const*>::Add(TMeshBoundInfo::TBound const* const&);
template TArray<physics::TCollisionRep*>::TArray();
template TArray<physics::TCollisionRep*>::~TArray();
template void TArray<physics::TCollisionRep*>::OnHeapSwitch();
template void TArray<physics::TCollisionRep*>::OnHeapReset();
template TMeshBoundInfo::TSphere const& TArray<TMeshBoundInfo::TSphere>::At(int)const ;
template TMeshBoundInfo::TCylinder const& TArray<TMeshBoundInfo::TCylinder>::At(int)const ;
template TMeshBoundInfo::TBox const& TArray<TMeshBoundInfo::TBox>::At(int)const ;
template TMeshBoundInfo::TCapsule const& TArray<TMeshBoundInfo::TCapsule>::At(int)const ;
template TMeshBoundInfo::TMesh const& TArray<TMeshBoundInfo::TMesh>::At(int)const ;
template TMeshBoundInfo::THull const& TArray<TMeshBoundInfo::THull>::At(int)const ;
template void TArray<TMeshBoundInfo::TBound const*>::Expand(int);
template void TArray<TMeshBoundInfo::TBound const*>::MoveToNewBuffer();
template physics::TCollisionRep*& TArray<physics::TCollisionRep*>::At(int);
template void TArray<TMeshBoundInfo::TBound const*>::SetAllocLength(int);
template TMeshBoundInfo::TBound const** TArray<TMeshBoundInfo::TBound const*>::Allocate(int);
template void TArray<TMeshBoundInfo::TBound const*>::Erase(TMeshBoundInfo::TBound const**, TMeshBoundInfo::TBound const**);
// FUNCTION: SHH 0x104cfa90 ??_E?$TArray@PAUTCollisionRep@physics@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824fcff8

// FUNCTION: SHH 0x104ce4e0 ??0?$TArray@UTRoundRangeInformation@@@@QAE@XZ // FUNCTION: SHH360 0x824fb390
template TArray<TRoundRangeInformation>::TArray();
// FUNCTION: SHH 0x104ce560 ??1?$TArray@UTRoundRangeInformation@@@@UAE@XZ // FUNCTION: SHH360 0x824fcc18
template TArray<TRoundRangeInformation>::~TArray();
// FUNCTION: SHH 0x104ce670 ?OnHeapSwitch@?$TArray@UTRoundRangeInformation@@@@UAEXXZ // FUNCTION: SHH360 0x824fb3e8
template void TArray<TRoundRangeInformation>::OnHeapSwitch();
// FUNCTION: SHH 0x104ce6b0 ?OnHeapReset@?$TArray@UTRoundRangeInformation@@@@UAEXXZ // FUNCTION: SHH360 0x824fcc90
template void TArray<TRoundRangeInformation>::OnHeapReset();
// FUNCTION: SHH 0x104d0080 ?At@?$TArray@UTRoundRangeInformation@@@@QBEABUTRoundRangeInformation@@H@Z // FUNCTION: SHH360 0x824fb8a0
template TRoundRangeInformation const& TArray<TRoundRangeInformation>::At(int)const ;
// FUNCTION: SHH 0x104d0650 ??$XML_ElementList@UTRoundRangeInformation@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRoundRangeInformation@@@@H@Z // FUNCTION: SHH360 0x82501568
// blocked: TXMLPropertyTextStreamReader::XML_ElementList<TRoundRangeInformation> at 49.8% (255 vs 287 bytes)
template void TXMLPropertyTextStreamReader::XML_ElementList<TRoundRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TRoundRangeInformation>&, int);
// FUNCTION: SHH 0x104d07c0 ??$XML_ElementList@UTRoundRangeInformation@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRoundRangeInformation@@@@H@Z // FUNCTION: SHH360 0x82501710
// blocked: TXMLPropertyBinaryStreamReader::XML_ElementList<TRoundRangeInformation> at 40.2% (160 vs 194 bytes)
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TRoundRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TRoundRangeInformation>&, int);
// FUNCTION: SHH 0x104d08c0 ??$XML_ElementList@UTRoundRangeInformation@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRoundRangeInformation@@@@H@Z // FUNCTION: SHH360 0x82501878
template void TXMLPropertyTextStreamWriter::XML_ElementList<TRoundRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TRoundRangeInformation>&, int);
// FUNCTION: SHH 0x104d1cf0 ?SetLength@?$TArray@UTRoundRangeInformation@@@@QAEXHABUTRoundRangeInformation@@@Z // FUNCTION: SHH360 0x824fe4a8
template void TArray<TRoundRangeInformation>::SetLength(int, TRoundRangeInformation const&);
// FUNCTION: SHH 0x104d2000 ?At@?$TArray@UTRoundRangeInformation@@@@QAEAAUTRoundRangeInformation@@H@Z // FUNCTION: SHH360 0x824fba78
template TRoundRangeInformation& TArray<TRoundRangeInformation>::At(int);
// FUNCTION: SHH 0x104d20f0 ?Add@?$TArray@UTRoundRangeInformation@@@@QAEHABUTRoundRangeInformation@@@Z // FUNCTION: SHH360 0x824fe590
template int TArray<TRoundRangeInformation>::Add(TRoundRangeInformation const&);
// FUNCTION: SHH 0x104d2260 ?Erase@?$TArray@UTRoundRangeInformation@@@@QAEXPAUTRoundRangeInformation@@0@Z // FUNCTION: SHH360 0x824fc2e8
template void TArray<TRoundRangeInformation>::Erase(TRoundRangeInformation*, TRoundRangeInformation*);
// FUNCTION: SHH 0x104d2370 ?SetAllocLength@?$TArray@UTRoundRangeInformation@@@@QAEXH@Z // FUNCTION: SHH360 0x824fdb40
template void TArray<TRoundRangeInformation>::SetAllocLength(int);
// FUNCTION: SHH 0x104d25b0 ?Expand@?$TArray@UTRoundRangeInformation@@@@AAEXH@Z // FUNCTION: SHH360 0x824fdcc0
template void TArray<TRoundRangeInformation>::Expand(int);
// FUNCTION: SHH 0x104d2730 ?Allocate@?$TArray@UTRoundRangeInformation@@@@CAPAUTRoundRangeInformation@@H@Z // FUNCTION: SHH360 0x824fbb40
template TRoundRangeInformation* TArray<TRoundRangeInformation>::Allocate(int);
// FUNCTION: SHH 0x104d2780 ?MoveToNewBuffer@?$TArray@UTRoundRangeInformation@@@@AAEXXZ // FUNCTION: SHH360 0x824fdd68
template void TArray<TRoundRangeInformation>::MoveToNewBuffer();
// FUNCTION: SHH 0x104cfa10 ??_G?$TArray@UTRoundRangeInformation@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824fcf58

// FUNCTION: SHH 0x104ce8d0 ??1?$TArray@UTWorldTraceOutput@tests@physics@@@@UAE@XZ // FUNCTION: SHH360 0x824fccf8

template TArray<physics::tests::TWorldTraceOutput>::~TArray();
// FUNCTION: SHH 0x104ce9e0 ?OnHeapSwitch@?$TArray@UTWorldTraceOutput@tests@physics@@@@UAEXXZ // FUNCTION: SHH360 0x824fb468

template void TArray<physics::tests::TWorldTraceOutput>::OnHeapSwitch();
// FUNCTION: SHH 0x104cea20 ?OnHeapReset@?$TArray@UTWorldTraceOutput@tests@physics@@@@UAEXXZ // FUNCTION: SHH360 0x824fcd70

template void TArray<physics::tests::TWorldTraceOutput>::OnHeapReset();
// FUNCTION: SHH 0x104cfa50 ??_G?$TArray@UTWorldTraceOutput@tests@physics@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824fcfa8


// FUNCTION: SHH 0x104d2860 ?CreateInstance@?$TScriptDefTemplate@UIBulletTracerStripFX@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824fb238

template IInstance* TScriptDefTemplate<IBulletTracerStripFX>::CreateInstance();
// FUNCTION: SHH 0x104d29e0 ?GetTypeInfo@?$TScriptDefTemplate@UIBulletTracerStripFX@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x824fc0a8

template TTypeInfoPrim TScriptDefTemplate<IBulletTracerStripFX>::GetTypeInfo();
// FUNCTION: SHH 0x104d2a10 ?CreateDefaultInstance@?$TScriptDefTemplate@UIBulletTracerStripFX@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824fc0e0

template IInstance* TScriptDefTemplate<IBulletTracerStripFX>::CreateDefaultInstance();
// FUNCTION: SHH 0x104d2db0 ??_G?$TScriptDefTemplate@UIBulletTracerStripFX@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824fb310

#include "TFXStripTracer.h"

// FUNCTION: SHH 0x104cd7d0 ??C?$TResource@UTFXStripTracerTemplate@@@@QAEPAUTFXStripTracerTemplate@@XZ // FUNCTION: SHH360 0x824fb120
template TFXStripTracerTemplate* TResource<TFXStripTracerTemplate>::operator->();
// FUNCTION: SHH 0x104cd930 ?Allocate@?$TResource@UTFXStripTracerTemplate@@@@QAE_NW4RESOURCETYPE@@@Z // STUB: SHH360 0x824ff298
// FUNCTION: SHH 0x104cdb30 ?GetOptionsList@TFXTemplate@@UAEXAAUTOptionsList@@@Z
// FUNCTION: SHH 0x104cdb40 ?GetTemplateOptions@TFXTemplate@@UAEXAAUTOptionsList@@@Z
// FUNCTION: SHH 0x104cdb50 ?GetEmitterOptions@TFXTemplate@@UAEXAAUTOptionsList@@@Z
// FUNCTION: SHH 0x104cdb60 ?GetParticleOptions@TFXTemplate@@UAEXAAUTOptionsList@@@Z
// FUNCTION: SHH 0x104cdb70 ?GetStripID@TFXStripTemplate@@UBEPBDXZ // FUNCTION: SHH360 0x824fe6d8
// FUNCTION: SHH 0x104cdb80 ?GetType@TFXStripTemplate@@UBE?AW4TFXType@@XZ // FUNCTION: SHH360 0x824fe6e0
// FUNCTION: SHH 0x104cdba0 ?GetName@TFXStripTemplate@@UBEPBDXZ // FUNCTION: SHH360 0x824fe6e8
// FUNCTION: SHH 0x104cdbc0 ?SetName@TFXStripTemplate@@UAEXPBD@Z // FUNCTION: SHH360 0x824fe6f8
// FUNCTION: SHH 0x104cdbd0 ?IsNamed@TFXStripTemplate@@UBE_NPBD@Z // FUNCTION: SHH360 0x824fe700
// FUNCTION: SHH 0x104cdc10 ?toString@TFXStripTemplate@@UBE?AUTString@@XZ // FUNCTION: SHH360 0x824fe750
// FUNCTION: SHH 0x104cdc50 ?GetBindingCount@TFXStripTemplate@@UBEHXZ // FUNCTION: SHH360 0x824fe788
// FUNCTION: SHH 0x104cdc60 ?GetBindingName@TFXStripTemplate@@UBEPBDH@Z // FUNCTION: SHH360 0x824fe790
// FUNCTION: SHH 0x104cdc80 ?SetDefaultBinding@TFXStripTemplate@@UAE_NHABUTVector@@@Z // FUNCTION: SHH360 0x824fe798
// FUNCTION: SHH 0x104cdca0 ?GetDefaultBinding@TFXStripTemplate@@UBE_NHAAUTVector@@@Z // FUNCTION: SHH360 0x824fe7a0
// FUNCTION: SHH 0x104cdd70 ?IsTypeOf@TFXStripTemplate@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x824fe8d0
// FUNCTION: SHH 0x104cddf0 ?IsTypeOf@TFXTemplate@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x824fe800
// FUNCTION: SHH 0x104cdee0 ??_GTFXStripTracerTemplate@@UAEPAXI@Z // FUNCTION: SHH360 0x824feaf0
// FUNCTION: SHH 0x104cdf20 ??1TFXStripTemplate@@UAE@XZ // FUNCTION: SHH360 0x824fde20
// FUNCTION: SHH 0x104ce020 ??1TFXModAttribute@@QAE@XZ // FUNCTION: SHH360 0x824fa7b0
// FUNCTION: SHH 0x104ce030 ??1TFXModTexUVAttribute@@QAE@XZ // FUNCTION: SHH360 0x824fa7d0
// FUNCTION: SHH 0x104ce040 ??1TFXTemplate@@UAE@XZ // FUNCTION: SHH360 0x824fa918
// FUNCTION: SHH 0x104ce060 ??1TFXStripWaveDeformer@@QAE@XZ // FUNCTION: SHH360 0x824fd280

// FUNCTION: SHH 0x104cd240 ??1TProjectileTemplate@@QAE@XZ
// FUNCTION: SHH 0x104cd3c0 ?Render@TProjectile@@UAEXXZ // FUNCTION: SHH360 0x824fa738
// FUNCTION: SHH 0x104cd3d0 ?Render_Debug@TProjectile@@UAEXXZ // FUNCTION: SHH360 0x824fa740
// FUNCTION: SHH 0x104cd460 ??1TProjectile@@UAE@XZ // FUNCTION: SHH360 0x824fa728
// FUNCTION: SHH 0x104cd480 ??0TRigidBodyProps@physics@@QAE@W4PHYSICS_CLASS@@@Z
// FUNCTION: SHH 0x104cd650 ??1TAreaInformation@@QAE@XZ // FUNCTION: SHH360 0x824fab08
// FUNCTION: SHH 0x104cd6c0 ??0TAreaInformation@@QAE@XZ // FUNCTION: SHH360 0x824fa7f8
// FUNCTION: SHH 0x104d2cb0 ?IsTypeOf@IStripFX@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x104cd3e0 ??_GTProjectile@@UAEPAXI@Z // FUNCTION: SHH360 0x824fa748
// FUNCTION: SHH 0x104cd420 ??_GTWeaponProjectile@@UAEPAXI@Z // FUNCTION: SHH360 0x824fbcf0
// FUNCTION: SHH 0x104ce790 ??$XML_Element@UTRoundTemplate@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundTemplate@@00@Z // FUNCTION: SHH360 0x82504220
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_Element<TRoundTemplate>(char const*, TRoundTemplate&, char const*, char const*);
// FUNCTION: SHH 0x104ceed0 ??$XML_ElementList@UTRoundRangeInformation@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTRoundRangeInformation@@@@H@Z // FUNCTION: SHH360 0x825029e0
template void TXMLPropertyFormatter::XML_ElementList<TRoundRangeInformation>(char const*, TArray<TRoundRangeInformation>&, int);
// FUNCTION: SHH 0x104cf0d0 ??$XML_Element@UTRoundBehaviorMotion@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundBehaviorMotion@@00@Z // FUNCTION: SHH360 0x82502a80
template void TXMLPropertyFormatter::XML_Element<TRoundBehaviorMotion>(char const*, TRoundBehaviorMotion&, char const*, char const*);
// FUNCTION: SHH 0x104cf210 ??$XML_Element@UTRoundBehaviorHoming@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundBehaviorHoming@@00@Z // FUNCTION: SHH360 0x82502b60
template void TXMLPropertyFormatter::XML_Element<TRoundBehaviorHoming>(char const*, TRoundBehaviorHoming&, char const*, char const*);
// FUNCTION: SHH 0x104cf350 ??$XML_Element@UTRoundBehaviorExplosive@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundBehaviorExplosive@@00@Z // FUNCTION: SHH360 0x825033f8
template void TXMLPropertyFormatter::XML_Element<TRoundBehaviorExplosive>(char const*, TRoundBehaviorExplosive&, char const*, char const*);
// FUNCTION: SHH 0x104cf490 ??$XML_Element@UTRoundBehaviorCollision@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundBehaviorCollision@@00@Z // FUNCTION: SHH360 0x82502c70
template void TXMLPropertyFormatter::XML_Element<TRoundBehaviorCollision>(char const*, TRoundBehaviorCollision&, char const*, char const*);
// FUNCTION: SHH 0x104cf5d0 ??$XML_Element@UTRoundBehaviorGrow@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundBehaviorGrow@@00@Z // FUNCTION: SHH360 0x82502d50
template void TXMLPropertyFormatter::XML_Element<TRoundBehaviorGrow>(char const*, TRoundBehaviorGrow&, char const*, char const*);
// FUNCTION: SHH 0x104cf710 ??$XML_Element@UTRoundBehaviorLight@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundBehaviorLight@@00@Z // FUNCTION: SHH360 0x82502e60
template void TXMLPropertyFormatter::XML_Element<TRoundBehaviorLight>(char const*, TRoundBehaviorLight&, char const*, char const*);
// FUNCTION: SHH 0x104cf850 ??$XML_Element@UTAreaInformation@@@TXMLPropertyFormatter@@QAEXPBDAAUTAreaInformation@@00@Z // FUNCTION: SHH360 0x82502f40
template void TXMLPropertyFormatter::XML_Element<TAreaInformation>(char const*, TAreaInformation&, char const*, char const*);
// FUNCTION: SHH 0x104d0170 ??$XML_Element@UTRoundTemplate@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundTemplate@@11@Z // FUNCTION: SHH360 0x82504068
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundTemplate>(TXMLPropertyFormatter&, char const*, TRoundTemplate&, char const*, char const*);
// FUNCTION: SHH 0x104d0a90 ??$XML_Element@UTRoundBehaviorMotion@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorMotion@@11@Z // FUNCTION: SHH360 0x82501bb0
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundBehaviorMotion>(TXMLPropertyFormatter&, char const*, TRoundBehaviorMotion&, char const*, char const*);
// FUNCTION: SHH 0x104d0d30 ??$XML_Element@UTRoundBehaviorHoming@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorHoming@@11@Z // FUNCTION: SHH360 0x82501e30
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundBehaviorHoming>(TXMLPropertyFormatter&, char const*, TRoundBehaviorHoming&, char const*, char const*);
// FUNCTION: SHH 0x104d0fd0 ??$XML_Element@UTRoundBehaviorExplosive@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorExplosive@@11@Z // FUNCTION: SHH360 0x82503240
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundBehaviorExplosive>(TXMLPropertyFormatter&, char const*, TRoundBehaviorExplosive&, char const*, char const*);
// FUNCTION: SHH 0x104d1270 ??$XML_Element@UTRoundBehaviorCollision@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorCollision@@11@Z // FUNCTION: SHH360 0x825020e0
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundBehaviorCollision>(TXMLPropertyFormatter&, char const*, TRoundBehaviorCollision&, char const*, char const*);
// FUNCTION: SHH 0x104d1510 ??$XML_Element@UTRoundBehaviorGrow@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorGrow@@11@Z // FUNCTION: SHH360 0x82502360
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundBehaviorGrow>(TXMLPropertyFormatter&, char const*, TRoundBehaviorGrow&, char const*, char const*);
// FUNCTION: SHH 0x104d17b0 ??$XML_Element@UTRoundBehaviorLight@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorLight@@11@Z // FUNCTION: SHH360 0x82502610
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundBehaviorLight>(TXMLPropertyFormatter&, char const*, TRoundBehaviorLight&, char const*, char const*);
// FUNCTION: SHH 0x104d1a50 ??$XML_Element@UTAreaInformation@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAreaInformation@@11@Z // FUNCTION: SHH360 0x82502828
template void TXMLPropertyTextStreamWriter::XML_Element<TAreaInformation>(TXMLPropertyFormatter&, char const*, TAreaInformation&, char const*, char const*);

// FUNCTION: SHH360 0x824fa698 ??0TEventParams_ProjImpact@@QAA@XZ
// FUNCTION: SHH360 0x824fa6a8 ??0TProjectileTemplate@@QAA@XZ
// FUNCTION: SHH360 0x824fa710 ??0TProjectile@@QAA@XZ
// FUNCTION: SHH360 0x824fa790 ?SetCollidingProjectileTemplate@TProjectileManager@@QAAXPBUTProjectileTemplate@@@Z
// FUNCTION: SHH360 0x824fa798 ?SetCollidingProjectile@TProjectileManager@@QAAXPBUTWeaponProjectile@@@Z
// FUNCTION: SHH360 0x824fa7a0 ?SetCollidingObject@TProjectileManager@@QAAXPBUIObject@@@Z
// FUNCTION: SHH360 0x824fa7a8 ?GetReactionTable@TProjectileManager@@QAAPAUTReactionTable@@XZ
// FUNCTION: SHH360 0x824fa7c0 ?SetMaximum@TFXModAttribute@@QAAXM@Z
// FUNCTION: SHH360 0x824fa7c8 ?SetMinimum@TFXModAttribute@@QAAXM@Z
// FUNCTION: SHH360 0x824fa7d8 ??0TRoundRangeInformation@@QAA@XZ
// FUNCTION: SHH360 0x824fa878 ?GetData@TWeaponProjectile@@QAAPBUTWeaponProjectileTemplate@@XZ
// FUNCTION: SHH360 0x824fa880 ?GetExplosiveArmed@TWeaponProjectile@@QAA_NXZ
// FUNCTION: SHH360 0x824fa888 ?GetLifeTimeElapsed@TWeaponProjectile@@QAAMXZ
// FUNCTION: SHH360 0x824fa890 ?GetProximityArmed@TWeaponProjectile@@QAA_NXZ
// FUNCTION: SHH360 0x824fa898 ?GetSpawnPosition@TWeaponProjectile@@QAAABUTVector@@XZ
// FUNCTION: SHH360 0x824fa8a0 ?GetPosition@TWeaponProjectile@@QAAABUTVector@@XZ
// FUNCTION: SHH360 0x824fa8a8 ?GetLight@TWeaponProjectile@@QAAPAUTRndPixelLight@@XZ
// FUNCTION: SHH360 0x824fa8b0 ?GetLightLifetimeElapsed@TWeaponProjectile@@QAAMXZ
// FUNCTION: SHH360 0x824fa8b8 ?GetLightFadeElapsed@TWeaponProjectile@@QAAMXZ
// FUNCTION: SHH360 0x824fa8c0 ?GetLightFadeUp@TWeaponProjectile@@QAA_NXZ
// FUNCTION: SHH360 0x824fa8c8 ?GetDeleteLight@TWeaponProjectile@@QAA_NXZ
// FUNCTION: SHH360 0x824fa8d0 ?SetExplosiveArmed@TWeaponProjectile@@QAAX_N@Z
// FUNCTION: SHH360 0x824fa8d8 ?SetProximityArmed@TWeaponProjectile@@QAAX_N@Z
// FUNCTION: SHH360 0x824fa8e0 ?SetLight@TWeaponProjectile@@QAAXPAUTRndPixelLight@@@Z
// FUNCTION: SHH360 0x824fa8e8 ?SetLightLifetimeElapsed@TWeaponProjectile@@QAAXM@Z
// FUNCTION: SHH360 0x824fa8f0 ?SetLightFadeElapsed@TWeaponProjectile@@QAAXM@Z
// FUNCTION: SHH360 0x824fa8f8 ?SetLightFadeUp@TWeaponProjectile@@QAAX_N@Z
// FUNCTION: SHH360 0x824fa900 ?SetDeleteLight@TWeaponProjectile@@QAAX_N@Z
// FUNCTION: SHH360 0x824fa908 ?Get_LastFireTime@TAIBrain@@QBAMXZ
// FUNCTION: SHH360 0x824fa910 ?Set_LastFireTime@TAIBrain@@QAAXM@Z
// FUNCTION: SHH360 0x824fab40 ??0TRoundBehaviorLight@@QAA@XZ
// FUNCTION: SHH360 0x824fb030 ??1?$TScriptDefTemplate@UIBulletTracerStripFX@@@@UAA@XZ
// FUNCTION: SHH360 0x824fb0f8 ?IsPtrValid@?$TResource@UTFXStripTracerTemplate@@@@QBA_NXZ
// FUNCTION: SHH360 0x824fb1f0 ??0?$TScriptDefTemplate@UIBulletTracerStripFX@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x824fb360 ?Length@?$TArray@UTSphere@TMeshBoundInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x824fb368 ?Length@?$TArray@UTCylinder@TMeshBoundInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x824fb370 ?Length@?$TArray@UTBox@TMeshBoundInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x824fb378 ?Length@?$TArray@UTCapsule@TMeshBoundInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x824fb380 ?Length@?$TArray@UTMesh@TMeshBoundInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x824fb388 ?Length@?$TArray@UTHull@TMeshBoundInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x824fb408 ?Length@?$TArray@UTRoundRangeInformation@@@@QBAHXZ
// FUNCTION: SHH360 0x824fb410 ??0?$TArray@UTWorldTraceOutput@tests@physics@@@@QAA@XZ
// FUNCTION: SHH360 0x824fb500 ?Length@?$TArray@PAUTCollisionRep@physics@@@@QBAHXZ
// FUNCTION: SHH360 0x824fb508 ?IsPtrType@?$type_utils@PBUTBound@TMeshBoundInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x824fb510 ?IsInGlobalHeap@?$type_utils@PBUTBound@TMeshBoundInfo@@@@SA_NPBUTBound@TMeshBoundInfo@@@Z
// FUNCTION: SHH360 0x824fb868 ?Begin@?$TArray@UTStripFXSineWave@@@@QAAPAUTStripFXSineWave@@XZ
// FUNCTION: SHH360 0x824fb870 ?Begin@?$TArray@U?$TResource@UTRndTexture@@@@@@QAAPAU?$TResource@UTRndTexture@@@@XZ
// FUNCTION: SHH360 0x824fb878 ?Begin@?$TArray@UTRoundRangeInformation@@@@QAAPAUTRoundRangeInformation@@XZ
// FUNCTION: SHH360 0x824fb880 ?End@?$TArray@UTRoundRangeInformation@@@@QAAPAUTRoundRangeInformation@@XZ
// FUNCTION: SHH360 0x824fb930 ?Begin@?$TArray@UTWorldTraceOutput@tests@physics@@@@QAAPAUTWorldTraceOutput@tests@physics@@XZ
// FUNCTION: SHH360 0x824fb938 ?End@?$TArray@UTWorldTraceOutput@tests@physics@@@@QAAPAUTWorldTraceOutput@tests@physics@@XZ
// FUNCTION: SHH360 0x824fb958 ?Begin@?$TArray@PBUTBound@TMeshBoundInfo@@@@QAAPAPBUTBound@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x824fb960 ?Begin@?$TArray@PAUTCollisionRep@physics@@@@QAAPAPAUTCollisionRep@physics@@XZ
// FUNCTION: SHH360 0x824fb968 ?End@?$TArray@PAUTCollisionRep@physics@@@@QAAPAPAUTCollisionRep@physics@@XZ
// FUNCTION: SHH360 0x824fba08 ?Length@?$TArray@UTStripFXSineWave@@@@QBAHXZ
// FUNCTION: SHH360 0x824fba10 ??$DestroyOpt@PAUTStripFXSineWave@@@detail@opt@@YAXPAUTStripFXSineWave@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824fba18 ?Length@?$TArray@U?$TResource@UTRndTexture@@@@@@QBAHXZ
// FUNCTION: SHH360 0x824fba20 ??$DestroyOpt@PAU?$TResource@UTRndTexture@@@@@detail@opt@@YAXPAU?$TResource@UTRndTexture@@@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824fba28 ??$DestroyOpt@PAUTRoundRangeInformation@@@detail@opt@@YAXPAUTRoundRangeInformation@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824fba30 ??$DestroyOpt@PAUTWorldTraceOutput@tests@physics@@@detail@opt@@YAXPAUTWorldTraceOutput@tests@physics@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824fba38 ?Length@?$TArray@PBUTBound@TMeshBoundInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x824fba68 ??$DestroyOpt@PAPBUTBound@TMeshBoundInfo@@@detail@opt@@YAXPAPBUTBound@TMeshBoundInfo@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824fba70 ??$DestroyOpt@PAPAUTCollisionRep@physics@@@detail@opt@@YAXPAPAUTCollisionRep@physics@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824fbb08 ??$UninitializedCopyOpt@PAPBUTBound@TMeshBoundInfo@@PAPBU12@@detail@opt@@YAXPAPBUTBound@TMeshBoundInfo@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824fbb30 ?IsPtrType@?$type_utils@UTRoundRangeInformation@@@@SA_NXZ
// FUNCTION: SHH360 0x824fbb38 ?IsInGlobalHeap@?$type_utils@UTRoundRangeInformation@@@@SA_NABUTRoundRangeInformation@@@Z
// FUNCTION: SHH360 0x824fbb70 ??$MoveOpt@PBUTBound@TMeshBoundInfo@@@detail@opt@@YAXPAPBUTBound@TMeshBoundInfo@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824fbb90 ??$placement_new@UTRoundRangeInformation@@U1@@@YAPAUTRoundRangeInformation@@PAXABU0@@Z
// FUNCTION: SHH360 0x824fc1e8 ??A?$TArray@UTSphere@TMeshBoundInfo@@@@QBAABUTSphere@TMeshBoundInfo@@H@Z
// FUNCTION: SHH360 0x824fc1f0 ??A?$TArray@UTCylinder@TMeshBoundInfo@@@@QBAABUTCylinder@TMeshBoundInfo@@H@Z
// FUNCTION: SHH360 0x824fc1f8 ??A?$TArray@UTBox@TMeshBoundInfo@@@@QBAABUTBox@TMeshBoundInfo@@H@Z
// FUNCTION: SHH360 0x824fc200 ??A?$TArray@UTCapsule@TMeshBoundInfo@@@@QBAABUTCapsule@TMeshBoundInfo@@H@Z
// FUNCTION: SHH360 0x824fc208 ??A?$TArray@UTMesh@TMeshBoundInfo@@@@QBAABUTMesh@TMeshBoundInfo@@H@Z
// FUNCTION: SHH360 0x824fc210 ??A?$TArray@UTHull@TMeshBoundInfo@@@@QBAABUTHull@TMeshBoundInfo@@H@Z
// FUNCTION: SHH360 0x824fc218 ??A?$TArray@UTRoundRangeInformation@@@@QBAABUTRoundRangeInformation@@H@Z
// FUNCTION: SHH360 0x824fc220 ??A?$TArray@PAUTCollisionRep@physics@@@@QAAAAPAUTCollisionRep@physics@@H@Z
// FUNCTION: SHH360 0x824fc228 ?End@?$TArray@UTStripFXSineWave@@@@QAAPAUTStripFXSineWave@@XZ
// FUNCTION: SHH360 0x824fc248 ??$Destroy@PAUTStripFXSineWave@@@opt@@YAXPAUTStripFXSineWave@@0@Z
// FUNCTION: SHH360 0x824fc250 ?End@?$TArray@U?$TResource@UTRndTexture@@@@@@QAAPAU?$TResource@UTRndTexture@@@@XZ
// FUNCTION: SHH360 0x824fc268 ??$Destroy@PAU?$TResource@UTRndTexture@@@@@opt@@YAXPAU?$TResource@UTRndTexture@@@@0@Z
// FUNCTION: SHH360 0x824fc270 ??$Destroy@PAUTRoundRangeInformation@@@opt@@YAXPAUTRoundRangeInformation@@0@Z
// FUNCTION: SHH360 0x824fc278 ??$Destroy@PAUTWorldTraceOutput@tests@physics@@@opt@@YAXPAUTWorldTraceOutput@tests@physics@@0@Z
// FUNCTION: SHH360 0x824fc280 ?End@?$TArray@PBUTBound@TMeshBoundInfo@@@@QAAPAPBUTBound@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x824fc298 ??$Destroy@PAPBUTBound@TMeshBoundInfo@@@opt@@YAXPAPBUTBound@TMeshBoundInfo@@0@Z
// FUNCTION: SHH360 0x824fc2a0 ??$Destroy@PAPAUTCollisionRep@physics@@@opt@@YAXPAPAUTCollisionRep@physics@@0@Z
// FUNCTION: SHH360 0x824fc2a8 ??A?$TArray@UTRoundRangeInformation@@@@QAAAAUTRoundRangeInformation@@H@Z
// FUNCTION: SHH360 0x824fc2b0 ??$UninitializedCopy@PAPBUTBound@TMeshBoundInfo@@PAPBU12@@opt@@YAXPAPBUTBound@TMeshBoundInfo@@00@Z
// FUNCTION: SHH360 0x824fc2d8 ?Back@?$TArray@UTRoundRangeInformation@@@@QAAAAUTRoundRangeInformation@@XZ
// FUNCTION: SHH360 0x824fc458 ??$Move@PAPBUTBound@TMeshBoundInfo@@PAPBU12@@opt@@YAXPAPBUTBound@TMeshBoundInfo@@00@Z
// FUNCTION: SHH360 0x824fc478 ??$UninitializedCopyOpt@PAUTRoundRangeInformation@@PAU1@@detail@opt@@YAXPAUTRoundRangeInformation@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824fc4b8 ??$MoveOpt@PAUTRoundRangeInformation@@PAU1@@detail@opt@@YAXPAUTRoundRangeInformation@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824fc9b8 ??_GTRoundBehaviorExplosive@@QAAPAXI@Z
// FUNCTION: SHH360 0x824fd1f0 ??$UninitializedCopy@PAUTRoundRangeInformation@@PAU1@@opt@@YAXPAUTRoundRangeInformation@@00@Z
// FUNCTION: SHH360 0x824fd238 ??$Move@PAUTRoundRangeInformation@@PAU1@@opt@@YAXPAUTRoundRangeInformation@@00@Z
// FUNCTION: SHH360 0x824fe578 ?Reserve@?$TArray@UTRoundRangeInformation@@@@QAAXH@Z
// FUNCTION: SHH360 0x824fe670 ??0TFXStripTracerTemplate@@QAA@XZ
// FUNCTION: SHH360 0x824fe6b8 ?GetRTTIName@TFXTemplate@@SAPBDXZ
// FUNCTION: SHH360 0x824fe6c8 ?GetRTTIName@TFXStripTemplate@@SAPBDXZ
// FUNCTION: SHH360 0x824fe7a8 ?GetRTTIName@TFXStripTracerTemplate@@SAPBDXZ
// FUNCTION: SHH360 0x824fe7c8 ?GetRTTI@TFXTemplate@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824fe898 ?GetRTTI@TFXStripTemplate@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824fe960 ?GetRTTI@TFXStripTracerTemplate@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824fea98 ??1TFXStripTracerTemplate@@UAA@XZ
// FUNCTION: SHH360 0x824ff3d0 ?AddAndGet@?$TArray@UTRoundRangeInformation@@@@QAAAAUTRoundRangeInformation@@ABU2@@Z
// FUNCTION: SHH360 0x825013f8 ??$XML_SerializationDelegate@UTRoundRangeInformation@@@@YAXAAUTRoundRangeInformation@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82501468 ??$XML_SerializationDelegate@UTRoundBehaviorMotion@@@@YAXAAUTRoundBehaviorMotion@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82501470 ??$XML_SerializationDelegate@UTRoundBehaviorHoming@@@@YAXAAUTRoundBehaviorHoming@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x825014e0 ??$XML_SerializationDelegate@UTRoundBehaviorCollision@@@@YAXAAUTRoundBehaviorCollision@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x825014e8 ??$XML_SerializationDelegate@UTRoundBehaviorGrow@@@@YAXAAUTRoundBehaviorGrow@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82501558 ??$XML_SerializationDelegate@UTRoundBehaviorLight@@@@YAXAAUTRoundBehaviorLight@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82501560 ??$XML_SerializationDelegate@UTAreaInformation@@@@YAXAAUTAreaInformation@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82501a38 ??$XML_ElementList@UTRoundRangeInformation@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRoundRangeInformation@@@@H@Z
// FUNCTION: SHH360 0x82501b50 ??$XML_Element@UTRoundBehaviorMotion@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorMotion@@11@Z
// FUNCTION: SHH360 0x82501ba8 ??$XML_Element@UTRoundBehaviorMotion@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorMotion@@11@Z
// FUNCTION: SHH360 0x82501d60 ??$XML_Element@UTRoundBehaviorMotion@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorMotion@@11@Z
// FUNCTION: SHH360 0x82501d68 ??$XML_Element@UTRoundBehaviorHoming@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorHoming@@11@Z
// FUNCTION: SHH360 0x82501dc0 ??$XML_Element@UTRoundBehaviorHoming@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorHoming@@11@Z
// FUNCTION: SHH360 0x82502010 ??$XML_Element@UTRoundBehaviorHoming@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorHoming@@11@Z
// FUNCTION: SHH360 0x82502080 ??$XML_Element@UTRoundBehaviorCollision@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorCollision@@11@Z
// FUNCTION: SHH360 0x825020d8 ??$XML_Element@UTRoundBehaviorCollision@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorCollision@@11@Z
// FUNCTION: SHH360 0x82502290 ??$XML_Element@UTRoundBehaviorCollision@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorCollision@@11@Z
// FUNCTION: SHH360 0x82502298 ??$XML_Element@UTRoundBehaviorGrow@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorGrow@@11@Z
// FUNCTION: SHH360 0x825022f0 ??$XML_Element@UTRoundBehaviorGrow@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorGrow@@11@Z
// FUNCTION: SHH360 0x82502540 ??$XML_Element@UTRoundBehaviorGrow@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorGrow@@11@Z
// FUNCTION: SHH360 0x825025b0 ??$XML_Element@UTRoundBehaviorLight@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorLight@@11@Z
// FUNCTION: SHH360 0x82502608 ??$XML_Element@UTRoundBehaviorLight@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorLight@@11@Z
// FUNCTION: SHH360 0x825027c0 ??$XML_Element@UTRoundBehaviorLight@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorLight@@11@Z
// FUNCTION: SHH360 0x825027c8 ??$XML_Element@UTAreaInformation@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAreaInformation@@11@Z
// FUNCTION: SHH360 0x82502820 ??$XML_Element@UTAreaInformation@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAreaInformation@@11@Z
// FUNCTION: SHH360 0x825029d8 ??$XML_Element@UTAreaInformation@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAreaInformation@@11@Z
// FUNCTION: SHH360 0x825031d8 ??$XML_SerializationDelegate@UTRoundBehaviorExplosive@@@@YAXAAUTRoundBehaviorExplosive@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x825031e0 ??$XML_Element@UTRoundBehaviorExplosive@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorExplosive@@11@Z
// FUNCTION: SHH360 0x82503238 ??$XML_Element@UTRoundBehaviorExplosive@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorExplosive@@11@Z
// FUNCTION: SHH360 0x825033f0 ??$XML_Element@UTRoundBehaviorExplosive@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorExplosive@@11@Z
// FUNCTION: SHH360 0x82504000 ??$XML_SerializationDelegate@UTRoundTemplate@@@@YAXAAUTRoundTemplate@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82504008 ??$XML_Element@UTRoundTemplate@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundTemplate@@11@Z
// FUNCTION: SHH360 0x82504060 ??$XML_Element@UTRoundTemplate@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundTemplate@@11@Z
// FUNCTION: SHH360 0x82504218 ??$XML_Element@UTRoundTemplate@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundTemplate@@11@Z

// FUNCTION: SHH360 0x83190798 static ??__E__s_IBulletTracerStripFXScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832dea70 static ??__F__s_IBulletTracerStripFXScriptDef@@YAXXZ
// FUNCTION: SHH360 0x824fa5c8 static ValidateName
