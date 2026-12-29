// SHV_BloodBoss_SeqNavigation.cpp
#include "SHV_BloodBossCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "GO.h"











short sq_idx_BloodBoss_Bi_Idle;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_Idle, char_script_BloodBoss, "BloodBoss_Bi_Idle", sq_idx_BloodBoss_Bi_Idle) // FUNCTION: SHH 0x10950f70 // FUNCTION: SHH360 0x82cd17a8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_Idle) // FUNCTION: SHH 0x10950fc0 // FUNCTION: SHH360 0x82ccddb8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_Biped_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_Idle) // FUNCTION: SHH 0x10950ff0 // FUNCTION: SHH360 0x82ccdde0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Idle, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10951070 // FUNCTION: SHH360 0x82cccef8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Idle, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10951090 // FUNCTION: SHH360 0x82cccf00
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_Idle, char_script_BloodBoss) // FUNCTION: SHH 0x109510b0 // FUNCTION: SHH360 0x82cccf08

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_Idle) // FUNCTION: SHH360 0x82cd0110

short sq_idx_BloodBoss_Bi_TurnL90;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TurnL90, char_script_BloodBoss, "BloodBoss_Bi_TurnL90", sq_idx_BloodBoss_Bi_TurnL90) // FUNCTION: SHH 0x109510e0 // FUNCTION: SHH360 0x82cd0160

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TurnL90) // FUNCTION: SHH 0x10951130 // FUNCTION: SHH360 0x82ccde88
	m_defaultCategory.Set(_sqcat_notmoving);


	m_animName = "BB_Biped_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TurnL90) // FUNCTION: SHH 0x10951160 // FUNCTION: SHH360 0x82ccdea8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL90, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10951220 // FUNCTION: SHH360 0x82cccf10
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL90, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed * 1.2f; c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH360 0x82cccf18
#else
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL90, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10951240
#endif
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL90, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109512a0 // FUNCTION: SHH360 0x82cccf68


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL90, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109512d0 // FUNCTION: SHH360 0x82cccf78
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TurnL90, char_script_BloodBoss) // FUNCTION: SHH 0x109512f0 // FUNCTION: SHH360 0x82cccf80

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TurnL90) // FUNCTION: SHH360 0x82cd01c8

short sq_idx_BloodBoss_Bi_TurnR90;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TurnR90, char_script_BloodBoss, "BloodBoss_Bi_TurnR90", sq_idx_BloodBoss_Bi_TurnR90) // FUNCTION: SHH 0x10951320 // FUNCTION: SHH360 0x82cd0218

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TurnR90) // FUNCTION: SHH 0x10951370 // FUNCTION: SHH360 0x82ccdf80
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "BB_Biped_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TurnR90) // FUNCTION: SHH 0x109513a0 // FUNCTION: SHH360 0x82ccdfa0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR90, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10951460 // FUNCTION: SHH360 0x82cccf88
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR90, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed * 1.2f; c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH360 0x82cccf90
#else
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR90, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10951480
#endif
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR90, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109514e0 // FUNCTION: SHH360 0x82cccfe0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR90, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10951510 // FUNCTION: SHH360 0x82cccff0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TurnR90, char_script_BloodBoss) // FUNCTION: SHH 0x10951530 // FUNCTION: SHH360 0x82cccff8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TurnR90) // FUNCTION: SHH360 0x82cd0280

short sq_idx_BloodBoss_Bi_TurnL180;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, "BloodBoss_Bi_TurnL180", sq_idx_BloodBoss_Bi_TurnL180) // FUNCTION: SHH 0x10951560 // FUNCTION: SHH360 0x82cd02d0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TurnL180) // FUNCTION: SHH 0x109515b0 // FUNCTION: SHH360 0x82cce078
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "BB_Biped_Turn180_L";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TurnL180) // FUNCTION: SHH 0x109515e0 // FUNCTION: SHH360 0x82cce098
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10951740 // FUNCTION: SHH360 0x82ccd000
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed * 1.2f; c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH360 0x82ccd008
#else
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10951760
#endif
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109517c0 // FUNCTION: SHH360 0x82ccd058


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x109517f0 // FUNCTION: SHH360 0x82ccd068
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, TFrameRangeCondition condition(49, 49, 0), int iRand = c.giRandom(0, 1); if (iRand != 0) { if (iRand != 0) { c.SoundPlay(c.sfxBipedTurn1, 1.0f); } else { c.SoundPlay(c.sfxBipedTurn2, 1.0f); } }) // FUNCTION: SHH 0x10951810 // FUNCTION: SHH360 0x82ccd070












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss, TFrameRangeCondition condition(50, -1, -1), ) // FUNCTION: SHH 0x10951880 // FUNCTION: SHH360 0x82ccd0c8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TurnL180, char_script_BloodBoss) // FUNCTION: SHH 0x109518a0 // FUNCTION: SHH360 0x82ccd0d0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TurnL180) // FUNCTION: SHH360 0x82cd0338

short sq_idx_BloodBoss_Bi_TurnR180;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, "BloodBoss_Bi_TurnR180", sq_idx_BloodBoss_Bi_TurnR180) // FUNCTION: SHH 0x109518d0 // FUNCTION: SHH360 0x82cd0388

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TurnR180) // FUNCTION: SHH 0x10951920 // FUNCTION: SHH360 0x82cce1f0
	m_defaultCategory.Set(_sqcat_notmoving);
	m_animName = "BB_Biped_Turn180_R";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TurnR180) // FUNCTION: SHH 0x10951950 // FUNCTION: SHH360 0x82cce210
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10951ab0 // FUNCTION: SHH360 0x82ccd0d8
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed * 1.2f; c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH360 0x82ccd0e0
#else
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10951ad0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10951b30 // FUNCTION: SHH360 0x82ccd130


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10951b60 // FUNCTION: SHH360 0x82ccd140
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, TFrameRangeCondition condition(49, 49, 0), int iRand = c.giRandom(0, 1); if (iRand != 0) { if (iRand != 0) { c.SoundPlay(c.sfxBipedTurn1, 1.0f); } else { c.SoundPlay(c.sfxBipedTurn2, 1.0f); } }) // FUNCTION: SHH 0x10951b80 // FUNCTION: SHH360 0x82ccd148












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss, TFrameRangeCondition condition(50, -1, -1), ) // FUNCTION: SHH 0x10951bf0 // FUNCTION: SHH360 0x82ccd1a0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TurnR180, char_script_BloodBoss) // FUNCTION: SHH 0x10951c10 // FUNCTION: SHH360 0x82ccd1a8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TurnR180) // FUNCTION: SHH360 0x82cd03f0

