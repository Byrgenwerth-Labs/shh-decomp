// SHV_Smog_SeqReactions.cpp
#include "SHV_SmogCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"











































short sq_idx_Smog_R1_Leg_Left;
SCRIPT_SEQUENCE(seq_Smog_R1_Leg_Left, char_script_Smog, "Smog_R1_Leg_Left", sq_idx_Smog_R1_Leg_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Leg_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_LegL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Leg_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Leg_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Leg_Left) short sq_idx_Smog_R1_Leg_Right; // FUNCTION: SHH 0x109e4ae0 // FUNCTION: SHH 0x109e4b30 // FUNCTION: SHH 0x109e4b70 // FUNCTION: SHH 0x109e4c50 // FUNCTION: SHH 0x109e4c70 // FUNCTION: SHH 0x109e4ca0 // FUNCTION: SHH 0x109e4cc0 // FUNCTION: SHH 0x109e4d20 // FUNCTION: SHH360 0x82d44370 // FUNCTION: SHH360 0x82d3c1e0 // FUNCTION: SHH360 0x82d3c218 // FUNCTION: SHH360 0x82d39400 // FUNCTION: SHH360 0x82d39408 // FUNCTION: SHH360 0x82d39418 // FUNCTION: SHH360 0x82d39420 // FUNCTION: SHH360 0x82d39490 // FUNCTION: SHH360 0x82d41468
SCRIPT_SEQUENCE(seq_Smog_R1_Leg_Right, char_script_Smog, "Smog_R1_Leg_Right", sq_idx_Smog_R1_Leg_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Leg_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_LegR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Leg_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Leg_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Leg_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Leg_Right) // FUNCTION: SHH 0x109e4d50 // FUNCTION: SHH 0x109e4da0 // FUNCTION: SHH 0x109e4de0 // FUNCTION: SHH 0x109e4ec0 // FUNCTION: SHH 0x109e4ee0 // FUNCTION: SHH 0x109e4f10 // FUNCTION: SHH 0x109e4f30 // FUNCTION: SHH 0x109e4f90 // FUNCTION: SHH360 0x82d414b8 // FUNCTION: SHH360 0x82d3c310 // FUNCTION: SHH360 0x82d3c348 // FUNCTION: SHH360 0x82d39498 // FUNCTION: SHH360 0x82d394a0 // FUNCTION: SHH360 0x82d394b0 // FUNCTION: SHH360 0x82d394b8 // FUNCTION: SHH360 0x82d39528 // FUNCTION: SHH360 0x82d41520
short sq_idx_Smog_R1_High_Back;
SCRIPT_SEQUENCE(seq_Smog_R1_High_Back, char_script_Smog, "Smog_R1_High_Back", sq_idx_Smog_R1_High_Back) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_High_Back) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Back, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Back, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Back, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_High_Back, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_High_Back) short sq_idx_Smog_R1_High_Front; // FUNCTION: SHH 0x109e4fc0 // FUNCTION: SHH 0x109e5010 // FUNCTION: SHH 0x109e5050 // FUNCTION: SHH 0x109e5130 // FUNCTION: SHH 0x109e5150 // FUNCTION: SHH 0x109e5180 // FUNCTION: SHH 0x109e51a0 // FUNCTION: SHH 0x109e5200 // FUNCTION: SHH360 0x82d41570 // FUNCTION: SHH360 0x82d3c440 // FUNCTION: SHH360 0x82d3c478 // FUNCTION: SHH360 0x82d39530 // FUNCTION: SHH360 0x82d39538 // FUNCTION: SHH360 0x82d39548 // FUNCTION: SHH360 0x82d39550 // FUNCTION: SHH360 0x82d395c0 // FUNCTION: SHH360 0x82d415d8
SCRIPT_SEQUENCE(seq_Smog_R1_High_Front, char_script_Smog, "Smog_R1_High_Front", sq_idx_Smog_R1_High_Front) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_High_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_High_Front) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_High_Front, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_High_Front) short sq_idx_Smog_R1_High_Front_Up; // FUNCTION: SHH 0x109e5230 // FUNCTION: SHH 0x109e5280 // FUNCTION: SHH 0x109e52c0 // FUNCTION: SHH 0x109e53a0 // FUNCTION: SHH 0x109e53c0 // FUNCTION: SHH 0x109e53f0 // FUNCTION: SHH 0x109e5410 // FUNCTION: SHH 0x109e5470 // FUNCTION: SHH360 0x82d41628 // FUNCTION: SHH360 0x82d3c570 // FUNCTION: SHH360 0x82d3c5a8 // FUNCTION: SHH360 0x82d395c8 // FUNCTION: SHH360 0x82d395d0 // FUNCTION: SHH360 0x82d395e0 // FUNCTION: SHH360 0x82d395e8 // FUNCTION: SHH360 0x82d39658 // FUNCTION: SHH360 0x82d41690
SCRIPT_SEQUENCE(seq_Smog_R1_High_Front_Up, char_script_Smog, "Smog_R1_High_Front_Up", sq_idx_Smog_R1_High_Front_Up) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_High_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_HighFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_High_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Up, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Up, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Up, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Up, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_High_Front_Up, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_High_Front_Up) short sq_idx_Smog_R1_High_Front_Down; // FUNCTION: SHH 0x109e54a0 // FUNCTION: SHH 0x109e54f0 // FUNCTION: SHH 0x109e5530 // FUNCTION: SHH 0x109e5610 // FUNCTION: SHH 0x109e5630 // FUNCTION: SHH 0x109e5660 // FUNCTION: SHH 0x109e5680 // FUNCTION: SHH 0x109e56e0 // FUNCTION: SHH360 0x82d416e0 // FUNCTION: SHH360 0x82d3c6a0 // FUNCTION: SHH360 0x82d3c6d8 // FUNCTION: SHH360 0x82d39660 // FUNCTION: SHH360 0x82d39668 // FUNCTION: SHH360 0x82d39678 // FUNCTION: SHH360 0x82d39680 // FUNCTION: SHH360 0x82d396f0 // FUNCTION: SHH360 0x82d41748
SCRIPT_SEQUENCE(seq_Smog_R1_High_Front_Down, char_script_Smog, "Smog_R1_High_Front_Down", sq_idx_Smog_R1_High_Front_Down) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_High_Front_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_HighFD"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_High_Front_Down) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Down, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Down, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Down, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Down, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_High_Front_Down, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_High_Front_Down) short sq_idx_Smog_R1_High_Front_Left; // FUNCTION: SHH 0x109e5710 // FUNCTION: SHH 0x109e5760 // FUNCTION: SHH 0x109e57a0 // FUNCTION: SHH 0x109e5880 // FUNCTION: SHH 0x109e58a0 // FUNCTION: SHH 0x109e58d0 // FUNCTION: SHH 0x109e58f0 // FUNCTION: SHH 0x109e5950 // FUNCTION: SHH360 0x82d41798 // FUNCTION: SHH360 0x82d3c7d0 // FUNCTION: SHH360 0x82d3c808 // FUNCTION: SHH360 0x82d396f8 // FUNCTION: SHH360 0x82d39700 // FUNCTION: SHH360 0x82d39710 // FUNCTION: SHH360 0x82d39718 // FUNCTION: SHH360 0x82d39788 // FUNCTION: SHH360 0x82d41800
SCRIPT_SEQUENCE(seq_Smog_R1_High_Front_Left, char_script_Smog, "Smog_R1_High_Front_Left", sq_idx_Smog_R1_High_Front_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_High_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_High_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_High_Front_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_High_Front_Left) short sq_idx_Smog_R1_High_Front_Right; // FUNCTION: SHH 0x109e5980 // FUNCTION: SHH 0x109e59d0 // FUNCTION: SHH 0x109e5a10 // FUNCTION: SHH 0x109e5af0 // FUNCTION: SHH 0x109e5b10 // FUNCTION: SHH 0x109e5b40 // FUNCTION: SHH 0x109e5b60 // FUNCTION: SHH 0x109e5bc0 // FUNCTION: SHH360 0x82d41850 // FUNCTION: SHH360 0x82d3c900 // FUNCTION: SHH360 0x82d3c938 // FUNCTION: SHH360 0x82d39790 // FUNCTION: SHH360 0x82d39798 // FUNCTION: SHH360 0x82d397a8 // FUNCTION: SHH360 0x82d397b0 // FUNCTION: SHH360 0x82d39820 // FUNCTION: SHH360 0x82d418b8
SCRIPT_SEQUENCE(seq_Smog_R1_High_Front_Right, char_script_Smog, "Smog_R1_High_Front_Right", sq_idx_Smog_R1_High_Front_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_High_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_High_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_High_Front_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_High_Front_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_High_Front_Right) // FUNCTION: SHH 0x109e5bf0 // FUNCTION: SHH 0x109e5c40 // FUNCTION: SHH 0x109e5c80 // FUNCTION: SHH 0x109e5d60 // FUNCTION: SHH 0x109e5d80 // FUNCTION: SHH 0x109e5db0 // FUNCTION: SHH 0x109e5dd0 // FUNCTION: SHH 0x109e5e30 // FUNCTION: SHH360 0x82d41908 // FUNCTION: SHH360 0x82d3ca30 // FUNCTION: SHH360 0x82d3ca68 // FUNCTION: SHH360 0x82d39828 // FUNCTION: SHH360 0x82d39830 // FUNCTION: SHH360 0x82d39840 // FUNCTION: SHH360 0x82d39848 // FUNCTION: SHH360 0x82d398b8 // FUNCTION: SHH360 0x82d41970
short sq_idx_Smog_R1_Mid_Back;
SCRIPT_SEQUENCE(seq_Smog_R1_Mid_Back, char_script_Smog, "Smog_R1_Mid_Back", sq_idx_Smog_R1_Mid_Back) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Mid_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_MidB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Mid_Back) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Back, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Back, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Back, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Mid_Back, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Mid_Back) short sq_idx_Smog_R1_Mid_Front; // FUNCTION: SHH 0x109e5e60 // FUNCTION: SHH 0x109e5eb0 // FUNCTION: SHH 0x109e5ef0 // FUNCTION: SHH 0x109e5fd0 // FUNCTION: SHH 0x109e5ff0 // FUNCTION: SHH 0x109e6020 // FUNCTION: SHH 0x109e6040 // FUNCTION: SHH 0x109e60a0 // FUNCTION: SHH360 0x82d419c0 // FUNCTION: SHH360 0x82d3cb60 // FUNCTION: SHH360 0x82d3cb98 // FUNCTION: SHH360 0x82d398c0 // FUNCTION: SHH360 0x82d398c8 // FUNCTION: SHH360 0x82d398d8 // FUNCTION: SHH360 0x82d398e0 // FUNCTION: SHH360 0x82d39950 // FUNCTION: SHH360 0x82d41a28
SCRIPT_SEQUENCE(seq_Smog_R1_Mid_Front, char_script_Smog, "Smog_R1_Mid_Front", sq_idx_Smog_R1_Mid_Front) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Mid_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Mid_Front) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Mid_Front, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Mid_Front) short sq_idx_Smog_R1_Mid_Front_Left; // FUNCTION: SHH 0x109e60d0 // FUNCTION: SHH 0x109e6120 // FUNCTION: SHH 0x109e6160 // FUNCTION: SHH 0x109e6240 // FUNCTION: SHH 0x109e6260 // FUNCTION: SHH 0x109e6290 // FUNCTION: SHH 0x109e62b0 // FUNCTION: SHH 0x109e6310 // FUNCTION: SHH360 0x82d41a78 // FUNCTION: SHH360 0x82d3cc90 // FUNCTION: SHH360 0x82d3ccc8 // FUNCTION: SHH360 0x82d39958 // FUNCTION: SHH360 0x82d39960 // FUNCTION: SHH360 0x82d39970 // FUNCTION: SHH360 0x82d39978 // FUNCTION: SHH360 0x82d399e8 // FUNCTION: SHH360 0x82d41ae0
SCRIPT_SEQUENCE(seq_Smog_R1_Mid_Front_Left, char_script_Smog, "Smog_R1_Mid_Front_Left", sq_idx_Smog_R1_Mid_Front_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Mid_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_MidFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Mid_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Mid_Front_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Mid_Front_Left) short sq_idx_Smog_R1_Mid_Front_Right; // FUNCTION: SHH 0x109e6340 // FUNCTION: SHH 0x109e6390 // FUNCTION: SHH 0x109e63d0 // FUNCTION: SHH 0x109e64b0 // FUNCTION: SHH 0x109e64d0 // FUNCTION: SHH 0x109e6500 // FUNCTION: SHH 0x109e6520 // FUNCTION: SHH 0x109e6580 // FUNCTION: SHH360 0x82d41b30 // FUNCTION: SHH360 0x82d3cdc0 // FUNCTION: SHH360 0x82d3cdf8 // FUNCTION: SHH360 0x82d399f0 // FUNCTION: SHH360 0x82d399f8 // FUNCTION: SHH360 0x82d39a08 // FUNCTION: SHH360 0x82d39a10 // FUNCTION: SHH360 0x82d39a80 // FUNCTION: SHH360 0x82d41b98
SCRIPT_SEQUENCE(seq_Smog_R1_Mid_Front_Right, char_script_Smog, "Smog_R1_Mid_Front_Right", sq_idx_Smog_R1_Mid_Front_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Mid_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_MidFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Mid_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Front_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Mid_Front_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Mid_Front_Right) short sq_idx_Smog_R1_Mid_Left; // FUNCTION: SHH 0x109e65b0 // FUNCTION: SHH 0x109e6600 // FUNCTION: SHH 0x109e6640 // FUNCTION: SHH 0x109e6720 // FUNCTION: SHH 0x109e6740 // FUNCTION: SHH 0x109e6770 // FUNCTION: SHH 0x109e6790 // FUNCTION: SHH 0x109e67f0 // FUNCTION: SHH360 0x82d41be8 // FUNCTION: SHH360 0x82d3cef0 // FUNCTION: SHH360 0x82d3cf28 // FUNCTION: SHH360 0x82d39a88 // FUNCTION: SHH360 0x82d39a90 // FUNCTION: SHH360 0x82d39aa0 // FUNCTION: SHH360 0x82d39aa8 // FUNCTION: SHH360 0x82d39b18 // FUNCTION: SHH360 0x82d41c50
SCRIPT_SEQUENCE(seq_Smog_R1_Mid_Left, char_script_Smog, "Smog_R1_Mid_Left", sq_idx_Smog_R1_Mid_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Mid_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_MidL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Mid_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Mid_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Mid_Left) short sq_idx_Smog_R1_Mid_Right; // FUNCTION: SHH 0x109e6820 // FUNCTION: SHH 0x109e6870 // FUNCTION: SHH 0x109e68b0 // FUNCTION: SHH 0x109e6990 // FUNCTION: SHH 0x109e69b0 // FUNCTION: SHH 0x109e69e0 // FUNCTION: SHH 0x109e6a00 // FUNCTION: SHH 0x109e6a60 // FUNCTION: SHH360 0x82d41ca0 // FUNCTION: SHH360 0x82d3d020 // FUNCTION: SHH360 0x82d3d058 // FUNCTION: SHH360 0x82d39b20 // FUNCTION: SHH360 0x82d39b28 // FUNCTION: SHH360 0x82d39b38 // FUNCTION: SHH360 0x82d39b40 // FUNCTION: SHH360 0x82d39bb0 // FUNCTION: SHH360 0x82d41d08
SCRIPT_SEQUENCE(seq_Smog_R1_Mid_Right, char_script_Smog, "Smog_R1_Mid_Right", sq_idx_Smog_R1_Mid_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R1_Mid_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R1_MidR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R1_Mid_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R1_Mid_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R1_Mid_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R1_Mid_Right) // FUNCTION: SHH 0x109e6a90 // FUNCTION: SHH 0x109e6ae0 // FUNCTION: SHH 0x109e6b20 // FUNCTION: SHH 0x109e6c00 // FUNCTION: SHH 0x109e6c20 // FUNCTION: SHH 0x109e6c50 // FUNCTION: SHH 0x109e6c70 // FUNCTION: SHH 0x109e6cd0 // FUNCTION: SHH360 0x82d41d58 // FUNCTION: SHH360 0x82d3d150 // FUNCTION: SHH360 0x82d3d188 // FUNCTION: SHH360 0x82d39bb8 // FUNCTION: SHH360 0x82d39bc0 // FUNCTION: SHH360 0x82d39bd0 // FUNCTION: SHH360 0x82d39bd8 // FUNCTION: SHH360 0x82d39c48 // FUNCTION: SHH360 0x82d41dc0
short sq_idx_Smog_R2_High_Back;
SCRIPT_SEQUENCE(seq_Smog_R2_High_Back, char_script_Smog, "Smog_R2_High_Back", sq_idx_Smog_R2_High_Back) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighFDorB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Back) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Back, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Back, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Back, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Back, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Back) short sq_idx_Smog_R2_High_Front; // FUNCTION: SHH 0x109e6d00 // FUNCTION: SHH 0x109e6d50 // FUNCTION: SHH 0x109e6d90 // FUNCTION: SHH 0x109e6e70 // FUNCTION: SHH 0x109e6e90 // FUNCTION: SHH 0x109e6ec0 // FUNCTION: SHH 0x109e6ee0 // FUNCTION: SHH 0x109e6f40 // FUNCTION: SHH360 0x82d41e10 // FUNCTION: SHH360 0x82d3d280 // FUNCTION: SHH360 0x82d3d2b8 // FUNCTION: SHH360 0x82d39c50 // FUNCTION: SHH360 0x82d39c58 // FUNCTION: SHH360 0x82d39c68 // FUNCTION: SHH360 0x82d39c70 // FUNCTION: SHH360 0x82d39ce0 // FUNCTION: SHH360 0x82d41e78
SCRIPT_SEQUENCE(seq_Smog_R2_High_Front, char_script_Smog, "Smog_R2_High_Front", sq_idx_Smog_R2_High_Front) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Front) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Front, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Front) short sq_idx_Smog_R2_High_Front_Up; // FUNCTION: SHH 0x109e6f70 // FUNCTION: SHH 0x109e6fc0 // FUNCTION: SHH 0x109e7000 // FUNCTION: SHH 0x109e70e0 // FUNCTION: SHH 0x109e7100 // FUNCTION: SHH 0x109e7130 // FUNCTION: SHH 0x109e7150 // FUNCTION: SHH 0x109e71b0 // FUNCTION: SHH360 0x82d41ec8 // FUNCTION: SHH360 0x82d3d3b0 // FUNCTION: SHH360 0x82d3d3e8 // FUNCTION: SHH360 0x82d39ce8 // FUNCTION: SHH360 0x82d39cf0 // FUNCTION: SHH360 0x82d39d00 // FUNCTION: SHH360 0x82d39d08 // FUNCTION: SHH360 0x82d39d78 // FUNCTION: SHH360 0x82d41f30
SCRIPT_SEQUENCE(seq_Smog_R2_High_Front_Up, char_script_Smog, "Smog_R2_High_Front_Up", sq_idx_Smog_R2_High_Front_Up) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Up, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Up, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Up, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Up, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Front_Up, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Front_Up) short sq_idx_Smog_R2_High_Front_Down; // FUNCTION: SHH 0x109e71e0 // FUNCTION: SHH 0x109e7230 // FUNCTION: SHH 0x109e7270 // FUNCTION: SHH 0x109e7350 // FUNCTION: SHH 0x109e7370 // FUNCTION: SHH 0x109e73a0 // FUNCTION: SHH 0x109e73c0 // FUNCTION: SHH 0x109e7420 // FUNCTION: SHH360 0x82d41f80 // FUNCTION: SHH360 0x82d3d4e0 // FUNCTION: SHH360 0x82d3d518 // FUNCTION: SHH360 0x82d39d80 // FUNCTION: SHH360 0x82d39d88 // FUNCTION: SHH360 0x82d39d98 // FUNCTION: SHH360 0x82d39da0 // FUNCTION: SHH360 0x82d39e10 // FUNCTION: SHH360 0x82d41fe8
SCRIPT_SEQUENCE(seq_Smog_R2_High_Front_Down, char_script_Smog, "Smog_R2_High_Front_Down", sq_idx_Smog_R2_High_Front_Down) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Front_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighFDorB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Front_Down) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Down, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Down, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Down, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Down, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Front_Down, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Front_Down) short sq_idx_Smog_R2_High_Front_Left; // FUNCTION: SHH 0x109e7450 // FUNCTION: SHH 0x109e74a0 // FUNCTION: SHH 0x109e74e0 // FUNCTION: SHH 0x109e75c0 // FUNCTION: SHH 0x109e75e0 // FUNCTION: SHH 0x109e7610 // FUNCTION: SHH 0x109e7630 // FUNCTION: SHH 0x109e7690 // FUNCTION: SHH360 0x82d42038 // FUNCTION: SHH360 0x82d3d610 // FUNCTION: SHH360 0x82d3d648 // FUNCTION: SHH360 0x82d39e18 // FUNCTION: SHH360 0x82d39e20 // FUNCTION: SHH360 0x82d39e30 // FUNCTION: SHH360 0x82d39e38 // FUNCTION: SHH360 0x82d39ea8 // FUNCTION: SHH360 0x82d420a0
SCRIPT_SEQUENCE(seq_Smog_R2_High_Front_Left, char_script_Smog, "Smog_R2_High_Front_Left", sq_idx_Smog_R2_High_Front_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Front_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Front_Left) short sq_idx_Smog_R2_High_Front_Right; // FUNCTION: SHH 0x109e76c0 // FUNCTION: SHH 0x109e7710 // FUNCTION: SHH 0x109e7750 // FUNCTION: SHH 0x109e7830 // FUNCTION: SHH 0x109e7850 // FUNCTION: SHH 0x109e7880 // FUNCTION: SHH 0x109e78a0 // FUNCTION: SHH 0x109e7900 // FUNCTION: SHH360 0x82d420f0 // FUNCTION: SHH360 0x82d3d740 // FUNCTION: SHH360 0x82d3d778 // FUNCTION: SHH360 0x82d39eb0 // FUNCTION: SHH360 0x82d39eb8 // FUNCTION: SHH360 0x82d39ec8 // FUNCTION: SHH360 0x82d39ed0 // FUNCTION: SHH360 0x82d39f40 // FUNCTION: SHH360 0x82d42158
SCRIPT_SEQUENCE(seq_Smog_R2_High_Front_Right, char_script_Smog, "Smog_R2_High_Front_Right", sq_idx_Smog_R2_High_Front_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Front_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Front_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Front_Right) short sq_idx_Smog_R2_High_Left; // FUNCTION: SHH 0x109e7930 // FUNCTION: SHH 0x109e7980 // FUNCTION: SHH 0x109e79c0 // FUNCTION: SHH 0x109e7aa0 // FUNCTION: SHH 0x109e7ac0 // FUNCTION: SHH 0x109e7af0 // FUNCTION: SHH 0x109e7b10 // FUNCTION: SHH 0x109e7b70 // FUNCTION: SHH360 0x82d421a8 // FUNCTION: SHH360 0x82d3d870 // FUNCTION: SHH360 0x82d3d8a8 // FUNCTION: SHH360 0x82d39f48 // FUNCTION: SHH360 0x82d39f50 // FUNCTION: SHH360 0x82d39f60 // FUNCTION: SHH360 0x82d39f68 // FUNCTION: SHH360 0x82d39fd8 // FUNCTION: SHH360 0x82d42210
SCRIPT_SEQUENCE(seq_Smog_R2_High_Left, char_script_Smog, "Smog_R2_High_Left", sq_idx_Smog_R2_High_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Left) short sq_idx_Smog_R2_High_Right; // FUNCTION: SHH 0x109e7ba0 // FUNCTION: SHH 0x109e7bf0 // FUNCTION: SHH 0x109e7c30 // FUNCTION: SHH 0x109e7d10 // FUNCTION: SHH 0x109e7d30 // FUNCTION: SHH 0x109e7d60 // FUNCTION: SHH 0x109e7d80 // FUNCTION: SHH 0x109e7de0 // FUNCTION: SHH360 0x82d42260 // FUNCTION: SHH360 0x82d3d9a0 // FUNCTION: SHH360 0x82d3d9d8 // FUNCTION: SHH360 0x82d39fe0 // FUNCTION: SHH360 0x82d39fe8 // FUNCTION: SHH360 0x82d39ff8 // FUNCTION: SHH360 0x82d3a000 // FUNCTION: SHH360 0x82d3a070 // FUNCTION: SHH360 0x82d422c8
SCRIPT_SEQUENCE(seq_Smog_R2_High_Right, char_script_Smog, "Smog_R2_High_Right", sq_idx_Smog_R2_High_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_High_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_High_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_High_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_High_Right) // FUNCTION: SHH 0x109e7e10 // FUNCTION: SHH 0x109e7e60 // FUNCTION: SHH 0x109e7ea0 // FUNCTION: SHH 0x109e7f80 // FUNCTION: SHH 0x109e7fa0 // FUNCTION: SHH 0x109e7fd0 // FUNCTION: SHH 0x109e7ff0 // FUNCTION: SHH 0x109e8050 // FUNCTION: SHH360 0x82d42318 // FUNCTION: SHH360 0x82d3dad0 // FUNCTION: SHH360 0x82d3db08 // FUNCTION: SHH360 0x82d3a078 // FUNCTION: SHH360 0x82d3a080 // FUNCTION: SHH360 0x82d3a090 // FUNCTION: SHH360 0x82d3a098 // FUNCTION: SHH360 0x82d3a108 // FUNCTION: SHH360 0x82d42380
short sq_idx_Smog_R2_Mid_Back;
SCRIPT_SEQUENCE(seq_Smog_R2_Mid_Back, char_script_Smog, "Smog_R2_Mid_Back", sq_idx_Smog_R2_Mid_Back) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Mid_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_MidB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Mid_Back) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Back, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Back, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Back, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Mid_Back, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Mid_Back) short sq_idx_Smog_R2_Mid_Front; // FUNCTION: SHH 0x109e8080 // FUNCTION: SHH 0x109e80d0 // FUNCTION: SHH 0x109e8110 // FUNCTION: SHH 0x109e81f0 // FUNCTION: SHH 0x109e8210 // FUNCTION: SHH 0x109e8240 // FUNCTION: SHH 0x109e8260 // FUNCTION: SHH 0x109e82c0 // FUNCTION: SHH360 0x82d423d0 // FUNCTION: SHH360 0x82d3dc00 // FUNCTION: SHH360 0x82d3dc38 // FUNCTION: SHH360 0x82d3a110 // FUNCTION: SHH360 0x82d3a118 // FUNCTION: SHH360 0x82d3a128 // FUNCTION: SHH360 0x82d3a130 // FUNCTION: SHH360 0x82d3a1a0 // FUNCTION: SHH360 0x82d42438
SCRIPT_SEQUENCE(seq_Smog_R2_Mid_Front, char_script_Smog, "Smog_R2_Mid_Front", sq_idx_Smog_R2_Mid_Front) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Mid_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Mid_Front) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Mid_Front, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Mid_Front) short sq_idx_Smog_R2_Mid_Front_Up; // FUNCTION: SHH 0x109e82f0 // FUNCTION: SHH 0x109e8340 // FUNCTION: SHH 0x109e8380 // FUNCTION: SHH 0x109e8460 // FUNCTION: SHH 0x109e8480 // FUNCTION: SHH 0x109e84b0 // FUNCTION: SHH 0x109e84d0 // FUNCTION: SHH 0x109e8530 // FUNCTION: SHH360 0x82d42488 // FUNCTION: SHH360 0x82d3dd30 // FUNCTION: SHH360 0x82d3dd68 // FUNCTION: SHH360 0x82d3a1a8 // FUNCTION: SHH360 0x82d3a1b0 // FUNCTION: SHH360 0x82d3a1c0 // FUNCTION: SHH360 0x82d3a1c8 // FUNCTION: SHH360 0x82d3a238 // FUNCTION: SHH360 0x82d424f0
SCRIPT_SEQUENCE(seq_Smog_R2_Mid_Front_Up, char_script_Smog, "Smog_R2_Mid_Front_Up", sq_idx_Smog_R2_Mid_Front_Up) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Mid_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_MidFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Mid_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front_Up, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front_Up, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front_Up, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Front_Up, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Mid_Front_Up, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Mid_Front_Up) short sq_idx_Smog_R2_Mid_Left; // FUNCTION: SHH 0x109e8560 // FUNCTION: SHH 0x109e85b0 // FUNCTION: SHH 0x109e85f0 // FUNCTION: SHH 0x109e86d0 // FUNCTION: SHH 0x109e86f0 // FUNCTION: SHH 0x109e8720 // FUNCTION: SHH 0x109e8740 // FUNCTION: SHH 0x109e87a0 // FUNCTION: SHH360 0x82d42540 // FUNCTION: SHH360 0x82d3de60 // FUNCTION: SHH360 0x82d3de98 // FUNCTION: SHH360 0x82d3a240 // FUNCTION: SHH360 0x82d3a248 // FUNCTION: SHH360 0x82d3a258 // FUNCTION: SHH360 0x82d3a260 // FUNCTION: SHH360 0x82d3a2d0 // FUNCTION: SHH360 0x82d425a8
SCRIPT_SEQUENCE(seq_Smog_R2_Mid_Left, char_script_Smog, "Smog_R2_Mid_Left", sq_idx_Smog_R2_Mid_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Mid_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_MidL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Mid_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Mid_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Mid_Left) short sq_idx_Smog_R2_Mid_Right; // FUNCTION: SHH 0x109e87d0 // FUNCTION: SHH 0x109e8820 // FUNCTION: SHH 0x109e8860 // FUNCTION: SHH 0x109e8940 // FUNCTION: SHH 0x109e8960 // FUNCTION: SHH 0x109e8990 // FUNCTION: SHH 0x109e89b0 // FUNCTION: SHH 0x109e8a10 // FUNCTION: SHH360 0x82d425f8 // FUNCTION: SHH360 0x82d3df90 // FUNCTION: SHH360 0x82d3dfc8 // FUNCTION: SHH360 0x82d3a2d8 // FUNCTION: SHH360 0x82d3a2e0 // FUNCTION: SHH360 0x82d3a2f0 // FUNCTION: SHH360 0x82d3a2f8 // FUNCTION: SHH360 0x82d3a368 // FUNCTION: SHH360 0x82d42660
SCRIPT_SEQUENCE(seq_Smog_R2_Mid_Right, char_script_Smog, "Smog_R2_Mid_Right", sq_idx_Smog_R2_Mid_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Mid_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_MidR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Mid_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Mid_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Mid_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Mid_Right) // FUNCTION: SHH 0x109e8a40 // FUNCTION: SHH 0x109e8a90 // FUNCTION: SHH 0x109e8ad0 // FUNCTION: SHH 0x109e8bb0 // FUNCTION: SHH 0x109e8bd0 // FUNCTION: SHH 0x109e8c00 // FUNCTION: SHH 0x109e8c20 // FUNCTION: SHH 0x109e8c80 // FUNCTION: SHH360 0x82d426b0 // FUNCTION: SHH360 0x82d3e0c0 // FUNCTION: SHH360 0x82d3e0f8 // FUNCTION: SHH360 0x82d3a370 // FUNCTION: SHH360 0x82d3a378 // FUNCTION: SHH360 0x82d3a388 // FUNCTION: SHH360 0x82d3a390 // FUNCTION: SHH360 0x82d3a400 // FUNCTION: SHH360 0x82d42718
short sq_idx_Smog_R2_Leg_Left;
SCRIPT_SEQUENCE(seq_Smog_R2_Leg_Left, char_script_Smog, "Smog_R2_Leg_Left", sq_idx_Smog_R2_Leg_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Leg_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_LegL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Leg_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Leg_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Leg_Left) short sq_idx_Smog_R2_Leg_Right; // FUNCTION: SHH 0x109e8cb0 // FUNCTION: SHH 0x109e8d00 // FUNCTION: SHH 0x109e8d40 // FUNCTION: SHH 0x109e8e20 // FUNCTION: SHH 0x109e8e40 // FUNCTION: SHH 0x109e8e70 // FUNCTION: SHH 0x109e8e90 // FUNCTION: SHH 0x109e8ef0 // FUNCTION: SHH360 0x82d42768 // FUNCTION: SHH360 0x82d3e1f0 // FUNCTION: SHH360 0x82d3e228 // FUNCTION: SHH360 0x82d3a408 // FUNCTION: SHH360 0x82d3a410 // FUNCTION: SHH360 0x82d3a420 // FUNCTION: SHH360 0x82d3a428 // FUNCTION: SHH360 0x82d3a498 // FUNCTION: SHH360 0x82d427d0
SCRIPT_SEQUENCE(seq_Smog_R2_Leg_Right, char_script_Smog, "Smog_R2_Leg_Right", sq_idx_Smog_R2_Leg_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R2_Leg_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R2_LegR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R2_Leg_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R2_Leg_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R2_Leg_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R2_Leg_Right) // FUNCTION: SHH 0x109e8f20 // FUNCTION: SHH 0x109e8f70 // FUNCTION: SHH 0x109e8fb0 // FUNCTION: SHH 0x109e9090 // FUNCTION: SHH 0x109e90b0 // FUNCTION: SHH 0x109e90e0 // FUNCTION: SHH 0x109e9100 // FUNCTION: SHH 0x109e9160 // FUNCTION: SHH360 0x82d42820 // FUNCTION: SHH360 0x82d3e320 // FUNCTION: SHH360 0x82d3e358 // FUNCTION: SHH360 0x82d3a4a0 // FUNCTION: SHH360 0x82d3a4a8 // FUNCTION: SHH360 0x82d3a4b8 // FUNCTION: SHH360 0x82d3a4c0 // FUNCTION: SHH360 0x82d3a530 // FUNCTION: SHH360 0x82d42888
short sq_idx_Smog_R3_High_Back;
SCRIPT_SEQUENCE(seq_Smog_R3_High_Back, char_script_Smog, "Smog_R3_High_Back", sq_idx_Smog_R3_High_Back) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Back) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Back, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Back, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Back, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Back, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Back) short sq_idx_Smog_R3_High_Front; // FUNCTION: SHH 0x109e9190 // FUNCTION: SHH 0x109e91e0 // FUNCTION: SHH 0x109e9220 // FUNCTION: SHH 0x109e9300 // FUNCTION: SHH 0x109e9320 // FUNCTION: SHH 0x109e9350 // FUNCTION: SHH 0x109e9370 // FUNCTION: SHH 0x109e93d0 // FUNCTION: SHH360 0x82d428d8 // FUNCTION: SHH360 0x82d3e450 // FUNCTION: SHH360 0x82d3e488 // FUNCTION: SHH360 0x82d3a538 // FUNCTION: SHH360 0x82d3a540 // FUNCTION: SHH360 0x82d3a550 // FUNCTION: SHH360 0x82d3a558 // FUNCTION: SHH360 0x82d3a5c8 // FUNCTION: SHH360 0x82d42940
SCRIPT_SEQUENCE(seq_Smog_R3_High_Front, char_script_Smog, "Smog_R3_High_Front", sq_idx_Smog_R3_High_Front) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Front) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Front, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Front) short sq_idx_Smog_R3_High_Front_Up; // FUNCTION: SHH 0x109e9400 // FUNCTION: SHH 0x109e9450 // FUNCTION: SHH 0x109e9490 // FUNCTION: SHH 0x109e9570 // FUNCTION: SHH 0x109e9590 // FUNCTION: SHH 0x109e95c0 // FUNCTION: SHH 0x109e95e0 // FUNCTION: SHH 0x109e9640 // FUNCTION: SHH360 0x82d42990 // FUNCTION: SHH360 0x82d3e580 // FUNCTION: SHH360 0x82d3e5b8 // FUNCTION: SHH360 0x82d3a5d0 // FUNCTION: SHH360 0x82d3a5d8 // FUNCTION: SHH360 0x82d3a5e8 // FUNCTION: SHH360 0x82d3a5f0 // FUNCTION: SHH360 0x82d3a660 // FUNCTION: SHH360 0x82d429f8
SCRIPT_SEQUENCE(seq_Smog_R3_High_Front_Up, char_script_Smog, "Smog_R3_High_Front_Up", sq_idx_Smog_R3_High_Front_Up) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Up, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Up, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Up, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Up, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Front_Up, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Front_Up) // FUNCTION: SHH 0x109e9670 // FUNCTION: SHH 0x109e96c0 // FUNCTION: SHH 0x109e9700 // FUNCTION: SHH 0x109e97e0 // FUNCTION: SHH 0x109e9800 // FUNCTION: SHH 0x109e9830 // FUNCTION: SHH 0x109e9850 // FUNCTION: SHH 0x109e98b0 // FUNCTION: SHH360 0x82d42a48 // FUNCTION: SHH360 0x82d3e6b0 // FUNCTION: SHH360 0x82d3e6e8 // FUNCTION: SHH360 0x82d3a668 // FUNCTION: SHH360 0x82d3a670 // FUNCTION: SHH360 0x82d3a680 // FUNCTION: SHH360 0x82d3a688 // FUNCTION: SHH360 0x82d3a6f8 // FUNCTION: SHH360 0x82d42ab0
short sq_idx_Smog_R3_High_Front_Down;
SCRIPT_SEQUENCE(seq_Smog_R3_High_Front_Down, char_script_Smog, "Smog_R3_High_Front_Down", sq_idx_Smog_R3_High_Front_Down) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Front_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighFDnoTrans"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Front_Down) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Down, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Down, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Down, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Down, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Front_Down, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Front_Down) short sq_idx_Smog_R3_High_Front_Left; // FUNCTION: SHH 0x109e98e0 // FUNCTION: SHH 0x109e9930 // FUNCTION: SHH 0x109e9970 // FUNCTION: SHH 0x109e9a50 // FUNCTION: SHH 0x109e9a70 // FUNCTION: SHH 0x109e9aa0 // FUNCTION: SHH 0x109e9ac0 // FUNCTION: SHH 0x109e9b20 // FUNCTION: SHH360 0x82d42b00 // FUNCTION: SHH360 0x82d3e7e0 // FUNCTION: SHH360 0x82d3e818 // FUNCTION: SHH360 0x82d3a700 // FUNCTION: SHH360 0x82d3a708 // FUNCTION: SHH360 0x82d3a718 // FUNCTION: SHH360 0x82d3a720 // FUNCTION: SHH360 0x82d3a790 // FUNCTION: SHH360 0x82d42b68
SCRIPT_SEQUENCE(seq_Smog_R3_High_Front_Left, char_script_Smog, "Smog_R3_High_Front_Left", sq_idx_Smog_R3_High_Front_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Front_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Front_Left) short sq_idx_Smog_R3_High_Front_Right; // FUNCTION: SHH 0x109e9b50 // FUNCTION: SHH 0x109e9ba0 // FUNCTION: SHH 0x109e9be0 // FUNCTION: SHH 0x109e9cc0 // FUNCTION: SHH 0x109e9ce0 // FUNCTION: SHH 0x109e9d10 // FUNCTION: SHH 0x109e9d30 // FUNCTION: SHH 0x109e9d90 // FUNCTION: SHH360 0x82d42bb8 // FUNCTION: SHH360 0x82d3e910 // FUNCTION: SHH360 0x82d3e948 // FUNCTION: SHH360 0x82d3a798 // FUNCTION: SHH360 0x82d3a7a0 // FUNCTION: SHH360 0x82d3a7b0 // FUNCTION: SHH360 0x82d3a7b8 // FUNCTION: SHH360 0x82d3a828 // FUNCTION: SHH360 0x82d42c20
SCRIPT_SEQUENCE(seq_Smog_R3_High_Front_Right, char_script_Smog, "Smog_R3_High_Front_Right", sq_idx_Smog_R3_High_Front_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Front_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Front_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Front_Right) short sq_idx_Smog_R3_High_Left; // FUNCTION: SHH 0x109e9dc0 // FUNCTION: SHH 0x109e9e10 // FUNCTION: SHH 0x109e9e50 // FUNCTION: SHH 0x109e9f30 // FUNCTION: SHH 0x109e9f50 // FUNCTION: SHH 0x109e9f80 // FUNCTION: SHH 0x109e9fa0 // FUNCTION: SHH 0x109ea000 // FUNCTION: SHH360 0x82d42c70 // FUNCTION: SHH360 0x82d3ea40 // FUNCTION: SHH360 0x82d3ea78 // FUNCTION: SHH360 0x82d3a830 // FUNCTION: SHH360 0x82d3a838 // FUNCTION: SHH360 0x82d3a848 // FUNCTION: SHH360 0x82d3a850 // FUNCTION: SHH360 0x82d3a8c0 // FUNCTION: SHH360 0x82d42cd8
SCRIPT_SEQUENCE(seq_Smog_R3_High_Left, char_script_Smog, "Smog_R3_High_Left", sq_idx_Smog_R3_High_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Left) short sq_idx_Smog_R3_High_Right; // FUNCTION: SHH 0x109ea030 // FUNCTION: SHH 0x109ea080 // FUNCTION: SHH 0x109ea0c0 // FUNCTION: SHH 0x109ea1a0 // FUNCTION: SHH 0x109ea1c0 // FUNCTION: SHH 0x109ea1f0 // FUNCTION: SHH 0x109ea210 // FUNCTION: SHH 0x109ea270 // FUNCTION: SHH360 0x82d42d28 // FUNCTION: SHH360 0x82d3eb70 // FUNCTION: SHH360 0x82d3eba8 // FUNCTION: SHH360 0x82d3a8c8 // FUNCTION: SHH360 0x82d3a8d0 // FUNCTION: SHH360 0x82d3a8e0 // FUNCTION: SHH360 0x82d3a8e8 // FUNCTION: SHH360 0x82d3a958 // FUNCTION: SHH360 0x82d42d90
SCRIPT_SEQUENCE(seq_Smog_R3_High_Right, char_script_Smog, "Smog_R3_High_Right", sq_idx_Smog_R3_High_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_High_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_High_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_High_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_High_Right) // FUNCTION: SHH 0x109ea2a0 // FUNCTION: SHH 0x109ea2f0 // FUNCTION: SHH 0x109ea330 // FUNCTION: SHH 0x109ea410 // FUNCTION: SHH 0x109ea430 // FUNCTION: SHH 0x109ea460 // FUNCTION: SHH 0x109ea480 // FUNCTION: SHH 0x109ea4e0 // FUNCTION: SHH360 0x82d42de0 // FUNCTION: SHH360 0x82d3eca0 // FUNCTION: SHH360 0x82d3ecd8 // FUNCTION: SHH360 0x82d3a960 // FUNCTION: SHH360 0x82d3a968 // FUNCTION: SHH360 0x82d3a978 // FUNCTION: SHH360 0x82d3a980 // FUNCTION: SHH360 0x82d3a9f0 // FUNCTION: SHH360 0x82d42e48
short sq_idx_Smog_R3_Legs;
SCRIPT_SEQUENCE(seq_Smog_R3_Legs, char_script_Smog, "Smog_R3_Legs", sq_idx_Smog_R3_Legs) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Legs) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_Legs"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Legs) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Legs, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Legs, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Legs, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Legs, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Legs, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Legs) // FUNCTION: SHH 0x109ea510 // FUNCTION: SHH 0x109ea560 // FUNCTION: SHH 0x109ea5a0 // FUNCTION: SHH 0x109ea680 // FUNCTION: SHH 0x109ea6a0 // FUNCTION: SHH 0x109ea6d0 // FUNCTION: SHH 0x109ea6f0 // FUNCTION: SHH 0x109ea750 // FUNCTION: SHH360 0x82d42e98 // FUNCTION: SHH360 0x82d3edd0 // FUNCTION: SHH360 0x82d3ee08 // FUNCTION: SHH360 0x82d3a9f8 // FUNCTION: SHH360 0x82d3aa00 // FUNCTION: SHH360 0x82d3aa10 // FUNCTION: SHH360 0x82d3aa18 // FUNCTION: SHH360 0x82d3aa88 // FUNCTION: SHH360 0x82d42f00
short sq_idx_Smog_R3_Mid_Back;
SCRIPT_SEQUENCE(seq_Smog_R3_Mid_Back, char_script_Smog, "Smog_R3_Mid_Back", sq_idx_Smog_R3_Mid_Back) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Mid_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_MidB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Mid_Back) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Back, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Back, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Back, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Mid_Back, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Mid_Back) short sq_idx_Smog_R3_Mid_Front; // FUNCTION: SHH 0x109ea780 // FUNCTION: SHH 0x109ea7d0 // FUNCTION: SHH 0x109ea810 // FUNCTION: SHH 0x109ea8f0 // FUNCTION: SHH 0x109ea910 // FUNCTION: SHH 0x109ea940 // FUNCTION: SHH 0x109ea960 // FUNCTION: SHH 0x109ea9c0 // FUNCTION: SHH360 0x82d42f50 // FUNCTION: SHH360 0x82d3ef00 // FUNCTION: SHH360 0x82d3ef38 // FUNCTION: SHH360 0x82d3aa90 // FUNCTION: SHH360 0x82d3aa98 // FUNCTION: SHH360 0x82d3aaa8 // FUNCTION: SHH360 0x82d3aab0 // FUNCTION: SHH360 0x82d3ab20 // FUNCTION: SHH360 0x82d42fb8
SCRIPT_SEQUENCE(seq_Smog_R3_Mid_Front, char_script_Smog, "Smog_R3_Mid_Front", sq_idx_Smog_R3_Mid_Front) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Mid_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Mid_Front) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Mid_Front, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Mid_Front) short sq_idx_Smog_R3_Mid_Front_Left; // FUNCTION: SHH 0x109ea9f0 // FUNCTION: SHH 0x109eaa40 // FUNCTION: SHH 0x109eaa80 // FUNCTION: SHH 0x109eab60 // FUNCTION: SHH 0x109eab80 // FUNCTION: SHH 0x109eabb0 // FUNCTION: SHH 0x109eabd0 // FUNCTION: SHH 0x109eac30 // FUNCTION: SHH360 0x82d43008 // FUNCTION: SHH360 0x82d3f030 // FUNCTION: SHH360 0x82d3f068 // FUNCTION: SHH360 0x82d3ab28 // FUNCTION: SHH360 0x82d3ab30 // FUNCTION: SHH360 0x82d3ab40 // FUNCTION: SHH360 0x82d3ab48 // FUNCTION: SHH360 0x82d3abb8 // FUNCTION: SHH360 0x82d43070
SCRIPT_SEQUENCE(seq_Smog_R3_Mid_Front_Left, char_script_Smog, "Smog_R3_Mid_Front_Left", sq_idx_Smog_R3_Mid_Front_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Mid_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_MidFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Mid_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Mid_Front_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Mid_Front_Left) short sq_idx_Smog_R3_Mid_Front_Right; // FUNCTION: SHH 0x109eac60 // FUNCTION: SHH 0x109eacb0 // FUNCTION: SHH 0x109eacf0 // FUNCTION: SHH 0x109eadd0 // FUNCTION: SHH 0x109eadf0 // FUNCTION: SHH 0x109eae20 // FUNCTION: SHH 0x109eae40 // FUNCTION: SHH 0x109eaea0 // FUNCTION: SHH360 0x82d430c0 // FUNCTION: SHH360 0x82d3f160 // FUNCTION: SHH360 0x82d3f198 // FUNCTION: SHH360 0x82d3abc0 // FUNCTION: SHH360 0x82d3abc8 // FUNCTION: SHH360 0x82d3abd8 // FUNCTION: SHH360 0x82d3abe0 // FUNCTION: SHH360 0x82d3ac50 // FUNCTION: SHH360 0x82d43128
SCRIPT_SEQUENCE(seq_Smog_R3_Mid_Front_Right, char_script_Smog, "Smog_R3_Mid_Front_Right", sq_idx_Smog_R3_Mid_Front_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Mid_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_MidFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Mid_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Front_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Mid_Front_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Mid_Front_Right) short sq_idx_Smog_R3_Mid_Left; // FUNCTION: SHH 0x109eaed0 // FUNCTION: SHH 0x109eaf20 // FUNCTION: SHH 0x109eaf60 // FUNCTION: SHH 0x109eb040 // FUNCTION: SHH 0x109eb060 // FUNCTION: SHH 0x109eb090 // FUNCTION: SHH 0x109eb0b0 // FUNCTION: SHH 0x109eb110 // FUNCTION: SHH360 0x82d43178 // FUNCTION: SHH360 0x82d3f290 // FUNCTION: SHH360 0x82d3f2c8 // FUNCTION: SHH360 0x82d3ac58 // FUNCTION: SHH360 0x82d3ac60 // FUNCTION: SHH360 0x82d3ac70 // FUNCTION: SHH360 0x82d3ac78 // FUNCTION: SHH360 0x82d3ace8 // FUNCTION: SHH360 0x82d431e0
SCRIPT_SEQUENCE(seq_Smog_R3_Mid_Left, char_script_Smog, "Smog_R3_Mid_Left", sq_idx_Smog_R3_Mid_Left) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Mid_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_MidL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Mid_Left) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Left, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Left, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Left, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Left, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Mid_Left, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Mid_Left) short sq_idx_Smog_R3_Mid_Right; // FUNCTION: SHH 0x109eb140 // FUNCTION: SHH 0x109eb190 // FUNCTION: SHH 0x109eb1d0 // FUNCTION: SHH 0x109eb2b0 // FUNCTION: SHH 0x109eb2d0 // FUNCTION: SHH 0x109eb300 // FUNCTION: SHH 0x109eb320 // FUNCTION: SHH 0x109eb380 // FUNCTION: SHH360 0x82d43230 // FUNCTION: SHH360 0x82d3f3c0 // FUNCTION: SHH360 0x82d3f3f8 // FUNCTION: SHH360 0x82d3acf0 // FUNCTION: SHH360 0x82d3acf8 // FUNCTION: SHH360 0x82d3ad08 // FUNCTION: SHH360 0x82d3ad10 // FUNCTION: SHH360 0x82d3ad80 // FUNCTION: SHH360 0x82d43298
SCRIPT_SEQUENCE(seq_Smog_R3_Mid_Right, char_script_Smog, "Smog_R3_Mid_Right", sq_idx_Smog_R3_Mid_Right) SCRIPT_SEQUENCE_INIT(seq_Smog_R3_Mid_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_R3_MidR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_R3_Mid_Right) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Right, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Right, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Right, char_script_Smog, TFrameRangeCondition condition(0, -16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Smog_R3_Mid_Right, char_script_Smog, TFrameRangeCondition condition(-15, -1, -1), if (c.giRandom(0, 1)) { c.AI_Blend(true, sq_idx_Smog_RibAttack, 20, 10, false, 24); } else { c.AI_Blend(true, sq_idx_Smog_RibAttack_Desperation, 20, 10, false, 24); }) SCRIPT_SEQUENCE_TICK(seq_Smog_R3_Mid_Right, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R3_Mid_Right) // FUNCTION: SHH 0x109eb3b0 // FUNCTION: SHH 0x109eb400 // FUNCTION: SHH 0x109eb440 // FUNCTION: SHH 0x109eb520 // FUNCTION: SHH 0x109eb540 // FUNCTION: SHH 0x109eb570 // FUNCTION: SHH 0x109eb590 // FUNCTION: SHH 0x109eb5f0 // FUNCTION: SHH360 0x82d432e8 // FUNCTION: SHH360 0x82d3f4f0 // FUNCTION: SHH360 0x82d3f528 // FUNCTION: SHH360 0x82d3ad88 // FUNCTION: SHH360 0x82d3ad90 // FUNCTION: SHH360 0x82d3ada0 // FUNCTION: SHH360 0x82d3ada8 // FUNCTION: SHH360 0x82d3ae18 // FUNCTION: SHH360 0x82d43350




