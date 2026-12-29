// cwd-x360: SrcSilentHill\GScript_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <SrcCore\GCore\GObjects\ICameraAnim.h>
#else
#include "ICameraAnim.h"
#endif
// SHV_Alex_SeqIMS.cpp
// flags: /D GCORE_IMPORT
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "SHV_AlexCharacter.h"
#include "AutoGenCharSeq.h"
static bool s_bGurneyEnter = true; static bool s_bGurneyPrompt = true;
static bool s_bChairEnter = true; static bool s_bChairPrompt = true;
short sq_idx_Gurney_Struggle_Pre_Idle;
SCRIPT_SEQUENCE(seq_Gurney_Struggle_Pre_Idle, char_script_Alex, "Gurney_Struggle_Pre_Idle", sq_idx_Gurney_Struggle_Pre_Idle) // FUNCTION: SHH 0x10bc9300 // FUNCTION: SHH360 0x82e8d7e8
SCRIPT_SEQUENCE_INIT(seq_Gurney_Struggle_Pre_Idle) // FUNCTION: SHH 0x10bc9350 // FUNCTION: SHH360 0x82e8bfb0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_gurney_struggle_idle";
SCRIPT_SEQUENCE_EVENTS(seq_Gurney_Struggle_Pre_Idle) // FUNCTION: SHH 0x10bc9390 // FUNCTION: SHH360 0x82e8bfe8
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Pre_Idle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc9430 // FUNCTION: SHH360 0x82e8a720
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Pre_Idle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Flashlight_Enable(false);) // FUNCTION: SHH 0x10bc9450 // FUNCTION: SHH360 0x82e8a728
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Pre_Idle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc9470 // FUNCTION: SHH360 0x82e8a738
SCRIPT_SEQUENCE_TICK(seq_Gurney_Struggle_Pre_Idle, char_script_Alex) // FUNCTION: SHH 0x10bc9490 // FUNCTION: SHH360 0x82e8a740
SCRIPT_SEQUENCE_INSTANCE(seq_Gurney_Struggle_Pre_Idle)
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/EGInterface.h"

short sq_idx_Gurney_Struggle_Idle;
SCRIPT_SEQUENCE(seq_Gurney_Struggle_Idle, char_script_Alex, "Gurney_Struggle_Idle", sq_idx_Gurney_Struggle_Idle) // FUNCTION: SHH 0x10bc94c0 // FUNCTION: SHH360 0x82e8d0b8




SCRIPT_SEQUENCE_INIT(seq_Gurney_Struggle_Idle) // FUNCTION: SHH 0x10bc9510 // FUNCTION: SHH360 0x82e8c0a8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_gurney_struggle_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Gurney_Struggle_Idle) // FUNCTION: SHH 0x10bc9550 // FUNCTION: SHH360 0x82e8cdc0
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Idle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc9610 // FUNCTION: SHH360 0x82e8a748
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Idle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), if (s_bGurneyEnter) { c.FV.PlayerInputBlocked = true; c.tTimeInIMSTimer = 0; s_bGurneyEnter = false; } if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_IMS_ALX_Gurney_Struggle_Idle); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); c.AnimCam_SetLooping(true); } c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x10bc9630 // FUNCTION: SHH360 0x82e8c0e0




















	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Idle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), s_bGurneyEnter = true; s_bGurneyPrompt = true; c.bGurneyIdleStartedOnce = true;) // FUNCTION: SHH 0x10bc97f0 // STUB: SHH360 0x82e8a750


	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Idle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc9820 // FUNCTION: SHH360 0x82e8a770
SCRIPT_SEQUENCE_TICK(seq_Gurney_Struggle_Idle, char_script_Alex) // FUNCTION: SHH 0x10bc9840 // FUNCTION: SHH360 0x82e8a778
	c.tTimeInIMSTimer++;
	if (c.bGurneyIdleStartedOnce || c.tTimeInIMSTimer.time > 11.0)
	{
		c.bGurneyIdleStartedOnce = true;
		if (s_bGurneyPrompt)
		{
			c.Hud_TriggerStrugglePrompt(STRUGGLE_COMMAND(5));
			s_bGurneyPrompt = false;
		}
		if (c.gbCommand_WasOn(STRUGGLE_COMMAND(5), 5, 0, 2))
			c.IMS_SwitchState("Struggle", "attachmentPoint1", false);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Gurney_Struggle_Idle)



short sq_idx_Gurney_Struggle;
SCRIPT_SEQUENCE(seq_Gurney_Struggle, char_script_Alex, "Gurney_Struggle", sq_idx_Gurney_Struggle) // FUNCTION: SHH 0x10bc9980 // FUNCTION: SHH360 0x82e8d170

SCRIPT_SEQUENCE_INIT(seq_Gurney_Struggle) // FUNCTION: SHH 0x10bc99d0 // FUNCTION: SHH360 0x82e8c1e8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "IMS_ALX_Gurney_Struggle";

