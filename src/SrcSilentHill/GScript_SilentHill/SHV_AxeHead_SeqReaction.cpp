// SHV_AxeHead_SeqReaction.cpp
#include "SHV_AxeHeadCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"




















































































































short sq_idx_AxeHead_R1_Hit_High_Back;
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead, "AxeHead_R1_Hit_High_Back", sq_idx_AxeHead_R1_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_High_Back, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_High_Back) short sq_idx_AxeHead_R1_Hit_High_Left; // FUNCTION: SHH 0x1099e550 // FUNCTION: SHH 0x1099e5a0 // FUNCTION: SHH 0x1099e5e0 // FUNCTION: SHH 0x1099e6c0 // FUNCTION: SHH 0x1099e6e0 // FUNCTION: SHH 0x1099e750 // FUNCTION: SHH 0x1099e780 // FUNCTION: SHH 0x1099e7b0 // FUNCTION: SHH 0x1099e7d0 // FUNCTION: SHH360 0x82d0fb20 // FUNCTION: SHH360 0x82d09488 // FUNCTION: SHH360 0x82d094c0 // FUNCTION: SHH360 0x82d06f98 // FUNCTION: SHH360 0x82d06fa0 // FUNCTION: SHH360 0x82d07038 // FUNCTION: SHH360 0x82d07078 // FUNCTION: SHH360 0x82d07088 // FUNCTION: SHH360 0x82d07090 // FUNCTION: SHH360 0x82d0d850
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead, "AxeHead_R1_Hit_High_Left", sq_idx_AxeHead_R1_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_High_Left, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_High_Left) short sq_idx_AxeHead_R1_Hit_High_Right; // FUNCTION: SHH 0x1099e800 // FUNCTION: SHH 0x1099e850 // FUNCTION: SHH 0x1099e890 // FUNCTION: SHH 0x1099e970 // FUNCTION: SHH 0x1099e990 // FUNCTION: SHH 0x1099ea00 // FUNCTION: SHH 0x1099ea30 // FUNCTION: SHH 0x1099ea60 // FUNCTION: SHH 0x1099ea80 // FUNCTION: SHH360 0x82d0d8a0 // FUNCTION: SHH360 0x82d095b0 // FUNCTION: SHH360 0x82d095e8 // FUNCTION: SHH360 0x82d07098 // FUNCTION: SHH360 0x82d070a0 // FUNCTION: SHH360 0x82d07138 // FUNCTION: SHH360 0x82d07178 // FUNCTION: SHH360 0x82d07188 // FUNCTION: SHH360 0x82d07190 // FUNCTION: SHH360 0x82d0d908
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead, "AxeHead_R1_Hit_High_Right", sq_idx_AxeHead_R1_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_High_Right, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_High_Right) short sq_idx_AxeHead_R1_Hit_High_Up; // FUNCTION: SHH 0x1099eab0 // FUNCTION: SHH 0x1099eb00 // FUNCTION: SHH 0x1099eb40 // FUNCTION: SHH 0x1099ec20 // FUNCTION: SHH 0x1099ec40 // FUNCTION: SHH 0x1099ecb0 // FUNCTION: SHH 0x1099ece0 // FUNCTION: SHH 0x1099ed10 // FUNCTION: SHH 0x1099ed30 // FUNCTION: SHH360 0x82d0d958 // FUNCTION: SHH360 0x82d096d8 // FUNCTION: SHH360 0x82d09710 // FUNCTION: SHH360 0x82d07198 // FUNCTION: SHH360 0x82d071a0 // FUNCTION: SHH360 0x82d07238 // FUNCTION: SHH360 0x82d07278 // FUNCTION: SHH360 0x82d07288 // FUNCTION: SHH360 0x82d07290 // FUNCTION: SHH360 0x82d0d9c0
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead, "AxeHead_R1_Hit_High_Up", sq_idx_AxeHead_R1_Hit_High_Up) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_High_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_High_Up) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_High_Up, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_High_Up) short sq_idx_AxeHead_R1_Hit_High_Down; // FUNCTION: SHH 0x1099ed60 // FUNCTION: SHH 0x1099edb0 // FUNCTION: SHH 0x1099edf0 // FUNCTION: SHH 0x1099eed0 // FUNCTION: SHH 0x1099eef0 // FUNCTION: SHH 0x1099ef60 // FUNCTION: SHH 0x1099ef90 // FUNCTION: SHH 0x1099efc0 // FUNCTION: SHH 0x1099efe0 // FUNCTION: SHH360 0x82d0da10 // FUNCTION: SHH360 0x82d09800 // FUNCTION: SHH360 0x82d09838 // FUNCTION: SHH360 0x82d07298 // FUNCTION: SHH360 0x82d072a0 // FUNCTION: SHH360 0x82d07338 // FUNCTION: SHH360 0x82d07378 // FUNCTION: SHH360 0x82d07388 // FUNCTION: SHH360 0x82d07390 // FUNCTION: SHH360 0x82d0da78
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead, "AxeHead_R1_Hit_High_Down", sq_idx_AxeHead_R1_Hit_High_Down) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_High_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighFD"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_High_Down) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_High_Down, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_High_Down) // FUNCTION: SHH 0x1099f010 // FUNCTION: SHH 0x1099f060 // FUNCTION: SHH 0x1099f0a0 // FUNCTION: SHH 0x1099f180 // FUNCTION: SHH 0x1099f1a0 // FUNCTION: SHH 0x1099f210 // FUNCTION: SHH 0x1099f240 // FUNCTION: SHH 0x1099f270 // FUNCTION: SHH 0x1099f290 // FUNCTION: SHH360 0x82d0dac8 // FUNCTION: SHH360 0x82d09928 // FUNCTION: SHH360 0x82d09960 // FUNCTION: SHH360 0x82d07398 // FUNCTION: SHH360 0x82d073a0 // FUNCTION: SHH360 0x82d07438 // FUNCTION: SHH360 0x82d07478 // FUNCTION: SHH360 0x82d07488 // FUNCTION: SHH360 0x82d07490 // FUNCTION: SHH360 0x82d0db30
short sq_idx_AxeHead_R1_Hit_From_Right;
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead, "AxeHead_R1_Hit_From_Right", sq_idx_AxeHead_R1_Hit_From_Right) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_From_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_From_Right) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_From_Right, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_From_Right) short sq_idx_AxeHead_R1_Hit_From_Left; // FUNCTION: SHH 0x1099f2c0 // FUNCTION: SHH 0x1099f310 // FUNCTION: SHH 0x1099f350 // FUNCTION: SHH 0x1099f430 // FUNCTION: SHH 0x1099f450 // FUNCTION: SHH 0x1099f4c0 // FUNCTION: SHH 0x1099f4f0 // FUNCTION: SHH 0x1099f520 // FUNCTION: SHH 0x1099f540 // FUNCTION: SHH360 0x82d0db80 // FUNCTION: SHH360 0x82d09a50 // FUNCTION: SHH360 0x82d09a88 // FUNCTION: SHH360 0x82d07498 // FUNCTION: SHH360 0x82d074a0 // FUNCTION: SHH360 0x82d07538 // FUNCTION: SHH360 0x82d07578 // FUNCTION: SHH360 0x82d07588 // FUNCTION: SHH360 0x82d07590 // FUNCTION: SHH360 0x82d0dbe8
SCRIPT_SEQUENCE(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead, "AxeHead_R1_Hit_From_Left", sq_idx_AxeHead_R1_Hit_From_Left) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R1_Hit_From_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R1_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R1_Hit_From_Left) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Target_IsSqCat(50, -1)) c.Immunity(1, 1.0f, 1.0f, "R1_Hit_In_R1_Reaction", false, 536870912); c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R1_Hit_From_Left, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R1_Hit_From_Left) // FUNCTION: SHH 0x1099f570 // FUNCTION: SHH 0x1099f5c0 // FUNCTION: SHH 0x1099f600 // FUNCTION: SHH 0x1099f6e0 // FUNCTION: SHH 0x1099f700 // FUNCTION: SHH 0x1099f770 // FUNCTION: SHH 0x1099f7a0 // FUNCTION: SHH 0x1099f7d0 // FUNCTION: SHH 0x1099f7f0 // FUNCTION: SHH360 0x82d0dc38 // FUNCTION: SHH360 0x82d09b78 // FUNCTION: SHH360 0x82d09bb0 // FUNCTION: SHH360 0x82d07598 // FUNCTION: SHH360 0x82d075a0 // FUNCTION: SHH360 0x82d07638 // FUNCTION: SHH360 0x82d07678 // FUNCTION: SHH360 0x82d07688 // FUNCTION: SHH360 0x82d07690 // FUNCTION: SHH360 0x82d0dca0
short sq_idx_AxeHead_R2_Hit_High_Back;
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead, "AxeHead_R2_Hit_High_Back", sq_idx_AxeHead_R2_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_High_Back, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_High_Back) short sq_idx_AxeHead_R2_Hit_High_Left; // FUNCTION: SHH 0x1099f820 // FUNCTION: SHH 0x1099f870 // FUNCTION: SHH 0x1099f8b0 // FUNCTION: SHH 0x1099f990 // FUNCTION: SHH 0x1099f9b0 // FUNCTION: SHH 0x1099f9f0 // FUNCTION: SHH 0x1099fa10 // FUNCTION: SHH 0x1099fa40 // FUNCTION: SHH 0x1099fa60 // FUNCTION: SHH360 0x82d0dcf0 // FUNCTION: SHH360 0x82d09ca0 // FUNCTION: SHH360 0x82d09cd8 // FUNCTION: SHH360 0x82d07698 // FUNCTION: SHH360 0x82d076a0 // FUNCTION: SHH360 0x82d076c8 // FUNCTION: SHH360 0x82d076d0 // FUNCTION: SHH360 0x82d076e0 // FUNCTION: SHH360 0x82d076e8 // FUNCTION: SHH360 0x82d0dd58
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, "AxeHead_R2_Hit_High_Left", sq_idx_AxeHead_R2_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(0, 13, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(14, 14, 0), c.Anim_SetSpeed(0.75f, 0);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(15, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_High_Left, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_High_Left) short sq_idx_AxeHead_R2_Hit_High_Right; // FUNCTION: SHH 0x1099fa90 // FUNCTION: SHH 0x1099fae0 // FUNCTION: SHH 0x1099fb20 // FUNCTION: SHH 0x1099fca0 // FUNCTION: SHH 0x1099fcc0 // FUNCTION: SHH 0x1099fd00 // FUNCTION: SHH 0x1099fd20 // FUNCTION: SHH 0x1099fd50 // FUNCTION: SHH 0x1099fd70 // FUNCTION: SHH 0x1099fda0 // FUNCTION: SHH 0x1099fdc0 // FUNCTION: SHH360 0x82d0dda8 // FUNCTION: SHH360 0x82d09dc8 // FUNCTION: SHH360 0x82d09e00 // FUNCTION: SHH360 0x82d076f0 // FUNCTION: SHH360 0x82d076f8 // FUNCTION: SHH360 0x82d07720 // FUNCTION: SHH360 0x82d07728 // FUNCTION: SHH360 0x82d07738 // FUNCTION: SHH360 0x82d07740 // FUNCTION: SHH360 0x82d07758 // FUNCTION: SHH360 0x82d07760 // FUNCTION: SHH360 0x82d0de10
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead, "AxeHead_R2_Hit_High_Right", sq_idx_AxeHead_R2_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_High_FR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_High_Right, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_High_Right) short sq_idx_AxeHead_R2_Hit_High_Up; // FUNCTION: SHH 0x1099fdf0 // FUNCTION: SHH 0x1099fe40 // FUNCTION: SHH 0x1099fe80 // FUNCTION: SHH 0x1099ff60 // FUNCTION: SHH 0x1099ff80 // FUNCTION: SHH 0x1099ffc0 // FUNCTION: SHH 0x1099ffe0 // FUNCTION: SHH 0x109a0010 // FUNCTION: SHH 0x109a0030 // FUNCTION: SHH360 0x82d0de60 // FUNCTION: SHH360 0x82d09f70 // FUNCTION: SHH360 0x82d09fa8 // FUNCTION: SHH360 0x82d07768 // FUNCTION: SHH360 0x82d07770 // FUNCTION: SHH360 0x82d07798 // FUNCTION: SHH360 0x82d077a0 // FUNCTION: SHH360 0x82d077b0 // FUNCTION: SHH360 0x82d077b8 // FUNCTION: SHH360 0x82d0dec8
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead, "AxeHead_R2_Hit_High_Up", sq_idx_AxeHead_R2_Hit_High_Up) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_High_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_HighFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_High_Up) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_High_Up, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_High_Up) short sq_idx_AxeHead_R2_Hit_High_Down; // FUNCTION: SHH 0x109a0060 // FUNCTION: SHH 0x109a00b0 // FUNCTION: SHH 0x109a00f0 // FUNCTION: SHH 0x109a01d0 // FUNCTION: SHH 0x109a01f0 // FUNCTION: SHH 0x109a0230 // FUNCTION: SHH 0x109a0250 // FUNCTION: SHH 0x109a0280 // FUNCTION: SHH 0x109a02a0 // FUNCTION: SHH360 0x82d0df18 // FUNCTION: SHH360 0x82d0a098 // FUNCTION: SHH360 0x82d0a0d0 // FUNCTION: SHH360 0x82d077c0 // FUNCTION: SHH360 0x82d077c8 // FUNCTION: SHH360 0x82d077f0 // FUNCTION: SHH360 0x82d077f8 // FUNCTION: SHH360 0x82d07808 // FUNCTION: SHH360 0x82d07810 // FUNCTION: SHH360 0x82d0df80
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead, "AxeHead_R2_Hit_High_Down", sq_idx_AxeHead_R2_Hit_High_Down) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_High_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_HighFD"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_High_Down) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_High_Down, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_High_Down) // FUNCTION: SHH 0x109a02d0 // FUNCTION: SHH 0x109a0320 // FUNCTION: SHH 0x109a0360 // FUNCTION: SHH 0x109a0440 // FUNCTION: SHH 0x109a0460 // FUNCTION: SHH 0x109a04a0 // FUNCTION: SHH 0x109a04c0 // FUNCTION: SHH 0x109a04f0 // FUNCTION: SHH 0x109a0510 // FUNCTION: SHH360 0x82d0dfd0 // FUNCTION: SHH360 0x82d0a1c0 // FUNCTION: SHH360 0x82d0a1f8 // FUNCTION: SHH360 0x82d07818 // FUNCTION: SHH360 0x82d07820 // FUNCTION: SHH360 0x82d07848 // FUNCTION: SHH360 0x82d07850 // FUNCTION: SHH360 0x82d07860 // FUNCTION: SHH360 0x82d07868 // FUNCTION: SHH360 0x82d0e038
short sq_idx_AxeHead_R2_Hit_From_Right;
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead, "AxeHead_R2_Hit_From_Right", sq_idx_AxeHead_R2_Hit_From_Right) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_From_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_From_Right) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_From_Right, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_From_Right) short sq_idx_AxeHead_R2_Hit_From_Left; // FUNCTION: SHH 0x109a0540 // FUNCTION: SHH 0x109a0590 // FUNCTION: SHH 0x109a05d0 // FUNCTION: SHH 0x109a06b0 // FUNCTION: SHH 0x109a06d0 // FUNCTION: SHH 0x109a0710 // FUNCTION: SHH 0x109a0730 // FUNCTION: SHH 0x109a0760 // FUNCTION: SHH 0x109a0780 // FUNCTION: SHH360 0x82d0e088 // FUNCTION: SHH360 0x82d0a2e8 // FUNCTION: SHH360 0x82d0a320 // FUNCTION: SHH360 0x82d07870 // FUNCTION: SHH360 0x82d07878 // FUNCTION: SHH360 0x82d078a0 // FUNCTION: SHH360 0x82d078a8 // FUNCTION: SHH360 0x82d078b8 // FUNCTION: SHH360 0x82d078c0 // FUNCTION: SHH360 0x82d0e0f0
SCRIPT_SEQUENCE(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, "AxeHead_R2_Hit_From_Left", sq_idx_AxeHead_R2_Hit_From_Left) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_Hit_From_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R2_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_Hit_From_Left) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TFrameRangeCondition condition(0, 24, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TFrameRangeCondition condition(24, 48, -1), c.Anim_SetSpeed(2.0f, 0);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead, TFrameRangeCondition condition(49, -1, -1), c.Anim_SetSpeed(3.0f, 0);) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_Hit_From_Left, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_Hit_From_Left) // FUNCTION: SHH 0x109a07b0 // FUNCTION: SHH 0x109a0800 // FUNCTION: SHH 0x109a0840 // FUNCTION: SHH 0x109a09c0 // FUNCTION: SHH 0x109a09e0 // FUNCTION: SHH 0x109a0a20 // FUNCTION: SHH 0x109a0a40 // FUNCTION: SHH 0x109a0a70 // FUNCTION: SHH 0x109a0a90 // FUNCTION: SHH 0x109a0ac0 // FUNCTION: SHH 0x109a0af0 // FUNCTION: SHH360 0x82d0e140 // FUNCTION: SHH360 0x82d0a410 // FUNCTION: SHH360 0x82d0a448 // FUNCTION: SHH360 0x82d078c8 // FUNCTION: SHH360 0x82d078d0 // FUNCTION: SHH360 0x82d078f8 // FUNCTION: SHH360 0x82d07900 // FUNCTION: SHH360 0x82d07910 // FUNCTION: SHH360 0x82d07918 // FUNCTION: SHH360 0x82d07930 // FUNCTION: SHH360 0x82d07948 // FUNCTION: SHH360 0x82d0e1a8



