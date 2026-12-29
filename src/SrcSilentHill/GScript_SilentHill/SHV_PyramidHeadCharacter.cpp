#include "SHV_PyramidHeadCharacter.h"
#include "SHV_BaseState_Interaction.h"
#include "SHV_PyrHeadState_Idle.h"
#include "SHV_PyrHeadState_Nav.h"
#include "SHV_PyrHeadState_Stalk.h"
#include "SHV_NightmareState_Death.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
// FUNCTION: SHH 0x10a60f20 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_PyramidHead@@@scripting@@UAEPAUTScriptCharacter@2@XZ // FUNCTION: SHH360 0x82d90908
static scripting::TScriptCharacterDefImpl<char_script_PyramidHead> tmp_cs_PyramidHead_("PyramidHead"); bool char_script_PyramidHead::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_PyramidHead) // FUNCTION: SHH 0x10a5f0d0 // FUNCTION: SHH 0x10a5f150 // FUNCTION: SHH360 0x82d90c30 // FUNCTION: SHH360 0x82d91bd0 // FUNCTION: SHH360 0x82d90820
	m_classInfo->m_attackTable.Add("a_PyramidHead");
	m_classInfo->m_reactionTable.Add("r_PyramidHead");
	m_classInfo->m_bodyTable = "b_PyramidHead";
	m_classInfo->m_soundTable = "s_PyramidHead";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "PyramidHead";
	m_classInfo->m_categories.Add("PyramidHead");




}
void char_script_PyramidHead::AddStates() // FUNCTION: SHH 0x10a5f200 // FUNCTION: SHH360 0x82d91440
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	TScriptState_interaction<char_script_PyramidHead>* new_state_interaction = new TScriptState_interaction<char_script_PyramidHead>(this); AddState(new_state_interaction); // FUNCTION: SHH360 0x82d90ca0 // FUNCTION: SHH360 0x82d90ec0
	TScriptState_pyramidhead_idle<char_script_PyramidHead>* new_state_pyramidhead_idle = new TScriptState_pyramidhead_idle<char_script_PyramidHead>(this); AddState(new_state_pyramidhead_idle); // FUNCTION: SHH360 0x82d90f08 // FUNCTION: SHH360 0x82d90f88
	TScriptState_pyramidhead_navigation<char_script_PyramidHead>* new_state_pyramidhead_navigation = new TScriptState_pyramidhead_navigation<char_script_PyramidHead>(this); AddState(new_state_pyramidhead_navigation); // FUNCTION: SHH360 0x82d90f98 // FUNCTION: SHH360 0x82d91068
	TScriptState_pyramidhead_stalk<char_script_PyramidHead>* new_state_pyramidhead_stalk = new TScriptState_pyramidhead_stalk<char_script_PyramidHead>(this); AddState(new_state_pyramidhead_stalk); // FUNCTION: SHH360 0x82d91078 // FUNCTION: SHH360 0x82d911a8
	TScriptState_nightmare_death<char_script_PyramidHead>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_PyramidHead>(this); AddState(new_state_nightmare_death); // FUNCTION: SHH360 0x82d911b8 // FUNCTION: SHH360 0x82d91290
}
void char_script_PyramidHead::InitCollision() // FUNCTION: SHH 0x10a5f500 // FUNCTION: SHH360 0x82d90348
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);



	m_capsule_Dbind_rightUpLeg = DefineCollisionCapsule("Dbind_rightUpLeg", 0x10400);
	m_capsule_Dbind_rightLeg = DefineCollisionCapsule("Dbind_rightLeg", 0x20400);


	m_capsule_Dbind_leftUpLeg = DefineCollisionCapsule("Dbind_leftUpLeg", 0x100200);
	m_capsule_Dbind_leftLeg = DefineCollisionCapsule("Dbind_leftLeg", 0x200200);



	m_capsule_Dbind_neck1 = DefineCollisionCapsule("Dbind_neck1", 0x180);
	m_capsule_Dbind_spine2 = DefineCollisionCapsule("Dbind_spine2", 0xf800);





	m_capsule_Dbind_leftArm = DefineCollisionCapsule("Dbind_leftArm", 0x20000200);
	m_capsule_Dbind_leftForearm = DefineCollisionCapsule("Dbind_leftForearm", 0x10000200);
	m_capsule_Dbind_leftHand = DefineCollisionCapsule("Dbind_leftHand", 0x40000200);


	m_capsule_Dbind_rightArm = DefineCollisionCapsule("Dbind_rightArm", 0x2000400);
	m_capsule_Dbind_rightForearm = DefineCollisionCapsule("Dbind_rightForearm", 0x1000400);
	m_capsule_Dbind_rightHand = DefineCollisionCapsule("Dbind_rightHand", 0x4000400);

	m_capsule_Dbind_sword = DefineCollisionCapsule("Dbind_sword", 0x4000400);

}
void char_script_PyramidHead::PreCache() // FUNCTION: SHH 0x10a5f680 // FUNCTION: SHH360 0x82d90508
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	c.SoundPreCache("pyramidhead");
}
void char_script_PyramidHead::InitScript() // FUNCTION: SHH 0x10a5f6b0 // FUNCTION: SHH360 0x82d90548
{
	parent::InitScript(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	c.SoundCache("pyramidhead", -1);
	c.Health_InitialSetup(100000.0f, 100000.0f);
	c.Health_SetCritical(10.0f);
	c.iCurrentWatch = 5;
}
void char_script_PyramidHead::InitInLevel() // FUNCTION: SHH 0x10a5f720 // FUNCTION: SHH360 0x82d905b8
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); }

