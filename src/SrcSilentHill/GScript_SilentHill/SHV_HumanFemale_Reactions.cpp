// SHV_HumanFemale_Reactions.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"





















































































short sq_idx_Female_R2_Hit_High_Front;
SCRIPT_SEQUENCE(seq_Female_R2_Hit_High_Front, char_script_Human, "Female_R2_Hit_High_Front", sq_idx_Female_R2_Hit_High_Front) SCRIPT_SEQUENCE_INIT(seq_Female_R2_Hit_High_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R2_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R2_Hit_High_Front) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R2_Hit_High_Front, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R2_Hit_High_Front) short sq_idx_Female_R2_Hit_High_Back; // FUNCTION: SHH 0x10bb9ff0 // FUNCTION: SHH 0x10bba040 // FUNCTION: SHH 0x10bba0e0 // FUNCTION: SHH 0x10bba300 // FUNCTION: SHH 0x10bba320 // FUNCTION: SHH 0x10bba370 // FUNCTION: SHH 0x10bba390 // FUNCTION: SHH 0x10bba3b0 // FUNCTION: SHH 0x10bba3d0 // FUNCTION: SHH 0x10bba3f0 // FUNCTION: SHH 0x10bba410 // FUNCTION: SHH 0x10bba430 // FUNCTION: SHH 0x10bba450 // FUNCTION: SHH 0x10bba480 // FUNCTION: SHH360 0x82e84640 // FUNCTION: SHH360 0x82e846a8 // FUNCTION: SHH360 0x82e817d8 // FUNCTION: SHH360 0x82e809b8 // FUNCTION: SHH360 0x82e809c0 // FUNCTION: SHH360 0x82e80a38 // FUNCTION: SHH360 0x82e80a40 // FUNCTION: SHH360 0x82e80a48 // FUNCTION: SHH360 0x82e80a50 // FUNCTION: SHH360 0x82e80a58 // FUNCTION: SHH360 0x82e80a60 // FUNCTION: SHH360 0x82e80a68 // FUNCTION: SHH360 0x82e80a70 // FUNCTION: SHH360 0x82e80a80 // FUNCTION: SHH360 0x82e834b0
SCRIPT_SEQUENCE(seq_Female_R2_Hit_High_Back, char_script_Human, "Female_R2_Hit_High_Back", sq_idx_Female_R2_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_Female_R2_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R2_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R2_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R2_Hit_High_Back, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R2_Hit_High_Back) short sq_idx_Female_R2_Hit_High_Left; // FUNCTION: SHH 0x10bba4b0 // FUNCTION: SHH 0x10bba500 // FUNCTION: SHH 0x10bba5a0 // FUNCTION: SHH 0x10bba7c0 // FUNCTION: SHH 0x10bba7e0 // FUNCTION: SHH 0x10bba830 // FUNCTION: SHH 0x10bba850 // FUNCTION: SHH 0x10bba870 // FUNCTION: SHH 0x10bba890 // FUNCTION: SHH 0x10bba8b0 // FUNCTION: SHH 0x10bba8d0 // FUNCTION: SHH 0x10bba8f0 // FUNCTION: SHH 0x10bba910 // FUNCTION: SHH 0x10bba940 // FUNCTION: SHH360 0x82e83500 // FUNCTION: SHH360 0x82e84728 // FUNCTION: SHH360 0x82e819c0 // FUNCTION: SHH360 0x82e80a88 // FUNCTION: SHH360 0x82e80a90 // FUNCTION: SHH360 0x82e80b08 // FUNCTION: SHH360 0x82e80b10 // FUNCTION: SHH360 0x82e80b18 // FUNCTION: SHH360 0x82e80b20 // FUNCTION: SHH360 0x82e80b28 // FUNCTION: SHH360 0x82e80b30 // FUNCTION: SHH360 0x82e80b38 // FUNCTION: SHH360 0x82e80b40 // FUNCTION: SHH360 0x82e80b50 // FUNCTION: SHH360 0x82e83568
SCRIPT_SEQUENCE(seq_Female_R2_Hit_High_Left, char_script_Human, "Female_R2_Hit_High_Left", sq_idx_Female_R2_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_Female_R2_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R2_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R2_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R2_Hit_High_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R2_Hit_High_Left) short sq_idx_Female_R2_Hit_High_Right; // FUNCTION: SHH 0x10bba970 // FUNCTION: SHH 0x10bba9c0 // FUNCTION: SHH 0x10bbaa60 // FUNCTION: SHH 0x10bbac80 // FUNCTION: SHH 0x10bbaca0 // FUNCTION: SHH 0x10bbacf0 // FUNCTION: SHH 0x10bbad10 // FUNCTION: SHH 0x10bbad30 // FUNCTION: SHH 0x10bbad50 // FUNCTION: SHH 0x10bbad70 // FUNCTION: SHH 0x10bbad90 // FUNCTION: SHH 0x10bbadb0 // FUNCTION: SHH 0x10bbadd0 // FUNCTION: SHH 0x10bbae00 // FUNCTION: SHH360 0x82e835b8 // FUNCTION: SHH360 0x82e847a8 // FUNCTION: SHH360 0x82e81ba8 // FUNCTION: SHH360 0x82e80b58 // FUNCTION: SHH360 0x82e80b60 // FUNCTION: SHH360 0x82e80bd8 // FUNCTION: SHH360 0x82e80be0 // FUNCTION: SHH360 0x82e80be8 // FUNCTION: SHH360 0x82e80bf0 // FUNCTION: SHH360 0x82e80bf8 // FUNCTION: SHH360 0x82e80c00 // FUNCTION: SHH360 0x82e80c08 // FUNCTION: SHH360 0x82e80c10 // FUNCTION: SHH360 0x82e80c20 // FUNCTION: SHH360 0x82e83620
SCRIPT_SEQUENCE(seq_Female_R2_Hit_High_Right, char_script_Human, "Female_R2_Hit_High_Right", sq_idx_Female_R2_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_Female_R2_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R2_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R2_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R2_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R2_Hit_High_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R2_Hit_High_Right) // FUNCTION: SHH 0x10bbae30 // FUNCTION: SHH 0x10bbae80 // FUNCTION: SHH 0x10bbaf20 // FUNCTION: SHH 0x10bbb140 // FUNCTION: SHH 0x10bbb160 // FUNCTION: SHH 0x10bbb1b0 // FUNCTION: SHH 0x10bbb1d0 // FUNCTION: SHH 0x10bbb1f0 // FUNCTION: SHH 0x10bbb210 // FUNCTION: SHH 0x10bbb230 // FUNCTION: SHH 0x10bbb250 // FUNCTION: SHH 0x10bbb270 // FUNCTION: SHH 0x10bbb290 // FUNCTION: SHH 0x10bbb2c0 // FUNCTION: SHH360 0x82e83670 // FUNCTION: SHH360 0x82e84828 // FUNCTION: SHH360 0x82e81d90 // FUNCTION: SHH360 0x82e80c28 // FUNCTION: SHH360 0x82e80c30 // FUNCTION: SHH360 0x82e80ca8 // FUNCTION: SHH360 0x82e80cb0 // FUNCTION: SHH360 0x82e80cb8 // FUNCTION: SHH360 0x82e80cc0 // FUNCTION: SHH360 0x82e80cc8 // FUNCTION: SHH360 0x82e80cd0 // FUNCTION: SHH360 0x82e80cd8 // FUNCTION: SHH360 0x82e80ce0 // FUNCTION: SHH360 0x82e80cf0 // FUNCTION: SHH360 0x82e836d8
short sq_idx_Female_R3_Hit_High_Front;
SCRIPT_SEQUENCE(seq_Female_R3_Hit_High_Front, char_script_Human, "Female_R3_Hit_High_Front", sq_idx_Female_R3_Hit_High_Front) SCRIPT_SEQUENCE_INIT(seq_Female_R3_Hit_High_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R3_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R3_Hit_High_Front) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R3_Hit_High_Front, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R3_Hit_High_Front) short sq_idx_Female_R3_Hit_High_Back; // FUNCTION: SHH 0x10bbb2f0 // FUNCTION: SHH 0x10bbb340 // FUNCTION: SHH 0x10bbb3e0 // FUNCTION: SHH 0x10bbb4c0 // FUNCTION: SHH 0x10bbb4e0 // FUNCTION: SHH 0x10bbb530 // FUNCTION: SHH 0x10bbb550 // FUNCTION: SHH 0x10bbb570 // FUNCTION: SHH 0x10bbb5a0 // FUNCTION: SHH360 0x82e83728 // FUNCTION: SHH360 0x82e848a8 // FUNCTION: SHH360 0x82e81f78 // FUNCTION: SHH360 0x82e80cf8 // FUNCTION: SHH360 0x82e80d00 // FUNCTION: SHH360 0x82e80d78 // FUNCTION: SHH360 0x82e80d80 // FUNCTION: SHH360 0x82e80d88 // FUNCTION: SHH360 0x82e80d98 // FUNCTION: SHH360 0x82e83790
SCRIPT_SEQUENCE(seq_Female_R3_Hit_High_Back, char_script_Human, "Female_R3_Hit_High_Back", sq_idx_Female_R3_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_Female_R3_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R3_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R3_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R3_Hit_High_Back, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R3_Hit_High_Back) short sq_idx_Female_R3_Hit_High_Left; // FUNCTION: SHH 0x10bbb5d0 // FUNCTION: SHH 0x10bbb620 // FUNCTION: SHH 0x10bbb6c0 // FUNCTION: SHH 0x10bbb7a0 // FUNCTION: SHH 0x10bbb7c0 // FUNCTION: SHH 0x10bbb810 // FUNCTION: SHH 0x10bbb830 // FUNCTION: SHH 0x10bbb850 // FUNCTION: SHH 0x10bbb880 // FUNCTION: SHH360 0x82e837e0 // FUNCTION: SHH360 0x82e84928 // FUNCTION: SHH360 0x82e82068 // FUNCTION: SHH360 0x82e80da0 // FUNCTION: SHH360 0x82e80da8 // FUNCTION: SHH360 0x82e80e20 // FUNCTION: SHH360 0x82e80e28 // FUNCTION: SHH360 0x82e80e30 // FUNCTION: SHH360 0x82e80e40 // FUNCTION: SHH360 0x82e83848
SCRIPT_SEQUENCE(seq_Female_R3_Hit_High_Left, char_script_Human, "Female_R3_Hit_High_Left", sq_idx_Female_R3_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_Female_R3_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R3_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R3_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R3_Hit_High_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R3_Hit_High_Left) short sq_idx_Female_R3_Hit_High_Right; // FUNCTION: SHH 0x10bbb8b0 // FUNCTION: SHH 0x10bbb900 // FUNCTION: SHH 0x10bbb9a0 // FUNCTION: SHH 0x10bbba80 // FUNCTION: SHH 0x10bbbaa0 // FUNCTION: SHH 0x10bbbaf0 // FUNCTION: SHH 0x10bbbb10 // FUNCTION: SHH 0x10bbbb30 // FUNCTION: SHH 0x10bbbb60 // FUNCTION: SHH360 0x82e83898 // FUNCTION: SHH360 0x82e849a8 // FUNCTION: SHH360 0x82e82158 // FUNCTION: SHH360 0x82e80e48 // FUNCTION: SHH360 0x82e80e50 // FUNCTION: SHH360 0x82e80ec8 // FUNCTION: SHH360 0x82e80ed0 // FUNCTION: SHH360 0x82e80ed8 // FUNCTION: SHH360 0x82e80ee8 // FUNCTION: SHH360 0x82e83900
SCRIPT_SEQUENCE(seq_Female_R3_Hit_High_Right, char_script_Human, "Female_R3_Hit_High_Right", sq_idx_Female_R3_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_Female_R3_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("charElle & notLevelM04")); m_animName = "ELL_R3_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_Female_R3_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_Female_R3_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_Female_R3_Hit_High_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_Female_R3_Hit_High_Right) // FUNCTION: SHH 0x10bbbb90 // FUNCTION: SHH 0x10bbbbe0 // FUNCTION: SHH 0x10bbbc80 // FUNCTION: SHH 0x10bbbd60 // FUNCTION: SHH 0x10bbbd80 // FUNCTION: SHH 0x10bbbdd0 // FUNCTION: SHH 0x10bbbdf0 // FUNCTION: SHH 0x10bbbe10 // FUNCTION: SHH 0x10bbbe40 // FUNCTION: SHH360 0x82e83950 // FUNCTION: SHH360 0x82e84a28 // FUNCTION: SHH360 0x82e82248 // FUNCTION: SHH360 0x82e80ef0 // FUNCTION: SHH360 0x82e80ef8 // FUNCTION: SHH360 0x82e80f70 // FUNCTION: SHH360 0x82e80f78 // FUNCTION: SHH360 0x82e80f80 // FUNCTION: SHH360 0x82e80f90 // FUNCTION: SHH360 0x82e839b8









