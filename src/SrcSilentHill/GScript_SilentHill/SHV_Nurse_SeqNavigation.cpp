// SHV_Nurse_SeqNavigation.cpp
#include "SHV_NurseCharacter.h"
#include "AutoGenCharSeq.h"









short sq_idx_Nurse_Idle;
SCRIPT_SEQUENCE(seq_Nurse_Idle, char_script_Nurse, "Nurse_Idle", sq_idx_Nurse_Idle) // FUNCTION: SHH 0x10a2c680 // FUNCTION: SHH360 0x82d71960

SCRIPT_SEQUENCE_INIT(seq_Nurse_Idle) // FUNCTION: SHH 0x10a2c6d0 // FUNCTION: SHH360 0x82d6d0d0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_idle_v1";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Idle) // FUNCTION: SHH 0x10a2c700 // FUNCTION: SHH360 0x82d6d0f8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2c7a0 // FUNCTION: SHH360 0x82d6c3c0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2c7c0 // FUNCTION: SHH360 0x82d6c3c8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2c7e0 // FUNCTION: SHH360 0x82d6c3d0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Idle, char_script_Nurse) // FUNCTION: SHH 0x10a2c800 // FUNCTION: SHH360 0x82d6c3d8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Idle) // FUNCTION: SHH360 0x82d6fc50



short sq_idx_Nurse_Idle1;
SCRIPT_SEQUENCE(seq_Nurse_Idle1, char_script_Nurse, "Nurse_Idle1", sq_idx_Nurse_Idle1) // FUNCTION: SHH 0x10a2c830 // FUNCTION: SHH360 0x82d6fca0

SCRIPT_SEQUENCE_INIT(seq_Nurse_Idle1) // FUNCTION: SHH 0x10a2c880 // FUNCTION: SHH360 0x82d6d1b8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_idle_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Idle1) // FUNCTION: SHH 0x10a2c8b0 // FUNCTION: SHH360 0x82d6d1e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle1, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2c950 // FUNCTION: SHH360 0x82d6c3e0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle1, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2c970 // FUNCTION: SHH360 0x82d6c3e8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle1, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2c990 // FUNCTION: SHH360 0x82d6c3f0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Idle1, char_script_Nurse) // FUNCTION: SHH 0x10a2c9b0 // FUNCTION: SHH360 0x82d6c3f8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Idle1) // FUNCTION: SHH360 0x82d6fd08



short sq_idx_Nurse_Idle2;
SCRIPT_SEQUENCE(seq_Nurse_Idle2, char_script_Nurse, "Nurse_Idle2", sq_idx_Nurse_Idle2) // FUNCTION: SHH 0x10a2c9e0 // FUNCTION: SHH360 0x82d6fd58

SCRIPT_SEQUENCE_INIT(seq_Nurse_Idle2) // FUNCTION: SHH 0x10a2ca30 // FUNCTION: SHH360 0x82d6d2a0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_idle_v3";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Idle2) // FUNCTION: SHH 0x10a2ca60 // FUNCTION: SHH360 0x82d6d2c8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle2, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2cb00 // FUNCTION: SHH360 0x82d6c400


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2cb20 // FUNCTION: SHH360 0x82d6c408
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Idle2, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2cb40 // FUNCTION: SHH360 0x82d6c410
SCRIPT_SEQUENCE_TICK(seq_Nurse_Idle2, char_script_Nurse) // FUNCTION: SHH 0x10a2cb60 // FUNCTION: SHH360 0x82d6c418

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Idle2) // FUNCTION: SHH360 0x82d6fdc0


short sq_idx_Nurse_Pose1;
SCRIPT_SEQUENCE(seq_Nurse_Pose1, char_script_Nurse, "Nurse_Pose1", sq_idx_Nurse_Pose1) // FUNCTION: SHH 0x10a2cb90 // FUNCTION: SHH360 0x82d6fe10

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose1) // FUNCTION: SHH 0x10a2cbe0 // FUNCTION: SHH360 0x82d6d388
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_pose1";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose1) // FUNCTION: SHH 0x10a2cc10 // FUNCTION: SHH360 0x82d6d3b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ccb0 // FUNCTION: SHH360 0x82d6c420

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = true; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2ccd0 // FUNCTION: SHH360 0x82d6c428





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2cd20 // FUNCTION: SHH360 0x82d6c448
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose1, char_script_Nurse) // FUNCTION: SHH 0x10a2cd40 // FUNCTION: SHH360 0x82d6c450

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose1) // FUNCTION: SHH360 0x82d6fe78



short sq_idx_Nurse_Pose1_Twitch;
SCRIPT_SEQUENCE(seq_Nurse_Pose1_Twitch, char_script_Nurse, "Nurse_Pose1_Twitch", sq_idx_Nurse_Pose1_Twitch) // FUNCTION: SHH 0x10a2cd70 // FUNCTION: SHH360 0x82d6fec8

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose1_Twitch) // FUNCTION: SHH 0x10a2cdc0 // FUNCTION: SHH360 0x82d6d470
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose1_twitch";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose1_Twitch) // FUNCTION: SHH 0x10a2cdf0 // FUNCTION: SHH360 0x82d6d498
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Twitch, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ceb0 // FUNCTION: SHH360 0x82d6c458

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = true; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2ced0 // FUNCTION: SHH360 0x82d6c460





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose1, 0, 0, false);) // FUNCTION: SHH 0x10a2cf20 // FUNCTION: SHH360 0x82d6c480


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Twitch, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2cf50 // FUNCTION: SHH360 0x82d6c4a0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose1_Twitch, char_script_Nurse) // FUNCTION: SHH 0x10a2cf70 // FUNCTION: SHH360 0x82d6c4a8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose1_Twitch) // FUNCTION: SHH360 0x82d6ff30


short sq_idx_Nurse_Pose1_Cooldown;
SCRIPT_SEQUENCE(seq_Nurse_Pose1_Cooldown, char_script_Nurse, "Nurse_Pose1_Cooldown", sq_idx_Nurse_Pose1_Cooldown) // FUNCTION: SHH 0x10a2cfa0 // FUNCTION: SHH360 0x82d6ff80

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose1_Cooldown) // FUNCTION: SHH 0x10a2cff0 // FUNCTION: SHH360 0x82d6d570
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose1_deactiveate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose1_Cooldown) // FUNCTION: SHH 0x10a2d020 // FUNCTION: SHH360 0x82d6d598
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Cooldown, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2d0e0 // FUNCTION: SHH360 0x82d6c4b0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = true; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2d100 // FUNCTION: SHH360 0x82d6c4b8





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose1, 0, 0, false);) // FUNCTION: SHH 0x10a2d150 // FUNCTION: SHH360 0x82d6c4d8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Cooldown, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2d180 // FUNCTION: SHH360 0x82d6c4f8
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose1_Cooldown, char_script_Nurse) // FUNCTION: SHH 0x10a2d1a0 // FUNCTION: SHH360 0x82d6c500

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose1_Cooldown) // FUNCTION: SHH360 0x82d6ffe8



short sq_idx_Nurse_Pose1_Alert;
SCRIPT_SEQUENCE(seq_Nurse_Pose1_Alert, char_script_Nurse, "Nurse_Pose1_Alert", sq_idx_Nurse_Pose1_Alert) // FUNCTION: SHH 0x10a2d1d0 // FUNCTION: SHH360 0x82d70038

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose1_Alert) // FUNCTION: SHH 0x10a2d220 // FUNCTION: SHH360 0x82d6d670
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose1_activate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose1_Alert) // FUNCTION: SHH 0x10a2d250 // FUNCTION: SHH360 0x82d6d698
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Alert, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2d310 // FUNCTION: SHH360 0x82d6c508

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = true; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2d330 // FUNCTION: SHH360 0x82d6c510





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a2d380 // FUNCTION: SHH360 0x82d6c530


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose1_Alert, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2d3b0 // FUNCTION: SHH360 0x82d6c550
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose1_Alert, char_script_Nurse) // FUNCTION: SHH 0x10a2d3d0 // FUNCTION: SHH360 0x82d6c558

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose1_Alert) // FUNCTION: SHH360 0x82d700a0



