// SHV_Lurker_SeqReaction.cpp
#include "SHV_LurkerCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"



short sq_idx_Lurker_OnFront;
SCRIPT_SEQUENCE(seq_Lurker_OnFront, char_script_Lurker, "Lurker_OnFront", sq_idx_Lurker_OnFront) // FUNCTION: SHH 0x109bb1d0 // FUNCTION: SHH360 0x82d22060
SCRIPT_SEQUENCE_INIT(seq_Lurker_OnFront) // FUNCTION: SHH 0x109bb220 // FUNCTION: SHH360 0x82d1e180
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_onfront";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_OnFront) // FUNCTION: SHH 0x109bb250 // FUNCTION: SHH360 0x82d1e1a8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bb310 // FUNCTION: SHH360 0x82d1b050
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bb330 // FUNCTION: SHH360 0x82d1b058
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Lurker_OnFront_Recovery2, 0, 10, false);) // FUNCTION: SHH 0x109bb430 // FUNCTION: SHH360 0x82d1b130
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront, char_script_Lurker, TFrameRangeCondition condition(50, 100, -1), ) // FUNCTION: SHH 0x109bb460 // FUNCTION: SHH360 0x82d1b150
SCRIPT_SEQUENCE_TICK(seq_Lurker_OnFront, char_script_Lurker) // FUNCTION: SHH 0x109bb480 // FUNCTION: SHH360 0x82d1b158
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_OnFront) // FUNCTION: SHH360 0x82d20ca8



short sq_idx_Lurker_OnFront_Recovery;
SCRIPT_SEQUENCE(seq_Lurker_OnFront_Recovery, char_script_Lurker, "Lurker_OnFront_Recovery", sq_idx_Lurker_OnFront_Recovery) // FUNCTION: SHH 0x109bb4b0 // FUNCTION: SHH360 0x82d20cf8
SCRIPT_SEQUENCE_INIT(seq_Lurker_OnFront_Recovery) // FUNCTION: SHH 0x109bb500 // FUNCTION: SHH360 0x82d1e288
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "lrk_onfront_recovery";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_OnFront_Recovery) // FUNCTION: SHH 0x109bb530 // FUNCTION: SHH360 0x82d1e2b8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bb5d0 // FUNCTION: SHH360 0x82d1b160
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.LurkerTauntAttempt();
		c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109bb5f0 // FUNCTION: SHH 0x109bb620 // FUNCTION: SHH360 0x82d1b168 // FUNCTION: SHH360 0x82d1b1a8
SCRIPT_SEQUENCE_TICK(seq_Lurker_OnFront_Recovery, char_script_Lurker) // FUNCTION: SHH 0x109bb640 // FUNCTION: SHH360 0x82d1b1b0
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_OnFront_Recovery) // FUNCTION: SHH360 0x82d20d60



short sq_idx_Lurker_OnFront_Recovery2;
SCRIPT_SEQUENCE(seq_Lurker_OnFront_Recovery2, char_script_Lurker, "Lurker_OnFront_Recovery2", sq_idx_Lurker_OnFront_Recovery2) // FUNCTION: SHH 0x109bb670 // FUNCTION: SHH360 0x82d20db0
SCRIPT_SEQUENCE_INIT(seq_Lurker_OnFront_Recovery2) // FUNCTION: SHH 0x109bb6c0 // FUNCTION: SHH360 0x82d1e378
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "lrk_onfront_recovery_2";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_OnFront_Recovery2) // FUNCTION: SHH 0x109bb6f0 // FUNCTION: SHH360 0x82d1e3a8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery2, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bb7b0 // FUNCTION: SHH360 0x82d1b1b8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery2, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bb7d0 // FUNCTION: SHH360 0x82d1b1c0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery2, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.LurkerTauntAttempt();
		c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_OnFront_Recovery2, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109bb8d0 // FUNCTION: SHH 0x109bb900 // FUNCTION: SHH360 0x82d1b298 // FUNCTION: SHH360 0x82d1b2d8
SCRIPT_SEQUENCE_TICK(seq_Lurker_OnFront_Recovery2, char_script_Lurker) // FUNCTION: SHH 0x109bb920 // FUNCTION: SHH360 0x82d1b2e0
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_OnFront_Recovery2) // FUNCTION: SHH360 0x82d20e18




short sq_idx_Lurker_FakeDeath_Raised;
SCRIPT_SEQUENCE(seq_Lurker_FakeDeath_Raised, char_script_Lurker, "Lurker_FakeDeath_Raised", sq_idx_Lurker_FakeDeath_Raised) // FUNCTION: SHH 0x109bb950 // FUNCTION: SHH360 0x82d20e68
SCRIPT_SEQUENCE_INIT(seq_Lurker_FakeDeath_Raised) // FUNCTION: SHH 0x109bb9a0 // FUNCTION: SHH360 0x82d1e480
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_raised_d";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_FakeDeath_Raised) // FUNCTION: SHH 0x109bb9d0 // FUNCTION: SHH360 0x82d1e4a8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Raised, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bbab0 // FUNCTION: SHH360 0x82d1b2e8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bbad0 // FUNCTION: SHH360 0x82d1b2f0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x109bbbd0 // FUNCTION: SHH360 0x82d1b3c8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109bbbf0 // FUNCTION: SHH360 0x82d1b3d0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109bbc20 // FUNCTION: SHH360 0x82d1b3f0
SCRIPT_SEQUENCE_TICK(seq_Lurker_FakeDeath_Raised, char_script_Lurker) // FUNCTION: SHH 0x109bbc40 // FUNCTION: SHH360 0x82d1b3f8
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_FakeDeath_Raised) // FUNCTION: SHH360 0x82d20ed0



short sq_idx_Lurker_FakeDeath_Low;
SCRIPT_SEQUENCE(seq_Lurker_FakeDeath_Low, char_script_Lurker, "Lurker_FakeDeath_Low", sq_idx_Lurker_FakeDeath_Low) // FUNCTION: SHH 0x109bbc70 // FUNCTION: SHH360 0x82d20f20
SCRIPT_SEQUENCE_INIT(seq_Lurker_FakeDeath_Low) // FUNCTION: SHH 0x109bbcc0 // FUNCTION: SHH360 0x82d1e598
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_onfront_d";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_FakeDeath_Low) // FUNCTION: SHH 0x109bbcf0 // FUNCTION: SHH360 0x82d1e5c0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Low, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bbdb0 // FUNCTION: SHH360 0x82d1b400
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Low, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bbdd0 // FUNCTION: SHH360 0x82d1b408
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Low, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109bbed0 // FUNCTION: SHH360 0x82d1b4e0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_FakeDeath_Low, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109bbf00 // FUNCTION: SHH360 0x82d1b500
SCRIPT_SEQUENCE_TICK(seq_Lurker_FakeDeath_Low, char_script_Lurker) // FUNCTION: SHH 0x109bbf20 // FUNCTION: SHH360 0x82d1b508
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_FakeDeath_Low) // FUNCTION: SHH360 0x82d20f88




