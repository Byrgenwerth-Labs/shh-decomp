// SHV_Joshua_SeqNavigation.cpp
#include "SHV_JoshuaCharacter.h"
#include "AutoGenCharSeq.h"











short sq_idx_Josh_WalkF;
SCRIPT_SEQUENCE(seq_Josh_WalkF, char_script_Joshua, "Josh_WalkF", sq_idx_Josh_WalkF) // FUNCTION: SHH 0x10920f30 // FUNCTION: SHH360 0x82cac0f0

SCRIPT_SEQUENCE_INIT(seq_Josh_WalkF) // FUNCTION: SHH 0x10920f80 // FUNCTION: SHH360 0x82caa0a0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_walkf";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_WalkF) // FUNCTION: SHH 0x10920fc0 // FUNCTION: SHH360 0x82caa0d8

	SCRIPT_SEQUENCE_EVENT(seq_Josh_WalkF, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921040 // FUNCTION: SHH360 0x82ca9bf8
	SCRIPT_SEQUENCE_EVENT(seq_Josh_WalkF, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921060 // FUNCTION: SHH360 0x82ca9c00
SCRIPT_SEQUENCE_TICK(seq_Josh_WalkF, char_script_Joshua) // FUNCTION: SHH 0x10921080 // FUNCTION: SHH360 0x82ca9c08

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_WalkF) // FUNCTION: SHH360 0x82cab2f8



short sq_idx_Josh_RunF;
SCRIPT_SEQUENCE(seq_Josh_RunF, char_script_Joshua, "Josh_RunF", sq_idx_Josh_RunF) // FUNCTION: SHH 0x109210b0 // FUNCTION: SHH360 0x82cab348

SCRIPT_SEQUENCE_INIT(seq_Josh_RunF) // FUNCTION: SHH 0x10921100 // FUNCTION: SHH360 0x82caa180
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_runf";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_RunF) // FUNCTION: SHH 0x10921140 // FUNCTION: SHH360 0x82caa1b8

	SCRIPT_SEQUENCE_EVENT(seq_Josh_RunF, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x109211c0 // FUNCTION: SHH360 0x82ca9c10
	SCRIPT_SEQUENCE_EVENT(seq_Josh_RunF, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109211e0 // FUNCTION: SHH360 0x82ca9c18
SCRIPT_SEQUENCE_TICK(seq_Josh_RunF, char_script_Joshua) // FUNCTION: SHH 0x10921200 // FUNCTION: SHH360 0x82ca9c20

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_RunF) // FUNCTION: SHH360 0x82cab3b0



short sq_idx_Josh_TurnL_90;
SCRIPT_SEQUENCE(seq_Josh_TurnL_90, char_script_Joshua, "Josh_TurnL_90", sq_idx_Josh_TurnL_90) // FUNCTION: SHH 0x10921230 // FUNCTION: SHH360 0x82cab400

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnL_90) // FUNCTION: SHH 0x10921280 // FUNCTION: SHH360 0x82caa260
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turnl90";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnL_90) // FUNCTION: SHH 0x109212b0 // FUNCTION: SHH360 0x82caa288
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921370 // FUNCTION: SHH360 0x82ca9c28
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10921390 // FUNCTION: SHH360 0x82ca9c30


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109213c0 // FUNCTION: SHH360 0x82ca9c48


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109213f0 // FUNCTION: SHH360 0x82ca9c60
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnL_90, char_script_Joshua) // FUNCTION: SHH 0x10921410 // FUNCTION: SHH360 0x82ca9c68

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnL_90) // FUNCTION: SHH360 0x82cab468



