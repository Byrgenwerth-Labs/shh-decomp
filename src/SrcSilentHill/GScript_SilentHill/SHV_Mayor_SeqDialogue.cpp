// SHV_Mayor_SeqDialogue.cpp
#include "SHV_MayorCharacter.h"
#include "AutoGenCharSeq.h"





short char_script_Mayor::Mayor_GetRandom_Idle() // FUNCTION: SHH 0x109246d0 // FUNCTION: SHH360 0x82cac950
{
	char_script_Mayor& c = *this;

	switch (c.giRandom(0, 3))
	{
		default:
		case 0: return sq_idx_Mayor_Drunk_Idle1;
		case 1: return sq_idx_Mayor_Drunk_Idle2;
		case 2: return sq_idx_Mayor_Drunk_Idle3;
		case 3: return sq_idx_Mayor_Drunk_Idle4;
	}
}

short sq_idx_Mayor_Drunk_Idle1;
SCRIPT_SEQUENCE(seq_Mayor_Drunk_Idle1, char_script_Mayor, "Mayor_Drunk_Idle1", sq_idx_Mayor_Drunk_Idle1) // FUNCTION: SHH 0x10924730 // FUNCTION: SHH360 0x82caef18

SCRIPT_SEQUENCE_INIT(seq_Mayor_Drunk_Idle1) // FUNCTION: SHH 0x10924780 // FUNCTION: SHH360 0x82caef80
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM05"));
	m_animName = "MYR_Dialog_Drunk_Idle1";


SCRIPT_SEQUENCE_EVENTS(seq_Mayor_Drunk_Idle1) // FUNCTION: SHH 0x10924800 // FUNCTION: SHH360 0x82cad4b8
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle1, char_script_Mayor, TDummyCondition condition, ) // FUNCTION: SHH 0x109248c0 // FUNCTION: SHH360 0x82cac9e0
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle1, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) // FUNCTION: SHH 0x109248e0 // FUNCTION: SHH360 0x82cac9e8


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle1, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Mayor_GetRandom_Idle(), 0, 10, true);) // FUNCTION: SHH 0x10924920 // FUNCTION: SHH360 0x82caca38


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle1, char_script_Mayor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10924950 // FUNCTION: SHH360 0x82caca80
SCRIPT_SEQUENCE_TICK(seq_Mayor_Drunk_Idle1, char_script_Mayor) // FUNCTION: SHH 0x10924970 // FUNCTION: SHH360 0x82caca88

SCRIPT_SEQUENCE_INSTANCE(seq_Mayor_Drunk_Idle1) // FUNCTION: SHH360 0x82cae120



short sq_idx_Mayor_Drunk_Idle2;
SCRIPT_SEQUENCE(seq_Mayor_Drunk_Idle2, char_script_Mayor, "Mayor_Drunk_Idle2", sq_idx_Mayor_Drunk_Idle2) // FUNCTION: SHH 0x109249a0 // FUNCTION: SHH360 0x82cae170

SCRIPT_SEQUENCE_INIT(seq_Mayor_Drunk_Idle2) // FUNCTION: SHH 0x109249f0 // FUNCTION: SHH360 0x82caefe8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM05"));
	m_animName = "MYR_Dialog_Drunk_Idle2";

SCRIPT_SEQUENCE_EVENTS(seq_Mayor_Drunk_Idle2) // FUNCTION: SHH 0x10924a70 // FUNCTION: SHH360 0x82cad590
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle2, char_script_Mayor, TDummyCondition condition, ) // FUNCTION: SHH 0x10924b30 // FUNCTION: SHH360 0x82caca90
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle2, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) // FUNCTION: SHH 0x10924b50 // FUNCTION: SHH360 0x82caca98


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle2, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Mayor_GetRandom_Idle(), 0, 10, true);) // FUNCTION: SHH 0x10924b90 // FUNCTION: SHH360 0x82cacae8


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle2, char_script_Mayor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10924bc0 // FUNCTION: SHH360 0x82cacb30
SCRIPT_SEQUENCE_TICK(seq_Mayor_Drunk_Idle2, char_script_Mayor) // FUNCTION: SHH 0x10924be0 // FUNCTION: SHH360 0x82cacb38