short sq_idx_Lurker_Death_Low;
SCRIPT_SEQUENCE(seq_Lurker_Death_Low, char_script_Lurker, "Lurker_Death_Low", sq_idx_Lurker_Death_Low) // FUNCTION: SHH 0x109bbf50 // FUNCTION: SHH360 0x82d20fd8
SCRIPT_SEQUENCE_INIT(seq_Lurker_Death_Low) // FUNCTION: SHH 0x109bbfa0 // FUNCTION: SHH360 0x82d1e698
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_onfront_d";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Death_Low) // FUNCTION: SHH 0x109bbfd0 // FUNCTION: SHH360 0x82d1e6b8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Low, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bc090 // FUNCTION: SHH360 0x82d1b510
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Low, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bc0b0 // FUNCTION: SHH360 0x82d1b518

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Low, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bc1b0 // FUNCTION: SHH360 0x82d1b5f0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Low, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109bc1e0 // FUNCTION: SHH360 0x82d1b600
SCRIPT_SEQUENCE_TICK(seq_Lurker_Death_Low, char_script_Lurker) // FUNCTION: SHH 0x109bc200 // FUNCTION: SHH360 0x82d1b608
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Death_Low) // FUNCTION: SHH360 0x82d21040



short sq_idx_Lurker_Death_Raised;
SCRIPT_SEQUENCE(seq_Lurker_Death_Raised, char_script_Lurker, "Lurker_Death_Raised", sq_idx_Lurker_Death_Raised) // FUNCTION: SHH 0x109bc230 // FUNCTION: SHH360 0x82d21090
SCRIPT_SEQUENCE_INIT(seq_Lurker_Death_Raised) // FUNCTION: SHH 0x109bc280 // FUNCTION: SHH360 0x82d1e790
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "lrk_raised_d";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Death_Raised) // FUNCTION: SHH 0x109bc2b0 // FUNCTION: SHH360 0x82d1e7b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Raised, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bc370 // FUNCTION: SHH360 0x82d1b610
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bc390 // FUNCTION: SHH360 0x82d1b618

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bc490 // FUNCTION: SHH360 0x82d1b6f0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Death_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109bc4c0 // FUNCTION: SHH360 0x82d1b700
SCRIPT_SEQUENCE_TICK(seq_Lurker_Death_Raised, char_script_Lurker) // FUNCTION: SHH 0x109bc4e0 // FUNCTION: SHH360 0x82d1b708
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Death_Raised) // FUNCTION: SHH360 0x82d210f8




short sq_idx_Lurker_Projectile_Decap;
SCRIPT_SEQUENCE(seq_Lurker_Projectile_Decap, char_script_Lurker, "Lurker_Projectile_Decap", sq_idx_Lurker_Projectile_Decap) // FUNCTION: SHH 0x109bc510 // FUNCTION: SHH360 0x82d21148
SCRIPT_SEQUENCE_INIT(seq_Lurker_Projectile_Decap) // FUNCTION: SHH 0x109bc560 // FUNCTION: SHH360 0x82d1e888
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "lrk_r1_hit_f";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Projectile_Decap) // FUNCTION: SHH 0x109bc590 // FUNCTION: SHH360 0x82d1e8b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bc710 // FUNCTION: SHH360 0x82d1b710
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109bc730 // FUNCTION: SHH360 0x82d1b718


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109bc860 // FUNCTION: SHH360 0x82d1b818
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.tHeadlessTimer = 0; c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bc890 // FUNCTION: SHH360 0x82d1b858


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TFrameRangeCondition condition(0, 19, -1), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x109bc8d0 // FUNCTION: SHH360 0x82d1b8a0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TFrameRangeCondition condition(20, 20, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bc900 // FUNCTION: SHH360 0x82d1b8b8



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Projectile_Decap, char_script_Lurker, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x109bc950 // FUNCTION: SHH360 0x82d1b918
SCRIPT_SEQUENCE_TICK(seq_Lurker_Projectile_Decap, char_script_Lurker) // FUNCTION: SHH 0x109bc970 // FUNCTION: SHH360 0x82d1b920
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Projectile_Decap) // FUNCTION: SHH360 0x82d211b0



short sq_idx_Lurker_Throat_Slice;
SCRIPT_SEQUENCE(seq_Lurker_Throat_Slice, char_script_Lurker, "Lurker_Throat_Slice", sq_idx_Lurker_Throat_Slice) // FUNCTION: SHH 0x109bc9a0 // FUNCTION: SHH360 0x82d21200
SCRIPT_SEQUENCE_INIT(seq_Lurker_Throat_Slice) // FUNCTION: SHH 0x109bc9f0 // FUNCTION: SHH360 0x82d1ea20
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_r1_hit_f";
SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Throat_Slice) // FUNCTION: SHH 0x109bca20 // FUNCTION: SHH360 0x82d1ea48
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bcbf0 // FUNCTION: SHH360 0x82d1b928
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109bcc10 // FUNCTION: SHH360 0x82d1b930


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109bcd30 // FUNCTION: SHH360 0x82d1ba30

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bcd50 // FUNCTION: SHH360 0x82d1ba38

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x109bcd80 // FUNCTION: SHH360 0x82d1ba48
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TFrameRangeCondition condition(9, 19, 40), ) // FUNCTION: SHH 0x109bcda0 // FUNCTION: SHH360 0x82d1ba50
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TFrameRangeCondition condition(20, 20, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); } else { c.Health_SetAmount(-1.0f); c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bcdc0 // FUNCTION: SHH360 0x82d1ba58








	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Slice, char_script_Lurker, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x109bce40 // FUNCTION: SHH360 0x82d1bac8
SCRIPT_SEQUENCE_TICK(seq_Lurker_Throat_Slice, char_script_Lurker) // FUNCTION: SHH 0x109bce60 // FUNCTION: SHH360 0x82d1bad0
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Throat_Slice) // FUNCTION: SHH360 0x82d21268



