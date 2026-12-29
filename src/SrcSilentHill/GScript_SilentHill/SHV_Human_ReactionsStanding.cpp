// SHV_Human_ReactionsStanding.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/EGInterface.h"






















short sq_idx_R2_Hit_Front;
SCRIPT_SEQUENCE(seq_R2_Hit_Front, char_script_Human, "R2_Hit_Front", sq_idx_R2_Hit_Front) // FUNCTION: SHH 0x10ba6020 // FUNCTION: SHH360 0x82e7ff38

SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Front) // FUNCTION: SHH 0x10ba6070 // FUNCTION: SHH360 0x82e767c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R2_HighFU";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Front) // FUNCTION: SHH 0x10ba60b0 // FUNCTION: SHH360 0x82e767f8
	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba62d0 // FUNCTION: SHH360 0x82e726e0



	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) // FUNCTION: SHH 0x10ba62f0 // FUNCTION: SHH360 0x82e726e8







	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),


		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10ba6330 // FUNCTION: SHH360 0x82e72710


	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Health_GetPoints() <= 0.0f) {  } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10ba6350 // FUNCTION: SHH360 0x82e72718







	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) // FUNCTION: SHH 0x10ba6390 // FUNCTION: SHH360 0x82e72768
	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TLengthModCondition condition(6), ) // FUNCTION: SHH 0x10ba63b0 // FUNCTION: SHH360 0x82e72770
	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) // FUNCTION: SHH 0x10ba63d0 // FUNCTION: SHH360 0x82e72778

	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) // FUNCTION: SHH 0x10ba63f0 // FUNCTION: SHH360 0x82e72780
	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TLengthModCondition condition(-1), ) // FUNCTION: SHH 0x10ba6410 // FUNCTION: SHH360 0x82e72788
	SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Front, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) // FUNCTION: SHH 0x10ba6430 // FUNCTION: SHH360 0x82e72790
SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Front, char_script_Human) // FUNCTION: SHH 0x10ba6450 // FUNCTION: SHH360 0x82e72798

SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Front) // FUNCTION: SHH360 0x82e7d258



















































































