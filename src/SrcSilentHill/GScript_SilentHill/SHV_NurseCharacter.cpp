// flags: /D GCORE_IMPORT
#include "SHV_NurseCharacter.h"
#include "SHV_BaseState_Interaction.h"
#include "SHV_NurseState_Idle.h"
#include "SHV_NurseState_Nav.h"
#include "SHV_NurseState_Stalk.h"
#include "SHV_NightmareState_Death.h"
#include "../../SrcCore/GCore/AITriggers.h"
#include "../../SrcCore/GCore/AIConditions.h"
#include "../../SrcCore/GCore/AIEvents.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "../../SrcCore/GCore/AIBrain.h"
#include "../../SrcCore/GCore/AIStimulusMgr.h"
#include "GO.h"
#include "SHV_SequenceCategories.h"
#include "GCoreReal.h"
// FUNCTION: SHH 0x10a21250 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Nurse@@@scripting@@UAEPAUTScriptCharacter@2@XZ // FUNCTION: SHH360 0x82d62468
static scripting::TScriptCharacterDefImpl<char_script_Nurse> tmp_cs_Nurse_("Nurse"); // FUNCTION: SHH360 0x82d62368
bool char_script_Nurse::m_unDeadStripped;
int char_script_Nurse::iRandomPose;
int char_script_Nurse::iRandomCooldown;
int char_script_Nurse::iRandomWalk;
SCRIPT_CHARACTER_CLASS_INFO(char_script_Nurse) // FUNCTION: SHH 0x10a1d450 // FUNCTION: SHH 0x10a1d4d0 // FUNCTION: SHH360 0x82d62888 // FUNCTION: SHH360 0x82d63ce8
	m_classInfo->m_attackTable.Add("a_Nurse");
	m_classInfo->m_reactionTable.Add("r_Nurse");
	m_classInfo->m_bodyTable = "b_Nurse";
	m_classInfo->m_soundTable = "s_Nurse";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Nurse";
	m_classInfo->m_categories.Add("Nurse");



}
void char_script_Nurse::AddStates() // FUNCTION: SHH 0x10a1d580 // FUNCTION: SHH360 0x82d63290
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	TScriptState_interaction<char_script_Nurse>* new_state_interaction = new TScriptState_interaction<char_script_Nurse>(this); AddState(new_state_interaction); // FUNCTION: SHH360 0x82d628f8 // FUNCTION: SHH360 0x82d62b18
	TScriptState_nurse_idle<char_script_Nurse>* new_state_nurse_idle = new TScriptState_nurse_idle<char_script_Nurse>(this); AddState(new_state_nurse_idle); // FUNCTION: SHH360 0x82d62b60 // FUNCTION: SHH360 0x82d62c40
	TScriptState_nurse_navigation<char_script_Nurse>* new_state_nurse_navigation = new TScriptState_nurse_navigation<char_script_Nurse>(this); AddState(new_state_nurse_navigation); // FUNCTION: SHH360 0x82d62c50 // FUNCTION: SHH360 0x82d62e58
	TScriptState_nurse_stalk<char_script_Nurse>* new_state_nurse_stalk = new TScriptState_nurse_stalk<char_script_Nurse>(this); AddState(new_state_nurse_stalk); // FUNCTION: SHH360 0x82d62e68 // FUNCTION: SHH360 0x82d62ff8
	TScriptState_nightmare_death<char_script_Nurse>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Nurse>(this); AddState(new_state_nightmare_death); // FUNCTION: SHH360 0x82d63008 // FUNCTION: SHH360 0x82d630e0

}
void char_script_Nurse::InitCollision() // FUNCTION: SHH 0x10a1d880 // FUNCTION: SHH360 0x82d616c8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	m_capsule_Dbind_hips = DefineCollisionCapsule("Dbind_hips", 0x8000);
	m_capsule_Dbind_leftupleg = DefineCollisionCapsule("Dbind_leftupleg", 0x100000);
	m_capsule_Dbind_leftleg = DefineCollisionCapsule("Dbind_leftleg", 0x200000);
	m_capsule_Dbind_rightupleg = DefineCollisionCapsule("Dbind_rightupleg", 0x10000);
	m_capsule_Dbind_rightleg = DefineCollisionCapsule("Dbind_rightleg", 0x20000);
	m_capsule_Dbind_spine2 = DefineCollisionCapsule("Dbind_spine2", 0x1000);
	m_capsule_Dbind_leftarm = DefineCollisionCapsule("Dbind_leftarm", 0x20000000);
	m_capsule_Dbind_leftforearm = DefineCollisionCapsule("Dbind_leftforearm", 0x10000000);
	m_capsule_Dbind_rightarm = DefineCollisionCapsule("Dbind_rightarm", 0x2000000);
	m_capsule_Dbind_rightforearm = DefineCollisionCapsule("Dbind_rightforearm", 0x1000000);
	m_capsule_Dbind_head = DefineCollisionCapsule("Dbind_head", 0x80);
}
void char_script_Nurse::PreCache() // FUNCTION: SHH 0x10a1d9c0 // FUNCTION: SHH360 0x82d61820
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	c.SoundPreCache("nurse");
}
void char_script_Nurse::InitScript() // FUNCTION: SHH 0x10a1d9f0 // FUNCTION: SHH360 0x82d63db0
{
	parent::InitScript(); SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	c.SoundCache("nurse", -1);
	c.DisableHeadTracking();

	TIDString sVariantName = c.GetCharacterVariationName(-1);
	if (sVariantName == TIDStringLiteral("NurseM13Default"))
		c.bNurseM13 = true;
	else if (sVariantName == TIDStringLiteral("NurseM13Head2"))
		c.bNurseM13 = true;
	else if (sVariantName == TIDStringLiteral("NurseM13Head3"))
		c.bNurseM13 = true;
	else if (sVariantName == TIDStringLiteral("NurseM13Head4"))
		c.bNurseM13 = true;

	if (c.GetCurrentDifficulty() == 1 && c.bNurseM13)
	{
		c.Health_InitialSetup(120.0f, 120.0f);
		c.Stun_SetRegenRate(0.0f);
		c.Stun_Setup(120.0f, 120.0f);
		c.Health_SetCritical(25.0f);
	}
	else if (c.bNurseM13)
	{
		c.Health_InitialSetup(80.0f, 80.0f);
		c.Stun_SetRegenRate(0.0f);
		c.Stun_Setup(80.0f, 80.0f);
		c.Health_SetCritical(25.0f);
	}
	else if (c.GetCurrentDifficulty() == 1)
	{
		c.Health_InitialSetup(75.0f, 75.0f);
		c.Stun_SetRegenRate(1.0f);
		c.Stun_Setup(37.0f, 37.0f);
		c.Health_SetCritical(25.0f);
	}
	else
	{
		c.Health_InitialSetup(50.0f, 50.0f);
		c.Stun_SetRegenRate(0.0f);
		c.Stun_Setup(50.0f, 50.0f);
		c.Health_SetCritical(25.0f);
	}

	c.AI_GetEvents().AttachScript(AIEVENT_HeardNoise, TIDStringLiteral("NoiseHeard"));
	c.AI_GetEvents().AttachScript(AIEVENT_NewThreatSpotted, TIDStringLiteral("ThreatSpotted"));

	c.baseGrowingBoundSet = c.GrowingBound_Create(c.CharacterBound_GetRadius() * GCORE_REAL(1.5), 0.0f, 5, 0.0f);
	c.nurseGrowingR4BoundSet = c.GrowingBound_Create(c.CharacterBound_GetRadius() * 2.0f, 0.0f, 10, 0.0f);

	c.iCurrentWatch = 5;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, bCooldown, "bCooldown", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
}
void char_script_Nurse::InitInLevel() // FUNCTION: SHH 0x10a1e0f0 // FUNCTION: SHH360 0x82d61860
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Nurse); }

