// SHV_Swarm_SeqNavigation.cpp
#include "SHV_SwarmCharacter.h"
#include "AutoGenCharSeq.h"
#include "StdMathTrig.h"








short sq_idx_Swarm_Idle;
SCRIPT_SEQUENCE(seq_Swarm_Idle, char_script_Swarm, "Swarm_Idle", sq_idx_Swarm_Idle) // FUNCTION: SHH 0x109d67b0 // FUNCTION: SHH360 0x82d30608
SCRIPT_SEQUENCE_INIT(seq_Swarm_Idle) // FUNCTION: SHH 0x109d6800 // FUNCTION: SHH360 0x82d2f198
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Idle";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Idle) // FUNCTION: SHH 0x109d6840 // FUNCTION: SHH360 0x82d2f1d0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Idle, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d68e0 // FUNCTION: SHH360 0x82d2eb38
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Idle, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.giRandom(0, 1)) { c.sIdle = sq_idx_Swarm_Idle_Sniff; } else { c.sIdle = sq_idx_Swarm_Idle; } c.Blend(c.sIdle, 0, 12, false);) // FUNCTION: SHH 0x109d6900 // FUNCTION: SHH360 0x82d2eb40




	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Idle, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d6970 // FUNCTION: SHH360 0x82d2ebb0
SCRIPT_SEQUENCE_TICK(seq_Swarm_Idle, char_script_Swarm) // FUNCTION: SHH 0x109d6990 // FUNCTION: SHH360 0x82d2ebb8
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Idle) // FUNCTION: SHH360 0x82d2fdd0


short sq_idx_Swarm_Idle_Sniff;
SCRIPT_SEQUENCE(seq_Swarm_Idle_Sniff, char_script_Swarm, "Swarm_Idle_Sniff", sq_idx_Swarm_Idle_Sniff) // FUNCTION: SHH 0x109d69c0 // FUNCTION: SHH360 0x82d2fe20
SCRIPT_SEQUENCE_INIT(seq_Swarm_Idle_Sniff) // FUNCTION: SHH 0x109d6a10 // FUNCTION: SHH360 0x82d2f290
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Idle_Sniff";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Idle_Sniff) // FUNCTION: SHH 0x109d6a50 // FUNCTION: SHH360 0x82d2f2c8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Idle_Sniff, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d6af0 // FUNCTION: SHH360 0x82d2ebc0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Idle_Sniff, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_Idle, 0, 12, false);) // FUNCTION: SHH 0x109d6b10 // FUNCTION: SHH360 0x82d2ebc8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Idle_Sniff, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d6b40 // FUNCTION: SHH360 0x82d2ebe8
SCRIPT_SEQUENCE_TICK(seq_Swarm_Idle_Sniff, char_script_Swarm) // FUNCTION: SHH 0x109d6b60 // FUNCTION: SHH360 0x82d2ebf0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Idle_Sniff) // FUNCTION: SHH360 0x82d2fe88









short sq_idx_Swarm_WalkF;
SCRIPT_SEQUENCE(seq_Swarm_WalkF, char_script_Swarm, "Swarm_WalkF", sq_idx_Swarm_WalkF) // FUNCTION: SHH 0x109d6b90 // FUNCTION: SHH360 0x82d2fed8
SCRIPT_SEQUENCE_INIT(seq_Swarm_WalkF) // FUNCTION: SHH 0x109d6be0 // FUNCTION: SHH360 0x82d2f388
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Walk";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_WalkF) // FUNCTION: SHH 0x109d6c30 // FUNCTION: SHH360 0x82d2f3c8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_WalkF, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_WalkF, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d6cb0 // FUNCTION: SHH 0x109d6cd0 // FUNCTION: SHH360 0x82d2ebf8 // FUNCTION: SHH360 0x82d2ec00
SCRIPT_SEQUENCE_TICK(seq_Swarm_WalkF, char_script_Swarm) // FUNCTION: SHH 0x109d6cf0 // FUNCTION: SHH360 0x82d2ec08
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_WalkF) // FUNCTION: SHH360 0x82d2ff40


