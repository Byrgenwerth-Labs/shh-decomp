// SHV_Human_SeqRangedOneHand.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "StdDynArray.hpp"








short sq_idx_Pistol_Idle;
SCRIPT_SEQUENCE(seq_Pistol_Idle, char_script_Human, "Pistol_Idle", sq_idx_Pistol_Idle) // FUNCTION: SHH 0x10b55d00 // FUNCTION: SHH360 0x82e375f8

SCRIPT_SEQUENCE_INIT(seq_Pistol_Idle) // FUNCTION: SHH 0x10b55d50 // FUNCTION: SHH360 0x82e35350
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Pistol_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Idle) // FUNCTION: SHH 0x10b55d80 // FUNCTION: SHH360 0x82e35378
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b55e00 // FUNCTION: SHH360 0x82e34bf0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b55e20 // FUNCTION: SHH360 0x82e34bf8
SCRIPT_SEQUENCE_TICK(seq_Pistol_Idle, char_script_Human) // FUNCTION: SHH 0x10b55e40 // FUNCTION: SHH360 0x82e34c00

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Idle) // FUNCTION: SHH360 0x82e36970



short sq_idx_Pistol_Idle_Look;
SCRIPT_SEQUENCE(seq_Pistol_Idle_Look, char_script_Human, "Pistol_Idle_Look", sq_idx_Pistol_Idle_Look) // FUNCTION: SHH 0x10b55e70 // FUNCTION: SHH360 0x82e369c0

SCRIPT_SEQUENCE_INIT(seq_Pistol_Idle_Look) // FUNCTION: SHH 0x10b55ec0 // FUNCTION: SHH360 0x82e35420
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Knife_Look";

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Idle_Look) // FUNCTION: SHH 0x10b55ef0 // FUNCTION: SHH360 0x82e35440
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b55fd0 // FUNCTION: SHH 0x10b55ff0 // FUNCTION: SHH 0x10b56050 // FUNCTION: SHH 0x10b56070 // FUNCTION: SHH360 0x82e34c08 // FUNCTION: SHH360 0x82e34c10 // FUNCTION: SHH360 0x82e34c88 // FUNCTION: SHH360 0x82e34c98
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b560a0 // FUNCTION: SHH360 0x82e34cb0
SCRIPT_SEQUENCE_TICK(seq_Pistol_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b560c0 // FUNCTION: SHH360 0x82e34cb8

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Idle_Look) // FUNCTION: SHH360 0x82e36a28




short sq_idx_Pistol_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Pistol_Idle_ToStalk, char_script_Human, "Pistol_Idle_ToStalk", sq_idx_Pistol_Idle_ToStalk) // FUNCTION: SHH 0x10b560f0 // FUNCTION: SHH360 0x82e36a78

SCRIPT_SEQUENCE_INIT(seq_Pistol_Idle_ToStalk) // FUNCTION: SHH 0x10b56140 // FUNCTION: SHH360 0x82e35530
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Pistol_IdleToStalk";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Idle_ToStalk) // FUNCTION: SHH 0x10b56180 // FUNCTION: SHH360 0x82e35568
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b56260 // FUNCTION: SHH 0x10b56280 // FUNCTION: SHH 0x10b562a0 // FUNCTION: SHH 0x10b562c0 // FUNCTION: SHH360 0x82e34cc0 // FUNCTION: SHH360 0x82e34cc8 // FUNCTION: SHH360 0x82e34cd8 // FUNCTION: SHH360 0x82e34ce8
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b56300 // FUNCTION: SHH360 0x82e34d30
SCRIPT_SEQUENCE_TICK(seq_Pistol_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b56360 // FUNCTION: SHH360 0x82e34da0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Idle_ToStalk) // FUNCTION: SHH360 0x82e36ae0



short sq_idx_Pistol_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Pistol_Idle_FromStalk, char_script_Human, "Pistol_Idle_FromStalk", sq_idx_Pistol_Idle_FromStalk) // FUNCTION: SHH 0x10b56390 // FUNCTION: SHH360 0x82e36b30

