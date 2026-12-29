// SHV_Feral_SeqNavigation.cpp
#include "SHV_FeralCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "../../SrcCore/GCore/AIBrain.h"







short sq_idx_Feral_Idle;
SCRIPT_SEQUENCE(seq_Feral_Idle, char_script_Feral, "Feral_Idle", sq_idx_Feral_Idle) // FUNCTION: SHH 0x109739c0 // FUNCTION: SHH360 0x82cf14a8

SCRIPT_SEQUENCE_INIT(seq_Feral_Idle) // FUNCTION: SHH 0x10973a10 // FUNCTION: SHH360 0x82cea9b0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_IdleF_v3";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Idle) // FUNCTION: SHH 0x10973a40 // FUNCTION: SHH360 0x82cea9d8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Idle, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10973b00 // FUNCTION: SHH360 0x82ce7088
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10973b20 // FUNCTION: SHH360 0x82ce7090



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10973c10 // FUNCTION: SHH360 0x82ce7150


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Idle, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10973c40 // FUNCTION: SHH360 0x82ce7160
SCRIPT_SEQUENCE_TICK(seq_Feral_Idle, char_script_Feral) // FUNCTION: SHH 0x10973c60 // FUNCTION: SHH360 0x82ce7168

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Idle) // FUNCTION: SHH360 0x82ceecd0



short sq_idx_Feral_Stalk_Idle;
SCRIPT_SEQUENCE(seq_Feral_Stalk_Idle, char_script_Feral, "Feral_Stalk_Idle", sq_idx_Feral_Stalk_Idle) // FUNCTION: SHH 0x10973c90 // FUNCTION: SHH360 0x82ceed20

SCRIPT_SEQUENCE_INIT(seq_Feral_Stalk_Idle) // FUNCTION: SHH 0x10973ce0 // FUNCTION: SHH360 0x82ceaab0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "FRL_stalk_Idle3";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Stalk_Idle) // FUNCTION: SHH 0x10973d20 // FUNCTION: SHH360 0x82ceaae8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stalk_Idle, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10973de0 // FUNCTION: SHH360 0x82ce7170
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stalk_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10973e00 // FUNCTION: SHH360 0x82ce7178



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stalk_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10973ef0 // FUNCTION: SHH360 0x82ce7238


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stalk_Idle, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10973f20 // FUNCTION: SHH360 0x82ce7248
SCRIPT_SEQUENCE_TICK(seq_Feral_Stalk_Idle, char_script_Feral) // FUNCTION: SHH 0x10973f40 // FUNCTION: SHH360 0x82ce7250

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Stalk_Idle) // FUNCTION: SHH360 0x82ceed88



short sq_idx_Feral_IdleL;
SCRIPT_SEQUENCE(seq_Feral_IdleL, char_script_Feral, "Feral_IdleL", sq_idx_Feral_IdleL) // FUNCTION: SHH 0x10973f70 // FUNCTION: SHH360 0x82ceedd8

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleL) // FUNCTION: SHH 0x10973fc0 // FUNCTION: SHH360 0x82ceabc0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_Stalk_Right);
	m_animName = "FRL_IdleR";



SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleL) // FUNCTION: SHH 0x10974000 // FUNCTION: SHH360 0x82ceabf8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109740c0 // FUNCTION: SHH360 0x82ce7258
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x109740e0 // FUNCTION: SHH360 0x82ce7260



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109741d0 // FUNCTION: SHH360 0x82ce7320


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10974200 // FUNCTION: SHH360 0x82ce7330
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleL, char_script_Feral) // FUNCTION: SHH 0x10974220 // FUNCTION: SHH360 0x82ce7338

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleL) // FUNCTION: SHH360 0x82ceee40



short sq_idx_Feral_IdleR;
SCRIPT_SEQUENCE(seq_Feral_IdleR, char_script_Feral, "Feral_IdleR", sq_idx_Feral_IdleR) // FUNCTION: SHH 0x10974250 // FUNCTION: SHH360 0x82ceee90

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleR) // FUNCTION: SHH 0x109742a0 // FUNCTION: SHH360 0x82ceacd0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_Stalk_Left);
	m_animName = "FRL_IdleL";



SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleR) // FUNCTION: SHH 0x109742e0 // FUNCTION: SHH360 0x82cead08
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109743a0 // FUNCTION: SHH360 0x82ce7340
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x109743c0 // FUNCTION: SHH360 0x82ce7348




	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109744b0 // FUNCTION: SHH360 0x82ce7408


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109744e0 // FUNCTION: SHH360 0x82ce7418
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleR, char_script_Feral) // FUNCTION: SHH 0x10974500 // FUNCTION: SHH360 0x82ce7420

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleR) // FUNCTION: SHH360 0x82ceeef8



short sq_idx_Feral_Dazed_Idle;
SCRIPT_SEQUENCE(seq_Feral_Dazed_Idle, char_script_Feral, "Feral_Dazed_Idle", sq_idx_Feral_Dazed_Idle) // FUNCTION: SHH 0x10974530 // FUNCTION: SHH360 0x82ceef48

SCRIPT_SEQUENCE_INIT(seq_Feral_Dazed_Idle) // FUNCTION: SHH 0x10974580 // FUNCTION: SHH360 0x82ceade0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_Dazed_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Dazed_Idle) // FUNCTION: SHH 0x109745d0 // FUNCTION: SHH360 0x82ceebe0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Dazed_Idle, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109746b0 // FUNCTION: SHH360 0x82ce7428
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Dazed_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x109746d0 // FUNCTION: SHH360 0x82ce7430


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Dazed_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER); if (c.IsNextSequence(c.GetSeqPtr(sq_idx_Feral_Dazed_Idle))) { c.iTimeSpentInSeq++; } else { c.iTimeSpentInSeq = 0; }) // FUNCTION: SHH 0x109747b0 // FUNCTION: SHH360 0x82ceeb50






	SCRIPT_SEQUENCE_EVENT(seq_Feral_Dazed_Idle, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iTimeSpentInSeq < 2) { c.Blend(sq_idx_Feral_Dazed_Idle, 0, 10, true); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10974860 // FUNCTION: SHH360 0x82ce74d0





	SCRIPT_SEQUENCE_EVENT(seq_Feral_Dazed_Idle, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109748b0 // FUNCTION: SHH360 0x82ce7508
SCRIPT_SEQUENCE_TICK(seq_Feral_Dazed_Idle, char_script_Feral) // FUNCTION: SHH 0x109748d0 // FUNCTION: SHH360 0x82ce7510

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Dazed_Idle) // FUNCTION: SHH360 0x82ceefb0










short sq_idx_Feral_Omni_Walk;
SCRIPT_SEQUENCE(seq_Feral_Omni_Walk, char_script_Feral, "Feral_Omni_Walk", sq_idx_Feral_Omni_Walk) // FUNCTION: SHH 0x10974900 // FUNCTION: SHH360 0x82cef000

SCRIPT_SEQUENCE_INIT(seq_Feral_Omni_Walk) // FUNCTION: SHH 0x10974950 // FUNCTION: SHH360 0x82ceae20
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_WalkF, FRL_WalkF, FRL_Idle, FRL_WalkF, FRL_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Omni_Walk) // FUNCTION: SHH 0x109749a0 // FUNCTION: SHH360 0x82ceae60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Walk, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10974a40 // FUNCTION: SHH360 0x82ce7518
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Walk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10974a60 // FUNCTION: SHH360 0x82ce7520


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Walk, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10974a90 // FUNCTION: SHH360 0x82ce7540
SCRIPT_SEQUENCE_TICK(seq_Feral_Omni_Walk, char_script_Feral) // FUNCTION: SHH 0x10974ab0 // FUNCTION: SHH360 0x82ce7548

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Omni_Walk) // FUNCTION: SHH360 0x82cef068



short sq_idx_Feral_Omni_Run;
SCRIPT_SEQUENCE(seq_Feral_Omni_Run, char_script_Feral, "Feral_Omni_Run", sq_idx_Feral_Omni_Run) // FUNCTION: SHH 0x10974ae0 // FUNCTION: SHH360 0x82cef0b8

SCRIPT_SEQUENCE_INIT(seq_Feral_Omni_Run) // FUNCTION: SHH 0x10974b30 // FUNCTION: SHH360 0x82ceaf20
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_RunF_v2, FRL_RunF_v2, FRL_Idle, FRL_RunF_v2, FRL_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Omni_Run) // FUNCTION: SHH 0x10974b80 // FUNCTION: SHH360 0x82ceaf60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Run, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10974c20 // FUNCTION: SHH360 0x82ce7550
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Run, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10974c40 // FUNCTION: SHH360 0x82ce7558


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Run, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10974c70 // FUNCTION: SHH360 0x82ce7578
SCRIPT_SEQUENCE_TICK(seq_Feral_Omni_Run, char_script_Feral) // FUNCTION: SHH 0x10974c90 // FUNCTION: SHH360 0x82ce7580

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Omni_Run) // FUNCTION: SHH360 0x82cef120




short sq_idx_Feral_StalkF;
SCRIPT_SEQUENCE(seq_Feral_StalkF, char_script_Feral, "Feral_StalkF", sq_idx_Feral_StalkF) // FUNCTION: SHH 0x10974cc0 // FUNCTION: SHH360 0x82cef170

SCRIPT_SEQUENCE_INIT(seq_Feral_StalkF) // FUNCTION: SHH 0x10974d10 // FUNCTION: SHH360 0x82ceb020
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "FRL_stalkF_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_StalkF) // FUNCTION: SHH 0x10974d40 // FUNCTION: SHH360 0x82ceb048
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10974e20 // FUNCTION: SHH360 0x82ce7588
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10974e40 // FUNCTION: SHH360 0x82ce7590


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10974f20 // FUNCTION: SHH360 0x82ce7630


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10974f50 // FUNCTION: SHH360 0x82ce7640


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10974f80 // FUNCTION: SHH360 0x82ce7660
SCRIPT_SEQUENCE_TICK(seq_Feral_StalkF, char_script_Feral) // FUNCTION: SHH 0x10974fa0 // FUNCTION: SHH360 0x82ce7668

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_StalkF) // FUNCTION: SHH360 0x82cef1d8



short sq_idx_Feral_StalkB;
SCRIPT_SEQUENCE(seq_Feral_StalkB, char_script_Feral, "Feral_StalkB", sq_idx_Feral_StalkB) // FUNCTION: SHH 0x10974fd0 // FUNCTION: SHH360 0x82cef228

SCRIPT_SEQUENCE_INIT(seq_Feral_StalkB) // FUNCTION: SHH 0x10975020 // FUNCTION: SHH360 0x82ceb138
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "FRL_StalkB";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_StalkB) // FUNCTION: SHH 0x10975050 // FUNCTION: SHH360 0x82ceb160
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkB, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10975130 // FUNCTION: SHH360 0x82ce7670
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10975150 // FUNCTION: SHH360 0x82ce7678


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10975230 // FUNCTION: SHH360 0x82ce7718


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10975260 // FUNCTION: SHH360 0x82ce7728


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10975290 // FUNCTION: SHH360 0x82ce7748
SCRIPT_SEQUENCE_TICK(seq_Feral_StalkB, char_script_Feral) // FUNCTION: SHH 0x109752b0 // FUNCTION: SHH360 0x82ce7750

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_StalkB) // FUNCTION: SHH360 0x82cef290



short sq_idx_Feral_StalkL;
SCRIPT_SEQUENCE(seq_Feral_StalkL, char_script_Feral, "Feral_StalkL", sq_idx_Feral_StalkL) // FUNCTION: SHH 0x109752e0 // FUNCTION: SHH360 0x82cef2e0