SCRIPT_SEQUENCE_EVENTS(seq_Gurney_Struggle) // FUNCTION: SHH 0x10bc9a00 // FUNCTION: SHH360 0x82e8ce98
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc9ac0 // FUNCTION: SHH360 0x82e8a848
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_IMS_ALX_Gurney_Struggle); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); c.AnimCam_SetLooping(true); }) // FUNCTION: SHH 0x10bc9ae0 // FUNCTION: SHH360 0x82e8c210









	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Success", "attachmentPoint1", false);) // FUNCTION: SHH 0x10bc9c60 // FUNCTION: SHH360 0x82e8a850


	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc9c90 // FUNCTION: SHH360 0x82e8a870
SCRIPT_SEQUENCE_TICK(seq_Gurney_Struggle, char_script_Alex) // FUNCTION: SHH 0x10bc9cb0 // FUNCTION: SHH360 0x82e8a878
	if (c.Sequence_GetTick(0) > 15 && !c.gbCommand_WasOn(STRUGGLE_COMMAND(5), 15, 0, 2))
		c.IMS_SwitchState("Idle", "attachmentPoint1", false);

SCRIPT_SEQUENCE_INSTANCE(seq_Gurney_Struggle)



short sq_idx_Gurney_Struggle_Success;
SCRIPT_SEQUENCE(seq_Gurney_Struggle_Success, char_script_Alex, "Gurney_Struggle_Success", sq_idx_Gurney_Struggle_Success) // FUNCTION: SHH 0x10bc9d60 // FUNCTION: SHH360 0x82e8d228

SCRIPT_SEQUENCE_INIT(seq_Gurney_Struggle_Success) // FUNCTION: SHH 0x10bc9db0 // FUNCTION: SHH360 0x82e8c2f8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_gurney_struggle_suc";

SCRIPT_SEQUENCE_EVENTS(seq_Gurney_Struggle_Success) // FUNCTION: SHH 0x10bc9de0 // FUNCTION: SHH360 0x82e8cf70
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Success, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc9ec0 // FUNCTION: SHH360 0x82e8a8f8
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Success, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Hud_UntriggerStrugglePrompt(); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_IMS_ALX_Gurney_Struggle_Success); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); c.AnimCam_SetLooping(true); }) // FUNCTION: SHH 0x10bc9ee0 // FUNCTION: SHH360 0x82e8c320











	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Success, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bca060 // FUNCTION: SHH360 0x82e8a900


	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Success, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.FV.PlayerInputBlocked = false;) // FUNCTION: SHH 0x10bca090 // FUNCTION: SHH360 0x82e8a910
	SCRIPT_SEQUENCE_EVENT(seq_Gurney_Struggle_Success, char_script_Alex, TFrameRangeCondition condition(0, 445, -1), ) // FUNCTION: SHH 0x10bca0b0 // FUNCTION: SHH360 0x82e8a920
SCRIPT_SEQUENCE_TICK(seq_Gurney_Struggle_Success, char_script_Alex) // FUNCTION: SHH 0x10bca0d0 // FUNCTION: SHH360 0x82e8a928

SCRIPT_SEQUENCE_INSTANCE(seq_Gurney_Struggle_Success)










short sq_idx_IMS_Alex_Chair_Idle_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex, "IMS_Alex_Chair_Idle_GA", sq_idx_IMS_Alex_Chair_Idle_GA) // FUNCTION: SHH 0x10bca100 // FUNCTION: SHH360 0x82e8d2e0




SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Chair_Idle_GA) // FUNCTION: SHH 0x10bca150 // FUNCTION: SHH360 0x82e8c410
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_looped);
	m_speed = 1.0f;
	m_animName = "IMS_TortureChairS1_Drill_Alex";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Chair_Idle_GA) // FUNCTION: SHH 0x10bca1b0 // FUNCTION: SHH360 0x82e8c460
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bca270 // FUNCTION: SHH360 0x82e8a930
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),
		if (s_bChairEnter) { c.FV.PlayerInputBlocked = true; s_bChairEnter = false; }
		c.AnimCam_StandardPlay(c.IMS_TortureChairS1_Drill_Cam, 0.0f, 0.0f, false, ITP_NONE, true);
		c.FX_SpawnTransient(c.fxLegBlood, TIDStringLiteral("IDS_FX_BLOOD_SPRAY06"));
		c.FX_AttachBone(c.fxLegBlood, TIDStringLiteral("bind_leftUpLegroll"), false, 0);
		c.FX_SetOffset(c.fxLegBlood, -2.0f, 4.0f, 2.0f, 0.0f, 0.0f, 0.0f, 1);
		c.FX_SendEvent(c.fxLegBlood, PEM_TRIGGER);
		c.Target_SetTarget(0x293c);
		c.stalkTarget = 0x293c;
		c.Target_Trans("IMS_Alex_Chair_Idle_GR", 0, c.Sequence_GetTick(0), false, c.stalkTarget, 0.0f, false, 0);
		c.Grapple_Grab(false, false, false);)