short sq_idx_Josh_TurnR_90;
SCRIPT_SEQUENCE(seq_Josh_TurnR_90, char_script_Joshua, "Josh_TurnR_90", sq_idx_Josh_TurnR_90) // FUNCTION: SHH 0x10921440 // FUNCTION: SHH360 0x82cab4b8

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnR_90) // FUNCTION: SHH 0x10921490 // FUNCTION: SHH360 0x82caa360
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turnr90";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnR_90) // FUNCTION: SHH 0x109214c0 // FUNCTION: SHH360 0x82caa388
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921580 // FUNCTION: SHH360 0x82ca9c70
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x109215a0 // FUNCTION: SHH360 0x82ca9c78


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109215d0 // FUNCTION: SHH360 0x82ca9c90


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921600 // FUNCTION: SHH360 0x82ca9ca8
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnR_90, char_script_Joshua) // FUNCTION: SHH 0x10921620 // FUNCTION: SHH360 0x82ca9cb0

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnR_90) // FUNCTION: SHH360 0x82cab520



short sq_idx_Josh_TurnL_180;
SCRIPT_SEQUENCE(seq_Josh_TurnL_180, char_script_Joshua, "Josh_TurnL_180", sq_idx_Josh_TurnL_180) // FUNCTION: SHH 0x10921650 // FUNCTION: SHH360 0x82cab570

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnL_180) // FUNCTION: SHH 0x109216a0 // FUNCTION: SHH360 0x82caa460
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turnl180";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnL_180) // FUNCTION: SHH 0x109216d0 // FUNCTION: SHH360 0x82caa488
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_180, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921790 // FUNCTION: SHH360 0x82ca9cb8
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_180, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x109217b0 // FUNCTION: SHH360 0x82ca9cc0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_180, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109217e0 // FUNCTION: SHH360 0x82ca9cd8


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_180, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921810 // FUNCTION: SHH360 0x82ca9cf0
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnL_180, char_script_Joshua) // FUNCTION: SHH 0x10921830 // FUNCTION: SHH360 0x82ca9cf8

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnL_180) // FUNCTION: SHH360 0x82cab5d8



short sq_idx_Josh_TurnR_180;
SCRIPT_SEQUENCE(seq_Josh_TurnR_180, char_script_Joshua, "Josh_TurnR_180", sq_idx_Josh_TurnR_180) // FUNCTION: SHH 0x10921860 // FUNCTION: SHH360 0x82cab628

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnR_180) // FUNCTION: SHH 0x109218b0 // FUNCTION: SHH360 0x82caa560
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turnr180";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnR_180) // FUNCTION: SHH 0x109218e0 // FUNCTION: SHH360 0x82caa588
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x109219a0 // FUNCTION: SHH360 0x82ca9d00
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x109219c0 // FUNCTION: SHH360 0x82ca9d08


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109219f0 // FUNCTION: SHH360 0x82ca9d20


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921a20 // FUNCTION: SHH360 0x82ca9d38
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnR_180, char_script_Joshua) // FUNCTION: SHH 0x10921a40 // FUNCTION: SHH360 0x82ca9d40

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnR_180) // FUNCTION: SHH360 0x82cab690



short sq_idx_Josh_TurnR_180_torun;
SCRIPT_SEQUENCE(seq_Josh_TurnR_180_torun, char_script_Joshua, "Josh_TurnR_180_torun", sq_idx_Josh_TurnR_180_torun) // FUNCTION: SHH 0x10921a70 // FUNCTION: SHH360 0x82cab6e0

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnR_180_torun) // FUNCTION: SHH 0x10921ac0 // FUNCTION: SHH360 0x82caa660
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turntorun180r";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnR_180_torun) // FUNCTION: SHH 0x10921af0 // FUNCTION: SHH360 0x82caa688
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180_torun, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921bb0 // FUNCTION: SHH360 0x82ca9d48
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180_torun, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10921bd0 // FUNCTION: SHH360 0x82ca9d50


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180_torun, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10921c00 // FUNCTION: SHH360 0x82ca9d68


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_180_torun, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921c30 // FUNCTION: SHH360 0x82ca9d80
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnR_180_torun, char_script_Joshua) // FUNCTION: SHH 0x10921c50 // FUNCTION: SHH360 0x82ca9d88

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnR_180_torun) // FUNCTION: SHH360 0x82cab748



