// flags: /D GCORE_IMPORT
#include "SHV_SwarmCharacter.h"
#include "SHV_BaseState_Interaction.h"
#include "SHV_SwarmState_Idle.h"
#include "SHV_SwarmState_Nav.h"
#include "SHV_SwarmState_Fly.h"
#include "SHV_SwarmState_Fall.h"
#include "SHV_SwarmState_Death.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
#include "../../SrcCore/GCore/AIBrain.h"
#include "../GGame_SilentHill/SHV_AIAttributesSHV.h"
#include "../GGame_SilentHill/SHV_AIEnumValues.h"
#include "IWoundManager.h"
// FUNCTION: SHH 0x109c9cb0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Swarm@@@scripting@@UAEPAUTScriptCharacter@2@XZ // FUNCTION: SHH360 0x82d23d90
static scripting::TScriptCharacterDefImpl<char_script_Swarm> tmp_cs_Swarm_("Swarm"); bool char_script_Swarm::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_Swarm) // FUNCTION: SHH 0x109c48b0 // FUNCTION: SHH 0x109c4930 // FUNCTION: SHH360 0x82d24110 // FUNCTION: SHH360 0x82d25310 // FUNCTION: SHH360 0x82d23c90
	m_classInfo->m_attackTable.Add("a_Swarm");
	m_classInfo->m_reactionTable.Add("r_human");
	m_classInfo->m_bodyTable = "b_swarm";
	m_classInfo->m_soundTable = "s_Swarm";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Swarm";
	m_classInfo->m_categories.Add("Swarm");



}
void char_script_Swarm::AddStates() // FUNCTION: SHH 0x109c49e0 // FUNCTION: SHH360 0x82d24d98
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);
	TScriptState_interaction<char_script_Swarm>* new_state_interaction = new TScriptState_interaction<char_script_Swarm>(this); AddState(new_state_interaction); // FUNCTION: SHH360 0x82d24180 // FUNCTION: SHH360 0x82d243a0
	TScriptState_swarm_idle<char_script_Swarm>* new_state_swarm_idle = new TScriptState_swarm_idle<char_script_Swarm>(this); AddState(new_state_swarm_idle); // FUNCTION: SHH360 0x82d243e8 // FUNCTION: SHH360 0x82d244d0
	TScriptState_swarm_nav<char_script_Swarm>* new_state_swarm_nav = new TScriptState_swarm_nav<char_script_Swarm>(this); AddState(new_state_swarm_nav); // FUNCTION: SHH360 0x82d244e0 // FUNCTION: SHH360 0x82d24638
	TScriptState_swarm_fly<char_script_Swarm>* new_state_swarm_fly = new TScriptState_swarm_fly<char_script_Swarm>(this); AddState(new_state_swarm_fly); // FUNCTION: SHH360 0x82d24648 // FUNCTION: SHH360 0x82d247e8
	TScriptState_swarm_fall<char_script_Swarm>* new_state_swarm_fall = new TScriptState_swarm_fall<char_script_Swarm>(this); AddState(new_state_swarm_fall); // FUNCTION: SHH360 0x82d247f8 // FUNCTION: SHH360 0x82d249b8
	TScriptState_swarm_death<char_script_Swarm>* new_state_swarm_death = new TScriptState_swarm_death<char_script_Swarm>(this); AddState(new_state_swarm_death); // FUNCTION: SHH360 0x82d249c8 // FUNCTION: SHH360 0x82d24ba0

}
void char_script_Swarm::InitCollision() // FUNCTION: SHH 0x109c4d80 // FUNCTION: SHH360 0x82d220d8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);

	m_capsule_Dbind_neck = DefineCollisionCapsule("Dbind_neck", 0x1f0);
	m_capsule_Dbind_spine = DefineCollisionCapsule("Dbind_spine", 0x1f0);

}
void char_script_Swarm::PreCache() // FUNCTION: SHH 0x109c4dd0 // FUNCTION: SHH360 0x82d22130
{
	parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_SWARMATTACH"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_SWARMSUCK"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_SWARMDETACH"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_DUST_SWARMIMPACT"));
	c.SoundPreCache("swarm");
}
void char_script_Swarm::InitScript() // FUNCTION: SHH 0x109c4f10 // FUNCTION: SHH360 0x82d22200
{
	parent::InitScript(); SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);
	c.SoundCache("swarm", -1);
	c.Health_InitialSetup(5.0f, 5.0f);
	c.Stun_Setup(10.0f, 10.0f);
	c.Health_SetCritical(5.0f);
	if (!c.AI_GetAttributesSHV().Get_FlyingCharacter())
		c.bIsFlyer = true; // original sets true in both branches
	else
		c.bIsFlyer = true;
	if (c.bIsFlyer)
	{
		c.OverrideSequence(sq_idx_Swarm_IMS_8fWall_JumpDown, sq_idx_Swarm_IMS_8fWall_FlyDown);
		c.OverrideSequence(sq_idx_Swarm_IMS_8fWall_JumpUp, sq_idx_Swarm_IMS_8fWall_FlyUp);
		c.OverrideSequence(sq_idx_Swarm_IMS_12fWall_JumpDown, sq_idx_Swarm_IMS_12fWall_FlyDown);
	}
	else
	{
		c.OverrideSequence(sq_idx_Swarm_IMS_8fWall_JumpDown, sq_idx_Swarm_IMS_8fWall_CrawlDown);
		c.OverrideSequence(sq_idx_Swarm_IMS_12fWall_JumpDown, sq_idx_Swarm_IMS_12fWall_CrawlDown);
	}
	c.Swarm_RegisterAttachment("bind_head", 1.0f, sq_idx_Swarm_ATT_Land_Head, "GA_Swarm_Remove_Head");
	c.Swarm_RegisterAttachment("bind_rightArmRoll1", 2.0f, sq_idx_Swarm_ATT_Land_RightArm, "GA_Swarm_Remove_RightArm");
	c.Swarm_RegisterAttachment("bind_spine4", 3.0f, sq_idx_Swarm_ATT_Land_LeftArm, "GA_Swarm_Remove_LeftArm");
	c.Swarm_RegisterAttachment("bind_rightUpLegRoll", 4.0f, sq_idx_Swarm_ATT_Land_RightLeg, "GA_Swarm_Remove_RightLeg");
	c.Swarm_RegisterAttachment("bind_leftLeg", 5.0f, sq_idx_Swarm_ATT_Land_LeftLeg, "GA_Swarm_Remove_LeftLeg");
	c.Swarm_RegisterAttachment("bind_rightLeg", 6.0f, sq_idx_Swarm_ATT_Land_RightLeg2, "GA_Swarm_Remove_RightLeg2");
	c.Swarm_RegisterAttachment("bind_leftUpLegRoll", 7.0f, sq_idx_Swarm_ATT_Land_LeftLeg2, "GA_Swarm_Remove_LeftLeg2");
	c.Swarm_AllAttachmentsRegistered();
}
void char_script_Swarm::InitInLevel() // FUNCTION: SHH 0x109c5140 // FUNCTION: SHH360 0x82d22400
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Swarm); }

