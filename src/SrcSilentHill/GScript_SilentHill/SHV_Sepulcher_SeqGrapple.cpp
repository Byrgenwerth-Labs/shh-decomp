// cwd-x360: SrcSilentHill\GScript_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <SrcCore\GCore\GObjects\ICameraAnim.h>
#else
#include "ICameraAnim.h"
#endif
// SHV_Sepulcher_SeqGrapple.cpp
#include "SHV_SepulcherCharacter.h"
#include "SHV_SequenceCategories.h"
// flags: /D GCORE_IMPORT
// include: c:\slayer\PC\SrcCore\GCore\GObjects

short sq_idx_Sepul_Grapple_Attempt;
SCRIPT_SEQUENCE(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, "Sepul_Grapple_Attempt", sq_idx_Sepul_Grapple_Attempt) // FUNCTION: SHH 0x10a741f0 // FUNCTION: SHH360 0x82d9fb68

SCRIPT_SEQUENCE_INIT(seq_Sepul_Grapple_Attempt) // FUNCTION: SHH 0x10a74240 // FUNCTION: SHH360 0x82d9efd0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "sp_grappleattempt";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Grapple_Attempt) // FUNCTION: SHH 0x10a74280 // FUNCTION: SHH360 0x82d9f008
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a74460 // FUNCTION: SHH360 0x82d9ecd0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a74480 // FUNCTION: SHH360 0x82d9ecd8


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TFrameRangeCondition condition(0, 43, -1), ) // FUNCTION: SHH 0x10a744b0 // FUNCTION: SHH360 0x82d9ece8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TFrameRangeCondition condition(44, 44, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a744d0 // FUNCTION: SHH360 0x82d9ecf0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TFrameRangeCondition condition(45, 50, -1), ) // FUNCTION: SHH 0x10a74590 // FUNCTION: SHH360 0x82d9eda8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TFrameRangeCondition condition(51, 51, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a745b0 // FUNCTION: SHH360 0x82d9edb0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TFrameRangeCondition condition(52, -1, -1), ) // FUNCTION: SHH 0x10a74610 // FUNCTION: SHH360 0x82d9ee08
SCRIPT_SEQUENCE_TICK(seq_Sepul_Grapple_Attempt, char_script_Sepulcher) // FUNCTION: SHH 0x10a74630 // FUNCTION: SHH360 0x82d9ee10
	c.Melee_OfferPerfectDefense("DodgeRoll_BLR", 38, 39, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Grapple_Attempt) // FUNCTION: SHH360 0x82d9f838



short sq_idx_GR_Sepul_GrappleLift;
SCRIPT_SEQUENCE(seq_GR_Sepul_GrappleLift, char_script_Sepulcher, "GR_Sepul_GrappleLift", sq_idx_GR_Sepul_GrappleLift) // FUNCTION: SHH 0x10a74670 // FUNCTION: SHH360 0x82d9f888
SCRIPT_SEQUENCE_INIT(seq_GR_Sepul_GrappleLift) // FUNCTION: SHH 0x10a746c0 // FUNCTION: SHH360 0x82d9f1d8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_sp_grapplelift";

SCRIPT_SEQUENCE_EVENTS(seq_GR_Sepul_GrappleLift) // FUNCTION: SHH 0x10a746f0 // FUNCTION: SHH360 0x82d9f200
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleLift, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a74790 // FUNCTION: SHH360 0x82d9ee58
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleLift, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(false, true, true); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_SP_GrappleLift_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x10a747b0 // FUNCTION: SHH360 0x82d9ee60



	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleLift, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a74810 // FUNCTION: SHH360 0x82d9eec8
SCRIPT_SEQUENCE_TICK(seq_GR_Sepul_GrappleLift, char_script_Sepulcher) // FUNCTION: SHH 0x10a74830 // FUNCTION: SHH360 0x82d9eed0

SCRIPT_SEQUENCE_INSTANCE(seq_GR_Sepul_GrappleLift) // FUNCTION: SHH360 0x82d9f8f0



short sq_idx_GR_Sepul_GrappleStruggleLoop;
SCRIPT_SEQUENCE(seq_GR_Sepul_GrappleStruggleLoop, char_script_Sepulcher, "GR_Sepul_GrappleStruggleLoop", sq_idx_GR_Sepul_GrappleStruggleLoop) // FUNCTION: SHH 0x10a74860 // FUNCTION: SHH360 0x82d9f940
SCRIPT_SEQUENCE_INIT(seq_GR_Sepul_GrappleStruggleLoop) // FUNCTION: SHH 0x10a748b0 // FUNCTION: SHH360 0x82d9f2c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_sp_grapplestruggleloop";

SCRIPT_SEQUENCE_EVENTS(seq_GR_Sepul_GrappleStruggleLoop) // FUNCTION: SHH 0x10a748e0 // FUNCTION: SHH360 0x82d9f548
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleStruggleLoop, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a74980 // FUNCTION: SHH360 0x82d9eed8
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleStruggleLoop, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_SP_GrappleStruggleLoop_CAM); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet);) // FUNCTION: SHH 0x10a749a0 // FUNCTION: SHH360 0x82d9f2e8







	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleStruggleLoop, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a74b00 // FUNCTION: SHH360 0x82d9eee0
SCRIPT_SEQUENCE_TICK(seq_GR_Sepul_GrappleStruggleLoop, char_script_Sepulcher) // FUNCTION: SHH 0x10a74b20 // FUNCTION: SHH360 0x82d9eee8