short sq_idx_Lurker_Throat_Sliced_Standing;
SCRIPT_SEQUENCE(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, "Lurker_Throat_Sliced_Standing", sq_idx_Lurker_Throat_Sliced_Standing) // FUNCTION: SHH 0x109bce90 // FUNCTION: SHH360 0x82d212b8
SCRIPT_SEQUENCE_INIT(seq_Lurker_Throat_Sliced_Standing) // FUNCTION: SHH 0x109bcee0 // FUNCTION: SHH360 0x82d1ec08
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "LRK_Idle_Raised";
SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Throat_Sliced_Standing) // FUNCTION: SHH 0x109bcf10 // FUNCTION: SHH360 0x82d1ec30
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bd090 // FUNCTION: SHH360 0x82d1bad8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109bd0b0 // FUNCTION: SHH360 0x82d1bae0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109bd1b0 // FUNCTION: SHH360 0x82d1bbb8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bd1d0 // FUNCTION: SHH360 0x82d1bbc8

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TFrameRangeCondition condition(0, 14, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x109bd200 // FUNCTION: SHH360 0x82d1bbd8

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TFrameRangeCondition condition(15, 15, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); } else { c.Health_SetAmount(-1.0f); c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bd230 // FUNCTION: SHH360 0x82d1bbf0







	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker, TFrameRangeCondition condition(16, -1, -1), ) // FUNCTION: SHH 0x109bd2b0 // FUNCTION: SHH360 0x82d1bc60
SCRIPT_SEQUENCE_TICK(seq_Lurker_Throat_Sliced_Standing, char_script_Lurker) // FUNCTION: SHH 0x109bd2d0 // FUNCTION: SHH360 0x82d1bc68
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Throat_Sliced_Standing) // FUNCTION: SHH360 0x82d21320





























