short sq_idx_BloodBoss_Bi_IdleToWalk_L;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, "BloodBoss_Bi_IdleToWalk_L", sq_idx_BloodBoss_Bi_IdleToWalk_L) // FUNCTION: SHH 0x10951c40 // FUNCTION: SHH360 0x82cd0440

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_IdleToWalk_L) // FUNCTION: SHH 0x10951c90 // FUNCTION: SHH360 0x82cce368
	m_defaultCategory.Set(_sqcat_idletrans);
	m_defaultCategory.Set(_sqcat_walk);
	m_animName = "BB_Biped_Idle_TransToWalk_L";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_IdleToWalk_L) // FUNCTION: SHH 0x10951cc0 // FUNCTION: SHH360 0x82cce390
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10951e20 // FUNCTION: SHH360 0x82ccd1b0
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed * 1.2f; c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH360 0x82ccd1b8
#else
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10951e40
#endif
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Walk, 0, 3, true);) // FUNCTION: SHH 0x10951ea0 // FUNCTION: SHH360 0x82ccd208


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, TFrameRangeCondition condition(0, 77, -1), ) // FUNCTION: SHH 0x10951ed0 // FUNCTION: SHH360 0x82ccd220
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, TFrameRangeCondition condition(78, 78, 0), int iRand = c.giRandom(0, 1); if (iRand != 0) { if (iRand != 0) { c.SoundPlay(c.sfxBipedIdleToWalk1, 1.0f); } else { c.SoundPlay(c.sfxBipedIdleToWalk2, 1.0f); } }) // FUNCTION: SHH 0x10951ef0 // FUNCTION: SHH360 0x82ccd228












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss, TFrameRangeCondition condition(79, -1, -1), ) // FUNCTION: SHH 0x10951f60 // FUNCTION: SHH360 0x82ccd280
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_IdleToWalk_L, char_script_BloodBoss) // FUNCTION: SHH 0x10951f80 // FUNCTION: SHH360 0x82ccd288

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_IdleToWalk_L) // FUNCTION: SHH360 0x82cd04a8

short sq_idx_BloodBoss_Bi_IdleToWalk_R;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, "BloodBoss_Bi_IdleToWalk_R", sq_idx_BloodBoss_Bi_IdleToWalk_R) // FUNCTION: SHH 0x10951fb0 // FUNCTION: SHH360 0x82cd04f8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_IdleToWalk_R) // FUNCTION: SHH 0x10952000 // FUNCTION: SHH360 0x82cce4e8
	m_defaultCategory.Set(_sqcat_idletrans);
	m_defaultCategory.Set(_sqcat_walk);
	m_animName = "BB_Biped_Idle_TransToWalk_R";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_IdleToWalk_R) // FUNCTION: SHH 0x10952030 // FUNCTION: SHH360 0x82cce510
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952190 // FUNCTION: SHH360 0x82ccd290
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed * 1.2f; c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH360 0x82ccd298
#else
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x109521b0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Walk, 102, 3, true);) // FUNCTION: SHH 0x10952210 // FUNCTION: SHH360 0x82ccd2e8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, TFrameRangeCondition condition(0, 77, -1), ) // FUNCTION: SHH 0x10952240 // FUNCTION: SHH360 0x82ccd300
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, TFrameRangeCondition condition(78, 78, 0), int iRand = c.giRandom(0, 1); if (iRand != 0) { if (iRand != 0) { c.SoundPlay(c.sfxBipedIdleToWalk1, 1.0f); } else { c.SoundPlay(c.sfxBipedIdleToWalk2, 1.0f); } }) // FUNCTION: SHH 0x10952260 // FUNCTION: SHH360 0x82ccd308












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss, TFrameRangeCondition condition(79, -1, -1), ) // FUNCTION: SHH 0x109522d0 // FUNCTION: SHH360 0x82ccd360
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_IdleToWalk_R, char_script_BloodBoss) // FUNCTION: SHH 0x109522f0 // FUNCTION: SHH360 0x82ccd368

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_IdleToWalk_R) // FUNCTION: SHH360 0x82cd0560

short sq_idx_BloodBoss_Bi_WalkF;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_WalkF, char_script_BloodBoss, "BloodBoss_Bi_WalkF", sq_idx_BloodBoss_Bi_WalkF) // FUNCTION: SHH 0x10952320 // FUNCTION: SHH360 0x82cd05b0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_WalkF) // FUNCTION: SHH 0x10952370 // FUNCTION: SHH360 0x82cce668
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "BB_Biped_Walk";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_WalkF) // FUNCTION: SHH 0x109523a0 // FUNCTION: SHH360 0x82cce690
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_WalkF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952440 // FUNCTION: SHH360 0x82ccd370
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_WalkF, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed * 1.2f; c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH360 0x82ccd378
#else
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_WalkF, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed + (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10952460
#endif
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_WalkF, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109524c0 // FUNCTION: SHH360 0x82ccd3c8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_WalkF, char_script_BloodBoss) // FUNCTION: SHH 0x109524e0 // FUNCTION: SHH360 0x82ccd3d0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_WalkF) // FUNCTION: SHH360 0x82cd0618




short sq_idx_BloodBoss_Quad_Idle;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Idle, char_script_BloodBoss, "BloodBoss_Quad_Idle", sq_idx_BloodBoss_Quad_Idle) // FUNCTION: SHH 0x10952510 // FUNCTION: SHH360 0x82cd0668

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Idle) // FUNCTION: SHH 0x10952560 // FUNCTION: SHH360 0x82cce750
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_Quad_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Idle) // FUNCTION: SHH 0x109525a0 // FUNCTION: SHH360 0x82cce788
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Idle, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952620 // FUNCTION: SHH360 0x82ccd3d8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Idle, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10952640 // FUNCTION: SHH360 0x82ccd3e0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Idle, char_script_BloodBoss) // FUNCTION: SHH 0x10952660 // FUNCTION: SHH360 0x82ccd3e8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Idle) // FUNCTION: SHH360 0x82cd06d0

