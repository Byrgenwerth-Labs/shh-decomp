// SHV_Nightmare_SeqNavigation.cpp
#include "SHV_NightmareCharacter.h"










short sq_idx_Nightmare_Idle;
SCRIPT_SEQUENCE(seq_Nightmare_Idle, char_script_Nightmare, "Nightmare_Idle", sq_idx_Nightmare_Idle) // FUNCTION: SHH 0x10bc80d0 // FUNCTION: SHH360 0x82e8a6b8

SCRIPT_SEQUENCE_INIT(seq_Nightmare_Idle) // FUNCTION: SHH 0x10bc8120 // FUNCTION: SHH360 0x82e899a8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_Idle) // FUNCTION: SHH 0x10bc8150 // FUNCTION: SHH360 0x82e899d0

	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Idle, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc81d0 // FUNCTION: SHH360 0x82e89828
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Idle, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc81f0 // FUNCTION: SHH360 0x82e89830
SCRIPT_SEQUENCE_TICK(seq_Nightmare_Idle, char_script_Nightmare) // FUNCTION: SHH 0x10bc8210 // FUNCTION: SHH360 0x82e89838

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_Idle) // FUNCTION: SHH360 0x82e8a160




short sq_idx_Nightmare_Omni_Walk;
SCRIPT_SEQUENCE(seq_Nightmare_Omni_Walk, char_script_Nightmare, "Nightmare_Omni_Walk", sq_idx_Nightmare_Omni_Walk) // FUNCTION: SHH 0x10bc8240 // FUNCTION: SHH360 0x82e8a1b0

SCRIPT_SEQUENCE_INIT(seq_Nightmare_Omni_Walk) // FUNCTION: SHH 0x10bc8290 // FUNCTION: SHH360 0x82e89a78
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Knife_WalkF, ALX_Knife_WalkFR, ALX_Knife_WalkB, ALX_Knife_WalkFL, ALX_Knife_Idle, \t\t\t\t\t\t\t\t\tALX_Knife_RunF, ALX_Knife_RunFR, ALX_Knife_RunB, ALX_Knife_RunFL, ALX_Knife_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_Omni_Walk) // FUNCTION: SHH 0x10bc82e0 // FUNCTION: SHH360 0x82e89ab8

	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Omni_Walk, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc8360 // FUNCTION: SHH360 0x82e89840
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Omni_Walk, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8380 // FUNCTION: SHH360 0x82e89848
SCRIPT_SEQUENCE_TICK(seq_Nightmare_Omni_Walk, char_script_Nightmare) // FUNCTION: SHH 0x10bc83a0 // FUNCTION: SHH360 0x82e89850

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_Omni_Walk) // FUNCTION: SHH360 0x82e8a218



short sq_idx_Nightmare_Omni_Run;
SCRIPT_SEQUENCE(seq_Nightmare_Omni_Run, char_script_Nightmare, "Nightmare_Omni_Run", sq_idx_Nightmare_Omni_Run) // FUNCTION: SHH 0x10bc83d0 // FUNCTION: SHH360 0x82e8a268

SCRIPT_SEQUENCE_INIT(seq_Nightmare_Omni_Run) // FUNCTION: SHH 0x10bc8420 // FUNCTION: SHH360 0x82e89b60
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Knife_WalkF, ALX_Knife_WalkBR, ALX_Knife_WalkB, ALX_Knife_WalkBL, ALX_Knife_Idle, \t\t\t\t\t\t\t\t\tALX_Knife_RunF, ALX_Knife_RunBR, ALX_Knife_RunB, ALX_Knife_RunBL, ALX_Knife_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_Omni_Run) // FUNCTION: SHH 0x10bc8470 // FUNCTION: SHH360 0x82e89ba0

	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Omni_Run, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc84f0 // FUNCTION: SHH360 0x82e89858
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Omni_Run, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8510 // FUNCTION: SHH360 0x82e89860
SCRIPT_SEQUENCE_TICK(seq_Nightmare_Omni_Run, char_script_Nightmare) // FUNCTION: SHH 0x10bc8530 // FUNCTION: SHH360 0x82e89868

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_Omni_Run) // FUNCTION: SHH360 0x82e8a2d0




