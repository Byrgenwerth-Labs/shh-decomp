// SHV_Alex_SeqDialogue.cpp
#include "SHV_AlexCharacter.h"
#include "AutoGenCharSeq.h"





short sq_idx_AL_Idle;
SCRIPT_SEQUENCE(seq_AL_Idle, char_script_Alex, "AL_Idle", sq_idx_AL_Idle) // FUNCTION: SHH 0x108dcbf0 // FUNCTION: SHH360 0x82c7efd8

SCRIPT_SEQUENCE_INIT(seq_AL_Idle) // FUNCTION: SHH 0x108dcc40 // FUNCTION: SHH360 0x82c76a40
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "alx_dialog_leftlean_idle";

SCRIPT_SEQUENCE_EVENTS(seq_AL_Idle) // FUNCTION: SHH 0x108dcc70 // FUNCTION: SHH360 0x82c76a60

	SCRIPT_SEQUENCE_EVENT(seq_AL_Idle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108dccf0 // FUNCTION: SHH360 0x82c74aa8
	SCRIPT_SEQUENCE_EVENT(seq_AL_Idle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108dcd10 // FUNCTION: SHH360 0x82c74ab0
SCRIPT_SEQUENCE_TICK(seq_AL_Idle, char_script_Alex) // FUNCTION: SHH 0x108dcd30 // FUNCTION: SHH360 0x82c74ab8

SCRIPT_SEQUENCE_INSTANCE(seq_AL_Idle) // FUNCTION: SHH360 0x82c7a358



short sq_idx_AR_Idle;
SCRIPT_SEQUENCE(seq_AR_Idle, char_script_Alex, "AR_Idle", sq_idx_AR_Idle) // FUNCTION: SHH 0x108dcd60 // FUNCTION: SHH360 0x82c7a3a8

SCRIPT_SEQUENCE_INIT(seq_AR_Idle) // FUNCTION: SHH 0x108dcdb0 // FUNCTION: SHH360 0x82c76b08
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "alx_dialog_rightlean_idle";

SCRIPT_SEQUENCE_EVENTS(seq_AR_Idle) // FUNCTION: SHH 0x108dcde0 // FUNCTION: SHH360 0x82c76b28

	SCRIPT_SEQUENCE_EVENT(seq_AR_Idle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108dce60 // FUNCTION: SHH360 0x82c74ac0
	SCRIPT_SEQUENCE_EVENT(seq_AR_Idle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108dce80 // FUNCTION: SHH360 0x82c74ac8
SCRIPT_SEQUENCE_TICK(seq_AR_Idle, char_script_Alex) // FUNCTION: SHH 0x108dcea0 // FUNCTION: SHH360 0x82c74ad0

SCRIPT_SEQUENCE_INSTANCE(seq_AR_Idle) // FUNCTION: SHH360 0x82c7a410




short sq_idx_AR_Trans_AL_Short;
SCRIPT_SEQUENCE(seq_AR_Trans_AL_Short, char_script_Alex, "AR_Trans_AL_Short", sq_idx_AR_Trans_AL_Short) // FUNCTION: SHH 0x108dced0 // FUNCTION: SHH360 0x82c7a460

SCRIPT_SEQUENCE_INIT(seq_AR_Trans_AL_Short) // FUNCTION: SHH 0x108dcf20 // FUNCTION: SHH360 0x82c74ad8
	m_animName = "alx_rlntolln_trans_short";

SCRIPT_SEQUENCE_EVENTS(seq_AR_Trans_AL_Short) // FUNCTION: SHH 0x108dcf40 // FUNCTION: SHH360 0x82c76bd0
	SCRIPT_SEQUENCE_EVENT(seq_AR_Trans_AL_Short, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108dcfe0 // FUNCTION: SHH360 0x82c74ae8
	SCRIPT_SEQUENCE_EVENT(seq_AR_Trans_AL_Short, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) // FUNCTION: SHH 0x108dd000 // FUNCTION: SHH360 0x82c74af0


	SCRIPT_SEQUENCE_EVENT(seq_AR_Trans_AL_Short, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108dd030 // FUNCTION: SHH360 0x82c74b10
SCRIPT_SEQUENCE_TICK(seq_AR_Trans_AL_Short, char_script_Alex) // FUNCTION: SHH 0x108dd050 // FUNCTION: SHH360 0x82c74b18

SCRIPT_SEQUENCE_INSTANCE(seq_AR_Trans_AL_Short) // FUNCTION: SHH360 0x82c7a4c8



short sq_idx_AR_Trans_AL_Long;
SCRIPT_SEQUENCE(seq_AR_Trans_AL_Long, char_script_Alex, "AR_Trans_AL_Long", sq_idx_AR_Trans_AL_Long) // FUNCTION: SHH 0x108dd080 // FUNCTION: SHH360 0x82c7a518

SCRIPT_SEQUENCE_INIT(seq_AR_Trans_AL_Long) // FUNCTION: SHH 0x108dd0d0 // FUNCTION: SHH360 0x82c74b20
	m_animName = "alx_rlntolln_trans_long";

SCRIPT_SEQUENCE_EVENTS(seq_AR_Trans_AL_Long) // FUNCTION: SHH 0x108dd0f0 // FUNCTION: SHH360 0x82c76c90
	SCRIPT_SEQUENCE_EVENT(seq_AR_Trans_AL_Long, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108dd190 // FUNCTION: SHH360 0x82c74b30
	SCRIPT_SEQUENCE_EVENT(seq_AR_Trans_AL_Long, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) // FUNCTION: SHH 0x108dd1b0 // FUNCTION: SHH360 0x82c74b38


	SCRIPT_SEQUENCE_EVENT(seq_AR_Trans_AL_Long, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108dd1e0 // FUNCTION: SHH360 0x82c74b58
SCRIPT_SEQUENCE_TICK(seq_AR_Trans_AL_Long, char_script_Alex) // FUNCTION: SHH 0x108dd200 // FUNCTION: SHH360 0x82c74b60

SCRIPT_SEQUENCE_INSTANCE(seq_AR_Trans_AL_Long) // FUNCTION: SHH360 0x82c7a580



short sq_idx_AL_Trans_AR_Short;
SCRIPT_SEQUENCE(seq_AL_Trans_AR_Short, char_script_Alex, "AL_Trans_AR_Short", sq_idx_AL_Trans_AR_Short) // FUNCTION: SHH 0x108dd230 // FUNCTION: SHH360 0x82c7a5d0

SCRIPT_SEQUENCE_INIT(seq_AL_Trans_AR_Short) // FUNCTION: SHH 0x108dd280 // FUNCTION: SHH360 0x82c74b68
	m_animName = "alx_llntorln_trans_short";

SCRIPT_SEQUENCE_EVENTS(seq_AL_Trans_AR_Short) // FUNCTION: SHH 0x108dd2a0 // FUNCTION: SHH360 0x82c76d50
	SCRIPT_SEQUENCE_EVENT(seq_AL_Trans_AR_Short, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108dd340 // FUNCTION: SHH360 0x82c74b78
	SCRIPT_SEQUENCE_EVENT(seq_AL_Trans_AR_Short, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) // FUNCTION: SHH 0x108dd360 // FUNCTION: SHH360 0x82c74b80


	SCRIPT_SEQUENCE_EVENT(seq_AL_Trans_AR_Short, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108dd390 // FUNCTION: SHH360 0x82c74ba0
SCRIPT_SEQUENCE_TICK(seq_AL_Trans_AR_Short, char_script_Alex) // FUNCTION: SHH 0x108dd3b0 // FUNCTION: SHH360 0x82c74ba8

SCRIPT_SEQUENCE_INSTANCE(seq_AL_Trans_AR_Short) // FUNCTION: SHH360 0x82c7a638



short sq_idx_AL_Trans_AR_Long;
SCRIPT_SEQUENCE(seq_AL_Trans_AR_Long, char_script_Alex, "AL_Trans_AR_Long", sq_idx_AL_Trans_AR_Long) // FUNCTION: SHH 0x108dd3e0 // FUNCTION: SHH360 0x82c7a688

SCRIPT_SEQUENCE_INIT(seq_AL_Trans_AR_Long) // FUNCTION: SHH 0x108dd430 // FUNCTION: SHH360 0x82c74bb0
	m_animName = "alx_llntorln_trans_long";

SCRIPT_SEQUENCE_EVENTS(seq_AL_Trans_AR_Long) // FUNCTION: SHH 0x108dd450 // FUNCTION: SHH360 0x82c76e10
	SCRIPT_SEQUENCE_EVENT(seq_AL_Trans_AR_Long, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108dd4f0 // FUNCTION: SHH360 0x82c74bc0
	SCRIPT_SEQUENCE_EVENT(seq_AL_Trans_AR_Long, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) // FUNCTION: SHH 0x108dd510 // FUNCTION: SHH360 0x82c74bc8


	SCRIPT_SEQUENCE_EVENT(seq_AL_Trans_AR_Long, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108dd540 // FUNCTION: SHH360 0x82c74be8
SCRIPT_SEQUENCE_TICK(seq_AL_Trans_AR_Long, char_script_Alex) // FUNCTION: SHH 0x108dd560 // FUNCTION: SHH360 0x82c74bf0

SCRIPT_SEQUENCE_INSTANCE(seq_AL_Trans_AR_Long) // FUNCTION: SHH360 0x82c7a6f0













































short sq_idx_AR_A_M_BowShrugPalmsOut;
SCRIPT_SEQUENCE(seq_AR_A_M_BowShrugPalmsOut, char_script_Alex, "AR_A_M_BowShrugPalmsOut", sq_idx_AR_A_M_BowShrugPalmsOut) SCRIPT_SEQUENCE_INIT(seq_AR_A_M_BowShrugPalmsOut) m_animName = "alx_rln_agg_medm_bowshrgpalmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_M_BowShrugPalmsOut) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_BowShrugPalmsOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_BowShrugPalmsOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_M_BowShrugPalmsOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_M_BowShrugPalmsOut) short sq_idx_AR_A_M_HandsForward; // FUNCTION: SHH 0x108dd590 // FUNCTION: SHH 0x108dd5e0 // FUNCTION: SHH 0x108dd610 // FUNCTION: SHH 0x108dd670 // FUNCTION: SHH 0x108dd690 // FUNCTION: SHH 0x108dd6c0 // FUNCTION: SHH360 0x82c7a740 // FUNCTION: SHH360 0x82c74bf8 // FUNCTION: SHH360 0x82c76ed0 // FUNCTION: SHH360 0x82c74c18 // FUNCTION: SHH360 0x82c74c20 // FUNCTION: SHH360 0x82c74c40 // FUNCTION: SHH360 0x82c7a7a8
SCRIPT_SEQUENCE(seq_AR_A_M_HandsForward, char_script_Alex, "AR_A_M_HandsForward", sq_idx_AR_A_M_HandsForward) SCRIPT_SEQUENCE_INIT(seq_AR_A_M_HandsForward) m_animName = "alx_rln_agg_medm_hndsfwd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_M_HandsForward) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_HandsForward, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_HandsForward, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_M_HandsForward, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_M_HandsForward) short sq_idx_AR_A_M_PalmsOutHeadShake; // FUNCTION: SHH 0x108dd6f0 // FUNCTION: SHH 0x108dd740 // FUNCTION: SHH 0x108dd770 // FUNCTION: SHH 0x108dd7d0 // FUNCTION: SHH 0x108dd7f0 // FUNCTION: SHH 0x108dd820 // FUNCTION: SHH360 0x82c7a7f8 // FUNCTION: SHH360 0x82c74c48 // FUNCTION: SHH360 0x82c76f40 // FUNCTION: SHH360 0x82c74c68 // FUNCTION: SHH360 0x82c74c70 // FUNCTION: SHH360 0x82c74c90 // FUNCTION: SHH360 0x82c7a860
SCRIPT_SEQUENCE(seq_AR_A_M_PalmsOutHeadShake, char_script_Alex, "AR_A_M_PalmsOutHeadShake", sq_idx_AR_A_M_PalmsOutHeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_A_M_PalmsOutHeadShake) m_animName = "alx_rln_agg_medm_palmsout_hdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_M_PalmsOutHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_PalmsOutHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_PalmsOutHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_M_PalmsOutHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_M_PalmsOutHeadShake) short sq_idx_AR_A_M_PointScold; // FUNCTION: SHH 0x108dd850 // FUNCTION: SHH 0x108dd8a0 // FUNCTION: SHH 0x108dd8d0 // FUNCTION: SHH 0x108dd930 // FUNCTION: SHH 0x108dd950 // FUNCTION: SHH 0x108dd980 // FUNCTION: SHH360 0x82c7a8b0 // FUNCTION: SHH360 0x82c74c98 // FUNCTION: SHH360 0x82c76fb0 // FUNCTION: SHH360 0x82c74cb8 // FUNCTION: SHH360 0x82c74cc0 // FUNCTION: SHH360 0x82c74ce0 // FUNCTION: SHH360 0x82c7a918
SCRIPT_SEQUENCE(seq_AR_A_M_PointScold, char_script_Alex, "AR_A_M_PointScold", sq_idx_AR_A_M_PointScold) SCRIPT_SEQUENCE_INIT(seq_AR_A_M_PointScold) m_animName = "alx_rln_agg_medm_pointscold"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_M_PointScold) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_PointScold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_PointScold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_M_PointScold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_M_PointScold) short sq_idx_AR_A_M_Shrug; // FUNCTION: SHH 0x108dd9b0 // FUNCTION: SHH 0x108dda00 // FUNCTION: SHH 0x108dda30 // FUNCTION: SHH 0x108dda90 // FUNCTION: SHH 0x108ddab0 // FUNCTION: SHH 0x108ddae0 // FUNCTION: SHH360 0x82c7a968 // FUNCTION: SHH360 0x82c74ce8 // FUNCTION: SHH360 0x82c77020 // FUNCTION: SHH360 0x82c74d08 // FUNCTION: SHH360 0x82c74d10 // FUNCTION: SHH360 0x82c74d30 // FUNCTION: SHH360 0x82c7a9d0
SCRIPT_SEQUENCE(seq_AR_A_M_Shrug, char_script_Alex, "AR_A_M_Shrug", sq_idx_AR_A_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_AR_A_M_Shrug) m_animName = "alx_rln_agg_medm_shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_Shrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_Shrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_M_Shrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_M_Shrug) short sq_idx_AR_A_M_ShrugPalmsOut; // FUNCTION: SHH 0x108ddb10 // FUNCTION: SHH 0x108ddb60 // FUNCTION: SHH 0x108ddb90 // FUNCTION: SHH 0x108ddbf0 // FUNCTION: SHH 0x108ddc10 // FUNCTION: SHH 0x108ddc40 // FUNCTION: SHH360 0x82c7aa20 // FUNCTION: SHH360 0x82c74d38 // FUNCTION: SHH360 0x82c77090 // FUNCTION: SHH360 0x82c74d58 // FUNCTION: SHH360 0x82c74d60 // FUNCTION: SHH360 0x82c74d80 // FUNCTION: SHH360 0x82c7aa88
SCRIPT_SEQUENCE(seq_AR_A_M_ShrugPalmsOut, char_script_Alex, "AR_A_M_ShrugPalmsOut", sq_idx_AR_A_M_ShrugPalmsOut) SCRIPT_SEQUENCE_INIT(seq_AR_A_M_ShrugPalmsOut) m_animName = "alx_rln_agg_medm_shrppalmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_M_ShrugPalmsOut) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_ShrugPalmsOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_M_ShrugPalmsOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_M_ShrugPalmsOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_M_ShrugPalmsOut) short sq_idx_AR_A_S_HandsForward; // FUNCTION: SHH 0x108ddc70 // FUNCTION: SHH 0x108ddcc0 // FUNCTION: SHH 0x108ddcf0 // FUNCTION: SHH 0x108ddd50 // FUNCTION: SHH 0x108ddd70 // FUNCTION: SHH 0x108ddda0 // FUNCTION: SHH360 0x82c7aad8 // FUNCTION: SHH360 0x82c74d88 // FUNCTION: SHH360 0x82c77100 // FUNCTION: SHH360 0x82c74da8 // FUNCTION: SHH360 0x82c74db0 // FUNCTION: SHH360 0x82c74dd0 // FUNCTION: SHH360 0x82c7ab40
SCRIPT_SEQUENCE(seq_AR_A_S_HandsForward, char_script_Alex, "AR_A_S_HandsForward", sq_idx_AR_A_S_HandsForward) SCRIPT_SEQUENCE_INIT(seq_AR_A_S_HandsForward) m_animName = "alx_rln_agg_subt_hndsfwd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_A_S_HandsForward) SCRIPT_SEQUENCE_EVENT(seq_AR_A_S_HandsForward, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_A_S_HandsForward, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_A_S_HandsForward, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_A_S_HandsForward) short sq_idx_AR_C_M_PalmsShrugNod; // FUNCTION: SHH 0x108dddd0 // FUNCTION: SHH 0x108dde20 // FUNCTION: SHH 0x108dde50 // FUNCTION: SHH 0x108ddeb0 // FUNCTION: SHH 0x108dded0 // FUNCTION: SHH 0x108ddf00 // FUNCTION: SHH360 0x82c7ab90 // FUNCTION: SHH360 0x82c74dd8 // FUNCTION: SHH360 0x82c77170 // FUNCTION: SHH360 0x82c74df8 // FUNCTION: SHH360 0x82c74e00 // FUNCTION: SHH360 0x82c74e20 // FUNCTION: SHH360 0x82c7abf8
SCRIPT_SEQUENCE(seq_AR_C_M_PalmsShrugNod, char_script_Alex, "AR_C_M_PalmsShrugNod", sq_idx_AR_C_M_PalmsShrugNod) SCRIPT_SEQUENCE_INIT(seq_AR_C_M_PalmsShrugNod) m_animName = "alx_rln_cas_medm_dblpalmshrgnod"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_M_PalmsShrugNod) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_PalmsShrugNod, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_PalmsShrugNod, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_M_PalmsShrugNod, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_M_PalmsShrugNod) short sq_idx_AR_C_M_HeadTiltHold; // FUNCTION: SHH 0x108ddf30 // FUNCTION: SHH 0x108ddf80 // FUNCTION: SHH 0x108ddfb0 // FUNCTION: SHH 0x108de010 // FUNCTION: SHH 0x108de030 // FUNCTION: SHH 0x108de060 // FUNCTION: SHH360 0x82c7ac48 // FUNCTION: SHH360 0x82c74e28 // FUNCTION: SHH360 0x82c771e0 // FUNCTION: SHH360 0x82c74e48 // FUNCTION: SHH360 0x82c74e50 // FUNCTION: SHH360 0x82c74e70 // FUNCTION: SHH360 0x82c7acb0
SCRIPT_SEQUENCE(seq_AR_C_M_HeadTiltHold, char_script_Alex, "AR_C_M_HeadTiltHold", sq_idx_AR_C_M_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_AR_C_M_HeadTiltHold) m_animName = "alx_rln_cas_medm_hdtiltrhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_M_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_HeadTiltHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_HeadTiltHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_M_HeadTiltHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_M_HeadTiltHold) short sq_idx_AR_C_M_LookDownHold; // FUNCTION: SHH 0x108de090 // FUNCTION: SHH 0x108de0e0 // FUNCTION: SHH 0x108de110 // FUNCTION: SHH 0x108de170 // FUNCTION: SHH 0x108de190 // FUNCTION: SHH 0x108de1c0 // FUNCTION: SHH360 0x82c7ad00 // FUNCTION: SHH360 0x82c74e78 // FUNCTION: SHH360 0x82c77250 // FUNCTION: SHH360 0x82c74e98 // FUNCTION: SHH360 0x82c74ea0 // FUNCTION: SHH360 0x82c74ec0 // FUNCTION: SHH360 0x82c7ad68
SCRIPT_SEQUENCE(seq_AR_C_M_LookDownHold, char_script_Alex, "AR_C_M_LookDownHold", sq_idx_AR_C_M_LookDownHold) SCRIPT_SEQUENCE_INIT(seq_AR_C_M_LookDownHold) m_animName = "alx_rln_cas_medm_lkdwnnodhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_M_LookDownHold) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_LookDownHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_LookDownHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_M_LookDownHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_M_LookDownHold) short sq_idx_AR_C_M_PalmUpDblBeat; // FUNCTION: SHH 0x108de1f0 // FUNCTION: SHH 0x108de240 // FUNCTION: SHH 0x108de270 // FUNCTION: SHH 0x108de2d0 // FUNCTION: SHH 0x108de2f0 // FUNCTION: SHH 0x108de320 // FUNCTION: SHH360 0x82c7adb8 // FUNCTION: SHH360 0x82c74ec8 // FUNCTION: SHH360 0x82c772c0 // FUNCTION: SHH360 0x82c74ee8 // FUNCTION: SHH360 0x82c74ef0 // FUNCTION: SHH360 0x82c74f10 // FUNCTION: SHH360 0x82c7ae20
SCRIPT_SEQUENCE(seq_AR_C_M_PalmUpDblBeat, char_script_Alex, "AR_C_M_PalmUpDblBeat", sq_idx_AR_C_M_PalmUpDblBeat) SCRIPT_SEQUENCE_INIT(seq_AR_C_M_PalmUpDblBeat) m_animName = "alx_rln_cas_medm_palmupdblbeat"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_M_PalmUpDblBeat) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_PalmUpDblBeat, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_M_PalmUpDblBeat, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_M_PalmUpDblBeat, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_M_PalmUpDblBeat) short sq_idx_AR_C_S_HeadBobble; // FUNCTION: SHH 0x108de350 // FUNCTION: SHH 0x108de3a0 // FUNCTION: SHH 0x108de3d0 // FUNCTION: SHH 0x108de430 // FUNCTION: SHH 0x108de450 // FUNCTION: SHH 0x108de480 // FUNCTION: SHH360 0x82c7ae70 // FUNCTION: SHH360 0x82c74f18 // FUNCTION: SHH360 0x82c77330 // FUNCTION: SHH360 0x82c74f38 // FUNCTION: SHH360 0x82c74f40 // FUNCTION: SHH360 0x82c74f60 // FUNCTION: SHH360 0x82c7aed8
SCRIPT_SEQUENCE(seq_AR_C_S_HeadBobble, char_script_Alex, "AR_C_S_HeadBobble", sq_idx_AR_C_S_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadBobble) m_animName = "alx_rln_cas_subt_hdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadBobble) short sq_idx_AR_C_S_HeadBobbleVar; // FUNCTION: SHH 0x108de4b0 // FUNCTION: SHH 0x108de500 // FUNCTION: SHH 0x108de530 // FUNCTION: SHH 0x108de590 // FUNCTION: SHH 0x108de5b0 // FUNCTION: SHH 0x108de5e0 // FUNCTION: SHH360 0x82c7af28 // FUNCTION: SHH360 0x82c74f68 // FUNCTION: SHH360 0x82c773a0 // FUNCTION: SHH360 0x82c74f88 // FUNCTION: SHH360 0x82c74f90 // FUNCTION: SHH360 0x82c74fb0 // FUNCTION: SHH360 0x82c7af90
SCRIPT_SEQUENCE(seq_AR_C_S_HeadBobbleVar, char_script_Alex, "AR_C_S_HeadBobbleVar", sq_idx_AR_C_S_HeadBobbleVar) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadBobbleVar) m_animName = "alx_rln_cas_subt_hdbble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadBobbleVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadBobbleVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadBobbleVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadBobbleVar) short sq_idx_AR_C_S_HeadDownShakeShrug; // FUNCTION: SHH 0x108de610 // FUNCTION: SHH 0x108de660 // FUNCTION: SHH 0x108de690 // FUNCTION: SHH 0x108de6f0 // FUNCTION: SHH 0x108de710 // FUNCTION: SHH 0x108de740 // FUNCTION: SHH360 0x82c7afe0 // FUNCTION: SHH360 0x82c74fb8 // FUNCTION: SHH360 0x82c77410 // FUNCTION: SHH360 0x82c74fd8 // FUNCTION: SHH360 0x82c74fe0 // FUNCTION: SHH360 0x82c75000 // FUNCTION: SHH360 0x82c7b048
SCRIPT_SEQUENCE(seq_AR_C_S_HeadDownShakeShrug, char_script_Alex, "AR_C_S_HeadDownShakeShrug", sq_idx_AR_C_S_HeadDownShakeShrug) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadDownShakeShrug) m_animName = "alx_rln_cas_subt_hddwnrshkeshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadDownShakeShrug) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadDownShakeShrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadDownShakeShrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadDownShakeShrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadDownShakeShrug) short sq_idx_AR_C_S_HeadNodBobble; // FUNCTION: SHH 0x108de770 // FUNCTION: SHH 0x108de7c0 // FUNCTION: SHH 0x108de7f0 // FUNCTION: SHH 0x108de850 // FUNCTION: SHH 0x108de870 // FUNCTION: SHH 0x108de8a0 // FUNCTION: SHH360 0x82c7b098 // FUNCTION: SHH360 0x82c75008 // FUNCTION: SHH360 0x82c77480 // FUNCTION: SHH360 0x82c75028 // FUNCTION: SHH360 0x82c75030 // FUNCTION: SHH360 0x82c75050 // FUNCTION: SHH360 0x82c7b100
SCRIPT_SEQUENCE(seq_AR_C_S_HeadNodBobble, char_script_Alex, "AR_C_S_HeadNodBobble", sq_idx_AR_C_S_HeadNodBobble) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadNodBobble) m_animName = "alx_rln_cas_subt_hdnodbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadNodBobble) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadNodBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadNodBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadNodBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadNodBobble) short sq_idx_AR_C_S_HeadShake; // FUNCTION: SHH 0x108de8d0 // FUNCTION: SHH 0x108de920 // FUNCTION: SHH 0x108de950 // FUNCTION: SHH 0x108de9b0 // FUNCTION: SHH 0x108de9d0 // FUNCTION: SHH 0x108dea00 // FUNCTION: SHH360 0x82c7b150 // FUNCTION: SHH360 0x82c75058 // FUNCTION: SHH360 0x82c774f0 // FUNCTION: SHH360 0x82c75078 // FUNCTION: SHH360 0x82c75080 // FUNCTION: SHH360 0x82c750a0 // FUNCTION: SHH360 0x82c7b1b8
SCRIPT_SEQUENCE(seq_AR_C_S_HeadShake, char_script_Alex, "AR_C_S_HeadShake", sq_idx_AR_C_S_HeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadShake) m_animName = "alx_rln_cas_subt_hdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadShake) short sq_idx_AR_C_S_HeadTiltBobble; // FUNCTION: SHH 0x108dea30 // FUNCTION: SHH 0x108dea80 // FUNCTION: SHH 0x108deab0 // FUNCTION: SHH 0x108deb10 // FUNCTION: SHH 0x108deb30 // FUNCTION: SHH 0x108deb60 // FUNCTION: SHH360 0x82c7b208 // FUNCTION: SHH360 0x82c750a8 // FUNCTION: SHH360 0x82c77560 // FUNCTION: SHH360 0x82c750c8 // FUNCTION: SHH360 0x82c750d0 // FUNCTION: SHH360 0x82c750f0 // FUNCTION: SHH360 0x82c7b270
SCRIPT_SEQUENCE(seq_AR_C_S_HeadTiltBobble, char_script_Alex, "AR_C_S_HeadTiltBobble", sq_idx_AR_C_S_HeadTiltBobble) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadTiltBobble) m_animName = "alx_rln_cas_subt_hdtiltbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadTiltBobble) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadTiltBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadTiltBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadTiltBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadTiltBobble) short sq_idx_AR_C_S_HeadTiltBobbleVar; // FUNCTION: SHH 0x108deb90 // FUNCTION: SHH 0x108debe0 // FUNCTION: SHH 0x108dec10 // FUNCTION: SHH 0x108dec70 // FUNCTION: SHH 0x108dec90 // FUNCTION: SHH 0x108decc0 // FUNCTION: SHH360 0x82c7b2c0 // FUNCTION: SHH360 0x82c750f8 // FUNCTION: SHH360 0x82c775d0 // FUNCTION: SHH360 0x82c75118 // FUNCTION: SHH360 0x82c75120 // FUNCTION: SHH360 0x82c75140 // FUNCTION: SHH360 0x82c7b328
SCRIPT_SEQUENCE(seq_AR_C_S_HeadTiltBobbleVar, char_script_Alex, "AR_C_S_HeadTiltBobbleVar", sq_idx_AR_C_S_HeadTiltBobbleVar) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadTiltBobbleVar) m_animName = "alx_rln_cas_subt_hdtiltbble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadTiltBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadTiltBobbleVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadTiltBobbleVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadTiltBobbleVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadTiltBobbleVar) short sq_idx_AR_C_S_HeadTiltHold; // FUNCTION: SHH 0x108decf0 // FUNCTION: SHH 0x108ded40 // FUNCTION: SHH 0x108ded70 // FUNCTION: SHH 0x108dedd0 // FUNCTION: SHH 0x108dedf0 // FUNCTION: SHH 0x108dee20 // FUNCTION: SHH360 0x82c7b378 // FUNCTION: SHH360 0x82c75148 // FUNCTION: SHH360 0x82c77640 // FUNCTION: SHH360 0x82c75168 // FUNCTION: SHH360 0x82c75170 // FUNCTION: SHH360 0x82c75190 // FUNCTION: SHH360 0x82c7b3e0
SCRIPT_SEQUENCE(seq_AR_C_S_HeadTiltHold, char_script_Alex, "AR_C_S_HeadTiltHold", sq_idx_AR_C_S_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadTiltHold) m_animName = "alx_rln_cas_subt_hdtilthld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadTiltHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadTiltHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadTiltHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadTiltHold) short sq_idx_AR_C_S_LookHeadShake; // FUNCTION: SHH 0x108dee50 // FUNCTION: SHH 0x108deea0 // FUNCTION: SHH 0x108deed0 // FUNCTION: SHH 0x108def30 // FUNCTION: SHH 0x108def50 // FUNCTION: SHH 0x108def80 // FUNCTION: SHH360 0x82c7b430 // FUNCTION: SHH360 0x82c75198 // FUNCTION: SHH360 0x82c776b0 // FUNCTION: SHH360 0x82c751b8 // FUNCTION: SHH360 0x82c751c0 // FUNCTION: SHH360 0x82c751e0 // FUNCTION: SHH360 0x82c7b498
SCRIPT_SEQUENCE(seq_AR_C_S_LookHeadShake, char_script_Alex, "AR_C_S_LookHeadShake", sq_idx_AR_C_S_LookHeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_LookHeadShake) m_animName = "alx_rln_cas_subt_lklhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_LookHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_LookHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_LookHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_LookHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_LookHeadShake) short sq_idx_AR_C_S_PalmOut; // FUNCTION: SHH 0x108defb0 // FUNCTION: SHH 0x108df000 // FUNCTION: SHH 0x108df030 // FUNCTION: SHH 0x108df090 // FUNCTION: SHH 0x108df0b0 // FUNCTION: SHH 0x108df0e0 // FUNCTION: SHH360 0x82c7b4e8 // FUNCTION: SHH360 0x82c751e8 // FUNCTION: SHH360 0x82c77720 // FUNCTION: SHH360 0x82c75208 // FUNCTION: SHH360 0x82c75210 // FUNCTION: SHH360 0x82c75230 // FUNCTION: SHH360 0x82c7b550
SCRIPT_SEQUENCE(seq_AR_C_S_PalmOut, char_script_Alex, "AR_C_S_PalmOut", sq_idx_AR_C_S_PalmOut) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_PalmOut) m_animName = "alx_rln_cas_subt_palmout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_PalmOut) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_PalmOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_PalmOut) short sq_idx_AR_C_S_PalmsOut; // FUNCTION: SHH 0x108df110 // FUNCTION: SHH 0x108df160 // FUNCTION: SHH 0x108df190 // FUNCTION: SHH 0x108df1f0 // FUNCTION: SHH 0x108df210 // FUNCTION: SHH 0x108df240 // FUNCTION: SHH360 0x82c7b5a0 // FUNCTION: SHH360 0x82c75238 // FUNCTION: SHH360 0x82c77790 // FUNCTION: SHH360 0x82c75258 // FUNCTION: SHH360 0x82c75260 // FUNCTION: SHH360 0x82c75280 // FUNCTION: SHH360 0x82c7b608
SCRIPT_SEQUENCE(seq_AR_C_S_PalmsOut, char_script_Alex, "AR_C_S_PalmsOut", sq_idx_AR_C_S_PalmsOut) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_PalmsOut) m_animName = "alx_rln_cas_subt_palmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_PalmsOut) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmsOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmsOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_PalmsOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_PalmsOut) short sq_idx_AR_C_S_PalmsOutLeanBack; // FUNCTION: SHH 0x108df270 // FUNCTION: SHH 0x108df2c0 // FUNCTION: SHH 0x108df2f0 // FUNCTION: SHH 0x108df350 // FUNCTION: SHH 0x108df370 // FUNCTION: SHH 0x108df3a0 // FUNCTION: SHH360 0x82c7b658 // FUNCTION: SHH360 0x82c75288 // FUNCTION: SHH360 0x82c77800 // FUNCTION: SHH360 0x82c752a8 // FUNCTION: SHH360 0x82c752b0 // FUNCTION: SHH360 0x82c752d0 // FUNCTION: SHH360 0x82c7b6c0
SCRIPT_SEQUENCE(seq_AR_C_S_PalmsOutLeanBack, char_script_Alex, "AR_C_S_PalmsOutLeanBack", sq_idx_AR_C_S_PalmsOutLeanBack) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_PalmsOutLeanBack) m_animName = "alx_rln_cas_subt_palmsoutlnbckhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_PalmsOutLeanBack) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmsOutLeanBack, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmsOutLeanBack, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_PalmsOutLeanBack, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_PalmsOutLeanBack) short sq_idx_AR_C_S_PalmsShrug; // FUNCTION: SHH 0x108df3d0 // FUNCTION: SHH 0x108df420 // FUNCTION: SHH 0x108df450 // FUNCTION: SHH 0x108df4b0 // FUNCTION: SHH 0x108df4d0 // FUNCTION: SHH 0x108df500 // FUNCTION: SHH360 0x82c7b710 // FUNCTION: SHH360 0x82c752d8 // FUNCTION: SHH360 0x82c77870 // FUNCTION: SHH360 0x82c752f8 // FUNCTION: SHH360 0x82c75300 // FUNCTION: SHH360 0x82c75320 // FUNCTION: SHH360 0x82c7b778
SCRIPT_SEQUENCE(seq_AR_C_S_PalmsShrug, char_script_Alex, "AR_C_S_PalmsShrug", sq_idx_AR_C_S_PalmsShrug) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_PalmsShrug) m_animName = "alx_rln_cas_subt_palmsshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_PalmsShrug) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmsShrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_PalmsShrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_PalmsShrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_PalmsShrug) short sq_idx_AR_C_S_NodDownUp; // FUNCTION: SHH 0x108df530 // FUNCTION: SHH 0x108df580 // FUNCTION: SHH 0x108df5b0 // FUNCTION: SHH 0x108df610 // FUNCTION: SHH 0x108df630 // FUNCTION: SHH 0x108df660 // FUNCTION: SHH360 0x82c7b7c8 // FUNCTION: SHH360 0x82c75328 // FUNCTION: SHH360 0x82c778e0 // FUNCTION: SHH360 0x82c75348 // FUNCTION: SHH360 0x82c75350 // FUNCTION: SHH360 0x82c75370 // FUNCTION: SHH360 0x82c7b830
SCRIPT_SEQUENCE(seq_AR_C_S_NodDownUp, char_script_Alex, "AR_C_S_NodDownUp", sq_idx_AR_C_S_NodDownUp) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_NodDownUp) m_animName = "alx_rln_cas_subt_singhdnoddwnup"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_NodDownUp) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_NodDownUp, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_NodDownUp, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_NodDownUp, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_NodDownUp) short sq_idx_AR_C_S_NodDownUpVar; // FUNCTION: SHH 0x108df690 // FUNCTION: SHH 0x108df6e0 // FUNCTION: SHH 0x108df710 // FUNCTION: SHH 0x108df770 // FUNCTION: SHH 0x108df790 // FUNCTION: SHH 0x108df7c0 // FUNCTION: SHH360 0x82c7b880 // FUNCTION: SHH360 0x82c75378 // FUNCTION: SHH360 0x82c77950 // FUNCTION: SHH360 0x82c75398 // FUNCTION: SHH360 0x82c753a0 // FUNCTION: SHH360 0x82c753c0 // FUNCTION: SHH360 0x82c7b8e8
SCRIPT_SEQUENCE(seq_AR_C_S_NodDownUpVar, char_script_Alex, "AR_C_S_NodDownUpVar", sq_idx_AR_C_S_NodDownUpVar) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_NodDownUpVar) m_animName = "alx_rln_cas_subt_singhdnoddwnup1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_NodDownUpVar) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_NodDownUpVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_NodDownUpVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_NodDownUpVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_NodDownUpVar) short sq_idx_AR_C_S_NodUpDown; // FUNCTION: SHH 0x108df7f0 // FUNCTION: SHH 0x108df840 // FUNCTION: SHH 0x108df870 // FUNCTION: SHH 0x108df8d0 // FUNCTION: SHH 0x108df8f0 // FUNCTION: SHH 0x108df920 // FUNCTION: SHH360 0x82c7b938 // FUNCTION: SHH360 0x82c753c8 // FUNCTION: SHH360 0x82c779c0 // FUNCTION: SHH360 0x82c753e8 // FUNCTION: SHH360 0x82c753f0 // FUNCTION: SHH360 0x82c75410 // FUNCTION: SHH360 0x82c7b9a0
SCRIPT_SEQUENCE(seq_AR_C_S_NodUpDown, char_script_Alex, "AR_C_S_NodUpDown", sq_idx_AR_C_S_NodUpDown) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_NodUpDown) m_animName = "alx_rln_cas_subt_singhdnodupdwn"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_NodUpDown) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_NodUpDown, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_NodUpDown, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_NodUpDown, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_NodUpDown) short sq_idx_AR_C_S_SingleHeadShake; // FUNCTION: SHH 0x108df950 // FUNCTION: SHH 0x108df9a0 // FUNCTION: SHH 0x108df9d0 // FUNCTION: SHH 0x108dfa30 // FUNCTION: SHH 0x108dfa50 // FUNCTION: SHH 0x108dfa80 // FUNCTION: SHH360 0x82c7b9f0 // FUNCTION: SHH360 0x82c75418 // FUNCTION: SHH360 0x82c77a30 // FUNCTION: SHH360 0x82c75438 // FUNCTION: SHH360 0x82c75440 // FUNCTION: SHH360 0x82c75460 // FUNCTION: SHH360 0x82c7ba58
SCRIPT_SEQUENCE(seq_AR_C_S_SingleHeadShake, char_script_Alex, "AR_C_S_SingleHeadShake", sq_idx_AR_C_S_SingleHeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_SingleHeadShake) m_animName = "alx_rln_cas_subt_singhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_SingleHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_SingleHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_SingleHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_SingleHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_SingleHeadShake) short sq_idx_AR_B_M_ArmsShrugHeadBobble; // FUNCTION: SHH 0x108dfab0 // FUNCTION: SHH 0x108dfb00 // FUNCTION: SHH 0x108dfb30 // FUNCTION: SHH 0x108dfb90 // FUNCTION: SHH 0x108dfbb0 // FUNCTION: SHH 0x108dfbe0 // FUNCTION: SHH360 0x82c7baa8 // FUNCTION: SHH360 0x82c75468 // FUNCTION: SHH360 0x82c77aa0 // FUNCTION: SHH360 0x82c75488 // FUNCTION: SHH360 0x82c75490 // FUNCTION: SHH360 0x82c754b0 // FUNCTION: SHH360 0x82c7bb10
SCRIPT_SEQUENCE(seq_AR_B_M_ArmsShrugHeadBobble, char_script_Alex, "AR_B_M_ArmsShrugHeadBobble", sq_idx_AR_B_M_ArmsShrugHeadBobble) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_ArmsShrugHeadBobble) m_animName = "alx_rln_reg_medm_armsshrghdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_ArmsShrugHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_ArmsShrugHeadBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_ArmsShrugHeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_ArmsShrugHeadBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_ArmsShrugHeadBobble) short sq_idx_AR_B_M_LookAround; // FUNCTION: SHH 0x108dfc10 // FUNCTION: SHH 0x108dfc60 // FUNCTION: SHH 0x108dfc90 // FUNCTION: SHH 0x108dfcf0 // FUNCTION: SHH 0x108dfd10 // FUNCTION: SHH 0x108dfd40 // FUNCTION: SHH360 0x82c7bb60 // FUNCTION: SHH360 0x82c754b8 // FUNCTION: SHH360 0x82c77b10 // FUNCTION: SHH360 0x82c754d8 // FUNCTION: SHH360 0x82c754e0 // FUNCTION: SHH360 0x82c75500 // FUNCTION: SHH360 0x82c7bbc8
SCRIPT_SEQUENCE(seq_AR_B_M_LookAround, char_script_Alex, "AR_B_M_LookAround", sq_idx_AR_B_M_LookAround) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_LookAround) m_animName = "alx_rln_reg_medm_lkarnd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_LookAround) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_LookAround, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_LookAround, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_LookAround, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_LookAround) short sq_idx_AR_B_M_LookAroundShrug; // FUNCTION: SHH 0x108dfd70 // FUNCTION: SHH 0x108dfdc0 // FUNCTION: SHH 0x108dfdf0 // FUNCTION: SHH 0x108dfe50 // FUNCTION: SHH 0x108dfe70 // FUNCTION: SHH 0x108dfea0 // FUNCTION: SHH360 0x82c7bc18 // FUNCTION: SHH360 0x82c75508 // FUNCTION: SHH360 0x82c77b80 // FUNCTION: SHH360 0x82c75528 // FUNCTION: SHH360 0x82c75530 // FUNCTION: SHH360 0x82c75550 // FUNCTION: SHH360 0x82c7bc80
SCRIPT_SEQUENCE(seq_AR_B_M_LookAroundShrug, char_script_Alex, "AR_B_M_LookAroundShrug", sq_idx_AR_B_M_LookAroundShrug) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_LookAroundShrug) m_animName = "alx_rln_reg_medm_lkarndshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_LookAroundShrug) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_LookAroundShrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_LookAroundShrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_LookAroundShrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_LookAroundShrug) short sq_idx_AR_B_M_LookL_Shrug_LookR; // FUNCTION: SHH 0x108dfed0 // FUNCTION: SHH 0x108dff20 // FUNCTION: SHH 0x108dff50 // FUNCTION: SHH 0x108dffb0 // FUNCTION: SHH 0x108dffd0 // FUNCTION: SHH 0x108e0000 // FUNCTION: SHH360 0x82c7bcd0 // FUNCTION: SHH360 0x82c75558 // FUNCTION: SHH360 0x82c77bf0 // FUNCTION: SHH360 0x82c75578 // FUNCTION: SHH360 0x82c75580 // FUNCTION: SHH360 0x82c755a0 // FUNCTION: SHH360 0x82c7bd38
SCRIPT_SEQUENCE(seq_AR_B_M_LookL_Shrug_LookR, char_script_Alex, "AR_B_M_LookL_Shrug_LookR", sq_idx_AR_B_M_LookL_Shrug_LookR) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_LookL_Shrug_LookR) m_animName = "alx_rln_reg_medm_lklshrglkr"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_LookL_Shrug_LookR) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_LookL_Shrug_LookR, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_LookL_Shrug_LookR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_LookL_Shrug_LookR, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_LookL_Shrug_LookR) short sq_idx_AR_B_M_PalmsOutHeadBobble; // FUNCTION: SHH 0x108e0030 // FUNCTION: SHH 0x108e0080 // FUNCTION: SHH 0x108e00b0 // FUNCTION: SHH 0x108e0110 // FUNCTION: SHH 0x108e0130 // FUNCTION: SHH 0x108e0160 // FUNCTION: SHH360 0x82c7bd88 // FUNCTION: SHH360 0x82c755a8 // FUNCTION: SHH360 0x82c77c60 // FUNCTION: SHH360 0x82c755c8 // FUNCTION: SHH360 0x82c755d0 // FUNCTION: SHH360 0x82c755f0 // FUNCTION: SHH360 0x82c7bdf0
SCRIPT_SEQUENCE(seq_AR_B_M_PalmsOutHeadBobble, char_script_Alex, "AR_B_M_PalmsOutHeadBobble", sq_idx_AR_B_M_PalmsOutHeadBobble) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_PalmsOutHeadBobble) m_animName = "alx_rln_reg_medm_palmsout_hdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_PalmsOutHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_PalmsOutHeadBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_PalmsOutHeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_PalmsOutHeadBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_PalmsOutHeadBobble) short sq_idx_AR_B_M_PalmsOutLeanIn; // FUNCTION: SHH 0x108e0190 // FUNCTION: SHH 0x108e01e0 // FUNCTION: SHH 0x108e0210 // FUNCTION: SHH 0x108e0270 // FUNCTION: SHH 0x108e0290 // FUNCTION: SHH 0x108e02c0 // FUNCTION: SHH360 0x82c7be40 // FUNCTION: SHH360 0x82c755f8 // FUNCTION: SHH360 0x82c77cd0 // FUNCTION: SHH360 0x82c75618 // FUNCTION: SHH360 0x82c75620 // FUNCTION: SHH360 0x82c75640 // FUNCTION: SHH360 0x82c7bea8
SCRIPT_SEQUENCE(seq_AR_B_M_PalmsOutLeanIn, char_script_Alex, "AR_B_M_PalmsOutLeanIn", sq_idx_AR_B_M_PalmsOutLeanIn) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_PalmsOutLeanIn) m_animName = "alx_rln_reg_medm_palmsoutleanin"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_PalmsOutLeanIn) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_PalmsOutLeanIn, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_PalmsOutLeanIn, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_PalmsOutLeanIn, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_PalmsOutLeanIn) short sq_idx_AR_B_M_PalmsUpHeadShake; // FUNCTION: SHH 0x108e02f0 // FUNCTION: SHH 0x108e0340 // FUNCTION: SHH 0x108e0370 // FUNCTION: SHH 0x108e03d0 // FUNCTION: SHH 0x108e03f0 // FUNCTION: SHH 0x108e0420 // FUNCTION: SHH360 0x82c7bef8 // FUNCTION: SHH360 0x82c75648 // FUNCTION: SHH360 0x82c77d40 // FUNCTION: SHH360 0x82c75668 // FUNCTION: SHH360 0x82c75670 // FUNCTION: SHH360 0x82c75690 // FUNCTION: SHH360 0x82c7bf60
SCRIPT_SEQUENCE(seq_AR_B_M_PalmsUpHeadShake, char_script_Alex, "AR_B_M_PalmsUpHeadShake", sq_idx_AR_B_M_PalmsUpHeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_PalmsUpHeadShake) m_animName = "alx_rln_reg_medm_palmsuphdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_PalmsUpHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_PalmsUpHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_PalmsUpHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_PalmsUpHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_PalmsUpHeadShake) short sq_idx_AR_B_M_ShoulderShrugHeadShake; // FUNCTION: SHH 0x108e0450 // FUNCTION: SHH 0x108e04a0 // FUNCTION: SHH 0x108e04d0 // FUNCTION: SHH 0x108e0530 // FUNCTION: SHH 0x108e0550 // FUNCTION: SHH 0x108e0580 // FUNCTION: SHH360 0x82c7bfb0 // FUNCTION: SHH360 0x82c75698 // FUNCTION: SHH360 0x82c77db0 // FUNCTION: SHH360 0x82c756b8 // FUNCTION: SHH360 0x82c756c0 // FUNCTION: SHH360 0x82c756e0 // FUNCTION: SHH360 0x82c7c018
SCRIPT_SEQUENCE(seq_AR_B_M_ShoulderShrugHeadShake, char_script_Alex, "AR_B_M_ShoulderShrugHeadShake", sq_idx_AR_B_M_ShoulderShrugHeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_ShoulderShrugHeadShake) m_animName = "alx_rln_reg_medm_shldrshrghdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_ShoulderShrugHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_ShoulderShrugHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_ShoulderShrugHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_ShoulderShrugHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_ShoulderShrugHeadShake) short sq_idx_AR_B_M_Shrug; // FUNCTION: SHH 0x108e05b0 // FUNCTION: SHH 0x108e0600 // FUNCTION: SHH 0x108e0630 // FUNCTION: SHH 0x108e0690 // FUNCTION: SHH 0x108e06b0 // FUNCTION: SHH 0x108e06e0 // FUNCTION: SHH360 0x82c7c068 // FUNCTION: SHH360 0x82c756e8 // FUNCTION: SHH360 0x82c77e20 // FUNCTION: SHH360 0x82c75708 // FUNCTION: SHH360 0x82c75710 // FUNCTION: SHH360 0x82c75730 // FUNCTION: SHH360 0x82c7c0d0
SCRIPT_SEQUENCE(seq_AR_B_M_Shrug, char_script_Alex, "AR_B_M_Shrug", sq_idx_AR_B_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_Shrug) m_animName = "alx_rln_reg_medm_shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_Shrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_Shrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_Shrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_Shrug) short sq_idx_AR_B_M_ShrugLookDownHeadShake; // FUNCTION: SHH 0x108e0710 // FUNCTION: SHH 0x108e0760 // FUNCTION: SHH 0x108e0790 // FUNCTION: SHH 0x108e07f0 // FUNCTION: SHH 0x108e0810 // FUNCTION: SHH 0x108e0840 // FUNCTION: SHH360 0x82c7c120 // FUNCTION: SHH360 0x82c75738 // FUNCTION: SHH360 0x82c77e90 // FUNCTION: SHH360 0x82c75758 // FUNCTION: SHH360 0x82c75760 // FUNCTION: SHH360 0x82c75780 // FUNCTION: SHH360 0x82c7c188
SCRIPT_SEQUENCE(seq_AR_B_M_ShrugLookDownHeadShake, char_script_Alex, "AR_B_M_ShrugLookDownHeadShake", sq_idx_AR_B_M_ShrugLookDownHeadShake) SCRIPT_SEQUENCE_INIT(seq_AR_B_M_ShrugLookDownHeadShake) m_animName = "alx_rln_reg_medm_shrglkdwnhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_M_ShrugLookDownHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_ShrugLookDownHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_M_ShrugLookDownHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_M_ShrugLookDownHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_M_ShrugLookDownHeadShake) short sq_idx_AR_B_S_LeanBack; // FUNCTION: SHH 0x108e0870 // FUNCTION: SHH 0x108e08c0 // FUNCTION: SHH 0x108e08f0 // FUNCTION: SHH 0x108e0950 // FUNCTION: SHH 0x108e0970 // FUNCTION: SHH 0x108e09a0 // FUNCTION: SHH360 0x82c7c1d8 // FUNCTION: SHH360 0x82c75788 // FUNCTION: SHH360 0x82c77f00 // FUNCTION: SHH360 0x82c757a8 // FUNCTION: SHH360 0x82c757b0 // FUNCTION: SHH360 0x82c757d0 // FUNCTION: SHH360 0x82c7c240
SCRIPT_SEQUENCE(seq_AR_B_S_LeanBack, char_script_Alex, "AR_B_S_LeanBack", sq_idx_AR_B_S_LeanBack) SCRIPT_SEQUENCE_INIT(seq_AR_B_S_LeanBack) m_animName = "alx_rln_reg_subt_leanbck"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_S_LeanBack) SCRIPT_SEQUENCE_EVENT(seq_AR_B_S_LeanBack, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_S_LeanBack, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_S_LeanBack, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_S_LeanBack) short sq_idx_AR_B_S_LeanBackVar; // FUNCTION: SHH 0x108e09d0 // FUNCTION: SHH 0x108e0a20 // FUNCTION: SHH 0x108e0a50 // FUNCTION: SHH 0x108e0ab0 // FUNCTION: SHH 0x108e0ad0 // FUNCTION: SHH 0x108e0b00 // FUNCTION: SHH360 0x82c7c290 // FUNCTION: SHH360 0x82c757d8 // FUNCTION: SHH360 0x82c77f70 // FUNCTION: SHH360 0x82c757f8 // FUNCTION: SHH360 0x82c75800 // FUNCTION: SHH360 0x82c75820 // FUNCTION: SHH360 0x82c7c2f8
SCRIPT_SEQUENCE(seq_AR_B_S_LeanBackVar, char_script_Alex, "AR_B_S_LeanBackVar", sq_idx_AR_B_S_LeanBackVar) SCRIPT_SEQUENCE_INIT(seq_AR_B_S_LeanBackVar) m_animName = "alx_rln_reg_subt_leanbck1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_B_S_LeanBackVar) SCRIPT_SEQUENCE_EVENT(seq_AR_B_S_LeanBackVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_B_S_LeanBackVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_B_S_LeanBackVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_B_S_LeanBackVar) short sq_idx_AR_C_S_HeadDownHold; // FUNCTION: SHH 0x108e0b30 // FUNCTION: SHH 0x108e0b80 // FUNCTION: SHH 0x108e0bb0 // FUNCTION: SHH 0x108e0c10 // FUNCTION: SHH 0x108e0c30 // FUNCTION: SHH 0x108e0c60 // FUNCTION: SHH360 0x82c7c348 // FUNCTION: SHH360 0x82c75828 // FUNCTION: SHH360 0x82c77fe0 // FUNCTION: SHH360 0x82c75848 // FUNCTION: SHH360 0x82c75850 // FUNCTION: SHH360 0x82c75870 // FUNCTION: SHH360 0x82c7c3b0
SCRIPT_SEQUENCE(seq_AR_C_S_HeadDownHold, char_script_Alex, "AR_C_S_HeadDownHold", sq_idx_AR_C_S_HeadDownHold) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadDownHold) m_animName = "alx_rln_cas_subt_hddwnhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadDownHold) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadDownHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadDownHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadDownHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadDownHold) short sq_idx_AR_C_S_HeadDownShake; // FUNCTION: SHH 0x108e0c90 // FUNCTION: SHH 0x108e0ce0 // FUNCTION: SHH 0x108e0d10 // FUNCTION: SHH 0x108e0d70 // FUNCTION: SHH 0x108e0d90 // FUNCTION: SHH 0x108e0dc0 // FUNCTION: SHH360 0x82c7c400 // FUNCTION: SHH360 0x82c75878 // FUNCTION: SHH360 0x82c78050 // FUNCTION: SHH360 0x82c75898 // FUNCTION: SHH360 0x82c758a0 // FUNCTION: SHH360 0x82c758c0 // FUNCTION: SHH360 0x82c7c468
SCRIPT_SEQUENCE(seq_AR_C_S_HeadDownShake, char_script_Alex, "AR_C_S_HeadDownShake", sq_idx_AR_C_S_HeadDownShake) SCRIPT_SEQUENCE_INIT(seq_AR_C_S_HeadDownShake) m_animName = "alx_rln_cas_subt_hddwnshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AR_C_S_HeadDownShake) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadDownShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AR_C_S_HeadDownShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AR_C_S_HeadDownShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AR_C_S_HeadDownShake) // FUNCTION: SHH 0x108e0df0 // FUNCTION: SHH 0x108e0e40 // FUNCTION: SHH 0x108e0e70 // FUNCTION: SHH 0x108e0ed0 // FUNCTION: SHH 0x108e0ef0 // FUNCTION: SHH 0x108e0f20 // FUNCTION: SHH360 0x82c7c4b8 // FUNCTION: SHH360 0x82c758c8 // FUNCTION: SHH360 0x82c780c0 // FUNCTION: SHH360 0x82c758e8 // FUNCTION: SHH360 0x82c758f0 // FUNCTION: SHH360 0x82c75910 // FUNCTION: SHH360 0x82c7c520



