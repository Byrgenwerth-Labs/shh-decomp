// SHV_Human_SeqPickupInteraction.cpp
#include "SHV_HumanCharacter.h"



















short sq_idx_One_Handed_Pickup_Ground;
SCRIPT_SEQUENCE(seq_One_Handed_Pickup_Ground, char_script_Human, "One_Handed_Pickup_Ground", sq_idx_One_Handed_Pickup_Ground) // FUNCTION: SHH 0x10b45db0 // FUNCTION: SHH360 0x82e29c70

SCRIPT_SEQUENCE_INIT(seq_One_Handed_Pickup_Ground) // FUNCTION: SHH 0x10b45e00 // FUNCTION: SHH360 0x82e28f18
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_One_Handed_Pickup_Ground) // FUNCTION: SHH 0x10b45e30 // FUNCTION: SHH360 0x82e28f38
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Ground, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b45ef0 // FUNCTION: SHH360 0x82e28d78
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Ground, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Interact_EquipPickupFromWorld();) // FUNCTION: SHH 0x10b45f10 // FUNCTION: SHH360 0x82e28d80


	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Ground, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b45f30 // FUNCTION: SHH360 0x82e28d88










	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Ground, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b45f60 // FUNCTION: SHH360 0x82e28d98
SCRIPT_SEQUENCE_TICK(seq_One_Handed_Pickup_Ground, char_script_Human) // FUNCTION: SHH 0x10b45f80 // FUNCTION: SHH360 0x82e28da0

SCRIPT_SEQUENCE_INSTANCE(seq_One_Handed_Pickup_Ground) // FUNCTION: SHH360 0x82e29718



short sq_idx_One_Handed_Pickup_High;
SCRIPT_SEQUENCE(seq_One_Handed_Pickup_High, char_script_Human, "One_Handed_Pickup_High", sq_idx_One_Handed_Pickup_High) // FUNCTION: SHH 0x10b45fb0 // FUNCTION: SHH360 0x82e29768

SCRIPT_SEQUENCE_INIT(seq_One_Handed_Pickup_High) // FUNCTION: SHH 0x10b46000 // FUNCTION: SHH360 0x82e29018
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_One_Handed_Pickup_High) // FUNCTION: SHH 0x10b46030 // FUNCTION: SHH360 0x82e29038
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_High, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b460f0 // FUNCTION: SHH360 0x82e28da8
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_High, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Interact_EquipPickupFromWorld();) // FUNCTION: SHH 0x10b46110 // FUNCTION: SHH360 0x82e28db0


	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_High, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46130 // FUNCTION: SHH360 0x82e28db8










	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_High, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46160 // FUNCTION: SHH360 0x82e28dc8
SCRIPT_SEQUENCE_TICK(seq_One_Handed_Pickup_High, char_script_Human) // FUNCTION: SHH 0x10b46180 // FUNCTION: SHH360 0x82e28dd0

SCRIPT_SEQUENCE_INSTANCE(seq_One_Handed_Pickup_High) // FUNCTION: SHH360 0x82e297d0



short sq_idx_One_Handed_Pickup_Table;
SCRIPT_SEQUENCE(seq_One_Handed_Pickup_Table, char_script_Human, "One_Handed_Pickup_Table", sq_idx_One_Handed_Pickup_Table) // FUNCTION: SHH 0x10b461b0 // FUNCTION: SHH360 0x82e29820

SCRIPT_SEQUENCE_INIT(seq_One_Handed_Pickup_Table) // FUNCTION: SHH 0x10b46200 // FUNCTION: SHH360 0x82e29118
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_One_Handed_Pickup_Table) // FUNCTION: SHH 0x10b46230 // FUNCTION: SHH360 0x82e29138
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Table, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b462f0 // FUNCTION: SHH360 0x82e28dd8
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Table, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Interact_EquipPickupFromWorld();) // FUNCTION: SHH 0x10b46310 // FUNCTION: SHH360 0x82e28de0


	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Table, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46330 // FUNCTION: SHH360 0x82e28de8










	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Pickup_Table, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46360 // FUNCTION: SHH360 0x82e28df8
SCRIPT_SEQUENCE_TICK(seq_One_Handed_Pickup_Table, char_script_Human) // FUNCTION: SHH 0x10b46380 // FUNCTION: SHH360 0x82e28e00

SCRIPT_SEQUENCE_INSTANCE(seq_One_Handed_Pickup_Table) // FUNCTION: SHH360 0x82e29888