short sq_idx_Lurker_R3_Back;
SCRIPT_SEQUENCE(seq_Lurker_R3_Back, char_script_Lurker, "Lurker_R3_Back", sq_idx_Lurker_R3_Back) SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "lrk_r1_hit_b"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Back) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Back, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Back, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Back, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Back) short sq_idx_Lurker_R3_Front; // FUNCTION: SHH 0x109bd300 // FUNCTION: SHH 0x109bd350 // FUNCTION: SHH 0x109bd390 // FUNCTION: SHH 0x109bd470 // FUNCTION: SHH 0x109bd490 // FUNCTION: SHH 0x109bd5b0 // FUNCTION: SHH 0x109bd5d0 // FUNCTION: SHH 0x109bd610 // FUNCTION: SHH 0x109bd630 // FUNCTION: SHH360 0x82d21370 // FUNCTION: SHH360 0x82d1eda0 // FUNCTION: SHH360 0x82d1edd8 // FUNCTION: SHH360 0x82d1bc70 // FUNCTION: SHH360 0x82d1bc78 // FUNCTION: SHH360 0x82d1bd70 // FUNCTION: SHH360 0x82d1bd78 // FUNCTION: SHH360 0x82d1bdc8 // FUNCTION: SHH360 0x82d1bdd0 // FUNCTION: SHH360 0x82d213d8
SCRIPT_SEQUENCE(seq_Lurker_R3_Front, char_script_Lurker, "Lurker_R3_Front", sq_idx_Lurker_R3_Front) SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_knockedfacedown); m_animName = "lrk_r3_hit_f_v2"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Front) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Front, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront_Recovery, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Front, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Front, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Front) short sq_idx_Lurker_R3_Left; // FUNCTION: SHH 0x109bd660 // FUNCTION: SHH 0x109bd6b0 // FUNCTION: SHH 0x109bd700 // FUNCTION: SHH 0x109bd7e0 // FUNCTION: SHH 0x109bd800 // FUNCTION: SHH 0x109bd920 // FUNCTION: SHH 0x109bd940 // FUNCTION: SHH 0x109bd980 // FUNCTION: SHH 0x109bd9a0 // FUNCTION: SHH360 0x82d21428 // FUNCTION: SHH360 0x82d1eec8 // FUNCTION: SHH360 0x82d1ef08 // FUNCTION: SHH360 0x82d1bdd8 // FUNCTION: SHH360 0x82d1bde0 // FUNCTION: SHH360 0x82d1bed8 // FUNCTION: SHH360 0x82d1bee0 // FUNCTION: SHH360 0x82d1bf38 // FUNCTION: SHH360 0x82d1bf40 // FUNCTION: SHH360 0x82d21490
SCRIPT_SEQUENCE(seq_Lurker_R3_Left, char_script_Lurker, "Lurker_R3_Left", sq_idx_Lurker_R3_Left) SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "lrk_r3_hit_l"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Left) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TFrameRangeCondition condition(3, 3, 0), c.LurkerSplashEffect(TString("bind_neck2"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TFrameRangeCondition condition(4, 47, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TFrameRangeCondition condition(48, 48, 0), c.LurkerSplashEffect(TString("bind_neck2"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Left, char_script_Lurker, TFrameRangeCondition condition(49, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Left, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Left) short sq_idx_Lurker_R3_Right; // FUNCTION: SHH 0x109bd9d0 // FUNCTION: SHH 0x109bda20 // FUNCTION: SHH 0x109bda60 // FUNCTION: SHH 0x109bdc80 // FUNCTION: SHH 0x109bdca0 // FUNCTION: SHH 0x109bddc0 // FUNCTION: SHH 0x109bdde0 // FUNCTION: SHH 0x109bde20 // FUNCTION: SHH 0x109bde40 // FUNCTION: SHH 0x109bdec0 // FUNCTION: SHH 0x109bdee0 // FUNCTION: SHH 0x109bdf60 // FUNCTION: SHH 0x109bdf80 // FUNCTION: SHH360 0x82d214e0 // FUNCTION: SHH360 0x82d1eff8 // FUNCTION: SHH360 0x82d1f030 // FUNCTION: SHH360 0x82d1bf48 // FUNCTION: SHH360 0x82d1bf50 // FUNCTION: SHH360 0x82d1c048 // FUNCTION: SHH360 0x82d1c050 // FUNCTION: SHH360 0x82d1c0a0 // FUNCTION: SHH360 0x82d1c0a8 // FUNCTION: SHH360 0x82d1c110 // FUNCTION: SHH360 0x82d1c118 // FUNCTION: SHH360 0x82d1c180 // FUNCTION: SHH360 0x82d1c188 // FUNCTION: SHH360 0x82d21548
SCRIPT_SEQUENCE(seq_Lurker_R3_Right, char_script_Lurker, "Lurker_R3_Right", sq_idx_Lurker_R3_Right) SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "lrk_r3_hit_r"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Right) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TFrameRangeCondition condition(3, 3, 0), c.LurkerSplashEffect(TString("bind_neck2"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TFrameRangeCondition condition(4, 47, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TFrameRangeCondition condition(48, 48, 0), c.LurkerSplashEffect(TString("bind_neck2"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Right, char_script_Lurker, TFrameRangeCondition condition(49, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Right, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Right) // FUNCTION: SHH 0x109bdfb0 // FUNCTION: SHH 0x109be000 // FUNCTION: SHH 0x109be040 // FUNCTION: SHH 0x109be260 // FUNCTION: SHH 0x109be280 // FUNCTION: SHH 0x109be3a0 // FUNCTION: SHH 0x109be3c0 // FUNCTION: SHH 0x109be400 // FUNCTION: SHH 0x109be420 // FUNCTION: SHH 0x109be4a0 // FUNCTION: SHH 0x109be4c0 // FUNCTION: SHH 0x109be540 // FUNCTION: SHH 0x109be560 // FUNCTION: SHH360 0x82d21598 // FUNCTION: SHH360 0x82d1f230 // FUNCTION: SHH360 0x82d1f268 // FUNCTION: SHH360 0x82d1c190 // FUNCTION: SHH360 0x82d1c198 // FUNCTION: SHH360 0x82d1c290 // FUNCTION: SHH360 0x82d1c298 // FUNCTION: SHH360 0x82d1c2e8 // FUNCTION: SHH360 0x82d1c2f0 // FUNCTION: SHH360 0x82d1c358 // FUNCTION: SHH360 0x82d1c360 // FUNCTION: SHH360 0x82d1c3c8 // FUNCTION: SHH360 0x82d1c3d0 // FUNCTION: SHH360 0x82d21600

short sq_idx_Lurker_R4_Back;
SCRIPT_SEQUENCE(seq_Lurker_R4_Back, char_script_Lurker, "Lurker_R4_Back", sq_idx_Lurker_R4_Back) SCRIPT_SEQUENCE_INIT(seq_Lurker_R4_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "lrk_r1_hit_b"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R4_Back) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Back, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Back, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_R4_Back, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R4_Back) // FUNCTION: SHH 0x109be590 // FUNCTION: SHH 0x109be5e0 // FUNCTION: SHH 0x109be620 // FUNCTION: SHH 0x109be700 // FUNCTION: SHH 0x109be720 // FUNCTION: SHH 0x109be840 // FUNCTION: SHH 0x109be860 // FUNCTION: SHH 0x109be8a0 // FUNCTION: SHH 0x109be8c0 // FUNCTION: SHH360 0x82d21650 // FUNCTION: SHH360 0x82d1f468 // FUNCTION: SHH360 0x82d1f4a0 // FUNCTION: SHH360 0x82d1c3d8 // FUNCTION: SHH360 0x82d1c3e0 // FUNCTION: SHH360 0x82d1c4d8 // FUNCTION: SHH360 0x82d1c4e0 // FUNCTION: SHH360 0x82d1c530 // FUNCTION: SHH360 0x82d1c538 // FUNCTION: SHH360 0x82d216b8



short sq_idx_Lurker_R1_Back;
SCRIPT_SEQUENCE(seq_Lurker_R1_Back, char_script_Lurker, "Lurker_R1_Back", sq_idx_Lurker_R1_Back) // FUNCTION: SHH 0x109be8f0 // FUNCTION: SHH360 0x82d21708
SCRIPT_SEQUENCE_INIT(seq_Lurker_R1_Back) // FUNCTION: SHH 0x109be940 // FUNCTION: SHH360 0x82d1f590
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_r1_hit_b";
SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R1_Back) // FUNCTION: SHH 0x109be970 // FUNCTION: SHH360 0x82d1f5b8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109beb90 // FUNCTION: SHH360 0x82d1c540
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109bebb0 // FUNCTION: SHH360 0x82d1c548


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109becd0 // FUNCTION: SHH360 0x82d1c648

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bed00 // FUNCTION: SHH360 0x82d1c658

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TFrameRangeCondition condition(0, 11, -1), ) // FUNCTION: SHH 0x109bed40 // FUNCTION: SHH360 0x82d1c6a8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TFrameRangeCondition condition(12, 12, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x109bed60 // FUNCTION: SHH360 0x82d1c6b0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TFrameRangeCondition condition(13, 16, -1), ) // FUNCTION: SHH 0x109bed90 // FUNCTION: SHH360 0x82d1c6c8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TFrameRangeCondition condition(17, 17, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bedb0 // FUNCTION: SHH360 0x82d1c6d0


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Back, char_script_Lurker, TFrameRangeCondition condition(18, -1, -1), ) // FUNCTION: SHH 0x109bee00 // FUNCTION: SHH360 0x82d1c730
SCRIPT_SEQUENCE_TICK(seq_Lurker_R1_Back, char_script_Lurker) // FUNCTION: SHH 0x109bee20 // FUNCTION: SHH360 0x82d1c738
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R1_Back) // FUNCTION: SHH360 0x82d21770




short sq_idx_Lurker_R1_Front;
SCRIPT_SEQUENCE(seq_Lurker_R1_Front, char_script_Lurker, "Lurker_R1_Front", sq_idx_Lurker_R1_Front) // FUNCTION: SHH 0x109bee50 // FUNCTION: SHH360 0x82d217c0
SCRIPT_SEQUENCE_INIT(seq_Lurker_R1_Front) // FUNCTION: SHH 0x109beea0 // FUNCTION: SHH360 0x82d1f7b8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_r1_hit_f";
SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R1_Front) // FUNCTION: SHH 0x109beed0 // FUNCTION: SHH360 0x82d1f7e0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bf050 // FUNCTION: SHH360 0x82d1c740
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109bf070 // FUNCTION: SHH360 0x82d1c748


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109bf190 // FUNCTION: SHH360 0x82d1c848

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bf1c0 // FUNCTION: SHH360 0x82d1c858

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x109bf200 // FUNCTION: SHH360 0x82d1c8a8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TFrameRangeCondition condition(17, 17, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); } else { c.Anim_SetSpeed(0.4f, 0); }) // FUNCTION: SHH 0x109bf220 // FUNCTION: SHH360 0x82d1c8b0




	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Front, char_script_Lurker, TFrameRangeCondition condition(18, -1, -1), ) // FUNCTION: SHH 0x109bf290 // FUNCTION: SHH360 0x82d1c930
SCRIPT_SEQUENCE_TICK(seq_Lurker_R1_Front, char_script_Lurker) // FUNCTION: SHH 0x109bf2b0 // FUNCTION: SHH360 0x82d1c938
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R1_Front) // FUNCTION: SHH360 0x82d21828




short sq_idx_Lurker_R1_Right;
SCRIPT_SEQUENCE(seq_Lurker_R1_Right, char_script_Lurker, "Lurker_R1_Right", sq_idx_Lurker_R1_Right) // FUNCTION: SHH 0x109bf2e0 // FUNCTION: SHH360 0x82d21878
SCRIPT_SEQUENCE_INIT(seq_Lurker_R1_Right) // FUNCTION: SHH 0x109bf330 // FUNCTION: SHH360 0x82d1f950
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_r1_hit_r";
SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R1_Right) // FUNCTION: SHH 0x109bf360 // FUNCTION: SHH360 0x82d1f978
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bf4e0 // FUNCTION: SHH360 0x82d1c940
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109bf500 // FUNCTION: SHH360 0x82d1c948


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109bf620 // FUNCTION: SHH360 0x82d1ca48

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bf650 // FUNCTION: SHH360 0x82d1ca58

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x109bf690 // FUNCTION: SHH360 0x82d1caa8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TFrameRangeCondition condition(17, 17, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bf6b0 // FUNCTION: SHH360 0x82d1cab0


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Right, char_script_Lurker, TFrameRangeCondition condition(18, -1, -1), ) // FUNCTION: SHH 0x109bf700 // FUNCTION: SHH360 0x82d1cb10
SCRIPT_SEQUENCE_TICK(seq_Lurker_R1_Right, char_script_Lurker) // FUNCTION: SHH 0x109bf720 // FUNCTION: SHH360 0x82d1cb18
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R1_Right) // FUNCTION: SHH360 0x82d218e0



