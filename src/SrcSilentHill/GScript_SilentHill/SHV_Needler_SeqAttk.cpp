// SHV_Needler_SeqAttk.cpp
#include "SHV_NeedlerCharacter.h"
#include "AutoGenCharSeq.h"
#include "../../SrcCore/GCore/AIBrain.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"









short sq_idx_Needler_LegL_Stab;
SCRIPT_SEQUENCE(seq_Needler_LegL_Stab, char_script_Needler, "Needler_LegL_Stab", sq_idx_Needler_LegL_Stab) // FUNCTION: SHH 0x109f98b0 // FUNCTION: SHH360 0x82d4e1e0

SCRIPT_SEQUENCE_INIT(seq_Needler_LegL_Stab) // FUNCTION: SHH 0x109f9900 // FUNCTION: SHH360 0x82d4a370
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_LegL_Stab";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_LegL_Stab) // FUNCTION: SHH 0x109f9940 // FUNCTION: SHH360 0x82d4ca18
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109f9da0 // FUNCTION: SHH360 0x82d48780
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x109f9dc0 // FUNCTION: SHH360 0x82d48788


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableAllDefensive(true);) // FUNCTION: SHH 0x109f9df0 // FUNCTION: SHH360 0x82d487b8


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109f9e10 // FUNCTION: SHH360 0x82d487c8


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(0, 18, -1), c.Anim_SetSpeed(2.5f, 0);) // FUNCTION: SHH 0x109f9e40 // FUNCTION: SHH360 0x82d487d8

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(19, 23, -1), c.Anim_SetSpeed(0.4f, 0);) // FUNCTION: SHH 0x109f9e70 // FUNCTION: SHH360 0x82d487f0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(24, 25, -1), c.Anim_SetSpeed(0.15f, 0);) // FUNCTION: SHH 0x109f9ea0 // FUNCTION: SHH360 0x82d48808

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(26, 33, -1), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109f9ed0 // FUNCTION: SHH360 0x82d48820

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 0.25f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 0.25f, 0.5f); c.AI_GetBrain().Add_Confidence(10.0f);) // FUNCTION: SHH 0x109f9f00 // FUNCTION: SHH360 0x82d48838


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(35, 39, -1), ) // FUNCTION: SHH 0x109f9fb0 // FUNCTION: SHH360 0x82d48918
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(40, 40, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftFoot); c.FX_CreateDecal("NDL_GroundImpact", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftBlade_end"), 0.0f, -30.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x109f9fd0 // FUNCTION: SHH360 0x82d4a3a8


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(41, 52, -1),
		c.Coll_EnableDefensive(c.m_capsule_Dbind_leftFoot, false);
		c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x109fa1a0 // FUNCTION: SHH360 0x82d48920
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(53, 53, 0), c.Anim_SetSpeed(0.1f, 0);) // FUNCTION: SHH 0x109fa1e0 // FUNCTION: SHH360 0x82d48970

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(54, 55, -1), ) // FUNCTION: SHH 0x109fa210 // FUNCTION: SHH360 0x82d48988
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(56, 56, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109fa230 // FUNCTION: SHH360 0x82d48990


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_Stab, char_script_Needler, TFrameRangeCondition condition(57, -1, -1), ) // FUNCTION: SHH 0x109fa260 // FUNCTION: SHH360 0x82d489a8
SCRIPT_SEQUENCE_TICK(seq_Needler_LegL_Stab, char_script_Needler) // FUNCTION: SHH 0x109fa280 // FUNCTION: SHH360 0x82d489b0
	c.Melee_OfferPerfectDefense("Dodge_R", 25, 25, 8);
	if (c.Anim_GetTick(0) < 34)
	{
		c.tTicksSpentInSeq++;
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Needler_LegL_Stab) // FUNCTION: SHH360 0x82d4d278



short sq_idx_Needler_LegR_Swipe;
SCRIPT_SEQUENCE(seq_Needler_LegR_Swipe, char_script_Needler, "Needler_LegR_Swipe", sq_idx_Needler_LegR_Swipe) // FUNCTION: SHH 0x109fa2e0 // FUNCTION: SHH360 0x82d4d2c8

SCRIPT_SEQUENCE_INIT(seq_Needler_LegR_Swipe) // FUNCTION: SHH 0x109fa330 // FUNCTION: SHH360 0x82d4a4c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_LegR_Swipe";

SCRIPT_SEQUENCE_EVENTS(seq_Needler_LegR_Swipe) // FUNCTION: SHH 0x109fa360 // FUNCTION: SHH360 0x82d4a4e8
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fa770 // FUNCTION: SHH360 0x82d48a20
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x109fa790 // FUNCTION: SHH360 0x82d48a28



	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableAllDefensive(true);) // FUNCTION: SHH 0x109fa7d0 // FUNCTION: SHH360 0x82d48a78


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fa7f0 // FUNCTION: SHH360 0x82d48a88


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x109fa820 // FUNCTION: SHH360 0x82d48a98
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(9, 9, 0), c.Anim_SetSpeed(0.35f, 0);) // FUNCTION: SHH 0x109fa840 // FUNCTION: SHH360 0x82d48aa0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(10, 15, -1), ) // FUNCTION: SHH 0x109fa870 // FUNCTION: SHH360 0x82d48ab8
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(16, 16, 0), c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x109fa890 // FUNCTION: SHH360 0x82d48ac0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x109fa8c0 // FUNCTION: SHH360 0x82d48ad8
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(20, 20, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109fa8e0 // FUNCTION: SHH360 0x82d48ae0

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(21, 27, -1), ) // FUNCTION: SHH 0x109fa910 // FUNCTION: SHH360 0x82d48af8
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(28, 28, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 0.25f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 0.25f, 0.5f); c.AI_GetBrain().Add_Confidence(10.0f);) // FUNCTION: SHH 0x109fa930 // FUNCTION: SHH360 0x82d48b00


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(29, 38, -1), ) // FUNCTION: SHH 0x109fa9e0 // FUNCTION: SHH360 0x82d48be0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(39, 39, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightFoot); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false);) // FUNCTION: SHH 0x109faa00 // FUNCTION: SHH360 0x82d48be8







	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_Swipe, char_script_Needler, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x109faa90 // FUNCTION: SHH360 0x82d48c68