short sq_idx_Female_R4_Hit_High_Front;
SCRIPT_SEQUENCE(seq_Female_R4_Hit_High_Front, char_script_Human, "Female_R4_Hit_High_Front", sq_idx_Female_R4_Hit_High_Front) // FUNCTION: SHH 0x10bbbe70 // FUNCTION: SHH360 0x82e83a08

SCRIPT_SEQUENCE_INIT(seq_Female_R4_Hit_High_Front) // FUNCTION: SHH 0x10bbbec0 // FUNCTION: SHH360 0x82e84aa8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighF";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Female_R4_Hit_High_Front) // FUNCTION: SHH 0x10bbbf60 // FUNCTION: SHH360 0x82e82338
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbc0c0 // FUNCTION: SHH360 0x82e80f98
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction();) // FUNCTION: SHH 0x10bbc0e0 // FUNCTION: SHH360 0x82e80fa0


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10bbc100 // FUNCTION: SHH360 0x82e80fa8


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10bbc130 // FUNCTION: SHH360 0x82e80fc8
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.SetSqCat(14, true);) // FUNCTION: SHH 0x10bbc150 // FUNCTION: SHH360 0x82e80fd0


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x10bbc180 // FUNCTION: SHH360 0x82e80fe0
SCRIPT_SEQUENCE_TICK(seq_Female_R4_Hit_High_Front, char_script_Human) // FUNCTION: SHH 0x10bbc1a0 // FUNCTION: SHH360 0x82e80fe8

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R4_Hit_High_Front) // FUNCTION: SHH360 0x82e83a70



