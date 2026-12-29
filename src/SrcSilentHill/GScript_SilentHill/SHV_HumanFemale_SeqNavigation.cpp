// SHV_HumanFemale_SeqNavigation.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"






short sq_idx_Female_Idle;
SCRIPT_SEQUENCE(seq_Female_Idle, char_script_Human, "Female_Idle", sq_idx_Female_Idle) // FUNCTION: SHH 0x10b87f30 // FUNCTION: SHH360 0x82e5d6d0

SCRIPT_SEQUENCE_INIT(seq_Female_Idle) // FUNCTION: SHH 0x10b87f80 // FUNCTION: SHH360 0x82e5c0e0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ELL_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Female_Idle) // FUNCTION: SHH 0x10b87fb0 // FUNCTION: SHH360 0x82e5c108
	SCRIPT_SEQUENCE_EVENT(seq_Female_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b88030 // FUNCTION: SHH360 0x82e5bcb0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b88050 // FUNCTION: SHH360 0x82e5bcb8
SCRIPT_SEQUENCE_TICK(seq_Female_Idle, char_script_Human) // FUNCTION: SHH 0x10b88070 // FUNCTION: SHH360 0x82e5bcc0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Idle) // FUNCTION: SHH360 0x82e5cd28



short sq_idx_Female_Look;
SCRIPT_SEQUENCE(seq_Female_Look, char_script_Human, "Female_Look", sq_idx_Female_Look) // FUNCTION: SHH 0x10b880a0 // FUNCTION: SHH360 0x82e5cd78

SCRIPT_SEQUENCE_INIT(seq_Female_Look) // FUNCTION: SHH 0x10b880f0 // FUNCTION: SHH360 0x82e5c1b0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ELL_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Female_Look) // FUNCTION: SHH 0x10b88120 // FUNCTION: SHH360 0x82e5c1d8
	SCRIPT_SEQUENCE_EVENT(seq_Female_Look, char_script_Human, TDummyCondition condition, )
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Female_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Female_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5, 0);)
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Female_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Female_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b88200 // FUNCTION: SHH 0x10b88220 // FUNCTION: SHH 0x10b88280 // FUNCTION: SHH 0x10b882a0 // FUNCTION: SHH360 0x82e5bcc8 // FUNCTION: SHH360 0x82e5bcd0 // FUNCTION: SHH360 0x82e5bd48 // FUNCTION: SHH360 0x82e5bd58
	SCRIPT_SEQUENCE_EVENT(seq_Female_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b882d0 // FUNCTION: SHH360 0x82e5bd70
SCRIPT_SEQUENCE_TICK(seq_Female_Look, char_script_Human) // FUNCTION: SHH 0x10b882f0 // FUNCTION: SHH360 0x82e5bd78

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Look) // FUNCTION: SHH360 0x82e5cde0




short sq_idx_Female_Omni_NavF;
SCRIPT_SEQUENCE(seq_Female_Omni_NavF, char_script_Human, "Female_Omni_NavF", sq_idx_Female_Omni_NavF) // FUNCTION: SHH 0x10b88320 // FUNCTION: SHH360 0x82e5ce30

