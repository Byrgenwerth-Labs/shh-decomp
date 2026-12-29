// SHV_BloodBoss_SeqReaction.cpp
#include "SHV_BloodBossCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "IWoundManager.h"
#include "GO.h"
#include "ICameraAnim.h"








short sq_idx_BloodBoss_Bi_R1_LLegF;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_LLegF, char_script_BloodBoss, "BloodBoss_Bi_R1_LLegF", sq_idx_BloodBoss_Bi_R1_LLegF) // FUNCTION: SHH 0x10956d90 // FUNCTION: SHH360 0x82cd6a20

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_LLegF) // FUNCTION: SHH 0x10956de0 // FUNCTION: SHH360 0x82cd2b28
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_LLeg_F";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_LLegF) // FUNCTION: SHH 0x10956e10 // FUNCTION: SHH360 0x82cd2b50
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10956eb0 // FUNCTION: SHH360 0x82cd1810
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegF, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10956ed0 // FUNCTION: SHH360 0x82cd1818


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegF, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10956f00 // FUNCTION: SHH360 0x82cd1830
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_LLegF, char_script_BloodBoss) // FUNCTION: SHH 0x10956f20 // FUNCTION: SHH360 0x82cd1838

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_LLegF) // FUNCTION: SHH360 0x82cd5160

short sq_idx_BloodBoss_Bi_R1_LLegL;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_LLegL, char_script_BloodBoss, "BloodBoss_Bi_R1_LLegL", sq_idx_BloodBoss_Bi_R1_LLegL) // FUNCTION: SHH 0x10956f50 // FUNCTION: SHH360 0x82cd51b0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_LLegL) // FUNCTION: SHH 0x10956fa0 // FUNCTION: SHH360 0x82cd2c10
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_LLeg_R";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_LLegL) // FUNCTION: SHH 0x10956fd0 // FUNCTION: SHH360 0x82cd2c38
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegL, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10957070 // FUNCTION: SHH360 0x82cd1840
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegL, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10957090 // FUNCTION: SHH360 0x82cd1848


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegL, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109570c0 // FUNCTION: SHH360 0x82cd1860
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_LLegL, char_script_BloodBoss) // FUNCTION: SHH 0x109570e0 // FUNCTION: SHH360 0x82cd1868

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_LLegL) // FUNCTION: SHH360 0x82cd5218

short sq_idx_BloodBoss_Bi_R1_LLegR;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_LLegR, char_script_BloodBoss, "BloodBoss_Bi_R1_LLegR", sq_idx_BloodBoss_Bi_R1_LLegR) // FUNCTION: SHH 0x10957110 // FUNCTION: SHH360 0x82cd5268

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_LLegR) // FUNCTION: SHH 0x10957160 // FUNCTION: SHH360 0x82cd2cf8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_LLeg_L";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_LLegR) // FUNCTION: SHH 0x10957190 // FUNCTION: SHH360 0x82cd2d20
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10957230 // FUNCTION: SHH360 0x82cd1870
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10957250 // FUNCTION: SHH360 0x82cd1878


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegR, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10957280 // FUNCTION: SHH360 0x82cd1890
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_LLegR, char_script_BloodBoss) // FUNCTION: SHH 0x109572a0 // FUNCTION: SHH360 0x82cd1898

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_LLegR) // FUNCTION: SHH360 0x82cd52d0

short sq_idx_BloodBoss_Bi_R1_LLegB;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_LLegB, char_script_BloodBoss, "BloodBoss_Bi_R1_LLegB", sq_idx_BloodBoss_Bi_R1_LLegB) // FUNCTION: SHH 0x109572d0 // FUNCTION: SHH360 0x82cd5320

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_LLegB) // FUNCTION: SHH 0x10957320 // FUNCTION: SHH360 0x82cd2de0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_LLeg_B";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_LLegB) // FUNCTION: SHH 0x10957350 // FUNCTION: SHH360 0x82cd2e08
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegB, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109573f0 // FUNCTION: SHH360 0x82cd18a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegB, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10957410 // FUNCTION: SHH360 0x82cd18a8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_LLegB, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10957440 // FUNCTION: SHH360 0x82cd18c0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_LLegB, char_script_BloodBoss) // FUNCTION: SHH 0x10957460 // FUNCTION: SHH360 0x82cd18c8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_LLegB) // FUNCTION: SHH360 0x82cd5388

short sq_idx_BloodBoss_Bi_R1_RLegF;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_RLegF, char_script_BloodBoss, "BloodBoss_Bi_R1_RLegF", sq_idx_BloodBoss_Bi_R1_RLegF) // FUNCTION: SHH 0x10957490 // FUNCTION: SHH360 0x82cd53d8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_RLegF) // FUNCTION: SHH 0x109574e0 // FUNCTION: SHH360 0x82cd2ec8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_RLeg_F";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_RLegF) // FUNCTION: SHH 0x10957510 // FUNCTION: SHH360 0x82cd2ef0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegF, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109575b0 // FUNCTION: SHH360 0x82cd18d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegF, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x109575d0 // FUNCTION: SHH360 0x82cd18d8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegF, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10957600 // FUNCTION: SHH360 0x82cd18f0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_RLegF, char_script_BloodBoss) // FUNCTION: SHH 0x10957620 // FUNCTION: SHH360 0x82cd18f8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_RLegF) // FUNCTION: SHH360 0x82cd5440

short sq_idx_BloodBoss_Bi_R1_RLegL;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_RLegL, char_script_BloodBoss, "BloodBoss_Bi_R1_RLegL", sq_idx_BloodBoss_Bi_R1_RLegL) // FUNCTION: SHH 0x10957650 // FUNCTION: SHH360 0x82cd5490

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_RLegL) // FUNCTION: SHH 0x109576a0 // FUNCTION: SHH360 0x82cd2fb0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_RLeg_R";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_RLegL) // FUNCTION: SHH 0x109576d0 // FUNCTION: SHH360 0x82cd2fd8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegL, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10957770 // FUNCTION: SHH360 0x82cd1900
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegL, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10957790 // FUNCTION: SHH360 0x82cd1908


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegL, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109577c0 // FUNCTION: SHH360 0x82cd1920
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_RLegL, char_script_BloodBoss) // FUNCTION: SHH 0x109577e0 // FUNCTION: SHH360 0x82cd1928

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_RLegL) // FUNCTION: SHH360 0x82cd54f8

