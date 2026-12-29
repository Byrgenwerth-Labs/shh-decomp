// SHV_Swarm_SeqIMS.cpp
// flags: /D GCORE_IMPORT
#include "SHV_SwarmCharacter.h"
#include "AutoGenCharSeq.h"
#include "IWoundManager.h"
#include "../../Slayer/Standard/StdDynArray.hpp"






short sq_idx_Swarm_IMS_JumpSixFeet;
SCRIPT_SEQUENCE(seq_Swarm_IMS_JumpSixFeet, char_script_Swarm, "Swarm_IMS_JumpSixFeet", sq_idx_Swarm_IMS_JumpSixFeet) // FUNCTION: SHH 0x109d2d00 // FUNCTION: SHH360 0x82d2ead0
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_JumpSixFeet) // FUNCTION: SHH 0x109d2d50 // FUNCTION: SHH360 0x82d2c420
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_6ftGap_Jump";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_JumpSixFeet) // FUNCTION: SHH 0x109d2d80 // FUNCTION: SHH360 0x82d2c448
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_JumpSixFeet, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d2e40 // FUNCTION: SHH360 0x82d2be10
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_JumpSixFeet, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d2e60 // FUNCTION: SHH360 0x82d2be18

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_JumpSixFeet, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d2e80 // FUNCTION: SHH360 0x82d2be20
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_JumpSixFeet, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d2eb0 // FUNCTION: SHH360 0x82d2be30
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_JumpSixFeet, char_script_Swarm) // FUNCTION: SHH 0x109d2ed0 // FUNCTION: SHH360 0x82d2be38
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_JumpSixFeet) // FUNCTION: SHH360 0x82d2dc20



short sq_idx_Swarm_IMS_3ftLedge_Vault;
SCRIPT_SEQUENCE(seq_Swarm_IMS_3ftLedge_Vault, char_script_Swarm, "Swarm_IMS_3ftLedge_Vault", sq_idx_Swarm_IMS_3ftLedge_Vault) // FUNCTION: SHH 0x109d2f00 // FUNCTION: SHH360 0x82d2dc70
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_3ftLedge_Vault) // FUNCTION: SHH 0x109d2f50 // FUNCTION: SHH360 0x82d2c520
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_3ftLedge_Vault";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_3ftLedge_Vault) // FUNCTION: SHH 0x109d2f80 // FUNCTION: SHH360 0x82d2c548
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_3ftLedge_Vault, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3040 // FUNCTION: SHH360 0x82d2be40
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_3ftLedge_Vault, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d3060 // FUNCTION: SHH360 0x82d2be48

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_3ftLedge_Vault, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d3080 // FUNCTION: SHH360 0x82d2be50
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_3ftLedge_Vault, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d30b0 // FUNCTION: SHH360 0x82d2be60
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_3ftLedge_Vault, char_script_Swarm) // FUNCTION: SHH 0x109d30d0 // FUNCTION: SHH360 0x82d2be68
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_3ftLedge_Vault) // FUNCTION: SHH360 0x82d2dcd8



short sq_idx_Swarm_IMS_8fWall_JumpDown;
SCRIPT_SEQUENCE(seq_Swarm_IMS_8fWall_JumpDown, char_script_Swarm, "Swarm_IMS_8fWall_JumpDown", sq_idx_Swarm_IMS_8fWall_JumpDown) // FUNCTION: SHH 0x109d3100 // FUNCTION: SHH360 0x82d2dd28
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_8fWall_JumpDown) // FUNCTION: SHH 0x109d3150 // FUNCTION: SHH360 0x82d2c620
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_8fWall_Down";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_8fWall_JumpDown) // FUNCTION: SHH 0x109d3180 // FUNCTION: SHH360 0x82d2c648
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpDown, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3240 // FUNCTION: SHH360 0x82d2be70
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d3260 // FUNCTION: SHH360 0x82d2be78

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d3280 // FUNCTION: SHH360 0x82d2be80
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpDown, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d32b0 // FUNCTION: SHH360 0x82d2be90
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_8fWall_JumpDown, char_script_Swarm) // FUNCTION: SHH 0x109d32d0 // FUNCTION: SHH360 0x82d2be98
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_8fWall_JumpDown) // FUNCTION: SHH360 0x82d2dd90