short sq_idx_Smog_R4_Back;
SCRIPT_SEQUENCE(seq_Smog_R4_Back, char_script_Smog, "Smog_R4_Back", sq_idx_Smog_R4_Back) // FUNCTION: SHH 0x109eb620 // FUNCTION: SHH360 0x82d433a0

SCRIPT_SEQUENCE_INIT(seq_Smog_R4_Back) // FUNCTION: SHH 0x109eb670 // FUNCTION: SHH360 0x82d3f620
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_R4_B";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_R4_Back) // FUNCTION: SHH 0x109eb6b0 // FUNCTION: SHH360 0x82d3f658
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Back, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109eb7f0 // FUNCTION: SHH360 0x82d3ae20
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Back, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Smog_OnFront, 0, 10, false);) // FUNCTION: SHH 0x109eb810 // FUNCTION: SHH360 0x82d3ae28


	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Back, char_script_Smog, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x109eb840 // FUNCTION: SHH360 0x82d3ae48
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Back, char_script_Smog, TFrameRangeCondition condition(45, 45, 0), c.SetSqCat(17, true);) // FUNCTION: SHH 0x109eb860 // FUNCTION: SHH360 0x82d3ae50


	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Back, char_script_Smog, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x109eb890 // FUNCTION: SHH360 0x82d3ae60
