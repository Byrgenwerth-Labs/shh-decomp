// SHV_Feral_SeqAttack.cpp
#include "SHV_FeralCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"












short sq_idx_Feral_Grapple_Attempt;
SCRIPT_SEQUENCE(seq_Feral_Grapple_Attempt, char_script_Feral, "Feral_Grapple_Attempt", sq_idx_Feral_Grapple_Attempt) // FUNCTION: SHH 0x10963830 // FUNCTION: SHH360 0x82cdfbe8

SCRIPT_SEQUENCE_INIT(seq_Feral_Grapple_Attempt) // FUNCTION: SHH 0x10963880 // FUNCTION: SHH360 0x82cdc5c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_LeapingBite_AttemptF";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Grapple_Attempt) // FUNCTION: SHH 0x109638c0 // FUNCTION: SHH360 0x82cdc5f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10963a40 // FUNCTION: SHH360 0x82cda3e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iRandomGrapple = c.giRandom(1, 2); if (c.iRandomGrapple == 1) { c.SetLabel("ArmMaul"); } else { c.SetLabel("FaceMaul"); }) // FUNCTION: SHH 0x10963a60 // FUNCTION: SHH360 0x82cda3e8















	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bJumpInAir = false; c.ClearLabel(); c.Coll_EnableOffensive(c.m_capsule_Dhead, false); if (c.BoundInWorld(c.combatBoundGrapple)) { c.RemoveBoundFromWorld(c.combatBoundGrapple); c.AddBoundToWorld(c.combatBound); }) // FUNCTION: SHH 0x10963ac0 // FUNCTION: SHH360 0x82cda448









	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.InTargetFOV(180.0f, 6, false)) { c.Blend(sq_idx_Feral_Knockdown_AttemptR, 1, 0, false); } else { c.Blend(sq_idx_Feral_Knockdown_AttemptL, 1, 0, false); }) // FUNCTION: SHH 0x10963b40 // FUNCTION: SHH360 0x82cda4c0





	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10963ba0 // FUNCTION: SHH360 0x82cda538
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TFrameRangeCondition condition(21, 21, 0), if (c.BoundInWorld(c.combatBound)) { c.RemoveBoundFromWorld(c.combatBound); c.AddBoundToWorld(c.combatBoundGrapple); } c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x10963bc0 // FUNCTION: SHH360 0x82cda540







	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt, char_script_Feral, TFrameRangeCondition condition(22, 34, -1), ) // FUNCTION: SHH 0x10963c30 // FUNCTION: SHH360 0x82cda5a8
SCRIPT_SEQUENCE_TICK(seq_Feral_Grapple_Attempt, char_script_Feral) // FUNCTION: SHH 0x10963c50 // FUNCTION: SHH360 0x82cda5b0
	c.Melee_OfferPerfectDefense("Dodge_R", 18, -1, 15);
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Grapple_Attempt) // FUNCTION: SHH360 0x82cdeea8



short sq_idx_Feral_BackGrapple_Attempt;
SCRIPT_SEQUENCE(seq_Feral_BackGrapple_Attempt, char_script_Feral, "Feral_BackGrapple_Attempt", sq_idx_Feral_BackGrapple_Attempt) // FUNCTION: SHH 0x10963cd0 // FUNCTION: SHH360 0x82cdeef8

SCRIPT_SEQUENCE_INIT(seq_Feral_BackGrapple_Attempt) // FUNCTION: SHH 0x10963d20 // FUNCTION: SHH360 0x82cdc768
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_LeapingBite_AttemptF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_BackGrapple_Attempt) // FUNCTION: SHH 0x10963d60 // FUNCTION: SHH360 0x82cdc7a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10963ec0 // FUNCTION: SHH360 0x82cda640
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bJumpInAir = false; c.Coll_EnableOffensive(c.m_capsule_Dhead, false); c.Coll_CapsuleScale(c.m_capsule_Dhead, 1.0f, 1.0f); if (c.BoundInWorld(c.combatBoundGrapple)) { c.RemoveBoundFromWorld(c.combatBoundGrapple); c.AddBoundToWorld(c.combatBound); }) // FUNCTION: SHH 0x10963ee0 // FUNCTION: SHH360 0x82cda648








	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.InTargetFOV(180.0f, 6, false)) { c.Blend(sq_idx_Feral_Knockdown_AttemptR, 1, 0, false); } else { c.Blend(sq_idx_Feral_Knockdown_AttemptL, 1, 0, false); }) // FUNCTION: SHH 0x10963f70 // FUNCTION: SHH360 0x82cda6d0





	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TFrameRangeCondition condition(0, 26, -1), ) // FUNCTION: SHH 0x10963fd0 // FUNCTION: SHH360 0x82cda748
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TFrameRangeCondition condition(27, 27, 0), c.Anim_SetSpeed(1.0f, 0); if (c.BoundInWorld(c.combatBound)) { c.RemoveBoundFromWorld(c.combatBound); c.AddBoundToWorld(c.combatBoundGrapple); } c.Coll_EnableOffensive(c.m_capsule_Dhead, true); c.Coll_CapsuleScale(c.m_capsule_Dhead, 1.0f, 1.0f);) // FUNCTION: SHH 0x10963ff0 // FUNCTION: SHH360 0x82cda750








	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackGrapple_Attempt, char_script_Feral, TFrameRangeCondition condition(28, 34, -1), ) // FUNCTION: SHH 0x10964090 // FUNCTION: SHH360 0x82cda7f0
SCRIPT_SEQUENCE_TICK(seq_Feral_BackGrapple_Attempt, char_script_Feral) // FUNCTION: SHH 0x109640b0 // FUNCTION: SHH360 0x82cda7f8
	if (c.Anim_GetTick(0) <= 11)
	{
		c.PlayRumble("Attack3", 0.25f, 0.0f, 0.0f, false, 60.0f);
		c.Phys_Nudge(0.0f, 0.0f, 5.0f);
	}
	else
	{
		c.Phys_Nudge(0.0f, 0.0f, 20.0f);
	}
	c.Melee_OfferPerfectDefense("Dodge_R", 24, -1, 15);
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_BackGrapple_Attempt) // FUNCTION: SHH360 0x82cdef60