short sq_idx_Swarm_IMS_8fWall_CrawlDown;
SCRIPT_SEQUENCE(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm, "Swarm_IMS_8fWall_CrawlDown", sq_idx_Swarm_IMS_8fWall_CrawlDown) // FUNCTION: SHH 0x109d3300 // FUNCTION: SHH360 0x82d2dde0
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_8fWall_CrawlDown) // FUNCTION: SHH 0x109d3350 // FUNCTION: SHH360 0x82d2c720
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_8fWall_DownV2";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_8fWall_CrawlDown) // FUNCTION: SHH 0x109d3380 // FUNCTION: SHH360 0x82d2c748
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3460 // FUNCTION: SHH360 0x82d2bea0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109d3480 // FUNCTION: SHH360 0x82d2bea8

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_RestoreCollisions();
		c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d34a0 // FUNCTION: SHH360 0x82d2beb0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d34d0 // FUNCTION: SHH360 0x82d2bee8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d3500 // FUNCTION: SHH360 0x82d2bef8
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_8fWall_CrawlDown, char_script_Swarm) // FUNCTION: SHH 0x109d3520 // FUNCTION: SHH360 0x82d2bf00
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_8fWall_CrawlDown) // FUNCTION: SHH360 0x82d2de48



short sq_idx_Swarm_IMS_8fWall_FlyDown;
SCRIPT_SEQUENCE(seq_Swarm_IMS_8fWall_FlyDown, char_script_Swarm, "Swarm_IMS_8fWall_FlyDown", sq_idx_Swarm_IMS_8fWall_FlyDown) // FUNCTION: SHH 0x109d3550 // FUNCTION: SHH360 0x82d2de98
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_8fWall_FlyDown) // FUNCTION: SHH 0x109d35a0 // FUNCTION: SHH360 0x82d2c838
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_8fWall_FlyDown";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_8fWall_FlyDown) // FUNCTION: SHH 0x109d35d0 // FUNCTION: SHH360 0x82d2c860
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyDown, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3690 // FUNCTION: SHH360 0x82d2bf08
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d36b0 // FUNCTION: SHH360 0x82d2bf10

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d36d0 // FUNCTION: SHH360 0x82d2bf18
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyDown, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d3700 // FUNCTION: SHH360 0x82d2bf28
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_8fWall_FlyDown, char_script_Swarm) // FUNCTION: SHH 0x109d3720 // FUNCTION: SHH360 0x82d2bf30
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_8fWall_FlyDown) // FUNCTION: SHH360 0x82d2df00



short sq_idx_Swarm_IMS_8fWall_JumpUp;
SCRIPT_SEQUENCE(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm, "Swarm_IMS_8fWall_JumpUp", sq_idx_Swarm_IMS_8fWall_JumpUp) // FUNCTION: SHH 0x109d3750 // FUNCTION: SHH360 0x82d2df50
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_8fWall_JumpUp) // FUNCTION: SHH 0x109d37a0 // FUNCTION: SHH360 0x82d2c938
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_8fWall_Up";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_8fWall_JumpUp) // FUNCTION: SHH 0x109d37d0 // FUNCTION: SHH360 0x82d2c960
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d38b0 // FUNCTION: SHH360 0x82d2bf38
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109d38d0 // FUNCTION: SHH360 0x82d2bf40

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d38f0 // FUNCTION: SHH360 0x82d2bf48


	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d3920 // FUNCTION: SHH360 0x82d2bf88
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d3950 // FUNCTION: SHH360 0x82d2bf98
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_8fWall_JumpUp, char_script_Swarm) // FUNCTION: SHH 0x109d3970 // FUNCTION: SHH360 0x82d2bfa0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_8fWall_JumpUp) // FUNCTION: SHH360 0x82d2dfb8



short sq_idx_Swarm_IMS_8fWall_FlyUp;
SCRIPT_SEQUENCE(seq_Swarm_IMS_8fWall_FlyUp, char_script_Swarm, "Swarm_IMS_8fWall_FlyUp", sq_idx_Swarm_IMS_8fWall_FlyUp) // FUNCTION: SHH 0x109d39a0 // FUNCTION: SHH360 0x82d2e008
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_8fWall_FlyUp) // FUNCTION: SHH 0x109d39f0 // FUNCTION: SHH360 0x82d2ca50
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_8fWall_FlyUp";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_8fWall_FlyUp) // FUNCTION: SHH 0x109d3a20 // FUNCTION: SHH360 0x82d2ca78
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyUp, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3ae0 // FUNCTION: SHH360 0x82d2bfa8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyUp, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d3b00 // FUNCTION: SHH360 0x82d2bfb0

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyUp, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d3b20 // FUNCTION: SHH360 0x82d2bfb8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_8fWall_FlyUp, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d3b50 // FUNCTION: SHH360 0x82d2bfc8
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_8fWall_FlyUp, char_script_Swarm) // FUNCTION: SHH 0x109d3b70 // FUNCTION: SHH360 0x82d2bfd0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_8fWall_FlyUp) // FUNCTION: SHH360 0x82d2e070



