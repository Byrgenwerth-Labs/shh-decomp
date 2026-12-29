// SHV_Human_SeqBareHands.cpp
#include "SHV_HumanCharacter.h"

short sq_idx_BareHands_Equip;
short sq_idx_BareHands_Pack;








SCRIPT_SEQUENCE(seq_BareHands_Equip, char_script_Human, "BareHands_Equip", sq_idx_BareHands_Equip) // FUNCTION: SHH 0x10b06da0 // FUNCTION: SHH360 0x82df7b28

SCRIPT_SEQUENCE_INIT(seq_BareHands_Equip) // FUNCTION: SHH 0x10b06df0 // FUNCTION: SHH360 0x82df77d0
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "ALX_Knife_Draw";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_BareHands_Equip) // FUNCTION: SHH 0x10b06e30 // FUNCTION: SHH360 0x82df77f8
	SCRIPT_SEQUENCE_EVENT(seq_BareHands_Equip, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_BareHands_Equip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_BareHands_Equip, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) SCRIPT_SEQUENCE_EVENT(seq_BareHands_Equip, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_BareHands_Equip, char_script_Human, TFrameRangeCondition condition(2, 5, -1), ) // FUNCTION: SHH 0x10b06f70 // FUNCTION: SHH 0x10b06f90 // FUNCTION: SHH 0x10b06fb0 // FUNCTION: SHH 0x10b06fd0 // FUNCTION: SHH 0x10b06ff0 // FUNCTION: SHH360 0x82df7758 // FUNCTION: SHH360 0x82df7760 // FUNCTION: SHH360 0x82df7770 // FUNCTION: SHH360 0x82df7778 // FUNCTION: SHH360 0x82df7788

SCRIPT_SEQUENCE_TICK(seq_BareHands_Equip, char_script_Human) // FUNCTION: SHH 0x10b07010 // FUNCTION: SHH360 0x82df7790

SCRIPT_SEQUENCE_INSTANCE(seq_BareHands_Equip) // FUNCTION: SHH360 0x82df7a20




SCRIPT_SEQUENCE(seq_BareHands_Pack, char_script_Human, "BareHands_Pack", sq_idx_BareHands_Pack) // FUNCTION: SHH 0x10b07040 // FUNCTION: SHH360 0x82df7a70

SCRIPT_SEQUENCE_INIT(seq_BareHands_Pack) // FUNCTION: SHH 0x10b07090 // FUNCTION: SHH360 0x82df7930
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "ALX_Knife_Stow";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_BareHands_Pack) // FUNCTION: SHH 0x10b070d0 // FUNCTION: SHH360 0x82df7958
	SCRIPT_SEQUENCE_EVENT(seq_BareHands_Pack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_BareHands_Pack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IV.PackTweenOut = true; c.bSawMotorIsOn = false; c.Item_UnequipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_BareHands_Pack, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b07170 // FUNCTION: SHH 0x10b07190 // FUNCTION: SHH 0x10b071d0 // FUNCTION: SHH360 0x82df7798 // FUNCTION: SHH360 0x82df77a0 // FUNCTION: SHH360 0x82df77c0

SCRIPT_SEQUENCE_TICK(seq_BareHands_Pack, char_script_Human) // FUNCTION: SHH 0x10b071f0 // FUNCTION: SHH360 0x82df77c8

SCRIPT_SEQUENCE_INSTANCE(seq_BareHands_Pack) // FUNCTION: SHH360 0x82df7ad8

// FUNCTION: SHH360 0x831ce550 static ??__Eseq_BareHands_Equip_inst@seq_BareHands_Equip_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce5c8 static ??__Eseq_BareHands_Pack_inst@seq_BareHands_Pack_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303bd0 static ??__Fseq_BareHands_Equip_inst@seq_BareHands_Equip_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303c28 static ??__Fseq_BareHands_Pack_inst@seq_BareHands_Pack_namespace@@YAXXZ
