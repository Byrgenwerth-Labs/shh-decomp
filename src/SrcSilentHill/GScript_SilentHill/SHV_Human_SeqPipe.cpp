// SHV_Human_SeqPipe.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"














short sq_idx_Pipe_Idle;
SCRIPT_SEQUENCE(seq_Pipe_Idle, char_script_Human, "Pipe_Idle", sq_idx_Pipe_Idle) // FUNCTION: SHH 0x10b471d0 // FUNCTION: SHH360 0x82e32b68

SCRIPT_SEQUENCE_INIT(seq_Pipe_Idle) // FUNCTION: SHH 0x10b47220 // FUNCTION: SHH360 0x82e32bd0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Idle";


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Idle) // FUNCTION: SHH 0x10b47360 // FUNCTION: SHH360 0x82e2ccd8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b473e0 // FUNCTION: SHH360 0x82e29cd8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b47400 // FUNCTION: SHH360 0x82e29ce0
SCRIPT_SEQUENCE_TICK(seq_Pipe_Idle, char_script_Human) // FUNCTION: SHH 0x10b47420 // FUNCTION: SHH360 0x82e29ce8

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Idle) // FUNCTION: SHH360 0x82e31080



short sq_idx_Pipe_Idle_Look;
SCRIPT_SEQUENCE(seq_Pipe_Idle_Look, char_script_Human, "Pipe_Idle_Look", sq_idx_Pipe_Idle_Look) // FUNCTION: SHH 0x10b47450 // FUNCTION: SHH360 0x82e310d0

SCRIPT_SEQUENCE_INIT(seq_Pipe_Idle_Look) // FUNCTION: SHH 0x10b474a0 // FUNCTION: SHH360 0x82e32cb8
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Look";
	m_speed = 1.25f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Idle_Look) // FUNCTION: SHH 0x10b475e0 // FUNCTION: SHH360 0x82e2cd80
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b476c0 // FUNCTION: SHH 0x10b476e0 // FUNCTION: SHH 0x10b47740 // FUNCTION: SHH 0x10b47760 // FUNCTION: SHH360 0x82e29cf0 // FUNCTION: SHH360 0x82e29cf8 // FUNCTION: SHH360 0x82e29d70 // FUNCTION: SHH360 0x82e29d80
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b47790 // FUNCTION: SHH360 0x82e29d98
SCRIPT_SEQUENCE_TICK(seq_Pipe_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b477b0 // FUNCTION: SHH360 0x82e29da0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Idle_Look) // FUNCTION: SHH360 0x82e31138




short sq_idx_Pipe_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Pipe_Idle_ToStalk, char_script_Human, "Pipe_Idle_ToStalk", sq_idx_Pipe_Idle_ToStalk) // FUNCTION: SHH 0x10b477e0 // FUNCTION: SHH360 0x82e31188

SCRIPT_SEQUENCE_INIT(seq_Pipe_Idle_ToStalk) // FUNCTION: SHH 0x10b47830 // FUNCTION: SHH360 0x82e32da0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_IdleToStalk";
	m_speed = 1.25f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Idle_ToStalk) // FUNCTION: SHH 0x10b47970 // FUNCTION: SHH360 0x82e2ce70
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b47a50 // FUNCTION: SHH 0x10b47a70 // FUNCTION: SHH 0x10b47a90 // FUNCTION: SHH 0x10b47ab0 // FUNCTION: SHH360 0x82e29da8 // FUNCTION: SHH360 0x82e29db0 // FUNCTION: SHH360 0x82e29dc0 // FUNCTION: SHH360 0x82e29dd0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b47af0 // FUNCTION: SHH360 0x82e29e18
SCRIPT_SEQUENCE_TICK(seq_Pipe_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b47b50 // FUNCTION: SHH360 0x82e29e88

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Idle_ToStalk) // FUNCTION: SHH360 0x82e311f0



short sq_idx_Pipe_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Pipe_Idle_FromStalk, char_script_Human, "Pipe_Idle_FromStalk", sq_idx_Pipe_Idle_FromStalk) // FUNCTION: SHH 0x10b47b80 // FUNCTION: SHH360 0x82e31240

SCRIPT_SEQUENCE_INIT(seq_Pipe_Idle_FromStalk) // FUNCTION: SHH 0x10b47bd0 // FUNCTION: SHH360 0x82e32e88
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_StalkToIdle";


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Idle_FromStalk) // FUNCTION: SHH 0x10b47d00 // FUNCTION: SHH360 0x82e2cf60
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b47de0 // FUNCTION: SHH 0x10b47e00 // FUNCTION: SHH 0x10b47e20 // FUNCTION: SHH 0x10b47e40 // FUNCTION: SHH360 0x82e29e90 // FUNCTION: SHH360 0x82e29e98 // FUNCTION: SHH360 0x82e29ea8 // FUNCTION: SHH360 0x82e29eb8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b47e70 // FUNCTION: SHH360 0x82e29ed0
SCRIPT_SEQUENCE_TICK(seq_Pipe_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b47e90 // FUNCTION: SHH360 0x82e29ed8

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Idle_FromStalk) // FUNCTION: SHH360 0x82e312a8




short sq_idx_Pipe_OmniNavF;
SCRIPT_SEQUENCE(seq_Pipe_OmniNavF, char_script_Human, "Pipe_OmniNavF", sq_idx_Pipe_OmniNavF) // FUNCTION: SHH 0x10b47ec0 // FUNCTION: SHH360 0x82e312f8

SCRIPT_SEQUENCE_INIT(seq_Pipe_OmniNavF) // FUNCTION: SHH 0x10b47f10 // FUNCTION: SHH360 0x82e32f68
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_WalkF, ALX_Pipe_WalkFR, ALX_Pipe_WalkB, ALX_Pipe_WalkFL, ALX_Pipe_Idle, \t\t\t\t\t\t\t\t\tALX_Pipe_RunF_v2, ALX_Pipe_RunFR_v2, ALX_Pipe_RunB, ALX_Pipe_RunFL_v2, ALX_Pipe_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_OmniNavF) // FUNCTION: SHH 0x10b48070 // FUNCTION: SHH360 0x82e2d050
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_OmniNavF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b480f0 // FUNCTION: SHH360 0x82e29ee0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_OmniNavF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b48110 // FUNCTION: SHH360 0x82e29ee8
SCRIPT_SEQUENCE_TICK(seq_Pipe_OmniNavF, char_script_Human) // FUNCTION: SHH 0x10b48130 // FUNCTION: SHH360 0x82e29ef0
	c.PlayBreathingSounds();
SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_OmniNavF) // FUNCTION: SHH360 0x82e31360



short sq_idx_Pipe_OmniNavB;
SCRIPT_SEQUENCE(seq_Pipe_OmniNavB, char_script_Human, "Pipe_OmniNavB", sq_idx_Pipe_OmniNavB) // FUNCTION: SHH 0x10b48160 // FUNCTION: SHH360 0x82e313b0

SCRIPT_SEQUENCE_INIT(seq_Pipe_OmniNavB) // FUNCTION: SHH 0x10b481b0 // FUNCTION: SHH360 0x82e33068
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_WalkF, ALX_Pipe_WalkBR, ALX_Pipe_WalkB, ALX_Pipe_WalkBL, ALX_Pipe_Idle, \t\t\t\t\t\t\t\t\tALX_Pipe_RunF_v2, ALX_Pipe_RunBR, ALX_Pipe_RunB, ALX_Pipe_RunBL, ALX_Pipe_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_OmniNavB) // FUNCTION: SHH 0x10b48310 // FUNCTION: SHH360 0x82e2d0f8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_OmniNavB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b48390 // FUNCTION: SHH360 0x82e29f28
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_OmniNavB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b483b0 // FUNCTION: SHH360 0x82e29f30
SCRIPT_SEQUENCE_TICK(seq_Pipe_OmniNavB, char_script_Human) // FUNCTION: SHH 0x10b483d0 // FUNCTION: SHH360 0x82e29f38

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_OmniNavB) // FUNCTION: SHH360 0x82e31418




short sq_idx_Pipe_TurnL;
SCRIPT_SEQUENCE(seq_Pipe_TurnL, char_script_Human, "Pipe_TurnL", sq_idx_Pipe_TurnL) // FUNCTION: SHH 0x10b48400 // FUNCTION: SHH360 0x82e31468

SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnL) // FUNCTION: SHH 0x10b48450 // FUNCTION: SHH360 0x82e33168
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_TurnL";


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnL) // FUNCTION: SHH 0x10b485a0 // FUNCTION: SHH360 0x82e2d1a0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b48660 // FUNCTION: SHH360 0x82e29f40
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b48680 // FUNCTION: SHH360 0x82e29f48


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b486b0 // FUNCTION: SHH360 0x82e29f60


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b486e0 // FUNCTION: SHH360 0x82e29f78
SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnL, char_script_Human) // FUNCTION: SHH 0x10b48700 // FUNCTION: SHH360 0x82e29f80

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnL) // FUNCTION: SHH360 0x82e314d0



short sq_idx_Pipe_TurnR;
SCRIPT_SEQUENCE(seq_Pipe_TurnR, char_script_Human, "Pipe_TurnR", sq_idx_Pipe_TurnR) // FUNCTION: SHH 0x10b48730 // FUNCTION: SHH360 0x82e31520

SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnR) // FUNCTION: SHH 0x10b48780 // FUNCTION: SHH360 0x82e33260
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_TurnR";


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnR) // FUNCTION: SHH 0x10b488d0 // FUNCTION: SHH360 0x82e2d278
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b48990 // FUNCTION: SHH360 0x82e29f88
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b489b0 // FUNCTION: SHH360 0x82e29f90


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b489e0 // FUNCTION: SHH360 0x82e29fa8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b48a10 // FUNCTION: SHH360 0x82e29fc0
SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnR, char_script_Human) // FUNCTION: SHH 0x10b48a30 // FUNCTION: SHH360 0x82e29fc8

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnR) // FUNCTION: SHH360 0x82e31588































short sq_idx_Pipe_TurnL90;
SCRIPT_SEQUENCE(seq_Pipe_TurnL90, char_script_Human, "Pipe_TurnL90", sq_idx_Pipe_TurnL90) SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnL90) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_TurnL90_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnL90) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL90, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL90, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(90 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnL90, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnL90) short sq_idx_Pipe_TurnL180; // FUNCTION: SHH 0x10b48a60 // FUNCTION: SHH 0x10b48ab0 // FUNCTION: SHH 0x10b48bf0 // FUNCTION: SHH 0x10b48cd0 // FUNCTION: SHH 0x10b48cf0 // FUNCTION: SHH 0x10b48d10 // FUNCTION: SHH 0x10b48d30 // FUNCTION: SHH 0x10b48d60 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b48db0 // FUNCTION: SHH360 0x82e315d8 // FUNCTION: SHH360 0x82e33358 // FUNCTION: SHH360 0x82e2d350 // FUNCTION: SHH360 0x82e29fd0 // FUNCTION: SHH360 0x82e29fd8 // FUNCTION: SHH360 0x82e29fe0 // FUNCTION: SHH360 0x82e29fe8 // FUNCTION: SHH360 0x82e29ff8 // FUNCTION: SHH360 0x82e2a068 // FUNCTION: SHH360 0x82e31640
SCRIPT_SEQUENCE(seq_Pipe_TurnL180, char_script_Human, "Pipe_TurnL180", sq_idx_Pipe_TurnL180) SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnL180) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_TurnL180_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnL180) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL180, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(180 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnL180, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnL180) short sq_idx_Pipe_TurnR90; // FUNCTION: SHH 0x10b48de0 // FUNCTION: SHH 0x10b48e30 // FUNCTION: SHH 0x10b48f70 // FUNCTION: SHH 0x10b49050 // FUNCTION: SHH 0x10b49070 // FUNCTION: SHH 0x10b49090 // FUNCTION: SHH 0x10b490b0 // FUNCTION: SHH 0x10b490e0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b49130 // FUNCTION: SHH360 0x82e31690 // FUNCTION: SHH360 0x82e33440 // FUNCTION: SHH360 0x82e2d440 // FUNCTION: SHH360 0x82e2a070 // FUNCTION: SHH360 0x82e2a078 // FUNCTION: SHH360 0x82e2a080 // FUNCTION: SHH360 0x82e2a088 // FUNCTION: SHH360 0x82e2a098 // FUNCTION: SHH360 0x82e2a108 // FUNCTION: SHH360 0x82e316f8
SCRIPT_SEQUENCE(seq_Pipe_TurnR90, char_script_Human, "Pipe_TurnR90", sq_idx_Pipe_TurnR90) SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnR90) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_TurnR90_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnR90) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR90, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR90, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(-90 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnR90, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnR90) short sq_idx_Pipe_TurnR180; // FUNCTION: SHH 0x10b49160 // FUNCTION: SHH 0x10b491b0 // FUNCTION: SHH 0x10b492f0 // FUNCTION: SHH 0x10b493d0 // FUNCTION: SHH 0x10b493f0 // FUNCTION: SHH 0x10b49410 // FUNCTION: SHH 0x10b49430 // FUNCTION: SHH 0x10b49460 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b494b0 // FUNCTION: SHH360 0x82e31748 // FUNCTION: SHH360 0x82e33528 // FUNCTION: SHH360 0x82e2d530 // FUNCTION: SHH360 0x82e2a110 // FUNCTION: SHH360 0x82e2a118 // FUNCTION: SHH360 0x82e2a120 // FUNCTION: SHH360 0x82e2a128 // FUNCTION: SHH360 0x82e2a138 // FUNCTION: SHH360 0x82e2a1a8 // FUNCTION: SHH360 0x82e317b0
SCRIPT_SEQUENCE(seq_Pipe_TurnR180, char_script_Human, "Pipe_TurnR180", sq_idx_Pipe_TurnR180) SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnR180) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_TurnR180_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnR180) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR180, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(-180 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnR180, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnR180) // FUNCTION: SHH 0x10b494e0 // FUNCTION: SHH 0x10b49530 // FUNCTION: SHH 0x10b49670 // FUNCTION: SHH 0x10b49750 // FUNCTION: SHH 0x10b49770 // FUNCTION: SHH 0x10b49790 // FUNCTION: SHH 0x10b497b0 // FUNCTION: SHH 0x10b497e0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b49830 // FUNCTION: SHH360 0x82e31800 // FUNCTION: SHH360 0x82e33610 // FUNCTION: SHH360 0x82e2d620 // FUNCTION: SHH360 0x82e2a1b0 // FUNCTION: SHH360 0x82e2a1b8 // FUNCTION: SHH360 0x82e2a1c0 // FUNCTION: SHH360 0x82e2a1c8 // FUNCTION: SHH360 0x82e2a1d8 // FUNCTION: SHH360 0x82e2a248 // FUNCTION: SHH360 0x82e31868



short sq_idx_Pipe_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Pipe_Omni_Stalk, char_script_Human, "Pipe_Omni_Stalk", sq_idx_Pipe_Omni_Stalk) // FUNCTION: SHH 0x10b49860 // FUNCTION: SHH360 0x82e318b8

SCRIPT_SEQUENCE_INIT(seq_Pipe_Omni_Stalk) // FUNCTION: SHH 0x10b498b0 // FUNCTION: SHH360 0x82e336f8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_StalkF, ALX_Pipe_StalkR, ALX_Pipe_StalkB, ALX_Pipe_StalkL, ALX_Pipe_Stalk_Idle";
	m_style = 7;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Omni_Stalk) // FUNCTION: SHH 0x10b49a00 // FUNCTION: SHH360 0x82e2d710
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Omni_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b49a80 // FUNCTION: SHH360 0x82e2a250
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Omni_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b49aa0 // FUNCTION: SHH360 0x82e2a258
SCRIPT_SEQUENCE_TICK(seq_Pipe_Omni_Stalk, char_script_Human) // FUNCTION: SHH 0x10b49ac0 // FUNCTION: SHH360 0x82e2a260

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Omni_Stalk) // FUNCTION: SHH360 0x82e31920




short sq_idx_Pipe_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_Pipe_TurnL_Stalk, char_script_Human, "Pipe_TurnL_Stalk", sq_idx_Pipe_TurnL_Stalk) // FUNCTION: SHH 0x10b49af0 // FUNCTION: SHH360 0x82e31970

SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnL_Stalk) // FUNCTION: SHH 0x10b49b40 // FUNCTION: SHH360 0x82e337e8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Stalk_TurnL";


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnL_Stalk) // FUNCTION: SHH 0x10b49c90 // FUNCTION: SHH360 0x82e2d7b8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b49d50 // FUNCTION: SHH360 0x82e2a268
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b49d70 // FUNCTION: SHH360 0x82e2a270


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b49da0 // FUNCTION: SHH360 0x82e2a288


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnL_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b49dd0 // FUNCTION: SHH360 0x82e2a2a0
SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnL_Stalk, char_script_Human) // FUNCTION: SHH 0x10b49df0 // FUNCTION: SHH360 0x82e2a2a8

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnL_Stalk) // FUNCTION: SHH360 0x82e319d8



short sq_idx_Pipe_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_Pipe_TurnR_Stalk, char_script_Human, "Pipe_TurnR_Stalk", sq_idx_Pipe_TurnR_Stalk) // FUNCTION: SHH 0x10b49e20 // FUNCTION: SHH360 0x82e31a28

SCRIPT_SEQUENCE_INIT(seq_Pipe_TurnR_Stalk) // FUNCTION: SHH 0x10b49e70 // FUNCTION: SHH360 0x82e338e0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Stalk_TurnR";


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_TurnR_Stalk) // FUNCTION: SHH 0x10b49fc0 // FUNCTION: SHH360 0x82e2d890
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4a080 // FUNCTION: SHH360 0x82e2a2b0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b4a0a0 // FUNCTION: SHH360 0x82e2a2b8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b4a0d0 // FUNCTION: SHH360 0x82e2a2d0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_TurnR_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b4a100 // FUNCTION: SHH360 0x82e2a2e8
SCRIPT_SEQUENCE_TICK(seq_Pipe_TurnR_Stalk, char_script_Human) // FUNCTION: SHH 0x10b4a120 // FUNCTION: SHH360 0x82e2a2f0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_TurnR_Stalk) // FUNCTION: SHH360 0x82e31a90









short sq_idx_Pipe_Equip;
SCRIPT_SEQUENCE(seq_Pipe_Equip, char_script_Human, "Pipe_Equip", sq_idx_Pipe_Equip) // FUNCTION: SHH 0x10b4a150 // FUNCTION: SHH360 0x82e31ae0

