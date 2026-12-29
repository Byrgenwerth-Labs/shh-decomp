// SHV_Feral_SeqReaction.cpp
#include "SHV_FeralCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"




















































































short sq_idx_FRL_R1_HeadF;
SCRIPT_SEQUENCE(seq_FRL_R1_HeadF, char_script_Feral, "FRL_R1_HeadF", sq_idx_FRL_R1_HeadF) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_HeadF) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Head_Up"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_HeadF) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadF, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_HeadF, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_HeadF) short sq_idx_FRL_R1_HeadB; // FUNCTION: SHH 0x10980c70 // FUNCTION: SHH 0x10980cc0 // FUNCTION: SHH 0x10980d00 // FUNCTION: SHH 0x10980de0 // FUNCTION: SHH 0x10980e00 // FUNCTION: SHH 0x10980e40 // FUNCTION: SHH 0x10980e60 // FUNCTION: SHH 0x10980e90 // FUNCTION: SHH 0x10980eb0 // FUNCTION: SHH360 0x82cfc460 // FUNCTION: SHH360 0x82cf4418 // FUNCTION: SHH360 0x82cf4450 // FUNCTION: SHH360 0x82cf1510 // FUNCTION: SHH360 0x82cf1518 // FUNCTION: SHH360 0x82cf1540 // FUNCTION: SHH360 0x82cf1548 // FUNCTION: SHH360 0x82cf1558 // FUNCTION: SHH360 0x82cf1560 // FUNCTION: SHH360 0x82cf9b18
SCRIPT_SEQUENCE(seq_FRL_R1_HeadB, char_script_Feral, "FRL_R1_HeadB", sq_idx_FRL_R1_HeadB) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_HeadB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Head_Down"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_HeadB) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadB, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_HeadB, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_HeadB) short sq_idx_FRL_R1_HeadL; // FUNCTION: SHH 0x10980ee0 // FUNCTION: SHH 0x10980f30 // FUNCTION: SHH 0x10980f70 // FUNCTION: SHH 0x10981050 // FUNCTION: SHH 0x10981070 // FUNCTION: SHH 0x109810b0 // FUNCTION: SHH 0x109810d0 // FUNCTION: SHH 0x10981100 // FUNCTION: SHH 0x10981120 // FUNCTION: SHH360 0x82cf9b68 // FUNCTION: SHH360 0x82cf4540 // FUNCTION: SHH360 0x82cf4578 // FUNCTION: SHH360 0x82cf1568 // FUNCTION: SHH360 0x82cf1570 // FUNCTION: SHH360 0x82cf1598 // FUNCTION: SHH360 0x82cf15a0 // FUNCTION: SHH360 0x82cf15b0 // FUNCTION: SHH360 0x82cf15b8 // FUNCTION: SHH360 0x82cf9bd0
SCRIPT_SEQUENCE(seq_FRL_R1_HeadL, char_script_Feral, "FRL_R1_HeadL", sq_idx_FRL_R1_HeadL) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_HeadL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Head_Right"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_HeadL) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadL, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_HeadL, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_HeadL) short sq_idx_FRL_R1_HeadR; // FUNCTION: SHH 0x10981150 // FUNCTION: SHH 0x109811a0 // FUNCTION: SHH 0x109811e0 // FUNCTION: SHH 0x109812c0 // FUNCTION: SHH 0x109812e0 // FUNCTION: SHH 0x10981320 // FUNCTION: SHH 0x10981340 // FUNCTION: SHH 0x10981370 // FUNCTION: SHH 0x10981390 // FUNCTION: SHH360 0x82cf9c20 // FUNCTION: SHH360 0x82cf4668 // FUNCTION: SHH360 0x82cf46a0 // FUNCTION: SHH360 0x82cf15c0 // FUNCTION: SHH360 0x82cf15c8 // FUNCTION: SHH360 0x82cf15f0 // FUNCTION: SHH360 0x82cf15f8 // FUNCTION: SHH360 0x82cf1608 // FUNCTION: SHH360 0x82cf1610 // FUNCTION: SHH360 0x82cf9c88
SCRIPT_SEQUENCE(seq_FRL_R1_HeadR, char_script_Feral, "FRL_R1_HeadR", sq_idx_FRL_R1_HeadR) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_HeadR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Head_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_HeadR) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadR, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_HeadR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_HeadR, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_HeadR) short sq_idx_FRL_R1_BodyF; // FUNCTION: SHH 0x109813c0 // FUNCTION: SHH 0x10981410 // FUNCTION: SHH 0x10981450 // FUNCTION: SHH 0x10981530 // FUNCTION: SHH 0x10981550 // FUNCTION: SHH 0x10981590 // FUNCTION: SHH 0x109815b0 // FUNCTION: SHH 0x109815e0 // FUNCTION: SHH 0x10981600 // FUNCTION: SHH360 0x82cf9cd8 // FUNCTION: SHH360 0x82cf4790 // FUNCTION: SHH360 0x82cf47c8 // FUNCTION: SHH360 0x82cf1618 // FUNCTION: SHH360 0x82cf1620 // FUNCTION: SHH360 0x82cf1648 // FUNCTION: SHH360 0x82cf1650 // FUNCTION: SHH360 0x82cf1660 // FUNCTION: SHH360 0x82cf1668 // FUNCTION: SHH360 0x82cf9d40
SCRIPT_SEQUENCE(seq_FRL_R1_BodyF, char_script_Feral, "FRL_R1_BodyF", sq_idx_FRL_R1_BodyF) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_BodyF) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Butt_Up"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_BodyF) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyF, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_BodyF, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_BodyF) short sq_idx_FRL_R1_BodyB; // FUNCTION: SHH 0x10981630 // FUNCTION: SHH 0x10981680 // FUNCTION: SHH 0x109816c0 // FUNCTION: SHH 0x109817a0 // FUNCTION: SHH 0x109817c0 // FUNCTION: SHH 0x10981800 // FUNCTION: SHH 0x10981820 // FUNCTION: SHH 0x10981850 // FUNCTION: SHH 0x10981870 // FUNCTION: SHH360 0x82cf9d90 // FUNCTION: SHH360 0x82cf48b8 // FUNCTION: SHH360 0x82cf48f0 // FUNCTION: SHH360 0x82cf1670 // FUNCTION: SHH360 0x82cf1678 // FUNCTION: SHH360 0x82cf16a0 // FUNCTION: SHH360 0x82cf16a8 // FUNCTION: SHH360 0x82cf16b8 // FUNCTION: SHH360 0x82cf16c0 // FUNCTION: SHH360 0x82cf9df8
SCRIPT_SEQUENCE(seq_FRL_R1_BodyB, char_script_Feral, "FRL_R1_BodyB", sq_idx_FRL_R1_BodyB) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_BodyB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Mid_Down"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_BodyB) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyB, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_BodyB, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_BodyB) short sq_idx_FRL_R1_BodyL; // FUNCTION: SHH 0x109818a0 // FUNCTION: SHH 0x109818f0 // FUNCTION: SHH 0x10981930 // FUNCTION: SHH 0x10981a10 // FUNCTION: SHH 0x10981a30 // FUNCTION: SHH 0x10981a70 // FUNCTION: SHH 0x10981a90 // FUNCTION: SHH 0x10981ac0 // FUNCTION: SHH 0x10981ae0 // FUNCTION: SHH360 0x82cf9e48 // FUNCTION: SHH360 0x82cf49e0 // FUNCTION: SHH360 0x82cf4a18 // FUNCTION: SHH360 0x82cf16c8 // FUNCTION: SHH360 0x82cf16d0 // FUNCTION: SHH360 0x82cf16f8 // FUNCTION: SHH360 0x82cf1700 // FUNCTION: SHH360 0x82cf1710 // FUNCTION: SHH360 0x82cf1718 // FUNCTION: SHH360 0x82cf9eb0
SCRIPT_SEQUENCE(seq_FRL_R1_BodyL, char_script_Feral, "FRL_R1_BodyL", sq_idx_FRL_R1_BodyL) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_BodyL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Mid_Right"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_BodyL) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyL, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_BodyL, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_BodyL) short sq_idx_FRL_R1_BodyR; // FUNCTION: SHH 0x10981b10 // FUNCTION: SHH 0x10981b60 // FUNCTION: SHH 0x10981ba0 // FUNCTION: SHH 0x10981c80 // FUNCTION: SHH 0x10981ca0 // FUNCTION: SHH 0x10981ce0 // FUNCTION: SHH 0x10981d00 // FUNCTION: SHH 0x10981d30 // FUNCTION: SHH 0x10981d50 // FUNCTION: SHH360 0x82cf9f00 // FUNCTION: SHH360 0x82cf4b08 // FUNCTION: SHH360 0x82cf4b40 // FUNCTION: SHH360 0x82cf1720 // FUNCTION: SHH360 0x82cf1728 // FUNCTION: SHH360 0x82cf1750 // FUNCTION: SHH360 0x82cf1758 // FUNCTION: SHH360 0x82cf1768 // FUNCTION: SHH360 0x82cf1770 // FUNCTION: SHH360 0x82cf9f68
SCRIPT_SEQUENCE(seq_FRL_R1_BodyR, char_script_Feral, "FRL_R1_BodyR", sq_idx_FRL_R1_BodyR) SCRIPT_SEQUENCE_INIT(seq_FRL_R1_BodyR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R1_Mid_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R1_BodyR) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyR, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R1_BodyR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R1_BodyR, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R1_BodyR) // FUNCTION: SHH 0x10981d80 // FUNCTION: SHH 0x10981dd0 // FUNCTION: SHH 0x10981e10 // FUNCTION: SHH 0x10981ef0 // FUNCTION: SHH 0x10981f10 // FUNCTION: SHH 0x10981f50 // FUNCTION: SHH 0x10981f70 // FUNCTION: SHH 0x10981fa0 // FUNCTION: SHH 0x10981fc0 // FUNCTION: SHH360 0x82cf9fb8 // FUNCTION: SHH360 0x82cf4c30 // FUNCTION: SHH360 0x82cf4c68 // FUNCTION: SHH360 0x82cf1778 // FUNCTION: SHH360 0x82cf1780 // FUNCTION: SHH360 0x82cf17a8 // FUNCTION: SHH360 0x82cf17b0 // FUNCTION: SHH360 0x82cf17c0 // FUNCTION: SHH360 0x82cf17c8 // FUNCTION: SHH360 0x82cfa020
short sq_idx_FRL_R2_BodyB;
SCRIPT_SEQUENCE(seq_FRL_R2_BodyB, char_script_Feral, "FRL_R2_BodyB", sq_idx_FRL_R2_BodyB) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_BodyB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Mid_Down"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_BodyB) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyB, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_BodyB, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_BodyB) short sq_idx_FRL_R2_BodyL; // FUNCTION: SHH 0x10981ff0 // FUNCTION: SHH 0x10982040 // FUNCTION: SHH 0x10982080 // FUNCTION: SHH 0x10982160 // FUNCTION: SHH 0x10982180 // FUNCTION: SHH 0x109821c0 // FUNCTION: SHH 0x109821e0 // FUNCTION: SHH 0x10982210 // FUNCTION: SHH 0x10982230 // FUNCTION: SHH360 0x82cfa070 // FUNCTION: SHH360 0x82cf4d58 // FUNCTION: SHH360 0x82cf4d90 // FUNCTION: SHH360 0x82cf17d0 // FUNCTION: SHH360 0x82cf17d8 // FUNCTION: SHH360 0x82cf1800 // FUNCTION: SHH360 0x82cf1808 // FUNCTION: SHH360 0x82cf1818 // FUNCTION: SHH360 0x82cf1820 // FUNCTION: SHH360 0x82cfa0d8
SCRIPT_SEQUENCE(seq_FRL_R2_BodyL, char_script_Feral, "FRL_R2_BodyL", sq_idx_FRL_R2_BodyL) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_BodyL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Mid_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_BodyL) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyL, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_BodyL, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_BodyL) short sq_idx_FRL_R2_BodyR; // FUNCTION: SHH 0x10982260 // FUNCTION: SHH 0x109822b0 // FUNCTION: SHH 0x109822f0 // FUNCTION: SHH 0x109823d0 // FUNCTION: SHH 0x109823f0 // FUNCTION: SHH 0x10982430 // FUNCTION: SHH 0x10982450 // FUNCTION: SHH 0x10982480 // FUNCTION: SHH 0x109824a0 // FUNCTION: SHH360 0x82cfa128 // FUNCTION: SHH360 0x82cf4e80 // FUNCTION: SHH360 0x82cf4eb8 // FUNCTION: SHH360 0x82cf1828 // FUNCTION: SHH360 0x82cf1830 // FUNCTION: SHH360 0x82cf1858 // FUNCTION: SHH360 0x82cf1860 // FUNCTION: SHH360 0x82cf1870 // FUNCTION: SHH360 0x82cf1878 // FUNCTION: SHH360 0x82cfa190
SCRIPT_SEQUENCE(seq_FRL_R2_BodyR, char_script_Feral, "FRL_R2_BodyR", sq_idx_FRL_R2_BodyR) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_BodyR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Mid_Right"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_BodyR) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyR, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_BodyR, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_BodyR) short sq_idx_FRL_R2_BodyF; // FUNCTION: SHH 0x109824d0 // FUNCTION: SHH 0x10982520 // FUNCTION: SHH 0x10982560 // FUNCTION: SHH 0x10982640 // FUNCTION: SHH 0x10982660 // FUNCTION: SHH 0x109826a0 // FUNCTION: SHH 0x109826c0 // FUNCTION: SHH 0x109826f0 // FUNCTION: SHH 0x10982710 // FUNCTION: SHH360 0x82cfa1e0 // FUNCTION: SHH360 0x82cf4fa8 // FUNCTION: SHH360 0x82cf4fe0 // FUNCTION: SHH360 0x82cf1880 // FUNCTION: SHH360 0x82cf1888 // FUNCTION: SHH360 0x82cf18b0 // FUNCTION: SHH360 0x82cf18b8 // FUNCTION: SHH360 0x82cf18c8 // FUNCTION: SHH360 0x82cf18d0 // FUNCTION: SHH360 0x82cfa248
SCRIPT_SEQUENCE(seq_FRL_R2_BodyF, char_script_Feral, "FRL_R2_BodyF", sq_idx_FRL_R2_BodyF) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_BodyF) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Butt_Up"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_BodyF) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyF, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_BodyF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_BodyF, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_BodyF) short sq_idx_FRL_R2_HeadF; // FUNCTION: SHH 0x10982740 // FUNCTION: SHH 0x10982790 // FUNCTION: SHH 0x109827d0 // FUNCTION: SHH 0x109828b0 // FUNCTION: SHH 0x109828d0 // FUNCTION: SHH 0x10982910 // FUNCTION: SHH 0x10982930 // FUNCTION: SHH 0x10982960 // FUNCTION: SHH 0x10982980 // FUNCTION: SHH360 0x82cfa298 // FUNCTION: SHH360 0x82cf50d0 // FUNCTION: SHH360 0x82cf5108 // FUNCTION: SHH360 0x82cf18d8 // FUNCTION: SHH360 0x82cf18e0 // FUNCTION: SHH360 0x82cf1908 // FUNCTION: SHH360 0x82cf1910 // FUNCTION: SHH360 0x82cf1920 // FUNCTION: SHH360 0x82cf1928 // FUNCTION: SHH360 0x82cfa300
SCRIPT_SEQUENCE(seq_FRL_R2_HeadF, char_script_Feral, "FRL_R2_HeadF", sq_idx_FRL_R2_HeadF) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_HeadF) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Head_Up"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_HeadF) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadF, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_HeadF, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_HeadF) short sq_idx_FRL_R2_HeadB; // FUNCTION: SHH 0x109829b0 // FUNCTION: SHH 0x10982a00 // FUNCTION: SHH 0x10982a40 // FUNCTION: SHH 0x10982b20 // FUNCTION: SHH 0x10982b40 // FUNCTION: SHH 0x10982b80 // FUNCTION: SHH 0x10982ba0 // FUNCTION: SHH 0x10982bd0 // FUNCTION: SHH 0x10982bf0 // FUNCTION: SHH360 0x82cfa350 // FUNCTION: SHH360 0x82cf51f8 // FUNCTION: SHH360 0x82cf5230 // FUNCTION: SHH360 0x82cf1930 // FUNCTION: SHH360 0x82cf1938 // FUNCTION: SHH360 0x82cf1960 // FUNCTION: SHH360 0x82cf1968 // FUNCTION: SHH360 0x82cf1978 // FUNCTION: SHH360 0x82cf1980 // FUNCTION: SHH360 0x82cfa3b8
SCRIPT_SEQUENCE(seq_FRL_R2_HeadB, char_script_Feral, "FRL_R2_HeadB", sq_idx_FRL_R2_HeadB) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_HeadB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Head_Down"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_HeadB) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadB, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_HeadB, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_HeadB) short sq_idx_FRL_R2_HeadL; // FUNCTION: SHH 0x10982c20 // FUNCTION: SHH 0x10982c70 // FUNCTION: SHH 0x10982cb0 // FUNCTION: SHH 0x10982d90 // FUNCTION: SHH 0x10982db0 // FUNCTION: SHH 0x10982df0 // FUNCTION: SHH 0x10982e10 // FUNCTION: SHH 0x10982e40 // FUNCTION: SHH 0x10982e60 // FUNCTION: SHH360 0x82cfa408 // FUNCTION: SHH360 0x82cf5320 // FUNCTION: SHH360 0x82cf5358 // FUNCTION: SHH360 0x82cf1988 // FUNCTION: SHH360 0x82cf1990 // FUNCTION: SHH360 0x82cf19b8 // FUNCTION: SHH360 0x82cf19c0 // FUNCTION: SHH360 0x82cf19d0 // FUNCTION: SHH360 0x82cf19d8 // FUNCTION: SHH360 0x82cfa470
SCRIPT_SEQUENCE(seq_FRL_R2_HeadL, char_script_Feral, "FRL_R2_HeadL", sq_idx_FRL_R2_HeadL) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_HeadL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Head_Right"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_HeadL) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadL, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_HeadL, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_HeadL) short sq_idx_FRL_R2_HeadR; // FUNCTION: SHH 0x10982e90 // FUNCTION: SHH 0x10982ee0 // FUNCTION: SHH 0x10982f20 // FUNCTION: SHH 0x10983000 // FUNCTION: SHH 0x10983020 // FUNCTION: SHH 0x10983060 // FUNCTION: SHH 0x10983080 // FUNCTION: SHH 0x109830b0 // FUNCTION: SHH 0x109830d0 // FUNCTION: SHH360 0x82cfa4c0 // FUNCTION: SHH360 0x82cf5448 // FUNCTION: SHH360 0x82cf5480 // FUNCTION: SHH360 0x82cf19e0 // FUNCTION: SHH360 0x82cf19e8 // FUNCTION: SHH360 0x82cf1a10 // FUNCTION: SHH360 0x82cf1a18 // FUNCTION: SHH360 0x82cf1a28 // FUNCTION: SHH360 0x82cf1a30 // FUNCTION: SHH360 0x82cfa528
SCRIPT_SEQUENCE(seq_FRL_R2_HeadR, char_script_Feral, "FRL_R2_HeadR", sq_idx_FRL_R2_HeadR) SCRIPT_SEQUENCE_INIT(seq_FRL_R2_HeadR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R2_Head_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_HeadR) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadR, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_HeadR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R2_HeadR, char_script_Feral) SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_HeadR) // FUNCTION: SHH 0x10983100 // FUNCTION: SHH 0x10983150 // FUNCTION: SHH 0x10983190 // FUNCTION: SHH 0x10983270 // FUNCTION: SHH 0x10983290 // FUNCTION: SHH 0x109832d0 // FUNCTION: SHH 0x109832f0 // FUNCTION: SHH 0x10983320 // FUNCTION: SHH 0x10983340 // FUNCTION: SHH360 0x82cfa578 // FUNCTION: SHH360 0x82cf5570 // FUNCTION: SHH360 0x82cf55a8 // FUNCTION: SHH360 0x82cf1a38 // FUNCTION: SHH360 0x82cf1a40 // FUNCTION: SHH360 0x82cf1a68 // FUNCTION: SHH360 0x82cf1a70 // FUNCTION: SHH360 0x82cf1a80 // FUNCTION: SHH360 0x82cf1a88 // FUNCTION: SHH360 0x82cfa5e0
short sq_idx_FRL_R3_HeadF;
SCRIPT_SEQUENCE(seq_FRL_R3_HeadF, char_script_Feral, "FRL_R3_HeadF", sq_idx_FRL_R3_HeadF) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_HeadF) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Head_Up"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_HeadF) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadF, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadF, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_HeadF, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_HeadF) short sq_idx_FRL_R3_HeadB; // FUNCTION: SHH 0x10983370 // FUNCTION: SHH 0x109833c0 // FUNCTION: SHH 0x10983400 // FUNCTION: SHH 0x109834e0 // FUNCTION: SHH 0x10983500 // FUNCTION: SHH 0x10983540 // FUNCTION: SHH 0x10983560 // FUNCTION: SHH 0x10983590 // FUNCTION: SHH 0x109835b0 // FUNCTION: SHH360 0x82cfa630 // FUNCTION: SHH360 0x82cf5698 // FUNCTION: SHH360 0x82cf56d0 // FUNCTION: SHH360 0x82cf1a90 // FUNCTION: SHH360 0x82cf1a98 // FUNCTION: SHH360 0x82cf1ac0 // FUNCTION: SHH360 0x82cf1ac8 // FUNCTION: SHH360 0x82cf1ad8 // FUNCTION: SHH360 0x82cf1ae0 // FUNCTION: SHH360 0x82cfa698
SCRIPT_SEQUENCE(seq_FRL_R3_HeadB, char_script_Feral, "FRL_R3_HeadB", sq_idx_FRL_R3_HeadB) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_HeadB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Head_Down"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_HeadB) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadB, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_HeadB, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_HeadB) short sq_idx_FRL_R3_HeadL; // FUNCTION: SHH 0x10983630 // FUNCTION: SHH 0x10983680 // FUNCTION: SHH 0x109836c0 // FUNCTION: SHH 0x109837a0 // FUNCTION: SHH 0x109837c0 // FUNCTION: SHH 0x10983800 // FUNCTION: SHH 0x10983820 // FUNCTION: SHH 0x10983850 // FUNCTION: SHH 0x10983870 // FUNCTION: SHH360 0x82cfa6e8 // FUNCTION: SHH360 0x82cf57c0 // FUNCTION: SHH360 0x82cf57f8 // FUNCTION: SHH360 0x82cf1b78 // FUNCTION: SHH360 0x82cf1b80 // FUNCTION: SHH360 0x82cf1ba8 // FUNCTION: SHH360 0x82cf1bb0 // FUNCTION: SHH360 0x82cf1bc0 // FUNCTION: SHH360 0x82cf1bc8 // FUNCTION: SHH360 0x82cfa750
SCRIPT_SEQUENCE(seq_FRL_R3_HeadL, char_script_Feral, "FRL_R3_HeadL", sq_idx_FRL_R3_HeadL) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_HeadL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Head_Right"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_HeadL) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadL, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_HeadL, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_HeadL) short sq_idx_FRL_R3_HeadR; // FUNCTION: SHH 0x109838f0 // FUNCTION: SHH 0x10983940 // FUNCTION: SHH 0x10983980 // FUNCTION: SHH 0x10983a60 // FUNCTION: SHH 0x10983a80 // FUNCTION: SHH 0x10983ac0 // FUNCTION: SHH 0x10983ae0 // FUNCTION: SHH 0x10983b10 // FUNCTION: SHH 0x10983b30 // FUNCTION: SHH360 0x82cfa7a0 // FUNCTION: SHH360 0x82cf58e8 // FUNCTION: SHH360 0x82cf5920 // FUNCTION: SHH360 0x82cf1c60 // FUNCTION: SHH360 0x82cf1c68 // FUNCTION: SHH360 0x82cf1c90 // FUNCTION: SHH360 0x82cf1c98 // FUNCTION: SHH360 0x82cf1ca8 // FUNCTION: SHH360 0x82cf1cb0 // FUNCTION: SHH360 0x82cfa808
SCRIPT_SEQUENCE(seq_FRL_R3_HeadR, char_script_Feral, "FRL_R3_HeadR", sq_idx_FRL_R3_HeadR) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_HeadR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Head_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_HeadR) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadR, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HeadR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_HeadR, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_HeadR) short sq_idx_FRL_R3_HitR_Stunned; // FUNCTION: SHH 0x10983bb0 // FUNCTION: SHH 0x10983c00 // FUNCTION: SHH 0x10983c40 // FUNCTION: SHH 0x10983d20 // FUNCTION: SHH 0x10983d40 // FUNCTION: SHH 0x10983d80 // FUNCTION: SHH 0x10983da0 // FUNCTION: SHH 0x10983dd0 // FUNCTION: SHH 0x10983df0 // FUNCTION: SHH360 0x82cfa858 // FUNCTION: SHH360 0x82cf5a10 // FUNCTION: SHH360 0x82cf5a48 // FUNCTION: SHH360 0x82cf1d48 // FUNCTION: SHH360 0x82cf1d50 // FUNCTION: SHH360 0x82cf1d78 // FUNCTION: SHH360 0x82cf1d80 // FUNCTION: SHH360 0x82cf1d90 // FUNCTION: SHH360 0x82cf1d98 // FUNCTION: SHH360 0x82cfa8c0
SCRIPT_SEQUENCE(seq_FRL_R3_HitR_Stunned, char_script_Feral, "FRL_R3_HitR_Stunned", sq_idx_FRL_R3_HitR_Stunned) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_HitR_Stunned) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Head_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_HitR_Stunned) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HitR_Stunned, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HitR_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HitR_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HitR_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_HitR_Stunned, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_HitR_Stunned, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_HitR_Stunned) short sq_idx_FRL_R3_BodyB; // FUNCTION: SHH 0x10983e70 // FUNCTION: SHH 0x10983ec0 // FUNCTION: SHH 0x10983f00 // FUNCTION: SHH 0x10983fe0 // FUNCTION: SHH 0x10984000 // FUNCTION: SHH 0x10984040 // FUNCTION: SHH 0x10984060 // FUNCTION: SHH 0x10984090 // FUNCTION: SHH 0x109840b0 // FUNCTION: SHH360 0x82cfa910 // FUNCTION: SHH360 0x82cf5b38 // FUNCTION: SHH360 0x82cf5b70 // FUNCTION: SHH360 0x82cf1e30 // FUNCTION: SHH360 0x82cf1e38 // FUNCTION: SHH360 0x82cf1e60 // FUNCTION: SHH360 0x82cf1e68 // FUNCTION: SHH360 0x82cf1e78 // FUNCTION: SHH360 0x82cf1e80 // FUNCTION: SHH360 0x82cfa978
SCRIPT_SEQUENCE(seq_FRL_R3_BodyB, char_script_Feral, "FRL_R3_BodyB", sq_idx_FRL_R3_BodyB) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_BodyB) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Mid_Down"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_BodyB) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyB, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyB, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_BodyB, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_BodyB) short sq_idx_FRL_R3_BodyL; // FUNCTION: SHH 0x10984130 // FUNCTION: SHH 0x10984180 // FUNCTION: SHH 0x109841c0 // FUNCTION: SHH 0x109842a0 // FUNCTION: SHH 0x109842c0 // FUNCTION: SHH 0x10984300 // FUNCTION: SHH 0x10984320 // FUNCTION: SHH 0x10984350 // FUNCTION: SHH 0x10984370 // FUNCTION: SHH360 0x82cfa9c8 // FUNCTION: SHH360 0x82cf5c60 // FUNCTION: SHH360 0x82cf5c98 // FUNCTION: SHH360 0x82cf1f18 // FUNCTION: SHH360 0x82cf1f20 // FUNCTION: SHH360 0x82cf1f48 // FUNCTION: SHH360 0x82cf1f50 // FUNCTION: SHH360 0x82cf1f60 // FUNCTION: SHH360 0x82cf1f68 // FUNCTION: SHH360 0x82cfaa30
SCRIPT_SEQUENCE(seq_FRL_R3_BodyL, char_script_Feral, "FRL_R3_BodyL", sq_idx_FRL_R3_BodyL) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_BodyL) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Mid_Left"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_BodyL) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyL, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyL, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_BodyL, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_BodyL) short sq_idx_FRL_R3_BodyR; // FUNCTION: SHH 0x109843f0 // FUNCTION: SHH 0x10984440 // FUNCTION: SHH 0x10984480 // FUNCTION: SHH 0x10984560 // FUNCTION: SHH 0x10984580 // FUNCTION: SHH 0x109845c0 // FUNCTION: SHH 0x109845e0 // FUNCTION: SHH 0x10984610 // FUNCTION: SHH 0x10984630 // FUNCTION: SHH360 0x82cfaa80 // FUNCTION: SHH360 0x82cf5d88 // FUNCTION: SHH360 0x82cf5dc0 // FUNCTION: SHH360 0x82cf2000 // FUNCTION: SHH360 0x82cf2008 // FUNCTION: SHH360 0x82cf2030 // FUNCTION: SHH360 0x82cf2038 // FUNCTION: SHH360 0x82cf2048 // FUNCTION: SHH360 0x82cf2050 // FUNCTION: SHH360 0x82cfaae8
SCRIPT_SEQUENCE(seq_FRL_R3_BodyR, char_script_Feral, "FRL_R3_BodyR", sq_idx_FRL_R3_BodyR) SCRIPT_SEQUENCE_INIT(seq_FRL_R3_BodyR) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "FRL_R3_Mid_Right"; m_speed = 1.15f; SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_BodyR) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyR, char_script_Feral, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyR, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_FRL_R3_BodyR, char_script_Feral) if (c.Sequence_GetTick(0) > 25 && c.InReactionForAmountOfTime(1.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { c.Blend(sq_idx_Feral_ClawSwipe, 0, 10, false); } SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_BodyR) // FUNCTION: SHH 0x109846b0 // FUNCTION: SHH 0x10984700 // FUNCTION: SHH 0x10984740 // FUNCTION: SHH 0x10984820 // FUNCTION: SHH 0x10984840 // FUNCTION: SHH 0x10984880 // FUNCTION: SHH 0x109848a0 // FUNCTION: SHH 0x109848d0 // FUNCTION: SHH 0x109848f0 // FUNCTION: SHH360 0x82cfab38 // FUNCTION: SHH360 0x82cf5eb0 // FUNCTION: SHH360 0x82cf5ee8 // FUNCTION: SHH360 0x82cf20e8 // FUNCTION: SHH360 0x82cf20f0 // FUNCTION: SHH360 0x82cf2118 // FUNCTION: SHH360 0x82cf2120 // FUNCTION: SHH360 0x82cf2130 // FUNCTION: SHH360 0x82cf2138 // FUNCTION: SHH360 0x82cfaba0



short sq_idx_FRL_R3_BodyF;
SCRIPT_SEQUENCE(seq_FRL_R3_BodyF, char_script_Feral, "FRL_R3_BodyF", sq_idx_FRL_R3_BodyF) // FUNCTION: SHH 0x10984970 // FUNCTION: SHH360 0x82cfabf0

SCRIPT_SEQUENCE_INIT(seq_FRL_R3_BodyF) // FUNCTION: SHH 0x109849c0 // FUNCTION: SHH360 0x82cf5fd8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R3_Butt_Up";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R3_BodyF) // FUNCTION: SHH 0x10984a00 // FUNCTION: SHH360 0x82cf6010
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10984ae0 // FUNCTION: SHH360 0x82cf21d0



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x10984b00 // FUNCTION: SHH360 0x82cf21d8


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),


		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10984b40 // FUNCTION: SHH360 0x82cf2200


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10984b60 // FUNCTION: SHH360 0x82cf2208


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R3_BodyF, char_script_Feral, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10984b90 // FUNCTION: SHH360 0x82cf2218
SCRIPT_SEQUENCE_TICK(seq_FRL_R3_BodyF, char_script_Feral) // FUNCTION: SHH 0x10984bb0 // FUNCTION: SHH360 0x82cf2220

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R3_BodyF) // FUNCTION: SHH360 0x82cfac58



