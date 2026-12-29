// SHV_Human_SeqKnife.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"



















short sq_idx_Knife_Idle;
SCRIPT_SEQUENCE(seq_Knife_Idle, char_script_Human, "Knife_Idle", sq_idx_Knife_Idle) // FUNCTION: SHH 0x10b34da0 // FUNCTION: SHH360 0x82e24578

SCRIPT_SEQUENCE_INIT(seq_Knife_Idle) // FUNCTION: SHH 0x10b34df0 // FUNCTION: SHH360 0x82e1e750
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Idle) // FUNCTION: SHH 0x10b34e20 // FUNCTION: SHH360 0x82e1e778
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b34ea0 // FUNCTION: SHH360 0x82e1b538
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b34ec0 // FUNCTION: SHH360 0x82e1b540
SCRIPT_SEQUENCE_TICK(seq_Knife_Idle, char_script_Human) // FUNCTION: SHH 0x10b34ee0 // FUNCTION: SHH360 0x82e1b548

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Idle) // FUNCTION: SHH360 0x82e22cb8



short sq_idx_Knife_Idle_Look;
SCRIPT_SEQUENCE(seq_Knife_Idle_Look, char_script_Human, "Knife_Idle_Look", sq_idx_Knife_Idle_Look) // FUNCTION: SHH 0x10b34f10 // FUNCTION: SHH360 0x82e22d08

SCRIPT_SEQUENCE_INIT(seq_Knife_Idle_Look) // FUNCTION: SHH 0x10b34f60 // FUNCTION: SHH360 0x82e1e820
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "ALX_Knife_Look";

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Idle_Look) // FUNCTION: SHH 0x10b34f90 // FUNCTION: SHH360 0x82e1e840
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b35070 // FUNCTION: SHH 0x10b35090 // FUNCTION: SHH 0x10b350f0 // FUNCTION: SHH 0x10b35110 // FUNCTION: SHH360 0x82e1b550 // FUNCTION: SHH360 0x82e1b558 // FUNCTION: SHH360 0x82e1b5d0 // FUNCTION: SHH360 0x82e1b5e0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b35140 // FUNCTION: SHH360 0x82e1b5f8
SCRIPT_SEQUENCE_TICK(seq_Knife_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b35160 // FUNCTION: SHH360 0x82e1b600

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Idle_Look) // FUNCTION: SHH360 0x82e22d70




short sq_idx_Knife_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Knife_Idle_ToStalk, char_script_Human, "Knife_Idle_ToStalk", sq_idx_Knife_Idle_ToStalk) // FUNCTION: SHH 0x10b35190 // FUNCTION: SHH360 0x82e22dc0

SCRIPT_SEQUENCE_INIT(seq_Knife_Idle_ToStalk) // FUNCTION: SHH 0x10b351e0 // FUNCTION: SHH360 0x82e1e930
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Knife_IdleToStalk";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Idle_ToStalk) // FUNCTION: SHH 0x10b35220 // FUNCTION: SHH360 0x82e1e958
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b35300 // FUNCTION: SHH 0x10b35320 // FUNCTION: SHH 0x10b35340 // FUNCTION: SHH 0x10b35360 // FUNCTION: SHH360 0x82e1b608 // FUNCTION: SHH360 0x82e1b610 // FUNCTION: SHH360 0x82e1b620 // FUNCTION: SHH360 0x82e1b630
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b353a0 // FUNCTION: SHH360 0x82e1b678
SCRIPT_SEQUENCE_TICK(seq_Knife_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b35400 // FUNCTION: SHH360 0x82e1b6e8

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Idle_ToStalk) // FUNCTION: SHH360 0x82e22e28



short sq_idx_Knife_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Knife_Idle_FromStalk, char_script_Human, "Knife_Idle_FromStalk", sq_idx_Knife_Idle_FromStalk) // FUNCTION: SHH 0x10b35430 // FUNCTION: SHH360 0x82e22e78

SCRIPT_SEQUENCE_INIT(seq_Knife_Idle_FromStalk) // FUNCTION: SHH 0x10b35480 // FUNCTION: SHH360 0x82e1ea48
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Knife_StalkToIdle";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Idle_FromStalk) // FUNCTION: SHH 0x10b354c0 // FUNCTION: SHH360 0x82e1ea70
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b355a0 // FUNCTION: SHH 0x10b355c0 // FUNCTION: SHH 0x10b355e0 // FUNCTION: SHH 0x10b35600 // FUNCTION: SHH360 0x82e1b6f0 // FUNCTION: SHH360 0x82e1b6f8 // FUNCTION: SHH360 0x82e1b708 // FUNCTION: SHH360 0x82e1b718
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b35630 // FUNCTION: SHH360 0x82e1b730
SCRIPT_SEQUENCE_TICK(seq_Knife_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b35650 // FUNCTION: SHH360 0x82e1b738

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Idle_FromStalk) // FUNCTION: SHH360 0x82e22ee0




short sq_idx_Knife_OmniNavF;
SCRIPT_SEQUENCE(seq_Knife_OmniNavF, char_script_Human, "Knife_OmniNavF", sq_idx_Knife_OmniNavF) // FUNCTION: SHH 0x10b35680 // FUNCTION: SHH360 0x82e22f30

SCRIPT_SEQUENCE_INIT(seq_Knife_OmniNavF) // FUNCTION: SHH 0x10b356d0 // FUNCTION: SHH360 0x82e1eb60
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Knife_WalkF, ALX_Knife_WalkFR, ALX_Knife_WalkB, ALX_Knife_WalkFL, ALX_Knife_Idle, \t\t\t\t\t\t\t\t\tALX_Knife_RunF_v2, ALX_Knife_RunFR_v2, ALX_Knife_RunB, ALX_Knife_RunFL_v2, ALX_Knife_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Knife_OmniNavF) // FUNCTION: SHH 0x10b35720 // FUNCTION: SHH360 0x82e1eba0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_OmniNavF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b357a0 // FUNCTION: SHH360 0x82e1b740
	SCRIPT_SEQUENCE_EVENT(seq_Knife_OmniNavF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b357c0 // FUNCTION: SHH360 0x82e1b748
SCRIPT_SEQUENCE_TICK(seq_Knife_OmniNavF, char_script_Human) // FUNCTION: SHH 0x10b357e0 // FUNCTION: SHH360 0x82e1b750
	c.PlayBreathingSounds();

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_OmniNavF) // FUNCTION: SHH360 0x82e22f98



short sq_idx_Knife_OmniNavB;
SCRIPT_SEQUENCE(seq_Knife_OmniNavB, char_script_Human, "Knife_OmniNavB", sq_idx_Knife_OmniNavB) // FUNCTION: SHH 0x10b35810 // FUNCTION: SHH360 0x82e22fe8

SCRIPT_SEQUENCE_INIT(seq_Knife_OmniNavB) // FUNCTION: SHH 0x10b35860 // FUNCTION: SHH360 0x82e1ec48
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Knife_WalkF, ALX_Knife_WalkBR, ALX_Knife_WalkB, ALX_Knife_WalkBL, ALX_Knife_Idle, \t\t\t\t\t\t\t\t\tALX_Knife_RunF_v2, ALX_Knife_RunBR, ALX_Knife_RunB, ALX_Knife_RunBL, ALX_Knife_Idle";
	m_style = 12;



SCRIPT_SEQUENCE_EVENTS(seq_Knife_OmniNavB) // FUNCTION: SHH 0x10b358b0 // FUNCTION: SHH360 0x82e1ec88
	SCRIPT_SEQUENCE_EVENT(seq_Knife_OmniNavB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b35930 // FUNCTION: SHH360 0x82e1b788
	SCRIPT_SEQUENCE_EVENT(seq_Knife_OmniNavB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b35950 // FUNCTION: SHH360 0x82e1b790
SCRIPT_SEQUENCE_TICK(seq_Knife_OmniNavB, char_script_Human) // FUNCTION: SHH 0x10b35970 // FUNCTION: SHH360 0x82e1b798

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_OmniNavB) // FUNCTION: SHH360 0x82e23050




short sq_idx_Knife_TurnL;
SCRIPT_SEQUENCE(seq_Knife_TurnL, char_script_Human, "Knife_TurnL", sq_idx_Knife_TurnL) // FUNCTION: SHH 0x10b359a0 // FUNCTION: SHH360 0x82e230a0

SCRIPT_SEQUENCE_INIT(seq_Knife_TurnL) // FUNCTION: SHH 0x10b359f0 // FUNCTION: SHH360 0x82e1ed30
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Knife_TurnL) // FUNCTION: SHH 0x10b35a30 // FUNCTION: SHH360 0x82e1ed68
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b35af0 // FUNCTION: SHH360 0x82e1b7a0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b35b10 // FUNCTION: SHH360 0x82e1b7a8


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b35b40 // FUNCTION: SHH360 0x82e1b7c0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b35b70 // FUNCTION: SHH360 0x82e1b7d8
SCRIPT_SEQUENCE_TICK(seq_Knife_TurnL, char_script_Human) // FUNCTION: SHH 0x10b35b90 // FUNCTION: SHH360 0x82e1b7e0

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_TurnL) // FUNCTION: SHH360 0x82e23108



