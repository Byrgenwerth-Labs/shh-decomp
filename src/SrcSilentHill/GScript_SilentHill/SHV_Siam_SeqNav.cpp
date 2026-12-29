// SHV_Siam_SeqNav.cpp
#include "SHV_SiamCharacter.h"
#include "AutoGenCharSeq.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"










short sq_idx_SAM_Idle;
SCRIPT_SEQUENCE(seq_SAM_Idle, char_script_Siam, "SAM_Idle", sq_idx_SAM_Idle) // FUNCTION: SHH 0x10a4b3e0 // FUNCTION: SHH360 0x82d86648

SCRIPT_SEQUENCE_INIT(seq_SAM_Idle) // FUNCTION: SHH 0x10a4b430 // FUNCTION: SHH360 0x82d835a8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "SAM_Stalk_Idle";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_Idle) // FUNCTION: SHH 0x10a4b470 // FUNCTION: SHH360 0x82d835e0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Idle, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a4b4f0 // FUNCTION: SHH360 0x82d82a88
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Idle, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a4b510 // FUNCTION: SHH360 0x82d82a90
SCRIPT_SEQUENCE_TICK(seq_SAM_Idle, char_script_Siam) // FUNCTION: SHH 0x10a4b530 // FUNCTION: SHH360 0x82d82a98

SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Idle) // FUNCTION: SHH360 0x82d85908

















short sq_idx_SAM_Fidget_LookL;
SCRIPT_SEQUENCE(seq_SAM_Fidget_LookL, char_script_Siam, "SAM_Fidget_LookL", sq_idx_SAM_Fidget_LookL) SCRIPT_SEQUENCE_INIT(seq_SAM_Fidget_LookL) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "SAM_Fidget_LookL"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_Fidget_LookL) SCRIPT_SEQUENCE_EVENT(seq_SAM_Fidget_LookL, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Fidget_LookL, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Fidget_LookL, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_Fidget_LookL, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Fidget_LookL) short sq_idx_SAM_Fidget_LookR; // FUNCTION: SHH 0x10a4b560 // FUNCTION: SHH 0x10a4b5b0 // FUNCTION: SHH 0x10a4b5e0 // FUNCTION: SHH 0x10a4b680 // FUNCTION: SHH 0x10a4b6a0 // FUNCTION: SHH 0x10a4b6d0 // FUNCTION: SHH 0x10a4b6f0 // FUNCTION: SHH360 0x82d85958 // FUNCTION: SHH360 0x82d83688 // FUNCTION: SHH360 0x82d836b0 // FUNCTION: SHH360 0x82d82aa0 // FUNCTION: SHH360 0x82d82aa8 // FUNCTION: SHH360 0x82d82ab8 // FUNCTION: SHH360 0x82d82ac0 // FUNCTION: SHH360 0x82d859c0
SCRIPT_SEQUENCE(seq_SAM_Fidget_LookR, char_script_Siam, "SAM_Fidget_LookR", sq_idx_SAM_Fidget_LookR) SCRIPT_SEQUENCE_INIT(seq_SAM_Fidget_LookR) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "SAM_Fidget_LookR"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_Fidget_LookR) SCRIPT_SEQUENCE_EVENT(seq_SAM_Fidget_LookR, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Fidget_LookR, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Fidget_LookR, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_Fidget_LookR, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Fidget_LookR) short sq_idx_SAM_Taunt_Bob; // FUNCTION: SHH 0x10a4b720 // FUNCTION: SHH 0x10a4b770 // FUNCTION: SHH 0x10a4b7a0 // FUNCTION: SHH 0x10a4b840 // FUNCTION: SHH 0x10a4b860 // FUNCTION: SHH 0x10a4b890 // FUNCTION: SHH 0x10a4b8b0 // FUNCTION: SHH360 0x82d85a10 // FUNCTION: SHH360 0x82d83770 // FUNCTION: SHH360 0x82d83798 // FUNCTION: SHH360 0x82d82ac8 // FUNCTION: SHH360 0x82d82ad0 // FUNCTION: SHH360 0x82d82ae0 // FUNCTION: SHH360 0x82d82ae8 // FUNCTION: SHH360 0x82d85a78
SCRIPT_SEQUENCE(seq_SAM_Taunt_Bob, char_script_Siam, "SAM_Taunt_Bob", sq_idx_SAM_Taunt_Bob) SCRIPT_SEQUENCE_INIT(seq_SAM_Taunt_Bob) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "SAM_Stalk_Idle2"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_Taunt_Bob) SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Bob, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Bob, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Bob, char_script_Siam, TFrameRangeCondition condition(0, 120, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_Taunt_Bob, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Taunt_Bob) // FUNCTION: SHH 0x10a4b8e0 // FUNCTION: SHH 0x10a4b930 // FUNCTION: SHH 0x10a4b960 // FUNCTION: SHH 0x10a4ba00 // FUNCTION: SHH 0x10a4ba20 // FUNCTION: SHH 0x10a4ba50 // FUNCTION: SHH 0x10a4ba70 // FUNCTION: SHH360 0x82d85ac8 // FUNCTION: SHH360 0x82d83858 // FUNCTION: SHH360 0x82d83880 // FUNCTION: SHH360 0x82d82af0 // FUNCTION: SHH360 0x82d82af8 // FUNCTION: SHH360 0x82d82b08 // FUNCTION: SHH360 0x82d82b10 // FUNCTION: SHH360 0x82d85b30




