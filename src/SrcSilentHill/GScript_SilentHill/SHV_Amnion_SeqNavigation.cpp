// SHV_Amnion_SeqNavigation.cpp
#include "SHV_AmnionCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "GO.h"







short sq_idx_Amnion_HF_Idle;
SCRIPT_SEQUENCE(seq_Amnion_HF_Idle, char_script_Amnion, "Amnion_HF_Idle", sq_idx_Amnion_HF_Idle) // FUNCTION: SHH 0x10aa2990 // FUNCTION: SHH360 0x82dcad58

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_Idle) // FUNCTION: SHH 0x10aa29e0 // FUNCTION: SHH360 0x82dc2e88
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_Idle) // FUNCTION: SHH 0x10aa2a10 // FUNCTION: SHH360 0x82dc2eb0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_Idle, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa2a90 // FUNCTION: SHH360 0x82dbd968
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_Idle, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa2ab0 // FUNCTION: SHH360 0x82dbd970
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_Idle, char_script_Amnion) // FUNCTION: SHH 0x10aa2ad0 // FUNCTION: SHH360 0x82dbd978

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_Idle) // FUNCTION: SHH360 0x82dc9498

short sq_idx_Amnion_HF_IdleToWalkF;
SCRIPT_SEQUENCE(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, "Amnion_HF_IdleToWalkF", sq_idx_Amnion_HF_IdleToWalkF) // FUNCTION: SHH 0x10aa2b00 // FUNCTION: SHH360 0x82dc94e8

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_IdleToWalkF) // FUNCTION: SHH 0x10aa2b50 // FUNCTION: SHH360 0x82dc2f58
	m_defaultCategory.Set(_sqcat_walk);
	m_animName = "AMN_HF_IdleTransToWalkF";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_IdleToWalkF) // FUNCTION: SHH 0x10aa2b80 // FUNCTION: SHH360 0x82dc2f78
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa2e10 // FUNCTION: SHH360 0x82dbd980
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_HF_WalkF, 0, 10, false);) // FUNCTION: SHH 0x10aa2e30 // FUNCTION: SHH360 0x82dbd988


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10aa2e60 // FUNCTION: SHH360 0x82dbd9a8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(17, 17, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa2e80 // FUNCTION: SHH360 0x82dbd9b0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(18, 24, -1), ) // FUNCTION: SHH 0x10aa2f70 // FUNCTION: SHH360 0x82dbda40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(25, 25, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa2f90 // FUNCTION: SHH360 0x82dbda48

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(26, 46, -1), ) // FUNCTION: SHH 0x10aa3080 // FUNCTION: SHH360 0x82dbdad8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(47, 47, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa30a0 // FUNCTION: SHH360 0x82dbdae0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(48, -1, -1), ) // FUNCTION: SHH 0x10aa3190 // FUNCTION: SHH360 0x82dbdb70
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_IdleToWalkF, char_script_Amnion) // FUNCTION: SHH 0x10aa31b0 // FUNCTION: SHH360 0x82dbdb78

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_IdleToWalkF) // FUNCTION: SHH360 0x82dc9550

short sq_idx_Amnion_HF_IdleToWalkB;
SCRIPT_SEQUENCE(seq_Amnion_HF_IdleToWalkB, char_script_Amnion, "Amnion_HF_IdleToWalkB", sq_idx_Amnion_HF_IdleToWalkB) // FUNCTION: SHH 0x10aa31e0 // FUNCTION: SHH360 0x82dc95a0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_IdleToWalkB) // FUNCTION: SHH 0x10aa3230 // FUNCTION: SHH360 0x82dc31e0
	m_defaultCategory.Set(_sqcat_walk);
	m_animName = "AMN_HF_IdleTransToWalkB";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_IdleToWalkB) // FUNCTION: SHH 0x10aa3270 // FUNCTION: SHH360 0x82dc3208
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkB, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa3310 // FUNCTION: SHH360 0x82dbdb80
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkB, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_HF_WalkB, 0, 10, false);) // FUNCTION: SHH 0x10aa3330 // FUNCTION: SHH360 0x82dbdb88


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkB, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa3360 // FUNCTION: SHH360 0x82dbdba8
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_IdleToWalkB, char_script_Amnion) // FUNCTION: SHH 0x10aa3380 // FUNCTION: SHH360 0x82dbdbb0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_IdleToWalkB) // FUNCTION: SHH360 0x82dc9608

short sq_idx_Amnion_HF_IdleToWalkL;
SCRIPT_SEQUENCE(seq_Amnion_HF_IdleToWalkL, char_script_Amnion, "Amnion_HF_IdleToWalkL", sq_idx_Amnion_HF_IdleToWalkL) // FUNCTION: SHH 0x10aa33b0 // FUNCTION: SHH360 0x82dc9658

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_IdleToWalkL) // FUNCTION: SHH 0x10aa3400 // FUNCTION: SHH360 0x82dc32c8
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_IdleToWalkL) // FUNCTION: SHH 0x10aa3430 // FUNCTION: SHH360 0x82dc32e8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa34b0 // FUNCTION: SHH360 0x82dbdbb8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa34d0 // FUNCTION: SHH360 0x82dbdbc0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_IdleToWalkL, char_script_Amnion) // FUNCTION: SHH 0x10aa34f0 // FUNCTION: SHH360 0x82dbdbc8

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_IdleToWalkL) // FUNCTION: SHH360 0x82dc96c0

short sq_idx_Amnion_HF_IdleToWalkR;
SCRIPT_SEQUENCE(seq_Amnion_HF_IdleToWalkR, char_script_Amnion, "Amnion_HF_IdleToWalkR", sq_idx_Amnion_HF_IdleToWalkR) // FUNCTION: SHH 0x10aa3520 // FUNCTION: SHH360 0x82dc9710

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_IdleToWalkR) // FUNCTION: SHH 0x10aa3570 // FUNCTION: SHH360 0x82dc3390
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_IdleToWalkR) // FUNCTION: SHH 0x10aa35a0 // FUNCTION: SHH360 0x82dc33b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa3620 // FUNCTION: SHH360 0x82dbdbd0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_IdleToWalkR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa3640 // FUNCTION: SHH360 0x82dbdbd8
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_IdleToWalkR, char_script_Amnion) // FUNCTION: SHH 0x10aa3660 // FUNCTION: SHH360 0x82dbdbe0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_IdleToWalkR) // FUNCTION: SHH360 0x82dc9778

short sq_idx_Amnion_HF_WalkF;
SCRIPT_SEQUENCE(seq_Amnion_HF_WalkF, char_script_Amnion, "Amnion_HF_WalkF", sq_idx_Amnion_HF_WalkF) // FUNCTION: SHH 0x10aa3690 // FUNCTION: SHH360 0x82dc97c8

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_WalkF) // FUNCTION: SHH 0x10aa36e0 // FUNCTION: SHH360 0x82dc3458
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "AMN_HF_WalkF";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_WalkF) // FUNCTION: SHH 0x10aa3710 // FUNCTION: SHH360 0x82dc3480
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa3b60 // FUNCTION: SHH360 0x82dbdbe8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(0, 7, -1), ) // FUNCTION: SHH 0x10aa3b80 // FUNCTION: SHH360 0x82dbdbf0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(8, 8, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa3ba0 // FUNCTION: SHH360 0x82dbdbf8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(9, 29, -1), ) // FUNCTION: SHH 0x10aa3c90 // FUNCTION: SHH360 0x82dbdc88
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(30, 30, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa3cb0 // FUNCTION: SHH360 0x82dbdc90

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(31, 41, -1), ) // FUNCTION: SHH 0x10aa3da0 // FUNCTION: SHH360 0x82dbdd20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa3dc0 // FUNCTION: SHH360 0x82dbdd28

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(43, 44, -1), ) // FUNCTION: SHH 0x10aa3eb0 // FUNCTION: SHH360 0x82dbddb8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa3ed0 // FUNCTION: SHH360 0x82dbddc0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(46, 72, -1), ) // FUNCTION: SHH 0x10aa3fc0 // FUNCTION: SHH360 0x82dbde50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(73, 73, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa3fe0 // FUNCTION: SHH360 0x82dbde58

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(74, 81, -1), ) // FUNCTION: SHH 0x10aa40d0 // FUNCTION: SHH360 0x82dbdee8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(82, 82, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa40f0 // FUNCTION: SHH360 0x82dbdef0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkF, char_script_Amnion, TFrameRangeCondition condition(83, -1, -1), ) // FUNCTION: SHH 0x10aa41e0 // FUNCTION: SHH360 0x82dbdf80
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_WalkF, char_script_Amnion) // FUNCTION: SHH 0x10aa4200 // FUNCTION: SHH360 0x82dbdf88

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_WalkF) // FUNCTION: SHH360 0x82dc9830

short sq_idx_Amnion_HF_WalkB;
SCRIPT_SEQUENCE(seq_Amnion_HF_WalkB, char_script_Amnion, "Amnion_HF_WalkB", sq_idx_Amnion_HF_WalkB) // FUNCTION: SHH 0x10aa4230 // FUNCTION: SHH360 0x82dc9880

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_WalkB) // FUNCTION: SHH 0x10aa4280 // FUNCTION: SHH360 0x82dc3888
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "AMN_HF_WalkB";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_WalkB) // FUNCTION: SHH 0x10aa42c0 // FUNCTION: SHH360 0x82dc38c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkB, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa4340 // FUNCTION: SHH360 0x82dbdf90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkB, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa4360 // FUNCTION: SHH360 0x82dbdf98
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_WalkB, char_script_Amnion) // FUNCTION: SHH 0x10aa4380 // FUNCTION: SHH360 0x82dbdfa0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_WalkB) // FUNCTION: SHH360 0x82dc98e8