#else
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),
		if (!c.unk16F0) { c.SoundPlay(c.sfxTortureChairDrilling, 1.0f); c.unk16F0 = true; }
		if (s_bChairEnter) { c.FV.PlayerInputBlocked = true; s_bChairEnter = false; }
		c.AnimCam_StandardPlay(c.IMS_TortureChairS1_Drill_Cam, 0.0f, 0.0f, false, ITP_NONE, true);
		c.FX_SpawnTransient(c.fxLegBlood, TIDStringLiteral("IDS_FX_BLOOD_SPRAY06"));
		c.FX_AttachBone(c.fxLegBlood, TIDStringLiteral("bind_leftUpLegroll"), false, 0);
		c.FX_SetOffset(c.fxLegBlood, -2.0f, 4.0f, 2.0f, 0.0f, 0.0f, 0.0f, 1);
		c.FX_SendEvent(c.fxLegBlood, PEM_TRIGGER);
		c.Target_SetTarget(0x293c);
		c.stalkTarget = 0x293c;
		c.Target_Trans("IMS_Alex_Chair_Idle_GR", 0, c.Sequence_GetTick(0), false, c.stalkTarget, 0.0f, false, 0);
		c.Grapple_Grab(false, false, false);) // FUNCTION: SHH 0x10bca290 // FUNCTION: SHH360 0x82e8a938
#endif







#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), s_bChairEnter = true; s_bChairPrompt = true;
		if (c.SoundIsPlaying(c.sfxTortureChairDrilling))
			c.SoundStop(c.sfxTortureChairDrilling);) // FUNCTION: SHH360 0x82e8aaa8
#else
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), s_bChairEnter = true; s_bChairPrompt = true;) // FUNCTION: SHH 0x10bca480
#endif







	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bca4b0 // FUNCTION: SHH360 0x82e8ab08
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Chair_Idle_GA, char_script_Alex) // FUNCTION: SHH 0x10bca4d0 // FUNCTION: SHH360 0x82e8ab10
#ifdef _XBOX
	if (!c.SoundIsPlaying(c.sfxTortureChairDrilling))
		c.SoundPlay(c.sfxTortureChairDrilling, 1.0f);
#endif
	c.Damage(0.25f, 0);
	c.tTimeInIMSTimer++;
	if (c.Health_GetPoints() <= 2.0f)
	{
		c.FX_SendEvent(c.fxLegBlood, PEM_UNTRIGGER);
		c.Damage_Target(10000.0f, 0, 0x293c);
		c.Health_SetAmount(2.0f);
#ifdef _XBOX
		c.IMS_SwitchState("AlexDiesStage1", "attachmentPoint1", false);
		c.SoundStop(c.sfxTortureChairStanding);
#else
		c.SoundStop(c.sfxTortureChairDrilling);
		c.IMS_SwitchState("AlexDiesStage1", "attachmentPoint1", false);
#endif
		c.Hud_DeactivateHealthBar();
		c.Hud_UntriggerStrugglePrompt();
		c.Phys_TurnOffAllCollisions();
		c.IMS_ClearIMS();
		c.Damage_Kill();
		c.Death_Begin(15);
	}
	else if (c.tTimeInIMSTimer.time > 4.0)
	{
		if (s_bChairPrompt)
		{
			c.Hud_TriggerStrugglePrompt(STRUGGLE_COMMAND(5));
			s_bChairPrompt = false;
		}
		if (c.gbCommand_WasOn(STRUGGLE_COMMAND(5), 5, 0, 2))
			c.IMS_SwitchState("Struggle", "attachmentPoint1", false);
	}







SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Chair_Idle_GA)



short sq_idx_IMS_Alex_Chair_Struggle_Straps_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, "IMS_Alex_Chair_Struggle_Straps_GA", sq_idx_IMS_Alex_Chair_Struggle_Straps_GA) // FUNCTION: SHH 0x10bca6c0 // FUNCTION: SHH360 0x82e8d398

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Chair_Struggle_Straps_GA) // FUNCTION: SHH 0x10bca710 // FUNCTION: SHH360 0x82e8c538
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "IMS_TortureChairS1_Struggle_Alex";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Chair_Struggle_Straps_GA) // FUNCTION: SHH 0x10bca750 // FUNCTION: SHH360 0x82e8c570
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bca8d0 // FUNCTION: SHH360 0x82e8acc0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_TortureChairS1_Struggle_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.Target_Trans("IMS_Alex_Chair_Struggle_Straps_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x10bca8f0 // FUNCTION: SHH360 0x82e8acc8




#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.FX_SendEvent(c.fxLegBlood, PEM_UNTRIGGER);
		c.Hud_UntriggerStrugglePrompt();
		c.Grapple_Release();
		c.Hud_DeactivateHealthBar();
		c.IMS_SwitchState("AlexBreaksStraps", "attachmentPoint1", false);) // FUNCTION: SHH360 0x82e8ad50
