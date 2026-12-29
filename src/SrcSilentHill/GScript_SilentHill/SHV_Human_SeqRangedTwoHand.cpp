// SHV_Human_SeqRangedTwoHand.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "StdDynArray.hpp"








short sq_idx_Shotgun_Idle;
SCRIPT_SEQUENCE(seq_Shotgun_Idle, char_script_Human, "Shotgun_Idle", sq_idx_Shotgun_Idle) // FUNCTION: SHH 0x10b59220 // FUNCTION: SHH360 0x82e3b3f8

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Idle) // FUNCTION: SHH 0x10b59270 // FUNCTION: SHH360 0x82e3b460
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Idle";





SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Idle) // FUNCTION: SHH 0x10b593b0 // FUNCTION: SHH360 0x82e38418
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b59430 // FUNCTION: SHH360 0x82e37660
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b59450 // FUNCTION: SHH360 0x82e37668
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Idle, char_script_Human) // FUNCTION: SHH 0x10b59470 // FUNCTION: SHH360 0x82e37670

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Idle) // FUNCTION: SHH360 0x82e3a1b0



short sq_idx_Shotgun_Idle_Look;
SCRIPT_SEQUENCE(seq_Shotgun_Idle_Look, char_script_Human, "Shotgun_Idle_Look", sq_idx_Shotgun_Idle_Look) // FUNCTION: SHH 0x10b594a0 // FUNCTION: SHH360 0x82e3a200

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Idle_Look) // FUNCTION: SHH 0x10b594f0 // FUNCTION: SHH360 0x82e3b548
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Look";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Idle_Look) // FUNCTION: SHH 0x10b59620 // FUNCTION: SHH360 0x82e384c0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b59700 // FUNCTION: SHH 0x10b59720 // FUNCTION: SHH 0x10b59780 // FUNCTION: SHH 0x10b597a0 // FUNCTION: SHH360 0x82e37678 // FUNCTION: SHH360 0x82e37680 // FUNCTION: SHH360 0x82e376f8 // FUNCTION: SHH360 0x82e37708
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b597d0 // FUNCTION: SHH360 0x82e37720
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b597f0 // FUNCTION: SHH360 0x82e37728

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Idle_Look) // FUNCTION: SHH360 0x82e3a268




short sq_idx_Shotgun_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Shotgun_Idle_ToStalk, char_script_Human, "Shotgun_Idle_ToStalk", sq_idx_Shotgun_Idle_ToStalk) // FUNCTION: SHH 0x10b59820 // FUNCTION: SHH360 0x82e3a2b8

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Idle_ToStalk) // FUNCTION: SHH 0x10b59870 // FUNCTION: SHH360 0x82e3b628
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_IdleToStalk";
	m_speed = 1.25f;




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Idle_ToStalk) // FUNCTION: SHH 0x10b599c0 // FUNCTION: SHH360 0x82e385b0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b59aa0 // FUNCTION: SHH 0x10b59ac0 // FUNCTION: SHH 0x10b59ae0 // FUNCTION: SHH 0x10b59b00 // FUNCTION: SHH360 0x82e37730 // FUNCTION: SHH360 0x82e37738 // FUNCTION: SHH360 0x82e37748 // FUNCTION: SHH360 0x82e37758
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b59b40 // FUNCTION: SHH360 0x82e377a0
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b59ba0 // FUNCTION: SHH360 0x82e37810

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Idle_ToStalk) // FUNCTION: SHH360 0x82e3a320



short sq_idx_Shotgun_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Shotgun_Idle_FromStalk, char_script_Human, "Shotgun_Idle_FromStalk", sq_idx_Shotgun_Idle_FromStalk) // FUNCTION: SHH 0x10b59bd0 // FUNCTION: SHH360 0x82e3a370

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Idle_FromStalk) // FUNCTION: SHH 0x10b59c20 // FUNCTION: SHH360 0x82e3b720
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_StalkToIdle";
	m_speed = 1.25f;




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Idle_FromStalk) // FUNCTION: SHH 0x10b59d70 // FUNCTION: SHH360 0x82e386a0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b59e50 // FUNCTION: SHH360 0x82e37818
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bIdleStalkTransition = true; c.TwoHandWeaponIK_Enable(true);) // FUNCTION: SHH 0x10b59e70 // FUNCTION: SHH360 0x82e37820


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bIdleStalkTransition = false; c.TwoHandWeaponIK_Enable(false);) // FUNCTION: SHH 0x10b59ea0 // FUNCTION: SHH360 0x82e37838


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b59ed0 // FUNCTION: SHH360 0x82e37850


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b59f00 // FUNCTION: SHH360 0x82e37868
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b59f20 // FUNCTION: SHH360 0x82e37870

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Idle_FromStalk) // FUNCTION: SHH360 0x82e3a3d8




short sq_idx_Shotgun_OmniNavF;
SCRIPT_SEQUENCE(seq_Shotgun_OmniNavF, char_script_Human, "Shotgun_OmniNavF", sq_idx_Shotgun_OmniNavF) // FUNCTION: SHH 0x10b59f50 // FUNCTION: SHH360 0x82e3a428

SCRIPT_SEQUENCE_INIT(seq_Shotgun_OmniNavF) // FUNCTION: SHH 0x10b59fa0 // FUNCTION: SHH360 0x82e3b818
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_WalkF, ALX_Shotgun_WalkFR, ALX_Shotgun_WalkB, ALX_Shotgun_WalkFL, ALX_Shotgun_Idle, \t\t\t\t\t\t\t\t\tALX_Shotgun_RunF_v2, ALX_Shotgun_RunFR_v2, ALX_Shotgun_RunB, ALX_Shotgun_RunFL_v2, ALX_Shotgun_Idle";
	m_style = 12;





SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_OmniNavF) // FUNCTION: SHH 0x10b5a100 // FUNCTION: SHH360 0x82e38790
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_OmniNavF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5a180 // FUNCTION: SHH360 0x82e37878
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_OmniNavF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5a1a0 // FUNCTION: SHH360 0x82e37880
SCRIPT_SEQUENCE_TICK(seq_Shotgun_OmniNavF, char_script_Human) // FUNCTION: SHH 0x10b5a1c0 // FUNCTION: SHH360 0x82e37888
	c.PlayBreathingSounds();
SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_OmniNavF) // FUNCTION: SHH360 0x82e3a490



short sq_idx_Shotgun_OmniNavB;
SCRIPT_SEQUENCE(seq_Shotgun_OmniNavB, char_script_Human, "Shotgun_OmniNavB", sq_idx_Shotgun_OmniNavB) // FUNCTION: SHH 0x10b5a1f0 // FUNCTION: SHH360 0x82e3a4e0

SCRIPT_SEQUENCE_INIT(seq_Shotgun_OmniNavB) // FUNCTION: SHH 0x10b5a240 // FUNCTION: SHH360 0x82e3b918
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_WalkF, ALX_Shotgun_WalkBR, ALX_Shotgun_WalkB, ALX_Shotgun_WalkBL, ALX_Shotgun_Idle, \t\t\t\t\t\t\t\t\tALX_Shotgun_RunF_v2, ALX_Shotgun_RunBR, ALX_Shotgun_RunB, ALX_Shotgun_RunBL, ALX_Shotgun_Idle";
	m_style = 12;





SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_OmniNavB) // FUNCTION: SHH 0x10b5a3a0 // FUNCTION: SHH360 0x82e38838
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_OmniNavB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5a420 // FUNCTION: SHH360 0x82e378c0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_OmniNavB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5a440 // FUNCTION: SHH360 0x82e378c8
SCRIPT_SEQUENCE_TICK(seq_Shotgun_OmniNavB, char_script_Human) // FUNCTION: SHH 0x10b5a460 // FUNCTION: SHH360 0x82e378d0

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_OmniNavB) // FUNCTION: SHH360 0x82e3a548




short sq_idx_Shotgun_TurnL;
SCRIPT_SEQUENCE(seq_Shotgun_TurnL, char_script_Human, "Shotgun_TurnL", sq_idx_Shotgun_TurnL) // FUNCTION: SHH 0x10b5a490 // FUNCTION: SHH360 0x82e3a598

SCRIPT_SEQUENCE_INIT(seq_Shotgun_TurnL) // FUNCTION: SHH 0x10b5a4e0 // FUNCTION: SHH360 0x82e3ba18
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_TurnL";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_TurnL) // FUNCTION: SHH 0x10b5a630 // FUNCTION: SHH360 0x82e388e0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5a6f0 // FUNCTION: SHH360 0x82e378d8
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b5a710 // FUNCTION: SHH360 0x82e378e0


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b5a740 // FUNCTION: SHH360 0x82e378f8


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5a770 // FUNCTION: SHH360 0x82e37910
SCRIPT_SEQUENCE_TICK(seq_Shotgun_TurnL, char_script_Human) // FUNCTION: SHH 0x10b5a790 // FUNCTION: SHH360 0x82e37918

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_TurnL) // FUNCTION: SHH360 0x82e3a600



short sq_idx_Shotgun_TurnR;
SCRIPT_SEQUENCE(seq_Shotgun_TurnR, char_script_Human, "Shotgun_TurnR", sq_idx_Shotgun_TurnR) // FUNCTION: SHH 0x10b5a7c0 // FUNCTION: SHH360 0x82e3a650

SCRIPT_SEQUENCE_INIT(seq_Shotgun_TurnR) // FUNCTION: SHH 0x10b5a810 // FUNCTION: SHH360 0x82e3bb10
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_TurnR";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_TurnR) // FUNCTION: SHH 0x10b5a960 // FUNCTION: SHH360 0x82e389b8
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5aa20 // FUNCTION: SHH360 0x82e37920
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b5aa40 // FUNCTION: SHH360 0x82e37928


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b5aa70 // FUNCTION: SHH360 0x82e37940


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5aaa0 // FUNCTION: SHH360 0x82e37958
SCRIPT_SEQUENCE_TICK(seq_Shotgun_TurnR, char_script_Human) // FUNCTION: SHH 0x10b5aac0 // FUNCTION: SHH360 0x82e37960

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_TurnR) // FUNCTION: SHH360 0x82e3a6b8

































