// SHV_Human_SeqSaw.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"













short sq_idx_Saw_Idle;
SCRIPT_SEQUENCE(seq_Saw_Idle, char_script_Human, "Saw_Idle", sq_idx_Saw_Idle) // FUNCTION: SHH 0x10b605c0 // FUNCTION: SHH360 0x82e47928

SCRIPT_SEQUENCE_INIT(seq_Saw_Idle) // FUNCTION: SHH 0x10b60610 // FUNCTION: SHH360 0x82e417a8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);


	m_animName = "ALX_Saw_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Idle) // FUNCTION: SHH 0x10b60640 // FUNCTION: SHH360 0x82e417d0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b606e0 // FUNCTION: SHH360 0x82e3caf8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10b60700 // FUNCTION: SHH360 0x82e3cb00
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b60720 // FUNCTION: SHH360 0x82e3cb08
SCRIPT_SEQUENCE_TICK(seq_Saw_Idle, char_script_Human) // FUNCTION: SHH 0x10b60740 // FUNCTION: SHH360 0x82e3cb10

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Idle) // FUNCTION: SHH360 0x82e45aa8



short sq_idx_Saw_Idle_Look;
SCRIPT_SEQUENCE(seq_Saw_Idle_Look, char_script_Human, "Saw_Idle_Look", sq_idx_Saw_Idle_Look) // FUNCTION: SHH 0x10b60770 // FUNCTION: SHH360 0x82e45af8

SCRIPT_SEQUENCE_INIT(seq_Saw_Idle_Look) // FUNCTION: SHH 0x10b607c0 // FUNCTION: SHH360 0x82e41890
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Saw_Look";

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Idle_Look) // FUNCTION: SHH 0x10b607f0 // FUNCTION: SHH360 0x82e418b0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_Look, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdle_ForceLook = true; c.Anim_SetSpeed((float)c.giRandom(0, 3) * 0.1f + 0.5f, 0);) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdle_ForceLook = false;) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_Look, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b608d0 // FUNCTION: SHH 0x10b608f0 // FUNCTION: SHH 0x10b60950 // FUNCTION: SHH 0x10b60970 // FUNCTION: SHH360 0x82e3cb18 // FUNCTION: SHH360 0x82e3cb20 // FUNCTION: SHH360 0x82e3cb98 // FUNCTION: SHH360 0x82e3cba8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_Look, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b609a0 // FUNCTION: SHH360 0x82e3cbc0
SCRIPT_SEQUENCE_TICK(seq_Saw_Idle_Look, char_script_Human) // FUNCTION: SHH 0x10b609c0 // FUNCTION: SHH360 0x82e3cbc8

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Idle_Look) // FUNCTION: SHH360 0x82e45b60




short sq_idx_Saw_Idle_ToStalk;
SCRIPT_SEQUENCE(seq_Saw_Idle_ToStalk, char_script_Human, "Saw_Idle_ToStalk", sq_idx_Saw_Idle_ToStalk) // FUNCTION: SHH 0x10b609f0 // FUNCTION: SHH360 0x82e45bb0

SCRIPT_SEQUENCE_INIT(seq_Saw_Idle_ToStalk) // FUNCTION: SHH 0x10b60a40 // FUNCTION: SHH360 0x82e419a0
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Saw_IdleToStalk";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Idle_ToStalk) // FUNCTION: SHH 0x10b60a80 // FUNCTION: SHH360 0x82e419c8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_ToStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_ToStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sOmni_Stalk, 0, 10, false); c.Nav_UpdateOmniBlend();) // FUNCTION: SHH 0x10b60b60 // FUNCTION: SHH 0x10b60b80 // FUNCTION: SHH 0x10b60ba0 // FUNCTION: SHH 0x10b60bc0 // FUNCTION: SHH360 0x82e3cbd0 // FUNCTION: SHH360 0x82e3cbd8 // FUNCTION: SHH360 0x82e3cbe8 // FUNCTION: SHH360 0x82e3cbf8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_ToStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if (c.stalkTarget != 0 && c.GetTurnSpeed() > 0.0f) { c.Rotate_FaceTarget(c.stalkTarget, c.GetTurnSpeed(), 0, 0.0f); }) // FUNCTION: SHH 0x10b60c00 // FUNCTION: SHH360 0x82e3cc40
SCRIPT_SEQUENCE_TICK(seq_Saw_Idle_ToStalk, char_script_Human) // FUNCTION: SHH 0x10b60c60 // FUNCTION: SHH360 0x82e3ccb0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Idle_ToStalk) // FUNCTION: SHH360 0x82e45c18



short sq_idx_Saw_Idle_FromStalk;
SCRIPT_SEQUENCE(seq_Saw_Idle_FromStalk, char_script_Human, "Saw_Idle_FromStalk", sq_idx_Saw_Idle_FromStalk) // FUNCTION: SHH 0x10b60c90 // FUNCTION: SHH360 0x82e45c68

SCRIPT_SEQUENCE_INIT(seq_Saw_Idle_FromStalk) // FUNCTION: SHH 0x10b60ce0 // FUNCTION: SHH360 0x82e41ab8
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Saw_StalkToIdle";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Idle_FromStalk) // FUNCTION: SHH 0x10b60d20 // FUNCTION: SHH360 0x82e41ae0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_FromStalk, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIdleStalkTransition = true;) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bIdleStalkTransition = false;) SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_FromStalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10b60e00 // FUNCTION: SHH 0x10b60e20 // FUNCTION: SHH 0x10b60e40 // FUNCTION: SHH 0x10b60e60 // FUNCTION: SHH360 0x82e3ccb8 // FUNCTION: SHH360 0x82e3ccc0 // FUNCTION: SHH360 0x82e3ccd0 // FUNCTION: SHH360 0x82e3cce0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Idle_FromStalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b60e90 // FUNCTION: SHH360 0x82e3ccf8
SCRIPT_SEQUENCE_TICK(seq_Saw_Idle_FromStalk, char_script_Human) // FUNCTION: SHH 0x10b60eb0 // FUNCTION: SHH360 0x82e3cd00

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Idle_FromStalk) // FUNCTION: SHH360 0x82e45cd0




short sq_idx_Saw_OmniNavF;
SCRIPT_SEQUENCE(seq_Saw_OmniNavF, char_script_Human, "Saw_OmniNavF", sq_idx_Saw_OmniNavF) // FUNCTION: SHH 0x10b60ee0 // FUNCTION: SHH360 0x82e45d20

SCRIPT_SEQUENCE_INIT(seq_Saw_OmniNavF) // FUNCTION: SHH 0x10b60f30 // FUNCTION: SHH360 0x82e41bd0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Saw_WalkF, ALX_Saw_WalkFR, ALX_Saw_WalkB, ALX_Saw_WalkFL, ALX_Saw_Idle, \t\t\t\t\t\t\t\t\tALX_Saw_RunF_v2, ALX_Saw_RunFR_v2, ALX_Saw_RunB, ALX_Saw_RunFL_v2, ALX_Saw_Idle";
	m_style = 12;




