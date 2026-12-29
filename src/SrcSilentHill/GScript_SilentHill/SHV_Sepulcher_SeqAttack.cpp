// SHV_Sepulcher_SeqAttack.cpp
#include "SHV_SepulcherCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"

static TIDString s_HitWithSlam = TIDStringLiteral("HitWithSlam");




short sq_idx_Sepul_Susp_LeftPunch;
SCRIPT_SEQUENCE(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, "Sepul_Susp_LeftPunch", sq_idx_Sepul_Susp_LeftPunch) // FUNCTION: SHH 0x10a6a1f0 // FUNCTION: SHH360 0x82d9ebf0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_LeftPunch) // FUNCTION: SHH 0x10a6a240 // FUNCTION: SHH360 0x82d9aa78
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "Susp_leftpunch";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_LeftPunch) // FUNCTION: SHH 0x10a6a2a0 // FUNCTION: SHH360 0x82d9aac8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6a690 // FUNCTION: SHH360 0x82d97c80
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bHitWithPunch = false; c.ScriptOnHit(TIDString("HitWithPunch"), c.stalkTarget);) // FUNCTION: SHH 0x10a6a6b0 // FUNCTION: SHH360 0x82d97c88



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tAttackTimer = 0; if (c.bHitWithPunch) { c.Blend(sq_idx_Sepul_Susp_Taunt2, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10a6a740 // FUNCTION: SHH360 0x82d97cf0






	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(0, 32, -1), ) // FUNCTION: SHH 0x10a6a7a0 // FUNCTION: SHH360 0x82d97d70
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(33, 33, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_01")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("hook_D_1"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a6a7c0 // FUNCTION: SHH360 0x82d97d78

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(34, 38, -1), ) // FUNCTION: SHH 0x10a6a8a0 // FUNCTION: SHH360 0x82d97e18
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(39, 39, 0), c.Sepulcher_AlertMeatSacks(45.0f, 0, 600.0f);) // FUNCTION: SHH 0x10a6a8c0 // FUNCTION: SHH360 0x82d97e20

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(40, 42, -1), ) // FUNCTION: SHH 0x10a6a900 // FUNCTION: SHH360 0x82d97e40
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(43, 43, 0), c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 2.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a6a920 // FUNCTION: SHH360 0x82d97e48


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(44, 51, -1), ) // FUNCTION: SHH 0x10a6aa20 // FUNCTION: SHH360 0x82d97f30
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(52, 52, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_01")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("hook_D_1"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a6aa40 // FUNCTION: SHH360 0x82d97f38

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(53, 57, -1), ) // FUNCTION: SHH 0x10a6ab20 // FUNCTION: SHH360 0x82d97fd8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(58, 58, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a6ab40 // FUNCTION: SHH360 0x82d97fe0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(59, -1, -1), ) // FUNCTION: SHH 0x10a6abb0 // FUNCTION: SHH360 0x82d98048
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_LeftPunch, char_script_Sepulcher) // FUNCTION: SHH 0x10a6abd0 // FUNCTION: SHH360 0x82d98050
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 37, 38, 23);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_LeftPunch) // FUNCTION: SHH360 0x82d9dd40



short sq_idx_Sepul_Susp_RightPunch;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, "Sepul_Susp_RightPunch", sq_idx_Sepul_Susp_RightPunch) // FUNCTION: SHH 0x10a6ac10 // FUNCTION: SHH360 0x82d9dd90
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RightPunch) // FUNCTION: SHH 0x10a6ac60 // FUNCTION: SHH360 0x82d9ae70
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "Susp_rightpunch";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RightPunch) // FUNCTION: SHH 0x10a6acc0 // FUNCTION: SHH360 0x82d9aec0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6b0b0 // FUNCTION: SHH360 0x82d98098
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bHitWithPunch = false; c.ScriptOnHit(TIDString("HitWithPunch"), c.stalkTarget);) // FUNCTION: SHH 0x10a6b0d0 // FUNCTION: SHH360 0x82d980a0



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tAttackTimer = 0; if (c.bHitWithPunch) { c.Blend(sq_idx_Sepul_Susp_Taunt2, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10a6b160 // FUNCTION: SHH360 0x82d98108






	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(0, 32, -1), ) // FUNCTION: SHH 0x10a6b1c0 // FUNCTION: SHH360 0x82d98188
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(33, 33, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_01")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("hook_D_1"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a6b1e0 // FUNCTION: SHH360 0x82d98190

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(34, 38, -1), ) // FUNCTION: SHH 0x10a6b2c0 // FUNCTION: SHH360 0x82d98230
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(39, 39, 0), c.Sepulcher_AlertMeatSacks(45.0f, 0, 600.0f);) // FUNCTION: SHH 0x10a6b2e0 // FUNCTION: SHH360 0x82d98238

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(40, 42, -1), ) // FUNCTION: SHH 0x10a6b320 // FUNCTION: SHH360 0x82d98258
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(43, 43, 0), c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 2.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a6b340 // FUNCTION: SHH360 0x82d98260


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(44, 51, -1), ) // FUNCTION: SHH 0x10a6b440 // FUNCTION: SHH360 0x82d98348
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(52, 52, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_01")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("hook_D_1"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a6b460 // FUNCTION: SHH360 0x82d98350

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(53, 57, -1), ) // FUNCTION: SHH 0x10a6b540 // FUNCTION: SHH360 0x82d983f0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(58, 58, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6b560 // FUNCTION: SHH360 0x82d983f8

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(59, -1, -1), ) // FUNCTION: SHH 0x10a6b5d0 // FUNCTION: SHH360 0x82d98460
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RightPunch, char_script_Sepulcher) // FUNCTION: SHH 0x10a6b5f0 // FUNCTION: SHH360 0x82d98468
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 37, 38, 23);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RightPunch) // FUNCTION: SHH360 0x82d9ddf8