short sq_idx_FRL_R4_HeadF;
SCRIPT_SEQUENCE(seq_FRL_R4_HeadF, char_script_Feral, "FRL_R4_HeadF", sq_idx_FRL_R4_HeadF) // FUNCTION: SHH 0x10984be0 // FUNCTION: SHH360 0x82cfaca8

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_HeadF) // FUNCTION: SHH 0x10984c30 // FUNCTION: SHH360 0x82cf6108
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "R4_Head_Up_v2";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_HeadF) // FUNCTION: SHH 0x10984c70 // FUNCTION: SHH360 0x82cf6140
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10984e90 // FUNCTION: SHH360 0x82cf2228



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10984eb0 // FUNCTION: SHH360 0x82cf2230
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10984ed0 // FUNCTION: SHH360 0x82cf2240
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10984ef0 // FUNCTION: SHH360 0x82cf2250





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10984f50 // FUNCTION: SHH360 0x82cf2288
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10984f70 // FUNCTION: SHH360 0x82cf2290


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x10984fa0 // FUNCTION: SHH360 0x82cf22d8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10984fc0 // FUNCTION: SHH360 0x82cf22e0

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadF, char_script_Feral, TFrameRangeCondition condition(30, -1, -1), ) // FUNCTION: SHH 0x109850a0 // FUNCTION: SHH360 0x82cf2380
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_HeadF, char_script_Feral) // FUNCTION: SHH 0x109850c0 // FUNCTION: SHH360 0x82cf2388
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_HeadF) // FUNCTION: SHH360 0x82cfad10



