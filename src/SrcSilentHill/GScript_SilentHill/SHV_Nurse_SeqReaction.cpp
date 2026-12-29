// SHV_Nurse_SeqReaction.cpp
#include "SHV_NurseCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"














































































































short sq_idx_Nurse_R1_Hit_Front;
SCRIPT_SEQUENCE(seq_Nurse_R1_Hit_Front, char_script_Nurse, "Nurse_R1_Hit_Front", sq_idx_Nurse_R1_Hit_Front) SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_Hit_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R1_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_Hit_Front) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Front, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Front, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_Hit_Front, char_script_Nurse) SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_Hit_Front) short sq_idx_Nurse_R1_Hit_Left; // FUNCTION: SHH 0x10a33570 // FUNCTION: SHH 0x10a335c0 // FUNCTION: SHH 0x10a33600 // FUNCTION: SHH 0x10a336e0 // FUNCTION: SHH 0x10a33700 // FUNCTION: SHH 0x10a33780 // FUNCTION: SHH 0x10a337a0 // FUNCTION: SHH 0x10a337d0 // FUNCTION: SHH 0x10a337f0 // FUNCTION: SHH360 0x82d79f18 // FUNCTION: SHH360 0x82d74138 // FUNCTION: SHH360 0x82d74170 // FUNCTION: SHH360 0x82d719c8 // FUNCTION: SHH360 0x82d719d0 // FUNCTION: SHH360 0x82d71a68 // FUNCTION: SHH360 0x82d71a70 // FUNCTION: SHH360 0x82d71ab0 // FUNCTION: SHH360 0x82d71ab8 // FUNCTION: SHH360 0x82d78098
SCRIPT_SEQUENCE(seq_Nurse_R1_Hit_Left, char_script_Nurse, "Nurse_R1_Hit_Left", sq_idx_Nurse_R1_Hit_Left) SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_Hit_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R1_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_Hit_Left) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Left, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Left, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_Hit_Left, char_script_Nurse) SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_Hit_Left) short sq_idx_Nurse_R1_Hit_Right; // FUNCTION: SHH 0x10a33820 // FUNCTION: SHH 0x10a33870 // FUNCTION: SHH 0x10a338b0 // FUNCTION: SHH 0x10a33990 // FUNCTION: SHH 0x10a339b0 // FUNCTION: SHH 0x10a33a30 // FUNCTION: SHH 0x10a33a50 // FUNCTION: SHH 0x10a33a80 // FUNCTION: SHH 0x10a33aa0 // FUNCTION: SHH360 0x82d780e8 // FUNCTION: SHH360 0x82d74260 // FUNCTION: SHH360 0x82d74298 // FUNCTION: SHH360 0x82d71ac0 // FUNCTION: SHH360 0x82d71ac8 // FUNCTION: SHH360 0x82d71b60 // FUNCTION: SHH360 0x82d71b68 // FUNCTION: SHH360 0x82d71ba8 // FUNCTION: SHH360 0x82d71bb0 // FUNCTION: SHH360 0x82d78150
SCRIPT_SEQUENCE(seq_Nurse_R1_Hit_Right, char_script_Nurse, "Nurse_R1_Hit_Right", sq_idx_Nurse_R1_Hit_Right) SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_Hit_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R1_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_Hit_Right) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Right, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_Right, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_Hit_Right, char_script_Nurse) SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_Hit_Right) // FUNCTION: SHH 0x10a33ad0 // FUNCTION: SHH 0x10a33b20 // FUNCTION: SHH 0x10a33b60 // FUNCTION: SHH 0x10a33c40 // FUNCTION: SHH 0x10a33c60 // FUNCTION: SHH 0x10a33ce0 // FUNCTION: SHH 0x10a33d00 // FUNCTION: SHH 0x10a33d30 // FUNCTION: SHH 0x10a33d50 // FUNCTION: SHH360 0x82d781a0 // FUNCTION: SHH360 0x82d74388 // FUNCTION: SHH360 0x82d743c0 // FUNCTION: SHH360 0x82d71bb8 // FUNCTION: SHH360 0x82d71bc0 // FUNCTION: SHH360 0x82d71c58 // FUNCTION: SHH360 0x82d71c60 // FUNCTION: SHH360 0x82d71ca0 // FUNCTION: SHH360 0x82d71ca8 // FUNCTION: SHH360 0x82d78208
short sq_idx_Nurse_R2_Hit_Front;
SCRIPT_SEQUENCE(seq_Nurse_R2_Hit_Front, char_script_Nurse, "Nurse_R2_Hit_Front", sq_idx_Nurse_R2_Hit_Front) SCRIPT_SEQUENCE_INIT(seq_Nurse_R2_Hit_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R2_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R2_Hit_Front) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Front, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Front, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R2_Hit_Front, char_script_Nurse) if (c.Sequence_GetTick(0) > 20 && c.InReactionForAmountOfTime(2.0f) && c.Target_IsSqCat(_sqcat_heavyAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R2_Hit_Front) short sq_idx_Nurse_R2_Hit_Right; // FUNCTION: SHH 0x10a33d80 // FUNCTION: SHH 0x10a33dd0 // FUNCTION: SHH 0x10a33e10 // FUNCTION: SHH 0x10a33ef0 // FUNCTION: SHH 0x10a33f10 // FUNCTION: SHH 0x10a33f90 // FUNCTION: SHH 0x10a33fb0 // FUNCTION: SHH 0x10a33fe0 // FUNCTION: SHH 0x10a34000 // FUNCTION: SHH360 0x82d78258 // FUNCTION: SHH360 0x82d744b0 // FUNCTION: SHH360 0x82d744e8 // FUNCTION: SHH360 0x82d71cb0 // FUNCTION: SHH360 0x82d71cb8 // FUNCTION: SHH360 0x82d71d50 // FUNCTION: SHH360 0x82d71d58 // FUNCTION: SHH360 0x82d71d98 // FUNCTION: SHH360 0x82d71da0 // FUNCTION: SHH360 0x82d782c0
SCRIPT_SEQUENCE(seq_Nurse_R2_Hit_Right, char_script_Nurse, "Nurse_R2_Hit_Right", sq_idx_Nurse_R2_Hit_Right) SCRIPT_SEQUENCE_INIT(seq_Nurse_R2_Hit_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R2_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R2_Hit_Right) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Right, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Right, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R2_Hit_Right, char_script_Nurse) if (c.Sequence_GetTick(0) > 20 && c.InReactionForAmountOfTime(2.0f) && c.Target_IsSqCat(_sqcat_heavyAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R2_Hit_Right) short sq_idx_Nurse_R2_Hit_Left; // FUNCTION: SHH 0x10a340b0 // FUNCTION: SHH 0x10a34100 // FUNCTION: SHH 0x10a34140 // FUNCTION: SHH 0x10a34220 // FUNCTION: SHH 0x10a34240 // FUNCTION: SHH 0x10a342c0 // FUNCTION: SHH 0x10a342e0 // FUNCTION: SHH 0x10a34310 // FUNCTION: SHH 0x10a34330 // FUNCTION: SHH360 0x82d78310 // FUNCTION: SHH360 0x82d745d8 // FUNCTION: SHH360 0x82d74610 // FUNCTION: SHH360 0x82d71e80 // FUNCTION: SHH360 0x82d71e88 // FUNCTION: SHH360 0x82d71f20 // FUNCTION: SHH360 0x82d71f28 // FUNCTION: SHH360 0x82d71f68 // FUNCTION: SHH360 0x82d71f70 // FUNCTION: SHH360 0x82d78378
SCRIPT_SEQUENCE(seq_Nurse_R2_Hit_Left, char_script_Nurse, "Nurse_R2_Hit_Left", sq_idx_Nurse_R2_Hit_Left) SCRIPT_SEQUENCE_INIT(seq_Nurse_R2_Hit_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R2_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R2_Hit_Left) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Left, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Left, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R2_Hit_Left, char_script_Nurse) if (c.Sequence_GetTick(0) > 20 && c.InReactionForAmountOfTime(2.0f) && c.Target_IsSqCat(_sqcat_heavyAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R2_Hit_Left) short sq_idx_Nurse_R2_Hit_Back; // FUNCTION: SHH 0x10a343e0 // FUNCTION: SHH 0x10a34430 // FUNCTION: SHH 0x10a34470 // FUNCTION: SHH 0x10a34550 // FUNCTION: SHH 0x10a34570 // FUNCTION: SHH 0x10a345f0 // FUNCTION: SHH 0x10a34610 // FUNCTION: SHH 0x10a34640 // FUNCTION: SHH 0x10a34660 // FUNCTION: SHH360 0x82d783c8 // FUNCTION: SHH360 0x82d74700 // FUNCTION: SHH360 0x82d74738 // FUNCTION: SHH360 0x82d72050 // FUNCTION: SHH360 0x82d72058 // FUNCTION: SHH360 0x82d720f0 // FUNCTION: SHH360 0x82d720f8 // FUNCTION: SHH360 0x82d72138 // FUNCTION: SHH360 0x82d72140 // FUNCTION: SHH360 0x82d78430
SCRIPT_SEQUENCE(seq_Nurse_R2_Hit_Back, char_script_Nurse, "Nurse_R2_Hit_Back", sq_idx_Nurse_R2_Hit_Back) SCRIPT_SEQUENCE_INIT(seq_Nurse_R2_Hit_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R2_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R2_Hit_Back) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Back, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Back, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Back, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Back, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R2_Hit_Back, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R2_Hit_Back, char_script_Nurse) if (c.Sequence_GetTick(0) > 20 && c.InReactionForAmountOfTime(2.0f) && c.Target_IsSqCat(_sqcat_heavyAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R2_Hit_Back) // FUNCTION: SHH 0x10a34710 // FUNCTION: SHH 0x10a34760 // FUNCTION: SHH 0x10a347a0 // FUNCTION: SHH 0x10a34880 // FUNCTION: SHH 0x10a348a0 // FUNCTION: SHH 0x10a34920 // FUNCTION: SHH 0x10a34940 // FUNCTION: SHH 0x10a34970 // FUNCTION: SHH 0x10a34990 // FUNCTION: SHH360 0x82d78480 // FUNCTION: SHH360 0x82d74828 // FUNCTION: SHH360 0x82d74860 // FUNCTION: SHH360 0x82d72220 // FUNCTION: SHH360 0x82d72228 // FUNCTION: SHH360 0x82d722c0 // FUNCTION: SHH360 0x82d722c8 // FUNCTION: SHH360 0x82d72308 // FUNCTION: SHH360 0x82d72310 // FUNCTION: SHH360 0x82d784e8
short sq_idx_Nurse_R3_Hit_Front;
SCRIPT_SEQUENCE(seq_Nurse_R3_Hit_Front, char_script_Nurse, "Nurse_R3_Hit_Front", sq_idx_Nurse_R3_Hit_Front) SCRIPT_SEQUENCE_INIT(seq_Nurse_R3_Hit_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R3_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R3_Hit_Front) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R3_Hit_Front, char_script_Nurse) if (c.Sequence_GetTick(0) > 35 && c.InReactionForAmountOfTime(3.0f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R3_Hit_Front) short sq_idx_Nurse_R3_Hit_Right; // FUNCTION: SHH 0x10a34a40 // FUNCTION: SHH 0x10a34a90 // FUNCTION: SHH 0x10a34ad0 // FUNCTION: SHH 0x10a34bb0 // FUNCTION: SHH 0x10a34bd0 // FUNCTION: SHH 0x10a34c50 // FUNCTION: SHH 0x10a34c70 // FUNCTION: SHH 0x10a34ca0 // FUNCTION: SHH 0x10a34cc0 // FUNCTION: SHH360 0x82d78538 // FUNCTION: SHH360 0x82d74950 // FUNCTION: SHH360 0x82d74988 // FUNCTION: SHH360 0x82d723f0 // FUNCTION: SHH360 0x82d723f8 // FUNCTION: SHH360 0x82d72490 // FUNCTION: SHH360 0x82d72498 // FUNCTION: SHH360 0x82d724d8 // FUNCTION: SHH360 0x82d724e0 // FUNCTION: SHH360 0x82d785a0
SCRIPT_SEQUENCE(seq_Nurse_R3_Hit_Right, char_script_Nurse, "Nurse_R3_Hit_Right", sq_idx_Nurse_R3_Hit_Right) SCRIPT_SEQUENCE_INIT(seq_Nurse_R3_Hit_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R3_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R3_Hit_Right) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R3_Hit_Right, char_script_Nurse) if (c.Sequence_GetTick(0) > 35 && c.InReactionForAmountOfTime(3.0f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R3_Hit_Right) short sq_idx_Nurse_R3_Hit_Left; // FUNCTION: SHH 0x10a34d70 // FUNCTION: SHH 0x10a34dc0 // FUNCTION: SHH 0x10a34e00 // FUNCTION: SHH 0x10a34ee0 // FUNCTION: SHH 0x10a34f00 // FUNCTION: SHH 0x10a34f80 // FUNCTION: SHH 0x10a34fa0 // FUNCTION: SHH 0x10a34fd0 // FUNCTION: SHH 0x10a34ff0 // FUNCTION: SHH360 0x82d785f0 // FUNCTION: SHH360 0x82d74a78 // FUNCTION: SHH360 0x82d74ab0 // FUNCTION: SHH360 0x82d725c0 // FUNCTION: SHH360 0x82d725c8 // FUNCTION: SHH360 0x82d72660 // FUNCTION: SHH360 0x82d72668 // FUNCTION: SHH360 0x82d726a8 // FUNCTION: SHH360 0x82d726b0 // FUNCTION: SHH360 0x82d78658
SCRIPT_SEQUENCE(seq_Nurse_R3_Hit_Left, char_script_Nurse, "Nurse_R3_Hit_Left", sq_idx_Nurse_R3_Hit_Left) SCRIPT_SEQUENCE_INIT(seq_Nurse_R3_Hit_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NRS_R3_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R3_Hit_Left) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left, char_script_Nurse, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.bNurseM13) { c.Anim_SetSpeed(1.3f, 0); }) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Random_BuddyTrans(); c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Nurse_R3_Hit_Left, char_script_Nurse) if (c.Sequence_GetTick(0) > 35 && c.InReactionForAmountOfTime(3.0f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.AI_Blend(true, sq_idx_Nurse_SliceRight, 0, 10, false, 24); if (!c.IsMap("M01_Nightmare")) { c.AI_Blend(true, sq_idx_Nurse_WalkF_Attack, 0, 10, false, 24); } } SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R3_Hit_Left) // FUNCTION: SHH 0x10a350a0 // FUNCTION: SHH 0x10a350f0 // FUNCTION: SHH 0x10a35130 // FUNCTION: SHH 0x10a35210 // FUNCTION: SHH 0x10a35230 // FUNCTION: SHH 0x10a352b0 // FUNCTION: SHH 0x10a352d0 // FUNCTION: SHH 0x10a35300 // FUNCTION: SHH 0x10a35320 // FUNCTION: SHH360 0x82d786a8 // FUNCTION: SHH360 0x82d74ba0 // FUNCTION: SHH360 0x82d74bd8 // FUNCTION: SHH360 0x82d72790 // FUNCTION: SHH360 0x82d72798 // FUNCTION: SHH360 0x82d72830 // FUNCTION: SHH360 0x82d72838 // FUNCTION: SHH360 0x82d72878 // FUNCTION: SHH360 0x82d72880 // FUNCTION: SHH360 0x82d78710