short sq_idx_Josh_TurnR_90_ToRun;
SCRIPT_SEQUENCE(seq_Josh_TurnR_90_ToRun, char_script_Joshua, "Josh_TurnR_90_ToRun", sq_idx_Josh_TurnR_90_ToRun) // FUNCTION: SHH 0x10921c80 // FUNCTION: SHH360 0x82cab798

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnR_90_ToRun) // FUNCTION: SHH 0x10921cd0 // FUNCTION: SHH360 0x82caa760
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turntorun90r";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnR_90_ToRun) // FUNCTION: SHH 0x10921d10 // FUNCTION: SHH360 0x82caa798
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90_ToRun, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921db0 // FUNCTION: SHH360 0x82ca9d90
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90_ToRun, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_RunF, 0, 0, false);) // FUNCTION: SHH 0x10921dd0 // FUNCTION: SHH360 0x82ca9d98


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnR_90_ToRun, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921e00 // FUNCTION: SHH360 0x82ca9db8
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnR_90_ToRun, char_script_Joshua) // FUNCTION: SHH 0x10921e20 // FUNCTION: SHH360 0x82ca9dc0

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnR_90_ToRun) // FUNCTION: SHH360 0x82cab800



short sq_idx_Josh_TurnL_90_ToRun;
SCRIPT_SEQUENCE(seq_Josh_TurnL_90_ToRun, char_script_Joshua, "Josh_TurnL_90_ToRun", sq_idx_Josh_TurnL_90_ToRun) // FUNCTION: SHH 0x10921e50 // FUNCTION: SHH360 0x82cab850

SCRIPT_SEQUENCE_INIT(seq_Josh_TurnL_90_ToRun) // FUNCTION: SHH 0x10921ea0 // FUNCTION: SHH360 0x82caa858
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "jsh_turntorun90l";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_TurnL_90_ToRun) // FUNCTION: SHH 0x10921ee0 // FUNCTION: SHH360 0x82caa890
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90_ToRun, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10921f80 // FUNCTION: SHH360 0x82ca9dc8
	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90_ToRun, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_RunF, 0, 0, false);) // FUNCTION: SHH 0x10921fa0 // FUNCTION: SHH360 0x82ca9dd0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_TurnL_90_ToRun, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10921fd0 // FUNCTION: SHH360 0x82ca9df0
SCRIPT_SEQUENCE_TICK(seq_Josh_TurnL_90_ToRun, char_script_Joshua) // FUNCTION: SHH 0x10921ff0 // FUNCTION: SHH360 0x82ca9df8

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_TurnL_90_ToRun) // FUNCTION: SHH360 0x82cab8b8



short sq_idx_Josh_Idle;
SCRIPT_SEQUENCE(seq_Josh_Idle, char_script_Joshua, "Josh_Idle", sq_idx_Josh_Idle) // FUNCTION: SHH 0x10922020 // FUNCTION: SHH360 0x82cab908

SCRIPT_SEQUENCE_INIT(seq_Josh_Idle) // FUNCTION: SHH 0x10922070 // FUNCTION: SHH360 0x82caa950
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "jsh_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Idle) // FUNCTION: SHH 0x109220a0 // FUNCTION: SHH360 0x82caa978

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922120 // FUNCTION: SHH360 0x82ca9e00
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10922140 // FUNCTION: SHH360 0x82ca9e08
SCRIPT_SEQUENCE_TICK(seq_Josh_Idle, char_script_Joshua) // FUNCTION: SHH 0x10922160 // FUNCTION: SHH360 0x82ca9e10

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Idle) // FUNCTION: SHH360 0x82cab970



short sq_idx_Josh_Idle_Look1;
SCRIPT_SEQUENCE(seq_Josh_Idle_Look1, char_script_Joshua, "Josh_Idle_Look1", sq_idx_Josh_Idle_Look1) // FUNCTION: SHH 0x10922190 // FUNCTION: SHH360 0x82cab9c0