short sq_idx_BloodBoss_Quad_Turn180;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Turn180, char_script_BloodBoss, "BloodBoss_Quad_Turn180", sq_idx_BloodBoss_Quad_Turn180) // FUNCTION: SHH 0x10952690 // FUNCTION: SHH360 0x82cd0720

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Turn180) // FUNCTION: SHH 0x109526e0 // FUNCTION: SHH360 0x82cce830
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_notmoving);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Turn180";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Turn180) // FUNCTION: SHH 0x10952720 // FUNCTION: SHH360 0x82cce868
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Turn180, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109527c0 // FUNCTION: SHH360 0x82ccd3f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Turn180, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), int i = c.giRandom(0, 2); switch (i) { case 0: c.Blend(sq_idx_BloodBoss_Quad_TauntOne, 0, 5, false); break; case 1: c.Blend(sq_idx_BloodBoss_Quad_TauntTwo, 0, 5, false); break; case 2: c.Blend(sq_idx_BloodBoss_Quad_TauntThree, 0, 5, false); break; }) // FUNCTION: SHH 0x109527e0 // FUNCTION: SHH360 0x82ccd3f8

















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Turn180, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10952870 // FUNCTION: SHH360 0x82ccd478
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Turn180, char_script_BloodBoss) // FUNCTION: SHH 0x10952890 // FUNCTION: SHH360 0x82ccd480
	if (c.GetSequenceTick(0) > 25)
	{
		TVector vFacing;
		c.AI_GetFacingToTarget(vFacing);
		c.Rotate_TowardsFacing(vFacing, 400.0f, false, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Turn180) // FUNCTION: SHH360 0x82cd0788

short sq_idx_BloodBoss_Quad_StrafeL;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StrafeL, char_script_BloodBoss, "BloodBoss_Quad_StrafeL", sq_idx_BloodBoss_Quad_StrafeL) // FUNCTION: SHH 0x10952910 // FUNCTION: SHH360 0x82cd07d8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StrafeL) // FUNCTION: SHH 0x10952960 // FUNCTION: SHH360 0x82cce928
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "BB_Quad_StrafeL";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StrafeL) // FUNCTION: SHH 0x10952990 // FUNCTION: SHH360 0x82cce950
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeL, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952a30 // FUNCTION: SHH360 0x82ccd4f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeL, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_StrafeL_Alt, 0, 10, false);) // FUNCTION: SHH 0x10952a50 // FUNCTION: SHH360 0x82ccd4f8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeL, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10952a80 // FUNCTION: SHH360 0x82ccd518
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StrafeL, char_script_BloodBoss) // FUNCTION: SHH 0x10952aa0 // FUNCTION: SHH360 0x82ccd520

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StrafeL) // FUNCTION: SHH360 0x82cd0840

short sq_idx_BloodBoss_Quad_StrafeR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StrafeR, char_script_BloodBoss, "BloodBoss_Quad_StrafeR", sq_idx_BloodBoss_Quad_StrafeR) // FUNCTION: SHH 0x10952ad0 // FUNCTION: SHH360 0x82cd0890

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StrafeR) // FUNCTION: SHH 0x10952b20 // FUNCTION: SHH360 0x82ccea10
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "BB_Quad_StrafeR";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StrafeR) // FUNCTION: SHH 0x10952b50 // FUNCTION: SHH360 0x82ccea38
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952bf0 // FUNCTION: SHH360 0x82ccd528
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_StrafeR_Alt, 0, 10, false);) // FUNCTION: SHH 0x10952c10 // FUNCTION: SHH360 0x82ccd530


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeR, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10952c40 // FUNCTION: SHH360 0x82ccd550
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StrafeR, char_script_BloodBoss) // FUNCTION: SHH 0x10952c60 // FUNCTION: SHH360 0x82ccd558

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StrafeR) // FUNCTION: SHH360 0x82cd08f8

short sq_idx_BloodBoss_Quad_StrafeL_Alt;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StrafeL_Alt, char_script_BloodBoss, "BloodBoss_Quad_StrafeL_Alt", sq_idx_BloodBoss_Quad_StrafeL_Alt) // FUNCTION: SHH 0x10952c90 // FUNCTION: SHH360 0x82cd0948

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StrafeL_Alt) // FUNCTION: SHH 0x10952ce0 // FUNCTION: SHH360 0x82cceaf8
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "BB_Quad_StrafeL_Alt";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StrafeL_Alt) // FUNCTION: SHH 0x10952d10 // FUNCTION: SHH360 0x82cceb20
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeL_Alt, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952db0 // FUNCTION: SHH360 0x82ccd560
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeL_Alt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_StrafeL, 0, 10, false);) // FUNCTION: SHH 0x10952dd0 // FUNCTION: SHH360 0x82ccd568


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeL_Alt, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10952e00 // FUNCTION: SHH360 0x82ccd588
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StrafeL_Alt, char_script_BloodBoss) // FUNCTION: SHH 0x10952e20 // FUNCTION: SHH360 0x82ccd590

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StrafeL_Alt) // FUNCTION: SHH360 0x82cd09b0

short sq_idx_BloodBoss_Quad_StrafeR_Alt;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StrafeR_Alt, char_script_BloodBoss, "BloodBoss_Quad_StrafeR_Alt", sq_idx_BloodBoss_Quad_StrafeR_Alt) // FUNCTION: SHH 0x10952e50 // FUNCTION: SHH360 0x82cd0a00

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StrafeR_Alt) // FUNCTION: SHH 0x10952ea0 // FUNCTION: SHH360 0x82ccebe0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);

	m_animName = "BB_Quad_StrafeR_Alt";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StrafeR_Alt) // FUNCTION: SHH 0x10952ed0 // FUNCTION: SHH360 0x82ccec08
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeR_Alt, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10952f70 // FUNCTION: SHH360 0x82ccd598
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeR_Alt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_StrafeR, 0, 10, false);) // FUNCTION: SHH 0x10952f90 // FUNCTION: SHH360 0x82ccd5a0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeR_Alt, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10952fc0 // FUNCTION: SHH360 0x82ccd5c0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StrafeR_Alt, char_script_BloodBoss) // FUNCTION: SHH 0x10952fe0 // FUNCTION: SHH360 0x82ccd5c8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StrafeR_Alt) // FUNCTION: SHH360 0x82cd0a68

