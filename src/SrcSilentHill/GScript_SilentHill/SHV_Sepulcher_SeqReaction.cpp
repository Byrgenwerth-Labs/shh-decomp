// SHV_Sepulcher_SeqReaction.cpp
#include "SHV_SepulcherCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"







short sq_idx_Sepul_Susp_R1_Front;
SCRIPT_SEQUENCE(seq_Sepul_Susp_R1_Front, char_script_Sepulcher, "Sepul_Susp_R1_Front", sq_idx_Sepul_Susp_R1_Front) // FUNCTION: SHH 0x10a77130 // FUNCTION: SHH360 0x82da2e58
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_R1_Front) // FUNCTION: SHH 0x10a77180 // FUNCTION: SHH360 0x82da15c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "r1_susp_front";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_R1_Front) // FUNCTION: SHH 0x10a771b0 // FUNCTION: SHH360 0x82da15e8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Front, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a77250 // FUNCTION: SHH360 0x82da0f38
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Front, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a77270 // FUNCTION: SHH360 0x82da0f40


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Front, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a772a0 // FUNCTION: SHH360 0x82da0f50
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_R1_Front, char_script_Sepulcher) // FUNCTION: SHH 0x10a772c0 // FUNCTION: SHH360 0x82da0f58

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_R1_Front) // FUNCTION: SHH360 0x82da24b0



short sq_idx_Sepul_Susp_R1_Right;
SCRIPT_SEQUENCE(seq_Sepul_Susp_R1_Right, char_script_Sepulcher, "Sepul_Susp_R1_Right", sq_idx_Sepul_Susp_R1_Right) // FUNCTION: SHH 0x10a772f0 // FUNCTION: SHH360 0x82da2500
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_R1_Right) // FUNCTION: SHH 0x10a77340 // FUNCTION: SHH360 0x82da16a8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "r1_susp_frontr";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_R1_Right) // FUNCTION: SHH 0x10a77370 // FUNCTION: SHH360 0x82da16d0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Right, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a77410 // FUNCTION: SHH360 0x82da0f60
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Right, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a77430 // FUNCTION: SHH360 0x82da0f68


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Right, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a77460 // FUNCTION: SHH360 0x82da0f78
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_R1_Right, char_script_Sepulcher) // FUNCTION: SHH 0x10a77480 // FUNCTION: SHH360 0x82da0f80

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_R1_Right) // FUNCTION: SHH360 0x82da2568



short sq_idx_Sepul_Susp_R1_Left;
SCRIPT_SEQUENCE(seq_Sepul_Susp_R1_Left, char_script_Sepulcher, "Sepul_Susp_R1_Left", sq_idx_Sepul_Susp_R1_Left) // FUNCTION: SHH 0x10a774b0 // FUNCTION: SHH360 0x82da25b8
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_R1_Left) // FUNCTION: SHH 0x10a77500 // FUNCTION: SHH360 0x82da1790
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "r1_susp_frontl";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_R1_Left) // FUNCTION: SHH 0x10a77530 // FUNCTION: SHH360 0x82da17b8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Left, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a775d0 // FUNCTION: SHH360 0x82da0f88
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Left, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a775f0 // FUNCTION: SHH360 0x82da0f90


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_R1_Left, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a77620 // FUNCTION: SHH360 0x82da0fa0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_R1_Left, char_script_Sepulcher) // FUNCTION: SHH 0x10a77640 // FUNCTION: SHH360 0x82da0fa8

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_R1_Left) // FUNCTION: SHH360 0x82da2620