short sq_idx_Amnion_HF_WalkL;
SCRIPT_SEQUENCE(seq_Amnion_HF_WalkL, char_script_Amnion, "Amnion_HF_WalkL", sq_idx_Amnion_HF_WalkL) // FUNCTION: SHH 0x10aa43b0 // FUNCTION: SHH360 0x82dc9938

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_WalkL) // FUNCTION: SHH 0x10aa4400 // FUNCTION: SHH360 0x82dc3968
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_WalkL) // FUNCTION: SHH 0x10aa4430 // FUNCTION: SHH360 0x82dc3988
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa44b0 // FUNCTION: SHH360 0x82dbdfa8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa44d0 // FUNCTION: SHH360 0x82dbdfb0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_WalkL, char_script_Amnion) // FUNCTION: SHH 0x10aa44f0 // FUNCTION: SHH360 0x82dbdfb8

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_WalkL) // FUNCTION: SHH360 0x82dc99a0

short sq_idx_Amnion_HF_WalkR;
SCRIPT_SEQUENCE(seq_Amnion_HF_WalkR, char_script_Amnion, "Amnion_HF_WalkR", sq_idx_Amnion_HF_WalkR) // FUNCTION: SHH 0x10aa4520 // FUNCTION: SHH360 0x82dc99f0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_WalkR) // FUNCTION: SHH 0x10aa4570 // FUNCTION: SHH360 0x82dc3a30
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_WalkR) // FUNCTION: SHH 0x10aa45a0 // FUNCTION: SHH360 0x82dc3a50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa4620 // FUNCTION: SHH360 0x82dbdfc0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_WalkR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa4640 // FUNCTION: SHH360 0x82dbdfc8
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_WalkR, char_script_Amnion) // FUNCTION: SHH 0x10aa4660 // FUNCTION: SHH360 0x82dbdfd0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_WalkR) // FUNCTION: SHH360 0x82dc9a58

short sq_idx_Amnion_HF_TurnL90;
SCRIPT_SEQUENCE(seq_Amnion_HF_TurnL90, char_script_Amnion, "Amnion_HF_TurnL90", sq_idx_Amnion_HF_TurnL90) // FUNCTION: SHH 0x10aa4690 // FUNCTION: SHH360 0x82dc9aa8

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_TurnL90) // FUNCTION: SHH 0x10aa46e0 // FUNCTION: SHH360 0x82dc3af8
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_HF_TurnL90";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_TurnL90) // FUNCTION: SHH 0x10aa4710 // FUNCTION: SHH360 0x82dc3b18
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa4f60 // FUNCTION: SHH360 0x82dbdfd8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aa4f80 // FUNCTION: SHH360 0x82dbdfe0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(0, 13, -1), ) // FUNCTION: SHH 0x10aa4fb0 // FUNCTION: SHH360 0x82dbdff0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(14, 14, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa4fd0 // FUNCTION: SHH360 0x82dbdff8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(15, 35, -1), ) // FUNCTION: SHH 0x10aa50c0 // FUNCTION: SHH360 0x82dbe088
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(36, 36, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa50e0 // FUNCTION: SHH360 0x82dbe090

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(37, 47, -1), ) // FUNCTION: SHH 0x10aa51d0 // FUNCTION: SHH360 0x82dbe120
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(48, 48, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa51f0 // FUNCTION: SHH360 0x82dbe128

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(49, 53, -1), ) // FUNCTION: SHH 0x10aa52e0 // FUNCTION: SHH360 0x82dbe1b8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(54, 54, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa5300 // FUNCTION: SHH360 0x82dbe1c0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(55, 69, -1), ) // FUNCTION: SHH 0x10aa53f0 // FUNCTION: SHH360 0x82dbe250
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(70, 70, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa5410 // FUNCTION: SHH360 0x82dbe258

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(71, 86, -1), ) // FUNCTION: SHH 0x10aa5500 // FUNCTION: SHH360 0x82dbe2e8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(87, 87, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa5520 // FUNCTION: SHH360 0x82dbe2f0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(88, 104, -1), ) // FUNCTION: SHH 0x10aa5610 // FUNCTION: SHH360 0x82dbe380
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(105, 105, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa5630 // FUNCTION: SHH360 0x82dbe388

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(106, 108, -1), ) // FUNCTION: SHH 0x10aa5720 // FUNCTION: SHH360 0x82dbe418
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(109, 109, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa5740 // FUNCTION: SHH360 0x82dbe420

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(110, 114, -1), ) // FUNCTION: SHH 0x10aa5830 // FUNCTION: SHH360 0x82dbe4b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(115, 115, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa5850 // FUNCTION: SHH360 0x82dbe4b8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(116, 126, -1), ) // FUNCTION: SHH 0x10aa5940 // FUNCTION: SHH360 0x82dbe548
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(127, 127, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa5960 // FUNCTION: SHH360 0x82dbe550

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(128, 137, -1), ) // FUNCTION: SHH 0x10aa5a50 // FUNCTION: SHH360 0x82dbe5e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(138, 138, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa5a70 // FUNCTION: SHH360 0x82dbe5e8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(139, 146, -1), ) // FUNCTION: SHH 0x10aa5b60 // FUNCTION: SHH360 0x82dbe678
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(147, 147, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa5b80 // FUNCTION: SHH360 0x82dbe680


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(148, -1, -1), ) // FUNCTION: SHH 0x10aa5d20 // FUNCTION: SHH360 0x82dbe788
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_TurnL90, char_script_Amnion) // FUNCTION: SHH 0x10aa5d40 // FUNCTION: SHH360 0x82dbe790

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_TurnL90) // FUNCTION: SHH360 0x82dc9b10

short sq_idx_Amnion_HF_TurnR90;
SCRIPT_SEQUENCE(seq_Amnion_HF_TurnR90, char_script_Amnion, "Amnion_HF_TurnR90", sq_idx_Amnion_HF_TurnR90) // FUNCTION: SHH 0x10aa5d70 // FUNCTION: SHH360 0x82dc9b60

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_TurnR90) // FUNCTION: SHH 0x10aa5dc0 // FUNCTION: SHH360 0x82dc42b0
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_HF_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_TurnR90) // FUNCTION: SHH 0x10aa5df0 // FUNCTION: SHH360 0x82dc42d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa65a0 // FUNCTION: SHH360 0x82dbe798
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aa65c0 // FUNCTION: SHH360 0x82dbe7a0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10aa65f0 // FUNCTION: SHH360 0x82dbe7b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(20, 20, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa6610 // FUNCTION: SHH360 0x82dbe7b8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(21, 41, -1), ) // FUNCTION: SHH 0x10aa6700 // FUNCTION: SHH360 0x82dbe848
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa6720 // FUNCTION: SHH360 0x82dbe850


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(43, 58, -1), ) // FUNCTION: SHH 0x10aa68c0 // FUNCTION: SHH360 0x82dbe958
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(59, 59, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa68e0 // FUNCTION: SHH360 0x82dbe960

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(60, 76, -1), ) // FUNCTION: SHH 0x10aa69d0 // FUNCTION: SHH360 0x82dbe9f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(77, 77, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa69f0 // FUNCTION: SHH360 0x82dbe9f8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(78, 79, -1), ) // FUNCTION: SHH 0x10aa6ae0 // FUNCTION: SHH360 0x82dbea88
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(80, 80, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa6b00 // FUNCTION: SHH360 0x82dbea90

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(81, 94, -1), ) // FUNCTION: SHH 0x10aa6bf0 // FUNCTION: SHH360 0x82dbeb20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(95, 95, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa6c10 // FUNCTION: SHH360 0x82dbeb28

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(96, 96, 0), ) // FUNCTION: SHH 0x10aa6d00 // FUNCTION: SHH360 0x82dbebb8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(97, 97, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa6d20 // FUNCTION: SHH360 0x82dbebc0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(98, 112, -1), ) // FUNCTION: SHH 0x10aa6e10 // FUNCTION: SHH360 0x82dbec50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(113, 113, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa6e30 // FUNCTION: SHH360 0x82dbec58

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(114, 121, -1), ) // FUNCTION: SHH 0x10aa6f20 // FUNCTION: SHH360 0x82dbece8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(122, 122, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa6f40 // FUNCTION: SHH360 0x82dbecf0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(123, 136, -1), ) // FUNCTION: SHH 0x10aa7030 // FUNCTION: SHH360 0x82dbed80
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(137, 137, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa7050 // FUNCTION: SHH360 0x82dbed88

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(138, 143, -1), ) // FUNCTION: SHH 0x10aa7140 // FUNCTION: SHH360 0x82dbee18
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(144, 144, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa7160 // FUNCTION: SHH360 0x82dbee20


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(145, -1, -1), ) // FUNCTION: SHH 0x10aa7250 // FUNCTION: SHH360 0x82dbeeb0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_TurnR90, char_script_Amnion) // FUNCTION: SHH 0x10aa7270 // FUNCTION: SHH360 0x82dbeeb8

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_TurnR90) // FUNCTION: SHH360 0x82dc9bc8

