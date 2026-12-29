// SHV_Needler_SeqReaction.cpp
#include "SHV_NeedlerCharacter.h"
#include "AutoGenCharSeq.h"
#include "../../SrcCore/GCore/AIBrain.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"























































































































short sq_idx_NDL_R1_HighB;
SCRIPT_SEQUENCE(seq_NDL_R1_HighB, char_script_Needler, "NDL_R1_HighB", sq_idx_NDL_R1_HighB) SCRIPT_SEQUENCE_INIT(seq_NDL_R1_HighB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R1_NDL_HighB"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R1_HighB) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TFrameRangeCondition condition(0, 8, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TFrameRangeCondition condition(9, 9, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TFrameRangeCondition condition(10, 25, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TFrameRangeCondition condition(26, 26, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighB, char_script_Needler, TFrameRangeCondition condition(27, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R1_HighB, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R1_HighB) short sq_idx_NDL_R1_HighF_D; // FUNCTION: SHH 0x10a09640 // FUNCTION: SHH 0x10a09690 // FUNCTION: SHH 0x10a096d0 // FUNCTION: SHH 0x10a09940 // FUNCTION: SHH 0x10a09960 // seqgen: functor statement // FUNCTION: SHH 0x10a099f0 // FUNCTION: SHH 0x10a09a10 // FUNCTION: SHH 0x10a09a40 // FUNCTION: SHH 0x10a09a60 // FUNCTION: SHH 0x10a09a80 // FUNCTION: SHH 0x10a09aa0 // FUNCTION: SHH 0x10a09ac0 // FUNCTION: SHH 0x10a09ae0 // FUNCTION: SHH 0x10a09b00 // FUNCTION: SHH 0x10a09b20 // seqgen: tick statement // FUNCTION: SHH360 0x82d600d8 // FUNCTION: SHH360 0x82d58100 // FUNCTION: SHH360 0x82d58138 // FUNCTION: SHH360 0x82d54338 // FUNCTION: SHH360 0x82d54340 // FUNCTION: SHH360 0x82d543f8 // FUNCTION: SHH360 0x82d54400 // FUNCTION: SHH360 0x82d54410 // FUNCTION: SHH360 0x82d54418 // FUNCTION: SHH360 0x82d54420 // FUNCTION: SHH360 0x82d54428 // FUNCTION: SHH360 0x82d54430 // FUNCTION: SHH360 0x82d54438 // FUNCTION: SHH360 0x82d54440 // FUNCTION: SHH360 0x82d54448 // FUNCTION: SHH360 0x82d5dd50
SCRIPT_SEQUENCE(seq_NDL_R1_HighF_D, char_script_Needler, "NDL_R1_HighF_D", sq_idx_NDL_R1_HighF_D) SCRIPT_SEQUENCE_INIT(seq_NDL_R1_HighF_D) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R1_NDL_HighF_D"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R1_HighF_D) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TLengthModCondition condition(4), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TFrameRangeCondition condition(4, 14, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TFrameRangeCondition condition(15, 15, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_D, char_script_Needler, TFrameRangeCondition condition(16, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R1_HighF_D, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R1_HighF_D) short sq_idx_NDL_R1_HighF_L; // FUNCTION: SHH 0x10a09ba0 // FUNCTION: SHH 0x10a09bf0 // FUNCTION: SHH 0x10a09c30 // FUNCTION: SHH 0x10a09ea0 // FUNCTION: SHH 0x10a09ec0 // seqgen: functor statement // FUNCTION: SHH 0x10a09f50 // FUNCTION: SHH 0x10a09f70 // FUNCTION: SHH 0x10a09fa0 // FUNCTION: SHH 0x10a09fc0 // FUNCTION: SHH 0x10a09fe0 // FUNCTION: SHH 0x10a0a000 // FUNCTION: SHH 0x10a0a020 // FUNCTION: SHH 0x10a0a040 // FUNCTION: SHH 0x10a0a060 // FUNCTION: SHH 0x10a0a080 // seqgen: tick statement // FUNCTION: SHH360 0x82d5dda0 // FUNCTION: SHH360 0x82d58368 // FUNCTION: SHH360 0x82d583a0 // FUNCTION: SHH360 0x82d54488 // FUNCTION: SHH360 0x82d54490 // FUNCTION: SHH360 0x82d54548 // FUNCTION: SHH360 0x82d54550 // FUNCTION: SHH360 0x82d54560 // FUNCTION: SHH360 0x82d54568 // FUNCTION: SHH360 0x82d54570 // FUNCTION: SHH360 0x82d54578 // FUNCTION: SHH360 0x82d54580 // FUNCTION: SHH360 0x82d54588 // FUNCTION: SHH360 0x82d54590 // FUNCTION: SHH360 0x82d54598 // FUNCTION: SHH360 0x82d5de08
SCRIPT_SEQUENCE(seq_NDL_R1_HighF_L, char_script_Needler, "NDL_R1_HighF_L", sq_idx_NDL_R1_HighF_L) SCRIPT_SEQUENCE_INIT(seq_NDL_R1_HighF_L) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R1_NDL_HighF_L"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R1_HighF_L) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_L, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R1_HighF_L, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R1_HighF_L) short sq_idx_NDL_R1_HighF_R; // FUNCTION: SHH 0x10a0a100 // FUNCTION: SHH 0x10a0a150 // FUNCTION: SHH 0x10a0a190 // FUNCTION: SHH 0x10a0a400 // FUNCTION: SHH 0x10a0a420 // seqgen: functor statement // FUNCTION: SHH 0x10a0a4b0 // FUNCTION: SHH 0x10a0a4d0 // FUNCTION: SHH 0x10a0a500 // FUNCTION: SHH 0x10a0a520 // FUNCTION: SHH 0x10a0a540 // FUNCTION: SHH 0x10a0a560 // FUNCTION: SHH 0x10a0a580 // FUNCTION: SHH 0x10a0a5a0 // FUNCTION: SHH 0x10a0a5c0 // FUNCTION: SHH 0x10a0a5e0 // seqgen: tick statement // FUNCTION: SHH360 0x82d5de58 // FUNCTION: SHH360 0x82d585d0 // FUNCTION: SHH360 0x82d58608 // FUNCTION: SHH360 0x82d545d8 // FUNCTION: SHH360 0x82d545e0 // FUNCTION: SHH360 0x82d54698 // FUNCTION: SHH360 0x82d546a0 // FUNCTION: SHH360 0x82d546b0 // FUNCTION: SHH360 0x82d546b8 // FUNCTION: SHH360 0x82d546c0 // FUNCTION: SHH360 0x82d546c8 // FUNCTION: SHH360 0x82d546d0 // FUNCTION: SHH360 0x82d546d8 // FUNCTION: SHH360 0x82d546e0 // FUNCTION: SHH360 0x82d546e8 // FUNCTION: SHH360 0x82d5dec0
SCRIPT_SEQUENCE(seq_NDL_R1_HighF_R, char_script_Needler, "NDL_R1_HighF_R", sq_idx_NDL_R1_HighF_R) SCRIPT_SEQUENCE_INIT(seq_NDL_R1_HighF_R) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R1_NDL_HighF_R"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R1_HighF_R) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_R, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R1_HighF_R, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R1_HighF_R) short sq_idx_NDL_R1_HighF_U; // FUNCTION: SHH 0x10a0a660 // FUNCTION: SHH 0x10a0a6b0 // FUNCTION: SHH 0x10a0a6f0 // FUNCTION: SHH 0x10a0a960 // FUNCTION: SHH 0x10a0a980 // seqgen: functor statement // FUNCTION: SHH 0x10a0aa10 // FUNCTION: SHH 0x10a0aa30 // FUNCTION: SHH 0x10a0aa60 // FUNCTION: SHH 0x10a0aa80 // FUNCTION: SHH 0x10a0aaa0 // FUNCTION: SHH 0x10a0aac0 // FUNCTION: SHH 0x10a0aae0 // FUNCTION: SHH 0x10a0ab00 // FUNCTION: SHH 0x10a0ab20 // FUNCTION: SHH 0x10a0ab40 // seqgen: tick statement // FUNCTION: SHH360 0x82d5df10 // FUNCTION: SHH360 0x82d58838 // FUNCTION: SHH360 0x82d58870 // FUNCTION: SHH360 0x82d54728 // FUNCTION: SHH360 0x82d54730 // FUNCTION: SHH360 0x82d547e8 // FUNCTION: SHH360 0x82d547f0 // FUNCTION: SHH360 0x82d54800 // FUNCTION: SHH360 0x82d54808 // FUNCTION: SHH360 0x82d54810 // FUNCTION: SHH360 0x82d54818 // FUNCTION: SHH360 0x82d54820 // FUNCTION: SHH360 0x82d54828 // FUNCTION: SHH360 0x82d54830 // FUNCTION: SHH360 0x82d54838 // FUNCTION: SHH360 0x82d5df78
SCRIPT_SEQUENCE(seq_NDL_R1_HighF_U, char_script_Needler, "NDL_R1_HighF_U", sq_idx_NDL_R1_HighF_U) SCRIPT_SEQUENCE_INIT(seq_NDL_R1_HighF_U) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R1_NDL_HighF_U"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R1_HighF_U) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R1_HighF_U, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R1_HighF_U, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R1_HighF_U) // FUNCTION: SHH 0x10a0abc0 // FUNCTION: SHH 0x10a0ac10 // FUNCTION: SHH 0x10a0ac50 // FUNCTION: SHH 0x10a0aec0 // FUNCTION: SHH 0x10a0aee0 // seqgen: functor statement // FUNCTION: SHH 0x10a0af70 // FUNCTION: SHH 0x10a0af90 // FUNCTION: SHH 0x10a0afc0 // FUNCTION: SHH 0x10a0afe0 // FUNCTION: SHH 0x10a0b000 // FUNCTION: SHH 0x10a0b020 // FUNCTION: SHH 0x10a0b040 // FUNCTION: SHH 0x10a0b060 // FUNCTION: SHH 0x10a0b080 // FUNCTION: SHH 0x10a0b0a0 // seqgen: tick statement // FUNCTION: SHH360 0x82d5dfc8 // FUNCTION: SHH360 0x82d58aa0 // FUNCTION: SHH360 0x82d58ad8 // FUNCTION: SHH360 0x82d54878 // FUNCTION: SHH360 0x82d54880 // FUNCTION: SHH360 0x82d54938 // FUNCTION: SHH360 0x82d54940 // FUNCTION: SHH360 0x82d54950 // FUNCTION: SHH360 0x82d54958 // FUNCTION: SHH360 0x82d54960 // FUNCTION: SHH360 0x82d54968 // FUNCTION: SHH360 0x82d54970 // FUNCTION: SHH360 0x82d54978 // FUNCTION: SHH360 0x82d54980 // FUNCTION: SHH360 0x82d54988 // FUNCTION: SHH360 0x82d5e030
short sq_idx_NDL_R2_HighF_D;
SCRIPT_SEQUENCE(seq_NDL_R2_HighF_D, char_script_Needler, "NDL_R2_HighF_D", sq_idx_NDL_R2_HighF_D) SCRIPT_SEQUENCE_INIT(seq_NDL_R2_HighF_D) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R2_NDL_HighF_D"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R2_HighF_D) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_D, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R2_HighF_D, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R2_HighF_D) short sq_idx_NDL_R2_HighF_L; // FUNCTION: SHH 0x10a0b120 // FUNCTION: SHH 0x10a0b170 // FUNCTION: SHH 0x10a0b1b0 // FUNCTION: SHH 0x10a0b420 // FUNCTION: SHH 0x10a0b440 // seqgen: functor statement // FUNCTION: SHH 0x10a0b4d0 // FUNCTION: SHH 0x10a0b4f0 // FUNCTION: SHH 0x10a0b520 // FUNCTION: SHH 0x10a0b540 // FUNCTION: SHH 0x10a0b560 // FUNCTION: SHH 0x10a0b580 // FUNCTION: SHH 0x10a0b5a0 // FUNCTION: SHH 0x10a0b5c0 // FUNCTION: SHH 0x10a0b5e0 // FUNCTION: SHH 0x10a0b600 // seqgen: tick statement // FUNCTION: SHH360 0x82d5e080 // FUNCTION: SHH360 0x82d58d08 // FUNCTION: SHH360 0x82d58d40 // FUNCTION: SHH360 0x82d549c8 // FUNCTION: SHH360 0x82d549d0 // FUNCTION: SHH360 0x82d54a88 // FUNCTION: SHH360 0x82d54a90 // FUNCTION: SHH360 0x82d54aa0 // FUNCTION: SHH360 0x82d54aa8 // FUNCTION: SHH360 0x82d54ab0 // FUNCTION: SHH360 0x82d54ab8 // FUNCTION: SHH360 0x82d54ac0 // FUNCTION: SHH360 0x82d54ac8 // FUNCTION: SHH360 0x82d54ad0 // FUNCTION: SHH360 0x82d54ad8 // FUNCTION: SHH360 0x82d5e0e8
SCRIPT_SEQUENCE(seq_NDL_R2_HighF_L, char_script_Needler, "NDL_R2_HighF_L", sq_idx_NDL_R2_HighF_L) SCRIPT_SEQUENCE_INIT(seq_NDL_R2_HighF_L) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R2_NDL_HighF_L"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R2_HighF_L) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_L, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R2_HighF_L, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R2_HighF_L) short sq_idx_NDL_R2_HighF_R; // FUNCTION: SHH 0x10a0b680 // FUNCTION: SHH 0x10a0b6d0 // FUNCTION: SHH 0x10a0b710 // FUNCTION: SHH 0x10a0b980 // FUNCTION: SHH 0x10a0b9a0 // seqgen: functor statement // FUNCTION: SHH 0x10a0ba30 // FUNCTION: SHH 0x10a0ba50 // FUNCTION: SHH 0x10a0ba80 // FUNCTION: SHH 0x10a0baa0 // FUNCTION: SHH 0x10a0bac0 // FUNCTION: SHH 0x10a0bae0 // FUNCTION: SHH 0x10a0bb00 // FUNCTION: SHH 0x10a0bb20 // FUNCTION: SHH 0x10a0bb40 // FUNCTION: SHH 0x10a0bb60 // seqgen: tick statement // FUNCTION: SHH360 0x82d5e138 // FUNCTION: SHH360 0x82d58f70 // FUNCTION: SHH360 0x82d58fa8 // FUNCTION: SHH360 0x82d54b18 // FUNCTION: SHH360 0x82d54b20 // FUNCTION: SHH360 0x82d54bd8 // FUNCTION: SHH360 0x82d54be0 // FUNCTION: SHH360 0x82d54bf0 // FUNCTION: SHH360 0x82d54bf8 // FUNCTION: SHH360 0x82d54c00 // FUNCTION: SHH360 0x82d54c08 // FUNCTION: SHH360 0x82d54c10 // FUNCTION: SHH360 0x82d54c18 // FUNCTION: SHH360 0x82d54c20 // FUNCTION: SHH360 0x82d54c28 // FUNCTION: SHH360 0x82d5e1a0
SCRIPT_SEQUENCE(seq_NDL_R2_HighF_R, char_script_Needler, "NDL_R2_HighF_R", sq_idx_NDL_R2_HighF_R) SCRIPT_SEQUENCE_INIT(seq_NDL_R2_HighF_R) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R2_NDL_HighF_R"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R2_HighF_R) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_R, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R2_HighF_R, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R2_HighF_R) short sq_idx_NDL_R2_HighF_U; // FUNCTION: SHH 0x10a0bbe0 // FUNCTION: SHH 0x10a0bc30 // FUNCTION: SHH 0x10a0bc70 // FUNCTION: SHH 0x10a0bee0 // FUNCTION: SHH 0x10a0bf00 // seqgen: functor statement // FUNCTION: SHH 0x10a0bf90 // FUNCTION: SHH 0x10a0bfb0 // FUNCTION: SHH 0x10a0bfe0 // FUNCTION: SHH 0x10a0c000 // FUNCTION: SHH 0x10a0c020 // FUNCTION: SHH 0x10a0c040 // FUNCTION: SHH 0x10a0c060 // FUNCTION: SHH 0x10a0c080 // FUNCTION: SHH 0x10a0c0a0 // FUNCTION: SHH 0x10a0c0c0 // seqgen: tick statement // FUNCTION: SHH360 0x82d5e1f0 // FUNCTION: SHH360 0x82d591d8 // FUNCTION: SHH360 0x82d59210 // FUNCTION: SHH360 0x82d54c68 // FUNCTION: SHH360 0x82d54c70 // FUNCTION: SHH360 0x82d54d28 // FUNCTION: SHH360 0x82d54d30 // FUNCTION: SHH360 0x82d54d40 // FUNCTION: SHH360 0x82d54d48 // FUNCTION: SHH360 0x82d54d50 // FUNCTION: SHH360 0x82d54d58 // FUNCTION: SHH360 0x82d54d60 // FUNCTION: SHH360 0x82d54d68 // FUNCTION: SHH360 0x82d54d70 // FUNCTION: SHH360 0x82d54d78 // FUNCTION: SHH360 0x82d5e258
SCRIPT_SEQUENCE(seq_NDL_R2_HighF_U, char_script_Needler, "NDL_R2_HighF_U", sq_idx_NDL_R2_HighF_U) SCRIPT_SEQUENCE_INIT(seq_NDL_R2_HighF_U) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R2_NDL_HighF_U"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R2_HighF_U) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TLengthModCondition condition(5), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighF_U, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R2_HighF_U, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R2_HighF_U) // FUNCTION: SHH 0x10a0c140 // FUNCTION: SHH 0x10a0c190 // FUNCTION: SHH 0x10a0c1d0 // FUNCTION: SHH 0x10a0c440 // FUNCTION: SHH 0x10a0c460 // seqgen: functor statement // FUNCTION: SHH 0x10a0c4f0 // FUNCTION: SHH 0x10a0c510 // FUNCTION: SHH 0x10a0c540 // FUNCTION: SHH 0x10a0c560 // FUNCTION: SHH 0x10a0c580 // FUNCTION: SHH 0x10a0c5a0 // FUNCTION: SHH 0x10a0c5c0 // FUNCTION: SHH 0x10a0c5e0 // FUNCTION: SHH 0x10a0c600 // FUNCTION: SHH 0x10a0c620 // seqgen: tick statement // FUNCTION: SHH360 0x82d5e2a8 // FUNCTION: SHH360 0x82d59440 // FUNCTION: SHH360 0x82d59478 // FUNCTION: SHH360 0x82d54db8 // FUNCTION: SHH360 0x82d54dc0 // FUNCTION: SHH360 0x82d54e78 // FUNCTION: SHH360 0x82d54e80 // FUNCTION: SHH360 0x82d54e90 // FUNCTION: SHH360 0x82d54e98 // FUNCTION: SHH360 0x82d54ea0 // FUNCTION: SHH360 0x82d54ea8 // FUNCTION: SHH360 0x82d54eb0 // FUNCTION: SHH360 0x82d54eb8 // FUNCTION: SHH360 0x82d54ec0 // FUNCTION: SHH360 0x82d54ec8 // FUNCTION: SHH360 0x82d5e310

short sq_idx_NDL_BlockL;
SCRIPT_SEQUENCE(seq_NDL_BlockL, char_script_Needler, "NDL_BlockL", sq_idx_NDL_BlockL) SCRIPT_SEQUENCE_INIT(seq_NDL_BlockL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NDL_BlockL"; m_speed = 1.25f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_BlockL) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (1) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockL, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_BlockL, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } if (c.Sequence_GetTick(0) > 18 && c.InReactionForAmountOfTime(2.5f)) { c.Blend(sq_idx_Needler_LegR_Swipe, 10, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_BlockL) short sq_idx_NDL_BlockR; // FUNCTION: SHH 0x10a0c6a0 // FUNCTION: SHH 0x10a0c6f0 // FUNCTION: SHH 0x10a0c730 // FUNCTION: SHH 0x10a0c9a0 // FUNCTION: SHH 0x10a0c9c0 // seqgen: functor statement // FUNCTION: SHH 0x10a0ca60 // FUNCTION: SHH 0x10a0ca80 // FUNCTION: SHH 0x10a0cab0 // FUNCTION: SHH 0x10a0cad0 // FUNCTION: SHH 0x10a0caf0 // FUNCTION: SHH 0x10a0cb10 // FUNCTION: SHH 0x10a0cb30 // FUNCTION: SHH 0x10a0cb50 // FUNCTION: SHH 0x10a0cb70 // FUNCTION: SHH 0x10a0cb90 // seqgen: tick statement // FUNCTION: SHH360 0x82d5e360 // FUNCTION: SHH360 0x82d596a8 // FUNCTION: SHH360 0x82d596e0 // FUNCTION: SHH360 0x82d54f08 // FUNCTION: SHH360 0x82d54f10 // FUNCTION: SHH360 0x82d54fe0 // FUNCTION: SHH360 0x82d54fe8 // FUNCTION: SHH360 0x82d54ff8 // FUNCTION: SHH360 0x82d55000 // FUNCTION: SHH360 0x82d55008 // FUNCTION: SHH360 0x82d55010 // FUNCTION: SHH360 0x82d55018 // FUNCTION: SHH360 0x82d55020 // FUNCTION: SHH360 0x82d55028 // FUNCTION: SHH360 0x82d55030 // FUNCTION: SHH360 0x82d5e3c8
SCRIPT_SEQUENCE(seq_NDL_BlockR, char_script_Needler, "NDL_BlockR", sq_idx_NDL_BlockR) SCRIPT_SEQUENCE_INIT(seq_NDL_BlockR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NDL_BlockR"; m_speed = 1.25f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_BlockR) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (1) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockR, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_BlockR, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } if (c.Sequence_GetTick(0) > 18 && c.InReactionForAmountOfTime(2.5f)) { c.Blend(sq_idx_Needler_LegR_Swipe, 10, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_BlockR) short sq_idx_NDL_BlockF; // FUNCTION: SHH 0x10a0cc50 // FUNCTION: SHH 0x10a0cca0 // FUNCTION: SHH 0x10a0cce0 // FUNCTION: SHH 0x10a0cf50 // FUNCTION: SHH 0x10a0cf70 // seqgen: functor statement // FUNCTION: SHH 0x10a0d010 // FUNCTION: SHH 0x10a0d030 // FUNCTION: SHH 0x10a0d060 // FUNCTION: SHH 0x10a0d080 // FUNCTION: SHH 0x10a0d0a0 // FUNCTION: SHH 0x10a0d0c0 // FUNCTION: SHH 0x10a0d0e0 // FUNCTION: SHH 0x10a0d100 // FUNCTION: SHH 0x10a0d120 // FUNCTION: SHH 0x10a0d140 // seqgen: tick statement // FUNCTION: SHH360 0x82d5e418 // FUNCTION: SHH360 0x82d59910 // FUNCTION: SHH360 0x82d59948 // FUNCTION: SHH360 0x82d550b8 // FUNCTION: SHH360 0x82d550c0 // FUNCTION: SHH360 0x82d55190 // FUNCTION: SHH360 0x82d55198 // FUNCTION: SHH360 0x82d551a8 // FUNCTION: SHH360 0x82d551b0 // FUNCTION: SHH360 0x82d551b8 // FUNCTION: SHH360 0x82d551c0 // FUNCTION: SHH360 0x82d551c8 // FUNCTION: SHH360 0x82d551d0 // FUNCTION: SHH360 0x82d551d8 // FUNCTION: SHH360 0x82d551e0 // FUNCTION: SHH360 0x82d5e480
SCRIPT_SEQUENCE(seq_NDL_BlockF, char_script_Needler, "NDL_BlockF", sq_idx_NDL_BlockF) SCRIPT_SEQUENCE_INIT(seq_NDL_BlockF) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "NDL_BlockF"; m_speed = 1.25f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_BlockF) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockF, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (1) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockF, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_BlockF, char_script_Needler, TFrameRangeCondition condition(0, 37, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_BlockF, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } if (c.Sequence_GetTick(0) > 18 && c.InReactionForAmountOfTime(2.5f)) { c.Blend(sq_idx_Needler_LegR_Swipe, 10, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_BlockF) // FUNCTION: SHH 0x10a0d200 // FUNCTION: SHH 0x10a0d250 // FUNCTION: SHH 0x10a0d290 // FUNCTION: SHH 0x10a0d370 // FUNCTION: SHH 0x10a0d390 // seqgen: functor statement // FUNCTION: SHH 0x10a0d430 // FUNCTION: SHH 0x10a0d450 // FUNCTION: SHH 0x10a0d480 // FUNCTION: SHH 0x10a0d4a0 // seqgen: tick statement // FUNCTION: SHH360 0x82d5e4d0 // FUNCTION: SHH360 0x82d59b78 // FUNCTION: SHH360 0x82d59bb0 // FUNCTION: SHH360 0x82d55268 // FUNCTION: SHH360 0x82d55270 // FUNCTION: SHH360 0x82d55340 // FUNCTION: SHH360 0x82d55348 // FUNCTION: SHH360 0x82d55358 // FUNCTION: SHH360 0x82d55360 // FUNCTION: SHH360 0x82d5e538

short sq_idx_NDL_R2_HighB;
SCRIPT_SEQUENCE(seq_NDL_R2_HighB, char_script_Needler, "NDL_R2_HighB", sq_idx_NDL_R2_HighB) SCRIPT_SEQUENCE_INIT(seq_NDL_R2_HighB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R2_NDL_HighB_D"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R2_HighB) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TFrameRangeCondition condition(0, 5, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TFrameRangeCondition condition(6, 6, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TLengthModCondition condition(10), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TFrameRangeCondition condition(7, 16, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TFrameRangeCondition condition(17, 17, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R2_HighB, char_script_Needler, TFrameRangeCondition condition(18, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R2_HighB, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R2_HighB) short sq_idx_NDL_R3_HighF_D; // FUNCTION: SHH 0x10a0d560 // FUNCTION: SHH 0x10a0d5b0 // FUNCTION: SHH 0x10a0d5f0 // FUNCTION: SHH 0x10a0d860 // FUNCTION: SHH 0x10a0d880 // seqgen: functor statement // FUNCTION: SHH 0x10a0d910 // FUNCTION: SHH 0x10a0d930 // FUNCTION: SHH 0x10a0d960 // FUNCTION: SHH 0x10a0d980 // FUNCTION: SHH 0x10a0d9a0 // FUNCTION: SHH 0x10a0d9c0 // FUNCTION: SHH 0x10a0d9e0 // FUNCTION: SHH 0x10a0da00 // FUNCTION: SHH 0x10a0da20 // FUNCTION: SHH 0x10a0da40 // seqgen: tick statement // FUNCTION: SHH360 0x82d5e588 // FUNCTION: SHH360 0x82d59ca8 // FUNCTION: SHH360 0x82d59ce0 // FUNCTION: SHH360 0x82d553e8 // FUNCTION: SHH360 0x82d553f0 // FUNCTION: SHH360 0x82d554a8 // FUNCTION: SHH360 0x82d554b0 // FUNCTION: SHH360 0x82d554c0 // FUNCTION: SHH360 0x82d554c8 // FUNCTION: SHH360 0x82d554d0 // FUNCTION: SHH360 0x82d554d8 // FUNCTION: SHH360 0x82d554e0 // FUNCTION: SHH360 0x82d554e8 // FUNCTION: SHH360 0x82d554f0 // FUNCTION: SHH360 0x82d554f8 // FUNCTION: SHH360 0x82d5e5f0
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_D, char_script_Needler, "NDL_R3_HighF_D", sq_idx_NDL_R3_HighF_D) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_D) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_D"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_D) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TLengthModCondition condition(4), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TFrameRangeCondition condition(4, 13, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TFrameRangeCondition condition(14, 14, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D, char_script_Needler, TFrameRangeCondition condition(15, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_D, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_D) short sq_idx_NDL_R3_HighF_L; // FUNCTION: SHH 0x10a0dac0 // FUNCTION: SHH 0x10a0db10 // FUNCTION: SHH 0x10a0db50 // FUNCTION: SHH 0x10a0ddc0 // FUNCTION: SHH 0x10a0dde0 // seqgen: functor statement // FUNCTION: SHH 0x10a0de70 // FUNCTION: SHH 0x10a0de90 // FUNCTION: SHH 0x10a0dec0 // FUNCTION: SHH 0x10a0dee0 // FUNCTION: SHH 0x10a0df00 // FUNCTION: SHH 0x10a0df20 // FUNCTION: SHH 0x10a0df40 // FUNCTION: SHH 0x10a0df60 // FUNCTION: SHH 0x10a0df80 // FUNCTION: SHH 0x10a0dfa0 // seqgen: tick statement // FUNCTION: SHH360 0x82d5e640 // FUNCTION: SHH360 0x82d59f10 // FUNCTION: SHH360 0x82d59f48 // FUNCTION: SHH360 0x82d55538 // FUNCTION: SHH360 0x82d55540 // FUNCTION: SHH360 0x82d555f8 // FUNCTION: SHH360 0x82d55600 // FUNCTION: SHH360 0x82d55610 // FUNCTION: SHH360 0x82d55618 // FUNCTION: SHH360 0x82d55620 // FUNCTION: SHH360 0x82d55628 // FUNCTION: SHH360 0x82d55630 // FUNCTION: SHH360 0x82d55638 // FUNCTION: SHH360 0x82d55640 // FUNCTION: SHH360 0x82d55648 // FUNCTION: SHH360 0x82d5e6a8
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_L, char_script_Needler, "NDL_R3_HighF_L", sq_idx_NDL_R3_HighF_L) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_L) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_L"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_L) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TFrameRangeCondition condition(0, 12, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TFrameRangeCondition condition(13, 13, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TLengthModCondition condition(30), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TFrameRangeCondition condition(14, 50, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TFrameRangeCondition condition(51, 51, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L, char_script_Needler, TFrameRangeCondition condition(52, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_L, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_L) short sq_idx_NDL_R3_HighF_R; // FUNCTION: SHH 0x10a0e020 // FUNCTION: SHH 0x10a0e070 // FUNCTION: SHH 0x10a0e0b0 // FUNCTION: SHH 0x10a0e320 // FUNCTION: SHH 0x10a0e340 // seqgen: functor statement // FUNCTION: SHH 0x10a0e3d0 // FUNCTION: SHH 0x10a0e3f0 // FUNCTION: SHH 0x10a0e420 // FUNCTION: SHH 0x10a0e440 // FUNCTION: SHH 0x10a0e460 // FUNCTION: SHH 0x10a0e480 // FUNCTION: SHH 0x10a0e4a0 // FUNCTION: SHH 0x10a0e4c0 // FUNCTION: SHH 0x10a0e4e0 // FUNCTION: SHH 0x10a0e500 // seqgen: tick statement // FUNCTION: SHH360 0x82d5e6f8 // FUNCTION: SHH360 0x82d5a178 // FUNCTION: SHH360 0x82d5a1b0 // FUNCTION: SHH360 0x82d55688 // FUNCTION: SHH360 0x82d55690 // FUNCTION: SHH360 0x82d55748 // FUNCTION: SHH360 0x82d55750 // FUNCTION: SHH360 0x82d55760 // FUNCTION: SHH360 0x82d55768 // FUNCTION: SHH360 0x82d55770 // FUNCTION: SHH360 0x82d55778 // FUNCTION: SHH360 0x82d55780 // FUNCTION: SHH360 0x82d55788 // FUNCTION: SHH360 0x82d55790 // FUNCTION: SHH360 0x82d55798 // FUNCTION: SHH360 0x82d5e760
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_R, char_script_Needler, "NDL_R3_HighF_R", sq_idx_NDL_R3_HighF_R) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_R) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_R"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_R) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TFrameRangeCondition condition(0, 12, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TFrameRangeCondition condition(13, 13, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TLengthModCondition condition(30), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TFrameRangeCondition condition(14, 50, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TFrameRangeCondition condition(51, 51, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R, char_script_Needler, TFrameRangeCondition condition(52, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_R, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_R) short sq_idx_NDL_R3_HighF_U; // FUNCTION: SHH 0x10a0e580 // FUNCTION: SHH 0x10a0e5d0 // FUNCTION: SHH 0x10a0e610 // FUNCTION: SHH 0x10a0e880 // FUNCTION: SHH 0x10a0e8a0 // seqgen: functor statement // FUNCTION: SHH 0x10a0e930 // FUNCTION: SHH 0x10a0e950 // FUNCTION: SHH 0x10a0e980 // FUNCTION: SHH 0x10a0e9a0 // FUNCTION: SHH 0x10a0e9c0 // FUNCTION: SHH 0x10a0e9e0 // FUNCTION: SHH 0x10a0ea00 // FUNCTION: SHH 0x10a0ea20 // FUNCTION: SHH 0x10a0ea40 // FUNCTION: SHH 0x10a0ea60 // seqgen: tick statement // FUNCTION: SHH360 0x82d5e7b0 // FUNCTION: SHH360 0x82d5a3e0 // FUNCTION: SHH360 0x82d5a418 // FUNCTION: SHH360 0x82d557d8 // FUNCTION: SHH360 0x82d557e0 // FUNCTION: SHH360 0x82d55898 // FUNCTION: SHH360 0x82d558a0 // FUNCTION: SHH360 0x82d558b0 // FUNCTION: SHH360 0x82d558b8 // FUNCTION: SHH360 0x82d558c0 // FUNCTION: SHH360 0x82d558c8 // FUNCTION: SHH360 0x82d558d0 // FUNCTION: SHH360 0x82d558d8 // FUNCTION: SHH360 0x82d558e0 // FUNCTION: SHH360 0x82d558e8 // FUNCTION: SHH360 0x82d5e818
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_U, char_script_Needler, "NDL_R3_HighF_U", sq_idx_NDL_R3_HighF_U) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_U) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_U"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_U) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_U, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_U) short sq_idx_NDL_R3_HighF_D_Stun; // FUNCTION: SHH 0x10a0eae0 // FUNCTION: SHH 0x10a0eb30 // FUNCTION: SHH 0x10a0eb70 // FUNCTION: SHH 0x10a0ec50 // FUNCTION: SHH 0x10a0ec70 // seqgen: functor statement // FUNCTION: SHH 0x10a0ed00 // FUNCTION: SHH 0x10a0ed20 // FUNCTION: SHH 0x10a0ed50 // FUNCTION: SHH 0x10a0ed70 // seqgen: tick statement // FUNCTION: SHH360 0x82d5e868 // FUNCTION: SHH360 0x82d5a648 // FUNCTION: SHH360 0x82d5a680 // FUNCTION: SHH360 0x82d55928 // FUNCTION: SHH360 0x82d55930 // FUNCTION: SHH360 0x82d559e8 // FUNCTION: SHH360 0x82d559f0 // FUNCTION: SHH360 0x82d55a00 // FUNCTION: SHH360 0x82d55a08 // FUNCTION: SHH360 0x82d5e8d0
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_D_Stun, char_script_Needler, "NDL_R3_HighF_D_Stun", sq_idx_NDL_R3_HighF_D_Stun) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_D_Stun) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_D"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_D_Stun) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TLengthModCondition condition(4), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TFrameRangeCondition condition(4, 13, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TFrameRangeCondition condition(14, 14, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_D_Stun, char_script_Needler, TFrameRangeCondition condition(15, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_D_Stun, char_script_Needler) c.tTicksSpentInSeq++; if (1 && c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 44) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_D_Stun) short sq_idx_NDL_R3_HighF_L_Stun; // FUNCTION: SHH 0x10a0edf0 // FUNCTION: SHH 0x10a0ee40 // FUNCTION: SHH 0x10a0ee80 // FUNCTION: SHH 0x10a0f0f0 // FUNCTION: SHH 0x10a0f110 // seqgen: functor statement // FUNCTION: SHH 0x10a0f1a0 // FUNCTION: SHH 0x10a0f1c0 // FUNCTION: SHH 0x10a0f1f0 // FUNCTION: SHH 0x10a0f210 // FUNCTION: SHH 0x10a0f230 // FUNCTION: SHH 0x10a0f250 // FUNCTION: SHH 0x10a0f270 // FUNCTION: SHH 0x10a0f290 // FUNCTION: SHH 0x10a0f2b0 // FUNCTION: SHH 0x10a0f2d0 // FUNCTION: SHH360 0x82d5e920 // FUNCTION: SHH360 0x82d5a770 // FUNCTION: SHH360 0x82d5a7a8 // FUNCTION: SHH360 0x82d55a48 // FUNCTION: SHH360 0x82d55a50 // FUNCTION: SHH360 0x82d55b08 // FUNCTION: SHH360 0x82d55b10 // FUNCTION: SHH360 0x82d55b20 // FUNCTION: SHH360 0x82d55b28 // FUNCTION: SHH360 0x82d55b30 // FUNCTION: SHH360 0x82d55b38 // FUNCTION: SHH360 0x82d55b40 // FUNCTION: SHH360 0x82d55b48 // FUNCTION: SHH360 0x82d55b50 // FUNCTION: SHH360 0x82d55b58 // FUNCTION: SHH360 0x82d5e988
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_L_Stun, char_script_Needler, "NDL_R3_HighF_L_Stun", sq_idx_NDL_R3_HighF_L_Stun) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_L_Stun) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_L"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_L_Stun) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TFrameRangeCondition condition(0, 12, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TFrameRangeCondition condition(13, 13, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TLengthModCondition condition(30), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TFrameRangeCondition condition(14, 50, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TFrameRangeCondition condition(51, 51, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_L_Stun, char_script_Needler, TFrameRangeCondition condition(52, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_L_Stun, char_script_Needler) c.tTicksSpentInSeq++; if (1 && c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 35) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_L_Stun) short sq_idx_NDL_R3_HighF_R_Stun; // FUNCTION: SHH 0x10a0f350 // FUNCTION: SHH 0x10a0f3a0 // FUNCTION: SHH 0x10a0f3e0 // FUNCTION: SHH 0x10a0f650 // FUNCTION: SHH 0x10a0f670 // seqgen: functor statement // FUNCTION: SHH 0x10a0f700 // FUNCTION: SHH 0x10a0f720 // FUNCTION: SHH 0x10a0f750 // FUNCTION: SHH 0x10a0f770 // FUNCTION: SHH 0x10a0f790 // FUNCTION: SHH 0x10a0f7b0 // FUNCTION: SHH 0x10a0f7d0 // FUNCTION: SHH 0x10a0f7f0 // FUNCTION: SHH 0x10a0f810 // FUNCTION: SHH 0x10a0f830 // FUNCTION: SHH360 0x82d5e9d8 // FUNCTION: SHH360 0x82d5a9d8 // FUNCTION: SHH360 0x82d5aa10 // FUNCTION: SHH360 0x82d55be0 // FUNCTION: SHH360 0x82d55be8 // FUNCTION: SHH360 0x82d55ca0 // FUNCTION: SHH360 0x82d55ca8 // FUNCTION: SHH360 0x82d55cb8 // FUNCTION: SHH360 0x82d55cc0 // FUNCTION: SHH360 0x82d55cc8 // FUNCTION: SHH360 0x82d55cd0 // FUNCTION: SHH360 0x82d55cd8 // FUNCTION: SHH360 0x82d55ce0 // FUNCTION: SHH360 0x82d55ce8 // FUNCTION: SHH360 0x82d55cf0 // FUNCTION: SHH360 0x82d5ea40
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_R_Stun, char_script_Needler, "NDL_R3_HighF_R_Stun", sq_idx_NDL_R3_HighF_R_Stun) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_R_Stun) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_R"; m_speed = 2.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_R_Stun) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TFrameRangeCondition condition(0, 12, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TFrameRangeCondition condition(13, 13, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TLengthModCondition condition(30), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TFrameRangeCondition condition(14, 50, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TFrameRangeCondition condition(51, 51, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_R_Stun, char_script_Needler, TFrameRangeCondition condition(52, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_R_Stun, char_script_Needler) c.tTicksSpentInSeq++; if (1 && c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 35) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_R_Stun) short sq_idx_NDL_R3_HighF_U_Stun; // FUNCTION: SHH 0x10a0f8b0 // FUNCTION: SHH 0x10a0f900 // FUNCTION: SHH 0x10a0f940 // FUNCTION: SHH 0x10a0fbb0 // FUNCTION: SHH 0x10a0fbd0 // seqgen: functor statement // FUNCTION: SHH 0x10a0fc60 // FUNCTION: SHH 0x10a0fc80 // FUNCTION: SHH 0x10a0fcb0 // FUNCTION: SHH 0x10a0fcd0 // FUNCTION: SHH 0x10a0fcf0 // FUNCTION: SHH 0x10a0fd10 // FUNCTION: SHH 0x10a0fd30 // FUNCTION: SHH 0x10a0fd50 // FUNCTION: SHH 0x10a0fd70 // FUNCTION: SHH 0x10a0fd90 // FUNCTION: SHH360 0x82d5ea90 // FUNCTION: SHH360 0x82d5ac40 // FUNCTION: SHH360 0x82d5ac78 // FUNCTION: SHH360 0x82d55d78 // FUNCTION: SHH360 0x82d55d80 // FUNCTION: SHH360 0x82d55e38 // FUNCTION: SHH360 0x82d55e40 // FUNCTION: SHH360 0x82d55e50 // FUNCTION: SHH360 0x82d55e58 // FUNCTION: SHH360 0x82d55e60 // FUNCTION: SHH360 0x82d55e68 // FUNCTION: SHH360 0x82d55e70 // FUNCTION: SHH360 0x82d55e78 // FUNCTION: SHH360 0x82d55e80 // FUNCTION: SHH360 0x82d55e88 // FUNCTION: SHH360 0x82d5eaf8
SCRIPT_SEQUENCE(seq_NDL_R3_HighF_U_Stun, char_script_Needler, "NDL_R3_HighF_U_Stun", sq_idx_NDL_R3_HighF_U_Stun) SCRIPT_SEQUENCE_INIT(seq_NDL_R3_HighF_U_Stun) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R3_NDL_HighF_U"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R3_HighF_U_Stun) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U_Stun, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U_Stun, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R3_HighF_U_Stun, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R3_HighF_U_Stun, char_script_Needler) c.tTicksSpentInSeq++; if (1 && c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 32) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R3_HighF_U_Stun) // FUNCTION: SHH 0x10a0fe10 // FUNCTION: SHH 0x10a0fe60 // FUNCTION: SHH 0x10a0fea0 // FUNCTION: SHH 0x10a0ff80 // FUNCTION: SHH 0x10a0ffa0 // seqgen: functor statement // FUNCTION: SHH 0x10a10030 // FUNCTION: SHH 0x10a10050 // FUNCTION: SHH 0x10a10080 // FUNCTION: SHH 0x10a100a0 // FUNCTION: SHH360 0x82d5eb48 // FUNCTION: SHH360 0x82d5aea8 // FUNCTION: SHH360 0x82d5aee0 // FUNCTION: SHH360 0x82d55f10 // FUNCTION: SHH360 0x82d55f18 // FUNCTION: SHH360 0x82d55fd0 // FUNCTION: SHH360 0x82d55fd8 // FUNCTION: SHH360 0x82d55fe8 // FUNCTION: SHH360 0x82d55ff0 // FUNCTION: SHH360 0x82d5ebb0
short sq_idx_NDL_R4_HighB;
SCRIPT_SEQUENCE(seq_NDL_R4_HighB, char_script_Needler, "NDL_R4_HighB", sq_idx_NDL_R4_HighB) SCRIPT_SEQUENCE_INIT(seq_NDL_R4_HighB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R4_NDL_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R4_HighB) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnFront_Loop, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighB, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R4_HighB, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R4_HighB) short sq_idx_NDL_R4_HighF_D; // FUNCTION: SHH 0x10a10120 // FUNCTION: SHH 0x10a10170 // FUNCTION: SHH 0x10a101b0 // FUNCTION: SHH 0x10a10420 // FUNCTION: SHH 0x10a10440 // seqgen: functor statement // FUNCTION: SHH 0x10a104d0 // FUNCTION: SHH 0x10a104f0 // FUNCTION: SHH 0x10a10520 // FUNCTION: SHH 0x10a10540 // FUNCTION: SHH 0x10a10560 // FUNCTION: SHH 0x10a10580 // FUNCTION: SHH 0x10a105a0 // FUNCTION: SHH 0x10a105c0 // FUNCTION: SHH 0x10a105e0 // FUNCTION: SHH 0x10a10600 // seqgen: tick statement // FUNCTION: SHH360 0x82d5ec00 // FUNCTION: SHH360 0x82d5afd0 // FUNCTION: SHH360 0x82d5b008 // FUNCTION: SHH360 0x82d56078 // FUNCTION: SHH360 0x82d56080 // FUNCTION: SHH360 0x82d56138 // FUNCTION: SHH360 0x82d56140 // FUNCTION: SHH360 0x82d56160 // FUNCTION: SHH360 0x82d56168 // FUNCTION: SHH360 0x82d56170 // FUNCTION: SHH360 0x82d56178 // FUNCTION: SHH360 0x82d56180 // FUNCTION: SHH360 0x82d56188 // FUNCTION: SHH360 0x82d56190 // FUNCTION: SHH360 0x82d56198 // FUNCTION: SHH360 0x82d5ec68
SCRIPT_SEQUENCE(seq_NDL_R4_HighF_D, char_script_Needler, "NDL_R4_HighF_D", sq_idx_NDL_R4_HighF_D) SCRIPT_SEQUENCE_INIT(seq_NDL_R4_HighF_D) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R4_NDL_HighF_D"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R4_HighF_D) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnBack_Loop, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_D, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R4_HighF_D, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R4_HighF_D) short sq_idx_NDL_R4_HighL; // FUNCTION: SHH 0x10a10680 // FUNCTION: SHH 0x10a106d0 // FUNCTION: SHH 0x10a10710 // FUNCTION: SHH 0x10a10980 // FUNCTION: SHH 0x10a109a0 // seqgen: functor statement // FUNCTION: SHH 0x10a10a30 // FUNCTION: SHH 0x10a10a50 // FUNCTION: SHH 0x10a10a80 // FUNCTION: SHH 0x10a10aa0 // FUNCTION: SHH 0x10a10ac0 // FUNCTION: SHH 0x10a10ae0 // FUNCTION: SHH 0x10a10b00 // FUNCTION: SHH 0x10a10b20 // FUNCTION: SHH 0x10a10b40 // FUNCTION: SHH 0x10a10b60 // seqgen: tick statement // FUNCTION: SHH360 0x82d5ecb8 // FUNCTION: SHH360 0x82d5b238 // FUNCTION: SHH360 0x82d5b270 // FUNCTION: SHH360 0x82d561d8 // FUNCTION: SHH360 0x82d561e0 // FUNCTION: SHH360 0x82d56298 // FUNCTION: SHH360 0x82d562a0 // FUNCTION: SHH360 0x82d562c0 // FUNCTION: SHH360 0x82d562c8 // FUNCTION: SHH360 0x82d562d0 // FUNCTION: SHH360 0x82d562d8 // FUNCTION: SHH360 0x82d562e0 // FUNCTION: SHH360 0x82d562e8 // FUNCTION: SHH360 0x82d562f0 // FUNCTION: SHH360 0x82d562f8 // FUNCTION: SHH360 0x82d5ed20
SCRIPT_SEQUENCE(seq_NDL_R4_HighL, char_script_Needler, "NDL_R4_HighL", sq_idx_NDL_R4_HighL) SCRIPT_SEQUENCE_INIT(seq_NDL_R4_HighL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R4_NDL_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R4_HighL) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnBack_Loop, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighL, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R4_HighL, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R4_HighL) short sq_idx_NDL_R4_HighR; // FUNCTION: SHH 0x10a10be0 // FUNCTION: SHH 0x10a10c30 // FUNCTION: SHH 0x10a10c70 // FUNCTION: SHH 0x10a10ee0 // FUNCTION: SHH 0x10a10f00 // seqgen: functor statement // FUNCTION: SHH 0x10a10f90 // FUNCTION: SHH 0x10a10fb0 // FUNCTION: SHH 0x10a10fe0 // FUNCTION: SHH 0x10a11000 // FUNCTION: SHH 0x10a11020 // FUNCTION: SHH 0x10a11040 // FUNCTION: SHH 0x10a11060 // FUNCTION: SHH 0x10a11080 // FUNCTION: SHH 0x10a110a0 // FUNCTION: SHH 0x10a110c0 // seqgen: tick statement // FUNCTION: SHH360 0x82d5ed70 // FUNCTION: SHH360 0x82d5b4a0 // FUNCTION: SHH360 0x82d5b4d8 // FUNCTION: SHH360 0x82d56338 // FUNCTION: SHH360 0x82d56340 // FUNCTION: SHH360 0x82d563f8 // FUNCTION: SHH360 0x82d56400 // FUNCTION: SHH360 0x82d56420 // FUNCTION: SHH360 0x82d56428 // FUNCTION: SHH360 0x82d56430 // FUNCTION: SHH360 0x82d56438 // FUNCTION: SHH360 0x82d56440 // FUNCTION: SHH360 0x82d56448 // FUNCTION: SHH360 0x82d56450 // FUNCTION: SHH360 0x82d56458 // FUNCTION: SHH360 0x82d5edd8
SCRIPT_SEQUENCE(seq_NDL_R4_HighR, char_script_Needler, "NDL_R4_HighR", sq_idx_NDL_R4_HighR) SCRIPT_SEQUENCE_INIT(seq_NDL_R4_HighR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R4_NDL_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R4_HighR) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnBack_Loop, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighR, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R4_HighR, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R4_HighR) short sq_idx_NDL_R4_HighF_U; // FUNCTION: SHH 0x10a11140 // FUNCTION: SHH 0x10a11190 // FUNCTION: SHH 0x10a111d0 // FUNCTION: SHH 0x10a11440 // FUNCTION: SHH 0x10a11460 // seqgen: functor statement // FUNCTION: SHH 0x10a114f0 // FUNCTION: SHH 0x10a11510 // FUNCTION: SHH 0x10a11540 // FUNCTION: SHH 0x10a11560 // FUNCTION: SHH 0x10a11580 // FUNCTION: SHH 0x10a115a0 // FUNCTION: SHH 0x10a115c0 // FUNCTION: SHH 0x10a115e0 // FUNCTION: SHH 0x10a11600 // FUNCTION: SHH 0x10a11620 // seqgen: tick statement // FUNCTION: SHH360 0x82d5ee28 // FUNCTION: SHH360 0x82d5b708 // FUNCTION: SHH360 0x82d5b740 // FUNCTION: SHH360 0x82d56498 // FUNCTION: SHH360 0x82d564a0 // FUNCTION: SHH360 0x82d56558 // FUNCTION: SHH360 0x82d56560 // FUNCTION: SHH360 0x82d56580 // FUNCTION: SHH360 0x82d56588 // FUNCTION: SHH360 0x82d56590 // FUNCTION: SHH360 0x82d56598 // FUNCTION: SHH360 0x82d565a0 // FUNCTION: SHH360 0x82d565a8 // FUNCTION: SHH360 0x82d565b0 // FUNCTION: SHH360 0x82d565b8 // FUNCTION: SHH360 0x82d5ee90
SCRIPT_SEQUENCE(seq_NDL_R4_HighF_U, char_script_Needler, "NDL_R4_HighF_U", sq_idx_NDL_R4_HighF_U) SCRIPT_SEQUENCE_INIT(seq_NDL_R4_HighF_U) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "R4_NDL_HighF_U"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_NDL_R4_HighF_U) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 12, 3.0f, 1.0f); c.tTicksSpentInSeq = 0; if (false) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.AI_GetBrain().Add_Confidence(35.0f); } else { c.AI_GetBrain().Add_Confidence(-50.0f); }) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnFront_Loop, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TFrameRangeCondition condition(0, 1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TFrameRangeCondition condition(2, 2, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TLengthModCondition condition(15), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TFrameRangeCondition condition(3, 17, -1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TFrameRangeCondition condition(18, 18, 0), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_NDL_R4_HighF_U, char_script_Needler, TFrameRangeCondition condition(19, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_NDL_R4_HighF_U, char_script_Needler) c.tTicksSpentInSeq++; if (false) { if (c.Stun_GetCurrent() <= 0.0f && c.Sequence_GetTick(0) >= 0) { c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_NDL_R4_HighF_U) // FUNCTION: SHH 0x10a116a0 // FUNCTION: SHH 0x10a116f0 // FUNCTION: SHH 0x10a11730 // FUNCTION: SHH 0x10a119a0 // FUNCTION: SHH 0x10a119c0 // seqgen: functor statement // FUNCTION: SHH 0x10a11a50 // FUNCTION: SHH 0x10a11a70 // FUNCTION: SHH 0x10a11aa0 // FUNCTION: SHH 0x10a11ac0 // FUNCTION: SHH 0x10a11ae0 // FUNCTION: SHH 0x10a11b00 // FUNCTION: SHH 0x10a11b20 // FUNCTION: SHH 0x10a11b40 // FUNCTION: SHH 0x10a11b60 // FUNCTION: SHH 0x10a11b80 // seqgen: tick statement // FUNCTION: SHH360 0x82d5eee0 // FUNCTION: SHH360 0x82d5b970 // FUNCTION: SHH360 0x82d5b9a8 // FUNCTION: SHH360 0x82d565f8 // FUNCTION: SHH360 0x82d56600 // FUNCTION: SHH360 0x82d566b8 // FUNCTION: SHH360 0x82d566c0 // FUNCTION: SHH360 0x82d566e0 // FUNCTION: SHH360 0x82d566e8 // FUNCTION: SHH360 0x82d566f0 // FUNCTION: SHH360 0x82d566f8 // FUNCTION: SHH360 0x82d56700 // FUNCTION: SHH360 0x82d56708 // FUNCTION: SHH360 0x82d56710 // FUNCTION: SHH360 0x82d56718 // FUNCTION: SHH360 0x82d5ef48




short sq_idx_NDL_Ceil_React;
SCRIPT_SEQUENCE(seq_NDL_Ceil_React, char_script_Needler, "NDL_Ceil_React", sq_idx_NDL_Ceil_React) // FUNCTION: SHH 0x10a11c00 // FUNCTION: SHH360 0x82d5ef98

SCRIPT_SEQUENCE_INIT(seq_NDL_Ceil_React) // FUNCTION: SHH 0x10a11c50 // FUNCTION: SHH360 0x82d5bbd8
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_ceilingimpact_high";

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Ceil_React) // FUNCTION: SHH 0x10a11c90 // FUNCTION: SHH360 0x82d5bc10
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_React, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a11d70 // FUNCTION: SHH360 0x82d56758
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x10a11d90 // FUNCTION: SHH360 0x82d56760


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a11dc0 // FUNCTION: SHH360 0x82d56778


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a11df0 // FUNCTION: SHH360 0x82d56790



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_React, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a11e20 // FUNCTION: SHH360 0x82d567a0
SCRIPT_SEQUENCE_TICK(seq_NDL_Ceil_React, char_script_Needler) // FUNCTION: SHH 0x10a11e40 // FUNCTION: SHH360 0x82d567a8

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Ceil_React) // FUNCTION: SHH360 0x82d5f000










short sq_idx_GR_NDL_Knife_Finish;
SCRIPT_SEQUENCE(seq_GR_NDL_Knife_Finish, char_script_Needler, "GR_NDL_Knife_Finish", sq_idx_GR_NDL_Knife_Finish) // FUNCTION: SHH 0x10a11e70 // FUNCTION: SHH360 0x82d5f050

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Knife_Finish) // FUNCTION: SHH 0x10a11ec0 // FUNCTION: SHH360 0x82d5bd00
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALXNDL_Knife_Finish";
SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Knife_Finish) // FUNCTION: SHH 0x10a11f00 // FUNCTION: SHH360 0x82d5bd38
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a12250 // FUNCTION: SHH360 0x82d567b0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f); c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a12270 // FUNCTION: SHH360 0x82d567b8




	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a122f0 // FUNCTION: SHH360 0x82d56838


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(0, 38, -1), ) // FUNCTION: SHH 0x10a12320 // FUNCTION: SHH360 0x82d56850
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(39, 39, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("KnifeKillStart"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a12340 // FUNCTION: SHH360 0x82d56858

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(40, 49, -1), ) // FUNCTION: SHH 0x10a12430 // FUNCTION: SHH360 0x82d568f0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(50, 50, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("KnifeKillHold"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a12450 // FUNCTION: SHH360 0x82d568f8

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(51, 129, -1), ) // FUNCTION: SHH 0x10a12540 // FUNCTION: SHH360 0x82d56990
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(130, 130, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("KnifeKillFinish"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a12560 // FUNCTION: SHH360 0x82d56998

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(131, 175, -1), ) // FUNCTION: SHH 0x10a12650 // FUNCTION: SHH360 0x82d56a30
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(176, 176, 0),
		c.ClearImmunity(0);
		c.Damage(999.0f, 0);) SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Knife_Finish, char_script_Needler, TFrameRangeCondition condition(177, -1, -1), ) // FUNCTION: SHH 0x10a12670 // FUNCTION: SHH 0x10a126b0 // FUNCTION: SHH360 0x82d56a38 // FUNCTION: SHH360 0x82d56a80
SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Knife_Finish, char_script_Needler) // FUNCTION: SHH 0x10a126d0 // FUNCTION: SHH360 0x82d56a88
SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Knife_Finish) // FUNCTION: SHH360 0x82d5f0b8



short sq_idx_GR_NDL_Pipe_Finish;
SCRIPT_SEQUENCE(seq_GR_NDL_Pipe_Finish, char_script_Needler, "GR_NDL_Pipe_Finish", sq_idx_GR_NDL_Pipe_Finish) // FUNCTION: SHH 0x10a12700 // FUNCTION: SHH360 0x82d5f108

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Pipe_Finish) // FUNCTION: SHH 0x10a12750 // FUNCTION: SHH360 0x82d5c048
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALXNDL_Pipe_Finish";
SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Pipe_Finish) // FUNCTION: SHH 0x10a12790 // FUNCTION: SHH360 0x82d5c080
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a12a40 // FUNCTION: SHH360 0x82d56a90
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f); c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a12a60 // FUNCTION: SHH360 0x82d56a98




	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a12ae0 // FUNCTION: SHH360 0x82d56b18


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(0, 78, -1), ) // FUNCTION: SHH 0x10a12b10 // FUNCTION: SHH360 0x82d56b30
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(79, 79, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("PipeKillStart"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a12b30 // FUNCTION: SHH360 0x82d56b38

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(80, 140, -1), ) // FUNCTION: SHH 0x10a12c20 // FUNCTION: SHH360 0x82d56bd0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(141, 141, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("PipeKillFinish"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a12c40 // FUNCTION: SHH360 0x82d56bd8

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(142, 150, -1), ) // FUNCTION: SHH 0x10a12d30 // FUNCTION: SHH360 0x82d56c70
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(151, 151, 0),
		c.ClearImmunity(0);
		c.Damage(999.0f, 0);) SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Pipe_Finish, char_script_Needler, TFrameRangeCondition condition(152, -1, -1), ) // FUNCTION: SHH 0x10a12d50 // FUNCTION: SHH 0x10a12d90 // FUNCTION: SHH360 0x82d56c78 // FUNCTION: SHH360 0x82d56cc0
SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Pipe_Finish, char_script_Needler) // FUNCTION: SHH 0x10a12db0 // FUNCTION: SHH360 0x82d56cc8
SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Pipe_Finish) // FUNCTION: SHH360 0x82d5f170




short sq_idx_GR_NDL_Axe_Finish;
SCRIPT_SEQUENCE(seq_GR_NDL_Axe_Finish, char_script_Needler, "GR_NDL_Axe_Finish", sq_idx_GR_NDL_Axe_Finish) // FUNCTION: SHH 0x10a12de0 // FUNCTION: SHH360 0x82d5f1c0

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Axe_Finish) // FUNCTION: SHH 0x10a12e30 // FUNCTION: SHH360 0x82d5c300
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALXNDL_Axe_Finish";
SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Axe_Finish) // FUNCTION: SHH 0x10a12e70 // FUNCTION: SHH360 0x82d5c338
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a13120 // FUNCTION: SHH360 0x82d56cd0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f); c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a13140 // FUNCTION: SHH360 0x82d56cd8




	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10a131c0 // FUNCTION: SHH360 0x82d56d58


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(0, 79, -1), ) // FUNCTION: SHH 0x10a131f0 // FUNCTION: SHH360 0x82d56d70
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(80, 80, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("AxeKillStart"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a13210 // FUNCTION: SHH360 0x82d56d78

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(81, 124, -1), ) // FUNCTION: SHH 0x10a13300 // FUNCTION: SHH360 0x82d56e10
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(125, 125, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0xf000, TIDStringLiteral("AxeKillFinish"), TIDStringLiteral("bind_spine2"));) // FUNCTION: SHH 0x10a13320 // FUNCTION: SHH360 0x82d56e18

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(126, 157, -1), ) // FUNCTION: SHH 0x10a13410 // FUNCTION: SHH360 0x82d56eb0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(158, 158, 0),
		c.ClearImmunity(0);
		c.Damage(999.0f, 0);) SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Axe_Finish, char_script_Needler, TFrameRangeCondition condition(159, -1, -1), ) // FUNCTION: SHH 0x10a13430 // FUNCTION: SHH 0x10a13470 // FUNCTION: SHH360 0x82d56eb8 // FUNCTION: SHH360 0x82d56f00
SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Axe_Finish, char_script_Needler) // FUNCTION: SHH 0x10a13490 // FUNCTION: SHH360 0x82d56f08
SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Axe_Finish) // FUNCTION: SHH360 0x82d5f228





short sq_idx_NDL_Stunned_Loop;
SCRIPT_SEQUENCE(seq_NDL_Stunned_Loop, char_script_Needler, "NDL_Stunned_Loop", sq_idx_NDL_Stunned_Loop) // FUNCTION: SHH 0x10a134c0 // FUNCTION: SHH360 0x82d5f278

SCRIPT_SEQUENCE_INIT(seq_NDL_Stunned_Loop) // FUNCTION: SHH 0x10a13510 // FUNCTION: SHH360 0x82d5c5b8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NDL_Stunned_Idle";
	m_speed = 0.4f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Stunned_Loop) // FUNCTION: SHH 0x10a13570 // FUNCTION: SHH360 0x82d5c608
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Loop, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a13630 // FUNCTION: SHH360 0x82d56f10
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.bNDLSwitchBetwStunSeqs) { c.iTimeSpentInSeq = 0; } c.iNDLRandAltStunSeqMult = c.giRandom(2, 6); c.tNDLAltStunSeqTimer = c.iNDLRandAltStunSeqMult * 30; c.bNDLSwitchBetwStunSeqs = true;) // FUNCTION: SHH 0x10a13650 // FUNCTION: SHH360 0x82d56f18









	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bNDLSwitchBetwStunSeqs = false;) // FUNCTION: SHH 0x10a136c0 // FUNCTION: SHH360 0x82d56f80

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Loop, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a136e0 // FUNCTION: SHH360 0x82d56f90
SCRIPT_SEQUENCE_TICK(seq_NDL_Stunned_Loop, char_script_Needler) // FUNCTION: SHH 0x10a13700 // FUNCTION: SHH360 0x82d56f98
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1; if (c.iTimeSpentInSeq > 200) { c.Stun_Change(50.0f); c.BlendFromCommittedState(-1, 30); } if ((c.tNDLAltStunSeqTimer <= 0)) { c.Blend(sq_idx_NDL_Stunned_Fidget, 0, 10, false); } else { c.tNDLAltStunSeqTimer--; }










SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Stunned_Loop) // FUNCTION: SHH360 0x82d5f2e0



short sq_idx_NDL_Stunned_Fidget;
SCRIPT_SEQUENCE(seq_NDL_Stunned_Fidget, char_script_Needler, "NDL_Stunned_Fidget", sq_idx_NDL_Stunned_Fidget) // FUNCTION: SHH 0x10a137b0 // FUNCTION: SHH360 0x82d5f330

SCRIPT_SEQUENCE_INIT(seq_NDL_Stunned_Fidget) // FUNCTION: SHH 0x10a13800 // FUNCTION: SHH360 0x82d5c6e0
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ndl_stun_state";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Stunned_Fidget) // FUNCTION: SHH 0x10a13850 // FUNCTION: SHH360 0x82d5c720
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Fidget, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a13910 // FUNCTION: SHH360 0x82d57048
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Fidget, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bNDLSwitchBetwStunSeqs = true;) // FUNCTION: SHH 0x10a13930 // FUNCTION: SHH360 0x82d57050
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Fidget, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_Stunned_Loop, 0, 30, false);) // FUNCTION: SHH 0x10a13950 // FUNCTION: SHH360 0x82d57060







	SCRIPT_SEQUENCE_EVENT(seq_NDL_Stunned_Fidget, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a13980 // FUNCTION: SHH360 0x82d57080
SCRIPT_SEQUENCE_TICK(seq_NDL_Stunned_Fidget, char_script_Needler) // FUNCTION: SHH 0x10a139a0 // FUNCTION: SHH360 0x82d57088
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1;







SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Stunned_Fidget) // FUNCTION: SHH360 0x82d5f398



short sq_idx_NDL_OnBack_Loop;
SCRIPT_SEQUENCE(seq_NDL_OnBack_Loop, char_script_Needler, "NDL_OnBack_Loop", sq_idx_NDL_OnBack_Loop) // FUNCTION: SHH 0x10a139e0 // FUNCTION: SHH360 0x82d5f3e8

SCRIPT_SEQUENCE_INIT(seq_NDL_OnBack_Loop) // FUNCTION: SHH 0x10a13a30 // FUNCTION: SHH360 0x82d5c7f8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "R_NDL_OnBack_Loop";
	m_speed = 0.3f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnBack_Loop) // FUNCTION: SHH 0x10a13a90 // FUNCTION: SHH360 0x82d5c848
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_Loop, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a13b50 // FUNCTION: SHH360 0x82d570c0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a13b70 // FUNCTION: SHH360 0x82d570c8



	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a13bb0 // FUNCTION: SHH360 0x82d57118



	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_Loop, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a13be0 // FUNCTION: SHH360 0x82d57130
SCRIPT_SEQUENCE_TICK(seq_NDL_OnBack_Loop, char_script_Needler) // FUNCTION: SHH 0x10a13c00 // FUNCTION: SHH360 0x82d57138
	c.tTicksSpentInSeq++; float rNDLHealth = c.Health_GetPoints(); if (rNDLHealth > 0.0f) { if ((c.tTicksSpentInSeq > 240)) { c.Blend(sq_idx_NDL_OnBack_GetUp, 0, 10, false); } } else { c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); }











SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnBack_Loop) // FUNCTION: SHH360 0x82d5f450



short sq_idx_NDL_OnBack_React;
SCRIPT_SEQUENCE(seq_NDL_OnBack_React, char_script_Needler, "NDL_OnBack_React", sq_idx_NDL_OnBack_React) // FUNCTION: SHH 0x10a13cb0 // FUNCTION: SHH360 0x82d5f4a0

