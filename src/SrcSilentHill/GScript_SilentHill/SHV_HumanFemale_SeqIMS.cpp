// SHV_HumanFemale_SeqIMS.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"













short sq_idx_IMS_Female_Idle;
SCRIPT_SEQUENCE(seq_IMS_Female_Idle, char_script_Human, "IMS_Female_Idle", sq_idx_IMS_Female_Idle) // FUNCTION: SHH 0x10b7fa60 // FUNCTION: SHH360 0x82e5bc48

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Idle) // FUNCTION: SHH 0x10b7fab0 // FUNCTION: SHH360 0x82e566f0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ELL_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Idle) // FUNCTION: SHH 0x10b7fb00 // FUNCTION: SHH360 0x82e56730
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b7fb80 // FUNCTION: SHH360 0x82e54458
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b7fba0 // FUNCTION: SHH360 0x82e54460
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Idle, char_script_Human) // FUNCTION: SHH 0x10b7fbc0 // FUNCTION: SHH360 0x82e54468

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Idle) // FUNCTION: SHH360 0x82e59ba0















short sq_idx_IMS_Female_ValveTurn_In;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_In, char_script_Human, "IMS_Female_ValveTurn_In", sq_idx_IMS_Female_ValveTurn_In) // FUNCTION: SHH 0x10b7fbf0 // FUNCTION: SHH360 0x82e59bf0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_In) // FUNCTION: SHH 0x10b7fc40 // FUNCTION: SHH360 0x82e567d8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Engage";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_In) // FUNCTION: SHH 0x10b7fc70 // FUNCTION: SHH360 0x82e56800
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b7fd50 // FUNCTION: SHH360 0x82e54470
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);
		c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b7fd70 // FUNCTION: SHH360 0x82e54478
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b7fdb0 // FUNCTION: SHH360 0x82e544d0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b7fdd0 // FUNCTION: SHH360 0x82e544e0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b7fe00 // FUNCTION: SHH360 0x82e54500
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_In, char_script_Human) // FUNCTION: SHH 0x10b7fe20 // FUNCTION: SHH360 0x82e54508

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_In) // FUNCTION: SHH360 0x82e59c58



short sq_idx_IMS_Female_ValveTurn_Idle;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_Idle, char_script_Human, "IMS_Female_ValveTurn_Idle", sq_idx_IMS_Female_ValveTurn_Idle) // FUNCTION: SHH 0x10b7fe50 // FUNCTION: SHH360 0x82e59ca8

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_Idle) // FUNCTION: SHH 0x10b7fea0 // FUNCTION: SHH360 0x82e568f0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_Idle) // FUNCTION: SHH 0x10b7fee0 // FUNCTION: SHH360 0x82e56928
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b7ffa0 // FUNCTION: SHH360 0x82e54510
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.tTimeInIMSTimer = 0;) // FUNCTION: SHH 0x10b7ffc0 // FUNCTION: SHH360 0x82e54518


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b80010 // FUNCTION: SHH360 0x82e54578


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b80030 // FUNCTION: SHH360 0x82e54588
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_Idle, char_script_Human) // FUNCTION: SHH 0x10b80050 // FUNCTION: SHH360 0x82e54590
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { c.IMS_SwitchState("Out", "attachmentPoint1", false); } if (c.gbCommand_WasOn(5, 5, 0, 2)) { c.IMS_SwitchState("Turn", "attachmentPoint1", false); } else { if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_SwitchState("Out", "attachmentPoint1", false); } }










SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_Idle) // FUNCTION: SHH360 0x82e59d10



short sq_idx_IMS_Female_ValveTurn_Rotate;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_Rotate, char_script_Human, "IMS_Female_ValveTurn_Rotate", sq_idx_IMS_Female_ValveTurn_Rotate) // FUNCTION: SHH 0x10b80110 // FUNCTION: SHH360 0x82e59d60

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_Rotate) // FUNCTION: SHH 0x10b80160 // FUNCTION: SHH360 0x82e56a00
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_Rotate) // FUNCTION: SHH 0x10b80190 // FUNCTION: SHH360 0x82e56a28
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b80270 // FUNCTION: SHH360 0x82e54670
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.IMS_TypeName() == TIDStringLiteral("CrankRotate")) { c.SoundStop(c.sfxSewer_Door_Close); c.SoundPlay(c.sfxSewer_Door_Open, 1.0f); } else { if (c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair")) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH360 0x82e54678
#else
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.IsMap("m06_SGTown3b")) { c.SoundStop(c.sfxSewer_Door_Close); c.SoundPlay(c.sfxSewer_Door_Open, 1.0f); } else { if (c.IsMap("m14_lair")) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH 0x10b80290
#endif











	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b80350 // FUNCTION: SHH360 0x82e547d8

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HandSwitch1", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b80370 // FUNCTION: SHH360 0x82e547e8


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate, char_script_Human, TFrameRangeCondition condition(0, 130, -1), ) // FUNCTION: SHH 0x10b803a0 // FUNCTION: SHH360 0x82e54808
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_Rotate, char_script_Human) // FUNCTION: SHH 0x10b803c0 // FUNCTION: SHH360 0x82e54810

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_Rotate) // FUNCTION: SHH360 0x82e59dc8



short sq_idx_IMS_Female_ValveTurn_HandSwitch1;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human, "IMS_Female_ValveTurn_HandSwitch1", sq_idx_IMS_Female_ValveTurn_HandSwitch1) // FUNCTION: SHH 0x10b803f0 // FUNCTION: SHH360 0x82e59e18

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_HandSwitch1) // FUNCTION: SHH 0x10b80440 // FUNCTION: SHH360 0x82e56b20
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_HandSwitch1) // FUNCTION: SHH 0x10b80470 // FUNCTION: SHH360 0x82e56b48
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b80550 // FUNCTION: SHH360 0x82e54818
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b80570 // FUNCTION: SHH360 0x82e54820

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b805b0 // FUNCTION: SHH360 0x82e54848


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn2", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b805d0 // FUNCTION: SHH360 0x82e54858


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human, TFrameRangeCondition condition(130, 248, -1), ) // FUNCTION: SHH 0x10b80600 // FUNCTION: SHH360 0x82e54878
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_HandSwitch1, char_script_Human) // FUNCTION: SHH 0x10b80620 // FUNCTION: SHH360 0x82e54880

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_HandSwitch1) // FUNCTION: SHH360 0x82e59e80


short sq_idx_IMS_Female_ValveTurn_Rotate2;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human, "IMS_Female_ValveTurn_Rotate2", sq_idx_IMS_Female_ValveTurn_Rotate2) // FUNCTION: SHH 0x10b80650 // FUNCTION: SHH360 0x82e59ed0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_Rotate2) // FUNCTION: SHH 0x10b806a0 // FUNCTION: SHH360 0x82e56c40
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_Rotate2) // FUNCTION: SHH 0x10b806d0 // FUNCTION: SHH360 0x82e56c68
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b807b0 // FUNCTION: SHH360 0x82e54888
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b807d0 // FUNCTION: SHH360 0x82e54890

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b80810 // FUNCTION: SHH360 0x82e548b8


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HandSwitch2", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b80830 // FUNCTION: SHH360 0x82e548c8


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human, TFrameRangeCondition condition(248, 380, -1), ) // FUNCTION: SHH 0x10b80860 // FUNCTION: SHH360 0x82e548e8
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_Rotate2, char_script_Human) // FUNCTION: SHH 0x10b80880 // FUNCTION: SHH360 0x82e548f0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_Rotate2) // FUNCTION: SHH360 0x82e59f38


short sq_idx_IMS_Female_ValveTurn_HandSwitch2;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human, "IMS_Female_ValveTurn_HandSwitch2", sq_idx_IMS_Female_ValveTurn_HandSwitch2) // FUNCTION: SHH 0x10b808b0 // FUNCTION: SHH360 0x82e59f88

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_HandSwitch2) // FUNCTION: SHH 0x10b80900 // FUNCTION: SHH360 0x82e56d60
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_HandSwitch2) // FUNCTION: SHH 0x10b80930 // FUNCTION: SHH360 0x82e56d88
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b80a10 // FUNCTION: SHH360 0x82e548f8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b80a30 // FUNCTION: SHH360 0x82e54900

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b80a70 // FUNCTION: SHH360 0x82e54928


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn3", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b80a90 // FUNCTION: SHH360 0x82e54938


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human, TFrameRangeCondition condition(420, -1, -1), ) // FUNCTION: SHH 0x10b80ac0 // FUNCTION: SHH360 0x82e54958
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_HandSwitch2, char_script_Human) // FUNCTION: SHH 0x10b80ae0 // FUNCTION: SHH360 0x82e54960

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_HandSwitch2) // FUNCTION: SHH360 0x82e59ff0