short sq_idx_Amnion_HF_TurnL180;
SCRIPT_SEQUENCE(seq_Amnion_HF_TurnL180, char_script_Amnion, "Amnion_HF_TurnL180", sq_idx_Amnion_HF_TurnL180) // FUNCTION: SHH 0x10aa72a0 // FUNCTION: SHH360 0x82dc9c18

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_TurnL180) // FUNCTION: SHH 0x10aa72f0 // FUNCTION: SHH360 0x82dc49d0
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_HF_TurnL180";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_TurnL180) // FUNCTION: SHH 0x10aa7320 // FUNCTION: SHH360 0x82dc49f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa8130 // FUNCTION: SHH360 0x82dbeec0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aa8150 // FUNCTION: SHH360 0x82dbeec8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(0, 9, -1), ) // FUNCTION: SHH 0x10aa8180 // FUNCTION: SHH360 0x82dbeed8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(10, 10, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa81a0 // FUNCTION: SHH360 0x82dbeee0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(11, 23, -1), ) // FUNCTION: SHH 0x10aa8290 // FUNCTION: SHH360 0x82dbef70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(24, 24, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa82b0 // FUNCTION: SHH360 0x82dbef78

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(25, 29, -1), ) // FUNCTION: SHH 0x10aa83a0 // FUNCTION: SHH360 0x82dbf008
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(30, 30, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa83c0 // FUNCTION: SHH360 0x82dbf010


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(31, 41, -1), ) // FUNCTION: SHH 0x10aa8560 // FUNCTION: SHH360 0x82dbf118
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa8580 // FUNCTION: SHH360 0x82dbf120

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(43, 48, -1), ) // FUNCTION: SHH 0x10aa8670 // FUNCTION: SHH360 0x82dbf1b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa8690 // FUNCTION: SHH360 0x82dbf1b8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(50, 57, -1), ) // FUNCTION: SHH 0x10aa8780 // FUNCTION: SHH360 0x82dbf248
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(58, 58, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa87a0 // FUNCTION: SHH360 0x82dbf250

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(59, 63, -1), ) // FUNCTION: SHH 0x10aa8890 // FUNCTION: SHH360 0x82dbf2e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(64, 64, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa88b0 // FUNCTION: SHH360 0x82dbf2e8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(65, 66, -1), ) // FUNCTION: SHH 0x10aa89a0 // FUNCTION: SHH360 0x82dbf378
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(67, 67, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa89c0 // FUNCTION: SHH360 0x82dbf380

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(68, 74, -1), ) // FUNCTION: SHH 0x10aa8ab0 // FUNCTION: SHH360 0x82dbf410
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(75, 75, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa8ad0 // FUNCTION: SHH360 0x82dbf418

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(76, 78, -1), ) // FUNCTION: SHH 0x10aa8bc0 // FUNCTION: SHH360 0x82dbf4a8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(79, 79, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa8be0 // FUNCTION: SHH360 0x82dbf4b0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(80, 84, -1), ) // FUNCTION: SHH 0x10aa8cd0 // FUNCTION: SHH360 0x82dbf540
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(85, 85, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa8cf0 // FUNCTION: SHH360 0x82dbf548

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(86, 86, 0), ) // FUNCTION: SHH 0x10aa8de0 // FUNCTION: SHH360 0x82dbf5d8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(87, 87, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aa8e00 // FUNCTION: SHH360 0x82dbf5e0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(88, 99, -1), ) // FUNCTION: SHH 0x10aa8ef0 // FUNCTION: SHH360 0x82dbf670
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(100, 100, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa8f10 // FUNCTION: SHH360 0x82dbf678

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(101, 110, -1), ) // FUNCTION: SHH 0x10aa9000 // FUNCTION: SHH360 0x82dbf708
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(111, 111, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa9020 // FUNCTION: SHH360 0x82dbf710

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(112, 128, -1), ) // FUNCTION: SHH 0x10aa9110 // FUNCTION: SHH360 0x82dbf7a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(129, 129, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa9130 // FUNCTION: SHH360 0x82dbf7a8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(130, 135, -1), ) // FUNCTION: SHH 0x10aa92d0 // FUNCTION: SHH360 0x82dbf8b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(136, 136, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa92f0 // FUNCTION: SHH360 0x82dbf8b8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(137, 150, -1), ) // FUNCTION: SHH 0x10aa93e0 // FUNCTION: SHH360 0x82dbf948
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(151, 151, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aa9400 // FUNCTION: SHH360 0x82dbf950

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(152, 153, -1), ) // FUNCTION: SHH 0x10aa94f0 // FUNCTION: SHH360 0x82dbf9e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(154, 154, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aa9510 // FUNCTION: SHH360 0x82dbf9e8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(155, 162, -1), ) // FUNCTION: SHH 0x10aa9600 // FUNCTION: SHH360 0x82dbfa78
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(163, 163, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aa9620 // FUNCTION: SHH360 0x82dbfa80

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(164, 164, 0), ) // FUNCTION: SHH 0x10aa9710 // FUNCTION: SHH360 0x82dbfb10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(165, 165, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aa9730 // FUNCTION: SHH360 0x82dbfb18

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(166, 170, -1), ) // FUNCTION: SHH 0x10aa9820 // FUNCTION: SHH360 0x82dbfba8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(171, 171, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aa9840 // FUNCTION: SHH360 0x82dbfbb0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(172, -1, -1), ) // FUNCTION: SHH 0x10aa9930 // FUNCTION: SHH360 0x82dbfc40
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_TurnL180, char_script_Amnion) // FUNCTION: SHH 0x10aa9950 // FUNCTION: SHH360 0x82dbfc48

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_TurnL180) // FUNCTION: SHH360 0x82dc9c80

short sq_idx_Amnion_HF_TurnR180;
SCRIPT_SEQUENCE(seq_Amnion_HF_TurnR180, char_script_Amnion, "Amnion_HF_TurnR180", sq_idx_Amnion_HF_TurnR180) // FUNCTION: SHH 0x10aa9980 // FUNCTION: SHH360 0x82dc9cd0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_TurnR180) // FUNCTION: SHH 0x10aa99d0 // FUNCTION: SHH360 0x82dc56b8
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_HF_TurnR180";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_TurnR180) // FUNCTION: SHH 0x10aa9a00 // FUNCTION: SHH360 0x82dc56d8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aaa860 // FUNCTION: SHH360 0x82dbfc50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aaa880 // FUNCTION: SHH360 0x82dbfc58


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(0, 9, -1), ) // FUNCTION: SHH 0x10aaa8b0 // FUNCTION: SHH360 0x82dbfc68
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(10, 10, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aaa8d0 // FUNCTION: SHH360 0x82dbfc70

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(11, 19, -1), ) // FUNCTION: SHH 0x10aaa9c0 // FUNCTION: SHH360 0x82dbfd00
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(20, 20, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aaa9e0 // FUNCTION: SHH360 0x82dbfd08

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(21, 23, -1), ) // FUNCTION: SHH 0x10aaaad0 // FUNCTION: SHH360 0x82dbfd98
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(24, 24, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aaaaf0 // FUNCTION: SHH360 0x82dbfda0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(25, 43, -1), ) // FUNCTION: SHH 0x10aaabe0 // FUNCTION: SHH360 0x82dbfe30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(44, 44, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aaac00 // FUNCTION: SHH360 0x82dbfe38

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), ) // FUNCTION: SHH 0x10aaacf0 // FUNCTION: SHH360 0x82dbfec8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aaad10 // FUNCTION: SHH360 0x82dbfed0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(47, 51, -1), ) // FUNCTION: SHH 0x10aaae00 // FUNCTION: SHH360 0x82dbff60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(52, 52, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aaae20 // FUNCTION: SHH360 0x82dbff68

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(53, 59, -1), ) // FUNCTION: SHH 0x10aaaf10 // FUNCTION: SHH360 0x82dbfff8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(60, 60, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aaaf30 // FUNCTION: SHH360 0x82dc0000

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(61, 65, -1), ) // FUNCTION: SHH 0x10aab020 // FUNCTION: SHH360 0x82dc0090
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(66, 66, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aab040 // FUNCTION: SHH360 0x82dc0098

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(67, 69, -1), ) // FUNCTION: SHH 0x10aab130 // FUNCTION: SHH360 0x82dc0128
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(70, 70, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aab150 // FUNCTION: SHH360 0x82dc0130

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(71, 76, -1), ) // FUNCTION: SHH 0x10aab240 // FUNCTION: SHH360 0x82dc01c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(78, 78, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aab260 // FUNCTION: SHH360 0x82dc01c8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(79, 81, -1), ) // FUNCTION: SHH 0x10aab350 // FUNCTION: SHH360 0x82dc0258
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(82, 82, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aab370 // FUNCTION: SHH360 0x82dc0260

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(83, 85, -1), ) // FUNCTION: SHH 0x10aab460 // FUNCTION: SHH360 0x82dc02f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(86, 86, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aab480 // FUNCTION: SHH360 0x82dc02f8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(87, 90, -1), ) // FUNCTION: SHH 0x10aab570 // FUNCTION: SHH360 0x82dc0388
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(91, 91, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aab590 // FUNCTION: SHH360 0x82dc0390

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(92, 110, -1), ) // FUNCTION: SHH 0x10aab680 // FUNCTION: SHH360 0x82dc0420
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(111, 111, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aab6a0 // FUNCTION: SHH360 0x82dc0428

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(112, 115, -1), ) // FUNCTION: SHH 0x10aab790 // FUNCTION: SHH360 0x82dc04b8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(116, 116, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aab7b0 // FUNCTION: SHH360 0x82dc04c0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(117, 134, -1), ) // FUNCTION: SHH 0x10aab8a0 // FUNCTION: SHH360 0x82dc0550
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(135, 135, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aab8c0 // FUNCTION: SHH360 0x82dc0558

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(136, 136, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aab9b0 // FUNCTION: SHH360 0x82dc05e8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(137, 142, -1), ) // FUNCTION: SHH 0x10aabaa0 // FUNCTION: SHH360 0x82dc0678
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(143, 143, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aabac0 // FUNCTION: SHH360 0x82dc0680

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(144, 145, -1), ) // FUNCTION: SHH 0x10aabbb0 // FUNCTION: SHH360 0x82dc0710
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(146, 146, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd"));) // FUNCTION: SHH 0x10aabbd0 // FUNCTION: SHH360 0x82dc0718

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(147, 153, -1), ) // FUNCTION: SHH 0x10aabcc0 // FUNCTION: SHH360 0x82dc07a8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(154, 154, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aabce0 // FUNCTION: SHH360 0x82dc07b0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(155, 166, -1), ) // FUNCTION: SHH 0x10aabdd0 // FUNCTION: SHH360 0x82dc0840
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(167, 167, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aabdf0 // FUNCTION: SHH360 0x82dc0848

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(168, 168, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10aabee0 // FUNCTION: SHH360 0x82dc08d8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(169, 169, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aabfd0 // FUNCTION: SHH360 0x82dc0968

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(170, -1, -1), ) // FUNCTION: SHH 0x10aac0c0 // FUNCTION: SHH360 0x82dc09f8
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_TurnR180, char_script_Amnion) // FUNCTION: SHH 0x10aac0e0 // FUNCTION: SHH360 0x82dc0a00

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_TurnR180) // FUNCTION: SHH360 0x82dc9d38

short sq_idx_Amnion_HF_RArmImpale_StuckIdle;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, "Amnion_HF_RArmImpale_StuckIdle", sq_idx_Amnion_HF_RArmImpale_StuckIdle) // FUNCTION: SHH 0x10aac110 // FUNCTION: SHH360 0x82dc9d88

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmImpale_StuckIdle) // FUNCTION: SHH 0x10aac160 // FUNCTION: SHH360 0x82dc63e8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmStuck_Idle";
	m_speed = 0.85f;


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmImpale_StuckIdle) // FUNCTION: SHH 0x10aac1c0 // FUNCTION: SHH360 0x82dc6438
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aac420 // FUNCTION: SHH360 0x82dc0a08
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10aac440 // FUNCTION: SHH360 0x82dc0a10


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10aac470 // FUNCTION: SHH360 0x82dc0a20



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TFrameRangeCondition condition(0, 0, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10aac4a0 // FUNCTION: SHH360 0x82dc0a30

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TFrameRangeCondition condition(1, 5, -1), ) // FUNCTION: SHH 0x10aac4d0 // FUNCTION: SHH360 0x82dc0a48
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TFrameRangeCondition condition(6, 6, 0), c.Anim_SetSpeed(0.85f, 0);) // FUNCTION: SHH 0x10aac4f0 // FUNCTION: SHH360 0x82dc0a50

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TFrameRangeCondition condition(7, 114, -1), ) // FUNCTION: SHH 0x10aac520 // FUNCTION: SHH360 0x82dc0a68
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TFrameRangeCondition condition(115, 115, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10aac540 // FUNCTION: SHH360 0x82dc0a70

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion, TFrameRangeCondition condition(116, -1, -1), ) // FUNCTION: SHH 0x10aac570 // FUNCTION: SHH360 0x82dc0a88
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmImpale_StuckIdle, char_script_Amnion) // FUNCTION: SHH 0x10aac590 // FUNCTION: SHH360 0x82dc0a90
	float rCurTime = TGO::GetTotalElapsedGameTime();
	if (rCurTime > c.rStartStunTime + 10.0f)
	{
		c.Blend(sq_idx_Amnion_HF_RArmStuckToIdle, 0, 10, false);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmImpale_StuckIdle) // FUNCTION: SHH360 0x82dc9df0

