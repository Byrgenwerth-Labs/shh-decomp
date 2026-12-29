// SHV_Asphyxia_SeqNav.cpp
#include "SHV_AsphyxiaCharacter.h"
#include "AutoGenCharSeq.h"
#include "StdMathTrig.h"








short sq_idx_Asph_Idle;
SCRIPT_SEQUENCE(seq_Asph_Idle, char_script_Asphyxia, "Asph_Idle", sq_idx_Asph_Idle) // FUNCTION: SHH 0x10a81ec0 // FUNCTION: SHH360 0x82dab3b0

SCRIPT_SEQUENCE_INIT(seq_Asph_Idle) // FUNCTION: SHH 0x10a81f10 // FUNCTION: SHH360 0x82da9680
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Asph_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Idle) // FUNCTION: SHH 0x10a81f40 // FUNCTION: SHH360 0x82da96a8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a82000 // FUNCTION: SHH360 0x82da8ad8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 0.5f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a82020 // FUNCTION: SHH360 0x82da8ae0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a82060 // FUNCTION: SHH360 0x82da8b08


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82080 // FUNCTION: SHH360 0x82da8b18
SCRIPT_SEQUENCE_TICK(seq_Asph_Idle, char_script_Asphyxia) // FUNCTION: SHH 0x10a820a0 // FUNCTION: SHH360 0x82da8b20

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Idle) // FUNCTION: SHH360 0x82daaa08
short sq_idx_Asph_Hand_Layer;
SCRIPT_SEQUENCE(seq_Asph_Hand_Layer, char_script_Asphyxia, "Asph_Hand_Layer", sq_idx_Asph_Hand_Layer) // FUNCTION: SHH 0x10a820d0 // FUNCTION: SHH360 0x82daaa58
SCRIPT_SEQUENCE_INIT(seq_Asph_Hand_Layer) // FUNCTION: SHH 0x10a82120 // FUNCTION: SHH360 0x82da9780
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_boneGroup = 19;
	m_animName = "Asph_Fingers";
SCRIPT_SEQUENCE_EVENTS(seq_Asph_Hand_Layer) // FUNCTION: SHH 0x10a82160 // FUNCTION: SHH360 0x82da97b0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Hand_Layer, char_script_Asphyxia, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Asph_Hand_Layer, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a821e0 // FUNCTION: SHH 0x10a82200 // FUNCTION: SHH360 0x82da8b28 // FUNCTION: SHH360 0x82da8b30
SCRIPT_SEQUENCE_TICK(seq_Asph_Hand_Layer, char_script_Asphyxia) // FUNCTION: SHH 0x10a82220 // FUNCTION: SHH360 0x82da8b38
SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Hand_Layer) // FUNCTION: SHH360 0x82daaac0




short sq_idx_Asph_WalkF;
SCRIPT_SEQUENCE(seq_Asph_WalkF, char_script_Asphyxia, "Asph_WalkF", sq_idx_Asph_WalkF) // FUNCTION: SHH 0x10a82250 // FUNCTION: SHH360 0x82daab10

SCRIPT_SEQUENCE_INIT(seq_Asph_WalkF) // FUNCTION: SHH 0x10a822a0 // FUNCTION: SHH360 0x82da9858
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "Asph_Walk_F";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_WalkF) // FUNCTION: SHH 0x10a822e0 // FUNCTION: SHH360 0x82da9880
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a823a0 // FUNCTION: SHH360 0x82da8b40
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 0.2f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a823c0 // FUNCTION: SHH360 0x82da8b48

	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a82400 // FUNCTION: SHH360 0x82da8b70


	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82420 // FUNCTION: SHH360 0x82da8b80