short sq_idx_Feral_Grapple_Attempt_StalkRight;
SCRIPT_SEQUENCE(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, "Feral_Grapple_Attempt_StalkRight", sq_idx_Feral_Grapple_Attempt_StalkRight) // FUNCTION: SHH 0x109641b0 // FUNCTION: SHH360 0x82cdefb0

SCRIPT_SEQUENCE_INIT(seq_Feral_Grapple_Attempt_StalkRight) // FUNCTION: SHH 0x10964200 // FUNCTION: SHH360 0x82cdc8f8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_LeapingBite_AttemptF_R";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Grapple_Attempt_StalkRight) // FUNCTION: SHH 0x10964240 // FUNCTION: SHH360 0x82cdc930
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109643c0 // FUNCTION: SHH360 0x82cda908
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iRandomGrapple = c.giRandom(1, 2); if (c.iRandomGrapple == 1) { c.SetLabel("ArmMaul"); } else { c.SetLabel("FaceMaul"); }) // FUNCTION: SHH 0x109643e0 // FUNCTION: SHH360 0x82cda910











	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bJumpInAir = false; c.ClearLabel(); c.Coll_EnableOffensive(c.m_capsule_Dhead, false); c.Coll_CapsuleScale(c.m_capsule_Dhead, 1.0f, 1.0f); if (c.BoundInWorld(c.combatBoundGrapple)) { c.RemoveBoundFromWorld(c.combatBoundGrapple); c.AddBoundToWorld(c.combatBound); }) // FUNCTION: SHH 0x10964440 // FUNCTION: SHH360 0x82cda970









	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.InTargetFOV(180.0f, 6, false)) { c.Blend(sq_idx_Feral_Knockdown_AttemptR, 1, 0, false); } else { c.Blend(sq_idx_Feral_Knockdown_AttemptL, 1, 0, false); }) // FUNCTION: SHH 0x109644e0 // FUNCTION: SHH360 0x82cdaa00





	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10964540 // FUNCTION: SHH360 0x82cdaa78
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TFrameRangeCondition condition(46, 46, 0), c.bJumpInAir = true; if (c.BoundInWorld(c.combatBound)) { c.RemoveBoundFromWorld(c.combatBound); c.AddBoundToWorld(c.combatBoundGrapple); } c.Coll_EnableOffensive(c.m_capsule_Dhead, true); c.Coll_CapsuleScale(c.m_capsule_Dhead, 1.0f, 1.0f);) // FUNCTION: SHH 0x10964560 // FUNCTION: SHH360 0x82cdaa80








	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral, TFrameRangeCondition condition(47, 58, -1), ) // FUNCTION: SHH 0x109645f0 // FUNCTION: SHH360 0x82cdab08
SCRIPT_SEQUENCE_TICK(seq_Feral_Grapple_Attempt_StalkRight, char_script_Feral) // FUNCTION: SHH 0x10964610 // FUNCTION: SHH360 0x82cdab10
	c.Melee_OfferPerfectDefense("Dodge_R", 39, -1, 15);
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Grapple_Attempt_StalkRight) // FUNCTION: SHH360 0x82cdf018



short sq_idx_Feral_Grapple_Attempt_StalkLeft;
SCRIPT_SEQUENCE(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, "Feral_Grapple_Attempt_StalkLeft", sq_idx_Feral_Grapple_Attempt_StalkLeft) // FUNCTION: SHH 0x10964690 // FUNCTION: SHH360 0x82cdf068

SCRIPT_SEQUENCE_INIT(seq_Feral_Grapple_Attempt_StalkLeft) // FUNCTION: SHH 0x109646e0 // FUNCTION: SHH360 0x82cdcaa0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_LeapingBite_AttemptF_L";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Grapple_Attempt_StalkLeft) // FUNCTION: SHH 0x10964720 // FUNCTION: SHH360 0x82cdcad8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109648a0 // FUNCTION: SHH360 0x82cdaba0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iRandomGrapple = c.giRandom(1, 2); if (c.iRandomGrapple == 1) { c.SetLabel("ArmMaul"); } else { c.SetLabel("FaceMaul"); }) // FUNCTION: SHH 0x109648c0 // FUNCTION: SHH360 0x82cdaba8











	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bJumpInAir = false; c.ClearLabel(); c.Coll_EnableOffensive(c.m_capsule_Dhead, false); c.Coll_CapsuleScale(c.m_capsule_Dhead, 1.0f, 1.0f); if (c.BoundInWorld(c.combatBoundGrapple)) { c.RemoveBoundFromWorld(c.combatBoundGrapple); c.AddBoundToWorld(c.combatBound); }) // FUNCTION: SHH 0x10964920 // FUNCTION: SHH360 0x82cdac08









	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.InTargetFOV(180.0f, 6, false)) { c.Blend(sq_idx_Feral_Knockdown_AttemptR, 1, 0, false); } else { c.Blend(sq_idx_Feral_Knockdown_AttemptL, 1, 0, false); }) // FUNCTION: SHH 0x109649c0 // FUNCTION: SHH360 0x82cdac98





	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10964a20 // FUNCTION: SHH360 0x82cdad10
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TFrameRangeCondition condition(46, 46, 0), c.bJumpInAir = true; if (c.BoundInWorld(c.combatBound)) { c.RemoveBoundFromWorld(c.combatBound); c.AddBoundToWorld(c.combatBoundGrapple); } c.Coll_EnableOffensive(c.m_capsule_Dhead, true); c.Coll_CapsuleScale(c.m_capsule_Dhead, 1.0f, 1.0f);) // FUNCTION: SHH 0x10964a40 // FUNCTION: SHH360 0x82cdad18








	SCRIPT_SEQUENCE_EVENT(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral, TFrameRangeCondition condition(47, 58, -1), ) // FUNCTION: SHH 0x10964ad0 // FUNCTION: SHH360 0x82cdada0
SCRIPT_SEQUENCE_TICK(seq_Feral_Grapple_Attempt_StalkLeft, char_script_Feral) // FUNCTION: SHH 0x10964af0 // FUNCTION: SHH360 0x82cdada8
	c.Melee_OfferPerfectDefense("Dodge_R", 39, -1, 15);
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Grapple_Attempt_StalkLeft) // FUNCTION: SHH360 0x82cdf0d0