SCRIPT_SEQUENCE_INIT(seq_Female_Omni_NavF) // FUNCTION: SHH 0x10b88370 // FUNCTION: SHH360 0x82e5d738
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_WalkF, ELL_WalkFR, ELL_WalkB, ELL_WalkFL, ELL_Idle, \t\t\t\t\t\t\t\t\tELL_RunF, ELL_RunFR, ELL_RunB, ELL_RunFL, ELL_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Female_Omni_NavF) // FUNCTION: SHH 0x10b88420 // FUNCTION: SHH360 0x82e5c2c8
	SCRIPT_SEQUENCE_EVENT(seq_Female_Omni_NavF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b884a0 // FUNCTION: SHH360 0x82e5bd80
	SCRIPT_SEQUENCE_EVENT(seq_Female_Omni_NavF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b884c0 // FUNCTION: SHH360 0x82e5bd88
SCRIPT_SEQUENCE_TICK(seq_Female_Omni_NavF, char_script_Human) // FUNCTION: SHH 0x10b884e0 // FUNCTION: SHH360 0x82e5bd90

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Omni_NavF) // FUNCTION: SHH360 0x82e5ce98



short sq_idx_Female_Omni_NavB;
SCRIPT_SEQUENCE(seq_Female_Omni_NavB, char_script_Human, "Female_Omni_NavB", sq_idx_Female_Omni_NavB) // FUNCTION: SHH 0x10b88510 // FUNCTION: SHH360 0x82e5cee8

SCRIPT_SEQUENCE_INIT(seq_Female_Omni_NavB) // FUNCTION: SHH 0x10b88560 // FUNCTION: SHH360 0x82e5d7c0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_WalkF, ELL_WalkBR, ELL_WalkB, ELL_WalkBL, ELL_Idle, \t\t\t\t\t\t\t\t\tELL_RunF, ELL_RunBR, ELL_RunB, ELL_RunBL, ELL_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Female_Omni_NavB) // FUNCTION: SHH 0x10b88610 // FUNCTION: SHH360 0x82e5c370
	SCRIPT_SEQUENCE_EVENT(seq_Female_Omni_NavB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b88690 // FUNCTION: SHH360 0x82e5bd98
	SCRIPT_SEQUENCE_EVENT(seq_Female_Omni_NavB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b886b0 // FUNCTION: SHH360 0x82e5bda0
SCRIPT_SEQUENCE_TICK(seq_Female_Omni_NavB, char_script_Human) // FUNCTION: SHH 0x10b886d0 // FUNCTION: SHH360 0x82e5bda8

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Omni_NavB) // FUNCTION: SHH360 0x82e5cf50




short sq_idx_Female_TurnL;
SCRIPT_SEQUENCE(seq_Female_TurnL, char_script_Human, "Female_TurnL", sq_idx_Female_TurnL) // FUNCTION: SHH 0x10b88700 // FUNCTION: SHH360 0x82e5cfa0

SCRIPT_SEQUENCE_INIT(seq_Female_TurnL) // FUNCTION: SHH 0x10b88750 // FUNCTION: SHH360 0x82e5d848
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_TurnL_inplace";


SCRIPT_SEQUENCE_EVENTS(seq_Female_TurnL) // FUNCTION: SHH 0x10b887f0 // FUNCTION: SHH360 0x82e5c418
	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b888b0 // FUNCTION: SHH360 0x82e5bdb0
	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b888d0 // FUNCTION: SHH360 0x82e5bdb8


	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b88900 // FUNCTION: SHH360 0x82e5bdd0


	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b88930 // FUNCTION: SHH360 0x82e5bde8
SCRIPT_SEQUENCE_TICK(seq_Female_TurnL, char_script_Human) // FUNCTION: SHH 0x10b88950 // FUNCTION: SHH360 0x82e5bdf0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_TurnL) // FUNCTION: SHH360 0x82e5d008



short sq_idx_Female_TurnR;
SCRIPT_SEQUENCE(seq_Female_TurnR, char_script_Human, "Female_TurnR", sq_idx_Female_TurnR) // FUNCTION: SHH 0x10b88980 // FUNCTION: SHH360 0x82e5d058

SCRIPT_SEQUENCE_INIT(seq_Female_TurnR) // FUNCTION: SHH 0x10b889d0 // FUNCTION: SHH360 0x82e5d8c8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_TurnR_inplace";


SCRIPT_SEQUENCE_EVENTS(seq_Female_TurnR) // FUNCTION: SHH 0x10b88a70 // FUNCTION: SHH360 0x82e5c4f0
	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b88b30 // FUNCTION: SHH360 0x82e5bdf8
	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b88b50 // FUNCTION: SHH360 0x82e5be00


	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b88b80 // FUNCTION: SHH360 0x82e5be18


	SCRIPT_SEQUENCE_EVENT(seq_Female_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b88bb0 // FUNCTION: SHH360 0x82e5be30
SCRIPT_SEQUENCE_TICK(seq_Female_TurnR, char_script_Human) // FUNCTION: SHH 0x10b88bd0 // FUNCTION: SHH360 0x82e5be38

SCRIPT_SEQUENCE_INSTANCE(seq_Female_TurnR) // FUNCTION: SHH360 0x82e5d0c0







short sq_idx_Female_Death;
SCRIPT_SEQUENCE(seq_Female_Death, char_script_Human, "Female_Death", sq_idx_Female_Death) // FUNCTION: SHH 0x10b88c00 // FUNCTION: SHH360 0x82e5d110

SCRIPT_SEQUENCE_INIT(seq_Female_Death) // FUNCTION: SHH 0x10b88c50 // FUNCTION: SHH360 0x82e5d948
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighFL";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Death) // FUNCTION: SHH 0x10b88cf0 // FUNCTION: SHH360 0x82e5c5c8
	SCRIPT_SEQUENCE_EVENT(seq_Female_Death, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b88df0 // FUNCTION: SHH360 0x82e5be40
	SCRIPT_SEQUENCE_EVENT(seq_Female_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10b88e10 // FUNCTION: SHH360 0x82e5be48
	SCRIPT_SEQUENCE_EVENT(seq_Female_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b88e30 // FUNCTION: SHH360 0x82e5be58
	SCRIPT_SEQUENCE_EVENT(seq_Female_Death, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b88e50 // FUNCTION: SHH360 0x82e5be68
	SCRIPT_SEQUENCE_EVENT(seq_Female_Death, char_script_Human, TFrameRangeCondition condition(-1, -1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10b88e70 // FUNCTION: SHH360 0x82e5be70

SCRIPT_SEQUENCE_TICK(seq_Female_Death, char_script_Human) // FUNCTION: SHH 0x10b88ea0 // FUNCTION: SHH360 0x82e5be88

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Death) // FUNCTION: SHH360 0x82e5d178




short sq_idx_Female_Cine_Gesture_Help;
SCRIPT_SEQUENCE(seq_Female_Cine_Gesture_Help, char_script_Human, "Female_Cine_Gesture_Help", sq_idx_Female_Cine_Gesture_Help) // FUNCTION: SHH 0x10b88ed0 // FUNCTION: SHH360 0x82e5d1c8

SCRIPT_SEQUENCE_INIT(seq_Female_Cine_Gesture_Help) // FUNCTION: SHH 0x10b88f20 // FUNCTION: SHH360 0x82e5d9c8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Guesture_Help";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Cine_Gesture_Help) // FUNCTION: SHH 0x10b88fa0 // FUNCTION: SHH360 0x82e5c6d0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Gesture_Help, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89040 // FUNCTION: SHH360 0x82e5be90
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Gesture_Help, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b89060 // FUNCTION: SHH360 0x82e5be98


	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Gesture_Help, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b89090 // FUNCTION: SHH360 0x82e5bea8
SCRIPT_SEQUENCE_TICK(seq_Female_Cine_Gesture_Help, char_script_Human) // FUNCTION: SHH 0x10b890b0 // FUNCTION: SHH360 0x82e5beb0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Cine_Gesture_Help) // FUNCTION: SHH360 0x82e5d230



short sq_idx_Female_Cine_Gesture_Point;
SCRIPT_SEQUENCE(seq_Female_Cine_Gesture_Point, char_script_Human, "Female_Cine_Gesture_Point", sq_idx_Female_Cine_Gesture_Point) // FUNCTION: SHH 0x10b890e0 // FUNCTION: SHH360 0x82e5d280

SCRIPT_SEQUENCE_INIT(seq_Female_Cine_Gesture_Point) // FUNCTION: SHH 0x10b89130 // FUNCTION: SHH360 0x82e5da30
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Guesture_Point";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Cine_Gesture_Point) // FUNCTION: SHH 0x10b891b0 // FUNCTION: SHH360 0x82e5c790
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Gesture_Point, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89250 // FUNCTION: SHH360 0x82e5beb8
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Gesture_Point, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b89270 // FUNCTION: SHH360 0x82e5bec0


	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Gesture_Point, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b892a0 // FUNCTION: SHH360 0x82e5bed0
SCRIPT_SEQUENCE_TICK(seq_Female_Cine_Gesture_Point, char_script_Human) // FUNCTION: SHH 0x10b892c0 // FUNCTION: SHH360 0x82e5bed8

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Cine_Gesture_Point) // FUNCTION: SHH360 0x82e5d2e8




short sq_idx_Female_Cine_Cower_In;
SCRIPT_SEQUENCE(seq_Female_Cine_Cower_In, char_script_Human, "Female_Cine_Cower_In", sq_idx_Female_Cine_Cower_In) // FUNCTION: SHH 0x10b892f0 // FUNCTION: SHH360 0x82e5d338

SCRIPT_SEQUENCE_INIT(seq_Female_Cine_Cower_In) // FUNCTION: SHH 0x10b89340 // FUNCTION: SHH360 0x82e5da98
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Cower_In";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Cine_Cower_In) // FUNCTION: SHH 0x10b893c0 // FUNCTION: SHH360 0x82e5c850
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89460 // FUNCTION: SHH360 0x82e5bee0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Female_Cine_Cower_Loop, 0, 0, false);) // FUNCTION: SHH 0x10b89480 // FUNCTION: SHH360 0x82e5bee8


	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b894b0 // FUNCTION: SHH360 0x82e5bf08
SCRIPT_SEQUENCE_TICK(seq_Female_Cine_Cower_In, char_script_Human) // FUNCTION: SHH 0x10b894d0 // FUNCTION: SHH360 0x82e5bf10

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Cine_Cower_In) // FUNCTION: SHH360 0x82e5d3a0



short sq_idx_Female_Cine_Cower_Loop;
SCRIPT_SEQUENCE(seq_Female_Cine_Cower_Loop, char_script_Human, "Female_Cine_Cower_Loop", sq_idx_Female_Cine_Cower_Loop) // FUNCTION: SHH 0x10b89500 // FUNCTION: SHH360 0x82e5d3f0

SCRIPT_SEQUENCE_INIT(seq_Female_Cine_Cower_Loop) // FUNCTION: SHH 0x10b89550 // FUNCTION: SHH360 0x82e5db00
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Cower_Idle";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Cine_Cower_Loop) // FUNCTION: SHH 0x10b895e0 // FUNCTION: SHH360 0x82e5c910



	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_Loop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89660 // FUNCTION: SHH360 0x82e5bf18
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_Loop, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b89680 // FUNCTION: SHH360 0x82e5bf20
SCRIPT_SEQUENCE_TICK(seq_Female_Cine_Cower_Loop, char_script_Human) // FUNCTION: SHH 0x10b896a0 // FUNCTION: SHH360 0x82e5bf28

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Cine_Cower_Loop) // FUNCTION: SHH360 0x82e5d458



short sq_idx_Female_Cine_Cower_Out;
SCRIPT_SEQUENCE(seq_Female_Cine_Cower_Out, char_script_Human, "Female_Cine_Cower_Out", sq_idx_Female_Cine_Cower_Out) // FUNCTION: SHH 0x10b896d0 // FUNCTION: SHH360 0x82e5d4a8

SCRIPT_SEQUENCE_INIT(seq_Female_Cine_Cower_Out) // FUNCTION: SHH 0x10b89720 // FUNCTION: SHH360 0x82e5db70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Cower_Out";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Cine_Cower_Out) // FUNCTION: SHH 0x10b897a0 // FUNCTION: SHH360 0x82e5c9b8
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89840 // FUNCTION: SHH360 0x82e5bf30
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b89860 // FUNCTION: SHH360 0x82e5bf38


	SCRIPT_SEQUENCE_EVENT(seq_Female_Cine_Cower_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b89890 // FUNCTION: SHH360 0x82e5bf48
SCRIPT_SEQUENCE_TICK(seq_Female_Cine_Cower_Out, char_script_Human) // FUNCTION: SHH 0x10b898b0 // FUNCTION: SHH360 0x82e5bf50

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Cine_Cower_Out) // FUNCTION: SHH360 0x82e5d510


















short sq_idx_Female_Duck;
SCRIPT_SEQUENCE(seq_Female_Duck, char_script_Human, "Female_Duck", sq_idx_Female_Duck) // FUNCTION: SHH 0x10b898e0 // FUNCTION: SHH360 0x82e5d560

SCRIPT_SEQUENCE_INIT(seq_Female_Duck) // FUNCTION: SHH 0x10b89930 // FUNCTION: SHH360 0x82e5dbd8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_vulnerable);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_Guesture_Help";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Duck) // FUNCTION: SHH 0x10b899c0 // FUNCTION: SHH360 0x82e5ca78
	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89ba0 // FUNCTION: SHH360 0x82e5bf58
	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!c.giRandom(0, 2)) { c.Blend(sq_idx_Female_Point, 0, 0, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b89bc0 // FUNCTION: SHH360 0x82e5bf60





	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TFrameRangeCondition condition(28, 58, -1), ) // FUNCTION: SHH 0x10b89c10 // FUNCTION: SHH360 0x82e5bfe0
	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TFrameRangeCondition condition(59, 89, -1), c.Anim_SetSpeed(0.4f, 0);) // FUNCTION: SHH 0x10b89c30 // FUNCTION: SHH360 0x82e5bfe8

	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TFrameRangeCondition condition(90, 100, -1), c.Anim_SetSpeed(0.6f, 0);) // FUNCTION: SHH 0x10b89c60 // FUNCTION: SHH360 0x82e5c000

	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TFrameRangeCondition condition(101, 101, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b89c90 // FUNCTION: SHH360 0x82e5c018

	SCRIPT_SEQUENCE_EVENT(seq_Female_Duck, char_script_Human, TFrameRangeCondition condition(102, -1, -1), ) // FUNCTION: SHH 0x10b89cc0 // FUNCTION: SHH360 0x82e5c030
SCRIPT_SEQUENCE_TICK(seq_Female_Duck, char_script_Human) // FUNCTION: SHH 0x10b89ce0 // FUNCTION: SHH360 0x82e5c038

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Duck) // FUNCTION: SHH360 0x82e5d5c8



short sq_idx_Female_Point;
SCRIPT_SEQUENCE(seq_Female_Point, char_script_Human, "Female_Point", sq_idx_Female_Point) // FUNCTION: SHH 0x10b89d10 // FUNCTION: SHH360 0x82e5d618

SCRIPT_SEQUENCE_INIT(seq_Female_Point) // FUNCTION: SHH 0x10b89d60 // FUNCTION: SHH360 0x82e5dc50
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_Guesture_Point";


SCRIPT_SEQUENCE_EVENTS(seq_Female_Point) // FUNCTION: SHH 0x10b89de0 // FUNCTION: SHH360 0x82e5cc50
	SCRIPT_SEQUENCE_EVENT(seq_Female_Point, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b89ea0 // FUNCTION: SHH360 0x82e5c040
	SCRIPT_SEQUENCE_EVENT(seq_Female_Point, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), int iSoundChoice = c.giRandom(1, 3); switch (iSoundChoice) { case 1: c.SoundPlay(c.sfxElleAngry01, 1.0f); break; case 2: c.SoundPlay(c.sfxElleAngry02, 1.0f); break; case 3: c.SoundPlay(c.sfxElleAngry03, 1.0f); break; }) // FUNCTION: SHH 0x10b89ec0 // FUNCTION: SHH360 0x82e5c048

	SCRIPT_SEQUENCE_EVENT(seq_Female_Point, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b89f50 // FUNCTION: SHH360 0x82e5c0c0


	SCRIPT_SEQUENCE_EVENT(seq_Female_Point, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b89f80 // FUNCTION: SHH360 0x82e5c0d0
SCRIPT_SEQUENCE_TICK(seq_Female_Point, char_script_Human) // FUNCTION: SHH 0x10b89fa0 // FUNCTION: SHH360 0x82e5c0d8

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Point) // FUNCTION: SHH360 0x82e5d680

// FUNCTION: SHH360 0x831deae0 static ??__Eseq_Female_Idle_inst@seq_Female_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831deb58 static ??__Eseq_Female_Look_inst@seq_Female_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x831debd0 static ??__Eseq_Female_Omni_NavF_inst@seq_Female_Omni_NavF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dec48 static ??__Eseq_Female_Omni_NavB_inst@seq_Female_Omni_NavB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831decc0 static ??__Eseq_Female_TurnL_inst@seq_Female_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ded38 static ??__Eseq_Female_TurnR_inst@seq_Female_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dedb0 static ??__Eseq_Female_Death_inst@seq_Female_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dee28 static ??__Eseq_Female_Cine_Gesture_Help_inst@seq_Female_Cine_Gesture_Help_namespace@@YAXXZ
// FUNCTION: SHH360 0x831deea0 static ??__Eseq_Female_Cine_Gesture_Point_inst@seq_Female_Cine_Gesture_Point_namespace@@YAXXZ
// FUNCTION: SHH360 0x831def18 static ??__Eseq_Female_Cine_Cower_In_inst@seq_Female_Cine_Cower_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831def90 static ??__Eseq_Female_Cine_Cower_Loop_inst@seq_Female_Cine_Cower_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df008 static ??__Eseq_Female_Cine_Cower_Out_inst@seq_Female_Cine_Cower_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df080 static ??__Eseq_Female_Duck_inst@seq_Female_Duck_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df0f8 static ??__Eseq_Female_Point_inst@seq_Female_Point_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330fba0 static ??__Fseq_Female_Idle_inst@seq_Female_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330fbf8 static ??__Fseq_Female_Look_inst@seq_Female_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330fc50 static ??__Fseq_Female_Omni_NavF_inst@seq_Female_Omni_NavF_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330fca8 static ??__Fseq_Female_Omni_NavB_inst@seq_Female_Omni_NavB_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330fd00 static ??__Fseq_Female_TurnL_inst@seq_Female_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330fd58 static ??__Fseq_Female_TurnR_inst@seq_Female_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330fdb0 static ??__Fseq_Female_Death_inst@seq_Female_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330fe08 static ??__Fseq_Female_Cine_Gesture_Help_inst@seq_Female_Cine_Gesture_Help_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330fe60 static ??__Fseq_Female_Cine_Gesture_Point_inst@seq_Female_Cine_Gesture_Point_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330feb8 static ??__Fseq_Female_Cine_Cower_In_inst@seq_Female_Cine_Cower_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ff10 static ??__Fseq_Female_Cine_Cower_Loop_inst@seq_Female_Cine_Cower_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ff68 static ??__Fseq_Female_Cine_Cower_Out_inst@seq_Female_Cine_Cower_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ffc0 static ??__Fseq_Female_Duck_inst@seq_Female_Duck_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310018 static ??__Fseq_Female_Point_inst@seq_Female_Point_namespace@@YAXXZ
