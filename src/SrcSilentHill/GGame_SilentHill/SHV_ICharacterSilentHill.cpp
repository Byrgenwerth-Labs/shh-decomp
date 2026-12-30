#include "SHV_ICharacterSilentHill.h"
#include "SHV_TLookAtTargetTracker.h"
#include "SHV_CharacterInventorySilentHill.h"
#include "SHV_DialogueTreeSystem.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.h"
#include "SHV_ISilentHillTextMessageBound.h"
#include "IWeapon.h"
#ifdef _XBOX
#include "StdBitField.h"
#endif
#undef GetObject
#include "SHV_Swarm.h"
#include "TInstRenderData.h"
#include "SHV_Main.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "TWeaponManager.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "ICharacterPhysics.h"
#include "ICharacterCapsules.h"
#include "../../SrcCore/GHavokPhysics/HavokCollisionSystem.h"
#include "../../SrcCore/GHavokPhysics/HavokCharacterPhysics.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include <math.h>
#include "SHV_AIEnumValues.h"
#include "../../SrcCore/GCore/GObjects/GCharGrappling.h"
#include "../../SrcCore/GCore/GObjects/CharScriptImplement.h"
#include "../../SrcCore/GCore/GObjects/GameCharState.h"
#include "GCoreReal.h"
#include "GCoreMatrix.h"



















TCharacterBoneInfoSilentHill::TCharacterBoneInfoSilentHill() // FUNCTION: SHH 0x10cd2360 // FUNCTION: SHH360 0x82a3c700
{
}

TCharacterBoneInfoSilentHill::~TCharacterBoneInfoSilentHill() // FUNCTION: SHH 0x10cd2430 // FUNCTION: SHH360 0x82a3c780
{
}

void TCharacterBoneInfoSilentHill::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cd2500 // FUNCTION: SHH360 0x82a3f160
{
	TCharacterBoneInfo::XML_Serialize(f);

	f.XML_ChildValue("LeftShoulderJoint", m_leftShoulderJoint);
	f.XML_ChildValue("LeftElbowJoint", m_leftElbowJoint);
	f.XML_ChildValue("LeftHand", m_leftHandBone);
	f.XML_ChildValue("LeftArmIK", m_leftArmIKBone);

	f.XML_ChildValue("RightShoulderJoint", m_rightShoulderJoint);
	f.XML_ChildValue("RightElbowJoint", m_rightElbowJoint);
	f.XML_ChildValue("RightHand", m_rightHandBone);
	f.XML_ChildValue("RightArmIK", m_rightArmIKBone);
}



INSTANCE_IMPLEMENT(ICharacterSilentHill, ICharacter) // FUNCTION: SHH 0x10cd25d0 // FUNCTION: SHH 0x10cd25e0 // FUNCTION: SHH 0x10cd25f0 // FUNCTION: SHH 0x10cd2600 // FUNCTION: SHH 0x10cd2610 // FUNCTION: SHH360 0x82a3c808 // FUNCTION: SHH360 0x82a3c818 // FUNCTION: SHH360 0x82a3c828 // FUNCTION: SHH360 0x82a3c830 // FUNCTION: SHH360 0x82a3c840















ICharacterSilentHill::ICharacterSilentHill() // FUNCTION: SHH 0x10cd2650 // FUNCTION: SHH360 0x82a3f478
	: m_weaponTargetHeadFollow(0.0f, 0.0f, 0.0f),
	  m_weaponTargetBodyFollow(0.0f, 0.0f, 0.0f),
	  m_indirectTargetPos(0.0f, 0.0f, 0.0f),
	  m_hitAngleFront(0.707f),
	  m_hitAngleBack(0.707f),
	  m_bScriptStartWeaponArmed(false),
	  m_pHeldItemIK(0),
	  m_pFootIK(0),
	  m_pSwarmAttachmentManager(0)
{
	ai = &m_AI;
	m_AI.m_pCharacter = this;
	m_health.max = 0.0f;
	m_health.current = 0.0f;
	m_accuracy = 1.0f;
	m_rangedTranslationVec.Set(0.0f, 0.0f, 0.0f);
	m_bTwoHandWeaponIKEnabled = false;
	m_bDialogue_ConversationEnabled = true;
}




ICharacterSilentHill::~ICharacterSilentHill() // FUNCTION: SHH 0x10cd28a0 // FUNCTION: SHH360 0x82a3f5f0
{
	if (m_pSwarmAttachmentManager)
	{
		delete m_pSwarmAttachmentManager;
		m_pSwarmAttachmentManager = 0;
	}
}




bool ICharacterSilentHill::Init() // FUNCTION: SHH 0x10cd29b0 // FUNCTION: SHH360 0x82a3c8c0
{
	if (!ICharacter::Init())
		return false;
#ifdef _XBOX // Keep the assertions on their recorded lines in each build.
	ASSERTMSG(m_headtrackmgr.HeadBoneIndex() != -1, TString("Cannot find head bone for %s. It's not called %s", pBaseInformation->m_ScriptName, m_pBoneInfo ? m_pBoneInfo->m_headBoneName.ToCharPtr() : "(null)"));
	ASSERTMSG(m_chestBoneIndex != -1, TString("Cannot find chest bone for %s. It's not called %s", pBaseInformation->m_ScriptName, m_pBoneInfo ? m_pBoneInfo->m_chestBoneName.ToCharPtr() : "(null)"));
#else







	ASSERTMSG(m_headtrackmgr.HeadBoneIndex() != -1, TString("Cannot find head bone for %s. It's not called %s", pBaseInformation->m_ScriptName, m_pBoneInfo ? m_pBoneInfo->m_headBoneName.ToCharPtr() : "(null)"));
	ASSERTMSG(m_chestBoneIndex != -1, TString("Cannot find chest bone for %s. It's not called %s", pBaseInformation->m_ScriptName, m_pBoneInfo ? m_pBoneInfo->m_chestBoneName.ToCharPtr() : "(null)"));
#endif
	m_headtrackmgr.GetTargetSelector().InsertBeforeLastCondition(&m_LookAtTracker);
	return true;
}
void ICharacterSilentHill::InitPhysics() // FUNCTION: SHH 0x10cd2e20 // FUNCTION: SHH360 0x82a3ca08
{
	ICharacter::InitPhysics();
}