void char_script_Swarm::StartFX() // FUNCTION: SHH 0x109c5160 // FUNCTION: SHH360 0x82d22408
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Swarm); }

void char_script_Swarm::StopFX() // FUNCTION: SHH 0x109c5180 // FUNCTION: SHH360 0x82d22410
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Swarm); }

void char_script_Swarm::TickScript(float elapsed) // FUNCTION: SHH 0x109c51a0 // FUNCTION: SHH360 0x82d22418
{
	parent::TickScript(elapsed);
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);




	bool bAttached = c.Swarm_AmIAttached();

	if (bAttached)
		c.AI_DisallowFightOwnership(60.0f);
	else
		c.AI_DisallowFightOwnership(0.0f);


	if (bAttached != c.bWasAttached)
		c.AI_InvalidateFightOwner();
	c.bWasAttached = bAttached;




}
bool char_script_Swarm::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x109c5220 // FUNCTION: SHH360 0x82d22480
{ SCRIPT_CHARACTER_CONTEXT(char_script_Swarm); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }
void char_script_Swarm::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x109c5270 // FUNCTION: SHH360 0x82d224a8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm); parent::ExecuteCommonMoves(elapsed);
	if (!c.IsSqCat(_sqcat_inair, -1) && c.Swarm_AreAttachmentPointsAvailable() && c.tAttackDelay.time <= 0.0)
	{
		c.AI_Blend(c.gbCommand_WasOn(5, 5, 0, 2), sq_idx_Swarm_Grapple_Tell, 0, 6, true, 24);
	}
}
bool char_script_Swarm::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x109c5300 // FUNCTION: SHH360 0x82d22560
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_Swarm::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x109c5330 // FUNCTION: SHH360 0x82d22568
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event)
		{
		}
		break;
	case ACTIONTYPE_AttackMeleeWait:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_IgnoreQuadrantToAttack(true);
			break;
		case SE_ActionTick:
		{
			c.AI_GetAttributes().Set_StalkIdlePercentage(1.0f);
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			float facingAngle = c.grFacingAngle(c.Target_Dir(c.stalkTarget)) - c.grFacingAngle(grCharFacingDir(0));
			if (facingAngle < 30.0 || facingAngle > -30.0) // original bug: || instead of &&
				c.Rotate_FaceTarget(Brain.Get_TargetObject(), 360.0f, 0, 0.0f);
			break;
		}
		}
		break;
	case ACTIONTYPE_AttackMelee:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_IgnoreQuadrantToAttack(true);
			break;
		case SE_ActionTick:
		{
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			float facingAngle = c.grFacingAngle(c.Target_Dir(c.stalkTarget)) - c.grFacingAngle(grCharFacingDir(0));
			if (facingAngle < 30.0 || facingAngle > -30.0) // original bug: || instead of &&
				c.Rotate_FaceTarget(Brain.Get_TargetObject(), 360.0f, 0, 0.0f);
			break;
		}
		}
		break;
	case ACTIONTYPE_ApproachEnemy:
		switch (event)
		{
		break;
		case SE_ActionStart:
			Brain.Set_MovementRigidity(10.0f);
			Brain.Set_MovementUrgency(MOVEURGENCY_Run);
			break;
		case SE_ActionTick:
			c.Idle_UpdateAIInput(Brain, 1.0f);
			break;
		}
		break;
	case ACTIONTYPE_FaceTarget:
		switch (event)
		{
		break;
		case SE_ActionTick:
		{
			float facingAngle = c.grFacingAngle(c.Target_Dir(c.stalkTarget)) - c.grFacingAngle(grCharFacingDir(0));
			if (facingAngle > 30.0 || facingAngle < -30.0)
				c.AI_PressMovementWorld(c.Target_Dir(c.stalkTarget), 1.0f, false);
			else
				c.Rotate_FaceTarget(Brain.Get_TargetObject(), 90.0f, 0, 0.0f);
			break;
		}
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
}
bool char_script_Swarm::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x109c5800 // FUNCTION: SHH360 0x82d22930
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);
	if (ScriptName == TIDStringLiteral("IsSwarm"))
	{
		c.IMS_ScriptOverride(true);
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
	}
	if (ScriptName == TIDStringLiteral("ExplodeBug"))
	{
#ifdef _XBOX
		if (c.Swarm_AmIAttached())
			c.Swarm_HurtPlayer(2);
#endif
		c.Swarm_DetachMyself();
		GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SWM_Pistol"), TIDStringLiteral("bind_tail"));
		c.SwitchState(13, false);
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
	}
	return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}