SCRIPT_SEQUENCE_EVENTS(seq_Saw_OmniNavF) // FUNCTION: SHH 0x10b60f80 // FUNCTION: SHH360 0x82e41c10
	SCRIPT_SEQUENCE_EVENT(seq_Saw_OmniNavF, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b61000 // FUNCTION: SHH360 0x82e3cd08
	SCRIPT_SEQUENCE_EVENT(seq_Saw_OmniNavF, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b61020 // FUNCTION: SHH360 0x82e3cd10
SCRIPT_SEQUENCE_TICK(seq_Saw_OmniNavF, char_script_Human) // FUNCTION: SHH 0x10b61040 // FUNCTION: SHH360 0x82e3cd18
	c.PlayBreathingSounds();
SCRIPT_SEQUENCE_INSTANCE(seq_Saw_OmniNavF) // FUNCTION: SHH360 0x82e45d88



short sq_idx_Saw_OmniNavB;
SCRIPT_SEQUENCE(seq_Saw_OmniNavB, char_script_Human, "Saw_OmniNavB", sq_idx_Saw_OmniNavB) // FUNCTION: SHH 0x10b61070 // FUNCTION: SHH360 0x82e45dd8

SCRIPT_SEQUENCE_INIT(seq_Saw_OmniNavB) // FUNCTION: SHH 0x10b610c0 // FUNCTION: SHH360 0x82e41cb8
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "ALX_Saw_WalkF, ALX_Saw_WalkBR, ALX_Saw_WalkB, ALX_Saw_WalkBL, ALX_Saw_Idle, \t\t\t\t\t\t\t\t\tALX_Saw_RunF_v2, ALX_Saw_RunBR, ALX_Saw_RunB, ALX_Saw_RunBL, ALX_Saw_Idle";
	m_style = 12;




SCRIPT_SEQUENCE_EVENTS(seq_Saw_OmniNavB) // FUNCTION: SHH 0x10b61110 // FUNCTION: SHH360 0x82e41cf8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_OmniNavB, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b61190 // FUNCTION: SHH360 0x82e3cd50
	SCRIPT_SEQUENCE_EVENT(seq_Saw_OmniNavB, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b611b0 // FUNCTION: SHH360 0x82e3cd58
SCRIPT_SEQUENCE_TICK(seq_Saw_OmniNavB, char_script_Human) // FUNCTION: SHH 0x10b611d0 // FUNCTION: SHH360 0x82e3cd60

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_OmniNavB) // FUNCTION: SHH360 0x82e45e40




short sq_idx_Saw_TurnL;
SCRIPT_SEQUENCE(seq_Saw_TurnL, char_script_Human, "Saw_TurnL", sq_idx_Saw_TurnL) // FUNCTION: SHH 0x10b61200 // FUNCTION: SHH360 0x82e45e90

SCRIPT_SEQUENCE_INIT(seq_Saw_TurnL) // FUNCTION: SHH 0x10b61250 // FUNCTION: SHH360 0x82e41da0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Saw_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnL) // FUNCTION: SHH 0x10b61290 // FUNCTION: SHH360 0x82e41dd8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b61350 // FUNCTION: SHH360 0x82e3cd68
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b61370 // FUNCTION: SHH360 0x82e3cd70


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b613a0 // FUNCTION: SHH360 0x82e3cd88


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b613d0 // FUNCTION: SHH360 0x82e3cda0
SCRIPT_SEQUENCE_TICK(seq_Saw_TurnL, char_script_Human) // FUNCTION: SHH 0x10b613f0 // FUNCTION: SHH360 0x82e3cda8

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnL) // FUNCTION: SHH360 0x82e45ef8



short sq_idx_Saw_TurnR;
SCRIPT_SEQUENCE(seq_Saw_TurnR, char_script_Human, "Saw_TurnR", sq_idx_Saw_TurnR) // FUNCTION: SHH 0x10b61420 // FUNCTION: SHH360 0x82e45f48

SCRIPT_SEQUENCE_INIT(seq_Saw_TurnR) // FUNCTION: SHH 0x10b61470 // FUNCTION: SHH360 0x82e41eb0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Saw_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnR) // FUNCTION: SHH 0x10b614b0 // FUNCTION: SHH360 0x82e41ee8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b61570 // FUNCTION: SHH360 0x82e3cdb0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b61590 // FUNCTION: SHH360 0x82e3cdb8


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b615c0 // FUNCTION: SHH360 0x82e3cdd0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b615f0 // FUNCTION: SHH360 0x82e3cde8
SCRIPT_SEQUENCE_TICK(seq_Saw_TurnR, char_script_Human) // FUNCTION: SHH 0x10b61610 // FUNCTION: SHH360 0x82e3cdf0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnR) // FUNCTION: SHH360 0x82e45fb0






























short sq_idx_Saw_TurnL90;
SCRIPT_SEQUENCE(seq_Saw_TurnL90, char_script_Human, "Saw_TurnL90", sq_idx_Saw_TurnL90) SCRIPT_SEQUENCE_INIT(seq_Saw_TurnL90) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Saw_TurnL90_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnL90) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL90, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL90, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(90 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Saw_TurnL90, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnL90) short sq_idx_Saw_TurnL180; // FUNCTION: SHH 0x10b61640 // FUNCTION: SHH 0x10b61690 // FUNCTION: SHH 0x10b616c0 // FUNCTION: SHH 0x10b617a0 // FUNCTION: SHH 0x10b617c0 // FUNCTION: SHH 0x10b617e0 // FUNCTION: SHH 0x10b61800 // FUNCTION: SHH 0x10b61830 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b61880 // FUNCTION: SHH360 0x82e46000 // FUNCTION: SHH360 0x82e41fc0 // FUNCTION: SHH360 0x82e41fe8 // FUNCTION: SHH360 0x82e3cdf8 // FUNCTION: SHH360 0x82e3ce00 // FUNCTION: SHH360 0x82e3ce08 // FUNCTION: SHH360 0x82e3ce10 // FUNCTION: SHH360 0x82e3ce20 // FUNCTION: SHH360 0x82e3ce90 // FUNCTION: SHH360 0x82e46068
SCRIPT_SEQUENCE(seq_Saw_TurnL180, char_script_Human, "Saw_TurnL180", sq_idx_Saw_TurnL180) SCRIPT_SEQUENCE_INIT(seq_Saw_TurnL180) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Saw_TurnL180_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnL180) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL180, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(180 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Saw_TurnL180, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnL180) short sq_idx_Saw_TurnR90; // FUNCTION: SHH 0x10b618b0 // FUNCTION: SHH 0x10b61900 // FUNCTION: SHH 0x10b61930 // FUNCTION: SHH 0x10b61a10 // FUNCTION: SHH 0x10b61a30 // FUNCTION: SHH 0x10b61a50 // FUNCTION: SHH 0x10b61a70 // FUNCTION: SHH 0x10b61aa0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b61af0 // FUNCTION: SHH360 0x82e460b8 // FUNCTION: SHH360 0x82e420d8 // FUNCTION: SHH360 0x82e42100 // FUNCTION: SHH360 0x82e3ce98 // FUNCTION: SHH360 0x82e3cea0 // FUNCTION: SHH360 0x82e3cea8 // FUNCTION: SHH360 0x82e3ceb0 // FUNCTION: SHH360 0x82e3cec0 // FUNCTION: SHH360 0x82e3cf30 // FUNCTION: SHH360 0x82e46120
SCRIPT_SEQUENCE(seq_Saw_TurnR90, char_script_Human, "Saw_TurnR90", sq_idx_Saw_TurnR90) SCRIPT_SEQUENCE_INIT(seq_Saw_TurnR90) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Saw_TurnR90_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnR90) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR90, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR90, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR90, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(-90 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Saw_TurnR90, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnR90) short sq_idx_Saw_TurnR180; // FUNCTION: SHH 0x10b61b20 // FUNCTION: SHH 0x10b61b70 // FUNCTION: SHH 0x10b61ba0 // FUNCTION: SHH 0x10b61c80 // FUNCTION: SHH 0x10b61ca0 // FUNCTION: SHH 0x10b61cc0 // FUNCTION: SHH 0x10b61ce0 // FUNCTION: SHH 0x10b61d10 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b61d60 // FUNCTION: SHH360 0x82e46170 // FUNCTION: SHH360 0x82e421f0 // FUNCTION: SHH360 0x82e42218 // FUNCTION: SHH360 0x82e3cf38 // FUNCTION: SHH360 0x82e3cf40 // FUNCTION: SHH360 0x82e3cf48 // FUNCTION: SHH360 0x82e3cf50 // FUNCTION: SHH360 0x82e3cf60 // FUNCTION: SHH360 0x82e3cfd0 // FUNCTION: SHH360 0x82e461d8
SCRIPT_SEQUENCE(seq_Saw_TurnR180, char_script_Human, "Saw_TurnR180", sq_idx_Saw_TurnR180) SCRIPT_SEQUENCE_INIT(seq_Saw_TurnR180) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Saw_TurnR180_Head"; SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnR180) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR180, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), int numTicks = c.GetAnimationLastFrame(c.CurSequence_GetIndex()); float degrees = (float)(-180 / numTicks); c.Rotate(degrees);) SCRIPT_SEQUENCE_TICK(seq_Saw_TurnR180, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnR180) // FUNCTION: SHH 0x10b61d90 // FUNCTION: SHH 0x10b61de0 // FUNCTION: SHH 0x10b61e10 // FUNCTION: SHH 0x10b61ef0 // FUNCTION: SHH 0x10b61f10 // FUNCTION: SHH 0x10b61f30 // FUNCTION: SHH 0x10b61f50 // FUNCTION: SHH 0x10b61f80 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x10b61fd0 // FUNCTION: SHH360 0x82e46228 // FUNCTION: SHH360 0x82e42308 // FUNCTION: SHH360 0x82e42330 // FUNCTION: SHH360 0x82e3cfd8 // FUNCTION: SHH360 0x82e3cfe0 // FUNCTION: SHH360 0x82e3cfe8 // FUNCTION: SHH360 0x82e3cff0 // FUNCTION: SHH360 0x82e3d000 // FUNCTION: SHH360 0x82e3d070 // FUNCTION: SHH360 0x82e46290






short sq_idx_Saw_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Saw_Omni_Stalk, char_script_Human, "Saw_Omni_Stalk", sq_idx_Saw_Omni_Stalk) // FUNCTION: SHH 0x10b62000 // FUNCTION: SHH360 0x82e462e0

SCRIPT_SEQUENCE_INIT(seq_Saw_Omni_Stalk) // FUNCTION: SHH 0x10b62050 // FUNCTION: SHH360 0x82e42420
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);


	m_animName = "ALX_Saw_StalkF, ALX_Saw_StalkR, ALX_Saw_StalkB, ALX_Saw_StalkL, ALX_Saw_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Omni_Stalk) // FUNCTION: SHH 0x10b62090 // FUNCTION: SHH360 0x82e42450
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Omni_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b62110 // FUNCTION: SHH360 0x82e3d078
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Omni_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b62130 // FUNCTION: SHH360 0x82e3d080
SCRIPT_SEQUENCE_TICK(seq_Saw_Omni_Stalk, char_script_Human) // FUNCTION: SHH 0x10b62150 // FUNCTION: SHH360 0x82e3d088

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Omni_Stalk) // FUNCTION: SHH360 0x82e46348




short sq_idx_Saw_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_Saw_TurnL_Stalk, char_script_Human, "Saw_TurnL_Stalk", sq_idx_Saw_TurnL_Stalk) // FUNCTION: SHH 0x10b62180 // FUNCTION: SHH360 0x82e46398

SCRIPT_SEQUENCE_INIT(seq_Saw_TurnL_Stalk) // FUNCTION: SHH 0x10b621d0 // FUNCTION: SHH360 0x82e424f8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Saw_Stalk_TurnL";

SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnL_Stalk) // FUNCTION: SHH 0x10b62210 // FUNCTION: SHH360 0x82e42530
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b622d0 // FUNCTION: SHH360 0x82e3d090
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b622f0 // FUNCTION: SHH360 0x82e3d098


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b62320 // FUNCTION: SHH360 0x82e3d0b0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnL_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b62350 // FUNCTION: SHH360 0x82e3d0c8
SCRIPT_SEQUENCE_TICK(seq_Saw_TurnL_Stalk, char_script_Human) // FUNCTION: SHH 0x10b62370 // FUNCTION: SHH360 0x82e3d0d0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnL_Stalk) // FUNCTION: SHH360 0x82e46400



short sq_idx_Saw_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_Saw_TurnR_Stalk, char_script_Human, "Saw_TurnR_Stalk", sq_idx_Saw_TurnR_Stalk) // FUNCTION: SHH 0x10b623a0 // FUNCTION: SHH360 0x82e46450

SCRIPT_SEQUENCE_INIT(seq_Saw_TurnR_Stalk) // FUNCTION: SHH 0x10b623f0 // FUNCTION: SHH360 0x82e42608
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "ALX_Saw_Stalk_TurnR";

