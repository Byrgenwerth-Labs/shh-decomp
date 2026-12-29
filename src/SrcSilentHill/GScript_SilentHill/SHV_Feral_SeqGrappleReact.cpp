// SHV_Feral_SeqGrappleReact.cpp
#include "SHV_FeralCharacter.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "ICameraAnim.h"




short sq_idx_Alex_Finisher_Feral_Knife_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, "Alex_Finisher_Feral_Knife_GR", sq_idx_Alex_Finisher_Feral_Knife_GR) // FUNCTION: SHH 0x109703e0 // FUNCTION: SHH360 0x82ce57b0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Knife_GR) // FUNCTION: SHH 0x10970430 // FUNCTION: SHH360 0x82ce4cc8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GR_ALX_Knife_FRL_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Knife_GR) // FUNCTION: SHH 0x10970490 // FUNCTION: SHH360 0x82ce4d18
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10970740 // FUNCTION: SHH360 0x82ce44a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);

		c.SnapFriction();) // FUNCTION: SHH 0x10970760 // FUNCTION: SHH360 0x82ce44a8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);
		c.Grapple_Release();


		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x109707a0 // FUNCTION: SHH360 0x82ce4500
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(0, 101, -1), ) // FUNCTION: SHH 0x109707e0 // FUNCTION: SHH360 0x82ce4548
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(102, 102, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Decap"), TIDStringLiteral("neck1"));) // FUNCTION: SHH 0x10970800 // FUNCTION: SHH360 0x82ce4550

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(103, 109, -1), ) // FUNCTION: SHH 0x109708f0 // FUNCTION: SHH360 0x82ce45e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(110, 110, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadBlood"), TIDStringLiteral("head"));) // FUNCTION: SHH 0x10970910 // FUNCTION: SHH360 0x82ce45e8

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(111, 161, -1), ) // FUNCTION: SHH 0x10970a00 // FUNCTION: SHH360 0x82ce4678
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(162, 162, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("FlyingHead"), TIDStringLiteral("head"));) // FUNCTION: SHH 0x10970a20 // FUNCTION: SHH360 0x82ce4680

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral, TFrameRangeCondition condition(163, -1, -1), ) // FUNCTION: SHH 0x10970b10 // FUNCTION: SHH360 0x82ce4710
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Knife_GR, char_script_Feral) // FUNCTION: SHH 0x10970b30 // FUNCTION: SHH360 0x82ce4718

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Knife_GR) // FUNCTION: SHH360 0x82ce5538




short sq_idx_Alex_Finisher_Feral_Pipe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, "Alex_Finisher_Feral_Pipe_GR", sq_idx_Alex_Finisher_Feral_Pipe_GR) // FUNCTION: SHH 0x10970b60 // FUNCTION: SHH360 0x82ce5588

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Pipe_GR) // FUNCTION: SHH 0x10970bb0 // FUNCTION: SHH360 0x82ce4f98
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GR_ALX_Pipe_FRL_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Pipe_GR) // FUNCTION: SHH 0x10970c10 // FUNCTION: SHH360 0x82ce4fe8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10970e20 // FUNCTION: SHH360 0x82ce4720
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);

		c.SnapFriction();) // FUNCTION: SHH 0x10970e40 // FUNCTION: SHH360 0x82ce4728
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);
		c.Grapple_Release();


		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10970e80 // FUNCTION: SHH360 0x82ce4780
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10970ec0 // FUNCTION: SHH360 0x82ce47c8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TFrameRangeCondition condition(20, 20, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("PipeSmash"), TIDStringLiteral("jaw"));) // FUNCTION: SHH 0x10970ee0 // FUNCTION: SHH360 0x82ce47d0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TFrameRangeCondition condition(21, 82, -1), ) // FUNCTION: SHH 0x10970fd0 // FUNCTION: SHH360 0x82ce4860
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TFrameRangeCondition condition(83, 83, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("PipeFinish"), TIDStringLiteral("jaw"));) // FUNCTION: SHH 0x10970ff0 // FUNCTION: SHH360 0x82ce4868

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral, TFrameRangeCondition condition(84, -1, -1), ) // FUNCTION: SHH 0x109710e0 // FUNCTION: SHH360 0x82ce48f8
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Pipe_GR, char_script_Feral) // FUNCTION: SHH 0x10971100 // FUNCTION: SHH360 0x82ce4900

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Pipe_GR) // FUNCTION: SHH360 0x82ce55f0











