short sq_idx_Nurse_R3_Hit_Front_Stunned;
SCRIPT_SEQUENCE(seq_Nurse_R3_Hit_Front_Stunned, char_script_Nurse, "Nurse_R3_Hit_Front_Stunned", sq_idx_Nurse_R3_Hit_Front_Stunned) // FUNCTION: SHH 0x10a353d0 // FUNCTION: SHH360 0x82d78760

SCRIPT_SEQUENCE_INIT(seq_Nurse_R3_Hit_Front_Stunned) // FUNCTION: SHH 0x10a35420 // FUNCTION: SHH360 0x82d74cc8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R3_HighF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R3_Hit_Front_Stunned) // FUNCTION: SHH 0x10a35460 // FUNCTION: SHH360 0x82d74d00
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front_Stunned, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a35520 // FUNCTION: SHH360 0x82d72960

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false);) // FUNCTION: SHH 0x10a35540 // FUNCTION: SHH360 0x82d72968


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned, 5, 5, false);) // FUNCTION: SHH 0x10a35580 // FUNCTION: SHH360 0x82d72990


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Front_Stunned, char_script_Nurse, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10a355b0 // FUNCTION: SHH360 0x82d729b0
SCRIPT_SEQUENCE_TICK(seq_Nurse_R3_Hit_Front_Stunned, char_script_Nurse) // FUNCTION: SHH 0x10a355d0 // FUNCTION: SHH360 0x82d729b8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R3_Hit_Front_Stunned) // FUNCTION: SHH360 0x82d787c8



short sq_idx_Nurse_R3_Hit_Left_Stunned;
SCRIPT_SEQUENCE(seq_Nurse_R3_Hit_Left_Stunned, char_script_Nurse, "Nurse_R3_Hit_Left_Stunned", sq_idx_Nurse_R3_Hit_Left_Stunned) // FUNCTION: SHH 0x10a35600 // FUNCTION: SHH360 0x82d78818

SCRIPT_SEQUENCE_INIT(seq_Nurse_R3_Hit_Left_Stunned) // FUNCTION: SHH 0x10a35650 // FUNCTION: SHH360 0x82d74de0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R3_HighFL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R3_Hit_Left_Stunned) // FUNCTION: SHH 0x10a35690 // FUNCTION: SHH360 0x82d74e18
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left_Stunned, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a35750 // FUNCTION: SHH360 0x82d729c0

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false);) // FUNCTION: SHH 0x10a35770 // FUNCTION: SHH360 0x82d729c8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned, 5, 5, false);) // FUNCTION: SHH 0x10a357b0 // FUNCTION: SHH360 0x82d729f0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Left_Stunned, char_script_Nurse, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10a357e0 // FUNCTION: SHH360 0x82d72a10
SCRIPT_SEQUENCE_TICK(seq_Nurse_R3_Hit_Left_Stunned, char_script_Nurse) // FUNCTION: SHH 0x10a35800 // FUNCTION: SHH360 0x82d72a18

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R3_Hit_Left_Stunned) // FUNCTION: SHH360 0x82d78880