short sq_idx_SAM_Taunt_Pound;
SCRIPT_SEQUENCE(seq_SAM_Taunt_Pound, char_script_Siam, "SAM_Taunt_Pound", sq_idx_SAM_Taunt_Pound) // FUNCTION: SHH 0x10a4baa0 // FUNCTION: SHH360 0x82d85b80
SCRIPT_SEQUENCE_INIT(seq_SAM_Taunt_Pound) // FUNCTION: SHH 0x10a4baf0 // FUNCTION: SHH360 0x82d83948
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "SAM_fidget_poundb";

SCRIPT_SEQUENCE_EVENTS(seq_SAM_Taunt_Pound) // FUNCTION: SHH 0x10a4bb20 // FUNCTION: SHH360 0x82d84d40
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a4bd30 // FUNCTION: SHH360 0x82d82b18
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSuperArmorValue = 1000; c.tSiamRetreatTime = 120; c.tTimeUntilArmorRestored = 120;) // FUNCTION: SHH 0x10a4bd50 // FUNCTION: SHH360 0x82d82b20




	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a4bda0 // FUNCTION: SHH360 0x82d82b70


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10a4bdd0 // FUNCTION: SHH360 0x82d82b80
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TFrameRangeCondition condition(36, 36, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f); c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x10a4bdf0 // FUNCTION: SHH360 0x82d83970


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TFrameRangeCondition condition(37, 74, -1), ) // FUNCTION: SHH 0x10a4c0a0 // FUNCTION: SHH360 0x82d82b88
	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TFrameRangeCondition condition(75, 75, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f); c.FX_ScreenShake(0, 0.4f, 5.0f, 20.0f, 0.2f);) // FUNCTION: SHH 0x10a4c0c0 // FUNCTION: SHH360 0x82d83ad0


	SCRIPT_SEQUENCE_EVENT(seq_SAM_Taunt_Pound, char_script_Siam, TFrameRangeCondition condition(76, -1, -1), ) // FUNCTION: SHH 0x10a4c370 // FUNCTION: SHH360 0x82d82b90
SCRIPT_SEQUENCE_TICK(seq_SAM_Taunt_Pound, char_script_Siam) // FUNCTION: SHH 0x10a4c390 // FUNCTION: SHH360 0x82d82b98

	if (c.Target_DistanceWithin(200.0f, -1)) c.BlendFromCommittedState(-1, -1);


SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Taunt_Pound) // FUNCTION: SHH360 0x82d85be8




