short sq_idx_Shotgun_TurnL90;
SCRIPT_SEQUENCE(seq_Shotgun_TurnL90, char_script_Human, "Shotgun_TurnL90", sq_idx_Shotgun_TurnL90) SCRIPT_SEQUENCE_INIT(seq_Shotgun_TurnL90) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnShotgun")); m_ScriptBinds.Add(TString("wpnShotgunUpg")); m_ScriptBinds.Add(TString("wpnRifle")); m_ScriptBinds.Add(TString("wpnRifleUpg")); m_animName = "ALX_Shotgun_TurnL90_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_TurnL90) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL90, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL90, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(90 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Shotgun_TurnL90, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_TurnL90) short sq_idx_Shotgun_TurnL180; // FUNCTION: SHH 0x10b5aaf0 // FUNCTION: SHH 0x10b5ab40 // FUNCTION: SHH 0x10b5ac80 // FUNCTION: SHH 0x10b5ad60 // FUNCTION: SHH 0x10b5ad80 // FUNCTION: SHH 0x10b5ada0 // FUNCTION: SHH 0x10b5adc0 // FUNCTION: SHH 0x10b5adf0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b5ae40 // FUNCTION: SHH360 0x82e3a708 // FUNCTION: SHH360 0x82e3bc08 // FUNCTION: SHH360 0x82e38a90 // FUNCTION: SHH360 0x82e37968 // FUNCTION: SHH360 0x82e37970 // FUNCTION: SHH360 0x82e37978 // FUNCTION: SHH360 0x82e37980 // FUNCTION: SHH360 0x82e37990 // FUNCTION: SHH360 0x82e37a00 // FUNCTION: SHH360 0x82e3a770
SCRIPT_SEQUENCE(seq_Shotgun_TurnL180, char_script_Human, "Shotgun_TurnL180", sq_idx_Shotgun_TurnL180) SCRIPT_SEQUENCE_INIT(seq_Shotgun_TurnL180) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnShotgun")); m_ScriptBinds.Add(TString("wpnShotgunUpg")); m_ScriptBinds.Add(TString("wpnRifle")); m_ScriptBinds.Add(TString("wpnRifleUpg")); m_animName = "ALX_Shotgun_TurnL180_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_TurnL180) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL180, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnL180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(180 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Shotgun_TurnL180, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_TurnL180) short sq_idx_Shotgun_TurnR90; // FUNCTION: SHH 0x10b5ae70 // FUNCTION: SHH 0x10b5aec0 // FUNCTION: SHH 0x10b5b000 // FUNCTION: SHH 0x10b5b0e0 // FUNCTION: SHH 0x10b5b100 // FUNCTION: SHH 0x10b5b120 // FUNCTION: SHH 0x10b5b140 // FUNCTION: SHH 0x10b5b170 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b5b1c0 // FUNCTION: SHH360 0x82e3a7c0 // FUNCTION: SHH360 0x82e3bcf0 // FUNCTION: SHH360 0x82e38b80 // FUNCTION: SHH360 0x82e37a08 // FUNCTION: SHH360 0x82e37a10 // FUNCTION: SHH360 0x82e37a18 // FUNCTION: SHH360 0x82e37a20 // FUNCTION: SHH360 0x82e37a30 // FUNCTION: SHH360 0x82e37aa0 // FUNCTION: SHH360 0x82e3a828
SCRIPT_SEQUENCE(seq_Shotgun_TurnR90, char_script_Human, "Shotgun_TurnR90", sq_idx_Shotgun_TurnR90) SCRIPT_SEQUENCE_INIT(seq_Shotgun_TurnR90) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnShotgun")); m_ScriptBinds.Add(TString("wpnShotgunUpg")); m_ScriptBinds.Add(TString("wpnRifle")); m_ScriptBinds.Add(TString("wpnRifleUpg")); m_animName = "ALX_Shotgun_TurnR90_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_TurnR90) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR90, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR90, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(-90 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Shotgun_TurnR90, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_TurnR90) short sq_idx_Shotgun_TurnR180; // FUNCTION: SHH 0x10b5b1f0 // FUNCTION: SHH 0x10b5b240 // FUNCTION: SHH 0x10b5b380 // FUNCTION: SHH 0x10b5b460 // FUNCTION: SHH 0x10b5b480 // FUNCTION: SHH 0x10b5b4a0 // FUNCTION: SHH 0x10b5b4c0 // FUNCTION: SHH 0x10b5b4f0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b5b540 // FUNCTION: SHH360 0x82e3a878 // FUNCTION: SHH360 0x82e3bdd8 // FUNCTION: SHH360 0x82e38c70 // FUNCTION: SHH360 0x82e37aa8 // FUNCTION: SHH360 0x82e37ab0 // FUNCTION: SHH360 0x82e37ab8 // FUNCTION: SHH360 0x82e37ac0 // FUNCTION: SHH360 0x82e37ad0 // FUNCTION: SHH360 0x82e37b40 // FUNCTION: SHH360 0x82e3a8e0
SCRIPT_SEQUENCE(seq_Shotgun_TurnR180, char_script_Human, "Shotgun_TurnR180", sq_idx_Shotgun_TurnR180) SCRIPT_SEQUENCE_INIT(seq_Shotgun_TurnR180) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnShotgun")); m_ScriptBinds.Add(TString("wpnShotgunUpg")); m_ScriptBinds.Add(TString("wpnRifle")); m_ScriptBinds.Add(TString("wpnRifleUpg")); m_animName = "ALX_Shotgun_TurnR180_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_TurnR180) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR180, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_TurnR180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(-180 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Shotgun_TurnR180, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_TurnR180) // FUNCTION: SHH 0x10b5b570 // FUNCTION: SHH 0x10b5b5c0 // FUNCTION: SHH 0x10b5b700 // FUNCTION: SHH 0x10b5b7e0 // FUNCTION: SHH 0x10b5b800 // FUNCTION: SHH 0x10b5b820 // FUNCTION: SHH 0x10b5b840 // FUNCTION: SHH 0x10b5b870 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b5b8c0 // FUNCTION: SHH360 0x82e3a930 // FUNCTION: SHH360 0x82e3bec0 // FUNCTION: SHH360 0x82e38d60 // FUNCTION: SHH360 0x82e37b48 // FUNCTION: SHH360 0x82e37b50 // FUNCTION: SHH360 0x82e37b58 // FUNCTION: SHH360 0x82e37b60 // FUNCTION: SHH360 0x82e37b70 // FUNCTION: SHH360 0x82e37be0 // FUNCTION: SHH360 0x82e3a998








