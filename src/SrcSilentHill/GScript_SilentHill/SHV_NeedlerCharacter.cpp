#include "SHV_NeedlerCharacter.h"
#include "GCoreReal.h"
#include "SHV_NeedlerState_Idle.h"
#include "SHV_NeedlerState_Nav.h"
#include "SHV_NeedlerState_Stalk.h"
#include "SHV_NeedlerState_Fall.h"
#include "SHV_NeedlerState_OnElevator.h"
#include "SHV_NightmareState_Death.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
// FUNCTION: SHH 0x109f9130 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Needler@@@scripting@@UAEPAUTScriptCharacter@2@XZ // FUNCTION: SHH360 0x82d460e8
static scripting::TScriptCharacterDefImpl<char_script_Needler> tmp_cs_Needler_("Needler"); bool char_script_Needler::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_Needler) // FUNCTION: SHH 0x109f4580 // FUNCTION: SHH 0x109f4600 // FUNCTION: SHH360 0x82d46508 // FUNCTION: SHH360 0x82d48150 // FUNCTION: SHH360 0x82d45fd0
	m_classInfo->m_attackTable.Add("a_Needler");
	m_classInfo->m_reactionTable.Add("r_Needler");
	m_classInfo->m_bodyTable = "b_Needler";
	m_classInfo->m_soundTable = "s_AxeHead";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Needler";
	m_classInfo->m_categories.Add("Needler");
	RegisterBoneGroup(3, "lArm");
	RegisterBoneGroup(4, "rArm");
	RegisterBoneGroup(14, "head");
	RegisterBoneGroup(24, "lLeg");
	RegisterBoneGroup(25, "rLeg");
	RegisterBoneGroup(1, "upperBody");
	RegisterBoneGroup(2, "lowerBody");
	RegisterBoneGroup(7, "fullBody");
