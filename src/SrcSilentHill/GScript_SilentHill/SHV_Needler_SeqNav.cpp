// SHV_Needler_SeqNav.cpp
#include "SHV_NeedlerCharacter.h"
#include "AutoGenCharSeq.h"
#include "../../SrcCore/GCore/AIBrain.h"












short sq_idx_Needler_Idle;
SCRIPT_SEQUENCE(seq_Needler_Idle, char_script_Needler, "Needler_Idle", sq_idx_Needler_Idle) // FUNCTION: SHH 0x10a03990 // FUNCTION: SHH360 0x82d542d0

SCRIPT_SEQUENCE_INIT(seq_Needler_Idle) // FUNCTION: SHH 0x10a039e0 // FUNCTION: SHH360 0x82d50c68
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "NDL_Idle";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Idle) // FUNCTION: SHH 0x10a03a20 // FUNCTION: SHH360 0x82d50ca0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Idle, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a03ac0 // FUNCTION: SHH360 0x82d4fd30
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Idle, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bAllowCeilingBoundToggle = false;) // FUNCTION: SHH 0x10a03ae0 // FUNCTION: SHH360 0x82d4fd38
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Idle, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a03b00 // FUNCTION: SHH360 0x82d4fd48
SCRIPT_SEQUENCE_TICK(seq_Needler_Idle, char_script_Needler) // FUNCTION: SHH 0x10a03b20 // FUNCTION: SHH360 0x82d4fd50

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Idle) // FUNCTION: SHH360 0x82d52fd0




short sq_idx_Needler_Idle_TempStun;
SCRIPT_SEQUENCE(seq_Needler_Idle_TempStun, char_script_Needler, "Needler_Idle_TempStun", sq_idx_Needler_Idle_TempStun) // FUNCTION: SHH 0x10a03b50 // FUNCTION: SHH360 0x82d53020

SCRIPT_SEQUENCE_INIT(seq_Needler_Idle_TempStun) // FUNCTION: SHH 0x10a03ba0 // FUNCTION: SHH360 0x82d50d60
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ndl_stun_state";

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Idle_TempStun) // FUNCTION: SHH 0x10a03bd0 // FUNCTION: SHH360 0x82d50d80
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Idle_TempStun, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a03c70 // FUNCTION: SHH360 0x82d4fd58
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Idle_TempStun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) // FUNCTION: SHH 0x10a03c90 // FUNCTION: SHH360 0x82d4fd60


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Idle_TempStun, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a03cc0 // FUNCTION: SHH360 0x82d4fd70
SCRIPT_SEQUENCE_TICK(seq_Needler_Idle_TempStun, char_script_Needler) // FUNCTION: SHH 0x10a03ce0 // FUNCTION: SHH360 0x82d4fd78

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Idle_TempStun) // FUNCTION: SHH360 0x82d53088



























short sq_idx_Needler_TurnL;
SCRIPT_SEQUENCE(seq_Needler_TurnL, char_script_Needler, "Needler_TurnL", sq_idx_Needler_TurnL) SCRIPT_SEQUENCE_INIT(seq_Needler_TurnL) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "NDL_TurnL"; SCRIPT_SEQUENCE_EVENTS(seq_Needler_TurnL) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnL, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true;) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false;) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnL, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Needler_TurnL, char_script_Needler) SCRIPT_SEQUENCE_INSTANCE(seq_Needler_TurnL) short sq_idx_Needler_TurnR; // FUNCTION: SHH 0x10a03d10 // FUNCTION: SHH 0x10a03d60 // FUNCTION: SHH 0x10a03d90 // FUNCTION: SHH 0x10a03e70 // FUNCTION: SHH 0x10a03e90 // FUNCTION: SHH 0x10a03eb0 // FUNCTION: SHH 0x10a03ed0 // FUNCTION: SHH 0x10a03f00 // FUNCTION: SHH 0x10a03f20 // FUNCTION: SHH360 0x82d530d8 // FUNCTION: SHH360 0x82d50e40 // FUNCTION: SHH360 0x82d50e60 // FUNCTION: SHH360 0x82d4fd80 // FUNCTION: SHH360 0x82d4fd88 // FUNCTION: SHH360 0x82d4fd98 // FUNCTION: SHH360 0x82d4fda8 // FUNCTION: SHH360 0x82d4fdb8 // FUNCTION: SHH360 0x82d4fdc0 // FUNCTION: SHH360 0x82d53140
SCRIPT_SEQUENCE(seq_Needler_TurnR, char_script_Needler, "Needler_TurnR", sq_idx_Needler_TurnR) SCRIPT_SEQUENCE_INIT(seq_Needler_TurnR) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "NDL_TurnR"; SCRIPT_SEQUENCE_EVENTS(seq_Needler_TurnR) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnR, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true;) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false;) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Needler_TurnR, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Needler_TurnR, char_script_Needler) SCRIPT_SEQUENCE_INSTANCE(seq_Needler_TurnR) // FUNCTION: SHH 0x10a03f50 // FUNCTION: SHH 0x10a03fa0 // FUNCTION: SHH 0x10a03fd0 // FUNCTION: SHH 0x10a040b0 // FUNCTION: SHH 0x10a040d0 // FUNCTION: SHH 0x10a040f0 // FUNCTION: SHH 0x10a04110 // FUNCTION: SHH 0x10a04140 // FUNCTION: SHH 0x10a04160 // FUNCTION: SHH360 0x82d53190 // FUNCTION: SHH360 0x82d50f50 // FUNCTION: SHH360 0x82d50f70 // FUNCTION: SHH360 0x82d4fdc8 // FUNCTION: SHH360 0x82d4fdd0 // FUNCTION: SHH360 0x82d4fde0 // FUNCTION: SHH360 0x82d4fdf0 // FUNCTION: SHH360 0x82d4fe00 // FUNCTION: SHH360 0x82d4fe08 // FUNCTION: SHH360 0x82d531f8