void char_script_Swarm::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109c5ab0 // FUNCTION: SHH360 0x82d22ad8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);
	if (damageType == TIDStringLiteral("Nurse"))
		damageType = TIDStringLiteral("SWM_Pistol");

	if (damageType == TIDStringLiteral("Undetermined"))
	{
		if (!weaponName.IsEmpty())
		{
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("largeknife"))
					damageType = TIDStringLiteral("SWM_Pistol");
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("nurseknife"))
					damageType = TIDStringLiteral("SWM_Pistol");
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("pipe"))
					damageType = TIDStringLiteral("SWM_Pistol");
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("axe"))
					damageType = TIDStringLiteral("SWM_Pistol");
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("saw"))
					damageType = TIDStringLiteral("SWM_Pistol");
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("pistol"))
					damageType = TIDStringLiteral("SWM_Pistol");
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("shotgun"))
					damageType = TIDStringLiteral("SWM_Pistol");
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("rifle"))
					damageType = TIDStringLiteral("SWM_Pistol");
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("laser"))
					damageType = TIDStringLiteral("SWM_Pistol");
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("Pistol_Bullet"))
					damageType = TIDStringLiteral("SWM_Pistol");
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("Rifle_Bullet"))
					damageType = TIDStringLiteral("SWM_Rifle");
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("Laser_Blast"))
					damageType = TIDStringLiteral("SWM_Laser");
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && weaponName == TIDStringLiteral("Shotgun_Shell"))
				{
					damageType = TIDStringLiteral("SWM_Rifle");
					if (c.tShotgunHitTimer.time < 0.2f)
						bHandled = true;
					else
						c.tShotgunHitTimer = 0.0f;
				}
		}

		if (attackerCharacterClass != CHARCLASS_INVALID)
		{
			if (damageType == TIDStringLiteral("Undetermined"))
				if (!bHandled && attackerCharacterClass == CHARCLASS_Alex)
					damageType = TIDStringLiteral("SWM_Bruise");
		}
	}

	if (damageType == TIDStringLiteral("Undetermined"))
		bHandled = true;

	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
