// SHV_Human_SeqCinematicBehavior.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"

















short sq_idx_Human_R1_Fear;
SCRIPT_SEQUENCE(seq_Human_R1_Fear, char_script_Human, "Human_R1_Fear", sq_idx_Human_R1_Fear) // FUNCTION: SHH 0x10b07340 // FUNCTION: SHH360 0x82df97d0

SCRIPT_SEQUENCE_INIT(seq_Human_R1_Fear) // FUNCTION: SHH 0x10b07390 // FUNCTION: SHH360 0x82df7fa8
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R1_Fear";

SCRIPT_SEQUENCE_EVENTS(seq_Human_R1_Fear) // FUNCTION: SHH 0x10b073c0 // FUNCTION: SHH360 0x82df7fc8
	SCRIPT_SEQUENCE_EVENT(seq_Human_R1_Fear, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b07460 // FUNCTION: SHH360 0x82df7b90
	SCRIPT_SEQUENCE_EVENT(seq_Human_R1_Fear, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b07480 // FUNCTION: SHH360 0x82df7b98


	SCRIPT_SEQUENCE_EVENT(seq_Human_R1_Fear, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b074b0 // FUNCTION: SHH360 0x82df7ba8
SCRIPT_SEQUENCE_TICK(seq_Human_R1_Fear, char_script_Human) // FUNCTION: SHH 0x10b074d0 // FUNCTION: SHH360 0x82df7bb0

SCRIPT_SEQUENCE_INSTANCE(seq_Human_R1_Fear) // FUNCTION: SHH360 0x82df8d70



short sq_idx_Human_R2_Fear;
SCRIPT_SEQUENCE(seq_Human_R2_Fear, char_script_Human, "Human_R2_Fear", sq_idx_Human_R2_Fear) // FUNCTION: SHH 0x10b07500 // FUNCTION: SHH360 0x82df8dc0

SCRIPT_SEQUENCE_INIT(seq_Human_R2_Fear) // FUNCTION: SHH 0x10b07550 // FUNCTION: SHH360 0x82df8088
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R2_Fear";

SCRIPT_SEQUENCE_EVENTS(seq_Human_R2_Fear) // FUNCTION: SHH 0x10b07580 // FUNCTION: SHH360 0x82df80a8
	SCRIPT_SEQUENCE_EVENT(seq_Human_R2_Fear, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b07620 // FUNCTION: SHH360 0x82df7bb8
	SCRIPT_SEQUENCE_EVENT(seq_Human_R2_Fear, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b07640 // FUNCTION: SHH360 0x82df7bc0


	SCRIPT_SEQUENCE_EVENT(seq_Human_R2_Fear, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b07670 // FUNCTION: SHH360 0x82df7bd0
SCRIPT_SEQUENCE_TICK(seq_Human_R2_Fear, char_script_Human) // FUNCTION: SHH 0x10b07690 // FUNCTION: SHH360 0x82df7bd8

SCRIPT_SEQUENCE_INSTANCE(seq_Human_R2_Fear) // FUNCTION: SHH360 0x82df8e28




short sq_idx_Human_R3_Fear_In;
SCRIPT_SEQUENCE(seq_Human_R3_Fear_In, char_script_Human, "Human_R3_Fear_In", sq_idx_Human_R3_Fear_In) // FUNCTION: SHH 0x10b076c0 // FUNCTION: SHH360 0x82df8e78

SCRIPT_SEQUENCE_INIT(seq_Human_R3_Fear_In) // FUNCTION: SHH 0x10b07710 // FUNCTION: SHH360 0x82df8168
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R3_Fear_In";

SCRIPT_SEQUENCE_EVENTS(seq_Human_R3_Fear_In) // FUNCTION: SHH 0x10b07740 // FUNCTION: SHH360 0x82df8188
	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b077e0 // FUNCTION: SHH360 0x82df7be0
	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Human_R3_Fear_Loop, 0, 10, false);) // FUNCTION: SHH 0x10b07800 // FUNCTION: SHH360 0x82df7be8


	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b07830 // FUNCTION: SHH360 0x82df7c08
SCRIPT_SEQUENCE_TICK(seq_Human_R3_Fear_In, char_script_Human) // FUNCTION: SHH 0x10b07850 // FUNCTION: SHH360 0x82df7c10

SCRIPT_SEQUENCE_INSTANCE(seq_Human_R3_Fear_In) // FUNCTION: SHH360 0x82df8ee0



short sq_idx_Human_R3_Fear_Loop;
SCRIPT_SEQUENCE(seq_Human_R3_Fear_Loop, char_script_Human, "Human_R3_Fear_Loop", sq_idx_Human_R3_Fear_Loop) // FUNCTION: SHH 0x10b07880 // FUNCTION: SHH360 0x82df8f30

SCRIPT_SEQUENCE_INIT(seq_Human_R3_Fear_Loop) // FUNCTION: SHH 0x10b078d0 // FUNCTION: SHH360 0x82df8248
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R3_Fear_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_Human_R3_Fear_Loop) // FUNCTION: SHH 0x10b07900 // FUNCTION: SHH360 0x82df8270
	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Loop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b079c0 // FUNCTION: SHH360 0x82df7c18
	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Loop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10b079e0 // FUNCTION: SHH360 0x82df7c20


	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Loop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10b07a10 // FUNCTION: SHH360 0x82df7c50


	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Loop, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b07a40 // FUNCTION: SHH360 0x82df7c80
SCRIPT_SEQUENCE_TICK(seq_Human_R3_Fear_Loop, char_script_Human) // FUNCTION: SHH 0x10b07a60 // FUNCTION: SHH360 0x82df7c88
	c.tTicksSpentInSeq++; if ((c.tTicksSpentInSeq <= 150)) { c.Blend(sq_idx_Human_R3_Fear_Out, 0, 10, false); }



SCRIPT_SEQUENCE_INSTANCE(seq_Human_R3_Fear_Loop) // FUNCTION: SHH360 0x82df8f98



short sq_idx_Human_R3_Fear_Out;
SCRIPT_SEQUENCE(seq_Human_R3_Fear_Out, char_script_Human, "Human_R3_Fear_Out", sq_idx_Human_R3_Fear_Out) // FUNCTION: SHH 0x10b07ad0 // FUNCTION: SHH360 0x82df8fe8

SCRIPT_SEQUENCE_INIT(seq_Human_R3_Fear_Out) // FUNCTION: SHH 0x10b07b20 // FUNCTION: SHH360 0x82df8348
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R3_Fear_Out";

SCRIPT_SEQUENCE_EVENTS(seq_Human_R3_Fear_Out) // FUNCTION: SHH 0x10b07b50 // FUNCTION: SHH360 0x82df8368
	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b07bf0 // FUNCTION: SHH360 0x82df7d08
	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b07c10 // FUNCTION: SHH360 0x82df7d10


	SCRIPT_SEQUENCE_EVENT(seq_Human_R3_Fear_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b07c40 // FUNCTION: SHH360 0x82df7d20
SCRIPT_SEQUENCE_TICK(seq_Human_R3_Fear_Out, char_script_Human) // FUNCTION: SHH 0x10b07c60 // FUNCTION: SHH360 0x82df7d28

SCRIPT_SEQUENCE_INSTANCE(seq_Human_R3_Fear_Out) // FUNCTION: SHH360 0x82df9050









short sq_idx_Human_Cower_In;
SCRIPT_SEQUENCE(seq_Human_Cower_In, char_script_Human, "Human_Cower_In", sq_idx_Human_Cower_In) // FUNCTION: SHH 0x10b07c90 // FUNCTION: SHH360 0x82df90a0

SCRIPT_SEQUENCE_INIT(seq_Human_Cower_In) // FUNCTION: SHH 0x10b07ce0 // FUNCTION: SHH360 0x82df8428
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Cower_In";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Cower_In) // FUNCTION: SHH 0x10b07d10 // FUNCTION: SHH360 0x82df8448
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b07db0 // FUNCTION: SHH360 0x82df7d30
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Human_Cower_Loop, 0, 10, false);) // FUNCTION: SHH 0x10b07dd0 // FUNCTION: SHH360 0x82df7d38


	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b07e00 // FUNCTION: SHH360 0x82df7d58
SCRIPT_SEQUENCE_TICK(seq_Human_Cower_In, char_script_Human) // FUNCTION: SHH 0x10b07e20 // FUNCTION: SHH360 0x82df7d60

SCRIPT_SEQUENCE_INSTANCE(seq_Human_Cower_In) // FUNCTION: SHH360 0x82df9108



short sq_idx_Human_Cower_Loop;
SCRIPT_SEQUENCE(seq_Human_Cower_Loop, char_script_Human, "Human_Cower_Loop", sq_idx_Human_Cower_Loop) // FUNCTION: SHH 0x10b07e50 // FUNCTION: SHH360 0x82df9158

SCRIPT_SEQUENCE_INIT(seq_Human_Cower_Loop) // FUNCTION: SHH 0x10b07ea0 // FUNCTION: SHH360 0x82df8508
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Cower_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Cower_Loop) // FUNCTION: SHH 0x10b07ed0 // FUNCTION: SHH360 0x82df8530
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Loop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b07f90 // FUNCTION: SHH360 0x82df7d68
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Loop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10b07fb0 // FUNCTION: SHH360 0x82df7d70


	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Loop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10b07fe0 // FUNCTION: SHH360 0x82df7da0


	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Loop, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b08010 // FUNCTION: SHH360 0x82df7dd0
SCRIPT_SEQUENCE_TICK(seq_Human_Cower_Loop, char_script_Human) // FUNCTION: SHH 0x10b08030 // FUNCTION: SHH360 0x82df7dd8
	c.tTicksSpentInSeq++; if ((c.tTicksSpentInSeq <= 150)) { c.Blend(sq_idx_Human_Cower_Out, 0, 10, false); }



SCRIPT_SEQUENCE_INSTANCE(seq_Human_Cower_Loop) // FUNCTION: SHH360 0x82df91c0



short sq_idx_Human_Cower_Out;
SCRIPT_SEQUENCE(seq_Human_Cower_Out, char_script_Human, "Human_Cower_Out", sq_idx_Human_Cower_Out) // FUNCTION: SHH 0x10b080a0 // FUNCTION: SHH360 0x82df9210

SCRIPT_SEQUENCE_INIT(seq_Human_Cower_Out) // FUNCTION: SHH 0x10b080f0 // FUNCTION: SHH360 0x82df8608
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Cower_Out";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Cower_Out) // FUNCTION: SHH 0x10b08120 // FUNCTION: SHH360 0x82df8628
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b081c0 // FUNCTION: SHH360 0x82df7e58
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b081e0 // FUNCTION: SHH360 0x82df7e60


	SCRIPT_SEQUENCE_EVENT(seq_Human_Cower_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b08210 // FUNCTION: SHH360 0x82df7e70
SCRIPT_SEQUENCE_TICK(seq_Human_Cower_Out, char_script_Human) // FUNCTION: SHH 0x10b08230 // FUNCTION: SHH360 0x82df7e78

SCRIPT_SEQUENCE_INSTANCE(seq_Human_Cower_Out) // FUNCTION: SHH360 0x82df9278









short sq_idx_Human_Gesture_PointAhead;
SCRIPT_SEQUENCE(seq_Human_Gesture_PointAhead, char_script_Human, "Human_Gesture_PointAhead", sq_idx_Human_Gesture_PointAhead) // FUNCTION: SHH 0x10b08260 // FUNCTION: SHH360 0x82df92c8

SCRIPT_SEQUENCE_INIT(seq_Human_Gesture_PointAhead) // FUNCTION: SHH 0x10b082b0 // FUNCTION: SHH360 0x82df86e8
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Gesture_PointAhead";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Gesture_PointAhead) // FUNCTION: SHH 0x10b082e0 // FUNCTION: SHH360 0x82df8708
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_PointAhead, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b08380 // FUNCTION: SHH360 0x82df7e80
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_PointAhead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b083a0 // FUNCTION: SHH360 0x82df7e88


	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_PointAhead, char_script_Human, TFrameRangeCondition condition(10, 105, -1), ) // FUNCTION: SHH 0x10b083d0 // FUNCTION: SHH360 0x82df7e98
SCRIPT_SEQUENCE_TICK(seq_Human_Gesture_PointAhead, char_script_Human) // FUNCTION: SHH 0x10b083f0 // FUNCTION: SHH360 0x82df7ea0

SCRIPT_SEQUENCE_INSTANCE(seq_Human_Gesture_PointAhead) // FUNCTION: SHH360 0x82df9330



short sq_idx_Human_Gesture_PointDown;
SCRIPT_SEQUENCE(seq_Human_Gesture_PointDown, char_script_Human, "Human_Gesture_PointDown", sq_idx_Human_Gesture_PointDown) // FUNCTION: SHH 0x10b08420 // FUNCTION: SHH360 0x82df9380

SCRIPT_SEQUENCE_INIT(seq_Human_Gesture_PointDown) // FUNCTION: SHH 0x10b08470 // FUNCTION: SHH360 0x82df87d0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Gesture_PointDown";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Gesture_PointDown) // FUNCTION: SHH 0x10b084a0 // FUNCTION: SHH360 0x82df87f0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_PointDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b08540 // FUNCTION: SHH360 0x82df7ea8
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_PointDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b08560 // FUNCTION: SHH360 0x82df7eb0


	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_PointDown, char_script_Human, TFrameRangeCondition condition(10, 95, -1), ) // FUNCTION: SHH 0x10b08590 // FUNCTION: SHH360 0x82df7ec0