short sq_idx_Needler_WalkF;
SCRIPT_SEQUENCE(seq_Needler_WalkF, char_script_Needler, "Needler_WalkF", sq_idx_Needler_WalkF) // FUNCTION: SHH 0x10a04190 // FUNCTION: SHH360 0x82d53248

SCRIPT_SEQUENCE_INIT(seq_Needler_WalkF) // FUNCTION: SHH 0x10a041e0 // FUNCTION: SHH360 0x82d51060
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "NDL_StalkF";


SCRIPT_SEQUENCE_EVENTS(seq_Needler_WalkF) // FUNCTION: SHH 0x10a04220 // FUNCTION: SHH360 0x82d51098

	SCRIPT_SEQUENCE_EVENT(seq_Needler_WalkF, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a042a0 // FUNCTION: SHH360 0x82d4fe10
	SCRIPT_SEQUENCE_EVENT(seq_Needler_WalkF, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a042c0 // FUNCTION: SHH360 0x82d4fe18
SCRIPT_SEQUENCE_TICK(seq_Needler_WalkF, char_script_Needler) // FUNCTION: SHH 0x10a042e0 // FUNCTION: SHH360 0x82d4fe20

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_WalkF) // FUNCTION: SHH360 0x82d532b0



short sq_idx_Needler_RunF;
SCRIPT_SEQUENCE(seq_Needler_RunF, char_script_Needler, "Needler_RunF", sq_idx_Needler_RunF) // FUNCTION: SHH 0x10a04310 // FUNCTION: SHH360 0x82d53300

SCRIPT_SEQUENCE_INIT(seq_Needler_RunF) // FUNCTION: SHH 0x10a04360 // FUNCTION: SHH360 0x82d51140
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "NDL_Run";

SCRIPT_SEQUENCE_EVENTS(seq_Needler_RunF) // FUNCTION: SHH 0x10a043a0 // FUNCTION: SHH360 0x82d51178

	SCRIPT_SEQUENCE_EVENT(seq_Needler_RunF, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a04420 // FUNCTION: SHH360 0x82d4fe28
	SCRIPT_SEQUENCE_EVENT(seq_Needler_RunF, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a04440 // FUNCTION: SHH360 0x82d4fe30
SCRIPT_SEQUENCE_TICK(seq_Needler_RunF, char_script_Needler) // FUNCTION: SHH 0x10a04460 // FUNCTION: SHH360 0x82d4fe38

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_RunF) // FUNCTION: SHH360 0x82d53368









short sq_idx_Needler_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Needler_Omni_Stalk, char_script_Needler, "Needler_Omni_Stalk", sq_idx_Needler_Omni_Stalk) // FUNCTION: SHH 0x10a04490 // FUNCTION: SHH360 0x82d533b8

SCRIPT_SEQUENCE_INIT(seq_Needler_Omni_Stalk) // FUNCTION: SHH 0x10a044e0 // FUNCTION: SHH360 0x82d51220
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "NDL_StalkF, NDL_StalkR, NDL_StalkB, NDL_StalkL, NDL_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Omni_Stalk) // FUNCTION: SHH 0x10a04520 // FUNCTION: SHH360 0x82d51250

	SCRIPT_SEQUENCE_EVENT(seq_Needler_Omni_Stalk, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a045a0 // FUNCTION: SHH360 0x82d4fe40
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Omni_Stalk, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a045c0 // FUNCTION: SHH360 0x82d4fe48
SCRIPT_SEQUENCE_TICK(seq_Needler_Omni_Stalk, char_script_Needler) // FUNCTION: SHH 0x10a045e0 // FUNCTION: SHH360 0x82d4fe50

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Omni_Stalk) // FUNCTION: SHH360 0x82d53420

























































short sq_idx_NDL_IMS_4ftWall_Climb;
SCRIPT_SEQUENCE(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, "NDL_IMS_4ftWall_Climb", sq_idx_NDL_IMS_4ftWall_Climb) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_4ftWall_Climb) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "NDL_Ledge_Up4"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_4ftWall_Climb) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_4ftWall_Climb, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_4ftWall_Climb) short sq_idx_NDL_IMS_4ftWall_Descend; // FUNCTION: SHH 0x10a04610 // FUNCTION: SHH 0x10a04660 // FUNCTION: SHH 0x10a046b0 // FUNCTION: SHH 0x10a04830 // FUNCTION: SHH 0x10a04850 // FUNCTION: SHH 0x10a04870 // FUNCTION: SHH 0x10a048a0 // FUNCTION: SHH 0x10a048d0 // FUNCTION: SHH 0x10a048f0 // FUNCTION: SHH 0x10a04940 // FUNCTION: SHH 0x10a04960 // FUNCTION: SHH360 0x82d53470 // FUNCTION: SHH360 0x82d512f8 // FUNCTION: SHH360 0x82d51338 // FUNCTION: SHH360 0x82d4fe58 // FUNCTION: SHH360 0x82d4fe60 // FUNCTION: SHH360 0x82d4fe68 // FUNCTION: SHH360 0x82d4fea0 // FUNCTION: SHH360 0x82d4feb0 // FUNCTION: SHH360 0x82d4feb8 // FUNCTION: SHH360 0x82d4fec0 // FUNCTION: SHH360 0x82d4fec8 // FUNCTION: SHH360 0x82d534d8
SCRIPT_SEQUENCE(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, "NDL_IMS_4ftWall_Descend", sq_idx_NDL_IMS_4ftWall_Descend) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_4ftWall_Descend) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "NDL_Ledge_Down4"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_4ftWall_Descend) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_4ftWall_Descend, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_4ftWall_Descend, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_4ftWall_Descend) short sq_idx_NDL_IMS_8ftWall_Climb; // FUNCTION: SHH 0x10a049b0 // FUNCTION: SHH 0x10a04a00 // FUNCTION: SHH 0x10a04a50 // FUNCTION: SHH 0x10a04bd0 // FUNCTION: SHH 0x10a04bf0 // FUNCTION: SHH 0x10a04c10 // FUNCTION: SHH 0x10a04c40 // FUNCTION: SHH 0x10a04c70 // FUNCTION: SHH 0x10a04c90 // FUNCTION: SHH 0x10a04ce0 // FUNCTION: SHH 0x10a04d00 // FUNCTION: SHH360 0x82d53528 // FUNCTION: SHH360 0x82d514a8 // FUNCTION: SHH360 0x82d514e8 // FUNCTION: SHH360 0x82d4ff10 // FUNCTION: SHH360 0x82d4ff18 // FUNCTION: SHH360 0x82d4ff20 // FUNCTION: SHH360 0x82d4ff58 // FUNCTION: SHH360 0x82d4ff68 // FUNCTION: SHH360 0x82d4ff70 // FUNCTION: SHH360 0x82d4ff78 // FUNCTION: SHH360 0x82d4ff80 // FUNCTION: SHH360 0x82d53590
SCRIPT_SEQUENCE(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, "NDL_IMS_8ftWall_Climb", sq_idx_NDL_IMS_8ftWall_Climb) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_8ftWall_Climb) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "NDL_Ledge_Up8"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_8ftWall_Climb) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_8ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_8ftWall_Climb, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_8ftWall_Climb) short sq_idx_NDL_IMS_12ftWall_Climb; // FUNCTION: SHH 0x10a04d50 // FUNCTION: SHH 0x10a04da0 // FUNCTION: SHH 0x10a04df0 // FUNCTION: SHH 0x10a04f70 // FUNCTION: SHH 0x10a04f90 // FUNCTION: SHH 0x10a04fb0 // FUNCTION: SHH 0x10a04fe0 // FUNCTION: SHH 0x10a05010 // FUNCTION: SHH 0x10a05030 // FUNCTION: SHH 0x10a05080 // FUNCTION: SHH 0x10a050a0 // FUNCTION: SHH360 0x82d535e0 // FUNCTION: SHH360 0x82d51658 // FUNCTION: SHH360 0x82d51698 // FUNCTION: SHH360 0x82d4ffc8 // FUNCTION: SHH360 0x82d4ffd0 // FUNCTION: SHH360 0x82d4ffd8 // FUNCTION: SHH360 0x82d50010 // FUNCTION: SHH360 0x82d50020 // FUNCTION: SHH360 0x82d50028 // FUNCTION: SHH360 0x82d50030 // FUNCTION: SHH360 0x82d50038 // FUNCTION: SHH360 0x82d53648
SCRIPT_SEQUENCE(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, "NDL_IMS_12ftWall_Climb", sq_idx_NDL_IMS_12ftWall_Climb) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_12ftWall_Climb) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "NDL_Ledge_Up12"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_12ftWall_Climb) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_12ftWall_Climb, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_12ftWall_Climb, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_12ftWall_Climb) short sq_idx_NDL_IMS_WallHole_Emerge; // FUNCTION: SHH 0x10a050f0 // FUNCTION: SHH 0x10a05140 // FUNCTION: SHH 0x10a05190 // FUNCTION: SHH 0x10a05310 // FUNCTION: SHH 0x10a05330 // FUNCTION: SHH 0x10a05350 // FUNCTION: SHH 0x10a05380 // FUNCTION: SHH 0x10a053b0 // FUNCTION: SHH 0x10a053d0 // FUNCTION: SHH 0x10a05420 // FUNCTION: SHH 0x10a05440 // FUNCTION: SHH360 0x82d53698 // FUNCTION: SHH360 0x82d51808 // FUNCTION: SHH360 0x82d51848 // FUNCTION: SHH360 0x82d50080 // FUNCTION: SHH360 0x82d50088 // FUNCTION: SHH360 0x82d50090 // FUNCTION: SHH360 0x82d500c8 // FUNCTION: SHH360 0x82d500d8 // FUNCTION: SHH360 0x82d500e0 // FUNCTION: SHH360 0x82d500e8 // FUNCTION: SHH360 0x82d500f0 // FUNCTION: SHH360 0x82d53700
SCRIPT_SEQUENCE(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, "NDL_IMS_WallHole_Emerge", sq_idx_NDL_IMS_WallHole_Emerge) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_WallHole_Emerge) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "IMS_NDL_HoleEmerge_Wall"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_WallHole_Emerge) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_WallHole_Emerge, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_WallHole_Emerge, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_WallHole_Emerge) short sq_idx_NDL_IMS_FloorHole_Emerge; // FUNCTION: SHH 0x10a05490 // FUNCTION: SHH 0x10a054e0 // FUNCTION: SHH 0x10a05530 // FUNCTION: SHH 0x10a056b0 // FUNCTION: SHH 0x10a056d0 // FUNCTION: SHH 0x10a056f0 // FUNCTION: SHH 0x10a05720 // FUNCTION: SHH 0x10a05750 // FUNCTION: SHH 0x10a05770 // FUNCTION: SHH 0x10a057c0 // FUNCTION: SHH 0x10a057e0 // FUNCTION: SHH360 0x82d53750 // FUNCTION: SHH360 0x82d519b8 // FUNCTION: SHH360 0x82d519f8 // FUNCTION: SHH360 0x82d50138 // FUNCTION: SHH360 0x82d50140 // FUNCTION: SHH360 0x82d50148 // FUNCTION: SHH360 0x82d50180 // FUNCTION: SHH360 0x82d50190 // FUNCTION: SHH360 0x82d50198 // FUNCTION: SHH360 0x82d501a0 // FUNCTION: SHH360 0x82d501a8 // FUNCTION: SHH360 0x82d537b8
SCRIPT_SEQUENCE(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, "NDL_IMS_FloorHole_Emerge", sq_idx_NDL_IMS_FloorHole_Emerge) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_FloorHole_Emerge) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "IMS_NDL_HoleEmerge_Floor"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_FloorHole_Emerge) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_FloorHole_Emerge, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_FloorHole_Emerge) short sq_idx_NDL_IMS_CeilHole_Emerge; // FUNCTION: SHH 0x10a05830 // FUNCTION: SHH 0x10a05880 // FUNCTION: SHH 0x10a058d0 // FUNCTION: SHH 0x10a05a50 // FUNCTION: SHH 0x10a05a70 // FUNCTION: SHH 0x10a05a90 // FUNCTION: SHH 0x10a05ac0 // FUNCTION: SHH 0x10a05af0 // FUNCTION: SHH 0x10a05b10 // FUNCTION: SHH 0x10a05b60 // FUNCTION: SHH 0x10a05b80 // FUNCTION: SHH360 0x82d53808 // FUNCTION: SHH360 0x82d51b68 // FUNCTION: SHH360 0x82d51ba8 // FUNCTION: SHH360 0x82d501f0 // FUNCTION: SHH360 0x82d501f8 // FUNCTION: SHH360 0x82d50200 // FUNCTION: SHH360 0x82d50238 // FUNCTION: SHH360 0x82d50248 // FUNCTION: SHH360 0x82d50250 // FUNCTION: SHH360 0x82d50258 // FUNCTION: SHH360 0x82d50260 // FUNCTION: SHH360 0x82d53870
SCRIPT_SEQUENCE(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, "NDL_IMS_CeilHole_Emerge", sq_idx_NDL_IMS_CeilHole_Emerge) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_CeilHole_Emerge) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "IMS_NDL_HoleEmerge_Ceiling"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_CeilHole_Emerge) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (1) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_CeilHole_Emerge, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_CeilHole_Emerge) // FUNCTION: SHH 0x10a05bd0 // FUNCTION: SHH 0x10a05c20 // FUNCTION: SHH 0x10a05c70 // FUNCTION: SHH 0x10a05df0 // FUNCTION: SHH 0x10a05e10 // FUNCTION: SHH 0x10a05e30 // FUNCTION: SHH 0x10a05e60 // FUNCTION: SHH 0x10a05e90 // FUNCTION: SHH 0x10a05eb0 // FUNCTION: SHH 0x10a05f00 // FUNCTION: SHH 0x10a05f20 // FUNCTION: SHH360 0x82d538c0 // FUNCTION: SHH360 0x82d51d18 // FUNCTION: SHH360 0x82d51d58 // FUNCTION: SHH360 0x82d502a8 // FUNCTION: SHH360 0x82d502b0 // FUNCTION: SHH360 0x82d502b8 // FUNCTION: SHH360 0x82d502f0 // FUNCTION: SHH360 0x82d50300 // FUNCTION: SHH360 0x82d50308 // FUNCTION: SHH360 0x82d50358 // FUNCTION: SHH360 0x82d50360 // FUNCTION: SHH360 0x82d53928