short sq_idx_AxeHead_R3_Hit_High_Up;
SCRIPT_SEQUENCE(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead, "AxeHead_R3_Hit_High_Up", sq_idx_AxeHead_R3_Hit_High_Up) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R3_Hit_High_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R3_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R3_Hit_High_Up) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(0, 61, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R3_Hit_High_Up, char_script_AxeHead) if (c.Sequence_GetTick(0) > 35 && c.InReactionForAmountOfTime(1.0f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_AxeHead_SliceLeft, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R3_Hit_High_Up) short sq_idx_AxeHead_R3_Hit_High_Right; // FUNCTION: SHH 0x109a0b20 // FUNCTION: SHH 0x109a0b70 // FUNCTION: SHH 0x109a0bb0 // FUNCTION: SHH 0x109a0c90 // FUNCTION: SHH 0x109a0cb0 // FUNCTION: SHH 0x109a0cf0 // FUNCTION: SHH 0x109a0d10 // FUNCTION: SHH 0x109a0d40 // FUNCTION: SHH 0x109a0d60 // FUNCTION: SHH360 0x82d0e1f8 // FUNCTION: SHH360 0x82d0a5b8 // FUNCTION: SHH360 0x82d0a5f0 // FUNCTION: SHH360 0x82d07950 // FUNCTION: SHH360 0x82d07958 // FUNCTION: SHH360 0x82d07980 // FUNCTION: SHH360 0x82d07988 // FUNCTION: SHH360 0x82d07998 // FUNCTION: SHH360 0x82d079a0 // FUNCTION: SHH360 0x82d0e260
SCRIPT_SEQUENCE(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead, "AxeHead_R3_Hit_High_Right", sq_idx_AxeHead_R3_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R3_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R3_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R3_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead, TFrameRangeCondition condition(0, 53, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R3_Hit_High_Right, char_script_AxeHead) if (c.Sequence_GetTick(0) > 35 && c.InReactionForAmountOfTime(1.0f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_AxeHead_SliceLeft, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R3_Hit_High_Right) short sq_idx_AxeHead_R3_Hit_High_Left; // FUNCTION: SHH 0x109a0de0 // FUNCTION: SHH 0x109a0e30 // FUNCTION: SHH 0x109a0e70 // FUNCTION: SHH 0x109a0f50 // FUNCTION: SHH 0x109a0f70 // FUNCTION: SHH 0x109a0fb0 // FUNCTION: SHH 0x109a0fd0 // FUNCTION: SHH 0x109a1000 // FUNCTION: SHH 0x109a1020 // FUNCTION: SHH360 0x82d0e2b0 // FUNCTION: SHH360 0x82d0a6e8 // FUNCTION: SHH360 0x82d0a720 // FUNCTION: SHH360 0x82d07a38 // FUNCTION: SHH360 0x82d07a40 // FUNCTION: SHH360 0x82d07a68 // FUNCTION: SHH360 0x82d07a70 // FUNCTION: SHH360 0x82d07a80 // FUNCTION: SHH360 0x82d07a88 // FUNCTION: SHH360 0x82d0e318
SCRIPT_SEQUENCE(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead, "AxeHead_R3_Hit_High_Left", sq_idx_AxeHead_R3_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R3_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R3_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R3_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R3_Hit_High_Left, char_script_AxeHead) if (c.Sequence_GetTick(0) > 35 && c.InReactionForAmountOfTime(1.0f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_AxeHead_SliceLeft, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R3_Hit_High_Left) short sq_idx_AxeHead_R3_Hit_High_Down; // FUNCTION: SHH 0x109a10a0 // FUNCTION: SHH 0x109a10f0 // FUNCTION: SHH 0x109a1130 // FUNCTION: SHH 0x109a1210 // FUNCTION: SHH 0x109a1230 // FUNCTION: SHH 0x109a1270 // FUNCTION: SHH 0x109a1290 // FUNCTION: SHH 0x109a12c0 // FUNCTION: SHH 0x109a12e0 // FUNCTION: SHH360 0x82d0e368 // FUNCTION: SHH360 0x82d0a818 // FUNCTION: SHH360 0x82d0a850 // FUNCTION: SHH360 0x82d07b20 // FUNCTION: SHH360 0x82d07b28 // FUNCTION: SHH360 0x82d07b50 // FUNCTION: SHH360 0x82d07b58 // FUNCTION: SHH360 0x82d07b68 // FUNCTION: SHH360 0x82d07b70 // FUNCTION: SHH360 0x82d0e3d0
SCRIPT_SEQUENCE(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead, "AxeHead_R3_Hit_High_Down", sq_idx_AxeHead_R3_Hit_High_Down) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R3_Hit_High_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R3_High_Down"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R3_Hit_High_Down) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R3_Hit_High_Down, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R3_Hit_High_Down) // FUNCTION: SHH 0x109a1360 // FUNCTION: SHH 0x109a13b0 // FUNCTION: SHH 0x109a13f0 // FUNCTION: SHH 0x109a14d0 // FUNCTION: SHH 0x109a14f0 // FUNCTION: SHH 0x109a1530 // FUNCTION: SHH 0x109a1550 // FUNCTION: SHH 0x109a1580 // FUNCTION: SHH 0x109a15a0 // FUNCTION: SHH360 0x82d0e420 // FUNCTION: SHH360 0x82d0a940 // FUNCTION: SHH360 0x82d0a978 // FUNCTION: SHH360 0x82d07c08 // FUNCTION: SHH360 0x82d07c10 // FUNCTION: SHH360 0x82d07c38 // FUNCTION: SHH360 0x82d07c40 // FUNCTION: SHH360 0x82d07c50 // FUNCTION: SHH360 0x82d07c58 // FUNCTION: SHH360 0x82d0e488
short sq_idx_AxeHead_R3_Hit_High_Up_ToStun;
SCRIPT_SEQUENCE(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead, "AxeHead_R3_Hit_High_Up_ToStun", sq_idx_AxeHead_R3_Hit_High_Up_ToStun) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R3_Hit_High_Up_ToStun) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R3_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R3_Hit_High_Up_ToStun) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_Stunned, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R3_Hit_High_Up_ToStun, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R3_Hit_High_Up_ToStun) // FUNCTION: SHH 0x109a15d0 // FUNCTION: SHH 0x109a1620 // FUNCTION: SHH 0x109a1660 // FUNCTION: SHH 0x109a1740 // FUNCTION: SHH 0x109a1760 // FUNCTION: SHH 0x109a17a0 // FUNCTION: SHH 0x109a17c0 // FUNCTION: SHH 0x109a17f0 // FUNCTION: SHH 0x109a1810 // FUNCTION: SHH360 0x82d0e4d8 // FUNCTION: SHH360 0x82d0aa68 // FUNCTION: SHH360 0x82d0aaa0 // FUNCTION: SHH360 0x82d07c60 // FUNCTION: SHH360 0x82d07c68 // FUNCTION: SHH360 0x82d07c90 // FUNCTION: SHH360 0x82d07c98 // FUNCTION: SHH360 0x82d07cb8 // FUNCTION: SHH360 0x82d07cc0 // FUNCTION: SHH360 0x82d0e540



short sq_idx_AxeHead_R4_Hit_High_Right;
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, "AxeHead_R4_Hit_High_Right", sq_idx_AxeHead_R4_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_High_FR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnBack, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TFrameRangeCondition condition(0, 43, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TFrameRangeCondition condition(44, 44, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead, TFrameRangeCondition condition(45, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_High_Right, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_High_Right) short sq_idx_AxeHead_R4_Hit_High_Left; // FUNCTION: SHH 0x109a1840 // FUNCTION: SHH 0x109a1890 // FUNCTION: SHH 0x109a18d0 // FUNCTION: SHH 0x109a1a50 // FUNCTION: SHH 0x109a1a70 // FUNCTION: SHH 0x109a1a90 // FUNCTION: SHH 0x109a1ab0 // FUNCTION: SHH 0x109a1ae0 // FUNCTION: SHH 0x109a1b00 // FUNCTION: SHH 0x109a1be0 // FUNCTION: SHH 0x109a1c00 // FUNCTION: SHH360 0x82d0e590 // FUNCTION: SHH360 0x82d0ab90 // FUNCTION: SHH360 0x82d0abc8 // FUNCTION: SHH360 0x82d07cc8 // FUNCTION: SHH360 0x82d07cd0 // FUNCTION: SHH360 0x82d07cd8 // FUNCTION: SHH360 0x82d07ce0 // FUNCTION: SHH360 0x82d07d00 // FUNCTION: SHH360 0x82d07d08 // FUNCTION: SHH360 0x82d07da8 // FUNCTION: SHH360 0x82d07db0 // FUNCTION: SHH360 0x82d0e5f8
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, "AxeHead_R4_Hit_High_Left", sq_idx_AxeHead_R4_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_High_FL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnBack, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(0, 39, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(40, 40, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead, TFrameRangeCondition condition(41, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_High_Left, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_High_Left) // FUNCTION: SHH 0x109a1c30 // FUNCTION: SHH 0x109a1c80 // FUNCTION: SHH 0x109a1cc0 // FUNCTION: SHH 0x109a1e40 // FUNCTION: SHH 0x109a1e60 // FUNCTION: SHH 0x109a1e80 // FUNCTION: SHH 0x109a1ea0 // FUNCTION: SHH 0x109a1ed0 // FUNCTION: SHH 0x109a1ef0 // FUNCTION: SHH 0x109a1fd0 // FUNCTION: SHH 0x109a1ff0 // FUNCTION: SHH360 0x82d0e648 // FUNCTION: SHH360 0x82d0ad38 // FUNCTION: SHH360 0x82d0ad70 // FUNCTION: SHH360 0x82d07db8 // FUNCTION: SHH360 0x82d07dc0 // FUNCTION: SHH360 0x82d07dc8 // FUNCTION: SHH360 0x82d07dd0 // FUNCTION: SHH360 0x82d07df0 // FUNCTION: SHH360 0x82d07df8 // FUNCTION: SHH360 0x82d07e98 // FUNCTION: SHH360 0x82d07ea0 // FUNCTION: SHH360 0x82d0e6b0
short sq_idx_AxeHead_R4_Hit_High_Down;
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, "AxeHead_R4_Hit_High_Down", sq_idx_AxeHead_R4_Hit_High_Down) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_High_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_HighFD"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_High_Down) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnFront, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TFrameRangeCondition condition(0, 25, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TFrameRangeCondition condition(26, 26, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead, TFrameRangeCondition condition(27, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_High_Down, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_High_Down) // FUNCTION: SHH 0x109a2020 // FUNCTION: SHH 0x109a2070 // FUNCTION: SHH 0x109a20b0 // FUNCTION: SHH 0x109a2230 // FUNCTION: SHH 0x109a2250 // FUNCTION: SHH 0x109a2270 // FUNCTION: SHH 0x109a2290 // FUNCTION: SHH 0x109a22c0 // FUNCTION: SHH 0x109a22e0 // FUNCTION: SHH 0x109a23c0 // FUNCTION: SHH 0x109a23e0 // FUNCTION: SHH360 0x82d0e700 // FUNCTION: SHH360 0x82d0aee0 // FUNCTION: SHH360 0x82d0af18 // FUNCTION: SHH360 0x82d07ea8 // FUNCTION: SHH360 0x82d07eb0 // FUNCTION: SHH360 0x82d07eb8 // FUNCTION: SHH360 0x82d07ec0 // FUNCTION: SHH360 0x82d07ee0 // FUNCTION: SHH360 0x82d07ee8 // FUNCTION: SHH360 0x82d07f88 // FUNCTION: SHH360 0x82d07f90 // FUNCTION: SHH360 0x82d0e768
short sq_idx_AxeHead_R4_Hit_Low_Front;
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, "AxeHead_R4_Hit_Low_Front", sq_idx_AxeHead_R4_Hit_Low_Front) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_Low_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_LowF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_Low_Front) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnFront, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TFrameRangeCondition condition(0, 21, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TFrameRangeCondition condition(22, 22, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead, TFrameRangeCondition condition(23, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_Low_Front, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_Low_Front) short sq_idx_AxeHead_R4_Hit_Low_Back; // FUNCTION: SHH 0x109a2410 // FUNCTION: SHH 0x109a2460 // FUNCTION: SHH 0x109a24a0 // FUNCTION: SHH 0x109a2620 // FUNCTION: SHH 0x109a2640 // FUNCTION: SHH 0x109a2660 // FUNCTION: SHH 0x109a2680 // FUNCTION: SHH 0x109a26b0 // FUNCTION: SHH 0x109a26d0 // FUNCTION: SHH 0x109a27b0 // FUNCTION: SHH 0x109a27d0 // FUNCTION: SHH360 0x82d0e7b8 // FUNCTION: SHH360 0x82d0b088 // FUNCTION: SHH360 0x82d0b0c0 // FUNCTION: SHH360 0x82d07f98 // FUNCTION: SHH360 0x82d07fa0 // FUNCTION: SHH360 0x82d07fa8 // FUNCTION: SHH360 0x82d07fb0 // FUNCTION: SHH360 0x82d07fd0 // FUNCTION: SHH360 0x82d07fd8 // FUNCTION: SHH360 0x82d08078 // FUNCTION: SHH360 0x82d08080 // FUNCTION: SHH360 0x82d0e820
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, "AxeHead_R4_Hit_Low_Back", sq_idx_AxeHead_R4_Hit_Low_Back) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_Low_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_LowB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_Low_Back) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnBack, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TFrameRangeCondition condition(0, 27, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TFrameRangeCondition condition(28, 28, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead, TFrameRangeCondition condition(29, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_Low_Back, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_Low_Back) short sq_idx_AxeHead_R4_Hit_LowL; // FUNCTION: SHH 0x109a2800 // FUNCTION: SHH 0x109a2850 // FUNCTION: SHH 0x109a2890 // FUNCTION: SHH 0x109a2a10 // FUNCTION: SHH 0x109a2a30 // FUNCTION: SHH 0x109a2a50 // FUNCTION: SHH 0x109a2a70 // FUNCTION: SHH 0x109a2aa0 // FUNCTION: SHH 0x109a2ac0 // FUNCTION: SHH 0x109a2ba0 // FUNCTION: SHH 0x109a2bc0 // FUNCTION: SHH360 0x82d0e870 // FUNCTION: SHH360 0x82d0b230 // FUNCTION: SHH360 0x82d0b268 // FUNCTION: SHH360 0x82d08088 // FUNCTION: SHH360 0x82d08090 // FUNCTION: SHH360 0x82d08098 // FUNCTION: SHH360 0x82d080a0 // FUNCTION: SHH360 0x82d080c0 // FUNCTION: SHH360 0x82d080c8 // FUNCTION: SHH360 0x82d08168 // FUNCTION: SHH360 0x82d08170 // FUNCTION: SHH360 0x82d0e8d8
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, "AxeHead_R4_Hit_LowL", sq_idx_AxeHead_R4_Hit_LowL) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_LowL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_LowL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_LowL) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnFront, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TFrameRangeCondition condition(0, 24, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TFrameRangeCondition condition(25, 25, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead, TFrameRangeCondition condition(26, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_LowL, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_LowL) short sq_idx_AxeHead_R4_Hit_LowR; // FUNCTION: SHH 0x109a2bf0 // FUNCTION: SHH 0x109a2c40 // FUNCTION: SHH 0x109a2c80 // FUNCTION: SHH 0x109a2e00 // FUNCTION: SHH 0x109a2e20 // FUNCTION: SHH 0x109a2e40 // FUNCTION: SHH 0x109a2e60 // FUNCTION: SHH 0x109a2e90 // FUNCTION: SHH 0x109a2eb0 // FUNCTION: SHH 0x109a2f90 // FUNCTION: SHH 0x109a2fb0 // FUNCTION: SHH360 0x82d0e928 // FUNCTION: SHH360 0x82d0b3d8 // FUNCTION: SHH360 0x82d0b410 // FUNCTION: SHH360 0x82d08178 // FUNCTION: SHH360 0x82d08180 // FUNCTION: SHH360 0x82d08188 // FUNCTION: SHH360 0x82d08190 // FUNCTION: SHH360 0x82d081b0 // FUNCTION: SHH360 0x82d081b8 // FUNCTION: SHH360 0x82d08258 // FUNCTION: SHH360 0x82d08260 // FUNCTION: SHH360 0x82d0e990
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, "AxeHead_R4_Hit_LowR", sq_idx_AxeHead_R4_Hit_LowR) SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_LowR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "AHD_R4_LowR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_LowR) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnFront, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TFrameRangeCondition condition(0, 21, -1), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TFrameRangeCondition condition(22, 22, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead, TFrameRangeCondition condition(23, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_LowR, char_script_AxeHead) SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_LowR) // FUNCTION: SHH 0x109a2fe0 // FUNCTION: SHH 0x109a3030 // FUNCTION: SHH 0x109a3070 // FUNCTION: SHH 0x109a31f0 // FUNCTION: SHH 0x109a3210 // FUNCTION: SHH 0x109a3230 // FUNCTION: SHH 0x109a3250 // FUNCTION: SHH 0x109a3280 // FUNCTION: SHH 0x109a32a0 // FUNCTION: SHH 0x109a3380 // FUNCTION: SHH 0x109a33a0 // FUNCTION: SHH360 0x82d0e9e0 // FUNCTION: SHH360 0x82d0b580 // FUNCTION: SHH360 0x82d0b5b8 // FUNCTION: SHH360 0x82d08268 // FUNCTION: SHH360 0x82d08270 // FUNCTION: SHH360 0x82d08278 // FUNCTION: SHH360 0x82d08280 // FUNCTION: SHH360 0x82d082a0 // FUNCTION: SHH360 0x82d082a8 // FUNCTION: SHH360 0x82d08348 // FUNCTION: SHH360 0x82d08350 // FUNCTION: SHH360 0x82d0ea48




short sq_idx_AxeHead_R4_Hit_High_Front;
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, "AxeHead_R4_Hit_High_Front", sq_idx_AxeHead_R4_Hit_High_Front) // FUNCTION: SHH 0x109a33d0 // FUNCTION: SHH360 0x82d0ea98
SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_High_Front) // FUNCTION: SHH 0x109a3420 // FUNCTION: SHH360 0x82d0b728
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_R4_HighF";
	m_speed = 1.0f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_High_Front) // FUNCTION: SHH 0x109a3460 // FUNCTION: SHH360 0x82d0b760
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a3680 // FUNCTION: SHH360 0x82d08358
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109a36a0 // FUNCTION: SHH360 0x82d08360
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a36c0 // FUNCTION: SHH360 0x82d08370

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_AxeHead_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x109a36f0 // FUNCTION: SHH360 0x82d08380





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TFrameRangeCondition condition(0, 43, -1), ) // FUNCTION: SHH 0x109a3750 // FUNCTION: SHH360 0x82d083e8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TFrameRangeCondition condition(44, 44, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x109a3770 // FUNCTION: SHH360 0x82d083f0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TFrameRangeCondition condition(45, 62, -1), ) // FUNCTION: SHH 0x109a3850 // FUNCTION: SHH360 0x82d08490
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TFrameRangeCondition condition(63, 63, 0), if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); }) // FUNCTION: SHH 0x109a3870 // FUNCTION: SHH360 0x82d08498


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead, TFrameRangeCondition condition(64, -1, -1), ) // FUNCTION: SHH 0x109a38b0 // FUNCTION: SHH360 0x82d084f8
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_High_Front, char_script_AxeHead) // FUNCTION: SHH 0x109a38d0 // FUNCTION: SHH360 0x82d08500

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_High_Front) // FUNCTION: SHH360 0x82d0eb00