SCRIPT_SEQUENCE_EVENTS(seq_Saw_TurnR_Stalk) // FUNCTION: SHH 0x10b62430 // FUNCTION: SHH360 0x82e42640
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR_Stalk, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b624f0 // FUNCTION: SHH360 0x82e3d0d8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10b62510 // FUNCTION: SHH360 0x82e3d0e0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR_Stalk, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10b62540 // FUNCTION: SHH360 0x82e3d0f8


	SCRIPT_SEQUENCE_EVENT(seq_Saw_TurnR_Stalk, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b62570 // FUNCTION: SHH360 0x82e3d110
SCRIPT_SEQUENCE_TICK(seq_Saw_TurnR_Stalk, char_script_Human) // FUNCTION: SHH 0x10b62590 // FUNCTION: SHH360 0x82e3d118

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_TurnR_Stalk) // FUNCTION: SHH360 0x82e464b8










short sq_idx_Saw_Equip;
SCRIPT_SEQUENCE(seq_Saw_Equip, char_script_Human, "Saw_Equip", sq_idx_Saw_Equip) // FUNCTION: SHH 0x10b625c0 // FUNCTION: SHH360 0x82e46508

SCRIPT_SEQUENCE_INIT(seq_Saw_Equip) // FUNCTION: SHH 0x10b62610 // FUNCTION: SHH360 0x82e42718
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Pipe_Draw";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Equip) // FUNCTION: SHH 0x10b62650 // FUNCTION: SHH360 0x82e42740
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Equip, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_Equip, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Item_EquipSelected(false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_Equip, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Saw_Equip, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Item_EquipSelected(false);) // FUNCTION: SHH 0x10b62790 // FUNCTION: SHH 0x10b627b0 // FUNCTION: SHH 0x10b627d0 // FUNCTION: SHH 0x10b627f0 // FUNCTION: SHH360 0x82e3d120 // FUNCTION: SHH360 0x82e3d128 // FUNCTION: SHH360 0x82e3d138 // FUNCTION: SHH360 0x82e3d140
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Equip, char_script_Human, TFrameRangeCondition condition(2, 5, -1), ) // FUNCTION: SHH 0x10b62810 // FUNCTION: SHH360 0x82e3d150
SCRIPT_SEQUENCE_TICK(seq_Saw_Equip, char_script_Human) // FUNCTION: SHH 0x10b62830 // FUNCTION: SHH360 0x82e3d158

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Equip) // FUNCTION: SHH360 0x82e46570



short sq_idx_Saw_Pack;
SCRIPT_SEQUENCE(seq_Saw_Pack, char_script_Human, "Saw_Pack", sq_idx_Saw_Pack) // FUNCTION: SHH 0x10b62860 // FUNCTION: SHH360 0x82e465c0

SCRIPT_SEQUENCE_INIT(seq_Saw_Pack) // FUNCTION: SHH 0x10b628b0 // FUNCTION: SHH360 0x82e42878
	m_defaultCategory.Set(_sqcat_idle);


	m_animName = "ALX_Pipe_Stow";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_Pack) // FUNCTION: SHH 0x10b628f0 // FUNCTION: SHH360 0x82e428a0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Pack, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_Pack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IV.PackTweenOut = true; c.bSawMotorIsOn = false; c.Item_UnequipSelected(false);) // FUNCTION: SHH 0x10b62990 // FUNCTION: SHH 0x10b629b0 // FUNCTION: SHH360 0x82e3d160 // FUNCTION: SHH360 0x82e3d168
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Pack, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b629f0 // FUNCTION: SHH360 0x82e3d188
SCRIPT_SEQUENCE_TICK(seq_Saw_Pack, char_script_Human) // FUNCTION: SHH 0x10b62a10 // FUNCTION: SHH360 0x82e3d190

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Pack) // FUNCTION: SHH360 0x82e46628









short sq_idx_Saw_GroundStomp;
SCRIPT_SEQUENCE(seq_Saw_GroundStomp, char_script_Human, "Saw_GroundStomp", sq_idx_Saw_GroundStomp) // FUNCTION: SHH 0x10b62a40 // FUNCTION: SHH360 0x82e46678

SCRIPT_SEQUENCE_INIT(seq_Saw_GroundStomp) // FUNCTION: SHH 0x10b62a90 // FUNCTION: SHH360 0x82e42968
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_animName = "alx_saw_groundstomp";



SCRIPT_SEQUENCE_EVENTS(seq_Saw_GroundStomp) // FUNCTION: SHH 0x10b62ad0 // FUNCTION: SHH360 0x82e429a0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b62d80 // FUNCTION: SHH360 0x82e3d198
	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f);) // FUNCTION: SHH 0x10b62da0 // FUNCTION: SHH360 0x82e3d1a0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b62df0 // FUNCTION: SHH360 0x82e3d1f0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10b62e20 // FUNCTION: SHH360 0x82e3d200
	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(11, 11, 0), c.PlayDialogLine("ESP", 0, true, true, 0);) // FUNCTION: SHH 0x10b62e40 // FUNCTION: SHH360 0x82e3d208


	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(12, 24, -1), ) // FUNCTION: SHH 0x10b62e70 // FUNCTION: SHH360 0x82e3d228
	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(25, 25, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.3f, 1.3f);) // FUNCTION: SHH 0x10b62e90 // FUNCTION: SHH360 0x82e3d230


	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(26, 26, 0), ) // FUNCTION: SHH 0x10b62ee0 // FUNCTION: SHH360 0x82e3d280
	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(27, 27, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f);) // FUNCTION: SHH 0x10b62f00 // FUNCTION: SHH360 0x82e3d288


	SCRIPT_SEQUENCE_EVENT(seq_Saw_GroundStomp, char_script_Human, TFrameRangeCondition condition(28, -1, -1), ) // FUNCTION: SHH 0x10b62f50 // FUNCTION: SHH360 0x82e3d2d8
SCRIPT_SEQUENCE_TICK(seq_Saw_GroundStomp, char_script_Human) // FUNCTION: SHH 0x10b62f70 // FUNCTION: SHH360 0x82e3d2e0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_GroundStomp) // FUNCTION: SHH360 0x82e466e0










short sq_idx_Saw_Swipe_OpenerL;
SCRIPT_SEQUENCE(seq_Saw_Swipe_OpenerL, char_script_Human, "Saw_Swipe_OpenerL", sq_idx_Saw_Swipe_OpenerL) // FUNCTION: SHH 0x10b62fa0 // FUNCTION: SHH360 0x82e46730

SCRIPT_SEQUENCE_INIT(seq_Saw_Swipe_OpenerL) // FUNCTION: SHH 0x10b62ff0 // FUNCTION: SHH360 0x82e42c18
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_SwipeL_Opener";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_Swipe_OpenerL) // FUNCTION: SHH 0x10b63060 // FUNCTION: SHH360 0x82e42c78
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b634c0 // FUNCTION: SHH360 0x82e3d2e8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawSwipe", 0.0f, 0.0f, 0.0f, false, 60.0f); }) // FUNCTION: SHH 0x10b634e0 // FUNCTION: SHH360 0x82e3d2f0




	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b63770 // FUNCTION: SHH360 0x82e3d4d8

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b637a0 // FUNCTION: SHH360 0x82e3d4e8


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(0, 5, -1), c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x10b637d0 // FUNCTION: SHH360 0x82e3d4f8

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(6, 11, -1), c.Anim_SetSpeed(0.6f, 0);) // FUNCTION: SHH 0x10b63800 // FUNCTION: SHH360 0x82e3d510

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(12, 14, -1), c.Anim_SetSpeed(0.4f, 0);) // FUNCTION: SHH 0x10b63830 // FUNCTION: SHH360 0x82e3d528

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(15, 17, -1), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10b63860 // FUNCTION: SHH360 0x82e3d540

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(18, 18, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b63890 // FUNCTION: SHH360 0x82e3d558

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(19, 24, -1), ) // FUNCTION: SHH 0x10b638c0 // FUNCTION: SHH360 0x82e3d570
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(25, 25, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b638e0 // FUNCTION: SHH360 0x82e3d578


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(26, 34, -1), ) // FUNCTION: SHH 0x10b63930 // FUNCTION: SHH360 0x82e3d5e8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b63950 // FUNCTION: SHH360 0x82e3d5f0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(36, 44, -1), ) // FUNCTION: SHH 0x10b63980 // FUNCTION: SHH360 0x82e3d600
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(45, 50, -1), c.AI_Blend(c.gbCommand_WasOn(5, 15, 0, 2), sq_idx_Saw_Swipe_LinkerR, 0, 10, false, 24); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10b639a0 // FUNCTION: SHH360 0x82e3d608


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_OpenerL, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10b63a10 // FUNCTION: SHH360 0x82e3d698
SCRIPT_SEQUENCE_TICK(seq_Saw_Swipe_OpenerL, char_script_Human) // FUNCTION: SHH 0x10b63a30 // FUNCTION: SHH360 0x82e3d6a0
	c.Melee_OfferPerfectDefense("Dodge_BL", 25, 28, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Swipe_OpenerL) // FUNCTION: SHH360 0x82e46798



short sq_idx_Saw_Swipe_LinkerR;
SCRIPT_SEQUENCE(seq_Saw_Swipe_LinkerR, char_script_Human, "Saw_Swipe_LinkerR", sq_idx_Saw_Swipe_LinkerR) // FUNCTION: SHH 0x10b63a70 // FUNCTION: SHH360 0x82e467e8