short sq_idx_AL_A_M_BowShrugPalmsOut;
SCRIPT_SEQUENCE(seq_AL_A_M_BowShrugPalmsOut, char_script_Alex, "AL_A_M_BowShrugPalmsOut", sq_idx_AL_A_M_BowShrugPalmsOut) SCRIPT_SEQUENCE_INIT(seq_AL_A_M_BowShrugPalmsOut) m_animName = "alx_lln_agg_medm_bowshrgpalmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_M_BowShrugPalmsOut) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_BowShrugPalmsOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_BowShrugPalmsOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_M_BowShrugPalmsOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_M_BowShrugPalmsOut) short sq_idx_AL_A_M_HandsForward; // FUNCTION: SHH 0x108e0f50 // FUNCTION: SHH 0x108e0fa0 // FUNCTION: SHH 0x108e0fd0 // FUNCTION: SHH 0x108e1030 // FUNCTION: SHH 0x108e1050 // FUNCTION: SHH 0x108e1080 // FUNCTION: SHH360 0x82c7c570 // FUNCTION: SHH360 0x82c75918 // FUNCTION: SHH360 0x82c78130 // FUNCTION: SHH360 0x82c75938 // FUNCTION: SHH360 0x82c75940 // FUNCTION: SHH360 0x82c75960 // FUNCTION: SHH360 0x82c7c5d8
SCRIPT_SEQUENCE(seq_AL_A_M_HandsForward, char_script_Alex, "AL_A_M_HandsForward", sq_idx_AL_A_M_HandsForward) SCRIPT_SEQUENCE_INIT(seq_AL_A_M_HandsForward) m_animName = "alx_lln_agg_medm_hndsfwd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_M_HandsForward) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_HandsForward, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_HandsForward, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_M_HandsForward, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_M_HandsForward) short sq_idx_AL_A_M_PalmsOutHeadShake; // FUNCTION: SHH 0x108e10b0 // FUNCTION: SHH 0x108e1100 // FUNCTION: SHH 0x108e1130 // FUNCTION: SHH 0x108e1190 // FUNCTION: SHH 0x108e11b0 // FUNCTION: SHH 0x108e11e0 // FUNCTION: SHH360 0x82c7c628 // FUNCTION: SHH360 0x82c75968 // FUNCTION: SHH360 0x82c781a0 // FUNCTION: SHH360 0x82c75988 // FUNCTION: SHH360 0x82c75990 // FUNCTION: SHH360 0x82c759b0 // FUNCTION: SHH360 0x82c7c690
SCRIPT_SEQUENCE(seq_AL_A_M_PalmsOutHeadShake, char_script_Alex, "AL_A_M_PalmsOutHeadShake", sq_idx_AL_A_M_PalmsOutHeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_A_M_PalmsOutHeadShake) m_animName = "alx_lln_agg_medm_palmsout_hdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_M_PalmsOutHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_PalmsOutHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_PalmsOutHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_M_PalmsOutHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_M_PalmsOutHeadShake) short sq_idx_AL_A_M_PointScold; // FUNCTION: SHH 0x108e1210 // FUNCTION: SHH 0x108e1260 // FUNCTION: SHH 0x108e1290 // FUNCTION: SHH 0x108e12f0 // FUNCTION: SHH 0x108e1310 // FUNCTION: SHH 0x108e1340 // FUNCTION: SHH360 0x82c7c6e0 // FUNCTION: SHH360 0x82c759b8 // FUNCTION: SHH360 0x82c78210 // FUNCTION: SHH360 0x82c759d8 // FUNCTION: SHH360 0x82c759e0 // FUNCTION: SHH360 0x82c75a00 // FUNCTION: SHH360 0x82c7c748
SCRIPT_SEQUENCE(seq_AL_A_M_PointScold, char_script_Alex, "AL_A_M_PointScold", sq_idx_AL_A_M_PointScold) SCRIPT_SEQUENCE_INIT(seq_AL_A_M_PointScold) m_animName = "alx_lln_agg_medm_pointscold"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_M_PointScold) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_PointScold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_PointScold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_M_PointScold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_M_PointScold) short sq_idx_AL_A_M_Shrug; // FUNCTION: SHH 0x108e1370 // FUNCTION: SHH 0x108e13c0 // FUNCTION: SHH 0x108e13f0 // FUNCTION: SHH 0x108e1450 // FUNCTION: SHH 0x108e1470 // FUNCTION: SHH 0x108e14a0 // FUNCTION: SHH360 0x82c7c798 // FUNCTION: SHH360 0x82c75a08 // FUNCTION: SHH360 0x82c78280 // FUNCTION: SHH360 0x82c75a28 // FUNCTION: SHH360 0x82c75a30 // FUNCTION: SHH360 0x82c75a50 // FUNCTION: SHH360 0x82c7c800
SCRIPT_SEQUENCE(seq_AL_A_M_Shrug, char_script_Alex, "AL_A_M_Shrug", sq_idx_AL_A_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_AL_A_M_Shrug) m_animName = "alx_lln_agg_medm_shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_Shrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_Shrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_M_Shrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_M_Shrug) short sq_idx_AL_A_M_ShrugPalmsOut; // FUNCTION: SHH 0x108e14d0 // FUNCTION: SHH 0x108e1520 // FUNCTION: SHH 0x108e1550 // FUNCTION: SHH 0x108e15b0 // FUNCTION: SHH 0x108e15d0 // FUNCTION: SHH 0x108e1600 // FUNCTION: SHH360 0x82c7c850 // FUNCTION: SHH360 0x82c75a58 // FUNCTION: SHH360 0x82c782f0 // FUNCTION: SHH360 0x82c75a78 // FUNCTION: SHH360 0x82c75a80 // FUNCTION: SHH360 0x82c75aa0 // FUNCTION: SHH360 0x82c7c8b8
SCRIPT_SEQUENCE(seq_AL_A_M_ShrugPalmsOut, char_script_Alex, "AL_A_M_ShrugPalmsOut", sq_idx_AL_A_M_ShrugPalmsOut) SCRIPT_SEQUENCE_INIT(seq_AL_A_M_ShrugPalmsOut) m_animName = "alx_lln_agg_medm_shrppalmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_M_ShrugPalmsOut) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_ShrugPalmsOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_M_ShrugPalmsOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_M_ShrugPalmsOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_M_ShrugPalmsOut) short sq_idx_AL_A_S_HandsForward; // FUNCTION: SHH 0x108e1630 // FUNCTION: SHH 0x108e1680 // FUNCTION: SHH 0x108e16b0 // FUNCTION: SHH 0x108e1710 // FUNCTION: SHH 0x108e1730 // FUNCTION: SHH 0x108e1760 // FUNCTION: SHH360 0x82c7c908 // FUNCTION: SHH360 0x82c75aa8 // FUNCTION: SHH360 0x82c78360 // FUNCTION: SHH360 0x82c75ac8 // FUNCTION: SHH360 0x82c75ad0 // FUNCTION: SHH360 0x82c75af0 // FUNCTION: SHH360 0x82c7c970
SCRIPT_SEQUENCE(seq_AL_A_S_HandsForward, char_script_Alex, "AL_A_S_HandsForward", sq_idx_AL_A_S_HandsForward) SCRIPT_SEQUENCE_INIT(seq_AL_A_S_HandsForward) m_animName = "alx_lln_agg_subt_hndsfwd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_A_S_HandsForward) SCRIPT_SEQUENCE_EVENT(seq_AL_A_S_HandsForward, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_A_S_HandsForward, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_A_S_HandsForward, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_A_S_HandsForward) // FUNCTION: SHH 0x108e1790 // FUNCTION: SHH 0x108e17e0 // FUNCTION: SHH 0x108e1810 // FUNCTION: SHH 0x108e1870 // FUNCTION: SHH 0x108e1890 // FUNCTION: SHH 0x108e18c0 // FUNCTION: SHH360 0x82c7c9c0 // FUNCTION: SHH360 0x82c75af8 // FUNCTION: SHH360 0x82c783d0 // FUNCTION: SHH360 0x82c75b18 // FUNCTION: SHH360 0x82c75b20 // FUNCTION: SHH360 0x82c75b40 // FUNCTION: SHH360 0x82c7ca28
short sq_idx_AL_C_M_HeadTiltHold;
SCRIPT_SEQUENCE(seq_AL_C_M_HeadTiltHold, char_script_Alex, "AL_C_M_HeadTiltHold", sq_idx_AL_C_M_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_AL_C_M_HeadTiltHold) m_animName = "alx_lln_cas_medm_hdtiltrhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_M_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_AL_C_M_HeadTiltHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_M_HeadTiltHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_M_HeadTiltHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_M_HeadTiltHold) short sq_idx_AL_C_M_LookDownHold; // FUNCTION: SHH 0x108e18f0 // FUNCTION: SHH 0x108e1940 // FUNCTION: SHH 0x108e1970 // FUNCTION: SHH 0x108e19d0 // FUNCTION: SHH 0x108e19f0 // FUNCTION: SHH 0x108e1a20 // FUNCTION: SHH360 0x82c7ca78 // FUNCTION: SHH360 0x82c75b48 // FUNCTION: SHH360 0x82c78440 // FUNCTION: SHH360 0x82c75b68 // FUNCTION: SHH360 0x82c75b70 // FUNCTION: SHH360 0x82c75b90 // FUNCTION: SHH360 0x82c7cae0
SCRIPT_SEQUENCE(seq_AL_C_M_LookDownHold, char_script_Alex, "AL_C_M_LookDownHold", sq_idx_AL_C_M_LookDownHold) SCRIPT_SEQUENCE_INIT(seq_AL_C_M_LookDownHold) m_animName = "alx_lln_cas_medm_lkdwnnodhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_M_LookDownHold) SCRIPT_SEQUENCE_EVENT(seq_AL_C_M_LookDownHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_M_LookDownHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_M_LookDownHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_M_LookDownHold) short sq_idx_AL_C_M_PalmUpDblBeat; // FUNCTION: SHH 0x108e1a50 // FUNCTION: SHH 0x108e1aa0 // FUNCTION: SHH 0x108e1ad0 // FUNCTION: SHH 0x108e1b30 // FUNCTION: SHH 0x108e1b50 // FUNCTION: SHH 0x108e1b80 // FUNCTION: SHH360 0x82c7cb30 // FUNCTION: SHH360 0x82c75b98 // FUNCTION: SHH360 0x82c784b0 // FUNCTION: SHH360 0x82c75bb8 // FUNCTION: SHH360 0x82c75bc0 // FUNCTION: SHH360 0x82c75be0 // FUNCTION: SHH360 0x82c7cb98
SCRIPT_SEQUENCE(seq_AL_C_M_PalmUpDblBeat, char_script_Alex, "AL_C_M_PalmUpDblBeat", sq_idx_AL_C_M_PalmUpDblBeat) SCRIPT_SEQUENCE_INIT(seq_AL_C_M_PalmUpDblBeat) m_animName = "alx_lln_cas_medm_palmupdblbeat"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_M_PalmUpDblBeat) SCRIPT_SEQUENCE_EVENT(seq_AL_C_M_PalmUpDblBeat, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_M_PalmUpDblBeat, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_M_PalmUpDblBeat, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_M_PalmUpDblBeat) short sq_idx_AL_C_S_HeadBobble; // FUNCTION: SHH 0x108e1bb0 // FUNCTION: SHH 0x108e1c00 // FUNCTION: SHH 0x108e1c30 // FUNCTION: SHH 0x108e1c90 // FUNCTION: SHH 0x108e1cb0 // FUNCTION: SHH 0x108e1ce0 // FUNCTION: SHH360 0x82c7cbe8 // FUNCTION: SHH360 0x82c75be8 // FUNCTION: SHH360 0x82c78520 // FUNCTION: SHH360 0x82c75c08 // FUNCTION: SHH360 0x82c75c10 // FUNCTION: SHH360 0x82c75c30 // FUNCTION: SHH360 0x82c7cc50
SCRIPT_SEQUENCE(seq_AL_C_S_HeadBobble, char_script_Alex, "AL_C_S_HeadBobble", sq_idx_AL_C_S_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadBobble) m_animName = "alx_lln_cas_subt_hdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadBobble) short sq_idx_AL_C_S_HeadBobbleVar; // FUNCTION: SHH 0x108e1d10 // FUNCTION: SHH 0x108e1d60 // FUNCTION: SHH 0x108e1d90 // FUNCTION: SHH 0x108e1df0 // FUNCTION: SHH 0x108e1e10 // FUNCTION: SHH 0x108e1e40 // FUNCTION: SHH360 0x82c7cca0 // FUNCTION: SHH360 0x82c75c38 // FUNCTION: SHH360 0x82c78590 // FUNCTION: SHH360 0x82c75c58 // FUNCTION: SHH360 0x82c75c60 // FUNCTION: SHH360 0x82c75c80 // FUNCTION: SHH360 0x82c7cd08
SCRIPT_SEQUENCE(seq_AL_C_S_HeadBobbleVar, char_script_Alex, "AL_C_S_HeadBobbleVar", sq_idx_AL_C_S_HeadBobbleVar) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadBobbleVar) m_animName = "alx_lln_cas_subt_hdbble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadBobbleVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadBobbleVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadBobbleVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadBobbleVar) short sq_idx_AL_C_S_HeadDownShakeShrug; // FUNCTION: SHH 0x108e1e70 // FUNCTION: SHH 0x108e1ec0 // FUNCTION: SHH 0x108e1ef0 // FUNCTION: SHH 0x108e1f50 // FUNCTION: SHH 0x108e1f70 // FUNCTION: SHH 0x108e1fa0 // FUNCTION: SHH360 0x82c7cd58 // FUNCTION: SHH360 0x82c75c88 // FUNCTION: SHH360 0x82c78600 // FUNCTION: SHH360 0x82c75ca8 // FUNCTION: SHH360 0x82c75cb0 // FUNCTION: SHH360 0x82c75cd0 // FUNCTION: SHH360 0x82c7cdc0
SCRIPT_SEQUENCE(seq_AL_C_S_HeadDownShakeShrug, char_script_Alex, "AL_C_S_HeadDownShakeShrug", sq_idx_AL_C_S_HeadDownShakeShrug) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadDownShakeShrug) m_animName = "alx_lln_cas_subt_hddwnrshkeshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadDownShakeShrug) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadDownShakeShrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadDownShakeShrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadDownShakeShrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadDownShakeShrug) short sq_idx_AL_C_S_HeadNodBobble; // FUNCTION: SHH 0x108e1fd0 // FUNCTION: SHH 0x108e2020 // FUNCTION: SHH 0x108e2050 // FUNCTION: SHH 0x108e20b0 // FUNCTION: SHH 0x108e20d0 // FUNCTION: SHH 0x108e2100 // FUNCTION: SHH360 0x82c7ce10 // FUNCTION: SHH360 0x82c75cd8 // FUNCTION: SHH360 0x82c78670 // FUNCTION: SHH360 0x82c75cf8 // FUNCTION: SHH360 0x82c75d00 // FUNCTION: SHH360 0x82c75d20 // FUNCTION: SHH360 0x82c7ce78
SCRIPT_SEQUENCE(seq_AL_C_S_HeadNodBobble, char_script_Alex, "AL_C_S_HeadNodBobble", sq_idx_AL_C_S_HeadNodBobble) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadNodBobble) m_animName = "alx_lln_cas_subt_hdnodbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadNodBobble) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadNodBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadNodBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadNodBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadNodBobble) short sq_idx_AL_C_S_HeadShake; // FUNCTION: SHH 0x108e2130 // FUNCTION: SHH 0x108e2180 // FUNCTION: SHH 0x108e21b0 // FUNCTION: SHH 0x108e2210 // FUNCTION: SHH 0x108e2230 // FUNCTION: SHH 0x108e2260 // FUNCTION: SHH360 0x82c7cec8 // FUNCTION: SHH360 0x82c75d28 // FUNCTION: SHH360 0x82c786e0 // FUNCTION: SHH360 0x82c75d48 // FUNCTION: SHH360 0x82c75d50 // FUNCTION: SHH360 0x82c75d70 // FUNCTION: SHH360 0x82c7cf30
SCRIPT_SEQUENCE(seq_AL_C_S_HeadShake, char_script_Alex, "AL_C_S_HeadShake", sq_idx_AL_C_S_HeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadShake) m_animName = "alx_lln_cas_subt_hdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadShake) short sq_idx_AL_C_S_HeadTiltBobble; // FUNCTION: SHH 0x108e2290 // FUNCTION: SHH 0x108e22e0 // FUNCTION: SHH 0x108e2310 // FUNCTION: SHH 0x108e2370 // FUNCTION: SHH 0x108e2390 // FUNCTION: SHH 0x108e23c0 // FUNCTION: SHH360 0x82c7cf80 // FUNCTION: SHH360 0x82c75d78 // FUNCTION: SHH360 0x82c78750 // FUNCTION: SHH360 0x82c75d98 // FUNCTION: SHH360 0x82c75da0 // FUNCTION: SHH360 0x82c75dc0 // FUNCTION: SHH360 0x82c7cfe8
SCRIPT_SEQUENCE(seq_AL_C_S_HeadTiltBobble, char_script_Alex, "AL_C_S_HeadTiltBobble", sq_idx_AL_C_S_HeadTiltBobble) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadTiltBobble) m_animName = "ALX_LLn_Cas_Subt_HdTiltBbl"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadTiltBobble) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadTiltBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadTiltBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadTiltBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadTiltBobble) short sq_idx_AL_C_S_HeadTiltBobbleVar; // FUNCTION: SHH 0x108e23f0 // FUNCTION: SHH 0x108e2440 // FUNCTION: SHH 0x108e2470 // FUNCTION: SHH 0x108e24d0 // FUNCTION: SHH 0x108e24f0 // FUNCTION: SHH 0x108e2520 // FUNCTION: SHH360 0x82c7d038 // FUNCTION: SHH360 0x82c75dc8 // FUNCTION: SHH360 0x82c787c0 // FUNCTION: SHH360 0x82c75de8 // FUNCTION: SHH360 0x82c75df0 // FUNCTION: SHH360 0x82c75e10 // FUNCTION: SHH360 0x82c7d0a0
SCRIPT_SEQUENCE(seq_AL_C_S_HeadTiltBobbleVar, char_script_Alex, "AL_C_S_HeadTiltBobbleVar", sq_idx_AL_C_S_HeadTiltBobbleVar) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadTiltBobbleVar) m_animName = "alx_lln_cas_subt_hdtiltbble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadTiltBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadTiltBobbleVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadTiltBobbleVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadTiltBobbleVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadTiltBobbleVar) short sq_idx_AL_C_S_HeadTiltHold; // FUNCTION: SHH 0x108e2550 // FUNCTION: SHH 0x108e25a0 // FUNCTION: SHH 0x108e25d0 // FUNCTION: SHH 0x108e2630 // FUNCTION: SHH 0x108e2650 // FUNCTION: SHH 0x108e2680 // FUNCTION: SHH360 0x82c7d0f0 // FUNCTION: SHH360 0x82c75e18 // FUNCTION: SHH360 0x82c78830 // FUNCTION: SHH360 0x82c75e38 // FUNCTION: SHH360 0x82c75e40 // FUNCTION: SHH360 0x82c75e60 // FUNCTION: SHH360 0x82c7d158
SCRIPT_SEQUENCE(seq_AL_C_S_HeadTiltHold, char_script_Alex, "AL_C_S_HeadTiltHold", sq_idx_AL_C_S_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadTiltHold) m_animName = "alx_lln_cas_subt_hdtilthld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadTiltHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadTiltHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadTiltHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadTiltHold) short sq_idx_AL_C_S_LookHeadShake; // FUNCTION: SHH 0x108e26b0 // FUNCTION: SHH 0x108e2700 // FUNCTION: SHH 0x108e2730 // FUNCTION: SHH 0x108e2790 // FUNCTION: SHH 0x108e27b0 // FUNCTION: SHH 0x108e27e0 // FUNCTION: SHH360 0x82c7d1a8 // FUNCTION: SHH360 0x82c75e68 // FUNCTION: SHH360 0x82c788a0 // FUNCTION: SHH360 0x82c75e88 // FUNCTION: SHH360 0x82c75e90 // FUNCTION: SHH360 0x82c75eb0 // FUNCTION: SHH360 0x82c7d210
SCRIPT_SEQUENCE(seq_AL_C_S_LookHeadShake, char_script_Alex, "AL_C_S_LookHeadShake", sq_idx_AL_C_S_LookHeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_LookHeadShake) m_animName = "alx_lln_cas_subt_lklhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_LookHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_LookHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_LookHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_LookHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_LookHeadShake) short sq_idx_AL_C_S_PalmOut; // FUNCTION: SHH 0x108e2810 // FUNCTION: SHH 0x108e2860 // FUNCTION: SHH 0x108e2890 // FUNCTION: SHH 0x108e28f0 // FUNCTION: SHH 0x108e2910 // FUNCTION: SHH 0x108e2940 // FUNCTION: SHH360 0x82c7d260 // FUNCTION: SHH360 0x82c75eb8 // FUNCTION: SHH360 0x82c78910 // FUNCTION: SHH360 0x82c75ed8 // FUNCTION: SHH360 0x82c75ee0 // FUNCTION: SHH360 0x82c75f00 // FUNCTION: SHH360 0x82c7d2c8
SCRIPT_SEQUENCE(seq_AL_C_S_PalmOut, char_script_Alex, "AL_C_S_PalmOut", sq_idx_AL_C_S_PalmOut) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_PalmOut) m_animName = "alx_lln_cas_subt_palmout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_PalmOut) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_PalmOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_PalmOut) short sq_idx_AL_C_S_PalmsOut; // FUNCTION: SHH 0x108e2970 // FUNCTION: SHH 0x108e29c0 // FUNCTION: SHH 0x108e29f0 // FUNCTION: SHH 0x108e2a50 // FUNCTION: SHH 0x108e2a70 // FUNCTION: SHH 0x108e2aa0 // FUNCTION: SHH360 0x82c7d318 // FUNCTION: SHH360 0x82c75f08 // FUNCTION: SHH360 0x82c78980 // FUNCTION: SHH360 0x82c75f28 // FUNCTION: SHH360 0x82c75f30 // FUNCTION: SHH360 0x82c75f50 // FUNCTION: SHH360 0x82c7d380
SCRIPT_SEQUENCE(seq_AL_C_S_PalmsOut, char_script_Alex, "AL_C_S_PalmsOut", sq_idx_AL_C_S_PalmsOut) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_PalmsOut) m_animName = "alx_lln_cas_subt_palmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_PalmsOut) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmsOut, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmsOut, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_PalmsOut, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_PalmsOut) short sq_idx_AL_C_S_PalmsOutLeanBack; // FUNCTION: SHH 0x108e2ad0 // FUNCTION: SHH 0x108e2b20 // FUNCTION: SHH 0x108e2b50 // FUNCTION: SHH 0x108e2bb0 // FUNCTION: SHH 0x108e2bd0 // FUNCTION: SHH 0x108e2c00 // FUNCTION: SHH360 0x82c7d3d0 // FUNCTION: SHH360 0x82c75f58 // FUNCTION: SHH360 0x82c789f0 // FUNCTION: SHH360 0x82c75f78 // FUNCTION: SHH360 0x82c75f80 // FUNCTION: SHH360 0x82c75fa0 // FUNCTION: SHH360 0x82c7d438
SCRIPT_SEQUENCE(seq_AL_C_S_PalmsOutLeanBack, char_script_Alex, "AL_C_S_PalmsOutLeanBack", sq_idx_AL_C_S_PalmsOutLeanBack) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_PalmsOutLeanBack) m_animName = "alx_lln_cas_subt_palmsoutlnbckhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_PalmsOutLeanBack) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmsOutLeanBack, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmsOutLeanBack, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_PalmsOutLeanBack, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_PalmsOutLeanBack) short sq_idx_AL_C_S_PalmsShrug; // FUNCTION: SHH 0x108e2c30 // FUNCTION: SHH 0x108e2c80 // FUNCTION: SHH 0x108e2cb0 // FUNCTION: SHH 0x108e2d10 // FUNCTION: SHH 0x108e2d30 // FUNCTION: SHH 0x108e2d60 // FUNCTION: SHH360 0x82c7d488 // FUNCTION: SHH360 0x82c75fa8 // FUNCTION: SHH360 0x82c78a60 // FUNCTION: SHH360 0x82c75fc8 // FUNCTION: SHH360 0x82c75fd0 // FUNCTION: SHH360 0x82c75ff0 // FUNCTION: SHH360 0x82c7d4f0
SCRIPT_SEQUENCE(seq_AL_C_S_PalmsShrug, char_script_Alex, "AL_C_S_PalmsShrug", sq_idx_AL_C_S_PalmsShrug) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_PalmsShrug) m_animName = "alx_lln_cas_subt_palmsshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_PalmsShrug) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmsShrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_PalmsShrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_PalmsShrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_PalmsShrug) short sq_idx_AL_C_S_NodDownUp; // FUNCTION: SHH 0x108e2d90 // FUNCTION: SHH 0x108e2de0 // FUNCTION: SHH 0x108e2e10 // FUNCTION: SHH 0x108e2e70 // FUNCTION: SHH 0x108e2e90 // FUNCTION: SHH 0x108e2ec0 // FUNCTION: SHH360 0x82c7d540 // FUNCTION: SHH360 0x82c75ff8 // FUNCTION: SHH360 0x82c78ad0 // FUNCTION: SHH360 0x82c76018 // FUNCTION: SHH360 0x82c76020 // FUNCTION: SHH360 0x82c76040 // FUNCTION: SHH360 0x82c7d5a8
SCRIPT_SEQUENCE(seq_AL_C_S_NodDownUp, char_script_Alex, "AL_C_S_NodDownUp", sq_idx_AL_C_S_NodDownUp) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_NodDownUp) m_animName = "alx_lln_cas_subt_singhdnoddwnup"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_NodDownUp) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_NodDownUp, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_NodDownUp, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_NodDownUp, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_NodDownUp) short sq_idx_AL_C_S_NodDownUpVar; // FUNCTION: SHH 0x108e2ef0 // FUNCTION: SHH 0x108e2f40 // FUNCTION: SHH 0x108e2f70 // FUNCTION: SHH 0x108e2fd0 // FUNCTION: SHH 0x108e2ff0 // FUNCTION: SHH 0x108e3020 // FUNCTION: SHH360 0x82c7d5f8 // FUNCTION: SHH360 0x82c76048 // FUNCTION: SHH360 0x82c78b40 // FUNCTION: SHH360 0x82c76068 // FUNCTION: SHH360 0x82c76070 // FUNCTION: SHH360 0x82c76090 // FUNCTION: SHH360 0x82c7d660
SCRIPT_SEQUENCE(seq_AL_C_S_NodDownUpVar, char_script_Alex, "AL_C_S_NodDownUpVar", sq_idx_AL_C_S_NodDownUpVar) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_NodDownUpVar) m_animName = "alx_lln_cas_subt_singhdnoddwnup1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_NodDownUpVar) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_NodDownUpVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_NodDownUpVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_NodDownUpVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_NodDownUpVar) short sq_idx_AL_C_S_NodUpDown; // FUNCTION: SHH 0x108e3050 // FUNCTION: SHH 0x108e30a0 // FUNCTION: SHH 0x108e30d0 // FUNCTION: SHH 0x108e3130 // FUNCTION: SHH 0x108e3150 // FUNCTION: SHH 0x108e3180 // FUNCTION: SHH360 0x82c7d6b0 // FUNCTION: SHH360 0x82c76098 // FUNCTION: SHH360 0x82c78bb0 // FUNCTION: SHH360 0x82c760b8 // FUNCTION: SHH360 0x82c760c0 // FUNCTION: SHH360 0x82c760e0 // FUNCTION: SHH360 0x82c7d718
SCRIPT_SEQUENCE(seq_AL_C_S_NodUpDown, char_script_Alex, "AL_C_S_NodUpDown", sq_idx_AL_C_S_NodUpDown) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_NodUpDown) m_animName = "alx_lln_cas_subt_singhdnodupdwn"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_NodUpDown) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_NodUpDown, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_NodUpDown, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_NodUpDown, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_NodUpDown) short sq_idx_AL_C_S_SingleHeadShake; // FUNCTION: SHH 0x108e31b0 // FUNCTION: SHH 0x108e3200 // FUNCTION: SHH 0x108e3230 // FUNCTION: SHH 0x108e3290 // FUNCTION: SHH 0x108e32b0 // FUNCTION: SHH 0x108e32e0 // FUNCTION: SHH360 0x82c7d768 // FUNCTION: SHH360 0x82c760e8 // FUNCTION: SHH360 0x82c78c20 // FUNCTION: SHH360 0x82c76108 // FUNCTION: SHH360 0x82c76110 // FUNCTION: SHH360 0x82c76130 // FUNCTION: SHH360 0x82c7d7d0
SCRIPT_SEQUENCE(seq_AL_C_S_SingleHeadShake, char_script_Alex, "AL_C_S_SingleHeadShake", sq_idx_AL_C_S_SingleHeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_SingleHeadShake) m_animName = "alx_lln_cas_subt_singhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_SingleHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_SingleHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_SingleHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_SingleHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_SingleHeadShake) short sq_idx_AL_B_M_ArmsShrugHeadBobble; // FUNCTION: SHH 0x108e3310 // FUNCTION: SHH 0x108e3360 // FUNCTION: SHH 0x108e3390 // FUNCTION: SHH 0x108e33f0 // FUNCTION: SHH 0x108e3410 // FUNCTION: SHH 0x108e3440 // FUNCTION: SHH360 0x82c7d820 // FUNCTION: SHH360 0x82c76138 // FUNCTION: SHH360 0x82c78c90 // FUNCTION: SHH360 0x82c76158 // FUNCTION: SHH360 0x82c76160 // FUNCTION: SHH360 0x82c76180 // FUNCTION: SHH360 0x82c7d888
SCRIPT_SEQUENCE(seq_AL_B_M_ArmsShrugHeadBobble, char_script_Alex, "AL_B_M_ArmsShrugHeadBobble", sq_idx_AL_B_M_ArmsShrugHeadBobble) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_ArmsShrugHeadBobble) m_animName = "alx_lln_reg_medm_armsshrghdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_ArmsShrugHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_ArmsShrugHeadBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_ArmsShrugHeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_ArmsShrugHeadBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_ArmsShrugHeadBobble) short sq_idx_AL_B_M_LookAround; // FUNCTION: SHH 0x108e3470 // FUNCTION: SHH 0x108e34c0 // FUNCTION: SHH 0x108e34f0 // FUNCTION: SHH 0x108e3550 // FUNCTION: SHH 0x108e3570 // FUNCTION: SHH 0x108e35a0 // FUNCTION: SHH360 0x82c7d8d8 // FUNCTION: SHH360 0x82c76188 // FUNCTION: SHH360 0x82c78d00 // FUNCTION: SHH360 0x82c761a8 // FUNCTION: SHH360 0x82c761b0 // FUNCTION: SHH360 0x82c761d0 // FUNCTION: SHH360 0x82c7d940
SCRIPT_SEQUENCE(seq_AL_B_M_LookAround, char_script_Alex, "AL_B_M_LookAround", sq_idx_AL_B_M_LookAround) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_LookAround) m_animName = "alx_lln_reg_medm_lkarnd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_LookAround) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_LookAround, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_LookAround, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_LookAround, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_LookAround) short sq_idx_AL_B_M_LookAroundShrug; // FUNCTION: SHH 0x108e35d0 // FUNCTION: SHH 0x108e3620 // FUNCTION: SHH 0x108e3650 // FUNCTION: SHH 0x108e36b0 // FUNCTION: SHH 0x108e36d0 // FUNCTION: SHH 0x108e3700 // FUNCTION: SHH360 0x82c7d990 // FUNCTION: SHH360 0x82c761d8 // FUNCTION: SHH360 0x82c78d70 // FUNCTION: SHH360 0x82c761f8 // FUNCTION: SHH360 0x82c76200 // FUNCTION: SHH360 0x82c76220 // FUNCTION: SHH360 0x82c7d9f8
SCRIPT_SEQUENCE(seq_AL_B_M_LookAroundShrug, char_script_Alex, "AL_B_M_LookAroundShrug", sq_idx_AL_B_M_LookAroundShrug) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_LookAroundShrug) m_animName = "alx_lln_reg_medm_lkarndshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_LookAroundShrug) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_LookAroundShrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_LookAroundShrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_LookAroundShrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_LookAroundShrug) short sq_idx_AL_B_M_LookL_Shrug_LookR; // FUNCTION: SHH 0x108e3730 // FUNCTION: SHH 0x108e3780 // FUNCTION: SHH 0x108e37b0 // FUNCTION: SHH 0x108e3810 // FUNCTION: SHH 0x108e3830 // FUNCTION: SHH 0x108e3860 // FUNCTION: SHH360 0x82c7da48 // FUNCTION: SHH360 0x82c76228 // FUNCTION: SHH360 0x82c78de0 // FUNCTION: SHH360 0x82c76248 // FUNCTION: SHH360 0x82c76250 // FUNCTION: SHH360 0x82c76270 // FUNCTION: SHH360 0x82c7dab0
SCRIPT_SEQUENCE(seq_AL_B_M_LookL_Shrug_LookR, char_script_Alex, "AL_B_M_LookL_Shrug_LookR", sq_idx_AL_B_M_LookL_Shrug_LookR) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_LookL_Shrug_LookR) m_animName = "alx_lln_reg_medm_lklshrglkr"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_LookL_Shrug_LookR) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_LookL_Shrug_LookR, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_LookL_Shrug_LookR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_LookL_Shrug_LookR, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_LookL_Shrug_LookR) short sq_idx_AL_B_M_PalmsOutHeadBobble; // FUNCTION: SHH 0x108e3890 // FUNCTION: SHH 0x108e38e0 // FUNCTION: SHH 0x108e3910 // FUNCTION: SHH 0x108e3970 // FUNCTION: SHH 0x108e3990 // FUNCTION: SHH 0x108e39c0 // FUNCTION: SHH360 0x82c7db00 // FUNCTION: SHH360 0x82c76278 // FUNCTION: SHH360 0x82c78e50 // FUNCTION: SHH360 0x82c76298 // FUNCTION: SHH360 0x82c762a0 // FUNCTION: SHH360 0x82c762c0 // FUNCTION: SHH360 0x82c7db68
SCRIPT_SEQUENCE(seq_AL_B_M_PalmsOutHeadBobble, char_script_Alex, "AL_B_M_PalmsOutHeadBobble", sq_idx_AL_B_M_PalmsOutHeadBobble) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_PalmsOutHeadBobble) m_animName = "alx_lln_reg_medm_palmsout_hdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_PalmsOutHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_PalmsOutHeadBobble, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_PalmsOutHeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_PalmsOutHeadBobble, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_PalmsOutHeadBobble) short sq_idx_AL_B_M_PalmsOutLeanIn; // FUNCTION: SHH 0x108e39f0 // FUNCTION: SHH 0x108e3a40 // FUNCTION: SHH 0x108e3a70 // FUNCTION: SHH 0x108e3ad0 // FUNCTION: SHH 0x108e3af0 // FUNCTION: SHH 0x108e3b20 // FUNCTION: SHH360 0x82c7dbb8 // FUNCTION: SHH360 0x82c762c8 // FUNCTION: SHH360 0x82c78ec0 // FUNCTION: SHH360 0x82c762e8 // FUNCTION: SHH360 0x82c762f0 // FUNCTION: SHH360 0x82c76310 // FUNCTION: SHH360 0x82c7dc20
SCRIPT_SEQUENCE(seq_AL_B_M_PalmsOutLeanIn, char_script_Alex, "AL_B_M_PalmsOutLeanIn", sq_idx_AL_B_M_PalmsOutLeanIn) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_PalmsOutLeanIn) m_animName = "alx_lln_reg_medm_palmsoutleanin"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_PalmsOutLeanIn) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_PalmsOutLeanIn, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_PalmsOutLeanIn, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_PalmsOutLeanIn, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_PalmsOutLeanIn) short sq_idx_AL_B_M_PalmsUpHeadShake; // FUNCTION: SHH 0x108e3b50 // FUNCTION: SHH 0x108e3ba0 // FUNCTION: SHH 0x108e3bd0 // FUNCTION: SHH 0x108e3c30 // FUNCTION: SHH 0x108e3c50 // FUNCTION: SHH 0x108e3c80 // FUNCTION: SHH360 0x82c7dc70 // FUNCTION: SHH360 0x82c76318 // FUNCTION: SHH360 0x82c78f30 // FUNCTION: SHH360 0x82c76338 // FUNCTION: SHH360 0x82c76340 // FUNCTION: SHH360 0x82c76360 // FUNCTION: SHH360 0x82c7dcd8
SCRIPT_SEQUENCE(seq_AL_B_M_PalmsUpHeadShake, char_script_Alex, "AL_B_M_PalmsUpHeadShake", sq_idx_AL_B_M_PalmsUpHeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_PalmsUpHeadShake) m_animName = "alx_lln_reg_medm_palmsuphdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_PalmsUpHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_PalmsUpHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_PalmsUpHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_PalmsUpHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_PalmsUpHeadShake) short sq_idx_AL_B_M_ShoulderShrugHeadShake; // FUNCTION: SHH 0x108e3cb0 // FUNCTION: SHH 0x108e3d00 // FUNCTION: SHH 0x108e3d30 // FUNCTION: SHH 0x108e3d90 // FUNCTION: SHH 0x108e3db0 // FUNCTION: SHH 0x108e3de0 // FUNCTION: SHH360 0x82c7dd28 // FUNCTION: SHH360 0x82c76368 // FUNCTION: SHH360 0x82c78fa0 // FUNCTION: SHH360 0x82c76388 // FUNCTION: SHH360 0x82c76390 // FUNCTION: SHH360 0x82c763b0 // FUNCTION: SHH360 0x82c7dd90
SCRIPT_SEQUENCE(seq_AL_B_M_ShoulderShrugHeadShake, char_script_Alex, "AL_B_M_ShoulderShrugHeadShake", sq_idx_AL_B_M_ShoulderShrugHeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_ShoulderShrugHeadShake) m_animName = "alx_lln_reg_medm_shldrshrghdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_ShoulderShrugHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_ShoulderShrugHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_ShoulderShrugHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_ShoulderShrugHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_ShoulderShrugHeadShake) short sq_idx_AL_B_M_Shrug; // FUNCTION: SHH 0x108e3e10 // FUNCTION: SHH 0x108e3e60 // FUNCTION: SHH 0x108e3e90 // FUNCTION: SHH 0x108e3ef0 // FUNCTION: SHH 0x108e3f10 // FUNCTION: SHH 0x108e3f40 // FUNCTION: SHH360 0x82c7dde0 // FUNCTION: SHH360 0x82c763b8 // FUNCTION: SHH360 0x82c79010 // FUNCTION: SHH360 0x82c763d8 // FUNCTION: SHH360 0x82c763e0 // FUNCTION: SHH360 0x82c76400 // FUNCTION: SHH360 0x82c7de48
SCRIPT_SEQUENCE(seq_AL_B_M_Shrug, char_script_Alex, "AL_B_M_Shrug", sq_idx_AL_B_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_Shrug) m_animName = "alx_lln_reg_medm_shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_Shrug, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_Shrug, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_Shrug, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_Shrug) short sq_idx_AL_B_M_ShrugLookDownHeadShake; // FUNCTION: SHH 0x108e3f70 // FUNCTION: SHH 0x108e3fc0 // FUNCTION: SHH 0x108e3ff0 // FUNCTION: SHH 0x108e4050 // FUNCTION: SHH 0x108e4070 // FUNCTION: SHH 0x108e40a0 // FUNCTION: SHH360 0x82c7de98 // FUNCTION: SHH360 0x82c76408 // FUNCTION: SHH360 0x82c79080 // FUNCTION: SHH360 0x82c76428 // FUNCTION: SHH360 0x82c76430 // FUNCTION: SHH360 0x82c76450 // FUNCTION: SHH360 0x82c7df00
SCRIPT_SEQUENCE(seq_AL_B_M_ShrugLookDownHeadShake, char_script_Alex, "AL_B_M_ShrugLookDownHeadShake", sq_idx_AL_B_M_ShrugLookDownHeadShake) SCRIPT_SEQUENCE_INIT(seq_AL_B_M_ShrugLookDownHeadShake) m_animName = "alx_lln_reg_medm_shrglkdwnhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_M_ShrugLookDownHeadShake) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_ShrugLookDownHeadShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_M_ShrugLookDownHeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_M_ShrugLookDownHeadShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_M_ShrugLookDownHeadShake) short sq_idx_AL_B_S_LeanBack; // FUNCTION: SHH 0x108e40d0 // FUNCTION: SHH 0x108e4120 // FUNCTION: SHH 0x108e4150 // FUNCTION: SHH 0x108e41b0 // FUNCTION: SHH 0x108e41d0 // FUNCTION: SHH 0x108e4200 // FUNCTION: SHH360 0x82c7df50 // FUNCTION: SHH360 0x82c76458 // FUNCTION: SHH360 0x82c790f0 // FUNCTION: SHH360 0x82c76478 // FUNCTION: SHH360 0x82c76480 // FUNCTION: SHH360 0x82c764a0 // FUNCTION: SHH360 0x82c7dfb8
SCRIPT_SEQUENCE(seq_AL_B_S_LeanBack, char_script_Alex, "AL_B_S_LeanBack", sq_idx_AL_B_S_LeanBack) SCRIPT_SEQUENCE_INIT(seq_AL_B_S_LeanBack) m_animName = "alx_lln_reg_subt_leanbck"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_S_LeanBack) SCRIPT_SEQUENCE_EVENT(seq_AL_B_S_LeanBack, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_S_LeanBack, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_S_LeanBack, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_S_LeanBack) short sq_idx_AL_B_S_LeanBackVar; // FUNCTION: SHH 0x108e4230 // FUNCTION: SHH 0x108e4280 // FUNCTION: SHH 0x108e42b0 // FUNCTION: SHH 0x108e4310 // FUNCTION: SHH 0x108e4330 // FUNCTION: SHH 0x108e4360 // FUNCTION: SHH360 0x82c7e008 // FUNCTION: SHH360 0x82c764a8 // FUNCTION: SHH360 0x82c79160 // FUNCTION: SHH360 0x82c764c8 // FUNCTION: SHH360 0x82c764d0 // FUNCTION: SHH360 0x82c764f0 // FUNCTION: SHH360 0x82c7e070
SCRIPT_SEQUENCE(seq_AL_B_S_LeanBackVar, char_script_Alex, "AL_B_S_LeanBackVar", sq_idx_AL_B_S_LeanBackVar) SCRIPT_SEQUENCE_INIT(seq_AL_B_S_LeanBackVar) m_animName = "alx_lln_reg_subt_leanbck1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_B_S_LeanBackVar) SCRIPT_SEQUENCE_EVENT(seq_AL_B_S_LeanBackVar, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_B_S_LeanBackVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_B_S_LeanBackVar, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_B_S_LeanBackVar) short sq_idx_AL_C_S_HeadDownHold; // FUNCTION: SHH 0x108e4390 // FUNCTION: SHH 0x108e43e0 // FUNCTION: SHH 0x108e4410 // FUNCTION: SHH 0x108e4470 // FUNCTION: SHH 0x108e4490 // FUNCTION: SHH 0x108e44c0 // FUNCTION: SHH360 0x82c7e0c0 // FUNCTION: SHH360 0x82c764f8 // FUNCTION: SHH360 0x82c791d0 // FUNCTION: SHH360 0x82c76518 // FUNCTION: SHH360 0x82c76520 // FUNCTION: SHH360 0x82c76540 // FUNCTION: SHH360 0x82c7e128
SCRIPT_SEQUENCE(seq_AL_C_S_HeadDownHold, char_script_Alex, "AL_C_S_HeadDownHold", sq_idx_AL_C_S_HeadDownHold) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadDownHold) m_animName = "alx_lln_cas_subt_hddwnhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadDownHold) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadDownHold, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadDownHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadDownHold, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadDownHold) short sq_idx_AL_C_S_HeadDownShake; // FUNCTION: SHH 0x108e44f0 // FUNCTION: SHH 0x108e4540 // FUNCTION: SHH 0x108e4570 // FUNCTION: SHH 0x108e45d0 // FUNCTION: SHH 0x108e45f0 // FUNCTION: SHH 0x108e4620 // FUNCTION: SHH360 0x82c7e178 // FUNCTION: SHH360 0x82c76548 // FUNCTION: SHH360 0x82c79240 // FUNCTION: SHH360 0x82c76568 // FUNCTION: SHH360 0x82c76570 // FUNCTION: SHH360 0x82c76590 // FUNCTION: SHH360 0x82c7e1e0
SCRIPT_SEQUENCE(seq_AL_C_S_HeadDownShake, char_script_Alex, "AL_C_S_HeadDownShake", sq_idx_AL_C_S_HeadDownShake) SCRIPT_SEQUENCE_INIT(seq_AL_C_S_HeadDownShake) m_animName = "alx_lln_cas_subt_hddwnshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AL_C_S_HeadDownShake) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadDownShake, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AL_C_S_HeadDownShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AL_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_AL_C_S_HeadDownShake, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_AL_C_S_HeadDownShake) // FUNCTION: SHH 0x108e4650 // FUNCTION: SHH 0x108e46a0 // FUNCTION: SHH 0x108e46d0 // FUNCTION: SHH 0x108e4730 // FUNCTION: SHH 0x108e4750 // FUNCTION: SHH 0x108e4780 // FUNCTION: SHH360 0x82c7e230 // FUNCTION: SHH360 0x82c76598 // FUNCTION: SHH360 0x82c792b0 // FUNCTION: SHH360 0x82c765b8 // FUNCTION: SHH360 0x82c765c0 // FUNCTION: SHH360 0x82c765e0 // FUNCTION: SHH360 0x82c7e298