SCRIPT_SEQUENCE_INIT(seq_Pistol_Idle_FromStalk) // FUNCTION: SHH 0x10b563e0 // FUNCTION: SHH360 0x82e35658
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Pistol_StalkToIdle";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Idle_FromStalk) // FUNCTION: SHH 0x10b56420 // FUNCTION: SHH360 0x82e35690
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b56500 // FUNCTION: SHH 0x10b56520 // FUNCTION: SHH 0x10b56540 // FUNCTION: SHH 0x10b56560 // FUNCTION: SHH360 0x82e34da8 // FUNCTION: SHH360 0x82e34db0 // FUNCTION: SHH360 0x82e34dc0 // FUNCTION: SHH360 0x82e34dd0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b56590 // FUNCTION: SHH360 0x82e34de8
SCRIPT_SEQUENCE_TICK(seq_Pistol_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b565b0 // FUNCTION: SHH360 0x82e34df0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Idle_FromStalk) // FUNCTION: SHH360 0x82e36b98




short sq_idx_Pistol_OmniNavF;
SCRIPT_SEQUENCE(seq_Pistol_OmniNavF, char_script_Human, "Pistol_OmniNavF", sq_idx_Pistol_OmniNavF) // FUNCTION: SHH 0x10b565e0 // FUNCTION: SHH360 0x82e36be8

SCRIPT_SEQUENCE_INIT(seq_Pistol_OmniNavF) // FUNCTION: SHH 0x10b56630 // FUNCTION: SHH360 0x82e35780
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Knife_WalkF, ALX_Knife_WalkFR, ALX_Knife_WalkB, ALX_Knife_WalkFL, ALX_Knife_Idle, \t\t\t\t\t\t\t\t\tALX_Knife_RunF_v2, ALX_Knife_RunFR_v2, ALX_Knife_RunB, ALX_Knife_RunFL_v2, ALX_Knife_Idle";
	m_style = 12;




SCRIPT_SEQUENCE_EVENTS(seq_Pistol_OmniNavF) // FUNCTION: SHH 0x10b56680 // FUNCTION: SHH360 0x82e357c0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_OmniNavF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b56700 // FUNCTION: SHH360 0x82e34df8
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_OmniNavF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b56720 // FUNCTION: SHH360 0x82e34e00
SCRIPT_SEQUENCE_TICK(seq_Pistol_OmniNavF, char_script_Human) // FUNCTION: SHH 0x10b56740 // FUNCTION: SHH360 0x82e34e08
	c.PlayBreathingSounds();
SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_OmniNavF) // FUNCTION: SHH360 0x82e36c50



short sq_idx_Pistol_OmniNavB;
SCRIPT_SEQUENCE(seq_Pistol_OmniNavB, char_script_Human, "Pistol_OmniNavB", sq_idx_Pistol_OmniNavB) // FUNCTION: SHH 0x10b56770 // FUNCTION: SHH360 0x82e36ca0

SCRIPT_SEQUENCE_INIT(seq_Pistol_OmniNavB) // FUNCTION: SHH 0x10b567c0 // FUNCTION: SHH360 0x82e35868
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Knife_WalkF, ALX_Knife_WalkBR, ALX_Knife_WalkB, ALX_Knife_WalkBL, ALX_Knife_Idle, \t\t\t\t\t\t\t\t\tALX_Knife_RunF_v2, ALX_Knife_RunBR, ALX_Knife_RunB, ALX_Knife_RunBL, ALX_Knife_Idle";
	m_style = 12;




SCRIPT_SEQUENCE_EVENTS(seq_Pistol_OmniNavB) // FUNCTION: SHH 0x10b56810 // FUNCTION: SHH360 0x82e358a8
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_OmniNavB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b56890 // FUNCTION: SHH360 0x82e34e40
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_OmniNavB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b568b0 // FUNCTION: SHH360 0x82e34e48
SCRIPT_SEQUENCE_TICK(seq_Pistol_OmniNavB, char_script_Human) // FUNCTION: SHH 0x10b568d0 // FUNCTION: SHH360 0x82e34e50

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_OmniNavB) // FUNCTION: SHH360 0x82e36d08




short sq_idx_Pistol_TurnL;
SCRIPT_SEQUENCE(seq_Pistol_TurnL, char_script_Human, "Pistol_TurnL", sq_idx_Pistol_TurnL) // FUNCTION: SHH 0x10b56900 // FUNCTION: SHH360 0x82e36d58

