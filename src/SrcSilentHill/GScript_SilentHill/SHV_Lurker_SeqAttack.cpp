// SHV_Lurker_SeqAttack.cpp
#include "SHV_LurkerCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"




short sq_idx_Lurker_Scratch_Left;
SCRIPT_SEQUENCE(seq_Lurker_Scratch_Left, char_script_Lurker, "Lurker_Scratch_Left", sq_idx_Lurker_Scratch_Left) // FUNCTION: SHH 0x109b0f30 // FUNCTION: SHH360 0x82d15c58

SCRIPT_SEQUENCE_INIT(seq_Lurker_Scratch_Left) // FUNCTION: SHH 0x109b0f80 // FUNCTION: SHH360 0x82d148f0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_attack2";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Scratch_Left) // FUNCTION: SHH 0x109b0fc0 // FUNCTION: SHH360 0x82d14928
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b1310 // FUNCTION: SHH360 0x82d136b8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Nav_Reset();) // FUNCTION: SHH 0x109b1330 // FUNCTION: SHH360 0x82d136c0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tAttackTimer = 0; c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109b1430 // FUNCTION: SHH360 0x82d137a0



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(0, 6, -1), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x109b1470 // FUNCTION: SHH360 0x82d137e8

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(7, 9, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x109b14a0 // FUNCTION: SHH360 0x82d13800

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(10, 12, -1), c.Anim_SetSpeed(0.3f, 0);) // FUNCTION: SHH 0x109b14d0 // FUNCTION: SHH360 0x82d13818

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(13, 13, 0), c.LurkerSplashEffect(TString("bind_lefthand"), TString("IDS_FX_LURKERSCRATCHLEFT"), false); c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x109b1500 // FUNCTION: SHH360 0x82d13830


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(14, 15, -1), ) // FUNCTION: SHH 0x109b1590 // FUNCTION: SHH360 0x82d138b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(16, 16, 0), c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 1.5f, 1.0f);) // FUNCTION: SHH 0x109b15b0 // FUNCTION: SHH360 0x82d138b8


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(17, 23, -1), ) // FUNCTION: SHH 0x109b1610 // FUNCTION: SHH360 0x82d13928
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(24, 24, 0), c.AI_BuddyBlend(0.0f, 135.0f, "Lurker_Scratch_Right", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 135.0f, "Lurker_Scratch_Right", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 135.0f, "Lurker_Swipe_Left", 0, 10, 1.0f, -1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftHand); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109b1630 // FUNCTION: SHH360 0x82d13930





	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Left, char_script_Lurker, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x109b1710 // FUNCTION: SHH360 0x82d13a38
SCRIPT_SEQUENCE_TICK(seq_Lurker_Scratch_Left, char_script_Lurker) // FUNCTION: SHH 0x109b1730 // FUNCTION: SHH360 0x82d13a40
	c.Melee_OfferPerfectDefense("Dodge_B", 16, 19, 16);

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Scratch_Left) // FUNCTION: SHH360 0x82d15928



short sq_idx_Lurker_Scratch_Right;
SCRIPT_SEQUENCE(seq_Lurker_Scratch_Right, char_script_Lurker, "Lurker_Scratch_Right", sq_idx_Lurker_Scratch_Right) // FUNCTION: SHH 0x109b1770 // FUNCTION: SHH360 0x82d15978