SCRIPT_SEQUENCE_TICK(seq_Smog_R4_Back, char_script_Smog) // FUNCTION: SHH 0x109eb8b0 // FUNCTION: SHH360 0x82d3ae68

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R4_Back) // FUNCTION: SHH360 0x82d43408



short sq_idx_Smog_R4_Front;
SCRIPT_SEQUENCE(seq_Smog_R4_Front, char_script_Smog, "Smog_R4_Front", sq_idx_Smog_R4_Front) // FUNCTION: SHH 0x109eb8e0 // FUNCTION: SHH360 0x82d43458

SCRIPT_SEQUENCE_INIT(seq_Smog_R4_Front) // FUNCTION: SHH 0x109eb930 // FUNCTION: SHH360 0x82d3f798
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_R4_F";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_R4_Front) // FUNCTION: SHH 0x109eb970 // FUNCTION: SHH360 0x82d3f7d0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Front, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ebab0 // FUNCTION: SHH360 0x82d3ae70
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Front, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Smog_OnBack, 0, 10, false);) // FUNCTION: SHH 0x109ebad0 // FUNCTION: SHH360 0x82d3ae78


	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Front, char_script_Smog, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x109ebb00 // FUNCTION: SHH360 0x82d3ae98
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Front, char_script_Smog, TFrameRangeCondition condition(30, 30, 0), c.SetSqCat(14, true);) // FUNCTION: SHH 0x109ebb20 // FUNCTION: SHH360 0x82d3aea0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_R4_Front, char_script_Smog, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x109ebb50 // FUNCTION: SHH360 0x82d3aeb0
SCRIPT_SEQUENCE_TICK(seq_Smog_R4_Front, char_script_Smog) // FUNCTION: SHH 0x109ebb70 // FUNCTION: SHH360 0x82d3aeb8

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R4_Front) // FUNCTION: SHH360 0x82d434c0