short sq_idx_IMS_Female_ValveTurn_Rotate3;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, "IMS_Female_ValveTurn_Rotate3", sq_idx_IMS_Female_ValveTurn_Rotate3) // FUNCTION: SHH 0x10b80b10 // FUNCTION: SHH360 0x82e5a040

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_Rotate3) // FUNCTION: SHH 0x10b80b60 // FUNCTION: SHH360 0x82e56e80
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_Rotate3) // FUNCTION: SHH 0x10b80b90 // FUNCTION: SHH360 0x82e56ea8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b80d10 // FUNCTION: SHH360 0x82e54968
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b80d30 // FUNCTION: SHH360 0x82e54970

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b80d70 // FUNCTION: SHH360 0x82e54998


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HoldOpen", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b80d90 // FUNCTION: SHH360 0x82e549a8


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TFrameRangeCondition condition(0, 65, -1), ) // FUNCTION: SHH 0x10b80dc0 // FUNCTION: SHH360 0x82e549c8


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TFrameRangeCondition condition(66, 66, 0), ) // FUNCTION: SHH 0x10b80de0 // FUNCTION: SHH360 0x82e549d0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human, TFrameRangeCondition condition(67, 130, -1), ) // FUNCTION: SHH 0x10b80e00 // FUNCTION: SHH360 0x82e549d8
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_Rotate3, char_script_Human) // FUNCTION: SHH 0x10b80e20 // FUNCTION: SHH360 0x82e549e0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_Rotate3) // FUNCTION: SHH360 0x82e5a0a8


short sq_idx_IMS_Female_ValveTurn_Hold_Open;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human, "IMS_Female_ValveTurn_Hold_Open", sq_idx_IMS_Female_ValveTurn_Hold_Open) // FUNCTION: SHH 0x10b80e50 // FUNCTION: SHH360 0x82e5a0f8

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_Hold_Open) // FUNCTION: SHH 0x10b80ea0 // FUNCTION: SHH360 0x82e57018
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_Turn";
	m_speed = 0.01f;

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_Hold_Open) // FUNCTION: SHH 0x10b80ee0 // FUNCTION: SHH360 0x82e57050
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b80fc0 // FUNCTION: SHH360 0x82e549e8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.tTimeInIMSTimer = 0.0f;) // FUNCTION: SHH 0x10b80fe0 // FUNCTION: SHH360 0x82e549f0



	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.IMS_SwitchState("OutNew", "attachmentPoint1", false);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b81030 // FUNCTION: SHH360 0x82e54a58
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.tTimeInIMSTimer = 0.0f; if (c.IMS_TypeName() == TIDStringLiteral("CrankRotate")) { c.SoundStop(c.sfxSewer_Door_Open); c.SoundPlay(c.sfxSewer_Door_Close, 1.0f); } else { if (c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair")) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } }) // FUNCTION: SHH360 0x82e54ab0
#else
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.tTimeInIMSTimer = 0.0f; if (c.IsMap("m06_SGTown3b")) { c.SoundStop(c.sfxSewer_Door_Open); c.SoundPlay(c.sfxSewer_Door_Close, 1.0f); } else { if (c.IsMap("m14_lair")) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } }) // FUNCTION: SHH 0x10b81070
#endif














	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human, TFrameRangeCondition condition(130, 120, -1), ) // FUNCTION: SHH 0x10b81130 // FUNCTION: SHH360 0x82e54c10
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_Hold_Open, char_script_Human) // FUNCTION: SHH 0x10b81150 // FUNCTION: SHH360 0x82e54c18
	c.tTimeInIMSTimer++;
	if (c.tTimeInIMSTimer.time > 15.0f)
	{
		c.IMS_SwitchState("OutNew", "attachmentPoint1", false);
		c.BlendFromCommittedState(-1, -1);
	}
	if ((c.IMS_StateName() == TIDStringLiteral("OutNew")))
	{
		c.BlendFromCommittedState(-1, -1);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_Hold_Open) // FUNCTION: SHH360 0x82e5a160


short sq_idx_IMS_Female_ValveTurn_Out;
SCRIPT_SEQUENCE(seq_IMS_Female_ValveTurn_Out, char_script_Human, "IMS_Female_ValveTurn_Out", sq_idx_IMS_Female_ValveTurn_Out) // FUNCTION: SHH 0x10b812c0 // FUNCTION: SHH360 0x82e5a1b0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_ValveTurn_Out) // FUNCTION: SHH 0x10b81310 // FUNCTION: SHH360 0x82e57148
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ELL_Valve_ValveTurn";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_ValveTurn_Out) // FUNCTION: SHH 0x10b81340 // FUNCTION: SHH360 0x82e57170
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b81420 // FUNCTION: SHH360 0x82e54d18
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);

		c.IMS_ClearIMS();) // FUNCTION: SHH 0x10b81440 // FUNCTION: SHH360 0x82e54d20
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b81480 // FUNCTION: SHH360 0x82e54d78


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b814b0 // FUNCTION: SHH360 0x82e54d88


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_ValveTurn_Out, char_script_Human, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10b814d0 // FUNCTION: SHH360 0x82e54d98
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_ValveTurn_Out, char_script_Human) // FUNCTION: SHH 0x10b814f0 // FUNCTION: SHH360 0x82e54da0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_ValveTurn_Out) // FUNCTION: SHH360 0x82e5a218


































short sq_idx_ValveTurnMash_In_Female;
SCRIPT_SEQUENCE(seq_ValveTurnMash_In_Female, char_script_Human, "ValveTurnMash_In_Female", sq_idx_ValveTurnMash_In_Female) // FUNCTION: SHH 0x10b81520 // FUNCTION: SHH360 0x82e5a268

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_In_Female) // FUNCTION: SHH 0x10b81570 // FUNCTION: SHH360 0x82e57268
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_crankvalve_in";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_In_Female) // FUNCTION: SHH 0x10b815a0 // FUNCTION: SHH360 0x82e57290
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In_Female, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b81660 // FUNCTION: SHH360 0x82e54da8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);
		c.Inventory_FadeDown(-1.0f);

		c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b81680 // FUNCTION: SHH360 0x82e54db0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.IMS_SwitchState("Turn", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b816e0 // FUNCTION: SHH360 0x82e54e18
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In_Female, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b81720 // FUNCTION: SHH360 0x82e54e68
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_In_Female, char_script_Human) // FUNCTION: SHH 0x10b81740 // FUNCTION: SHH360 0x82e54e70


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_In_Female) // FUNCTION: SHH360 0x82e5a2d0



short sq_idx_ValveTurnMash_Rotate_Female;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate_Female, char_script_Human, "ValveTurnMash_Rotate_Female", sq_idx_ValveTurnMash_Rotate_Female) // FUNCTION: SHH 0x10b81770 // FUNCTION: SHH360 0x82e5a320

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate_Female) // FUNCTION: SHH 0x10b817c0 // FUNCTION: SHH360 0x82e57368
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate_Female) // FUNCTION: SHH 0x10b817f0 // FUNCTION: SHH360 0x82e57390

	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate_Female, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b818d0 // FUNCTION: SHH360 0x82e54e78
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.IMS_MeshAnimation("ims_crankvalve_turn", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankB); c.SoundPlay(c.sfxSewer_Door_CrankF, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH 0x10b818f0 // FUNCTION: SHH360 0x82e54e80









	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn2", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b81b80 // FUNCTION: SHH360 0x82e55040


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b81bb0 // FUNCTION: SHH360 0x82e55060


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate_Female, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b81bd0 // FUNCTION: SHH360 0x82e55070
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate_Female, char_script_Human) // FUNCTION: SHH 0x10b81bf0 // FUNCTION: SHH360 0x82e55078


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate_Female) // FUNCTION: SHH360 0x82e5a388



short sq_idx_ValveTurnMash_Rotate2_Female;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate2_Female, char_script_Human, "ValveTurnMash_Rotate2_Female", sq_idx_ValveTurnMash_Rotate2_Female) // FUNCTION: SHH 0x10b81c20 // FUNCTION: SHH360 0x82e5a3d8

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate2_Female) // FUNCTION: SHH 0x10b81c70 // FUNCTION: SHH360 0x82e57480
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate2_Female) // FUNCTION: SHH 0x10b81ca0 // FUNCTION: SHH360 0x82e574a8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2_Female, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b81d80 // FUNCTION: SHH360 0x82e55080
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankB); c.SoundPlay(c.sfxSewer_Door_CrankF, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } } c.IMS_MeshAnimation("ims_crankvalve_turn", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x10b81da0 // FUNCTION: SHH360 0x82e55088




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b82030 // FUNCTION: SHH360 0x82e55248


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn3", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b82050 // FUNCTION: SHH360 0x82e55258


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2_Female, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b82080 // FUNCTION: SHH360 0x82e55278
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate2_Female, char_script_Human) // FUNCTION: SHH 0x10b820a0 // FUNCTION: SHH360 0x82e55280


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate2_Female) // FUNCTION: SHH360 0x82e5a440