short sq_idx_Alex_Radio_Idle;
SCRIPT_SEQUENCE(seq_Alex_Radio_Idle, char_script_Alex, "Alex_Radio_Idle", sq_idx_Alex_Radio_Idle) // FUNCTION: SHH 0x108e47b0 // FUNCTION: SHH360 0x82c7e2e8

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_Idle) // FUNCTION: SHH 0x108e4800 // FUNCTION: SHH360 0x82c79320
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "alx_radio_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_Idle) // FUNCTION: SHH 0x108e4830 // FUNCTION: SHH360 0x82c79348

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_Idle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e48b0 // FUNCTION: SHH360 0x82c765e8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_Idle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e48d0 // FUNCTION: SHH360 0x82c765f0
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_Idle, char_script_Alex) // FUNCTION: SHH 0x108e48f0 // FUNCTION: SHH360 0x82c765f8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_Idle) // FUNCTION: SHH360 0x82c7e350




short sq_idx_Alex_Trans_To_Radio;
SCRIPT_SEQUENCE(seq_Alex_Trans_To_Radio, char_script_Alex, "Alex_Trans_To_Radio", sq_idx_Alex_Trans_To_Radio) // FUNCTION: SHH 0x108e4920 // FUNCTION: SHH360 0x82c7e3a0