short sq_idx_Amnion_HF_RArmImpale_StuckFlurry;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmImpale_StuckFlurry, char_script_Amnion, "Amnion_HF_RArmImpale_StuckFlurry", sq_idx_Amnion_HF_RArmImpale_StuckFlurry) // FUNCTION: SHH 0x10aac600 // FUNCTION: SHH360 0x82dc9e40

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmImpale_StuckFlurry) // FUNCTION: SHH 0x10aac650 // FUNCTION: SHH360 0x82dc6668
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmStuck_Flurry";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmImpale_StuckFlurry) // FUNCTION: SHH 0x10aac6a0 // FUNCTION: SHH360 0x82dc66b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckFlurry, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aac720 // FUNCTION: SHH360 0x82dc0af8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_StuckFlurry, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aac740 // FUNCTION: SHH360 0x82dc0b00
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmImpale_StuckFlurry, char_script_Amnion) // FUNCTION: SHH 0x10aac760 // FUNCTION: SHH360 0x82dc0b08

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmImpale_StuckFlurry) // FUNCTION: SHH360 0x82dc9ea8

short sq_idx_Amnion_HF_RArmStuckToIdle;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, "Amnion_HF_RArmStuckToIdle", sq_idx_Amnion_HF_RArmStuckToIdle) // FUNCTION: SHH 0x10aac790 // FUNCTION: SHH360 0x82dc9ef8

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmStuckToIdle) // FUNCTION: SHH 0x10aac7e0 // FUNCTION: SHH360 0x82dc6758
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmStuckToIdleN";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmStuckToIdle) // FUNCTION: SHH 0x10aac810 // FUNCTION: SHH360 0x82dc6778
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aac990 // FUNCTION: SHH360 0x82dc0b10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10aac9b0 // FUNCTION: SHH360 0x82dc0b18


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10aac9f0 // FUNCTION: SHH360 0x82dc0b40


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aaca10 // FUNCTION: SHH360 0x82dc0b50


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x10aaca40 // FUNCTION: SHH360 0x82dc0b60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TFrameRangeCondition condition(18, 18, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_PULLOUT")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("rightTopHand"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10aaca60 // FUNCTION: SHH360 0x82dc0b68



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x10aacb40 // FUNCTION: SHH360 0x82dc0c08
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmStuckToIdle, char_script_Amnion) // FUNCTION: SHH 0x10aacb60 // FUNCTION: SHH360 0x82dc0c10

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmStuckToIdle) // FUNCTION: SHH360 0x82dc9f60




short sq_idx_Amnion_BF_Idle;
SCRIPT_SEQUENCE(seq_Amnion_BF_Idle, char_script_Amnion, "Amnion_BF_Idle", sq_idx_Amnion_BF_Idle) // FUNCTION: SHH 0x10aacb90 // FUNCTION: SHH360 0x82dc9fb0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_Idle) // FUNCTION: SHH 0x10aacbe0 // FUNCTION: SHH360 0x82dc68e8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "AMN_BF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_Idle) // FUNCTION: SHH 0x10aacc20 // FUNCTION: SHH360 0x82dc6920






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Idle, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aacca0 // FUNCTION: SHH360 0x82dc0c18
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Idle, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aaccc0 // FUNCTION: SHH360 0x82dc0c20
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_Idle, char_script_Amnion) // FUNCTION: SHH 0x10aacce0 // FUNCTION: SHH360 0x82dc0c28

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_Idle) // FUNCTION: SHH360 0x82dca018

short sq_idx_Amnion_BF_IdleToWalkF;
SCRIPT_SEQUENCE(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, "Amnion_BF_IdleToWalkF", sq_idx_Amnion_BF_IdleToWalkF) // FUNCTION: SHH 0x10aacd10 // FUNCTION: SHH360 0x82dca068

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_IdleToWalkF) // FUNCTION: SHH 0x10aacd60 // FUNCTION: SHH360 0x82dc69c8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);
	m_animName = "AMN_BF_IdleTransToWalkF";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_IdleToWalkF) // FUNCTION: SHH 0x10aacd90 // FUNCTION: SHH360 0x82dc69f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aad020 // FUNCTION: SHH360 0x82dc0c30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_WalkF, 0, 10, false);) // FUNCTION: SHH 0x10aad040 // FUNCTION: SHH360 0x82dc0c38


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(0, 22, -1), ) // FUNCTION: SHH 0x10aad070 // FUNCTION: SHH360 0x82dc0c58
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(23, 23, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aad090 // FUNCTION: SHH360 0x82dc0c60

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(24, 43, -1), ) // FUNCTION: SHH 0x10aad180 // FUNCTION: SHH360 0x82dc0cf0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(44, 44, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aad1a0 // FUNCTION: SHH360 0x82dc0cf8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(45, 63, -1), ) // FUNCTION: SHH 0x10aad290 // FUNCTION: SHH360 0x82dc0d88
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(64, 64, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aad2b0 // FUNCTION: SHH360 0x82dc0d90

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkF, char_script_Amnion, TFrameRangeCondition condition(65, -1, -1), ) // FUNCTION: SHH 0x10aad3a0 // FUNCTION: SHH360 0x82dc0e20
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_IdleToWalkF, char_script_Amnion) // FUNCTION: SHH 0x10aad3c0 // FUNCTION: SHH360 0x82dc0e28

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_IdleToWalkF) // FUNCTION: SHH360 0x82dca0d0