short sq_idx_Swarm_IMS_12fWall_JumpDown;
SCRIPT_SEQUENCE(seq_Swarm_IMS_12fWall_JumpDown, char_script_Swarm, "Swarm_IMS_12fWall_JumpDown", sq_idx_Swarm_IMS_12fWall_JumpDown) // FUNCTION: SHH 0x109d3ba0 // FUNCTION: SHH360 0x82d2e0c0
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_12fWall_JumpDown) // FUNCTION: SHH 0x109d3bf0 // FUNCTION: SHH360 0x82d2cb50
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_12fWall_Down";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_12fWall_JumpDown) // FUNCTION: SHH 0x109d3c20 // FUNCTION: SHH360 0x82d2cb78
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_JumpDown, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3ce0 // FUNCTION: SHH360 0x82d2bfd8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_JumpDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d3d00 // FUNCTION: SHH360 0x82d2bfe0

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_JumpDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d3d20 // FUNCTION: SHH360 0x82d2bfe8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_JumpDown, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d3d50 // FUNCTION: SHH360 0x82d2bff8
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_12fWall_JumpDown, char_script_Swarm) // FUNCTION: SHH 0x109d3d70 // FUNCTION: SHH360 0x82d2c000
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_12fWall_JumpDown) // FUNCTION: SHH360 0x82d2e128



short sq_idx_Swarm_IMS_12fWall_CrawlDown;
SCRIPT_SEQUENCE(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm, "Swarm_IMS_12fWall_CrawlDown", sq_idx_Swarm_IMS_12fWall_CrawlDown) // FUNCTION: SHH 0x109d3da0 // FUNCTION: SHH360 0x82d2e178
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_12fWall_CrawlDown) // FUNCTION: SHH 0x109d3df0 // FUNCTION: SHH360 0x82d2cc50
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_12fWall_DownV2";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_12fWall_CrawlDown) // FUNCTION: SHH 0x109d3e20 // FUNCTION: SHH360 0x82d2cc78
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d3f00 // FUNCTION: SHH360 0x82d2c008
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109d3f20 // FUNCTION: SHH360 0x82d2c010

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_RestoreCollisions();
		c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d3f40 // FUNCTION: SHH360 0x82d2c018
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d3f70 // FUNCTION: SHH360 0x82d2c050
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d3fa0 // FUNCTION: SHH360 0x82d2c060
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_12fWall_CrawlDown, char_script_Swarm) // FUNCTION: SHH 0x109d3fc0 // FUNCTION: SHH360 0x82d2c068
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_12fWall_CrawlDown) // FUNCTION: SHH360 0x82d2e1e0



short sq_idx_Swarm_IMS_12fWall_FlyDown;
SCRIPT_SEQUENCE(seq_Swarm_IMS_12fWall_FlyDown, char_script_Swarm, "Swarm_IMS_12fWall_FlyDown", sq_idx_Swarm_IMS_12fWall_FlyDown) // FUNCTION: SHH 0x109d3ff0 // FUNCTION: SHH360 0x82d2e230
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_12fWall_FlyDown) // FUNCTION: SHH 0x109d4040 // FUNCTION: SHH360 0x82d2cd68
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_12fWall_FlyDown";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_12fWall_FlyDown) // FUNCTION: SHH 0x109d4070 // FUNCTION: SHH360 0x82d2cd90
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_FlyDown, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4130 // FUNCTION: SHH360 0x82d2c070
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_FlyDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d4150 // FUNCTION: SHH360 0x82d2c078

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_FlyDown, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d4170 // FUNCTION: SHH360 0x82d2c080
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_12fWall_FlyDown, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d41a0 // FUNCTION: SHH360 0x82d2c090
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_12fWall_FlyDown, char_script_Swarm) // FUNCTION: SHH 0x109d41c0 // FUNCTION: SHH360 0x82d2c098
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_12fWall_FlyDown) // FUNCTION: SHH360 0x82d2e298



