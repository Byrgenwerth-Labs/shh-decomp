// SHV_BloodBoss_SeqGrappleReact.cpp
#include "SHV_BloodBossCharacter.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "GO.h"
#include "ICameraAnim.h"
#include "AutoGenCharSeq.h"



short sq_idx_BloodBoss_Pipe_BiPry_Into_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, "BloodBoss_Pipe_BiPry_Into_GR", sq_idx_BloodBoss_Pipe_BiPry_Into_GR) // FUNCTION: SHH 0x1094f380 // FUNCTION: SHH360 0x82ccce90

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Pipe_BiPry_Into_GR) // FUNCTION: SHH 0x1094f3d0 // FUNCTION: SHH360 0x82ccc2b8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Pipe_BB_Pry";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Pipe_BiPry_Into_GR) // FUNCTION: SHH 0x1094f410 // FUNCTION: SHH360 0x82ccc2f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094f5f0 // FUNCTION: SHH360 0x82ccbc08
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_ALX_Pipe_BiPry_Into_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x1094f610 // FUNCTION: SHH360 0x82ccbc10





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x1094f660 // FUNCTION: SHH360 0x82ccbc70
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TFrameRangeCondition condition(46, 46, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x800, TIDStringLiteral("FirstBackPipeImpact"), TIDStringLiteral("bind_torsoHeart")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x800, TIDStringLiteral("Bullet"), TIDStringLiteral("bind_torsoHeart"));) // FUNCTION: SHH 0x1094f680 // FUNCTION: SHH360 0x82ccbc78


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TFrameRangeCondition condition(47, 103, -1), ) // FUNCTION: SHH 0x1094f820 // FUNCTION: SHH360 0x82ccbd80
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TFrameRangeCondition condition(104, 104, 0), c.Hud_TriggerStrugglePrompt(5);) // FUNCTION: SHH 0x1094f840 // FUNCTION: SHH360 0x82ccbd88

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss, TFrameRangeCondition condition(105, 120, -1), ) // FUNCTION: SHH 0x1094f860 // FUNCTION: SHH360 0x82ccbd98
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Pipe_BiPry_Into_GR, char_script_BloodBoss) // FUNCTION: SHH 0x1094f880 // FUNCTION: SHH360 0x82ccbda0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Pipe_BiPry_Into_GR) // FUNCTION: SHH360 0x82cccb60

short sq_idx_BloodBoss_Pipe_BiPry_Struggle_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, "BloodBoss_Pipe_BiPry_Struggle_GR", sq_idx_BloodBoss_Pipe_BiPry_Struggle_GR) // FUNCTION: SHH 0x1094f8b0 // FUNCTION: SHH360 0x82cccbb0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Pipe_BiPry_Struggle_GR) // FUNCTION: SHH 0x1094f900 // FUNCTION: SHH360 0x82ccc4c8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Pipe_BB_Pry";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Pipe_BiPry_Struggle_GR) // FUNCTION: SHH 0x1094f940 // FUNCTION: SHH360 0x82ccc500
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094fb50 // FUNCTION: SHH360 0x82ccbda8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nLastCameraPath = c.AnimCam_PreferLastPath(c.GA_ALX_Pipe_BiPry_Into_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1094fb70 // FUNCTION: SHH360 0x82ccbdb0



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.AnimCam_Stop();

		c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x1094fbc0 // FUNCTION: SHH360 0x82ccbe08
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TFrameRangeCondition condition(121, 180, -1), ) // FUNCTION: SHH 0x1094fbf0 // FUNCTION: SHH360 0x82ccbe40
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TFrameRangeCondition condition(181, 181, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x800, TIDStringLiteral("BiBackPryHoldBlood"), TIDStringLiteral("bind_torsoHeart"));) // FUNCTION: SHH 0x1094fc10 // FUNCTION: SHH360 0x82ccbe48

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TFrameRangeCondition condition(182, 307, -1), ) // FUNCTION: SHH 0x1094fd00 // FUNCTION: SHH360 0x82ccbed8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TFrameRangeCondition condition(308, 308, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x800, TIDStringLiteral("BiBackPipeDamage"), TIDStringLiteral("bind_torsoHeart")); c.PlayLayeredSequence(sq_idx_BloodBoss_HeartBeat_Layer, 26, 0, 0, 0, 0.0f, false);) // FUNCTION: SHH 0x1094fd20 // FUNCTION: SHH360 0x82ccbee0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss, TFrameRangeCondition condition(309, -1, -1), ) // FUNCTION: SHH 0x1094fe30 // FUNCTION: SHH360 0x82ccbfa0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Pipe_BiPry_Struggle_GR, char_script_BloodBoss) // FUNCTION: SHH 0x1094fe50 // FUNCTION: SHH360 0x82ccbfa8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Pipe_BiPry_Struggle_GR) // FUNCTION: SHH360 0x82cccc18