short sq_idx_Nurse_R3_Hit_Right_Stunned;
SCRIPT_SEQUENCE(seq_Nurse_R3_Hit_Right_Stunned, char_script_Nurse, "Nurse_R3_Hit_Right_Stunned", sq_idx_Nurse_R3_Hit_Right_Stunned) // FUNCTION: SHH 0x10a35830 // FUNCTION: SHH360 0x82d788d0

SCRIPT_SEQUENCE_INIT(seq_Nurse_R3_Hit_Right_Stunned) // FUNCTION: SHH 0x10a35880 // FUNCTION: SHH360 0x82d74ef8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R3_HighFR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R3_Hit_Right_Stunned) // FUNCTION: SHH 0x10a358c0 // FUNCTION: SHH360 0x82d74f30
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right_Stunned, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a35980 // FUNCTION: SHH360 0x82d72a20

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false);) // FUNCTION: SHH 0x10a359a0 // FUNCTION: SHH360 0x82d72a28


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned, 5, 5, false);) // FUNCTION: SHH 0x10a359e0 // FUNCTION: SHH360 0x82d72a50


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R3_Hit_Right_Stunned, char_script_Nurse, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10a35a10 // FUNCTION: SHH360 0x82d72a70
SCRIPT_SEQUENCE_TICK(seq_Nurse_R3_Hit_Right_Stunned, char_script_Nurse) // FUNCTION: SHH 0x10a35a30 // FUNCTION: SHH360 0x82d72a78

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R3_Hit_Right_Stunned) // FUNCTION: SHH360 0x82d78938


short sq_idx_Nurse_R1_Hit_LegR;
SCRIPT_SEQUENCE(seq_Nurse_R1_Hit_LegR, char_script_Nurse, "Nurse_R1_Hit_LegR", sq_idx_Nurse_R1_Hit_LegR) // FUNCTION: SHH 0x10a35a60 // FUNCTION: SHH360 0x82d78988

SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_Hit_LegR) // FUNCTION: SHH 0x10a35ab0 // FUNCTION: SHH360 0x82d75010
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R1_LegR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_Hit_LegR) // FUNCTION: SHH 0x10a35af0 // FUNCTION: SHH360 0x82d75048
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a35bd0 // FUNCTION: SHH360 0x82d72a80
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.bRightLegHit = true;) // FUNCTION: SHH 0x10a35bf0 // FUNCTION: SHH360 0x82d72a88



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bRightLegHit = false;) // FUNCTION: SHH 0x10a35c30 // FUNCTION: SHH360 0x82d72ae0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a35c50 // FUNCTION: SHH360 0x82d72af0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegR, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a35c80 // FUNCTION: SHH360 0x82d72b00
SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_Hit_LegR, char_script_Nurse) // FUNCTION: SHH 0x10a35ca0 // FUNCTION: SHH360 0x82d72b08

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_Hit_LegR) // FUNCTION: SHH360 0x82d789f0



short sq_idx_Nurse_R1_Hit_LegL;
SCRIPT_SEQUENCE(seq_Nurse_R1_Hit_LegL, char_script_Nurse, "Nurse_R1_Hit_LegL", sq_idx_Nurse_R1_Hit_LegL) // FUNCTION: SHH 0x10a35cd0 // FUNCTION: SHH360 0x82d78a40

SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_Hit_LegL) // FUNCTION: SHH 0x10a35d20 // FUNCTION: SHH360 0x82d75138
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R1_LegL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_Hit_LegL) // FUNCTION: SHH 0x10a35d60 // FUNCTION: SHH360 0x82d75170
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegL, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a35e40 // FUNCTION: SHH360 0x82d72b10
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.bLeftLegHit = true;) // FUNCTION: SHH 0x10a35e60 // FUNCTION: SHH360 0x82d72b18



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bLeftLegHit = false;) // FUNCTION: SHH 0x10a35ea0 // FUNCTION: SHH360 0x82d72b70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a35ec0 // FUNCTION: SHH360 0x82d72b80


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_Hit_LegL, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a35ef0 // FUNCTION: SHH360 0x82d72b90
SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_Hit_LegL, char_script_Nurse) // FUNCTION: SHH 0x10a35f10 // FUNCTION: SHH360 0x82d72b98

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_Hit_LegL) // FUNCTION: SHH360 0x82d78aa8


short sq_idx_Nurse_R1_StunnedF;
SCRIPT_SEQUENCE(seq_Nurse_R1_StunnedF, char_script_Nurse, "Nurse_R1_StunnedF", sq_idx_Nurse_R1_StunnedF) // FUNCTION: SHH 0x10a35f40 // FUNCTION: SHH360 0x82d78af8

SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_StunnedF) // FUNCTION: SHH 0x10a35f90 // FUNCTION: SHH360 0x82d75260
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R1_StunnedF";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_StunnedF) // FUNCTION: SHH 0x10a35fe0 // FUNCTION: SHH360 0x82d752a8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedF, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a36080 // FUNCTION: SHH360 0x82d72ba0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a360a0 // FUNCTION: SHH360 0x82d72ba8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedF, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a360d0 // FUNCTION: SHH360 0x82d72bc8
SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_StunnedF, char_script_Nurse) // FUNCTION: SHH 0x10a360f0 // FUNCTION: SHH360 0x82d72bd0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_StunnedF) // FUNCTION: SHH360 0x82d78b60



short sq_idx_Nurse_R1_StunnedB;
SCRIPT_SEQUENCE(seq_Nurse_R1_StunnedB, char_script_Nurse, "Nurse_R1_StunnedB", sq_idx_Nurse_R1_StunnedB) // FUNCTION: SHH 0x10a36120 // FUNCTION: SHH360 0x82d78bb0

SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_StunnedB) // FUNCTION: SHH 0x10a36170 // FUNCTION: SHH360 0x82d75368
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R1_StunnedB";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_StunnedB) // FUNCTION: SHH 0x10a361c0 // FUNCTION: SHH360 0x82d753b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedB, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a36260 // FUNCTION: SHH360 0x82d72bd8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a36280 // FUNCTION: SHH360 0x82d72be0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedB, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a362b0 // FUNCTION: SHH360 0x82d72c00
SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_StunnedB, char_script_Nurse) // FUNCTION: SHH 0x10a362d0 // FUNCTION: SHH360 0x82d72c08

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_StunnedB) // FUNCTION: SHH360 0x82d78c18



short sq_idx_Nurse_R1_StunnedL;
SCRIPT_SEQUENCE(seq_Nurse_R1_StunnedL, char_script_Nurse, "Nurse_R1_StunnedL", sq_idx_Nurse_R1_StunnedL) // FUNCTION: SHH 0x10a36300 // FUNCTION: SHH360 0x82d78c68

SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_StunnedL) // FUNCTION: SHH 0x10a36350 // FUNCTION: SHH360 0x82d75470
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R1_StunnedL";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_StunnedL) // FUNCTION: SHH 0x10a363a0 // FUNCTION: SHH360 0x82d754b8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedL, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a36460 // FUNCTION: SHH360 0x82d72c10
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false);) // FUNCTION: SHH 0x10a36480 // FUNCTION: SHH360 0x82d72c18


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a364c0 // FUNCTION: SHH360 0x82d72c40


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedL, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a364f0 // FUNCTION: SHH360 0x82d72c60
SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_StunnedL, char_script_Nurse) // FUNCTION: SHH 0x10a36510 // FUNCTION: SHH360 0x82d72c68

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_StunnedL) // FUNCTION: SHH360 0x82d78cd0



short sq_idx_Nurse_R1_StunnedR;
SCRIPT_SEQUENCE(seq_Nurse_R1_StunnedR, char_script_Nurse, "Nurse_R1_StunnedR", sq_idx_Nurse_R1_StunnedR) // FUNCTION: SHH 0x10a36540 // FUNCTION: SHH360 0x82d78d20

SCRIPT_SEQUENCE_INIT(seq_Nurse_R1_StunnedR) // FUNCTION: SHH 0x10a36590 // FUNCTION: SHH360 0x82d75590
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R1_StunnedR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R1_StunnedR) // FUNCTION: SHH 0x10a365e0 // FUNCTION: SHH360 0x82d755d8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a36680 // FUNCTION: SHH360 0x82d72c70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a366a0 // FUNCTION: SHH360 0x82d72c78


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R1_StunnedR, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a366d0 // FUNCTION: SHH360 0x82d72c98
SCRIPT_SEQUENCE_TICK(seq_Nurse_R1_StunnedR, char_script_Nurse) // FUNCTION: SHH 0x10a366f0 // FUNCTION: SHH360 0x82d72ca0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R1_StunnedR) // FUNCTION: SHH360 0x82d78d88



