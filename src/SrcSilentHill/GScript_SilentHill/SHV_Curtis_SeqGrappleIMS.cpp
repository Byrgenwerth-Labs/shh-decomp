// SHV_Curtis_SeqGrappleIMS.cpp
#include "SHV_CurtisCharacter.h"
#include "AutoGenCharSeq.h"


#ifdef _XBOX

short sq_idx_IMS_Elle_AdmireSaw1_GR;
SCRIPT_SEQUENCE(seq_IMS_Elle_AdmireSaw1_GR, char_script_Curtis, "IMS_Elle_AdmireSaw1_GR", sq_idx_IMS_Elle_AdmireSaw1_GR) // FUNCTION: SHH360 0x82c96b40

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_AdmireSaw1_GR) // FUNCTION: SHH360 0x82c95048
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);

	m_animName = "GR_CTS_TortureChair_AdmireSaw1";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_AdmireSaw1_GR) // FUNCTION: SHH360 0x82c95080
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw1_GR, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH360 0x82c93df8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw1_GR, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82c93e00

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_AdmireSaw1_GR, char_script_Curtis) // FUNCTION: SHH360 0x82c93e08

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_AdmireSaw1_GR) // FUNCTION: SHH360 0x82c96198



short sq_idx_IMS_Elle_AdmireSaw2_GR;
SCRIPT_SEQUENCE(seq_IMS_Elle_AdmireSaw2_GR, char_script_Curtis, "IMS_Elle_AdmireSaw2_GR", sq_idx_IMS_Elle_AdmireSaw2_GR) // FUNCTION: SHH360 0x82c961e8

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_AdmireSaw2_GR) // FUNCTION: SHH360 0x82c95128
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);

	m_animName = "GR_CTS_TortureChair_AdmireSaw2";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_AdmireSaw2_GR) // FUNCTION: SHH360 0x82c95160
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw2_GR, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH360 0x82c93e10
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_AdmireSaw2_GR, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82c93e18

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_AdmireSaw2_GR, char_script_Curtis) // FUNCTION: SHH360 0x82c93e20

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_AdmireSaw2_GR) // FUNCTION: SHH360 0x82c96250



short sq_idx_IMS_Elle_Taunt1_GR;
SCRIPT_SEQUENCE(seq_IMS_Elle_Taunt1_GR, char_script_Curtis, "IMS_Elle_Taunt1_GR", sq_idx_IMS_Elle_Taunt1_GR) // FUNCTION: SHH360 0x82c962a0

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Taunt1_GR) // FUNCTION: SHH360 0x82c95208
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);

	m_animName = "gr_cts_torturechair_taunt1";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Taunt1_GR) // FUNCTION: SHH360 0x82c95240
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt1_GR, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH360 0x82c93e28
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt1_GR, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82c93e30

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Taunt1_GR, char_script_Curtis) // FUNCTION: SHH360 0x82c93e38

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Taunt1_GR) // FUNCTION: SHH360 0x82c96308



short sq_idx_IMS_Elle_Taunt2_GR;
SCRIPT_SEQUENCE(seq_IMS_Elle_Taunt2_GR, char_script_Curtis, "IMS_Elle_Taunt2_GR", sq_idx_IMS_Elle_Taunt2_GR) // FUNCTION: SHH360 0x82c96358

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Taunt2_GR) // FUNCTION: SHH360 0x82c952e8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);

	m_animName = "gr_cts_torturechair_taunt2";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Taunt2_GR) // FUNCTION: SHH360 0x82c95320
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt2_GR, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH360 0x82c93e40
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt2_GR, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82c93e48

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Taunt2_GR, char_script_Curtis) // FUNCTION: SHH360 0x82c93e50

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Taunt2_GR) // FUNCTION: SHH360 0x82c963c0