short sq_idx_SAM_TurnL_90;
SCRIPT_SEQUENCE(seq_SAM_TurnL_90, char_script_Siam, "SAM_TurnL_90", sq_idx_SAM_TurnL_90) SCRIPT_SEQUENCE_INIT(seq_SAM_TurnL_90) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "SAM_TurnL_90"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_TurnL_90) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TFrameRangeCondition condition(0, 58, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TFrameRangeCondition condition(59, 59, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_90, char_script_Siam, TFrameRangeCondition condition(60, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_TurnL_90, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_TurnL_90) short sq_idx_SAM_TurnR_90; // FUNCTION: SHH 0x10a4c3e0 // FUNCTION: SHH 0x10a4c430 // FUNCTION: SHH 0x10a4c460 // FUNCTION: SHH 0x10a4c5e0 // FUNCTION: SHH 0x10a4c600 // FUNCTION: SHH 0x10a4c620 // FUNCTION: SHH 0x10a4c640 // FUNCTION: SHH 0x10a4c670 // FUNCTION: SHH 0x10a4c690 // FUNCTION: SHH 0x10a4c910 // FUNCTION: SHH 0x10a4c930 // FUNCTION: SHH360 0x82d85c38 // FUNCTION: SHH360 0x82d83c30 // FUNCTION: SHH360 0x82d84f28 // FUNCTION: SHH360 0x82d82bf8 // FUNCTION: SHH360 0x82d82c00 // FUNCTION: SHH360 0x82d82c10 // FUNCTION: SHH360 0x82d82c20 // FUNCTION: SHH360 0x82d82c30 // FUNCTION: SHH360 0x82d83c50 // FUNCTION: SHH360 0x82d82c38 // FUNCTION: SHH360 0x82d82c40 // FUNCTION: SHH360 0x82d85ca0
SCRIPT_SEQUENCE(seq_SAM_TurnR_90, char_script_Siam, "SAM_TurnR_90", sq_idx_SAM_TurnR_90) SCRIPT_SEQUENCE_INIT(seq_SAM_TurnR_90) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "SAM_TurnR_90"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_TurnR_90) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TFrameRangeCondition condition(0, 59, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TFrameRangeCondition condition(60, 60, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_rightHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_rightHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_90, char_script_Siam, TFrameRangeCondition condition(61, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_TurnR_90, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_TurnR_90) short sq_idx_SAM_TurnL_180; // FUNCTION: SHH 0x10a4c960 // FUNCTION: SHH 0x10a4c9b0 // FUNCTION: SHH 0x10a4c9e0 // FUNCTION: SHH 0x10a4cb60 // FUNCTION: SHH 0x10a4cb80 // FUNCTION: SHH 0x10a4cba0 // FUNCTION: SHH 0x10a4cbc0 // FUNCTION: SHH 0x10a4cbf0 // FUNCTION: SHH 0x10a4cc10 // FUNCTION: SHH 0x10a4ce90 // FUNCTION: SHH 0x10a4ceb0 // FUNCTION: SHH360 0x82d85cf0 // FUNCTION: SHH360 0x82d83d88 // FUNCTION: SHH360 0x82d85098 // FUNCTION: SHH360 0x82d82c48 // FUNCTION: SHH360 0x82d82c50 // FUNCTION: SHH360 0x82d82c60 // FUNCTION: SHH360 0x82d82c70 // FUNCTION: SHH360 0x82d82c80 // FUNCTION: SHH360 0x82d83da8 // FUNCTION: SHH360 0x82d82c88 // FUNCTION: SHH360 0x82d82c90 // FUNCTION: SHH360 0x82d85d58
SCRIPT_SEQUENCE(seq_SAM_TurnL_180, char_script_Siam, "SAM_TurnL_180", sq_idx_SAM_TurnL_180) SCRIPT_SEQUENCE_INIT(seq_SAM_TurnL_180) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "SAM_TurnL_180"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_TurnL_180) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TFrameRangeCondition condition(0, 80, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TFrameRangeCondition condition(81, 81, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnL_180, char_script_Siam, TFrameRangeCondition condition(82, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_TurnL_180, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_TurnL_180) short sq_idx_SAM_TurnR_180; // FUNCTION: SHH 0x10a4cee0 // FUNCTION: SHH 0x10a4cf30 // FUNCTION: SHH 0x10a4cf60 // FUNCTION: SHH 0x10a4d0e0 // FUNCTION: SHH 0x10a4d100 // FUNCTION: SHH 0x10a4d120 // FUNCTION: SHH 0x10a4d140 // FUNCTION: SHH 0x10a4d170 // FUNCTION: SHH 0x10a4d190 // FUNCTION: SHH 0x10a4d410 // FUNCTION: SHH 0x10a4d430 // FUNCTION: SHH360 0x82d85da8 // FUNCTION: SHH360 0x82d83ee0 // FUNCTION: SHH360 0x82d85208 // FUNCTION: SHH360 0x82d82c98 // FUNCTION: SHH360 0x82d82ca0 // FUNCTION: SHH360 0x82d82cb0 // FUNCTION: SHH360 0x82d82cc0 // FUNCTION: SHH360 0x82d82cd0 // FUNCTION: SHH360 0x82d83f00 // FUNCTION: SHH360 0x82d82cd8 // FUNCTION: SHH360 0x82d82ce0 // FUNCTION: SHH360 0x82d85e10
SCRIPT_SEQUENCE(seq_SAM_TurnR_180, char_script_Siam, "SAM_TurnR_180", sq_idx_SAM_TurnR_180) SCRIPT_SEQUENCE_INIT(seq_SAM_TurnR_180) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "SAM_TurnR_180"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_TurnR_180) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bNMareInTurnSeq = true;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bNMareInTurnSeq = false;) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TFrameRangeCondition condition(0, 81, -1), ) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TFrameRangeCondition condition(82, 82, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_rightHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_rightHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) SCRIPT_SEQUENCE_EVENT(seq_SAM_TurnR_180, char_script_Siam, TFrameRangeCondition condition(83, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_TurnR_180, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_TurnR_180) // FUNCTION: SHH 0x10a4d460 // FUNCTION: SHH 0x10a4d4b0 // FUNCTION: SHH 0x10a4d4e0 // FUNCTION: SHH 0x10a4d660 // FUNCTION: SHH 0x10a4d680 // FUNCTION: SHH 0x10a4d6a0 // FUNCTION: SHH 0x10a4d6c0 // FUNCTION: SHH 0x10a4d6f0 // FUNCTION: SHH 0x10a4d710 // FUNCTION: SHH 0x10a4d990 // FUNCTION: SHH 0x10a4d9b0 // FUNCTION: SHH360 0x82d85e60 // FUNCTION: SHH360 0x82d84038 // FUNCTION: SHH360 0x82d85378 // FUNCTION: SHH360 0x82d82ce8 // FUNCTION: SHH360 0x82d82cf0 // FUNCTION: SHH360 0x82d82d00 // FUNCTION: SHH360 0x82d82d10 // FUNCTION: SHH360 0x82d82d20 // FUNCTION: SHH360 0x82d84058 // FUNCTION: SHH360 0x82d82d28 // FUNCTION: SHH360 0x82d82d30 // FUNCTION: SHH360 0x82d85ec8










short sq_idx_SAM_WalkF;
SCRIPT_SEQUENCE(seq_SAM_WalkF, char_script_Siam, "SAM_WalkF", sq_idx_SAM_WalkF) // FUNCTION: SHH 0x10a4d9e0 // FUNCTION: SHH360 0x82d85f18

SCRIPT_SEQUENCE_INIT(seq_SAM_WalkF) // FUNCTION: SHH 0x10a4da30 // FUNCTION: SHH360 0x82d84190
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "SAM_StalkF";

SCRIPT_SEQUENCE_EVENTS(seq_SAM_WalkF) // FUNCTION: SHH 0x10a4da70 // FUNCTION: SHH360 0x82d841c8

	SCRIPT_SEQUENCE_EVENT(seq_SAM_WalkF, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a4daf0 // FUNCTION: SHH360 0x82d82d38
	SCRIPT_SEQUENCE_EVENT(seq_SAM_WalkF, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a4db10 // FUNCTION: SHH360 0x82d82d40
SCRIPT_SEQUENCE_TICK(seq_SAM_WalkF, char_script_Siam) // FUNCTION: SHH 0x10a4db30 // FUNCTION: SHH360 0x82d82d48

SCRIPT_SEQUENCE_INSTANCE(seq_SAM_WalkF) // FUNCTION: SHH360 0x82d85f80
































short sq_idx_SAM_RunF;
SCRIPT_SEQUENCE(seq_SAM_RunF, char_script_Siam, "SAM_RunF", sq_idx_SAM_RunF) // FUNCTION: SHH 0x10a4db60 // FUNCTION: SHH360 0x82d85fd0

SCRIPT_SEQUENCE_INIT(seq_SAM_RunF) // FUNCTION: SHH 0x10a4dbb0 // FUNCTION: SHH360 0x82d84270
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_animName = "SAM_RunF";
	m_speed = 0.9f;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_RunF) // FUNCTION: SHH 0x10a4dc10 // FUNCTION: SHH360 0x82d854e8
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a4e080 // FUNCTION: SHH360 0x82d82d50
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.bRetreatingToResetArmor) { c.tSiamRetreatTime = 0; }) // FUNCTION: SHH 0x10a4e0a0 // FUNCTION: SHH360 0x82d82d58



	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10a4e0e0 // FUNCTION: SHH360 0x82d82d90
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(2, 2, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_rightHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_rightHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a4e100 // FUNCTION: SHH360 0x82d842c0

	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(3, 7, -1), ) // FUNCTION: SHH 0x10a4e380 // FUNCTION: SHH360 0x82d82d98
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(8, 8, 0), c.FX_SpawnTransient(c.fxSiamArmImpact1, TIDStringLiteral("IDS_FX_BLOOD_SIAM_FLOOR_SMASH")); c.FX_AttachBone(c.fxSiamArmImpact1, TIDStringLiteral("bind_leftHand"), false, 0); c.FX_SendEvent(c.fxSiamArmImpact1, PEM_TRIGGER); c.FX_CreateDecal("BloodDecal", TAttachmentInfo(c.GetMyID(), TIDString("bind_leftHand"), 0.0f, 20.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a4e3a0 // FUNCTION: SHH360 0x82d843f8

	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(9, 32, -1), ) // FUNCTION: SHH 0x10a4e620 // FUNCTION: SHH360 0x82d82da0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(33, 33, 0), if (c.bRetreatingToResetArmor) { c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); } c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a4e640 // FUNCTION: SHH360 0x82d82da8

	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(34, 39, -1), ) // FUNCTION: SHH 0x10a4e6d0 // FUNCTION: SHH360 0x82d82e38
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(40, 40, 0), if (c.bRetreatingToResetArmor) { c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); } c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a4e6f0 // FUNCTION: SHH360 0x82d82e40

	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(41, 43, -1), ) // FUNCTION: SHH 0x10a4e780 // FUNCTION: SHH360 0x82d82ed0
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(44, 44, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a4e7a0 // FUNCTION: SHH360 0x82d82ed8

	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(45, 50, -1), ) // FUNCTION: SHH 0x10a4e820 // FUNCTION: SHH360 0x82d82f58
	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(51, 51, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArmRoll1, false); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearm, 1.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArmRoll1, 1.0f, 1.0f);) // FUNCTION: SHH 0x10a4e840 // FUNCTION: SHH360 0x82d82f60

	SCRIPT_SEQUENCE_EVENT(seq_SAM_RunF, char_script_Siam, TFrameRangeCondition condition(52, -1, -1), ) // FUNCTION: SHH 0x10a4e8c0 // FUNCTION: SHH360 0x82d82fe0
