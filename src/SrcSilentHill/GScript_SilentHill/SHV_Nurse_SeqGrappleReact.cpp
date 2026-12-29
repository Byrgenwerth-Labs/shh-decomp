// SHV_Nurse_SeqGrappleReact.cpp
#include "SHV_NurseCharacter.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"



short sq_idx_Alex_Finisher_Nurse_Knife_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, "Alex_Finisher_Nurse_Knife_GR", sq_idx_Alex_Finisher_Nurse_Knife_GR) // FUNCTION: SHH 0x10a2a8e0 // FUNCTION: SHH360 0x82d6c358

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Knife_GR) // FUNCTION: SHH 0x10a2a930 // FUNCTION: SHH360 0x82d6b820
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "gr_alx_knife_nrs_finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Knife_GR) // FUNCTION: SHH 0x10a2a990 // FUNCTION: SHH360 0x82d6b870
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ac60 // FUNCTION: SHH360 0x82d6aff8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); c.bDoNotSetDeathAnimation = true; c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f); c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a2ac80 // FUNCTION: SHH360 0x82d6b000





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10a2acf0 // FUNCTION: SHH360 0x82d6b078
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.GrowingBound_Enable(false, 0, 0.1f);

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10a2ad20 // FUNCTION: SHH360 0x82d6b0b8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x10a2ad60 // FUNCTION: SHH360 0x82d6b100
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(65, 65, 0), c.PlayDialogLine("DIE", 0, true, true, 0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckBlood"), TIDStringLiteral("bind_neck"));) // FUNCTION: SHH 0x10a2ad80 // FUNCTION: SHH360 0x82d6b108


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(66, 103, -1), ) // FUNCTION: SHH 0x10a2ae80 // FUNCTION: SHH360 0x82d6b1b8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(104, 104, 0), c.PlayDialogLine("DIE", 0, true, true, 0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckFinish"), TIDStringLiteral("bind_neck"));) // FUNCTION: SHH 0x10a2aea0 // FUNCTION: SHH360 0x82d6b1c0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(105, 156, -1), ) // FUNCTION: SHH 0x10a2afa0 // FUNCTION: SHH360 0x82d6b270

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(157, 157, 0), ) // FUNCTION: SHH 0x10a2afc0 // FUNCTION: SHH360 0x82d6b278
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse, TFrameRangeCondition condition(158, 238, -1), ) // FUNCTION: SHH 0x10a2afe0 // FUNCTION: SHH360 0x82d6b280
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Knife_GR, char_script_Nurse) // FUNCTION: SHH 0x10a2b000 // FUNCTION: SHH360 0x82d6b288

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Knife_GR) // FUNCTION: SHH360 0x82d6c0e0





short sq_idx_Alex_Finisher_Nurse_Pipe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, "Alex_Finisher_Nurse_Pipe_GR", sq_idx_Alex_Finisher_Nurse_Pipe_GR) // FUNCTION: SHH 0x10a2b030 // FUNCTION: SHH360 0x82d6c130

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Pipe_GR) // FUNCTION: SHH 0x10a2b080 // FUNCTION: SHH360 0x82d6bb08
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "gr_alx_pipe_nrs_finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Pipe_GR) // FUNCTION: SHH 0x10a2b0e0 // FUNCTION: SHH360 0x82d6bb58
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2b3b0 // FUNCTION: SHH360 0x82d6b290
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 1.0f); c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a2b3d0 // FUNCTION: SHH360 0x82d6b298





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10a2b430 // FUNCTION: SHH360 0x82d6b308
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a2b460 // FUNCTION: SHH360 0x82d6b348


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(0, 52, -1), ) // FUNCTION: SHH 0x10a2b4a0 // FUNCTION: SHH360 0x82d6b368
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(53, 53, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckBlood"), TIDStringLiteral("bind_head"));) // FUNCTION: SHH 0x10a2b4c0 // FUNCTION: SHH360 0x82d6b370

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(54, 59, -1), ) // FUNCTION: SHH 0x10a2b5b0 // FUNCTION: SHH360 0x82d6b400

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(60, 60, 0), ) // FUNCTION: SHH 0x10a2b5d0 // FUNCTION: SHH360 0x82d6b408
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(61, 165, -1), ) // FUNCTION: SHH 0x10a2b5f0 // FUNCTION: SHH360 0x82d6b410
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(166, 166, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckFinish"), TIDStringLiteral("bind_neck"));) // FUNCTION: SHH 0x10a2b610 // FUNCTION: SHH360 0x82d6b418

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse, TFrameRangeCondition condition(167, 238, -1), ) // FUNCTION: SHH 0x10a2b700 // FUNCTION: SHH360 0x82d6b4a8
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Pipe_GR, char_script_Nurse) // FUNCTION: SHH 0x10a2b720 // FUNCTION: SHH360 0x82d6b4b0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Pipe_GR) // FUNCTION: SHH360 0x82d6c198