SCRIPT_SEQUENCE_INIT(seq_Saw_Swipe_LinkerR) // FUNCTION: SHH 0x10b63ac0 // FUNCTION: SHH360 0x82e43088
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_SwipeR_Combo";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_Swipe_LinkerR) // FUNCTION: SHH 0x10b63b20 // FUNCTION: SHH360 0x82e430d8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b63ee0 // FUNCTION: SHH360 0x82e3d6e8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawSwipe", 0.0f, 0.0f, 0.0f, false, 60.0f); }) // FUNCTION: SHH 0x10b63f00 // FUNCTION: SHH360 0x82e3d6f0




	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b64190 // FUNCTION: SHH360 0x82e3d8d8


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b641c0 // FUNCTION: SHH360 0x82e3d8e8


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(0, 5, -1), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x10b641f0 // FUNCTION: SHH360 0x82e3d8f8

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(6, 10, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10b64220 // FUNCTION: SHH360 0x82e3d910

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(11, 12, -1), c.Anim_SetSpeed(0.35f, 0);) // FUNCTION: SHH 0x10b64250 // FUNCTION: SHH360 0x82e3d928

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(13, 15, -1), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x10b64280 // FUNCTION: SHH360 0x82e3d940

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b642b0 // FUNCTION: SHH360 0x82e3d958

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10b642e0 // FUNCTION: SHH360 0x82e3d970
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(20, 20, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b64300 // FUNCTION: SHH360 0x82e3d978


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(21, 29, -1), ) // FUNCTION: SHH 0x10b64350 // FUNCTION: SHH360 0x82e3d9e8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER); c.Inventory_EnableOffensive(false, false); if (c.AI_GetTargetCharClass() == 14 || c.AI_GetTargetCharClass() == 12) { c.AI_Blend(c.gbCommand_WasOn(4, 25, 0, 2), sq_idx_Saw_HeavyEnder_Attempt_Low, 10, 10, false, 24); } else { c.AI_Blend(c.gbCommand_WasOn(4, 25, 0, 2), sq_idx_Saw_HeavyEnder_Attempt, 10, 10, false, 24); }) // FUNCTION: SHH 0x10b64370 // FUNCTION: SHH360 0x82e3d9f0






	SCRIPT_SEQUENCE_EVENT(seq_Saw_Swipe_LinkerR, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b64430 // FUNCTION: SHH360 0x82e3dac0
SCRIPT_SEQUENCE_TICK(seq_Saw_Swipe_LinkerR, char_script_Human) // FUNCTION: SHH 0x10b64450 // FUNCTION: SHH360 0x82e3dac8
	c.Melee_OfferPerfectDefense("Dodge_B", 20, 22, 10);

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Swipe_LinkerR) // FUNCTION: SHH360 0x82e46850



short sq_idx_Saw_HeavyEnder_Attempt;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Attempt, char_script_Human, "Saw_HeavyEnder_Attempt", sq_idx_Saw_HeavyEnder_Attempt) // FUNCTION: SHH 0x10b64490 // FUNCTION: SHH360 0x82e468a0

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Attempt) // FUNCTION: SHH 0x10b644e0 // FUNCTION: SHH360 0x82e43450
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_Heavy_Attempt";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Attempt) // FUNCTION: SHH 0x10b64540 // FUNCTION: SHH360 0x82e434a0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b64810 // FUNCTION: SHH360 0x82e3db10
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10b64830 // FUNCTION: SHH360 0x82e3db18
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bSawInHeavyAttack = false; c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b64850 // FUNCTION: SHH360 0x82e3db20


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.giCommand_On(4, 0) > 0) { c.Blend(sq_idx_Saw_HeavyEnder_Miss, 0, 10, false); } else { c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false); }) // FUNCTION: SHH 0x10b64880 // FUNCTION: SHH360 0x82e3db38






	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10b648e0 // FUNCTION: SHH360 0x82e3dba0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(16, 20, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10b64910 // FUNCTION: SHH360 0x82e3dbb8

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(21, 21, 0), int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER);) // FUNCTION: SHH 0x10b64940 // FUNCTION: SHH360 0x82e3dbd0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(22, 30, -1),
		c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f);
		c.PlayRumble("FallHeavy", 0.4f, 0.0f, 0.0f, false, 60.0f);
		c.Anim_SetSpeed(0.35f, 0);) // FUNCTION: SHH 0x10b64b50 // FUNCTION: SHH360 0x82e3dd38
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(31, 34, -1),
		c.StopRumble("FallHeavy");
		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b64be0 // FUNCTION: SHH360 0x82e3ddd8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(35, 35, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b64c20 // FUNCTION: SHH360 0x82e3de28



	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt, char_script_Human, TFrameRangeCondition condition(36, 50, -1), ) // FUNCTION: SHH 0x10b64c70 // FUNCTION: SHH360 0x82e3de98
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Attempt, char_script_Human) // FUNCTION: SHH 0x10b64c90 // FUNCTION: SHH360 0x82e3dea0
	if (c.giCommand_On(4, 0) <= 0 && !c.Target_IsSqCat(_sqcat_stunned, -1)) { int iCurrFrame = c.Sequence_GetTick(0); c.StopRumble("FallHeavy"); if (iCurrFrame < 22) { c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false); } else { c.Anim_SetSpeed(1.0f, 0); } } c.Melee_OfferPerfectDefense("Dodge_BR", 35, 36, 30);











SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Attempt) // FUNCTION: SHH360 0x82e46908



short sq_idx_Saw_HeavyEnder_Attempt_Low;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, "Saw_HeavyEnder_Attempt_Low", sq_idx_Saw_HeavyEnder_Attempt_Low) // FUNCTION: SHH 0x10b64d40 // FUNCTION: SHH360 0x82e46958

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Attempt_Low) // FUNCTION: SHH 0x10b64d90 // FUNCTION: SHH360 0x82e47990
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charFeral"));
	m_ScriptBinds.Add(TString("charLurker"));
	m_animName = "ALX_Saw_Heavy_Attempt_Low";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Attempt_Low) // FUNCTION: SHH 0x10b64e80 // FUNCTION: SHH360 0x82e43740
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b65100 // FUNCTION: SHH360 0x82e3df78
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10b65120 // FUNCTION: SHH360 0x82e3df80
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bSawInHeavyAttack = false; c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b65140 // FUNCTION: SHH360 0x82e3df88


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.giCommand_On(4, 0) > 0) { c.Blend(sq_idx_Saw_HeavyEnder_Miss, 0, 10, false); } else { c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false); }) // FUNCTION: SHH 0x10b65170 // FUNCTION: SHH360 0x82e3dfa0






	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10b651d0 // FUNCTION: SHH360 0x82e3e008

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TFrameRangeCondition condition(16, 21, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10b65200 // FUNCTION: SHH360 0x82e3e020

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TFrameRangeCondition condition(22, 30, -1), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.PlayRumble("FallHeavy", 0.4f, 0.0f, 0.0f, false, 60.0f); c.Anim_SetSpeed(0.35f, 0);) // FUNCTION: SHH 0x10b65230 // FUNCTION: SHH360 0x82e3e038




	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TFrameRangeCondition condition(31, 34, -1),
		c.StopRumble("FallHeavy");
		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b654b0 // FUNCTION: SHH360 0x82e3e208
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b654f0 // FUNCTION: SHH360 0x82e3e258


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human, TFrameRangeCondition condition(36, 50, -1), ) // FUNCTION: SHH 0x10b65520 // FUNCTION: SHH360 0x82e3e268
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Attempt_Low, char_script_Human) // FUNCTION: SHH 0x10b65540 // FUNCTION: SHH360 0x82e3e270
	if (c.giCommand_On(4, 0) <= 0) { int tick = c.Sequence_GetTick(0); c.StopRumble("FallHeavy"); if (tick < 22) { c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false); } else { c.Anim_SetSpeed(1.0f, 0); } } c.Melee_OfferPerfectDefense("Dodge_BLR", 35, 36, 30);











SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Attempt_Low) // FUNCTION: SHH360 0x82e469c0




short sq_idx_Saw_HeavyEnder_Miss;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Miss, char_script_Human, "Saw_HeavyEnder_Miss", sq_idx_Saw_HeavyEnder_Miss) // FUNCTION: SHH 0x10b655e0 // FUNCTION: SHH360 0x82e46a10

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Miss) // FUNCTION: SHH 0x10b65630 // FUNCTION: SHH360 0x82e43998
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "GA_ALX_Saw_Heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Miss) // FUNCTION: SHH 0x10b65670 // FUNCTION: SHH360 0x82e439c0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Miss, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b65790 // FUNCTION: SHH360 0x82e3e330
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Miss, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy_Out", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true;) // FUNCTION: SHH 0x10b657b0 // FUNCTION: SHH360 0x82e3e338




	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Miss, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bSawInHeavyAttack = false;) // FUNCTION: SHH 0x10b65800 // FUNCTION: SHH360 0x82e3e398
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Miss, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) // FUNCTION: SHH 0x10b65820 // FUNCTION: SHH360 0x82e3e3a8


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Miss, char_script_Human, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x10b65850 // FUNCTION: SHH360 0x82e3e3c8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Miss, char_script_Human, TFrameRangeCondition condition(25, 25, 0), TVector vDir; c.AI_GetFacingToTarget(vDir); float fAngle = c.AI_GetAngleToFacing(vDir); if (fAngle <= -80.0) { c.Rotate_FaceTarget(c.stalkTarget, 200.0f, 0, 0.0f); if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) { c.Blend(sq_idx_Saw_Swipe_OpenerL, 0, 10, false); } } else if (fAngle >= 80.0) { c.Rotate_FaceTarget(c.stalkTarget, 200.0f, 0, 0.0f); if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) { c.Blend(sq_idx_Saw_Swipe_LinkerR, 0, 10, false); } }) // FUNCTION: SHH 0x10b65870 // FUNCTION: SHH360 0x82e3e3d0















SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Miss, char_script_Human) // FUNCTION: SHH 0x10b659a0 // FUNCTION: SHH360 0x82e3e500

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Miss) // FUNCTION: SHH360 0x82e46a78




short sq_idx_Saw_HeavyEnder_Out;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Out, char_script_Human, "Saw_HeavyEnder_Out", sq_idx_Saw_HeavyEnder_Out) // FUNCTION: SHH 0x10b659d0 // FUNCTION: SHH360 0x82e46ac8

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Out) // FUNCTION: SHH 0x10b65a20 // FUNCTION: SHH360 0x82e43b00
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "ALX_Saw_Heavy_Out";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Out) // FUNCTION: SHH 0x10b65a60 // FUNCTION: SHH360 0x82e43b28
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b65c80 // FUNCTION: SHH360 0x82e3e508
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy_Out", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f);) // FUNCTION: SHH 0x10b65ca0 // FUNCTION: SHH360 0x82e3e510

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b65cf0 // FUNCTION: SHH360 0x82e3e540


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b65d20 // FUNCTION: SHH360 0x82e3e550


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TFrameRangeCondition condition(0, 6, -1), ) // FUNCTION: SHH 0x10b65d50 // FUNCTION: SHH360 0x82e3e560
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TFrameRangeCondition condition(7, 7, 0), c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop);) // FUNCTION: SHH 0x10b65d70 // FUNCTION: SHH360 0x82e3e568


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TFrameRangeCondition condition(8, 34, -1), ) // FUNCTION: SHH 0x10b65db0 // FUNCTION: SHH360 0x82e3e5a8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10b65dd0 // FUNCTION: SHH360 0x82e3e5b0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Out, char_script_Human, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x10b65e10 // FUNCTION: SHH360 0x82e3e5f8
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Out, char_script_Human) // FUNCTION: SHH 0x10b65e30 // FUNCTION: SHH360 0x82e3e600

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Out) // FUNCTION: SHH360 0x82e46b30











































