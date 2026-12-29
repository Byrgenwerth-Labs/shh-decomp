// SHV_AxeHead_SeqAttack.cpp
#include "SHV_AxeHeadCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"



short sq_idx_AxeHead_SliceUp;
SCRIPT_SEQUENCE(seq_AxeHead_SliceUp, char_script_AxeHead, "AxeHead_SliceUp", sq_idx_AxeHead_SliceUp) // FUNCTION: SHH 0x109933f0 // FUNCTION: SHH360 0x82d017f8

SCRIPT_SEQUENCE_INIT(seq_AxeHead_SliceUp) // FUNCTION: SHH 0x10993440 // FUNCTION: SHH360 0x82cffc78
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ahd_backupattack";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_SliceUp) // FUNCTION: SHH 0x10993490 // FUNCTION: SHH360 0x82cffcc0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109936a0 // FUNCTION: SHH360 0x82cfedd0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset(); if ((c.tConsecTimeSpentReacting > 90)) { c.Anim_SetSpeed(1.4f, 0); }) // FUNCTION: SHH 0x109936c0 // FUNCTION: SHH360 0x82cfedd8




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tConsecTimeSpentReacting = 0; c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10993710 // FUNCTION: SHH360 0x82cfee38



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10993750 // FUNCTION: SHH360 0x82cfee80
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TFrameRangeCondition condition(30, 30, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f); c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10993770 // FUNCTION: SHH360 0x82cfee88



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TFrameRangeCondition condition(31, 38, -1), ) // FUNCTION: SHH 0x10993800 // FUNCTION: SHH360 0x82cfef18
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TFrameRangeCondition condition(39, 39, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f);) // FUNCTION: SHH 0x10993820 // FUNCTION: SHH360 0x82cfef20


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceUp, char_script_AxeHead, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x109938a0 // FUNCTION: SHH360 0x82cfefa0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_SliceUp, char_script_AxeHead) // FUNCTION: SHH 0x109938c0 // FUNCTION: SHH360 0x82cfefa8
	c.Melee_OfferPerfectDefense("Dodge_BLR", 16, 20, 16);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_SliceUp) // FUNCTION: SHH360 0x82d01130



short sq_idx_AxeHead_SliceLeft;
SCRIPT_SEQUENCE(seq_AxeHead_SliceLeft, char_script_AxeHead, "AxeHead_SliceLeft", sq_idx_AxeHead_SliceLeft) // FUNCTION: SHH 0x10993900 // FUNCTION: SHH360 0x82d01180

SCRIPT_SEQUENCE_INIT(seq_AxeHead_SliceLeft) // FUNCTION: SHH 0x10993950 // FUNCTION: SHH360 0x82cffea8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_SliceL";
	m_speed = 1.1f;


SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_SliceLeft) // FUNCTION: SHH 0x109939a0 // FUNCTION: SHH360 0x82cffef0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10993bb0 // FUNCTION: SHH360 0x82cfeff0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset(); if ((c.tConsecTimeSpentReacting > 90)) { c.Anim_SetSpeed(1.4f, 0); }) // FUNCTION: SHH 0x10993bd0 // FUNCTION: SHH360 0x82cfeff8




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tConsecTimeSpentReacting = 0; c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10993c20 // FUNCTION: SHH360 0x82cff058



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TFrameRangeCondition condition(0, 31, -1), ) // FUNCTION: SHH 0x10993c60 // FUNCTION: SHH360 0x82cff0a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TFrameRangeCondition condition(32, 32, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f); c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10993c80 // FUNCTION: SHH360 0x82cff0a8



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TFrameRangeCondition condition(33, 45, -1), ) // FUNCTION: SHH 0x10993d10 // FUNCTION: SHH360 0x82cff138
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TFrameRangeCondition condition(46, 46, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f);) // FUNCTION: SHH 0x10993d30 // FUNCTION: SHH360 0x82cff140


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceLeft, char_script_AxeHead, TFrameRangeCondition condition(47, -1, -1), ) // FUNCTION: SHH 0x10993db0 // FUNCTION: SHH360 0x82cff1c0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_SliceLeft, char_script_AxeHead) // FUNCTION: SHH 0x10993dd0 // FUNCTION: SHH360 0x82cff1c8
	c.Melee_OfferPerfectDefense("Dodge_BL", 26, 28, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_SliceLeft) // FUNCTION: SHH360 0x82d011e8