SCRIPT_SEQUENCE_INIT(seq_Feral_StalkL) // FUNCTION: SHH 0x10975330 // FUNCTION: SHH360 0x82ceb250
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);
	m_defaultCategory.Set(_sqcat_Stalk_Left);
	m_animName = "FRL_stalkL_v2";


SCRIPT_SEQUENCE_EVENTS(seq_Feral_StalkL) // FUNCTION: SHH 0x10975370 // FUNCTION: SHH360 0x82ceb288
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10975450 // FUNCTION: SHH360 0x82ce7758
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10975470 // FUNCTION: SHH360 0x82ce7760


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10975550 // FUNCTION: SHH360 0x82ce7800


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10975580 // FUNCTION: SHH360 0x82ce7810


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109755b0 // FUNCTION: SHH360 0x82ce7830
SCRIPT_SEQUENCE_TICK(seq_Feral_StalkL, char_script_Feral) // FUNCTION: SHH 0x109755d0 // FUNCTION: SHH360 0x82ce7838

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_StalkL) // FUNCTION: SHH360 0x82cef348



short sq_idx_Feral_StalkR;
SCRIPT_SEQUENCE(seq_Feral_StalkR, char_script_Feral, "Feral_StalkR", sq_idx_Feral_StalkR) // FUNCTION: SHH 0x10975600 // FUNCTION: SHH360 0x82cef398

SCRIPT_SEQUENCE_INIT(seq_Feral_StalkR) // FUNCTION: SHH 0x10975650 // FUNCTION: SHH360 0x82ceb378
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);
	m_defaultCategory.Set(_sqcat_Stalk_Right);
	m_animName = "FRL_stalkR_v2";


SCRIPT_SEQUENCE_EVENTS(seq_Feral_StalkR) // FUNCTION: SHH 0x10975690 // FUNCTION: SHH360 0x82ceb3b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10975770 // FUNCTION: SHH360 0x82ce7840
	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10975790 // FUNCTION: SHH360 0x82ce7848


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10975870 // FUNCTION: SHH360 0x82ce78e8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x109758a0 // FUNCTION: SHH360 0x82ce78f8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_StalkR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109758d0 // FUNCTION: SHH360 0x82ce7918
SCRIPT_SEQUENCE_TICK(seq_Feral_StalkR, char_script_Feral) // FUNCTION: SHH 0x109758f0 // FUNCTION: SHH360 0x82ce7920

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_StalkR) // FUNCTION: SHH360 0x82cef400



short sq_idx_Feral_Omni_Stalk;
SCRIPT_SEQUENCE(seq_Feral_Omni_Stalk, char_script_Feral, "Feral_Omni_Stalk", sq_idx_Feral_Omni_Stalk) // FUNCTION: SHH 0x10975920 // FUNCTION: SHH360 0x82cef450

SCRIPT_SEQUENCE_INIT(seq_Feral_Omni_Stalk) // FUNCTION: SHH 0x10975970 // FUNCTION: SHH360 0x82ceb4a0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);

	m_animName = "FRL_stalkF_v2, FRL_stalkL_v2, FRL_StalkB, FRL_stalkR_v2, FRL_IdleF_v3";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Omni_Stalk) // FUNCTION: SHH 0x109759b0 // FUNCTION: SHH360 0x82ceb4d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Stalk, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10975a50 // FUNCTION: SHH360 0x82ce7928
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10975a70 // FUNCTION: SHH360 0x82ce7930


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Omni_Stalk, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10975aa0 // FUNCTION: SHH360 0x82ce7950
SCRIPT_SEQUENCE_TICK(seq_Feral_Omni_Stalk, char_script_Feral) // FUNCTION: SHH 0x10975ac0 // FUNCTION: SHH360 0x82ce7958

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Omni_Stalk) // FUNCTION: SHH360 0x82cef4b8



short sq_idx_Feral_RunF;
SCRIPT_SEQUENCE(seq_Feral_RunF, char_script_Feral, "Feral_RunF", sq_idx_Feral_RunF) // FUNCTION: SHH 0x10975af0 // FUNCTION: SHH360 0x82cef508

SCRIPT_SEQUENCE_INIT(seq_Feral_RunF) // FUNCTION: SHH 0x10975b40 // FUNCTION: SHH360 0x82ceb590
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_RunF_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_RunF) // FUNCTION: SHH 0x10975b90 // FUNCTION: SHH360 0x82ceb5d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10975db0 // FUNCTION: SHH360 0x82ce7960
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxFeralRun, 1.0f);) // FUNCTION: SHH 0x10975dd0 // FUNCTION: SHH360 0x82ce7968


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxFeralRun);) // FUNCTION: SHH 0x10975e00 // FUNCTION: SHH360 0x82ce7980


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10975e30 // FUNCTION: SHH360 0x82ce7990


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TFrameRangeCondition condition(0, 16, -1), ) // FUNCTION: SHH 0x10975e60 // FUNCTION: SHH360 0x82ce79b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TFrameRangeCondition condition(17, 17, 0), c.CurSequence_SetCategory(1, false, -1);) // FUNCTION: SHH 0x10975e80 // FUNCTION: SHH360 0x82ce79b8

	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TFrameRangeCondition condition(18, 20, -1), ) // FUNCTION: SHH 0x10975eb0 // FUNCTION: SHH360 0x82ce79d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TFrameRangeCondition condition(21, 21, 0), c.CurSequence_SetCategory(1, true, -1);) // FUNCTION: SHH 0x10975ed0 // FUNCTION: SHH360 0x82ce79d8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF, char_script_Feral, TFrameRangeCondition condition(22, -1, -1), ) // FUNCTION: SHH 0x10975f00 // FUNCTION: SHH360 0x82ce79f0
SCRIPT_SEQUENCE_TICK(seq_Feral_RunF, char_script_Feral) // FUNCTION: SHH 0x10975f20 // FUNCTION: SHH360 0x82ce79f8
	c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_ClawSwipe, 0, 10, true, 24);
	c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Feral_QuickBite, 0, 10, true, 24);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_RunF) // FUNCTION: SHH360 0x82cef570



short sq_idx_Feral_RunF_Nav;
SCRIPT_SEQUENCE(seq_Feral_RunF_Nav, char_script_Feral, "Feral_RunF_Nav", sq_idx_Feral_RunF_Nav) // FUNCTION: SHH 0x10975fa0 // FUNCTION: SHH360 0x82cef5c0

SCRIPT_SEQUENCE_INIT(seq_Feral_RunF_Nav) // FUNCTION: SHH 0x10975ff0 // FUNCTION: SHH360 0x82ceb7d0
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_RunF_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_RunF_Nav) // FUNCTION: SHH 0x10976020 // FUNCTION: SHH360 0x82ceb7f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Nav, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10976100 // FUNCTION: SHH360 0x82ce7ab0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SoundPlay(c.sfxFeralRun, 1.0f);) // FUNCTION: SHH 0x10976120 // FUNCTION: SHH360 0x82ce7ab8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxFeralRun);) // FUNCTION: SHH 0x10976150 // FUNCTION: SHH360 0x82ce7ad0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x10976180 // FUNCTION: SHH360 0x82ce7ae0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_RunF_Nav, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109761b0 // FUNCTION: SHH360 0x82ce7b00
SCRIPT_SEQUENCE_TICK(seq_Feral_RunF_Nav, char_script_Feral) // FUNCTION: SHH 0x109761d0 // FUNCTION: SHH360 0x82ce7b08

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_RunF_Nav) // FUNCTION: SHH360 0x82cef628


short sq_idx_Feral_WalkF;
SCRIPT_SEQUENCE(seq_Feral_WalkF, char_script_Feral, "Feral_WalkF", sq_idx_Feral_WalkF) // FUNCTION: SHH 0x10976200 // FUNCTION: SHH360 0x82cef678

SCRIPT_SEQUENCE_INIT(seq_Feral_WalkF) // FUNCTION: SHH 0x10976250 // FUNCTION: SHH360 0x82ceb8e8
	m_defaultCategory.Set(_sqcat_run);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_WalkF";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_WalkF) // FUNCTION: SHH 0x10976290 // FUNCTION: SHH360 0x82ceb920
	SCRIPT_SEQUENCE_EVENT(seq_Feral_WalkF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10976350 // FUNCTION: SHH360 0x82ce7b10
	SCRIPT_SEQUENCE_EVENT(seq_Feral_WalkF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER); c.SoundPlay(c.sfxFeralWalk, 1.0f);) // FUNCTION: SHH 0x10976370 // FUNCTION: SHH360 0x82ce7b18




	SCRIPT_SEQUENCE_EVENT(seq_Feral_WalkF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER); c.SoundStop(c.sfxFeralWalk);) // FUNCTION: SHH 0x10976460 // FUNCTION: SHH360 0x82ce7bc8



	SCRIPT_SEQUENCE_EVENT(seq_Feral_WalkF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109764a0 // FUNCTION: SHH360 0x82ce7c10
SCRIPT_SEQUENCE_TICK(seq_Feral_WalkF, char_script_Feral) // FUNCTION: SHH 0x109764c0 // FUNCTION: SHH360 0x82ce7c18

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_WalkF) // FUNCTION: SHH360 0x82cef6e0









short sq_idx_Feral_TurnL;
SCRIPT_SEQUENCE(seq_Feral_TurnL, char_script_Feral, "Feral_TurnL", sq_idx_Feral_TurnL) // FUNCTION: SHH 0x109764f0 // FUNCTION: SHH360 0x82cef730

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnL) // FUNCTION: SHH 0x10976540 // FUNCTION: SHH360 0x82ceb9f8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_TurnL90";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnL) // FUNCTION: SHH 0x10976570 // FUNCTION: SHH360 0x82ceba20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10976650 // FUNCTION: SHH360 0x82ce7c20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true;
		c.Anim_Translate(false, false, false);

		c.Anim_Translate(true, false, true);) // FUNCTION: SHH 0x10976670 // FUNCTION: SHH360 0x82ce7c28
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, false);
		c.Anim_Translate(true, false, true);) // FUNCTION: SHH 0x109766b0 // FUNCTION: SHH360 0x82ce7c80


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x109766f0 // FUNCTION: SHH360 0x82ce7cd8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10976740 // FUNCTION: SHH360 0x82ce7d40
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnL, char_script_Feral) // FUNCTION: SHH 0x10976760 // FUNCTION: SHH360 0x82cebb10
	TVector vFaceDir = c.AI_GetBrain().Get_MoveDir();
	if (vFaceDir.IsZero()) { c.AI_GetFacingDirWorld(vFaceDir, 0); }
	bool bRotated = false;
	if (vFaceDir.IsNonZero())
	{
		float ang = c.AI_GetAngleToFacing(vFaceDir);
		if (MAbs(ang) > 15.0) { c.Rotate_TowardsFacing(vFaceDir, 200.0f, false, false); bRotated = true; }
	}
	if (!bRotated) { c.BlendFromCommittedState(-1, -1); }











SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnL) // FUNCTION: SHH360 0x82cef798



