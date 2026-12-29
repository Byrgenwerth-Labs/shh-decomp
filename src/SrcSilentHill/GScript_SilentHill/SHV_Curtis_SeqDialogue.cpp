// SHV_Curtis_SeqDialogue.cpp
#include "SHV_CurtisCharacter.h"
#include "AutoGenCharSeq.h"



short sq_idx_CUR_Gun_Dialogue_Idle;
SCRIPT_SEQUENCE(seq_CUR_Gun_Dialogue_Idle, char_script_Curtis, "CUR_Gun_Dialogue_Idle", sq_idx_CUR_Gun_Dialogue_Idle) // FUNCTION: SHH 0x108fece0 // FUNCTION: SHH360 0x82c92d80

SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_Dialogue_Idle) // FUNCTION: SHH 0x108fed30 // FUNCTION: SHH360 0x82c92de8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("charCurtis & levelM04"));
	m_animName = "cts_revolver_dialog_idle";


SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_Dialogue_Idle) // FUNCTION: SHH 0x108fedc0 // FUNCTION: SHH360 0x82c90140
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Dialogue_Idle, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH 0x108fee40 // FUNCTION: SHH360 0x82c8f9a0
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Dialogue_Idle, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108fee60 // FUNCTION: SHH360 0x82c8f9a8
SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_Dialogue_Idle, char_script_Curtis) // FUNCTION: SHH 0x108fee80 // FUNCTION: SHH360 0x82c8f9b0

SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_Dialogue_Idle) // FUNCTION: SHH360 0x82c91350



short sq_idx_CUR_Gun_Dialogue_To_Examine;
SCRIPT_SEQUENCE(seq_CUR_Gun_Dialogue_To_Examine, char_script_Curtis, "CUR_Gun_Dialogue_To_Examine", sq_idx_CUR_Gun_Dialogue_To_Examine) // FUNCTION: SHH 0x108feeb0 // FUNCTION: SHH360 0x82c913a0

SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_Dialogue_To_Examine) // FUNCTION: SHH 0x108fef00 // FUNCTION: SHH360 0x82c92e58
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charCurtis & levelM04"));
	m_animName = "cts_revolver_dialogtoexamine";


SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_Dialogue_To_Examine) // FUNCTION: SHH 0x108fef80 // FUNCTION: SHH360 0x82c901e8
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Dialogue_To_Examine, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH 0x108ff020 // FUNCTION: SHH360 0x82c8f9b8
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Dialogue_To_Examine, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Examine_Idle, 0, 10, false);) // FUNCTION: SHH 0x108ff040 // FUNCTION: SHH360 0x82c8f9c0


	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Dialogue_To_Examine, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ff070 // FUNCTION: SHH360 0x82c8f9e0
SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_Dialogue_To_Examine, char_script_Curtis) // FUNCTION: SHH 0x108ff090 // FUNCTION: SHH360 0x82c8f9e8

SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_Dialogue_To_Examine) // FUNCTION: SHH360 0x82c91408



short sq_idx_CUR_Gun_Examine_Idle;
SCRIPT_SEQUENCE(seq_CUR_Gun_Examine_Idle, char_script_Curtis, "CUR_Gun_Examine_Idle", sq_idx_CUR_Gun_Examine_Idle) // FUNCTION: SHH 0x108ff0c0 // FUNCTION: SHH360 0x82c91458

SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_Examine_Idle) // FUNCTION: SHH 0x108ff110 // FUNCTION: SHH360 0x82c92ec0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("charCurtis & levelM04"));
	m_animName = "cts_revolver_examine_idle";


SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_Examine_Idle) // FUNCTION: SHH 0x108ff1a0 // FUNCTION: SHH360 0x82c902a8
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Examine_Idle, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH 0x108ff240 // FUNCTION: SHH360 0x82c8f9f0
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Examine_Idle, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M04_Revolver_Curtis"), true, 0, false); c.Item_AttachToOwner("Cigarette");) // FUNCTION: SHH 0x108ff260 // FUNCTION: SHH360 0x82c8f9f8



	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Examine_Idle, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ff2a0 // FUNCTION: SHH360 0x82c8fa58
SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_Examine_Idle, char_script_Curtis) // FUNCTION: SHH 0x108ff2c0 // FUNCTION: SHH360 0x82c8fa60

SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_Examine_Idle) // FUNCTION: SHH360 0x82c914c0



short sq_idx_CUR_Gun_Examine_To_Dialogue;
SCRIPT_SEQUENCE(seq_CUR_Gun_Examine_To_Dialogue, char_script_Curtis, "CUR_Gun_Examine_To_Dialogue", sq_idx_CUR_Gun_Examine_To_Dialogue) // FUNCTION: SHH 0x108ff2f0 // FUNCTION: SHH360 0x82c91510

SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_Examine_To_Dialogue) // FUNCTION: SHH 0x108ff340 // FUNCTION: SHH360 0x82c92f30
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charCurtis & levelM04"));
	m_animName = "cts_revolver_examinetodialog";


SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_Examine_To_Dialogue) // FUNCTION: SHH 0x108ff3c0 // FUNCTION: SHH360 0x82c90368
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Examine_To_Dialogue, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH 0x108ff460 // FUNCTION: SHH360 0x82c8fa68
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Examine_To_Dialogue, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) // FUNCTION: SHH 0x108ff480 // FUNCTION: SHH360 0x82c8fa70


	SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_Examine_To_Dialogue, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108ff4b0 // FUNCTION: SHH360 0x82c8fa90
SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_Examine_To_Dialogue, char_script_Curtis) // FUNCTION: SHH 0x108ff4d0 // FUNCTION: SHH360 0x82c8fa98

SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_Examine_To_Dialogue) // FUNCTION: SHH360 0x82c91578
























