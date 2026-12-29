// SHV_PyrHead_SeqNavigation.cpp
#include "SHV_PyramidHeadCharacter.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "AutoGenCharSeq.h"








short sq_idx_PH_Idle;
SCRIPT_SEQUENCE(seq_PH_Idle, char_script_PyramidHead, "PH_Idle", sq_idx_PH_Idle) // FUNCTION: SHH 0x10a63460 // FUNCTION: SHH360 0x82d94770

SCRIPT_SEQUENCE_INIT(seq_PH_Idle) // FUNCTION: SHH 0x10a634b0 // FUNCTION: SHH360 0x82d937a0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "pyh_idle";

SCRIPT_SEQUENCE_EVENTS(seq_PH_Idle) // FUNCTION: SHH 0x10a634e0 // FUNCTION: SHH360 0x82d937c8
	SCRIPT_SEQUENCE_EVENT(seq_PH_Idle, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a63580 // FUNCTION: SHH360 0x82d932f8


	SCRIPT_SEQUENCE_EVENT(seq_PH_Idle, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a635a0 // FUNCTION: SHH360 0x82d93300
	SCRIPT_SEQUENCE_EVENT(seq_PH_Idle, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a635c0 // FUNCTION: SHH360 0x82d93308
SCRIPT_SEQUENCE_TICK(seq_PH_Idle, char_script_PyramidHead) // FUNCTION: SHH 0x10a635e0 // FUNCTION: SHH360 0x82d93310

SCRIPT_SEQUENCE_INSTANCE(seq_PH_Idle) // FUNCTION: SHH360 0x82d94160



short sq_idx_PH_2Hand_Idle;
SCRIPT_SEQUENCE(seq_PH_2Hand_Idle, char_script_PyramidHead, "PH_2Hand_Idle", sq_idx_PH_2Hand_Idle) // FUNCTION: SHH 0x10a63610 // FUNCTION: SHH360 0x82d941b0

SCRIPT_SEQUENCE_INIT(seq_PH_2Hand_Idle) // FUNCTION: SHH 0x10a63660 // FUNCTION: SHH360 0x82d93888
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "pyh_2hndsword_idle";

SCRIPT_SEQUENCE_EVENTS(seq_PH_2Hand_Idle) // FUNCTION: SHH 0x10a63690 // FUNCTION: SHH360 0x82d938b0
	SCRIPT_SEQUENCE_EVENT(seq_PH_2Hand_Idle, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a63730 // FUNCTION: SHH360 0x82d93318


	SCRIPT_SEQUENCE_EVENT(seq_PH_2Hand_Idle, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a63750 // FUNCTION: SHH360 0x82d93320
	SCRIPT_SEQUENCE_EVENT(seq_PH_2Hand_Idle, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a63770 // FUNCTION: SHH360 0x82d93328
SCRIPT_SEQUENCE_TICK(seq_PH_2Hand_Idle, char_script_PyramidHead) // FUNCTION: SHH 0x10a63790 // FUNCTION: SHH360 0x82d93330

SCRIPT_SEQUENCE_INSTANCE(seq_PH_2Hand_Idle) // FUNCTION: SHH360 0x82d94218



short sq_idx_PH_RunF;
SCRIPT_SEQUENCE(seq_PH_RunF, char_script_PyramidHead, "PH_RunF", sq_idx_PH_RunF) // FUNCTION: SHH 0x10a637c0 // FUNCTION: SHH360 0x82d94268

SCRIPT_SEQUENCE_INIT(seq_PH_RunF) // FUNCTION: SHH 0x10a63810 // FUNCTION: SHH360 0x82d93970
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "pyh_runf";

SCRIPT_SEQUENCE_EVENTS(seq_PH_RunF) // FUNCTION: SHH 0x10a63850 // FUNCTION: SHH360 0x82d939a8
	SCRIPT_SEQUENCE_EVENT(seq_PH_RunF, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a638f0 // FUNCTION: SHH360 0x82d93338


	SCRIPT_SEQUENCE_EVENT(seq_PH_RunF, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a63910 // FUNCTION: SHH360 0x82d93340
	SCRIPT_SEQUENCE_EVENT(seq_PH_RunF, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a63930 // FUNCTION: SHH360 0x82d93348
SCRIPT_SEQUENCE_TICK(seq_PH_RunF, char_script_PyramidHead) // FUNCTION: SHH 0x10a63950 // FUNCTION: SHH360 0x82d93350
	c.Phys_Nudge(0.0f, 0.0f, 1.5f);

SCRIPT_SEQUENCE_INSTANCE(seq_PH_RunF) // FUNCTION: SHH360 0x82d942d0



short sq_idx_PH_JogF;
SCRIPT_SEQUENCE(seq_PH_JogF, char_script_PyramidHead, "PH_JogF", sq_idx_PH_JogF) // FUNCTION: SHH 0x10a639a0 // FUNCTION: SHH360 0x82d94320

SCRIPT_SEQUENCE_INIT(seq_PH_JogF) // FUNCTION: SHH 0x10a639f0 // FUNCTION: SHH360 0x82d93a68
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "pyh_runf";

SCRIPT_SEQUENCE_EVENTS(seq_PH_JogF) // FUNCTION: SHH 0x10a63a30 // FUNCTION: SHH360 0x82d93aa0
	SCRIPT_SEQUENCE_EVENT(seq_PH_JogF, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a63ad0 // FUNCTION: SHH360 0x82d93398


	SCRIPT_SEQUENCE_EVENT(seq_PH_JogF, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a63af0 // FUNCTION: SHH360 0x82d933a0
	SCRIPT_SEQUENCE_EVENT(seq_PH_JogF, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a63b10 // FUNCTION: SHH360 0x82d933a8
SCRIPT_SEQUENCE_TICK(seq_PH_JogF, char_script_PyramidHead) // FUNCTION: SHH 0x10a63b30 // FUNCTION: SHH360 0x82d933b0
	c.Phys_Nudge(0.0f, 0.0f, 0.75f);

SCRIPT_SEQUENCE_INSTANCE(seq_PH_JogF) // FUNCTION: SHH360 0x82d94388


short sq_idx_PH_2Hand_RunF;
SCRIPT_SEQUENCE(seq_PH_2Hand_RunF, char_script_PyramidHead, "PH_2Hand_RunF", sq_idx_PH_2Hand_RunF) // FUNCTION: SHH 0x10a63b80 // FUNCTION: SHH360 0x82d943d8

SCRIPT_SEQUENCE_INIT(seq_PH_2Hand_RunF) // FUNCTION: SHH 0x10a63bd0 // FUNCTION: SHH360 0x82d93b60
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "pyh_2hndsword_runf";

SCRIPT_SEQUENCE_EVENTS(seq_PH_2Hand_RunF) // FUNCTION: SHH 0x10a63c10 // FUNCTION: SHH360 0x82d93b98
	SCRIPT_SEQUENCE_EVENT(seq_PH_2Hand_RunF, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a63cb0 // FUNCTION: SHH360 0x82d933f8


	SCRIPT_SEQUENCE_EVENT(seq_PH_2Hand_RunF, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a63cd0 // FUNCTION: SHH360 0x82d93400
	SCRIPT_SEQUENCE_EVENT(seq_PH_2Hand_RunF, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a63cf0 // FUNCTION: SHH360 0x82d93408
SCRIPT_SEQUENCE_TICK(seq_PH_2Hand_RunF, char_script_PyramidHead) // FUNCTION: SHH 0x10a63d10 // FUNCTION: SHH360 0x82d93410

SCRIPT_SEQUENCE_INSTANCE(seq_PH_2Hand_RunF) // FUNCTION: SHH360 0x82d94440



short sq_idx_PH_WalkF;
SCRIPT_SEQUENCE(seq_PH_WalkF, char_script_PyramidHead, "PH_WalkF", sq_idx_PH_WalkF) // FUNCTION: SHH 0x10a63d40 // FUNCTION: SHH360 0x82d94490

SCRIPT_SEQUENCE_INIT(seq_PH_WalkF) // FUNCTION: SHH 0x10a63d90 // FUNCTION: SHH360 0x82d93c58
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "pyh_walkf";

SCRIPT_SEQUENCE_EVENTS(seq_PH_WalkF) // FUNCTION: SHH 0x10a63dd0 // FUNCTION: SHH360 0x82d93c90
	SCRIPT_SEQUENCE_EVENT(seq_PH_WalkF, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a63e70 // FUNCTION: SHH360 0x82d93418


	SCRIPT_SEQUENCE_EVENT(seq_PH_WalkF, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a63e90 // FUNCTION: SHH360 0x82d93420
	SCRIPT_SEQUENCE_EVENT(seq_PH_WalkF, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a63eb0 // FUNCTION: SHH360 0x82d93428
SCRIPT_SEQUENCE_TICK(seq_PH_WalkF, char_script_PyramidHead) // FUNCTION: SHH 0x10a63ed0 // FUNCTION: SHH360 0x82d93430

SCRIPT_SEQUENCE_INSTANCE(seq_PH_WalkF) // FUNCTION: SHH360 0x82d944f8



short sq_idx_PH_TurnR;
SCRIPT_SEQUENCE(seq_PH_TurnR, char_script_PyramidHead, "PH_TurnR", sq_idx_PH_TurnR) // FUNCTION: SHH 0x10a63f00 // FUNCTION: SHH360 0x82d94548

SCRIPT_SEQUENCE_INIT(seq_PH_TurnR) // FUNCTION: SHH 0x10a63f50 // FUNCTION: SHH360 0x82d93d50
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "pyh_turnr90";

SCRIPT_SEQUENCE_EVENTS(seq_PH_TurnR) // FUNCTION: SHH 0x10a63f80 // FUNCTION: SHH360 0x82d93d78
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a64100 // FUNCTION: SHH360 0x82d93438
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a64120 // FUNCTION: SHH360 0x82d93440


	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a64160 // FUNCTION: SHH360 0x82d93498


	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_PH_Idle, 0, 20, false);) // FUNCTION: SHH 0x10a641a0 // FUNCTION: SHH360 0x82d934f0


	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TFrameRangeCondition condition(0, 240, -1), ) // FUNCTION: SHH 0x10a641d0 // FUNCTION: SHH360 0x82d93510
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TFrameRangeCondition condition(241, 241, 0), ) // FUNCTION: SHH 0x10a641f0 // FUNCTION: SHH360 0x82d93518
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnR, char_script_PyramidHead, TFrameRangeCondition condition(242, -1, -1), ) // FUNCTION: SHH 0x10a64210 // FUNCTION: SHH360 0x82d93520
SCRIPT_SEQUENCE_TICK(seq_PH_TurnR, char_script_PyramidHead) // FUNCTION: SHH 0x10a64230 // FUNCTION: SHH360 0x82d93528
	if (c.Sequence_GetTick(0) >= 200 && MAbs(c.Target_Angle(0)) > 15.0)
	{
		c.Anim_Translate(false, false, true);
		c.Rotate_TowardsFacing(c.IntendedFacingDir(), 800.0f, false, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_PH_TurnR) // FUNCTION: SHH360 0x82d945b0


short sq_idx_PH_TurnL;
SCRIPT_SEQUENCE(seq_PH_TurnL, char_script_PyramidHead, "PH_TurnL", sq_idx_PH_TurnL) // FUNCTION: SHH 0x10a642f0 // FUNCTION: SHH360 0x82d94600

SCRIPT_SEQUENCE_INIT(seq_PH_TurnL) // FUNCTION: SHH 0x10a64340 // FUNCTION: SHH360 0x82d93ee8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "pyh_turnl90";

SCRIPT_SEQUENCE_EVENTS(seq_PH_TurnL) // FUNCTION: SHH 0x10a64370 // FUNCTION: SHH360 0x82d93f10
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a644f0 // FUNCTION: SHH360 0x82d935d0
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a64510 // FUNCTION: SHH360 0x82d935d8


	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a64550 // FUNCTION: SHH360 0x82d93630


	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_PH_Idle, 0, 20, false);) // FUNCTION: SHH 0x10a64590 // FUNCTION: SHH360 0x82d93688


	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TFrameRangeCondition condition(0, 240, -1), ) // FUNCTION: SHH 0x10a645c0 // FUNCTION: SHH360 0x82d936a8
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TFrameRangeCondition condition(241, 241, 0), ) // FUNCTION: SHH 0x10a645e0 // FUNCTION: SHH360 0x82d936b0
	SCRIPT_SEQUENCE_EVENT(seq_PH_TurnL, char_script_PyramidHead, TFrameRangeCondition condition(242, -1, -1), ) // FUNCTION: SHH 0x10a64600 // FUNCTION: SHH360 0x82d936b8
SCRIPT_SEQUENCE_TICK(seq_PH_TurnL, char_script_PyramidHead) // FUNCTION: SHH 0x10a64620 // FUNCTION: SHH360 0x82d936c0
	if (c.Sequence_GetTick(0) >= 200 && MAbs(c.Target_Angle(0)) > 15.0)
	{
		c.Anim_Translate(false, false, true);
		c.Rotate_TowardsFacing(c.IntendedFacingDir(), 800.0f, false, false);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_PH_TurnL) // FUNCTION: SHH360 0x82d94668



short sq_idx_PH_Smash_Trans_Idle;
SCRIPT_SEQUENCE(seq_PH_Smash_Trans_Idle, char_script_PyramidHead, "PH_Smash_Trans_Idle", sq_idx_PH_Smash_Trans_Idle) // FUNCTION: SHH 0x10a646e0 // FUNCTION: SHH360 0x82d946b8

SCRIPT_SEQUENCE_INIT(seq_PH_Smash_Trans_Idle) // FUNCTION: SHH 0x10a64730 // FUNCTION: SHH360 0x82d94080
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "pyh_trans_fronttoback";

SCRIPT_SEQUENCE_EVENTS(seq_PH_Smash_Trans_Idle) // FUNCTION: SHH 0x10a64760 // FUNCTION: SHH360 0x82d940a0
	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash_Trans_Idle, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a64800 // FUNCTION: SHH360 0x82d93768
	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash_Trans_Idle, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_PH_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a64820 // FUNCTION: SHH360 0x82d93770


	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash_Trans_Idle, char_script_PyramidHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a64850 // FUNCTION: SHH360 0x82d93790
SCRIPT_SEQUENCE_TICK(seq_PH_Smash_Trans_Idle, char_script_PyramidHead) // FUNCTION: SHH 0x10a64870 // FUNCTION: SHH360 0x82d93798

SCRIPT_SEQUENCE_INSTANCE(seq_PH_Smash_Trans_Idle) // FUNCTION: SHH360 0x82d94720

// FUNCTION: SHH360 0x831c7e60 static ??__Eseq_PH_Idle_inst@seq_PH_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c7ed8 static ??__Eseq_PH_2Hand_Idle_inst@seq_PH_2Hand_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c7f50 static ??__Eseq_PH_RunF_inst@seq_PH_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c7fc8 static ??__Eseq_PH_JogF_inst@seq_PH_JogF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8040 static ??__Eseq_PH_2Hand_RunF_inst@seq_PH_2Hand_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c80b8 static ??__Eseq_PH_WalkF_inst@seq_PH_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8130 static ??__Eseq_PH_TurnR_inst@seq_PH_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c81a8 static ??__Eseq_PH_TurnL_inst@seq_PH_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8220 static ??__Eseq_PH_Smash_Trans_Idle_inst@seq_PH_Smash_Trans_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff110 static ??__Fseq_PH_Idle_inst@seq_PH_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff168 static ??__Fseq_PH_2Hand_Idle_inst@seq_PH_2Hand_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff1c0 static ??__Fseq_PH_RunF_inst@seq_PH_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff218 static ??__Fseq_PH_JogF_inst@seq_PH_JogF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff270 static ??__Fseq_PH_2Hand_RunF_inst@seq_PH_2Hand_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff2c8 static ??__Fseq_PH_WalkF_inst@seq_PH_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff320 static ??__Fseq_PH_TurnR_inst@seq_PH_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff378 static ??__Fseq_PH_TurnL_inst@seq_PH_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff3d0 static ??__Fseq_PH_Smash_Trans_Idle_inst@seq_PH_Smash_Trans_Idle_namespace@@YAXXZ