short sq_idx_IMS_Elle_Taunt3_GR;
SCRIPT_SEQUENCE(seq_IMS_Elle_Taunt3_GR, char_script_Curtis, "IMS_Elle_Taunt3_GR", sq_idx_IMS_Elle_Taunt3_GR) // FUNCTION: SHH360 0x82c96410

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Taunt3_GR) // FUNCTION: SHH360 0x82c953c8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);

	m_animName = "gr_cts_torturechair_taunt3";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Taunt3_GR) // FUNCTION: SHH360 0x82c95400
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt3_GR, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH360 0x82c93e58
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Taunt3_GR, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82c93e60

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Taunt3_GR, char_script_Curtis) // FUNCTION: SHH360 0x82c93e68

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Taunt3_GR) // FUNCTION: SHH360 0x82c96478



short sq_idx_IMS_Elle_Facegrab_GR;
SCRIPT_SEQUENCE(seq_IMS_Elle_Facegrab_GR, char_script_Curtis, "IMS_Elle_Facegrab_GR", sq_idx_IMS_Elle_Facegrab_GR) // FUNCTION: SHH360 0x82c964c8

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Facegrab_GR) // FUNCTION: SHH360 0x82c954a8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);

	m_animName = "gr_cts_torturechair_facegrab";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Facegrab_GR) // FUNCTION: SHH360 0x82c954e0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Facegrab_GR, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH360 0x82c93e70
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Facegrab_GR, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82c93e78

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Facegrab_GR, char_script_Curtis) // FUNCTION: SHH360 0x82c93e80

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Facegrab_GR) // FUNCTION: SHH360 0x82c96530



short sq_idx_IMS_Elle_Finisher_GR;
SCRIPT_SEQUENCE(seq_IMS_Elle_Finisher_GR, char_script_Curtis, "IMS_Elle_Finisher_GR", sq_idx_IMS_Elle_Finisher_GR) // FUNCTION: SHH360 0x82c96580

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Finisher_GR) // FUNCTION: SHH360 0x82c95588
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);

	m_animName = "gr_cts_torturechair_finisher";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Finisher_GR) // FUNCTION: SHH360 0x82c955c0
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Finisher_GR, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH360 0x82c93e88
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Finisher_GR, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH360 0x82c93e90

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Finisher_GR, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82c93ea0

SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Finisher_GR, char_script_Curtis) // FUNCTION: SHH360 0x82c93ea8

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Finisher_GR) // FUNCTION: SHH360 0x82c965e8

#endif


#ifdef _XBOX
static const int s_iSawCounterDelay = 30;
#else
static const int s_iSawCounterDelay = 15;
#endif





























