// SHV_Amnion_SeqReaction.cpp
#include "SHV_AmnionCharacter.h"
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "GO.h"








short sq_idx_Amnion_HF_R2_FrontL;
SCRIPT_SEQUENCE(seq_Amnion_HF_R2_FrontL, char_script_Amnion, "Amnion_HF_R2_FrontL", sq_idx_Amnion_HF_R2_FrontL) // FUNCTION: SHH 0x10ab8410 // FUNCTION: SHH360 0x82dcec28

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R2_FrontL) // FUNCTION: SHH 0x10ab8460 // FUNCTION: SHH360 0x82dcbb10
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R2_FrontLeft";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R2_FrontL) // FUNCTION: SHH 0x10ab8490 // FUNCTION: SHH360 0x82dcbb38
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_FrontL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab8530 // FUNCTION: SHH360 0x82dcadc0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_FrontL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.CheckForLegArmorBreakThrough();) // FUNCTION: SHH 0x10ab8550 // FUNCTION: SHH360 0x82dcadc8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_FrontL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab8570 // FUNCTION: SHH360 0x82dcadd0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R2_FrontL, char_script_Amnion) // FUNCTION: SHH 0x10ab8590 // FUNCTION: SHH360 0x82dcadd8

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R2_FrontL) // FUNCTION: SHH360 0x82dcd870

short sq_idx_Amnion_HF_R2_FrontR;
SCRIPT_SEQUENCE(seq_Amnion_HF_R2_FrontR, char_script_Amnion, "Amnion_HF_R2_FrontR", sq_idx_Amnion_HF_R2_FrontR) // FUNCTION: SHH 0x10ab85c0 // FUNCTION: SHH360 0x82dcd8c0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R2_FrontR) // FUNCTION: SHH 0x10ab8610 // FUNCTION: SHH360 0x82dcbbf8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R2_FrontRight";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R2_FrontR) // FUNCTION: SHH 0x10ab8640 // FUNCTION: SHH360 0x82dcbc20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_FrontR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab86e0 // FUNCTION: SHH360 0x82dcade0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_FrontR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.CheckForLegArmorBreakThrough();) // FUNCTION: SHH 0x10ab8700 // FUNCTION: SHH360 0x82dcade8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_FrontR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab8720 // FUNCTION: SHH360 0x82dcadf0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R2_FrontR, char_script_Amnion) // FUNCTION: SHH 0x10ab8740 // FUNCTION: SHH360 0x82dcadf8

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R2_FrontR) // FUNCTION: SHH360 0x82dcd928

short sq_idx_Amnion_HF_R2_BackL;
SCRIPT_SEQUENCE(seq_Amnion_HF_R2_BackL, char_script_Amnion, "Amnion_HF_R2_BackL", sq_idx_Amnion_HF_R2_BackL) // FUNCTION: SHH 0x10ab8770 // FUNCTION: SHH360 0x82dcd978

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R2_BackL) // FUNCTION: SHH 0x10ab87c0 // FUNCTION: SHH360 0x82dcbce0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R2_BackLeft";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R2_BackL) // FUNCTION: SHH 0x10ab87f0 // FUNCTION: SHH360 0x82dcbd08
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_BackL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab8890 // FUNCTION: SHH360 0x82dcae00
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_BackL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.CheckForLegArmorBreakThrough();) // FUNCTION: SHH 0x10ab88b0 // FUNCTION: SHH360 0x82dcae08


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_BackL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab88d0 // FUNCTION: SHH360 0x82dcae10
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R2_BackL, char_script_Amnion) // FUNCTION: SHH 0x10ab88f0 // FUNCTION: SHH360 0x82dcae18

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R2_BackL) // FUNCTION: SHH360 0x82dcd9e0

short sq_idx_Amnion_HF_R2_BackR;
SCRIPT_SEQUENCE(seq_Amnion_HF_R2_BackR, char_script_Amnion, "Amnion_HF_R2_BackR", sq_idx_Amnion_HF_R2_BackR) // FUNCTION: SHH 0x10ab8920 // FUNCTION: SHH360 0x82dcda30

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R2_BackR) // FUNCTION: SHH 0x10ab8970 // FUNCTION: SHH360 0x82dcbdc8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R2_BackRight";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R2_BackR) // FUNCTION: SHH 0x10ab89a0 // FUNCTION: SHH360 0x82dcbdf0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_BackR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab8a40 // FUNCTION: SHH360 0x82dcae20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_BackR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.CheckForLegArmorBreakThrough();) // FUNCTION: SHH 0x10ab8a60 // FUNCTION: SHH360 0x82dcae28


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R2_BackR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab8a80 // FUNCTION: SHH360 0x82dcae30
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R2_BackR, char_script_Amnion) // FUNCTION: SHH 0x10ab8aa0 // FUNCTION: SHH360 0x82dcae38

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R2_BackR) // FUNCTION: SHH360 0x82dcda98

short sq_idx_Amnion_HF_R1_HeadHit;
SCRIPT_SEQUENCE(seq_Amnion_HF_R1_HeadHit, char_script_Amnion, "Amnion_HF_R1_HeadHit", sq_idx_Amnion_HF_R1_HeadHit) // FUNCTION: SHH 0x10ab8ad0 // FUNCTION: SHH360 0x82dcdae8

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R1_HeadHit) // FUNCTION: SHH 0x10ab8b20 // FUNCTION: SHH360 0x82dcbeb0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R1_Head";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R1_HeadHit) // FUNCTION: SHH 0x10ab8b50 // FUNCTION: SHH360 0x82dcbed8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab8c10 // FUNCTION: SHH360 0x82dcae40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadDamage"), TIDStringLiteral("ambilicalUpperBase"));) // FUNCTION: SHH 0x10ab8c30 // FUNCTION: SHH360 0x82dcae48


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab8d20 // FUNCTION: SHH360 0x82dcaed8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHit, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab8d50 // FUNCTION: SHH360 0x82dcaee8
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R1_HeadHit, char_script_Amnion) // FUNCTION: SHH 0x10ab8d70 // FUNCTION: SHH360 0x82dcaef0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R1_HeadHit) // FUNCTION: SHH360 0x82dcdb50