short sq_idx_BloodBoss_Bi_R1_RLegR;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_RLegR, char_script_BloodBoss, "BloodBoss_Bi_R1_RLegR", sq_idx_BloodBoss_Bi_R1_RLegR) // FUNCTION: SHH 0x10957810 // FUNCTION: SHH360 0x82cd5548

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_RLegR) // FUNCTION: SHH 0x10957860 // FUNCTION: SHH360 0x82cd3098
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_RLeg_L";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_RLegR) // FUNCTION: SHH 0x10957890 // FUNCTION: SHH360 0x82cd30c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10957930 // FUNCTION: SHH360 0x82cd1930
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10957950 // FUNCTION: SHH360 0x82cd1938


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegR, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10957980 // FUNCTION: SHH360 0x82cd1950
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_RLegR, char_script_BloodBoss) // FUNCTION: SHH 0x109579a0 // FUNCTION: SHH360 0x82cd1958

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_RLegR) // FUNCTION: SHH360 0x82cd55b0

short sq_idx_BloodBoss_Bi_R1_RLegB;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_R1_RLegB, char_script_BloodBoss, "BloodBoss_Bi_R1_RLegB", sq_idx_BloodBoss_Bi_R1_RLegB) // FUNCTION: SHH 0x109579d0 // FUNCTION: SHH360 0x82cd5600

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_R1_RLegB) // FUNCTION: SHH 0x10957a20 // FUNCTION: SHH360 0x82cd3180
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_RLeg_B";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_R1_RLegB) // FUNCTION: SHH 0x10957a50 // FUNCTION: SHH360 0x82cd31a8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegB, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10957af0 // FUNCTION: SHH360 0x82cd1960
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegB, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10957b10 // FUNCTION: SHH360 0x82cd1968


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_R1_RLegB, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10957b40 // FUNCTION: SHH360 0x82cd1980
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_R1_RLegB, char_script_BloodBoss) // FUNCTION: SHH 0x10957b60 // FUNCTION: SHH360 0x82cd1988

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_R1_RLegB) // FUNCTION: SHH360 0x82cd5668

short sq_idx_BloodBoss_Bi_TransToStun;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, "BloodBoss_Bi_TransToStun", sq_idx_BloodBoss_Bi_TransToStun) // FUNCTION: SHH 0x10957b90 // FUNCTION: SHH360 0x82cd56b8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TransToStun) // FUNCTION: SHH 0x10957be0 // FUNCTION: SHH360 0x82cd3268
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_TransToStun";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TransToStun) // FUNCTION: SHH 0x10957c10 // FUNCTION: SHH360 0x82cd4ff0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10957d90 // FUNCTION: SHH360 0x82cd1990
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), int ctr = 0; bool bArmsBroken = false; for (int i = 4; i <= 7; i++) { if (c.BiBodyPartsBroken[i]) { ctr++; } } if (ctr == 4) { bArmsBroken = true; } ctr = 0; bool bLegsBroken = false; for (int i = 0; i <= 3; i++) { if (c.BiBodyPartsBroken[i]) { ctr++; } } if (ctr == 4) { bLegsBroken = true; } if ((bLegsBroken && bArmsBroken) || (bArmsBroken && c.bChestFBroke)) { TAnimatedCameraPotentialPathSet pathSet(c.Bi_TransToStunShowBack_CAM); c.AnimCam_FillInPathSetBasedOnQuadrant(pathSet, 0.0f, 0.0f, false, ITP_LINEAR); c.AnimCam_Play(pathSet); } c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10957db0 // FUNCTION: SHH360 0x82cd3290








































	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop(); c.ClearImmunity(0); c.Immunity(99, 0.0f, 0.0f, 0, true, 0x10000000); int ctr = 0; int iNumBrokeNeeded = 8; for (int i = 0; i < iNumBrokeNeeded; i++) { if (c.BiBodyPartsBroken[i]) { ctr++; } } if (ctr >= iNumBrokeNeeded) { c.ResetCamera(0.0f); }) // FUNCTION: SHH 0x10957f30 // FUNCTION: SHH360 0x82cd1998




















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_BloodBoss_Bi_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10957fe0 // FUNCTION: SHH360 0x82cd1aa0



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x10958020 // FUNCTION: SHH360 0x82cd1af0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TFrameRangeCondition condition(31, 31, 0), if (!c.BiBodyPartsBroken[0]) { c.BiBodyPartsBroken[0] = true; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x100000, TIDStringLiteral("PipeDamage"), TIDStringLiteral("bind_leftUpLeg")); } if (!c.BiBodyPartsBroken[1]) { c.BiBodyPartsBroken[1] = true; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x200000, TIDStringLiteral("PipeDamage"), TIDStringLiteral("bind_leftLeg")); } if (!c.BiBodyPartsBroken[2]) { c.BiBodyPartsBroken[2] = true; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x10000, TIDStringLiteral("PipeDamage"), TIDStringLiteral("bind_rightUpLeg")); } if (!c.BiBodyPartsBroken[3]) { c.BiBodyPartsBroken[3] = true; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x20000, TIDStringLiteral("PipeDamage"), TIDStringLiteral("bind_rightLeg")); } c.CurSequence_SetCategory(_sqcat_low, true, -1);) // FUNCTION: SHH 0x10958040 // FUNCTION: SHH360 0x82cd1af8
























	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss, TFrameRangeCondition condition(32, -1, -1), ) // FUNCTION: SHH 0x10958460 // FUNCTION: SHH360 0x82cd1d40
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TransToStun, char_script_BloodBoss) // FUNCTION: SHH 0x10958480 // FUNCTION: SHH360 0x82cd1d48

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TransToStun) // FUNCTION: SHH360 0x82cd5720

short sq_idx_BloodBoss_Bi_Stunned;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_Stunned, char_script_BloodBoss, "BloodBoss_Bi_Stunned", sq_idx_BloodBoss_Bi_Stunned) // FUNCTION: SHH 0x109584b0 // FUNCTION: SHH360 0x82cd5770

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_Stunned) // FUNCTION: SHH 0x10958500 // FUNCTION: SHH360 0x82cd3440
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_StunnedIdle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_Stunned) // FUNCTION: SHH 0x10958560 // FUNCTION: SHH360 0x82cd3490




















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Stunned, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109585e0 // FUNCTION: SHH360 0x82cd1d50
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_Stunned, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10958600 // FUNCTION: SHH360 0x82cd1d58
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_Stunned, char_script_BloodBoss) // FUNCTION: SHH 0x10958620 // FUNCTION: SHH360 0x82cd1d60
	if (c.bBipedCanPry && c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_Stunned) // FUNCTION: SHH360 0x82cd57d8