short sq_idx_CUR_Gun_A_M_Shrug;
SCRIPT_SEQUENCE(seq_CUR_Gun_A_M_Shrug, char_script_Curtis, "CUR_Gun_A_M_Shrug", sq_idx_CUR_Gun_A_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_A_M_Shrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_agg_medm_shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_A_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_A_M_Shrug, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_A_M_Shrug, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_A_M_Shrug, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_A_M_Shrug) short sq_idx_CUR_Gun_C_M_DblPalmShrugNod; // FUNCTION: SHH 0x108ff500 // FUNCTION: SHH 0x108ff550 // FUNCTION: SHH 0x108ff5e0 // FUNCTION: SHH 0x108ff640 // FUNCTION: SHH 0x108ff660 // FUNCTION: SHH 0x108ff690 // FUNCTION: SHH360 0x82c915c8 // FUNCTION: SHH360 0x82c92f98 // FUNCTION: SHH360 0x82c90428 // FUNCTION: SHH360 0x82c8faa0 // FUNCTION: SHH360 0x82c8faa8 // FUNCTION: SHH360 0x82c8fac8 // FUNCTION: SHH360 0x82c91630
SCRIPT_SEQUENCE(seq_CUR_Gun_C_M_DblPalmShrugNod, char_script_Curtis, "CUR_Gun_C_M_DblPalmShrugNod", sq_idx_CUR_Gun_C_M_DblPalmShrugNod) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_M_DblPalmShrugNod) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_medm_dblpalmshrgnod"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_M_DblPalmShrugNod) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_M_DblPalmShrugNod, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_M_DblPalmShrugNod, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_M_DblPalmShrugNod, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_M_DblPalmShrugNod) short sq_idx_CUR_Gun_C_M_HeadTiltR_Hold; // FUNCTION: SHH 0x108ff6c0 // FUNCTION: SHH 0x108ff710 // FUNCTION: SHH 0x108ff7a0 // FUNCTION: SHH 0x108ff800 // FUNCTION: SHH 0x108ff820 // FUNCTION: SHH 0x108ff850 // FUNCTION: SHH360 0x82c91680 // FUNCTION: SHH360 0x82c93008 // FUNCTION: SHH360 0x82c90498 // FUNCTION: SHH360 0x82c8fad0 // FUNCTION: SHH360 0x82c8fad8 // FUNCTION: SHH360 0x82c8faf8 // FUNCTION: SHH360 0x82c916e8
SCRIPT_SEQUENCE(seq_CUR_Gun_C_M_HeadTiltR_Hold, char_script_Curtis, "CUR_Gun_C_M_HeadTiltR_Hold", sq_idx_CUR_Gun_C_M_HeadTiltR_Hold) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_M_HeadTiltR_Hold) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_medm_hdtiltrhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_M_HeadTiltR_Hold) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_M_HeadTiltR_Hold, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_M_HeadTiltR_Hold, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_M_HeadTiltR_Hold, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_M_HeadTiltR_Hold) short sq_idx_CUR_Gun_C_M_PalmUpDblBeat; // FUNCTION: SHH 0x108ff880 // FUNCTION: SHH 0x108ff8d0 // FUNCTION: SHH 0x108ff960 // FUNCTION: SHH 0x108ff9c0 // FUNCTION: SHH 0x108ff9e0 // FUNCTION: SHH 0x108ffa10 // FUNCTION: SHH360 0x82c91738 // FUNCTION: SHH360 0x82c93078 // FUNCTION: SHH360 0x82c90508 // FUNCTION: SHH360 0x82c8fb00 // FUNCTION: SHH360 0x82c8fb08 // FUNCTION: SHH360 0x82c8fb28 // FUNCTION: SHH360 0x82c917a0
SCRIPT_SEQUENCE(seq_CUR_Gun_C_M_PalmUpDblBeat, char_script_Curtis, "CUR_Gun_C_M_PalmUpDblBeat", sq_idx_CUR_Gun_C_M_PalmUpDblBeat) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_M_PalmUpDblBeat) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_medm_palmupdblbeat"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_M_PalmUpDblBeat) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_M_PalmUpDblBeat, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_M_PalmUpDblBeat, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_M_PalmUpDblBeat, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_M_PalmUpDblBeat) short sq_idx_CUR_Gun_C_S_HeadBobble; // FUNCTION: SHH 0x108ffa40 // FUNCTION: SHH 0x108ffa90 // FUNCTION: SHH 0x108ffb20 // FUNCTION: SHH 0x108ffb80 // FUNCTION: SHH 0x108ffba0 // FUNCTION: SHH 0x108ffbd0 // FUNCTION: SHH360 0x82c917f0 // FUNCTION: SHH360 0x82c930e8 // FUNCTION: SHH360 0x82c90578 // FUNCTION: SHH360 0x82c8fb30 // FUNCTION: SHH360 0x82c8fb38 // FUNCTION: SHH360 0x82c8fb58 // FUNCTION: SHH360 0x82c91858
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadBobble, char_script_Curtis, "CUR_Gun_C_S_HeadBobble", sq_idx_CUR_Gun_C_S_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hdbble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadBobble, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadBobble, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadBobble, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadBobble) short sq_idx_CUR_Gun_C_S_HeadDownShakeShrug; // FUNCTION: SHH 0x108ffc00 // FUNCTION: SHH 0x108ffc50 // FUNCTION: SHH 0x108ffce0 // FUNCTION: SHH 0x108ffd40 // FUNCTION: SHH 0x108ffd60 // FUNCTION: SHH 0x108ffd90 // FUNCTION: SHH360 0x82c918a8 // FUNCTION: SHH360 0x82c93158 // FUNCTION: SHH360 0x82c905e8 // FUNCTION: SHH360 0x82c8fb60 // FUNCTION: SHH360 0x82c8fb68 // FUNCTION: SHH360 0x82c8fb88 // FUNCTION: SHH360 0x82c91910
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadDownShakeShrug, char_script_Curtis, "CUR_Gun_C_S_HeadDownShakeShrug", sq_idx_CUR_Gun_C_S_HeadDownShakeShrug) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadDownShakeShrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hddwnrshkeshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadDownShakeShrug) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadDownShakeShrug, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadDownShakeShrug, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadDownShakeShrug, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadDownShakeShrug) short sq_idx_CUR_Gun_C_S_HeadNodBobble; // FUNCTION: SHH 0x108ffdc0 // FUNCTION: SHH 0x108ffe10 // FUNCTION: SHH 0x108ffea0 // FUNCTION: SHH 0x108fff00 // FUNCTION: SHH 0x108fff20 // FUNCTION: SHH 0x108fff50 // FUNCTION: SHH360 0x82c91960 // FUNCTION: SHH360 0x82c931c8 // FUNCTION: SHH360 0x82c90658 // FUNCTION: SHH360 0x82c8fb90 // FUNCTION: SHH360 0x82c8fb98 // FUNCTION: SHH360 0x82c8fbb8 // FUNCTION: SHH360 0x82c919c8
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadNodBobble, char_script_Curtis, "CUR_Gun_C_S_HeadNodBobble", sq_idx_CUR_Gun_C_S_HeadNodBobble) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadNodBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hdnodbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadNodBobble) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodBobble, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodBobble, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadNodBobble, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadNodBobble) short sq_idx_CUR_Gun_C_S_HeadShake; // FUNCTION: SHH 0x108fff80 // FUNCTION: SHH 0x108fffd0 // FUNCTION: SHH 0x10900060 // FUNCTION: SHH 0x109000c0 // FUNCTION: SHH 0x109000e0 // FUNCTION: SHH 0x10900110 // FUNCTION: SHH360 0x82c91a18 // FUNCTION: SHH360 0x82c93238 // FUNCTION: SHH360 0x82c906c8 // FUNCTION: SHH360 0x82c8fbc0 // FUNCTION: SHH360 0x82c8fbc8 // FUNCTION: SHH360 0x82c8fbe8 // FUNCTION: SHH360 0x82c91a80
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadShake, char_script_Curtis, "CUR_Gun_C_S_HeadShake", sq_idx_CUR_Gun_C_S_HeadShake) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadShake, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadShake, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadShake, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadShake) short sq_idx_CUR_Gun_C_S_HeadTiltBobble; // FUNCTION: SHH 0x10900140 // FUNCTION: SHH 0x10900190 // FUNCTION: SHH 0x10900220 // FUNCTION: SHH 0x10900280 // FUNCTION: SHH 0x109002a0 // FUNCTION: SHH 0x109002d0 // FUNCTION: SHH360 0x82c91ad0 // FUNCTION: SHH360 0x82c932a8 // FUNCTION: SHH360 0x82c90738 // FUNCTION: SHH360 0x82c8fbf0 // FUNCTION: SHH360 0x82c8fbf8 // FUNCTION: SHH360 0x82c8fc18 // FUNCTION: SHH360 0x82c91b38
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadTiltBobble, char_script_Curtis, "CUR_Gun_C_S_HeadTiltBobble", sq_idx_CUR_Gun_C_S_HeadTiltBobble) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadTiltBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hdtiltbble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadTiltBobble) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadTiltBobble, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadTiltBobble, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadTiltBobble, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadTiltBobble) short sq_idx_CUR_Gun_C_S_HeadTiltBobbleVar; // FUNCTION: SHH 0x10900300 // FUNCTION: SHH 0x10900350 // FUNCTION: SHH 0x109003e0 // FUNCTION: SHH 0x10900440 // FUNCTION: SHH 0x10900460 // FUNCTION: SHH 0x10900490 // FUNCTION: SHH360 0x82c91b88 // FUNCTION: SHH360 0x82c93318 // FUNCTION: SHH360 0x82c907a8 // FUNCTION: SHH360 0x82c8fc20 // FUNCTION: SHH360 0x82c8fc28 // FUNCTION: SHH360 0x82c8fc48 // FUNCTION: SHH360 0x82c91bf0
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadTiltBobbleVar, char_script_Curtis, "CUR_Gun_C_S_HeadTiltBobbleVar", sq_idx_CUR_Gun_C_S_HeadTiltBobbleVar) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadTiltBobbleVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hdtiltbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadTiltBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadTiltBobbleVar, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadTiltBobbleVar, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadTiltBobbleVar, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadTiltBobbleVar) short sq_idx_CUR_Gun_C_S_HeadTiltHold; // FUNCTION: SHH 0x109004c0 // FUNCTION: SHH 0x10900510 // FUNCTION: SHH 0x109005a0 // FUNCTION: SHH 0x10900600 // FUNCTION: SHH 0x10900620 // FUNCTION: SHH 0x10900650 // FUNCTION: SHH360 0x82c91c40 // FUNCTION: SHH360 0x82c93388 // FUNCTION: SHH360 0x82c90818 // FUNCTION: SHH360 0x82c8fc50 // FUNCTION: SHH360 0x82c8fc58 // FUNCTION: SHH360 0x82c8fc78 // FUNCTION: SHH360 0x82c91ca8
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadTiltHold, char_script_Curtis, "CUR_Gun_C_S_HeadTiltHold", sq_idx_CUR_Gun_C_S_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadTiltHold) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_hdtilthld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadTiltHold, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadTiltHold, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadTiltHold, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadTiltHold) short sq_idx_CUR_Gun_C_S_LookL_HeadShake; // FUNCTION: SHH 0x10900680 // FUNCTION: SHH 0x109006d0 // FUNCTION: SHH 0x10900760 // FUNCTION: SHH 0x109007c0 // FUNCTION: SHH 0x109007e0 // FUNCTION: SHH 0x10900810 // FUNCTION: SHH360 0x82c91cf8 // FUNCTION: SHH360 0x82c933f8 // FUNCTION: SHH360 0x82c90888 // FUNCTION: SHH360 0x82c8fc80 // FUNCTION: SHH360 0x82c8fc88 // FUNCTION: SHH360 0x82c8fca8 // FUNCTION: SHH360 0x82c91d60
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_LookL_HeadShake, char_script_Curtis, "CUR_Gun_C_S_LookL_HeadShake", sq_idx_CUR_Gun_C_S_LookL_HeadShake) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_LookL_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_lklhdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_LookL_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_LookL_HeadShake, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_LookL_HeadShake, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_LookL_HeadShake, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_LookL_HeadShake) short sq_idx_CUR_Gun_C_S_PalmOut; // FUNCTION: SHH 0x10900840 // FUNCTION: SHH 0x10900890 // FUNCTION: SHH 0x10900920 // FUNCTION: SHH 0x10900980 // FUNCTION: SHH 0x109009a0 // FUNCTION: SHH 0x109009d0 // FUNCTION: SHH360 0x82c91db0 // FUNCTION: SHH360 0x82c93468 // FUNCTION: SHH360 0x82c908f8 // FUNCTION: SHH360 0x82c8fcb0 // FUNCTION: SHH360 0x82c8fcb8 // FUNCTION: SHH360 0x82c8fcd8 // FUNCTION: SHH360 0x82c91e18
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_PalmOut, char_script_Curtis, "CUR_Gun_C_S_PalmOut", sq_idx_CUR_Gun_C_S_PalmOut) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_PalmOut) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_palmout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_PalmOut) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmOut, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmOut, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_PalmOut, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_PalmOut) short sq_idx_CUR_Gun_C_S_PalmsOut; // FUNCTION: SHH 0x10900a00 // FUNCTION: SHH 0x10900a50 // FUNCTION: SHH 0x10900ae0 // FUNCTION: SHH 0x10900b40 // FUNCTION: SHH 0x10900b60 // FUNCTION: SHH 0x10900b90 // FUNCTION: SHH360 0x82c91e68 // FUNCTION: SHH360 0x82c934d8 // FUNCTION: SHH360 0x82c90968 // FUNCTION: SHH360 0x82c8fce0 // FUNCTION: SHH360 0x82c8fce8 // FUNCTION: SHH360 0x82c8fd08 // FUNCTION: SHH360 0x82c91ed0
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_PalmsOut, char_script_Curtis, "CUR_Gun_C_S_PalmsOut", sq_idx_CUR_Gun_C_S_PalmsOut) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_PalmsOut) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_palmsout"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_PalmsOut) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmsOut, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmsOut, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_PalmsOut, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_PalmsOut) short sq_idx_CUR_Gun_C_S_PalmsOutLeanBack; // FUNCTION: SHH 0x10900bc0 // FUNCTION: SHH 0x10900c10 // FUNCTION: SHH 0x10900ca0 // FUNCTION: SHH 0x10900d00 // FUNCTION: SHH 0x10900d20 // FUNCTION: SHH 0x10900d50 // FUNCTION: SHH360 0x82c91f20 // FUNCTION: SHH360 0x82c93548 // FUNCTION: SHH360 0x82c909d8 // FUNCTION: SHH360 0x82c8fd10 // FUNCTION: SHH360 0x82c8fd18 // FUNCTION: SHH360 0x82c8fd38 // FUNCTION: SHH360 0x82c91f88
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_PalmsOutLeanBack, char_script_Curtis, "CUR_Gun_C_S_PalmsOutLeanBack", sq_idx_CUR_Gun_C_S_PalmsOutLeanBack) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_PalmsOutLeanBack) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_palmsoutlnbckhld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_PalmsOutLeanBack) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmsOutLeanBack, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmsOutLeanBack, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_PalmsOutLeanBack, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_PalmsOutLeanBack) short sq_idx_CUR_Gun_C_S_PalmsShrug; // FUNCTION: SHH 0x10900d80 // FUNCTION: SHH 0x10900dd0 // FUNCTION: SHH 0x10900e60 // FUNCTION: SHH 0x10900ec0 // FUNCTION: SHH 0x10900ee0 // FUNCTION: SHH 0x10900f10 // FUNCTION: SHH360 0x82c91fd8 // FUNCTION: SHH360 0x82c935b8 // FUNCTION: SHH360 0x82c90a48 // FUNCTION: SHH360 0x82c8fd40 // FUNCTION: SHH360 0x82c8fd48 // FUNCTION: SHH360 0x82c8fd68 // FUNCTION: SHH360 0x82c92040
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_PalmsShrug, char_script_Curtis, "CUR_Gun_C_S_PalmsShrug", sq_idx_CUR_Gun_C_S_PalmsShrug) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_PalmsShrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_palmsshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_PalmsShrug) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmsShrug, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_PalmsShrug, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_PalmsShrug, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_PalmsShrug) short sq_idx_CUR_Gun_C_S_HeadNodDownUp; // FUNCTION: SHH 0x10900f40 // FUNCTION: SHH 0x10900f90 // FUNCTION: SHH 0x10901020 // FUNCTION: SHH 0x10901080 // FUNCTION: SHH 0x109010a0 // FUNCTION: SHH 0x109010d0 // FUNCTION: SHH360 0x82c92090 // FUNCTION: SHH360 0x82c93628 // FUNCTION: SHH360 0x82c90ab8 // FUNCTION: SHH360 0x82c8fd70 // FUNCTION: SHH360 0x82c8fd78 // FUNCTION: SHH360 0x82c8fd98 // FUNCTION: SHH360 0x82c920f8
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadNodDownUp, char_script_Curtis, "CUR_Gun_C_S_HeadNodDownUp", sq_idx_CUR_Gun_C_S_HeadNodDownUp) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadNodDownUp) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_singhdnoddownup"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadNodDownUp) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodDownUp, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodDownUp, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadNodDownUp, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadNodDownUp) short sq_idx_CUR_Gun_C_S_HeadNodDownUpVar; // FUNCTION: SHH 0x10901100 // FUNCTION: SHH 0x10901150 // FUNCTION: SHH 0x109011e0 // FUNCTION: SHH 0x10901240 // FUNCTION: SHH 0x10901260 // FUNCTION: SHH 0x10901290 // FUNCTION: SHH360 0x82c92148 // FUNCTION: SHH360 0x82c93698 // FUNCTION: SHH360 0x82c90b28 // FUNCTION: SHH360 0x82c8fda0 // FUNCTION: SHH360 0x82c8fda8 // FUNCTION: SHH360 0x82c8fdc8 // FUNCTION: SHH360 0x82c921b0
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadNodDownUpVar, char_script_Curtis, "CUR_Gun_C_S_HeadNodDownUpVar", sq_idx_CUR_Gun_C_S_HeadNodDownUpVar) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadNodDownUpVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_singhdnoddwnup1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadNodDownUpVar) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodDownUpVar, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodDownUpVar, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadNodDownUpVar, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadNodDownUpVar) short sq_idx_CUR_Gun_C_S_HeadNodUpDown; // FUNCTION: SHH 0x109012c0 // FUNCTION: SHH 0x10901310 // FUNCTION: SHH 0x109013a0 // FUNCTION: SHH 0x10901400 // FUNCTION: SHH 0x10901420 // FUNCTION: SHH 0x10901450 // FUNCTION: SHH360 0x82c92200 // FUNCTION: SHH360 0x82c93708 // FUNCTION: SHH360 0x82c90b98 // FUNCTION: SHH360 0x82c8fdd0 // FUNCTION: SHH360 0x82c8fdd8 // FUNCTION: SHH360 0x82c8fdf8 // FUNCTION: SHH360 0x82c92268
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_HeadNodUpDown, char_script_Curtis, "CUR_Gun_C_S_HeadNodUpDown", sq_idx_CUR_Gun_C_S_HeadNodUpDown) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_HeadNodUpDown) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_singhdnodupdwn"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_HeadNodUpDown) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodUpDown, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_HeadNodUpDown, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_HeadNodUpDown, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_HeadNodUpDown) short sq_idx_CUR_Gun_C_S_SlightBodySway; // FUNCTION: SHH 0x10901480 // FUNCTION: SHH 0x109014d0 // FUNCTION: SHH 0x10901560 // FUNCTION: SHH 0x109015c0 // FUNCTION: SHH 0x109015e0 // FUNCTION: SHH 0x10901610 // FUNCTION: SHH360 0x82c922b8 // FUNCTION: SHH360 0x82c93778 // FUNCTION: SHH360 0x82c90c08 // FUNCTION: SHH360 0x82c8fe00 // FUNCTION: SHH360 0x82c8fe08 // FUNCTION: SHH360 0x82c8fe28 // FUNCTION: SHH360 0x82c92320
SCRIPT_SEQUENCE(seq_CUR_Gun_C_S_SlightBodySway, char_script_Curtis, "CUR_Gun_C_S_SlightBodySway", sq_idx_CUR_Gun_C_S_SlightBodySway) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_C_S_SlightBodySway) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_cas_subt_slightbodysway"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_C_S_SlightBodySway) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_SlightBodySway, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_C_S_SlightBodySway, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_C_S_SlightBodySway, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_C_S_SlightBodySway) short sq_idx_CUR_Gun_B_M_ArmsShrugHeadBob; // FUNCTION: SHH 0x10901640 // FUNCTION: SHH 0x10901690 // FUNCTION: SHH 0x10901720 // FUNCTION: SHH 0x10901780 // FUNCTION: SHH 0x109017a0 // FUNCTION: SHH 0x109017d0 // FUNCTION: SHH360 0x82c92370 // FUNCTION: SHH360 0x82c937e8 // FUNCTION: SHH360 0x82c90c78 // FUNCTION: SHH360 0x82c8fe30 // FUNCTION: SHH360 0x82c8fe38 // FUNCTION: SHH360 0x82c8fe58 // FUNCTION: SHH360 0x82c923d8
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_ArmsShrugHeadBob, char_script_Curtis, "CUR_Gun_B_M_ArmsShrugHeadBob", sq_idx_CUR_Gun_B_M_ArmsShrugHeadBob) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_ArmsShrugHeadBob) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_armsshrghdbble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_ArmsShrugHeadBob) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_ArmsShrugHeadBob, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_ArmsShrugHeadBob, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_ArmsShrugHeadBob, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_ArmsShrugHeadBob) short sq_idx_CUR_Gun_B_M_HeadShakeHandsUp; // FUNCTION: SHH 0x10901800 // FUNCTION: SHH 0x10901850 // FUNCTION: SHH 0x109018e0 // FUNCTION: SHH 0x10901940 // FUNCTION: SHH 0x10901960 // FUNCTION: SHH 0x10901990 // FUNCTION: SHH360 0x82c92428 // FUNCTION: SHH360 0x82c93858 // FUNCTION: SHH360 0x82c90ce8 // FUNCTION: SHH360 0x82c8fe60 // FUNCTION: SHH360 0x82c8fe68 // FUNCTION: SHH360 0x82c8fe88 // FUNCTION: SHH360 0x82c92490
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_HeadShakeHandsUp, char_script_Curtis, "CUR_Gun_B_M_HeadShakeHandsUp", sq_idx_CUR_Gun_B_M_HeadShakeHandsUp) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_HeadShakeHandsUp) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_hdshkehndsupbeat"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_HeadShakeHandsUp) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_HeadShakeHandsUp, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_HeadShakeHandsUp, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_HeadShakeHandsUp, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_HeadShakeHandsUp) short sq_idx_CUR_Gun_B_M_HeadShakePalmsUp; // FUNCTION: SHH 0x109019c0 // FUNCTION: SHH 0x10901a10 // FUNCTION: SHH 0x10901aa0 // FUNCTION: SHH 0x10901b00 // FUNCTION: SHH 0x10901b20 // FUNCTION: SHH 0x10901b50 // FUNCTION: SHH360 0x82c924e0 // FUNCTION: SHH360 0x82c938c8 // FUNCTION: SHH360 0x82c90d58 // FUNCTION: SHH360 0x82c8fe90 // FUNCTION: SHH360 0x82c8fe98 // FUNCTION: SHH360 0x82c8feb8 // FUNCTION: SHH360 0x82c92548
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_HeadShakePalmsUp, char_script_Curtis, "CUR_Gun_B_M_HeadShakePalmsUp", sq_idx_CUR_Gun_B_M_HeadShakePalmsUp) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_HeadShakePalmsUp) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_hdshkepalmsupbeat"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_HeadShakePalmsUp) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_HeadShakePalmsUp, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_HeadShakePalmsUp, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_HeadShakePalmsUp, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_HeadShakePalmsUp) short sq_idx_CUR_Gun_B_M_LookAround; // FUNCTION: SHH 0x10901b80 // FUNCTION: SHH 0x10901bd0 // FUNCTION: SHH 0x10901c60 // FUNCTION: SHH 0x10901cc0 // FUNCTION: SHH 0x10901ce0 // FUNCTION: SHH 0x10901d10 // FUNCTION: SHH360 0x82c92598 // FUNCTION: SHH360 0x82c93938 // FUNCTION: SHH360 0x82c90dc8 // FUNCTION: SHH360 0x82c8fec0 // FUNCTION: SHH360 0x82c8fec8 // FUNCTION: SHH360 0x82c8fee8 // FUNCTION: SHH360 0x82c92600
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_LookAround, char_script_Curtis, "CUR_Gun_B_M_LookAround", sq_idx_CUR_Gun_B_M_LookAround) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_LookAround) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_lkarnd"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_LookAround) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_LookAround, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_LookAround, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_LookAround, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_LookAround) short sq_idx_CUR_Gun_B_M_LookAroundShrug; // FUNCTION: SHH 0x10901d40 // FUNCTION: SHH 0x10901d90 // FUNCTION: SHH 0x10901e20 // FUNCTION: SHH 0x10901e80 // FUNCTION: SHH 0x10901ea0 // FUNCTION: SHH 0x10901ed0 // FUNCTION: SHH360 0x82c92650 // FUNCTION: SHH360 0x82c939a8 // FUNCTION: SHH360 0x82c90e38 // FUNCTION: SHH360 0x82c8fef0 // FUNCTION: SHH360 0x82c8fef8 // FUNCTION: SHH360 0x82c8ff18 // FUNCTION: SHH360 0x82c926b8
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_LookAroundShrug, char_script_Curtis, "CUR_Gun_B_M_LookAroundShrug", sq_idx_CUR_Gun_B_M_LookAroundShrug) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_LookAroundShrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_lkarndshrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_LookAroundShrug) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_LookAroundShrug, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_LookAroundShrug, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_LookAroundShrug, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_LookAroundShrug) short sq_idx_CUR_Gun_B_M_ShoulderShrugShake; // FUNCTION: SHH 0x10901f00 // FUNCTION: SHH 0x10901f50 // FUNCTION: SHH 0x10901fe0 // FUNCTION: SHH 0x10902040 // FUNCTION: SHH 0x10902060 // FUNCTION: SHH 0x10902090 // FUNCTION: SHH360 0x82c92708 // FUNCTION: SHH360 0x82c93a18 // FUNCTION: SHH360 0x82c90ea8 // FUNCTION: SHH360 0x82c8ff20 // FUNCTION: SHH360 0x82c8ff28 // FUNCTION: SHH360 0x82c8ff48 // FUNCTION: SHH360 0x82c92770
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_ShoulderShrugShake, char_script_Curtis, "CUR_Gun_B_M_ShoulderShrugShake", sq_idx_CUR_Gun_B_M_ShoulderShrugShake) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_ShoulderShrugShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_shldrshrghdshke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_ShoulderShrugShake) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_ShoulderShrugShake, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_ShoulderShrugShake, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_ShoulderShrugShake, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_ShoulderShrugShake) short sq_idx_CUR_Gun_B_M_Shrug; // FUNCTION: SHH 0x109020c0 // FUNCTION: SHH 0x10902110 // FUNCTION: SHH 0x109021a0 // FUNCTION: SHH 0x10902200 // FUNCTION: SHH 0x10902220 // FUNCTION: SHH 0x10902250 // FUNCTION: SHH360 0x82c927c0 // FUNCTION: SHH360 0x82c93a88 // FUNCTION: SHH360 0x82c90f18 // FUNCTION: SHH360 0x82c8ff50 // FUNCTION: SHH360 0x82c8ff58 // FUNCTION: SHH360 0x82c8ff78 // FUNCTION: SHH360 0x82c92828
SCRIPT_SEQUENCE(seq_CUR_Gun_B_M_Shrug, char_script_Curtis, "CUR_Gun_B_M_Shrug", sq_idx_CUR_Gun_B_M_Shrug) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_M_Shrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_medm_shrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_M_Shrug) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_Shrug, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_M_Shrug, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_M_Shrug, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_M_Shrug) short sq_idx_CUR_Gun_B_S_LeanBack; // FUNCTION: SHH 0x10902280 // FUNCTION: SHH 0x109022d0 // FUNCTION: SHH 0x10902360 // FUNCTION: SHH 0x109023c0 // FUNCTION: SHH 0x109023e0 // FUNCTION: SHH 0x10902410 // FUNCTION: SHH360 0x82c92878 // FUNCTION: SHH360 0x82c93af8 // FUNCTION: SHH360 0x82c90f88 // FUNCTION: SHH360 0x82c8ff80 // FUNCTION: SHH360 0x82c8ff88 // FUNCTION: SHH360 0x82c8ffa8 // FUNCTION: SHH360 0x82c928e0
SCRIPT_SEQUENCE(seq_CUR_Gun_B_S_LeanBack, char_script_Curtis, "CUR_Gun_B_S_LeanBack", sq_idx_CUR_Gun_B_S_LeanBack) SCRIPT_SEQUENCE_INIT(seq_CUR_Gun_B_S_LeanBack) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charCurtis & levelM04")); m_animName = "cts_reg_subt_leanbck"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_CUR_Gun_B_S_LeanBack) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_S_LeanBack, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Gun_B_S_LeanBack, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Gun_Dialogue_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Gun_B_S_LeanBack, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Gun_B_S_LeanBack) // FUNCTION: SHH 0x10902440 // FUNCTION: SHH 0x10902490 // FUNCTION: SHH 0x10902520 // FUNCTION: SHH 0x10902580 // FUNCTION: SHH 0x109025a0 // FUNCTION: SHH 0x109025d0 // FUNCTION: SHH360 0x82c92930 // FUNCTION: SHH360 0x82c93b68 // FUNCTION: SHH360 0x82c90ff8 // FUNCTION: SHH360 0x82c8ffb0 // FUNCTION: SHH360 0x82c8ffb8 // FUNCTION: SHH360 0x82c8ffd8 // FUNCTION: SHH360 0x82c92998