short sq_idx_Feral_TurnR;
SCRIPT_SEQUENCE(seq_Feral_TurnR, char_script_Feral, "Feral_TurnR", sq_idx_Feral_TurnR) // FUNCTION: SHH 0x10976930 // FUNCTION: SHH360 0x82cef7e8

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnR) // FUNCTION: SHH 0x10976980 // FUNCTION: SHH360 0x82cebc50
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnR) // FUNCTION: SHH 0x109769b0 // FUNCTION: SHH360 0x82cebc78
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10976a90 // FUNCTION: SHH360 0x82ce7d48
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true;
		c.Anim_Translate(false, false, false);

		c.Anim_Translate(true, false, true);) // FUNCTION: SHH 0x10976ab0 // FUNCTION: SHH360 0x82ce7d50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, false);
		c.Anim_Translate(true, false, true);) // FUNCTION: SHH 0x10976af0 // FUNCTION: SHH360 0x82ce7da8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x10976b30 // FUNCTION: SHH360 0x82ce7e00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10976b80 // FUNCTION: SHH360 0x82ce7e68
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnR, char_script_Feral) // FUNCTION: SHH 0x10976ba0 // FUNCTION: SHH360 0x82cebd68
	TVector vFaceDir = c.AI_GetBrain().Get_MoveDir();
	if (vFaceDir.IsZero()) { c.AI_GetFacingDirWorld(vFaceDir, 0); }
	bool bRotated = false;
	if (vFaceDir.IsNonZero())
	{
		float ang = c.AI_GetAngleToFacing(vFaceDir);
		if (MAbs(ang) > 15.0) { c.Rotate_TowardsFacing(vFaceDir, 200.0f, false, false); bRotated = true; }
	}
	if (!bRotated) { c.BlendFromCommittedState(-1, -1); }













SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnR) // FUNCTION: SHH360 0x82cef850



short sq_idx_Feral_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_Feral_TurnL_Stalk, char_script_Feral, "Feral_TurnL_Stalk", sq_idx_Feral_TurnL_Stalk) // FUNCTION: SHH 0x10976d70 // FUNCTION: SHH360 0x82cef8a0

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnL_Stalk) // FUNCTION: SHH 0x10976dc0 // FUNCTION: SHH360 0x82cebea8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleFToR_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnL_Stalk) // FUNCTION: SHH 0x10976df0 // FUNCTION: SHH360 0x82cebed0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_Stalk, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10976ed0 // FUNCTION: SHH360 0x82ce7e70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDisableAllRotation = true; c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10976ef0 // FUNCTION: SHH360 0x82ce7e78




	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDisableAllRotation = false; c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10976fe0 // FUNCTION: SHH360 0x82ce7f30




	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_IdleL, 0, 0, false);) // FUNCTION: SHH 0x10977030 // FUNCTION: SHH360 0x82ce7f88
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_Stalk, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10977080 // FUNCTION: SHH360 0x82ce7ff0
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnL_Stalk, char_script_Feral) // FUNCTION: SHH 0x109770a0 // FUNCTION: SHH360 0x82ce7ff8
	TVector vFacing;
	c.AI_GetFacingToTarget(vFacing);
	if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(vFacing, 250.0f, false, false); }




SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnL_Stalk) // FUNCTION: SHH360 0x82cef908



short sq_idx_Feral_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_Feral_TurnR_Stalk, char_script_Feral, "Feral_TurnR_Stalk", sq_idx_Feral_TurnR_Stalk) // FUNCTION: SHH 0x10977150 // FUNCTION: SHH360 0x82cef958

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnR_Stalk) // FUNCTION: SHH 0x109771a0 // FUNCTION: SHH360 0x82cebfc0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleFToL_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnR_Stalk) // FUNCTION: SHH 0x109771d0 // FUNCTION: SHH360 0x82cebfe8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_Stalk, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109772b0 // FUNCTION: SHH360 0x82ce8090
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDisableAllRotation = true; c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x109772d0 // FUNCTION: SHH360 0x82ce8098




	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDisableAllRotation = false; c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109773c0 // FUNCTION: SHH360 0x82ce8150




	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_Stalk, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_IdleR, 0, 0, false);) // FUNCTION: SHH 0x10977410 // FUNCTION: SHH360 0x82ce81a8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_Stalk, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10977460 // FUNCTION: SHH360 0x82ce8210
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnR_Stalk, char_script_Feral) // FUNCTION: SHH 0x10977480 // FUNCTION: SHH360 0x82ce8218
	TVector vFacing;
	c.AI_GetFacingToTarget(vFacing);
	if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(vFacing, 250.0f, false, false); }




SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnR_Stalk) // FUNCTION: SHH360 0x82cef9c0




short sq_idx_Feral_IdleL_Trans_IdleF;
SCRIPT_SEQUENCE(seq_Feral_IdleL_Trans_IdleF, char_script_Feral, "Feral_IdleL_Trans_IdleF", sq_idx_Feral_IdleL_Trans_IdleF) // FUNCTION: SHH 0x10977530 // FUNCTION: SHH360 0x82cefa10

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleL_Trans_IdleF) // FUNCTION: SHH 0x10977580 // FUNCTION: SHH360 0x82cec0d8
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleRToF_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleL_Trans_IdleF) // FUNCTION: SHH 0x109775b0 // FUNCTION: SHH360 0x82cec0f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10977690 // FUNCTION: SHH360 0x82ce82b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x109776b0 // FUNCTION: SHH360 0x82ce82b8



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109777a0 // FUNCTION: SHH360 0x82ce8368



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Stalk_Idle, 0, 10, false);) // FUNCTION: SHH 0x109777e0 // FUNCTION: SHH360 0x82ce83b8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10977830 // FUNCTION: SHH360 0x82ce8420
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleL_Trans_IdleF, char_script_Feral) // FUNCTION: SHH 0x10977850 // FUNCTION: SHH360 0x82ce8428

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleL_Trans_IdleF) // FUNCTION: SHH360 0x82cefa78



short sq_idx_Feral_IdleL_Trans_IdleR;
SCRIPT_SEQUENCE(seq_Feral_IdleL_Trans_IdleR, char_script_Feral, "Feral_IdleL_Trans_IdleR", sq_idx_Feral_IdleL_Trans_IdleR) // FUNCTION: SHH 0x10977880 // FUNCTION: SHH360 0x82cefac8

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleL_Trans_IdleR) // FUNCTION: SHH 0x109778d0 // FUNCTION: SHH360 0x82cec1e8
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleRToL_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleL_Trans_IdleR) // FUNCTION: SHH 0x10977900 // FUNCTION: SHH360 0x82cec208
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109779e0 // FUNCTION: SHH360 0x82ce8430
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10977a00 // FUNCTION: SHH360 0x82ce8438



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10977af0 // FUNCTION: SHH360 0x82ce84e8



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_IdleR, 0, 10, false);) // FUNCTION: SHH 0x10977b30 // FUNCTION: SHH360 0x82ce8538
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_IdleR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10977b80 // FUNCTION: SHH360 0x82ce85a0
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleL_Trans_IdleR, char_script_Feral) // FUNCTION: SHH 0x10977ba0 // FUNCTION: SHH360 0x82ce85a8

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleL_Trans_IdleR) // FUNCTION: SHH360 0x82cefb30



short sq_idx_Feral_IdleL_Turn_IdleR;
SCRIPT_SEQUENCE(seq_Feral_IdleL_Turn_IdleR, char_script_Feral, "Feral_IdleL_Turn_IdleR", sq_idx_Feral_IdleL_Turn_IdleR) // FUNCTION: SHH 0x10977bd0 // FUNCTION: SHH360 0x82cefb80

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleL_Turn_IdleR) // FUNCTION: SHH 0x10977c20 // FUNCTION: SHH360 0x82cec2f8
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleRToL_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleL_Turn_IdleR) // FUNCTION: SHH 0x10977c50 // FUNCTION: SHH360 0x82cec318
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Turn_IdleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10977d30 // FUNCTION: SHH360 0x82ce85b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Turn_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10977d50 // FUNCTION: SHH360 0x82ce85b8



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Turn_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10977e40 // FUNCTION: SHH360 0x82ce8668



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Turn_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_IdleR, 0, 10, false);) // FUNCTION: SHH 0x10977e80 // FUNCTION: SHH360 0x82ce86b8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Turn_IdleR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10977ed0 // FUNCTION: SHH360 0x82ce8720
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleL_Turn_IdleR, char_script_Feral) // FUNCTION: SHH 0x10977ef0 // FUNCTION: SHH360 0x82ce8728


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleL_Turn_IdleR) // FUNCTION: SHH360 0x82cefbe8



short sq_idx_Feral_IdleL_Trans_RunF;
SCRIPT_SEQUENCE(seq_Feral_IdleL_Trans_RunF, char_script_Feral, "Feral_IdleL_Trans_RunF", sq_idx_Feral_IdleL_Trans_RunF) // FUNCTION: SHH 0x10977f20 // FUNCTION: SHH360 0x82cefc38

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleL_Trans_RunF) // FUNCTION: SHH 0x10977f70 // FUNCTION: SHH360 0x82cec408
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleRToFRun_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleL_Trans_RunF) // FUNCTION: SHH 0x10977fa0 // FUNCTION: SHH360 0x82cec430
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_RunF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10978080 // FUNCTION: SHH360 0x82ce8730
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109780a0 // FUNCTION: SHH360 0x82ce8738


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);
		c.SwitchState(8, false);) // FUNCTION: SHH 0x109780e0 // FUNCTION: SHH360 0x82ce8790


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_RunF, 0, 10, false);) // FUNCTION: SHH 0x10978130 // FUNCTION: SHH360 0x82ce8808


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleL_Trans_RunF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10978160 // FUNCTION: SHH360 0x82ce8828
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleL_Trans_RunF, char_script_Feral) // FUNCTION: SHH 0x10978180 // FUNCTION: SHH360 0x82ce8830
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 27)
	{
		c.Anim_Translate(false, false, true);
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleL_Trans_RunF) // FUNCTION: SHH360 0x82cefca0



short sq_idx_Feral_IdleR_Trans_IdleF;
SCRIPT_SEQUENCE(seq_Feral_IdleR_Trans_IdleF, char_script_Feral, "Feral_IdleR_Trans_IdleF", sq_idx_Feral_IdleR_Trans_IdleF) // FUNCTION: SHH 0x10978200 // FUNCTION: SHH360 0x82cefcf0

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleR_Trans_IdleF) // FUNCTION: SHH 0x10978250 // FUNCTION: SHH360 0x82cec520
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleLToF_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleR_Trans_IdleF) // FUNCTION: SHH 0x10978280 // FUNCTION: SHH360 0x82cec540
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10978360 // FUNCTION: SHH360 0x82ce88b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10978380 // FUNCTION: SHH360 0x82ce88b8



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10978470 // FUNCTION: SHH360 0x82ce8968



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_WalkF, 0, 10, false);) // FUNCTION: SHH 0x109784b0 // FUNCTION: SHH360 0x82ce89b8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10978500 // FUNCTION: SHH360 0x82ce8a20
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleR_Trans_IdleF, char_script_Feral) // FUNCTION: SHH 0x10978520 // FUNCTION: SHH360 0x82ce8a28

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleR_Trans_IdleF) // FUNCTION: SHH360 0x82cefd58



short sq_idx_Feral_IdleF_Trans_IdleR;
SCRIPT_SEQUENCE(seq_Feral_IdleF_Trans_IdleR, char_script_Feral, "Feral_IdleF_Trans_IdleR", sq_idx_Feral_IdleF_Trans_IdleR) // FUNCTION: SHH 0x10978550 // FUNCTION: SHH360 0x82cefda8

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleF_Trans_IdleR) // FUNCTION: SHH 0x109785a0 // FUNCTION: SHH360 0x82cec630
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_IdleFToR_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleF_Trans_IdleR) // FUNCTION: SHH 0x109785d0 // FUNCTION: SHH360 0x82cec650
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109786b0 // FUNCTION: SHH360 0x82ce8a30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x109786d0 // FUNCTION: SHH360 0x82ce8a38




	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109787c0 // FUNCTION: SHH360 0x82ce8ae8




	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_IdleR, 0, 10, false);) // FUNCTION: SHH 0x10978800 // FUNCTION: SHH360 0x82ce8b38


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10978830 // FUNCTION: SHH360 0x82ce8b58
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleF_Trans_IdleR, char_script_Feral) // FUNCTION: SHH 0x10978850 // FUNCTION: SHH360 0x82ce8b60

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleF_Trans_IdleR) // FUNCTION: SHH360 0x82cefe10