SCRIPT_SEQUENCE_INIT(seq_Lurker_Scratch_Right) // FUNCTION: SHH 0x109b17c0 // FUNCTION: SHH360 0x82d14c40
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_attack5";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Scratch_Right) // FUNCTION: SHH 0x109b1800 // FUNCTION: SHH360 0x82d14c78
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b1b50 // FUNCTION: SHH360 0x82d13a88
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Nav_Reset();) // FUNCTION: SHH 0x109b1b70 // FUNCTION: SHH360 0x82d13a90

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tAttackTimer = 0; c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109b1c70 // FUNCTION: SHH360 0x82d13b70



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(0, 6, -1), c.Anim_SetSpeed(0.65f, 0);) // FUNCTION: SHH 0x109b1cb0 // FUNCTION: SHH360 0x82d13bb8

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(7, 9, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x109b1ce0 // FUNCTION: SHH360 0x82d13bd0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(10, 12, -1), c.Anim_SetSpeed(0.3f, 0);) // FUNCTION: SHH 0x109b1d10 // FUNCTION: SHH360 0x82d13be8

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(13, 13, 0), c.Anim_SetSpeed(0.65f, 0);) // FUNCTION: SHH 0x109b1d40 // FUNCTION: SHH360 0x82d13c00

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(14, 15, -1), ) // FUNCTION: SHH 0x109b1d70 // FUNCTION: SHH360 0x82d13c18
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(16, 16, 0), c.LurkerSplashEffect(TString("bind_righthand"), TString("IDS_FX_LURKERSCRATCHLEFT"), false); c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 1.5f, 1.0f);) // FUNCTION: SHH 0x109b1d90 // FUNCTION: SHH360 0x82d13c20



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(17, 23, -1), ) // FUNCTION: SHH 0x109b1e50 // FUNCTION: SHH360 0x82d13cd0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(24, 24, 0), c.AI_BuddyBlend(0.0f, 135.0f, "Lurker_Scratch_Left", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 135.0f, "Lurker_Scratch_Left", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 135.0f, "Lurker_Swipe_Right", 0, 10, 1.0f, -1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftHand); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109b1e70 // FUNCTION: SHH360 0x82d13cd8





	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scratch_Right, char_script_Lurker, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x109b1f50 // FUNCTION: SHH360 0x82d13de0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Scratch_Right, char_script_Lurker) // FUNCTION: SHH 0x109b1f70 // FUNCTION: SHH360 0x82d13de8
	c.Melee_OfferPerfectDefense("Dodge_BR", 16, 19, 16);

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Scratch_Right) // FUNCTION: SHH360 0x82d159e0






short sq_idx_Lurker_Swipe_Left;
SCRIPT_SEQUENCE(seq_Lurker_Swipe_Left, char_script_Lurker, "Lurker_Swipe_Left", sq_idx_Lurker_Swipe_Left) // FUNCTION: SHH 0x109b1fb0 // FUNCTION: SHH360 0x82d15a30

SCRIPT_SEQUENCE_INIT(seq_Lurker_Swipe_Left) // FUNCTION: SHH 0x109b2000 // FUNCTION: SHH360 0x82d14f90
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_attack3";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Swipe_Left) // FUNCTION: SHH 0x109b2040 // FUNCTION: SHH360 0x82d14fc8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b23e0 // FUNCTION: SHH360 0x82d13e30
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Nav_Reset(); c.bShouldTaunt = false;) // FUNCTION: SHH 0x109b2400 // FUNCTION: SHH360 0x82d13e38


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tAttackTimer = 0; c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109b2510 // FUNCTION: SHH360 0x82d13f20


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(0, 10, -1), c.Anim_SetSpeed(0.6f, 0);) // FUNCTION: SHH 0x109b2550 // FUNCTION: SHH360 0x82d13f68

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(11, 15, -1), c.Anim_SetSpeed(0.35f, 0);) // FUNCTION: SHH 0x109b2580 // FUNCTION: SHH360 0x82d13f80

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(16, 21, -1), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x109b25b0 // FUNCTION: SHH360 0x82d13f98

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(22, 22, 0), c.LurkerSplashEffect(TString("bind_lefthand"), TString("IDS_FX_LURKERSWIPELEFT"), false);) // FUNCTION: SHH 0x109b25e0 // FUNCTION: SHH360 0x82d13fb0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(23, 23, 0), c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 1.5f, 1.0f);) // FUNCTION: SHH 0x109b2660 // FUNCTION: SHH360 0x82d14018


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(24, 27, -1), ) // FUNCTION: SHH 0x109b26c0 // FUNCTION: SHH360 0x82d14088
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(28, 28, 0), c.AI_BuddyBlend(90.0f, 135.0f, "Lurker_Leap", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 135.0f, "Lurker_Leap", 0, 10, 1.0f, -1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftHand); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109b26e0 // FUNCTION: SHH360 0x82d14090




	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(29, 55, -1), ) // FUNCTION: SHH 0x109b2790 // FUNCTION: SHH360 0x82d14170
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(56, 56, 0),
		if (c.Target_IsSqCat(2, -1)) c.AI_Blend(true, sq_idx_Lurker_Swipe_Right, 0, 0, false, 24);) // FUNCTION: SHH 0x109b27b0 // FUNCTION: SHH360 0x82d14178

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Left, char_script_Lurker, TFrameRangeCondition condition(57, -1, -1), ) // FUNCTION: SHH 0x109b2800 // FUNCTION: SHH360 0x82d141e0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Swipe_Left, char_script_Lurker) // FUNCTION: SHH 0x109b2820 // FUNCTION: SHH360 0x82d141e8
	c.Melee_OfferPerfectDefense("Dodge_L_LRK", 23, 28, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Swipe_Left) // FUNCTION: SHH360 0x82d15a98