short sq_idx_One_Handed_Drop;
SCRIPT_SEQUENCE(seq_One_Handed_Drop, char_script_Human, "One_Handed_Drop", sq_idx_One_Handed_Drop) // FUNCTION: SHH 0x10b463b0 // FUNCTION: SHH360 0x82e298d8

SCRIPT_SEQUENCE_INIT(seq_One_Handed_Drop) // FUNCTION: SHH 0x10b46400 // FUNCTION: SHH360 0x82e29218
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_One_Handed_Drop) // FUNCTION: SHH 0x10b46430 // FUNCTION: SHH360 0x82e29238
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Drop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b464f0 // FUNCTION: SHH360 0x82e28e08
	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Drop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.IV.PackTweenOut = true; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b46510 // FUNCTION: SHH360 0x82e28e10


	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Drop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46540 // FUNCTION: SHH360 0x82e28e28












	SCRIPT_SEQUENCE_EVENT(seq_One_Handed_Drop, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46570 // FUNCTION: SHH360 0x82e28e38
SCRIPT_SEQUENCE_TICK(seq_One_Handed_Drop, char_script_Human) // FUNCTION: SHH 0x10b46590 // FUNCTION: SHH360 0x82e28e40

SCRIPT_SEQUENCE_INSTANCE(seq_One_Handed_Drop) // FUNCTION: SHH360 0x82e29940









short sq_idx_Two_Handed_Pickup_Ground;
SCRIPT_SEQUENCE(seq_Two_Handed_Pickup_Ground, char_script_Human, "Two_Handed_Pickup_Ground", sq_idx_Two_Handed_Pickup_Ground) // FUNCTION: SHH 0x10b465c0 // FUNCTION: SHH360 0x82e29990

SCRIPT_SEQUENCE_INIT(seq_Two_Handed_Pickup_Ground) // FUNCTION: SHH 0x10b46610 // FUNCTION: SHH360 0x82e29318
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Two_Handed_Pickup_Ground) // FUNCTION: SHH 0x10b46640 // FUNCTION: SHH360 0x82e29338
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Ground, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b46700 // FUNCTION: SHH360 0x82e28e48
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Ground, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Interact_EquipPickupFromWorld();) // FUNCTION: SHH 0x10b46720 // FUNCTION: SHH360 0x82e28e50


	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Ground, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46740 // FUNCTION: SHH360 0x82e28e58










	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Ground, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46770 // FUNCTION: SHH360 0x82e28e68
SCRIPT_SEQUENCE_TICK(seq_Two_Handed_Pickup_Ground, char_script_Human) // FUNCTION: SHH 0x10b46790 // FUNCTION: SHH360 0x82e28e70

SCRIPT_SEQUENCE_INSTANCE(seq_Two_Handed_Pickup_Ground) // FUNCTION: SHH360 0x82e299f8



short sq_idx_Two_Handed_Pickup_High;
SCRIPT_SEQUENCE(seq_Two_Handed_Pickup_High, char_script_Human, "Two_Handed_Pickup_High", sq_idx_Two_Handed_Pickup_High) // FUNCTION: SHH 0x10b467c0 // FUNCTION: SHH360 0x82e29a48

SCRIPT_SEQUENCE_INIT(seq_Two_Handed_Pickup_High) // FUNCTION: SHH 0x10b46810 // FUNCTION: SHH360 0x82e29418
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Two_Handed_Pickup_High) // FUNCTION: SHH 0x10b46840 // FUNCTION: SHH360 0x82e29438
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_High, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b46900 // FUNCTION: SHH360 0x82e28e78
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_High, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Interact_EquipPickupFromWorld();) // FUNCTION: SHH 0x10b46920 // FUNCTION: SHH360 0x82e28e80


	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_High, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46940 // FUNCTION: SHH360 0x82e28e88










	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_High, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46970 // FUNCTION: SHH360 0x82e28e98
SCRIPT_SEQUENCE_TICK(seq_Two_Handed_Pickup_High, char_script_Human) // FUNCTION: SHH 0x10b46990 // FUNCTION: SHH360 0x82e28ea0

SCRIPT_SEQUENCE_INSTANCE(seq_Two_Handed_Pickup_High) // FUNCTION: SHH360 0x82e29ab0



short sq_idx_Two_Handed_Pickup_Table;
SCRIPT_SEQUENCE(seq_Two_Handed_Pickup_Table, char_script_Human, "Two_Handed_Pickup_Table", sq_idx_Two_Handed_Pickup_Table) // FUNCTION: SHH 0x10b469c0 // FUNCTION: SHH360 0x82e29b00