SCRIPT_SEQUENCE_INSTANCE(seq_Mayor_Drunk_Idle2) // FUNCTION: SHH360 0x82cae1d8



short sq_idx_Mayor_Drunk_Idle3;
SCRIPT_SEQUENCE(seq_Mayor_Drunk_Idle3, char_script_Mayor, "Mayor_Drunk_Idle3", sq_idx_Mayor_Drunk_Idle3) // FUNCTION: SHH 0x10924c10 // FUNCTION: SHH360 0x82cae228

SCRIPT_SEQUENCE_INIT(seq_Mayor_Drunk_Idle3) // FUNCTION: SHH 0x10924c60 // FUNCTION: SHH360 0x82caf050
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM05"));
	m_animName = "MYR_Dialog_Drunk_Idle3";


SCRIPT_SEQUENCE_EVENTS(seq_Mayor_Drunk_Idle3) // FUNCTION: SHH 0x10924ce0 // FUNCTION: SHH360 0x82cad668
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle3, char_script_Mayor, TDummyCondition condition, ) // FUNCTION: SHH 0x10924da0 // FUNCTION: SHH360 0x82cacb40
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle3, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) // FUNCTION: SHH 0x10924dc0 // FUNCTION: SHH360 0x82cacb48


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle3, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Mayor_GetRandom_Idle(), 0, 10, true);) // FUNCTION: SHH 0x10924e00 // FUNCTION: SHH360 0x82cacb98


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle3, char_script_Mayor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10924e30 // FUNCTION: SHH360 0x82cacbe0
SCRIPT_SEQUENCE_TICK(seq_Mayor_Drunk_Idle3, char_script_Mayor) // FUNCTION: SHH 0x10924e50 // FUNCTION: SHH360 0x82cacbe8

SCRIPT_SEQUENCE_INSTANCE(seq_Mayor_Drunk_Idle3) // FUNCTION: SHH360 0x82cae290



short sq_idx_Mayor_Drunk_Idle4;
SCRIPT_SEQUENCE(seq_Mayor_Drunk_Idle4, char_script_Mayor, "Mayor_Drunk_Idle4", sq_idx_Mayor_Drunk_Idle4) // FUNCTION: SHH 0x10924e80 // FUNCTION: SHH360 0x82cae2e0

SCRIPT_SEQUENCE_INIT(seq_Mayor_Drunk_Idle4) // FUNCTION: SHH 0x10924ed0 // FUNCTION: SHH360 0x82caf0b8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM05"));
	m_animName = "MYR_Dialog_Drunk_Idle4";


SCRIPT_SEQUENCE_EVENTS(seq_Mayor_Drunk_Idle4) // FUNCTION: SHH 0x10924f50 // FUNCTION: SHH360 0x82cad740
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle4, char_script_Mayor, TDummyCondition condition, ) // FUNCTION: SHH 0x10925010 // FUNCTION: SHH360 0x82cacbf0
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle4, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) // FUNCTION: SHH 0x10925030 // FUNCTION: SHH360 0x82cacbf8


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle4, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Mayor_GetRandom_Idle(), 0, 10, true);) // FUNCTION: SHH 0x10925070 // FUNCTION: SHH360 0x82cacc48


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Idle4, char_script_Mayor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109250a0 // FUNCTION: SHH360 0x82cacc90
SCRIPT_SEQUENCE_TICK(seq_Mayor_Drunk_Idle4, char_script_Mayor) // FUNCTION: SHH 0x109250c0 // FUNCTION: SHH360 0x82cacc98

SCRIPT_SEQUENCE_INSTANCE(seq_Mayor_Drunk_Idle4) // FUNCTION: SHH360 0x82cae348



short sq_idx_Mayor_Turn_180;
SCRIPT_SEQUENCE(seq_Mayor_Turn_180, char_script_Mayor, "Mayor_Turn_180", sq_idx_Mayor_Turn_180) // FUNCTION: SHH 0x109250f0 // FUNCTION: SHH360 0x82cae398

SCRIPT_SEQUENCE_INIT(seq_Mayor_Turn_180) // FUNCTION: SHH 0x10925140 // FUNCTION: SHH360 0x82caf120
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM05"));
	m_animName = "MYR_TurnToFace180";


