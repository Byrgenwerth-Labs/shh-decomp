// SHV_MeatSack_SeqNav.cpp
#include "SHV_MeatsackCharacter.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"








short sq_idx_MeatSack_Idle;
SCRIPT_SEQUENCE(seq_MeatSack_Idle, char_script_Meatsack, "MeatSack_Idle", sq_idx_MeatSack_Idle) // FUNCTION: SHH 0x10abf0c0 // FUNCTION: SHH360 0x82dd07b0
SCRIPT_SEQUENCE_INIT(seq_MeatSack_Idle) // FUNCTION: SHH 0x10abf110 // FUNCTION: SHH360 0x82dd0008
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "Sak_Idle_01";

SCRIPT_SEQUENCE_EVENTS(seq_MeatSack_Idle) // FUNCTION: SHH 0x10abf140 // FUNCTION: SHH360 0x82dd0030
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Idle, char_script_Meatsack, TDummyCondition condition, ) // FUNCTION: SHH 0x10abf1c0 // FUNCTION: SHH360 0x82dcfe70
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Idle, char_script_Meatsack, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abf1e0 // FUNCTION: SHH360 0x82dcfe78
SCRIPT_SEQUENCE_TICK(seq_MeatSack_Idle, char_script_Meatsack) // FUNCTION: SHH 0x10abf200 // FUNCTION: SHH360 0x82dcfe80

SCRIPT_SEQUENCE_INSTANCE(seq_MeatSack_Idle) // FUNCTION: SHH360 0x82dd0480



short sq_idx_MeatSack_R1;
SCRIPT_SEQUENCE(seq_MeatSack_R1, char_script_Meatsack, "MeatSack_R1", sq_idx_MeatSack_R1) // FUNCTION: SHH 0x10abf230 // FUNCTION: SHH360 0x82dd04d0
SCRIPT_SEQUENCE_INIT(seq_MeatSack_R1) // FUNCTION: SHH 0x10abf280 // FUNCTION: SHH360 0x82dd00d8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_reaction);
	m_animName = "Sak_R1";

SCRIPT_SEQUENCE_EVENTS(seq_MeatSack_R1) // FUNCTION: SHH 0x10abf2b0 // FUNCTION: SHH360 0x82dd0100
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_R1, char_script_Meatsack, TDummyCondition condition, ) // FUNCTION: SHH 0x10abf350 // FUNCTION: SHH360 0x82dcfe88
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_R1, char_script_Meatsack, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abf370 // FUNCTION: SHH360 0x82dcfe90


	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_R1, char_script_Meatsack, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abf3a0 // FUNCTION: SHH360 0x82dcfea0
SCRIPT_SEQUENCE_TICK(seq_MeatSack_R1, char_script_Meatsack) // FUNCTION: SHH 0x10abf3c0 // FUNCTION: SHH360 0x82dcfea8

SCRIPT_SEQUENCE_INSTANCE(seq_MeatSack_R1) // FUNCTION: SHH360 0x82dd0538



short sq_idx_MeatSack_R2;
SCRIPT_SEQUENCE(seq_MeatSack_R2, char_script_Meatsack, "MeatSack_R2", sq_idx_MeatSack_R2) // FUNCTION: SHH 0x10abf3f0 // FUNCTION: SHH360 0x82dd0588
SCRIPT_SEQUENCE_INIT(seq_MeatSack_R2) // FUNCTION: SHH 0x10abf440 // FUNCTION: SHH360 0x82dd01c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_reaction);
	m_animName = "Sak_R2";

SCRIPT_SEQUENCE_EVENTS(seq_MeatSack_R2) // FUNCTION: SHH 0x10abf470 // FUNCTION: SHH360 0x82dd01e8
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_R2, char_script_Meatsack, TDummyCondition condition, ) // FUNCTION: SHH 0x10abf510 // FUNCTION: SHH360 0x82dcfeb0
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_R2, char_script_Meatsack, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abf530 // FUNCTION: SHH360 0x82dcfeb8


	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_R2, char_script_Meatsack, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abf560 // FUNCTION: SHH360 0x82dcfec8
SCRIPT_SEQUENCE_TICK(seq_MeatSack_R2, char_script_Meatsack) // FUNCTION: SHH 0x10abf580 // FUNCTION: SHH360 0x82dcfed0

SCRIPT_SEQUENCE_INSTANCE(seq_MeatSack_R2) // FUNCTION: SHH360 0x82dd05f0