short sq_idx_R1_Hit_High_Front;
SCRIPT_SEQUENCE(seq_R1_Hit_High_Front, char_script_Human, "R1_Hit_High_Front", sq_idx_R1_Hit_High_Front) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_High_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_High_Front) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_High_Front, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_High_Front) short sq_idx_R1_Hit_High_Front_Left; // FUNCTION: SHH 0x10ba6480 // FUNCTION: SHH 0x10ba64d0 // FUNCTION: SHH 0x10ba6510 // FUNCTION: SHH 0x10ba65f0 // FUNCTION: SHH 0x10ba6610 // FUNCTION: SHH 0x10ba6660 // FUNCTION: SHH 0x10ba6680 // FUNCTION: SHH 0x10ba66a0 // FUNCTION: SHH 0x10ba66d0 // FUNCTION: SHH360 0x82e7d2a8 // FUNCTION: SHH360 0x82e769e0 // FUNCTION: SHH360 0x82e76a18 // FUNCTION: SHH360 0x82e727a0 // FUNCTION: SHH360 0x82e727a8 // FUNCTION: SHH360 0x82e72820 // FUNCTION: SHH360 0x82e72828 // FUNCTION: SHH360 0x82e72830 // FUNCTION: SHH360 0x82e72840 // FUNCTION: SHH360 0x82e7d310
SCRIPT_SEQUENCE(seq_R1_Hit_High_Front_Left, char_script_Human, "R1_Hit_High_Front_Left", sq_idx_R1_Hit_High_Front_Left) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_High_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_High_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_High_Front_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_High_Front_Left) short sq_idx_R1_Hit_High_Front_Right; // FUNCTION: SHH 0x10ba6700 // FUNCTION: SHH 0x10ba6750 // FUNCTION: SHH 0x10ba6790 // FUNCTION: SHH 0x10ba6870 // FUNCTION: SHH 0x10ba6890 // FUNCTION: SHH 0x10ba68e0 // FUNCTION: SHH 0x10ba6900 // FUNCTION: SHH 0x10ba6920 // FUNCTION: SHH 0x10ba6950 // FUNCTION: SHH360 0x82e7d360 // FUNCTION: SHH360 0x82e76b08 // FUNCTION: SHH360 0x82e76b40 // FUNCTION: SHH360 0x82e72848 // FUNCTION: SHH360 0x82e72850 // FUNCTION: SHH360 0x82e728c8 // FUNCTION: SHH360 0x82e728d0 // FUNCTION: SHH360 0x82e728d8 // FUNCTION: SHH360 0x82e728e8 // FUNCTION: SHH360 0x82e7d3c8
SCRIPT_SEQUENCE(seq_R1_Hit_High_Front_Right, char_script_Human, "R1_Hit_High_Front_Right", sq_idx_R1_Hit_High_Front_Right) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_High_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_High_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_High_Front_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_High_Front_Right) short sq_idx_R1_Hit_High_Back; // FUNCTION: SHH 0x10ba6980 // FUNCTION: SHH 0x10ba69d0 // FUNCTION: SHH 0x10ba6a10 // FUNCTION: SHH 0x10ba6af0 // FUNCTION: SHH 0x10ba6b10 // FUNCTION: SHH 0x10ba6b60 // FUNCTION: SHH 0x10ba6b80 // FUNCTION: SHH 0x10ba6ba0 // FUNCTION: SHH 0x10ba6bd0 // FUNCTION: SHH360 0x82e7d418 // FUNCTION: SHH360 0x82e76c30 // FUNCTION: SHH360 0x82e76c68 // FUNCTION: SHH360 0x82e728f0 // FUNCTION: SHH360 0x82e728f8 // FUNCTION: SHH360 0x82e72970 // FUNCTION: SHH360 0x82e72978 // FUNCTION: SHH360 0x82e72980 // FUNCTION: SHH360 0x82e72990 // FUNCTION: SHH360 0x82e7d480
SCRIPT_SEQUENCE(seq_R1_Hit_High_Back, char_script_Human, "R1_Hit_High_Back", sq_idx_R1_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_High_Back, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_High_Back) short sq_idx_R1_Hit_High_Left; // FUNCTION: SHH 0x10ba6c00 // FUNCTION: SHH 0x10ba6c50 // FUNCTION: SHH 0x10ba6c90 // FUNCTION: SHH 0x10ba6d70 // FUNCTION: SHH 0x10ba6d90 // FUNCTION: SHH 0x10ba6de0 // FUNCTION: SHH 0x10ba6e00 // FUNCTION: SHH 0x10ba6e20 // FUNCTION: SHH 0x10ba6e50 // FUNCTION: SHH360 0x82e7d4d0 // FUNCTION: SHH360 0x82e76d58 // FUNCTION: SHH360 0x82e76d90 // FUNCTION: SHH360 0x82e72998 // FUNCTION: SHH360 0x82e729a0 // FUNCTION: SHH360 0x82e72a18 // FUNCTION: SHH360 0x82e72a20 // FUNCTION: SHH360 0x82e72a28 // FUNCTION: SHH360 0x82e72a38 // FUNCTION: SHH360 0x82e7d538
SCRIPT_SEQUENCE(seq_R1_Hit_High_Left, char_script_Human, "R1_Hit_High_Left", sq_idx_R1_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_High_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_High_Left) short sq_idx_R1_Hit_High_Right; // FUNCTION: SHH 0x10ba6e80 // FUNCTION: SHH 0x10ba6ed0 // FUNCTION: SHH 0x10ba6f10 // FUNCTION: SHH 0x10ba6ff0 // FUNCTION: SHH 0x10ba7010 // FUNCTION: SHH 0x10ba7060 // FUNCTION: SHH 0x10ba7080 // FUNCTION: SHH 0x10ba70a0 // FUNCTION: SHH 0x10ba70d0 // FUNCTION: SHH360 0x82e7d588 // FUNCTION: SHH360 0x82e76e80 // FUNCTION: SHH360 0x82e76eb8 // FUNCTION: SHH360 0x82e72a40 // FUNCTION: SHH360 0x82e72a48 // FUNCTION: SHH360 0x82e72ac0 // FUNCTION: SHH360 0x82e72ac8 // FUNCTION: SHH360 0x82e72ad0 // FUNCTION: SHH360 0x82e72ae0 // FUNCTION: SHH360 0x82e7d5f0
SCRIPT_SEQUENCE(seq_R1_Hit_High_Right, char_script_Human, "R1_Hit_High_Right", sq_idx_R1_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_High_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_High_Right) // FUNCTION: SHH 0x10ba7100 // FUNCTION: SHH 0x10ba7150 // FUNCTION: SHH 0x10ba7190 // FUNCTION: SHH 0x10ba7270 // FUNCTION: SHH 0x10ba7290 // FUNCTION: SHH 0x10ba72e0 // FUNCTION: SHH 0x10ba7300 // FUNCTION: SHH 0x10ba7320 // FUNCTION: SHH 0x10ba7350 // FUNCTION: SHH360 0x82e7d640 // FUNCTION: SHH360 0x82e76fa8 // FUNCTION: SHH360 0x82e76fe0 // FUNCTION: SHH360 0x82e72ae8 // FUNCTION: SHH360 0x82e72af0 // FUNCTION: SHH360 0x82e72b68 // FUNCTION: SHH360 0x82e72b70 // FUNCTION: SHH360 0x82e72b78 // FUNCTION: SHH360 0x82e72b88 // FUNCTION: SHH360 0x82e7d6a8
short sq_idx_R1_Hit_Mid_Front;
SCRIPT_SEQUENCE(seq_R1_Hit_Mid_Front, char_script_Human, "R1_Hit_Mid_Front", sq_idx_R1_Hit_Mid_Front) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_Mid_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_Mid_Front) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_Mid_Front, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_Mid_Front) short sq_idx_R1_Hit_Mid_Front_Left; // FUNCTION: SHH 0x10ba7380 // FUNCTION: SHH 0x10ba73d0 // FUNCTION: SHH 0x10ba7410 // FUNCTION: SHH 0x10ba74f0 // FUNCTION: SHH 0x10ba7510 // FUNCTION: SHH 0x10ba7560 // FUNCTION: SHH 0x10ba7580 // FUNCTION: SHH 0x10ba75a0 // FUNCTION: SHH 0x10ba75d0 // FUNCTION: SHH360 0x82e7d6f8 // FUNCTION: SHH360 0x82e770d0 // FUNCTION: SHH360 0x82e77108 // FUNCTION: SHH360 0x82e72b90 // FUNCTION: SHH360 0x82e72b98 // FUNCTION: SHH360 0x82e72c10 // FUNCTION: SHH360 0x82e72c18 // FUNCTION: SHH360 0x82e72c20 // FUNCTION: SHH360 0x82e72c30 // FUNCTION: SHH360 0x82e7d760
SCRIPT_SEQUENCE(seq_R1_Hit_Mid_Front_Left, char_script_Human, "R1_Hit_Mid_Front_Left", sq_idx_R1_Hit_Mid_Front_Left) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_Mid_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_MidFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_Mid_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_Mid_Front_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_Mid_Front_Left) short sq_idx_R1_Hit_Mid_Front_Right; // FUNCTION: SHH 0x10ba7600 // FUNCTION: SHH 0x10ba7650 // FUNCTION: SHH 0x10ba7690 // FUNCTION: SHH 0x10ba7770 // FUNCTION: SHH 0x10ba7790 // FUNCTION: SHH 0x10ba77e0 // FUNCTION: SHH 0x10ba7800 // FUNCTION: SHH 0x10ba7820 // FUNCTION: SHH 0x10ba7850 // FUNCTION: SHH360 0x82e7d7b0 // FUNCTION: SHH360 0x82e771f8 // FUNCTION: SHH360 0x82e77230 // FUNCTION: SHH360 0x82e72c38 // FUNCTION: SHH360 0x82e72c40 // FUNCTION: SHH360 0x82e72cb8 // FUNCTION: SHH360 0x82e72cc0 // FUNCTION: SHH360 0x82e72cc8 // FUNCTION: SHH360 0x82e72cd8 // FUNCTION: SHH360 0x82e7d818
SCRIPT_SEQUENCE(seq_R1_Hit_Mid_Front_Right, char_script_Human, "R1_Hit_Mid_Front_Right", sq_idx_R1_Hit_Mid_Front_Right) SCRIPT_SEQUENCE_INIT(seq_R1_Hit_Mid_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R1_MidFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Hit_Mid_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R1_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R1_Hit_Mid_Front_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R1_Hit_Mid_Front_Right) // FUNCTION: SHH 0x10ba7880 // FUNCTION: SHH 0x10ba78d0 // FUNCTION: SHH 0x10ba7910 // FUNCTION: SHH 0x10ba79f0 // FUNCTION: SHH 0x10ba7a10 // FUNCTION: SHH 0x10ba7a60 // FUNCTION: SHH 0x10ba7a80 // FUNCTION: SHH 0x10ba7aa0 // FUNCTION: SHH 0x10ba7ad0 // FUNCTION: SHH360 0x82e7d868 // FUNCTION: SHH360 0x82e77320 // FUNCTION: SHH360 0x82e77358 // FUNCTION: SHH360 0x82e72ce0 // FUNCTION: SHH360 0x82e72ce8 // FUNCTION: SHH360 0x82e72d60 // FUNCTION: SHH360 0x82e72d68 // FUNCTION: SHH360 0x82e72d70 // FUNCTION: SHH360 0x82e72d80 // FUNCTION: SHH360 0x82e7d8d0
short sq_idx_R2_Hit_High_Front_Up;
SCRIPT_SEQUENCE(seq_R2_Hit_High_Front_Up, char_script_Human, "R2_Hit_High_Front_Up", sq_idx_R2_Hit_High_Front_Up) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Front_Up, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Front_Up) short sq_idx_R2_Hit_High_Front_Down; // FUNCTION: SHH 0x10ba7b00 // FUNCTION: SHH 0x10ba7b50 // FUNCTION: SHH 0x10ba7b90 // FUNCTION: SHH 0x10ba7db0 // FUNCTION: SHH 0x10ba7dd0 // FUNCTION: SHH 0x10ba7e20 // FUNCTION: SHH 0x10ba7e40 // FUNCTION: SHH 0x10ba7e60 // FUNCTION: SHH 0x10ba7e80 // FUNCTION: SHH 0x10ba7ea0 // FUNCTION: SHH 0x10ba7ec0 // FUNCTION: SHH 0x10ba7ee0 // FUNCTION: SHH 0x10ba7f00 // FUNCTION: SHH 0x10ba7f30 // FUNCTION: SHH360 0x82e7d920 // FUNCTION: SHH360 0x82e77448 // FUNCTION: SHH360 0x82e77480 // FUNCTION: SHH360 0x82e72d88 // FUNCTION: SHH360 0x82e72d90 // FUNCTION: SHH360 0x82e72e08 // FUNCTION: SHH360 0x82e72e10 // FUNCTION: SHH360 0x82e72e18 // FUNCTION: SHH360 0x82e72e20 // FUNCTION: SHH360 0x82e72e28 // FUNCTION: SHH360 0x82e72e30 // FUNCTION: SHH360 0x82e72e38 // FUNCTION: SHH360 0x82e72e40 // FUNCTION: SHH360 0x82e72e50 // FUNCTION: SHH360 0x82e7d988
SCRIPT_SEQUENCE(seq_R2_Hit_High_Front_Down, char_script_Human, "R2_Hit_High_Front_Down", sq_idx_R2_Hit_High_Front_Down) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Front_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighFD"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Front_Down) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Front_Down, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Front_Down) short sq_idx_R2_Hit_High_Front_Left; // FUNCTION: SHH 0x10ba7f60 // FUNCTION: SHH 0x10ba7fb0 // FUNCTION: SHH 0x10ba7ff0 // FUNCTION: SHH 0x10ba8210 // FUNCTION: SHH 0x10ba8230 // FUNCTION: SHH 0x10ba8280 // FUNCTION: SHH 0x10ba82a0 // FUNCTION: SHH 0x10ba82c0 // FUNCTION: SHH 0x10ba82e0 // FUNCTION: SHH 0x10ba8300 // FUNCTION: SHH 0x10ba8320 // FUNCTION: SHH 0x10ba8340 // FUNCTION: SHH 0x10ba8360 // FUNCTION: SHH 0x10ba8390 // FUNCTION: SHH360 0x82e7d9d8 // FUNCTION: SHH360 0x82e77668 // FUNCTION: SHH360 0x82e776a0 // FUNCTION: SHH360 0x82e72e58 // FUNCTION: SHH360 0x82e72e60 // FUNCTION: SHH360 0x82e72ed8 // FUNCTION: SHH360 0x82e72ee0 // FUNCTION: SHH360 0x82e72ee8 // FUNCTION: SHH360 0x82e72ef0 // FUNCTION: SHH360 0x82e72ef8 // FUNCTION: SHH360 0x82e72f00 // FUNCTION: SHH360 0x82e72f08 // FUNCTION: SHH360 0x82e72f10 // FUNCTION: SHH360 0x82e72f20 // FUNCTION: SHH360 0x82e7da40
SCRIPT_SEQUENCE(seq_R2_Hit_High_Front_Left, char_script_Human, "R2_Hit_High_Front_Left", sq_idx_R2_Hit_High_Front_Left) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Front_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Front_Left) short sq_idx_R2_Hit_High_Front_Right; // FUNCTION: SHH 0x10ba83c0 // FUNCTION: SHH 0x10ba8410 // FUNCTION: SHH 0x10ba8450 // FUNCTION: SHH 0x10ba8670 // FUNCTION: SHH 0x10ba8690 // FUNCTION: SHH 0x10ba86e0 // FUNCTION: SHH 0x10ba8700 // FUNCTION: SHH 0x10ba8720 // FUNCTION: SHH 0x10ba8740 // FUNCTION: SHH 0x10ba8760 // FUNCTION: SHH 0x10ba8780 // FUNCTION: SHH 0x10ba87a0 // FUNCTION: SHH 0x10ba87c0 // FUNCTION: SHH 0x10ba87f0 // FUNCTION: SHH360 0x82e7da90 // FUNCTION: SHH360 0x82e77888 // FUNCTION: SHH360 0x82e778c0 // FUNCTION: SHH360 0x82e72f28 // FUNCTION: SHH360 0x82e72f30 // FUNCTION: SHH360 0x82e72fa8 // FUNCTION: SHH360 0x82e72fb0 // FUNCTION: SHH360 0x82e72fb8 // FUNCTION: SHH360 0x82e72fc0 // FUNCTION: SHH360 0x82e72fc8 // FUNCTION: SHH360 0x82e72fd0 // FUNCTION: SHH360 0x82e72fd8 // FUNCTION: SHH360 0x82e72fe0 // FUNCTION: SHH360 0x82e72ff0 // FUNCTION: SHH360 0x82e7daf8
SCRIPT_SEQUENCE(seq_R2_Hit_High_Front_Right, char_script_Human, "R2_Hit_High_Front_Right", sq_idx_R2_Hit_High_Front_Right) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Front_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Front_Right) short sq_idx_R2_Hit_High_Back; // FUNCTION: SHH 0x10ba8820 // FUNCTION: SHH 0x10ba8870 // FUNCTION: SHH 0x10ba88b0 // FUNCTION: SHH 0x10ba8ad0 // FUNCTION: SHH 0x10ba8af0 // FUNCTION: SHH 0x10ba8b40 // FUNCTION: SHH 0x10ba8b60 // FUNCTION: SHH 0x10ba8b80 // FUNCTION: SHH 0x10ba8ba0 // FUNCTION: SHH 0x10ba8bc0 // FUNCTION: SHH 0x10ba8be0 // FUNCTION: SHH 0x10ba8c00 // FUNCTION: SHH 0x10ba8c20 // FUNCTION: SHH 0x10ba8c50 // FUNCTION: SHH360 0x82e7db48 // FUNCTION: SHH360 0x82e77aa8 // FUNCTION: SHH360 0x82e77ae0 // FUNCTION: SHH360 0x82e72ff8 // FUNCTION: SHH360 0x82e73000 // FUNCTION: SHH360 0x82e73078 // FUNCTION: SHH360 0x82e73080 // FUNCTION: SHH360 0x82e73088 // FUNCTION: SHH360 0x82e73090 // FUNCTION: SHH360 0x82e73098 // FUNCTION: SHH360 0x82e730a0 // FUNCTION: SHH360 0x82e730a8 // FUNCTION: SHH360 0x82e730b0 // FUNCTION: SHH360 0x82e730c0 // FUNCTION: SHH360 0x82e7dbb0
SCRIPT_SEQUENCE(seq_R2_Hit_High_Back, char_script_Human, "R2_Hit_High_Back", sq_idx_R2_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Back, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Back) short sq_idx_R2_Hit_High_Left; // FUNCTION: SHH 0x10ba8c80 // FUNCTION: SHH 0x10ba8cd0 // FUNCTION: SHH 0x10ba8d10 // FUNCTION: SHH 0x10ba8f30 // FUNCTION: SHH 0x10ba8f50 // FUNCTION: SHH 0x10ba8fa0 // FUNCTION: SHH 0x10ba8fc0 // FUNCTION: SHH 0x10ba8fe0 // FUNCTION: SHH 0x10ba9000 // FUNCTION: SHH 0x10ba9020 // FUNCTION: SHH 0x10ba9040 // FUNCTION: SHH 0x10ba9060 // FUNCTION: SHH 0x10ba9080 // FUNCTION: SHH 0x10ba90b0 // FUNCTION: SHH360 0x82e7dc00 // FUNCTION: SHH360 0x82e77cc8 // FUNCTION: SHH360 0x82e77d00 // FUNCTION: SHH360 0x82e730c8 // FUNCTION: SHH360 0x82e730d0 // FUNCTION: SHH360 0x82e73148 // FUNCTION: SHH360 0x82e73150 // FUNCTION: SHH360 0x82e73158 // FUNCTION: SHH360 0x82e73160 // FUNCTION: SHH360 0x82e73168 // FUNCTION: SHH360 0x82e73170 // FUNCTION: SHH360 0x82e73178 // FUNCTION: SHH360 0x82e73180 // FUNCTION: SHH360 0x82e73190 // FUNCTION: SHH360 0x82e7dc68
SCRIPT_SEQUENCE(seq_R2_Hit_High_Left, char_script_Human, "R2_Hit_High_Left", sq_idx_R2_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Left) short sq_idx_R2_Hit_High_Right; // FUNCTION: SHH 0x10ba90e0 // FUNCTION: SHH 0x10ba9130 // FUNCTION: SHH 0x10ba9170 // FUNCTION: SHH 0x10ba9390 // FUNCTION: SHH 0x10ba93b0 // FUNCTION: SHH 0x10ba9400 // FUNCTION: SHH 0x10ba9420 // FUNCTION: SHH 0x10ba9440 // FUNCTION: SHH 0x10ba9460 // FUNCTION: SHH 0x10ba9480 // FUNCTION: SHH 0x10ba94a0 // FUNCTION: SHH 0x10ba94c0 // FUNCTION: SHH 0x10ba94e0 // FUNCTION: SHH 0x10ba9510 // FUNCTION: SHH360 0x82e7dcb8 // FUNCTION: SHH360 0x82e77ee8 // FUNCTION: SHH360 0x82e77f20 // FUNCTION: SHH360 0x82e73198 // FUNCTION: SHH360 0x82e731a0 // FUNCTION: SHH360 0x82e73218 // FUNCTION: SHH360 0x82e73220 // FUNCTION: SHH360 0x82e73228 // FUNCTION: SHH360 0x82e73230 // FUNCTION: SHH360 0x82e73238 // FUNCTION: SHH360 0x82e73240 // FUNCTION: SHH360 0x82e73248 // FUNCTION: SHH360 0x82e73250 // FUNCTION: SHH360 0x82e73260 // FUNCTION: SHH360 0x82e7dd20
SCRIPT_SEQUENCE(seq_R2_Hit_High_Right, char_script_Human, "R2_Hit_High_Right", sq_idx_R2_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_High_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_High_Right) // FUNCTION: SHH 0x10ba9540 // FUNCTION: SHH 0x10ba9590 // FUNCTION: SHH 0x10ba95d0 // FUNCTION: SHH 0x10ba97f0 // FUNCTION: SHH 0x10ba9810 // FUNCTION: SHH 0x10ba9860 // FUNCTION: SHH 0x10ba9880 // FUNCTION: SHH 0x10ba98a0 // FUNCTION: SHH 0x10ba98c0 // FUNCTION: SHH 0x10ba98e0 // FUNCTION: SHH 0x10ba9900 // FUNCTION: SHH 0x10ba9920 // FUNCTION: SHH 0x10ba9940 // FUNCTION: SHH 0x10ba9970 // FUNCTION: SHH360 0x82e7dd70 // FUNCTION: SHH360 0x82e78108 // FUNCTION: SHH360 0x82e78140 // FUNCTION: SHH360 0x82e73268 // FUNCTION: SHH360 0x82e73270 // FUNCTION: SHH360 0x82e732e8 // FUNCTION: SHH360 0x82e732f0 // FUNCTION: SHH360 0x82e732f8 // FUNCTION: SHH360 0x82e73300 // FUNCTION: SHH360 0x82e73308 // FUNCTION: SHH360 0x82e73310 // FUNCTION: SHH360 0x82e73318 // FUNCTION: SHH360 0x82e73320 // FUNCTION: SHH360 0x82e73330 // FUNCTION: SHH360 0x82e7ddd8
short sq_idx_R2_Hit_Mid_Front_Up;
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Front_Up, char_script_Human, "R2_Hit_Mid_Front_Up", sq_idx_R2_Hit_Mid_Front_Up) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidFU"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Front_Up, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Front_Up) short sq_idx_R2_Hit_Mid_Front_Left; // FUNCTION: SHH 0x10ba99a0 // FUNCTION: SHH 0x10ba99f0 // FUNCTION: SHH 0x10ba9a30 // FUNCTION: SHH 0x10ba9c50 // FUNCTION: SHH 0x10ba9c70 // FUNCTION: SHH 0x10ba9cc0 // FUNCTION: SHH 0x10ba9ce0 // FUNCTION: SHH 0x10ba9d00 // FUNCTION: SHH 0x10ba9d20 // FUNCTION: SHH 0x10ba9d40 // FUNCTION: SHH 0x10ba9d60 // FUNCTION: SHH 0x10ba9d80 // FUNCTION: SHH 0x10ba9da0 // FUNCTION: SHH 0x10ba9dd0 // FUNCTION: SHH360 0x82e7de28 // FUNCTION: SHH360 0x82e78328 // FUNCTION: SHH360 0x82e78360 // FUNCTION: SHH360 0x82e73338 // FUNCTION: SHH360 0x82e73340 // FUNCTION: SHH360 0x82e733b8 // FUNCTION: SHH360 0x82e733c0 // FUNCTION: SHH360 0x82e733c8 // FUNCTION: SHH360 0x82e733d0 // FUNCTION: SHH360 0x82e733d8 // FUNCTION: SHH360 0x82e733e0 // FUNCTION: SHH360 0x82e733e8 // FUNCTION: SHH360 0x82e733f0 // FUNCTION: SHH360 0x82e73400 // FUNCTION: SHH360 0x82e7de90
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Front_Left, char_script_Human, "R2_Hit_Mid_Front_Left", sq_idx_R2_Hit_Mid_Front_Left) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Front_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Front_Left) short sq_idx_R2_Hit_Mid_Front_Right; // FUNCTION: SHH 0x10ba9e00 // FUNCTION: SHH 0x10ba9e50 // FUNCTION: SHH 0x10ba9e90 // FUNCTION: SHH 0x10baa0b0 // FUNCTION: SHH 0x10baa0d0 // FUNCTION: SHH 0x10baa120 // FUNCTION: SHH 0x10baa140 // FUNCTION: SHH 0x10baa160 // FUNCTION: SHH 0x10baa180 // FUNCTION: SHH 0x10baa1a0 // FUNCTION: SHH 0x10baa1c0 // FUNCTION: SHH 0x10baa1e0 // FUNCTION: SHH 0x10baa200 // FUNCTION: SHH 0x10baa230 // FUNCTION: SHH360 0x82e7dee0 // FUNCTION: SHH360 0x82e78548 // FUNCTION: SHH360 0x82e78580 // FUNCTION: SHH360 0x82e73408 // FUNCTION: SHH360 0x82e73410 // FUNCTION: SHH360 0x82e73488 // FUNCTION: SHH360 0x82e73490 // FUNCTION: SHH360 0x82e73498 // FUNCTION: SHH360 0x82e734a0 // FUNCTION: SHH360 0x82e734a8 // FUNCTION: SHH360 0x82e734b0 // FUNCTION: SHH360 0x82e734b8 // FUNCTION: SHH360 0x82e734c0 // FUNCTION: SHH360 0x82e734d0 // FUNCTION: SHH360 0x82e7df48
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Front_Right, char_script_Human, "R2_Hit_Mid_Front_Right", sq_idx_R2_Hit_Mid_Front_Right) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Front_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Front_Right) short sq_idx_R2_Hit_Mid_Front; // FUNCTION: SHH 0x10baa260 // FUNCTION: SHH 0x10baa2b0 // FUNCTION: SHH 0x10baa2f0 // FUNCTION: SHH 0x10baa510 // FUNCTION: SHH 0x10baa530 // FUNCTION: SHH 0x10baa580 // FUNCTION: SHH 0x10baa5a0 // FUNCTION: SHH 0x10baa5c0 // FUNCTION: SHH 0x10baa5e0 // FUNCTION: SHH 0x10baa600 // FUNCTION: SHH 0x10baa620 // FUNCTION: SHH 0x10baa640 // FUNCTION: SHH 0x10baa660 // FUNCTION: SHH 0x10baa690 // FUNCTION: SHH360 0x82e7df98 // FUNCTION: SHH360 0x82e78768 // FUNCTION: SHH360 0x82e787a0 // FUNCTION: SHH360 0x82e734d8 // FUNCTION: SHH360 0x82e734e0 // FUNCTION: SHH360 0x82e73558 // FUNCTION: SHH360 0x82e73560 // FUNCTION: SHH360 0x82e73568 // FUNCTION: SHH360 0x82e73570 // FUNCTION: SHH360 0x82e73578 // FUNCTION: SHH360 0x82e73580 // FUNCTION: SHH360 0x82e73588 // FUNCTION: SHH360 0x82e73590 // FUNCTION: SHH360 0x82e735a0 // FUNCTION: SHH360 0x82e7e000
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Front, char_script_Human, "R2_Hit_Mid_Front", sq_idx_R2_Hit_Mid_Front) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Front) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Front, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Front) short sq_idx_R2_Hit_Mid_Back; // FUNCTION: SHH 0x10baa6c0 // FUNCTION: SHH 0x10baa710 // FUNCTION: SHH 0x10baa750 // FUNCTION: SHH 0x10baa970 // FUNCTION: SHH 0x10baa990 // FUNCTION: SHH 0x10baa9e0 // FUNCTION: SHH 0x10baaa00 // FUNCTION: SHH 0x10baaa20 // FUNCTION: SHH 0x10baaa40 // FUNCTION: SHH 0x10baaa60 // FUNCTION: SHH 0x10baaa80 // FUNCTION: SHH 0x10baaaa0 // FUNCTION: SHH 0x10baaac0 // FUNCTION: SHH 0x10baaaf0 // FUNCTION: SHH360 0x82e7e050 // FUNCTION: SHH360 0x82e78988 // FUNCTION: SHH360 0x82e789c0 // FUNCTION: SHH360 0x82e735a8 // FUNCTION: SHH360 0x82e735b0 // FUNCTION: SHH360 0x82e73628 // FUNCTION: SHH360 0x82e73630 // FUNCTION: SHH360 0x82e73638 // FUNCTION: SHH360 0x82e73640 // FUNCTION: SHH360 0x82e73648 // FUNCTION: SHH360 0x82e73650 // FUNCTION: SHH360 0x82e73658 // FUNCTION: SHH360 0x82e73660 // FUNCTION: SHH360 0x82e73670 // FUNCTION: SHH360 0x82e7e0b8
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Back, char_script_Human, "R2_Hit_Mid_Back", sq_idx_R2_Hit_Mid_Back) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Back) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Back, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Back) short sq_idx_R2_Hit_Mid_Left; // FUNCTION: SHH 0x10baab20 // FUNCTION: SHH 0x10baab70 // FUNCTION: SHH 0x10baabb0 // FUNCTION: SHH 0x10baadd0 // FUNCTION: SHH 0x10baadf0 // FUNCTION: SHH 0x10baae40 // FUNCTION: SHH 0x10baae60 // FUNCTION: SHH 0x10baae80 // FUNCTION: SHH 0x10baaea0 // FUNCTION: SHH 0x10baaec0 // FUNCTION: SHH 0x10baaee0 // FUNCTION: SHH 0x10baaf00 // FUNCTION: SHH 0x10baaf20 // FUNCTION: SHH 0x10baaf50 // FUNCTION: SHH360 0x82e7e108 // FUNCTION: SHH360 0x82e78ba8 // FUNCTION: SHH360 0x82e78be0 // FUNCTION: SHH360 0x82e73678 // FUNCTION: SHH360 0x82e73680 // FUNCTION: SHH360 0x82e736f8 // FUNCTION: SHH360 0x82e73700 // FUNCTION: SHH360 0x82e73708 // FUNCTION: SHH360 0x82e73710 // FUNCTION: SHH360 0x82e73718 // FUNCTION: SHH360 0x82e73720 // FUNCTION: SHH360 0x82e73728 // FUNCTION: SHH360 0x82e73730 // FUNCTION: SHH360 0x82e73740 // FUNCTION: SHH360 0x82e7e170
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Left, char_script_Human, "R2_Hit_Mid_Left", sq_idx_R2_Hit_Mid_Left) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Left) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Left) short sq_idx_R2_Hit_Mid_Right; // FUNCTION: SHH 0x10baaf80 // FUNCTION: SHH 0x10baafd0 // FUNCTION: SHH 0x10bab010 // FUNCTION: SHH 0x10bab230 // FUNCTION: SHH 0x10bab250 // FUNCTION: SHH 0x10bab2a0 // FUNCTION: SHH 0x10bab2c0 // FUNCTION: SHH 0x10bab2e0 // FUNCTION: SHH 0x10bab300 // FUNCTION: SHH 0x10bab320 // FUNCTION: SHH 0x10bab340 // FUNCTION: SHH 0x10bab360 // FUNCTION: SHH 0x10bab380 // FUNCTION: SHH 0x10bab3b0 // FUNCTION: SHH360 0x82e7e1c0 // FUNCTION: SHH360 0x82e78dc8 // FUNCTION: SHH360 0x82e78e00 // FUNCTION: SHH360 0x82e73748 // FUNCTION: SHH360 0x82e73750 // FUNCTION: SHH360 0x82e737c8 // FUNCTION: SHH360 0x82e737d0 // FUNCTION: SHH360 0x82e737d8 // FUNCTION: SHH360 0x82e737e0 // FUNCTION: SHH360 0x82e737e8 // FUNCTION: SHH360 0x82e737f0 // FUNCTION: SHH360 0x82e737f8 // FUNCTION: SHH360 0x82e73800 // FUNCTION: SHH360 0x82e73810 // FUNCTION: SHH360 0x82e7e228
SCRIPT_SEQUENCE(seq_R2_Hit_Mid_Right, char_script_Human, "R2_Hit_Mid_Right", sq_idx_R2_Hit_Mid_Right) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Mid_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_MidR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Mid_Right) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Mid_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Mid_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Mid_Right) // FUNCTION: SHH 0x10bab3e0 // FUNCTION: SHH 0x10bab430 // FUNCTION: SHH 0x10bab470 // FUNCTION: SHH 0x10bab690 // FUNCTION: SHH 0x10bab6b0 // FUNCTION: SHH 0x10bab700 // FUNCTION: SHH 0x10bab720 // FUNCTION: SHH 0x10bab740 // FUNCTION: SHH 0x10bab760 // FUNCTION: SHH 0x10bab780 // FUNCTION: SHH 0x10bab7a0 // FUNCTION: SHH 0x10bab7c0 // FUNCTION: SHH 0x10bab7e0 // FUNCTION: SHH 0x10bab810 // FUNCTION: SHH360 0x82e7e278 // FUNCTION: SHH360 0x82e78fe8 // FUNCTION: SHH360 0x82e79020 // FUNCTION: SHH360 0x82e73818 // FUNCTION: SHH360 0x82e73820 // FUNCTION: SHH360 0x82e73898 // FUNCTION: SHH360 0x82e738a0 // FUNCTION: SHH360 0x82e738a8 // FUNCTION: SHH360 0x82e738b0 // FUNCTION: SHH360 0x82e738b8 // FUNCTION: SHH360 0x82e738c0 // FUNCTION: SHH360 0x82e738c8 // FUNCTION: SHH360 0x82e738d0 // FUNCTION: SHH360 0x82e738e0 // FUNCTION: SHH360 0x82e7e2e0
short sq_idx_R2_Hit_Low_Front;
SCRIPT_SEQUENCE(seq_R2_Hit_Low_Front, char_script_Human, "R2_Hit_Low_Front", sq_idx_R2_Hit_Low_Front) SCRIPT_SEQUENCE_INIT(seq_R2_Hit_Low_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_LowF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Hit_Low_Front) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R2_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R2_Hit_Low_Front, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R2_Hit_Low_Front) // FUNCTION: SHH 0x10bab840 // FUNCTION: SHH 0x10bab890 // FUNCTION: SHH 0x10bab8d0 // FUNCTION: SHH 0x10babaf0 // FUNCTION: SHH 0x10babb10 // FUNCTION: SHH 0x10babb60 // FUNCTION: SHH 0x10babb80 // FUNCTION: SHH 0x10babba0 // FUNCTION: SHH 0x10babbc0 // FUNCTION: SHH 0x10babbe0 // FUNCTION: SHH 0x10babc00 // FUNCTION: SHH 0x10babc20 // FUNCTION: SHH 0x10babc40 // FUNCTION: SHH 0x10babc70 // FUNCTION: SHH360 0x82e7e330 // FUNCTION: SHH360 0x82e79208 // FUNCTION: SHH360 0x82e79240 // FUNCTION: SHH360 0x82e738e8 // FUNCTION: SHH360 0x82e738f0 // FUNCTION: SHH360 0x82e73968 // FUNCTION: SHH360 0x82e73970 // FUNCTION: SHH360 0x82e73978 // FUNCTION: SHH360 0x82e73980 // FUNCTION: SHH360 0x82e73988 // FUNCTION: SHH360 0x82e73990 // FUNCTION: SHH360 0x82e73998 // FUNCTION: SHH360 0x82e739a0 // FUNCTION: SHH360 0x82e739b0 // FUNCTION: SHH360 0x82e7e398
short sq_idx_R3_Hit_High_Front_Up;
SCRIPT_SEQUENCE(seq_R3_Hit_High_Front_Up, char_script_Human, "R3_Hit_High_Front_Up", sq_idx_R3_Hit_High_Front_Up) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_HighF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Front_Up, char_script_Human) if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Front_Up) short sq_idx_R3_Hit_High_Front_Down; // FUNCTION: SHH 0x10babca0 // FUNCTION: SHH 0x10babcf0 // FUNCTION: SHH 0x10babd30 // FUNCTION: SHH 0x10babf50 // FUNCTION: SHH 0x10babf70 // FUNCTION: SHH 0x10babfc0 // FUNCTION: SHH 0x10babfe0 // FUNCTION: SHH 0x10bac000 // FUNCTION: SHH 0x10bac020 // FUNCTION: SHH 0x10bac040 // FUNCTION: SHH 0x10bac060 // FUNCTION: SHH 0x10bac080 // FUNCTION: SHH 0x10bac0a0 // FUNCTION: SHH 0x10bac0d0 // FUNCTION: SHH360 0x82e7e3e8 // FUNCTION: SHH360 0x82e79428 // FUNCTION: SHH360 0x82e79460 // FUNCTION: SHH360 0x82e739b8 // FUNCTION: SHH360 0x82e739c0 // FUNCTION: SHH360 0x82e73a38 // FUNCTION: SHH360 0x82e73a40 // FUNCTION: SHH360 0x82e73a48 // FUNCTION: SHH360 0x82e73a50 // FUNCTION: SHH360 0x82e73a58 // FUNCTION: SHH360 0x82e73a60 // FUNCTION: SHH360 0x82e73a68 // FUNCTION: SHH360 0x82e73a70 // FUNCTION: SHH360 0x82e73a80 // FUNCTION: SHH360 0x82e7e450
SCRIPT_SEQUENCE(seq_R3_Hit_High_Front_Down, char_script_Human, "R3_Hit_High_Front_Down", sq_idx_R3_Hit_High_Front_Down) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Front_Down) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Front_Down) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Front_Down, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Front_Down) short sq_idx_R3_Hit_High_Front_Left; // FUNCTION: SHH 0x10bac1c0 // FUNCTION: SHH 0x10bac210 // FUNCTION: SHH 0x10bac250 // FUNCTION: SHH 0x10bac470 // FUNCTION: SHH 0x10bac490 // FUNCTION: SHH 0x10bac4e0 // FUNCTION: SHH 0x10bac500 // FUNCTION: SHH 0x10bac520 // FUNCTION: SHH 0x10bac540 // FUNCTION: SHH 0x10bac560 // FUNCTION: SHH 0x10bac580 // FUNCTION: SHH 0x10bac5a0 // FUNCTION: SHH 0x10bac5c0 // FUNCTION: SHH 0x10bac5f0 // FUNCTION: SHH360 0x82e7e4a0 // FUNCTION: SHH360 0x82e79648 // FUNCTION: SHH360 0x82e79680 // FUNCTION: SHH360 0x82e73b98 // FUNCTION: SHH360 0x82e73ba0 // FUNCTION: SHH360 0x82e73c18 // FUNCTION: SHH360 0x82e73c20 // FUNCTION: SHH360 0x82e73c28 // FUNCTION: SHH360 0x82e73c30 // FUNCTION: SHH360 0x82e73c38 // FUNCTION: SHH360 0x82e73c40 // FUNCTION: SHH360 0x82e73c48 // FUNCTION: SHH360 0x82e73c50 // FUNCTION: SHH360 0x82e73c60 // FUNCTION: SHH360 0x82e7e508
SCRIPT_SEQUENCE(seq_R3_Hit_High_Front_Left, char_script_Human, "R3_Hit_High_Front_Left", sq_idx_R3_Hit_High_Front_Left) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_HighFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Front_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Front_Left) short sq_idx_R3_Hit_High_Front_Right; // FUNCTION: SHH 0x10bac620 // FUNCTION: SHH 0x10bac670 // FUNCTION: SHH 0x10bac6b0 // FUNCTION: SHH 0x10bac8d0 // FUNCTION: SHH 0x10bac8f0 // FUNCTION: SHH 0x10bac940 // FUNCTION: SHH 0x10bac960 // FUNCTION: SHH 0x10bac980 // FUNCTION: SHH 0x10bac9a0 // FUNCTION: SHH 0x10bac9c0 // FUNCTION: SHH 0x10bac9e0 // FUNCTION: SHH 0x10baca00 // FUNCTION: SHH 0x10baca20 // FUNCTION: SHH 0x10baca50 // FUNCTION: SHH360 0x82e7e558 // FUNCTION: SHH360 0x82e79868 // FUNCTION: SHH360 0x82e798a0 // FUNCTION: SHH360 0x82e73c68 // FUNCTION: SHH360 0x82e73c70 // FUNCTION: SHH360 0x82e73ce8 // FUNCTION: SHH360 0x82e73cf0 // FUNCTION: SHH360 0x82e73cf8 // FUNCTION: SHH360 0x82e73d00 // FUNCTION: SHH360 0x82e73d08 // FUNCTION: SHH360 0x82e73d10 // FUNCTION: SHH360 0x82e73d18 // FUNCTION: SHH360 0x82e73d20 // FUNCTION: SHH360 0x82e73d30 // FUNCTION: SHH360 0x82e7e5c0
SCRIPT_SEQUENCE(seq_R3_Hit_High_Front_Right, char_script_Human, "R3_Hit_High_Front_Right", sq_idx_R3_Hit_High_Front_Right) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_HighFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Front_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Front_Right) short sq_idx_R3_Hit_High_Back; // FUNCTION: SHH 0x10baca80 // FUNCTION: SHH 0x10bacad0 // FUNCTION: SHH 0x10bacb10 // FUNCTION: SHH 0x10bacd30 // FUNCTION: SHH 0x10bacd50 // FUNCTION: SHH 0x10bacda0 // FUNCTION: SHH 0x10bacdc0 // FUNCTION: SHH 0x10bacde0 // FUNCTION: SHH 0x10bace00 // FUNCTION: SHH 0x10bace20 // FUNCTION: SHH 0x10bace40 // FUNCTION: SHH 0x10bace60 // FUNCTION: SHH 0x10bace80 // FUNCTION: SHH 0x10baceb0 // FUNCTION: SHH360 0x82e7e610 // FUNCTION: SHH360 0x82e79a88 // FUNCTION: SHH360 0x82e79ac0 // FUNCTION: SHH360 0x82e73d38 // FUNCTION: SHH360 0x82e73d40 // FUNCTION: SHH360 0x82e73db8 // FUNCTION: SHH360 0x82e73dc0 // FUNCTION: SHH360 0x82e73dc8 // FUNCTION: SHH360 0x82e73dd0 // FUNCTION: SHH360 0x82e73dd8 // FUNCTION: SHH360 0x82e73de0 // FUNCTION: SHH360 0x82e73de8 // FUNCTION: SHH360 0x82e73df0 // FUNCTION: SHH360 0x82e73e00 // FUNCTION: SHH360 0x82e7e678
SCRIPT_SEQUENCE(seq_R3_Hit_High_Back, char_script_Human, "R3_Hit_High_Back", sq_idx_R3_Hit_High_Back) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Back) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Back, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Back) short sq_idx_R3_Hit_High_Left; // FUNCTION: SHH 0x10bacee0 // FUNCTION: SHH 0x10bacf30 // FUNCTION: SHH 0x10bacf70 // FUNCTION: SHH 0x10bad190 // FUNCTION: SHH 0x10bad1b0 // FUNCTION: SHH 0x10bad200 // FUNCTION: SHH 0x10bad220 // FUNCTION: SHH 0x10bad240 // FUNCTION: SHH 0x10bad260 // FUNCTION: SHH 0x10bad280 // FUNCTION: SHH 0x10bad2a0 // FUNCTION: SHH 0x10bad2c0 // FUNCTION: SHH 0x10bad2e0 // FUNCTION: SHH 0x10bad310 // FUNCTION: SHH360 0x82e7e6c8 // FUNCTION: SHH360 0x82e79ca8 // FUNCTION: SHH360 0x82e79ce0 // FUNCTION: SHH360 0x82e73e08 // FUNCTION: SHH360 0x82e73e10 // FUNCTION: SHH360 0x82e73e88 // FUNCTION: SHH360 0x82e73e90 // FUNCTION: SHH360 0x82e73e98 // FUNCTION: SHH360 0x82e73ea0 // FUNCTION: SHH360 0x82e73ea8 // FUNCTION: SHH360 0x82e73eb0 // FUNCTION: SHH360 0x82e73eb8 // FUNCTION: SHH360 0x82e73ec0 // FUNCTION: SHH360 0x82e73ed0 // FUNCTION: SHH360 0x82e7e730
SCRIPT_SEQUENCE(seq_R3_Hit_High_Left, char_script_Human, "R3_Hit_High_Left", sq_idx_R3_Hit_High_Left) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Left) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Left) short sq_idx_R3_Hit_High_Right; // FUNCTION: SHH 0x10bad340 // FUNCTION: SHH 0x10bad390 // FUNCTION: SHH 0x10bad3d0 // FUNCTION: SHH 0x10bad5f0 // FUNCTION: SHH 0x10bad610 // FUNCTION: SHH 0x10bad660 // FUNCTION: SHH 0x10bad680 // FUNCTION: SHH 0x10bad6a0 // FUNCTION: SHH 0x10bad6c0 // FUNCTION: SHH 0x10bad6e0 // FUNCTION: SHH 0x10bad700 // FUNCTION: SHH 0x10bad720 // FUNCTION: SHH 0x10bad740 // FUNCTION: SHH 0x10bad770 // FUNCTION: SHH360 0x82e7e780 // FUNCTION: SHH360 0x82e79ec8 // FUNCTION: SHH360 0x82e79f00 // FUNCTION: SHH360 0x82e73ed8 // FUNCTION: SHH360 0x82e73ee0 // FUNCTION: SHH360 0x82e73f58 // FUNCTION: SHH360 0x82e73f60 // FUNCTION: SHH360 0x82e73f68 // FUNCTION: SHH360 0x82e73f70 // FUNCTION: SHH360 0x82e73f78 // FUNCTION: SHH360 0x82e73f80 // FUNCTION: SHH360 0x82e73f88 // FUNCTION: SHH360 0x82e73f90 // FUNCTION: SHH360 0x82e73fa0 // FUNCTION: SHH360 0x82e7e7e8
SCRIPT_SEQUENCE(seq_R3_Hit_High_Right, char_script_Human, "R3_Hit_High_Right", sq_idx_R3_Hit_High_Right) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_High_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R2_HighR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_High_Right) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_High_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_High_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_High_Right) // FUNCTION: SHH 0x10bad7a0 // FUNCTION: SHH 0x10bad7f0 // FUNCTION: SHH 0x10bad830 // FUNCTION: SHH 0x10bada50 // FUNCTION: SHH 0x10bada70 // FUNCTION: SHH 0x10badac0 // FUNCTION: SHH 0x10badae0 // FUNCTION: SHH 0x10badb00 // FUNCTION: SHH 0x10badb20 // FUNCTION: SHH 0x10badb40 // FUNCTION: SHH 0x10badb60 // FUNCTION: SHH 0x10badb80 // FUNCTION: SHH 0x10badba0 // FUNCTION: SHH 0x10badbd0 // FUNCTION: SHH360 0x82e7e838 // FUNCTION: SHH360 0x82e7a0e8 // FUNCTION: SHH360 0x82e7a120 // FUNCTION: SHH360 0x82e73fa8 // FUNCTION: SHH360 0x82e73fb0 // FUNCTION: SHH360 0x82e74028 // FUNCTION: SHH360 0x82e74030 // FUNCTION: SHH360 0x82e74038 // FUNCTION: SHH360 0x82e74040 // FUNCTION: SHH360 0x82e74048 // FUNCTION: SHH360 0x82e74050 // FUNCTION: SHH360 0x82e74058 // FUNCTION: SHH360 0x82e74060 // FUNCTION: SHH360 0x82e74070 // FUNCTION: SHH360 0x82e7e8a0
short sq_idx_R3_Hit_Mid_Front_Up;
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Front_Up, char_script_Human, "R3_Hit_Mid_Front_Up", sq_idx_R3_Hit_Mid_Front_Up) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Front_Up) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Front_Up) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Front_Up, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Front_Up) short sq_idx_R3_Hit_Mid_Front_Left; // FUNCTION: SHH 0x10badc00 // FUNCTION: SHH 0x10badc50 // FUNCTION: SHH 0x10badc90 // FUNCTION: SHH 0x10badeb0 // FUNCTION: SHH 0x10baded0 // FUNCTION: SHH 0x10badf20 // FUNCTION: SHH 0x10badf40 // FUNCTION: SHH 0x10badf60 // FUNCTION: SHH 0x10badf80 // FUNCTION: SHH 0x10badfa0 // FUNCTION: SHH 0x10badfc0 // FUNCTION: SHH 0x10badfe0 // FUNCTION: SHH 0x10bae000 // FUNCTION: SHH 0x10bae030 // FUNCTION: SHH360 0x82e7e8f0 // FUNCTION: SHH360 0x82e7a308 // FUNCTION: SHH360 0x82e7a340 // FUNCTION: SHH360 0x82e74078 // FUNCTION: SHH360 0x82e74080 // FUNCTION: SHH360 0x82e740f8 // FUNCTION: SHH360 0x82e74100 // FUNCTION: SHH360 0x82e74108 // FUNCTION: SHH360 0x82e74110 // FUNCTION: SHH360 0x82e74118 // FUNCTION: SHH360 0x82e74120 // FUNCTION: SHH360 0x82e74128 // FUNCTION: SHH360 0x82e74130 // FUNCTION: SHH360 0x82e74140 // FUNCTION: SHH360 0x82e7e958
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Front_Left, char_script_Human, "R3_Hit_Mid_Front_Left", sq_idx_R3_Hit_Mid_Front_Left) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Front_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidFL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Front_Left) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Front_Left, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Front_Left) short sq_idx_R3_Hit_Mid_Front_Right; // FUNCTION: SHH 0x10bae060 // FUNCTION: SHH 0x10bae0b0 // FUNCTION: SHH 0x10bae0f0 // FUNCTION: SHH 0x10bae310 // FUNCTION: SHH 0x10bae330 // FUNCTION: SHH 0x10bae380 // FUNCTION: SHH 0x10bae3a0 // FUNCTION: SHH 0x10bae3c0 // FUNCTION: SHH 0x10bae3e0 // FUNCTION: SHH 0x10bae400 // FUNCTION: SHH 0x10bae420 // FUNCTION: SHH 0x10bae440 // FUNCTION: SHH 0x10bae460 // FUNCTION: SHH 0x10bae490 // FUNCTION: SHH360 0x82e7e9a8 // FUNCTION: SHH360 0x82e7a528 // FUNCTION: SHH360 0x82e7a560 // FUNCTION: SHH360 0x82e74148 // FUNCTION: SHH360 0x82e74150 // FUNCTION: SHH360 0x82e741c8 // FUNCTION: SHH360 0x82e741d0 // FUNCTION: SHH360 0x82e741d8 // FUNCTION: SHH360 0x82e741e0 // FUNCTION: SHH360 0x82e741e8 // FUNCTION: SHH360 0x82e741f0 // FUNCTION: SHH360 0x82e741f8 // FUNCTION: SHH360 0x82e74200 // FUNCTION: SHH360 0x82e74210 // FUNCTION: SHH360 0x82e7ea10
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Front_Right, char_script_Human, "R3_Hit_Mid_Front_Right", sq_idx_R3_Hit_Mid_Front_Right) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Front_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidFR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Front_Right) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Front_Right, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Front_Right) short sq_idx_R3_Hit_Mid_Front; // FUNCTION: SHH 0x10bae4c0 // FUNCTION: SHH 0x10bae510 // FUNCTION: SHH 0x10bae550 // FUNCTION: SHH 0x10bae770 // FUNCTION: SHH 0x10bae790 // FUNCTION: SHH 0x10bae7e0 // FUNCTION: SHH 0x10bae800 // FUNCTION: SHH 0x10bae820 // FUNCTION: SHH 0x10bae840 // FUNCTION: SHH 0x10bae860 // FUNCTION: SHH 0x10bae880 // FUNCTION: SHH 0x10bae8a0 // FUNCTION: SHH 0x10bae8c0 // FUNCTION: SHH 0x10bae8f0 // FUNCTION: SHH360 0x82e7ea60 // FUNCTION: SHH360 0x82e7a748 // FUNCTION: SHH360 0x82e7a780 // FUNCTION: SHH360 0x82e74218 // FUNCTION: SHH360 0x82e74220 // FUNCTION: SHH360 0x82e74298 // FUNCTION: SHH360 0x82e742a0 // FUNCTION: SHH360 0x82e742a8 // FUNCTION: SHH360 0x82e742b0 // FUNCTION: SHH360 0x82e742b8 // FUNCTION: SHH360 0x82e742c0 // FUNCTION: SHH360 0x82e742c8 // FUNCTION: SHH360 0x82e742d0 // FUNCTION: SHH360 0x82e742e0 // FUNCTION: SHH360 0x82e7eac8
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Front, char_script_Human, "R3_Hit_Mid_Front", sq_idx_R3_Hit_Mid_Front) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Front) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidF"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Front) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Front, char_script_Human) if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Front) short sq_idx_R3_Hit_Mid_Back; // FUNCTION: SHH 0x10bae920 // FUNCTION: SHH 0x10bae970 // FUNCTION: SHH 0x10bae9b0 // FUNCTION: SHH 0x10baebd0 // FUNCTION: SHH 0x10baebf0 // FUNCTION: SHH 0x10baec40 // FUNCTION: SHH 0x10baec60 // FUNCTION: SHH 0x10baec80 // FUNCTION: SHH 0x10baeca0 // FUNCTION: SHH 0x10baecc0 // FUNCTION: SHH 0x10baece0 // FUNCTION: SHH 0x10baed00 // FUNCTION: SHH 0x10baed20 // FUNCTION: SHH 0x10baed50 // FUNCTION: SHH360 0x82e7eb18 // FUNCTION: SHH360 0x82e7a968 // FUNCTION: SHH360 0x82e7a9a0 // FUNCTION: SHH360 0x82e742e8 // FUNCTION: SHH360 0x82e742f0 // FUNCTION: SHH360 0x82e74368 // FUNCTION: SHH360 0x82e74370 // FUNCTION: SHH360 0x82e74378 // FUNCTION: SHH360 0x82e74380 // FUNCTION: SHH360 0x82e74388 // FUNCTION: SHH360 0x82e74390 // FUNCTION: SHH360 0x82e74398 // FUNCTION: SHH360 0x82e743a0 // FUNCTION: SHH360 0x82e743b0 // FUNCTION: SHH360 0x82e7eb80
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Back, char_script_Human, "R3_Hit_Mid_Back", sq_idx_R3_Hit_Mid_Back) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Back) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidB"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Back) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Back, char_script_Human) if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Back) short sq_idx_R3_Hit_Mid_Left; // FUNCTION: SHH 0x10baee40 // FUNCTION: SHH 0x10baee90 // FUNCTION: SHH 0x10baeed0 // FUNCTION: SHH 0x10baf0f0 // FUNCTION: SHH 0x10baf110 // FUNCTION: SHH 0x10baf160 // FUNCTION: SHH 0x10baf180 // FUNCTION: SHH 0x10baf1a0 // FUNCTION: SHH 0x10baf1c0 // FUNCTION: SHH 0x10baf1e0 // FUNCTION: SHH 0x10baf200 // FUNCTION: SHH 0x10baf220 // FUNCTION: SHH 0x10baf240 // FUNCTION: SHH 0x10baf270 // FUNCTION: SHH360 0x82e7ebd0 // FUNCTION: SHH360 0x82e7ab88 // FUNCTION: SHH360 0x82e7abc0 // FUNCTION: SHH360 0x82e744c8 // FUNCTION: SHH360 0x82e744d0 // FUNCTION: SHH360 0x82e74548 // FUNCTION: SHH360 0x82e74550 // FUNCTION: SHH360 0x82e74558 // FUNCTION: SHH360 0x82e74560 // FUNCTION: SHH360 0x82e74568 // FUNCTION: SHH360 0x82e74570 // FUNCTION: SHH360 0x82e74578 // FUNCTION: SHH360 0x82e74580 // FUNCTION: SHH360 0x82e74590 // FUNCTION: SHH360 0x82e7ec38
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Left, char_script_Human, "R3_Hit_Mid_Left", sq_idx_R3_Hit_Mid_Left) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Left) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Left) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Left, char_script_Human) if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Left) short sq_idx_R3_Hit_Mid_Right; // FUNCTION: SHH 0x10baf360 // FUNCTION: SHH 0x10baf3b0 // FUNCTION: SHH 0x10baf3f0 // FUNCTION: SHH 0x10baf610 // FUNCTION: SHH 0x10baf630 // FUNCTION: SHH 0x10baf680 // FUNCTION: SHH 0x10baf6a0 // FUNCTION: SHH 0x10baf6c0 // FUNCTION: SHH 0x10baf6e0 // FUNCTION: SHH 0x10baf700 // FUNCTION: SHH 0x10baf720 // FUNCTION: SHH 0x10baf740 // FUNCTION: SHH 0x10baf760 // FUNCTION: SHH 0x10baf790 // FUNCTION: SHH360 0x82e7ec88 // FUNCTION: SHH360 0x82e7ada8 // FUNCTION: SHH360 0x82e7ade0 // FUNCTION: SHH360 0x82e746a8 // FUNCTION: SHH360 0x82e746b0 // FUNCTION: SHH360 0x82e74728 // FUNCTION: SHH360 0x82e74730 // FUNCTION: SHH360 0x82e74738 // FUNCTION: SHH360 0x82e74740 // FUNCTION: SHH360 0x82e74748 // FUNCTION: SHH360 0x82e74750 // FUNCTION: SHH360 0x82e74758 // FUNCTION: SHH360 0x82e74760 // FUNCTION: SHH360 0x82e74770 // FUNCTION: SHH360 0x82e7ecf0
SCRIPT_SEQUENCE(seq_R3_Hit_Mid_Right, char_script_Human, "R3_Hit_Mid_Right", sq_idx_R3_Hit_Mid_Right) SCRIPT_SEQUENCE_INIT(seq_R3_Hit_Mid_Right) m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_R3_MidR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Hit_Mid_Right) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AI_NotifySound(16, 1.0f, false, 0, 0, false); c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f);) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(3, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_DisableMomentum();) SCRIPT_SEQUENCE_EVENT(seq_R3_Hit_Mid_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_TICK(seq_R3_Hit_Mid_Right, char_script_Human) if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Hit_Mid_Right) // FUNCTION: SHH 0x10baf880 // FUNCTION: SHH 0x10baf8d0 // FUNCTION: SHH 0x10baf910 // FUNCTION: SHH 0x10bafb30 // FUNCTION: SHH 0x10bafb50 // FUNCTION: SHH 0x10bafba0 // FUNCTION: SHH 0x10bafbc0 // FUNCTION: SHH 0x10bafbe0 // FUNCTION: SHH 0x10bafc00 // FUNCTION: SHH 0x10bafc20 // FUNCTION: SHH 0x10bafc40 // FUNCTION: SHH 0x10bafc60 // FUNCTION: SHH 0x10bafc80 // FUNCTION: SHH 0x10bafcb0 // FUNCTION: SHH360 0x82e7ed40 // FUNCTION: SHH360 0x82e7afc8 // FUNCTION: SHH360 0x82e7b000 // FUNCTION: SHH360 0x82e74888 // FUNCTION: SHH360 0x82e74890 // FUNCTION: SHH360 0x82e74908 // FUNCTION: SHH360 0x82e74910 // FUNCTION: SHH360 0x82e74918 // FUNCTION: SHH360 0x82e74920 // FUNCTION: SHH360 0x82e74928 // FUNCTION: SHH360 0x82e74930 // FUNCTION: SHH360 0x82e74938 // FUNCTION: SHH360 0x82e74940 // FUNCTION: SHH360 0x82e74950 // FUNCTION: SHH360 0x82e7eda8