short sq_idx_FRL_R4_HeadB;
SCRIPT_SEQUENCE(seq_FRL_R4_HeadB, char_script_Feral, "FRL_R4_HeadB", sq_idx_FRL_R4_HeadB) // FUNCTION: SHH 0x10985100 // FUNCTION: SHH360 0x82cfad60

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_HeadB) // FUNCTION: SHH 0x10985150 // FUNCTION: SHH360 0x82cf6340
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Body_FDown";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_HeadB) // FUNCTION: SHH 0x10985190 // FUNCTION: SHH360 0x82cf6378
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109853b0 // FUNCTION: SHH360 0x82cf23c8



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109853d0 // FUNCTION: SHH360 0x82cf23d0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x109853f0 // FUNCTION: SHH360 0x82cf23e0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10985410 // FUNCTION: SHH360 0x82cf23f0





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10985470 // FUNCTION: SHH360 0x82cf2428
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10985490 // FUNCTION: SHH360 0x82cf2430


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x109854c0 // FUNCTION: SHH360 0x82cf2478
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x109854e0 // FUNCTION: SHH360 0x82cf2480

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadB, char_script_Feral, TFrameRangeCondition condition(30, -1, -1), ) // FUNCTION: SHH 0x109855c0 // FUNCTION: SHH360 0x82cf2520
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_HeadB, char_script_Feral) // FUNCTION: SHH 0x109855e0 // FUNCTION: SHH360 0x82cf2528

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_HeadB) // FUNCTION: SHH360 0x82cfadc8



short sq_idx_FRL_R4_HeadL;
SCRIPT_SEQUENCE(seq_FRL_R4_HeadL, char_script_Feral, "FRL_R4_HeadL", sq_idx_FRL_R4_HeadL) // FUNCTION: SHH 0x10985610 // FUNCTION: SHH360 0x82cfae18

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_HeadL) // FUNCTION: SHH 0x10985660 // FUNCTION: SHH360 0x82cf6578
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Head_Right";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_HeadL) // FUNCTION: SHH 0x109856a0 // FUNCTION: SHH360 0x82cf65b0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109858c0 // FUNCTION: SHH360 0x82cf2530



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x109858e0 // FUNCTION: SHH360 0x82cf2538
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10985900 // FUNCTION: SHH360 0x82cf2548
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10985920 // FUNCTION: SHH360 0x82cf2558





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10985980 // FUNCTION: SHH360 0x82cf2590
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x109859a0 // FUNCTION: SHH360 0x82cf2598


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x109859d0 // FUNCTION: SHH360 0x82cf25e0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x109859f0 // FUNCTION: SHH360 0x82cf25e8

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadL, char_script_Feral, TFrameRangeCondition condition(30, -1, -1), ) // FUNCTION: SHH 0x10985ad0 // FUNCTION: SHH360 0x82cf2688
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_HeadL, char_script_Feral) // FUNCTION: SHH 0x10985af0 // FUNCTION: SHH360 0x82cf2690

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_HeadL) // FUNCTION: SHH360 0x82cfae80