short sq_idx_Swarm_IMS_5fWall_Emerge;
SCRIPT_SEQUENCE(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm, "Swarm_IMS_5fWall_Emerge", sq_idx_Swarm_IMS_5fWall_Emerge) // FUNCTION: SHH 0x109d41f0 // FUNCTION: SHH360 0x82d2e2e8
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_5fWall_Emerge) // FUNCTION: SHH 0x109d4240 // FUNCTION: SHH360 0x82d2ce68
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_Emerge_WallHole";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_5fWall_Emerge) // FUNCTION: SHH 0x109d4270 // FUNCTION: SHH360 0x82d2ce90
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4350 // FUNCTION: SHH360 0x82d2c0a0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109d4370 // FUNCTION: SHH360 0x82d2c0a8

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_RestoreCollisions();
		c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d4390 // FUNCTION: SHH360 0x82d2c0b0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d43c0 // FUNCTION: SHH360 0x82d2c0e8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d43f0 // FUNCTION: SHH360 0x82d2c0f8
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_5fWall_Emerge, char_script_Swarm) // FUNCTION: SHH 0x109d4410 // FUNCTION: SHH360 0x82d2c100
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_5fWall_Emerge) // FUNCTION: SHH360 0x82d2e350



short sq_idx_Swarm_IMS_Ceiling_Emerge;
SCRIPT_SEQUENCE(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm, "Swarm_IMS_Ceiling_Emerge", sq_idx_Swarm_IMS_Ceiling_Emerge) // FUNCTION: SHH 0x109d4440 // FUNCTION: SHH360 0x82d2e3a0
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_Ceiling_Emerge) // FUNCTION: SHH 0x109d4490 // FUNCTION: SHH360 0x82d2cf80
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_inair);
	m_animName = "Swm_IMS_Emerge_CeilingHole";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_Ceiling_Emerge) // FUNCTION: SHH 0x109d44d0 // FUNCTION: SHH360 0x82d2cfb8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d45b0 // FUNCTION: SHH360 0x82d2c108
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109d45d0 // FUNCTION: SHH360 0x82d2c110

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_RestoreCollisions();
		c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d45f0 // FUNCTION: SHH360 0x82d2c118
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d4620 // FUNCTION: SHH360 0x82d2c150
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d4650 // FUNCTION: SHH360 0x82d2c160
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_Ceiling_Emerge, char_script_Swarm) // FUNCTION: SHH 0x109d4670 // FUNCTION: SHH360 0x82d2c168
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_Ceiling_Emerge) // FUNCTION: SHH360 0x82d2e408



short sq_idx_Swarm_IMS_2fFloorLip_Emerge;
SCRIPT_SEQUENCE(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm, "Swarm_IMS_2fFloorLip_Emerge", sq_idx_Swarm_IMS_2fFloorLip_Emerge) // FUNCTION: SHH 0x109d46a0 // FUNCTION: SHH360 0x82d2e458
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_2fFloorLip_Emerge) // FUNCTION: SHH 0x109d46f0 // FUNCTION: SHH360 0x82d2d0a8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_Emerge_FloorHole2ftLip";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_2fFloorLip_Emerge) // FUNCTION: SHH 0x109d4720 // FUNCTION: SHH360 0x82d2d0d0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4800 // FUNCTION: SHH360 0x82d2c170
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109d4820 // FUNCTION: SHH360 0x82d2c178

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_RestoreCollisions();
		c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d4840 // FUNCTION: SHH360 0x82d2c180
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d4870 // FUNCTION: SHH360 0x82d2c1b8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d48a0 // FUNCTION: SHH360 0x82d2c1c8
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_2fFloorLip_Emerge, char_script_Swarm) // FUNCTION: SHH 0x109d48c0 // FUNCTION: SHH360 0x82d2c1d0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_2fFloorLip_Emerge) // FUNCTION: SHH360 0x82d2e4c0