short sq_idx_Human_Saw_React;
SCRIPT_SEQUENCE(seq_Human_Saw_React, char_script_Human, "Human_Saw_React", sq_idx_Human_Saw_React) // FUNCTION: SHH 0x10bafda0 // FUNCTION: SHH360 0x82e7edf8

SCRIPT_SEQUENCE_INIT(seq_Human_Saw_React) // FUNCTION: SHH 0x10bafdf0 // FUNCTION: SHH360 0x82e7b1e8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R1_MidF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Human_Saw_React) // FUNCTION: SHH 0x10bafe40 // FUNCTION: SHH360 0x82e7b228
	SCRIPT_SEQUENCE_EVENT(seq_Human_Saw_React, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bafec0 // FUNCTION: SHH360 0x82e74a68
	SCRIPT_SEQUENCE_EVENT(seq_Human_Saw_React, char_script_Human, TFrameRangeCondition condition(0, -1, -1), if ((c.Sequence_GetTick(0) % 7) == 1) { c.Phys_Nudge(0.0f, 0.0f, -2.5f); }) // FUNCTION: SHH 0x10bafee0 // FUNCTION: SHH360 0x82e74a70


SCRIPT_SEQUENCE_TICK(seq_Human_Saw_React, char_script_Human) // FUNCTION: SHH 0x10baff30 // FUNCTION: SHH360 0x82e74af0
	if (!(c.Health_GetPoints() > 0.0f)) { c.BlendFromCommittedState(-1, -1); } else { if (!c.Target_IsSqCat(_sqcat_attack, -1) || c.Target_DistanceBeyond(60.0f, c.stalkTarget)) { c.Blend(sq_idx_R2_Hit_High_Front_Up, 0, 10, false); } } if (c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }








SCRIPT_SEQUENCE_INSTANCE(seq_Human_Saw_React) // FUNCTION: SHH360 0x82e7ee60



short sq_idx_Human_Cough_React;
SCRIPT_SEQUENCE(seq_Human_Cough_React, char_script_Human, "Human_Cough_React", sq_idx_Human_Cough_React) // FUNCTION: SHH 0x10bb0000 // FUNCTION: SHH360 0x82e7eeb0

SCRIPT_SEQUENCE_INIT(seq_Human_Cough_React) // FUNCTION: SHH 0x10bb0050 // FUNCTION: SHH360 0x82e7b2d0
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_cower_cough";
	m_speed = 1.2f;


SCRIPT_SEQUENCE_EVENTS(seq_Human_Cough_React) // FUNCTION: SHH 0x10bb00a0 // FUNCTION: SHH360 0x82e7b310
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb0370 // FUNCTION: SHH360 0x82e74bc8
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.tTicksSpentInSeq = 0;
		c.rHumanGrapplePowerPool = 0.0f;
		c.rEnemyGrapplePower = 0.0f;
		c.tImmuneToSmogProj = 9999;
		c.tTicksUntilSmogPwrCountsDown = 0;
		if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
			c.Hud_TriggerStrugglePrompt(STRUGGLE_COMMAND(6));) // FUNCTION: SHH 0x10bb0390 // FUNCTION: SHH360 0x82e74bd0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Hud_UntriggerStrugglePrompt(); } c.tBlockTappedRecently = 15; c.tImmuneToSmogProj = 200;) // FUNCTION: SHH 0x10bb0480 // FUNCTION: SHH360 0x82e74c80




	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb04f0 // FUNCTION: SHH360 0x82e74d08



	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10bb0520 // FUNCTION: SHH360 0x82e74d18
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.FX_SpawnTransient(c.fxSawEngineSmoke, TIDStringLiteral("IDS_FX_HUMAN_COUGH")); c.FX_AttachBone(c.fxSawEngineSmoke, TIDStringLiteral("tongue"), true, 0); c.FX_SendEvent(c.fxSawEngineSmoke, PEM_TRIGGER);) // FUNCTION: SHH 0x10bb0540 // FUNCTION: SHH360 0x82e74d20

	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(21, 109, -1), ) // FUNCTION: SHH 0x10bb0620 // FUNCTION: SHH360 0x82e74dc0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(110, 110, 0), c.FX_SpawnTransient(c.fxSawEngineSmoke, TIDStringLiteral("IDS_FX_HUMAN_COUGH")); c.FX_AttachBone(c.fxSawEngineSmoke, TIDStringLiteral("tongue"), true, 0); c.FX_SendEvent(c.fxSawEngineSmoke, PEM_TRIGGER);) // FUNCTION: SHH 0x10bb0640 // FUNCTION: SHH360 0x82e74dc8

	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(111, 114, -1), ) // FUNCTION: SHH 0x10bb0720 // FUNCTION: SHH360 0x82e74e68
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(115, 115, 0),
		c.rHumanGrapplePowerPool = 0.0f;) // FUNCTION: SHH 0x10bb0740 // FUNCTION: SHH360 0x82e74e70


	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_React, char_script_Human, TFrameRangeCondition condition(116, 150, -1), ) // FUNCTION: SHH 0x10bb0770 // FUNCTION: SHH360 0x82e74e80