short sq_idx_Sepul_Susp_RightBackhand;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, "Sepul_Susp_RightBackhand", sq_idx_Sepul_Susp_RightBackhand) // FUNCTION: SHH 0x10a6b630 // FUNCTION: SHH360 0x82d9de48
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RightBackhand) // FUNCTION: SHH 0x10a6b680 // FUNCTION: SHH360 0x82d9b268
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "Susp_rightbackhand";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RightBackhand) // FUNCTION: SHH 0x10a6b6d0 // FUNCTION: SHH360 0x82d9b2b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6b8b0 // FUNCTION: SHH360 0x82d984b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6b8d0 // FUNCTION: SHH360 0x82d984b8


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10a6b900 // FUNCTION: SHH360 0x82d984c8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(36, 36, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 2.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a6b920 // FUNCTION: SHH360 0x82d984d0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(37, 54, -1), ) // FUNCTION: SHH 0x10a6ba10 // FUNCTION: SHH360 0x82d985a8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(55, 55, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6ba30 // FUNCTION: SHH360 0x82d985b0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x10a6baa0 // FUNCTION: SHH360 0x82d98618
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RightBackhand, char_script_Sepulcher) // FUNCTION: SHH 0x10a6bac0 // FUNCTION: SHH360 0x82d98620
	c.Melee_OfferPerfectDefense("Dodge_LR_Sepul", 34, 35, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RightBackhand) // FUNCTION: SHH360 0x82d9deb0



short sq_idx_Sepul_Susp_LeftBackhand;
SCRIPT_SEQUENCE(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, "Sepul_Susp_LeftBackhand", sq_idx_Sepul_Susp_LeftBackhand) // FUNCTION: SHH 0x10a6bb00 // FUNCTION: SHH360 0x82d9df00
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_LeftBackhand) // FUNCTION: SHH 0x10a6bb50 // FUNCTION: SHH360 0x82d9b480
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "susp_leftbackhand";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_LeftBackhand) // FUNCTION: SHH 0x10a6bba0 // FUNCTION: SHH360 0x82d9b4c8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6bd80 // FUNCTION: SHH360 0x82d98668
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6bda0 // FUNCTION: SHH360 0x82d98670


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10a6bdd0 // FUNCTION: SHH360 0x82d98680
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(36, 36, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 2.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a6bdf0 // FUNCTION: SHH360 0x82d98688

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(37, 54, -1), ) // FUNCTION: SHH 0x10a6bee0 // FUNCTION: SHH360 0x82d98760
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(55, 55, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a6bf00 // FUNCTION: SHH360 0x82d98768

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x10a6bf70 // FUNCTION: SHH360 0x82d987d0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_LeftBackhand, char_script_Sepulcher) // FUNCTION: SHH 0x10a6bf90 // FUNCTION: SHH360 0x82d987d8
	c.Melee_OfferPerfectDefense("Dodge_LR_Sepul", 34, 35, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_LeftBackhand) // FUNCTION: SHH360 0x82d9df68









short sq_idx_Sepul_Susp_Punch_Recovery;
SCRIPT_SEQUENCE(seq_Sepul_Susp_Punch_Recovery, char_script_Sepulcher, "Sepul_Susp_Punch_Recovery", sq_idx_Sepul_Susp_Punch_Recovery) // FUNCTION: SHH 0x10a6bfd0 // FUNCTION: SHH360 0x82d9dfb8
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_Punch_Recovery) // FUNCTION: SHH 0x10a6c020 // FUNCTION: SHH360 0x82d9b698
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Susp_Punch_Recovery_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_Punch_Recovery) // FUNCTION: SHH 0x10a6c050 // FUNCTION: SHH360 0x82d9b6b8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6c130 // FUNCTION: SHH360 0x82d98820
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Trans(sq_idx_Sepul_Susp_Punch_Recovery_Out, 0, 0, 0.0f, false);) // FUNCTION: SHH 0x10a6c150 // FUNCTION: SHH360 0x82d98828


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a6c190 // FUNCTION: SHH360 0x82d98850
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a6c1b0 // FUNCTION: SHH360 0x82d98858
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_Punch_Recovery, char_script_Sepulcher) // FUNCTION: SHH 0x10a6c1d0 // FUNCTION: SHH360 0x82d98860

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_Punch_Recovery) // FUNCTION: SHH360 0x82d9e020



short sq_idx_Sepul_Susp_Punch_Recovery_Out;
SCRIPT_SEQUENCE(seq_Sepul_Susp_Punch_Recovery_Out, char_script_Sepulcher, "Sepul_Susp_Punch_Recovery_Out", sq_idx_Sepul_Susp_Punch_Recovery_Out) // FUNCTION: SHH 0x10a6c200 // FUNCTION: SHH360 0x82d9e070
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_Punch_Recovery_Out) // FUNCTION: SHH 0x10a6c250 // FUNCTION: SHH360 0x82d9b7a8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Susp_Punch_Recovery_LoopToIdle";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_Punch_Recovery_Out) // FUNCTION: SHH 0x10a6c280 // FUNCTION: SHH360 0x82d9b7c8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery_Out, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6c320 // FUNCTION: SHH360 0x82d98868
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery_Out, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6c340 // FUNCTION: SHH360 0x82d98870


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Punch_Recovery_Out, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a6c370 // FUNCTION: SHH360 0x82d98880
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_Punch_Recovery_Out, char_script_Sepulcher) // FUNCTION: SHH 0x10a6c390 // FUNCTION: SHH360 0x82d98888

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_Punch_Recovery_Out) // FUNCTION: SHH360 0x82d9e0d8