SCRIPT_SEQUENCE_TICK(seq_Asph_WalkF, char_script_Asphyxia) // FUNCTION: SHH 0x10a82440 // FUNCTION: SHH360 0x82da8b88

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_WalkF) // FUNCTION: SHH360 0x82daab78
short sq_idx_Asph_WalkF_Head;
SCRIPT_SEQUENCE(seq_Asph_WalkF_Head, char_script_Asphyxia, "Asph_WalkF_Head", sq_idx_Asph_WalkF_Head) // FUNCTION: SHH 0x10a82470 // FUNCTION: SHH360 0x82daabc8
SCRIPT_SEQUENCE_INIT(seq_Asph_WalkF_Head) // FUNCTION: SHH 0x10a824c0 // FUNCTION: SHH360 0x82da9958
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "Asph_Walk_F_Head";
	m_boneGroup = 1;
SCRIPT_SEQUENCE_EVENTS(seq_Asph_WalkF_Head) // FUNCTION: SHH 0x10a82500 // FUNCTION: SHH360 0x82da9988
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Head, char_script_Asphyxia, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Head, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82580 // FUNCTION: SHH 0x10a825a0 // FUNCTION: SHH360 0x82da8b90 // FUNCTION: SHH360 0x82da8b98
SCRIPT_SEQUENCE_TICK(seq_Asph_WalkF_Head, char_script_Asphyxia) // FUNCTION: SHH 0x10a825c0 // FUNCTION: SHH360 0x82da8ba0
SCRIPT_SEQUENCE_INSTANCE(seq_Asph_WalkF_Head) // FUNCTION: SHH360 0x82daac30



short sq_idx_Asph_WalkB;
SCRIPT_SEQUENCE(seq_Asph_WalkB, char_script_Asphyxia, "Asph_WalkB", sq_idx_Asph_WalkB) // FUNCTION: SHH 0x10a825f0 // FUNCTION: SHH360 0x82daac80

SCRIPT_SEQUENCE_INIT(seq_Asph_WalkB) // FUNCTION: SHH 0x10a82640 // FUNCTION: SHH360 0x82da9a30
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Asph_Walk_B";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_WalkB) // FUNCTION: SHH 0x10a82680 // FUNCTION: SHH360 0x82da9a58
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a82700 // FUNCTION: SHH360 0x82da8ba8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82720 // FUNCTION: SHH360 0x82da8bb0
SCRIPT_SEQUENCE_TICK(seq_Asph_WalkB, char_script_Asphyxia) // FUNCTION: SHH 0x10a82740 // FUNCTION: SHH360 0x82da8bb8

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_WalkB) // FUNCTION: SHH360 0x82daace8
short sq_idx_Asph_WalkB_Head;
SCRIPT_SEQUENCE(seq_Asph_WalkB_Head, char_script_Asphyxia, "Asph_WalkB_Head", sq_idx_Asph_WalkB_Head) // FUNCTION: SHH 0x10a82770 // FUNCTION: SHH360 0x82daad38
SCRIPT_SEQUENCE_INIT(seq_Asph_WalkB_Head) // FUNCTION: SHH 0x10a827c0 // FUNCTION: SHH360 0x82da9b00
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_boneGroup = 1;
	m_animName = "Asph_Walk_B_Head";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_WalkB_Head) // FUNCTION: SHH 0x10a82810 // FUNCTION: SHH360 0x82da9b40
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB_Head, char_script_Asphyxia, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB_Head, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82890 // FUNCTION: SHH 0x10a828b0 // FUNCTION: SHH360 0x82da8bc0 // FUNCTION: SHH360 0x82da8bc8
SCRIPT_SEQUENCE_TICK(seq_Asph_WalkB_Head, char_script_Asphyxia) // FUNCTION: SHH 0x10a828d0 // FUNCTION: SHH360 0x82da8bd0
SCRIPT_SEQUENCE_INSTANCE(seq_Asph_WalkB_Head) // FUNCTION: SHH360 0x82daada0