short sq_idx_CUR_Clock_Examine_Idle;
SCRIPT_SEQUENCE(seq_CUR_Clock_Examine_Idle, char_script_Curtis, "CUR_Clock_Examine_Idle", sq_idx_CUR_Clock_Examine_Idle) // FUNCTION: SHH 0x10902600 // FUNCTION: SHH360 0x82c929e8

SCRIPT_SEQUENCE_INIT(seq_CUR_Clock_Examine_Idle) // FUNCTION: SHH 0x10902650 // FUNCTION: SHH360 0x82c93bd8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "cts_clock_examine1";
	m_ScriptBinds.Add(TString("charCurtis & levelM04"));

SCRIPT_SEQUENCE_EVENTS(seq_CUR_Clock_Examine_Idle) // FUNCTION: SHH 0x109026d0 // FUNCTION: SHH360 0x82c91068
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH 0x10902790 // FUNCTION: SHH360 0x82c8ffe0
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EquipID(c.Weapon_GetID("M04_Clock"), true, 0, false); c.Item_AttachToOwner("Cigarette");) // FUNCTION: SHH 0x109027b0 // FUNCTION: SHH360 0x82c8ffe8



	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Clock_Examine_Idle2, 0, 10, false);) // FUNCTION: SHH 0x109027f0 // FUNCTION: SHH360 0x82c90048


	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10902820 // FUNCTION: SHH360 0x82c90068