short sq_idx_BloodBoss_Bi_TransFromStun;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss, "BloodBoss_Bi_TransFromStun", sq_idx_BloodBoss_Bi_TransFromStun) // FUNCTION: SHH 0x10958690 // FUNCTION: SHH360 0x82cd5828

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TransFromStun) // FUNCTION: SHH 0x109586e0 // FUNCTION: SHH360 0x82cd3538
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_StunTransToIdle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TransFromStun) // FUNCTION: SHH 0x10958710 // FUNCTION: SHH360 0x82cd3560
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109587f0 // FUNCTION: SHH360 0x82cd1de8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);

		c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10958810 // FUNCTION: SHH360 0x82cd1df0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10958850 // FUNCTION: SHH360 0x82cd1e48


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10958870 // FUNCTION: SHH360 0x82cd1e58


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109588a0 // FUNCTION: SHH360 0x82cd1e70
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TransFromStun, char_script_BloodBoss) // FUNCTION: SHH 0x109588c0 // FUNCTION: SHH360 0x82cd1e78

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TransFromStun) // FUNCTION: SHH360 0x82cd5890

short sq_idx_BloodBoss_Bi_TransFromStun_Two;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss, "BloodBoss_Bi_TransFromStun_Two", sq_idx_BloodBoss_Bi_TransFromStun_Two) // FUNCTION: SHH 0x109588f0 // FUNCTION: SHH360 0x82cd58e0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_TransFromStun_Two) // FUNCTION: SHH 0x10958940 // FUNCTION: SHH360 0x82cd3650
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_StunTransToIdle2";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_TransFromStun_Two) // FUNCTION: SHH 0x10958970 // FUNCTION: SHH360 0x82cd3678
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10958a50 // FUNCTION: SHH360 0x82cd1e80
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);

		c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10958a70 // FUNCTION: SHH360 0x82cd1e88
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10958ab0 // FUNCTION: SHH360 0x82cd1ee0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x10958ad0 // FUNCTION: SHH360 0x82cd1ef0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10958b00 // FUNCTION: SHH360 0x82cd1f08
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_TransFromStun_Two, char_script_BloodBoss) // FUNCTION: SHH 0x10958b20 // FUNCTION: SHH360 0x82cd1f10

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_TransFromStun_Two) // FUNCTION: SHH360 0x82cd5948

short sq_idx_BloodBoss_Bi_StunHitFront;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_StunHitFront, char_script_BloodBoss, "BloodBoss_Bi_StunHitFront", sq_idx_BloodBoss_Bi_StunHitFront) // FUNCTION: SHH 0x10958b50 // FUNCTION: SHH360 0x82cd5998

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_StunHitFront) // FUNCTION: SHH 0x10958ba0 // FUNCTION: SHH360 0x82cd3768
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_Stun_F";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_StunHitFront) // FUNCTION: SHH 0x10958bf0 // FUNCTION: SHH360 0x82cd37b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitFront, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10958c90 // FUNCTION: SHH360 0x82cd1f18
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitFront, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Bi_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10958cb0 // FUNCTION: SHH360 0x82cd1f20


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitFront, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10958ce0 // FUNCTION: SHH360 0x82cd1f40
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_StunHitFront, char_script_BloodBoss) // FUNCTION: SHH 0x10958d00 // FUNCTION: SHH360 0x82cd1f48
	if (c.bBipedCanPry && c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_StunHitFront) // FUNCTION: SHH360 0x82cd5a00

short sq_idx_BloodBoss_Bi_StunHitLeft;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_StunHitLeft, char_script_BloodBoss, "BloodBoss_Bi_StunHitLeft", sq_idx_BloodBoss_Bi_StunHitLeft) // FUNCTION: SHH 0x10958d70 // FUNCTION: SHH360 0x82cd5a50

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_StunHitLeft) // FUNCTION: SHH 0x10958dc0 // FUNCTION: SHH360 0x82cd3870
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_Stun_R";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_StunHitLeft) // FUNCTION: SHH 0x10958e10 // FUNCTION: SHH360 0x82cd38b8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitLeft, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10958eb0 // FUNCTION: SHH360 0x82cd1fd0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitLeft, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Bi_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10958ed0 // FUNCTION: SHH360 0x82cd1fd8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitLeft, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10958f00 // FUNCTION: SHH360 0x82cd1ff8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_StunHitLeft, char_script_BloodBoss) // FUNCTION: SHH 0x10958f20 // FUNCTION: SHH360 0x82cd2000
	if (c.bBipedCanPry && c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_StunHitLeft) // FUNCTION: SHH360 0x82cd5ab8

short sq_idx_BloodBoss_Bi_StunHitRight;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_StunHitRight, char_script_BloodBoss, "BloodBoss_Bi_StunHitRight", sq_idx_BloodBoss_Bi_StunHitRight) // FUNCTION: SHH 0x10958f90 // FUNCTION: SHH360 0x82cd5b08

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_StunHitRight) // FUNCTION: SHH 0x10958fe0 // FUNCTION: SHH360 0x82cd3978
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_Stun_L";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_StunHitRight) // FUNCTION: SHH 0x10959030 // FUNCTION: SHH360 0x82cd39c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitRight, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109590d0 // FUNCTION: SHH360 0x82cd2088
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitRight, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Bi_Stunned, 0, 10, false);) // FUNCTION: SHH 0x109590f0 // FUNCTION: SHH360 0x82cd2090


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitRight, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959120 // FUNCTION: SHH360 0x82cd20b0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_StunHitRight, char_script_BloodBoss) // FUNCTION: SHH 0x10959140 // FUNCTION: SHH360 0x82cd20b8
	if (c.bBipedCanPry && c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_StunHitRight) // FUNCTION: SHH360 0x82cd5b70

short sq_idx_BloodBoss_Bi_StunHitBack;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_StunHitBack, char_script_BloodBoss, "BloodBoss_Bi_StunHitBack", sq_idx_BloodBoss_Bi_StunHitBack) // FUNCTION: SHH 0x109591b0 // FUNCTION: SHH360 0x82cd5bc0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_StunHitBack) // FUNCTION: SHH 0x10959200 // FUNCTION: SHH360 0x82cd3a80
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_Stun_B";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_StunHitBack) // FUNCTION: SHH 0x10959250 // FUNCTION: SHH360 0x82cd3ac8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitBack, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109592f0 // FUNCTION: SHH360 0x82cd2140
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitBack, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Bi_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10959310 // FUNCTION: SHH360 0x82cd2148


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitBack, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959340 // FUNCTION: SHH360 0x82cd2168
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_StunHitBack, char_script_BloodBoss) // FUNCTION: SHH 0x10959360 // FUNCTION: SHH360 0x82cd2170
	if (c.bBipedCanPry && c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_StunHitBack) // FUNCTION: SHH360 0x82cd5c28