SCRIPT_SEQUENCE_INIT(seq_Josh_Idle_Look1) // FUNCTION: SHH 0x109221e0 // FUNCTION: SHH360 0x82caaa20
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "jsh_idle_lookaround1";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Idle_Look1) // FUNCTION: SHH 0x10922210 // FUNCTION: SHH360 0x82caaa40

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Look1, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x109222b0 // FUNCTION: SHH360 0x82ca9e18
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Look1, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x109222d0 // FUNCTION: SHH360 0x82ca9e20


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Look1, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10922300 // FUNCTION: SHH360 0x82ca9e40
SCRIPT_SEQUENCE_TICK(seq_Josh_Idle_Look1, char_script_Joshua) // FUNCTION: SHH 0x10922320 // FUNCTION: SHH360 0x82ca9e48

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Idle_Look1) // FUNCTION: SHH360 0x82caba28



short sq_idx_Josh_Idle_Look2;
SCRIPT_SEQUENCE(seq_Josh_Idle_Look2, char_script_Joshua, "Josh_Idle_Look2", sq_idx_Josh_Idle_Look2) // FUNCTION: SHH 0x10922350 // FUNCTION: SHH360 0x82caba78

SCRIPT_SEQUENCE_INIT(seq_Josh_Idle_Look2) // FUNCTION: SHH 0x109223a0 // FUNCTION: SHH360 0x82caab00
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "jsh_idle_lookaround2";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Idle_Look2) // FUNCTION: SHH 0x109223d0 // FUNCTION: SHH360 0x82caab20

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Look2, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922470 // FUNCTION: SHH360 0x82ca9e50
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Look2, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x10922490 // FUNCTION: SHH360 0x82ca9e58


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Look2, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109224c0 // FUNCTION: SHH360 0x82ca9e78
SCRIPT_SEQUENCE_TICK(seq_Josh_Idle_Look2, char_script_Joshua) // FUNCTION: SHH 0x109224e0 // FUNCTION: SHH360 0x82ca9e80

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Idle_Look2) // FUNCTION: SHH360 0x82cabae0



short sq_idx_Josh_Idle_Sway;
SCRIPT_SEQUENCE(seq_Josh_Idle_Sway, char_script_Joshua, "Josh_Idle_Sway", sq_idx_Josh_Idle_Sway) // FUNCTION: SHH 0x10922510 // FUNCTION: SHH360 0x82cabb30

SCRIPT_SEQUENCE_INIT(seq_Josh_Idle_Sway) // FUNCTION: SHH 0x10922560 // FUNCTION: SHH360 0x82caabe0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "jsh_idle_sway";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Idle_Sway) // FUNCTION: SHH 0x10922590 // FUNCTION: SHH360 0x82caac08

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Sway, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922630 // FUNCTION: SHH360 0x82ca9e88
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Sway, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x10922650 // FUNCTION: SHH360 0x82ca9e90


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Idle_Sway, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10922680 // FUNCTION: SHH360 0x82ca9eb0
SCRIPT_SEQUENCE_TICK(seq_Josh_Idle_Sway, char_script_Joshua) // FUNCTION: SHH 0x109226a0 // FUNCTION: SHH360 0x82ca9eb8

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Idle_Sway) // FUNCTION: SHH360 0x82cabb98



short sq_idx_Josh_Cower;
SCRIPT_SEQUENCE(seq_Josh_Cower, char_script_Joshua, "Josh_Cower", sq_idx_Josh_Cower) // FUNCTION: SHH 0x109226d0 // FUNCTION: SHH360 0x82cabbe8

SCRIPT_SEQUENCE_INIT(seq_Josh_Cower) // FUNCTION: SHH 0x10922720 // FUNCTION: SHH360 0x82caacc8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "jsh_cower";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Cower) // FUNCTION: SHH 0x10922750 // FUNCTION: SHH360 0x82caacf0

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Cower, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x109227d0 // FUNCTION: SHH360 0x82ca9ec0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Cower, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109227f0 // FUNCTION: SHH360 0x82ca9ec8
SCRIPT_SEQUENCE_TICK(seq_Josh_Cower, char_script_Joshua) // FUNCTION: SHH 0x10922810 // FUNCTION: SHH360 0x82ca9ed0

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Cower) // FUNCTION: SHH360 0x82cabc50



