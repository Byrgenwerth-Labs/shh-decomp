// SHV_AxeHead_SeqIMS.cpp
#include "SHV_AxeHeadCharacter.h"















short sq_idx_AxeHead_IMS_Vault_ThreeFeet;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead, "AxeHead_IMS_Vault_ThreeFeet", sq_idx_AxeHead_IMS_Vault_ThreeFeet) // FUNCTION: SHH 0x1099ab10 // FUNCTION: SHH360 0x82d04f28

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_Vault_ThreeFeet) // FUNCTION: SHH 0x1099ab60 // FUNCTION: SHH360 0x82d04310
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_IMS_3ft_VaultOver";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_Vault_ThreeFeet) // FUNCTION: SHH 0x1099ab90 // FUNCTION: SHH360 0x82d04330
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099ac70 // FUNCTION: SHH360 0x82d04150
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099ac90 // FUNCTION: SHH360 0x82d04158


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099acb0 // FUNCTION: SHH360 0x82d04168


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099acd0 // FUNCTION: SHH360 0x82d04170


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099ad00 // FUNCTION: SHH360 0x82d04180
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_Vault_ThreeFeet, char_script_AxeHead) // FUNCTION: SHH 0x1099ad20 // FUNCTION: SHH360 0x82d04188

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_Vault_ThreeFeet) // FUNCTION: SHH360 0x82d04a88

short sq_idx_AxeHead_IMS_JumpSixFeet;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead, "AxeHead_IMS_JumpSixFeet", sq_idx_AxeHead_IMS_JumpSixFeet) // FUNCTION: SHH 0x1099ad50 // FUNCTION: SHH360 0x82d04ad8

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_JumpSixFeet) // FUNCTION: SHH 0x1099ada0 // FUNCTION: SHH360 0x82d04420
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_IMS_Gap_6ft_Leap";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_JumpSixFeet) // FUNCTION: SHH 0x1099add0 // FUNCTION: SHH360 0x82d04440
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099aeb0 // FUNCTION: SHH360 0x82d04190
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099aed0 // FUNCTION: SHH360 0x82d04198


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099aef0 // FUNCTION: SHH360 0x82d041a8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099af10 // FUNCTION: SHH360 0x82d041b0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099af40 // FUNCTION: SHH360 0x82d041c0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_JumpSixFeet, char_script_AxeHead) // FUNCTION: SHH 0x1099af60 // FUNCTION: SHH360 0x82d041c8

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_JumpSixFeet) // FUNCTION: SHH360 0x82d04b40

short sq_idx_AxeHead_IMS_4ftClimbUp;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead, "AxeHead_IMS_4ftClimbUp", sq_idx_AxeHead_IMS_4ftClimbUp) // FUNCTION: SHH 0x1099af90 // FUNCTION: SHH360 0x82d04b90

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_4ftClimbUp) // FUNCTION: SHH 0x1099afe0 // FUNCTION: SHH360 0x82d04530
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_IMS_Ledge_4ft_ClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_4ftClimbUp) // FUNCTION: SHH 0x1099b010 // FUNCTION: SHH360 0x82d04550
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099b0f0 // FUNCTION: SHH360 0x82d041d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099b110 // FUNCTION: SHH360 0x82d041d8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099b130 // FUNCTION: SHH360 0x82d041e8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099b150 // FUNCTION: SHH360 0x82d041f0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099b180 // FUNCTION: SHH360 0x82d04200
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_4ftClimbUp, char_script_AxeHead) // FUNCTION: SHH 0x1099b1a0 // FUNCTION: SHH360 0x82d04208

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_4ftClimbUp) // FUNCTION: SHH360 0x82d04bf8

short sq_idx_AxeHead_IMS_4ftJumpDown;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead, "AxeHead_IMS_4ftJumpDown", sq_idx_AxeHead_IMS_4ftJumpDown) // FUNCTION: SHH 0x1099b1d0 // FUNCTION: SHH360 0x82d04c48

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_4ftJumpDown) // FUNCTION: SHH 0x1099b220 // FUNCTION: SHH360 0x82d04640
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_IMS_Ledge_4ft_DropDown";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_4ftJumpDown) // FUNCTION: SHH 0x1099b250 // FUNCTION: SHH360 0x82d04660
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099b330 // FUNCTION: SHH360 0x82d04210
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099b350 // FUNCTION: SHH360 0x82d04218


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099b370 // FUNCTION: SHH360 0x82d04228


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099b390 // FUNCTION: SHH360 0x82d04230


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099b3c0 // FUNCTION: SHH360 0x82d04240
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_4ftJumpDown, char_script_AxeHead) // FUNCTION: SHH 0x1099b3e0 // FUNCTION: SHH360 0x82d04248

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_4ftJumpDown) // FUNCTION: SHH360 0x82d04cb0