short sq_idx_BloodBoss_Bi_StunHitTop;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_StunHitTop, char_script_BloodBoss, "BloodBoss_Bi_StunHitTop", sq_idx_BloodBoss_Bi_StunHitTop) // FUNCTION: SHH 0x109593d0 // FUNCTION: SHH360 0x82cd5c78

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_StunHitTop) // FUNCTION: SHH 0x10959420 // FUNCTION: SHH360 0x82cd3b88
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_R1_Stun_Top";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_StunHitTop) // FUNCTION: SHH 0x10959470 // FUNCTION: SHH360 0x82cd3bd0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitTop, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10959510 // FUNCTION: SHH360 0x82cd21f8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitTop, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Bi_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10959530 // FUNCTION: SHH360 0x82cd2200


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_StunHitTop, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959560 // FUNCTION: SHH360 0x82cd2220
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_StunHitTop, char_script_BloodBoss) // FUNCTION: SHH 0x10959580 // FUNCTION: SHH360 0x82cd2228
	if (c.bBipedCanPry && c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_StunHitTop) // FUNCTION: SHH360 0x82cd5ce0





short sq_idx_BloodBoss_Quad_R1_F;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_F, char_script_BloodBoss, "BloodBoss_Quad_R1_F", sq_idx_BloodBoss_Quad_R1_F) // FUNCTION: SHH 0x109595f0 // FUNCTION: SHH360 0x82cd5d30

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_F) // FUNCTION: SHH 0x10959640 // FUNCTION: SHH360 0x82cd3c90
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_F";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_F) // FUNCTION: SHH 0x10959680 // FUNCTION: SHH360 0x82cd3cc8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_F, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10959720 // FUNCTION: SHH360 0x82cd22b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_F, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10959740 // FUNCTION: SHH360 0x82cd22b8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_F, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959770 // FUNCTION: SHH360 0x82cd22c8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_F, char_script_BloodBoss) // FUNCTION: SHH 0x10959790 // FUNCTION: SHH360 0x82cd22d0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_F) // FUNCTION: SHH360 0x82cd5d98

short sq_idx_BloodBoss_Quad_R1_L;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_L, char_script_BloodBoss, "BloodBoss_Quad_R1_L", sq_idx_BloodBoss_Quad_R1_L) // FUNCTION: SHH 0x109597c0 // FUNCTION: SHH360 0x82cd5de8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_L) // FUNCTION: SHH 0x10959810 // FUNCTION: SHH360 0x82cd3d88
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_R";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_L) // FUNCTION: SHH 0x10959850 // FUNCTION: SHH360 0x82cd3dc0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_L, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109598f0 // FUNCTION: SHH360 0x82cd22d8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_L, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10959910 // FUNCTION: SHH360 0x82cd22e0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_L, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959940 // FUNCTION: SHH360 0x82cd22f0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_L, char_script_BloodBoss) // FUNCTION: SHH 0x10959960 // FUNCTION: SHH360 0x82cd22f8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_L) // FUNCTION: SHH360 0x82cd5e50

short sq_idx_BloodBoss_Quad_R1_R;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_R, char_script_BloodBoss, "BloodBoss_Quad_R1_R", sq_idx_BloodBoss_Quad_R1_R) // FUNCTION: SHH 0x10959990 // FUNCTION: SHH360 0x82cd5ea0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_R) // FUNCTION: SHH 0x109599e0 // FUNCTION: SHH360 0x82cd3e80
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_L";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_R) // FUNCTION: SHH 0x10959a20 // FUNCTION: SHH360 0x82cd3eb8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_R, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10959ac0 // FUNCTION: SHH360 0x82cd2300
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_R, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10959ae0 // FUNCTION: SHH360 0x82cd2308


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_R, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959b10 // FUNCTION: SHH360 0x82cd2318
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_R, char_script_BloodBoss) // FUNCTION: SHH 0x10959b30 // FUNCTION: SHH360 0x82cd2320

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_R) // FUNCTION: SHH360 0x82cd5f08

short sq_idx_BloodBoss_Quad_R1_B;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_B, char_script_BloodBoss, "BloodBoss_Quad_R1_B", sq_idx_BloodBoss_Quad_R1_B) // FUNCTION: SHH 0x10959b60 // FUNCTION: SHH360 0x82cd5f58

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_B) // FUNCTION: SHH 0x10959bb0 // FUNCTION: SHH360 0x82cd3f78
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_B";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_B) // FUNCTION: SHH 0x10959bf0 // FUNCTION: SHH360 0x82cd3fb0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_B, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10959c90 // FUNCTION: SHH360 0x82cd2328
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_B, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10959cb0 // FUNCTION: SHH360 0x82cd2330


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_B, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959ce0 // FUNCTION: SHH360 0x82cd2340
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_B, char_script_BloodBoss) // FUNCTION: SHH 0x10959d00 // FUNCTION: SHH360 0x82cd2348

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_B) // FUNCTION: SHH360 0x82cd5fc0

short sq_idx_BloodBoss_Quad_R1_T;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_T, char_script_BloodBoss, "BloodBoss_Quad_R1_T", sq_idx_BloodBoss_Quad_R1_T) // FUNCTION: SHH 0x10959d30 // FUNCTION: SHH360 0x82cd6010

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_T) // FUNCTION: SHH 0x10959d80 // FUNCTION: SHH360 0x82cd4070
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_Top";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_T) // FUNCTION: SHH 0x10959dc0 // FUNCTION: SHH360 0x82cd40a8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_T, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10959e60 // FUNCTION: SHH360 0x82cd2350
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_T, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10959e80 // FUNCTION: SHH360 0x82cd2358


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_T, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10959eb0 // FUNCTION: SHH360 0x82cd2368
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_T, char_script_BloodBoss) // FUNCTION: SHH 0x10959ed0 // FUNCTION: SHH360 0x82cd2370

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_T) // FUNCTION: SHH360 0x82cd6078

