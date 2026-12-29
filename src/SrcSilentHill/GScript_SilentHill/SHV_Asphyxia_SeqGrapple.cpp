// SHV_Asphyxia_SeqGrapple.cpp
#include "SHV_AsphyxiaCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"







short sq_idx_Asph_Grab_Attempt;
SCRIPT_SEQUENCE(seq_Asph_Grab_Attempt, char_script_Asphyxia, "Asph_Grab_Attempt", sq_idx_Asph_Grab_Attempt) // FUNCTION: SHH 0x10a802d0 // FUNCTION: SHH360 0x82da8a70

SCRIPT_SEQUENCE_INIT(seq_Asph_Grab_Attempt) // FUNCTION: SHH 0x10a80320 // FUNCTION: SHH360 0x82da7d40
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Asph_Grab_Attempt";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Grab_Attempt) // FUNCTION: SHH 0x10a80350 // FUNCTION: SHH360 0x82da84a8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a80620 // FUNCTION: SHH360 0x82da7768
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 0.5f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a80640 // FUNCTION: SHH360 0x82da7770

	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a80680 // FUNCTION: SHH360 0x82da7798


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, false); c.Coll_EnableOffensive(c.m_capsule_DleftForearm_A, false); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_A, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a806b0 // FUNCTION: SHH360 0x82da77a8






	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(0, 53, -1), ) // FUNCTION: SHH 0x10a80740 // FUNCTION: SHH360 0x82da7838
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(54, 54, 0), c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, true); c.Coll_EnableOffensive(c.m_capsule_DleftForearm_A, true); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_A, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a80760 // FUNCTION: SHH360 0x82da7840



	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(55, 57, -1), ) // FUNCTION: SHH 0x10a807e0 // FUNCTION: SHH360 0x82da78c0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(58, 58, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10a80800 // FUNCTION: SHH360 0x82da78c8


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(59, 60, -1), ) // FUNCTION: SHH 0x10a80830 // FUNCTION: SHH360 0x82da78e0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(61, 61, 0), c.Coll_EnableOffensive(c.m_capsule_DrightForearm_A, false); c.Coll_EnableOffensive(c.m_capsule_DleftForearm_A, false); c.Coll_CapsuleScale(c.m_capsule_DrightForearm_A, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_DleftForearm_A, 1.0f, 1.0f); c.FX_SpawnTransient(c.fxAsphAttackEvent, TIDStringLiteral("IDS_FX_ASPHYXIA_BODYFALL")); c.FX_AttachBone(c.fxAsphAttackEvent, TIDStringLiteral("jaw"), false, 0); c.FX_SetOffset(c.fxAsphAttackEvent, 0.0f, -15.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxAsphAttackEvent, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("jaw"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f); c.ClearImmunity(0);) // FUNCTION: SHH 0x10a80850 // FUNCTION: SHH360 0x82da7d68







	SCRIPT_SEQUENCE_EVENT(seq_Asph_Grab_Attempt, char_script_Asphyxia, TFrameRangeCondition condition(62, -1, -1), ) // FUNCTION: SHH 0x10a80ba0 // FUNCTION: SHH360 0x82da78e8
SCRIPT_SEQUENCE_TICK(seq_Asph_Grab_Attempt, char_script_Asphyxia) // FUNCTION: SHH 0x10a80bc0 // FUNCTION: SHH360 0x82da78f0
	c.Melee_OfferPerfectDefense("DodgeRoll_L", 35, 45, 10);

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Grab_Attempt) // FUNCTION: SHH360 0x82da8740



short sq_idx_GA_Asph_Grapple;
SCRIPT_SEQUENCE(seq_GA_Asph_Grapple, char_script_Asphyxia, "GA_Asph_Grapple", sq_idx_GA_Asph_Grapple) // FUNCTION: SHH 0x10a80c00 // FUNCTION: SHH360 0x82da8790
SCRIPT_SEQUENCE_INIT(seq_GA_Asph_Grapple) // FUNCTION: SHH 0x10a80c50 // FUNCTION: SHH360 0x82da7f18
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_Asph_Strug";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Asph_Grapple) // FUNCTION: SHH 0x10a80c80 // FUNCTION: SHH360 0x82da7f40
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Grapple, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a80d40 // FUNCTION: SHH360 0x82da7938
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Grapple, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false); c.DisplayButtonPressPrompt(true, -1); c.nLastCameraPath = c.AnimCam_RandomPlay(c.CAM_Asph_Strug, 0.0f, 0.0f, false, ITP_NONE, false);) // FUNCTION: SHH 0x10a80d60 // FUNCTION: SHH360 0x82da7940



	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Grapple, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10a80dc0 // FUNCTION: SHH360 0x82da79b8

	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Grapple, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a80de0 // FUNCTION: SHH360 0x82da79c8