short sq_idx_Shotgun_Butt;
SCRIPT_SEQUENCE(seq_Shotgun_Butt, char_script_Human, "Shotgun_Butt", sq_idx_Shotgun_Butt) // FUNCTION: SHH 0x10b5b8f0 // FUNCTION: SHH360 0x82e3a9e8

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Butt) // FUNCTION: SHH 0x10b5b940 // FUNCTION: SHH360 0x82e3bfa8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Melee_Butt";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Butt) // FUNCTION: SHH 0x10b5ba90 // FUNCTION: SHH360 0x82e38e50
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5bcf0 // FUNCTION: SHH360 0x82e37be8
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b5bd10 // FUNCTION: SHH360 0x82e37bf0

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.SetSqCat(7, false); c.IV.InMeleeSqCat = false; } c.BlendFromCommittedState(-1, -1); if (c.GetCharacterClass(0) == 3 && c.Target_Get() && !c.Target_Dead(-1) && c.Weapon_HasAmmo()) { c.SwitchState(6, true); c.Ranged_Fire(); }) // FUNCTION: SHH 0x10b5bd40 // FUNCTION: SHH360 0x82e37c00












	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b5be00 // FUNCTION: SHH360 0x82e37d08
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b5be20 // FUNCTION: SHH360 0x82e37d10

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TFrameRangeCondition condition(21, 28, -1), ) // FUNCTION: SHH 0x10b5be50 // FUNCTION: SHH360 0x82e37d20
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TFrameRangeCondition condition(29, 29, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b5be70 // FUNCTION: SHH360 0x82e37d28

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TFrameRangeCondition condition(30, 33, -1), c.Anim_SetSpeed(0.4f, 0);) // FUNCTION: SHH 0x10b5bea0 // FUNCTION: SHH360 0x82e37d38

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Butt, char_script_Human, TFrameRangeCondition condition(34, -1, -1), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b5bed0 // FUNCTION: SHH360 0x82e37d50
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Butt, char_script_Human) // FUNCTION: SHH 0x10b5bf00 // FUNCTION: SHH360 0x82e37d68
	if (c.GetCharacterClass(0) == 11 && c.Sequence_GetTick(0) >= 35)
	{
		c.Anim_SetSpeed(0.4f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_BR", 20, 23, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Butt) // FUNCTION: SHH360 0x82e3aa50



short sq_idx_Shotgun_Hook;
SCRIPT_SEQUENCE(seq_Shotgun_Hook, char_script_Human, "Shotgun_Hook", sq_idx_Shotgun_Hook) // FUNCTION: SHH 0x10b5bf70 // FUNCTION: SHH360 0x82e3aaa0

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Hook) // FUNCTION: SHH 0x10b5bfc0 // FUNCTION: SHH360 0x82e3c0a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Melee_Hook";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Hook) // FUNCTION: SHH 0x10b5c110 // FUNCTION: SHH360 0x82e39088
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5c370 // FUNCTION: SHH360 0x82e37df0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b5c390 // FUNCTION: SHH360 0x82e37df8


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1); if (c.GetCharacterClass(0) == 3 && c.Target_Get() && !c.Target_Dead(-1) && c.Weapon_HasAmmo()) { c.SwitchState(6, true); c.Ranged_Fire(); }) // FUNCTION: SHH 0x10b5c3c0 // FUNCTION: SHH360 0x82e37e08







	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x10b5c440 // FUNCTION: SHH360 0x82e37ec0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TFrameRangeCondition condition(18, 18, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b5c460 // FUNCTION: SHH360 0x82e37ec8

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TFrameRangeCondition condition(19, 26, -1), ) // FUNCTION: SHH 0x10b5c490 // FUNCTION: SHH360 0x82e37ed8
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TFrameRangeCondition condition(27, 27, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b5c4b0 // FUNCTION: SHH360 0x82e37ee0

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TFrameRangeCondition condition(28, 33, -1),
		c.Anim_SetSpeed(0.4f, 0);
		c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b5c4e0 // FUNCTION: SHH360 0x82e37ef0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Hook, char_script_Human, TFrameRangeCondition condition(34, -1, -1), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b5c520 // FUNCTION: SHH360 0x82e37f40

SCRIPT_SEQUENCE_TICK(seq_Shotgun_Hook, char_script_Human) // FUNCTION: SHH 0x10b5c550 // FUNCTION: SHH360 0x82e37f58
	if (c.GetCharacterClass(0) == 11 && c.Sequence_GetTick(0) >= 35)
	{
		c.Anim_SetSpeed(0.4f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 20, 23, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Hook) // FUNCTION: SHH360 0x82e3ab08



short sq_idx_Shotgun_Block;
SCRIPT_SEQUENCE(seq_Shotgun_Block, char_script_Human, "Shotgun_Block", sq_idx_Shotgun_Block) // FUNCTION: SHH 0x10b5c5c0 // FUNCTION: SHH360 0x82e3ab58

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Block) // FUNCTION: SHH 0x10b5c610 // FUNCTION: SHH360 0x82e3c198
	m_defaultCategory.Set(_sqcat_block);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Melee_Block";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Block) // FUNCTION: SHH 0x10b5c750 // FUNCTION: SHH360 0x82e392c0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Block, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5c7f0 // FUNCTION: SHH360 0x82e37fe0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Block, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b5c810 // FUNCTION: SHH360 0x82e37fe8


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Block, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5c840 // FUNCTION: SHH360 0x82e37ff8
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Block, char_script_Human) // FUNCTION: SHH 0x10b5c860 // FUNCTION: SHH360 0x82e38000

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Block) // FUNCTION: SHH360 0x82e3abc0