void char_script_Swarm::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109c7d00 // FUNCTION: SHH360 0x82d23a48
{ SCRIPT_CHARACTER_CONTEXT(char_script_Swarm); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }

void char_script_Swarm::TickStateManager(float elapsed) // FUNCTION: SHH 0x109c7d50 // FUNCTION: SHH360 0x82d23a88
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}



void char_script_Swarm::UpdateVariables(float elapsed) // FUNCTION: SHH 0x109c7dd0 // FUNCTION: SHH360 0x82d23b18
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);

	parent::UpdateVariables(elapsed);


	c.tAttackDelay--;
}




void char_script_Swarm::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x109c7e10 // FUNCTION: SHH360 0x82d23b58
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);


	parent::ExecuteFirstScriptTick(elapsed);


	c.Coll_EnableDefensive(c.m_capsule_Dbind_spine, false);

}




void char_script_Swarm::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x109c7e50 // FUNCTION: SHH360 0x82d23b98
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);
	parent::ExecuteConditionalScripts(elapsed);
	c.Phys_SetCharacterCollision(false);
	if (!(c.Health_GetPoints() > 0.0f))
	{
		c.SetStickToGround(true);
		if (c.IsOnGround())
		{
			c.Phys_SetVeloc(0.0f, 0.0f, 0.0f);
			c.Phys_ScaleMyGravity(0.0f);
		}
	}
}

void char_script_Swarm::Bounds_Update() // FUNCTION: SHH 0x109c7ee0 // FUNCTION: SHH360 0x82d23c30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);






}

void char_script_Swarm::Swarm_Death_UpdateState() // FUNCTION: SHH 0x109c7f00 // FUNCTION: SHH360 0x82d23c38
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);
	c.Coll_EnableAllOffensive(false);
	c.Coll_EnableAllDefensive(false);
	c.Phys_SetCharacterCollision(false);
	c.EnableNormalGravity(true);







}