short sq_idx_Smog_Saw_React;
SCRIPT_SEQUENCE(seq_Smog_Saw_React, char_script_Smog, "Smog_Saw_React", sq_idx_Smog_Saw_React) // FUNCTION: SHH 0x109ebba0 // FUNCTION: SHH360 0x82d43510

SCRIPT_SEQUENCE_INIT(seq_Smog_Saw_React) // FUNCTION: SHH 0x109ebbf0 // FUNCTION: SHH360 0x82d3f910
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_RSaw";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Saw_React) // FUNCTION: SHH 0x109ebc40 // FUNCTION: SHH360 0x82d3f950
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Saw_React, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ebcc0 // FUNCTION: SHH360 0x82d3aec0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Saw_React, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), if ((c.Sequence_GetTick(0) % 7) == 1) { c.Phys_Nudge(0.0f, 0.0f, -2.5f); }) // FUNCTION: SHH 0x109ebce0 // FUNCTION: SHH360 0x82d3aec8


SCRIPT_SEQUENCE_TICK(seq_Smog_Saw_React, char_script_Smog) // FUNCTION: SHH 0x109ebd30 // FUNCTION: SHH360 0x82d3af48
	if (!(c.Health_GetPoints() > 0.0f)) { c.BlendFromCommittedState(-1, -1); } else { if (!c.Target_IsSqCat(_sqcat_attack, -1) || c.Target_DistanceBeyond(65.0f, c.stalkTarget)) { c.Blend(sq_idx_Smog_R2_High_Front_Up, 0, 10, false); } } if (c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }








SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Saw_React) // FUNCTION: SHH360 0x82d43578




short sq_idx_Smog_Stunned;
SCRIPT_SEQUENCE(seq_Smog_Stunned, char_script_Smog, "Smog_Stunned", sq_idx_Smog_Stunned) // FUNCTION: SHH 0x109ebe00 // FUNCTION: SHH360 0x82d435c8

SCRIPT_SEQUENCE_INIT(seq_Smog_Stunned) // FUNCTION: SHH 0x109ebe50 // FUNCTION: SHH360 0x82d3f9f8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Smog_Stunned_IdleBase";
	m_speed = 0.75f;


SCRIPT_SEQUENCE_EVENTS(seq_Smog_Stunned) // FUNCTION: SHH 0x109ebeb0 // FUNCTION: SHH360 0x82d3fa48
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Stunned, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ebf50 // FUNCTION: SHH360 0x82d3b020
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Stunned, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.iTimeSpentInSeq = 0;) // FUNCTION: SHH 0x109ebf70 // FUNCTION: SHH360 0x82d3b028
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Stunned, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ebfa0 // FUNCTION: SHH360 0x82d3b038
SCRIPT_SEQUENCE_TICK(seq_Smog_Stunned, char_script_Smog) // FUNCTION: SHH 0x109ebfc0 // FUNCTION: SHH360 0x82d3b040
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1;
	if (c.iTimeSpentInSeq > 200)
	{
		c.Stun_Change(10.0f);
		c.BlendFromCommittedState(-1, -1);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Stunned) // FUNCTION: SHH360 0x82d43630










short sq_idx_Smog_OnFront;
SCRIPT_SEQUENCE(seq_Smog_OnFront, char_script_Smog, "Smog_OnFront", sq_idx_Smog_OnFront) // FUNCTION: SHH 0x109ec030 // FUNCTION: SHH360 0x82d43680

SCRIPT_SEQUENCE_INIT(seq_Smog_OnFront) // FUNCTION: SHH 0x109ec080 // FUNCTION: SHH360 0x82d3fb08
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnFront_Idle1";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnFront) // FUNCTION: SHH 0x109ec0b0 // FUNCTION: SHH360 0x82d3fb30
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ec150 // FUNCTION: SHH360 0x82d3b0a0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnFront; c.Blend(sq_idx_Smog_Death_OnFront, 0, 10, false); } else { c.Blend(sq_idx_Smog_OnFront_Recover, 0, 10, false); }) // FUNCTION: SHH 0x109ec170 // FUNCTION: SHH360 0x82d3b0a8





	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront, char_script_Smog, TFrameRangeCondition condition(0, 100, -1), ) // FUNCTION: SHH 0x109ec1e0 // FUNCTION: SHH360 0x82d3b118
SCRIPT_SEQUENCE_TICK(seq_Smog_OnFront, char_script_Smog) // FUNCTION: SHH 0x109ec200 // FUNCTION: SHH360 0x82d3b120
	if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnFront; c.Blend(sq_idx_Smog_Death_OnFront, 0, 10, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnFront) // FUNCTION: SHH360 0x82d436e8



short sq_idx_Smog_OnBack;
SCRIPT_SEQUENCE(seq_Smog_OnBack, char_script_Smog, "Smog_OnBack", sq_idx_Smog_OnBack) // FUNCTION: SHH 0x109ec260 // FUNCTION: SHH360 0x82d43738

SCRIPT_SEQUENCE_INIT(seq_Smog_OnBack) // FUNCTION: SHH 0x109ec2b0 // FUNCTION: SHH360 0x82d3fbf8
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_Idle1";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnBack) // FUNCTION: SHH 0x109ec2e0 // FUNCTION: SHH360 0x82d3fc20
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ec380 // FUNCTION: SHH360 0x82d3b188
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnBack; c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false); } else { c.Blend(sq_idx_Smog_OnBack_Recover, 0, 10, false); }) // FUNCTION: SHH 0x109ec3a0 // FUNCTION: SHH360 0x82d3b190





	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ec410 // FUNCTION: SHH360 0x82d3b200
SCRIPT_SEQUENCE_TICK(seq_Smog_OnBack, char_script_Smog) // FUNCTION: SHH 0x109ec430 // FUNCTION: SHH360 0x82d3b208
	if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnBack; c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnBack) // FUNCTION: SHH360 0x82d437a0



short sq_idx_Smog_OnBack_Variant;
SCRIPT_SEQUENCE(seq_Smog_OnBack_Variant, char_script_Smog, "Smog_OnBack_Variant", sq_idx_Smog_OnBack_Variant) // FUNCTION: SHH 0x109ec490 // FUNCTION: SHH360 0x82d437f0

SCRIPT_SEQUENCE_INIT(seq_Smog_OnBack_Variant) // FUNCTION: SHH 0x109ec4e0 // FUNCTION: SHH360 0x82d3fce0
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_Idle2";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnBack_Variant) // FUNCTION: SHH 0x109ec510 // FUNCTION: SHH360 0x82d3fd08
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Variant, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ec5b0 // FUNCTION: SHH360 0x82d3b270
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Variant, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnBack; c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false); } else { c.Blend(sq_idx_Smog_OnBack_Recover, 0, 10, false); }) // FUNCTION: SHH 0x109ec5d0 // FUNCTION: SHH360 0x82d3b278





	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Variant, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ec640 // FUNCTION: SHH360 0x82d3b2e8
SCRIPT_SEQUENCE_TICK(seq_Smog_OnBack_Variant, char_script_Smog) // FUNCTION: SHH 0x109ec660 // FUNCTION: SHH360 0x82d3b2f0
	if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnFront; c.Blend(sq_idx_Smog_Death_OnFront, 0, 10, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnBack_Variant) // FUNCTION: SHH360 0x82d43858




short sq_idx_Smog_OnFront_Recover;
SCRIPT_SEQUENCE(seq_Smog_OnFront_Recover, char_script_Smog, "Smog_OnFront_Recover", sq_idx_Smog_OnFront_Recover) // FUNCTION: SHH 0x109ec6c0 // FUNCTION: SHH360 0x82d438a8