short sq_idx_Amnion_BF_IdleToWalkB;
SCRIPT_SEQUENCE(seq_Amnion_BF_IdleToWalkB, char_script_Amnion, "Amnion_BF_IdleToWalkB", sq_idx_Amnion_BF_IdleToWalkB) // FUNCTION: SHH 0x10aad3f0 // FUNCTION: SHH360 0x82dca120

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_IdleToWalkB) // FUNCTION: SHH 0x10aad440 // FUNCTION: SHH360 0x82dc6c58
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_IdleTransToWalkB";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_IdleToWalkB) // FUNCTION: SHH 0x10aad480 // FUNCTION: SHH360 0x82dc6c90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkB, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aad520 // FUNCTION: SHH360 0x82dc0e30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkB, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_WalkB, 0, 10, false);) // FUNCTION: SHH 0x10aad540 // FUNCTION: SHH360 0x82dc0e38


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkB, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aad570 // FUNCTION: SHH360 0x82dc0e58
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_IdleToWalkB, char_script_Amnion) // FUNCTION: SHH 0x10aad590 // FUNCTION: SHH360 0x82dc0e60

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_IdleToWalkB) // FUNCTION: SHH360 0x82dca188

short sq_idx_Amnion_BF_IdleToWalkL;
SCRIPT_SEQUENCE(seq_Amnion_BF_IdleToWalkL, char_script_Amnion, "Amnion_BF_IdleToWalkL", sq_idx_Amnion_BF_IdleToWalkL) // FUNCTION: SHH 0x10aad5c0 // FUNCTION: SHH360 0x82dca1d8

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_IdleToWalkL) // FUNCTION: SHH 0x10aad610 // FUNCTION: SHH360 0x82dc6d50
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_IdleToWalkL) // FUNCTION: SHH 0x10aad640 // FUNCTION: SHH360 0x82dc6d78
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aad6c0 // FUNCTION: SHH360 0x82dc0e68
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aad6e0 // FUNCTION: SHH360 0x82dc0e70
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_IdleToWalkL, char_script_Amnion) // FUNCTION: SHH 0x10aad700 // FUNCTION: SHH360 0x82dc0e78

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_IdleToWalkL) // FUNCTION: SHH360 0x82dca240

short sq_idx_Amnion_BF_IdleToWalkR;
SCRIPT_SEQUENCE(seq_Amnion_BF_IdleToWalkR, char_script_Amnion, "Amnion_BF_IdleToWalkR", sq_idx_Amnion_BF_IdleToWalkR) // FUNCTION: SHH 0x10aad730 // FUNCTION: SHH360 0x82dca290

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_IdleToWalkR) // FUNCTION: SHH 0x10aad780 // FUNCTION: SHH360 0x82dc6e20
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_IdleToWalkR) // FUNCTION: SHH 0x10aad7b0 // FUNCTION: SHH360 0x82dc6e48
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aad830 // FUNCTION: SHH360 0x82dc0e80
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToWalkR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aad850 // FUNCTION: SHH360 0x82dc0e88
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_IdleToWalkR, char_script_Amnion) // FUNCTION: SHH 0x10aad870 // FUNCTION: SHH360 0x82dc0e90

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_IdleToWalkR) // FUNCTION: SHH360 0x82dca2f8

short sq_idx_Amnion_BF_WalkF;
SCRIPT_SEQUENCE(seq_Amnion_BF_WalkF, char_script_Amnion, "Amnion_BF_WalkF", sq_idx_Amnion_BF_WalkF) // FUNCTION: SHH 0x10aad8a0 // FUNCTION: SHH360 0x82dca348

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_WalkF) // FUNCTION: SHH 0x10aad8f0 // FUNCTION: SHH360 0x82dc6ef0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "AMN_BF_WalkF";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_WalkF) // FUNCTION: SHH 0x10aad930 // FUNCTION: SHH360 0x82dc6f28
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aadc40 // FUNCTION: SHH360 0x82dc0e98
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10aadc60 // FUNCTION: SHH360 0x82dc0ea0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(24, 24, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aadc80 // FUNCTION: SHH360 0x82dc0ea8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(25, 33, -1), ) // FUNCTION: SHH 0x10aadd70 // FUNCTION: SHH360 0x82dc0f38
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(34, 34, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aadd90 // FUNCTION: SHH360 0x82dc0f40

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(35, 63, -1), ) // FUNCTION: SHH 0x10aade80 // FUNCTION: SHH360 0x82dc0fd0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(64, 64, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aadea0 // FUNCTION: SHH360 0x82dc0fd8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(65, 73, -1), ) // FUNCTION: SHH 0x10aadf90 // FUNCTION: SHH360 0x82dc1068
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(74, 74, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aadfb0 // FUNCTION: SHH360 0x82dc1070

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkF, char_script_Amnion, TFrameRangeCondition condition(75, -1, -1), ) // FUNCTION: SHH 0x10aae0a0 // FUNCTION: SHH360 0x82dc1100
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_WalkF, char_script_Amnion) // FUNCTION: SHH 0x10aae0c0 // FUNCTION: SHH360 0x82dc1108

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_WalkF) // FUNCTION: SHH360 0x82dca3b0

short sq_idx_Amnion_BF_WalkB;
SCRIPT_SEQUENCE(seq_Amnion_BF_WalkB, char_script_Amnion, "Amnion_BF_WalkB", sq_idx_Amnion_BF_WalkB) // FUNCTION: SHH 0x10aae0f0 // FUNCTION: SHH360 0x82dca400

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_WalkB) // FUNCTION: SHH 0x10aae140 // FUNCTION: SHH360 0x82dc7208
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_WalkB";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_WalkB) // FUNCTION: SHH 0x10aae190 // FUNCTION: SHH360 0x82dc7248
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkB, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aae210 // FUNCTION: SHH360 0x82dc1110
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkB, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aae230 // FUNCTION: SHH360 0x82dc1118
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_WalkB, char_script_Amnion) // FUNCTION: SHH 0x10aae250 // FUNCTION: SHH360 0x82dc93f8
	if (!c.Target_IsSqCat(TBitField<96>(_sqcat_knockdown, _sqcat_knockedfacedown), 0)) { c.Blend(sq_idx_Amnion_BF_Taunt, 0, 10, false); } c.Rotate_FacePlayer(350.0f, 0, 0.0f);






SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_WalkB) // FUNCTION: SHH360 0x82dca468

short sq_idx_Amnion_BF_WalkL;
SCRIPT_SEQUENCE(seq_Amnion_BF_WalkL, char_script_Amnion, "Amnion_BF_WalkL", sq_idx_Amnion_BF_WalkL) // FUNCTION: SHH 0x10aae2f0 // FUNCTION: SHH360 0x82dca4b8

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_WalkL) // FUNCTION: SHH 0x10aae340 // FUNCTION: SHH360 0x82dc72f0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_WalkL) // FUNCTION: SHH 0x10aae370 // FUNCTION: SHH360 0x82dc7318
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aae3f0 // FUNCTION: SHH360 0x82dc1120
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aae410 // FUNCTION: SHH360 0x82dc1128
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_WalkL, char_script_Amnion) // FUNCTION: SHH 0x10aae430 // FUNCTION: SHH360 0x82dc1130

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_WalkL) // FUNCTION: SHH360 0x82dca520

short sq_idx_Amnion_BF_WalkR;
SCRIPT_SEQUENCE(seq_Amnion_BF_WalkR, char_script_Amnion, "Amnion_BF_WalkR", sq_idx_Amnion_BF_WalkR) // FUNCTION: SHH 0x10aae460 // FUNCTION: SHH360 0x82dca570

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_WalkR) // FUNCTION: SHH 0x10aae4b0 // FUNCTION: SHH360 0x82dc73c0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "AMN_HF_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_WalkR) // FUNCTION: SHH 0x10aae4e0 // FUNCTION: SHH360 0x82dc73e8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aae560 // FUNCTION: SHH360 0x82dc1138
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_WalkR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aae580 // FUNCTION: SHH360 0x82dc1140
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_WalkR, char_script_Amnion) // FUNCTION: SHH 0x10aae5a0 // FUNCTION: SHH360 0x82dc1148

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_WalkR) // FUNCTION: SHH360 0x82dca5d8

short sq_idx_Amnion_BF_TurnL90;
SCRIPT_SEQUENCE(seq_Amnion_BF_TurnL90, char_script_Amnion, "Amnion_BF_TurnL90", sq_idx_Amnion_BF_TurnL90) // FUNCTION: SHH 0x10aae5d0 // FUNCTION: SHH360 0x82dca628

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TurnL90) // FUNCTION: SHH 0x10aae620 // FUNCTION: SHH360 0x82dc7490
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_BF_TurnL90";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TurnL90) // FUNCTION: SHH 0x10aae650 // FUNCTION: SHH360 0x82dc74b8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aaeac0 // FUNCTION: SHH360 0x82dc1150
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aaeae0 // FUNCTION: SHH360 0x82dc1158


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(0, 11, -1), ) // FUNCTION: SHH 0x10aaeb10 // FUNCTION: SHH360 0x82dc1168
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(12, 12, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aaeb30 // FUNCTION: SHH360 0x82dc1170

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(13, 33, -1), ) // FUNCTION: SHH 0x10aaec20 // FUNCTION: SHH360 0x82dc1200
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(34, 34, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aaec40 // FUNCTION: SHH360 0x82dc1208

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(35, 50, -1), ) // FUNCTION: SHH 0x10aaed30 // FUNCTION: SHH360 0x82dc1298
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(51, 51, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aaed50 // FUNCTION: SHH360 0x82dc12a0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(52, 67, -1), ) // FUNCTION: SHH 0x10aaee40 // FUNCTION: SHH360 0x82dc1330
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(68, 68, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aaee60 // FUNCTION: SHH360 0x82dc1338

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(69, 83, -1), ) // FUNCTION: SHH 0x10aaef50 // FUNCTION: SHH360 0x82dc13c8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(84, 84, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aaef70 // FUNCTION: SHH360 0x82dc13d0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(85, 99, -1), ) // FUNCTION: SHH 0x10aaf110 // FUNCTION: SHH360 0x82dc14d8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(100, 100, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aaf130 // FUNCTION: SHH360 0x82dc14e0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL90, char_script_Amnion, TFrameRangeCondition condition(101, -1, -1), ) // FUNCTION: SHH 0x10aaf220 // FUNCTION: SHH360 0x82dc1570
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TurnL90, char_script_Amnion) // FUNCTION: SHH 0x10aaf240 // FUNCTION: SHH360 0x82dc1578

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TurnL90) // FUNCTION: SHH360 0x82dca690