short sq_idx_BloodBoss_Quad_R2_FUp;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R2_FUp, char_script_BloodBoss, "BloodBoss_Quad_R2_FUp", sq_idx_BloodBoss_Quad_R2_FUp) // FUNCTION: SHH 0x10959f00 // FUNCTION: SHH360 0x82cd60c8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R2_FUp) // FUNCTION: SHH 0x10959f50 // FUNCTION: SHH360 0x82cd4168
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_Fup";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R2_FUp) // FUNCTION: SHH 0x10959f90 // FUNCTION: SHH360 0x82cd41a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R2_FUp, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095a030 // FUNCTION: SHH360 0x82cd2378
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R2_FUp, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095a050 // FUNCTION: SHH360 0x82cd2380


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R2_FUp, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095a080 // FUNCTION: SHH360 0x82cd2390
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R2_FUp, char_script_BloodBoss) // FUNCTION: SHH 0x1095a0a0 // FUNCTION: SHH360 0x82cd2398

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R2_FUp) // FUNCTION: SHH360 0x82cd6130

short sq_idx_BloodBoss_Quad_R2_FDn;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R2_FDn, char_script_BloodBoss, "BloodBoss_Quad_R2_FDn", sq_idx_BloodBoss_Quad_R2_FDn) // FUNCTION: SHH 0x1095a0d0 // FUNCTION: SHH360 0x82cd6180

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R2_FDn) // FUNCTION: SHH 0x1095a120 // FUNCTION: SHH360 0x82cd4260
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_Fdn";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R2_FDn) // FUNCTION: SHH 0x1095a160 // FUNCTION: SHH360 0x82cd4298
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R2_FDn, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095a200 // FUNCTION: SHH360 0x82cd23a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R2_FDn, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095a220 // FUNCTION: SHH360 0x82cd23a8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R2_FDn, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095a250 // FUNCTION: SHH360 0x82cd23b8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R2_FDn, char_script_BloodBoss) // FUNCTION: SHH 0x1095a270 // FUNCTION: SHH360 0x82cd23c0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R2_FDn) // FUNCTION: SHH360 0x82cd61e8

short sq_idx_BloodBoss_Quad_R1_FLt;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_FLt, char_script_BloodBoss, "BloodBoss_Quad_R1_FLt", sq_idx_BloodBoss_Quad_R1_FLt) // FUNCTION: SHH 0x1095a2a0 // FUNCTION: SHH360 0x82cd6238

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_FLt) // FUNCTION: SHH 0x1095a2f0 // FUNCTION: SHH360 0x82cd4358
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_FL";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_FLt) // FUNCTION: SHH 0x1095a330 // FUNCTION: SHH360 0x82cd4390
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_FLt, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095a3d0 // FUNCTION: SHH360 0x82cd23c8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_FLt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095a3f0 // FUNCTION: SHH360 0x82cd23d0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_FLt, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095a420 // FUNCTION: SHH360 0x82cd23e0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_FLt, char_script_BloodBoss) // FUNCTION: SHH 0x1095a440 // FUNCTION: SHH360 0x82cd23e8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_FLt) // FUNCTION: SHH360 0x82cd62a0

short sq_idx_BloodBoss_Quad_R1_FRt;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_FRt, char_script_BloodBoss, "BloodBoss_Quad_R1_FRt", sq_idx_BloodBoss_Quad_R1_FRt) // FUNCTION: SHH 0x1095a470 // FUNCTION: SHH360 0x82cd62f0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_FRt) // FUNCTION: SHH 0x1095a4c0 // FUNCTION: SHH360 0x82cd4450
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_FR";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_FRt) // FUNCTION: SHH 0x1095a500 // FUNCTION: SHH360 0x82cd4488
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_FRt, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095a5a0 // FUNCTION: SHH360 0x82cd23f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_FRt, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095a5c0 // FUNCTION: SHH360 0x82cd23f8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_FRt, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095a5f0 // FUNCTION: SHH360 0x82cd2408
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_FRt, char_script_BloodBoss) // FUNCTION: SHH 0x1095a610 // FUNCTION: SHH360 0x82cd2410

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_FRt) // FUNCTION: SHH360 0x82cd6358

short sq_idx_BloodBoss_Quad_R3_F;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R3_F, char_script_BloodBoss, "BloodBoss_Quad_R3_F", sq_idx_BloodBoss_Quad_R3_F) // FUNCTION: SHH 0x1095a640 // FUNCTION: SHH360 0x82cd63a8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R3_F) // FUNCTION: SHH 0x1095a690 // FUNCTION: SHH360 0x82cd4548
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R2_F";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R3_F) // FUNCTION: SHH 0x1095a6c0 // FUNCTION: SHH360 0x82cd4570
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R3_F, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095a760 // FUNCTION: SHH360 0x82cd2418
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R3_F, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095a780 // FUNCTION: SHH360 0x82cd2420


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R3_F, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095a7b0 // FUNCTION: SHH360 0x82cd2430
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R3_F, char_script_BloodBoss) // FUNCTION: SHH 0x1095a7d0 // FUNCTION: SHH360 0x82cd2438

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R3_F) // FUNCTION: SHH360 0x82cd6410

short sq_idx_BloodBoss_Quad_Ceiling_R1_Top;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss, "BloodBoss_Quad_Ceiling_R1_Top", sq_idx_BloodBoss_Quad_Ceiling_R1_Top) // FUNCTION: SHH 0x1095a800 // FUNCTION: SHH360 0x82cd6460

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Ceiling_R1_Top) // FUNCTION: SHH 0x1095a850 // FUNCTION: SHH360 0x82cd4630
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Ceiling_R1_Top";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Ceiling_R1_Top) // FUNCTION: SHH 0x1095a880 // FUNCTION: SHH360 0x82cd4658
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095a960 // FUNCTION: SHH360 0x82cd2440
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1095a980 // FUNCTION: SHH360 0x82cd2448


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.EnableInvertedGravity(false);) // FUNCTION: SHH 0x1095a9c0 // FUNCTION: SHH360 0x82cd2470
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095a9f0 // FUNCTION: SHH360 0x82cd24b0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095aa20 // FUNCTION: SHH360 0x82cd24c0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Ceiling_R1_Top, char_script_BloodBoss) // FUNCTION: SHH 0x1095aa40 // FUNCTION: SHH360 0x82cd24c8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Ceiling_R1_Top) // FUNCTION: SHH360 0x82cd64c8

