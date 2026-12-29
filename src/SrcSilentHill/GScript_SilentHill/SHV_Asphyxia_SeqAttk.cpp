// SHV_Asphyxia_SeqAttk.cpp
#include "SHV_AsphyxiaCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"








short sq_idx_Asph_SlashL;
SCRIPT_SEQUENCE(seq_Asph_SlashL, char_script_Asphyxia, "Asph_SlashL", sq_idx_Asph_SlashL) // FUNCTION: SHH 0x10a7cc10 // FUNCTION: SHH360 0x82da7700

SCRIPT_SEQUENCE_INIT(seq_Asph_SlashL) // FUNCTION: SHH 0x10a7cc60 // FUNCTION: SHH360 0x82da61c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_SlashL";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_SlashL) // FUNCTION: SHH 0x10a7cca0 // FUNCTION: SHH360 0x82da61f8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a7cf70 // FUNCTION: SHH360 0x82da4f30
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 0.5f, 0.0f, 0, false, 0x20000000); c.iSuccessfulDodges = 3; c.tTicksSpentInSeq = 0; c.ScriptOnHit(TIDString("ComboHit"), c.stalkTarget);) // FUNCTION: SHH 0x10a7cf90 // FUNCTION: SHH360 0x82da4f38





	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, false); c.Coll_EnableOffensive(c.m_capsule_DrightForearm_B, false); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_B, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a7d050 // FUNCTION: SHH360 0x82da4fd8



	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a7d0e0 // FUNCTION: SHH360 0x82da5068


	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(0, 31, -1), ) // FUNCTION: SHH 0x10a7d110 // FUNCTION: SHH360 0x82da5078
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(32, 32, 0), c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, true); c.Coll_EnableOffensive(c.m_capsule_DrightForearm_B, true); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_B, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a7d130 // FUNCTION: SHH360 0x82da5080

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(33, 38, -1), ) // FUNCTION: SHH 0x10a7d1b0 // FUNCTION: SHH360 0x82da5100
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(39, 39, 0), c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, false); c.Coll_EnableOffensive(c.m_capsule_DrightForearm_B, false); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_B, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a7d1d0 // FUNCTION: SHH360 0x82da5108

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(40, 49, -1), ) // FUNCTION: SHH 0x10a7d250 // FUNCTION: SHH360 0x82da5188
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(50, 50, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_SlashR, 0, 10, false, 24);) // FUNCTION: SHH 0x10a7d270 // FUNCTION: SHH360 0x82da5190

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashL, char_script_Asphyxia, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10a7d2b0 // FUNCTION: SHH360 0x82da5200
SCRIPT_SEQUENCE_TICK(seq_Asph_SlashL, char_script_Asphyxia) // FUNCTION: SHH 0x10a7d2d0 // FUNCTION: SHH360 0x82da5208
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
	c.Melee_OfferPerfectDefense("Dodge_L", 10, 24, 10);
	c.tTicksSpentInSeq++;

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_SlashL) // FUNCTION: SHH360 0x82da7318



short sq_idx_Asph_SlashR;
SCRIPT_SEQUENCE(seq_Asph_SlashR, char_script_Asphyxia, "Asph_SlashR", sq_idx_Asph_SlashR) // FUNCTION: SHH 0x10a7d350 // FUNCTION: SHH360 0x82da7368