short sq_idx_Shotgun_Aim_OmniNav;
SCRIPT_SEQUENCE(seq_Shotgun_Aim_OmniNav, char_script_Human, "Shotgun_Aim_OmniNav", sq_idx_Shotgun_Aim_OmniNav) // FUNCTION: SHH 0x10b5c890 // FUNCTION: SHH360 0x82e3ac10

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Aim_OmniNav) // FUNCTION: SHH 0x10b5c8e0 // FUNCTION: SHH360 0x82e3c280
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_StalkF, ALX_Shotgun_StalkR, ALX_Shotgun_StalkB, ALX_Shotgun_StalkL, ALX_Shotgun_Stalk_Idle";
	m_style = 7;




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Aim_OmniNav) // FUNCTION: SHH 0x10b5ca40 // FUNCTION: SHH360 0x82e39380
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_OmniNav, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5cac0 // FUNCTION: SHH360 0x82e38008
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_OmniNav, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5cae0 // FUNCTION: SHH360 0x82e38010
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Aim_OmniNav, char_script_Human) // FUNCTION: SHH 0x10b5cb00 // FUNCTION: SHH360 0x82e38018

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Aim_OmniNav) // FUNCTION: SHH360 0x82e3ac78



short sq_idx_Shotgun_Aim_TurnL;
SCRIPT_SEQUENCE(seq_Shotgun_Aim_TurnL, char_script_Human, "Shotgun_Aim_TurnL", sq_idx_Shotgun_Aim_TurnL) // FUNCTION: SHH 0x10b5cb30 // FUNCTION: SHH360 0x82e3acc8

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Aim_TurnL) // FUNCTION: SHH 0x10b5cb80 // FUNCTION: SHH360 0x82e3c380
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Stalk_TurnL";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Aim_TurnL) // FUNCTION: SHH 0x10b5ccd0 // FUNCTION: SHH360 0x82e39428
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5cd90 // FUNCTION: SHH360 0x82e38020
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b5cdb0 // FUNCTION: SHH360 0x82e38028


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b5cde0 // FUNCTION: SHH360 0x82e38040


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5ce10 // FUNCTION: SHH360 0x82e38058
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Aim_TurnL, char_script_Human) // FUNCTION: SHH 0x10b5ce30 // FUNCTION: SHH360 0x82e38060

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Aim_TurnL) // FUNCTION: SHH360 0x82e3ad30



short sq_idx_Shotgun_Aim_TurnR;
SCRIPT_SEQUENCE(seq_Shotgun_Aim_TurnR, char_script_Human, "Shotgun_Aim_TurnR", sq_idx_Shotgun_Aim_TurnR) // FUNCTION: SHH 0x10b5ce60 // FUNCTION: SHH360 0x82e3ad80

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Aim_TurnR) // FUNCTION: SHH 0x10b5ceb0 // FUNCTION: SHH360 0x82e3c478
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Shotgun_Stalk_TurnR";




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Aim_TurnR) // FUNCTION: SHH 0x10b5d000 // FUNCTION: SHH360 0x82e39500
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5d0c0 // FUNCTION: SHH360 0x82e38068
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b5d0e0 // FUNCTION: SHH360 0x82e38070


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b5d110 // FUNCTION: SHH360 0x82e38088


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Aim_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5d140 // FUNCTION: SHH360 0x82e380a0
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Aim_TurnR, char_script_Human) // FUNCTION: SHH 0x10b5d160 // FUNCTION: SHH360 0x82e380a8

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Aim_TurnR) // FUNCTION: SHH360 0x82e3ade8



short sq_idx_Shotgun_Fire;
SCRIPT_SEQUENCE(seq_Shotgun_Fire, char_script_Human, "Shotgun_Fire", sq_idx_Shotgun_Fire) // FUNCTION: SHH 0x10b5d190 // FUNCTION: SHH360 0x82e3ae38
SCRIPT_SEQUENCE_INIT(seq_Shotgun_Fire) // FUNCTION: SHH 0x10b5d1e0 // FUNCTION: SHH360 0x82e3c570
	m_defaultCategory.Set(_sqcat_recoil);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_animName = "ALX_Shotgun_Fire";
	m_style = 1;
	m_speed = 1.0f;




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Fire) // FUNCTION: SHH 0x10b5d2c0 // FUNCTION: SHH360 0x82e395d8
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Fire, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5d360 // FUNCTION: SHH360 0x82e380b0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Fire, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Shotgun_Fire", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b5d380 // FUNCTION: SHH360 0x82e380b8


	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Fire, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5d3c0 // FUNCTION: SHH360 0x82e380e8
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Fire, char_script_Human) // FUNCTION: SHH 0x10b5d3e0 // FUNCTION: SHH360 0x82e380f0
SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Fire) // FUNCTION: SHH360 0x82e3aea0
short sq_idx_Rifle_Fire;
SCRIPT_SEQUENCE(seq_Rifle_Fire, char_script_Human, "Rifle_Fire", sq_idx_Rifle_Fire) // FUNCTION: SHH 0x10b5d410 // FUNCTION: SHH360 0x82e3aef0
SCRIPT_SEQUENCE_INIT(seq_Rifle_Fire) // FUNCTION: SHH 0x10b5d460 // FUNCTION: SHH360 0x82e3c618
	m_defaultCategory.Set(_sqcat_recoil);
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Rifle_Fire";
	m_style = 1;
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Rifle_Fire) // FUNCTION: SHH 0x10b5d540 // FUNCTION: SHH360 0x82e39698
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Fire, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5d5c0 // FUNCTION: SHH360 0x82e380f8
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Fire, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b5d5e0 // FUNCTION: SHH360 0x82e38100
SCRIPT_SEQUENCE_TICK(seq_Rifle_Fire, char_script_Human) // FUNCTION: SHH 0x10b5d600 // FUNCTION: SHH360 0x82e38108
SCRIPT_SEQUENCE_INSTANCE(seq_Rifle_Fire) // FUNCTION: SHH360 0x82e3af58