short sq_idx_BloodBoss_Pipe_BiPry_Suc_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Pipe_BiPry_Suc_GR, char_script_BloodBoss, "BloodBoss_Pipe_BiPry_Suc_GR", sq_idx_BloodBoss_Pipe_BiPry_Suc_GR) // FUNCTION: SHH 0x1094fe80 // FUNCTION: SHH360 0x82cccc68

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Pipe_BiPry_Suc_GR) // FUNCTION: SHH 0x1094fed0 // FUNCTION: SHH360 0x82ccc6f0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Pipe_BB_Pry_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Pipe_BiPry_Suc_GR) // FUNCTION: SHH 0x1094ff10 // FUNCTION: SHH360 0x82ccc728
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Suc_GR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094ffd0 // FUNCTION: SHH360 0x82ccbfb0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Suc_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bBiStunTwoPast = true; c.iBiStunBackHits = 0; c.bStayStunned = false; c.bBipedCanPry = false; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PipeDamage"), TIDStringLiteral("bind_head")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x8000, TIDStringLiteral("PipeDamage"), TIDStringLiteral("bind_hips"));) // FUNCTION: SHH 0x1094fff0 // FUNCTION: SHH360 0x82ccbfb8









	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Suc_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109501c0 // FUNCTION: SHH360 0x82ccc0e0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Suc_GR, char_script_BloodBoss, TFrameRangeCondition condition(0, 75, -1), ) // FUNCTION: SHH 0x109501f0 // FUNCTION: SHH360 0x82ccc0f0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Pipe_BiPry_Suc_GR, char_script_BloodBoss) // FUNCTION: SHH 0x10950210 // FUNCTION: SHH360 0x82ccc0f8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Pipe_BiPry_Suc_GR) // FUNCTION: SHH360 0x82ccccd0

short sq_idx_BloodBoss_Pipe_BiPry_Fail_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss, "BloodBoss_Pipe_BiPry_Fail_GR", sq_idx_BloodBoss_Pipe_BiPry_Fail_GR) // FUNCTION: SHH 0x10950240 // FUNCTION: SHH360 0x82cccd20

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Pipe_BiPry_Fail_GR) // FUNCTION: SHH 0x10950290 // FUNCTION: SHH360 0x82ccc808
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Pipe_BB_Pry_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Pipe_BiPry_Fail_GR) // FUNCTION: SHH 0x109502d0 // FUNCTION: SHH360 0x82ccca68
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109503b0 // FUNCTION: SHH360 0x82ccc100
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Health_RestorePoints(60.0f); c.bStayStunned = false; c.bBipedCanPry = false; TAnimatedCameraPotentialPathSet pathSet(c.GA_ALX_Pipe_BiPry_Fail_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet);) // FUNCTION: SHH360 0x82ccc840
#else
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Health_RestorePoints(35.0f); c.bStayStunned = false; c.bBipedCanPry = false; TAnimatedCameraPotentialPathSet pathSet(c.GA_ALX_Pipe_BiPry_Fail_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet);) // FUNCTION: SHH 0x109503d0
#endif






	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop();) // FUNCTION: SHH 0x109504b0 // FUNCTION: SHH360 0x82ccc108


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109504d0 // FUNCTION: SHH360 0x82ccc110


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss, TFrameRangeCondition condition(0, 160, -1), ) // FUNCTION: SHH 0x10950500 // FUNCTION: SHH360 0x82ccc120
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Pipe_BiPry_Fail_GR, char_script_BloodBoss) // FUNCTION: SHH 0x10950520 // FUNCTION: SHH360 0x82ccc128

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Pipe_BiPry_Fail_GR) // FUNCTION: SHH360 0x82cccd88

