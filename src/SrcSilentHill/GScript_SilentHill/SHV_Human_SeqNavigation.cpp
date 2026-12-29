// SHV_Human_SeqNavigation.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"












short sq_idx_Idle;
SCRIPT_SEQUENCE(seq_Idle, char_script_Human, "Idle", sq_idx_Idle) // FUNCTION: SHH 0x10b40430 // FUNCTION: SHH360 0x82e28d10

SCRIPT_SEQUENCE_INIT(seq_Idle) // FUNCTION: SHH 0x10b40480 // FUNCTION: SHH360 0x82e25510
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "alx_unarmed_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Idle) // FUNCTION: SHH 0x10b404b0 // FUNCTION: SHH360 0x82e25538
	SCRIPT_SEQUENCE_EVENT(seq_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b40530 // FUNCTION: SHH360 0x82e245e0
	SCRIPT_SEQUENCE_EVENT(seq_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b40550 // FUNCTION: SHH360 0x82e245e8
SCRIPT_SEQUENCE_TICK(seq_Idle, char_script_Human) // FUNCTION: SHH 0x10b40570 // FUNCTION: SHH360 0x82e245f0

SCRIPT_SEQUENCE_INSTANCE(seq_Idle) // FUNCTION: SHH360 0x82e277e8




short sq_idx_Idle_Look;
SCRIPT_SEQUENCE(seq_Idle_Look, char_script_Human, "Idle_Look", sq_idx_Idle_Look) // FUNCTION: SHH 0x10b405a0 // FUNCTION: SHH360 0x82e27838

SCRIPT_SEQUENCE_INIT(seq_Idle_Look) // FUNCTION: SHH 0x10b405f0 // FUNCTION: SHH360 0x82e255e0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_Knife_Look";

SCRIPT_SEQUENCE_EVENTS(seq_Idle_Look) // FUNCTION: SHH 0x10b40620 // FUNCTION: SHH360 0x82e25608
	SCRIPT_SEQUENCE_EVENT(seq_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b40700 // FUNCTION: SHH 0x10b40720 // FUNCTION: SHH 0x10b40780 // FUNCTION: SHH 0x10b407a0 // FUNCTION: SHH360 0x82e245f8 // FUNCTION: SHH360 0x82e24600 // FUNCTION: SHH360 0x82e24678 // FUNCTION: SHH360 0x82e24688
	SCRIPT_SEQUENCE_EVENT(seq_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b407d0 // FUNCTION: SHH360 0x82e246a0
SCRIPT_SEQUENCE_TICK(seq_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b407f0 // FUNCTION: SHH360 0x82e246a8

SCRIPT_SEQUENCE_INSTANCE(seq_Idle_Look) // FUNCTION: SHH360 0x82e278a0




short sq_idx_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Idle_ToStalk, char_script_Human, "Idle_ToStalk", sq_idx_Idle_ToStalk) // FUNCTION: SHH 0x10b40820 // FUNCTION: SHH360 0x82e278f0

SCRIPT_SEQUENCE_INIT(seq_Idle_ToStalk) // FUNCTION: SHH 0x10b40870 // FUNCTION: SHH360 0x82e256f8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Knife_IdleToStalk";

SCRIPT_SEQUENCE_EVENTS(seq_Idle_ToStalk) // FUNCTION: SHH 0x10b408a0 // FUNCTION: SHH360 0x82e25720
	SCRIPT_SEQUENCE_EVENT(seq_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b40980 // FUNCTION: SHH 0x10b409a0 // FUNCTION: SHH 0x10b409c0 // FUNCTION: SHH 0x10b409e0 // FUNCTION: SHH360 0x82e246b0 // FUNCTION: SHH360 0x82e246b8 // FUNCTION: SHH360 0x82e246c8 // FUNCTION: SHH360 0x82e246d8
	SCRIPT_SEQUENCE_EVENT(seq_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b40a20 // FUNCTION: SHH360 0x82e24720
SCRIPT_SEQUENCE_TICK(seq_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b40a80 // FUNCTION: SHH360 0x82e24790

SCRIPT_SEQUENCE_INSTANCE(seq_Idle_ToStalk) // FUNCTION: SHH360 0x82e27958



short sq_idx_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Idle_FromStalk, char_script_Human, "Idle_FromStalk", sq_idx_Idle_FromStalk) // FUNCTION: SHH 0x10b40ab0 // FUNCTION: SHH360 0x82e279a8

SCRIPT_SEQUENCE_INIT(seq_Idle_FromStalk) // FUNCTION: SHH 0x10b40b00 // FUNCTION: SHH360 0x82e25810
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Knife_StalkToIdle";

SCRIPT_SEQUENCE_EVENTS(seq_Idle_FromStalk) // FUNCTION: SHH 0x10b40b30 // FUNCTION: SHH360 0x82e25838
	SCRIPT_SEQUENCE_EVENT(seq_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b40c10 // FUNCTION: SHH 0x10b40c30 // FUNCTION: SHH 0x10b40c50 // FUNCTION: SHH 0x10b40c70 // FUNCTION: SHH360 0x82e24798 // FUNCTION: SHH360 0x82e247a0 // FUNCTION: SHH360 0x82e247b0 // FUNCTION: SHH360 0x82e247c0
	SCRIPT_SEQUENCE_EVENT(seq_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b40ca0 // FUNCTION: SHH360 0x82e247d8
SCRIPT_SEQUENCE_TICK(seq_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b40cc0 // FUNCTION: SHH360 0x82e247e0

SCRIPT_SEQUENCE_INSTANCE(seq_Idle_FromStalk) // FUNCTION: SHH360 0x82e27a10




short sq_idx_Omni_NavigationF;
SCRIPT_SEQUENCE(seq_Omni_NavigationF, char_script_Human, "Omni_NavigationF", sq_idx_Omni_NavigationF) // FUNCTION: SHH 0x10b40cf0 // FUNCTION: SHH360 0x82e27a60

SCRIPT_SEQUENCE_INIT(seq_Omni_NavigationF) // FUNCTION: SHH 0x10b40d40 // FUNCTION: SHH360 0x82e25928
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "alx_unarmed_walkf, alx_unarmed_walkfr, alx_unarmed_walkb, alx_unarmed_walkfl, alx_unarmed_idle, \t\t\t\t\t\t\t\t\talx_unarmed_runf, alx_unarmed_runfr, alx_unarmed_runb, alx_unarmed_runfl, alx_unarmed_idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Omni_NavigationF) // FUNCTION: SHH 0x10b40d90 // FUNCTION: SHH360 0x82e25968
	SCRIPT_SEQUENCE_EVENT(seq_Omni_NavigationF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b40e10 // FUNCTION: SHH360 0x82e247e8
	SCRIPT_SEQUENCE_EVENT(seq_Omni_NavigationF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b40e30 // FUNCTION: SHH360 0x82e247f0
SCRIPT_SEQUENCE_TICK(seq_Omni_NavigationF, char_script_Human) // FUNCTION: SHH 0x10b40e50 // FUNCTION: SHH360 0x82e247f8
	c.PlayBreathingSounds();
SCRIPT_SEQUENCE_INSTANCE(seq_Omni_NavigationF) // FUNCTION: SHH360 0x82e27ac8



short sq_idx_Omni_NavigationB;
SCRIPT_SEQUENCE(seq_Omni_NavigationB, char_script_Human, "Omni_NavigationB", sq_idx_Omni_NavigationB) // FUNCTION: SHH 0x10b40e80 // FUNCTION: SHH360 0x82e27b18

SCRIPT_SEQUENCE_INIT(seq_Omni_NavigationB) // FUNCTION: SHH 0x10b40ed0 // FUNCTION: SHH360 0x82e25a10
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "alx_unarmed_walkf, alx_unarmed_walkbr, alx_unarmed_walkb, alx_unarmed_walkbl, alx_unarmed_idle, \t\t\t\t\t\t\t\t\talx_unarmed_runf, alx_unarmed_runbr, alx_unarmed_runb, alx_unarmed_runbl, alx_unarmed_idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Omni_NavigationB) // FUNCTION: SHH 0x10b40f20 // FUNCTION: SHH360 0x82e25a50
	SCRIPT_SEQUENCE_EVENT(seq_Omni_NavigationB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b40fa0 // FUNCTION: SHH360 0x82e24830
	SCRIPT_SEQUENCE_EVENT(seq_Omni_NavigationB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b40fc0 // FUNCTION: SHH360 0x82e24838
SCRIPT_SEQUENCE_TICK(seq_Omni_NavigationB, char_script_Human) // FUNCTION: SHH 0x10b40fe0 // FUNCTION: SHH360 0x82e24840

SCRIPT_SEQUENCE_INSTANCE(seq_Omni_NavigationB) // FUNCTION: SHH360 0x82e27b80




short sq_idx_TurnL;
SCRIPT_SEQUENCE(seq_TurnL, char_script_Human, "TurnL", sq_idx_TurnL) // FUNCTION: SHH 0x10b41010 // FUNCTION: SHH360 0x82e27bd0

SCRIPT_SEQUENCE_INIT(seq_TurnL) // FUNCTION: SHH 0x10b41060 // FUNCTION: SHH360 0x82e25af8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "alx_unarmed_turnl";

SCRIPT_SEQUENCE_EVENTS(seq_TurnL) // FUNCTION: SHH 0x10b410a0 // FUNCTION: SHH360 0x82e25b30
	SCRIPT_SEQUENCE_EVENT(seq_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b41160 // FUNCTION: SHH360 0x82e24848
	SCRIPT_SEQUENCE_EVENT(seq_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b41180 // FUNCTION: SHH360 0x82e24850


	SCRIPT_SEQUENCE_EVENT(seq_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b411b0 // FUNCTION: SHH360 0x82e24868


	SCRIPT_SEQUENCE_EVENT(seq_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b411e0 // FUNCTION: SHH360 0x82e24880
SCRIPT_SEQUENCE_TICK(seq_TurnL, char_script_Human) // FUNCTION: SHH 0x10b41200 // FUNCTION: SHH360 0x82e24888

SCRIPT_SEQUENCE_INSTANCE(seq_TurnL) // FUNCTION: SHH360 0x82e27c38



short sq_idx_TurnR;
SCRIPT_SEQUENCE(seq_TurnR, char_script_Human, "TurnR", sq_idx_TurnR) // FUNCTION: SHH 0x10b41230 // FUNCTION: SHH360 0x82e27c88

SCRIPT_SEQUENCE_INIT(seq_TurnR) // FUNCTION: SHH 0x10b41280 // FUNCTION: SHH360 0x82e25c08
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "alx_unarmed_turnr";

SCRIPT_SEQUENCE_EVENTS(seq_TurnR) // FUNCTION: SHH 0x10b412c0 // FUNCTION: SHH360 0x82e25c40
	SCRIPT_SEQUENCE_EVENT(seq_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b41380 // FUNCTION: SHH360 0x82e24890
	SCRIPT_SEQUENCE_EVENT(seq_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b413a0 // FUNCTION: SHH360 0x82e24898


	SCRIPT_SEQUENCE_EVENT(seq_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b413d0 // FUNCTION: SHH360 0x82e248b0


	SCRIPT_SEQUENCE_EVENT(seq_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b41400 // FUNCTION: SHH360 0x82e248c8
SCRIPT_SEQUENCE_TICK(seq_TurnR, char_script_Human) // FUNCTION: SHH 0x10b41420 // FUNCTION: SHH360 0x82e248d0

SCRIPT_SEQUENCE_INSTANCE(seq_TurnR) // FUNCTION: SHH360 0x82e27cf0







short sq_idx_Hurt_Idle;
SCRIPT_SEQUENCE(seq_Hurt_Idle, char_script_Human, "Hurt_Idle", sq_idx_Hurt_Idle) // FUNCTION: SHH 0x10b41450 // FUNCTION: SHH360 0x82e27d40

SCRIPT_SEQUENCE_INIT(seq_Hurt_Idle) // FUNCTION: SHH 0x10b414a0 // FUNCTION: SHH360 0x82e25d18
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_DAM_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Hurt_Idle) // FUNCTION: SHH 0x10b414d0 // FUNCTION: SHH360 0x82e25d40
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b41550 // FUNCTION: SHH360 0x82e248d8
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b41570 // FUNCTION: SHH360 0x82e248e0
SCRIPT_SEQUENCE_TICK(seq_Hurt_Idle, char_script_Human) // FUNCTION: SHH 0x10b41590 // FUNCTION: SHH360 0x82e248e8

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_Idle) // FUNCTION: SHH360 0x82e27da8



short sq_idx_Hurt_Idle_Look;
SCRIPT_SEQUENCE(seq_Hurt_Idle_Look, char_script_Human, "Hurt_Idle_Look", sq_idx_Hurt_Idle_Look) // FUNCTION: SHH 0x10b415c0 // FUNCTION: SHH360 0x82e27df8

SCRIPT_SEQUENCE_INIT(seq_Hurt_Idle_Look) // FUNCTION: SHH 0x10b41610 // FUNCTION: SHH360 0x82e25de8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_Look";

SCRIPT_SEQUENCE_EVENTS(seq_Hurt_Idle_Look) // FUNCTION: SHH 0x10b41640 // FUNCTION: SHH360 0x82e25e10
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b41720 // FUNCTION: SHH 0x10b41740 // FUNCTION: SHH 0x10b417a0 // FUNCTION: SHH 0x10b417c0 // FUNCTION: SHH360 0x82e248f0 // FUNCTION: SHH360 0x82e248f8 // FUNCTION: SHH360 0x82e24970 // FUNCTION: SHH360 0x82e24980
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b417f0 // FUNCTION: SHH360 0x82e24998
SCRIPT_SEQUENCE_TICK(seq_Hurt_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b41810 // FUNCTION: SHH360 0x82e249a0

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_Idle_Look) // FUNCTION: SHH360 0x82e27e60




short sq_idx_Hurt_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Hurt_Idle_ToStalk, char_script_Human, "Hurt_Idle_ToStalk", sq_idx_Hurt_Idle_ToStalk) // FUNCTION: SHH 0x10b41840 // FUNCTION: SHH360 0x82e27eb0

SCRIPT_SEQUENCE_INIT(seq_Hurt_Idle_ToStalk) // FUNCTION: SHH 0x10b41890 // FUNCTION: SHH360 0x82e25f00
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_IdleToStalk";

SCRIPT_SEQUENCE_EVENTS(seq_Hurt_Idle_ToStalk) // FUNCTION: SHH 0x10b418c0 // FUNCTION: SHH360 0x82e25f28
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b419a0 // FUNCTION: SHH 0x10b419c0 // FUNCTION: SHH 0x10b419e0 // FUNCTION: SHH 0x10b41a00 // FUNCTION: SHH360 0x82e249a8 // FUNCTION: SHH360 0x82e249b0 // FUNCTION: SHH360 0x82e249c0 // FUNCTION: SHH360 0x82e249d0
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b41a40 // FUNCTION: SHH360 0x82e24a18
SCRIPT_SEQUENCE_TICK(seq_Hurt_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b41aa0 // FUNCTION: SHH360 0x82e24a88

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_Idle_ToStalk) // FUNCTION: SHH360 0x82e27f18



short sq_idx_Hurt_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Hurt_Idle_FromStalk, char_script_Human, "Hurt_Idle_FromStalk", sq_idx_Hurt_Idle_FromStalk) // FUNCTION: SHH 0x10b41ad0 // FUNCTION: SHH360 0x82e27f68

SCRIPT_SEQUENCE_INIT(seq_Hurt_Idle_FromStalk) // FUNCTION: SHH 0x10b41b20 // FUNCTION: SHH360 0x82e26018
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Knife_StalkToIdle";

SCRIPT_SEQUENCE_EVENTS(seq_Hurt_Idle_FromStalk) // FUNCTION: SHH 0x10b41b50 // FUNCTION: SHH360 0x82e26040
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b41c30 // FUNCTION: SHH 0x10b41c50 // FUNCTION: SHH 0x10b41c70 // FUNCTION: SHH 0x10b41c90 // FUNCTION: SHH360 0x82e24a90 // FUNCTION: SHH360 0x82e24a98 // FUNCTION: SHH360 0x82e24aa8 // FUNCTION: SHH360 0x82e24ab8
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b41cc0 // FUNCTION: SHH360 0x82e24ad0
SCRIPT_SEQUENCE_TICK(seq_Hurt_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b41ce0 // FUNCTION: SHH360 0x82e24ad8

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_Idle_FromStalk) // FUNCTION: SHH360 0x82e27fd0




short sq_idx_Hurt_Omni_NavigationF;
SCRIPT_SEQUENCE(seq_Hurt_Omni_NavigationF, char_script_Human, "Hurt_Omni_NavigationF", sq_idx_Hurt_Omni_NavigationF) // FUNCTION: SHH 0x10b41d10 // FUNCTION: SHH360 0x82e28020

SCRIPT_SEQUENCE_INIT(seq_Hurt_Omni_NavigationF) // FUNCTION: SHH 0x10b41d60 // FUNCTION: SHH360 0x82e26130
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_DAM_WalkF, ALX_DAM_WalkFR, ALX_DAM_WalkB, ALX_DAM_WalkFL, ALX_DAM_Idle, \t\t\t\t\t\t\t\t\tALX_DAM_RunF, ALX_DAM_RunFR, ALX_DAM_WalkB, ALX_DAM_RunFL, ALX_DAM_Idle";
	m_style = 12;





SCRIPT_SEQUENCE_EVENTS(seq_Hurt_Omni_NavigationF) // FUNCTION: SHH 0x10b41db0 // FUNCTION: SHH360 0x82e26170
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Omni_NavigationF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b41e30 // FUNCTION: SHH360 0x82e24ae0
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Omni_NavigationF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b41e50 // FUNCTION: SHH360 0x82e24ae8
SCRIPT_SEQUENCE_TICK(seq_Hurt_Omni_NavigationF, char_script_Human) // FUNCTION: SHH 0x10b41e70 // FUNCTION: SHH360 0x82e24af0

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_Omni_NavigationF) // FUNCTION: SHH360 0x82e28088



short sq_idx_Hurt_Omni_NavigationB;
SCRIPT_SEQUENCE(seq_Hurt_Omni_NavigationB, char_script_Human, "Hurt_Omni_NavigationB", sq_idx_Hurt_Omni_NavigationB) // FUNCTION: SHH 0x10b41ea0 // FUNCTION: SHH360 0x82e280d8

SCRIPT_SEQUENCE_INIT(seq_Hurt_Omni_NavigationB) // FUNCTION: SHH 0x10b41ef0 // FUNCTION: SHH360 0x82e26218
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_DAM_WalkF, ALX_DAM_WalkBR, ALX_DAM_WalkB, ALX_DAM_WalkBL, ALX_DAM_Idle, \t\t\t\t\t\t\t\t\tALX_DAM_RunF, ALX_DAM_WalkBR, ALX_DAM_WalkB, ALX_DAM_WalkBL, ALX_DAM_Idle";
	m_style = 12;





SCRIPT_SEQUENCE_EVENTS(seq_Hurt_Omni_NavigationB) // FUNCTION: SHH 0x10b41f40 // FUNCTION: SHH360 0x82e26258
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Omni_NavigationB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b41fc0 // FUNCTION: SHH360 0x82e24af8
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_Omni_NavigationB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b41fe0 // FUNCTION: SHH360 0x82e24b00
SCRIPT_SEQUENCE_TICK(seq_Hurt_Omni_NavigationB, char_script_Human) // FUNCTION: SHH 0x10b42000 // FUNCTION: SHH360 0x82e24b08

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_Omni_NavigationB) // FUNCTION: SHH360 0x82e28140




short sq_idx_Hurt_TurnL;
SCRIPT_SEQUENCE(seq_Hurt_TurnL, char_script_Human, "Hurt_TurnL", sq_idx_Hurt_TurnL) // FUNCTION: SHH 0x10b42030 // FUNCTION: SHH360 0x82e28190

SCRIPT_SEQUENCE_INIT(seq_Hurt_TurnL) // FUNCTION: SHH 0x10b42080 // FUNCTION: SHH360 0x82e26300
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_DAM_TurnL_InPlace";

SCRIPT_SEQUENCE_EVENTS(seq_Hurt_TurnL) // FUNCTION: SHH 0x10b420c0 // FUNCTION: SHH360 0x82e26338
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42180 // FUNCTION: SHH360 0x82e24b10
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b421a0 // FUNCTION: SHH360 0x82e24b18


	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b421d0 // FUNCTION: SHH360 0x82e24b30


	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b42200 // FUNCTION: SHH360 0x82e24b48
SCRIPT_SEQUENCE_TICK(seq_Hurt_TurnL, char_script_Human) // FUNCTION: SHH 0x10b42220 // FUNCTION: SHH360 0x82e24b50

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_TurnL) // FUNCTION: SHH360 0x82e281f8



short sq_idx_Hurt_TurnR;
SCRIPT_SEQUENCE(seq_Hurt_TurnR, char_script_Human, "Hurt_TurnR", sq_idx_Hurt_TurnR) // FUNCTION: SHH 0x10b42250 // FUNCTION: SHH360 0x82e28248

SCRIPT_SEQUENCE_INIT(seq_Hurt_TurnR) // FUNCTION: SHH 0x10b422a0 // FUNCTION: SHH360 0x82e26410
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_DAM_TurnR_InPlace";

SCRIPT_SEQUENCE_EVENTS(seq_Hurt_TurnR) // FUNCTION: SHH 0x10b422e0 // FUNCTION: SHH360 0x82e26448
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b423a0 // FUNCTION: SHH360 0x82e24b58
	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b423c0 // FUNCTION: SHH360 0x82e24b60


	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b423f0 // FUNCTION: SHH360 0x82e24b78


	SCRIPT_SEQUENCE_EVENT(seq_Hurt_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b42420 // FUNCTION: SHH360 0x82e24b90
SCRIPT_SEQUENCE_TICK(seq_Hurt_TurnR, char_script_Human) // FUNCTION: SHH 0x10b42440 // FUNCTION: SHH360 0x82e24b98

SCRIPT_SEQUENCE_INSTANCE(seq_Hurt_TurnR) // FUNCTION: SHH360 0x82e282b0







short sq_idx_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Omni_Stalk, char_script_Human, "Omni_Stalk", sq_idx_Omni_Stalk) // FUNCTION: SHH 0x10b42470 // FUNCTION: SHH360 0x82e28300

SCRIPT_SEQUENCE_INIT(seq_Omni_Stalk) // FUNCTION: SHH 0x10b424c0 // FUNCTION: SHH360 0x82e26520
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "ALX_Knife_StalkF, ALX_Knife_StalkR, ALX_Knife_StalkB, ALX_Knife_StalkL, ALX_Knife_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Omni_Stalk) // FUNCTION: SHH 0x10b42500 // FUNCTION: SHH360 0x82e26550
	SCRIPT_SEQUENCE_EVENT(seq_Omni_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42580 // FUNCTION: SHH360 0x82e24ba0
	SCRIPT_SEQUENCE_EVENT(seq_Omni_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b425a0 // FUNCTION: SHH360 0x82e24ba8
SCRIPT_SEQUENCE_TICK(seq_Omni_Stalk, char_script_Human) // FUNCTION: SHH 0x10b425c0 // FUNCTION: SHH360 0x82e24bb0

SCRIPT_SEQUENCE_INSTANCE(seq_Omni_Stalk) // FUNCTION: SHH360 0x82e28368



short sq_idx_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_TurnL_Stalk, char_script_Human, "TurnL_Stalk", sq_idx_TurnL_Stalk) // FUNCTION: SHH 0x10b425f0 // FUNCTION: SHH360 0x82e283b8

SCRIPT_SEQUENCE_INIT(seq_TurnL_Stalk) // FUNCTION: SHH 0x10b42640 // FUNCTION: SHH360 0x82e265f8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_TurnL_Stalk) // FUNCTION: SHH 0x10b42680 // FUNCTION: SHH360 0x82e26630
	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42740 // FUNCTION: SHH360 0x82e24bb8
	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b42760 // FUNCTION: SHH360 0x82e24bc0


	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b42790 // FUNCTION: SHH360 0x82e24bd8


	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b427c0 // FUNCTION: SHH360 0x82e24bf0
SCRIPT_SEQUENCE_TICK(seq_TurnL_Stalk, char_script_Human) // FUNCTION: SHH 0x10b427e0 // FUNCTION: SHH360 0x82e24bf8

SCRIPT_SEQUENCE_INSTANCE(seq_TurnL_Stalk) // FUNCTION: SHH360 0x82e28420



short sq_idx_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_TurnR_Stalk, char_script_Human, "TurnR_Stalk", sq_idx_TurnR_Stalk) // FUNCTION: SHH 0x10b42810 // FUNCTION: SHH360 0x82e28470

SCRIPT_SEQUENCE_INIT(seq_TurnR_Stalk) // FUNCTION: SHH 0x10b42860 // FUNCTION: SHH360 0x82e26708
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_TurnR_Stalk) // FUNCTION: SHH 0x10b428a0 // FUNCTION: SHH360 0x82e26740
	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42960 // FUNCTION: SHH360 0x82e24c00
	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b42980 // FUNCTION: SHH360 0x82e24c08


	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b429b0 // FUNCTION: SHH360 0x82e24c20


	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b429e0 // FUNCTION: SHH360 0x82e24c38
SCRIPT_SEQUENCE_TICK(seq_TurnR_Stalk, char_script_Human) // FUNCTION: SHH 0x10b42a00 // FUNCTION: SHH360 0x82e24c40

SCRIPT_SEQUENCE_INSTANCE(seq_TurnR_Stalk) // FUNCTION: SHH360 0x82e284d8







short sq_idx_Omni_Wade;
SCRIPT_SEQUENCE(seq_Omni_Wade, char_script_Human, "Omni_Wade", sq_idx_Omni_Wade) // FUNCTION: SHH 0x10b42a30 // FUNCTION: SHH360 0x82e28528

SCRIPT_SEQUENCE_INIT(seq_Omni_Wade) // FUNCTION: SHH 0x10b42a80 // FUNCTION: SHH360 0x82e26818
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_StalkF, ALX_Knife_StalkR, ALX_Knife_StalkB, ALX_Knife_StalkL, ALX_Knife_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Omni_Wade) // FUNCTION: SHH 0x10b42ab0 // FUNCTION: SHH360 0x82e26840
	SCRIPT_SEQUENCE_EVENT(seq_Omni_Wade, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42b30 // FUNCTION: SHH360 0x82e24c48
	SCRIPT_SEQUENCE_EVENT(seq_Omni_Wade, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b42b50 // FUNCTION: SHH360 0x82e24c50
SCRIPT_SEQUENCE_TICK(seq_Omni_Wade, char_script_Human) // FUNCTION: SHH 0x10b42b70 // FUNCTION: SHH360 0x82e24c58

SCRIPT_SEQUENCE_INSTANCE(seq_Omni_Wade) // FUNCTION: SHH360 0x82e28590



short sq_idx_TurnL_Wade;
SCRIPT_SEQUENCE(seq_TurnL_Wade, char_script_Human, "TurnL_Wade", sq_idx_TurnL_Wade) // FUNCTION: SHH 0x10b42ba0 // FUNCTION: SHH360 0x82e285e0

SCRIPT_SEQUENCE_INIT(seq_TurnL_Wade) // FUNCTION: SHH 0x10b42bf0 // FUNCTION: SHH360 0x82e268e8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_TurnL_Wade) // FUNCTION: SHH 0x10b42c20 // FUNCTION: SHH360 0x82e26910
	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Wade, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42ce0 // FUNCTION: SHH360 0x82e24c60
	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Wade, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b42d00 // FUNCTION: SHH360 0x82e24c68


	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Wade, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b42d30 // FUNCTION: SHH360 0x82e24c80


	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Wade, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b42d60 // FUNCTION: SHH360 0x82e24c98
SCRIPT_SEQUENCE_TICK(seq_TurnL_Wade, char_script_Human) // FUNCTION: SHH 0x10b42d80 // FUNCTION: SHH360 0x82e24ca0

SCRIPT_SEQUENCE_INSTANCE(seq_TurnL_Wade) // FUNCTION: SHH360 0x82e28648



short sq_idx_TurnR_Wade;
SCRIPT_SEQUENCE(seq_TurnR_Wade, char_script_Human, "TurnR_Wade", sq_idx_TurnR_Wade) // FUNCTION: SHH 0x10b42db0 // FUNCTION: SHH360 0x82e28698

SCRIPT_SEQUENCE_INIT(seq_TurnR_Wade) // FUNCTION: SHH 0x10b42e00 // FUNCTION: SHH360 0x82e269e8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_TurnR_Wade) // FUNCTION: SHH 0x10b42e30 // FUNCTION: SHH360 0x82e26a10
	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Wade, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b42ef0 // FUNCTION: SHH360 0x82e24ca8
	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Wade, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b42f10 // FUNCTION: SHH360 0x82e24cb0


	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Wade, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b42f40 // FUNCTION: SHH360 0x82e24cc8


	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Wade, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b42f70 // FUNCTION: SHH360 0x82e24ce0
SCRIPT_SEQUENCE_TICK(seq_TurnR_Wade, char_script_Human) // FUNCTION: SHH 0x10b42f90 // FUNCTION: SHH360 0x82e24ce8

SCRIPT_SEQUENCE_INSTANCE(seq_TurnR_Wade) // FUNCTION: SHH360 0x82e28700







short sq_idx_Omni_Tread;
SCRIPT_SEQUENCE(seq_Omni_Tread, char_script_Human, "Omni_Tread", sq_idx_Omni_Tread) // FUNCTION: SHH 0x10b42fc0 // FUNCTION: SHH360 0x82e28750

SCRIPT_SEQUENCE_INIT(seq_Omni_Tread) // FUNCTION: SHH 0x10b43010 // FUNCTION: SHH360 0x82e26ae8
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_StalkF, ALX_Knife_StalkR, ALX_Knife_StalkB, ALX_Knife_StalkL, ALX_Knife_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Omni_Tread) // FUNCTION: SHH 0x10b43040 // FUNCTION: SHH360 0x82e26b10
	SCRIPT_SEQUENCE_EVENT(seq_Omni_Tread, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b430c0 // FUNCTION: SHH360 0x82e24cf0
	SCRIPT_SEQUENCE_EVENT(seq_Omni_Tread, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b430e0 // FUNCTION: SHH360 0x82e24cf8
SCRIPT_SEQUENCE_TICK(seq_Omni_Tread, char_script_Human) // FUNCTION: SHH 0x10b43100 // FUNCTION: SHH360 0x82e24d00

SCRIPT_SEQUENCE_INSTANCE(seq_Omni_Tread) // FUNCTION: SHH360 0x82e287b8



short sq_idx_TurnL_Tread;
SCRIPT_SEQUENCE(seq_TurnL_Tread, char_script_Human, "TurnL_Tread", sq_idx_TurnL_Tread) // FUNCTION: SHH 0x10b43130 // FUNCTION: SHH360 0x82e28808

SCRIPT_SEQUENCE_INIT(seq_TurnL_Tread) // FUNCTION: SHH 0x10b43180 // FUNCTION: SHH360 0x82e26bb8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_TurnL_Tread) // FUNCTION: SHH 0x10b431b0 // FUNCTION: SHH360 0x82e26be0
	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Tread, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b43270 // FUNCTION: SHH360 0x82e24d08
	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Tread, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b43290 // FUNCTION: SHH360 0x82e24d10


	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Tread, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b432c0 // FUNCTION: SHH360 0x82e24d28


	SCRIPT_SEQUENCE_EVENT(seq_TurnL_Tread, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b432f0 // FUNCTION: SHH360 0x82e24d40
SCRIPT_SEQUENCE_TICK(seq_TurnL_Tread, char_script_Human) // FUNCTION: SHH 0x10b43310 // FUNCTION: SHH360 0x82e24d48

SCRIPT_SEQUENCE_INSTANCE(seq_TurnL_Tread) // FUNCTION: SHH360 0x82e28870



short sq_idx_TurnR_Tread;
SCRIPT_SEQUENCE(seq_TurnR_Tread, char_script_Human, "TurnR_Tread", sq_idx_TurnR_Tread) // FUNCTION: SHH 0x10b43340 // FUNCTION: SHH360 0x82e288c0

SCRIPT_SEQUENCE_INIT(seq_TurnR_Tread) // FUNCTION: SHH 0x10b43390 // FUNCTION: SHH360 0x82e26cb8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Knife_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_TurnR_Tread) // FUNCTION: SHH 0x10b433c0 // FUNCTION: SHH360 0x82e26ce0
	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Tread, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b43480 // FUNCTION: SHH360 0x82e24d50
	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Tread, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b434a0 // FUNCTION: SHH360 0x82e24d58


	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Tread, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b434d0 // FUNCTION: SHH360 0x82e24d70


	SCRIPT_SEQUENCE_EVENT(seq_TurnR_Tread, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b43500 // FUNCTION: SHH360 0x82e24d88
SCRIPT_SEQUENCE_TICK(seq_TurnR_Tread, char_script_Human) // FUNCTION: SHH 0x10b43520 // FUNCTION: SHH360 0x82e24d90

SCRIPT_SEQUENCE_INSTANCE(seq_TurnR_Tread) // FUNCTION: SHH360 0x82e28928











short sq_idx_DodgeRoll_Omni;
SCRIPT_SEQUENCE(seq_DodgeRoll_Omni, char_script_Human, "DodgeRoll_Omni", sq_idx_DodgeRoll_Omni) // FUNCTION: SHH 0x10b43550 // FUNCTION: SHH360 0x82e28978

SCRIPT_SEQUENCE_INIT(seq_DodgeRoll_Omni) // FUNCTION: SHH 0x10b435a0 // FUNCTION: SHH360 0x82e26db8
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_dodge_rollf";
	m_speed = 1.25f;


SCRIPT_SEQUENCE_EVENTS(seq_DodgeRoll_Omni) // FUNCTION: SHH 0x10b43600 // FUNCTION: SHH360 0x82e26e08
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Omni, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b43720 // FUNCTION: SHH360 0x82e24d98
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bLockFlashlightAlexRel = true; c.bForceDodgeCamOff = false; c.rDodgeNavAngle = 0.0f; const int iDodgeDir = c.Melee_SelectDodgeDirection(); c.bDirTransFromOmniDodge = (iDodgeDir != 1); if (c.bDirTransFromOmniDodge) { if (iDodgeDir == 2) { c.Blend(sq_idx_DodgeRoll_Backward, 0, 10, false); } else if (iDodgeDir == 3) { c.Blend(sq_idx_DodgeRoll_Left, 0, 10, false); } else { c.Blend(sq_idx_DodgeRoll_Right, 0, 10, false); } }) // FUNCTION: SHH 0x10b43740 // FUNCTION: SHH360 0x82e24da0




















	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLockFlashlightAlexRel = false; c.bForceDodgeCamOff = true; c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b43800 // FUNCTION: SHH360 0x82e24e50




	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b43850 // FUNCTION: SHH360 0x82e24e78


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Omni, char_script_Human, TFrameRangeCondition condition(0, 74, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b43880 // FUNCTION: SHH360 0x82e24e88


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Omni, char_script_Human, TFrameRangeCondition condition(75, -1, -1), c.bForceDodgeCamOff = true;) // FUNCTION: SHH 0x10b438a0 // FUNCTION: SHH360 0x82e24e90

SCRIPT_SEQUENCE_TICK(seq_DodgeRoll_Omni, char_script_Human) // FUNCTION: SHH 0x10b438c0 // FUNCTION: SHH360 0x82e24ea0
	c.Melee_DefenseOfferAttacks(60, 80, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(true);

SCRIPT_SEQUENCE_INSTANCE(seq_DodgeRoll_Omni) // FUNCTION: SHH360 0x82e289e0










short sq_idx_DodgeRoll_Forward;
SCRIPT_SEQUENCE(seq_DodgeRoll_Forward, char_script_Human, "DodgeRoll_Forward", sq_idx_DodgeRoll_Forward) // FUNCTION: SHH 0x10b43910 // FUNCTION: SHH360 0x82e28a30

SCRIPT_SEQUENCE_INIT(seq_DodgeRoll_Forward) // FUNCTION: SHH 0x10b43960 // FUNCTION: SHH360 0x82e26f30
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_dodge_rollf";
	m_speed = 1.25f;


SCRIPT_SEQUENCE_EVENTS(seq_DodgeRoll_Forward) // FUNCTION: SHH 0x10b439c0 // FUNCTION: SHH360 0x82e26f80
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b43b90 // FUNCTION: SHH360 0x82e24ef8
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bLockFlashlightAlexRel = true; c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.bForceDodgeCamOff = false; c.rDodgeNavAngle = 0.0f;) // FUNCTION: SHH 0x10b43bb0 // FUNCTION: SHH360 0x82e24f00








	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLockFlashlightAlexRel = false; c.bForceDodgeCamOff = true; c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b43c10 // FUNCTION: SHH360 0x82e24f68



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b43c60 // FUNCTION: SHH360 0x82e24f90


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TFrameRangeCondition condition(0, 23, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b43c90 // FUNCTION: SHH360 0x82e24fa0

	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TFrameRangeCondition condition(24, 24, 0), c.GroundEffect(TString("bind_root"), true, 3); c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b43cb0 // FUNCTION: SHH360 0x82e24fa8



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TFrameRangeCondition condition(25, 74, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b43cf0 // FUNCTION: SHH360 0x82e25000


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Forward, char_script_Human, TFrameRangeCondition condition(75, -1, -1), c.bForceDodgeCamOff = true;) // FUNCTION: SHH 0x10b43d10 // FUNCTION: SHH360 0x82e25008

SCRIPT_SEQUENCE_TICK(seq_DodgeRoll_Forward, char_script_Human) // FUNCTION: SHH 0x10b43d30 // FUNCTION: SHH360 0x82e25018
	c.Melee_DefenseOfferAttacks(60, 80, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(true);

SCRIPT_SEQUENCE_INSTANCE(seq_DodgeRoll_Forward) // FUNCTION: SHH360 0x82e28a98



short sq_idx_DodgeRoll_Backward;
SCRIPT_SEQUENCE(seq_DodgeRoll_Backward, char_script_Human, "DodgeRoll_Backward", sq_idx_DodgeRoll_Backward) // FUNCTION: SHH 0x10b43d80 // FUNCTION: SHH360 0x82e28ae8

SCRIPT_SEQUENCE_INIT(seq_DodgeRoll_Backward) // FUNCTION: SHH 0x10b43dd0 // FUNCTION: SHH360 0x82e27138
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "IMS_ALX_Dodge_RollB";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_DodgeRoll_Backward) // FUNCTION: SHH 0x10b43e30 // FUNCTION: SHH360 0x82e27188
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b440b0 // FUNCTION: SHH360 0x82e25070
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bLockFlashlightAlexRel = true; c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.bForceDodgeCamOff = false; c.rDodgeNavAngle = 180.0f;) // FUNCTION: SHH 0x10b440d0 // FUNCTION: SHH360 0x82e25078








	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLockFlashlightAlexRel = false; c.bForceDodgeCamOff = true; c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b44130 // FUNCTION: SHH360 0x82e250e0



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b44180 // FUNCTION: SHH360 0x82e25108


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TFrameRangeCondition condition(0, 23, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b441b0 // FUNCTION: SHH360 0x82e25118

	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TFrameRangeCondition condition(24, 24, 0), c.GroundEffect(TString("bind_root"), true, 3); c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b441d0 // FUNCTION: SHH360 0x82e25120



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TFrameRangeCondition condition(25, 54, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44210 // FUNCTION: SHH360 0x82e25178

	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TFrameRangeCondition condition(55, 55, 0),
		c.Nav_DodgeRollControl();
		c.bForceDodgeCamOff = true;) // FUNCTION: SHH 0x10b44230 // FUNCTION: SHH360 0x82e25180
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TFrameRangeCondition condition(56, 74, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44260 // FUNCTION: SHH360 0x82e251b8

	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Backward, char_script_Human, TFrameRangeCondition condition(75, -1, -1), ) // FUNCTION: SHH 0x10b44280 // FUNCTION: SHH360 0x82e251c0
SCRIPT_SEQUENCE_TICK(seq_DodgeRoll_Backward, char_script_Human) // FUNCTION: SHH 0x10b442a0 // FUNCTION: SHH360 0x82e251c8
	c.Melee_DefenseOfferAttacks(60, 80, 4);
	c.Melee_DefenseOfferEarlyExit(60);
	c.Melee_DefenseRotateScaled(true);

SCRIPT_SEQUENCE_INSTANCE(seq_DodgeRoll_Backward) // FUNCTION: SHH360 0x82e28b50



short sq_idx_DodgeRoll_Left;
SCRIPT_SEQUENCE(seq_DodgeRoll_Left, char_script_Human, "DodgeRoll_Left", sq_idx_DodgeRoll_Left) // FUNCTION: SHH 0x10b442f0 // FUNCTION: SHH360 0x82e28ba0

SCRIPT_SEQUENCE_INIT(seq_DodgeRoll_Left) // FUNCTION: SHH 0x10b44340 // FUNCTION: SHH360 0x82e273d8
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_dodge_rolll";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_DodgeRoll_Left) // FUNCTION: SHH 0x10b443a0 // FUNCTION: SHH360 0x82e27428
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b44570 // FUNCTION: SHH360 0x82e25220
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bLockFlashlightAlexRel = true; c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.bForceDodgeCamOff = false; c.rDodgeNavAngle = -90.0f;) // FUNCTION: SHH 0x10b44590 // FUNCTION: SHH360 0x82e25228








	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLockFlashlightAlexRel = false; c.bForceDodgeCamOff = true; c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b445f0 // FUNCTION: SHH360 0x82e25290



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b44640 // FUNCTION: SHH360 0x82e252b8


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TFrameRangeCondition condition(0, 47, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44670 // FUNCTION: SHH360 0x82e252c8

	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TFrameRangeCondition condition(48, 48, 0), c.GroundEffect(TString("bind_root"), true, 3); c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44690 // FUNCTION: SHH360 0x82e252d0



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TFrameRangeCondition condition(49, 74, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b446d0 // FUNCTION: SHH360 0x82e25328


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Left, char_script_Human, TFrameRangeCondition condition(75, -1, -1), c.bForceDodgeCamOff = true;) // FUNCTION: SHH 0x10b446f0 // FUNCTION: SHH360 0x82e25330

SCRIPT_SEQUENCE_TICK(seq_DodgeRoll_Left, char_script_Human) // FUNCTION: SHH 0x10b44710 // FUNCTION: SHH360 0x82e25340
	c.Melee_DefenseOfferAttacks(60, 80, 5);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(true);

SCRIPT_SEQUENCE_INSTANCE(seq_DodgeRoll_Left) // FUNCTION: SHH360 0x82e28c08



short sq_idx_DodgeRoll_Right;
SCRIPT_SEQUENCE(seq_DodgeRoll_Right, char_script_Human, "DodgeRoll_Right", sq_idx_DodgeRoll_Right) // FUNCTION: SHH 0x10b44760 // FUNCTION: SHH360 0x82e28c58

SCRIPT_SEQUENCE_INIT(seq_DodgeRoll_Right) // FUNCTION: SHH 0x10b447b0 // FUNCTION: SHH360 0x82e275e0
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_dodge_rollr";
	m_speed = 1.25f;


SCRIPT_SEQUENCE_EVENTS(seq_DodgeRoll_Right) // FUNCTION: SHH 0x10b44810 // FUNCTION: SHH360 0x82e27630
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b449e0 // FUNCTION: SHH360 0x82e25398
	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bLockFlashlightAlexRel = true; c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.bForceDodgeCamOff = false; c.rDodgeNavAngle = 90.0f;) // FUNCTION: SHH 0x10b44a00 // FUNCTION: SHH360 0x82e253a0








	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLockFlashlightAlexRel = false; c.bForceDodgeCamOff = true; c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b44a60 // FUNCTION: SHH360 0x82e25408



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b44ab0 // FUNCTION: SHH360 0x82e25430


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TFrameRangeCondition condition(0, 47, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44ae0 // FUNCTION: SHH360 0x82e25440

	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TFrameRangeCondition condition(48, 48, 0), c.GroundEffect(TString("bind_root"), true, 3); c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44b00 // FUNCTION: SHH360 0x82e25448



	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TFrameRangeCondition condition(49, 74, -1), c.Nav_DodgeRollControl();) // FUNCTION: SHH 0x10b44b40 // FUNCTION: SHH360 0x82e254a0


	SCRIPT_SEQUENCE_EVENT(seq_DodgeRoll_Right, char_script_Human, TFrameRangeCondition condition(75, -1, -1), c.bForceDodgeCamOff = true;) // FUNCTION: SHH 0x10b44b60 // FUNCTION: SHH360 0x82e254a8

SCRIPT_SEQUENCE_TICK(seq_DodgeRoll_Right, char_script_Human) // FUNCTION: SHH 0x10b44b80 // FUNCTION: SHH360 0x82e254b8
	c.Melee_DefenseOfferAttacks(60, 80, 5);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(true);

SCRIPT_SEQUENCE_INSTANCE(seq_DodgeRoll_Right) // FUNCTION: SHH360 0x82e28cc0

// FUNCTION: SHH360 0x831d5a80 static ??__Eseq_Idle_inst@seq_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5af8 static ??__Eseq_Idle_Look_inst@seq_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5b70 static ??__Eseq_Idle_ToStalk_inst@seq_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5be8 static ??__Eseq_Idle_FromStalk_inst@seq_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5c60 static ??__Eseq_Omni_NavigationF_inst@seq_Omni_NavigationF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5cd8 static ??__Eseq_Omni_NavigationB_inst@seq_Omni_NavigationB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5d50 static ??__Eseq_TurnL_inst@seq_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5dc8 static ??__Eseq_TurnR_inst@seq_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5e40 static ??__Eseq_Hurt_Idle_inst@seq_Hurt_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5eb8 static ??__Eseq_Hurt_Idle_Look_inst@seq_Hurt_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5f30 static ??__Eseq_Hurt_Idle_ToStalk_inst@seq_Hurt_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5fa8 static ??__Eseq_Hurt_Idle_FromStalk_inst@seq_Hurt_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6020 static ??__Eseq_Hurt_Omni_NavigationF_inst@seq_Hurt_Omni_NavigationF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6098 static ??__Eseq_Hurt_Omni_NavigationB_inst@seq_Hurt_Omni_NavigationB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6110 static ??__Eseq_Hurt_TurnL_inst@seq_Hurt_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6188 static ??__Eseq_Hurt_TurnR_inst@seq_Hurt_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6200 static ??__Eseq_Omni_Stalk_inst@seq_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6278 static ??__Eseq_TurnL_Stalk_inst@seq_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d62f0 static ??__Eseq_TurnR_Stalk_inst@seq_TurnR_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6368 static ??__Eseq_Omni_Wade_inst@seq_Omni_Wade_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d63e0 static ??__Eseq_TurnL_Wade_inst@seq_TurnL_Wade_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6458 static ??__Eseq_TurnR_Wade_inst@seq_TurnR_Wade_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d64d0 static ??__Eseq_Omni_Tread_inst@seq_Omni_Tread_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6548 static ??__Eseq_TurnL_Tread_inst@seq_TurnL_Tread_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d65c0 static ??__Eseq_TurnR_Tread_inst@seq_TurnR_Tread_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6638 static ??__Eseq_DodgeRoll_Omni_inst@seq_DodgeRoll_Omni_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d66b0 static ??__Eseq_DodgeRoll_Forward_inst@seq_DodgeRoll_Forward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6728 static ??__Eseq_DodgeRoll_Backward_inst@seq_DodgeRoll_Backward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d67a0 static ??__Eseq_DodgeRoll_Left_inst@seq_DodgeRoll_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d6818 static ??__Eseq_DodgeRoll_Right_inst@seq_DodgeRoll_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x833091c0 static ??__Fseq_Idle_inst@seq_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309218 static ??__Fseq_Idle_Look_inst@seq_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309270 static ??__Fseq_Idle_ToStalk_inst@seq_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x833092c8 static ??__Fseq_Idle_FromStalk_inst@seq_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309320 static ??__Fseq_Omni_NavigationF_inst@seq_Omni_NavigationF_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309378 static ??__Fseq_Omni_NavigationB_inst@seq_Omni_NavigationB_namespace@@YAXXZ
// FUNCTION: SHH360 0x833093d0 static ??__Fseq_TurnL_inst@seq_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309428 static ??__Fseq_TurnR_inst@seq_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309480 static ??__Fseq_Hurt_Idle_inst@seq_Hurt_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x833094d8 static ??__Fseq_Hurt_Idle_Look_inst@seq_Hurt_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309530 static ??__Fseq_Hurt_Idle_ToStalk_inst@seq_Hurt_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309588 static ??__Fseq_Hurt_Idle_FromStalk_inst@seq_Hurt_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x833095e0 static ??__Fseq_Hurt_Omni_NavigationF_inst@seq_Hurt_Omni_NavigationF_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309638 static ??__Fseq_Hurt_Omni_NavigationB_inst@seq_Hurt_Omni_NavigationB_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309690 static ??__Fseq_Hurt_TurnL_inst@seq_Hurt_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x833096e8 static ??__Fseq_Hurt_TurnR_inst@seq_Hurt_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309740 static ??__Fseq_Omni_Stalk_inst@seq_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309798 static ??__Fseq_TurnL_Stalk_inst@seq_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x833097f0 static ??__Fseq_TurnR_Stalk_inst@seq_TurnR_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309848 static ??__Fseq_Omni_Wade_inst@seq_Omni_Wade_namespace@@YAXXZ
// FUNCTION: SHH360 0x833098a0 static ??__Fseq_TurnL_Wade_inst@seq_TurnL_Wade_namespace@@YAXXZ
// FUNCTION: SHH360 0x833098f8 static ??__Fseq_TurnR_Wade_inst@seq_TurnR_Wade_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309950 static ??__Fseq_Omni_Tread_inst@seq_Omni_Tread_namespace@@YAXXZ
// FUNCTION: SHH360 0x833099a8 static ??__Fseq_TurnL_Tread_inst@seq_TurnL_Tread_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309a00 static ??__Fseq_TurnR_Tread_inst@seq_TurnR_Tread_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309a58 static ??__Fseq_DodgeRoll_Omni_inst@seq_DodgeRoll_Omni_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309ab0 static ??__Fseq_DodgeRoll_Forward_inst@seq_DodgeRoll_Forward_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309b08 static ??__Fseq_DodgeRoll_Backward_inst@seq_DodgeRoll_Backward_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309b60 static ??__Fseq_DodgeRoll_Left_inst@seq_DodgeRoll_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309bb8 static ??__Fseq_DodgeRoll_Right_inst@seq_DodgeRoll_Right_namespace@@YAXXZ