short sq_idx_Lurker_R1_Left;
SCRIPT_SEQUENCE(seq_Lurker_R1_Left, char_script_Lurker, "Lurker_R1_Left", sq_idx_Lurker_R1_Left) // FUNCTION: SHH 0x109bf750 // FUNCTION: SHH360 0x82d21930
SCRIPT_SEQUENCE_INIT(seq_Lurker_R1_Left) // FUNCTION: SHH 0x109bf7a0 // FUNCTION: SHH360 0x82d1fae8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "lrk_r1_hit_l";
SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R1_Left) // FUNCTION: SHH 0x109bf7d0 // FUNCTION: SHH360 0x82d1fb10
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bf950 // FUNCTION: SHH360 0x82d1cb20
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109bf970 // FUNCTION: SHH360 0x82d1cb28


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109bfa90 // FUNCTION: SHH360 0x82d1cc28

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109bfac0 // FUNCTION: SHH360 0x82d1cc38

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x109bfb00 // FUNCTION: SHH360 0x82d1cc88
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TFrameRangeCondition condition(17, 17, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bfb20 // FUNCTION: SHH360 0x82d1cc90


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_Left, char_script_Lurker, TFrameRangeCondition condition(18, -1, -1), ) // FUNCTION: SHH 0x109bfb70 // FUNCTION: SHH360 0x82d1ccf0
SCRIPT_SEQUENCE_TICK(seq_Lurker_R1_Left, char_script_Lurker) // FUNCTION: SHH 0x109bfb90 // FUNCTION: SHH360 0x82d1ccf8
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R1_Left) // FUNCTION: SHH360 0x82d21998



short sq_idx_Lurker_R3_Splat;
SCRIPT_SEQUENCE(seq_Lurker_R3_Splat, char_script_Lurker, "Lurker_R3_Splat", sq_idx_Lurker_R3_Splat) // FUNCTION: SHH 0x109bfbc0 // FUNCTION: SHH360 0x82d219e8
SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Splat) // FUNCTION: SHH 0x109bfc10 // FUNCTION: SHH360 0x82d1fc80
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_r3_splat";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Splat) // FUNCTION: SHH 0x109bfc50 // FUNCTION: SHH360 0x82d1fcb8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109bfdd0 // FUNCTION: SHH360 0x82d1cd00
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109bfdf0 // FUNCTION: SHH360 0x82d1cd08


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109bff10 // FUNCTION: SHH360 0x82d1ce08

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109bff40 // FUNCTION: SHH360 0x82d1ce18

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TFrameRangeCondition condition(0, 52, -1), ) // FUNCTION: SHH 0x109bff80 // FUNCTION: SHH360 0x82d1ce70
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TFrameRangeCondition condition(53, 53, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109bffa0 // FUNCTION: SHH360 0x82d1ce78



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Splat, char_script_Lurker, TFrameRangeCondition condition(55, -1, -1), ) // FUNCTION: SHH 0x109bfff0 // FUNCTION: SHH360 0x82d1ced8
SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Splat, char_script_Lurker) // FUNCTION: SHH 0x109c0010 // FUNCTION: SHH360 0x82d1cee0
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Splat) // FUNCTION: SHH360 0x82d21a50




short sq_idx_Lurker_R3_Death_Left;
SCRIPT_SEQUENCE(seq_Lurker_R3_Death_Left, char_script_Lurker, "Lurker_R3_Death_Left", sq_idx_Lurker_R3_Death_Left) // FUNCTION: SHH 0x109c0040 // FUNCTION: SHH360 0x82d21aa0
SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Death_Left) // FUNCTION: SHH 0x109c0090 // FUNCTION: SHH360 0x82d1fe28
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "lrk_r3_hit_l_d";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Death_Left) // FUNCTION: SHH 0x109c00c0 // FUNCTION: SHH360 0x82d1fe50
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Left, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c01a0 // FUNCTION: SHH360 0x82d1cee8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109c01c0 // FUNCTION: SHH360 0x82d1cef0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109c02d0 // FUNCTION: SHH360 0x82d1cfd0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109c02f0 // FUNCTION: SHH360 0x82d1cfe0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Left, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109c0320 // FUNCTION: SHH360 0x82d1cff0
SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Death_Left, char_script_Lurker) // FUNCTION: SHH 0x109c0340 // FUNCTION: SHH360 0x82d1cff8
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Death_Left) // FUNCTION: SHH360 0x82d21b08