short sq_idx_Sepul_Susp_RecoilLeftPunch;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RecoilLeftPunch, char_script_Sepulcher, "Sepul_Susp_RecoilLeftPunch", sq_idx_Sepul_Susp_RecoilLeftPunch) // FUNCTION: SHH 0x10a6c3c0 // FUNCTION: SHH360 0x82d9e128
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RecoilLeftPunch) // FUNCTION: SHH 0x10a6c410 // FUNCTION: SHH360 0x82d9b888
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "susp_leftpunch_rec";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RecoilLeftPunch) // FUNCTION: SHH 0x10a6c450 // FUNCTION: SHH360 0x82d9b8b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilLeftPunch, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6c4f0 // FUNCTION: SHH360 0x82d98890
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilLeftPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Sepul_Susp_Punch_Recovery, 0, 10, false); c.tAttackTimer = -5.0f;) // FUNCTION: SHH 0x10a6c510 // FUNCTION: SHH360 0x82d98898



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilLeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10a6c560 // FUNCTION: SHH360 0x82d988f0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RecoilLeftPunch, char_script_Sepulcher) // FUNCTION: SHH 0x10a6c580 // FUNCTION: SHH360 0x82d988f8

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RecoilLeftPunch) // FUNCTION: SHH360 0x82d9e190



short sq_idx_Sepul_Susp_RecoilRightPunch;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RecoilRightPunch, char_script_Sepulcher, "Sepul_Susp_RecoilRightPunch", sq_idx_Sepul_Susp_RecoilRightPunch) // FUNCTION: SHH 0x10a6c5b0 // FUNCTION: SHH360 0x82d9e1e0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RecoilRightPunch) // FUNCTION: SHH 0x10a6c600 // FUNCTION: SHH360 0x82d9b978
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "susp_rightpunch_rec";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RecoilRightPunch) // FUNCTION: SHH 0x10a6c640 // FUNCTION: SHH360 0x82d9b9a0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilRightPunch, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6c6e0 // FUNCTION: SHH360 0x82d98900
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilRightPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Sepul_Susp_Punch_Recovery, 0, 10, false); c.tAttackTimer = -5.0f;) // FUNCTION: SHH 0x10a6c700 // FUNCTION: SHH360 0x82d98908



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilRightPunch, char_script_Sepulcher, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10a6c750 // FUNCTION: SHH360 0x82d98960
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RecoilRightPunch, char_script_Sepulcher) // FUNCTION: SHH 0x10a6c770 // FUNCTION: SHH360 0x82d98968

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RecoilRightPunch) // FUNCTION: SHH360 0x82d9e248



short sq_idx_Sepul_Susp_RecoilRightBackhand;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RecoilRightBackhand, char_script_Sepulcher, "Sepul_Susp_RecoilRightBackhand", sq_idx_Sepul_Susp_RecoilRightBackhand) // FUNCTION: SHH 0x10a6c7a0 // FUNCTION: SHH360 0x82d9e298
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RecoilRightBackhand) // FUNCTION: SHH 0x10a6c7f0 // FUNCTION: SHH360 0x82d9ba68
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "susp_rightbackhand_rec";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RecoilRightBackhand) // FUNCTION: SHH 0x10a6c820 // FUNCTION: SHH360 0x82d9ba88
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilRightBackhand, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6c8c0 // FUNCTION: SHH360 0x82d98970
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilRightBackhand, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6c8e0 // FUNCTION: SHH360 0x82d98978


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilRightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a6c910 // FUNCTION: SHH360 0x82d98988
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RecoilRightBackhand, char_script_Sepulcher) // FUNCTION: SHH 0x10a6c930 // FUNCTION: SHH360 0x82d98990

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RecoilRightBackhand) // FUNCTION: SHH360 0x82d9e300



short sq_idx_Sepul_Susp_RecoilLeftBackhand;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RecoilLeftBackhand, char_script_Sepulcher, "Sepul_Susp_RecoilLeftBackhand", sq_idx_Sepul_Susp_RecoilLeftBackhand) // FUNCTION: SHH 0x10a6c960 // FUNCTION: SHH360 0x82d9e350
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RecoilLeftBackhand) // FUNCTION: SHH 0x10a6c9b0 // FUNCTION: SHH360 0x82d9bb48
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "susp_leftbackhand_rec";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RecoilLeftBackhand) // FUNCTION: SHH 0x10a6c9e0 // FUNCTION: SHH360 0x82d9bb68
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilLeftBackhand, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6ca80 // FUNCTION: SHH360 0x82d98998
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilLeftBackhand, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6caa0 // FUNCTION: SHH360 0x82d989a0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RecoilLeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a6cad0 // FUNCTION: SHH360 0x82d989b0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RecoilLeftBackhand, char_script_Sepulcher) // FUNCTION: SHH 0x10a6caf0 // FUNCTION: SHH360 0x82d989b8

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RecoilLeftBackhand) // FUNCTION: SHH360 0x82d9e3b8








