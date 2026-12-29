// SHV_Lurker_SeqNavigation.cpp
#include "SHV_LurkerCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"








short sq_idx_Lurker_Idle_Raised;
SCRIPT_SEQUENCE(seq_Lurker_Idle_Raised, char_script_Lurker, "Lurker_Idle_Raised", sq_idx_Lurker_Idle_Raised) // FUNCTION: SHH 0x109b4250 // FUNCTION: SHH360 0x82d1afe8

SCRIPT_SEQUENCE_INIT(seq_Lurker_Idle_Raised) // FUNCTION: SHH 0x109b42a0 // FUNCTION: SHH360 0x82d17f40
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "LRK_Idle_Raised";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Idle_Raised) // FUNCTION: SHH 0x109b42d0 // FUNCTION: SHH360 0x82d17f68
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b44b0 // FUNCTION: SHH360 0x82d15cc0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109b44d0 // FUNCTION: SHH360 0x82d15cc8

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TFrameRangeCondition condition(0, 25, -1), ) // FUNCTION: SHH 0x109b45d0 // FUNCTION: SHH360 0x82d15da0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TFrameRangeCondition condition(26, 26, 0), float fRandSpeed = (float)c.giRandom(7, 10) * 0.1f; c.Anim_SetSpeed(fRandSpeed, 0);) // FUNCTION: SHH 0x109b45f0 // FUNCTION: SHH360 0x82d15da8


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TFrameRangeCondition condition(27, 50, -1), ) // FUNCTION: SHH 0x109b4640 // FUNCTION: SHH360 0x82d15e10
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TFrameRangeCondition condition(51, 51, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x109b4660 // FUNCTION: SHH360 0x82d15e18
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Raised, char_script_Lurker, TFrameRangeCondition condition(52, -1, -1), ) // FUNCTION: SHH 0x109b4690 // FUNCTION: SHH360 0x82d15e30
SCRIPT_SEQUENCE_TICK(seq_Lurker_Idle_Raised, char_script_Lurker) // FUNCTION: SHH 0x109b46b0 // FUNCTION: SHH360 0x82d15e38

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Idle_Raised) // FUNCTION: SHH360 0x82d19ce8



short sq_idx_Lurker_Idle_Down;
SCRIPT_SEQUENCE(seq_Lurker_Idle_Down, char_script_Lurker, "Lurker_Idle_Down", sq_idx_Lurker_Idle_Down) // FUNCTION: SHH 0x109b46e0 // FUNCTION: SHH360 0x82d19d38

SCRIPT_SEQUENCE_INIT(seq_Lurker_Idle_Down) // FUNCTION: SHH 0x109b4730 // FUNCTION: SHH360 0x82d18138
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "lrk_idle_down_vb";


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Idle_Down) // FUNCTION: SHH 0x109b4770 // FUNCTION: SHH360 0x82d18170
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Down, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b4810 // FUNCTION: SHH360 0x82d15e40
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109b4830 // FUNCTION: SHH360 0x82d15e48


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Idle_Down, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b4930 // FUNCTION: SHH360 0x82d15f20
SCRIPT_SEQUENCE_TICK(seq_Lurker_Idle_Down, char_script_Lurker) // FUNCTION: SHH 0x109b4950 // FUNCTION: SHH360 0x82d15f28

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Idle_Down) // FUNCTION: SHH360 0x82d19da0
























short sq_idx_Lurker_Roar;
SCRIPT_SEQUENCE(seq_Lurker_Roar, char_script_Lurker, "Lurker_Roar", sq_idx_Lurker_Roar) SCRIPT_SEQUENCE_INIT(seq_Lurker_Roar) m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "lrk_roar"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Roar) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Roar, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Roar, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerAmbient = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Roar, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Roar, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerAmbient = false; c.iTicksSinceLastEmerge = 0;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Roar, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Roar, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Roar) // FUNCTION: SHH 0x109b4980 // FUNCTION: SHH 0x109b49d0 // FUNCTION: SHH 0x109b4a00 // FUNCTION: SHH 0x109b4ae0 // FUNCTION: SHH 0x109b4b00 // FUNCTION: SHH 0x109b4c10 // FUNCTION: SHH 0x109b4c40 // FUNCTION: SHH 0x109b4c70 // FUNCTION: SHH 0x109b4c90 // FUNCTION: SHH360 0x82d19df0 // FUNCTION: SHH360 0x82d18230 // FUNCTION: SHH360 0x82d18250 // FUNCTION: SHH360 0x82d15f30 // FUNCTION: SHH360 0x82d15f38 // FUNCTION: SHH360 0x82d16018 // FUNCTION: SHH360 0x82d16028 // FUNCTION: SHH360 0x82d16038 // FUNCTION: SHH360 0x82d16040 // FUNCTION: SHH360 0x82d19e58





short sq_idx_Lurker_Crawl;
SCRIPT_SEQUENCE(seq_Lurker_Crawl, char_script_Lurker, "Lurker_Crawl", sq_idx_Lurker_Crawl) // FUNCTION: SHH 0x109b4cc0 // FUNCTION: SHH360 0x82d19ea8

SCRIPT_SEQUENCE_INIT(seq_Lurker_Crawl) // FUNCTION: SHH 0x109b4d10 // FUNCTION: SHH360 0x82d18340
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "lrk_crawl_f_2";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Crawl) // FUNCTION: SHH 0x109b4d50 // FUNCTION: SHH360 0x82d18378
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b4e30 // FUNCTION: SHH360 0x82d16048
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerPlayNavSound(); c.bLurkerMidCrawlCycle = true;) // FUNCTION: SHH 0x109b4e50 // FUNCTION: SHH360 0x82d16050


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.bLurkerMidCrawlCycle = false;) // FUNCTION: SHH 0x109b4f60 // FUNCTION: SHH360 0x82d16138
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bLurkerMidCrawlCycle = false;) // FUNCTION: SHH 0x109b4f80 // FUNCTION: SHH360 0x82d16148
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b4fa0 // FUNCTION: SHH360 0x82d16158
SCRIPT_SEQUENCE_TICK(seq_Lurker_Crawl, char_script_Lurker) // FUNCTION: SHH 0x109b4fc0 // FUNCTION: SHH360 0x82d16160

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Crawl) // FUNCTION: SHH360 0x82d19f10