short sq_idx_Josh_Cower_To_Idle;
SCRIPT_SEQUENCE(seq_Josh_Cower_To_Idle, char_script_Joshua, "Josh_Cower_To_Idle", sq_idx_Josh_Cower_To_Idle) // FUNCTION: SHH 0x10922840 // FUNCTION: SHH360 0x82cabca0

SCRIPT_SEQUENCE_INIT(seq_Josh_Cower_To_Idle) // FUNCTION: SHH 0x10922890 // FUNCTION: SHH360 0x82caad98
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "jsh_cowertoidle";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Cower_To_Idle) // FUNCTION: SHH 0x109228c0 // FUNCTION: SHH360 0x82caadb8

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Cower_To_Idle, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922960 // FUNCTION: SHH360 0x82ca9ed8
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Cower_To_Idle, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x10922980 // FUNCTION: SHH360 0x82ca9ee0


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Cower_To_Idle, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109229b0 // FUNCTION: SHH360 0x82ca9f00
SCRIPT_SEQUENCE_TICK(seq_Josh_Cower_To_Idle, char_script_Joshua) // FUNCTION: SHH 0x109229d0 // FUNCTION: SHH360 0x82ca9f08

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Cower_To_Idle) // FUNCTION: SHH360 0x82cabd08



short sq_idx_Josh_Drawing;
SCRIPT_SEQUENCE(seq_Josh_Drawing, char_script_Joshua, "Josh_Drawing", sq_idx_Josh_Drawing) // FUNCTION: SHH 0x10922a00 // FUNCTION: SHH360 0x82cabd58

SCRIPT_SEQUENCE_INIT(seq_Josh_Drawing) // FUNCTION: SHH 0x10922a50 // FUNCTION: SHH360 0x82caae78
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "jsh_drawonfloor";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Drawing) // FUNCTION: SHH 0x10922a80 // FUNCTION: SHH360 0x82caaea0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922b40 // FUNCTION: SHH360 0x82ca9f10
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M01_Crayon"), true, 0, false);) // FUNCTION: SHH 0x10922b60 // FUNCTION: SHH360 0x82ca9f18


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_Pack(c.Weapon_GetID("M01_Crayon"), false);) // FUNCTION: SHH 0x10922ba0 // FUNCTION: SHH360 0x82ca9f68


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10922bd0 // FUNCTION: SHH360 0x82ca9fb0
SCRIPT_SEQUENCE_TICK(seq_Josh_Drawing, char_script_Joshua) // FUNCTION: SHH 0x10922bf0 // FUNCTION: SHH360 0x82ca9fb8

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Drawing) // FUNCTION: SHH360 0x82cabdc0



short sq_idx_Josh_Drawing_To_Idle;
SCRIPT_SEQUENCE(seq_Josh_Drawing_To_Idle, char_script_Joshua, "Josh_Drawing_To_Idle", sq_idx_Josh_Drawing_To_Idle) // FUNCTION: SHH 0x10922c20 // FUNCTION: SHH360 0x82cabe10

SCRIPT_SEQUENCE_INIT(seq_Josh_Drawing_To_Idle) // FUNCTION: SHH 0x10922c70 // FUNCTION: SHH360 0x82caaf78
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "jsh_drawonfloortoidle";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Drawing_To_Idle) // FUNCTION: SHH 0x10922ca0 // FUNCTION: SHH360 0x82caaf98
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing_To_Idle, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922d40 // FUNCTION: SHH360 0x82ca9fc0
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing_To_Idle, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x10922d60 // FUNCTION: SHH360 0x82ca9fc8


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Drawing_To_Idle, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10922d90 // FUNCTION: SHH360 0x82ca9fe8
SCRIPT_SEQUENCE_TICK(seq_Josh_Drawing_To_Idle, char_script_Joshua) // FUNCTION: SHH 0x10922db0 // FUNCTION: SHH360 0x82ca9ff0

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Drawing_To_Idle) // FUNCTION: SHH360 0x82cabe78