short sq_idx_FRL_R4_HeadR;
SCRIPT_SEQUENCE(seq_FRL_R4_HeadR, char_script_Feral, "FRL_R4_HeadR", sq_idx_FRL_R4_HeadR) // FUNCTION: SHH 0x10985b20 // FUNCTION: SHH360 0x82cfaed0

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_HeadR) // FUNCTION: SHH 0x10985b70 // FUNCTION: SHH360 0x82cf67b0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Head_Left";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_HeadR) // FUNCTION: SHH 0x10985bb0 // FUNCTION: SHH360 0x82cf67e8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10985dd0 // FUNCTION: SHH360 0x82cf2698



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10985df0 // FUNCTION: SHH360 0x82cf26a0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10985e10 // FUNCTION: SHH360 0x82cf26b0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Leftside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_LeftSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10985e30 // FUNCTION: SHH360 0x82cf26c0





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10985e90 // FUNCTION: SHH360 0x82cf26f8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10985eb0 // FUNCTION: SHH360 0x82cf2700


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x10985ee0 // FUNCTION: SHH360 0x82cf2748
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10985f00 // FUNCTION: SHH360 0x82cf2750

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_HeadR, char_script_Feral, TFrameRangeCondition condition(30, -1, -1), ) // FUNCTION: SHH 0x10985fe0 // FUNCTION: SHH360 0x82cf27f0
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_HeadR, char_script_Feral) // FUNCTION: SHH 0x10986000 // FUNCTION: SHH360 0x82cf27f8

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_HeadR) // FUNCTION: SHH360 0x82cfaf38



short sq_idx_FRL_R4_BodyF;
SCRIPT_SEQUENCE(seq_FRL_R4_BodyF, char_script_Feral, "FRL_R4_BodyF", sq_idx_FRL_R4_BodyF) // FUNCTION: SHH 0x10986030 // FUNCTION: SHH360 0x82cfaf88

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_BodyF) // FUNCTION: SHH 0x10986080 // FUNCTION: SHH360 0x82cf69e8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Butt_Up";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_BodyF) // FUNCTION: SHH 0x109860c0 // FUNCTION: SHH360 0x82cf6a20
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109862e0 // FUNCTION: SHH360 0x82cf2800



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10986300 // FUNCTION: SHH360 0x82cf2808
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10986320 // FUNCTION: SHH360 0x82cf2818
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10986340 // FUNCTION: SHH360 0x82cf2828





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x109863a0 // FUNCTION: SHH360 0x82cf2860
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x109863c0 // FUNCTION: SHH360 0x82cf2868


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TFrameRangeCondition condition(6, 53, -1), ) // FUNCTION: SHH 0x109863f0 // FUNCTION: SHH360 0x82cf28b0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TFrameRangeCondition condition(54, 54, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10986410 // FUNCTION: SHH360 0x82cf28b8

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyF, char_script_Feral, TFrameRangeCondition condition(55, -1, -1), ) // FUNCTION: SHH 0x109864f0 // FUNCTION: SHH360 0x82cf2958
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_BodyF, char_script_Feral) // FUNCTION: SHH 0x10986510 // FUNCTION: SHH360 0x82cf2960

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_BodyF) // FUNCTION: SHH360 0x82cfaff0



short sq_idx_FRL_R4_BodyB;
SCRIPT_SEQUENCE(seq_FRL_R4_BodyB, char_script_Feral, "FRL_R4_BodyB", sq_idx_FRL_R4_BodyB) // FUNCTION: SHH 0x10986540 // FUNCTION: SHH360 0x82cfb040

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_BodyB) // FUNCTION: SHH 0x10986590 // FUNCTION: SHH360 0x82cf6c20
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Mid_Down";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_BodyB) // FUNCTION: SHH 0x109865d0 // FUNCTION: SHH360 0x82cf6c58
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109867f0 // FUNCTION: SHH360 0x82cf2968



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10986810 // FUNCTION: SHH360 0x82cf2970
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10986830 // FUNCTION: SHH360 0x82cf2980
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10986850 // FUNCTION: SHH360 0x82cf2990





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x109868b0 // FUNCTION: SHH360 0x82cf29c8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x109868d0 // FUNCTION: SHH360 0x82cf29d0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TFrameRangeCondition condition(6, 81, -1), ) // FUNCTION: SHH 0x10986900 // FUNCTION: SHH360 0x82cf2a18
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TFrameRangeCondition condition(82, 82, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10986920 // FUNCTION: SHH360 0x82cf2a20

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyB, char_script_Feral, TFrameRangeCondition condition(83, -1, -1), ) // FUNCTION: SHH 0x10986a00 // FUNCTION: SHH360 0x82cf2ac0
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_BodyB, char_script_Feral) // FUNCTION: SHH 0x10986a20 // FUNCTION: SHH360 0x82cf2ac8

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_BodyB) // FUNCTION: SHH360 0x82cfb0a8



short sq_idx_FRL_R4_BodyL;
SCRIPT_SEQUENCE(seq_FRL_R4_BodyL, char_script_Feral, "FRL_R4_BodyL", sq_idx_FRL_R4_BodyL) // FUNCTION: SHH 0x10986a50 // FUNCTION: SHH360 0x82cfb0f8

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_BodyL) // FUNCTION: SHH 0x10986aa0 // FUNCTION: SHH360 0x82cf6e58
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Mid_Left";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_BodyL) // FUNCTION: SHH 0x10986ae0 // FUNCTION: SHH360 0x82cf6e90
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10986d00 // FUNCTION: SHH360 0x82cf2ad0



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10986d20 // FUNCTION: SHH360 0x82cf2ad8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10986d40 // FUNCTION: SHH360 0x82cf2ae8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10986d60 // FUNCTION: SHH360 0x82cf2af8





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10986dc0 // FUNCTION: SHH360 0x82cf2b30
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10986de0 // FUNCTION: SHH360 0x82cf2b38


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TFrameRangeCondition condition(6, 41, -1), ) // FUNCTION: SHH 0x10986e10 // FUNCTION: SHH360 0x82cf2b80
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TFrameRangeCondition condition(42, 42, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10986e30 // FUNCTION: SHH360 0x82cf2b88

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyL, char_script_Feral, TFrameRangeCondition condition(43, -1, -1), ) // FUNCTION: SHH 0x10986f10 // FUNCTION: SHH360 0x82cf2c28
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_BodyL, char_script_Feral) // FUNCTION: SHH 0x10986f30 // FUNCTION: SHH360 0x82cf2c30

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_BodyL) // FUNCTION: SHH360 0x82cfb160



short sq_idx_FRL_R4_BodyR;
SCRIPT_SEQUENCE(seq_FRL_R4_BodyR, char_script_Feral, "FRL_R4_BodyR", sq_idx_FRL_R4_BodyR) // FUNCTION: SHH 0x10986f60 // FUNCTION: SHH360 0x82cfb1b0

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_BodyR) // FUNCTION: SHH 0x10986fb0 // FUNCTION: SHH360 0x82cf7090
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Mid_Right";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_BodyR) // FUNCTION: SHH 0x10986ff0 // FUNCTION: SHH360 0x82cf70c8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10987210 // FUNCTION: SHH360 0x82cf2c38



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10987230 // FUNCTION: SHH360 0x82cf2c40
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10987250 // FUNCTION: SHH360 0x82cf2c50
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Leftside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_LeftSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10987270 // FUNCTION: SHH360 0x82cf2c60





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x109872d0 // FUNCTION: SHH360 0x82cf2c98
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x109872f0 // FUNCTION: SHH360 0x82cf2ca0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TFrameRangeCondition condition(6, 41, -1), ) // FUNCTION: SHH 0x10987320 // FUNCTION: SHH360 0x82cf2ce8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TFrameRangeCondition condition(42, 42, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10987340 // FUNCTION: SHH360 0x82cf2cf0

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_BodyR, char_script_Feral, TFrameRangeCondition condition(43, -1, -1), ) // FUNCTION: SHH 0x10987420 // FUNCTION: SHH360 0x82cf2d90
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_BodyR, char_script_Feral) // FUNCTION: SHH 0x10987440 // FUNCTION: SHH360 0x82cf2d98

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_BodyR) // FUNCTION: SHH360 0x82cfb218



short sq_idx_FRL_R4_OnGround_Left;
SCRIPT_SEQUENCE(seq_FRL_R4_OnGround_Left, char_script_Feral, "FRL_R4_OnGround_Left", sq_idx_FRL_R4_OnGround_Left) // FUNCTION: SHH 0x10987470 // FUNCTION: SHH360 0x82cfb268

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_OnGround_Left) // FUNCTION: SHH 0x109874c0 // FUNCTION: SHH360 0x82cf72c8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "FRL_R4_OnLeftSide";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_OnGround_Left) // FUNCTION: SHH 0x10987510 // FUNCTION: SHH360 0x82cf7308
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109875f0 // FUNCTION: SHH360 0x82cf2da0

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10987610 // FUNCTION: SHH360 0x82cf2da8

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10987630 // FUNCTION: SHH360 0x82cf2db0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_FRL_LeftSide_Recovery, 0, 10, false);) // FUNCTION: SHH 0x10987650 // FUNCTION: SHH360 0x82cf2db8


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Left, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10987680 // FUNCTION: SHH360 0x82cf2dd8
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_OnGround_Left, char_script_Feral) // FUNCTION: SHH 0x109876a0 // FUNCTION: SHH360 0x82cf2de0

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_OnGround_Left) // FUNCTION: SHH360 0x82cfb2d0



short sq_idx_FRL_R4_OnGround_Right;
SCRIPT_SEQUENCE(seq_FRL_R4_OnGround_Right, char_script_Feral, "FRL_R4_OnGround_Right", sq_idx_FRL_R4_OnGround_Right) // FUNCTION: SHH 0x109876d0 // FUNCTION: SHH360 0x82cfb320

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_OnGround_Right) // FUNCTION: SHH 0x10987720 // FUNCTION: SHH360 0x82cf73f8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "FRL_R4_OnRightSide";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_OnGround_Right) // FUNCTION: SHH 0x10987770 // FUNCTION: SHH360 0x82cf7438
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10987850 // FUNCTION: SHH360 0x82cf2de8

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10987870 // FUNCTION: SHH360 0x82cf2df0

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10987890 // FUNCTION: SHH360 0x82cf2df8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_FRL_RightSide_Recovery, 0, 10, false);) // FUNCTION: SHH 0x109878b0 // FUNCTION: SHH360 0x82cf2e00


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_OnGround_Right, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109878e0 // FUNCTION: SHH360 0x82cf2e20
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_OnGround_Right, char_script_Feral) // FUNCTION: SHH 0x10987900 // FUNCTION: SHH360 0x82cf2e28


SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_OnGround_Right) // FUNCTION: SHH360 0x82cfb388


short sq_idx_FRL_LeftSide_Ground;
SCRIPT_SEQUENCE(seq_FRL_LeftSide_Ground, char_script_Feral, "FRL_LeftSide_Ground", sq_idx_FRL_LeftSide_Ground) // FUNCTION: SHH 0x10987930 // FUNCTION: SHH360 0x82cfb3d8

SCRIPT_SEQUENCE_INIT(seq_FRL_LeftSide_Ground) // FUNCTION: SHH 0x10987980 // FUNCTION: SHH360 0x82cf7528
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "FRL_OnLeftSide_Twitch";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_FRL_LeftSide_Ground) // FUNCTION: SHH 0x109879e0 // FUNCTION: SHH360 0x82cf7578
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10987a80 // FUNCTION: SHH360 0x82cf2e30
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_FRL_LeftSide_Ground_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10987aa0 // FUNCTION: SHH360 0x82cf2e38


	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10987ad0 // FUNCTION: SHH360 0x82cf2e58
SCRIPT_SEQUENCE_TICK(seq_FRL_LeftSide_Ground, char_script_Feral) // FUNCTION: SHH 0x10987af0 // FUNCTION: SHH360 0x82cf2e60

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_LeftSide_Ground) // FUNCTION: SHH360 0x82cfb440



short sq_idx_FRL_LeftSide_Ground_Stunned;
SCRIPT_SEQUENCE(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral, "FRL_LeftSide_Ground_Stunned", sq_idx_FRL_LeftSide_Ground_Stunned) // FUNCTION: SHH 0x10987b20 // FUNCTION: SHH360 0x82cfb490