SCRIPT_SEQUENCE_INIT(seq_Smog_OnFront_Recover) // FUNCTION: SHH 0x109ec710 // FUNCTION: SHH360 0x82d3fdc8
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnFront_GetUp";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnFront_Recover) // FUNCTION: SHH 0x109ec740 // FUNCTION: SHH360 0x82d3fdf0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_Recover, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ec880 // FUNCTION: SHH360 0x82d3b358
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_Recover, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109ec8a0 // FUNCTION: SHH360 0x82d3b360


	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_Recover, char_script_Smog, TFrameRangeCondition condition(0, 134, -1), ) // FUNCTION: SHH 0x109ec8d0 // FUNCTION: SHH360 0x82d3b370
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_Recover, char_script_Smog, TFrameRangeCondition condition(135, 135, 0), c.SetSqCat(17, false);) // FUNCTION: SHH 0x109ec8f0 // FUNCTION: SHH360 0x82d3b378


	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_Recover, char_script_Smog, TFrameRangeCondition condition(136, -1, -1), ) // FUNCTION: SHH 0x109ec920 // FUNCTION: SHH360 0x82d3b388
SCRIPT_SEQUENCE_TICK(seq_Smog_OnFront_Recover, char_script_Smog) // FUNCTION: SHH 0x109ec940 // FUNCTION: SHH360 0x82d3b390

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnFront_Recover) // FUNCTION: SHH360 0x82d43910



short sq_idx_Smog_OnBack_Recover;
SCRIPT_SEQUENCE(seq_Smog_OnBack_Recover, char_script_Smog, "Smog_OnBack_Recover", sq_idx_Smog_OnBack_Recover) // FUNCTION: SHH 0x109ec970 // FUNCTION: SHH360 0x82d43960

SCRIPT_SEQUENCE_INIT(seq_Smog_OnBack_Recover) // FUNCTION: SHH 0x109ec9c0 // FUNCTION: SHH360 0x82d3ff30
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_GetUp";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnBack_Recover) // FUNCTION: SHH 0x109ec9f0 // FUNCTION: SHH360 0x82d3ff58
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Recover, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ecb30 // FUNCTION: SHH360 0x82d3b398
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Recover, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109ecb50 // FUNCTION: SHH360 0x82d3b3a0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Recover, char_script_Smog, TFrameRangeCondition condition(0, 162, -1), ) // FUNCTION: SHH 0x109ecb80 // FUNCTION: SHH360 0x82d3b3b0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Recover, char_script_Smog, TFrameRangeCondition condition(163, 163, 0), c.SetSqCat(14, false);) // FUNCTION: SHH 0x109ecba0 // FUNCTION: SHH360 0x82d3b3b8


	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_Recover, char_script_Smog, TFrameRangeCondition condition(164, -1, -1), ) // FUNCTION: SHH 0x109ecbd0 // FUNCTION: SHH360 0x82d3b3c8
SCRIPT_SEQUENCE_TICK(seq_Smog_OnBack_Recover, char_script_Smog) // FUNCTION: SHH 0x109ecbf0 // FUNCTION: SHH360 0x82d3b3d0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnBack_Recover) // FUNCTION: SHH360 0x82d439c8




short sq_idx_Smog_OnFront_RecoverFast;
SCRIPT_SEQUENCE(seq_Smog_OnFront_RecoverFast, char_script_Smog, "Smog_OnFront_RecoverFast", sq_idx_Smog_OnFront_RecoverFast) // FUNCTION: SHH 0x109ecc20 // FUNCTION: SHH360 0x82d43a18

SCRIPT_SEQUENCE_INIT(seq_Smog_OnFront_RecoverFast) // FUNCTION: SHH 0x109ecc70 // FUNCTION: SHH360 0x82d40098
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnFront_GetUp";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnFront_RecoverFast) // FUNCTION: SHH 0x109eccb0 // FUNCTION: SHH360 0x82d400d0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_RecoverFast, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ecdf0 // FUNCTION: SHH360 0x82d3b3d8
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_RecoverFast, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109ece10 // FUNCTION: SHH360 0x82d3b3e0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_RecoverFast, char_script_Smog, TFrameRangeCondition condition(75, 84, -1), ) // FUNCTION: SHH 0x109ece40 // FUNCTION: SHH360 0x82d3b3f0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_RecoverFast, char_script_Smog, TFrameRangeCondition condition(85, 85, 0), if (c.Stun_GetCurrent() >= 1.0f) { c.SetSqCat(17, false); } c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109ece60 // FUNCTION: SHH360 0x82d3b3f8







	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnFront_RecoverFast, char_script_Smog, TFrameRangeCondition condition(86, -1, -1), ) // FUNCTION: SHH 0x109eceb0 // FUNCTION: SHH360 0x82d3b460
SCRIPT_SEQUENCE_TICK(seq_Smog_OnFront_RecoverFast, char_script_Smog) // FUNCTION: SHH 0x109eced0 // FUNCTION: SHH360 0x82d3b468

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnFront_RecoverFast) // FUNCTION: SHH360 0x82d43a80



short sq_idx_Smog_OnBack_RecoverFast;
SCRIPT_SEQUENCE(seq_Smog_OnBack_RecoverFast, char_script_Smog, "Smog_OnBack_RecoverFast", sq_idx_Smog_OnBack_RecoverFast) // FUNCTION: SHH 0x109ecf00 // FUNCTION: SHH360 0x82d43ad0

SCRIPT_SEQUENCE_INIT(seq_Smog_OnBack_RecoverFast) // FUNCTION: SHH 0x109ecf50 // FUNCTION: SHH360 0x82d40210
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_GetUp";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_OnBack_RecoverFast) // FUNCTION: SHH 0x109ecf90 // FUNCTION: SHH360 0x82d40248
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_RecoverFast, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ed0d0 // FUNCTION: SHH360 0x82d3b470
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_RecoverFast, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109ed0f0 // FUNCTION: SHH360 0x82d3b478


	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_RecoverFast, char_script_Smog, TFrameRangeCondition condition(75, 84, -1), ) // FUNCTION: SHH 0x109ed120 // FUNCTION: SHH360 0x82d3b488
	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_RecoverFast, char_script_Smog, TFrameRangeCondition condition(85, 85, 0), if (c.Stun_GetCurrent() >= 1.0f) { c.SetSqCat(14, false); } c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109ed140 // FUNCTION: SHH360 0x82d3b490







	SCRIPT_SEQUENCE_EVENT(seq_Smog_OnBack_RecoverFast, char_script_Smog, TFrameRangeCondition condition(86, -1, -1), ) // FUNCTION: SHH 0x109ed190 // FUNCTION: SHH360 0x82d3b4f8
SCRIPT_SEQUENCE_TICK(seq_Smog_OnBack_RecoverFast, char_script_Smog) // FUNCTION: SHH 0x109ed1b0 // FUNCTION: SHH360 0x82d3b500

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_OnBack_RecoverFast) // FUNCTION: SHH360 0x82d43b38




short sq_idx_Smog_R_OnFront;
SCRIPT_SEQUENCE(seq_Smog_R_OnFront, char_script_Smog, "Smog_R_OnFront", sq_idx_Smog_R_OnFront) // FUNCTION: SHH 0x109ed1e0 // FUNCTION: SHH360 0x82d43b88

SCRIPT_SEQUENCE_INIT(seq_Smog_R_OnFront) // FUNCTION: SHH 0x109ed230 // FUNCTION: SHH360 0x82d40388
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnFront_HitReaction_V1";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_R_OnFront) // FUNCTION: SHH 0x109ed280 // FUNCTION: SHH360 0x82d403c8
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnFront, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ed320 // FUNCTION: SHH360 0x82d3b508
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnFront, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnFront; c.Blend(sq_idx_Smog_Death_OnFront, 0, 10, false); } else { c.Blend(sq_idx_Smog_OnFront_RecoverFast, 0, 10, false); }) // FUNCTION: SHH 0x109ed340 // FUNCTION: SHH360 0x82d3b510





	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnFront, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ed3b0 // FUNCTION: SHH360 0x82d3b580
SCRIPT_SEQUENCE_TICK(seq_Smog_R_OnFront, char_script_Smog) // FUNCTION: SHH 0x109ed3d0 // FUNCTION: SHH360 0x82d3b588

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R_OnFront) // FUNCTION: SHH360 0x82d43bf0



short sq_idx_Smog_R_OnBack;
SCRIPT_SEQUENCE(seq_Smog_R_OnBack, char_script_Smog, "Smog_R_OnBack", sq_idx_Smog_R_OnBack) // FUNCTION: SHH 0x109ed400 // FUNCTION: SHH360 0x82d43c40

SCRIPT_SEQUENCE_INIT(seq_Smog_R_OnBack) // FUNCTION: SHH 0x109ed450 // FUNCTION: SHH360 0x82d40488
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_HitReaction_V1";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_R_OnBack) // FUNCTION: SHH 0x109ed4a0 // FUNCTION: SHH360 0x82d404c8
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ed560 // FUNCTION: SHH360 0x82d3b590
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!(c.Health_GetPoints() > 0.0f)) { c.tSmokeDeathShutoffTimer = 100; }) // FUNCTION: SHH 0x109ed580 // FUNCTION: SHH360 0x82d3b598


	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnBack; c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false); } else { c.Blend(sq_idx_Smog_OnBack_RecoverFast, 0, 10, false); }) // FUNCTION: SHH 0x109ed5c0 // FUNCTION: SHH360 0x82d3b5e8





	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack, char_script_Smog, TFrameRangeCondition condition(0, 65, -1), ) // FUNCTION: SHH 0x109ed630 // FUNCTION: SHH360 0x82d3b658
SCRIPT_SEQUENCE_TICK(seq_Smog_R_OnBack, char_script_Smog) // FUNCTION: SHH 0x109ed650 // FUNCTION: SHH360 0x82d3b660

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R_OnBack) // FUNCTION: SHH360 0x82d43ca8



short sq_idx_Smog_R_OnBack_Variant;
SCRIPT_SEQUENCE(seq_Smog_R_OnBack_Variant, char_script_Smog, "Smog_R_OnBack_Variant", sq_idx_Smog_R_OnBack_Variant) // FUNCTION: SHH 0x109ed680 // FUNCTION: SHH360 0x82d43cf8

SCRIPT_SEQUENCE_INIT(seq_Smog_R_OnBack_Variant) // FUNCTION: SHH 0x109ed6d0 // FUNCTION: SHH360 0x82d405a8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_HitReaction_V2";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_R_OnBack_Variant) // FUNCTION: SHH 0x109ed720 // FUNCTION: SHH360 0x82d405e8
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack_Variant, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ed7c0 // FUNCTION: SHH360 0x82d3b668
	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack_Variant, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.sDeath = sq_idx_Smog_Death_OnBack; c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false); } else { c.Blend(sq_idx_Smog_OnBack_RecoverFast, 0, 10, false); }) // FUNCTION: SHH 0x109ed7e0 // FUNCTION: SHH360 0x82d3b670





	SCRIPT_SEQUENCE_EVENT(seq_Smog_R_OnBack_Variant, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ed850 // FUNCTION: SHH360 0x82d3b6e0
SCRIPT_SEQUENCE_TICK(seq_Smog_R_OnBack_Variant, char_script_Smog) // FUNCTION: SHH 0x109ed870 // FUNCTION: SHH360 0x82d3b6e8

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_R_OnBack_Variant) // FUNCTION: SHH360 0x82d43d60










short sq_idx_Smog_Death_OnFront;
SCRIPT_SEQUENCE(seq_Smog_Death_OnFront, char_script_Smog, "Smog_Death_OnFront", sq_idx_Smog_Death_OnFront) // FUNCTION: SHH 0x109ed8a0 // FUNCTION: SHH360 0x82d43db0

SCRIPT_SEQUENCE_INIT(seq_Smog_Death_OnFront) // FUNCTION: SHH 0x109ed8f0 // FUNCTION: SHH360 0x82d406a8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnFront_Death";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Death_OnFront) // FUNCTION: SHH 0x109ed930 // FUNCTION: SHH360 0x82d406e0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnFront, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109eda10 // FUNCTION: SHH360 0x82d3b6f0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnFront, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109eda30 // FUNCTION: SHH360 0x82d3b6f8
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnFront, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109eda50 // FUNCTION: SHH360 0x82d3b708
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnFront, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x109eda70 // FUNCTION: SHH360 0x82d3b718


	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnFront, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109edaa0 // FUNCTION: SHH360 0x82d3b730
SCRIPT_SEQUENCE_TICK(seq_Smog_Death_OnFront, char_script_Smog) // FUNCTION: SHH 0x109edac0 // FUNCTION: SHH360 0x82d3b738

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Death_OnFront) // FUNCTION: SHH360 0x82d43e18