SCRIPT_SEQUENCE_INIT(seq_Alex_Trans_To_Radio) // FUNCTION: SHH 0x108e4970 // FUNCTION: SHH360 0x82c793f0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_transtoradio";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Trans_To_Radio) // FUNCTION: SHH 0x108e49a0 // FUNCTION: SHH360 0x82c79410
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Trans_To_Radio, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e4a40 // FUNCTION: SHH360 0x82c76600
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Trans_To_Radio, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e4a60 // FUNCTION: SHH360 0x82c76608


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Trans_To_Radio, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e4a90 // FUNCTION: SHH360 0x82c76628
SCRIPT_SEQUENCE_TICK(seq_Alex_Trans_To_Radio, char_script_Alex) // FUNCTION: SHH 0x108e4ab0 // FUNCTION: SHH360 0x82c76630

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Trans_To_Radio) // FUNCTION: SHH360 0x82c7e408



short sq_idx_Alex_Trans_From_Radio;
SCRIPT_SEQUENCE(seq_Alex_Trans_From_Radio, char_script_Alex, "Alex_Trans_From_Radio", sq_idx_Alex_Trans_From_Radio) // FUNCTION: SHH 0x108e4ae0 // FUNCTION: SHH360 0x82c7e458

SCRIPT_SEQUENCE_INIT(seq_Alex_Trans_From_Radio) // FUNCTION: SHH 0x108e4b30 // FUNCTION: SHH360 0x82c794d0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_transfromradio";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Trans_From_Radio) // FUNCTION: SHH 0x108e4b60 // FUNCTION: SHH360 0x82c794f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Trans_From_Radio, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e4c00 // FUNCTION: SHH360 0x82c76638
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Trans_From_Radio, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108e4c20 // FUNCTION: SHH360 0x82c76640



	SCRIPT_SEQUENCE_EVENT(seq_Alex_Trans_From_Radio, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e4c50 // FUNCTION: SHH360 0x82c76650
SCRIPT_SEQUENCE_TICK(seq_Alex_Trans_From_Radio, char_script_Alex) // FUNCTION: SHH 0x108e4c70 // FUNCTION: SHH360 0x82c76658

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Trans_From_Radio) // FUNCTION: SHH360 0x82c7e4c0



