// SHV_PyrHead_SeqAttack.cpp
#include "SHV_PyramidHeadCharacter.h"
#include "AutoGenCharSeq.h"



short sq_idx_PH_StabUp;
SCRIPT_SEQUENCE(seq_PH_StabUp, char_script_PyramidHead, "PH_StabUp", sq_idx_PH_StabUp) // FUNCTION: SHH 0x10a614b0 // FUNCTION: SHH360 0x82d93060

SCRIPT_SEQUENCE_INIT(seq_PH_StabUp) // FUNCTION: SHH 0x10a61500 // FUNCTION: SHH360 0x82d92128
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "pyh_2hndsword_stabu";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_PH_StabUp) // FUNCTION: SHH 0x10a61550 // FUNCTION: SHH360 0x82d92170

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a61770 // FUNCTION: SHH360 0x82d91db0

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a61790 // FUNCTION: SHH360 0x82d91db8
	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a617b0 // FUNCTION: SHH360 0x82d91dc0

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a617e0 // FUNCTION: SHH360 0x82d91dd0


	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x10a61810 // FUNCTION: SHH360 0x82d91de0
	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TFrameRangeCondition condition(31, 31, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, true);) // FUNCTION: SHH 0x10a61830 // FUNCTION: SHH360 0x82d91de8

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TFrameRangeCondition condition(32, 162, -1), ) // FUNCTION: SHH 0x10a61860 // FUNCTION: SHH360 0x82d91df8
	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TFrameRangeCondition condition(163, 163, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a61880 // FUNCTION: SHH360 0x82d91e00

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabUp, char_script_PyramidHead, TFrameRangeCondition condition(164, -1, -1), ) // FUNCTION: SHH 0x10a618b0 // FUNCTION: SHH360 0x82d91e10
SCRIPT_SEQUENCE_TICK(seq_PH_StabUp, char_script_PyramidHead) // FUNCTION: SHH 0x10a618d0 // FUNCTION: SHH360 0x82d91e18


SCRIPT_SEQUENCE_INSTANCE(seq_PH_StabUp) // FUNCTION: SHH360 0x82d92d30



short sq_idx_PH_StabForward;
SCRIPT_SEQUENCE(seq_PH_StabForward, char_script_PyramidHead, "PH_StabForward", sq_idx_PH_StabForward) // FUNCTION: SHH 0x10a61900 // FUNCTION: SHH360 0x82d92d80