short sq_idx_AxeHead_R4_Hit_High_Back;
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, "AxeHead_R4_Hit_High_Back", sq_idx_AxeHead_R4_Hit_High_Back) // FUNCTION: SHH 0x109a3900 // FUNCTION: SHH360 0x82d0eb50
SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_High_Back) // FUNCTION: SHH 0x109a3950 // FUNCTION: SHH360 0x82d0b960
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_falling);

	m_animName = "AHD_R4_HighB";
	m_speed = 1.0f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_High_Back) // FUNCTION: SHH 0x109a39a0 // FUNCTION: SHH360 0x82d0b9a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a3bc0 // FUNCTION: SHH360 0x82d08508
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109a3be0 // FUNCTION: SHH360 0x82d08510
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a3c00 // FUNCTION: SHH360 0x82d08520

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_AxeHead_OnFront_Death, 0, 10, false); } else { c.Blend(sq_idx_AxeHead_OnFront, 0, 10, false); }) // FUNCTION: SHH 0x109a3c30 // FUNCTION: SHH360 0x82d08530





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x109a3c90 // FUNCTION: SHH360 0x82d08598
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(40, 40, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x109a3cb0 // FUNCTION: SHH360 0x82d085a0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(41, 54, -1), ) // FUNCTION: SHH 0x109a3d90 // FUNCTION: SHH360 0x82d08640
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(55, 55, 0), if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_AxeHead_OnFront_Death, 0, 10, false); }) // FUNCTION: SHH 0x109a3db0 // FUNCTION: SHH360 0x82d08648


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x109a3df0 // FUNCTION: SHH360 0x82d086a8
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_High_Back, char_script_AxeHead) // FUNCTION: SHH 0x109a3e10 // FUNCTION: SHH360 0x82d086b0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_High_Back) // FUNCTION: SHH360 0x82d0ebb8