SCRIPT_SEQUENCE_INIT(seq_FRL_LeftSide_Ground_Stunned) // FUNCTION: SHH 0x10987b70 // FUNCTION: SHH360 0x82cf7638
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "FRL_OnLeftSide_Twitch";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_FRL_LeftSide_Ground_Stunned) // FUNCTION: SHH 0x10987bd0 // FUNCTION: SHH360 0x82cf7688
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10987cb0 // FUNCTION: SHH360 0x82cf2e68
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_Feral_Leftside_Death, 0, 10, false); }) // FUNCTION: SHH 0x10987cd0 // FUNCTION: SHH360 0x82cf2e70




	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10987d10 // FUNCTION: SHH360 0x82cf2ed0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Blend(sq_idx_FRL_LeftSide_Recovery, 0, 10, false);

		c.Stun_Change(60.0f);) // FUNCTION: SHH 0x10987d30 // FUNCTION: SHH360 0x82cf2ed8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10987d70 // FUNCTION: SHH360 0x82cf2f30
SCRIPT_SEQUENCE_TICK(seq_FRL_LeftSide_Ground_Stunned, char_script_Feral) // FUNCTION: SHH 0x10987d90 // FUNCTION: SHH360 0x82cf2f38

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_LeftSide_Ground_Stunned) // FUNCTION: SHH360 0x82cfb4f8


short sq_idx_FRL_LeftSide_Recovery;
SCRIPT_SEQUENCE(seq_FRL_LeftSide_Recovery, char_script_Feral, "FRL_LeftSide_Recovery", sq_idx_FRL_LeftSide_Recovery) // FUNCTION: SHH 0x10987dc0 // FUNCTION: SHH360 0x82cfb548

SCRIPT_SEQUENCE_INIT(seq_FRL_LeftSide_Recovery) // FUNCTION: SHH 0x10987e10 // FUNCTION: SHH360 0x82cf7778
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_OnLeftSide_Recovery";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_LeftSide_Recovery) // FUNCTION: SHH 0x10987e60 // FUNCTION: SHH360 0x82cf77b8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10987fe0 // FUNCTION: SHH360 0x82cf2f40

	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10988000 // FUNCTION: SHH360 0x82cf2f48

	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10988020 // FUNCTION: SHH360 0x82cf2f50
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10988040 // FUNCTION: SHH360 0x82cf2f58


	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10988070 // FUNCTION: SHH360 0x82cf2f68
	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TFrameRangeCondition condition(30, 30, 0), c.CurSequence_SetCategory(14, false, -1);) // FUNCTION: SHH 0x10988090 // FUNCTION: SHH360 0x82cf2f70


	SCRIPT_SEQUENCE_EVENT(seq_FRL_LeftSide_Recovery, char_script_Feral, TFrameRangeCondition condition(31, 62, -1), ) // FUNCTION: SHH 0x109880c0 // FUNCTION: SHH360 0x82cf2f88
SCRIPT_SEQUENCE_TICK(seq_FRL_LeftSide_Recovery, char_script_Feral) // FUNCTION: SHH 0x109880e0 // FUNCTION: SHH360 0x82cf2f90

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_LeftSide_Recovery) // FUNCTION: SHH360 0x82cfb5b0



short sq_idx_FRL_RightSide_Ground;
SCRIPT_SEQUENCE(seq_FRL_RightSide_Ground, char_script_Feral, "FRL_RightSide_Ground", sq_idx_FRL_RightSide_Ground) // FUNCTION: SHH 0x10988110 // FUNCTION: SHH360 0x82cfb600

SCRIPT_SEQUENCE_INIT(seq_FRL_RightSide_Ground) // FUNCTION: SHH 0x10988160 // FUNCTION: SHH360 0x82cf7928
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "FRL_OnRightSide_Twitch";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_FRL_RightSide_Ground) // FUNCTION: SHH 0x109881c0 // FUNCTION: SHH360 0x82cf7978
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109882a0 // FUNCTION: SHH360 0x82cf2f98
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); }) // FUNCTION: SHH 0x109882c0 // FUNCTION: SHH360 0x82cf2fa0




	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10988300 // FUNCTION: SHH360 0x82cf3000
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_FRL_RightSide_Ground_Stunned, 0, 10, false);) // FUNCTION: SHH 0x10988320 // FUNCTION: SHH360 0x82cf3008


	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10988350 // FUNCTION: SHH360 0x82cf3028
SCRIPT_SEQUENCE_TICK(seq_FRL_RightSide_Ground, char_script_Feral) // FUNCTION: SHH 0x10988370 // FUNCTION: SHH360 0x82cf3030

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_RightSide_Ground) // FUNCTION: SHH360 0x82cfb668



short sq_idx_FRL_RightSide_Ground_Stunned;
SCRIPT_SEQUENCE(seq_FRL_RightSide_Ground_Stunned, char_script_Feral, "FRL_RightSide_Ground_Stunned", sq_idx_FRL_RightSide_Ground_Stunned) // FUNCTION: SHH 0x109883a0 // FUNCTION: SHH360 0x82cfb6b8

SCRIPT_SEQUENCE_INIT(seq_FRL_RightSide_Ground_Stunned) // FUNCTION: SHH 0x109883f0 // FUNCTION: SHH360 0x82cf7a68
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_stunned);
	m_animName = "FRL_OnRightSide_Twitch";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_FRL_RightSide_Ground_Stunned) // FUNCTION: SHH 0x10988450 // FUNCTION: SHH360 0x82cf7ab8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground_Stunned, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10988530 // FUNCTION: SHH360 0x82cf3038
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Health_GetPoints() <= 0.0f) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); }) // FUNCTION: SHH 0x10988550 // FUNCTION: SHH360 0x82cf3040




	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x10988590 // FUNCTION: SHH360 0x82cf30a0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground_Stunned, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Blend(sq_idx_FRL_RightSide_Recovery, 0, 10, false);

		c.Stun_Change(60.0f);) // FUNCTION: SHH 0x109885b0 // FUNCTION: SHH360 0x82cf30a8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Ground_Stunned, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109885f0 // FUNCTION: SHH360 0x82cf3100
SCRIPT_SEQUENCE_TICK(seq_FRL_RightSide_Ground_Stunned, char_script_Feral) // FUNCTION: SHH 0x10988610 // FUNCTION: SHH360 0x82cf3108

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_RightSide_Ground_Stunned) // FUNCTION: SHH360 0x82cfb720


short sq_idx_FRL_RightSide_Recovery;
SCRIPT_SEQUENCE(seq_FRL_RightSide_Recovery, char_script_Feral, "FRL_RightSide_Recovery", sq_idx_FRL_RightSide_Recovery) // FUNCTION: SHH 0x10988640 // FUNCTION: SHH360 0x82cfb770

SCRIPT_SEQUENCE_INIT(seq_FRL_RightSide_Recovery) // FUNCTION: SHH 0x10988690 // FUNCTION: SHH360 0x82cf7ba8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "FRL_OnRightSide_Recovery";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_RightSide_Recovery) // FUNCTION: SHH 0x109886e0 // FUNCTION: SHH360 0x82cf7be8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Recovery, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10988820 // FUNCTION: SHH360 0x82cf3110
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Recovery, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10988840 // FUNCTION: SHH360 0x82cf3118


	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Recovery, char_script_Feral, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10988870 // FUNCTION: SHH360 0x82cf3128
	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Recovery, char_script_Feral, TFrameRangeCondition condition(30, 30, 0), c.CurSequence_SetCategory(17, false, -1);) // FUNCTION: SHH 0x10988890 // FUNCTION: SHH360 0x82cf3130


	SCRIPT_SEQUENCE_EVENT(seq_FRL_RightSide_Recovery, char_script_Feral, TFrameRangeCondition condition(31, 62, -1), ) // FUNCTION: SHH 0x109888c0 // FUNCTION: SHH360 0x82cf3148
SCRIPT_SEQUENCE_TICK(seq_FRL_RightSide_Recovery, char_script_Feral) // FUNCTION: SHH 0x109888e0 // FUNCTION: SHH360 0x82cf3150

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_RightSide_Recovery) // FUNCTION: SHH360 0x82cfb7d8



short sq_idx_FRL_R4_InAir_Front;
SCRIPT_SEQUENCE(seq_FRL_R4_InAir_Front, char_script_Feral, "FRL_R4_InAir_Front", sq_idx_FRL_R4_InAir_Front) // FUNCTION: SHH 0x10988910 // FUNCTION: SHH360 0x82cfb828

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_InAir_Front) // FUNCTION: SHH 0x10988960 // FUNCTION: SHH360 0x82cf7d28
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_InAir_HeadF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_InAir_Front) // FUNCTION: SHH 0x109889a0 // FUNCTION: SHH360 0x82cf7d60
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10988bc0 // FUNCTION: SHH360 0x82cf3158




	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10988be0 // FUNCTION: SHH360 0x82cf3160



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10988c00 // FUNCTION: SHH360 0x82cf3170
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10988c20 // FUNCTION: SHH360 0x82cf3180






	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10988c80 // FUNCTION: SHH360 0x82cf31b8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10988ca0 // FUNCTION: SHH360 0x82cf31c0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TFrameRangeCondition condition(6, 32, -1), ) // FUNCTION: SHH 0x10988cd0 // FUNCTION: SHH360 0x82cf3208
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TFrameRangeCondition condition(33, 33, 0),
		c.CurSequence_SetCategory(17, true, -1);) // FUNCTION: SHH 0x10988cf0 // FUNCTION: SHH360 0x82cf3210

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front, char_script_Feral, TFrameRangeCondition condition(34, -1, -1), ) // FUNCTION: SHH 0x10988d20 // FUNCTION: SHH360 0x82cf3228
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_InAir_Front, char_script_Feral) // FUNCTION: SHH 0x10988d40 // FUNCTION: SHH360 0x82cf3230
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_InAir_Front) // FUNCTION: SHH360 0x82cfb890




short sq_idx_FRL_R4_InAir_Knife_Ender;
SCRIPT_SEQUENCE(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, "FRL_R4_InAir_Knife_Ender", sq_idx_FRL_R4_InAir_Knife_Ender) // FUNCTION: SHH 0x10988d80 // FUNCTION: SHH360 0x82cfb8e0

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_InAir_Knife_Ender) // FUNCTION: SHH 0x10988dd0 // FUNCTION: SHH360 0x82cf7f60
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_InAir_Knife_Ender";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_InAir_Knife_Ender) // FUNCTION: SHH 0x10988e10 // FUNCTION: SHH360 0x82cf7f98
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10989030 // FUNCTION: SHH360 0x82cf3270
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),




		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10989050 // FUNCTION: SHH360 0x82cf3278
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10989070 // FUNCTION: SHH360 0x82cf3288
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10989090 // FUNCTION: SHH360 0x82cf3298





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x109890f0 // FUNCTION: SHH360 0x82cf32d0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x10989110 // FUNCTION: SHH360 0x82cf32d8


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TFrameRangeCondition condition(6, 21, -1), ) // FUNCTION: SHH 0x10989140 // FUNCTION: SHH360 0x82cf3320
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TFrameRangeCondition condition(22, 22, 0), c.CurSequence_SetCategory(17, true, -1);) // FUNCTION: SHH 0x10989160 // FUNCTION: SHH360 0x82cf3328

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral, TFrameRangeCondition condition(23, -1, -1), ) // FUNCTION: SHH 0x10989190 // FUNCTION: SHH360 0x82cf3340
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_InAir_Knife_Ender, char_script_Feral) // FUNCTION: SHH 0x109891b0 // FUNCTION: SHH360 0x82cf3348
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_InAir_Knife_Ender) // FUNCTION: SHH360 0x82cfb948


short sq_idx_FRL_R4_InAir_Front_Splat;
SCRIPT_SEQUENCE(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, "FRL_R4_InAir_Front_Splat", sq_idx_FRL_R4_InAir_Front_Splat) // FUNCTION: SHH 0x109891f0 // FUNCTION: SHH360 0x82cfb998

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_InAir_Front_Splat) // FUNCTION: SHH 0x10989240 // FUNCTION: SHH360 0x82cf8198
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_InAir_FDown";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_InAir_Front_Splat) // FUNCTION: SHH 0x10989280 // FUNCTION: SHH360 0x82cf81d0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10989400 // FUNCTION: SHH360 0x82cf3388
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),




		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10989420 // FUNCTION: SHH360 0x82cf3390
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10989440 // FUNCTION: SHH360 0x82cf33a0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x10989460 // FUNCTION: SHH360 0x82cf33b0





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x109894c0 // FUNCTION: SHH360 0x82cf33e8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TFrameRangeCondition condition(11, 11, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x109894e0 // FUNCTION: SHH360 0x82cf33f0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Front_Splat, char_script_Feral, TFrameRangeCondition condition(12, -1, -1), ) // FUNCTION: SHH 0x10989510 // FUNCTION: SHH360 0x82cf3438
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_InAir_Front_Splat, char_script_Feral) // FUNCTION: SHH 0x10989530 // FUNCTION: SHH360 0x82cf3440
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_InAir_Front_Splat) // FUNCTION: SHH360 0x82cfba00