short sq_idx_Smog_Death_OnBack;
SCRIPT_SEQUENCE(seq_Smog_Death_OnBack, char_script_Smog, "Smog_Death_OnBack", sq_idx_Smog_Death_OnBack) // FUNCTION: SHH 0x109edaf0 // FUNCTION: SHH360 0x82d43e68

SCRIPT_SEQUENCE_INIT(seq_Smog_Death_OnBack) // FUNCTION: SHH 0x109edb40 // FUNCTION: SHH360 0x82d407d0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_OnBack_Death";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Death_OnBack) // FUNCTION: SHH 0x109edb80 // FUNCTION: SHH360 0x82d40808
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnBack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109edc60 // FUNCTION: SHH360 0x82d3b740
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109edc80 // FUNCTION: SHH360 0x82d3b748
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109edca0 // FUNCTION: SHH360 0x82d3b758
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x109edcc0 // FUNCTION: SHH360 0x82d3b768


	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_OnBack, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109edcf0 // FUNCTION: SHH360 0x82d3b780
SCRIPT_SEQUENCE_TICK(seq_Smog_Death_OnBack, char_script_Smog) // FUNCTION: SHH 0x109edd10 // FUNCTION: SHH360 0x82d3b788

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Death_OnBack) // FUNCTION: SHH360 0x82d43ed0




short sq_idx_Smog_Death_FallBack;
SCRIPT_SEQUENCE(seq_Smog_Death_FallBack, char_script_Smog, "Smog_Death_FallBack", sq_idx_Smog_Death_FallBack) // FUNCTION: SHH 0x109edd40 // FUNCTION: SHH360 0x82d43f20

SCRIPT_SEQUENCE_INIT(seq_Smog_Death_FallBack) // FUNCTION: SHH 0x109edd90 // FUNCTION: SHH360 0x82d408f8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "Smog_Death_FallBack";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Death_FallBack) // FUNCTION: SHH 0x109eddd0 // FUNCTION: SHH360 0x82d40930
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallBack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ede90 // FUNCTION: SHH360 0x82d3b790
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109edeb0 // FUNCTION: SHH360 0x82d3b798
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallBack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109eded0 // FUNCTION: SHH360 0x82d3b7a8
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallBack, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109edef0 // FUNCTION: SHH360 0x82d3b7b8
SCRIPT_SEQUENCE_TICK(seq_Smog_Death_FallBack, char_script_Smog) // FUNCTION: SHH 0x109edf10 // FUNCTION: SHH360 0x82d3b7c0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Death_FallBack) // FUNCTION: SHH360 0x82d43f88



short sq_idx_Smog_Death_FallForward;
SCRIPT_SEQUENCE(seq_Smog_Death_FallForward, char_script_Smog, "Smog_Death_FallForward", sq_idx_Smog_Death_FallForward) // FUNCTION: SHH 0x109edf40 // FUNCTION: SHH360 0x82d43fd8

SCRIPT_SEQUENCE_INIT(seq_Smog_Death_FallForward) // FUNCTION: SHH 0x109edf90 // FUNCTION: SHH360 0x82d40a08
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "Smog_Death_FallForward";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Death_FallForward) // FUNCTION: SHH 0x109edfd0 // FUNCTION: SHH360 0x82d40a40
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallForward, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ee090 // FUNCTION: SHH360 0x82d3b7c8
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallForward, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109ee0b0 // FUNCTION: SHH360 0x82d3b7d0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallForward, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109ee0d0 // FUNCTION: SHH360 0x82d3b7e0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Death_FallForward, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109ee0f0 // FUNCTION: SHH360 0x82d3b7f0
SCRIPT_SEQUENCE_TICK(seq_Smog_Death_FallForward, char_script_Smog) // FUNCTION: SHH 0x109ee110 // FUNCTION: SHH360 0x82d3b7f8

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Death_FallForward) // FUNCTION: SHH360 0x82d44040









short sq_idx_Alex_Finisher_Smog_Knife_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, "Alex_Finisher_Smog_Knife_GR", sq_idx_Alex_Finisher_Smog_Knife_GR) // FUNCTION: SHH 0x109ee140 // FUNCTION: SHH360 0x82d44090

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Smog_Knife_GR) // FUNCTION: SHH 0x109ee190 // FUNCTION: SHH360 0x82d40b18
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GR_ALX_Knife_SMG_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Smog_Knife_GR) // FUNCTION: SHH 0x109ee1f0 // FUNCTION: SHH360 0x82d40b68
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ee4c0 // FUNCTION: SHH360 0x82d3b800
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);

		c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x109ee4e0 // FUNCTION: SHH360 0x82d3b808
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x109ee530 // FUNCTION: SHH360 0x82d3b870


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);
		c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x109ee560 // FUNCTION: SHH360 0x82d3b888
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(0, 56, -1), ) // FUNCTION: SHH 0x109ee5a0 // FUNCTION: SHH360 0x82d3b8e8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(57, 57, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("KnifeKillStart"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109ee5c0 // FUNCTION: SHH360 0x82d3b8f0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(58, 79, -1), ) // FUNCTION: SHH 0x109ee6b0 // FUNCTION: SHH360 0x82d3b980
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(80, 80, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("KnifeKillHold"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109ee6d0 // FUNCTION: SHH360 0x82d3b988

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(81, 99, -1), ) // FUNCTION: SHH 0x109ee7c0 // FUNCTION: SHH360 0x82d3ba18
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(100, 100, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("KnifeKillFinish"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109ee7e0 // FUNCTION: SHH360 0x82d3ba20

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog, TFrameRangeCondition condition(101, -1, -1), ) // FUNCTION: SHH 0x109ee8d0 // FUNCTION: SHH360 0x82d3bab0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Smog_Knife_GR, char_script_Smog) // FUNCTION: SHH 0x109ee8f0 // FUNCTION: SHH360 0x82d3bab8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Smog_Knife_GR) // FUNCTION: SHH360 0x82d440f8



short sq_idx_Alex_Finisher_Smog_Pipe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, "Alex_Finisher_Smog_Pipe_GR", sq_idx_Alex_Finisher_Smog_Pipe_GR) // FUNCTION: SHH 0x109ee920 // FUNCTION: SHH360 0x82d44148

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Smog_Pipe_GR) // FUNCTION: SHH 0x109ee970 // FUNCTION: SHH360 0x82d40e00
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GR_ALX_Pipe_SMG_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Smog_Pipe_GR) // FUNCTION: SHH 0x109ee9d0 // FUNCTION: SHH360 0x82d40e50
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109eeca0 // FUNCTION: SHH360 0x82d3bac0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);

		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x109eecc0 // FUNCTION: SHH360 0x82d3bac8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x109eed10 // FUNCTION: SHH360 0x82d3bb30


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);
		c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x109eed40 // FUNCTION: SHH360 0x82d3bb48
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(0, 46, -1), ) // FUNCTION: SHH 0x109eed80 // FUNCTION: SHH360 0x82d3bba8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(47, 47, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("PipeKillStart"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109eeda0 // FUNCTION: SHH360 0x82d3bbb0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(48, 99, -1), ) // FUNCTION: SHH 0x109eee90 // FUNCTION: SHH360 0x82d3bc40
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(100, 100, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("PipeKillHold"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109eeeb0 // FUNCTION: SHH360 0x82d3bc48

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(101, 199, -1), ) // FUNCTION: SHH 0x109eefa0 // FUNCTION: SHH360 0x82d3bcd8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(200, 200, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("PipeKillFinish"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109eefc0 // FUNCTION: SHH360 0x82d3bce0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog, TFrameRangeCondition condition(201, -1, -1), ) // FUNCTION: SHH 0x109ef0b0 // FUNCTION: SHH360 0x82d3bd70
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Smog_Pipe_GR, char_script_Smog) // FUNCTION: SHH 0x109ef0d0 // FUNCTION: SHH360 0x82d3bd78

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Smog_Pipe_GR) // FUNCTION: SHH360 0x82d441b0



short sq_idx_Alex_Finisher_Smog_Axe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, "Alex_Finisher_Smog_Axe_GR", sq_idx_Alex_Finisher_Smog_Axe_GR) // FUNCTION: SHH 0x109ef100 // FUNCTION: SHH360 0x82d44200

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Smog_Axe_GR) // FUNCTION: SHH 0x109ef150 // FUNCTION: SHH360 0x82d410e8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GR_ALX_Axe_SMG_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Smog_Axe_GR) // FUNCTION: SHH 0x109ef1b0 // FUNCTION: SHH360 0x82d41138
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ef3d0 // FUNCTION: SHH360 0x82d3bd80
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);

		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x109ef3f0 // FUNCTION: SHH360 0x82d3bd88
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x109ef440 // FUNCTION: SHH360 0x82d3bdf0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);
		c.Blend(sq_idx_Smog_Death_OnBack, 0, 10, false);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x109ef470 // FUNCTION: SHH360 0x82d3be08
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TFrameRangeCondition condition(0, 41, -1), ) // FUNCTION: SHH 0x109ef4b0 // FUNCTION: SHH360 0x82d3be68
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TFrameRangeCondition condition(42, 42, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("AxeKillStart"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109ef4d0 // FUNCTION: SHH360 0x82d3be70

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TFrameRangeCondition condition(43, 134, -1), ) // FUNCTION: SHH 0x109ef5c0 // FUNCTION: SHH360 0x82d3bf00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TFrameRangeCondition condition(135, 135, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("AxeKillFinish"), TIDStringLiteral("bind_LLung"));) // FUNCTION: SHH 0x109ef5e0 // FUNCTION: SHH360 0x82d3bf08

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog, TFrameRangeCondition condition(136, -1, -1), ) // FUNCTION: SHH 0x109ef6d0 // FUNCTION: SHH360 0x82d3bf98
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Smog_Axe_GR, char_script_Smog) // FUNCTION: SHH 0x109ef6f0 // FUNCTION: SHH360 0x82d3bfa0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Smog_Axe_GR) // FUNCTION: SHH360 0x82d44268



short sq_idx_Saw_HeavyEnder_Smog_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog, "Saw_HeavyEnder_Smog_GR", sq_idx_Saw_HeavyEnder_Smog_GR) // FUNCTION: SHH 0x109ef720 // FUNCTION: SHH360 0x82d442b8

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Smog_GR) // FUNCTION: SHH 0x109ef770 // FUNCTION: SHH360 0x82d41338
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_smg_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Smog_GR) // FUNCTION: SHH 0x109ef7c0 // FUNCTION: SHH360 0x82d41378
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ef8a0 // FUNCTION: SHH360 0x82d3bfa8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine2")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine2")); } c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x109ef8c0 // FUNCTION: SHH360 0x82d3bfb0









	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine2")); c.Damage_Kill();) // FUNCTION: SHH 0x109efaa0 // FUNCTION: SHH360 0x82d3c0f0



	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109efba0 // FUNCTION: SHH360 0x82d3c188
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109efbd0 // FUNCTION: SHH360 0x82d3c1d0
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Smog_GR, char_script_Smog) // FUNCTION: SHH 0x109efbf0 // FUNCTION: SHH360 0x82d3c1d8

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Smog_GR) // FUNCTION: SHH360 0x82d44320