short sq_idx_AxeHead_R4_Hit_High_Up;
SCRIPT_SEQUENCE(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, "AxeHead_R4_Hit_High_Up", sq_idx_AxeHead_R4_Hit_High_Up) // FUNCTION: SHH 0x109a3e40 // FUNCTION: SHH360 0x82d0ec08
SCRIPT_SEQUENCE_INIT(seq_AxeHead_R4_Hit_High_Up) // FUNCTION: SHH 0x109a3e90 // FUNCTION: SHH360 0x82d0bba0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_falling);

	m_animName = "AHD_R4_HighFU";
	m_speed = 1.0f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R4_Hit_High_Up) // FUNCTION: SHH 0x109a3ee0 // FUNCTION: SHH360 0x82d0bbe0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a4100 // FUNCTION: SHH360 0x82d086b8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109a4120 // FUNCTION: SHH360 0x82d086c0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a4140 // FUNCTION: SHH360 0x82d086d0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); } else { c.Blend(sq_idx_AxeHead_OnBack, 0, 10, false); }) // FUNCTION: SHH 0x109a4170 // FUNCTION: SHH360 0x82d086e0





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(0, 40, -1), ) // FUNCTION: SHH 0x109a41d0 // FUNCTION: SHH360 0x82d08748
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(41, 41, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_spine3"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x109a41f0 // FUNCTION: SHH360 0x82d08750

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(42, 54, -1), ) // FUNCTION: SHH 0x109a42d0 // FUNCTION: SHH360 0x82d087f0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(55, 55, 0), if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); }) // FUNCTION: SHH 0x109a42f0 // FUNCTION: SHH360 0x82d087f8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead, TFrameRangeCondition condition(56, -1, -1), ) // FUNCTION: SHH 0x109a4330 // FUNCTION: SHH360 0x82d08858
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R4_Hit_High_Up, char_script_AxeHead) // FUNCTION: SHH 0x109a4350 // FUNCTION: SHH360 0x82d08860

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R4_Hit_High_Up) // FUNCTION: SHH360 0x82d0ec70