SCRIPT_SEQUENCE_EVENTS(seq_Mayor_Turn_180) // FUNCTION: SHH 0x109251c0 // FUNCTION: SHH360 0x82cad818
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Turn_180, char_script_Mayor, TDummyCondition condition, ) // FUNCTION: SHH 0x10925280 // FUNCTION: SHH360 0x82cacca0
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Turn_180, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) // FUNCTION: SHH 0x109252a0 // FUNCTION: SHH360 0x82cacca8


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Turn_180, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Mayor_GetRandom_Idle(), 0, 10, true);) // FUNCTION: SHH 0x109252e0 // FUNCTION: SHH360 0x82caccf8


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Turn_180, char_script_Mayor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10925310 // FUNCTION: SHH360 0x82cacd40
SCRIPT_SEQUENCE_TICK(seq_Mayor_Turn_180, char_script_Mayor) // FUNCTION: SHH 0x10925330 // FUNCTION: SHH360 0x82cacd48

SCRIPT_SEQUENCE_INSTANCE(seq_Mayor_Turn_180) // FUNCTION: SHH360 0x82cae400



short sq_idx_Mayor_Drunk_Dialogue_Idle;
SCRIPT_SEQUENCE(seq_Mayor_Drunk_Dialogue_Idle, char_script_Mayor, "Mayor_Drunk_Dialogue_Idle", sq_idx_Mayor_Drunk_Dialogue_Idle) // FUNCTION: SHH 0x10925360 // FUNCTION: SHH360 0x82cae450

SCRIPT_SEQUENCE_INIT(seq_Mayor_Drunk_Dialogue_Idle) // FUNCTION: SHH 0x109253b0 // FUNCTION: SHH360 0x82caf188
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM05"));
	m_animName = "myr_dialog_lessdrunk";