// Header-owned state methods in this object:
// FUNCTION: SHH 0x109c8ce0 ?Init@?$TScriptState_interaction@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d241b0
// FUNCTION: SHH 0x109c8d00 ?Enter@?$TScriptState_interaction@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d241b8
// FUNCTION: SHH 0x109c8d70 ?Exit@?$TScriptState_interaction@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24228
// FUNCTION: SHH 0x109c8dd0 ?SetAnim@?$TScriptState_interaction@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24288
// FUNCTION: SHH 0x109c8df0 ?ScoreControl@?$TScriptState_interaction@Uchar_script_Swarm@@@@UAE_NXZ // FUNCTION: SHH360 0x82d24290
// FUNCTION: SHH 0x109c8e10 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d24298
// FUNCTION: SHH 0x109c8e90 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d24318
// FUNCTION: SHH 0x109c8eb0 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d24320
// FUNCTION: SHH 0x109c8f30 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Swarm@@@scripting@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82d25038
// FUNCTION: SHH 0x109c8f60 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Swarm@@@scripting@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82d25070
// FUNCTION: SHH 0x109c8fe0 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Swarm@@@scripting@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82d243b0
// FUNCTION: SHH 0x109c9010 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Swarm@@@scripting@@UAEPBDXZ // FUNCTION: SHH360 0x82d23e50
// FUNCTION: SHH 0x109c9030 ?Init@?$TScriptState_swarm_idle@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24418
// FUNCTION: SHH 0x109c9050 ?Enter@?$TScriptState_swarm_idle@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24420
// FUNCTION: SHH 0x109c9090 ?Exit@?$TScriptState_swarm_idle@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24430
// FUNCTION: SHH 0x109c90b0 ?SetAnim@?$TScriptState_swarm_idle@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24438
// FUNCTION: SHH 0x109c90f0 ?ScoreControl@?$TScriptState_swarm_idle@Uchar_script_Swarm@@@@UAE_NXZ // FUNCTION: SHH360 0x82d24458
// FUNCTION: SHH 0x109c9110 ?ExecuteNavigation@?$TScriptState_swarm_idle@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d24460
// FUNCTION: SHH 0x109c9160 ?ExecuteMoves@?$TScriptState_swarm_idle@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d244c0
// FUNCTION: SHH 0x109c9180 ?DuringCommitted@?$TScriptState_swarm_idle@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d244c8
// FUNCTION: SHH 0x109c91a0 ?Init@?$TScriptState_swarm_nav@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24510
// FUNCTION: SHH 0x109c91c0 ?Enter@?$TScriptState_swarm_nav@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24518
// FUNCTION: SHH 0x109c9200 ?Exit@?$TScriptState_swarm_nav@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24558
// FUNCTION: SHH 0x109c9240 ?SetAnim@?$TScriptState_swarm_nav@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d245a0
// FUNCTION: SHH 0x109c9280 ?ScoreControl@?$TScriptState_swarm_nav@Uchar_script_Swarm@@@@UAE_NXZ // FUNCTION: SHH360 0x82d245c0
// FUNCTION: SHH 0x109c92f0 ?ExecuteNavigation@?$TScriptState_swarm_nav@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d245f0
// FUNCTION: SHH 0x109c9330 ?ExecuteMoves@?$TScriptState_swarm_nav@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d24628
// FUNCTION: SHH 0x109c9350 ?DuringCommitted@?$TScriptState_swarm_nav@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d24630
// FUNCTION: SHH 0x109c9370 ?Init@?$TScriptState_swarm_fly@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24690
// FUNCTION: SHH 0x109c93d0 ?Enter@?$TScriptState_swarm_fly@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d246f8
// FUNCTION: SHH 0x109c9410 ?Exit@?$TScriptState_swarm_fly@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24738
// FUNCTION: SHH 0x109c9450 ?SetAnim@?$TScriptState_swarm_fly@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24780
// FUNCTION: SHH 0x109c9490 ?ScoreControl@?$TScriptState_swarm_fly@Uchar_script_Swarm@@@@UAE_NXZ // FUNCTION: SHH360 0x82d25100
// FUNCTION: SHH 0x109c9590 ?ExecuteNavigation@?$TScriptState_swarm_fly@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d247a0
// FUNCTION: SHH 0x109c95d0 ?ExecuteMoves@?$TScriptState_swarm_fly@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d247d8
// FUNCTION: SHH 0x109c95f0 ?DuringCommitted@?$TScriptState_swarm_fly@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d247e0
// FUNCTION: SHH 0x109c9610 ?Init@?$TScriptState_swarm_fall@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24840
// FUNCTION: SHH 0x109c9630 ?Enter@?$TScriptState_swarm_fall@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24848
// FUNCTION: SHH 0x109c9660 ?Exit@?$TScriptState_swarm_fall@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24878
// FUNCTION: SHH 0x109c9690 ?SetAnim@?$TScriptState_swarm_fall@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d248a8
// FUNCTION: SHH 0x109c96e0 ?ScoreControl@?$TScriptState_swarm_fall@Uchar_script_Swarm@@@@UAE_NXZ // FUNCTION: SHH360 0x82d24908
// FUNCTION: SHH 0x109c9760 ?ExecuteNavigation@?$TScriptState_swarm_fall@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d249a0
// FUNCTION: SHH 0x109c9790 ?ExecuteMoves@?$TScriptState_swarm_fall@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d249b0
// FUNCTION: SHH 0x109c97b0 ?DuringCommitted@?$TScriptState_swarm_fall@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d251b0
// FUNCTION: SHH 0x109c98a0 ?Init@?$TScriptState_swarm_death@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d249f8
// FUNCTION: SHH 0x109c98c0 ?Enter@?$TScriptState_swarm_death@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24a00
// FUNCTION: SHH 0x109c99b0 ?Exit@?$TScriptState_swarm_death@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24a88
// FUNCTION: SHH 0x109c99e0 ?SetAnim@?$TScriptState_swarm_death@Uchar_script_Swarm@@@@UAEXXZ // FUNCTION: SHH360 0x82d24a90
// FUNCTION: SHH 0x109c9a10 ?ScoreControl@?$TScriptState_swarm_death@Uchar_script_Swarm@@@@UAE_NXZ // FUNCTION: SHH360 0x82d24a98
// FUNCTION: SHH 0x109c9a70 ?ExecuteNavigation@?$TScriptState_swarm_death@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d24ae8
// FUNCTION: SHH 0x109c9a90 ?ExecuteMoves@?$TScriptState_swarm_death@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d24af0
// FUNCTION: SHH 0x109c9ac0 ?DuringCommitted@?$TScriptState_swarm_death@Uchar_script_Swarm@@@@UAEXM@Z // FUNCTION: SHH360 0x82d24b48