short sq_idx_Female_R4_Hit_High_Front_Left;
SCRIPT_SEQUENCE(seq_Female_R4_Hit_High_Front_Left, char_script_Human, "Female_R4_Hit_High_Front_Left", sq_idx_Female_R4_Hit_High_Front_Left) // FUNCTION: SHH 0x10bbc1d0 // FUNCTION: SHH360 0x82e83ac0

SCRIPT_SEQUENCE_INIT(seq_Female_R4_Hit_High_Front_Left) // FUNCTION: SHH 0x10bbc220 // FUNCTION: SHH360 0x82e84b28
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighBL";



SCRIPT_SEQUENCE_EVENTS(seq_Female_R4_Hit_High_Front_Left) // FUNCTION: SHH 0x10bbc2c0 // FUNCTION: SHH360 0x82e82490
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbc380 // FUNCTION: SHH360 0x82e80ff0
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true; c.SnapFriction();) // FUNCTION: SHH 0x10bbc3a0 // FUNCTION: SHH360 0x82e80ff8


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10bbc3d0 // FUNCTION: SHH360 0x82e81008


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bbc400 // FUNCTION: SHH360 0x82e81028
SCRIPT_SEQUENCE_TICK(seq_Female_R4_Hit_High_Front_Left, char_script_Human) // FUNCTION: SHH 0x10bbc420 // FUNCTION: SHH360 0x82e81030

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R4_Hit_High_Front_Left) // FUNCTION: SHH360 0x82e83b28



short sq_idx_Female_R4_Hit_High_Front_Right;
SCRIPT_SEQUENCE(seq_Female_R4_Hit_High_Front_Right, char_script_Human, "Female_R4_Hit_High_Front_Right", sq_idx_Female_R4_Hit_High_Front_Right) // FUNCTION: SHH 0x10bbc450 // FUNCTION: SHH360 0x82e83b78

SCRIPT_SEQUENCE_INIT(seq_Female_R4_Hit_High_Front_Right) // FUNCTION: SHH 0x10bbc4a0 // FUNCTION: SHH360 0x82e84ba8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighBR";