short sq_idx_Feral_IdleF_Trans_IdleL;
SCRIPT_SEQUENCE(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, "Feral_IdleF_Trans_IdleL", sq_idx_Feral_IdleF_Trans_IdleL) // FUNCTION: SHH 0x10978880 // FUNCTION: SHH360 0x82cefe60

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleF_Trans_IdleL) // FUNCTION: SHH 0x109788d0 // FUNCTION: SHH360 0x82cec740
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_IdleFToL_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleF_Trans_IdleL) // FUNCTION: SHH 0x10978900 // FUNCTION: SHH360 0x82cec760
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10978a80 // FUNCTION: SHH360 0x82ce8b68
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10978aa0 // FUNCTION: SHH360 0x82ce8b70




	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10978b90 // FUNCTION: SHH360 0x82ce8c20




	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_IdleL, 0, 10, false);) // FUNCTION: SHH 0x10978bd0 // FUNCTION: SHH360 0x82ce8c70


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10978c00 // FUNCTION: SHH360 0x82ce8c90

	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TFrameRangeCondition condition(16, 16, 0), ) // FUNCTION: SHH 0x10978c20 // FUNCTION: SHH360 0x82ce8c98
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_IdleL, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10978c40 // FUNCTION: SHH360 0x82ce8ca0
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleF_Trans_IdleL, char_script_Feral) // FUNCTION: SHH 0x10978c60 // FUNCTION: SHH360 0x82ce8ca8

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleF_Trans_IdleL) // FUNCTION: SHH360 0x82cefec8



short sq_idx_Feral_IdleF_Turn_IdleR;
SCRIPT_SEQUENCE(seq_Feral_IdleF_Turn_IdleR, char_script_Feral, "Feral_IdleF_Turn_IdleR", sq_idx_Feral_IdleF_Turn_IdleR) // FUNCTION: SHH 0x10978c90 // FUNCTION: SHH360 0x82ceff18

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleF_Turn_IdleR) // FUNCTION: SHH 0x10978ce0 // FUNCTION: SHH360 0x82cec8d0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_Run_TurnL90v2";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleF_Turn_IdleR) // FUNCTION: SHH 0x10978d10 // FUNCTION: SHH360 0x82cec8f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10978df0 // FUNCTION: SHH360 0x82ce8cb0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDisableAllRotation = true; c.Anim_Translate(true, false, true); c.Anim_Translate(true, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10978e10 // FUNCTION: SHH360 0x82ce8cb8






	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDisableAllRotation = false; c.Anim_Translate(true, false, true); c.Anim_Translate(true, false, false); c.SwitchState(8, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10978f10 // FUNCTION: SHH360 0x82ce8d88







	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_IdleR, 0, 20, false);) // FUNCTION: SHH 0x10978f80 // FUNCTION: SHH360 0x82ce8e10


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10978fb0 // FUNCTION: SHH360 0x82ce8e30
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleF_Turn_IdleR, char_script_Feral) // FUNCTION: SHH 0x10978fd0 // FUNCTION: SHH360 0x82ce8e38
	if (c.stalkTarget && c.Sequence_GetTick(0) >= 40 && MAbs(c.Target_Angle(0)) > 15.0)
	{
		c.Anim_Translate(false, false, true);
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleF_Turn_IdleR) // FUNCTION: SHH360 0x82ceff80



short sq_idx_Feral_IdleF_Turn_IdleL;
SCRIPT_SEQUENCE(seq_Feral_IdleF_Turn_IdleL, char_script_Feral, "Feral_IdleF_Turn_IdleL", sq_idx_Feral_IdleF_Turn_IdleL) // FUNCTION: SHH 0x109790a0 // FUNCTION: SHH360 0x82ceffd0

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleF_Turn_IdleL) // FUNCTION: SHH 0x109790f0 // FUNCTION: SHH360 0x82cec9e8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_Run_TurnR90v2";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleF_Turn_IdleL) // FUNCTION: SHH 0x10979120 // FUNCTION: SHH360 0x82ceca10
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10979200 // FUNCTION: SHH360 0x82ce8ee0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDisableAllRotation = true; c.Anim_Translate(true, false, true); c.Anim_Translate(true, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10979220 // FUNCTION: SHH360 0x82ce8ee8






	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDisableAllRotation = false; c.Anim_Translate(true, false, true); c.Anim_Translate(true, false, false); c.SwitchState(8, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10979320 // FUNCTION: SHH360 0x82ce8fb8







	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_IdleL, 0, 20, false);) // FUNCTION: SHH 0x10979390 // FUNCTION: SHH360 0x82ce9040


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Turn_IdleL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109793c0 // FUNCTION: SHH360 0x82ce9060
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleF_Turn_IdleL, char_script_Feral) // FUNCTION: SHH 0x109793e0 // FUNCTION: SHH360 0x82ce9068
	if (c.stalkTarget && c.Sequence_GetTick(0) >= 40 && MAbs(c.Target_Angle(0)) > 15.0)
	{
		c.Anim_Translate(false, false, true);
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleF_Turn_IdleL) // FUNCTION: SHH360 0x82cf0038



short sq_idx_Feral_IdleR_Trans_RunF;
SCRIPT_SEQUENCE(seq_Feral_IdleR_Trans_RunF, char_script_Feral, "Feral_IdleR_Trans_RunF", sq_idx_Feral_IdleR_Trans_RunF) // FUNCTION: SHH 0x109794b0 // FUNCTION: SHH360 0x82cf0088

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleR_Trans_RunF) // FUNCTION: SHH 0x10979500 // FUNCTION: SHH360 0x82cecb00
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleLToRunF_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleR_Trans_RunF) // FUNCTION: SHH 0x10979530 // FUNCTION: SHH360 0x82cecb28

	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_RunF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10979610 // FUNCTION: SHH360 0x82ce9110
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10979630 // FUNCTION: SHH360 0x82ce9118


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, true);
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10979670 // FUNCTION: SHH360 0x82ce9170



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_RunF, 0, 10, false);) // FUNCTION: SHH 0x109796b0 // FUNCTION: SHH360 0x82ce91c8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_RunF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109796e0 // FUNCTION: SHH360 0x82ce91e8
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleR_Trans_RunF, char_script_Feral) // FUNCTION: SHH 0x10979700 // FUNCTION: SHH360 0x82ce91f0
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 27)
	{
		c.Anim_Translate(false, false, true);
		c.Rotate_FaceTarget(c.stalkTarget, 800.0f, 0, 0.0f);
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleR_Trans_RunF) // FUNCTION: SHH360 0x82cf00f0



short sq_idx_Feral_IdleR_Trans_IdleL;
SCRIPT_SEQUENCE(seq_Feral_IdleR_Trans_IdleL, char_script_Feral, "Feral_IdleR_Trans_IdleL", sq_idx_Feral_IdleR_Trans_IdleL) // FUNCTION: SHH 0x10979780 // FUNCTION: SHH360 0x82cf0140

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleR_Trans_IdleL) // FUNCTION: SHH 0x109797d0 // FUNCTION: SHH360 0x82cecc18
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleLToR_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleR_Trans_IdleL) // FUNCTION: SHH 0x10979800 // FUNCTION: SHH360 0x82cecc38
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109798e0 // FUNCTION: SHH360 0x82ce9270
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10979900 // FUNCTION: SHH360 0x82ce9278



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109799f0 // FUNCTION: SHH360 0x82ce9328



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_IdleL, 0, 10, false);) // FUNCTION: SHH 0x10979a30 // FUNCTION: SHH360 0x82ce9378
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Trans_IdleL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10979a80 // FUNCTION: SHH360 0x82ce93e0
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleR_Trans_IdleL, char_script_Feral) // FUNCTION: SHH 0x10979aa0 // FUNCTION: SHH360 0x82ce93e8

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleR_Trans_IdleL) // FUNCTION: SHH360 0x82cf01a8



short sq_idx_Feral_IdleR_Turn_IdleL;
SCRIPT_SEQUENCE(seq_Feral_IdleR_Turn_IdleL, char_script_Feral, "Feral_IdleR_Turn_IdleL", sq_idx_Feral_IdleR_Turn_IdleL) // FUNCTION: SHH 0x10979ad0 // FUNCTION: SHH360 0x82cf01f8

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleR_Turn_IdleL) // FUNCTION: SHH 0x10979b20 // FUNCTION: SHH360 0x82cecd28
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleLToR_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleR_Turn_IdleL) // FUNCTION: SHH 0x10979b50 // FUNCTION: SHH360 0x82cecd48
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Turn_IdleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10979c30 // FUNCTION: SHH360 0x82ce93f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Turn_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x10979c50 // FUNCTION: SHH360 0x82ce93f8



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Turn_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false); c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10979d40 // FUNCTION: SHH360 0x82ce94a8



	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Turn_IdleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_IdleL, 0, 10, false);) // FUNCTION: SHH 0x10979d80 // FUNCTION: SHH360 0x82ce94f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleR_Turn_IdleL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10979dd0 // FUNCTION: SHH360 0x82ce9560
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleR_Turn_IdleL, char_script_Feral) // FUNCTION: SHH 0x10979df0 // FUNCTION: SHH360 0x82ce9568

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleR_Turn_IdleL) // FUNCTION: SHH360 0x82cf0260




short sq_idx_Feral_IdleF_Trans_RunF;
SCRIPT_SEQUENCE(seq_Feral_IdleF_Trans_RunF, char_script_Feral, "Feral_IdleF_Trans_RunF", sq_idx_Feral_IdleF_Trans_RunF) // FUNCTION: SHH 0x10979e20 // FUNCTION: SHH360 0x82cf02b0

SCRIPT_SEQUENCE_INIT(seq_Feral_IdleF_Trans_RunF) // FUNCTION: SHH 0x10979e70 // FUNCTION: SHH360 0x82cece38
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_IdleFToRunF_Trans";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_IdleF_Trans_RunF) // FUNCTION: SHH 0x10979ea0 // FUNCTION: SHH360 0x82cece58
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_RunF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10979f80 // FUNCTION: SHH360 0x82ce9570
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10979fa0 // FUNCTION: SHH360 0x82ce9578


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10979fd0 // FUNCTION: SHH360 0x82ce9590


	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_RunF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Omni_Run, 0, 10, false);) // FUNCTION: SHH 0x1097a000 // FUNCTION: SHH360 0x82ce95a8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_IdleF_Trans_RunF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097a050 // FUNCTION: SHH360 0x82ce9610
SCRIPT_SEQUENCE_TICK(seq_Feral_IdleF_Trans_RunF, char_script_Feral) // FUNCTION: SHH 0x1097a070 // FUNCTION: SHH360 0x82ce9618

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_IdleF_Trans_RunF) // FUNCTION: SHH360 0x82cf0318



short sq_idx_Feral_Run_TurnL90;
SCRIPT_SEQUENCE(seq_Feral_Run_TurnL90, char_script_Feral, "Feral_Run_TurnL90", sq_idx_Feral_Run_TurnL90) // FUNCTION: SHH 0x1097a0a0 // FUNCTION: SHH360 0x82cf0368

SCRIPT_SEQUENCE_INIT(seq_Feral_Run_TurnL90) // FUNCTION: SHH 0x1097a0f0 // FUNCTION: SHH360 0x82cecf48
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_Run_TurnL90";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Run_TurnL90) // FUNCTION: SHH 0x1097a120 // FUNCTION: SHH360 0x82cecf68
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Run_TurnL90, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097a1c0 // FUNCTION: SHH360 0x82ce9620
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Run_TurnL90, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Omni_Run, 0, 10, false);) // FUNCTION: SHH 0x1097a1e0 // FUNCTION: SHH360 0x82ce9628
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Run_TurnL90, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097a230 // FUNCTION: SHH360 0x82ce9690
SCRIPT_SEQUENCE_TICK(seq_Feral_Run_TurnL90, char_script_Feral) // FUNCTION: SHH 0x1097a250 // FUNCTION: SHH360 0x82ce9698
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Run_TurnL90) // FUNCTION: SHH360 0x82cf03d0