short sq_idx_AxeHead_SliceRight;
SCRIPT_SEQUENCE(seq_AxeHead_SliceRight, char_script_AxeHead, "AxeHead_SliceRight", sq_idx_AxeHead_SliceRight) // FUNCTION: SHH 0x10993e10 // FUNCTION: SHH360 0x82d01238

SCRIPT_SEQUENCE_INIT(seq_AxeHead_SliceRight) // FUNCTION: SHH 0x10993e60 // FUNCTION: SHH360 0x82d000d8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_SliceR";
	m_speed = 1.1f;


SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_SliceRight) // FUNCTION: SHH 0x10993eb0 // FUNCTION: SHH360 0x82d00120
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109941b0 // FUNCTION: SHH360 0x82cff210
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset();) // FUNCTION: SHH 0x109941d0 // FUNCTION: SHH360 0x82cff218











	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109941f0 // FUNCTION: SHH360 0x82cff220


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10994220 // FUNCTION: SHH360 0x82cff230
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(35, 35, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f);) // FUNCTION: SHH 0x10994240 // FUNCTION: SHH360 0x82cff238


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(36, 46, -1), ) // FUNCTION: SHH 0x109942c0 // FUNCTION: SHH360 0x82cff2b8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(47, 47, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f);) // FUNCTION: SHH 0x109942e0 // FUNCTION: SHH360 0x82cff2c0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(48, 63, -1), ) // FUNCTION: SHH 0x10994360 // FUNCTION: SHH360 0x82cff340
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(64, 64, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_AxeHead_SliceLeft, 5, 24, false, 24);) // FUNCTION: SHH 0x10994380 // FUNCTION: SHH360 0x82cff348


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(65, 73, -1), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_AxeHead_SliceLeft, 5, 24, false, 24);) // FUNCTION: SHH 0x109943c0 // FUNCTION: SHH360 0x82cff3b8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_SliceRight, char_script_AxeHead, TFrameRangeCondition condition(74, -1, -1), ) // FUNCTION: SHH 0x10994400 // FUNCTION: SHH360 0x82cff428
SCRIPT_SEQUENCE_TICK(seq_AxeHead_SliceRight, char_script_AxeHead) // FUNCTION: SHH 0x10994420 // FUNCTION: SHH360 0x82cff430
	c.Melee_OfferPerfectDefense("Dodge_BR", 27, 30, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_SliceRight) // FUNCTION: SHH360 0x82d012a0



short sq_idx_AxeHead_ClawSwipe;
SCRIPT_SEQUENCE(seq_AxeHead_ClawSwipe, char_script_AxeHead, "AxeHead_ClawSwipe", sq_idx_AxeHead_ClawSwipe) // FUNCTION: SHH 0x10994460 // FUNCTION: SHH360 0x82d012f0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_ClawSwipe) // FUNCTION: SHH 0x109944b0 // FUNCTION: SHH360 0x82d003e8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_ClawSwipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_ClawSwipe) // FUNCTION: SHH 0x10994500 // FUNCTION: SHH360 0x82d00430
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10994720 // FUNCTION: SHH360 0x82cff478
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset();) // FUNCTION: SHH 0x10994740 // FUNCTION: SHH360 0x82cff480













	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10994760 // FUNCTION: SHH360 0x82cff488


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10994780 // FUNCTION: SHH360 0x82cff490


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x109947b0 // FUNCTION: SHH360 0x82cff4a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TFrameRangeCondition condition(35, 35, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_righthand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightarm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm1, true);) // FUNCTION: SHH 0x109947d0 // FUNCTION: SHH360 0x82cff4a8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TFrameRangeCondition condition(36, 46, -1), ) // FUNCTION: SHH 0x10994840 // FUNCTION: SHH360 0x82cff510
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TFrameRangeCondition condition(47, 47, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_righthand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightarm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm1, false); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10994860 // FUNCTION: SHH360 0x82cff518



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_ClawSwipe, char_script_AxeHead, TFrameRangeCondition condition(48, -1, -1), ) // FUNCTION: SHH 0x109948d0 // FUNCTION: SHH360 0x82cff588
SCRIPT_SEQUENCE_TICK(seq_AxeHead_ClawSwipe, char_script_AxeHead) // FUNCTION: SHH 0x109948f0 // FUNCTION: SHH360 0x82cff590
	c.Melee_OfferPerfectDefense("Dodge_L", 28, 30, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_ClawSwipe) // FUNCTION: SHH360 0x82d01358