SCRIPT_SEQUENCE_INIT(seq_PH_StabForward) // FUNCTION: SHH 0x10a61950 // FUNCTION: SHH360 0x82d92370
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "pyh_2hndsword_stabf";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_PH_StabForward) // FUNCTION: SHH 0x10a619a0 // FUNCTION: SHH360 0x82d923b8

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a61bc0 // FUNCTION: SHH360 0x82d91e20

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a61be0 // FUNCTION: SHH360 0x82d91e28
	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a61c00 // FUNCTION: SHH360 0x82d91e30


	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a61c30 // FUNCTION: SHH360 0x82d91e40


	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x10a61c60 // FUNCTION: SHH360 0x82d91e50
	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, true);) // FUNCTION: SHH 0x10a61c80 // FUNCTION: SHH360 0x82d91e58

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TFrameRangeCondition condition(46, 59, -1), ) // FUNCTION: SHH 0x10a61cb0 // FUNCTION: SHH360 0x82d91e68
	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TFrameRangeCondition condition(60, 60, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a61cd0 // FUNCTION: SHH360 0x82d91e70

	SCRIPT_SEQUENCE_EVENT(seq_PH_StabForward, char_script_PyramidHead, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10a61d00 // FUNCTION: SHH360 0x82d91e80
SCRIPT_SEQUENCE_TICK(seq_PH_StabForward, char_script_PyramidHead) // FUNCTION: SHH 0x10a61d20 // FUNCTION: SHH360 0x82d91e88
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 25, 35, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_PH_StabForward) // FUNCTION: SHH360 0x82d92de8



short sq_idx_PH_Smash;
SCRIPT_SEQUENCE(seq_PH_Smash, char_script_PyramidHead, "PH_Smash", sq_idx_PH_Smash) // FUNCTION: SHH 0x10a61d60 // FUNCTION: SHH360 0x82d92e38

SCRIPT_SEQUENCE_INIT(seq_PH_Smash) // FUNCTION: SHH 0x10a61db0 // FUNCTION: SHH360 0x82d925b8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "pyh_overheadsmash";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_PH_Smash) // FUNCTION: SHH 0x10a61e00 // FUNCTION: SHH360 0x82d92600

	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a62020 // FUNCTION: SHH360 0x82d91ed0

	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a62040 // FUNCTION: SHH360 0x82d91ed8
	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a62060 // FUNCTION: SHH360 0x82d91ee0


	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_PH_Smash_Trans_Idle, 0, 0, false);) // FUNCTION: SHH 0x10a62090 // FUNCTION: SHH360 0x82d91ef0


	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TFrameRangeCondition condition(0, 84, -1), ) // FUNCTION: SHH 0x10a620c0 // FUNCTION: SHH360 0x82d91f10
	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TFrameRangeCondition condition(85, 85, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, true);) // FUNCTION: SHH 0x10a620e0 // FUNCTION: SHH360 0x82d91f18

	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TFrameRangeCondition condition(86, 93, -1), ) // FUNCTION: SHH 0x10a62110 // FUNCTION: SHH360 0x82d91f28
	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TFrameRangeCondition condition(94, 94, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a62130 // FUNCTION: SHH360 0x82d91f30

	SCRIPT_SEQUENCE_EVENT(seq_PH_Smash, char_script_PyramidHead, TFrameRangeCondition condition(95, -1, -1), ) // FUNCTION: SHH 0x10a62160 // FUNCTION: SHH360 0x82d91f40
SCRIPT_SEQUENCE_TICK(seq_PH_Smash, char_script_PyramidHead) // FUNCTION: SHH 0x10a62180 // FUNCTION: SHH360 0x82d91f48
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 60, 75, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_PH_Smash) // FUNCTION: SHH360 0x82d92ea0



short sq_idx_PH_Slice_Left;
SCRIPT_SEQUENCE(seq_PH_Slice_Left, char_script_PyramidHead, "PH_Slice_Left", sq_idx_PH_Slice_Left) // FUNCTION: SHH 0x10a621c0 // FUNCTION: SHH360 0x82d92ef0

SCRIPT_SEQUENCE_INIT(seq_PH_Slice_Left) // FUNCTION: SHH 0x10a62210 // FUNCTION: SHH360 0x82d92800
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "pyh_doubleswing";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_PH_Slice_Left) // FUNCTION: SHH 0x10a62260 // FUNCTION: SHH360 0x82d92848

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a62480 // FUNCTION: SHH360 0x82d91f90

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a624a0 // FUNCTION: SHH360 0x82d91f98
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a624c0 // FUNCTION: SHH360 0x82d91fa0

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Trans(sq_idx_PH_Slice_Right, 0, 100, 0.0f, false);) // FUNCTION: SHH 0x10a624f0 // FUNCTION: SHH360 0x82d91fb0


	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10a62530 // FUNCTION: SHH360 0x82d91fd8
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TFrameRangeCondition condition(48, 48, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, true);) // FUNCTION: SHH 0x10a62550 // FUNCTION: SHH360 0x82d91fe0

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TFrameRangeCondition condition(49, 61, -1), ) // FUNCTION: SHH 0x10a62580 // FUNCTION: SHH360 0x82d91ff0
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TFrameRangeCondition condition(62, 62, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a625a0 // FUNCTION: SHH360 0x82d91ff8

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Left, char_script_PyramidHead, TFrameRangeCondition condition(95, 100, -1), ) // FUNCTION: SHH 0x10a625d0 // FUNCTION: SHH360 0x82d92008
SCRIPT_SEQUENCE_TICK(seq_PH_Slice_Left, char_script_PyramidHead) // FUNCTION: SHH 0x10a625f0 // FUNCTION: SHH360 0x82d92010
	c.Melee_OfferPerfectDefense("DodgeRoll_L", 23, 43, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_PH_Slice_Left) // FUNCTION: SHH360 0x82d92f58