SCRIPT_SEQUENCE_TICK(seq_GA_Asph_Grapple, char_script_Asphyxia) // FUNCTION: SHH 0x10a80e00 // FUNCTION: SHH360 0x82da79d0

SCRIPT_SEQUENCE_INSTANCE(seq_GA_Asph_Grapple) // FUNCTION: SHH360 0x82da87f8



short sq_idx_GA_Asph_GrappleP2;
SCRIPT_SEQUENCE(seq_GA_Asph_GrappleP2, char_script_Asphyxia, "GA_Asph_GrappleP2", sq_idx_GA_Asph_GrappleP2) // FUNCTION: SHH 0x10a80e30 // FUNCTION: SHH360 0x82da8848
SCRIPT_SEQUENCE_INIT(seq_GA_Asph_GrappleP2) // FUNCTION: SHH 0x10a80e80 // FUNCTION: SHH360 0x82da8018
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_Asph_Strug_P2";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Asph_GrappleP2) // FUNCTION: SHH 0x10a80eb0 // FUNCTION: SHH360 0x82da8040
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_GrappleP2, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a80f70 // FUNCTION: SHH360 0x82da79d8
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_GrappleP2, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nLastCameraPath = c.AnimCam_RandomPlay(c.CAM_Asph_StrugP2, 0.0f, 0.0f, false, ITP_NONE, false);) // FUNCTION: SHH 0x10a80f90 // FUNCTION: SHH360 0x82da79e0









	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_GrappleP2, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10a80fe0 // FUNCTION: SHH360 0x82da7a30

	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_GrappleP2, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a81000 // FUNCTION: SHH360 0x82da7a40
SCRIPT_SEQUENCE_TICK(seq_GA_Asph_GrappleP2, char_script_Asphyxia) // FUNCTION: SHH 0x10a81020 // FUNCTION: SHH360 0x82da7a48

SCRIPT_SEQUENCE_INSTANCE(seq_GA_Asph_GrappleP2) // FUNCTION: SHH360 0x82da88b0



short sq_idx_GA_Asph_Strug_Lose;
SCRIPT_SEQUENCE(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, "GA_Asph_Strug_Lose", sq_idx_GA_Asph_Strug_Lose) // FUNCTION: SHH 0x10a81050 // FUNCTION: SHH360 0x82da8900
SCRIPT_SEQUENCE_INIT(seq_GA_Asph_Strug_Lose) // FUNCTION: SHH 0x10a810a0 // FUNCTION: SHH360 0x82da8118
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_Asph_Strug_Lose";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Asph_Strug_Lose) // FUNCTION: SHH 0x10a810d0 // FUNCTION: SHH360 0x82da8140
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a812e0 // FUNCTION: SHH360 0x82da7a50
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.CAM_Asph_Strug_Lose, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_NONE, false);) // FUNCTION: SHH 0x10a81300 // FUNCTION: SHH360 0x82da7a58









	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a81360 // FUNCTION: SHH360 0x82da7ac0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TFrameRangeCondition condition(0, 41, -1), ) // FUNCTION: SHH 0x10a81390 // FUNCTION: SHH360 0x82da7b00
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TFrameRangeCondition condition(42, 42, 0), c.FX_SpawnTransient(c.fxAsphAttackEvent, TIDStringLiteral("IDS_FX_ASPHYXIA_FACEHUG")); c.FX_AttachBone(c.fxAsphAttackEvent, TIDStringLiteral("jaw"), false, 0); c.FX_SendEvent(c.fxAsphAttackEvent, PEM_TRIGGER);) // FUNCTION: SHH 0x10a813b0 // FUNCTION: SHH360 0x82da7b08

	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TFrameRangeCondition condition(43, 179, -1), ) // FUNCTION: SHH 0x10a81490 // FUNCTION: SHH360 0x82da7ba8
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TFrameRangeCondition condition(180, 180, 0), c.FX_SendEvent(c.fxAsphAttackEvent, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10a814b0 // FUNCTION: SHH360 0x82da7bb0

	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Lose, char_script_Asphyxia, TFrameRangeCondition condition(181, -1, -1), ) // FUNCTION: SHH 0x10a814e0 // FUNCTION: SHH360 0x82da7bc0