SCRIPT_SEQUENCE_TICK(seq_Needler_LegR_Swipe, char_script_Needler) // FUNCTION: SHH 0x109faab0 // FUNCTION: SHH360 0x82d48c70
	c.Melee_OfferPerfectDefense("Dodge_L", 18, 18, 15); if (c.Anim_GetTick(0) < 29) { c.tTicksSpentInSeq++; }



SCRIPT_SEQUENCE_INSTANCE(seq_Needler_LegR_Swipe) // FUNCTION: SHH360 0x82d4d330



short sq_idx_Needler_LegL_AttackL;
SCRIPT_SEQUENCE(seq_Needler_LegL_AttackL, char_script_Needler, "Needler_LegL_AttackL", sq_idx_Needler_LegL_AttackL) // FUNCTION: SHH 0x109fab10 // FUNCTION: SHH360 0x82d4d380

SCRIPT_SEQUENCE_INIT(seq_Needler_LegL_AttackL) // FUNCTION: SHH 0x109fab60 // FUNCTION: SHH360 0x82d4a8a8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_LegL_AttackL";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_LegL_AttackL) // FUNCTION: SHH 0x109faba0 // FUNCTION: SHH360 0x82d4a8e0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fae30 // FUNCTION: SHH360 0x82d48ce0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fae50 // FUNCTION: SHH360 0x82d48ce8


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(0, 9, -1), ) // FUNCTION: SHH 0x109fae80 // FUNCTION: SHH360 0x82d48cf8
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(10, 10, 0), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x109faea0 // FUNCTION: SHH360 0x82d48d00

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(11, 14, -1), ) // FUNCTION: SHH 0x109faed0 // FUNCTION: SHH360 0x82d48d18
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 1.0f, 1.0f);) // FUNCTION: SHH 0x109faef0 // FUNCTION: SHH360 0x82d48d20

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(16, 18, -1), ) // FUNCTION: SHH 0x109faf70 // FUNCTION: SHH360 0x82d48da0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(19, 19, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftFoot);) // FUNCTION: SHH 0x109faf90 // FUNCTION: SHH360 0x82d48da8

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegL_AttackL, char_script_Needler, TFrameRangeCondition condition(20, -1, -1), ) // FUNCTION: SHH 0x109fb000 // FUNCTION: SHH360 0x82d48e08
SCRIPT_SEQUENCE_TICK(seq_Needler_LegL_AttackL, char_script_Needler) // FUNCTION: SHH 0x109fb020 // FUNCTION: SHH360 0x82d48e10
	c.Melee_OfferPerfectDefense("Dodge_B", 10, 10, 10);

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_LegL_AttackL) // FUNCTION: SHH360 0x82d4d3e8



short sq_idx_Needler_LegR_AttackR;
SCRIPT_SEQUENCE(seq_Needler_LegR_AttackR, char_script_Needler, "Needler_LegR_AttackR", sq_idx_Needler_LegR_AttackR) // FUNCTION: SHH 0x109fb060 // FUNCTION: SHH360 0x82d4d438

SCRIPT_SEQUENCE_INIT(seq_Needler_LegR_AttackR) // FUNCTION: SHH 0x109fb0b0 // FUNCTION: SHH360 0x82d4ab48
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_LegR_AttackR";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_LegR_AttackR) // FUNCTION: SHH 0x109fb0f0 // FUNCTION: SHH360 0x82d4ab80
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fb380 // FUNCTION: SHH360 0x82d48e58
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fb3a0 // FUNCTION: SHH360 0x82d48e60


	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(0, 9, -1), ) // FUNCTION: SHH 0x109fb3d0 // FUNCTION: SHH360 0x82d48e70
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(10, 10, 0), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x109fb3f0 // FUNCTION: SHH360 0x82d48e78

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(11, 14, -1), ) // FUNCTION: SHH 0x109fb420 // FUNCTION: SHH360 0x82d48e90
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 1.0f, 1.0f);) // FUNCTION: SHH 0x109fb440 // FUNCTION: SHH360 0x82d48e98

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(16, 19, -1), ) // FUNCTION: SHH 0x109fb4c0 // FUNCTION: SHH360 0x82d48f18
	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(19, 19, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightFoot);) // FUNCTION: SHH 0x109fb4e0 // FUNCTION: SHH360 0x82d48f20

	SCRIPT_SEQUENCE_EVENT(seq_Needler_LegR_AttackR, char_script_Needler, TFrameRangeCondition condition(20, -1, -1), ) // FUNCTION: SHH 0x109fb550 // FUNCTION: SHH360 0x82d48f80
SCRIPT_SEQUENCE_TICK(seq_Needler_LegR_AttackR, char_script_Needler) // FUNCTION: SHH 0x109fb570 // FUNCTION: SHH360 0x82d48f88
	c.Melee_OfferPerfectDefense("Dodge_B", 10, 10, 10);

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_LegR_AttackR) // FUNCTION: SHH360 0x82d4d4a0



short sq_idx_NDL_HeavyLegAtk_Start;
SCRIPT_SEQUENCE(seq_NDL_HeavyLegAtk_Start, char_script_Needler, "NDL_HeavyLegAtk_Start", sq_idx_NDL_HeavyLegAtk_Start) // FUNCTION: SHH 0x109fb5b0 // FUNCTION: SHH360 0x82d4d4f0

SCRIPT_SEQUENCE_INIT(seq_NDL_HeavyLegAtk_Start) // FUNCTION: SHH 0x109fb600 // FUNCTION: SHH360 0x82d4ade0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Attk_Antic";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_HeavyLegAtk_Start) // FUNCTION: SHH 0x109fb640 // FUNCTION: SHH360 0x82d4ae18
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Start, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fb780 // FUNCTION: SHH360 0x82d48fd0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Start, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_HeavyLegAtk, 0, 10, false);) // FUNCTION: SHH 0x109fb7a0 // FUNCTION: SHH360 0x82d48fd8


	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Start, char_script_Needler, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x109fb7d0 // FUNCTION: SHH360 0x82d48ff8
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Start, char_script_Needler, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false);) // FUNCTION: SHH 0x109fb7f0 // FUNCTION: SHH360 0x82d49000


	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Start, char_script_Needler, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x109fb830 // FUNCTION: SHH360 0x82d49048
SCRIPT_SEQUENCE_TICK(seq_NDL_HeavyLegAtk_Start, char_script_Needler) // FUNCTION: SHH 0x109fb850 // FUNCTION: SHH360 0x82d49050
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 47, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_HeavyLegAtk_Start) // FUNCTION: SHH360 0x82d4d558