short sq_idx_Lurker_Swipe_Right;
SCRIPT_SEQUENCE(seq_Lurker_Swipe_Right, char_script_Lurker, "Lurker_Swipe_Right", sq_idx_Lurker_Swipe_Right) // FUNCTION: SHH 0x109b2860 // FUNCTION: SHH360 0x82d15ae8

SCRIPT_SEQUENCE_INIT(seq_Lurker_Swipe_Right) // FUNCTION: SHH 0x109b28b0 // FUNCTION: SHH360 0x82d15328
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_attack4";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Swipe_Right) // FUNCTION: SHH 0x109b28f0 // FUNCTION: SHH360 0x82d15360
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b2ba0 // FUNCTION: SHH360 0x82d14230
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.tAttackTimer = 0; c.Nav_Reset(); c.bShouldTaunt = false;) // FUNCTION: SHH 0x109b2bc0 // FUNCTION: SHH360 0x82d14238



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bShouldTaunt) { c.LurkerTauntAttempt(); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x109b2ce0 // FUNCTION: SHH360 0x82d14330




	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(0, 6, -1), ) // FUNCTION: SHH 0x109b2d20 // FUNCTION: SHH360 0x82d14350
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(7, 7, 0), c.LurkerSplashEffect(TString("bind_righthand"), TString("IDS_FX_LURKERSWIPERIGHT"), false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 1.5f, 1.0f);) // FUNCTION: SHH 0x109b2d40 // FUNCTION: SHH360 0x82d14358


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(8, 16, -1), ) // FUNCTION: SHH 0x109b2df0 // FUNCTION: SHH360 0x82d143f0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(17, 17, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightHand); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109b2e10 // FUNCTION: SHH360 0x82d143f8


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(18, 29, -1), ) // FUNCTION: SHH 0x109b2e60 // FUNCTION: SHH360 0x82d14448
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(30, 30, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Swipe_Right, char_script_Lurker, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x109b2e80 // FUNCTION: SHH 0x109b2ea0 // FUNCTION: SHH360 0x82d14450 // FUNCTION: SHH360 0x82d14458
SCRIPT_SEQUENCE_TICK(seq_Lurker_Swipe_Right, char_script_Lurker) // FUNCTION: SHH 0x109b2ec0 // FUNCTION: SHH360 0x82d14460
	if (!c.bShouldTaunt)
		c.bShouldTaunt = c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.Health_Critical() && !c.bLurkerHeadless;
	c.Melee_OfferPerfectDefense("Dodge_B", 11, 11, 10);




SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Swipe_Right) // FUNCTION: SHH360 0x82d15b50