short sq_idx_AxeHead_GrappleAttempt;
SCRIPT_SEQUENCE(seq_AxeHead_GrappleAttempt, char_script_AxeHead, "AxeHead_GrappleAttempt", sq_idx_AxeHead_GrappleAttempt) // FUNCTION: SHH 0x10994930 // FUNCTION: SHH360 0x82d013a8

SCRIPT_SEQUENCE_INIT(seq_AxeHead_GrappleAttempt) // FUNCTION: SHH 0x10994980 // FUNCTION: SHH360 0x82d00630
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_Choke_Attempt";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_GrappleAttempt) // FUNCTION: SHH 0x109949c0 // FUNCTION: SHH360 0x82d00668
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10994bd0 // FUNCTION: SHH360 0x82cff5d8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset();) // FUNCTION: SHH 0x10994bf0 // FUNCTION: SHH360 0x82cff5e0











	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10994c10 // FUNCTION: SHH360 0x82cff5e8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TFrameRangeCondition condition(0, 79, -1), ) // FUNCTION: SHH 0x10994c40 // FUNCTION: SHH360 0x82cff5f8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TFrameRangeCondition condition(80, 80, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_righthand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightarm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm1, true);) // FUNCTION: SHH 0x10994c60 // FUNCTION: SHH360 0x82cff600


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TFrameRangeCondition condition(81, 88, -1), ) // FUNCTION: SHH 0x10994cd0 // FUNCTION: SHH360 0x82cff668
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TFrameRangeCondition condition(89, 89, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_righthand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightarm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm1, false);) // FUNCTION: SHH 0x10994cf0 // FUNCTION: SHH360 0x82cff670


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_GrappleAttempt, char_script_AxeHead, TFrameRangeCondition condition(90, -1, -1), ) // FUNCTION: SHH 0x10994d60 // FUNCTION: SHH360 0x82cff6d8
SCRIPT_SEQUENCE_TICK(seq_AxeHead_GrappleAttempt, char_script_AxeHead) // FUNCTION: SHH 0x10994d80 // FUNCTION: SHH360 0x82cff6e0
	c.Melee_OfferPerfectDefense("DodgeRoll_BLR", 70, 75, 30);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_GrappleAttempt) // FUNCTION: SHH360 0x82d01410



short sq_idx_AxeHead_Scream;
SCRIPT_SEQUENCE(seq_AxeHead_Scream, char_script_AxeHead, "AxeHead_Scream", sq_idx_AxeHead_Scream) // FUNCTION: SHH 0x10994dc0 // FUNCTION: SHH360 0x82d01460

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Scream) // FUNCTION: SHH 0x10994e10 // FUNCTION: SHH360 0x82d00850
	m_defaultCategory.Set(_sqcat_attack);

	m_animName = "AHD_Shriek";
	m_speed = 1.75f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Scream) // FUNCTION: SHH 0x10994e50 // FUNCTION: SHH360 0x82d00878
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Scream, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10994f10 // FUNCTION: SHH360 0x82cff728
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Scream, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset();) // FUNCTION: SHH 0x10994f30 // FUNCTION: SHH360 0x82cff730


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Scream, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10994f50 // FUNCTION: SHH360 0x82cff738


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Scream, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10994f80 // FUNCTION: SHH360 0x82cff748
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Scream, char_script_AxeHead) // FUNCTION: SHH 0x10994fa0 // FUNCTION: SHH360 0x82cff750

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Scream) // FUNCTION: SHH360 0x82d014c8