SCRIPT_SEQUENCE_INIT(seq_Asph_SlashR) // FUNCTION: SHH 0x10a7d3a0 // FUNCTION: SHH360 0x82da6490
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_SlashR";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_SlashR) // FUNCTION: SHH 0x10a7d3e0 // FUNCTION: SHH360 0x82da64c8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a7d6b0 // FUNCTION: SHH360 0x82da5280
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 0.5f, 0.0f, 0, false, 0x20000000); c.tTicksSpentInSeq = 0; c.ScriptOnHit(TIDString("ComboHit"), c.stalkTarget);) // FUNCTION: SHH 0x10a7d6d0 // FUNCTION: SHH360 0x82da5288




	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Coll_EnableOffensive(c.m_capsule_DleftForearm_A, false); c.Coll_EnableOffensive(c.m_capsule_DleftForearm_B, false); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_B, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a7d780 // FUNCTION: SHH360 0x82da5320



	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a7d810 // FUNCTION: SHH360 0x82da53b0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(0, 31, -1), ) // FUNCTION: SHH 0x10a7d840 // FUNCTION: SHH360 0x82da53c0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(32, 32, 0), c.Coll_EnableOffensive(c.m_capsule_DleftForearm_A, true); c.Coll_EnableOffensive(c.m_capsule_DleftForearm_B, true); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_B, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a7d860 // FUNCTION: SHH360 0x82da53c8

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(33, 38, -1), ) // FUNCTION: SHH 0x10a7d8e0 // FUNCTION: SHH360 0x82da5448
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(39, 39, 0), c.Coll_EnableOffensive(c.m_capsule_DleftForearm_A, false); c.Coll_EnableOffensive(c.m_capsule_DleftForearm_B, false); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_B, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a7d900 // FUNCTION: SHH360 0x82da5450

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(40, 49, -1), ) // FUNCTION: SHH 0x10a7d980 // FUNCTION: SHH360 0x82da54d0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(50, 50, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_SlashUp, 0, 10, false, 24);) // FUNCTION: SHH 0x10a7d9a0 // FUNCTION: SHH360 0x82da54d8

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashR, char_script_Asphyxia, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10a7d9e0 // FUNCTION: SHH360 0x82da5548
SCRIPT_SEQUENCE_TICK(seq_Asph_SlashR, char_script_Asphyxia) // FUNCTION: SHH 0x10a7da00 // FUNCTION: SHH360 0x82da5550
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
	c.Melee_OfferPerfectDefense("Dodge_R", 10, 24, 10);
	c.tTicksSpentInSeq++;

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_SlashR) // FUNCTION: SHH360 0x82da73d0



short sq_idx_Asph_SlashUp;
SCRIPT_SEQUENCE(seq_Asph_SlashUp, char_script_Asphyxia, "Asph_SlashUp", sq_idx_Asph_SlashUp) // FUNCTION: SHH 0x10a7da80 // FUNCTION: SHH360 0x82da7420

SCRIPT_SEQUENCE_INIT(seq_Asph_SlashUp) // FUNCTION: SHH 0x10a7dad0 // FUNCTION: SHH360 0x82da6760
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_UpSlash";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_SlashUp) // FUNCTION: SHH 0x10a7db10 // FUNCTION: SHH360 0x82da6798
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a7dd30 // FUNCTION: SHH360 0x82da55c8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 0.5f, 0.0f, 0, false, 0x20000000); c.ScriptOnHit(TIDString("ComboHit"), c.stalkTarget); c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a7dd50 // FUNCTION: SHH360 0x82da55d0




	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, false); c.Coll_EnableOffensive(c.m_capsule_DrightForearm_B, false); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_B, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a7de00 // FUNCTION: SHH360 0x82da5668



	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bUppercutHit) { c.bUppercutHit = false; c.iAttackDelay = 0; c.Blend(sq_idx_Asph_WalkB_Forced, 0, 10, false); } else { if (c.iSuccessfulDodges == 3) { c.iAttackDelay = 180; } else { if (c.iSuccessfulDodges == 2) { c.iAttackDelay = 90; } else { c.iAttackDelay = 40; } } c.Blend(sq_idx_Asph_Idle_Forced, 0, 10, false); }) // FUNCTION: SHH 0x10a7de90 // FUNCTION: SHH360 0x82da56f8



















	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10a7df40 // FUNCTION: SHH360 0x82da5770
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TFrameRangeCondition condition(40, 40, 0), c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, true); c.Coll_EnableOffensive(c.m_capsule_DrightForearm_B, true); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_B, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a7df60 // FUNCTION: SHH360 0x82da5778

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TFrameRangeCondition condition(41, 47, -1), ) // FUNCTION: SHH 0x10a7dfe0 // FUNCTION: SHH360 0x82da57f8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TFrameRangeCondition condition(48, 48, 0), c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, false); c.Coll_EnableOffensive(c.m_capsule_DrightForearm_B, false); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_B, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a7e000 // FUNCTION: SHH360 0x82da5800

	SCRIPT_SEQUENCE_EVENT(seq_Asph_SlashUp, char_script_Asphyxia, TFrameRangeCondition condition(49, 75, -1), ) // FUNCTION: SHH 0x10a7e080 // FUNCTION: SHH360 0x82da5880