short sq_idx_PH_Slice_Right;
SCRIPT_SEQUENCE(seq_PH_Slice_Right, char_script_PyramidHead, "PH_Slice_Right", sq_idx_PH_Slice_Right) // FUNCTION: SHH 0x10a62630 // FUNCTION: SHH360 0x82d92fa8

SCRIPT_SEQUENCE_INIT(seq_PH_Slice_Right) // FUNCTION: SHH 0x10a62680 // FUNCTION: SHH360 0x82d92a50
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "pyh_doubleswing";
	m_speed = 0.1f;


SCRIPT_SEQUENCE_EVENTS(seq_PH_Slice_Right) // FUNCTION: SHH 0x10a626d0 // FUNCTION: SHH360 0x82d92a98

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10a629a0 // FUNCTION: SHH360 0x82d92058

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a629c0 // FUNCTION: SHH360 0x82d92060
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a629e0 // FUNCTION: SHH360 0x82d92068

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a62a10 // FUNCTION: SHH360 0x82d92078


	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(0, 102, -1), ) // FUNCTION: SHH 0x10a62a40 // FUNCTION: SHH360 0x82d92088
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(103, 103, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a62a60 // FUNCTION: SHH360 0x82d92090

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(104, 113, -1), ) // FUNCTION: SHH 0x10a62a90 // FUNCTION: SHH360 0x82d920a8
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(114, 114, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, true);) // FUNCTION: SHH 0x10a62ab0 // FUNCTION: SHH360 0x82d920b0

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(115, 123, -1), ) // FUNCTION: SHH 0x10a62ae0 // FUNCTION: SHH360 0x82d920c0
	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(124, 124, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_sword, false);) // FUNCTION: SHH 0x10a62b00 // FUNCTION: SHH360 0x82d920c8

	SCRIPT_SEQUENCE_EVENT(seq_PH_Slice_Right, char_script_PyramidHead, TFrameRangeCondition condition(125, -1, -1), ) // FUNCTION: SHH 0x10a62b30 // FUNCTION: SHH360 0x82d920d8
SCRIPT_SEQUENCE_TICK(seq_PH_Slice_Right, char_script_PyramidHead) // FUNCTION: SHH 0x10a62b50 // FUNCTION: SHH360 0x82d920e0
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 100, 104, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_PH_Slice_Right) // FUNCTION: SHH360 0x82d93010

// FUNCTION: SHH360 0x831c7b90 static ??__Eseq_PH_StabUp_inst@seq_PH_StabUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c7c08 static ??__Eseq_PH_StabForward_inst@seq_PH_StabForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c7c80 static ??__Eseq_PH_Smash_inst@seq_PH_Smash_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c7cf8 static ??__Eseq_PH_Slice_Left_inst@seq_PH_Slice_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c7d70 static ??__Eseq_PH_Slice_Right_inst@seq_PH_Slice_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fef00 static ??__Fseq_PH_StabUp_inst@seq_PH_StabUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fef58 static ??__Fseq_PH_StabForward_inst@seq_PH_StabForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fefb0 static ??__Fseq_PH_Smash_inst@seq_PH_Smash_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff008 static ??__Fseq_PH_Slice_Left_inst@seq_PH_Slice_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff060 static ??__Fseq_PH_Slice_Right_inst@seq_PH_Slice_Right_namespace@@YAXXZ