short sq_idx_Lurker_Crawl_V2;
SCRIPT_SEQUENCE(seq_Lurker_Crawl_V2, char_script_Lurker, "Lurker_Crawl_V2", sq_idx_Lurker_Crawl_V2) // FUNCTION: SHH 0x109b4ff0 // FUNCTION: SHH360 0x82d19f60

SCRIPT_SEQUENCE_INIT(seq_Lurker_Crawl_V2) // FUNCTION: SHH 0x109b5040 // FUNCTION: SHH360 0x82d18468
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "lrk_crawl_f_3";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Crawl_V2) // FUNCTION: SHH 0x109b5080 // FUNCTION: SHH360 0x82d184a0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_V2, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b5160 // FUNCTION: SHH360 0x82d16168
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_V2, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerPlayNavSound(); c.bLurkerMidCrawlCycle = true;) // FUNCTION: SHH 0x109b5180 // FUNCTION: SHH360 0x82d16170


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_V2, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.bLurkerMidCrawlCycle = false;) // FUNCTION: SHH 0x109b5290 // FUNCTION: SHH360 0x82d16258
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_V2, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bLurkerMidCrawlCycle = false;) // FUNCTION: SHH 0x109b52b0 // FUNCTION: SHH360 0x82d16268
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_V2, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b52d0 // FUNCTION: SHH360 0x82d16278
SCRIPT_SEQUENCE_TICK(seq_Lurker_Crawl_V2, char_script_Lurker) // FUNCTION: SHH 0x109b52f0 // FUNCTION: SHH360 0x82d16280

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Crawl_V2) // FUNCTION: SHH360 0x82d19fc8




short sq_idx_Lurker_Scurry;
SCRIPT_SEQUENCE(seq_Lurker_Scurry, char_script_Lurker, "Lurker_Scurry", sq_idx_Lurker_Scurry) // FUNCTION: SHH 0x109b5320 // FUNCTION: SHH360 0x82d1a018

SCRIPT_SEQUENCE_INIT(seq_Lurker_Scurry) // FUNCTION: SHH 0x109b5370 // FUNCTION: SHH360 0x82d18590
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "lrk_scurry_f";
	m_speed = 0.8f;


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Scurry) // FUNCTION: SHH 0x109b53d0 // FUNCTION: SHH360 0x82d185e0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scurry, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b5470 // FUNCTION: SHH360 0x82d16288
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scurry, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109b5490 // FUNCTION: SHH360 0x82d16290

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Scurry, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b5590 // FUNCTION: SHH360 0x82d16368
SCRIPT_SEQUENCE_TICK(seq_Lurker_Scurry, char_script_Lurker) // FUNCTION: SHH 0x109b55b0 // FUNCTION: SHH360 0x82d16370

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Scurry) // FUNCTION: SHH360 0x82d1a080








short sq_idx_Lurker_Down_Trans_Raised;
SCRIPT_SEQUENCE(seq_Lurker_Down_Trans_Raised, char_script_Lurker, "Lurker_Down_Trans_Raised", sq_idx_Lurker_Down_Trans_Raised) // FUNCTION: SHH 0x109b55e0 // FUNCTION: SHH360 0x82d1a0d0

SCRIPT_SEQUENCE_INIT(seq_Lurker_Down_Trans_Raised) // FUNCTION: SHH 0x109b5630 // FUNCTION: SHH360 0x82d16378

	m_animName = "lrk_idled_trans_idler";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Down_Trans_Raised) // FUNCTION: SHH 0x109b5650 // FUNCTION: SHH360 0x82d186a0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_Trans_Raised, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b5730 // FUNCTION: SHH360 0x82d16388
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_Trans_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) // FUNCTION: SHH 0x109b5750 // FUNCTION: SHH360 0x82d16390

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_Trans_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x109b5890 // FUNCTION: SHH360 0x82d164a8


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_Trans_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_Trans_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b58c0 // FUNCTION: SHH 0x109b58e0 // FUNCTION: SHH360 0x82d164c0 // FUNCTION: SHH360 0x82d164c8
SCRIPT_SEQUENCE_TICK(seq_Lurker_Down_Trans_Raised, char_script_Lurker) // FUNCTION: SHH 0x109b5900 // FUNCTION: SHH360 0x82d164d0

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Down_Trans_Raised) // FUNCTION: SHH360 0x82d1a138



short sq_idx_Lurker_Raised_Trans_Down;
SCRIPT_SEQUENCE(seq_Lurker_Raised_Trans_Down, char_script_Lurker, "Lurker_Raised_Trans_Down", sq_idx_Lurker_Raised_Trans_Down) // FUNCTION: SHH 0x109b5930 // FUNCTION: SHH360 0x82d1a188

SCRIPT_SEQUENCE_INIT(seq_Lurker_Raised_Trans_Down) // FUNCTION: SHH 0x109b5980 // FUNCTION: SHH360 0x82d164d8
	m_animName = "lrk_idled_trans_idler";

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Raised_Trans_Down) // FUNCTION: SHH 0x109b59a0 // FUNCTION: SHH360 0x82d18790
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_Trans_Down, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b5a80 // FUNCTION: SHH360 0x82d164e8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_Trans_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) // FUNCTION: SHH 0x109b5aa0 // FUNCTION: SHH360 0x82d164f0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_Trans_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdleDown, 0, 10, false);) // FUNCTION: SHH 0x109b5be0 // FUNCTION: SHH360 0x82d16608


	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_Trans_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_Trans_Down, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b5c10 // FUNCTION: SHH 0x109b5c30 // FUNCTION: SHH360 0x82d16620 // FUNCTION: SHH360 0x82d16628
SCRIPT_SEQUENCE_TICK(seq_Lurker_Raised_Trans_Down, char_script_Lurker) // FUNCTION: SHH 0x109b5c50 // FUNCTION: SHH360 0x82d16630

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Raised_Trans_Down) // FUNCTION: SHH360 0x82d1a1f0



