// SHV_BloodBoss_SeqGrapple.cpp
#include "SHV_BloodBossCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"
// flags: /D GCORE_IMPORT
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "IWoundManager.h"
#include "GO.h"
#include "ICameraAnim.h"


short sq_idx_BloodBoss_Quad_CeilingGrab_Dive;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, "BloodBoss_Quad_CeilingGrab_Dive", sq_idx_BloodBoss_Quad_CeilingGrab_Dive) // FUNCTION: SHH 0x1094cb80 // FUNCTION: SHH360 0x82ccbba0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingGrab_Dive) // FUNCTION: SHH 0x1094cbd0 // FUNCTION: SHH360 0x82cca898
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_falling);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_CeilingDiveGrab";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingGrab_Dive) // FUNCTION: SHH 0x1094cc20 // FUNCTION: SHH360 0x82cca8e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094cf40 // FUNCTION: SHH360 0x82cc9e48
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1094cf60 // FUNCTION: SHH360 0x82cc9e50


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SetQuadOnCeiling(false); c.Phys_ScaleMyGravity(1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftHand); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightHand); c.ClearImmunity(0); c.bCamResetAlready = false;) // FUNCTION: SHH 0x1094cfa0 // FUNCTION: SHH360 0x82cc9e78













	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Trans(sq_idx_BloodBoss_Quad_CeilingGrab_DiveFail, 0, 0, 0.0f, false);) // FUNCTION: SHH 0x1094d030 // FUNCTION: SHH360 0x82cc9f08


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x1094d070 // FUNCTION: SHH360 0x82cc9f30
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(50, 50, 0), c.FX_SpawnTransient(c.fxDustFall, TIDStringLiteral("IDS_FX_BB_CEILGRABDUST")); c.FX_AttachBone(c.fxDustFall, TIDStringLiteral("bind_hips"), false, 0); c.FX_SetOffset(c.fxDustFall, 0.0f, -305.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxDustFall, PEM_TRIGGER); c.SoundPlay(c.sfxCeilingBloodDrip, 1.0f);) // FUNCTION: SHH 0x1094d090 // FUNCTION: SHH360 0x82cc9f38





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(51, 51, 0),
		c.Hud_TriggerStrugglePrompt(6);
		c.AI_Offer_Dodge("DodgeRoll_BLR_NoStalk", 0, true);) // FUNCTION: SHH 0x1094d1c0 // FUNCTION: SHH360 0x82cca020
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(52, 89, -1), ) // FUNCTION: SHH 0x1094d200 // FUNCTION: SHH360 0x82cca070

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(90, 90, 0), c.Phys_ScaleMyGravity(0.0f);) // FUNCTION: SHH 0x1094d220 // FUNCTION: SHH360 0x82cca078

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(91, 91, 0), ) // FUNCTION: SHH 0x1094d250 // FUNCTION: SHH360 0x82cca088
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(92, 92, 0), c.Anim_SetSpeed(0.6f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 1.0f, 15.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 1.0f, 15.0f);) // FUNCTION: SHH 0x1094d270 // FUNCTION: SHH360 0x82cca090





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss, TFrameRangeCondition condition(93, -1, -1), ) // FUNCTION: SHH 0x1094d310 // FUNCTION: SHH360 0x82cca138
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingGrab_Dive, char_script_BloodBoss) // FUNCTION: SHH 0x1094d330 // FUNCTION: SHH360 0x82cca140
	int t = c.Anim_GetTick(0);
	if (t >= 82 || c.Target_IsSqCat(_sqcat_perfectDefense, -1))
	{
		c.Hud_UntriggerStrugglePrompt();
		c.AI_Offer_Dodge("DodgeRoll_BLR_NoStalk", 0, false);
	}
	if (c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.bCamResetAlready)
	{
		c.bCamResetAlready = true;
		c.ResetCamera(0.5f);
	}








SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingGrab_Dive) // FUNCTION: SHH360 0x82ccb700