short sq_idx_Josh_Beckon1;
SCRIPT_SEQUENCE(seq_Josh_Beckon1, char_script_Joshua, "Josh_Beckon1", sq_idx_Josh_Beckon1) // FUNCTION: SHH 0x10922de0 // FUNCTION: SHH360 0x82cabec8

SCRIPT_SEQUENCE_INIT(seq_Josh_Beckon1) // FUNCTION: SHH 0x10922e30 // FUNCTION: SHH360 0x82cab058
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "jsh_beckon1";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Beckon1) // FUNCTION: SHH 0x10922e60 // FUNCTION: SHH360 0x82cab078
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon1, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10922f00 // FUNCTION: SHH360 0x82ca9ff8
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon1, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x10922f20 // FUNCTION: SHH360 0x82caa000


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon1, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10922f50 // FUNCTION: SHH360 0x82caa020
SCRIPT_SEQUENCE_TICK(seq_Josh_Beckon1, char_script_Joshua) // FUNCTION: SHH 0x10922f70 // FUNCTION: SHH360 0x82caa028

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Beckon1) // FUNCTION: SHH360 0x82cabf30



short sq_idx_Josh_Beckon2;
SCRIPT_SEQUENCE(seq_Josh_Beckon2, char_script_Joshua, "Josh_Beckon2", sq_idx_Josh_Beckon2) // FUNCTION: SHH 0x10922fa0 // FUNCTION: SHH360 0x82cabf80

SCRIPT_SEQUENCE_INIT(seq_Josh_Beckon2) // FUNCTION: SHH 0x10922ff0 // FUNCTION: SHH360 0x82cab138
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "jsh_beckon2";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Beckon2) // FUNCTION: SHH 0x10923020 // FUNCTION: SHH360 0x82cab158

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon2, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x109230c0 // FUNCTION: SHH360 0x82caa030
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon2, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x109230e0 // FUNCTION: SHH360 0x82caa038


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon2, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10923110 // FUNCTION: SHH360 0x82caa058
SCRIPT_SEQUENCE_TICK(seq_Josh_Beckon2, char_script_Joshua) // FUNCTION: SHH 0x10923130 // FUNCTION: SHH360 0x82caa060

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Beckon2) // FUNCTION: SHH360 0x82cabfe8



short sq_idx_Josh_Beckon3;
SCRIPT_SEQUENCE(seq_Josh_Beckon3, char_script_Joshua, "Josh_Beckon3", sq_idx_Josh_Beckon3) // FUNCTION: SHH 0x10923160 // FUNCTION: SHH360 0x82cac038

SCRIPT_SEQUENCE_INIT(seq_Josh_Beckon3) // FUNCTION: SHH 0x109231b0 // FUNCTION: SHH360 0x82cab218
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "jsh_beckon3";

