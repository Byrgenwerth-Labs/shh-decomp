// SHV_Needler_SeqElevator.cpp
#include "SHV_NeedlerCharacter.h"
#include "SHV_AlexCharacter.h"
#include "AutoGenCharSeq.h"










short sq_idx_NDL_IMS_Elev_JumpSide;
SCRIPT_SEQUENCE(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, "NDL_IMS_Elev_JumpSide", sq_idx_NDL_IMS_Elev_JumpSide) // FUNCTION: SHH 0x10a01300 // FUNCTION: SHH360 0x82d4fcc8

SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_Elev_JumpSide) // FUNCTION: SHH 0x10a01350 // FUNCTION: SHH360 0x82d4ec10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_NDL_Elevator_Jump_Side";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_Elev_JumpSide) // FUNCTION: SHH 0x10a01390 // FUNCTION: SHH360 0x82d4ec48
	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a01510 // FUNCTION: SHH360 0x82d4e248
	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.sCurrentAttachmentPoint = c.IMS_AttachmentName(); c.bIsUsingElevatorNav = true; c.SwitchState(10, false); c.Immunity(5, 0.0f, 0.0f, 0, false, 0x20000000); c.Health_SetAmount(43.0f);) // FUNCTION: SHH 0x10a01530 // FUNCTION: SHH360 0x82d4e250






	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Elev_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a015f0 // FUNCTION: SHH360 0x82d4e2f0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a01620 // FUNCTION: SHH360 0x82d4e310


	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TFrameRangeCondition condition(0, 66, -1), ) // FUNCTION: SHH 0x10a01640 // FUNCTION: SHH360 0x82d4e320
	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TFrameRangeCondition condition(67, 67, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x10a01660 // FUNCTION: SHH360 0x82d4e328

	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpSide, char_script_Needler, TFrameRangeCondition condition(68, -1, -1), ) // FUNCTION: SHH 0x10a016b0 // FUNCTION: SHH360 0x82d4e358
SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_Elev_JumpSide, char_script_Needler) // FUNCTION: SHH 0x10a016d0 // FUNCTION: SHH360 0x82d4e360

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_Elev_JumpSide) // FUNCTION: SHH360 0x82d4f828



short sq_idx_NDL_IMS_Elev_JumpFront;
SCRIPT_SEQUENCE(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, "NDL_IMS_Elev_JumpFront", sq_idx_NDL_IMS_Elev_JumpFront) // FUNCTION: SHH 0x10a01700 // FUNCTION: SHH360 0x82d4f878

SCRIPT_SEQUENCE_INIT(seq_NDL_IMS_Elev_JumpFront) // FUNCTION: SHH 0x10a01750 // FUNCTION: SHH360 0x82d4edb8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_NDL_Elevator_Jump_Front";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_IMS_Elev_JumpFront) // FUNCTION: SHH 0x10a01790 // FUNCTION: SHH360 0x82d4edf0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a01910 // FUNCTION: SHH360 0x82d4e368
	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.sCurrentAttachmentPoint = c.IMS_AttachmentName(); c.bIsUsingElevatorNav = true; c.SwitchState(10, false); c.Immunity(5, 0.0f, 0.0f, 0, false, 0x20000000); c.Health_SetAmount(43.0f);) // FUNCTION: SHH 0x10a01930 // FUNCTION: SHH360 0x82d4e370






	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Elev_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a019f0 // FUNCTION: SHH360 0x82d4e410


	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a01a20 // FUNCTION: SHH360 0x82d4e430

	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TFrameRangeCondition condition(0, 63, -1), ) // FUNCTION: SHH 0x10a01a40 // FUNCTION: SHH360 0x82d4e440
	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TFrameRangeCondition condition(64, 64, 0), c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x10a01a60 // FUNCTION: SHH360 0x82d4e448


	SCRIPT_SEQUENCE_EVENT(seq_NDL_IMS_Elev_JumpFront, char_script_Needler, TFrameRangeCondition condition(65, -1, -1), ) // FUNCTION: SHH 0x10a01ab0 // FUNCTION: SHH360 0x82d4e478