short sq_idx_NDL_HeavyLegAtk_Walk;
SCRIPT_SEQUENCE(seq_NDL_HeavyLegAtk_Walk, char_script_Needler, "NDL_HeavyLegAtk_Walk", sq_idx_NDL_HeavyLegAtk_Walk) // FUNCTION: SHH 0x109fb890 // FUNCTION: SHH360 0x82d4d5a8

SCRIPT_SEQUENCE_INIT(seq_NDL_HeavyLegAtk_Walk) // FUNCTION: SHH 0x109fb8e0 // FUNCTION: SHH360 0x82d4af58
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Attk_Walk";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_HeavyLegAtk_Walk) // FUNCTION: SHH 0x109fb920 // FUNCTION: SHH360 0x82d4af90
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Walk, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fb9c0 // FUNCTION: SHH360 0x82d49098
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Walk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_HeavyLegAtk, 0, 10, false);) // FUNCTION: SHH 0x109fb9e0 // FUNCTION: SHH360 0x82d490a0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk_Walk, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109fba10 // FUNCTION: SHH360 0x82d490c0
SCRIPT_SEQUENCE_TICK(seq_NDL_HeavyLegAtk_Walk, char_script_Needler) // FUNCTION: SHH 0x109fba30 // FUNCTION: SHH360 0x82d490c8

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_HeavyLegAtk_Walk) // FUNCTION: SHH360 0x82d4d610



short sq_idx_NDL_HeavyLegAtk;
SCRIPT_SEQUENCE(seq_NDL_HeavyLegAtk, char_script_Needler, "NDL_HeavyLegAtk", sq_idx_NDL_HeavyLegAtk) // FUNCTION: SHH 0x109fba60 // FUNCTION: SHH360 0x82d4d660

SCRIPT_SEQUENCE_INIT(seq_NDL_HeavyLegAtk) // FUNCTION: SHH 0x109fbab0 // FUNCTION: SHH360 0x82d4b050
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Leg_Hvy_Attk";

SCRIPT_SEQUENCE_EVENTS(seq_NDL_HeavyLegAtk) // FUNCTION: SHH 0x109fbae0 // FUNCTION: SHH360 0x82d4ce28
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fbf90 // FUNCTION: SHH360 0x82d490d0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_SetSpeed(0.35f, 0); c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false); c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x109fbfb0 // FUNCTION: SHH360 0x82d490d8





	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, true); c.AddBoundToWorld(c.m_leftBladeBoundHandle); c.AddBoundToWorld(c.m_rightBladeBoundHandle);) // FUNCTION: SHH 0x109fc020 // FUNCTION: SHH360 0x82d49148





	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fc090 // FUNCTION: SHH360 0x82d491a8


	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(0, 6, -1), ) // FUNCTION: SHH 0x109fc0c0 // FUNCTION: SHH360 0x82d491b8
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(7, 7, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109fc0e0 // FUNCTION: SHH360 0x82d491c0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(8, 16, -1), ) // FUNCTION: SHH 0x109fc110 // FUNCTION: SHH360 0x82d491d8
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(17, 17, 0), c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 0.25f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 0.25f, 0.5f);) // FUNCTION: SHH 0x109fc130 // FUNCTION: SHH360 0x82d491e0



	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(18, 19, -1), ) // FUNCTION: SHH 0x109fc200 // FUNCTION: SHH360 0x82d49298
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(20, 20, 0), c.FX_CreateDecal("NDL_GroundImpact", TAttachmentInfo(c.GetMyID(), TIDString("bind_rightBlade_end"), 0.0f, 30.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x109fc220 // FUNCTION: SHH360 0x82d4b078

	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(21, 21, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightFoot); c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 0.25f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 0.25f, 0.5f);) // FUNCTION: SHH 0x109fc390 // FUNCTION: SHH360 0x82d492a0



	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(22, 23, -1), ) // FUNCTION: SHH 0x109fc480 // FUNCTION: SHH360 0x82d49378
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(24, 24, 0), c.FX_CreateDecal("NDL_GroundImpact", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftBlade_end"), 0.0f, -30.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x109fc4a0 // FUNCTION: SHH360 0x82d4b158

	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(25, 25, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftFoot);) // FUNCTION: SHH 0x109fc610 // FUNCTION: SHH360 0x82d49380

	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(26, 114, -1), ) // FUNCTION: SHH 0x109fc680 // FUNCTION: SHH360 0x82d493e0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(115, 115, 0), c.AddBoundToWorld(c.m_leftBladeBoundHandle); c.AddBoundToWorld(c.m_rightBladeBoundHandle);) // FUNCTION: SHH 0x109fc6a0 // FUNCTION: SHH360 0x82d493e8

	SCRIPT_SEQUENCE_EVENT(seq_NDL_HeavyLegAtk, char_script_Needler, TFrameRangeCondition condition(116, -1, -1), ) // FUNCTION: SHH 0x109fc6e0 // FUNCTION: SHH360 0x82d49428
SCRIPT_SEQUENCE_TICK(seq_NDL_HeavyLegAtk, char_script_Needler) // FUNCTION: SHH 0x109fc700 // FUNCTION: SHH360 0x82d49430
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 7, -1, 0);



SCRIPT_SEQUENCE_INSTANCE(seq_NDL_HeavyLegAtk) // FUNCTION: SHH360 0x82d4d6c8








short sq_idx_NDL_RaiseUp;
SCRIPT_SEQUENCE(seq_NDL_RaiseUp, char_script_Needler, "NDL_RaiseUp", sq_idx_NDL_RaiseUp) // FUNCTION: SHH 0x109fc740 // FUNCTION: SHH360 0x82d4d718