SCRIPT_SEQUENCE_EVENTS(seq_Mayor_Drunk_Dialogue_Idle) // FUNCTION: SHH 0x10925440 // FUNCTION: SHH360 0x82cad8f0
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Dialogue_Idle, char_script_Mayor, TDummyCondition condition, ) // FUNCTION: SHH 0x109254e0 // FUNCTION: SHH360 0x82cacd50
	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Dialogue_Idle, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) // FUNCTION: SHH 0x10925500 // FUNCTION: SHH360 0x82cacd58


	SCRIPT_SEQUENCE_EVENT(seq_Mayor_Drunk_Dialogue_Idle, char_script_Mayor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10925540 // FUNCTION: SHH360 0x82cacda8
SCRIPT_SEQUENCE_TICK(seq_Mayor_Drunk_Dialogue_Idle, char_script_Mayor) // FUNCTION: SHH 0x10925560 // FUNCTION: SHH360 0x82cacdb0

SCRIPT_SEQUENCE_INSTANCE(seq_Mayor_Drunk_Dialogue_Idle) // FUNCTION: SHH360 0x82cae4b8

























short sq_idx_MYR_C_M_LookR;
SCRIPT_SEQUENCE(seq_MYR_C_M_LookR, char_script_Mayor, "MYR_C_M_LookR", sq_idx_MYR_C_M_LookR) SCRIPT_SEQUENCE_INIT(seq_MYR_C_M_LookR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Cas_Medm_LkR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_C_M_LookR) SCRIPT_SEQUENCE_EVENT(seq_MYR_C_M_LookR, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_C_M_LookR, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_C_M_LookR, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_C_M_LookR, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_C_M_LookR) short sq_idx_MYR_C_S_HeadBobble; // FUNCTION: SHH 0x10925590 // FUNCTION: SHH 0x109255e0 // FUNCTION: SHH 0x10925670 // FUNCTION: SHH 0x109256f0 // FUNCTION: SHH 0x10925710 // FUNCTION: SHH 0x10925750 // FUNCTION: SHH 0x10925780 // FUNCTION: SHH360 0x82cae508 // FUNCTION: SHH360 0x82caf1f8 // FUNCTION: SHH360 0x82cad9b0 // FUNCTION: SHH360 0x82cacdb8 // FUNCTION: SHH360 0x82cacdc0 // FUNCTION: SHH360 0x82cace10 // FUNCTION: SHH360 0x82cace30 // FUNCTION: SHH360 0x82cae570
SCRIPT_SEQUENCE(seq_MYR_C_S_HeadBobble, char_script_Mayor, "MYR_C_S_HeadBobble", sq_idx_MYR_C_S_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_MYR_C_S_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Cas_Subt_HdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_C_S_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_MYR_C_S_HeadBobble, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_C_S_HeadBobble, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_C_S_HeadBobble, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_C_S_HeadBobble, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_C_S_HeadBobble) short sq_idx_MYR_B_L_LeftHandSwingUp; // FUNCTION: SHH 0x109257b0 // FUNCTION: SHH 0x10925800 // FUNCTION: SHH 0x10925890 // FUNCTION: SHH 0x10925910 // FUNCTION: SHH 0x10925930 // FUNCTION: SHH 0x10925970 // FUNCTION: SHH 0x109259a0 // FUNCTION: SHH360 0x82cae5c0 // FUNCTION: SHH360 0x82caf268 // FUNCTION: SHH360 0x82cada38 // FUNCTION: SHH360 0x82cace38 // FUNCTION: SHH360 0x82cace40 // FUNCTION: SHH360 0x82cace90 // FUNCTION: SHH360 0x82caceb0 // FUNCTION: SHH360 0x82cae628
SCRIPT_SEQUENCE(seq_MYR_B_L_LeftHandSwingUp, char_script_Mayor, "MYR_B_L_LeftHandSwingUp", sq_idx_MYR_B_L_LeftHandSwingUp) SCRIPT_SEQUENCE_INIT(seq_MYR_B_L_LeftHandSwingUp) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Loud_LHndSwngUp"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_L_LeftHandSwingUp) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_L_LeftHandSwingUp, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_L_LeftHandSwingUp, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_L_LeftHandSwingUp, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_L_LeftHandSwingUp, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_L_LeftHandSwingUp) short sq_idx_MYR_B_L_Shrug; // FUNCTION: SHH 0x109259d0 // FUNCTION: SHH 0x10925a20 // FUNCTION: SHH 0x10925ab0 // FUNCTION: SHH 0x10925b30 // FUNCTION: SHH 0x10925b50 // FUNCTION: SHH 0x10925b90 // FUNCTION: SHH 0x10925bc0 // FUNCTION: SHH360 0x82cae678 // FUNCTION: SHH360 0x82caf2d8 // FUNCTION: SHH360 0x82cadac0 // FUNCTION: SHH360 0x82caceb8 // FUNCTION: SHH360 0x82cacec0 // FUNCTION: SHH360 0x82cacf10 // FUNCTION: SHH360 0x82cacf30 // FUNCTION: SHH360 0x82cae6e0
SCRIPT_SEQUENCE(seq_MYR_B_L_Shrug, char_script_Mayor, "MYR_B_L_Shrug", sq_idx_MYR_B_L_Shrug) SCRIPT_SEQUENCE_INIT(seq_MYR_B_L_Shrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Loud_Shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_L_Shrug) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_L_Shrug, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_L_Shrug, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_L_Shrug, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_L_Shrug, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_L_Shrug) short sq_idx_MYR_B_M_HeadNod; // FUNCTION: SHH 0x10925bf0 // FUNCTION: SHH 0x10925c40 // FUNCTION: SHH 0x10925cd0 // FUNCTION: SHH 0x10925d50 // FUNCTION: SHH 0x10925d70 // FUNCTION: SHH 0x10925db0 // FUNCTION: SHH 0x10925de0 // FUNCTION: SHH360 0x82cae730 // FUNCTION: SHH360 0x82caf348 // FUNCTION: SHH360 0x82cadb48 // FUNCTION: SHH360 0x82cacf38 // FUNCTION: SHH360 0x82cacf40 // FUNCTION: SHH360 0x82cacf90 // FUNCTION: SHH360 0x82cacfb0 // FUNCTION: SHH360 0x82cae798
SCRIPT_SEQUENCE(seq_MYR_B_M_HeadNod, char_script_Mayor, "MYR_B_M_HeadNod", sq_idx_MYR_B_M_HeadNod) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_HeadNod) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_HdNod"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_HeadNod) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_HeadNod, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_HeadNod, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_HeadNod, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_HeadNod, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_HeadNod) short sq_idx_MYR_B_M_LeanF_HeadBobble; // FUNCTION: SHH 0x10925e10 // FUNCTION: SHH 0x10925e60 // FUNCTION: SHH 0x10925ef0 // FUNCTION: SHH 0x10925f70 // FUNCTION: SHH 0x10925f90 // FUNCTION: SHH 0x10925fd0 // FUNCTION: SHH 0x10926000 // FUNCTION: SHH360 0x82cae7e8 // FUNCTION: SHH360 0x82caf3b8 // FUNCTION: SHH360 0x82cadbd0 // FUNCTION: SHH360 0x82cacfb8 // FUNCTION: SHH360 0x82cacfc0 // FUNCTION: SHH360 0x82cad010 // FUNCTION: SHH360 0x82cad030 // FUNCTION: SHH360 0x82cae850
SCRIPT_SEQUENCE(seq_MYR_B_M_LeanF_HeadBobble, char_script_Mayor, "MYR_B_M_LeanF_HeadBobble", sq_idx_MYR_B_M_LeanF_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_LeanF_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_LeanFwdHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_LeanF_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LeanF_HeadBobble, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LeanF_HeadBobble, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LeanF_HeadBobble, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_LeanF_HeadBobble, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_LeanF_HeadBobble) short sq_idx_MYR_B_M_LookL; // FUNCTION: SHH 0x10926030 // FUNCTION: SHH 0x10926080 // FUNCTION: SHH 0x10926110 // FUNCTION: SHH 0x10926190 // FUNCTION: SHH 0x109261b0 // FUNCTION: SHH 0x109261f0 // FUNCTION: SHH 0x10926220 // FUNCTION: SHH360 0x82cae8a0 // FUNCTION: SHH360 0x82caf428 // FUNCTION: SHH360 0x82cadc58 // FUNCTION: SHH360 0x82cad038 // FUNCTION: SHH360 0x82cad040 // FUNCTION: SHH360 0x82cad090 // FUNCTION: SHH360 0x82cad0b0 // FUNCTION: SHH360 0x82cae908
SCRIPT_SEQUENCE(seq_MYR_B_M_LookL, char_script_Mayor, "MYR_B_M_LookL", sq_idx_MYR_B_M_LookL) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_LookL) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_LkL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_LookL) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookL, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookL, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookL, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_LookL, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_LookL) short sq_idx_MYR_B_M_LookR; // FUNCTION: SHH 0x10926250 // FUNCTION: SHH 0x109262a0 // FUNCTION: SHH 0x10926330 // FUNCTION: SHH 0x109263b0 // FUNCTION: SHH 0x109263d0 // FUNCTION: SHH 0x10926410 // FUNCTION: SHH 0x10926440 // FUNCTION: SHH360 0x82cae958 // FUNCTION: SHH360 0x82caf498 // FUNCTION: SHH360 0x82cadce0 // FUNCTION: SHH360 0x82cad0b8 // FUNCTION: SHH360 0x82cad0c0 // FUNCTION: SHH360 0x82cad110 // FUNCTION: SHH360 0x82cad130 // FUNCTION: SHH360 0x82cae9c0
SCRIPT_SEQUENCE(seq_MYR_B_M_LookR, char_script_Mayor, "MYR_B_M_LookR", sq_idx_MYR_B_M_LookR) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_LookR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_LkR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_LookR) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookR, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookR, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookR, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_LookR, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_LookR) short sq_idx_MYR_B_M_LookR_HeadBobble; // FUNCTION: SHH 0x10926470 // FUNCTION: SHH 0x109264c0 // FUNCTION: SHH 0x10926550 // FUNCTION: SHH 0x109265d0 // FUNCTION: SHH 0x109265f0 // FUNCTION: SHH 0x10926630 // FUNCTION: SHH 0x10926660 // FUNCTION: SHH360 0x82caea10 // FUNCTION: SHH360 0x82caf508 // FUNCTION: SHH360 0x82cadd68 // FUNCTION: SHH360 0x82cad138 // FUNCTION: SHH360 0x82cad140 // FUNCTION: SHH360 0x82cad190 // FUNCTION: SHH360 0x82cad1b0 // FUNCTION: SHH360 0x82caea78
SCRIPT_SEQUENCE(seq_MYR_B_M_LookR_HeadBobble, char_script_Mayor, "MYR_B_M_LookR_HeadBobble", sq_idx_MYR_B_M_LookR_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_LookR_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_LkRHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_LookR_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookR_HeadBobble, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookR_HeadBobble, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LookR_HeadBobble, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_LookR_HeadBobble, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_LookR_HeadBobble) short sq_idx_MYR_B_M_LeanF_HeadBobbleVar; // FUNCTION: SHH 0x10926690 // FUNCTION: SHH 0x109266e0 // FUNCTION: SHH 0x10926770 // FUNCTION: SHH 0x109267f0 // FUNCTION: SHH 0x10926810 // FUNCTION: SHH 0x10926850 // FUNCTION: SHH 0x10926880 // FUNCTION: SHH360 0x82caeac8 // FUNCTION: SHH360 0x82caf578 // FUNCTION: SHH360 0x82caddf0 // FUNCTION: SHH360 0x82cad1b8 // FUNCTION: SHH360 0x82cad1c0 // FUNCTION: SHH360 0x82cad210 // FUNCTION: SHH360 0x82cad230 // FUNCTION: SHH360 0x82caeb30
SCRIPT_SEQUENCE(seq_MYR_B_M_LeanF_HeadBobbleVar, char_script_Mayor, "MYR_B_M_LeanF_HeadBobbleVar", sq_idx_MYR_B_M_LeanF_HeadBobbleVar) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_LeanF_HeadBobbleVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_LnFwdHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_LeanF_HeadBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LeanF_HeadBobbleVar, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LeanF_HeadBobbleVar, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_LeanF_HeadBobbleVar, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_LeanF_HeadBobbleVar, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_LeanF_HeadBobbleVar) short sq_idx_MYR_B_M_PointDismiss; // FUNCTION: SHH 0x109268b0 // FUNCTION: SHH 0x10926900 // FUNCTION: SHH 0x10926990 // FUNCTION: SHH 0x10926a10 // FUNCTION: SHH 0x10926a30 // FUNCTION: SHH 0x10926a70 // FUNCTION: SHH 0x10926aa0 // FUNCTION: SHH360 0x82caeb80 // FUNCTION: SHH360 0x82caf5e8 // FUNCTION: SHH360 0x82cade78 // FUNCTION: SHH360 0x82cad238 // FUNCTION: SHH360 0x82cad240 // FUNCTION: SHH360 0x82cad290 // FUNCTION: SHH360 0x82cad2b0 // FUNCTION: SHH360 0x82caebe8
SCRIPT_SEQUENCE(seq_MYR_B_M_PointDismiss, char_script_Mayor, "MYR_B_M_PointDismiss", sq_idx_MYR_B_M_PointDismiss) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_PointDismiss) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_PointDismiss"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_PointDismiss) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_PointDismiss, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_PointDismiss, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_PointDismiss, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_PointDismiss, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_PointDismiss) short sq_idx_MYR_B_M_ShrugVar; // FUNCTION: SHH 0x10926ad0 // FUNCTION: SHH 0x10926b20 // FUNCTION: SHH 0x10926bb0 // FUNCTION: SHH 0x10926c30 // FUNCTION: SHH 0x10926c50 // FUNCTION: SHH 0x10926c90 // FUNCTION: SHH 0x10926cc0 // FUNCTION: SHH360 0x82caec38 // FUNCTION: SHH360 0x82caf658 // FUNCTION: SHH360 0x82cadf00 // FUNCTION: SHH360 0x82cad2b8 // FUNCTION: SHH360 0x82cad2c0 // FUNCTION: SHH360 0x82cad310 // FUNCTION: SHH360 0x82cad330 // FUNCTION: SHH360 0x82caeca0
SCRIPT_SEQUENCE(seq_MYR_B_M_ShrugVar, char_script_Mayor, "MYR_B_M_ShrugVar", sq_idx_MYR_B_M_ShrugVar) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_ShrugVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_Shrg2"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_ShrugVar) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_ShrugVar, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_ShrugVar, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_ShrugVar, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_ShrugVar, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_ShrugVar) short sq_idx_MYR_B_M_Shrug; // FUNCTION: SHH 0x10926cf0 // FUNCTION: SHH 0x10926d40 // FUNCTION: SHH 0x10926dd0 // FUNCTION: SHH 0x10926e50 // FUNCTION: SHH 0x10926e70 // FUNCTION: SHH 0x10926eb0 // FUNCTION: SHH 0x10926ee0 // FUNCTION: SHH360 0x82caecf0 // FUNCTION: SHH360 0x82caf6c8 // FUNCTION: SHH360 0x82cadf88 // FUNCTION: SHH360 0x82cad338 // FUNCTION: SHH360 0x82cad340 // FUNCTION: SHH360 0x82cad390 // FUNCTION: SHH360 0x82cad3b0 // FUNCTION: SHH360 0x82caed58
SCRIPT_SEQUENCE(seq_MYR_B_M_Shrug, char_script_Mayor, "MYR_B_M_Shrug", sq_idx_MYR_B_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_Shrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_Shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_Shrug, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_Shrug, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_Shrug, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_Shrug, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_Shrug) short sq_idx_MYR_B_M_ShrugWaveDismiss; // FUNCTION: SHH 0x10926f10 // FUNCTION: SHH 0x10926f60 // FUNCTION: SHH 0x10926ff0 // FUNCTION: SHH 0x10927070 // FUNCTION: SHH 0x10927090 // FUNCTION: SHH 0x109270d0 // FUNCTION: SHH 0x10927100 // FUNCTION: SHH360 0x82caeda8 // FUNCTION: SHH360 0x82caf738 // FUNCTION: SHH360 0x82cae010 // FUNCTION: SHH360 0x82cad3b8 // FUNCTION: SHH360 0x82cad3c0 // FUNCTION: SHH360 0x82cad410 // FUNCTION: SHH360 0x82cad430 // FUNCTION: SHH360 0x82caee10
SCRIPT_SEQUENCE(seq_MYR_B_M_ShrugWaveDismiss, char_script_Mayor, "MYR_B_M_ShrugWaveDismiss", sq_idx_MYR_B_M_ShrugWaveDismiss) SCRIPT_SEQUENCE_INIT(seq_MYR_B_M_ShrugWaveDismiss) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM05")); m_animName = "MYR_Reg_Medm_ShrgWaveDismiss"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_MYR_B_M_ShrugWaveDismiss) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_ShrugWaveDismiss, char_script_Mayor, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_ShrugWaveDismiss, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M05_WineBottle"), true, 0, false);) SCRIPT_SEQUENCE_EVENT(seq_MYR_B_M_ShrugWaveDismiss, char_script_Mayor, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Mayor_Drunk_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_MYR_B_M_ShrugWaveDismiss, char_script_Mayor) SCRIPT_SEQUENCE_INSTANCE(seq_MYR_B_M_ShrugWaveDismiss) // FUNCTION: SHH 0x10927130 // FUNCTION: SHH 0x10927180 // FUNCTION: SHH 0x10927210 // FUNCTION: SHH 0x10927290 // FUNCTION: SHH 0x109272b0 // FUNCTION: SHH 0x109272f0 // FUNCTION: SHH 0x10927320 // FUNCTION: SHH360 0x82caee60 // FUNCTION: SHH360 0x82caf7a8 // FUNCTION: SHH360 0x82cae098 // FUNCTION: SHH360 0x82cad438 // FUNCTION: SHH360 0x82cad440 // FUNCTION: SHH360 0x82cad490 // FUNCTION: SHH360 0x82cad4b0 // FUNCTION: SHH360 0x82caeec8