short sq_idx_Feral_Run_TurnR90;
SCRIPT_SEQUENCE(seq_Feral_Run_TurnR90, char_script_Feral, "Feral_Run_TurnR90", sq_idx_Feral_Run_TurnR90) // FUNCTION: SHH 0x1097a290 // FUNCTION: SHH360 0x82cf0420

SCRIPT_SEQUENCE_INIT(seq_Feral_Run_TurnR90) // FUNCTION: SHH 0x1097a2e0 // FUNCTION: SHH360 0x82ced028
	m_defaultCategory.Set(_sqcat_smoothinterp);


	m_animName = "FRL_Run_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Run_TurnR90) // FUNCTION: SHH 0x1097a310 // FUNCTION: SHH360 0x82ced048
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Run_TurnR90, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097a3b0 // FUNCTION: SHH360 0x82ce96d8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Run_TurnR90, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Omni_Run, 0, 10, false);) // FUNCTION: SHH 0x1097a3d0 // FUNCTION: SHH360 0x82ce96e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Run_TurnR90, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097a420 // FUNCTION: SHH360 0x82ce9748
SCRIPT_SEQUENCE_TICK(seq_Feral_Run_TurnR90, char_script_Feral) // FUNCTION: SHH 0x1097a440 // FUNCTION: SHH360 0x82ce9750
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Run_TurnR90) // FUNCTION: SHH360 0x82cf0488



short sq_idx_Feral_TurnL_180;
SCRIPT_SEQUENCE(seq_Feral_TurnL_180, char_script_Feral, "Feral_TurnL_180", sq_idx_Feral_TurnL_180) // FUNCTION: SHH 0x1097a480 // FUNCTION: SHH360 0x82cf04d8

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnL_180) // FUNCTION: SHH 0x1097a4d0 // FUNCTION: SHH360 0x82ced108
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_TurnL180";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnL_180) // FUNCTION: SHH 0x1097a500 // FUNCTION: SHH360 0x82ced130
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097a5e0 // FUNCTION: SHH360 0x82ce9790
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097a600 // FUNCTION: SHH360 0x82ce9798


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097a630 // FUNCTION: SHH360 0x82ce97b8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097a660 // FUNCTION: SHH360 0x82ce97d8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097a6b0 // FUNCTION: SHH360 0x82ce9840
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnL_180, char_script_Feral) // FUNCTION: SHH 0x1097a6d0 // FUNCTION: SHH360 0x82ce9848
	TVector vFacing;
	c.AI_GetFacingToTarget(vFacing);
	if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(vFacing, 250.0f, false, false); }




SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnL_180) // FUNCTION: SHH360 0x82cf0540



short sq_idx_Feral_TurnR_180_Nav;
SCRIPT_SEQUENCE(seq_Feral_TurnR_180_Nav, char_script_Feral, "Feral_TurnR_180_Nav", sq_idx_Feral_TurnR_180_Nav) // FUNCTION: SHH 0x1097a780 // FUNCTION: SHH360 0x82cf0590

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnR_180_Nav) // FUNCTION: SHH 0x1097a7d0 // FUNCTION: SHH360 0x82ced220
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_TurnR180";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnR_180_Nav) // FUNCTION: SHH 0x1097a800 // FUNCTION: SHH360 0x82ced248
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Nav, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097a8e0 // FUNCTION: SHH360 0x82ce98e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097a900 // FUNCTION: SHH360 0x82ce98e8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097a930 // FUNCTION: SHH360 0x82ce9908


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097a960 // FUNCTION: SHH360 0x82ce9928
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Nav, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097a9b0 // FUNCTION: SHH360 0x82ce9990
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnR_180_Nav, char_script_Feral) // FUNCTION: SHH 0x1097a9d0 // FUNCTION: SHH360 0x82ced338
	TVector vFaceDir = c.AI_GetBrain().Get_MoveDir();
	if (vFaceDir.IsZero()) { c.AI_GetFacingDirWorld(vFaceDir, 0); }
	bool bRotated = false;
	if (vFaceDir.IsNonZero())
	{
		float ang = c.AI_GetAngleToFacing(vFaceDir);
		if (MAbs(ang) > 15.0) { c.Rotate_TowardsFacing(vFaceDir, 200.0f, false, false); bRotated = true; }
	}
	if (!bRotated) { c.BlendFromCommittedState(-1, -1); }












SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnR_180_Nav) // FUNCTION: SHH360 0x82cf05f8



short sq_idx_Feral_TurnL_180_Nav;
SCRIPT_SEQUENCE(seq_Feral_TurnL_180_Nav, char_script_Feral, "Feral_TurnL_180_Nav", sq_idx_Feral_TurnL_180_Nav) // FUNCTION: SHH 0x1097aba0 // FUNCTION: SHH360 0x82cf0648

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnL_180_Nav) // FUNCTION: SHH 0x1097abf0 // FUNCTION: SHH360 0x82ced478
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_TurnL180";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnL_180_Nav) // FUNCTION: SHH 0x1097ac20 // FUNCTION: SHH360 0x82ced4a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Nav, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097ad00 // FUNCTION: SHH360 0x82ce9998
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097ad20 // FUNCTION: SHH360 0x82ce99a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097ad50 // FUNCTION: SHH360 0x82ce99c0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Nav, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097ad80 // FUNCTION: SHH360 0x82ce99e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Nav, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097add0 // FUNCTION: SHH360 0x82ce9a48
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnL_180_Nav, char_script_Feral) // FUNCTION: SHH 0x1097adf0 // FUNCTION: SHH360 0x82ced590
	TVector vFaceDir = c.AI_GetBrain().Get_MoveDir();
	if (vFaceDir.IsZero()) { c.AI_GetFacingDirWorld(vFaceDir, 0); }
	bool bRotated = false;
	if (vFaceDir.IsNonZero())
	{
		float ang = c.AI_GetAngleToFacing(vFaceDir);
		if (MAbs(ang) > 15.0) { c.Rotate_TowardsFacing(vFaceDir, 200.0f, false, false); bRotated = true; }
	}
	if (!bRotated) { c.BlendFromCommittedState(-1, -1); }













SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnL_180_Nav) // FUNCTION: SHH360 0x82cf06b0



short sq_idx_Feral_TurnR_180;
SCRIPT_SEQUENCE(seq_Feral_TurnR_180, char_script_Feral, "Feral_TurnR_180", sq_idx_Feral_TurnR_180) // FUNCTION: SHH 0x1097afc0 // FUNCTION: SHH360 0x82cf0700

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnR_180) // FUNCTION: SHH 0x1097b010 // FUNCTION: SHH360 0x82ced6d0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_TurnR180";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnR_180) // FUNCTION: SHH 0x1097b040 // FUNCTION: SHH360 0x82ced6f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097b120 // FUNCTION: SHH360 0x82ce9a50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDisableAllRotation = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097b140 // FUNCTION: SHH360 0x82ce9a58


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097b170 // FUNCTION: SHH360 0x82ce9a78


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097b1a0 // FUNCTION: SHH360 0x82ce9a98
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097b1f0 // FUNCTION: SHH360 0x82ce9b00
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnR_180, char_script_Feral) // FUNCTION: SHH 0x1097b210 // FUNCTION: SHH360 0x82ce9b08
	TVector vFacing;
	c.AI_GetFacingToTarget(vFacing);
	if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(vFacing, 250.0f, false, false); }




SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnR_180) // FUNCTION: SHH360 0x82cf0768


short sq_idx_Feral_TurnR_180_Hop;
SCRIPT_SEQUENCE(seq_Feral_TurnR_180_Hop, char_script_Feral, "Feral_TurnR_180_Hop", sq_idx_Feral_TurnR_180_Hop) // FUNCTION: SHH 0x1097b2c0 // FUNCTION: SHH360 0x82cf07b8
bool bRotating;

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnR_180_Hop) // FUNCTION: SHH 0x1097b310 // FUNCTION: SHH360 0x82ced7e8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_Hop_TurnR180";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnR_180_Hop) // FUNCTION: SHH 0x1097b340 // FUNCTION: SHH360 0x82ced810
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097b4c0 // FUNCTION: SHH360 0x82ce9ba0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), bRotating = false; c.bDisableAllRotation = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097b4e0 // FUNCTION: SHH360 0x82ce9ba8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097b520 // FUNCTION: SHH360 0x82ce9bd0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097b550 // FUNCTION: SHH360 0x82ce9bf0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x1097b5a0 // FUNCTION: SHH360 0x82ce9c58

	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TFrameRangeCondition condition(16, 16, 0), bRotating = true;) // FUNCTION: SHH 0x1097b5c0 // FUNCTION: SHH360 0x82ce9c60

	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_180_Hop, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x1097b5e0 // FUNCTION: SHH360 0x82ce9c70
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnR_180_Hop, char_script_Feral) // FUNCTION: SHH 0x1097b600 // FUNCTION: SHH360 0x82ce9c78
	if (bRotating)
	{
		TVector vFacing;
		c.AI_GetFacingToTarget(vFacing);
		if (!vFacing.IsZero()) { c.Rotate_TowardsFacing(vFacing, 200.0f, false, false); }
	}




SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnR_180_Hop) // FUNCTION: SHH360 0x82cf0820



short sq_idx_Feral_TurnR_90_Hop;
SCRIPT_SEQUENCE(seq_Feral_TurnR_90_Hop, char_script_Feral, "Feral_TurnR_90_Hop", sq_idx_Feral_TurnR_90_Hop) // FUNCTION: SHH 0x1097b6c0 // FUNCTION: SHH360 0x82cf0870
bool bRotating;


SCRIPT_SEQUENCE_INIT(seq_Feral_TurnR_90_Hop) // FUNCTION: SHH 0x1097b710 // FUNCTION: SHH360 0x82ced980
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_Hop_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnR_90_Hop) // FUNCTION: SHH 0x1097b740 // FUNCTION: SHH360 0x82ced9a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097b8c0 // FUNCTION: SHH360 0x82ce9d20



	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), bRotating = false; c.bDisableAllRotation = true; c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097b8e0 // FUNCTION: SHH360 0x82ce9d28


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false;
		c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097b920 // FUNCTION: SHH360 0x82ce9d50


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097b950 // FUNCTION: SHH360 0x82ce9d70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x1097b9a0 // FUNCTION: SHH360 0x82ce9dd8

	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TFrameRangeCondition condition(16, 16, 0), bRotating = true;) // FUNCTION: SHH 0x1097b9c0 // FUNCTION: SHH360 0x82ce9de0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnR_90_Hop, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x1097b9e0 // FUNCTION: SHH360 0x82ce9df0
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnR_90_Hop, char_script_Feral) // FUNCTION: SHH 0x1097ba00 // FUNCTION: SHH360 0x82ce9df8
	if (bRotating)
	{
		const TVector& vMoveDir = c.AI_GetBrain().Get_MoveDir();
		if (vMoveDir.IsNonZero())
		{
			float ang = c.AI_GetAngleToFacing(vMoveDir);
			if (MAbs(ang) > 1.0) { c.Rotate_TowardsFacing(vMoveDir, 250.0f, false, false); }
		}
	}





SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnR_90_Hop) // FUNCTION: SHH360 0x82cf08d8