SCRIPT_SEQUENCE_TICK(seq_SAM_RunF, char_script_Siam) // FUNCTION: SHH 0x10a4e8e0 // FUNCTION: SHH360 0x82d82fe8
	if (c.bRetreatingToResetArmor)
	{
		if (c.Siam_CanRetreat(60.0f))
		{
			c.AI_PressMovementWorld(c.Siam_GetRetreatDir(), 1.0f, false);
			if (c.Target_DistanceBeyond(100.0f, c.stalkTarget))
			{
				c.tSiamRetreatTime--;
			}
		}
		else
		{
			c.tSiamRetreatTime = 0;
		}
	}
	if (c.IsSqCat(_sqcat_fullycommitted, -1))
	{
		c.AI_Blend(c.gbCommand_WasOn(5, 0, 0, 2), sq_idx_SAM_Charge_Atk, 0, 30, false, 24);
		if (!c.Player_Controlled() && c.stalkTarget != 0 && !c.TargetInFOV(60.0f, 0, false, c.stalkTarget))
		{
			TVector vIntendedFacing;
			c.AI_GetFacingToTarget(vIntendedFacing);
			c.turnSpeed = 200.0f;
			c.Rotate_TowardsFacing(vIntendedFacing, c.turnSpeed, false, false);
		}
		if (c.tPhantomHitBuddyRecently > 0)
		{
			c.BlendFromCommittedState(-1, -1);
		}
	}
