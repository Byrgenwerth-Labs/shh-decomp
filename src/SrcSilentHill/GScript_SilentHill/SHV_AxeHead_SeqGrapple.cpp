// SHV_AxeHead_SeqGrapple.cpp
#include "SHV_AxeHeadCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"

short sq_idx_AxeHead_Suspend_Grab_GA;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead, "AxeHead_Suspend_Grab_GA", sq_idx_AxeHead_Suspend_Grab_GA) // FUNCTION: SHH 0x10996c40 // FUNCTION: SHH360 0x82d02668
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_Grab_GA) // FUNCTION: SHH 0x10996c90 // FUNCTION: SHH360 0x82d01d50
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_AHD_Choke_Grab";
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_Grab_GA) // FUNCTION: SHH 0x10996cc0 // FUNCTION: SHH360 0x82d01d78
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10996da0 // FUNCTION: SHH360 0x82d01860
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.Target_ForceUpdate(0); c.Grapple_Grab(true, false, false); c.Target_Trans("AxeHead_Suspend_Grab_GR", 0, 0, false, 0, 0.0f, false, 0); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_AHD_Choke_Grab_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x10996dc0 // FUNCTION: SHH360 0x82d01868





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_Suspend_Loop_GA, 0, 10, false);) // FUNCTION: SHH 0x10996e60 // FUNCTION: SHH360 0x82d01938

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10996e90 // FUNCTION: SHH360 0x82d01958
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10996eb0 // FUNCTION: SHH360 0x82d01968
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_Grab_GA, char_script_AxeHead) // FUNCTION: SHH 0x10996ed0 // FUNCTION: SHH360 0x82d01970
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_Grab_GA) // FUNCTION: SHH360 0x82d02338



short sq_idx_AxeHead_Suspend_Loop_GA;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_Loop_GA, char_script_AxeHead, "AxeHead_Suspend_Loop_GA", sq_idx_AxeHead_Suspend_Loop_GA) // FUNCTION: SHH 0x10996f00 // FUNCTION: SHH360 0x82d02388
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_Loop_GA) // FUNCTION: SHH 0x10996f50 // FUNCTION: SHH360 0x82d01e68
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_AHD_Choke_Hold";
	m_speed = 1.25f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_Loop_GA) // FUNCTION: SHH 0x10996f90 // FUNCTION: SHH360 0x82d01ea0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GA, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10997050 // FUNCTION: SHH360 0x82d01978
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.GA_AHD_Choke_Hold_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x10997070 // FUNCTION: SHH360 0x82d01980


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x109970e0 // FUNCTION: SHH360 0x82d01a00
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GA, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10997100 // FUNCTION: SHH360 0x82d01a10
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_Loop_GA, char_script_AxeHead) // FUNCTION: SHH 0x10997120 // FUNCTION: SHH360 0x82d01a18
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_Loop_GA) // FUNCTION: SHH360 0x82d023f0



short sq_idx_AxeHead_Suspend_Release_GA;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, "AxeHead_Suspend_Release_GA", sq_idx_AxeHead_Suspend_Release_GA) // FUNCTION: SHH 0x10997150 // FUNCTION: SHH360 0x82d02440
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_Release_GA) // FUNCTION: SHH 0x109971a0 // FUNCTION: SHH360 0x82d01f78
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_AHD_Choke_Release";
	m_speed = 1.15f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_Release_GA) // FUNCTION: SHH 0x109971e0 // FUNCTION: SHH360 0x82d01fb0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10997360 // FUNCTION: SHH360 0x82d01a20
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.GA_AHD_Choke_Release_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x10997380 // FUNCTION: SHH360 0x82d01a28


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x109973f0 // FUNCTION: SHH360 0x82d01aa8

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10997410 // FUNCTION: SHH360 0x82d01ab8

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10997440 // FUNCTION: SHH360 0x82d01ac8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TFrameRangeCondition condition(48, 48, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SuspendReleaseKick"), TIDStringLiteral("bind_rightAxe2")); c.PlayDialogLine("PGH", 0, true, true, 0);) // FUNCTION: SHH 0x10997460 // FUNCTION: SHH360 0x82d01ad0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead, TFrameRangeCondition condition(49, -1, -1), ) // FUNCTION: SHH 0x10997560 // FUNCTION: SHH360 0x82d01b80
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_Release_GA, char_script_AxeHead) // FUNCTION: SHH 0x10997580 // FUNCTION: SHH360 0x82d01b88
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_Release_GA) // FUNCTION: SHH360 0x82d024a8