#else
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.FX_SendEvent(c.fxLegBlood, PEM_UNTRIGGER);
		c.Hud_UntriggerStrugglePrompt();
		c.Grapple_Release();
		c.Hud_DeactivateHealthBar();
		c.SoundStop(c.sfxTortureChairDrilling);
		c.IMS_SwitchState("AlexBreaksStraps", "attachmentPoint1", false);) // FUNCTION: SHH 0x10bca950
#endif
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (c.SoundIsPlaying(c.sfxTortureChairStanding))
			c.SoundStop(c.sfxTortureChairStanding);) // FUNCTION: SHH360 0x82e8adc0
#else
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10bca9c0
#endif






	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TFrameRangeCondition condition(0, 264, -1), ) // FUNCTION: SHH 0x10bca9e0 // FUNCTION: SHH360 0x82e8ae10
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TFrameRangeCondition condition(265, 265, 0), c.FX_SendEvent(c.fxLegBlood, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10bcaa00 // FUNCTION: SHH360 0x82e8ae18

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex, TFrameRangeCondition condition(266, -1, -1), ) // FUNCTION: SHH 0x10bcaa30 // FUNCTION: SHH360 0x82e8ae28
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Chair_Struggle_Straps_GA, char_script_Alex) // FUNCTION: SHH 0x10bcaa50 // FUNCTION: SHH360 0x82e8ae30
#ifdef _XBOX
	if (!c.SoundIsPlaying(c.sfxTortureChairStanding))
		c.SoundPlay(c.sfxTortureChairStanding, 1.0f);
#endif
	if (c.Anim_GetTick(0) < 220)
		c.Damage(0.05f, 0);
	if (c.Health_GetPoints() <= 2.0f)
	{
		c.FX_SendEvent(c.fxLegBlood, PEM_UNTRIGGER);
		c.Damage_Target(10000.0f, 0, 0x293c);
		c.Health_SetAmount(2.0f);
#ifdef _XBOX
		c.IMS_SwitchState("AlexDiesStage1", "attachmentPoint1", false);
		c.SoundStop(c.sfxTortureChairStanding);
#else
		c.SoundStop(c.sfxTortureChairDrilling);
		c.IMS_SwitchState("AlexDiesStage1", "attachmentPoint1", false);
#endif
		c.Hud_DeactivateHealthBar();
		c.Hud_UntriggerStrugglePrompt();
		c.Phys_TurnOffAllCollisions();
		c.IMS_ClearIMS();
		c.Damage_Kill();
		c.Death_Begin(15);
	}
	if (c.Sequence_GetTick(0) > 15 && !c.gbCommand_WasOn(STRUGGLE_COMMAND(5), 15, 0, 2) && c.Anim_GetTick(0) < 265)
	{
		c.Trans(sq_idx_IMS_Alex_Chair_Straps_Reverse_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Chair_Straps_Reverse_GA);
	}









SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Chair_Struggle_Straps_GA)



short sq_idx_IMS_Alex_Chair_Straps_Reverse_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex, "IMS_Alex_Chair_Straps_Reverse_GA", sq_idx_IMS_Alex_Chair_Straps_Reverse_GA) // FUNCTION: SHH 0x10bcac10 // FUNCTION: SHH360 0x82e8d450

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Chair_Straps_Reverse_GA) // FUNCTION: SHH 0x10bcac60 // FUNCTION: SHH360 0x82e8c6e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "IMS_TortureChairS1_Struggle_Alex";
	m_speed = 1.5f;
SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Chair_Straps_Reverse_GA) // FUNCTION: SHH 0x10bcacb0 // FUNCTION: SHH360 0x82e8c720
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bcad90 // FUNCTION: SHH360 0x82e8b008
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_TortureChairS1_Struggle_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.IMS_MeshAnimation("IMS_TortureChairS1_Struggle_Chair", true, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.Target_Trans("IMS_Alex_Chair_Straps_Reverse_GR", 0, c.Sequence_GetTick(0), false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x10bcadb0 // FUNCTION: SHH360 0x82e8b010





	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10bcae40 // FUNCTION: SHH360 0x82e8b100


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (c.SoundIsPlaying(c.sfxTortureChairStanding))
			c.SoundStop(c.sfxTortureChairStanding);) // FUNCTION: SHH360 0x82e8b120
#else
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10bcae70
#endif





	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10bcae90 // FUNCTION: SHH360 0x82e8b170
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Chair_Straps_Reverse_GA, char_script_Alex) // FUNCTION: SHH 0x10bcaeb0 // FUNCTION: SHH360 0x82e8b178
#ifdef _XBOX
	if (!c.SoundIsPlaying(c.sfxTortureChairStanding))
		c.SoundPlay(c.sfxTortureChairStanding, 1.0f);