short sq_idx_NDL_IMS_CeilTube_Emerge;
SCRIPT_SEQUENCE(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, "NDL_IMS_CeilTube_Emerge", sq_idx_NDL_IMS_CeilTube_Emerge) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_CeilTube_Emerge) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "NDL_Ceiling_Hole_Exit"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_CeilTube_Emerge) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (1) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_CeilTube_Emerge, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_CeilTube_Emerge) short sq_idx_NDL_IMS_DoorSqueezeL; // FUNCTION: SHH 0x10a05f70 // FUNCTION: SHH 0x10a05fc0 // FUNCTION: SHH 0x10a06010 // FUNCTION: SHH 0x10a06190 // FUNCTION: SHH 0x10a061b0 // FUNCTION: SHH 0x10a061d0 // FUNCTION: SHH 0x10a06200 // FUNCTION: SHH 0x10a06230 // FUNCTION: SHH 0x10a06250 // FUNCTION: SHH 0x10a062a0 // FUNCTION: SHH 0x10a062c0 // FUNCTION: SHH360 0x82d53978 // FUNCTION: SHH360 0x82d51ec8 // FUNCTION: SHH360 0x82d51f08 // FUNCTION: SHH360 0x82d503a8 // FUNCTION: SHH360 0x82d503b0 // FUNCTION: SHH360 0x82d503b8 // FUNCTION: SHH360 0x82d503f0 // FUNCTION: SHH360 0x82d50400 // FUNCTION: SHH360 0x82d50408 // FUNCTION: SHH360 0x82d50458 // FUNCTION: SHH360 0x82d50460 // FUNCTION: SHH360 0x82d539e0
SCRIPT_SEQUENCE(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, "NDL_IMS_DoorSqueezeL", sq_idx_NDL_IMS_DoorSqueezeL) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_DoorSqueezeL) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "IMS_NDL_open_l_door"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_DoorSqueezeL) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeL, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_DoorSqueezeL, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_DoorSqueezeL) short sq_idx_NDL_IMS_DoorSqueezeR; // FUNCTION: SHH 0x10a06310 // FUNCTION: SHH 0x10a06360 // FUNCTION: SHH 0x10a063b0 // FUNCTION: SHH 0x10a06530 // FUNCTION: SHH 0x10a06550 // FUNCTION: SHH 0x10a06570 // FUNCTION: SHH 0x10a065a0 // FUNCTION: SHH 0x10a065d0 // FUNCTION: SHH 0x10a065f0 // FUNCTION: SHH 0x10a06640 // FUNCTION: SHH 0x10a06660 // FUNCTION: SHH360 0x82d53a30 // FUNCTION: SHH360 0x82d52078 // FUNCTION: SHH360 0x82d520b8 // FUNCTION: SHH360 0x82d504a8 // FUNCTION: SHH360 0x82d504b0 // FUNCTION: SHH360 0x82d504b8 // FUNCTION: SHH360 0x82d504f0 // FUNCTION: SHH360 0x82d50500 // FUNCTION: SHH360 0x82d50508 // FUNCTION: SHH360 0x82d50510 // FUNCTION: SHH360 0x82d50518 // FUNCTION: SHH360 0x82d53a98
SCRIPT_SEQUENCE(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, "NDL_IMS_DoorSqueezeR", sq_idx_NDL_IMS_DoorSqueezeR) SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_DoorSqueezeR) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_interaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "IMS_NDL_open_r_door"; SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_DoorSqueezeR) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TFrameRangeCondition condition(0, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), if (false) { c.bIsInvertedOnIMSFinish = true; c.bAllowCeilingBoundToggle = true; c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; }) SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_DoorSqueezeR, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_DoorSqueezeR, char_script_Needler) if (c.bAllowCeilingBoundToggle && !c.bIsInvertedOnIMSFinish) { c.bAllowCeilingBoundToggle = false; } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_DoorSqueezeR) // FUNCTION: SHH 0x10a066b0 // FUNCTION: SHH 0x10a06700 // FUNCTION: SHH 0x10a06750 // FUNCTION: SHH 0x10a068d0 // FUNCTION: SHH 0x10a068f0 // FUNCTION: SHH 0x10a06910 // FUNCTION: SHH 0x10a06940 // FUNCTION: SHH 0x10a06970 // FUNCTION: SHH 0x10a06990 // FUNCTION: SHH 0x10a069e0 // FUNCTION: SHH 0x10a06a00 // FUNCTION: SHH360 0x82d53ae8 // FUNCTION: SHH360 0x82d52228 // FUNCTION: SHH360 0x82d52268 // FUNCTION: SHH360 0x82d50560 // FUNCTION: SHH360 0x82d50568 // FUNCTION: SHH360 0x82d50570 // FUNCTION: SHH360 0x82d505a8 // FUNCTION: SHH360 0x82d505b8 // FUNCTION: SHH360 0x82d505c0 // FUNCTION: SHH360 0x82d505c8 // FUNCTION: SHH360 0x82d505d0 // FUNCTION: SHH360 0x82d53b50





















































































