short sq_idx_Lurker_R3_Death_Right;
SCRIPT_SEQUENCE(seq_Lurker_R3_Death_Right, char_script_Lurker, "Lurker_R3_Death_Right", sq_idx_Lurker_R3_Death_Right) // FUNCTION: SHH 0x109c0370 // FUNCTION: SHH360 0x82d21b58
SCRIPT_SEQUENCE_INIT(seq_Lurker_R3_Death_Right) // FUNCTION: SHH 0x109c03c0 // FUNCTION: SHH360 0x82d1ff40
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "lrk_r3_hit_r_d";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R3_Death_Right) // FUNCTION: SHH 0x109c03f0 // FUNCTION: SHH360 0x82d1ff68
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Right, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c04d0 // FUNCTION: SHH360 0x82d1d000
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109c04f0 // FUNCTION: SHH360 0x82d1d008

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109c0600 // FUNCTION: SHH360 0x82d1d0e8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109c0620 // FUNCTION: SHH360 0x82d1d0f8

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R3_Death_Right, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109c0650 // FUNCTION: SHH360 0x82d1d108
SCRIPT_SEQUENCE_TICK(seq_Lurker_R3_Death_Right, char_script_Lurker) // FUNCTION: SHH 0x109c0670 // FUNCTION: SHH360 0x82d1d110
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R3_Death_Right) // FUNCTION: SHH360 0x82d21bc0





short sq_idx_Lurker_R4_Left;
SCRIPT_SEQUENCE(seq_Lurker_R4_Left, char_script_Lurker, "Lurker_R4_Left", sq_idx_Lurker_R4_Left) // FUNCTION: SHH 0x109c06a0 // FUNCTION: SHH360 0x82d21c10
SCRIPT_SEQUENCE_INIT(seq_Lurker_R4_Left) // FUNCTION: SHH 0x109c06f0 // FUNCTION: SHH360 0x82d20058
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_r4_hit_l";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R4_Left) // FUNCTION: SHH 0x109c0730 // FUNCTION: SHH360 0x82d20090
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c0a00 // FUNCTION: SHH360 0x82d1d118
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109c0a20 // FUNCTION: SHH360 0x82d1d120



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109c0b60 // FUNCTION: SHH360 0x82d1d248
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109c0ba0 // FUNCTION: SHH360 0x82d1d290

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(0, 3, -1), ) // FUNCTION: SHH 0x109c0be0 // FUNCTION: SHH360 0x82d1d2e8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(4, 4, 0), c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERLEAP"), false);) // FUNCTION: SHH 0x109c0c00 // FUNCTION: SHH360 0x82d1d2f0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(5, 22, -1), ) // FUNCTION: SHH 0x109c0c80 // FUNCTION: SHH360 0x82d1d358
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(23, 23, 0), c.LurkerSplashEffect(TString("centerFoot"), TString("IDS_FX_LURKERLEAP"), false);) // FUNCTION: SHH 0x109c0ca0 // FUNCTION: SHH360 0x82d1d360

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(24, 69, -1), ) // FUNCTION: SHH 0x109c0d20 // FUNCTION: SHH360 0x82d1d3c8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(70, 70, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109c0d40 // FUNCTION: SHH360 0x82d1d3d0



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Left, char_script_Lurker, TFrameRangeCondition condition(71, -1, -1), ) // FUNCTION: SHH 0x109c0d90 // FUNCTION: SHH360 0x82d1d430
SCRIPT_SEQUENCE_TICK(seq_Lurker_R4_Left, char_script_Lurker) // FUNCTION: SHH 0x109c0db0 // FUNCTION: SHH360 0x82d1d438
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R4_Left) // FUNCTION: SHH360 0x82d21c78



short sq_idx_Lurker_R4_Right;
SCRIPT_SEQUENCE(seq_Lurker_R4_Right, char_script_Lurker, "Lurker_R4_Right", sq_idx_Lurker_R4_Right) // FUNCTION: SHH 0x109c0de0 // FUNCTION: SHH360 0x82d21cc8
SCRIPT_SEQUENCE_INIT(seq_Lurker_R4_Right) // FUNCTION: SHH 0x109c0e30 // FUNCTION: SHH360 0x82d20328
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_r4_hit_r";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R4_Right) // FUNCTION: SHH 0x109c0e70 // FUNCTION: SHH360 0x82d20360
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c1140 // FUNCTION: SHH360 0x82d1d440
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109c1160 // FUNCTION: SHH360 0x82d1d448



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109c12a0 // FUNCTION: SHH360 0x82d1d570
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109c12e0 // FUNCTION: SHH360 0x82d1d5b8

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(0, 3, -1), ) // FUNCTION: SHH 0x109c1320 // FUNCTION: SHH360 0x82d1d610
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(4, 4, 0), c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERLEAP"), false);) // FUNCTION: SHH 0x109c1340 // FUNCTION: SHH360 0x82d1d618

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(5, 22, -1), ) // FUNCTION: SHH 0x109c13c0 // FUNCTION: SHH360 0x82d1d680
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(23, 23, 0), c.LurkerSplashEffect(TString("centerFoot"), TString("IDS_FX_LURKERLEAP"), false);) // FUNCTION: SHH 0x109c13e0 // FUNCTION: SHH360 0x82d1d688

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(24, 69, -1), ) // FUNCTION: SHH 0x109c1460 // FUNCTION: SHH360 0x82d1d6f0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(70, 70, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109c1480 // FUNCTION: SHH360 0x82d1d6f8



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Right, char_script_Lurker, TFrameRangeCondition condition(71, -1, -1), ) // FUNCTION: SHH 0x109c14d0 // FUNCTION: SHH360 0x82d1d758
SCRIPT_SEQUENCE_TICK(seq_Lurker_R4_Right, char_script_Lurker) // FUNCTION: SHH 0x109c14f0 // FUNCTION: SHH360 0x82d1d760
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R4_Right) // FUNCTION: SHH360 0x82d21d30