#endif
	c.Damage(0.05f, 0);
	if (c.Health_GetPoints() <= 2.0f)
	{
		c.Damage_Target(10000.0f, 0, 0x293c);
		c.FX_SendEvent(c.fxLegBlood, PEM_UNTRIGGER);
		c.Health_SetAmount(2.0f);
		c.Hud_DeactivateHealthBar();
#ifdef _XBOX
		c.IMS_SwitchState("AlexDiesStage1", "attachmentPoint1", false);
		c.SoundStop(c.sfxTortureChairStanding);
#else
		c.SoundStop(c.sfxTortureChairDrilling);
		c.IMS_SwitchState("AlexDiesStage1", "attachmentPoint1", false);
#endif
		c.Hud_UntriggerStrugglePrompt();
		c.IMS_ClearIMS();
		c.Damage_Kill();
		c.Death_Begin(15);
	}










SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Chair_Straps_Reverse_GA)



short sq_idx_IMS_Alex_Losing_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Losing_GA, char_script_Alex, "IMS_Alex_Losing_GA", sq_idx_IMS_Alex_Losing_GA) // FUNCTION: SHH 0x10bcafa0 // FUNCTION: SHH360 0x82e8d508

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Losing_GA) // FUNCTION: SHH 0x10bcaff0 // FUNCTION: SHH360 0x82e8c810
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "IMS_TortureChairS2_Loose_Alex";



SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Losing_GA) // FUNCTION: SHH 0x10bcb030 // FUNCTION: SHH360 0x82e8c848
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bcb110 // FUNCTION: SHH360 0x82e8b290
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.iButtonPressCounter = 0;
		c.AnimCam_StandardPlay(c.IMS_TortureChairS2_Loose_Cam, 0.0f, 0.0f, false, ITP_NONE, true);
		c.Grapple_Grab(false, false, false);
		c.Target_Trans("IMS_Alex_Losing_GR", 0, c.Sequence_GetTick(0), false, 0, 0.0f, false, 0);
		c.IMS_MeshAnimation("IMS_TortureChairS2_Loose_Chair", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false);
		c.Hud_TriggerStrugglePrompt(4);)
#else
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),
		if (!c.unk16F1) { c.SoundPlay(c.sfxTortureChairStanding, 1.0f); c.unk16F1 = true; }
		c.iButtonPressCounter = 0;
		c.AnimCam_StandardPlay(c.IMS_TortureChairS2_Loose_Cam, 0.0f, 0.0f, false, ITP_NONE, true);
		c.Grapple_Grab(false, false, false);
		c.Target_Trans("IMS_Alex_Losing_GR", 0, c.Sequence_GetTick(0), false, 0, 0.0f, false, 0);
		c.IMS_MeshAnimation("IMS_TortureChairS2_Loose_Chair", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false);
		c.Hud_TriggerStrugglePrompt(4);) // FUNCTION: SHH 0x10bcb130 // FUNCTION: SHH360 0x82e8b298
#endif

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt(); c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10bcb220 // FUNCTION: SHH360 0x82e8b3b0





	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x10bcb250 // FUNCTION: SHH360 0x82e8b3e0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bcb270 // FUNCTION: SHH360 0x82e8b3e8
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Losing_GA, char_script_Alex) // FUNCTION: SHH 0x10bcb290 // FUNCTION: SHH360 0x82e8b3f0
#ifdef _XBOX
	if (!c.SoundIsPlaying(c.sfxTortureChairStanding))
		c.SoundPlay(c.sfxTortureChairStanding, 1.0f);
#endif
	if (c.bFirstTimeLosing) { c.Anim_SetSpeed(0.1f, 0); c.bFirstTimeLosing = false; }
	float fAnimSpeed = c.Anim_GetSpeed(0);
	if (c.iForcedPushBack > 0) { c.bFirstTimeWinning = false; fAnimSpeed += 0.5f; c.iForcedPushBack--; }
	else if (!c.gbCommand_WasOn(4, 10, 0, 2)) fAnimSpeed += 0.1f;
	else if (c.gbCommand_WasOn(4, 0, 0, 2)) fAnimSpeed -= 0.15f;
	if (fAnimSpeed < 0.0f) fAnimSpeed = 0.0f;
	if (fAnimSpeed > 1.5f) fAnimSpeed = 1.5f;
	if (fAnimSpeed >= 0.0f) c.Anim_SetSpeed(fAnimSpeed, 0);
	if (c.Anim_GetSpeed(0) <= 0.3f)
	{
		c.iForcedPushBack = 0;
		c.Trans(sq_idx_IMS_Alex_Losing_Reverse_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Losing_Reverse_GA);
	}
	else if (c.Anim_GetTick(0) >= 188)
	{
		c.bDoNotSetDeathAnimation = true;
		c.Hud_UntriggerStrugglePrompt();
#ifdef _XBOX
		c.IMS_SwitchState("AlexDiesStage2", "attachmentPoint1", false);
		c.SoundStop(c.sfxTortureChairStanding);
#else
		c.SoundStop(c.sfxTortureChairStanding);
		c.IMS_SwitchState("AlexDiesStage2", "attachmentPoint1", false);
#endif
		c.IMS_ClearIMS();
		c.Damage_Kill();
		c.Death_Begin(1);
	}








































SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Losing_GA)



short sq_idx_IMS_Alex_Losing_Reverse_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex, "IMS_Alex_Losing_Reverse_GA", sq_idx_IMS_Alex_Losing_Reverse_GA) // FUNCTION: SHH 0x10bcb4c0 // FUNCTION: SHH360 0x82e8d5c0

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Losing_Reverse_GA) // FUNCTION: SHH 0x10bcb510 // FUNCTION: SHH360 0x82e8c938
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "IMS_TortureChairS2_Loose_Alex";
	m_speed = 0.3f;

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Losing_Reverse_GA) // FUNCTION: SHH 0x10bcb560 // FUNCTION: SHH360 0x82e8c978
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bcb640 // FUNCTION: SHH360 0x82e8b638
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_TortureChairS2_Loose_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.Target_Trans("IMS_Alex_Losing_Reverse_GR", 0, c.Sequence_GetTick(0), false, 0, 0.0f, false, 0); c.IMS_MeshAnimation("IMS_TortureChairS2_Loose_Chair", true, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.Hud_TriggerStrugglePrompt(4);) // FUNCTION: SHH 0x10bcb660 // FUNCTION: SHH360 0x82e8b640







	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10bcb700 // FUNCTION: SHH360 0x82e8b738




	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x10bcb720 // FUNCTION: SHH360 0x82e8b740
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10bcb740 // FUNCTION: SHH360 0x82e8b748
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Losing_Reverse_GA, char_script_Alex) // FUNCTION: SHH 0x10bcb760 // FUNCTION: SHH360 0x82e8b750
#ifdef _XBOX
	if (!c.SoundIsPlaying(c.sfxTortureChairStanding))
		c.SoundPlay(c.sfxTortureChairStanding, 1.0f);
#endif
	float rSpeed = c.Anim_GetSpeed(0);

	if (!c.gbCommand_WasOn(4, 10, 0, 2))
		rSpeed -= 0.35f;
	else if (c.gbCommand_WasOn(4, 0, 0, 2))
		rSpeed += 0.25f;

	if (rSpeed < 0.0f)
		rSpeed = 0.0f;
	if (rSpeed > 1.5f)
		rSpeed = 1.5f;

	if (rSpeed >= 0.0f)
		c.Anim_SetSpeed(rSpeed, 0);

	if (c.Anim_GetSpeed(0) <= 0.2f)
	{
		c.Trans(sq_idx_IMS_Alex_Losing_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Losing_GA);
	}
	else if (c.Anim_GetTick(0) == 0)
	{
		c.Trans(sq_idx_IMS_Alex_Winning_GA, 0, 0, 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Winning_GA);
	}















SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Losing_Reverse_GA)


short sq_idx_IMS_Alex_Winning_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Winning_GA, char_script_Alex, "IMS_Alex_Winning_GA", sq_idx_IMS_Alex_Winning_GA) // FUNCTION: SHH 0x10bcb8f0 // FUNCTION: SHH360 0x82e8d678

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Winning_GA) // FUNCTION: SHH 0x10bcb940 // FUNCTION: SHH360 0x82e8ca68
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "IMS_TortureChairS2_Win_Alex";
	m_speed = 0.3f;

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Winning_GA) // FUNCTION: SHH 0x10bcb990 // FUNCTION: SHH360 0x82e8caa8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bcbbb0 // FUNCTION: SHH360 0x82e8b918
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_TortureChairS2_Win_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.Target_Trans("IMS_Alex_Winning_GR", 0, c.Sequence_GetTick(0), false, 0, 0.0f, false, 0); c.IMS_MeshAnimation("IMS_TortureChairS2_Win_Chair", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.Hud_TriggerStrugglePrompt(4);) // FUNCTION: SHH 0x10bcbbd0 // FUNCTION: SHH360 0x82e8b920







	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10bcbc70 // FUNCTION: SHH360 0x82e8ba18


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("JudgeDies", "attachmentPoint1", false);) // FUNCTION: SHH 0x10bcbc90 // FUNCTION: SHH360 0x82e8ba20


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10bcbcc0 // FUNCTION: SHH360 0x82e8ba40
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TFrameRangeCondition condition(50, 50, 0), if (c.bFirstTimeWinning) { c.iForcedPushBack = 50; }) // FUNCTION: SHH 0x10bcbce0 // FUNCTION: SHH360 0x82e8ba48





	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TFrameRangeCondition condition(51, 99, -1), ) // FUNCTION: SHH 0x10bcbd20 // FUNCTION: SHH360 0x82e8ba60
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TFrameRangeCondition condition(100, 100, 0), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10bcbd40 // FUNCTION: SHH360 0x82e8ba68

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_GA, char_script_Alex, TFrameRangeCondition condition(101, -1, -1), ) // FUNCTION: SHH 0x10bcbd60 // FUNCTION: SHH360 0x82e8ba70
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Winning_GA, char_script_Alex) // FUNCTION: SHH 0x10bcbd80 // FUNCTION: SHH360 0x82e8ba78
#ifdef _XBOX
	if (!c.SoundIsPlaying(c.sfxTortureChairStanding))
		c.SoundPlay(c.sfxTortureChairStanding, 1.0f);