short sq_idx_Sepul_Upr_R2_Slam_LArm;
SCRIPT_SEQUENCE(seq_Sepul_Upr_R2_Slam_LArm, char_script_Sepulcher, "Sepul_Upr_R2_Slam_LArm", sq_idx_Sepul_Upr_R2_Slam_LArm) // FUNCTION: SHH 0x10a77670 // FUNCTION: SHH360 0x82da2670
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_R2_Slam_LArm) // FUNCTION: SHH 0x10a776c0 // FUNCTION: SHH360 0x82da1878
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "r2_upr_slam_larm";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_R2_Slam_LArm) // FUNCTION: SHH 0x10a77700 // FUNCTION: SHH360 0x82da18b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Slam_LArm, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a777a0 // FUNCTION: SHH360 0x82da0fb0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Slam_LArm, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Sepul_Upr_R3_Collapse, 20, 10, false);) // FUNCTION: SHH 0x10a777c0 // FUNCTION: SHH360 0x82da0fb8




	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Slam_LArm, char_script_Sepulcher, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10a777f0 // FUNCTION: SHH360 0x82da0fd8
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_R2_Slam_LArm, char_script_Sepulcher) // FUNCTION: SHH 0x10a77810 // FUNCTION: SHH360 0x82da0fe0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_R2_Slam_LArm) // FUNCTION: SHH360 0x82da26d8



short sq_idx_Sepul_Upr_R2_Slam_RArm;
SCRIPT_SEQUENCE(seq_Sepul_Upr_R2_Slam_RArm, char_script_Sepulcher, "Sepul_Upr_R2_Slam_RArm", sq_idx_Sepul_Upr_R2_Slam_RArm) // FUNCTION: SHH 0x10a77840 // FUNCTION: SHH360 0x82da2728
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_R2_Slam_RArm) // FUNCTION: SHH 0x10a77890 // FUNCTION: SHH360 0x82da1978
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "r2_upr_slam_rarm";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_R2_Slam_RArm) // FUNCTION: SHH 0x10a778d0 // FUNCTION: SHH360 0x82da19b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Slam_RArm, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a77970 // FUNCTION: SHH360 0x82da0fe8

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Slam_RArm, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Sepul_Upr_R3_Collapse, 20, 10, false);) // FUNCTION: SHH 0x10a77990 // FUNCTION: SHH360 0x82da0ff0




	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Slam_RArm, char_script_Sepulcher, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10a779c0 // FUNCTION: SHH360 0x82da1010
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_R2_Slam_RArm, char_script_Sepulcher) // FUNCTION: SHH 0x10a779e0 // FUNCTION: SHH360 0x82da1018

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_R2_Slam_RArm) // FUNCTION: SHH360 0x82da2790



short sq_idx_Sepul_Upr_R2_Smash_LArm;
SCRIPT_SEQUENCE(seq_Sepul_Upr_R2_Smash_LArm, char_script_Sepulcher, "Sepul_Upr_R2_Smash_LArm", sq_idx_Sepul_Upr_R2_Smash_LArm) // FUNCTION: SHH 0x10a77a10 // FUNCTION: SHH360 0x82da27e0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_R2_Smash_LArm) // FUNCTION: SHH 0x10a77a60 // FUNCTION: SHH360 0x82da1a78
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "r2_upr_smash_larm";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_R2_Smash_LArm) // FUNCTION: SHH 0x10a77aa0 // FUNCTION: SHH360 0x82da1ab0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Smash_LArm, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a77b40 // FUNCTION: SHH360 0x82da1020

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Smash_LArm, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Sepul_Upr_R3_Collapse, 20, 10, false);) // FUNCTION: SHH 0x10a77b60 // FUNCTION: SHH360 0x82da1028




	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Smash_LArm, char_script_Sepulcher, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10a77b90 // FUNCTION: SHH360 0x82da1048
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_R2_Smash_LArm, char_script_Sepulcher) // FUNCTION: SHH 0x10a77bb0 // FUNCTION: SHH360 0x82da1050

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_R2_Smash_LArm) // FUNCTION: SHH360 0x82da2848