TVector ICharacterSilentHill::GetAimAtPosition() // FUNCTION: SHH 0x10cd2e40 // FUNCTION: SHH360 0x82a3dbd0
{
	if (m_indirectTargetPos.IsNonZero())
	{
		return m_indirectTargetPos;
	}

	return ICharacter::GetAimAtPosition();
}



bool ICharacterSilentHill::CalcIndirectTargetPos(IObject* relative, short bone1, short bone2) // FUNCTION: SHH 0x10cd2f00 // FUNCTION: SHH360 0x82a3dc70
{
	TMatrix4 m1;
	TMatrix4 m2;
	if (bone1 != bone2 && GetBoneWorldMatrixByIndex(bone1, m1) && GetBoneWorldMatrixByIndex(bone2, m2))
	{
		TVector v1 = relative->Mtx_GetPosition() - m1.rl;
		TVector v2 = (m2.rl - m1.rl).Normal();
		m_indirectTargetPos = m1.rl + v2 * (v1 ^ v2);
		return true;
	}
	else
	{
		m_indirectTargetPos = TVector::ZERO;
	}
	return false;
}






void ICharacterSilentHill::InformEnteringSequence(const scripting::TSequence* pSequence, int tweenTicks, int skipTicks, int slot) // FUNCTION: SHH 0x10cd3060 // FUNCTION: SHH360 0x82a3ca10
{
	ICharacter::InformEnteringSequence(pSequence, tweenTicks, skipTicks, slot);
	m_lastTweenTicks = (short)tweenTicks;
	m_lastSkipTicks = (short)skipTicks;
}



void ICharacterSilentHill::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x10cd30b0 // FUNCTION: SHH360 0x82a3e788
{
	ICharacter::Render_Debug(options);
	if (IStandard->base.pIF->pDynamicParams->dhAimDebug)
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(Inventory()->HeldItem());
		if (pWeapon)
		{
			TMatrix4 weapon = pWeapon->Mtx_GetWorld();
			TRnd3DPrim::Line(weapon, weapon.rl, weapon.rl + weapon.rx * 10.0f, 1.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false, -1);
			TRnd3DPrim::Line(weapon, weapon.rl, weapon.rl + weapon.ry * 10.0f, 1.0f, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), false, -1);
			TRnd3DPrim::Line(weapon, weapon.rl, weapon.rl + weapon.rz * 10.0f, 1.0f, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), false, -1);
		}
	}
	if (IStandard->base.pIF->pDynamicParams->drawDebug.drawNav && m_pPhysicsControl)
		m_pPhysicsControl->Render_Debug(options);
}

























































bool ICharacterSilentHill::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x10cd3370 // FUNCTION: SHH360 0x82a3ca40
{
	if (!ICharacter::GetDebugWatchInfo(dList, mode, worldOrigin))
		return false;
	return true;
}





void ICharacterSilentHill::ApplyAnimationDelta(TVector& translation, float& rotationAngle, float t) // FUNCTION: SHH 0x10cd33a0 // FUNCTION: SHH360 0x82a3ca70
{
	if (IsCurrentState("player_ranged") || IsCurrentState("ranged") || IsCurrentState("player_runandgun") || IsCurrentState("harry_precision"))
	{
		translation = m_rangedTranslationVec;
		m_rangedTranslationVec.Set(0.0f, 0.0f, 0.0f);
	}
	ICharacter::ApplyAnimationDelta(translation, rotationAngle, t);
}










bool ICharacterSilentHill::CanPlayAmbientDialogue() // FUNCTION: SHH 0x10cd3480 // FUNCTION: SHH360 0x82a3e9e8
{
	if (!ICharacter::CanPlayAmbientDialogue())
		return false;
	if (((IDialogueTreeManager*)IDialogueTreeManager::GetSingleton())->GetActiveTree())
	{
		IDialogueTree* pActiveTree = ((IDialogueTreeManager*)IDialogueTreeManager::GetSingleton())->GetActiveTree();
		if (m_pDialogue_LinkedTree == pActiveTree)
			return false;
	}
	return true;
}