short sq_idx_Curt_SawTaunt1;
SCRIPT_SEQUENCE(seq_Curt_SawTaunt1, char_script_Curtis, "Curt_SawTaunt1", sq_idx_Curt_SawTaunt1) SCRIPT_SEQUENCE_INIT(seq_Curt_SawTaunt1) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "CTS_Saw_CombatTaunt1"; m_ScriptBinds.Add(TString("levelM14")); SCRIPT_SEQUENCE_EVENTS(seq_Curt_SawTaunt1) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt1, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt1, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Enter), int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.iPrevTauntType = 1;) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt1, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Exit), int randVal = c.giRandom(0, 3); c.tTauntCooldown = randVal * 50 + 100;) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt1, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt1, char_script_Curtis, TFrameRangeCondition condition(0, 29, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt1, char_script_Curtis, TFrameRangeCondition condition(30, -1, -1), if (c.stalkTarget != 0 && !c.TargetInFOV(90.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); }) SCRIPT_SEQUENCE_TICK(seq_Curt_SawTaunt1, char_script_Curtis) int iAnimTick = c.Anim_GetTick(0); if (iAnimTick > s_iSawCounterDelay && iAnimTick <= 113 && sq_idx_Curt_SawCounterU) { c.AI_Blend(c.bLightAttack, sq_idx_Curt_SawCounterU, 0, 10, false, 24); } if (sq_idx_Curt_SawCounterL) { c.AI_Blend(c.bHeavyAttack, sq_idx_Curt_SawCounterL, 0, 10, false, 24); } SCRIPT_SEQUENCE_INSTANCE(seq_Curt_SawTaunt1) short sq_idx_Curt_SawTaunt2; // FUNCTION: SHH 0x10904070 // FUNCTION: SHH 0x109040c0 // FUNCTION: SHH 0x10904150 // FUNCTION: SHH 0x10904270 // FUNCTION: SHH 0x10904290 // FUNCTION: SHH 0x109044e0 // FUNCTION: SHH 0x10904530 // FUNCTION: SHH 0x10904560 // FUNCTION: SHH 0x10904580 // FUNCTION: SHH 0x109045e0 // FUNCTION: SHH360 0x82c96638 // FUNCTION: SHH360 0x82c96ba8 // FUNCTION: SHH360 0x82c95680 // FUNCTION: SHH360 0x82c93eb0 // FUNCTION: SHH360 0x82c93eb8 // FUNCTION: SHH360 0x82c94048 // FUNCTION: SHH360 0x82c94098 // FUNCTION: SHH360 0x82c940a8 // FUNCTION: SHH360 0x82c940b0 // FUNCTION: SHH360 0x82c94118 // FUNCTION: SHH360 0x82c966a0
SCRIPT_SEQUENCE(seq_Curt_SawTaunt2, char_script_Curtis, "Curt_SawTaunt2", sq_idx_Curt_SawTaunt2) SCRIPT_SEQUENCE_INIT(seq_Curt_SawTaunt2) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "CTS_Saw_CombatTaunt2"; m_ScriptBinds.Add(TString("levelM14")); SCRIPT_SEQUENCE_EVENTS(seq_Curt_SawTaunt2) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt2, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt2, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Enter), int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.iPrevTauntType = 2;) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt2, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Exit), int randVal = c.giRandom(0, 3); c.tTauntCooldown = randVal * 50 + 100;) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt2, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt2, char_script_Curtis, TFrameRangeCondition condition(0, 29, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt2, char_script_Curtis, TFrameRangeCondition condition(30, -1, -1), if (c.stalkTarget != 0 && !c.TargetInFOV(90.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); }) SCRIPT_SEQUENCE_TICK(seq_Curt_SawTaunt2, char_script_Curtis) int iAnimTick = c.Anim_GetTick(0); if (iAnimTick > s_iSawCounterDelay && iAnimTick <= 113 && sq_idx_Curt_SawCounterD) { c.AI_Blend(c.bLightAttack, sq_idx_Curt_SawCounterD, 0, 10, false, 24); } if (false) { c.AI_Blend(c.bHeavyAttack, 0, 0, 10, false, 24); } SCRIPT_SEQUENCE_INSTANCE(seq_Curt_SawTaunt2) short sq_idx_Curt_SawTaunt3; // FUNCTION: SHH 0x10904680 // FUNCTION: SHH 0x109046d0 // FUNCTION: SHH 0x10904760 // FUNCTION: SHH 0x10904880 // FUNCTION: SHH 0x109048a0 // FUNCTION: SHH 0x10904af0 // FUNCTION: SHH 0x10904b40 // FUNCTION: SHH 0x10904b70 // FUNCTION: SHH 0x10904b90 // FUNCTION: SHH 0x10904bf0 // FUNCTION: SHH360 0x82c966f0 // FUNCTION: SHH360 0x82c96c18 // FUNCTION: SHH360 0x82c957a8 // FUNCTION: SHH360 0x82c941b8 // FUNCTION: SHH360 0x82c941c0 // FUNCTION: SHH360 0x82c94358 // FUNCTION: SHH360 0x82c943a8 // FUNCTION: SHH360 0x82c943b8 // FUNCTION: SHH360 0x82c943c0 // FUNCTION: SHH360 0x82c94428 // FUNCTION: SHH360 0x82c96758
SCRIPT_SEQUENCE(seq_Curt_SawTaunt3, char_script_Curtis, "Curt_SawTaunt3", sq_idx_Curt_SawTaunt3) SCRIPT_SEQUENCE_INIT(seq_Curt_SawTaunt3) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "CTS_Saw_CombatTaunt3"; m_ScriptBinds.Add(TString("levelM14")); SCRIPT_SEQUENCE_EVENTS(seq_Curt_SawTaunt3) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt3, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt3, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Enter), int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f); c.iPrevTauntType = 3;) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt3, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Exit), int randVal = c.giRandom(0, 3); c.tTauntCooldown = randVal * 50 + 100;) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt3, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt3, char_script_Curtis, TFrameRangeCondition condition(0, 29, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawTaunt3, char_script_Curtis, TFrameRangeCondition condition(30, -1, -1), if (c.stalkTarget != 0 && !c.TargetInFOV(90.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); }) SCRIPT_SEQUENCE_TICK(seq_Curt_SawTaunt3, char_script_Curtis) int iAnimTick = c.Anim_GetTick(0); if (iAnimTick > s_iSawCounterDelay && iAnimTick <= 113 && sq_idx_Curt_SawCounterL) { c.AI_Blend(c.bLightAttack, sq_idx_Curt_SawCounterL, 0, 10, false, 24); } if (sq_idx_Curt_SawCounterR) { c.AI_Blend(c.bHeavyAttack, sq_idx_Curt_SawCounterR, 0, 10, false, 24); } SCRIPT_SEQUENCE_INSTANCE(seq_Curt_SawTaunt3) // FUNCTION: SHH 0x10904c80 // FUNCTION: SHH 0x10904cd0 // FUNCTION: SHH 0x10904d60 // FUNCTION: SHH 0x10904e80 // FUNCTION: SHH 0x10904ea0 // FUNCTION: SHH 0x109050f0 // FUNCTION: SHH 0x10905140 // FUNCTION: SHH 0x10905170 // FUNCTION: SHH 0x10905190 // FUNCTION: SHH 0x109051f0 // FUNCTION: SHH360 0x82c967a8 // FUNCTION: SHH360 0x82c96c88 // FUNCTION: SHH360 0x82c958d0 // FUNCTION: SHH360 0x82c94498 // FUNCTION: SHH360 0x82c944a0 // FUNCTION: SHH360 0x82c94638 // FUNCTION: SHH360 0x82c94688 // FUNCTION: SHH360 0x82c94698 // FUNCTION: SHH360 0x82c946a0 // FUNCTION: SHH360 0x82c94708 // FUNCTION: SHH360 0x82c96810