short sq_idx_Asph_WalkF_Forced;
SCRIPT_SEQUENCE(seq_Asph_WalkF_Forced, char_script_Asphyxia, "Asph_WalkF_Forced", sq_idx_Asph_WalkF_Forced) // FUNCTION: SHH 0x10a82900 // FUNCTION: SHH360 0x82daadf0

SCRIPT_SEQUENCE_INIT(seq_Asph_WalkF_Forced) // FUNCTION: SHH 0x10a82950 // FUNCTION: SHH360 0x82da9be8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_Walk_F";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_WalkF_Forced) // FUNCTION: SHH 0x10a82990 // FUNCTION: SHH360 0x82da9c20
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Forced, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a82a70 // FUNCTION: SHH360 0x82da8bd8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Forced, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 0.2f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a82a90 // FUNCTION: SHH360 0x82da8be0

	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Forced, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a82ad0 // FUNCTION: SHH360 0x82da8c08


	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Forced, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		if (c.TargetInFOV(180.0f, 4, false, c.stalkTarget)) c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a82af0 // FUNCTION: SHH360 0x82da8c18


	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkF_Forced, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82b40 // FUNCTION: SHH360 0x82da8c78
SCRIPT_SEQUENCE_TICK(seq_Asph_WalkF_Forced, char_script_Asphyxia) // FUNCTION: SHH 0x10a82b60 // FUNCTION: SHH360 0x82da8c80
	c.Rotate_FacePlayer(350.0f, 0, 0.0f); if (c.bStageMelee) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_SlashL, 0, 10, false, 24); } else { if (c.bStageScream) { if (c.bScreamHit) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_OverheadSmash, 0, 10, false, 24); } else { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_Grab_Attempt, 0, 10, false, 24); } } }

















SCRIPT_SEQUENCE_INSTANCE(seq_Asph_WalkF_Forced) // FUNCTION: SHH360 0x82daae58




short sq_idx_Asph_WalkB_Forced;
SCRIPT_SEQUENCE(seq_Asph_WalkB_Forced, char_script_Asphyxia, "Asph_WalkB_Forced", sq_idx_Asph_WalkB_Forced) // FUNCTION: SHH 0x10a82c50 // FUNCTION: SHH360 0x82daaea8

SCRIPT_SEQUENCE_INIT(seq_Asph_WalkB_Forced) // FUNCTION: SHH 0x10a82ca0 // FUNCTION: SHH360 0x82da9d10
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_Walk_B";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_WalkB_Forced) // FUNCTION: SHH 0x10a82ce0 // FUNCTION: SHH360 0x82da9d48
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB_Forced, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a82d80 // FUNCTION: SHH360 0x82da8d50
	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB_Forced, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_Taunt3, 0, 10, false);) // FUNCTION: SHH 0x10a82da0 // FUNCTION: SHH360 0x82da8d58



	SCRIPT_SEQUENCE_EVENT(seq_Asph_WalkB_Forced, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a82dd0 // FUNCTION: SHH360 0x82da8d78
SCRIPT_SEQUENCE_TICK(seq_Asph_WalkB_Forced, char_script_Asphyxia) // FUNCTION: SHH 0x10a82df0 // FUNCTION: SHH360 0x82da8d80
	c.Rotate_FacePlayer(350.0f, 0, 0.0f);
	if (c.Target_DistanceBeyond(175.0f, c.stalkTarget)) c.Blend(sq_idx_Asph_Taunt3, 0, 10, false);

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_WalkB_Forced) // FUNCTION: SHH360 0x82daaf10




short sq_idx_Asph_TurnL;
SCRIPT_SEQUENCE(seq_Asph_TurnL, char_script_Asphyxia, "Asph_TurnL", sq_idx_Asph_TurnL) // FUNCTION: SHH 0x10a82e70 // FUNCTION: SHH360 0x82daaf60