void ICharacterSilentHill::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10cd34f0 // FUNCTION: SHH360 0x82a3ef10
{
#ifndef _XBOX
	const TVector& pos = Mtx_GetPosition();
	if (pos.y < -6000.0)
	{
		if (this == TGO::GetPlayer())
		{
			m_worldCollisionRep->Disable();
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Death_TriggerScreen();
		}
		else
		{
			InstantKill(0);
		}
	}
#endif
	ICharacter::Tick(params);
	UpdateAccuracy();
	CalcWeaponTargetHomeIn(m_weaponTargetHeadFollow, 1.0f, 100.0f, 100.0f);
	float fMaxDist = 0.1f;
	TVector vDiff = m_weaponTargetHeadFollow - m_weaponTarget;
	if (vDiff.LengthSquared() > fMaxDist * fMaxDist)
	{
		vDiff.Normalize();
		m_weaponTargetHeadFollow = m_weaponTarget;
	}
	TVector vDiff2 = m_weaponTargetBodyFollow - m_weaponTargetHeadFollow;
	if (vDiff2.LengthSquared() > fMaxDist * fMaxDist)
	{
		vDiff2.Normalize();
		m_weaponTargetBodyFollow = m_weaponTargetHeadFollow;
	}
}












































void ICharacterSilentHill::CalcWeaponTargetHomeIn(TVector& output, float minSpeed, float maxSpeed, float maxSpeedAtDist) // FUNCTION: SHH 0x10cd36a0 // FUNCTION: SHH360 0x82a3dde0
{
	TVector diff = m_weaponTarget - output;
	if (diff.LengthSquared() < minSpeed * minSpeed)
		output = m_weaponTarget;
	else
	{
		float t = diff.LengthSquared() / (maxSpeedAtDist * maxSpeedAtDist);
		if (t > GCORE_REAL(1.0))
			t = 1.0f;
		float speed = sinf(t * 1.5707963705062866f);
		if (speed * speed > diff.LengthSquared())
			output = m_weaponTarget;
		else
		{
			if (speed * maxSpeed < minSpeed)
				speed = minSpeed / maxSpeed;
			TVector dir(diff);
			dir.Normalize();
			output += dir * (speed * maxSpeed);
		}
	}
}







void ICharacterSilentHill::UpdateAccuracy() // FUNCTION: SHH 0x10cd3840 // FUNCTION: SHH360 0x82a3ea68
{
	if (TGO::GetPlayer() == this)
	{

		IWeapon* pWeapon = rtti_cast<IWeapon>(Inventory()->HeldItem());
		if (pWeapon)
			SetAccuracy(pWeapon->Weapon_GetAccuracy(0, 0, 0.0f));
	}

}



void ICharacterSilentHill::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10cd38c0 // FUNCTION: SHH360 0x82a3eb00
{
#ifdef _XBOX
	IObject::SlayEd_QueryDrawInfo(dList);
#else
	ICharacter::SlayEd_QueryDrawInfo(dList);
#endif

	for (int i = 0, nItems = dList.Length(); i < nItems; i++)
	{
		TInstRenderDataMesh* pMesh = rtti_cast<TInstRenderDataMesh>(dList[i]);
		if (pMesh)
		{
			static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->SlayEd_SetVariation(this, pMesh, m_idsVariationName);
			i = nItems;
		}
	}
}
void ICharacterSilentHill::Respawn(TEventParams_Die& params) // FUNCTION: SHH 0x10cd3960 // FUNCTION: SHH360 0x82a3cb40
{
	ICharacter::Respawn(params);
}




bool ICharacterSilentHill::DestroyDeadInstances() // FUNCTION: SHH 0x10cd3980 // FUNCTION: SHH360 0x82a3cb48
{
	return TGO::MPServerOrClient();
}






void ICharacterSilentHill::Prop_Serialize() // FUNCTION: SHH 0x10cd3990 // FUNCTION: SHH360 0x82a3f320
{
	ICharacter::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Script Start Weapon Armed", m_bScriptStartWeaponArmed, 0)->SetHelpText("If TRUE, the character will spawn with his primary weapon armed.");
	GetClassScriptDef()->Prop_AddInstPtr("Linked Dialogue Tree", m_pDialogue_LinkedTree, 0);
	m_AI.Prop_Serialize(GetClassScriptDef());
}






TCharacterInventory* ICharacterSilentHill::SpawnInventory() // FUNCTION: SHH 0x10cd3a10 // FUNCTION: SHH360 0x82a3cb50
{
	return new TCharacterInventorySilentHill(this);
}



IPickup* ICharacterSilentHill::LoadInventoryItem(int EntityId, unsigned int state, bool bDrop, bool isWeapon) // FUNCTION: SHH 0x10cd3a90 // FUNCTION: SHH360 0x82a3cbb8
{
	IPickup* pItem = 0;
	if (!isWeapon)
	{
		// Original empty branch (PDB lines 518-522 have no code).
	}
	else
	{
		pItem = TWeaponManager::GetInstance()->GetWeaponClone(EntityId);
		if (!pItem)
		{
			Warning(WARNING_Programming, TString("You are trying to load a weapon which is not an IPickup."));
			return 0;
		}
	}
	if (pItem->ExceedsMaximum(this))
	{
		IPickup* pFound = Inventory()->Find(pItem->GetTypeInfo());
		if (pFound)
		{
			if (state == 2)
				Inventory()->Equip(pFound, false, false);
			TGO::Object_Delete(pItem);
			return 0;
		}
	}
	pItem->SetDroppable(bDrop);
	switch (state)
	{
	case 2:
		Inventory()->Equip(pItem, false, false);
		break;
	case 0:
		Inventory()->Pack(pItem);
		break;
	case 1:
		Inventory()->Wear(pItem, false);
		break;
	}
	return pItem;
}