short sq_idx_Amnion_BF_TurnR90;
SCRIPT_SEQUENCE(seq_Amnion_BF_TurnR90, char_script_Amnion, "Amnion_BF_TurnR90", sq_idx_Amnion_BF_TurnR90) // FUNCTION: SHH 0x10aaf270 // FUNCTION: SHH360 0x82dca6e0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TurnR90) // FUNCTION: SHH 0x10aaf2c0 // FUNCTION: SHH360 0x82dc78d8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_BF_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TurnR90) // FUNCTION: SHH 0x10aaf2f0 // FUNCTION: SHH360 0x82dc7900
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aaf7c0 // FUNCTION: SHH360 0x82dc1580
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aaf7e0 // FUNCTION: SHH360 0x82dc1588


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10aaf810 // FUNCTION: SHH360 0x82dc1598
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(13, 13, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aaf830 // FUNCTION: SHH360 0x82dc15a0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(14, 29, -1), ) // FUNCTION: SHH 0x10aaf920 // FUNCTION: SHH360 0x82dc1630
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(30, 30, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aaf940 // FUNCTION: SHH360 0x82dc1638

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(31, 45, -1), ) // FUNCTION: SHH 0x10aafa30 // FUNCTION: SHH360 0x82dc16c8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aafa50 // FUNCTION: SHH360 0x82dc16d0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(47, 63, -1), ) // FUNCTION: SHH 0x10aafb40 // FUNCTION: SHH360 0x82dc1760
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(64, 64, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10aafb60 // FUNCTION: SHH360 0x82dc1768

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(65, 78, -1), ) // FUNCTION: SHH 0x10aafc50 // FUNCTION: SHH360 0x82dc17f8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(79, 79, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10aafc70 // FUNCTION: SHH360 0x82dc1800

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(80, 82, -1), ) // FUNCTION: SHH 0x10aafd60 // FUNCTION: SHH360 0x82dc1890
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(83, 83, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10aafd80 // FUNCTION: SHH360 0x82dc1898

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(84, 103, -1), ) // FUNCTION: SHH 0x10aafe70 // FUNCTION: SHH360 0x82dc1928
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR90, char_script_Amnion, TFrameRangeCondition condition(104, 104, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10aafe90 // FUNCTION: SHH360 0x82dc1930

SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TurnR90, char_script_Amnion) // FUNCTION: SHH 0x10aaff80 // FUNCTION: SHH360 0x82dc19c0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TurnR90) // FUNCTION: SHH360 0x82dca748

short sq_idx_Amnion_BF_TurnL180;
SCRIPT_SEQUENCE(seq_Amnion_BF_TurnL180, char_script_Amnion, "Amnion_BF_TurnL180", sq_idx_Amnion_BF_TurnL180) // FUNCTION: SHH 0x10aaffb0 // FUNCTION: SHH360 0x82dca798

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TurnL180) // FUNCTION: SHH 0x10ab0000 // FUNCTION: SHH360 0x82dc7d70
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_BF_TurnL180";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TurnL180) // FUNCTION: SHH 0x10ab0030 // FUNCTION: SHH360 0x82dc7d98
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab0880 // FUNCTION: SHH360 0x82dc19c8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab08a0 // FUNCTION: SHH360 0x82dc19d0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(0, 11, -1), ) // FUNCTION: SHH 0x10ab08d0 // FUNCTION: SHH360 0x82dc19e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(12, 12, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab08f0 // FUNCTION: SHH360 0x82dc19e8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(13, 23, -1), ) // FUNCTION: SHH 0x10ab09e0 // FUNCTION: SHH360 0x82dc1a78
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(24, 24, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10ab0a00 // FUNCTION: SHH360 0x82dc1a80

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(25, 35, -1), ) // FUNCTION: SHH 0x10ab0af0 // FUNCTION: SHH360 0x82dc1b10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(39, 39, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10ab0b10 // FUNCTION: SHH360 0x82dc1b18

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(40, 49, -1), ) // FUNCTION: SHH 0x10ab0c00 // FUNCTION: SHH360 0x82dc1ba8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(50, 50, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab0c20 // FUNCTION: SHH360 0x82dc1bb0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(51, 61, -1), ) // FUNCTION: SHH 0x10ab0d10 // FUNCTION: SHH360 0x82dc1c40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(62, 62, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10ab0d30 // FUNCTION: SHH360 0x82dc1c48

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(63, 63, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab0e20 // FUNCTION: SHH360 0x82dc1cd8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(64, 74, -1), ) // FUNCTION: SHH 0x10ab0f10 // FUNCTION: SHH360 0x82dc1d68
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(75, 75, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10ab0f30 // FUNCTION: SHH360 0x82dc1d70

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(76, 87, -1), ) // FUNCTION: SHH 0x10ab1020 // FUNCTION: SHH360 0x82dc1e00
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(88, 88, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab1040 // FUNCTION: SHH360 0x82dc1e08

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(89, 99, -1), ) // FUNCTION: SHH 0x10ab1130 // FUNCTION: SHH360 0x82dc1e98
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(100, 100, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10ab1150 // FUNCTION: SHH360 0x82dc1ea0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(101, 109, -1), ) // FUNCTION: SHH 0x10ab1240 // FUNCTION: SHH360 0x82dc1f30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(110, 110, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab1260 // FUNCTION: SHH360 0x82dc1f38

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(111, 121, -1), ) // FUNCTION: SHH 0x10ab1350 // FUNCTION: SHH360 0x82dc1fc8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(122, 122, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10ab1370 // FUNCTION: SHH360 0x82dc1fd0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(123, 133, -1), ) // FUNCTION: SHH 0x10ab1460 // FUNCTION: SHH360 0x82dc2060
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(134, 134, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab1480 // FUNCTION: SHH360 0x82dc2068


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(135, 145, -1), ) // FUNCTION: SHH 0x10ab1620 // FUNCTION: SHH360 0x82dc2170
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnL180, char_script_Amnion, TFrameRangeCondition condition(146, 146, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab1640 // FUNCTION: SHH360 0x82dc2178

SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TurnL180, char_script_Amnion) // FUNCTION: SHH 0x10ab1730 // FUNCTION: SHH360 0x82dc2208

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TurnL180) // FUNCTION: SHH360 0x82dca800

short sq_idx_Amnion_BF_TurnR180;
SCRIPT_SEQUENCE(seq_Amnion_BF_TurnR180, char_script_Amnion, "Amnion_BF_TurnR180", sq_idx_Amnion_BF_TurnR180) // FUNCTION: SHH 0x10ab1760 // FUNCTION: SHH360 0x82dca850

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TurnR180) // FUNCTION: SHH 0x10ab17b0 // FUNCTION: SHH360 0x82dc8530
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "AMN_BF_TurnR180";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TurnR180) // FUNCTION: SHH 0x10ab17e0 // FUNCTION: SHH360 0x82dc8558
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab1fe0 // FUNCTION: SHH360 0x82dc2210
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab2000 // FUNCTION: SHH360 0x82dc2218


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10ab2030 // FUNCTION: SHH360 0x82dc2228
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(13, 13, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10ab2050 // FUNCTION: SHH360 0x82dc2230

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(14, 24, -1), ) // FUNCTION: SHH 0x10ab2140 // FUNCTION: SHH360 0x82dc22c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(25, 25, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab2160 // FUNCTION: SHH360 0x82dc22c8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(26, 35, -1), ) // FUNCTION: SHH 0x10ab2250 // FUNCTION: SHH360 0x82dc2358
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(36, 36, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab2270 // FUNCTION: SHH360 0x82dc2360

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(37, 52, -1), ) // FUNCTION: SHH 0x10ab2360 // FUNCTION: SHH360 0x82dc23f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10ab2380 // FUNCTION: SHH360 0x82dc23f8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(54, 64, -1), ) // FUNCTION: SHH 0x10ab2470 // FUNCTION: SHH360 0x82dc2488
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(65, 65, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab2490 // FUNCTION: SHH360 0x82dc2490


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(66, 75, -1), ) // FUNCTION: SHH 0x10ab2630 // FUNCTION: SHH360 0x82dc2598
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(76, 76, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab2650 // FUNCTION: SHH360 0x82dc25a0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(77, 87, -1), ) // FUNCTION: SHH 0x10ab2740 // FUNCTION: SHH360 0x82dc2630
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(88, 88, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10ab2760 // FUNCTION: SHH360 0x82dc2638

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(89, 100, -1), ) // FUNCTION: SHH 0x10ab2850 // FUNCTION: SHH360 0x82dc26c8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(101, 101, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab2870 // FUNCTION: SHH360 0x82dc26d0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(102, 110, -1), ) // FUNCTION: SHH 0x10ab2a10 // FUNCTION: SHH360 0x82dc27d8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(111, 111, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab2a30 // FUNCTION: SHH360 0x82dc27e0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(112, 121, -1), ) // FUNCTION: SHH 0x10ab2b20 // FUNCTION: SHH360 0x82dc2870
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(122, 122, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10ab2b40 // FUNCTION: SHH360 0x82dc2878

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(123, 132, -1), ) // FUNCTION: SHH 0x10ab2c30 // FUNCTION: SHH360 0x82dc2908
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(133, 133, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10ab2c50 // FUNCTION: SHH360 0x82dc2910

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(134, 145, -1), ) // FUNCTION: SHH 0x10ab2d40 // FUNCTION: SHH360 0x82dc29a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TurnR180, char_script_Amnion, TFrameRangeCondition condition(146, 146, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10ab2d60 // FUNCTION: SHH360 0x82dc29a8

SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TurnR180, char_script_Amnion) // FUNCTION: SHH 0x10ab2e50 // FUNCTION: SHH360 0x82dc2a38

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TurnR180) // FUNCTION: SHH360 0x82dca8b8