short sq_idx_Nightmare_TurnL;
SCRIPT_SEQUENCE(seq_Nightmare_TurnL, char_script_Nightmare, "Nightmare_TurnL", sq_idx_Nightmare_TurnL) // FUNCTION: SHH 0x10bc8560 // FUNCTION: SHH360 0x82e8a320

SCRIPT_SEQUENCE_INIT(seq_Nightmare_TurnL) // FUNCTION: SHH 0x10bc85b0 // FUNCTION: SHH360 0x82e89c48
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_TurnL) // FUNCTION: SHH 0x10bc85f0 // FUNCTION: SHH360 0x82e89c80
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc86b0 // FUNCTION: SHH360 0x82e89870
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10bc86d0 // FUNCTION: SHH360 0x82e89878


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10bc8700 // FUNCTION: SHH360 0x82e89890


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8730 // FUNCTION: SHH360 0x82e898a8
SCRIPT_SEQUENCE_TICK(seq_Nightmare_TurnL, char_script_Nightmare) // FUNCTION: SHH 0x10bc8750 // FUNCTION: SHH360 0x82e898b0

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_TurnL) // FUNCTION: SHH360 0x82e8a388



short sq_idx_Nightmare_TurnR;
SCRIPT_SEQUENCE(seq_Nightmare_TurnR, char_script_Nightmare, "Nightmare_TurnR", sq_idx_Nightmare_TurnR) // FUNCTION: SHH 0x10bc8780 // FUNCTION: SHH360 0x82e8a3d8

SCRIPT_SEQUENCE_INIT(seq_Nightmare_TurnR) // FUNCTION: SHH 0x10bc87d0 // FUNCTION: SHH360 0x82e89d58
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_TurnR) // FUNCTION: SHH 0x10bc8810 // FUNCTION: SHH360 0x82e89d90
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc88d0 // FUNCTION: SHH360 0x82e898b8
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10bc88f0 // FUNCTION: SHH360 0x82e898c0


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10bc8920 // FUNCTION: SHH360 0x82e898d8


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8950 // FUNCTION: SHH360 0x82e898f0
SCRIPT_SEQUENCE_TICK(seq_Nightmare_TurnR, char_script_Nightmare) // FUNCTION: SHH 0x10bc8970 // FUNCTION: SHH360 0x82e898f8

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_TurnR) // FUNCTION: SHH360 0x82e8a440




short sq_idx_Nightmare_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Nightmare_Omni_Stalk, char_script_Nightmare, "Nightmare_Omni_Stalk", sq_idx_Nightmare_Omni_Stalk) // FUNCTION: SHH 0x10bc89a0 // FUNCTION: SHH360 0x82e8a490

SCRIPT_SEQUENCE_INIT(seq_Nightmare_Omni_Stalk) // FUNCTION: SHH 0x10bc89f0 // FUNCTION: SHH360 0x82e89e68
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "ALX_Knife_StalkF, ALX_Knife_StalkR, ALX_Knife_StalkB, ALX_Knife_StalkL, ALX_Knife_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_Omni_Stalk) // FUNCTION: SHH 0x10bc8a30 // FUNCTION: SHH360 0x82e89e98

	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Omni_Stalk, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc8ab0 // FUNCTION: SHH360 0x82e89900
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Omni_Stalk, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8ad0 // FUNCTION: SHH360 0x82e89908
SCRIPT_SEQUENCE_TICK(seq_Nightmare_Omni_Stalk, char_script_Nightmare) // FUNCTION: SHH 0x10bc8af0 // FUNCTION: SHH360 0x82e89910

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_Omni_Stalk) // FUNCTION: SHH360 0x82e8a4f8



short sq_idx_Nightmare_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_Nightmare_TurnL_Stalk, char_script_Nightmare, "Nightmare_TurnL_Stalk", sq_idx_Nightmare_TurnL_Stalk) // FUNCTION: SHH 0x10bc8b20 // FUNCTION: SHH360 0x82e8a548