short sq_idx_Feral_TurnL_180_Hop;
SCRIPT_SEQUENCE(seq_Feral_TurnL_180_Hop, char_script_Feral, "Feral_TurnL_180_Hop", sq_idx_Feral_TurnL_180_Hop) // FUNCTION: SHH 0x1097bb10 // FUNCTION: SHH360 0x82cf0928

SCRIPT_SEQUENCE_INIT(seq_Feral_TurnL_180_Hop) // FUNCTION: SHH 0x1097bb60 // FUNCTION: SHH360 0x82cedb10
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_Hop_TurnL180";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnL_180_Hop) // FUNCTION: SHH 0x1097bb90 // FUNCTION: SHH360 0x82cedb38
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Hop, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097bc70 // FUNCTION: SHH360 0x82ce9ec8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1097bc90 // FUNCTION: SHH360 0x82ce9ed0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097bcc0 // FUNCTION: SHH360 0x82ce9ee8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097bcf0 // FUNCTION: SHH360 0x82ce9f00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_180_Hop, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097bd40 // FUNCTION: SHH360 0x82ce9f68
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnL_180_Hop, char_script_Feral) // FUNCTION: SHH 0x1097bd60 // FUNCTION: SHH360 0x82ce9f70

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnL_180_Hop) // FUNCTION: SHH360 0x82cf0990



short sq_idx_Feral_TurnL_90_Hop;
SCRIPT_SEQUENCE(seq_Feral_TurnL_90_Hop, char_script_Feral, "Feral_TurnL_90_Hop", sq_idx_Feral_TurnL_90_Hop) // FUNCTION: SHH 0x1097bd90 // FUNCTION: SHH360 0x82cf09e0
bool bRotating;


SCRIPT_SEQUENCE_INIT(seq_Feral_TurnL_90_Hop) // FUNCTION: SHH 0x1097bde0 // FUNCTION: SHH360 0x82cedc28
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "FRL_Hop_TurnL90";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_TurnL_90_Hop) // FUNCTION: SHH 0x1097be10 // FUNCTION: SHH360 0x82cedc50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097bf90 // FUNCTION: SHH360 0x82ce9f78
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Anim_Translate(false, false, false);

		c.bDisableAllRotation = true;) // FUNCTION: SHH 0x1097bfb0 // FUNCTION: SHH360 0x82ce9f80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDisableAllRotation = false; c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1097bfe0 // FUNCTION: SHH360 0x82ce9fc8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Blend(sq_idx_Feral_Idle, 0, 10, false);) // FUNCTION: SHH 0x1097c010 // FUNCTION: SHH360 0x82ce9fe8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x1097c060 // FUNCTION: SHH360 0x82cea050
	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TFrameRangeCondition condition(16, 16, 0), bRotating = true;) // FUNCTION: SHH 0x1097c080 // FUNCTION: SHH360 0x82cea058

	SCRIPT_SEQUENCE_EVENT(seq_Feral_TurnL_90_Hop, char_script_Feral, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x1097c0a0 // FUNCTION: SHH360 0x82cea068
SCRIPT_SEQUENCE_TICK(seq_Feral_TurnL_90_Hop, char_script_Feral) // FUNCTION: SHH 0x1097c0c0 // FUNCTION: SHH360 0x82cea070
	if (bRotating)
	{
		const TVector& vMoveDir = c.AI_GetBrain().Get_MoveDir();
		if (vMoveDir.IsNonZero())
		{
			float ang = c.AI_GetAngleToFacing(vMoveDir);
			if (MAbs(ang) > 1.0) { c.Rotate_TowardsFacing(vMoveDir, 250.0f, false, false); }
		}
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_TurnL_90_Hop) // FUNCTION: SHH360 0x82cf0a48










short sq_idx_Feral_Stride_Left;
SCRIPT_SEQUENCE(seq_Feral_Stride_Left, char_script_Feral, "Feral_Stride_Left", sq_idx_Feral_Stride_Left) // FUNCTION: SHH 0x1097c1d0 // FUNCTION: SHH360 0x82cf0a98

SCRIPT_SEQUENCE_INIT(seq_Feral_Stride_Left) // FUNCTION: SHH 0x1097c220 // FUNCTION: SHH360 0x82ceddc0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_RunF_StrideL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Stride_Left) // FUNCTION: SHH 0x1097c260 // FUNCTION: SHH360 0x82ceddf8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stride_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097c300 // FUNCTION: SHH360 0x82cea140
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stride_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_RunF_Attack, 0, 10, false);) // FUNCTION: SHH 0x1097c320 // FUNCTION: SHH360 0x82cea148


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stride_Left, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097c350 // FUNCTION: SHH360 0x82cea168
SCRIPT_SEQUENCE_TICK(seq_Feral_Stride_Left, char_script_Feral) // FUNCTION: SHH 0x1097c370 // FUNCTION: SHH360 0x82cea170

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Stride_Left) // FUNCTION: SHH360 0x82cf0b00



short sq_idx_Feral_Stride_Right;
SCRIPT_SEQUENCE(seq_Feral_Stride_Right, char_script_Feral, "Feral_Stride_Right", sq_idx_Feral_Stride_Right) // FUNCTION: SHH 0x1097c3a0 // FUNCTION: SHH360 0x82cf0b50

SCRIPT_SEQUENCE_INIT(seq_Feral_Stride_Right) // FUNCTION: SHH 0x1097c3f0 // FUNCTION: SHH360 0x82cedeb8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_RunF_StrideR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Stride_Right) // FUNCTION: SHH 0x1097c430 // FUNCTION: SHH360 0x82cedef0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stride_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097c4d0 // FUNCTION: SHH360 0x82cea178
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stride_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_RunF_Attack, 0, 10, false);) // FUNCTION: SHH 0x1097c4f0 // FUNCTION: SHH360 0x82cea180


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Stride_Right, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097c520 // FUNCTION: SHH360 0x82cea1a0
SCRIPT_SEQUENCE_TICK(seq_Feral_Stride_Right, char_script_Feral) // FUNCTION: SHH 0x1097c540 // FUNCTION: SHH360 0x82cea1a8

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Stride_Right) // FUNCTION: SHH360 0x82cf0bb8










short sq_idx_Feral_Jump_Launch;
SCRIPT_SEQUENCE(seq_Feral_Jump_Launch, char_script_Feral, "Feral_Jump_Launch", sq_idx_Feral_Jump_Launch) // FUNCTION: SHH 0x1097c570 // FUNCTION: SHH360 0x82cf0c08

SCRIPT_SEQUENCE_INIT(seq_Feral_Jump_Launch) // FUNCTION: SHH 0x1097c5c0 // FUNCTION: SHH360 0x82cedfb0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);

	m_animName = "FRL_Jump_Up";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Jump_Launch) // FUNCTION: SHH 0x1097c600 // FUNCTION: SHH360 0x82cedfe8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_Launch, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097c6a0 // FUNCTION: SHH360 0x82cea1b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_Launch, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_Jump_In_Air, 0, 0, false);) // FUNCTION: SHH 0x1097c6c0 // FUNCTION: SHH360 0x82cea1b8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_Launch, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097c6f0 // FUNCTION: SHH360 0x82cea1d8
SCRIPT_SEQUENCE_TICK(seq_Feral_Jump_Launch, char_script_Feral) // FUNCTION: SHH 0x1097c710 // FUNCTION: SHH360 0x82cea1e0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Jump_Launch) // FUNCTION: SHH360 0x82cf0c70



short sq_idx_Feral_Jump_In_Air;
SCRIPT_SEQUENCE(seq_Feral_Jump_In_Air, char_script_Feral, "Feral_Jump_In_Air", sq_idx_Feral_Jump_In_Air) // FUNCTION: SHH 0x1097c740 // FUNCTION: SHH360 0x82cf0cc0

SCRIPT_SEQUENCE_INIT(seq_Feral_Jump_In_Air) // FUNCTION: SHH 0x1097c790 // FUNCTION: SHH360 0x82cee0a8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_inair);

	m_animName = "FRL_Jump_InAir";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Jump_In_Air) // FUNCTION: SHH 0x1097c7e0 // FUNCTION: SHH360 0x82cee0e8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_In_Air, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097c880 // FUNCTION: SHH360 0x82cea1e8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_In_Air, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_Jump_Landing, 0, 10, false);) // FUNCTION: SHH 0x1097c8a0 // FUNCTION: SHH360 0x82cea1f0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_In_Air, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097c8d0 // FUNCTION: SHH360 0x82cea210
SCRIPT_SEQUENCE_TICK(seq_Feral_Jump_In_Air, char_script_Feral) // FUNCTION: SHH 0x1097c8f0 // FUNCTION: SHH360 0x82cea218
	if (c.bOnSolidGround && c.Sequence_GetTick(0) > 10)
	{
		c.Blend(sq_idx_Feral_Jump_Landing, 0, 10, false);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Jump_In_Air) // FUNCTION: SHH360 0x82cf0d28



short sq_idx_Feral_Jump_Landing;
SCRIPT_SEQUENCE(seq_Feral_Jump_Landing, char_script_Feral, "Feral_Jump_Landing", sq_idx_Feral_Jump_Landing) // FUNCTION: SHH 0x1097c950 // FUNCTION: SHH360 0x82cf0d78

SCRIPT_SEQUENCE_INIT(seq_Feral_Jump_Landing) // FUNCTION: SHH 0x1097c9a0 // FUNCTION: SHH360 0x82cee1a8
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_Jump_Land";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Jump_Landing) // FUNCTION: SHH 0x1097c9e0 // FUNCTION: SHH360 0x82cee1d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_Landing, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097ca80 // FUNCTION: SHH360 0x82cea280
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_Landing, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1097caa0 // FUNCTION: SHH360 0x82cea288




	SCRIPT_SEQUENCE_EVENT(seq_Feral_Jump_Landing, char_script_Feral, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x1097cad0 // FUNCTION: SHH360 0x82cea298
SCRIPT_SEQUENCE_TICK(seq_Feral_Jump_Landing, char_script_Feral) // FUNCTION: SHH 0x1097caf0 // FUNCTION: SHH360 0x82cea2a0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Jump_Landing) // FUNCTION: SHH360 0x82cf0de0










short sq_idx_Feral_Feasting;
SCRIPT_SEQUENCE(seq_Feral_Feasting, char_script_Feral, "Feral_Feasting", sq_idx_Feral_Feasting) // FUNCTION: SHH 0x1097cb20 // FUNCTION: SHH360 0x82cf0e30

SCRIPT_SEQUENCE_INIT(seq_Feral_Feasting) // FUNCTION: SHH 0x1097cb70 // FUNCTION: SHH360 0x82cee298
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_Feeding";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Feasting) // FUNCTION: SHH 0x1097cbb0 // FUNCTION: SHH360 0x82cee2d0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097cc70 // FUNCTION: SHH360 0x82cea2a8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x1097cc90 // FUNCTION: SHH360 0x82cea2b0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x1097cd70 // FUNCTION: SHH360 0x82cea350


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097cda0 // FUNCTION: SHH360 0x82cea360
SCRIPT_SEQUENCE_TICK(seq_Feral_Feasting, char_script_Feral) // FUNCTION: SHH 0x1097cdc0 // FUNCTION: SHH360 0x82cea368
	if (c.Target_DistanceWithin(400.0f, c.stalkTarget)) { if (c.TargetInFOV(90.0f, 0, false, c.stalkTarget)) { c.Blend(sq_idx_Feral_Feasting_AlertF, 0, 10, false); } else { if (c.TargetInFOV(90.0f, 6, false, c.stalkTarget)) { c.Blend(sq_idx_Feral_Feasting_AlertL, 0, 10, false); } else { if (c.TargetInFOV(90.0f, 2, false, c.stalkTarget)) { c.Blend(sq_idx_Feral_Feasting_AlertR, 0, 10, false); } else { c.Blend(sq_idx_Feral_Feasting_AlertL, 0, 10, false); c.Rotate_FaceTarget(c.stalkTarget, 200.0f, 0, 0.0f); } } } }



















SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Feasting) // FUNCTION: SHH360 0x82cf0e98