short sq_idx_Saw_HeavyEnder_GA;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_GA, char_script_Human, "Saw_HeavyEnder_GA", sq_idx_Saw_HeavyEnder_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_GA) m_ScriptBinds.Add(TString("charAlex")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "GA_ALX_Saw_Heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); })
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release();)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_GA) short sq_idx_Saw_HeavyEnder_Axehead_GA; // FUNCTION: SHH 0x10b65e60 // FUNCTION: SHH 0x10b65eb0 // FUNCTION: SHH 0x10b65f70 // FUNCTION: SHH 0x10b66050 // FUNCTION: SHH 0x10b66070 // FUNCTION: SHH 0x10b663d0 // FUNCTION: SHH 0x10b66460 // FUNCTION: SHH 0x10b66490 // FUNCTION: SHH 0x10b664b0 // FUNCTION: SHH360 0x82e46b80 // FUNCTION: SHH360 0x82e47a58 // FUNCTION: SHH360 0x82e43d28 // FUNCTION: SHH360 0x82e3e608 // FUNCTION: SHH360 0x82e3e610 // FUNCTION: SHH360 0x82e3e8d8 // FUNCTION: SHH360 0x82e3e930 // FUNCTION: SHH360 0x82e3e950 // FUNCTION: SHH360 0x82e3e958 // FUNCTION: SHH360 0x82e46be8
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human, "Saw_HeavyEnder_Axehead_GA", sq_idx_Saw_HeavyEnder_Axehead_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Axehead_GA) m_ScriptBinds.Add(TString("charAxehead")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_ahd_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Axehead_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); })
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release();)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Axehead_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Axehead_GA) short sq_idx_Saw_HeavyEnder_Feral_GA; // FUNCTION: SHH 0x10b664e0 // FUNCTION: SHH 0x10b66530 // FUNCTION: SHH 0x10b665f0 // FUNCTION: SHH 0x10b666d0 // FUNCTION: SHH 0x10b666f0 // FUNCTION: SHH 0x10b66a50 // FUNCTION: SHH 0x10b66ae0 // FUNCTION: SHH 0x10b66b10 // FUNCTION: SHH 0x10b66b30 // FUNCTION: SHH360 0x82e46c38 // FUNCTION: SHH360 0x82e47af0 // FUNCTION: SHH360 0x82e43e18 // FUNCTION: SHH360 0x82e3e960 // FUNCTION: SHH360 0x82e3e968 // FUNCTION: SHH360 0x82e3ec30 // FUNCTION: SHH360 0x82e3ec88 // FUNCTION: SHH360 0x82e3eca8 // FUNCTION: SHH360 0x82e3ecb0 // FUNCTION: SHH360 0x82e46ca0
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Feral_GA, char_script_Human, "Saw_HeavyEnder_Feral_GA", sq_idx_Saw_HeavyEnder_Feral_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Feral_GA) m_ScriptBinds.Add(TString("charFeral")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_frl_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Feral_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); })
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release();)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Feral_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Feral_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Feral_GA) short sq_idx_Saw_HeavyEnder_Lurker_GA; // FUNCTION: SHH 0x10b66b60 // FUNCTION: SHH 0x10b66bb0 // FUNCTION: SHH 0x10b66c70 // FUNCTION: SHH 0x10b66d50 // FUNCTION: SHH 0x10b66d70 // FUNCTION: SHH 0x10b670d0 // FUNCTION: SHH 0x10b67160 // FUNCTION: SHH 0x10b67190 // FUNCTION: SHH 0x10b671b0 // FUNCTION: SHH360 0x82e46cf0 // FUNCTION: SHH360 0x82e47b88 // FUNCTION: SHH360 0x82e43f08 // FUNCTION: SHH360 0x82e3ecb8 // FUNCTION: SHH360 0x82e3ecc0 // FUNCTION: SHH360 0x82e3ef88 // FUNCTION: SHH360 0x82e3efe0 // FUNCTION: SHH360 0x82e3f000 // FUNCTION: SHH360 0x82e3f008 // FUNCTION: SHH360 0x82e46d58
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human, "Saw_HeavyEnder_Lurker_GA", sq_idx_Saw_HeavyEnder_Lurker_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Lurker_GA) m_ScriptBinds.Add(TString("charLurker")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_lrk_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Lurker_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); })
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release();)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Lurker_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Lurker_GA) short sq_idx_Saw_HeavyEnder_NeedlerL_GA; // FUNCTION: SHH 0x10b671e0 // FUNCTION: SHH 0x10b67230 // FUNCTION: SHH 0x10b672f0 // FUNCTION: SHH 0x10b673d0 // FUNCTION: SHH 0x10b673f0 // FUNCTION: SHH 0x10b67750 // FUNCTION: SHH 0x10b677e0 // FUNCTION: SHH 0x10b67810 // FUNCTION: SHH 0x10b67830 // FUNCTION: SHH360 0x82e46da8 // FUNCTION: SHH360 0x82e47c20 // FUNCTION: SHH360 0x82e43ff8 // FUNCTION: SHH360 0x82e3f010 // FUNCTION: SHH360 0x82e3f018 // FUNCTION: SHH360 0x82e3f2e0 // FUNCTION: SHH360 0x82e3f338 // FUNCTION: SHH360 0x82e3f358 // FUNCTION: SHH360 0x82e3f360 // FUNCTION: SHH360 0x82e46e10
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human, "Saw_HeavyEnder_NeedlerL_GA", sq_idx_Saw_HeavyEnder_NeedlerL_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_NeedlerL_GA) m_ScriptBinds.Add(TString("charNeedler")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_ndl_r_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_NeedlerL_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); })
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release();)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_NeedlerL_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_NeedlerL_GA) short sq_idx_Saw_HeavyEnder_NeedlerR_GA; // FUNCTION: SHH 0x10b67860 // FUNCTION: SHH 0x10b678b0 // FUNCTION: SHH 0x10b67970 // FUNCTION: SHH 0x10b67a50 // FUNCTION: SHH 0x10b67a70 // FUNCTION: SHH 0x10b67dd0 // FUNCTION: SHH 0x10b67e60 // FUNCTION: SHH 0x10b67e90 // FUNCTION: SHH 0x10b67eb0 // FUNCTION: SHH360 0x82e46e60 // FUNCTION: SHH360 0x82e47cb8 // FUNCTION: SHH360 0x82e440e8 // FUNCTION: SHH360 0x82e3f368 // FUNCTION: SHH360 0x82e3f370 // FUNCTION: SHH360 0x82e3f638 // FUNCTION: SHH360 0x82e3f690 // FUNCTION: SHH360 0x82e3f6b0 // FUNCTION: SHH360 0x82e3f6b8 // FUNCTION: SHH360 0x82e46ec8
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human, "Saw_HeavyEnder_NeedlerR_GA", sq_idx_Saw_HeavyEnder_NeedlerR_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_NeedlerR_GA) m_ScriptBinds.Add(TString("charNeedler")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_ndl_l_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_NeedlerR_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); })
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release();)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_NeedlerR_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_NeedlerR_GA) short sq_idx_Saw_HeavyEnder_Nurse_GA; // FUNCTION: SHH 0x10b67ee0 // FUNCTION: SHH 0x10b67f30 // FUNCTION: SHH 0x10b67ff0 // FUNCTION: SHH 0x10b680d0 // FUNCTION: SHH 0x10b680f0 // FUNCTION: SHH 0x10b68450 // FUNCTION: SHH 0x10b684e0 // FUNCTION: SHH 0x10b68510 // FUNCTION: SHH 0x10b68530 // FUNCTION: SHH360 0x82e46f18 // FUNCTION: SHH360 0x82e47d50 // FUNCTION: SHH360 0x82e441d8 // FUNCTION: SHH360 0x82e3f6c0 // FUNCTION: SHH360 0x82e3f6c8 // FUNCTION: SHH360 0x82e3f990 // FUNCTION: SHH360 0x82e3f9e8 // FUNCTION: SHH360 0x82e3fa08 // FUNCTION: SHH360 0x82e3fa10 // FUNCTION: SHH360 0x82e46f80
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human, "Saw_HeavyEnder_Nurse_GA", sq_idx_Saw_HeavyEnder_Nurse_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Nurse_GA) m_ScriptBinds.Add(TString("charNurse")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_nrs_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Nurse_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); })
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release();)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Nurse_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Nurse_GA) short sq_idx_Saw_HeavyEnder_Siam_GA; // FUNCTION: SHH 0x10b68560 // FUNCTION: SHH 0x10b685b0 // FUNCTION: SHH 0x10b68670 // FUNCTION: SHH 0x10b68750 // FUNCTION: SHH 0x10b68770 // FUNCTION: SHH 0x10b68ad0 // FUNCTION: SHH 0x10b68b60 // FUNCTION: SHH 0x10b68b90 // FUNCTION: SHH 0x10b68bb0 // FUNCTION: SHH360 0x82e46fd0 // FUNCTION: SHH360 0x82e47de8 // FUNCTION: SHH360 0x82e442c8 // FUNCTION: SHH360 0x82e3fa18 // FUNCTION: SHH360 0x82e3fa20 // FUNCTION: SHH360 0x82e3fce8 // FUNCTION: SHH360 0x82e3fd40 // FUNCTION: SHH360 0x82e3fd60 // FUNCTION: SHH360 0x82e3fd68 // FUNCTION: SHH360 0x82e47038
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Siam_GA, char_script_Human, "Saw_HeavyEnder_Siam_GA", sq_idx_Saw_HeavyEnder_Siam_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Siam_GA) m_ScriptBinds.Add(TString("charSiam")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_sam_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Siam_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Siam_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Siam_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); })
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Siam_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release();)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Siam_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Siam_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Siam_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Siam_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Siam_GA) short sq_idx_Saw_HeavyEnder_Smog_GA; // FUNCTION: SHH 0x10b68be0 // FUNCTION: SHH 0x10b68c30 // FUNCTION: SHH 0x10b68cf0 // FUNCTION: SHH 0x10b68dd0 // FUNCTION: SHH 0x10b68df0 // FUNCTION: SHH 0x10b69150 // FUNCTION: SHH 0x10b691e0 // FUNCTION: SHH 0x10b69210 // FUNCTION: SHH 0x10b69230 // FUNCTION: SHH360 0x82e47088 // FUNCTION: SHH360 0x82e47e80 // FUNCTION: SHH360 0x82e443b8 // FUNCTION: SHH360 0x82e3fd70 // FUNCTION: SHH360 0x82e3fd78 // FUNCTION: SHH360 0x82e40040 // FUNCTION: SHH360 0x82e40098 // FUNCTION: SHH360 0x82e400b8 // FUNCTION: SHH360 0x82e400c0 // FUNCTION: SHH360 0x82e470f0
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Smog_GA, char_script_Human, "Saw_HeavyEnder_Smog_GA", sq_idx_Saw_HeavyEnder_Smog_GA) SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Smog_GA) m_ScriptBinds.Add(TString("charSmog")); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_heavyAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ga_alx_saw_smg_heavy"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Smog_GA) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GA, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawThrustLoop, 1.0f); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawFleshLoop, 1.0f); } int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy_Cycle", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.bSawInHeavyAttack = true; c.Grapple_Grab(true, false, false); c.PlayRumble("FallHeavy", 1.6f, 0.0f, 0.0f, false, 60.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.PlayRumble("SawLoop", 0.0f, 0.0f, 0.0f, false, 60.0f); })
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release();)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.StopRumble("FallHeavy"); c.ClearImmunity(0); c.bSawInHeavyAttack = false; c.Grapple_Release(); c.SoundStop(c.sfxSawThrustLoop); c.SoundStop(c.sfxSawFleshLoop); c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER);)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GA, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Saw_HeavyEnder_Out, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GA, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Smog_GA, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Smog_GA) // FUNCTION: SHH 0x10b69260 // FUNCTION: SHH 0x10b692b0 // FUNCTION: SHH 0x10b69370 // FUNCTION: SHH 0x10b69450 // FUNCTION: SHH 0x10b69470 // FUNCTION: SHH 0x10b697d0 // FUNCTION: SHH 0x10b69860 // FUNCTION: SHH 0x10b69890 // FUNCTION: SHH 0x10b698b0 // FUNCTION: SHH360 0x82e47140 // FUNCTION: SHH360 0x82e47f18 // FUNCTION: SHH360 0x82e444a8 // FUNCTION: SHH360 0x82e400c8 // FUNCTION: SHH360 0x82e400d0 // FUNCTION: SHH360 0x82e40398 // FUNCTION: SHH360 0x82e403f0 // FUNCTION: SHH360 0x82e40410 // FUNCTION: SHH360 0x82e40418 // FUNCTION: SHH360 0x82e471a8
short sq_idx_Saw_Counter_Up;
SCRIPT_SEQUENCE(seq_Saw_Counter_Up, char_script_Human, "Saw_Counter_Up", sq_idx_Saw_Counter_Up) // FUNCTION: SHH 0x10b698e0 // FUNCTION: SHH360 0x82e471f8