short sq_idx_Alex_Finisher_Nurse_Axe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, "Alex_Finisher_Nurse_Axe_GR", sq_idx_Alex_Finisher_Nurse_Axe_GR) // FUNCTION: SHH 0x10a2b750 // FUNCTION: SHH360 0x82d6c1e8

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Axe_GR) // FUNCTION: SHH 0x10a2b7a0 // FUNCTION: SHH360 0x82d6bdf0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "gr_alx_axe_nrs_finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Axe_GR) // FUNCTION: SHH 0x10a2b800 // FUNCTION: SHH360 0x82d6be40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2b980 // FUNCTION: SHH360 0x82d6b4b8


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a2b9a0 // FUNCTION: SHH360 0x82d6b4c0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10a2b9e0 // FUNCTION: SHH360 0x82d6b4f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10a2ba10 // FUNCTION: SHH360 0x82d6b530
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TFrameRangeCondition condition(0, 72, -1), ) // FUNCTION: SHH 0x10a2ba30 // FUNCTION: SHH360 0x82d6b540
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TFrameRangeCondition condition(73, 73, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NurseDecapAxe"), TIDStringLiteral("bind_neck"));) // FUNCTION: SHH 0x10a2ba50 // FUNCTION: SHH360 0x82d6b548

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse, TFrameRangeCondition condition(74, -1, -1), ) // FUNCTION: SHH 0x10a2bb40 // FUNCTION: SHH360 0x82d6b5d8
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Axe_GR, char_script_Nurse) // FUNCTION: SHH 0x10a2bb60 // FUNCTION: SHH360 0x82d6b5e0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Axe_GR) // FUNCTION: SHH360 0x82d6c250



short sq_idx_Saw_HeavyEnder_Nurse_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse, "Saw_HeavyEnder_Nurse_GR", sq_idx_Saw_HeavyEnder_Nurse_GR) // FUNCTION: SHH 0x10a2bb90 // FUNCTION: SHH360 0x82d6c2a0

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Nurse_GR) // FUNCTION: SHH 0x10a2bbe0 // FUNCTION: SHH360 0x82d6bfb0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_nrs_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Nurse_GR) // FUNCTION: SHH 0x10a2bc30 // FUNCTION: SHH360 0x82d6bff0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2bd10 // FUNCTION: SHH360 0x82d6b5e8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine2")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine2")); } c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a2bd30 // FUNCTION: SHH360 0x82d6b5f0









	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine2")); c.Damage_Kill();) // FUNCTION: SHH 0x10a2bf10 // FUNCTION: SHH360 0x82d6b730



	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a2c010 // FUNCTION: SHH360 0x82d6b7c8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2c040 // FUNCTION: SHH360 0x82d6b810
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Nurse_GR, char_script_Nurse) // FUNCTION: SHH 0x10a2c060 // FUNCTION: SHH360 0x82d6b818

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Nurse_GR) // FUNCTION: SHH360 0x82d6c308

// FUNCTION: SHH360 0x831c3078 static ??__Eseq_Alex_Finisher_Nurse_Knife_GR_inst@seq_Alex_Finisher_Nurse_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c30f0 static ??__Eseq_Alex_Finisher_Nurse_Pipe_GR_inst@seq_Alex_Finisher_Nurse_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3168 static ??__Eseq_Alex_Finisher_Nurse_Axe_GR_inst@seq_Alex_Finisher_Nurse_Axe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c31e0 static ??__Eseq_Saw_HeavyEnder_Nurse_GR_inst@seq_Saw_HeavyEnder_Nurse_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb838 static ??__Fseq_Alex_Finisher_Nurse_Knife_GR_inst@seq_Alex_Finisher_Nurse_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb890 static ??__Fseq_Alex_Finisher_Nurse_Pipe_GR_inst@seq_Alex_Finisher_Nurse_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb8e8 static ??__Fseq_Alex_Finisher_Nurse_Axe_GR_inst@seq_Alex_Finisher_Nurse_Axe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb940 static ??__Fseq_Saw_HeavyEnder_Nurse_GR_inst@seq_Saw_HeavyEnder_Nurse_GR_namespace@@YAXXZ