short sq_idx_Nurse_Pose2;
SCRIPT_SEQUENCE(seq_Nurse_Pose2, char_script_Nurse, "Nurse_Pose2", sq_idx_Nurse_Pose2) // FUNCTION: SHH 0x10a2d400 // FUNCTION: SHH360 0x82d700f0

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose2) // FUNCTION: SHH 0x10a2d450 // FUNCTION: SHH360 0x82d6d770
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_pose2";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose2) // FUNCTION: SHH 0x10a2d480 // FUNCTION: SHH360 0x82d6d798
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2d520 // FUNCTION: SHH360 0x82d6c560
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = true; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2d540 // FUNCTION: SHH360 0x82d6c568






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2d590 // FUNCTION: SHH360 0x82d6c588
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose2, char_script_Nurse) // FUNCTION: SHH 0x10a2d5b0 // FUNCTION: SHH360 0x82d6c590

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose2) // FUNCTION: SHH360 0x82d70158



short sq_idx_Nurse_Pose2_Twitch;
SCRIPT_SEQUENCE(seq_Nurse_Pose2_Twitch, char_script_Nurse, "Nurse_Pose2_Twitch", sq_idx_Nurse_Pose2_Twitch) // FUNCTION: SHH 0x10a2d5e0 // FUNCTION: SHH360 0x82d701a8

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose2_Twitch) // FUNCTION: SHH 0x10a2d630 // FUNCTION: SHH360 0x82d6d858
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose2_twitch";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose2_Twitch) // FUNCTION: SHH 0x10a2d660 // FUNCTION: SHH360 0x82d6d880
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Twitch, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2d720 // FUNCTION: SHH360 0x82d6c598
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = true; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2d740 // FUNCTION: SHH360 0x82d6c5a0






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose2, 0, 0, false);) // FUNCTION: SHH 0x10a2d790 // FUNCTION: SHH360 0x82d6c5c0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Twitch, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2d7c0 // FUNCTION: SHH360 0x82d6c5e0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose2_Twitch, char_script_Nurse) // FUNCTION: SHH 0x10a2d7e0 // FUNCTION: SHH360 0x82d6c5e8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose2_Twitch) // FUNCTION: SHH360 0x82d70210


short sq_idx_Nurse_Pose2_Cooldown;
SCRIPT_SEQUENCE(seq_Nurse_Pose2_Cooldown, char_script_Nurse, "Nurse_Pose2_Cooldown", sq_idx_Nurse_Pose2_Cooldown) // FUNCTION: SHH 0x10a2d810 // FUNCTION: SHH360 0x82d70260

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose2_Cooldown) // FUNCTION: SHH 0x10a2d860 // FUNCTION: SHH360 0x82d6d958
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose2_deactivate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose2_Cooldown) // FUNCTION: SHH 0x10a2d890 // FUNCTION: SHH360 0x82d6d980
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Cooldown, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2d950 // FUNCTION: SHH360 0x82d6c5f0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = true; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2d970 // FUNCTION: SHH360 0x82d6c5f8






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose2, 0, 0, false);) // FUNCTION: SHH 0x10a2d9c0 // FUNCTION: SHH360 0x82d6c618


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Cooldown, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2d9f0 // FUNCTION: SHH360 0x82d6c638
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose2_Cooldown, char_script_Nurse) // FUNCTION: SHH 0x10a2da10 // FUNCTION: SHH360 0x82d6c640

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose2_Cooldown) // FUNCTION: SHH360 0x82d702c8



short sq_idx_Nurse_Pose2_Alert;
SCRIPT_SEQUENCE(seq_Nurse_Pose2_Alert, char_script_Nurse, "Nurse_Pose2_Alert", sq_idx_Nurse_Pose2_Alert) // FUNCTION: SHH 0x10a2da40 // FUNCTION: SHH360 0x82d70318

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose2_Alert) // FUNCTION: SHH 0x10a2da90 // FUNCTION: SHH360 0x82d6da58
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose2_activate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose2_Alert) // FUNCTION: SHH 0x10a2dac0 // FUNCTION: SHH360 0x82d6da80
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Alert, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2db80 // FUNCTION: SHH360 0x82d6c648
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = true; c.bPose3 = false; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2dba0 // FUNCTION: SHH360 0x82d6c650






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a2dbf0 // FUNCTION: SHH360 0x82d6c670


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose2_Alert, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2dc20 // FUNCTION: SHH360 0x82d6c690
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose2_Alert, char_script_Nurse) // FUNCTION: SHH 0x10a2dc40 // FUNCTION: SHH360 0x82d6c698

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose2_Alert) // FUNCTION: SHH360 0x82d70380



short sq_idx_Nurse_Pose3;
SCRIPT_SEQUENCE(seq_Nurse_Pose3, char_script_Nurse, "Nurse_Pose3", sq_idx_Nurse_Pose3) // FUNCTION: SHH 0x10a2dc70 // FUNCTION: SHH360 0x82d703d0

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose3) // FUNCTION: SHH 0x10a2dcc0 // FUNCTION: SHH360 0x82d6db58
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_pose3";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose3) // FUNCTION: SHH 0x10a2dcf0 // FUNCTION: SHH360 0x82d6db80
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2dd90 // FUNCTION: SHH360 0x82d6c6a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = true; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2ddb0 // FUNCTION: SHH360 0x82d6c6a8






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2de00 // FUNCTION: SHH360 0x82d6c6c8
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose3, char_script_Nurse) // FUNCTION: SHH 0x10a2de20 // FUNCTION: SHH360 0x82d6c6d0


SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose3) // FUNCTION: SHH360 0x82d70438



short sq_idx_Nurse_Pose3_Twitch;
SCRIPT_SEQUENCE(seq_Nurse_Pose3_Twitch, char_script_Nurse, "Nurse_Pose3_Twitch", sq_idx_Nurse_Pose3_Twitch) // FUNCTION: SHH 0x10a2de50 // FUNCTION: SHH360 0x82d70488

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose3_Twitch) // FUNCTION: SHH 0x10a2dea0 // FUNCTION: SHH360 0x82d6dc40
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose3_twitch";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose3_Twitch) // FUNCTION: SHH 0x10a2ded0 // FUNCTION: SHH360 0x82d6dc68
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Twitch, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2df90 // FUNCTION: SHH360 0x82d6c6d8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = true; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2dfb0 // FUNCTION: SHH360 0x82d6c6e0






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose3, 0, 0, false);) // FUNCTION: SHH 0x10a2e000 // FUNCTION: SHH360 0x82d6c700


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Twitch, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2e030 // FUNCTION: SHH360 0x82d6c720
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose3_Twitch, char_script_Nurse) // FUNCTION: SHH 0x10a2e050 // FUNCTION: SHH360 0x82d6c728

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose3_Twitch) // FUNCTION: SHH360 0x82d704f0


