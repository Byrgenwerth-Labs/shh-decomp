// SHV_Judge_SeqGrappleIMS.cpp
#include "SHV_JudgeCharacter.h"





short sq_idx_IMS_Alex_Chair_Idle_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Chair_Idle_GR, char_script_Judge, "IMS_Alex_Chair_Idle_GR", sq_idx_IMS_Alex_Chair_Idle_GR) // FUNCTION: SHH 0x109317e0 // FUNCTION: SHH360 0x82cb7d80

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Chair_Idle_GR) // FUNCTION: SHH 0x10931830 // FUNCTION: SHH360 0x82cb72c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS1_Drill_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Chair_Idle_GR) // FUNCTION: SHH 0x10931860 // FUNCTION: SHH360 0x82cb72e8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10931920 // FUNCTION: SHH360 0x82cb6f50
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.Inventory_EquipID(c.Weapon_GetID("powerdrill"), true, 0, false); c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);) // FUNCTION: SHH 0x10931940 // FUNCTION: SHH360 0x82cb6f58







	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Exit), int a = 1;) // FUNCTION: SHH 0x109319b0 // FUNCTION: SHH360 0x82cb6fe0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GR, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109319d0 // FUNCTION: SHH360 0x82cb6fe8
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Chair_Idle_GR, char_script_Judge) // FUNCTION: SHH 0x109319f0 // FUNCTION: SHH360 0x82cb6ff0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Chair_Idle_GR) // FUNCTION: SHH360 0x82cb78e0



short sq_idx_IMS_Alex_Chair_Struggle_Straps_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Chair_Struggle_Straps_GR, char_script_Judge, "IMS_Alex_Chair_Struggle_Straps_GR", sq_idx_IMS_Alex_Chair_Struggle_Straps_GR) // FUNCTION: SHH 0x10931a20 // FUNCTION: SHH360 0x82cb7930

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Chair_Struggle_Straps_GR) // FUNCTION: SHH 0x10931a70 // FUNCTION: SHH360 0x82cb73c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS1_Struggle_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Chair_Struggle_Straps_GR) // FUNCTION: SHH 0x10931aa0 // FUNCTION: SHH360 0x82cb73e8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10931b00 // FUNCTION: SHH360 0x82cb6ff8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);) // FUNCTION: SHH 0x10931b20 // FUNCTION: SHH360 0x82cb7000


SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Chair_Struggle_Straps_GR, char_script_Judge) // FUNCTION: SHH 0x10931b70 // FUNCTION: SHH360 0x82cb7060

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Chair_Struggle_Straps_GR) // FUNCTION: SHH360 0x82cb7998



short sq_idx_IMS_Alex_Chair_Straps_Reverse_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Chair_Straps_Reverse_GR, char_script_Judge, "IMS_Alex_Chair_Straps_Reverse_GR", sq_idx_IMS_Alex_Chair_Straps_Reverse_GR) // FUNCTION: SHH 0x10931ba0 // FUNCTION: SHH360 0x82cb79e8

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Chair_Straps_Reverse_GR) // FUNCTION: SHH 0x10931bf0 // FUNCTION: SHH360 0x82cb7458
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS1_Struggle_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Chair_Straps_Reverse_GR) // FUNCTION: SHH 0x10931c20 // FUNCTION: SHH360 0x82cb7480
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10931cc0 // FUNCTION: SHH360 0x82cb7068
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);

		c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10931ce0 // FUNCTION: SHH360 0x82cb7070
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GR, char_script_Judge, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10931d30 // FUNCTION: SHH360 0x82cb70d0
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Chair_Straps_Reverse_GR, char_script_Judge) // FUNCTION: SHH 0x10931d50 // FUNCTION: SHH360 0x82cb70d8

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Chair_Straps_Reverse_GR) // FUNCTION: SHH360 0x82cb7a50



short sq_idx_IMS_Alex_Losing_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Losing_GR, char_script_Judge, "IMS_Alex_Losing_GR", sq_idx_IMS_Alex_Losing_GR) // FUNCTION: SHH 0x10931d80 // FUNCTION: SHH360 0x82cb7aa0

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Losing_GR) // FUNCTION: SHH 0x10931dd0 // FUNCTION: SHH360 0x82cb7540
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS2_Loose_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Losing_GR) // FUNCTION: SHH 0x10931e00 // FUNCTION: SHH360 0x82cb7568
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10931ea0 // FUNCTION: SHH360 0x82cb70e0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);

		c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10931ec0 // FUNCTION: SHH360 0x82cb70e8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GR, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10931f10 // FUNCTION: SHH360 0x82cb7148
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Losing_GR, char_script_Judge) // FUNCTION: SHH 0x10931f30 // FUNCTION: SHH360 0x82cb7150

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Losing_GR) // FUNCTION: SHH360 0x82cb7b08