bool ICharacterSilentHill::LinkWeaponUpgrade(int sourceID, int upgradeID) // FUNCTION: SHH 0x10cd3cc0 // FUNCTION: SHH360 0x82a3cde8
{
	return Inventory()->AddUpgrade(sourceID, upgradeID);
}




bool ICharacterSilentHill::Reaction_Call(const TEventParams_Bump* params, TAttackCollision& data, scripting::TSequence** ppSequence) // FUNCTION: SHH 0x10cd3cf0 // FUNCTION: SHH360 0x82a3ce38
{

	bool bResult = ICharacter::Reaction_Call(params, data, ppSequence);

	if (ISilentHillTextMessageBound::GetCurrentBound())
		ISilentHillTextMessageBound::GetCurrentBound()->UnTrigger();















	return bResult;
}


unsigned int ICharacterSilentHill::Reaction_QueryHitLocation(ICharacter* attacker, const TVector& defenderLocalHitPos, const TVector& defenderLocalHitVelocity, const TRegisterCapsule* pCapsule) // FUNCTION: SHH 0x10cd3d40 // FUNCTION: SHH360 0x82a3ec20
{
	TVector normDefenderLocalHitPos(defenderLocalHitPos);
	normDefenderLocalHitPos.Normalize();
	TVector incomingVector = defenderLocalHitVelocity - normDefenderLocalHitPos;

	unsigned int zoneInfo = (pCapsule && pCapsule->m_scriptDef) ? pCapsule->m_scriptDef->m_zone : 0x10;
	unsigned int hitLocation = zoneInfo;

	if (zoneInfo & 1)
	{
		hitLocation &= ~1;
		if (defenderLocalHitPos.y < GetPrimaryBoundHeight() * m_dynamicHeightData.p1)
		{
			m_dynamicHeightData.debugHitCount[0] = 60;
			hitLocation |= 0x20;
		}
		else if (defenderLocalHitPos.y < GetPrimaryBoundHeight() * m_dynamicHeightData.p2)
		{
			m_dynamicHeightData.debugHitCount[1] = 60;
			hitLocation |= 0x10;
		}
		else
		{
			m_dynamicHeightData.debugHitCount[2] = 60;
			hitLocation |= 0x40;
		}
	}

	TVector n = TVector(incomingVector.x, 0.0f, incomingVector.z).Normal();
	hitLocation |= DetermineHitOrientation(n);

	if (Blocking())
		hitLocation |= 2;

	if (pState->IsCurCategory(9, 10))
	{
		hitLocation |= 4;
		if (defenderLocalHitVelocity.z < 0.0)
			hitLocation |= 0x80100;
		else
			hitLocation |= 0x800800;
	}

	return hitLocation;
}













int ICharacterSilentHill::DetermineHitOrientation(const TVector& n) // FUNCTION: SHH 0x10cd3fb0 // FUNCTION: SHH360 0x82a3ce88
{
	unsigned int side = 0;
	if (n.z < -m_hitAngleFront) side |= 0x100;
	else if (n.z > m_hitAngleBack) side |= 0x800;
	else if (n.x > 0.0f) side |= 0x200;
	else side |= 0x400;

	if (n.z < 0.0f) side |= 0x80000;
	else side |= 0x800000;

	return side;
}

void ICharacterSilentHill::Health_Change(float delta, bool overrideGodMode, IObject* pAttacker) // FUNCTION: SHH 0x10cd4080 // FUNCTION: SHH360 0x82a3cee8
{
	if (pAttacker == this)
		return;
	ICharacter::Health_Change(delta, overrideGodMode, pAttacker);
}


void ICharacterSilentHill::Health_InitialSetup(float health, float Max) // FUNCTION: SHH 0x10cd40b0 // FUNCTION: SHH360 0x82a3df40
{
	if (TGO::GetPlayer() != this)
	{
		ICharacter::Health_InitialSetup(health, Max);
		return;
	}
	TVariableDefinition variableDef;
	if (!TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("MaxHealthIncreasesFound"), variableDef))
	{
		ICharacter::Health_InitialSetup(health, Max);
		return;
	}
	int nIncreases = variableDef.m_nValue;
	float fIncrease = Max / GCORE_REAL(10.0);
	Max += fIncrease * (float)nIncreases;
	health = Max;
	m_health.current = 0.0f;
	ICharacter::Health_InitialSetup(health, Max);
}







void ICharacterSilentHill::Event_CineStart(IStreamedCinematicManager* cine) // FUNCTION: SHH 0x10cd4250 // FUNCTION: SHH360 0x82a3cef8
{
	ICharacter::Event_CineStart(cine);
	if (Inventory() && Inventory()->HeldItem())
		Inventory()->ToggleHeld(true);
	EnableFootIK(false);
}




void ICharacterSilentHill::Event_CineEnd() // FUNCTION: SHH 0x10cd42e0 // FUNCTION: SHH360 0x82a3cfa0
{
	ICharacter::Event_CineEnd();

	if (Inventory() && Inventory()->GetLastHeld() && !Inventory()->HeldItem())
		Inventory()->ToggleHeld(true);

	EnableFootIK(true);
}


void ICharacterSilentHill::Event_IMSBegin(IInteractiveMesh* pInteractiveMesh) // FUNCTION: SHH 0x10cd4390 // FUNCTION: SHH360 0x82a3d068
{
	ICharacter::Event_IMSBegin(pInteractiveMesh);
}





void ICharacterSilentHill::Event_IMSEnd() // FUNCTION: SHH 0x10cd43b0 // FUNCTION: SHH360 0x82a3d070
{
	ICharacter::Event_IMSEnd();
}