SCRIPT_SEQUENCE_INIT(seq_Pipe_Equip) // FUNCTION: SHH 0x10b4a1a0 // FUNCTION: SHH360 0x82e339d8
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Draw";
	m_speed = 0.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Equip) // FUNCTION: SHH 0x10b4a2e0 // FUNCTION: SHH360 0x82e2d968
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Equip, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Equip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Equip, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Equip, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Item_EquipSelected(false);) // FUNCTION: SHH 0x10b4a420 // FUNCTION: SHH 0x10b4a440 // FUNCTION: SHH 0x10b4a460 // FUNCTION: SHH 0x10b4a480 // FUNCTION: SHH360 0x82e2a2f8 // FUNCTION: SHH360 0x82e2a300 // FUNCTION: SHH360 0x82e2a310 // FUNCTION: SHH360 0x82e2a318
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Equip, char_script_Human, TFrameRangeCondition condition(2, 5, -1), ) // FUNCTION: SHH 0x10b4a4a0 // FUNCTION: SHH360 0x82e2a328
SCRIPT_SEQUENCE_TICK(seq_Pipe_Equip, char_script_Human) // FUNCTION: SHH 0x10b4a4c0 // FUNCTION: SHH360 0x82e2a330

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Equip) // FUNCTION: SHH360 0x82e31b48



short sq_idx_Pipe_Pack;
SCRIPT_SEQUENCE(seq_Pipe_Pack, char_script_Human, "Pipe_Pack", sq_idx_Pipe_Pack) // FUNCTION: SHH 0x10b4a4f0 // FUNCTION: SHH360 0x82e31b98

SCRIPT_SEQUENCE_INIT(seq_Pipe_Pack) // FUNCTION: SHH 0x10b4a540 // FUNCTION: SHH360 0x82e33ac0
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Stow";
	m_speed = 0.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Pack) // FUNCTION: SHH 0x10b4a680 // FUNCTION: SHH360 0x82e2daa0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Pack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Pack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IV.PackTweenOut = true; c.bSawMotorIsOn = false; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b4a720 // FUNCTION: SHH 0x10b4a740 // FUNCTION: SHH360 0x82e2a338 // FUNCTION: SHH360 0x82e2a340
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Pack, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b4a780 // FUNCTION: SHH360 0x82e2a360
SCRIPT_SEQUENCE_TICK(seq_Pipe_Pack, char_script_Human) // FUNCTION: SHH 0x10b4a7a0 // FUNCTION: SHH360 0x82e2a368

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Pack) // FUNCTION: SHH360 0x82e31c00









short sq_idx_Pipe_Ground_QuickSmash;
SCRIPT_SEQUENCE(seq_Pipe_Ground_QuickSmash, char_script_Human, "Pipe_Ground_QuickSmash", sq_idx_Pipe_Ground_QuickSmash) // FUNCTION: SHH 0x10b4a7d0 // FUNCTION: SHH360 0x82e31c50

SCRIPT_SEQUENCE_INIT(seq_Pipe_Ground_QuickSmash) // FUNCTION: SHH 0x10b4a820 // FUNCTION: SHH360 0x82e33ba8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Ground_QuickSmash) // FUNCTION: SHH 0x10b4a910 // FUNCTION: SHH360 0x82e2db68
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4abe0 // FUNCTION: SHH360 0x82e2a370
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4ac00 // FUNCTION: SHH360 0x82e2a378


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4ac70 // FUNCTION: SHH360 0x82e2a3c8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4aca0 // FUNCTION: SHH360 0x82e2a3d8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10b4acd0 // FUNCTION: SHH360 0x82e2a3e8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(13, 13, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b4acf0 // FUNCTION: SHH360 0x82e2a3f0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(14, 25, -1), ) // FUNCTION: SHH 0x10b4ad30 // FUNCTION: SHH360 0x82e2a450
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b4ad50 // FUNCTION: SHH360 0x82e2a458


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(27, 32, -1), ) // FUNCTION: SHH 0x10b4ad80 // FUNCTION: SHH360 0x82e2a468
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(33, 33, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4ada0 // FUNCTION: SHH360 0x82e2a470


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash, char_script_Human, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x10b4add0 // FUNCTION: SHH360 0x82e2a480
SCRIPT_SEQUENCE_TICK(seq_Pipe_Ground_QuickSmash, char_script_Human) // FUNCTION: SHH 0x10b4adf0 // FUNCTION: SHH360 0x82e2a488

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Ground_QuickSmash) // FUNCTION: SHH360 0x82e31cb8



short sq_idx_Pipe_Ground_QuickSmash_Heavy;
SCRIPT_SEQUENCE(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human, "Pipe_Ground_QuickSmash_Heavy", sq_idx_Pipe_Ground_QuickSmash_Heavy) // FUNCTION: SHH 0x10b4ae20 // FUNCTION: SHH360 0x82e31d08

SCRIPT_SEQUENCE_INIT(seq_Pipe_Ground_QuickSmash_Heavy) // FUNCTION: SHH 0x10b4ae70 // FUNCTION: SHH360 0x82e33c70
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Ground_QuickSmash_Heavy) // FUNCTION: SHH 0x10b4af60 // FUNCTION: SHH360 0x82e2de00
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4b040 // FUNCTION: SHH360 0x82e2a490
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4b060 // FUNCTION: SHH360 0x82e2a498


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearLabel();

		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4b0d0 // FUNCTION: SHH360 0x82e2a4e8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearLabel();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4b100 // FUNCTION: SHH360 0x82e2a528
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Pipe_Ground_Heavy", 3, 10, 35, 0.075f, 0.75f, 0.1f); const int iAnimTick = c.Anim_GetTick(0); switch (iAnimTick) { case 13: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 26: c.Inventory_EnableOffensive(true, false); break; case 33: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b4b130 // FUNCTION: SHH360 0x82e2a568









SCRIPT_SEQUENCE_TICK(seq_Pipe_Ground_QuickSmash_Heavy, char_script_Human) // FUNCTION: SHH 0x10b4b1e0 // FUNCTION: SHH360 0x82e2a668
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Ground_QuickSmash_Heavy) // FUNCTION: SHH360 0x82e31d70





short sq_idx_Pipe_Ground_HardSmash;
SCRIPT_SEQUENCE(seq_Pipe_Ground_HardSmash, char_script_Human, "Pipe_Ground_HardSmash", sq_idx_Pipe_Ground_HardSmash) // FUNCTION: SHH 0x10b4b270 // FUNCTION: SHH360 0x82e31dc0

SCRIPT_SEQUENCE_INIT(seq_Pipe_Ground_HardSmash) // FUNCTION: SHH 0x10b4b2c0 // FUNCTION: SHH360 0x82e33d38
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 0.75f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Ground_HardSmash) // FUNCTION: SHH 0x10b4b3b0 // FUNCTION: SHH360 0x82e2def0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4b680 // FUNCTION: SHH360 0x82e2a718
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4b6a0 // FUNCTION: SHH360 0x82e2a720


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4b710 // FUNCTION: SHH360 0x82e2a770


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4b740 // FUNCTION: SHH360 0x82e2a780


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10b4b770 // FUNCTION: SHH360 0x82e2a790
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(13, 13, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b4b790 // FUNCTION: SHH360 0x82e2a798


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(14, 34, -1), ) // FUNCTION: SHH 0x10b4b7d0 // FUNCTION: SHH360 0x82e2a7f8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b4b7f0 // FUNCTION: SHH360 0x82e2a800


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(36, 39, -1), ) // FUNCTION: SHH 0x10b4b820 // FUNCTION: SHH360 0x82e2a810
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(40, 40, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4b840 // FUNCTION: SHH360 0x82e2a818


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Ground_HardSmash, char_script_Human, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x10b4b870 // FUNCTION: SHH360 0x82e2a828
SCRIPT_SEQUENCE_TICK(seq_Pipe_Ground_HardSmash, char_script_Human) // FUNCTION: SHH 0x10b4b890 // FUNCTION: SHH360 0x82e2a830

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Ground_HardSmash) // FUNCTION: SHH360 0x82e31e28




short sq_idx_Pipe_GroundStomp;
SCRIPT_SEQUENCE(seq_Pipe_GroundStomp, char_script_Human, "Pipe_GroundStomp", sq_idx_Pipe_GroundStomp) // FUNCTION: SHH 0x10b4b8c0 // FUNCTION: SHH360 0x82e31e78

SCRIPT_SEQUENCE_INIT(seq_Pipe_GroundStomp) // FUNCTION: SHH 0x10b4b910 // FUNCTION: SHH360 0x82e33df8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "alx_pipe_groundstomp";



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_GroundStomp) // FUNCTION: SHH 0x10b4b9f0 // FUNCTION: SHH360 0x82e2e188
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4bca0 // FUNCTION: SHH360 0x82e2a838
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f);) // FUNCTION: SHH 0x10b4bcc0 // FUNCTION: SHH360 0x82e2a840


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4bd10 // FUNCTION: SHH360 0x82e2a890


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10b4bd40 // FUNCTION: SHH360 0x82e2a8a0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(11, 11, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b4bd60 // FUNCTION: SHH360 0x82e2a8a8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(12, 23, -1), ) // FUNCTION: SHH 0x10b4bda0 // FUNCTION: SHH360 0x82e2a908
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(24, 24, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.3f, 1.3f);) // FUNCTION: SHH 0x10b4bdc0 // FUNCTION: SHH360 0x82e2a910


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(25, 26, -1), ) // FUNCTION: SHH 0x10b4be10 // FUNCTION: SHH360 0x82e2a960
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(27, 27, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f);) // FUNCTION: SHH 0x10b4be30 // FUNCTION: SHH360 0x82e2a968


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_GroundStomp, char_script_Human, TFrameRangeCondition condition(28, -1, -1), ) // FUNCTION: SHH 0x10b4be80 // FUNCTION: SHH360 0x82e2a9b8
SCRIPT_SEQUENCE_TICK(seq_Pipe_GroundStomp, char_script_Human) // FUNCTION: SHH 0x10b4bea0 // FUNCTION: SHH360 0x82e2a9c0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_GroundStomp) // FUNCTION: SHH360 0x82e31ee0