short sq_idx_Feral_Feasting2;
SCRIPT_SEQUENCE(seq_Feral_Feasting2, char_script_Feral, "Feral_Feasting2", sq_idx_Feral_Feasting2) // FUNCTION: SHH 0x1097cf10 // FUNCTION: SHH360 0x82cf0ee8

SCRIPT_SEQUENCE_INIT(seq_Feral_Feasting2) // FUNCTION: SHH 0x1097cf60 // FUNCTION: SHH360 0x82cee3a8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_Feeding2";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Feasting2) // FUNCTION: SHH 0x1097cfa0 // FUNCTION: SHH360 0x82cee3e0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting2, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097d060 // FUNCTION: SHH360 0x82cea4b8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting2, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x1097d080 // FUNCTION: SHH360 0x82cea4c0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting2, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x1097d160 // FUNCTION: SHH360 0x82cea560


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting2, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097d190 // FUNCTION: SHH360 0x82cea570
SCRIPT_SEQUENCE_TICK(seq_Feral_Feasting2, char_script_Feral) // FUNCTION: SHH 0x1097d1b0 // FUNCTION: SHH360 0x82cea578
	if (c.Target_DistanceWithin(400.0f, c.stalkTarget)) { if (c.TargetInFOV(90.0f, 0, false, c.stalkTarget)) { c.Blend(sq_idx_Feral_Feasting_AlertF, 0, 10, false); } else { if (c.TargetInFOV(90.0f, 6, false, c.stalkTarget)) { c.Blend(sq_idx_Feral_Feasting_AlertL, 0, 10, false); } else { if (c.TargetInFOV(90.0f, 2, false, c.stalkTarget)) { c.Blend(sq_idx_Feral_Feasting_AlertR, 0, 10, false); } else { c.Blend(sq_idx_Feral_Feasting_AlertL, 0, 10, false); c.Rotate_FaceTarget(c.stalkTarget, 200.0f, 0, 0.0f); } } } }




















SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Feasting2) // FUNCTION: SHH360 0x82cf0f50



short sq_idx_Feral_Feasting_AlertL;
SCRIPT_SEQUENCE(seq_Feral_Feasting_AlertL, char_script_Feral, "Feral_Feasting_AlertL", sq_idx_Feral_Feasting_AlertL) // FUNCTION: SHH 0x1097d300 // FUNCTION: SHH360 0x82cf0fa0

SCRIPT_SEQUENCE_INIT(seq_Feral_Feasting_AlertL) // FUNCTION: SHH 0x1097d350 // FUNCTION: SHH360 0x82cee4b8
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_Feeding_AlertL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Feasting_AlertL) // FUNCTION: SHH 0x1097d390 // FUNCTION: SHH360 0x82cee4e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097d470 // FUNCTION: SHH360 0x82cea6c8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x1097d490 // FUNCTION: SHH360 0x82cea6d0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x1097d570 // FUNCTION: SHH360 0x82cea770


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1097d5a0 // FUNCTION: SHH360 0x82cea780


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097d5d0 // FUNCTION: SHH360 0x82cea790
SCRIPT_SEQUENCE_TICK(seq_Feral_Feasting_AlertL, char_script_Feral) // FUNCTION: SHH 0x1097d5f0 // FUNCTION: SHH360 0x82cea798

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Feasting_AlertL) // FUNCTION: SHH360 0x82cf1008



short sq_idx_Feral_Feasting_AlertR;
SCRIPT_SEQUENCE(seq_Feral_Feasting_AlertR, char_script_Feral, "Feral_Feasting_AlertR", sq_idx_Feral_Feasting_AlertR) // FUNCTION: SHH 0x1097d620 // FUNCTION: SHH360 0x82cf1058

SCRIPT_SEQUENCE_INIT(seq_Feral_Feasting_AlertR) // FUNCTION: SHH 0x1097d670 // FUNCTION: SHH360 0x82cee5d0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_Feeding_AlertR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Feasting_AlertR) // FUNCTION: SHH 0x1097d6b0 // FUNCTION: SHH360 0x82cee5f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097d790 // FUNCTION: SHH360 0x82cea7a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x1097d7b0 // FUNCTION: SHH360 0x82cea7a8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x1097d890 // FUNCTION: SHH360 0x82cea848


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1097d8c0 // FUNCTION: SHH360 0x82cea858


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097d8f0 // FUNCTION: SHH360 0x82cea868
SCRIPT_SEQUENCE_TICK(seq_Feral_Feasting_AlertR, char_script_Feral) // FUNCTION: SHH 0x1097d910 // FUNCTION: SHH360 0x82cea870

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Feasting_AlertR) // FUNCTION: SHH360 0x82cf10c0



short sq_idx_Feral_Feasting_AlertF;
SCRIPT_SEQUENCE(seq_Feral_Feasting_AlertF, char_script_Feral, "Feral_Feasting_AlertF", sq_idx_Feral_Feasting_AlertF) // FUNCTION: SHH 0x1097d940 // FUNCTION: SHH360 0x82cf1110

SCRIPT_SEQUENCE_INIT(seq_Feral_Feasting_AlertF) // FUNCTION: SHH 0x1097d990 // FUNCTION: SHH360 0x82cee6e8
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_Feeding_AlertF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Feasting_AlertF) // FUNCTION: SHH 0x1097d9d0 // FUNCTION: SHH360 0x82cee710
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097dab0 // FUNCTION: SHH360 0x82cea878
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.FX_SpawnTransient(c.fxFeralDrool, TIDStringLiteral("IDS_FX_FERAL_DROOL01")); c.FX_AttachBone(c.fxFeralDrool, TIDStringLiteral("snarl"), false, 0); c.FX_SendEvent(c.fxFeralDrool, PEM_TRIGGER);) // FUNCTION: SHH 0x1097dad0 // FUNCTION: SHH360 0x82cea880


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SendEvent(c.fxFeralDrool, PEM_UNTRIGGER);) // FUNCTION: SHH 0x1097dbb0 // FUNCTION: SHH360 0x82cea920


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1097dbe0 // FUNCTION: SHH360 0x82cea930


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Feasting_AlertF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097dc10 // FUNCTION: SHH360 0x82cea940
SCRIPT_SEQUENCE_TICK(seq_Feral_Feasting_AlertF, char_script_Feral) // FUNCTION: SHH 0x1097dc30 // FUNCTION: SHH360 0x82cea948

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Feasting_AlertF) // FUNCTION: SHH360 0x82cf1178










short sq_idx_Feral_Shake;
SCRIPT_SEQUENCE(seq_Feral_Shake, char_script_Feral, "Feral_Shake", sq_idx_Feral_Shake) // FUNCTION: SHH 0x1097dc60 // FUNCTION: SHH360 0x82cf11c8

SCRIPT_SEQUENCE_INIT(seq_Feral_Shake) // FUNCTION: SHH 0x1097dcb0 // FUNCTION: SHH360 0x82cee800
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_Idle_Tremor";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Shake) // FUNCTION: SHH 0x1097dce0 // FUNCTION: SHH360 0x82cee820

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Shake, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097dd60 // FUNCTION: SHH360 0x82cea950
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Shake, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097dd80 // FUNCTION: SHH360 0x82cea958
SCRIPT_SEQUENCE_TICK(seq_Feral_Shake, char_script_Feral) // FUNCTION: SHH 0x1097dda0 // FUNCTION: SHH360 0x82cea960

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Shake) // FUNCTION: SHH360 0x82cf1230



short sq_idx_Feral_Shake_IdleR;
SCRIPT_SEQUENCE(seq_Feral_Shake_IdleR, char_script_Feral, "Feral_Shake_IdleR", sq_idx_Feral_Shake_IdleR) // FUNCTION: SHH 0x1097ddd0 // FUNCTION: SHH360 0x82cf1280

SCRIPT_SEQUENCE_INIT(seq_Feral_Shake_IdleR) // FUNCTION: SHH 0x1097de20 // FUNCTION: SHH360 0x82cee8c8
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_IdleR_HeadShake";
	m_style = 1;
	m_speed = 5.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Shake_IdleR) // FUNCTION: SHH 0x1097de60 // FUNCTION: SHH360 0x82cee8f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Shake_IdleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097dee0 // FUNCTION: SHH360 0x82cea968
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Shake_IdleR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097df00 // FUNCTION: SHH360 0x82cea970
SCRIPT_SEQUENCE_TICK(seq_Feral_Shake_IdleR, char_script_Feral) // FUNCTION: SHH 0x1097df20 // FUNCTION: SHH360 0x82cea978

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Shake_IdleR) // FUNCTION: SHH360 0x82cf12e8



short sq_idx_Feral_Shake_IdleL;
SCRIPT_SEQUENCE(seq_Feral_Shake_IdleL, char_script_Feral, "Feral_Shake_IdleL", sq_idx_Feral_Shake_IdleL) // FUNCTION: SHH 0x1097df50 // FUNCTION: SHH360 0x82cf1338

SCRIPT_SEQUENCE_INIT(seq_Feral_Shake_IdleL) // FUNCTION: SHH 0x1097dfa0 // FUNCTION: SHH360 0x82cee9a0
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_IdleL_HeadShake";
	m_style = 1;
	m_speed = 5.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Shake_IdleL) // FUNCTION: SHH 0x1097dfe0 // FUNCTION: SHH360 0x82cee9d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Shake_IdleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097e060 // FUNCTION: SHH360 0x82cea980
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Shake_IdleL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097e080 // FUNCTION: SHH360 0x82cea988
SCRIPT_SEQUENCE_TICK(seq_Feral_Shake_IdleL, char_script_Feral) // FUNCTION: SHH 0x1097e0a0 // FUNCTION: SHH360 0x82cea990

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Shake_IdleL) // FUNCTION: SHH360 0x82cf13a0



short sq_idx_Feral_Walk_L;
SCRIPT_SEQUENCE(seq_Feral_Walk_L, char_script_Feral, "Feral_Walk_L", sq_idx_Feral_Walk_L) // FUNCTION: SHH 0x1097e0d0 // FUNCTION: SHH360 0x82cf13f0

SCRIPT_SEQUENCE_INIT(seq_Feral_Walk_L) // FUNCTION: SHH 0x1097e120 // FUNCTION: SHH360 0x82ceea78
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "FRL_L_WalkF_HeadL";
	m_style = 1;
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Walk_L) // FUNCTION: SHH 0x1097e160 // FUNCTION: SHH360 0x82ceeaa8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Walk_L, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1097e1e0 // FUNCTION: SHH360 0x82cea998
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Walk_L, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1097e200 // FUNCTION: SHH360 0x82cea9a0
SCRIPT_SEQUENCE_TICK(seq_Feral_Walk_L, char_script_Feral) // FUNCTION: SHH 0x1097e220 // FUNCTION: SHH360 0x82cea9a8

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Walk_L) // FUNCTION: SHH360 0x82cf1458
// FUNCTION: SHH360 0x82ce7050 ?IsNextSequence@TScriptCharacter@scripting@@QAA_NPAUTSequence@2@@Z