short sq_idx_BloodBoss_Quad_CeilingFallToStun;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, "BloodBoss_Quad_CeilingFallToStun", sq_idx_BloodBoss_Quad_CeilingFallToStun) // FUNCTION: SHH 0x1095aa70 // FUNCTION: SHH360 0x82cd6518

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingFallToStun) // FUNCTION: SHH 0x1095aac0 // FUNCTION: SHH360 0x82cd4748
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_falling);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Steamed";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingFallToStun) // FUNCTION: SHH 0x1095ab10 // FUNCTION: SHH360 0x82cd4788
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095ac90 // FUNCTION: SHH360 0x82cd24d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1095acb0 // FUNCTION: SHH360 0x82cd24d8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.ClearImmunity(0); c.Immunity(99, 0.0f, 0.0f, 0, true, 0x10000000);) // FUNCTION: SHH 0x1095acf0 // FUNCTION: SHH360 0x82cd2500





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_BloodBoss_Quad_Stunned, 0, 10, false);) // FUNCTION: SHH 0x1095ad40 // FUNCTION: SHH360 0x82cd2568



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TFrameRangeCondition condition(49, 94, -1), ) // FUNCTION: SHH 0x1095ad80 // FUNCTION: SHH360 0x82cd25b8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TFrameRangeCondition condition(95, 95, 0), c.SetQuadOnCeiling(false); c.Phys_ScaleMyGravity(0.0f);) // FUNCTION: SHH 0x1095ada0 // FUNCTION: SHH360 0x82cd25c0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss, TFrameRangeCondition condition(96, -1, -1), ) // FUNCTION: SHH 0x1095add0 // FUNCTION: SHH360 0x82cd2608
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingFallToStun, char_script_BloodBoss) // FUNCTION: SHH 0x1095adf0 // FUNCTION: SHH360 0x82cd2610

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingFallToStun) // FUNCTION: SHH360 0x82cd6580

short sq_idx_BloodBoss_Quad_CeilingSteamFall;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, "BloodBoss_Quad_CeilingSteamFall", sq_idx_BloodBoss_Quad_CeilingSteamFall) // FUNCTION: SHH 0x1095ae20 // FUNCTION: SHH360 0x82cd65d0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingSteamFall) // FUNCTION: SHH 0x1095ae70 // FUNCTION: SHH360 0x82cd48f8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Steamed";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingSteamFall) // FUNCTION: SHH 0x1095aea0 // FUNCTION: SHH360 0x82cd4920
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095b020 // FUNCTION: SHH360 0x82cd2618
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1095b040 // FUNCTION: SHH360 0x82cd2620


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Immunity(99, 0.0f, 0.0f, 0, true, 0x10000000);) // FUNCTION: SHH 0x1095b080 // FUNCTION: SHH360 0x82cd2648



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_BloodBoss_Quad_Stunned, 0, 10, false); c.SwitchState(11, true);) // FUNCTION: SHH 0x1095b0c0 // FUNCTION: SHH360 0x82cd26a0




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TFrameRangeCondition condition(0, 98, -1), ) // FUNCTION: SHH 0x1095b110 // FUNCTION: SHH360 0x82cd2708
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TFrameRangeCondition condition(99, 99, 0), c.SetQuadOnCeiling(false);) // FUNCTION: SHH 0x1095b130 // FUNCTION: SHH360 0x82cd2710

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss, TFrameRangeCondition condition(100, -1, -1), ) // FUNCTION: SHH 0x1095b150 // FUNCTION: SHH360 0x82cd2720
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingSteamFall, char_script_BloodBoss) // FUNCTION: SHH 0x1095b170 // FUNCTION: SHH360 0x82cd2728

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingSteamFall) // FUNCTION: SHH360 0x82cd6638

short sq_idx_BloodBoss_Quad_ChargeKnockOut;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_ChargeKnockOut, char_script_BloodBoss, "BloodBoss_Quad_ChargeKnockOut", sq_idx_BloodBoss_Quad_ChargeKnockOut) // FUNCTION: SHH 0x1095b1a0 // FUNCTION: SHH360 0x82cd6688

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_ChargeKnockOut) // FUNCTION: SHH 0x1095b1f0 // FUNCTION: SHH360 0x82cd4a90
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_WallCharge_Suc";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_ChargeKnockOut) // FUNCTION: SHH 0x1095b220 // FUNCTION: SHH360 0x82cd4ab8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeKnockOut, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095b2e0 // FUNCTION: SHH360 0x82cd2730
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeKnockOut, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetStickToGround(true); c.Phys_ScaleMyGravity(1.0f);) // FUNCTION: SHH 0x1095b300 // FUNCTION: SHH360 0x82cd2738



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeKnockOut, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Trans(sq_idx_BloodBoss_Quad_Stunned, 0, 0, 0.0f, false);

		c.SwitchState(11, true);) // FUNCTION: SHH 0x1095b330 // FUNCTION: SHH360 0x82cd2780
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeKnockOut, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095b380 // FUNCTION: SHH360 0x82cd27e8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_ChargeKnockOut, char_script_BloodBoss) // FUNCTION: SHH 0x1095b3a0 // FUNCTION: SHH360 0x82cd27f0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_ChargeKnockOut) // FUNCTION: SHH360 0x82cd66f0




short sq_idx_BloodBoss_Quad_TransToStun;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss, "BloodBoss_Quad_TransToStun", sq_idx_BloodBoss_Quad_TransToStun) // FUNCTION: SHH 0x1095b3d0 // FUNCTION: SHH360 0x82cd6740

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_TransToStun) // FUNCTION: SHH 0x1095b420 // FUNCTION: SHH360 0x82cd4b90
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_TransToStun";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_TransToStun) // FUNCTION: SHH 0x1095b460 // FUNCTION: SHH360 0x82cd4bc8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095b540 // FUNCTION: SHH360 0x82cd27f8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1095b560 // FUNCTION: SHH360 0x82cd2800


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Immunity(99, 0.0f, 0.0f, 0, true, 0x10000000);) // FUNCTION: SHH 0x1095b5a0 // FUNCTION: SHH360 0x82cd2828



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_BloodBoss_Quad_Stunned, 0, 10, false);) // FUNCTION: SHH 0x1095b5e0 // FUNCTION: SHH360 0x82cd2880



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095b620 // FUNCTION: SHH360 0x82cd28d0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_TransToStun, char_script_BloodBoss) // FUNCTION: SHH 0x1095b640 // FUNCTION: SHH360 0x82cd28d8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_TransToStun) // FUNCTION: SHH360 0x82cd67a8