short sq_idx_Nurse_R4_StunnedF;
SCRIPT_SEQUENCE(seq_Nurse_R4_StunnedF, char_script_Nurse, "Nurse_R4_StunnedF", sq_idx_Nurse_R4_StunnedF) // FUNCTION: SHH 0x10a36720 // FUNCTION: SHH360 0x82d78dd8

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_StunnedF) // FUNCTION: SHH 0x10a36770 // FUNCTION: SHH360 0x82d75698
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R4_StunnedF";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_StunnedF) // FUNCTION: SHH 0x10a367c0 // FUNCTION: SHH360 0x82d756e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a369e0 // FUNCTION: SHH360 0x82d72ca8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;
		c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a36a00 // FUNCTION: SHH360 0x82d72cb0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a36a40 // FUNCTION: SHH360 0x82d72cd0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x10a36a80 // FUNCTION: SHH360 0x82d72cf0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a36ae0 // FUNCTION: SHH360 0x82d72d28
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a36b00 // FUNCTION: SHH360 0x82d72d30



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TFrameRangeCondition condition(6, 19, -1), ) // FUNCTION: SHH 0x10a36b30 // FUNCTION: SHH360 0x82d72d78
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a36b50 // FUNCTION: SHH360 0x82d72d80


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedF, char_script_Nurse, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x10a36b80 // FUNCTION: SHH360 0x82d72d98
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_StunnedF, char_script_Nurse) // FUNCTION: SHH 0x10a36ba0 // FUNCTION: SHH360 0x82d72da0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_StunnedF) // FUNCTION: SHH360 0x82d78e40



short sq_idx_Nurse_R4_StunnedL;
SCRIPT_SEQUENCE(seq_Nurse_R4_StunnedL, char_script_Nurse, "Nurse_R4_StunnedL", sq_idx_Nurse_R4_StunnedL) // FUNCTION: SHH 0x10a36bd0 // FUNCTION: SHH360 0x82d78e90

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_StunnedL) // FUNCTION: SHH 0x10a36c20 // FUNCTION: SHH360 0x82d758e0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R4_StunnedL";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_StunnedL) // FUNCTION: SHH 0x10a36c70 // FUNCTION: SHH360 0x82d75928
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a36e90 // FUNCTION: SHH360 0x82d72da8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a36eb0 // FUNCTION: SHH360 0x82d72db0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a36f10 // FUNCTION: SHH360 0x82d72e20


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x10a36f50 // FUNCTION: SHH360 0x82d72e40





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a36fb0 // FUNCTION: SHH360 0x82d72e78
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a36fd0 // FUNCTION: SHH360 0x82d72e80



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TFrameRangeCondition condition(6, 16, -1), ) // FUNCTION: SHH 0x10a37000 // FUNCTION: SHH360 0x82d72ec8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TFrameRangeCondition condition(17, 17, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a37020 // FUNCTION: SHH360 0x82d72ed0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedL, char_script_Nurse, TFrameRangeCondition condition(18, -1, -1), ) // FUNCTION: SHH 0x10a37050 // FUNCTION: SHH360 0x82d72ee8
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_StunnedL, char_script_Nurse) // FUNCTION: SHH 0x10a37070 // FUNCTION: SHH360 0x82d72ef0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_StunnedL) // FUNCTION: SHH360 0x82d78ef8



short sq_idx_Nurse_R4_StunnedR;
SCRIPT_SEQUENCE(seq_Nurse_R4_StunnedR, char_script_Nurse, "Nurse_R4_StunnedR", sq_idx_Nurse_R4_StunnedR) // FUNCTION: SHH 0x10a370a0 // FUNCTION: SHH360 0x82d78f48

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_StunnedR) // FUNCTION: SHH 0x10a370f0 // FUNCTION: SHH360 0x82d75b28
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R4_StunnedR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_StunnedR) // FUNCTION: SHH 0x10a37140 // FUNCTION: SHH360 0x82d75b70
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a37360 // FUNCTION: SHH360 0x82d72ef8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a37380 // FUNCTION: SHH360 0x82d72f00





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a373e0 // FUNCTION: SHH360 0x82d72f70


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x10a37420 // FUNCTION: SHH360 0x82d72f90





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a37480 // FUNCTION: SHH360 0x82d72fc8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a374a0 // FUNCTION: SHH360 0x82d72fd0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TFrameRangeCondition condition(6, 17, -1), ) // FUNCTION: SHH 0x10a374d0 // FUNCTION: SHH360 0x82d73018
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TFrameRangeCondition condition(18, 18, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a374f0 // FUNCTION: SHH360 0x82d73020


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedR, char_script_Nurse, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x10a37520 // FUNCTION: SHH360 0x82d73038
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_StunnedR, char_script_Nurse) // FUNCTION: SHH 0x10a37540 // FUNCTION: SHH360 0x82d73040

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_StunnedR) // FUNCTION: SHH360 0x82d78fb0



short sq_idx_Nurse_R4_StunnedB;
SCRIPT_SEQUENCE(seq_Nurse_R4_StunnedB, char_script_Nurse, "Nurse_R4_StunnedB", sq_idx_Nurse_R4_StunnedB) // FUNCTION: SHH 0x10a37570 // FUNCTION: SHH360 0x82d79000

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_StunnedB) // FUNCTION: SHH 0x10a375c0 // FUNCTION: SHH360 0x82d75d70
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_R4_StunnedB";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_StunnedB) // FUNCTION: SHH 0x10a37610 // FUNCTION: SHH360 0x82d75db8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a37830 // FUNCTION: SHH360 0x82d73048
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a37850 // FUNCTION: SHH360 0x82d73050





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a378b0 // FUNCTION: SHH360 0x82d730c0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x10a378f0 // FUNCTION: SHH360 0x82d730e0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a37950 // FUNCTION: SHH360 0x82d73118
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a37970 // FUNCTION: SHH360 0x82d73120



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TFrameRangeCondition condition(6, 11, -1), ) // FUNCTION: SHH 0x10a379a0 // FUNCTION: SHH360 0x82d73168
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TFrameRangeCondition condition(12, 12, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a379c0 // FUNCTION: SHH360 0x82d73170


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_StunnedB, char_script_Nurse, TFrameRangeCondition condition(13, -1, -1), ) // FUNCTION: SHH 0x10a379f0 // FUNCTION: SHH360 0x82d73188
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_StunnedB, char_script_Nurse) // FUNCTION: SHH 0x10a37a10 // FUNCTION: SHH360 0x82d73190

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_StunnedB) // FUNCTION: SHH360 0x82d79068



short sq_idx_Nurse_Stunned;
SCRIPT_SEQUENCE(seq_Nurse_Stunned, char_script_Nurse, "Nurse_Stunned", sq_idx_Nurse_Stunned) // FUNCTION: SHH 0x10a37a40 // FUNCTION: SHH360 0x82d790b8

SCRIPT_SEQUENCE_INIT(seq_Nurse_Stunned) // FUNCTION: SHH 0x10a37a90 // FUNCTION: SHH360 0x82d75fb8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_stunned_f_trans";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Stunned) // FUNCTION: SHH 0x10a37ad0 // FUNCTION: SHH360 0x82d75ff0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a37ca0 // FUNCTION: SHH360 0x82d73198
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x10a37cc0 // FUNCTION: SHH360 0x82d731a0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a37d10 // FUNCTION: SHH360 0x82d73210


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned_Idle, 0, 10, false);) // FUNCTION: SHH 0x10a37d40 // FUNCTION: SHH360 0x82d73228


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TFrameRangeCondition condition(0, 10, -1), c.Rotate_FaceTarget(c.stalkTarget, 100.0f, 0, 0.0f);) // FUNCTION: SHH 0x10a37d70 // FUNCTION: SHH360 0x82d73248


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TFrameRangeCondition condition(11, 40, -1), ) // FUNCTION: SHH 0x10a37db0 // FUNCTION: SHH360 0x82d73268
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TFrameRangeCondition condition(41, 41, 0),
		c.CurSequence_SetCategory(38, true, -1);

		c.GrowingBound_Enable(false, 0, 0.1f);) SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned, char_script_Nurse, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10a37dd0 // FUNCTION: SHH 0x10a37e10 // FUNCTION: SHH360 0x82d73270 // FUNCTION: SHH360 0x82d732c8
SCRIPT_SEQUENCE_TICK(seq_Nurse_Stunned, char_script_Nurse) // FUNCTION: SHH 0x10a37e30 // FUNCTION: SHH360 0x82d732d0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Stunned) // FUNCTION: SHH360 0x82d79120



short sq_idx_Nurse_Stunned_Idle;
SCRIPT_SEQUENCE(seq_Nurse_Stunned_Idle, char_script_Nurse, "Nurse_Stunned_Idle", sq_idx_Nurse_Stunned_Idle) // FUNCTION: SHH 0x10a37e60 // FUNCTION: SHH360 0x82d79170

SCRIPT_SEQUENCE_INIT(seq_Nurse_Stunned_Idle) // FUNCTION: SHH 0x10a37eb0 // FUNCTION: SHH360 0x82d761a8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_stunned_idle";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Stunned_Idle) // FUNCTION: SHH 0x10a37f00 // FUNCTION: SHH360 0x82d761f0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Idle, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a37fc0 // FUNCTION: SHH360 0x82d732d8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Idle, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Stun_Change(50.0f);) // FUNCTION: SHH 0x10a37fe0 // FUNCTION: SHH360 0x82d732e0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Idle, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_Stunned_Getup, 0, 10, false);) // FUNCTION: SHH 0x10a38010 // FUNCTION: SHH360 0x82d732f0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Idle, char_script_Nurse, TFrameRangeCondition condition(0, 60, -1), ) // FUNCTION: SHH 0x10a38040 // FUNCTION: SHH360 0x82d73310
SCRIPT_SEQUENCE_TICK(seq_Nurse_Stunned_Idle, char_script_Nurse) // FUNCTION: SHH 0x10a38060 // FUNCTION: SHH360 0x82d73318

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Stunned_Idle) // FUNCTION: SHH360 0x82d791d8