short sq_idx_AxeHead_IMS_8ftClimbUp;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead, "AxeHead_IMS_8ftClimbUp", sq_idx_AxeHead_IMS_8ftClimbUp) // FUNCTION: SHH 0x1099b410 // FUNCTION: SHH360 0x82d04d00

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_8ftClimbUp) // FUNCTION: SHH 0x1099b460 // FUNCTION: SHH360 0x82d04750
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "AHD_IMS_Ledge_8ft_ClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_8ftClimbUp) // FUNCTION: SHH 0x1099b490 // FUNCTION: SHH360 0x82d04778
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099b570 // FUNCTION: SHH360 0x82d04250
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099b590 // FUNCTION: SHH360 0x82d04258


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099b5b0 // FUNCTION: SHH360 0x82d04268


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099b5d0 // FUNCTION: SHH360 0x82d04270


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099b600 // FUNCTION: SHH360 0x82d04280
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_8ftClimbUp, char_script_AxeHead) // FUNCTION: SHH 0x1099b620 // FUNCTION: SHH360 0x82d04288

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_8ftClimbUp) // FUNCTION: SHH360 0x82d04d68

short sq_idx_AxeHead_IMS_8ftJumpDown;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead, "AxeHead_IMS_8ftJumpDown", sq_idx_AxeHead_IMS_8ftJumpDown) // FUNCTION: SHH 0x1099b650 // FUNCTION: SHH360 0x82d04db8

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_8ftJumpDown) // FUNCTION: SHH 0x1099b6a0 // FUNCTION: SHH360 0x82d04868
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_IMS_Ledge_8ft_DropDown";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_8ftJumpDown) // FUNCTION: SHH 0x1099b6d0 // FUNCTION: SHH360 0x82d04888
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099b7b0 // FUNCTION: SHH360 0x82d04290
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099b7d0 // FUNCTION: SHH360 0x82d04298


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099b7f0 // FUNCTION: SHH360 0x82d042a8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099b810 // FUNCTION: SHH360 0x82d042b0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099b840 // FUNCTION: SHH360 0x82d042c0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_8ftJumpDown, char_script_AxeHead) // FUNCTION: SHH 0x1099b860 // FUNCTION: SHH360 0x82d042c8

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_8ftJumpDown) // FUNCTION: SHH360 0x82d04e20

short sq_idx_AxeHead_IMS_12ftJumpDown;
SCRIPT_SEQUENCE(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead, "AxeHead_IMS_12ftJumpDown", sq_idx_AxeHead_IMS_12ftJumpDown) // FUNCTION: SHH 0x1099b890 // FUNCTION: SHH360 0x82d04e70

SCRIPT_SEQUENCE_INIT(seq_AxeHead_IMS_12ftJumpDown) // FUNCTION: SHH 0x1099b8e0 // FUNCTION: SHH360 0x82d04978
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_IMS_Ledge_12ft_DropDown";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_IMS_12ftJumpDown) // FUNCTION: SHH 0x1099b910 // FUNCTION: SHH360 0x82d04998
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099b9f0 // FUNCTION: SHH360 0x82d042d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1099ba10 // FUNCTION: SHH360 0x82d042d8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1099ba30 // FUNCTION: SHH360 0x82d042e8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099ba50 // FUNCTION: SHH360 0x82d042f0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099ba80 // FUNCTION: SHH360 0x82d04300
SCRIPT_SEQUENCE_TICK(seq_AxeHead_IMS_12ftJumpDown, char_script_AxeHead) // FUNCTION: SHH 0x1099baa0 // FUNCTION: SHH360 0x82d04308

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_IMS_12ftJumpDown) // FUNCTION: SHH360 0x82d04ed8

// FUNCTION: SHH360 0x831b6b20 static ??__Eseq_AxeHead_IMS_Vault_ThreeFeet_inst@seq_AxeHead_IMS_Vault_ThreeFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6b98 static ??__Eseq_AxeHead_IMS_JumpSixFeet_inst@seq_AxeHead_IMS_JumpSixFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6c10 static ??__Eseq_AxeHead_IMS_4ftClimbUp_inst@seq_AxeHead_IMS_4ftClimbUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6c88 static ??__Eseq_AxeHead_IMS_4ftJumpDown_inst@seq_AxeHead_IMS_4ftJumpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6d00 static ??__Eseq_AxeHead_IMS_8ftClimbUp_inst@seq_AxeHead_IMS_8ftClimbUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6d78 static ??__Eseq_AxeHead_IMS_8ftJumpDown_inst@seq_AxeHead_IMS_8ftJumpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6df0 static ??__Eseq_AxeHead_IMS_12ftJumpDown_inst@seq_AxeHead_IMS_12ftJumpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2838 static ??__Fseq_AxeHead_IMS_Vault_ThreeFeet_inst@seq_AxeHead_IMS_Vault_ThreeFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2890 static ??__Fseq_AxeHead_IMS_JumpSixFeet_inst@seq_AxeHead_IMS_JumpSixFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f28e8 static ??__Fseq_AxeHead_IMS_4ftClimbUp_inst@seq_AxeHead_IMS_4ftClimbUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2940 static ??__Fseq_AxeHead_IMS_4ftJumpDown_inst@seq_AxeHead_IMS_4ftJumpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2998 static ??__Fseq_AxeHead_IMS_8ftClimbUp_inst@seq_AxeHead_IMS_8ftClimbUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f29f0 static ??__Fseq_AxeHead_IMS_8ftJumpDown_inst@seq_AxeHead_IMS_8ftJumpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2a48 static ??__Fseq_AxeHead_IMS_12ftJumpDown_inst@seq_AxeHead_IMS_12ftJumpDown_namespace@@YAXXZ
