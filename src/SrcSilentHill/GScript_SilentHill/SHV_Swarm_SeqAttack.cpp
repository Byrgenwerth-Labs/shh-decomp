// SHV_Swarm_SeqAttack.cpp
#include "SHV_SwarmCharacter.h"
#include "AutoGenCharSeq.h"
#include "StdMathTrig.h"
static bool bSwarmOneTimeHUDHack = true;







short sq_idx_Swarm_Death;
SCRIPT_SEQUENCE(seq_Swarm_Death, char_script_Swarm, "Swarm_Death", sq_idx_Swarm_Death) // FUNCTION: SHH 0x109ca140 // FUNCTION: SHH360 0x82d2bda8

SCRIPT_SEQUENCE_INIT(seq_Swarm_Death) // FUNCTION: SHH 0x109ca190 // FUNCTION: SHH360 0x82d27fa0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Swm_Stunned_OnFront";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Death) // FUNCTION: SHH 0x109ca1d0 // FUNCTION: SHH360 0x82d27fd8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Death, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_Death, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ca250 // FUNCTION: SHH 0x109ca270 // FUNCTION: SHH360 0x82d253d8 // FUNCTION: SHH360 0x82d253e0
SCRIPT_SEQUENCE_TICK(seq_Swarm_Death, char_script_Swarm) // FUNCTION: SHH 0x109ca290 // FUNCTION: SHH360 0x82d253e8
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Death) // FUNCTION: SHH360 0x82d2a9f0



short sq_idx_Swarm_Grapple_Tell;
SCRIPT_SEQUENCE(seq_Swarm_Grapple_Tell, char_script_Swarm, "Swarm_Grapple_Tell", sq_idx_Swarm_Grapple_Tell) // FUNCTION: SHH 0x109ca2c0 // FUNCTION: SHH360 0x82d2aa40
SCRIPT_SEQUENCE_INIT(seq_Swarm_Grapple_Tell) // FUNCTION: SHH 0x109ca310 // FUNCTION: SHH360 0x82d28080
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Tell";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Grapple_Tell) // FUNCTION: SHH 0x109ca350 // FUNCTION: SHH360 0x82d280b8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Tell, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109ca410 // FUNCTION: SHH360 0x82d253f0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Tell, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nAttachID = c.Swarm_GetNextAvailableAttachment(-1); if (c.nAttachID >= 0) { c.Swarm_ClaimOrUnClaimBone(true, c.nAttachID, 0); if (c.bIsFlyer) { c.Blend(sq_idx_Swarm_Grapple_Attempt_Flying, 0, 4, false); } } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x109ca430 // FUNCTION: SHH360 0x82d253f8









	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Tell, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.nAttachID >= 0) { c.Blend(sq_idx_Swarm_Grapple_Attempt, 0, 8, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x109ca4b0 // FUNCTION: SHH360 0x82d25498





	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Tell, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ca500 // FUNCTION: SHH360 0x82d254d0
SCRIPT_SEQUENCE_TICK(seq_Swarm_Grapple_Tell, char_script_Swarm) // FUNCTION: SHH 0x109ca520 // FUNCTION: SHH360 0x82d254d8
	c.Rotate_FaceTarget(c.stalkTarget, 50.0f, 0, 0.0f);
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Grapple_Tell) // FUNCTION: SHH360 0x82d2aaa8



short sq_idx_Swarm_Grapple_Attempt;
SCRIPT_SEQUENCE(seq_Swarm_Grapple_Attempt, char_script_Swarm, "Swarm_Grapple_Attempt", sq_idx_Swarm_Grapple_Attempt) // FUNCTION: SHH 0x109ca570 // FUNCTION: SHH360 0x82d2aaf8
SCRIPT_SEQUENCE_INIT(seq_Swarm_Grapple_Attempt) // FUNCTION: SHH 0x109ca5c0 // FUNCTION: SHH360 0x82d28190
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_inair);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Leap";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Grapple_Attempt) // FUNCTION: SHH 0x109ca610 // FUNCTION: SHH360 0x82d281d0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attempt, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109ca770 // FUNCTION: SHH360 0x82d25528
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attempt, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Swarm_AttachToAttachmentPoint()) { c.Blend(c.Swarm_GetAttachSequence(c.Swarm_WhatAmIAttachedTo()), 0, 8, false); if (!c.IMS_IsUsingIMS(c.stalkTarget) && c.Swarm_IsTargetSequenceAppropriateForReaction(c.stalkTarget)) { c.Target_Trans("Human_SwarmAttach_React", 12, 0, false, 0, 1.0f, false, 0); } } else { c.Blend(sq_idx_Swarm_Hover, 0, 4, false); }) // FUNCTION: SHH 0x109ca790 // FUNCTION: SHH360 0x82d25530










	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attempt, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x109ca840 // FUNCTION: SHH360 0x82d25628
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attempt, char_script_Swarm, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x109ca860 // FUNCTION: SHH360 0x82d25630
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attempt, char_script_Swarm, TFrameRangeCondition condition(35, 35, 0),
		c.nSwarmTargetableStatus = 0;
		c.SetSqCat(30, false);


		c.Swarm_StartFlyingToAttachment(c.nAttachID, 0.3f);
		c.Swarm_SetStartTangentOffset(0.0f, 20.0f, 0.0f, 1.0f);
		c.Swarm_SetEndTangentOffset(0.0f, 100.0f, 0.0f, 2.0f);
		c.Swarm_SetEndOffset(-50.0f, 0.0f, 0.0f, 2.0f);) // FUNCTION: SHH 0x109ca880 // FUNCTION: SHH360 0x82d25638
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attempt, char_script_Swarm, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x109ca940 // FUNCTION: SHH360 0x82d25708
SCRIPT_SEQUENCE_TICK(seq_Swarm_Grapple_Attempt, char_script_Swarm) // FUNCTION: SHH 0x109ca960 // FUNCTION: SHH360 0x82d25710
	if (c.Swarm_HowMuchFlightIsComplete() > 0.95f && c.Swarm_AttachToAttachmentPoint())
	{
		c.Blend(c.Swarm_GetAttachSequence(c.Swarm_WhatAmIAttachedTo()), 0, 8, false);
		if (!c.IMS_IsUsingIMS(c.stalkTarget) && c.Swarm_IsTargetSequenceAppropriateForReaction(c.stalkTarget))
		{
			c.Target_Trans("Human_SwarmAttach_React", 12, 0, false, 0, 1.0f, false, 0);
		}
	}




SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Grapple_Attempt) // FUNCTION: SHH360 0x82d2ab60



short sq_idx_Swarm_Grapple_Attempt_Flying;
SCRIPT_SEQUENCE(seq_Swarm_Grapple_Attempt_Flying, char_script_Swarm, "Swarm_Grapple_Attempt_Flying", sq_idx_Swarm_Grapple_Attempt_Flying) // FUNCTION: SHH 0x109caa30 // FUNCTION: SHH360 0x82d2abb0
SCRIPT_SEQUENCE_INIT(seq_Swarm_Grapple_Attempt_Flying) // FUNCTION: SHH 0x109caa80 // FUNCTION: SHH360 0x82d28328
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_inair);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Leap";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Grapple_Attempt_Flying) // FUNCTION: SHH 0x109caad0 // FUNCTION: SHH360 0x82d28368
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attempt_Flying, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109cac30 // FUNCTION: SHH360 0x82d257f8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attempt_Flying, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_Hover, 0, 4, false);) // FUNCTION: SHH 0x109cac50 // FUNCTION: SHH360 0x82d25800

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attempt_Flying, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Swarm_StopFlying();
		c.Swarm_DetachMyself();
		c.nAttachID = -1;) // FUNCTION: SHH 0x109cac80 // FUNCTION: SHH360 0x82d25820
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attempt_Flying, char_script_Swarm, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x109cacc0 // FUNCTION: SHH360 0x82d25860
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attempt_Flying, char_script_Swarm, TFrameRangeCondition condition(35, 35, 0),
		c.SetSqCat(30, false);


		c.Swarm_StartFlyingToAttachment(c.nAttachID, 0.3f);
		c.Swarm_SetStartTangentOffset(0.0f, 20.0f, 0.0f, 1.0f);
		c.Swarm_SetEndTangentOffset(0.0f, 100.0f, 0.0f, 2.0f);
		c.Swarm_SetEndOffset(-50.0f, 0.0f, 0.0f, 2.0f);) // FUNCTION: SHH 0x109cace0 // FUNCTION: SHH360 0x82d25868
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attempt_Flying, char_script_Swarm, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x109cada0 // FUNCTION: SHH360 0x82d25930
SCRIPT_SEQUENCE_TICK(seq_Swarm_Grapple_Attempt_Flying, char_script_Swarm) // FUNCTION: SHH 0x109cadc0 // FUNCTION: SHH360 0x82d25938
	if (c.Anim_GetTick(0) > 35 && c.Swarm_HowMuchFlightIsComplete() > 0.55f)
	{
		c.Blend(sq_idx_Swarm_Hover, 0, 4, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Grapple_Attempt_Flying) // FUNCTION: SHH360 0x82d2ac18
short sq_idx_Swarm_Hover;
SCRIPT_SEQUENCE(seq_Swarm_Hover, char_script_Swarm, "Swarm_Hover", sq_idx_Swarm_Hover) // FUNCTION: SHH 0x109cae30 // FUNCTION: SHH360 0x82d2ac68
SCRIPT_SEQUENCE_INIT(seq_Swarm_Hover) // FUNCTION: SHH 0x109cae80 // FUNCTION: SHH360 0x82d284c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_inair);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_Fly_Idle";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Hover) // FUNCTION: SHH 0x109caed0 // FUNCTION: SHH360 0x82d28500
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Hover, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109caf90 // FUNCTION: SHH360 0x82d259b0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Hover, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Coll_EnableDefensive(c.m_capsule_Dbind_spine, true); c.nSwarmTargetableStatus = 2; c.fTimeInFlight = 0.0f;) // FUNCTION: SHH 0x109cafb0 // FUNCTION: SHH360 0x82d259b8



	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Hover, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableDefensive(c.m_capsule_Dbind_spine, false);) // FUNCTION: SHH 0x109cb000 // FUNCTION: SHH360 0x82d25a10
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Hover, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109cb030 // FUNCTION: SHH360 0x82d25a20
SCRIPT_SEQUENCE_TICK(seq_Swarm_Hover, char_script_Swarm) // FUNCTION: SHH 0x109cb050 // FUNCTION: SHH360 0x82d25a28
	c.fTimeInFlight++;
	if (MAbs(c.fHoverX) > 60.0)
	{
		c.nHoverDir *= -1;
	}
	c.fHoverX += (c.nHoverDir * 6);
	c.fHoverY += (c.nHoverDir * 6);
	c.Phys_SetVeloc(c.fHoverX, c.fHoverY, 0.0f);
	c.Rotate_FaceTarget(c.stalkTarget, 50.0f, 0, 0.0f);
	if (c.fTimeInFlight > 2.5f && c.nAttachID == -1)
	{
		c.nAttachID = c.Swarm_GetNextAvailableAttachment(-1);
		if (c.nAttachID >= 0)
		{
			c.Swarm_ClaimOrUnClaimBone(true, c.nAttachID, 0);
			c.Blend(sq_idx_Swarm_Grapple_Attach, 0, 4, false);
		}
		else
		{
			c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false);
		}
	}












SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Hover) // FUNCTION: SHH360 0x82d2acd0
short sq_idx_Swarm_Grapple_Attach;
SCRIPT_SEQUENCE(seq_Swarm_Grapple_Attach, char_script_Swarm, "Swarm_Grapple_Attach", sq_idx_Swarm_Grapple_Attach) // FUNCTION: SHH 0x109cb230 // FUNCTION: SHH360 0x82d2ad20
SCRIPT_SEQUENCE_INIT(seq_Swarm_Grapple_Attach) // FUNCTION: SHH 0x109cb280 // FUNCTION: SHH360 0x82d285d8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "Swm_Fly_Forward";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Grapple_Attach) // FUNCTION: SHH 0x109cb2c0 // FUNCTION: SHH360 0x82d28610
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attach, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109cb320 // FUNCTION: SHH360 0x82d25b88
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Attach, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.nSwarmTargetableStatus = 0; c.Swarm_StartFlyingToAttachment(c.nAttachID, 0.3f);) // FUNCTION: SHH 0x109cb340 // FUNCTION: SHH360 0x82d25b90
SCRIPT_SEQUENCE_TICK(seq_Swarm_Grapple_Attach, char_script_Swarm) // FUNCTION: SHH 0x109cb380 // FUNCTION: SHH360 0x82d25bb0
	float time = c.Swarm_HowMuchFlightIsComplete();
	if (time > 0.95f)
	{
		if (c.Swarm_AttachToAttachmentPoint())
		{
			c.Blend(c.Swarm_GetAttachSequence(c.Swarm_WhatAmIAttachedTo()), 0, 8, false);
			if (!c.IMS_IsUsingIMS(c.stalkTarget) && c.Swarm_IsTargetSequenceAppropriateForReaction(c.stalkTarget))
			{
				c.Target_Trans("Human_SwarmAttach_React", 12, 0, false, 0, 1.0f, false, 0);
			}
		}
		else
		{
			c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false);
		}
	}
	else if (time < 0.0)
	{
		c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Grapple_Attach) // FUNCTION: SHH360 0x82d2ad88




short sq_idx_Swarm_Grapple_Failed;
SCRIPT_SEQUENCE(seq_Swarm_Grapple_Failed, char_script_Swarm, "Swarm_Grapple_Failed", sq_idx_Swarm_Grapple_Failed) // FUNCTION: SHH 0x109cb490 // FUNCTION: SHH360 0x82d2add8
SCRIPT_SEQUENCE_INIT(seq_Swarm_Grapple_Failed) // FUNCTION: SHH 0x109cb4e0 // FUNCTION: SHH360 0x82d28680
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_inair);
	m_animName = "Swm_Land";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Grapple_Failed) // FUNCTION: SHH 0x109cb510 // FUNCTION: SHH360 0x82d286a8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Failed, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109cb5f0 // FUNCTION: SHH360 0x82d25cd8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Failed, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Swarm_DetachMyself();
		c.nAttachID = -1;) // FUNCTION: SHH 0x109cb610 // FUNCTION: SHH360 0x82d25ce0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Failed, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 8);) // FUNCTION: SHH 0x109cb640 // FUNCTION: SHH360 0x82d25d18

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Failed, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SetStickToGround(true); c.Phys_ScaleMyGravity(1.0f);) // FUNCTION: SHH 0x109cb670 // FUNCTION: SHH360 0x82d25d28

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Grapple_Failed, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109cb6a0 // FUNCTION: SHH360 0x82d25d70
SCRIPT_SEQUENCE_TICK(seq_Swarm_Grapple_Failed, char_script_Swarm) // FUNCTION: SHH 0x109cb6c0 // FUNCTION: SHH360 0x82d25d78
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Grapple_Failed) // FUNCTION: SHH360 0x82d2ae40

















































