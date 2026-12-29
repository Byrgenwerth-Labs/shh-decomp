// SHV_Feral_SeqIMS.cpp
#include "SHV_FeralCharacter.h"

















short sq_idx_Feral_IMS_Vault_ThreeFeet;
SCRIPT_SEQUENCE(seq_Feral_IMS_Vault_ThreeFeet, char_script_Feral, "Feral_IMS_Vault_ThreeFeet", sq_idx_Feral_IMS_Vault_ThreeFeet) // FUNCTION: SHH 0x10972160 // FUNCTION: SHH360 0x82ce6fe8

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_Vault_ThreeFeet) // FUNCTION: SHH 0x109721b0 // STUB: SHH360 0x82ce5c60
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Vault_3ft";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_Vault_ThreeFeet) // FUNCTION: SHH 0x109721e0 // STUB: SHH360 0x82ce5c88
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Vault_ThreeFeet, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972280 // FUNCTION: SHH360 0x82ce5818
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Vault_ThreeFeet, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109722a0 // STUB: SHH360 0x82ce5820


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Vault_ThreeFeet, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109722d0 // STUB: SHH360 0x82ce5828







SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_Vault_ThreeFeet, char_script_Feral) // FUNCTION: SHH 0x109722f0 // FUNCTION: SHH360 0x82ce5878

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_Vault_ThreeFeet)



short sq_idx_Feral_IMS_Truck_Jump;
SCRIPT_SEQUENCE(seq_Feral_IMS_Truck_Jump, char_script_Feral, "Feral_IMS_Truck_Jump", sq_idx_Feral_IMS_Truck_Jump) // FUNCTION: SHH 0x10972320 // FUNCTION: SHH360 0x82ce68b8

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_Truck_Jump) // FUNCTION: SHH 0x10972370 // STUB: SHH360 0x82ce5d78
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "frl_ims_vault_truck_3ft";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_Truck_Jump) // FUNCTION: SHH 0x109723a0 // STUB: SHH360 0x82ce5da0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Truck_Jump, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972440 // FUNCTION: SHH360 0x82ce5880
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Truck_Jump, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10972460 // STUB: SHH360 0x82ce5888


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Truck_Jump, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10972490 // STUB: SHH360 0x82ce5890







SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_Truck_Jump, char_script_Feral) // FUNCTION: SHH 0x109724b0 // FUNCTION: SHH360 0x82ce58e0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_Truck_Jump)


short sq_idx_Feral_IMS_Duck_ThreeFeet;
SCRIPT_SEQUENCE(seq_Feral_IMS_Duck_ThreeFeet, char_script_Feral, "Feral_IMS_Duck_ThreeFeet", sq_idx_Feral_IMS_Duck_ThreeFeet) // FUNCTION: SHH 0x109724e0 // FUNCTION: SHH360 0x82ce6970

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_Duck_ThreeFeet) // FUNCTION: SHH 0x10972530 // STUB: SHH360 0x82ce5e90
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Obstacle_3ft_Duck";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_Duck_ThreeFeet) // FUNCTION: SHH 0x10972560 // STUB: SHH360 0x82ce5eb8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Duck_ThreeFeet, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972600 // FUNCTION: SHH360 0x82ce58e8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Duck_ThreeFeet, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10972620 // STUB: SHH360 0x82ce58f0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Duck_ThreeFeet, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10972650 // STUB: SHH360 0x82ce58f8








SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_Duck_ThreeFeet, char_script_Feral) // FUNCTION: SHH 0x10972670 // FUNCTION: SHH360 0x82ce5948

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_Duck_ThreeFeet)


short sq_idx_Feral_IMS_JumpSixFeet;
SCRIPT_SEQUENCE(seq_Feral_IMS_JumpSixFeet, char_script_Feral, "Feral_IMS_JumpSixFeet", sq_idx_Feral_IMS_JumpSixFeet) // FUNCTION: SHH 0x109726a0 // FUNCTION: SHH360 0x82ce6a28

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_JumpSixFeet) // FUNCTION: SHH 0x109726f0 // STUB: SHH360 0x82ce5fa8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_HorizGap_6ft_JumpOver";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_JumpSixFeet) // FUNCTION: SHH 0x10972720 // STUB: SHH360 0x82ce5fd0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_JumpSixFeet, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109727c0 // FUNCTION: SHH360 0x82ce5950
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_JumpSixFeet, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109727e0 // STUB: SHH360 0x82ce5958


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_JumpSixFeet, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10972810 // STUB: SHH360 0x82ce5960







SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_JumpSixFeet, char_script_Feral) // FUNCTION: SHH 0x10972830 // FUNCTION: SHH360 0x82ce59b0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_JumpSixFeet)




short sq_idx_Feral_IMS_4ftJumpUp;
SCRIPT_SEQUENCE(seq_Feral_IMS_4ftJumpUp, char_script_Feral, "Feral_IMS_4ftJumpUp", sq_idx_Feral_IMS_4ftJumpUp) // FUNCTION: SHH 0x10972860 // FUNCTION: SHH360 0x82ce6ae0

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_4ftJumpUp) // FUNCTION: SHH 0x109728b0 // STUB: SHH360 0x82ce60c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Ledge_4ft_JumpUp";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_4ftJumpUp) // FUNCTION: SHH 0x109728e0 // STUB: SHH360 0x82ce60e8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_4ftJumpUp, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972980 // FUNCTION: SHH360 0x82ce59b8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_4ftJumpUp, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109729a0 // STUB: SHH360 0x82ce59c0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_4ftJumpUp, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109729d0 // FUNCTION: SHH360 0x82ce59c8





SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_4ftJumpUp, char_script_Feral) // FUNCTION: SHH 0x109729f0 // FUNCTION: SHH360 0x82ce59e8

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_4ftJumpUp)



short sq_idx_Feral_IMS_4ftJumpDown;
SCRIPT_SEQUENCE(seq_Feral_IMS_4ftJumpDown, char_script_Feral, "Feral_IMS_4ftJumpDown", sq_idx_Feral_IMS_4ftJumpDown) // FUNCTION: SHH 0x10972a20 // FUNCTION: SHH360 0x82ce6b98

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_4ftJumpDown) // FUNCTION: SHH 0x10972a70 // STUB: SHH360 0x82ce61d8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Ledge_4ft_JumpDown";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_4ftJumpDown) // FUNCTION: SHH 0x10972aa0 // STUB: SHH360 0x82ce6200
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_4ftJumpDown, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972b40 // FUNCTION: SHH360 0x82ce59f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_4ftJumpDown, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10972b60 // STUB: SHH360 0x82ce59f8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_4ftJumpDown, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10972b90 // STUB: SHH360 0x82ce5a00








SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_4ftJumpDown, char_script_Feral) // FUNCTION: SHH 0x10972bb0 // FUNCTION: SHH360 0x82ce5a50

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_4ftJumpDown)


short sq_idx_Feral_IMS_8ftJumpUp;
SCRIPT_SEQUENCE(seq_Feral_IMS_8ftJumpUp, char_script_Feral, "Feral_IMS_8ftJumpUp", sq_idx_Feral_IMS_8ftJumpUp) // FUNCTION: SHH 0x10972be0 // FUNCTION: SHH360 0x82ce6c50

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_8ftJumpUp) // FUNCTION: SHH 0x10972c30 // STUB: SHH360 0x82ce62f0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Ledge_8ft_JumpUp";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_8ftJumpUp) // FUNCTION: SHH 0x10972c60 // STUB: SHH360 0x82ce6318
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ftJumpUp, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972d00 // FUNCTION: SHH360 0x82ce5a58
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ftJumpUp, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10972d20 // STUB: SHH360 0x82ce5a60


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ftJumpUp, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10972d50 // STUB: SHH360 0x82ce5a68








SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_8ftJumpUp, char_script_Feral) // FUNCTION: SHH 0x10972d70 // FUNCTION: SHH360 0x82ce5ab8

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_8ftJumpUp)



short sq_idx_Feral_IMS_8ftJumpDown;
SCRIPT_SEQUENCE(seq_Feral_IMS_8ftJumpDown, char_script_Feral, "Feral_IMS_8ftJumpDown", sq_idx_Feral_IMS_8ftJumpDown) // FUNCTION: SHH 0x10972da0 // FUNCTION: SHH360 0x82ce6d08

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_8ftJumpDown) // FUNCTION: SHH 0x10972df0 // STUB: SHH360 0x82ce6408
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Ledge_8ft_JumpDown";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_8ftJumpDown) // FUNCTION: SHH 0x10972e20 // STUB: SHH360 0x82ce6430
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ftJumpDown, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10972ec0 // FUNCTION: SHH360 0x82ce5ac0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ftJumpDown, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10972ee0 // STUB: SHH360 0x82ce5ac8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ftJumpDown, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10972f10 // STUB: SHH360 0x82ce5ad0








SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_8ftJumpDown, char_script_Feral) // FUNCTION: SHH 0x10972f30 // FUNCTION: SHH360 0x82ce5b20

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_8ftJumpDown)



short sq_idx_Feral_IMS_12ftJumpDown;
SCRIPT_SEQUENCE(seq_Feral_IMS_12ftJumpDown, char_script_Feral, "Feral_IMS_12ftJumpDown", sq_idx_Feral_IMS_12ftJumpDown) // FUNCTION: SHH 0x10972f60 // FUNCTION: SHH360 0x82ce6dc0

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_12ftJumpDown) // FUNCTION: SHH 0x10972fb0 // STUB: SHH360 0x82ce6520
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_Ledge_12ft_JumpDown";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_12ftJumpDown) // FUNCTION: SHH 0x10972fe0 // STUB: SHH360 0x82ce6548
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_12ftJumpDown, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10973080 // FUNCTION: SHH360 0x82ce5b28
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_12ftJumpDown, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109730a0 // STUB: SHH360 0x82ce5b30


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_12ftJumpDown, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109730d0 // STUB: SHH360 0x82ce5b38








SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_12ftJumpDown, char_script_Feral) // FUNCTION: SHH 0x109730f0 // FUNCTION: SHH360 0x82ce5b88

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_12ftJumpDown)



short sq_idx_Feral_IMS_Squeeze_Thru;
SCRIPT_SEQUENCE(seq_Feral_IMS_Squeeze_Thru, char_script_Feral, "Feral_IMS_Squeeze_Thru", sq_idx_Feral_IMS_Squeeze_Thru) // FUNCTION: SHH 0x10973120 // FUNCTION: SHH360 0x82ce6e78

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_Squeeze_Thru) // FUNCTION: SHH 0x10973170 // STUB: SHH360 0x82ce6638
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "FRL_IMS_VertGap_16in_Squeeze";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_Squeeze_Thru) // FUNCTION: SHH 0x109731a0 // STUB: SHH360 0x82ce6660
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Squeeze_Thru, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10973260 // FUNCTION: SHH360 0x82ce5b90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Squeeze_Thru, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10973280 // STUB: SHH360 0x82ce5b98


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Squeeze_Thru, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109732a0 // STUB: SHH360 0x82ce5ba0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_Squeeze_Thru, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109732d0 // STUB: SHH360 0x82ce5bd8




SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_Squeeze_Thru, char_script_Feral) // FUNCTION: SHH 0x109732f0 // FUNCTION: SHH360 0x82ce5bf0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_Squeeze_Thru)




short sq_idx_Feral_IMS_8ft_JumpOver;
SCRIPT_SEQUENCE(seq_Feral_IMS_8ft_JumpOver, char_script_Feral, "Feral_IMS_8ft_JumpOver", sq_idx_Feral_IMS_8ft_JumpOver) // FUNCTION: SHH 0x10973320 // FUNCTION: SHH360 0x82ce6f30

SCRIPT_SEQUENCE_INIT(seq_Feral_IMS_8ft_JumpOver) // FUNCTION: SHH 0x10973370 // STUB: SHH360 0x82ce6750
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "frl_ims_8ft_jumpover";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IMS_8ft_JumpOver) // FUNCTION: SHH 0x109733a0 // STUB: SHH360 0x82ce6778
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ft_JumpOver, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10973440 // FUNCTION: SHH360 0x82ce5bf8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ft_JumpOver, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10973460 // STUB: SHH360 0x82ce5c00


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IMS_8ft_JumpOver, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10973490 // STUB: SHH360 0x82ce5c08








SCRIPT_SEQUENCE_TICK(seq_Feral_IMS_8ft_JumpOver, char_script_Feral) // FUNCTION: SHH 0x109734b0 // FUNCTION: SHH360 0x82ce5c58

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IMS_8ft_JumpOver)