short sq_idx_Nurse_Pose3_Cooldown;
SCRIPT_SEQUENCE(seq_Nurse_Pose3_Cooldown, char_script_Nurse, "Nurse_Pose3_Cooldown", sq_idx_Nurse_Pose3_Cooldown) // FUNCTION: SHH 0x10a2e080 // FUNCTION: SHH360 0x82d70540

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose3_Cooldown) // FUNCTION: SHH 0x10a2e0d0 // FUNCTION: SHH360 0x82d6dd40
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose3_deactivate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose3_Cooldown) // FUNCTION: SHH 0x10a2e100 // FUNCTION: SHH360 0x82d6dd68
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Cooldown, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2e1c0 // FUNCTION: SHH360 0x82d6c730
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = true; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2e1e0 // FUNCTION: SHH360 0x82d6c738






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose3, 0, 0, false);) // FUNCTION: SHH 0x10a2e230 // FUNCTION: SHH360 0x82d6c758


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Cooldown, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2e260 // FUNCTION: SHH360 0x82d6c778
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose3_Cooldown, char_script_Nurse) // FUNCTION: SHH 0x10a2e280 // FUNCTION: SHH360 0x82d6c780

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose3_Cooldown) // FUNCTION: SHH360 0x82d705a8



short sq_idx_Nurse_Pose3_Alert;
SCRIPT_SEQUENCE(seq_Nurse_Pose3_Alert, char_script_Nurse, "Nurse_Pose3_Alert", sq_idx_Nurse_Pose3_Alert) // FUNCTION: SHH 0x10a2e2b0 // FUNCTION: SHH360 0x82d705f8

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose3_Alert) // FUNCTION: SHH 0x10a2e300 // FUNCTION: SHH360 0x82d6de40
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose3_activate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose3_Alert) // FUNCTION: SHH 0x10a2e330 // FUNCTION: SHH360 0x82d6de68
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Alert, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2e3f0 // FUNCTION: SHH360 0x82d6c788
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = true; c.bPose4 = false; c.bPose5 = false;) // FUNCTION: SHH 0x10a2e410 // FUNCTION: SHH360 0x82d6c790






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a2e460 // FUNCTION: SHH360 0x82d6c7b0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose3_Alert, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2e490 // FUNCTION: SHH360 0x82d6c7d0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose3_Alert, char_script_Nurse) // FUNCTION: SHH 0x10a2e4b0 // FUNCTION: SHH360 0x82d6c7d8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose3_Alert) // FUNCTION: SHH360 0x82d70660



short sq_idx_Nurse_Pose4;
SCRIPT_SEQUENCE(seq_Nurse_Pose4, char_script_Nurse, "Nurse_Pose4", sq_idx_Nurse_Pose4) // FUNCTION: SHH 0x10a2e4e0 // FUNCTION: SHH360 0x82d706b0

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose4) // FUNCTION: SHH 0x10a2e530 // FUNCTION: SHH360 0x82d6df40
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_pose4";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose4) // FUNCTION: SHH 0x10a2e560 // FUNCTION: SHH360 0x82d6df68
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2e600 // FUNCTION: SHH360 0x82d6c7e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = true; c.bPose5 = false;) // FUNCTION: SHH 0x10a2e620 // FUNCTION: SHH360 0x82d6c7e8






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2e670 // FUNCTION: SHH360 0x82d6c808
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose4, char_script_Nurse) // FUNCTION: SHH 0x10a2e690 // FUNCTION: SHH360 0x82d6c810

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose4) // FUNCTION: SHH360 0x82d70718



short sq_idx_Nurse_Pose4_Twitch;
SCRIPT_SEQUENCE(seq_Nurse_Pose4_Twitch, char_script_Nurse, "Nurse_Pose4_Twitch", sq_idx_Nurse_Pose4_Twitch) // FUNCTION: SHH 0x10a2e6c0 // FUNCTION: SHH360 0x82d70768

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose4_Twitch) // FUNCTION: SHH 0x10a2e710 // FUNCTION: SHH360 0x82d6e028
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose4_twitch";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose4_Twitch) // FUNCTION: SHH 0x10a2e740 // FUNCTION: SHH360 0x82d6e050
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Twitch, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2e800 // FUNCTION: SHH360 0x82d6c818
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = true; c.bPose5 = false;) // FUNCTION: SHH 0x10a2e820 // FUNCTION: SHH360 0x82d6c820






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose4, 0, 0, false);) // FUNCTION: SHH 0x10a2e870 // FUNCTION: SHH360 0x82d6c840


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Twitch, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2e8a0 // FUNCTION: SHH360 0x82d6c860
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose4_Twitch, char_script_Nurse) // FUNCTION: SHH 0x10a2e8c0 // FUNCTION: SHH360 0x82d6c868

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose4_Twitch) // FUNCTION: SHH360 0x82d707d0


short sq_idx_Nurse_Pose4_Cooldown;
SCRIPT_SEQUENCE(seq_Nurse_Pose4_Cooldown, char_script_Nurse, "Nurse_Pose4_Cooldown", sq_idx_Nurse_Pose4_Cooldown) // FUNCTION: SHH 0x10a2e8f0 // FUNCTION: SHH360 0x82d70820

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose4_Cooldown) // FUNCTION: SHH 0x10a2e940 // FUNCTION: SHH360 0x82d6e128
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose4_deactivate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose4_Cooldown) // FUNCTION: SHH 0x10a2e970 // FUNCTION: SHH360 0x82d6e150
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Cooldown, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ea30 // FUNCTION: SHH360 0x82d6c870
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = true; c.bPose5 = false;) // FUNCTION: SHH 0x10a2ea50 // FUNCTION: SHH360 0x82d6c878






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose4, 0, 0, false);) // FUNCTION: SHH 0x10a2eaa0 // FUNCTION: SHH360 0x82d6c898


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Cooldown, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2ead0 // FUNCTION: SHH360 0x82d6c8b8
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose4_Cooldown, char_script_Nurse) // FUNCTION: SHH 0x10a2eaf0 // FUNCTION: SHH360 0x82d6c8c0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose4_Cooldown) // FUNCTION: SHH360 0x82d70888



short sq_idx_Nurse_Pose4_Alert;
SCRIPT_SEQUENCE(seq_Nurse_Pose4_Alert, char_script_Nurse, "Nurse_Pose4_Alert", sq_idx_Nurse_Pose4_Alert) // FUNCTION: SHH 0x10a2eb20 // FUNCTION: SHH360 0x82d708d8

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose4_Alert) // FUNCTION: SHH 0x10a2eb70 // FUNCTION: SHH360 0x82d6e228
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose4_activate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose4_Alert) // FUNCTION: SHH 0x10a2eba0 // FUNCTION: SHH360 0x82d6e250
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Alert, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ec60 // FUNCTION: SHH360 0x82d6c8c8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = true; c.bPose5 = false;) // FUNCTION: SHH 0x10a2ec80 // FUNCTION: SHH360 0x82d6c8d0






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a2ecd0 // FUNCTION: SHH360 0x82d6c8f0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose4_Alert, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2ed00 // FUNCTION: SHH360 0x82d6c910
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose4_Alert, char_script_Nurse) // FUNCTION: SHH 0x10a2ed20 // FUNCTION: SHH360 0x82d6c918

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose4_Alert) // FUNCTION: SHH360 0x82d70940



short sq_idx_Nurse_Pose5;
SCRIPT_SEQUENCE(seq_Nurse_Pose5, char_script_Nurse, "Nurse_Pose5", sq_idx_Nurse_Pose5) // FUNCTION: SHH 0x10a2ed50 // FUNCTION: SHH360 0x82d70990

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose5) // FUNCTION: SHH 0x10a2eda0 // FUNCTION: SHH360 0x82d6e328
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_pose5";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose5) // FUNCTION: SHH 0x10a2edd0 // FUNCTION: SHH360 0x82d6e350
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ee70 // FUNCTION: SHH360 0x82d6c920
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = true;) // FUNCTION: SHH 0x10a2ee90 // FUNCTION: SHH360 0x82d6c928






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2eee0 // FUNCTION: SHH360 0x82d6c948
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose5, char_script_Nurse) // FUNCTION: SHH 0x10a2ef00 // FUNCTION: SHH360 0x82d6c950

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose5) // FUNCTION: SHH360 0x82d709f8