short sq_idx_Nurse_Stunned_Getup;
SCRIPT_SEQUENCE(seq_Nurse_Stunned_Getup, char_script_Nurse, "Nurse_Stunned_Getup", sq_idx_Nurse_Stunned_Getup) // FUNCTION: SHH 0x10a38090 // FUNCTION: SHH360 0x82d79228

SCRIPT_SEQUENCE_INIT(seq_Nurse_Stunned_Getup) // FUNCTION: SHH 0x10a380e0 // FUNCTION: SHH360 0x82d762d0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_stunned_idle_trans";
	m_speed = 2.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Stunned_Getup) // FUNCTION: SHH 0x10a38120 // FUNCTION: SHH360 0x82d76308
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Getup, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a381c0 // FUNCTION: SHH360 0x82d73320
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Getup, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a381e0 // FUNCTION: SHH360 0x82d73328


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Stunned_Getup, char_script_Nurse, TFrameRangeCondition condition(-1, 25, -1), ) // FUNCTION: SHH 0x10a38210 // FUNCTION: SHH360 0x82d73338
SCRIPT_SEQUENCE_TICK(seq_Nurse_Stunned_Getup, char_script_Nurse) // FUNCTION: SHH 0x10a38230 // FUNCTION: SHH360 0x82d73340

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Stunned_Getup) // FUNCTION: SHH360 0x82d79290



short sq_idx_Nurse_R4_HighF;
SCRIPT_SEQUENCE(seq_Nurse_R4_HighF, char_script_Nurse, "Nurse_R4_HighF", sq_idx_Nurse_R4_HighF) // FUNCTION: SHH 0x10a38260 // FUNCTION: SHH360 0x82d792e0

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_HighF) // FUNCTION: SHH 0x10a382b0 // FUNCTION: SHH360 0x82d763d0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_HighF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_HighF) // FUNCTION: SHH 0x10a382f0 // FUNCTION: SHH360 0x82d76408
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a38510 // FUNCTION: SHH360 0x82d73348
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;
		c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a38530 // FUNCTION: SHH360 0x82d73350


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a38570 // FUNCTION: SHH360 0x82d73370


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x10a385b0 // FUNCTION: SHH360 0x82d73390





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a38610 // FUNCTION: SHH360 0x82d733c8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a38630 // FUNCTION: SHH360 0x82d733d0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TFrameRangeCondition condition(6, 30, -1), ) // FUNCTION: SHH 0x10a38660 // FUNCTION: SHH360 0x82d73418
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TFrameRangeCondition condition(31, 31, 0),
		c.CurSequence_SetCategory(14, true, -1);
		c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a38680 // FUNCTION: SHH360 0x82d73420
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighF, char_script_Nurse, TFrameRangeCondition condition(32, -1, -1), ) // FUNCTION: SHH 0x10a386c0 // FUNCTION: SHH360 0x82d73478
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_HighF, char_script_Nurse) // FUNCTION: SHH 0x10a386e0 // FUNCTION: SHH360 0x82d73480

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_HighF) // FUNCTION: SHH360 0x82d79348



short sq_idx_Nurse_R4_HighL;
SCRIPT_SEQUENCE(seq_Nurse_R4_HighL, char_script_Nurse, "Nurse_R4_HighL", sq_idx_Nurse_R4_HighL) // FUNCTION: SHH 0x10a38710 // FUNCTION: SHH360 0x82d79398

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_HighL) // FUNCTION: SHH 0x10a38760 // FUNCTION: SHH360 0x82d76608
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_HighFL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_HighL) // FUNCTION: SHH 0x10a387a0 // FUNCTION: SHH360 0x82d76640
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a389c0 // FUNCTION: SHH360 0x82d73488
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;
		c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a389e0 // FUNCTION: SHH360 0x82d73490


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a38a20 // FUNCTION: SHH360 0x82d734b0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x10a38a60 // FUNCTION: SHH360 0x82d734d0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a38ac0 // FUNCTION: SHH360 0x82d73508
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a38ae0 // FUNCTION: SHH360 0x82d73510



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TFrameRangeCondition condition(6, 30, -1), ) // FUNCTION: SHH 0x10a38b10 // FUNCTION: SHH360 0x82d73558
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TFrameRangeCondition condition(31, 31, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a38b30 // FUNCTION: SHH360 0x82d73560


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighL, char_script_Nurse, TFrameRangeCondition condition(32, -1, -1), ) // FUNCTION: SHH 0x10a38b60 // FUNCTION: SHH360 0x82d73578
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_HighL, char_script_Nurse) // FUNCTION: SHH 0x10a38b80 // FUNCTION: SHH360 0x82d73580
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_HighL) // FUNCTION: SHH360 0x82d79400



short sq_idx_Nurse_R4_HighR;
SCRIPT_SEQUENCE(seq_Nurse_R4_HighR, char_script_Nurse, "Nurse_R4_HighR", sq_idx_Nurse_R4_HighR) // FUNCTION: SHH 0x10a38bc0 // FUNCTION: SHH360 0x82d79450

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_HighR) // FUNCTION: SHH 0x10a38c10 // FUNCTION: SHH360 0x82d76840
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_HighFR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_HighR) // FUNCTION: SHH 0x10a38c50 // FUNCTION: SHH360 0x82d76878
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a38e70 // FUNCTION: SHH360 0x82d735c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a38e90 // FUNCTION: SHH360 0x82d735c8





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a38ef0 // FUNCTION: SHH360 0x82d73638


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x10a38f30 // FUNCTION: SHH360 0x82d73658





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a38f90 // FUNCTION: SHH360 0x82d73690
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a38fb0 // FUNCTION: SHH360 0x82d73698



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TFrameRangeCondition condition(6, 30, -1), ) // FUNCTION: SHH 0x10a38fe0 // FUNCTION: SHH360 0x82d736e0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TFrameRangeCondition condition(31, 31, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a39000 // FUNCTION: SHH360 0x82d736e8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighR, char_script_Nurse, TFrameRangeCondition condition(32, -1, -1), ) // FUNCTION: SHH 0x10a39030 // FUNCTION: SHH360 0x82d73700
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_HighR, char_script_Nurse) // FUNCTION: SHH 0x10a39050 // FUNCTION: SHH360 0x82d73708
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_HighR) // FUNCTION: SHH360 0x82d794b8



short sq_idx_Nurse_R4_LowF;
SCRIPT_SEQUENCE(seq_Nurse_R4_LowF, char_script_Nurse, "Nurse_R4_LowF", sq_idx_Nurse_R4_LowF) // FUNCTION: SHH 0x10a39090 // FUNCTION: SHH360 0x82d79508

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_LowF) // FUNCTION: SHH 0x10a390e0 // FUNCTION: SHH360 0x82d76a78
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_LowF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_LowF) // FUNCTION: SHH 0x10a39120 // FUNCTION: SHH360 0x82d76ab0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a39340 // FUNCTION: SHH360 0x82d73748
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a39360 // FUNCTION: SHH360 0x82d73750





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a393c0 // FUNCTION: SHH360 0x82d737c0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x10a39400 // FUNCTION: SHH360 0x82d737e0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a39460 // FUNCTION: SHH360 0x82d73818
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a39480 // FUNCTION: SHH360 0x82d73820



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TFrameRangeCondition condition(6, 27, -1), ) // FUNCTION: SHH 0x10a394b0 // FUNCTION: SHH360 0x82d73868
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TFrameRangeCondition condition(28, 28, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a394d0 // FUNCTION: SHH360 0x82d73870


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF, char_script_Nurse, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10a39500 // FUNCTION: SHH360 0x82d73888
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_LowF, char_script_Nurse) // FUNCTION: SHH 0x10a39520 // FUNCTION: SHH360 0x82d73890

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_LowF) // FUNCTION: SHH360 0x82d79570




short sq_idx_Nurse_R4_LowF_Death;
SCRIPT_SEQUENCE(seq_Nurse_R4_LowF_Death, char_script_Nurse, "Nurse_R4_LowF_Death", sq_idx_Nurse_R4_LowF_Death) // FUNCTION: SHH 0x10a39550 // FUNCTION: SHH360 0x82d795c0

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_LowF_Death) // FUNCTION: SHH 0x10a395a0 // FUNCTION: SHH360 0x82d76cb0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_LowF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_LowF_Death) // FUNCTION: SHH 0x10a395e0 // FUNCTION: SHH360 0x82d76ce8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a39760 // FUNCTION: SHH360 0x82d73898
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a39780 // FUNCTION: SHH360 0x82d738a0




	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a397d0 // FUNCTION: SHH360 0x82d73908


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false);) // FUNCTION: SHH 0x10a39800 // FUNCTION: SHH360 0x82d73920



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TFrameRangeCondition condition(0, 27, -1), ) // FUNCTION: SHH 0x10a39830 // FUNCTION: SHH360 0x82d73940
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TFrameRangeCondition condition(28, 28, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a39850 // FUNCTION: SHH360 0x82d73948


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowF_Death, char_script_Nurse, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10a39880 // FUNCTION: SHH360 0x82d73960
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_LowF_Death, char_script_Nurse) // FUNCTION: SHH 0x10a398a0 // FUNCTION: SHH360 0x82d73968

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_LowF_Death) // FUNCTION: SHH360 0x82d79628