short sq_idx_Lurker_Crawl_To_Raised;
SCRIPT_SEQUENCE(seq_Lurker_Crawl_To_Raised, char_script_Lurker, "Lurker_Crawl_To_Raised", sq_idx_Lurker_Crawl_To_Raised) // FUNCTION: SHH 0x109b5c80 // FUNCTION: SHH360 0x82d1a240

SCRIPT_SEQUENCE_INIT(seq_Lurker_Crawl_To_Raised) // FUNCTION: SHH 0x109b5cd0 // FUNCTION: SHH360 0x82d16638
	m_animName = "LRK_CrawlFToIdleRaised_Trans";
	m_speed = 0.7f;



SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Crawl_To_Raised) // FUNCTION: SHH 0x109b5d00 // FUNCTION: SHH360 0x82d18880
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_To_Raised, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b5dc0 // FUNCTION: SHH360 0x82d16658
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_To_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109b5de0 // FUNCTION: SHH360 0x82d16660
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_To_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x109b5ee0 // FUNCTION: SHH360 0x82d16738

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Crawl_To_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b5f10 // FUNCTION: SHH360 0x82d16750
SCRIPT_SEQUENCE_TICK(seq_Lurker_Crawl_To_Raised, char_script_Lurker) // FUNCTION: SHH 0x109b5f30 // FUNCTION: SHH360 0x82d16758

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Crawl_To_Raised) // FUNCTION: SHH360 0x82d1a2a8



short sq_idx_Lurker_Raised_To_Crawl;
SCRIPT_SEQUENCE(seq_Lurker_Raised_To_Crawl, char_script_Lurker, "Lurker_Raised_To_Crawl", sq_idx_Lurker_Raised_To_Crawl) // FUNCTION: SHH 0x109b5f60 // FUNCTION: SHH360 0x82d1a2f8

SCRIPT_SEQUENCE_INIT(seq_Lurker_Raised_To_Crawl) // FUNCTION: SHH 0x109b5fb0 // FUNCTION: SHH360 0x82d16760
	m_animName = "LRK_IdleRaisedToCrawlF3_Trans";
	m_speed = 0.7f;


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Raised_To_Crawl) // FUNCTION: SHH 0x109b5fe0 // FUNCTION: SHH360 0x82d18958
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Crawl, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b60a0 // FUNCTION: SHH360 0x82d16780
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Crawl, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109b60c0 // FUNCTION: SHH360 0x82d16788
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Crawl, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.RandomLurkerCrawlSequence(), 0, 10, false);) // FUNCTION: SHH 0x109b61c0 // FUNCTION: SHH360 0x82d16860

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Crawl, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b61f0 // FUNCTION: SHH360 0x82d168a8
SCRIPT_SEQUENCE_TICK(seq_Lurker_Raised_To_Crawl, char_script_Lurker) // FUNCTION: SHH 0x109b6210 // FUNCTION: SHH360 0x82d168b0

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Raised_To_Crawl) // FUNCTION: SHH360 0x82d1a360



short sq_idx_Lurker_Slither_To_Raised;
SCRIPT_SEQUENCE(seq_Lurker_Slither_To_Raised, char_script_Lurker, "Lurker_Slither_To_Raised", sq_idx_Lurker_Slither_To_Raised) // FUNCTION: SHH 0x109b6240 // FUNCTION: SHH360 0x82d1a3b0

SCRIPT_SEQUENCE_INIT(seq_Lurker_Slither_To_Raised) // FUNCTION: SHH 0x109b6290 // FUNCTION: SHH360 0x82d168b8
	m_animName = "LRK_ScurryF2ToIdleRaised_Trans";
	m_speed = 0.7f;


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Slither_To_Raised) // FUNCTION: SHH 0x109b62c0 // FUNCTION: SHH360 0x82d18a30
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither_To_Raised, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b6380 // FUNCTION: SHH360 0x82d168d8
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither_To_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) // FUNCTION: SHH 0x109b63a0 // FUNCTION: SHH360 0x82d168e0

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither_To_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sIdle, 0, 10, false);) // FUNCTION: SHH 0x109b64e0 // FUNCTION: SHH360 0x82d169f8

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither_To_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b6510 // FUNCTION: SHH360 0x82d16a10
SCRIPT_SEQUENCE_TICK(seq_Lurker_Slither_To_Raised, char_script_Lurker) // FUNCTION: SHH 0x109b6530 // FUNCTION: SHH360 0x82d16a18

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Slither_To_Raised) // FUNCTION: SHH360 0x82d1a418


short sq_idx_Lurker_Down_To_Slither;
SCRIPT_SEQUENCE(seq_Lurker_Down_To_Slither, char_script_Lurker, "Lurker_Down_To_Slither", sq_idx_Lurker_Down_To_Slither) // FUNCTION: SHH 0x109b6560 // FUNCTION: SHH360 0x82d1a468

SCRIPT_SEQUENCE_INIT(seq_Lurker_Down_To_Slither) // FUNCTION: SHH 0x109b65b0 // FUNCTION: SHH360 0x82d16a20
	m_animName = "lrk_idled_trans_scurry";
	m_speed = 0.7f;


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Down_To_Slither) // FUNCTION: SHH 0x109b65e0 // FUNCTION: SHH360 0x82d18b08
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_To_Slither, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b66a0 // FUNCTION: SHH360 0x82d16a40
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_To_Slither, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); }) // FUNCTION: SHH 0x109b66c0 // FUNCTION: SHH360 0x82d16a48
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_To_Slither, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sSlither, 0, 10, false);) // FUNCTION: SHH 0x109b67c0 // FUNCTION: SHH360 0x82d16b20

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Down_To_Slither, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b67f0 // FUNCTION: SHH360 0x82d16b38
SCRIPT_SEQUENCE_TICK(seq_Lurker_Down_To_Slither, char_script_Lurker) // FUNCTION: SHH 0x109b6810 // FUNCTION: SHH360 0x82d16b40

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Down_To_Slither) // FUNCTION: SHH360 0x82d1a4d0



short sq_idx_Lurker_Raised_To_Slither;
SCRIPT_SEQUENCE(seq_Lurker_Raised_To_Slither, char_script_Lurker, "Lurker_Raised_To_Slither", sq_idx_Lurker_Raised_To_Slither) // FUNCTION: SHH 0x109b6840 // FUNCTION: SHH360 0x82d1a520