short sq_idx_Swarm_Leap;
SCRIPT_SEQUENCE(seq_Swarm_Leap, char_script_Swarm, "Swarm_Leap", sq_idx_Swarm_Leap) // FUNCTION: SHH 0x109d6d20 // FUNCTION: SHH360 0x82d2ff90
SCRIPT_SEQUENCE_INIT(seq_Swarm_Leap) // FUNCTION: SHH 0x109d6d70 // FUNCTION: SHH360 0x82d2f470
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_inair);
	m_animName = "Swm_Leap";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Leap) // FUNCTION: SHH 0x109d6db0 // FUNCTION: SHH360 0x82d2f4a8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Leap, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d6e70 // FUNCTION: SHH360 0x82d2ec10
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Leap, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetStickToGround(false); c.Phys_ScaleMyGravity(0.0f);) // FUNCTION: SHH 0x109d6e90 // FUNCTION: SHH360 0x82d2ec18


	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Leap, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Swarm_OmniFlyF, 0, 6, false);) // FUNCTION: SHH 0x109d6ec0 // FUNCTION: SHH360 0x82d2ec60
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Leap, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d6ef0 // FUNCTION: SHH360 0x82d2ec80
SCRIPT_SEQUENCE_TICK(seq_Swarm_Leap, char_script_Swarm) // FUNCTION: SHH 0x109d6f10 // FUNCTION: SHH360 0x82d2ec88
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Leap) // FUNCTION: SHH360 0x82d2fff8


short sq_idx_Swarm_OmniFlyF;
SCRIPT_SEQUENCE(seq_Swarm_OmniFlyF, char_script_Swarm, "Swarm_OmniFlyF", sq_idx_Swarm_OmniFlyF) // FUNCTION: SHH 0x109d6f40 // FUNCTION: SHH360 0x82d30048
SCRIPT_SEQUENCE_INIT(seq_Swarm_OmniFlyF) // FUNCTION: SHH 0x109d6f90 // FUNCTION: SHH360 0x82d2f580
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_inair);
	m_animName = "Swm_Fly_Forward, Swm_Fly_Right, Swm_Fly_Back, Swm_Fly_Left, Swm_Fly_Idle";
	m_style = 7;
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_OmniFlyF) // FUNCTION: SHH 0x109d6fd0 // FUNCTION: SHH360 0x82d2f5b0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OmniFlyF, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d7070 // FUNCTION: SHH360 0x82d2ec90
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OmniFlyF, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Enter), c.fTimeInFlight = 0.0f;) // FUNCTION: SHH 0x109d7090 // FUNCTION: SHH360 0x82d2ec98
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_OmniFlyF, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d70c0 // FUNCTION: SHH360 0x82d2ecc8
SCRIPT_SEQUENCE_TICK(seq_Swarm_OmniFlyF, char_script_Swarm) // FUNCTION: SHH 0x109d70e0 // FUNCTION: SHH360 0x82d2ecd0
	if (c.fTimeInFlight > 420)
	{
		c.Blend(sq_idx_Swarm_Land, 0, 8, false);
	}
	else
	{
		c.fTimeInFlight++;
		if (c.rDistanceToGround > 7.0f)
		{
			c.Phys_AddVeloc(0.0f, (float)c.giRandom(-10, 1) / 10.0f, 0.0f);
			if ((true ? !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) : !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) && c.Control_DetermineStickInput(true, 0.0f, 90.0f))
			{
				c.Phys_AddVeloc(0.0f, 0.0f, MClamp(c.fTimeInFlight.time, 0.0f, 2.75f));
			}
		}
		else
		{
			c.Blend(sq_idx_Swarm_Land, 0, 8, false);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_OmniFlyF) // FUNCTION: SHH360 0x82d300b0