short sq_idx_Pipe_Tail_QuickSmash;
SCRIPT_SEQUENCE(seq_Pipe_Tail_QuickSmash, char_script_Human, "Pipe_Tail_QuickSmash", sq_idx_Pipe_Tail_QuickSmash) // FUNCTION: SHH 0x10b4bed0 // FUNCTION: SHH360 0x82e31f30

SCRIPT_SEQUENCE_INIT(seq_Pipe_Tail_QuickSmash) // FUNCTION: SHH 0x10b4bf20 // FUNCTION: SHH360 0x82e33ea8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Tail_QuickSmash) // FUNCTION: SHH 0x10b4c010 // FUNCTION: SHH360 0x82e2e408
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4c2e0 // FUNCTION: SHH360 0x82e2a9c8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4c300 // FUNCTION: SHH360 0x82e2a9d0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4c370 // FUNCTION: SHH360 0x82e2aa20


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4c3a0 // FUNCTION: SHH360 0x82e2aa30


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10b4c3d0 // FUNCTION: SHH360 0x82e2aa40
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(13, 13, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b4c3f0 // FUNCTION: SHH360 0x82e2aa48


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(14, 25, -1), ) // FUNCTION: SHH 0x10b4c430 // FUNCTION: SHH360 0x82e2aaa8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b4c450 // FUNCTION: SHH360 0x82e2aab0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(27, 32, -1), ) // FUNCTION: SHH 0x10b4c480 // FUNCTION: SHH360 0x82e2aac0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(33, 33, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4c4a0 // FUNCTION: SHH360 0x82e2aac8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash, char_script_Human, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x10b4c4d0 // FUNCTION: SHH360 0x82e2aad8
SCRIPT_SEQUENCE_TICK(seq_Pipe_Tail_QuickSmash, char_script_Human) // FUNCTION: SHH 0x10b4c4f0 // FUNCTION: SHH360 0x82e2aae0

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Tail_QuickSmash) // FUNCTION: SHH360 0x82e31f98



short sq_idx_Pipe_Tail_QuickSmash_Heavy;
SCRIPT_SEQUENCE(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human, "Pipe_Tail_QuickSmash_Heavy", sq_idx_Pipe_Tail_QuickSmash_Heavy) // FUNCTION: SHH 0x10b4c520 // FUNCTION: SHH360 0x82e31fe8

SCRIPT_SEQUENCE_INIT(seq_Pipe_Tail_QuickSmash_Heavy) // FUNCTION: SHH 0x10b4c570 // FUNCTION: SHH360 0x82e33f70
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Tail_QuickSmash_Heavy) // FUNCTION: SHH 0x10b4c660 // FUNCTION: SHH360 0x82e2e6a0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4c740 // FUNCTION: SHH360 0x82e2aae8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4c760 // FUNCTION: SHH360 0x82e2aaf0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearLabel();

		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4c7d0 // FUNCTION: SHH360 0x82e2ab40
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearLabel();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4c800 // FUNCTION: SHH360 0x82e2ab80
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Pipe_Tail_Heavy", 3, 10, 35, 0.075f, 0.75f, 0.1f); const int iAnimTick = c.Anim_GetTick(0); switch (iAnimTick) { case 13: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 26: c.Inventory_EnableOffensive(true, false); break; case 33: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b4c830 // FUNCTION: SHH360 0x82e2abc0









SCRIPT_SEQUENCE_TICK(seq_Pipe_Tail_QuickSmash_Heavy, char_script_Human) // FUNCTION: SHH 0x10b4c8e0 // FUNCTION: SHH360 0x82e2acc0
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Tail_QuickSmash_Heavy) // FUNCTION: SHH360 0x82e32050




short sq_idx_Pipe_Opener;
SCRIPT_SEQUENCE(seq_Pipe_Opener, char_script_Human, "Pipe_Opener", sq_idx_Pipe_Opener) // FUNCTION: SHH 0x10b4c970 // FUNCTION: SHH360 0x82e320a0

SCRIPT_SEQUENCE_INIT(seq_Pipe_Opener) // FUNCTION: SHH 0x10b4c9c0 // FUNCTION: SHH360 0x82e34038
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Opener";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Opener) // FUNCTION: SHH 0x10b4cac0 // FUNCTION: SHH360 0x82e2e790
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4cf70 // FUNCTION: SHH360 0x82e2ad70
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4cf90 // FUNCTION: SHH360 0x82e2ad78


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4d000 // FUNCTION: SHH360 0x82e2adc8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4d030 // FUNCTION: SHH360 0x82e2add8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(0, 7, -1), ) // FUNCTION: SHH 0x10b4d060 // FUNCTION: SHH360 0x82e2ade8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(8, 8, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b4d080 // FUNCTION: SHH360 0x82e2adf0

	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(9, 21, -1), ) // FUNCTION: SHH 0x10b4d0c0 // FUNCTION: SHH360 0x82e2ae50
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(22, 22, 0), c.Anim_SetSpeed(1.2f, 0);) // FUNCTION: SHH 0x10b4d0e0 // FUNCTION: SHH360 0x82e2ae58


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(23, 26, -1), ) // FUNCTION: SHH 0x10b4d110 // FUNCTION: SHH360 0x82e2ae70
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(27, 27, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b4d130 // FUNCTION: SHH360 0x82e2ae78


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(28, 33, -1), ) // FUNCTION: SHH 0x10b4d160 // FUNCTION: SHH360 0x82e2ae88
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(34, 34, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4d180 // FUNCTION: SHH360 0x82e2ae90


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(35, 39, -1), ) // FUNCTION: SHH 0x10b4d1b0 // FUNCTION: SHH360 0x82e2aea0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(40, 40, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b4d1d0 // FUNCTION: SHH360 0x82e2aea8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(41, 44, -1), ) // FUNCTION: SHH 0x10b4d200 // FUNCTION: SHH360 0x82e2aec0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(45, 49, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); if (c.Melee_IsMoveUnlocked(4, 2)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Pipe_Combo2, 7, 10, false, 24); } if (c.Melee_IsMoveUnlocked(4, 1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Pipe_Heavy2, 7, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b4d220 // FUNCTION: SHH360 0x82e2aec8












	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Opener, char_script_Human, TFrameRangeCondition condition(50, -1, -1), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b4d2f0 // FUNCTION: SHH360 0x82e2aff0

SCRIPT_SEQUENCE_TICK(seq_Pipe_Opener, char_script_Human) // FUNCTION: SHH 0x10b4d320 // FUNCTION: SHH360 0x82e2b008
	c.Melee_OfferPerfectDefense("Dodge_L", 22, 25, 12);

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Opener) // FUNCTION: SHH360 0x82e32108



short sq_idx_Pipe_Combo2;
SCRIPT_SEQUENCE(seq_Pipe_Combo2, char_script_Human, "Pipe_Combo2", sq_idx_Pipe_Combo2) // FUNCTION: SHH 0x10b4d360 // FUNCTION: SHH360 0x82e32158