short sq_idx_BloodBoss_Quad_Stunned;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Stunned, char_script_BloodBoss, "BloodBoss_Quad_Stunned", sq_idx_BloodBoss_Quad_Stunned) // FUNCTION: SHH 0x1095b670 // FUNCTION: SHH360 0x82cd67f8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Stunned) // FUNCTION: SHH 0x1095b6c0 // FUNCTION: SHH360 0x82cd4cb8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_StunnedIdle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Stunned) // FUNCTION: SHH 0x1095b720 // FUNCTION: SHH360 0x82cd4d08
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Stunned, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095b7c0 // FUNCTION: SHH360 0x82cd28e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Stunned, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), TScriptCharacter* pPlayer = c.GetScriptCharacter(c.Get_PlayerID()); if (pPlayer != 0) { pPlayer->Target_FindProspects(); pPlayer->Target_FindCharacterProspects(); pPlayer->stalkTarget = c.GetMyID(); }) // FUNCTION: SHH 0x1095b7e0 // FUNCTION: SHH360 0x82cd28e8









	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Stunned, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095b840 // FUNCTION: SHH360 0x82cd2950
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Stunned, char_script_BloodBoss) // FUNCTION: SHH 0x1095b860 // FUNCTION: SHH360 0x82cd2958
	if (c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Stunned) // FUNCTION: SHH360 0x82cd6860

short sq_idx_BloodBoss_Quad_TransFromStun;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss, "BloodBoss_Quad_TransFromStun", sq_idx_BloodBoss_Quad_TransFromStun) // FUNCTION: SHH 0x1095b8c0 // FUNCTION: SHH360 0x82cd68b0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_TransFromStun) // FUNCTION: SHH 0x1095b910 // FUNCTION: SHH360 0x82cd4dc8
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_StunTransToIdle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_TransFromStun) // FUNCTION: SHH 0x1095b950 // FUNCTION: SHH360 0x82cd4e00
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095ba30 // FUNCTION: SHH360 0x82cd29c8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Hud_UntriggerStrugglePrompt();

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1095ba50 // FUNCTION: SHH360 0x82cd29d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x1095ba90 // FUNCTION: SHH360 0x82cd2a28


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1095bab0 // FUNCTION: SHH360 0x82cd2a38
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095bae0 // FUNCTION: SHH360 0x82cd2a78
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_TransFromStun, char_script_BloodBoss) // FUNCTION: SHH 0x1095bb00 // FUNCTION: SHH360 0x82cd2a80

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_TransFromStun) // FUNCTION: SHH360 0x82cd6918

short sq_idx_BloodBoss_Quad_R1_StunShake;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_R1_StunShake, char_script_BloodBoss, "BloodBoss_Quad_R1_StunShake", sq_idx_BloodBoss_Quad_R1_StunShake) // FUNCTION: SHH 0x1095bb30 // FUNCTION: SHH360 0x82cd6968

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_R1_StunShake) // FUNCTION: SHH 0x1095bb80 // FUNCTION: SHH360 0x82cd4ef0
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_R1_StunShake";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_R1_StunShake) // FUNCTION: SHH 0x1095bbd0 // FUNCTION: SHH360 0x82cd4f30
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_StunShake, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1095bc70 // FUNCTION: SHH360 0x82cd2a88
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_StunShake, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_Stunned, 0, 10, false);) // FUNCTION: SHH 0x1095bc90 // FUNCTION: SHH360 0x82cd2a90


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_R1_StunShake, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1095bcc0 // FUNCTION: SHH360 0x82cd2ab0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_R1_StunShake, char_script_BloodBoss) // FUNCTION: SHH 0x1095bce0 // FUNCTION: SHH360 0x82cd2ab8
	if (c.Target_DistanceWithin(120.0f, -1))
	{
		c.Hud_TriggerStrugglePrompt(4);
	}
	else
	{
		c.Hud_UntriggerStrugglePrompt();
	}


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_R1_StunShake) // FUNCTION: SHH360 0x82cd69d0