SCRIPT_SEQUENCE_TICK(seq_Asph_SlashUp, char_script_Asphyxia) // FUNCTION: SHH 0x10a7e0a0 // FUNCTION: SHH360 0x82da5888
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1))
	{
		c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
	}
	c.Melee_OfferPerfectDefense("Dodge_B", 25, 35, 10);
	c.tTicksSpentInSeq++;
SCRIPT_SEQUENCE_INSTANCE(seq_Asph_SlashUp) // FUNCTION: SHH360 0x82da7488


short sq_idx_Asph_TailWhip;
SCRIPT_SEQUENCE(seq_Asph_TailWhip, char_script_Asphyxia, "Asph_TailWhip", sq_idx_Asph_TailWhip) // FUNCTION: SHH 0x10a7e130 // FUNCTION: SHH360 0x82da74d8

SCRIPT_SEQUENCE_INIT(seq_Asph_TailWhip) // FUNCTION: SHH 0x10a7e180 // FUNCTION: SHH360 0x82da69a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_TailLashL";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_TailWhip) // FUNCTION: SHH 0x10a7e1b0 // FUNCTION: SHH360 0x82da69c8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a7e520 // FUNCTION: SHH360 0x82da5920
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 0.5f, 0.0f, 0, false, 0x20000000); c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a7e540 // FUNCTION: SHH360 0x82da5928



	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_DtailSpine3, false); c.Coll_EnableOffensive(c.m_capsule_DtailSpine9, false); c.Coll_EnableOffensive(c.m_capsule_DtailSpine14, false); c.ClearImmunity(0);) // FUNCTION: SHH 0x10a7e590 // FUNCTION: SHH360 0x82da5988



	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a7e5f0 // FUNCTION: SHH360 0x82da59f0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(0, 56, -1), ) // FUNCTION: SHH 0x10a7e620 // FUNCTION: SHH360 0x82da5a00
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(57, 57, 0), c.Coll_EnableOffensive(c.m_capsule_DtailSpine3, true); c.Coll_EnableOffensive(c.m_capsule_DtailSpine9, true); c.Coll_EnableOffensive(c.m_capsule_DtailSpine14, true); c.Coll_CapsuleScale(c.m_capsule_DtailSpine3, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DtailSpine9, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DtailSpine14, 1.0f, 1.0f); c.Anim_SetSpeed(0.6f, 0);) // FUNCTION: SHH 0x10a7e640 // FUNCTION: SHH360 0x82da5a08


	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(58, 60, -1), ) // FUNCTION: SHH 0x10a7e700 // FUNCTION: SHH360 0x82da5ac0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(61, 61, 0), c.FX_SpawnTransient(c.fxAsphAttackEvent, TIDStringLiteral("IDS_FX_ASPHYXIA_TAIL")); c.FX_AttachBone(c.fxAsphAttackEvent, TIDStringLiteral("tailSpine14"), false, 0); c.FX_SendEvent(c.fxAsphAttackEvent, PEM_TRIGGER);) // FUNCTION: SHH 0x10a7e720 // FUNCTION: SHH360 0x82da5ac8

	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(62, 76, -1), ) // FUNCTION: SHH 0x10a7e800 // FUNCTION: SHH360 0x82da5b68
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(77, 77, 0), c.Coll_EnableOffensive(c.m_capsule_DtailSpine3, false); c.Coll_EnableOffensive(c.m_capsule_DtailSpine9, false); c.Coll_EnableOffensive(c.m_capsule_DtailSpine14, false);) // FUNCTION: SHH 0x10a7e820 // FUNCTION: SHH360 0x82da5b70

	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(78, 80, -1), ) // FUNCTION: SHH 0x10a7e880 // FUNCTION: SHH360 0x82da5bc8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(81, 81, 0), c.FX_SendEvent(c.fxAsphAttackEvent, PEM_UNTRIGGER); c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a7e8a0 // FUNCTION: SHH360 0x82da5bd0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_TailWhip, char_script_Asphyxia, TFrameRangeCondition condition(82, -1, -1), ) // FUNCTION: SHH 0x10a7e8e0 // FUNCTION: SHH360 0x82da5c20