SCRIPT_SEQUENCE_INIT(seq_Pistol_TurnL) // FUNCTION: SHH 0x10b56950 // FUNCTION: SHH360 0x82e35950
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Knife_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_TurnL) // FUNCTION: SHH 0x10b56990 // FUNCTION: SHH360 0x82e35988
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b56a50 // FUNCTION: SHH360 0x82e34e58
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b56a70 // FUNCTION: SHH360 0x82e34e60


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b56aa0 // FUNCTION: SHH360 0x82e34e78


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b56ad0 // FUNCTION: SHH360 0x82e34e90
SCRIPT_SEQUENCE_TICK(seq_Pistol_TurnL, char_script_Human) // FUNCTION: SHH 0x10b56af0 // FUNCTION: SHH360 0x82e34e98

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_TurnL) // FUNCTION: SHH360 0x82e36dc0



short sq_idx_Pistol_TurnR;
SCRIPT_SEQUENCE(seq_Pistol_TurnR, char_script_Human, "Pistol_TurnR", sq_idx_Pistol_TurnR) // FUNCTION: SHH 0x10b56b20 // FUNCTION: SHH360 0x82e36e10

SCRIPT_SEQUENCE_INIT(seq_Pistol_TurnR) // FUNCTION: SHH 0x10b56b70 // FUNCTION: SHH360 0x82e35a60
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Knife_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_TurnR) // FUNCTION: SHH 0x10b56bb0 // FUNCTION: SHH360 0x82e35a98
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b56c70 // FUNCTION: SHH360 0x82e34ea0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b56c90 // FUNCTION: SHH360 0x82e34ea8


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b56cc0 // FUNCTION: SHH360 0x82e34ec0


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b56cf0 // FUNCTION: SHH360 0x82e34ed8
SCRIPT_SEQUENCE_TICK(seq_Pistol_TurnR, char_script_Human) // FUNCTION: SHH 0x10b56d10 // FUNCTION: SHH360 0x82e34ee0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_TurnR) // FUNCTION: SHH360 0x82e36e78









short sq_idx_Pistol_Whip;
SCRIPT_SEQUENCE(seq_Pistol_Whip, char_script_Human, "Pistol_Whip", sq_idx_Pistol_Whip) // FUNCTION: SHH 0x10b56d40 // FUNCTION: SHH360 0x82e36ec8

SCRIPT_SEQUENCE_INIT(seq_Pistol_Whip) // FUNCTION: SHH 0x10b56d90 // FUNCTION: SHH360 0x82e35b70
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_animName = "ALX_Pistol_Melee_Whip";





SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Whip) // FUNCTION: SHH 0x10b56dd0 // FUNCTION: SHH360 0x82e35ba8
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b57080 // FUNCTION: SHH360 0x82e34ee8
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b570a0 // FUNCTION: SHH360 0x82e34ef0


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.SetSqCat(7, false);
		c.IV.InMeleeSqCat = false;

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b570d0 // FUNCTION: SHH360 0x82e34f00
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(0, 12, -1), c.Anim_SetSpeed(0.55f, 0);) // FUNCTION: SHH 0x10b57110 // FUNCTION: SHH360 0x82e34f50

	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(13, 24, -1), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x10b57140 // FUNCTION: SHH360 0x82e34f68

	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(25, 34, -1), ) // FUNCTION: SHH 0x10b57170 // FUNCTION: SHH360 0x82e34f80
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b57190 // FUNCTION: SHH360 0x82e34f88

	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(36, 40, -1), ) // FUNCTION: SHH 0x10b571c0 // FUNCTION: SHH360 0x82e34f98
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(41, 41, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b571e0 // FUNCTION: SHH360 0x82e34fa0

	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Whip, char_script_Human, TFrameRangeCondition condition(42, 60, -1), ) // FUNCTION: SHH 0x10b57210 // FUNCTION: SHH360 0x82e34fb0
SCRIPT_SEQUENCE_TICK(seq_Pistol_Whip, char_script_Human) // FUNCTION: SHH 0x10b57230 // FUNCTION: SHH360 0x82e34fb8

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Whip) // FUNCTION: SHH360 0x82e36f30