short sq_idx_Swarm_Land;
SCRIPT_SEQUENCE(seq_Swarm_Land, char_script_Swarm, "Swarm_Land", sq_idx_Swarm_Land) // FUNCTION: SHH 0x109d72e0 // FUNCTION: SHH360 0x82d30100
SCRIPT_SEQUENCE_INIT(seq_Swarm_Land) // FUNCTION: SHH 0x109d7330 // FUNCTION: SHH360 0x82d2f670
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_inair);
	m_animName = "Swm_Land";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Land) // FUNCTION: SHH 0x109d7360 // FUNCTION: SHH360 0x82d2f698
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Land, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d7420 // FUNCTION: SHH360 0x82d2ee38
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Land, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.SetStickToGround(true);) // FUNCTION: SHH 0x109d7440 // FUNCTION: SHH360 0x82d2ee40


	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Land, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 8);) // FUNCTION: SHH 0x109d7470 // FUNCTION: SHH360 0x82d2ee88
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Land, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d74a0 // FUNCTION: SHH360 0x82d2ee98
SCRIPT_SEQUENCE_TICK(seq_Swarm_Land, char_script_Swarm) // FUNCTION: SHH 0x109d74c0 // FUNCTION: SHH360 0x82d2eea0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Land) // FUNCTION: SHH360 0x82d30168


short sq_idx_Swarm_Fall;
SCRIPT_SEQUENCE(seq_Swarm_Fall, char_script_Swarm, "Swarm_Fall", sq_idx_Swarm_Fall) // FUNCTION: SHH 0x109d74f0 // FUNCTION: SHH360 0x82d301b8
SCRIPT_SEQUENCE_INIT(seq_Swarm_Fall) // FUNCTION: SHH 0x109d7540 // FUNCTION: SHH360 0x82d2f770
	m_defaultCategory.Set(_sqcat_falling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "Swm_Falling_Loop";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Fall) // FUNCTION: SHH 0x109d7580 // FUNCTION: SHH360 0x82d2f7a8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Fall, char_script_Swarm, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Swarm_Fall, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d7600 // FUNCTION: SHH 0x109d7620 // FUNCTION: SHH360 0x82d2eea8 // FUNCTION: SHH360 0x82d2eeb0
SCRIPT_SEQUENCE_TICK(seq_Swarm_Fall, char_script_Swarm) // FUNCTION: SHH 0x109d7640 // FUNCTION: SHH360 0x82d2eeb8
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Fall) // FUNCTION: SHH360 0x82d30220


short sq_idx_Swarm_FallLand;
SCRIPT_SEQUENCE(seq_Swarm_FallLand, char_script_Swarm, "Swarm_FallLand", sq_idx_Swarm_FallLand) // FUNCTION: SHH 0x109d7670 // FUNCTION: SHH360 0x82d30270
SCRIPT_SEQUENCE_INIT(seq_Swarm_FallLand) // FUNCTION: SHH 0x109d76c0 // FUNCTION: SHH360 0x82d2f850
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Swm_Falling_Land";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_FallLand) // FUNCTION: SHH 0x109d76f0 // FUNCTION: SHH360 0x82d2f870
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_FallLand, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d7790 // FUNCTION: SHH360 0x82d2eec0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_FallLand, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 8);) // FUNCTION: SHH 0x109d77b0 // FUNCTION: SHH360 0x82d2eec8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_FallLand, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d77e0 // FUNCTION: SHH360 0x82d2eed8
SCRIPT_SEQUENCE_TICK(seq_Swarm_FallLand, char_script_Swarm) // FUNCTION: SHH 0x109d7800 // FUNCTION: SHH360 0x82d2eee0
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_FallLand) // FUNCTION: SHH360 0x82d302d8