short sq_idx_Alex_Radio_HeadBobble;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadBobble, char_script_Alex, "Alex_Radio_HeadBobble", sq_idx_Alex_Radio_HeadBobble) // FUNCTION: SHH 0x108e4ca0 // FUNCTION: SHH360 0x82c7e510

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadBobble) // FUNCTION: SHH 0x108e4cf0 // FUNCTION: SHH360 0x82c795b0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_hdbble1";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadBobble) // FUNCTION: SHH 0x108e4d20 // FUNCTION: SHH360 0x82c795d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadBobble, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e4dc0 // FUNCTION: SHH360 0x82c76660
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e4de0 // FUNCTION: SHH360 0x82c76668


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadBobble, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e4e10 // FUNCTION: SHH360 0x82c76688
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadBobble, char_script_Alex) // FUNCTION: SHH 0x108e4e30 // FUNCTION: SHH360 0x82c76690

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadBobble) // FUNCTION: SHH360 0x82c7e578



short sq_idx_Alex_Radio_HeadShake;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadShake, char_script_Alex, "Alex_Radio_HeadShake", sq_idx_Alex_Radio_HeadShake) // FUNCTION: SHH 0x108e4e60 // FUNCTION: SHH360 0x82c7e5c8

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadShake) // FUNCTION: SHH 0x108e4eb0 // FUNCTION: SHH360 0x82c79690
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_hdshke";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadShake) // FUNCTION: SHH 0x108e4ee0 // FUNCTION: SHH360 0x82c796b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadShake, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e4f80 // FUNCTION: SHH360 0x82c76698
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e4fa0 // FUNCTION: SHH360 0x82c766a0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadShake, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e4fd0 // FUNCTION: SHH360 0x82c766c0
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadShake, char_script_Alex) // FUNCTION: SHH 0x108e4ff0 // FUNCTION: SHH360 0x82c766c8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadShake) // FUNCTION: SHH360 0x82c7e630