short sq_idx_Pistol_Aim_OmniNav;
SCRIPT_SEQUENCE(seq_Pistol_Aim_OmniNav, char_script_Human, "Pistol_Aim_OmniNav", sq_idx_Pistol_Aim_OmniNav) // FUNCTION: SHH 0x10b57260 // FUNCTION: SHH360 0x82e36f80

SCRIPT_SEQUENCE_INIT(seq_Pistol_Aim_OmniNav) // FUNCTION: SHH 0x10b572b0 // FUNCTION: SHH360 0x82e35e30
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Pistol_StalkF, ALX_Pistol_StalkR, ALX_Pistol_StalkB, ALX_Pistol_StalkL, ALX_Pistol_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Aim_OmniNav) // FUNCTION: SHH 0x10b57300 // FUNCTION: SHH360 0x82e35e70
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_OmniNav, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b57380 // FUNCTION: SHH360 0x82e34fc0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_OmniNav, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b573a0 // FUNCTION: SHH360 0x82e34fc8
SCRIPT_SEQUENCE_TICK(seq_Pistol_Aim_OmniNav, char_script_Human) // FUNCTION: SHH 0x10b573c0 // FUNCTION: SHH360 0x82e34fd0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Aim_OmniNav) // FUNCTION: SHH360 0x82e36fe8

short sq_idx_Pistol_Idle_Hack;
SCRIPT_SEQUENCE(seq_Pistol_Idle_Hack, char_script_Human, "Pistol_Idle_Hack", sq_idx_Pistol_Idle_Hack) // FUNCTION: SHH 0x10b573f0 // FUNCTION: SHH360 0x82e37038
SCRIPT_SEQUENCE_INIT(seq_Pistol_Idle_Hack) // FUNCTION: SHH 0x10b57440 // FUNCTION: SHH360 0x82e35f18
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "ALX_Pistol_stalk_Idle";
SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Idle_Hack) // FUNCTION: SHH 0x10b57470 // FUNCTION: SHH360 0x82e35f40
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Hack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Idle_Hack, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b574f0 // FUNCTION: SHH 0x10b57510 // FUNCTION: SHH360 0x82e34fd8 // FUNCTION: SHH360 0x82e34fe0
SCRIPT_SEQUENCE_TICK(seq_Pistol_Idle_Hack, char_script_Human) // FUNCTION: SHH 0x10b57530 // FUNCTION: SHH360 0x82e34fe8
SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Idle_Hack) // FUNCTION: SHH360 0x82e370a0




short sq_idx_Pistol_Aim_TurnL;
SCRIPT_SEQUENCE(seq_Pistol_Aim_TurnL, char_script_Human, "Pistol_Aim_TurnL", sq_idx_Pistol_Aim_TurnL) // FUNCTION: SHH 0x10b57560 // FUNCTION: SHH360 0x82e370f0

SCRIPT_SEQUENCE_INIT(seq_Pistol_Aim_TurnL) // FUNCTION: SHH 0x10b575b0 // FUNCTION: SHH360 0x82e35fe8
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Pistol_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Aim_TurnL) // FUNCTION: SHH 0x10b575f0 // FUNCTION: SHH360 0x82e36020
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b576b0 // FUNCTION: SHH360 0x82e34ff0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Anim_Translate(false, false, false);

		c.Anim_Translate(false, false, true);) // FUNCTION: SHH 0x10b576d0 // FUNCTION: SHH360 0x82e34ff8
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Anim_Translate(true, false, false);

		c.Anim_Translate(true, false, true);) // FUNCTION: SHH 0x10b57710 // FUNCTION: SHH360 0x82e35048
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b57750 // FUNCTION: SHH360 0x82e35098
SCRIPT_SEQUENCE_TICK(seq_Pistol_Aim_TurnL, char_script_Human) // FUNCTION: SHH 0x10b57770 // FUNCTION: SHH360 0x82e350a0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Aim_TurnL) // FUNCTION: SHH360 0x82e37158



short sq_idx_Pistol_Aim_TurnR;
SCRIPT_SEQUENCE(seq_Pistol_Aim_TurnR, char_script_Human, "Pistol_Aim_TurnR", sq_idx_Pistol_Aim_TurnR) // FUNCTION: SHH 0x10b577a0 // FUNCTION: SHH360 0x82e371a8