short sq_idx_Amnion_HF_R1_ProjectileHit;
SCRIPT_SEQUENCE(seq_Amnion_HF_R1_ProjectileHit, char_script_Amnion, "Amnion_HF_R1_ProjectileHit", sq_idx_Amnion_HF_R1_ProjectileHit) // FUNCTION: SHH 0x10ab8da0 // FUNCTION: SHH360 0x82dcdba0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R1_ProjectileHit) // FUNCTION: SHH 0x10ab8df0 // FUNCTION: SHH360 0x82dcbfb0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R1_Head";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R1_ProjectileHit) // FUNCTION: SHH 0x10ab8e20 // FUNCTION: SHH360 0x82dcbfd8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_ProjectileHit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab8ee0 // FUNCTION: SHH360 0x82dcaef8
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_ProjectileHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.iProjHitCtr == 0) { c.rProjHitTimer = TGO::GetTotalElapsedGameTime() + 4.0f; } c.iProjHitCtr++;) // FUNCTION: SHH360 0x82dcaf00
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_ProjectileHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.iProjHitCtr == 0) { c.rProjHitTimer = TGO::GetTotalElapsedGameTime() + 4.0; } c.iProjHitCtr++;) // FUNCTION: SHH 0x10ab8f00
#endif


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_ProjectileHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab8f50 // FUNCTION: SHH360 0x82dcaf58


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_ProjectileHit, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab8f80 // FUNCTION: SHH360 0x82dcaf68
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R1_ProjectileHit, char_script_Amnion) // FUNCTION: SHH 0x10ab8fa0 // FUNCTION: SHH360 0x82dcaf70

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R1_ProjectileHit) // FUNCTION: SHH360 0x82dcdc08

short sq_idx_Amnion_HF_R1_HeadHitL;
SCRIPT_SEQUENCE(seq_Amnion_HF_R1_HeadHitL, char_script_Amnion, "Amnion_HF_R1_HeadHitL", sq_idx_Amnion_HF_R1_HeadHitL) // FUNCTION: SHH 0x10ab8fd0 // FUNCTION: SHH360 0x82dcdc58

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R1_HeadHitL) // FUNCTION: SHH 0x10ab9020 // FUNCTION: SHH360 0x82dcc0b0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R1_HeadL";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R1_HeadHitL) // FUNCTION: SHH 0x10ab9050 // FUNCTION: SHH360 0x82dcc0d8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab9110 // FUNCTION: SHH360 0x82dcaf78
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadDamageFromLeft"), TIDStringLiteral("ambilicalUpperBase"));) // FUNCTION: SHH 0x10ab9130 // FUNCTION: SHH360 0x82dcaf80


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab9220 // FUNCTION: SHH360 0x82dcb010


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab9250 // FUNCTION: SHH360 0x82dcb020
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R1_HeadHitL, char_script_Amnion) // FUNCTION: SHH 0x10ab9270 // FUNCTION: SHH360 0x82dcb028

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R1_HeadHitL) // FUNCTION: SHH360 0x82dcdcc0

short sq_idx_Amnion_HF_R1_HeadHitR;
SCRIPT_SEQUENCE(seq_Amnion_HF_R1_HeadHitR, char_script_Amnion, "Amnion_HF_R1_HeadHitR", sq_idx_Amnion_HF_R1_HeadHitR) // FUNCTION: SHH 0x10ab92a0 // FUNCTION: SHH360 0x82dcdd10

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R1_HeadHitR) // FUNCTION: SHH 0x10ab92f0 // FUNCTION: SHH360 0x82dcc1b0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R1_HeadR";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R1_HeadHitR) // FUNCTION: SHH 0x10ab9320 // FUNCTION: SHH360 0x82dcc1d8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab93e0 // FUNCTION: SHH360 0x82dcb030
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadDamageFromRight"), TIDStringLiteral("ambilicalUpperBase"));) // FUNCTION: SHH 0x10ab9400 // FUNCTION: SHH360 0x82dcb038


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab94f0 // FUNCTION: SHH360 0x82dcb0c8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab9520 // FUNCTION: SHH360 0x82dcb0d8
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R1_HeadHitR, char_script_Amnion) // FUNCTION: SHH 0x10ab9540 // FUNCTION: SHH360 0x82dcb0e0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R1_HeadHitR) // FUNCTION: SHH360 0x82dcdd78

short sq_idx_Amnion_HF_R1_HeadHitD;
SCRIPT_SEQUENCE(seq_Amnion_HF_R1_HeadHitD, char_script_Amnion, "Amnion_HF_R1_HeadHitD", sq_idx_Amnion_HF_R1_HeadHitD) // FUNCTION: SHH 0x10ab9570 // FUNCTION: SHH360 0x82dcddc8

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R1_HeadHitD) // FUNCTION: SHH 0x10ab95c0 // FUNCTION: SHH360 0x82dcc2b0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R1_HeadDown";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R1_HeadHitD) // FUNCTION: SHH 0x10ab95f0 // FUNCTION: SHH360 0x82dcc2d8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitD, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab96b0 // FUNCTION: SHH360 0x82dcb0e8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitD, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadDamage"), TIDStringLiteral("ambilicalUpperBase"));) // FUNCTION: SHH 0x10ab96d0 // FUNCTION: SHH360 0x82dcb0f0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitD, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab97c0 // FUNCTION: SHH360 0x82dcb180


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_HeadHitD, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ab97f0 // FUNCTION: SHH360 0x82dcb190
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R1_HeadHitD, char_script_Amnion) // FUNCTION: SHH 0x10ab9810 // FUNCTION: SHH360 0x82dcb198

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R1_HeadHitD) // FUNCTION: SHH360 0x82dcde30