SCRIPT_SEQUENCE_INSTANCE(seq_SAM_RunF) // FUNCTION: SHH360 0x82d86038











short sq_idx_SAM_Omni_Stalk;
SCRIPT_SEQUENCE(seq_SAM_Omni_Stalk, char_script_Siam, "SAM_Omni_Stalk", sq_idx_SAM_Omni_Stalk) // FUNCTION: SHH 0x10a4eaa0 // FUNCTION: SHH360 0x82d86088

SCRIPT_SEQUENCE_INIT(seq_SAM_Omni_Stalk) // FUNCTION: SHH 0x10a4eaf0 // FUNCTION: SHH360 0x82d84530
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);
	m_animName = "SAM_StalkF, SAM_StalkR, SAM_StalkB, SAM_StalkL, SAM_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_Omni_Stalk) // FUNCTION: SHH 0x10a4eb30 // FUNCTION: SHH360 0x82d84560

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Omni_Stalk, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a4ebb0 // FUNCTION: SHH360 0x82d831b8



	SCRIPT_SEQUENCE_EVENT(seq_SAM_Omni_Stalk, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a4ebd0 // FUNCTION: SHH360 0x82d831c0
SCRIPT_SEQUENCE_TICK(seq_SAM_Omni_Stalk, char_script_Siam) // FUNCTION: SHH 0x10a4ebf0 // FUNCTION: SHH360 0x82d831c8

SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Omni_Stalk) // FUNCTION: SHH360 0x82d860f0



short sq_idx_SAM_Omni_IdleToStalk;
SCRIPT_SEQUENCE(seq_SAM_Omni_IdleToStalk, char_script_Siam, "SAM_Omni_IdleToStalk", sq_idx_SAM_Omni_IdleToStalk) // FUNCTION: SHH 0x10a4ec20 // FUNCTION: SHH360 0x82d86140