short sq_idx_BloodBoss_Quad_StrafeHopL;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StrafeHopL, char_script_BloodBoss, "BloodBoss_Quad_StrafeHopL", sq_idx_BloodBoss_Quad_StrafeHopL) // FUNCTION: SHH 0x10953010 // FUNCTION: SHH360 0x82cd0ab8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StrafeHopL) // FUNCTION: SHH 0x10953060 // FUNCTION: SHH360 0x82ccecc8
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_Quad_StrafeL_Hop";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StrafeHopL) // FUNCTION: SHH 0x109530b0 // FUNCTION: SHH360 0x82cced08
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeHopL, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953130 // FUNCTION: SHH360 0x82ccd5d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeHopL, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953150 // FUNCTION: SHH360 0x82ccd5d8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StrafeHopL, char_script_BloodBoss) // FUNCTION: SHH 0x10953170 // FUNCTION: SHH360 0x82ccd5e0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StrafeHopL) // FUNCTION: SHH360 0x82cd0b20

short sq_idx_BloodBoss_Quad_StrafeHopR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StrafeHopR, char_script_BloodBoss, "BloodBoss_Quad_StrafeHopR", sq_idx_BloodBoss_Quad_StrafeHopR) // FUNCTION: SHH 0x109531a0 // FUNCTION: SHH360 0x82cd0b70

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StrafeHopR) // FUNCTION: SHH 0x109531f0 // FUNCTION: SHH360 0x82ccedb0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_Quad_StrafeR_Hop";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StrafeHopR) // FUNCTION: SHH 0x10953240 // FUNCTION: SHH360 0x82ccedf0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeHopR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109532c0 // FUNCTION: SHH360 0x82ccd5e8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StrafeHopR, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109532e0 // FUNCTION: SHH360 0x82ccd5f0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StrafeHopR, char_script_BloodBoss) // FUNCTION: SHH 0x10953300 // FUNCTION: SHH360 0x82ccd5f8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StrafeHopR) // FUNCTION: SHH360 0x82cd0bd8

short sq_idx_BloodBoss_Quad_HopF;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_HopF, char_script_BloodBoss, "BloodBoss_Quad_HopF", sq_idx_BloodBoss_Quad_HopF) // FUNCTION: SHH 0x10953330 // FUNCTION: SHH360 0x82cd0c28

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_HopF) // FUNCTION: SHH 0x10953380 // FUNCTION: SHH360 0x82ccee98
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);
	m_animName = "BB_Quad_HopF";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_HopF) // FUNCTION: SHH 0x109533b0 // FUNCTION: SHH360 0x82cceec0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953430 // FUNCTION: SHH360 0x82ccd600
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopF, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953450 // FUNCTION: SHH360 0x82ccd608
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_HopF, char_script_BloodBoss) // FUNCTION: SHH 0x10953470 // FUNCTION: SHH360 0x82ccd610

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_HopF) // FUNCTION: SHH360 0x82cd0c90

short sq_idx_BloodBoss_Quad_HopB;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_HopB, char_script_BloodBoss, "BloodBoss_Quad_HopB", sq_idx_BloodBoss_Quad_HopB) // FUNCTION: SHH 0x109534a0 // FUNCTION: SHH360 0x82cd0ce0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_HopB) // FUNCTION: SHH 0x109534f0 // FUNCTION: SHH360 0x82ccef68
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_HopB";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_HopB) // FUNCTION: SHH 0x10953540 // FUNCTION: SHH360 0x82ccefa8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopB, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109535e0 // FUNCTION: SHH360 0x82ccd618
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopB, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10953600 // FUNCTION: SHH360 0x82ccd620
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopB, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953630 // FUNCTION: SHH360 0x82ccd660
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_HopB, char_script_BloodBoss) // FUNCTION: SHH 0x10953650 // FUNCTION: SHH360 0x82ccd668

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_HopB) // FUNCTION: SHH360 0x82cd0d48

short sq_idx_BloodBoss_Quad_WalkF;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_WalkF, char_script_BloodBoss, "BloodBoss_Quad_WalkF", sq_idx_BloodBoss_Quad_WalkF) // FUNCTION: SHH 0x10953680 // FUNCTION: SHH360 0x82cd0d98

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_WalkF) // FUNCTION: SHH 0x109536d0 // FUNCTION: SHH360 0x82ccf068
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_Quad_Walk";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_WalkF) // FUNCTION: SHH 0x10953710 // FUNCTION: SHH360 0x82ccf0a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_WalkF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953790 // FUNCTION: SHH360 0x82ccd670
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_WalkF, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109537b0 // FUNCTION: SHH360 0x82ccd678
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_WalkF, char_script_BloodBoss) // FUNCTION: SHH 0x109537d0 // FUNCTION: SHH360 0x82ccd680

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_WalkF) // FUNCTION: SHH360 0x82cd0e00

short sq_idx_BloodBoss_Quad_IdleToRun;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_IdleToRun, char_script_BloodBoss, "BloodBoss_Quad_IdleToRun", sq_idx_BloodBoss_Quad_IdleToRun) // FUNCTION: SHH 0x10953800 // FUNCTION: SHH360 0x82cd0e50

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_IdleToRun) // FUNCTION: SHH 0x10953850 // FUNCTION: SHH360 0x82ccf148
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_idletrans);
	m_animName = "BB_Quad_Idle_TransToRun";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_IdleToRun) // FUNCTION: SHH 0x10953890 // FUNCTION: SHH360 0x82ccf180
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IdleToRun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953950 // FUNCTION: SHH360 0x82ccd688
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IdleToRun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed - (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10953970 // FUNCTION: SHH360 0x82ccd690




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IdleToRun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Walk, 0, 3, false);) // FUNCTION: SHH 0x109539d0 // FUNCTION: SHH360 0x82ccd6e0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IdleToRun, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953a00 // FUNCTION: SHH360 0x82ccd6f8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_IdleToRun, char_script_BloodBoss) // FUNCTION: SHH 0x10953a20 // FUNCTION: SHH360 0x82ccd700

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_IdleToRun) // FUNCTION: SHH360 0x82cd0eb8