short sq_idx_AxeHead_R2_OnKnees;
SCRIPT_SEQUENCE(seq_AxeHead_R2_OnKnees, char_script_AxeHead, "AxeHead_R2_OnKnees", sq_idx_AxeHead_R2_OnKnees) // FUNCTION: SHH 0x109a4380 // FUNCTION: SHH360 0x82d0ecc0
SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_OnKnees) // FUNCTION: SHH 0x109a43d0 // FUNCTION: SHH360 0x82d0bde0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_vulnerable);
	m_animName = "AHD_R3_Legs";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_OnKnees) // FUNCTION: SHH 0x109a4420 // FUNCTION: SHH360 0x82d0be28
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_OnKnees, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a4500 // FUNCTION: SHH360 0x82d08868
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_OnKnees, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a4520 // FUNCTION: SHH360 0x82d08870

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_OnKnees, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a4560 // FUNCTION: SHH360 0x82d08898

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_OnKnees, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a4580 // FUNCTION: SHH360 0x82d088a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_OnKnees, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a45b0 // FUNCTION: SHH360 0x82d088b0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_OnKnees, char_script_AxeHead) // FUNCTION: SHH 0x109a45d0 // FUNCTION: SHH360 0x82d088b8
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_OnKnees) // FUNCTION: SHH360 0x82d0ed28



short sq_idx_AxeHead_R2_LegL;
SCRIPT_SEQUENCE(seq_AxeHead_R2_LegL, char_script_AxeHead, "AxeHead_R2_LegL", sq_idx_AxeHead_R2_LegL) // FUNCTION: SHH 0x109a4600 // FUNCTION: SHH360 0x82d0ed78
SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_LegL) // FUNCTION: SHH 0x109a4650 // FUNCTION: SHH360 0x82d0bf18
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "AHD_R2_LegR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_LegL) // FUNCTION: SHH 0x109a46a0 // FUNCTION: SHH360 0x82d0bf60
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegL, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a4780 // FUNCTION: SHH360 0x82d088c0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a47a0 // FUNCTION: SHH360 0x82d088c8

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a47e0 // FUNCTION: SHH360 0x82d088f0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a4800 // FUNCTION: SHH360 0x82d088f8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegL, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a4830 // FUNCTION: SHH360 0x82d08908
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_LegL, char_script_AxeHead) // FUNCTION: SHH 0x109a4850 // FUNCTION: SHH360 0x82d08910
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_LegL) // FUNCTION: SHH360 0x82d0ede0



short sq_idx_AxeHead_R2_LegR;
SCRIPT_SEQUENCE(seq_AxeHead_R2_LegR, char_script_AxeHead, "AxeHead_R2_LegR", sq_idx_AxeHead_R2_LegR) // FUNCTION: SHH 0x109a4880 // FUNCTION: SHH360 0x82d0ee30
SCRIPT_SEQUENCE_INIT(seq_AxeHead_R2_LegR) // FUNCTION: SHH 0x109a48d0 // FUNCTION: SHH360 0x82d0c050
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "AHD_R2_LegL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R2_LegR) // FUNCTION: SHH 0x109a4920 // FUNCTION: SHH360 0x82d0c098
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a4a00 // FUNCTION: SHH360 0x82d08918
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a4a20 // FUNCTION: SHH360 0x82d08920

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a4a60 // FUNCTION: SHH360 0x82d08948

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a4a80 // FUNCTION: SHH360 0x82d08950
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R2_LegR, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a4ab0 // FUNCTION: SHH360 0x82d08960
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R2_LegR, char_script_AxeHead) // FUNCTION: SHH 0x109a4ad0 // FUNCTION: SHH360 0x82d08968
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R2_LegR) // FUNCTION: SHH360 0x82d0ee98




short sq_idx_AxeHead_Stunned;
SCRIPT_SEQUENCE(seq_AxeHead_Stunned, char_script_AxeHead, "AxeHead_Stunned", sq_idx_AxeHead_Stunned) // FUNCTION: SHH 0x109a4b00 // FUNCTION: SHH360 0x82d0eee8

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Stunned) // FUNCTION: SHH 0x109a4b50 // FUNCTION: SHH360 0x82d0c188
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_Stunned_Idle";
	m_speed = 0.75f;


SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Stunned) // FUNCTION: SHH 0x109a4bb0 // FUNCTION: SHH360 0x82d0c1d8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Stunned, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a4c50 // FUNCTION: SHH360 0x82d08970
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Stunned, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.iTimeSpentInSeq = 0;) // FUNCTION: SHH 0x109a4c70 // FUNCTION: SHH360 0x82d08978
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Stunned, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a4ca0 // FUNCTION: SHH360 0x82d08988
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Stunned, char_script_AxeHead) // FUNCTION: SHH 0x109a4cc0 // FUNCTION: SHH360 0x82d08990
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1;
	if (c.iTimeSpentInSeq == 150)
	{
		c.Stun_Change(27.5f);
	}
	if (c.iTimeSpentInSeq >= 150)
	{
		c.AI_Blend(true, sq_idx_AxeHead_SliceUp, 0, 10, false, 24);
	}
	if (c.iTimeSpentInSeq > 150)
	{
		c.Blend(sq_idx_AxeHead_StunnedToIdle, 0, 10, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Stunned) // FUNCTION: SHH360 0x82d0ef50

short sq_idx_AxeHead_StunnedToIdle;
SCRIPT_SEQUENCE(seq_AxeHead_StunnedToIdle, char_script_AxeHead, "AxeHead_StunnedToIdle", sq_idx_AxeHead_StunnedToIdle) // FUNCTION: SHH 0x109a4d70 // FUNCTION: SHH360 0x82d0efa0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_StunnedToIdle) // FUNCTION: SHH 0x109a4dc0 // FUNCTION: SHH360 0x82d0c298
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AHD_StunnedToIdle";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_StunnedToIdle) // FUNCTION: SHH 0x109a4df0 // FUNCTION: SHH360 0x82d0c2b8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_StunnedToIdle, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a4e90 // FUNCTION: SHH360 0x82d08a38
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_StunnedToIdle, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a4eb0 // FUNCTION: SHH360 0x82d08a40
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_StunnedToIdle, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a4ed0 // FUNCTION: SHH360 0x82d08a48

SCRIPT_SEQUENCE_TICK(seq_AxeHead_StunnedToIdle, char_script_AxeHead) // FUNCTION: SHH 0x109a4f00 // FUNCTION: SHH360 0x82d08a58

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_StunnedToIdle) // FUNCTION: SHH360 0x82d0f008




short sq_idx_AxeHead_Ragdoll_Test;
SCRIPT_SEQUENCE(seq_AxeHead_Ragdoll_Test, char_script_AxeHead, "AxeHead_Ragdoll_Test", sq_idx_AxeHead_Ragdoll_Test) // FUNCTION: SHH 0x109a4f30 // FUNCTION: SHH360 0x82d0f058

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Ragdoll_Test) // FUNCTION: SHH 0x109a4f80 // FUNCTION: SHH360 0x82d0c378
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_R4_HighF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Ragdoll_Test) // FUNCTION: SHH 0x109a4fc0 // FUNCTION: SHH360 0x82d0c3b0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Ragdoll_Test, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a50e0 // FUNCTION: SHH360 0x82d08a60
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Ragdoll_Test, char_script_AxeHead, TFrameRangeCondition condition(0, 13, -1), ) // FUNCTION: SHH 0x109a5100 // FUNCTION: SHH360 0x82d08a68
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Ragdoll_Test, char_script_AxeHead, TFrameRangeCondition condition(14, 14, 0), c.Phys_EnableDeathCollision(true);) // FUNCTION: SHH 0x109a5120 // FUNCTION: SHH360 0x82d08a70


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Ragdoll_Test, char_script_AxeHead, TFrameRangeCondition condition(15, -1, -1), ) // FUNCTION: SHH 0x109a5140 // FUNCTION: SHH360 0x82d08a80
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Ragdoll_Test, char_script_AxeHead) // FUNCTION: SHH 0x109a5160 // FUNCTION: SHH360 0x82d08a88

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Ragdoll_Test) // FUNCTION: SHH360 0x82d0f0c0




short sq_idx_AxeHead_OnBack;
SCRIPT_SEQUENCE(seq_AxeHead_OnBack, char_script_AxeHead, "AxeHead_OnBack", sq_idx_AxeHead_OnBack) // FUNCTION: SHH 0x109a5190 // FUNCTION: SHH360 0x82d0f110

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnBack) // FUNCTION: SHH 0x109a51e0 // FUNCTION: SHH360 0x82d0c4d8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "AHD_OnBack";
	m_speed = 1.75f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnBack) // FUNCTION: SHH 0x109a5230 // FUNCTION: SHH360 0x82d0c518
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a5310 // FUNCTION: SHH360 0x82d08a90




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x109a5330 // FUNCTION: SHH360 0x82d08a98




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x109a5350 // FUNCTION: SHH360 0x82d08aa0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); }) // FUNCTION: SHH 0x109a5370 // FUNCTION: SHH360 0x82d08aa8




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a53b0 // FUNCTION: SHH360 0x82d08b08
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnBack, char_script_AxeHead) // FUNCTION: SHH 0x109a53d0 // FUNCTION: SHH360 0x82d08b10
	c.iOnGroundTimer = c.iOnGroundTimer + 1;
	if (c.iOnGroundTimer >= 30)
	{
		c.Blend(sq_idx_AxeHead_OnBack_Recovery, 0, 10, false);
		c.iOnGroundTimer = 0;
	}
	if (c.Health_GetPoints() <= 0.0f)
	{
		c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnBack) // FUNCTION: SHH360 0x82d0f178



short sq_idx_AxeHead_OnBack_Looped;
SCRIPT_SEQUENCE(seq_AxeHead_OnBack_Looped, char_script_AxeHead, "AxeHead_OnBack_Looped", sq_idx_AxeHead_OnBack_Looped) // FUNCTION: SHH 0x109a5470 // FUNCTION: SHH360 0x82d0f1c8

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnBack_Looped) // FUNCTION: SHH 0x109a54c0 // FUNCTION: SHH360 0x82d0c608
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "AHD_OnBack";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnBack_Looped) // FUNCTION: SHH 0x109a54f0 // FUNCTION: SHH360 0x82d0c630
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Looped, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a5570 // FUNCTION: SHH360 0x82d08ba8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Looped, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a5590 // FUNCTION: SHH360 0x82d08bb0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnBack_Looped, char_script_AxeHead) // FUNCTION: SHH 0x109a55b0 // FUNCTION: SHH360 0x82d08bb8
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnBack_Looped) // FUNCTION: SHH360 0x82d0f230