short sq_idx_Nurse_Pose5_Twitch;
SCRIPT_SEQUENCE(seq_Nurse_Pose5_Twitch, char_script_Nurse, "Nurse_Pose5_Twitch", sq_idx_Nurse_Pose5_Twitch) // FUNCTION: SHH 0x10a2ef30 // FUNCTION: SHH360 0x82d70a48

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose5_Twitch) // FUNCTION: SHH 0x10a2ef80 // FUNCTION: SHH360 0x82d6e410
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose5_twitch";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose5_Twitch) // FUNCTION: SHH 0x10a2efb0 // FUNCTION: SHH360 0x82d6e438
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Twitch, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2f070 // FUNCTION: SHH360 0x82d6c958
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = true;) // FUNCTION: SHH 0x10a2f090 // FUNCTION: SHH360 0x82d6c960






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Twitch, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose5, 0, 0, false);) // FUNCTION: SHH 0x10a2f0e0 // FUNCTION: SHH360 0x82d6c980


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Twitch, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2f110 // FUNCTION: SHH360 0x82d6c9a0
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose5_Twitch, char_script_Nurse) // FUNCTION: SHH 0x10a2f130 // FUNCTION: SHH360 0x82d6c9a8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose5_Twitch) // FUNCTION: SHH360 0x82d70ab0


short sq_idx_Nurse_Pose5_Cooldown;
SCRIPT_SEQUENCE(seq_Nurse_Pose5_Cooldown, char_script_Nurse, "Nurse_Pose5_Cooldown", sq_idx_Nurse_Pose5_Cooldown) // FUNCTION: SHH 0x10a2f160 // FUNCTION: SHH360 0x82d70b00

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose5_Cooldown) // FUNCTION: SHH 0x10a2f1b0 // FUNCTION: SHH360 0x82d6e510
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose5_deactiveate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose5_Cooldown) // FUNCTION: SHH 0x10a2f1e0 // FUNCTION: SHH360 0x82d6e538
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Cooldown, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2f2a0 // FUNCTION: SHH360 0x82d6c9b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = true;) // FUNCTION: SHH 0x10a2f2c0 // FUNCTION: SHH360 0x82d6c9b8






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Cooldown, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Pose5, 0, 0, false);) // FUNCTION: SHH 0x10a2f310 // FUNCTION: SHH360 0x82d6c9d8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Cooldown, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2f340 // FUNCTION: SHH360 0x82d6c9f8
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose5_Cooldown, char_script_Nurse) // FUNCTION: SHH 0x10a2f360 // FUNCTION: SHH360 0x82d6ca00

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose5_Cooldown) // FUNCTION: SHH360 0x82d70b68



short sq_idx_Nurse_Pose5_Alert;
SCRIPT_SEQUENCE(seq_Nurse_Pose5_Alert, char_script_Nurse, "Nurse_Pose5_Alert", sq_idx_Nurse_Pose5_Alert) // FUNCTION: SHH 0x10a2f390 // FUNCTION: SHH360 0x82d70bb8

SCRIPT_SEQUENCE_INIT(seq_Nurse_Pose5_Alert) // FUNCTION: SHH 0x10a2f3e0 // FUNCTION: SHH360 0x82d6e610
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_pose5_activate";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Pose5_Alert) // FUNCTION: SHH 0x10a2f410 // FUNCTION: SHH360 0x82d6e638
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Alert, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2f4d0 // FUNCTION: SHH360 0x82d6ca08
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bPose1 = false; c.bPose2 = false; c.bPose3 = false; c.bPose4 = false; c.bPose5 = true;) // FUNCTION: SHH 0x10a2f4f0 // FUNCTION: SHH360 0x82d6ca10






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Alert, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Nurse_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a2f540 // FUNCTION: SHH360 0x82d6ca30


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Pose5_Alert, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2f570 // FUNCTION: SHH360 0x82d6ca50
SCRIPT_SEQUENCE_TICK(seq_Nurse_Pose5_Alert, char_script_Nurse) // FUNCTION: SHH 0x10a2f590 // FUNCTION: SHH360 0x82d6ca58

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Pose5_Alert) // FUNCTION: SHH360 0x82d70c20



short sq_idx_Nurse_WalkF_1;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_1, char_script_Nurse, "Nurse_WalkF_1", sq_idx_Nurse_WalkF_1) // FUNCTION: SHH 0x10a2f5c0 // FUNCTION: SHH360 0x82d70c70

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_1) // FUNCTION: SHH 0x10a2f610 // FUNCTION: SHH360 0x82d6e710
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "testwalk";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_1) // FUNCTION: SHH 0x10a2f650 // FUNCTION: SHH360 0x82d6e748
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_1, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2f710 // FUNCTION: SHH360 0x82d6ca60


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_1, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2f730 // FUNCTION: SHH360 0x82d6ca68
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_1, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.bIdleSelected = false; short sTargetSequence = sq_idx_Nurse_WalkF_1; int iStartFrame = 0; int iBlendFrames = 10; c.Nav_SelectWalkSequence(sTargetSequence, iStartFrame, iBlendFrames);) // FUNCTION: SHH 0x10a2f750 // FUNCTION: SHH360 0x82d6ca70











	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_1, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2f7b0 // FUNCTION: SHH360 0x82d6cad0
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_1, char_script_Nurse) // FUNCTION: SHH 0x10a2f7d0 // FUNCTION: SHH360 0x82d6cad8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_1) // FUNCTION: SHH360 0x82d70cd8



short sq_idx_Nurse_WalkL;
SCRIPT_SEQUENCE(seq_Nurse_WalkL, char_script_Nurse, "Nurse_WalkL", sq_idx_Nurse_WalkL) // FUNCTION: SHH 0x10a2f800 // FUNCTION: SHH360 0x82d70d28

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkL) // FUNCTION: SHH 0x10a2f850 // FUNCTION: SHH360 0x82d6e820
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "nrs_walkl";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkL) // FUNCTION: SHH 0x10a2f890 // FUNCTION: SHH360 0x82d6e858
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkL, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2f950 // FUNCTION: SHH360 0x82d6cae0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2f970 // FUNCTION: SHH360 0x82d6cae8











	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x10a2f990 // FUNCTION: SHH360 0x82d6caf0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkL, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2f9b0 // FUNCTION: SHH360 0x82d6caf8
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkL, char_script_Nurse) // FUNCTION: SHH 0x10a2f9d0 // FUNCTION: SHH360 0x82d6cb00

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkL) // FUNCTION: SHH360 0x82d70d90



short sq_idx_Nurse_WalkR;
SCRIPT_SEQUENCE(seq_Nurse_WalkR, char_script_Nurse, "Nurse_WalkR", sq_idx_Nurse_WalkR) // FUNCTION: SHH 0x10a2fa00 // FUNCTION: SHH360 0x82d70de0

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkR) // FUNCTION: SHH 0x10a2fa50 // FUNCTION: SHH360 0x82d6e930
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "nrs_walkr";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkR) // FUNCTION: SHH 0x10a2fa90 // FUNCTION: SHH360 0x82d6e968
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2fb50 // FUNCTION: SHH360 0x82d6cb08


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2fb70 // FUNCTION: SHH360 0x82d6cb10











	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x10a2fb90 // FUNCTION: SHH360 0x82d6cb18
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkR, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2fbb0 // FUNCTION: SHH360 0x82d6cb20
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkR, char_script_Nurse) // FUNCTION: SHH 0x10a2fbd0 // FUNCTION: SHH360 0x82d6cb28

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkR) // FUNCTION: SHH360 0x82d70e48