short sq_idx_Nurse_R4_HighB;
SCRIPT_SEQUENCE(seq_Nurse_R4_HighB, char_script_Nurse, "Nurse_R4_HighB", sq_idx_Nurse_R4_HighB) // FUNCTION: SHH 0x10a398d0 // FUNCTION: SHH360 0x82d79678

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_HighB) // FUNCTION: SHH 0x10a39920 // FUNCTION: SHH360 0x82d76e58
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_HighB";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_HighB) // FUNCTION: SHH 0x10a39960 // FUNCTION: SHH360 0x82d76e90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a39b80 // FUNCTION: SHH360 0x82d73970
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a39ba0 // FUNCTION: SHH360 0x82d73978





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a39c00 // FUNCTION: SHH360 0x82d739e8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x10a39c40 // FUNCTION: SHH360 0x82d73a08






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a39ca0 // FUNCTION: SHH360 0x82d73a40
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a39cc0 // FUNCTION: SHH360 0x82d73a48



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TFrameRangeCondition condition(6, 23, -1), ) // FUNCTION: SHH 0x10a39cf0 // FUNCTION: SHH360 0x82d73a90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TFrameRangeCondition condition(24, 24, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a39d10 // FUNCTION: SHH360 0x82d73a98


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_HighB, char_script_Nurse, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10a39d40 // FUNCTION: SHH360 0x82d73ab0
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_HighB, char_script_Nurse) // FUNCTION: SHH 0x10a39d60 // FUNCTION: SHH360 0x82d73ab8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_HighB) // FUNCTION: SHH360 0x82d796e0


short sq_idx_Nurse_R4_Splat;
SCRIPT_SEQUENCE(seq_Nurse_R4_Splat, char_script_Nurse, "Nurse_R4_Splat", sq_idx_Nurse_R4_Splat) // FUNCTION: SHH 0x10a39d90 // FUNCTION: SHH360 0x82d79730

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_Splat) // FUNCTION: SHH 0x10a39de0 // FUNCTION: SHH360 0x82d77090
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_HighFD";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_Splat) // FUNCTION: SHH 0x10a39e20 // FUNCTION: SHH360 0x82d770c8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3a040 // FUNCTION: SHH360 0x82d73ac0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a3a060 // FUNCTION: SHH360 0x82d73ac8





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3a0c0 // FUNCTION: SHH360 0x82d73b38


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x10a3a100 // FUNCTION: SHH360 0x82d73b58





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a3a160 // FUNCTION: SHH360 0x82d73b90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a3a180 // FUNCTION: SHH360 0x82d73b98



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TFrameRangeCondition condition(6, 23, -1), ) // FUNCTION: SHH 0x10a3a1b0 // FUNCTION: SHH360 0x82d73be0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TFrameRangeCondition condition(24, 24, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3a1d0 // FUNCTION: SHH360 0x82d73be8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_Splat, char_script_Nurse, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10a3a200 // FUNCTION: SHH360 0x82d73c00
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_Splat, char_script_Nurse) // FUNCTION: SHH 0x10a3a220 // FUNCTION: SHH360 0x82d73c08

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_Splat) // FUNCTION: SHH360 0x82d79798


short sq_idx_Nurse_R4_LowB;
SCRIPT_SEQUENCE(seq_Nurse_R4_LowB, char_script_Nurse, "Nurse_R4_LowB", sq_idx_Nurse_R4_LowB) // FUNCTION: SHH 0x10a3a250 // FUNCTION: SHH360 0x82d797e8

SCRIPT_SEQUENCE_INIT(seq_Nurse_R4_LowB) // FUNCTION: SHH 0x10a3a2a0 // FUNCTION: SHH360 0x82d772c8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "NRS_R4_LowB";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_R4_LowB) // FUNCTION: SHH 0x10a3a2e0 // FUNCTION: SHH360 0x82d77300
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3a500 // FUNCTION: SHH360 0x82d73c10
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bDoNotSetDeathAnimation = true; c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 0.5f);) // FUNCTION: SHH 0x10a3a520 // FUNCTION: SHH360 0x82d73c18





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3a580 // FUNCTION: SHH360 0x82d73c88


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Nurse_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_Nurse_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x10a3a5c0 // FUNCTION: SHH360 0x82d73ca8





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a3a620 // FUNCTION: SHH360 0x82d73ce0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10a3a640 // FUNCTION: SHH360 0x82d73ce8



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TFrameRangeCondition condition(6, 18, -1), ) // FUNCTION: SHH 0x10a3a670 // FUNCTION: SHH360 0x82d73d30
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TFrameRangeCondition condition(19, 19, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3a690 // FUNCTION: SHH360 0x82d73d38


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_R4_LowB, char_script_Nurse, TFrameRangeCondition condition(20, -1, -1), ) // FUNCTION: SHH 0x10a3a6c0 // FUNCTION: SHH360 0x82d73d50
SCRIPT_SEQUENCE_TICK(seq_Nurse_R4_LowB, char_script_Nurse) // FUNCTION: SHH 0x10a3a6e0 // FUNCTION: SHH360 0x82d73d58

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_R4_LowB) // FUNCTION: SHH360 0x82d79850


short sq_idx_Nurse_OnBack;
SCRIPT_SEQUENCE(seq_Nurse_OnBack, char_script_Nurse, "Nurse_OnBack", sq_idx_Nurse_OnBack) // FUNCTION: SHH 0x10a3a710 // FUNCTION: SHH360 0x82d798a0

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnBack) // FUNCTION: SHH 0x10a3a760 // FUNCTION: SHH360 0x82d77500
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_OnBack";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnBack) // FUNCTION: SHH 0x10a3a7b0 // FUNCTION: SHH360 0x82d77540
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3a930 // FUNCTION: SHH360 0x82d73d60
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 1.0f);) // FUNCTION: SHH 0x10a3a950 // FUNCTION: SHH360 0x82d73d68


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3a980 // FUNCTION: SHH360 0x82d73d80


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_OnBack_Getup, 0, 10, false);) // FUNCTION: SHH 0x10a3a9b0 // FUNCTION: SHH360 0x82d73d98



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TFrameRangeCondition condition(0, 27, -1), ) // FUNCTION: SHH 0x10a3a9e0 // FUNCTION: SHH360 0x82d73db8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TFrameRangeCondition condition(28, 28, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3aa00 // FUNCTION: SHH360 0x82d73dc0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack, char_script_Nurse, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10a3aa30 // FUNCTION: SHH360 0x82d73dd8
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnBack, char_script_Nurse) // FUNCTION: SHH 0x10a3aa50 // FUNCTION: SHH360 0x82d73de0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnBack) // FUNCTION: SHH360 0x82d79908



short sq_idx_Nurse_OnBack_React;
SCRIPT_SEQUENCE(seq_Nurse_OnBack_React, char_script_Nurse, "Nurse_OnBack_React", sq_idx_Nurse_OnBack_React) // FUNCTION: SHH 0x10a3aa80 // FUNCTION: SHH360 0x82d79958

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnBack_React) // FUNCTION: SHH 0x10a3aad0 // FUNCTION: SHH360 0x82d776b0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R_OnBack";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnBack_React) // FUNCTION: SHH 0x10a3ab20 // FUNCTION: SHH360 0x82d776f0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_React, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3abe0 // FUNCTION: SHH360 0x82d73de8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_React, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_Nurse_OnBack_Death, 0, 10, false); }) // FUNCTION: SHH 0x10a3ac00 // FUNCTION: SHH360 0x82d73df0




	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_React, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_OnBack_Getup, 71, 10, false);) // FUNCTION: SHH 0x10a3ac60 // FUNCTION: SHH360 0x82d73e70


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_React, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a3ac90 // FUNCTION: SHH360 0x82d73e90
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnBack_React, char_script_Nurse) // FUNCTION: SHH 0x10a3acb0 // FUNCTION: SHH360 0x82d73e98

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnBack_React) // FUNCTION: SHH360 0x82d799c0



short sq_idx_Nurse_OnBack_Death;
SCRIPT_SEQUENCE(seq_Nurse_OnBack_Death, char_script_Nurse, "Nurse_OnBack_Death", sq_idx_Nurse_OnBack_Death) // FUNCTION: SHH 0x10a3ace0 // FUNCTION: SHH360 0x82d79a10

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnBack_Death) // FUNCTION: SHH 0x10a3ad30 // FUNCTION: SHH360 0x82d777c8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_D_OnBack";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnBack_Death) // FUNCTION: SHH 0x10a3ad80 // FUNCTION: SHH360 0x82d77808
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Death, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3ae60 // FUNCTION: SHH360 0x82d73ea0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bPlayOnGroundDeath = false;

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10a3ae80 // FUNCTION: SHH360 0x82d73ea8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10a3aeb0 // FUNCTION: SHH360 0x82d73ec0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_OnBack, 0, 10, false);) // FUNCTION: SHH 0x10a3aed0 // FUNCTION: SHH360 0x82d73ed0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Death, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a3af00 // FUNCTION: SHH360 0x82d73ef0
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnBack_Death, char_script_Nurse) // FUNCTION: SHH 0x10a3af20 // FUNCTION: SHH360 0x82d73ef8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnBack_Death) // FUNCTION: SHH360 0x82d79a78



