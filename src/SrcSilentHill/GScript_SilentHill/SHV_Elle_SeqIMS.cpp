// SHV_Elle_SeqIMS.cpp
#include "SHV_ElleCharacter.h"
#include "AutoGenCharSeq.h"












short sq_idx_Elle_Chair_Stand_Idle;
SCRIPT_SEQUENCE(seq_Elle_Chair_Stand_Idle, char_script_Elle, "Elle_Chair_Stand_Idle", sq_idx_Elle_Chair_Stand_Idle) // FUNCTION: SHH 0x109136c0 // FUNCTION: SHH360 0x82c9ff38

SCRIPT_SEQUENCE_INIT(seq_Elle_Chair_Stand_Idle) // FUNCTION: SHH 0x10913710 // FUNCTION: SHH360 0x82c9f568
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_chairstand_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Chair_Stand_Idle) // FUNCTION: SHH 0x10913740 // FUNCTION: SHH360 0x82c9f9f0
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Idle, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x10913820 // FUNCTION: SHH360 0x82c9f470
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Idle, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RenderBound_SetOffset(TVector(0.0f, 30.0f, 0.0f)); c.Inventory_EquipID(c.Weapon_GetID("M04_Stapler"), true, 0, 0);) // FUNCTION: SHH 0x10913840 // FUNCTION: SHH360 0x82c9f590



	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Idle, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.Inventory_GetPickupID(0) > 0) { c.Inventory_Pack(c.Weapon_GetID("M04_Stapler"), false); } else { c.Inventory_Delete("M04_Stapler"); } c.RenderBound_SetOffset(TVector(0.0f, 0.0f, 0.0f));) // FUNCTION: SHH 0x109138b0 // FUNCTION: SHH360 0x82c9f608







	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Idle, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Elle_Chair_Stand_Look, 0, 0, false);) // FUNCTION: SHH 0x10913940 // FUNCTION: SHH360 0x82c9f478


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Idle, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10913970 // FUNCTION: SHH360 0x82c9f498
SCRIPT_SEQUENCE_TICK(seq_Elle_Chair_Stand_Idle, char_script_Elle) // FUNCTION: SHH 0x10913990 // FUNCTION: SHH360 0x82c9f4a0

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Chair_Stand_Idle) // FUNCTION: SHH360 0x82c9fcc0



short sq_idx_Elle_Chair_Stand_Look;
SCRIPT_SEQUENCE(seq_Elle_Chair_Stand_Look, char_script_Elle, "Elle_Chair_Stand_Look", sq_idx_Elle_Chair_Stand_Look) // FUNCTION: SHH 0x109139c0 // FUNCTION: SHH360 0x82c9fd10

SCRIPT_SEQUENCE_INIT(seq_Elle_Chair_Stand_Look) // FUNCTION: SHH 0x10913a10 // FUNCTION: SHH360 0x82c9f690
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_chairstand_look";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Chair_Stand_Look) // FUNCTION: SHH 0x10913a40 // FUNCTION: SHH360 0x82c9fae0
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Look, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x10913b20 // FUNCTION: SHH360 0x82c9f4a8
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Look, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RenderBound_SetOffset(TVector(0.0f, 30.0f, 0.0f)); c.Inventory_EquipID(c.Weapon_GetID("M04_Stapler"), true, 0, 0);) // FUNCTION: SHH 0x10913b40 // FUNCTION: SHH360 0x82c9f6b8



	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Look, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.Inventory_GetPickupID(0) > 0) { c.Inventory_Pack(c.Weapon_GetID("M04_Stapler"), false); } else { c.Inventory_Delete("M04_Stapler"); } c.RenderBound_SetOffset(TVector(0.0f, 0.0f, 0.0f));) // FUNCTION: SHH 0x10913bb0 // FUNCTION: SHH360 0x82c9f730







	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Look, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Elle_Chair_Stand_HeadShake, 0, 0, false);) // FUNCTION: SHH 0x10913c40 // FUNCTION: SHH360 0x82c9f4b0


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Look, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10913c70 // FUNCTION: SHH360 0x82c9f4d0
SCRIPT_SEQUENCE_TICK(seq_Elle_Chair_Stand_Look, char_script_Elle) // FUNCTION: SHH 0x10913c90 // FUNCTION: SHH360 0x82c9f4d8

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Chair_Stand_Look) // FUNCTION: SHH360 0x82c9fd78