SCRIPT_SEQUENCE_INIT(seq_Asph_TurnL) // FUNCTION: SHH 0x10a82ec0 // FUNCTION: SHH360 0x82da9e08
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Asph_Turn_L";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_TurnL) // FUNCTION: SHH 0x10a82f00 // FUNCTION: SHH360 0x82da9e40
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnL, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a82fc0 // FUNCTION: SHH360 0x82da8e08
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnL, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), TVector vFacing; c.AI_GetFacingToTarget(vFacing); c.fTurnOffset = MAbs(c.AI_GetAngleToFacing(vFacing));) // FUNCTION: SHH 0x10a82fe0 // FUNCTION: SHH360 0x82da8e10




	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnL, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a83070 // FUNCTION: SHH360 0x82da8e60


	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnL, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), c.Rotate(((c.fTurnOffset - 90.0f) / 40.0f));) // FUNCTION: SHH 0x10a830a0 // FUNCTION: SHH360 0x82da8e70

SCRIPT_SEQUENCE_TICK(seq_Asph_TurnL, char_script_Asphyxia) // FUNCTION: SHH 0x10a830f0 // FUNCTION: SHH360 0x82da8e98

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_TurnL) // FUNCTION: SHH360 0x82daafc8




short sq_idx_Asph_TurnR;
SCRIPT_SEQUENCE(seq_Asph_TurnR, char_script_Asphyxia, "Asph_TurnR", sq_idx_Asph_TurnR) // FUNCTION: SHH 0x10a83120 // FUNCTION: SHH360 0x82dab018

SCRIPT_SEQUENCE_INIT(seq_Asph_TurnR) // FUNCTION: SHH 0x10a83170 // FUNCTION: SHH360 0x82da9f18
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Asph_Turn_R";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_TurnR) // FUNCTION: SHH 0x10a831b0 // FUNCTION: SHH360 0x82da9f50
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnR, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a83270 // FUNCTION: SHH360 0x82da8ea0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnR, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), TVector vFacing; c.AI_GetFacingToTarget(vFacing); c.fTurnOffset = MAbs(c.AI_GetAngleToFacing(vFacing));) // FUNCTION: SHH 0x10a83290 // FUNCTION: SHH360 0x82da8ea8




	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnR, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a83320 // FUNCTION: SHH360 0x82da8ef8


	SCRIPT_SEQUENCE_EVENT(seq_Asph_TurnR, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), c.Rotate((-((c.fTurnOffset - 90.0f)) / 40.0f));) // FUNCTION: SHH 0x10a83350 // FUNCTION: SHH360 0x82da8f08

SCRIPT_SEQUENCE_TICK(seq_Asph_TurnR, char_script_Asphyxia) // FUNCTION: SHH 0x10a833a0 // FUNCTION: SHH360 0x82da8f30

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_TurnR) // FUNCTION: SHH360 0x82dab080




short sq_idx_Asph_Taunt;
SCRIPT_SEQUENCE(seq_Asph_Taunt, char_script_Asphyxia, "Asph_Taunt", sq_idx_Asph_Taunt) // FUNCTION: SHH 0x10a833d0 // FUNCTION: SHH360 0x82dab0d0