short sq_idx_Sepul_Susp_GlassAttack;
SCRIPT_SEQUENCE(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, "Sepul_Susp_GlassAttack", sq_idx_Sepul_Susp_GlassAttack) // FUNCTION: SHH 0x10a6cb20 // FUNCTION: SHH360 0x82d9e408
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_GlassAttack) // FUNCTION: SHH 0x10a6cb70 // FUNCTION: SHH360 0x82d9bc28
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "susp_glassattack";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_GlassAttack) // FUNCTION: SHH 0x10a6cbb0 // FUNCTION: SHH360 0x82d9db10
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6ce10 // FUNCTION: SHH360 0x82d989c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bHitWhileArmStuck = false;) // FUNCTION: SHH 0x10a6ce30 // FUNCTION: SHH360 0x82d989c8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1); c.tAttackTimer = -1.0f;) // FUNCTION: SHH 0x10a6ce50 // FUNCTION: SHH360 0x82d989d8



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TFrameRangeCondition condition(0, 53, -1), ) // FUNCTION: SHH 0x10a6ce90 // FUNCTION: SHH360 0x82d98a28
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TFrameRangeCondition condition(54, 54, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("GlassLeftHand"), TIDStringLiteral("bind_leftHandThumb2")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("GlassRightHand"), TIDStringLiteral("bind_rightHandThumb2"));) // FUNCTION: SHH 0x10a6ceb0 // FUNCTION: SHH360 0x82d98a30


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TFrameRangeCondition condition(55, 55, 0), c.FX_ScreenShake(0, 0.5f, 15.0f, 100.0f, 0.4f); c.FX_CreateDecal("EarthDecal01", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHandIndex1"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -5.0f, 0.0f), 300.0f); c.FX_CreateDecal("EarthDecal01", TAttachmentInfo(c.GetMyID(), TIDString("bind_rightHandIndex1"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -5.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a6d050 // FUNCTION: SHH360 0x82d9bc60



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TFrameRangeCondition condition(56, 59, -1), ) // FUNCTION: SHH 0x10a6d3a0 // FUNCTION: SHH360 0x82d98b38
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TFrameRangeCondition condition(60, 60, 0), TVector pos; c.GetPositionOfTarget(c.stalkTarget, &pos); pos.y += 120.0f; c.Sepulcher_AlertMeatSacks(360.0f, 0, 600.0f); c.Sepulcher_SpawnGlassAttack(pos, 24.0f, c.stalkTarget); c.SoundPlay(c.sfxSepulcherGlass, 1.0f);) // FUNCTION: SHH 0x10a6d3c0 // FUNCTION: SHH360 0x82d98b40






	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10a6d470 // FUNCTION: SHH360 0x82d98bd8
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_GlassAttack, char_script_Sepulcher) // FUNCTION: SHH 0x10a6d490 // FUNCTION: SHH360 0x82d98be0
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 59, 62, 25);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_GlassAttack) // FUNCTION: SHH360 0x82d9e470



short sq_idx_Sepul_Susp_ClearAttack;
SCRIPT_SEQUENCE(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, "Sepul_Susp_ClearAttack", sq_idx_Sepul_Susp_ClearAttack) // FUNCTION: SHH 0x10a6d4d0 // FUNCTION: SHH360 0x82d9e4c0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_ClearAttack) // FUNCTION: SHH 0x10a6d520 // FUNCTION: SHH360 0x82d9bdc8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_susp_taunt_V01";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_ClearAttack) // FUNCTION: SHH 0x10a6d560 // FUNCTION: SHH360 0x82d9be00
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6db20 // FUNCTION: SHH360 0x82d98c28
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6db40 // FUNCTION: SHH360 0x82d98c30


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10a6db70 // FUNCTION: SHH360 0x82d98c40
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(19, 19, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f); if (c.TargetHealth_GetPoints(0) > 0.0f && c.Target_DistanceWithin(220.0f, -1)) { c.BlendTarget("R2_Hit_High_Front_Up", 0, 10, 0, false, false); } c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 4.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 4.0f, 1.0f);) // FUNCTION: SHH 0x10a6db90 // FUNCTION: SHH360 0x82d98c48





	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(20, 21, -1), ) // FUNCTION: SHH 0x10a6dd70 // FUNCTION: SHH360 0x82d98df8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(22, 22, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6dd90 // FUNCTION: SHH360 0x82d98e00


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(23, 39, -1), ) // FUNCTION: SHH 0x10a6de20 // FUNCTION: SHH360 0x82d98e88
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(40, 40, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f); if (c.TargetHealth_GetPoints(0) > 0.0f && c.Target_DistanceWithin(220.0f, -1)) { c.BlendTarget("R2_Hit_High_Front_Left", 0, 10, 0, false, false); } c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 4.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 4.0f, 1.0f);) // FUNCTION: SHH 0x10a6de40 // FUNCTION: SHH360 0x82d98e90





	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(40, 41, -1), ) // FUNCTION: SHH 0x10a6e020 // FUNCTION: SHH360 0x82d99040
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6e040 // FUNCTION: SHH360 0x82d99048


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(43, 54, -1), ) // FUNCTION: SHH 0x10a6e0d0 // FUNCTION: SHH360 0x82d990d0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(55, 55, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f); if (c.TargetHealth_GetPoints(0) > 0.0f && c.Target_DistanceWithin(220.0f, -1)) { c.BlendTarget("R2_Hit_High_Front_Right", 0, 10, 0, false, false); } c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 4.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 4.0f, 1.0f);) // FUNCTION: SHH 0x10a6e0f0 // FUNCTION: SHH360 0x82d990d8





	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(56, 57, -1), ) // FUNCTION: SHH 0x10a6e2d0 // FUNCTION: SHH360 0x82d99288
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(58, 58, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6e2f0 // FUNCTION: SHH360 0x82d99290


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(59, 69, -1), ) // FUNCTION: SHH 0x10a6e380 // FUNCTION: SHH360 0x82d99318
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(70, 70, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f); if (c.TargetHealth_GetPoints(0) > 0.0f && c.Target_DistanceWithin(220.0f, -1)) { c.BlendTarget("R2_Hit_High_Front_Up", 0, 10, 0, false, false); } c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 4.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 4.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 4.0f, 1.0f);) // FUNCTION: SHH 0x10a6e3a0 // FUNCTION: SHH360 0x82d99320





	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(71, 72, -1), ) // FUNCTION: SHH 0x10a6e580 // FUNCTION: SHH360 0x82d994d0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(73, 73, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6e5a0 // FUNCTION: SHH360 0x82d994d8


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher, TFrameRangeCondition condition(74, -1, -1), ) // FUNCTION: SHH 0x10a6e630 // FUNCTION: SHH360 0x82d99560
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_ClearAttack, char_script_Sepulcher) // FUNCTION: SHH 0x10a6e650 // FUNCTION: SHH360 0x82d99568

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_ClearAttack) // FUNCTION: SHH360 0x82d9e528