SCRIPT_SEQUENCE_TICK(seq_Human_Cough_React, char_script_Human) // FUNCTION: SHH 0x10bb0790 // STUB: SHH360 0x82e74e88
	c.tTicksSpentInSeq++;
	if (c.gbCommand_WasOn(STRUGGLE_COMMAND(6), 0, 0, 2))
		c.rHumanGrapplePowerPool += 1.0f;
	int iAnimTick = c.Anim_GetTick(0);
	if (c.rHumanGrapplePowerPool <= 5.0 && ((iAnimTick >= 25 && iAnimTick < 48) || (iAnimTick >= 115 && iAnimTick < 136)))
		c.Anim_SetSpeed(c.rHumanGrapplePowerPool * 0.3f + 0.3f, 0);
	else
		c.Anim_SetSpeed(1.2f, 0);
	if (!(c.Health_GetPoints() > 0.0f))
		c.BlendFromCommittedState(-1, -1);
SCRIPT_SEQUENCE_INSTANCE(seq_Human_Cough_React) // FUNCTION: SHH360 0x82e7ef18



short sq_idx_Human_Cough_Short;
SCRIPT_SEQUENCE(seq_Human_Cough_Short, char_script_Human, "Human_Cough_Short", sq_idx_Human_Cough_Short) // FUNCTION: SHH 0x10bb08f0 // FUNCTION: SHH360 0x82e7ef68

