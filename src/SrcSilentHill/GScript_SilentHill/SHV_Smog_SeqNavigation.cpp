// SHV_Smog_SeqNavigation.cpp
#include "SHV_SmogCharacter.h"
#include "AutoGenCharSeq.h"




short char_script_Smog::Nav_GetRandom_Idle(bool bFast) // FUNCTION: SHH 0x109e0c40 // FUNCTION: SHH360 0x82d35d40
{
	char_script_Smog& c = *this;

	if (!bFast)
		return sq_idx_Smog_Idle_Base1;

	switch (c.giRandom(0, 10))
	{
		default:
		case 0: return sq_idx_Smog_Idle_Base1;
		case 1: return sq_idx_Smog_Idle_Base2;
		case 2: return sq_idx_Smog_Idle_Base3;

		case 3: return sq_idx_Smog_Idle_LeanL1;
		case 4: return sq_idx_Smog_Idle_LeanL2;
		case 5: return sq_idx_Smog_Idle_LeanL3;
		case 6: return sq_idx_Smog_Idle_LeanL4;

		case 7: return sq_idx_Smog_Idle_LeanR1;
		case 8: return sq_idx_Smog_Idle_LeanR2;
		case 9: return sq_idx_Smog_Idle_LeanR3;
		case 10: return sq_idx_Smog_Idle_LeanR4;
	}
}




short char_script_Smog::Nav_GetRandom_Walk(bool bFast) // FUNCTION: SHH 0x109e0d10 // FUNCTION: SHH360 0x82d35eb8
{
	char_script_Smog& c = *this;

	if (!bFast)
		return sq_idx_Smog_WalkF1;

	switch (c.giRandom(0, 5))
	{
		default:
		case 0: return sq_idx_Smog_WalkF1;
		case 1: return sq_idx_Smog_WalkF2;
		case 2: return sq_idx_Smog_WalkF3;
		case 3: return sq_idx_Smog_WalkF4;
		case 4: return sq_idx_Smog_WalkF5;
		case 5: return sq_idx_Smog_WalkF6;
	}
}


