short sq_idx_Swarm_ATT_Land_Head; short sq_idx_Swarm_ATT_Suckle_Head;
SCRIPT_SEQUENCE(seq_Swarm_ATT_Land_Head, char_script_Swarm, "Swarm_ATT_Land_Head", sq_idx_Swarm_ATT_Land_Head) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Land_Head) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Swm_Attach_Face2_Land"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Land_Head) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_Head, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_Head, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Damage_Target(1.5f, 0, 0); c.Coll_EnableAllDefensive(false); if (bSwarmOneTimeHUDHack && c.IsMap("M01_Nightmare")) { c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_IMS_REMOVE_SWARM"), 4.75f); bSwarmOneTimeHUDHack = false; }) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_Head, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_ATT_Suckle_Head, 0, 2, false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_Head, char_script_Swarm, TFrameRangeCondition condition(0, 150, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_Head, char_script_Swarm, TFrameRangeCondition condition(151, 151, 0), c.Damage_Target(1.5f, 0, 0); c.FX_ScreenShake(0, 0.05f, 1.5f, 10.0f, 0.1f); c.FX_SpawnTransient(c.fxSWARMATTACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMATTACH")); c.FX_AttachBone(c.fxSWARMATTACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMATTACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_Head, char_script_Swarm, TFrameRangeCondition condition(152, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Land_Head, char_script_Swarm) if (!c.Swarm_AmIAttached()) c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Land_Head) SCRIPT_SEQUENCE(seq_Swarm_ATT_Suckle_Head, char_script_Swarm, "Swarm_ATT_Suckle_Head", sq_idx_Swarm_ATT_Suckle_Head) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Suckle_Head) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_looped); m_animName = "Swm_Attach_Face2_SuckIdle"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Suckle_Head) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_Head, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_Head, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Coll_EnableAllDefensive(false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_Head, char_script_Swarm, TFrameRangeCondition condition(0, 0, 0), c.FX_SpawnTransient(c.fxSWARMSUCK, TIDStringLiteral("IDS_FX_BLOOD_SWARMSUCK")); c.FX_AttachBone(c.fxSWARMSUCK, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMSUCK, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_Head, char_script_Swarm, TFrameRangeCondition condition(1, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Suckle_Head, char_script_Swarm) c.Target_SetTarget(c.stalkTarget); if (!c.Target_IsSqCat(TBitField<96>(_sqcat_grab, _sqcat_grabreact), 0)) { c.Damage_Target(0.08f, 0, 0); } if (!c.Swarm_AmIAttached()) { c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); } SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Suckle_Head) short sq_idx_Swarm_ATT_Land_RightArm; short sq_idx_Swarm_ATT_Suckle_RightArm; // FUNCTION: SHH 0x109cb6f0 // FUNCTION: SHH 0x109cb740 // FUNCTION: SHH 0x109cb770 // FUNCTION: SHH 0x109cb8d0 // FUNCTION: SHH 0x109cb8f0 // FUNCTION: SHH 0x109cb9d0 // FUNCTION: SHH 0x109cba00 // FUNCTION: SHH 0x109cba20 // FUNCTION: SHH 0x109cbb40 // FUNCTION: SHH 0x109cbb60 // FUNCTION: SHH 0x109cbbb0 // FUNCTION: SHH 0x109cbc00 // FUNCTION: SHH 0x109cbc30 // FUNCTION: SHH 0x109cbd10 // FUNCTION: SHH 0x109cbd30 // FUNCTION: SHH 0x109cbd50 // FUNCTION: SHH 0x109cbe30 // FUNCTION: SHH 0x109cbe50 // FUNCTION: SHH360 0x82d2ae90 // FUNCTION: SHH360 0x82d28798 // FUNCTION: SHH360 0x82d287b8 // FUNCTION: SHH360 0x82d25d80 // FUNCTION: SHH360 0x82d25d88 // FUNCTION: SHH360 0x82d25e48 // FUNCTION: SHH360 0x82d25e68 // FUNCTION: SHH360 0x82d25e70 // FUNCTION: SHH360 0x82d25f58 // FUNCTION: SHH360 0x82d25f60 // FUNCTION: SHH360 0x82d2af48 // FUNCTION: SHH360 0x82d28910 // FUNCTION: SHH360 0x82d28938 // FUNCTION: SHH360 0x82d25fc0 // FUNCTION: SHH360 0x82d25fc8 // FUNCTION: SHH360 0x82d25fd8 // FUNCTION: SHH360 0x82d26078 // FUNCTION: SHH360 0x82d2a4b0 // FUNCTION: SHH360 0x82d2aef8 // FUNCTION: SHH360 0x82d2afb0
SCRIPT_SEQUENCE(seq_Swarm_ATT_Land_RightArm, char_script_Swarm, "Swarm_ATT_Land_RightArm", sq_idx_Swarm_ATT_Land_RightArm) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Land_RightArm) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Swm_Attach_RightArm2_Land"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Land_RightArm) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightArm, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightArm, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Damage_Target(1.5f, 0, 0); c.Coll_EnableAllDefensive(false); if (bSwarmOneTimeHUDHack && c.IsMap("M01_Nightmare")) { c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_IMS_REMOVE_SWARM"), 4.75f); bSwarmOneTimeHUDHack = false; }) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightArm, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_ATT_Suckle_RightArm, 0, 2, false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightArm, char_script_Swarm, TFrameRangeCondition condition(0, 150, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightArm, char_script_Swarm, TFrameRangeCondition condition(151, 151, 0), c.Damage_Target(1.5f, 0, 0); c.FX_ScreenShake(0, 0.05f, 1.5f, 10.0f, 0.1f); c.FX_SpawnTransient(c.fxSWARMATTACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMATTACH")); c.FX_AttachBone(c.fxSWARMATTACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMATTACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightArm, char_script_Swarm, TFrameRangeCondition condition(152, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Land_RightArm, char_script_Swarm) if (!c.Swarm_AmIAttached()) c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Land_RightArm) SCRIPT_SEQUENCE(seq_Swarm_ATT_Suckle_RightArm, char_script_Swarm, "Swarm_ATT_Suckle_RightArm", sq_idx_Swarm_ATT_Suckle_RightArm) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Suckle_RightArm) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_looped); m_animName = "Swm_Attach_RightArm2_SuckIdle"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Suckle_RightArm) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_RightArm, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_RightArm, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Coll_EnableAllDefensive(false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_RightArm, char_script_Swarm, TFrameRangeCondition condition(0, 0, 0), c.FX_SpawnTransient(c.fxSWARMSUCK, TIDStringLiteral("IDS_FX_BLOOD_SWARMSUCK")); c.FX_AttachBone(c.fxSWARMSUCK, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMSUCK, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_RightArm, char_script_Swarm, TFrameRangeCondition condition(1, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Suckle_RightArm, char_script_Swarm) c.Target_SetTarget(c.stalkTarget); if (!c.Target_IsSqCat(TBitField<96>(_sqcat_grab, _sqcat_grabreact), 0)) { c.Damage_Target(0.08f, 0, 0); } if (!c.Swarm_AmIAttached()) { c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); } SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Suckle_RightArm) short sq_idx_Swarm_ATT_Land_LeftArm; short sq_idx_Swarm_ATT_Suckle_LeftArm; // FUNCTION: SHH 0x109cbf00 // FUNCTION: SHH 0x109cbf50 // FUNCTION: SHH 0x109cbf80 // FUNCTION: SHH 0x109cc0e0 // FUNCTION: SHH 0x109cc100 // FUNCTION: SHH 0x109cc1e0 // FUNCTION: SHH 0x109cc210 // FUNCTION: SHH 0x109cc230 // FUNCTION: SHH 0x109cc350 // FUNCTION: SHH 0x109cc370 // FUNCTION: SHH 0x109cc3c0 // FUNCTION: SHH 0x109cc410 // FUNCTION: SHH 0x109cc440 // FUNCTION: SHH 0x109cc520 // FUNCTION: SHH 0x109cc540 // FUNCTION: SHH 0x109cc560 // FUNCTION: SHH 0x109cc640 // FUNCTION: SHH 0x109cc660 // FUNCTION: SHH360 0x82d2b000 // FUNCTION: SHH360 0x82d28a28 // FUNCTION: SHH360 0x82d28a48 // FUNCTION: SHH360 0x82d26080 // FUNCTION: SHH360 0x82d26088 // FUNCTION: SHH360 0x82d26148 // FUNCTION: SHH360 0x82d26168 // FUNCTION: SHH360 0x82d26170 // FUNCTION: SHH360 0x82d26258 // FUNCTION: SHH360 0x82d26260 // FUNCTION: SHH360 0x82d2b0b8 // FUNCTION: SHH360 0x82d28ba0 // FUNCTION: SHH360 0x82d28bc8 // FUNCTION: SHH360 0x82d262c0 // FUNCTION: SHH360 0x82d262c8 // FUNCTION: SHH360 0x82d262d8 // FUNCTION: SHH360 0x82d26378 // FUNCTION: SHH360 0x82d2a570 // FUNCTION: SHH360 0x82d2b068 // FUNCTION: SHH360 0x82d2b120
SCRIPT_SEQUENCE(seq_Swarm_ATT_Land_LeftArm, char_script_Swarm, "Swarm_ATT_Land_LeftArm", sq_idx_Swarm_ATT_Land_LeftArm) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Land_LeftArm) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Swm_Attach_LeftArm_Land"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Land_LeftArm) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftArm, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftArm, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Damage_Target(1.5f, 0, 0); c.Coll_EnableAllDefensive(false); if (bSwarmOneTimeHUDHack && c.IsMap("M01_Nightmare")) { c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_IMS_REMOVE_SWARM"), 4.75f); bSwarmOneTimeHUDHack = false; }) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftArm, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_ATT_Suckle_LeftArm, 0, 2, false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftArm, char_script_Swarm, TFrameRangeCondition condition(0, 150, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftArm, char_script_Swarm, TFrameRangeCondition condition(151, 151, 0), c.Damage_Target(1.5f, 0, 0); c.FX_ScreenShake(0, 0.05f, 1.5f, 10.0f, 0.1f); c.FX_SpawnTransient(c.fxSWARMATTACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMATTACH")); c.FX_AttachBone(c.fxSWARMATTACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMATTACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftArm, char_script_Swarm, TFrameRangeCondition condition(152, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Land_LeftArm, char_script_Swarm) if (!c.Swarm_AmIAttached()) c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Land_LeftArm) SCRIPT_SEQUENCE(seq_Swarm_ATT_Suckle_LeftArm, char_script_Swarm, "Swarm_ATT_Suckle_LeftArm", sq_idx_Swarm_ATT_Suckle_LeftArm) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Suckle_LeftArm) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_looped); m_animName = "Swm_Attach_LeftArm_SuckIdle"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Suckle_LeftArm) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_LeftArm, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_LeftArm, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Coll_EnableAllDefensive(false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_LeftArm, char_script_Swarm, TFrameRangeCondition condition(0, 0, 0), c.FX_SpawnTransient(c.fxSWARMSUCK, TIDStringLiteral("IDS_FX_BLOOD_SWARMSUCK")); c.FX_AttachBone(c.fxSWARMSUCK, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMSUCK, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_LeftArm, char_script_Swarm, TFrameRangeCondition condition(1, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Suckle_LeftArm, char_script_Swarm) c.Target_SetTarget(c.stalkTarget); if (!c.Target_IsSqCat(TBitField<96>(_sqcat_grab, _sqcat_grabreact), 0)) { c.Damage_Target(0.08f, 0, 0); } if (!c.Swarm_AmIAttached()) { c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); } SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Suckle_LeftArm) short sq_idx_Swarm_ATT_Land_RightLeg; short sq_idx_Swarm_ATT_Suckle_RightLeg; // FUNCTION: SHH 0x109cc710 // FUNCTION: SHH 0x109cc760 // FUNCTION: SHH 0x109cc790 // FUNCTION: SHH 0x109cc8f0 // FUNCTION: SHH 0x109cc910 // FUNCTION: SHH 0x109cc9f0 // FUNCTION: SHH 0x109cca20 // FUNCTION: SHH 0x109cca40 // FUNCTION: SHH 0x109ccb60 // FUNCTION: SHH 0x109ccb80 // FUNCTION: SHH 0x109ccbd0 // FUNCTION: SHH 0x109ccc20 // FUNCTION: SHH 0x109ccc50 // FUNCTION: SHH 0x109ccd30 // FUNCTION: SHH 0x109ccd50 // FUNCTION: SHH 0x109ccd70 // FUNCTION: SHH 0x109cce50 // FUNCTION: SHH 0x109cce70 // FUNCTION: SHH360 0x82d2b170 // FUNCTION: SHH360 0x82d28cb8 // FUNCTION: SHH360 0x82d28cd8 // FUNCTION: SHH360 0x82d26380 // FUNCTION: SHH360 0x82d26388 // FUNCTION: SHH360 0x82d26448 // FUNCTION: SHH360 0x82d26468 // FUNCTION: SHH360 0x82d26470 // FUNCTION: SHH360 0x82d26558 // FUNCTION: SHH360 0x82d26560 // FUNCTION: SHH360 0x82d2b228 // FUNCTION: SHH360 0x82d28e30 // FUNCTION: SHH360 0x82d28e58 // FUNCTION: SHH360 0x82d265c0 // FUNCTION: SHH360 0x82d265c8 // FUNCTION: SHH360 0x82d265d8 // FUNCTION: SHH360 0x82d26678 // FUNCTION: SHH360 0x82d2a630 // FUNCTION: SHH360 0x82d2b1d8 // FUNCTION: SHH360 0x82d2b290
SCRIPT_SEQUENCE(seq_Swarm_ATT_Land_RightLeg, char_script_Swarm, "Swarm_ATT_Land_RightLeg", sq_idx_Swarm_ATT_Land_RightLeg) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Land_RightLeg) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Swm_Attach_RightLeg_Land"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Land_RightLeg) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightLeg, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightLeg, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Damage_Target(1.5f, 0, 0); c.Coll_EnableAllDefensive(false); if (bSwarmOneTimeHUDHack && c.IsMap("M01_Nightmare")) { c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_IMS_REMOVE_SWARM"), 4.75f); bSwarmOneTimeHUDHack = false; }) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightLeg, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_ATT_Suckle_RightLeg, 0, 2, false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightLeg, char_script_Swarm, TFrameRangeCondition condition(0, 150, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightLeg, char_script_Swarm, TFrameRangeCondition condition(151, 151, 0), c.Damage_Target(1.5f, 0, 0); c.FX_ScreenShake(0, 0.05f, 1.5f, 10.0f, 0.1f); c.FX_SpawnTransient(c.fxSWARMATTACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMATTACH")); c.FX_AttachBone(c.fxSWARMATTACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMATTACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightLeg, char_script_Swarm, TFrameRangeCondition condition(152, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Land_RightLeg, char_script_Swarm) if (!c.Swarm_AmIAttached()) c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Land_RightLeg) SCRIPT_SEQUENCE(seq_Swarm_ATT_Suckle_RightLeg, char_script_Swarm, "Swarm_ATT_Suckle_RightLeg", sq_idx_Swarm_ATT_Suckle_RightLeg) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Suckle_RightLeg) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_looped); m_animName = "Swm_Attach_RightLeg_SuckIdle"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Suckle_RightLeg) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_RightLeg, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_RightLeg, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Coll_EnableAllDefensive(false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_RightLeg, char_script_Swarm, TFrameRangeCondition condition(0, 0, 0), c.FX_SpawnTransient(c.fxSWARMSUCK, TIDStringLiteral("IDS_FX_BLOOD_SWARMSUCK")); c.FX_AttachBone(c.fxSWARMSUCK, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMSUCK, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_RightLeg, char_script_Swarm, TFrameRangeCondition condition(1, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Suckle_RightLeg, char_script_Swarm) c.Target_SetTarget(c.stalkTarget); if (!c.Target_IsSqCat(TBitField<96>(_sqcat_grab, _sqcat_grabreact), 0)) { c.Damage_Target(0.08f, 0, 0); } if (!c.Swarm_AmIAttached()) { c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); } SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Suckle_RightLeg) short sq_idx_Swarm_ATT_Land_LeftLeg; short sq_idx_Swarm_ATT_Suckle_LeftLeg; // FUNCTION: SHH 0x109ccf20 // FUNCTION: SHH 0x109ccf70 // FUNCTION: SHH 0x109ccfa0 // FUNCTION: SHH 0x109cd100 // FUNCTION: SHH 0x109cd120 // FUNCTION: SHH 0x109cd200 // FUNCTION: SHH 0x109cd230 // FUNCTION: SHH 0x109cd250 // FUNCTION: SHH 0x109cd370 // FUNCTION: SHH 0x109cd390 // FUNCTION: SHH 0x109cd3e0 // FUNCTION: SHH 0x109cd430 // FUNCTION: SHH 0x109cd460 // FUNCTION: SHH 0x109cd540 // FUNCTION: SHH 0x109cd560 // FUNCTION: SHH 0x109cd580 // FUNCTION: SHH 0x109cd660 // FUNCTION: SHH 0x109cd680 // FUNCTION: SHH360 0x82d2b2e0 // FUNCTION: SHH360 0x82d28f48 // FUNCTION: SHH360 0x82d28f68 // FUNCTION: SHH360 0x82d26680 // FUNCTION: SHH360 0x82d26688 // FUNCTION: SHH360 0x82d26748 // FUNCTION: SHH360 0x82d26768 // FUNCTION: SHH360 0x82d26770 // FUNCTION: SHH360 0x82d26858 // FUNCTION: SHH360 0x82d26860 // FUNCTION: SHH360 0x82d2b398 // FUNCTION: SHH360 0x82d290c0 // FUNCTION: SHH360 0x82d290e8 // FUNCTION: SHH360 0x82d268c0 // FUNCTION: SHH360 0x82d268c8 // FUNCTION: SHH360 0x82d268d8 // FUNCTION: SHH360 0x82d26978 // FUNCTION: SHH360 0x82d2a6f0 // FUNCTION: SHH360 0x82d2b348 // FUNCTION: SHH360 0x82d2b400
SCRIPT_SEQUENCE(seq_Swarm_ATT_Land_LeftLeg, char_script_Swarm, "Swarm_ATT_Land_LeftLeg", sq_idx_Swarm_ATT_Land_LeftLeg) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Land_LeftLeg) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Swm_Attach_LeftLeg_Land"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Land_LeftLeg) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftLeg, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftLeg, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Damage_Target(1.5f, 0, 0); c.Coll_EnableAllDefensive(false); if (bSwarmOneTimeHUDHack && c.IsMap("M01_Nightmare")) { c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_IMS_REMOVE_SWARM"), 4.75f); bSwarmOneTimeHUDHack = false; }) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftLeg, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_ATT_Suckle_LeftLeg, 0, 2, false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftLeg, char_script_Swarm, TFrameRangeCondition condition(0, 150, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftLeg, char_script_Swarm, TFrameRangeCondition condition(151, 151, 0), c.Damage_Target(1.5f, 0, 0); c.FX_ScreenShake(0, 0.05f, 1.5f, 10.0f, 0.1f); c.FX_SpawnTransient(c.fxSWARMATTACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMATTACH")); c.FX_AttachBone(c.fxSWARMATTACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMATTACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftLeg, char_script_Swarm, TFrameRangeCondition condition(152, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Land_LeftLeg, char_script_Swarm) if (!c.Swarm_AmIAttached()) c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Land_LeftLeg) SCRIPT_SEQUENCE(seq_Swarm_ATT_Suckle_LeftLeg, char_script_Swarm, "Swarm_ATT_Suckle_LeftLeg", sq_idx_Swarm_ATT_Suckle_LeftLeg) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Suckle_LeftLeg) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_looped); m_animName = "Swm_Attach_LeftLeg_SuckIdle"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Suckle_LeftLeg) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_LeftLeg, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_LeftLeg, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Coll_EnableAllDefensive(false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_LeftLeg, char_script_Swarm, TFrameRangeCondition condition(0, 0, 0), c.FX_SpawnTransient(c.fxSWARMSUCK, TIDStringLiteral("IDS_FX_BLOOD_SWARMSUCK")); c.FX_AttachBone(c.fxSWARMSUCK, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMSUCK, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_LeftLeg, char_script_Swarm, TFrameRangeCondition condition(1, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Suckle_LeftLeg, char_script_Swarm) c.Target_SetTarget(c.stalkTarget); if (!c.Target_IsSqCat(TBitField<96>(_sqcat_grab, _sqcat_grabreact), 0)) { c.Damage_Target(0.08f, 0, 0); } if (!c.Swarm_AmIAttached()) { c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); } SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Suckle_LeftLeg) short sq_idx_Swarm_ATT_Land_RightLeg2; short sq_idx_Swarm_ATT_Suckle_RightLeg2; // FUNCTION: SHH 0x109cd730 // FUNCTION: SHH 0x109cd780 // FUNCTION: SHH 0x109cd7b0 // FUNCTION: SHH 0x109cd910 // FUNCTION: SHH 0x109cd930 // FUNCTION: SHH 0x109cda10 // FUNCTION: SHH 0x109cda40 // FUNCTION: SHH 0x109cda60 // FUNCTION: SHH 0x109cdb80 // FUNCTION: SHH 0x109cdba0 // FUNCTION: SHH 0x109cdbf0 // FUNCTION: SHH 0x109cdc40 // FUNCTION: SHH 0x109cdc70 // FUNCTION: SHH 0x109cdd50 // FUNCTION: SHH 0x109cdd70 // FUNCTION: SHH 0x109cdd90 // FUNCTION: SHH 0x109cde70 // FUNCTION: SHH 0x109cde90 // FUNCTION: SHH360 0x82d2b450 // FUNCTION: SHH360 0x82d291d8 // FUNCTION: SHH360 0x82d291f8 // FUNCTION: SHH360 0x82d26980 // FUNCTION: SHH360 0x82d26988 // FUNCTION: SHH360 0x82d26a48 // FUNCTION: SHH360 0x82d26a68 // FUNCTION: SHH360 0x82d26a70 // FUNCTION: SHH360 0x82d26b58 // FUNCTION: SHH360 0x82d26b60 // FUNCTION: SHH360 0x82d2b508 // FUNCTION: SHH360 0x82d29350 // FUNCTION: SHH360 0x82d29378 // FUNCTION: SHH360 0x82d26bc0 // FUNCTION: SHH360 0x82d26bc8 // FUNCTION: SHH360 0x82d26bd8 // FUNCTION: SHH360 0x82d26c78 // FUNCTION: SHH360 0x82d2a7b0 // FUNCTION: SHH360 0x82d2b4b8 // FUNCTION: SHH360 0x82d2b570
SCRIPT_SEQUENCE(seq_Swarm_ATT_Land_RightLeg2, char_script_Swarm, "Swarm_ATT_Land_RightLeg2", sq_idx_Swarm_ATT_Land_RightLeg2) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Land_RightLeg2) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Swm_Attach_RightLeg2_Land"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Land_RightLeg2) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightLeg2, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightLeg2, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Damage_Target(1.5f, 0, 0); c.Coll_EnableAllDefensive(false); if (bSwarmOneTimeHUDHack && c.IsMap("M01_Nightmare")) { c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_IMS_REMOVE_SWARM"), 4.75f); bSwarmOneTimeHUDHack = false; }) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightLeg2, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_ATT_Suckle_RightLeg2, 0, 2, false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightLeg2, char_script_Swarm, TFrameRangeCondition condition(0, 150, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightLeg2, char_script_Swarm, TFrameRangeCondition condition(151, 151, 0), c.Damage_Target(1.5f, 0, 0); c.FX_ScreenShake(0, 0.05f, 1.5f, 10.0f, 0.1f); c.FX_SpawnTransient(c.fxSWARMATTACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMATTACH")); c.FX_AttachBone(c.fxSWARMATTACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMATTACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_RightLeg2, char_script_Swarm, TFrameRangeCondition condition(152, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Land_RightLeg2, char_script_Swarm) if (!c.Swarm_AmIAttached()) c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Land_RightLeg2) SCRIPT_SEQUENCE(seq_Swarm_ATT_Suckle_RightLeg2, char_script_Swarm, "Swarm_ATT_Suckle_RightLeg2", sq_idx_Swarm_ATT_Suckle_RightLeg2) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Suckle_RightLeg2) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_looped); m_animName = "Swm_Attach_RightLeg2_SuckIdle"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Suckle_RightLeg2) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_RightLeg2, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_RightLeg2, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Coll_EnableAllDefensive(false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_RightLeg2, char_script_Swarm, TFrameRangeCondition condition(0, 0, 0), c.FX_SpawnTransient(c.fxSWARMSUCK, TIDStringLiteral("IDS_FX_BLOOD_SWARMSUCK")); c.FX_AttachBone(c.fxSWARMSUCK, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMSUCK, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_RightLeg2, char_script_Swarm, TFrameRangeCondition condition(1, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Suckle_RightLeg2, char_script_Swarm) c.Target_SetTarget(c.stalkTarget); if (!c.Target_IsSqCat(TBitField<96>(_sqcat_grab, _sqcat_grabreact), 0)) { c.Damage_Target(0.08f, 0, 0); } if (!c.Swarm_AmIAttached()) { c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); } SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Suckle_RightLeg2) short sq_idx_Swarm_ATT_Land_LeftLeg2; short sq_idx_Swarm_ATT_Suckle_LeftLeg2; // FUNCTION: SHH 0x109cdf40 // FUNCTION: SHH 0x109cdf90 // FUNCTION: SHH 0x109cdfc0 // FUNCTION: SHH 0x109ce120 // FUNCTION: SHH 0x109ce140 // FUNCTION: SHH 0x109ce220 // FUNCTION: SHH 0x109ce250 // FUNCTION: SHH 0x109ce270 // FUNCTION: SHH 0x109ce390 // FUNCTION: SHH 0x109ce3b0 // FUNCTION: SHH 0x109ce400 // FUNCTION: SHH 0x109ce450 // FUNCTION: SHH 0x109ce480 // FUNCTION: SHH 0x109ce560 // FUNCTION: SHH 0x109ce580 // FUNCTION: SHH 0x109ce5a0 // FUNCTION: SHH 0x109ce680 // FUNCTION: SHH 0x109ce6a0 // FUNCTION: SHH360 0x82d2b5c0 // FUNCTION: SHH360 0x82d29468 // FUNCTION: SHH360 0x82d29488 // FUNCTION: SHH360 0x82d26c80 // FUNCTION: SHH360 0x82d26c88 // FUNCTION: SHH360 0x82d26d48 // FUNCTION: SHH360 0x82d26d68 // FUNCTION: SHH360 0x82d26d70 // FUNCTION: SHH360 0x82d26e58 // FUNCTION: SHH360 0x82d26e60 // FUNCTION: SHH360 0x82d2b678 // FUNCTION: SHH360 0x82d295e0 // FUNCTION: SHH360 0x82d29608 // FUNCTION: SHH360 0x82d26ec0 // FUNCTION: SHH360 0x82d26ec8 // FUNCTION: SHH360 0x82d26ed8 // FUNCTION: SHH360 0x82d26f78 // FUNCTION: SHH360 0x82d2a870 // FUNCTION: SHH360 0x82d2b628 // FUNCTION: SHH360 0x82d2b6e0
SCRIPT_SEQUENCE(seq_Swarm_ATT_Land_LeftLeg2, char_script_Swarm, "Swarm_ATT_Land_LeftLeg2", sq_idx_Swarm_ATT_Land_LeftLeg2) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Land_LeftLeg2) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Swm_Attach_LeftLeg2_Land"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Land_LeftLeg2) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftLeg2, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftLeg2, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Damage_Target(1.5f, 0, 0); c.Coll_EnableAllDefensive(false); if (bSwarmOneTimeHUDHack && c.IsMap("M01_Nightmare")) { c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_IMS_REMOVE_SWARM"), 4.75f); bSwarmOneTimeHUDHack = false; }) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftLeg2, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_ATT_Suckle_LeftLeg2, 0, 2, false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftLeg2, char_script_Swarm, TFrameRangeCondition condition(0, 150, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftLeg2, char_script_Swarm, TFrameRangeCondition condition(151, 151, 0), c.Damage_Target(1.5f, 0, 0); c.FX_ScreenShake(0, 0.05f, 1.5f, 10.0f, 0.1f); c.FX_SpawnTransient(c.fxSWARMATTACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMATTACH")); c.FX_AttachBone(c.fxSWARMATTACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMATTACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Land_LeftLeg2, char_script_Swarm, TFrameRangeCondition condition(152, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Land_LeftLeg2, char_script_Swarm) if (!c.Swarm_AmIAttached()) c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Land_LeftLeg2) SCRIPT_SEQUENCE(seq_Swarm_ATT_Suckle_LeftLeg2, char_script_Swarm, "Swarm_ATT_Suckle_LeftLeg2", sq_idx_Swarm_ATT_Suckle_LeftLeg2) SCRIPT_SEQUENCE_INIT(seq_Swarm_ATT_Suckle_LeftLeg2) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_looped); m_animName = "Swm_Attach_LeftLeg2_SuckIdle"; SCRIPT_SEQUENCE_EVENTS(seq_Swarm_ATT_Suckle_LeftLeg2) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_LeftLeg2, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_LeftLeg2, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Coll_EnableAllDefensive(false);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_LeftLeg2, char_script_Swarm, TFrameRangeCondition condition(0, 0, 0), c.FX_SpawnTransient(c.fxSWARMSUCK, TIDStringLiteral("IDS_FX_BLOOD_SWARMSUCK")); c.FX_AttachBone(c.fxSWARMSUCK, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMSUCK, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_Swarm_ATT_Suckle_LeftLeg2, char_script_Swarm, TFrameRangeCondition condition(1, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Swarm_ATT_Suckle_LeftLeg2, char_script_Swarm) c.Target_SetTarget(c.stalkTarget); if (!c.Target_IsSqCat(TBitField<96>(_sqcat_grab, _sqcat_grabreact), 0)) { c.Damage_Target(0.08f, 0, 0); } if (!c.Swarm_AmIAttached()) { c.Blend(sq_idx_Swarm_Grapple_Failed, 0, 8, false); } SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_ATT_Suckle_LeftLeg2) // FUNCTION: SHH 0x109ce750 // FUNCTION: SHH 0x109ce7a0 // FUNCTION: SHH 0x109ce7d0 // FUNCTION: SHH 0x109ce930 // FUNCTION: SHH 0x109ce950 // FUNCTION: SHH 0x109cea30 // FUNCTION: SHH 0x109cea60 // FUNCTION: SHH 0x109cea80 // FUNCTION: SHH 0x109ceba0 // FUNCTION: SHH 0x109cebc0 // FUNCTION: SHH 0x109cec10 // FUNCTION: SHH 0x109cec60 // FUNCTION: SHH 0x109cec90 // FUNCTION: SHH 0x109ced70 // FUNCTION: SHH 0x109ced90 // FUNCTION: SHH 0x109cedb0 // FUNCTION: SHH 0x109cee90 // FUNCTION: SHH 0x109ceeb0 // FUNCTION: SHH360 0x82d2b730 // FUNCTION: SHH360 0x82d296f8 // FUNCTION: SHH360 0x82d29718 // FUNCTION: SHH360 0x82d26f80 // FUNCTION: SHH360 0x82d26f88 // FUNCTION: SHH360 0x82d27048 // FUNCTION: SHH360 0x82d27068 // FUNCTION: SHH360 0x82d27070 // FUNCTION: SHH360 0x82d27158 // FUNCTION: SHH360 0x82d27160 // FUNCTION: SHH360 0x82d2b7e8 // FUNCTION: SHH360 0x82d29870 // FUNCTION: SHH360 0x82d29898 // FUNCTION: SHH360 0x82d271c0 // FUNCTION: SHH360 0x82d271c8 // FUNCTION: SHH360 0x82d271d8 // FUNCTION: SHH360 0x82d27278 // FUNCTION: SHH360 0x82d2a930 // FUNCTION: SHH360 0x82d2b798 // FUNCTION: SHH360 0x82d2b850




























short sq_idx_GR_Swarm_Remove_Head;
SCRIPT_SEQUENCE(seq_GR_Swarm_Remove_Head, char_script_Swarm, "GR_Swarm_Remove_Head", sq_idx_GR_Swarm_Remove_Head) SCRIPT_SEQUENCE_INIT(seq_GR_Swarm_Remove_Head) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grabreact); m_animName = "GR_Grapple_BugRemove_Face2"; SCRIPT_SEQUENCE_EVENTS(seq_GR_Swarm_Remove_Head) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_Head, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_Head, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_Head, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.SetStickToGround(true);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_Head, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.nSwarmTargetableStatus = 1; c.FX_SpawnTransient(c.fxSWARMIMPACT, TIDStringLiteral("IDS_FX_DUST_SWARMIMPACT")); c.FX_AttachBone(c.fxSWARMIMPACT, TIDStringLiteral("bind_spine"), false, 0); c.FX_SendEvent(c.fxSWARMIMPACT, PEM_TRIGGER); c.Grapple_Release(); c.Blend(sq_idx_Swarm_Stunned_OnBack, 0, 8, false);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_Head, char_script_Swarm, TFrameRangeCondition condition(0, 109, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_Head, char_script_Swarm, TFrameRangeCondition condition(110, 110, 0), c.Phys_RestoreCollisions(); c.FX_SpawnTransient(c.fxSWARMDETACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMDETACH")); c.FX_AttachBone(c.fxSWARMDETACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMDETACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_Head, char_script_Swarm, TFrameRangeCondition condition(111, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GR_Swarm_Remove_Head, char_script_Swarm) SCRIPT_SEQUENCE_INSTANCE(seq_GR_Swarm_Remove_Head) short sq_idx_GR_Swarm_Remove_RightArm; // FUNCTION: SHH 0x109cef60 // FUNCTION: SHH 0x109cefb0 // FUNCTION: SHH 0x109cefe0 // FUNCTION: SHH 0x109cf160 // FUNCTION: SHH 0x109cf180 // FUNCTION: SHH 0x109cf1a0 // FUNCTION: SHH 0x109cf1d0 // FUNCTION: SHH 0x109cf2e0 // FUNCTION: SHH 0x109cf300 // FUNCTION: SHH 0x109cf3e0 // FUNCTION: SHH 0x109cf400 // FUNCTION: SHH360 0x82d2b8a0 // FUNCTION: SHH360 0x82d29988 // FUNCTION: SHH360 0x82d299b0 // FUNCTION: SHH360 0x82d27280 // FUNCTION: SHH360 0x82d27288 // FUNCTION: SHH360 0x82d27290 // FUNCTION: SHH360 0x82d272d8 // FUNCTION: SHH360 0x82d273a0 // FUNCTION: SHH360 0x82d273a8 // FUNCTION: SHH360 0x82d27450 // FUNCTION: SHH360 0x82d27458 // FUNCTION: SHH360 0x82d2b908
SCRIPT_SEQUENCE(seq_GR_Swarm_Remove_RightArm, char_script_Swarm, "GR_Swarm_Remove_RightArm", sq_idx_GR_Swarm_Remove_RightArm) SCRIPT_SEQUENCE_INIT(seq_GR_Swarm_Remove_RightArm) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grabreact); m_animName = "Gr_Grapple_BugRemove_RightArm_MoCp"; SCRIPT_SEQUENCE_EVENTS(seq_GR_Swarm_Remove_RightArm) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightArm, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightArm, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightArm, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.SetStickToGround(true);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightArm, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.nSwarmTargetableStatus = 1; c.FX_SpawnTransient(c.fxSWARMIMPACT, TIDStringLiteral("IDS_FX_DUST_SWARMIMPACT")); c.FX_AttachBone(c.fxSWARMIMPACT, TIDStringLiteral("bind_spine"), false, 0); c.FX_SendEvent(c.fxSWARMIMPACT, PEM_TRIGGER); c.Grapple_Release(); c.Blend(sq_idx_Swarm_Stunned_OnBack, 0, 8, false);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightArm, char_script_Swarm, TFrameRangeCondition condition(0, 79, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightArm, char_script_Swarm, TFrameRangeCondition condition(80, 80, 0), c.Phys_RestoreCollisions(); c.FX_SpawnTransient(c.fxSWARMDETACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMDETACH")); c.FX_AttachBone(c.fxSWARMDETACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMDETACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightArm, char_script_Swarm, TFrameRangeCondition condition(81, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GR_Swarm_Remove_RightArm, char_script_Swarm) SCRIPT_SEQUENCE_INSTANCE(seq_GR_Swarm_Remove_RightArm) short sq_idx_GR_Swarm_Remove_LeftArm; // FUNCTION: SHH 0x109cf430 // FUNCTION: SHH 0x109cf480 // FUNCTION: SHH 0x109cf4b0 // FUNCTION: SHH 0x109cf630 // FUNCTION: SHH 0x109cf650 // FUNCTION: SHH 0x109cf670 // FUNCTION: SHH 0x109cf6a0 // FUNCTION: SHH 0x109cf7b0 // FUNCTION: SHH 0x109cf7d0 // FUNCTION: SHH 0x109cf8b0 // FUNCTION: SHH 0x109cf8d0 // FUNCTION: SHH360 0x82d2b958 // FUNCTION: SHH360 0x82d29b20 // FUNCTION: SHH360 0x82d29b48 // FUNCTION: SHH360 0x82d27460 // FUNCTION: SHH360 0x82d27468 // FUNCTION: SHH360 0x82d27470 // FUNCTION: SHH360 0x82d274b8 // FUNCTION: SHH360 0x82d27580 // FUNCTION: SHH360 0x82d27588 // FUNCTION: SHH360 0x82d27630 // FUNCTION: SHH360 0x82d27638 // FUNCTION: SHH360 0x82d2b9c0
SCRIPT_SEQUENCE(seq_GR_Swarm_Remove_LeftArm, char_script_Swarm, "GR_Swarm_Remove_LeftArm", sq_idx_GR_Swarm_Remove_LeftArm) SCRIPT_SEQUENCE_INIT(seq_GR_Swarm_Remove_LeftArm) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grabreact); m_animName = "GR_Grapple_BugRemove_LeftArm"; SCRIPT_SEQUENCE_EVENTS(seq_GR_Swarm_Remove_LeftArm) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftArm, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftArm, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftArm, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.SetStickToGround(true);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftArm, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.nSwarmTargetableStatus = 1; c.FX_SpawnTransient(c.fxSWARMIMPACT, TIDStringLiteral("IDS_FX_DUST_SWARMIMPACT")); c.FX_AttachBone(c.fxSWARMIMPACT, TIDStringLiteral("bind_spine"), false, 0); c.FX_SendEvent(c.fxSWARMIMPACT, PEM_TRIGGER); c.Grapple_Release(); c.Blend(sq_idx_Swarm_Stunned_OnBack, 0, 8, false);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftArm, char_script_Swarm, TFrameRangeCondition condition(0, 115, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftArm, char_script_Swarm, TFrameRangeCondition condition(116, 116, 0), c.Phys_RestoreCollisions(); c.FX_SpawnTransient(c.fxSWARMDETACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMDETACH")); c.FX_AttachBone(c.fxSWARMDETACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMDETACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftArm, char_script_Swarm, TFrameRangeCondition condition(117, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GR_Swarm_Remove_LeftArm, char_script_Swarm) SCRIPT_SEQUENCE_INSTANCE(seq_GR_Swarm_Remove_LeftArm) short sq_idx_GR_Swarm_Remove_RightLeg; // FUNCTION: SHH 0x109cf900 // FUNCTION: SHH 0x109cf950 // FUNCTION: SHH 0x109cf980 // FUNCTION: SHH 0x109cfb00 // FUNCTION: SHH 0x109cfb20 // FUNCTION: SHH 0x109cfb40 // FUNCTION: SHH 0x109cfb70 // FUNCTION: SHH 0x109cfc80 // FUNCTION: SHH 0x109cfca0 // FUNCTION: SHH 0x109cfd80 // FUNCTION: SHH 0x109cfda0 // FUNCTION: SHH360 0x82d2ba10 // FUNCTION: SHH360 0x82d29cb8 // FUNCTION: SHH360 0x82d29ce0 // FUNCTION: SHH360 0x82d27640 // FUNCTION: SHH360 0x82d27648 // FUNCTION: SHH360 0x82d27650 // FUNCTION: SHH360 0x82d27698 // FUNCTION: SHH360 0x82d27760 // FUNCTION: SHH360 0x82d27768 // FUNCTION: SHH360 0x82d27810 // FUNCTION: SHH360 0x82d27818 // FUNCTION: SHH360 0x82d2ba78
SCRIPT_SEQUENCE(seq_GR_Swarm_Remove_RightLeg, char_script_Swarm, "GR_Swarm_Remove_RightLeg", sq_idx_GR_Swarm_Remove_RightLeg) SCRIPT_SEQUENCE_INIT(seq_GR_Swarm_Remove_RightLeg) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grabreact); m_animName = "GR_Grapple_BugRemove_RightLeg"; SCRIPT_SEQUENCE_EVENTS(seq_GR_Swarm_Remove_RightLeg) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.SetStickToGround(true);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.nSwarmTargetableStatus = 1; c.FX_SpawnTransient(c.fxSWARMIMPACT, TIDStringLiteral("IDS_FX_DUST_SWARMIMPACT")); c.FX_AttachBone(c.fxSWARMIMPACT, TIDStringLiteral("bind_spine"), false, 0); c.FX_SendEvent(c.fxSWARMIMPACT, PEM_TRIGGER); c.Grapple_Release(); c.Blend(sq_idx_Swarm_Stunned_OnBack, 0, 8, false);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg, char_script_Swarm, TFrameRangeCondition condition(0, 119, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg, char_script_Swarm, TFrameRangeCondition condition(120, 120, 0), c.Phys_RestoreCollisions(); c.FX_SpawnTransient(c.fxSWARMDETACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMDETACH")); c.FX_AttachBone(c.fxSWARMDETACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMDETACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg, char_script_Swarm, TFrameRangeCondition condition(121, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GR_Swarm_Remove_RightLeg, char_script_Swarm) SCRIPT_SEQUENCE_INSTANCE(seq_GR_Swarm_Remove_RightLeg) short sq_idx_GR_Swarm_Remove_LeftLeg; // FUNCTION: SHH 0x109cfdd0 // FUNCTION: SHH 0x109cfe20 // FUNCTION: SHH 0x109cfe50 // FUNCTION: SHH 0x109cffd0 // FUNCTION: SHH 0x109cfff0 // FUNCTION: SHH 0x109d0010 // FUNCTION: SHH 0x109d0040 // FUNCTION: SHH 0x109d0150 // FUNCTION: SHH 0x109d0170 // FUNCTION: SHH 0x109d0250 // FUNCTION: SHH 0x109d0270 // FUNCTION: SHH360 0x82d2bac8 // FUNCTION: SHH360 0x82d29e50 // FUNCTION: SHH360 0x82d29e78 // FUNCTION: SHH360 0x82d27820 // FUNCTION: SHH360 0x82d27828 // FUNCTION: SHH360 0x82d27830 // FUNCTION: SHH360 0x82d27878 // FUNCTION: SHH360 0x82d27940 // FUNCTION: SHH360 0x82d27948 // FUNCTION: SHH360 0x82d279f0 // FUNCTION: SHH360 0x82d279f8 // FUNCTION: SHH360 0x82d2bb30
SCRIPT_SEQUENCE(seq_GR_Swarm_Remove_LeftLeg, char_script_Swarm, "GR_Swarm_Remove_LeftLeg", sq_idx_GR_Swarm_Remove_LeftLeg) SCRIPT_SEQUENCE_INIT(seq_GR_Swarm_Remove_LeftLeg) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grabreact); m_animName = "GR_Grapple_BugRemove_LeftLeg"; SCRIPT_SEQUENCE_EVENTS(seq_GR_Swarm_Remove_LeftLeg) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.SetStickToGround(true);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.nSwarmTargetableStatus = 1; c.FX_SpawnTransient(c.fxSWARMIMPACT, TIDStringLiteral("IDS_FX_DUST_SWARMIMPACT")); c.FX_AttachBone(c.fxSWARMIMPACT, TIDStringLiteral("bind_spine"), false, 0); c.FX_SendEvent(c.fxSWARMIMPACT, PEM_TRIGGER); c.Grapple_Release(); c.Blend(sq_idx_Swarm_Stunned_OnBack, 0, 8, false);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg, char_script_Swarm, TFrameRangeCondition condition(0, 104, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg, char_script_Swarm, TFrameRangeCondition condition(105, 105, 0), c.Phys_RestoreCollisions(); c.FX_SpawnTransient(c.fxSWARMDETACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMDETACH")); c.FX_AttachBone(c.fxSWARMDETACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMDETACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg, char_script_Swarm, TFrameRangeCondition condition(106, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GR_Swarm_Remove_LeftLeg, char_script_Swarm) SCRIPT_SEQUENCE_INSTANCE(seq_GR_Swarm_Remove_LeftLeg) short sq_idx_GR_Swarm_Remove_RightLeg2; // FUNCTION: SHH 0x109d02a0 // FUNCTION: SHH 0x109d02f0 // FUNCTION: SHH 0x109d0320 // FUNCTION: SHH 0x109d04a0 // FUNCTION: SHH 0x109d04c0 // FUNCTION: SHH 0x109d04e0 // FUNCTION: SHH 0x109d0510 // FUNCTION: SHH 0x109d0620 // FUNCTION: SHH 0x109d0640 // FUNCTION: SHH 0x109d0720 // FUNCTION: SHH 0x109d0740 // FUNCTION: SHH360 0x82d2bb80 // FUNCTION: SHH360 0x82d29fe8 // FUNCTION: SHH360 0x82d2a010 // FUNCTION: SHH360 0x82d27a00 // FUNCTION: SHH360 0x82d27a08 // FUNCTION: SHH360 0x82d27a10 // FUNCTION: SHH360 0x82d27a58 // FUNCTION: SHH360 0x82d27b20 // FUNCTION: SHH360 0x82d27b28 // FUNCTION: SHH360 0x82d27bd0 // FUNCTION: SHH360 0x82d27bd8 // FUNCTION: SHH360 0x82d2bbe8
SCRIPT_SEQUENCE(seq_GR_Swarm_Remove_RightLeg2, char_script_Swarm, "GR_Swarm_Remove_RightLeg2", sq_idx_GR_Swarm_Remove_RightLeg2) SCRIPT_SEQUENCE_INIT(seq_GR_Swarm_Remove_RightLeg2) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grabreact); m_animName = "GR_Grapple_BugRemove_RightLeg2"; SCRIPT_SEQUENCE_EVENTS(seq_GR_Swarm_Remove_RightLeg2) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg2, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg2, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg2, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.SetStickToGround(true);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg2, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.nSwarmTargetableStatus = 1; c.FX_SpawnTransient(c.fxSWARMIMPACT, TIDStringLiteral("IDS_FX_DUST_SWARMIMPACT")); c.FX_AttachBone(c.fxSWARMIMPACT, TIDStringLiteral("bind_spine"), false, 0); c.FX_SendEvent(c.fxSWARMIMPACT, PEM_TRIGGER); c.Grapple_Release(); c.Blend(sq_idx_Swarm_Stunned_OnBack, 0, 8, false);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg2, char_script_Swarm, TFrameRangeCondition condition(0, 107, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg2, char_script_Swarm, TFrameRangeCondition condition(108, 108, 0), c.Phys_RestoreCollisions(); c.FX_SpawnTransient(c.fxSWARMDETACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMDETACH")); c.FX_AttachBone(c.fxSWARMDETACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMDETACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_RightLeg2, char_script_Swarm, TFrameRangeCondition condition(109, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GR_Swarm_Remove_RightLeg2, char_script_Swarm) SCRIPT_SEQUENCE_INSTANCE(seq_GR_Swarm_Remove_RightLeg2) short sq_idx_GR_Swarm_Remove_LeftLeg2; // FUNCTION: SHH 0x109d0770 // FUNCTION: SHH 0x109d07c0 // FUNCTION: SHH 0x109d07f0 // FUNCTION: SHH 0x109d0970 // FUNCTION: SHH 0x109d0990 // FUNCTION: SHH 0x109d09b0 // FUNCTION: SHH 0x109d09e0 // FUNCTION: SHH 0x109d0af0 // FUNCTION: SHH 0x109d0b10 // FUNCTION: SHH 0x109d0bf0 // FUNCTION: SHH 0x109d0c10 // FUNCTION: SHH360 0x82d2bc38 // FUNCTION: SHH360 0x82d2a180 // FUNCTION: SHH360 0x82d2a1a8 // FUNCTION: SHH360 0x82d27be0 // FUNCTION: SHH360 0x82d27be8 // FUNCTION: SHH360 0x82d27bf0 // FUNCTION: SHH360 0x82d27c38 // FUNCTION: SHH360 0x82d27d00 // FUNCTION: SHH360 0x82d27d08 // FUNCTION: SHH360 0x82d27db0 // FUNCTION: SHH360 0x82d27db8 // FUNCTION: SHH360 0x82d2bca0
SCRIPT_SEQUENCE(seq_GR_Swarm_Remove_LeftLeg2, char_script_Swarm, "GR_Swarm_Remove_LeftLeg2", sq_idx_GR_Swarm_Remove_LeftLeg2) SCRIPT_SEQUENCE_INIT(seq_GR_Swarm_Remove_LeftLeg2) m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grabreact); m_animName = "GR_Grapple_BugRemove_LeftLeg2"; SCRIPT_SEQUENCE_EVENTS(seq_GR_Swarm_Remove_LeftLeg2) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg2, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg2, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg2, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.SetStickToGround(true);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg2, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.nSwarmTargetableStatus = 1; c.FX_SpawnTransient(c.fxSWARMIMPACT, TIDStringLiteral("IDS_FX_DUST_SWARMIMPACT")); c.FX_AttachBone(c.fxSWARMIMPACT, TIDStringLiteral("bind_spine"), false, 0); c.FX_SendEvent(c.fxSWARMIMPACT, PEM_TRIGGER); c.Grapple_Release(); c.Blend(sq_idx_Swarm_Stunned_OnBack, 0, 8, false);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg2, char_script_Swarm, TFrameRangeCondition condition(0, 115, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg2, char_script_Swarm, TFrameRangeCondition condition(116, 116, 0), c.Phys_RestoreCollisions(); c.FX_SpawnTransient(c.fxSWARMDETACH, TIDStringLiteral("IDS_FX_BLOOD_SWARMDETACH")); c.FX_AttachBone(c.fxSWARMDETACH, TIDStringLiteral("bind_face"), false, 0); c.FX_SendEvent(c.fxSWARMDETACH, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_GR_Swarm_Remove_LeftLeg2, char_script_Swarm, TFrameRangeCondition condition(117, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GR_Swarm_Remove_LeftLeg2, char_script_Swarm) SCRIPT_SEQUENCE_INSTANCE(seq_GR_Swarm_Remove_LeftLeg2) // FUNCTION: SHH 0x109d0c40 // FUNCTION: SHH 0x109d0c90 // FUNCTION: SHH 0x109d0cc0 // FUNCTION: SHH 0x109d0e40 // FUNCTION: SHH 0x109d0e60 // FUNCTION: SHH 0x109d0e80 // FUNCTION: SHH 0x109d0eb0 // FUNCTION: SHH 0x109d0fc0 // FUNCTION: SHH 0x109d0fe0 // FUNCTION: SHH 0x109d10c0 // FUNCTION: SHH 0x109d10e0 // FUNCTION: SHH360 0x82d2bcf0 // FUNCTION: SHH360 0x82d2a318 // FUNCTION: SHH360 0x82d2a340 // FUNCTION: SHH360 0x82d27dc0 // FUNCTION: SHH360 0x82d27dc8 // FUNCTION: SHH360 0x82d27dd0 // FUNCTION: SHH360 0x82d27e18 // FUNCTION: SHH360 0x82d27ee0 // FUNCTION: SHH360 0x82d27ee8 // FUNCTION: SHH360 0x82d27f90 // FUNCTION: SHH360 0x82d27f98 // FUNCTION: SHH360 0x82d2bd58

// FUNCTION: SHH360 0x831ba918 static ??__Eseq_Swarm_Death_inst@seq_Swarm_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ba990 static ??__Eseq_Swarm_Grapple_Tell_inst@seq_Swarm_Grapple_Tell_namespace@@YAXXZ
// FUNCTION: SHH360 0x831baa08 static ??__Eseq_Swarm_Grapple_Attempt_inst@seq_Swarm_Grapple_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831baa80 static ??__Eseq_Swarm_Grapple_Attempt_Flying_inst@seq_Swarm_Grapple_Attempt_Flying_namespace@@YAXXZ
// FUNCTION: SHH360 0x831baaf8 static ??__Eseq_Swarm_Hover_inst@seq_Swarm_Hover_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bab70 static ??__Eseq_Swarm_Grapple_Attach_inst@seq_Swarm_Grapple_Attach_namespace@@YAXXZ
// FUNCTION: SHH360 0x831babe8 static ??__Eseq_Swarm_Grapple_Failed_inst@seq_Swarm_Grapple_Failed_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bac60 static ??__Eseq_Swarm_ATT_Land_Head_inst@seq_Swarm_ATT_Land_Head_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bacd8 static ??__Eseq_Swarm_ATT_Suckle_Head_inst@seq_Swarm_ATT_Suckle_Head_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bad50 static ??__Eseq_Swarm_ATT_Land_RightArm_inst@seq_Swarm_ATT_Land_RightArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831badc8 static ??__Eseq_Swarm_ATT_Suckle_RightArm_inst@seq_Swarm_ATT_Suckle_RightArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bae40 static ??__Eseq_Swarm_ATT_Land_LeftArm_inst@seq_Swarm_ATT_Land_LeftArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831baeb8 static ??__Eseq_Swarm_ATT_Suckle_LeftArm_inst@seq_Swarm_ATT_Suckle_LeftArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831baf30 static ??__Eseq_Swarm_ATT_Land_RightLeg_inst@seq_Swarm_ATT_Land_RightLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bafa8 static ??__Eseq_Swarm_ATT_Suckle_RightLeg_inst@seq_Swarm_ATT_Suckle_RightLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb020 static ??__Eseq_Swarm_ATT_Land_LeftLeg_inst@seq_Swarm_ATT_Land_LeftLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb098 static ??__Eseq_Swarm_ATT_Suckle_LeftLeg_inst@seq_Swarm_ATT_Suckle_LeftLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb110 static ??__Eseq_Swarm_ATT_Land_RightLeg2_inst@seq_Swarm_ATT_Land_RightLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb188 static ??__Eseq_Swarm_ATT_Suckle_RightLeg2_inst@seq_Swarm_ATT_Suckle_RightLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb200 static ??__Eseq_Swarm_ATT_Land_LeftLeg2_inst@seq_Swarm_ATT_Land_LeftLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb278 static ??__Eseq_Swarm_ATT_Suckle_LeftLeg2_inst@seq_Swarm_ATT_Suckle_LeftLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb2f0 static ??__Eseq_GR_Swarm_Remove_Head_inst@seq_GR_Swarm_Remove_Head_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb368 static ??__Eseq_GR_Swarm_Remove_RightArm_inst@seq_GR_Swarm_Remove_RightArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb3e0 static ??__Eseq_GR_Swarm_Remove_LeftArm_inst@seq_GR_Swarm_Remove_LeftArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb458 static ??__Eseq_GR_Swarm_Remove_RightLeg_inst@seq_GR_Swarm_Remove_RightLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb4d0 static ??__Eseq_GR_Swarm_Remove_LeftLeg_inst@seq_GR_Swarm_Remove_LeftLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb548 static ??__Eseq_GR_Swarm_Remove_RightLeg2_inst@seq_GR_Swarm_Remove_RightLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bb5c0 static ??__Eseq_GR_Swarm_Remove_LeftLeg2_inst@seq_GR_Swarm_Remove_LeftLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5560 static ??__Fseq_Swarm_Death_inst@seq_Swarm_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f55b8 static ??__Fseq_Swarm_Grapple_Tell_inst@seq_Swarm_Grapple_Tell_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5610 static ??__Fseq_Swarm_Grapple_Attempt_inst@seq_Swarm_Grapple_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5668 static ??__Fseq_Swarm_Grapple_Attempt_Flying_inst@seq_Swarm_Grapple_Attempt_Flying_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f56c0 static ??__Fseq_Swarm_Hover_inst@seq_Swarm_Hover_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5718 static ??__Fseq_Swarm_Grapple_Attach_inst@seq_Swarm_Grapple_Attach_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5770 static ??__Fseq_Swarm_Grapple_Failed_inst@seq_Swarm_Grapple_Failed_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f57c8 static ??__Fseq_Swarm_ATT_Land_Head_inst@seq_Swarm_ATT_Land_Head_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5820 static ??__Fseq_Swarm_ATT_Suckle_Head_inst@seq_Swarm_ATT_Suckle_Head_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5878 static ??__Fseq_Swarm_ATT_Land_RightArm_inst@seq_Swarm_ATT_Land_RightArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f58d0 static ??__Fseq_Swarm_ATT_Suckle_RightArm_inst@seq_Swarm_ATT_Suckle_RightArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5928 static ??__Fseq_Swarm_ATT_Land_LeftArm_inst@seq_Swarm_ATT_Land_LeftArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5980 static ??__Fseq_Swarm_ATT_Suckle_LeftArm_inst@seq_Swarm_ATT_Suckle_LeftArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f59d8 static ??__Fseq_Swarm_ATT_Land_RightLeg_inst@seq_Swarm_ATT_Land_RightLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5a30 static ??__Fseq_Swarm_ATT_Suckle_RightLeg_inst@seq_Swarm_ATT_Suckle_RightLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5a88 static ??__Fseq_Swarm_ATT_Land_LeftLeg_inst@seq_Swarm_ATT_Land_LeftLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5ae0 static ??__Fseq_Swarm_ATT_Suckle_LeftLeg_inst@seq_Swarm_ATT_Suckle_LeftLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5b38 static ??__Fseq_Swarm_ATT_Land_RightLeg2_inst@seq_Swarm_ATT_Land_RightLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5b90 static ??__Fseq_Swarm_ATT_Suckle_RightLeg2_inst@seq_Swarm_ATT_Suckle_RightLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5be8 static ??__Fseq_Swarm_ATT_Land_LeftLeg2_inst@seq_Swarm_ATT_Land_LeftLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5c40 static ??__Fseq_Swarm_ATT_Suckle_LeftLeg2_inst@seq_Swarm_ATT_Suckle_LeftLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5c98 static ??__Fseq_GR_Swarm_Remove_Head_inst@seq_GR_Swarm_Remove_Head_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5cf0 static ??__Fseq_GR_Swarm_Remove_RightArm_inst@seq_GR_Swarm_Remove_RightArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5d48 static ??__Fseq_GR_Swarm_Remove_LeftArm_inst@seq_GR_Swarm_Remove_LeftArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5da0 static ??__Fseq_GR_Swarm_Remove_RightLeg_inst@seq_GR_Swarm_Remove_RightLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5df8 static ??__Fseq_GR_Swarm_Remove_LeftLeg_inst@seq_GR_Swarm_Remove_LeftLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5e50 static ??__Fseq_GR_Swarm_Remove_RightLeg2_inst@seq_GR_Swarm_Remove_RightLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f5ea8 static ??__Fseq_GR_Swarm_Remove_LeftLeg2_inst@seq_GR_Swarm_Remove_LeftLeg2_namespace@@YAXXZ