short sq_idx_Swarm_Jump_Right;
SCRIPT_SEQUENCE(seq_Swarm_Jump_Right, char_script_Swarm, "Swarm_Jump_Right", sq_idx_Swarm_Jump_Right) // FUNCTION: SHH 0x109d7830 // FUNCTION: SHH360 0x82d30328
SCRIPT_SEQUENCE_INIT(seq_Swarm_Jump_Right) // FUNCTION: SHH 0x109d7880 // FUNCTION: SHH360 0x82d2f930
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Jump_Right";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Jump_Right) // FUNCTION: SHH 0x109d78b0 // FUNCTION: SHH360 0x82d2f958
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Right, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d79f0 // FUNCTION: SHH360 0x82d2eee8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Right, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 8);) // FUNCTION: SHH 0x109d7a10 // FUNCTION: SHH360 0x82d2eef0

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Right, char_script_Swarm, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x109d7a40 // FUNCTION: SHH360 0x82d2ef00
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Right, char_script_Swarm, TFrameRangeCondition condition(43, 43, 0), c.AI_Blend(c.gbCommand_WasOn(5, 5, 0, 2), sq_idx_Swarm_Grapple_Tell, 0, 6, false, 24);) // FUNCTION: SHH 0x109d7a60 // FUNCTION: SHH360 0x82d2ef08
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Right, char_script_Swarm, TFrameRangeCondition condition(44, -1, -1), ) // FUNCTION: SHH 0x109d7aa0 // FUNCTION: SHH360 0x82d2ef78
SCRIPT_SEQUENCE_TICK(seq_Swarm_Jump_Right, char_script_Swarm) // FUNCTION: SHH 0x109d7ac0 // FUNCTION: SHH360 0x82d2ef80
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Jump_Right) // FUNCTION: SHH360 0x82d30390


short sq_idx_Swarm_Jump_Left;
SCRIPT_SEQUENCE(seq_Swarm_Jump_Left, char_script_Swarm, "Swarm_Jump_Left", sq_idx_Swarm_Jump_Left) // FUNCTION: SHH 0x109d7b10 // FUNCTION: SHH360 0x82d303e0
SCRIPT_SEQUENCE_INIT(seq_Swarm_Jump_Left) // FUNCTION: SHH 0x109d7b60 // FUNCTION: SHH360 0x82d2fa98
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Jump_Left";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Jump_Left) // FUNCTION: SHH 0x109d7b90 // FUNCTION: SHH360 0x82d2fac0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Left, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d7cd0 // FUNCTION: SHH360 0x82d2efd0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Left, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 8);) // FUNCTION: SHH 0x109d7cf0 // FUNCTION: SHH360 0x82d2efd8

	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Left, char_script_Swarm, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x109d7d20 // FUNCTION: SHH360 0x82d2efe8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Left, char_script_Swarm, TFrameRangeCondition condition(43, 43, 0), c.AI_Blend(c.gbCommand_WasOn(5, 5, 0, 2), sq_idx_Swarm_Grapple_Tell, 0, 6, false, 24);) // FUNCTION: SHH 0x109d7d40 // FUNCTION: SHH360 0x82d2eff0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Jump_Left, char_script_Swarm, TFrameRangeCondition condition(44, -1, -1), ) // FUNCTION: SHH 0x109d7d80 // FUNCTION: SHH360 0x82d2f060
SCRIPT_SEQUENCE_TICK(seq_Swarm_Jump_Left, char_script_Swarm) // FUNCTION: SHH 0x109d7da0 // FUNCTION: SHH360 0x82d2f068
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Jump_Left) // FUNCTION: SHH360 0x82d30448


short sq_idx_Swarm_Scurry_Right;
SCRIPT_SEQUENCE(seq_Swarm_Scurry_Right, char_script_Swarm, "Swarm_Scurry_Right", sq_idx_Swarm_Scurry_Right) // FUNCTION: SHH 0x109d7df0 // FUNCTION: SHH360 0x82d30498
SCRIPT_SEQUENCE_INIT(seq_Swarm_Scurry_Right) // FUNCTION: SHH 0x109d7e40 // FUNCTION: SHH360 0x82d2fc00
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Scurry_Right";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Scurry_Right) // FUNCTION: SHH 0x109d7e70 // FUNCTION: SHH360 0x82d2fc28
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Scurry_Right, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d7f10 // FUNCTION: SHH360 0x82d2f0b8
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Scurry_Right, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 8);) // FUNCTION: SHH 0x109d7f30 // FUNCTION: SHH360 0x82d2f0c0
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Scurry_Right, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d7f60 // FUNCTION: SHH360 0x82d2f0d0
SCRIPT_SEQUENCE_TICK(seq_Swarm_Scurry_Right, char_script_Swarm) // FUNCTION: SHH 0x109d7f80 // FUNCTION: SHH360 0x82d2f0d8
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Scurry_Right) // FUNCTION: SHH360 0x82d30500