short sq_idx_Smog_Idle_Base1;
SCRIPT_SEQUENCE(seq_Smog_Idle_Base1, char_script_Smog, "Smog_Idle_Base1", sq_idx_Smog_Idle_Base1) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_Base1) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_base1"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_Base1) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base1, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base1, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base1, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_Base1, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_Base1) short sq_idx_Smog_Idle_Base2; // FUNCTION: SHH 0x109e0da0 // FUNCTION: SHH 0x109e0df0 // FUNCTION: SHH 0x109e0e20 // FUNCTION: SHH 0x109e0ec0 // FUNCTION: SHH 0x109e0ee0 // FUNCTION: SHH 0x109e0f30 // FUNCTION: SHH 0x109e0f50 // FUNCTION: SHH360 0x82d39398 // FUNCTION: SHH360 0x82d36a68 // FUNCTION: SHH360 0x82d36a90 // FUNCTION: SHH360 0x82d35fa8 // FUNCTION: SHH360 0x82d35fb0 // FUNCTION: SHH360 0x82d36000 // FUNCTION: SHH360 0x82d36008 // FUNCTION: SHH360 0x82d38208
SCRIPT_SEQUENCE(seq_Smog_Idle_Base2, char_script_Smog, "Smog_Idle_Base2", sq_idx_Smog_Idle_Base2) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_Base2) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_base2"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_Base2) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base2, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base2, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base2, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_Base2, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_Base2) short sq_idx_Smog_Idle_Base3; // FUNCTION: SHH 0x109e0f80 // FUNCTION: SHH 0x109e0fd0 // FUNCTION: SHH 0x109e1000 // FUNCTION: SHH 0x109e10a0 // FUNCTION: SHH 0x109e10c0 // FUNCTION: SHH 0x109e1110 // FUNCTION: SHH 0x109e1130 // FUNCTION: SHH360 0x82d38258 // FUNCTION: SHH360 0x82d36b50 // FUNCTION: SHH360 0x82d36b78 // FUNCTION: SHH360 0x82d36010 // FUNCTION: SHH360 0x82d36018 // FUNCTION: SHH360 0x82d36068 // FUNCTION: SHH360 0x82d36070 // FUNCTION: SHH360 0x82d382c0
SCRIPT_SEQUENCE(seq_Smog_Idle_Base3, char_script_Smog, "Smog_Idle_Base3", sq_idx_Smog_Idle_Base3) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_Base3) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_base3"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_Base3) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base3, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base3, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_Base3, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_Base3, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_Base3) // FUNCTION: SHH 0x109e1160 // FUNCTION: SHH 0x109e11b0 // FUNCTION: SHH 0x109e11e0 // FUNCTION: SHH 0x109e1280 // FUNCTION: SHH 0x109e12a0 // FUNCTION: SHH 0x109e12f0 // FUNCTION: SHH 0x109e1310 // FUNCTION: SHH360 0x82d38310 // FUNCTION: SHH360 0x82d36c38 // FUNCTION: SHH360 0x82d36c60 // FUNCTION: SHH360 0x82d36078 // FUNCTION: SHH360 0x82d36080 // FUNCTION: SHH360 0x82d360d0 // FUNCTION: SHH360 0x82d360d8 // FUNCTION: SHH360 0x82d38378
short sq_idx_Smog_Idle_LeanL1;
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanL1, char_script_Smog, "Smog_Idle_LeanL1", sq_idx_Smog_Idle_LeanL1) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanL1) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanl1"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanL1) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL1, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL1, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL1, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanL1, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanL1) short sq_idx_Smog_Idle_LeanL2; // FUNCTION: SHH 0x109e1340 // FUNCTION: SHH 0x109e1390 // FUNCTION: SHH 0x109e13c0 // FUNCTION: SHH 0x109e1460 // FUNCTION: SHH 0x109e1480 // FUNCTION: SHH 0x109e14d0 // FUNCTION: SHH 0x109e14f0 // FUNCTION: SHH360 0x82d383c8 // FUNCTION: SHH360 0x82d36d20 // FUNCTION: SHH360 0x82d36d48 // FUNCTION: SHH360 0x82d360e0 // FUNCTION: SHH360 0x82d360e8 // FUNCTION: SHH360 0x82d36138 // FUNCTION: SHH360 0x82d36140 // FUNCTION: SHH360 0x82d38430
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanL2, char_script_Smog, "Smog_Idle_LeanL2", sq_idx_Smog_Idle_LeanL2) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanL2) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanl2"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanL2) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL2, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL2, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL2, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanL2, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanL2) short sq_idx_Smog_Idle_LeanL3; // FUNCTION: SHH 0x109e1520 // FUNCTION: SHH 0x109e1570 // FUNCTION: SHH 0x109e15a0 // FUNCTION: SHH 0x109e1640 // FUNCTION: SHH 0x109e1660 // FUNCTION: SHH 0x109e16b0 // FUNCTION: SHH 0x109e16d0 // FUNCTION: SHH360 0x82d38480 // FUNCTION: SHH360 0x82d36e08 // FUNCTION: SHH360 0x82d36e30 // FUNCTION: SHH360 0x82d36148 // FUNCTION: SHH360 0x82d36150 // FUNCTION: SHH360 0x82d361a0 // FUNCTION: SHH360 0x82d361a8 // FUNCTION: SHH360 0x82d384e8
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanL3, char_script_Smog, "Smog_Idle_LeanL3", sq_idx_Smog_Idle_LeanL3) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanL3) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanl3"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanL3) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL3, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL3, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL3, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanL3, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanL3) short sq_idx_Smog_Idle_LeanL4; // FUNCTION: SHH 0x109e1700 // FUNCTION: SHH 0x109e1750 // FUNCTION: SHH 0x109e1780 // FUNCTION: SHH 0x109e1820 // FUNCTION: SHH 0x109e1840 // FUNCTION: SHH 0x109e1890 // FUNCTION: SHH 0x109e18b0 // FUNCTION: SHH360 0x82d38538 // FUNCTION: SHH360 0x82d36ef0 // FUNCTION: SHH360 0x82d36f18 // FUNCTION: SHH360 0x82d361b0 // FUNCTION: SHH360 0x82d361b8 // FUNCTION: SHH360 0x82d36208 // FUNCTION: SHH360 0x82d36210 // FUNCTION: SHH360 0x82d385a0
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanL4, char_script_Smog, "Smog_Idle_LeanL4", sq_idx_Smog_Idle_LeanL4) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanL4) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanl4"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanL4) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL4, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL4, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanL4, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanL4, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanL4) // FUNCTION: SHH 0x109e18e0 // FUNCTION: SHH 0x109e1930 // FUNCTION: SHH 0x109e1960 // FUNCTION: SHH 0x109e1a00 // FUNCTION: SHH 0x109e1a20 // FUNCTION: SHH 0x109e1a70 // FUNCTION: SHH 0x109e1a90 // FUNCTION: SHH360 0x82d385f0 // FUNCTION: SHH360 0x82d36fd8 // FUNCTION: SHH360 0x82d37000 // FUNCTION: SHH360 0x82d36218 // FUNCTION: SHH360 0x82d36220 // FUNCTION: SHH360 0x82d36270 // FUNCTION: SHH360 0x82d36278 // FUNCTION: SHH360 0x82d38658
short sq_idx_Smog_Idle_LeanR1;
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanR1, char_script_Smog, "Smog_Idle_LeanR1", sq_idx_Smog_Idle_LeanR1) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanR1) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanr1"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanR1) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR1, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR1, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR1, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanR1, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanR1) short sq_idx_Smog_Idle_LeanR2; // FUNCTION: SHH 0x109e1ac0 // FUNCTION: SHH 0x109e1b10 // FUNCTION: SHH 0x109e1b40 // FUNCTION: SHH 0x109e1be0 // FUNCTION: SHH 0x109e1c00 // FUNCTION: SHH 0x109e1c50 // FUNCTION: SHH 0x109e1c70 // FUNCTION: SHH360 0x82d386a8 // FUNCTION: SHH360 0x82d370c0 // FUNCTION: SHH360 0x82d370e8 // FUNCTION: SHH360 0x82d36280 // FUNCTION: SHH360 0x82d36288 // FUNCTION: SHH360 0x82d362d8 // FUNCTION: SHH360 0x82d362e0 // FUNCTION: SHH360 0x82d38710
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanR2, char_script_Smog, "Smog_Idle_LeanR2", sq_idx_Smog_Idle_LeanR2) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanR2) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanr2"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanR2) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR2, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR2, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR2, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanR2, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanR2) short sq_idx_Smog_Idle_LeanR3; // FUNCTION: SHH 0x109e1ca0 // FUNCTION: SHH 0x109e1cf0 // FUNCTION: SHH 0x109e1d20 // FUNCTION: SHH 0x109e1dc0 // FUNCTION: SHH 0x109e1de0 // FUNCTION: SHH 0x109e1e30 // FUNCTION: SHH 0x109e1e50 // FUNCTION: SHH360 0x82d38760 // FUNCTION: SHH360 0x82d371a8 // FUNCTION: SHH360 0x82d371d0 // FUNCTION: SHH360 0x82d362e8 // FUNCTION: SHH360 0x82d362f0 // FUNCTION: SHH360 0x82d36340 // FUNCTION: SHH360 0x82d36348 // FUNCTION: SHH360 0x82d387c8
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanR3, char_script_Smog, "Smog_Idle_LeanR3", sq_idx_Smog_Idle_LeanR3) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanR3) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanr3"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanR3) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR3, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR3, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR3, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanR3, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanR3) short sq_idx_Smog_Idle_LeanR4; // FUNCTION: SHH 0x109e1e80 // FUNCTION: SHH 0x109e1ed0 // FUNCTION: SHH 0x109e1f00 // FUNCTION: SHH 0x109e1fa0 // FUNCTION: SHH 0x109e1fc0 // FUNCTION: SHH 0x109e2010 // FUNCTION: SHH 0x109e2030 // FUNCTION: SHH360 0x82d38818 // FUNCTION: SHH360 0x82d37290 // FUNCTION: SHH360 0x82d372b8 // FUNCTION: SHH360 0x82d36350 // FUNCTION: SHH360 0x82d36358 // FUNCTION: SHH360 0x82d363a8 // FUNCTION: SHH360 0x82d363b0 // FUNCTION: SHH360 0x82d38880
SCRIPT_SEQUENCE(seq_Smog_Idle_LeanR4, char_script_Smog, "Smog_Idle_LeanR4", sq_idx_Smog_Idle_LeanR4) SCRIPT_SEQUENCE_INIT(seq_Smog_Idle_LeanR4) m_defaultCategory.Set(_sqcat_notmoving); m_defaultCategory.Set(_sqcat_looped); m_animName = "smog_idle_leanr4"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Idle_LeanR4) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR4, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR4, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.sIdle = c.Nav_GetRandom_Idle(true); c.Blend(c.sIdle, 0, 40, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Idle_LeanR4, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Idle_LeanR4, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Idle_LeanR4) // FUNCTION: SHH 0x109e2060 // FUNCTION: SHH 0x109e20b0 // FUNCTION: SHH 0x109e20e0 // FUNCTION: SHH 0x109e2180 // FUNCTION: SHH 0x109e21a0 // FUNCTION: SHH 0x109e21f0 // FUNCTION: SHH 0x109e2210 // FUNCTION: SHH360 0x82d388d0 // FUNCTION: SHH360 0x82d37378 // FUNCTION: SHH360 0x82d373a0 // FUNCTION: SHH360 0x82d363b8 // FUNCTION: SHH360 0x82d363c0 // FUNCTION: SHH360 0x82d36410 // FUNCTION: SHH360 0x82d36418 // FUNCTION: SHH360 0x82d38938