SCRIPT_SEQUENCE_INIT(seq_Lurker_Raised_To_Slither) // FUNCTION: SHH 0x109b6890 // FUNCTION: SHH360 0x82d16b48
	m_animName = "LRK_IdleRaisedToScurryF2_Trans";
	m_speed = 0.7f;


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Raised_To_Slither) // FUNCTION: SHH 0x109b68c0 // FUNCTION: SHH360 0x82d18be0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Slither, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b6980 // FUNCTION: SHH360 0x82d16b68
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Slither, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerSplashEffect(TString("bind_head"), TString("IDS_FX_LURKERSCRATCHLEFT"), false);) // FUNCTION: SHH 0x109b69a0 // FUNCTION: SHH360 0x82d16b70

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Slither, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(c.sSlither, 0, 10, false);) // FUNCTION: SHH 0x109b6ae0 // FUNCTION: SHH360 0x82d16c88

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Raised_To_Slither, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109b6b10 // FUNCTION: SHH360 0x82d16ca0
SCRIPT_SEQUENCE_TICK(seq_Lurker_Raised_To_Slither, char_script_Lurker) // FUNCTION: SHH 0x109b6b30 // FUNCTION: SHH360 0x82d16ca8

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Raised_To_Slither) // FUNCTION: SHH360 0x82d1a588



short sq_idx_Lurker_Slither;
SCRIPT_SEQUENCE(seq_Lurker_Slither, char_script_Lurker, "Lurker_Slither", sq_idx_Lurker_Slither) // FUNCTION: SHH 0x109b6b60 // FUNCTION: SHH360 0x82d1a5d8

SCRIPT_SEQUENCE_INIT(seq_Lurker_Slither) // FUNCTION: SHH 0x109b6bb0 // FUNCTION: SHH360 0x82d18cb8
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "lrk_scurry_f_2";
	m_speed = 0.85f;


SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Slither) // FUNCTION: SHH 0x109b6c10 // FUNCTION: SHH360 0x82d18d08
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b6d50 // FUNCTION: SHH360 0x82d16cb0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.LurkerPlayNavSound();) // FUNCTION: SHH 0x109b6d70 // FUNCTION: SHH360 0x82d16cb8

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither, char_script_Lurker, TFrameRangeCondition condition(0, 25, -1), ) // FUNCTION: SHH 0x109b6e70 // FUNCTION: SHH360 0x82d16d98

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither, char_script_Lurker, TFrameRangeCondition condition(26, 26, 0), ) // FUNCTION: SHH 0x109b6e90 // FUNCTION: SHH360 0x82d16da0
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_Slither, char_script_Lurker, TFrameRangeCondition condition(27, -1, -1), ) // FUNCTION: SHH 0x109b6eb0 // FUNCTION: SHH360 0x82d16da8
SCRIPT_SEQUENCE_TICK(seq_Lurker_Slither, char_script_Lurker) // FUNCTION: SHH 0x109b6ed0 // FUNCTION: SHH360 0x82d16db0

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Slither) // FUNCTION: SHH360 0x82d1a640



