#endif
	float fAnimSpeed = c.Anim_GetSpeed(0);
	if (c.iForcedPushBack > 0) { fAnimSpeed -= 0.125f; c.iForcedPushBack--; }
	else if (!c.gbCommand_WasOn(4, 10, 0, 2)) fAnimSpeed -= 0.1f;
	else if (c.gbCommand_WasOn(4, 0, 0, 2)) fAnimSpeed += 0.15f;
	if (fAnimSpeed < 0.0f) fAnimSpeed = 0.0f;
	if (fAnimSpeed > 1.5f) fAnimSpeed = 1.5f;
	if (fAnimSpeed >= 0.0f) c.Anim_SetSpeed(fAnimSpeed, 0);
	if (c.Anim_GetSpeed(0) <= 0.2f)
	{
		c.Trans(sq_idx_IMS_Alex_Winning_Reverse_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Winning_Reverse_GA);
	}
	else if (c.Anim_GetTick(0) >= 100)
	{
		c.Hud_UntriggerStrugglePrompt();
#ifdef _XBOX
		c.IMS_SwitchState("JudgeDies", "attachmentPoint1", false);
		c.SoundStop(c.sfxTortureChairStanding);
#else
		c.SoundStop(c.sfxTortureChairStanding);
		c.IMS_SwitchState("JudgeDies", "attachmentPoint1", false);
#endif
		c.FV.PlayerInputBlocked = false;
		c.BlendFromCommittedState(-1, -1);
	}






























SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Winning_GA)



short sq_idx_IMS_Alex_Winning_Reverse_GA;
SCRIPT_SEQUENCE(seq_IMS_Alex_Winning_Reverse_GA, char_script_Alex, "IMS_Alex_Winning_Reverse_GA", sq_idx_IMS_Alex_Winning_Reverse_GA) // FUNCTION: SHH 0x10bcbf60 // FUNCTION: SHH360 0x82e8d730

SCRIPT_SEQUENCE_INIT(seq_IMS_Alex_Winning_Reverse_GA) // FUNCTION: SHH 0x10bcbfb0 // FUNCTION: SHH360 0x82e8cca8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "IMS_TortureChairS2_Win_Alex";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Alex_Winning_Reverse_GA) // FUNCTION: SHH 0x10bcc000 // FUNCTION: SHH360 0x82e8cce8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x10bcc0c0 // FUNCTION: SHH360 0x82e8bc88
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_TortureChairS2_Win_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.Target_Trans("IMS_Alex_Winning_Reverse_GR", 0, c.Sequence_GetTick(0), false, 0, 0.0f, false, 0); c.IMS_MeshAnimation("IMS_TortureChairS2_Win_Chair", true, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.Hud_TriggerStrugglePrompt(4);) // FUNCTION: SHH 0x10bcc0e0 // FUNCTION: SHH360 0x82e8bc90






	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10bcc180 // FUNCTION: SHH360 0x82e8bd88


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Alex_Winning_Reverse_GA, char_script_Alex, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10bcc1a0 // FUNCTION: SHH360 0x82e8bd90
SCRIPT_SEQUENCE_TICK(seq_IMS_Alex_Winning_Reverse_GA, char_script_Alex) // FUNCTION: SHH 0x10bcc1c0 // FUNCTION: SHH360 0x82e8bd98
#ifdef _XBOX
	if (!c.SoundIsPlaying(c.sfxTortureChairStanding))
		c.SoundPlay(c.sfxTortureChairStanding, 1.0f);
#endif
	float rSpeed = c.Anim_GetSpeed(0);

	if (c.bFirstTimeWinning)
	{
		c.Anim_SetSpeed(1.5f, 0);
	}
	else
	{
		if (!c.gbCommand_WasOn(4, 10, 0, 2))
			rSpeed += 0.035f;
		else if (c.gbCommand_WasOn(4, 0, 0, 2))
			rSpeed -= 0.25f;

		if (rSpeed < 0.0f)
			rSpeed = 0.0f;
		if (rSpeed > 1.5f)
			rSpeed = 1.5f;

		if (rSpeed >= 0.0f)
			c.Anim_SetSpeed(rSpeed, 0);
	}

	if (c.Anim_GetSpeed(0) <= 0.3f)
	{
		c.iForcedPushBack = 0;
		c.Trans(sq_idx_IMS_Alex_Winning_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Winning_GA);
	}
	else if (c.Anim_GetTick(0) == 0)
	{
		if (c.bFirstTimeWinning)
			c.iForcedPushBack = 10;
		c.Trans(sq_idx_IMS_Alex_Losing_GA, 0, c.Sequence_GetLength(0) - c.Sequence_GetTick(0), 0.0f, false);
		c.IMS_NotifyTrans(sq_idx_IMS_Alex_Losing_GA);
	}

















SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Alex_Winning_Reverse_GA)

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x82e8d068 ??1seq_Gurney_Struggle_Pre_Idle@seq_Gurney_Struggle_Pre_Idle_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e8d120 ??1seq_Gurney_Struggle_Idle@seq_Gurney_Struggle_Idle_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e8d1d8 ??1seq_Gurney_Struggle@seq_Gurney_Struggle_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e8d290 ??1seq_Gurney_Struggle_Success@seq_Gurney_Struggle_Success_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e8d348 ??1seq_IMS_Alex_Chair_Idle_GA@seq_IMS_Alex_Chair_Idle_GA_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e8d400 ??1seq_IMS_Alex_Chair_Struggle_Straps_GA@seq_IMS_Alex_Chair_Struggle_Straps_GA_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e8d4b8 ??1seq_IMS_Alex_Chair_Straps_Reverse_GA@seq_IMS_Alex_Chair_Straps_Reverse_GA_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e8d570 ??1seq_IMS_Alex_Losing_GA@seq_IMS_Alex_Losing_GA_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e8d628 ??1seq_IMS_Alex_Losing_Reverse_GA@seq_IMS_Alex_Losing_Reverse_GA_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e8d6e0 ??1seq_IMS_Alex_Winning_GA@seq_IMS_Alex_Winning_GA_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e8d798 ??1seq_IMS_Alex_Winning_Reverse_GA@seq_IMS_Alex_Winning_Reverse_GA_namespace@@QAA@XZ

// FUNCTION: SHH360 0x831e4528 static ??__Eseq_Gurney_Struggle_Pre_Idle_inst@seq_Gurney_Struggle_Pre_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e45a0 static ??__Eseq_Gurney_Struggle_Idle_inst@seq_Gurney_Struggle_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e4618 static ??__Eseq_Gurney_Struggle_inst@seq_Gurney_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e4690 static ??__Eseq_Gurney_Struggle_Success_inst@seq_Gurney_Struggle_Success_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e4708 static ??__Eseq_IMS_Alex_Chair_Idle_GA_inst@seq_IMS_Alex_Chair_Idle_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e4780 static ??__Eseq_IMS_Alex_Chair_Struggle_Straps_GA_inst@seq_IMS_Alex_Chair_Struggle_Straps_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e47f8 static ??__Eseq_IMS_Alex_Chair_Straps_Reverse_GA_inst@seq_IMS_Alex_Chair_Straps_Reverse_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e4870 static ??__Eseq_IMS_Alex_Losing_GA_inst@seq_IMS_Alex_Losing_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e48e8 static ??__Eseq_IMS_Alex_Losing_Reverse_GA_inst@seq_IMS_Alex_Losing_Reverse_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e4960 static ??__Eseq_IMS_Alex_Winning_GA_inst@seq_IMS_Alex_Winning_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e49d8 static ??__Eseq_IMS_Alex_Winning_Reverse_GA_inst@seq_IMS_Alex_Winning_Reverse_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313db0 static ??__Fseq_Gurney_Struggle_Pre_Idle_inst@seq_Gurney_Struggle_Pre_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313e08 static ??__Fseq_Gurney_Struggle_Idle_inst@seq_Gurney_Struggle_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313e60 static ??__Fseq_Gurney_Struggle_inst@seq_Gurney_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313eb8 static ??__Fseq_Gurney_Struggle_Success_inst@seq_Gurney_Struggle_Success_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313f10 static ??__Fseq_IMS_Alex_Chair_Idle_GA_inst@seq_IMS_Alex_Chair_Idle_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313f68 static ??__Fseq_IMS_Alex_Chair_Struggle_Straps_GA_inst@seq_IMS_Alex_Chair_Struggle_Straps_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313fc0 static ??__Fseq_IMS_Alex_Chair_Straps_Reverse_GA_inst@seq_IMS_Alex_Chair_Straps_Reverse_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x83314018 static ??__Fseq_IMS_Alex_Losing_GA_inst@seq_IMS_Alex_Losing_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x83314070 static ??__Fseq_IMS_Alex_Losing_Reverse_GA_inst@seq_IMS_Alex_Losing_Reverse_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x833140c8 static ??__Fseq_IMS_Alex_Winning_GA_inst@seq_IMS_Alex_Winning_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x83314120 static ??__Fseq_IMS_Alex_Winning_Reverse_GA_inst@seq_IMS_Alex_Winning_Reverse_GA_namespace@@YAXXZ