SCRIPT_SEQUENCE_INIT(seq_Saw_Counter_Up) // FUNCTION: SHH 0x10b69930 // FUNCTION: SHH360 0x82e44598
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_CounterU";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_Counter_Up) // FUNCTION: SHH 0x10b69990 // FUNCTION: SHH360 0x82e445e8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b69ba0 // FUNCTION: SHH360 0x82e40420
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER);) // FUNCTION: SHH 0x10b69bc0 // FUNCTION: SHH360 0x82e40428


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b69e00 // FUNCTION: SHH360 0x82e405b8


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TFrameRangeCondition condition(0, 20, 10), ) // FUNCTION: SHH 0x10b69e30 // FUNCTION: SHH360 0x82e405c8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TFrameRangeCondition condition(21, 21, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b69e50 // FUNCTION: SHH360 0x82e405d0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TFrameRangeCondition condition(22, 25, -1), ) // FUNCTION: SHH 0x10b69e80 // FUNCTION: SHH360 0x82e405e0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b69ea0 // FUNCTION: SHH360 0x82e405e8



	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Up, char_script_Human, TFrameRangeCondition condition(27, -1, -1), ) // FUNCTION: SHH 0x10b69ef0 // FUNCTION: SHH360 0x82e40640
SCRIPT_SEQUENCE_TICK(seq_Saw_Counter_Up, char_script_Human) // FUNCTION: SHH 0x10b69f10 // FUNCTION: SHH360 0x82e40648
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Counter_Up) // FUNCTION: SHH360 0x82e47260



short sq_idx_Saw_Counter_Down;
SCRIPT_SEQUENCE(seq_Saw_Counter_Down, char_script_Human, "Saw_Counter_Down", sq_idx_Saw_Counter_Down) // FUNCTION: SHH 0x10b69f80 // FUNCTION: SHH360 0x82e472b0

SCRIPT_SEQUENCE_INIT(seq_Saw_Counter_Down) // FUNCTION: SHH 0x10b69fd0 // FUNCTION: SHH360 0x82e447d8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_CounterD";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_Counter_Down) // FUNCTION: SHH 0x10b6a030 // FUNCTION: SHH360 0x82e44828
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6a240 // FUNCTION: SHH360 0x82e406b8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER);) // FUNCTION: SHH 0x10b6a260 // FUNCTION: SHH360 0x82e406c0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6a4a0 // FUNCTION: SHH360 0x82e40850


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10b6a4d0 // FUNCTION: SHH360 0x82e40860
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TFrameRangeCondition condition(21, 21, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b6a4f0 // FUNCTION: SHH360 0x82e40868


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TFrameRangeCondition condition(22, 25, -1), ) // FUNCTION: SHH 0x10b6a520 // FUNCTION: SHH360 0x82e40878
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b6a540 // FUNCTION: SHH360 0x82e40880



	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Down, char_script_Human, TFrameRangeCondition condition(27, -1, -1), ) // FUNCTION: SHH 0x10b6a590 // FUNCTION: SHH360 0x82e408d8
SCRIPT_SEQUENCE_TICK(seq_Saw_Counter_Down, char_script_Human) // FUNCTION: SHH 0x10b6a5b0 // FUNCTION: SHH360 0x82e408e0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Counter_Down) // FUNCTION: SHH360 0x82e47318



short sq_idx_Saw_Counter_Left;
SCRIPT_SEQUENCE(seq_Saw_Counter_Left, char_script_Human, "Saw_Counter_Left", sq_idx_Saw_Counter_Left) // FUNCTION: SHH 0x10b6a620 // FUNCTION: SHH360 0x82e47368

SCRIPT_SEQUENCE_INIT(seq_Saw_Counter_Left) // FUNCTION: SHH 0x10b6a670 // FUNCTION: SHH360 0x82e44a10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_CounterR";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_Counter_Left) // FUNCTION: SHH 0x10b6a6d0 // FUNCTION: SHH360 0x82e44a60
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6a8e0 // FUNCTION: SHH360 0x82e40950
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER);) // FUNCTION: SHH 0x10b6a900 // FUNCTION: SHH360 0x82e40958


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6ab40 // FUNCTION: SHH360 0x82e40ae8


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TFrameRangeCondition condition(0, 27, -1), ) // FUNCTION: SHH 0x10b6ab70 // FUNCTION: SHH360 0x82e40af8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TFrameRangeCondition condition(28, 28, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b6ab90 // FUNCTION: SHH360 0x82e40b00


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TFrameRangeCondition condition(29, 33, -1), ) // FUNCTION: SHH 0x10b6abc0 // FUNCTION: SHH360 0x82e40b10
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TFrameRangeCondition condition(34, 34, 0), c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b6abe0 // FUNCTION: SHH360 0x82e40b18



	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Left, char_script_Human, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x10b6ac30 // FUNCTION: SHH360 0x82e40b70
SCRIPT_SEQUENCE_TICK(seq_Saw_Counter_Left, char_script_Human) // FUNCTION: SHH 0x10b6ac50 // FUNCTION: SHH360 0x82e40b78
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Counter_Left) // FUNCTION: SHH360 0x82e473d0



short sq_idx_Saw_Counter_Right;
SCRIPT_SEQUENCE(seq_Saw_Counter_Right, char_script_Human, "Saw_Counter_Right", sq_idx_Saw_Counter_Right) // FUNCTION: SHH 0x10b6acc0 // FUNCTION: SHH360 0x82e47420

SCRIPT_SEQUENCE_INIT(seq_Saw_Counter_Right) // FUNCTION: SHH 0x10b6ad10 // FUNCTION: SHH360 0x82e44c48
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_CounterL";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Saw_Counter_Right) // FUNCTION: SHH 0x10b6ad70 // FUNCTION: SHH360 0x82e44c98
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6af80 // FUNCTION: SHH360 0x82e40be8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER);) // FUNCTION: SHH 0x10b6afa0 // FUNCTION: SHH360 0x82e40bf0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6b1e0 // FUNCTION: SHH360 0x82e40d80


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TFrameRangeCondition condition(0, 22, -1), ) // FUNCTION: SHH 0x10b6b210 // FUNCTION: SHH360 0x82e40d90
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TFrameRangeCondition condition(23, 23, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b6b230 // FUNCTION: SHH360 0x82e40d98


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TFrameRangeCondition condition(24, 27, -1), ) // FUNCTION: SHH 0x10b6b260 // FUNCTION: SHH360 0x82e40da8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TFrameRangeCondition condition(28, 28, 0), c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.FX_SendEvent(c.fxSawEngineSpark, PEM_UNTRIGGER); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b6b280 // FUNCTION: SHH360 0x82e40db0



	SCRIPT_SEQUENCE_EVENT(seq_Saw_Counter_Right, char_script_Human, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10b6b2d0 // FUNCTION: SHH360 0x82e40e08
SCRIPT_SEQUENCE_TICK(seq_Saw_Counter_Right, char_script_Human) // FUNCTION: SHH 0x10b6b2f0 // FUNCTION: SHH360 0x82e40e10
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Counter_Right) // FUNCTION: SHH360 0x82e47488