// FUNCTION: SHH360 0x831bd5e8 static ??__Eseq_Smog_R1_Leg_Left_inst@seq_Smog_R1_Leg_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd660 static ??__Eseq_Smog_R1_Leg_Right_inst@seq_Smog_R1_Leg_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd6d8 static ??__Eseq_Smog_R1_High_Back_inst@seq_Smog_R1_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd750 static ??__Eseq_Smog_R1_High_Front_inst@seq_Smog_R1_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd7c8 static ??__Eseq_Smog_R1_High_Front_Up_inst@seq_Smog_R1_High_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd840 static ??__Eseq_Smog_R1_High_Front_Down_inst@seq_Smog_R1_High_Front_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd8b8 static ??__Eseq_Smog_R1_High_Front_Left_inst@seq_Smog_R1_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd930 static ??__Eseq_Smog_R1_High_Front_Right_inst@seq_Smog_R1_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd9a8 static ??__Eseq_Smog_R1_Mid_Back_inst@seq_Smog_R1_Mid_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bda20 static ??__Eseq_Smog_R1_Mid_Front_inst@seq_Smog_R1_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bda98 static ??__Eseq_Smog_R1_Mid_Front_Left_inst@seq_Smog_R1_Mid_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bdb10 static ??__Eseq_Smog_R1_Mid_Front_Right_inst@seq_Smog_R1_Mid_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bdb88 static ??__Eseq_Smog_R1_Mid_Left_inst@seq_Smog_R1_Mid_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bdc00 static ??__Eseq_Smog_R1_Mid_Right_inst@seq_Smog_R1_Mid_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bdc78 static ??__Eseq_Smog_R2_High_Back_inst@seq_Smog_R2_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bdcf0 static ??__Eseq_Smog_R2_High_Front_inst@seq_Smog_R2_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bdd68 static ??__Eseq_Smog_R2_High_Front_Up_inst@seq_Smog_R2_High_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bdde0 static ??__Eseq_Smog_R2_High_Front_Down_inst@seq_Smog_R2_High_Front_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bde58 static ??__Eseq_Smog_R2_High_Front_Left_inst@seq_Smog_R2_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bded0 static ??__Eseq_Smog_R2_High_Front_Right_inst@seq_Smog_R2_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bdf48 static ??__Eseq_Smog_R2_High_Left_inst@seq_Smog_R2_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bdfc0 static ??__Eseq_Smog_R2_High_Right_inst@seq_Smog_R2_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be038 static ??__Eseq_Smog_R2_Mid_Back_inst@seq_Smog_R2_Mid_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be0b0 static ??__Eseq_Smog_R2_Mid_Front_inst@seq_Smog_R2_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be128 static ??__Eseq_Smog_R2_Mid_Front_Up_inst@seq_Smog_R2_Mid_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be1a0 static ??__Eseq_Smog_R2_Mid_Left_inst@seq_Smog_R2_Mid_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be218 static ??__Eseq_Smog_R2_Mid_Right_inst@seq_Smog_R2_Mid_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be290 static ??__Eseq_Smog_R2_Leg_Left_inst@seq_Smog_R2_Leg_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be308 static ??__Eseq_Smog_R2_Leg_Right_inst@seq_Smog_R2_Leg_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be380 static ??__Eseq_Smog_R3_High_Back_inst@seq_Smog_R3_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be3f8 static ??__Eseq_Smog_R3_High_Front_inst@seq_Smog_R3_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be470 static ??__Eseq_Smog_R3_High_Front_Up_inst@seq_Smog_R3_High_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be4e8 static ??__Eseq_Smog_R3_High_Front_Down_inst@seq_Smog_R3_High_Front_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be560 static ??__Eseq_Smog_R3_High_Front_Left_inst@seq_Smog_R3_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be5d8 static ??__Eseq_Smog_R3_High_Front_Right_inst@seq_Smog_R3_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be650 static ??__Eseq_Smog_R3_High_Left_inst@seq_Smog_R3_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be6c8 static ??__Eseq_Smog_R3_High_Right_inst@seq_Smog_R3_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be740 static ??__Eseq_Smog_R3_Legs_inst@seq_Smog_R3_Legs_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be7b8 static ??__Eseq_Smog_R3_Mid_Back_inst@seq_Smog_R3_Mid_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be830 static ??__Eseq_Smog_R3_Mid_Front_inst@seq_Smog_R3_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be8a8 static ??__Eseq_Smog_R3_Mid_Front_Left_inst@seq_Smog_R3_Mid_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be920 static ??__Eseq_Smog_R3_Mid_Front_Right_inst@seq_Smog_R3_Mid_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831be998 static ??__Eseq_Smog_R3_Mid_Left_inst@seq_Smog_R3_Mid_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bea10 static ??__Eseq_Smog_R3_Mid_Right_inst@seq_Smog_R3_Mid_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bea88 static ??__Eseq_Smog_R4_Back_inst@seq_Smog_R4_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831beb00 static ??__Eseq_Smog_R4_Front_inst@seq_Smog_R4_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831beb78 static ??__Eseq_Smog_Saw_React_inst@seq_Smog_Saw_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bebf0 static ??__Eseq_Smog_Stunned_inst@seq_Smog_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bec68 static ??__Eseq_Smog_OnFront_inst@seq_Smog_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bece0 static ??__Eseq_Smog_OnBack_inst@seq_Smog_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bed58 static ??__Eseq_Smog_OnBack_Variant_inst@seq_Smog_OnBack_Variant_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bedd0 static ??__Eseq_Smog_OnFront_Recover_inst@seq_Smog_OnFront_Recover_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bee48 static ??__Eseq_Smog_OnBack_Recover_inst@seq_Smog_OnBack_Recover_namespace@@YAXXZ
// FUNCTION: SHH360 0x831beec0 static ??__Eseq_Smog_OnFront_RecoverFast_inst@seq_Smog_OnFront_RecoverFast_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bef38 static ??__Eseq_Smog_OnBack_RecoverFast_inst@seq_Smog_OnBack_RecoverFast_namespace@@YAXXZ
// FUNCTION: SHH360 0x831befb0 static ??__Eseq_Smog_R_OnFront_inst@seq_Smog_R_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf028 static ??__Eseq_Smog_R_OnBack_inst@seq_Smog_R_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf0a0 static ??__Eseq_Smog_R_OnBack_Variant_inst@seq_Smog_R_OnBack_Variant_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf118 static ??__Eseq_Smog_Death_OnFront_inst@seq_Smog_Death_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf190 static ??__Eseq_Smog_Death_OnBack_inst@seq_Smog_Death_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf208 static ??__Eseq_Smog_Death_FallBack_inst@seq_Smog_Death_FallBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf280 static ??__Eseq_Smog_Death_FallForward_inst@seq_Smog_Death_FallForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf2f8 static ??__Eseq_Alex_Finisher_Smog_Knife_GR_inst@seq_Alex_Finisher_Smog_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf370 static ??__Eseq_Alex_Finisher_Smog_Pipe_GR_inst@seq_Alex_Finisher_Smog_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf3e8 static ??__Eseq_Alex_Finisher_Smog_Axe_GR_inst@seq_Alex_Finisher_Smog_Axe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bf460 static ??__Eseq_Saw_HeavyEnder_Smog_GR_inst@seq_Saw_HeavyEnder_Smog_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7618 static ??__Fseq_Smog_R1_Leg_Left_inst@seq_Smog_R1_Leg_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7670 static ??__Fseq_Smog_R1_Leg_Right_inst@seq_Smog_R1_Leg_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f76c8 static ??__Fseq_Smog_R1_High_Back_inst@seq_Smog_R1_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7720 static ??__Fseq_Smog_R1_High_Front_inst@seq_Smog_R1_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7778 static ??__Fseq_Smog_R1_High_Front_Up_inst@seq_Smog_R1_High_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f77d0 static ??__Fseq_Smog_R1_High_Front_Down_inst@seq_Smog_R1_High_Front_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7828 static ??__Fseq_Smog_R1_High_Front_Left_inst@seq_Smog_R1_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7880 static ??__Fseq_Smog_R1_High_Front_Right_inst@seq_Smog_R1_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f78d8 static ??__Fseq_Smog_R1_Mid_Back_inst@seq_Smog_R1_Mid_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7930 static ??__Fseq_Smog_R1_Mid_Front_inst@seq_Smog_R1_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7988 static ??__Fseq_Smog_R1_Mid_Front_Left_inst@seq_Smog_R1_Mid_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f79e0 static ??__Fseq_Smog_R1_Mid_Front_Right_inst@seq_Smog_R1_Mid_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7a38 static ??__Fseq_Smog_R1_Mid_Left_inst@seq_Smog_R1_Mid_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7a90 static ??__Fseq_Smog_R1_Mid_Right_inst@seq_Smog_R1_Mid_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7ae8 static ??__Fseq_Smog_R2_High_Back_inst@seq_Smog_R2_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7b40 static ??__Fseq_Smog_R2_High_Front_inst@seq_Smog_R2_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7b98 static ??__Fseq_Smog_R2_High_Front_Up_inst@seq_Smog_R2_High_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7bf0 static ??__Fseq_Smog_R2_High_Front_Down_inst@seq_Smog_R2_High_Front_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7c48 static ??__Fseq_Smog_R2_High_Front_Left_inst@seq_Smog_R2_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7ca0 static ??__Fseq_Smog_R2_High_Front_Right_inst@seq_Smog_R2_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7cf8 static ??__Fseq_Smog_R2_High_Left_inst@seq_Smog_R2_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7d50 static ??__Fseq_Smog_R2_High_Right_inst@seq_Smog_R2_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7da8 static ??__Fseq_Smog_R2_Mid_Back_inst@seq_Smog_R2_Mid_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7e00 static ??__Fseq_Smog_R2_Mid_Front_inst@seq_Smog_R2_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7e58 static ??__Fseq_Smog_R2_Mid_Front_Up_inst@seq_Smog_R2_Mid_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7eb0 static ??__Fseq_Smog_R2_Mid_Left_inst@seq_Smog_R2_Mid_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7f08 static ??__Fseq_Smog_R2_Mid_Right_inst@seq_Smog_R2_Mid_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7f60 static ??__Fseq_Smog_R2_Leg_Left_inst@seq_Smog_R2_Leg_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7fb8 static ??__Fseq_Smog_R2_Leg_Right_inst@seq_Smog_R2_Leg_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8010 static ??__Fseq_Smog_R3_High_Back_inst@seq_Smog_R3_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8068 static ??__Fseq_Smog_R3_High_Front_inst@seq_Smog_R3_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f80c0 static ??__Fseq_Smog_R3_High_Front_Up_inst@seq_Smog_R3_High_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8118 static ??__Fseq_Smog_R3_High_Front_Down_inst@seq_Smog_R3_High_Front_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8170 static ??__Fseq_Smog_R3_High_Front_Left_inst@seq_Smog_R3_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f81c8 static ??__Fseq_Smog_R3_High_Front_Right_inst@seq_Smog_R3_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8220 static ??__Fseq_Smog_R3_High_Left_inst@seq_Smog_R3_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8278 static ??__Fseq_Smog_R3_High_Right_inst@seq_Smog_R3_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f82d0 static ??__Fseq_Smog_R3_Legs_inst@seq_Smog_R3_Legs_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8328 static ??__Fseq_Smog_R3_Mid_Back_inst@seq_Smog_R3_Mid_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8380 static ??__Fseq_Smog_R3_Mid_Front_inst@seq_Smog_R3_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f83d8 static ??__Fseq_Smog_R3_Mid_Front_Left_inst@seq_Smog_R3_Mid_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8430 static ??__Fseq_Smog_R3_Mid_Front_Right_inst@seq_Smog_R3_Mid_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8488 static ??__Fseq_Smog_R3_Mid_Left_inst@seq_Smog_R3_Mid_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f84e0 static ??__Fseq_Smog_R3_Mid_Right_inst@seq_Smog_R3_Mid_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8538 static ??__Fseq_Smog_R4_Back_inst@seq_Smog_R4_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8590 static ??__Fseq_Smog_R4_Front_inst@seq_Smog_R4_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f85e8 static ??__Fseq_Smog_Saw_React_inst@seq_Smog_Saw_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8640 static ??__Fseq_Smog_Stunned_inst@seq_Smog_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8698 static ??__Fseq_Smog_OnFront_inst@seq_Smog_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f86f0 static ??__Fseq_Smog_OnBack_inst@seq_Smog_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8748 static ??__Fseq_Smog_OnBack_Variant_inst@seq_Smog_OnBack_Variant_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f87a0 static ??__Fseq_Smog_OnFront_Recover_inst@seq_Smog_OnFront_Recover_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f87f8 static ??__Fseq_Smog_OnBack_Recover_inst@seq_Smog_OnBack_Recover_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8850 static ??__Fseq_Smog_OnFront_RecoverFast_inst@seq_Smog_OnFront_RecoverFast_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f88a8 static ??__Fseq_Smog_OnBack_RecoverFast_inst@seq_Smog_OnBack_RecoverFast_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8900 static ??__Fseq_Smog_R_OnFront_inst@seq_Smog_R_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8958 static ??__Fseq_Smog_R_OnBack_inst@seq_Smog_R_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f89b0 static ??__Fseq_Smog_R_OnBack_Variant_inst@seq_Smog_R_OnBack_Variant_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8a08 static ??__Fseq_Smog_Death_OnFront_inst@seq_Smog_Death_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8a60 static ??__Fseq_Smog_Death_OnBack_inst@seq_Smog_Death_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8ab8 static ??__Fseq_Smog_Death_FallBack_inst@seq_Smog_Death_FallBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8b10 static ??__Fseq_Smog_Death_FallForward_inst@seq_Smog_Death_FallForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8b68 static ??__Fseq_Alex_Finisher_Smog_Knife_GR_inst@seq_Alex_Finisher_Smog_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8bc0 static ??__Fseq_Alex_Finisher_Smog_Pipe_GR_inst@seq_Alex_Finisher_Smog_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8c18 static ??__Fseq_Alex_Finisher_Smog_Axe_GR_inst@seq_Alex_Finisher_Smog_Axe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f8c70 static ??__Fseq_Saw_HeavyEnder_Smog_GR_inst@seq_Saw_HeavyEnder_Smog_GR_namespace@@YAXXZ