short sq_idx_Sepul_Upr_R2_Smash_RArm;
SCRIPT_SEQUENCE(seq_Sepul_Upr_R2_Smash_RArm, char_script_Sepulcher, "Sepul_Upr_R2_Smash_RArm", sq_idx_Sepul_Upr_R2_Smash_RArm) // FUNCTION: SHH 0x10a77be0 // FUNCTION: SHH360 0x82da2898
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_R2_Smash_RArm) // FUNCTION: SHH 0x10a77c30 // FUNCTION: SHH360 0x82da1b78
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "r2_upr_smash_rarm";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_R2_Smash_RArm) // FUNCTION: SHH 0x10a77c70 // FUNCTION: SHH360 0x82da1bb0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Smash_RArm, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a77d10 // FUNCTION: SHH360 0x82da1058

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Smash_RArm, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Sepul_Upr_R3_Collapse, 20, 10, false);) // FUNCTION: SHH 0x10a77d30 // FUNCTION: SHH360 0x82da1060




	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R2_Smash_RArm, char_script_Sepulcher, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10a77d60 // FUNCTION: SHH360 0x82da1080
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_R2_Smash_RArm, char_script_Sepulcher) // FUNCTION: SHH 0x10a77d80 // FUNCTION: SHH360 0x82da1088

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_R2_Smash_RArm) // FUNCTION: SHH360 0x82da2900





short sq_idx_Sepul_Upr_R3_Collapse;
SCRIPT_SEQUENCE(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, "Sepul_Upr_R3_Collapse", sq_idx_Sepul_Upr_R3_Collapse) // FUNCTION: SHH 0x10a77db0 // FUNCTION: SHH360 0x82da2950
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_R3_Collapse) // FUNCTION: SHH 0x10a77e00 // FUNCTION: SHH360 0x82da1c78
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "r3_upr_collapse";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_R3_Collapse) // FUNCTION: SHH 0x10a77e40 // FUNCTION: SHH360 0x82da1cb0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a77fa0 // FUNCTION: SHH360 0x82da1090
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bHitWhileArmStuck = false; c.nHitsWhileStunned = 0; c.tCollapseTimer = 4.0f;) // FUNCTION: SHH 0x10a77fc0 // FUNCTION: SHH360 0x82da1098




	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bIsFinishable) { c.Blend(sq_idx_Sepul_Upr_Finishable, 0, 10, false); } else { c.Blend(sq_idx_Sepul_Upr_Collapse_Loop, 0, 10, false); }) // FUNCTION: SHH 0x10a78010 // FUNCTION: SHH360 0x82da10d8






	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, TFrameRangeCondition condition(0, 51, -1), ) // FUNCTION: SHH 0x10a78070 // FUNCTION: SHH360 0x82da1110
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, TFrameRangeCondition condition(52, 52, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Collapsed"), TIDStringLiteral("bind_head")); c.SetTargetingBone("bind_head", -1); c.AddBoundToWorld(c.headBound);) // FUNCTION: SHH 0x10a78090 // FUNCTION: SHH360 0x82da1118



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher, TFrameRangeCondition condition(53, -1, -1), ) // FUNCTION: SHH 0x10a781a0 // FUNCTION: SHH360 0x82da11c8
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_R3_Collapse, char_script_Sepulcher) // FUNCTION: SHH 0x10a781c0 // FUNCTION: SHH360 0x82da11d0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_R3_Collapse) // FUNCTION: SHH360 0x82da29b8



short sq_idx_Sepul_Upr_Collapse_Loop;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Collapse_Loop, char_script_Sepulcher, "Sepul_Upr_Collapse_Loop", sq_idx_Sepul_Upr_Collapse_Loop) // FUNCTION: SHH 0x10a781f0 // FUNCTION: SHH360 0x82da2a08
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Collapse_Loop) // FUNCTION: SHH 0x10a78240 // FUNCTION: SHH360 0x82da1e08
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "r3_upr_collapse_loop";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Collapse_Loop) // FUNCTION: SHH 0x10a78290 // FUNCTION: SHH360 0x82da1e50
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Loop, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a78350 // FUNCTION: SHH360 0x82da11d8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Loop, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxSepulStunLoop, 1.0f);) // FUNCTION: SHH 0x10a78370 // FUNCTION: SHH360 0x82da11e0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Loop, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxSepulStunLoop); c.SoundPlay(c.sfxSepulStunTail, 1.0f);) // FUNCTION: SHH 0x10a783a0 // FUNCTION: SHH360 0x82da11f8



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Loop, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a783e0 // FUNCTION: SHH360 0x82da1240
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Collapse_Loop, char_script_Sepulcher) // FUNCTION: SHH 0x10a78400 // FUNCTION: SHH360 0x82da1248
	c.tCollapseTimer--; if ((c.tCollapseTimer < 0)) { c.Blend(sq_idx_Sepul_Upr_Collapse_Recover, 0, 10, false); }



SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Collapse_Loop) // FUNCTION: SHH360 0x82da2a70



short sq_idx_Sepul_Upr_Finishable;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Finishable, char_script_Sepulcher, "Sepul_Upr_Finishable", sq_idx_Sepul_Upr_Finishable) // FUNCTION: SHH 0x10a78470 // FUNCTION: SHH360 0x82da2ac0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Finishable) // FUNCTION: SHH 0x10a784c0 // FUNCTION: SHH360 0x82da1f28
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_locked);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "r3_upr_collapse_loop";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Finishable) // FUNCTION: SHH 0x10a78500 // FUNCTION: SHH360 0x82da1f60
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Finishable, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a785c0 // FUNCTION: SHH360 0x82da12c8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Finishable, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxSepulStunLoop, 1.0f);) // FUNCTION: SHH 0x10a785e0 // FUNCTION: SHH360 0x82da12d0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Finishable, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxSepulStunLoop); c.SoundPlay(c.sfxSepulStunTail, 1.0f); c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10a78610 // FUNCTION: SHH360 0x82da12e8




	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Finishable, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a78660 // FUNCTION: SHH360 0x82da1338
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Finishable, char_script_Sepulcher) // FUNCTION: SHH 0x10a78680 // FUNCTION: SHH360 0x82da1340
	if (c.Target_DistanceWithin(220.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}
	c.tCollapseTimer--;
	if ((c.tCollapseTimer < -4.0f))
	{
		c.Blend(sq_idx_Sepul_Upr_Collapse_Recover, 0, 10, false);
		c.Health_SetAmount(30.0f);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Finishable) // FUNCTION: SHH360 0x82da2b28



short sq_idx_Sepul_Upr_Temp_Death;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Temp_Death, char_script_Sepulcher, "Sepul_Upr_Temp_Death", sq_idx_Sepul_Upr_Temp_Death) // FUNCTION: SHH 0x10a78740 // FUNCTION: SHH360 0x82da2b78
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Temp_Death) // FUNCTION: SHH 0x10a78790 // FUNCTION: SHH360 0x82da2038
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "r3_upr_collapse_loop";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Temp_Death) // FUNCTION: SHH 0x10a787c0 // FUNCTION: SHH360 0x82da2060
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Temp_Death, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a78840 // FUNCTION: SHH360 0x82da1408
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Temp_Death, char_script_Sepulcher, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10a78860 // FUNCTION: SHH360 0x82da1410
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Temp_Death, char_script_Sepulcher) // FUNCTION: SHH 0x10a78880 // FUNCTION: SHH360 0x82da1418

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Temp_Death) // FUNCTION: SHH360 0x82da2be0



short sq_idx_Sepul_Upr_Collapse_R1;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Collapse_R1, char_script_Sepulcher, "Sepul_Upr_Collapse_R1", sq_idx_Sepul_Upr_Collapse_R1) // FUNCTION: SHH 0x10a788b0 // FUNCTION: SHH360 0x82da2c30
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Collapse_R1) // FUNCTION: SHH 0x10a78900 // FUNCTION: SHH360 0x82da20f0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "R3_Upr_Collapse_Reaction";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Collapse_R1) // FUNCTION: SHH 0x10a78950 // FUNCTION: SHH360 0x82da2138
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a78a10 // FUNCTION: SHH360 0x82da1420
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nHitsWhileStunned = c.nHitsWhileStunned + 1;) // FUNCTION: SHH 0x10a78a30 // FUNCTION: SHH360 0x82da1428

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bIsFinishable) { c.Blend(sq_idx_Sepul_Upr_Finishable, 0, 10, false); } else if (c.nHitsWhileStunned >= 4 || (c.nHitsWhileStunned >= 2 && c.GetLastReactionPowerLevel() > 2)) { c.Blend(sq_idx_Sepul_Upr_Collapse_Recover, 0, 10, false); } else { c.Blend(sq_idx_Sepul_Upr_Collapse_Loop, 0, 10, false); }) // FUNCTION: SHH 0x10a78a60 // FUNCTION: SHH360 0x82da1438










	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a78af0 // FUNCTION: SHH360 0x82da14c8
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Collapse_R1, char_script_Sepulcher) // FUNCTION: SHH 0x10a78b10 // FUNCTION: SHH360 0x82da14d0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Collapse_R1) // FUNCTION: SHH360 0x82da2c98