short sq_idx_BloodBoss_Quad_RunF;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_RunF, char_script_BloodBoss, "BloodBoss_Quad_RunF", sq_idx_BloodBoss_Quad_RunF) // FUNCTION: SHH 0x10953a50 // FUNCTION: SHH360 0x82cd0f08

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_RunF) // FUNCTION: SHH 0x10953aa0 // FUNCTION: SHH360 0x82ccf258
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_Quad_Run";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_RunF) // FUNCTION: SHH 0x10953ae0 // FUNCTION: SHH360 0x82ccf290
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_RunF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953b80 // FUNCTION: SHH360 0x82ccd708
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_RunF, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed - (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10953ba0 // FUNCTION: SHH360 0x82ccd710




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_RunF, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953c00 // FUNCTION: SHH360 0x82ccd760
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_RunF, char_script_BloodBoss) // FUNCTION: SHH 0x10953c20 // FUNCTION: SHH360 0x82ccd768

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_RunF) // FUNCTION: SHH360 0x82cd0f70




short sq_idx_BloodBoss_Quad_Ceiling_Idle;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Ceiling_Idle, char_script_BloodBoss, "BloodBoss_Quad_Ceiling_Idle", sq_idx_BloodBoss_Quad_Ceiling_Idle) // FUNCTION: SHH 0x10953c50 // FUNCTION: SHH360 0x82cd0fc0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Ceiling_Idle) // FUNCTION: SHH 0x10953ca0 // FUNCTION: SHH360 0x82ccf350
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_animName = "BB_Quad_Ceiling_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Ceiling_Idle) // FUNCTION: SHH 0x10953ce0 // FUNCTION: SHH360 0x82ccf388
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_Idle, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953d60 // FUNCTION: SHH360 0x82ccd770
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_Idle, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953d80 // FUNCTION: SHH360 0x82ccd778
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Ceiling_Idle, char_script_BloodBoss) // FUNCTION: SHH 0x10953da0 // FUNCTION: SHH360 0x82ccd780

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Ceiling_Idle) // FUNCTION: SHH360 0x82cd1028

short sq_idx_BloodBoss_Quad_Ceiling_IdleToRun;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Ceiling_IdleToRun, char_script_BloodBoss, "BloodBoss_Quad_Ceiling_IdleToRun", sq_idx_BloodBoss_Quad_Ceiling_IdleToRun) // FUNCTION: SHH 0x10953dd0 // FUNCTION: SHH360 0x82cd1078

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Ceiling_IdleToRun) // FUNCTION: SHH 0x10953e20 // FUNCTION: SHH360 0x82ccf430
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_idletrans);
	m_animName = "BB_Quad_Ceiling_Idle_TransToRun";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Ceiling_IdleToRun) // FUNCTION: SHH 0x10953e60 // FUNCTION: SHH360 0x82ccf468
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_IdleToRun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10953f20 // FUNCTION: SHH360 0x82ccd788
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_IdleToRun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed - (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10953f40 // FUNCTION: SHH360 0x82ccd790




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_IdleToRun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Walk, 0, 0, false);) // FUNCTION: SHH 0x10953fa0 // FUNCTION: SHH360 0x82ccd7e0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_IdleToRun, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10953fd0 // FUNCTION: SHH360 0x82ccd7f8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Ceiling_IdleToRun, char_script_BloodBoss) // FUNCTION: SHH 0x10953ff0 // FUNCTION: SHH360 0x82ccd800
	int t = c.Sequence_GetTick(0);
	if (t % 5 == 0)
	{
		GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("CeilBloodDrop"), TIDStringLiteral("bind_teeth"));
	}

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Ceiling_IdleToRun) // FUNCTION: SHH360 0x82cd10e0

short sq_idx_BloodBoss_Quad_Ceiling_RunF;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Ceiling_RunF, char_script_BloodBoss, "BloodBoss_Quad_Ceiling_RunF", sq_idx_BloodBoss_Quad_Ceiling_RunF) // FUNCTION: SHH 0x10954110 // FUNCTION: SHH360 0x82cd1130

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Ceiling_RunF) // FUNCTION: SHH 0x10954160 // FUNCTION: SHH360 0x82ccf540
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_animName = "BB_Quad_Ceiling_Run";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Ceiling_RunF) // FUNCTION: SHH 0x109541b0 // FUNCTION: SHH360 0x82ccf588
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_RunF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10954250 // FUNCTION: SHH360 0x82ccd8c8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_RunF, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float rCurSpeed = c.Anim_GetSpeed(0); float rNewSpeed = rCurSpeed - (rCurSpeed * 0.2f); c.Anim_SetSpeed(rNewSpeed, 0);) // FUNCTION: SHH 0x10954270 // FUNCTION: SHH360 0x82ccd8d0










	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_RunF, char_script_BloodBoss, TFrameRangeCondition condition(4, -1, -1), ) // FUNCTION: SHH 0x109542d0 // FUNCTION: SHH360 0x82ccd920
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Ceiling_RunF, char_script_BloodBoss) // FUNCTION: SHH 0x109542f0 // FUNCTION: SHH360 0x82ccd928
	int t = c.Sequence_GetTick(0);
	if (t % 5 == 0)
	{
		GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("CeilBloodDrop"), TIDStringLiteral("bind_teeth"));
	}

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Ceiling_RunF) // FUNCTION: SHH360 0x82cd1198




short sq_idx_BloodBoss_Bi_Taunt;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, "BloodBoss_Bi_Taunt", sq_idx_BloodBoss_Bi_Taunt) // FUNCTION: SHH 0x10954410 // FUNCTION: SHH360 0x82cd11e8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_Taunt) // FUNCTION: SHH 0x10954460 // FUNCTION: SHH360 0x82ccf650
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_Fidget";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_Taunt) // FUNCTION: SHH 0x109544a0 // FUNCTION: SHH360 0x82ccf688
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10954680 // FUNCTION: SHH360 0x82ccd9f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109546a0 // FUNCTION: SHH360 0x82ccd9f8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x109546d0 // FUNCTION: SHH360 0x82ccda08
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TFrameRangeCondition condition(49, 49, 0), c.FX_ScreenShake(0, 2.0f, 4.0f, 30.0f, 0.2f);) // FUNCTION: SHH 0x109546f0 // FUNCTION: SHH360 0x82ccda10

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TFrameRangeCondition condition(50, 56, -1), ) // FUNCTION: SHH 0x10954740 // FUNCTION: SHH360 0x82ccda40
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TFrameRangeCondition condition(57, 57, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BloodSpit"), TIDStringLiteral("bind_teeth"));) // FUNCTION: SHH 0x10954760 // FUNCTION: SHH360 0x82ccda48

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss, TFrameRangeCondition condition(58, -1, -1), ) // FUNCTION: SHH 0x10954850 // FUNCTION: SHH360 0x82ccdad8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_Taunt, char_script_BloodBoss) // FUNCTION: SHH 0x10954870 // FUNCTION: SHH360 0x82ccdae0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_Taunt) // FUNCTION: SHH360 0x82cd1250