short sq_idx_IMS_Alex_Losing_Reverse_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Losing_Reverse_GR, char_script_Judge, "IMS_Alex_Losing_Reverse_GR", sq_idx_IMS_Alex_Losing_Reverse_GR) // FUNCTION: SHH 0x10931f60 // FUNCTION: SHH360 0x82cb7b58

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Losing_Reverse_GR) // FUNCTION: SHH 0x10931fb0 // FUNCTION: SHH360 0x82cb7628
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS2_Loose_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Losing_Reverse_GR) // FUNCTION: SHH 0x10931fe0 // FUNCTION: SHH360 0x82cb7650
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10932080 // FUNCTION: SHH360 0x82cb7158
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);

		c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x109320a0 // FUNCTION: SHH360 0x82cb7160
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GR, char_script_Judge, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x109320f0 // FUNCTION: SHH360 0x82cb71c0
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Losing_Reverse_GR, char_script_Judge) // FUNCTION: SHH 0x10932110 // FUNCTION: SHH360 0x82cb71c8

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Losing_Reverse_GR) // FUNCTION: SHH360 0x82cb7bc0



short sq_idx_IMS_Alex_Winning_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Winning_GR, char_script_Judge, "IMS_Alex_Winning_GR", sq_idx_IMS_Alex_Winning_GR) // FUNCTION: SHH 0x10932140 // FUNCTION: SHH360 0x82cb7c10

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Winning_GR) // FUNCTION: SHH 0x10932190 // FUNCTION: SHH360 0x82cb7710
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS2_Win_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Winning_GR) // FUNCTION: SHH 0x109321c0 // FUNCTION: SHH360 0x82cb7738
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10932260 // FUNCTION: SHH360 0x82cb71d0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);

		c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10932280 // FUNCTION: SHH360 0x82cb71d8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GR, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109322d0 // FUNCTION: SHH360 0x82cb7238
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Winning_GR, char_script_Judge) // FUNCTION: SHH 0x109322f0 // FUNCTION: SHH360 0x82cb7240

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Winning_GR) // FUNCTION: SHH360 0x82cb7c78



short sq_idx_IMS_Alex_Winning_Reverse_GR;
SCRIPT_SEQUENCE(seq_IMS_Alex_Winning_Reverse_GR, char_script_Judge, "IMS_Alex_Winning_Reverse_GR", sq_idx_IMS_Alex_Winning_Reverse_GR) // FUNCTION: SHH 0x10932320 // FUNCTION: SHH360 0x82cb7cc8

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Winning_Reverse_GR) // FUNCTION: SHH 0x10932370 // FUNCTION: SHH360 0x82cb77f8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);


	m_animName = "IMS_TortureChairS2_Win_Judge";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Winning_Reverse_GR) // FUNCTION: SHH 0x109323a0 // FUNCTION: SHH360 0x82cb7820
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GR, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10932440 // FUNCTION: SHH360 0x82cb7248
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_PlayAnimation("drill_rotate", c.IV.Current_PickupID, 0.0f, 0, true, 1.0f);

		c.Phys_TurnOffAllCollisions();) // FUNCTION: SHH 0x10932460 // FUNCTION: SHH360 0x82cb7250
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GR, char_script_Judge, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x109324b0 // FUNCTION: SHH360 0x82cb72b0
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Winning_Reverse_GR, char_script_Judge) // FUNCTION: SHH 0x109324d0 // FUNCTION: SHH360 0x82cb72b8

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Winning_Reverse_GR) // FUNCTION: SHH360 0x82cb7d30

// FUNCTION: SHH360 0x831ad340 static ??__Eseq_IMS_Alex_Chair_Idle_GR_inst@seq_IMS_Alex_Chair_Idle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad3b8 static ??__Eseq_IMS_Alex_Chair_Struggle_Straps_GR_inst@seq_IMS_Alex_Chair_Struggle_Straps_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad430 static ??__Eseq_IMS_Alex_Chair_Straps_Reverse_GR_inst@seq_IMS_Alex_Chair_Straps_Reverse_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad4a8 static ??__Eseq_IMS_Alex_Losing_GR_inst@seq_IMS_Alex_Losing_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad520 static ??__Eseq_IMS_Alex_Losing_Reverse_GR_inst@seq_IMS_Alex_Losing_Reverse_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad598 static ??__Eseq_IMS_Alex_Winning_GR_inst@seq_IMS_Alex_Winning_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad610 static ??__Eseq_IMS_Alex_Winning_Reverse_GR_inst@seq_IMS_Alex_Winning_Reverse_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb990 static ??__Fseq_IMS_Alex_Chair_Idle_GR_inst@seq_IMS_Alex_Chair_Idle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb9e8 static ??__Fseq_IMS_Alex_Chair_Struggle_Straps_GR_inst@seq_IMS_Alex_Chair_Struggle_Straps_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eba40 static ??__Fseq_IMS_Alex_Chair_Straps_Reverse_GR_inst@seq_IMS_Alex_Chair_Straps_Reverse_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eba98 static ??__Fseq_IMS_Alex_Losing_GR_inst@seq_IMS_Alex_Losing_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebaf0 static ??__Fseq_IMS_Alex_Losing_Reverse_GR_inst@seq_IMS_Alex_Losing_Reverse_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebb48 static ??__Fseq_IMS_Alex_Winning_GR_inst@seq_IMS_Alex_Winning_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ebba0 static ??__Fseq_IMS_Alex_Winning_Reverse_GR_inst@seq_IMS_Alex_Winning_Reverse_GR_namespace@@YAXXZ