// Compiler-generated in this object:
// FUNCTION: SHH 0x109c9af0 ??_E?$TScriptState_interaction@Uchar_script_Swarm@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d24bb0
// FUNCTION: SHH 0x109c9b30 ??_E?$TScriptState_swarm_idle@Uchar_script_Swarm@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d24bf8
// FUNCTION: SHH 0x109c9b70 ??_G?$TScriptState_swarm_nav@Uchar_script_Swarm@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d24c40
// FUNCTION: SHH 0x109c9bb0 ??_G?$TScriptState_swarm_fly@Uchar_script_Swarm@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d24c88
// FUNCTION: SHH 0x109c9bf0 ??_E?$TScriptState_swarm_fall@Uchar_script_Swarm@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d24cd0
// FUNCTION: SHH 0x109c9c30 ??_E?$TScriptState_swarm_death@Uchar_script_Swarm@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d24d18
// FUNCTION: SHH 0x109c9c70 ??_E?$TScriptStateImpl@Uchar_script_Swarm@@@scripting@@UAEPAXI@Z // FUNCTION: SHH360 0x82d23e60
// FUNCTION: SHH 0x109ca0c0 ??_Echar_script_Swarm@@UAEPAXI@Z // FUNCTION: SHH360 0x82d240b0

// FUNCTION: SHH360 0x82d23e20 ??1?$TScriptStateImpl@Uchar_script_Swarm@@@scripting@@UAA@XZ
// FUNCTION: SHH360 0x82d23e30 ??0?$TScriptStateImpl@Uchar_script_Swarm@@@scripting@@QAA@PAUchar_script_Swarm@@PBDIH@Z
// FUNCTION: SHH360 0x82d23ea8 ?GetRTTIName@?$TScriptStateImpl@Uchar_script_Swarm@@@scripting@@SAPBDXZ
// FUNCTION: SHH360 0x82d24d60 ?GetRTTI@?$TScriptStateImpl@Uchar_script_Swarm@@@scripting@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82d220c8 ?Set_StalkIdlePercentage@TAIAttributes@@QAAXM@Z
// FUNCTION: SHH360 0x82d220d0 ?Get_FlyingCharacter@TAIAttributesSHV@@QAA_NXZ
// FUNCTION: SHH360 0x82d23d58 ??1char_script_Swarm@@UAA@XZ

// FUNCTION: SHH360 0x831ba8d0 static ??__Etmp_cs_Swarm_@@YAXXZ
// FUNCTION: SHH360 0x832f5550 static ??__FclassInfo@?1??SetupClassInfo@char_script_Swarm@@UAAXXZ@YAXXZ