short sq_idx_Needler_Ceil_Leap;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Leap, char_script_Needler, "Needler_Ceil_Leap", sq_idx_Needler_Ceil_Leap) // FUNCTION: SHH 0x10a06a50 // FUNCTION: SHH360 0x82d53ba0

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Leap) // FUNCTION: SHH 0x10a06aa0 // FUNCTION: SHH360 0x82d523d8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NDL_CeilingLeap_High";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Leap) // FUNCTION: SHH 0x10a06ae0 // FUNCTION: SHH360 0x82d52e60
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a06c60 // FUNCTION: SHH360 0x82d50618
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.Run_Anim_Speed_Max = 1.0f;) // FUNCTION: SHH 0x10a06c80 // FUNCTION: SHH360 0x82d50620



	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Run_Anim_Speed_Max = 0.7f; if (!c.IsNextSequence(sq_idx_Needler_Ceil_Loop)) { if (!c.bCylinderIsInverted) { c.EnableNormalGravity(true); c.bInvertedGravityDebug = false; } c.bAllowCeilingBoundToggle = false; }) // FUNCTION: SHH 0x10a06cc0 // FUNCTION: SHH360 0x82d52de0












	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.rNDLDistanceToGround < 50.0f) { c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.Blend(sq_idx_Needler_Ceil_Loop, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10a06d30 // FUNCTION: SHH360 0x82d50668






	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TFrameRangeCondition condition(0, 60, -1), ) // FUNCTION: SHH 0x10a06db0 // FUNCTION: SHH360 0x82d506f8
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TFrameRangeCondition condition(61, 61, 0),
		c.EnableInvertedGravity(false);
		c.bInvertedGravityDebug = true;
		c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle);
		c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.Phys_AddVeloc(0.0f, 150.0f, 0.0f);) // FUNCTION: SHH 0x10a06dd0 // FUNCTION: SHH360 0x82d50700


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Leap, char_script_Needler, TFrameRangeCondition condition(62, -1, -1), ) // FUNCTION: SHH 0x10a06e40 // FUNCTION: SHH360 0x82d50770
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Leap, char_script_Needler) // FUNCTION: SHH 0x10a06e60 // FUNCTION: SHH360 0x82d50778
	c.tTicksSpentInSeq++; if (!c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = true; if (c.Player_Controlled() && c.giCommand_On(SCRIPT_COMMAND_ACTION, 0) <= 0) { c.Blend(sq_idx_Needler_Idle, 0, 10, false); } } else { if (c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = false; c.Blend(sq_idx_Needler_Ceil_Idle, 0, 10, false); } }













SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Leap) // FUNCTION: SHH360 0x82d53c08



short sq_idx_Needler_Ceil_Loop;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Loop, char_script_Needler, "Needler_Ceil_Loop", sq_idx_Needler_Ceil_Loop) // FUNCTION: SHH 0x10a06f20 // FUNCTION: SHH360 0x82d53c58

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Loop) // FUNCTION: SHH 0x10a06f70 // FUNCTION: SHH360 0x82d52410
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_CeilingLeap_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Loop) // FUNCTION: SHH 0x10a06fb0 // FUNCTION: SHH360 0x82d52448
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Loop, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a07090 // FUNCTION: SHH360 0x82d50828
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetStickToGround(false); c.EnableInvertedGravity(false); c.bInvertedGravityDebug = true; c.bAllowCeilingBoundToggle = false; c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a070b0 // FUNCTION: SHH360 0x82d50830









	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AddBoundToWorld(c.m_leftBladeBoundHandle); c.AddBoundToWorld(c.m_rightBladeBoundHandle); c.SetStickToGround(true);) // FUNCTION: SHH 0x10a07110 // FUNCTION: SHH360 0x82d50890



	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a07160 // FUNCTION: SHH360 0x82d508e0



	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Loop, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a07190 // FUNCTION: SHH360 0x82d508f0
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Loop, char_script_Needler) // FUNCTION: SHH 0x10a071b0 // FUNCTION: SHH360 0x82d508f8
	c.tTicksSpentInSeq++; c.rNDLDistanceToGround = c.DistToGroundOffset(0.0f, 0.0f, -10.0f, 400.0f, false, 0); if (!c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = true; if (c.Player_Controlled() && c.giCommand_On(SCRIPT_COMMAND_ACTION, 0) <= 0) { c.Blend(sq_idx_Needler_Idle, 0, 10, false); } } else { if (c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = false; c.Blend(sq_idx_Needler_Ceil_Land, 0, 0, false); } }















SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Loop) // FUNCTION: SHH360 0x82d53cc0



short sq_idx_Needler_Ceil_Land;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Land, char_script_Needler, "Needler_Ceil_Land", sq_idx_Needler_Ceil_Land) // FUNCTION: SHH 0x10a072a0 // FUNCTION: SHH360 0x82d53d10

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Land) // FUNCTION: SHH 0x10a072f0 // FUNCTION: SHH360 0x82d52538
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NDL_CeilingImpact_High";


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Land) // FUNCTION: SHH 0x10a07330 // FUNCTION: SHH360 0x82d52570
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Land, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a07410 // FUNCTION: SHH360 0x82d509d8
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Land, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetStickToGround(false); c.tTicksSpentInSeq = 0; c.FX_SpawnTransient(c.fxNDLSurfaceImpact, TIDStringLiteral("IDS_FX_NEEDLER_IMPACT_CEILING")); c.FX_AttachBone(c.fxNDLSurfaceImpact, TIDStringLiteral("bind_rightBlade_end"), false, 0); c.FX_SendEvent(c.fxNDLSurfaceImpact, PEM_TRIGGER); c.Needler_SnapToCeiling(400.0f); c.AI_GetBrain().Set_AggressionLevel((EAIAggressionLevel)1); c.AI_GetBrain().Set_Confidence(100.0f); c.bReadyForCeilingTaunt = true;) // FUNCTION: SHH 0x10a07430 // FUNCTION: SHH360 0x82d509e0









	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Land, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SetStickToGround(true);) // FUNCTION: SHH 0x10a075f0 // FUNCTION: SHH360 0x82d50ad8


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Land, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a07610 // FUNCTION: SHH360 0x82d50ae8



	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Land, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a07640 // FUNCTION: SHH360 0x82d50af8
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Land, char_script_Needler) // FUNCTION: SHH 0x10a07660 // FUNCTION: SHH360 0x82d50b00
	c.tTicksSpentInSeq++;


SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Land) // FUNCTION: SHH360 0x82d53d78




short sq_idx_Needler_Ceil_Idle;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Idle, char_script_Needler, "Needler_Ceil_Idle", sq_idx_Needler_Ceil_Idle) // FUNCTION: SHH 0x10a076a0 // FUNCTION: SHH360 0x82d53dc8

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Idle) // FUNCTION: SHH 0x10a076f0 // FUNCTION: SHH360 0x82d52660
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_animName = "NDL_Ceil_Idle";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Idle) // FUNCTION: SHH 0x10a07740 // FUNCTION: SHH360 0x82d526a8


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Idle, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a077c0 // FUNCTION: SHH360 0x82d50b40

	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Idle, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a077e0 // FUNCTION: SHH360 0x82d50b48
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Idle, char_script_Needler) // FUNCTION: SHH 0x10a07800 // FUNCTION: SHH360 0x82d50b50

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Idle) // FUNCTION: SHH360 0x82d53e30



short sq_idx_Needler_Ceil_Taunt;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Taunt, char_script_Needler, "Needler_Ceil_Taunt", sq_idx_Needler_Ceil_Taunt) // FUNCTION: SHH 0x10a07830 // FUNCTION: SHH360 0x82d53e80

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Taunt) // FUNCTION: SHH 0x10a07880 // FUNCTION: SHH360 0x82d52750
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NDL_ceil_fidget_v1";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Taunt) // FUNCTION: SHH 0x10a078d0 // FUNCTION: SHH360 0x82d52798
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Taunt, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a07990 // FUNCTION: SHH360 0x82d50b58
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Taunt, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bReadyForCeilingTaunt = false;) // FUNCTION: SHH 0x10a079b0 // FUNCTION: SHH360 0x82d50b60
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Taunt, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a079d0 // FUNCTION: SHH360 0x82d50b70


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Taunt, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a07a00 // FUNCTION: SHH360 0x82d50b80
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Taunt, char_script_Needler) // FUNCTION: SHH 0x10a07a20 // FUNCTION: SHH360 0x82d50b88

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Taunt) // FUNCTION: SHH360 0x82d53ee8