short sq_idx_Lurker_R1_FaceDown;
SCRIPT_SEQUENCE(seq_Lurker_R1_FaceDown, char_script_Lurker, "Lurker_R1_FaceDown", sq_idx_Lurker_R1_FaceDown) // FUNCTION: SHH 0x109c1520 // FUNCTION: SHH360 0x82d21d80
SCRIPT_SEQUENCE_INIT(seq_Lurker_R1_FaceDown) // FUNCTION: SHH 0x109c1570 // FUNCTION: SHH360 0x82d205f8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "lrk_r1_idled";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R1_FaceDown) // FUNCTION: SHH 0x109c15b0 // FUNCTION: SHH360 0x82d20630
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c1730 // FUNCTION: SHH360 0x82d1d768
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109c1750 // FUNCTION: SHH360 0x82d1d770



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109c1890 // FUNCTION: SHH360 0x82d1d898
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront_Recovery, 0, 10, false);) // FUNCTION: SHH 0x109c18d0 // FUNCTION: SHH360 0x82d1d8e0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x109c1910 // FUNCTION: SHH360 0x82d1d938
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TFrameRangeCondition condition(43, 43, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109c1930 // FUNCTION: SHH360 0x82d1d940



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R1_FaceDown, char_script_Lurker, TFrameRangeCondition condition(44, -1, -1), ) // FUNCTION: SHH 0x109c1980 // FUNCTION: SHH360 0x82d1d9a0
SCRIPT_SEQUENCE_TICK(seq_Lurker_R1_FaceDown, char_script_Lurker) // FUNCTION: SHH 0x109c19a0 // FUNCTION: SHH360 0x82d1d9a8
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R1_FaceDown) // FUNCTION: SHH360 0x82d21de8




short sq_idx_Lurker_R4_Front;
SCRIPT_SEQUENCE(seq_Lurker_R4_Front, char_script_Lurker, "Lurker_R4_Front", sq_idx_Lurker_R4_Front) // FUNCTION: SHH 0x109c19d0 // FUNCTION: SHH360 0x82d21e38
SCRIPT_SEQUENCE_INIT(seq_Lurker_R4_Front) // FUNCTION: SHH 0x109c1a20 // FUNCTION: SHH360 0x82d207a0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_r3_hit_f_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R4_Front) // FUNCTION: SHH 0x109c1a60 // FUNCTION: SHH360 0x82d207d8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c1be0 // FUNCTION: SHH360 0x82d1d9b0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109c1c00 // FUNCTION: SHH360 0x82d1d9b8



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109c1d40 // FUNCTION: SHH360 0x82d1dae0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109c1d80 // FUNCTION: SHH360 0x82d1db28

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TFrameRangeCondition condition(0, 74, -1), ) // FUNCTION: SHH 0x109c1dc0 // FUNCTION: SHH360 0x82d1db80
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TFrameRangeCondition condition(75, 75, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109c1de0 // FUNCTION: SHH360 0x82d1db88



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_Front, char_script_Lurker, TFrameRangeCondition condition(76, -1, -1), ) // FUNCTION: SHH 0x109c1e30 // FUNCTION: SHH360 0x82d1dbe8
SCRIPT_SEQUENCE_TICK(seq_Lurker_R4_Front, char_script_Lurker) // FUNCTION: SHH 0x109c1e50 // FUNCTION: SHH360 0x82d1dbf0
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R4_Front) // FUNCTION: SHH360 0x82d21ea0



short sq_idx_Saw_HeavyEnder_Lurker_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker, "Saw_HeavyEnder_Lurker_GR", sq_idx_Saw_HeavyEnder_Lurker_GR) // FUNCTION: SHH 0x109c1e80 // FUNCTION: SHH360 0x82d21ef0

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Lurker_GR) // FUNCTION: SHH 0x109c1ed0 // FUNCTION: SHH360 0x82d20948
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_lrk_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Lurker_GR) // FUNCTION: SHH 0x109c1f20 // FUNCTION: SHH360 0x82d20988
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c2000 // FUNCTION: SHH360 0x82d1dbf8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine2")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine2")); }) // FUNCTION: SHH 0x109c2020 // FUNCTION: SHH360 0x82d1dc00








	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine2")); c.Damage(999.0f, 0);) // FUNCTION: SHH 0x109c22a0 // FUNCTION: SHH360 0x82d1ddd8



	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109c23a0 // FUNCTION: SHH360 0x82d1de80


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109c23d0 // FUNCTION: SHH360 0x82d1de90
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Lurker_GR, char_script_Lurker) // FUNCTION: SHH 0x109c23f0 // FUNCTION: SHH360 0x82d1de98

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Lurker_GR) // FUNCTION: SHH360 0x82d21f58



short sq_idx_Lurker_R4_ElectricFence;
SCRIPT_SEQUENCE(seq_Lurker_R4_ElectricFence, char_script_Lurker, "Lurker_R4_ElectricFence", sq_idx_Lurker_R4_ElectricFence) // FUNCTION: SHH 0x109c2420 // FUNCTION: SHH360 0x82d21fa8
SCRIPT_SEQUENCE_INIT(seq_Lurker_R4_ElectricFence) // FUNCTION: SHH 0x109c2470 // FUNCTION: SHH360 0x82d20a78
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "lrk_r3_hit_f_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_R4_ElectricFence) // FUNCTION: SHH 0x109c24b0 // FUNCTION: SHH360 0x82d20ab0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109c26d0 // FUNCTION: SHH360 0x82d1dea0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDoNotSetDeathAnimation = true; c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109c26f0 // FUNCTION: SHH360 0x82d1dea8



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109c2830 // FUNCTION: SHH360 0x82d1dfd0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (!c.LurkerFakeDeath()) c.Blend(sq_idx_Lurker_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109c2870 // FUNCTION: SHH360 0x82d1e018

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x109c28b0 // FUNCTION: SHH360 0x82d1e070
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TFrameRangeCondition condition(1, 1, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("ElectricFence"), TIDStringLiteral("bind_spine4"));) // FUNCTION: SHH 0x109c28d0 // FUNCTION: SHH360 0x82d1e078

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TFrameRangeCondition condition(2, 74, -1), ) // FUNCTION: SHH 0x109c29c0 // FUNCTION: SHH360 0x82d1e108
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TFrameRangeCondition condition(75, 75, 0), c.bDoNotSetDeathAnimation = false; if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(c.sDeath, 0, 10, false); }) // FUNCTION: SHH 0x109c29e0 // FUNCTION: SHH360 0x82d1e110



	SCRIPT_SEQUENCE_EVENT(seq_Lurker_R4_ElectricFence, char_script_Lurker, TFrameRangeCondition condition(76, -1, -1), ) // FUNCTION: SHH 0x109c2a30 // FUNCTION: SHH360 0x82d1e170