SCRIPT_SEQUENCE_TICK(seq_NDL_IMS_Elev_JumpFront, char_script_Needler) // FUNCTION: SHH 0x10a01ad0 // FUNCTION: SHH360 0x82d4e480

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_IMS_Elev_JumpFront) // FUNCTION: SHH360 0x82d4f8e0










short sq_idx_NDL_Elev_Idle;
SCRIPT_SEQUENCE(seq_NDL_Elev_Idle, char_script_Needler, "NDL_Elev_Idle", sq_idx_NDL_Elev_Idle) // FUNCTION: SHH 0x10a01b00 // FUNCTION: SHH360 0x82d4f930

SCRIPT_SEQUENCE_INIT(seq_NDL_Elev_Idle) // FUNCTION: SHH 0x10a01b50 // FUNCTION: SHH360 0x82d4ef60
	m_defaultCategory.Set(_sqcat_jump);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NDL_Elevator_Idle";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Elev_Idle) // FUNCTION: SHH 0x10a01ba0 // FUNCTION: SHH360 0x82d4efa0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Idle, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a01c20 // FUNCTION: SHH360 0x82d4e488
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Idle, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a01c40 // FUNCTION: SHH360 0x82d4e490
SCRIPT_SEQUENCE_TICK(seq_NDL_Elev_Idle, char_script_Needler) // FUNCTION: SHH 0x10a01c60 // FUNCTION: SHH360 0x82d4e498
	char_script_Alex* pAlex = (char_script_Alex*)c.GetScriptCharacter(c.Get_PlayerID());

	if (c.IsMap("m05_hotel") || c.IsMap("needler_elevator"))
	{
		if (pAlex)
		{
			int brokenFlags = pAlex->elevatorBrokenFlags;
			if ((c.sCurrentAttachmentPoint == TIDStringLiteral("attachmentPoint1") && (brokenFlags & 2)) ||
				(c.sCurrentAttachmentPoint == TIDStringLiteral("attachmentPoint3") && (brokenFlags & 1)) ||
				(c.sCurrentAttachmentPoint == TIDStringLiteral("attachmentPoint2") && (brokenFlags & 4)))
			{
				c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_NDL_Elev_StabL, 0, 10, false, 24);
				c.AI_Blend(c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 0, 0, 2), sq_idx_NDL_Elev_StabF, 0, 10, false, 24);
			}
			else
			{
				c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_NDL_Elev_Breakthrough_Attempt, 0, 10, false, 24);
			}
		}
	}
	else
	{
		c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_NDL_Elev_StabL, 0, 10, false, 24);
		c.AI_Blend(c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 0, 0, 2), sq_idx_NDL_Elev_StabF, 0, 10, false, 24);
	}









SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Elev_Idle) // FUNCTION: SHH360 0x82d4f998




