short sq_idx_Amnion_BF_TwoArmsStuck;
SCRIPT_SEQUENCE(seq_Amnion_BF_TwoArmsStuck, char_script_Amnion, "Amnion_BF_TwoArmsStuck", sq_idx_Amnion_BF_TwoArmsStuck) // FUNCTION: SHH 0x10ab2e80 // FUNCTION: SHH360 0x82dca908

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TwoArmsStuck) // FUNCTION: SHH 0x10ab2ed0 // FUNCTION: SHH360 0x82dc8ca8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmsStuck";
	m_speed = 0.85f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TwoArmsStuck) // FUNCTION: SHH 0x10ab2f40 // FUNCTION: SHH360 0x82dc8d08
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab2fe0 // FUNCTION: SHH360 0x82dc2a40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AddBoundToWorld(c.m_HFBackLDLeg); c.AddBoundToWorld(c.m_HFBackRDLeg);) // FUNCTION: SHH 0x10ab3000 // FUNCTION: SHH360 0x82dc2a48




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab3040 // FUNCTION: SHH360 0x82dc2a88
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TwoArmsStuck, char_script_Amnion) // FUNCTION: SHH 0x10ab3060 // FUNCTION: SHH360 0x82dc2a90
	float rCurTime = TGO::GetTotalElapsedGameTime();
	if (rCurTime > c.rStartStunTime + 10.0f)
	{
		c.Blend(sq_idx_Amnion_BF_TwoArmsStuck_Breakout, 0, 10, false);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TwoArmsStuck) // FUNCTION: SHH360 0x82dca970


short sq_idx_Amnion_BF_TwoArmsStuckToIdle;
SCRIPT_SEQUENCE(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion, "Amnion_BF_TwoArmsStuckToIdle", sq_idx_Amnion_BF_TwoArmsStuckToIdle) // FUNCTION: SHH 0x10ab30d0 // FUNCTION: SHH360 0x82dca9c0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TwoArmsStuckToIdle) // FUNCTION: SHH 0x10ab3120 // FUNCTION: SHH360 0x82dc8dc8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmsStuckToIdleNorm";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TwoArmsStuckToIdle) // FUNCTION: SHH 0x10ab3150 // FUNCTION: SHH360 0x82dc8df0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab3230 // FUNCTION: SHH360 0x82dc2af8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_ScreenShake(0, 0.7f, 7.0f, 50.0f, 0.2f); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("CameraBloodSplat"), TIDStringLiteral("ambilicalUpperBase")); c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10ab3250 // FUNCTION: SHH360 0x82dc2b00




#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rBFImpaleHappenedTimer = TGO::GetTotalElapsedGameTime() + 15.0f; c.RemoveBoundFromWorld(c.m_HFBackLDLeg); c.RemoveBoundFromWorld(c.m_HFBackRDLeg); c.ClearImmunity(0);) // FUNCTION: SHH360 0x82dc2be0
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rBFImpaleHappenedTimer = TGO::GetTotalElapsedGameTime() + 15.0; c.RemoveBoundFromWorld(c.m_HFBackLDLeg); c.RemoveBoundFromWorld(c.m_HFBackRDLeg); c.ClearImmunity(0);) // FUNCTION: SHH 0x10ab3390
#endif


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab33f0 // FUNCTION: SHH360 0x82dc2c40


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab3420 // FUNCTION: SHH360 0x82dc2c50
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TwoArmsStuckToIdle, char_script_Amnion) // FUNCTION: SHH 0x10ab3440 // FUNCTION: SHH360 0x82dc2c58

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TwoArmsStuckToIdle) // FUNCTION: SHH360 0x82dcaa28

short sq_idx_Amnion_BF_Stunned;
SCRIPT_SEQUENCE(seq_Amnion_BF_Stunned, char_script_Amnion, "Amnion_BF_Stunned", sq_idx_Amnion_BF_Stunned) // FUNCTION: SHH 0x10ab3470 // FUNCTION: SHH360 0x82dcaa78

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_Stunned) // FUNCTION: SHH 0x10ab34c0 // FUNCTION: SHH360 0x82dc8ee0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_Stun_Idle";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_Stunned) // FUNCTION: SHH 0x10ab3510 // FUNCTION: SHH360 0x82dc8f28
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Stunned, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab35b0 // FUNCTION: SHH360 0x82dc2c60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Stunned, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AddBoundToWorld(c.m_HFBackLDLeg); c.AddBoundToWorld(c.m_HFBackRDLeg);) // FUNCTION: SHH 0x10ab35d0 // FUNCTION: SHH360 0x82dc2c68



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Stunned, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab3610 // FUNCTION: SHH360 0x82dc2ca8
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_Stunned, char_script_Amnion) // FUNCTION: SHH 0x10ab3630 // FUNCTION: SHH360 0x82dc2cb0
	float rCurTime = TGO::GetTotalElapsedGameTime();
	if (rCurTime > c.rStartStunTime + 10.0f)
	{
		c.Blend(sq_idx_Amnion_BF_StunToIdle, 0, 10, false);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_Stunned) // FUNCTION: SHH360 0x82dcaae0

short sq_idx_Amnion_BF_StunToIdle;
SCRIPT_SEQUENCE(seq_Amnion_BF_StunToIdle, char_script_Amnion, "Amnion_BF_StunToIdle", sq_idx_Amnion_BF_StunToIdle) // FUNCTION: SHH 0x10ab36a0 // FUNCTION: SHH360 0x82dcab30

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_StunToIdle) // FUNCTION: SHH 0x10ab36f0 // FUNCTION: SHH360 0x82dc8fe8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_Stun_Recovery";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_StunToIdle) // FUNCTION: SHH 0x10ab3720 // FUNCTION: SHH360 0x82dc9010
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_StunToIdle, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab3800 // FUNCTION: SHH360 0x82dc2d18
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_StunToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Health_RestorePoints(50.0f);

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10ab3820 // FUNCTION: SHH360 0x82dc2d20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_StunToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.RemoveBoundFromWorld(c.m_HFBackLDLeg); c.RemoveBoundFromWorld(c.m_HFBackRDLeg); c.bAmnNearDeath = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x10ab3870 // FUNCTION: SHH360 0x82dc2d80






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_StunToIdle, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab38c0 // FUNCTION: SHH360 0x82dc2dd8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_StunToIdle, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab38f0 // FUNCTION: SHH360 0x82dc2de8
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_StunToIdle, char_script_Amnion) // FUNCTION: SHH 0x10ab3910 // FUNCTION: SHH360 0x82dc2df0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_StunToIdle) // FUNCTION: SHH360 0x82dcab98




short sq_idx_Amnion_HF_Taunt;
SCRIPT_SEQUENCE(seq_Amnion_HF_Taunt, char_script_Amnion, "Amnion_HF_Taunt", sq_idx_Amnion_HF_Taunt) // FUNCTION: SHH 0x10ab3940 // FUNCTION: SHH360 0x82dcabe8

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_Taunt) // FUNCTION: SHH 0x10ab3990 // FUNCTION: SHH360 0x82dc9100
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_FidgetA";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_Taunt) // FUNCTION: SHH 0x10ab39c0 // FUNCTION: SHH360 0x82dc9128
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_Taunt, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab3a60 // FUNCTION: SHH360 0x82dc2df8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_Taunt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab3a80 // FUNCTION: SHH360 0x82dc2e00


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_Taunt, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab3ab0 // FUNCTION: SHH360 0x82dc2e10
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_Taunt, char_script_Amnion) // FUNCTION: SHH 0x10ab3ad0 // FUNCTION: SHH360 0x82dc2e18

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_Taunt) // FUNCTION: SHH360 0x82dcac50

short sq_idx_Amnion_BF_Taunt;
SCRIPT_SEQUENCE(seq_Amnion_BF_Taunt, char_script_Amnion, "Amnion_BF_Taunt", sq_idx_Amnion_BF_Taunt) // FUNCTION: SHH 0x10ab3b00 // FUNCTION: SHH360 0x82dcaca0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_Taunt) // FUNCTION: SHH 0x10ab3b50 // FUNCTION: SHH360 0x82dc91e8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_FidgetA";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_Taunt) // FUNCTION: SHH 0x10ab3ba0 // FUNCTION: SHH360 0x82dc9228
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab3d80 // FUNCTION: SHH360 0x82dc2e20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab3da0 // FUNCTION: SHH360 0x82dc2e28


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10ab3dd0 // FUNCTION: SHH360 0x82dc2e38
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TFrameRangeCondition condition(16, 16, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10ab3df0 // FUNCTION: SHH360 0x82dc2e40

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TFrameRangeCondition condition(17, 58, -1), ) // FUNCTION: SHH 0x10ab3e20 // FUNCTION: SHH360 0x82dc2e58
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TFrameRangeCondition condition(59, 59, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10ab3e40 // FUNCTION: SHH360 0x82dc2e60

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Taunt, char_script_Amnion, TFrameRangeCondition condition(60, -1, -1), ) // FUNCTION: SHH 0x10ab3e70 // FUNCTION: SHH360 0x82dc2e78
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_Taunt, char_script_Amnion) // FUNCTION: SHH 0x10ab3e90 // FUNCTION: SHH360 0x82dc2e80

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_Taunt) // FUNCTION: SHH360 0x82dcad08

