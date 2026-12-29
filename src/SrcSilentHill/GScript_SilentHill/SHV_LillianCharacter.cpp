// SHV_LillianCharacter.cpp -- Lillian character script
#include "SHV_LillianCharacter.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
static scripting::TScriptCharacterDefImpl<char_script_Lillian> tmp_cs_Lillian_("Lillian"); // FUNCTION: SHH360 0x82cb80a8
#include "AutoGenCharSeq.h"
bool char_script_Lillian::m_unDeadStripped;
// FUNCTION: SHH 0x109330e0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Lillian@@@scripting@@UAEPAUTScriptCharacter@2@XZ // FUNCTION: SHH360 0x82cb8348

SCRIPT_CHARACTER_CLASS_INFO(char_script_Lillian) // FUNCTION: SHH 0x10932840 // FUNCTION: SHH 0x109328c0 // FUNCTION: SHH360 0x82cb80e8 // FUNCTION: SHH360 0x82cb84b0

	m_classInfo->m_reactionTable.Add("r_projectile");
	m_classInfo->m_bodyTable = "b_HumanFemale";
	m_classInfo->m_soundTable = "s_HumanFemale";

	m_classInfo->m_charType2 = "Lillian";

	m_classInfo->m_categories.Add("HumanFemale");






	RegisterBoneGroup(1, "upperBody");
	RegisterBoneGroup(2, "lowerBody");
	RegisterBoneGroup(14, "head");
	RegisterBoneGroup(3, "lArm");
	RegisterBoneGroup(4, "rArm");
	RegisterBoneGroup(5, "lHand");
	RegisterBoneGroup(6, "rHand");
	RegisterBoneGroup(7, "fullBody");




	RegisterBoneGroup(10, "face_eyeballs");
	RegisterBoneGroup(11, "face_brows");
	RegisterBoneGroup(12, "face_eyelids");
	RegisterBoneGroup(13, "face_mouth");

	FacialAnimation_Setup("lillian_meshanim_eyeballs", "lillian_meshanim_eyebrows", "lillian_meshanim_eyes", "lillian_meshanim_mouth", "elle_meshanim_head");

}
void char_script_Lillian::AddStates() // FUNCTION: SHH 0x10932a20 // FUNCTION: SHH360 0x82cb7de8
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lillian); parent::AddStates();
}

// PreCache
void char_script_Lillian::PreCache() // FUNCTION: SHH 0x10932a40 // FUNCTION: SHH360 0x82cb7df0
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Lillian); }
// InitScript
void char_script_Lillian::InitScript() // FUNCTION: SHH 0x10932a60 // FUNCTION: SHH360 0x82cb7df8
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Lillian);


	c.Health_InitialSetup(150.0f, 150.0f);
	c.Health_SetCritical(10.0f);













	c.iCurrentWatch = 5;









	c.sIdle = sq_idx_Female_Idle;

	c.sIdle_Look = sq_idx_Female_Look;
	c.sOmni_NavF = sq_idx_Female_Omni_NavF;
	c.sOmni_NavB = sq_idx_Female_Omni_NavB;
	c.sTurnL = sq_idx_Female_TurnL;

	c.sTurnR = sq_idx_Female_TurnR;
	c.sIdle_Hurt = sq_idx_Female_Idle;

	c.sIdle_Look_Hurt = sq_idx_Female_Look;
	c.sOmni_NavF_Hurt = sq_idx_Female_Omni_NavF;
	c.sOmni_NavB_Hurt = sq_idx_Female_Omni_NavB;
	c.sTurnL_Hurt = sq_idx_Female_TurnL;

	c.sTurnR_Hurt = sq_idx_Female_TurnR;

	c.sStun = sq_idx_Female_Idle;

	c.sDeath = sq_idx_Female_Death; }
void char_script_Lillian::InitInLevel() // FUNCTION: SHH 0x10932ba0 // FUNCTION: SHH360 0x82cb7ee0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Lillian); }
// StartFX
void char_script_Lillian::StartFX() // FUNCTION: SHH 0x10932bc0 // FUNCTION: SHH360 0x82cb7ee8
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Lillian); }
// StopFX
void char_script_Lillian::StopFX() // FUNCTION: SHH 0x10932be0 // FUNCTION: SHH360 0x82cb7ef0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Lillian); }
// TickScript
void char_script_Lillian::TickScript(float elapsed) // FUNCTION: SHH 0x10932c00 // FUNCTION: SHH360 0x82cb7ef8
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Lillian); }
// IsMoveConditionMet
bool char_script_Lillian::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10932c30 // FUNCTION: SHH360 0x82cb7f00
{ SCRIPT_CHARACTER_CONTEXT(char_script_Lillian); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }
void char_script_Lillian::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10932c80 // FUNCTION: SHH360 0x82cb7f28
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lillian); parent::ExecuteCommonMoves(elapsed);
}

// CheckActionPreconditions
bool char_script_Lillian::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10932cb0 // FUNCTION: SHH360 0x82cb7f30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lillian);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_Lillian::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10932ce0 // FUNCTION: SHH360 0x82cb7f38
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lillian);
	switch (action)
	{
	case ACTIONTYPE_INVALID: switch (event) { default: break; } break;
	default: parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted); break;
	} }
bool char_script_Lillian::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10932d40 // FUNCTION: SHH360 0x82cb7f48
{ SCRIPT_CHARACTER_CONTEXT(char_script_Lillian); return parent::Script_ExecuteScript(ScriptName, __pOptionalData);

}
void char_script_Lillian::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10932d70 // FUNCTION: SHH360 0x82cb7f50
{ SCRIPT_CHARACTER_CONTEXT(char_script_Lillian); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
void char_script_Lillian::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10932dc0 // FUNCTION: SHH360 0x82cb7f90
{ SCRIPT_CHARACTER_CONTEXT(char_script_Lillian); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }






// TickStateManager
void char_script_Lillian::TickStateManager(float elapsed) // FUNCTION: SHH 0x10932e10 // FUNCTION: SHH360 0x82cb7fd0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lillian);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}



// UpdateVariables
void char_script_Lillian::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10932e90 // FUNCTION: SHH360 0x82cb8060
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lillian);
	parent::UpdateVariables(elapsed);
}






// ExecuteFirstScriptTick
void char_script_Lillian::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10932ec0 // FUNCTION: SHH360 0x82cb8068
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lillian);
	parent::ExecuteFirstScriptTick(elapsed);

}




// ExecuteConditionalScripts
void char_script_Lillian::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10932ef0 // FUNCTION: SHH360 0x82cb8070
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lillian);


	parent::ExecuteConditionalScripts(elapsed);





	if (c.Health_GetPoints() > 0.0f) { /* No character-specific script in this branch. */ }















}





// Deleting destructor frame differs around the inlined base destructors.
// FUNCTION: SHH 0x10933360 ??_Gchar_script_Lillian@@UAEPAXI@Z // FUNCTION: SHH360 0x82cb83c0
// FUNCTION: SHH360 0x82cb8308 ??1char_script_Lillian@@UAA@XZ

// FUNCTION: SHH360 0x831ad688 static ??__Etmp_cs_Lillian_@@YAXXZ
// FUNCTION: SHH360 0x832ebbf8 static ??__FclassInfo@?1??SetupClassInfo@char_script_Lillian@@UAAXXZ@YAXXZ