void ICharacterSilentHill::Event_KilledEnemy(ICharacter* pEnemy) // FUNCTION: SHH 0x10cd43d0 // FUNCTION: SHH360 0x82a3d078
{
	ICharacter::Event_KilledEnemy(this);
	ExecuteScript(TIDStringLiteral("KilledEnemy"), 0.0f, 0);
}


void ICharacterSilentHill::Event_InitiateDeath(TEventParams_InitiateDeath& params) // FUNCTION: SHH 0x10cd4450 // FUNCTION: SHH360 0x82a3ee40
{
	ICharacter::Event_InitiateDeath(params);
	ICharacterSilentHill* pKiller = rtti_cast<ICharacterSilentHill>(TGO::GetObject(DLG.m_lastHitBy, false));
	if (pKiller && pKiller->m_bIsPlayer)
		ExecuteScript(TIDStringLiteral("EnemyDeathAchievements"), 0.0f, 0);
}









void ICharacterSilentHill::Script_Setup() // FUNCTION: SHH 0x10cd4510 // FUNCTION: SHH360 0x82a3d0e8
{
}














TSwarmAttachmentManager* ICharacterSilentHill::GetSwarmAttachmentManager() // FUNCTION: SHH 0x10cd4520 // FUNCTION: SHH360 0x82a3d0f0
{
	return m_pSwarmAttachmentManager;
}



















bool ICharacterSilentHill::Movement_DropForCeilingCharacters(TVector& Movement) // FUNCTION: SHH 0x10cd4540 // FUNCTION: SHH360 0x82a3e050
{
	Movement.Set(0.0f, 0.0f, 0.0f);
	const TMatrix4& CharacterMatrix = Mtx_GetWorld();
	float TraceDistance = 420.0f;
	TVector Start;
	if (pState->IsCurCategory(0x29))
	{
		TraceDistance = GetPrimaryBoundRadius() - GCORE_REAL(4.0) - GCORE_REAL(400.0);
		Start = CharacterMatrix.rl + CharacterMatrix.ry * (float)-(GetPrimaryBoundRadius() - GCORE_REAL(4.0));
	}
	else
	{
		Start = CharacterMatrix.rl + CharacterMatrix.ry * 20.0f;
	}
	TVector End = CharacterMatrix.rl + CharacterMatrix.ry * -TraceDistance;
	TCollision CollisionInfo;
	IObject* pHitObject = 0;
	m_onSceneGeometryLastFrame = false;
	pScriptData->flags &= ~1;
	float radius = MClamp((float)(GetPrimaryBoundRadius() - GCORE_REAL(4.0)), 0.0f, 15.0f);
	unsigned int testAgainstClass = 0xc;
	if (!pScriptData->m_grappleManager->IsGrappling())
		testAgainstClass |= 0x20000;
	if (TGO::TestCollision_LineTrace(CollisionInfo, Start, End, radius, testAgainstClass, &pHitObject, 0))
	{
		if (pState->IsCurCategory(0x29))
			m_DistanceToGround = TraceDistance * CollisionInfo.t;
		else
			m_DistanceToGround = TraceDistance * CollisionInfo.t - GCORE_REAL(20.0);
		m_DistanceToGround = MClamp(m_DistanceToGround, 0.0f, 1.0e38f);
		m_floorNormal = CollisionInfo.normal;
		m_lastGroundContactPoint = CollisionInfo.contactPoint;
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
			m_DistanceToGround = 0.0f;
			pScriptData->flags |= 1;
			if (m_applyGravity || pScriptData->m_grappleManager->IsDriver())
			{
				if (MAbs(CollisionInfo.contactPoint.y - CharacterMatrix.rl.y) > GCORE_REAL(0.0))
					Movement.Set(0.0f, CollisionInfo.contactPoint.y - CharacterMatrix.rl.y, 0.0f);
			}
			return true;
		}
	}
	else
	{
		m_DistanceToGround = 1.0e38f;
		if (TGO::Hier_GetParent(this))
			TGO::Hier_SetParent(0, this);
	}
	return false;
}

































































































































void ICharacterSilentHill::EnableFootIK(bool bEnable) // FUNCTION: SHH 0x10cd4c30 // FUNCTION: SHH360 0x82a3d0f8
{
	if (m_pFootIK)
		m_pFootIK->m_footIKData.m_footPlacementOn = bEnable;
}


void ICharacterSilentHill::Teleport(const TMatrix4& matrix, bool affectRotation, bool affectCamera, bool bClearSequence, bool onGround, bool removeController, bool bNotifyAI) // FUNCTION: SHH 0x10cd4c60 // FUNCTION: SHH360 0x82a3d110
{
	ICharacter::Teleport(matrix, affectRotation, affectCamera, bClearSequence, onGround, removeController, bNotifyAI);
	if (m_pFootIK)
		m_pFootIK->Teleport();
}




















THeldItemIK::THeldItemIK(void* skelInst, ICharacterSilentHill* pCharacter) // FUNCTION: SHH 0x10cd4cc0 // FUNCTION: SHH360 0x82a3e458
	: HavokAnimationAPI::THavokIKTwoJoint(skelInst), m_pCharacter(pCharacter), m_LeftArmEnabled(false), m_RightArmEnabled(false), m_idLeftArmIK(-1), m_idRightArmIK(-1)
{
	Init();
}