short sq_idx_Smog_WalkF1;
SCRIPT_SEQUENCE(seq_Smog_WalkF1, char_script_Smog, "Smog_WalkF1", sq_idx_Smog_WalkF1) SCRIPT_SEQUENCE_INIT(seq_Smog_WalkF1) m_defaultCategory.Set(_sqcat_walk); m_defaultCategory.Set(_sqcat_smoothinterp); m_animName = "Smog_WalkF1"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_WalkF1) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF1, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF1, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Nav_GetRandom_Walk(true), 0, 10, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF1, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_WalkF1, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_WalkF1) short sq_idx_Smog_WalkF2; // FUNCTION: SHH 0x109e2240 // FUNCTION: SHH 0x109e2290 // FUNCTION: SHH 0x109e22c0 // FUNCTION: SHH 0x109e2360 // FUNCTION: SHH 0x109e2380 // FUNCTION: SHH 0x109e23b0 // FUNCTION: SHH 0x109e23d0 // FUNCTION: SHH360 0x82d38988 // FUNCTION: SHH360 0x82d37460 // FUNCTION: SHH360 0x82d37488 // FUNCTION: SHH360 0x82d36420 // FUNCTION: SHH360 0x82d36428 // FUNCTION: SHH360 0x82d36478 // FUNCTION: SHH360 0x82d36480 // FUNCTION: SHH360 0x82d389f0
SCRIPT_SEQUENCE(seq_Smog_WalkF2, char_script_Smog, "Smog_WalkF2", sq_idx_Smog_WalkF2) SCRIPT_SEQUENCE_INIT(seq_Smog_WalkF2) m_defaultCategory.Set(_sqcat_walk); m_defaultCategory.Set(_sqcat_smoothinterp); m_animName = "Smog_WalkF2"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_WalkF2) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF2, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF2, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Nav_GetRandom_Walk(true), 0, 10, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF2, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_WalkF2, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_WalkF2) short sq_idx_Smog_WalkF3; // FUNCTION: SHH 0x109e2400 // FUNCTION: SHH 0x109e2450 // FUNCTION: SHH 0x109e2480 // FUNCTION: SHH 0x109e2520 // FUNCTION: SHH 0x109e2540 // FUNCTION: SHH 0x109e2570 // FUNCTION: SHH 0x109e2590 // FUNCTION: SHH360 0x82d38a40 // FUNCTION: SHH360 0x82d37548 // FUNCTION: SHH360 0x82d37570 // FUNCTION: SHH360 0x82d36488 // FUNCTION: SHH360 0x82d36490 // FUNCTION: SHH360 0x82d364e0 // FUNCTION: SHH360 0x82d364e8 // FUNCTION: SHH360 0x82d38aa8
SCRIPT_SEQUENCE(seq_Smog_WalkF3, char_script_Smog, "Smog_WalkF3", sq_idx_Smog_WalkF3) SCRIPT_SEQUENCE_INIT(seq_Smog_WalkF3) m_defaultCategory.Set(_sqcat_walk); m_defaultCategory.Set(_sqcat_smoothinterp); m_animName = "Smog_WalkF3"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_WalkF3) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF3, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF3, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Nav_GetRandom_Walk(true), 0, 10, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF3, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_WalkF3, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_WalkF3) short sq_idx_Smog_WalkF4; // FUNCTION: SHH 0x109e25c0 // FUNCTION: SHH 0x109e2610 // FUNCTION: SHH 0x109e2640 // FUNCTION: SHH 0x109e26e0 // FUNCTION: SHH 0x109e2700 // FUNCTION: SHH 0x109e2730 // FUNCTION: SHH 0x109e2750 // FUNCTION: SHH360 0x82d38af8 // FUNCTION: SHH360 0x82d37630 // FUNCTION: SHH360 0x82d37658 // FUNCTION: SHH360 0x82d364f0 // FUNCTION: SHH360 0x82d364f8 // FUNCTION: SHH360 0x82d36548 // FUNCTION: SHH360 0x82d36550 // FUNCTION: SHH360 0x82d38b60
SCRIPT_SEQUENCE(seq_Smog_WalkF4, char_script_Smog, "Smog_WalkF4", sq_idx_Smog_WalkF4) SCRIPT_SEQUENCE_INIT(seq_Smog_WalkF4) m_defaultCategory.Set(_sqcat_walk); m_defaultCategory.Set(_sqcat_smoothinterp); m_animName = "Smog_WalkF4"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_WalkF4) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF4, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF4, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Nav_GetRandom_Walk(true), 0, 10, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF4, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_WalkF4, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_WalkF4) short sq_idx_Smog_WalkF5; // FUNCTION: SHH 0x109e2780 // FUNCTION: SHH 0x109e27d0 // FUNCTION: SHH 0x109e2800 // FUNCTION: SHH 0x109e28a0 // FUNCTION: SHH 0x109e28c0 // FUNCTION: SHH 0x109e28f0 // FUNCTION: SHH 0x109e2910 // FUNCTION: SHH360 0x82d38bb0 // FUNCTION: SHH360 0x82d37718 // FUNCTION: SHH360 0x82d37740 // FUNCTION: SHH360 0x82d36558 // FUNCTION: SHH360 0x82d36560 // FUNCTION: SHH360 0x82d365b0 // FUNCTION: SHH360 0x82d365b8 // FUNCTION: SHH360 0x82d38c18
SCRIPT_SEQUENCE(seq_Smog_WalkF5, char_script_Smog, "Smog_WalkF5", sq_idx_Smog_WalkF5) SCRIPT_SEQUENCE_INIT(seq_Smog_WalkF5) m_defaultCategory.Set(_sqcat_walk); m_defaultCategory.Set(_sqcat_smoothinterp); m_animName = "Smog_WalkF5"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_WalkF5) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF5, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF5, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Nav_GetRandom_Walk(true), 0, 10, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF5, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_WalkF5, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_WalkF5) short sq_idx_Smog_WalkF6; // FUNCTION: SHH 0x109e2940 // FUNCTION: SHH 0x109e2990 // FUNCTION: SHH 0x109e29c0 // FUNCTION: SHH 0x109e2a60 // FUNCTION: SHH 0x109e2a80 // FUNCTION: SHH 0x109e2ab0 // FUNCTION: SHH 0x109e2ad0 // FUNCTION: SHH360 0x82d38c68 // FUNCTION: SHH360 0x82d37800 // FUNCTION: SHH360 0x82d37828 // FUNCTION: SHH360 0x82d365c0 // FUNCTION: SHH360 0x82d365c8 // FUNCTION: SHH360 0x82d36618 // FUNCTION: SHH360 0x82d36620 // FUNCTION: SHH360 0x82d38cd0
SCRIPT_SEQUENCE(seq_Smog_WalkF6, char_script_Smog, "Smog_WalkF6", sq_idx_Smog_WalkF6) SCRIPT_SEQUENCE_INIT(seq_Smog_WalkF6) m_defaultCategory.Set(_sqcat_walk); m_defaultCategory.Set(_sqcat_smoothinterp); m_animName = "Smog_WalkF6"; SCRIPT_SEQUENCE_EVENTS(seq_Smog_WalkF6) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF6, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF6, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.Nav_GetRandom_Walk(true), 0, 10, true);) SCRIPT_SEQUENCE_EVENT(seq_Smog_WalkF6, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_WalkF6, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_WalkF6) // FUNCTION: SHH 0x109e2b00 // FUNCTION: SHH 0x109e2b50 // FUNCTION: SHH 0x109e2b80 // FUNCTION: SHH 0x109e2c20 // FUNCTION: SHH 0x109e2c40 // FUNCTION: SHH 0x109e2c70 // FUNCTION: SHH 0x109e2c90 // FUNCTION: SHH360 0x82d38d20 // FUNCTION: SHH360 0x82d378e8 // FUNCTION: SHH360 0x82d37910 // FUNCTION: SHH360 0x82d36628 // FUNCTION: SHH360 0x82d36630 // FUNCTION: SHH360 0x82d36680 // FUNCTION: SHH360 0x82d36688 // FUNCTION: SHH360 0x82d38d88