short sq_idx_NDL_Elev_StabL;
SCRIPT_SEQUENCE(seq_NDL_Elev_StabL, char_script_Needler, "NDL_Elev_StabL", sq_idx_NDL_Elev_StabL) SCRIPT_SEQUENCE_INIT(seq_NDL_Elev_StabL) m_defaultCategory.Set(_sqcat_jump); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NDL_Elevator_StabL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_Elev_StabL) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Elev_Idle, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TFrameRangeCondition condition(0, 43, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TFrameRangeCondition condition(44, 44, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 0.5f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 0.5f, 0.5f);) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TFrameRangeCondition condition(45, 87, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TFrameRangeCondition condition(88, 88, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftFoot);) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabL, char_script_Needler, TFrameRangeCondition condition(89, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_Elev_StabL, char_script_Needler) SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Elev_StabL) short sq_idx_NDL_Elev_StabF; // FUNCTION: SHH 0x10a020b0 // FUNCTION: SHH 0x10a02100 // FUNCTION: SHH 0x10a02150 // FUNCTION: SHH 0x10a02330 // FUNCTION: SHH 0x10a02350 // FUNCTION: SHH 0x10a02380 // FUNCTION: SHH 0x10a023a0 // FUNCTION: SHH 0x10a02430 // FUNCTION: SHH 0x10a02450 // FUNCTION: SHH 0x10a024c0 // FUNCTION: SHH 0x10a024e0 // FUNCTION: SHH360 0x82d4f9e8 // FUNCTION: SHH360 0x82d4f048 // FUNCTION: SHH360 0x82d4f088 // FUNCTION: SHH360 0x82d4e768 // FUNCTION: SHH360 0x82d4e770 // FUNCTION: SHH360 0x82d4e790 // FUNCTION: SHH360 0x82d4e798 // FUNCTION: SHH360 0x82d4e818 // FUNCTION: SHH360 0x82d4e820 // FUNCTION: SHH360 0x82d4e880 // FUNCTION: SHH360 0x82d4e888 // FUNCTION: SHH360 0x82d4fa50
SCRIPT_SEQUENCE(seq_NDL_Elev_StabF, char_script_Needler, "NDL_Elev_StabF", sq_idx_NDL_Elev_StabF) SCRIPT_SEQUENCE_INIT(seq_NDL_Elev_StabF) m_defaultCategory.Set(_sqcat_jump); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NDL_Elevator_StabF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_Elev_StabF) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Elev_Idle, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TFrameRangeCondition condition(0, 42, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 0.5f, 0.5f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 0.5f, 0.5f);) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TFrameRangeCondition condition(44, 86, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TFrameRangeCondition condition(87, 87, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightFoot);) SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_StabF, char_script_Needler, TFrameRangeCondition condition(88, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_Elev_StabF, char_script_Needler) SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Elev_StabF) // FUNCTION: SHH 0x10a02510 // FUNCTION: SHH 0x10a02560 // FUNCTION: SHH 0x10a025b0 // FUNCTION: SHH 0x10a02790 // FUNCTION: SHH 0x10a027b0 // FUNCTION: SHH 0x10a027e0 // FUNCTION: SHH 0x10a02800 // FUNCTION: SHH 0x10a02890 // FUNCTION: SHH 0x10a028b0 // FUNCTION: SHH 0x10a02920 // FUNCTION: SHH 0x10a02940 // FUNCTION: SHH360 0x82d4faa0 // FUNCTION: SHH360 0x82d4f258 // FUNCTION: SHH360 0x82d4f298 // FUNCTION: SHH360 0x82d4e890 // FUNCTION: SHH360 0x82d4e898 // FUNCTION: SHH360 0x82d4e8b8 // FUNCTION: SHH360 0x82d4e8c0 // FUNCTION: SHH360 0x82d4e940 // FUNCTION: SHH360 0x82d4e948 // FUNCTION: SHH360 0x82d4e9a8 // FUNCTION: SHH360 0x82d4e9b0 // FUNCTION: SHH360 0x82d4fb08









short sq_idx_NDL_R1_Elevator;
SCRIPT_SEQUENCE(seq_NDL_R1_Elevator, char_script_Needler, "NDL_R1_Elevator", sq_idx_NDL_R1_Elevator) // FUNCTION: SHH 0x10a02970 // FUNCTION: SHH360 0x82d4fb58

SCRIPT_SEQUENCE_INIT(seq_NDL_R1_Elevator) // FUNCTION: SHH 0x10a029c0 // FUNCTION: SHH360 0x82d4f468
	m_defaultCategory.Set(_sqcat_jump);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Elevator_R1";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_R1_Elevator) // FUNCTION: SHH 0x10a02a10 // FUNCTION: SHH360 0x82d4f4a8
	SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_Elevator, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a02ad0 // FUNCTION: SHH360 0x82d4e9b8
	SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_Elevator, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10a02af0 // FUNCTION: SHH360 0x82d4e9c0


	SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_Elevator, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Elev_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a02b20 // FUNCTION: SHH360 0x82d4e9d8


	SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_Elevator, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a02b50 // FUNCTION: SHH360 0x82d4e9f8
SCRIPT_SEQUENCE_TICK(seq_NDL_R1_Elevator, char_script_Needler) // FUNCTION: SHH 0x10a02b70 // FUNCTION: SHH360 0x82d4ea00

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R1_Elevator) // FUNCTION: SHH360 0x82d4fbc0