SCRIPT_SEQUENCE_TICK(seq_Human_Gesture_PointDown, char_script_Human) // FUNCTION: SHH 0x10b085b0 // FUNCTION: SHH360 0x82df7ec8

SCRIPT_SEQUENCE_INSTANCE(seq_Human_Gesture_PointDown) // FUNCTION: SHH360 0x82df93e8



short sq_idx_Human_Gesture_Halt;
SCRIPT_SEQUENCE(seq_Human_Gesture_Halt, char_script_Human, "Human_Gesture_Halt", sq_idx_Human_Gesture_Halt) // FUNCTION: SHH 0x10b085e0 // FUNCTION: SHH360 0x82df9438

SCRIPT_SEQUENCE_INIT(seq_Human_Gesture_Halt) // FUNCTION: SHH 0x10b08630 // FUNCTION: SHH360 0x82df88b8
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Gesture_Halt";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Gesture_Halt) // FUNCTION: SHH 0x10b08660 // FUNCTION: SHH360 0x82df88d8
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_Halt, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b08700 // FUNCTION: SHH360 0x82df7ed0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_Halt, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b08720 // FUNCTION: SHH360 0x82df7ed8


	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_Halt, char_script_Human, TFrameRangeCondition condition(10, 75, -1), ) // FUNCTION: SHH 0x10b08750 // FUNCTION: SHH360 0x82df7ee8