short sq_idx_Amnion_HF_R3_HeadHit;
SCRIPT_SEQUENCE(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, "Amnion_HF_R3_HeadHit", sq_idx_Amnion_HF_R3_HeadHit) // FUNCTION: SHH 0x10ab9840 // FUNCTION: SHH360 0x82dcde80

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R3_HeadHit) // FUNCTION: SHH 0x10ab9890 // FUNCTION: SHH360 0x82dcc3b0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_R3_Head";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R3_HeadHit) // FUNCTION: SHH 0x10ab98c0 // FUNCTION: SHH360 0x82dcc3d8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10ab9ae0 // FUNCTION: SHH360 0x82dcb1a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadDamage"), TIDStringLiteral("ambilicalUpperBase")); c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10ab9b00 // FUNCTION: SHH360 0x82dcb1a8



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10ab9c10 // FUNCTION: SHH360 0x82dcb260


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10ab9c30 // FUNCTION: SHH360 0x82dcb270


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TFrameRangeCondition condition(0, 55, -1), ) // FUNCTION: SHH 0x10ab9c60 // FUNCTION: SHH360 0x82dcb280
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TFrameRangeCondition condition(56, 56, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10ab9c80 // FUNCTION: SHH360 0x82dcb288

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TFrameRangeCondition condition(57, 59, -1), ) // FUNCTION: SHH 0x10ab9d70 // FUNCTION: SHH360 0x82dcb318
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TFrameRangeCondition condition(60, 60, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10ab9d90 // FUNCTION: SHH360 0x82dcb320

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R3_HeadHit, char_script_Amnion, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10ab9e80 // FUNCTION: SHH360 0x82dcb3b0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R3_HeadHit, char_script_Amnion) // FUNCTION: SHH 0x10ab9ea0 // FUNCTION: SHH360 0x82dcb3b8

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R3_HeadHit) // FUNCTION: SHH360 0x82dcdee8

short sq_idx_Amnion_HF_R1_RArmStuckHeadHit;
SCRIPT_SEQUENCE(seq_Amnion_HF_R1_RArmStuckHeadHit, char_script_Amnion, "Amnion_HF_R1_RArmStuckHeadHit", sq_idx_Amnion_HF_R1_RArmStuckHeadHit) // FUNCTION: SHH 0x10ab9ed0 // FUNCTION: SHH360 0x82dcdf38

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_R1_RArmStuckHeadHit) // FUNCTION: SHH 0x10ab9f20 // FUNCTION: SHH360 0x82dcc5d8
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmStuck_R1_Head";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_R1_RArmStuckHeadHit) // FUNCTION: SHH 0x10ab9f60 // FUNCTION: SHH360 0x82dcc610
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_RArmStuckHeadHit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aba000 // FUNCTION: SHH360 0x82dcb3c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_RArmStuckHeadHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_HF_RArmImpale_StuckIdle, 0, 10, false);) // FUNCTION: SHH 0x10aba020 // FUNCTION: SHH360 0x82dcb3c8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_R1_RArmStuckHeadHit, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aba050 // FUNCTION: SHH360 0x82dcb3e8
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_R1_RArmStuckHeadHit, char_script_Amnion) // FUNCTION: SHH 0x10aba070 // FUNCTION: SHH360 0x82dcb3f0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_R1_RArmStuckHeadHit) // FUNCTION: SHH360 0x82dcdfa0

short sq_idx_Amnion_HF_RArmStuck_Breakout;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion, "Amnion_HF_RArmStuck_Breakout", sq_idx_Amnion_HF_RArmStuck_Breakout) // FUNCTION: SHH 0x10aba0a0 // FUNCTION: SHH360 0x82dcdff0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmStuck_Breakout) // FUNCTION: SHH 0x10aba0f0 // FUNCTION: SHH360 0x82dcc6d0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmStuckToIdleA";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmStuck_Breakout) // FUNCTION: SHH 0x10aba120 // FUNCTION: SHH360 0x82dcc6f8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aba200 // FUNCTION: SHH360 0x82dcb3f8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10aba220 // FUNCTION: SHH360 0x82dcb400


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10aba260 // FUNCTION: SHH360 0x82dcb428


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aba280 // FUNCTION: SHH360 0x82dcb438


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aba2b0 // FUNCTION: SHH360 0x82dcb448
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmStuck_Breakout, char_script_Amnion) // FUNCTION: SHH 0x10aba2d0 // FUNCTION: SHH360 0x82dcb450

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmStuck_Breakout) // FUNCTION: SHH360 0x82dce058