short sq_idx_NDL_Elev_Breakthrough_Attempt;
SCRIPT_SEQUENCE(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, "NDL_Elev_Breakthrough_Attempt", sq_idx_NDL_Elev_Breakthrough_Attempt) // FUNCTION: SHH 0x10a02ba0 // FUNCTION: SHH360 0x82d4fc10

SCRIPT_SEQUENCE_INIT(seq_NDL_Elev_Breakthrough_Attempt) // FUNCTION: SHH 0x10a02bf0 // FUNCTION: SHH360 0x82d4f580
	m_defaultCategory.Set(_sqcat_jump);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ndl_elevator_wall_break_through";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Elev_Breakthrough_Attempt) // FUNCTION: SHH 0x10a02c40 // FUNCTION: SHH360 0x82d4f5c0

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a02ed0 // FUNCTION: SHH360 0x82d4ea08
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Elev_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a02ef0 // FUNCTION: SHH360 0x82d4ea10


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x10a02f20 // FUNCTION: SHH360 0x82d4ea30
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(31, 31, 0), c.FX_ScreenShake(0, 0.2f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x10a02f40 // FUNCTION: SHH360 0x82d4ea38

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(32, 81, -1), ) // FUNCTION: SHH 0x10a02f90 // FUNCTION: SHH360 0x82d4ea60
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(82, 82, 0), c.FX_ScreenShake(0, 0.4f, 6.0f, 25.0f, 0.2f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 1.0f, 1.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a02fb0 // FUNCTION: SHH360 0x82d4ea68



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(83, 85, -1), ) // FUNCTION: SHH 0x10a030c0 // FUNCTION: SHH360 0x82d4eb60
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(86, 86, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftFoot); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightBlade); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightFoot);) // FUNCTION: SHH 0x10a030e0 // FUNCTION: SHH360 0x82d4eb68


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler, TFrameRangeCondition condition(87, -1, -1), ) // FUNCTION: SHH 0x10a03190 // FUNCTION: SHH360 0x82d4ec00
SCRIPT_SEQUENCE_TICK(seq_NDL_Elev_Breakthrough_Attempt, char_script_Needler) // FUNCTION: SHH 0x10a031b0 // FUNCTION: SHH360 0x82d4ec08

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Elev_Breakthrough_Attempt) // FUNCTION: SHH360 0x82d4fc78

// FUNCTION: SHH360 0x831bff70 static ??__Eseq_NDL_IMS_Elev_JumpSide_inst@seq_NDL_IMS_Elev_JumpSide_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bffe8 static ??__Eseq_NDL_IMS_Elev_JumpFront_inst@seq_NDL_IMS_Elev_JumpFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0060 static ??__Eseq_NDL_Elev_Idle_inst@seq_NDL_Elev_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c00d8 static ??__Eseq_NDL_Elev_StabL_inst@seq_NDL_Elev_StabL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0150 static ??__Eseq_NDL_Elev_StabF_inst@seq_NDL_Elev_StabF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c01c8 static ??__Eseq_NDL_R1_Elevator_inst@seq_NDL_R1_Elevator_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0240 static ??__Eseq_NDL_Elev_Breakthrough_Attempt_inst@seq_NDL_Elev_Breakthrough_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9468 static ??__Fseq_NDL_IMS_Elev_JumpSide_inst@seq_NDL_IMS_Elev_JumpSide_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f94c0 static ??__Fseq_NDL_IMS_Elev_JumpFront_inst@seq_NDL_IMS_Elev_JumpFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9518 static ??__Fseq_NDL_Elev_Idle_inst@seq_NDL_Elev_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9570 static ??__Fseq_NDL_Elev_StabL_inst@seq_NDL_Elev_StabL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f95c8 static ??__Fseq_NDL_Elev_StabF_inst@seq_NDL_Elev_StabF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9620 static ??__Fseq_NDL_R1_Elevator_inst@seq_NDL_R1_Elevator_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f9678 static ??__Fseq_NDL_Elev_Breakthrough_Attempt_inst@seq_NDL_Elev_Breakthrough_Attempt_namespace@@YAXXZ