void THeldItemIK::Init() // FUNCTION: SHH 0x10cd4d50 // FUNCTION: SHH360 0x82a3d160
{
	const TCharacterBoneInfoSilentHill* pBoneInfo = (const TCharacterBoneInfoSilentHill*)m_pCharacter->GetBoneInfo();
	if (!pBoneInfo)
		return;

	m_TwoJointIKData.m_firstJointIdx = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_leftShoulderJoint);
	m_TwoJointIKData.m_secondJointIdx = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_leftElbowJoint);
	m_TwoJointIKData.m_endBoneIdx = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_leftHandBone);
	m_idLeftArmIK = (short)TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_leftArmIKBone);

	m_TwoJointIKData.m_hingeAxisLS.Set(1.0f, 0.0f, 0.0f);
	m_TwoJointIKData.m_cosineMinHingeAngle = 1.0f;
	m_TwoJointIKData.m_cosineMaxHingeAngle = -1.0f;
	m_TwoJointIKData.m_firstJointIkGain = 1.0f;
	m_TwoJointIKData.m_secondJointIkGain = 1.0f;

	m_LeftArmEnabled = true;
	if (m_TwoJointIKData.m_firstJointIdx < 0 || m_TwoJointIKData.m_secondJointIdx < 0 || m_TwoJointIKData.m_endBoneIdx < 0 || m_idLeftArmIK < 0)
	{
		m_LeftArmEnabled = false;
		Log("Unable to find Left-Arm IK bones.  Left-Arm IK will be disabled!");
	}

	m_RightArmTwoJointIKData.m_firstJointIdx = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_rightShoulderJoint);
	m_RightArmTwoJointIKData.m_secondJointIdx = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_rightElbowJoint);
	m_RightArmTwoJointIKData.m_endBoneIdx = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_rightHandBone);
	m_idRightArmIK = (short)TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_rightArmIKBone);

	m_RightArmTwoJointIKData.m_hingeAxisLS.Set(-1.0f, 0.0f, 0.0f);
	m_RightArmTwoJointIKData.m_cosineMinHingeAngle = 1.0f;
	m_RightArmTwoJointIKData.m_cosineMaxHingeAngle = -1.0f;
	m_RightArmTwoJointIKData.m_firstJointIkGain = 1.0f;
	m_RightArmTwoJointIKData.m_secondJointIkGain = 1.0f;

	m_RightArmEnabled = true;
	if (m_RightArmTwoJointIKData.m_firstJointIdx < 0 || m_RightArmTwoJointIKData.m_secondJointIdx < 0 || m_RightArmTwoJointIKData.m_endBoneIdx < 0 || m_idRightArmIK < 0)
	{
		m_RightArmEnabled = false;
		Log("Unable to find Right-Arm IK bones.  Right-Arm IK will be disabled!");
	}
}





































void THeldItemIK::Update(float Elapsed) // FUNCTION: SHH 0x10cd5090 // FUNCTION: SHH360 0x82a3d370
{
	if (!m_LeftArmEnabled && !m_RightArmEnabled)
		return;
	if (m_pCharacter->m_bTwoHandWeaponIKEnabled)
	{
		if (m_pCharacter->Inventory()->HeldItem())
		{
			int hand = m_pCharacter->Inventory()->HeldHand();
			if (m_LeftArmEnabled && hand == 1)
			{
				GCORE_UNINITIALIZED_MATRIX(m4AttachBone);
				TAnimationAPI::Skel_GetBoneTransformInModelSpace(m_SkelInst, m_idLeftArmIK, m4AttachBone);
				m_TwoJointIKData.m_endTargetMS = m4AttachBone.rl;
				SolveTwoJointIK(m_TwoJointIKData);
			}
			if (m_RightArmEnabled && hand == 0)
			{
				GCORE_UNINITIALIZED_MATRIX(m4AttachBone);
				TAnimationAPI::Skel_GetBoneTransformInModelSpace(m_SkelInst, m_idRightArmIK, m4AttachBone);
				m_RightArmTwoJointIKData.m_endTargetMS = m4AttachBone.rl;
				SolveTwoJointIK(m_RightArmTwoJointIKData);
			}
		}
	}
}







































TFootIK::TFootIK(void* skelInst, ICharacterSilentHill* pCharacter) // FUNCTION: SHH 0x10cd5260 // FUNCTION: SHH360 0x82a3e520
	: HavokAnimationAPI::THavokIKFoot(skelInst), m_pCharacter(pCharacter)
{
	Init();
}