short sq_idx_Saw_Dodge_Duck;
SCRIPT_SEQUENCE(seq_Saw_Dodge_Duck, char_script_Human, "Saw_Dodge_Duck", sq_idx_Saw_Dodge_Duck) // FUNCTION: SHH 0x10b6b360 // FUNCTION: SHH360 0x82e474d8

SCRIPT_SEQUENCE_INIT(seq_Saw_Dodge_Duck) // FUNCTION: SHH 0x10b6b3b0 // FUNCTION: SHH360 0x82e44e80
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_saw_duck";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Saw_Dodge_Duck) // FUNCTION: SHH 0x10b6b410 // FUNCTION: SHH360 0x82e458f0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6b5e0 // FUNCTION: SHH360 0x82e40e80
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b6b600 // FUNCTION: SHH360 0x82e40e88



	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b6b640 // FUNCTION: SHH360 0x82e40eb0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6b660 // FUNCTION: SHH360 0x82e40eb8


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b6b690 // FUNCTION: SHH360 0x82e40ec8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b6b6b0 // FUNCTION: SHH360 0x82e40ed0

	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(17, 39, -1), ) // FUNCTION: SHH 0x10b6b6e0 // FUNCTION: SHH360 0x82e40ee8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(40, -1, -1), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.BlendFromCommittedState(-1, 20); }) // FUNCTION: SHH 0x10b6b700 // FUNCTION: SHH360 0x82e45790


SCRIPT_SEQUENCE_TICK(seq_Saw_Dodge_Duck, char_script_Human) // FUNCTION: SHH 0x10b6b7a0 // FUNCTION: SHH360 0x82e45820
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	if (c.stalkTarget != 0 && c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 8)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 1000.0f, 0, 0.0f);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Dodge_Duck) // FUNCTION: SHH360 0x82e47540




short sq_idx_Saw_Dodge_Omni;
SCRIPT_SEQUENCE(seq_Saw_Dodge_Omni, char_script_Human, "Saw_Dodge_Omni", sq_idx_Saw_Dodge_Omni) // FUNCTION: SHH 0x10b6b890 // FUNCTION: SHH360 0x82e47590

SCRIPT_SEQUENCE_INIT(seq_Saw_Dodge_Omni) // FUNCTION: SHH 0x10b6b8e0 // FUNCTION: SHH360 0x82e44ed0
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_saw_dodgef";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Saw_Dodge_Omni) // FUNCTION: SHH 0x10b6b940 // FUNCTION: SHH360 0x82e44f20
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Omni, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6ba60 // FUNCTION: SHH360 0x82e40ef0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.rDodgeNavAngle = 0.0f; const int iDodgeDir = c.Melee_SelectDodgeDirection(); c.bDirTransFromOmniDodge = (iDodgeDir != 1); if (c.bDirTransFromOmniDodge) { if (iDodgeDir == 2) { c.Blend(sq_idx_Saw_Dodge_Back, 0, 10, false); } else if (iDodgeDir == 3) { c.Blend(sq_idx_Saw_Dodge_Left, 0, 10, false); } else { c.Blend(sq_idx_Saw_Dodge_Right, 0, 10, false); } }) // FUNCTION: SHH 0x10b6ba80 // FUNCTION: SHH360 0x82e40ef8
















	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b6bb30 // FUNCTION: SHH360 0x82e40f98


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6bb70 // FUNCTION: SHH360 0x82e40fb0


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f));) // FUNCTION: SHH360 0x82e40fc0
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) // FUNCTION: SHH 0x10b6bba0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(10, -1, -1), ) // FUNCTION: SHH 0x10b6bc20 // FUNCTION: SHH360 0x82e41050
SCRIPT_SEQUENCE_TICK(seq_Saw_Dodge_Omni, char_script_Human) // FUNCTION: SHH 0x10b6bc40 // FUNCTION: SHH360 0x82e41058
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);
SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Dodge_Omni) // FUNCTION: SHH360 0x82e475f8



short sq_idx_Saw_Dodge_Left;
SCRIPT_SEQUENCE(seq_Saw_Dodge_Left, char_script_Human, "Saw_Dodge_Left", sq_idx_Saw_Dodge_Left) // FUNCTION: SHH 0x10b6bc90 // FUNCTION: SHH360 0x82e47648

SCRIPT_SEQUENCE_INIT(seq_Saw_Dodge_Left) // FUNCTION: SHH 0x10b6bce0 // FUNCTION: SHH360 0x82e45048
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "alx_saw_dodgel";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Saw_Dodge_Left) // FUNCTION: SHH 0x10b6bd40 // FUNCTION: SHH360 0x82e45098
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6bec0 // FUNCTION: SHH360 0x82e410b0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Left", 0); c.rDodgeNavAngle = -90.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b6bee0 // FUNCTION: SHH360 0x82e410b8






	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b6bf40 // FUNCTION: SHH360 0x82e41120


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6bf80 // FUNCTION: SHH360 0x82e41138


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(-((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f)), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 0.0f));) // FUNCTION: SHH360 0x82e41148
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(-((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));) // FUNCTION: SHH 0x10b6bfb0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b6c090 // FUNCTION: SHH360 0x82e41210
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Left, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10b6c0c0 // FUNCTION: SHH360 0x82e41228
SCRIPT_SEQUENCE_TICK(seq_Saw_Dodge_Left, char_script_Human) // FUNCTION: SHH 0x10b6c0e0 // FUNCTION: SHH360 0x82e41230
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);
SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Dodge_Left) // FUNCTION: SHH360 0x82e476b0



short sq_idx_Saw_Dodge_Right;
SCRIPT_SEQUENCE(seq_Saw_Dodge_Right, char_script_Human, "Saw_Dodge_Right", sq_idx_Saw_Dodge_Right) // FUNCTION: SHH 0x10b6c130 // FUNCTION: SHH360 0x82e47700

SCRIPT_SEQUENCE_INIT(seq_Saw_Dodge_Right) // FUNCTION: SHH 0x10b6c180 // FUNCTION: SHH360 0x82e45208
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_saw_DodgeR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Saw_Dodge_Right) // FUNCTION: SHH 0x10b6c1e0 // FUNCTION: SHH360 0x82e45258
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6c360 // FUNCTION: SHH360 0x82e41288
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Right", 0); c.rDodgeNavAngle = 90.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b6c380 // FUNCTION: SHH360 0x82e41290






	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b6c3e0 // FUNCTION: SHH360 0x82e412f8


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6c420 // FUNCTION: SHH360 0x82e41310


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 0.0f));) // FUNCTION: SHH360 0x82e41320
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));) // FUNCTION: SHH 0x10b6c450
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b6c520 // FUNCTION: SHH360 0x82e413e8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Right, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10b6c550 // FUNCTION: SHH360 0x82e41400
SCRIPT_SEQUENCE_TICK(seq_Saw_Dodge_Right, char_script_Human) // FUNCTION: SHH 0x10b6c570 // FUNCTION: SHH360 0x82e41408
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);
SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Dodge_Right) // FUNCTION: SHH360 0x82e47768



short sq_idx_Saw_Dodge_Forward;
SCRIPT_SEQUENCE(seq_Saw_Dodge_Forward, char_script_Human, "Saw_Dodge_Forward", sq_idx_Saw_Dodge_Forward) // FUNCTION: SHH 0x10b6c5c0 // FUNCTION: SHH360 0x82e477b8

SCRIPT_SEQUENCE_INIT(seq_Saw_Dodge_Forward) // FUNCTION: SHH 0x10b6c610 // FUNCTION: SHH360 0x82e453c8
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_Saw_DodgeF";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Saw_Dodge_Forward) // FUNCTION: SHH 0x10b6c670 // FUNCTION: SHH360 0x82e45418
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6c840 // FUNCTION: SHH360 0x82e41460
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Forward", 0); c.rDodgeNavAngle = 0.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b6c860 // FUNCTION: SHH360 0x82e41468







	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b6c8c0 // FUNCTION: SHH360 0x82e414d0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6c900 // FUNCTION: SHH360 0x82e414e8


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f));) // FUNCTION: SHH360 0x82e414f8
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) // FUNCTION: SHH 0x10b6c930
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(10, 15, -1), ) // FUNCTION: SHH 0x10b6c9b0 // FUNCTION: SHH360 0x82e41588
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b6c9d0 // FUNCTION: SHH360 0x82e41590
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10b6ca00 // FUNCTION: SHH360 0x82e415a8
SCRIPT_SEQUENCE_TICK(seq_Saw_Dodge_Forward, char_script_Human) // FUNCTION: SHH 0x10b6ca20 // FUNCTION: SHH360 0x82e415b0
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);
SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Dodge_Forward) // FUNCTION: SHH360 0x82e47820


short sq_idx_Saw_Dodge_Back;
SCRIPT_SEQUENCE(seq_Saw_Dodge_Back, char_script_Human, "Saw_Dodge_Back", sq_idx_Saw_Dodge_Back) // FUNCTION: SHH 0x10b6ca70 // FUNCTION: SHH360 0x82e47870

SCRIPT_SEQUENCE_INIT(seq_Saw_Dodge_Back) // FUNCTION: SHH 0x10b6cac0 // FUNCTION: SHH360 0x82e455d0
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_saw_DodgeB";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Saw_Dodge_Back) // FUNCTION: SHH 0x10b6cb20 // FUNCTION: SHH360 0x82e45620
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b6cca0 // FUNCTION: SHH360 0x82e41608
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Back", 0); c.rDodgeNavAngle = 180.0f; if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b6ccc0 // FUNCTION: SHH360 0x82e41610






	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b6cd20 // FUNCTION: SHH360 0x82e41678


	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b6cd60 // FUNCTION: SHH360 0x82e41690


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, -((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f)));) // FUNCTION: SHH360 0x82e416a0
#else
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, -((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)));) // FUNCTION: SHH 0x10b6cd90
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b6ce20 // FUNCTION: SHH360 0x82e41730
	SCRIPT_SEQUENCE_EVENT(seq_Saw_Dodge_Back, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10b6ce50 // FUNCTION: SHH360 0x82e41748
SCRIPT_SEQUENCE_TICK(seq_Saw_Dodge_Back, char_script_Human) // FUNCTION: SHH 0x10b6ce70 // FUNCTION: SHH360 0x82e41750
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);
SCRIPT_SEQUENCE_INSTANCE(seq_Saw_Dodge_Back) // FUNCTION: SHH360 0x82e478d8