SCRIPT_SEQUENCE_EVENTS(seq_Female_R4_Hit_High_Front_Right) // FUNCTION: SHH 0x10bbc540 // FUNCTION: SHH360 0x82e82568
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbc600 // FUNCTION: SHH360 0x82e81038
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true; c.SnapFriction();) // FUNCTION: SHH 0x10bbc620 // FUNCTION: SHH360 0x82e81040


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10bbc650 // FUNCTION: SHH360 0x82e81050


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bbc680 // FUNCTION: SHH360 0x82e81070
SCRIPT_SEQUENCE_TICK(seq_Female_R4_Hit_High_Front_Right, char_script_Human) // FUNCTION: SHH 0x10bbc6a0 // FUNCTION: SHH360 0x82e81078

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R4_Hit_High_Front_Right) // FUNCTION: SHH360 0x82e83be0




short sq_idx_Female_R4_Hit_High_Back;
SCRIPT_SEQUENCE(seq_Female_R4_Hit_High_Back, char_script_Human, "Female_R4_Hit_High_Back", sq_idx_Female_R4_Hit_High_Back) // FUNCTION: SHH 0x10bbc6d0 // FUNCTION: SHH360 0x82e83c30

SCRIPT_SEQUENCE_INIT(seq_Female_R4_Hit_High_Back) // FUNCTION: SHH 0x10bbc720 // FUNCTION: SHH360 0x82e84c28
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighB";


SCRIPT_SEQUENCE_EVENTS(seq_Female_R4_Hit_High_Back) // FUNCTION: SHH 0x10bbc7b0 // FUNCTION: SHH360 0x82e82640
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbc910 // FUNCTION: SHH360 0x82e81080
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction();) // FUNCTION: SHH 0x10bbc930 // FUNCTION: SHH360 0x82e81088


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10bbc950 // FUNCTION: SHH360 0x82e81090


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10bbc980 // FUNCTION: SHH360 0x82e810b0
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.SetSqCat(17, true);) // FUNCTION: SHH 0x10bbc9a0 // FUNCTION: SHH360 0x82e810b8


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x10bbc9d0 // FUNCTION: SHH360 0x82e810c8
SCRIPT_SEQUENCE_TICK(seq_Female_R4_Hit_High_Back, char_script_Human) // FUNCTION: SHH 0x10bbc9f0 // FUNCTION: SHH360 0x82e810d0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R4_Hit_High_Back) // FUNCTION: SHH360 0x82e83c98



short sq_idx_Female_R4_Hit_High_Back_Left;
SCRIPT_SEQUENCE(seq_Female_R4_Hit_High_Back_Left, char_script_Human, "Female_R4_Hit_High_Back_Left", sq_idx_Female_R4_Hit_High_Back_Left) // FUNCTION: SHH 0x10bbca20 // FUNCTION: SHH360 0x82e83ce8

SCRIPT_SEQUENCE_INIT(seq_Female_R4_Hit_High_Back_Left) // FUNCTION: SHH 0x10bbca70 // FUNCTION: SHH360 0x82e84c98
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighFL";



SCRIPT_SEQUENCE_EVENTS(seq_Female_R4_Hit_High_Back_Left) // FUNCTION: SHH 0x10bbcb10 // FUNCTION: SHH360 0x82e82798
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbcbd0 // FUNCTION: SHH360 0x82e810d8
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true; c.SnapFriction();) // FUNCTION: SHH 0x10bbcbf0 // FUNCTION: SHH360 0x82e810e0


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10bbcc20 // FUNCTION: SHH360 0x82e810f0


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Left, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bbcc50 // FUNCTION: SHH360 0x82e81110
SCRIPT_SEQUENCE_TICK(seq_Female_R4_Hit_High_Back_Left, char_script_Human) // FUNCTION: SHH 0x10bbcc70 // FUNCTION: SHH360 0x82e81118

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R4_Hit_High_Back_Left) // FUNCTION: SHH360 0x82e83d50



short sq_idx_Female_R4_Hit_High_Back_Right;
SCRIPT_SEQUENCE(seq_Female_R4_Hit_High_Back_Right, char_script_Human, "Female_R4_Hit_High_Back_Right", sq_idx_Female_R4_Hit_High_Back_Right) // FUNCTION: SHH 0x10bbcca0 // FUNCTION: SHH360 0x82e83da0

SCRIPT_SEQUENCE_INIT(seq_Female_R4_Hit_High_Back_Right) // FUNCTION: SHH 0x10bbccf0 // FUNCTION: SHH360 0x82e84d18
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighFR";



SCRIPT_SEQUENCE_EVENTS(seq_Female_R4_Hit_High_Back_Right) // FUNCTION: SHH 0x10bbcd90 // FUNCTION: SHH360 0x82e82870
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbce50 // FUNCTION: SHH360 0x82e81120
	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true; c.SnapFriction();) // FUNCTION: SHH 0x10bbce70 // FUNCTION: SHH360 0x82e81128


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10bbcea0 // FUNCTION: SHH360 0x82e81138


	SCRIPT_SEQUENCE_EVENT(seq_Female_R4_Hit_High_Back_Right, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bbced0 // FUNCTION: SHH360 0x82e81158
SCRIPT_SEQUENCE_TICK(seq_Female_R4_Hit_High_Back_Right, char_script_Human) // FUNCTION: SHH 0x10bbcef0 // FUNCTION: SHH360 0x82e81160

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R4_Hit_High_Back_Right) // FUNCTION: SHH360 0x82e83e08