short sq_idx_ValveTurnMash_Rotate3_Female;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate3_Female, char_script_Human, "ValveTurnMash_Rotate3_Female", sq_idx_ValveTurnMash_Rotate3_Female) // FUNCTION: SHH 0x10b820d0 // FUNCTION: SHH360 0x82e5a490

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate3_Female) // FUNCTION: SHH 0x10b82120 // FUNCTION: SHH360 0x82e57598
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate3_Female) // FUNCTION: SHH 0x10b82150 // FUNCTION: SHH360 0x82e575c0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3_Female, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b82230 // FUNCTION: SHH360 0x82e55288
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankB); c.SoundPlay(c.sfxSewer_Door_CrankF, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } } c.IMS_MeshAnimation("ims_crankvalve_turn", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x10b82250 // FUNCTION: SHH360 0x82e55290




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b824e0 // FUNCTION: SHH360 0x82e55450


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HoldOpen", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b82500 // FUNCTION: SHH360 0x82e55460


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3_Female, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b82530 // FUNCTION: SHH360 0x82e55480
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate3_Female, char_script_Human) // FUNCTION: SHH 0x10b82550 // FUNCTION: SHH360 0x82e55488


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate3_Female) // FUNCTION: SHH360 0x82e5a4f8



short sq_idx_ValveTurnMash_Hold_Open_Female;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Hold_Open_Female, char_script_Human, "ValveTurnMash_Hold_Open_Female", sq_idx_ValveTurnMash_Hold_Open_Female) // FUNCTION: SHH 0x10b82580 // FUNCTION: SHH360 0x82e5a548

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Hold_Open_Female) // FUNCTION: SHH 0x10b825d0 // FUNCTION: SHH360 0x82e576b0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ims_ell_crankvalve_hold";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Hold_Open_Female) // FUNCTION: SHH 0x10b82620 // FUNCTION: SHH360 0x82e576f0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open_Female, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b826e0 // FUNCTION: SHH360 0x82e55490
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0.0f; c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10b82700 // FUNCTION: SHH360 0x82e55498



	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.tTimeInIMSTimer = 0.0f;) // FUNCTION: SHH 0x10b82750 // FUNCTION: SHH360 0x82e55500



	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open_Female, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b82790 // FUNCTION: SHH360 0x82e55548
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Hold_Open_Female, char_script_Human) // FUNCTION: SHH 0x10b827b0 // FUNCTION: SHH360 0x82e55550
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankF); c.SoundPlay(c.sfxSewer_Door_CrankB, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } } c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurnMash_Out_Early_Female, 0, 10, false); }







SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Hold_Open_Female) // FUNCTION: SHH360 0x82e5a5b0



short sq_idx_ValveTurnMash_Out_Early_Female;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Out_Early_Female, char_script_Human, "ValveTurnMash_Out_Early_Female", sq_idx_ValveTurnMash_Out_Early_Female) // FUNCTION: SHH 0x10b82a50 // FUNCTION: SHH360 0x82e5a600

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Out_Early_Female) // FUNCTION: SHH 0x10b82aa0 // FUNCTION: SHH360 0x82e577c8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_crankvalve_out";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Out_Early_Female) // FUNCTION: SHH 0x10b82ad0 // FUNCTION: SHH360 0x82e577f0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early_Female, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b82bb0 // FUNCTION: SHH360 0x82e556d8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b82bd0 // FUNCTION: SHH360 0x82e556e0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b82c10 // FUNCTION: SHH360 0x82e55708


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early_Female, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b82c40 // FUNCTION: SHH360 0x82e55718
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early_Female, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b82c80 // FUNCTION: SHH360 0x82e55760
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Out_Early_Female, char_script_Human) // FUNCTION: SHH 0x10b82ca0 // FUNCTION: SHH360 0x82e55768

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Out_Early_Female) // FUNCTION: SHH360 0x82e5a668









short sq_idx_IMS_Female_Door_OpenLeft;
SCRIPT_SEQUENCE(seq_IMS_Female_Door_OpenLeft, char_script_Human, "IMS_Female_Door_OpenLeft", sq_idx_IMS_Female_Door_OpenLeft) // FUNCTION: SHH 0x10b82cd0 // FUNCTION: SHH360 0x82e5a6b8

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Door_OpenLeft) // FUNCTION: SHH 0x10b82d20 // FUNCTION: SHH360 0x82e578e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "IMS_ELL_DoorOpenL";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Door_OpenLeft) // FUNCTION: SHH 0x10b82d50 // FUNCTION: SHH360 0x82e57908
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b82e30 // FUNCTION: SHH360 0x82e55770
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b82e50 // FUNCTION: SHH360 0x82e55778

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b82e90 // FUNCTION: SHH360 0x82e557a0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b82eb0 // FUNCTION: SHH360 0x82e557b0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenLeft, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b82ee0 // FUNCTION: SHH360 0x82e557c0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Door_OpenLeft, char_script_Human) // FUNCTION: SHH 0x10b82f00 // FUNCTION: SHH360 0x82e557c8

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Door_OpenLeft) // FUNCTION: SHH360 0x82e5a720



short sq_idx_IMS_Female_Door_OpenRight;
SCRIPT_SEQUENCE(seq_IMS_Female_Door_OpenRight, char_script_Human, "IMS_Female_Door_OpenRight", sq_idx_IMS_Female_Door_OpenRight) // FUNCTION: SHH 0x10b82f30 // FUNCTION: SHH360 0x82e5a770

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Door_OpenRight) // FUNCTION: SHH 0x10b82f80 // FUNCTION: SHH360 0x82e579f8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "IMS_ELL_DoorOpenR";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Door_OpenRight) // FUNCTION: SHH 0x10b82fb0 // FUNCTION: SHH360 0x82e57a20
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b83090 // FUNCTION: SHH360 0x82e557d0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b830b0 // FUNCTION: SHH360 0x82e557d8

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b830f0 // FUNCTION: SHH360 0x82e55800

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83110 // FUNCTION: SHH360 0x82e55810


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Door_OpenRight, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b83140 // FUNCTION: SHH360 0x82e55820
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Door_OpenRight, char_script_Human) // FUNCTION: SHH 0x10b83160 // FUNCTION: SHH360 0x82e55828

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Door_OpenRight) // FUNCTION: SHH360 0x82e5a7d8









short sq_idx_IMS_Female_Vault;
SCRIPT_SEQUENCE(seq_IMS_Female_Vault, char_script_Human, "IMS_Female_Vault", sq_idx_IMS_Female_Vault) // FUNCTION: SHH 0x10b83190 // FUNCTION: SHH360 0x82e5a828

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Vault) // FUNCTION: SHH 0x10b831e0 // FUNCTION: SHH360 0x82e57b10
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_Vault_3ft";
	m_speed = 1.35f;

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Vault) // FUNCTION: SHH 0x10b83230 // FUNCTION: SHH360 0x82e57b50
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Vault, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b83310 // FUNCTION: SHH360 0x82e55830
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Vault, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b83330 // FUNCTION: SHH360 0x82e55838

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Vault, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b83370 // FUNCTION: SHH360 0x82e55860

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Vault, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83390 // FUNCTION: SHH360 0x82e55870


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Vault, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b833c0 // FUNCTION: SHH360 0x82e55880
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Vault, char_script_Human) // FUNCTION: SHH 0x10b833e0 // FUNCTION: SHH360 0x82e55888

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Vault) // FUNCTION: SHH360 0x82e5a890









short sq_idx_IMS_Female_GapJump_SixFeet;
SCRIPT_SEQUENCE(seq_IMS_Female_GapJump_SixFeet, char_script_Human, "IMS_Female_GapJump_SixFeet", sq_idx_IMS_Female_GapJump_SixFeet) // FUNCTION: SHH 0x10b83410 // FUNCTION: SHH360 0x82e5a8e0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_GapJump_SixFeet) // FUNCTION: SHH 0x10b83460 // FUNCTION: SHH360 0x82e57c40
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_Jump_6ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_GapJump_SixFeet) // FUNCTION: SHH 0x10b834a0 // FUNCTION: SHH360 0x82e57c78
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_SixFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b83580 // FUNCTION: SHH360 0x82e55890
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_SixFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b835a0 // FUNCTION: SHH360 0x82e55898

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_SixFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b835e0 // FUNCTION: SHH360 0x82e558c0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_SixFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83600 // FUNCTION: SHH360 0x82e558d0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_SixFeet, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b83630 // FUNCTION: SHH360 0x82e558e0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_GapJump_SixFeet, char_script_Human) // FUNCTION: SHH 0x10b83650 // FUNCTION: SHH360 0x82e558e8

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_GapJump_SixFeet) // FUNCTION: SHH360 0x82e5a948