SCRIPT_SEQUENCE_INIT(seq_Pipe_Combo2) // FUNCTION: SHH 0x10b4d3b0 // FUNCTION: SHH360 0x82e34110
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_ComboL";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Combo2) // FUNCTION: SHH 0x10b4d4a0 // FUNCTION: SHH360 0x82e2ebe8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4d8b0 // FUNCTION: SHH360 0x82e2b050
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4d8d0 // FUNCTION: SHH360 0x82e2b058


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4d940 // FUNCTION: SHH360 0x82e2b0a8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4d970 // FUNCTION: SHH360 0x82e2b0b8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(0, 9, 20), ) // FUNCTION: SHH 0x10b4d9a0 // FUNCTION: SHH360 0x82e2b0c8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(10, 10, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b4d9c0 // FUNCTION: SHH360 0x82e2b0d0

	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(11, 11, 0), ) // FUNCTION: SHH 0x10b4da00 // FUNCTION: SHH360 0x82e2b130
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(12, 12, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b4da20 // FUNCTION: SHH360 0x82e2b138


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(13, 15, -1), ) // FUNCTION: SHH 0x10b4da50 // FUNCTION: SHH360 0x82e2b148
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b4da70 // FUNCTION: SHH360 0x82e2b150


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10b4daa0 // FUNCTION: SHH360 0x82e2b160
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b4dac0 // FUNCTION: SHH360 0x82e2b168


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(21, 30, -1), ) // FUNCTION: SHH 0x10b4daf0 // FUNCTION: SHH360 0x82e2b178
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(31, 35, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); if (c.Melee_IsMoveUnlocked(4, 1)) { c.AI_Blend((c.giCommand_On(4, 0) > 0), sq_idx_Pipe_Heavy3, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(4, 20, 0, 2), sq_idx_Pipe_Heavy3, 0, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b4db10 // FUNCTION: SHH360 0x82e2b180












	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Combo2, char_script_Human, TFrameRangeCondition condition(36, -1, -1), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b4dbc0 // FUNCTION: SHH360 0x82e2b288

SCRIPT_SEQUENCE_TICK(seq_Pipe_Combo2, char_script_Human) // FUNCTION: SHH 0x10b4dbf0 // FUNCTION: SHH360 0x82e2b2a0
	c.Melee_OfferPerfectDefense("Dodge_R", 14, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Combo2) // FUNCTION: SHH360 0x82e321c0




short sq_idx_Pipe_Heavy1;
SCRIPT_SEQUENCE(seq_Pipe_Heavy1, char_script_Human, "Pipe_Heavy1", sq_idx_Pipe_Heavy1) // FUNCTION: SHH 0x10b4dc30 // FUNCTION: SHH360 0x82e32210

SCRIPT_SEQUENCE_INIT(seq_Pipe_Heavy1) // FUNCTION: SHH 0x10b4dc80 // FUNCTION: SHH360 0x82e341d8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Heavy";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Heavy1) // FUNCTION: SHH 0x10b4dd80 // FUNCTION: SHH360 0x82e2efa8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4dfa0 // FUNCTION: SHH360 0x82e2b2e8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4dfc0 // FUNCTION: SHH360 0x82e2b2f0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10b4e030 // FUNCTION: SHH360 0x82e2b340
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4e060 // FUNCTION: SHH360 0x82e2b380


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TFrameRangeCondition condition(0, 51, -1), c.Melee_ChargeUpAttack("Charged_Pipe_Heavy1", 9, 19, 47, 0.075f, 1.0f, 0.1f); switch (c.Sequence_GetTick(0)) { case 21: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 35: c.Inventory_EnableOffensive(true, false); break; case 40: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b4e090 // FUNCTION: SHH360 0x82e2b390









	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TFrameRangeCondition condition(52, 52, 0), c.Anim_SetSpeed(0.2f, 0);) // FUNCTION: SHH 0x10b4e140 // FUNCTION: SHH360 0x82e2b490


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TFrameRangeCondition condition(53, 54, -1), ) // FUNCTION: SHH 0x10b4e170 // FUNCTION: SHH360 0x82e2b4a8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TFrameRangeCondition condition(55, 55, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b4e190 // FUNCTION: SHH360 0x82e2b4b0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy1, char_script_Human, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x10b4e1c0 // FUNCTION: SHH360 0x82e2b4c8
SCRIPT_SEQUENCE_TICK(seq_Pipe_Heavy1, char_script_Human) // FUNCTION: SHH 0x10b4e1e0 // FUNCTION: SHH360 0x82e2b4d0
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 9 && c.Sequence_GetTick(0) <= 19)
	{
		c.Anim_SetSpeed(1.0f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 31, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Heavy1) // FUNCTION: SHH360 0x82e32278



short sq_idx_Pipe_Heavy2;
SCRIPT_SEQUENCE(seq_Pipe_Heavy2, char_script_Human, "Pipe_Heavy2", sq_idx_Pipe_Heavy2) // FUNCTION: SHH 0x10b4e2c0 // FUNCTION: SHH360 0x82e322c8

SCRIPT_SEQUENCE_INIT(seq_Pipe_Heavy2) // FUNCTION: SHH 0x10b4e310 // FUNCTION: SHH360 0x82e342b0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_UppercutL";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Heavy2) // FUNCTION: SHH 0x10b4e400 // FUNCTION: SHH360 0x82e2f1a8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4e620 // FUNCTION: SHH360 0x82e2b5f0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4e640 // FUNCTION: SHH360 0x82e2b5f8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10b4e6b0 // FUNCTION: SHH360 0x82e2b648
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4e6e0 // FUNCTION: SHH360 0x82e2b688


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TFrameRangeCondition condition(0, 42, -1), c.Melee_ChargeUpAttack("Charged_Pipe_Heavy2", 7, 16, 47, 0.075f, 1.0f, 0.1f); switch (c.Sequence_GetTick(0)) { case 18: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 23: c.GroundEffect(TString("Attachment_R"), false, 5); break; case 25: c.Inventory_EnableOffensive(true, false); break; case 30: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b4e710 // FUNCTION: SHH360 0x82e2b698










	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TFrameRangeCondition condition(43, 43, 0), c.Anim_SetSpeed(0.2f, 0);) // FUNCTION: SHH 0x10b4e810 // FUNCTION: SHH360 0x82e2b7f8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TFrameRangeCondition condition(44, 45, -1), ) // FUNCTION: SHH 0x10b4e840 // FUNCTION: SHH360 0x82e2b810
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TFrameRangeCondition condition(46, 46, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b4e860 // FUNCTION: SHH360 0x82e2b818


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy2, char_script_Human, TFrameRangeCondition condition(47, -1, -1), ) // FUNCTION: SHH 0x10b4e890 // FUNCTION: SHH360 0x82e2b830
SCRIPT_SEQUENCE_TICK(seq_Pipe_Heavy2, char_script_Human) // FUNCTION: SHH 0x10b4e8b0 // FUNCTION: SHH360 0x82e2b838
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 7 && c.Sequence_GetTick(0) <= 16)
	{
		c.Anim_SetSpeed(1.0f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_R", 25, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Heavy2) // FUNCTION: SHH360 0x82e32330



short sq_idx_Pipe_Heavy3;
SCRIPT_SEQUENCE(seq_Pipe_Heavy3, char_script_Human, "Pipe_Heavy3", sq_idx_Pipe_Heavy3) // FUNCTION: SHH 0x10b4e990 // FUNCTION: SHH360 0x82e32380

SCRIPT_SEQUENCE_INIT(seq_Pipe_Heavy3) // FUNCTION: SHH 0x10b4e9e0 // FUNCTION: SHH360 0x82e34378
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_OverHeadSmash";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Heavy3) // FUNCTION: SHH 0x10b4ead0 // FUNCTION: SHH360 0x82e2f3a8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4ecf0 // FUNCTION: SHH360 0x82e2b958
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b4ed10 // FUNCTION: SHH360 0x82e2b960


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10b4ed80 // FUNCTION: SHH360 0x82e2b9b0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4edb0 // FUNCTION: SHH360 0x82e2b9f0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TFrameRangeCondition condition(0, 46, -1), c.Melee_ChargeUpAttack("Charged_Pipe_Heavy3", 7, 17, 47, 0.075f, 1.0f, 0.1f); switch (c.Sequence_GetTick(0)) { case 20: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 33: c.Inventory_EnableOffensive(true, false); break; case 36: c.GroundEffect(TString("Attachment_R"), false, 5); break; case 41: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b4ede0 // FUNCTION: SHH360 0x82e2ba00










	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TFrameRangeCondition condition(47, 47, 0), c.Anim_SetSpeed(0.2f, 0);) // FUNCTION: SHH 0x10b4eee0 // FUNCTION: SHH360 0x82e2bb80


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TFrameRangeCondition condition(48, 49, -1), ) // FUNCTION: SHH 0x10b4ef10 // FUNCTION: SHH360 0x82e2bb98
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b4ef30 // FUNCTION: SHH360 0x82e2bba0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Heavy3, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b4ef60 // FUNCTION: SHH360 0x82e2bbb8
SCRIPT_SEQUENCE_TICK(seq_Pipe_Heavy3, char_script_Human) // FUNCTION: SHH 0x10b4ef80 // FUNCTION: SHH360 0x82e2bbc0
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 7 && c.Sequence_GetTick(0) <= 17)
	{
		c.Anim_SetSpeed(1.0f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 33, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Heavy3) // FUNCTION: SHH360 0x82e323e8














short sq_idx_Pipe_Dodge_Duck;
SCRIPT_SEQUENCE(seq_Pipe_Dodge_Duck, char_script_Human, "Pipe_Dodge_Duck", sq_idx_Pipe_Dodge_Duck) // FUNCTION: SHH 0x10b4f060 // FUNCTION: SHH360 0x82e32438

SCRIPT_SEQUENCE_INIT(seq_Pipe_Dodge_Duck) // FUNCTION: SHH 0x10b4f0b0 // FUNCTION: SHH360 0x82e34440
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_Duck";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Dodge_Duck) // FUNCTION: SHH 0x10b4f1a0 // FUNCTION: SHH360 0x82e30398
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4f370 // FUNCTION: SHH360 0x82e2bce0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b4f390 // FUNCTION: SHH360 0x82e2bce8



	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b4f3d0 // FUNCTION: SHH360 0x82e2bd10


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4f3f0 // FUNCTION: SHH360 0x82e2bd18


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b4f420 // FUNCTION: SHH360 0x82e2bd28
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b4f440 // FUNCTION: SHH360 0x82e2bd30

	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(17, 39, -1), ) // FUNCTION: SHH 0x10b4f470 // FUNCTION: SHH360 0x82e2bd48
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(40, -1, -1), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.BlendFromCommittedState(-1, 20); }) // FUNCTION: SHH 0x10b4f490 // FUNCTION: SHH360 0x82e2fcd8