short sq_idx_Needler_Ceil_TurnL;
SCRIPT_SEQUENCE(seq_Needler_Ceil_TurnL, char_script_Needler, "Needler_Ceil_TurnL", sq_idx_Needler_Ceil_TurnL) // FUNCTION: SHH 0x10a07a50 // FUNCTION: SHH360 0x82d53f38

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_TurnL) // FUNCTION: SHH 0x10a07aa0 // FUNCTION: SHH360 0x82d52870
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "NDL_Ceil_TurnL";


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_TurnL) // FUNCTION: SHH 0x10a07af0 // FUNCTION: SHH360 0x82d528b8
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnL, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a07bb0 // FUNCTION: SHH360 0x82d50b90
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH360 0x82d50b98
#else
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10a07bd0
#endif
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH360 0x82d50bb0
#else
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a07c00
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnL, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a07c30 // FUNCTION: SHH360 0x82d50bc8
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_TurnL, char_script_Needler) // FUNCTION: SHH 0x10a07c50 // FUNCTION: SHH360 0x82d50bd0
SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_TurnL) // FUNCTION: SHH360 0x82d53fa0
short sq_idx_Needler_Ceil_TurnR;
SCRIPT_SEQUENCE(seq_Needler_Ceil_TurnR, char_script_Needler, "Needler_Ceil_TurnR", sq_idx_Needler_Ceil_TurnR) // FUNCTION: SHH 0x10a07c80 // FUNCTION: SHH360 0x82d53ff0

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_TurnR) // FUNCTION: SHH 0x10a07cd0 // FUNCTION: SHH360 0x82d52990
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "NDL_Ceil_TurnR";


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_TurnR) // FUNCTION: SHH 0x10a07d20 // FUNCTION: SHH360 0x82d529d8
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnR, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a07de0 // FUNCTION: SHH360 0x82d50bd8
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH360 0x82d50be0
#else
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10a07e00
#endif
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH360 0x82d50bf8
#else
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a07e30
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_TurnR, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a07e60 // FUNCTION: SHH360 0x82d50c10
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_TurnR, char_script_Needler) // FUNCTION: SHH 0x10a07e80 // FUNCTION: SHH360 0x82d50c18
SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_TurnR) // FUNCTION: SHH360 0x82d54058
short sq_idx_Needler_Ceil_WalkF;
SCRIPT_SEQUENCE(seq_Needler_Ceil_WalkF, char_script_Needler, "Needler_Ceil_WalkF", sq_idx_Needler_Ceil_WalkF) // FUNCTION: SHH 0x10a07eb0 // FUNCTION: SHH360 0x82d540a8

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_WalkF) // FUNCTION: SHH 0x10a07f00 // FUNCTION: SHH360 0x82d52ab0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "NDL_Ceil_StalkF";



SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_WalkF) // FUNCTION: SHH 0x10a07f50 // FUNCTION: SHH360 0x82d52af8

	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_WalkF, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a07fd0 // FUNCTION: SHH360 0x82d50c20
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_WalkF, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a07ff0 // FUNCTION: SHH360 0x82d50c28
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_WalkF, char_script_Needler) // FUNCTION: SHH 0x10a08010 // FUNCTION: SHH360 0x82d50c30

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_WalkF) // FUNCTION: SHH360 0x82d54110




short sq_idx_Needler_Ceil_RunF;
SCRIPT_SEQUENCE(seq_Needler_Ceil_RunF, char_script_Needler, "Needler_Ceil_RunF", sq_idx_Needler_Ceil_RunF) // FUNCTION: SHH 0x10a08040 // FUNCTION: SHH360 0x82d54160

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_RunF) // FUNCTION: SHH 0x10a08090 // FUNCTION: SHH360 0x82d52ba0
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "NDL_Ceil_Run";


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_RunF) // FUNCTION: SHH 0x10a080e0 // FUNCTION: SHH360 0x82d52be8

	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_RunF, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a08160 // FUNCTION: SHH360 0x82d50c38
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_RunF, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a08180 // FUNCTION: SHH360 0x82d50c40
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_RunF, char_script_Needler) // FUNCTION: SHH 0x10a081a0 // FUNCTION: SHH360 0x82d50c48

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_RunF) // FUNCTION: SHH360 0x82d541c8




short sq_idx_Needler_Ceil_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Omni_Stalk, char_script_Needler, "Needler_Ceil_Omni_Stalk", sq_idx_Needler_Ceil_Omni_Stalk) // FUNCTION: SHH 0x10a081d0 // FUNCTION: SHH360 0x82d54218

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Omni_Stalk) // FUNCTION: SHH 0x10a08220 // FUNCTION: SHH360 0x82d52c90
	m_defaultCategory.Set(_sqcat_stalk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_animName = "NDL_Ceil_StalkF, NDL_Ceil_StalkR, NDL_Ceil_StalkB, NDL_Ceil_StalkL, NDL_Ceil_Idle";
	m_style = 7;


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Omni_Stalk) // FUNCTION: SHH 0x10a08270 // FUNCTION: SHH360 0x82d52cd0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Omni_Stalk, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a082f0 // FUNCTION: SHH360 0x82d50c50
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Omni_Stalk, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a08310 // FUNCTION: SHH360 0x82d50c58
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Omni_Stalk, char_script_Needler) // FUNCTION: SHH 0x10a08330 // FUNCTION: SHH360 0x82d50c60

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Omni_Stalk) // FUNCTION: SHH360 0x82d54280