short sq_idx_IMS_Female_GapJump_TwelveFeet;
SCRIPT_SEQUENCE(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human, "IMS_Female_GapJump_TwelveFeet", sq_idx_IMS_Female_GapJump_TwelveFeet) // FUNCTION: SHH 0x10b83680 // FUNCTION: SHH360 0x82e5a998

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_GapJump_TwelveFeet) // FUNCTION: SHH 0x10b836d0 // FUNCTION: SHH360 0x82e57d68
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Gap_12ft_Jump_success";


SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_GapJump_TwelveFeet) // FUNCTION: SHH 0x10b83710 // FUNCTION: SHH360 0x82e57da0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b837f0 // FUNCTION: SHH360 0x82e558f0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b83810 // FUNCTION: SHH360 0x82e558f8

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b83850 // FUNCTION: SHH360 0x82e55920

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83870 // FUNCTION: SHH360 0x82e55930


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b838a0 // FUNCTION: SHH360 0x82e55940
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_GapJump_TwelveFeet, char_script_Human) // FUNCTION: SHH 0x10b838c0 // FUNCTION: SHH360 0x82e55948

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_GapJump_TwelveFeet) // FUNCTION: SHH360 0x82e5aa00









short sq_idx_IMS_Female_Crouch_FourFeet;
SCRIPT_SEQUENCE(seq_IMS_Female_Crouch_FourFeet, char_script_Human, "IMS_Female_Crouch_FourFeet", sq_idx_IMS_Female_Crouch_FourFeet) // FUNCTION: SHH 0x10b838f0 // FUNCTION: SHH360 0x82e5aa50

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Crouch_FourFeet) // FUNCTION: SHH 0x10b83940 // FUNCTION: SHH360 0x82e57e90
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_Crouch_3ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Crouch_FourFeet) // FUNCTION: SHH 0x10b83980 // FUNCTION: SHH360 0x82e57ec8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Crouch_FourFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b83a60 // FUNCTION: SHH360 0x82e55950
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Crouch_FourFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b83a80 // FUNCTION: SHH360 0x82e55958

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Crouch_FourFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b83ac0 // FUNCTION: SHH360 0x82e55980


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Crouch_FourFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83ae0 // FUNCTION: SHH360 0x82e55990


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Crouch_FourFeet, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b83b10 // FUNCTION: SHH360 0x82e559a0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Crouch_FourFeet, char_script_Human) // FUNCTION: SHH 0x10b83b30 // FUNCTION: SHH360 0x82e559a8

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Crouch_FourFeet) // FUNCTION: SHH360 0x82e5aab8









short sq_idx_IMS_Female_Ledge_4ftUp;
SCRIPT_SEQUENCE(seq_IMS_Female_Ledge_4ftUp, char_script_Human, "IMS_Female_Ledge_4ftUp", sq_idx_IMS_Female_Ledge_4ftUp) // FUNCTION: SHH 0x10b83b60 // FUNCTION: SHH360 0x82e5ab08

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ledge_4ftUp) // FUNCTION: SHH 0x10b83bb0 // FUNCTION: SHH360 0x82e57fb8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_LedgeUp_4ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ledge_4ftUp) // FUNCTION: SHH 0x10b83bf0 // FUNCTION: SHH360 0x82e57ff0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b83cd0 // FUNCTION: SHH360 0x82e559b0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b83cf0 // FUNCTION: SHH360 0x82e559b8

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b83d30 // FUNCTION: SHH360 0x82e559e0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83d50 // FUNCTION: SHH360 0x82e559f0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftUp, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b83d80 // FUNCTION: SHH360 0x82e55a00
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ledge_4ftUp, char_script_Human) // FUNCTION: SHH 0x10b83da0 // FUNCTION: SHH360 0x82e55a08

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ledge_4ftUp) // FUNCTION: SHH360 0x82e5ab70



short sq_idx_IMS_Female_Ledge_4ftDown;
SCRIPT_SEQUENCE(seq_IMS_Female_Ledge_4ftDown, char_script_Human, "IMS_Female_Ledge_4ftDown", sq_idx_IMS_Female_Ledge_4ftDown) // FUNCTION: SHH 0x10b83dd0 // FUNCTION: SHH360 0x82e5abc0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ledge_4ftDown) // FUNCTION: SHH 0x10b83e20 // FUNCTION: SHH360 0x82e580e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_LedgeDown_4ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ledge_4ftDown) // FUNCTION: SHH 0x10b83e60 // FUNCTION: SHH360 0x82e58118
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b83f40 // FUNCTION: SHH360 0x82e55a10
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b83f60 // FUNCTION: SHH360 0x82e55a18

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b83fa0 // FUNCTION: SHH360 0x82e55a40


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b83fc0 // FUNCTION: SHH360 0x82e55a50


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_4ftDown, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b83ff0 // FUNCTION: SHH360 0x82e55a60
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ledge_4ftDown, char_script_Human) // FUNCTION: SHH 0x10b84010 // FUNCTION: SHH360 0x82e55a68

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ledge_4ftDown) // FUNCTION: SHH360 0x82e5ac28




short sq_idx_IMS_Female_Ledge_8ftUp;
SCRIPT_SEQUENCE(seq_IMS_Female_Ledge_8ftUp, char_script_Human, "IMS_Female_Ledge_8ftUp", sq_idx_IMS_Female_Ledge_8ftUp) // FUNCTION: SHH 0x10b84040 // FUNCTION: SHH360 0x82e5ac78

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ledge_8ftUp) // FUNCTION: SHH 0x10b84090 // FUNCTION: SHH360 0x82e58208
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_LedgeUp_8ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ledge_8ftUp) // FUNCTION: SHH 0x10b840d0 // FUNCTION: SHH360 0x82e58240
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b841b0 // FUNCTION: SHH360 0x82e55a70
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b841d0 // FUNCTION: SHH360 0x82e55a78

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b84210 // FUNCTION: SHH360 0x82e55aa0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b84230 // FUNCTION: SHH360 0x82e55ab0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftUp, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b84260 // FUNCTION: SHH360 0x82e55ac0
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ledge_8ftUp, char_script_Human) // FUNCTION: SHH 0x10b84280 // FUNCTION: SHH360 0x82e55ac8

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ledge_8ftUp) // FUNCTION: SHH360 0x82e5ace0



short sq_idx_IMS_Female_Ledge_8ftDown;
SCRIPT_SEQUENCE(seq_IMS_Female_Ledge_8ftDown, char_script_Human, "IMS_Female_Ledge_8ftDown", sq_idx_IMS_Female_Ledge_8ftDown) // FUNCTION: SHH 0x10b842b0 // FUNCTION: SHH360 0x82e5ad30

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ledge_8ftDown) // FUNCTION: SHH 0x10b84300 // FUNCTION: SHH360 0x82e58330
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ELL_LedgeDown_8ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ledge_8ftDown) // FUNCTION: SHH 0x10b84340 // FUNCTION: SHH360 0x82e58368
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b84420 // FUNCTION: SHH360 0x82e55ad0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b84440 // FUNCTION: SHH360 0x82e55ad8

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b84480 // FUNCTION: SHH360 0x82e55b00

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b844a0 // FUNCTION: SHH360 0x82e55b10


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_8ftDown, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b844d0 // FUNCTION: SHH360 0x82e55b20
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ledge_8ftDown, char_script_Human) // FUNCTION: SHH 0x10b844f0 // FUNCTION: SHH360 0x82e55b28

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ledge_8ftDown) // FUNCTION: SHH360 0x82e5ad98




short sq_idx_IMS_Female_Ledge_12ftDown;
SCRIPT_SEQUENCE(seq_IMS_Female_Ledge_12ftDown, char_script_Human, "IMS_Female_Ledge_12ftDown", sq_idx_IMS_Female_Ledge_12ftDown) // FUNCTION: SHH 0x10b84520 // FUNCTION: SHH360 0x82e5ade8

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ledge_12ftDown) // FUNCTION: SHH 0x10b84570 // FUNCTION: SHH360 0x82e58458
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "ims_ell_ledgedown_12ft";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ledge_12ftDown) // FUNCTION: SHH 0x10b845b0 // FUNCTION: SHH360 0x82e58490
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_12ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b84690 // FUNCTION: SHH360 0x82e55b30
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b846b0 // FUNCTION: SHH360 0x82e55b38

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b846f0 // FUNCTION: SHH360 0x82e55b60


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b84710 // FUNCTION: SHH360 0x82e55b70


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ledge_12ftDown, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b84740 // FUNCTION: SHH360 0x82e55b80
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ledge_12ftDown, char_script_Human) // FUNCTION: SHH 0x10b84760 // FUNCTION: SHH360 0x82e55b88

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ledge_12ftDown) // FUNCTION: SHH360 0x82e5ae50