short sq_idx_Swarm_Scurry_Left;
SCRIPT_SEQUENCE(seq_Swarm_Scurry_Left, char_script_Swarm, "Swarm_Scurry_Left", sq_idx_Swarm_Scurry_Left) // FUNCTION: SHH 0x109d7fd0 // FUNCTION: SHH360 0x82d30550
SCRIPT_SEQUENCE_INIT(seq_Swarm_Scurry_Left) // FUNCTION: SHH 0x109d8020 // FUNCTION: SHH360 0x82d2fce8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_ignoreguard);
	m_animName = "Swm_Scurry_Left";
SCRIPT_SEQUENCE_EVENTS(seq_Swarm_Scurry_Left) // FUNCTION: SHH 0x109d8050 // FUNCTION: SHH360 0x82d2fd10
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Scurry_Left, char_script_Swarm, TDummyCondition condition, ) // FUNCTION: SHH 0x109d80f0 // FUNCTION: SHH360 0x82d2f128
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Scurry_Left, char_script_Swarm, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 8);) // FUNCTION: SHH 0x109d8110 // FUNCTION: SHH360 0x82d2f130
	SCRIPT_SEQUENCE_EVENT(seq_Swarm_Scurry_Left, char_script_Swarm, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109d8140 // FUNCTION: SHH360 0x82d2f140
SCRIPT_SEQUENCE_TICK(seq_Swarm_Scurry_Left, char_script_Swarm) // FUNCTION: SHH 0x109d8160 // FUNCTION: SHH360 0x82d2f148
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);
SCRIPT_SEQUENCE_INSTANCE(seq_Swarm_Scurry_Left) // FUNCTION: SHH360 0x82d305b8

// FUNCTION: SHH360 0x831bc010 static ??__Eseq_Swarm_Idle_inst@seq_Swarm_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc088 static ??__Eseq_Swarm_Idle_Sniff_inst@seq_Swarm_Idle_Sniff_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc100 static ??__Eseq_Swarm_WalkF_inst@seq_Swarm_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc178 static ??__Eseq_Swarm_Leap_inst@seq_Swarm_Leap_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc1f0 static ??__Eseq_Swarm_OmniFlyF_inst@seq_Swarm_OmniFlyF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc268 static ??__Eseq_Swarm_Land_inst@seq_Swarm_Land_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc2e0 static ??__Eseq_Swarm_Fall_inst@seq_Swarm_Fall_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc358 static ??__Eseq_Swarm_FallLand_inst@seq_Swarm_FallLand_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc3d0 static ??__Eseq_Swarm_Jump_Right_inst@seq_Swarm_Jump_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc448 static ??__Eseq_Swarm_Jump_Left_inst@seq_Swarm_Jump_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc4c0 static ??__Eseq_Swarm_Scurry_Right_inst@seq_Swarm_Scurry_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc538 static ??__Eseq_Swarm_Scurry_Left_inst@seq_Swarm_Scurry_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6638 static ??__Fseq_Swarm_Idle_inst@seq_Swarm_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6690 static ??__Fseq_Swarm_Idle_Sniff_inst@seq_Swarm_Idle_Sniff_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f66e8 static ??__Fseq_Swarm_WalkF_inst@seq_Swarm_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6740 static ??__Fseq_Swarm_Leap_inst@seq_Swarm_Leap_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6798 static ??__Fseq_Swarm_OmniFlyF_inst@seq_Swarm_OmniFlyF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f67f0 static ??__Fseq_Swarm_Land_inst@seq_Swarm_Land_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6848 static ??__Fseq_Swarm_Fall_inst@seq_Swarm_Fall_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f68a0 static ??__Fseq_Swarm_FallLand_inst@seq_Swarm_FallLand_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f68f8 static ??__Fseq_Swarm_Jump_Right_inst@seq_Swarm_Jump_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6950 static ??__Fseq_Swarm_Jump_Left_inst@seq_Swarm_Jump_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f69a8 static ??__Fseq_Swarm_Scurry_Right_inst@seq_Swarm_Scurry_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6a00 static ??__Fseq_Swarm_Scurry_Left_inst@seq_Swarm_Scurry_Left_namespace@@YAXXZ
