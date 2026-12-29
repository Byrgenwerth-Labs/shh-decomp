// SHV_Alex_SeqGrapple.cpp
#include "SHV_AlexCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "GO.h"
static bool bFlipped;
short sq_idx_Alex_Finisher_Feral_Knife_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex, "Alex_Finisher_Feral_Knife_GA", sq_idx_Alex_Finisher_Feral_Knife_GA) // FUNCTION: SHH 0x108e8fe0 // FUNCTION: SHH360 0x82c85268

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Knife_GA) // FUNCTION: SHH 0x108e9030 // FUNCTION: SHH360 0x82c852d0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Knife_FRL_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Knife_GA) // FUNCTION: SHH 0x108e90e0 // FUNCTION: SHH360 0x82c81658
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e91c0 // FUNCTION: SHH360 0x82c7f0c8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Knife_FRL_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108e91e0 // FUNCTION: SHH360 0x82c7f0d0




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108e9250 // FUNCTION: SHH360 0x82c7f160
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108e9280 // FUNCTION: SHH360 0x82c7f1a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e92b0 // FUNCTION: SHH360 0x82c7f1e0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Knife_GA, char_script_Alex) // FUNCTION: SHH 0x108e92d0 // FUNCTION: SHH360 0x82c7f1e8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Knife_GA) // FUNCTION: SHH360 0x82c83df8



short sq_idx_Alex_Finisher_Feral_Pipe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, "Alex_Finisher_Feral_Pipe_GA", sq_idx_Alex_Finisher_Feral_Pipe_GA) // FUNCTION: SHH 0x108e9300 // FUNCTION: SHH360 0x82c83e48

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Pipe_GA) // FUNCTION: SHH 0x108e9350 // FUNCTION: SHH360 0x82c85358
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Pipe_FRL_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Pipe_GA) // FUNCTION: SHH 0x108e9400 // FUNCTION: SHH360 0x82c81748
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e9580 // FUNCTION: SHH360 0x82c7f1f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Pipe_FRL_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108e95a0 // FUNCTION: SHH360 0x82c7f1f8




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108e9610 // FUNCTION: SHH360 0x82c7f288
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108e9640 // FUNCTION: SHH360 0x82c7f2c8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(0, 154, -1), ) // FUNCTION: SHH 0x108e9670 // FUNCTION: SHH360 0x82c7f308
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(155, 155, 0), ) // FUNCTION: SHH 0x108e9690 // FUNCTION: SHH360 0x82c7f310
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(156, -1, -1), ) // FUNCTION: SHH 0x108e96b0 // FUNCTION: SHH360 0x82c7f318
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Pipe_GA, char_script_Alex) // FUNCTION: SHH 0x108e96d0 // FUNCTION: SHH360 0x82c7f320

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Pipe_GA) // FUNCTION: SHH360 0x82c83eb0



short sq_idx_Alex_Finisher_Feral_Saw_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex, "Alex_Finisher_Feral_Saw_GA", sq_idx_Alex_Finisher_Feral_Saw_GA) // FUNCTION: SHH 0x108e9700 // FUNCTION: SHH360 0x82c83f00

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Saw_GA) // FUNCTION: SHH 0x108e9750 // FUNCTION: SHH360 0x82c853e0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Saw_FRL_LSide_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Saw_GA) // FUNCTION: SHH 0x108e9800 // FUNCTION: SHH360 0x82c818b8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e98e0 // FUNCTION: SHH360 0x82c7f328
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);

		c.Grapple_Grab(true, false, false);) // FUNCTION: SHH 0x108e9900 // FUNCTION: SHH360 0x82c7f330
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x108e9950 // FUNCTION: SHH360 0x82c7f390


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108e9970 // FUNCTION: SHH360 0x82c7f3a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e99a0 // FUNCTION: SHH360 0x82c7f3e0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Saw_GA, char_script_Alex) // FUNCTION: SHH 0x108e99c0 // FUNCTION: SHH360 0x82c7f3e8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Saw_GA) // FUNCTION: SHH360 0x82c83f68



short sq_idx_Alex_Finisher_Feral_Axe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex, "Alex_Finisher_Feral_Axe_GA", sq_idx_Alex_Finisher_Feral_Axe_GA) // FUNCTION: SHH 0x108e99f0 // FUNCTION: SHH360 0x82c83fb8

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Feral_Axe_GA) // FUNCTION: SHH 0x108e9a40 // FUNCTION: SHH360 0x82c85468
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Axe_FRL_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Feral_Axe_GA) // FUNCTION: SHH 0x108e9af0 // FUNCTION: SHH360 0x82c819a8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108e9bd0 // FUNCTION: SHH360 0x82c7f3f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Axe_FRL_Finisher_Cam, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108e9bf0 // FUNCTION: SHH360 0x82c7f3f8




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108e9c60 // FUNCTION: SHH360 0x82c7f488
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108e9c90 // FUNCTION: SHH360 0x82c7f4c8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108e9cc0 // FUNCTION: SHH360 0x82c7f508
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Feral_Axe_GA, char_script_Alex) // FUNCTION: SHH 0x108e9ce0 // FUNCTION: SHH360 0x82c7f510

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Feral_Axe_GA) // FUNCTION: SHH360 0x82c84020



short sq_idx_Alex_Finisher_Axehead_Pipe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, "Alex_Finisher_Axehead_Pipe_GA", sq_idx_Alex_Finisher_Axehead_Pipe_GA) // FUNCTION: SHH 0x108e9d10 // FUNCTION: SHH360 0x82c84070

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Axehead_Pipe_GA) // FUNCTION: SHH 0x108e9d60 // FUNCTION: SHH360 0x82c854f0
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Pipe_AHD_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Axehead_Pipe_GA) // FUNCTION: SHH 0x108e9e10 // FUNCTION: SHH360 0x82c81a98
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ea0e0 // FUNCTION: SHH360 0x82c7f518
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Pipe_AHD_Finisher_Cam, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ea100 // FUNCTION: SHH360 0x82c7f520




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ea170 // FUNCTION: SHH360 0x82c7f5b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ea1a0 // FUNCTION: SHH360 0x82c7f5f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x108ea1d0 // FUNCTION: SHH360 0x82c7f630
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(43, 43, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x108ea1f0 // FUNCTION: SHH360 0x82c7f638


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(44, 98, -1), ) // FUNCTION: SHH 0x108ea240 // FUNCTION: SHH360 0x82c7f668
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(99, 99, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x108ea260 // FUNCTION: SHH360 0x82c7f670


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(100, 170, -1), ) // FUNCTION: SHH 0x108ea2b0 // FUNCTION: SHH360 0x82c7f6a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(171, 171, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f); c.FX_SpawnTransient(c.fxGroundAttackDust, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxGroundAttackDust, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxGroundAttackDust, PEM_TRIGGER);) // FUNCTION: SHH 0x108ea2d0 // FUNCTION: SHH360 0x82c7f6a8



	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(172, 250, -1), ) // FUNCTION: SHH 0x108ea3e0 // FUNCTION: SHH360 0x82c7f770
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Axehead_Pipe_GA, char_script_Alex) // FUNCTION: SHH 0x108ea400 // FUNCTION: SHH360 0x82c7f778

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Axehead_Pipe_GA) // FUNCTION: SHH360 0x82c840d8