SCRIPT_SEQUENCE_TICK(seq_Asph_TailWhip, char_script_Asphyxia) // FUNCTION: SHH 0x10a7e900 // FUNCTION: SHH360 0x82da5c28
	if (c.TargetInFOV(120.0f, 0, false, c.stalkTarget))
	{
		c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
	}
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 53, 54, 30);
	c.tTicksSpentInSeq++;
SCRIPT_SEQUENCE_INSTANCE(seq_Asph_TailWhip) // FUNCTION: SHH360 0x82da7540



short sq_idx_Asph_Scream;
SCRIPT_SEQUENCE(seq_Asph_Scream, char_script_Asphyxia, "Asph_Scream", sq_idx_Asph_Scream) // FUNCTION: SHH 0x10a7e9a0 // FUNCTION: SHH360 0x82da7590

SCRIPT_SEQUENCE_INIT(seq_Asph_Scream) // FUNCTION: SHH 0x10a7e9f0 // FUNCTION: SHH360 0x82da6cf0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_Scream";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Scream) // FUNCTION: SHH 0x10a7ea20 // FUNCTION: SHH360 0x82da7118
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a7ec40 // FUNCTION: SHH360 0x82da5cc8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 0.5f, 0.0f, 0, false, 0x20000000); c.tTicksSpentInSeq = 0; c.FX_SpawnTransient(c.fxAsphScreamEvent, TIDStringLiteral("IDS_FX_ASPHYXIA_SCREAM")); c.FX_AttachBone(c.fxAsphScreamEvent, TIDStringLiteral("neck1"), false, 0); c.FX_SendEvent(c.fxAsphScreamEvent, PEM_TRIGGER); c.ScriptOnHit(TIDString("ScreamHit"), c.stalkTarget); c.bShootProjectile = true;) // FUNCTION: SHH 0x10a7ec60 // FUNCTION: SHH360 0x82da5cd0






	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bScreamHit) { c.Blend(sq_idx_Asph_WalkF_Forced, 0, 10, false); } else { c.Blend(sq_idx_Asph_Taunt3, 0, 10, false); }) // FUNCTION: SHH 0x10a7edc0 // FUNCTION: SHH360 0x82da5dd8










	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bShootProjectile = true; c.ClearImmunity(0); c.FX_SendEvent(c.fxAsphScreamEvent, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10a7ee20 // FUNCTION: SHH360 0x82da5e10




	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10a7ee60 // FUNCTION: SHH360 0x82da5e60
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TFrameRangeCondition condition(48, 48, 0), ) // FUNCTION: SHH 0x10a7ee80 // FUNCTION: SHH360 0x82da5e68
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TFrameRangeCondition condition(49, 116, -1), if (c.Target_IsSqCat(_sqcat_perfectDefense, -1)) { c.Anim_SetSpeed(1.5f, 0); c.bShootProjectile = false; } if (c.bShootProjectile && c.Anim_GetTick(0) % 3 != 0 && c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) c.Projectile(8, TProjectileInfo(TIDString("neck1"), 0.0f, 0.0f, 0.0f), TProjectileInfo(0.0f, 0.0f), 0);) // FUNCTION: SHH 0x10a7eea0 // FUNCTION: SHH360 0x82da6d18













	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TFrameRangeCondition condition(117, 117, 0), c.FX_SendEvent(c.fxAsphScreamEvent, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10a7f080 // FUNCTION: SHH360 0x82da5e70

	SCRIPT_SEQUENCE_EVENT(seq_Asph_Scream, char_script_Asphyxia, TFrameRangeCondition condition(118, -1, -1), ) // FUNCTION: SHH 0x10a7f0b0 // FUNCTION: SHH360 0x82da5e80
SCRIPT_SEQUENCE_TICK(seq_Asph_Scream, char_script_Asphyxia) // FUNCTION: SHH 0x10a7f0d0 // FUNCTION: SHH360 0x82da5e88
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 20, 38, 10);
	c.tTicksSpentInSeq++;
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
















SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Scream) // FUNCTION: SHH360 0x82da75f8