void TFootIK::Init() // FUNCTION: SHH 0x10cd52d0 // FUNCTION: SHH360 0x82a3d498
{
	TIDString charname(m_pCharacter->pBaseInformation->m_ScriptName);
	ICharacterVariationManager* pMgr = (ICharacterVariationManager*)ICharacterVariationManager::GetSingleton();
	TIDString idsBoneName;

	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("leftthigh"));
	m_footIKData.m_leftHipBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("leftknee"));
	m_footIKData.m_leftKneeBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("leftankle"));
	m_footIKData.m_leftAnkleBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("leftball"));
	m_footIKData.m_leftBallBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("rightthigh"));
	m_footIKData.m_rightHipBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("rightknee"));
	m_footIKData.m_rightKneeBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("rightankle"));
	m_footIKData.m_rightAnkleBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("rightball"));
	m_footIKData.m_rightBallBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);

	ICharacterVariationManager::TXML::TIKTuningParameters tuningParams;
	pMgr->GetIKTuningParameters(tuningParams, charname);

	m_footIKData.m_toeBoneScalar = tuningParams.m_toeBoneScalar;
	m_footIKData.m_KneeTmInvertRtVec = tuningParams.m_KneeTmInvertRtVec;
	m_footIKData.m_cosineMaxKneeAngle = cosf(tuningParams.m_MaxKneeAngle * 0.017453292f);
	m_footIKData.m_cosineMinKneeAngle = cosf(tuningParams.m_MinKneeAngle * 0.017453292f);
	m_footIKData.m_footPlacementOn = tuningParams.m_footPlacementOn;
	m_footIKData.m_footPlantedAnkleHeightMS = tuningParams.m_footPlantedAnkleHeightMS;
	m_footIKData.m_footRaisedAnkleHeightMS = tuningParams.m_footRaisedAnkleHeightMS;
	m_footIKData.m_footPlantedGain = tuningParams.m_footPlantedGain;
	m_footIKData.m_footRaisedGain = tuningParams.m_footRaisedGain;
	m_footIKData.m_groundAscendingGain = tuningParams.m_groundAscendingGain;
	m_footIKData.m_groundDescendingGain = tuningParams.m_groundDescendingGain;
	m_footIKData.m_maxAnkleHeightMS = tuningParams.m_maxAnkleHeightMS;
	m_footIKData.m_minAnkleHeightMS = tuningParams.m_minAnkleHeightMS;
	m_footIKData.m_raycastDistanceDown = tuningParams.m_raycastDistanceDown;
	m_footIKData.m_raycastDistanceUp = tuningParams.m_raycastDistanceUp;
	m_footIKData.m_onOffGain = tuningParams.m_onOffGain;

	if (m_footIKData.m_leftHipBoneId < 0 || m_footIKData.m_leftKneeBoneId < 0 || m_footIKData.m_leftAnkleBoneId < 0 || m_footIKData.m_leftBallBoneId < 0 ||
		m_footIKData.m_rightHipBoneId < 0 || m_footIKData.m_rightKneeBoneId < 0 || m_footIKData.m_rightAnkleBoneId < 0 || m_footIKData.m_rightBallBoneId < 0)
	{
		m_footIKData.m_footPlacementOn = false;
		Log("Unable to find Foot IK bones.  Foot IK will be disabled!");
	}
}


void ICharacterSilentHill::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10cd5a00 // FUNCTION: SHH360 0x82a3d928
{
	if (eEvent == MAPEVENT_Unload)
	{
		if (!Mem_DataIsInGlobalHeap(m_pSwarmAttachmentManager))
		{
			delete m_pSwarmAttachmentManager;
			m_pSwarmAttachmentManager = 0;
		}
	}

	ICharacter::Singleton_OnMapEvent(szMapName, eEvent, flags);
}

#ifndef _XBOX
void ICharacterSilentHill::UnGhost() // FUNCTION: SHH 0x10cd2c60
{
	ICharacter::UnGhost();
	if (GetAI() && GetAI()->GetAttributes()->Get_CharClass() == static_cast<EAICharClass>(CHARCLASS_Asphyxia) && !m_pInteractiveMesh && !IStandard->base.pIF->pRes->IsGameReinitializing() && m_script && m_script->GetCurrentState() && !Cine_IsPlaying())
	{
		m_script->Script_ExecuteScript(TIDStringLiteral("CallBlendFromCommittedState"), 0);
	}
	if (m_physicsRep && m_physicsRep->GetCharacterProxy() && TManager_SilentHill::IsCinematicLevel())
		m_physicsRep->GetCharacterProxy()->SetEnabled(false);
}

void ICharacterSilentHill::InitInLevel() // FUNCTION: SHH 0x10cd2bf0
{
	ICharacter::InitInLevel();
	if (m_physicsRep && m_physicsRep->GetCharacterProxy() && TManager_SilentHill::IsCinematicLevel())
		m_physicsRep->GetCharacterProxy()->SetEnabled(false);
}
#endif
// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10cd6870 ??_GTCharacterBoneInfoSilentHill@@UAEPAXI@Z // FUNCTION: SHH360 0x82a3db78
// FUNCTION: SHH 0x10cd68b0 ??1TAISilentHill@@QAE@XZ // FUNCTION: SHH360 0x82a3f420