short sq_idx_Alex_Finisher_Axehead_Knife_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, "Alex_Finisher_Axehead_Knife_GA", sq_idx_Alex_Finisher_Axehead_Knife_GA) // FUNCTION: SHH 0x108ea430 // FUNCTION: SHH360 0x82c84128

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Axehead_Knife_GA) // FUNCTION: SHH 0x108ea480 // FUNCTION: SHH360 0x82c85578
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Knife_AHD_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Axehead_Knife_GA) // FUNCTION: SHH 0x108ea530 // FUNCTION: SHH360 0x82c81d30
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ea6b0 // FUNCTION: SHH360 0x82c7f780
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Knife_AHD_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true); bFlipped = false;) // FUNCTION: SHH 0x108ea6d0 // FUNCTION: SHH360 0x82c7f788





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ea740 // FUNCTION: SHH360 0x82c7f820
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ea770 // FUNCTION: SHH360 0x82c7f860
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TFrameRangeCondition condition(0, 84, -1), ) // FUNCTION: SHH 0x108ea7a0 // FUNCTION: SHH360 0x82c7f8a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TFrameRangeCondition condition(85, 85, 0), if (!bFlipped) { c.Grapple_FlipAttackerAndDefender(); bFlipped = true; }) // FUNCTION: SHH 0x108ea7c0 // FUNCTION: SHH360 0x82c7f8a8





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex, TFrameRangeCondition condition(86, -1, -1), ) // FUNCTION: SHH 0x108ea7f0 // FUNCTION: SHH360 0x82c7f8f0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Axehead_Knife_GA, char_script_Alex) // FUNCTION: SHH 0x108ea810 // FUNCTION: SHH360 0x82c7f8f8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Axehead_Knife_GA) // FUNCTION: SHH360 0x82c84190



short sq_idx_Alex_Finisher_Axehead_Axe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, "Alex_Finisher_Axehead_Axe_GA", sq_idx_Alex_Finisher_Axehead_Axe_GA) // FUNCTION: SHH 0x108ea840 // FUNCTION: SHH360 0x82c841e0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Axehead_Axe_GA) // FUNCTION: SHH 0x108ea890 // FUNCTION: SHH360 0x82c85600
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GA_ALX_Axe_AHD_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Axehead_Axe_GA) // FUNCTION: SHH 0x108ea940 // FUNCTION: SHH360 0x82c81ea0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108eab60 // FUNCTION: SHH360 0x82c7f900
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Axe_AHD_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108eab80 // FUNCTION: SHH360 0x82c7f908




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108eabf0 // FUNCTION: SHH360 0x82c7f998
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108eac20 // FUNCTION: SHH360 0x82c7f9d8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TFrameRangeCondition condition(0, 43, -1), ) // FUNCTION: SHH 0x108eac50 // FUNCTION: SHH360 0x82c7fa18
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TFrameRangeCondition condition(44, 44, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x108eac70 // FUNCTION: SHH360 0x82c7fa20


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TFrameRangeCondition condition(45, 196, -1), ) // FUNCTION: SHH 0x108eacc0 // FUNCTION: SHH360 0x82c7fa50
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TFrameRangeCondition condition(197, 197, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x108eace0 // FUNCTION: SHH360 0x82c7fa58


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex, TFrameRangeCondition condition(198, -1, -1), ) // FUNCTION: SHH 0x108ead30 // FUNCTION: SHH360 0x82c7fa88
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Axehead_Axe_GA, char_script_Alex) // FUNCTION: SHH 0x108ead50 // FUNCTION: SHH360 0x82c7fa90
#ifdef _XBOX
	c.Anim_EnableRotation(true);
	c.Anim_EnableTranslation(true);
#else
	c.Anim_Translate(true, false, true);
	c.Anim_Translate(true, false, false);
#endif

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Axehead_Axe_GA) // FUNCTION: SHH360 0x82c84248










short sq_idx_Alex_Finisher_Nurse_Knife_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, "Alex_Finisher_Nurse_Knife_GA", sq_idx_Alex_Finisher_Nurse_Knife_GA) // FUNCTION: SHH 0x108eada0 // FUNCTION: SHH360 0x82c84298

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Knife_GA) // FUNCTION: SHH 0x108eadf0 // FUNCTION: SHH360 0x82c85688
	m_ScriptBinds.Add(TString("charNurse"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_alx_knife_nrs_finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Knife_GA) // FUNCTION: SHH 0x108eaea0 // FUNCTION: SHH360 0x82c820a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108eb0c0 // FUNCTION: SHH360 0x82c7fae8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.Cam_alx_knife_nrs_finisher, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108eb0e0 // FUNCTION: SHH360 0x82c7faf0





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108eb170 // FUNCTION: SHH360 0x82c7fba0




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108eb1c0 // FUNCTION: SHH360 0x82c7fc00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x108eb1f0 // FUNCTION: SHH360 0x82c7fc40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TFrameRangeCondition condition(65, 65, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108eb210 // FUNCTION: SHH360 0x82c7fc48

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TFrameRangeCondition condition(66, 103, -1), ) // FUNCTION: SHH 0x108eb260 // FUNCTION: SHH360 0x82c7fc78
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TFrameRangeCondition condition(104, 104, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108eb280 // FUNCTION: SHH360 0x82c7fc80

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex, TFrameRangeCondition condition(105, 190, -1), ) // FUNCTION: SHH 0x108eb2d0 // FUNCTION: SHH360 0x82c7fcb0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Knife_GA, char_script_Alex) // FUNCTION: SHH 0x108eb2f0 // FUNCTION: SHH360 0x82c7fcb8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Knife_GA) // FUNCTION: SHH360 0x82c84300



short sq_idx_Alex_Finisher_Nurse_Pipe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, "Alex_Finisher_Nurse_Pipe_GA", sq_idx_Alex_Finisher_Nurse_Pipe_GA) // FUNCTION: SHH 0x108eb320 // FUNCTION: SHH360 0x82c84350

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Pipe_GA) // FUNCTION: SHH 0x108eb370 // FUNCTION: SHH360 0x82c85710
	m_ScriptBinds.Add(TString("charNurse"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_alx_pipe_nrs_finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Pipe_GA) // FUNCTION: SHH 0x108eb420 // FUNCTION: SHH360 0x82c822a8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108eb640 // FUNCTION: SHH360 0x82c7fcc0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.Cam_alx_pipe_nrs_finisher, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108eb660 // FUNCTION: SHH360 0x82c7fcc8




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108eb6d0 // FUNCTION: SHH360 0x82c7fd58
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108eb700 // FUNCTION: SHH360 0x82c7fd98
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x108eb730 // FUNCTION: SHH360 0x82c7fdd8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(65, 65, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108eb750 // FUNCTION: SHH360 0x82c7fde0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(66, 103, -1), ) // FUNCTION: SHH 0x108eb7a0 // FUNCTION: SHH360 0x82c7fe10
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(104, 104, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108eb7c0 // FUNCTION: SHH360 0x82c7fe18
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(105, 238, -1), ) // FUNCTION: SHH 0x108eb810 // FUNCTION: SHH360 0x82c7fe48
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Pipe_GA, char_script_Alex) // FUNCTION: SHH 0x108eb830 // FUNCTION: SHH360 0x82c7fe50

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Pipe_GA) // FUNCTION: SHH360 0x82c843b8