SCRIPT_SEQUENCE_TICK(seq_CUR_Clock_Examine_Idle, char_script_Curtis) // FUNCTION: SHH 0x10902840 // FUNCTION: SHH360 0x82c90070

SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Clock_Examine_Idle) // FUNCTION: SHH360 0x82c92a50



short sq_idx_CUR_Clock_Examine_Idle2;
SCRIPT_SEQUENCE(seq_CUR_Clock_Examine_Idle2, char_script_Curtis, "CUR_Clock_Examine_Idle2", sq_idx_CUR_Clock_Examine_Idle2) // FUNCTION: SHH 0x10902870 // FUNCTION: SHH360 0x82c92aa0

SCRIPT_SEQUENCE_INIT(seq_CUR_Clock_Examine_Idle2) // FUNCTION: SHH 0x109028c0 // FUNCTION: SHH360 0x82c93c40
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "cts_clock_examine2";
	m_ScriptBinds.Add(TString("charCurtis & levelM04"));

SCRIPT_SEQUENCE_EVENTS(seq_CUR_Clock_Examine_Idle2) // FUNCTION: SHH 0x10902940 // FUNCTION: SHH360 0x82c91140
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle2, char_script_Curtis, TDummyCondition condition, ) // FUNCTION: SHH 0x109029e0 // FUNCTION: SHH360 0x82c90078
	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle2, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Clock_Examine_Idle, 0, 10, false);) // FUNCTION: SHH 0x10902a00 // FUNCTION: SHH360 0x82c90080


	SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Examine_Idle2, char_script_Curtis, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10902a30 // FUNCTION: SHH360 0x82c900a0