short sq_idx_Feral_Knockdown_AttemptL;
SCRIPT_SEQUENCE(seq_Feral_Knockdown_AttemptL, char_script_Feral, "Feral_Knockdown_AttemptL", sq_idx_Feral_Knockdown_AttemptL) // FUNCTION: SHH 0x10964b70 // FUNCTION: SHH360 0x82cdf120

SCRIPT_SEQUENCE_INIT(seq_Feral_Knockdown_AttemptL) // FUNCTION: SHH 0x10964bc0 // FUNCTION: SHH360 0x82cdcc48
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_speed = 0.8f;
	m_animName = "FRL_LeapingBite_AttemptL_lower";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Knockdown_AttemptL) // FUNCTION: SHH 0x10964c00 // FUNCTION: SHH360 0x82cdcc80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10964e20 // FUNCTION: SHH360 0x82cdae38
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bJumpInAir = true;) // FUNCTION: SHH 0x10964e40 // FUNCTION: SHH360 0x82cdae40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10964e60 // FUNCTION: SHH360 0x82cdae50


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bJumpInAir = false;) // FUNCTION: SHH 0x10964e90 // FUNCTION: SHH360 0x82cdae60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10964eb0 // FUNCTION: SHH360 0x82cdae70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10964ed0 // FUNCTION: SHH360 0x82cdae78

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(18, 25, -1), ) // FUNCTION: SHH 0x10964f00 // FUNCTION: SHH360 0x82cdae90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(26, 26, 0),

		c.bJumpInAir = false;) // FUNCTION: SHH 0x10964f20 // FUNCTION: SHH360 0x82cdae98
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptL, char_script_Feral, TFrameRangeCondition condition(27, 30, -1), ) // FUNCTION: SHH 0x10964f40 // FUNCTION: SHH360 0x82cdaea8
SCRIPT_SEQUENCE_TICK(seq_Feral_Knockdown_AttemptL, char_script_Feral) // FUNCTION: SHH 0x10964f60 // FUNCTION: SHH360 0x82cdaeb0
	c.Anim_Translate(true, false, true); if (c.Anim_GetTick(0) <= 10) { c.Phys_Nudge(-4.0f, 0.0f, 3.0f); }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Knockdown_AttemptL) // FUNCTION: SHH360 0x82cdf188



short sq_idx_Feral_Knockdown_AttemptR;
SCRIPT_SEQUENCE(seq_Feral_Knockdown_AttemptR, char_script_Feral, "Feral_Knockdown_AttemptR", sq_idx_Feral_Knockdown_AttemptR) // FUNCTION: SHH 0x10964fd0 // FUNCTION: SHH360 0x82cdf1d8

SCRIPT_SEQUENCE_INIT(seq_Feral_Knockdown_AttemptR) // FUNCTION: SHH 0x10965020 // FUNCTION: SHH360 0x82cdce88
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_speed = 0.6f;
	m_animName = "FRL_LeapingBite_AttemptR_lower";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Knockdown_AttemptR) // FUNCTION: SHH 0x10965060 // FUNCTION: SHH360 0x82cdcec0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10965280 // FUNCTION: SHH360 0x82cdaf28
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bJumpInAir = true;) // FUNCTION: SHH 0x109652a0 // FUNCTION: SHH360 0x82cdaf30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109652c0 // FUNCTION: SHH360 0x82cdaf40


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bJumpInAir = false;) // FUNCTION: SHH 0x109652f0 // FUNCTION: SHH360 0x82cdaf50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10965310 // FUNCTION: SHH360 0x82cdaf60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10965330 // FUNCTION: SHH360 0x82cdaf68

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(18, 25, -1), ) // FUNCTION: SHH 0x10965360 // FUNCTION: SHH360 0x82cdaf80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(26, 26, 0),

		c.bJumpInAir = false;) // FUNCTION: SHH 0x10965380 // FUNCTION: SHH360 0x82cdaf88
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Knockdown_AttemptR, char_script_Feral, TFrameRangeCondition condition(27, 30, -1), ) // FUNCTION: SHH 0x109653a0 // FUNCTION: SHH360 0x82cdaf98
SCRIPT_SEQUENCE_TICK(seq_Feral_Knockdown_AttemptR, char_script_Feral) // FUNCTION: SHH 0x109653c0 // FUNCTION: SHH360 0x82cdafa0
	c.Anim_Translate(true, false, true); if (c.Anim_GetTick(0) <= 10) { c.Phys_Nudge(3.0f, 0.0f, 3.0f); }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Knockdown_AttemptR) // FUNCTION: SHH360 0x82cdf240



short sq_idx_Feral_ClawSwipe;
SCRIPT_SEQUENCE(seq_Feral_ClawSwipe, char_script_Feral, "Feral_ClawSwipe", sq_idx_Feral_ClawSwipe) // FUNCTION: SHH 0x10965430 // FUNCTION: SHH360 0x82cdf290