short sq_idx_Amnion_BF_R2_FrontL;
SCRIPT_SEQUENCE(seq_Amnion_BF_R2_FrontL, char_script_Amnion, "Amnion_BF_R2_FrontL", sq_idx_Amnion_BF_R2_FrontL) // FUNCTION: SHH 0x10aba300 // FUNCTION: SHH360 0x82dce0a8

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R2_FrontL) // FUNCTION: SHH 0x10aba350 // FUNCTION: SHH360 0x82dcc7e8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R2_FrontLeft";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R2_FrontL) // FUNCTION: SHH 0x10aba390 // FUNCTION: SHH360 0x82dcc820
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_FrontL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aba430 // FUNCTION: SHH360 0x82dcb458
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_FrontL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iBFArmorBrokenCtr = c.iBFArmorBrokenCtr + 1; if (c.iBFArmorBrokenCtr >= 2) { c.bDoBFImpale = true; c.iBFArmorBrokenCtr = 0; c.Blend(sq_idx_Amnion_BF_R3_StomachHit, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10aba450 // FUNCTION: SHH360 0x82dcb460












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_FrontL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aba4d0 // FUNCTION: SHH360 0x82dcb4b0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R2_FrontL, char_script_Amnion) // FUNCTION: SHH 0x10aba4f0 // FUNCTION: SHH360 0x82dcb4b8

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R2_FrontL) // FUNCTION: SHH360 0x82dce110

short sq_idx_Amnion_BF_R2_FrontR;
SCRIPT_SEQUENCE(seq_Amnion_BF_R2_FrontR, char_script_Amnion, "Amnion_BF_R2_FrontR", sq_idx_Amnion_BF_R2_FrontR) // FUNCTION: SHH 0x10aba520 // FUNCTION: SHH360 0x82dce160

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R2_FrontR) // FUNCTION: SHH 0x10aba570 // FUNCTION: SHH360 0x82dcc8e0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R2_FrontRight";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R2_FrontR) // FUNCTION: SHH 0x10aba5b0 // FUNCTION: SHH360 0x82dcc918
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_FrontR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aba650 // FUNCTION: SHH360 0x82dcb4c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_FrontR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iBFArmorBrokenCtr = c.iBFArmorBrokenCtr + 1; if (c.iBFArmorBrokenCtr >= 2) { c.bDoBFImpale = true; c.iBFArmorBrokenCtr = 0; c.Blend(sq_idx_Amnion_BF_R3_StomachHit, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10aba670 // FUNCTION: SHH360 0x82dcb4c8












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_FrontR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aba6f0 // FUNCTION: SHH360 0x82dcb518
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R2_FrontR, char_script_Amnion) // FUNCTION: SHH 0x10aba710 // FUNCTION: SHH360 0x82dcb520

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R2_FrontR) // FUNCTION: SHH360 0x82dce1c8

short sq_idx_Amnion_BF_R2_BackL;
SCRIPT_SEQUENCE(seq_Amnion_BF_R2_BackL, char_script_Amnion, "Amnion_BF_R2_BackL", sq_idx_Amnion_BF_R2_BackL) // FUNCTION: SHH 0x10aba740 // FUNCTION: SHH360 0x82dce218

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R2_BackL) // FUNCTION: SHH 0x10aba790 // FUNCTION: SHH360 0x82dcc9d8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R2_BackLeft";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R2_BackL) // FUNCTION: SHH 0x10aba7d0 // FUNCTION: SHH360 0x82dcca10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_BackL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aba870 // FUNCTION: SHH360 0x82dcb528
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_BackL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iBFArmorBrokenCtr = c.iBFArmorBrokenCtr + 1; if (c.iBFArmorBrokenCtr >= 2) { c.bDoBFImpale = true; c.iBFArmorBrokenCtr = 0; c.Blend(sq_idx_Amnion_BF_R3_StomachHit, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10aba890 // FUNCTION: SHH360 0x82dcb530












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_BackL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aba910 // FUNCTION: SHH360 0x82dcb580
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R2_BackL, char_script_Amnion) // FUNCTION: SHH 0x10aba930 // FUNCTION: SHH360 0x82dcb588

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R2_BackL) // FUNCTION: SHH360 0x82dce280

short sq_idx_Amnion_BF_R2_BackR;
SCRIPT_SEQUENCE(seq_Amnion_BF_R2_BackR, char_script_Amnion, "Amnion_BF_R2_BackR", sq_idx_Amnion_BF_R2_BackR) // FUNCTION: SHH 0x10aba960 // FUNCTION: SHH360 0x82dce2d0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R2_BackR) // FUNCTION: SHH 0x10aba9b0 // FUNCTION: SHH360 0x82dccad0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R2_BackRight";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R2_BackR) // FUNCTION: SHH 0x10aba9f0 // FUNCTION: SHH360 0x82dccb08
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_BackR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abaa90 // FUNCTION: SHH360 0x82dcb590
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_BackR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iBFArmorBrokenCtr = c.iBFArmorBrokenCtr + 1; if (c.iBFArmorBrokenCtr >= 2) { c.bDoBFImpale = true; c.iBFArmorBrokenCtr = 0; c.Blend(sq_idx_Amnion_BF_R3_StomachHit, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10abaab0 // FUNCTION: SHH360 0x82dcb598












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R2_BackR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abab30 // FUNCTION: SHH360 0x82dcb5e8
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R2_BackR, char_script_Amnion) // FUNCTION: SHH 0x10abab50 // FUNCTION: SHH360 0x82dcb5f0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R2_BackR) // FUNCTION: SHH360 0x82dce338

short sq_idx_Amnion_BF_R1_StomachHit;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_StomachHit, char_script_Amnion, "Amnion_BF_R1_StomachHit", sq_idx_Amnion_BF_R1_StomachHit) // FUNCTION: SHH 0x10abab80 // FUNCTION: SHH360 0x82dce388

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_StomachHit) // FUNCTION: SHH 0x10ababd0 // FUNCTION: SHH360 0x82dccbc8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_Stomach";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_StomachHit) // FUNCTION: SHH 0x10abac10 // FUNCTION: SHH360 0x82dccc00
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abacd0 // FUNCTION: SHH360 0x82dcb5f8
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.iProjHitCtr == 0) { c.rProjHitTimer = TGO::GetTotalElapsedGameTime() + 4.0f; } c.iProjHitCtr++;) // FUNCTION: SHH360 0x82dcb600
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.iProjHitCtr == 0) { c.rProjHitTimer = TGO::GetTotalElapsedGameTime() + 4.0; } c.iProjHitCtr++;) // FUNCTION: SHH 0x10abacf0
#endif


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abad40 // FUNCTION: SHH360 0x82dcb658


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHit, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abad70 // FUNCTION: SHH360 0x82dcb668
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_StomachHit, char_script_Amnion) // FUNCTION: SHH 0x10abad90 // FUNCTION: SHH360 0x82dcb670

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_StomachHit) // FUNCTION: SHH360 0x82dce3f0