short sq_idx_Knife_TurnR;
SCRIPT_SEQUENCE(seq_Knife_TurnR, char_script_Human, "Knife_TurnR", sq_idx_Knife_TurnR) // FUNCTION: SHH 0x10b35bc0 // FUNCTION: SHH360 0x82e23158

SCRIPT_SEQUENCE_INIT(seq_Knife_TurnR) // FUNCTION: SHH 0x10b35c10 // FUNCTION: SHH360 0x82e1ee40
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Knife_TurnR) // FUNCTION: SHH 0x10b35c50 // FUNCTION: SHH360 0x82e1ee78
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b35d10 // FUNCTION: SHH360 0x82e1b7e8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b35d30 // FUNCTION: SHH360 0x82e1b7f0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b35d60 // FUNCTION: SHH360 0x82e1b808


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b35d90 // FUNCTION: SHH360 0x82e1b820
SCRIPT_SEQUENCE_TICK(seq_Knife_TurnR, char_script_Human) // FUNCTION: SHH 0x10b35db0 // FUNCTION: SHH360 0x82e1b828

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_TurnR) // FUNCTION: SHH360 0x82e231c0




short sq_idx_Knife_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Knife_Omni_Stalk, char_script_Human, "Knife_Omni_Stalk", sq_idx_Knife_Omni_Stalk) // FUNCTION: SHH 0x10b35de0 // FUNCTION: SHH360 0x82e23210

SCRIPT_SEQUENCE_INIT(seq_Knife_Omni_Stalk) // FUNCTION: SHH 0x10b35e30 // FUNCTION: SHH360 0x82e1ef50
	m_defaultCategory.Set(_sqcat_stalk);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ALX_Knife_StalkF, ALX_Knife_StalkR, ALX_Knife_StalkB, ALX_Knife_StalkL, ALX_Knife_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Omni_Stalk) // FUNCTION: SHH 0x10b35e70 // FUNCTION: SHH360 0x82e1ef80
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Omni_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b35ef0 // FUNCTION: SHH360 0x82e1b830
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Omni_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b35f10 // FUNCTION: SHH360 0x82e1b838
SCRIPT_SEQUENCE_TICK(seq_Knife_Omni_Stalk, char_script_Human) // FUNCTION: SHH 0x10b35f30 // FUNCTION: SHH360 0x82e1b840

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Omni_Stalk) // FUNCTION: SHH360 0x82e23278




short sq_idx_Knife_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_Knife_TurnL_Stalk, char_script_Human, "Knife_TurnL_Stalk", sq_idx_Knife_TurnL_Stalk) // FUNCTION: SHH 0x10b35f60 // FUNCTION: SHH360 0x82e232c8

SCRIPT_SEQUENCE_INIT(seq_Knife_TurnL_Stalk) // FUNCTION: SHH 0x10b35fb0 // FUNCTION: SHH360 0x82e1f028
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Knife_TurnL_Stalk) // FUNCTION: SHH 0x10b35ff0 // FUNCTION: SHH360 0x82e1f060
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b360b0 // FUNCTION: SHH360 0x82e1b848
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b360d0 // FUNCTION: SHH360 0x82e1b850


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b36100 // FUNCTION: SHH360 0x82e1b868


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnL_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b36130 // FUNCTION: SHH360 0x82e1b880
SCRIPT_SEQUENCE_TICK(seq_Knife_TurnL_Stalk, char_script_Human) // FUNCTION: SHH 0x10b36150 // FUNCTION: SHH360 0x82e1b888

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_TurnL_Stalk) // FUNCTION: SHH360 0x82e23330



short sq_idx_Knife_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_Knife_TurnR_Stalk, char_script_Human, "Knife_TurnR_Stalk", sq_idx_Knife_TurnR_Stalk) // FUNCTION: SHH 0x10b36180 // FUNCTION: SHH360 0x82e23380

SCRIPT_SEQUENCE_INIT(seq_Knife_TurnR_Stalk) // FUNCTION: SHH 0x10b361d0 // FUNCTION: SHH360 0x82e1f138
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "ALX_Knife_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Knife_TurnR_Stalk) // FUNCTION: SHH 0x10b36210 // FUNCTION: SHH360 0x82e1f170
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b362d0 // FUNCTION: SHH360 0x82e1b890
	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b362f0 // FUNCTION: SHH360 0x82e1b898


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b36320 // FUNCTION: SHH360 0x82e1b8b0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_TurnR_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b36350 // FUNCTION: SHH360 0x82e1b8c8
SCRIPT_SEQUENCE_TICK(seq_Knife_TurnR_Stalk, char_script_Human) // FUNCTION: SHH 0x10b36370 // FUNCTION: SHH360 0x82e1b8d0

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_TurnR_Stalk) // FUNCTION: SHH360 0x82e233e8









short sq_idx_Knife_Equip;
SCRIPT_SEQUENCE(seq_Knife_Equip, char_script_Human, "Knife_Equip", sq_idx_Knife_Equip) // FUNCTION: SHH 0x10b363a0 // FUNCTION: SHH360 0x82e23438

SCRIPT_SEQUENCE_INIT(seq_Knife_Equip) // FUNCTION: SHH 0x10b363f0 // FUNCTION: SHH360 0x82e1f248
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "ALX_Knife_Draw";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Equip) // FUNCTION: SHH 0x10b36430 // FUNCTION: SHH360 0x82e1f270
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Equip, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Knife_Equip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_Knife_Equip, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Knife_Equip, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Item_EquipSelected(false);) // FUNCTION: SHH 0x10b36570 // FUNCTION: SHH 0x10b36590 // FUNCTION: SHH 0x10b365b0 // FUNCTION: SHH 0x10b365d0 // FUNCTION: SHH360 0x82e1b8d8 // FUNCTION: SHH360 0x82e1b8e0 // FUNCTION: SHH360 0x82e1b8f0 // FUNCTION: SHH360 0x82e1b8f8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Equip, char_script_Human, TFrameRangeCondition condition(2, 5, -1), ) // FUNCTION: SHH 0x10b365f0 // FUNCTION: SHH360 0x82e1b908
SCRIPT_SEQUENCE_TICK(seq_Knife_Equip, char_script_Human) // FUNCTION: SHH 0x10b36610 // FUNCTION: SHH360 0x82e1b910

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Equip) // FUNCTION: SHH360 0x82e234a0



short sq_idx_Knife_Pack;
SCRIPT_SEQUENCE(seq_Knife_Pack, char_script_Human, "Knife_Pack", sq_idx_Knife_Pack) // FUNCTION: SHH 0x10b36640 // FUNCTION: SHH360 0x82e234f0

SCRIPT_SEQUENCE_INIT(seq_Knife_Pack) // FUNCTION: SHH 0x10b36690 // FUNCTION: SHH360 0x82e1f3a8
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "ALX_Knife_Stow";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_Pack) // FUNCTION: SHH 0x10b366d0 // FUNCTION: SHH360 0x82e1f3d0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Pack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Knife_Pack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IV.PackTweenOut = true; c.bSawMotorIsOn = false; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b36770 // FUNCTION: SHH 0x10b36790 // FUNCTION: SHH360 0x82e1b918 // FUNCTION: SHH360 0x82e1b920
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Pack, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b367d0 // FUNCTION: SHH360 0x82e1b940
SCRIPT_SEQUENCE_TICK(seq_Knife_Pack, char_script_Human) // FUNCTION: SHH 0x10b367f0 // FUNCTION: SHH360 0x82e1b948

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Pack) // FUNCTION: SHH360 0x82e23558









short sq_idx_Knife_Ground_Slash;
SCRIPT_SEQUENCE(seq_Knife_Ground_Slash, char_script_Human, "Knife_Ground_Slash", sq_idx_Knife_Ground_Slash) // FUNCTION: SHH 0x10b36820 // FUNCTION: SHH360 0x82e235a8