short sq_idx_AxeHead_Suspend_FinisherA_GA;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_FinisherA_GA, char_script_AxeHead, "AxeHead_Suspend_FinisherA_GA", sq_idx_AxeHead_Suspend_FinisherA_GA) // FUNCTION: SHH 0x109975b0 // FUNCTION: SHH360 0x82d024f8
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_FinisherA_GA) // FUNCTION: SHH 0x10997600 // FUNCTION: SHH360 0x82d02120
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_AHD_Choke_Finisher";
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_FinisherA_GA) // FUNCTION: SHH 0x10997630 // FUNCTION: SHH360 0x82d02148
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GA, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109976f0 // FUNCTION: SHH360 0x82d01b90
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.GA_AHD_Choke_Finisher_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, false); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x10997710 // FUNCTION: SHH360 0x82d01b98



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);
		c.GrowingBound_Enable(false, 0, 0.1f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GA, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109977a0 // FUNCTION: SHH 0x109977e0 // FUNCTION: SHH360 0x82d01c38 // FUNCTION: SHH360 0x82d01c88
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_FinisherA_GA, char_script_AxeHead) // FUNCTION: SHH 0x10997800 // FUNCTION: SHH360 0x82d01c90
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_FinisherA_GA) // FUNCTION: SHH360 0x82d02560



short sq_idx_AxeHead_Suspend_FinisherB_GA;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead, "AxeHead_Suspend_FinisherB_GA", sq_idx_AxeHead_Suspend_FinisherB_GA) // FUNCTION: SHH 0x10997830 // FUNCTION: SHH360 0x82d025b0
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_FinisherB_GA) // FUNCTION: SHH 0x10997880 // FUNCTION: SHH360 0x82d02220
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_AHD_Choke_DeathIdle";
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_FinisherB_GA) // FUNCTION: SHH 0x109978b0 // FUNCTION: SHH360 0x82d02248
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10997990 // FUNCTION: SHH360 0x82d01c98
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.GA_AHD_Choke_Finisher_P2_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x109979b0 // FUNCTION: SHH360 0x82d01ca0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10997a20 // FUNCTION: SHH360 0x82d01d20

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10997a40 // FUNCTION: SHH360 0x82d01d30
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10997a70 // FUNCTION: SHH360 0x82d01d40
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_FinisherB_GA, char_script_AxeHead) // FUNCTION: SHH 0x10997a90 // FUNCTION: SHH360 0x82d01d48
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_FinisherB_GA) // FUNCTION: SHH360 0x82d02618

// FUNCTION: SHH360 0x831b66e8 static ??__Eseq_AxeHead_Suspend_Grab_GA_inst@seq_AxeHead_Suspend_Grab_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6760 static ??__Eseq_AxeHead_Suspend_Loop_GA_inst@seq_AxeHead_Suspend_Loop_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b67d8 static ??__Eseq_AxeHead_Suspend_Release_GA_inst@seq_AxeHead_Suspend_Release_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6850 static ??__Eseq_AxeHead_Suspend_FinisherA_GA_inst@seq_AxeHead_Suspend_FinisherA_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b68c8 static ??__Eseq_AxeHead_Suspend_FinisherB_GA_inst@seq_AxeHead_Suspend_FinisherB_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2520 static ??__Fseq_AxeHead_Suspend_Grab_GA_inst@seq_AxeHead_Suspend_Grab_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2578 static ??__Fseq_AxeHead_Suspend_Loop_GA_inst@seq_AxeHead_Suspend_Loop_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f25d0 static ??__Fseq_AxeHead_Suspend_Release_GA_inst@seq_AxeHead_Suspend_Release_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2628 static ??__Fseq_AxeHead_Suspend_FinisherA_GA_inst@seq_AxeHead_Suspend_FinisherA_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2680 static ??__Fseq_AxeHead_Suspend_FinisherB_GA_inst@seq_AxeHead_Suspend_FinisherB_GA_namespace@@YAXXZ