SCRIPT_SEQUENCE_TICK(seq_Pipe_Dodge_Duck, char_script_Human) // FUNCTION: SHH 0x10b4f530 // FUNCTION: SHH360 0x82e2fd68
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	if (c.stalkTarget != 0 && c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 8)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 1000.0f, 0, 0.0f);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Dodge_Duck) // FUNCTION: SHH360 0x82e324a0



short sq_idx_Pipe_Dodge_Omni;
SCRIPT_SEQUENCE(seq_Pipe_Dodge_Omni, char_script_Human, "Pipe_Dodge_Omni", sq_idx_Pipe_Dodge_Omni) // FUNCTION: SHH 0x10b4f620 // FUNCTION: SHH360 0x82e324f0

SCRIPT_SEQUENCE_INIT(seq_Pipe_Dodge_Omni) // FUNCTION: SHH 0x10b4f670 // FUNCTION: SHH360 0x82e34508
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_DodgeF";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Dodge_Omni) // FUNCTION: SHH 0x10b4f760 // FUNCTION: SHH360 0x82e2f5a8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b4f8e0 // FUNCTION: SHH360 0x82e2bd50
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.rDodgeNavAngle = 0.0f; const int iDodgeDir = c.Melee_SelectDodgeDirection(); c.bDirTransFromOmniDodge = (iDodgeDir != 1); if (c.bDirTransFromOmniDodge) { c.bUsingAutoDodge = true; if (iDodgeDir == 2) { c.Blend(sq_idx_Pipe_Dodge_Back, 0, 10, false); } else if (iDodgeDir == 3) { c.Blend(sq_idx_Pipe_Dodge_Left, 0, 10, false); } else { c.Blend(sq_idx_Pipe_Dodge_Right, 0, 10, false); } }) // FUNCTION: SHH 0x10b4f900 // FUNCTION: SHH360 0x82e2bd58


















	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b4f9b0 // FUNCTION: SHH360 0x82e2be00


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b4f9f0 // FUNCTION: SHH360 0x82e2be18


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f));) // FUNCTION: SHH360 0x82e2be28
#else
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) // FUNCTION: SHH 0x10b4fa20
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(10, 34, -1), ) // FUNCTION: SHH 0x10b4faa0 // FUNCTION: SHH360 0x82e2beb8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x10b4fac0 // FUNCTION: SHH360 0x82e2bec0
SCRIPT_SEQUENCE_TICK(seq_Pipe_Dodge_Omni, char_script_Human) // FUNCTION: SHH 0x10b4fae0 // FUNCTION: SHH360 0x82e2bec8
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);
SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Dodge_Omni) // FUNCTION: SHH360 0x82e32558



































short sq_idx_Pipe_Dodge_Left;
SCRIPT_SEQUENCE(seq_Pipe_Dodge_Left, char_script_Human, "Pipe_Dodge_Left", sq_idx_Pipe_Dodge_Left) SCRIPT_SEQUENCE_INIT(seq_Pipe_Dodge_Left) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_leftAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_animName = "ALX_Pipe_DodgeL"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Dodge_Left) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Left", 0); c.rDodgeNavAngle = -90.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);)
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(-((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f)), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 0.0f));)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(-((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Pipe_Dodge_Left, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Dodge_Left) // FUNCTION: SHH 0x10b4fb30 // FUNCTION: SHH 0x10b4fb80 // FUNCTION: SHH 0x10b4fc60 // FUNCTION: SHH 0x10b4fde0 // FUNCTION: SHH 0x10b4fe00 // FUNCTION: SHH 0x10b4fe70 // FUNCTION: SHH 0x10b4feb0 // FUNCTION: SHH 0x10b4fee0 // FUNCTION: SHH 0x10b4ffc0 // FUNCTION: SHH 0x10b4fff0 // FUNCTION: SHH 0x10b50010 // FUNCTION: SHH360 0x82e325a8 // FUNCTION: SHH360 0x82e345d0 // FUNCTION: SHH360 0x82e2f718 // FUNCTION: SHH360 0x82e2bf20 // FUNCTION: SHH360 0x82e2bf28 // FUNCTION: SHH360 0x82e2bfa0 // FUNCTION: SHH360 0x82e2bfc0 // FUNCTION: SHH360 0x82e2bfd0 // FUNCTION: SHH360 0x82e2c098 // FUNCTION: SHH360 0x82e2c0b0 // FUNCTION: SHH360 0x82e2c0b8 // FUNCTION: SHH360 0x82e32610
short sq_idx_Pipe_Dodge_Right;
SCRIPT_SEQUENCE(seq_Pipe_Dodge_Right, char_script_Human, "Pipe_Dodge_Right", sq_idx_Pipe_Dodge_Right) SCRIPT_SEQUENCE_INIT(seq_Pipe_Dodge_Right) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_rightAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_animName = "ALX_Pipe_DodgeR"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Dodge_Right) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Right", 0); c.rDodgeNavAngle = 90.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);)
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 0.0f));)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Pipe_Dodge_Right, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Dodge_Right) // FUNCTION: SHH 0x10b50060 // FUNCTION: SHH 0x10b500b0 // FUNCTION: SHH 0x10b50190 // FUNCTION: SHH 0x10b50310 // FUNCTION: SHH 0x10b50330 // FUNCTION: SHH 0x10b503a0 // FUNCTION: SHH 0x10b503e0 // FUNCTION: SHH 0x10b50410 // FUNCTION: SHH 0x10b504e0 // FUNCTION: SHH 0x10b50510 // FUNCTION: SHH 0x10b50530 // FUNCTION: SHH360 0x82e32660 // FUNCTION: SHH360 0x82e34690 // FUNCTION: SHH360 0x82e2f888 // FUNCTION: SHH360 0x82e2c110 // FUNCTION: SHH360 0x82e2c118 // FUNCTION: SHH360 0x82e2c190 // FUNCTION: SHH360 0x82e2c1b0 // FUNCTION: SHH360 0x82e2c1c0 // FUNCTION: SHH360 0x82e2c288 // FUNCTION: SHH360 0x82e2c2a0 // FUNCTION: SHH360 0x82e2c2a8 // FUNCTION: SHH360 0x82e326c8
short sq_idx_Pipe_Dodge_Forward;
SCRIPT_SEQUENCE(seq_Pipe_Dodge_Forward, char_script_Human, "Pipe_Dodge_Forward", sq_idx_Pipe_Dodge_Forward) SCRIPT_SEQUENCE_INIT(seq_Pipe_Dodge_Forward) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_upAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_animName = "ALX_Pipe_DodgeF"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Dodge_Forward) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Forward", 0); c.rDodgeNavAngle = 0.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);)
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f));)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Pipe_Dodge_Forward, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Dodge_Forward) // FUNCTION: SHH 0x10b50580 // FUNCTION: SHH 0x10b505d0 // FUNCTION: SHH 0x10b506b0 // FUNCTION: SHH 0x10b50830 // FUNCTION: SHH 0x10b50850 // FUNCTION: SHH 0x10b508c0 // FUNCTION: SHH 0x10b50900 // FUNCTION: SHH 0x10b50930 // FUNCTION: SHH 0x10b509b0 // FUNCTION: SHH 0x10b509e0 // FUNCTION: SHH 0x10b50a00 // FUNCTION: SHH360 0x82e32718 // FUNCTION: SHH360 0x82e34750 // FUNCTION: SHH360 0x82e2f9f8 // FUNCTION: SHH360 0x82e2c300 // FUNCTION: SHH360 0x82e2c308 // FUNCTION: SHH360 0x82e2c380 // FUNCTION: SHH360 0x82e2c3a0 // FUNCTION: SHH360 0x82e2c3b0 // FUNCTION: SHH360 0x82e2c440 // FUNCTION: SHH360 0x82e2c458 // FUNCTION: SHH360 0x82e2c460 // FUNCTION: SHH360 0x82e32780
short sq_idx_Pipe_Dodge_Back;
SCRIPT_SEQUENCE(seq_Pipe_Dodge_Back, char_script_Human, "Pipe_Dodge_Back", sq_idx_Pipe_Dodge_Back) SCRIPT_SEQUENCE_INIT(seq_Pipe_Dodge_Back) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_downAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); m_animName = "ALX_Pipe_DodgeB"; SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Dodge_Back) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Back", 0); c.rDodgeNavAngle = 180.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);)
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, -((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f)));)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, -((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)));)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Pipe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Pipe_Dodge_Back, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Dodge_Back) // FUNCTION: SHH 0x10b50a50 // FUNCTION: SHH 0x10b50aa0 // FUNCTION: SHH 0x10b50b80 // FUNCTION: SHH 0x10b50d00 // FUNCTION: SHH 0x10b50d20 // FUNCTION: SHH 0x10b50d90 // FUNCTION: SHH 0x10b50dd0 // FUNCTION: SHH 0x10b50e00 // FUNCTION: SHH 0x10b50e90 // FUNCTION: SHH 0x10b50ec0 // FUNCTION: SHH 0x10b50ee0 // FUNCTION: SHH360 0x82e327d0 // FUNCTION: SHH360 0x82e34810 // FUNCTION: SHH360 0x82e2fb68 // FUNCTION: SHH360 0x82e2c4b8 // FUNCTION: SHH360 0x82e2c4c0 // FUNCTION: SHH360 0x82e2c538 // FUNCTION: SHH360 0x82e2c558 // FUNCTION: SHH360 0x82e2c568 // FUNCTION: SHH360 0x82e2c5f8 // FUNCTION: SHH360 0x82e2c610 // FUNCTION: SHH360 0x82e2c618 // FUNCTION: SHH360 0x82e32838