SCRIPT_SEQUENCE_INIT(seq_Knife_Ground_Slash) // FUNCTION: SHH 0x10b36870 // FUNCTION: SHH360 0x82e1f498
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ground_Slash";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Ground_Slash) // FUNCTION: SHH 0x10b368d0 // FUNCTION: SHH360 0x82e1f4e8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b36b80 // FUNCTION: SHH360 0x82e1b950
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b36ba0 // FUNCTION: SHH360 0x82e1b958


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b36bd0 // FUNCTION: SHH360 0x82e1b968


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x10b36c00 // FUNCTION: SHH360 0x82e1b978

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(9, 9, 0), ) // FUNCTION: SHH 0x10b36c20 // FUNCTION: SHH360 0x82e1b980
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(10, 13, -1), ) // FUNCTION: SHH 0x10b36c40 // FUNCTION: SHH360 0x82e1b988
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(14, 14, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b36c60 // FUNCTION: SHH360 0x82e1b990


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(15, 17, -1), ) // FUNCTION: SHH 0x10b36c90 // FUNCTION: SHH360 0x82e1b9a0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(18, 18, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b36cb0 // FUNCTION: SHH360 0x82e1b9a8


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash, char_script_Human, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x10b36ce0 // FUNCTION: SHH360 0x82e1b9b8
SCRIPT_SEQUENCE_TICK(seq_Knife_Ground_Slash, char_script_Human) // FUNCTION: SHH 0x10b36d00 // FUNCTION: SHH360 0x82e1b9c0

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Ground_Slash) // FUNCTION: SHH360 0x82e23610



short sq_idx_Knife_Ground_Slash_Heavy;
SCRIPT_SEQUENCE(seq_Knife_Ground_Slash_Heavy, char_script_Human, "Knife_Ground_Slash_Heavy", sq_idx_Knife_Ground_Slash_Heavy) // FUNCTION: SHH 0x10b36d30 // FUNCTION: SHH360 0x82e23660

SCRIPT_SEQUENCE_INIT(seq_Knife_Ground_Slash_Heavy) // FUNCTION: SHH 0x10b36d80 // FUNCTION: SHH360 0x82e1f768
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ground_Slash";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Ground_Slash_Heavy) // FUNCTION: SHH 0x10b36de0 // FUNCTION: SHH360 0x82e1f7b8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash_Heavy, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b36ee0 // FUNCTION: SHH360 0x82e1b9c8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearLabel();

		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b36f00 // FUNCTION: SHH360 0x82e1b9d0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearLabel();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b36f30 // FUNCTION: SHH360 0x82e1ba10
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash_Heavy, char_script_Human, TFrameRangeCondition condition(0, 9, 15), c.Melee_ChargeUpAttack("Charged_Knife_Ground_Heavy", 3, 10, 35, 0.075f, 1.0f, 0.1f);) // FUNCTION: SHH 0x10b36f60 // FUNCTION: SHH360 0x82e1ba50


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ground_Slash_Heavy, char_script_Human, TFrameRangeCondition condition(10, -1, -1), c.Melee_ChargeUpAttack("Charged_Knife_Ground_Heavy", 3, 10, 35, 0.075f, 1.0f, 0.1f); const int iAnimTick = c.Anim_GetTick(0); switch (iAnimTick) { case 10: if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 14: c.Inventory_EnableOffensive(true, false); break; case 18: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b36fb0 // FUNCTION: SHH360 0x82e1ba88









SCRIPT_SEQUENCE_TICK(seq_Knife_Ground_Slash_Heavy, char_script_Human) // FUNCTION: SHH 0x10b37060 // FUNCTION: SHH360 0x82e1bb88
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Ground_Slash_Heavy) // FUNCTION: SHH360 0x82e236c8




short sq_idx_Knife_Tail_Slash;
SCRIPT_SEQUENCE(seq_Knife_Tail_Slash, char_script_Human, "Knife_Tail_Slash", sq_idx_Knife_Tail_Slash) // FUNCTION: SHH 0x10b370f0 // FUNCTION: SHH360 0x82e23718

SCRIPT_SEQUENCE_INIT(seq_Knife_Tail_Slash) // FUNCTION: SHH 0x10b37140 // FUNCTION: SHH360 0x82e1f8e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ground_Slash";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Tail_Slash) // FUNCTION: SHH 0x10b371a0 // FUNCTION: SHH360 0x82e1f930
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b37450 // FUNCTION: SHH360 0x82e1bc38
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b37470 // FUNCTION: SHH360 0x82e1bc40


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b374a0 // FUNCTION: SHH360 0x82e1bc50


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x10b374d0 // FUNCTION: SHH360 0x82e1bc60
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(9, 9, 0), if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b374f0 // FUNCTION: SHH360 0x82e1bc68

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(10, 13, -1), ) // FUNCTION: SHH 0x10b37530 // FUNCTION: SHH360 0x82e1bcc8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(14, 14, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b37550 // FUNCTION: SHH360 0x82e1bcd0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(15, 17, -1), ) // FUNCTION: SHH 0x10b37580 // FUNCTION: SHH360 0x82e1bce0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(18, 18, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b375a0 // FUNCTION: SHH360 0x82e1bce8


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash, char_script_Human, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x10b375d0 // FUNCTION: SHH360 0x82e1bcf8
SCRIPT_SEQUENCE_TICK(seq_Knife_Tail_Slash, char_script_Human) // FUNCTION: SHH 0x10b375f0 // FUNCTION: SHH360 0x82e1bd00

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Tail_Slash) // FUNCTION: SHH360 0x82e23780



short sq_idx_Knife_Tail_Slash_Heavy;
SCRIPT_SEQUENCE(seq_Knife_Tail_Slash_Heavy, char_script_Human, "Knife_Tail_Slash_Heavy", sq_idx_Knife_Tail_Slash_Heavy) // FUNCTION: SHH 0x10b37620 // FUNCTION: SHH360 0x82e237d0

SCRIPT_SEQUENCE_INIT(seq_Knife_Tail_Slash_Heavy) // FUNCTION: SHH 0x10b37670 // FUNCTION: SHH360 0x82e1fbb0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ground_Slash";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Tail_Slash_Heavy) // FUNCTION: SHH 0x10b376d0 // FUNCTION: SHH360 0x82e1fc00
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash_Heavy, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b377d0 // FUNCTION: SHH360 0x82e1bd08
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearLabel();

		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b377f0 // FUNCTION: SHH360 0x82e1bd10
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearLabel();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b37820 // FUNCTION: SHH360 0x82e1bd50
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash_Heavy, char_script_Human, TFrameRangeCondition condition(0, 9, 15), c.Melee_ChargeUpAttack("Charged_Knife_Tail_Heavy", 3, 10, 35, 0.075f, 1.0f, 0.1f);) // FUNCTION: SHH 0x10b37850 // FUNCTION: SHH360 0x82e1bd90


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Tail_Slash_Heavy, char_script_Human, TFrameRangeCondition condition(10, -1, -1), c.Melee_ChargeUpAttack("Charged_Knife_Tail_Heavy", 3, 10, 35, 0.075f, 1.0f, 0.1f); const int iAnimTick = c.Anim_GetTick(0); switch (iAnimTick) { case 10: if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 14: c.Inventory_EnableOffensive(true, false); break; case 18: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b378a0 // FUNCTION: SHH360 0x82e1bdc8









SCRIPT_SEQUENCE_TICK(seq_Knife_Tail_Slash_Heavy, char_script_Human) // FUNCTION: SHH 0x10b37950 // FUNCTION: SHH360 0x82e1bec8
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Tail_Slash_Heavy) // FUNCTION: SHH360 0x82e23838






short sq_idx_Knife_GroundStomp;
SCRIPT_SEQUENCE(seq_Knife_GroundStomp, char_script_Human, "Knife_GroundStomp", sq_idx_Knife_GroundStomp) // FUNCTION: SHH 0x10b379e0 // FUNCTION: SHH360 0x82e23888

SCRIPT_SEQUENCE_INIT(seq_Knife_GroundStomp) // FUNCTION: SHH 0x10b37a30 // FUNCTION: SHH360 0x82e1fd28
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_knife_groundstomp";