short sq_idx_MeatSack_Raise;
SCRIPT_SEQUENCE(seq_MeatSack_Raise, char_script_Meatsack, "MeatSack_Raise", sq_idx_MeatSack_Raise) // FUNCTION: SHH 0x10abf5b0 // FUNCTION: SHH360 0x82dd0640
SCRIPT_SEQUENCE_INIT(seq_MeatSack_Raise) // FUNCTION: SHH 0x10abf600 // FUNCTION: SHH360 0x82dd02a8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sak_updown_01";

SCRIPT_SEQUENCE_EVENTS(seq_MeatSack_Raise) // FUNCTION: SHH 0x10abf630 // FUNCTION: SHH360 0x82dd02c8
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Raise, char_script_Meatsack, TDummyCondition condition, ) // FUNCTION: SHH 0x10abf6d0 // FUNCTION: SHH360 0x82dcfed8
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Raise, char_script_Meatsack, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, c.giRandom(0, c.GetAnimationLastFrame(c.sIdle)), 10, false);) // FUNCTION: SHH 0x10abf6f0 // FUNCTION: SHH360 0x82dcfee0


	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Raise, char_script_Meatsack, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abf740 // FUNCTION: SHH360 0x82dcff40
SCRIPT_SEQUENCE_TICK(seq_MeatSack_Raise, char_script_Meatsack) // FUNCTION: SHH 0x10abf760 // FUNCTION: SHH360 0x82dcff48

SCRIPT_SEQUENCE_INSTANCE(seq_MeatSack_Raise) // FUNCTION: SHH360 0x82dd06a8



short sq_idx_MeatSack_Death;
SCRIPT_SEQUENCE(seq_MeatSack_Death, char_script_Meatsack, "MeatSack_Death", sq_idx_MeatSack_Death) // FUNCTION: SHH 0x10abf790 // FUNCTION: SHH360 0x82dd06f8
SCRIPT_SEQUENCE_INIT(seq_MeatSack_Death) // FUNCTION: SHH 0x10abf7e0 // FUNCTION: SHH360 0x82dd0388
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sak_death";

SCRIPT_SEQUENCE_EVENTS(seq_MeatSack_Death) // FUNCTION: SHH 0x10abf810 // FUNCTION: SHH360 0x82dd03a8
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Death, char_script_Meatsack, TDummyCondition condition, ) // FUNCTION: SHH 0x10abf8d0 // FUNCTION: SHH360 0x82dcff50
	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Death, char_script_Meatsack, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Died"), TIDStringLiteral("meetbag_joint5"));) // FUNCTION: SHH 0x10abf8f0 // FUNCTION: SHH360 0x82dcff58

	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Death, char_script_Meatsack, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abf9e0 // FUNCTION: SHH360 0x82dcffe8


	SCRIPT_SEQUENCE_EVENT(seq_MeatSack_Death, char_script_Meatsack, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abfa10 // FUNCTION: SHH360 0x82dcfff8
SCRIPT_SEQUENCE_TICK(seq_MeatSack_Death, char_script_Meatsack) // FUNCTION: SHH 0x10abfa30 // FUNCTION: SHH360 0x82dd0000

SCRIPT_SEQUENCE_INSTANCE(seq_MeatSack_Death) // FUNCTION: SHH360 0x82dd0760

// FUNCTION: SHH360 0x831cd7a0 static ??__Eseq_MeatSack_Idle_inst@seq_MeatSack_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd818 static ??__Eseq_MeatSack_R1_inst@seq_MeatSack_R1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd890 static ??__Eseq_MeatSack_R2_inst@seq_MeatSack_R2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd908 static ??__Eseq_MeatSack_Raise_inst@seq_MeatSack_Raise_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd980 static ??__Eseq_MeatSack_Death_inst@seq_MeatSack_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x833031f0 static ??__Fseq_MeatSack_Idle_inst@seq_MeatSack_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303248 static ??__Fseq_MeatSack_R1_inst@seq_MeatSack_R1_namespace@@YAXXZ
// FUNCTION: SHH360 0x833032a0 static ??__Fseq_MeatSack_R2_inst@seq_MeatSack_R2_namespace@@YAXXZ
// FUNCTION: SHH360 0x833032f8 static ??__Fseq_MeatSack_Raise_inst@seq_MeatSack_Raise_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303350 static ??__Fseq_MeatSack_Death_inst@seq_MeatSack_Death_namespace@@YAXXZ