short sq_idx_Swarm_IMS_16in8in_Gap_Squeeze;
SCRIPT_SEQUENCE(seq_Swarm_IMS_16in8in_Gap_Squeeze, char_script_Swarm, "Swarm_IMS_16in8in_Gap_Squeeze", sq_idx_Swarm_IMS_16in8in_Gap_Squeeze) // FUNCTION: SHH 0x109d48f0 // FUNCTION: SHH360 0x82d2e510
SCRIPT_SEQUENCE_INIT(seq_Swarm_IMS_16in8in_Gap_Squeeze) // FUNCTION: SHH 0x109d4940 // FUNCTION: SHH360 0x82d2d1c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_IMS_16inWallGap_V1";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_IMS_16in8in_Gap_Squeeze) // FUNCTION: SHH 0x109d4970 // FUNCTION: SHH360 0x82d2d1e8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_16in8in_Gap_Squeeze, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4a30 // FUNCTION: SHH360 0x82d2c1d8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_16in8in_Gap_Squeeze, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x109d4a50 // FUNCTION: SHH360 0x82d2c1e0

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_16in8in_Gap_Squeeze, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d4a70 // FUNCTION: SHH360 0x82d2c1e8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_IMS_16in8in_Gap_Squeeze, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d4aa0 // FUNCTION: SHH360 0x82d2c1f8
SCRIPT_SEQUENCE_TICK(seq_Swarm_IMS_16in8in_Gap_Squeeze, char_script_Swarm) // FUNCTION: SHH 0x109d4ac0 // FUNCTION: SHH360 0x82d2c200
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_IMS_16in8in_Gap_Squeeze) // FUNCTION: SHH360 0x82d2e578


short sq_idx_Swarm_Incubator_Idle;
SCRIPT_SEQUENCE(seq_Swarm_Incubator_Idle, char_script_Swarm, "Swarm_Incubator_Idle", sq_idx_Swarm_Incubator_Idle) // FUNCTION: SHH 0x109d4af0 // FUNCTION: SHH360 0x82d2e5c8

SCRIPT_SEQUENCE_INIT(seq_Swarm_Incubator_Idle) // FUNCTION: SHH 0x109d4b40 // FUNCTION: SHH360 0x82d2d2c0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_swm_incubator_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Incubator_Idle) // FUNCTION: SHH 0x109d4b80 // FUNCTION: SHH360 0x82d2d2f8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Incubator_Idle, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4c00 // FUNCTION: SHH360 0x82d2c208
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Incubator_Idle, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d4c20 // FUNCTION: SHH360 0x82d2c210
SCRIPT_SEQUENCE_TICK(seq_Swarm_Incubator_Idle, char_script_Swarm) // FUNCTION: SHH 0x109d4c40 // FUNCTION: SHH360 0x82d2c218

SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Incubator_Idle) // FUNCTION: SHH360 0x82d2e630



short sq_idx_Swarm_Incubator_Leap;
SCRIPT_SEQUENCE(seq_Swarm_Incubator_Leap, char_script_Swarm, "Swarm_Incubator_Leap", sq_idx_Swarm_Incubator_Leap) // FUNCTION: SHH 0x109d4c70 // FUNCTION: SHH360 0x82d2e680

SCRIPT_SEQUENCE_INIT(seq_Swarm_Incubator_Leap) // FUNCTION: SHH 0x109d4cc0 // FUNCTION: SHH360 0x82d2d3a0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_swm_incubator_leap";

SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Incubator_Leap) // FUNCTION: SHH 0x109d4cf0 // FUNCTION: SHH360 0x82d2d3c8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Incubator_Leap, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4db0 // FUNCTION: SHH360 0x82d2c220
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Incubator_Leap, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bIsFlyer = true;) // FUNCTION: SHH 0x109d4dd0 // FUNCTION: SHH360 0x82d2c228
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Incubator_Leap, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_Hover, 0, 10, false);) // FUNCTION: SHH 0x109d4df0 // FUNCTION: SHH360 0x82d2c238



	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Incubator_Leap, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d4e20 // FUNCTION: SHH360 0x82d2c258
SCRIPT_SEQUENCE_TICK(seq_Swarm_Incubator_Leap, char_script_Swarm) // FUNCTION: SHH 0x109d4e40 // FUNCTION: SHH360 0x82d2c260

SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Incubator_Leap) // FUNCTION: SHH360 0x82d2e6e8