// FUNCTION: SHH360 0x831b02f8 static ??__Eseq_BloodBoss_Bi_R1_LLegF_inst@seq_BloodBoss_Bi_R1_LLegF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0370 static ??__Eseq_BloodBoss_Bi_R1_LLegL_inst@seq_BloodBoss_Bi_R1_LLegL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b03e8 static ??__Eseq_BloodBoss_Bi_R1_LLegR_inst@seq_BloodBoss_Bi_R1_LLegR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0460 static ??__Eseq_BloodBoss_Bi_R1_LLegB_inst@seq_BloodBoss_Bi_R1_LLegB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b04d8 static ??__Eseq_BloodBoss_Bi_R1_RLegF_inst@seq_BloodBoss_Bi_R1_RLegF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0550 static ??__Eseq_BloodBoss_Bi_R1_RLegL_inst@seq_BloodBoss_Bi_R1_RLegL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b05c8 static ??__Eseq_BloodBoss_Bi_R1_RLegR_inst@seq_BloodBoss_Bi_R1_RLegR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0640 static ??__Eseq_BloodBoss_Bi_R1_RLegB_inst@seq_BloodBoss_Bi_R1_RLegB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b06b8 static ??__Eseq_BloodBoss_Bi_TransToStun_inst@seq_BloodBoss_Bi_TransToStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0730 static ??__Eseq_BloodBoss_Bi_Stunned_inst@seq_BloodBoss_Bi_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b07a8 static ??__Eseq_BloodBoss_Bi_TransFromStun_inst@seq_BloodBoss_Bi_TransFromStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0820 static ??__Eseq_BloodBoss_Bi_TransFromStun_Two_inst@seq_BloodBoss_Bi_TransFromStun_Two_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0898 static ??__Eseq_BloodBoss_Bi_StunHitFront_inst@seq_BloodBoss_Bi_StunHitFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0910 static ??__Eseq_BloodBoss_Bi_StunHitLeft_inst@seq_BloodBoss_Bi_StunHitLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0988 static ??__Eseq_BloodBoss_Bi_StunHitRight_inst@seq_BloodBoss_Bi_StunHitRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0a00 static ??__Eseq_BloodBoss_Bi_StunHitBack_inst@seq_BloodBoss_Bi_StunHitBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0a78 static ??__Eseq_BloodBoss_Bi_StunHitTop_inst@seq_BloodBoss_Bi_StunHitTop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0af0 static ??__Eseq_BloodBoss_Quad_R1_F_inst@seq_BloodBoss_Quad_R1_F_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0b68 static ??__Eseq_BloodBoss_Quad_R1_L_inst@seq_BloodBoss_Quad_R1_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0be0 static ??__Eseq_BloodBoss_Quad_R1_R_inst@seq_BloodBoss_Quad_R1_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0c58 static ??__Eseq_BloodBoss_Quad_R1_B_inst@seq_BloodBoss_Quad_R1_B_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0cd0 static ??__Eseq_BloodBoss_Quad_R1_T_inst@seq_BloodBoss_Quad_R1_T_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0d48 static ??__Eseq_BloodBoss_Quad_R2_FUp_inst@seq_BloodBoss_Quad_R2_FUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0dc0 static ??__Eseq_BloodBoss_Quad_R2_FDn_inst@seq_BloodBoss_Quad_R2_FDn_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0e38 static ??__Eseq_BloodBoss_Quad_R1_FLt_inst@seq_BloodBoss_Quad_R1_FLt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0eb0 static ??__Eseq_BloodBoss_Quad_R1_FRt_inst@seq_BloodBoss_Quad_R1_FRt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0f28 static ??__Eseq_BloodBoss_Quad_R3_F_inst@seq_BloodBoss_Quad_R3_F_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b0fa0 static ??__Eseq_BloodBoss_Quad_Ceiling_R1_Top_inst@seq_BloodBoss_Quad_Ceiling_R1_Top_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1018 static ??__Eseq_BloodBoss_Quad_CeilingFallToStun_inst@seq_BloodBoss_Quad_CeilingFallToStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1090 static ??__Eseq_BloodBoss_Quad_CeilingSteamFall_inst@seq_BloodBoss_Quad_CeilingSteamFall_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1108 static ??__Eseq_BloodBoss_Quad_ChargeKnockOut_inst@seq_BloodBoss_Quad_ChargeKnockOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1180 static ??__Eseq_BloodBoss_Quad_TransToStun_inst@seq_BloodBoss_Quad_TransToStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b11f8 static ??__Eseq_BloodBoss_Quad_Stunned_inst@seq_BloodBoss_Quad_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1270 static ??__Eseq_BloodBoss_Quad_TransFromStun_inst@seq_BloodBoss_Quad_TransFromStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b12e8 static ??__Eseq_BloodBoss_Quad_R1_StunShake_inst@seq_BloodBoss_Quad_R1_StunShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832edc20 static ??__Fseq_BloodBoss_Bi_R1_LLegF_inst@seq_BloodBoss_Bi_R1_LLegF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832edc78 static ??__Fseq_BloodBoss_Bi_R1_LLegL_inst@seq_BloodBoss_Bi_R1_LLegL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832edcd0 static ??__Fseq_BloodBoss_Bi_R1_LLegR_inst@seq_BloodBoss_Bi_R1_LLegR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832edd28 static ??__Fseq_BloodBoss_Bi_R1_LLegB_inst@seq_BloodBoss_Bi_R1_LLegB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832edd80 static ??__Fseq_BloodBoss_Bi_R1_RLegF_inst@seq_BloodBoss_Bi_R1_RLegF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eddd8 static ??__Fseq_BloodBoss_Bi_R1_RLegL_inst@seq_BloodBoss_Bi_R1_RLegL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ede30 static ??__Fseq_BloodBoss_Bi_R1_RLegR_inst@seq_BloodBoss_Bi_R1_RLegR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ede88 static ??__Fseq_BloodBoss_Bi_R1_RLegB_inst@seq_BloodBoss_Bi_R1_RLegB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832edee0 static ??__Fseq_BloodBoss_Bi_TransToStun_inst@seq_BloodBoss_Bi_TransToStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832edf38 static ??__Fseq_BloodBoss_Bi_Stunned_inst@seq_BloodBoss_Bi_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x832edf90 static ??__Fseq_BloodBoss_Bi_TransFromStun_inst@seq_BloodBoss_Bi_TransFromStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832edfe8 static ??__Fseq_BloodBoss_Bi_TransFromStun_Two_inst@seq_BloodBoss_Bi_TransFromStun_Two_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee040 static ??__Fseq_BloodBoss_Bi_StunHitFront_inst@seq_BloodBoss_Bi_StunHitFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee098 static ??__Fseq_BloodBoss_Bi_StunHitLeft_inst@seq_BloodBoss_Bi_StunHitLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee0f0 static ??__Fseq_BloodBoss_Bi_StunHitRight_inst@seq_BloodBoss_Bi_StunHitRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee148 static ??__Fseq_BloodBoss_Bi_StunHitBack_inst@seq_BloodBoss_Bi_StunHitBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee1a0 static ??__Fseq_BloodBoss_Bi_StunHitTop_inst@seq_BloodBoss_Bi_StunHitTop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee1f8 static ??__Fseq_BloodBoss_Quad_R1_F_inst@seq_BloodBoss_Quad_R1_F_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee250 static ??__Fseq_BloodBoss_Quad_R1_L_inst@seq_BloodBoss_Quad_R1_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee2a8 static ??__Fseq_BloodBoss_Quad_R1_R_inst@seq_BloodBoss_Quad_R1_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee300 static ??__Fseq_BloodBoss_Quad_R1_B_inst@seq_BloodBoss_Quad_R1_B_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee358 static ??__Fseq_BloodBoss_Quad_R1_T_inst@seq_BloodBoss_Quad_R1_T_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee3b0 static ??__Fseq_BloodBoss_Quad_R2_FUp_inst@seq_BloodBoss_Quad_R2_FUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee408 static ??__Fseq_BloodBoss_Quad_R2_FDn_inst@seq_BloodBoss_Quad_R2_FDn_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee460 static ??__Fseq_BloodBoss_Quad_R1_FLt_inst@seq_BloodBoss_Quad_R1_FLt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee4b8 static ??__Fseq_BloodBoss_Quad_R1_FRt_inst@seq_BloodBoss_Quad_R1_FRt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee510 static ??__Fseq_BloodBoss_Quad_R3_F_inst@seq_BloodBoss_Quad_R3_F_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee568 static ??__Fseq_BloodBoss_Quad_Ceiling_R1_Top_inst@seq_BloodBoss_Quad_Ceiling_R1_Top_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee5c0 static ??__Fseq_BloodBoss_Quad_CeilingFallToStun_inst@seq_BloodBoss_Quad_CeilingFallToStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee618 static ??__Fseq_BloodBoss_Quad_CeilingSteamFall_inst@seq_BloodBoss_Quad_CeilingSteamFall_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee670 static ??__Fseq_BloodBoss_Quad_ChargeKnockOut_inst@seq_BloodBoss_Quad_ChargeKnockOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee6c8 static ??__Fseq_BloodBoss_Quad_TransToStun_inst@seq_BloodBoss_Quad_TransToStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee720 static ??__Fseq_BloodBoss_Quad_Stunned_inst@seq_BloodBoss_Quad_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee778 static ??__Fseq_BloodBoss_Quad_TransFromStun_inst@seq_BloodBoss_Quad_TransFromStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ee7d0 static ??__Fseq_BloodBoss_Quad_R1_StunShake_inst@seq_BloodBoss_Quad_R1_StunShake_namespace@@YAXXZ