// flags: /D GCORE_IMPORT



}
void char_script_Needler::AddStates() // FUNCTION: SHH 0x109f4720 // FUNCTION: SHH360 0x82d46fe0
{


	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	TScriptState_needler_idle<char_script_Needler>* new_state_needler_idle = new TScriptState_needler_idle<char_script_Needler>(this); AddState(new_state_needler_idle); // FUNCTION: SHH360 0x82d46578 // FUNCTION: SHH360 0x82d46668
	TScriptState_needler_navigation<char_script_Needler>* new_state_needler_navigation = new TScriptState_needler_navigation<char_script_Needler>(this); AddState(new_state_needler_navigation); // FUNCTION: SHH360 0x82d466b0 // FUNCTION: SHH360 0x82d46858
	TScriptState_needler_stalk<char_script_Needler>* new_state_needler_stalk = new TScriptState_needler_stalk<char_script_Needler>(this); AddState(new_state_needler_stalk); // FUNCTION: SHH360 0x82d46868 // FUNCTION: SHH360 0x82d46a80
	TScriptState_needler_fall<char_script_Needler>* new_state_needler_fall = new TScriptState_needler_fall<char_script_Needler>(this); AddState(new_state_needler_fall); // FUNCTION: SHH360 0x82d46a90 // FUNCTION: SHH360 0x82d46bc8
	TScriptState_needler_interaction<char_script_Needler>* new_state_needler_interaction = new TScriptState_needler_interaction<char_script_Needler>(this); AddState(new_state_needler_interaction); // FUNCTION: SHH360 0x82d46bd8 // FUNCTION: SHH360 0x82d46d00
	TScriptState_nightmare_death<char_script_Needler>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Needler>(this); AddState(new_state_nightmare_death); // FUNCTION: SHH360 0x82d46d10 // FUNCTION: SHH360 0x82d46de8

}
void char_script_Needler::InitCollision() // FUNCTION: SHH 0x109f4ab0 // FUNCTION: SHH360 0x82d454b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	m_capsule_Dbind_leftUpLeg = DefineCollisionCapsule("Dbind_leftUpLeg", 0x8000);
	m_capsule_Dbind_leftLeg = DefineCollisionCapsule("Dbind_leftLeg", 0x100000);
	m_capsule_Dbind_leftFoot = DefineCollisionCapsule("Dbind_leftFoot", 0x200100);
	m_capsule_Dbind_leftBlade = DefineCollisionCapsule("Dbind_leftBlade", 0x400100);
	m_capsule_Dbind_head = DefineCollisionCapsule("Dbind_head", 0x80);
	m_capsule_Dbind_rightUpLeg = DefineCollisionCapsule("Dbind_rightUpLeg", 0x8000);
	m_capsule_Dbind_rightLeg = DefineCollisionCapsule("Dbind_rightLeg", 0x10000);
	m_capsule_Dbind_rightFoot = DefineCollisionCapsule("Dbind_rightFoot", 0x20100);
	m_capsule_Dbind_rightBlade = DefineCollisionCapsule("Dbind_rightBlade", 0x40100);
	m_capsule_Dbind_spine2 = DefineCollisionCapsule("Dbind_spine2", 0xf000);
	m_capsule_Dbind_leftArm = DefineCollisionCapsule("Dbind_leftArm", 0x20000000);
	m_capsule_Dbind_leftHand = DefineCollisionCapsule("Dbind_leftHand", 0x40000200);
	m_capsule_Dbind_rightArm = DefineCollisionCapsule("Dbind_rightArm", 0x2000000);
	m_capsule_Dbind_rightHand = DefineCollisionCapsule("Dbind_rightHand", 0x4000400);

















}
void char_script_Needler::PreCache() // FUNCTION: SHH 0x109f4c40 // FUNCTION: SHH360 0x82d45680
{
	parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	c.FX_PreCache(TIDStringLiteral("IDS_FX_NEEDLER_DUST_12FT"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_NEEDLER_DUST_18FT"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_NEEDLER_DUST_24FT"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_NEEDLER_BODYFALL"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_NEEDLER_IMPACT_CEILING"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_NEEDLER_IMPACT_FLOOR"));
	c.SoundPreCache("axehead");


}
void char_script_Needler::InitScript() // FUNCTION: SHH 0x109f4e10 // FUNCTION: SHH360 0x82d482b8
{
	parent::InitScript(); SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	c.SoundCache("axehead", -1);
	c.sfxNDLVocal07 = c.SoundCache("Needler_Vocal7", -1);
	c.sfxNDLVocal14 = c.SoundCache("Needler_Vocal14", -1);
	c.sfxNDLVocal16 = c.SoundCache("Needler_Vocal16", -1);

	c.baseGrowingBoundSet = c.GrowingBound_Create(c.CharacterBound_GetRadius() * GCORE_REAL(0.5), 0.0f, 3, 0.0f);

	if (c.GetCurrentDifficulty() == 1)
	{
		c.Health_InitialSetup(135.0f, 135.0f);
		c.Health_SetCritical(25.0f);
		c.Stun_Setup(150.0f, 150.0f);
		c.Stun_SetRegenRate(2.0f);
	}
	else
	{
		c.Health_InitialSetup(90.0f, 90.0f);
		c.Health_SetCritical(25.0f);
		c.Stun_Setup(100.0f, 100.0f);
		c.Stun_SetRegenRate(1.0f);
	}
	c.Stun_SetDamageMultiplier(1.5f);

	c.RemoveCharacterBoundFromWorld();
	m_onCeilingBoundHandle = c.CreateBoundToOffsetCharacterProxyBoundCylinder(true, 30.0f, TVector(0.0f, -30.0f, -35.0f), TVector(0.0f, -30.0f, 30.0f), TVector::ZERO);
	m_onGroundBoundHandle = c.CreateBoundToOffsetCharacterProxyBoundCylinder(true, 30.0f, TVector(0.0f, 30.0f, -35.0f), TVector(0.0f, 30.0f, 30.0f), TVector::ZERO);
	m_onFallingBoundHandle = c.CreateBoundToOffsetCharacterProxyBoundCapsule(true, 15.0f, TVector(15.0f, 30.0f, -10.0f), TVector(15.0f, 30.0f, 10.0f), TVector::ZERO);
	m_leftBladeBoundHandle = c.CreateBoundToBoneCharacterProxyBoundCapsule(true, 6.0f, TVector(0.0f, 22.0f, 0.0f), TVector(0.0f, -20.0f, 0.0f), TIDStringLiteral("bind_leftBlade"), TVector(0.0f, 32.0f, -5.0f));
	m_rightBladeBoundHandle = c.CreateBoundToBoneCharacterProxyBoundCapsule(true, 6.0f, TVector(0.0f, 22.0f, 0.0f), TVector(0.0f, -20.0f, 0.0f), TIDStringLiteral("bind_rightBlade"), TVector(0.0f, 32.0f, -5.0f));
	c.AddBoundToWorld(m_onGroundBoundHandle);
	c.AddBoundToWorld(m_leftBladeBoundHandle);
	c.AddBoundToWorld(m_rightBladeBoundHandle);

	c.iCurrentWatch = 5;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, bIsDeathStateAllowed, "bIsDeathStateAllowed", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, bCylinderIsInverted, "bCylinderIsInverted", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, bInvertedGravityDebug, "bInvertedGravityDebug", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, bIsUsingCeilingNav, "bIsUsingCeilingNav", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, rDistanceToCeiling, "rDistanceToCeiling", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, bAllowCeilingBoundToggle, "bAllowCeilingBoundToggle", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;





















































}
void char_script_Needler::InitInLevel() // FUNCTION: SHH 0x109f57b0 // FUNCTION: SHH360 0x82d45798
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Needler); }
#include "../../SrcCore/GCore/AIBrain.h"
void char_script_Needler::StartFX() // FUNCTION: SHH 0x109f57d0 // FUNCTION: SHH360 0x82d457a0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Needler); }
#include "../GGame_SilentHill/SHV_AIEnumValues.h"
void char_script_Needler::StopFX() // FUNCTION: SHH 0x109f57f0 // FUNCTION: SHH360 0x82d457a8
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Needler); }