// FUNCTION: SHH360 0x831c02b8 static ??__Eseq_Needler_Idle_inst@seq_Needler_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0330 static ??__Eseq_Needler_Idle_TempStun_inst@seq_Needler_Idle_TempStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c03a8 static ??__Eseq_Needler_TurnL_inst@seq_Needler_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0420 static ??__Eseq_Needler_TurnR_inst@seq_Needler_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0498 static ??__Eseq_Needler_WalkF_inst@seq_Needler_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0510 static ??__Eseq_Needler_RunF_inst@seq_Needler_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0588 static ??__Eseq_Needler_Omni_Stalk_inst@seq_Needler_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0600 static ??__Eseq_NDL_IMS_4ftWall_Climb_inst@seq_NDL_IMS_4ftWall_Climb_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0678 static ??__Eseq_NDL_IMS_4ftWall_Descend_inst@seq_NDL_IMS_4ftWall_Descend_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c06f0 static ??__Eseq_NDL_IMS_8ftWall_Climb_inst@seq_NDL_IMS_8ftWall_Climb_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0768 static ??__Eseq_NDL_IMS_12ftWall_Climb_inst@seq_NDL_IMS_12ftWall_Climb_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c07e0 static ??__Eseq_NDL_IMS_WallHole_Emerge_inst@seq_NDL_IMS_WallHole_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0858 static ??__Eseq_NDL_IMS_FloorHole_Emerge_inst@seq_NDL_IMS_FloorHole_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c08d0 static ??__Eseq_NDL_IMS_CeilHole_Emerge_inst@seq_NDL_IMS_CeilHole_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0948 static ??__Eseq_NDL_IMS_CeilTube_Emerge_inst@seq_NDL_IMS_CeilTube_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c09c0 static ??__Eseq_NDL_IMS_DoorSqueezeL_inst@seq_NDL_IMS_DoorSqueezeL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0a38 static ??__Eseq_NDL_IMS_DoorSqueezeR_inst@seq_NDL_IMS_DoorSqueezeR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0ab0 static ??__Eseq_Needler_Ceil_Leap_inst@seq_Needler_Ceil_Leap_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0b28 static ??__Eseq_Needler_Ceil_Loop_inst@seq_Needler_Ceil_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0ba0 static ??__Eseq_Needler_Ceil_Land_inst@seq_Needler_Ceil_Land_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0c18 static ??__Eseq_Needler_Ceil_Idle_inst@seq_Needler_Ceil_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0c90 static ??__Eseq_Needler_Ceil_Taunt_inst@seq_Needler_Ceil_Taunt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0d08 static ??__Eseq_Needler_Ceil_TurnL_inst@seq_Needler_Ceil_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0d80 static ??__Eseq_Needler_Ceil_TurnR_inst@seq_Needler_Ceil_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0df8 static ??__Eseq_Needler_Ceil_WalkF_inst@seq_Needler_Ceil_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0e70 static ??__Eseq_Needler_Ceil_RunF_inst@seq_Needler_Ceil_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0ee8 static ??__Eseq_Needler_Ceil_Omni_Stalk_inst@seq_Needler_Ceil_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f96d0 static ??__Fseq_Needler_Idle_inst@seq_Needler_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9728 static ??__Fseq_Needler_Idle_TempStun_inst@seq_Needler_Idle_TempStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9780 static ??__Fseq_Needler_TurnL_inst@seq_Needler_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f97d8 static ??__Fseq_Needler_TurnR_inst@seq_Needler_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9830 static ??__Fseq_Needler_WalkF_inst@seq_Needler_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9888 static ??__Fseq_Needler_RunF_inst@seq_Needler_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f98e0 static ??__Fseq_Needler_Omni_Stalk_inst@seq_Needler_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9938 static ??__Fseq_NDL_IMS_4ftWall_Climb_inst@seq_NDL_IMS_4ftWall_Climb_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9990 static ??__Fseq_NDL_IMS_4ftWall_Descend_inst@seq_NDL_IMS_4ftWall_Descend_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f99e8 static ??__Fseq_NDL_IMS_8ftWall_Climb_inst@seq_NDL_IMS_8ftWall_Climb_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9a40 static ??__Fseq_NDL_IMS_12ftWall_Climb_inst@seq_NDL_IMS_12ftWall_Climb_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9a98 static ??__Fseq_NDL_IMS_WallHole_Emerge_inst@seq_NDL_IMS_WallHole_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9af0 static ??__Fseq_NDL_IMS_FloorHole_Emerge_inst@seq_NDL_IMS_FloorHole_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9b48 static ??__Fseq_NDL_IMS_CeilHole_Emerge_inst@seq_NDL_IMS_CeilHole_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9ba0 static ??__Fseq_NDL_IMS_CeilTube_Emerge_inst@seq_NDL_IMS_CeilTube_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9bf8 static ??__Fseq_NDL_IMS_DoorSqueezeL_inst@seq_NDL_IMS_DoorSqueezeL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9c50 static ??__Fseq_NDL_IMS_DoorSqueezeR_inst@seq_NDL_IMS_DoorSqueezeR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9ca8 static ??__Fseq_Needler_Ceil_Leap_inst@seq_Needler_Ceil_Leap_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9d00 static ??__Fseq_Needler_Ceil_Loop_inst@seq_Needler_Ceil_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9d58 static ??__Fseq_Needler_Ceil_Land_inst@seq_Needler_Ceil_Land_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9db0 static ??__Fseq_Needler_Ceil_Idle_inst@seq_Needler_Ceil_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9e08 static ??__Fseq_Needler_Ceil_Taunt_inst@seq_Needler_Ceil_Taunt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9e60 static ??__Fseq_Needler_Ceil_TurnL_inst@seq_Needler_Ceil_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9eb8 static ??__Fseq_Needler_Ceil_TurnR_inst@seq_Needler_Ceil_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9f10 static ??__Fseq_Needler_Ceil_WalkF_inst@seq_Needler_Ceil_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9f68 static ??__Fseq_Needler_Ceil_RunF_inst@seq_Needler_Ceil_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9fc0 static ??__Fseq_Needler_Ceil_Omni_Stalk_inst@seq_Needler_Ceil_Omni_Stalk_namespace@@YAXXZ