short sq_idx_Smog_TurnL;
SCRIPT_SEQUENCE(seq_Smog_TurnL, char_script_Smog, "Smog_TurnL", sq_idx_Smog_TurnL) // FUNCTION: SHH 0x109e2cc0 // FUNCTION: SHH360 0x82d38dd8

SCRIPT_SEQUENCE_INIT(seq_Smog_TurnL) // FUNCTION: SHH 0x109e2d10 // FUNCTION: SHH360 0x82d379d0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);



	m_animName = "Smog_TurnL90_Slow";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_TurnL) // FUNCTION: SHH 0x109e2d50 // FUNCTION: SHH360 0x82d37a08
	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnL, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e2e10 // FUNCTION: SHH360 0x82d36690
	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnL, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x109e2e30 // FUNCTION: SHH360 0x82d36698


	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnL, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109e2e60 // FUNCTION: SHH360 0x82d366b0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnL, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109e2e90 // FUNCTION: SHH360 0x82d366c8
SCRIPT_SEQUENCE_TICK(seq_Smog_TurnL, char_script_Smog) // FUNCTION: SHH 0x109e2eb0 // FUNCTION: SHH360 0x82d366d0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_TurnL) // FUNCTION: SHH360 0x82d38e40



short sq_idx_Smog_TurnR;
SCRIPT_SEQUENCE(seq_Smog_TurnR, char_script_Smog, "Smog_TurnR", sq_idx_Smog_TurnR) // FUNCTION: SHH 0x109e2ee0 // FUNCTION: SHH360 0x82d38e90