short sq_idx_Shotgun_Equip;
SCRIPT_SEQUENCE(seq_Shotgun_Equip, char_script_Human, "Shotgun_Equip", sq_idx_Shotgun_Equip) // FUNCTION: SHH 0x10b5d630 // FUNCTION: SHH360 0x82e3afa8

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Equip) // FUNCTION: SHH 0x10b5d680 // FUNCTION: SHH360 0x82e3c6c0
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Pistol_Draw";
	m_speed = 0.5f;




SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Equip) // FUNCTION: SHH 0x10b5d7c0 // FUNCTION: SHH360 0x82e39740
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Equip, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Equip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Equip, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Equip, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Item_EquipSelected(false);) // FUNCTION: SHH 0x10b5d900 // FUNCTION: SHH 0x10b5d920 // FUNCTION: SHH 0x10b5d940 // FUNCTION: SHH 0x10b5d960 // FUNCTION: SHH360 0x82e38110 // FUNCTION: SHH360 0x82e38118 // FUNCTION: SHH360 0x82e38128 // FUNCTION: SHH360 0x82e38130
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Equip, char_script_Human, TFrameRangeCondition condition(2, 5, -1), ) // FUNCTION: SHH 0x10b5d980 // FUNCTION: SHH360 0x82e38140
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Equip, char_script_Human) // FUNCTION: SHH 0x10b5d9a0 // FUNCTION: SHH360 0x82e38148

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Equip) // FUNCTION: SHH360 0x82e3b010



short sq_idx_Shotgun_Pack;
SCRIPT_SEQUENCE(seq_Shotgun_Pack, char_script_Human, "Shotgun_Pack", sq_idx_Shotgun_Pack) // FUNCTION: SHH 0x10b5d9d0 // FUNCTION: SHH360 0x82e3b060

SCRIPT_SEQUENCE_INIT(seq_Shotgun_Pack) // FUNCTION: SHH 0x10b5da20 // FUNCTION: SHH360 0x82e3c7a8
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Pistol_Stow";
	m_speed = 0.5f;





SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Pack) // FUNCTION: SHH 0x10b5db60 // FUNCTION: SHH360 0x82e39878
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Pack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Pack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IV.PackTweenOut = true; c.bSawMotorIsOn = false; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b5dc00 // FUNCTION: SHH 0x10b5dc20 // FUNCTION: SHH360 0x82e38150 // FUNCTION: SHH360 0x82e38158
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Pack, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b5dc60 // FUNCTION: SHH360 0x82e38178
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Pack, char_script_Human) // FUNCTION: SHH 0x10b5dc80 // FUNCTION: SHH360 0x82e38180

SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Pack) // FUNCTION: SHH360 0x82e3b0c8



short sq_idx_Shotgun_Reload_3rd;
SCRIPT_SEQUENCE(seq_Shotgun_Reload_3rd, char_script_Human, "Shotgun_Reload_3rd", sq_idx_Shotgun_Reload_3rd) // FUNCTION: SHH 0x10b5dcb0 // FUNCTION: SHH360 0x82e3b118
SCRIPT_SEQUENCE_INIT(seq_Shotgun_Reload_3rd) // FUNCTION: SHH 0x10b5dd00 // FUNCTION: SHH360 0x82e3c890
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_animName = "ALX_Shotgun_Idle_Reload";



SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Reload_3rd) // FUNCTION: SHH 0x10b5ddc0 // FUNCTION: SHH360 0x82e39bc0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5df70 // FUNCTION: SHH360 0x82e38188
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.TwoHandWeaponIK_Enable(false);
		c.Inventory_PlayAnimation("Shotgun_Stalk_Idle_Reload", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b5df90 // FUNCTION: SHH360 0x82e38190
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.SoundIsPlaying(c.sfxShotgunReload)) { c.SoundStop(c.sfxShotgunReload); } if (c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 6) { c.TwoHandWeaponIK_Enable(true); }) // FUNCTION: SHH 0x10b5dfe0 // FUNCTION: SHH360 0x82e39940




	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10b5e0b0 // FUNCTION: SHH360 0x82e381f0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TFrameRangeCondition condition(49, 49, 0), c.SoundPlay(c.sfxShotgunReload, 1.0f);) // FUNCTION: SHH 0x10b5e0d0 // FUNCTION: SHH360 0x82e381f8

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Weapon_ReloadAmmo(false);) // FUNCTION: SHH 0x10b5e100 // FUNCTION: SHH360 0x82e38210
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_3rd, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b5e130 // FUNCTION: SHH360 0x82e38228
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Reload_3rd, char_script_Human) // FUNCTION: SHH 0x10b5e150 // FUNCTION: SHH360 0x82e38230
SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Reload_3rd) // FUNCTION: SHH360 0x82e3b180



short sq_idx_Shotgun_Reload_1st;
SCRIPT_SEQUENCE(seq_Shotgun_Reload_1st, char_script_Human, "Shotgun_Reload_1st", sq_idx_Shotgun_Reload_1st) // FUNCTION: SHH 0x10b5e180 // FUNCTION: SHH360 0x82e3b1d0
SCRIPT_SEQUENCE_INIT(seq_Shotgun_Reload_1st) // FUNCTION: SHH 0x10b5e1d0 // FUNCTION: SHH360 0x82e3c928
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnShotgun"));
	m_ScriptBinds.Add(TString("wpnShotgunUpg"));
	m_animName = "ALX_Shotgun_Stalk_Idle_Reload";