void char_script_Nurse::StartFX() // FUNCTION: SHH 0x10a1e110 // FUNCTION: SHH360 0x82d61868
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Nurse); }

void char_script_Nurse::StopFX() // FUNCTION: SHH 0x10a1e130 // FUNCTION: SHH360 0x82d61870
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Nurse); }

void char_script_Nurse::TickScript(float elapsed) // FUNCTION: SHH 0x10a1e150 // FUNCTION: SHH360 0x82d61878
{
	parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	float rConfidence = c.AI_GetBrain().Get_TargetVisibilityConfidence();
	if (c.bNurseM13)
	{
		if (rConfidence == 0.0 && TGO::GetTotalElapsedGameTime() - c.rTargetLastHeardTime > 15.0)
			c.AI_GetBrain().Set_Awareness(AWARE_Relaxed);
		if (c.AI_GetBrain().Get_Awareness() > AWARE_Relaxed)
			c.bCooldown = true;
	}
	else
	{
		if (rConfidence == 0.0 && TGO::GetTotalElapsedGameTime() - c.rTargetLastHeardTime > 5.0)
			c.AI_GetBrain().Set_Awareness(AWARE_Relaxed);
		if (c.AI_GetBrain().Get_Awareness() > AWARE_Relaxed)
			c.bCooldown = true;
	}

	int eAwareness = c.AI_GetBrain().Get_Awareness();
	if (ePreviousAlertness != AWARE_Alert && c.AI_IsAwareOfLight())
	{
		c.Idle_SelectAlert();
		c.AI_GetBrain().Set_Awareness(AWARE_Alert);
	}
	ePreviousAlertness = eAwareness;
}
bool char_script_Nurse::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10a1e2e0 // FUNCTION: SHH360 0x82d61990
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	bool pass = true;

	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);

	if (moveCondition & 0x20000)
		pass &= bLeftLegHit;
	if (moveCondition & 0x40000)
		pass &= bRightLegHit;

	return pass;
}
void char_script_Nurse::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10a1e360 // FUNCTION: SHH360 0x82d61a00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse); parent::ExecuteCommonMoves(elapsed);
	if (c.bNurseM13)
	{
		if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1))
		{
			c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_Nurse_SliceLeftM13, 0, 10, false, 24);
			c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_Nurse_SliceLeftM13_Step, 0, 10, false, 24);
			c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_Grapple_Attempt, 0, 10, false, 24);
			c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24);
		}
	}
	else
	{
		if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1))
		{
			c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_Nurse_SliceLeft, 0, 10, false, 24);
			c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_Nurse_SliceLeft_Step, 0, 10, false, 24);
			c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_Grapple_Attempt, 0, 10, false, 24);
		}
	}
}
bool char_script_Nurse::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10a1e4f0 // FUNCTION: SHH360 0x82d61bf8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
bool char_script_Nurse::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10a1e520 // FUNCTION: SHH360 0x82d61c00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	if (ScriptName == TIDStringLiteral("IsNurse"))
	{
		c.IMS_ScriptOverride(true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("NurseHits"))
	{
		c.iBerserkerWalkHit++;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("IsNurseRandom"))
	{
		if (c.giRandom(1, 2) == 1)
			c.IMS_ScriptOverride(true);
		return true;
	}
	else if (ScriptName == TIDStringLiteral("ThreatSpotted"))
	{
		if (c.AI_GetBrain().Get_Awareness() == AWARE_Relaxed)
		{
			if (!c.IsSqCat(_sqcat_fullycommitted, -1))
				c.Blend(sq_idx_Nurse_SliceLeft_Rotate, 0, 20, false);
			c.AI_GetBrain().Set_Awareness(AWARE_Alert);
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("NoiseHeard"))
	{
		TAIStimulusRecord* gamemessage = (TAIStimulusRecord*)__pOptionalData;
		TAIStimulusRecord* pStim = gamemessage;
		float rCurrentTime = TGO::GetTotalElapsedGameTime();
		if (!pStim)
			return false;

		if (c.AI_GetBrain().Get_Awareness() == AWARE_Relaxed)
		{
			if (pStim->m_eStimulusType == STIMTYPE_FootstepSoundRun || pStim->m_eStimulusType == STIMTYPE_ObjectImpactSound)
			{
				float rTimeSinceTwitch = rCurrentTime - rTwitchTimer;
				if (rTimeSinceTwitch > 3.0)
				{
					c.Idle_SelectTwitch();
					rTwitchTimer = TGO::GetTotalElapsedGameTime();
				}
				else if (rTimeSinceTwitch > 1.0)
				{
					c.Idle_SelectAlert();
					c.AI_GetBrain().Set_Awareness(AWARE_Alert);
				}
			}
			else if (pStim->m_eStimulusType == 0x2000)
			{
				c.Idle_SelectAlert();
				c.AI_GetBrain().Set_Awareness(AWARE_Alert);
			}
			else if (pStim->m_eStimulusType == STIMTYPE_WeaponFireSound)
			{
				c.Idle_SelectAlert();
				c.AI_GetBrain().Set_Awareness(AWARE_Alert);
			}
		}
		else if (c.AI_GetBrain().Get_Awareness() == AWARE_Suspicious)
		{
			c.AI_GetBrain().Set_Awareness(AWARE_Alert);
		}
		rTargetLastHeardTime = TGO::GetTotalElapsedGameTime();
		return true;
	}
	else if (ScriptName == TIDStringLiteral("NurseMeleeFormation"))
	{
		TScriptData_FormationSector* pSector = (TScriptData_FormationSector*)__pOptionalData;
		if (pSector->m_formationName == TIDStringLiteral("ThreeNurseApproach"))
		{
			switch (pSector->m_nPositionID)
			{
			case 1:
				pSector->m_vCenter.Set(-36.0f, 0.0f, -18.0f);
				pSector->Continue();
				break;
			case 2:
				pSector->m_vCenter.Set(36.0f, 0.0f, -18.0f);
				pSector->Continue();
				break;
			}
			pSector->m_fLength = 48.0f;
			pSector->m_fWidth = 48.0f;
			pSector->m_flags &= ~2;
			pSector->m_flags |= 0x14;
			pSector->m_flags |= 0xc5;
		}
		else if (pSector->m_formationName == TIDStringLiteral("ThreeNursesMelee"))
		{
			switch (pSector->m_nPositionID)
			{
			case 1:
				pSector->m_vCenter.Set(-48.0f, 0.0f, 36.0f);
				pSector->Continue();
				break;
			case 2:
				pSector->m_vCenter.Set(48.0f, 0.0f, 36.0f);
				pSector->Continue();
				break;
			case 3:
				pSector->m_vCenter.Set(-24.0f, 0.0f, 84.0f);
				pSector->Continue();
				break;
			case 4:
				pSector->m_vCenter.Set(24.0f, 0.0f, 84.0f);
				pSector->Continue();
				break;
			case 5:
				pSector->m_vCenter.Set(-36.0f, 0.0f, -36.0f);
				pSector->Continue();
				break;
			case 6:
				pSector->m_vCenter.Set(36.0f, 0.0f, -36.0f);
				pSector->Continue();
				break;
			case 7:
				pSector->m_vCenter.Set(0.0f, 0.0f, 144.0f);
				pSector->Continue();
				break;
			}
			pSector->m_fLength = 36.0f;
			pSector->m_fWidth = 36.0f;
			pSector->m_flags &= ~2;
			pSector->m_flags |= 0x14;
			pSector->m_flags |= 0xc5;
		}
		return true;
	}
	else if (ScriptName == TIDStringLiteral("FormationCondition"))
	{
		TScriptData_FormationAllowQuery* pQuery = (TScriptData_FormationAllowQuery*)__pOptionalData;
		pQuery->m_allow = false;
		return true;
	}
	else
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}
void char_script_Nurse::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a1f320 // FUNCTION: SHH360 0x82d622e8
{ SCRIPT_CHARACTER_CONTEXT(char_script_Nurse); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
void char_script_Nurse::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a1f370 // FUNCTION: SHH360 0x82d62328
{ SCRIPT_CHARACTER_CONTEXT(char_script_Nurse); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }











bool char_script_Nurse::Stalk_UpdateAIInput(TAIBrain& Brain) // FUNCTION: SHH 0x10a1f3c0 // FUNCTION: SHH360 0x82d634b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	c.PressButton(7);
	if (c.GetCurrentState() && c.GetCurrentState()->GetScore() == 8)
	{
		switch (Brain.Get_StalkMode())
		{
		case STALK_Left:
			c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), 1.0f, false);
			break;
		case STALK_Right:
			c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), 1.0f, false);
			break;
		case STALK_Approach:
			c.AI_PressMovementLocal(TVector(0.0f, 0.0f, 1.0f), 1.0f, false);
			break;
		case STALK_Retreat:
			c.AI_PressMovementLocal(TVector(0.0f, 0.0f, -1.0f), 1.0f, false);
			break;
		}
		return true;
	}
	return false;
}