SCRIPT_SEQUENCE_EVENTS(seq_Knife_GroundStomp) // FUNCTION: SHH 0x10b37a70 // FUNCTION: SHH360 0x82e1fd60
	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b37d20 // FUNCTION: SHH360 0x82e1bf78
	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f);) // FUNCTION: SHH 0x10b37d40 // FUNCTION: SHH360 0x82e1bf80


	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b37d90 // FUNCTION: SHH360 0x82e1bfd0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10b37dc0 // FUNCTION: SHH360 0x82e1bfe0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(11, 11, 0), if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b37de0 // FUNCTION: SHH360 0x82e1bfe8

	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(12, 22, -1), ) // FUNCTION: SHH 0x10b37e20 // FUNCTION: SHH360 0x82e1c048
	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(23, 23, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.3f, 1.3f);) // FUNCTION: SHH 0x10b37e40 // FUNCTION: SHH360 0x82e1c050


	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(24, 25, -1), ) // FUNCTION: SHH 0x10b37e90 // FUNCTION: SHH360 0x82e1c0a0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f);) // FUNCTION: SHH 0x10b37eb0 // FUNCTION: SHH360 0x82e1c0a8


	SCRIPT_SEQUENCE_EVENT(seq_Knife_GroundStomp, char_script_Human, TFrameRangeCondition condition(27, -1, -1), ) // FUNCTION: SHH 0x10b37f00 // FUNCTION: SHH360 0x82e1c0f8
SCRIPT_SEQUENCE_TICK(seq_Knife_GroundStomp, char_script_Human) // FUNCTION: SHH 0x10b37f20 // FUNCTION: SHH360 0x82e1c100

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_GroundStomp) // FUNCTION: SHH360 0x82e238f0






short sq_idx_Knife_Opener;
SCRIPT_SEQUENCE(seq_Knife_Opener, char_script_Human, "Knife_Opener", sq_idx_Knife_Opener) // FUNCTION: SHH 0x10b37f50 // FUNCTION: SHH360 0x82e23940

SCRIPT_SEQUENCE_INIT(seq_Knife_Opener) // FUNCTION: SHH 0x10b37fa0 // FUNCTION: SHH360 0x82e1ffe0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Opener";
	m_speed = 1.1f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Opener) // FUNCTION: SHH 0x10b38010 // FUNCTION: SHH360 0x82e20040
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b38380 // FUNCTION: SHH360 0x82e1c108
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_TimeFreeze"), 0);) // FUNCTION: SHH 0x10b383a0 // FUNCTION: SHH360 0x82e1c110


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b38410 // FUNCTION: SHH360 0x82e1c160
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b38450 // FUNCTION: SHH360 0x82e1c1b0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(0, 6, -1), ) // FUNCTION: SHH 0x10b38480 // FUNCTION: SHH360 0x82e1c1c0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(7, 7, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b384a0 // FUNCTION: SHH360 0x82e1c1c8

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(8, 13, -1), ) // FUNCTION: SHH 0x10b384e0 // FUNCTION: SHH360 0x82e1c228
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(14, 14, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b38500 // FUNCTION: SHH360 0x82e1c230
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(15, 21, -1), ) // FUNCTION: SHH 0x10b38540 // FUNCTION: SHH360 0x82e1c280
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(22, 22, 0),


		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b38560 // FUNCTION: SHH360 0x82e1c288
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(23, 27, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Knife_Combo2, 0, 10, false, 24); if (c.Melee_IsMoveUnlocked(2, 1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Knife_Ender2, 0, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b385a0 // FUNCTION: SHH360 0x82e1c2d8











	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(28, 28, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b38650 // FUNCTION: SHH360 0x82e1c3e0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Opener, char_script_Human, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10b38680 // FUNCTION: SHH360 0x82e1c3f8
SCRIPT_SEQUENCE_TICK(seq_Knife_Opener, char_script_Human) // FUNCTION: SHH 0x10b386a0 // FUNCTION: SHH360 0x82e1c400
	c.Melee_OfferPerfectDefense("Dodge_L", 14, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Opener) // FUNCTION: SHH360 0x82e239a8



short sq_idx_Knife_Combo2;
SCRIPT_SEQUENCE(seq_Knife_Combo2, char_script_Human, "Knife_Combo2", sq_idx_Knife_Combo2) // FUNCTION: SHH 0x10b386e0 // FUNCTION: SHH360 0x82e239f8

SCRIPT_SEQUENCE_INIT(seq_Knife_Combo2) // FUNCTION: SHH 0x10b38730 // FUNCTION: SHH360 0x82e20368
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Combo2_v3";
	m_speed = 1.1f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Combo2) // FUNCTION: SHH 0x10b38790 // FUNCTION: SHH360 0x82e203b8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b38b50 // FUNCTION: SHH360 0x82e1c448
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_TimeFreeze"), 0);) // FUNCTION: SHH 0x10b38b70 // FUNCTION: SHH360 0x82e1c450


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b38be0 // FUNCTION: SHH360 0x82e1c4a0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b38c20 // FUNCTION: SHH360 0x82e1c4f0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x10b38c50 // FUNCTION: SHH360 0x82e1c500
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(9, 9, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b38c70 // FUNCTION: SHH360 0x82e1c508

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(10, 13, -1), ) // FUNCTION: SHH 0x10b38cb0 // FUNCTION: SHH360 0x82e1c568
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(14, 14, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b38cd0 // FUNCTION: SHH360 0x82e1c570
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(15, 17, -1), ) // FUNCTION: SHH 0x10b38d10 // FUNCTION: SHH360 0x82e1c5c0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(18, 18, 0),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b38d30 // FUNCTION: SHH360 0x82e1c5c8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(19, 23, -1), ) // FUNCTION: SHH 0x10b38d70 // FUNCTION: SHH360 0x82e1c618
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(24, 28, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); if (c.Melee_IsMoveUnlocked(2, 2)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Knife_Combo3, 0, 10, false, 24); } if (c.Melee_IsMoveUnlocked(2, 1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Knife_Ender3, 0, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b38d90 // FUNCTION: SHH360 0x82e1c620












	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(29, 29, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b38e60 // FUNCTION: SHH360 0x82e1c748


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo2, char_script_Human, TFrameRangeCondition condition(30, -1, -1), ) // FUNCTION: SHH 0x10b38e90 // FUNCTION: SHH360 0x82e1c760
SCRIPT_SEQUENCE_TICK(seq_Knife_Combo2, char_script_Human) // FUNCTION: SHH 0x10b38eb0 // FUNCTION: SHH360 0x82e1c768
	c.Melee_OfferPerfectDefense("Dodge_R", 14, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Combo2) // FUNCTION: SHH360 0x82e23a60



short sq_idx_Knife_Combo3;
SCRIPT_SEQUENCE(seq_Knife_Combo3, char_script_Human, "Knife_Combo3", sq_idx_Knife_Combo3) // FUNCTION: SHH 0x10b38ef0 // FUNCTION: SHH360 0x82e23ab0

SCRIPT_SEQUENCE_INIT(seq_Knife_Combo3) // FUNCTION: SHH 0x10b38f40 // FUNCTION: SHH360 0x82e20730
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Combo3_v2";
	m_speed = 1.1f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Combo3) // FUNCTION: SHH 0x10b38fa0 // FUNCTION: SHH360 0x82e20780
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b39360 // FUNCTION: SHH360 0x82e1c7b0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnHit_TimeFreeze"), 0);) // FUNCTION: SHH 0x10b39380 // FUNCTION: SHH360 0x82e1c7b8


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b393f0 // FUNCTION: SHH360 0x82e1c808
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b39430 // FUNCTION: SHH360 0x82e1c858


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b39460 // FUNCTION: SHH360 0x82e1c868
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(6, 6, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b39480 // FUNCTION: SHH360 0x82e1c870

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(7, 13, -1), ) // FUNCTION: SHH 0x10b394c0 // FUNCTION: SHH360 0x82e1c8d0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(14, 14, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b394e0 // FUNCTION: SHH360 0x82e1c8d8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(15, 19, -1), ) // FUNCTION: SHH 0x10b39520 // FUNCTION: SHH360 0x82e1c928
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(20, 20, 0),
		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b39540 // FUNCTION: SHH360 0x82e1c930
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(21, 22, -1), ) // FUNCTION: SHH 0x10b39580 // FUNCTION: SHH360 0x82e1c980
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(23, 27, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); if (c.Melee_IsMoveUnlocked(2, 1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Knife_Ender4, 0, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b395a0 // FUNCTION: SHH360 0x82e1c988









	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(28, 28, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b39630 // FUNCTION: SHH360 0x82e1ca50


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Combo3, char_script_Human, TFrameRangeCondition condition(27, -1, -1), ) // FUNCTION: SHH 0x10b39660 // FUNCTION: SHH360 0x82e1ca68
SCRIPT_SEQUENCE_TICK(seq_Knife_Combo3, char_script_Human) // FUNCTION: SHH 0x10b39680 // FUNCTION: SHH360 0x82e1ca70
	c.Melee_OfferPerfectDefense("Dodge_L", 14, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Combo3) // FUNCTION: SHH360 0x82e23b18



short sq_idx_Knife_Ender1;
SCRIPT_SEQUENCE(seq_Knife_Ender1, char_script_Human, "Knife_Ender1", sq_idx_Knife_Ender1) // FUNCTION: SHH 0x10b396c0 // FUNCTION: SHH360 0x82e23b68

SCRIPT_SEQUENCE_INIT(seq_Knife_Ender1) // FUNCTION: SHH 0x10b39710 // FUNCTION: SHH360 0x82e20af0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ender";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Ender1) // FUNCTION: SHH 0x10b39770 // FUNCTION: SHH360 0x82e20b40
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b39830 // FUNCTION: SHH360 0x82e1cab8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.Inventory_CapsuleScale(1.0f, 1.0f); c.ClearLabel();) // FUNCTION: SHH 0x10b39850 // FUNCTION: SHH360 0x82e1cac0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b39890 // FUNCTION: SHH360 0x82e1cb18


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender1, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Knife_Ender", 6, 16, 45, 0.075f, 1.1f, 0.1f); int i = c.Sequence_GetTick(0); switch (i) { case 17: if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 18: c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f); break; case 26: c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f); break; } if (i >= 25 && i <= 29) { c.Anim_SetSpeed(0.35f, 0); } else if (i == 30) { c.Anim_SetSpeed(1.1f, 0); }) // FUNCTION: SHH 0x10b398c0 // FUNCTION: SHH360 0x82e1cb28














SCRIPT_SEQUENCE_TICK(seq_Knife_Ender1, char_script_Human) // FUNCTION: SHH 0x10b399e0 // FUNCTION: SHH360 0x82e1cc78
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 6 && c.Sequence_GetTick(0) <= 16)
	{
		c.Anim_SetSpeed(1.1f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 18, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Ender1) // FUNCTION: SHH360 0x82e23bd0



short sq_idx_Knife_Ender2;
SCRIPT_SEQUENCE(seq_Knife_Ender2, char_script_Human, "Knife_Ender2", sq_idx_Knife_Ender2) // FUNCTION: SHH 0x10b39ac0 // FUNCTION: SHH360 0x82e23c20

SCRIPT_SEQUENCE_INIT(seq_Knife_Ender2) // FUNCTION: SHH 0x10b39b10 // FUNCTION: SHH360 0x82e20c18
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ender_L";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Ender2) // FUNCTION: SHH 0x10b39b70 // FUNCTION: SHH360 0x82e20c68
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b39c30 // FUNCTION: SHH360 0x82e1cd98
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.Inventory_CapsuleScale(1.0f, 1.0f); c.ClearLabel();) // FUNCTION: SHH 0x10b39c50 // FUNCTION: SHH360 0x82e1cda0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b39c90 // FUNCTION: SHH360 0x82e1cdf8


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender2, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Knife_Ender", 6, 16, 45, 0.075f, 1.1f, 0.1f); int i = c.Sequence_GetTick(0); switch (i) { case 17: if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 20: c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f); break; case 27: c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f); break; }) // FUNCTION: SHH 0x10b39cc0 // FUNCTION: SHH360 0x82e1ce08









SCRIPT_SEQUENCE_TICK(seq_Knife_Ender2, char_script_Human) // FUNCTION: SHH 0x10b39da0 // FUNCTION: SHH360 0x82e1cf30
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 6 && c.Sequence_GetTick(0) <= 16)
	{
		c.Anim_SetSpeed(1.1f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 20, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Ender2) // FUNCTION: SHH360 0x82e23c88



short sq_idx_Knife_Ender3;
SCRIPT_SEQUENCE(seq_Knife_Ender3, char_script_Human, "Knife_Ender3", sq_idx_Knife_Ender3) // FUNCTION: SHH 0x10b39e80 // FUNCTION: SHH360 0x82e23cd8

SCRIPT_SEQUENCE_INIT(seq_Knife_Ender3) // FUNCTION: SHH 0x10b39ed0 // FUNCTION: SHH360 0x82e20d40
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ender2";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Ender3) // FUNCTION: SHH 0x10b39f30 // FUNCTION: SHH360 0x82e20d90
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b39ff0 // FUNCTION: SHH360 0x82e1d050
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.Inventory_CapsuleScale(1.0f, 1.0f); c.ClearLabel();) // FUNCTION: SHH 0x10b3a010 // FUNCTION: SHH360 0x82e1d058
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3a050 // FUNCTION: SHH360 0x82e1d0b0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender3, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Knife_Ender", 6, 16, 45, 0.075f, 1.1f, 0.1f); int i = c.Sequence_GetTick(0); switch (i) { case 17: if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 27: c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f); break; case 33: c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f); break; }) // FUNCTION: SHH 0x10b3a080 // FUNCTION: SHH360 0x82e1d0c0









SCRIPT_SEQUENCE_TICK(seq_Knife_Ender3, char_script_Human) // FUNCTION: SHH 0x10b3a160 // FUNCTION: SHH360 0x82e1d1e8
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 6 && c.Sequence_GetTick(0) <= 16)
	{
		c.Anim_SetSpeed(1.1f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 27, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Ender3) // FUNCTION: SHH360 0x82e23d40



short sq_idx_Knife_Ender4;
SCRIPT_SEQUENCE(seq_Knife_Ender4, char_script_Human, "Knife_Ender4", sq_idx_Knife_Ender4) // FUNCTION: SHH 0x10b3a240 // FUNCTION: SHH360 0x82e23d90

SCRIPT_SEQUENCE_INIT(seq_Knife_Ender4) // FUNCTION: SHH 0x10b3a290 // FUNCTION: SHH360 0x82e20e68
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Ender2_L";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Ender4) // FUNCTION: SHH 0x10b3a2f0 // FUNCTION: SHH360 0x82e20eb8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender4, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3a3b0 // FUNCTION: SHH360 0x82e1d308
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender4, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.Inventory_CapsuleScale(1.0f, 1.0f); c.ClearLabel();) // FUNCTION: SHH 0x10b3a3d0 // FUNCTION: SHH360 0x82e1d310
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender4, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3a410 // FUNCTION: SHH360 0x82e1d368


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Ender4, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Knife_Ender", 16, 25, 40, 0.075f, 1.1f, 0.1f); int i = c.Sequence_GetTick(0); switch (i) { case 27: c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f); break; case 30: if (c.giRandom(1, 10) <= 5) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 33: c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f); break; }) // FUNCTION: SHH 0x10b3a440 // FUNCTION: SHH360 0x82e1d378