SCRIPT_SEQUENCE_INIT(seq_Smog_TurnR) // FUNCTION: SHH 0x109e2f30 // FUNCTION: SHH360 0x82d37ae0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);



	m_animName = "Smog_TurnR90_Slow";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_TurnR) // FUNCTION: SHH 0x109e2f70 // FUNCTION: SHH360 0x82d37b18
	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnR, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e3030 // FUNCTION: SHH360 0x82d366d8
	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x109e3050 // FUNCTION: SHH360 0x82d366e0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnR, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x109e3080 // FUNCTION: SHH360 0x82d366f8


	SCRIPT_SEQUENCE_EVENT(seq_Smog_TurnR, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109e30b0 // FUNCTION: SHH360 0x82d36710
SCRIPT_SEQUENCE_TICK(seq_Smog_TurnR, char_script_Smog) // FUNCTION: SHH 0x109e30d0 // FUNCTION: SHH360 0x82d36718

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_TurnR) // FUNCTION: SHH360 0x82d38ef8




short sq_idx_Smog_Blister_Layer;
SCRIPT_SEQUENCE(seq_Smog_Blister_Layer, char_script_Smog, "Smog_Blister_Layer", sq_idx_Smog_Blister_Layer) // FUNCTION: SHH 0x109e3100 // FUNCTION: SHH360 0x82d38f48

SCRIPT_SEQUENCE_INIT(seq_Smog_Blister_Layer) // FUNCTION: SHH 0x109e3150 // FUNCTION: SHH360 0x82d36720
	m_animName = "Smog_Idle_AdditiveBlend";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Blister_Layer) // FUNCTION: SHH 0x109e3170 // FUNCTION: SHH360 0x82d37bf0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e3210 // FUNCTION: SHH360 0x82d36730
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer, 23, 10, 10, 5, 1.0f, true);) // FUNCTION: SHH 0x109e3230 // FUNCTION: SHH360 0x82d36738


	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer, char_script_Smog, TFrameRangeCondition condition(5, 178, -1), ) // FUNCTION: SHH 0x109e3270 // FUNCTION: SHH360 0x82d36768