SCRIPT_SEQUENCE_INIT(seq_Asph_Taunt) // FUNCTION: SHH 0x10a83420 // FUNCTION: SHH360 0x82daa028
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);

	m_animName = "Asph_Taunt";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Taunt) // FUNCTION: SHH 0x10a83460 // FUNCTION: SHH360 0x82daa060
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a83730 // FUNCTION: SHH360 0x82da8f38
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 1.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a83750 // FUNCTION: SHH360 0x82da8f40


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.FX_SendEvent(c.fxAsphAttackEvent, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10a83790 // FUNCTION: SHH360 0x82da8f68



	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_WalkF_Forced, 0, 10, false);) // FUNCTION: SHH 0x10a837d0 // FUNCTION: SHH360 0x82da8fb0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10a83800 // FUNCTION: SHH360 0x82da8fd0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(20, 20, 0), c.FX_SpawnTransient(c.fxAsphAttackEvent, TIDStringLiteral("IDS_FX_ASPHYXIA_COUGH")); c.FX_AttachBone(c.fxAsphAttackEvent, TIDStringLiteral("jaw"), true, 0); c.FX_SendEvent(c.fxAsphAttackEvent, PEM_TRIGGER);) // FUNCTION: SHH 0x10a83820 // FUNCTION: SHH360 0x82da8fd8

	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(21, 54, -1), ) // FUNCTION: SHH 0x10a83900 // FUNCTION: SHH360 0x82da9078
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(55, 55, 0), c.FX_SendEvent(c.fxAsphAttackEvent, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10a83920 // FUNCTION: SHH360 0x82da9080

	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(56, 69, -1), ) // FUNCTION: SHH 0x10a83950 // FUNCTION: SHH360 0x82da9090
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(70, 70, 0), if (c.Target_DistanceWithin(200.0f, c.stalkTarget)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_Scream, 0, 10, false, 24); }) // FUNCTION: SHH 0x10a83970 // FUNCTION: SHH360 0x82da9098

	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt, char_script_Asphyxia, TFrameRangeCondition condition(71, -1, -1), ) // FUNCTION: SHH 0x10a839e0 // FUNCTION: SHH360 0x82da9128
SCRIPT_SEQUENCE_TICK(seq_Asph_Taunt, char_script_Asphyxia) // FUNCTION: SHH 0x10a83a00 // FUNCTION: SHH360 0x82da9130
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Taunt) // FUNCTION: SHH360 0x82dab138




short sq_idx_Asph_Taunt2;
SCRIPT_SEQUENCE(seq_Asph_Taunt2, char_script_Asphyxia, "Asph_Taunt2", sq_idx_Asph_Taunt2) // FUNCTION: SHH 0x10a83a50 // FUNCTION: SHH360 0x82dab188

SCRIPT_SEQUENCE_INIT(seq_Asph_Taunt2) // FUNCTION: SHH 0x10a83aa0 // FUNCTION: SHH360 0x82daa2f8
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_Taunt_V2";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Taunt2) // FUNCTION: SHH 0x10a83ae0 // FUNCTION: SHH360 0x82daa320
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a83c60 // FUNCTION: SHH360 0x82da9180
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(5, 1.0f, 0.0f, 0, false, 536870912);

		c.iAttackDelay = 0;) // FUNCTION: SHH 0x10a83c80 // FUNCTION: SHH360 0x82da9188
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a83cd0 // FUNCTION: SHH360 0x82da91e0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a83cf0 // FUNCTION: SHH360 0x82da91f0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x10a83d20 // FUNCTION: SHH360 0x82da9200
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TFrameRangeCondition condition(65, 65, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_TailWhip, 0, 10, false, 24);) // FUNCTION: SHH 0x10a83d40 // FUNCTION: SHH360 0x82da9208

	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt2, char_script_Asphyxia, TFrameRangeCondition condition(66, -1, -1), ) // FUNCTION: SHH 0x10a83d80 // FUNCTION: SHH360 0x82da9278
SCRIPT_SEQUENCE_TICK(seq_Asph_Taunt2, char_script_Asphyxia) // FUNCTION: SHH 0x10a83da0 // FUNCTION: SHH360 0x82da9280
	if (c.TargetInFOV(120.0f, 0, false, c.stalkTarget)) c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Taunt2) // FUNCTION: SHH360 0x82dab1f0



short sq_idx_Asph_Taunt3;
SCRIPT_SEQUENCE(seq_Asph_Taunt3, char_script_Asphyxia, "Asph_Taunt3", sq_idx_Asph_Taunt3) // FUNCTION: SHH 0x10a83e20 // FUNCTION: SHH360 0x82dab240