short sq_idx_Lurker_Leap;
SCRIPT_SEQUENCE(seq_Lurker_Leap, char_script_Lurker, "Lurker_Leap", sq_idx_Lurker_Leap) // FUNCTION: SHH 0x109b2f60 // FUNCTION: SHH360 0x82d15ba0

SCRIPT_SEQUENCE_INIT(seq_Lurker_Leap) // FUNCTION: SHH 0x109b2fb0 // FUNCTION: SHH360 0x82d155e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_jump);
	m_animName = "lrk_attack1";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Leap) // FUNCTION: SHH 0x109b2ff0 // FUNCTION: SHH360 0x82d15618
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b3340 // FUNCTION: SHH360 0x82d14500
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Nav_Reset(); c.Anim_SetSpeed(0.65f, 0);) // FUNCTION: SHH 0x109b3360 // FUNCTION: SHH360 0x82d14508


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tAttackTimer = 0; c.tLeapTimer = 0; if (c.Target_IsSqCat(_sqcat_reaction, -1)) { c.LurkerTauntAttempt(); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x109b3480 // FUNCTION: SHH360 0x82d145f8







	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(0, 25, -1), ) // FUNCTION: SHH 0x109b34f0 // FUNCTION: SHH360 0x82d14688
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(26, 26, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109b3510 // FUNCTION: SHH360 0x82d14690

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(27, 27, 0), c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERLEAP"), false);) // FUNCTION: SHH 0x109b3540 // FUNCTION: SHH360 0x82d146a8

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(28, 39, -1), ) // FUNCTION: SHH 0x109b35c0 // FUNCTION: SHH360 0x82d14710
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(40, 40, 0), c.Phys_AddVeloc(0.0f, 0.0f, 500.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 1.5f, 1.0f); c.tBoundIncreaseTimer = 150;) // FUNCTION: SHH 0x109b35e0 // FUNCTION: SHH360 0x82d14718



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(41, 51, -1), ) // FUNCTION: SHH 0x109b3670 // FUNCTION: SHH360 0x82d14798
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(52, 52, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightHand); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109b3690 // FUNCTION: SHH360 0x82d147a0


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(53, 53, 0), if (!c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERLAND"), false)) { c.LurkerSplashEffect(TString("bind_hips"), TString("IDS_FX_LURKERGROUNDIMPACT"), true); }) // FUNCTION: SHH 0x109b36e0 // FUNCTION: SHH360 0x82d147f0


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Leap, char_script_Lurker, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x109b37b0 // FUNCTION: SHH360 0x82d148a0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Leap, char_script_Lurker) // FUNCTION: SHH 0x109b37d0 // FUNCTION: SHH360 0x82d148a8
	c.Melee_OfferPerfectDefense("Dodge_L_LRK", 27, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Leap) // FUNCTION: SHH360 0x82d15c08

// FUNCTION: SHH360 0x831b8cb0 static ??__Eseq_Lurker_Scratch_Left_inst@seq_Lurker_Scratch_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8d28 static ??__Eseq_Lurker_Scratch_Right_inst@seq_Lurker_Scratch_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8da0 static ??__Eseq_Lurker_Swipe_Left_inst@seq_Lurker_Swipe_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8e18 static ??__Eseq_Lurker_Swipe_Right_inst@seq_Lurker_Swipe_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8e90 static ??__Eseq_Lurker_Leap_inst@seq_Lurker_Leap_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f40b0 static ??__Fseq_Lurker_Scratch_Left_inst@seq_Lurker_Scratch_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4108 static ??__Fseq_Lurker_Scratch_Right_inst@seq_Lurker_Scratch_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4160 static ??__Fseq_Lurker_Swipe_Left_inst@seq_Lurker_Swipe_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f41b8 static ??__Fseq_Lurker_Swipe_Right_inst@seq_Lurker_Swipe_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4210 static ??__Fseq_Lurker_Leap_inst@seq_Lurker_Leap_namespace@@YAXXZ