short sq_idx_Sepul_Upr_Collapse_R1_Gun;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Collapse_R1_Gun, char_script_Sepulcher, "Sepul_Upr_Collapse_R1_Gun", sq_idx_Sepul_Upr_Collapse_R1_Gun) // FUNCTION: SHH 0x10a78b40 // FUNCTION: SHH360 0x82da2ce8
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Collapse_R1_Gun) // FUNCTION: SHH 0x10a78b90 // FUNCTION: SHH360 0x82da2210
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "R3_Upr_Collapse_Reaction";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Collapse_R1_Gun) // FUNCTION: SHH 0x10a78be0 // FUNCTION: SHH360 0x82da2258
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1_Gun, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a78ca0 // FUNCTION: SHH360 0x82da14d8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1_Gun, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nHitsWhileStunned = c.nHitsWhileStunned + 1; if (c.nHitsWhileStunned >= 2) { c.CurSequence_SetCategory(_sqcat_stunned, false, -1); }) // FUNCTION: SHH 0x10a78cc0 // FUNCTION: SHH360 0x82da14e0



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1_Gun, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bIsFinishable) { c.Blend(sq_idx_Sepul_Upr_Finishable, 0, 10, false); } else { if (c.nHitsWhileStunned >= 2) { c.Blend(sq_idx_Sepul_Upr_Collapse_Recover, 0, 10, false); } else { c.Blend(sq_idx_Sepul_Upr_Collapse_Loop, 0, 10, false); } }) // FUNCTION: SHH 0x10a78d10 // FUNCTION: SHH360 0x82da1510










	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_R1_Gun, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a78d90 // FUNCTION: SHH360 0x82da1560
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Collapse_R1_Gun, char_script_Sepulcher) // FUNCTION: SHH 0x10a78db0 // FUNCTION: SHH360 0x82da1568

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Collapse_R1_Gun) // FUNCTION: SHH360 0x82da2d50



short sq_idx_Sepul_Upr_Collapse_Recover;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, "Sepul_Upr_Collapse_Recover", sq_idx_Sepul_Upr_Collapse_Recover) // FUNCTION: SHH 0x10a78de0 // FUNCTION: SHH360 0x82da2da0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Collapse_Recover) // FUNCTION: SHH 0x10a78e30 // FUNCTION: SHH360 0x82da2330
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "r3_upr_collapse_recover";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Collapse_Recover) // FUNCTION: SHH 0x10a78e60 // FUNCTION: SHH360 0x82da2358
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a78fc0 // FUNCTION: SHH360 0x82da1570
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a78fe0 // FUNCTION: SHH360 0x82da1578


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a79000 // FUNCTION: SHH360 0x82da1588


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10a79030 // FUNCTION: SHH360 0x82da1598
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, TFrameRangeCondition condition(46, 46, 0), c.RemoveBoundFromWorld(c.headBound);) // FUNCTION: SHH 0x10a79050 // FUNCTION: SHH360 0x82da15a0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher, TFrameRangeCondition condition(47, -1, -1), ) // FUNCTION: SHH 0x10a79080 // FUNCTION: SHH360 0x82da15b0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Collapse_Recover, char_script_Sepulcher) // FUNCTION: SHH 0x10a790a0 // FUNCTION: SHH360 0x82da15b8

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Collapse_Recover) // FUNCTION: SHH360 0x82da2e08