// Header-owned state methods in this object:
// FUNCTION: SHH 0x10a1fe30 ?Init@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62928
// FUNCTION: SHH 0x10a1fe50 ?Enter@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62930
// FUNCTION: SHH 0x10a1fec0 ?Exit@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d629a0
// FUNCTION: SHH 0x10a1ff20 ?SetAnim@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62a00
// FUNCTION: SHH 0x10a1ff40 ?ScoreControl@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAE_NXZ // FUNCTION: SHH360 0x82d62a08
// FUNCTION: SHH 0x10a1ff60 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d62a10
// FUNCTION: SHH 0x10a1ffe0 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d62a90
// FUNCTION: SHH 0x10a20000 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d62a98
// FUNCTION: SHH 0x10a20080 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82d63638
// FUNCTION: SHH 0x10a200b0 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82d63670
// FUNCTION: SHH 0x10a20130 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82d62b28
// FUNCTION: SHH 0x10a20160 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@UAEPBDXZ // FUNCTION: SHH360 0x82d62528
// FUNCTION: SHH 0x10a20180 ?Init@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62b90
// FUNCTION: SHH 0x10a201a0 ?Enter@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62b98
// FUNCTION: SHH 0x10a201f0 ?Exit@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62be0
// FUNCTION: SHH 0x10a20230 ?SetAnim@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62c10
// FUNCTION: SHH 0x10a20270 ?ScoreControl@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAE_NXZ // FUNCTION: SHH360 0x82d62c28
// FUNCTION: SHH 0x10a20290 ?ExecuteNavigation@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d63700
// FUNCTION: SHH 0x10a205e0 ?ExecuteMoves@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d62c30
// FUNCTION: SHH 0x10a20600 ?DuringCommitted@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d62c38
// FUNCTION: SHH 0x10a20620 ?Init@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62c80
// FUNCTION: SHH 0x10a20640 ?Enter@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62c88
// FUNCTION: SHH 0x10a206a0 ?Exit@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62cd8
// FUNCTION: SHH 0x10a206f0 ?SetAnim@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d639a8
// FUNCTION: SHH 0x10a20790 ?ScoreControl@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAE_NXZ // FUNCTION: SHH360 0x82d62d30
// FUNCTION: SHH 0x10a20980 ?ExecuteNavigation@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d63a60
// FUNCTION: SHH 0x10a20c50 ?ExecuteMoves@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d62e48
// FUNCTION: SHH 0x10a20c70 ?DuringCommitted@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d62e50
// FUNCTION: SHH 0x10a20c90 ?Init@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62e98
// FUNCTION: SHH 0x10a20cb0 ?Enter@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62ea0
// FUNCTION: SHH 0x10a20cf0 ?Exit@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62eb0
// FUNCTION: SHH 0x10a20d30 ?SetAnim@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d62ef8
// FUNCTION: SHH 0x10a20d70 ?ScoreControl@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAE_NXZ // FUNCTION: SHH360 0x82d62f18
// FUNCTION: SHH 0x10a20ea0 ?ExecuteNavigation@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d62fd0
// FUNCTION: SHH 0x10a20ee0 ?ExecuteMoves@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d62fe8
// FUNCTION: SHH 0x10a20f00 ?DuringCommitted@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d62ff0
// FUNCTION: SHH 0x10a20f20 ?Init@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d63038
// FUNCTION: SHH 0x10a20f40 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d63040
// FUNCTION: SHH 0x10a20f70 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d63048
// FUNCTION: SHH 0x10a20fa0 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXXZ // FUNCTION: SHH360 0x82d63050
// FUNCTION: SHH 0x10a20fd0 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAE_NXZ // FUNCTION: SHH360 0x82d63058
// FUNCTION: SHH 0x10a21050 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d630c8
// FUNCTION: SHH 0x10a21070 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d630d0
// FUNCTION: SHH 0x10a210a0 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXM@Z // FUNCTION: SHH360 0x82d630d8