SCRIPT_SEQUENCE_TICK(seq_CUR_Clock_Examine_Idle2, char_script_Curtis) // FUNCTION: SHH 0x10902a50 // FUNCTION: SHH360 0x82c900a8

SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Clock_Examine_Idle2) // FUNCTION: SHH360 0x82c92b08
























short sq_idx_CUR_Clock_Listen;
SCRIPT_SEQUENCE(seq_CUR_Clock_Listen, char_script_Curtis, "CUR_Clock_Listen", sq_idx_CUR_Clock_Listen) SCRIPT_SEQUENCE_INIT(seq_CUR_Clock_Listen) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "cts_clock_listen"; m_speed = 1.0f; m_ScriptBinds.Add(TString("charCurtis & levelM04")); SCRIPT_SEQUENCE_EVENTS(seq_CUR_Clock_Listen) SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Listen, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Listen, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Clock_Examine_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Clock_Listen, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Clock_Listen) short sq_idx_CUR_Clock_Ponder; // FUNCTION: SHH 0x10902a80 // FUNCTION: SHH 0x10902ad0 // FUNCTION: SHH 0x10902b60 // FUNCTION: SHH 0x10902bc0 // FUNCTION: SHH 0x10902be0 // FUNCTION: SHH 0x10902c10 // FUNCTION: SHH360 0x82c92b58 // FUNCTION: SHH360 0x82c93ca8 // FUNCTION: SHH360 0x82c91200 // FUNCTION: SHH360 0x82c900b0 // FUNCTION: SHH360 0x82c900b8 // FUNCTION: SHH360 0x82c900d8 // FUNCTION: SHH360 0x82c92bc0
SCRIPT_SEQUENCE(seq_CUR_Clock_Ponder, char_script_Curtis, "CUR_Clock_Ponder", sq_idx_CUR_Clock_Ponder) SCRIPT_SEQUENCE_INIT(seq_CUR_Clock_Ponder) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "cts_clock_ponder"; m_speed = 1.0f; m_ScriptBinds.Add(TString("charCurtis & levelM04")); SCRIPT_SEQUENCE_EVENTS(seq_CUR_Clock_Ponder) SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Ponder, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Ponder, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Clock_Examine_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Clock_Ponder, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Clock_Ponder) short sq_idx_CUR_Clock_Tinker; // FUNCTION: SHH 0x10902c40 // FUNCTION: SHH 0x10902c90 // FUNCTION: SHH 0x10902d20 // FUNCTION: SHH 0x10902d80 // FUNCTION: SHH 0x10902da0 // FUNCTION: SHH 0x10902dd0 // FUNCTION: SHH360 0x82c92c10 // FUNCTION: SHH360 0x82c93d18 // FUNCTION: SHH360 0x82c91270 // FUNCTION: SHH360 0x82c900e0 // FUNCTION: SHH360 0x82c900e8 // FUNCTION: SHH360 0x82c90108 // FUNCTION: SHH360 0x82c92c78
SCRIPT_SEQUENCE(seq_CUR_Clock_Tinker, char_script_Curtis, "CUR_Clock_Tinker", sq_idx_CUR_Clock_Tinker) SCRIPT_SEQUENCE_INIT(seq_CUR_Clock_Tinker) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "cts_clock_tinker"; m_speed = 1.0f; m_ScriptBinds.Add(TString("charCurtis & levelM04")); SCRIPT_SEQUENCE_EVENTS(seq_CUR_Clock_Tinker) SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Tinker, char_script_Curtis, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_CUR_Clock_Tinker, char_script_Curtis, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_CUR_Clock_Examine_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_CUR_Clock_Tinker, char_script_Curtis) SCRIPT_SEQUENCE_INSTANCE(seq_CUR_Clock_Tinker) // FUNCTION: SHH 0x10902e00 // FUNCTION: SHH 0x10902e50 // FUNCTION: SHH 0x10902ee0 // FUNCTION: SHH 0x10902f40 // FUNCTION: SHH 0x10902f60 // FUNCTION: SHH 0x10902f90 // FUNCTION: SHH360 0x82c92cc8 // FUNCTION: SHH360 0x82c93d88 // FUNCTION: SHH360 0x82c912e0 // FUNCTION: SHH360 0x82c90110 // FUNCTION: SHH360 0x82c90118 // FUNCTION: SHH360 0x82c90138 // FUNCTION: SHH360 0x82c92d30