short sq_idx_Female_OnBack_Idle;
SCRIPT_SEQUENCE(seq_Female_OnBack_Idle, char_script_Human, "Female_OnBack_Idle", sq_idx_Female_OnBack_Idle) // FUNCTION: SHH 0x10bbcf20 // FUNCTION: SHH360 0x82e83e58

SCRIPT_SEQUENCE_INIT(seq_Female_OnBack_Idle) // FUNCTION: SHH 0x10bbcf70 // FUNCTION: SHH360 0x82e84d98
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Idle_OnBack";


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnBack_Idle) // FUNCTION: SHH 0x10bbd000 // FUNCTION: SHH360 0x82e82948
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbd160 // FUNCTION: SHH360 0x82e81168
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_Female_OnBack_Dead, 0, 10, false); }) // FUNCTION: SHH 0x10bbd180 // FUNCTION: SHH360 0x82e81170





	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnBack_GetUp, 0, 10, false);) // FUNCTION: SHH 0x10bbd1d0 // FUNCTION: SHH360 0x82e811d8


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Idle, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10bbd200 // FUNCTION: SHH360 0x82e811f8
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Idle, char_script_Human, TFrameRangeCondition condition(0, 1, 65), ) // FUNCTION: SHH 0x10bbd220 // FUNCTION: SHH360 0x82e81200
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Idle, char_script_Human, TFrameRangeCondition condition(1, 1, 0), ) // FUNCTION: SHH 0x10bbd240 // FUNCTION: SHH360 0x82e81208
SCRIPT_SEQUENCE_TICK(seq_Female_OnBack_Idle, char_script_Human) // FUNCTION: SHH 0x10bbd260 // FUNCTION: SHH360 0x82e81210
	if (c.Player_Controlled()) { c.AI_Blend(c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min), sq_idx_Female_OnBack_GetUp, 0, 10, false, 24); }


SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnBack_Idle) // FUNCTION: SHH360 0x82e83ec0



short sq_idx_Female_OnFront_Idle;
SCRIPT_SEQUENCE(seq_Female_OnFront_Idle, char_script_Human, "Female_OnFront_Idle", sq_idx_Female_OnFront_Idle) // FUNCTION: SHH 0x10bbd390 // FUNCTION: SHH360 0x82e83f10

SCRIPT_SEQUENCE_INIT(seq_Female_OnFront_Idle) // FUNCTION: SHH 0x10bbd3e0 // FUNCTION: SHH360 0x82e84e08
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Idle_OnFront";


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnFront_Idle) // FUNCTION: SHH 0x10bbd470 // FUNCTION: SHH360 0x82e82a90
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbd5d0 // FUNCTION: SHH360 0x82e81388
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_Female_OnFront_Dead, 0, 10, false); }) // FUNCTION: SHH 0x10bbd5f0 // FUNCTION: SHH360 0x82e81390





	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnFront_GetUp, 0, 10, false);) // FUNCTION: SHH 0x10bbd640 // FUNCTION: SHH360 0x82e813f8


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Idle, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10bbd670 // FUNCTION: SHH360 0x82e81418
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Idle, char_script_Human, TFrameRangeCondition condition(0, 1, 65), ) // FUNCTION: SHH 0x10bbd690 // FUNCTION: SHH360 0x82e81420
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Idle, char_script_Human, TFrameRangeCondition condition(1, 1, 0), ) // FUNCTION: SHH 0x10bbd6b0 // FUNCTION: SHH360 0x82e81428
SCRIPT_SEQUENCE_TICK(seq_Female_OnFront_Idle, char_script_Human) // FUNCTION: SHH 0x10bbd6d0 // FUNCTION: SHH360 0x82e81430
	if (c.Player_Controlled()) { c.AI_Blend(c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min), sq_idx_Female_OnFront_GetUp, 0, 10, false, 24); }


SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnFront_Idle) // FUNCTION: SHH360 0x82e83f78








short sq_idx_Female_OnBack_Dead;
SCRIPT_SEQUENCE(seq_Female_OnBack_Dead, char_script_Human, "Female_OnBack_Dead", sq_idx_Female_OnBack_Dead) // FUNCTION: SHH 0x10bbd800 // FUNCTION: SHH360 0x82e83fc8

SCRIPT_SEQUENCE_INIT(seq_Female_OnBack_Dead) // FUNCTION: SHH 0x10bbd850 // FUNCTION: SHH360 0x82e84e78
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Idle_OnBack";


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnBack_Dead) // FUNCTION: SHH 0x10bbd8e0 // FUNCTION: SHH360 0x82e82bd8
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Dead, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbda40 // FUNCTION: SHH360 0x82e815a8
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10bbda60 // FUNCTION: SHH360 0x82e815b0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10bbda80 // FUNCTION: SHH360 0x82e815c0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Dead, char_script_Human, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10bbdaa0 // FUNCTION: SHH360 0x82e815d0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 120), ) // FUNCTION: SHH 0x10bbdac0 // FUNCTION: SHH360 0x82e815d8
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10bbdae0 // FUNCTION: SHH360 0x82e815e0

SCRIPT_SEQUENCE_TICK(seq_Female_OnBack_Dead, char_script_Human) // FUNCTION: SHH 0x10bbdb10 // FUNCTION: SHH360 0x82e815f8

SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnBack_Dead) // FUNCTION: SHH360 0x82e84030



short sq_idx_Female_OnFront_Dead;
SCRIPT_SEQUENCE(seq_Female_OnFront_Dead, char_script_Human, "Female_OnFront_Dead", sq_idx_Female_OnFront_Dead) // FUNCTION: SHH 0x10bbdb40 // FUNCTION: SHH360 0x82e84080