SCRIPT_SEQUENCE_INIT(seq_NDL_OnBack_React) // FUNCTION: SHH 0x10a13d00 // FUNCTION: SHH360 0x82d5c920
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "R_NDL_OnBack_Loop";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnBack_React) // FUNCTION: SHH 0x10a13d60 // FUNCTION: SHH360 0x82d5c970
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_React, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a13e40 // FUNCTION: SHH360 0x82d571e8
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a13e60 // FUNCTION: SHH360 0x82d571f0
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnBack_GetUp, 0, 10, false);) // FUNCTION: SHH360 0x82d57240
#else
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnBack_GetUp_Fast, 0, 10, false);) // FUNCTION: SHH 0x10a13ea0
#endif

	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a13ed0 // FUNCTION: SHH360 0x82d57260


	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_React, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a13f00 // FUNCTION: SHH360 0x82d57278
SCRIPT_SEQUENCE_TICK(seq_NDL_OnBack_React, char_script_Needler) // FUNCTION: SHH 0x10a13f20 // FUNCTION: SHH360 0x82d57280
	c.tTicksSpentInSeq++;


SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnBack_React) // FUNCTION: SHH360 0x82d5f508



short sq_idx_NDL_OnBack_GetUp;
SCRIPT_SEQUENCE(seq_NDL_OnBack_GetUp, char_script_Needler, "NDL_OnBack_GetUp", sq_idx_NDL_OnBack_GetUp) // FUNCTION: SHH 0x10a14280 // FUNCTION: SHH360 0x82d5f558

SCRIPT_SEQUENCE_INIT(seq_NDL_OnBack_GetUp) // FUNCTION: SHH 0x10a142d0 // FUNCTION: SHH360 0x82d5ca60
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "R_NDL_OnBack_GetUp";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnBack_GetUp) // FUNCTION: SHH 0x10a14310 // FUNCTION: SHH360 0x82d5ca98
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a14470 // FUNCTION: SHH360 0x82d572c0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a14490 // FUNCTION: SHH360 0x82d572c8


	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a144c0 // FUNCTION: SHH360 0x82d572f8


	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp, char_script_Needler, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10a144f0 // FUNCTION: SHH360 0x82d57308
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp, char_script_Needler, TFrameRangeCondition condition(24, 24, 0), c.SetSqCat(14, false);) // FUNCTION: SHH 0x10a14510 // FUNCTION: SHH360 0x82d57310

	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp, char_script_Needler, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10a14540 // FUNCTION: SHH360 0x82d57320
SCRIPT_SEQUENCE_TICK(seq_NDL_OnBack_GetUp, char_script_Needler) // FUNCTION: SHH 0x10a14560 // FUNCTION: SHH360 0x82d57328


SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnBack_GetUp) // FUNCTION: SHH360 0x82d5f5c0



short sq_idx_NDL_OnFront_Loop;
SCRIPT_SEQUENCE(seq_NDL_OnFront_Loop, char_script_Needler, "NDL_OnFront_Loop", sq_idx_NDL_OnFront_Loop) // FUNCTION: SHH 0x10a14590 // FUNCTION: SHH360 0x82d5f610


SCRIPT_SEQUENCE_INIT(seq_NDL_OnFront_Loop) // FUNCTION: SHH 0x10a145e0 // FUNCTION: SHH360 0x82d5cbf0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "R_NDL_OnFront_Loop";
	m_speed = 0.3f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnFront_Loop) // FUNCTION: SHH 0x10a14640 // FUNCTION: SHH360 0x82d5cc40
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_Loop, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a14700 // FUNCTION: SHH360 0x82d57330
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a14720 // FUNCTION: SHH360 0x82d57338



	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_Loop, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a14760 // FUNCTION: SHH360 0x82d57388



	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_Loop, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a14790 // FUNCTION: SHH360 0x82d573a0
SCRIPT_SEQUENCE_TICK(seq_NDL_OnFront_Loop, char_script_Needler) // FUNCTION: SHH 0x10a147b0 // FUNCTION: SHH360 0x82d573a8
	c.tTicksSpentInSeq++; float rNDLHealth = c.Health_GetPoints(); if (rNDLHealth > 0.0f) { if ((c.tTicksSpentInSeq > 240)) { c.Blend(sq_idx_NDL_OnFront_GetUp, 0, 10, false); } } else { c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.Anim_SetSpeed(1.0f, 0); }










SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnFront_Loop) // FUNCTION: SHH360 0x82d5f678



short sq_idx_NDL_OnFront_React;
SCRIPT_SEQUENCE(seq_NDL_OnFront_React, char_script_Needler, "NDL_OnFront_React", sq_idx_NDL_OnFront_React) // FUNCTION: SHH 0x10a14870 // FUNCTION: SHH360 0x82d5f6c8

SCRIPT_SEQUENCE_INIT(seq_NDL_OnFront_React) // FUNCTION: SHH 0x10a148c0 // FUNCTION: SHH360 0x82d5cd18
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "R_NDL_OnFront_Loop";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnFront_React) // FUNCTION: SHH 0x10a14920 // FUNCTION: SHH360 0x82d5cd68
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_React, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a14a00 // FUNCTION: SHH360 0x82d57470
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false); c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a14a20 // FUNCTION: SHH360 0x82d57478



	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_NDL_OnFront_GetUp, 0, 10, false);) // FUNCTION: SHH 0x10a14a60 // FUNCTION: SHH360 0x82d574c8


	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_React, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x10a14a90 // FUNCTION: SHH360 0x82d574e8


	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_React, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a14ac0 // FUNCTION: SHH360 0x82d57500
SCRIPT_SEQUENCE_TICK(seq_NDL_OnFront_React, char_script_Needler) // FUNCTION: SHH 0x10a14ae0 // FUNCTION: SHH360 0x82d57508
	c.tTicksSpentInSeq++;

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnFront_React) // FUNCTION: SHH360 0x82d5f730



short sq_idx_NDL_OnFront_GetUp;
SCRIPT_SEQUENCE(seq_NDL_OnFront_GetUp, char_script_Needler, "NDL_OnFront_GetUp", sq_idx_NDL_OnFront_GetUp) // FUNCTION: SHH 0x10a14e40 // FUNCTION: SHH360 0x82d5f780

SCRIPT_SEQUENCE_INIT(seq_NDL_OnFront_GetUp) // FUNCTION: SHH 0x10a14e90 // FUNCTION: SHH360 0x82d5ce58
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "R_NDL_OnFront_GetUp";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnFront_GetUp) // FUNCTION: SHH 0x10a14ed0 // FUNCTION: SHH360 0x82d5ce90
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a15030 // FUNCTION: SHH360 0x82d57548
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a15050 // FUNCTION: SHH360 0x82d57550


	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a15080 // FUNCTION: SHH360 0x82d57580



	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp, char_script_Needler, TFrameRangeCondition condition(0, 26, -1), ) // FUNCTION: SHH 0x10a150b0 // FUNCTION: SHH360 0x82d57590
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp, char_script_Needler, TFrameRangeCondition condition(27, 27, 0), c.SetSqCat(17, false);) // FUNCTION: SHH 0x10a150d0 // FUNCTION: SHH360 0x82d57598

	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp, char_script_Needler, TFrameRangeCondition condition(28, -1, -1), ) // FUNCTION: SHH 0x10a15100 // FUNCTION: SHH360 0x82d575a8
SCRIPT_SEQUENCE_TICK(seq_NDL_OnFront_GetUp, char_script_Needler) // FUNCTION: SHH 0x10a15120 // FUNCTION: SHH360 0x82d575b0

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnFront_GetUp) // FUNCTION: SHH360 0x82d5f7e8



short sq_idx_NDL_Death;
SCRIPT_SEQUENCE(seq_NDL_Death, char_script_Needler, "NDL_Death", sq_idx_NDL_Death) // FUNCTION: SHH 0x10a15150 // FUNCTION: SHH360 0x82d5f838

SCRIPT_SEQUENCE_INIT(seq_NDL_Death) // FUNCTION: SHH 0x10a151a0 // FUNCTION: SHH360 0x82d5cfe8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Death";

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Death) // FUNCTION: SHH 0x10a151d0 // FUNCTION: SHH360 0x82d5d010

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Death, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a152f0 // FUNCTION: SHH360 0x82d575b8
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Death, char_script_Needler, TFrameRangeCondition condition(0, 9, -1), ) // FUNCTION: SHH 0x10a15310 // FUNCTION: SHH360 0x82d575c0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Death, char_script_Needler, TFrameRangeCondition condition(10, 10, 0), c.FX_SpawnTransient(c.fxNDLBodyImpact, TIDStringLiteral("IDS_FX_NEEDLER_BODYFALL")); c.FX_AttachBone(c.fxNDLBodyImpact, TIDStringLiteral("bind_spine2"), false, 0); c.FX_SendEvent(c.fxNDLBodyImpact, PEM_TRIGGER);) // FUNCTION: SHH 0x10a15330 // FUNCTION: SHH360 0x82d575c8

	SCRIPT_SEQUENCE_EVENT(seq_NDL_Death, char_script_Needler, TFrameRangeCondition condition(11, -1, -1), ) // FUNCTION: SHH 0x10a15410 // FUNCTION: SHH360 0x82d57668
SCRIPT_SEQUENCE_TICK(seq_NDL_Death, char_script_Needler) // FUNCTION: SHH 0x10a15430 // FUNCTION: SHH360 0x82d57670

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Death) // FUNCTION: SHH360 0x82d5f8a0



short sq_idx_NDL_Elev_Release;
SCRIPT_SEQUENCE(seq_NDL_Elev_Release, char_script_Needler, "NDL_Elev_Release", sq_idx_NDL_Elev_Release) // FUNCTION: SHH 0x10a15460 // FUNCTION: SHH360 0x82d5f8f0

SCRIPT_SEQUENCE_INIT(seq_NDL_Elev_Release) // FUNCTION: SHH 0x10a154b0 // FUNCTION: SHH360 0x82d5d138
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Elevator_D_Release";

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Elev_Release) // FUNCTION: SHH 0x10a154f0 // FUNCTION: SHH360 0x82d5d170
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Release, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a155b0 // FUNCTION: SHH360 0x82d57678
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Release, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);

		c.AI_Enable(false);) // FUNCTION: SHH 0x10a155d0 // FUNCTION: SHH360 0x82d57680
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Release, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),

		c.ClearImmunity(0);

		c.bIsUsingElevatorNav = false; c.SwitchState(12, true);) // FUNCTION: SHH 0x10a15610 // FUNCTION: SHH360 0x82d576d8
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Elev_Release, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a15650 // FUNCTION: SHH360 0x82d57730
SCRIPT_SEQUENCE_TICK(seq_NDL_Elev_Release, char_script_Needler) // FUNCTION: SHH 0x10a15670 // FUNCTION: SHH360 0x82d57738


SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Elev_Release) // FUNCTION: SHH360 0x82d5f958



short sq_idx_NDL_Ceil_Release;
SCRIPT_SEQUENCE(seq_NDL_Ceil_Release, char_script_Needler, "NDL_Ceil_Release", sq_idx_NDL_Ceil_Release) // FUNCTION: SHH 0x10a156a0 // FUNCTION: SHH360 0x82d5f9a8

SCRIPT_SEQUENCE_INIT(seq_NDL_Ceil_Release) // FUNCTION: SHH 0x10a156f0 // FUNCTION: SHH360 0x82d5d248
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NDL_Ceil_Idle";


SCRIPT_SEQUENCE_EVENTS(seq_NDL_Ceil_Release) // FUNCTION: SHH 0x10a15750 // FUNCTION: SHH360 0x82d5d298
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Release, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a157f0 // FUNCTION: SHH360 0x82d57740
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Release, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.SetStickToGround(false);
		c.EnableNormalGravity(true);


		c.bInvertedGravityDebug = false;) // FUNCTION: SHH 0x10a15810 // FUNCTION: SHH360 0x82d57748
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Release, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a15850 // FUNCTION: SHH360 0x82d57790
SCRIPT_SEQUENCE_TICK(seq_NDL_Ceil_Release, char_script_Needler) // FUNCTION: SHH 0x10a15870 // FUNCTION: SHH360 0x82d57798
	if (c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = true; } else { c.bAllowCeilingBoundToggle = false; c.CurSequence_SetCategory(_sqcat_ceiling, false, -1); c.SwitchState(12, true); }








SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Ceil_Release) // FUNCTION: SHH360 0x82d5fa10



short sq_idx_NDL_Ceil_Death_Release;
SCRIPT_SEQUENCE(seq_NDL_Ceil_Death_Release, char_script_Needler, "NDL_Ceil_Death_Release", sq_idx_NDL_Ceil_Death_Release) // FUNCTION: SHH 0x10a158e0 // FUNCTION: SHH360 0x82d5fa60

SCRIPT_SEQUENCE_INIT(seq_NDL_Ceil_Death_Release) // FUNCTION: SHH 0x10a15930 // FUNCTION: SHH360 0x82d5d358
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ndl_ceil_d_release";


SCRIPT_SEQUENCE_EVENTS(seq_NDL_Ceil_Death_Release) // FUNCTION: SHH 0x10a15990 // FUNCTION: SHH360 0x82d5d3a8
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Release, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a15a30 // FUNCTION: SHH360 0x82d57828
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Release, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.SetStickToGround(false);
		c.EnableNormalGravity(true);


		c.bInvertedGravityDebug = false;) // FUNCTION: SHH 0x10a15a50 // FUNCTION: SHH360 0x82d57830
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Release, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a15a90 // FUNCTION: SHH360 0x82d57878
SCRIPT_SEQUENCE_TICK(seq_NDL_Ceil_Death_Release, char_script_Needler) // FUNCTION: SHH 0x10a15ab0 // FUNCTION: SHH360 0x82d57880
	if (c.bCylinderIsInverted) { c.bAllowCeilingBoundToggle = true; } else { c.bAllowCeilingBoundToggle = false; c.CurSequence_SetCategory(_sqcat_ceiling, false, -1); c.SwitchState(12, true); }








SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Ceil_Death_Release) // FUNCTION: SHH360 0x82d5fac8



short sq_idx_NDL_Ceil_Death_Fall;
SCRIPT_SEQUENCE(seq_NDL_Ceil_Death_Fall, char_script_Needler, "NDL_Ceil_Death_Fall", sq_idx_NDL_Ceil_Death_Fall) // FUNCTION: SHH 0x10a15b20 // FUNCTION: SHH360 0x82d5fb18

SCRIPT_SEQUENCE_INIT(seq_NDL_Ceil_Death_Fall) // FUNCTION: SHH 0x10a15b70 // FUNCTION: SHH360 0x82d5d468
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_falling);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ndl_ceil_d_fall";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Ceil_Death_Fall) // FUNCTION: SHH 0x10a15bd0 // FUNCTION: SHH360 0x82d5d4b8
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Fall, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a15cb0 // FUNCTION: SHH360 0x82d57910
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Fall, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Coll_EnableAllDefensive(false);) // FUNCTION: SHH 0x10a15cd0 // FUNCTION: SHH360 0x82d57918



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Fall, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableAllDefensive(true);) // FUNCTION: SHH 0x10a15cf0 // FUNCTION: SHH360 0x82d57928


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Fall, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a15d10 // FUNCTION: SHH360 0x82d57938



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Fall, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a15d40 // FUNCTION: SHH360 0x82d57948
SCRIPT_SEQUENCE_TICK(seq_NDL_Ceil_Death_Fall, char_script_Needler) // FUNCTION: SHH 0x10a15d60 // FUNCTION: SHH360 0x82d57950

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Ceil_Death_Fall) // FUNCTION: SHH360 0x82d5fb80



short sq_idx_NDL_Ceil_Death_Land;
SCRIPT_SEQUENCE(seq_NDL_Ceil_Death_Land, char_script_Needler, "NDL_Ceil_Death_Land", sq_idx_NDL_Ceil_Death_Land) // FUNCTION: SHH 0x10a15d90 // FUNCTION: SHH360 0x82d5fbd0

SCRIPT_SEQUENCE_INIT(seq_NDL_Ceil_Death_Land) // FUNCTION: SHH 0x10a15de0 // FUNCTION: SHH360 0x82d5d5a8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ndl_ceil_d_land";

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Ceil_Death_Land) // FUNCTION: SHH 0x10a15e20 // FUNCTION: SHH360 0x82d5d5e0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Land, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a15ec0 // FUNCTION: SHH360 0x82d57958
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Land, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Damage(1000.0f, 0);) // FUNCTION: SHH 0x10a15ee0 // FUNCTION: SHH360 0x82d57960


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Ceil_Death_Land, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a15f10 // FUNCTION: SHH360 0x82d57978
SCRIPT_SEQUENCE_TICK(seq_NDL_Ceil_Death_Land, char_script_Needler) // FUNCTION: SHH 0x10a15f30 // FUNCTION: SHH360 0x82d57980

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Ceil_Death_Land) // FUNCTION: SHH360 0x82d5fc38










short sq_idx_Needler_Fall;
SCRIPT_SEQUENCE(seq_Needler_Fall, char_script_Needler, "Needler_Fall", sq_idx_Needler_Fall) // FUNCTION: SHH 0x10a15f60 // FUNCTION: SHH360 0x82d5fc88

SCRIPT_SEQUENCE_INIT(seq_Needler_Fall) // FUNCTION: SHH 0x10a15fb0 // FUNCTION: SHH360 0x82d5d6a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_falling);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Drop_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_Needler_Fall) // FUNCTION: SHH 0x10a16000 // FUNCTION: SHH360 0x82d5d6e0
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Fall, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a160e0 // FUNCTION: SHH360 0x82d57988
	SCRIPT_SEQUENCE_EVENT(seq_Needler_Fall, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.m_leftBladeBoundHandle); c.RemoveBoundFromWorld(c.m_rightBladeBoundHandle); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftBlade, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightBlade, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftFoot, 1.4f, 1.4f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftBlade, 1.4f, 1.4f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightFoot, 1.4f, 1.4f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightBlade, 1.4f, 1.4f); if (c.Target_DistanceWithin(200.0f, -1)) { c.Phys_AddVeloc(0.0f, 0.0f, 150.0f); }) // FUNCTION: SHH 0x10a16100 // FUNCTION: SHH360 0x82d57990







	SCRIPT_SEQUENCE_EVENT(seq_Needler_Fall, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.FX_SpawnTransient(c.fxNDLSurfaceImpact, TIDStringLiteral("IDS_FX_NEEDLER_IMPACT_FLOOR")); c.FX_AttachBone(c.fxNDLSurfaceImpact, TIDStringLiteral("bind_rightBlade_end"), false, 0); c.FX_SendEvent(c.fxNDLSurfaceImpact, PEM_TRIGGER); c.AddBoundToWorld(c.m_leftBladeBoundHandle); c.AddBoundToWorld(c.m_rightBladeBoundHandle); c.Coll_CapsuleScaleResetAll(); c.bAllowCeilingBoundToggle = false; c.AddBoundToWorld(c.m_onGroundBoundHandle); c.RemoveBoundFromWorld(c.m_onFallingBoundHandle);) // FUNCTION: SHH 0x10a16260 // FUNCTION: SHH360 0x82d57ab0










	SCRIPT_SEQUENCE_EVENT(seq_Needler_Fall, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a163a0 // FUNCTION: SHH360 0x82d57b90


	SCRIPT_SEQUENCE_EVENT(seq_Needler_Fall, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a163d0 // FUNCTION: SHH360 0x82d57ba0
SCRIPT_SEQUENCE_TICK(seq_Needler_Fall, char_script_Needler) // FUNCTION: SHH 0x10a163f0 // FUNCTION: SHH360 0x82d57ba8
	if (c.bCylinderIsInverted)
	{
		c.bAllowCeilingBoundToggle = true;
	}
	else
	{
		c.bAllowCeilingBoundToggle = false;
		if (c.rNDLDistanceToGround >= 30.0f)
		{
			c.RemoveBoundFromWorld(c.m_onGroundBoundHandle);
			c.AddBoundToWorld(c.m_onFallingBoundHandle);
		}
	}

SCRIPT_SEQUENCE_INSTANCE(seq_Needler_Fall) // FUNCTION: SHH360 0x82d5fcf0



short sq_idx_NDL_Fall_OnBack;
SCRIPT_SEQUENCE(seq_NDL_Fall_OnBack, char_script_Needler, "NDL_Fall_OnBack", sq_idx_NDL_Fall_OnBack) // FUNCTION: SHH 0x10a16480 // FUNCTION: SHH360 0x82d5fd40

SCRIPT_SEQUENCE_INIT(seq_NDL_Fall_OnBack) // FUNCTION: SHH 0x10a164d0 // FUNCTION: SHH360 0x82d5d7d0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_falling);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Elevator_D_Fall";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_Fall_OnBack) // FUNCTION: SHH 0x10a16530 // FUNCTION: SHH360 0x82d5d820
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Fall_OnBack, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a16610 // FUNCTION: SHH360 0x82d57c30
	SCRIPT_SEQUENCE_EVENT(seq_NDL_Fall_OnBack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Coll_EnableAllDefensive(false);) // FUNCTION: SHH 0x10a16630 // FUNCTION: SHH360 0x82d57c38



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Fall_OnBack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableAllDefensive(true);) // FUNCTION: SHH 0x10a16650 // FUNCTION: SHH360 0x82d57c48


	SCRIPT_SEQUENCE_EVENT(seq_NDL_Fall_OnBack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a16670 // FUNCTION: SHH360 0x82d57c58



	SCRIPT_SEQUENCE_EVENT(seq_NDL_Fall_OnBack, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a166a0 // FUNCTION: SHH360 0x82d57c68
SCRIPT_SEQUENCE_TICK(seq_NDL_Fall_OnBack, char_script_Needler) // FUNCTION: SHH 0x10a166c0 // FUNCTION: SHH360 0x82d57c70

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_Fall_OnBack) // FUNCTION: SHH360 0x82d5fda8



short sq_idx_NDL_FallLand;
SCRIPT_SEQUENCE(seq_NDL_FallLand, char_script_Needler, "NDL_FallLand", sq_idx_NDL_FallLand) // FUNCTION: SHH 0x10a166f0 // FUNCTION: SHH360 0x82d5fdf8

SCRIPT_SEQUENCE_INIT(seq_NDL_FallLand) // FUNCTION: SHH 0x10a16740 // FUNCTION: SHH360 0x82d5d910
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_land_onground";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_NDL_FallLand) // FUNCTION: SHH 0x10a16780 // FUNCTION: SHH360 0x82d5d938
	SCRIPT_SEQUENCE_EVENT(seq_NDL_FallLand, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a16820 // FUNCTION: SHH360 0x82d57c78
	SCRIPT_SEQUENCE_EVENT(seq_NDL_FallLand, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a16840 // FUNCTION: SHH360 0x82d57c80



	SCRIPT_SEQUENCE_EVENT(seq_NDL_FallLand, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a16870 // FUNCTION: SHH360 0x82d57c90
SCRIPT_SEQUENCE_TICK(seq_NDL_FallLand, char_script_Needler) // FUNCTION: SHH 0x10a16890 // FUNCTION: SHH360 0x82d57c98

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_FallLand) // FUNCTION: SHH360 0x82d5fe60



short sq_idx_NDL_FallLand_OnBack;
SCRIPT_SEQUENCE(seq_NDL_FallLand_OnBack, char_script_Needler, "NDL_FallLand_OnBack", sq_idx_NDL_FallLand_OnBack) // FUNCTION: SHH 0x10a168c0 // FUNCTION: SHH360 0x82d5feb0

SCRIPT_SEQUENCE_INIT(seq_NDL_FallLand_OnBack) // FUNCTION: SHH 0x10a16910 // FUNCTION: SHH360 0x82d5d9f8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NDL_Elevator_D_Land";

SCRIPT_SEQUENCE_EVENTS(seq_NDL_FallLand_OnBack) // FUNCTION: SHH 0x10a16950 // FUNCTION: SHH360 0x82d5da30
	SCRIPT_SEQUENCE_EVENT(seq_NDL_FallLand_OnBack, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a169f0 // FUNCTION: SHH360 0x82d57ca0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_FallLand_OnBack, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Damage(1000.0f, 0);) // FUNCTION: SHH 0x10a16a10 // FUNCTION: SHH360 0x82d57ca8


	SCRIPT_SEQUENCE_EVENT(seq_NDL_FallLand_OnBack, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a16a40 // FUNCTION: SHH360 0x82d57cc0
SCRIPT_SEQUENCE_TICK(seq_NDL_FallLand_OnBack, char_script_Needler) // FUNCTION: SHH 0x10a16a60 // FUNCTION: SHH360 0x82d57cc8

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_FallLand_OnBack) // FUNCTION: SHH360 0x82d5ff18



short sq_idx_Saw_HeavyEnder_NeedlerL_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler, "Saw_HeavyEnder_NeedlerL_GR", sq_idx_Saw_HeavyEnder_NeedlerL_GR) // FUNCTION: SHH 0x10a16a90 // FUNCTION: SHH360 0x82d5ff68

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_NeedlerL_GR) // FUNCTION: SHH 0x10a16ae0 // FUNCTION: SHH360 0x82d5daf0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_ndl_r_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_NeedlerL_GR) // FUNCTION: SHH 0x10a16b30 // FUNCTION: SHH360 0x82d5db30
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a16c10 // FUNCTION: SHH360 0x82d57cd0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine2")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine2")); } c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a16c30 // FUNCTION: SHH360 0x82d57cd8









	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine2")); c.ClearImmunity(0); c.Damage(999.0f, 0);) // FUNCTION: SHH 0x10a16e10 // FUNCTION: SHH360 0x82d57e18




	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a16f20 // FUNCTION: SHH360 0x82d57ec8


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a16f50 // FUNCTION: SHH360 0x82d57ed8
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_NeedlerL_GR, char_script_Needler) // FUNCTION: SHH 0x10a16f70 // FUNCTION: SHH360 0x82d57ee0

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_NeedlerL_GR) // FUNCTION: SHH360 0x82d5ffd0



short sq_idx_Saw_HeavyEnder_NeedlerR_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler, "Saw_HeavyEnder_NeedlerR_GR", sq_idx_Saw_HeavyEnder_NeedlerR_GR) // FUNCTION: SHH 0x10a16fa0 // FUNCTION: SHH360 0x82d60020

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_NeedlerR_GR) // FUNCTION: SHH 0x10a16ff0 // FUNCTION: SHH360 0x82d5dc20
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_ndl_l_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_NeedlerR_GR) // FUNCTION: SHH 0x10a17040 // FUNCTION: SHH360 0x82d5dc60
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a17120 // FUNCTION: SHH360 0x82d57ee8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine2")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine2")); } c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a17140 // FUNCTION: SHH360 0x82d57ef0









	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine2")); c.ClearImmunity(0); c.Damage(999.0f, 0);) // FUNCTION: SHH 0x10a17320 // FUNCTION: SHH360 0x82d58030




	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a17430 // FUNCTION: SHH360 0x82d580e0


	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a17460 // FUNCTION: SHH360 0x82d580f0
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_NeedlerR_GR, char_script_Needler) // FUNCTION: SHH 0x10a17480 // FUNCTION: SHH360 0x82d580f8

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_NeedlerR_GR) // FUNCTION: SHH360 0x82d60088
#ifndef _XBOX
short sq_idx_NDL_OnBack_GetUp_Fast;
SCRIPT_SEQUENCE(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, "NDL_OnBack_GetUp_Fast", sq_idx_NDL_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10a13f60

SCRIPT_SEQUENCE_INIT(seq_NDL_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10a13fb0
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "R_NDL_OnBack_GetUp";
	m_speed = 2.0f;
SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10a13ff0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a14150
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a14170
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a141a0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10a141d0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, TFrameRangeCondition condition(24, 24, 0), c.Anim_SetSpeed(1.0f, 0); c.SetSqCat(14, false);) // FUNCTION: SHH 0x10a141f0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnBack_GetUp_Fast, char_script_Needler, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10a14230
SCRIPT_SEQUENCE_TICK(seq_NDL_OnBack_GetUp_Fast, char_script_Needler) // FUNCTION: SHH 0x10a14250

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnBack_GetUp_Fast)