// FUNCTION: SHH360 0x831a54e0 static ??__Eseq_CUR_Gun_Dialogue_Idle_inst@seq_CUR_Gun_Dialogue_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5558 static ??__Eseq_CUR_Gun_Dialogue_To_Examine_inst@seq_CUR_Gun_Dialogue_To_Examine_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a55d0 static ??__Eseq_CUR_Gun_Examine_Idle_inst@seq_CUR_Gun_Examine_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5648 static ??__Eseq_CUR_Gun_Examine_To_Dialogue_inst@seq_CUR_Gun_Examine_To_Dialogue_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a56c0 static ??__Eseq_CUR_Gun_A_M_Shrug_inst@seq_CUR_Gun_A_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5738 static ??__Eseq_CUR_Gun_C_M_DblPalmShrugNod_inst@seq_CUR_Gun_C_M_DblPalmShrugNod_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a57b0 static ??__Eseq_CUR_Gun_C_M_HeadTiltR_Hold_inst@seq_CUR_Gun_C_M_HeadTiltR_Hold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5828 static ??__Eseq_CUR_Gun_C_M_PalmUpDblBeat_inst@seq_CUR_Gun_C_M_PalmUpDblBeat_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a58a0 static ??__Eseq_CUR_Gun_C_S_HeadBobble_inst@seq_CUR_Gun_C_S_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5918 static ??__Eseq_CUR_Gun_C_S_HeadDownShakeShrug_inst@seq_CUR_Gun_C_S_HeadDownShakeShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5990 static ??__Eseq_CUR_Gun_C_S_HeadNodBobble_inst@seq_CUR_Gun_C_S_HeadNodBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5a08 static ??__Eseq_CUR_Gun_C_S_HeadShake_inst@seq_CUR_Gun_C_S_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5a80 static ??__Eseq_CUR_Gun_C_S_HeadTiltBobble_inst@seq_CUR_Gun_C_S_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5af8 static ??__Eseq_CUR_Gun_C_S_HeadTiltBobbleVar_inst@seq_CUR_Gun_C_S_HeadTiltBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5b70 static ??__Eseq_CUR_Gun_C_S_HeadTiltHold_inst@seq_CUR_Gun_C_S_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5be8 static ??__Eseq_CUR_Gun_C_S_LookL_HeadShake_inst@seq_CUR_Gun_C_S_LookL_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5c60 static ??__Eseq_CUR_Gun_C_S_PalmOut_inst@seq_CUR_Gun_C_S_PalmOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5cd8 static ??__Eseq_CUR_Gun_C_S_PalmsOut_inst@seq_CUR_Gun_C_S_PalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5d50 static ??__Eseq_CUR_Gun_C_S_PalmsOutLeanBack_inst@seq_CUR_Gun_C_S_PalmsOutLeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5dc8 static ??__Eseq_CUR_Gun_C_S_PalmsShrug_inst@seq_CUR_Gun_C_S_PalmsShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5e40 static ??__Eseq_CUR_Gun_C_S_HeadNodDownUp_inst@seq_CUR_Gun_C_S_HeadNodDownUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5eb8 static ??__Eseq_CUR_Gun_C_S_HeadNodDownUpVar_inst@seq_CUR_Gun_C_S_HeadNodDownUpVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5f30 static ??__Eseq_CUR_Gun_C_S_HeadNodUpDown_inst@seq_CUR_Gun_C_S_HeadNodUpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5fa8 static ??__Eseq_CUR_Gun_C_S_SlightBodySway_inst@seq_CUR_Gun_C_S_SlightBodySway_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6020 static ??__Eseq_CUR_Gun_B_M_ArmsShrugHeadBob_inst@seq_CUR_Gun_B_M_ArmsShrugHeadBob_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6098 static ??__Eseq_CUR_Gun_B_M_HeadShakeHandsUp_inst@seq_CUR_Gun_B_M_HeadShakeHandsUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6110 static ??__Eseq_CUR_Gun_B_M_HeadShakePalmsUp_inst@seq_CUR_Gun_B_M_HeadShakePalmsUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6188 static ??__Eseq_CUR_Gun_B_M_LookAround_inst@seq_CUR_Gun_B_M_LookAround_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6200 static ??__Eseq_CUR_Gun_B_M_LookAroundShrug_inst@seq_CUR_Gun_B_M_LookAroundShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6278 static ??__Eseq_CUR_Gun_B_M_ShoulderShrugShake_inst@seq_CUR_Gun_B_M_ShoulderShrugShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a62f0 static ??__Eseq_CUR_Gun_B_M_Shrug_inst@seq_CUR_Gun_B_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6368 static ??__Eseq_CUR_Gun_B_S_LeanBack_inst@seq_CUR_Gun_B_S_LeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a63e0 static ??__Eseq_CUR_Clock_Examine_Idle_inst@seq_CUR_Clock_Examine_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6458 static ??__Eseq_CUR_Clock_Examine_Idle2_inst@seq_CUR_Clock_Examine_Idle2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a64d0 static ??__Eseq_CUR_Clock_Listen_inst@seq_CUR_Clock_Listen_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a6548 static ??__Eseq_CUR_Clock_Ponder_inst@seq_CUR_Clock_Ponder_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a65c0 static ??__Eseq_CUR_Clock_Tinker_inst@seq_CUR_Clock_Tinker_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5dc0 static ??__Fseq_CUR_Gun_Dialogue_Idle_inst@seq_CUR_Gun_Dialogue_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5e18 static ??__Fseq_CUR_Gun_Dialogue_To_Examine_inst@seq_CUR_Gun_Dialogue_To_Examine_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5e70 static ??__Fseq_CUR_Gun_Examine_Idle_inst@seq_CUR_Gun_Examine_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5ec8 static ??__Fseq_CUR_Gun_Examine_To_Dialogue_inst@seq_CUR_Gun_Examine_To_Dialogue_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5f20 static ??__Fseq_CUR_Gun_A_M_Shrug_inst@seq_CUR_Gun_A_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5f78 static ??__Fseq_CUR_Gun_C_M_DblPalmShrugNod_inst@seq_CUR_Gun_C_M_DblPalmShrugNod_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5fd0 static ??__Fseq_CUR_Gun_C_M_HeadTiltR_Hold_inst@seq_CUR_Gun_C_M_HeadTiltR_Hold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6028 static ??__Fseq_CUR_Gun_C_M_PalmUpDblBeat_inst@seq_CUR_Gun_C_M_PalmUpDblBeat_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6080 static ??__Fseq_CUR_Gun_C_S_HeadBobble_inst@seq_CUR_Gun_C_S_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e60d8 static ??__Fseq_CUR_Gun_C_S_HeadDownShakeShrug_inst@seq_CUR_Gun_C_S_HeadDownShakeShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6130 static ??__Fseq_CUR_Gun_C_S_HeadNodBobble_inst@seq_CUR_Gun_C_S_HeadNodBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6188 static ??__Fseq_CUR_Gun_C_S_HeadShake_inst@seq_CUR_Gun_C_S_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e61e0 static ??__Fseq_CUR_Gun_C_S_HeadTiltBobble_inst@seq_CUR_Gun_C_S_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6238 static ??__Fseq_CUR_Gun_C_S_HeadTiltBobbleVar_inst@seq_CUR_Gun_C_S_HeadTiltBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6290 static ??__Fseq_CUR_Gun_C_S_HeadTiltHold_inst@seq_CUR_Gun_C_S_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e62e8 static ??__Fseq_CUR_Gun_C_S_LookL_HeadShake_inst@seq_CUR_Gun_C_S_LookL_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6340 static ??__Fseq_CUR_Gun_C_S_PalmOut_inst@seq_CUR_Gun_C_S_PalmOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6398 static ??__Fseq_CUR_Gun_C_S_PalmsOut_inst@seq_CUR_Gun_C_S_PalmsOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e63f0 static ??__Fseq_CUR_Gun_C_S_PalmsOutLeanBack_inst@seq_CUR_Gun_C_S_PalmsOutLeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6448 static ??__Fseq_CUR_Gun_C_S_PalmsShrug_inst@seq_CUR_Gun_C_S_PalmsShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e64a0 static ??__Fseq_CUR_Gun_C_S_HeadNodDownUp_inst@seq_CUR_Gun_C_S_HeadNodDownUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e64f8 static ??__Fseq_CUR_Gun_C_S_HeadNodDownUpVar_inst@seq_CUR_Gun_C_S_HeadNodDownUpVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6550 static ??__Fseq_CUR_Gun_C_S_HeadNodUpDown_inst@seq_CUR_Gun_C_S_HeadNodUpDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e65a8 static ??__Fseq_CUR_Gun_C_S_SlightBodySway_inst@seq_CUR_Gun_C_S_SlightBodySway_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6600 static ??__Fseq_CUR_Gun_B_M_ArmsShrugHeadBob_inst@seq_CUR_Gun_B_M_ArmsShrugHeadBob_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6658 static ??__Fseq_CUR_Gun_B_M_HeadShakeHandsUp_inst@seq_CUR_Gun_B_M_HeadShakeHandsUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e66b0 static ??__Fseq_CUR_Gun_B_M_HeadShakePalmsUp_inst@seq_CUR_Gun_B_M_HeadShakePalmsUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6708 static ??__Fseq_CUR_Gun_B_M_LookAround_inst@seq_CUR_Gun_B_M_LookAround_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6760 static ??__Fseq_CUR_Gun_B_M_LookAroundShrug_inst@seq_CUR_Gun_B_M_LookAroundShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e67b8 static ??__Fseq_CUR_Gun_B_M_ShoulderShrugShake_inst@seq_CUR_Gun_B_M_ShoulderShrugShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6810 static ??__Fseq_CUR_Gun_B_M_Shrug_inst@seq_CUR_Gun_B_M_Shrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6868 static ??__Fseq_CUR_Gun_B_S_LeanBack_inst@seq_CUR_Gun_B_S_LeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e68c0 static ??__Fseq_CUR_Clock_Examine_Idle_inst@seq_CUR_Clock_Examine_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6918 static ??__Fseq_CUR_Clock_Examine_Idle2_inst@seq_CUR_Clock_Examine_Idle2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6970 static ??__Fseq_CUR_Clock_Listen_inst@seq_CUR_Clock_Listen_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e69c8 static ??__Fseq_CUR_Clock_Ponder_inst@seq_CUR_Clock_Ponder_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e6a20 static ??__Fseq_CUR_Clock_Tinker_inst@seq_CUR_Clock_Tinker_namespace@@YAXXZ