SCRIPT_SEQUENCE_TICK(seq_Knife_Ender4, char_script_Human) // FUNCTION: SHH 0x10b3a520 // FUNCTION: SHH360 0x82e1d488
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 16 && c.Sequence_GetTick(0) <= 25)
	{
		c.Anim_SetSpeed(1.1f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 27, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Ender4) // FUNCTION: SHH360 0x82e23df8


















short sq_idx_Knife_Dodge_Duck;
SCRIPT_SEQUENCE(seq_Knife_Dodge_Duck, char_script_Human, "Knife_Dodge_Duck", sq_idx_Knife_Dodge_Duck) // FUNCTION: SHH 0x10b3a600 // FUNCTION: SHH360 0x82e23e48

SCRIPT_SEQUENCE_INIT(seq_Knife_Dodge_Duck) // FUNCTION: SHH 0x10b3a650 // FUNCTION: SHH360 0x82e20f90
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_Duck";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Dodge_Duck) // FUNCTION: SHH 0x10b3a6b0 // FUNCTION: SHH360 0x82e22008
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3a930 // FUNCTION: SHH360 0x82e1d5a8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b3a950 // FUNCTION: SHH360 0x82e1d5b0



	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b3a990 // FUNCTION: SHH360 0x82e1d5d8


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3a9b0 // FUNCTION: SHH360 0x82e1d5e0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b3a9e0 // FUNCTION: SHH360 0x82e1d5f0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b3aa00 // FUNCTION: SHH360 0x82e1d5f8

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(17, 25, -1), ) // FUNCTION: SHH 0x10b3aa30 // FUNCTION: SHH360 0x82e1d610
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.CurSequence_SetCategory(37, false, -1);) // FUNCTION: SHH 0x10b3aa50 // FUNCTION: SHH360 0x82e1d618

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(27, 39, -1), ) // FUNCTION: SHH 0x10b3aa80 // FUNCTION: SHH360 0x82e1d630
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(40, -1, -1), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.BlendFromCommittedState(-1, 20); }) // FUNCTION: SHH 0x10b3aaa0 // FUNCTION: SHH360 0x82e21c28


SCRIPT_SEQUENCE_TICK(seq_Knife_Dodge_Duck, char_script_Human) // FUNCTION: SHH 0x10b3ab40 // FUNCTION: SHH360 0x82e21cb8
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	if (c.stalkTarget != 0 && c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 8)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 1000.0f, 0, 0.0f);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Dodge_Duck) // FUNCTION: SHH360 0x82e23eb0