SCRIPT_SEQUENCE_INIT(seq_Feral_ClawSwipe) // FUNCTION: SHH 0x10965480 // FUNCTION: SHH360 0x82cdd0c8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_ClawSwipe_v2";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ClawSwipe) // FUNCTION: SHH 0x109654c0 // FUNCTION: SHH360 0x82cdd100
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109658d0 // FUNCTION: SHH360 0x82cdb010
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_SetSpeed(0.35f, 0);) // FUNCTION: SHH 0x109658f0 // FUNCTION: SHH360 0x82cdb018





	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, false); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, false);) // FUNCTION: SHH 0x10965920 // FUNCTION: SHH360 0x82cdb030








	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10965960 // FUNCTION: SHH360 0x82cdb078


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x10965990 // FUNCTION: SHH360 0x82cdb088
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(9, 9, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109659b0 // FUNCTION: SHH360 0x82cdb090

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(10, 17, -1), ) // FUNCTION: SHH 0x109659e0 // FUNCTION: SHH360 0x82cdb0a8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(18, 18, 0), c.Home(20, 0, 0, 25.0f, 100.0f, 0);) // FUNCTION: SHH 0x10965a00 // FUNCTION: SHH360 0x82cdb0b0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(19, 22, -1), ) // FUNCTION: SHH 0x10965a40 // FUNCTION: SHH360 0x82cdb0d8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(23, 23, 0), c.CurSequence_SetCategory(_sqcat_vulnerable, true, -1); c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, true); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, true);) // FUNCTION: SHH 0x10965a60 // FUNCTION: SHH360 0x82cdb0e0






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(24, 35, -1), ) // FUNCTION: SHH 0x10965ab0 // FUNCTION: SHH360 0x82cdb140
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(36, 36, 0), c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, false); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, false); c.CurSequence_SetCategory(_sqcat_vulnerable, false, -1);) // FUNCTION: SHH 0x10965ad0 // FUNCTION: SHH360 0x82cdb148






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(37, 57, -1), ) // FUNCTION: SHH 0x10965b20 // FUNCTION: SHH360 0x82cdb1a8






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(58, 58, 0), ) // FUNCTION: SHH 0x10965b40 // FUNCTION: SHH360 0x82cdb1b0






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe, char_script_Feral, TFrameRangeCondition condition(59, -1, -1), ) // FUNCTION: SHH 0x10965b60 // FUNCTION: SHH360 0x82cdb1b8
SCRIPT_SEQUENCE_TICK(seq_Feral_ClawSwipe, char_script_Feral) // FUNCTION: SHH 0x10965b80 // FUNCTION: SHH360 0x82cdb1c0
	c.Melee_OfferPerfectDefense("Dodge_L", 13, 13, 10);


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ClawSwipe) // FUNCTION: SHH360 0x82cdf2f8



short sq_idx_Feral_ClawSwipe_StalkLeft;
SCRIPT_SEQUENCE(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, "Feral_ClawSwipe_StalkLeft", sq_idx_Feral_ClawSwipe_StalkLeft) // FUNCTION: SHH 0x10965bc0 // FUNCTION: SHH360 0x82cdf348

SCRIPT_SEQUENCE_INIT(seq_Feral_ClawSwipe_StalkLeft) // FUNCTION: SHH 0x10965c10 // FUNCTION: SHH360 0x82cdd4c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "FRL_ClawSwipe_L";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ClawSwipe_StalkLeft) // FUNCTION: SHH 0x10965c50 // FUNCTION: SHH360 0x82cdd4f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10965e70 // FUNCTION: SHH360 0x82cdb208














	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10965e90 // FUNCTION: SHH360 0x82cdb210
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, false); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, false);) // FUNCTION: SHH 0x10965eb0 // FUNCTION: SHH360 0x82cdb218


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10965ef0 // FUNCTION: SHH360 0x82cdb260


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x10965f20 // FUNCTION: SHH360 0x82cdb270
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(31, 31, 0), c.CurSequence_SetCategory(_sqcat_vulnerable, true, -1); c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, true); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, true);) // FUNCTION: SHH 0x10965f40 // FUNCTION: SHH360 0x82cdb278



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(32, 38, -1), ) // FUNCTION: SHH 0x10965f90 // FUNCTION: SHH360 0x82cdb2d8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(39, 39, 0), c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, false); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, false); c.CurSequence_SetCategory(_sqcat_vulnerable, false, -1);) // FUNCTION: SHH 0x10965fb0 // FUNCTION: SHH360 0x82cdb2e0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x10966000 // FUNCTION: SHH360 0x82cdb340
SCRIPT_SEQUENCE_TICK(seq_Feral_ClawSwipe_StalkLeft, char_script_Feral) // FUNCTION: SHH 0x10966020 // FUNCTION: SHH360 0x82cdb348
	c.Melee_OfferPerfectDefense("Dodge_L", 23, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ClawSwipe_StalkLeft) // FUNCTION: SHH360 0x82cdf3b0



short sq_idx_Feral_ClawSwipe_StalkRight;
SCRIPT_SEQUENCE(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, "Feral_ClawSwipe_StalkRight", sq_idx_Feral_ClawSwipe_StalkRight) // FUNCTION: SHH 0x10966060 // FUNCTION: SHH360 0x82cdf400

SCRIPT_SEQUENCE_INIT(seq_Feral_ClawSwipe_StalkRight) // FUNCTION: SHH 0x109660b0 // FUNCTION: SHH360 0x82cdd6f8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "FRL_ClawSwipe_R";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ClawSwipe_StalkRight) // FUNCTION: SHH 0x109660f0 // FUNCTION: SHH360 0x82cdd730
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10966310 // FUNCTION: SHH360 0x82cdb390
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSoundVar = c.giRandom(1, 3);) // FUNCTION: SHH 0x10966330 // FUNCTION: SHH360 0x82cdb398














	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, false); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, false);) // FUNCTION: SHH 0x10966360 // FUNCTION: SHH360 0x82cdb3d8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109663a0 // FUNCTION: SHH360 0x82cdb420


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x109663d0 // FUNCTION: SHH360 0x82cdb430
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(31, 31, 0), c.CurSequence_SetCategory(_sqcat_vulnerable, true, -1); c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, true); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, true);) // FUNCTION: SHH 0x109663f0 // FUNCTION: SHH360 0x82cdb438



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(32, 38, -1), ) // FUNCTION: SHH 0x10966440 // FUNCTION: SHH360 0x82cdb498
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(39, 39, 0), c.Coll_EnableOffensive(c.m_capsule_DLeftForeArm, false); c.Coll_EnableOffensive(c.m_capsule_DRightForeArm, false); c.CurSequence_SetCategory(_sqcat_vulnerable, false, -1);) // FUNCTION: SHH 0x10966460 // FUNCTION: SHH360 0x82cdb4a0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ClawSwipe_StalkRight, char_script_Feral, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x109664b0 // FUNCTION: SHH360 0x82cdb500
SCRIPT_SEQUENCE_TICK(seq_Feral_ClawSwipe_StalkRight, char_script_Feral) // FUNCTION: SHH 0x109664d0 // FUNCTION: SHH360 0x82cdb508
	c.Melee_OfferPerfectDefense("Dodge_L", 23, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ClawSwipe_StalkRight) // FUNCTION: SHH360 0x82cdf468