short sq_idx_Alex_Finisher_Nurse_Axe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, "Alex_Finisher_Nurse_Axe_GA", sq_idx_Alex_Finisher_Nurse_Axe_GA) // FUNCTION: SHH 0x108eb860 // FUNCTION: SHH360 0x82c84408

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Axe_GA) // FUNCTION: SHH 0x108eb8b0 // FUNCTION: SHH360 0x82c85798
	m_ScriptBinds.Add(TString("charNurse"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_alx_axe_nrs_finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Axe_GA) // FUNCTION: SHH 0x108eb960 // FUNCTION: SHH360 0x82c824b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ebb80 // FUNCTION: SHH360 0x82c7fe58
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.Cam_Axe_NRS_Finisher, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ebba0 // FUNCTION: SHH360 0x82c7fe60




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ebc10 // FUNCTION: SHH360 0x82c7fef0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ebc40 // FUNCTION: SHH360 0x82c7ff30
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x108ebc70 // FUNCTION: SHH360 0x82c7ff70
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TFrameRangeCondition condition(65, 65, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108ebc90 // FUNCTION: SHH360 0x82c7ff78

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TFrameRangeCondition condition(66, 103, -1), ) // FUNCTION: SHH 0x108ebce0 // FUNCTION: SHH360 0x82c7ffa8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TFrameRangeCondition condition(104, 104, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108ebd00 // FUNCTION: SHH360 0x82c7ffb0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex, TFrameRangeCondition condition(105, -1, -1), ) // FUNCTION: SHH 0x108ebd50 // FUNCTION: SHH360 0x82c7ffe0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Axe_GA, char_script_Alex) // FUNCTION: SHH 0x108ebd70 // FUNCTION: SHH360 0x82c7ffe8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Axe_GA) // FUNCTION: SHH360 0x82c84470



short sq_idx_Alex_Finisher_Nurse_Saw_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, "Alex_Finisher_Nurse_Saw_GA", sq_idx_Alex_Finisher_Nurse_Saw_GA) // FUNCTION: SHH 0x108ebda0 // FUNCTION: SHH360 0x82c844c0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Nurse_Saw_GA) // FUNCTION: SHH 0x108ebdf0 // FUNCTION: SHH360 0x82c85820
	m_ScriptBinds.Add(TString("charNurse"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_alx_saw_nrs_finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Nurse_Saw_GA) // FUNCTION: SHH 0x108ebea0 // FUNCTION: SHH360 0x82c826b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ec0c0 // FUNCTION: SHH360 0x82c7fff0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.Cam_alx_saw_nrs_finisher, 0.0f, 1.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ec0e0 // FUNCTION: SHH360 0x82c7fff8




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ec150 // FUNCTION: SHH360 0x82c80088
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ec180 // FUNCTION: SHH360 0x82c800c8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x108ec1b0 // FUNCTION: SHH360 0x82c80108
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TFrameRangeCondition condition(65, 65, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108ec1d0 // FUNCTION: SHH360 0x82c80110

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TFrameRangeCondition condition(66, 103, -1), ) // FUNCTION: SHH 0x108ec220 // FUNCTION: SHH360 0x82c80140
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TFrameRangeCondition condition(104, 104, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x108ec240 // FUNCTION: SHH360 0x82c80148
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex, TFrameRangeCondition condition(105, 238, -1), ) // FUNCTION: SHH 0x108ec290 // FUNCTION: SHH360 0x82c80178
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Nurse_Saw_GA, char_script_Alex) // FUNCTION: SHH 0x108ec2b0 // FUNCTION: SHH360 0x82c80180

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Nurse_Saw_GA) // FUNCTION: SHH360 0x82c84528









short sq_idx_Alex_Finisher_Smog_Knife_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex, "Alex_Finisher_Smog_Knife_GA", sq_idx_Alex_Finisher_Smog_Knife_GA) // FUNCTION: SHH 0x108ec2e0 // FUNCTION: SHH360 0x82c84578

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Smog_Knife_GA) // FUNCTION: SHH 0x108ec330 // FUNCTION: SHH360 0x82c858a8
	m_ScriptBinds.Add(TString("charSmog"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Knife_SMG_Finisher";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Smog_Knife_GA) // FUNCTION: SHH 0x108ec3d0 // FUNCTION: SHH360 0x82c828b8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ec4b0 // FUNCTION: SHH360 0x82c80188
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Knife_SMG_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ec4d0 // FUNCTION: SHH360 0x82c80190




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ec540 // FUNCTION: SHH360 0x82c80220
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ec570 // FUNCTION: SHH360 0x82c80260
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ec5a0 // FUNCTION: SHH360 0x82c802a0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Smog_Knife_GA, char_script_Alex) // FUNCTION: SHH 0x108ec5c0 // FUNCTION: SHH360 0x82c802a8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Smog_Knife_GA) // FUNCTION: SHH360 0x82c845e0



short sq_idx_Alex_Finisher_Smog_Pipe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex, "Alex_Finisher_Smog_Pipe_GA", sq_idx_Alex_Finisher_Smog_Pipe_GA) // FUNCTION: SHH 0x108ec5f0 // FUNCTION: SHH360 0x82c84630

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Smog_Pipe_GA) // FUNCTION: SHH 0x108ec640 // FUNCTION: SHH360 0x82c85928
	m_ScriptBinds.Add(TString("charSmog"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_SMG_Finisher";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Smog_Pipe_GA) // FUNCTION: SHH 0x108ec6e0 // FUNCTION: SHH360 0x82c829a8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ec7c0 // FUNCTION: SHH360 0x82c802b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Pipe_SMG_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ec7e0 // FUNCTION: SHH360 0x82c802b8




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ec850 // FUNCTION: SHH360 0x82c80348
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ec880 // FUNCTION: SHH360 0x82c80388
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ec8b0 // FUNCTION: SHH360 0x82c803c8
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Smog_Pipe_GA, char_script_Alex) // FUNCTION: SHH 0x108ec8d0 // FUNCTION: SHH360 0x82c803d0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Smog_Pipe_GA) // FUNCTION: SHH360 0x82c84698



short sq_idx_Alex_Finisher_Smog_Axe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex, "Alex_Finisher_Smog_Axe_GA", sq_idx_Alex_Finisher_Smog_Axe_GA) // FUNCTION: SHH 0x108ec900 // FUNCTION: SHH360 0x82c846e8

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Smog_Axe_GA) // FUNCTION: SHH 0x108ec950 // FUNCTION: SHH360 0x82c859a8
	m_ScriptBinds.Add(TString("charSmog"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Axe_SMG_Finisher";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Smog_Axe_GA) // FUNCTION: SHH 0x108ec9f0 // FUNCTION: SHH360 0x82c82a98
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ecad0 // FUNCTION: SHH360 0x82c803d8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Axe_SMG_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ecaf0 // FUNCTION: SHH360 0x82c803e0




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ecb60 // FUNCTION: SHH360 0x82c80470
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108ecb90 // FUNCTION: SHH360 0x82c804b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ecbc0 // FUNCTION: SHH360 0x82c804f0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Smog_Axe_GA, char_script_Alex) // FUNCTION: SHH 0x108ecbe0 // FUNCTION: SHH360 0x82c804f8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Smog_Axe_GA) // FUNCTION: SHH360 0x82c84750




short sq_idx_Alex_Sepulcher_Finisher_Attempt;
SCRIPT_SEQUENCE(seq_Alex_Sepulcher_Finisher_Attempt, char_script_Alex, "Alex_Sepulcher_Finisher_Attempt", sq_idx_Alex_Sepulcher_Finisher_Attempt) // FUNCTION: SHH 0x108ecc10 // FUNCTION: SHH360 0x82c847a0

SCRIPT_SEQUENCE_INIT(seq_Alex_Sepulcher_Finisher_Attempt) // FUNCTION: SHH 0x108ecc60 // FUNCTION: SHH360 0x82c85a28
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_Heavy_Swing";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Sepulcher_Finisher_Attempt) // FUNCTION: SHH 0x108ecd40 // FUNCTION: SHH360 0x82c82b88
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Sepulcher_Finisher_Attempt, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ece00 // FUNCTION: SHH360 0x82c80500
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Sepulcher_Finisher_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FV.SetGrappleFLTarget(false); c.Sepulcher_Kill(c.stalkTarget); c.SendTriggerEvent(1, false);) // FUNCTION: SHH 0x108ece20 // FUNCTION: SHH360 0x82c80508




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Sepulcher_Finisher_Attempt, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108ece70 // FUNCTION: SHH360 0x82c80558


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Sepulcher_Finisher_Attempt, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ecea0 // FUNCTION: SHH360 0x82c80568
SCRIPT_SEQUENCE_TICK(seq_Alex_Sepulcher_Finisher_Attempt, char_script_Alex) // FUNCTION: SHH 0x108ecec0 // FUNCTION: SHH360 0x82c80570

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Sepulcher_Finisher_Attempt) // FUNCTION: SHH360 0x82c84808




