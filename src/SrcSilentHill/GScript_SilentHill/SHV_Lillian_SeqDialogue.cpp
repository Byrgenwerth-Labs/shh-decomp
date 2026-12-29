// SHV_Lillian_SeqDialogue.cpp
#include "SHV_LillianCharacter.h"
#include "AutoGenCharSeq.h"





short sq_idx_LIL_RockingChair_Idle;
SCRIPT_SEQUENCE(seq_LIL_RockingChair_Idle, char_script_Lillian, "LIL_RockingChair_Idle", sq_idx_LIL_RockingChair_Idle) // FUNCTION: SHH 0x10933400 // FUNCTION: SHH360 0x82cba8b0

SCRIPT_SEQUENCE_INIT(seq_LIL_RockingChair_Idle) // FUNCTION: SHH 0x10933450 // FUNCTION: SHH360 0x82cba918
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM03"));
	m_ScriptBinds.Add(TString("levelM11"));
	m_animName = "lil_dialog_rockch_idle";


SCRIPT_SEQUENCE_EVENTS(seq_LIL_RockingChair_Idle) // FUNCTION: SHH 0x10933520 // FUNCTION: SHH360 0x82cb8be0

	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Idle, char_script_Lillian, TDummyCondition condition, ) // FUNCTION: SHH 0x10933640 // FUNCTION: SHH360 0x82cb8670
	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Idle, char_script_Lillian, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10933660 // FUNCTION: SHH360 0x82cb8678
	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Idle, char_script_Lillian, TFrameRangeCondition condition(1, 1, 0),
		c.IMS_MeshAnimation("rch_dialog_rockch_idle", false, 0, -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x10933680 // FUNCTION: SHH360 0x82cb8680
	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Idle, char_script_Lillian, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x109336c0 // FUNCTION: SHH360 0x82cb86e0
SCRIPT_SEQUENCE_TICK(seq_LIL_RockingChair_Idle, char_script_Lillian) // FUNCTION: SHH 0x109336e0 // FUNCTION: SHH360 0x82cb86e8

SCRIPT_SEQUENCE_INSTANCE(seq_LIL_RockingChair_Idle) // FUNCTION: SHH360 0x82cb9890




short sq_idx_LIL_RockingChair_Rock;
SCRIPT_SEQUENCE(seq_LIL_RockingChair_Rock, char_script_Lillian, "LIL_RockingChair_Rock", sq_idx_LIL_RockingChair_Rock) // FUNCTION: SHH 0x10933710 // FUNCTION: SHH360 0x82cb98e0

SCRIPT_SEQUENCE_INIT(seq_LIL_RockingChair_Rock) // FUNCTION: SHH 0x10933760 // FUNCTION: SHH360 0x82cba9b8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM03"));
	m_ScriptBinds.Add(TString("levelM11"));
	m_animName = "LIL_RockCh_Rock";


SCRIPT_SEQUENCE_EVENTS(seq_LIL_RockingChair_Rock) // FUNCTION: SHH 0x10933830 // FUNCTION: SHH360 0x82cb8d00

	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Rock, char_script_Lillian, TDummyCondition condition, ) // FUNCTION: SHH 0x10933950 // FUNCTION: SHH360 0x82cb86f0
	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Rock, char_script_Lillian, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10933970 // FUNCTION: SHH360 0x82cb86f8
	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Rock, char_script_Lillian, TFrameRangeCondition condition(1, 1, 0),
		c.IMS_MeshAnimation("rch_rockch_rock", false, 0, -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x10933990 // FUNCTION: SHH360 0x82cb8700
	SCRIPT_SEQUENCE_EVENT(seq_LIL_RockingChair_Rock, char_script_Lillian, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x109339d0 // FUNCTION: SHH360 0x82cb8760
SCRIPT_SEQUENCE_TICK(seq_LIL_RockingChair_Rock, char_script_Lillian) // FUNCTION: SHH 0x109339f0 // FUNCTION: SHH360 0x82cb8768

SCRIPT_SEQUENCE_INSTANCE(seq_LIL_RockingChair_Rock) // FUNCTION: SHH360 0x82cb9948




short sq_idx_LIL_Rocking_Trans_Idle;
SCRIPT_SEQUENCE(seq_LIL_Rocking_Trans_Idle, char_script_Lillian, "LIL_Rocking_Trans_Idle", sq_idx_LIL_Rocking_Trans_Idle) // FUNCTION: SHH 0x10933a20 // FUNCTION: SHH360 0x82cb9998

SCRIPT_SEQUENCE_INIT(seq_LIL_Rocking_Trans_Idle) // FUNCTION: SHH 0x10933a70 // FUNCTION: SHH360 0x82cbaa58
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM03"));
	m_ScriptBinds.Add(TString("levelM11"));
	m_animName = "lil_rocktodialogidle_trans";


SCRIPT_SEQUENCE_EVENTS(seq_LIL_Rocking_Trans_Idle) // FUNCTION: SHH 0x10933b30 // FUNCTION: SHH360 0x82cb8e20

	SCRIPT_SEQUENCE_EVENT(seq_LIL_Rocking_Trans_Idle, char_script_Lillian, TDummyCondition condition, ) // FUNCTION: SHH 0x10933c70 // FUNCTION: SHH360 0x82cb8770
	SCRIPT_SEQUENCE_EVENT(seq_LIL_Rocking_Trans_Idle, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) // FUNCTION: SHH 0x10933c90 // FUNCTION: SHH360 0x82cb8778


	SCRIPT_SEQUENCE_EVENT(seq_LIL_Rocking_Trans_Idle, char_script_Lillian, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10933cc0 // FUNCTION: SHH360 0x82cb8798
	SCRIPT_SEQUENCE_EVENT(seq_LIL_Rocking_Trans_Idle, char_script_Lillian, TFrameRangeCondition condition(1, 1, 0),
		c.IMS_MeshAnimation("rch_rocktodialogidle_trans", false, 0, -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x10933ce0 // FUNCTION: SHH360 0x82cb87a0
	SCRIPT_SEQUENCE_EVENT(seq_LIL_Rocking_Trans_Idle, char_script_Lillian, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x10933d20 // FUNCTION: SHH360 0x82cb8800
SCRIPT_SEQUENCE_TICK(seq_LIL_Rocking_Trans_Idle, char_script_Lillian) // FUNCTION: SHH 0x10933d40 // FUNCTION: SHH360 0x82cb8808

SCRIPT_SEQUENCE_INSTANCE(seq_LIL_Rocking_Trans_Idle) // FUNCTION: SHH360 0x82cb9a00


























short sq_idx_LIL_HeadBobble;
SCRIPT_SEQUENCE(seq_LIL_HeadBobble, char_script_Lillian, "LIL_HeadBobble", sq_idx_LIL_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdBble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadBobble, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadBobble, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadBobble, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadBobble) short sq_idx_LIL_HeadBobbleVar; // FUNCTION: SHH 0x10933d70 // FUNCTION: SHH 0x10933dc0 // FUNCTION: SHH 0x10933e90 // FUNCTION: SHH 0x10933ef0 // FUNCTION: SHH 0x10933f10 // FUNCTION: SHH 0x10933f40 // FUNCTION: SHH360 0x82cb9a50 // FUNCTION: SHH360 0x82cbaaf0 // FUNCTION: SHH360 0x82cb8f58 // FUNCTION: SHH360 0x82cb8810 // FUNCTION: SHH360 0x82cb8818 // FUNCTION: SHH360 0x82cb8838 // FUNCTION: SHH360 0x82cb9ab8
SCRIPT_SEQUENCE(seq_LIL_HeadBobbleVar, char_script_Lillian, "LIL_HeadBobbleVar", sq_idx_LIL_HeadBobbleVar) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadBobbleVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadBobbleVar, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadBobbleVar, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadBobbleVar, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadBobbleVar) short sq_idx_LIL_HeadNod; // FUNCTION: SHH 0x10933f70 // FUNCTION: SHH 0x10933fc0 // FUNCTION: SHH 0x10934090 // FUNCTION: SHH 0x109340f0 // FUNCTION: SHH 0x10934110 // FUNCTION: SHH 0x10934140 // FUNCTION: SHH360 0x82cb9b08 // FUNCTION: SHH360 0x82cbab90 // FUNCTION: SHH360 0x82cb8fc8 // FUNCTION: SHH360 0x82cb8840 // FUNCTION: SHH360 0x82cb8848 // FUNCTION: SHH360 0x82cb8868 // FUNCTION: SHH360 0x82cb9b70
SCRIPT_SEQUENCE(seq_LIL_HeadNod, char_script_Lillian, "LIL_HeadNod", sq_idx_LIL_HeadNod) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadNod) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdNod"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadNod) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadNod, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadNod, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadNod, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadNod) short sq_idx_LIL_HeadShake; // FUNCTION: SHH 0x10934170 // FUNCTION: SHH 0x109341c0 // FUNCTION: SHH 0x10934290 // FUNCTION: SHH 0x109342f0 // FUNCTION: SHH 0x10934310 // FUNCTION: SHH 0x10934340 // FUNCTION: SHH360 0x82cb9bc0 // FUNCTION: SHH360 0x82cbac30 // FUNCTION: SHH360 0x82cb9038 // FUNCTION: SHH360 0x82cb8870 // FUNCTION: SHH360 0x82cb8878 // FUNCTION: SHH360 0x82cb8898 // FUNCTION: SHH360 0x82cb9c28
SCRIPT_SEQUENCE(seq_LIL_HeadShake, char_script_Lillian, "LIL_HeadShake", sq_idx_LIL_HeadShake) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdShke1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadShake, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadShake, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadShake, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadShake) short sq_idx_LIL_HeadShakeVar; // FUNCTION: SHH 0x10934370 // FUNCTION: SHH 0x109343c0 // FUNCTION: SHH 0x10934490 // FUNCTION: SHH 0x109344f0 // FUNCTION: SHH 0x10934510 // FUNCTION: SHH 0x10934540 // FUNCTION: SHH360 0x82cb9c78 // FUNCTION: SHH360 0x82cbacd0 // FUNCTION: SHH360 0x82cb90a8 // FUNCTION: SHH360 0x82cb88a0 // FUNCTION: SHH360 0x82cb88a8 // FUNCTION: SHH360 0x82cb88c8 // FUNCTION: SHH360 0x82cb9ce0
SCRIPT_SEQUENCE(seq_LIL_HeadShakeVar, char_script_Lillian, "LIL_HeadShakeVar", sq_idx_LIL_HeadShakeVar) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadShakeVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadShakeVar) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadShakeVar, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadShakeVar, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadShakeVar, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadShakeVar) short sq_idx_LIL_HeadShakeBobble; // FUNCTION: SHH 0x10934570 // FUNCTION: SHH 0x109345c0 // FUNCTION: SHH 0x10934690 // FUNCTION: SHH 0x109346f0 // FUNCTION: SHH 0x10934710 // FUNCTION: SHH 0x10934740 // FUNCTION: SHH360 0x82cb9d30 // FUNCTION: SHH360 0x82cbad70 // FUNCTION: SHH360 0x82cb9118 // FUNCTION: SHH360 0x82cb88d0 // FUNCTION: SHH360 0x82cb88d8 // FUNCTION: SHH360 0x82cb88f8 // FUNCTION: SHH360 0x82cb9d98
SCRIPT_SEQUENCE(seq_LIL_HeadShakeBobble, char_script_Lillian, "LIL_HeadShakeBobble", sq_idx_LIL_HeadShakeBobble) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadShakeBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdShkeBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadShakeBobble) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadShakeBobble, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadShakeBobble, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadShakeBobble, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadShakeBobble) short sq_idx_LIL_HeadTiltBobble; // FUNCTION: SHH 0x10934770 // FUNCTION: SHH 0x109347c0 // FUNCTION: SHH 0x10934890 // FUNCTION: SHH 0x109348f0 // FUNCTION: SHH 0x10934910 // FUNCTION: SHH 0x10934940 // FUNCTION: SHH360 0x82cb9de8 // FUNCTION: SHH360 0x82cbae10 // FUNCTION: SHH360 0x82cb9188 // FUNCTION: SHH360 0x82cb8900 // FUNCTION: SHH360 0x82cb8908 // FUNCTION: SHH360 0x82cb8928 // FUNCTION: SHH360 0x82cb9e50
SCRIPT_SEQUENCE(seq_LIL_HeadTiltBobble, char_script_Lillian, "LIL_HeadTiltBobble", sq_idx_LIL_HeadTiltBobble) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadTiltBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdTiltBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadTiltBobble) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadTiltBobble, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadTiltBobble, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadTiltBobble, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadTiltBobble) short sq_idx_LIL_HeadTiltHold; // FUNCTION: SHH 0x10934970 // FUNCTION: SHH 0x109349c0 // FUNCTION: SHH 0x10934a90 // FUNCTION: SHH 0x10934af0 // FUNCTION: SHH 0x10934b10 // FUNCTION: SHH 0x10934b40 // FUNCTION: SHH360 0x82cb9ea0 // FUNCTION: SHH360 0x82cbaeb0 // FUNCTION: SHH360 0x82cb91f8 // FUNCTION: SHH360 0x82cb8930 // FUNCTION: SHH360 0x82cb8938 // FUNCTION: SHH360 0x82cb8958 // FUNCTION: SHH360 0x82cb9f08
SCRIPT_SEQUENCE(seq_LIL_HeadTiltHold, char_script_Lillian, "LIL_HeadTiltHold", sq_idx_LIL_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadTiltHold) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdTiltHld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadTiltHold, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadTiltHold, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadTiltHold, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadTiltHold) short sq_idx_LIL_HeadTiltR; // FUNCTION: SHH 0x10934b70 // FUNCTION: SHH 0x10934bc0 // FUNCTION: SHH 0x10934c90 // FUNCTION: SHH 0x10934cf0 // FUNCTION: SHH 0x10934d10 // FUNCTION: SHH 0x10934d40 // FUNCTION: SHH360 0x82cb9f58 // FUNCTION: SHH360 0x82cbaf50 // FUNCTION: SHH360 0x82cb9268 // FUNCTION: SHH360 0x82cb8960 // FUNCTION: SHH360 0x82cb8968 // FUNCTION: SHH360 0x82cb8988 // FUNCTION: SHH360 0x82cb9fc0
SCRIPT_SEQUENCE(seq_LIL_HeadTiltR, char_script_Lillian, "LIL_HeadTiltR", sq_idx_LIL_HeadTiltR) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadTiltR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_HdTiltR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadTiltR) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadTiltR, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadTiltR, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadTiltR, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadTiltR) short sq_idx_LIL_LookL; // FUNCTION: SHH 0x10934d70 // FUNCTION: SHH 0x10934dc0 // FUNCTION: SHH 0x10934e90 // FUNCTION: SHH 0x10934ef0 // FUNCTION: SHH 0x10934f10 // FUNCTION: SHH 0x10934f40 // FUNCTION: SHH360 0x82cba010 // FUNCTION: SHH360 0x82cbaff0 // FUNCTION: SHH360 0x82cb92d8 // FUNCTION: SHH360 0x82cb8990 // FUNCTION: SHH360 0x82cb8998 // FUNCTION: SHH360 0x82cb89b8 // FUNCTION: SHH360 0x82cba078
SCRIPT_SEQUENCE(seq_LIL_LookL, char_script_Lillian, "LIL_LookL", sq_idx_LIL_LookL) SCRIPT_SEQUENCE_INIT(seq_LIL_LookL) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_LkL1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_LookL) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_LookL, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_LookL) short sq_idx_LIL_LookL_Var; // FUNCTION: SHH 0x10934f70 // FUNCTION: SHH 0x10934fc0 // FUNCTION: SHH 0x10935090 // FUNCTION: SHH 0x109350f0 // FUNCTION: SHH 0x10935110 // FUNCTION: SHH 0x10935140 // FUNCTION: SHH360 0x82cba0c8 // FUNCTION: SHH360 0x82cbb090 // FUNCTION: SHH360 0x82cb9348 // FUNCTION: SHH360 0x82cb89c0 // FUNCTION: SHH360 0x82cb89c8 // FUNCTION: SHH360 0x82cb89e8 // FUNCTION: SHH360 0x82cba130
SCRIPT_SEQUENCE(seq_LIL_LookL_Var, char_script_Lillian, "LIL_LookL_Var", sq_idx_LIL_LookL_Var) SCRIPT_SEQUENCE_INIT(seq_LIL_LookL_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_LkL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_LookL_Var) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL_Var, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL_Var, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_LookL_Var, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_LookL_Var) short sq_idx_LIL_LookL_HeadBobble; // FUNCTION: SHH 0x10935170 // FUNCTION: SHH 0x109351c0 // FUNCTION: SHH 0x10935290 // FUNCTION: SHH 0x109352f0 // FUNCTION: SHH 0x10935310 // FUNCTION: SHH 0x10935340 // FUNCTION: SHH360 0x82cba180 // FUNCTION: SHH360 0x82cbb130 // FUNCTION: SHH360 0x82cb93b8 // FUNCTION: SHH360 0x82cb89f0 // FUNCTION: SHH360 0x82cb89f8 // FUNCTION: SHH360 0x82cb8a18 // FUNCTION: SHH360 0x82cba1e8
SCRIPT_SEQUENCE(seq_LIL_LookL_HeadBobble, char_script_Lillian, "LIL_LookL_HeadBobble", sq_idx_LIL_LookL_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_LIL_LookL_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_LkLHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_LookL_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL_HeadBobble, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL_HeadBobble, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_LookL_HeadBobble, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_LookL_HeadBobble) short sq_idx_LIL_LookL_HeadShake; // FUNCTION: SHH 0x10935370 // FUNCTION: SHH 0x109353c0 // FUNCTION: SHH 0x10935490 // FUNCTION: SHH 0x109354f0 // FUNCTION: SHH 0x10935510 // FUNCTION: SHH 0x10935540 // FUNCTION: SHH360 0x82cba238 // FUNCTION: SHH360 0x82cbb1d0 // FUNCTION: SHH360 0x82cb9428 // FUNCTION: SHH360 0x82cb8a20 // FUNCTION: SHH360 0x82cb8a28 // FUNCTION: SHH360 0x82cb8a48 // FUNCTION: SHH360 0x82cba2a0
SCRIPT_SEQUENCE(seq_LIL_LookL_HeadShake, char_script_Lillian, "LIL_LookL_HeadShake", sq_idx_LIL_LookL_HeadShake) SCRIPT_SEQUENCE_INIT(seq_LIL_LookL_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_LkLHdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_LookL_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL_HeadShake, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookL_HeadShake, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_LookL_HeadShake, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_LookL_HeadShake) short sq_idx_LIL_LookR; // FUNCTION: SHH 0x10935570 // FUNCTION: SHH 0x109355c0 // FUNCTION: SHH 0x10935690 // FUNCTION: SHH 0x109356f0 // FUNCTION: SHH 0x10935710 // FUNCTION: SHH 0x10935740 // FUNCTION: SHH360 0x82cba2f0 // FUNCTION: SHH360 0x82cbb270 // FUNCTION: SHH360 0x82cb9498 // FUNCTION: SHH360 0x82cb8a50 // FUNCTION: SHH360 0x82cb8a58 // FUNCTION: SHH360 0x82cb8a78 // FUNCTION: SHH360 0x82cba358
SCRIPT_SEQUENCE(seq_LIL_LookR, char_script_Lillian, "LIL_LookR", sq_idx_LIL_LookR) SCRIPT_SEQUENCE_INIT(seq_LIL_LookR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_LkR1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_LookR) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookR, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookR, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_LookR, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_LookR) short sq_idx_LIL_LookR_Var; // FUNCTION: SHH 0x10935770 // FUNCTION: SHH 0x109357c0 // FUNCTION: SHH 0x10935890 // FUNCTION: SHH 0x109358f0 // FUNCTION: SHH 0x10935910 // FUNCTION: SHH 0x10935940 // FUNCTION: SHH360 0x82cba3a8 // FUNCTION: SHH360 0x82cbb310 // FUNCTION: SHH360 0x82cb9508 // FUNCTION: SHH360 0x82cb8a80 // FUNCTION: SHH360 0x82cb8a88 // FUNCTION: SHH360 0x82cb8aa8 // FUNCTION: SHH360 0x82cba410
SCRIPT_SEQUENCE(seq_LIL_LookR_Var, char_script_Lillian, "LIL_LookR_Var", sq_idx_LIL_LookR_Var) SCRIPT_SEQUENCE_INIT(seq_LIL_LookR_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_LkR2"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_LookR_Var) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookR_Var, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_LookR_Var, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_LookR_Var, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_LookR_Var) short sq_idx_LIL_NodDownUpOnce; // FUNCTION: SHH 0x10935970 // FUNCTION: SHH 0x109359c0 // FUNCTION: SHH 0x10935a90 // FUNCTION: SHH 0x10935af0 // FUNCTION: SHH 0x10935b10 // FUNCTION: SHH 0x10935b40 // FUNCTION: SHH360 0x82cba460 // FUNCTION: SHH360 0x82cbb3b0 // FUNCTION: SHH360 0x82cb9578 // FUNCTION: SHH360 0x82cb8ab0 // FUNCTION: SHH360 0x82cb8ab8 // FUNCTION: SHH360 0x82cb8ad8 // FUNCTION: SHH360 0x82cba4c8
SCRIPT_SEQUENCE(seq_LIL_NodDownUpOnce, char_script_Lillian, "LIL_NodDownUpOnce", sq_idx_LIL_NodDownUpOnce) SCRIPT_SEQUENCE_INIT(seq_LIL_NodDownUpOnce) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_SingHdNodDwnUp"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_NodDownUpOnce) SCRIPT_SEQUENCE_EVENT(seq_LIL_NodDownUpOnce, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_NodDownUpOnce, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_NodDownUpOnce, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_NodDownUpOnce) short sq_idx_LIL_SlightHeadBobble; // FUNCTION: SHH 0x10935b70 // FUNCTION: SHH 0x10935bc0 // FUNCTION: SHH 0x10935c90 // FUNCTION: SHH 0x10935cf0 // FUNCTION: SHH 0x10935d10 // FUNCTION: SHH 0x10935d40 // FUNCTION: SHH360 0x82cba518 // FUNCTION: SHH360 0x82cbb450 // FUNCTION: SHH360 0x82cb95e8 // FUNCTION: SHH360 0x82cb8ae0 // FUNCTION: SHH360 0x82cb8ae8 // FUNCTION: SHH360 0x82cb8b08 // FUNCTION: SHH360 0x82cba580
SCRIPT_SEQUENCE(seq_LIL_SlightHeadBobble, char_script_Lillian, "LIL_SlightHeadBobble", sq_idx_LIL_SlightHeadBobble) SCRIPT_SEQUENCE_INIT(seq_LIL_SlightHeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "LIL_SlightHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_SlightHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_LIL_SlightHeadBobble, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_SlightHeadBobble, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_SlightHeadBobble, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_SlightHeadBobble) short sq_idx_LIL_HeadDownHold; // FUNCTION: SHH 0x10935d70 // FUNCTION: SHH 0x10935dc0 // FUNCTION: SHH 0x10935e90 // FUNCTION: SHH 0x10935ef0 // FUNCTION: SHH 0x10935f10 // FUNCTION: SHH 0x10935f40 // FUNCTION: SHH360 0x82cba5d0 // FUNCTION: SHH360 0x82cbb4f0 // FUNCTION: SHH360 0x82cb9658 // FUNCTION: SHH360 0x82cb8b10 // FUNCTION: SHH360 0x82cb8b18 // FUNCTION: SHH360 0x82cb8b38 // FUNCTION: SHH360 0x82cba638
SCRIPT_SEQUENCE(seq_LIL_HeadDownHold, char_script_Lillian, "LIL_HeadDownHold", sq_idx_LIL_HeadDownHold) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadDownHold) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "lil_hddwnhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadDownHold) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadDownHold, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadDownHold, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadDownHold, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadDownHold) short sq_idx_LIL_HeadDownShake; // FUNCTION: SHH 0x10935f70 // FUNCTION: SHH 0x10935fc0 // FUNCTION: SHH 0x10936090 // FUNCTION: SHH 0x109360f0 // FUNCTION: SHH 0x10936110 // FUNCTION: SHH 0x10936140 // FUNCTION: SHH360 0x82cba688 // FUNCTION: SHH360 0x82cbb590 // FUNCTION: SHH360 0x82cb96c8 // FUNCTION: SHH360 0x82cb8b40 // FUNCTION: SHH360 0x82cb8b48 // FUNCTION: SHH360 0x82cb8b68 // FUNCTION: SHH360 0x82cba6f0
SCRIPT_SEQUENCE(seq_LIL_HeadDownShake, char_script_Lillian, "LIL_HeadDownShake", sq_idx_LIL_HeadDownShake) SCRIPT_SEQUENCE_INIT(seq_LIL_HeadDownShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM03")); m_ScriptBinds.Add(TString("levelM11")); m_animName = "lil_hddwnshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_LIL_HeadDownShake) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadDownShake, char_script_Lillian, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_LIL_HeadDownShake, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_LIL_RockingChair_Idle, 0, 0, false);) SCRIPT_SEQUENCE_TICK(seq_LIL_HeadDownShake, char_script_Lillian) SCRIPT_SEQUENCE_INSTANCE(seq_LIL_HeadDownShake) // FUNCTION: SHH 0x10936170 // FUNCTION: SHH 0x109361c0 // FUNCTION: SHH 0x10936290 // FUNCTION: SHH 0x109362f0 // FUNCTION: SHH 0x10936310 // FUNCTION: SHH 0x10936340 // FUNCTION: SHH360 0x82cba740 // FUNCTION: SHH360 0x82cbb630 // FUNCTION: SHH360 0x82cb9738 // FUNCTION: SHH360 0x82cb8b70 // FUNCTION: SHH360 0x82cb8b78 // FUNCTION: SHH360 0x82cb8b98 // FUNCTION: SHH360 0x82cba7a8