short sq_idx_BloodBoss_Bi_TauntAfterKnockDown;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, "BloodBoss_Bi_TauntAfterKnockDown", sq_idx_BloodBoss_Bi_TauntAfterKnockDown) // FUNCTION: SHH 0x109548a0 // FUNCTION: SHH360 0x82cd12a0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TauntAfterKnockDown) // FUNCTION: SHH 0x109548f0 // FUNCTION: SHH360 0x82ccf858
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_Fidget";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TauntAfterKnockDown) // FUNCTION: SHH 0x10954930 // FUNCTION: SHH360 0x82ccf890
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10954b40 // FUNCTION: SHH360 0x82ccdae8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bForceTaunt = false;) // FUNCTION: SHH 0x10954b60 // FUNCTION: SHH360 0x82ccdaf0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10954b80 // FUNCTION: SHH360 0x82ccdb00


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10954bb0 // FUNCTION: SHH360 0x82ccdb10
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TFrameRangeCondition condition(49, 49, 0), c.FX_ScreenShake(0, 2.0f, 4.0f, 30.0f, 0.2f);) // FUNCTION: SHH 0x10954bd0 // FUNCTION: SHH360 0x82ccdb18

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TFrameRangeCondition condition(50, 56, -1), ) // FUNCTION: SHH 0x10954c20 // FUNCTION: SHH360 0x82ccdb48
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TFrameRangeCondition condition(57, 57, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BloodSpit"), TIDStringLiteral("bind_teeth"));) // FUNCTION: SHH 0x10954c40 // FUNCTION: SHH360 0x82ccdb50

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss, TFrameRangeCondition condition(58, -1, -1), ) // FUNCTION: SHH 0x10954d30 // FUNCTION: SHH360 0x82ccdbe0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TauntAfterKnockDown, char_script_BloodBoss) // FUNCTION: SHH 0x10954d50 // FUNCTION: SHH360 0x82ccdbe8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TauntAfterKnockDown) // FUNCTION: SHH360 0x82cd1308

short sq_idx_BloodBoss_Quad_TauntOne;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_TauntOne, char_script_BloodBoss, "BloodBoss_Quad_TauntOne", sq_idx_BloodBoss_Quad_TauntOne) // FUNCTION: SHH 0x10954d80 // FUNCTION: SHH360 0x82cd1358

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_TauntOne) // FUNCTION: SHH 0x10954dd0 // FUNCTION: SHH360 0x82ccfa78
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Fidget";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_TauntOne) // FUNCTION: SHH 0x10954e10 // FUNCTION: SHH360 0x82ccfab0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntOne, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10954eb0 // FUNCTION: SHH360 0x82ccdbf0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntOne, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10954ed0 // FUNCTION: SHH360 0x82ccdbf8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntOne, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10954f00 // FUNCTION: SHH360 0x82ccdc08
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_TauntOne, char_script_BloodBoss) // FUNCTION: SHH 0x10954f20 // FUNCTION: SHH360 0x82ccdc10

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_TauntOne) // FUNCTION: SHH360 0x82cd13c0

short sq_idx_BloodBoss_Quad_TauntTwo;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_TauntTwo, char_script_BloodBoss, "BloodBoss_Quad_TauntTwo", sq_idx_BloodBoss_Quad_TauntTwo) // FUNCTION: SHH 0x10954f50 // FUNCTION: SHH360 0x82cd1410

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_TauntTwo) // FUNCTION: SHH 0x10954fa0 // FUNCTION: SHH360 0x82ccfb70
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_FidgetC";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_TauntTwo) // FUNCTION: SHH 0x10954fe0 // FUNCTION: SHH360 0x82ccfba8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntTwo, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10955080 // FUNCTION: SHH360 0x82ccdc18
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntTwo, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109550a0 // FUNCTION: SHH360 0x82ccdc20


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntTwo, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109550d0 // FUNCTION: SHH360 0x82ccdc30
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_TauntTwo, char_script_BloodBoss) // FUNCTION: SHH 0x109550f0 // FUNCTION: SHH360 0x82ccdc38

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_TauntTwo) // FUNCTION: SHH360 0x82cd1478

short sq_idx_BloodBoss_Quad_TauntThree;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_TauntThree, char_script_BloodBoss, "BloodBoss_Quad_TauntThree", sq_idx_BloodBoss_Quad_TauntThree) // FUNCTION: SHH 0x10955120 // FUNCTION: SHH360 0x82cd14c8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_TauntThree) // FUNCTION: SHH 0x10955170 // FUNCTION: SHH360 0x82ccfc68
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_FidgetD";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_TauntThree) // FUNCTION: SHH 0x109551b0 // FUNCTION: SHH360 0x82ccfca0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntThree, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10955250 // FUNCTION: SHH360 0x82ccdc40
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntThree, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10955270 // FUNCTION: SHH360 0x82ccdc48


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TauntThree, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109552a0 // FUNCTION: SHH360 0x82ccdc58
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_TauntThree, char_script_BloodBoss) // FUNCTION: SHH 0x109552c0 // FUNCTION: SHH360 0x82ccdc60

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_TauntThree) // FUNCTION: SHH360 0x82cd1530