short sq_idx_Alex_Radio_HeadTiltBobble;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadTiltBobble, char_script_Alex, "Alex_Radio_HeadTiltBobble", sq_idx_Alex_Radio_HeadTiltBobble) // FUNCTION: SHH 0x108e5020 // FUNCTION: SHH360 0x82c7e680

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadTiltBobble) // FUNCTION: SHH 0x108e5070 // FUNCTION: SHH360 0x82c79770
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_hdtiltbbl";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadTiltBobble) // FUNCTION: SHH 0x108e50a0 // FUNCTION: SHH360 0x82c79790
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltBobble, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5140 // FUNCTION: SHH360 0x82c766d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltBobble, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5160 // FUNCTION: SHH360 0x82c766d8


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltBobble, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5190 // FUNCTION: SHH360 0x82c766f8
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadTiltBobble, char_script_Alex) // FUNCTION: SHH 0x108e51b0 // FUNCTION: SHH360 0x82c76700

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadTiltBobble) // FUNCTION: SHH360 0x82c7e6e8



short sq_idx_Alex_Radio_HeadTiltBobbleVar;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadTiltBobbleVar, char_script_Alex, "Alex_Radio_HeadTiltBobbleVar", sq_idx_Alex_Radio_HeadTiltBobbleVar) // FUNCTION: SHH 0x108e51e0 // FUNCTION: SHH360 0x82c7e738

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadTiltBobbleVar) // FUNCTION: SHH 0x108e5230 // FUNCTION: SHH360 0x82c79850
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_hdtiltbble1";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadTiltBobbleVar) // FUNCTION: SHH 0x108e5260 // FUNCTION: SHH360 0x82c79870
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltBobbleVar, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5300 // FUNCTION: SHH360 0x82c76708
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltBobbleVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5320 // FUNCTION: SHH360 0x82c76710


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltBobbleVar, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5350 // FUNCTION: SHH360 0x82c76730
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadTiltBobbleVar, char_script_Alex) // FUNCTION: SHH 0x108e5370 // FUNCTION: SHH360 0x82c76738

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadTiltBobbleVar) // FUNCTION: SHH360 0x82c7e7a0



short sq_idx_Alex_Radio_HeadTiltHold;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadTiltHold, char_script_Alex, "Alex_Radio_HeadTiltHold", sq_idx_Alex_Radio_HeadTiltHold) // FUNCTION: SHH 0x108e53a0 // FUNCTION: SHH360 0x82c7e7f0

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadTiltHold) // FUNCTION: SHH 0x108e53f0 // FUNCTION: SHH360 0x82c79930
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_hdtilthld";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadTiltHold) // FUNCTION: SHH 0x108e5420 // FUNCTION: SHH360 0x82c79950
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltHold, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e54c0 // FUNCTION: SHH360 0x82c76740
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltHold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e54e0 // FUNCTION: SHH360 0x82c76748


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltHold, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5510 // FUNCTION: SHH360 0x82c76768
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadTiltHold, char_script_Alex) // FUNCTION: SHH 0x108e5530 // FUNCTION: SHH360 0x82c76770

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadTiltHold) // FUNCTION: SHH360 0x82c7e858



short sq_idx_Alex_Radio_HeadTiltR_Hold;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadTiltR_Hold, char_script_Alex, "Alex_Radio_HeadTiltR_Hold", sq_idx_Alex_Radio_HeadTiltR_Hold) // FUNCTION: SHH 0x108e5560 // FUNCTION: SHH360 0x82c7e8a8

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadTiltR_Hold) // FUNCTION: SHH 0x108e55b0 // FUNCTION: SHH360 0x82c79a10
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_hdtiltrhld";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadTiltR_Hold) // FUNCTION: SHH 0x108e55e0 // FUNCTION: SHH360 0x82c79a30
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltR_Hold, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5680 // FUNCTION: SHH360 0x82c76778
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltR_Hold, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e56a0 // FUNCTION: SHH360 0x82c76780


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadTiltR_Hold, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e56d0 // FUNCTION: SHH360 0x82c767a0
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadTiltR_Hold, char_script_Alex) // FUNCTION: SHH 0x108e56f0 // FUNCTION: SHH360 0x82c767a8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadTiltR_Hold) // FUNCTION: SHH360 0x82c7e910