SCRIPT_SEQUENCE_INIT(seq_NDL_RaiseUp) // FUNCTION: SHH 0x109fc790 // FUNCTION: SHH360 0x82d4b238
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Attk_Antic";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_RaiseUp) // FUNCTION: SHH 0x109fc7d0 // FUNCTION: SHH360 0x82d4b270
	SCRIPT_SEQUENCE_EVENT(seq_NDL_RaiseUp, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fc870 // FUNCTION: SHH360 0x82d49478
	SCRIPT_SEQUENCE_EVENT(seq_NDL_RaiseUp, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Kill_Order_Walk, 0, 10, true);) // FUNCTION: SHH 0x109fc890 // FUNCTION: SHH360 0x82d49480


	SCRIPT_SEQUENCE_EVENT(seq_NDL_RaiseUp, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109fc8c0 // FUNCTION: SHH360 0x82d494a0
SCRIPT_SEQUENCE_TICK(seq_NDL_RaiseUp, char_script_Needler) // FUNCTION: SHH 0x109fc8e0 // FUNCTION: SHH360 0x82d494a8


SCRIPT_SEQUENCE_INSTANCE(seq_NDL_RaiseUp) // FUNCTION: SHH360 0x82d4d780



short sq_idx_NDL_Kill_Order_Walk;
SCRIPT_SEQUENCE(seq_NDL_Kill_Order_Walk, char_script_Needler, "NDL_Kill_Order_Walk", sq_idx_NDL_Kill_Order_Walk) // FUNCTION: SHH 0x109fc910 // FUNCTION: SHH360 0x82d4d7d0

SCRIPT_SEQUENCE_INIT(seq_NDL_Kill_Order_Walk) // FUNCTION: SHH 0x109fc960 // FUNCTION: SHH360 0x82d4b330
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);


	m_animName = "NDL_Attk_Walk";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Kill_Order_Walk) // FUNCTION: SHH 0x109fc9b0 // FUNCTION: SHH360 0x82d4b370
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Order_Walk, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fca50 // FUNCTION: SHH360 0x82d494b0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Order_Walk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Kill_Order_Walk2, 0, 10, false);) // FUNCTION: SHH 0x109fca70 // FUNCTION: SHH360 0x82d494b8


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Order_Walk, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109fcaa0 // FUNCTION: SHH360 0x82d494d8
SCRIPT_SEQUENCE_TICK(seq_NDL_Kill_Order_Walk, char_script_Needler) // FUNCTION: SHH 0x109fcac0 // FUNCTION: SHH360 0x82d494e0
	if (!c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { if (c.Target_DistanceWithin(100.0f, -1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_NDL_BackLeg_Stab, 0, 10, false, 24); } }






SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Kill_Order_Walk) // FUNCTION: SHH360 0x82d4d838



short sq_idx_NDL_Kill_Order_Walk2;
SCRIPT_SEQUENCE(seq_NDL_Kill_Order_Walk2, char_script_Needler, "NDL_Kill_Order_Walk2", sq_idx_NDL_Kill_Order_Walk2) // FUNCTION: SHH 0x109fcb60 // FUNCTION: SHH360 0x82d4d888

SCRIPT_SEQUENCE_INIT(seq_NDL_Kill_Order_Walk2) // FUNCTION: SHH 0x109fcbb0 // FUNCTION: SHH360 0x82d4b430
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);


	m_animName = "NDL_Attk_Walk";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Kill_Order_Walk2) // FUNCTION: SHH 0x109fcc00 // FUNCTION: SHH360 0x82d4b470
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Order_Walk2, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fcca0 // FUNCTION: SHH360 0x82d495a8
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Order_Walk2, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Kill_Order_Walk, 0, 10, false);) // FUNCTION: SHH 0x109fccc0 // FUNCTION: SHH360 0x82d495b0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Order_Walk2, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109fccf0 // FUNCTION: SHH360 0x82d495d0
SCRIPT_SEQUENCE_TICK(seq_NDL_Kill_Order_Walk2, char_script_Needler) // FUNCTION: SHH 0x109fcd10 // FUNCTION: SHH360 0x82d495d8
	if (!c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { if (c.Target_DistanceWithin(100.0f, -1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_NDL_BackLeg_Stab, 0, 10, false, 24); } }






SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Kill_Order_Walk2) // FUNCTION: SHH360 0x82d4d8f0



short sq_idx_NDL_BackLeg_Stab;
SCRIPT_SEQUENCE(seq_NDL_BackLeg_Stab, char_script_Needler, "NDL_BackLeg_Stab", sq_idx_NDL_BackLeg_Stab) // FUNCTION: SHH 0x109fcdb0 // FUNCTION: SHH360 0x82d4d940

SCRIPT_SEQUENCE_INIT(seq_NDL_BackLeg_Stab) // FUNCTION: SHH 0x109fce00 // FUNCTION: SHH360 0x82d4b530
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ndl_armr_stab";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_BackLeg_Stab) // FUNCTION: SHH 0x109fce40 // FUNCTION: SHH360 0x82d4b568
	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fd060 // FUNCTION: SHH360 0x82d496a0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x109fd080 // FUNCTION: SHH360 0x82d496a8
	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x109fd0a0 // FUNCTION: SHH360 0x82d496b0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fd0d0 // FUNCTION: SHH360 0x82d496c0



	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x109fd100 // FUNCTION: SHH360 0x82d496d0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x109fd120 // FUNCTION: SHH360 0x82d496d8

	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TFrameRangeCondition condition(39, 45, -1), ) // FUNCTION: SHH 0x109fd150 // FUNCTION: SHH360 0x82d496e8
	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TFrameRangeCondition condition(46, 46, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x109fd170 // FUNCTION: SHH360 0x82d496f0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_BackLeg_Stab, char_script_Needler, TFrameRangeCondition condition(47, -1, -1), ) // FUNCTION: SHH 0x109fd1a0 // FUNCTION: SHH360 0x82d49700
SCRIPT_SEQUENCE_TICK(seq_NDL_BackLeg_Stab, char_script_Needler) // FUNCTION: SHH 0x109fd1c0 // FUNCTION: SHH360 0x82d49708
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 7, -1, 0);



SCRIPT_SEQUENCE_INSTANCE(seq_NDL_BackLeg_Stab) // FUNCTION: SHH360 0x82d4d9a8




short sq_idx_NDL_LeapF_Start;
SCRIPT_SEQUENCE(seq_NDL_LeapF_Start, char_script_Needler, "NDL_LeapF_Start", sq_idx_NDL_LeapF_Start) // FUNCTION: SHH 0x109fd200 // FUNCTION: SHH360 0x82d4d9f8