short sq_idx_BloodBoss_Pipe_QuadStunStab_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, "BloodBoss_Pipe_QuadStunStab_GR", sq_idx_BloodBoss_Pipe_QuadStunStab_GR) // FUNCTION: SHH 0x10950550 // FUNCTION: SHH360 0x82cccdd8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Pipe_QuadStunStab_GR) // FUNCTION: SHH 0x109505a0 // FUNCTION: SHH360 0x82ccc8c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Pipe_BB_SemiFin_Att";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Pipe_QuadStunStab_GR) // FUNCTION: SHH 0x109505e0 // FUNCTION: SHH360 0x82ccc8f8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10950760 // FUNCTION: SHH360 0x82ccc130
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bStayStunned = false; if (c.bQuadStunOnePast && c.bQuadStunTwoPast) { c.BloodBoss_TriggerCine(2); c.Death_KillCharacter(false); } else { c.AnimCam_RandomPlay(c.GA_ALX_Pipe_QuadHeartStab_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); } c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10950780 // FUNCTION: SHH360 0x82ccc138

















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), if (!c.bQuadStunOnePast) { c.bQuadStunOnePast = true; } else { if (!c.bQuadStunTwoPast) { c.bQuadStunTwoPast = true; } } c.AnimCam_Stop();) // FUNCTION: SHH 0x10950800 // FUNCTION: SHH360 0x82ccc1c8











	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10950850 // FUNCTION: SHH360 0x82ccc200


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10950880 // FUNCTION: SHH360 0x82ccc210
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TFrameRangeCondition condition(50, 50, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x800, TIDStringLiteral("QuadHeartStabBlood"), TIDStringLiteral("bind_torsoHeart"));) // FUNCTION: SHH 0x109508a0 // FUNCTION: SHH360 0x82ccc218


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10950990 // FUNCTION: SHH360 0x82ccc2a8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Pipe_QuadStunStab_GR, char_script_BloodBoss) // FUNCTION: SHH 0x109509b0 // FUNCTION: SHH360 0x82ccc2b0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Pipe_QuadStunStab_GR) // FUNCTION: SHH360 0x82ccce40

// FUNCTION: SHH360 0x831af1a0 static ??__Eseq_BloodBoss_Pipe_BiPry_Into_GR_inst@seq_BloodBoss_Pipe_BiPry_Into_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af218 static ??__Eseq_BloodBoss_Pipe_BiPry_Struggle_GR_inst@seq_BloodBoss_Pipe_BiPry_Struggle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af290 static ??__Eseq_BloodBoss_Pipe_BiPry_Suc_GR_inst@seq_BloodBoss_Pipe_BiPry_Suc_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af308 static ??__Eseq_BloodBoss_Pipe_BiPry_Fail_GR_inst@seq_BloodBoss_Pipe_BiPry_Fail_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af380 static ??__Eseq_BloodBoss_Pipe_QuadStunStab_GR_inst@seq_BloodBoss_Pipe_QuadStunStab_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ecf68 static ??__Fseq_BloodBoss_Pipe_BiPry_Into_GR_inst@seq_BloodBoss_Pipe_BiPry_Into_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ecfc0 static ??__Fseq_BloodBoss_Pipe_BiPry_Struggle_GR_inst@seq_BloodBoss_Pipe_BiPry_Struggle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed018 static ??__Fseq_BloodBoss_Pipe_BiPry_Suc_GR_inst@seq_BloodBoss_Pipe_BiPry_Suc_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed070 static ??__Fseq_BloodBoss_Pipe_BiPry_Fail_GR_inst@seq_BloodBoss_Pipe_BiPry_Fail_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ed0c8 static ??__Fseq_BloodBoss_Pipe_QuadStunStab_GR_inst@seq_BloodBoss_Pipe_QuadStunStab_GR_namespace@@YAXXZ