short sq_idx_Feral_HeadButt_Left;
SCRIPT_SEQUENCE(seq_Feral_HeadButt_Left, char_script_Feral, "Feral_HeadButt_Left", sq_idx_Feral_HeadButt_Left) // FUNCTION: SHH 0x10966510 // FUNCTION: SHH360 0x82cdf4b8

SCRIPT_SEQUENCE_INIT(seq_Feral_HeadButt_Left) // FUNCTION: SHH 0x10966560 // FUNCTION: SHH360 0x82cdd930
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);

	m_animName = "FRL_HeadButtL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_HeadButt_Left) // FUNCTION: SHH 0x109665b0 // FUNCTION: SHH360 0x82cdd970
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10966a10 // FUNCTION: SHH360 0x82cdb550




	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10966a30 // FUNCTION: SHH360 0x82cdb558
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10966a50 // FUNCTION: SHH360 0x82cdb560









	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10966a80 // FUNCTION: SHH360 0x82cdb570
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10966aa0 // FUNCTION: SHH360 0x82cdb578
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), c.CurSequence_SetCategory(_sqcat_vulnerable, true, -1); c.Anim_SetSpeed(0.1f, 0); if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }) // FUNCTION: SHH 0x10966ac0 // FUNCTION: SHH360 0x82cdb580






	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(18, 18, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }) // FUNCTION: SHH 0x10966b40 // FUNCTION: SHH360 0x82cdb618



	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(19, 19, 0), c.Anim_SetSpeed(1.0f, 0); if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }) // FUNCTION: SHH 0x10966ba0 // FUNCTION: SHH360 0x82cdb688





	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(20, 20, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true); if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }) // FUNCTION: SHH 0x10966c10 // FUNCTION: SHH360 0x82cdb708









	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(21, 21, 0), ) // FUNCTION: SHH 0x10966c80 // FUNCTION: SHH360 0x82cdb788


	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(22, 22, 0), ) // FUNCTION: SHH 0x10966ca0 // FUNCTION: SHH360 0x82cdb790
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(23, 29, -1), ) // FUNCTION: SHH 0x10966cc0 // FUNCTION: SHH360 0x82cdb798


	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(30, 30, 0), ) // FUNCTION: SHH 0x10966ce0 // FUNCTION: SHH360 0x82cdb7a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(31, 34, -1), ) // FUNCTION: SHH 0x10966d00 // FUNCTION: SHH360 0x82cdb7a8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(35, 35, 0),


		c.Coll_EnableOffensive(c.m_capsule_Dhead, false);
		c.CurSequence_SetCategory(66, false, -1);) // FUNCTION: SHH 0x10966d20 // FUNCTION: SHH360 0x82cdb7b0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Left, char_script_Feral, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x10966d60 // FUNCTION: SHH360 0x82cdb800
SCRIPT_SEQUENCE_TICK(seq_Feral_HeadButt_Left, char_script_Feral) // FUNCTION: SHH 0x10966d80 // FUNCTION: SHH360 0x82cdb808
	c.Melee_OfferPerfectDefense("Dodge_L", 20, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_HeadButt_Left) // FUNCTION: SHH360 0x82cdf520



short sq_idx_Feral_HeadButt_Right;
SCRIPT_SEQUENCE(seq_Feral_HeadButt_Right, char_script_Feral, "Feral_HeadButt_Right", sq_idx_Feral_HeadButt_Right) // FUNCTION: SHH 0x10966dc0 // FUNCTION: SHH360 0x82cdf570

SCRIPT_SEQUENCE_INIT(seq_Feral_HeadButt_Right) // FUNCTION: SHH 0x10966e10 // FUNCTION: SHH360 0x82cddd70
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);

	m_animName = "FRL_HeadButtR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_HeadButt_Right) // FUNCTION: SHH 0x10966e60 // FUNCTION: SHH360 0x82cdddb0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10967070 // FUNCTION: SHH360 0x82cdb850

	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10967090 // FUNCTION: SHH360 0x82cdb858
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109670b0 // FUNCTION: SHH360 0x82cdb860


	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x109670e0 // FUNCTION: SHH360 0x82cdb870
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(20, 20, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x10967100 // FUNCTION: SHH360 0x82cdb878





	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(21, 29, -1), ) // FUNCTION: SHH 0x10967130 // FUNCTION: SHH360 0x82cdb888
	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(30, 30, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, false);) // FUNCTION: SHH 0x10967150 // FUNCTION: SHH360 0x82cdb890

	SCRIPT_SEQUENCE_EVENT(seq_Feral_HeadButt_Right, char_script_Feral, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10967180 // FUNCTION: SHH360 0x82cdb8a0
SCRIPT_SEQUENCE_TICK(seq_Feral_HeadButt_Right, char_script_Feral) // FUNCTION: SHH 0x109671a0 // FUNCTION: SHH360 0x82cdb8a8
	c.Melee_OfferPerfectDefense("Dodge_R", 20, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_HeadButt_Right) // FUNCTION: SHH360 0x82cdf5d8












































































































































































short sq_idx_Feral_RunF_Attack;
SCRIPT_SEQUENCE(seq_Feral_RunF_Attack, char_script_Feral, "Feral_RunF_Attack", sq_idx_Feral_RunF_Attack) // FUNCTION: SHH 0x109671e0 // FUNCTION: SHH360 0x82cdf628

SCRIPT_SEQUENCE_INIT(seq_Feral_RunF_Attack) // FUNCTION: SHH 0x10967230 // FUNCTION: SHH360 0x82cddf98
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);



	m_speed = 0.8f;
	m_animName = "FRL_RunF_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_RunF_Attack) // FUNCTION: SHH 0x10967280 // FUNCTION: SHH360 0x82cddfd8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10967360 // FUNCTION: SHH360 0x82cdb8f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxFeralRun, 1.0f);) // FUNCTION: SHH 0x10967380 // FUNCTION: SHH360 0x82cdb8f8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxFeralRun);) // FUNCTION: SHH 0x109673b0 // FUNCTION: SHH360 0x82cdb910


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Blend(sq_idx_Feral_RunF_Attack2, 0, 10, false);

		c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x109673e0 // FUNCTION: SHH360 0x82cdb920
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10967430 // FUNCTION: SHH360 0x82cdb988
SCRIPT_SEQUENCE_TICK(seq_Feral_RunF_Attack, char_script_Feral) // FUNCTION: SHH 0x10967450 // FUNCTION: SHH360 0x82cdb990
	if (c.Target_DistanceWithin(100.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget))
	{
		c.BlendFromCommittedState(-1, -1);
	}
	else
	{
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24);
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_Grapple_Attempt, 0, 10, true, 24);
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_BackGrapple_Attempt, 0, 10, true, 24);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_RunF_Attack) // FUNCTION: SHH360 0x82cdf690