short sq_idx_FRL_R2_InAir_Front;
SCRIPT_SEQUENCE(seq_FRL_R2_InAir_Front, char_script_Feral, "FRL_R2_InAir_Front", sq_idx_FRL_R2_InAir_Front) // FUNCTION: SHH 0x10989570 // FUNCTION: SHH360 0x82cfba50

SCRIPT_SEQUENCE_INIT(seq_FRL_R2_InAir_Front) // FUNCTION: SHH 0x109895c0 // FUNCTION: SHH360 0x82cf8340
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R2_InAir_HeadF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_InAir_Front) // FUNCTION: SHH 0x10989600 // FUNCTION: SHH360 0x82cf8378
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Front, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x109896e0 // FUNCTION: SHH360 0x82cf3480
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Front, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_ScaleMyGravity(0.0f); c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x10989700 // FUNCTION: SHH360 0x82cf3488






	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Front, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f); c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10989750 // FUNCTION: SHH360 0x82cf34e8






	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Front, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10989780 // FUNCTION: SHH360 0x82cf3528


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Front, char_script_Feral, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x109897b0 // FUNCTION: SHH360 0x82cf3538
SCRIPT_SEQUENCE_TICK(seq_FRL_R2_InAir_Front, char_script_Feral) // FUNCTION: SHH 0x109897d0 // FUNCTION: SHH360 0x82cf3540
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_InAir_Front) // FUNCTION: SHH360 0x82cfbab8


short sq_idx_FRL_R2_InAir_Left;
SCRIPT_SEQUENCE(seq_FRL_R2_InAir_Left, char_script_Feral, "FRL_R2_InAir_Left", sq_idx_FRL_R2_InAir_Left) // FUNCTION: SHH 0x10989810 // FUNCTION: SHH360 0x82cfbb08

SCRIPT_SEQUENCE_INIT(seq_FRL_R2_InAir_Left) // FUNCTION: SHH 0x10989860 // FUNCTION: SHH360 0x82cf8470
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R2_InAir_HeadFL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_InAir_Left) // FUNCTION: SHH 0x109898a0 // FUNCTION: SHH360 0x82cf84a8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10989980 // FUNCTION: SHH360 0x82cf3580



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x109899a0 // FUNCTION: SHH360 0x82cf3588


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),


		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x109899e0 // FUNCTION: SHH360 0x82cf35b0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10989a00 // FUNCTION: SHH360 0x82cf35b8


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Left, char_script_Feral, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10989a30 // FUNCTION: SHH360 0x82cf35c8
SCRIPT_SEQUENCE_TICK(seq_FRL_R2_InAir_Left, char_script_Feral) // FUNCTION: SHH 0x10989a50 // FUNCTION: SHH360 0x82cf35d0
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_InAir_Left) // FUNCTION: SHH360 0x82cfbb70



short sq_idx_FRL_R2_InAir_Right;
SCRIPT_SEQUENCE(seq_FRL_R2_InAir_Right, char_script_Feral, "FRL_R2_InAir_Right", sq_idx_FRL_R2_InAir_Right) // FUNCTION: SHH 0x10989a90 // FUNCTION: SHH360 0x82cfbbc0

SCRIPT_SEQUENCE_INIT(seq_FRL_R2_InAir_Right) // FUNCTION: SHH 0x10989ae0 // FUNCTION: SHH360 0x82cf85a0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R2_InAir_HeadFR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R2_InAir_Right) // FUNCTION: SHH 0x10989b20 // FUNCTION: SHH360 0x82cf85d8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10989c00 // FUNCTION: SHH360 0x82cf3610



	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x10989c20 // FUNCTION: SHH360 0x82cf3618


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),


		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10989c60 // FUNCTION: SHH360 0x82cf3640


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10989c80 // FUNCTION: SHH360 0x82cf3648


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R2_InAir_Right, char_script_Feral, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10989cb0 // FUNCTION: SHH360 0x82cf3658
SCRIPT_SEQUENCE_TICK(seq_FRL_R2_InAir_Right, char_script_Feral) // FUNCTION: SHH 0x10989cd0 // FUNCTION: SHH360 0x82cf3660
	c.Anim_Translate(true, false, true);
	c.Anim_Translate(true, false, false);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R2_InAir_Right) // FUNCTION: SHH360 0x82cfbc28



short sq_idx_FRL_R4_InAir_Left;
SCRIPT_SEQUENCE(seq_FRL_R4_InAir_Left, char_script_Feral, "FRL_R4_InAir_Left", sq_idx_FRL_R4_InAir_Left) // FUNCTION: SHH 0x10989d20 // FUNCTION: SHH360 0x82cfbc78

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_InAir_Left) // FUNCTION: SHH 0x10989d70 // FUNCTION: SHH360 0x82cf86d0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_InAir_HeadFL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_InAir_Left) // FUNCTION: SHH 0x10989db0 // FUNCTION: SHH360 0x82cf8708
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x10989fd0 // FUNCTION: SHH360 0x82cf36b8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),




		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10989ff0 // FUNCTION: SHH360 0x82cf36c0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x1098a010 // FUNCTION: SHH360 0x82cf36d0
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x1098a030 // FUNCTION: SHH360 0x82cf36e0





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x1098a090 // FUNCTION: SHH360 0x82cf3718
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x1098a0b0 // FUNCTION: SHH360 0x82cf3720


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TFrameRangeCondition condition(6, 17, -1), ) // FUNCTION: SHH 0x1098a0e0 // FUNCTION: SHH360 0x82cf3768
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TFrameRangeCondition condition(18, 18, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x1098a100 // FUNCTION: SHH360 0x82cf3770

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Left, char_script_Feral, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x1098a1e0 // FUNCTION: SHH360 0x82cf3810
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_InAir_Left, char_script_Feral) // FUNCTION: SHH 0x1098a200 // FUNCTION: SHH360 0x82cf3818
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_InAir_Left) // FUNCTION: SHH360 0x82cfbce0



short sq_idx_FRL_R4_InAir_Right;
SCRIPT_SEQUENCE(seq_FRL_R4_InAir_Right, char_script_Feral, "FRL_R4_InAir_Right", sq_idx_FRL_R4_InAir_Right) // FUNCTION: SHH 0x1098a240 // FUNCTION: SHH360 0x82cfbd30

SCRIPT_SEQUENCE_INIT(seq_FRL_R4_InAir_Right) // FUNCTION: SHH 0x1098a290 // FUNCTION: SHH360 0x82cf8908
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_InAir_HeadFR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_FRL_R4_InAir_Right) // FUNCTION: SHH 0x1098a2d0 // FUNCTION: SHH360 0x82cf8940
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098a4f0 // FUNCTION: SHH360 0x82cf3858
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),




		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098a510 // FUNCTION: SHH360 0x82cf3860
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),




		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x1098a530 // FUNCTION: SHH360 0x82cf3870
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Leftside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_LeftSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x1098a550 // FUNCTION: SHH360 0x82cf3880





	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x1098a5b0 // FUNCTION: SHH360 0x82cf38b8
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x1098a5d0 // FUNCTION: SHH360 0x82cf38c0


	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TFrameRangeCondition condition(6, 13, -1), ) // FUNCTION: SHH 0x1098a600 // FUNCTION: SHH360 0x82cf3908
	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TFrameRangeCondition condition(14, 14, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x1098a620 // FUNCTION: SHH360 0x82cf3910

	SCRIPT_SEQUENCE_EVENT(seq_FRL_R4_InAir_Right, char_script_Feral, TFrameRangeCondition condition(15, -1, -1), ) // FUNCTION: SHH 0x1098a700 // FUNCTION: SHH360 0x82cf39b0
SCRIPT_SEQUENCE_TICK(seq_FRL_R4_InAir_Right, char_script_Feral) // FUNCTION: SHH 0x1098a720 // FUNCTION: SHH360 0x82cf39b8
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_FRL_R4_InAir_Right) // FUNCTION: SHH360 0x82cfbd98




short sq_idx_Feral_Death;
SCRIPT_SEQUENCE(seq_Feral_Death, char_script_Feral, "Feral_Death", sq_idx_Feral_Death) // FUNCTION: SHH 0x1098a760 // FUNCTION: SHH360 0x82cfbde8

SCRIPT_SEQUENCE_INIT(seq_Feral_Death) // FUNCTION: SHH 0x1098a7b0 // FUNCTION: SHH360 0x82cf8b40
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Head_Up";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Death) // FUNCTION: SHH 0x1098a800 // FUNCTION: SHH360 0x82cf8b80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098a980 // FUNCTION: SHH360 0x82cf39f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, true, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x1098a9a0 // FUNCTION: SHH360 0x82cf3a00


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) // FUNCTION: SHH 0x1098a9e0 // FUNCTION: SHH360 0x82cf3a28



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x1098aa00 // FUNCTION: SHH360 0x82cf3a30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x1098aa20 // FUNCTION: SHH360 0x82cf3a38


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TFrameRangeCondition condition(18, 18, 0), ) // FUNCTION: SHH 0x1098aa40 // FUNCTION: SHH360 0x82cf3a40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Death, char_script_Feral, TFrameRangeCondition condition(19, -1, -1), ) // FUNCTION: SHH 0x1098aa60 // FUNCTION: SHH360 0x82cf3a48
SCRIPT_SEQUENCE_TICK(seq_Feral_Death, char_script_Feral) // FUNCTION: SHH 0x1098aa80 // FUNCTION: SHH360 0x82cf3a50

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Death) // FUNCTION: SHH360 0x82cfbe50



short sq_idx_Feral_DefaultDeath;
SCRIPT_SEQUENCE(seq_Feral_DefaultDeath, char_script_Feral, "Feral_DefaultDeath", sq_idx_Feral_DefaultDeath) // FUNCTION: SHH 0x1098aab0 // FUNCTION: SHH360 0x82cfbea0

SCRIPT_SEQUENCE_INIT(seq_Feral_DefaultDeath) // FUNCTION: SHH 0x1098ab00 // FUNCTION: SHH360 0x82cf8cf0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Head_Up";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_DefaultDeath) // FUNCTION: SHH 0x1098ab40 // FUNCTION: SHH360 0x82cf8d28
	SCRIPT_SEQUENCE_EVENT(seq_Feral_DefaultDeath, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098ab80 // FUNCTION: SHH360 0x82cf3a58
SCRIPT_SEQUENCE_TICK(seq_Feral_DefaultDeath, char_script_Feral) // FUNCTION: SHH 0x1098aba0 // FUNCTION: SHH360 0x82cf3a60

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_DefaultDeath) // FUNCTION: SHH360 0x82cfbf08



short sq_idx_Feral_Leftside_Death;
SCRIPT_SEQUENCE(seq_Feral_Leftside_Death, char_script_Feral, "Feral_Leftside_Death", sq_idx_Feral_Leftside_Death) // FUNCTION: SHH 0x1098abd0 // FUNCTION: SHH360 0x82cfbf58

SCRIPT_SEQUENCE_INIT(seq_Feral_Leftside_Death) // FUNCTION: SHH 0x1098ac20 // FUNCTION: SHH360 0x82cf8d78
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_OnLeftSide_Death";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Leftside_Death) // FUNCTION: SHH 0x1098ac60 // FUNCTION: SHH360 0x82cf8db0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Leftside_Death, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098ace0 // FUNCTION: SHH360 0x82cf3a68
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Leftside_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bPlayOnGroundDeath = false;

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098ad00 // FUNCTION: SHH360 0x82cf3a70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Leftside_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x1098ad30 // FUNCTION: SHH360 0x82cf3a88
SCRIPT_SEQUENCE_TICK(seq_Feral_Leftside_Death, char_script_Feral) // FUNCTION: SHH 0x1098ad50 // FUNCTION: SHH360 0x82cf3a98

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Leftside_Death) // FUNCTION: SHH360 0x82cfbfc0