short sq_idx_AxeHead_Desperation;
SCRIPT_SEQUENCE(seq_AxeHead_Desperation, char_script_AxeHead, "AxeHead_Desperation", sq_idx_AxeHead_Desperation) // FUNCTION: SHH 0x10994fd0 // FUNCTION: SHH360 0x82d01518

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Desperation) // FUNCTION: SHH 0x10995020 // FUNCTION: SHH360 0x82d00950
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_Chomp";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Desperation) // FUNCTION: SHH 0x10995060 // FUNCTION: SHH360 0x82d00988
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10995310 // FUNCTION: SHH360 0x82cff758
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset();) // FUNCTION: SHH 0x10995330 // FUNCTION: SHH360 0x82cff760


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f); c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10995350 // FUNCTION: SHH360 0x82cff768




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(0, 7, -1), ) // FUNCTION: SHH 0x109953e0 // FUNCTION: SHH360 0x82cff7f8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(8, 8, 0), c.CurSequence_SetCategory(66, true, -1);) // FUNCTION: SHH 0x10995400 // FUNCTION: SHH360 0x82cff800


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(9, 79, -1), ) // FUNCTION: SHH 0x10995430 // FUNCTION: SHH360 0x82cff818
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(80, 80, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.2f, 1.2f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.2f, 1.2f);) // FUNCTION: SHH 0x10995450 // FUNCTION: SHH360 0x82cff820


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(81, 97, -1), ) // FUNCTION: SHH 0x109954e0 // FUNCTION: SHH360 0x82cff8a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(98, 98, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f); c.CurSequence_SetCategory(_sqcat_vulnerable, false, -1);) // FUNCTION: SHH 0x10995500 // FUNCTION: SHH360 0x82cff8a8




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Desperation, char_script_AxeHead, TFrameRangeCondition condition(99, -1, -1), ) // FUNCTION: SHH 0x10995590 // FUNCTION: SHH360 0x82cff940
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Desperation, char_script_AxeHead) // FUNCTION: SHH 0x109955b0 // FUNCTION: SHH360 0x82cff948
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 75, 80, 30);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Desperation) // FUNCTION: SHH360 0x82d01580



short sq_idx_AxeHead_DoorChop;
SCRIPT_SEQUENCE(seq_AxeHead_DoorChop, char_script_AxeHead, "AxeHead_DoorChop", sq_idx_AxeHead_DoorChop) // FUNCTION: SHH 0x109955f0 // FUNCTION: SHH360 0x82d015d0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_DoorChop) // FUNCTION: SHH 0x10995640 // FUNCTION: SHH360 0x82d00c08
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_Smash";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_DoorChop) // FUNCTION: SHH 0x10995680 // FUNCTION: SHH360 0x82d00c40
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10995890 // FUNCTION: SHH360 0x82cff990
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Nav_Reset();) // FUNCTION: SHH 0x109958b0 // FUNCTION: SHH360 0x82cff998


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109958d0 // FUNCTION: SHH360 0x82cff9a0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TFrameRangeCondition condition(0, 36, -1), ) // FUNCTION: SHH 0x10995900 // FUNCTION: SHH360 0x82cff9b0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TFrameRangeCondition condition(37, 37, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.2f, 1.2f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.2f, 1.2f);) // FUNCTION: SHH 0x10995920 // FUNCTION: SHH360 0x82cff9b8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TFrameRangeCondition condition(38, 47, -1), ) // FUNCTION: SHH 0x109959b0 // FUNCTION: SHH360 0x82cffa38
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TFrameRangeCondition condition(48, 48, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftaxe2, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightaxe2, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftaxe2, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightaxe2, 1.0f, 1.0f);) // FUNCTION: SHH 0x109959d0 // FUNCTION: SHH360 0x82cffa40


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_DoorChop, char_script_AxeHead, TFrameRangeCondition condition(49, -1, -1), ) // FUNCTION: SHH 0x10995a50 // FUNCTION: SHH360 0x82cffac0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_DoorChop, char_script_AxeHead) // FUNCTION: SHH 0x10995a70 // FUNCTION: SHH360 0x82cffac8

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_DoorChop) // FUNCTION: SHH360 0x82d01638



short sq_idx_AxeHead_Crouch_Idle;
SCRIPT_SEQUENCE(seq_AxeHead_Crouch_Idle, char_script_AxeHead, "AxeHead_Crouch_Idle", sq_idx_AxeHead_Crouch_Idle) // FUNCTION: SHH 0x10995aa0 // FUNCTION: SHH360 0x82d01688

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Crouch_Idle) // FUNCTION: SHH 0x10995af0 // FUNCTION: SHH360 0x82d00e28
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_CrouchIdle";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Crouch_Idle) // FUNCTION: SHH 0x10995b30 // FUNCTION: SHH360 0x82d00e60
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Idle, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10995bd0 // FUNCTION: SHH360 0x82cffad0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Idle, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10995bf0 // FUNCTION: SHH360 0x82cffad8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Idle, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10995c10 // FUNCTION: SHH360 0x82cffae0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Crouch_Idle, char_script_AxeHead) // FUNCTION: SHH 0x10995c30 // FUNCTION: SHH360 0x82cffae8
	c.AI_Blend(true, sq_idx_AxeHead_Crouch_Attack, 0, 10, false, 24);

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Crouch_Idle) // FUNCTION: SHH360 0x82d016f0