SCRIPT_SEQUENCE_INIT(seq_Human_Cough_Short) // FUNCTION: SHH 0x10bb0940 // FUNCTION: SHH360 0x82e7b5a8
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_cower_cough";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_Human_Cough_Short) // FUNCTION: SHH 0x10bb0990 // FUNCTION: SHH360 0x82e7b5e8
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb0b10 // FUNCTION: SHH360 0x82e74f88
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.tTicksSpentInSeq = 0;
		c.rHumanGrapplePowerPool = 0.0f;
		c.rEnemyGrapplePower = 0.0f;
		c.tImmuneToSmogProj = 9999;
		c.tTicksUntilSmogPwrCountsDown = 0;
		if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
			c.Hud_TriggerStrugglePrompt(STRUGGLE_COMMAND(6));) // FUNCTION: SHH 0x10bb0b30 // FUNCTION: SHH360 0x82e74f90
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Hud_UntriggerStrugglePrompt(); } c.tBlockTappedRecently = 15; c.tImmuneToSmogProj = 200;) // FUNCTION: SHH 0x10bb0c20 // FUNCTION: SHH360 0x82e75040




	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb0c90 // FUNCTION: SHH360 0x82e750c8



	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10bb0cc0 // FUNCTION: SHH360 0x82e750d8
	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.FX_SpawnTransient(c.fxSawEngineSmoke, TIDStringLiteral("IDS_FX_HUMAN_COUGH")); c.FX_AttachBone(c.fxSawEngineSmoke, TIDStringLiteral("tongue"), true, 0); c.FX_SendEvent(c.fxSawEngineSmoke, PEM_TRIGGER);) // FUNCTION: SHH 0x10bb0ce0 // FUNCTION: SHH360 0x82e750e0

	SCRIPT_SEQUENCE_EVENT(seq_Human_Cough_Short, char_script_Human, TFrameRangeCondition condition(21, 80, -1), ) // FUNCTION: SHH 0x10bb0dc0 // FUNCTION: SHH360 0x82e75180
SCRIPT_SEQUENCE_TICK(seq_Human_Cough_Short, char_script_Human) // FUNCTION: SHH 0x10bb0de0 // STUB: SHH360 0x82e75188
	c.tTicksSpentInSeq++;
	if (c.gbCommand_WasOn(STRUGGLE_COMMAND(6), 0, 0, 2))
		c.rHumanGrapplePowerPool += 1.0f;
	int iAnimTick = c.Anim_GetTick(0);
	if (c.rHumanGrapplePowerPool <= 5.0 && (iAnimTick >= 25 && iAnimTick < 48))
		c.Anim_SetSpeed(c.rHumanGrapplePowerPool * 0.3f + 0.3f, 0);
	else
		c.Anim_SetSpeed(1.2f, 0);
	if (!(c.Health_GetPoints() > 0.0f))
		c.BlendFromCommittedState(-1, -1);
SCRIPT_SEQUENCE_INSTANCE(seq_Human_Cough_Short) // FUNCTION: SHH360 0x82e7efd0



short sq_idx_Human_Stunned_Base;
SCRIPT_SEQUENCE(seq_Human_Stunned_Base, char_script_Human, "Human_Stunned_Base", sq_idx_Human_Stunned_Base) // FUNCTION: SHH 0x10bb0f30 // FUNCTION: SHH360 0x82e7f020

SCRIPT_SEQUENCE_INIT(seq_Human_Stunned_Base) // FUNCTION: SHH 0x10bb0f80 // FUNCTION: SHH360 0x82e7ffa0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Idle_v1";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Human_Stunned_Base) // FUNCTION: SHH 0x10bb1070 // FUNCTION: SHH360 0x82e7b758
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_Base, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb1110 // FUNCTION: SHH360 0x82e75278
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_Base, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), const int iRand = c.giRandom(1, 4); if (iRand == 2) { c.Blend(sq_idx_Human_Stunned_2, 0, 10, false); } else if (iRand == 3) { c.Blend(sq_idx_Human_Stunned_3, 0, 10, false); } else if (iRand == 4) { c.Blend(sq_idx_Human_Stunned_4, 0, 10, false); } else { c.iTimeSpentInSeq = 0; }) // FUNCTION: SHH 0x10bb1130 // FUNCTION: SHH360 0x82e75280










	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_Base, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb11c0 // FUNCTION: SHH360 0x82e75368
SCRIPT_SEQUENCE_TICK(seq_Human_Stunned_Base, char_script_Human) // FUNCTION: SHH 0x10bb11e0 // FUNCTION: SHH360 0x82e75370
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1; if (c.iTimeSpentInSeq > 200 && !c.bPermanentStun) { c.Stun_Change(10.0f); const int iRand = c.giRandom(1, 3); if (iRand == 1) { c.Blend(sq_idx_Human_StunRecover_1, 0, 10, false); } else if (iRand == 2) { c.Blend(sq_idx_Human_StunRecover_2, 0, 10, false); } else if (iRand == 3) { c.Blend(sq_idx_Human_StunRecover_3, 0, 10, false); } }













SCRIPT_SEQUENCE_INSTANCE(seq_Human_Stunned_Base) // FUNCTION: SHH360 0x82e7f088



short sq_idx_Human_Stunned_2;
SCRIPT_SEQUENCE(seq_Human_Stunned_2, char_script_Human, "Human_Stunned_2", sq_idx_Human_Stunned_2) // FUNCTION: SHH 0x10bb12c0 // FUNCTION: SHH360 0x82e7f0d8

SCRIPT_SEQUENCE_INIT(seq_Human_Stunned_2) // FUNCTION: SHH 0x10bb1310 // FUNCTION: SHH360 0x82e80068
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Idle_v2";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Human_Stunned_2) // FUNCTION: SHH 0x10bb1400 // FUNCTION: SHH360 0x82e7b818
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb14a0 // FUNCTION: SHH360 0x82e75428
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.iTimeSpentInSeq = 0;) // FUNCTION: SHH 0x10bb14c0 // FUNCTION: SHH360 0x82e75430
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_2, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb14f0 // FUNCTION: SHH360 0x82e75440
SCRIPT_SEQUENCE_TICK(seq_Human_Stunned_2, char_script_Human) // FUNCTION: SHH 0x10bb1510 // FUNCTION: SHH360 0x82e75448
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1; if (c.iTimeSpentInSeq > 200 && !c.bPermanentStun) { c.Stun_Change(10.0f); const int iRand = c.giRandom(1, 3); if (iRand == 1) { c.Blend(sq_idx_Human_StunRecover_1, 0, 10, false); } else if (iRand == 2) { c.Blend(sq_idx_Human_StunRecover_2, 0, 10, false); } else if (iRand == 3) { c.Blend(sq_idx_Human_StunRecover_3, 0, 10, false); } }













SCRIPT_SEQUENCE_INSTANCE(seq_Human_Stunned_2) // FUNCTION: SHH360 0x82e7f140



short sq_idx_Human_Stunned_3;
SCRIPT_SEQUENCE(seq_Human_Stunned_3, char_script_Human, "Human_Stunned_3", sq_idx_Human_Stunned_3) // FUNCTION: SHH 0x10bb15f0 // FUNCTION: SHH360 0x82e7f190

SCRIPT_SEQUENCE_INIT(seq_Human_Stunned_3) // FUNCTION: SHH 0x10bb1640 // FUNCTION: SHH360 0x82e80130
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Idle_v3";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Human_Stunned_3) // FUNCTION: SHH 0x10bb1730 // FUNCTION: SHH360 0x82e7b8d8
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb17d0 // FUNCTION: SHH360 0x82e75500
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.iTimeSpentInSeq = 0;) // FUNCTION: SHH 0x10bb17f0 // FUNCTION: SHH360 0x82e75508
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_3, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb1820 // FUNCTION: SHH360 0x82e75518
SCRIPT_SEQUENCE_TICK(seq_Human_Stunned_3, char_script_Human) // FUNCTION: SHH 0x10bb1840 // FUNCTION: SHH360 0x82e75520
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1; if (c.iTimeSpentInSeq > 200 && !c.bPermanentStun) { c.Stun_Change(10.0f); const int iRand = c.giRandom(1, 3); if (iRand == 1) { c.Blend(sq_idx_Human_StunRecover_1, 0, 10, false); } else if (iRand == 2) { c.Blend(sq_idx_Human_StunRecover_2, 0, 10, false); } else if (iRand == 3) { c.Blend(sq_idx_Human_StunRecover_3, 0, 10, false); } }













SCRIPT_SEQUENCE_INSTANCE(seq_Human_Stunned_3) // FUNCTION: SHH360 0x82e7f1f8



short sq_idx_Human_Stunned_4;
SCRIPT_SEQUENCE(seq_Human_Stunned_4, char_script_Human, "Human_Stunned_4", sq_idx_Human_Stunned_4) // FUNCTION: SHH 0x10bb1920 // FUNCTION: SHH360 0x82e7f248