short sq_idx_BloodBoss_Quad_CeilingTaunt;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, "BloodBoss_Quad_CeilingTaunt", sq_idx_BloodBoss_Quad_CeilingTaunt) // FUNCTION: SHH 0x109552f0 // FUNCTION: SHH360 0x82cd1580

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingTaunt) // FUNCTION: SHH 0x10955340 // FUNCTION: SHH360 0x82ccfd60
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Ceiling_FidgetD";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingTaunt) // FUNCTION: SHH 0x10955380 // FUNCTION: SHH360 0x82ccfd98
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10955590 // FUNCTION: SHH360 0x82ccdc68

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDisallowCombatCam = true; c.EnableInvertedGravity(false);) // FUNCTION: SHH 0x109555b0 // FUNCTION: SHH360 0x82ccdc70


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_Ceiling_Idle, 0, 10, false);) // FUNCTION: SHH 0x109555e0 // FUNCTION: SHH360 0x82ccdc88


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x10955610 // FUNCTION: SHH360 0x82ccdca8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TFrameRangeCondition condition(38, 38, 0), c.FX_ScreenShake(0, 2.0f, 4.0f, 30.0f, 0.2f);) // FUNCTION: SHH 0x10955630 // FUNCTION: SHH360 0x82ccdcb0

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TFrameRangeCondition condition(39, 44, -1), ) // FUNCTION: SHH 0x10955680 // FUNCTION: SHH360 0x82ccdce0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TFrameRangeCondition condition(45, 45, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BloodSpit"), TIDStringLiteral("bind_teeth"));) // FUNCTION: SHH 0x109556a0 // FUNCTION: SHH360 0x82ccdce8

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x10955790 // FUNCTION: SHH360 0x82ccdd78
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingTaunt, char_script_BloodBoss) // FUNCTION: SHH 0x109557b0 // FUNCTION: SHH360 0x82ccdd80

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingTaunt) // FUNCTION: SHH360 0x82cd15e8




short sq_idx_BloodBoss_HeartBeat_Layer;
SCRIPT_SEQUENCE(seq_BloodBoss_HeartBeat_Layer, char_script_BloodBoss, "BloodBoss_HeartBeat_Layer", sq_idx_BloodBoss_HeartBeat_Layer) // FUNCTION: SHH 0x109557e0 // FUNCTION: SHH360 0x82cd1638

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_HeartBeat_Layer) // FUNCTION: SHH 0x10955830 // FUNCTION: SHH360 0x82ccff80
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_HeartBeat";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_HeartBeat_Layer) // FUNCTION: SHH 0x10955860 // FUNCTION: SHH360 0x82ccffa0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_HeartBeat_Layer, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109558e0 // FUNCTION: SHH360 0x82ccdd88
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_HeartBeat_Layer, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10955900 // FUNCTION: SHH360 0x82ccdd90
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_HeartBeat_Layer, char_script_BloodBoss) // FUNCTION: SHH 0x10955920 // FUNCTION: SHH360 0x82ccdd98

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_HeartBeat_Layer) // FUNCTION: SHH360 0x82cd16a0

short sq_idx_BloodBoss_HeartBeatStop_Layer;
SCRIPT_SEQUENCE(seq_BloodBoss_HeartBeatStop_Layer, char_script_BloodBoss, "BloodBoss_HeartBeatStop_Layer", sq_idx_BloodBoss_HeartBeatStop_Layer) // FUNCTION: SHH 0x10955950 // FUNCTION: SHH360 0x82cd16f0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_HeartBeatStop_Layer) // FUNCTION: SHH 0x109559a0 // FUNCTION: SHH360 0x82cd0048
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "BB_HeartBeat_Stop";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_HeartBeatStop_Layer) // FUNCTION: SHH 0x109559d0 // FUNCTION: SHH360 0x82cd0068
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_HeartBeatStop_Layer, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10955a50 // FUNCTION: SHH360 0x82ccdda0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_HeartBeatStop_Layer, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10955a70 // FUNCTION: SHH360 0x82ccdda8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_HeartBeatStop_Layer, char_script_BloodBoss) // FUNCTION: SHH 0x10955a90 // FUNCTION: SHH360 0x82ccddb0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_HeartBeatStop_Layer) // FUNCTION: SHH360 0x82cd1758