short sq_idx_AxeHead_Crouch_Attack;
SCRIPT_SEQUENCE(seq_AxeHead_Crouch_Attack, char_script_AxeHead, "AxeHead_Crouch_Attack", sq_idx_AxeHead_Crouch_Attack) // FUNCTION: SHH 0x10995c80 // FUNCTION: SHH360 0x82d01740

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Crouch_Attack) // FUNCTION: SHH 0x10995cd0 // FUNCTION: SHH360 0x82d00f20
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_CrouchAttack";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Crouch_Attack) // FUNCTION: SHH 0x10995d00 // FUNCTION: SHH360 0x82d00f48
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10995f10 // FUNCTION: SHH360 0x82cffb38
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),



		c.Nav_Reset();

		c.AI_RestoreDefaultAwarenessRadii();) // FUNCTION: SHH 0x10995f30 // FUNCTION: SHH360 0x82cffb40
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10995f60 // FUNCTION: SHH360 0x82cffb78


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10995f90 // FUNCTION: SHH360 0x82cffb88
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TFrameRangeCondition condition(24, 24, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_righthand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightarm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm1, true);) // FUNCTION: SHH 0x10995fb0 // FUNCTION: SHH360 0x82cffb90

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TFrameRangeCondition condition(25, 32, -1), ) // FUNCTION: SHH 0x10996020 // FUNCTION: SHH360 0x82cffbf8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TFrameRangeCondition condition(33, 33, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_righthand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightarm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightforearm1, false);) // FUNCTION: SHH 0x10996040 // FUNCTION: SHH360 0x82cffc00

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Crouch_Attack, char_script_AxeHead, TFrameRangeCondition condition(34, -1, -1), ) // FUNCTION: SHH 0x109960b0 // FUNCTION: SHH360 0x82cffc68
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Crouch_Attack, char_script_AxeHead) // FUNCTION: SHH 0x109960d0 // FUNCTION: SHH360 0x82cffc70

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Crouch_Attack) // FUNCTION: SHH360 0x82d017a8

// FUNCTION: SHH360 0x831b6238 static ??__Eseq_AxeHead_SliceUp_inst@seq_AxeHead_SliceUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b62b0 static ??__Eseq_AxeHead_SliceLeft_inst@seq_AxeHead_SliceLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6328 static ??__Eseq_AxeHead_SliceRight_inst@seq_AxeHead_SliceRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b63a0 static ??__Eseq_AxeHead_ClawSwipe_inst@seq_AxeHead_ClawSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6418 static ??__Eseq_AxeHead_GrappleAttempt_inst@seq_AxeHead_GrappleAttempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6490 static ??__Eseq_AxeHead_Scream_inst@seq_AxeHead_Scream_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6508 static ??__Eseq_AxeHead_Desperation_inst@seq_AxeHead_Desperation_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6580 static ??__Eseq_AxeHead_DoorChop_inst@seq_AxeHead_DoorChop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b65f8 static ??__Eseq_AxeHead_Crouch_Idle_inst@seq_AxeHead_Crouch_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6670 static ??__Eseq_AxeHead_Crouch_Attack_inst@seq_AxeHead_Crouch_Attack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f21b0 static ??__Fseq_AxeHead_SliceUp_inst@seq_AxeHead_SliceUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2208 static ??__Fseq_AxeHead_SliceLeft_inst@seq_AxeHead_SliceLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2260 static ??__Fseq_AxeHead_SliceRight_inst@seq_AxeHead_SliceRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f22b8 static ??__Fseq_AxeHead_ClawSwipe_inst@seq_AxeHead_ClawSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2310 static ??__Fseq_AxeHead_GrappleAttempt_inst@seq_AxeHead_GrappleAttempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2368 static ??__Fseq_AxeHead_Scream_inst@seq_AxeHead_Scream_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f23c0 static ??__Fseq_AxeHead_Desperation_inst@seq_AxeHead_Desperation_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2418 static ??__Fseq_AxeHead_DoorChop_inst@seq_AxeHead_DoorChop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2470 static ??__Fseq_AxeHead_Crouch_Idle_inst@seq_AxeHead_Crouch_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f24c8 static ??__Fseq_AxeHead_Crouch_Attack_inst@seq_AxeHead_Crouch_Attack_namespace@@YAXXZ