short sq_idx_Nurse_OnBack_Getup;
SCRIPT_SEQUENCE(seq_Nurse_OnBack_Getup, char_script_Nurse, "Nurse_OnBack_Getup", sq_idx_Nurse_OnBack_Getup) // FUNCTION: SHH 0x10a3af50 // FUNCTION: SHH360 0x82d79ac8

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnBack_Getup) // FUNCTION: SHH 0x10a3afa0 // FUNCTION: SHH360 0x82d778f8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_OnBack_Recovery";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnBack_Getup) // FUNCTION: SHH 0x10a3aff0 // FUNCTION: SHH360 0x82d77938

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Getup, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3b130 // FUNCTION: SHH360 0x82d73f00
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Getup, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a3b150 // FUNCTION: SHH360 0x82d73f08


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Getup, char_script_Nurse, TFrameRangeCondition condition(0, 87, -1), ) // FUNCTION: SHH 0x10a3b180 // FUNCTION: SHH360 0x82d73f18
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Getup, char_script_Nurse, TFrameRangeCondition condition(88, 88, 0), c.CurSequence_SetCategory(14, false, -1);) // FUNCTION: SHH 0x10a3b1a0 // FUNCTION: SHH360 0x82d73f20


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnBack_Getup, char_script_Nurse, TFrameRangeCondition condition(89, -1, -1), ) // FUNCTION: SHH 0x10a3b1d0 // FUNCTION: SHH360 0x82d73f38
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnBack_Getup, char_script_Nurse) // FUNCTION: SHH 0x10a3b1f0 // FUNCTION: SHH360 0x82d73f40

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnBack_Getup) // FUNCTION: SHH360 0x82d79b30



short sq_idx_Nurse_OnFront;
SCRIPT_SEQUENCE(seq_Nurse_OnFront, char_script_Nurse, "Nurse_OnFront", sq_idx_Nurse_OnFront) // FUNCTION: SHH 0x10a3b220 // FUNCTION: SHH360 0x82d79b80

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnFront) // FUNCTION: SHH 0x10a3b270 // FUNCTION: SHH360 0x82d77a78
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_OnFront";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnFront) // FUNCTION: SHH 0x10a3b2c0 // FUNCTION: SHH360 0x82d77ab8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3b440 // FUNCTION: SHH360 0x82d73f48
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.GrowingBound_Enable(true, c.nurseGrowingR4BoundSet, 1.0f);) // FUNCTION: SHH 0x10a3b460 // FUNCTION: SHH360 0x82d73f50


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3b490 // FUNCTION: SHH360 0x82d73f68



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_OnFront_Getup, 0, 10, false);) // FUNCTION: SHH 0x10a3b4c0 // FUNCTION: SHH360 0x82d73f80



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TFrameRangeCondition condition(0, 27, -1), ) // FUNCTION: SHH 0x10a3b4f0 // FUNCTION: SHH360 0x82d73fa0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TFrameRangeCondition condition(28, 28, 0), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a3b510 // FUNCTION: SHH360 0x82d73fa8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront, char_script_Nurse, TFrameRangeCondition condition(29, -1, -1), ) // FUNCTION: SHH 0x10a3b540 // FUNCTION: SHH360 0x82d73fc0
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnFront, char_script_Nurse) // FUNCTION: SHH 0x10a3b560 // FUNCTION: SHH360 0x82d73fc8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnFront) // FUNCTION: SHH360 0x82d79be8




short sq_idx_Nurse_OnFront_React;
SCRIPT_SEQUENCE(seq_Nurse_OnFront_React, char_script_Nurse, "Nurse_OnFront_React", sq_idx_Nurse_OnFront_React) // FUNCTION: SHH 0x10a3b590 // FUNCTION: SHH360 0x82d79c38

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnFront_React) // FUNCTION: SHH 0x10a3b5e0 // FUNCTION: SHH360 0x82d77c28
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_R_OnFront";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnFront_React) // FUNCTION: SHH 0x10a3b630 // FUNCTION: SHH360 0x82d77c68
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_React, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3b6f0 // FUNCTION: SHH360 0x82d73fd0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_React, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(8192, 1.0f, false, 0, 0, false); if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_Nurse_OnFront_Death, 0, 10, false); }) // FUNCTION: SHH 0x10a3b710 // FUNCTION: SHH360 0x82d73fd8




	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_React, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_OnFront_Getup, 71, 10, false);) // FUNCTION: SHH 0x10a3b770 // FUNCTION: SHH360 0x82d74058


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_React, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a3b7a0 // FUNCTION: SHH360 0x82d74078
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnFront_React, char_script_Nurse) // FUNCTION: SHH 0x10a3b7c0 // FUNCTION: SHH360 0x82d74080

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnFront_React) // FUNCTION: SHH360 0x82d79ca0



short sq_idx_Nurse_OnFront_Death;
SCRIPT_SEQUENCE(seq_Nurse_OnFront_Death, char_script_Nurse, "Nurse_OnFront_Death", sq_idx_Nurse_OnFront_Death) // FUNCTION: SHH 0x10a3b7f0 // FUNCTION: SHH360 0x82d79cf0

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnFront_Death) // FUNCTION: SHH 0x10a3b840 // FUNCTION: SHH360 0x82d77d40
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_D_OnFront";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnFront_Death) // FUNCTION: SHH 0x10a3b890 // FUNCTION: SHH360 0x82d77d80
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Death, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3b910 // FUNCTION: SHH360 0x82d74088

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bPlayOnGroundDeath = false;

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10a3b930 // FUNCTION: SHH360 0x82d74090
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10a3b960 // FUNCTION: SHH360 0x82d740a8

SCRIPT_SEQUENCE_TICK(seq_Nurse_OnFront_Death, char_script_Nurse) // FUNCTION: SHH 0x10a3b980 // FUNCTION: SHH360 0x82d740b8

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnFront_Death) // FUNCTION: SHH360 0x82d79d58



short sq_idx_Nurse_OnFront_Getup;
SCRIPT_SEQUENCE(seq_Nurse_OnFront_Getup, char_script_Nurse, "Nurse_OnFront_Getup", sq_idx_Nurse_OnFront_Getup) // FUNCTION: SHH 0x10a3b9b0 // FUNCTION: SHH360 0x82d79da8

SCRIPT_SEQUENCE_INIT(seq_Nurse_OnFront_Getup) // FUNCTION: SHH 0x10a3ba00 // FUNCTION: SHH360 0x82d77e08
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_OnFront_Recovery";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_OnFront_Getup) // FUNCTION: SHH 0x10a3ba50 // FUNCTION: SHH360 0x82d77e48
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Getup, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3bb90 // FUNCTION: SHH360 0x82d740c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Getup, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a3bbb0 // FUNCTION: SHH360 0x82d740c8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Getup, char_script_Nurse, TFrameRangeCondition condition(0, 84, -1), ) // FUNCTION: SHH 0x10a3bbe0 // FUNCTION: SHH360 0x82d740d8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Getup, char_script_Nurse, TFrameRangeCondition condition(85, 85, 0), c.CurSequence_SetCategory(17, false, -1);) // FUNCTION: SHH 0x10a3bc00 // FUNCTION: SHH360 0x82d740e0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_OnFront_Getup, char_script_Nurse, TFrameRangeCondition condition(86, -1, -1), ) // FUNCTION: SHH 0x10a3bc30 // FUNCTION: SHH360 0x82d740f8
SCRIPT_SEQUENCE_TICK(seq_Nurse_OnFront_Getup, char_script_Nurse) // FUNCTION: SHH 0x10a3bc50 // FUNCTION: SHH360 0x82d74100

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_OnFront_Getup) // FUNCTION: SHH360 0x82d79e10



short sq_idx_Nurse_Death;
SCRIPT_SEQUENCE(seq_Nurse_Death, char_script_Nurse, "Nurse_Death", sq_idx_Nurse_Death) // FUNCTION: SHH 0x10a3bc80 // FUNCTION: SHH360 0x82d79e60

SCRIPT_SEQUENCE_INIT(seq_Nurse_Death) // FUNCTION: SHH 0x10a3bcd0 // FUNCTION: SHH360 0x82d77f88
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "nrs_d_falltoground";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Death) // FUNCTION: SHH 0x10a3bd10 // FUNCTION: SHH360 0x82d77fc0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Death, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a3bdd0 // FUNCTION: SHH360 0x82d74108


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10a3bdf0 // FUNCTION: SHH360 0x82d74110
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Death, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a3be10 // FUNCTION: SHH360 0x82d74118


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Death, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a3be40 // FUNCTION: SHH360 0x82d74128
SCRIPT_SEQUENCE_TICK(seq_Nurse_Death, char_script_Nurse) // FUNCTION: SHH 0x10a3be60 // FUNCTION: SHH360 0x82d74130

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Death) // FUNCTION: SHH360 0x82d79ec8