void char_script_PyramidHead::StartFX() // FUNCTION: SHH 0x10a5f740 // FUNCTION: SHH360 0x82d905c0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); }

void char_script_PyramidHead::StopFX() // FUNCTION: SHH 0x10a5f760 // FUNCTION: SHH360 0x82d905c8
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); }

void char_script_PyramidHead::TickScript(float elapsed) // FUNCTION: SHH 0x10a5f780 // FUNCTION: SHH360 0x82d905d0
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); }

bool char_script_PyramidHead::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10a5f7b0 // FUNCTION: SHH360 0x82d905d8
{ SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }
void char_script_PyramidHead::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10a5f800 // FUNCTION: SHH360 0x82d90600
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	parent::ExecuteCommonMoves(elapsed);
	c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_PH_Smash, 0, 10, false, 24);
	c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_PH_Slice_Left, 0, 10, false, 24);
}
bool char_script_PyramidHead::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10a5f880 // FUNCTION: SHH360 0x82d906b8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
bool char_script_PyramidHead::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10a5f8b0 // FUNCTION: SHH360 0x82d906c0
{ SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}

void char_script_PyramidHead::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a5f8e0 // FUNCTION: SHH360 0x82d906c8
{ SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
void char_script_PyramidHead::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a5f930 // FUNCTION: SHH360 0x82d90708
{ SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }




void char_script_PyramidHead::TickStateManager(float elapsed) // FUNCTION: SHH 0x10a5f980 // FUNCTION: SHH360 0x82d90748
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);
	c.ExecuteConditionalScripts(elapsed);
}




void char_script_PyramidHead::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10a5fa00 // FUNCTION: SHH360 0x82d907d8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); parent::UpdateVariables(elapsed);

}







void char_script_PyramidHead::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10a5fa30 // FUNCTION: SHH360 0x82d907e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); parent::ExecuteFirstScriptTick(elapsed);


}





void char_script_PyramidHead::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10a5fa60 // FUNCTION: SHH360 0x82d907e8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f) {}
}


// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10a5fd10 ?Init@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d90cd0
// FUNCTION: SHH 0x10a5fd30 ?Enter@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d90cd8
// FUNCTION: SHH 0x10a5fda0 ?Exit@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d90d48
// FUNCTION: SHH 0x10a5fe00 ?SetAnim@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d90da8
// FUNCTION: SHH 0x10a5fe20 ?ScoreControl@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAE_NXZ // FUNCTION: SHH360 0x82d90db0
// FUNCTION: SHH 0x10a5fe40 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d90db8
// FUNCTION: SHH 0x10a5fec0 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d90e38
// FUNCTION: SHH 0x10a5fee0 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d90e40
// FUNCTION: SHH 0x10a5ff60 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82d91660
// FUNCTION: SHH 0x10a5ff90 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82d91698
// FUNCTION: SHH 0x10a60010 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82d90ed0
// FUNCTION: SHH 0x10a60040 ?GetTypeName@?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@UAEPBDXZ // FUNCTION: SHH360 0x82d909b0
// FUNCTION: SHH 0x10a60060 ?Init@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d90f38
// FUNCTION: SHH 0x10a60080 ?Enter@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d90f40
// FUNCTION: SHH 0x10a600c0 ?Exit@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d90f50
// FUNCTION: SHH 0x10a600e0 ?SetAnim@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d90f58
// FUNCTION: SHH 0x10a60120 ?ScoreControl@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAE_NXZ // FUNCTION: SHH360 0x82d90f70
// FUNCTION: SHH 0x10a60140 ?ExecuteNavigation@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d91728
// FUNCTION: SHH 0x10a602b0 ?ExecuteMoves@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d90f78
// FUNCTION: SHH 0x10a602d0 ?DuringCommitted@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d90f80
// FUNCTION: SHH 0x10a602f0 ?Init@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d90fc8
// FUNCTION: SHH 0x10a60310 ?Enter@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d90fd0
// FUNCTION: SHH 0x10a60350 ?Exit@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d91010
// FUNCTION: SHH 0x10a60390 ?SetAnim@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d91860
// FUNCTION: SHH 0x10a603f0 ?ScoreControl@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAE_NXZ // FUNCTION: SHH360 0x82d918d0
// FUNCTION: SHH 0x10a607c0 ?ExecuteNavigation@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d91a30
// FUNCTION: SHH 0x10a60940 ?ExecuteMoves@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d91058
// FUNCTION: SHH 0x10a60960 ?DuringCommitted@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d91060
// FUNCTION: SHH 0x10a60980 ?Init@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d910a8
// FUNCTION: SHH 0x10a609a0 ?Enter@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d910b0
// FUNCTION: SHH 0x10a609e0 ?Exit@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d910c0
// FUNCTION: SHH 0x10a60a20 ?SetAnim@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d91108
// FUNCTION: SHH 0x10a60a40 ?ScoreControl@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAE_NXZ // FUNCTION: SHH360 0x82d91110
// FUNCTION: SHH 0x10a60b50 ?ExecuteNavigation@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d91170
// FUNCTION: SHH 0x10a60b90 ?ExecuteMoves@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d91188
// FUNCTION: SHH 0x10a60bb0 ?DuringCommitted@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d91190
// FUNCTION: SHH 0x10a60bf0 ?Init@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d911e8
// FUNCTION: SHH 0x10a60c10 ?Enter@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d911f0
// FUNCTION: SHH 0x10a60c40 ?Exit@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d911f8
// FUNCTION: SHH 0x10a60c70 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXXZ // FUNCTION: SHH360 0x82d91200
// FUNCTION: SHH 0x10a60ca0 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAE_NXZ // FUNCTION: SHH360 0x82d91208
// FUNCTION: SHH 0x10a60d20 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d91278
// FUNCTION: SHH 0x10a60d40 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d91280
// FUNCTION: SHH 0x10a60d70 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXM@Z // FUNCTION: SHH360 0x82d91288
// FUNCTION: SHH 0x10a60da0 ??_G?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d912a0
// FUNCTION: SHH 0x10a60de0 ??_E?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d912e8
// FUNCTION: SHH 0x10a60e20 ??_G?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d91330
// FUNCTION: SHH 0x10a60e60 ??_E?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d91378
// FUNCTION: SHH 0x10a60ea0 ??_E?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82d913c0
// FUNCTION: SHH 0x10a60ee0 ??_G?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@UAEPAXI@Z // FUNCTION: SHH360 0x82d909c0
// FUNCTION: SHH 0x10a61260 ??_Gchar_script_PyramidHead@@UAEPAXI@Z // FUNCTION: SHH360 0x82d90bd0

// FUNCTION: SHH360 0x82d90980 ??1?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@UAA@XZ
// FUNCTION: SHH360 0x82d90990 ??0?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@QAA@PAUchar_script_PyramidHead@@PBDIH@Z
// FUNCTION: SHH360 0x82d90a08 ?GetRTTIName@?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@SAPBDXZ
// FUNCTION: SHH360 0x82d91408 ?GetRTTI@?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82d908d0 ??1char_script_PyramidHead@@UAA@XZ

// FUNCTION: SHH360 0x831c7b48 static ??__Etmp_cs_PyramidHead_@@YAXXZ
// FUNCTION: SHH360 0x832feef0 static ??__FclassInfo@?1??SetupClassInfo@char_script_PyramidHead@@UAAXXZ@YAXXZ