SCRIPT_SEQUENCE_TICK(seq_Smog_Blister_Layer, char_script_Smog) // FUNCTION: SHH 0x109e3290 // FUNCTION: SHH360 0x82d38170
	if (c.IsSqCat(TBitField<96>(_sqcat_reaction, _sqcat_grabreact), -1))
		c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Reaction, 23, 10, 10, 5, 1.0f, true);

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Blister_Layer) // FUNCTION: SHH360 0x82d38fb0



short sq_idx_Smog_Blister_Layer_Reaction;
SCRIPT_SEQUENCE(seq_Smog_Blister_Layer_Reaction, char_script_Smog, "Smog_Blister_Layer_Reaction", sq_idx_Smog_Blister_Layer_Reaction) // FUNCTION: SHH 0x109e3320 // FUNCTION: SHH360 0x82d39000

SCRIPT_SEQUENCE_INIT(seq_Smog_Blister_Layer_Reaction) // FUNCTION: SHH 0x109e3370 // FUNCTION: SHH360 0x82d36770
	m_animName = "Smog_Idle_AdditiveBlend";
	m_speed = 5.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Blister_Layer_Reaction) // FUNCTION: SHH 0x109e33a0 // FUNCTION: SHH360 0x82d37cb8
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Reaction, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e3440 // FUNCTION: SHH360 0x82d36790
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Reaction, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.giRandom(0, 1)) { c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer, 23, 10, 10, 5, 1.0f, true); } else { c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Reaction, 23, 10, 10, 5, 1.0f, true); }) // FUNCTION: SHH 0x109e3460 // FUNCTION: SHH360 0x82d36798





	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Reaction, char_script_Smog, TFrameRangeCondition condition(5, 178, -1), ) // FUNCTION: SHH 0x109e34d0 // FUNCTION: SHH360 0x82d36810
SCRIPT_SEQUENCE_TICK(seq_Smog_Blister_Layer_Reaction, char_script_Smog) // FUNCTION: SHH 0x109e34f0 // FUNCTION: SHH360 0x82d36818

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Blister_Layer_Reaction) // FUNCTION: SHH360 0x82d39068




short sq_idx_Smog_Blister_Layer_Death;
SCRIPT_SEQUENCE(seq_Smog_Blister_Layer_Death, char_script_Smog, "Smog_Blister_Layer_Death", sq_idx_Smog_Blister_Layer_Death) // FUNCTION: SHH 0x109e3520 // FUNCTION: SHH360 0x82d390b8

SCRIPT_SEQUENCE_INIT(seq_Smog_Blister_Layer_Death) // FUNCTION: SHH 0x109e3570 // FUNCTION: SHH360 0x82d36820
	m_animName = "Smog_Idle_AdditiveBlend";
	m_speed = 2.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Blister_Layer_Death) // FUNCTION: SHH 0x109e35a0 // FUNCTION: SHH360 0x82d37d80
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e3660 // FUNCTION: SHH360 0x82d36840
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.iDeathLayerLoops == -1) { c.iDeathLayerLoops = c.iDeathLayerLoops + 1; }) // FUNCTION: SHH 0x109e3680 // FUNCTION: SHH360 0x82d36848



	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iDeathLayerLoops = c.iDeathLayerLoops + 1; if (c.iDeathLayerLoops >= 2) { c.iDeathLayerLoops = 0; c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Death_2, 23, 10, 10, 5, 1.0f, true); } else { c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Death, 23, 10, 10, 5, 1.0f, true); }) // FUNCTION: SHH 0x109e36c0 // FUNCTION: SHH360 0x82d36860










	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death, char_script_Smog, TFrameRangeCondition condition(5, 178, -1), ) // FUNCTION: SHH 0x109e3750 // FUNCTION: SHH360 0x82d368b8
SCRIPT_SEQUENCE_TICK(seq_Smog_Blister_Layer_Death, char_script_Smog) // FUNCTION: SHH 0x109e3770 // FUNCTION: SHH360 0x82d368c0

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Blister_Layer_Death) // FUNCTION: SHH360 0x82d39120



short sq_idx_Smog_Blister_Layer_Death_2;
SCRIPT_SEQUENCE(seq_Smog_Blister_Layer_Death_2, char_script_Smog, "Smog_Blister_Layer_Death_2", sq_idx_Smog_Blister_Layer_Death_2) // FUNCTION: SHH 0x109e37a0 // FUNCTION: SHH360 0x82d39170

SCRIPT_SEQUENCE_INIT(seq_Smog_Blister_Layer_Death_2) // FUNCTION: SHH 0x109e37f0 // FUNCTION: SHH360 0x82d368c8
	m_animName = "Smog_Idle_AdditiveBlend";
	m_speed = 1.25f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Blister_Layer_Death_2) // FUNCTION: SHH 0x109e3820 // FUNCTION: SHH360 0x82d37e60
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_2, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e38c0 // FUNCTION: SHH360 0x82d368e8
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_2, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iDeathLayerLoops = c.iDeathLayerLoops + 1; if (c.iDeathLayerLoops >= 1) { c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Death_3, 23, 10, 10, 5, 1.0f, true); } else { c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Death_2, 23, 10, 10, 5, 1.0f, true); }) // FUNCTION: SHH 0x109e38e0 // FUNCTION: SHH360 0x82d368f0







	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_2, char_script_Smog, TFrameRangeCondition condition(5, 178, -1), ) // FUNCTION: SHH 0x109e3960 // FUNCTION: SHH360 0x82d36940