short sq_idx_Alex_Finisher_Feral_Axe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, "Alex_Finisher_Feral_Axe_GR", sq_idx_Alex_Finisher_Feral_Axe_GR) // FUNCTION: SHH 0x10971130 // FUNCTION: SHH360 0x82ce5640

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Axe_GR) // FUNCTION: SHH 0x10971180 // FUNCTION: SHH360 0x82ce51d0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GR_ALX_Axe_FRL_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Axe_GR) // FUNCTION: SHH 0x109711e0 // FUNCTION: SHH360 0x82ce53e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10971340 // FUNCTION: SHH360 0x82ce4908
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_ALX_Axe_FRL_Finisher_Cam); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.1f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10971360 // FUNCTION: SHH360 0x82ce5220





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);
		c.AnimCam_Stop();
		c.Grapple_Release();

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10971430 // FUNCTION: SHH360 0x82ce4910
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, TFrameRangeCondition condition(0, 62, -1), ) // FUNCTION: SHH 0x10971470 // FUNCTION: SHH360 0x82ce4960
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, TFrameRangeCondition condition(63, 63, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Decap"), TIDStringLiteral("neck1")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadBlood"), TIDStringLiteral("head"));) // FUNCTION: SHH 0x10971490 // FUNCTION: SHH360 0x82ce4968


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral, TFrameRangeCondition condition(64, -1, -1), ) // FUNCTION: SHH 0x10971630 // FUNCTION: SHH360 0x82ce4a70
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Axe_GR, char_script_Feral) // FUNCTION: SHH 0x10971650 // FUNCTION: SHH360 0x82ce4a78

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Axe_GR) // FUNCTION: SHH360 0x82ce56a8




short sq_idx_Saw_HeavyEnder_Feral_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral, "Saw_HeavyEnder_Feral_GR", sq_idx_Saw_HeavyEnder_Feral_GR) // FUNCTION: SHH 0x10971680 // FUNCTION: SHH360 0x82ce56f8

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Feral_GR) // FUNCTION: SHH 0x109716d0 // FUNCTION: SHH360 0x82ce52b0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_frl_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Feral_GR) // FUNCTION: SHH 0x10971720 // FUNCTION: SHH360 0x82ce52f0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10971800 // FUNCTION: SHH360 0x82ce4a80
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("neck1")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("neck1")); } c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10971820 // FUNCTION: SHH360 0x82ce4a88









	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("neck1")); c.Damage(999.0f, 0);) // FUNCTION: SHH 0x10971a00 // FUNCTION: SHH360 0x82ce4bc8



	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10971b00 // FUNCTION: SHH360 0x82ce4c70
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10971b30 // FUNCTION: SHH360 0x82ce4cb8
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Feral_GR, char_script_Feral) // FUNCTION: SHH 0x10971b50 // FUNCTION: SHH360 0x82ce4cc0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Feral_GR) // FUNCTION: SHH360 0x82ce5760

// FUNCTION: SHH360 0x831b2578 static ??__Eseq_Alex_Finisher_Feral_Knife_GR_inst@seq_Alex_Finisher_Feral_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b25f0 static ??__Eseq_Alex_Finisher_Feral_Pipe_GR_inst@seq_Alex_Finisher_Feral_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2668 static ??__Eseq_Alex_Finisher_Feral_Axe_GR_inst@seq_Alex_Finisher_Feral_Axe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b26e0 static ??__Eseq_Saw_HeavyEnder_Feral_GR_inst@seq_Saw_HeavyEnder_Feral_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef548 static ??__Fseq_Alex_Finisher_Feral_Knife_GR_inst@seq_Alex_Finisher_Feral_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef5a0 static ??__Fseq_Alex_Finisher_Feral_Pipe_GR_inst@seq_Alex_Finisher_Feral_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef5f8 static ??__Fseq_Alex_Finisher_Feral_Axe_GR_inst@seq_Alex_Finisher_Feral_Axe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef650 static ??__Fseq_Saw_HeavyEnder_Feral_GR_inst@seq_Saw_HeavyEnder_Feral_GR_namespace@@YAXXZ