SCRIPT_SEQUENCE_EVENTS(seq_Josh_Beckon3) // FUNCTION: SHH 0x109231e0 // FUNCTION: SHH360 0x82cab238

	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon3, char_script_Joshua, TDummyCondition condition, ) // FUNCTION: SHH 0x10923280 // FUNCTION: SHH360 0x82caa068
	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon3, char_script_Joshua, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Josh_Idle, 0, 10, false);) // FUNCTION: SHH 0x109232a0 // FUNCTION: SHH360 0x82caa070


	SCRIPT_SEQUENCE_EVENT(seq_Josh_Beckon3, char_script_Joshua, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109232d0 // FUNCTION: SHH360 0x82caa090
SCRIPT_SEQUENCE_TICK(seq_Josh_Beckon3, char_script_Joshua) // FUNCTION: SHH 0x109232f0 // FUNCTION: SHH360 0x82caa098

SCRIPT_SEQUENCE_INSTANCE(seq_Josh_Beckon3) // FUNCTION: SHH360 0x82cac0a0

// FUNCTION: SHH360 0x831aa4c0 static ??__Eseq_Josh_WalkF_inst@seq_Josh_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aa538 static ??__Eseq_Josh_RunF_inst@seq_Josh_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aa5b0 static ??__Eseq_Josh_TurnL_90_inst@seq_Josh_TurnL_90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aa628 static ??__Eseq_Josh_TurnR_90_inst@seq_Josh_TurnR_90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aa6a0 static ??__Eseq_Josh_TurnL_180_inst@seq_Josh_TurnL_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aa718 static ??__Eseq_Josh_TurnR_180_inst@seq_Josh_TurnR_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aa790 static ??__Eseq_Josh_TurnR_180_torun_inst@seq_Josh_TurnR_180_torun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aa808 static ??__Eseq_Josh_TurnR_90_ToRun_inst@seq_Josh_TurnR_90_ToRun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aa880 static ??__Eseq_Josh_TurnL_90_ToRun_inst@seq_Josh_TurnL_90_ToRun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aa8f8 static ??__Eseq_Josh_Idle_inst@seq_Josh_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aa970 static ??__Eseq_Josh_Idle_Look1_inst@seq_Josh_Idle_Look1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aa9e8 static ??__Eseq_Josh_Idle_Look2_inst@seq_Josh_Idle_Look2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aaa60 static ??__Eseq_Josh_Idle_Sway_inst@seq_Josh_Idle_Sway_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aaad8 static ??__Eseq_Josh_Cower_inst@seq_Josh_Cower_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aab50 static ??__Eseq_Josh_Cower_To_Idle_inst@seq_Josh_Cower_To_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aabc8 static ??__Eseq_Josh_Drawing_inst@seq_Josh_Drawing_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aac40 static ??__Eseq_Josh_Drawing_To_Idle_inst@seq_Josh_Drawing_To_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aacb8 static ??__Eseq_Josh_Beckon1_inst@seq_Josh_Beckon1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aad30 static ??__Eseq_Josh_Beckon2_inst@seq_Josh_Beckon2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aada8 static ??__Eseq_Josh_Beckon3_inst@seq_Josh_Beckon3_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e97c0 static ??__Fseq_Josh_WalkF_inst@seq_Josh_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9818 static ??__Fseq_Josh_RunF_inst@seq_Josh_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9870 static ??__Fseq_Josh_TurnL_90_inst@seq_Josh_TurnL_90_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e98c8 static ??__Fseq_Josh_TurnR_90_inst@seq_Josh_TurnR_90_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9920 static ??__Fseq_Josh_TurnL_180_inst@seq_Josh_TurnL_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9978 static ??__Fseq_Josh_TurnR_180_inst@seq_Josh_TurnR_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e99d0 static ??__Fseq_Josh_TurnR_180_torun_inst@seq_Josh_TurnR_180_torun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9a28 static ??__Fseq_Josh_TurnR_90_ToRun_inst@seq_Josh_TurnR_90_ToRun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9a80 static ??__Fseq_Josh_TurnL_90_ToRun_inst@seq_Josh_TurnL_90_ToRun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9ad8 static ??__Fseq_Josh_Idle_inst@seq_Josh_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9b30 static ??__Fseq_Josh_Idle_Look1_inst@seq_Josh_Idle_Look1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9b88 static ??__Fseq_Josh_Idle_Look2_inst@seq_Josh_Idle_Look2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9be0 static ??__Fseq_Josh_Idle_Sway_inst@seq_Josh_Idle_Sway_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9c38 static ??__Fseq_Josh_Cower_inst@seq_Josh_Cower_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9c90 static ??__Fseq_Josh_Cower_To_Idle_inst@seq_Josh_Cower_To_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9ce8 static ??__Fseq_Josh_Drawing_inst@seq_Josh_Drawing_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9d40 static ??__Fseq_Josh_Drawing_To_Idle_inst@seq_Josh_Drawing_To_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9d98 static ??__Fseq_Josh_Beckon1_inst@seq_Josh_Beckon1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9df0 static ??__Fseq_Josh_Beckon2_inst@seq_Josh_Beckon2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9e48 static ??__Fseq_Josh_Beckon3_inst@seq_Josh_Beckon3_namespace@@YAXXZ