SCRIPT_SEQUENCE_TICK(seq_Smog_Blister_Layer_Death_2, char_script_Smog) // FUNCTION: SHH 0x109e3980 // FUNCTION: SHH360 0x82d36948

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Blister_Layer_Death_2) // FUNCTION: SHH360 0x82d391d8



short sq_idx_Smog_Blister_Layer_Death_3;
SCRIPT_SEQUENCE(seq_Smog_Blister_Layer_Death_3, char_script_Smog, "Smog_Blister_Layer_Death_3", sq_idx_Smog_Blister_Layer_Death_3) // FUNCTION: SHH 0x109e39b0 // FUNCTION: SHH360 0x82d39228

SCRIPT_SEQUENCE_INIT(seq_Smog_Blister_Layer_Death_3) // FUNCTION: SHH 0x109e3a00 // FUNCTION: SHH360 0x82d37f28
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Smog_Idle_AdditiveBlend";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Blister_Layer_Death_3) // FUNCTION: SHH 0x109e3a40 // FUNCTION: SHH360 0x82d37f50
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_3, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e3ae0 // FUNCTION: SHH360 0x82d36950
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_3, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.giRandom(0, 1)) { if (c.IsSqCat(_sqcat_knockdown, -1)) { c.Blend(sq_idx_Smog_R_OnBack, 0, 10, false); } else { c.Blend(sq_idx_Smog_R_OnFront, 0, 10, false); } c.PlayLayeredSequence(sq_idx_Smog_Blister_Layer_Death_4, 23, 10, 10, 5, 1.0f, true); } else { c.StopLayeredSequence(23, 200); }) // FUNCTION: SHH 0x109e3b00 // FUNCTION: SHH360 0x82d36958














	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_3, char_script_Smog, TFrameRangeCondition condition(5, 178, -1), ) // FUNCTION: SHH 0x109e3ba0 // FUNCTION: SHH360 0x82d36a28
SCRIPT_SEQUENCE_TICK(seq_Smog_Blister_Layer_Death_3, char_script_Smog) // FUNCTION: SHH 0x109e3bc0 // FUNCTION: SHH360 0x82d36a30

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Blister_Layer_Death_3) // FUNCTION: SHH360 0x82d39290



short sq_idx_Smog_Blister_Layer_Death_4;
SCRIPT_SEQUENCE(seq_Smog_Blister_Layer_Death_4, char_script_Smog, "Smog_Blister_Layer_Death_4", sq_idx_Smog_Blister_Layer_Death_4) // FUNCTION: SHH 0x109e3bf0 // FUNCTION: SHH360 0x82d392e0

SCRIPT_SEQUENCE_INIT(seq_Smog_Blister_Layer_Death_4) // FUNCTION: SHH 0x109e3c40 // FUNCTION: SHH360 0x82d38018
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Smog_Idle_AdditiveBlend";
	m_speed = 5.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_Blister_Layer_Death_4) // FUNCTION: SHH 0x109e3c80 // FUNCTION: SHH360 0x82d38040
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_4, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109e3da0 // FUNCTION: SHH360 0x82d36a38
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_4, char_script_Smog, TFrameRangeCondition condition(5, 99, -1), ) // FUNCTION: SHH 0x109e3dc0 // FUNCTION: SHH360 0x82d36a40
	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_4, char_script_Smog, TFrameRangeCondition condition(100, 100, 0), c.StopLayeredSequence(23, 200);) // FUNCTION: SHH 0x109e3de0 // FUNCTION: SHH360 0x82d36a48


	SCRIPT_SEQUENCE_EVENT(seq_Smog_Blister_Layer_Death_4, char_script_Smog, TFrameRangeCondition condition(101, 178, -1), ) // FUNCTION: SHH 0x109e3e10 // FUNCTION: SHH360 0x82d36a58
SCRIPT_SEQUENCE_TICK(seq_Smog_Blister_Layer_Death_4, char_script_Smog) // FUNCTION: SHH 0x109e3e30 // FUNCTION: SHH360 0x82d36a60

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Blister_Layer_Death_4) // FUNCTION: SHH360 0x82d39348