short sq_idx_Feral_Rightside_Death;
SCRIPT_SEQUENCE(seq_Feral_Rightside_Death, char_script_Feral, "Feral_Rightside_Death", sq_idx_Feral_Rightside_Death) // FUNCTION: SHH 0x1098ad80 // FUNCTION: SHH360 0x82cfc010

SCRIPT_SEQUENCE_INIT(seq_Feral_Rightside_Death) // FUNCTION: SHH 0x1098add0 // FUNCTION: SHH360 0x82cf8e38
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_OnRightSide_Death";

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Rightside_Death) // FUNCTION: SHH 0x1098ae10 // FUNCTION: SHH360 0x82cf8e70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Rightside_Death, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098ae90 // FUNCTION: SHH360 0x82cf3aa0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Rightside_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bPlayOnGroundDeath = false;

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098aeb0 // FUNCTION: SHH360 0x82cf3aa8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Rightside_Death, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x1098aee0 // FUNCTION: SHH360 0x82cf3ac0

SCRIPT_SEQUENCE_TICK(seq_Feral_Rightside_Death, char_script_Feral) // FUNCTION: SHH 0x1098af00 // FUNCTION: SHH360 0x82cf3ad0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Rightside_Death) // FUNCTION: SHH360 0x82cfc078


short sq_idx_Feral_R4_FacePlant;
SCRIPT_SEQUENCE(seq_Feral_R4_FacePlant, char_script_Feral, "Feral_R4_FacePlant", sq_idx_Feral_R4_FacePlant) // FUNCTION: SHH 0x1098af30 // FUNCTION: SHH360 0x82cfc0c8

SCRIPT_SEQUENCE_INIT(seq_Feral_R4_FacePlant) // FUNCTION: SHH 0x1098af80 // FUNCTION: SHH360 0x82cf8ef8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Running_FacePlantL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_R4_FacePlant) // FUNCTION: SHH 0x1098afc0 // FUNCTION: SHH360 0x82cf8f30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098b290 // FUNCTION: SHH360 0x82cf3ad8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(5, 0.0f, 0.0f, 0, false, 536870912);

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098b2b0 // FUNCTION: SHH360 0x82cf3ae0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x1098b2f0 // FUNCTION: SHH360 0x82cf3b38



	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Leftside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_LeftSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x1098b320 // FUNCTION: SHH360 0x82cf3b50





	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x1098b380 // FUNCTION: SHH360 0x82cf3b88
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x1098b3a0 // FUNCTION: SHH360 0x82cf3b90


	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x1098b3d0 // FUNCTION: SHH360 0x82cf3bd8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x1098b3f0 // FUNCTION: SHH360 0x82cf3be0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(30, 39, -1), ) // FUNCTION: SHH 0x1098b4d0 // FUNCTION: SHH360 0x82cf3c80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(40, 40, 0), c.CurSequence_SetCategory(14, true, -1);) // FUNCTION: SHH 0x1098b4f0 // FUNCTION: SHH360 0x82cf3c88

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_FacePlant, char_script_Feral, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x1098b520 // FUNCTION: SHH360 0x82cf3ca0
SCRIPT_SEQUENCE_TICK(seq_Feral_R4_FacePlant, char_script_Feral) // FUNCTION: SHH 0x1098b540 // FUNCTION: SHH360 0x82cf3ca8
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_R4_FacePlant) // FUNCTION: SHH360 0x82cfc130



short sq_idx_Feral_R4_TumbleR;
SCRIPT_SEQUENCE(seq_Feral_R4_TumbleR, char_script_Feral, "Feral_R4_TumbleR", sq_idx_Feral_R4_TumbleR) // FUNCTION: SHH 0x1098b580 // FUNCTION: SHH360 0x82cfc180

SCRIPT_SEQUENCE_INIT(seq_Feral_R4_TumbleR) // FUNCTION: SHH 0x1098b5d0 // FUNCTION: SHH360 0x82cf91c8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Running_TumbleR";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_R4_TumbleR) // FUNCTION: SHH 0x1098b610 // FUNCTION: SHH360 0x82cf9200
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098b8e0 // FUNCTION: SHH360 0x82cf3ce8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(5, 0.0f, 0.0f, 0, false, 536870912);

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098b900 // FUNCTION: SHH360 0x82cf3cf0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x1098b940 // FUNCTION: SHH360 0x82cf3d48



	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x1098b970 // FUNCTION: SHH360 0x82cf3d60





	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x1098b9d0 // FUNCTION: SHH360 0x82cf3d98
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x1098b9f0 // FUNCTION: SHH360 0x82cf3da0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x1098ba20 // FUNCTION: SHH360 0x82cf3de8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x1098ba40 // FUNCTION: SHH360 0x82cf3df0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(30, 39, -1), ) // FUNCTION: SHH 0x1098bb20 // FUNCTION: SHH360 0x82cf3e90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(40, 40, 0), c.CurSequence_SetCategory(17, true, -1);) // FUNCTION: SHH 0x1098bb40 // FUNCTION: SHH360 0x82cf3e98

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleR, char_script_Feral, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x1098bb70 // FUNCTION: SHH360 0x82cf3eb0
SCRIPT_SEQUENCE_TICK(seq_Feral_R4_TumbleR, char_script_Feral) // FUNCTION: SHH 0x1098bb90 // FUNCTION: SHH360 0x82cf3eb8
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_R4_TumbleR) // FUNCTION: SHH360 0x82cfc1e8


short sq_idx_Feral_R4_TumbleL;
SCRIPT_SEQUENCE(seq_Feral_R4_TumbleL, char_script_Feral, "Feral_R4_TumbleL", sq_idx_Feral_R4_TumbleL) // FUNCTION: SHH 0x1098bbd0 // FUNCTION: SHH360 0x82cfc238

SCRIPT_SEQUENCE_INIT(seq_Feral_R4_TumbleL) // FUNCTION: SHH 0x1098bc20 // FUNCTION: SHH360 0x82cf9498
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_Running_TumbleL";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_R4_TumbleL) // FUNCTION: SHH 0x1098bc60 // FUNCTION: SHH360 0x82cf94d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098bf30 // FUNCTION: SHH360 0x82cf3ef8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(5, 0.0f, 0.0f, 0, false, 536870912);

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098bf50 // FUNCTION: SHH360 0x82cf3f00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x1098bf90 // FUNCTION: SHH360 0x82cf3f58


	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Leftside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_LeftSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x1098bfc0 // FUNCTION: SHH360 0x82cf3f70





	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x1098c020 // FUNCTION: SHH360 0x82cf3fa8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x1098c040 // FUNCTION: SHH360 0x82cf3fb0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(6, 28, -1), ) // FUNCTION: SHH 0x1098c070 // FUNCTION: SHH360 0x82cf3ff8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(29, 29, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-SM")); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("spine1"), false, 0); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x1098c090 // FUNCTION: SHH360 0x82cf4000

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(30, 39, -1), ) // FUNCTION: SHH 0x1098c170 // FUNCTION: SHH360 0x82cf40a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(40, 40, 0), c.CurSequence_SetCategory(14, true, -1);) // FUNCTION: SHH 0x1098c190 // FUNCTION: SHH360 0x82cf40a8

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_TumbleL, char_script_Feral, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x1098c1c0 // FUNCTION: SHH360 0x82cf40c0
SCRIPT_SEQUENCE_TICK(seq_Feral_R4_TumbleL, char_script_Feral) // FUNCTION: SHH 0x1098c1e0 // FUNCTION: SHH360 0x82cf40c8
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_R4_TumbleL) // FUNCTION: SHH360 0x82cfc2a0



short sq_idx_Feral_Saw_React;
SCRIPT_SEQUENCE(seq_Feral_Saw_React, char_script_Feral, "Feral_Saw_React", sq_idx_Feral_Saw_React) // FUNCTION: SHH 0x1098c220 // FUNCTION: SHH360 0x82cfc2f0

SCRIPT_SEQUENCE_INIT(seq_Feral_Saw_React) // FUNCTION: SHH 0x1098c270 // FUNCTION: SHH360 0x82cf9768
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R1_Saw";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Saw_React) // FUNCTION: SHH 0x1098c2c0 // FUNCTION: SHH360 0x82cf97a8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Saw_React, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098c340 // FUNCTION: SHH360 0x82cf4108
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Saw_React, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), if ((c.Sequence_GetTick(0) % 7) == 1) { c.Phys_Nudge(0.0f, 0.0f, -2.5f); }) // FUNCTION: SHH 0x1098c360 // FUNCTION: SHH360 0x82cf4110


SCRIPT_SEQUENCE_TICK(seq_Feral_Saw_React, char_script_Feral) // FUNCTION: SHH 0x1098c3b0 // FUNCTION: SHH360 0x82cf4190
	if (!(c.Health_GetPoints() > 0.0f)) { c.BlendFromCommittedState(-1, -1); } else { if (!c.Target_IsSqCat(_sqcat_attack, -1) || c.Target_DistanceBeyond(60.0f, c.stalkTarget)) { c.Blend(sq_idx_FRL_R3_HeadF, 0, 10, false); } } if (c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }









SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Saw_React) // FUNCTION: SHH360 0x82cfc358







short sq_idx_Feral_R4_ElectricFence;
SCRIPT_SEQUENCE(seq_Feral_R4_ElectricFence, char_script_Feral, "Feral_R4_ElectricFence", sq_idx_Feral_R4_ElectricFence) // FUNCTION: SHH 0x1098c480 // FUNCTION: SHH360 0x82cfc3a8

SCRIPT_SEQUENCE_INIT(seq_Feral_R4_ElectricFence) // FUNCTION: SHH 0x1098c4d0 // FUNCTION: SHH360 0x82cf9850
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "FRL_R4_InAir_HeadF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_R4_ElectricFence) // FUNCTION: SHH 0x1098c510 // FUNCTION: SHH360 0x82cf9888
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1098c7e0 // FUNCTION: SHH360 0x82cf4268




	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x1098c800 // FUNCTION: SHH360 0x82cf4270



	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x1098c820 // FUNCTION: SHH360 0x82cf4280
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bPlayOnGroundDeath) { c.Blend(sq_idx_Feral_Rightside_Death, 0, 10, false); } else { c.Blend(sq_idx_FRL_RightSide_Ground, 0, 10, false); }) // FUNCTION: SHH 0x1098c840 // FUNCTION: SHH360 0x82cf4290






	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x1098c8a0 // FUNCTION: SHH360 0x82cf42c8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(1, 1, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("ElectricFence"), TIDStringLiteral("spine4"));) // FUNCTION: SHH 0x1098c8c0 // FUNCTION: SHH360 0x82cf42d0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(2, 4, -1), ) // FUNCTION: SHH 0x1098c9b0 // FUNCTION: SHH360 0x82cf4360
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), if (c.Health_GetPoints() <= 0.0f) { c.bPlayOnGroundDeath = true; }) // FUNCTION: SHH 0x1098c9d0 // FUNCTION: SHH360 0x82cf4368


	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(6, 32, -1), ) // FUNCTION: SHH 0x1098ca00 // FUNCTION: SHH360 0x82cf43b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(33, 33, 0),
		c.CurSequence_SetCategory(17, true, -1);) // FUNCTION: SHH 0x1098ca20 // FUNCTION: SHH360 0x82cf43b8

	SCRIPT_SEQUENCE_EVENT(seq_Feral_R4_ElectricFence, char_script_Feral, TFrameRangeCondition condition(34, -1, -1), ) // FUNCTION: SHH 0x1098ca50 // FUNCTION: SHH360 0x82cf43d0
SCRIPT_SEQUENCE_TICK(seq_Feral_R4_ElectricFence, char_script_Feral) // FUNCTION: SHH 0x1098ca70 // FUNCTION: SHH360 0x82cf43d8
	c.Anim_Translate(true, false, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_R4_ElectricFence) // FUNCTION: SHH360 0x82cfc410