SCRIPT_SEQUENCE_TICK(seq_Lurker_R4_ElectricFence, char_script_Lurker) // FUNCTION: SHH 0x109c2a50 // FUNCTION: SHH360 0x82d1e178
SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_R4_ElectricFence) // FUNCTION: SHH360 0x82d22010

// FUNCTION: SHH360 0x831b9bb0 static ??__Eseq_Lurker_OnFront_inst@seq_Lurker_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9c28 static ??__Eseq_Lurker_OnFront_Recovery_inst@seq_Lurker_OnFront_Recovery_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9ca0 static ??__Eseq_Lurker_OnFront_Recovery2_inst@seq_Lurker_OnFront_Recovery2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9d18 static ??__Eseq_Lurker_FakeDeath_Raised_inst@seq_Lurker_FakeDeath_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9d90 static ??__Eseq_Lurker_FakeDeath_Low_inst@seq_Lurker_FakeDeath_Low_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9e08 static ??__Eseq_Lurker_Death_Low_inst@seq_Lurker_Death_Low_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9e80 static ??__Eseq_Lurker_Death_Raised_inst@seq_Lurker_Death_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9ef8 static ??__Eseq_Lurker_Projectile_Decap_inst@seq_Lurker_Projectile_Decap_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9f70 static ??__Eseq_Lurker_Throat_Slice_inst@seq_Lurker_Throat_Slice_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9fe8 static ??__Eseq_Lurker_Throat_Sliced_Standing_inst@seq_Lurker_Throat_Sliced_Standing_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba060 static ??__Eseq_Lurker_R3_Back_inst@seq_Lurker_R3_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba0d8 static ??__Eseq_Lurker_R3_Front_inst@seq_Lurker_R3_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba150 static ??__Eseq_Lurker_R3_Left_inst@seq_Lurker_R3_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba1c8 static ??__Eseq_Lurker_R3_Right_inst@seq_Lurker_R3_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba240 static ??__Eseq_Lurker_R4_Back_inst@seq_Lurker_R4_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba2b8 static ??__Eseq_Lurker_R1_Back_inst@seq_Lurker_R1_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba330 static ??__Eseq_Lurker_R1_Front_inst@seq_Lurker_R1_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba3a8 static ??__Eseq_Lurker_R1_Right_inst@seq_Lurker_R1_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba420 static ??__Eseq_Lurker_R1_Left_inst@seq_Lurker_R1_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba498 static ??__Eseq_Lurker_R3_Splat_inst@seq_Lurker_R3_Splat_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba510 static ??__Eseq_Lurker_R3_Death_Left_inst@seq_Lurker_R3_Death_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba588 static ??__Eseq_Lurker_R3_Death_Right_inst@seq_Lurker_R3_Death_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba600 static ??__Eseq_Lurker_R4_Left_inst@seq_Lurker_R4_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba678 static ??__Eseq_Lurker_R4_Right_inst@seq_Lurker_R4_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba6f0 static ??__Eseq_Lurker_R1_FaceDown_inst@seq_Lurker_R1_FaceDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba768 static ??__Eseq_Lurker_R4_Front_inst@seq_Lurker_R4_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba7e0 static ??__Eseq_Saw_HeavyEnder_Lurker_GR_inst@seq_Saw_HeavyEnder_Lurker_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba858 static ??__Eseq_Lurker_R4_ElectricFence_inst@seq_Lurker_R4_ElectricFence_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4bb0 static ??__Fseq_Lurker_OnFront_inst@seq_Lurker_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4c08 static ??__Fseq_Lurker_OnFront_Recovery_inst@seq_Lurker_OnFront_Recovery_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4c60 static ??__Fseq_Lurker_OnFront_Recovery2_inst@seq_Lurker_OnFront_Recovery2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4cb8 static ??__Fseq_Lurker_FakeDeath_Raised_inst@seq_Lurker_FakeDeath_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4d10 static ??__Fseq_Lurker_FakeDeath_Low_inst@seq_Lurker_FakeDeath_Low_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4d68 static ??__Fseq_Lurker_Death_Low_inst@seq_Lurker_Death_Low_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4dc0 static ??__Fseq_Lurker_Death_Raised_inst@seq_Lurker_Death_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4e18 static ??__Fseq_Lurker_Projectile_Decap_inst@seq_Lurker_Projectile_Decap_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4e70 static ??__Fseq_Lurker_Throat_Slice_inst@seq_Lurker_Throat_Slice_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4ec8 static ??__Fseq_Lurker_Throat_Sliced_Standing_inst@seq_Lurker_Throat_Sliced_Standing_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4f20 static ??__Fseq_Lurker_R3_Back_inst@seq_Lurker_R3_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4f78 static ??__Fseq_Lurker_R3_Front_inst@seq_Lurker_R3_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4fd0 static ??__Fseq_Lurker_R3_Left_inst@seq_Lurker_R3_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5028 static ??__Fseq_Lurker_R3_Right_inst@seq_Lurker_R3_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5080 static ??__Fseq_Lurker_R4_Back_inst@seq_Lurker_R4_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f50d8 static ??__Fseq_Lurker_R1_Back_inst@seq_Lurker_R1_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5130 static ??__Fseq_Lurker_R1_Front_inst@seq_Lurker_R1_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5188 static ??__Fseq_Lurker_R1_Right_inst@seq_Lurker_R1_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f51e0 static ??__Fseq_Lurker_R1_Left_inst@seq_Lurker_R1_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5238 static ??__Fseq_Lurker_R3_Splat_inst@seq_Lurker_R3_Splat_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5290 static ??__Fseq_Lurker_R3_Death_Left_inst@seq_Lurker_R3_Death_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f52e8 static ??__Fseq_Lurker_R3_Death_Right_inst@seq_Lurker_R3_Death_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5340 static ??__Fseq_Lurker_R4_Left_inst@seq_Lurker_R4_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5398 static ??__Fseq_Lurker_R4_Right_inst@seq_Lurker_R4_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f53f0 static ??__Fseq_Lurker_R1_FaceDown_inst@seq_Lurker_R1_FaceDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5448 static ??__Fseq_Lurker_R4_Front_inst@seq_Lurker_R4_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f54a0 static ??__Fseq_Saw_HeavyEnder_Lurker_GR_inst@seq_Saw_HeavyEnder_Lurker_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f54f8 static ??__Fseq_Lurker_R4_ElectricFence_inst@seq_Lurker_R4_ElectricFence_namespace@@YAXXZ