short sq_idx_Swarm_Stunned_OnBack;
SCRIPT_SEQUENCE(seq_Swarm_Stunned_OnBack, char_script_Swarm, "Swarm_Stunned_OnBack", sq_idx_Swarm_Stunned_OnBack) // FUNCTION: SHH 0x109d4e70 // FUNCTION: SHH360 0x82d2e738
SCRIPT_SEQUENCE_INIT(seq_Swarm_Stunned_OnBack) // FUNCTION: SHH 0x109d4ec0 // FUNCTION: SHH360 0x82d2d4a0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Stunned_OnBack";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Stunned_OnBack) // FUNCTION: SHH 0x109d4f00 // FUNCTION: SHH360 0x82d2d4d8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d4fc0 // FUNCTION: SHH360 0x82d2c268
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Stun_GetCurrent() < 0.0f) { c.Blend(sq_idx_Swarm_Stunned_OnBack_Death, 0, 10, false); } else { c.Phys_AddVeloc(0.0f, 0.0f, 25.0f); c.Rotate_FaceTarget(c.stalkTarget, 100.0f, 0, 0.0f); }) // FUNCTION: SHH 0x109d4fe0 // FUNCTION: SHH360 0x82d2c270











	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_OnBack_Getup, 0, 4, false);) // FUNCTION: SHH 0x109d5060 // FUNCTION: SHH360 0x82d2c308
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d5090 // FUNCTION: SHH360 0x82d2c328
SCRIPT_SEQUENCE_TICK(seq_Swarm_Stunned_OnBack, char_script_Swarm) // FUNCTION: SHH 0x109d50b0 // FUNCTION: SHH360 0x82d2c330

SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Stunned_OnBack) // FUNCTION: SHH360 0x82d2e7a0
short sq_idx_Swarm_Stunned_OnBack_Death;
SCRIPT_SEQUENCE(seq_Swarm_Stunned_OnBack_Death, char_script_Swarm, "Swarm_Stunned_OnBack_Death", sq_idx_Swarm_Stunned_OnBack_Death) // FUNCTION: SHH 0x109d50e0 // FUNCTION: SHH360 0x82d2e7f0
SCRIPT_SEQUENCE_INIT(seq_Swarm_Stunned_OnBack_Death) // FUNCTION: SHH 0x109d5130 // FUNCTION: SHH360 0x82d2d5b0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_animName = "Swm_Stunned_OnBack";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Stunned_OnBack_Death) // FUNCTION: SHH 0x109d5160 // FUNCTION: SHH360 0x82d2db48
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack_Death, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d5220 // FUNCTION: SHH360 0x82d2c338
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack_Death, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Rotate_FaceTarget(c.stalkTarget, 100.0f, 0, 0.0f);) // FUNCTION: SHH 0x109d5240 // FUNCTION: SHH360 0x82d2c340


	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack_Death, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 13) { c.SetFriction(200.0f); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SWM_Pistol"), TIDStringLiteral("bind_tail")); c.SwitchState(13, false); }) // FUNCTION: SHH 0x109d5280 // FUNCTION: SHH360 0x82d2d8b8






	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnBack_Death, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d5410 // FUNCTION: SHH360 0x82d2c360
SCRIPT_SEQUENCE_TICK(seq_Swarm_Stunned_OnBack_Death, char_script_Swarm) // FUNCTION: SHH 0x109d5430 // FUNCTION: SHH360 0x82d2d9c8
	if (!c.IsOnGround())
	{
		c.Phys_AddVeloc(0.0f, 0.0f, 25.0f);
	}
	else if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 13)
	{
		c.SetFriction(200.0f);
		GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SWM_Pistol"), TIDStringLiteral("bind_tail"));
		c.SwitchState(13, false);
	}
	float animSpeed = c.Anim_GetSpeed(0) - 0.00625f;
	if (animSpeed < 0.0f)
		animSpeed = 0.0f;
	c.Anim_SetSpeed(animSpeed, 0);



SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Stunned_OnBack_Death) // FUNCTION: SHH360 0x82d2e858



short sq_idx_Swarm_OnBack_Getup;
SCRIPT_SEQUENCE(seq_Swarm_OnBack_Getup, char_script_Swarm, "Swarm_OnBack_Getup", sq_idx_Swarm_OnBack_Getup) // FUNCTION: SHH 0x109d5650 // FUNCTION: SHH360 0x82d2e8a8
SCRIPT_SEQUENCE_INIT(seq_Swarm_OnBack_Getup) // FUNCTION: SHH 0x109d56a0 // FUNCTION: SHH360 0x82d2d5d8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Stunned_OnBack_TrnsToIdle";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_OnBack_Getup) // FUNCTION: SHH 0x109d56e0 // FUNCTION: SHH360 0x82d2d610
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnBack_Getup, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d57a0 // FUNCTION: SHH360 0x82d2c368
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnBack_Getup, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d57c0 // FUNCTION: SHH360 0x82d2c370

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnBack_Getup, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tAttackDelay = 1.0f;) // FUNCTION: SHH 0x109d57f0 // FUNCTION: SHH360 0x82d2c380
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnBack_Getup, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d5820 // FUNCTION: SHH360 0x82d2c3b0
SCRIPT_SEQUENCE_TICK(seq_Swarm_OnBack_Getup, char_script_Swarm) // FUNCTION: SHH 0x109d5840 // FUNCTION: SHH360 0x82d2c3b8
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_OnBack_Getup) // FUNCTION: SHH360 0x82d2e910



