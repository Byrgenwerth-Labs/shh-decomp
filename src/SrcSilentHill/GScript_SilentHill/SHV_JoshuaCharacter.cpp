#include "SHV_JoshuaCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_JoshuaState_Idle.h"
#include "SHV_JoshuaState_Nav.h"
#include "AutoGenCharSeq.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
// FUNCTION: SHH 0x10920390 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82ca93f0
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Joshua>::GetTypeInfo() const;
// FUNCTION: SHH 0x109203c0 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82ca9428
template bool scripting::TScriptStateImpl<char_script_Joshua>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x10920440 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82ca8df8
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Joshua>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x10920470 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@UAEPBDXZ // FUNCTION: SHH360 0x82ca8c90
template const char* scripting::TScriptStateImpl<char_script_Joshua>::GetTypeName();
// FUNCTION: SHH 0x10920b00 ??_G?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@UAEPAXI@Z // FUNCTION: SHH360 0x82ca8ca0
template scripting::TScriptStateImpl<char_script_Joshua>::TScriptStateImpl(char_script_Joshua*, const char*, unsigned int, int);

// FUNCTION: SHH 0x10920b40 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Joshua@@@scripting@@UAEPAUTScriptCharacter@2@XZ // FUNCTION: SHH360 0x82ca99b8
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Joshua>::Construct();

// FUNCTION: SHH 0x1091fc70 ?Init@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEXXZ // FUNCTION: SHH360 0x82ca8d98
template void TScriptState_joshua_idle<char_script_Joshua>::Init();
// FUNCTION: SHH 0x1091fc90 ?Enter@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEXXZ // FUNCTION: SHH360 0x82ca8da0
template void TScriptState_joshua_idle<char_script_Joshua>::Enter();
// FUNCTION: SHH 0x1091fcd0 ?Exit@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEXXZ // FUNCTION: SHH360 0x82ca8db0
template void TScriptState_joshua_idle<char_script_Joshua>::Exit();
// FUNCTION: SHH 0x1091fcf0 ?SetAnim@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEXXZ // FUNCTION: SHH360 0x82ca8db8
template void TScriptState_joshua_idle<char_script_Joshua>::SetAnim();
// FUNCTION: SHH 0x1091fd30 ?ScoreControl@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAE_NXZ // FUNCTION: SHH360 0x82ca8dd0
template bool TScriptState_joshua_idle<char_script_Joshua>::ScoreControl();
// FUNCTION: SHH 0x1091fd50 ?ExecuteNavigation@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEXM@Z // FUNCTION: SHH360 0x82ca91b0
template void TScriptState_joshua_idle<char_script_Joshua>::ExecuteNavigation(float);
// FUNCTION: SHH 0x10920350 ?ExecuteMoves@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEXM@Z // FUNCTION: SHH360 0x82ca8dd8
template void TScriptState_joshua_idle<char_script_Joshua>::ExecuteMoves(float);
// FUNCTION: SHH 0x10920370 ?DuringCommitted@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEXM@Z // FUNCTION: SHH360 0x82ca8de0
template void TScriptState_joshua_idle<char_script_Joshua>::DuringCommitted(float);
// FUNCTION: SHH 0x10920a80 ??_G?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ca8ee0
template TScriptState_joshua_idle<char_script_Joshua>::TScriptState_joshua_idle(char_script_Joshua*);
// FUNCTION: SHH 0x10920490 ?Init@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEXXZ // FUNCTION: SHH360 0x82ca8e60
template void TScriptState_joshua_nav<char_script_Joshua>::Init();
// FUNCTION: SHH 0x109204b0 ?Enter@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEXXZ // FUNCTION: SHH360 0x82ca8e68
template void TScriptState_joshua_nav<char_script_Joshua>::Enter();
// FUNCTION: SHH 0x109204e0 ?Exit@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEXXZ // FUNCTION: SHH360 0x82ca8e78
template void TScriptState_joshua_nav<char_script_Joshua>::Exit();
// frame wall: retail reserves a 0x18-byte frame (this at [ebp-0x18]); ours is 0x14
// FUNCTION: SHH 0x10920520 ?SetAnim@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEXXZ // FUNCTION: SHH360 0x82ca94b8
template void TScriptState_joshua_nav<char_script_Joshua>::SetAnim();
// FUNCTION: SHH 0x10920580 ?ScoreControl@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAE_NXZ // FUNCTION: SHH360 0x82ca9520
template bool TScriptState_joshua_nav<char_script_Joshua>::ScoreControl();
// FUNCTION: SHH 0x10920980 ?ExecuteMoves@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEXM@Z // FUNCTION: SHH360 0x82ca9680
template void TScriptState_joshua_nav<char_script_Joshua>::ExecuteMoves(float);
// FUNCTION: SHH 0x10920950 ?ExecuteNavigation@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEXM@Z // FUNCTION: SHH360 0x82ca8ec0
template void TScriptState_joshua_nav<char_script_Joshua>::ExecuteNavigation(float);
// FUNCTION: SHH 0x10920a60 ?DuringCommitted@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEXM@Z // FUNCTION: SHH360 0x82ca8ec8
template void TScriptState_joshua_nav<char_script_Joshua>::DuringCommitted(float);
// FUNCTION: SHH 0x10920ac0 ??_G?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ca8f28
template TScriptState_joshua_nav<char_script_Joshua>::TScriptState_joshua_nav(char_script_Joshua*);
static scripting::TScriptCharacterDefImpl<char_script_Joshua> tmp_cs_Joshua_("Joshua"); bool char_script_Joshua::m_unDeadStripped; // FUNCTION: SHH360 0x82ca8c20
SCRIPT_CHARACTER_CLASS_INFO(char_script_Joshua) // FUNCTION: SHH 0x1091f250 // FUNCTION: SHH 0x1091f2d0 // FUNCTION: SHH360 0x82ca8cf8 // FUNCTION: SHH360 0x82ca9b20

	m_classInfo->m_reactionTable.Add("r_Human");
	m_classInfo->m_reactionTable.Add("r_projectile");
	m_classInfo->m_bodyTable = "b_Human";
	m_classInfo->m_soundTable = "s_Human";
	m_classInfo->m_charType2 = "Joshua";
	m_classInfo->m_categories.Add("HumanMale");
	m_classInfo->m_categories.Add("HumanChild");
}