short sq_idx_Amnion_BF_R1_StomachHitL;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_StomachHitL, char_script_Amnion, "Amnion_BF_R1_StomachHitL", sq_idx_Amnion_BF_R1_StomachHitL) // FUNCTION: SHH 0x10abadc0 // FUNCTION: SHH360 0x82dce440

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_StomachHitL) // FUNCTION: SHH 0x10abae10 // FUNCTION: SHH360 0x82dcccd8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_StomachL";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_StomachHitL) // FUNCTION: SHH 0x10abae50 // FUNCTION: SHH360 0x82dccd10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitL, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abaef0 // FUNCTION: SHH360 0x82dcb678
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitL, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abaf10 // FUNCTION: SHH360 0x82dcb680


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitL, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abaf40 // FUNCTION: SHH360 0x82dcb690
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_StomachHitL, char_script_Amnion) // FUNCTION: SHH 0x10abaf60 // FUNCTION: SHH360 0x82dcb698

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_StomachHitL) // FUNCTION: SHH360 0x82dce4a8

short sq_idx_Amnion_BF_R1_StomachHitR;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_StomachHitR, char_script_Amnion, "Amnion_BF_R1_StomachHitR", sq_idx_Amnion_BF_R1_StomachHitR) // FUNCTION: SHH 0x10abaf90 // FUNCTION: SHH360 0x82dce4f8

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_StomachHitR) // FUNCTION: SHH 0x10abafe0 // FUNCTION: SHH360 0x82dccdd0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_StomachR";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_StomachHitR) // FUNCTION: SHH 0x10abb020 // FUNCTION: SHH360 0x82dcce08
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitR, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abb0c0 // FUNCTION: SHH360 0x82dcb6a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitR, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abb0e0 // FUNCTION: SHH360 0x82dcb6a8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitR, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abb110 // FUNCTION: SHH360 0x82dcb6b8
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_StomachHitR, char_script_Amnion) // FUNCTION: SHH 0x10abb130 // FUNCTION: SHH360 0x82dcb6c0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_StomachHitR) // FUNCTION: SHH360 0x82dce560

short sq_idx_Amnion_BF_R1_StomachHitD;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_StomachHitD, char_script_Amnion, "Amnion_BF_R1_StomachHitD", sq_idx_Amnion_BF_R1_StomachHitD) // FUNCTION: SHH 0x10abb160 // FUNCTION: SHH360 0x82dce5b0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_StomachHitD) // FUNCTION: SHH 0x10abb1b0 // FUNCTION: SHH360 0x82dccec8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_StomachDown";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_StomachHitD) // FUNCTION: SHH 0x10abb1f0 // FUNCTION: SHH360 0x82dccf00
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitD, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abb290 // FUNCTION: SHH360 0x82dcb6c8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitD, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abb2b0 // FUNCTION: SHH360 0x82dcb6d0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StomachHitD, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abb2e0 // FUNCTION: SHH360 0x82dcb6e0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_StomachHitD, char_script_Amnion) // FUNCTION: SHH 0x10abb300 // FUNCTION: SHH360 0x82dcb6e8

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_StomachHitD) // FUNCTION: SHH360 0x82dce618

short sq_idx_Amnion_BF_R3_StomachHit;
SCRIPT_SEQUENCE(seq_Amnion_BF_R3_StomachHit, char_script_Amnion, "Amnion_BF_R3_StomachHit", sq_idx_Amnion_BF_R3_StomachHit) // FUNCTION: SHH 0x10abb330 // FUNCTION: SHH360 0x82dce668

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R3_StomachHit) // FUNCTION: SHH 0x10abb380 // FUNCTION: SHH360 0x82dccfc0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R3_Stomach";
	m_speed = 0.7f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R3_StomachHit) // FUNCTION: SHH 0x10abb3d0 // FUNCTION: SHH360 0x82dcd000
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R3_StomachHit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abb490 // FUNCTION: SHH360 0x82dcb6f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R3_StomachHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10abb4b0 // FUNCTION: SHH360 0x82dcb6f8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R3_StomachHit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.ClearImmunity(0); if (c.Target_DistanceWithin(240.0f, -1)) { c.Blend(sq_idx_Amnion_BF_TwoArmSmash, 0, 10, false); } else { c.bDoBFSmashOnly = true; c.rDoBFSmashOnlyTimer = TGO::GetTotalElapsedGameTime(); c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10abb4f0 // FUNCTION: SHH360 0x82dcb720














	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R3_StomachHit, char_script_Amnion, TFrameRangeCondition condition(0, 80, -1), ) // FUNCTION: SHH 0x10abb570 // FUNCTION: SHH360 0x82dcb7c8
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R3_StomachHit, char_script_Amnion) // FUNCTION: SHH 0x10abb590 // FUNCTION: SHH360 0x82dcb7d0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R3_StomachHit) // FUNCTION: SHH360 0x82dce6d0

short sq_idx_Amnion_BF_R1_TwoArmsStuckStomach;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_TwoArmsStuckStomach, char_script_Amnion, "Amnion_BF_R1_TwoArmsStuckStomach", sq_idx_Amnion_BF_R1_TwoArmsStuckStomach) // FUNCTION: SHH 0x10abb5c0 // FUNCTION: SHH360 0x82dce720

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_TwoArmsStuckStomach) // FUNCTION: SHH 0x10abb610 // FUNCTION: SHH360 0x82dcd0e0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmsStuck_R1_Stomach";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_TwoArmsStuckStomach) // FUNCTION: SHH 0x10abb660 // FUNCTION: SHH360 0x82dcd128
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_TwoArmsStuckStomach, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abb700 // FUNCTION: SHH360 0x82dcb7d8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_TwoArmsStuckStomach, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_TwoArmsStuck, 0, 10, false);) // FUNCTION: SHH 0x10abb720 // FUNCTION: SHH360 0x82dcb7e0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_TwoArmsStuckStomach, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abb750 // FUNCTION: SHH360 0x82dcb800
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_TwoArmsStuckStomach, char_script_Amnion) // FUNCTION: SHH 0x10abb770 // FUNCTION: SHH360 0x82dcb808

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_TwoArmsStuckStomach) // FUNCTION: SHH360 0x82dce788