short sq_idx_Curt_SawCounterU;
SCRIPT_SEQUENCE(seq_Curt_SawCounterU, char_script_Curtis, "Curt_SawCounterU", sq_idx_Curt_SawCounterU) SCRIPT_SEQUENCE_INIT(seq_Curt_SawCounterU) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "alx_saw_counteru"; m_ScriptBinds.Add(TString("levelM14")); SCRIPT_SEQUENCE_EVENTS(seq_Curt_SawCounterU) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterU, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterU, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Enter), int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterU, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterU, char_script_Curtis, TFrameRangeCondition condition(0, 21, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterU, char_script_Curtis, TFrameRangeCondition condition(22, 22, 0), c.Inventory_EnableOffensive(true, false);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterU, char_script_Curtis, TFrameRangeCondition condition(23, 26, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterU, char_script_Curtis, TFrameRangeCondition condition(27, 27, 0), c.Inventory_EnableOffensive(false, false);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterU, char_script_Curtis, TFrameRangeCondition condition(28, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Curt_SawCounterU, char_script_Curtis) c.Melee_OfferPerfectDefense("Dodge_B", 22, 25, 7); SCRIPT_SEQUENCE_INSTANCE(seq_Curt_SawCounterU) short sq_idx_Curt_SawCounterD; // FUNCTION: SHH 0x10905290 // FUNCTION: SHH 0x109052e0 // FUNCTION: SHH 0x10905370 // FUNCTION: SHH 0x10905580 // FUNCTION: SHH 0x109055a0 // FUNCTION: SHH 0x109057e0 // FUNCTION: SHH 0x10905810 // FUNCTION: SHH 0x10905830 // FUNCTION: SHH 0x10905860 // FUNCTION: SHH 0x10905880 // FUNCTION: SHH 0x109058b0 // FUNCTION: SHH 0x109058d0 // FUNCTION: SHH360 0x82c96860 // FUNCTION: SHH360 0x82c96cf8 // FUNCTION: SHH360 0x82c959f8 // FUNCTION: SHH360 0x82c947a8 // FUNCTION: SHH360 0x82c947b0 // FUNCTION: SHH360 0x82c94940 // FUNCTION: SHH360 0x82c94950 // FUNCTION: SHH360 0x82c94958 // FUNCTION: SHH360 0x82c94968 // FUNCTION: SHH360 0x82c94970 // FUNCTION: SHH360 0x82c94980 // FUNCTION: SHH360 0x82c94988 // FUNCTION: SHH360 0x82c968c8
SCRIPT_SEQUENCE(seq_Curt_SawCounterD, char_script_Curtis, "Curt_SawCounterD", sq_idx_Curt_SawCounterD) SCRIPT_SEQUENCE_INIT(seq_Curt_SawCounterD) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "alx_saw_counterd"; m_ScriptBinds.Add(TString("levelM14")); SCRIPT_SEQUENCE_EVENTS(seq_Curt_SawCounterD) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterD, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterD, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Enter), int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterD, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterD, char_script_Curtis, TFrameRangeCondition condition(0, 19, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterD, char_script_Curtis, TFrameRangeCondition condition(20, 20, 0), c.Inventory_EnableOffensive(true, false);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterD, char_script_Curtis, TFrameRangeCondition condition(21, 27, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterD, char_script_Curtis, TFrameRangeCondition condition(28, 28, 0), c.Inventory_EnableOffensive(false, false);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterD, char_script_Curtis, TFrameRangeCondition condition(29, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Curt_SawCounterD, char_script_Curtis) c.Melee_OfferPerfectDefense("Dodge_B", 20, 23, 5); SCRIPT_SEQUENCE_INSTANCE(seq_Curt_SawCounterD) short sq_idx_Curt_SawCounterL; // FUNCTION: SHH 0x10905910 // FUNCTION: SHH 0x10905960 // FUNCTION: SHH 0x109059f0 // FUNCTION: SHH 0x10905c00 // FUNCTION: SHH 0x10905c20 // FUNCTION: SHH 0x10905e60 // FUNCTION: SHH 0x10905e90 // FUNCTION: SHH 0x10905eb0 // FUNCTION: SHH 0x10905ee0 // FUNCTION: SHH 0x10905f00 // FUNCTION: SHH 0x10905f30 // FUNCTION: SHH 0x10905f50 // FUNCTION: SHH360 0x82c96918 // FUNCTION: SHH360 0x82c96d68 // FUNCTION: SHH360 0x82c95be0 // FUNCTION: SHH360 0x82c949d0 // FUNCTION: SHH360 0x82c949d8 // FUNCTION: SHH360 0x82c94b68 // FUNCTION: SHH360 0x82c94b78 // FUNCTION: SHH360 0x82c94b80 // FUNCTION: SHH360 0x82c94b90 // FUNCTION: SHH360 0x82c94b98 // FUNCTION: SHH360 0x82c94ba8 // FUNCTION: SHH360 0x82c94bb0 // FUNCTION: SHH360 0x82c96980
SCRIPT_SEQUENCE(seq_Curt_SawCounterL, char_script_Curtis, "Curt_SawCounterL", sq_idx_Curt_SawCounterL) SCRIPT_SEQUENCE_INIT(seq_Curt_SawCounterL) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "alx_saw_counterl"; m_ScriptBinds.Add(TString("levelM14")); SCRIPT_SEQUENCE_EVENTS(seq_Curt_SawCounterL) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterL, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterL, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Enter), int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterL, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterL, char_script_Curtis, TFrameRangeCondition condition(0, 20, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterL, char_script_Curtis, TFrameRangeCondition condition(21, 21, 0), c.Inventory_EnableOffensive(true, false);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterL, char_script_Curtis, TFrameRangeCondition condition(22, 30, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterL, char_script_Curtis, TFrameRangeCondition condition(31, 31, 0), c.Inventory_EnableOffensive(false, false);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterL, char_script_Curtis, TFrameRangeCondition condition(32, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Curt_SawCounterL, char_script_Curtis) c.Melee_OfferPerfectDefense("Dodge_R", 21, 24, 6); SCRIPT_SEQUENCE_INSTANCE(seq_Curt_SawCounterL) short sq_idx_Curt_SawCounterR; // FUNCTION: SHH 0x10905f90 // FUNCTION: SHH 0x10905fe0 // FUNCTION: SHH 0x10906070 // FUNCTION: SHH 0x10906280 // FUNCTION: SHH 0x109062a0 // FUNCTION: SHH 0x109064e0 // FUNCTION: SHH 0x10906510 // FUNCTION: SHH 0x10906530 // FUNCTION: SHH 0x10906560 // FUNCTION: SHH 0x10906580 // FUNCTION: SHH 0x109065b0 // FUNCTION: SHH 0x109065d0 // FUNCTION: SHH360 0x82c969d0 // FUNCTION: SHH360 0x82c96dd8 // FUNCTION: SHH360 0x82c95dc8 // FUNCTION: SHH360 0x82c94bf8 // FUNCTION: SHH360 0x82c94c00 // FUNCTION: SHH360 0x82c94d90 // FUNCTION: SHH360 0x82c94da0 // FUNCTION: SHH360 0x82c94da8 // FUNCTION: SHH360 0x82c94db8 // FUNCTION: SHH360 0x82c94dc0 // FUNCTION: SHH360 0x82c94dd0 // FUNCTION: SHH360 0x82c94dd8 // FUNCTION: SHH360 0x82c96a38
SCRIPT_SEQUENCE(seq_Curt_SawCounterR, char_script_Curtis, "Curt_SawCounterR", sq_idx_Curt_SawCounterR) SCRIPT_SEQUENCE_INIT(seq_Curt_SawCounterR) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "alx_saw_counterr"; m_ScriptBinds.Add(TString("levelM14")); SCRIPT_SEQUENCE_EVENTS(seq_Curt_SawCounterR) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterR, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterR, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Enter), int iPickupID = c.Inventory_GetObjectIDOfPickup(0); if (1) { c.FX_SpawnTransient(c.fxSawEngineSpark, TIDStringLiteral("IDS_FX_SPARKS_SAW01")); c.FX_AttachAttachment(c.fxSawEngineSpark, iPickupID, TIDStringLiteral("blade")); c.FX_SetOffset(c.fxSawEngineSpark, 0.0f, 0.0f, 22.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineSpark, PEM_TRIGGER); } c.FX_SpawnTransient(c.fxSawEngineIdle, TIDStringLiteral("IDS_FX_SMOKE_SAW")); c.FX_AttachAttachment(c.fxSawEngineIdle, iPickupID, TIDStringLiteral("ripCord")); c.FX_SetOffset(c.fxSawEngineIdle, 0.0f, 0.0f, 9.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxSawEngineIdle, PEM_TRIGGER); c.Inventory_PlayAnimation("Saw_Heavy", c.IV.Current_PickupID, 0.0f, 0, false, 3.0f);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterR, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterR, char_script_Curtis, TFrameRangeCondition condition(0, 23, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterR, char_script_Curtis, TFrameRangeCondition condition(24, 24, 0), c.Inventory_EnableOffensive(true, false);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterR, char_script_Curtis, TFrameRangeCondition condition(25, 32, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterR, char_script_Curtis, TFrameRangeCondition condition(33, 33, 0), c.Inventory_EnableOffensive(false, false);) SCRIPT_SEQUENCE_EVENT(seq_Curt_SawCounterR, char_script_Curtis, TFrameRangeCondition condition(34, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Curt_SawCounterR, char_script_Curtis) c.Melee_OfferPerfectDefense("Dodge_L", 24, 27, 9); SCRIPT_SEQUENCE_INSTANCE(seq_Curt_SawCounterR) // FUNCTION: SHH 0x10906610 // FUNCTION: SHH 0x10906660 // FUNCTION: SHH 0x109066f0 // FUNCTION: SHH 0x10906900 // FUNCTION: SHH 0x10906920 // FUNCTION: SHH 0x10906b60 // FUNCTION: SHH 0x10906b90 // FUNCTION: SHH 0x10906bb0 // FUNCTION: SHH 0x10906be0 // FUNCTION: SHH 0x10906c00 // FUNCTION: SHH 0x10906c30 // FUNCTION: SHH 0x10906c50 // FUNCTION: SHH360 0x82c96a88 // FUNCTION: SHH360 0x82c96e48 // FUNCTION: SHH360 0x82c95fb0 // FUNCTION: SHH360 0x82c94e20 // FUNCTION: SHH360 0x82c94e28 // FUNCTION: SHH360 0x82c94fb8 // FUNCTION: SHH360 0x82c94fc8 // FUNCTION: SHH360 0x82c94fd0 // FUNCTION: SHH360 0x82c94fe0 // FUNCTION: SHH360 0x82c94fe8 // FUNCTION: SHH360 0x82c94ff8 // FUNCTION: SHH360 0x82c95000 // FUNCTION: SHH360 0x82c96af0

// FUNCTION: SHH360 0x831a6638 static ??__Eseq_IMS_Elle_AdmireSaw1_GR_inst@seq_IMS_Elle_AdmireSaw1_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a66b0 static ??__Eseq_IMS_Elle_AdmireSaw2_GR_inst@seq_IMS_Elle_AdmireSaw2_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6728 static ??__Eseq_IMS_Elle_Taunt1_GR_inst@seq_IMS_Elle_Taunt1_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a67a0 static ??__Eseq_IMS_Elle_Taunt2_GR_inst@seq_IMS_Elle_Taunt2_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6818 static ??__Eseq_IMS_Elle_Taunt3_GR_inst@seq_IMS_Elle_Taunt3_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6890 static ??__Eseq_IMS_Elle_Facegrab_GR_inst@seq_IMS_Elle_Facegrab_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6908 static ??__Eseq_IMS_Elle_Finisher_GR_inst@seq_IMS_Elle_Finisher_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6980 static ??__Eseq_Curt_SawTaunt1_inst@seq_Curt_SawTaunt1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a69f8 static ??__Eseq_Curt_SawTaunt2_inst@seq_Curt_SawTaunt2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6a70 static ??__Eseq_Curt_SawTaunt3_inst@seq_Curt_SawTaunt3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6ae8 static ??__Eseq_Curt_SawCounterU_inst@seq_Curt_SawCounterU_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6b60 static ??__Eseq_Curt_SawCounterD_inst@seq_Curt_SawCounterD_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6bd8 static ??__Eseq_Curt_SawCounterL_inst@seq_Curt_SawCounterL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6c50 static ??__Eseq_Curt_SawCounterR_inst@seq_Curt_SawCounterR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6a78 static ??__Fseq_IMS_Elle_AdmireSaw1_GR_inst@seq_IMS_Elle_AdmireSaw1_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6ad0 static ??__Fseq_IMS_Elle_AdmireSaw2_GR_inst@seq_IMS_Elle_AdmireSaw2_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6b28 static ??__Fseq_IMS_Elle_Taunt1_GR_inst@seq_IMS_Elle_Taunt1_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6b80 static ??__Fseq_IMS_Elle_Taunt2_GR_inst@seq_IMS_Elle_Taunt2_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6bd8 static ??__Fseq_IMS_Elle_Taunt3_GR_inst@seq_IMS_Elle_Taunt3_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6c30 static ??__Fseq_IMS_Elle_Facegrab_GR_inst@seq_IMS_Elle_Facegrab_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6c88 static ??__Fseq_IMS_Elle_Finisher_GR_inst@seq_IMS_Elle_Finisher_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6ce0 static ??__Fseq_Curt_SawTaunt1_inst@seq_Curt_SawTaunt1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6d38 static ??__Fseq_Curt_SawTaunt2_inst@seq_Curt_SawTaunt2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6d90 static ??__Fseq_Curt_SawTaunt3_inst@seq_Curt_SawTaunt3_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6de8 static ??__Fseq_Curt_SawCounterU_inst@seq_Curt_SawCounterU_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6e40 static ??__Fseq_Curt_SawCounterD_inst@seq_Curt_SawCounterD_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6e98 static ??__Fseq_Curt_SawCounterL_inst@seq_Curt_SawCounterL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6ef0 static ??__Fseq_Curt_SawCounterR_inst@seq_Curt_SawCounterR_namespace@@YAXXZ