short sq_idx_BloodBoss_Quad_CeilingGrab_DiveFail;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, "BloodBoss_Quad_CeilingGrab_DiveFail", sq_idx_BloodBoss_Quad_CeilingGrab_DiveFail) // FUNCTION: SHH 0x1094d3e0 // FUNCTION: SHH360 0x82ccb750

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingGrab_DiveFail) // FUNCTION: SHH 0x1094d430 // FUNCTION: SHH360 0x82ccabb8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_CeilingDiveGrab_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingGrab_DiveFail) // FUNCTION: SHH 0x1094d460 // FUNCTION: SHH360 0x82ccabd8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094d5e0 // FUNCTION: SHH360 0x82cca200
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_SetCharacterCollision(false); c.Phys_ScaleMyGravity(0.0f); if (c.bDisallowCombatCam) { c.bDisallowCombatCam = false; } c.Immunity(99, 1.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x1094d600 // FUNCTION: SHH360 0x82cca208











	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_SetCharacterCollision(true); c.Phys_ScaleMyGravity(1.0f); c.ClearImmunity(0);) // FUNCTION: SHH 0x1094d670 // FUNCTION: SHH360 0x82cca298






	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Blend(sq_idx_BloodBoss_Quad_Stunned, 0, 10, false);

		c.SwitchState(11, true);) // FUNCTION: SHH 0x1094d6b0 // FUNCTION: SHH360 0x82cca2e8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x1094d6f0 // FUNCTION: SHH360 0x82cca348
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TFrameRangeCondition condition(6, 6, 0), c.Phys_SetCharacterCollision(true); c.Phys_ScaleMyGravity(1.0f);) // FUNCTION: SHH 0x1094d710 // FUNCTION: SHH360 0x82cca350


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss, TFrameRangeCondition condition(7, -1, -1), ) // FUNCTION: SHH 0x1094d740 // FUNCTION: SHH360 0x82cca398
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingGrab_DiveFail, char_script_BloodBoss) // FUNCTION: SHH 0x1094d760 // FUNCTION: SHH360 0x82cca3a0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingGrab_DiveFail) // FUNCTION: SHH360 0x82ccb7b8

short sq_idx_BloodBoss_Quad_CeilingGrab_GA;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss, "BloodBoss_Quad_CeilingGrab_GA", sq_idx_BloodBoss_Quad_CeilingGrab_GA) // FUNCTION: SHH 0x1094d790 // FUNCTION: SHH360 0x82ccb808

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingGrab_GA) // FUNCTION: SHH 0x1094d7e0 // FUNCTION: SHH360 0x82ccad48
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_BB_Struggle_Into";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingGrab_GA) // FUNCTION: SHH 0x1094d810 // FUNCTION: SHH360 0x82ccb1e8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094d8f0 // FUNCTION: SHH360 0x82cca3a8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_BB_StruggleInto_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); c.Grapple_Grab(false, false, false); c.Grapple_FlipAttackerAndDefender(); c.Target_Trans("BloodBoss_Quad_CeilingGrab_GR", 0, 0, false, 0, 0.0f, false, 0); c.Phys_TurnOffAllCollisions(); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 0.05f);) // FUNCTION: SHH 0x1094d910 // FUNCTION: SHH360 0x82ccad70












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.AnimCam_Stop();

		c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x1094da30 // FUNCTION: SHH360 0x82cca3b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Trans(sq_idx_BloodBoss_Quad_Struggle_GA, 0, 1, 0.0f, false); c.FX_SpawnTransient(c.fxMouthBloodDrip, TIDStringLiteral("IDS_FX_BB_MOUTHBLOODDRIP")); c.FX_AttachBone(c.fxMouthBloodDrip, TIDStringLiteral("bind_jaw"), false, 0); c.FX_SetOffset(c.fxMouthBloodDrip, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxMouthBloodDrip, PEM_TRIGGER); c.SendTriggerEvent(0, false); c.Hud_TriggerStrugglePrompt(5); c.SoundPlay(c.sfxStruggleGrunt, 1.0f);) // FUNCTION: SHH 0x1094da70 // FUNCTION: SHH360 0x82cca3f8















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1094dbd0 // FUNCTION: SHH360 0x82cca520
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingGrab_GA, char_script_BloodBoss) // FUNCTION: SHH 0x1094dbf0 // FUNCTION: SHH360 0x82cca528

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingGrab_GA) // FUNCTION: SHH360 0x82ccb870

