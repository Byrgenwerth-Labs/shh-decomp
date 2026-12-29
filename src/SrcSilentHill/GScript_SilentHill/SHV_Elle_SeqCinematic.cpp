// SHV_Elle_SeqCinematic.cpp
#include "SHV_ElleCharacter.h"
#include "AutoGenCharSeq.h"











short sq_idx_Elle_Help;
SCRIPT_SEQUENCE(seq_Elle_Help, char_script_Elle, "Elle_Help", sq_idx_Elle_Help) // FUNCTION: SHH 0x10912070 // FUNCTION: SHH360 0x82c9f190

SCRIPT_SEQUENCE_INIT(seq_Elle_Help) // FUNCTION: SHH 0x109120c0 // FUNCTION: SHH360 0x82c9f1f8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_Guesture_Help";


SCRIPT_SEQUENCE_EVENTS(seq_Elle_Help) // FUNCTION: SHH 0x10912140 // FUNCTION: SHH360 0x82c9e778
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Help, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x109121e0 // FUNCTION: SHH360 0x82c9e158
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Help, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10912200 // FUNCTION: SHH360 0x82c9e160



	SCRIPT_SEQUENCE_EVENT(seq_Elle_Help, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10912230 // FUNCTION: SHH360 0x82c9e170
SCRIPT_SEQUENCE_TICK(seq_Elle_Help, char_script_Elle) // FUNCTION: SHH 0x10912250 // FUNCTION: SHH360 0x82c9e178

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Help) // FUNCTION: SHH360 0x82c9ecf0



short sq_idx_Elle_Point;
SCRIPT_SEQUENCE(seq_Elle_Point, char_script_Elle, "Elle_Point", sq_idx_Elle_Point) // FUNCTION: SHH 0x10912280 // FUNCTION: SHH360 0x82c9ed40

SCRIPT_SEQUENCE_INIT(seq_Elle_Point) // FUNCTION: SHH 0x109122d0 // FUNCTION: SHH360 0x82c9f260
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_Guesture_Point";


SCRIPT_SEQUENCE_EVENTS(seq_Elle_Point) // FUNCTION: SHH 0x10912350 // FUNCTION: SHH360 0x82c9e838
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Point, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x109123f0 // FUNCTION: SHH360 0x82c9e180
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Point, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10912410 // FUNCTION: SHH360 0x82c9e188


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Point, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10912440 // FUNCTION: SHH360 0x82c9e198
SCRIPT_SEQUENCE_TICK(seq_Elle_Point, char_script_Elle) // FUNCTION: SHH 0x10912460 // FUNCTION: SHH360 0x82c9e1a0

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Point) // FUNCTION: SHH360 0x82c9eda8



short sq_idx_Elle_Look_Around;
SCRIPT_SEQUENCE(seq_Elle_Look_Around, char_script_Elle, "Elle_Look_Around", sq_idx_Elle_Look_Around) // FUNCTION: SHH 0x10912490 // FUNCTION: SHH360 0x82c9edf8

SCRIPT_SEQUENCE_INIT(seq_Elle_Look_Around) // FUNCTION: SHH 0x109124e0 // FUNCTION: SHH360 0x82c9e8f8
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ell_look";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Look_Around) // FUNCTION: SHH 0x10912510 // FUNCTION: SHH360 0x82c9e918
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Look_Around, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x109125b0 // FUNCTION: SHH360 0x82c9e1a8
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Look_Around, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109125d0 // FUNCTION: SHH360 0x82c9e1b0


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Look_Around, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10912600 // FUNCTION: SHH360 0x82c9e1c0
SCRIPT_SEQUENCE_TICK(seq_Elle_Look_Around, char_script_Elle) // FUNCTION: SHH 0x10912620 // FUNCTION: SHH360 0x82c9e1c8

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Look_Around) // FUNCTION: SHH360 0x82c9ee60