void char_script_Needler::TickScript(float elapsed) // FUNCTION: SHH 0x109f5810 // FUNCTION: SHH360 0x82d457b0
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Needler); }

bool char_script_Needler::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x109f5840 // FUNCTION: SHH360 0x82d457b8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	if (moveCondition & 0x100000)
#ifdef _XBOX
		pass &= (Health_GetPoints() <= Health_GetMax() / 2.0f);
#else
		pass &= (Health_GetPoints() <= Health_GetMax() / 2.0);
#endif
	if (moveCondition & 0x200000)
		pass &= (c.GetCharacterClass(c.stalkTarget) == 1 && c.TargetInFOV(100.0f, 0, false, c.stalkTarget));
	if (moveCondition & 0x1000000)
		pass &= (c.tImmuneToShotgunTime > 0);

	return pass;


}
void char_script_Needler::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x109f5960 // FUNCTION: SHH360 0x82d458b8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler); parent::ExecuteCommonMoves(elapsed);
	if (!c.bCylinderIsInverted)
	{
		if (c.Player_Controlled())
		{
			c.AI_Blend(c.gbCommand_WasOn(5, 0, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f), sq_idx_NDL_Grab_Attempt, 0, 10, false, 24);
			c.AI_Blend(c.gbCommand_WasOn(5, 0, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f), sq_idx_Needler_LegR_Swipe, 0, 10, false, 24);
			c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f), sq_idx_NDL_HeavyLegAtk_Start, 0, 10, false, 24);
			c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_Needler_LegL_Stab, 0, 10, false, 24);
			if (!c.IsInInfoBound(10, 0, 0, 0) && c.rDistanceToCeiling >= 171.0 && c.rDistanceToCeiling <= 400.0)
				c.AI_Blend(c.gbCommand_WasOn(5, 0, 0, 2), sq_idx_Needler_Ceil_Leap, 0, 10, false, 24);
		}
		else
		{
			c.AI_Blend(c.gbCommand_WasOn(5, 0, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f), sq_idx_Needler_LegL_AttackL, 0, 10, false, 24);
			c.AI_Blend(c.gbCommand_WasOn(5, 0, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_Needler_LegR_AttackR, 0, 10, false, 24);
			if (c.AI_GetBrain().Get_AggressionLevel() > 1)
				c.AI_Blend(c.gbCommand_WasOn(5, 0, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f), sq_idx_NDL_Grab_Attempt, 0, 10, false, 24);
			c.AI_Blend(c.gbCommand_WasOn(5, 0, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f), sq_idx_Needler_LegR_Swipe, 0, 10, false, 24);
			c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f), sq_idx_NDL_HeavyLegAtk_Start, 0, 10, false, 24);
			c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_Needler_LegL_Stab, 0, 6, false, 24);
		}
	}
	else
	{
		c.AI_Blend(c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 0, 0, 2), sq_idx_Needler_Ceil_Attk, 0, 10, false, 24);
	}












}
bool char_script_Needler::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x109f6190 // FUNCTION: SHH360 0x82d45e28
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_Needler::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x109f61c0 // FUNCTION: SHH360 0x82d47278
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event) {}
		break;
	case ACTIONTYPE_GotoRetreatPosition:
		switch (event)
		{
		break;
		case SE_ActionStart:
		case SE_ActionTick:
			c.bIsNDLRetreating = true;
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), 1.0f, false);
			break;
		case SE_ActionEnd:
			c.bIsNDLRetreating = false;
			break;
		}
		break;
	case ACTIONTYPE_NeedlerCeilingJump:
		switch (event)
		{
		break;
		case SE_ActionStart:
		case SE_ActionTick:
			c.Nav_JumpToCeiling();
#ifdef _XBOX
			c.AI_NotifyActionComplete();
#else
			if (c.bCylinderIsInverted)
				c.AI_NotifyActionComplete();
#endif
			break;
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
			if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8)
				c.Stalk_UpdateAIInput(Brain);
			else if (c.bIsUsingCeilingNav)
			{
				TVector vToTarget;
				c.AI_GetFacingToTarget(vToTarget);
				c.AI_PressMovementWorld(vToTarget, 1.0f, false);
			}
			break;
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
}
bool char_script_Needler::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x109f6430 // FUNCTION: SHH360 0x82d474c8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	if (ScriptName == TIDStringLiteral("IsNeedler"))
	{
		c.IMS_ScriptOverride(true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("PlayNDLScreamSFX"))
	{
		c.SoundPlay(c.sfxNDLVocal07, 1.0f);
		c.SoundPlay(c.sfxNDLVocal14, 1.0f);
		c.SoundPlay(c.sfxNDLVocal16, 1.0f);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("NDL_Scr_DieFromCeiling"))
	{
		if (!c.GetCurrentState() || c.GetCurrentState()->GetScore() != 12)
		{
			c.EnableNormalGravity(true);
			c.bInvertedGravityDebug = false;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("GetCeilingRequirements"))
	{
		float* pReqs = (float*)__pOptionalData;
		pReqs[0] = 400.0f;
		pReqs[1] = 171.0f;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("KillOrder"))
	{
		c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f);
		c.Blend(sq_idx_NDL_Kill_Start, 0, 10, false);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("LeapForward"))
	{
		c.Blend(sq_idx_NDL_LeapF_Start, 0, 10, false);
		return true;
	}
	else
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);













}
void char_script_Needler::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109f6aa0 // FUNCTION: SHH360 0x82d45e30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	if (damageType == TIDStringLiteral("Undetermined"))
	{
		if (damageType == TIDStringLiteral("Undetermined"))
			if (c.IsSqCat(_sqcat_block, -1))
				damageType = TIDStringLiteral("MetalDeflect");
	}
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);




}
void char_script_Needler::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109f6ca0 // FUNCTION: SHH360 0x82d45f90
{ SCRIPT_CHARACTER_CONTEXT(char_script_Needler); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }


// Header-owned state methods in this object:
// FUNCTION: SHH 0x109f76d0 ?Init@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d465a8
// FUNCTION: SHH 0x109f76f0 ?Enter@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d465b0
// FUNCTION: SHH 0x109f7730 ?Exit@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d465c0
// FUNCTION: SHH 0x109f7750 ?SetAnim@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d465c8
// FUNCTION: SHH 0x109f7790 ?ScoreControl@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAE_NXZ // FUNCTION: SHH360 0x82d465e0
// FUNCTION: SHH 0x109f77b0 ?ExecuteNavigation@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d47840
// FUNCTION: SHH 0x109f78a0 ?ExecuteMoves@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d465e8
// FUNCTION: SHH 0x109f7920 ?DuringCommitted@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d46660
// FUNCTION: SHH 0x109f7950 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82d47910
// FUNCTION: SHH 0x109f7980 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82d47948
// FUNCTION: SHH 0x109f7a00 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82d46678
// FUNCTION: SHH 0x109f7a30 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@UAEPBDXZ // FUNCTION: SHH360 0x82d46180
// FUNCTION: SHH 0x109f7a50 ?Init@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d466e0
// FUNCTION: SHH 0x109f7a70 ?Enter@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d466e8
// FUNCTION: SHH 0x109f7ab0 ?Exit@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46728
// FUNCTION: SHH 0x109f7af0 ?SetAnim@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46770
// FUNCTION: SHH 0x109f7bf0 ?ScoreControl@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAE_NXZ // FUNCTION: SHH360 0x82d479d8
// FUNCTION: SHH 0x109f80a0 ?ExecuteNavigation@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d47ef8
// FUNCTION: SHH 0x109f83b0 ?ExecuteMoves@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d467d8
// FUNCTION: SHH 0x109f8430 ?DuringCommitted@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d46850
// FUNCTION: SHH 0x109f8460 ?Init@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46898
// FUNCTION: SHH 0x109f8480 ?Enter@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d468a0
// FUNCTION: SHH 0x109f84c0 ?Exit@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d468b0
// FUNCTION: SHH 0x109f8500 ?SetAnim@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d468f8
// FUNCTION: SHH 0x109f8570 ?ScoreControl@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAE_NXZ // FUNCTION: SHH360 0x82d46930
// FUNCTION: SHH 0x109f8630 ?ExecuteNavigation@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d469d8
// FUNCTION: SHH 0x109f8680 ?ExecuteMoves@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d46a28
// FUNCTION: SHH 0x109f86a0 ?DuringCommitted@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d46a30
// FUNCTION: SHH 0x109f86f0 ?Init@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46ad8
// FUNCTION: SHH 0x109f8710 ?Enter@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46ae0
// FUNCTION: SHH 0x109f8740 ?Exit@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46b10
// FUNCTION: SHH 0x109f8790 ?SetAnim@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d47b98
// FUNCTION: SHH 0x109f8870 ?ScoreControl@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAE_NXZ // FUNCTION: SHH360 0x82d46b58
// FUNCTION: SHH 0x109f8900 ?ExecuteNavigation@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d46bb0
// FUNCTION: SHH 0x109f8930 ?ExecuteMoves@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d46bc0
// FUNCTION: SHH 0x109f8950 ?DuringCommitted@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d47c60
// FUNCTION: SHH 0x109f8b40 ?Init@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46c08
// FUNCTION: SHH 0x109f8b60 ?Enter@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46c10
// FUNCTION: SHH 0x109f8bc0 ?Exit@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46c68
// FUNCTION: SHH 0x109f8c50 ?SetAnim@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46ce0
// FUNCTION: SHH 0x109f8c70 ?ScoreControl@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAE_NXZ // FUNCTION: SHH360 0x82d46ce8
// FUNCTION: SHH 0x109f8ca0 ?ExecuteNavigation@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d47dd8
// FUNCTION: SHH 0x109f8d20 ?ExecuteMoves@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d46cf8
// FUNCTION: SHH 0x109f8d40 ?DuringCommitted@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d47e68
// FUNCTION: SHH 0x109f8dc0 ?Init@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46d40
// FUNCTION: SHH 0x109f8de0 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46d48
// FUNCTION: SHH 0x109f8e10 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46d50
// FUNCTION: SHH 0x109f8e40 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXXZ // FUNCTION: SHH360 0x82d46d58
// FUNCTION: SHH 0x109f8e70 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAE_NXZ // FUNCTION: SHH360 0x82d46d60
// FUNCTION: SHH 0x109f8ef0 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d46dd0
// FUNCTION: SHH 0x109f8f10 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d46dd8
// FUNCTION: SHH 0x109f8f40 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXM@Z // FUNCTION: SHH360 0x82d46de0