// Compiler-generated in this object:
// FUNCTION: SHH 0x10a210d0 ??_G?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d630f0
// FUNCTION: SHH 0x10a21110 ??_G?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d63138
// FUNCTION: SHH 0x10a21150 ??_G?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d63180
// FUNCTION: SHH 0x10a21190 ??_E?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d631c8
// FUNCTION: SHH 0x10a211d0 ??_E?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d63210
// FUNCTION: SHH 0x10a21210 ??_E?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@UAEPAXI@Z // FUNCTION: SHH360 0x82d62538
// FUNCTION: SHH 0x10a21810 ??_Echar_script_Nurse@@UAEPAXI@Z // FUNCTION: SHH360 0x82d62828

// FUNCTION: SHH360 0x82d624f8 ??1?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@UAA@XZ
// FUNCTION: SHH360 0x82d62508 ??0?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@QAA@PAUchar_script_Nurse@@PBDIH@Z
// FUNCTION: SHH360 0x82d62580 ?GetRTTIName@?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@SAPBDXZ
// FUNCTION: SHH360 0x82d63258 ?GetRTTI@?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82d616b8 ?Continue@TScriptData_FormationSector@@QAAXXZ
// FUNCTION: SHH360 0x82d62430 ??1char_script_Nurse@@UAA@XZ

// FUNCTION: SHH360 0x831c26d0 static ??__Etmp_cs_Nurse_@@YAXXZ
// FUNCTION: SHH360 0x832fb148 static ??__FclassInfo@?1??SetupClassInfo@char_script_Nurse@@UAAXXZ@YAXXZ