// FUNCTION: SHH360 0x831d92c0 static ??__Eseq_Saw_Idle_inst@seq_Saw_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9338 static ??__Eseq_Saw_Idle_Look_inst@seq_Saw_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d93b0 static ??__Eseq_Saw_Idle_ToStalk_inst@seq_Saw_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9428 static ??__Eseq_Saw_Idle_FromStalk_inst@seq_Saw_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d94a0 static ??__Eseq_Saw_OmniNavF_inst@seq_Saw_OmniNavF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9518 static ??__Eseq_Saw_OmniNavB_inst@seq_Saw_OmniNavB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9590 static ??__Eseq_Saw_TurnL_inst@seq_Saw_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9608 static ??__Eseq_Saw_TurnR_inst@seq_Saw_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9680 static ??__Eseq_Saw_TurnL90_inst@seq_Saw_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d96f8 static ??__Eseq_Saw_TurnL180_inst@seq_Saw_TurnL180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9770 static ??__Eseq_Saw_TurnR90_inst@seq_Saw_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d97e8 static ??__Eseq_Saw_TurnR180_inst@seq_Saw_TurnR180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9860 static ??__Eseq_Saw_Omni_Stalk_inst@seq_Saw_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d98d8 static ??__Eseq_Saw_TurnL_Stalk_inst@seq_Saw_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9950 static ??__Eseq_Saw_TurnR_Stalk_inst@seq_Saw_TurnR_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d99c8 static ??__Eseq_Saw_Equip_inst@seq_Saw_Equip_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9a40 static ??__Eseq_Saw_Pack_inst@seq_Saw_Pack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9ab8 static ??__Eseq_Saw_GroundStomp_inst@seq_Saw_GroundStomp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9b30 static ??__Eseq_Saw_Swipe_OpenerL_inst@seq_Saw_Swipe_OpenerL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9ba8 static ??__Eseq_Saw_Swipe_LinkerR_inst@seq_Saw_Swipe_LinkerR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9c20 static ??__Eseq_Saw_HeavyEnder_Attempt_inst@seq_Saw_HeavyEnder_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9c98 static ??__Eseq_Saw_HeavyEnder_Attempt_Low_inst@seq_Saw_HeavyEnder_Attempt_Low_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9d10 static ??__Eseq_Saw_HeavyEnder_Miss_inst@seq_Saw_HeavyEnder_Miss_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9d88 static ??__Eseq_Saw_HeavyEnder_Out_inst@seq_Saw_HeavyEnder_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9e00 static ??__Eseq_Saw_HeavyEnder_GA_inst@seq_Saw_HeavyEnder_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9e78 static ??__Eseq_Saw_HeavyEnder_Axehead_GA_inst@seq_Saw_HeavyEnder_Axehead_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9ef0 static ??__Eseq_Saw_HeavyEnder_Feral_GA_inst@seq_Saw_HeavyEnder_Feral_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9f68 static ??__Eseq_Saw_HeavyEnder_Lurker_GA_inst@seq_Saw_HeavyEnder_Lurker_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d9fe0 static ??__Eseq_Saw_HeavyEnder_NeedlerL_GA_inst@seq_Saw_HeavyEnder_NeedlerL_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da058 static ??__Eseq_Saw_HeavyEnder_NeedlerR_GA_inst@seq_Saw_HeavyEnder_NeedlerR_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da0d0 static ??__Eseq_Saw_HeavyEnder_Nurse_GA_inst@seq_Saw_HeavyEnder_Nurse_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da148 static ??__Eseq_Saw_HeavyEnder_Siam_GA_inst@seq_Saw_HeavyEnder_Siam_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da1c0 static ??__Eseq_Saw_HeavyEnder_Smog_GA_inst@seq_Saw_HeavyEnder_Smog_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da238 static ??__Eseq_Saw_Counter_Up_inst@seq_Saw_Counter_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da2b0 static ??__Eseq_Saw_Counter_Down_inst@seq_Saw_Counter_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da328 static ??__Eseq_Saw_Counter_Left_inst@seq_Saw_Counter_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da3a0 static ??__Eseq_Saw_Counter_Right_inst@seq_Saw_Counter_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da418 static ??__Eseq_Saw_Dodge_Duck_inst@seq_Saw_Dodge_Duck_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da490 static ??__Eseq_Saw_Dodge_Omni_inst@seq_Saw_Dodge_Omni_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da508 static ??__Eseq_Saw_Dodge_Left_inst@seq_Saw_Dodge_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da580 static ??__Eseq_Saw_Dodge_Right_inst@seq_Saw_Dodge_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da5f8 static ??__Eseq_Saw_Dodge_Forward_inst@seq_Saw_Dodge_Forward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831da670 static ??__Eseq_Saw_Dodge_Back_inst@seq_Saw_Dodge_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330bb00 static ??__Fseq_Saw_Idle_inst@seq_Saw_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330bb58 static ??__Fseq_Saw_Idle_Look_inst@seq_Saw_Idle_Look_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330bbb0 static ??__Fseq_Saw_Idle_ToStalk_inst@seq_Saw_Idle_ToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330bc08 static ??__Fseq_Saw_Idle_FromStalk_inst@seq_Saw_Idle_FromStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330bc60 static ??__Fseq_Saw_OmniNavF_inst@seq_Saw_OmniNavF_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330bcb8 static ??__Fseq_Saw_OmniNavB_inst@seq_Saw_OmniNavB_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330bd10 static ??__Fseq_Saw_TurnL_inst@seq_Saw_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330bd68 static ??__Fseq_Saw_TurnR_inst@seq_Saw_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330bdc0 static ??__Fseq_Saw_TurnL90_inst@seq_Saw_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330be18 static ??__Fseq_Saw_TurnL180_inst@seq_Saw_TurnL180_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330be70 static ??__Fseq_Saw_TurnR90_inst@seq_Saw_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330bec8 static ??__Fseq_Saw_TurnR180_inst@seq_Saw_TurnR180_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330bf20 static ??__Fseq_Saw_Omni_Stalk_inst@seq_Saw_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330bf78 static ??__Fseq_Saw_TurnL_Stalk_inst@seq_Saw_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330bfd0 static ??__Fseq_Saw_TurnR_Stalk_inst@seq_Saw_TurnR_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c028 static ??__Fseq_Saw_Equip_inst@seq_Saw_Equip_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c080 static ??__Fseq_Saw_Pack_inst@seq_Saw_Pack_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c0d8 static ??__Fseq_Saw_GroundStomp_inst@seq_Saw_GroundStomp_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c130 static ??__Fseq_Saw_Swipe_OpenerL_inst@seq_Saw_Swipe_OpenerL_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c188 static ??__Fseq_Saw_Swipe_LinkerR_inst@seq_Saw_Swipe_LinkerR_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c1e0 static ??__Fseq_Saw_HeavyEnder_Attempt_inst@seq_Saw_HeavyEnder_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c238 static ??__Fseq_Saw_HeavyEnder_Attempt_Low_inst@seq_Saw_HeavyEnder_Attempt_Low_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c290 static ??__Fseq_Saw_HeavyEnder_Miss_inst@seq_Saw_HeavyEnder_Miss_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c2e8 static ??__Fseq_Saw_HeavyEnder_Out_inst@seq_Saw_HeavyEnder_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c340 static ??__Fseq_Saw_HeavyEnder_GA_inst@seq_Saw_HeavyEnder_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c398 static ??__Fseq_Saw_HeavyEnder_Axehead_GA_inst@seq_Saw_HeavyEnder_Axehead_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c3f0 static ??__Fseq_Saw_HeavyEnder_Feral_GA_inst@seq_Saw_HeavyEnder_Feral_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c448 static ??__Fseq_Saw_HeavyEnder_Lurker_GA_inst@seq_Saw_HeavyEnder_Lurker_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c4a0 static ??__Fseq_Saw_HeavyEnder_NeedlerL_GA_inst@seq_Saw_HeavyEnder_NeedlerL_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c4f8 static ??__Fseq_Saw_HeavyEnder_NeedlerR_GA_inst@seq_Saw_HeavyEnder_NeedlerR_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c550 static ??__Fseq_Saw_HeavyEnder_Nurse_GA_inst@seq_Saw_HeavyEnder_Nurse_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c5a8 static ??__Fseq_Saw_HeavyEnder_Siam_GA_inst@seq_Saw_HeavyEnder_Siam_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c600 static ??__Fseq_Saw_HeavyEnder_Smog_GA_inst@seq_Saw_HeavyEnder_Smog_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c658 static ??__Fseq_Saw_Counter_Up_inst@seq_Saw_Counter_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c6b0 static ??__Fseq_Saw_Counter_Down_inst@seq_Saw_Counter_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c708 static ??__Fseq_Saw_Counter_Left_inst@seq_Saw_Counter_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c760 static ??__Fseq_Saw_Counter_Right_inst@seq_Saw_Counter_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c7b8 static ??__Fseq_Saw_Dodge_Duck_inst@seq_Saw_Dodge_Duck_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c810 static ??__Fseq_Saw_Dodge_Omni_inst@seq_Saw_Dodge_Omni_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c868 static ??__Fseq_Saw_Dodge_Left_inst@seq_Saw_Dodge_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c8c0 static ??__Fseq_Saw_Dodge_Right_inst@seq_Saw_Dodge_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c918 static ??__Fseq_Saw_Dodge_Forward_inst@seq_Saw_Dodge_Forward_namespace@@YAXXZ
// FUNCTION: SHH360 0x8330c970 static ??__Fseq_Saw_Dodge_Back_inst@seq_Saw_Dodge_Back_namespace@@YAXXZ