short sq_idx_Alex_Radio_LookAround;
SCRIPT_SEQUENCE(seq_Alex_Radio_LookAround, char_script_Alex, "Alex_Radio_LookAround", sq_idx_Alex_Radio_LookAround) // FUNCTION: SHH 0x108e5720 // FUNCTION: SHH360 0x82c7e960

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_LookAround) // FUNCTION: SHH 0x108e5770 // FUNCTION: SHH360 0x82c79af0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_lkarnd";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_LookAround) // FUNCTION: SHH 0x108e57a0 // FUNCTION: SHH360 0x82c79b10
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_LookAround, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5840 // FUNCTION: SHH360 0x82c767b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_LookAround, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5860 // FUNCTION: SHH360 0x82c767b8


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_LookAround, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5890 // FUNCTION: SHH360 0x82c767d8
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_LookAround, char_script_Alex) // FUNCTION: SHH 0x108e58b0 // FUNCTION: SHH360 0x82c767e0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_LookAround) // FUNCTION: SHH360 0x82c7e9c8



short sq_idx_Alex_Radio_LookL_HeadShake;
SCRIPT_SEQUENCE(seq_Alex_Radio_LookL_HeadShake, char_script_Alex, "Alex_Radio_LookL_HeadShake", sq_idx_Alex_Radio_LookL_HeadShake) // FUNCTION: SHH 0x108e58e0 // FUNCTION: SHH360 0x82c7ea18

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_LookL_HeadShake) // FUNCTION: SHH 0x108e5930 // FUNCTION: SHH360 0x82c79bd0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_lklhdshke";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_LookL_HeadShake) // FUNCTION: SHH 0x108e5960 // FUNCTION: SHH360 0x82c79bf0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_LookL_HeadShake, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5a00 // FUNCTION: SHH360 0x82c767e8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_LookL_HeadShake, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5a20 // FUNCTION: SHH360 0x82c767f0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_LookL_HeadShake, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5a50 // FUNCTION: SHH360 0x82c76810
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_LookL_HeadShake, char_script_Alex) // FUNCTION: SHH 0x108e5a70 // FUNCTION: SHH360 0x82c76818

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_LookL_HeadShake) // FUNCTION: SHH360 0x82c7ea80



short sq_idx_Alex_Radio_HeadNodDownUp;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadNodDownUp, char_script_Alex, "Alex_Radio_HeadNodDownUp", sq_idx_Alex_Radio_HeadNodDownUp) // FUNCTION: SHH 0x108e5aa0 // FUNCTION: SHH360 0x82c7ead0

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadNodDownUp) // FUNCTION: SHH 0x108e5af0 // FUNCTION: SHH360 0x82c79cb0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_singhdnoddwnup";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadNodDownUp) // FUNCTION: SHH 0x108e5b20 // FUNCTION: SHH360 0x82c79cd0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodDownUp, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5bc0 // FUNCTION: SHH360 0x82c76820
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodDownUp, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5be0 // FUNCTION: SHH360 0x82c76828


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodDownUp, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5c10 // FUNCTION: SHH360 0x82c76848
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadNodDownUp, char_script_Alex) // FUNCTION: SHH 0x108e5c30 // FUNCTION: SHH360 0x82c76850

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadNodDownUp) // FUNCTION: SHH360 0x82c7eb38



short sq_idx_Alex_Radio_HeadNodDownUpVar;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadNodDownUpVar, char_script_Alex, "Alex_Radio_HeadNodDownUpVar", sq_idx_Alex_Radio_HeadNodDownUpVar) // FUNCTION: SHH 0x108e5c60 // FUNCTION: SHH360 0x82c7eb88

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadNodDownUpVar) // FUNCTION: SHH 0x108e5cb0 // FUNCTION: SHH360 0x82c79d90
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_singhdnoddwnup1";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadNodDownUpVar) // FUNCTION: SHH 0x108e5ce0 // FUNCTION: SHH360 0x82c79db0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodDownUpVar, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5d80 // FUNCTION: SHH360 0x82c76858
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodDownUpVar, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5da0 // FUNCTION: SHH360 0x82c76860


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodDownUpVar, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5dd0 // FUNCTION: SHH360 0x82c76880
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadNodDownUpVar, char_script_Alex) // FUNCTION: SHH 0x108e5df0 // FUNCTION: SHH360 0x82c76888

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadNodDownUpVar) // FUNCTION: SHH360 0x82c7ebf0



short sq_idx_Alex_Radio_HeadNodUpDown;
SCRIPT_SEQUENCE(seq_Alex_Radio_HeadNodUpDown, char_script_Alex, "Alex_Radio_HeadNodUpDown", sq_idx_Alex_Radio_HeadNodUpDown) // FUNCTION: SHH 0x108e5e20 // FUNCTION: SHH360 0x82c7ec40

SCRIPT_SEQUENCE_INIT(seq_Alex_Radio_HeadNodUpDown) // FUNCTION: SHH 0x108e5e70 // FUNCTION: SHH360 0x82c79e70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_radio_singhdnodupdwn";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Radio_HeadNodUpDown) // FUNCTION: SHH 0x108e5ea0 // FUNCTION: SHH360 0x82c79e90
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodUpDown, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e5f40 // FUNCTION: SHH360 0x82c76890
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodUpDown, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Radio_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e5f60 // FUNCTION: SHH360 0x82c76898


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Radio_HeadNodUpDown, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e5f90 // FUNCTION: SHH360 0x82c768b8
SCRIPT_SEQUENCE_TICK(seq_Alex_Radio_HeadNodUpDown, char_script_Alex) // FUNCTION: SHH 0x108e5fb0 // FUNCTION: SHH360 0x82c768c0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Radio_HeadNodUpDown) // FUNCTION: SHH360 0x82c7eca8










short sq_idx_AR_Revolver_Pull_Out;
SCRIPT_SEQUENCE(seq_AR_Revolver_Pull_Out, char_script_Alex, "AR_Revolver_Pull_Out", sq_idx_AR_Revolver_Pull_Out) // FUNCTION: SHH 0x108e5fe0 // FUNCTION: SHH360 0x82c7ecf8

SCRIPT_SEQUENCE_INIT(seq_AR_Revolver_Pull_Out) // FUNCTION: SHH 0x108e6030 // FUNCTION: SHH360 0x82c768c8
	m_animName = "alx_rln_showgun_takeout";

SCRIPT_SEQUENCE_EVENTS(seq_AR_Revolver_Pull_Out) // FUNCTION: SHH 0x108e6050 // FUNCTION: SHH360 0x82c79f50
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Pull_Out, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e6190 // FUNCTION: SHH360 0x82c768d8
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Pull_Out, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Revolver_Display_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e61b0 // FUNCTION: SHH360 0x82c768e0


	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Pull_Out, char_script_Alex, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x108e61e0 // FUNCTION: SHH360 0x82c76900
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Pull_Out, char_script_Alex, TFrameRangeCondition condition(17, 17, 0), c.Inventory_EquipID(c.Weapon_GetID("M04_Revolver"), true, 0, true);) // FUNCTION: SHH 0x108e6200 // FUNCTION: SHH360 0x82c76908

	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Pull_Out, char_script_Alex, TFrameRangeCondition condition(18, -1, -1), ) // FUNCTION: SHH 0x108e6240 // FUNCTION: SHH360 0x82c76958
SCRIPT_SEQUENCE_TICK(seq_AR_Revolver_Pull_Out, char_script_Alex) // FUNCTION: SHH 0x108e6260 // FUNCTION: SHH360 0x82c76960

SCRIPT_SEQUENCE_INSTANCE(seq_AR_Revolver_Pull_Out) // FUNCTION: SHH360 0x82c7ed60



short sq_idx_AR_Revolver_Display_Idle;
SCRIPT_SEQUENCE(seq_AR_Revolver_Display_Idle, char_script_Alex, "AR_Revolver_Display_Idle", sq_idx_AR_Revolver_Display_Idle) // FUNCTION: SHH 0x108e6290 // FUNCTION: SHH360 0x82c7edb0

SCRIPT_SEQUENCE_INIT(seq_AR_Revolver_Display_Idle) // FUNCTION: SHH 0x108e62e0 // FUNCTION: SHH360 0x82c7a090
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "alx_rln_showgun_displayidle";

SCRIPT_SEQUENCE_EVENTS(seq_AR_Revolver_Display_Idle) // FUNCTION: SHH 0x108e6310 // FUNCTION: SHH360 0x82c7a0b0
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Display_Idle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e6390 // FUNCTION: SHH360 0x82c76968
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Display_Idle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e63b0 // FUNCTION: SHH360 0x82c76970
SCRIPT_SEQUENCE_TICK(seq_AR_Revolver_Display_Idle, char_script_Alex) // FUNCTION: SHH 0x108e63d0 // FUNCTION: SHH360 0x82c76978

SCRIPT_SEQUENCE_INSTANCE(seq_AR_Revolver_Display_Idle) // FUNCTION: SHH360 0x82c7ee18



short sq_idx_AR_Revolver_Put_Away;
SCRIPT_SEQUENCE(seq_AR_Revolver_Put_Away, char_script_Alex, "AR_Revolver_Put_Away", sq_idx_AR_Revolver_Put_Away) // FUNCTION: SHH 0x108e6400 // FUNCTION: SHH360 0x82c7ee68

SCRIPT_SEQUENCE_INIT(seq_AR_Revolver_Put_Away) // FUNCTION: SHH 0x108e6450 // FUNCTION: SHH360 0x82c76980
	m_animName = "alx_rln_showgun_putaway";

SCRIPT_SEQUENCE_EVENTS(seq_AR_Revolver_Put_Away) // FUNCTION: SHH 0x108e6470 // FUNCTION: SHH360 0x82c7a158
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Put_Away, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e65b0 // FUNCTION: SHH360 0x82c76990
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Put_Away, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AR_Idle, 0, 10, false);) // FUNCTION: SHH 0x108e65d0 // FUNCTION: SHH360 0x82c76998


	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Put_Away, char_script_Alex, TFrameRangeCondition condition(0, 41, -1), ) // FUNCTION: SHH 0x108e6600 // FUNCTION: SHH360 0x82c769b8
	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Put_Away, char_script_Alex, TFrameRangeCondition condition(42, 42, 0), c.Inventory_Pack(c.Weapon_GetID("M04_Revolver"), false);) // FUNCTION: SHH 0x108e6620 // FUNCTION: SHH360 0x82c769c0

	SCRIPT_SEQUENCE_EVENT(seq_AR_Revolver_Put_Away, char_script_Alex, TFrameRangeCondition condition(43, -1, -1), ) // FUNCTION: SHH 0x108e6650 // FUNCTION: SHH360 0x82c76a08
SCRIPT_SEQUENCE_TICK(seq_AR_Revolver_Put_Away, char_script_Alex) // FUNCTION: SHH 0x108e6670 // FUNCTION: SHH360 0x82c76a10

SCRIPT_SEQUENCE_INSTANCE(seq_AR_Revolver_Put_Away) // FUNCTION: SHH360 0x82c7eed0



short sq_idx_Alex_Unconscious_StandUp;
SCRIPT_SEQUENCE(seq_Alex_Unconscious_StandUp, char_script_Alex, "Alex_Unconscious_StandUp", sq_idx_Alex_Unconscious_StandUp) // FUNCTION: SHH 0x108e66a0 // FUNCTION: SHH360 0x82c7ef20

SCRIPT_SEQUENCE_INIT(seq_Alex_Unconscious_StandUp) // FUNCTION: SHH 0x108e66f0 // FUNCTION: SHH360 0x82c7f040
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_standfromunconscious";
	m_ScriptBinds.Add(TString("levelM07"));

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Unconscious_StandUp) // FUNCTION: SHH 0x108e6770 // FUNCTION: SHH360 0x82c7a298
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Unconscious_StandUp, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e6810 // FUNCTION: SHH360 0x82c76a18
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Unconscious_StandUp, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108e6830 // FUNCTION: SHH360 0x82c76a20


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Unconscious_StandUp, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e6860 // FUNCTION: SHH360 0x82c76a30
SCRIPT_SEQUENCE_TICK(seq_Alex_Unconscious_StandUp, char_script_Alex) // FUNCTION: SHH 0x108e6880 // FUNCTION: SHH360 0x82c76a38

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Unconscious_StandUp) // FUNCTION: SHH360 0x82c7ef88