SCRIPT_SEQUENCE_INIT(seq_Asph_Taunt3) // FUNCTION: SHH 0x10a83e70 // FUNCTION: SHH360 0x82daa490
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);

	m_animName = "Asph_Taunt_V3";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Taunt3) // FUNCTION: SHH 0x10a83eb0 // FUNCTION: SHH360 0x82daa4c8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a84030 // FUNCTION: SHH360 0x82da92f8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(5, 1.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a84050 // FUNCTION: SHH360 0x82da9300


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a84090 // FUNCTION: SHH360 0x82da9328


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_WalkF_Forced, 0, 10, false);) // FUNCTION: SHH 0x10a840b0 // FUNCTION: SHH360 0x82da9338


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TFrameRangeCondition condition(0, 69, -1), ) // FUNCTION: SHH 0x10a840e0 // FUNCTION: SHH360 0x82da9358
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TFrameRangeCondition condition(70, 70, 0), if (c.Target_DistanceWithin(100.0f, c.stalkTarget)) { if (c.bStageScream) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_Grab_Attempt, 0, 10, false, 24); } else { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_SlashL, 0, 10, false, 24); } }) // FUNCTION: SHH 0x10a84100 // FUNCTION: SHH360 0x82da9360











	SCRIPT_SEQUENCE_EVENT(seq_Asph_Taunt3, char_script_Asphyxia, TFrameRangeCondition condition(71, -1, -1), ) // FUNCTION: SHH 0x10a841a0 // FUNCTION: SHH360 0x82da9408
SCRIPT_SEQUENCE_TICK(seq_Asph_Taunt3, char_script_Asphyxia) // FUNCTION: SHH 0x10a841c0 // FUNCTION: SHH360 0x82da9410
	c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 0.0f);

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Taunt3) // FUNCTION: SHH360 0x82dab2a8




short sq_idx_Asph_Idle_Forced;
SCRIPT_SEQUENCE(seq_Asph_Idle_Forced, char_script_Asphyxia, "Asph_Idle_Forced", sq_idx_Asph_Idle_Forced) // FUNCTION: SHH 0x10a84210 // FUNCTION: SHH360 0x82dab2f8

SCRIPT_SEQUENCE_INIT(seq_Asph_Idle_Forced) // FUNCTION: SHH 0x10a84260 // FUNCTION: SHH360 0x82daa638
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_Idle";
	m_speed = 2.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_Idle_Forced) // FUNCTION: SHH 0x10a842b0 // FUNCTION: SHH360 0x82daa678
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a84680 // FUNCTION: SHH360 0x82da9460
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_Taunt2, 0, 10, false);) // FUNCTION: SHH 0x10a846a0 // FUNCTION: SHH360 0x82da9468


	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10a846d0 // FUNCTION: SHH360 0x82da9488
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(50, 50, 0), if (c.iSuccessfulDodges <= 1) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); c.iSuccessfulDodges = 0; }) // FUNCTION: SHH 0x10a846f0 // FUNCTION: SHH360 0x82da9490





	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(51, 99, -1), ) // FUNCTION: SHH 0x10a84740 // FUNCTION: SHH360 0x82da94e8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(100, 100, 0), ) // FUNCTION: SHH 0x10a84760 // FUNCTION: SHH360 0x82da94f0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(101, 149, -1), ) // FUNCTION: SHH 0x10a84780 // FUNCTION: SHH360 0x82da94f8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(150, 150, 0), if (c.iSuccessfulDodges <= 2) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); c.iSuccessfulDodges = 0; }) // FUNCTION: SHH 0x10a847a0 // FUNCTION: SHH360 0x82da9500





	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(151, 199, -1), ) // FUNCTION: SHH 0x10a847f0 // FUNCTION: SHH360 0x82da9558





	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(200, 200, 0), ) // FUNCTION: SHH 0x10a84810 // FUNCTION: SHH360 0x82da9560
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(201, 299, -1), ) // FUNCTION: SHH 0x10a84830 // FUNCTION: SHH360 0x82da9568
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(300, 300, 0), if (c.iSuccessfulDodges <= 3) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); c.iSuccessfulDodges = 0; }) // FUNCTION: SHH 0x10a84850 // FUNCTION: SHH360 0x82da9570





	SCRIPT_SEQUENCE_EVENT(seq_Asph_Idle_Forced, char_script_Asphyxia, TFrameRangeCondition condition(301, -1, -1), ) // FUNCTION: SHH 0x10a848a0 // FUNCTION: SHH360 0x82da95c8