short sq_idx_AxeHead_OnBack_Recovery;
SCRIPT_SEQUENCE(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, "AxeHead_OnBack_Recovery", sq_idx_AxeHead_OnBack_Recovery) // FUNCTION: SHH 0x109a55e0 // FUNCTION: SHH360 0x82d0f280

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnBack_Recovery) // FUNCTION: SHH 0x109a5630 // FUNCTION: SHH360 0x82d0c6d8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "AHD_OnBack_Recovery_Slow";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnBack_Recovery) // FUNCTION: SHH 0x109a5670 // FUNCTION: SHH360 0x82d0c710
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a5930 // FUNCTION: SHH360 0x82d08bc0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a5950 // FUNCTION: SHH360 0x82d08bc8





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a5990 // FUNCTION: SHH360 0x82d08bf0





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a59b0 // FUNCTION: SHH360 0x82d08bf8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x109a59e0 // FUNCTION: SHH360 0x82d08c08

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TLengthModCondition condition(6), ) // FUNCTION: SHH 0x109a5a00 // FUNCTION: SHH360 0x82d08c10
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TFrameRangeCondition condition(9, 23, -1), ) // FUNCTION: SHH 0x109a5a20 // FUNCTION: SHH360 0x82d08c18
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TFrameRangeCondition condition(24, 24, 0), ) // FUNCTION: SHH 0x109a5a40 // FUNCTION: SHH360 0x82d08c20

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TLengthModCondition condition(-1), ) // FUNCTION: SHH 0x109a5a60 // FUNCTION: SHH360 0x82d08c28
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TFrameRangeCondition condition(25, 64, -1), ) // FUNCTION: SHH 0x109a5a80 // FUNCTION: SHH360 0x82d08c30
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TFrameRangeCondition condition(65, 65, 0), c.CurSequence_SetCategory(14, false, -1);) // FUNCTION: SHH 0x109a5aa0 // FUNCTION: SHH360 0x82d08c38


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Recovery, char_script_AxeHead, TFrameRangeCondition condition(66, -1, -1), ) // FUNCTION: SHH 0x109a5ad0 // FUNCTION: SHH360 0x82d08c50
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnBack_Recovery, char_script_AxeHead) // FUNCTION: SHH 0x109a5af0 // FUNCTION: SHH360 0x82d08c58

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnBack_Recovery) // FUNCTION: SHH360 0x82d0f2e8



short sq_idx_AxeHead_OnBack_RecoverFast;
SCRIPT_SEQUENCE(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, "AxeHead_OnBack_RecoverFast", sq_idx_AxeHead_OnBack_RecoverFast) // FUNCTION: SHH 0x109a5b20 // FUNCTION: SHH360 0x82d0f338

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnBack_RecoverFast) // FUNCTION: SHH 0x109a5b70 // FUNCTION: SHH360 0x82d0c990
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "AHD_OnBack_Recovery_Fast";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnBack_RecoverFast) // FUNCTION: SHH 0x109a5bb0 // FUNCTION: SHH360 0x82d0c9c8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a5d30 // FUNCTION: SHH360 0x82d08c60
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a5d50 // FUNCTION: SHH360 0x82d08c68





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a5d90 // FUNCTION: SHH360 0x82d08c90





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Stun_GetCurrent() < 0.0f) { c.Blend(sq_idx_AxeHead_Stunned, 0, 10, false); } c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a5db0 // FUNCTION: SHH360 0x82d08c98




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x109a5e00 // FUNCTION: SHH360 0x82d08d08
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TFrameRangeCondition condition(25, 25, 0), c.CurSequence_SetCategory(14, false, -1);) // FUNCTION: SHH 0x109a5e20 // FUNCTION: SHH360 0x82d08d10


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead, TFrameRangeCondition condition(26, -1, -1), ) // FUNCTION: SHH 0x109a5e50 // FUNCTION: SHH360 0x82d08d28
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnBack_RecoverFast, char_script_AxeHead) // FUNCTION: SHH 0x109a5e70 // FUNCTION: SHH360 0x82d08d30

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnBack_RecoverFast) // FUNCTION: SHH360 0x82d0f3a0



short sq_idx_AxeHead_OnFront;
SCRIPT_SEQUENCE(seq_AxeHead_OnFront, char_script_AxeHead, "AxeHead_OnFront", sq_idx_AxeHead_OnFront) // FUNCTION: SHH 0x109a5ea0 // FUNCTION: SHH360 0x82d0f3f0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnFront) // FUNCTION: SHH 0x109a5ef0 // FUNCTION: SHH360 0x82d0cb38
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "AHD_OnFront";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnFront) // FUNCTION: SHH 0x109a5f50 // FUNCTION: SHH360 0x82d0cb88
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a6030 // FUNCTION: SHH360 0x82d08d38

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x109a6050 // FUNCTION: SHH360 0x82d08d40

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x109a6070 // FUNCTION: SHH360 0x82d08d48
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_AxeHead_OnFront_Death, 0, 10, false); } if (c.iOnGroundTimer >= 30) { c.Blend(sq_idx_AxeHead_OnFront_Recovery, 0, 10, false); c.iOnGroundTimer = 0; }) // FUNCTION: SHH 0x109a6090 // FUNCTION: SHH360 0x82d08d50









	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a6100 // FUNCTION: SHH360 0x82d08de0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnFront, char_script_AxeHead) // FUNCTION: SHH 0x109a6120 // FUNCTION: SHH360 0x82d08de8
	c.iOnGroundTimer = c.iOnGroundTimer + 1; if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_AxeHead_OnFront_Death, 0, 10, false); }



SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnFront) // FUNCTION: SHH360 0x82d0f458



short sq_idx_AxeHead_OnFront_Looped;
SCRIPT_SEQUENCE(seq_AxeHead_OnFront_Looped, char_script_AxeHead, "AxeHead_OnFront_Looped", sq_idx_AxeHead_OnFront_Looped) // FUNCTION: SHH 0x109a6190 // FUNCTION: SHH360 0x82d0f4a8

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnFront_Looped) // FUNCTION: SHH 0x109a61e0 // FUNCTION: SHH360 0x82d0cc78
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "AHD_OnFront";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnFront_Looped) // FUNCTION: SHH 0x109a6210 // FUNCTION: SHH360 0x82d0cca0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Looped, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a6290 // FUNCTION: SHH360 0x82d08e58
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Looped, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a62b0 // FUNCTION: SHH360 0x82d08e60
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnFront_Looped, char_script_AxeHead) // FUNCTION: SHH 0x109a62d0 // FUNCTION: SHH360 0x82d08e68
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnFront_Looped) // FUNCTION: SHH360 0x82d0f510



short sq_idx_AxeHead_R_OnFront;
SCRIPT_SEQUENCE(seq_AxeHead_R_OnFront, char_script_AxeHead, "AxeHead_R_OnFront", sq_idx_AxeHead_R_OnFront) // FUNCTION: SHH 0x109a6300 // FUNCTION: SHH360 0x82d0f560

SCRIPT_SEQUENCE_INIT(seq_AxeHead_R_OnFront) // FUNCTION: SHH 0x109a6350 // FUNCTION: SHH360 0x82d0cd48
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_R_OnFront";
	m_speed = 1.75f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R_OnFront) // FUNCTION: SHH 0x109a63a0 // FUNCTION: SHH360 0x82d0cd88
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnFront, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a6480 // FUNCTION: SHH360 0x82d08e70
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnFront, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a64a0 // FUNCTION: SHH360 0x82d08e78


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnFront, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a64e0 // FUNCTION: SHH360 0x82d08ea0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnFront, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnFront_RecoverFast, 0, 10, false);) // FUNCTION: SHH 0x109a6500 // FUNCTION: SHH360 0x82d08ea8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnFront, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a6530 // FUNCTION: SHH360 0x82d08ec8
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R_OnFront, char_script_AxeHead) // FUNCTION: SHH 0x109a6550 // FUNCTION: SHH360 0x82d08ed0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R_OnFront) // FUNCTION: SHH360 0x82d0f5c8



short sq_idx_AxeHead_OnFront_Recovery;
SCRIPT_SEQUENCE(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, "AxeHead_OnFront_Recovery", sq_idx_AxeHead_OnFront_Recovery) // FUNCTION: SHH 0x109a6580 // FUNCTION: SHH360 0x82d0f618

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnFront_Recovery) // FUNCTION: SHH 0x109a65d0 // FUNCTION: SHH360 0x82d0ce78
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "AHD_OnFront_Recovery_Slow";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnFront_Recovery) // FUNCTION: SHH 0x109a6610 // FUNCTION: SHH360 0x82d0ceb0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a68d0 // FUNCTION: SHH360 0x82d08ed8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a68f0 // FUNCTION: SHH360 0x82d08ee0





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a6930 // FUNCTION: SHH360 0x82d08f08





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109a6950 // FUNCTION: SHH360 0x82d08f10


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TFrameRangeCondition condition(0, 8, -1), ) // FUNCTION: SHH 0x109a6980 // FUNCTION: SHH360 0x82d08f20

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TLengthModCondition condition(6), ) // FUNCTION: SHH 0x109a69a0 // FUNCTION: SHH360 0x82d08f28
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TFrameRangeCondition condition(9, 23, -1), ) // FUNCTION: SHH 0x109a69c0 // FUNCTION: SHH360 0x82d08f30
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TFrameRangeCondition condition(24, 24, 0), ) // FUNCTION: SHH 0x109a69e0 // FUNCTION: SHH360 0x82d08f38

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TLengthModCondition condition(-1), ) // FUNCTION: SHH 0x109a6a00 // FUNCTION: SHH360 0x82d08f40
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TFrameRangeCondition condition(25, 64, -1), ) // FUNCTION: SHH 0x109a6a20 // FUNCTION: SHH360 0x82d08f48
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TFrameRangeCondition condition(65, 65, 0), c.CurSequence_SetCategory(17, false, -1);) // FUNCTION: SHH 0x109a6a40 // FUNCTION: SHH360 0x82d08f50


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Recovery, char_script_AxeHead, TFrameRangeCondition condition(66, -1, -1), ) // FUNCTION: SHH 0x109a6a70 // FUNCTION: SHH360 0x82d08f68
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnFront_Recovery, char_script_AxeHead) // FUNCTION: SHH 0x109a6a90 // FUNCTION: SHH360 0x82d08f70
	if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnFront_Recovery) // FUNCTION: SHH360 0x82d0f680