short sq_idx_Asph_OverheadSmash;
SCRIPT_SEQUENCE(seq_Asph_OverheadSmash, char_script_Asphyxia, "Asph_OverheadSmash", sq_idx_Asph_OverheadSmash) // FUNCTION: SHH 0x10a7f150 // FUNCTION: SHH360 0x82da7648

SCRIPT_SEQUENCE_INIT(seq_Asph_OverheadSmash) // FUNCTION: SHH 0x10a7f1a0 // FUNCTION: SHH360 0x82da6e58
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_OverheadSmash";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_OverheadSmash) // FUNCTION: SHH 0x10a7f1d0 // FUNCTION: SHH360 0x82da6e80
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a7f4a0 // FUNCTION: SHH360 0x82da5f00
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(5, 0.5f, 0.0f, 0, false, 536870912);

		c.bScreamHit = false;) // FUNCTION: SHH 0x10a7f4c0 // FUNCTION: SHH360 0x82da5f08
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a7f510 // FUNCTION: SHH360 0x82da5f60


	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, false); c.Coll_EnableOffensive(c.m_capsule_DleftForearm_A, false); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_A, 1.0f, 1.0f); c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a7f540 // FUNCTION: SHH360 0x82da5f70






	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(0, 65, -1), ) // FUNCTION: SHH 0x10a7f5e0 // FUNCTION: SHH360 0x82da6010
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(66, 66, 0), c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, true); c.Coll_EnableOffensive(c.m_capsule_DleftForearm_A, true); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_A, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a7f600 // FUNCTION: SHH360 0x82da6018



	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(67, 75, -1), ) // FUNCTION: SHH 0x10a7f680 // FUNCTION: SHH360 0x82da6098
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(76, 76, 0), c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, false); c.Coll_EnableOffensive(c.m_capsule_DleftForearm_A, false); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_A, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a7f6a0 // FUNCTION: SHH360 0x82da60a0



	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(77, 130, -1), ) // FUNCTION: SHH 0x10a7f720 // FUNCTION: SHH360 0x82da6120
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(131, 131, 0),
		c.ClearImmunity(0);
		c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10a7f740 // FUNCTION: SHH360 0x82da6128
	SCRIPT_SEQUENCE_EVENT(seq_Asph_OverheadSmash, char_script_Asphyxia, TFrameRangeCondition condition(132, -1, -1), ) // FUNCTION: SHH 0x10a7f780 // FUNCTION: SHH360 0x82da6170
SCRIPT_SEQUENCE_TICK(seq_Asph_OverheadSmash, char_script_Asphyxia) // FUNCTION: SHH 0x10a7f7a0 // FUNCTION: SHH360 0x82da6178
	c.Melee_OfferPerfectDefense("DodgeRoll_BLR", 49, 50, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_OverheadSmash) // FUNCTION: SHH360 0x82da76b0

// FUNCTION: SHH360 0x831c9d68 static ??__Eseq_Asph_SlashL_inst@seq_Asph_SlashL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9de0 static ??__Eseq_Asph_SlashR_inst@seq_Asph_SlashR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9e58 static ??__Eseq_Asph_SlashUp_inst@seq_Asph_SlashUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9ed0 static ??__Eseq_Asph_TailWhip_inst@seq_Asph_TailWhip_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9f48 static ??__Eseq_Asph_Scream_inst@seq_Asph_Scream_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9fc0 static ??__Eseq_Asph_OverheadSmash_inst@seq_Asph_OverheadSmash_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300788 static ??__Fseq_Asph_SlashL_inst@seq_Asph_SlashL_namespace@@YAXXZ
// FUNCTION: SHH360 0x833007e0 static ??__Fseq_Asph_SlashR_inst@seq_Asph_SlashR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300838 static ??__Fseq_Asph_SlashUp_inst@seq_Asph_SlashUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300890 static ??__Fseq_Asph_TailWhip_inst@seq_Asph_TailWhip_namespace@@YAXXZ
// FUNCTION: SHH360 0x833008e8 static ??__Fseq_Asph_Scream_inst@seq_Asph_Scream_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300940 static ??__Fseq_Asph_OverheadSmash_inst@seq_Asph_OverheadSmash_namespace@@YAXXZ