SCRIPT_SEQUENCE_TICK(seq_Human_Gesture_Halt, char_script_Human) // FUNCTION: SHH 0x10b08770 // FUNCTION: SHH360 0x82df7ef0

SCRIPT_SEQUENCE_INSTANCE(seq_Human_Gesture_Halt) // FUNCTION: SHH360 0x82df94a0



short sq_idx_Human_Gesture_Follow;
SCRIPT_SEQUENCE(seq_Human_Gesture_Follow, char_script_Human, "Human_Gesture_Follow", sq_idx_Human_Gesture_Follow) // FUNCTION: SHH 0x10b087a0 // FUNCTION: SHH360 0x82df94f0

SCRIPT_SEQUENCE_INIT(seq_Human_Gesture_Follow) // FUNCTION: SHH 0x10b087f0 // FUNCTION: SHH360 0x82df89a0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Gesture_Follow";

SCRIPT_SEQUENCE_EVENTS(seq_Human_Gesture_Follow) // FUNCTION: SHH 0x10b08820 // FUNCTION: SHH360 0x82df89c0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_Follow, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b088c0 // FUNCTION: SHH360 0x82df7ef8
	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_Follow, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b088e0 // FUNCTION: SHH360 0x82df7f00


	SCRIPT_SEQUENCE_EVENT(seq_Human_Gesture_Follow, char_script_Human, TFrameRangeCondition condition(10, 60, -1), ) // FUNCTION: SHH 0x10b08910 // FUNCTION: SHH360 0x82df7f10