// FUNCTION: SHH360 0x831bca30 static ??__Eseq_Smog_Idle_Base1_inst@seq_Smog_Idle_Base1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bcaa8 static ??__Eseq_Smog_Idle_Base2_inst@seq_Smog_Idle_Base2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bcb20 static ??__Eseq_Smog_Idle_Base3_inst@seq_Smog_Idle_Base3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bcb98 static ??__Eseq_Smog_Idle_LeanL1_inst@seq_Smog_Idle_LeanL1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bcc10 static ??__Eseq_Smog_Idle_LeanL2_inst@seq_Smog_Idle_LeanL2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bcc88 static ??__Eseq_Smog_Idle_LeanL3_inst@seq_Smog_Idle_LeanL3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bcd00 static ??__Eseq_Smog_Idle_LeanL4_inst@seq_Smog_Idle_LeanL4_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bcd78 static ??__Eseq_Smog_Idle_LeanR1_inst@seq_Smog_Idle_LeanR1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bcdf0 static ??__Eseq_Smog_Idle_LeanR2_inst@seq_Smog_Idle_LeanR2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bce68 static ??__Eseq_Smog_Idle_LeanR3_inst@seq_Smog_Idle_LeanR3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bcee0 static ??__Eseq_Smog_Idle_LeanR4_inst@seq_Smog_Idle_LeanR4_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bcf58 static ??__Eseq_Smog_WalkF1_inst@seq_Smog_WalkF1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bcfd0 static ??__Eseq_Smog_WalkF2_inst@seq_Smog_WalkF2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd048 static ??__Eseq_Smog_WalkF3_inst@seq_Smog_WalkF3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd0c0 static ??__Eseq_Smog_WalkF4_inst@seq_Smog_WalkF4_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd138 static ??__Eseq_Smog_WalkF5_inst@seq_Smog_WalkF5_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd1b0 static ??__Eseq_Smog_WalkF6_inst@seq_Smog_WalkF6_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd228 static ??__Eseq_Smog_TurnL_inst@seq_Smog_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd2a0 static ??__Eseq_Smog_TurnR_inst@seq_Smog_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd318 static ??__Eseq_Smog_Blister_Layer_inst@seq_Smog_Blister_Layer_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd390 static ??__Eseq_Smog_Blister_Layer_Reaction_inst@seq_Smog_Blister_Layer_Reaction_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd408 static ??__Eseq_Smog_Blister_Layer_Death_inst@seq_Smog_Blister_Layer_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd480 static ??__Eseq_Smog_Blister_Layer_Death_2_inst@seq_Smog_Blister_Layer_Death_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd4f8 static ??__Eseq_Smog_Blister_Layer_Death_3_inst@seq_Smog_Blister_Layer_Death_3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bd570 static ??__Eseq_Smog_Blister_Layer_Death_4_inst@seq_Smog_Blister_Layer_Death_4_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6d80 static ??__Fseq_Smog_Idle_Base1_inst@seq_Smog_Idle_Base1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6dd8 static ??__Fseq_Smog_Idle_Base2_inst@seq_Smog_Idle_Base2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6e30 static ??__Fseq_Smog_Idle_Base3_inst@seq_Smog_Idle_Base3_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6e88 static ??__Fseq_Smog_Idle_LeanL1_inst@seq_Smog_Idle_LeanL1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6ee0 static ??__Fseq_Smog_Idle_LeanL2_inst@seq_Smog_Idle_LeanL2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6f38 static ??__Fseq_Smog_Idle_LeanL3_inst@seq_Smog_Idle_LeanL3_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6f90 static ??__Fseq_Smog_Idle_LeanL4_inst@seq_Smog_Idle_LeanL4_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6fe8 static ??__Fseq_Smog_Idle_LeanR1_inst@seq_Smog_Idle_LeanR1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7040 static ??__Fseq_Smog_Idle_LeanR2_inst@seq_Smog_Idle_LeanR2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7098 static ??__Fseq_Smog_Idle_LeanR3_inst@seq_Smog_Idle_LeanR3_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f70f0 static ??__Fseq_Smog_Idle_LeanR4_inst@seq_Smog_Idle_LeanR4_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7148 static ??__Fseq_Smog_WalkF1_inst@seq_Smog_WalkF1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f71a0 static ??__Fseq_Smog_WalkF2_inst@seq_Smog_WalkF2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f71f8 static ??__Fseq_Smog_WalkF3_inst@seq_Smog_WalkF3_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7250 static ??__Fseq_Smog_WalkF4_inst@seq_Smog_WalkF4_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f72a8 static ??__Fseq_Smog_WalkF5_inst@seq_Smog_WalkF5_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7300 static ??__Fseq_Smog_WalkF6_inst@seq_Smog_WalkF6_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7358 static ??__Fseq_Smog_TurnL_inst@seq_Smog_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f73b0 static ??__Fseq_Smog_TurnR_inst@seq_Smog_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7408 static ??__Fseq_Smog_Blister_Layer_inst@seq_Smog_Blister_Layer_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7460 static ??__Fseq_Smog_Blister_Layer_Reaction_inst@seq_Smog_Blister_Layer_Reaction_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f74b8 static ??__Fseq_Smog_Blister_Layer_Death_inst@seq_Smog_Blister_Layer_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7510 static ??__Fseq_Smog_Blister_Layer_Death_2_inst@seq_Smog_Blister_Layer_Death_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f7568 static ??__Fseq_Smog_Blister_Layer_Death_3_inst@seq_Smog_Blister_Layer_Death_3_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f75c0 static ??__Fseq_Smog_Blister_Layer_Death_4_inst@seq_Smog_Blister_Layer_Death_4_namespace@@YAXXZ