short sq_idx_Feral_RunF_Attack2;
SCRIPT_SEQUENCE(seq_Feral_RunF_Attack2, char_script_Feral, "Feral_RunF_Attack2", sq_idx_Feral_RunF_Attack2) // FUNCTION: SHH 0x10967550 // FUNCTION: SHH360 0x82cdf6e0

SCRIPT_SEQUENCE_INIT(seq_Feral_RunF_Attack2) // FUNCTION: SHH 0x109675a0 // FUNCTION: SHH360 0x82cde0c8
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_speed = 0.8f;
	m_animName = "FRL_ScurryF";


SCRIPT_SEQUENCE_EVENTS(seq_Feral_RunF_Attack2) // FUNCTION: SHH 0x109675f0 // FUNCTION: SHH360 0x82cde108
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109676d0 // FUNCTION: SHH360 0x82cdbae0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxFeralSprint, 1.0f);) // FUNCTION: SHH 0x109676f0 // FUNCTION: SHH360 0x82cdbae8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxFeralSprint);) // FUNCTION: SHH 0x10967720 // FUNCTION: SHH360 0x82cdbb00


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10967750 // FUNCTION: SHH360 0x82cdbb10
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Attack2, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10967790 // FUNCTION: SHH360 0x82cdbb68
SCRIPT_SEQUENCE_TICK(seq_Feral_RunF_Attack2, char_script_Feral) // FUNCTION: SHH 0x109677b0 // FUNCTION: SHH360 0x82cdbb70
	if (c.Target_DistanceWithin(100.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget))
	{
		c.BlendFromCommittedState(-1, -1);
	}
	else
	{
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24);
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_Grapple_Attempt, 0, 10, true, 24);
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_BackGrapple_Attempt, 0, 10, true, 24);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_RunF_Attack2) // FUNCTION: SHH360 0x82cdf748











short sq_idx_Feral_Chomp_Left;
SCRIPT_SEQUENCE(seq_Feral_Chomp_Left, char_script_Feral, "Feral_Chomp_Left", sq_idx_Feral_Chomp_Left) // FUNCTION: SHH 0x109678b0 // FUNCTION: SHH360 0x82cdf798

SCRIPT_SEQUENCE_INIT(seq_Feral_Chomp_Left) // FUNCTION: SHH 0x10967900 // FUNCTION: SHH360 0x82cde1f8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);

	m_animName = "FRL_Run_ChompL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Chomp_Left) // FUNCTION: SHH 0x10967950 // FUNCTION: SHH360 0x82cde238
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10967be0 // FUNCTION: SHH360 0x82cdbcc0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10967c00 // FUNCTION: SHH360 0x82cdbcc8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10967c30 // FUNCTION: SHH360 0x82cdbcd8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, -15, 0.0f); }) // FUNCTION: SHH 0x10967c50 // FUNCTION: SHH360 0x82cdbce0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(18, 23, -1), ) // FUNCTION: SHH 0x10967cb0 // FUNCTION: SHH360 0x82cdbd50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(24, 24, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x10967cd0 // FUNCTION: SHH360 0x82cdbd58


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(25, 33, -1), ) // FUNCTION: SHH 0x10967d00 // FUNCTION: SHH360 0x82cdbd68
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, false);) // FUNCTION: SHH 0x10967d20 // FUNCTION: SHH360 0x82cdbd70


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Left, char_script_Feral, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x10967d50 // FUNCTION: SHH360 0x82cdbd80
SCRIPT_SEQUENCE_TICK(seq_Feral_Chomp_Left, char_script_Feral) // FUNCTION: SHH 0x10967d70 // FUNCTION: SHH360 0x82cdbd88

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Chomp_Left) // FUNCTION: SHH360 0x82cdf800



short sq_idx_Feral_Chomp_Right;
SCRIPT_SEQUENCE(seq_Feral_Chomp_Right, char_script_Feral, "Feral_Chomp_Right", sq_idx_Feral_Chomp_Right) // FUNCTION: SHH 0x10967da0 // FUNCTION: SHH360 0x82cdf850

SCRIPT_SEQUENCE_INIT(seq_Feral_Chomp_Right) // FUNCTION: SHH 0x10967df0 // FUNCTION: SHH360 0x82cde4a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_run);

	m_animName = "FRL_Run_ChompR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Chomp_Right) // FUNCTION: SHH 0x10967e40 // FUNCTION: SHH360 0x82cde4e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109680d0 // FUNCTION: SHH360 0x82cdbd90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109680f0 // FUNCTION: SHH360 0x82cdbd98


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10968120 // FUNCTION: SHH360 0x82cdbda8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 15, 0.0f); }) // FUNCTION: SHH 0x10968140 // FUNCTION: SHH360 0x82cdbdb0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(18, 23, -1), ) // FUNCTION: SHH 0x109681a0 // FUNCTION: SHH360 0x82cdbe20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(24, 24, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x109681c0 // FUNCTION: SHH360 0x82cdbe28


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(25, 33, -1), ) // FUNCTION: SHH 0x109681f0 // FUNCTION: SHH360 0x82cdbe38
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, false);) // FUNCTION: SHH 0x10968210 // FUNCTION: SHH360 0x82cdbe40


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Chomp_Right, char_script_Feral, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x10968240 // FUNCTION: SHH360 0x82cdbe50
SCRIPT_SEQUENCE_TICK(seq_Feral_Chomp_Right, char_script_Feral) // FUNCTION: SHH 0x10968260 // FUNCTION: SHH360 0x82cdbe58

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Chomp_Right) // FUNCTION: SHH360 0x82cdf8b8