SCRIPT_SEQUENCE_INIT(seq_Pistol_Aim_TurnR) // FUNCTION: SHH 0x10b577f0 // FUNCTION: SHH360 0x82e360f8
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Pistol_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Aim_TurnR) // FUNCTION: SHH 0x10b57830 // FUNCTION: SHH360 0x82e36130
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b578f0 // FUNCTION: SHH360 0x82e350a8
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Anim_Translate(false, false, false);

		c.Anim_Translate(false, false, true);) // FUNCTION: SHH 0x10b57910 // FUNCTION: SHH360 0x82e350b0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Anim_Translate(true, false, false);

		c.Anim_Translate(true, false, true);) // FUNCTION: SHH 0x10b57950 // FUNCTION: SHH360 0x82e35100
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Aim_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b57990 // FUNCTION: SHH360 0x82e35150
SCRIPT_SEQUENCE_TICK(seq_Pistol_Aim_TurnR, char_script_Human) // FUNCTION: SHH 0x10b579b0 // FUNCTION: SHH360 0x82e35158

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Aim_TurnR) // FUNCTION: SHH360 0x82e37210






short sq_idx_Pistol_Fire;
SCRIPT_SEQUENCE(seq_Pistol_Fire, char_script_Human, "Pistol_Fire", sq_idx_Pistol_Fire) // FUNCTION: SHH 0x10b579e0 // FUNCTION: SHH360 0x82e37260

SCRIPT_SEQUENCE_INIT(seq_Pistol_Fire) // FUNCTION: SHH 0x10b57a30 // FUNCTION: SHH360 0x82e36208
	m_defaultCategory.Set(_sqcat_recoil);


	m_animName = "ALX_Pistol_Fire_Light";
	m_style = 1;
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Fire) // FUNCTION: SHH 0x10b57a70 // FUNCTION: SHH360 0x82e36238
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Fire, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b57b10 // FUNCTION: SHH360 0x82e35160
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Fire, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Pistol_Fire_Light", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b57b30 // FUNCTION: SHH360 0x82e35168


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Fire, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b57b70 // FUNCTION: SHH360 0x82e35198
SCRIPT_SEQUENCE_TICK(seq_Pistol_Fire, char_script_Human) // FUNCTION: SHH 0x10b57b90 // FUNCTION: SHH360 0x82e351a0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Fire) // FUNCTION: SHH360 0x82e372c8









short sq_idx_Pistol_Equip;
SCRIPT_SEQUENCE(seq_Pistol_Equip, char_script_Human, "Pistol_Equip", sq_idx_Pistol_Equip) // FUNCTION: SHH 0x10b57bc0 // FUNCTION: SHH360 0x82e37318

SCRIPT_SEQUENCE_INIT(seq_Pistol_Equip) // FUNCTION: SHH 0x10b57c10 // FUNCTION: SHH360 0x82e362f8
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Pistol_Draw";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Equip) // FUNCTION: SHH 0x10b57c50 // FUNCTION: SHH360 0x82e36320
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Equip, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Equip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Equip, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Equip, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Item_EquipSelected(false);) // FUNCTION: SHH 0x10b57d90 // FUNCTION: SHH 0x10b57db0 // FUNCTION: SHH 0x10b57dd0 // FUNCTION: SHH 0x10b57df0 // FUNCTION: SHH360 0x82e351a8 // FUNCTION: SHH360 0x82e351b0 // FUNCTION: SHH360 0x82e351c0 // FUNCTION: SHH360 0x82e351c8
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Equip, char_script_Human, TFrameRangeCondition condition(2, 5, -1), ) // FUNCTION: SHH 0x10b57e10 // FUNCTION: SHH360 0x82e351d8
SCRIPT_SEQUENCE_TICK(seq_Pistol_Equip, char_script_Human) // FUNCTION: SHH 0x10b57e30 // FUNCTION: SHH360 0x82e351e0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Equip) // FUNCTION: SHH360 0x82e37380



short sq_idx_Pistol_Pack;
SCRIPT_SEQUENCE(seq_Pistol_Pack, char_script_Human, "Pistol_Pack", sq_idx_Pistol_Pack) // FUNCTION: SHH 0x10b57e60 // FUNCTION: SHH360 0x82e373d0