SCRIPT_SEQUENCE_TICK(seq_Human_Gesture_Follow, char_script_Human) // FUNCTION: SHH 0x10b08930 // FUNCTION: SHH360 0x82df7f18

SCRIPT_SEQUENCE_INSTANCE(seq_Human_Gesture_Follow) // FUNCTION: SHH360 0x82df9558



short sq_idx_Alex_Push_Button;
SCRIPT_SEQUENCE(seq_Alex_Push_Button, char_script_Human, "Alex_Push_Button", sq_idx_Alex_Push_Button) // FUNCTION: SHH 0x10b08960 // FUNCTION: SHH360 0x82df95a8

SCRIPT_SEQUENCE_INIT(seq_Alex_Push_Button) // FUNCTION: SHH 0x10b089b0 // FUNCTION: SHH360 0x82df8a88
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "INV_KeyPad_Push";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Push_Button) // FUNCTION: SHH 0x10b089e0 // FUNCTION: SHH360 0x82df8aa8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Push_Button, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b08ae0 // FUNCTION: SHH360 0x82df7f20

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Push_Button, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10b08b00 // FUNCTION: SHH360 0x82df7f28
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Push_Button, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b08b20 // FUNCTION: SHH360 0x82df7f30


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Push_Button, char_script_Human, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10b08b50 // FUNCTION: SHH360 0x82df7f40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Push_Button, char_script_Human, TFrameRangeCondition condition(16, 0, -1), ) // FUNCTION: SHH 0x10b08b70 // FUNCTION: SHH360 0x82df7f48
SCRIPT_SEQUENCE_TICK(seq_Alex_Push_Button, char_script_Human) // FUNCTION: SHH 0x10b08b90 // FUNCTION: SHH360 0x82df7f50

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Push_Button) // FUNCTION: SHH360 0x82df9610
short sq_idx_Alex_HeadPain_In;
SCRIPT_SEQUENCE(seq_Alex_HeadPain_In, char_script_Human, "Alex_HeadPain_In", sq_idx_Alex_HeadPain_In) // FUNCTION: SHH 0x10b08bc0 // FUNCTION: SHH360 0x82df9660