SCRIPT_SEQUENCE_TICK(seq_GA_Asph_Strug_Lose, char_script_Asphyxia) // FUNCTION: SHH 0x10a81500 // FUNCTION: SHH360 0x82da7bc8

SCRIPT_SEQUENCE_INSTANCE(seq_GA_Asph_Strug_Lose) // FUNCTION: SHH360 0x82da8968



short sq_idx_GA_Asph_Strug_Win;
SCRIPT_SEQUENCE(seq_GA_Asph_Strug_Win, char_script_Asphyxia, "GA_Asph_Strug_Win", sq_idx_GA_Asph_Strug_Win) // FUNCTION: SHH 0x10a81530 // FUNCTION: SHH360 0x82da89b8
SCRIPT_SEQUENCE_INIT(seq_GA_Asph_Strug_Win) // FUNCTION: SHH 0x10a81580 // FUNCTION: SHH360 0x82da8328
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_Asph_Strug_Win";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Asph_Strug_Win) // FUNCTION: SHH 0x10a815b0 // FUNCTION: SHH360 0x82da8350
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Win, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a81710 // FUNCTION: SHH360 0x82da7bd0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Win, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.CAM_Asph_Strug_Win, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_NONE, false);) // FUNCTION: SHH 0x10a81730 // FUNCTION: SHH360 0x82da7bd8









	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Win, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.AnimCam_Stop();
		c.Grapple_Release();

		c.Blend(sq_idx_Asph_Taunt2, 10, 0, false);) // FUNCTION: SHH 0x10a81790 // FUNCTION: SHH360 0x82da7c40
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Win, char_script_Asphyxia, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10a817d0 // FUNCTION: SHH360 0x82da7c98
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Win, char_script_Asphyxia, TFrameRangeCondition condition(19, 19, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("PipeBlood"), TIDStringLiteral("leftBreast_A"));) // FUNCTION: SHH 0x10a817f0 // FUNCTION: SHH360 0x82da7ca0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Asph_Strug_Win, char_script_Asphyxia, TFrameRangeCondition condition(20, -1, -1), ) // FUNCTION: SHH 0x10a818e0 // FUNCTION: SHH360 0x82da7d30
SCRIPT_SEQUENCE_TICK(seq_GA_Asph_Strug_Win, char_script_Asphyxia) // FUNCTION: SHH 0x10a81900 // FUNCTION: SHH360 0x82da7d38

SCRIPT_SEQUENCE_INSTANCE(seq_GA_Asph_Strug_Win) // FUNCTION: SHH360 0x82da8a20

// FUNCTION: SHH360 0x831ca038 static ??__Eseq_Asph_Grab_Attempt_inst@seq_Asph_Grab_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca0b0 static ??__Eseq_GA_Asph_Grapple_inst@seq_GA_Asph_Grapple_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca128 static ??__Eseq_GA_Asph_GrappleP2_inst@seq_GA_Asph_GrappleP2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca1a0 static ??__Eseq_GA_Asph_Strug_Lose_inst@seq_GA_Asph_Strug_Lose_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca218 static ??__Eseq_GA_Asph_Strug_Win_inst@seq_GA_Asph_Strug_Win_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300998 static ??__Fseq_Asph_Grab_Attempt_inst@seq_Asph_Grab_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x833009f0 static ??__Fseq_GA_Asph_Grapple_inst@seq_GA_Asph_Grapple_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300a48 static ??__Fseq_GA_Asph_GrappleP2_inst@seq_GA_Asph_GrappleP2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300aa0 static ??__Fseq_GA_Asph_Strug_Lose_inst@seq_GA_Asph_Strug_Lose_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300af8 static ??__Fseq_GA_Asph_Strug_Win_inst@seq_GA_Asph_Strug_Win_namespace@@YAXXZ