SCRIPT_SEQUENCE_INIT(seq_Female_OnFront_Dead) // FUNCTION: SHH 0x10bbdb90 // FUNCTION: SHH360 0x82e84ee8
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_Idle_OnFront";


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnFront_Dead) // FUNCTION: SHH 0x10bbdc20 // FUNCTION: SHH360 0x82e82d28
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Dead, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbdd80 // FUNCTION: SHH360 0x82e81600
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10bbdda0 // FUNCTION: SHH360 0x82e81608
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10bbddc0 // FUNCTION: SHH360 0x82e81618
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Dead, char_script_Human, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10bbdde0 // FUNCTION: SHH360 0x82e81628
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 120), ) // FUNCTION: SHH 0x10bbde00 // FUNCTION: SHH360 0x82e81630
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10bbde20 // FUNCTION: SHH360 0x82e81638

SCRIPT_SEQUENCE_TICK(seq_Female_OnFront_Dead, char_script_Human) // FUNCTION: SHH 0x10bbde50 // FUNCTION: SHH360 0x82e81650

SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnFront_Dead) // FUNCTION: SHH360 0x82e840e8








short sq_idx_Female_R_OnBack;
SCRIPT_SEQUENCE(seq_Female_R_OnBack, char_script_Human, "Female_R_OnBack", sq_idx_Female_R_OnBack) // FUNCTION: SHH 0x10bbde80 // FUNCTION: SHH360 0x82e84138

SCRIPT_SEQUENCE_INIT(seq_Female_R_OnBack) // FUNCTION: SHH 0x10bbded0 // FUNCTION: SHH360 0x82e84f58
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighF";


SCRIPT_SEQUENCE_EVENTS(seq_Female_R_OnBack) // FUNCTION: SHH 0x10bbdf70 // FUNCTION: SHH360 0x82e82e78
	SCRIPT_SEQUENCE_EVENT(seq_Female_R_OnBack, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbe010 // FUNCTION: SHH360 0x82e81658
	SCRIPT_SEQUENCE_EVENT(seq_Female_R_OnBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnBack_GetUp_Fast, 0, 10, false);) // FUNCTION: SHH 0x10bbe030 // FUNCTION: SHH360 0x82e81660


	SCRIPT_SEQUENCE_EVENT(seq_Female_R_OnBack, char_script_Human, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x10bbe060 // FUNCTION: SHH360 0x82e81680
SCRIPT_SEQUENCE_TICK(seq_Female_R_OnBack, char_script_Human) // FUNCTION: SHH 0x10bbe080 // FUNCTION: SHH360 0x82e81688

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R_OnBack) // FUNCTION: SHH360 0x82e841a0



short sq_idx_Female_R_OnFront;
SCRIPT_SEQUENCE(seq_Female_R_OnFront, char_script_Human, "Female_R_OnFront", sq_idx_Female_R_OnFront) // FUNCTION: SHH 0x10bbe0b0 // FUNCTION: SHH360 0x82e841f0

SCRIPT_SEQUENCE_INIT(seq_Female_R_OnFront) // FUNCTION: SHH 0x10bbe100 // FUNCTION: SHH360 0x82e84fd8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle & notLevelM04"));
	m_animName = "ELL_R4_HighB";


SCRIPT_SEQUENCE_EVENTS(seq_Female_R_OnFront) // FUNCTION: SHH 0x10bbe1a0 // FUNCTION: SHH360 0x82e82f40
	SCRIPT_SEQUENCE_EVENT(seq_Female_R_OnFront, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbe240 // FUNCTION: SHH360 0x82e81690
	SCRIPT_SEQUENCE_EVENT(seq_Female_R_OnFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Female_OnFront_GetUp_Fast, 0, 10, false);) // FUNCTION: SHH 0x10bbe260 // FUNCTION: SHH360 0x82e81698


	SCRIPT_SEQUENCE_EVENT(seq_Female_R_OnFront, char_script_Human, TFrameRangeCondition condition(52, -1, -1), ) // FUNCTION: SHH 0x10bbe290 // FUNCTION: SHH360 0x82e816b8
SCRIPT_SEQUENCE_TICK(seq_Female_R_OnFront, char_script_Human) // FUNCTION: SHH 0x10bbe2b0 // FUNCTION: SHH360 0x82e816c0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_R_OnFront) // FUNCTION: SHH360 0x82e84258








short sq_idx_Female_OnBack_GetUp;
SCRIPT_SEQUENCE(seq_Female_OnBack_GetUp, char_script_Human, "Female_OnBack_GetUp", sq_idx_Female_OnBack_GetUp) // FUNCTION: SHH 0x10bbe2e0 // FUNCTION: SHH360 0x82e842a8

SCRIPT_SEQUENCE_INIT(seq_Female_OnBack_GetUp) // FUNCTION: SHH 0x10bbe330 // FUNCTION: SHH360 0x82e85058
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_OnBack_Recovery";


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnBack_GetUp) // FUNCTION: SHH 0x10bbe3c0 // FUNCTION: SHH360 0x82e83008
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbe500 // FUNCTION: SHH360 0x82e816c8
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bbe520 // FUNCTION: SHH360 0x82e816d0


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10bbe550 // FUNCTION: SHH360 0x82e816e0
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.SetSqCat(14, false);) // FUNCTION: SHH 0x10bbe570 // FUNCTION: SHH360 0x82e816e8


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10bbe5a0 // FUNCTION: SHH360 0x82e816f8
SCRIPT_SEQUENCE_TICK(seq_Female_OnBack_GetUp, char_script_Human) // FUNCTION: SHH 0x10bbe5c0 // FUNCTION: SHH360 0x82e81700

SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnBack_GetUp) // FUNCTION: SHH360 0x82e84310



short sq_idx_Female_OnFront_GetUp;
SCRIPT_SEQUENCE(seq_Female_OnFront_GetUp, char_script_Human, "Female_OnFront_GetUp", sq_idx_Female_OnFront_GetUp) // FUNCTION: SHH 0x10bbe5f0 // FUNCTION: SHH360 0x82e84360

SCRIPT_SEQUENCE_INIT(seq_Female_OnFront_GetUp) // FUNCTION: SHH 0x10bbe640 // FUNCTION: SHH360 0x82e850c8
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_OnFront_Recovery";


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnFront_GetUp) // FUNCTION: SHH 0x10bbe6d0 // FUNCTION: SHH360 0x82e83148
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbe810 // FUNCTION: SHH360 0x82e81708
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bbe830 // FUNCTION: SHH360 0x82e81710


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10bbe860 // FUNCTION: SHH360 0x82e81720
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.SetSqCat(17, false);) // FUNCTION: SHH 0x10bbe880 // FUNCTION: SHH360 0x82e81728


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp, char_script_Human, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10bbe8b0 // FUNCTION: SHH360 0x82e81738
SCRIPT_SEQUENCE_TICK(seq_Female_OnFront_GetUp, char_script_Human) // FUNCTION: SHH 0x10bbe8d0 // FUNCTION: SHH360 0x82e81740

SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnFront_GetUp) // FUNCTION: SHH360 0x82e843c8