void char_script_Joshua::AddStates() // FUNCTION: SHH 0x1091f390 // FUNCTION: SHH360 0x82ca8fa8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua);
	TScriptState_joshua_idle<char_script_Joshua>* new_state_joshua_idle = new TScriptState_joshua_idle<char_script_Joshua>(this); AddState(new_state_joshua_idle); // FUNCTION: SHH360 0x82ca8d68 // FUNCTION: SHH360 0x82ca8de8
	TScriptState_joshua_nav<char_script_Joshua>* new_state_joshua_nav = new TScriptState_joshua_nav<char_script_Joshua>(this); AddState(new_state_joshua_nav); // FUNCTION: SHH360 0x82ca8e30 // FUNCTION: SHH360 0x82ca8ed0
}

void char_script_Joshua::InitCollision() // FUNCTION: SHH 0x1091f4d0 // FUNCTION: SHH360 0x82ca8938
{
	parent::InitCollision();
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua);
	m_capsule_Dbind_hips = DefineCollisionCapsule("Dbind_hips", 0x10);
	m_capsule_Dbind_rightarm = DefineCollisionCapsule("Dbind_rightarm", 0x10);
	m_capsule_Dbind_leftarm = DefineCollisionCapsule("Dbind_leftarm", 0x10);
	m_capsule_Dbind_spine = DefineCollisionCapsule("Dbind_spine", 0x10);
	m_capsule_Dbind_rightleg = DefineCollisionCapsule("Dbind_rightleg", 0x10);
	m_capsule_Dbind_leftleg = DefineCollisionCapsule("Dbind_leftleg", 0x10);
	m_capsule_Dbind_head = DefineCollisionCapsule("Dbind_head", 0x10);
}

void char_script_Joshua::PreCache() // FUNCTION: SHH 0x1091f5a0 // FUNCTION: SHH360 0x82ca8a28
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); }

void char_script_Joshua::InitScript() // FUNCTION: SHH 0x1091f5c0 // FUNCTION: SHH360 0x82ca8a30
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua);
	c.Health_InitialSetup(150.0f, 150.0f);
	c.Health_SetCritical(10.0f);
	c.turnSpeed = c.Walk_TurnSpeed_Min;
	c.iCurrentWatch = 5;
}

void char_script_Joshua::InitInLevel() // FUNCTION: SHH 0x1091f630 // FUNCTION: SHH360 0x82ca8a90
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); }