short sq_idx_Lurker_IMS_Car_Emerge;
SCRIPT_SEQUENCE(seq_Lurker_IMS_Car_Emerge, char_script_Lurker, "Lurker_IMS_Car_Emerge", sq_idx_Lurker_IMS_Car_Emerge) SCRIPT_SEQUENCE_INIT(seq_Lurker_IMS_Car_Emerge) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "lrk_ims_car_emerge"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_IMS_Car_Emerge) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Car_Emerge, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Car_Emerge, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("InitDamage"), TIDStringLiteral("bind_spine1")); c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Car_Emerge, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Car_Emerge, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.CurSequence_GetIndex() == sq_idx_Lurker_IMS_Drain_Emerge) { c.Blend(sq_idx_Lurker_IMS_Drain_SlitherOut, 0, 0, false); } else { c.BlendFromCommittedState(-1, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Car_Emerge, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_IMS_Car_Emerge, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_IMS_Car_Emerge) short sq_idx_Lurker_IMS_Drain_Emerge; // FUNCTION: SHH 0x109b6f00 // FUNCTION: SHH 0x109b6f50 // FUNCTION: SHH 0x109b6f90 // FUNCTION: SHH 0x109b7070 // FUNCTION: SHH 0x109b7090 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x109b7240 // FUNCTION: SHH 0x109b7270 // seqgen: functor statement // FUNCTION: SHH 0x109b72c0 // FUNCTION: SHH 0x109b72e0 // FUNCTION: SHH360 0x82d1a690 // FUNCTION: SHH360 0x82d18e48 // FUNCTION: SHH360 0x82d18e80 // FUNCTION: SHH360 0x82d16db8 // FUNCTION: SHH360 0x82d16dc0 // FUNCTION: SHH360 0x82d16f08 // FUNCTION: SHH360 0x82d16f40 // FUNCTION: SHH360 0x82d16fc8 // FUNCTION: SHH360 0x82d16fd0 // FUNCTION: SHH360 0x82d1a6f8
SCRIPT_SEQUENCE(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker, "Lurker_IMS_Drain_Emerge", sq_idx_Lurker_IMS_Drain_Emerge) SCRIPT_SEQUENCE_INIT(seq_Lurker_IMS_Drain_Emerge) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "lrk_ims_drain_emerge"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_IMS_Drain_Emerge) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("InitDamage"), TIDStringLiteral("bind_spine1")); c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.CurSequence_GetIndex() == sq_idx_Lurker_IMS_Drain_Emerge) { c.Blend(sq_idx_Lurker_IMS_Drain_SlitherOut, 0, 0, false); } else { c.BlendFromCommittedState(-1, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_IMS_Drain_Emerge, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_IMS_Drain_Emerge) short sq_idx_Lurker_IMS_Drain_Emerge_Sloped; // FUNCTION: SHH 0x109b7310 // FUNCTION: SHH 0x109b7360 // FUNCTION: SHH 0x109b73a0 // FUNCTION: SHH 0x109b7480 // FUNCTION: SHH 0x109b74a0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x109b7650 // FUNCTION: SHH 0x109b7680 // seqgen: functor statement // FUNCTION: SHH 0x109b76d0 // FUNCTION: SHH 0x109b76f0 // FUNCTION: SHH360 0x82d1a748 // FUNCTION: SHH360 0x82d18f70 // FUNCTION: SHH360 0x82d18fa8 // FUNCTION: SHH360 0x82d16fd8 // FUNCTION: SHH360 0x82d16fe0 // FUNCTION: SHH360 0x82d17128 // FUNCTION: SHH360 0x82d17160 // FUNCTION: SHH360 0x82d171e8 // FUNCTION: SHH360 0x82d171f0 // FUNCTION: SHH360 0x82d1a7b0
SCRIPT_SEQUENCE(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker, "Lurker_IMS_Drain_Emerge_Sloped", sq_idx_Lurker_IMS_Drain_Emerge_Sloped) SCRIPT_SEQUENCE_INIT(seq_Lurker_IMS_Drain_Emerge_Sloped) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "lrk_ims_drain_retreat_v2"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_IMS_Drain_Emerge_Sloped) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("InitDamage"), TIDStringLiteral("bind_spine1")); c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.CurSequence_GetIndex() == sq_idx_Lurker_IMS_Drain_Emerge) { c.Blend(sq_idx_Lurker_IMS_Drain_SlitherOut, 0, 0, false); } else { c.BlendFromCommittedState(-1, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_IMS_Drain_Emerge_Sloped, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_IMS_Drain_Emerge_Sloped) short sq_idx_Lurker_IMS_Drain_Exit; // FUNCTION: SHH 0x109b7720 // FUNCTION: SHH 0x109b7770 // FUNCTION: SHH 0x109b77b0 // FUNCTION: SHH 0x109b7890 // FUNCTION: SHH 0x109b78b0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x109b7a60 // FUNCTION: SHH 0x109b7a90 // seqgen: functor statement // FUNCTION: SHH 0x109b7ae0 // FUNCTION: SHH 0x109b7b00 // FUNCTION: SHH360 0x82d1a800 // FUNCTION: SHH360 0x82d19098 // FUNCTION: SHH360 0x82d190d0 // FUNCTION: SHH360 0x82d171f8 // FUNCTION: SHH360 0x82d17200 // FUNCTION: SHH360 0x82d17348 // FUNCTION: SHH360 0x82d17380 // FUNCTION: SHH360 0x82d17408 // FUNCTION: SHH360 0x82d17410 // FUNCTION: SHH360 0x82d1a868
SCRIPT_SEQUENCE(seq_Lurker_IMS_Drain_Exit, char_script_Lurker, "Lurker_IMS_Drain_Exit", sq_idx_Lurker_IMS_Drain_Exit) SCRIPT_SEQUENCE_INIT(seq_Lurker_IMS_Drain_Exit) m_defaultCategory.Set(_sqcat_suspended); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_doNotSetFriction); m_animName = "lrk_ims_drain_retreat"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_IMS_Drain_Exit) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Exit, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Exit, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("InitDamage"), TIDStringLiteral("bind_spine1")); c.Phys_TurnOffAllCollisions();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Exit, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_RestoreCollisions(); c.IMS_ClearIMS();) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Exit, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.CurSequence_GetIndex() == sq_idx_Lurker_IMS_Drain_Emerge) { c.Blend(sq_idx_Lurker_IMS_Drain_SlitherOut, 0, 0, false); } else { c.BlendFromCommittedState(-1, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_Exit, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_IMS_Drain_Exit, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_IMS_Drain_Exit) // FUNCTION: SHH 0x109b7b30 // FUNCTION: SHH 0x109b7b80 // FUNCTION: SHH 0x109b7bc0 // FUNCTION: SHH 0x109b7ca0 // FUNCTION: SHH 0x109b7cc0 // seqgen: functor unexpected prologue // FUNCTION: SHH 0x109b7e70 // FUNCTION: SHH 0x109b7ea0 // seqgen: functor statement // FUNCTION: SHH 0x109b7ef0 // FUNCTION: SHH 0x109b7f10 // FUNCTION: SHH360 0x82d1a8b8 // FUNCTION: SHH360 0x82d191c0 // FUNCTION: SHH360 0x82d191f8 // FUNCTION: SHH360 0x82d17418 // FUNCTION: SHH360 0x82d17420 // FUNCTION: SHH360 0x82d17568 // FUNCTION: SHH360 0x82d175a0 // FUNCTION: SHH360 0x82d17628 // FUNCTION: SHH360 0x82d17630 // FUNCTION: SHH360 0x82d1a920



short sq_idx_Lurker_IMS_Drain_SlitherOut;
SCRIPT_SEQUENCE(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker, "Lurker_IMS_Drain_SlitherOut", sq_idx_Lurker_IMS_Drain_SlitherOut) // FUNCTION: SHH 0x109b7f40 // FUNCTION: SHH360 0x82d1a970

SCRIPT_SEQUENCE_INIT(seq_Lurker_IMS_Drain_SlitherOut) // FUNCTION: SHH 0x109b7f90 // FUNCTION: SHH360 0x82d192e8
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "lrk_scurry_f_2";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Lurker_IMS_Drain_SlitherOut) // FUNCTION: SHH 0x109b7fe0 // FUNCTION: SHH360 0x82d19328
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker, TDummyCondition condition, ) // FUNCTION: SHH 0x109b8120 // FUNCTION: SHH360 0x82d17638
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Lurker_Slither_To_Raised, 0, 10, false);) // FUNCTION: SHH 0x109b8140 // FUNCTION: SHH360 0x82d17640

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker, TFrameRangeCondition condition(0, 25, -1), ) // FUNCTION: SHH 0x109b8170 // FUNCTION: SHH360 0x82d17660

	SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker, TFrameRangeCondition condition(26, 26, 0), ) // FUNCTION: SHH 0x109b8190 // FUNCTION: SHH360 0x82d17668
	SCRIPT_SEQUENCE_EVENT(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker, TFrameRangeCondition condition(27, -1, -1), ) // FUNCTION: SHH 0x109b81b0 // FUNCTION: SHH360 0x82d17670