// FUNCTION: SHH360 0x831aae68 static ??__Eseq_Mayor_Drunk_Idle1_inst@seq_Mayor_Drunk_Idle1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aaee0 static ??__Eseq_Mayor_Drunk_Idle2_inst@seq_Mayor_Drunk_Idle2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aaf58 static ??__Eseq_Mayor_Drunk_Idle3_inst@seq_Mayor_Drunk_Idle3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aafd0 static ??__Eseq_Mayor_Drunk_Idle4_inst@seq_Mayor_Drunk_Idle4_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab048 static ??__Eseq_Mayor_Turn_180_inst@seq_Mayor_Turn_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab0c0 static ??__Eseq_Mayor_Drunk_Dialogue_Idle_inst@seq_Mayor_Drunk_Dialogue_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab138 static ??__Eseq_MYR_C_M_LookR_inst@seq_MYR_C_M_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab1b0 static ??__Eseq_MYR_C_S_HeadBobble_inst@seq_MYR_C_S_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab228 static ??__Eseq_MYR_B_L_LeftHandSwingUp_inst@seq_MYR_B_L_LeftHandSwingUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab2a0 static ??__Eseq_MYR_B_L_Shrug_inst@seq_MYR_B_L_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab318 static ??__Eseq_MYR_B_M_HeadNod_inst@seq_MYR_B_M_HeadNod_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab390 static ??__Eseq_MYR_B_M_LeanF_HeadBobble_inst@seq_MYR_B_M_LeanF_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab408 static ??__Eseq_MYR_B_M_LookL_inst@seq_MYR_B_M_LookL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab480 static ??__Eseq_MYR_B_M_LookR_inst@seq_MYR_B_M_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab4f8 static ??__Eseq_MYR_B_M_LookR_HeadBobble_inst@seq_MYR_B_M_LookR_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab570 static ??__Eseq_MYR_B_M_LeanF_HeadBobbleVar_inst@seq_MYR_B_M_LeanF_HeadBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab5e8 static ??__Eseq_MYR_B_M_PointDismiss_inst@seq_MYR_B_M_PointDismiss_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab660 static ??__Eseq_MYR_B_M_ShrugVar_inst@seq_MYR_B_M_ShrugVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab6d8 static ??__Eseq_MYR_B_M_Shrug_inst@seq_MYR_B_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab750 static ??__Eseq_MYR_B_M_ShrugWaveDismiss_inst@seq_MYR_B_M_ShrugWaveDismiss_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9eb0 static ??__Fseq_Mayor_Drunk_Idle1_inst@seq_Mayor_Drunk_Idle1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9f08 static ??__Fseq_Mayor_Drunk_Idle2_inst@seq_Mayor_Drunk_Idle2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9f60 static ??__Fseq_Mayor_Drunk_Idle3_inst@seq_Mayor_Drunk_Idle3_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9fb8 static ??__Fseq_Mayor_Drunk_Idle4_inst@seq_Mayor_Drunk_Idle4_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea010 static ??__Fseq_Mayor_Turn_180_inst@seq_Mayor_Turn_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea068 static ??__Fseq_Mayor_Drunk_Dialogue_Idle_inst@seq_Mayor_Drunk_Dialogue_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea0c0 static ??__Fseq_MYR_C_M_LookR_inst@seq_MYR_C_M_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea118 static ??__Fseq_MYR_C_S_HeadBobble_inst@seq_MYR_C_S_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea170 static ??__Fseq_MYR_B_L_LeftHandSwingUp_inst@seq_MYR_B_L_LeftHandSwingUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea1c8 static ??__Fseq_MYR_B_L_Shrug_inst@seq_MYR_B_L_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea220 static ??__Fseq_MYR_B_M_HeadNod_inst@seq_MYR_B_M_HeadNod_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea278 static ??__Fseq_MYR_B_M_LeanF_HeadBobble_inst@seq_MYR_B_M_LeanF_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea2d0 static ??__Fseq_MYR_B_M_LookL_inst@seq_MYR_B_M_LookL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea328 static ??__Fseq_MYR_B_M_LookR_inst@seq_MYR_B_M_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea380 static ??__Fseq_MYR_B_M_LookR_HeadBobble_inst@seq_MYR_B_M_LookR_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea3d8 static ??__Fseq_MYR_B_M_LeanF_HeadBobbleVar_inst@seq_MYR_B_M_LeanF_HeadBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea430 static ??__Fseq_MYR_B_M_PointDismiss_inst@seq_MYR_B_M_PointDismiss_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea488 static ??__Fseq_MYR_B_M_ShrugVar_inst@seq_MYR_B_M_ShrugVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea4e0 static ??__Fseq_MYR_B_M_Shrug_inst@seq_MYR_B_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea538 static ??__Fseq_MYR_B_M_ShrugWaveDismiss_inst@seq_MYR_B_M_ShrugWaveDismiss_namespace@@YAXXZ