// FUNCTION: SHH360 0x831b46c0 static ??__Eseq_FRL_R1_HeadF_inst@seq_FRL_R1_HeadF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4738 static ??__Eseq_FRL_R1_HeadB_inst@seq_FRL_R1_HeadB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b47b0 static ??__Eseq_FRL_R1_HeadL_inst@seq_FRL_R1_HeadL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4828 static ??__Eseq_FRL_R1_HeadR_inst@seq_FRL_R1_HeadR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b48a0 static ??__Eseq_FRL_R1_BodyF_inst@seq_FRL_R1_BodyF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4918 static ??__Eseq_FRL_R1_BodyB_inst@seq_FRL_R1_BodyB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4990 static ??__Eseq_FRL_R1_BodyL_inst@seq_FRL_R1_BodyL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4a08 static ??__Eseq_FRL_R1_BodyR_inst@seq_FRL_R1_BodyR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4a80 static ??__Eseq_FRL_R2_BodyB_inst@seq_FRL_R2_BodyB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4af8 static ??__Eseq_FRL_R2_BodyL_inst@seq_FRL_R2_BodyL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4b70 static ??__Eseq_FRL_R2_BodyR_inst@seq_FRL_R2_BodyR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4be8 static ??__Eseq_FRL_R2_BodyF_inst@seq_FRL_R2_BodyF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4c60 static ??__Eseq_FRL_R2_HeadF_inst@seq_FRL_R2_HeadF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4cd8 static ??__Eseq_FRL_R2_HeadB_inst@seq_FRL_R2_HeadB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4d50 static ??__Eseq_FRL_R2_HeadL_inst@seq_FRL_R2_HeadL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4dc8 static ??__Eseq_FRL_R2_HeadR_inst@seq_FRL_R2_HeadR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4e40 static ??__Eseq_FRL_R3_HeadF_inst@seq_FRL_R3_HeadF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4eb8 static ??__Eseq_FRL_R3_HeadB_inst@seq_FRL_R3_HeadB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4f30 static ??__Eseq_FRL_R3_HeadL_inst@seq_FRL_R3_HeadL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b4fa8 static ??__Eseq_FRL_R3_HeadR_inst@seq_FRL_R3_HeadR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5020 static ??__Eseq_FRL_R3_HitR_Stunned_inst@seq_FRL_R3_HitR_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5098 static ??__Eseq_FRL_R3_BodyB_inst@seq_FRL_R3_BodyB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5110 static ??__Eseq_FRL_R3_BodyL_inst@seq_FRL_R3_BodyL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5188 static ??__Eseq_FRL_R3_BodyR_inst@seq_FRL_R3_BodyR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5200 static ??__Eseq_FRL_R3_BodyF_inst@seq_FRL_R3_BodyF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5278 static ??__Eseq_FRL_R4_HeadF_inst@seq_FRL_R4_HeadF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b52f0 static ??__Eseq_FRL_R4_HeadB_inst@seq_FRL_R4_HeadB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5368 static ??__Eseq_FRL_R4_HeadL_inst@seq_FRL_R4_HeadL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b53e0 static ??__Eseq_FRL_R4_HeadR_inst@seq_FRL_R4_HeadR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5458 static ??__Eseq_FRL_R4_BodyF_inst@seq_FRL_R4_BodyF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b54d0 static ??__Eseq_FRL_R4_BodyB_inst@seq_FRL_R4_BodyB_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5548 static ??__Eseq_FRL_R4_BodyL_inst@seq_FRL_R4_BodyL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b55c0 static ??__Eseq_FRL_R4_BodyR_inst@seq_FRL_R4_BodyR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5638 static ??__Eseq_FRL_R4_OnGround_Left_inst@seq_FRL_R4_OnGround_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b56b0 static ??__Eseq_FRL_R4_OnGround_Right_inst@seq_FRL_R4_OnGround_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5728 static ??__Eseq_FRL_LeftSide_Ground_inst@seq_FRL_LeftSide_Ground_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b57a0 static ??__Eseq_FRL_LeftSide_Ground_Stunned_inst@seq_FRL_LeftSide_Ground_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5818 static ??__Eseq_FRL_LeftSide_Recovery_inst@seq_FRL_LeftSide_Recovery_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5890 static ??__Eseq_FRL_RightSide_Ground_inst@seq_FRL_RightSide_Ground_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5908 static ??__Eseq_FRL_RightSide_Ground_Stunned_inst@seq_FRL_RightSide_Ground_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5980 static ??__Eseq_FRL_RightSide_Recovery_inst@seq_FRL_RightSide_Recovery_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b59f8 static ??__Eseq_FRL_R4_InAir_Front_inst@seq_FRL_R4_InAir_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5a70 static ??__Eseq_FRL_R4_InAir_Knife_Ender_inst@seq_FRL_R4_InAir_Knife_Ender_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5ae8 static ??__Eseq_FRL_R4_InAir_Front_Splat_inst@seq_FRL_R4_InAir_Front_Splat_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5b60 static ??__Eseq_FRL_R2_InAir_Front_inst@seq_FRL_R2_InAir_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5bd8 static ??__Eseq_FRL_R2_InAir_Left_inst@seq_FRL_R2_InAir_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5c50 static ??__Eseq_FRL_R2_InAir_Right_inst@seq_FRL_R2_InAir_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5cc8 static ??__Eseq_FRL_R4_InAir_Left_inst@seq_FRL_R4_InAir_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5d40 static ??__Eseq_FRL_R4_InAir_Right_inst@seq_FRL_R4_InAir_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5db8 static ??__Eseq_Feral_Death_inst@seq_Feral_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5e30 static ??__Eseq_Feral_DefaultDeath_inst@seq_Feral_DefaultDeath_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5ea8 static ??__Eseq_Feral_Leftside_Death_inst@seq_Feral_Leftside_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5f20 static ??__Eseq_Feral_Rightside_Death_inst@seq_Feral_Rightside_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b5f98 static ??__Eseq_Feral_R4_FacePlant_inst@seq_Feral_R4_FacePlant_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6010 static ??__Eseq_Feral_R4_TumbleR_inst@seq_Feral_R4_TumbleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6088 static ??__Eseq_Feral_R4_TumbleL_inst@seq_Feral_R4_TumbleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6100 static ??__Eseq_Feral_Saw_React_inst@seq_Feral_Saw_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6178 static ??__Eseq_Feral_R4_ElectricFence_inst@seq_Feral_R4_ElectricFence_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0db0 static ??__Fseq_FRL_R1_HeadF_inst@seq_FRL_R1_HeadF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0e08 static ??__Fseq_FRL_R1_HeadB_inst@seq_FRL_R1_HeadB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0e60 static ??__Fseq_FRL_R1_HeadL_inst@seq_FRL_R1_HeadL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0eb8 static ??__Fseq_FRL_R1_HeadR_inst@seq_FRL_R1_HeadR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0f10 static ??__Fseq_FRL_R1_BodyF_inst@seq_FRL_R1_BodyF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0f68 static ??__Fseq_FRL_R1_BodyB_inst@seq_FRL_R1_BodyB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f0fc0 static ??__Fseq_FRL_R1_BodyL_inst@seq_FRL_R1_BodyL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1018 static ??__Fseq_FRL_R1_BodyR_inst@seq_FRL_R1_BodyR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1070 static ??__Fseq_FRL_R2_BodyB_inst@seq_FRL_R2_BodyB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f10c8 static ??__Fseq_FRL_R2_BodyL_inst@seq_FRL_R2_BodyL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1120 static ??__Fseq_FRL_R2_BodyR_inst@seq_FRL_R2_BodyR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1178 static ??__Fseq_FRL_R2_BodyF_inst@seq_FRL_R2_BodyF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f11d0 static ??__Fseq_FRL_R2_HeadF_inst@seq_FRL_R2_HeadF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1228 static ??__Fseq_FRL_R2_HeadB_inst@seq_FRL_R2_HeadB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1280 static ??__Fseq_FRL_R2_HeadL_inst@seq_FRL_R2_HeadL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f12d8 static ??__Fseq_FRL_R2_HeadR_inst@seq_FRL_R2_HeadR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1330 static ??__Fseq_FRL_R3_HeadF_inst@seq_FRL_R3_HeadF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1388 static ??__Fseq_FRL_R3_HeadB_inst@seq_FRL_R3_HeadB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f13e0 static ??__Fseq_FRL_R3_HeadL_inst@seq_FRL_R3_HeadL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1438 static ??__Fseq_FRL_R3_HeadR_inst@seq_FRL_R3_HeadR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1490 static ??__Fseq_FRL_R3_HitR_Stunned_inst@seq_FRL_R3_HitR_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f14e8 static ??__Fseq_FRL_R3_BodyB_inst@seq_FRL_R3_BodyB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1540 static ??__Fseq_FRL_R3_BodyL_inst@seq_FRL_R3_BodyL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1598 static ??__Fseq_FRL_R3_BodyR_inst@seq_FRL_R3_BodyR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f15f0 static ??__Fseq_FRL_R3_BodyF_inst@seq_FRL_R3_BodyF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1648 static ??__Fseq_FRL_R4_HeadF_inst@seq_FRL_R4_HeadF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f16a0 static ??__Fseq_FRL_R4_HeadB_inst@seq_FRL_R4_HeadB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f16f8 static ??__Fseq_FRL_R4_HeadL_inst@seq_FRL_R4_HeadL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1750 static ??__Fseq_FRL_R4_HeadR_inst@seq_FRL_R4_HeadR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f17a8 static ??__Fseq_FRL_R4_BodyF_inst@seq_FRL_R4_BodyF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1800 static ??__Fseq_FRL_R4_BodyB_inst@seq_FRL_R4_BodyB_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1858 static ??__Fseq_FRL_R4_BodyL_inst@seq_FRL_R4_BodyL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f18b0 static ??__Fseq_FRL_R4_BodyR_inst@seq_FRL_R4_BodyR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1908 static ??__Fseq_FRL_R4_OnGround_Left_inst@seq_FRL_R4_OnGround_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1960 static ??__Fseq_FRL_R4_OnGround_Right_inst@seq_FRL_R4_OnGround_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f19b8 static ??__Fseq_FRL_LeftSide_Ground_inst@seq_FRL_LeftSide_Ground_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1a10 static ??__Fseq_FRL_LeftSide_Ground_Stunned_inst@seq_FRL_LeftSide_Ground_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1a68 static ??__Fseq_FRL_LeftSide_Recovery_inst@seq_FRL_LeftSide_Recovery_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1ac0 static ??__Fseq_FRL_RightSide_Ground_inst@seq_FRL_RightSide_Ground_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1b18 static ??__Fseq_FRL_RightSide_Ground_Stunned_inst@seq_FRL_RightSide_Ground_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1b70 static ??__Fseq_FRL_RightSide_Recovery_inst@seq_FRL_RightSide_Recovery_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1bc8 static ??__Fseq_FRL_R4_InAir_Front_inst@seq_FRL_R4_InAir_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1c20 static ??__Fseq_FRL_R4_InAir_Knife_Ender_inst@seq_FRL_R4_InAir_Knife_Ender_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1c78 static ??__Fseq_FRL_R4_InAir_Front_Splat_inst@seq_FRL_R4_InAir_Front_Splat_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1cd0 static ??__Fseq_FRL_R2_InAir_Front_inst@seq_FRL_R2_InAir_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1d28 static ??__Fseq_FRL_R2_InAir_Left_inst@seq_FRL_R2_InAir_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1d80 static ??__Fseq_FRL_R2_InAir_Right_inst@seq_FRL_R2_InAir_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1dd8 static ??__Fseq_FRL_R4_InAir_Left_inst@seq_FRL_R4_InAir_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1e30 static ??__Fseq_FRL_R4_InAir_Right_inst@seq_FRL_R4_InAir_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1e88 static ??__Fseq_Feral_Death_inst@seq_Feral_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1ee0 static ??__Fseq_Feral_DefaultDeath_inst@seq_Feral_DefaultDeath_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1f38 static ??__Fseq_Feral_Leftside_Death_inst@seq_Feral_Leftside_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1f90 static ??__Fseq_Feral_Rightside_Death_inst@seq_Feral_Rightside_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f1fe8 static ??__Fseq_Feral_R4_FacePlant_inst@seq_Feral_R4_FacePlant_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2040 static ??__Fseq_Feral_R4_TumbleR_inst@seq_Feral_R4_TumbleR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2098 static ??__Fseq_Feral_R4_TumbleL_inst@seq_Feral_R4_TumbleL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f20f0 static ??__Fseq_Feral_Saw_React_inst@seq_Feral_Saw_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2148 static ??__Fseq_Feral_R4_ElectricFence_inst@seq_Feral_R4_ElectricFence_namespace@@YAXXZ