short sq_idx_Sepul_Upr_LeftPunch;
SCRIPT_SEQUENCE(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, "Sepul_Upr_LeftPunch", sq_idx_Sepul_Upr_LeftPunch) // FUNCTION: SHH 0x10a6e680 // FUNCTION: SHH360 0x82d9e578
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_LeftPunch) // FUNCTION: SHH 0x10a6e6d0 // FUNCTION: SHH360 0x82d9c348
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_leftpunch";
	m_speed = 0.85f;

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_LeftPunch) // FUNCTION: SHH 0x10a6e730 // FUNCTION: SHH360 0x82d9c398
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6e910 // FUNCTION: SHH360 0x82d99570
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1); c.tAttackTimer = 0;) // FUNCTION: SHH 0x10a6e930 // FUNCTION: SHH360 0x82d99578



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x10a6e970 // FUNCTION: SHH360 0x82d995c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 2.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a6e990 // FUNCTION: SHH360 0x82d995c8

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(44, 57, -1), ) // FUNCTION: SHH 0x10a6ea80 // FUNCTION: SHH360 0x82d996a0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(58, 58, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a6eaa0 // FUNCTION: SHH360 0x82d996a8

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher, TFrameRangeCondition condition(59, -1, -1), ) // FUNCTION: SHH 0x10a6eb10 // FUNCTION: SHH360 0x82d99710
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_LeftPunch, char_script_Sepulcher) // FUNCTION: SHH 0x10a6eb30 // FUNCTION: SHH360 0x82d99718
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 37, 38, 23);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_LeftPunch) // FUNCTION: SHH360 0x82d9e5e0



short sq_idx_Sepul_Upr_RightPunch;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, "Sepul_Upr_RightPunch", sq_idx_Sepul_Upr_RightPunch) // FUNCTION: SHH 0x10a6eb70 // FUNCTION: SHH360 0x82d9e630
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RightPunch) // FUNCTION: SHH 0x10a6ebc0 // FUNCTION: SHH360 0x82d9c568
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_rightpunch";
	m_speed = 0.85f;

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RightPunch) // FUNCTION: SHH 0x10a6ec20 // FUNCTION: SHH360 0x82d9c5b8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6ee00 // FUNCTION: SHH360 0x82d99760
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1); c.tAttackTimer = 0;) // FUNCTION: SHH 0x10a6ee20 // FUNCTION: SHH360 0x82d99768



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x10a6ee60 // FUNCTION: SHH360 0x82d997b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 2.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a6ee80 // FUNCTION: SHH360 0x82d997b8

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(44, 57, -1), ) // FUNCTION: SHH 0x10a6ef70 // FUNCTION: SHH360 0x82d99890
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(58, 58, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6ef90 // FUNCTION: SHH360 0x82d99898

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightPunch, char_script_Sepulcher, TFrameRangeCondition condition(59, -1, -1), ) // FUNCTION: SHH 0x10a6f000 // FUNCTION: SHH360 0x82d99900
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RightPunch, char_script_Sepulcher) // FUNCTION: SHH 0x10a6f020 // FUNCTION: SHH360 0x82d99908
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 37, 38, 23);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RightPunch) // FUNCTION: SHH360 0x82d9e698



short sq_idx_Sepul_Upr_RightBackhand;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, "Sepul_Upr_RightBackhand", sq_idx_Sepul_Upr_RightBackhand) // FUNCTION: SHH 0x10a6f060 // FUNCTION: SHH360 0x82d9e6e8
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RightBackhand) // FUNCTION: SHH 0x10a6f0b0 // FUNCTION: SHH360 0x82d9c788
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_rightbackhand";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RightBackhand) // FUNCTION: SHH 0x10a6f100 // FUNCTION: SHH360 0x82d9c7d0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6f2e0 // FUNCTION: SHH360 0x82d99950
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6f300 // FUNCTION: SHH360 0x82d99958


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10a6f330 // FUNCTION: SHH360 0x82d99968
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 2.0f, 2.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 2.0f, 2.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 2.0f, 2.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a6f350 // FUNCTION: SHH360 0x82d99970

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(39, 44, -1), ) // FUNCTION: SHH 0x10a6f450 // FUNCTION: SHH360 0x82d99a38
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a6f470 // FUNCTION: SHH360 0x82d99a40

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x10a6f4e0 // FUNCTION: SHH360 0x82d99aa8
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RightBackhand, char_script_Sepulcher) // FUNCTION: SHH 0x10a6f500 // FUNCTION: SHH360 0x82d99ab0
	c.Melee_OfferPerfectDefense("Dodge_R_Sepul", 36, 37, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RightBackhand) // FUNCTION: SHH360 0x82d9e750



short sq_idx_Sepul_Upr_LeftBackhand;
SCRIPT_SEQUENCE(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, "Sepul_Upr_LeftBackhand", sq_idx_Sepul_Upr_LeftBackhand) // FUNCTION: SHH 0x10a6f540 // FUNCTION: SHH360 0x82d9e7a0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_LeftBackhand) // FUNCTION: SHH 0x10a6f590 // FUNCTION: SHH360 0x82d9c9a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_leftbackhand";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_LeftBackhand) // FUNCTION: SHH 0x10a6f5e0 // FUNCTION: SHH360 0x82d9c9e8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6f7c0 // FUNCTION: SHH360 0x82d99af8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a6f7e0 // FUNCTION: SHH360 0x82d99b00


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10a6f810 // FUNCTION: SHH360 0x82d99b10
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 2.0f, 2.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 2.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 2.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a6f830 // FUNCTION: SHH360 0x82d99b18

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(39, 44, -1), ) // FUNCTION: SHH 0x10a6f930 // FUNCTION: SHH360 0x82d99be0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a6f950 // FUNCTION: SHH360 0x82d99be8

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x10a6f9c0 // FUNCTION: SHH360 0x82d99c50
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_LeftBackhand, char_script_Sepulcher) // FUNCTION: SHH 0x10a6f9e0 // FUNCTION: SHH360 0x82d99c58
	c.Melee_OfferPerfectDefense("Dodge_L_Sepul", 36, 37, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_LeftBackhand) // FUNCTION: SHH360 0x82d9e808