short sq_idx_Swarm_Stunned_OnFront;
SCRIPT_SEQUENCE(seq_Swarm_Stunned_OnFront, char_script_Swarm, "Swarm_Stunned_OnFront", sq_idx_Swarm_Stunned_OnFront) // FUNCTION: SHH 0x109d5870 // FUNCTION: SHH360 0x82d2e960
SCRIPT_SEQUENCE_INIT(seq_Swarm_Stunned_OnFront) // FUNCTION: SHH 0x109d58c0 // FUNCTION: SHH360 0x82d2d6e8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_animName = "Swm_Stunned_OnFront";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Stunned_OnFront) // FUNCTION: SHH 0x109d58f0 // FUNCTION: SHH360 0x82d2d710
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnFront, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d5990 // FUNCTION: SHH360 0x82d2c3c0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnFront, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_OnFront_Getup, 0, 4, false);) // FUNCTION: SHH 0x109d59b0 // FUNCTION: SHH360 0x82d2c3c8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Stunned_OnFront, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d59e0 // FUNCTION: SHH360 0x82d2c3e8
SCRIPT_SEQUENCE_TICK(seq_Swarm_Stunned_OnFront, char_script_Swarm) // FUNCTION: SHH 0x109d5a00 // FUNCTION: SHH360 0x82d2c3f0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Stunned_OnFront) // FUNCTION: SHH360 0x82d2e9c8



short sq_idx_Swarm_OnFront_Getup;
SCRIPT_SEQUENCE(seq_Swarm_OnFront_Getup, char_script_Swarm, "Swarm_OnFront_Getup", sq_idx_Swarm_OnFront_Getup) // FUNCTION: SHH 0x109d5a30 // FUNCTION: SHH360 0x82d2ea18
SCRIPT_SEQUENCE_INIT(seq_Swarm_OnFront_Getup) // FUNCTION: SHH 0x109d5a80 // FUNCTION: SHH360 0x82d2d7d0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_animName = "Swm_Stunned_OnFront_TrnsToIdle";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_OnFront_Getup) // FUNCTION: SHH 0x109d5ab0 // FUNCTION: SHH360 0x82d2d7f8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnFront_Getup, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d5b50 // FUNCTION: SHH360 0x82d2c3f8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnFront_Getup, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109d5b70 // FUNCTION: SHH360 0x82d2c400
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OnFront_Getup, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d5ba0 // FUNCTION: SHH360 0x82d2c410
SCRIPT_SEQUENCE_TICK(seq_Swarm_OnFront_Getup, char_script_Swarm) // FUNCTION: SHH 0x109d5bc0 // FUNCTION: SHH360 0x82d2c418
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_OnFront_Getup) // FUNCTION: SHH360 0x82d2ea80