// FUNCTION: SHH360 0x831b2c80 static ??__Eseq_Feral_Idle_inst@seq_Feral_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2cf8 static ??__Eseq_Feral_Stalk_Idle_inst@seq_Feral_Stalk_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2d70 static ??__Eseq_Feral_IdleL_inst@seq_Feral_IdleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2de8 static ??__Eseq_Feral_IdleR_inst@seq_Feral_IdleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2e60 static ??__Eseq_Feral_Dazed_Idle_inst@seq_Feral_Dazed_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2ed8 static ??__Eseq_Feral_Omni_Walk_inst@seq_Feral_Omni_Walk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2f50 static ??__Eseq_Feral_Omni_Run_inst@seq_Feral_Omni_Run_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2fc8 static ??__Eseq_Feral_StalkF_inst@seq_Feral_StalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3040 static ??__Eseq_Feral_StalkB_inst@seq_Feral_StalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b30b8 static ??__Eseq_Feral_StalkL_inst@seq_Feral_StalkL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3130 static ??__Eseq_Feral_StalkR_inst@seq_Feral_StalkR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b31a8 static ??__Eseq_Feral_Omni_Stalk_inst@seq_Feral_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3220 static ??__Eseq_Feral_RunF_inst@seq_Feral_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3298 static ??__Eseq_Feral_RunF_Nav_inst@seq_Feral_RunF_Nav_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3310 static ??__Eseq_Feral_WalkF_inst@seq_Feral_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3388 static ??__Eseq_Feral_TurnL_inst@seq_Feral_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3400 static ??__Eseq_Feral_TurnR_inst@seq_Feral_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3478 static ??__Eseq_Feral_TurnL_Stalk_inst@seq_Feral_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b34f0 static ??__Eseq_Feral_TurnR_Stalk_inst@seq_Feral_TurnR_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3568 static ??__Eseq_Feral_IdleL_Trans_IdleF_inst@seq_Feral_IdleL_Trans_IdleF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b35e0 static ??__Eseq_Feral_IdleL_Trans_IdleR_inst@seq_Feral_IdleL_Trans_IdleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3658 static ??__Eseq_Feral_IdleL_Turn_IdleR_inst@seq_Feral_IdleL_Turn_IdleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b36d0 static ??__Eseq_Feral_IdleL_Trans_RunF_inst@seq_Feral_IdleL_Trans_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3748 static ??__Eseq_Feral_IdleR_Trans_IdleF_inst@seq_Feral_IdleR_Trans_IdleF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b37c0 static ??__Eseq_Feral_IdleF_Trans_IdleR_inst@seq_Feral_IdleF_Trans_IdleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3838 static ??__Eseq_Feral_IdleF_Trans_IdleL_inst@seq_Feral_IdleF_Trans_IdleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b38b0 static ??__Eseq_Feral_IdleF_Turn_IdleR_inst@seq_Feral_IdleF_Turn_IdleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3928 static ??__Eseq_Feral_IdleF_Turn_IdleL_inst@seq_Feral_IdleF_Turn_IdleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b39a0 static ??__Eseq_Feral_IdleR_Trans_RunF_inst@seq_Feral_IdleR_Trans_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3a18 static ??__Eseq_Feral_IdleR_Trans_IdleL_inst@seq_Feral_IdleR_Trans_IdleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3a90 static ??__Eseq_Feral_IdleR_Turn_IdleL_inst@seq_Feral_IdleR_Turn_IdleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3b08 static ??__Eseq_Feral_IdleF_Trans_RunF_inst@seq_Feral_IdleF_Trans_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3b80 static ??__Eseq_Feral_Run_TurnL90_inst@seq_Feral_Run_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3bf8 static ??__Eseq_Feral_Run_TurnR90_inst@seq_Feral_Run_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3c70 static ??__Eseq_Feral_TurnL_180_inst@seq_Feral_TurnL_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3ce8 static ??__Eseq_Feral_TurnR_180_Nav_inst@seq_Feral_TurnR_180_Nav_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3d60 static ??__Eseq_Feral_TurnL_180_Nav_inst@seq_Feral_TurnL_180_Nav_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3dd8 static ??__Eseq_Feral_TurnR_180_inst@seq_Feral_TurnR_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3e50 static ??__Eseq_Feral_TurnR_180_Hop_inst@seq_Feral_TurnR_180_Hop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3ec8 static ??__Eseq_Feral_TurnR_90_Hop_inst@seq_Feral_TurnR_90_Hop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3f40 static ??__Eseq_Feral_TurnL_180_Hop_inst@seq_Feral_TurnL_180_Hop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b3fb8 static ??__Eseq_Feral_TurnL_90_Hop_inst@seq_Feral_TurnL_90_Hop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4030 static ??__Eseq_Feral_Stride_Left_inst@seq_Feral_Stride_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b40a8 static ??__Eseq_Feral_Stride_Right_inst@seq_Feral_Stride_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4120 static ??__Eseq_Feral_Jump_Launch_inst@seq_Feral_Jump_Launch_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4198 static ??__Eseq_Feral_Jump_In_Air_inst@seq_Feral_Jump_In_Air_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4210 static ??__Eseq_Feral_Jump_Landing_inst@seq_Feral_Jump_Landing_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4288 static ??__Eseq_Feral_Feasting_inst@seq_Feral_Feasting_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4300 static ??__Eseq_Feral_Feasting2_inst@seq_Feral_Feasting2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4378 static ??__Eseq_Feral_Feasting_AlertL_inst@seq_Feral_Feasting_AlertL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b43f0 static ??__Eseq_Feral_Feasting_AlertR_inst@seq_Feral_Feasting_AlertR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4468 static ??__Eseq_Feral_Feasting_AlertF_inst@seq_Feral_Feasting_AlertF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b44e0 static ??__Eseq_Feral_Shake_inst@seq_Feral_Shake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4558 static ??__Eseq_Feral_Shake_IdleR_inst@seq_Feral_Shake_IdleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b45d0 static ??__Eseq_Feral_Shake_IdleL_inst@seq_Feral_Shake_IdleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4648 static ??__Eseq_Feral_Walk_L_inst@seq_Feral_Walk_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efa70 static ??__Fseq_Feral_Idle_inst@seq_Feral_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efac8 static ??__Fseq_Feral_Stalk_Idle_inst@seq_Feral_Stalk_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efb20 static ??__Fseq_Feral_IdleL_inst@seq_Feral_IdleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efb78 static ??__Fseq_Feral_IdleR_inst@seq_Feral_IdleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efbd0 static ??__Fseq_Feral_Dazed_Idle_inst@seq_Feral_Dazed_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efc28 static ??__Fseq_Feral_Omni_Walk_inst@seq_Feral_Omni_Walk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efc80 static ??__Fseq_Feral_Omni_Run_inst@seq_Feral_Omni_Run_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efcd8 static ??__Fseq_Feral_StalkF_inst@seq_Feral_StalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efd30 static ??__Fseq_Feral_StalkB_inst@seq_Feral_StalkB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efd88 static ??__Fseq_Feral_StalkL_inst@seq_Feral_StalkL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efde0 static ??__Fseq_Feral_StalkR_inst@seq_Feral_StalkR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efe38 static ??__Fseq_Feral_Omni_Stalk_inst@seq_Feral_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efe90 static ??__Fseq_Feral_RunF_inst@seq_Feral_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efee8 static ??__Fseq_Feral_RunF_Nav_inst@seq_Feral_RunF_Nav_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eff40 static ??__Fseq_Feral_WalkF_inst@seq_Feral_WalkF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eff98 static ??__Fseq_Feral_TurnL_inst@seq_Feral_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832efff0 static ??__Fseq_Feral_TurnR_inst@seq_Feral_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0048 static ??__Fseq_Feral_TurnL_Stalk_inst@seq_Feral_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f00a0 static ??__Fseq_Feral_TurnR_Stalk_inst@seq_Feral_TurnR_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f00f8 static ??__Fseq_Feral_IdleL_Trans_IdleF_inst@seq_Feral_IdleL_Trans_IdleF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0150 static ??__Fseq_Feral_IdleL_Trans_IdleR_inst@seq_Feral_IdleL_Trans_IdleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f01a8 static ??__Fseq_Feral_IdleL_Turn_IdleR_inst@seq_Feral_IdleL_Turn_IdleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0200 static ??__Fseq_Feral_IdleL_Trans_RunF_inst@seq_Feral_IdleL_Trans_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0258 static ??__Fseq_Feral_IdleR_Trans_IdleF_inst@seq_Feral_IdleR_Trans_IdleF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f02b0 static ??__Fseq_Feral_IdleF_Trans_IdleR_inst@seq_Feral_IdleF_Trans_IdleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0308 static ??__Fseq_Feral_IdleF_Trans_IdleL_inst@seq_Feral_IdleF_Trans_IdleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0360 static ??__Fseq_Feral_IdleF_Turn_IdleR_inst@seq_Feral_IdleF_Turn_IdleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f03b8 static ??__Fseq_Feral_IdleF_Turn_IdleL_inst@seq_Feral_IdleF_Turn_IdleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0410 static ??__Fseq_Feral_IdleR_Trans_RunF_inst@seq_Feral_IdleR_Trans_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0468 static ??__Fseq_Feral_IdleR_Trans_IdleL_inst@seq_Feral_IdleR_Trans_IdleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f04c0 static ??__Fseq_Feral_IdleR_Turn_IdleL_inst@seq_Feral_IdleR_Turn_IdleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0518 static ??__Fseq_Feral_IdleF_Trans_RunF_inst@seq_Feral_IdleF_Trans_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0570 static ??__Fseq_Feral_Run_TurnL90_inst@seq_Feral_Run_TurnL90_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f05c8 static ??__Fseq_Feral_Run_TurnR90_inst@seq_Feral_Run_TurnR90_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0620 static ??__Fseq_Feral_TurnL_180_inst@seq_Feral_TurnL_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0678 static ??__Fseq_Feral_TurnR_180_Nav_inst@seq_Feral_TurnR_180_Nav_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f06d0 static ??__Fseq_Feral_TurnL_180_Nav_inst@seq_Feral_TurnL_180_Nav_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0728 static ??__Fseq_Feral_TurnR_180_inst@seq_Feral_TurnR_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0780 static ??__Fseq_Feral_TurnR_180_Hop_inst@seq_Feral_TurnR_180_Hop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f07d8 static ??__Fseq_Feral_TurnR_90_Hop_inst@seq_Feral_TurnR_90_Hop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0830 static ??__Fseq_Feral_TurnL_180_Hop_inst@seq_Feral_TurnL_180_Hop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0888 static ??__Fseq_Feral_TurnL_90_Hop_inst@seq_Feral_TurnL_90_Hop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f08e0 static ??__Fseq_Feral_Stride_Left_inst@seq_Feral_Stride_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0938 static ??__Fseq_Feral_Stride_Right_inst@seq_Feral_Stride_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0990 static ??__Fseq_Feral_Jump_Launch_inst@seq_Feral_Jump_Launch_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f09e8 static ??__Fseq_Feral_Jump_In_Air_inst@seq_Feral_Jump_In_Air_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0a40 static ??__Fseq_Feral_Jump_Landing_inst@seq_Feral_Jump_Landing_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0a98 static ??__Fseq_Feral_Feasting_inst@seq_Feral_Feasting_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0af0 static ??__Fseq_Feral_Feasting2_inst@seq_Feral_Feasting2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0b48 static ??__Fseq_Feral_Feasting_AlertL_inst@seq_Feral_Feasting_AlertL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0ba0 static ??__Fseq_Feral_Feasting_AlertR_inst@seq_Feral_Feasting_AlertR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0bf8 static ??__Fseq_Feral_Feasting_AlertF_inst@seq_Feral_Feasting_AlertF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0c50 static ??__Fseq_Feral_Shake_inst@seq_Feral_Shake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0ca8 static ??__Fseq_Feral_Shake_IdleR_inst@seq_Feral_Shake_IdleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0d00 static ??__Fseq_Feral_Shake_IdleL_inst@seq_Feral_Shake_IdleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0d58 static ??__Fseq_Feral_Walk_L_inst@seq_Feral_Walk_L_namespace@@YAXXZ