short sq_idx_Sepul_Upr_RightSwipe;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, "Sepul_Upr_RightSwipe", sq_idx_Sepul_Upr_RightSwipe) // FUNCTION: SHH 0x10a6fa20 // FUNCTION: SHH360 0x82d9e858
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RightSwipe) // FUNCTION: SHH 0x10a6fa70 // FUNCTION: SHH360 0x82d9cbb8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_rightswipe";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RightSwipe) // FUNCTION: SHH 0x10a6fac0 // FUNCTION: SHH360 0x82d9cc00
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a6fca0 // FUNCTION: SHH360 0x82d99ca0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1); c.tAttackTimer = 0;) // FUNCTION: SHH 0x10a6fcc0 // FUNCTION: SHH360 0x82d99ca8



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TFrameRangeCondition condition(0, 41, -1), ) // FUNCTION: SHH 0x10a6fd00 // FUNCTION: SHH360 0x82d99cf0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a6fd20 // FUNCTION: SHH360 0x82d99cf8


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TFrameRangeCondition condition(44, 47, -1), ) // FUNCTION: SHH 0x10a6fe30 // FUNCTION: SHH360 0x82d99de8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TFrameRangeCondition condition(48, 48, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArm, false);) // FUNCTION: SHH 0x10a6fe50 // FUNCTION: SHH360 0x82d99df0


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher, TFrameRangeCondition condition(49, -1, -1), ) // FUNCTION: SHH 0x10a6fed0 // FUNCTION: SHH360 0x82d99e68
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RightSwipe, char_script_Sepulcher) // FUNCTION: SHH 0x10a6fef0 // FUNCTION: SHH360 0x82d99e70
	c.Melee_OfferPerfectDefense("Dodge_L_Sepul", 38, 39, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RightSwipe) // FUNCTION: SHH360 0x82d9e8c0



short sq_idx_Sepul_Upr_LeftSlam;
SCRIPT_SEQUENCE(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, "Sepul_Upr_LeftSlam", sq_idx_Sepul_Upr_LeftSlam) // FUNCTION: SHH 0x10a6ff30 // FUNCTION: SHH360 0x82d9e910
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_LeftSlam) // FUNCTION: SHH 0x10a6ff80 // FUNCTION: SHH360 0x82d9cdd0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_leftslam";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_LeftSlam) // FUNCTION: SHH 0x10a6ffd0 // FUNCTION: SHH360 0x82d9ce18
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a70340 // FUNCTION: SHH360 0x82d99eb8
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(s_HitWithSlam, c.stalkTarget);) // FUNCTION: SHH 0x10a70360
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a70390 // FUNCTION: SHH360 0x82d99ec0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a703c0 // FUNCTION: SHH360 0x82d99ed0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10a703e0 // FUNCTION: SHH360 0x82d99ee0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a70400 // FUNCTION: SHH360 0x82d99ee8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(39, 39, 0), ) // FUNCTION: SHH 0x10a704c0 // FUNCTION: SHH360 0x82d99fa0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SmashImpact"), TIDStringLiteral("bind_leftHandThumb2")); c.SetTargetingBone("bind_leftForearmRoll1", -1);) // FUNCTION: SHH 0x10a704e0 // FUNCTION: SHH360 0x82d99fa8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(41, 41, 0), ) // FUNCTION: SHH 0x10a705e0 // FUNCTION: SHH360 0x82d9a050
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a70600 // FUNCTION: SHH360 0x82d9a058
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(43, 210, -1), ) // FUNCTION: SHH 0x10a70660 // FUNCTION: SHH360 0x82d9a0b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(211, 211, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SmashPullout"), TIDStringLiteral("bind_leftHandThumb2")); c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a70680 // FUNCTION: SHH360 0x82d9a0b8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher, TFrameRangeCondition condition(212, -1, -1), ) // FUNCTION: SHH 0x10a70780 // FUNCTION: SHH360 0x82d9a158







SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_LeftSlam, char_script_Sepulcher) // FUNCTION: SHH 0x10a707a0 // FUNCTION: SHH360 0x82d9a160
	c.Melee_OfferPerfectDefense("Dodge_L_Sepul", 34, 35, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_LeftSlam) // FUNCTION: SHH360 0x82d9e978



short sq_idx_Sepul_Upr_RightSlam;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, "Sepul_Upr_RightSlam", sq_idx_Sepul_Upr_RightSlam) // FUNCTION: SHH 0x10a707e0 // FUNCTION: SHH360 0x82d9e9c8
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RightSlam) // FUNCTION: SHH 0x10a70830 // FUNCTION: SHH360 0x82d9d120
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_rightslam";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RightSlam) // FUNCTION: SHH 0x10a70880 // FUNCTION: SHH360 0x82d9d168
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a70bf0 // FUNCTION: SHH360 0x82d9a1a8
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(s_HitWithSlam, c.stalkTarget);) // FUNCTION: SHH 0x10a70c10
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a70c40 // FUNCTION: SHH360 0x82d9a1b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a70c70 // FUNCTION: SHH360 0x82d9a1c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10a70c90 // FUNCTION: SHH360 0x82d9a1d0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a70cb0 // FUNCTION: SHH360 0x82d9a1d8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(39, 39, 0), ) // FUNCTION: SHH 0x10a70d70 // FUNCTION: SHH360 0x82d9a290
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SmashImpact"), TIDStringLiteral("bind_rightHandThumb2")); c.SetTargetingBone("bind_rightForearmRoll1", -1);) // FUNCTION: SHH 0x10a70d90 // FUNCTION: SHH360 0x82d9a298
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(41, 41, 0), ) // FUNCTION: SHH 0x10a70e90 // FUNCTION: SHH360 0x82d9a340
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a70eb0 // FUNCTION: SHH360 0x82d9a348
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(43, 210, -1), ) // FUNCTION: SHH 0x10a70f10 // FUNCTION: SHH360 0x82d9a3a0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(211, 211, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SmashPullout"), TIDStringLiteral("bind_rightHandThumb2")); c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a70f30 // FUNCTION: SHH360 0x82d9a3a8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSlam, char_script_Sepulcher, TFrameRangeCondition condition(212, -1, -1), ) // FUNCTION: SHH 0x10a71030 // FUNCTION: SHH360 0x82d9a448







SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RightSlam, char_script_Sepulcher) // FUNCTION: SHH 0x10a71050 // FUNCTION: SHH360 0x82d9a450
	c.Melee_OfferPerfectDefense("Dodge_R_Sepul", 34, 35, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RightSlam) // FUNCTION: SHH360 0x82d9ea30



short sq_idx_Sepul_Upr_LeftSmash;
SCRIPT_SEQUENCE(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, "Sepul_Upr_LeftSmash", sq_idx_Sepul_Upr_LeftSmash) // FUNCTION: SHH 0x10a71090 // FUNCTION: SHH360 0x82d9ea80
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_LeftSmash) // FUNCTION: SHH 0x10a710e0 // FUNCTION: SHH360 0x82d9d470
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_leftsmash";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_LeftSmash) // FUNCTION: SHH 0x10a71130 // FUNCTION: SHH360 0x82d9d4b8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a714a0 // FUNCTION: SHH360 0x82d9a498
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(s_HitWithSlam, c.stalkTarget);) // FUNCTION: SHH 0x10a714c0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a714f0 // FUNCTION: SHH360 0x82d9a4a0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a71520 // FUNCTION: SHH360 0x82d9a4b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10a71540 // FUNCTION: SHH360 0x82d9a4c0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a71560 // FUNCTION: SHH360 0x82d9a4c8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(39, 39, 0), ) // FUNCTION: SHH 0x10a71620 // FUNCTION: SHH360 0x82d9a580
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SlamImpact"), TIDStringLiteral("bind_leftHandThumb2")); c.SetTargetingBone("bind_leftForearmRoll1", -1);) // FUNCTION: SHH 0x10a71640 // FUNCTION: SHH360 0x82d9a588
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(41, 41, 0), ) // FUNCTION: SHH 0x10a71740 // FUNCTION: SHH360 0x82d9a630
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a71760 // FUNCTION: SHH360 0x82d9a638
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(43, 210, -1), ) // FUNCTION: SHH 0x10a717c0 // FUNCTION: SHH360 0x82d9a690
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(211, 211, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SlamPullout"), TIDStringLiteral("bind_leftHandThumb2")); c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a717e0 // FUNCTION: SHH360 0x82d9a698
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher, TFrameRangeCondition condition(212, -1, -1), ) // FUNCTION: SHH 0x10a718e0 // FUNCTION: SHH360 0x82d9a738







SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_LeftSmash, char_script_Sepulcher) // FUNCTION: SHH 0x10a71900 // FUNCTION: SHH360 0x82d9a740
	c.Melee_OfferPerfectDefense("Dodge_L_Sepul", 34, 35, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_LeftSmash) // FUNCTION: SHH360 0x82d9eae8



short sq_idx_Sepul_Upr_RightSmash;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, "Sepul_Upr_RightSmash", sq_idx_Sepul_Upr_RightSmash) // FUNCTION: SHH 0x10a71940 // FUNCTION: SHH360 0x82d9eb38
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RightSmash) // FUNCTION: SHH 0x10a71990 // FUNCTION: SHH360 0x82d9d7c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "upr_rightsmash";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RightSmash) // FUNCTION: SHH 0x10a719e0 // FUNCTION: SHH360 0x82d9d808
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a71d50 // FUNCTION: SHH360 0x82d9a788
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(s_HitWithSlam, c.stalkTarget);) // FUNCTION: SHH 0x10a71d70
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a71da0 // FUNCTION: SHH360 0x82d9a790
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a71dd0 // FUNCTION: SHH360 0x82d9a7a0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10a71df0 // FUNCTION: SHH360 0x82d9a7b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a71e10 // FUNCTION: SHH360 0x82d9a7b8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(39, 39, 0), ) // FUNCTION: SHH 0x10a71ed0 // FUNCTION: SHH360 0x82d9a870
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SlamImpact"), TIDStringLiteral("bind_rightHandThumb2")); c.SetTargetingBone("bind_rightForearmRoll1", -1);) // FUNCTION: SHH 0x10a71ef0 // FUNCTION: SHH360 0x82d9a878
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(41, 41, 0), ) // FUNCTION: SHH 0x10a71ff0 // FUNCTION: SHH360 0x82d9a920
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearmRoll1, false);) // FUNCTION: SHH 0x10a72010 // FUNCTION: SHH360 0x82d9a928
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(43, 210, -1), ) // FUNCTION: SHH 0x10a72070 // FUNCTION: SHH360 0x82d9a980
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(211, 211, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SlamPullout"), TIDStringLiteral("bind_rightHandThumb2")); c.ResetTargetingBone(-1);) // FUNCTION: SHH 0x10a72090 // FUNCTION: SHH360 0x82d9a988
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RightSmash, char_script_Sepulcher, TFrameRangeCondition condition(212, -1, -1), ) // FUNCTION: SHH 0x10a72190 // FUNCTION: SHH360 0x82d9aa28







SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RightSmash, char_script_Sepulcher) // FUNCTION: SHH 0x10a721b0 // FUNCTION: SHH360 0x82d9aa30
	c.Melee_OfferPerfectDefense("Dodge_R_Sepul", 34, 35, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RightSmash) // FUNCTION: SHH360 0x82d9eba0