short sq_idx_Alex_Pipe_BiPry_Into_GA;
SCRIPT_SEQUENCE(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, "Alex_Pipe_BiPry_Into_GA", sq_idx_Alex_Pipe_BiPry_Into_GA) // FUNCTION: SHH 0x108ecef0 // FUNCTION: SHH360 0x82c84858

SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_BiPry_Into_GA) // FUNCTION: SHH 0x108ecf40 // FUNCTION: SHH360 0x82c85ad8
	m_ScriptBinds.Add(TString("charBloodboss"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_BB_Pry";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_BiPry_Into_GA) // FUNCTION: SHH 0x108ecfe0 // FUNCTION: SHH360 0x82c82c60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ed1f0 // FUNCTION: SHH360 0x82c80578
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.StopLayeredSequence(1, 0); c.IV.WeaponToRestore_ID = c.Inventory_GetPickupID(0); c.Inventory_EquipID(c.Weapon_GetID("pipe"), true, 0, false); c.Grapple_Grab(true, false, false); c.Target_Trans("BloodBoss_Pipe_BiPry_Into_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x108ed210 // FUNCTION: SHH360 0x82c80580








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Pipe_BiPry_Struggle_GA, 0, 10, false);) // FUNCTION: SHH 0x108ed290 // FUNCTION: SHH360 0x82c80640


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TFrameRangeCondition condition(0, 109, -1), ) // FUNCTION: SHH 0x108ed2c0 // FUNCTION: SHH360 0x82c80660
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TFrameRangeCondition condition(110, 110, 0), c.Anim_SetSpeed(0.1f, 0);) // FUNCTION: SHH 0x108ed2e0 // FUNCTION: SHH360 0x82c80668

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TFrameRangeCondition condition(111, 114, -1), ) // FUNCTION: SHH 0x108ed310 // FUNCTION: SHH360 0x82c80680
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TFrameRangeCondition condition(115, 115, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x108ed330 // FUNCTION: SHH360 0x82c80688

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex, TFrameRangeCondition condition(117, 120, -1), ) // FUNCTION: SHH 0x108ed360 // FUNCTION: SHH360 0x82c806a0
SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_BiPry_Into_GA, char_script_Alex) // FUNCTION: SHH 0x108ed380 // FUNCTION: SHH360 0x82c806a8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_BiPry_Into_GA) // FUNCTION: SHH360 0x82c848c0




short sq_idx_Alex_Pipe_BiPry_Struggle_GA;
SCRIPT_SEQUENCE(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex, "Alex_Pipe_BiPry_Struggle_GA", sq_idx_Alex_Pipe_BiPry_Struggle_GA) // FUNCTION: SHH 0x108ed3b0 // FUNCTION: SHH360 0x82c84910

SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_BiPry_Struggle_GA) // FUNCTION: SHH 0x108ed400 // FUNCTION: SHH360 0x82c85b58
	m_ScriptBinds.Add(TString("charBloodboss"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_BB_Pry";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_BiPry_Struggle_GA) // FUNCTION: SHH 0x108ed490 // FUNCTION: SHH360 0x82c82e50
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ed570 // FUNCTION: SHH360 0x82c806b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0; c.rScarletPryTime = TGO::GetTotalElapsedGameTime(); c.Target_Trans("BloodBoss_Pipe_BiPry_Struggle_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x108ed590 // FUNCTION: SHH360 0x82c806b8




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108ed5e0 // FUNCTION: SHH360 0x82c80728


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Alex_Pipe_BiPry_Suc_GA, 0, 10, false);) // FUNCTION: SHH 0x108ed600 // FUNCTION: SHH360 0x82c80738


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex, TFrameRangeCondition condition(121, -1, -1), ) // FUNCTION: SHH 0x108ed630 // FUNCTION: SHH360 0x82c80758
SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_BiPry_Struggle_GA, char_script_Alex) // FUNCTION: SHH 0x108ed650 // FUNCTION: SHH360 0x82c80760
	if (c.Anim_GetTick(0) < 292)
	{
		if (c.gbCommand_WasOn(5, 0, 0, 2))
		{
			c.iButtonPressCounter++;
		}
		float rGameTime = TGO::GetTotalElapsedGameTime();
		if (rGameTime > c.rScarletPryTime + 1.0f)
		{
			if (c.iButtonPressCounter < 6)
			{
				c.Blend(sq_idx_Alex_Pipe_BiPry_Fail_GA, 0, 10, false);
			}
			else
			{
				c.rScarletPryTime = rGameTime;
				c.iButtonPressCounter = 0;
			}
		}
	}






SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_BiPry_Struggle_GA) // FUNCTION: SHH360 0x82c84978




short sq_idx_Alex_Pipe_BiPry_Suc_GA;
SCRIPT_SEQUENCE(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, "Alex_Pipe_BiPry_Suc_GA", sq_idx_Alex_Pipe_BiPry_Suc_GA) // FUNCTION: SHH 0x108ed720 // FUNCTION: SHH360 0x82c849c8

SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_BiPry_Suc_GA) // FUNCTION: SHH 0x108ed770 // FUNCTION: SHH360 0x82c85bc8
	m_ScriptBinds.Add(TString("charBloodboss"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_BB_Pry_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_BiPry_Suc_GA) // FUNCTION: SHH 0x108ed800 // FUNCTION: SHH360 0x82c82f48
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ed960 // FUNCTION: SHH360 0x82c80830
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Target_Trans("BloodBoss_Pipe_BiPry_Suc_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x108ed980 // FUNCTION: SHH360 0x82c80838
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ResetCamera(1.0f);) // FUNCTION: SHH 0x108ed9c0 // FUNCTION: SHH360 0x82c80888


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, TFrameRangeCondition condition(0, 74, -1), ) // FUNCTION: SHH 0x108ed9f0 // FUNCTION: SHH360 0x82c80898
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, TFrameRangeCondition condition(75, 75, 0), c.Grapple_Release();) // FUNCTION: SHH 0x108eda10 // FUNCTION: SHH360 0x82c808a0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex, TFrameRangeCondition condition(76, 100, -1), ) // FUNCTION: SHH 0x108eda30 // FUNCTION: SHH360 0x82c808a8
SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_BiPry_Suc_GA, char_script_Alex) // FUNCTION: SHH 0x108eda50 // FUNCTION: SHH360 0x82c808b0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_BiPry_Suc_GA) // FUNCTION: SHH360 0x82c84a30




short sq_idx_Alex_Pipe_BiPry_Fail_GA;
SCRIPT_SEQUENCE(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex, "Alex_Pipe_BiPry_Fail_GA", sq_idx_Alex_Pipe_BiPry_Fail_GA) // FUNCTION: SHH 0x108eda80 // FUNCTION: SHH360 0x82c84a80

SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_BiPry_Fail_GA) // FUNCTION: SHH 0x108edad0 // FUNCTION: SHH360 0x82c85c38
	m_ScriptBinds.Add(TString("charBloodboss"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_BB_Pry_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_BiPry_Fail_GA) // FUNCTION: SHH 0x108edb60 // FUNCTION: SHH360 0x82c830a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108edc40 // FUNCTION: SHH360 0x82c808b8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Target_Trans("BloodBoss_Pipe_BiPry_Fail_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x108edc60 // FUNCTION: SHH360 0x82c808c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EquipID(c.IV.WeaponToRestore_ID, true, 0, false); c.IV.WeaponToRestore_ID = 0; c.ResetCamera(1.0f);) // FUNCTION: SHH 0x108edca0 // FUNCTION: SHH360 0x82c80910





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108edcf0 // FUNCTION: SHH360 0x82c80968


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex, TFrameRangeCondition condition(0, 160, -1), ) // FUNCTION: SHH 0x108edd20 // FUNCTION: SHH360 0x82c80978
SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_BiPry_Fail_GA, char_script_Alex) // FUNCTION: SHH 0x108edd40 // FUNCTION: SHH360 0x82c80980

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_BiPry_Fail_GA) // FUNCTION: SHH360 0x82c84ae8




short sq_idx_Alex_Pipe_QuadStunStab_GA;
SCRIPT_SEQUENCE(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex, "Alex_Pipe_QuadStunStab_GA", sq_idx_Alex_Pipe_QuadStunStab_GA) // FUNCTION: SHH 0x108edd70 // FUNCTION: SHH360 0x82c84b38

SCRIPT_SEQUENCE_INIT(seq_Alex_Pipe_QuadStunStab_GA) // FUNCTION: SHH 0x108eddc0 // FUNCTION: SHH360 0x82c85ca8
	m_ScriptBinds.Add(TString("charBloodboss"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_BB_SemiFin_Att";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Pipe_QuadStunStab_GA) // FUNCTION: SHH 0x108ede60 // FUNCTION: SHH360 0x82c83198
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108edf40 // FUNCTION: SHH360 0x82c80988
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.StopLayeredSequence(1, 0); c.IV.WeaponToRestore_ID = c.Inventory_GetPickupID(0); c.Inventory_EquipID(c.Weapon_GetID("pipe"), true, 0, false); c.Grapple_Grab(true, false, false); c.Target_Trans("BloodBoss_Pipe_QuadStunStab_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x108edf60 // FUNCTION: SHH360 0x82c80990








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.TargetHealth_GetPoints(c.stalkTarget) != 0.0f) { c.Inventory_EquipID(c.IV.WeaponToRestore_ID, true, 0, false); } c.IV.WeaponToRestore_ID = 0; c.ResetCamera(1.0f);) // FUNCTION: SHH 0x108edfe0 // FUNCTION: SHH360 0x82c80a50








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108ee050 // FUNCTION: SHH360 0x82c80ac8


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ee080 // FUNCTION: SHH360 0x82c80ad8
SCRIPT_SEQUENCE_TICK(seq_Alex_Pipe_QuadStunStab_GA, char_script_Alex) // FUNCTION: SHH 0x108ee0a0 // FUNCTION: SHH360 0x82c80ae0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Pipe_QuadStunStab_GA) // FUNCTION: SHH360 0x82c84ba0










short sq_idx_GA_NDL_Knife_Finish;
SCRIPT_SEQUENCE(seq_GA_NDL_Knife_Finish, char_script_Alex, "GA_NDL_Knife_Finish", sq_idx_GA_NDL_Knife_Finish) // FUNCTION: SHH 0x108ee0d0 // FUNCTION: SHH360 0x82c84bf0

SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Knife_Finish) // FUNCTION: SHH 0x108ee120 // FUNCTION: SHH360 0x82c85d28
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALXNDL_Knife_Finish";

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Knife_Finish) // FUNCTION: SHH 0x108ee1b0 // FUNCTION: SHH360 0x82c83288
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ee330 // FUNCTION: SHH360 0x82c80ae8
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.Target_Trans("GR_NDL_Knife_Finish", 0, 0, false, 0, 0.0f, false, 0); c.AnimCam_RandomPlay(c.CAM_GA_NDL_Knife_Finisher, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ee350 // FUNCTION: SHH360 0x82c80af0





	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ee3e0 // FUNCTION: SHH360 0x82c80bb0
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108ee410 // FUNCTION: SHH360 0x82c80bf0


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TFrameRangeCondition condition(0, 166, -1), ) // FUNCTION: SHH 0x108ee440 // FUNCTION: SHH360 0x82c80c00
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TFrameRangeCondition condition(167, 167, 0), c.Grapple_Release();) // FUNCTION: SHH 0x108ee460 // FUNCTION: SHH360 0x82c80c08

	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Knife_Finish, char_script_Alex, TFrameRangeCondition condition(168, -1, -1), ) // FUNCTION: SHH 0x108ee480 // FUNCTION: SHH360 0x82c80c10
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Knife_Finish, char_script_Alex) // FUNCTION: SHH 0x108ee4a0 // FUNCTION: SHH360 0x82c80c18

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Knife_Finish) // FUNCTION: SHH360 0x82c84c58



short sq_idx_GA_NDL_Pipe_Finish;
SCRIPT_SEQUENCE(seq_GA_NDL_Pipe_Finish, char_script_Alex, "GA_NDL_Pipe_Finish", sq_idx_GA_NDL_Pipe_Finish) // FUNCTION: SHH 0x108ee4d0 // FUNCTION: SHH360 0x82c84ca8

SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Pipe_Finish) // FUNCTION: SHH 0x108ee520 // FUNCTION: SHH360 0x82c85d98
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALXNDL_Pipe_Finish";

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Pipe_Finish) // FUNCTION: SHH 0x108ee5b0 // FUNCTION: SHH360 0x82c833f8
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108ee730 // FUNCTION: SHH360 0x82c80c20
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.Target_Trans("GR_NDL_Pipe_Finish", 0, 0, false, 0, 0.0f, false, 0); c.AnimCam_RandomPlay(c.CAM_GA_NDL_Pipe_Finisher, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108ee750 // FUNCTION: SHH360 0x82c80c28





	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108ee7e0 // FUNCTION: SHH360 0x82c80ce8
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108ee810 // FUNCTION: SHH360 0x82c80d28


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TFrameRangeCondition condition(0, 144, -1), ) // FUNCTION: SHH 0x108ee840 // FUNCTION: SHH360 0x82c80d38
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TFrameRangeCondition condition(145, 145, 0), c.Grapple_Release();) // FUNCTION: SHH 0x108ee860 // FUNCTION: SHH360 0x82c80d40

	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Pipe_Finish, char_script_Alex, TFrameRangeCondition condition(146, -1, -1), ) // FUNCTION: SHH 0x108ee880 // FUNCTION: SHH360 0x82c80d48
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Pipe_Finish, char_script_Alex) // FUNCTION: SHH 0x108ee8a0 // FUNCTION: SHH360 0x82c80d50

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Pipe_Finish) // FUNCTION: SHH360 0x82c84d10



short sq_idx_GA_NDL_Axe_Finish;
SCRIPT_SEQUENCE(seq_GA_NDL_Axe_Finish, char_script_Alex, "GA_NDL_Axe_Finish", sq_idx_GA_NDL_Axe_Finish) // FUNCTION: SHH 0x108ee8d0 // FUNCTION: SHH360 0x82c84d60

SCRIPT_SEQUENCE_INIT(seq_GA_NDL_Axe_Finish) // FUNCTION: SHH 0x108ee920 // FUNCTION: SHH360 0x82c85e08
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALXNDL_Axe_Finish";

SCRIPT_SEQUENCE_EVENTS(seq_GA_NDL_Axe_Finish) // FUNCTION: SHH 0x108ee9b0 // FUNCTION: SHH360 0x82c83568
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108eeb30 // FUNCTION: SHH360 0x82c80d58
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.Target_Trans("GR_NDL_Axe_Finish", 0, 0, false, 0, 0.0f, false, 0); c.AnimCam_RandomPlay(c.CAM_GA_NDL_Axe_Finisher, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108eeb50 // FUNCTION: SHH360 0x82c80d60





	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108eebe0 // FUNCTION: SHH360 0x82c80e20
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108eec10 // FUNCTION: SHH360 0x82c80e60


	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TFrameRangeCondition condition(0, 126, -1), ) // FUNCTION: SHH 0x108eec40 // FUNCTION: SHH360 0x82c80e70
	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TFrameRangeCondition condition(127, 127, 0), c.Grapple_Release();) // FUNCTION: SHH 0x108eec60 // FUNCTION: SHH360 0x82c80e78

	SCRIPT_SEQUENCE_EVENT(seq_GA_NDL_Axe_Finish, char_script_Alex, TFrameRangeCondition condition(128, -1, -1), ) // FUNCTION: SHH 0x108eec80 // FUNCTION: SHH360 0x82c80e80
SCRIPT_SEQUENCE_TICK(seq_GA_NDL_Axe_Finish, char_script_Alex) // FUNCTION: SHH 0x108eeca0 // FUNCTION: SHH360 0x82c80e88

SCRIPT_SEQUENCE_INSTANCE(seq_GA_NDL_Axe_Finish) // FUNCTION: SHH360 0x82c84dc8












































short sq_idx_GA_SAM_Knife_Finish;
SCRIPT_SEQUENCE(seq_GA_SAM_Knife_Finish, char_script_Alex, "GA_SAM_Knife_Finish", sq_idx_GA_SAM_Knife_Finish) SCRIPT_SEQUENCE_INIT(seq_GA_SAM_Knife_Finish) m_ScriptBinds.Add(TString("charSiam")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "GA_ALX_Knife_SAM_Finisher"; SCRIPT_SEQUENCE_EVENTS(seq_GA_SAM_Knife_Finish) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.Target_Trans("GR_SAM_Knife_Finish", 0, 0, false, 0, 0.0f, false, 0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_RandomPlay(c.GA_ALX_Knife_SAM_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true); }) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.AnimCam_StopFinisherCam();) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TFrameRangeCondition condition(0, 238, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TFrameRangeCondition condition(239, 239, 0), c.Grapple_Release();) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Knife_Finish, char_script_Alex, TFrameRangeCondition condition(240, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_SAM_Knife_Finish, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_GA_SAM_Knife_Finish) short sq_idx_GA_SAM_Pipe_Finish; // FUNCTION: SHH 0x108eecd0 // FUNCTION: SHH 0x108eed20 // FUNCTION: SHH 0x108eedb0 // FUNCTION: SHH 0x108eef30 // FUNCTION: SHH 0x108eef50 // FUNCTION: SHH 0x108ef000 // FUNCTION: SHH 0x108ef030 // FUNCTION: SHH 0x108ef060 // FUNCTION: SHH 0x108ef080 // FUNCTION: SHH 0x108ef0a0 // FUNCTION: SHH 0x108ef0c0 // FUNCTION: SHH360 0x82c84e18 // FUNCTION: SHH360 0x82c85e78 // FUNCTION: SHH360 0x82c836d8 // FUNCTION: SHH360 0x82c80e90 // FUNCTION: SHH360 0x82c80e98 // FUNCTION: SHH360 0x82c80f90 // FUNCTION: SHH360 0x82c80fd0 // FUNCTION: SHH360 0x82c80fe0 // FUNCTION: SHH360 0x82c80fe8 // FUNCTION: SHH360 0x82c80ff0 // FUNCTION: SHH360 0x82c80ff8 // FUNCTION: SHH360 0x82c84e80
SCRIPT_SEQUENCE(seq_GA_SAM_Pipe_Finish, char_script_Alex, "GA_SAM_Pipe_Finish", sq_idx_GA_SAM_Pipe_Finish) SCRIPT_SEQUENCE_INIT(seq_GA_SAM_Pipe_Finish) m_ScriptBinds.Add(TString("charSiam")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "GA_ALX_Pipe_SAM_Finisher"; SCRIPT_SEQUENCE_EVENTS(seq_GA_SAM_Pipe_Finish) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.Target_Trans("GR_SAM_Pipe_Finish", 0, 0, false, 0, 0.0f, false, 0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_RandomPlay(c.GA_ALX_Pipe_SAM_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true); }) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.AnimCam_StopFinisherCam();) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TFrameRangeCondition condition(0, 265, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TFrameRangeCondition condition(266, 266, 0), c.Grapple_Release();) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Pipe_Finish, char_script_Alex, TFrameRangeCondition condition(267, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_SAM_Pipe_Finish, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_GA_SAM_Pipe_Finish) short sq_idx_GA_SAM_Axe_Finish; // FUNCTION: SHH 0x108ef0f0 // FUNCTION: SHH 0x108ef140 // FUNCTION: SHH 0x108ef1d0 // FUNCTION: SHH 0x108ef350 // FUNCTION: SHH 0x108ef370 // FUNCTION: SHH 0x108ef420 // FUNCTION: SHH 0x108ef450 // FUNCTION: SHH 0x108ef480 // FUNCTION: SHH 0x108ef4a0 // FUNCTION: SHH 0x108ef4c0 // FUNCTION: SHH 0x108ef4e0 // FUNCTION: SHH360 0x82c84ed0 // FUNCTION: SHH360 0x82c85ee8 // FUNCTION: SHH360 0x82c83848 // FUNCTION: SHH360 0x82c81000 // FUNCTION: SHH360 0x82c81008 // FUNCTION: SHH360 0x82c81100 // FUNCTION: SHH360 0x82c81140 // FUNCTION: SHH360 0x82c81150 // FUNCTION: SHH360 0x82c81158 // FUNCTION: SHH360 0x82c81160 // FUNCTION: SHH360 0x82c81168 // FUNCTION: SHH360 0x82c84f38
SCRIPT_SEQUENCE(seq_GA_SAM_Axe_Finish, char_script_Alex, "GA_SAM_Axe_Finish", sq_idx_GA_SAM_Axe_Finish) SCRIPT_SEQUENCE_INIT(seq_GA_SAM_Axe_Finish) m_ScriptBinds.Add(TString("charSiam")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "GA_ALX_Axe_SAM_Finisher"; SCRIPT_SEQUENCE_EVENTS(seq_GA_SAM_Axe_Finish) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.Target_Trans("GR_SAM_Axe_Finish", 0, 0, false, 0, 0.0f, false, 0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_RandomPlay(c.GA_ALX_Axe_SAM_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true); }) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.AnimCam_StopFinisherCam();) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TFrameRangeCondition condition(0, 133, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TFrameRangeCondition condition(134, 134, 0), c.Grapple_Release();) SCRIPT_SEQUENCE_EVENT(seq_GA_SAM_Axe_Finish, char_script_Alex, TFrameRangeCondition condition(135, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_SAM_Axe_Finish, char_script_Alex) SCRIPT_SEQUENCE_INSTANCE(seq_GA_SAM_Axe_Finish) // FUNCTION: SHH 0x108ef510 // FUNCTION: SHH 0x108ef560 // FUNCTION: SHH 0x108ef5f0 // FUNCTION: SHH 0x108ef770 // FUNCTION: SHH 0x108ef790 // FUNCTION: SHH 0x108ef840 // FUNCTION: SHH 0x108ef870 // FUNCTION: SHH 0x108ef8a0 // FUNCTION: SHH 0x108ef8c0 // FUNCTION: SHH 0x108ef8e0 // FUNCTION: SHH 0x108ef900 // FUNCTION: SHH360 0x82c84f88 // FUNCTION: SHH360 0x82c85f58 // FUNCTION: SHH360 0x82c839b8 // FUNCTION: SHH360 0x82c81170 // FUNCTION: SHH360 0x82c81178 // FUNCTION: SHH360 0x82c81270 // FUNCTION: SHH360 0x82c812b0 // FUNCTION: SHH360 0x82c812c0 // FUNCTION: SHH360 0x82c812c8 // FUNCTION: SHH360 0x82c812d0 // FUNCTION: SHH360 0x82c812d8 // FUNCTION: SHH360 0x82c84ff0









short sq_idx_Alex_Finisher_Order_Knife_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex, "Alex_Finisher_Order_Knife_GA", sq_idx_Alex_Finisher_Order_Knife_GA) // FUNCTION: SHH 0x108ef930 // FUNCTION: SHH360 0x82c85040

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Order_Knife_GA) // FUNCTION: SHH 0x108ef980 // FUNCTION: SHH360 0x82c85fc8
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Knife_ODR_Finisher";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Order_Knife_GA) // FUNCTION: SHH 0x108efa60 // FUNCTION: SHH360 0x82c83b28
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108efb40 // FUNCTION: SHH360 0x82c812e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Knife_ORD_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108efb60 // FUNCTION: SHH360 0x82c812e8




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108efbd0 // FUNCTION: SHH360 0x82c81378
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108efc00 // FUNCTION: SHH360 0x82c813b8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108efc30 // FUNCTION: SHH360 0x82c813f8
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Order_Knife_GA, char_script_Alex) // FUNCTION: SHH 0x108efc50 // FUNCTION: SHH360 0x82c81400

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Order_Knife_GA) // FUNCTION: SHH360 0x82c850a8