short sq_idx_IMS_Female_Ladder_12ftUp;
SCRIPT_SEQUENCE(seq_IMS_Female_Ladder_12ftUp, char_script_Human, "IMS_Female_Ladder_12ftUp", sq_idx_IMS_Female_Ladder_12ftUp) // FUNCTION: SHH 0x10b84790 // FUNCTION: SHH360 0x82e5aea0

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ladder_12ftUp) // FUNCTION: SHH 0x10b847e0 // FUNCTION: SHH360 0x82e58580
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ELL_Ladder_12ft_ClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ladder_12ftUp) // FUNCTION: SHH 0x10b84820 // FUNCTION: SHH360 0x82e585b8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b84900 // FUNCTION: SHH360 0x82e55b90
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b84920 // FUNCTION: SHH360 0x82e55b98

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b84960 // FUNCTION: SHH360 0x82e55bc0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b84980 // FUNCTION: SHH360 0x82e55bd0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftUp, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b849b0 // FUNCTION: SHH360 0x82e55be0

SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ladder_12ftUp, char_script_Human) // FUNCTION: SHH 0x10b849e0 // FUNCTION: SHH360 0x82e55bf0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ladder_12ftUp) // FUNCTION: SHH360 0x82e5af08



short sq_idx_IMS_Female_Ladder_12ftDown;
SCRIPT_SEQUENCE(seq_IMS_Female_Ladder_12ftDown, char_script_Human, "IMS_Female_Ladder_12ftDown", sq_idx_IMS_Female_Ladder_12ftDown) // FUNCTION: SHH 0x10b84a10 // FUNCTION: SHH360 0x82e5af58

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ladder_12ftDown) // FUNCTION: SHH 0x10b84a60 // FUNCTION: SHH360 0x82e586a8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ELL_Ladder_12ft_ClimbDown";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ladder_12ftDown) // FUNCTION: SHH 0x10b84aa0 // FUNCTION: SHH360 0x82e586e0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b84b80 // FUNCTION: SHH360 0x82e55bf8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b84ba0 // FUNCTION: SHH360 0x82e55c00

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b84be0 // FUNCTION: SHH360 0x82e55c28

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b84c00 // FUNCTION: SHH360 0x82e55c38


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_12ftDown, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b84c30 // FUNCTION: SHH360 0x82e55c48

SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ladder_12ftDown, char_script_Human) // FUNCTION: SHH 0x10b84c60 // FUNCTION: SHH360 0x82e55c58

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ladder_12ftDown) // FUNCTION: SHH360 0x82e5afc0




short sq_idx_IMS_Female_Ladder_20ftUp;
SCRIPT_SEQUENCE(seq_IMS_Female_Ladder_20ftUp, char_script_Human, "IMS_Female_Ladder_20ftUp", sq_idx_IMS_Female_Ladder_20ftUp) // FUNCTION: SHH 0x10b84c90 // FUNCTION: SHH360 0x82e5b010

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ladder_20ftUp) // FUNCTION: SHH 0x10b84ce0 // FUNCTION: SHH360 0x82e587d0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ELL_Ladder_20ft_ClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ladder_20ftUp) // FUNCTION: SHH 0x10b84d20 // FUNCTION: SHH360 0x82e58808
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b84e00 // FUNCTION: SHH360 0x82e55c60
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b84e20 // FUNCTION: SHH360 0x82e55c68

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b84e60 // FUNCTION: SHH360 0x82e55c90

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b84e80 // FUNCTION: SHH360 0x82e55ca0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftUp, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b84eb0 // FUNCTION: SHH360 0x82e55cb0

SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ladder_20ftUp, char_script_Human) // FUNCTION: SHH 0x10b84ee0 // FUNCTION: SHH360 0x82e55cc0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ladder_20ftUp) // FUNCTION: SHH360 0x82e5b078



short sq_idx_IMS_Female_Ladder_20ftDown;
SCRIPT_SEQUENCE(seq_IMS_Female_Ladder_20ftDown, char_script_Human, "IMS_Female_Ladder_20ftDown", sq_idx_IMS_Female_Ladder_20ftDown) // FUNCTION: SHH 0x10b84f10 // FUNCTION: SHH360 0x82e5b0c8

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_Ladder_20ftDown) // FUNCTION: SHH 0x10b84f60 // FUNCTION: SHH360 0x82e588f8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ELL_Ladder_20ft_ClimbDown";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_Ladder_20ftDown) // FUNCTION: SHH 0x10b84fa0 // FUNCTION: SHH360 0x82e58930
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b85080 // FUNCTION: SHH360 0x82e55cc8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b850a0 // FUNCTION: SHH360 0x82e55cd0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b850e0 // FUNCTION: SHH360 0x82e55cf8

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b85100 // FUNCTION: SHH360 0x82e55d08


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_Ladder_20ftDown, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b85130 // FUNCTION: SHH360 0x82e55d18

SCRIPT_SEQUENCE_TICK(seq_IMS_Female_Ladder_20ftDown, char_script_Human) // FUNCTION: SHH 0x10b85160 // FUNCTION: SHH360 0x82e55d28

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_Ladder_20ftDown) // FUNCTION: SHH360 0x82e5b130









short sq_idx_IMS_Female_SqueezeThrough_Short;
SCRIPT_SEQUENCE(seq_IMS_Female_SqueezeThrough_Short, char_script_Human, "IMS_Female_SqueezeThrough_Short", sq_idx_IMS_Female_SqueezeThrough_Short) // FUNCTION: SHH 0x10b85190 // FUNCTION: SHH360 0x82e5b180

SCRIPT_SEQUENCE_INIT(seq_IMS_Female_SqueezeThrough_Short) // FUNCTION: SHH 0x10b851e0 // FUNCTION: SHH360 0x82e58a20
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ELL_Squeeze_Through_Short";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Female_SqueezeThrough_Short) // FUNCTION: SHH 0x10b85220 // FUNCTION: SHH360 0x82e58a58
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_SqueezeThrough_Short, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b85300 // FUNCTION: SHH360 0x82e55d30
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_SqueezeThrough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b85320 // FUNCTION: SHH360 0x82e55d38

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_SqueezeThrough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b85360 // FUNCTION: SHH360 0x82e55d60

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_SqueezeThrough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b85380 // FUNCTION: SHH360 0x82e55d70


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Female_SqueezeThrough_Short, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b853b0 // FUNCTION: SHH360 0x82e55d80
SCRIPT_SEQUENCE_TICK(seq_IMS_Female_SqueezeThrough_Short, char_script_Human) // FUNCTION: SHH 0x10b853d0 // FUNCTION: SHH360 0x82e55d88

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Female_SqueezeThrough_Short) // FUNCTION: SHH360 0x82e5b1e8




























short sq_idx_IMS_Elle_Car_Panicked;
SCRIPT_SEQUENCE(seq_IMS_Elle_Car_Panicked, char_script_Human, "IMS_Elle_Car_Panicked", sq_idx_IMS_Elle_Car_Panicked) // FUNCTION: SHH 0x10b85400 // FUNCTION: SHH360 0x82e5b238

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Car_Panicked) // FUNCTION: SHH 0x10b85450 // FUNCTION: SHH360 0x82e58b48
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_policecar_idle_paniced";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Car_Panicked) // FUNCTION: SHH 0x10b85480 // FUNCTION: SHH360 0x82e58b70
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Panicked, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b85560 // FUNCTION: SHH360 0x82e55d90
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Panicked, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b85580 // FUNCTION: SHH360 0x82e55d98

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Panicked, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b855c0 // FUNCTION: SHH360 0x82e55dc0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Panicked, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Scared", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b855e0 // FUNCTION: SHH360 0x82e55dd0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Panicked, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b85610 // FUNCTION: SHH360 0x82e55df0
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Car_Panicked, char_script_Human) // FUNCTION: SHH 0x10b85630 // FUNCTION: SHH360 0x82e55df8

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Car_Panicked) // FUNCTION: SHH360 0x82e5b2a0



short sq_idx_IMS_Elle_Car_Scared;
SCRIPT_SEQUENCE(seq_IMS_Elle_Car_Scared, char_script_Human, "IMS_Elle_Car_Scared", sq_idx_IMS_Elle_Car_Scared) // FUNCTION: SHH 0x10b85660 // FUNCTION: SHH360 0x82e5b2f0

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Car_Scared) // FUNCTION: SHH 0x10b856b0 // FUNCTION: SHH360 0x82e58c60
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_policecar_idle_scared";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Car_Scared) // FUNCTION: SHH 0x10b856e0 // FUNCTION: SHH360 0x82e58c88
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Scared, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b857c0 // FUNCTION: SHH360 0x82e55e00
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Scared, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b857e0 // FUNCTION: SHH360 0x82e55e08

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Scared, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b85820 // FUNCTION: SHH360 0x82e55e30

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Scared, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Panicked", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b85840 // FUNCTION: SHH360 0x82e55e40


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Scared, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b85870 // FUNCTION: SHH360 0x82e55e60
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Car_Scared, char_script_Human) // FUNCTION: SHH 0x10b85890 // FUNCTION: SHH360 0x82e55e68

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Car_Scared) // FUNCTION: SHH360 0x82e5b358