short sq_idx_Elle_Scared_Fidget1;
SCRIPT_SEQUENCE(seq_Elle_Scared_Fidget1, char_script_Elle, "Elle_Scared_Fidget1", sq_idx_Elle_Scared_Fidget1) // FUNCTION: SHH 0x10912650 // FUNCTION: SHH360 0x82c9eeb0

SCRIPT_SEQUENCE_INIT(seq_Elle_Scared_Fidget1) // FUNCTION: SHH 0x109126a0 // FUNCTION: SHH360 0x82c9f2c8
	m_ScriptBinds.Add(TString("charElle"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ell_scared_fidget1";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Scared_Fidget1) // FUNCTION: SHH 0x10912720 // FUNCTION: SHH360 0x82c9e9d8
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Fidget1, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x109127c0 // FUNCTION: SHH360 0x82c9e1d0
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Fidget1, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109127e0 // FUNCTION: SHH360 0x82c9e1d8


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Fidget1, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10912810 // FUNCTION: SHH360 0x82c9e1e8
SCRIPT_SEQUENCE_TICK(seq_Elle_Scared_Fidget1, char_script_Elle) // FUNCTION: SHH 0x10912830 // FUNCTION: SHH360 0x82c9e1f0
	if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) { c.BlendFromCommittedState(-1, -1); }


SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Scared_Fidget1) // FUNCTION: SHH360 0x82c9ef18



short sq_idx_Elle_Scared_Fidget2;
SCRIPT_SEQUENCE(seq_Elle_Scared_Fidget2, char_script_Elle, "Elle_Scared_Fidget2", sq_idx_Elle_Scared_Fidget2) // FUNCTION: SHH 0x10912950 // FUNCTION: SHH360 0x82c9ef68

SCRIPT_SEQUENCE_INIT(seq_Elle_Scared_Fidget2) // FUNCTION: SHH 0x109129a0 // FUNCTION: SHH360 0x82c9f330
	m_ScriptBinds.Add(TString("charElle"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ell_scared_fidget2";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Scared_Fidget2) // FUNCTION: SHH 0x10912a20 // FUNCTION: SHH360 0x82c9ea98
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Fidget2, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x10912ac0 // FUNCTION: SHH360 0x82c9e350
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Fidget2, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10912ae0 // FUNCTION: SHH360 0x82c9e358


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Fidget2, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10912b10 // FUNCTION: SHH360 0x82c9e368
SCRIPT_SEQUENCE_TICK(seq_Elle_Scared_Fidget2, char_script_Elle) // FUNCTION: SHH 0x10912b30 // FUNCTION: SHH360 0x82c9e370
	if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || !(c.replicatedControls.ctrlCameraSpeed <= 0.1f))
	{
		c.BlendFromCommittedState(-1, -1);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Scared_Fidget2) // FUNCTION: SHH360 0x82c9efd0



short sq_idx_Elle_Scared_Idle;
SCRIPT_SEQUENCE(seq_Elle_Scared_Idle, char_script_Elle, "Elle_Scared_Idle", sq_idx_Elle_Scared_Idle) // FUNCTION: SHH 0x10912c50 // FUNCTION: SHH360 0x82c9f020

SCRIPT_SEQUENCE_INIT(seq_Elle_Scared_Idle) // FUNCTION: SHH 0x10912ca0 // FUNCTION: SHH360 0x82c9f398
	m_ScriptBinds.Add(TString("charElle"));
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "ell_scared_fidget1";


SCRIPT_SEQUENCE_EVENTS(seq_Elle_Scared_Idle) // FUNCTION: SHH 0x10912d30 // FUNCTION: SHH360 0x82c9eb58
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Idle, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x10912df0 // FUNCTION: SHH360 0x82c9e4d0
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Idle, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Enter), // FUNCTION: SHH 0x10912e10 // FUNCTION: SHH360 0x82c9e4d8
		int i = c.giRandom(0, 11);
		if (i > 6 && i < 10)
			c.Blend(sq_idx_Elle_Scared_Look, 0, 30, false);
		else if (i > 9)
			c.Blend(sq_idx_Elle_Scared_Fidget2, 0, 30, false);)
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Idle, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), // FUNCTION: SHH 0x10912e80 // FUNCTION: SHH360 0x82c9e550
		switch (c.giRandom(0, 4))
		{
		break; // The generated switch places a break before its first case.
		case 1: case 2:
			c.Blend(sq_idx_Elle_Scared_Look, 0, 10, false); break;
		case 3: case 4:
			c.Blend(sq_idx_Elle_Scared_Fidget2, 0, 10, false); break;
		})
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Idle, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10912f00 // FUNCTION: SHH360 0x82c9e5e8
SCRIPT_SEQUENCE_TICK(seq_Elle_Scared_Idle, char_script_Elle) // FUNCTION: SHH 0x10912f20 // FUNCTION: SHH360 0x82c9e5f0

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Scared_Idle) // FUNCTION: SHH360 0x82c9f088