short sq_idx_Nurse_WalkB;
SCRIPT_SEQUENCE(seq_Nurse_WalkB, char_script_Nurse, "Nurse_WalkB", sq_idx_Nurse_WalkB) // FUNCTION: SHH 0x10a2fc00 // FUNCTION: SHH360 0x82d70e98

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkB) // FUNCTION: SHH 0x10a2fc50 // FUNCTION: SHH360 0x82d6ea40
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "nrs_walkb";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkB) // FUNCTION: SHH 0x10a2fc90 // FUNCTION: SHH360 0x82d6ea78
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkB, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2fd50 // FUNCTION: SHH360 0x82d6cb30


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2fd70 // FUNCTION: SHH360 0x82d6cb38











	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x10a2fd90 // FUNCTION: SHH360 0x82d6cb40
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkB, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2fdb0 // FUNCTION: SHH360 0x82d6cb48
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkB, char_script_Nurse) // FUNCTION: SHH 0x10a2fdd0 // FUNCTION: SHH360 0x82d6cb50

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkB) // FUNCTION: SHH360 0x82d70f00


short sq_idx_Nurse_WalkF_2;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_2, char_script_Nurse, "Nurse_WalkF_2", sq_idx_Nurse_WalkF_2) // FUNCTION: SHH 0x10a2fe00 // FUNCTION: SHH360 0x82d70f50

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_2) // FUNCTION: SHH 0x10a2fe50 // FUNCTION: SHH360 0x82d6eb50
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "nrs_walkf_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_2) // FUNCTION: SHH 0x10a2fe90 // FUNCTION: SHH360 0x82d6eb88
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_2, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2ff50 // FUNCTION: SHH360 0x82d6cb58


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a2ff70 // FUNCTION: SHH360 0x82d6cb60
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), short sTargetSequence = sq_idx_Nurse_WalkF_1; int iStartFrame = 0; int iBlendFrames = 10; c.Nav_SelectWalkSequence(sTargetSequence, iStartFrame, iBlendFrames);) // FUNCTION: SHH 0x10a2ff90 // FUNCTION: SHH360 0x82d6cb68









	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_2, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2ffe0 // FUNCTION: SHH360 0x82d6cbc0
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_2, char_script_Nurse) // FUNCTION: SHH 0x10a30000 // FUNCTION: SHH360 0x82d6cbc8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_2) // FUNCTION: SHH360 0x82d70fb8



short sq_idx_Nurse_WalkF_3;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_3, char_script_Nurse, "Nurse_WalkF_3", sq_idx_Nurse_WalkF_3) // FUNCTION: SHH 0x10a30030 // FUNCTION: SHH360 0x82d71008

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_3) // FUNCTION: SHH 0x10a30080 // FUNCTION: SHH360 0x82d6ec60
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "nrs_walkf_v3";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_3) // FUNCTION: SHH 0x10a300c0 // FUNCTION: SHH360 0x82d6ec98
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_3, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a30180 // FUNCTION: SHH360 0x82d6cbd0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_3, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a301a0 // FUNCTION: SHH360 0x82d6cbd8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_3, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), short sTargetSequence = sq_idx_Nurse_WalkF_1; int iStartFrame = 0; int iBlendFrames = 10; c.Nav_SelectWalkSequence(sTargetSequence, iStartFrame, iBlendFrames);) // FUNCTION: SHH 0x10a301c0 // FUNCTION: SHH360 0x82d6cbe0









	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_3, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a30210 // FUNCTION: SHH360 0x82d6cc38
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_3, char_script_Nurse) // FUNCTION: SHH 0x10a30230 // FUNCTION: SHH360 0x82d6cc40

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_3) // FUNCTION: SHH360 0x82d71070



short sq_idx_Nurse_TurnR;
SCRIPT_SEQUENCE(seq_Nurse_TurnR, char_script_Nurse, "Nurse_TurnR", sq_idx_Nurse_TurnR) // FUNCTION: SHH 0x10a30260 // FUNCTION: SHH360 0x82d710c0

SCRIPT_SEQUENCE_INIT(seq_Nurse_TurnR) // FUNCTION: SHH 0x10a302b0 // FUNCTION: SHH360 0x82d6ed70
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_turnr90";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_TurnR) // FUNCTION: SHH 0x10a302e0 // FUNCTION: SHH360 0x82d6ed98
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a303a0 // FUNCTION: SHH360 0x82d6cc48
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),


		c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10a303c0 // FUNCTION: SHH360 0x82d6cc50


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a303f0 // FUNCTION: SHH360 0x82d6cc68





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a30420 // FUNCTION: SHH360 0x82d6cc80
SCRIPT_SEQUENCE_TICK(seq_Nurse_TurnR, char_script_Nurse) // FUNCTION: SHH 0x10a30440 // FUNCTION: SHH360 0x82d6cc88






SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_TurnR) // FUNCTION: SHH360 0x82d71128


short sq_idx_Nurse_TurnL;
SCRIPT_SEQUENCE(seq_Nurse_TurnL, char_script_Nurse, "Nurse_TurnL", sq_idx_Nurse_TurnL) // FUNCTION: SHH 0x10a30470 // FUNCTION: SHH360 0x82d71178

SCRIPT_SEQUENCE_INIT(seq_Nurse_TurnL) // FUNCTION: SHH 0x10a304c0 // FUNCTION: SHH360 0x82d6ee70
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_turnl90";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_TurnL) // FUNCTION: SHH 0x10a304f0 // FUNCTION: SHH360 0x82d6ee98
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a305b0 // FUNCTION: SHH360 0x82d6cc90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),


		c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10a305d0 // FUNCTION: SHH360 0x82d6cc98


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a30600 // FUNCTION: SHH360 0x82d6ccb0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a30630 // FUNCTION: SHH360 0x82d6ccc8
SCRIPT_SEQUENCE_TICK(seq_Nurse_TurnL, char_script_Nurse) // FUNCTION: SHH 0x10a30650 // FUNCTION: SHH360 0x82d6ccd0







SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_TurnL) // FUNCTION: SHH360 0x82d711e0



short sq_idx_Nurse_TurnR_180;
SCRIPT_SEQUENCE(seq_Nurse_TurnR_180, char_script_Nurse, "Nurse_TurnR_180", sq_idx_Nurse_TurnR_180) // FUNCTION: SHH 0x10a30680 // FUNCTION: SHH360 0x82d71230
bool bRotating;

SCRIPT_SEQUENCE_INIT(seq_Nurse_TurnR_180) // FUNCTION: SHH 0x10a306d0 // FUNCTION: SHH360 0x82d6ef70
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_turnr180";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_TurnR_180) // FUNCTION: SHH 0x10a30700 // FUNCTION: SHH360 0x82d6ef98
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR_180, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a30860 // FUNCTION: SHH360 0x82d6ccd8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR_180, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDisableAllRotation = true; c.Anim_Translate(true, false, true); c.Anim_Translate(true, false, false); bRotating = false;) // FUNCTION: SHH 0x10a30880 // FUNCTION: SHH360 0x82d6cce0






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR_180, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a308d0 // FUNCTION: SHH360 0x82d6cd48


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR_180, char_script_Nurse, TFrameRangeCondition condition(0, 54, -1), ) // FUNCTION: SHH 0x10a30910 // FUNCTION: SHH360 0x82d6cda0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR_180, char_script_Nurse, TFrameRangeCondition condition(55, 55, 0), bRotating = true;) // FUNCTION: SHH 0x10a30930 // FUNCTION: SHH360 0x82d6cda8

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnR_180, char_script_Nurse, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x10a30950 // FUNCTION: SHH360 0x82d6cdb8
SCRIPT_SEQUENCE_TICK(seq_Nurse_TurnR_180, char_script_Nurse) // FUNCTION: SHH 0x10a30970 // FUNCTION: SHH360 0x82d6f0f0
	if (bRotating)
	{
		TVector vFacing;
		c.AI_GetFacingToTarget(vFacing);
		if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(-vFacing, 200.0f, false, false); }
	}










SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_TurnR_180) // FUNCTION: SHH360 0x82d71298


short sq_idx_Nurse_TurnL_180;
SCRIPT_SEQUENCE(seq_Nurse_TurnL_180, char_script_Nurse, "Nurse_TurnL_180", sq_idx_Nurse_TurnL_180) // FUNCTION: SHH 0x10a30a90 // FUNCTION: SHH360 0x82d712e8
bool bRotating;

SCRIPT_SEQUENCE_INIT(seq_Nurse_TurnL_180) // FUNCTION: SHH 0x10a30ae0 // FUNCTION: SHH360 0x82d6f1b0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "nrs_turnl180";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_TurnL_180) // FUNCTION: SHH 0x10a30b10 // FUNCTION: SHH360 0x82d6f1d8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL_180, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a30c70 // FUNCTION: SHH360 0x82d6cdc0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL_180, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDisableAllRotation = true; c.Anim_Translate(true, false, true); c.Anim_Translate(true, false, false); bRotating = false;) // FUNCTION: SHH 0x10a30c90 // FUNCTION: SHH360 0x82d6cdc8






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL_180, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a30ce0 // FUNCTION: SHH360 0x82d6ce30


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL_180, char_script_Nurse, TFrameRangeCondition condition(0, 54, -1), ) // FUNCTION: SHH 0x10a30d20 // FUNCTION: SHH360 0x82d6ce88
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL_180, char_script_Nurse, TFrameRangeCondition condition(55, 55, 0), bRotating = true;) // FUNCTION: SHH 0x10a30d40 // FUNCTION: SHH360 0x82d6ce90

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_TurnL_180, char_script_Nurse, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x10a30d60 // FUNCTION: SHH360 0x82d6cea0
SCRIPT_SEQUENCE_TICK(seq_Nurse_TurnL_180, char_script_Nurse) // FUNCTION: SHH 0x10a30d80 // FUNCTION: SHH360 0x82d6f330
	if (bRotating)
	{
		TVector vFacing;
		c.AI_GetFacingToTarget(vFacing);
		if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(-vFacing, 200.0f, false, false); }
	}









SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_TurnL_180) // FUNCTION: SHH360 0x82d71350



short sq_idx_Nurse_RunF;
SCRIPT_SEQUENCE(seq_Nurse_RunF, char_script_Nurse, "Nurse_RunF", sq_idx_Nurse_RunF) // FUNCTION: SHH 0x10a30ea0 // FUNCTION: SHH360 0x82d713a0

SCRIPT_SEQUENCE_INIT(seq_Nurse_RunF) // FUNCTION: SHH 0x10a30ef0 // FUNCTION: SHH360 0x82d6f3f0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "NRS_WalkF_v1";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_RunF) // FUNCTION: SHH 0x10a30f30 // FUNCTION: SHH360 0x82d6f428
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_RunF, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a30fd0 // FUNCTION: SHH360 0x82d6cea8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_RunF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a30ff0 // FUNCTION: SHH360 0x82d6ceb0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_RunF, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a31010 // FUNCTION: SHH360 0x82d6ceb8
SCRIPT_SEQUENCE_TICK(seq_Nurse_RunF, char_script_Nurse) // FUNCTION: SHH 0x10a31030 // FUNCTION: SHH360 0x82d6cec0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_RunF) // FUNCTION: SHH360 0x82d71408




short sq_idx_Nurse_Omni_Walk;
SCRIPT_SEQUENCE(seq_Nurse_Omni_Walk, char_script_Nurse, "Nurse_Omni_Walk", sq_idx_Nurse_Omni_Walk) // FUNCTION: SHH 0x10a31060 // FUNCTION: SHH360 0x82d71458

SCRIPT_SEQUENCE_INIT(seq_Nurse_Omni_Walk) // FUNCTION: SHH 0x10a310b0 // FUNCTION: SHH360 0x82d6f4e8
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "testwalk, nrs_walkr, nrs_walkb, nrs_walkl, nrs_idle_v1";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Omni_Walk) // FUNCTION: SHH 0x10a31100 // FUNCTION: SHH360 0x82d6f528

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Walk, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a311a0 // FUNCTION: SHH360 0x82d6cec8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Walk, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a311c0 // FUNCTION: SHH360 0x82d6ced0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Walk, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a311e0 // FUNCTION: SHH360 0x82d6ced8
SCRIPT_SEQUENCE_TICK(seq_Nurse_Omni_Walk, char_script_Nurse) // FUNCTION: SHH 0x10a31200 // FUNCTION: SHH360 0x82d6cee0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Omni_Walk) // FUNCTION: SHH360 0x82d714c0



short sq_idx_Nurse_Omni_Run;
SCRIPT_SEQUENCE(seq_Nurse_Omni_Run, char_script_Nurse, "Nurse_Omni_Run", sq_idx_Nurse_Omni_Run) // FUNCTION: SHH 0x10a31230 // FUNCTION: SHH360 0x82d71510

SCRIPT_SEQUENCE_INIT(seq_Nurse_Omni_Run) // FUNCTION: SHH 0x10a31280 // FUNCTION: SHH360 0x82d6f5e8
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "testwalk, nrs_walkr, nrs_walkb, nrs_walkl, nrs_idle_v1";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Omni_Run) // FUNCTION: SHH 0x10a312d0 // FUNCTION: SHH360 0x82d6f628
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Run, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a31390 // FUNCTION: SHH360 0x82d6cee8

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Run, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a313b0 // FUNCTION: SHH360 0x82d6cef0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Run, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10a313d0 // FUNCTION: SHH360 0x82d6cef8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Run, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a313f0 // FUNCTION: SHH360 0x82d6cf00
SCRIPT_SEQUENCE_TICK(seq_Nurse_Omni_Run, char_script_Nurse) // FUNCTION: SHH 0x10a31410 // FUNCTION: SHH360 0x82d6cf08

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Omni_Run) // FUNCTION: SHH360 0x82d71578



short sq_idx_Nurse_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Nurse_Omni_Stalk, char_script_Nurse, "Nurse_Omni_Stalk", sq_idx_Nurse_Omni_Stalk) // FUNCTION: SHH 0x10a31440 // FUNCTION: SHH360 0x82d715c8

SCRIPT_SEQUENCE_INIT(seq_Nurse_Omni_Stalk) // FUNCTION: SHH 0x10a31490 // FUNCTION: SHH360 0x82d6f700
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "testwalk, nrs_walkr, nrs_walkb, nrs_walkl, nrs_idle_v1";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Omni_Stalk) // FUNCTION: SHH 0x10a314d0 // FUNCTION: SHH360 0x82d6f730

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Stalk, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a31570 // FUNCTION: SHH360 0x82d6cf10


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Stalk, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a31590 // FUNCTION: SHH360 0x82d6cf18
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Omni_Stalk, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a315b0 // FUNCTION: SHH360 0x82d6cf20
SCRIPT_SEQUENCE_TICK(seq_Nurse_Omni_Stalk, char_script_Nurse) // FUNCTION: SHH 0x10a315d0 // FUNCTION: SHH360 0x82d6cf28

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Omni_Stalk) // FUNCTION: SHH360 0x82d71630