short sq_idx_Knife_Dodge_Omni;
SCRIPT_SEQUENCE(seq_Knife_Dodge_Omni, char_script_Human, "Knife_Dodge_Omni", sq_idx_Knife_Dodge_Omni) // FUNCTION: SHH 0x10b3ac30 // FUNCTION: SHH360 0x82e23f00

SCRIPT_SEQUENCE_INIT(seq_Knife_Dodge_Omni) // FUNCTION: SHH 0x10b3ac80 // FUNCTION: SHH360 0x82e20fe0
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_DodgeF";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Dodge_Omni) // FUNCTION: SHH 0x10b3ace0 // FUNCTION: SHH360 0x82e21030
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Omni, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3ae00 // FUNCTION: SHH360 0x82e1d638
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.rDodgeNavAngle = 0.0f; const int iDodgeDir = c.Melee_SelectDodgeDirection(); c.bDirTransFromOmniDodge = (iDodgeDir != 1); if (c.bDirTransFromOmniDodge) { if (iDodgeDir == 2) { c.Blend(sq_idx_Knife_Dodge_Back, 0, 10, false); } else if (iDodgeDir == 3) { c.Blend(sq_idx_Knife_Dodge_Left, 0, 10, false); } else { c.Blend(sq_idx_Knife_Dodge_Right, 0, 10, false); } }) // FUNCTION: SHH 0x10b3ae20 // FUNCTION: SHH360 0x82e1d640
















	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b3aed0 // FUNCTION: SHH360 0x82e1d6e0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3af10 // FUNCTION: SHH360 0x82e1d6f8


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f));) // FUNCTION: SHH360 0x82e1d708
#else
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) // FUNCTION: SHH 0x10b3af40
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(10, -1, -1), ) // FUNCTION: SHH 0x10b3afc0 // FUNCTION: SHH360 0x82e1d798
SCRIPT_SEQUENCE_TICK(seq_Knife_Dodge_Omni, char_script_Human) // FUNCTION: SHH 0x10b3afe0 // FUNCTION: SHH360 0x82e1d7a0
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);
SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Dodge_Omni) // FUNCTION: SHH360 0x82e23f68



short sq_idx_Knife_Dodge_Left;
SCRIPT_SEQUENCE(seq_Knife_Dodge_Left, char_script_Human, "Knife_Dodge_Left", sq_idx_Knife_Dodge_Left) // FUNCTION: SHH 0x10b3b030 // FUNCTION: SHH360 0x82e23fb8

SCRIPT_SEQUENCE_INIT(seq_Knife_Dodge_Left) // FUNCTION: SHH 0x10b3b080 // FUNCTION: SHH360 0x82e21158
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_DodgeL";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Dodge_Left) // FUNCTION: SHH 0x10b3b0e0 // FUNCTION: SHH360 0x82e211a8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3b300 // FUNCTION: SHH360 0x82e1d7f8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Left", 0); c.rDodgeNavAngle = -90.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b3b320 // FUNCTION: SHH360 0x82e1d800






	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b3b380 // FUNCTION: SHH360 0x82e1d868


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3b3c0 // FUNCTION: SHH360 0x82e1d880


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(-((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f)), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 0.0f));) // FUNCTION: SHH360 0x82e1d890
#else
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(-((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));) // FUNCTION: SHH 0x10b3b3f0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b3b4d0 // FUNCTION: SHH360 0x82e1d958
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TFrameRangeCondition condition(17, 30, -1), ) // FUNCTION: SHH 0x10b3b500 // FUNCTION: SHH360 0x82e1d970
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TFrameRangeCondition condition(31, 31, 0), c.CurSequence_SetCategory(37, false, -1);) // FUNCTION: SHH 0x10b3b520 // FUNCTION: SHH360 0x82e1d978
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Left, char_script_Human, TFrameRangeCondition condition(32, -1, -1), ) // FUNCTION: SHH 0x10b3b550 // FUNCTION: SHH360 0x82e1d990
SCRIPT_SEQUENCE_TICK(seq_Knife_Dodge_Left, char_script_Human) // FUNCTION: SHH 0x10b3b570 // FUNCTION: SHH360 0x82e1d998
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);
SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Dodge_Left) // FUNCTION: SHH360 0x82e24020



short sq_idx_Knife_Dodge_Right;
SCRIPT_SEQUENCE(seq_Knife_Dodge_Right, char_script_Human, "Knife_Dodge_Right", sq_idx_Knife_Dodge_Right) // FUNCTION: SHH 0x10b3b5c0 // FUNCTION: SHH360 0x82e24070

SCRIPT_SEQUENCE_INIT(seq_Knife_Dodge_Right) // FUNCTION: SHH 0x10b3b610 // FUNCTION: SHH360 0x82e213a8
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_DodgeR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Dodge_Right) // FUNCTION: SHH 0x10b3b670 // FUNCTION: SHH360 0x82e213f8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3b890 // FUNCTION: SHH360 0x82e1d9f0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Right", 0); c.rDodgeNavAngle = 90.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b3b8b0 // FUNCTION: SHH360 0x82e1d9f8






	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b3b910 // FUNCTION: SHH360 0x82e1da60


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3b950 // FUNCTION: SHH360 0x82e1da78


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 0.0f));) // FUNCTION: SHH360 0x82e1da88
#else
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));) // FUNCTION: SHH 0x10b3b980
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b3ba50 // FUNCTION: SHH360 0x82e1db50
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TFrameRangeCondition condition(17, 29, -1), ) // FUNCTION: SHH 0x10b3ba80 // FUNCTION: SHH360 0x82e1db68
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.CurSequence_SetCategory(37, false, -1);) // FUNCTION: SHH 0x10b3baa0 // FUNCTION: SHH360 0x82e1db70
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Right, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b3bad0 // FUNCTION: SHH360 0x82e1db88
SCRIPT_SEQUENCE_TICK(seq_Knife_Dodge_Right, char_script_Human) // FUNCTION: SHH 0x10b3baf0 // FUNCTION: SHH360 0x82e1db90
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);
SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Dodge_Right) // FUNCTION: SHH360 0x82e240d8



short sq_idx_Knife_Dodge_Forward;
SCRIPT_SEQUENCE(seq_Knife_Dodge_Forward, char_script_Human, "Knife_Dodge_Forward", sq_idx_Knife_Dodge_Forward) // FUNCTION: SHH 0x10b3bb40 // FUNCTION: SHH360 0x82e24128

SCRIPT_SEQUENCE_INIT(seq_Knife_Dodge_Forward) // FUNCTION: SHH 0x10b3bb90 // FUNCTION: SHH360 0x82e215f8
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_DodgeF";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Dodge_Forward) // FUNCTION: SHH 0x10b3bbf0 // FUNCTION: SHH360 0x82e21648
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3be70 // FUNCTION: SHH360 0x82e1dbe8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Forward", 0); c.rDodgeNavAngle = 0.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b3be90 // FUNCTION: SHH360 0x82e1dbf0







	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b3bef0 // FUNCTION: SHH360 0x82e1dc58


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3bf30 // FUNCTION: SHH360 0x82e1dc70


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f));) // FUNCTION: SHH360 0x82e1dc80
#else
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) // FUNCTION: SHH 0x10b3bf60
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(10, 15, -1), ) // FUNCTION: SHH 0x10b3bfe0 // FUNCTION: SHH360 0x82e1dd10
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b3c000 // FUNCTION: SHH360 0x82e1dd18
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(17, 27, -1), ) // FUNCTION: SHH 0x10b3c030 // FUNCTION: SHH360 0x82e1dd30
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(28, 28, 0), c.CurSequence_SetCategory(37, false, -1);) // FUNCTION: SHH 0x10b3c050 // FUNCTION: SHH360 0x82e1dd38
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10b3c080 // FUNCTION: SHH360 0x82e1dd50
SCRIPT_SEQUENCE_TICK(seq_Knife_Dodge_Forward, char_script_Human) // FUNCTION: SHH 0x10b3c0a0 // FUNCTION: SHH360 0x82e1dd58
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);
SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Dodge_Forward) // FUNCTION: SHH360 0x82e24190



short sq_idx_Knife_Dodge_Back;
SCRIPT_SEQUENCE(seq_Knife_Dodge_Back, char_script_Human, "Knife_Dodge_Back", sq_idx_Knife_Dodge_Back) // FUNCTION: SHH 0x10b3c0f0 // FUNCTION: SHH360 0x82e241e0