short sq_idx_Female_OnBack_GetUp_Fast;
SCRIPT_SEQUENCE(seq_Female_OnBack_GetUp_Fast, char_script_Human, "Female_OnBack_GetUp_Fast", sq_idx_Female_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10bbe900 // FUNCTION: SHH360 0x82e84418

SCRIPT_SEQUENCE_INIT(seq_Female_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10bbe950 // FUNCTION: SHH360 0x82e85138
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_OnBack_Recovery";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10bbe9e0 // FUNCTION: SHH360 0x82e83288
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp_Fast, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbea80 // FUNCTION: SHH360 0x82e81748
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bbeaa0 // FUNCTION: SHH360 0x82e81750


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnBack_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bbead0 // FUNCTION: SHH360 0x82e81760
SCRIPT_SEQUENCE_TICK(seq_Female_OnBack_GetUp_Fast, char_script_Human) // FUNCTION: SHH 0x10bbeaf0 // FUNCTION: SHH360 0x82e81768

SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnBack_GetUp_Fast) // FUNCTION: SHH360 0x82e84480



short sq_idx_Female_OnFront_GetUp_Fast;
SCRIPT_SEQUENCE(seq_Female_OnFront_GetUp_Fast, char_script_Human, "Female_OnFront_GetUp_Fast", sq_idx_Female_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10bbeb20 // FUNCTION: SHH360 0x82e844d0

SCRIPT_SEQUENCE_INIT(seq_Female_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10bbeb70 // FUNCTION: SHH360 0x82e851a8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ELL_OnFront_Recovery";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Female_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10bbec00 // FUNCTION: SHH360 0x82e83348
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp_Fast, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbeca0 // FUNCTION: SHH360 0x82e81770
	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bbecc0 // FUNCTION: SHH360 0x82e81778


	SCRIPT_SEQUENCE_EVENT(seq_Female_OnFront_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bbecf0 // FUNCTION: SHH360 0x82e81788
SCRIPT_SEQUENCE_TICK(seq_Female_OnFront_GetUp_Fast, char_script_Human) // FUNCTION: SHH 0x10bbed10 // FUNCTION: SHH360 0x82e81790

SCRIPT_SEQUENCE_INSTANCE(seq_Female_OnFront_GetUp_Fast) // FUNCTION: SHH360 0x82e84538










short sq_idx_Female_Cough_Layer;
SCRIPT_SEQUENCE(seq_Female_Cough_Layer, char_script_Human, "Female_Cough_Layer", sq_idx_Female_Cough_Layer) // FUNCTION: SHH 0x10bbed40 // FUNCTION: SHH360 0x82e84588

SCRIPT_SEQUENCE_INIT(seq_Female_Cough_Layer) // FUNCTION: SHH 0x10bbed90 // FUNCTION: SHH360 0x82e85218
	m_defaultCategory.Set(_sqcat_reaction);
	m_ScriptBinds.Add(TString("charElle"));
	m_animName = "ALX_R2_HighB";
	m_boneGroup = 1;


SCRIPT_SEQUENCE_EVENTS(seq_Female_Cough_Layer) // FUNCTION: SHH 0x10bbee20 // FUNCTION: SHH360 0x82e83408
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cough_Layer, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bbeea0 // FUNCTION: SHH360 0x82e81798
	SCRIPT_SEQUENCE_EVENT(seq_Female_Cough_Layer, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.tCoughTimer = 30;) // FUNCTION: SHH 0x10bbeec0 // FUNCTION: SHH360 0x82e817a0

SCRIPT_SEQUENCE_TICK(seq_Female_Cough_Layer, char_script_Human) // FUNCTION: SHH 0x10bbeef0 // FUNCTION: SHH360 0x82e817d0

SCRIPT_SEQUENCE_INSTANCE(seq_Female_Cough_Layer) // FUNCTION: SHH360 0x82e845f0

// FUNCTION: SHH360 0x831e3478 static ??__Eseq_Female_R2_Hit_High_Front_inst@seq_Female_R2_Hit_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e34f0 static ??__Eseq_Female_R2_Hit_High_Back_inst@seq_Female_R2_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3568 static ??__Eseq_Female_R2_Hit_High_Left_inst@seq_Female_R2_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e35e0 static ??__Eseq_Female_R2_Hit_High_Right_inst@seq_Female_R2_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3658 static ??__Eseq_Female_R3_Hit_High_Front_inst@seq_Female_R3_Hit_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e36d0 static ??__Eseq_Female_R3_Hit_High_Back_inst@seq_Female_R3_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3748 static ??__Eseq_Female_R3_Hit_High_Left_inst@seq_Female_R3_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e37c0 static ??__Eseq_Female_R3_Hit_High_Right_inst@seq_Female_R3_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3838 static ??__Eseq_Female_R4_Hit_High_Front_inst@seq_Female_R4_Hit_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e38b0 static ??__Eseq_Female_R4_Hit_High_Front_Left_inst@seq_Female_R4_Hit_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3928 static ??__Eseq_Female_R4_Hit_High_Front_Right_inst@seq_Female_R4_Hit_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e39a0 static ??__Eseq_Female_R4_Hit_High_Back_inst@seq_Female_R4_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3a18 static ??__Eseq_Female_R4_Hit_High_Back_Left_inst@seq_Female_R4_Hit_High_Back_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3a90 static ??__Eseq_Female_R4_Hit_High_Back_Right_inst@seq_Female_R4_Hit_High_Back_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3b08 static ??__Eseq_Female_OnBack_Idle_inst@seq_Female_OnBack_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3b80 static ??__Eseq_Female_OnFront_Idle_inst@seq_Female_OnFront_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3bf8 static ??__Eseq_Female_OnBack_Dead_inst@seq_Female_OnBack_Dead_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3c70 static ??__Eseq_Female_OnFront_Dead_inst@seq_Female_OnFront_Dead_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3ce8 static ??__Eseq_Female_R_OnBack_inst@seq_Female_R_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3d60 static ??__Eseq_Female_R_OnFront_inst@seq_Female_R_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3dd8 static ??__Eseq_Female_OnBack_GetUp_inst@seq_Female_OnBack_GetUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3e50 static ??__Eseq_Female_OnFront_GetUp_inst@seq_Female_OnFront_GetUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3ec8 static ??__Eseq_Female_OnBack_GetUp_Fast_inst@seq_Female_OnBack_GetUp_Fast_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3f40 static ??__Eseq_Female_OnFront_GetUp_Fast_inst@seq_Female_OnFront_GetUp_Fast_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3fb8 static ??__Eseq_Female_Cough_Layer_inst@seq_Female_Cough_Layer_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313198 static ??__Fseq_Female_R2_Hit_High_Front_inst@seq_Female_R2_Hit_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x833131f0 static ??__Fseq_Female_R2_Hit_High_Back_inst@seq_Female_R2_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313248 static ??__Fseq_Female_R2_Hit_High_Left_inst@seq_Female_R2_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x833132a0 static ??__Fseq_Female_R2_Hit_High_Right_inst@seq_Female_R2_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x833132f8 static ??__Fseq_Female_R3_Hit_High_Front_inst@seq_Female_R3_Hit_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313350 static ??__Fseq_Female_R3_Hit_High_Back_inst@seq_Female_R3_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x833133a8 static ??__Fseq_Female_R3_Hit_High_Left_inst@seq_Female_R3_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313400 static ??__Fseq_Female_R3_Hit_High_Right_inst@seq_Female_R3_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313458 static ??__Fseq_Female_R4_Hit_High_Front_inst@seq_Female_R4_Hit_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x833134b0 static ??__Fseq_Female_R4_Hit_High_Front_Left_inst@seq_Female_R4_Hit_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313508 static ??__Fseq_Female_R4_Hit_High_Front_Right_inst@seq_Female_R4_Hit_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313560 static ??__Fseq_Female_R4_Hit_High_Back_inst@seq_Female_R4_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x833135b8 static ??__Fseq_Female_R4_Hit_High_Back_Left_inst@seq_Female_R4_Hit_High_Back_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313610 static ??__Fseq_Female_R4_Hit_High_Back_Right_inst@seq_Female_R4_Hit_High_Back_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313668 static ??__Fseq_Female_OnBack_Idle_inst@seq_Female_OnBack_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x833136c0 static ??__Fseq_Female_OnFront_Idle_inst@seq_Female_OnFront_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313718 static ??__Fseq_Female_OnBack_Dead_inst@seq_Female_OnBack_Dead_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313770 static ??__Fseq_Female_OnFront_Dead_inst@seq_Female_OnFront_Dead_namespace@@YAXXZ
// FUNCTION: SHH360 0x833137c8 static ??__Fseq_Female_R_OnBack_inst@seq_Female_R_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313820 static ??__Fseq_Female_R_OnFront_inst@seq_Female_R_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313878 static ??__Fseq_Female_OnBack_GetUp_inst@seq_Female_OnBack_GetUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x833138d0 static ??__Fseq_Female_OnFront_GetUp_inst@seq_Female_OnFront_GetUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313928 static ??__Fseq_Female_OnBack_GetUp_Fast_inst@seq_Female_OnBack_GetUp_Fast_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313980 static ??__Fseq_Female_OnFront_GetUp_Fast_inst@seq_Female_OnFront_GetUp_Fast_namespace@@YAXXZ
// FUNCTION: SHH360 0x833139d8 static ??__Fseq_Female_Cough_Layer_inst@seq_Female_Cough_Layer_namespace@@YAXXZ