short sq_idx_Pipe_Counter_Up;
SCRIPT_SEQUENCE(seq_Pipe_Counter_Up, char_script_Human, "Pipe_Counter_Up", sq_idx_Pipe_Counter_Up) // FUNCTION: SHH 0x10b50f30 // FUNCTION: SHH360 0x82e32888

SCRIPT_SEQUENCE_INIT(seq_Pipe_Counter_Up) // FUNCTION: SHH 0x10b50f80 // FUNCTION: SHH360 0x82e348d0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_CounterU";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Counter_Up) // FUNCTION: SHH 0x10b51070 // FUNCTION: SHH360 0x82e30550
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b51390 // FUNCTION: SHH360 0x82e2c670
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		if (c.IsCharacterPipeOrder() && c.Target_IsSqCat(57, -1))
			c.Immunity(4, 0.0f, 0.0f, 0, false, 536870912);
		c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);
		if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); }
		if (c.Item_IsWeaponInHand(5, -1)) { c.CharEventManager_OverrideSequence("Axe_Counter_Up", 0); }) // FUNCTION: SHH360 0x82e2fe38
#else
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0); if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); } if (c.Item_IsWeaponInHand(5, -1)) { c.CharEventManager_OverrideSequence("Axe_Counter_Up", 0); }) // FUNCTION: SHH 0x10b513b0
#endif


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH360 0x82e2c678
#else
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b514e0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b51510 // FUNCTION: SHH360 0x82e2c6c0

	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(0, 7, -1), ) // FUNCTION: SHH 0x10b51540 // FUNCTION: SHH360 0x82e2c6d0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(8, 8, 0), c.GroundEffect(TString("Attachment_R"), false, 5);) // FUNCTION: SHH 0x10b51560 // FUNCTION: SHH360 0x82e2c6d8

	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(9, 9, 0), ) // FUNCTION: SHH 0x10b515a0 // FUNCTION: SHH360 0x82e2c728
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(10, 10, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b515c0 // FUNCTION: SHH360 0x82e2c730


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(11, 11, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b51600 // FUNCTION: SHH360 0x82e2c790


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(12, 17, -1), ) // FUNCTION: SHH 0x10b51630 // FUNCTION: SHH360 0x82e2c7a0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(18, 18, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b51650 // FUNCTION: SHH360 0x82e2c7a8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Up, char_script_Human, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x10b51680 // FUNCTION: SHH360 0x82e2c7b8
SCRIPT_SEQUENCE_TICK(seq_Pipe_Counter_Up, char_script_Human) // FUNCTION: SHH 0x10b516a0 // FUNCTION: SHH360 0x82e2c7c0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Counter_Up) // FUNCTION: SHH360 0x82e328f0



short sq_idx_Pipe_Counter_Down;
SCRIPT_SEQUENCE(seq_Pipe_Counter_Down, char_script_Human, "Pipe_Counter_Down", sq_idx_Pipe_Counter_Down) // FUNCTION: SHH 0x10b51710 // FUNCTION: SHH360 0x82e32940

SCRIPT_SEQUENCE_INIT(seq_Pipe_Counter_Down) // FUNCTION: SHH 0x10b51760 // FUNCTION: SHH360 0x82e34998
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_CounterD";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Counter_Down) // FUNCTION: SHH 0x10b51850 // FUNCTION: SHH360 0x82e30828
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b51bc0 // FUNCTION: SHH360 0x82e2c830
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		if (c.IsCharacterPipeOrder() && c.Target_IsSqCat(57, -1))
			c.Immunity(4, 0.0f, 0.0f, 0, false, 536870912);
		c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);
		if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); }
		if (c.Item_IsWeaponInHand(5, -1)) { c.CharEventManager_OverrideSequence("Axe_Counter_Down", 0); }) // FUNCTION: SHH360 0x82e2ff90
#else
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0); if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); } if (c.Item_IsWeaponInHand(5, -1)) { c.CharEventManager_OverrideSequence("Axe_Counter_Down", 0); }) // FUNCTION: SHH 0x10b51be0
#endif



#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH360 0x82e2c838
#else
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b51d10
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b51d40 // FUNCTION: SHH360 0x82e2c880


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x10b51d70 // FUNCTION: SHH360 0x82e2c890
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(18, 18, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b51d90 // FUNCTION: SHH360 0x82e2c898


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(19, 20, -1), ) // FUNCTION: SHH 0x10b51dd0 // FUNCTION: SHH360 0x82e2c8f8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(21, 21, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b51df0 // FUNCTION: SHH360 0x82e2c900


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(22, 24, -1), ) // FUNCTION: SHH 0x10b51e20 // FUNCTION: SHH360 0x82e2c910
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(25, 25, 0), c.GroundEffect(TString("Attachment_R"), false, 5);) // FUNCTION: SHH 0x10b51e40 // FUNCTION: SHH360 0x82e2c918

	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(26, 26, 0), ) // FUNCTION: SHH 0x10b51e80 // FUNCTION: SHH360 0x82e2c968
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(27, 27, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b51ea0 // FUNCTION: SHH360 0x82e2c970


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Down, char_script_Human, TFrameRangeCondition condition(28, -1, -1), ) // FUNCTION: SHH 0x10b51ed0 // FUNCTION: SHH360 0x82e2c980
SCRIPT_SEQUENCE_TICK(seq_Pipe_Counter_Down, char_script_Human) // FUNCTION: SHH 0x10b51ef0 // FUNCTION: SHH360 0x82e2c988
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Counter_Down) // FUNCTION: SHH360 0x82e329a8



short sq_idx_Pipe_Counter_Left;
SCRIPT_SEQUENCE(seq_Pipe_Counter_Left, char_script_Human, "Pipe_Counter_Left", sq_idx_Pipe_Counter_Left) // FUNCTION: SHH 0x10b51f60 // FUNCTION: SHH360 0x82e329f8

SCRIPT_SEQUENCE_INIT(seq_Pipe_Counter_Left) // FUNCTION: SHH 0x10b51fb0 // FUNCTION: SHH360 0x82e34a60
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_CounterL";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Counter_Left) // FUNCTION: SHH 0x10b520a0 // FUNCTION: SHH360 0x82e30b50
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b52370 // FUNCTION: SHH360 0x82e2c9f8
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		if (c.IsCharacterPipeOrder() && c.Target_IsSqCat(57, -1))
			c.Immunity(4, 0.0f, 0.0f, 0, false, 536870912);
		c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);
		if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); }
		if (c.Item_IsWeaponInHand(5, -1)) { c.CharEventManager_OverrideSequence("Axe_Counter_Left", 0); }) // FUNCTION: SHH360 0x82e300e8
#else
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0); if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); } if (c.Item_IsWeaponInHand(5, -1)) { c.CharEventManager_OverrideSequence("Axe_Counter_Left", 0); }) // FUNCTION: SHH 0x10b52390
#endif




#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH360 0x82e2ca00
#else
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b524c0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b524f0 // FUNCTION: SHH360 0x82e2ca48

	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b52520 // FUNCTION: SHH360 0x82e2ca58
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(20, 20, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b52540 // FUNCTION: SHH360 0x82e2ca60


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(21, 22, -1), ) // FUNCTION: SHH 0x10b52580 // FUNCTION: SHH360 0x82e2cac0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(23, 23, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b525a0 // FUNCTION: SHH360 0x82e2cac8


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(24, 29, -1), ) // FUNCTION: SHH 0x10b525d0 // FUNCTION: SHH360 0x82e2cad8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b525f0 // FUNCTION: SHH360 0x82e2cae0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Left, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b52620 // FUNCTION: SHH360 0x82e2caf0
SCRIPT_SEQUENCE_TICK(seq_Pipe_Counter_Left, char_script_Human) // FUNCTION: SHH 0x10b52640 // FUNCTION: SHH360 0x82e2caf8
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Counter_Left) // FUNCTION: SHH360 0x82e32a60



short sq_idx_Pipe_Counter_Right;
SCRIPT_SEQUENCE(seq_Pipe_Counter_Right, char_script_Human, "Pipe_Counter_Right", sq_idx_Pipe_Counter_Right) // FUNCTION: SHH 0x10b526b0 // FUNCTION: SHH360 0x82e32ab0

SCRIPT_SEQUENCE_INIT(seq_Pipe_Counter_Right) // FUNCTION: SHH 0x10b52700 // FUNCTION: SHH360 0x82e34b28
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_CounterR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_Counter_Right) // FUNCTION: SHH 0x10b527f0 // FUNCTION: SHH360 0x82e30de8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b52ac0 // FUNCTION: SHH360 0x82e2cb68
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		if (c.IsCharacterPipeOrder() && c.Target_IsSqCat(57, -1))
			c.Immunity(4, 0.0f, 0.0f, 0, false, 536870912);
		c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0);
		if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); }
		if (c.Item_IsWeaponInHand(5, -1)) { c.CharEventManager_OverrideSequence("Axe_Counter_Right", 0); }) // FUNCTION: SHH360 0x82e30240
#else
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_ScreenShake"), 0); if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); } if (c.Item_IsWeaponInHand(5, -1)) { c.CharEventManager_OverrideSequence("Axe_Counter_Right", 0); }) // FUNCTION: SHH 0x10b52ae0
#endif