short sq_idx_Amnion_BF_R1_TwoArmsStuckStomachD;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_TwoArmsStuckStomachD, char_script_Amnion, "Amnion_BF_R1_TwoArmsStuckStomachD", sq_idx_Amnion_BF_R1_TwoArmsStuckStomachD) // FUNCTION: SHH 0x10abb7a0 // FUNCTION: SHH360 0x82dce7d8

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_TwoArmsStuckStomachD) // FUNCTION: SHH 0x10abb7f0 // FUNCTION: SHH360 0x82dcd1e8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmsStuck_R1_StomachD";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_TwoArmsStuckStomachD) // FUNCTION: SHH 0x10abb840 // FUNCTION: SHH360 0x82dcd230
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_TwoArmsStuckStomachD, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abb8e0 // FUNCTION: SHH360 0x82dcb810
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_TwoArmsStuckStomachD, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_TwoArmsStuck, 0, 10, false);) // FUNCTION: SHH 0x10abb900 // FUNCTION: SHH360 0x82dcb818


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_TwoArmsStuckStomachD, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abb930 // FUNCTION: SHH360 0x82dcb838
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_TwoArmsStuckStomachD, char_script_Amnion) // FUNCTION: SHH 0x10abb950 // FUNCTION: SHH360 0x82dcb840

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_TwoArmsStuckStomachD) // FUNCTION: SHH360 0x82dce840

short sq_idx_Amnion_BF_TwoArmsStuck_Breakout;
SCRIPT_SEQUENCE(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion, "Amnion_BF_TwoArmsStuck_Breakout", sq_idx_Amnion_BF_TwoArmsStuck_Breakout) // FUNCTION: SHH 0x10abb980 // FUNCTION: SHH360 0x82dce890

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TwoArmsStuck_Breakout) // FUNCTION: SHH 0x10abb9d0 // FUNCTION: SHH360 0x82dcd2f0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmsStuckToIdleAngry";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TwoArmsStuck_Breakout) // FUNCTION: SHH 0x10abba10 // FUNCTION: SHH360 0x82dcd328
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abbaf0 // FUNCTION: SHH360 0x82dcb848
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10abbb10 // FUNCTION: SHH360 0x82dcb850


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rBFImpaleHappenedTimer = TGO::GetTotalElapsedGameTime() + 15.0f; c.RemoveBoundFromWorld(c.m_HFBackLDLeg); c.RemoveBoundFromWorld(c.m_HFBackRDLeg); c.ClearImmunity(0);) // FUNCTION: SHH360 0x82dcb878
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rBFImpaleHappenedTimer = TGO::GetTotalElapsedGameTime() + 15.0; c.RemoveBoundFromWorld(c.m_HFBackLDLeg); c.RemoveBoundFromWorld(c.m_HFBackRDLeg); c.ClearImmunity(0);) // FUNCTION: SHH 0x10abbb50
#endif


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10abbbb0 // FUNCTION: SHH360 0x82dcb8d8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abbbe0 // FUNCTION: SHH360 0x82dcb8e8
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TwoArmsStuck_Breakout, char_script_Amnion) // FUNCTION: SHH 0x10abbc00 // FUNCTION: SHH360 0x82dcb8f0

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TwoArmsStuck_Breakout) // FUNCTION: SHH360 0x82dce8f8

short sq_idx_Amnion_BF_IdleToStun;
SCRIPT_SEQUENCE(seq_Amnion_BF_IdleToStun, char_script_Amnion, "Amnion_BF_IdleToStun", sq_idx_Amnion_BF_IdleToStun) // FUNCTION: SHH 0x10abbc30 // FUNCTION: SHH360 0x82dce948

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_IdleToStun) // FUNCTION: SHH 0x10abbc80 // FUNCTION: SHH360 0x82dcd418
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmsStuckToStun";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_IdleToStun) // FUNCTION: SHH 0x10abbcc0 // FUNCTION: SHH360 0x82dcd450
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToStun, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abbda0 // FUNCTION: SHH360 0x82dcb8f8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToStun, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bAmnNearDeath = true; c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); TScriptCharacter* pPlayer = c.GetScriptCharacter(c.Get_PlayerID()); if (pPlayer != 0) { pPlayer->Target_FindProspects(); pPlayer->Target_FindCharacterProspects(); pPlayer->stalkTarget = c.GetMyID(); }) // FUNCTION: SHH 0x10abbdc0 // FUNCTION: SHH360 0x82dcb900












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToStun, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.ClearImmunity(0);) // FUNCTION: SHH 0x10abbe40 // FUNCTION: SHH360 0x82dcb998



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToStun, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10abbe70 // FUNCTION: SHH360 0x82dcb9d8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_IdleToStun, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abbea0 // FUNCTION: SHH360 0x82dcb9f8
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_IdleToStun, char_script_Amnion) // FUNCTION: SHH 0x10abbec0 // FUNCTION: SHH360 0x82dcba00

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_IdleToStun) // FUNCTION: SHH360 0x82dce9b0