short sq_idx_Nurse_IMS_Door_Open;
SCRIPT_SEQUENCE(seq_Nurse_IMS_Door_Open, char_script_Nurse, "Nurse_IMS_Door_Open", sq_idx_Nurse_IMS_Door_Open) // FUNCTION: SHH 0x10a31600 // FUNCTION: SHH360 0x82d71680

SCRIPT_SEQUENCE_INIT(seq_Nurse_IMS_Door_Open) // FUNCTION: SHH 0x10a31650 // FUNCTION: SHH360 0x82d6f7f0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "ims_nrs_doorl_slash";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_IMS_Door_Open) // FUNCTION: SHH 0x10a31680 // FUNCTION: SHH360 0x82d6f818
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a31760 // FUNCTION: SHH360 0x82d6cf30
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10a31780 // FUNCTION: SHH360 0x82d6cf38


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.IMS_ClearIMS();

		c.Phys_RestoreCollisions();) // FUNCTION: SHH 0x10a317a0 // FUNCTION: SHH360 0x82d6cf40
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a317d0 // FUNCTION: SHH360 0x82d6cf78


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a31800 // FUNCTION: SHH360 0x82d6cf88
SCRIPT_SEQUENCE_TICK(seq_Nurse_IMS_Door_Open, char_script_Nurse) // FUNCTION: SHH 0x10a31820 // FUNCTION: SHH360 0x82d6cf90

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_IMS_Door_Open) // FUNCTION: SHH360 0x82d716e8



short sq_idx_Nurse_IMS_Door_Open_Bash_Right;
SCRIPT_SEQUENCE(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse, "Nurse_IMS_Door_Open_Bash_Right", sq_idx_Nurse_IMS_Door_Open_Bash_Right) // FUNCTION: SHH 0x10a31850 // FUNCTION: SHH360 0x82d71738

SCRIPT_SEQUENCE_INIT(seq_Nurse_IMS_Door_Open_Bash_Right) // FUNCTION: SHH 0x10a318a0 // FUNCTION: SHH360 0x82d6f908
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "ims_nrs_doorl_slash_x2";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_IMS_Door_Open_Bash_Right) // FUNCTION: SHH 0x10a318d0 // FUNCTION: SHH360 0x82d6f930
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a319b0 // FUNCTION: SHH360 0x82d6cf98
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10a319d0 // FUNCTION: SHH360 0x82d6cfa0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.IMS_ClearIMS();

		c.Phys_RestoreCollisions();) // FUNCTION: SHH 0x10a319f0 // FUNCTION: SHH360 0x82d6cfa8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a31a20 // FUNCTION: SHH360 0x82d6cfe0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a31a50 // FUNCTION: SHH360 0x82d6cff0
SCRIPT_SEQUENCE_TICK(seq_Nurse_IMS_Door_Open_Bash_Right, char_script_Nurse) // FUNCTION: SHH 0x10a31a70 // FUNCTION: SHH360 0x82d6cff8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_IMS_Door_Open_Bash_Right) // FUNCTION: SHH360 0x82d717a0



short sq_idx_Nurse_IMS_Door_Open_Right;
SCRIPT_SEQUENCE(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse, "Nurse_IMS_Door_Open_Right", sq_idx_Nurse_IMS_Door_Open_Right) // FUNCTION: SHH 0x10a31aa0 // FUNCTION: SHH360 0x82d717f0

SCRIPT_SEQUENCE_INIT(seq_Nurse_IMS_Door_Open_Right) // FUNCTION: SHH 0x10a31af0 // FUNCTION: SHH360 0x82d6fa20
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "ims_nrs_doorl_slash";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_IMS_Door_Open_Right) // FUNCTION: SHH 0x10a31b20 // FUNCTION: SHH360 0x82d6fa48
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a31c00 // FUNCTION: SHH360 0x82d6d000
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10a31c20 // FUNCTION: SHH360 0x82d6d008


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.IMS_ClearIMS();

		c.Phys_RestoreCollisions();) // FUNCTION: SHH 0x10a31c40 // FUNCTION: SHH360 0x82d6d010
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a31c70 // FUNCTION: SHH360 0x82d6d048


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a31ca0 // FUNCTION: SHH360 0x82d6d058
SCRIPT_SEQUENCE_TICK(seq_Nurse_IMS_Door_Open_Right, char_script_Nurse) // FUNCTION: SHH 0x10a31cc0 // FUNCTION: SHH360 0x82d6d060

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_IMS_Door_Open_Right) // FUNCTION: SHH360 0x82d71858



short sq_idx_Nurse_IMS_Door_Open_Bash;
SCRIPT_SEQUENCE(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse, "Nurse_IMS_Door_Open_Bash", sq_idx_Nurse_IMS_Door_Open_Bash) // FUNCTION: SHH 0x10a31cf0 // FUNCTION: SHH360 0x82d718a8

SCRIPT_SEQUENCE_INIT(seq_Nurse_IMS_Door_Open_Bash) // FUNCTION: SHH 0x10a31d40 // FUNCTION: SHH360 0x82d6fb38
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "ims_nrs_doorl_slash_x2";

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_IMS_Door_Open_Bash) // FUNCTION: SHH 0x10a31d70 // FUNCTION: SHH360 0x82d6fb60
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a31e50 // FUNCTION: SHH360 0x82d6d068
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10a31e70 // FUNCTION: SHH360 0x82d6d070


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.IMS_ClearIMS();

		c.Phys_RestoreCollisions();) // FUNCTION: SHH 0x10a31e90 // FUNCTION: SHH360 0x82d6d078
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a31ec0 // FUNCTION: SHH360 0x82d6d0b0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a31ef0 // FUNCTION: SHH360 0x82d6d0c0
SCRIPT_SEQUENCE_TICK(seq_Nurse_IMS_Door_Open_Bash, char_script_Nurse) // FUNCTION: SHH 0x10a31f10 // FUNCTION: SHH360 0x82d6d0c8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_IMS_Door_Open_Bash) // FUNCTION: SHH360 0x82d71910