SCRIPT_SEQUENCE_TICK(seq_Lurker_IMS_Drain_SlitherOut, char_script_Lurker) // FUNCTION: SHH 0x109b81d0 // FUNCTION: SHH360 0x82d17678

SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_IMS_Drain_SlitherOut) // FUNCTION: SHH360 0x82d1a9d8
























short sq_idx_Lurker_Turn_L90_Raised;
SCRIPT_SEQUENCE(seq_Lurker_Turn_L90_Raised, char_script_Lurker, "Lurker_Turn_L90_Raised", sq_idx_Lurker_Turn_L90_Raised) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_L90_Raised) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_l_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_L90_Raised) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Raised, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_L90_Raised, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_L90_Raised) short sq_idx_Lurker_Turn_R90_Raised; // FUNCTION: SHH 0x109b8200 // FUNCTION: SHH 0x109b8250 // FUNCTION: SHH 0x109b8280 // FUNCTION: SHH 0x109b8360 // FUNCTION: SHH 0x109b8380 // FUNCTION: SHH 0x109b8490 // FUNCTION: SHH 0x109b84c0 // FUNCTION: SHH 0x109b84e0 // FUNCTION: SHH 0x109b8500 // FUNCTION: SHH360 0x82d1aa28 // FUNCTION: SHH360 0x82d19468 // FUNCTION: SHH360 0x82d19488 // FUNCTION: SHH360 0x82d17680 // FUNCTION: SHH360 0x82d17688 // FUNCTION: SHH360 0x82d17768 // FUNCTION: SHH360 0x82d17778 // FUNCTION: SHH360 0x82d17788 // FUNCTION: SHH360 0x82d17790 // FUNCTION: SHH360 0x82d1aa90
SCRIPT_SEQUENCE(seq_Lurker_Turn_R90_Raised, char_script_Lurker, "Lurker_Turn_R90_Raised", sq_idx_Lurker_Turn_R90_Raised) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_R90_Raised) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_r_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_R90_Raised) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Raised, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_R90_Raised, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_R90_Raised) short sq_idx_Lurker_Turn_L90_Down; // FUNCTION: SHH 0x109b8530 // FUNCTION: SHH 0x109b8580 // FUNCTION: SHH 0x109b85b0 // FUNCTION: SHH 0x109b8690 // FUNCTION: SHH 0x109b86b0 // FUNCTION: SHH 0x109b87c0 // FUNCTION: SHH 0x109b87f0 // FUNCTION: SHH 0x109b8810 // FUNCTION: SHH 0x109b8830 // FUNCTION: SHH360 0x82d1aae0 // FUNCTION: SHH360 0x82d19578 // FUNCTION: SHH360 0x82d19598 // FUNCTION: SHH360 0x82d17798 // FUNCTION: SHH360 0x82d177a0 // FUNCTION: SHH360 0x82d17880 // FUNCTION: SHH360 0x82d17890 // FUNCTION: SHH360 0x82d178a0 // FUNCTION: SHH360 0x82d178a8 // FUNCTION: SHH360 0x82d1ab48
SCRIPT_SEQUENCE(seq_Lurker_Turn_L90_Down, char_script_Lurker, "Lurker_Turn_L90_Down", sq_idx_Lurker_Turn_L90_Down) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_L90_Down) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_l_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_L90_Down) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Down, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L90_Down, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_L90_Down, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_L90_Down) short sq_idx_Lurker_Turn_R90_Down; // FUNCTION: SHH 0x109b8860 // FUNCTION: SHH 0x109b88b0 // FUNCTION: SHH 0x109b88e0 // FUNCTION: SHH 0x109b89c0 // FUNCTION: SHH 0x109b89e0 // FUNCTION: SHH 0x109b8af0 // FUNCTION: SHH 0x109b8b20 // FUNCTION: SHH 0x109b8b40 // FUNCTION: SHH 0x109b8b60 // FUNCTION: SHH360 0x82d1ab98 // FUNCTION: SHH360 0x82d19688 // FUNCTION: SHH360 0x82d196a8 // FUNCTION: SHH360 0x82d178b0 // FUNCTION: SHH360 0x82d178b8 // FUNCTION: SHH360 0x82d17998 // FUNCTION: SHH360 0x82d179a8 // FUNCTION: SHH360 0x82d179b8 // FUNCTION: SHH360 0x82d179c0 // FUNCTION: SHH360 0x82d1ac00
SCRIPT_SEQUENCE(seq_Lurker_Turn_R90_Down, char_script_Lurker, "Lurker_Turn_R90_Down", sq_idx_Lurker_Turn_R90_Down) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_R90_Down) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_r_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_R90_Down) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Down, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R90_Down, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_R90_Down, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_R90_Down) short sq_idx_Lurker_Turn_L180_Raised; // FUNCTION: SHH 0x109b8b90 // FUNCTION: SHH 0x109b8be0 // FUNCTION: SHH 0x109b8c10 // FUNCTION: SHH 0x109b8cf0 // FUNCTION: SHH 0x109b8d10 // FUNCTION: SHH 0x109b8e20 // FUNCTION: SHH 0x109b8e50 // FUNCTION: SHH 0x109b8e70 // FUNCTION: SHH 0x109b8e90 // FUNCTION: SHH360 0x82d1ac50 // FUNCTION: SHH360 0x82d19798 // FUNCTION: SHH360 0x82d197b8 // FUNCTION: SHH360 0x82d179c8 // FUNCTION: SHH360 0x82d179d0 // FUNCTION: SHH360 0x82d17ab0 // FUNCTION: SHH360 0x82d17ac0 // FUNCTION: SHH360 0x82d17ad0 // FUNCTION: SHH360 0x82d17ad8 // FUNCTION: SHH360 0x82d1acb8
SCRIPT_SEQUENCE(seq_Lurker_Turn_L180_Raised, char_script_Lurker, "Lurker_Turn_L180_Raised", sq_idx_Lurker_Turn_L180_Raised) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_L180_Raised) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_l_180_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_L180_Raised) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Raised, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_L180_Raised, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_L180_Raised) short sq_idx_Lurker_Turn_R180_Raised; // FUNCTION: SHH 0x109b8ec0 // FUNCTION: SHH 0x109b8f10 // FUNCTION: SHH 0x109b8f40 // FUNCTION: SHH 0x109b9020 // FUNCTION: SHH 0x109b9040 // FUNCTION: SHH 0x109b9150 // FUNCTION: SHH 0x109b9180 // FUNCTION: SHH 0x109b91a0 // FUNCTION: SHH 0x109b91c0 // FUNCTION: SHH360 0x82d1ad08 // FUNCTION: SHH360 0x82d198a8 // FUNCTION: SHH360 0x82d198c8 // FUNCTION: SHH360 0x82d17ae0 // FUNCTION: SHH360 0x82d17ae8 // FUNCTION: SHH360 0x82d17bc8 // FUNCTION: SHH360 0x82d17bd8 // FUNCTION: SHH360 0x82d17be8 // FUNCTION: SHH360 0x82d17bf0 // FUNCTION: SHH360 0x82d1ad70
SCRIPT_SEQUENCE(seq_Lurker_Turn_R180_Raised, char_script_Lurker, "Lurker_Turn_R180_Raised", sq_idx_Lurker_Turn_R180_Raised) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_R180_Raised) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_r_180_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_R180_Raised) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Raised, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Raised, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Raised, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_R180_Raised, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_R180_Raised) short sq_idx_Lurker_Turn_L180_Down; // FUNCTION: SHH 0x109b91f0 // FUNCTION: SHH 0x109b9240 // FUNCTION: SHH 0x109b9270 // FUNCTION: SHH 0x109b9350 // FUNCTION: SHH 0x109b9370 // FUNCTION: SHH 0x109b9480 // FUNCTION: SHH 0x109b94b0 // FUNCTION: SHH 0x109b94d0 // FUNCTION: SHH 0x109b94f0 // FUNCTION: SHH360 0x82d1adc0 // FUNCTION: SHH360 0x82d199b8 // FUNCTION: SHH360 0x82d199d8 // FUNCTION: SHH360 0x82d17bf8 // FUNCTION: SHH360 0x82d17c00 // FUNCTION: SHH360 0x82d17ce0 // FUNCTION: SHH360 0x82d17cf0 // FUNCTION: SHH360 0x82d17d00 // FUNCTION: SHH360 0x82d17d08 // FUNCTION: SHH360 0x82d1ae28
SCRIPT_SEQUENCE(seq_Lurker_Turn_L180_Down, char_script_Lurker, "Lurker_Turn_L180_Down", sq_idx_Lurker_Turn_L180_Down) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_L180_Down) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_l_180_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_L180_Down) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Down, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_L180_Down, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_L180_Down, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_L180_Down) short sq_idx_Lurker_Turn_R180_Down; // FUNCTION: SHH 0x109b9520 // FUNCTION: SHH 0x109b9570 // FUNCTION: SHH 0x109b95a0 // FUNCTION: SHH 0x109b9680 // FUNCTION: SHH 0x109b96a0 // FUNCTION: SHH 0x109b97b0 // FUNCTION: SHH 0x109b97e0 // FUNCTION: SHH 0x109b9800 // FUNCTION: SHH 0x109b9820 // FUNCTION: SHH360 0x82d1ae78 // FUNCTION: SHH360 0x82d19ac8 // FUNCTION: SHH360 0x82d19ae8 // FUNCTION: SHH360 0x82d17d10 // FUNCTION: SHH360 0x82d17d18 // FUNCTION: SHH360 0x82d17df8 // FUNCTION: SHH360 0x82d17e08 // FUNCTION: SHH360 0x82d17e18 // FUNCTION: SHH360 0x82d17e20 // FUNCTION: SHH360 0x82d1aee0
SCRIPT_SEQUENCE(seq_Lurker_Turn_R180_Down, char_script_Lurker, "Lurker_Turn_R180_Down", sq_idx_Lurker_Turn_R180_Down) SCRIPT_SEQUENCE_INIT(seq_Lurker_Turn_R180_Down) m_defaultCategory.Set(_sqcat_notmoving); m_animName = "lrk_turn_r_180_raised"; SCRIPT_SEQUENCE_EVENTS(seq_Lurker_Turn_R180_Down) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Down, char_script_Lurker, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Enter), const char* seqName = c.CurSequence_Get(0)->GetName(); TString seqNameStr(seqName); if (c.InShallowLiquid()) { seqNameStr += "_Water"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } if (c.bLurkerHeadless) { seqNameStr += "_Headless"; c.CharEventManager_OverrideSequence(seqNameStr.GetBufPtr(), 0); } c.bLurkerTurning = true;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(0, 0);) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Down, char_script_Lurker, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bLurkerTurning = false;) SCRIPT_SEQUENCE_EVENT(seq_Lurker_Turn_R180_Down, char_script_Lurker, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Lurker_Turn_R180_Down, char_script_Lurker) SCRIPT_SEQUENCE_INSTANCE(seq_Lurker_Turn_R180_Down) // FUNCTION: SHH 0x109b9850 // FUNCTION: SHH 0x109b98a0 // FUNCTION: SHH 0x109b98d0 // FUNCTION: SHH 0x109b99b0 // FUNCTION: SHH 0x109b99d0 // FUNCTION: SHH 0x109b9ae0 // FUNCTION: SHH 0x109b9b10 // FUNCTION: SHH 0x109b9b30 // FUNCTION: SHH 0x109b9b50 // FUNCTION: SHH360 0x82d1af30 // FUNCTION: SHH360 0x82d19bd8 // FUNCTION: SHH360 0x82d19bf8 // FUNCTION: SHH360 0x82d17e28 // FUNCTION: SHH360 0x82d17e30 // FUNCTION: SHH360 0x82d17f10 // FUNCTION: SHH360 0x82d17f20 // FUNCTION: SHH360 0x82d17f30 // FUNCTION: SHH360 0x82d17f38 // FUNCTION: SHH360 0x82d1af98