short sq_idx_Elle_Chair_Stand_HeadShake;
SCRIPT_SEQUENCE(seq_Elle_Chair_Stand_HeadShake, char_script_Elle, "Elle_Chair_Stand_HeadShake", sq_idx_Elle_Chair_Stand_HeadShake) // FUNCTION: SHH 0x10913cc0 // FUNCTION: SHH360 0x82c9fdc8

SCRIPT_SEQUENCE_INIT(seq_Elle_Chair_Stand_HeadShake) // FUNCTION: SHH 0x10913d10 // FUNCTION: SHH360 0x82c9f7b8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_chairstand_headshake";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Chair_Stand_HeadShake) // FUNCTION: SHH 0x10913d40 // FUNCTION: SHH360 0x82c9fbd0
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_HeadShake, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x10913e20 // FUNCTION: SHH360 0x82c9f4e0
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_HeadShake, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RenderBound_SetOffset(TVector(0.0f, 30.0f, 0.0f)); c.Inventory_EquipID(c.Weapon_GetID("M04_Stapler"), true, 0, 0);) // FUNCTION: SHH 0x10913e40 // FUNCTION: SHH360 0x82c9f7e0



	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_HeadShake, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.Inventory_GetPickupID(0) > 0) { c.Inventory_Pack(c.Weapon_GetID("M04_Stapler"), false); } else { c.Inventory_Delete("M04_Stapler"); } c.RenderBound_SetOffset(TVector(0.0f, 0.0f, 0.0f));) // FUNCTION: SHH 0x10913eb0 // FUNCTION: SHH360 0x82c9f858







	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_HeadShake, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Elle_Chair_Stand_Idle, 0, 0, false);) // FUNCTION: SHH 0x10913f40 // FUNCTION: SHH360 0x82c9f4e8


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_HeadShake, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10913f70 // FUNCTION: SHH360 0x82c9f508
SCRIPT_SEQUENCE_TICK(seq_Elle_Chair_Stand_HeadShake, char_script_Elle) // FUNCTION: SHH 0x10913f90 // FUNCTION: SHH360 0x82c9f510

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Chair_Stand_HeadShake) // FUNCTION: SHH360 0x82c9fe30



short sq_idx_IMS_Elle_Car_UpsideDown;
SCRIPT_SEQUENCE(seq_IMS_Elle_Car_UpsideDown, char_script_Elle, "IMS_Elle_Car_UpsideDown", sq_idx_IMS_Elle_Car_UpsideDown) // FUNCTION: SHH 0x10913fc0 // FUNCTION: SHH360 0x82c9fe80

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Car_UpsideDown) // FUNCTION: SHH 0x10914010 // FUNCTION: SHH360 0x82c9f8e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ims_ell_policecar_dead";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Car_UpsideDown) // FUNCTION: SHH 0x10914050 // FUNCTION: SHH360 0x82c9f918
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_UpsideDown, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x10914110 // FUNCTION: SHH360 0x82c9f518
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_UpsideDown, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10914130 // FUNCTION: SHH360 0x82c9f520

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_UpsideDown, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10914170 // FUNCTION: SHH360 0x82c9f548


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_UpsideDown, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10914190 // FUNCTION: SHH360 0x82c9f558
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Car_UpsideDown, char_script_Elle) // FUNCTION: SHH 0x109141b0 // FUNCTION: SHH360 0x82c9f560

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Car_UpsideDown) // FUNCTION: SHH360 0x82c9fee8

// FUNCTION: SHH360 0x831a8450 static ??__Eseq_Elle_Chair_Stand_Idle_inst@seq_Elle_Chair_Stand_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a84c8 static ??__Eseq_Elle_Chair_Stand_Look_inst@seq_Elle_Chair_Stand_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a8540 static ??__Eseq_Elle_Chair_Stand_HeadShake_inst@seq_Elle_Chair_Stand_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a85b8 static ??__Eseq_IMS_Elle_Car_UpsideDown_inst@seq_IMS_Elle_Car_UpsideDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e8040 static ??__Fseq_Elle_Chair_Stand_Idle_inst@seq_Elle_Chair_Stand_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e8098 static ??__Fseq_Elle_Chair_Stand_Look_inst@seq_Elle_Chair_Stand_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e80f0 static ??__Fseq_Elle_Chair_Stand_HeadShake_inst@seq_Elle_Chair_Stand_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e8148 static ??__Fseq_IMS_Elle_Car_UpsideDown_inst@seq_IMS_Elle_Car_UpsideDown_namespace@@YAXXZ