// FUNCTION: SHH360 0x831bb638 static ??__Eseq_Swarm_IMS_JumpSixFeet_inst@seq_Swarm_IMS_JumpSixFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb6b0 static ??__Eseq_Swarm_IMS_3ftLedge_Vault_inst@seq_Swarm_IMS_3ftLedge_Vault_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb728 static ??__Eseq_Swarm_IMS_8fWall_JumpDown_inst@seq_Swarm_IMS_8fWall_JumpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb7a0 static ??__Eseq_Swarm_IMS_8fWall_CrawlDown_inst@seq_Swarm_IMS_8fWall_CrawlDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb818 static ??__Eseq_Swarm_IMS_8fWall_FlyDown_inst@seq_Swarm_IMS_8fWall_FlyDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb890 static ??__Eseq_Swarm_IMS_8fWall_JumpUp_inst@seq_Swarm_IMS_8fWall_JumpUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb908 static ??__Eseq_Swarm_IMS_8fWall_FlyUp_inst@seq_Swarm_IMS_8fWall_FlyUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb980 static ??__Eseq_Swarm_IMS_12fWall_JumpDown_inst@seq_Swarm_IMS_12fWall_JumpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb9f8 static ??__Eseq_Swarm_IMS_12fWall_CrawlDown_inst@seq_Swarm_IMS_12fWall_CrawlDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bba70 static ??__Eseq_Swarm_IMS_12fWall_FlyDown_inst@seq_Swarm_IMS_12fWall_FlyDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bbae8 static ??__Eseq_Swarm_IMS_5fWall_Emerge_inst@seq_Swarm_IMS_5fWall_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bbb60 static ??__Eseq_Swarm_IMS_Ceiling_Emerge_inst@seq_Swarm_IMS_Ceiling_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bbbd8 static ??__Eseq_Swarm_IMS_2fFloorLip_Emerge_inst@seq_Swarm_IMS_2fFloorLip_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bbc50 static ??__Eseq_Swarm_IMS_16in8in_Gap_Squeeze_inst@seq_Swarm_IMS_16in8in_Gap_Squeeze_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bbcc8 static ??__Eseq_Swarm_Incubator_Idle_inst@seq_Swarm_Incubator_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bbd40 static ??__Eseq_Swarm_Incubator_Leap_inst@seq_Swarm_Incubator_Leap_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bbdb8 static ??__Eseq_Swarm_Stunned_OnBack_inst@seq_Swarm_Stunned_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bbe30 static ??__Eseq_Swarm_Stunned_OnBack_Death_inst@seq_Swarm_Stunned_OnBack_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bbea8 static ??__Eseq_Swarm_OnBack_Getup_inst@seq_Swarm_OnBack_Getup_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bbf20 static ??__Eseq_Swarm_Stunned_OnFront_inst@seq_Swarm_Stunned_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bbf98 static ??__Eseq_Swarm_OnFront_Getup_inst@seq_Swarm_OnFront_Getup_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5f00 static ??__Fseq_Swarm_IMS_JumpSixFeet_inst@seq_Swarm_IMS_JumpSixFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5f58 static ??__Fseq_Swarm_IMS_3ftLedge_Vault_inst@seq_Swarm_IMS_3ftLedge_Vault_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5fb0 static ??__Fseq_Swarm_IMS_8fWall_JumpDown_inst@seq_Swarm_IMS_8fWall_JumpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6008 static ??__Fseq_Swarm_IMS_8fWall_CrawlDown_inst@seq_Swarm_IMS_8fWall_CrawlDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6060 static ??__Fseq_Swarm_IMS_8fWall_FlyDown_inst@seq_Swarm_IMS_8fWall_FlyDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f60b8 static ??__Fseq_Swarm_IMS_8fWall_JumpUp_inst@seq_Swarm_IMS_8fWall_JumpUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6110 static ??__Fseq_Swarm_IMS_8fWall_FlyUp_inst@seq_Swarm_IMS_8fWall_FlyUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6168 static ??__Fseq_Swarm_IMS_12fWall_JumpDown_inst@seq_Swarm_IMS_12fWall_JumpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f61c0 static ??__Fseq_Swarm_IMS_12fWall_CrawlDown_inst@seq_Swarm_IMS_12fWall_CrawlDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6218 static ??__Fseq_Swarm_IMS_12fWall_FlyDown_inst@seq_Swarm_IMS_12fWall_FlyDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6270 static ??__Fseq_Swarm_IMS_5fWall_Emerge_inst@seq_Swarm_IMS_5fWall_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f62c8 static ??__Fseq_Swarm_IMS_Ceiling_Emerge_inst@seq_Swarm_IMS_Ceiling_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6320 static ??__Fseq_Swarm_IMS_2fFloorLip_Emerge_inst@seq_Swarm_IMS_2fFloorLip_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6378 static ??__Fseq_Swarm_IMS_16in8in_Gap_Squeeze_inst@seq_Swarm_IMS_16in8in_Gap_Squeeze_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f63d0 static ??__Fseq_Swarm_Incubator_Idle_inst@seq_Swarm_Incubator_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6428 static ??__Fseq_Swarm_Incubator_Leap_inst@seq_Swarm_Incubator_Leap_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6480 static ??__Fseq_Swarm_Stunned_OnBack_inst@seq_Swarm_Stunned_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f64d8 static ??__Fseq_Swarm_Stunned_OnBack_Death_inst@seq_Swarm_Stunned_OnBack_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6530 static ??__Fseq_Swarm_OnBack_Getup_inst@seq_Swarm_OnBack_Getup_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6588 static ??__Fseq_Swarm_Stunned_OnFront_inst@seq_Swarm_Stunned_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f65e0 static ??__Fseq_Swarm_OnFront_Getup_inst@seq_Swarm_OnFront_Getup_namespace@@YAXXZ