SCRIPT_SEQUENCE_INIT(seq_SAM_Omni_IdleToStalk) // FUNCTION: SHH 0x10a4ec70 // FUNCTION: SHH360 0x82d84608
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);
	m_animName = "SAM_StalkF_Into, SAM_StalkR_Into, SAM_StalkB, SAM_StalkL_Into, SAM_Stalk_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_SAM_Omni_IdleToStalk) // FUNCTION: SHH 0x10a4ecb0 // FUNCTION: SHH360 0x82d84638

	SCRIPT_SEQUENCE_EVENT(seq_SAM_Omni_IdleToStalk, char_script_Siam, TDummyCondition condition, ) // FUNCTION: SHH 0x10a4ed30 // FUNCTION: SHH360 0x82d831d0



	SCRIPT_SEQUENCE_EVENT(seq_SAM_Omni_IdleToStalk, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a4ed50 // FUNCTION: SHH360 0x82d831d8
SCRIPT_SEQUENCE_TICK(seq_SAM_Omni_IdleToStalk, char_script_Siam) // FUNCTION: SHH 0x10a4ed70 // FUNCTION: SHH360 0x82d831e0

SCRIPT_SEQUENCE_INSTANCE(seq_SAM_Omni_IdleToStalk) // FUNCTION: SHH360 0x82d861a8





























short sq_idx_SAM_IMS_Vault3ft;
SCRIPT_SEQUENCE(seq_SAM_IMS_Vault3ft, char_script_Siam, "SAM_IMS_Vault3ft", sq_idx_SAM_IMS_Vault3ft) SCRIPT_SEQUENCE_INIT(seq_SAM_IMS_Vault3ft) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "IMS_SAM_VaultOver"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_IMS_Vault3ft) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_Vault3ft, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_Vault3ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.IMS_SetInterruptionMode(1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_Vault3ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS(); c.Phys_RestoreCollisions();) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_Vault3ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_Vault3ft, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_IMS_Vault3ft, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_IMS_Vault3ft) short sq_idx_SAM_IMS_JumpGap12ft; // FUNCTION: SHH 0x10a4eda0 // FUNCTION: SHH 0x10a4edf0 // FUNCTION: SHH 0x10a4ee20 // FUNCTION: SHH 0x10a4ef00 // FUNCTION: SHH 0x10a4ef20 // FUNCTION: SHH 0x10a4ef50 // FUNCTION: SHH 0x10a4ef80 // FUNCTION: SHH 0x10a4efb0 // FUNCTION: SHH 0x10a4efd0 // FUNCTION: SHH360 0x82d861f8 // FUNCTION: SHH360 0x82d846e0 // FUNCTION: SHH360 0x82d84700 // FUNCTION: SHH360 0x82d831e8 // FUNCTION: SHH360 0x82d831f0 // FUNCTION: SHH360 0x82d83230 // FUNCTION: SHH360 0x82d83268 // FUNCTION: SHH360 0x82d83278 // FUNCTION: SHH360 0x82d83280 // FUNCTION: SHH360 0x82d86260
SCRIPT_SEQUENCE(seq_SAM_IMS_JumpGap12ft, char_script_Siam, "SAM_IMS_JumpGap12ft", sq_idx_SAM_IMS_JumpGap12ft) SCRIPT_SEQUENCE_INIT(seq_SAM_IMS_JumpGap12ft) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "IMS_SAM_Long_Jump"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_IMS_JumpGap12ft) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_JumpGap12ft, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_JumpGap12ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.IMS_SetInterruptionMode(1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_JumpGap12ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS(); c.Phys_RestoreCollisions();) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_JumpGap12ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_JumpGap12ft, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_IMS_JumpGap12ft, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_IMS_JumpGap12ft) short sq_idx_SAM_IMS_StepUp4ft; // FUNCTION: SHH 0x10a4f000 // FUNCTION: SHH 0x10a4f050 // FUNCTION: SHH 0x10a4f080 // FUNCTION: SHH 0x10a4f160 // FUNCTION: SHH 0x10a4f180 // FUNCTION: SHH 0x10a4f1b0 // FUNCTION: SHH 0x10a4f1e0 // FUNCTION: SHH 0x10a4f210 // FUNCTION: SHH 0x10a4f230 // FUNCTION: SHH360 0x82d862b0 // FUNCTION: SHH360 0x82d847f0 // FUNCTION: SHH360 0x82d84810 // FUNCTION: SHH360 0x82d83288 // FUNCTION: SHH360 0x82d83290 // FUNCTION: SHH360 0x82d832d0 // FUNCTION: SHH360 0x82d83308 // FUNCTION: SHH360 0x82d83318 // FUNCTION: SHH360 0x82d83320 // FUNCTION: SHH360 0x82d86318
SCRIPT_SEQUENCE(seq_SAM_IMS_StepUp4ft, char_script_Siam, "SAM_IMS_StepUp4ft", sq_idx_SAM_IMS_StepUp4ft) SCRIPT_SEQUENCE_INIT(seq_SAM_IMS_StepUp4ft) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "IMS_SAM_Step_Up_4ft"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_IMS_StepUp4ft) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp4ft, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp4ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.IMS_SetInterruptionMode(1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp4ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS(); c.Phys_RestoreCollisions();) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp4ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp4ft, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_IMS_StepUp4ft, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_IMS_StepUp4ft) short sq_idx_SAM_IMS_StepUp8ft; // FUNCTION: SHH 0x10a4f260 // FUNCTION: SHH 0x10a4f2b0 // FUNCTION: SHH 0x10a4f2e0 // FUNCTION: SHH 0x10a4f3c0 // FUNCTION: SHH 0x10a4f3e0 // FUNCTION: SHH 0x10a4f410 // FUNCTION: SHH 0x10a4f440 // FUNCTION: SHH 0x10a4f470 // FUNCTION: SHH 0x10a4f490 // FUNCTION: SHH360 0x82d86368 // FUNCTION: SHH360 0x82d84900 // FUNCTION: SHH360 0x82d84920 // FUNCTION: SHH360 0x82d83328 // FUNCTION: SHH360 0x82d83330 // FUNCTION: SHH360 0x82d83370 // FUNCTION: SHH360 0x82d833a8 // FUNCTION: SHH360 0x82d833b8 // FUNCTION: SHH360 0x82d833c0 // FUNCTION: SHH360 0x82d863d0
SCRIPT_SEQUENCE(seq_SAM_IMS_StepUp8ft, char_script_Siam, "SAM_IMS_StepUp8ft", sq_idx_SAM_IMS_StepUp8ft) SCRIPT_SEQUENCE_INIT(seq_SAM_IMS_StepUp8ft) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "IMS_SAM_Step_Up_8ft"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_IMS_StepUp8ft) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp8ft, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp8ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.IMS_SetInterruptionMode(1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp8ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS(); c.Phys_RestoreCollisions();) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp8ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepUp8ft, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_IMS_StepUp8ft, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_IMS_StepUp8ft) short sq_idx_SAM_IMS_StepDown4ft; // FUNCTION: SHH 0x10a4f4c0 // FUNCTION: SHH 0x10a4f510 // FUNCTION: SHH 0x10a4f540 // FUNCTION: SHH 0x10a4f620 // FUNCTION: SHH 0x10a4f640 // FUNCTION: SHH 0x10a4f670 // FUNCTION: SHH 0x10a4f6a0 // FUNCTION: SHH 0x10a4f6d0 // FUNCTION: SHH 0x10a4f6f0 // FUNCTION: SHH360 0x82d86420 // FUNCTION: SHH360 0x82d84a10 // FUNCTION: SHH360 0x82d84a30 // FUNCTION: SHH360 0x82d833c8 // FUNCTION: SHH360 0x82d833d0 // FUNCTION: SHH360 0x82d83410 // FUNCTION: SHH360 0x82d83448 // FUNCTION: SHH360 0x82d83458 // FUNCTION: SHH360 0x82d83460 // FUNCTION: SHH360 0x82d86488
SCRIPT_SEQUENCE(seq_SAM_IMS_StepDown4ft, char_script_Siam, "SAM_IMS_StepDown4ft", sq_idx_SAM_IMS_StepDown4ft) SCRIPT_SEQUENCE_INIT(seq_SAM_IMS_StepDown4ft) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "IMS_SAM_Step_Down_4ft"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_IMS_StepDown4ft) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown4ft, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown4ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.IMS_SetInterruptionMode(1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown4ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS(); c.Phys_RestoreCollisions();) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown4ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown4ft, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_IMS_StepDown4ft, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_IMS_StepDown4ft) short sq_idx_SAM_IMS_StepDown8ft; // FUNCTION: SHH 0x10a4f720 // FUNCTION: SHH 0x10a4f770 // FUNCTION: SHH 0x10a4f7a0 // FUNCTION: SHH 0x10a4f880 // FUNCTION: SHH 0x10a4f8a0 // FUNCTION: SHH 0x10a4f8d0 // FUNCTION: SHH 0x10a4f900 // FUNCTION: SHH 0x10a4f930 // FUNCTION: SHH 0x10a4f950 // FUNCTION: SHH360 0x82d864d8 // FUNCTION: SHH360 0x82d84b20 // FUNCTION: SHH360 0x82d84b40 // FUNCTION: SHH360 0x82d83468 // FUNCTION: SHH360 0x82d83470 // FUNCTION: SHH360 0x82d834b0 // FUNCTION: SHH360 0x82d834e8 // FUNCTION: SHH360 0x82d834f8 // FUNCTION: SHH360 0x82d83500 // FUNCTION: SHH360 0x82d86540
SCRIPT_SEQUENCE(seq_SAM_IMS_StepDown8ft, char_script_Siam, "SAM_IMS_StepDown8ft", sq_idx_SAM_IMS_StepDown8ft) SCRIPT_SEQUENCE_INIT(seq_SAM_IMS_StepDown8ft) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "IMS_SAM_Step_Down_8ft"; SCRIPT_SEQUENCE_EVENTS(seq_SAM_IMS_StepDown8ft) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown8ft, char_script_Siam, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown8ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_TurnOffAllCollisions(); c.IMS_SetInterruptionMode(1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown8ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS(); c.Phys_RestoreCollisions();) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown8ft, char_script_Siam, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_SAM_IMS_StepDown8ft, char_script_Siam, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_SAM_IMS_StepDown8ft, char_script_Siam) SCRIPT_SEQUENCE_INSTANCE(seq_SAM_IMS_StepDown8ft) // FUNCTION: SHH 0x10a4f980 // FUNCTION: SHH 0x10a4f9d0 // FUNCTION: SHH 0x10a4fa00 // FUNCTION: SHH 0x10a4fae0 // FUNCTION: SHH 0x10a4fb00 // FUNCTION: SHH 0x10a4fb30 // FUNCTION: SHH 0x10a4fb60 // FUNCTION: SHH 0x10a4fb90 // FUNCTION: SHH 0x10a4fbb0 // FUNCTION: SHH360 0x82d86590 // FUNCTION: SHH360 0x82d84c30 // FUNCTION: SHH360 0x82d84c50 // FUNCTION: SHH360 0x82d83508 // FUNCTION: SHH360 0x82d83510 // FUNCTION: SHH360 0x82d83550 // FUNCTION: SHH360 0x82d83588 // FUNCTION: SHH360 0x82d83598 // FUNCTION: SHH360 0x82d835a0 // FUNCTION: SHH360 0x82d865f8