SCRIPT_SEQUENCE_INIT(seq_Two_Handed_Pickup_Table) // FUNCTION: SHH 0x10b46a10 // FUNCTION: SHH360 0x82e29518
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Two_Handed_Pickup_Table) // FUNCTION: SHH 0x10b46a40 // FUNCTION: SHH360 0x82e29538
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Table, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b46b00 // FUNCTION: SHH360 0x82e28ea8
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Table, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Interact_EquipPickupFromWorld();) // FUNCTION: SHH 0x10b46b20 // FUNCTION: SHH360 0x82e28eb0


	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Table, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46b40 // FUNCTION: SHH360 0x82e28eb8










	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Pickup_Table, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46b70 // FUNCTION: SHH360 0x82e28ec8
SCRIPT_SEQUENCE_TICK(seq_Two_Handed_Pickup_Table, char_script_Human) // FUNCTION: SHH 0x10b46b90 // FUNCTION: SHH360 0x82e28ed0

SCRIPT_SEQUENCE_INSTANCE(seq_Two_Handed_Pickup_Table) // FUNCTION: SHH360 0x82e29b68



short sq_idx_Two_Handed_Drop;
SCRIPT_SEQUENCE(seq_Two_Handed_Drop, char_script_Human, "Two_Handed_Drop", sq_idx_Two_Handed_Drop) // FUNCTION: SHH 0x10b46bc0 // FUNCTION: SHH360 0x82e29bb8

SCRIPT_SEQUENCE_INIT(seq_Two_Handed_Drop) // FUNCTION: SHH 0x10b46c10 // FUNCTION: SHH360 0x82e29618
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Two_Handed_Drop) // FUNCTION: SHH 0x10b46c40 // FUNCTION: SHH360 0x82e29638
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Drop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b46d00 // FUNCTION: SHH360 0x82e28ed8
	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Drop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.IV.PackTweenOut = true; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b46d20 // FUNCTION: SHH360 0x82e28ee0


	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Drop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b46d50 // FUNCTION: SHH360 0x82e28ef8












	SCRIPT_SEQUENCE_EVENT(seq_Two_Handed_Drop, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b46d80 // FUNCTION: SHH360 0x82e28f08
SCRIPT_SEQUENCE_TICK(seq_Two_Handed_Drop, char_script_Human) // FUNCTION: SHH 0x10b46da0 // FUNCTION: SHH360 0x82e28f10

SCRIPT_SEQUENCE_INSTANCE(seq_Two_Handed_Drop) // FUNCTION: SHH360 0x82e29c20

// FUNCTION: SHH360 0x831d6890 static ??__Eseq_One_Handed_Pickup_Ground_inst@seq_One_Handed_Pickup_Ground_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6908 static ??__Eseq_One_Handed_Pickup_High_inst@seq_One_Handed_Pickup_High_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6980 static ??__Eseq_One_Handed_Pickup_Table_inst@seq_One_Handed_Pickup_Table_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d69f8 static ??__Eseq_One_Handed_Drop_inst@seq_One_Handed_Drop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6a70 static ??__Eseq_Two_Handed_Pickup_Ground_inst@seq_Two_Handed_Pickup_Ground_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6ae8 static ??__Eseq_Two_Handed_Pickup_High_inst@seq_Two_Handed_Pickup_High_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6b60 static ??__Eseq_Two_Handed_Pickup_Table_inst@seq_Two_Handed_Pickup_Table_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6bd8 static ??__Eseq_Two_Handed_Drop_inst@seq_Two_Handed_Drop_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309c10 static ??__Fseq_One_Handed_Pickup_Ground_inst@seq_One_Handed_Pickup_Ground_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309c68 static ??__Fseq_One_Handed_Pickup_High_inst@seq_One_Handed_Pickup_High_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309cc0 static ??__Fseq_One_Handed_Pickup_Table_inst@seq_One_Handed_Pickup_Table_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309d18 static ??__Fseq_One_Handed_Drop_inst@seq_One_Handed_Drop_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309d70 static ??__Fseq_Two_Handed_Pickup_Ground_inst@seq_Two_Handed_Pickup_Ground_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309dc8 static ??__Fseq_Two_Handed_Pickup_High_inst@seq_Two_Handed_Pickup_High_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309e20 static ??__Fseq_Two_Handed_Pickup_Table_inst@seq_Two_Handed_Pickup_Table_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309e78 static ??__Fseq_Two_Handed_Drop_inst@seq_Two_Handed_Drop_namespace@@YAXXZ