SCRIPT_SEQUENCE_EVENTS(seq_Shotgun_Reload_1st) // FUNCTION: SHH 0x10b5e290 // FUNCTION: SHH360 0x82e39d60
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5e440 // FUNCTION: SHH360 0x82e38238
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.TwoHandWeaponIK_Enable(false);
		c.Inventory_PlayAnimation("Shotgun_Stalk_Idle_Reload", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b5e460 // FUNCTION: SHH360 0x82e38240
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.SoundIsPlaying(c.sfxShotgunReload)) { c.SoundStop(c.sfxShotgunReload); } if (c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 6) { c.TwoHandWeaponIK_Enable(true); }) // FUNCTION: SHH 0x10b5e4b0 // FUNCTION: SHH360 0x82e399f0





	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10b5e580 // FUNCTION: SHH360 0x82e382a0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TFrameRangeCondition condition(49, 49, 0), c.SoundPlay(c.sfxShotgunReload, 1.0f);) // FUNCTION: SHH 0x10b5e5a0 // FUNCTION: SHH360 0x82e382a8

	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Weapon_ReloadAmmo(false);) // FUNCTION: SHH 0x10b5e5d0 // FUNCTION: SHH360 0x82e382c0
	SCRIPT_SEQUENCE_EVENT(seq_Shotgun_Reload_1st, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b5e600 // FUNCTION: SHH360 0x82e382d8
SCRIPT_SEQUENCE_TICK(seq_Shotgun_Reload_1st, char_script_Human) // FUNCTION: SHH 0x10b5e620 // FUNCTION: SHH360 0x82e382e0
SCRIPT_SEQUENCE_INSTANCE(seq_Shotgun_Reload_1st) // FUNCTION: SHH360 0x82e3b238




short sq_idx_Rifle_Reload_3rd;
SCRIPT_SEQUENCE(seq_Rifle_Reload_3rd, char_script_Human, "Rifle_Reload_3rd", sq_idx_Rifle_Reload_3rd) // FUNCTION: SHH 0x10b5e650 // FUNCTION: SHH360 0x82e3b288
SCRIPT_SEQUENCE_INIT(seq_Rifle_Reload_3rd) // FUNCTION: SHH 0x10b5e6a0 // FUNCTION: SHH360 0x82e3c9c0
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Rifle_Idle_Reload";
	m_boneGroup = 1;




SCRIPT_SEQUENCE_EVENTS(seq_Rifle_Reload_3rd) // FUNCTION: SHH 0x10b5e770 // FUNCTION: SHH360 0x82e39f00
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_3rd, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5e8d0 // FUNCTION: SHH360 0x82e382e8
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_3rd, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.TwoHandWeaponIK_Enable(false);
		c.Inventory_PlayAnimation("Rifle_Idle_Reload", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b5e8f0 // FUNCTION: SHH360 0x82e382f0
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_3rd, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 6) { c.TwoHandWeaponIK_Enable(true); }) // FUNCTION: SHH 0x10b5e940 // FUNCTION: SHH360 0x82e39aa0


	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_3rd, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10b5e9e0 // FUNCTION: SHH360 0x82e38350
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_3rd, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Weapon_ReloadAmmo(false);) // FUNCTION: SHH 0x10b5ea00 // FUNCTION: SHH360 0x82e38358
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_3rd, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b5ea30 // FUNCTION: SHH360 0x82e38370
SCRIPT_SEQUENCE_TICK(seq_Rifle_Reload_3rd, char_script_Human) // FUNCTION: SHH 0x10b5ea50 // FUNCTION: SHH360 0x82e38378
SCRIPT_SEQUENCE_INSTANCE(seq_Rifle_Reload_3rd) // FUNCTION: SHH360 0x82e3b2f0



short sq_idx_Rifle_Reload_1st;
SCRIPT_SEQUENCE(seq_Rifle_Reload_1st, char_script_Human, "Rifle_Reload_1st", sq_idx_Rifle_Reload_1st) // FUNCTION: SHH 0x10b5ea80 // FUNCTION: SHH360 0x82e3b340
SCRIPT_SEQUENCE_INIT(seq_Rifle_Reload_1st) // FUNCTION: SHH 0x10b5ead0 // FUNCTION: SHH360 0x82e3ca60
	m_defaultCategory.Set(_sqcat_idle);
	m_ScriptBinds.Add(TString("wpnRifle"));
	m_ScriptBinds.Add(TString("wpnRifleUpg"));
	m_animName = "ALX_Rifle_Stalk_Idle_Reload";