SCRIPT_SEQUENCE_INIT(seq_Alex_HeadPain_In) // FUNCTION: SHH 0x10b08c10 // FUNCTION: SHH360 0x82df8bb0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_HeadPain_In";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_HeadPain_In) // FUNCTION: SHH 0x10b08c40 // FUNCTION: SHH360 0x82df8bd0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_HeadPain_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b08ce0 // FUNCTION: SHH360 0x82df7f58
	SCRIPT_SEQUENCE_EVENT(seq_Alex_HeadPain_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b08d00 // FUNCTION: SHH360 0x82df7f60


	SCRIPT_SEQUENCE_EVENT(seq_Alex_HeadPain_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b08d30 // FUNCTION: SHH360 0x82df7f70
SCRIPT_SEQUENCE_TICK(seq_Alex_HeadPain_In, char_script_Human) // FUNCTION: SHH 0x10b08d50 // FUNCTION: SHH360 0x82df7f78

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_HeadPain_In) // FUNCTION: SHH360 0x82df96c8

short sq_idx_Alex_HeadPain_Out;
SCRIPT_SEQUENCE(seq_Alex_HeadPain_Out, char_script_Human, "Alex_HeadPain_Out", sq_idx_Alex_HeadPain_Out) // FUNCTION: SHH 0x10b08d80 // FUNCTION: SHH360 0x82df9718

SCRIPT_SEQUENCE_INIT(seq_Alex_HeadPain_Out) // FUNCTION: SHH 0x10b08dd0 // FUNCTION: SHH360 0x82df8c90
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_HeadPain_Out";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_HeadPain_Out) // FUNCTION: SHH 0x10b08e00 // FUNCTION: SHH360 0x82df8cb0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_HeadPain_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b08ea0 // FUNCTION: SHH360 0x82df7f80
	SCRIPT_SEQUENCE_EVENT(seq_Alex_HeadPain_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b08ec0 // FUNCTION: SHH360 0x82df7f88


	SCRIPT_SEQUENCE_EVENT(seq_Alex_HeadPain_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b08ef0 // FUNCTION: SHH360 0x82df7f98
SCRIPT_SEQUENCE_TICK(seq_Alex_HeadPain_Out, char_script_Human) // FUNCTION: SHH 0x10b08f10 // FUNCTION: SHH360 0x82df7fa0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_HeadPain_Out) // FUNCTION: SHH360 0x82df9780

// FUNCTION: SHH360 0x831ce640 static ??__Eseq_Human_R1_Fear_inst@seq_Human_R1_Fear_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce6b8 static ??__Eseq_Human_R2_Fear_inst@seq_Human_R2_Fear_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce730 static ??__Eseq_Human_R3_Fear_In_inst@seq_Human_R3_Fear_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce7a8 static ??__Eseq_Human_R3_Fear_Loop_inst@seq_Human_R3_Fear_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce820 static ??__Eseq_Human_R3_Fear_Out_inst@seq_Human_R3_Fear_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce898 static ??__Eseq_Human_Cower_In_inst@seq_Human_Cower_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce910 static ??__Eseq_Human_Cower_Loop_inst@seq_Human_Cower_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce988 static ??__Eseq_Human_Cower_Out_inst@seq_Human_Cower_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cea00 static ??__Eseq_Human_Gesture_PointAhead_inst@seq_Human_Gesture_PointAhead_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cea78 static ??__Eseq_Human_Gesture_PointDown_inst@seq_Human_Gesture_PointDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ceaf0 static ??__Eseq_Human_Gesture_Halt_inst@seq_Human_Gesture_Halt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ceb68 static ??__Eseq_Human_Gesture_Follow_inst@seq_Human_Gesture_Follow_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cebe0 static ??__Eseq_Alex_Push_Button_inst@seq_Alex_Push_Button_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cec58 static ??__Eseq_Alex_HeadPain_In_inst@seq_Alex_HeadPain_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cecd0 static ??__Eseq_Alex_HeadPain_Out_inst@seq_Alex_HeadPain_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303c80 static ??__Fseq_Human_R1_Fear_inst@seq_Human_R1_Fear_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303cd8 static ??__Fseq_Human_R2_Fear_inst@seq_Human_R2_Fear_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303d30 static ??__Fseq_Human_R3_Fear_In_inst@seq_Human_R3_Fear_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303d88 static ??__Fseq_Human_R3_Fear_Loop_inst@seq_Human_R3_Fear_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303de0 static ??__Fseq_Human_R3_Fear_Out_inst@seq_Human_R3_Fear_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303e38 static ??__Fseq_Human_Cower_In_inst@seq_Human_Cower_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303e90 static ??__Fseq_Human_Cower_Loop_inst@seq_Human_Cower_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303ee8 static ??__Fseq_Human_Cower_Out_inst@seq_Human_Cower_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303f40 static ??__Fseq_Human_Gesture_PointAhead_inst@seq_Human_Gesture_PointAhead_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303f98 static ??__Fseq_Human_Gesture_PointDown_inst@seq_Human_Gesture_PointDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303ff0 static ??__Fseq_Human_Gesture_Halt_inst@seq_Human_Gesture_Halt_namespace@@YAXXZ
// FUNCTION: SHH360 0x83304048 static ??__Fseq_Human_Gesture_Follow_inst@seq_Human_Gesture_Follow_namespace@@YAXXZ
// FUNCTION: SHH360 0x833040a0 static ??__Fseq_Alex_Push_Button_inst@seq_Alex_Push_Button_namespace@@YAXXZ
// FUNCTION: SHH360 0x833040f8 static ??__Fseq_Alex_HeadPain_In_inst@seq_Alex_HeadPain_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x83304150 static ??__Fseq_Alex_HeadPain_Out_inst@seq_Alex_HeadPain_Out_namespace@@YAXXZ