// FUNCTION: SHH360 0x831af3f8 static ??__Eseq_BloodBoss_Bi_Idle_inst@seq_BloodBoss_Bi_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af470 static ??__Eseq_BloodBoss_Bi_TurnL90_inst@seq_BloodBoss_Bi_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af4e8 static ??__Eseq_BloodBoss_Bi_TurnR90_inst@seq_BloodBoss_Bi_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af560 static ??__Eseq_BloodBoss_Bi_TurnL180_inst@seq_BloodBoss_Bi_TurnL180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af5d8 static ??__Eseq_BloodBoss_Bi_TurnR180_inst@seq_BloodBoss_Bi_TurnR180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af650 static ??__Eseq_BloodBoss_Bi_IdleToWalk_L_inst@seq_BloodBoss_Bi_IdleToWalk_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af6c8 static ??__Eseq_BloodBoss_Bi_IdleToWalk_R_inst@seq_BloodBoss_Bi_IdleToWalk_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af740 static ??__Eseq_BloodBoss_Bi_WalkF_inst@seq_BloodBoss_Bi_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af7b8 static ??__Eseq_BloodBoss_Quad_Idle_inst@seq_BloodBoss_Quad_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af830 static ??__Eseq_BloodBoss_Quad_Turn180_inst@seq_BloodBoss_Quad_Turn180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af8a8 static ??__Eseq_BloodBoss_Quad_StrafeL_inst@seq_BloodBoss_Quad_StrafeL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af920 static ??__Eseq_BloodBoss_Quad_StrafeR_inst@seq_BloodBoss_Quad_StrafeR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af998 static ??__Eseq_BloodBoss_Quad_StrafeL_Alt_inst@seq_BloodBoss_Quad_StrafeL_Alt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831afa10 static ??__Eseq_BloodBoss_Quad_StrafeR_Alt_inst@seq_BloodBoss_Quad_StrafeR_Alt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831afa88 static ??__Eseq_BloodBoss_Quad_StrafeHopL_inst@seq_BloodBoss_Quad_StrafeHopL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831afb00 static ??__Eseq_BloodBoss_Quad_StrafeHopR_inst@seq_BloodBoss_Quad_StrafeHopR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831afb78 static ??__Eseq_BloodBoss_Quad_HopF_inst@seq_BloodBoss_Quad_HopF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831afbf0 static ??__Eseq_BloodBoss_Quad_HopB_inst@seq_BloodBoss_Quad_HopB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831afc68 static ??__Eseq_BloodBoss_Quad_WalkF_inst@seq_BloodBoss_Quad_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831afce0 static ??__Eseq_BloodBoss_Quad_IdleToRun_inst@seq_BloodBoss_Quad_IdleToRun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831afd58 static ??__Eseq_BloodBoss_Quad_RunF_inst@seq_BloodBoss_Quad_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831afdd0 static ??__Eseq_BloodBoss_Quad_Ceiling_Idle_inst@seq_BloodBoss_Quad_Ceiling_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831afe48 static ??__Eseq_BloodBoss_Quad_Ceiling_IdleToRun_inst@seq_BloodBoss_Quad_Ceiling_IdleToRun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831afec0 static ??__Eseq_BloodBoss_Quad_Ceiling_RunF_inst@seq_BloodBoss_Quad_Ceiling_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aff38 static ??__Eseq_BloodBoss_Bi_Taunt_inst@seq_BloodBoss_Bi_Taunt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831affb0 static ??__Eseq_BloodBoss_Bi_TauntAfterKnockDown_inst@seq_BloodBoss_Bi_TauntAfterKnockDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0028 static ??__Eseq_BloodBoss_Quad_TauntOne_inst@seq_BloodBoss_Quad_TauntOne_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b00a0 static ??__Eseq_BloodBoss_Quad_TauntTwo_inst@seq_BloodBoss_Quad_TauntTwo_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0118 static ??__Eseq_BloodBoss_Quad_TauntThree_inst@seq_BloodBoss_Quad_TauntThree_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0190 static ??__Eseq_BloodBoss_Quad_CeilingTaunt_inst@seq_BloodBoss_Quad_CeilingTaunt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0208 static ??__Eseq_BloodBoss_HeartBeat_Layer_inst@seq_BloodBoss_HeartBeat_Layer_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0280 static ??__Eseq_BloodBoss_HeartBeatStop_Layer_inst@seq_BloodBoss_HeartBeatStop_Layer_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed120 static ??__Fseq_BloodBoss_Bi_Idle_inst@seq_BloodBoss_Bi_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed178 static ??__Fseq_BloodBoss_Bi_TurnL90_inst@seq_BloodBoss_Bi_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed1d0 static ??__Fseq_BloodBoss_Bi_TurnR90_inst@seq_BloodBoss_Bi_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed228 static ??__Fseq_BloodBoss_Bi_TurnL180_inst@seq_BloodBoss_Bi_TurnL180_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed280 static ??__Fseq_BloodBoss_Bi_TurnR180_inst@seq_BloodBoss_Bi_TurnR180_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed2d8 static ??__Fseq_BloodBoss_Bi_IdleToWalk_L_inst@seq_BloodBoss_Bi_IdleToWalk_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed330 static ??__Fseq_BloodBoss_Bi_IdleToWalk_R_inst@seq_BloodBoss_Bi_IdleToWalk_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed388 static ??__Fseq_BloodBoss_Bi_WalkF_inst@seq_BloodBoss_Bi_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed3e0 static ??__Fseq_BloodBoss_Quad_Idle_inst@seq_BloodBoss_Quad_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed438 static ??__Fseq_BloodBoss_Quad_Turn180_inst@seq_BloodBoss_Quad_Turn180_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed490 static ??__Fseq_BloodBoss_Quad_StrafeL_inst@seq_BloodBoss_Quad_StrafeL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed4e8 static ??__Fseq_BloodBoss_Quad_StrafeR_inst@seq_BloodBoss_Quad_StrafeR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed540 static ??__Fseq_BloodBoss_Quad_StrafeL_Alt_inst@seq_BloodBoss_Quad_StrafeL_Alt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed598 static ??__Fseq_BloodBoss_Quad_StrafeR_Alt_inst@seq_BloodBoss_Quad_StrafeR_Alt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed5f0 static ??__Fseq_BloodBoss_Quad_StrafeHopL_inst@seq_BloodBoss_Quad_StrafeHopL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed648 static ??__Fseq_BloodBoss_Quad_StrafeHopR_inst@seq_BloodBoss_Quad_StrafeHopR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed6a0 static ??__Fseq_BloodBoss_Quad_HopF_inst@seq_BloodBoss_Quad_HopF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed6f8 static ??__Fseq_BloodBoss_Quad_HopB_inst@seq_BloodBoss_Quad_HopB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed750 static ??__Fseq_BloodBoss_Quad_WalkF_inst@seq_BloodBoss_Quad_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed7a8 static ??__Fseq_BloodBoss_Quad_IdleToRun_inst@seq_BloodBoss_Quad_IdleToRun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed800 static ??__Fseq_BloodBoss_Quad_RunF_inst@seq_BloodBoss_Quad_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed858 static ??__Fseq_BloodBoss_Quad_Ceiling_Idle_inst@seq_BloodBoss_Quad_Ceiling_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed8b0 static ??__Fseq_BloodBoss_Quad_Ceiling_IdleToRun_inst@seq_BloodBoss_Quad_Ceiling_IdleToRun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed908 static ??__Fseq_BloodBoss_Quad_Ceiling_RunF_inst@seq_BloodBoss_Quad_Ceiling_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed960 static ??__Fseq_BloodBoss_Bi_Taunt_inst@seq_BloodBoss_Bi_Taunt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed9b8 static ??__Fseq_BloodBoss_Bi_TauntAfterKnockDown_inst@seq_BloodBoss_Bi_TauntAfterKnockDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eda10 static ??__Fseq_BloodBoss_Quad_TauntOne_inst@seq_BloodBoss_Quad_TauntOne_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eda68 static ??__Fseq_BloodBoss_Quad_TauntTwo_inst@seq_BloodBoss_Quad_TauntTwo_namespace@@YAXXZ
// FUNCTION: SHH360 0x832edac0 static ??__Fseq_BloodBoss_Quad_TauntThree_inst@seq_BloodBoss_Quad_TauntThree_namespace@@YAXXZ
// FUNCTION: SHH360 0x832edb18 static ??__Fseq_BloodBoss_Quad_CeilingTaunt_inst@seq_BloodBoss_Quad_CeilingTaunt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832edb70 static ??__Fseq_BloodBoss_HeartBeat_Layer_inst@seq_BloodBoss_HeartBeat_Layer_namespace@@YAXXZ
// FUNCTION: SHH360 0x832edbc8 static ??__Fseq_BloodBoss_HeartBeatStop_Layer_inst@seq_BloodBoss_HeartBeatStop_Layer_namespace@@YAXXZ