short sq_idx_BloodBoss_Quad_Struggle_GA;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss, "BloodBoss_Quad_Struggle_GA", sq_idx_BloodBoss_Quad_Struggle_GA) // FUNCTION: SHH 0x1094dc20 // FUNCTION: SHH360 0x82ccb8c0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Struggle_GA) // FUNCTION: SHH 0x1094dc70 // FUNCTION: SHH360 0x82ccae48
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_BB_OnTopStruggle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Struggle_GA) // FUNCTION: SHH 0x1094dca0 // FUNCTION: SHH360 0x82ccb2d8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094dd80 // FUNCTION: SHH360 0x82cca530
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_BB_OnTopStruggle_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); int t = c.Sequence_GetTick(0); c.Target_Trans("BloodBoss_Quad_Struggle_GR", 0, t, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x1094dda0 // FUNCTION: SHH360 0x82ccae70







	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop();) // FUNCTION: SHH 0x1094de90 // FUNCTION: SHH360 0x82cca538


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_StruggleFail_GA, 0, 0, false);) // FUNCTION: SHH 0x1094deb0 // FUNCTION: SHH360 0x82cca540


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1094dee0 // FUNCTION: SHH360 0x82cca560
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Struggle_GA, char_script_BloodBoss) // FUNCTION: SHH 0x1094df00 // FUNCTION: SHH360 0x82cca568
	c.FX_ScreenShake(0, 0.2f, 0.1f, 10.0f, 0.2f);
	if (c.Sequence_GetTick(0) == 0)
	{
		c.Trans(sq_idx_BloodBoss_Quad_StruggleSucceed_GA, 0, 0, 0.0f, false);
	}
	else if (c.Anim_GetSpeed(0) <= 0.3f)
	{
		c.Trans(sq_idx_BloodBoss_Quad_ReverseStruggle_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Struggle_GA) // FUNCTION: SHH360 0x82ccb928

short sq_idx_BloodBoss_Quad_ReverseStruggle_GA;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss, "BloodBoss_Quad_ReverseStruggle_GA", sq_idx_BloodBoss_Quad_ReverseStruggle_GA) // FUNCTION: SHH 0x1094dfd0 // FUNCTION: SHH360 0x82ccb978

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_ReverseStruggle_GA) // FUNCTION: SHH 0x1094e020 // FUNCTION: SHH360 0x82ccaf18
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_BB_OnTopStruggle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_ReverseStruggle_GA) // FUNCTION: SHH 0x1094e050 // FUNCTION: SHH360 0x82ccb3c8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094e130 // FUNCTION: SHH360 0x82cca658
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_BB_OnTopStruggle_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); c.Target_Trans("BloodBoss_Quad_ReverseStruggle_GR", 0, c.Sequence_GetTick(0), false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x1094e150 // FUNCTION: SHH360 0x82ccaf40






	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop();) // FUNCTION: SHH 0x1094e230 // FUNCTION: SHH360 0x82cca660


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_StruggleSucceed_GA, 0, 0, false);) // FUNCTION: SHH 0x1094e250 // FUNCTION: SHH360 0x82cca668


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x1094e280 // FUNCTION: SHH360 0x82cca688
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_ReverseStruggle_GA, char_script_BloodBoss) // FUNCTION: SHH 0x1094e2a0 // FUNCTION: SHH360 0x82cca690
	c.FX_ScreenShake(0, 0.2f, 0.1f, 10.0f, 0.2f);
	if (c.Sequence_GetTick(0) == 0)
	{
		c.Trans(sq_idx_BloodBoss_Quad_StruggleFail_GA, 0, 0, 0.0f, false);
	}
	else if (c.Anim_GetSpeed(0) <= 0.3f)
	{
		c.Trans(sq_idx_BloodBoss_Quad_Struggle_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_ReverseStruggle_GA) // FUNCTION: SHH360 0x82ccb9e0

short sq_idx_BloodBoss_Quad_StruggleFail_GA;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, "BloodBoss_Quad_StruggleFail_GA", sq_idx_BloodBoss_Quad_StruggleFail_GA) // FUNCTION: SHH 0x1094e370 // FUNCTION: SHH360 0x82ccba30

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StruggleFail_GA) // FUNCTION: SHH 0x1094e3c0 // FUNCTION: SHH360 0x82ccafe8
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_BB_Struggle_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StruggleFail_GA) // FUNCTION: SHH 0x1094e3f0 // FUNCTION: SHH360 0x82ccb4b8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094e550 // FUNCTION: SHH360 0x82cca780
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_BB_StruggleFail_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); c.FX_SendEvent(c.fxMouthBloodDrip, PEM_UNTRIGGER); c.SendTriggerEvent(0, true); c.Hud_UntriggerStrugglePrompt(); c.Target_Trans("BloodBoss_Quad_StruggleFail_GR", 0, 0, false, 0, 0.0f, false, 0); c.Phys_RestoreCollisions(); c.SoundStop(c.sfxStruggleGrunt);) // FUNCTION: SHH 0x1094e570 // FUNCTION: SHH360 0x82ccb010















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop();) // FUNCTION: SHH 0x1094e6a0 // FUNCTION: SHH360 0x82cca788


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x1094e6c0 // FUNCTION: SHH360 0x82cca790
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, TFrameRangeCondition condition(11, 11, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("CeilingGrabHeadBiteBlood"), TIDStringLiteral("bind_jaw"));) // FUNCTION: SHH 0x1094e6e0 // FUNCTION: SHH360 0x82cca798

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss, TFrameRangeCondition condition(12, -1, -1), ) // FUNCTION: SHH 0x1094e7d0 // FUNCTION: SHH360 0x82cca828
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StruggleFail_GA, char_script_BloodBoss) // FUNCTION: SHH 0x1094e7f0 // FUNCTION: SHH360 0x82cca830

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StruggleFail_GA) // FUNCTION: SHH360 0x82ccba98