SCRIPT_SEQUENCE_INSTANCE(seq_GR_Sepul_GrappleStruggleLoop) // FUNCTION: SHH360 0x82d9f9a8



short sq_idx_GR_Sepul_GrappleFinisher;
SCRIPT_SEQUENCE(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, "GR_Sepul_GrappleFinisher", sq_idx_GR_Sepul_GrappleFinisher) // FUNCTION: SHH 0x10a74b50 // FUNCTION: SHH360 0x82d9f9f8
SCRIPT_SEQUENCE_INIT(seq_GR_Sepul_GrappleFinisher) // FUNCTION: SHH 0x10a74ba0 // FUNCTION: SHH360 0x82d9f398
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_sp_grapplefinisher";

SCRIPT_SEQUENCE_EVENTS(seq_GR_Sepul_GrappleFinisher) // FUNCTION: SHH 0x10a74bd0 // FUNCTION: SHH360 0x82d9f608
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a74d30 // FUNCTION: SHH360 0x82d9eef0
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_SP_GrappleFinisher_CAM); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet);) // FUNCTION: SHH 0x10a74d50 // FUNCTION: SHH360 0x82d9f3c0







	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Grapple_Release(); c.BlendFromCommittedState(-1, -1); c.tAttackTimer = 0;) // FUNCTION: SHH 0x10a74eb0 // FUNCTION: SHH360 0x82d9eef8





	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10a74ef0 // FUNCTION: SHH360 0x82d9ef48
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, TFrameRangeCondition condition(50, 50, 0), c.Grapple_Release();) // FUNCTION: SHH 0x10a74f10 // FUNCTION: SHH360 0x82d9ef50


	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10a74f30 // FUNCTION: SHH360 0x82d9ef58
SCRIPT_SEQUENCE_TICK(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher) // FUNCTION: SHH 0x10a74f50 // FUNCTION: SHH360 0x82d9ef60

SCRIPT_SEQUENCE_INSTANCE(seq_GR_Sepul_GrappleFinisher) // FUNCTION: SHH360 0x82d9fa60



short sq_idx_GR_Sepul_GrappleRelease;
SCRIPT_SEQUENCE(seq_GR_Sepul_GrappleRelease, char_script_Sepulcher, "GR_Sepul_GrappleRelease", sq_idx_GR_Sepul_GrappleRelease) // FUNCTION: SHH 0x10a74f80 // FUNCTION: SHH360 0x82d9fab0
SCRIPT_SEQUENCE_INIT(seq_GR_Sepul_GrappleRelease) // FUNCTION: SHH 0x10a74fd0 // FUNCTION: SHH360 0x82d9f470
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_sp_grapplerelease";

SCRIPT_SEQUENCE_EVENTS(seq_GR_Sepul_GrappleRelease) // FUNCTION: SHH 0x10a75000 // FUNCTION: SHH360 0x82d9f760
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleRelease, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a750c0 // FUNCTION: SHH360 0x82d9ef68
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleRelease, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_SP_GrappleRelease_CAM); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet);) // FUNCTION: SHH 0x10a750e0 // FUNCTION: SHH360 0x82d9f498







	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleRelease, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Grapple_Release(); c.BlendFromCommittedState(-1, -1); c.tAttackTimer = 0;) // FUNCTION: SHH 0x10a75240 // FUNCTION: SHH360 0x82d9ef70




	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleRelease, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a75280 // FUNCTION: SHH360 0x82d9efc0
SCRIPT_SEQUENCE_TICK(seq_GR_Sepul_GrappleRelease, char_script_Sepulcher) // FUNCTION: SHH 0x10a752a0 // FUNCTION: SHH360 0x82d9efc8

SCRIPT_SEQUENCE_INSTANCE(seq_GR_Sepul_GrappleRelease) // FUNCTION: SHH360 0x82d9fb18
// FUNCTION: SHH360 0x82d9ec58 ?SetCheckCollision@TAnimatedCameraPotentialPath@@QAAX_N@Z

// FUNCTION: SHH360 0x831c9078 static ??__Eseq_Sepul_Grapple_Attempt_inst@seq_Sepul_Grapple_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c90f0 static ??__Eseq_GR_Sepul_GrappleLift_inst@seq_GR_Sepul_GrappleLift_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9168 static ??__Eseq_GR_Sepul_GrappleStruggleLoop_inst@seq_GR_Sepul_GrappleStruggleLoop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c91e0 static ??__Eseq_GR_Sepul_GrappleFinisher_inst@seq_GR_Sepul_GrappleFinisher_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9258 static ??__Eseq_GR_Sepul_GrappleRelease_inst@seq_GR_Sepul_GrappleRelease_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffe30 static ??__Fseq_Sepul_Grapple_Attempt_inst@seq_Sepul_Grapple_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffe88 static ??__Fseq_GR_Sepul_GrappleLift_inst@seq_GR_Sepul_GrappleLift_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ffee0 static ??__Fseq_GR_Sepul_GrappleStruggleLoop_inst@seq_GR_Sepul_GrappleStruggleLoop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fff38 static ??__Fseq_GR_Sepul_GrappleFinisher_inst@seq_GR_Sepul_GrappleFinisher_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fff90 static ??__Fseq_GR_Sepul_GrappleRelease_inst@seq_GR_Sepul_GrappleRelease_namespace@@YAXXZ