// FUNCTION: SHH360 0x831b8f08 static ??__Eseq_Lurker_Idle_Raised_inst@seq_Lurker_Idle_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8f80 static ??__Eseq_Lurker_Idle_Down_inst@seq_Lurker_Idle_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b8ff8 static ??__Eseq_Lurker_Roar_inst@seq_Lurker_Roar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9070 static ??__Eseq_Lurker_Crawl_inst@seq_Lurker_Crawl_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b90e8 static ??__Eseq_Lurker_Crawl_V2_inst@seq_Lurker_Crawl_V2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9160 static ??__Eseq_Lurker_Scurry_inst@seq_Lurker_Scurry_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b91d8 static ??__Eseq_Lurker_Down_Trans_Raised_inst@seq_Lurker_Down_Trans_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9250 static ??__Eseq_Lurker_Raised_Trans_Down_inst@seq_Lurker_Raised_Trans_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b92c8 static ??__Eseq_Lurker_Crawl_To_Raised_inst@seq_Lurker_Crawl_To_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9340 static ??__Eseq_Lurker_Raised_To_Crawl_inst@seq_Lurker_Raised_To_Crawl_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b93b8 static ??__Eseq_Lurker_Slither_To_Raised_inst@seq_Lurker_Slither_To_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9430 static ??__Eseq_Lurker_Down_To_Slither_inst@seq_Lurker_Down_To_Slither_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b94a8 static ??__Eseq_Lurker_Raised_To_Slither_inst@seq_Lurker_Raised_To_Slither_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9520 static ??__Eseq_Lurker_Slither_inst@seq_Lurker_Slither_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9598 static ??__Eseq_Lurker_IMS_Car_Emerge_inst@seq_Lurker_IMS_Car_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9610 static ??__Eseq_Lurker_IMS_Drain_Emerge_inst@seq_Lurker_IMS_Drain_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9688 static ??__Eseq_Lurker_IMS_Drain_Emerge_Sloped_inst@seq_Lurker_IMS_Drain_Emerge_Sloped_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9700 static ??__Eseq_Lurker_IMS_Drain_Exit_inst@seq_Lurker_IMS_Drain_Exit_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9778 static ??__Eseq_Lurker_IMS_Drain_SlitherOut_inst@seq_Lurker_IMS_Drain_SlitherOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b97f0 static ??__Eseq_Lurker_Turn_L90_Raised_inst@seq_Lurker_Turn_L90_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9868 static ??__Eseq_Lurker_Turn_R90_Raised_inst@seq_Lurker_Turn_R90_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b98e0 static ??__Eseq_Lurker_Turn_L90_Down_inst@seq_Lurker_Turn_L90_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9958 static ??__Eseq_Lurker_Turn_R90_Down_inst@seq_Lurker_Turn_R90_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b99d0 static ??__Eseq_Lurker_Turn_L180_Raised_inst@seq_Lurker_Turn_L180_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9a48 static ??__Eseq_Lurker_Turn_R180_Raised_inst@seq_Lurker_Turn_R180_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9ac0 static ??__Eseq_Lurker_Turn_L180_Down_inst@seq_Lurker_Turn_L180_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b9b38 static ??__Eseq_Lurker_Turn_R180_Down_inst@seq_Lurker_Turn_R180_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4268 static ??__Fseq_Lurker_Idle_Raised_inst@seq_Lurker_Idle_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f42c0 static ??__Fseq_Lurker_Idle_Down_inst@seq_Lurker_Idle_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4318 static ??__Fseq_Lurker_Roar_inst@seq_Lurker_Roar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4370 static ??__Fseq_Lurker_Crawl_inst@seq_Lurker_Crawl_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f43c8 static ??__Fseq_Lurker_Crawl_V2_inst@seq_Lurker_Crawl_V2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4420 static ??__Fseq_Lurker_Scurry_inst@seq_Lurker_Scurry_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4478 static ??__Fseq_Lurker_Down_Trans_Raised_inst@seq_Lurker_Down_Trans_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f44d0 static ??__Fseq_Lurker_Raised_Trans_Down_inst@seq_Lurker_Raised_Trans_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4528 static ??__Fseq_Lurker_Crawl_To_Raised_inst@seq_Lurker_Crawl_To_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4580 static ??__Fseq_Lurker_Raised_To_Crawl_inst@seq_Lurker_Raised_To_Crawl_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f45d8 static ??__Fseq_Lurker_Slither_To_Raised_inst@seq_Lurker_Slither_To_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4630 static ??__Fseq_Lurker_Down_To_Slither_inst@seq_Lurker_Down_To_Slither_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4688 static ??__Fseq_Lurker_Raised_To_Slither_inst@seq_Lurker_Raised_To_Slither_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f46e0 static ??__Fseq_Lurker_Slither_inst@seq_Lurker_Slither_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4738 static ??__Fseq_Lurker_IMS_Car_Emerge_inst@seq_Lurker_IMS_Car_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4790 static ??__Fseq_Lurker_IMS_Drain_Emerge_inst@seq_Lurker_IMS_Drain_Emerge_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f47e8 static ??__Fseq_Lurker_IMS_Drain_Emerge_Sloped_inst@seq_Lurker_IMS_Drain_Emerge_Sloped_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4840 static ??__Fseq_Lurker_IMS_Drain_Exit_inst@seq_Lurker_IMS_Drain_Exit_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4898 static ??__Fseq_Lurker_IMS_Drain_SlitherOut_inst@seq_Lurker_IMS_Drain_SlitherOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f48f0 static ??__Fseq_Lurker_Turn_L90_Raised_inst@seq_Lurker_Turn_L90_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4948 static ??__Fseq_Lurker_Turn_R90_Raised_inst@seq_Lurker_Turn_R90_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f49a0 static ??__Fseq_Lurker_Turn_L90_Down_inst@seq_Lurker_Turn_L90_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f49f8 static ??__Fseq_Lurker_Turn_R90_Down_inst@seq_Lurker_Turn_R90_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4a50 static ??__Fseq_Lurker_Turn_L180_Raised_inst@seq_Lurker_Turn_L180_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4aa8 static ??__Fseq_Lurker_Turn_R180_Raised_inst@seq_Lurker_Turn_R180_Raised_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4b00 static ??__Fseq_Lurker_Turn_L180_Down_inst@seq_Lurker_Turn_L180_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f4b58 static ??__Fseq_Lurker_Turn_R180_Down_inst@seq_Lurker_Turn_R180_Down_namespace@@YAXXZ