short sq_idx_IMS_Elle_Car_Wave;
SCRIPT_SEQUENCE(seq_IMS_Elle_Car_Wave, char_script_Human, "IMS_Elle_Car_Wave", sq_idx_IMS_Elle_Car_Wave) // FUNCTION: SHH 0x10b858c0 // FUNCTION: SHH360 0x82e5b3a8

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Car_Wave) // FUNCTION: SHH 0x10b85910 // FUNCTION: SHH360 0x82e58d78
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_policecar_wave";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Car_Wave) // FUNCTION: SHH 0x10b85940 // FUNCTION: SHH360 0x82e58da0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Wave, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b85a20 // FUNCTION: SHH360 0x82e55e70
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Wave, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b85a40 // FUNCTION: SHH360 0x82e55e78

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Wave, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b85a80 // FUNCTION: SHH360 0x82e55ea0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Wave, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Scared", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b85aa0 // FUNCTION: SHH360 0x82e55eb0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_Wave, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b85ad0 // FUNCTION: SHH360 0x82e55ed0
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Car_Wave, char_script_Human) // FUNCTION: SHH 0x10b85af0 // FUNCTION: SHH360 0x82e55ed8

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Car_Wave) // FUNCTION: SHH360 0x82e5b410



short sq_idx_IMS_Elle_Chair_Idle;
SCRIPT_SEQUENCE(seq_IMS_Elle_Chair_Idle, char_script_Human, "IMS_Elle_Chair_Idle", sq_idx_IMS_Elle_Chair_Idle) // FUNCTION: SHH 0x10b85b20 // FUNCTION: SHH360 0x82e5b460

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Chair_Idle) // FUNCTION: SHH 0x10b85b70 // FUNCTION: SHH360 0x82e58e90
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ga_ell_torturechair_idle";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Chair_Idle) // FUNCTION: SHH 0x10b85ba0 // FUNCTION: SHH360 0x82e58eb8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b85c80 // FUNCTION: SHH360 0x82e55ee0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b85ca0 // FUNCTION: SHH360 0x82e55ee8

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b85ce0 // FUNCTION: SHH360 0x82e55f10

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Thrash", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b85d00 // FUNCTION: SHH360 0x82e55f20



	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b85d30 // FUNCTION: SHH360 0x82e55f40
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Chair_Idle, char_script_Human) // FUNCTION: SHH 0x10b85d50 // FUNCTION: SHH360 0x82e55f48

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Chair_Idle) // FUNCTION: SHH360 0x82e5b4c8



short sq_idx_IMS_Elle_Chair_Thrash;
SCRIPT_SEQUENCE(seq_IMS_Elle_Chair_Thrash, char_script_Human, "IMS_Elle_Chair_Thrash", sq_idx_IMS_Elle_Chair_Thrash) // FUNCTION: SHH 0x10b85d80 // FUNCTION: SHH360 0x82e5b518

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Chair_Thrash) // FUNCTION: SHH 0x10b85dd0 // FUNCTION: SHH360 0x82e58fa8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ga_ell_torturechair_thrash";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Chair_Thrash) // FUNCTION: SHH 0x10b85e00 // FUNCTION: SHH360 0x82e58fd0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Thrash, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b85ee0 // FUNCTION: SHH360 0x82e55f50
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Thrash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b85f00 // FUNCTION: SHH360 0x82e55f58

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Thrash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b85f40 // FUNCTION: SHH360 0x82e55f80

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Thrash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Squirm", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b85f60 // FUNCTION: SHH360 0x82e55f90


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Thrash, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b85f90 // FUNCTION: SHH360 0x82e55fb0
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Chair_Thrash, char_script_Human) // FUNCTION: SHH 0x10b85fb0 // FUNCTION: SHH360 0x82e55fb8

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Chair_Thrash) // FUNCTION: SHH360 0x82e5b580



short sq_idx_IMS_Elle_Chair_Squirm;
SCRIPT_SEQUENCE(seq_IMS_Elle_Chair_Squirm, char_script_Human, "IMS_Elle_Chair_Squirm", sq_idx_IMS_Elle_Chair_Squirm) // FUNCTION: SHH 0x10b85fe0 // FUNCTION: SHH360 0x82e5b5d0

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Chair_Squirm) // FUNCTION: SHH 0x10b86030 // FUNCTION: SHH360 0x82e590c0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ga_ell_torturechair_squirm";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Chair_Squirm) // FUNCTION: SHH 0x10b86060 // FUNCTION: SHH360 0x82e590e8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Squirm, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b86140 // FUNCTION: SHH360 0x82e55fc0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Squirm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b86160 // FUNCTION: SHH360 0x82e55fc8

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Squirm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b861a0 // FUNCTION: SHH360 0x82e55ff0

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Squirm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Headshake", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b861c0 // FUNCTION: SHH360 0x82e56000


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_Squirm, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b861f0 // FUNCTION: SHH360 0x82e56020
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Chair_Squirm, char_script_Human) // FUNCTION: SHH 0x10b86210 // FUNCTION: SHH360 0x82e56028

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Chair_Squirm) // FUNCTION: SHH360 0x82e5b638



short sq_idx_IMS_Elle_Chair_HeadShake;
SCRIPT_SEQUENCE(seq_IMS_Elle_Chair_HeadShake, char_script_Human, "IMS_Elle_Chair_HeadShake", sq_idx_IMS_Elle_Chair_HeadShake) // FUNCTION: SHH 0x10b86240 // FUNCTION: SHH360 0x82e5b688

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Chair_HeadShake) // FUNCTION: SHH 0x10b86290 // FUNCTION: SHH360 0x82e591d8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ga_ell_torturechair_headshake";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Chair_HeadShake) // FUNCTION: SHH 0x10b862c0 // FUNCTION: SHH360 0x82e59200
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_HeadShake, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b863a0 // FUNCTION: SHH360 0x82e56030
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_HeadShake, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b863c0 // FUNCTION: SHH360 0x82e56038

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_HeadShake, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b86400 // FUNCTION: SHH360 0x82e56060

#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_HeadShake, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Thrash", "attachmentPoint1", false);) // FUNCTION: SHH360 0x82e56070
#else
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_HeadShake, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b86420
#endif
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Chair_HeadShake, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b86450 // FUNCTION: SHH360 0x82e56090
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Chair_HeadShake, char_script_Human) // FUNCTION: SHH 0x10b86470 // FUNCTION: SHH360 0x82e56098
SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Chair_HeadShake) // FUNCTION: SHH360 0x82e5b6f0
#ifdef _XBOX

short sq_idx_IMS_Elle_AdmireSaw1_GA;
SCRIPT_SEQUENCE(seq_IMS_Elle_AdmireSaw1_GA, char_script_Human, "IMS_Elle_AdmireSaw1_GA", sq_idx_IMS_Elle_AdmireSaw1_GA) // FUNCTION: SHH360 0x82e5b740

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_AdmireSaw1_GA) // FUNCTION: SHH360 0x82e592f0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_ELL_TortureChair_AdmireSaw1";
SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_AdmireSaw1_GA) // FUNCTION: SHH360 0x82e59328
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw1_GA, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH360 0x82e560a0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw1_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);
		c.Grapple_Grab(true, false, false);
		c.Target_Trans("IMS_Elle_AdmireSaw1_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH360 0x82e560a8

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw1_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("AdmireSaw2", "attachmentPoint1", false);) // FUNCTION: SHH360 0x82e56148


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw1_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH360 0x82e56168


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw1_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82e56178

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_AdmireSaw1_GA, char_script_Human) // FUNCTION: SHH360 0x82e56180

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_AdmireSaw1_GA) // FUNCTION: SHH360 0x82e5b7a8



short sq_idx_IMS_Elle_AdmireSaw2_GA;
SCRIPT_SEQUENCE(seq_IMS_Elle_AdmireSaw2_GA, char_script_Human, "IMS_Elle_AdmireSaw2_GA", sq_idx_IMS_Elle_AdmireSaw2_GA) // FUNCTION: SHH360 0x82e5b7f8

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_AdmireSaw2_GA) // FUNCTION: SHH360 0x82e59418
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_ELL_TortureChair_AdmireSaw2";
SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_AdmireSaw2_GA) // FUNCTION: SHH360 0x82e59450
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw2_GA, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH360 0x82e56188
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw2_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);
		c.Grapple_Grab(true, false, false);
		c.Target_Trans("IMS_Elle_AdmireSaw2_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH360 0x82e56190

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw2_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Taunt1", "attachmentPoint1", false);) // FUNCTION: SHH360 0x82e56230


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw2_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH360 0x82e56250


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw2_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82e56260

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_AdmireSaw2_GA, char_script_Human) // FUNCTION: SHH360 0x82e56268

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_AdmireSaw2_GA) // FUNCTION: SHH360 0x82e5b860