// FUNCTION: SHH360 0x831a0770 static ??__Eseq_AL_Idle_inst@seq_AL_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a07e8 static ??__Eseq_AR_Idle_inst@seq_AR_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0860 static ??__Eseq_AR_Trans_AL_Short_inst@seq_AR_Trans_AL_Short_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a08d8 static ??__Eseq_AR_Trans_AL_Long_inst@seq_AR_Trans_AL_Long_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0950 static ??__Eseq_AL_Trans_AR_Short_inst@seq_AL_Trans_AR_Short_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a09c8 static ??__Eseq_AL_Trans_AR_Long_inst@seq_AL_Trans_AR_Long_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0a40 static ??__Eseq_AR_A_M_BowShrugPalmsOut_inst@seq_AR_A_M_BowShrugPalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0ab8 static ??__Eseq_AR_A_M_HandsForward_inst@seq_AR_A_M_HandsForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0b30 static ??__Eseq_AR_A_M_PalmsOutHeadShake_inst@seq_AR_A_M_PalmsOutHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0ba8 static ??__Eseq_AR_A_M_PointScold_inst@seq_AR_A_M_PointScold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0c20 static ??__Eseq_AR_A_M_Shrug_inst@seq_AR_A_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0c98 static ??__Eseq_AR_A_M_ShrugPalmsOut_inst@seq_AR_A_M_ShrugPalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0d10 static ??__Eseq_AR_A_S_HandsForward_inst@seq_AR_A_S_HandsForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0d88 static ??__Eseq_AR_C_M_PalmsShrugNod_inst@seq_AR_C_M_PalmsShrugNod_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0e00 static ??__Eseq_AR_C_M_HeadTiltHold_inst@seq_AR_C_M_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0e78 static ??__Eseq_AR_C_M_LookDownHold_inst@seq_AR_C_M_LookDownHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0ef0 static ??__Eseq_AR_C_M_PalmUpDblBeat_inst@seq_AR_C_M_PalmUpDblBeat_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0f68 static ??__Eseq_AR_C_S_HeadBobble_inst@seq_AR_C_S_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a0fe0 static ??__Eseq_AR_C_S_HeadBobbleVar_inst@seq_AR_C_S_HeadBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1058 static ??__Eseq_AR_C_S_HeadDownShakeShrug_inst@seq_AR_C_S_HeadDownShakeShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a10d0 static ??__Eseq_AR_C_S_HeadNodBobble_inst@seq_AR_C_S_HeadNodBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1148 static ??__Eseq_AR_C_S_HeadShake_inst@seq_AR_C_S_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a11c0 static ??__Eseq_AR_C_S_HeadTiltBobble_inst@seq_AR_C_S_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1238 static ??__Eseq_AR_C_S_HeadTiltBobbleVar_inst@seq_AR_C_S_HeadTiltBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a12b0 static ??__Eseq_AR_C_S_HeadTiltHold_inst@seq_AR_C_S_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1328 static ??__Eseq_AR_C_S_LookHeadShake_inst@seq_AR_C_S_LookHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a13a0 static ??__Eseq_AR_C_S_PalmOut_inst@seq_AR_C_S_PalmOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1418 static ??__Eseq_AR_C_S_PalmsOut_inst@seq_AR_C_S_PalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1490 static ??__Eseq_AR_C_S_PalmsOutLeanBack_inst@seq_AR_C_S_PalmsOutLeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1508 static ??__Eseq_AR_C_S_PalmsShrug_inst@seq_AR_C_S_PalmsShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1580 static ??__Eseq_AR_C_S_NodDownUp_inst@seq_AR_C_S_NodDownUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a15f8 static ??__Eseq_AR_C_S_NodDownUpVar_inst@seq_AR_C_S_NodDownUpVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1670 static ??__Eseq_AR_C_S_NodUpDown_inst@seq_AR_C_S_NodUpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a16e8 static ??__Eseq_AR_C_S_SingleHeadShake_inst@seq_AR_C_S_SingleHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1760 static ??__Eseq_AR_B_M_ArmsShrugHeadBobble_inst@seq_AR_B_M_ArmsShrugHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a17d8 static ??__Eseq_AR_B_M_LookAround_inst@seq_AR_B_M_LookAround_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1850 static ??__Eseq_AR_B_M_LookAroundShrug_inst@seq_AR_B_M_LookAroundShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a18c8 static ??__Eseq_AR_B_M_LookL_Shrug_LookR_inst@seq_AR_B_M_LookL_Shrug_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1940 static ??__Eseq_AR_B_M_PalmsOutHeadBobble_inst@seq_AR_B_M_PalmsOutHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a19b8 static ??__Eseq_AR_B_M_PalmsOutLeanIn_inst@seq_AR_B_M_PalmsOutLeanIn_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1a30 static ??__Eseq_AR_B_M_PalmsUpHeadShake_inst@seq_AR_B_M_PalmsUpHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1aa8 static ??__Eseq_AR_B_M_ShoulderShrugHeadShake_inst@seq_AR_B_M_ShoulderShrugHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1b20 static ??__Eseq_AR_B_M_Shrug_inst@seq_AR_B_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1b98 static ??__Eseq_AR_B_M_ShrugLookDownHeadShake_inst@seq_AR_B_M_ShrugLookDownHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1c10 static ??__Eseq_AR_B_S_LeanBack_inst@seq_AR_B_S_LeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1c88 static ??__Eseq_AR_B_S_LeanBackVar_inst@seq_AR_B_S_LeanBackVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1d00 static ??__Eseq_AR_C_S_HeadDownHold_inst@seq_AR_C_S_HeadDownHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1d78 static ??__Eseq_AR_C_S_HeadDownShake_inst@seq_AR_C_S_HeadDownShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1df0 static ??__Eseq_AL_A_M_BowShrugPalmsOut_inst@seq_AL_A_M_BowShrugPalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1e68 static ??__Eseq_AL_A_M_HandsForward_inst@seq_AL_A_M_HandsForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1ee0 static ??__Eseq_AL_A_M_PalmsOutHeadShake_inst@seq_AL_A_M_PalmsOutHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1f58 static ??__Eseq_AL_A_M_PointScold_inst@seq_AL_A_M_PointScold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a1fd0 static ??__Eseq_AL_A_M_Shrug_inst@seq_AL_A_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2048 static ??__Eseq_AL_A_M_ShrugPalmsOut_inst@seq_AL_A_M_ShrugPalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a20c0 static ??__Eseq_AL_A_S_HandsForward_inst@seq_AL_A_S_HandsForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2138 static ??__Eseq_AL_C_M_HeadTiltHold_inst@seq_AL_C_M_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a21b0 static ??__Eseq_AL_C_M_LookDownHold_inst@seq_AL_C_M_LookDownHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2228 static ??__Eseq_AL_C_M_PalmUpDblBeat_inst@seq_AL_C_M_PalmUpDblBeat_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a22a0 static ??__Eseq_AL_C_S_HeadBobble_inst@seq_AL_C_S_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2318 static ??__Eseq_AL_C_S_HeadBobbleVar_inst@seq_AL_C_S_HeadBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2390 static ??__Eseq_AL_C_S_HeadDownShakeShrug_inst@seq_AL_C_S_HeadDownShakeShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2408 static ??__Eseq_AL_C_S_HeadNodBobble_inst@seq_AL_C_S_HeadNodBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2480 static ??__Eseq_AL_C_S_HeadShake_inst@seq_AL_C_S_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a24f8 static ??__Eseq_AL_C_S_HeadTiltBobble_inst@seq_AL_C_S_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2570 static ??__Eseq_AL_C_S_HeadTiltBobbleVar_inst@seq_AL_C_S_HeadTiltBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a25e8 static ??__Eseq_AL_C_S_HeadTiltHold_inst@seq_AL_C_S_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2660 static ??__Eseq_AL_C_S_LookHeadShake_inst@seq_AL_C_S_LookHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a26d8 static ??__Eseq_AL_C_S_PalmOut_inst@seq_AL_C_S_PalmOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2750 static ??__Eseq_AL_C_S_PalmsOut_inst@seq_AL_C_S_PalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a27c8 static ??__Eseq_AL_C_S_PalmsOutLeanBack_inst@seq_AL_C_S_PalmsOutLeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2840 static ??__Eseq_AL_C_S_PalmsShrug_inst@seq_AL_C_S_PalmsShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a28b8 static ??__Eseq_AL_C_S_NodDownUp_inst@seq_AL_C_S_NodDownUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2930 static ??__Eseq_AL_C_S_NodDownUpVar_inst@seq_AL_C_S_NodDownUpVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a29a8 static ??__Eseq_AL_C_S_NodUpDown_inst@seq_AL_C_S_NodUpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2a20 static ??__Eseq_AL_C_S_SingleHeadShake_inst@seq_AL_C_S_SingleHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2a98 static ??__Eseq_AL_B_M_ArmsShrugHeadBobble_inst@seq_AL_B_M_ArmsShrugHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2b10 static ??__Eseq_AL_B_M_LookAround_inst@seq_AL_B_M_LookAround_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2b88 static ??__Eseq_AL_B_M_LookAroundShrug_inst@seq_AL_B_M_LookAroundShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2c00 static ??__Eseq_AL_B_M_LookL_Shrug_LookR_inst@seq_AL_B_M_LookL_Shrug_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2c78 static ??__Eseq_AL_B_M_PalmsOutHeadBobble_inst@seq_AL_B_M_PalmsOutHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2cf0 static ??__Eseq_AL_B_M_PalmsOutLeanIn_inst@seq_AL_B_M_PalmsOutLeanIn_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2d68 static ??__Eseq_AL_B_M_PalmsUpHeadShake_inst@seq_AL_B_M_PalmsUpHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2de0 static ??__Eseq_AL_B_M_ShoulderShrugHeadShake_inst@seq_AL_B_M_ShoulderShrugHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2e58 static ??__Eseq_AL_B_M_Shrug_inst@seq_AL_B_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2ed0 static ??__Eseq_AL_B_M_ShrugLookDownHeadShake_inst@seq_AL_B_M_ShrugLookDownHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2f48 static ??__Eseq_AL_B_S_LeanBack_inst@seq_AL_B_S_LeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a2fc0 static ??__Eseq_AL_B_S_LeanBackVar_inst@seq_AL_B_S_LeanBackVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3038 static ??__Eseq_AL_C_S_HeadDownHold_inst@seq_AL_C_S_HeadDownHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a30b0 static ??__Eseq_AL_C_S_HeadDownShake_inst@seq_AL_C_S_HeadDownShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3128 static ??__Eseq_Alex_Radio_Idle_inst@seq_Alex_Radio_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a31a0 static ??__Eseq_Alex_Trans_To_Radio_inst@seq_Alex_Trans_To_Radio_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3218 static ??__Eseq_Alex_Trans_From_Radio_inst@seq_Alex_Trans_From_Radio_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3290 static ??__Eseq_Alex_Radio_HeadBobble_inst@seq_Alex_Radio_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3308 static ??__Eseq_Alex_Radio_HeadShake_inst@seq_Alex_Radio_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3380 static ??__Eseq_Alex_Radio_HeadTiltBobble_inst@seq_Alex_Radio_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a33f8 static ??__Eseq_Alex_Radio_HeadTiltBobbleVar_inst@seq_Alex_Radio_HeadTiltBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3470 static ??__Eseq_Alex_Radio_HeadTiltHold_inst@seq_Alex_Radio_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a34e8 static ??__Eseq_Alex_Radio_HeadTiltR_Hold_inst@seq_Alex_Radio_HeadTiltR_Hold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3560 static ??__Eseq_Alex_Radio_LookAround_inst@seq_Alex_Radio_LookAround_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a35d8 static ??__Eseq_Alex_Radio_LookL_HeadShake_inst@seq_Alex_Radio_LookL_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3650 static ??__Eseq_Alex_Radio_HeadNodDownUp_inst@seq_Alex_Radio_HeadNodDownUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a36c8 static ??__Eseq_Alex_Radio_HeadNodDownUpVar_inst@seq_Alex_Radio_HeadNodDownUpVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3740 static ??__Eseq_Alex_Radio_HeadNodUpDown_inst@seq_Alex_Radio_HeadNodUpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a37b8 static ??__Eseq_AR_Revolver_Pull_Out_inst@seq_AR_Revolver_Pull_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3830 static ??__Eseq_AR_Revolver_Display_Idle_inst@seq_AR_Revolver_Display_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a38a8 static ??__Eseq_AR_Revolver_Put_Away_inst@seq_AR_Revolver_Put_Away_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3920 static ??__Eseq_Alex_Unconscious_StandUp_inst@seq_Alex_Unconscious_StandUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2540 static ??__Fseq_AL_Idle_inst@seq_AL_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2598 static ??__Fseq_AR_Idle_inst@seq_AR_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e25f0 static ??__Fseq_AR_Trans_AL_Short_inst@seq_AR_Trans_AL_Short_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2648 static ??__Fseq_AR_Trans_AL_Long_inst@seq_AR_Trans_AL_Long_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e26a0 static ??__Fseq_AL_Trans_AR_Short_inst@seq_AL_Trans_AR_Short_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e26f8 static ??__Fseq_AL_Trans_AR_Long_inst@seq_AL_Trans_AR_Long_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2750 static ??__Fseq_AR_A_M_BowShrugPalmsOut_inst@seq_AR_A_M_BowShrugPalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e27a8 static ??__Fseq_AR_A_M_HandsForward_inst@seq_AR_A_M_HandsForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2800 static ??__Fseq_AR_A_M_PalmsOutHeadShake_inst@seq_AR_A_M_PalmsOutHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2858 static ??__Fseq_AR_A_M_PointScold_inst@seq_AR_A_M_PointScold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e28b0 static ??__Fseq_AR_A_M_Shrug_inst@seq_AR_A_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2908 static ??__Fseq_AR_A_M_ShrugPalmsOut_inst@seq_AR_A_M_ShrugPalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2960 static ??__Fseq_AR_A_S_HandsForward_inst@seq_AR_A_S_HandsForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e29b8 static ??__Fseq_AR_C_M_PalmsShrugNod_inst@seq_AR_C_M_PalmsShrugNod_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2a10 static ??__Fseq_AR_C_M_HeadTiltHold_inst@seq_AR_C_M_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2a68 static ??__Fseq_AR_C_M_LookDownHold_inst@seq_AR_C_M_LookDownHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2ac0 static ??__Fseq_AR_C_M_PalmUpDblBeat_inst@seq_AR_C_M_PalmUpDblBeat_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2b18 static ??__Fseq_AR_C_S_HeadBobble_inst@seq_AR_C_S_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2b70 static ??__Fseq_AR_C_S_HeadBobbleVar_inst@seq_AR_C_S_HeadBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2bc8 static ??__Fseq_AR_C_S_HeadDownShakeShrug_inst@seq_AR_C_S_HeadDownShakeShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2c20 static ??__Fseq_AR_C_S_HeadNodBobble_inst@seq_AR_C_S_HeadNodBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2c78 static ??__Fseq_AR_C_S_HeadShake_inst@seq_AR_C_S_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2cd0 static ??__Fseq_AR_C_S_HeadTiltBobble_inst@seq_AR_C_S_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2d28 static ??__Fseq_AR_C_S_HeadTiltBobbleVar_inst@seq_AR_C_S_HeadTiltBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2d80 static ??__Fseq_AR_C_S_HeadTiltHold_inst@seq_AR_C_S_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2dd8 static ??__Fseq_AR_C_S_LookHeadShake_inst@seq_AR_C_S_LookHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2e30 static ??__Fseq_AR_C_S_PalmOut_inst@seq_AR_C_S_PalmOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2e88 static ??__Fseq_AR_C_S_PalmsOut_inst@seq_AR_C_S_PalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2ee0 static ??__Fseq_AR_C_S_PalmsOutLeanBack_inst@seq_AR_C_S_PalmsOutLeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2f38 static ??__Fseq_AR_C_S_PalmsShrug_inst@seq_AR_C_S_PalmsShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2f90 static ??__Fseq_AR_C_S_NodDownUp_inst@seq_AR_C_S_NodDownUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e2fe8 static ??__Fseq_AR_C_S_NodDownUpVar_inst@seq_AR_C_S_NodDownUpVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3040 static ??__Fseq_AR_C_S_NodUpDown_inst@seq_AR_C_S_NodUpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3098 static ??__Fseq_AR_C_S_SingleHeadShake_inst@seq_AR_C_S_SingleHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e30f0 static ??__Fseq_AR_B_M_ArmsShrugHeadBobble_inst@seq_AR_B_M_ArmsShrugHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3148 static ??__Fseq_AR_B_M_LookAround_inst@seq_AR_B_M_LookAround_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e31a0 static ??__Fseq_AR_B_M_LookAroundShrug_inst@seq_AR_B_M_LookAroundShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e31f8 static ??__Fseq_AR_B_M_LookL_Shrug_LookR_inst@seq_AR_B_M_LookL_Shrug_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3250 static ??__Fseq_AR_B_M_PalmsOutHeadBobble_inst@seq_AR_B_M_PalmsOutHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e32a8 static ??__Fseq_AR_B_M_PalmsOutLeanIn_inst@seq_AR_B_M_PalmsOutLeanIn_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3300 static ??__Fseq_AR_B_M_PalmsUpHeadShake_inst@seq_AR_B_M_PalmsUpHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3358 static ??__Fseq_AR_B_M_ShoulderShrugHeadShake_inst@seq_AR_B_M_ShoulderShrugHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e33b0 static ??__Fseq_AR_B_M_Shrug_inst@seq_AR_B_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3408 static ??__Fseq_AR_B_M_ShrugLookDownHeadShake_inst@seq_AR_B_M_ShrugLookDownHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3460 static ??__Fseq_AR_B_S_LeanBack_inst@seq_AR_B_S_LeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e34b8 static ??__Fseq_AR_B_S_LeanBackVar_inst@seq_AR_B_S_LeanBackVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3510 static ??__Fseq_AR_C_S_HeadDownHold_inst@seq_AR_C_S_HeadDownHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3568 static ??__Fseq_AR_C_S_HeadDownShake_inst@seq_AR_C_S_HeadDownShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e35c0 static ??__Fseq_AL_A_M_BowShrugPalmsOut_inst@seq_AL_A_M_BowShrugPalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3618 static ??__Fseq_AL_A_M_HandsForward_inst@seq_AL_A_M_HandsForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3670 static ??__Fseq_AL_A_M_PalmsOutHeadShake_inst@seq_AL_A_M_PalmsOutHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e36c8 static ??__Fseq_AL_A_M_PointScold_inst@seq_AL_A_M_PointScold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3720 static ??__Fseq_AL_A_M_Shrug_inst@seq_AL_A_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3778 static ??__Fseq_AL_A_M_ShrugPalmsOut_inst@seq_AL_A_M_ShrugPalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e37d0 static ??__Fseq_AL_A_S_HandsForward_inst@seq_AL_A_S_HandsForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3828 static ??__Fseq_AL_C_M_HeadTiltHold_inst@seq_AL_C_M_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3880 static ??__Fseq_AL_C_M_LookDownHold_inst@seq_AL_C_M_LookDownHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e38d8 static ??__Fseq_AL_C_M_PalmUpDblBeat_inst@seq_AL_C_M_PalmUpDblBeat_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3930 static ??__Fseq_AL_C_S_HeadBobble_inst@seq_AL_C_S_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3988 static ??__Fseq_AL_C_S_HeadBobbleVar_inst@seq_AL_C_S_HeadBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e39e0 static ??__Fseq_AL_C_S_HeadDownShakeShrug_inst@seq_AL_C_S_HeadDownShakeShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3a38 static ??__Fseq_AL_C_S_HeadNodBobble_inst@seq_AL_C_S_HeadNodBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3a90 static ??__Fseq_AL_C_S_HeadShake_inst@seq_AL_C_S_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3ae8 static ??__Fseq_AL_C_S_HeadTiltBobble_inst@seq_AL_C_S_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3b40 static ??__Fseq_AL_C_S_HeadTiltBobbleVar_inst@seq_AL_C_S_HeadTiltBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3b98 static ??__Fseq_AL_C_S_HeadTiltHold_inst@seq_AL_C_S_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3bf0 static ??__Fseq_AL_C_S_LookHeadShake_inst@seq_AL_C_S_LookHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3c48 static ??__Fseq_AL_C_S_PalmOut_inst@seq_AL_C_S_PalmOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3ca0 static ??__Fseq_AL_C_S_PalmsOut_inst@seq_AL_C_S_PalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3cf8 static ??__Fseq_AL_C_S_PalmsOutLeanBack_inst@seq_AL_C_S_PalmsOutLeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3d50 static ??__Fseq_AL_C_S_PalmsShrug_inst@seq_AL_C_S_PalmsShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3da8 static ??__Fseq_AL_C_S_NodDownUp_inst@seq_AL_C_S_NodDownUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3e00 static ??__Fseq_AL_C_S_NodDownUpVar_inst@seq_AL_C_S_NodDownUpVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3e58 static ??__Fseq_AL_C_S_NodUpDown_inst@seq_AL_C_S_NodUpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3eb0 static ??__Fseq_AL_C_S_SingleHeadShake_inst@seq_AL_C_S_SingleHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3f08 static ??__Fseq_AL_B_M_ArmsShrugHeadBobble_inst@seq_AL_B_M_ArmsShrugHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3f60 static ??__Fseq_AL_B_M_LookAround_inst@seq_AL_B_M_LookAround_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e3fb8 static ??__Fseq_AL_B_M_LookAroundShrug_inst@seq_AL_B_M_LookAroundShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4010 static ??__Fseq_AL_B_M_LookL_Shrug_LookR_inst@seq_AL_B_M_LookL_Shrug_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4068 static ??__Fseq_AL_B_M_PalmsOutHeadBobble_inst@seq_AL_B_M_PalmsOutHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e40c0 static ??__Fseq_AL_B_M_PalmsOutLeanIn_inst@seq_AL_B_M_PalmsOutLeanIn_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4118 static ??__Fseq_AL_B_M_PalmsUpHeadShake_inst@seq_AL_B_M_PalmsUpHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4170 static ??__Fseq_AL_B_M_ShoulderShrugHeadShake_inst@seq_AL_B_M_ShoulderShrugHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e41c8 static ??__Fseq_AL_B_M_Shrug_inst@seq_AL_B_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4220 static ??__Fseq_AL_B_M_ShrugLookDownHeadShake_inst@seq_AL_B_M_ShrugLookDownHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4278 static ??__Fseq_AL_B_S_LeanBack_inst@seq_AL_B_S_LeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e42d0 static ??__Fseq_AL_B_S_LeanBackVar_inst@seq_AL_B_S_LeanBackVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4328 static ??__Fseq_AL_C_S_HeadDownHold_inst@seq_AL_C_S_HeadDownHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4380 static ??__Fseq_AL_C_S_HeadDownShake_inst@seq_AL_C_S_HeadDownShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e43d8 static ??__Fseq_Alex_Radio_Idle_inst@seq_Alex_Radio_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4430 static ??__Fseq_Alex_Trans_To_Radio_inst@seq_Alex_Trans_To_Radio_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4488 static ??__Fseq_Alex_Trans_From_Radio_inst@seq_Alex_Trans_From_Radio_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e44e0 static ??__Fseq_Alex_Radio_HeadBobble_inst@seq_Alex_Radio_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4538 static ??__Fseq_Alex_Radio_HeadShake_inst@seq_Alex_Radio_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4590 static ??__Fseq_Alex_Radio_HeadTiltBobble_inst@seq_Alex_Radio_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e45e8 static ??__Fseq_Alex_Radio_HeadTiltBobbleVar_inst@seq_Alex_Radio_HeadTiltBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4640 static ??__Fseq_Alex_Radio_HeadTiltHold_inst@seq_Alex_Radio_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4698 static ??__Fseq_Alex_Radio_HeadTiltR_Hold_inst@seq_Alex_Radio_HeadTiltR_Hold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e46f0 static ??__Fseq_Alex_Radio_LookAround_inst@seq_Alex_Radio_LookAround_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4748 static ??__Fseq_Alex_Radio_LookL_HeadShake_inst@seq_Alex_Radio_LookL_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e47a0 static ??__Fseq_Alex_Radio_HeadNodDownUp_inst@seq_Alex_Radio_HeadNodDownUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e47f8 static ??__Fseq_Alex_Radio_HeadNodDownUpVar_inst@seq_Alex_Radio_HeadNodDownUpVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4850 static ??__Fseq_Alex_Radio_HeadNodUpDown_inst@seq_Alex_Radio_HeadNodUpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e48a8 static ??__Fseq_AR_Revolver_Pull_Out_inst@seq_AR_Revolver_Pull_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4900 static ??__Fseq_AR_Revolver_Display_Idle_inst@seq_AR_Revolver_Display_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4958 static ??__Fseq_AR_Revolver_Put_Away_inst@seq_AR_Revolver_Put_Away_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e49b0 static ??__Fseq_Alex_Unconscious_StandUp_inst@seq_Alex_Unconscious_StandUp_namespace@@YAXXZ
