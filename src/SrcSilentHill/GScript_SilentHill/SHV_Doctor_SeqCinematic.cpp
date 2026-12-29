// SHV_Doctor_SeqCinematic.cpp
#include "SHV_DoctorCharacter.h"











short sq_idx_CINE_Doctor_SelfMutilate;
SCRIPT_SEQUENCE(seq_CINE_Doctor_SelfMutilate, char_script_Doctor, "CINE_Doctor_SelfMutilate", sq_idx_CINE_Doctor_SelfMutilate) // FUNCTION: SHH 0x109077a0 // FUNCTION: SHH360 0x82c97700

SCRIPT_SEQUENCE_INIT(seq_CINE_Doctor_SelfMutilate) // FUNCTION: SHH 0x109077f0 // FUNCTION: SHH360 0x82c97020
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "DOC_SelfMutilate";

SCRIPT_SEQUENCE_EVENTS(seq_CINE_Doctor_SelfMutilate) // FUNCTION: SHH 0x10907840 // FUNCTION: SHH360 0x82c97060
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_SelfMutilate, char_script_Doctor, TDummyCondition condition, ) // FUNCTION: SHH 0x10907900 // FUNCTION: SHH360 0x82c96ec8
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_SelfMutilate, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Phys_SetWorldCollision(false, true);

		c.Inventory_EquipID(c.IV.Scalpel_ID, true, 0, false);) // FUNCTION: SHH 0x10907920 // FUNCTION: SHH360 0x82c96ed0
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_SelfMutilate, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_SetWorldCollision(true, true);) // FUNCTION: SHH 0x10907960 // FUNCTION: SHH360 0x82c96f20


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_SelfMutilate, char_script_Doctor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10907990 // FUNCTION: SHH360 0x82c96f30
SCRIPT_SEQUENCE_TICK(seq_CINE_Doctor_SelfMutilate, char_script_Doctor) // FUNCTION: SHH 0x109079b0 // FUNCTION: SHH360 0x82c96f38

SCRIPT_SEQUENCE_INSTANCE(seq_CINE_Doctor_SelfMutilate) // FUNCTION: SHH360 0x82c97488



short sq_idx_CINE_Doctor_Grieving_01;
SCRIPT_SEQUENCE(seq_CINE_Doctor_Grieving_01, char_script_Doctor, "CINE_Doctor_Grieving_01", sq_idx_CINE_Doctor_Grieving_01) // FUNCTION: SHH 0x109079e0 // FUNCTION: SHH360 0x82c974d8

SCRIPT_SEQUENCE_INIT(seq_CINE_Doctor_Grieving_01) // FUNCTION: SHH 0x10907a30 // FUNCTION: SHH360 0x82c97138
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "DOC_Graveyard_Grieving";

SCRIPT_SEQUENCE_EVENTS(seq_CINE_Doctor_Grieving_01) // FUNCTION: SHH 0x10907a80 // FUNCTION: SHH360 0x82c97178
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_01, char_script_Doctor, TDummyCondition condition, ) // FUNCTION: SHH 0x10907b40 // FUNCTION: SHH360 0x82c96f40
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_01, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_SetWorldCollision(false, true);) // FUNCTION: SHH 0x10907b60 // FUNCTION: SHH360 0x82c96f48


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_01, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_SetWorldCollision(true, true);) // FUNCTION: SHH 0x10907b90 // FUNCTION: SHH360 0x82c96f58


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_01, char_script_Doctor, TFrameRangeCondition condition(0, 120, -1), ) // FUNCTION: SHH 0x10907bc0 // FUNCTION: SHH360 0x82c96f68
SCRIPT_SEQUENCE_TICK(seq_CINE_Doctor_Grieving_01, char_script_Doctor) // FUNCTION: SHH 0x10907be0 // FUNCTION: SHH360 0x82c96f70

SCRIPT_SEQUENCE_INSTANCE(seq_CINE_Doctor_Grieving_01) // FUNCTION: SHH360 0x82c97540



short sq_idx_CINE_Doctor_Grieving_02;
SCRIPT_SEQUENCE(seq_CINE_Doctor_Grieving_02, char_script_Doctor, "CINE_Doctor_Grieving_02", sq_idx_CINE_Doctor_Grieving_02) // FUNCTION: SHH 0x10907c10 // FUNCTION: SHH360 0x82c97590

