// SHV_Human_SeqAttack.cpp
#include "SHV_HumanCharacter.h"











short sq_idx_Melee_AimBlend;
SCRIPT_SEQUENCE(seq_Melee_AimBlend, char_script_Human, "Melee_AimBlend", sq_idx_Melee_AimBlend) // FUNCTION: SHH 0x10afd260 // FUNCTION: SHH360 0x82df09f0

SCRIPT_SEQUENCE_INIT(seq_Melee_AimBlend) // FUNCTION: SHH 0x10afd2b0 // FUNCTION: SHH360 0x82df0568
	m_defaultCategory.Set(_sqcat_stalk);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_Pipe_Stalk_Idle_AimPoses";
	m_style = 2;
	m_speed = 0.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Melee_AimBlend) // FUNCTION: SHH 0x10afd300 // FUNCTION: SHH360 0x82df05a8
	SCRIPT_SEQUENCE_EVENT(seq_Melee_AimBlend, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10afd3c0 // FUNCTION: SHH360 0x82df03c8
	SCRIPT_SEQUENCE_EVENT(seq_Melee_AimBlend, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bTrackingTarget = false;) // FUNCTION: SHH 0x10afd3e0 // FUNCTION: SHH360 0x82df03d0
	SCRIPT_SEQUENCE_EVENT(seq_Melee_AimBlend, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bTrackingTarget = false; c.Melee_ResetAimBlendData();) // FUNCTION: SHH 0x10afd400 // FUNCTION: SHH360 0x82df03e0


	SCRIPT_SEQUENCE_EVENT(seq_Melee_AimBlend, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10afd430 // FUNCTION: SHH360 0x82df03f0
SCRIPT_SEQUENCE_TICK(seq_Melee_AimBlend, char_script_Human) // FUNCTION: SHH 0x10afd450 // FUNCTION: SHH360 0x82df03f8
	if (!c.IsSqCat(_sqcat_dodge, -1))
	{
		c.Melee_UpdateAimBlend();
	}
	else
	{
		c.bTrackingTarget = false;
		c.Melee_ResetAimBlendData();
		c.Melee_UpdateAimBlend();
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Melee_AimBlend) // FUNCTION: SHH360 0x82df0830









short sq_idx_Pistol_AimBlend;
SCRIPT_SEQUENCE(seq_Pistol_AimBlend, char_script_Human, "Pistol_AimBlend", sq_idx_Pistol_AimBlend) // FUNCTION: SHH 0x10afd4b0 // FUNCTION: SHH360 0x82df0880

SCRIPT_SEQUENCE_INIT(seq_Pistol_AimBlend) // FUNCTION: SHH 0x10afd500 // FUNCTION: SHH360 0x82df0680
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_Pistol_Aim_PoseBlend";
	m_style = 2;
	m_speed = 0.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_AimBlend) // FUNCTION: SHH 0x10afd540 // FUNCTION: SHH360 0x82df06b0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_AimBlend, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10afd5e0 // FUNCTION: SHH360 0x82df0458
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_AimBlend, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.rAimDirection = sinf(c.Camera_LookDirection().y);) // FUNCTION: SHH 0x10afd600 // FUNCTION: SHH360 0x82df0460


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_AimBlend, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10afd640 // FUNCTION: SHH360 0x82df04a0
SCRIPT_SEQUENCE_TICK(seq_Pistol_AimBlend, char_script_Human) // FUNCTION: SHH 0x10afd660 // FUNCTION: SHH360 0x82df04a8
	c.Ranged_UpdateAimBlend();

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_AimBlend) // FUNCTION: SHH360 0x82df08e8



short sq_idx_Shotgun_AimBlend;
SCRIPT_SEQUENCE(seq_Shotgun_AimBlend, char_script_Human, "Shotgun_AimBlend", sq_idx_Shotgun_AimBlend) // FUNCTION: SHH 0x10afd690 // FUNCTION: SHH360 0x82df0938

SCRIPT_SEQUENCE_INIT(seq_Shotgun_AimBlend) // FUNCTION: SHH 0x10afd6e0 // FUNCTION: SHH360 0x82df0a58
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_animName = "ALX_Shotgun_Aim_PoseBlend";
	m_style = 2;
	m_speed = 0.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_AimBlend) // FUNCTION: SHH 0x10afd7c0 // FUNCTION: SHH360 0x82df0770
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_AimBlend, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10afd860 // FUNCTION: SHH360 0x82df04e0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_AimBlend, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.rAimDirection = sinf(c.Camera_LookDirection().y);) // FUNCTION: SHH 0x10afd880 // FUNCTION: SHH360 0x82df04e8


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_AimBlend, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10afd8c0 // FUNCTION: SHH360 0x82df0528
SCRIPT_SEQUENCE_TICK(seq_Shotgun_AimBlend, char_script_Human) // FUNCTION: SHH 0x10afd8e0 // FUNCTION: SHH360 0x82df0530
	c.Ranged_UpdateAimBlend();

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_AimBlend) // FUNCTION: SHH360 0x82df09a0

// FUNCTION: SHH360 0x831cda88 static ??__Eseq_Melee_AimBlend_inst@seq_Melee_AimBlend_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cdb00 static ??__Eseq_Pistol_AimBlend_inst@seq_Pistol_AimBlend_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cdb78 static ??__Eseq_Shotgun_AimBlend_inst@seq_Shotgun_AimBlend_namespace@@YAXXZ
// FUNCTION: SHH360 0x833033e8 static ??__Fseq_Melee_AimBlend_inst@seq_Melee_AimBlend_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303440 static ??__Fseq_Pistol_AimBlend_inst@seq_Pistol_AimBlend_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303498 static ??__Fseq_Shotgun_AimBlend_inst@seq_Shotgun_AimBlend_namespace@@YAXXZ