short sq_idx_IMS_Elle_Taunt1_GA;
SCRIPT_SEQUENCE(seq_IMS_Elle_Taunt1_GA, char_script_Human, "IMS_Elle_Taunt1_GA", sq_idx_IMS_Elle_Taunt1_GA) // FUNCTION: SHH360 0x82e5b8b0

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Taunt1_GA) // FUNCTION: SHH360 0x82e59540
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_ELL_TortureChair_Taunt1";
SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Taunt1_GA) // FUNCTION: SHH360 0x82e59578
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt1_GA, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH360 0x82e56270
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt1_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);
		c.Grapple_Grab(true, false, false);
		c.Target_Trans("IMS_Elle_Taunt1_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH360 0x82e56278

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt1_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Taunt2", "attachmentPoint1", false);) // FUNCTION: SHH360 0x82e56318


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt1_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH360 0x82e56338


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt1_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82e56348

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Taunt1_GA, char_script_Human) // FUNCTION: SHH360 0x82e56350

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Taunt1_GA) // FUNCTION: SHH360 0x82e5b918



short sq_idx_IMS_Elle_Taunt2_GA;
SCRIPT_SEQUENCE(seq_IMS_Elle_Taunt2_GA, char_script_Human, "IMS_Elle_Taunt2_GA", sq_idx_IMS_Elle_Taunt2_GA) // FUNCTION: SHH360 0x82e5b968

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Taunt2_GA) // FUNCTION: SHH360 0x82e59668
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_ELL_TortureChair_Taunt2";
SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Taunt2_GA) // FUNCTION: SHH360 0x82e596a0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt2_GA, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH360 0x82e56358
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt2_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);
		c.Grapple_Grab(true, false, false);
		c.Target_Trans("IMS_Elle_Taunt2_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH360 0x82e56360

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt2_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Taunt3", "attachmentPoint1", false);) // FUNCTION: SHH360 0x82e56400


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt2_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH360 0x82e56420


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt2_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82e56430

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Taunt2_GA, char_script_Human) // FUNCTION: SHH360 0x82e56438

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Taunt2_GA) // FUNCTION: SHH360 0x82e5b9d0



short sq_idx_IMS_Elle_Taunt3_GA;
SCRIPT_SEQUENCE(seq_IMS_Elle_Taunt3_GA, char_script_Human, "IMS_Elle_Taunt3_GA", sq_idx_IMS_Elle_Taunt3_GA) // FUNCTION: SHH360 0x82e5ba20

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Taunt3_GA) // FUNCTION: SHH360 0x82e59790
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_ELL_TortureChair_Taunt3";
SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Taunt3_GA) // FUNCTION: SHH360 0x82e597c8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt3_GA, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH360 0x82e56440
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt3_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);
		c.Grapple_Grab(true, false, false);
		c.Target_Trans("IMS_Elle_Taunt3_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH360 0x82e56448

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt3_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Facegrab", "attachmentPoint1", false);) // FUNCTION: SHH360 0x82e564e8


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt3_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH360 0x82e56508


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt3_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82e56518

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Taunt3_GA, char_script_Human) // FUNCTION: SHH360 0x82e56520

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Taunt3_GA) // FUNCTION: SHH360 0x82e5ba88



short sq_idx_IMS_Elle_Facegrab_GA;
SCRIPT_SEQUENCE(seq_IMS_Elle_Facegrab_GA, char_script_Human, "IMS_Elle_Facegrab_GA", sq_idx_IMS_Elle_Facegrab_GA) // FUNCTION: SHH360 0x82e5bad8

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Facegrab_GA) // FUNCTION: SHH360 0x82e598b8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_ELL_TortureChair_FaceGrab";
SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Facegrab_GA) // FUNCTION: SHH360 0x82e598f0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Facegrab_GA, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH360 0x82e56528
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Facegrab_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);
		c.Grapple_Grab(true, false, false);
		c.Target_Trans("IMS_Elle_Facegrab_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH360 0x82e56530

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Facegrab_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Finisher", "attachmentPoint1", false);) // FUNCTION: SHH360 0x82e565d0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Facegrab_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH360 0x82e565f0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Facegrab_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82e56600

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Facegrab_GA, char_script_Human) // FUNCTION: SHH360 0x82e56608

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Facegrab_GA) // FUNCTION: SHH360 0x82e5bb40



short sq_idx_IMS_Elle_Finisher_GA;
SCRIPT_SEQUENCE(seq_IMS_Elle_Finisher_GA, char_script_Human, "IMS_Elle_Finisher_GA", sq_idx_IMS_Elle_Finisher_GA) // FUNCTION: SHH360 0x82e5bb90

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Finisher_GA) // FUNCTION: SHH360 0x82e599e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_ELL_TortureChair_Finisher";
SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Finisher_GA) // FUNCTION: SHH360 0x82e59a18
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Finisher_GA, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH360 0x82e56610
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Finisher_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);
		c.Grapple_Grab(true, false, false);
		c.Target_Trans("IMS_Elle_Finisher_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH360 0x82e56618

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Finisher_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH360 0x82e566b8


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Finisher_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH360 0x82e566c0


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Finisher_GA, char_script_Human, TFrameRangeCondition condition(0, 698, -1), ) // FUNCTION: SHH360 0x82e566d0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Finisher_GA, char_script_Human, TFrameRangeCondition condition(699, 699, 0), c.Grapple_Release();) // FUNCTION: SHH360 0x82e566d8

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Finisher_GA, char_script_Human, TFrameRangeCondition condition(700, 700, 0), ) // FUNCTION: SHH360 0x82e566e0

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Finisher_GA, char_script_Human) // FUNCTION: SHH360 0x82e566e8

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Finisher_GA) // FUNCTION: SHH360 0x82e5bbf8
#endif