// FUNCTION: SHH360 0x831c4590 static ??__Eseq_Nurse_R1_Hit_Front_inst@seq_Nurse_R1_Hit_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4608 static ??__Eseq_Nurse_R1_Hit_Left_inst@seq_Nurse_R1_Hit_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4680 static ??__Eseq_Nurse_R1_Hit_Right_inst@seq_Nurse_R1_Hit_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c46f8 static ??__Eseq_Nurse_R2_Hit_Front_inst@seq_Nurse_R2_Hit_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4770 static ??__Eseq_Nurse_R2_Hit_Right_inst@seq_Nurse_R2_Hit_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c47e8 static ??__Eseq_Nurse_R2_Hit_Left_inst@seq_Nurse_R2_Hit_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4860 static ??__Eseq_Nurse_R2_Hit_Back_inst@seq_Nurse_R2_Hit_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c48d8 static ??__Eseq_Nurse_R3_Hit_Front_inst@seq_Nurse_R3_Hit_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4950 static ??__Eseq_Nurse_R3_Hit_Right_inst@seq_Nurse_R3_Hit_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c49c8 static ??__Eseq_Nurse_R3_Hit_Left_inst@seq_Nurse_R3_Hit_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4a40 static ??__Eseq_Nurse_R3_Hit_Front_Stunned_inst@seq_Nurse_R3_Hit_Front_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4ab8 static ??__Eseq_Nurse_R3_Hit_Left_Stunned_inst@seq_Nurse_R3_Hit_Left_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4b30 static ??__Eseq_Nurse_R3_Hit_Right_Stunned_inst@seq_Nurse_R3_Hit_Right_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4ba8 static ??__Eseq_Nurse_R1_Hit_LegR_inst@seq_Nurse_R1_Hit_LegR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4c20 static ??__Eseq_Nurse_R1_Hit_LegL_inst@seq_Nurse_R1_Hit_LegL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4c98 static ??__Eseq_Nurse_R1_StunnedF_inst@seq_Nurse_R1_StunnedF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4d10 static ??__Eseq_Nurse_R1_StunnedB_inst@seq_Nurse_R1_StunnedB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4d88 static ??__Eseq_Nurse_R1_StunnedL_inst@seq_Nurse_R1_StunnedL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4e00 static ??__Eseq_Nurse_R1_StunnedR_inst@seq_Nurse_R1_StunnedR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4e78 static ??__Eseq_Nurse_R4_StunnedF_inst@seq_Nurse_R4_StunnedF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4ef0 static ??__Eseq_Nurse_R4_StunnedL_inst@seq_Nurse_R4_StunnedL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4f68 static ??__Eseq_Nurse_R4_StunnedR_inst@seq_Nurse_R4_StunnedR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c4fe0 static ??__Eseq_Nurse_R4_StunnedB_inst@seq_Nurse_R4_StunnedB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c5058 static ??__Eseq_Nurse_Stunned_inst@seq_Nurse_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c50d0 static ??__Eseq_Nurse_Stunned_Idle_inst@seq_Nurse_Stunned_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c5148 static ??__Eseq_Nurse_Stunned_Getup_inst@seq_Nurse_Stunned_Getup_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c51c0 static ??__Eseq_Nurse_R4_HighF_inst@seq_Nurse_R4_HighF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c5238 static ??__Eseq_Nurse_R4_HighL_inst@seq_Nurse_R4_HighL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c52b0 static ??__Eseq_Nurse_R4_HighR_inst@seq_Nurse_R4_HighR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c5328 static ??__Eseq_Nurse_R4_LowF_inst@seq_Nurse_R4_LowF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c53a0 static ??__Eseq_Nurse_R4_LowF_Death_inst@seq_Nurse_R4_LowF_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c5418 static ??__Eseq_Nurse_R4_HighB_inst@seq_Nurse_R4_HighB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c5490 static ??__Eseq_Nurse_R4_Splat_inst@seq_Nurse_R4_Splat_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c5508 static ??__Eseq_Nurse_R4_LowB_inst@seq_Nurse_R4_LowB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c5580 static ??__Eseq_Nurse_OnBack_inst@seq_Nurse_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c55f8 static ??__Eseq_Nurse_OnBack_React_inst@seq_Nurse_OnBack_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c5670 static ??__Eseq_Nurse_OnBack_Death_inst@seq_Nurse_OnBack_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c56e8 static ??__Eseq_Nurse_OnBack_Getup_inst@seq_Nurse_OnBack_Getup_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c5760 static ??__Eseq_Nurse_OnFront_inst@seq_Nurse_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c57d8 static ??__Eseq_Nurse_OnFront_React_inst@seq_Nurse_OnFront_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c5850 static ??__Eseq_Nurse_OnFront_Death_inst@seq_Nurse_OnFront_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c58c8 static ??__Eseq_Nurse_OnFront_Getup_inst@seq_Nurse_OnFront_Getup_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c5940 static ??__Eseq_Nurse_Death_inst@seq_Nurse_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc7b0 static ??__Fseq_Nurse_R1_Hit_Front_inst@seq_Nurse_R1_Hit_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc808 static ??__Fseq_Nurse_R1_Hit_Left_inst@seq_Nurse_R1_Hit_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc860 static ??__Fseq_Nurse_R1_Hit_Right_inst@seq_Nurse_R1_Hit_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc8b8 static ??__Fseq_Nurse_R2_Hit_Front_inst@seq_Nurse_R2_Hit_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc910 static ??__Fseq_Nurse_R2_Hit_Right_inst@seq_Nurse_R2_Hit_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc968 static ??__Fseq_Nurse_R2_Hit_Left_inst@seq_Nurse_R2_Hit_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fc9c0 static ??__Fseq_Nurse_R2_Hit_Back_inst@seq_Nurse_R2_Hit_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fca18 static ??__Fseq_Nurse_R3_Hit_Front_inst@seq_Nurse_R3_Hit_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fca70 static ??__Fseq_Nurse_R3_Hit_Right_inst@seq_Nurse_R3_Hit_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fcac8 static ??__Fseq_Nurse_R3_Hit_Left_inst@seq_Nurse_R3_Hit_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fcb20 static ??__Fseq_Nurse_R3_Hit_Front_Stunned_inst@seq_Nurse_R3_Hit_Front_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fcb78 static ??__Fseq_Nurse_R3_Hit_Left_Stunned_inst@seq_Nurse_R3_Hit_Left_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fcbd0 static ??__Fseq_Nurse_R3_Hit_Right_Stunned_inst@seq_Nurse_R3_Hit_Right_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fcc28 static ??__Fseq_Nurse_R1_Hit_LegR_inst@seq_Nurse_R1_Hit_LegR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fcc80 static ??__Fseq_Nurse_R1_Hit_LegL_inst@seq_Nurse_R1_Hit_LegL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fccd8 static ??__Fseq_Nurse_R1_StunnedF_inst@seq_Nurse_R1_StunnedF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fcd30 static ??__Fseq_Nurse_R1_StunnedB_inst@seq_Nurse_R1_StunnedB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fcd88 static ??__Fseq_Nurse_R1_StunnedL_inst@seq_Nurse_R1_StunnedL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fcde0 static ??__Fseq_Nurse_R1_StunnedR_inst@seq_Nurse_R1_StunnedR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fce38 static ??__Fseq_Nurse_R4_StunnedF_inst@seq_Nurse_R4_StunnedF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fce90 static ??__Fseq_Nurse_R4_StunnedL_inst@seq_Nurse_R4_StunnedL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fcee8 static ??__Fseq_Nurse_R4_StunnedR_inst@seq_Nurse_R4_StunnedR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fcf40 static ??__Fseq_Nurse_R4_StunnedB_inst@seq_Nurse_R4_StunnedB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fcf98 static ??__Fseq_Nurse_Stunned_inst@seq_Nurse_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fcff0 static ??__Fseq_Nurse_Stunned_Idle_inst@seq_Nurse_Stunned_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd048 static ??__Fseq_Nurse_Stunned_Getup_inst@seq_Nurse_Stunned_Getup_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd0a0 static ??__Fseq_Nurse_R4_HighF_inst@seq_Nurse_R4_HighF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd0f8 static ??__Fseq_Nurse_R4_HighL_inst@seq_Nurse_R4_HighL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd150 static ??__Fseq_Nurse_R4_HighR_inst@seq_Nurse_R4_HighR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd1a8 static ??__Fseq_Nurse_R4_LowF_inst@seq_Nurse_R4_LowF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd200 static ??__Fseq_Nurse_R4_LowF_Death_inst@seq_Nurse_R4_LowF_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd258 static ??__Fseq_Nurse_R4_HighB_inst@seq_Nurse_R4_HighB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd2b0 static ??__Fseq_Nurse_R4_Splat_inst@seq_Nurse_R4_Splat_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd308 static ??__Fseq_Nurse_R4_LowB_inst@seq_Nurse_R4_LowB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd360 static ??__Fseq_Nurse_OnBack_inst@seq_Nurse_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd3b8 static ??__Fseq_Nurse_OnBack_React_inst@seq_Nurse_OnBack_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd410 static ??__Fseq_Nurse_OnBack_Death_inst@seq_Nurse_OnBack_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd468 static ??__Fseq_Nurse_OnBack_Getup_inst@seq_Nurse_OnBack_Getup_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd4c0 static ??__Fseq_Nurse_OnFront_inst@seq_Nurse_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd518 static ??__Fseq_Nurse_OnFront_React_inst@seq_Nurse_OnFront_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd570 static ??__Fseq_Nurse_OnFront_Death_inst@seq_Nurse_OnFront_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd5c8 static ??__Fseq_Nurse_OnFront_Getup_inst@seq_Nurse_OnFront_Getup_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fd620 static ??__Fseq_Nurse_Death_inst@seq_Nurse_Death_namespace@@YAXXZ