SCRIPT_SEQUENCE_INIT(seq_Pistol_Pack) // FUNCTION: SHH 0x10b57eb0 // FUNCTION: SHH360 0x82e36458
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Pistol_Stow";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Pack) // FUNCTION: SHH 0x10b57ef0 // FUNCTION: SHH360 0x82e36480
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Pack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Pistol_Pack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IV.PackTweenOut = true; c.bSawMotorIsOn = false; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b57f90 // FUNCTION: SHH 0x10b57fb0 // FUNCTION: SHH360 0x82e351e8 // FUNCTION: SHH360 0x82e351f0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Pack, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b57ff0 // FUNCTION: SHH360 0x82e35210
SCRIPT_SEQUENCE_TICK(seq_Pistol_Pack, char_script_Human) // FUNCTION: SHH 0x10b58010 // FUNCTION: SHH360 0x82e35218

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Pack) // FUNCTION: SHH360 0x82e37438



short sq_idx_Pistol_Reload_3rd;
SCRIPT_SEQUENCE(seq_Pistol_Reload_3rd, char_script_Human, "Pistol_Reload_3rd", sq_idx_Pistol_Reload_3rd) // FUNCTION: SHH 0x10b58040 // FUNCTION: SHH360 0x82e37488

SCRIPT_SEQUENCE_INIT(seq_Pistol_Reload_3rd) // FUNCTION: SHH 0x10b58090 // FUNCTION: SHH360 0x82e36548
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "ALX_Pistol_Idle_Reload";
	m_speed = 1.0f;
	m_boneGroup = 1;


SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Reload_3rd) // FUNCTION: SHH 0x10b580d0 // FUNCTION: SHH360 0x82e366c0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_3rd, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b58230 // FUNCTION: SHH360 0x82e35220
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_3rd, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.TwoHandWeaponIK_Enable(false);

		c.Inventory_PlayAnimation("pistol_stalk_idle_reload", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b58250 // FUNCTION: SHH360 0x82e35228
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_3rd, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 6) { c.TwoHandWeaponIK_Enable(true); }) // FUNCTION: SHH 0x10b582a0 // FUNCTION: SHH360 0x82e365a0



	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_3rd, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10b58340 // FUNCTION: SHH360 0x82e35288
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_3rd, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Weapon_ReloadAmmo(false);) // FUNCTION: SHH 0x10b58360 // FUNCTION: SHH360 0x82e35290


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_3rd, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b58390 // FUNCTION: SHH360 0x82e352a8
SCRIPT_SEQUENCE_TICK(seq_Pistol_Reload_3rd, char_script_Human) // FUNCTION: SHH 0x10b583b0 // FUNCTION: SHH360 0x82e352b0

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Reload_3rd) // FUNCTION: SHH360 0x82e374f0




short sq_idx_Pistol_Reload_1st;
SCRIPT_SEQUENCE(seq_Pistol_Reload_1st, char_script_Human, "Pistol_Reload_1st", sq_idx_Pistol_Reload_1st) // FUNCTION: SHH 0x10b583e0 // FUNCTION: SHH360 0x82e37540