// FUNCTION: SHH360 0x831c6090 static ??__Eseq_SAM_Idle_inst@seq_SAM_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c6108 static ??__Eseq_SAM_Fidget_LookL_inst@seq_SAM_Fidget_LookL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c6180 static ??__Eseq_SAM_Fidget_LookR_inst@seq_SAM_Fidget_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c61f8 static ??__Eseq_SAM_Taunt_Bob_inst@seq_SAM_Taunt_Bob_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c6270 static ??__Eseq_SAM_Taunt_Pound_inst@seq_SAM_Taunt_Pound_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c62e8 static ??__Eseq_SAM_TurnL_90_inst@seq_SAM_TurnL_90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c6360 static ??__Eseq_SAM_TurnR_90_inst@seq_SAM_TurnR_90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c63d8 static ??__Eseq_SAM_TurnL_180_inst@seq_SAM_TurnL_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c6450 static ??__Eseq_SAM_TurnR_180_inst@seq_SAM_TurnR_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c64c8 static ??__Eseq_SAM_WalkF_inst@seq_SAM_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c6540 static ??__Eseq_SAM_RunF_inst@seq_SAM_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c65b8 static ??__Eseq_SAM_Omni_Stalk_inst@seq_SAM_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c6630 static ??__Eseq_SAM_Omni_IdleToStalk_inst@seq_SAM_Omni_IdleToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c66a8 static ??__Eseq_SAM_IMS_Vault3ft_inst@seq_SAM_IMS_Vault3ft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c6720 static ??__Eseq_SAM_IMS_JumpGap12ft_inst@seq_SAM_IMS_JumpGap12ft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c6798 static ??__Eseq_SAM_IMS_StepUp4ft_inst@seq_SAM_IMS_StepUp4ft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c6810 static ??__Eseq_SAM_IMS_StepUp8ft_inst@seq_SAM_IMS_StepUp8ft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c6888 static ??__Eseq_SAM_IMS_StepDown4ft_inst@seq_SAM_IMS_StepDown4ft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c6900 static ??__Eseq_SAM_IMS_StepDown8ft_inst@seq_SAM_IMS_StepDown8ft_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fdb58 static ??__Fseq_SAM_Idle_inst@seq_SAM_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fdbb0 static ??__Fseq_SAM_Fidget_LookL_inst@seq_SAM_Fidget_LookL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fdc08 static ??__Fseq_SAM_Fidget_LookR_inst@seq_SAM_Fidget_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fdc60 static ??__Fseq_SAM_Taunt_Bob_inst@seq_SAM_Taunt_Bob_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fdcb8 static ??__Fseq_SAM_Taunt_Pound_inst@seq_SAM_Taunt_Pound_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fdd10 static ??__Fseq_SAM_TurnL_90_inst@seq_SAM_TurnL_90_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fdd68 static ??__Fseq_SAM_TurnR_90_inst@seq_SAM_TurnR_90_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fddc0 static ??__Fseq_SAM_TurnL_180_inst@seq_SAM_TurnL_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fde18 static ??__Fseq_SAM_TurnR_180_inst@seq_SAM_TurnR_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fde70 static ??__Fseq_SAM_WalkF_inst@seq_SAM_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fdec8 static ??__Fseq_SAM_RunF_inst@seq_SAM_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fdf20 static ??__Fseq_SAM_Omni_Stalk_inst@seq_SAM_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fdf78 static ??__Fseq_SAM_Omni_IdleToStalk_inst@seq_SAM_Omni_IdleToStalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fdfd0 static ??__Fseq_SAM_IMS_Vault3ft_inst@seq_SAM_IMS_Vault3ft_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fe028 static ??__Fseq_SAM_IMS_JumpGap12ft_inst@seq_SAM_IMS_JumpGap12ft_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fe080 static ??__Fseq_SAM_IMS_StepUp4ft_inst@seq_SAM_IMS_StepUp4ft_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fe0d8 static ??__Fseq_SAM_IMS_StepUp8ft_inst@seq_SAM_IMS_StepUp8ft_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fe130 static ??__Fseq_SAM_IMS_StepDown4ft_inst@seq_SAM_IMS_StepDown4ft_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fe188 static ??__Fseq_SAM_IMS_StepDown8ft_inst@seq_SAM_IMS_StepDown8ft_namespace@@YAXXZ