// FUNCTION: SHH360 0x831c86a0 static ??__Eseq_Sepul_Susp_LeftPunch_inst@seq_Sepul_Susp_LeftPunch_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8718 static ??__Eseq_Sepul_Susp_RightPunch_inst@seq_Sepul_Susp_RightPunch_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8790 static ??__Eseq_Sepul_Susp_RightBackhand_inst@seq_Sepul_Susp_RightBackhand_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8808 static ??__Eseq_Sepul_Susp_LeftBackhand_inst@seq_Sepul_Susp_LeftBackhand_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8880 static ??__Eseq_Sepul_Susp_Punch_Recovery_inst@seq_Sepul_Susp_Punch_Recovery_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c88f8 static ??__Eseq_Sepul_Susp_Punch_Recovery_Out_inst@seq_Sepul_Susp_Punch_Recovery_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8970 static ??__Eseq_Sepul_Susp_RecoilLeftPunch_inst@seq_Sepul_Susp_RecoilLeftPunch_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c89e8 static ??__Eseq_Sepul_Susp_RecoilRightPunch_inst@seq_Sepul_Susp_RecoilRightPunch_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8a60 static ??__Eseq_Sepul_Susp_RecoilRightBackhand_inst@seq_Sepul_Susp_RecoilRightBackhand_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8ad8 static ??__Eseq_Sepul_Susp_RecoilLeftBackhand_inst@seq_Sepul_Susp_RecoilLeftBackhand_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8b50 static ??__Eseq_Sepul_Susp_GlassAttack_inst@seq_Sepul_Susp_GlassAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8bc8 static ??__Eseq_Sepul_Susp_ClearAttack_inst@seq_Sepul_Susp_ClearAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8c40 static ??__Eseq_Sepul_Upr_LeftPunch_inst@seq_Sepul_Upr_LeftPunch_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8cb8 static ??__Eseq_Sepul_Upr_RightPunch_inst@seq_Sepul_Upr_RightPunch_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8d30 static ??__Eseq_Sepul_Upr_RightBackhand_inst@seq_Sepul_Upr_RightBackhand_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8da8 static ??__Eseq_Sepul_Upr_LeftBackhand_inst@seq_Sepul_Upr_LeftBackhand_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8e20 static ??__Eseq_Sepul_Upr_RightSwipe_inst@seq_Sepul_Upr_RightSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8e98 static ??__Eseq_Sepul_Upr_LeftSlam_inst@seq_Sepul_Upr_LeftSlam_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8f10 static ??__Eseq_Sepul_Upr_RightSlam_inst@seq_Sepul_Upr_RightSlam_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c8f88 static ??__Eseq_Sepul_Upr_LeftSmash_inst@seq_Sepul_Upr_LeftSmash_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9000 static ??__Eseq_Sepul_Upr_RightSmash_inst@seq_Sepul_Upr_RightSmash_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff6f8 static ??__Fseq_Sepul_Susp_LeftPunch_inst@seq_Sepul_Susp_LeftPunch_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff750 static ??__Fseq_Sepul_Susp_RightPunch_inst@seq_Sepul_Susp_RightPunch_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff7a8 static ??__Fseq_Sepul_Susp_RightBackhand_inst@seq_Sepul_Susp_RightBackhand_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff800 static ??__Fseq_Sepul_Susp_LeftBackhand_inst@seq_Sepul_Susp_LeftBackhand_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff858 static ??__Fseq_Sepul_Susp_Punch_Recovery_inst@seq_Sepul_Susp_Punch_Recovery_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff8b0 static ??__Fseq_Sepul_Susp_Punch_Recovery_Out_inst@seq_Sepul_Susp_Punch_Recovery_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff908 static ??__Fseq_Sepul_Susp_RecoilLeftPunch_inst@seq_Sepul_Susp_RecoilLeftPunch_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff960 static ??__Fseq_Sepul_Susp_RecoilRightPunch_inst@seq_Sepul_Susp_RecoilRightPunch_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ff9b8 static ??__Fseq_Sepul_Susp_RecoilRightBackhand_inst@seq_Sepul_Susp_RecoilRightBackhand_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffa10 static ??__Fseq_Sepul_Susp_RecoilLeftBackhand_inst@seq_Sepul_Susp_RecoilLeftBackhand_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffa68 static ??__Fseq_Sepul_Susp_GlassAttack_inst@seq_Sepul_Susp_GlassAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffac0 static ??__Fseq_Sepul_Susp_ClearAttack_inst@seq_Sepul_Susp_ClearAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffb18 static ??__Fseq_Sepul_Upr_LeftPunch_inst@seq_Sepul_Upr_LeftPunch_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffb70 static ??__Fseq_Sepul_Upr_RightPunch_inst@seq_Sepul_Upr_RightPunch_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffbc8 static ??__Fseq_Sepul_Upr_RightBackhand_inst@seq_Sepul_Upr_RightBackhand_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffc20 static ??__Fseq_Sepul_Upr_LeftBackhand_inst@seq_Sepul_Upr_LeftBackhand_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffc78 static ??__Fseq_Sepul_Upr_RightSwipe_inst@seq_Sepul_Upr_RightSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffcd0 static ??__Fseq_Sepul_Upr_LeftSlam_inst@seq_Sepul_Upr_LeftSlam_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffd28 static ??__Fseq_Sepul_Upr_RightSlam_inst@seq_Sepul_Upr_RightSlam_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffd80 static ??__Fseq_Sepul_Upr_LeftSmash_inst@seq_Sepul_Upr_LeftSmash_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffdd8 static ??__Fseq_Sepul_Upr_RightSmash_inst@seq_Sepul_Upr_RightSmash_namespace@@YAXXZ