SCRIPT_SEQUENCE_INIT(seq_Human_Stunned_4) // FUNCTION: SHH 0x10bb1970 // FUNCTION: SHH360 0x82e801f8
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Idle_v4";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Human_Stunned_4) // FUNCTION: SHH 0x10bb1a60 // FUNCTION: SHH360 0x82e7b998
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_4, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb1b00 // FUNCTION: SHH360 0x82e755d8
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_4, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.iTimeSpentInSeq = 0;) // FUNCTION: SHH 0x10bb1b20 // FUNCTION: SHH360 0x82e755e0
	SCRIPT_SEQUENCE_EVENT(seq_Human_Stunned_4, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb1b50 // FUNCTION: SHH360 0x82e755f0
SCRIPT_SEQUENCE_TICK(seq_Human_Stunned_4, char_script_Human) // FUNCTION: SHH 0x10bb1b70 // FUNCTION: SHH360 0x82e755f8
	c.iTimeSpentInSeq = c.iTimeSpentInSeq + 1; if (c.iTimeSpentInSeq > 200 && !c.bPermanentStun) { c.Stun_Change(10.0f); const int iRand = c.giRandom(1, 3); if (iRand == 1) { c.Blend(sq_idx_Human_StunRecover_1, 0, 10, false); } else if (iRand == 2) { c.Blend(sq_idx_Human_StunRecover_2, 0, 10, false); } else if (iRand == 3) { c.Blend(sq_idx_Human_StunRecover_3, 0, 10, false); } }













SCRIPT_SEQUENCE_INSTANCE(seq_Human_Stunned_4) // FUNCTION: SHH360 0x82e7f2b0




short sq_idx_Human_StunRecover_1;
SCRIPT_SEQUENCE(seq_Human_StunRecover_1, char_script_Human, "Human_StunRecover_1", sq_idx_Human_StunRecover_1) // FUNCTION: SHH 0x10bb1c50 // FUNCTION: SHH360 0x82e7f300

SCRIPT_SEQUENCE_INIT(seq_Human_StunRecover_1) // FUNCTION: SHH 0x10bb1ca0 // FUNCTION: SHH360 0x82e802c0
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Recovery_v1";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Human_StunRecover_1) // FUNCTION: SHH 0x10bb1d90 // FUNCTION: SHH360 0x82e7ba58
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb1e30 // FUNCTION: SHH360 0x82e756b0
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb1e50 // FUNCTION: SHH360 0x82e756b8


	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_1, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb1e80 // FUNCTION: SHH360 0x82e756c8
SCRIPT_SEQUENCE_TICK(seq_Human_StunRecover_1, char_script_Human) // FUNCTION: SHH 0x10bb1ea0 // FUNCTION: SHH360 0x82e756d0

SCRIPT_SEQUENCE_INSTANCE(seq_Human_StunRecover_1) // FUNCTION: SHH360 0x82e7f368



short sq_idx_Human_StunRecover_2;
SCRIPT_SEQUENCE(seq_Human_StunRecover_2, char_script_Human, "Human_StunRecover_2", sq_idx_Human_StunRecover_2) // FUNCTION: SHH 0x10bb1ed0 // FUNCTION: SHH360 0x82e7f3b8

SCRIPT_SEQUENCE_INIT(seq_Human_StunRecover_2) // FUNCTION: SHH 0x10bb1f20 // FUNCTION: SHH360 0x82e80378
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Recovery_v2";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Human_StunRecover_2) // FUNCTION: SHH 0x10bb2010 // FUNCTION: SHH360 0x82e7bb18
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb20b0 // FUNCTION: SHH360 0x82e756d8
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb20d0 // FUNCTION: SHH360 0x82e756e0


	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_2, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb2100 // FUNCTION: SHH360 0x82e756f0
SCRIPT_SEQUENCE_TICK(seq_Human_StunRecover_2, char_script_Human) // FUNCTION: SHH 0x10bb2120 // FUNCTION: SHH360 0x82e756f8

SCRIPT_SEQUENCE_INSTANCE(seq_Human_StunRecover_2) // FUNCTION: SHH360 0x82e7f420



short sq_idx_Human_StunRecover_3;
SCRIPT_SEQUENCE(seq_Human_StunRecover_3, char_script_Human, "Human_StunRecover_3", sq_idx_Human_StunRecover_3) // FUNCTION: SHH 0x10bb2150 // FUNCTION: SHH360 0x82e7f470

SCRIPT_SEQUENCE_INIT(seq_Human_StunRecover_3) // FUNCTION: SHH 0x10bb21a0 // FUNCTION: SHH360 0x82e80430
	m_defaultCategory.Set(_sqcat_stunned);
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_animName = "ODR_Stunned_Recovery_v3";
	m_speed = 1.0f;



SCRIPT_SEQUENCE_EVENTS(seq_Human_StunRecover_3) // FUNCTION: SHH 0x10bb2290 // FUNCTION: SHH360 0x82e7bbd8
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb2370 // FUNCTION: SHH360 0x82e75700
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb2390 // FUNCTION: SHH360 0x82e75708


	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_3, char_script_Human, TFrameRangeCondition condition(0, 50, -1), ) // FUNCTION: SHH 0x10bb23c0 // FUNCTION: SHH360 0x82e75718
	SCRIPT_SEQUENCE_EVENT(seq_Human_StunRecover_3, char_script_Human, TFrameRangeCondition condition(51, -1, -1), c.AI_Blend(c.gbCommand_WasOn(6, 0, 0, 2) && (true ? !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) : !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) && c.Control_DetermineStickInput(true, -90.0f, 90.0f), sq_idx_DodgeRoll_Left, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(6, 0, 0, 2) && (true ? !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) : !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_DodgeRoll_Right, 0, 10, false, 24);) // FUNCTION: SHH 0x10bb23e0 // FUNCTION: SHH360 0x82e75720


SCRIPT_SEQUENCE_TICK(seq_Human_StunRecover_3, char_script_Human) // FUNCTION: SHH 0x10bb25b0 // FUNCTION: SHH360 0x82e75858



SCRIPT_SEQUENCE_INSTANCE(seq_Human_StunRecover_3) // FUNCTION: SHH360 0x82e7f4d8









short sq_idx_Knife_WallRecoil_R;
SCRIPT_SEQUENCE(seq_Knife_WallRecoil_R, char_script_Human, "Knife_WallRecoil_R", sq_idx_Knife_WallRecoil_R) // FUNCTION: SHH 0x10bb25e0 // FUNCTION: SHH360 0x82e7f528

SCRIPT_SEQUENCE_INIT(seq_Knife_WallRecoil_R) // FUNCTION: SHH 0x10bb2630 // FUNCTION: SHH360 0x82e7bcd0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_knife_bounceback";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_WallRecoil_R) // FUNCTION: SHH 0x10bb2670 // FUNCTION: SHH360 0x82e7bd08
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_R, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb2730 // FUNCTION: SHH360 0x82e75860
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb2750
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb2780 // FUNCTION: SHH360 0x82e75868
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_R, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb27b0 // FUNCTION: SHH360 0x82e75878
SCRIPT_SEQUENCE_TICK(seq_Knife_WallRecoil_R, char_script_Human) // FUNCTION: SHH 0x10bb27d0 // FUNCTION: SHH360 0x82e75880
SCRIPT_SEQUENCE_INSTANCE(seq_Knife_WallRecoil_R) // FUNCTION: SHH360 0x82e7f590



short sq_idx_Knife_WallRecoil_L;
SCRIPT_SEQUENCE(seq_Knife_WallRecoil_L, char_script_Human, "Knife_WallRecoil_L", sq_idx_Knife_WallRecoil_L) // FUNCTION: SHH 0x10bb2800 // FUNCTION: SHH360 0x82e7f5e0

SCRIPT_SEQUENCE_INIT(seq_Knife_WallRecoil_L) // FUNCTION: SHH 0x10bb2850 // FUNCTION: SHH360 0x82e7bdc8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_knife_bounceback";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Knife_WallRecoil_L) // FUNCTION: SHH 0x10bb2890 // FUNCTION: SHH360 0x82e7be00
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_L, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb2950 // FUNCTION: SHH360 0x82e75888
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb2970
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb29a0 // FUNCTION: SHH360 0x82e75890
	SCRIPT_SEQUENCE_EVENT(seq_Knife_WallRecoil_L, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb29d0 // FUNCTION: SHH360 0x82e758a0
SCRIPT_SEQUENCE_TICK(seq_Knife_WallRecoil_L, char_script_Human) // FUNCTION: SHH 0x10bb29f0 // FUNCTION: SHH360 0x82e758a8
SCRIPT_SEQUENCE_INSTANCE(seq_Knife_WallRecoil_L) // FUNCTION: SHH360 0x82e7f648




short sq_idx_Pipe_WallRecoil_R;
SCRIPT_SEQUENCE(seq_Pipe_WallRecoil_R, char_script_Human, "Pipe_WallRecoil_R", sq_idx_Pipe_WallRecoil_R) // FUNCTION: SHH 0x10bb2a20 // FUNCTION: SHH360 0x82e7f698

SCRIPT_SEQUENCE_INIT(seq_Pipe_WallRecoil_R) // FUNCTION: SHH 0x10bb2a70 // FUNCTION: SHH360 0x82e804e8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "alx_pipe_bounceback";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_WallRecoil_R) // FUNCTION: SHH 0x10bb2b50 // FUNCTION: SHH360 0x82e7bec0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_R, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb2c10 // FUNCTION: SHH360 0x82e758b0
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb2c30
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb2c60 // FUNCTION: SHH360 0x82e758b8
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_R, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb2c90 // FUNCTION: SHH360 0x82e758c8
SCRIPT_SEQUENCE_TICK(seq_Pipe_WallRecoil_R, char_script_Human) // FUNCTION: SHH 0x10bb2cb0 // FUNCTION: SHH360 0x82e758d0
SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_WallRecoil_R) // FUNCTION: SHH360 0x82e7f700



short sq_idx_Pipe_WallRecoil_L;
SCRIPT_SEQUENCE(seq_Pipe_WallRecoil_L, char_script_Human, "Pipe_WallRecoil_L", sq_idx_Pipe_WallRecoil_L) // FUNCTION: SHH 0x10bb2ce0 // FUNCTION: SHH360 0x82e7f750

SCRIPT_SEQUENCE_INIT(seq_Pipe_WallRecoil_L) // FUNCTION: SHH 0x10bb2d30 // FUNCTION: SHH360 0x82e80598
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnPipe"));
	m_ScriptBinds.Add(TString("wpnPipeUpg"));
	m_animName = "ALX_Pipe_ComboL_Recoil";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Pipe_WallRecoil_L) // FUNCTION: SHH 0x10bb2e10 // FUNCTION: SHH360 0x82e7bf80
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_L, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb2f10 // FUNCTION: SHH360 0x82e758d8
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb2f30
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 20);) // FUNCTION: SHH 0x10bb2f60 // FUNCTION: SHH360 0x82e758e0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_L, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10bb2f90 // FUNCTION: SHH360 0x82e758f0
	SCRIPT_SEQUENCE_EVENT(seq_Pipe_WallRecoil_L, char_script_Human, TFrameRangeCondition condition(20, 22, 10), ) // FUNCTION: SHH 0x10bb2fb0 // FUNCTION: SHH360 0x82e758f8
SCRIPT_SEQUENCE_TICK(seq_Pipe_WallRecoil_L, char_script_Human) // FUNCTION: SHH 0x10bb2fd0 // FUNCTION: SHH360 0x82e75900
SCRIPT_SEQUENCE_INSTANCE(seq_Pipe_WallRecoil_L) // FUNCTION: SHH360 0x82e7f7b8




short sq_idx_Axe_WallRecoil_R;
SCRIPT_SEQUENCE(seq_Axe_WallRecoil_R, char_script_Human, "Axe_WallRecoil_R", sq_idx_Axe_WallRecoil_R) // FUNCTION: SHH 0x10bb3000 // FUNCTION: SHH360 0x82e7f808

SCRIPT_SEQUENCE_INIT(seq_Axe_WallRecoil_R) // FUNCTION: SHH 0x10bb3050 // FUNCTION: SHH360 0x82e80648
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "alx_pipe_bounceback";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_WallRecoil_R) // FUNCTION: SHH 0x10bb3130 // FUNCTION: SHH360 0x82e7c098
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_R, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb31f0 // FUNCTION: SHH360 0x82e75908
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb3210
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb3240 // FUNCTION: SHH360 0x82e75910
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_R, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb3270 // FUNCTION: SHH360 0x82e75920
SCRIPT_SEQUENCE_TICK(seq_Axe_WallRecoil_R, char_script_Human) // FUNCTION: SHH 0x10bb3290 // FUNCTION: SHH360 0x82e75928
SCRIPT_SEQUENCE_INSTANCE(seq_Axe_WallRecoil_R) // FUNCTION: SHH360 0x82e7f870



short sq_idx_Axe_WallRecoil_L;
SCRIPT_SEQUENCE(seq_Axe_WallRecoil_L, char_script_Human, "Axe_WallRecoil_L", sq_idx_Axe_WallRecoil_L) // FUNCTION: SHH 0x10bb32c0 // FUNCTION: SHH360 0x82e7f8c0

SCRIPT_SEQUENCE_INIT(seq_Axe_WallRecoil_L) // FUNCTION: SHH 0x10bb3310 // FUNCTION: SHH360 0x82e806f8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_ComboL_Recoil";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_WallRecoil_L) // FUNCTION: SHH 0x10bb33f0 // FUNCTION: SHH360 0x82e7c158
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_L, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb34f0 // FUNCTION: SHH360 0x82e75930
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb3510
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb3540 // FUNCTION: SHH360 0x82e75938
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_L, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10bb3570 // FUNCTION: SHH360 0x82e75948
	SCRIPT_SEQUENCE_EVENT(seq_Axe_WallRecoil_L, char_script_Human, TFrameRangeCondition condition(20, 22, 10), ) // FUNCTION: SHH 0x10bb3590 // FUNCTION: SHH360 0x82e75950
SCRIPT_SEQUENCE_TICK(seq_Axe_WallRecoil_L, char_script_Human) // FUNCTION: SHH 0x10bb35b0 // FUNCTION: SHH360 0x82e75958
SCRIPT_SEQUENCE_INSTANCE(seq_Axe_WallRecoil_L) // FUNCTION: SHH360 0x82e7f928




short sq_idx_Saw_WallRecoil_R;
SCRIPT_SEQUENCE(seq_Saw_WallRecoil_R, char_script_Human, "Saw_WallRecoil_R", sq_idx_Saw_WallRecoil_R) // FUNCTION: SHH 0x10bb35e0 // FUNCTION: SHH360 0x82e7f978

SCRIPT_SEQUENCE_INIT(seq_Saw_WallRecoil_R) // FUNCTION: SHH 0x10bb3630 // FUNCTION: SHH360 0x82e7c270
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_saw_bounceback";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_WallRecoil_R) // FUNCTION: SHH 0x10bb3670 // FUNCTION: SHH360 0x82e7c2a8
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_R, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb3730 // FUNCTION: SHH360 0x82e75960
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb3750
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_R, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb3780 // FUNCTION: SHH360 0x82e75968
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_R, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb37b0 // FUNCTION: SHH360 0x82e75978
SCRIPT_SEQUENCE_TICK(seq_Saw_WallRecoil_R, char_script_Human) // FUNCTION: SHH 0x10bb37d0 // FUNCTION: SHH360 0x82e75980
SCRIPT_SEQUENCE_INSTANCE(seq_Saw_WallRecoil_R) // FUNCTION: SHH360 0x82e7f9e0