short sq_idx_AxeHead_OnFront_RecoverFast;
SCRIPT_SEQUENCE(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, "AxeHead_OnFront_RecoverFast", sq_idx_AxeHead_OnFront_RecoverFast) // FUNCTION: SHH 0x109a6ae0 // FUNCTION: SHH360 0x82d0f6d0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnFront_RecoverFast) // FUNCTION: SHH 0x109a6b30 // FUNCTION: SHH360 0x82d0d130
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "AHD_OnFront_Recovery_Fast";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnFront_RecoverFast) // FUNCTION: SHH 0x109a6b70 // FUNCTION: SHH360 0x82d0d168
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a6cf0 // FUNCTION: SHH360 0x82d08fd0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a6d10 // FUNCTION: SHH360 0x82d08fd8





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a6d50 // FUNCTION: SHH360 0x82d09000





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Stun_GetCurrent() < 0.0f) { c.Blend(sq_idx_AxeHead_Stunned, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x109a6d70 // FUNCTION: SHH360 0x82d09008





	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x109a6dc0 // FUNCTION: SHH360 0x82d09088
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TFrameRangeCondition condition(25, 25, 0), c.CurSequence_SetCategory(17, false, -1);) // FUNCTION: SHH 0x109a6de0 // FUNCTION: SHH360 0x82d09090


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead, TFrameRangeCondition condition(26, -1, -1), ) // FUNCTION: SHH 0x109a6e10 // FUNCTION: SHH360 0x82d090a8
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnFront_RecoverFast, char_script_AxeHead) // FUNCTION: SHH 0x109a6e30 // FUNCTION: SHH360 0x82d090b0
	if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_AxeHead_OnBack_Death, 0, 10, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnFront_RecoverFast) // FUNCTION: SHH360 0x82d0f738





short sq_idx_AxeHead_R_OnBack;
SCRIPT_SEQUENCE(seq_AxeHead_R_OnBack, char_script_AxeHead, "AxeHead_R_OnBack", sq_idx_AxeHead_R_OnBack) // FUNCTION: SHH 0x109a6e80 // FUNCTION: SHH360 0x82d0f788

SCRIPT_SEQUENCE_INIT(seq_AxeHead_R_OnBack) // FUNCTION: SHH 0x109a6ed0 // FUNCTION: SHH360 0x82d0d2d8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "AHD_R_OnBack";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_R_OnBack) // FUNCTION: SHH 0x109a6f10 // FUNCTION: SHH360 0x82d0d310
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnBack, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a6ff0 // FUNCTION: SHH360 0x82d09110
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnBack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 2.0f);

		c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x109a7010 // FUNCTION: SHH360 0x82d09118
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnBack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.GrowingBound_Enable(false, 0, 0.1f);

		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a7070 // FUNCTION: SHH360 0x82d09180
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnBack, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_OnBack_RecoverFast, 0, 10, false);) // FUNCTION: SHH 0x109a70b0 // FUNCTION: SHH360 0x82d091c8


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_R_OnBack, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a70e0 // FUNCTION: SHH360 0x82d091e8
SCRIPT_SEQUENCE_TICK(seq_AxeHead_R_OnBack, char_script_AxeHead) // FUNCTION: SHH 0x109a7100 // FUNCTION: SHH360 0x82d091f0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_R_OnBack) // FUNCTION: SHH360 0x82d0f7f0




short sq_idx_AxeHead_Death_FallForward;
SCRIPT_SEQUENCE(seq_AxeHead_Death_FallForward, char_script_AxeHead, "AxeHead_Death_FallForward", sq_idx_AxeHead_Death_FallForward) // FUNCTION: SHH 0x109a7130 // FUNCTION: SHH360 0x82d0f840

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Death_FallForward) // FUNCTION: SHH 0x109a7180 // FUNCTION: SHH360 0x82d0d400
	m_defaultCategory.Set(_sqcat_inair);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_R4_HighB";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Death_FallForward) // FUNCTION: SHH 0x109a71d0 // FUNCTION: SHH360 0x82d0d440
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallForward, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a7290 // FUNCTION: SHH360 0x82d091f8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallForward, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 2.0f);
		c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);

		c.SnapFriction();) // FUNCTION: SHH 0x109a72b0 // FUNCTION: SHH360 0x82d09200
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallForward, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.GrowingBound_Enable(false, 0, 0.1f);

		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a7310 // FUNCTION: SHH360 0x82d09270
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallForward, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a7350 // FUNCTION: SHH360 0x82d092b8
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Death_FallForward, char_script_AxeHead) // FUNCTION: SHH 0x109a7370 // FUNCTION: SHH360 0x82d092c0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Death_FallForward) // FUNCTION: SHH360 0x82d0f8a8



short sq_idx_AxeHead_Death_FallBackward;
SCRIPT_SEQUENCE(seq_AxeHead_Death_FallBackward, char_script_AxeHead, "AxeHead_Death_FallBackward", sq_idx_AxeHead_Death_FallBackward) // FUNCTION: SHH 0x109a73a0 // FUNCTION: SHH360 0x82d0f8f8

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Death_FallBackward) // FUNCTION: SHH 0x109a73f0 // FUNCTION: SHH360 0x82d0d518
	m_defaultCategory.Set(_sqcat_inair);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_R4_High_Up";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Death_FallBackward) // FUNCTION: SHH 0x109a7440 // FUNCTION: SHH360 0x82d0d558
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallBackward, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a7500 // FUNCTION: SHH360 0x82d092c8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallBackward, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 2.0f);
		c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);

		c.SnapFriction();) // FUNCTION: SHH 0x109a7520 // FUNCTION: SHH360 0x82d092d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallBackward, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.GrowingBound_Enable(false, 0, 0.1f);

		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109a7580 // FUNCTION: SHH360 0x82d09340
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Death_FallBackward, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a75c0 // FUNCTION: SHH360 0x82d09388
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Death_FallBackward, char_script_AxeHead) // FUNCTION: SHH 0x109a75e0 // FUNCTION: SHH360 0x82d09390

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Death_FallBackward) // FUNCTION: SHH360 0x82d0f960



short sq_idx_AxeHead_OnFront_Death;
SCRIPT_SEQUENCE(seq_AxeHead_OnFront_Death, char_script_AxeHead, "AxeHead_OnFront_Death", sq_idx_AxeHead_OnFront_Death) // FUNCTION: SHH 0x109a7610 // FUNCTION: SHH360 0x82d0f9b0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnFront_Death) // FUNCTION: SHH 0x109a7660 // FUNCTION: SHH360 0x82d0d630
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_D_OnFront";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnFront_Death) // FUNCTION: SHH 0x109a76a0 // FUNCTION: SHH360 0x82d0d668
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Death, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a7760 // FUNCTION: SHH360 0x82d09398
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Death, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 2.0f);

		c.SnapFriction();) // FUNCTION: SHH 0x109a7780 // FUNCTION: SHH360 0x82d093a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Death, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x109a77c0 // FUNCTION: SHH360 0x82d093e8



	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnFront_Death, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a77f0 // FUNCTION: SHH360 0x82d09400
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnFront_Death, char_script_AxeHead) // FUNCTION: SHH 0x109a7810 // FUNCTION: SHH360 0x82d09408

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnFront_Death) // FUNCTION: SHH360 0x82d0fa18



short sq_idx_AxeHead_OnBack_Death;
SCRIPT_SEQUENCE(seq_AxeHead_OnBack_Death, char_script_AxeHead, "AxeHead_OnBack_Death", sq_idx_AxeHead_OnBack_Death) // FUNCTION: SHH 0x109a7840 // FUNCTION: SHH360 0x82d0fa68

SCRIPT_SEQUENCE_INIT(seq_AxeHead_OnBack_Death) // FUNCTION: SHH 0x109a7890 // FUNCTION: SHH360 0x82d0d740
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "AHD_D_OnBack";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_OnBack_Death) // FUNCTION: SHH 0x109a78d0 // FUNCTION: SHH360 0x82d0d778
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Death, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109a7990 // FUNCTION: SHH360 0x82d09410
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Death, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 2.0f);
		c.SnapFriction();) // FUNCTION: SHH 0x109a79b0 // FUNCTION: SHH360 0x82d09418
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Death, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x109a79f0 // FUNCTION: SHH360 0x82d09460


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_OnBack_Death, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109a7a20 // FUNCTION: SHH360 0x82d09478
SCRIPT_SEQUENCE_TICK(seq_AxeHead_OnBack_Death, char_script_AxeHead) // FUNCTION: SHH 0x109a7a40 // FUNCTION: SHH360 0x82d09480

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_OnBack_Death) // FUNCTION: SHH360 0x82d0fad0
// FUNCTION: SHH360 0x82d06f90 ??0TLengthModCondition@scripting@@QAA@H@Z