SCRIPT_SEQUENCE_INIT(seq_Knife_Dodge_Back) // FUNCTION: SHH 0x10b3c140 // FUNCTION: SHH360 0x82e21898
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_DodgeB";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Dodge_Back) // FUNCTION: SHH 0x10b3c1a0 // FUNCTION: SHH360 0x82e218e8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3c3c0 // FUNCTION: SHH360 0x82e1ddb0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Back", 0); c.rDodgeNavAngle = 180.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b3c3e0 // FUNCTION: SHH360 0x82e1ddb8






	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b3c440 // FUNCTION: SHH360 0x82e1de20


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3c480 // FUNCTION: SHH360 0x82e1de38


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, -((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f)));) // FUNCTION: SHH360 0x82e1de48
#else
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, -((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)));) // FUNCTION: SHH 0x10b3c4b0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b3c540 // FUNCTION: SHH360 0x82e1ded8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TFrameRangeCondition condition(17, 29, -1), ) // FUNCTION: SHH 0x10b3c570 // FUNCTION: SHH360 0x82e1def0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.CurSequence_SetCategory(37, false, -1);) // FUNCTION: SHH 0x10b3c590 // FUNCTION: SHH360 0x82e1def8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Dodge_Back, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b3c5c0 // FUNCTION: SHH360 0x82e1df10
SCRIPT_SEQUENCE_TICK(seq_Knife_Dodge_Back, char_script_Human) // FUNCTION: SHH 0x10b3c5e0 // FUNCTION: SHH360 0x82e1df18
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);
SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Dodge_Back) // FUNCTION: SHH360 0x82e24248









short sq_idx_Knife_Counter_Up;
SCRIPT_SEQUENCE(seq_Knife_Counter_Up, char_script_Human, "Knife_Counter_Up", sq_idx_Knife_Counter_Up) // FUNCTION: SHH 0x10b3c630 // FUNCTION: SHH360 0x82e24298

SCRIPT_SEQUENCE_INIT(seq_Knife_Counter_Up) // FUNCTION: SHH 0x10b3c680 // FUNCTION: SHH360 0x82e21ae8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_CounterU";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Counter_Up) // FUNCTION: SHH 0x10b3c6e0 // FUNCTION: SHH360 0x82e22258
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3c9b0 // FUNCTION: SHH360 0x82e1df70
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); }) // FUNCTION: SHH 0x10b3c9d0 // FUNCTION: SHH360 0x82e21d88



	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3ca70 // FUNCTION: SHH360 0x82e1df78
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3cab0 // FUNCTION: SHH360 0x82e1dfc8


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(0, 6, -1), ) // FUNCTION: SHH 0x10b3cae0 // FUNCTION: SHH360 0x82e1dfd8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(7, 7, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b3cb00 // FUNCTION: SHH360 0x82e1dfe0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(8, 9, -1), ) // FUNCTION: SHH 0x10b3cb40 // FUNCTION: SHH360 0x82e1e040
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(10, 10, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b3cb60 // FUNCTION: SHH360 0x82e1e048
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(11, 15, -1), ) // FUNCTION: SHH 0x10b3cba0 // FUNCTION: SHH360 0x82e1e098
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(16, 16, 0),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3cbc0 // FUNCTION: SHH360 0x82e1e0a0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Up, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10b3cc00 // FUNCTION: SHH360 0x82e1e0f0
SCRIPT_SEQUENCE_TICK(seq_Knife_Counter_Up, char_script_Human) // FUNCTION: SHH 0x10b3cc20 // FUNCTION: SHH360 0x82e1e0f8
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Counter_Up) // FUNCTION: SHH360 0x82e24300



short sq_idx_Knife_Counter_Down;
SCRIPT_SEQUENCE(seq_Knife_Counter_Down, char_script_Human, "Knife_Counter_Down", sq_idx_Knife_Counter_Down) // FUNCTION: SHH 0x10b3cc90 // FUNCTION: SHH360 0x82e24350

SCRIPT_SEQUENCE_INIT(seq_Knife_Counter_Down) // FUNCTION: SHH 0x10b3cce0 // FUNCTION: SHH360 0x82e21b38
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_CounterD";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Counter_Down) // FUNCTION: SHH 0x10b3cd40 // FUNCTION: SHH360 0x82e224f0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3d010 // FUNCTION: SHH360 0x82e1e168
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); }) // FUNCTION: SHH 0x10b3d030 // FUNCTION: SHH360 0x82e21e28



	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3d0d0 // FUNCTION: SHH360 0x82e1e170
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3d110 // FUNCTION: SHH360 0x82e1e1c0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x10b3d140 // FUNCTION: SHH360 0x82e1e1d0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(18, 18, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b3d160 // FUNCTION: SHH360 0x82e1e1d8

	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(19, 20, -1), ) // FUNCTION: SHH 0x10b3d1a0 // FUNCTION: SHH360 0x82e1e238
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(21, 21, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b3d1c0 // FUNCTION: SHH360 0x82e1e240
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(22, 26, -1), ) // FUNCTION: SHH 0x10b3d200 // FUNCTION: SHH360 0x82e1e290
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(27, 27, 0),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3d220 // FUNCTION: SHH360 0x82e1e298
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Down, char_script_Human, TFrameRangeCondition condition(28, -1, -1), ) // FUNCTION: SHH 0x10b3d260 // FUNCTION: SHH360 0x82e1e2e8
SCRIPT_SEQUENCE_TICK(seq_Knife_Counter_Down, char_script_Human) // FUNCTION: SHH 0x10b3d280 // FUNCTION: SHH360 0x82e1e2f0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Counter_Down) // FUNCTION: SHH360 0x82e243b8



short sq_idx_Knife_Counter_Left;
SCRIPT_SEQUENCE(seq_Knife_Counter_Left, char_script_Human, "Knife_Counter_Left", sq_idx_Knife_Counter_Left) // FUNCTION: SHH 0x10b3d2f0 // FUNCTION: SHH360 0x82e24408

SCRIPT_SEQUENCE_INIT(seq_Knife_Counter_Left) // FUNCTION: SHH 0x10b3d340 // FUNCTION: SHH360 0x82e21b88
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_CounterR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Counter_Left) // FUNCTION: SHH 0x10b3d3a0 // FUNCTION: SHH360 0x82e22788
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3d670 // FUNCTION: SHH360 0x82e1e360
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); }) // FUNCTION: SHH 0x10b3d690 // FUNCTION: SHH360 0x82e21ec8



	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3d730 // FUNCTION: SHH360 0x82e1e368
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3d770 // FUNCTION: SHH360 0x82e1e3b8


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x10b3d7a0 // FUNCTION: SHH360 0x82e1e3c8
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(9, 9, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b3d7c0 // FUNCTION: SHH360 0x82e1e3d0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(10, 11, -1), ) // FUNCTION: SHH 0x10b3d800 // FUNCTION: SHH360 0x82e1e430
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(12, 12, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b3d820 // FUNCTION: SHH360 0x82e1e438
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(13, 20, -1), ) // FUNCTION: SHH 0x10b3d860 // FUNCTION: SHH360 0x82e1e488
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(21, 21, 0),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3d880 // FUNCTION: SHH360 0x82e1e490
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Left, char_script_Human, TFrameRangeCondition condition(22, -1, -1), ) // FUNCTION: SHH 0x10b3d8c0 // FUNCTION: SHH360 0x82e1e4e0
SCRIPT_SEQUENCE_TICK(seq_Knife_Counter_Left, char_script_Human) // FUNCTION: SHH 0x10b3d8e0 // FUNCTION: SHH360 0x82e1e4e8
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Counter_Left) // FUNCTION: SHH360 0x82e24470



short sq_idx_Knife_Counter_Right;
SCRIPT_SEQUENCE(seq_Knife_Counter_Right, char_script_Human, "Knife_Counter_Right", sq_idx_Knife_Counter_Right) // FUNCTION: SHH 0x10b3d950 // FUNCTION: SHH360 0x82e244c0