SCRIPT_SEQUENCE_EVENTS(seq_Rifle_Reload_1st) // FUNCTION: SHH 0x10b5eb90 // FUNCTION: SHH360 0x82e3a058
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_1st, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b5ecf0 // FUNCTION: SHH360 0x82e38380
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_1st, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.TwoHandWeaponIK_Enable(false);
		c.Inventory_PlayAnimation("Rifle_Stalk_Idle_Reload", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b5ed10 // FUNCTION: SHH360 0x82e38388
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_1st, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 6) { c.TwoHandWeaponIK_Enable(true); }) // FUNCTION: SHH 0x10b5ed60 // FUNCTION: SHH360 0x82e39b30


	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_1st, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10b5ee00 // FUNCTION: SHH360 0x82e383e8
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_1st, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Weapon_ReloadAmmo(false);) // FUNCTION: SHH 0x10b5ee20 // FUNCTION: SHH360 0x82e383f0
	SCRIPT_SEQUENCE_EVENT(seq_Rifle_Reload_1st, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b5ee50 // FUNCTION: SHH360 0x82e38408
SCRIPT_SEQUENCE_TICK(seq_Rifle_Reload_1st, char_script_Human) // FUNCTION: SHH 0x10b5ee70 // FUNCTION: SHH360 0x82e38410
SCRIPT_SEQUENCE_INSTANCE(seq_Rifle_Reload_1st) // FUNCTION: SHH360 0x82e3b3a8

// FUNCTION: SHH360 0x831d8690 static ??__Eseq_Shotgun_Idle_inst@seq_Shotgun_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8708 static ??__Eseq_Shotgun_Idle_Look_inst@seq_Shotgun_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8780 static ??__Eseq_Shotgun_Idle_ToStalk_inst@seq_Shotgun_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d87f8 static ??__Eseq_Shotgun_Idle_FromStalk_inst@seq_Shotgun_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8870 static ??__Eseq_Shotgun_OmniNavF_inst@seq_Shotgun_OmniNavF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d88e8 static ??__Eseq_Shotgun_OmniNavB_inst@seq_Shotgun_OmniNavB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8960 static ??__Eseq_Shotgun_TurnL_inst@seq_Shotgun_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d89d8 static ??__Eseq_Shotgun_TurnR_inst@seq_Shotgun_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8a50 static ??__Eseq_Shotgun_TurnL90_inst@seq_Shotgun_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8ac8 static ??__Eseq_Shotgun_TurnL180_inst@seq_Shotgun_TurnL180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8b40 static ??__Eseq_Shotgun_TurnR90_inst@seq_Shotgun_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8bb8 static ??__Eseq_Shotgun_TurnR180_inst@seq_Shotgun_TurnR180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8c30 static ??__Eseq_Shotgun_Butt_inst@seq_Shotgun_Butt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8ca8 static ??__Eseq_Shotgun_Hook_inst@seq_Shotgun_Hook_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8d20 static ??__Eseq_Shotgun_Block_inst@seq_Shotgun_Block_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8d98 static ??__Eseq_Shotgun_Aim_OmniNav_inst@seq_Shotgun_Aim_OmniNav_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8e10 static ??__Eseq_Shotgun_Aim_TurnL_inst@seq_Shotgun_Aim_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8e88 static ??__Eseq_Shotgun_Aim_TurnR_inst@seq_Shotgun_Aim_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8f00 static ??__Eseq_Shotgun_Fire_inst@seq_Shotgun_Fire_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8f78 static ??__Eseq_Rifle_Fire_inst@seq_Rifle_Fire_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8ff0 static ??__Eseq_Shotgun_Equip_inst@seq_Shotgun_Equip_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9068 static ??__Eseq_Shotgun_Pack_inst@seq_Shotgun_Pack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d90e0 static ??__Eseq_Shotgun_Reload_3rd_inst@seq_Shotgun_Reload_3rd_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9158 static ??__Eseq_Shotgun_Reload_1st_inst@seq_Shotgun_Reload_1st_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d91d0 static ??__Eseq_Rifle_Reload_3rd_inst@seq_Rifle_Reload_3rd_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9248 static ??__Eseq_Rifle_Reload_1st_inst@seq_Rifle_Reload_1st_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b210 static ??__Fseq_Shotgun_Idle_inst@seq_Shotgun_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b268 static ??__Fseq_Shotgun_Idle_Look_inst@seq_Shotgun_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b2c0 static ??__Fseq_Shotgun_Idle_ToStalk_inst@seq_Shotgun_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b318 static ??__Fseq_Shotgun_Idle_FromStalk_inst@seq_Shotgun_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b370 static ??__Fseq_Shotgun_OmniNavF_inst@seq_Shotgun_OmniNavF_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b3c8 static ??__Fseq_Shotgun_OmniNavB_inst@seq_Shotgun_OmniNavB_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b420 static ??__Fseq_Shotgun_TurnL_inst@seq_Shotgun_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b478 static ??__Fseq_Shotgun_TurnR_inst@seq_Shotgun_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b4d0 static ??__Fseq_Shotgun_TurnL90_inst@seq_Shotgun_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b528 static ??__Fseq_Shotgun_TurnL180_inst@seq_Shotgun_TurnL180_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b580 static ??__Fseq_Shotgun_TurnR90_inst@seq_Shotgun_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b5d8 static ??__Fseq_Shotgun_TurnR180_inst@seq_Shotgun_TurnR180_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b630 static ??__Fseq_Shotgun_Butt_inst@seq_Shotgun_Butt_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b688 static ??__Fseq_Shotgun_Hook_inst@seq_Shotgun_Hook_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b6e0 static ??__Fseq_Shotgun_Block_inst@seq_Shotgun_Block_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b738 static ??__Fseq_Shotgun_Aim_OmniNav_inst@seq_Shotgun_Aim_OmniNav_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b790 static ??__Fseq_Shotgun_Aim_TurnL_inst@seq_Shotgun_Aim_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b7e8 static ??__Fseq_Shotgun_Aim_TurnR_inst@seq_Shotgun_Aim_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b840 static ??__Fseq_Shotgun_Fire_inst@seq_Shotgun_Fire_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b898 static ??__Fseq_Rifle_Fire_inst@seq_Rifle_Fire_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b8f0 static ??__Fseq_Shotgun_Equip_inst@seq_Shotgun_Equip_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b948 static ??__Fseq_Shotgun_Pack_inst@seq_Shotgun_Pack_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b9a0 static ??__Fseq_Shotgun_Reload_3rd_inst@seq_Shotgun_Reload_3rd_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b9f8 static ??__Fseq_Shotgun_Reload_1st_inst@seq_Shotgun_Reload_1st_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ba50 static ??__Fseq_Rifle_Reload_3rd_inst@seq_Rifle_Reload_3rd_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330baa8 static ??__Fseq_Rifle_Reload_1st_inst@seq_Rifle_Reload_1st_namespace@@YAXXZ