short sq_idx_Amnion_BF_R1_StunnedStomach;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_StunnedStomach, char_script_Amnion, "Amnion_BF_R1_StunnedStomach", sq_idx_Amnion_BF_R1_StunnedStomach) // FUNCTION: SHH 0x10abbef0 // FUNCTION: SHH360 0x82dcea00

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_StunnedStomach) // FUNCTION: SHH 0x10abbf40 // FUNCTION: SHH360 0x82dcd540
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_Stun";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_StunnedStomach) // FUNCTION: SHH 0x10abbf90 // FUNCTION: SHH360 0x82dcd588
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StunnedStomach, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abc030 // FUNCTION: SHH360 0x82dcba08
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StunnedStomach, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10abc050 // FUNCTION: SHH360 0x82dcba10


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StunnedStomach, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abc080 // FUNCTION: SHH360 0x82dcba30
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_StunnedStomach, char_script_Amnion) // FUNCTION: SHH 0x10abc0a0 // FUNCTION: SHH360 0x82dcba38

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_StunnedStomach) // FUNCTION: SHH360 0x82dcea68

short sq_idx_Amnion_BF_R1_StunnedStomachD;
SCRIPT_SEQUENCE(seq_Amnion_BF_R1_StunnedStomachD, char_script_Amnion, "Amnion_BF_R1_StunnedStomachD", sq_idx_Amnion_BF_R1_StunnedStomachD) // FUNCTION: SHH 0x10abc0d0 // FUNCTION: SHH360 0x82dceab8

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_R1_StunnedStomachD) // FUNCTION: SHH 0x10abc120 // FUNCTION: SHH360 0x82dcd648
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_StunDown";


SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_R1_StunnedStomachD) // FUNCTION: SHH 0x10abc170 // FUNCTION: SHH360 0x82dcd690
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StunnedStomachD, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abc210 // FUNCTION: SHH360 0x82dcba40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StunnedStomachD, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10abc230 // FUNCTION: SHH360 0x82dcba48


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_R1_StunnedStomachD, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abc260 // FUNCTION: SHH360 0x82dcba68
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_R1_StunnedStomachD, char_script_Amnion) // FUNCTION: SHH 0x10abc280 // FUNCTION: SHH360 0x82dcba70

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_R1_StunnedStomachD) // FUNCTION: SHH360 0x82dceb20

short sq_idx_Amnion_DeathSeq;
SCRIPT_SEQUENCE(seq_Amnion_DeathSeq, char_script_Amnion, "Amnion_DeathSeq", sq_idx_Amnion_DeathSeq) // FUNCTION: SHH 0x10abc2b0 // FUNCTION: SHH360 0x82dceb70

SCRIPT_SEQUENCE_INIT(seq_Amnion_DeathSeq) // FUNCTION: SHH 0x10abc300 // FUNCTION: SHH360 0x82dcd750
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_R1_Stun";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_DeathSeq) // FUNCTION: SHH 0x10abc350 // FUNCTION: SHH360 0x82dcd798
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_DeathSeq, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10abc410 // FUNCTION: SHH360 0x82dcba78
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_DeathSeq, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), char_script_Human* pPlayer = static_cast<char_script_Human*>(c.GetScriptCharacter(c.Get_PlayerID())); if (pPlayer != 0) { pPlayer->Item_UnequipSelected(false); } c.SendTriggerEvent(0, false);) // FUNCTION: SHH360 0x82dcba80
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_DeathSeq, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), char_script_Human* pPlayer = static_cast<char_script_Human*>(c.GetScriptCharacter(c.Get_PlayerID())); if (pPlayer != 0) { pPlayer->Item_UnequipSelected(false); pPlayer->Hud_TurnOffAmmoCountInstantly(); } c.SendTriggerEvent(0, false);) // FUNCTION: SHH 0x10abc430
#endif






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_DeathSeq, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_BF_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10abc480 // FUNCTION: SHH360 0x82dcbae0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_DeathSeq, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10abc4b0 // FUNCTION: SHH360 0x82dcbb00
SCRIPT_SEQUENCE_TICK(seq_Amnion_DeathSeq, char_script_Amnion) // FUNCTION: SHH 0x10abc4d0 // FUNCTION: SHH360 0x82dcbb08

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_DeathSeq) // FUNCTION: SHH360 0x82dcebd8