// FUNCTION: SHH360 0x831b7570 static ??__Eseq_AxeHead_R1_Hit_High_Back_inst@seq_AxeHead_R1_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b75e8 static ??__Eseq_AxeHead_R1_Hit_High_Left_inst@seq_AxeHead_R1_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7660 static ??__Eseq_AxeHead_R1_Hit_High_Right_inst@seq_AxeHead_R1_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b76d8 static ??__Eseq_AxeHead_R1_Hit_High_Up_inst@seq_AxeHead_R1_Hit_High_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7750 static ??__Eseq_AxeHead_R1_Hit_High_Down_inst@seq_AxeHead_R1_Hit_High_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b77c8 static ??__Eseq_AxeHead_R1_Hit_From_Right_inst@seq_AxeHead_R1_Hit_From_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7840 static ??__Eseq_AxeHead_R1_Hit_From_Left_inst@seq_AxeHead_R1_Hit_From_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b78b8 static ??__Eseq_AxeHead_R2_Hit_High_Back_inst@seq_AxeHead_R2_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7930 static ??__Eseq_AxeHead_R2_Hit_High_Left_inst@seq_AxeHead_R2_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b79a8 static ??__Eseq_AxeHead_R2_Hit_High_Right_inst@seq_AxeHead_R2_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7a20 static ??__Eseq_AxeHead_R2_Hit_High_Up_inst@seq_AxeHead_R2_Hit_High_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7a98 static ??__Eseq_AxeHead_R2_Hit_High_Down_inst@seq_AxeHead_R2_Hit_High_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7b10 static ??__Eseq_AxeHead_R2_Hit_From_Right_inst@seq_AxeHead_R2_Hit_From_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7b88 static ??__Eseq_AxeHead_R2_Hit_From_Left_inst@seq_AxeHead_R2_Hit_From_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7c00 static ??__Eseq_AxeHead_R3_Hit_High_Up_inst@seq_AxeHead_R3_Hit_High_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7c78 static ??__Eseq_AxeHead_R3_Hit_High_Right_inst@seq_AxeHead_R3_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7cf0 static ??__Eseq_AxeHead_R3_Hit_High_Left_inst@seq_AxeHead_R3_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7d68 static ??__Eseq_AxeHead_R3_Hit_High_Down_inst@seq_AxeHead_R3_Hit_High_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7de0 static ??__Eseq_AxeHead_R3_Hit_High_Up_ToStun_inst@seq_AxeHead_R3_Hit_High_Up_ToStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7e58 static ??__Eseq_AxeHead_R4_Hit_High_Right_inst@seq_AxeHead_R4_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7ed0 static ??__Eseq_AxeHead_R4_Hit_High_Left_inst@seq_AxeHead_R4_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7f48 static ??__Eseq_AxeHead_R4_Hit_High_Down_inst@seq_AxeHead_R4_Hit_High_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7fc0 static ??__Eseq_AxeHead_R4_Hit_Low_Front_inst@seq_AxeHead_R4_Hit_Low_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8038 static ??__Eseq_AxeHead_R4_Hit_Low_Back_inst@seq_AxeHead_R4_Hit_Low_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b80b0 static ??__Eseq_AxeHead_R4_Hit_LowL_inst@seq_AxeHead_R4_Hit_LowL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8128 static ??__Eseq_AxeHead_R4_Hit_LowR_inst@seq_AxeHead_R4_Hit_LowR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b81a0 static ??__Eseq_AxeHead_R4_Hit_High_Front_inst@seq_AxeHead_R4_Hit_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8218 static ??__Eseq_AxeHead_R4_Hit_High_Back_inst@seq_AxeHead_R4_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8290 static ??__Eseq_AxeHead_R4_Hit_High_Up_inst@seq_AxeHead_R4_Hit_High_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8308 static ??__Eseq_AxeHead_R2_OnKnees_inst@seq_AxeHead_R2_OnKnees_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8380 static ??__Eseq_AxeHead_R2_LegL_inst@seq_AxeHead_R2_LegL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b83f8 static ??__Eseq_AxeHead_R2_LegR_inst@seq_AxeHead_R2_LegR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8470 static ??__Eseq_AxeHead_Stunned_inst@seq_AxeHead_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b84e8 static ??__Eseq_AxeHead_StunnedToIdle_inst@seq_AxeHead_StunnedToIdle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8560 static ??__Eseq_AxeHead_Ragdoll_Test_inst@seq_AxeHead_Ragdoll_Test_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b85d8 static ??__Eseq_AxeHead_OnBack_inst@seq_AxeHead_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8650 static ??__Eseq_AxeHead_OnBack_Looped_inst@seq_AxeHead_OnBack_Looped_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b86c8 static ??__Eseq_AxeHead_OnBack_Recovery_inst@seq_AxeHead_OnBack_Recovery_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8740 static ??__Eseq_AxeHead_OnBack_RecoverFast_inst@seq_AxeHead_OnBack_RecoverFast_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b87b8 static ??__Eseq_AxeHead_OnFront_inst@seq_AxeHead_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8830 static ??__Eseq_AxeHead_OnFront_Looped_inst@seq_AxeHead_OnFront_Looped_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b88a8 static ??__Eseq_AxeHead_R_OnFront_inst@seq_AxeHead_R_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8920 static ??__Eseq_AxeHead_OnFront_Recovery_inst@seq_AxeHead_OnFront_Recovery_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8998 static ??__Eseq_AxeHead_OnFront_RecoverFast_inst@seq_AxeHead_OnFront_RecoverFast_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8a10 static ??__Eseq_AxeHead_R_OnBack_inst@seq_AxeHead_R_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8a88 static ??__Eseq_AxeHead_Death_FallForward_inst@seq_AxeHead_Death_FallForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8b00 static ??__Eseq_AxeHead_Death_FallBackward_inst@seq_AxeHead_Death_FallBackward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8b78 static ??__Eseq_AxeHead_OnFront_Death_inst@seq_AxeHead_OnFront_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8bf0 static ??__Eseq_AxeHead_OnBack_Death_inst@seq_AxeHead_OnBack_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2fc8 static ??__Fseq_AxeHead_R1_Hit_High_Back_inst@seq_AxeHead_R1_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3020 static ??__Fseq_AxeHead_R1_Hit_High_Left_inst@seq_AxeHead_R1_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3078 static ??__Fseq_AxeHead_R1_Hit_High_Right_inst@seq_AxeHead_R1_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f30d0 static ??__Fseq_AxeHead_R1_Hit_High_Up_inst@seq_AxeHead_R1_Hit_High_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3128 static ??__Fseq_AxeHead_R1_Hit_High_Down_inst@seq_AxeHead_R1_Hit_High_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3180 static ??__Fseq_AxeHead_R1_Hit_From_Right_inst@seq_AxeHead_R1_Hit_From_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f31d8 static ??__Fseq_AxeHead_R1_Hit_From_Left_inst@seq_AxeHead_R1_Hit_From_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3230 static ??__Fseq_AxeHead_R2_Hit_High_Back_inst@seq_AxeHead_R2_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3288 static ??__Fseq_AxeHead_R2_Hit_High_Left_inst@seq_AxeHead_R2_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f32e0 static ??__Fseq_AxeHead_R2_Hit_High_Right_inst@seq_AxeHead_R2_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3338 static ??__Fseq_AxeHead_R2_Hit_High_Up_inst@seq_AxeHead_R2_Hit_High_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3390 static ??__Fseq_AxeHead_R2_Hit_High_Down_inst@seq_AxeHead_R2_Hit_High_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f33e8 static ??__Fseq_AxeHead_R2_Hit_From_Right_inst@seq_AxeHead_R2_Hit_From_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3440 static ??__Fseq_AxeHead_R2_Hit_From_Left_inst@seq_AxeHead_R2_Hit_From_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3498 static ??__Fseq_AxeHead_R3_Hit_High_Up_inst@seq_AxeHead_R3_Hit_High_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f34f0 static ??__Fseq_AxeHead_R3_Hit_High_Right_inst@seq_AxeHead_R3_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3548 static ??__Fseq_AxeHead_R3_Hit_High_Left_inst@seq_AxeHead_R3_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f35a0 static ??__Fseq_AxeHead_R3_Hit_High_Down_inst@seq_AxeHead_R3_Hit_High_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f35f8 static ??__Fseq_AxeHead_R3_Hit_High_Up_ToStun_inst@seq_AxeHead_R3_Hit_High_Up_ToStun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3650 static ??__Fseq_AxeHead_R4_Hit_High_Right_inst@seq_AxeHead_R4_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f36a8 static ??__Fseq_AxeHead_R4_Hit_High_Left_inst@seq_AxeHead_R4_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3700 static ??__Fseq_AxeHead_R4_Hit_High_Down_inst@seq_AxeHead_R4_Hit_High_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3758 static ??__Fseq_AxeHead_R4_Hit_Low_Front_inst@seq_AxeHead_R4_Hit_Low_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f37b0 static ??__Fseq_AxeHead_R4_Hit_Low_Back_inst@seq_AxeHead_R4_Hit_Low_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3808 static ??__Fseq_AxeHead_R4_Hit_LowL_inst@seq_AxeHead_R4_Hit_LowL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3860 static ??__Fseq_AxeHead_R4_Hit_LowR_inst@seq_AxeHead_R4_Hit_LowR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f38b8 static ??__Fseq_AxeHead_R4_Hit_High_Front_inst@seq_AxeHead_R4_Hit_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3910 static ??__Fseq_AxeHead_R4_Hit_High_Back_inst@seq_AxeHead_R4_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3968 static ??__Fseq_AxeHead_R4_Hit_High_Up_inst@seq_AxeHead_R4_Hit_High_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f39c0 static ??__Fseq_AxeHead_R2_OnKnees_inst@seq_AxeHead_R2_OnKnees_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3a18 static ??__Fseq_AxeHead_R2_LegL_inst@seq_AxeHead_R2_LegL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3a70 static ??__Fseq_AxeHead_R2_LegR_inst@seq_AxeHead_R2_LegR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3ac8 static ??__Fseq_AxeHead_Stunned_inst@seq_AxeHead_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3b20 static ??__Fseq_AxeHead_StunnedToIdle_inst@seq_AxeHead_StunnedToIdle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3b78 static ??__Fseq_AxeHead_Ragdoll_Test_inst@seq_AxeHead_Ragdoll_Test_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3bd0 static ??__Fseq_AxeHead_OnBack_inst@seq_AxeHead_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3c28 static ??__Fseq_AxeHead_OnBack_Looped_inst@seq_AxeHead_OnBack_Looped_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3c80 static ??__Fseq_AxeHead_OnBack_Recovery_inst@seq_AxeHead_OnBack_Recovery_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3cd8 static ??__Fseq_AxeHead_OnBack_RecoverFast_inst@seq_AxeHead_OnBack_RecoverFast_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3d30 static ??__Fseq_AxeHead_OnFront_inst@seq_AxeHead_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3d88 static ??__Fseq_AxeHead_OnFront_Looped_inst@seq_AxeHead_OnFront_Looped_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3de0 static ??__Fseq_AxeHead_R_OnFront_inst@seq_AxeHead_R_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3e38 static ??__Fseq_AxeHead_OnFront_Recovery_inst@seq_AxeHead_OnFront_Recovery_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3e90 static ??__Fseq_AxeHead_OnFront_RecoverFast_inst@seq_AxeHead_OnFront_RecoverFast_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3ee8 static ??__Fseq_AxeHead_R_OnBack_inst@seq_AxeHead_R_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3f40 static ??__Fseq_AxeHead_Death_FallForward_inst@seq_AxeHead_Death_FallForward_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3f98 static ??__Fseq_AxeHead_Death_FallBackward_inst@seq_AxeHead_Death_FallBackward_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f3ff0 static ??__Fseq_AxeHead_OnFront_Death_inst@seq_AxeHead_OnFront_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4048 static ??__Fseq_AxeHead_OnBack_Death_inst@seq_AxeHead_OnBack_Death_namespace@@YAXXZ