SCRIPT_SEQUENCE_INIT(seq_CINE_Doctor_Grieving_02) // FUNCTION: SHH 0x10907c60 // FUNCTION: SHH360 0x82c97258
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "DOC_Graveyard_Grieving";

SCRIPT_SEQUENCE_EVENTS(seq_CINE_Doctor_Grieving_02) // FUNCTION: SHH 0x10907cb0 // FUNCTION: SHH360 0x82c97298
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_02, char_script_Doctor, TDummyCondition condition, ) // FUNCTION: SHH 0x10907d70 // FUNCTION: SHH360 0x82c96f78
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_02, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_SetWorldCollision(false, true);) // FUNCTION: SHH 0x10907d90 // FUNCTION: SHH360 0x82c96f80


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_02, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_SetWorldCollision(true, true);) // FUNCTION: SHH 0x10907dc0 // FUNCTION: SHH360 0x82c96f90


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_02, char_script_Doctor, TFrameRangeCondition condition(120, -1, -1), ) // FUNCTION: SHH 0x10907df0 // FUNCTION: SHH360 0x82c96fa0
SCRIPT_SEQUENCE_TICK(seq_CINE_Doctor_Grieving_02, char_script_Doctor) // FUNCTION: SHH 0x10907e10 // FUNCTION: SHH360 0x82c96fa8

SCRIPT_SEQUENCE_INSTANCE(seq_CINE_Doctor_Grieving_02) // FUNCTION: SHH360 0x82c975f8



short sq_idx_CINE_Doctor_Grieving_Dismissal;
SCRIPT_SEQUENCE(seq_CINE_Doctor_Grieving_Dismissal, char_script_Doctor, "CINE_Doctor_Grieving_Dismissal", sq_idx_CINE_Doctor_Grieving_Dismissal) // FUNCTION: SHH 0x10907e40 // FUNCTION: SHH360 0x82c97648

SCRIPT_SEQUENCE_INIT(seq_CINE_Doctor_Grieving_Dismissal) // FUNCTION: SHH 0x10907e90 // FUNCTION: SHH360 0x82c97378
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "DOC_Graveyard_Grieving_Dis";

SCRIPT_SEQUENCE_EVENTS(seq_CINE_Doctor_Grieving_Dismissal) // FUNCTION: SHH 0x10907ed0 // FUNCTION: SHH360 0x82c973b0
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_Dismissal, char_script_Doctor, TDummyCondition condition, ) // FUNCTION: SHH 0x10907f90 // FUNCTION: SHH360 0x82c96fb0
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_Dismissal, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_SetWorldCollision(false, true);) // FUNCTION: SHH 0x10907fb0 // FUNCTION: SHH360 0x82c96fb8


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_Dismissal, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_SetWorldCollision(true, true);) // FUNCTION: SHH 0x10907fe0 // FUNCTION: SHH360 0x82c96fc8


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_Dismissal, char_script_Doctor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10908010 // FUNCTION: SHH360 0x82c96fd8
SCRIPT_SEQUENCE_TICK(seq_CINE_Doctor_Grieving_Dismissal, char_script_Doctor) // FUNCTION: SHH 0x10908030 // FUNCTION: SHH360 0x82c96fe0

SCRIPT_SEQUENCE_INSTANCE(seq_CINE_Doctor_Grieving_Dismissal) // FUNCTION: SHH360 0x82c976b0

// FUNCTION: SHH360 0x831a6cc8 static ??__Eseq_CINE_Doctor_SelfMutilate_inst@seq_CINE_Doctor_SelfMutilate_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6d40 static ??__Eseq_CINE_Doctor_Grieving_01_inst@seq_CINE_Doctor_Grieving_01_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6db8 static ??__Eseq_CINE_Doctor_Grieving_02_inst@seq_CINE_Doctor_Grieving_02_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6e30 static ??__Eseq_CINE_Doctor_Grieving_Dismissal_inst@seq_CINE_Doctor_Grieving_Dismissal_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6f48 static ??__Fseq_CINE_Doctor_SelfMutilate_inst@seq_CINE_Doctor_SelfMutilate_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6fa0 static ??__Fseq_CINE_Doctor_Grieving_01_inst@seq_CINE_Doctor_Grieving_01_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6ff8 static ??__Fseq_CINE_Doctor_Grieving_02_inst@seq_CINE_Doctor_Grieving_02_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e7050 static ??__Fseq_CINE_Doctor_Grieving_Dismissal_inst@seq_CINE_Doctor_Grieving_Dismissal_namespace@@YAXXZ