short sq_idx_BloodBoss_Quad_StruggleSucceed_GA;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss, "BloodBoss_Quad_StruggleSucceed_GA", sq_idx_BloodBoss_Quad_StruggleSucceed_GA) // FUNCTION: SHH 0x1094e820 // FUNCTION: SHH360 0x82ccbae8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StruggleSucceed_GA) // FUNCTION: SHH 0x1094e870 // FUNCTION: SHH360 0x82ccb0e8
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_BB_Struggle_Suc";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StruggleSucceed_GA) // FUNCTION: SHH 0x1094e8a0 // FUNCTION: SHH360 0x82ccb610
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094e980 // FUNCTION: SHH360 0x82cca838
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_BB_StruggleSuc_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); c.FX_SendEvent(c.fxMouthBloodDrip, PEM_UNTRIGGER); c.SendTriggerEvent(0, true); c.Hud_UntriggerStrugglePrompt(); c.Target_Trans("BloodBoss_Quad_StruggleSucceed_GR", 0, 0, false, 0, 0.0f, false, 0); c.Phys_RestoreCollisions(); c.SoundStop(c.sfxStruggleGrunt);) // FUNCTION: SHH 0x1094e9a0 // FUNCTION: SHH360 0x82ccb110















#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop();) // FUNCTION: SHH360 0x82cca840
#else
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop(); c.bForceTaunt = true;) // FUNCTION: SHH 0x1094ead0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();
		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1094eb00 // FUNCTION: SHH360 0x82cca848
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1094eb30 // FUNCTION: SHH360 0x82cca888
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StruggleSucceed_GA, char_script_BloodBoss) // FUNCTION: SHH 0x1094eb50 // FUNCTION: SHH360 0x82cca890
SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StruggleSucceed_GA) // FUNCTION: SHH360 0x82ccbb50

// FUNCTION: SHH360 0x831aee58 static ??__Eseq_BloodBoss_Quad_CeilingGrab_Dive_inst@seq_BloodBoss_Quad_CeilingGrab_Dive_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aeed0 static ??__Eseq_BloodBoss_Quad_CeilingGrab_DiveFail_inst@seq_BloodBoss_Quad_CeilingGrab_DiveFail_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aef48 static ??__Eseq_BloodBoss_Quad_CeilingGrab_GA_inst@seq_BloodBoss_Quad_CeilingGrab_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aefc0 static ??__Eseq_BloodBoss_Quad_Struggle_GA_inst@seq_BloodBoss_Quad_Struggle_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af038 static ??__Eseq_BloodBoss_Quad_ReverseStruggle_GA_inst@seq_BloodBoss_Quad_ReverseStruggle_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af0b0 static ??__Eseq_BloodBoss_Quad_StruggleFail_GA_inst@seq_BloodBoss_Quad_StruggleFail_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831af128 static ??__Eseq_BloodBoss_Quad_StruggleSucceed_GA_inst@seq_BloodBoss_Quad_StruggleSucceed_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ecd00 static ??__Fseq_BloodBoss_Quad_CeilingGrab_Dive_inst@seq_BloodBoss_Quad_CeilingGrab_Dive_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ecd58 static ??__Fseq_BloodBoss_Quad_CeilingGrab_DiveFail_inst@seq_BloodBoss_Quad_CeilingGrab_DiveFail_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ecdb0 static ??__Fseq_BloodBoss_Quad_CeilingGrab_GA_inst@seq_BloodBoss_Quad_CeilingGrab_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ece08 static ??__Fseq_BloodBoss_Quad_Struggle_GA_inst@seq_BloodBoss_Quad_Struggle_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ece60 static ??__Fseq_BloodBoss_Quad_ReverseStruggle_GA_inst@seq_BloodBoss_Quad_ReverseStruggle_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eceb8 static ??__Fseq_BloodBoss_Quad_StruggleFail_GA_inst@seq_BloodBoss_Quad_StruggleFail_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ecf10 static ??__Fseq_BloodBoss_Quad_StruggleSucceed_GA_inst@seq_BloodBoss_Quad_StruggleSucceed_GA_namespace@@YAXXZ