SCRIPT_SEQUENCE_INIT(seq_Pistol_Reload_1st) // FUNCTION: SHH 0x10b58430 // FUNCTION: SHH360 0x82e36578
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Pistol_Stalk_Idle_Reload";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Pistol_Reload_1st) // FUNCTION: SHH 0x10b58470 // FUNCTION: SHH360 0x82e36818
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_1st, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b585d0 // FUNCTION: SHH360 0x82e352b8
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_1st, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.TwoHandWeaponIK_Enable(false);

		c.Inventory_PlayAnimation("pistol_stalk_idle_reload", c.IV.Current_PickupID, 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b585f0 // FUNCTION: SHH360 0x82e352c0
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_1st, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 6) { c.TwoHandWeaponIK_Enable(true); }) // FUNCTION: SHH 0x10b58640 // FUNCTION: SHH360 0x82e36630



	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_1st, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10b586e0 // FUNCTION: SHH360 0x82e35320
	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_1st, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Weapon_ReloadAmmo(false);) // FUNCTION: SHH 0x10b58700 // FUNCTION: SHH360 0x82e35328


	SCRIPT_SEQUENCE_EVENT(seq_Pistol_Reload_1st, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b58730 // FUNCTION: SHH360 0x82e35340
SCRIPT_SEQUENCE_TICK(seq_Pistol_Reload_1st, char_script_Human) // FUNCTION: SHH 0x10b58750 // FUNCTION: SHH360 0x82e35348

SCRIPT_SEQUENCE_INSTANCE(seq_Pistol_Reload_1st) // FUNCTION: SHH360 0x82e375a8

// FUNCTION: SHH360 0x831d7e20 static ??__Eseq_Pistol_Idle_inst@seq_Pistol_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7e98 static ??__Eseq_Pistol_Idle_Look_inst@seq_Pistol_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7f10 static ??__Eseq_Pistol_Idle_ToStalk_inst@seq_Pistol_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d7f88 static ??__Eseq_Pistol_Idle_FromStalk_inst@seq_Pistol_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8000 static ??__Eseq_Pistol_OmniNavF_inst@seq_Pistol_OmniNavF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8078 static ??__Eseq_Pistol_OmniNavB_inst@seq_Pistol_OmniNavB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d80f0 static ??__Eseq_Pistol_TurnL_inst@seq_Pistol_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8168 static ??__Eseq_Pistol_TurnR_inst@seq_Pistol_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d81e0 static ??__Eseq_Pistol_Whip_inst@seq_Pistol_Whip_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8258 static ??__Eseq_Pistol_Aim_OmniNav_inst@seq_Pistol_Aim_OmniNav_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d82d0 static ??__Eseq_Pistol_Idle_Hack_inst@seq_Pistol_Idle_Hack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8348 static ??__Eseq_Pistol_Aim_TurnL_inst@seq_Pistol_Aim_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d83c0 static ??__Eseq_Pistol_Aim_TurnR_inst@seq_Pistol_Aim_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8438 static ??__Eseq_Pistol_Fire_inst@seq_Pistol_Fire_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d84b0 static ??__Eseq_Pistol_Equip_inst@seq_Pistol_Equip_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8528 static ??__Eseq_Pistol_Pack_inst@seq_Pistol_Pack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d85a0 static ??__Eseq_Pistol_Reload_3rd_inst@seq_Pistol_Reload_3rd_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d8618 static ??__Eseq_Pistol_Reload_1st_inst@seq_Pistol_Reload_1st_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330abe0 static ??__Fseq_Pistol_Idle_inst@seq_Pistol_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ac38 static ??__Fseq_Pistol_Idle_Look_inst@seq_Pistol_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ac90 static ??__Fseq_Pistol_Idle_ToStalk_inst@seq_Pistol_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ace8 static ??__Fseq_Pistol_Idle_FromStalk_inst@seq_Pistol_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ad40 static ??__Fseq_Pistol_OmniNavF_inst@seq_Pistol_OmniNavF_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ad98 static ??__Fseq_Pistol_OmniNavB_inst@seq_Pistol_OmniNavB_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330adf0 static ??__Fseq_Pistol_TurnL_inst@seq_Pistol_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330ae48 static ??__Fseq_Pistol_TurnR_inst@seq_Pistol_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330aea0 static ??__Fseq_Pistol_Whip_inst@seq_Pistol_Whip_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330aef8 static ??__Fseq_Pistol_Aim_OmniNav_inst@seq_Pistol_Aim_OmniNav_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330af50 static ??__Fseq_Pistol_Idle_Hack_inst@seq_Pistol_Idle_Hack_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330afa8 static ??__Fseq_Pistol_Aim_TurnL_inst@seq_Pistol_Aim_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b000 static ??__Fseq_Pistol_Aim_TurnR_inst@seq_Pistol_Aim_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b058 static ??__Fseq_Pistol_Fire_inst@seq_Pistol_Fire_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b0b0 static ??__Fseq_Pistol_Equip_inst@seq_Pistol_Equip_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b108 static ??__Fseq_Pistol_Pack_inst@seq_Pistol_Pack_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b160 static ??__Fseq_Pistol_Reload_3rd_inst@seq_Pistol_Reload_3rd_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330b1b8 static ??__Fseq_Pistol_Reload_1st_inst@seq_Pistol_Reload_1st_namespace@@YAXXZ