short sq_idx_NDL_OnFront_GetUp_Fast;
SCRIPT_SEQUENCE(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, "NDL_OnFront_GetUp_Fast", sq_idx_NDL_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10a14b20

SCRIPT_SEQUENCE_INIT(seq_NDL_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10a14b70
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_animName = "R_NDL_OnFront_GetUp";
	m_speed = 2.0f;
SCRIPT_SEQUENCE_EVENTS(seq_NDL_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10a14bb0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, TDummyCondition condition, ) // FUNCTION: SHH 0x10a14d10
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0;) // FUNCTION: SHH 0x10a14d30
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a14d60
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, TFrameRangeCondition condition(0, 26, -1), ) // FUNCTION: SHH 0x10a14d90
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, TFrameRangeCondition condition(27, 27, 0), c.Anim_SetSpeed(1.0f, 0); c.SetSqCat(17, false);) // FUNCTION: SHH 0x10a14db0
	SCRIPT_SEQUENCE_EVENT(seq_NDL_OnFront_GetUp_Fast, char_script_Needler, TFrameRangeCondition condition(28, -1, -1), ) // FUNCTION: SHH 0x10a14df0
SCRIPT_SEQUENCE_TICK(seq_NDL_OnFront_GetUp_Fast, char_script_Needler) // FUNCTION: SHH 0x10a14e10

SCRIPT_SEQUENCE_INSTANCE(seq_NDL_OnFront_GetUp_Fast)
#endif

// FUNCTION: SHH360 0x831c0f60 static ??__Eseq_NDL_R1_HighB_inst@seq_NDL_R1_HighB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c0fd8 static ??__Eseq_NDL_R1_HighF_D_inst@seq_NDL_R1_HighF_D_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1050 static ??__Eseq_NDL_R1_HighF_L_inst@seq_NDL_R1_HighF_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c10c8 static ??__Eseq_NDL_R1_HighF_R_inst@seq_NDL_R1_HighF_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1140 static ??__Eseq_NDL_R1_HighF_U_inst@seq_NDL_R1_HighF_U_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c11b8 static ??__Eseq_NDL_R2_HighF_D_inst@seq_NDL_R2_HighF_D_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1230 static ??__Eseq_NDL_R2_HighF_L_inst@seq_NDL_R2_HighF_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c12a8 static ??__Eseq_NDL_R2_HighF_R_inst@seq_NDL_R2_HighF_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1320 static ??__Eseq_NDL_R2_HighF_U_inst@seq_NDL_R2_HighF_U_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1398 static ??__Eseq_NDL_BlockL_inst@seq_NDL_BlockL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1410 static ??__Eseq_NDL_BlockR_inst@seq_NDL_BlockR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1488 static ??__Eseq_NDL_BlockF_inst@seq_NDL_BlockF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1500 static ??__Eseq_NDL_R2_HighB_inst@seq_NDL_R2_HighB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1578 static ??__Eseq_NDL_R3_HighF_D_inst@seq_NDL_R3_HighF_D_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c15f0 static ??__Eseq_NDL_R3_HighF_L_inst@seq_NDL_R3_HighF_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1668 static ??__Eseq_NDL_R3_HighF_R_inst@seq_NDL_R3_HighF_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c16e0 static ??__Eseq_NDL_R3_HighF_U_inst@seq_NDL_R3_HighF_U_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1758 static ??__Eseq_NDL_R3_HighF_D_Stun_inst@seq_NDL_R3_HighF_D_Stun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c17d0 static ??__Eseq_NDL_R3_HighF_L_Stun_inst@seq_NDL_R3_HighF_L_Stun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1848 static ??__Eseq_NDL_R3_HighF_R_Stun_inst@seq_NDL_R3_HighF_R_Stun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c18c0 static ??__Eseq_NDL_R3_HighF_U_Stun_inst@seq_NDL_R3_HighF_U_Stun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1938 static ??__Eseq_NDL_R4_HighB_inst@seq_NDL_R4_HighB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c19b0 static ??__Eseq_NDL_R4_HighF_D_inst@seq_NDL_R4_HighF_D_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1a28 static ??__Eseq_NDL_R4_HighL_inst@seq_NDL_R4_HighL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1aa0 static ??__Eseq_NDL_R4_HighR_inst@seq_NDL_R4_HighR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1b18 static ??__Eseq_NDL_R4_HighF_U_inst@seq_NDL_R4_HighF_U_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1b90 static ??__Eseq_NDL_Ceil_React_inst@seq_NDL_Ceil_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1c08 static ??__Eseq_GR_NDL_Knife_Finish_inst@seq_GR_NDL_Knife_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1c80 static ??__Eseq_GR_NDL_Pipe_Finish_inst@seq_GR_NDL_Pipe_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1cf8 static ??__Eseq_GR_NDL_Axe_Finish_inst@seq_GR_NDL_Axe_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1d70 static ??__Eseq_NDL_Stunned_Loop_inst@seq_NDL_Stunned_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1de8 static ??__Eseq_NDL_Stunned_Fidget_inst@seq_NDL_Stunned_Fidget_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1e60 static ??__Eseq_NDL_OnBack_Loop_inst@seq_NDL_OnBack_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1ed8 static ??__Eseq_NDL_OnBack_React_inst@seq_NDL_OnBack_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1f50 static ??__Eseq_NDL_OnBack_GetUp_inst@seq_NDL_OnBack_GetUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c1fc8 static ??__Eseq_NDL_OnFront_Loop_inst@seq_NDL_OnFront_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2040 static ??__Eseq_NDL_OnFront_React_inst@seq_NDL_OnFront_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c20b8 static ??__Eseq_NDL_OnFront_GetUp_inst@seq_NDL_OnFront_GetUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2130 static ??__Eseq_NDL_Death_inst@seq_NDL_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c21a8 static ??__Eseq_NDL_Elev_Release_inst@seq_NDL_Elev_Release_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2220 static ??__Eseq_NDL_Ceil_Release_inst@seq_NDL_Ceil_Release_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2298 static ??__Eseq_NDL_Ceil_Death_Release_inst@seq_NDL_Ceil_Death_Release_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2310 static ??__Eseq_NDL_Ceil_Death_Fall_inst@seq_NDL_Ceil_Death_Fall_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2388 static ??__Eseq_NDL_Ceil_Death_Land_inst@seq_NDL_Ceil_Death_Land_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2400 static ??__Eseq_Needler_Fall_inst@seq_Needler_Fall_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2478 static ??__Eseq_NDL_Fall_OnBack_inst@seq_NDL_Fall_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c24f0 static ??__Eseq_NDL_FallLand_inst@seq_NDL_FallLand_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2568 static ??__Eseq_NDL_FallLand_OnBack_inst@seq_NDL_FallLand_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c25e0 static ??__Eseq_Saw_HeavyEnder_NeedlerL_GR_inst@seq_Saw_HeavyEnder_NeedlerL_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2658 static ??__Eseq_Saw_HeavyEnder_NeedlerR_GR_inst@seq_Saw_HeavyEnder_NeedlerR_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa018 static ??__Fseq_NDL_R1_HighB_inst@seq_NDL_R1_HighB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa070 static ??__Fseq_NDL_R1_HighF_D_inst@seq_NDL_R1_HighF_D_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa0c8 static ??__Fseq_NDL_R1_HighF_L_inst@seq_NDL_R1_HighF_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa120 static ??__Fseq_NDL_R1_HighF_R_inst@seq_NDL_R1_HighF_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa178 static ??__Fseq_NDL_R1_HighF_U_inst@seq_NDL_R1_HighF_U_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa1d0 static ??__Fseq_NDL_R2_HighF_D_inst@seq_NDL_R2_HighF_D_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa228 static ??__Fseq_NDL_R2_HighF_L_inst@seq_NDL_R2_HighF_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa280 static ??__Fseq_NDL_R2_HighF_R_inst@seq_NDL_R2_HighF_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa2d8 static ??__Fseq_NDL_R2_HighF_U_inst@seq_NDL_R2_HighF_U_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa330 static ??__Fseq_NDL_BlockL_inst@seq_NDL_BlockL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa388 static ??__Fseq_NDL_BlockR_inst@seq_NDL_BlockR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa3e0 static ??__Fseq_NDL_BlockF_inst@seq_NDL_BlockF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa438 static ??__Fseq_NDL_R2_HighB_inst@seq_NDL_R2_HighB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa490 static ??__Fseq_NDL_R3_HighF_D_inst@seq_NDL_R3_HighF_D_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa4e8 static ??__Fseq_NDL_R3_HighF_L_inst@seq_NDL_R3_HighF_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa540 static ??__Fseq_NDL_R3_HighF_R_inst@seq_NDL_R3_HighF_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa598 static ??__Fseq_NDL_R3_HighF_U_inst@seq_NDL_R3_HighF_U_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa5f0 static ??__Fseq_NDL_R3_HighF_D_Stun_inst@seq_NDL_R3_HighF_D_Stun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa648 static ??__Fseq_NDL_R3_HighF_L_Stun_inst@seq_NDL_R3_HighF_L_Stun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa6a0 static ??__Fseq_NDL_R3_HighF_R_Stun_inst@seq_NDL_R3_HighF_R_Stun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa6f8 static ??__Fseq_NDL_R3_HighF_U_Stun_inst@seq_NDL_R3_HighF_U_Stun_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa750 static ??__Fseq_NDL_R4_HighB_inst@seq_NDL_R4_HighB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa7a8 static ??__Fseq_NDL_R4_HighF_D_inst@seq_NDL_R4_HighF_D_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa800 static ??__Fseq_NDL_R4_HighL_inst@seq_NDL_R4_HighL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa858 static ??__Fseq_NDL_R4_HighR_inst@seq_NDL_R4_HighR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa8b0 static ??__Fseq_NDL_R4_HighF_U_inst@seq_NDL_R4_HighF_U_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa908 static ??__Fseq_NDL_Ceil_React_inst@seq_NDL_Ceil_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa960 static ??__Fseq_GR_NDL_Knife_Finish_inst@seq_GR_NDL_Knife_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fa9b8 static ??__Fseq_GR_NDL_Pipe_Finish_inst@seq_GR_NDL_Pipe_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x832faa10 static ??__Fseq_GR_NDL_Axe_Finish_inst@seq_GR_NDL_Axe_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x832faa68 static ??__Fseq_NDL_Stunned_Loop_inst@seq_NDL_Stunned_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832faac0 static ??__Fseq_NDL_Stunned_Fidget_inst@seq_NDL_Stunned_Fidget_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fab18 static ??__Fseq_NDL_OnBack_Loop_inst@seq_NDL_OnBack_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fab70 static ??__Fseq_NDL_OnBack_React_inst@seq_NDL_OnBack_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fabc8 static ??__Fseq_NDL_OnBack_GetUp_inst@seq_NDL_OnBack_GetUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fac20 static ??__Fseq_NDL_OnFront_Loop_inst@seq_NDL_OnFront_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fac78 static ??__Fseq_NDL_OnFront_React_inst@seq_NDL_OnFront_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x832facd0 static ??__Fseq_NDL_OnFront_GetUp_inst@seq_NDL_OnFront_GetUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fad28 static ??__Fseq_NDL_Death_inst@seq_NDL_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fad80 static ??__Fseq_NDL_Elev_Release_inst@seq_NDL_Elev_Release_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fadd8 static ??__Fseq_NDL_Ceil_Release_inst@seq_NDL_Ceil_Release_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fae30 static ??__Fseq_NDL_Ceil_Death_Release_inst@seq_NDL_Ceil_Death_Release_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fae88 static ??__Fseq_NDL_Ceil_Death_Fall_inst@seq_NDL_Ceil_Death_Fall_namespace@@YAXXZ
// FUNCTION: SHH360 0x832faee0 static ??__Fseq_NDL_Ceil_Death_Land_inst@seq_NDL_Ceil_Death_Land_namespace@@YAXXZ
// FUNCTION: SHH360 0x832faf38 static ??__Fseq_Needler_Fall_inst@seq_Needler_Fall_namespace@@YAXXZ
// FUNCTION: SHH360 0x832faf90 static ??__Fseq_NDL_Fall_OnBack_inst@seq_NDL_Fall_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fafe8 static ??__Fseq_NDL_FallLand_inst@seq_NDL_FallLand_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb040 static ??__Fseq_NDL_FallLand_OnBack_inst@seq_NDL_FallLand_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb098 static ??__Fseq_Saw_HeavyEnder_NeedlerL_GR_inst@seq_Saw_HeavyEnder_NeedlerL_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb0f0 static ??__Fseq_Saw_HeavyEnder_NeedlerR_GR_inst@seq_Saw_HeavyEnder_NeedlerR_GR_namespace@@YAXXZ