SCRIPT_SEQUENCE_INIT(seq_Nightmare_TurnL_Stalk) // FUNCTION: SHH 0x10bc8b70 // FUNCTION: SHH360 0x82e89f40
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_TurnL_Stalk) // FUNCTION: SHH 0x10bc8bb0 // FUNCTION: SHH360 0x82e89f78
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL_Stalk, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc8c70 // FUNCTION: SHH360 0x82e89918
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL_Stalk, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10bc8c90 // FUNCTION: SHH360 0x82e89920


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL_Stalk, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10bc8cc0 // FUNCTION: SHH360 0x82e89938


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnL_Stalk, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8cf0 // FUNCTION: SHH360 0x82e89950
SCRIPT_SEQUENCE_TICK(seq_Nightmare_TurnL_Stalk, char_script_Nightmare) // FUNCTION: SHH 0x10bc8d10 // FUNCTION: SHH360 0x82e89958

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_TurnL_Stalk) // FUNCTION: SHH360 0x82e8a5b0



short sq_idx_Nightmare_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_Nightmare_TurnR_Stalk, char_script_Nightmare, "Nightmare_TurnR_Stalk", sq_idx_Nightmare_TurnR_Stalk) // FUNCTION: SHH 0x10bc8d40 // FUNCTION: SHH360 0x82e8a600

SCRIPT_SEQUENCE_INIT(seq_Nightmare_TurnR_Stalk) // FUNCTION: SHH 0x10bc8d90 // FUNCTION: SHH360 0x82e8a050
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_TurnR_Stalk) // FUNCTION: SHH 0x10bc8dd0 // FUNCTION: SHH360 0x82e8a088
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR_Stalk, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc8e90 // FUNCTION: SHH360 0x82e89960
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR_Stalk, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10bc8eb0 // FUNCTION: SHH360 0x82e89968


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR_Stalk, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10bc8ee0 // FUNCTION: SHH360 0x82e89980


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_TurnR_Stalk, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc8f10 // FUNCTION: SHH360 0x82e89998
SCRIPT_SEQUENCE_TICK(seq_Nightmare_TurnR_Stalk, char_script_Nightmare) // FUNCTION: SHH 0x10bc8f30 // FUNCTION: SHH360 0x82e899a0

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_TurnR_Stalk) // FUNCTION: SHH360 0x82e8a668

// FUNCTION: SHH360 0x831e4168 static ??__Eseq_Nightmare_Idle_inst@seq_Nightmare_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e41e0 static ??__Eseq_Nightmare_Omni_Walk_inst@seq_Nightmare_Omni_Walk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e4258 static ??__Eseq_Nightmare_Omni_Run_inst@seq_Nightmare_Omni_Run_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e42d0 static ??__Eseq_Nightmare_TurnL_inst@seq_Nightmare_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e4348 static ??__Eseq_Nightmare_TurnR_inst@seq_Nightmare_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e43c0 static ??__Eseq_Nightmare_Omni_Stalk_inst@seq_Nightmare_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e4438 static ??__Eseq_Nightmare_TurnL_Stalk_inst@seq_Nightmare_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e44b0 static ??__Eseq_Nightmare_TurnR_Stalk_inst@seq_Nightmare_TurnR_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313af0 static ??__Fseq_Nightmare_Idle_inst@seq_Nightmare_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313b48 static ??__Fseq_Nightmare_Omni_Walk_inst@seq_Nightmare_Omni_Walk_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313ba0 static ??__Fseq_Nightmare_Omni_Run_inst@seq_Nightmare_Omni_Run_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313bf8 static ??__Fseq_Nightmare_TurnL_inst@seq_Nightmare_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313c50 static ??__Fseq_Nightmare_TurnR_inst@seq_Nightmare_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313ca8 static ??__Fseq_Nightmare_Omni_Stalk_inst@seq_Nightmare_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313d00 static ??__Fseq_Nightmare_TurnL_Stalk_inst@seq_Nightmare_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313d58 static ??__Fseq_Nightmare_TurnR_Stalk_inst@seq_Nightmare_TurnR_Stalk_namespace@@YAXXZ