#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH360 0x82e2cb70
#else
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b52c10
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b52c40 // FUNCTION: SHH360 0x82e2cbb8

	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b52c70 // FUNCTION: SHH360 0x82e2cbc8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(20, 20, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b52c90 // FUNCTION: SHH360 0x82e2cbd0


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(21, 22, -1), ) // FUNCTION: SHH 0x10b52cd0 // FUNCTION: SHH360 0x82e2cc30
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(23, 23, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b52cf0 // FUNCTION: SHH360 0x82e2cc38


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(24, 29, -1), ) // FUNCTION: SHH 0x10b52d20 // FUNCTION: SHH360 0x82e2cc48
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b52d40 // FUNCTION: SHH360 0x82e2cc50


	SCRIPT_SEQUENCE_EVENT(seq_Pipe_Counter_Right, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b52d70 // FUNCTION: SHH360 0x82e2cc60
SCRIPT_SEQUENCE_TICK(seq_Pipe_Counter_Right, char_script_Human) // FUNCTION: SHH 0x10b52d90 // FUNCTION: SHH360 0x82e2cc68
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_Counter_Right) // FUNCTION: SHH360 0x82e32b18

// FUNCTION: SHH360 0x831d6c50 static ??__Eseq_Pipe_Idle_inst@seq_Pipe_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6cc8 static ??__Eseq_Pipe_Idle_Look_inst@seq_Pipe_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6d40 static ??__Eseq_Pipe_Idle_ToStalk_inst@seq_Pipe_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6db8 static ??__Eseq_Pipe_Idle_FromStalk_inst@seq_Pipe_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6e30 static ??__Eseq_Pipe_OmniNavF_inst@seq_Pipe_OmniNavF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6ea8 static ??__Eseq_Pipe_OmniNavB_inst@seq_Pipe_OmniNavB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6f20 static ??__Eseq_Pipe_TurnL_inst@seq_Pipe_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6f98 static ??__Eseq_Pipe_TurnR_inst@seq_Pipe_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7010 static ??__Eseq_Pipe_TurnL90_inst@seq_Pipe_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7088 static ??__Eseq_Pipe_TurnL180_inst@seq_Pipe_TurnL180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7100 static ??__Eseq_Pipe_TurnR90_inst@seq_Pipe_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7178 static ??__Eseq_Pipe_TurnR180_inst@seq_Pipe_TurnR180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d71f0 static ??__Eseq_Pipe_Omni_Stalk_inst@seq_Pipe_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7268 static ??__Eseq_Pipe_TurnL_Stalk_inst@seq_Pipe_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d72e0 static ??__Eseq_Pipe_TurnR_Stalk_inst@seq_Pipe_TurnR_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7358 static ??__Eseq_Pipe_Equip_inst@seq_Pipe_Equip_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d73d0 static ??__Eseq_Pipe_Pack_inst@seq_Pipe_Pack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7448 static ??__Eseq_Pipe_Ground_QuickSmash_inst@seq_Pipe_Ground_QuickSmash_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d74c0 static ??__Eseq_Pipe_Ground_QuickSmash_Heavy_inst@seq_Pipe_Ground_QuickSmash_Heavy_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7538 static ??__Eseq_Pipe_Ground_HardSmash_inst@seq_Pipe_Ground_HardSmash_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d75b0 static ??__Eseq_Pipe_GroundStomp_inst@seq_Pipe_GroundStomp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7628 static ??__Eseq_Pipe_Tail_QuickSmash_inst@seq_Pipe_Tail_QuickSmash_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d76a0 static ??__Eseq_Pipe_Tail_QuickSmash_Heavy_inst@seq_Pipe_Tail_QuickSmash_Heavy_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7718 static ??__Eseq_Pipe_Opener_inst@seq_Pipe_Opener_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7790 static ??__Eseq_Pipe_Combo2_inst@seq_Pipe_Combo2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7808 static ??__Eseq_Pipe_Heavy1_inst@seq_Pipe_Heavy1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7880 static ??__Eseq_Pipe_Heavy2_inst@seq_Pipe_Heavy2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d78f8 static ??__Eseq_Pipe_Heavy3_inst@seq_Pipe_Heavy3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7970 static ??__Eseq_Pipe_Dodge_Duck_inst@seq_Pipe_Dodge_Duck_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d79e8 static ??__Eseq_Pipe_Dodge_Omni_inst@seq_Pipe_Dodge_Omni_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7a60 static ??__Eseq_Pipe_Dodge_Left_inst@seq_Pipe_Dodge_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7ad8 static ??__Eseq_Pipe_Dodge_Right_inst@seq_Pipe_Dodge_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7b50 static ??__Eseq_Pipe_Dodge_Forward_inst@seq_Pipe_Dodge_Forward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7bc8 static ??__Eseq_Pipe_Dodge_Back_inst@seq_Pipe_Dodge_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7c40 static ??__Eseq_Pipe_Counter_Up_inst@seq_Pipe_Counter_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7cb8 static ??__Eseq_Pipe_Counter_Down_inst@seq_Pipe_Counter_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7d30 static ??__Eseq_Pipe_Counter_Left_inst@seq_Pipe_Counter_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7da8 static ??__Eseq_Pipe_Counter_Right_inst@seq_Pipe_Counter_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309ed0 static ??__Fseq_Pipe_Idle_inst@seq_Pipe_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309f28 static ??__Fseq_Pipe_Idle_Look_inst@seq_Pipe_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309f80 static ??__Fseq_Pipe_Idle_ToStalk_inst@seq_Pipe_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309fd8 static ??__Fseq_Pipe_Idle_FromStalk_inst@seq_Pipe_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a030 static ??__Fseq_Pipe_OmniNavF_inst@seq_Pipe_OmniNavF_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a088 static ??__Fseq_Pipe_OmniNavB_inst@seq_Pipe_OmniNavB_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a0e0 static ??__Fseq_Pipe_TurnL_inst@seq_Pipe_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a138 static ??__Fseq_Pipe_TurnR_inst@seq_Pipe_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a190 static ??__Fseq_Pipe_TurnL90_inst@seq_Pipe_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a1e8 static ??__Fseq_Pipe_TurnL180_inst@seq_Pipe_TurnL180_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a240 static ??__Fseq_Pipe_TurnR90_inst@seq_Pipe_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a298 static ??__Fseq_Pipe_TurnR180_inst@seq_Pipe_TurnR180_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a2f0 static ??__Fseq_Pipe_Omni_Stalk_inst@seq_Pipe_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a348 static ??__Fseq_Pipe_TurnL_Stalk_inst@seq_Pipe_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a3a0 static ??__Fseq_Pipe_TurnR_Stalk_inst@seq_Pipe_TurnR_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a3f8 static ??__Fseq_Pipe_Equip_inst@seq_Pipe_Equip_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a450 static ??__Fseq_Pipe_Pack_inst@seq_Pipe_Pack_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a4a8 static ??__Fseq_Pipe_Ground_QuickSmash_inst@seq_Pipe_Ground_QuickSmash_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a500 static ??__Fseq_Pipe_Ground_QuickSmash_Heavy_inst@seq_Pipe_Ground_QuickSmash_Heavy_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a558 static ??__Fseq_Pipe_Ground_HardSmash_inst@seq_Pipe_Ground_HardSmash_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a5b0 static ??__Fseq_Pipe_GroundStomp_inst@seq_Pipe_GroundStomp_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a608 static ??__Fseq_Pipe_Tail_QuickSmash_inst@seq_Pipe_Tail_QuickSmash_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a660 static ??__Fseq_Pipe_Tail_QuickSmash_Heavy_inst@seq_Pipe_Tail_QuickSmash_Heavy_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a6b8 static ??__Fseq_Pipe_Opener_inst@seq_Pipe_Opener_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a710 static ??__Fseq_Pipe_Combo2_inst@seq_Pipe_Combo2_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a768 static ??__Fseq_Pipe_Heavy1_inst@seq_Pipe_Heavy1_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a7c0 static ??__Fseq_Pipe_Heavy2_inst@seq_Pipe_Heavy2_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a818 static ??__Fseq_Pipe_Heavy3_inst@seq_Pipe_Heavy3_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a870 static ??__Fseq_Pipe_Dodge_Duck_inst@seq_Pipe_Dodge_Duck_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a8c8 static ??__Fseq_Pipe_Dodge_Omni_inst@seq_Pipe_Dodge_Omni_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a920 static ??__Fseq_Pipe_Dodge_Left_inst@seq_Pipe_Dodge_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a978 static ??__Fseq_Pipe_Dodge_Right_inst@seq_Pipe_Dodge_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330a9d0 static ??__Fseq_Pipe_Dodge_Forward_inst@seq_Pipe_Dodge_Forward_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330aa28 static ??__Fseq_Pipe_Dodge_Back_inst@seq_Pipe_Dodge_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330aa80 static ??__Fseq_Pipe_Counter_Up_inst@seq_Pipe_Counter_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330aad8 static ??__Fseq_Pipe_Counter_Down_inst@seq_Pipe_Counter_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ab30 static ??__Fseq_Pipe_Counter_Left_inst@seq_Pipe_Counter_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ab88 static ??__Fseq_Pipe_Counter_Right_inst@seq_Pipe_Counter_Right_namespace@@YAXXZ