// FUNCTION: SHH360 0x831dd550 static ??__Eseq_IMS_Female_Idle_inst@seq_IMS_Female_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dd5c8 static ??__Eseq_IMS_Female_ValveTurn_In_inst@seq_IMS_Female_ValveTurn_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dd640 static ??__Eseq_IMS_Female_ValveTurn_Idle_inst@seq_IMS_Female_ValveTurn_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dd6b8 static ??__Eseq_IMS_Female_ValveTurn_Rotate_inst@seq_IMS_Female_ValveTurn_Rotate_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dd730 static ??__Eseq_IMS_Female_ValveTurn_HandSwitch1_inst@seq_IMS_Female_ValveTurn_HandSwitch1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dd7a8 static ??__Eseq_IMS_Female_ValveTurn_Rotate2_inst@seq_IMS_Female_ValveTurn_Rotate2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dd820 static ??__Eseq_IMS_Female_ValveTurn_HandSwitch2_inst@seq_IMS_Female_ValveTurn_HandSwitch2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dd898 static ??__Eseq_IMS_Female_ValveTurn_Rotate3_inst@seq_IMS_Female_ValveTurn_Rotate3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dd910 static ??__Eseq_IMS_Female_ValveTurn_Hold_Open_inst@seq_IMS_Female_ValveTurn_Hold_Open_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dd988 static ??__Eseq_IMS_Female_ValveTurn_Out_inst@seq_IMS_Female_ValveTurn_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dda00 static ??__Eseq_ValveTurnMash_In_Female_inst@seq_ValveTurnMash_In_Female_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dda78 static ??__Eseq_ValveTurnMash_Rotate_Female_inst@seq_ValveTurnMash_Rotate_Female_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ddaf0 static ??__Eseq_ValveTurnMash_Rotate2_Female_inst@seq_ValveTurnMash_Rotate2_Female_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ddb68 static ??__Eseq_ValveTurnMash_Rotate3_Female_inst@seq_ValveTurnMash_Rotate3_Female_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ddbe0 static ??__Eseq_ValveTurnMash_Hold_Open_Female_inst@seq_ValveTurnMash_Hold_Open_Female_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ddc58 static ??__Eseq_ValveTurnMash_Out_Early_Female_inst@seq_ValveTurnMash_Out_Early_Female_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ddcd0 static ??__Eseq_IMS_Female_Door_OpenLeft_inst@seq_IMS_Female_Door_OpenLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ddd48 static ??__Eseq_IMS_Female_Door_OpenRight_inst@seq_IMS_Female_Door_OpenRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dddc0 static ??__Eseq_IMS_Female_Vault_inst@seq_IMS_Female_Vault_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dde38 static ??__Eseq_IMS_Female_GapJump_SixFeet_inst@seq_IMS_Female_GapJump_SixFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ddeb0 static ??__Eseq_IMS_Female_GapJump_TwelveFeet_inst@seq_IMS_Female_GapJump_TwelveFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ddf28 static ??__Eseq_IMS_Female_Crouch_FourFeet_inst@seq_IMS_Female_Crouch_FourFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ddfa0 static ??__Eseq_IMS_Female_Ledge_4ftUp_inst@seq_IMS_Female_Ledge_4ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de018 static ??__Eseq_IMS_Female_Ledge_4ftDown_inst@seq_IMS_Female_Ledge_4ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de090 static ??__Eseq_IMS_Female_Ledge_8ftUp_inst@seq_IMS_Female_Ledge_8ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de108 static ??__Eseq_IMS_Female_Ledge_8ftDown_inst@seq_IMS_Female_Ledge_8ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de180 static ??__Eseq_IMS_Female_Ledge_12ftDown_inst@seq_IMS_Female_Ledge_12ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de1f8 static ??__Eseq_IMS_Female_Ladder_12ftUp_inst@seq_IMS_Female_Ladder_12ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de270 static ??__Eseq_IMS_Female_Ladder_12ftDown_inst@seq_IMS_Female_Ladder_12ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de2e8 static ??__Eseq_IMS_Female_Ladder_20ftUp_inst@seq_IMS_Female_Ladder_20ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de360 static ??__Eseq_IMS_Female_Ladder_20ftDown_inst@seq_IMS_Female_Ladder_20ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de3d8 static ??__Eseq_IMS_Female_SqueezeThrough_Short_inst@seq_IMS_Female_SqueezeThrough_Short_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de450 static ??__Eseq_IMS_Elle_Car_Panicked_inst@seq_IMS_Elle_Car_Panicked_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de4c8 static ??__Eseq_IMS_Elle_Car_Scared_inst@seq_IMS_Elle_Car_Scared_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de540 static ??__Eseq_IMS_Elle_Car_Wave_inst@seq_IMS_Elle_Car_Wave_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de5b8 static ??__Eseq_IMS_Elle_Chair_Idle_inst@seq_IMS_Elle_Chair_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de630 static ??__Eseq_IMS_Elle_Chair_Thrash_inst@seq_IMS_Elle_Chair_Thrash_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de6a8 static ??__Eseq_IMS_Elle_Chair_Squirm_inst@seq_IMS_Elle_Chair_Squirm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de720 static ??__Eseq_IMS_Elle_Chair_HeadShake_inst@seq_IMS_Elle_Chair_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de798 static ??__Eseq_IMS_Elle_AdmireSaw1_GA_inst@seq_IMS_Elle_AdmireSaw1_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de810 static ??__Eseq_IMS_Elle_AdmireSaw2_GA_inst@seq_IMS_Elle_AdmireSaw2_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de888 static ??__Eseq_IMS_Elle_Taunt1_GA_inst@seq_IMS_Elle_Taunt1_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de900 static ??__Eseq_IMS_Elle_Taunt2_GA_inst@seq_IMS_Elle_Taunt2_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de978 static ??__Eseq_IMS_Elle_Taunt3_GA_inst@seq_IMS_Elle_Taunt3_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831de9f0 static ??__Eseq_IMS_Elle_Facegrab_GA_inst@seq_IMS_Elle_Facegrab_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dea68 static ??__Eseq_IMS_Elle_Finisher_GA_inst@seq_IMS_Elle_Finisher_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ebd0 static ??__Fseq_IMS_Female_Idle_inst@seq_IMS_Female_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ec28 static ??__Fseq_IMS_Female_ValveTurn_In_inst@seq_IMS_Female_ValveTurn_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ec80 static ??__Fseq_IMS_Female_ValveTurn_Idle_inst@seq_IMS_Female_ValveTurn_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ecd8 static ??__Fseq_IMS_Female_ValveTurn_Rotate_inst@seq_IMS_Female_ValveTurn_Rotate_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ed30 static ??__Fseq_IMS_Female_ValveTurn_HandSwitch1_inst@seq_IMS_Female_ValveTurn_HandSwitch1_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ed88 static ??__Fseq_IMS_Female_ValveTurn_Rotate2_inst@seq_IMS_Female_ValveTurn_Rotate2_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ede0 static ??__Fseq_IMS_Female_ValveTurn_HandSwitch2_inst@seq_IMS_Female_ValveTurn_HandSwitch2_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ee38 static ??__Fseq_IMS_Female_ValveTurn_Rotate3_inst@seq_IMS_Female_ValveTurn_Rotate3_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ee90 static ??__Fseq_IMS_Female_ValveTurn_Hold_Open_inst@seq_IMS_Female_ValveTurn_Hold_Open_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330eee8 static ??__Fseq_IMS_Female_ValveTurn_Out_inst@seq_IMS_Female_ValveTurn_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ef40 static ??__Fseq_ValveTurnMash_In_Female_inst@seq_ValveTurnMash_In_Female_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ef98 static ??__Fseq_ValveTurnMash_Rotate_Female_inst@seq_ValveTurnMash_Rotate_Female_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330eff0 static ??__Fseq_ValveTurnMash_Rotate2_Female_inst@seq_ValveTurnMash_Rotate2_Female_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f048 static ??__Fseq_ValveTurnMash_Rotate3_Female_inst@seq_ValveTurnMash_Rotate3_Female_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f0a0 static ??__Fseq_ValveTurnMash_Hold_Open_Female_inst@seq_ValveTurnMash_Hold_Open_Female_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f0f8 static ??__Fseq_ValveTurnMash_Out_Early_Female_inst@seq_ValveTurnMash_Out_Early_Female_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f150 static ??__Fseq_IMS_Female_Door_OpenLeft_inst@seq_IMS_Female_Door_OpenLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f1a8 static ??__Fseq_IMS_Female_Door_OpenRight_inst@seq_IMS_Female_Door_OpenRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f200 static ??__Fseq_IMS_Female_Vault_inst@seq_IMS_Female_Vault_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f258 static ??__Fseq_IMS_Female_GapJump_SixFeet_inst@seq_IMS_Female_GapJump_SixFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f2b0 static ??__Fseq_IMS_Female_GapJump_TwelveFeet_inst@seq_IMS_Female_GapJump_TwelveFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f308 static ??__Fseq_IMS_Female_Crouch_FourFeet_inst@seq_IMS_Female_Crouch_FourFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f360 static ??__Fseq_IMS_Female_Ledge_4ftUp_inst@seq_IMS_Female_Ledge_4ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f3b8 static ??__Fseq_IMS_Female_Ledge_4ftDown_inst@seq_IMS_Female_Ledge_4ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f410 static ??__Fseq_IMS_Female_Ledge_8ftUp_inst@seq_IMS_Female_Ledge_8ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f468 static ??__Fseq_IMS_Female_Ledge_8ftDown_inst@seq_IMS_Female_Ledge_8ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f4c0 static ??__Fseq_IMS_Female_Ledge_12ftDown_inst@seq_IMS_Female_Ledge_12ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f518 static ??__Fseq_IMS_Female_Ladder_12ftUp_inst@seq_IMS_Female_Ladder_12ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f570 static ??__Fseq_IMS_Female_Ladder_12ftDown_inst@seq_IMS_Female_Ladder_12ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f5c8 static ??__Fseq_IMS_Female_Ladder_20ftUp_inst@seq_IMS_Female_Ladder_20ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f620 static ??__Fseq_IMS_Female_Ladder_20ftDown_inst@seq_IMS_Female_Ladder_20ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f678 static ??__Fseq_IMS_Female_SqueezeThrough_Short_inst@seq_IMS_Female_SqueezeThrough_Short_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f6d0 static ??__Fseq_IMS_Elle_Car_Panicked_inst@seq_IMS_Elle_Car_Panicked_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f728 static ??__Fseq_IMS_Elle_Car_Scared_inst@seq_IMS_Elle_Car_Scared_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f780 static ??__Fseq_IMS_Elle_Car_Wave_inst@seq_IMS_Elle_Car_Wave_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f7d8 static ??__Fseq_IMS_Elle_Chair_Idle_inst@seq_IMS_Elle_Chair_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f830 static ??__Fseq_IMS_Elle_Chair_Thrash_inst@seq_IMS_Elle_Chair_Thrash_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f888 static ??__Fseq_IMS_Elle_Chair_Squirm_inst@seq_IMS_Elle_Chair_Squirm_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f8e0 static ??__Fseq_IMS_Elle_Chair_HeadShake_inst@seq_IMS_Elle_Chair_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f938 static ??__Fseq_IMS_Elle_AdmireSaw1_GA_inst@seq_IMS_Elle_AdmireSaw1_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f990 static ??__Fseq_IMS_Elle_AdmireSaw2_GA_inst@seq_IMS_Elle_AdmireSaw2_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330f9e8 static ??__Fseq_IMS_Elle_Taunt1_GA_inst@seq_IMS_Elle_Taunt1_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330fa40 static ??__Fseq_IMS_Elle_Taunt2_GA_inst@seq_IMS_Elle_Taunt2_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330fa98 static ??__Fseq_IMS_Elle_Taunt3_GA_inst@seq_IMS_Elle_Taunt3_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330faf0 static ??__Fseq_IMS_Elle_Facegrab_GA_inst@seq_IMS_Elle_Facegrab_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330fb48 static ??__Fseq_IMS_Elle_Finisher_GA_inst@seq_IMS_Elle_Finisher_GA_namespace@@YAXXZ