void char_script_Joshua::StartFX() // FUNCTION: SHH 0x1091f650 // FUNCTION: SHH360 0x82ca8a98
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); }

void char_script_Joshua::StopFX() // FUNCTION: SHH 0x1091f670 // FUNCTION: SHH360 0x82ca8aa0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); }

void char_script_Joshua::TickScript(float elapsed) // FUNCTION: SHH 0x1091f690 // FUNCTION: SHH360 0x82ca8aa8
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); }

bool char_script_Joshua::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x1091f6c0 // FUNCTION: SHH360 0x82ca8ab0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }

void char_script_Joshua::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x1091f710 // FUNCTION: SHH360 0x82ca8ad8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); parent::ExecuteCommonMoves(elapsed);
}

bool char_script_Joshua::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x1091f740 // FUNCTION: SHH360 0x82ca8ae0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }
}

void char_script_Joshua::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x1091f770 // FUNCTION: SHH360 0x82ca8ae8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua);
	switch (action)
	{
	case ACTIONTYPE_INVALID: switch (event) { default: break; } break;
	default: parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted); break;
	}
}

bool char_script_Joshua::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x1091f7d0 // FUNCTION: SHH360 0x82ca8af8
{ SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); return parent::Script_ExecuteScript(ScriptName, __pOptionalData); }

void char_script_Joshua::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x1091f800 // FUNCTION: SHH360 0x82ca8b00
{ SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }

void char_script_Joshua::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x1091f850 // FUNCTION: SHH360 0x82ca8b40
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua);
	bHandled = true;
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}

void char_script_Joshua::TickStateManager(float elapsed) // FUNCTION: SHH 0x1091f8b0 // FUNCTION: SHH360 0x82ca8b50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);
	c.ExecuteConditionalScripts(elapsed);
}

void char_script_Joshua::UpdateVariables(float elapsed) // FUNCTION: SHH 0x1091f930 // FUNCTION: SHH360 0x82ca9098
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua);
	parent::UpdateVariables(elapsed);
	c.bInTurn = c.IsCurSequence(sq_idx_Josh_TurnL_90) || c.IsCurSequence(sq_idx_Josh_TurnR_90) || c.IsCurSequence(sq_idx_Josh_TurnL_180)
		|| c.IsCurSequence(sq_idx_Josh_TurnR_180) || c.IsCurSequence(sq_idx_Josh_TurnR_180_torun);
	c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000);
}

void char_script_Joshua::InitLocals() // FUNCTION: SHH 0x10920da0 // FUNCTION: SHH360 0x82ca98d8
{
	parent::InitLocals();
	sIdle = sq_idx_Josh_Idle;
	sTurnL = sq_idx_Josh_TurnL_90;
	sTurnR = sq_idx_Josh_TurnR_90;
	sTurnL180 = sq_idx_Josh_TurnL_180;
	sTurnR180 = sq_idx_Josh_TurnR_180;
	sOmni_NavF = sq_idx_Josh_WalkF;
	sOmni_Run = sq_idx_Josh_RunF;
	bInTurn = false;
	Run_Anim_Speed_Min = 0.5f;
	Run_Anim_Speed_Max = 1.0f;
}

// FUNCTION: SHH 0x10920e90 ??_Gchar_script_Joshua@@UAEPAXI@Z // FUNCTION: SHH360 0x82ca9a30

void char_script_Joshua::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x1091fa00 // FUNCTION: SHH360 0x82ca8be0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua);
	parent::ExecuteFirstScriptTick(elapsed);
}

void char_script_Joshua::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x1091fa30 // FUNCTION: SHH360 0x82ca8be8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f) { /* No character-specific script in this branch. */ }
}

// FUNCTION: SHH360 0x82ca8c60 ??1?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@UAA@XZ
// FUNCTION: SHH360 0x82ca8c70 ??0?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@QAA@PAUchar_script_Joshua@@PBDIH@Z
// FUNCTION: SHH360 0x82ca8ce8 ?GetRTTIName@?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@SAPBDXZ
// FUNCTION: SHH360 0x82ca8f70 ?GetRTTI@?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82ca9978 ??1char_script_Joshua@@UAA@XZ

// FUNCTION: SHH360 0x831aa478 static ??__Etmp_cs_Joshua_@@YAXXZ
// FUNCTION: SHH360 0x832e97b0 static ??__FclassInfo@?1??SetupClassInfo@char_script_Joshua@@UAAXXZ@YAXXZ