// FUNCTION: SHH360 0x831cb9d0 static ??__Eseq_Amnion_HF_Idle_inst@seq_Amnion_HF_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cba48 static ??__Eseq_Amnion_HF_IdleToWalkF_inst@seq_Amnion_HF_IdleToWalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cbac0 static ??__Eseq_Amnion_HF_IdleToWalkB_inst@seq_Amnion_HF_IdleToWalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cbb38 static ??__Eseq_Amnion_HF_IdleToWalkL_inst@seq_Amnion_HF_IdleToWalkL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cbbb0 static ??__Eseq_Amnion_HF_IdleToWalkR_inst@seq_Amnion_HF_IdleToWalkR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cbc28 static ??__Eseq_Amnion_HF_WalkF_inst@seq_Amnion_HF_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cbca0 static ??__Eseq_Amnion_HF_WalkB_inst@seq_Amnion_HF_WalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cbd18 static ??__Eseq_Amnion_HF_WalkL_inst@seq_Amnion_HF_WalkL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cbd90 static ??__Eseq_Amnion_HF_WalkR_inst@seq_Amnion_HF_WalkR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cbe08 static ??__Eseq_Amnion_HF_TurnL90_inst@seq_Amnion_HF_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cbe80 static ??__Eseq_Amnion_HF_TurnR90_inst@seq_Amnion_HF_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cbef8 static ??__Eseq_Amnion_HF_TurnL180_inst@seq_Amnion_HF_TurnL180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cbf70 static ??__Eseq_Amnion_HF_TurnR180_inst@seq_Amnion_HF_TurnR180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cbfe8 static ??__Eseq_Amnion_HF_RArmImpale_StuckIdle_inst@seq_Amnion_HF_RArmImpale_StuckIdle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc060 static ??__Eseq_Amnion_HF_RArmImpale_StuckFlurry_inst@seq_Amnion_HF_RArmImpale_StuckFlurry_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc0d8 static ??__Eseq_Amnion_HF_RArmStuckToIdle_inst@seq_Amnion_HF_RArmStuckToIdle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc150 static ??__Eseq_Amnion_BF_Idle_inst@seq_Amnion_BF_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc1c8 static ??__Eseq_Amnion_BF_IdleToWalkF_inst@seq_Amnion_BF_IdleToWalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc240 static ??__Eseq_Amnion_BF_IdleToWalkB_inst@seq_Amnion_BF_IdleToWalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc2b8 static ??__Eseq_Amnion_BF_IdleToWalkL_inst@seq_Amnion_BF_IdleToWalkL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc330 static ??__Eseq_Amnion_BF_IdleToWalkR_inst@seq_Amnion_BF_IdleToWalkR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc3a8 static ??__Eseq_Amnion_BF_WalkF_inst@seq_Amnion_BF_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc420 static ??__Eseq_Amnion_BF_WalkB_inst@seq_Amnion_BF_WalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc498 static ??__Eseq_Amnion_BF_WalkL_inst@seq_Amnion_BF_WalkL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc510 static ??__Eseq_Amnion_BF_WalkR_inst@seq_Amnion_BF_WalkR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc588 static ??__Eseq_Amnion_BF_TurnL90_inst@seq_Amnion_BF_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc600 static ??__Eseq_Amnion_BF_TurnR90_inst@seq_Amnion_BF_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc678 static ??__Eseq_Amnion_BF_TurnL180_inst@seq_Amnion_BF_TurnL180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc6f0 static ??__Eseq_Amnion_BF_TurnR180_inst@seq_Amnion_BF_TurnR180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc768 static ??__Eseq_Amnion_BF_TwoArmsStuck_inst@seq_Amnion_BF_TwoArmsStuck_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc7e0 static ??__Eseq_Amnion_BF_TwoArmsStuckToIdle_inst@seq_Amnion_BF_TwoArmsStuckToIdle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc858 static ??__Eseq_Amnion_BF_Stunned_inst@seq_Amnion_BF_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc8d0 static ??__Eseq_Amnion_BF_StunToIdle_inst@seq_Amnion_BF_StunToIdle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc948 static ??__Eseq_Amnion_HF_Taunt_inst@seq_Amnion_HF_Taunt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cc9c0 static ??__Eseq_Amnion_BF_Taunt_inst@seq_Amnion_BF_Taunt_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301c38 static ??__Fseq_Amnion_HF_Idle_inst@seq_Amnion_HF_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301c90 static ??__Fseq_Amnion_HF_IdleToWalkF_inst@seq_Amnion_HF_IdleToWalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301ce8 static ??__Fseq_Amnion_HF_IdleToWalkB_inst@seq_Amnion_HF_IdleToWalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301d40 static ??__Fseq_Amnion_HF_IdleToWalkL_inst@seq_Amnion_HF_IdleToWalkL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301d98 static ??__Fseq_Amnion_HF_IdleToWalkR_inst@seq_Amnion_HF_IdleToWalkR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301df0 static ??__Fseq_Amnion_HF_WalkF_inst@seq_Amnion_HF_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301e48 static ??__Fseq_Amnion_HF_WalkB_inst@seq_Amnion_HF_WalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301ea0 static ??__Fseq_Amnion_HF_WalkL_inst@seq_Amnion_HF_WalkL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301ef8 static ??__Fseq_Amnion_HF_WalkR_inst@seq_Amnion_HF_WalkR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301f50 static ??__Fseq_Amnion_HF_TurnL90_inst@seq_Amnion_HF_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301fa8 static ??__Fseq_Amnion_HF_TurnR90_inst@seq_Amnion_HF_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302000 static ??__Fseq_Amnion_HF_TurnL180_inst@seq_Amnion_HF_TurnL180_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302058 static ??__Fseq_Amnion_HF_TurnR180_inst@seq_Amnion_HF_TurnR180_namespace@@YAXXZ
// FUNCTION: SHH360 0x833020b0 static ??__Fseq_Amnion_HF_RArmImpale_StuckIdle_inst@seq_Amnion_HF_RArmImpale_StuckIdle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302108 static ??__Fseq_Amnion_HF_RArmImpale_StuckFlurry_inst@seq_Amnion_HF_RArmImpale_StuckFlurry_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302160 static ??__Fseq_Amnion_HF_RArmStuckToIdle_inst@seq_Amnion_HF_RArmStuckToIdle_namespace@@YAXXZ
// FUNCTION: SHH360 0x833021b8 static ??__Fseq_Amnion_BF_Idle_inst@seq_Amnion_BF_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302210 static ??__Fseq_Amnion_BF_IdleToWalkF_inst@seq_Amnion_BF_IdleToWalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302268 static ??__Fseq_Amnion_BF_IdleToWalkB_inst@seq_Amnion_BF_IdleToWalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x833022c0 static ??__Fseq_Amnion_BF_IdleToWalkL_inst@seq_Amnion_BF_IdleToWalkL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302318 static ??__Fseq_Amnion_BF_IdleToWalkR_inst@seq_Amnion_BF_IdleToWalkR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302370 static ??__Fseq_Amnion_BF_WalkF_inst@seq_Amnion_BF_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x833023c8 static ??__Fseq_Amnion_BF_WalkB_inst@seq_Amnion_BF_WalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302420 static ??__Fseq_Amnion_BF_WalkL_inst@seq_Amnion_BF_WalkL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302478 static ??__Fseq_Amnion_BF_WalkR_inst@seq_Amnion_BF_WalkR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833024d0 static ??__Fseq_Amnion_BF_TurnL90_inst@seq_Amnion_BF_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302528 static ??__Fseq_Amnion_BF_TurnR90_inst@seq_Amnion_BF_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302580 static ??__Fseq_Amnion_BF_TurnL180_inst@seq_Amnion_BF_TurnL180_namespace@@YAXXZ
// FUNCTION: SHH360 0x833025d8 static ??__Fseq_Amnion_BF_TurnR180_inst@seq_Amnion_BF_TurnR180_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302630 static ??__Fseq_Amnion_BF_TwoArmsStuck_inst@seq_Amnion_BF_TwoArmsStuck_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302688 static ??__Fseq_Amnion_BF_TwoArmsStuckToIdle_inst@seq_Amnion_BF_TwoArmsStuckToIdle_namespace@@YAXXZ
// FUNCTION: SHH360 0x833026e0 static ??__Fseq_Amnion_BF_Stunned_inst@seq_Amnion_BF_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302738 static ??__Fseq_Amnion_BF_StunToIdle_inst@seq_Amnion_BF_StunToIdle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302790 static ??__Fseq_Amnion_HF_Taunt_inst@seq_Amnion_HF_Taunt_namespace@@YAXXZ
// FUNCTION: SHH360 0x833027e8 static ??__Fseq_Amnion_BF_Taunt_inst@seq_Amnion_BF_Taunt_namespace@@YAXXZ