SCRIPT_SEQUENCE_INIT(seq_Knife_Counter_Right) // FUNCTION: SHH 0x10b3d9a0 // FUNCTION: SHH360 0x82e21bd8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Knife_CounterL";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Knife_Counter_Right) // FUNCTION: SHH 0x10b3da00 // FUNCTION: SHH360 0x82e22a20
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b3dcd0 // FUNCTION: SHH360 0x82e1e558
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.SwitchState(8, false); }) // FUNCTION: SHH 0x10b3dcf0 // FUNCTION: SHH360 0x82e21f68



	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3dd90 // FUNCTION: SHH360 0x82e1e560
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b3ddd0 // FUNCTION: SHH360 0x82e1e5b0


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(0, 11, -1), ) // FUNCTION: SHH 0x10b3de00 // FUNCTION: SHH360 0x82e1e5c0
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(12, 12, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b3de20 // FUNCTION: SHH360 0x82e1e5c8


	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(13, 14, -1), ) // FUNCTION: SHH 0x10b3de60 // FUNCTION: SHH360 0x82e1e628
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(15, 15, 0),

		c.Inventory_EnableOffensive(true, false); c.Inventory_CapsuleScale(2.0f, 2.0f);) // FUNCTION: SHH 0x10b3de80 // FUNCTION: SHH360 0x82e1e630
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(16, 22, -1), ) // FUNCTION: SHH 0x10b3dec0 // FUNCTION: SHH360 0x82e1e680
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(23, 23, 0),
		c.Inventory_EnableOffensive(false, false); c.Inventory_CapsuleScale(1.0f, 1.0f);) // FUNCTION: SHH 0x10b3dee0 // FUNCTION: SHH360 0x82e1e688
	SCRIPT_SEQUENCE_EVENT(seq_Knife_Counter_Right, char_script_Human, TFrameRangeCondition condition(24, -1, -1), ) // FUNCTION: SHH 0x10b3df20 // FUNCTION: SHH360 0x82e1e6d8
SCRIPT_SEQUENCE_TICK(seq_Knife_Counter_Right, char_script_Human) // FUNCTION: SHH 0x10b3df40 // FUNCTION: SHH360 0x82e1e6e0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Knife_Counter_Right) // FUNCTION: SHH360 0x82e24528

// FUNCTION: SHH360 0x831d4a18 static ??__Eseq_Knife_Idle_inst@seq_Knife_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4a90 static ??__Eseq_Knife_Idle_Look_inst@seq_Knife_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4b08 static ??__Eseq_Knife_Idle_ToStalk_inst@seq_Knife_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4b80 static ??__Eseq_Knife_Idle_FromStalk_inst@seq_Knife_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4bf8 static ??__Eseq_Knife_OmniNavF_inst@seq_Knife_OmniNavF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4c70 static ??__Eseq_Knife_OmniNavB_inst@seq_Knife_OmniNavB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4ce8 static ??__Eseq_Knife_TurnL_inst@seq_Knife_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4d60 static ??__Eseq_Knife_TurnR_inst@seq_Knife_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4dd8 static ??__Eseq_Knife_Omni_Stalk_inst@seq_Knife_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4e50 static ??__Eseq_Knife_TurnL_Stalk_inst@seq_Knife_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4ec8 static ??__Eseq_Knife_TurnR_Stalk_inst@seq_Knife_TurnR_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4f40 static ??__Eseq_Knife_Equip_inst@seq_Knife_Equip_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4fb8 static ??__Eseq_Knife_Pack_inst@seq_Knife_Pack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5030 static ??__Eseq_Knife_Ground_Slash_inst@seq_Knife_Ground_Slash_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d50a8 static ??__Eseq_Knife_Ground_Slash_Heavy_inst@seq_Knife_Ground_Slash_Heavy_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5120 static ??__Eseq_Knife_Tail_Slash_inst@seq_Knife_Tail_Slash_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5198 static ??__Eseq_Knife_Tail_Slash_Heavy_inst@seq_Knife_Tail_Slash_Heavy_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5210 static ??__Eseq_Knife_GroundStomp_inst@seq_Knife_GroundStomp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5288 static ??__Eseq_Knife_Opener_inst@seq_Knife_Opener_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5300 static ??__Eseq_Knife_Combo2_inst@seq_Knife_Combo2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5378 static ??__Eseq_Knife_Combo3_inst@seq_Knife_Combo3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d53f0 static ??__Eseq_Knife_Ender1_inst@seq_Knife_Ender1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5468 static ??__Eseq_Knife_Ender2_inst@seq_Knife_Ender2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d54e0 static ??__Eseq_Knife_Ender3_inst@seq_Knife_Ender3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5558 static ??__Eseq_Knife_Ender4_inst@seq_Knife_Ender4_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d55d0 static ??__Eseq_Knife_Dodge_Duck_inst@seq_Knife_Dodge_Duck_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5648 static ??__Eseq_Knife_Dodge_Omni_inst@seq_Knife_Dodge_Omni_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d56c0 static ??__Eseq_Knife_Dodge_Left_inst@seq_Knife_Dodge_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5738 static ??__Eseq_Knife_Dodge_Right_inst@seq_Knife_Dodge_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d57b0 static ??__Eseq_Knife_Dodge_Forward_inst@seq_Knife_Dodge_Forward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5828 static ??__Eseq_Knife_Dodge_Back_inst@seq_Knife_Dodge_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d58a0 static ??__Eseq_Knife_Counter_Up_inst@seq_Knife_Counter_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5918 static ??__Eseq_Knife_Counter_Down_inst@seq_Knife_Counter_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5990 static ??__Eseq_Knife_Counter_Left_inst@seq_Knife_Counter_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d5a08 static ??__Eseq_Knife_Counter_Right_inst@seq_Knife_Counter_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x833085b8 static ??__Fseq_Knife_Idle_inst@seq_Knife_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308610 static ??__Fseq_Knife_Idle_Look_inst@seq_Knife_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308668 static ??__Fseq_Knife_Idle_ToStalk_inst@seq_Knife_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x833086c0 static ??__Fseq_Knife_Idle_FromStalk_inst@seq_Knife_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308718 static ??__Fseq_Knife_OmniNavF_inst@seq_Knife_OmniNavF_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308770 static ??__Fseq_Knife_OmniNavB_inst@seq_Knife_OmniNavB_namespace@@YAXXZ
// FUNCTION: SHH360 0x833087c8 static ??__Fseq_Knife_TurnL_inst@seq_Knife_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308820 static ??__Fseq_Knife_TurnR_inst@seq_Knife_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308878 static ??__Fseq_Knife_Omni_Stalk_inst@seq_Knife_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x833088d0 static ??__Fseq_Knife_TurnL_Stalk_inst@seq_Knife_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308928 static ??__Fseq_Knife_TurnR_Stalk_inst@seq_Knife_TurnR_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308980 static ??__Fseq_Knife_Equip_inst@seq_Knife_Equip_namespace@@YAXXZ
// FUNCTION: SHH360 0x833089d8 static ??__Fseq_Knife_Pack_inst@seq_Knife_Pack_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308a30 static ??__Fseq_Knife_Ground_Slash_inst@seq_Knife_Ground_Slash_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308a88 static ??__Fseq_Knife_Ground_Slash_Heavy_inst@seq_Knife_Ground_Slash_Heavy_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308ae0 static ??__Fseq_Knife_Tail_Slash_inst@seq_Knife_Tail_Slash_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308b38 static ??__Fseq_Knife_Tail_Slash_Heavy_inst@seq_Knife_Tail_Slash_Heavy_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308b90 static ??__Fseq_Knife_GroundStomp_inst@seq_Knife_GroundStomp_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308be8 static ??__Fseq_Knife_Opener_inst@seq_Knife_Opener_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308c40 static ??__Fseq_Knife_Combo2_inst@seq_Knife_Combo2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308c98 static ??__Fseq_Knife_Combo3_inst@seq_Knife_Combo3_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308cf0 static ??__Fseq_Knife_Ender1_inst@seq_Knife_Ender1_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308d48 static ??__Fseq_Knife_Ender2_inst@seq_Knife_Ender2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308da0 static ??__Fseq_Knife_Ender3_inst@seq_Knife_Ender3_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308df8 static ??__Fseq_Knife_Ender4_inst@seq_Knife_Ender4_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308e50 static ??__Fseq_Knife_Dodge_Duck_inst@seq_Knife_Dodge_Duck_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308ea8 static ??__Fseq_Knife_Dodge_Omni_inst@seq_Knife_Dodge_Omni_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308f00 static ??__Fseq_Knife_Dodge_Left_inst@seq_Knife_Dodge_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308f58 static ??__Fseq_Knife_Dodge_Right_inst@seq_Knife_Dodge_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308fb0 static ??__Fseq_Knife_Dodge_Forward_inst@seq_Knife_Dodge_Forward_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309008 static ??__Fseq_Knife_Dodge_Back_inst@seq_Knife_Dodge_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309060 static ??__Fseq_Knife_Counter_Up_inst@seq_Knife_Counter_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x833090b8 static ??__Fseq_Knife_Counter_Down_inst@seq_Knife_Counter_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309110 static ??__Fseq_Knife_Counter_Left_inst@seq_Knife_Counter_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83309168 static ??__Fseq_Knife_Counter_Right_inst@seq_Knife_Counter_Right_namespace@@YAXXZ