// FUNCTION: SHH360 0x831cca38 static ??__Eseq_Amnion_HF_R2_FrontL_inst@seq_Amnion_HF_R2_FrontL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ccab0 static ??__Eseq_Amnion_HF_R2_FrontR_inst@seq_Amnion_HF_R2_FrontR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ccb28 static ??__Eseq_Amnion_HF_R2_BackL_inst@seq_Amnion_HF_R2_BackL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ccba0 static ??__Eseq_Amnion_HF_R2_BackR_inst@seq_Amnion_HF_R2_BackR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ccc18 static ??__Eseq_Amnion_HF_R1_HeadHit_inst@seq_Amnion_HF_R1_HeadHit_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ccc90 static ??__Eseq_Amnion_HF_R1_ProjectileHit_inst@seq_Amnion_HF_R1_ProjectileHit_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ccd08 static ??__Eseq_Amnion_HF_R1_HeadHitL_inst@seq_Amnion_HF_R1_HeadHitL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ccd80 static ??__Eseq_Amnion_HF_R1_HeadHitR_inst@seq_Amnion_HF_R1_HeadHitR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ccdf8 static ??__Eseq_Amnion_HF_R1_HeadHitD_inst@seq_Amnion_HF_R1_HeadHitD_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cce70 static ??__Eseq_Amnion_HF_R3_HeadHit_inst@seq_Amnion_HF_R3_HeadHit_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ccee8 static ??__Eseq_Amnion_HF_R1_RArmStuckHeadHit_inst@seq_Amnion_HF_R1_RArmStuckHeadHit_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ccf60 static ??__Eseq_Amnion_HF_RArmStuck_Breakout_inst@seq_Amnion_HF_RArmStuck_Breakout_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ccfd8 static ??__Eseq_Amnion_BF_R2_FrontL_inst@seq_Amnion_BF_R2_FrontL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd050 static ??__Eseq_Amnion_BF_R2_FrontR_inst@seq_Amnion_BF_R2_FrontR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd0c8 static ??__Eseq_Amnion_BF_R2_BackL_inst@seq_Amnion_BF_R2_BackL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd140 static ??__Eseq_Amnion_BF_R2_BackR_inst@seq_Amnion_BF_R2_BackR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd1b8 static ??__Eseq_Amnion_BF_R1_StomachHit_inst@seq_Amnion_BF_R1_StomachHit_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd230 static ??__Eseq_Amnion_BF_R1_StomachHitL_inst@seq_Amnion_BF_R1_StomachHitL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd2a8 static ??__Eseq_Amnion_BF_R1_StomachHitR_inst@seq_Amnion_BF_R1_StomachHitR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd320 static ??__Eseq_Amnion_BF_R1_StomachHitD_inst@seq_Amnion_BF_R1_StomachHitD_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd398 static ??__Eseq_Amnion_BF_R3_StomachHit_inst@seq_Amnion_BF_R3_StomachHit_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd410 static ??__Eseq_Amnion_BF_R1_TwoArmsStuckStomach_inst@seq_Amnion_BF_R1_TwoArmsStuckStomach_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd488 static ??__Eseq_Amnion_BF_R1_TwoArmsStuckStomachD_inst@seq_Amnion_BF_R1_TwoArmsStuckStomachD_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd500 static ??__Eseq_Amnion_BF_TwoArmsStuck_Breakout_inst@seq_Amnion_BF_TwoArmsStuck_Breakout_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd578 static ??__Eseq_Amnion_BF_IdleToStun_inst@seq_Amnion_BF_IdleToStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd5f0 static ??__Eseq_Amnion_BF_R1_StunnedStomach_inst@seq_Amnion_BF_R1_StunnedStomach_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd668 static ??__Eseq_Amnion_BF_R1_StunnedStomachD_inst@seq_Amnion_BF_R1_StunnedStomachD_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cd6e0 static ??__Eseq_Amnion_DeathSeq_inst@seq_Amnion_DeathSeq_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302840 static ??__Fseq_Amnion_HF_R2_FrontL_inst@seq_Amnion_HF_R2_FrontL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302898 static ??__Fseq_Amnion_HF_R2_FrontR_inst@seq_Amnion_HF_R2_FrontR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833028f0 static ??__Fseq_Amnion_HF_R2_BackL_inst@seq_Amnion_HF_R2_BackL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302948 static ??__Fseq_Amnion_HF_R2_BackR_inst@seq_Amnion_HF_R2_BackR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833029a0 static ??__Fseq_Amnion_HF_R1_HeadHit_inst@seq_Amnion_HF_R1_HeadHit_namespace@@YAXXZ
// FUNCTION: SHH360 0x833029f8 static ??__Fseq_Amnion_HF_R1_ProjectileHit_inst@seq_Amnion_HF_R1_ProjectileHit_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302a50 static ??__Fseq_Amnion_HF_R1_HeadHitL_inst@seq_Amnion_HF_R1_HeadHitL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302aa8 static ??__Fseq_Amnion_HF_R1_HeadHitR_inst@seq_Amnion_HF_R1_HeadHitR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302b00 static ??__Fseq_Amnion_HF_R1_HeadHitD_inst@seq_Amnion_HF_R1_HeadHitD_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302b58 static ??__Fseq_Amnion_HF_R3_HeadHit_inst@seq_Amnion_HF_R3_HeadHit_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302bb0 static ??__Fseq_Amnion_HF_R1_RArmStuckHeadHit_inst@seq_Amnion_HF_R1_RArmStuckHeadHit_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302c08 static ??__Fseq_Amnion_HF_RArmStuck_Breakout_inst@seq_Amnion_HF_RArmStuck_Breakout_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302c60 static ??__Fseq_Amnion_BF_R2_FrontL_inst@seq_Amnion_BF_R2_FrontL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302cb8 static ??__Fseq_Amnion_BF_R2_FrontR_inst@seq_Amnion_BF_R2_FrontR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302d10 static ??__Fseq_Amnion_BF_R2_BackL_inst@seq_Amnion_BF_R2_BackL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302d68 static ??__Fseq_Amnion_BF_R2_BackR_inst@seq_Amnion_BF_R2_BackR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302dc0 static ??__Fseq_Amnion_BF_R1_StomachHit_inst@seq_Amnion_BF_R1_StomachHit_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302e18 static ??__Fseq_Amnion_BF_R1_StomachHitL_inst@seq_Amnion_BF_R1_StomachHitL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302e70 static ??__Fseq_Amnion_BF_R1_StomachHitR_inst@seq_Amnion_BF_R1_StomachHitR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302ec8 static ??__Fseq_Amnion_BF_R1_StomachHitD_inst@seq_Amnion_BF_R1_StomachHitD_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302f20 static ??__Fseq_Amnion_BF_R3_StomachHit_inst@seq_Amnion_BF_R3_StomachHit_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302f78 static ??__Fseq_Amnion_BF_R1_TwoArmsStuckStomach_inst@seq_Amnion_BF_R1_TwoArmsStuckStomach_namespace@@YAXXZ
// FUNCTION: SHH360 0x83302fd0 static ??__Fseq_Amnion_BF_R1_TwoArmsStuckStomachD_inst@seq_Amnion_BF_R1_TwoArmsStuckStomachD_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303028 static ??__Fseq_Amnion_BF_TwoArmsStuck_Breakout_inst@seq_Amnion_BF_TwoArmsStuck_Breakout_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303080 static ??__Fseq_Amnion_BF_IdleToStun_inst@seq_Amnion_BF_IdleToStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x833030d8 static ??__Fseq_Amnion_BF_R1_StunnedStomach_inst@seq_Amnion_BF_R1_StunnedStomach_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303130 static ??__Fseq_Amnion_BF_R1_StunnedStomachD_inst@seq_Amnion_BF_R1_StunnedStomachD_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303188 static ??__Fseq_Amnion_DeathSeq_inst@seq_Amnion_DeathSeq_namespace@@YAXXZ