// FUNCTION: SHH 0x10cd69f0 ??1TAIBrainSHV@@UAE@XZ // FUNCTION: SHH360 0x82a3c6c8
// FUNCTION: SHH 0x10cd6a10 ??1TAIAttributesSHV@@UAE@XZ // FUNCTION: SHH360 0x82a3c6d0
// FUNCTION: SHH 0x10cd6a30 ?GetTypeInfo@ICharacterSilentHill@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a3f580
// FUNCTION: SHH 0x10cd6a60 ?GetParentTypeInfo@ICharacterSilentHill@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a3f5b8
// FUNCTION: SHH 0x10cd6a90 ?GetTypeName@ICharacterSilentHill@@UAEPBDXZ // FUNCTION: SHH360 0x82a3f568
// FUNCTION: SHH 0x10cd6ab0 ?IsEditorType@ICharacterSilentHill@@UBE_NXZ // FUNCTION: SHH360 0x82a3f578
// FUNCTION: SHH 0x10cd6ac0 ??_GICharacterSilentHill@@UAEPAXI@Z // FUNCTION: SHH360 0x82a3f7a0
// FUNCTION: SHH 0x10cd6b00 ??1TLookAtTargetTracker@@UAE@XZ // FUNCTION: SHH360 0x82a3f238
// FUNCTION: SHH 0x10cd6b70 ??1TTargetConditionBase@@UAE@XZ
// FUNCTION: SHH 0x10cd6b90 ??1TObjectTrackingInfo@@QAE@XZ // FUNCTION: SHH360 0x82a3dbc8
// FUNCTION: SHH 0x10cd6ba0 ??_ETHeldItemIK@@UAEPAXI@Z // FUNCTION: SHH360 0x82a3e4d0
// FUNCTION: SHH 0x10cd6be0 ??_ETFootIK@@UAEPAXI@Z // FUNCTION: SHH360 0x82a3e580
// FUNCTION: SHH 0x10cd6c20 ??1?$TArray@UTObjectTrackingInfo@@@@UAE@XZ // FUNCTION: SHH360 0x82a3f010
// FUNCTION: SHH 0x10cd6d50 ?OnHeapSwitch@?$TArray@UTObjectTrackingInfo@@@@UAEXXZ // FUNCTION: SHH360 0x82a3f088
// FUNCTION: SHH 0x10cd6d90 ?OnHeapReset@?$TArray@UTObjectTrackingInfo@@@@UAEXXZ // FUNCTION: SHH360 0x82a3f0a8
// FUNCTION: SHH 0x10cd6e90 ??1?$IInstancePtr@UIDialogueTree@@@@QAE@XZ // FUNCTION: SHH360 0x82a3db20
template IInstancePtr<IDialogueTree>::~IInstancePtr();
// FUNCTION: SHH 0x10cd6ea0 ??$Prop_AddInstPtr@UIDialogueTree@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIDialogueTree@@@@G@Z // FUNCTION: SHH360 0x82a3f278
// FUNCTION: SHH 0x10cd6f60 ??$rtti_cast@UICharacterSilentHill@@@@YAPAUICharacterSilentHill@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82a3e6b8
// FUNCTION: SHH 0x10cd6fd0 ??_E?$TArray@UTObjectTrackingInfo@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a3f110
// FUNCTION: SHH 0x10cd7010 ?CreateInstance@?$TScriptDefTemplate@UICharacterSilentHill@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a3d9e8
// FUNCTION: SHH 0x10cd7190 ?GetTypeInfo@?$TScriptDefTemplate@UICharacterSilentHill@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a3e5d0
// FUNCTION: SHH 0x10cd71c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharacterSilentHill@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a3f6a8
// FUNCTION: SHH 0x10cd7360 ??_G?$TScriptDefTemplate@UICharacterSilentHill@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a3dac0

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x82a3c6c0 ?GetBoneInfo@ICharacter@@QBAPBUTCharacterBoneInfo@@XZ
// FUNCTION: SHH360 0x82a3c6d8 ?GetRTTIName@IDialogueTree@@SAPBDXZ
// FUNCTION: SHH360 0x82a3c6e8 ?GetLastHeld@TCharacterInventory@@QAAHXZ
// FUNCTION: SHH360 0x82a3c6f0 ?GetCurrentBound@ISilentHillTextMessageBound@@SAPAU1@XZ
// FUNCTION: SHH360 0x82a3c800 ??1?$TScriptDefTemplate@UICharacterSilentHill@@@@UAA@XZ
// FUNCTION: SHH360 0x82a3c870 ??_GTSwarmAttachmentManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a3d9a0 ??0?$TScriptDefTemplate@UICharacterSilentHill@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82a3db10 ??0?$IInstancePtr@UIDialogueTree@@@@QAA@XZ
// FUNCTION: SHH360 0x82a3db28 ?Begin@?$TArray@UTObjectTrackingInfo@@@@QAAPAUTObjectTrackingInfo@@XZ
// FUNCTION: SHH360 0x82a3db30 ?GetPtr@?$IInstancePtr@UIDialogueTree@@@@QBAPAUIDialogueTree@@XZ
// FUNCTION: SHH360 0x82a3db38 ?Length@?$TArray@UTObjectTrackingInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x82a3db40 ?GetRTTI@IDialogueTree@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a3e4c8 ??1THeldItemIK@@UAA@XZ
// FUNCTION: SHH360 0x82a3e578 ??1TFootIK@@UAA@XZ
// FUNCTION: SHH360 0x82a3e608 ??$?8UIDialogueTree@@@@YA_NABU?$IInstancePtr@UIDialogueTree@@@@PAUIDialogueTree@@@Z
// FUNCTION: SHH360 0x82a3e648 ??$rtti_cast@UTInstRenderDataMesh@@@@YAPAUTInstRenderDataMesh@@PAUTRTTI@@@Z
// FUNCTION: SHH360 0x82a3e728 ?End@?$TArray@UTObjectTrackingInfo@@@@QAAPAUTObjectTrackingInfo@@XZ
// FUNCTION: SHH360 0x82a3e748 ??_GTObjectTrackingInfo@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a3ef08 ??$DestroyOpt@PAUTObjectTrackingInfo@@@detail@opt@@YAXPAUTObjectTrackingInfo@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a3f008 ??$Destroy@PAUTObjectTrackingInfo@@@opt@@YAXPAUTObjectTrackingInfo@@0@Z

// FUNCTION: SHH360 0x83195948 static ??__E__s_ICharacterSilentHillScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e02a0 static ??__F__s_ICharacterSilentHillScriptDef@@YAXXZ