SCRIPT_SEQUENCE_INIT(seq_NDL_LeapF_Start) // FUNCTION: SHH 0x109fd250 // FUNCTION: SHH360 0x82d4b768
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Attk_Antic";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_LeapF_Start) // FUNCTION: SHH 0x109fd290 // FUNCTION: SHH360 0x82d4b7a0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Start, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fd330 // FUNCTION: SHH360 0x82d49750
	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Start, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_LeapF_Attack, 0, 10, true);) // FUNCTION: SHH 0x109fd350 // FUNCTION: SHH360 0x82d49758


	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Start, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109fd380 // FUNCTION: SHH360 0x82d49778
SCRIPT_SEQUENCE_TICK(seq_NDL_LeapF_Start, char_script_Needler) // FUNCTION: SHH 0x109fd3a0 // FUNCTION: SHH360 0x82d49780


SCRIPT_SEQUENCE_INSTANCE(seq_NDL_LeapF_Start) // FUNCTION: SHH360 0x82d4da60


short sq_idx_NDL_LeapF_Attack;
SCRIPT_SEQUENCE(seq_NDL_LeapF_Attack, char_script_Needler, "NDL_LeapF_Attack", sq_idx_NDL_LeapF_Attack) // FUNCTION: SHH 0x109fd3d0 // FUNCTION: SHH360 0x82d4dab0

SCRIPT_SEQUENCE_INIT(seq_NDL_LeapF_Attack) // FUNCTION: SHH 0x109fd420 // FUNCTION: SHH360 0x82d4b860
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Ndl_leg_ram";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_LeapF_Attack) // FUNCTION: SHH 0x109fd460 // FUNCTION: SHH360 0x82d4b898
	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fd6e0 // FUNCTION: SHH360 0x82d49788

	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x109fd700 // FUNCTION: SHH360 0x82d49790
	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false);) // FUNCTION: SHH 0x109fd720 // FUNCTION: SHH360 0x82d49798



	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fd760 // FUNCTION: SHH360 0x82d497e0



	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TFrameRangeCondition condition(0, 3, -1), c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fd790 // FUNCTION: SHH360 0x82d497f0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TFrameRangeCondition condition(4, 4, 0), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, true); c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fd7d0 // FUNCTION: SHH360 0x82d49810



	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TFrameRangeCondition condition(5, 10, -1), c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fd830 // FUNCTION: SHH360 0x82d49878

	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TFrameRangeCondition condition(11, 11, 0), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false); c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fd870 // FUNCTION: SHH360 0x82d49898



	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TFrameRangeCondition condition(12, 20, -1), c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fd8d0 // FUNCTION: SHH360 0x82d49900

	SCRIPT_SEQUENCE_EVENT(seq_NDL_LeapF_Attack, char_script_Needler, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x109fd910 // FUNCTION: SHH360 0x82d49920
SCRIPT_SEQUENCE_TICK(seq_NDL_LeapF_Attack, char_script_Needler) // FUNCTION: SHH 0x109fd930 // FUNCTION: SHH360 0x82d49928
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 7, -1, 0);



SCRIPT_SEQUENCE_INSTANCE(seq_NDL_LeapF_Attack) // FUNCTION: SHH360 0x82d4db18



short sq_idx_NDL_Kill_Start;
SCRIPT_SEQUENCE(seq_NDL_Kill_Start, char_script_Needler, "NDL_Kill_Start", sq_idx_NDL_Kill_Start) // FUNCTION: SHH 0x109fd970 // FUNCTION: SHH360 0x82d4db68

SCRIPT_SEQUENCE_INIT(seq_NDL_Kill_Start) // FUNCTION: SHH 0x109fd9c0 // FUNCTION: SHH360 0x82d4bae8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Attk_Antic";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Kill_Start) // FUNCTION: SHH 0x109fda00 // FUNCTION: SHH360 0x82d4bb20
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Start, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fdaa0 // FUNCTION: SHH360 0x82d49970
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Start, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Kill_LeapF, 0, 10, true);) // FUNCTION: SHH 0x109fdac0 // FUNCTION: SHH360 0x82d49978


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_Start, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109fdaf0 // FUNCTION: SHH360 0x82d49998
SCRIPT_SEQUENCE_TICK(seq_NDL_Kill_Start, char_script_Needler) // FUNCTION: SHH 0x109fdb10 // FUNCTION: SHH360 0x82d499a0


SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Kill_Start) // FUNCTION: SHH360 0x82d4dbd0


short sq_idx_NDL_Kill_LeapF;
SCRIPT_SEQUENCE(seq_NDL_Kill_LeapF, char_script_Needler, "NDL_Kill_LeapF", sq_idx_NDL_Kill_LeapF) // FUNCTION: SHH 0x109fdb40 // FUNCTION: SHH360 0x82d4dc20

SCRIPT_SEQUENCE_INIT(seq_NDL_Kill_LeapF) // FUNCTION: SHH 0x109fdb90 // FUNCTION: SHH360 0x82d4bbe0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Ndl_leg_ram";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Kill_LeapF) // FUNCTION: SHH 0x109fdbd0 // FUNCTION: SHH360 0x82d4bc18
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fde50 // FUNCTION: SHH360 0x82d499a8

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x109fde70 // FUNCTION: SHH360 0x82d499b0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false);) // FUNCTION: SHH 0x109fde90 // FUNCTION: SHH360 0x82d499b8



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Kill_Order_Walk, 0, 10, true);) // FUNCTION: SHH 0x109fded0 // FUNCTION: SHH360 0x82d49a00


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TFrameRangeCondition condition(0, 3, -1), c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fdf00 // FUNCTION: SHH360 0x82d49a20

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TFrameRangeCondition condition(4, 4, 0), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, true); c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fdf40 // FUNCTION: SHH360 0x82d49a40



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TFrameRangeCondition condition(5, 10, -1), c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fdfa0 // FUNCTION: SHH360 0x82d49aa8

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TFrameRangeCondition condition(11, 11, 0), c.Coll_EnableDefensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableDefensive(c.m_capsule_Dbind_rightBlade, false); c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fdfe0 // FUNCTION: SHH360 0x82d49ac8



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TFrameRangeCondition condition(12, 20, -1), c.Phys_Nudge(0.0f, 0.0f, 1.5f);) // FUNCTION: SHH 0x109fe040 // FUNCTION: SHH360 0x82d49b30

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Kill_LeapF, char_script_Needler, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x109fe080 // FUNCTION: SHH360 0x82d49b50
SCRIPT_SEQUENCE_TICK(seq_NDL_Kill_LeapF, char_script_Needler) // FUNCTION: SHH 0x109fe0a0 // FUNCTION: SHH360 0x82d49b58
	c.Melee_OfferPerfectDefense("DodgeRoll_R", 7, -1, 0);



SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Kill_LeapF) // FUNCTION: SHH360 0x82d4dc88








short sq_idx_Needler_Ceil_Drop;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Drop, char_script_Needler, "Needler_Ceil_Drop", sq_idx_Needler_Ceil_Drop) // FUNCTION: SHH 0x109fe0e0 // FUNCTION: SHH360 0x82d4dcd8

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Drop) // FUNCTION: SHH 0x109fe130 // FUNCTION: SHH360 0x82d4be68
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Ceil_Idle";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Drop) // FUNCTION: SHH 0x109fe180 // FUNCTION: SHH360 0x82d4bea8
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Drop, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fe2e0 // FUNCTION: SHH360 0x82d49ba0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Drop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bAllowCeilingBoundToggle = false;) // FUNCTION: SHH 0x109fe300 // FUNCTION: SHH360 0x82d49ba8
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Drop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fe320 // FUNCTION: SHH360 0x82d49bb8


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Drop, char_script_Needler, TFrameRangeCondition condition(0, 22, -1), if (c.bCylinderIsInverted && c.giCommand_On(SCRIPT_COMMAND_ACTION, 0) <= 0) { c.Blend(sq_idx_Needler_Ceil_Idle, 0, 10, false); }) // FUNCTION: SHH 0x109fe350 // FUNCTION: SHH360 0x82d49bc8


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Drop, char_script_Needler, TFrameRangeCondition condition(23, 23, 0),
		c.EnableNormalGravity(true);
		c.bInvertedGravityDebug = false;) // FUNCTION: SHH 0x109fe3a0 // FUNCTION: SHH360 0x82d49c30
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Drop, char_script_Needler, TFrameRangeCondition condition(24, -1, -1), ) // FUNCTION: SHH 0x109fe3d0 // FUNCTION: SHH360 0x82d49c70
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Drop, char_script_Needler) // FUNCTION: SHH 0x109fe3f0 // FUNCTION: SHH360 0x82d49c78
	if (c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = true; } else { c.bAllowCeilingBoundToggle = false; c.BlendFromCommittedState(-1, -1); }







SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Drop) // FUNCTION: SHH360 0x82d4dd40



short sq_idx_Needler_Ceil_Attk;
SCRIPT_SEQUENCE(seq_Needler_Ceil_Attk, char_script_Needler, "Needler_Ceil_Attk", sq_idx_Needler_Ceil_Attk) // FUNCTION: SHH 0x109fe450 // FUNCTION: SHH360 0x82d4dd90

SCRIPT_SEQUENCE_INIT(seq_Needler_Ceil_Attk) // FUNCTION: SHH 0x109fe4a0 // FUNCTION: SHH360 0x82d4c000
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NDL_ceiling_attack";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Needler_Ceil_Attk) // FUNCTION: SHH 0x109fe4f0 // FUNCTION: SHH360 0x82d4c048
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109fe7c0 // FUNCTION: SHH360 0x82d49ce8
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Phys_AddVeloc(0.0f, 0.0f, 150.0f);

		c.SetStickToGround(false);) // FUNCTION: SHH 0x109fe7e0 // FUNCTION: SHH360 0x82d49cf0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fe820 // FUNCTION: SHH360 0x82d49d40


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SetStickToGround(true);) // FUNCTION: SHH 0x109fe850 // FUNCTION: SHH360 0x82d49d50


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(0, 13, -1), if (c.Player_Controlled() && c.giCommand_On(SCRIPT_COMMAND_ACTION, 0) <= 0 && c.bCylinderIsInverted) { c.Blend(sq_idx_Needler_Ceil_Idle, 0, 10, false); }) // FUNCTION: SHH 0x109fe870 // FUNCTION: SHH360 0x82d49d60


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(14, 14, 0),
		c.EnableNormalGravity(true);
		c.SetStickToGround(false);
		c.bInvertedGravityDebug = false;) // FUNCTION: SHH 0x109fe8d0 // FUNCTION: SHH360 0x82d49de0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(15, 25, -1), ) // FUNCTION: SHH 0x109fe910 // FUNCTION: SHH360 0x82d49e28
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(26, 26, 0), c.CurSequence_SetCategory(_sqcat_ceiling, false, -1); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 1.0f, 1.0f);) // FUNCTION: SHH 0x109fe930 // FUNCTION: SHH360 0x82d49e30


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(27, 33, -1), ) // FUNCTION: SHH 0x109fe9c0 // FUNCTION: SHH360 0x82d49ec8
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightFoot);) // FUNCTION: SHH 0x109fe9e0 // FUNCTION: SHH360 0x82d49ed0


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Ceil_Attk, char_script_Needler, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x109fea50 // FUNCTION: SHH360 0x82d49f30
SCRIPT_SEQUENCE_TICK(seq_Needler_Ceil_Attk, char_script_Needler) // FUNCTION: SHH 0x109fea70 // FUNCTION: SHH360 0x82d49f38
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 18, -1, 15);
	c.rNDLDistanceToGround = c.DistToGroundOffset(0.0f, 0.0f, -10.0f, 400.0f, false, 0);
	int iCurTick = c.Anim_GetTick(0);
	if (iCurTick >= 34)
	{
		if (c.bCylinderIsInverted)
		{
			c.bAllowCeilingBoundToggle = true;
		}
		else
		{
			c.bAllowCeilingBoundToggle = false;
			c.BlendFromCommittedState(-1, -1);
		}
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Ceil_Attk) // FUNCTION: SHH360 0x82d4ddf8








short sq_idx_NDL_Grab_Attempt;
SCRIPT_SEQUENCE(seq_NDL_Grab_Attempt, char_script_Needler, "NDL_Grab_Attempt", sq_idx_NDL_Grab_Attempt) // FUNCTION: SHH 0x109feb30 // FUNCTION: SHH360 0x82d4de48