// Compiler-generated in this object:
// FUNCTION: SHH 0x109f8f70 ??_E?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d46df8
// FUNCTION: SHH 0x109f8fb0 ??_E?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d46e40
// FUNCTION: SHH 0x109f8ff0 ??_G?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d46e88
// FUNCTION: SHH 0x109f9030 ??_E?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d46ed0
// FUNCTION: SHH 0x109f9070 ??_G?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d46f18
// FUNCTION: SHH 0x109f90b0 ??_E?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d46f60
// FUNCTION: SHH 0x109f90f0 ??_E?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@UAEPAXI@Z // FUNCTION: SHH360 0x82d46190
// FUNCTION: SHH 0x109f92e0 ??1char_script_Nightmare@@UAE@XZ
// FUNCTION: SHH 0x109f9800 ??_Echar_script_Needler@@UAEPAXI@Z // FUNCTION: SHH360 0x82d464a0

// FUNCTION: SHH360 0x82d46150 ??1?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@UAA@XZ
// FUNCTION: SHH360 0x82d46160 ??0?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@QAA@PAUchar_script_Needler@@PBDIH@Z
// FUNCTION: SHH360 0x82d461d8 ?GetRTTIName@?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@SAPBDXZ
// FUNCTION: SHH360 0x82d46fa8 ?GetRTTI@?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82d460a8 ??1char_script_Needler@@UAA@XZ

// FUNCTION: SHH360 0x831bf4d8 static ??__Etmp_cs_Needler_@@YAXXZ
// FUNCTION: SHH360 0x832f8cc8 static ??__FclassInfo@?1??SetupClassInfo@char_script_Needler@@UAAXXZ@YAXXZ