short sq_idx_Lillian_Crucified_Idle;
SCRIPT_SEQUENCE(seq_Lillian_Crucified_Idle, char_script_Lillian, "Lillian_Crucified_Idle", sq_idx_Lillian_Crucified_Idle) // FUNCTION: SHH 0x10936370 // FUNCTION: SHH360 0x82cba7f8

SCRIPT_SEQUENCE_INIT(seq_Lillian_Crucified_Idle) // FUNCTION: SHH 0x109363c0 // FUNCTION: SHH360 0x82cb97a8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "lil_rack_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Lillian_Crucified_Idle) // FUNCTION: SHH 0x109363f0 // FUNCTION: SHH360 0x82cb97d0
	SCRIPT_SEQUENCE_EVENT(seq_Lillian_Crucified_Idle, char_script_Lillian, TDummyCondition condition, ) // FUNCTION: SHH 0x10936490 // FUNCTION: SHH360 0x82cb8ba0
	SCRIPT_SEQUENCE_EVENT(seq_Lillian_Crucified_Idle, char_script_Lillian, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x109364b0 // FUNCTION: SHH360 0x82cb8ba8


	SCRIPT_SEQUENCE_EVENT(seq_Lillian_Crucified_Idle, char_script_Lillian, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109364f0 // FUNCTION: SHH360 0x82cb8bd0
SCRIPT_SEQUENCE_TICK(seq_Lillian_Crucified_Idle, char_script_Lillian) // FUNCTION: SHH 0x10936510 // FUNCTION: SHH360 0x82cb8bd8

SCRIPT_SEQUENCE_INSTANCE(seq_Lillian_Crucified_Idle) // FUNCTION: SHH360 0x82cba860

// FUNCTION: SHH360 0x831ad6d0 static ??__Eseq_LIL_RockingChair_Idle_inst@seq_LIL_RockingChair_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad748 static ??__Eseq_LIL_RockingChair_Rock_inst@seq_LIL_RockingChair_Rock_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad7c0 static ??__Eseq_LIL_Rocking_Trans_Idle_inst@seq_LIL_Rocking_Trans_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad838 static ??__Eseq_LIL_HeadBobble_inst@seq_LIL_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad8b0 static ??__Eseq_LIL_HeadBobbleVar_inst@seq_LIL_HeadBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad928 static ??__Eseq_LIL_HeadNod_inst@seq_LIL_HeadNod_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad9a0 static ??__Eseq_LIL_HeadShake_inst@seq_LIL_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ada18 static ??__Eseq_LIL_HeadShakeVar_inst@seq_LIL_HeadShakeVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ada90 static ??__Eseq_LIL_HeadShakeBobble_inst@seq_LIL_HeadShakeBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831adb08 static ??__Eseq_LIL_HeadTiltBobble_inst@seq_LIL_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831adb80 static ??__Eseq_LIL_HeadTiltHold_inst@seq_LIL_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831adbf8 static ??__Eseq_LIL_HeadTiltR_inst@seq_LIL_HeadTiltR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831adc70 static ??__Eseq_LIL_LookL_inst@seq_LIL_LookL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831adce8 static ??__Eseq_LIL_LookL_Var_inst@seq_LIL_LookL_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x831add60 static ??__Eseq_LIL_LookL_HeadBobble_inst@seq_LIL_LookL_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831addd8 static ??__Eseq_LIL_LookL_HeadShake_inst@seq_LIL_LookL_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ade50 static ??__Eseq_LIL_LookR_inst@seq_LIL_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831adec8 static ??__Eseq_LIL_LookR_Var_inst@seq_LIL_LookR_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x831adf40 static ??__Eseq_LIL_NodDownUpOnce_inst@seq_LIL_NodDownUpOnce_namespace@@YAXXZ
// FUNCTION: SHH360 0x831adfb8 static ??__Eseq_LIL_SlightHeadBobble_inst@seq_LIL_SlightHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae030 static ??__Eseq_LIL_HeadDownHold_inst@seq_LIL_HeadDownHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae0a8 static ??__Eseq_LIL_HeadDownShake_inst@seq_LIL_HeadDownShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae120 static ??__Eseq_Lillian_Crucified_Idle_inst@seq_Lillian_Crucified_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebc08 static ??__Fseq_LIL_RockingChair_Idle_inst@seq_LIL_RockingChair_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebc60 static ??__Fseq_LIL_RockingChair_Rock_inst@seq_LIL_RockingChair_Rock_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebcb8 static ??__Fseq_LIL_Rocking_Trans_Idle_inst@seq_LIL_Rocking_Trans_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebd10 static ??__Fseq_LIL_HeadBobble_inst@seq_LIL_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebd68 static ??__Fseq_LIL_HeadBobbleVar_inst@seq_LIL_HeadBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebdc0 static ??__Fseq_LIL_HeadNod_inst@seq_LIL_HeadNod_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebe18 static ??__Fseq_LIL_HeadShake_inst@seq_LIL_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebe70 static ??__Fseq_LIL_HeadShakeVar_inst@seq_LIL_HeadShakeVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebec8 static ??__Fseq_LIL_HeadShakeBobble_inst@seq_LIL_HeadShakeBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebf20 static ??__Fseq_LIL_HeadTiltBobble_inst@seq_LIL_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebf78 static ??__Fseq_LIL_HeadTiltHold_inst@seq_LIL_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebfd0 static ??__Fseq_LIL_HeadTiltR_inst@seq_LIL_HeadTiltR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec028 static ??__Fseq_LIL_LookL_inst@seq_LIL_LookL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec080 static ??__Fseq_LIL_LookL_Var_inst@seq_LIL_LookL_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec0d8 static ??__Fseq_LIL_LookL_HeadBobble_inst@seq_LIL_LookL_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec130 static ??__Fseq_LIL_LookL_HeadShake_inst@seq_LIL_LookL_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec188 static ??__Fseq_LIL_LookR_inst@seq_LIL_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec1e0 static ??__Fseq_LIL_LookR_Var_inst@seq_LIL_LookR_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec238 static ??__Fseq_LIL_NodDownUpOnce_inst@seq_LIL_NodDownUpOnce_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec290 static ??__Fseq_LIL_SlightHeadBobble_inst@seq_LIL_SlightHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec2e8 static ??__Fseq_LIL_HeadDownHold_inst@seq_LIL_HeadDownHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec340 static ??__Fseq_LIL_HeadDownShake_inst@seq_LIL_HeadDownShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec398 static ??__Fseq_Lillian_Crucified_Idle_inst@seq_Lillian_Crucified_Idle_namespace@@YAXXZ
