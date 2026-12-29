// SHV_Amnion_SeqGrapple.cpp
// flags: /D GCORE_IMPORT
#include "SHV_AmnionCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "GO.h"






short sq_idx_Amnion_BF_ThrowAttempt;
SCRIPT_SEQUENCE(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, "Amnion_BF_ThrowAttempt", sq_idx_Amnion_BF_ThrowAttempt) // FUNCTION: SHH 0x10aa1700 // FUNCTION: SHH360 0x82dbd900

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_ThrowAttempt) // FUNCTION: SHH 0x10aa1750 // FUNCTION: SHH360 0x82dbd060
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_Attempt";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_ThrowAttempt) // FUNCTION: SHH 0x10aa17a0 // FUNCTION: SHH360 0x82dbd0a8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa1a70 // FUNCTION: SHH360 0x82dbcbd0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10aa1a90 // FUNCTION: SHH360 0x82dbcbd8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10aa1ad0 // FUNCTION: SHH360 0x82dbcc00


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aa1af0 // FUNCTION: SHH360 0x82dbcc10


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(0, 97, -1), ) // FUNCTION: SHH 0x10aa1b20 // FUNCTION: SHH360 0x82dbcc20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(98, 98, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 1.0f, 1.0f);) // FUNCTION: SHH 0x10aa1b40 // FUNCTION: SHH360 0x82dbcc28



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(99, 101, -1), ) // FUNCTION: SHH 0x10aa1ba0 // FUNCTION: SHH360 0x82dbcc88
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(102, 102, 0), c.Coll_CapsuleScale(c.m_capsule_DleftBottomHand, 2.5f, 2.5f); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 2.5f, 2.5f);) // FUNCTION: SHH 0x10aa1bc0 // FUNCTION: SHH360 0x82dbcc90


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(103, 107, -1), ) // FUNCTION: SHH 0x10aa1c30 // FUNCTION: SHH360 0x82dbccf0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(108, 108, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftBottomHand); c.Coll_CapsuleScaleReset(c.m_capsule_DrightBottomHand);) // FUNCTION: SHH 0x10aa1c50 // FUNCTION: SHH360 0x82dbccf8




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_ThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(109, -1, -1), ) // FUNCTION: SHH 0x10aa1cc0 // FUNCTION: SHH360 0x82dbcd58
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_ThrowAttempt, char_script_Amnion) // FUNCTION: SHH 0x10aa1ce0 // FUNCTION: SHH360 0x82dbcd60
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 90, 90, 60);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_ThrowAttempt) // FUNCTION: SHH360 0x82dbd740

short sq_idx_Amnion_BF_GroundThrowAttempt;
SCRIPT_SEQUENCE(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, "Amnion_BF_GroundThrowAttempt", sq_idx_Amnion_BF_GroundThrowAttempt) // FUNCTION: SHH 0x10aa1d20 // FUNCTION: SHH360 0x82dbd790

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_GroundThrowAttempt) // FUNCTION: SHH 0x10aa1d70 // FUNCTION: SHH360 0x82dbd340
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_Attempt";
	m_speed = 1.1f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_GroundThrowAttempt) // FUNCTION: SHH 0x10aa1dd0 // FUNCTION: SHH360 0x82dbd390
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa20a0 // FUNCTION: SHH360 0x82dbcda8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10aa20c0 // FUNCTION: SHH360 0x82dbcdb0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10aa2100 // FUNCTION: SHH360 0x82dbcdd8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aa2120 // FUNCTION: SHH360 0x82dbcde8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(0, 97, -1), ) // FUNCTION: SHH 0x10aa2150 // FUNCTION: SHH360 0x82dbcdf8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(98, 98, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 1.0f, 1.0f);) // FUNCTION: SHH 0x10aa2170 // FUNCTION: SHH360 0x82dbce00



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(99, 101, -1), ) // FUNCTION: SHH 0x10aa21d0 // FUNCTION: SHH360 0x82dbce60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(102, 102, 0), c.Coll_CapsuleScale(c.m_capsule_DleftBottomHand, 3.0f, 3.0f); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 3.0f, 3.0f);) // FUNCTION: SHH 0x10aa21f0 // FUNCTION: SHH360 0x82dbce68


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(103, 107, -1), ) // FUNCTION: SHH 0x10aa2260 // FUNCTION: SHH360 0x82dbcec8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(108, 108, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftBottomHand); c.Coll_CapsuleScaleReset(c.m_capsule_DrightBottomHand);) // FUNCTION: SHH 0x10aa2280 // FUNCTION: SHH360 0x82dbced0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion, TFrameRangeCondition condition(109, -1, -1), ) // FUNCTION: SHH 0x10aa22f0 // FUNCTION: SHH360 0x82dbcf30
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_GroundThrowAttempt, char_script_Amnion) // FUNCTION: SHH 0x10aa2310 // FUNCTION: SHH360 0x82dbcf38
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 90, 90, 60);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_GroundThrowAttempt) // FUNCTION: SHH360 0x82dbd7f8

short sq_idx_Amnion_BF_Throw_GA;
SCRIPT_SEQUENCE(seq_Amnion_BF_Throw_GA, char_script_Amnion, "Amnion_BF_Throw_GA", sq_idx_Amnion_BF_Throw_GA) // FUNCTION: SHH 0x10aa2350 // FUNCTION: SHH360 0x82dbd848

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_Throw_GA) // FUNCTION: SHH 0x10aa23a0 // FUNCTION: SHH360 0x82dbd628
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_AMN_BF_Throw";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_Throw_GA) // FUNCTION: SHH 0x10aa23d0 // FUNCTION: SHH360 0x82dbd650
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GA, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10aa24b0 // FUNCTION: SHH360 0x82dbcf80
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GA, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_AMN_BFThrow_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH360 0x82dbcf88
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GA, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(false, true, true); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_AMN_BFThrow_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x10aa24d0
#endif



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GA, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10aa2530 // FUNCTION: SHH360 0x82dbcff0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GA, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rBFThrowHappenedTimer = TGO::GetTotalElapsedGameTime() + 10.0f; c.Blend(sq_idx_Amnion_BF_Taunt, 0, 10, false);) // FUNCTION: SHH 0x10aa2550 // FUNCTION: SHH360 0x82dbcff8



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GA, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10aa2590 // FUNCTION: SHH360 0x82dbd050
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_Throw_GA, char_script_Amnion) // FUNCTION: SHH 0x10aa25b0 // FUNCTION: SHH360 0x82dbd058

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_Throw_GA) // FUNCTION: SHH360 0x82dbd8b0

// FUNCTION: SHH360 0x831cb868 static ??__Eseq_Amnion_BF_ThrowAttempt_inst@seq_Amnion_BF_ThrowAttempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb8e0 static ??__Eseq_Amnion_BF_GroundThrowAttempt_inst@seq_Amnion_BF_GroundThrowAttempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb958 static ??__Eseq_Amnion_BF_Throw_GA_inst@seq_Amnion_BF_Throw_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301b30 static ??__Fseq_Amnion_BF_ThrowAttempt_inst@seq_Amnion_BF_ThrowAttempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301b88 static ??__Fseq_Amnion_BF_GroundThrowAttempt_inst@seq_Amnion_BF_GroundThrowAttempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301be0 static ??__Fseq_Amnion_BF_Throw_GA_inst@seq_Amnion_BF_Throw_GA_namespace@@YAXXZ