// FUNCTION: SHH360 0x831c9690 static ??__Eseq_Sepul_Susp_R1_Front_inst@seq_Sepul_Susp_R1_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9708 static ??__Eseq_Sepul_Susp_R1_Right_inst@seq_Sepul_Susp_R1_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9780 static ??__Eseq_Sepul_Susp_R1_Left_inst@seq_Sepul_Susp_R1_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c97f8 static ??__Eseq_Sepul_Upr_R2_Slam_LArm_inst@seq_Sepul_Upr_R2_Slam_LArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9870 static ??__Eseq_Sepul_Upr_R2_Slam_RArm_inst@seq_Sepul_Upr_R2_Slam_RArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c98e8 static ??__Eseq_Sepul_Upr_R2_Smash_LArm_inst@seq_Sepul_Upr_R2_Smash_LArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9960 static ??__Eseq_Sepul_Upr_R2_Smash_RArm_inst@seq_Sepul_Upr_R2_Smash_RArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c99d8 static ??__Eseq_Sepul_Upr_R3_Collapse_inst@seq_Sepul_Upr_R3_Collapse_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9a50 static ??__Eseq_Sepul_Upr_Collapse_Loop_inst@seq_Sepul_Upr_Collapse_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9ac8 static ??__Eseq_Sepul_Upr_Finishable_inst@seq_Sepul_Upr_Finishable_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9b40 static ??__Eseq_Sepul_Upr_Temp_Death_inst@seq_Sepul_Upr_Temp_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9bb8 static ??__Eseq_Sepul_Upr_Collapse_R1_inst@seq_Sepul_Upr_Collapse_R1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9c30 static ??__Eseq_Sepul_Upr_Collapse_R1_Gun_inst@seq_Sepul_Upr_Collapse_R1_Gun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9ca8 static ??__Eseq_Sepul_Upr_Collapse_Recover_inst@seq_Sepul_Upr_Collapse_Recover_namespace@@YAXXZ
// FUNCTION: SHH360 0x833002a8 static ??__Fseq_Sepul_Susp_R1_Front_inst@seq_Sepul_Susp_R1_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300300 static ??__Fseq_Sepul_Susp_R1_Right_inst@seq_Sepul_Susp_R1_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300358 static ??__Fseq_Sepul_Susp_R1_Left_inst@seq_Sepul_Susp_R1_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x833003b0 static ??__Fseq_Sepul_Upr_R2_Slam_LArm_inst@seq_Sepul_Upr_R2_Slam_LArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300408 static ??__Fseq_Sepul_Upr_R2_Slam_RArm_inst@seq_Sepul_Upr_R2_Slam_RArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300460 static ??__Fseq_Sepul_Upr_R2_Smash_LArm_inst@seq_Sepul_Upr_R2_Smash_LArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x833004b8 static ??__Fseq_Sepul_Upr_R2_Smash_RArm_inst@seq_Sepul_Upr_R2_Smash_RArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300510 static ??__Fseq_Sepul_Upr_R3_Collapse_inst@seq_Sepul_Upr_R3_Collapse_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300568 static ??__Fseq_Sepul_Upr_Collapse_Loop_inst@seq_Sepul_Upr_Collapse_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x833005c0 static ??__Fseq_Sepul_Upr_Finishable_inst@seq_Sepul_Upr_Finishable_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300618 static ??__Fseq_Sepul_Upr_Temp_Death_inst@seq_Sepul_Upr_Temp_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300670 static ??__Fseq_Sepul_Upr_Collapse_R1_inst@seq_Sepul_Upr_Collapse_R1_namespace@@YAXXZ
// FUNCTION: SHH360 0x833006c8 static ??__Fseq_Sepul_Upr_Collapse_R1_Gun_inst@seq_Sepul_Upr_Collapse_R1_Gun_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300720 static ??__Fseq_Sepul_Upr_Collapse_Recover_inst@seq_Sepul_Upr_Collapse_Recover_namespace@@YAXXZ