SCRIPT_SEQUENCE_INIT(seq_NDL_Grab_Attempt) // FUNCTION: SHH 0x109feb80 // FUNCTION: SHH360 0x82d4c2e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Grapple_Attempt";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Grab_Attempt) // FUNCTION: SHH 0x109febc0 // FUNCTION: SHH360 0x82d4c318
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109feda0 // FUNCTION: SHH360 0x82d4a008
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109fedc0 // FUNCTION: SHH360 0x82d4a010


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TFrameRangeCondition condition(0, 32, -1), ) // FUNCTION: SHH 0x109fedf0 // FUNCTION: SHH360 0x82d4a020
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TFrameRangeCondition condition(33, 33, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 1.0f, 1.0f); c.AI_GetBrain().Set_AggressionLevel((EAIAggressionLevel)1); c.AI_GetBrain().Set_Confidence(100.0f);) // FUNCTION: SHH 0x109fee10 // FUNCTION: SHH360 0x82d4a028





	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TFrameRangeCondition condition(34, 39, -1), ) // FUNCTION: SHH 0x109feec0 // FUNCTION: SHH360 0x82d4a0d0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TFrameRangeCondition condition(40, 40, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftFoot);) // FUNCTION: SHH 0x109feee0 // FUNCTION: SHH360 0x82d4a0d8

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Grab_Attempt, char_script_Needler, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x109fef50 // FUNCTION: SHH360 0x82d4a138
SCRIPT_SEQUENCE_TICK(seq_NDL_Grab_Attempt, char_script_Needler) // FUNCTION: SHH 0x109fef70 // FUNCTION: SHH360 0x82d4a140
	c.Melee_OfferPerfectDefense("Dodge_L", 23, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Grab_Attempt) // FUNCTION: SHH360 0x82d4deb0



short sq_idx_GA_NDL_Grab_Connect;
SCRIPT_SEQUENCE(seq_GA_NDL_Grab_Connect, char_script_Needler, "GA_NDL_Grab_Connect", sq_idx_GA_NDL_Grab_Connect) // FUNCTION: SHH 0x109fefb0 // FUNCTION: SHH360 0x82d4df00
SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Grab_Connect) // FUNCTION: SHH 0x109ff000 // FUNCTION: SHH360 0x82d4c4e8
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GA_NDL_Grapple_Grab";

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Grab_Connect) // FUNCTION: SHH 0x109ff030 // FUNCTION: SHH360 0x82d4c510
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Connect, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109ff0f0 // FUNCTION: SHH360 0x82d4a188
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Connect, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Grapple_Grab(true, false, false);

		c.Target_Trans("GR_NDL_Grab_Connect", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x109ff110 // FUNCTION: SHH360 0x82d4a190
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Connect, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Blend(sq_idx_GA_NDL_Grab_Struggle, 0, 10, false);


		c.Target_Trans("GR_NDL_Grab_Struggle", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x109ff160 // FUNCTION: SHH360 0x82d4a200
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Connect, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ff1b0 // FUNCTION: SHH360 0x82d4a278
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Grab_Connect, char_script_Needler) // FUNCTION: SHH 0x109ff1d0 // FUNCTION: SHH360 0x82d4a280

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Grab_Connect) // FUNCTION: SHH360 0x82d4df68



short sq_idx_GA_NDL_Grab_Struggle;
SCRIPT_SEQUENCE(seq_GA_NDL_Grab_Struggle, char_script_Needler, "GA_NDL_Grab_Struggle", sq_idx_GA_NDL_Grab_Struggle) // FUNCTION: SHH 0x109ff200 // FUNCTION: SHH360 0x82d4dfb8
SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Grab_Struggle) // FUNCTION: SHH 0x109ff250 // FUNCTION: SHH360 0x82d4c5e8
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GA_NDL_Grapple_Struggle";
	m_speed = 0.3f;

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Grab_Struggle) // FUNCTION: SHH 0x109ff290 // FUNCTION: SHH360 0x82d4c620


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Struggle, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109ff330 // FUNCTION: SHH360 0x82d4a288
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Struggle, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109ff350 // FUNCTION: SHH360 0x82d4a290


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Struggle, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ff380 // FUNCTION: SHH360 0x82d4a2a0
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Grab_Struggle, char_script_Needler) // FUNCTION: SHH 0x109ff3a0 // FUNCTION: SHH360 0x82d4a2a8

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Grab_Struggle) // FUNCTION: SHH360 0x82d4e020



short sq_idx_GA_NDL_Grab_Fail;
SCRIPT_SEQUENCE(seq_GA_NDL_Grab_Fail, char_script_Needler, "GA_NDL_Grab_Fail", sq_idx_GA_NDL_Grab_Fail) // FUNCTION: SHH 0x109ff3d0 // FUNCTION: SHH360 0x82d4e070
SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Grab_Fail) // FUNCTION: SHH 0x109ff420 // FUNCTION: SHH360 0x82d4c6e0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GA_NDL_Grapple_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Grab_Fail) // FUNCTION: SHH 0x109ff460 // FUNCTION: SHH360 0x82d4c718
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109ff680 // FUNCTION: SHH360 0x82d4a2b0
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Coll_EnableDefensive(c.m_capsule_Dbind_rightFoot, false);) // FUNCTION: SHH 0x109ff6a0 // FUNCTION: SHH360 0x82d4a2b8


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableAllDefensive(true);) // FUNCTION: SHH 0x109ff6d0 // FUNCTION: SHH360 0x82d4a2c8


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Needler_Idle_TempStun, 0, 30, false);) // FUNCTION: SHH 0x109ff6f0 // FUNCTION: SHH360 0x82d4a2d8


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TFrameRangeCondition condition(0, 59, -1), ) // FUNCTION: SHH 0x109ff720 // FUNCTION: SHH360 0x82d4a2f8
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TFrameRangeCondition condition(60, 60, 0), c.Anim_SetSpeed(0.4f, 0);) // FUNCTION: SHH 0x109ff740 // FUNCTION: SHH360 0x82d4a300

	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TFrameRangeCondition condition(61, 79, -1), ) // FUNCTION: SHH 0x109ff770 // FUNCTION: SHH360 0x82d4a318
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TFrameRangeCondition condition(80, 80, 0), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x109ff790 // FUNCTION: SHH360 0x82d4a320

	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Fail, char_script_Needler, TFrameRangeCondition condition(81, -1, -1), ) // FUNCTION: SHH 0x109ff7c0 // FUNCTION: SHH360 0x82d4a338
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Grab_Fail, char_script_Needler) // FUNCTION: SHH 0x109ff7e0 // FUNCTION: SHH360 0x82d4a340

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Grab_Fail) // FUNCTION: SHH360 0x82d4e0d8