short sq_idx_Feral_Howl;
SCRIPT_SEQUENCE(seq_Feral_Howl, char_script_Feral, "Feral_Howl", sq_idx_Feral_Howl) // FUNCTION: SHH 0x10968290 // FUNCTION: SHH360 0x82cdf908

SCRIPT_SEQUENCE_INIT(seq_Feral_Howl) // FUNCTION: SHH 0x109682e0 // FUNCTION: SHH360 0x82cde748
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_Stalk_Idle2";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Howl) // FUNCTION: SHH 0x10968320 // FUNCTION: SHH360 0x82cde780
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10968480 // FUNCTION: SHH360 0x82cdbe60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSoundVar = c.giRandom(1, 2);) // FUNCTION: SHH 0x109684a0 // FUNCTION: SHH360 0x82cdbe68










	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109684d0 // FUNCTION: SHH360 0x82cdbea8



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TFrameRangeCondition condition(0, 54, -1), ) // FUNCTION: SHH 0x10968500 // FUNCTION: SHH360 0x82cdbeb8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TFrameRangeCondition condition(55, 55, 0), if (c.IsInInfoBound(31, 0, 0, 0)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_Charge, 0, 10, true, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24); } else { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_Charge, 0, 10, true, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24); if (c.rTargetHeightDiff <= 15.0f) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_Grapple_Attempt, 0, 10, true, 24); } }) // FUNCTION: SHH 0x10968520 // FUNCTION: SHH360 0x82cdbec0


























	SCRIPT_SEQUENCE_EVENT(seq_Feral_Howl, char_script_Feral, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x10968640 // FUNCTION: SHH360 0x82cdc018
SCRIPT_SEQUENCE_TICK(seq_Feral_Howl, char_script_Feral) // FUNCTION: SHH 0x10968660 // FUNCTION: SHH360 0x82cdc020
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Howl) // FUNCTION: SHH360 0x82cdf970



short sq_idx_Feral_Charge;
SCRIPT_SEQUENCE(seq_Feral_Charge, char_script_Feral, "Feral_Charge", sq_idx_Feral_Charge) // FUNCTION: SHH 0x109686d0 // FUNCTION: SHH360 0x82cdf9c0

SCRIPT_SEQUENCE_INIT(seq_Feral_Charge) // FUNCTION: SHH 0x10968720 // FUNCTION: SHH360 0x82cde8d8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_ScurryF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Charge) // FUNCTION: SHH 0x10968760 // FUNCTION: SHH360 0x82cde910
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109688e0 // FUNCTION: SHH360 0x82cdc090
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxFeralSprint, 1.0f);) // FUNCTION: SHH 0x10968900 // FUNCTION: SHH360 0x82cdc098


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxFeralSprint);) // FUNCTION: SHH 0x10968930 // FUNCTION: SHH360 0x82cdc0b0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_Charge1, 0, 0, false);) // FUNCTION: SHH 0x10968960 // FUNCTION: SHH360 0x82cdc0c0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10968990 // FUNCTION: SHH360 0x82cdc0e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TFrameRangeCondition condition(16, 16, 0), if (c.IsInInfoBound(31, 0, 0, 0)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_QuickBite, 0, 10, true, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24); } else { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_QuickBite, 0, 10, true, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24); if (c.rTargetHeightDiff <= 15.0f) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_Grapple_Attempt, 0, 10, true, 24); } }) // FUNCTION: SHH 0x109689b0 // FUNCTION: SHH360 0x82cdc0e8














	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10968ad0 // FUNCTION: SHH360 0x82cdc240
SCRIPT_SEQUENCE_TICK(seq_Feral_Charge, char_script_Feral) // FUNCTION: SHH 0x10968af0 // FUNCTION: SHH360 0x82cdc248
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Charge) // FUNCTION: SHH360 0x82cdfa28



short sq_idx_Feral_Charge1;
SCRIPT_SEQUENCE(seq_Feral_Charge1, char_script_Feral, "Feral_Charge1", sq_idx_Feral_Charge1) // FUNCTION: SHH 0x10968b60 // FUNCTION: SHH360 0x82cdfa78

SCRIPT_SEQUENCE_INIT(seq_Feral_Charge1) // FUNCTION: SHH 0x10968bb0 // FUNCTION: SHH360 0x82cdea80
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_ScurryF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Charge1) // FUNCTION: SHH 0x10968bf0 // FUNCTION: SHH360 0x82cdeab8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10968d70 // FUNCTION: SHH360 0x82cdc2b8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxFeralSprint, 1.0f);) // FUNCTION: SHH 0x10968d90 // FUNCTION: SHH360 0x82cdc2c0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxFeralSprint);) // FUNCTION: SHH 0x10968dc0 // FUNCTION: SHH360 0x82cdc2d8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10968df0 // FUNCTION: SHH360 0x82cdc2e8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TFrameRangeCondition condition(0, 7, -1), ) // FUNCTION: SHH 0x10968e20 // FUNCTION: SHH360 0x82cdc2f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TFrameRangeCondition condition(8, 16, -1), if (c.IsInInfoBound(31, 0, 0, 0)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_QuickBite, 0, 10, true, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24); } else { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_QuickBite, 0, 10, true, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24); if (c.rTargetHeightDiff <= 15.0f) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Feral_Grapple_Attempt, 0, 10, true, 24); } }) // FUNCTION: SHH 0x10968e40 // FUNCTION: SHH360 0x82cdc300














	SCRIPT_SEQUENCE_EVENT(seq_Feral_Charge1, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10968f60 // FUNCTION: SHH360 0x82cdc458
SCRIPT_SEQUENCE_TICK(seq_Feral_Charge1, char_script_Feral) // FUNCTION: SHH 0x10968f80 // FUNCTION: SHH360 0x82cdc460
	if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Charge1) // FUNCTION: SHH360 0x82cdfae0












short sq_idx_Feral_QuickBite;
SCRIPT_SEQUENCE(seq_Feral_QuickBite, char_script_Feral, "Feral_QuickBite", sq_idx_Feral_QuickBite) // FUNCTION: SHH 0x10968ff0 // FUNCTION: SHH360 0x82cdfb30