SCRIPT_SEQUENCE_TICK(seq_Asph_Idle_Forced, char_script_Asphyxia) // FUNCTION: SHH 0x10a848c0 // FUNCTION: SHH360 0x82da95d0
	if (c.TargetInFOV(200.0f, 4, false, c.stalkTarget)) c.Blend(sq_idx_Asph_Taunt2, 0, 10, false);
	if (c.Target_DistanceBeyond(175.0f, c.stalkTarget)) c.Blend(sq_idx_Asph_Taunt3, 0, 10, false);



SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Idle_Forced) // FUNCTION: SHH360 0x82dab360

// FUNCTION: SHH360 0x831ca290 static ??__Eseq_Asph_Idle_inst@seq_Asph_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca308 static ??__Eseq_Asph_Hand_Layer_inst@seq_Asph_Hand_Layer_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca380 static ??__Eseq_Asph_WalkF_inst@seq_Asph_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca3f8 static ??__Eseq_Asph_WalkF_Head_inst@seq_Asph_WalkF_Head_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca470 static ??__Eseq_Asph_WalkB_inst@seq_Asph_WalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca4e8 static ??__Eseq_Asph_WalkB_Head_inst@seq_Asph_WalkB_Head_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca560 static ??__Eseq_Asph_WalkF_Forced_inst@seq_Asph_WalkF_Forced_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca5d8 static ??__Eseq_Asph_WalkB_Forced_inst@seq_Asph_WalkB_Forced_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca650 static ??__Eseq_Asph_TurnL_inst@seq_Asph_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca6c8 static ??__Eseq_Asph_TurnR_inst@seq_Asph_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca740 static ??__Eseq_Asph_Taunt_inst@seq_Asph_Taunt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca7b8 static ??__Eseq_Asph_Taunt2_inst@seq_Asph_Taunt2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca830 static ??__Eseq_Asph_Taunt3_inst@seq_Asph_Taunt3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca8a8 static ??__Eseq_Asph_Idle_Forced_inst@seq_Asph_Idle_Forced_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300b50 static ??__Fseq_Asph_Idle_inst@seq_Asph_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300ba8 static ??__Fseq_Asph_Hand_Layer_inst@seq_Asph_Hand_Layer_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300c00 static ??__Fseq_Asph_WalkF_inst@seq_Asph_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300c58 static ??__Fseq_Asph_WalkF_Head_inst@seq_Asph_WalkF_Head_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300cb0 static ??__Fseq_Asph_WalkB_inst@seq_Asph_WalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300d08 static ??__Fseq_Asph_WalkB_Head_inst@seq_Asph_WalkB_Head_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300d60 static ??__Fseq_Asph_WalkF_Forced_inst@seq_Asph_WalkF_Forced_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300db8 static ??__Fseq_Asph_WalkB_Forced_inst@seq_Asph_WalkB_Forced_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300e10 static ??__Fseq_Asph_TurnL_inst@seq_Asph_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300e68 static ??__Fseq_Asph_TurnR_inst@seq_Asph_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300ec0 static ??__Fseq_Asph_Taunt_inst@seq_Asph_Taunt_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300f18 static ??__Fseq_Asph_Taunt2_inst@seq_Asph_Taunt2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300f70 static ??__Fseq_Asph_Taunt3_inst@seq_Asph_Taunt3_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300fc8 static ??__Fseq_Asph_Idle_Forced_inst@seq_Asph_Idle_Forced_namespace@@YAXXZ