short sq_idx_Elle_Scared_Look;
SCRIPT_SEQUENCE(seq_Elle_Scared_Look, char_script_Elle, "Elle_Scared_Look", sq_idx_Elle_Scared_Look) // FUNCTION: SHH 0x10912f50 // FUNCTION: SHH360 0x82c9f0d8

SCRIPT_SEQUENCE_INIT(seq_Elle_Scared_Look) // FUNCTION: SHH 0x10912fa0 // FUNCTION: SHH360 0x82c9f408
	m_ScriptBinds.Add(TString("charElle"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ell_scared_look2";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Scared_Look) // FUNCTION: SHH 0x10913020 // FUNCTION: SHH360 0x82c9ec30
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Look, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x109130c0 // FUNCTION: SHH360 0x82c9e5f8
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Look, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109130e0 // FUNCTION: SHH360 0x82c9e600


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Scared_Look, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10913110 // FUNCTION: SHH360 0x82c9e610
SCRIPT_SEQUENCE_TICK(seq_Elle_Scared_Look, char_script_Elle) // FUNCTION: SHH 0x10913130 // FUNCTION: SHH360 0x82c9e618
	if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) { c.BlendFromCommittedState(-1, -1); }


SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Scared_Look) // FUNCTION: SHH360 0x82c9f140

// FUNCTION: SHH360 0x831a8108 static ??__Eseq_Elle_Help_inst@seq_Elle_Help_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a8180 static ??__Eseq_Elle_Point_inst@seq_Elle_Point_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a81f8 static ??__Eseq_Elle_Look_Around_inst@seq_Elle_Look_Around_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a8270 static ??__Eseq_Elle_Scared_Fidget1_inst@seq_Elle_Scared_Fidget1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a82e8 static ??__Eseq_Elle_Scared_Fidget2_inst@seq_Elle_Scared_Fidget2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a8360 static ??__Eseq_Elle_Scared_Idle_inst@seq_Elle_Scared_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a83d8 static ??__Eseq_Elle_Scared_Look_inst@seq_Elle_Scared_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e7dd8 static ??__Fseq_Elle_Help_inst@seq_Elle_Help_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e7e30 static ??__Fseq_Elle_Point_inst@seq_Elle_Point_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e7e88 static ??__Fseq_Elle_Look_Around_inst@seq_Elle_Look_Around_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e7ee0 static ??__Fseq_Elle_Scared_Fidget1_inst@seq_Elle_Scared_Fidget1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e7f38 static ??__Fseq_Elle_Scared_Fidget2_inst@seq_Elle_Scared_Fidget2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e7f90 static ??__Fseq_Elle_Scared_Idle_inst@seq_Elle_Scared_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e7fe8 static ??__Fseq_Elle_Scared_Look_inst@seq_Elle_Scared_Look_namespace@@YAXXZ