// FUNCTION: SHH360 0x831c3258 static ??__Eseq_Nurse_Idle_inst@seq_Nurse_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c32d0 static ??__Eseq_Nurse_Idle1_inst@seq_Nurse_Idle1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3348 static ??__Eseq_Nurse_Idle2_inst@seq_Nurse_Idle2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c33c0 static ??__Eseq_Nurse_Pose1_inst@seq_Nurse_Pose1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3438 static ??__Eseq_Nurse_Pose1_Twitch_inst@seq_Nurse_Pose1_Twitch_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c34b0 static ??__Eseq_Nurse_Pose1_Cooldown_inst@seq_Nurse_Pose1_Cooldown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3528 static ??__Eseq_Nurse_Pose1_Alert_inst@seq_Nurse_Pose1_Alert_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c35a0 static ??__Eseq_Nurse_Pose2_inst@seq_Nurse_Pose2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3618 static ??__Eseq_Nurse_Pose2_Twitch_inst@seq_Nurse_Pose2_Twitch_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3690 static ??__Eseq_Nurse_Pose2_Cooldown_inst@seq_Nurse_Pose2_Cooldown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3708 static ??__Eseq_Nurse_Pose2_Alert_inst@seq_Nurse_Pose2_Alert_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3780 static ??__Eseq_Nurse_Pose3_inst@seq_Nurse_Pose3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c37f8 static ??__Eseq_Nurse_Pose3_Twitch_inst@seq_Nurse_Pose3_Twitch_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3870 static ??__Eseq_Nurse_Pose3_Cooldown_inst@seq_Nurse_Pose3_Cooldown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c38e8 static ??__Eseq_Nurse_Pose3_Alert_inst@seq_Nurse_Pose3_Alert_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3960 static ??__Eseq_Nurse_Pose4_inst@seq_Nurse_Pose4_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c39d8 static ??__Eseq_Nurse_Pose4_Twitch_inst@seq_Nurse_Pose4_Twitch_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3a50 static ??__Eseq_Nurse_Pose4_Cooldown_inst@seq_Nurse_Pose4_Cooldown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3ac8 static ??__Eseq_Nurse_Pose4_Alert_inst@seq_Nurse_Pose4_Alert_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3b40 static ??__Eseq_Nurse_Pose5_inst@seq_Nurse_Pose5_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3bb8 static ??__Eseq_Nurse_Pose5_Twitch_inst@seq_Nurse_Pose5_Twitch_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3c30 static ??__Eseq_Nurse_Pose5_Cooldown_inst@seq_Nurse_Pose5_Cooldown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3ca8 static ??__Eseq_Nurse_Pose5_Alert_inst@seq_Nurse_Pose5_Alert_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3d20 static ??__Eseq_Nurse_WalkF_1_inst@seq_Nurse_WalkF_1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3d98 static ??__Eseq_Nurse_WalkL_inst@seq_Nurse_WalkL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3e10 static ??__Eseq_Nurse_WalkR_inst@seq_Nurse_WalkR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3e88 static ??__Eseq_Nurse_WalkB_inst@seq_Nurse_WalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3f00 static ??__Eseq_Nurse_WalkF_2_inst@seq_Nurse_WalkF_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3f78 static ??__Eseq_Nurse_WalkF_3_inst@seq_Nurse_WalkF_3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c3ff0 static ??__Eseq_Nurse_TurnR_inst@seq_Nurse_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4068 static ??__Eseq_Nurse_TurnL_inst@seq_Nurse_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c40e0 static ??__Eseq_Nurse_TurnR_180_inst@seq_Nurse_TurnR_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4158 static ??__Eseq_Nurse_TurnL_180_inst@seq_Nurse_TurnL_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c41d0 static ??__Eseq_Nurse_RunF_inst@seq_Nurse_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4248 static ??__Eseq_Nurse_Omni_Walk_inst@seq_Nurse_Omni_Walk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c42c0 static ??__Eseq_Nurse_Omni_Run_inst@seq_Nurse_Omni_Run_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4338 static ??__Eseq_Nurse_Omni_Stalk_inst@seq_Nurse_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c43b0 static ??__Eseq_Nurse_IMS_Door_Open_inst@seq_Nurse_IMS_Door_Open_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4428 static ??__Eseq_Nurse_IMS_Door_Open_Bash_Right_inst@seq_Nurse_IMS_Door_Open_Bash_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c44a0 static ??__Eseq_Nurse_IMS_Door_Open_Right_inst@seq_Nurse_IMS_Door_Open_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4518 static ??__Eseq_Nurse_IMS_Door_Open_Bash_inst@seq_Nurse_IMS_Door_Open_Bash_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb998 static ??__Fseq_Nurse_Idle_inst@seq_Nurse_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb9f0 static ??__Fseq_Nurse_Idle1_inst@seq_Nurse_Idle1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fba48 static ??__Fseq_Nurse_Idle2_inst@seq_Nurse_Idle2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbaa0 static ??__Fseq_Nurse_Pose1_inst@seq_Nurse_Pose1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbaf8 static ??__Fseq_Nurse_Pose1_Twitch_inst@seq_Nurse_Pose1_Twitch_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbb50 static ??__Fseq_Nurse_Pose1_Cooldown_inst@seq_Nurse_Pose1_Cooldown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbba8 static ??__Fseq_Nurse_Pose1_Alert_inst@seq_Nurse_Pose1_Alert_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbc00 static ??__Fseq_Nurse_Pose2_inst@seq_Nurse_Pose2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbc58 static ??__Fseq_Nurse_Pose2_Twitch_inst@seq_Nurse_Pose2_Twitch_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbcb0 static ??__Fseq_Nurse_Pose2_Cooldown_inst@seq_Nurse_Pose2_Cooldown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbd08 static ??__Fseq_Nurse_Pose2_Alert_inst@seq_Nurse_Pose2_Alert_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbd60 static ??__Fseq_Nurse_Pose3_inst@seq_Nurse_Pose3_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbdb8 static ??__Fseq_Nurse_Pose3_Twitch_inst@seq_Nurse_Pose3_Twitch_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbe10 static ??__Fseq_Nurse_Pose3_Cooldown_inst@seq_Nurse_Pose3_Cooldown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbe68 static ??__Fseq_Nurse_Pose3_Alert_inst@seq_Nurse_Pose3_Alert_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbec0 static ??__Fseq_Nurse_Pose4_inst@seq_Nurse_Pose4_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbf18 static ??__Fseq_Nurse_Pose4_Twitch_inst@seq_Nurse_Pose4_Twitch_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbf70 static ??__Fseq_Nurse_Pose4_Cooldown_inst@seq_Nurse_Pose4_Cooldown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fbfc8 static ??__Fseq_Nurse_Pose4_Alert_inst@seq_Nurse_Pose4_Alert_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc020 static ??__Fseq_Nurse_Pose5_inst@seq_Nurse_Pose5_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc078 static ??__Fseq_Nurse_Pose5_Twitch_inst@seq_Nurse_Pose5_Twitch_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc0d0 static ??__Fseq_Nurse_Pose5_Cooldown_inst@seq_Nurse_Pose5_Cooldown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc128 static ??__Fseq_Nurse_Pose5_Alert_inst@seq_Nurse_Pose5_Alert_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc180 static ??__Fseq_Nurse_WalkF_1_inst@seq_Nurse_WalkF_1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc1d8 static ??__Fseq_Nurse_WalkL_inst@seq_Nurse_WalkL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc230 static ??__Fseq_Nurse_WalkR_inst@seq_Nurse_WalkR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc288 static ??__Fseq_Nurse_WalkB_inst@seq_Nurse_WalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc2e0 static ??__Fseq_Nurse_WalkF_2_inst@seq_Nurse_WalkF_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc338 static ??__Fseq_Nurse_WalkF_3_inst@seq_Nurse_WalkF_3_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc390 static ??__Fseq_Nurse_TurnR_inst@seq_Nurse_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc3e8 static ??__Fseq_Nurse_TurnL_inst@seq_Nurse_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc440 static ??__Fseq_Nurse_TurnR_180_inst@seq_Nurse_TurnR_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc498 static ??__Fseq_Nurse_TurnL_180_inst@seq_Nurse_TurnL_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc4f0 static ??__Fseq_Nurse_RunF_inst@seq_Nurse_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc548 static ??__Fseq_Nurse_Omni_Walk_inst@seq_Nurse_Omni_Walk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc5a0 static ??__Fseq_Nurse_Omni_Run_inst@seq_Nurse_Omni_Run_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc5f8 static ??__Fseq_Nurse_Omni_Stalk_inst@seq_Nurse_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc650 static ??__Fseq_Nurse_IMS_Door_Open_inst@seq_Nurse_IMS_Door_Open_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc6a8 static ??__Fseq_Nurse_IMS_Door_Open_Bash_Right_inst@seq_Nurse_IMS_Door_Open_Bash_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc700 static ??__Fseq_Nurse_IMS_Door_Open_Right_inst@seq_Nurse_IMS_Door_Open_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc758 static ??__Fseq_Nurse_IMS_Door_Open_Bash_inst@seq_Nurse_IMS_Door_Open_Bash_namespace@@YAXXZ