short sq_idx_Alex_Finisher_Order_Pipe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex, "Alex_Finisher_Order_Pipe_GA", sq_idx_Alex_Finisher_Order_Pipe_GA) // FUNCTION: SHH 0x108efc80 // FUNCTION: SHH360 0x82c850f8

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Order_Pipe_GA) // FUNCTION: SHH 0x108efcd0 // FUNCTION: SHH360 0x82c86078
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Pipe_ODR_Finisher";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Order_Pipe_GA) // FUNCTION: SHH 0x108efdb0 // FUNCTION: SHH360 0x82c83c18
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108efe90 // FUNCTION: SHH360 0x82c81408
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Pipe_ORD_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108efeb0 // FUNCTION: SHH360 0x82c81410




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108eff20 // FUNCTION: SHH360 0x82c814a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108eff50 // FUNCTION: SHH360 0x82c814e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108eff80 // FUNCTION: SHH360 0x82c81520
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Order_Pipe_GA, char_script_Alex) // FUNCTION: SHH 0x108effa0 // FUNCTION: SHH360 0x82c81528

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Order_Pipe_GA) // FUNCTION: SHH360 0x82c85160



short sq_idx_Alex_Finisher_Order_Axe_GA;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex, "Alex_Finisher_Order_Axe_GA", sq_idx_Alex_Finisher_Order_Axe_GA) // FUNCTION: SHH 0x108effd0 // FUNCTION: SHH360 0x82c851b0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Order_Axe_GA) // FUNCTION: SHH 0x108f0020 // FUNCTION: SHH360 0x82c86128
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GA_ALX_Axe_ODR_Finisher";


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Order_Axe_GA) // FUNCTION: SHH 0x108f0100 // FUNCTION: SHH360 0x82c83d08
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f01e0 // FUNCTION: SHH360 0x82c81530
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); c.Grapple_Grab(true, false, false); c.AnimCam_RandomPlay(c.GA_ALX_Axe_ORD_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x108f0200 // FUNCTION: SHH360 0x82c81538




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AnimCam_StopFinisherCam();) // FUNCTION: SHH 0x108f0270 // FUNCTION: SHH360 0x82c815c8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.Grapple_Release();) // FUNCTION: SHH 0x108f02a0 // FUNCTION: SHH360 0x82c81608
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f02d0 // FUNCTION: SHH360 0x82c81648
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Order_Axe_GA, char_script_Alex) // FUNCTION: SHH 0x108f02f0 // FUNCTION: SHH360 0x82c81650

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Order_Axe_GA) // FUNCTION: SHH360 0x82c85218