SCRIPT_SEQUENCE_INIT(seq_Feral_QuickBite) // FUNCTION: SHH 0x10969040 // FUNCTION: SHH360 0x82cdec28
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_QuickBite";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_QuickBite) // FUNCTION: SHH 0x10969080 // FUNCTION: SHH360 0x82cdec60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10969300 // FUNCTION: SHH360 0x82cdc4d0










	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10969320 // FUNCTION: SHH360 0x82cdc4d8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10969340 // FUNCTION: SHH360 0x82cdc4e0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dhead, false);) // FUNCTION: SHH 0x10969370 // FUNCTION: SHH360 0x82cdc4f0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x109693a0 // FUNCTION: SHH360 0x82cdc500

	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(25, 25, 0),
		c.bVulnerable = true;) // FUNCTION: SHH 0x109693c0 // FUNCTION: SHH360 0x82cdc508
	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(26, 26, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, true);) // FUNCTION: SHH 0x109693e0 // FUNCTION: SHH360 0x82cdc518



	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(27, 39, -1), ) // FUNCTION: SHH 0x10969410 // FUNCTION: SHH360 0x82cdc528
	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(40, 40, 0), c.Coll_EnableOffensive(c.m_capsule_Dhead, false); c.bVulnerable = false;) // FUNCTION: SHH 0x10969430 // FUNCTION: SHH360 0x82cdc530









	SCRIPT_SEQUENCE_EVENT(seq_Feral_QuickBite, char_script_Feral, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x10969470 // FUNCTION: SHH360 0x82cdc570
SCRIPT_SEQUENCE_TICK(seq_Feral_QuickBite, char_script_Feral) // FUNCTION: SHH 0x10969490 // FUNCTION: SHH360 0x82cdc578
	c.Melee_OfferPerfectDefense("Dodge_L", 14, 24, 5);
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_QuickBite) // FUNCTION: SHH360 0x82cdfb98

// FUNCTION: SHH360 0x831b13a8 static ??__Eseq_Feral_Grapple_Attempt_inst@seq_Feral_Grapple_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1420 static ??__Eseq_Feral_BackGrapple_Attempt_inst@seq_Feral_BackGrapple_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1498 static ??__Eseq_Feral_Grapple_Attempt_StalkRight_inst@seq_Feral_Grapple_Attempt_StalkRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1510 static ??__Eseq_Feral_Grapple_Attempt_StalkLeft_inst@seq_Feral_Grapple_Attempt_StalkLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1588 static ??__Eseq_Feral_Knockdown_AttemptL_inst@seq_Feral_Knockdown_AttemptL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1600 static ??__Eseq_Feral_Knockdown_AttemptR_inst@seq_Feral_Knockdown_AttemptR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1678 static ??__Eseq_Feral_ClawSwipe_inst@seq_Feral_ClawSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b16f0 static ??__Eseq_Feral_ClawSwipe_StalkLeft_inst@seq_Feral_ClawSwipe_StalkLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1768 static ??__Eseq_Feral_ClawSwipe_StalkRight_inst@seq_Feral_ClawSwipe_StalkRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b17e0 static ??__Eseq_Feral_HeadButt_Left_inst@seq_Feral_HeadButt_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1858 static ??__Eseq_Feral_HeadButt_Right_inst@seq_Feral_HeadButt_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b18d0 static ??__Eseq_Feral_RunF_Attack_inst@seq_Feral_RunF_Attack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1948 static ??__Eseq_Feral_RunF_Attack2_inst@seq_Feral_RunF_Attack2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b19c0 static ??__Eseq_Feral_Chomp_Left_inst@seq_Feral_Chomp_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1a38 static ??__Eseq_Feral_Chomp_Right_inst@seq_Feral_Chomp_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1ab0 static ??__Eseq_Feral_Howl_inst@seq_Feral_Howl_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1b28 static ??__Eseq_Feral_Charge_inst@seq_Feral_Charge_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1ba0 static ??__Eseq_Feral_Charge1_inst@seq_Feral_Charge1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1c18 static ??__Eseq_Feral_QuickBite_inst@seq_Feral_QuickBite_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee838 static ??__Fseq_Feral_Grapple_Attempt_inst@seq_Feral_Grapple_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee890 static ??__Fseq_Feral_BackGrapple_Attempt_inst@seq_Feral_BackGrapple_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee8e8 static ??__Fseq_Feral_Grapple_Attempt_StalkRight_inst@seq_Feral_Grapple_Attempt_StalkRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee940 static ??__Fseq_Feral_Grapple_Attempt_StalkLeft_inst@seq_Feral_Grapple_Attempt_StalkLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee998 static ??__Fseq_Feral_Knockdown_AttemptL_inst@seq_Feral_Knockdown_AttemptL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee9f0 static ??__Fseq_Feral_Knockdown_AttemptR_inst@seq_Feral_Knockdown_AttemptR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eea48 static ??__Fseq_Feral_ClawSwipe_inst@seq_Feral_ClawSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eeaa0 static ??__Fseq_Feral_ClawSwipe_StalkLeft_inst@seq_Feral_ClawSwipe_StalkLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eeaf8 static ??__Fseq_Feral_ClawSwipe_StalkRight_inst@seq_Feral_ClawSwipe_StalkRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eeb50 static ??__Fseq_Feral_HeadButt_Left_inst@seq_Feral_HeadButt_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eeba8 static ??__Fseq_Feral_HeadButt_Right_inst@seq_Feral_HeadButt_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eec00 static ??__Fseq_Feral_RunF_Attack_inst@seq_Feral_RunF_Attack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eec58 static ??__Fseq_Feral_RunF_Attack2_inst@seq_Feral_RunF_Attack2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eecb0 static ??__Fseq_Feral_Chomp_Left_inst@seq_Feral_Chomp_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eed08 static ??__Fseq_Feral_Chomp_Right_inst@seq_Feral_Chomp_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eed60 static ??__Fseq_Feral_Howl_inst@seq_Feral_Howl_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eedb8 static ??__Fseq_Feral_Charge_inst@seq_Feral_Charge_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eee10 static ??__Fseq_Feral_Charge1_inst@seq_Feral_Charge1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eee68 static ??__Fseq_Feral_QuickBite_inst@seq_Feral_QuickBite_namespace@@YAXXZ