short sq_idx_GA_NDL_Grab_Win;
SCRIPT_SEQUENCE(seq_GA_NDL_Grab_Win, char_script_Needler, "GA_NDL_Grab_Win", sq_idx_GA_NDL_Grab_Win) // FUNCTION: SHH 0x109ff810 // FUNCTION: SHH360 0x82d4e128

SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Grab_Win) // FUNCTION: SHH 0x109ff860 // FUNCTION: SHH360 0x82d4c918
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GA_NDL_Grapple_Succ";
	m_speed = 1.35f;

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Grab_Win) // FUNCTION: SHH 0x109ff8b0 // FUNCTION: SHH360 0x82d4c958
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Win, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x109ff950 // FUNCTION: SHH360 0x82d4a348
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Win, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109ff970 // FUNCTION: SHH360 0x82d4a350


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Grab_Win, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ff9a0 // FUNCTION: SHH360 0x82d4a360
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Grab_Win, char_script_Needler) // FUNCTION: SHH 0x109ff9c0 // FUNCTION: SHH360 0x82d4a368

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Grab_Win) // FUNCTION: SHH360 0x82d4e190

// FUNCTION: SHH360 0x831bf520 static ??__Eseq_Needler_LegL_Stab_inst@seq_Needler_LegL_Stab_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf598 static ??__Eseq_Needler_LegR_Swipe_inst@seq_Needler_LegR_Swipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf610 static ??__Eseq_Needler_LegL_AttackL_inst@seq_Needler_LegL_AttackL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf688 static ??__Eseq_Needler_LegR_AttackR_inst@seq_Needler_LegR_AttackR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf700 static ??__Eseq_NDL_HeavyLegAtk_Start_inst@seq_NDL_HeavyLegAtk_Start_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf778 static ??__Eseq_NDL_HeavyLegAtk_Walk_inst@seq_NDL_HeavyLegAtk_Walk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf7f0 static ??__Eseq_NDL_HeavyLegAtk_inst@seq_NDL_HeavyLegAtk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf868 static ??__Eseq_NDL_RaiseUp_inst@seq_NDL_RaiseUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf8e0 static ??__Eseq_NDL_Kill_Order_Walk_inst@seq_NDL_Kill_Order_Walk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf958 static ??__Eseq_NDL_Kill_Order_Walk2_inst@seq_NDL_Kill_Order_Walk2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf9d0 static ??__Eseq_NDL_BackLeg_Stab_inst@seq_NDL_BackLeg_Stab_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bfa48 static ??__Eseq_NDL_LeapF_Start_inst@seq_NDL_LeapF_Start_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bfac0 static ??__Eseq_NDL_LeapF_Attack_inst@seq_NDL_LeapF_Attack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bfb38 static ??__Eseq_NDL_Kill_Start_inst@seq_NDL_Kill_Start_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bfbb0 static ??__Eseq_NDL_Kill_LeapF_inst@seq_NDL_Kill_LeapF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bfc28 static ??__Eseq_Needler_Ceil_Drop_inst@seq_Needler_Ceil_Drop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bfca0 static ??__Eseq_Needler_Ceil_Attk_inst@seq_Needler_Ceil_Attk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bfd18 static ??__Eseq_NDL_Grab_Attempt_inst@seq_NDL_Grab_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bfd90 static ??__Eseq_GA_NDL_Grab_Connect_inst@seq_GA_NDL_Grab_Connect_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bfe08 static ??__Eseq_GA_NDL_Grab_Struggle_inst@seq_GA_NDL_Grab_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bfe80 static ??__Eseq_GA_NDL_Grab_Fail_inst@seq_GA_NDL_Grab_Fail_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bfef8 static ??__Eseq_GA_NDL_Grab_Win_inst@seq_GA_NDL_Grab_Win_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8cd8 static ??__Fseq_Needler_LegL_Stab_inst@seq_Needler_LegL_Stab_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8d30 static ??__Fseq_Needler_LegR_Swipe_inst@seq_Needler_LegR_Swipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8d88 static ??__Fseq_Needler_LegL_AttackL_inst@seq_Needler_LegL_AttackL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8de0 static ??__Fseq_Needler_LegR_AttackR_inst@seq_Needler_LegR_AttackR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8e38 static ??__Fseq_NDL_HeavyLegAtk_Start_inst@seq_NDL_HeavyLegAtk_Start_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8e90 static ??__Fseq_NDL_HeavyLegAtk_Walk_inst@seq_NDL_HeavyLegAtk_Walk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8ee8 static ??__Fseq_NDL_HeavyLegAtk_inst@seq_NDL_HeavyLegAtk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8f40 static ??__Fseq_NDL_RaiseUp_inst@seq_NDL_RaiseUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8f98 static ??__Fseq_NDL_Kill_Order_Walk_inst@seq_NDL_Kill_Order_Walk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8ff0 static ??__Fseq_NDL_Kill_Order_Walk2_inst@seq_NDL_Kill_Order_Walk2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9048 static ??__Fseq_NDL_BackLeg_Stab_inst@seq_NDL_BackLeg_Stab_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f90a0 static ??__Fseq_NDL_LeapF_Start_inst@seq_NDL_LeapF_Start_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f90f8 static ??__Fseq_NDL_LeapF_Attack_inst@seq_NDL_LeapF_Attack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9150 static ??__Fseq_NDL_Kill_Start_inst@seq_NDL_Kill_Start_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f91a8 static ??__Fseq_NDL_Kill_LeapF_inst@seq_NDL_Kill_LeapF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9200 static ??__Fseq_Needler_Ceil_Drop_inst@seq_Needler_Ceil_Drop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9258 static ??__Fseq_Needler_Ceil_Attk_inst@seq_Needler_Ceil_Attk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f92b0 static ??__Fseq_NDL_Grab_Attempt_inst@seq_NDL_Grab_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9308 static ??__Fseq_GA_NDL_Grab_Connect_inst@seq_GA_NDL_Grab_Connect_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9360 static ??__Fseq_GA_NDL_Grab_Struggle_inst@seq_GA_NDL_Grab_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f93b8 static ??__Fseq_GA_NDL_Grab_Fail_inst@seq_GA_NDL_Grab_Fail_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9410 static ??__Fseq_GA_NDL_Grab_Win_inst@seq_GA_NDL_Grab_Win_namespace@@YAXXZ