// FUNCTION: SHH360 0x831a3998 static ??__Eseq_Alex_Finisher_Feral_Knife_GA_inst@seq_Alex_Finisher_Feral_Knife_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3a10 static ??__Eseq_Alex_Finisher_Feral_Pipe_GA_inst@seq_Alex_Finisher_Feral_Pipe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3a88 static ??__Eseq_Alex_Finisher_Feral_Saw_GA_inst@seq_Alex_Finisher_Feral_Saw_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3b00 static ??__Eseq_Alex_Finisher_Feral_Axe_GA_inst@seq_Alex_Finisher_Feral_Axe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3b78 static ??__Eseq_Alex_Finisher_Axehead_Pipe_GA_inst@seq_Alex_Finisher_Axehead_Pipe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3bf0 static ??__Eseq_Alex_Finisher_Axehead_Knife_GA_inst@seq_Alex_Finisher_Axehead_Knife_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3c68 static ??__Eseq_Alex_Finisher_Axehead_Axe_GA_inst@seq_Alex_Finisher_Axehead_Axe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3ce0 static ??__Eseq_Alex_Finisher_Nurse_Knife_GA_inst@seq_Alex_Finisher_Nurse_Knife_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3d58 static ??__Eseq_Alex_Finisher_Nurse_Pipe_GA_inst@seq_Alex_Finisher_Nurse_Pipe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3dd0 static ??__Eseq_Alex_Finisher_Nurse_Axe_GA_inst@seq_Alex_Finisher_Nurse_Axe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3e48 static ??__Eseq_Alex_Finisher_Nurse_Saw_GA_inst@seq_Alex_Finisher_Nurse_Saw_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3ec0 static ??__Eseq_Alex_Finisher_Smog_Knife_GA_inst@seq_Alex_Finisher_Smog_Knife_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3f38 static ??__Eseq_Alex_Finisher_Smog_Pipe_GA_inst@seq_Alex_Finisher_Smog_Pipe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a3fb0 static ??__Eseq_Alex_Finisher_Smog_Axe_GA_inst@seq_Alex_Finisher_Smog_Axe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4028 static ??__Eseq_Alex_Sepulcher_Finisher_Attempt_inst@seq_Alex_Sepulcher_Finisher_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a40a0 static ??__Eseq_Alex_Pipe_BiPry_Into_GA_inst@seq_Alex_Pipe_BiPry_Into_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4118 static ??__Eseq_Alex_Pipe_BiPry_Struggle_GA_inst@seq_Alex_Pipe_BiPry_Struggle_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4190 static ??__Eseq_Alex_Pipe_BiPry_Suc_GA_inst@seq_Alex_Pipe_BiPry_Suc_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4208 static ??__Eseq_Alex_Pipe_BiPry_Fail_GA_inst@seq_Alex_Pipe_BiPry_Fail_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4280 static ??__Eseq_Alex_Pipe_QuadStunStab_GA_inst@seq_Alex_Pipe_QuadStunStab_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a42f8 static ??__Eseq_GA_NDL_Knife_Finish_inst@seq_GA_NDL_Knife_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4370 static ??__Eseq_GA_NDL_Pipe_Finish_inst@seq_GA_NDL_Pipe_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a43e8 static ??__Eseq_GA_NDL_Axe_Finish_inst@seq_GA_NDL_Axe_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4460 static ??__Eseq_GA_SAM_Knife_Finish_inst@seq_GA_SAM_Knife_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a44d8 static ??__Eseq_GA_SAM_Pipe_Finish_inst@seq_GA_SAM_Pipe_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4550 static ??__Eseq_GA_SAM_Axe_Finish_inst@seq_GA_SAM_Axe_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a45c8 static ??__Eseq_Alex_Finisher_Order_Knife_GA_inst@seq_Alex_Finisher_Order_Knife_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4640 static ??__Eseq_Alex_Finisher_Order_Pipe_GA_inst@seq_Alex_Finisher_Order_Pipe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a46b8 static ??__Eseq_Alex_Finisher_Order_Axe_GA_inst@seq_Alex_Finisher_Order_Axe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4a08 static ??__Fseq_Alex_Finisher_Feral_Knife_GA_inst@seq_Alex_Finisher_Feral_Knife_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4a60 static ??__Fseq_Alex_Finisher_Feral_Pipe_GA_inst@seq_Alex_Finisher_Feral_Pipe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4ab8 static ??__Fseq_Alex_Finisher_Feral_Saw_GA_inst@seq_Alex_Finisher_Feral_Saw_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4b10 static ??__Fseq_Alex_Finisher_Feral_Axe_GA_inst@seq_Alex_Finisher_Feral_Axe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4b68 static ??__Fseq_Alex_Finisher_Axehead_Pipe_GA_inst@seq_Alex_Finisher_Axehead_Pipe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4bc0 static ??__Fseq_Alex_Finisher_Axehead_Knife_GA_inst@seq_Alex_Finisher_Axehead_Knife_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4c18 static ??__Fseq_Alex_Finisher_Axehead_Axe_GA_inst@seq_Alex_Finisher_Axehead_Axe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4c70 static ??__Fseq_Alex_Finisher_Nurse_Knife_GA_inst@seq_Alex_Finisher_Nurse_Knife_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4cc8 static ??__Fseq_Alex_Finisher_Nurse_Pipe_GA_inst@seq_Alex_Finisher_Nurse_Pipe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4d20 static ??__Fseq_Alex_Finisher_Nurse_Axe_GA_inst@seq_Alex_Finisher_Nurse_Axe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4d78 static ??__Fseq_Alex_Finisher_Nurse_Saw_GA_inst@seq_Alex_Finisher_Nurse_Saw_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4dd0 static ??__Fseq_Alex_Finisher_Smog_Knife_GA_inst@seq_Alex_Finisher_Smog_Knife_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4e28 static ??__Fseq_Alex_Finisher_Smog_Pipe_GA_inst@seq_Alex_Finisher_Smog_Pipe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4e80 static ??__Fseq_Alex_Finisher_Smog_Axe_GA_inst@seq_Alex_Finisher_Smog_Axe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4ed8 static ??__Fseq_Alex_Sepulcher_Finisher_Attempt_inst@seq_Alex_Sepulcher_Finisher_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4f30 static ??__Fseq_Alex_Pipe_BiPry_Into_GA_inst@seq_Alex_Pipe_BiPry_Into_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4f88 static ??__Fseq_Alex_Pipe_BiPry_Struggle_GA_inst@seq_Alex_Pipe_BiPry_Struggle_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e4fe0 static ??__Fseq_Alex_Pipe_BiPry_Suc_GA_inst@seq_Alex_Pipe_BiPry_Suc_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5038 static ??__Fseq_Alex_Pipe_BiPry_Fail_GA_inst@seq_Alex_Pipe_BiPry_Fail_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5090 static ??__Fseq_Alex_Pipe_QuadStunStab_GA_inst@seq_Alex_Pipe_QuadStunStab_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e50e8 static ??__Fseq_GA_NDL_Knife_Finish_inst@seq_GA_NDL_Knife_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5140 static ??__Fseq_GA_NDL_Pipe_Finish_inst@seq_GA_NDL_Pipe_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5198 static ??__Fseq_GA_NDL_Axe_Finish_inst@seq_GA_NDL_Axe_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e51f0 static ??__Fseq_GA_SAM_Knife_Finish_inst@seq_GA_SAM_Knife_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5248 static ??__Fseq_GA_SAM_Pipe_Finish_inst@seq_GA_SAM_Pipe_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e52a0 static ??__Fseq_GA_SAM_Axe_Finish_inst@seq_GA_SAM_Axe_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e52f8 static ??__Fseq_Alex_Finisher_Order_Knife_GA_inst@seq_Alex_Finisher_Order_Knife_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5350 static ??__Fseq_Alex_Finisher_Order_Pipe_GA_inst@seq_Alex_Finisher_Order_Pipe_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e53a8 static ??__Fseq_Alex_Finisher_Order_Axe_GA_inst@seq_Alex_Finisher_Order_Axe_GA_namespace@@YAXXZ