short sq_idx_Saw_WallRecoil_L;
SCRIPT_SEQUENCE(seq_Saw_WallRecoil_L, char_script_Human, "Saw_WallRecoil_L", sq_idx_Saw_WallRecoil_L) // FUNCTION: SHH 0x10bb3800 // FUNCTION: SHH360 0x82e7fa30

SCRIPT_SEQUENCE_INIT(seq_Saw_WallRecoil_L) // FUNCTION: SHH 0x10bb3850 // FUNCTION: SHH360 0x82e7c368
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_saw_bounceback";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_WallRecoil_L) // FUNCTION: SHH 0x10bb3890 // FUNCTION: SHH360 0x82e7c3a0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_L, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10bb3950 // FUNCTION: SHH360 0x82e75988
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10bb3970
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_L, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10bb39a0 // FUNCTION: SHH360 0x82e75990
	SCRIPT_SEQUENCE_EVENT(seq_Saw_WallRecoil_L, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bb39d0 // FUNCTION: SHH360 0x82e759a0
SCRIPT_SEQUENCE_TICK(seq_Saw_WallRecoil_L, char_script_Human) // FUNCTION: SHH 0x10bb39f0 // FUNCTION: SHH360 0x82e759a8
SCRIPT_SEQUENCE_INSTANCE(seq_Saw_WallRecoil_L) // FUNCTION: SHH360 0x82e7fa98



























































short sq_idx_R1_Block_Knife;
SCRIPT_SEQUENCE(seq_R1_Block_Knife, char_script_Human, "R1_Block_Knife", sq_idx_R1_Block_Knife) SCRIPT_SEQUENCE_INIT(seq_R1_Block_Knife) m_defaultCategory.Set(_sqcat_block); m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Knife_Block_R1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R1_Block_Knife) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tBlockTappedRecently = 15;) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tBlockTappedRecently = 0;) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TFrameRangeCondition condition(4, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R1_Block_Knife, char_script_Human, TFrameRangeCondition condition(11, 20, -1), ) SCRIPT_SEQUENCE_TICK(seq_R1_Block_Knife, char_script_Human) if (1) { c.Melee_DefenseOfferEarlyExit(30); } if ((c.tBlockTappedRecently <= 0)) { c.CurSequence_SetCategory(_sqcat_block, false, -1); if (c.gbCommand_WasOn(6, 15, 0, 2)) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tBlockTappedRecently = 15; } } if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R1_Block_Knife) short sq_idx_R2_Block_Knife; // FUNCTION: SHH 0x10bb3a20 // FUNCTION: SHH 0x10bb3a70 // FUNCTION: SHH 0x10bb3ac0 // FUNCTION: SHH 0x10bb3d30 // FUNCTION: SHH 0x10bb3d50 // FUNCTION: SHH 0x10bb3d80 // FUNCTION: SHH 0x10bb3db0 // FUNCTION: SHH 0x10bb3de0 // FUNCTION: SHH 0x10bb3e00 // FUNCTION: SHH 0x10bb3e20 // FUNCTION: SHH 0x10bb3e40 // FUNCTION: SHH 0x10bb3e60 // FUNCTION: SHH 0x10bb3e80 // FUNCTION: SHH 0x10bb3ea0 // FUNCTION: SHH 0x10bb3ec0 // FUNCTION: SHH360 0x82e7fae8 // FUNCTION: SHH360 0x82e7c460 // FUNCTION: SHH360 0x82e7c4a0 // FUNCTION: SHH360 0x82e759b0 // FUNCTION: SHH360 0x82e759b8 // FUNCTION: SHH360 0x82e759e8 // FUNCTION: SHH360 0x82e75a18 // FUNCTION: SHH360 0x82e75a28 // FUNCTION: SHH360 0x82e75a30 // FUNCTION: SHH360 0x82e75a38 // FUNCTION: SHH360 0x82e75a40 // FUNCTION: SHH360 0x82e75a48 // FUNCTION: SHH360 0x82e75a50 // FUNCTION: SHH360 0x82e75a58 // FUNCTION: SHH360 0x82e75a60 // FUNCTION: SHH360 0x82e7fb50
SCRIPT_SEQUENCE(seq_R2_Block_Knife, char_script_Human, "R2_Block_Knife", sq_idx_R2_Block_Knife) SCRIPT_SEQUENCE_INIT(seq_R2_Block_Knife) m_defaultCategory.Set(_sqcat_block); m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Knife_Block_R2"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R2_Block_Knife) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tBlockTappedRecently = 15;) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tBlockTappedRecently = 0;) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TFrameRangeCondition condition(4, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Knife, char_script_Human, TFrameRangeCondition condition(11, 30, -1), ) SCRIPT_SEQUENCE_TICK(seq_R2_Block_Knife, char_script_Human) if (1) { c.Melee_DefenseOfferEarlyExit(30); } if ((c.tBlockTappedRecently <= 0)) { c.CurSequence_SetCategory(_sqcat_block, false, -1); if (c.gbCommand_WasOn(6, 15, 0, 2)) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tBlockTappedRecently = 15; } } if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R2_Block_Knife) short sq_idx_R3_Block_Knife; // FUNCTION: SHH 0x10bb4020 // FUNCTION: SHH 0x10bb4070 // FUNCTION: SHH 0x10bb40c0 // FUNCTION: SHH 0x10bb4330 // FUNCTION: SHH 0x10bb4350 // FUNCTION: SHH 0x10bb4380 // FUNCTION: SHH 0x10bb43b0 // FUNCTION: SHH 0x10bb43e0 // FUNCTION: SHH 0x10bb4400 // FUNCTION: SHH 0x10bb4420 // FUNCTION: SHH 0x10bb4440 // FUNCTION: SHH 0x10bb4460 // FUNCTION: SHH 0x10bb4480 // FUNCTION: SHH 0x10bb44a0 // FUNCTION: SHH 0x10bb44c0 // FUNCTION: SHH360 0x82e7fba0 // FUNCTION: SHH360 0x82e7c6d8 // FUNCTION: SHH360 0x82e7c718 // FUNCTION: SHH360 0x82e75c08 // FUNCTION: SHH360 0x82e75c10 // FUNCTION: SHH360 0x82e75c40 // FUNCTION: SHH360 0x82e75c70 // FUNCTION: SHH360 0x82e75c80 // FUNCTION: SHH360 0x82e75c88 // FUNCTION: SHH360 0x82e75c90 // FUNCTION: SHH360 0x82e75c98 // FUNCTION: SHH360 0x82e75ca0 // FUNCTION: SHH360 0x82e75ca8 // FUNCTION: SHH360 0x82e75cb0 // FUNCTION: SHH360 0x82e75cb8 // FUNCTION: SHH360 0x82e7fc08
SCRIPT_SEQUENCE(seq_R3_Block_Knife, char_script_Human, "R3_Block_Knife", sq_idx_R3_Block_Knife) SCRIPT_SEQUENCE_INIT(seq_R3_Block_Knife) m_defaultCategory.Set(_sqcat_block); m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Knife_Block_R3"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_R3_Block_Knife) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tBlockTappedRecently = 15;) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tBlockTappedRecently = 0;) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TFrameRangeCondition condition(0, 0, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TFrameRangeCondition condition(1, 1, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TLengthModCondition condition(10), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TFrameRangeCondition condition(2, 11, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TFrameRangeCondition condition(12, 12, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Knife, char_script_Human, TFrameRangeCondition condition(13, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_R3_Block_Knife, char_script_Human) if (1) { c.Melee_DefenseOfferEarlyExit(30); } if ((c.tBlockTappedRecently <= 0)) { c.CurSequence_SetCategory(_sqcat_block, false, -1); if (c.gbCommand_WasOn(6, 15, 0, 2)) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tBlockTappedRecently = 15; } } if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Block_Knife) // FUNCTION: SHH 0x10bb4620 // FUNCTION: SHH 0x10bb4670 // FUNCTION: SHH 0x10bb46c0 // FUNCTION: SHH 0x10bb4930 // FUNCTION: SHH 0x10bb4950 // FUNCTION: SHH 0x10bb4980 // FUNCTION: SHH 0x10bb49b0 // FUNCTION: SHH 0x10bb49e0 // FUNCTION: SHH 0x10bb4a00 // FUNCTION: SHH 0x10bb4a20 // FUNCTION: SHH 0x10bb4a40 // FUNCTION: SHH 0x10bb4a60 // FUNCTION: SHH 0x10bb4a80 // FUNCTION: SHH 0x10bb4aa0 // FUNCTION: SHH 0x10bb4ac0 // FUNCTION: SHH360 0x82e7fc58 // FUNCTION: SHH360 0x82e7c950 // FUNCTION: SHH360 0x82e7c990 // FUNCTION: SHH360 0x82e75e60 // FUNCTION: SHH360 0x82e75e68 // FUNCTION: SHH360 0x82e75e98 // FUNCTION: SHH360 0x82e75ec8 // FUNCTION: SHH360 0x82e75ed8 // FUNCTION: SHH360 0x82e75ee0 // FUNCTION: SHH360 0x82e75ee8 // FUNCTION: SHH360 0x82e75ef0 // FUNCTION: SHH360 0x82e75ef8 // FUNCTION: SHH360 0x82e75f00 // FUNCTION: SHH360 0x82e75f08 // FUNCTION: SHH360 0x82e75f10 // FUNCTION: SHH360 0x82e7fcc0
short sq_idx_R2_Block_Pipe;
SCRIPT_SEQUENCE(seq_R2_Block_Pipe, char_script_Human, "R2_Block_Pipe", sq_idx_R2_Block_Pipe) SCRIPT_SEQUENCE_INIT(seq_R2_Block_Pipe) m_defaultCategory.Set(_sqcat_block); m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Pipe_BlockF"; m_speed = 1.0f; m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); SCRIPT_SEQUENCE_EVENTS(seq_R2_Block_Pipe) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tBlockTappedRecently = 15;) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tBlockTappedRecently = 0;) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TFrameRangeCondition condition(4, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Pipe, char_script_Human, TFrameRangeCondition condition(11, 30, -1), ) SCRIPT_SEQUENCE_TICK(seq_R2_Block_Pipe, char_script_Human) if (1) { c.Melee_DefenseOfferEarlyExit(30); } if ((c.tBlockTappedRecently <= 0)) { c.CurSequence_SetCategory(_sqcat_block, false, -1); if (c.gbCommand_WasOn(6, 15, 0, 2)) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tBlockTappedRecently = 15; } } if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R2_Block_Pipe) short sq_idx_R3_Block_Pipe; // FUNCTION: SHH 0x10bb4c20 // FUNCTION: SHH 0x10bb4c70 // FUNCTION: SHH 0x10bb4d60 // FUNCTION: SHH 0x10bb4fd0 // FUNCTION: SHH 0x10bb4ff0 // FUNCTION: SHH 0x10bb5020 // FUNCTION: SHH 0x10bb5050 // FUNCTION: SHH 0x10bb5080 // FUNCTION: SHH 0x10bb50a0 // FUNCTION: SHH 0x10bb50c0 // FUNCTION: SHH 0x10bb50e0 // FUNCTION: SHH 0x10bb5100 // FUNCTION: SHH 0x10bb5120 // FUNCTION: SHH 0x10bb5140 // FUNCTION: SHH 0x10bb5160 // FUNCTION: SHH360 0x82e7fd10 // FUNCTION: SHH360 0x82e807a8 // FUNCTION: SHH360 0x82e7cbb8 // FUNCTION: SHH360 0x82e760b8 // FUNCTION: SHH360 0x82e760c0 // FUNCTION: SHH360 0x82e760f0 // FUNCTION: SHH360 0x82e76120 // FUNCTION: SHH360 0x82e76130 // FUNCTION: SHH360 0x82e76138 // FUNCTION: SHH360 0x82e76140 // FUNCTION: SHH360 0x82e76148 // FUNCTION: SHH360 0x82e76150 // FUNCTION: SHH360 0x82e76158 // FUNCTION: SHH360 0x82e76160 // FUNCTION: SHH360 0x82e76168 // FUNCTION: SHH360 0x82e7fd78
SCRIPT_SEQUENCE(seq_R3_Block_Pipe, char_script_Human, "R3_Block_Pipe", sq_idx_R3_Block_Pipe) SCRIPT_SEQUENCE_INIT(seq_R3_Block_Pipe) m_defaultCategory.Set(_sqcat_block); m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Pipe_Block_R3"; m_speed = 1.0f; m_ScriptBinds.Add(TString("wpnPipe")); m_ScriptBinds.Add(TString("wpnPipeUpg")); SCRIPT_SEQUENCE_EVENTS(seq_R3_Block_Pipe) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tBlockTappedRecently = 15;) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tBlockTappedRecently = 0;) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TFrameRangeCondition condition(4, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R3_Block_Pipe, char_script_Human, TFrameRangeCondition condition(11, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_R3_Block_Pipe, char_script_Human) if (1) { c.Melee_DefenseOfferEarlyExit(30); } if ((c.tBlockTappedRecently <= 0)) { c.CurSequence_SetCategory(_sqcat_block, false, -1); if (c.gbCommand_WasOn(6, 15, 0, 2)) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tBlockTappedRecently = 15; } } if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R3_Block_Pipe) // FUNCTION: SHH 0x10bb52c0 // FUNCTION: SHH 0x10bb5310 // FUNCTION: SHH 0x10bb5400 // FUNCTION: SHH 0x10bb5670 // FUNCTION: SHH 0x10bb5690 // FUNCTION: SHH 0x10bb56c0 // FUNCTION: SHH 0x10bb56f0 // FUNCTION: SHH 0x10bb5720 // FUNCTION: SHH 0x10bb5740 // FUNCTION: SHH 0x10bb5760 // FUNCTION: SHH 0x10bb5780 // FUNCTION: SHH 0x10bb57a0 // FUNCTION: SHH 0x10bb57c0 // FUNCTION: SHH 0x10bb57e0 // FUNCTION: SHH 0x10bb5800 // FUNCTION: SHH360 0x82e7fdc8 // FUNCTION: SHH360 0x82e80858 // FUNCTION: SHH360 0x82e7cdf0 // FUNCTION: SHH360 0x82e76310 // FUNCTION: SHH360 0x82e76318 // FUNCTION: SHH360 0x82e76348 // FUNCTION: SHH360 0x82e76378 // FUNCTION: SHH360 0x82e76388 // FUNCTION: SHH360 0x82e76390 // FUNCTION: SHH360 0x82e76398 // FUNCTION: SHH360 0x82e763a0 // FUNCTION: SHH360 0x82e763a8 // FUNCTION: SHH360 0x82e763b0 // FUNCTION: SHH360 0x82e763b8 // FUNCTION: SHH360 0x82e763c0 // FUNCTION: SHH360 0x82e7fe30
short sq_idx_R2_Block_Axe;
SCRIPT_SEQUENCE(seq_R2_Block_Axe, char_script_Human, "R2_Block_Axe", sq_idx_R2_Block_Axe) SCRIPT_SEQUENCE_INIT(seq_R2_Block_Axe) m_defaultCategory.Set(_sqcat_block); m_defaultCategory.Set(_sqcat_reaction); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "ALX_Pipe_BlockF"; m_speed = 1.0f; m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); SCRIPT_SEQUENCE_EVENTS(seq_R2_Block_Axe) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tBlockTappedRecently = 15;) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tBlockTappedRecently = 0;) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 15);) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TFrameRangeCondition condition(0, 2, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TFrameRangeCondition condition(3, 3, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TLengthModCondition condition(6), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TFrameRangeCondition condition(4, 9, -1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TFrameRangeCondition condition(10, 10, 0), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TLengthModCondition condition(-1), ) SCRIPT_SEQUENCE_EVENT(seq_R2_Block_Axe, char_script_Human, TFrameRangeCondition condition(11, 30, -1), ) SCRIPT_SEQUENCE_TICK(seq_R2_Block_Axe, char_script_Human) if (1) { c.Melee_DefenseOfferEarlyExit(30); } if ((c.tBlockTappedRecently <= 0)) { c.CurSequence_SetCategory(_sqcat_block, false, -1); if (c.gbCommand_WasOn(6, 15, 0, 2)) { c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tBlockTappedRecently = 15; } } if (c.Sequence_GetTick(0) > 10 && c.InReactionForAmountOfTime(2.5f) && c.Target_IsSqCat(_sqcat_dodgeAttack, -1)) { if (c.IsCharacterRifleOrder()) { c.AI_Blend(true, sq_idx_Shotgun_Butt, 0, 10, false, 24); } if (c.IsCharacterPipeOrder()) { c.AI_Blend(true, sq_idx_Pipe_Counter_Down, 10, 10, false, 24); } if (c.GetCharacterClass(0) == 5) { c.Blend(sq_idx_Saw_Counter_Down, 10, 10, false); } } SCRIPT_SEQUENCE_INSTANCE(seq_R2_Block_Axe) // FUNCTION: SHH 0x10bb5960 // FUNCTION: SHH 0x10bb59b0 // FUNCTION: SHH 0x10bb5aa0 // FUNCTION: SHH 0x10bb5d10 // FUNCTION: SHH 0x10bb5d30 // FUNCTION: SHH 0x10bb5d60 // FUNCTION: SHH 0x10bb5d90 // FUNCTION: SHH 0x10bb5dc0 // FUNCTION: SHH 0x10bb5de0 // FUNCTION: SHH 0x10bb5e00 // FUNCTION: SHH 0x10bb5e20 // FUNCTION: SHH 0x10bb5e40 // FUNCTION: SHH 0x10bb5e60 // FUNCTION: SHH 0x10bb5e80 // FUNCTION: SHH 0x10bb5ea0 // FUNCTION: SHH360 0x82e7fe80 // FUNCTION: SHH360 0x82e80908 // FUNCTION: SHH360 0x82e7d020 // FUNCTION: SHH360 0x82e76568 // FUNCTION: SHH360 0x82e76570 // FUNCTION: SHH360 0x82e765a0 // FUNCTION: SHH360 0x82e765d0 // FUNCTION: SHH360 0x82e765e0 // FUNCTION: SHH360 0x82e765e8 // FUNCTION: SHH360 0x82e765f0 // FUNCTION: SHH360 0x82e765f8 // FUNCTION: SHH360 0x82e76600 // FUNCTION: SHH360 0x82e76608 // FUNCTION: SHH360 0x82e76610 // FUNCTION: SHH360 0x82e76618 // FUNCTION: SHH360 0x82e7fee8

// FUNCTION: SHH360 0x831e16f0 static ??__Eseq_R2_Hit_Front_inst@seq_R2_Hit_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1768 static ??__Eseq_R1_Hit_High_Front_inst@seq_R1_Hit_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e17e0 static ??__Eseq_R1_Hit_High_Front_Left_inst@seq_R1_Hit_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1858 static ??__Eseq_R1_Hit_High_Front_Right_inst@seq_R1_Hit_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e18d0 static ??__Eseq_R1_Hit_High_Back_inst@seq_R1_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1948 static ??__Eseq_R1_Hit_High_Left_inst@seq_R1_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e19c0 static ??__Eseq_R1_Hit_High_Right_inst@seq_R1_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1a38 static ??__Eseq_R1_Hit_Mid_Front_inst@seq_R1_Hit_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1ab0 static ??__Eseq_R1_Hit_Mid_Front_Left_inst@seq_R1_Hit_Mid_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1b28 static ??__Eseq_R1_Hit_Mid_Front_Right_inst@seq_R1_Hit_Mid_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1ba0 static ??__Eseq_R2_Hit_High_Front_Up_inst@seq_R2_Hit_High_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1c18 static ??__Eseq_R2_Hit_High_Front_Down_inst@seq_R2_Hit_High_Front_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1c90 static ??__Eseq_R2_Hit_High_Front_Left_inst@seq_R2_Hit_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1d08 static ??__Eseq_R2_Hit_High_Front_Right_inst@seq_R2_Hit_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1d80 static ??__Eseq_R2_Hit_High_Back_inst@seq_R2_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1df8 static ??__Eseq_R2_Hit_High_Left_inst@seq_R2_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1e70 static ??__Eseq_R2_Hit_High_Right_inst@seq_R2_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1ee8 static ??__Eseq_R2_Hit_Mid_Front_Up_inst@seq_R2_Hit_Mid_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1f60 static ??__Eseq_R2_Hit_Mid_Front_Left_inst@seq_R2_Hit_Mid_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1fd8 static ??__Eseq_R2_Hit_Mid_Front_Right_inst@seq_R2_Hit_Mid_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2050 static ??__Eseq_R2_Hit_Mid_Front_inst@seq_R2_Hit_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e20c8 static ??__Eseq_R2_Hit_Mid_Back_inst@seq_R2_Hit_Mid_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2140 static ??__Eseq_R2_Hit_Mid_Left_inst@seq_R2_Hit_Mid_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e21b8 static ??__Eseq_R2_Hit_Mid_Right_inst@seq_R2_Hit_Mid_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2230 static ??__Eseq_R2_Hit_Low_Front_inst@seq_R2_Hit_Low_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e22a8 static ??__Eseq_R3_Hit_High_Front_Up_inst@seq_R3_Hit_High_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2320 static ??__Eseq_R3_Hit_High_Front_Down_inst@seq_R3_Hit_High_Front_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2398 static ??__Eseq_R3_Hit_High_Front_Left_inst@seq_R3_Hit_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2410 static ??__Eseq_R3_Hit_High_Front_Right_inst@seq_R3_Hit_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2488 static ??__Eseq_R3_Hit_High_Back_inst@seq_R3_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2500 static ??__Eseq_R3_Hit_High_Left_inst@seq_R3_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2578 static ??__Eseq_R3_Hit_High_Right_inst@seq_R3_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e25f0 static ??__Eseq_R3_Hit_Mid_Front_Up_inst@seq_R3_Hit_Mid_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2668 static ??__Eseq_R3_Hit_Mid_Front_Left_inst@seq_R3_Hit_Mid_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e26e0 static ??__Eseq_R3_Hit_Mid_Front_Right_inst@seq_R3_Hit_Mid_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2758 static ??__Eseq_R3_Hit_Mid_Front_inst@seq_R3_Hit_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e27d0 static ??__Eseq_R3_Hit_Mid_Back_inst@seq_R3_Hit_Mid_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2848 static ??__Eseq_R3_Hit_Mid_Left_inst@seq_R3_Hit_Mid_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e28c0 static ??__Eseq_R3_Hit_Mid_Right_inst@seq_R3_Hit_Mid_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2938 static ??__Eseq_Human_Saw_React_inst@seq_Human_Saw_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e29b0 static ??__Eseq_Human_Cough_React_inst@seq_Human_Cough_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2a28 static ??__Eseq_Human_Cough_Short_inst@seq_Human_Cough_Short_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2aa0 static ??__Eseq_Human_Stunned_Base_inst@seq_Human_Stunned_Base_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2b18 static ??__Eseq_Human_Stunned_2_inst@seq_Human_Stunned_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2b90 static ??__Eseq_Human_Stunned_3_inst@seq_Human_Stunned_3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2c08 static ??__Eseq_Human_Stunned_4_inst@seq_Human_Stunned_4_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2c80 static ??__Eseq_Human_StunRecover_1_inst@seq_Human_StunRecover_1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2cf8 static ??__Eseq_Human_StunRecover_2_inst@seq_Human_StunRecover_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2d70 static ??__Eseq_Human_StunRecover_3_inst@seq_Human_StunRecover_3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2de8 static ??__Eseq_Knife_WallRecoil_R_inst@seq_Knife_WallRecoil_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2e60 static ??__Eseq_Knife_WallRecoil_L_inst@seq_Knife_WallRecoil_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2ed8 static ??__Eseq_Pipe_WallRecoil_R_inst@seq_Pipe_WallRecoil_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2f50 static ??__Eseq_Pipe_WallRecoil_L_inst@seq_Pipe_WallRecoil_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e2fc8 static ??__Eseq_Axe_WallRecoil_R_inst@seq_Axe_WallRecoil_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3040 static ??__Eseq_Axe_WallRecoil_L_inst@seq_Axe_WallRecoil_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e30b8 static ??__Eseq_Saw_WallRecoil_R_inst@seq_Saw_WallRecoil_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3130 static ??__Eseq_Saw_WallRecoil_L_inst@seq_Saw_WallRecoil_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e31a8 static ??__Eseq_R1_Block_Knife_inst@seq_R1_Block_Knife_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3220 static ??__Eseq_R2_Block_Knife_inst@seq_R2_Block_Knife_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3298 static ??__Eseq_R3_Block_Knife_inst@seq_R3_Block_Knife_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3310 static ??__Eseq_R2_Block_Pipe_inst@seq_R2_Block_Pipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3388 static ??__Eseq_R3_Block_Pipe_inst@seq_R3_Block_Pipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e3400 static ??__Eseq_R2_Block_Axe_inst@seq_R2_Block_Axe_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311bf0 static ??__Fseq_R2_Hit_Front_inst@seq_R2_Hit_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311c48 static ??__Fseq_R1_Hit_High_Front_inst@seq_R1_Hit_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311ca0 static ??__Fseq_R1_Hit_High_Front_Left_inst@seq_R1_Hit_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311cf8 static ??__Fseq_R1_Hit_High_Front_Right_inst@seq_R1_Hit_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311d50 static ??__Fseq_R1_Hit_High_Back_inst@seq_R1_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311da8 static ??__Fseq_R1_Hit_High_Left_inst@seq_R1_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311e00 static ??__Fseq_R1_Hit_High_Right_inst@seq_R1_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311e58 static ??__Fseq_R1_Hit_Mid_Front_inst@seq_R1_Hit_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311eb0 static ??__Fseq_R1_Hit_Mid_Front_Left_inst@seq_R1_Hit_Mid_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311f08 static ??__Fseq_R1_Hit_Mid_Front_Right_inst@seq_R1_Hit_Mid_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311f60 static ??__Fseq_R2_Hit_High_Front_Up_inst@seq_R2_Hit_High_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311fb8 static ??__Fseq_R2_Hit_High_Front_Down_inst@seq_R2_Hit_High_Front_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312010 static ??__Fseq_R2_Hit_High_Front_Left_inst@seq_R2_Hit_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312068 static ??__Fseq_R2_Hit_High_Front_Right_inst@seq_R2_Hit_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x833120c0 static ??__Fseq_R2_Hit_High_Back_inst@seq_R2_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312118 static ??__Fseq_R2_Hit_High_Left_inst@seq_R2_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312170 static ??__Fseq_R2_Hit_High_Right_inst@seq_R2_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x833121c8 static ??__Fseq_R2_Hit_Mid_Front_Up_inst@seq_R2_Hit_Mid_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312220 static ??__Fseq_R2_Hit_Mid_Front_Left_inst@seq_R2_Hit_Mid_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312278 static ??__Fseq_R2_Hit_Mid_Front_Right_inst@seq_R2_Hit_Mid_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x833122d0 static ??__Fseq_R2_Hit_Mid_Front_inst@seq_R2_Hit_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312328 static ??__Fseq_R2_Hit_Mid_Back_inst@seq_R2_Hit_Mid_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312380 static ??__Fseq_R2_Hit_Mid_Left_inst@seq_R2_Hit_Mid_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x833123d8 static ??__Fseq_R2_Hit_Mid_Right_inst@seq_R2_Hit_Mid_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312430 static ??__Fseq_R2_Hit_Low_Front_inst@seq_R2_Hit_Low_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312488 static ??__Fseq_R3_Hit_High_Front_Up_inst@seq_R3_Hit_High_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x833124e0 static ??__Fseq_R3_Hit_High_Front_Down_inst@seq_R3_Hit_High_Front_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312538 static ??__Fseq_R3_Hit_High_Front_Left_inst@seq_R3_Hit_High_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312590 static ??__Fseq_R3_Hit_High_Front_Right_inst@seq_R3_Hit_High_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x833125e8 static ??__Fseq_R3_Hit_High_Back_inst@seq_R3_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312640 static ??__Fseq_R3_Hit_High_Left_inst@seq_R3_Hit_High_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312698 static ??__Fseq_R3_Hit_High_Right_inst@seq_R3_Hit_High_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x833126f0 static ??__Fseq_R3_Hit_Mid_Front_Up_inst@seq_R3_Hit_Mid_Front_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312748 static ??__Fseq_R3_Hit_Mid_Front_Left_inst@seq_R3_Hit_Mid_Front_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x833127a0 static ??__Fseq_R3_Hit_Mid_Front_Right_inst@seq_R3_Hit_Mid_Front_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x833127f8 static ??__Fseq_R3_Hit_Mid_Front_inst@seq_R3_Hit_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312850 static ??__Fseq_R3_Hit_Mid_Back_inst@seq_R3_Hit_Mid_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x833128a8 static ??__Fseq_R3_Hit_Mid_Left_inst@seq_R3_Hit_Mid_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312900 static ??__Fseq_R3_Hit_Mid_Right_inst@seq_R3_Hit_Mid_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312958 static ??__Fseq_Human_Saw_React_inst@seq_Human_Saw_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x833129b0 static ??__Fseq_Human_Cough_React_inst@seq_Human_Cough_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312a08 static ??__Fseq_Human_Cough_Short_inst@seq_Human_Cough_Short_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312a60 static ??__Fseq_Human_Stunned_Base_inst@seq_Human_Stunned_Base_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312ab8 static ??__Fseq_Human_Stunned_2_inst@seq_Human_Stunned_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312b10 static ??__Fseq_Human_Stunned_3_inst@seq_Human_Stunned_3_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312b68 static ??__Fseq_Human_Stunned_4_inst@seq_Human_Stunned_4_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312bc0 static ??__Fseq_Human_StunRecover_1_inst@seq_Human_StunRecover_1_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312c18 static ??__Fseq_Human_StunRecover_2_inst@seq_Human_StunRecover_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312c70 static ??__Fseq_Human_StunRecover_3_inst@seq_Human_StunRecover_3_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312cc8 static ??__Fseq_Knife_WallRecoil_R_inst@seq_Knife_WallRecoil_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312d20 static ??__Fseq_Knife_WallRecoil_L_inst@seq_Knife_WallRecoil_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312d78 static ??__Fseq_Pipe_WallRecoil_R_inst@seq_Pipe_WallRecoil_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312dd0 static ??__Fseq_Pipe_WallRecoil_L_inst@seq_Pipe_WallRecoil_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312e28 static ??__Fseq_Axe_WallRecoil_R_inst@seq_Axe_WallRecoil_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312e80 static ??__Fseq_Axe_WallRecoil_L_inst@seq_Axe_WallRecoil_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312ed8 static ??__Fseq_Saw_WallRecoil_R_inst@seq_Saw_WallRecoil_R_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312f30 static ??__Fseq_Saw_WallRecoil_L_inst@seq_Saw_WallRecoil_L_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312f88 static ??__Fseq_R1_Block_Knife_inst@seq_R1_Block_Knife_namespace@@YAXXZ
// FUNCTION: SHH360 0x83312fe0 static ??__Fseq_R2_Block_Knife_inst@seq_R2_Block_Knife_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313038 static ??__Fseq_R3_Block_Knife_inst@seq_R3_Block_Knife_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313090 static ??__Fseq_R2_Block_Pipe_inst@seq_R2_Block_Pipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x833130e8 static ??__Fseq_R3_Block_Pipe_inst@seq_R3_Block_Pipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313140 static ??__Fseq_R2_Block_Axe_inst@seq_R2_Block_Axe_namespace@@YAXXZ
