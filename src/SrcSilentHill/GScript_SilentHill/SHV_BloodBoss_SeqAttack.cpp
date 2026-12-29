// SHV_BloodBoss_SeqAttack.cpp
#include "SHV_BloodBossCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "GO.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "StdMathTrig.h"






short sq_idx_BloodBoss_Bi_SwingLArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, "BloodBoss_Bi_SwingLArm", sq_idx_BloodBoss_Bi_SwingLArm) // FUNCTION: SHH 0x10943770 // FUNCTION: SHH360 0x82cc9de0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_SwingLArm) // FUNCTION: SHH 0x109437c0 // FUNCTION: SHH360 0x82cc50f0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_SwingLeft";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_SwingLArm) // FUNCTION: SHH 0x10943800 // FUNCTION: SHH360 0x82cc5128
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10943ab0 // FUNCTION: SHH360 0x82cc2e88
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Rotate_FaceTarget(c.stalkTarget, 400.0f, 0, 5.0f);) // FUNCTION: SHH 0x10943ad0 // FUNCTION: SHH360 0x82cc2e90


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10943b10 // FUNCTION: SHH360 0x82cc2eb0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 72, -1), ) // FUNCTION: SHH 0x10943b40 // FUNCTION: SHH360 0x82cc2ec0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(73, 73, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true);) // FUNCTION: SHH 0x10943b60 // FUNCTION: SHH360 0x82cc2ec8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(74, 80, -1), ) // FUNCTION: SHH 0x10943ba0 // FUNCTION: SHH360 0x82cc2f10
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(81, 81, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false);) // FUNCTION: SHH 0x10943bc0 // FUNCTION: SHH360 0x82cc2f18


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(82, 84, -1), ) // FUNCTION: SHH 0x10943c00 // FUNCTION: SHH360 0x82cc2f60
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(85, 85, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f), sq_idx_BloodBoss_Bi_BackhandLArm_Trans, 65, 20, false, 24);) // FUNCTION: SHH 0x10943c20 // FUNCTION: SHH360 0x82cc2f68


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(86, -1, -1), ) // FUNCTION: SHH 0x10943d10 // FUNCTION: SHH360 0x82cc3018
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_SwingLArm, char_script_BloodBoss) // FUNCTION: SHH 0x10943d30 // FUNCTION: SHH360 0x82cc3020
	c.Melee_OfferPerfectDefense("Dodge_R", 46, 64, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_SwingLArm) // FUNCTION: SHH360 0x82cc8b98

short sq_idx_BloodBoss_Bi_SwingRArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, "BloodBoss_Bi_SwingRArm", sq_idx_BloodBoss_Bi_SwingRArm) // FUNCTION: SHH 0x10943d70 // FUNCTION: SHH360 0x82cc8be8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_SwingRArm) // FUNCTION: SHH 0x10943dc0 // FUNCTION: SHH360 0x82cc53a8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_SwingRight";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_SwingRArm) // FUNCTION: SHH 0x10943e00 // FUNCTION: SHH360 0x82cc53e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10944150 // FUNCTION: SHH360 0x82cc3068
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Rotate_FaceTarget(c.stalkTarget, 400.0f, 0, 5.0f);) // FUNCTION: SHH 0x10944170 // FUNCTION: SHH360 0x82cc3070


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109441b0 // FUNCTION: SHH360 0x82cc3090


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 72, -1), ) // FUNCTION: SHH 0x109441e0 // FUNCTION: SHH360 0x82cc30a0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(73, 73, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x10944200 // FUNCTION: SHH360 0x82cc30a8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(74, 80, -1), ) // FUNCTION: SHH 0x10944240 // FUNCTION: SHH360 0x82cc30f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(81, 81, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x10944260 // FUNCTION: SHH360 0x82cc30f8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(82, 84, -1), ) // FUNCTION: SHH 0x109442a0 // FUNCTION: SHH360 0x82cc3140
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(85, 85, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_BloodBoss_Bi_BackhandRArm_Trans, 65, 20, false, 24);) // FUNCTION: SHH 0x109442c0 // FUNCTION: SHH360 0x82cc3148


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(86, 134, -1), ) // FUNCTION: SHH 0x109443b0 // FUNCTION: SHH360 0x82cc31f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(135, 135, 0), int nBroken = 0; for (int i = 0; i < 9; i++) { if (c.BiBodyPartsBroken[i]) nBroken++; } if (nBroken > 2) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_BloodBoss_Bi_OverheadSwing, 0, 60, false, 24); }) // FUNCTION: SHH 0x109443d0 // FUNCTION: SHH360 0x82cc31f8












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(136, -1, -1), ) // FUNCTION: SHH 0x10944510 // FUNCTION: SHH360 0x82cc3340
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_SwingRArm, char_script_BloodBoss) // FUNCTION: SHH 0x10944530 // FUNCTION: SHH360 0x82cc3348
	c.Melee_OfferPerfectDefense("Dodge_L", 46, 64, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_SwingRArm) // FUNCTION: SHH360 0x82cc8c50

short sq_idx_BloodBoss_Bi_BackhandLArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, "BloodBoss_Bi_BackhandLArm", sq_idx_BloodBoss_Bi_BackhandLArm) // FUNCTION: SHH 0x10944570 // FUNCTION: SHH360 0x82cc8ca0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_BackhandLArm) // FUNCTION: SHH 0x109445c0 // FUNCTION: SHH360 0x82cc56f0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_BackhandLeft";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_BackhandLArm) // FUNCTION: SHH 0x10944600 // FUNCTION: SHH360 0x82cc5728
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10944890 // FUNCTION: SHH360 0x82cc3390
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109448b0 // FUNCTION: SHH360 0x82cc3398


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 97, -1), ) // FUNCTION: SHH 0x109448e0 // FUNCTION: SHH360 0x82cc33a8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(98, 98, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true);) // FUNCTION: SHH 0x10944900 // FUNCTION: SHH360 0x82cc33b0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(99, 106, -1), ) // FUNCTION: SHH 0x10944940 // FUNCTION: SHH360 0x82cc33f8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(107, 107, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false);) // FUNCTION: SHH 0x10944960 // FUNCTION: SHH360 0x82cc3400


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(108, 139, -1), ) // FUNCTION: SHH 0x109449a0 // FUNCTION: SHH360 0x82cc3448
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(140, 140, 0), if (c.Target_IsSqCat(_sqcat_reaction, -1) && c.giRandom(0, 1)) { c.bForceTaunt = true; }) // FUNCTION: SHH 0x109449c0 // FUNCTION: SHH360 0x82cc3450




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss, TFrameRangeCondition condition(141, -1, -1), ) // FUNCTION: SHH 0x10944a10 // FUNCTION: SHH360 0x82cc34b8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_BackhandLArm, char_script_BloodBoss) // FUNCTION: SHH 0x10944a30 // FUNCTION: SHH360 0x82cc34c0
	c.Melee_OfferPerfectDefense("Dodge_L", 76, 93, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_BackhandLArm) // FUNCTION: SHH360 0x82cc8d08

short sq_idx_BloodBoss_Bi_BackhandRArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, "BloodBoss_Bi_BackhandRArm", sq_idx_BloodBoss_Bi_BackhandRArm) // FUNCTION: SHH 0x10944a70 // FUNCTION: SHH360 0x82cc8d58

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_BackhandRArm) // FUNCTION: SHH 0x10944ac0 // FUNCTION: SHH360 0x82cc5990
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_BackhandRight";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_BackhandRArm) // FUNCTION: SHH 0x10944b00 // FUNCTION: SHH360 0x82cc59c8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10944d90 // FUNCTION: SHH360 0x82cc3508
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10944db0 // FUNCTION: SHH360 0x82cc3510


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 97, -1), ) // FUNCTION: SHH 0x10944de0 // FUNCTION: SHH360 0x82cc3520
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(98, 98, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x10944e00 // FUNCTION: SHH360 0x82cc3528


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(99, 106, -1), ) // FUNCTION: SHH 0x10944e40 // FUNCTION: SHH360 0x82cc3570
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(107, 107, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x10944e60 // FUNCTION: SHH360 0x82cc3578


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(108, 139, -1), ) // FUNCTION: SHH 0x10944ea0 // FUNCTION: SHH360 0x82cc35c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(140, 140, 0), if (c.Target_IsSqCat(_sqcat_reaction, -1) && c.giRandom(0, 1)) { c.bForceTaunt = true; }) // FUNCTION: SHH 0x10944ec0 // FUNCTION: SHH360 0x82cc35c8




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss, TFrameRangeCondition condition(141, -1, -1), ) // FUNCTION: SHH 0x10944f10 // FUNCTION: SHH360 0x82cc3630
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_BackhandRArm, char_script_BloodBoss) // FUNCTION: SHH 0x10944f30 // FUNCTION: SHH360 0x82cc3638
	c.Melee_OfferPerfectDefense("Dodge_R", 76, 93, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_BackhandRArm) // FUNCTION: SHH360 0x82cc8dc0

short sq_idx_BloodBoss_Bi_BackhandLArm_Trans;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, "BloodBoss_Bi_BackhandLArm_Trans", sq_idx_BloodBoss_Bi_BackhandLArm_Trans) // FUNCTION: SHH 0x10944f70 // FUNCTION: SHH360 0x82cc8e10

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_BackhandLArm_Trans) // FUNCTION: SHH 0x10944fc0 // FUNCTION: SHH360 0x82cc5c30
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_BackhandLeft";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_BackhandLArm_Trans) // FUNCTION: SHH 0x10945000 // FUNCTION: SHH360 0x82cc5c68
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109453d0 // FUNCTION: SHH360 0x82cc3680
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109453f0 // FUNCTION: SHH360 0x82cc3688


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x10945420 // FUNCTION: SHH360 0x82cc3698
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(65, 65, 0), c.Anim_SetSpeed(0.3f, 0);) // FUNCTION: SHH 0x10945440 // FUNCTION: SHH360 0x82cc36a0

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(66, 74, -1), ) // FUNCTION: SHH 0x10945470 // FUNCTION: SHH360 0x82cc36b8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(75, 75, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10945490 // FUNCTION: SHH360 0x82cc36c0

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(76, 97, -1), ) // FUNCTION: SHH 0x109454c0 // FUNCTION: SHH360 0x82cc36d8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(98, 98, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true);) // FUNCTION: SHH 0x109454e0 // FUNCTION: SHH360 0x82cc36e0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(99, 106, -1), ) // FUNCTION: SHH 0x10945520 // FUNCTION: SHH360 0x82cc3728
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(107, 107, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false);) // FUNCTION: SHH 0x10945540 // FUNCTION: SHH360 0x82cc3730


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(108, 139, -1), ) // FUNCTION: SHH 0x10945580 // FUNCTION: SHH360 0x82cc3778
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(140, 140, 0), if (c.Target_IsSqCat(_sqcat_reaction, -1) && c.giRandom(0, 1)) { c.bForceTaunt = true; }) // FUNCTION: SHH 0x109455a0 // FUNCTION: SHH360 0x82cc3780




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(141, -1, -1), ) // FUNCTION: SHH 0x109455f0 // FUNCTION: SHH360 0x82cc37e8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_BackhandLArm_Trans, char_script_BloodBoss) // FUNCTION: SHH 0x10945610 // FUNCTION: SHH360 0x82cc37f0
	c.Melee_OfferPerfectDefense("Dodge_L", 76, 93, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_BackhandLArm_Trans) // FUNCTION: SHH360 0x82cc8e78

short sq_idx_BloodBoss_Bi_BackhandRArm_Trans;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, "BloodBoss_Bi_BackhandRArm_Trans", sq_idx_BloodBoss_Bi_BackhandRArm_Trans) // FUNCTION: SHH 0x10945650 // FUNCTION: SHH360 0x82cc8ec8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_BackhandRArm_Trans) // FUNCTION: SHH 0x109456a0 // FUNCTION: SHH360 0x82cc5ff8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_BackhandRight";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_BackhandRArm_Trans) // FUNCTION: SHH 0x109456e0 // FUNCTION: SHH360 0x82cc6030
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10945ab0 // FUNCTION: SHH360 0x82cc3838
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10945ad0 // FUNCTION: SHH360 0x82cc3840


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x10945b00 // FUNCTION: SHH360 0x82cc3850
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(65, 65, 0), c.Anim_SetSpeed(0.3f, 0);) // FUNCTION: SHH 0x10945b20 // FUNCTION: SHH360 0x82cc3858

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(66, 74, -1), ) // FUNCTION: SHH 0x10945b50 // FUNCTION: SHH360 0x82cc3870
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(75, 75, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10945b70 // FUNCTION: SHH360 0x82cc3878

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(76, 97, -1), ) // FUNCTION: SHH 0x10945ba0 // FUNCTION: SHH360 0x82cc3890
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(98, 98, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x10945bc0 // FUNCTION: SHH360 0x82cc3898


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(99, 106, -1), ) // FUNCTION: SHH 0x10945c00 // FUNCTION: SHH360 0x82cc38e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(107, 107, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x10945c20 // FUNCTION: SHH360 0x82cc38e8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(108, 139, -1), ) // FUNCTION: SHH 0x10945c60 // FUNCTION: SHH360 0x82cc3930
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(140, 140, 0), if (c.Target_IsSqCat(_sqcat_reaction, -1) && c.giRandom(0, 1)) { c.bForceTaunt = true; }) // FUNCTION: SHH 0x10945c80 // FUNCTION: SHH360 0x82cc3938




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss, TFrameRangeCondition condition(141, -1, -1), ) // FUNCTION: SHH 0x10945cd0 // FUNCTION: SHH360 0x82cc39a0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_BackhandRArm_Trans, char_script_BloodBoss) // FUNCTION: SHH 0x10945cf0 // FUNCTION: SHH360 0x82cc39a8
	c.Melee_OfferPerfectDefense("Dodge_R", 76, 93, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_BackhandRArm_Trans) // FUNCTION: SHH360 0x82cc8f30

short sq_idx_BloodBoss_Bi_LungeSwingLArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, "BloodBoss_Bi_LungeSwingLArm", sq_idx_BloodBoss_Bi_LungeSwingLArm) // FUNCTION: SHH 0x10945d30 // FUNCTION: SHH360 0x82cc8f80

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_LungeSwingLArm) // FUNCTION: SHH 0x10945d80 // FUNCTION: SHH360 0x82cc63c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_LungeLeft";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_LungeSwingLArm) // FUNCTION: SHH 0x10945dc0 // FUNCTION: SHH360 0x82cc63f8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10946050 // FUNCTION: SHH360 0x82cc39f0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10946070 // FUNCTION: SHH360 0x82cc39f8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x109460a0 // FUNCTION: SHH360 0x82cc3a08
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true);) // FUNCTION: SHH 0x109460c0 // FUNCTION: SHH360 0x82cc3a10


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(46, 55, -1), ) // FUNCTION: SHH 0x10946100 // FUNCTION: SHH360 0x82cc3a58
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(56, 56, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false);) // FUNCTION: SHH 0x10946120 // FUNCTION: SHH360 0x82cc3a60


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(57, 81, -1), ) // FUNCTION: SHH 0x10946160 // FUNCTION: SHH360 0x82cc3aa8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(82, 82, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_BloodBoss_Bi_BackhandLArm_Trans, 65, 20, false, 24);) // FUNCTION: SHH 0x10946180 // FUNCTION: SHH360 0x82cc3ab0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss, TFrameRangeCondition condition(82, -1, -1), ) // FUNCTION: SHH 0x10946270 // FUNCTION: SHH360 0x82cc3b58
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_LungeSwingLArm, char_script_BloodBoss) // FUNCTION: SHH 0x10946290 // FUNCTION: SHH360 0x82cc3b60
	int iTick = c.Anim_GetTick(0);
	if (iTick < 30)
	{
		float angle = 0.0f;
		c.AI_GetAngleToTarget(angle);
		if (MAbs(angle) < 90.0)
		{
			c.Rotate_FaceTarget(c.stalkTarget, 200.0f, 0, 0.0f);
		}
	}
	else
	{
		c.CancelHoming(0);
	}
	c.Melee_OfferPerfectDefense("Dodge_R_Amn", 18, 40, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_LungeSwingLArm) // FUNCTION: SHH360 0x82cc8fe8

short sq_idx_BloodBoss_Bi_LungeSwingRArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, "BloodBoss_Bi_LungeSwingRArm", sq_idx_BloodBoss_Bi_LungeSwingRArm) // FUNCTION: SHH 0x10946370 // FUNCTION: SHH360 0x82cc9038

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_LungeSwingRArm) // FUNCTION: SHH 0x109463c0 // FUNCTION: SHH360 0x82cc6658
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_LungeRight";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_LungeSwingRArm) // FUNCTION: SHH 0x10946400 // FUNCTION: SHH360 0x82cc6690
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10946730 // FUNCTION: SHH360 0x82cc3c20
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10946750 // FUNCTION: SHH360 0x82cc3c28


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x10946780 // FUNCTION: SHH360 0x82cc3c38
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x109467a0 // FUNCTION: SHH360 0x82cc3c40


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(46, 55, -1), ) // FUNCTION: SHH 0x109467e0 // FUNCTION: SHH360 0x82cc3c88
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(56, 56, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x10946800 // FUNCTION: SHH360 0x82cc3c90


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(57, 81, -1), ) // FUNCTION: SHH 0x10946840 // FUNCTION: SHH360 0x82cc3cd8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(82, 82, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_BloodBoss_Bi_BackhandRArm_Trans, 65, 20, false, 24);) // FUNCTION: SHH 0x10946860 // FUNCTION: SHH360 0x82cc3ce0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(82, 134, -1), ) // FUNCTION: SHH 0x10946950 // FUNCTION: SHH360 0x82cc3d88
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(135, 135, 0), int nBroken = 0; for (int i = 0; i < 9; i++) { if (c.BiBodyPartsBroken[i]) nBroken++; } if (nBroken > 2) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2) && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_BloodBoss_Bi_OverheadSwing, 0, 60, false, 24); }) // FUNCTION: SHH 0x10946970 // FUNCTION: SHH360 0x82cc3d90












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss, TFrameRangeCondition condition(136, -1, -1), ) // FUNCTION: SHH 0x10946ab0 // FUNCTION: SHH360 0x82cc3ed8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_LungeSwingRArm, char_script_BloodBoss) // FUNCTION: SHH 0x10946ad0 // FUNCTION: SHH360 0x82cc3ee0
	int iTick = c.Anim_GetTick(0);
	if (iTick < 30)
	{
		float angle = 0.0f;
		c.AI_GetAngleToTarget(angle);
		if (MAbs(angle) < 90.0)
		{
			c.Rotate_FaceTarget(c.stalkTarget, 200.0f, 0, 0.0f);
		}
	}
	else
	{
		c.CancelHoming(0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L_Amn", 18, 40, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_LungeSwingRArm) // FUNCTION: SHH360 0x82cc90a0

short sq_idx_BloodBoss_Bi_OverheadSwing;
SCRIPT_SEQUENCE(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, "BloodBoss_Bi_OverheadSwing", sq_idx_BloodBoss_Bi_OverheadSwing) // FUNCTION: SHH 0x10946bb0 // FUNCTION: SHH360 0x82cc90f0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Bi_OverheadSwing) // FUNCTION: SHH 0x10946c00 // FUNCTION: SHH360 0x82cc6988
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Biped_OverheadSwing";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Bi_OverheadSwing) // FUNCTION: SHH 0x10946c40 // FUNCTION: SHH360 0x82cc83e8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10946f40 // FUNCTION: SHH360 0x82cc3fa0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), float angle = 0.0f; c.AI_GetAngleToTarget(angle); if (MAbs(angle) < 90.0) { c.Rotate_FaceTarget(c.stalkTarget, 250.0f, 0, 10.0f); }) // FUNCTION: SHH 0x10946f60 // FUNCTION: SHH360 0x82cc3fa8







	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10947000 // FUNCTION: SHH360 0x82cc4028


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(0, 82, -1), ) // FUNCTION: SHH 0x10947030 // FUNCTION: SHH360 0x82cc4038
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(83, 83, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x10947050 // FUNCTION: SHH360 0x82cc4040

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(84, 86, -1), ) // FUNCTION: SHH 0x10947080 // FUNCTION: SHH360 0x82cc4050
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(87, 87, 0), c.FX_ScreenShake(0, 1.0f, 15.0f, 60.0f, 0.4f);) // FUNCTION: SHH 0x109470a0 // FUNCTION: SHH360 0x82cc4058

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(88, 88, 0), c.rOverheadAtkStart = TGO::GetTotalElapsedGameTime(); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, 6.0f, 6.0f); c.FX_CreateDecal("floorScorch", TAttachmentInfo(c.GetMyID(), TIDString("bind_rightHand"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f); c.FX_SpawnTransient(c.fxGroundPound, TIDStringLiteral("IDS_FX_BB_GROUNDPOUND")); c.FX_AttachBone(c.fxGroundPound, TIDStringLiteral("bind_rightHand"), false, 0); c.FX_SetOffset(c.fxGroundPound, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -90.0f, 1); c.FX_SendEvent(c.fxGroundPound, PEM_TRIGGER);) // FUNCTION: SHH 0x109470f0 // Attachment initialization emits different constructor and reset calls. // FUNCTION: SHH360 0x82cc69c0









	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(89, 120, -1), ) // FUNCTION: SHH 0x109473e0 // FUNCTION: SHH360 0x82cc4088
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(121, 121, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightHand);) // FUNCTION: SHH 0x10947400 // FUNCTION: SHH360 0x82cc4090


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss, TFrameRangeCondition condition(122, -1, -1), ) // FUNCTION: SHH 0x10947440 // FUNCTION: SHH360 0x82cc40d8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Bi_OverheadSwing, char_script_BloodBoss) // FUNCTION: SHH 0x10947460 // FUNCTION: SHH360 0x82cc40e0
	int iTick = c.Anim_GetTick(0);
	if (iTick > 89 && iTick < 120)
	{
		float r = TGO::GetTotalElapsedGameTime() - c.rOverheadAtkStart;
		c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightHand);
		float rDesRad = c.Coll_GetCapsuleRadius(c.m_capsule_Dbind_rightHand); // NOTE: The original overwrites this value before using it.
#ifdef _XBOX
		r /= 0.5f;
		rDesRad = r * 18.0f + 6.0f;
#else
		rDesRad = (float)(r / 0.5 * 18.0 + 6.0);
#endif
		c.Coll_CapsuleScale(c.m_capsule_Dbind_rightHand, rDesRad, rDesRad);
	}
	c.Melee_OfferPerfectDefense("DodgeRoll_BLR", 55, 60, 15);


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Bi_OverheadSwing) // FUNCTION: SHH360 0x82cc9158





short sq_idx_BloodBoss_Quad_PushBackAttack;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, "BloodBoss_Quad_PushBackAttack", sq_idx_BloodBoss_Quad_PushBackAttack) // FUNCTION: SHH 0x10947540 // FUNCTION: SHH360 0x82cc91a8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_PushBackAttack) // FUNCTION: SHH 0x10947590 // FUNCTION: SHH360 0x82cc6b38
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_FlipDoubleSwipe";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_PushBackAttack) // FUNCTION: SHH 0x109475d0 // FUNCTION: SHH360 0x82cc6b70
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109477b0 // FUNCTION: SHH360 0x82cc41a0
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.TriggerAppropriateGoto(); c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH360 0x82cc41a8
#else
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStalkTime = TGO::GetTotalElapsedGameTime(); c.TriggerAppropriateGoto(); c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109477d0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10947810 // FUNCTION: SHH360 0x82cc41e8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TFrameRangeCondition condition(36, 36, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true);) // FUNCTION: SHH 0x10947830 // FUNCTION: SHH360 0x82cc41f0

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TFrameRangeCondition condition(37, 44, -1), ) // FUNCTION: SHH 0x10947870 // FUNCTION: SHH360 0x82cc4238
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false);) // FUNCTION: SHH 0x10947890 // FUNCTION: SHH360 0x82cc4240


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x109478d0 // FUNCTION: SHH360 0x82cc4288
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_PushBackAttack, char_script_BloodBoss) // FUNCTION: SHH 0x109478f0 // FUNCTION: SHH360 0x82cc4290
	c.Melee_OfferPerfectDefense("Dodge_B_Bld", 20, 34, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_PushBackAttack) // FUNCTION: SHH360 0x82cc9210

short sq_idx_BloodBoss_Quad_SpinFierceAttack;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, "BloodBoss_Quad_SpinFierceAttack", sq_idx_BloodBoss_Quad_SpinFierceAttack) // FUNCTION: SHH 0x10947930 // FUNCTION: SHH360 0x82cc9260

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_SpinFierceAttack) // FUNCTION: SHH 0x10947980 // FUNCTION: SHH360 0x82cc6d40
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_FlipDoubleSwipe";
	m_speed = 0.65f;

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_SpinFierceAttack) // FUNCTION: SHH 0x109479d0 // FUNCTION: SHH360 0x82cc86b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10947d00 // FUNCTION: SHH360 0x82cc42d8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.AI_CanMoveInDirectionCharRel(TVector(0.0f, 0.0f, -1.0f), 200.0f)) { c.Trans(sq_idx_BloodBoss_Quad_HopB, 0, 0, 0.0f, false); } else { c.TriggerAppropriateGoto(); c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10947d20 // FUNCTION: SHH360 0x82cc6d80











	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10947dc0 // FUNCTION: SHH360 0x82cc42e0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(15, 15, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10947de0 // FUNCTION: SHH360 0x82cc42e8

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(16, 29, -1), ) // FUNCTION: SHH 0x10947e10 // FUNCTION: SHH360 0x82cc4300
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(30, 30, 0), c.Anim_SetSpeed(1.3f, 0);) // FUNCTION: SHH 0x10947e30 // FUNCTION: SHH360 0x82cc4308

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(31, 35, -1), ) // FUNCTION: SHH 0x10947e60 // FUNCTION: SHH360 0x82cc4320
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(36, 36, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x10947e80 // FUNCTION: SHH360 0x82cc4328




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(37, 44, -1), ) // FUNCTION: SHH 0x10947ef0 // FUNCTION: SHH360 0x82cc4390
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x10947f10 // FUNCTION: SHH360 0x82cc4398




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss, TFrameRangeCondition condition(46, -1, -1), ) // FUNCTION: SHH 0x10947f80 // FUNCTION: SHH360 0x82cc4400
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_SpinFierceAttack, char_script_BloodBoss) // FUNCTION: SHH 0x10947fa0 // FUNCTION: SHH360 0x82cc4408
	c.Melee_OfferPerfectDefense("Dodge_B_Bld", 15, 34, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_SpinFierceAttack) // FUNCTION: SHH360 0x82cc92c8

short sq_idx_BloodBoss_Quad_DriveByRunUp;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_DriveByRunUp, char_script_BloodBoss, "BloodBoss_Quad_DriveByRunUp", sq_idx_BloodBoss_Quad_DriveByRunUp) // FUNCTION: SHH 0x10947fe0 // FUNCTION: SHH360 0x82cc9318

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_DriveByRunUp) // FUNCTION: SHH 0x10948030 // FUNCTION: SHH360 0x82cc6e28
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_Run";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_DriveByRunUp) // FUNCTION: SHH 0x10948080 // FUNCTION: SHH360 0x82cc6e68



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_DriveByRunUp, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10948100 // FUNCTION: SHH360 0x82cc4450
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_DriveByRunUp, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10948120 // FUNCTION: SHH360 0x82cc4458
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_DriveByRunUp, char_script_BloodBoss) // FUNCTION: SHH 0x10948140 // FUNCTION: SHH360 0x82cc4460
	if (c.Target_DistanceWithin(75.0f, -1))
	{
		c.TriggerAppropriateGoto();
		c.BlendFromCommittedState(-1, -1);
	}
	else
	{
		TVector vFacing;
		c.AI_GetFacingToTarget(vFacing);
		c.Rotate_TowardsFacing(vFacing, 800.0f, false, false);
		c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_BloodBoss_Quad_HopFAttack_In, 0, 10, false, 24);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_DriveByRunUp) // FUNCTION: SHH360 0x82cc9380

short sq_idx_BloodBoss_Quad_HopFAttack_In;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss, "BloodBoss_Quad_HopFAttack_In", sq_idx_BloodBoss_Quad_HopFAttack_In) // FUNCTION: SHH 0x10948200 // FUNCTION: SHH360 0x82cc93d0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_HopFAttack_In) // FUNCTION: SHH 0x10948250 // FUNCTION: SHH360 0x82cc6f10
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);


	m_animName = "BB_Quad_HopF_In";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_HopFAttack_In) // FUNCTION: SHH 0x10948290 // FUNCTION: SHH360 0x82cc6f48
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10948370 // FUNCTION: SHH360 0x82cc4538
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 1.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10948390 // FUNCTION: SHH360 0x82cc4540


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x109483d0 // FUNCTION: SHH360 0x82cc4568


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Trans(sq_idx_BloodBoss_Quad_HopFAttack_Mid, 0, 0, 0.0f, false);) // FUNCTION: SHH 0x109483f0 // FUNCTION: SHH360 0x82cc4578












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10948430 // FUNCTION: SHH360 0x82cc45a0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_HopFAttack_In, char_script_BloodBoss) // FUNCTION: SHH 0x10948450 // FUNCTION: SHH360 0x82cc45a8



















SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_HopFAttack_In) // FUNCTION: SHH360 0x82cc9438
short sq_idx_BloodBoss_Quad_HopFAttack_Mid;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss, "BloodBoss_Quad_HopFAttack_Mid", sq_idx_BloodBoss_Quad_HopFAttack_Mid) // FUNCTION: SHH 0x10948480 // FUNCTION: SHH360 0x82cc9488

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_HopFAttack_Mid) // FUNCTION: SHH 0x109484d0 // FUNCTION: SHH360 0x82cc7038
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);
	m_animName = "BB_Quad_HopF_Mid";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_HopFAttack_Mid) // FUNCTION: SHH 0x10948510 // FUNCTION: SHH360 0x82cc89a8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10948610 // FUNCTION: SHH360 0x82cc45b0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iQuadHopAttack = c.giRandom(0, 1); float dir; c.iQuadHopAttack ? dir = -90.0f : dir = 90.0f; c.SetStickToGround(false); c.Phys_ScaleMyGravity(0.0f); c.Swarm_StartFlyingToCharacter(c.GetPlayerID(), TVector(dir, 0.0f, 75.0f), 700.0f); c.Swarm_SetStartOffset(0.0f, 0.0f, 0.0f, 0.0f); c.Swarm_SetStartTangentOffset(0.0f, 125.0f, 0.0f, 0.0f); c.Swarm_SetEndTangentOffset(0.0f, 50.0f, 0.0f, 0.0f); c.Immunity(99, 1.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10948630 // FUNCTION: SHH360 0x82cc7070













	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x109487a0 // FUNCTION: SHH360 0x82cc45b8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x109487c0 // FUNCTION: SHH360 0x82cc45c8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss, TFrameRangeCondition condition(13, -1, 100), ) // FUNCTION: SHH 0x109487e0 // FUNCTION: SHH360 0x82cc45d0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_HopFAttack_Mid, char_script_BloodBoss) // FUNCTION: SHH 0x10948800 // FUNCTION: SHH360 0x82cc45d8
	if (c.Swarm_HowMuchFlightIsComplete() > 0.97f || c.Swarm_MidairCollision())
	{
		c.Trans(sq_idx_BloodBoss_Quad_HopFAttack_Out, 0, 0, 0.0f, false);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_HopFAttack_Mid) // FUNCTION: SHH360 0x82cc94f0
short sq_idx_BloodBoss_Quad_HopFAttack_Out;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss, "BloodBoss_Quad_HopFAttack_Out", sq_idx_BloodBoss_Quad_HopFAttack_Out) // FUNCTION: SHH 0x10948870 // FUNCTION: SHH360 0x82cc9540

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_HopFAttack_Out) // FUNCTION: SHH 0x109488c0 // FUNCTION: SHH360 0x82cc71b0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_HopF_Out";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_HopFAttack_Out) // FUNCTION: SHH 0x109488f0 // FUNCTION: SHH360 0x82cc71d8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109489d0 // FUNCTION: SHH360 0x82cc4658
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Swarm_StopFlying(); c.SetStickToGround(true); c.Phys_ScaleMyGravity(1.0f); c.Immunity(99, 1.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x109489f0 // FUNCTION: SHH360 0x82cc4660





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.rStartStalkTime = TGO::GetTotalElapsedGameTime();) // FUNCTION: SHH 0x10948a50 // FUNCTION: SHH360 0x82cc46e0




	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_BloodBoss_Quad_SpinFierceAttack, 0, 10, false, 24); c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10948a80 // FUNCTION: SHH360 0x82cc4720





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10948ad0 // FUNCTION: SHH360 0x82cc47a0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_HopFAttack_Out, char_script_BloodBoss) // FUNCTION: SHH 0x10948af0 // FUNCTION: SHH360 0x82cc47a8
	TVector vFacing;
	c.AI_GetFacingToTarget(vFacing);
	c.Rotate_TowardsFacing(vFacing, 800.0f, false, false);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_HopFAttack_Out) // FUNCTION: SHH360 0x82cc95a8

short sq_idx_BloodBoss_Quad_SwipeLArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, "BloodBoss_Quad_SwipeLArm", sq_idx_BloodBoss_Quad_SwipeLArm) // FUNCTION: SHH 0x10948b50 // FUNCTION: SHH360 0x82cc95f8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_SwipeLArm) // FUNCTION: SHH 0x10948ba0 // FUNCTION: SHH360 0x82cc72c8
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_SwipeL";
	m_speed = 0.7f;

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_SwipeLArm) // FUNCTION: SHH 0x10948bf0 // FUNCTION: SHH360 0x82cc7308
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10948dd0 // FUNCTION: SHH360 0x82cc4800
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10948df0 // FUNCTION: SHH360 0x82cc4808
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 33, -1), ) // FUNCTION: SHH 0x10948e20 // FUNCTION: SHH360 0x82cc4848
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true);) // FUNCTION: SHH 0x10948e40 // FUNCTION: SHH360 0x82cc4850


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TFrameRangeCondition condition(35, 41, -1), ) // FUNCTION: SHH 0x10948e80 // FUNCTION: SHH360 0x82cc4898
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false);) // FUNCTION: SHH 0x10948ea0 // FUNCTION: SHH360 0x82cc48a0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss, TFrameRangeCondition condition(43, -1, -1), ) // FUNCTION: SHH 0x10948ee0 // FUNCTION: SHH360 0x82cc48e8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_SwipeLArm, char_script_BloodBoss) // FUNCTION: SHH 0x10948f00 // FUNCTION: SHH360 0x82cc48f0
	c.Melee_OfferPerfectDefense("Dodge_R_Bld", 18, 31, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_SwipeLArm) // FUNCTION: SHH360 0x82cc9660

short sq_idx_BloodBoss_Quad_SwipeRArm;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, "BloodBoss_Quad_SwipeRArm", sq_idx_BloodBoss_Quad_SwipeRArm) // FUNCTION: SHH 0x10948f40 // FUNCTION: SHH360 0x82cc96b0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_SwipeRArm) // FUNCTION: SHH 0x10948f90 // FUNCTION: SHH360 0x82cc74d8
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_SwipeR";
	m_speed = 0.7f;

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_SwipeRArm) // FUNCTION: SHH 0x10948fe0 // FUNCTION: SHH360 0x82cc7518
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x109491c0 // FUNCTION: SHH360 0x82cc4938
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109491e0 // FUNCTION: SHH360 0x82cc4940
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TFrameRangeCondition condition(0, 33, -1), ) // FUNCTION: SHH 0x10949210 // FUNCTION: SHH360 0x82cc4980
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, true);) // FUNCTION: SHH 0x10949230 // FUNCTION: SHH360 0x82cc4988


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TFrameRangeCondition condition(35, 41, -1), ) // FUNCTION: SHH 0x10949270 // FUNCTION: SHH360 0x82cc49d0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightHand, false);) // FUNCTION: SHH 0x10949290 // FUNCTION: SHH360 0x82cc49d8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss, TFrameRangeCondition condition(43, -1, -1), ) // FUNCTION: SHH 0x109492d0 // FUNCTION: SHH360 0x82cc4a20
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_SwipeRArm, char_script_BloodBoss) // FUNCTION: SHH 0x109492f0 // FUNCTION: SHH360 0x82cc4a28
	c.Melee_OfferPerfectDefense("Dodge_L_Bld", 18, 31, 1);

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_SwipeRArm) // FUNCTION: SHH360 0x82cc9718

short sq_idx_BloodBoss_Quad_DriveByR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_DriveByR, char_script_BloodBoss, "BloodBoss_Quad_DriveByR", sq_idx_BloodBoss_Quad_DriveByR) // FUNCTION: SHH 0x10949330 // FUNCTION: SHH360 0x82cc9768

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_DriveByR) // FUNCTION: SHH 0x10949380 // FUNCTION: SHH360 0x82cc76e8
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_DriveByRight";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_DriveByR) // FUNCTION: SHH 0x109493c0 // FUNCTION: SHH360 0x82cc7720
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_DriveByR, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10949460 // FUNCTION: SHH360 0x82cc4a70
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_DriveByR, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10949480 // FUNCTION: SHH360 0x82cc4a78
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_DriveByR, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109494b0 // FUNCTION: SHH360 0x82cc4ab8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_DriveByR, char_script_BloodBoss) // FUNCTION: SHH 0x109494d0 // FUNCTION: SHH360 0x82cc4ac0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_DriveByR) // FUNCTION: SHH360 0x82cc97d0

short sq_idx_BloodBoss_Quad_ChargeIn;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, "BloodBoss_Quad_ChargeIn", sq_idx_BloodBoss_Quad_ChargeIn) // FUNCTION: SHH 0x10949500 // FUNCTION: SHH360 0x82cc9820

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_ChargeIn) // FUNCTION: SHH 0x10949550 // FUNCTION: SHH360 0x82cc77e0
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "BB_Quad_Charge";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_ChargeIn) // FUNCTION: SHH 0x10949590 // FUNCTION: SHH360 0x82cc7818
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10949770 // FUNCTION: SHH360 0x82cc4ac8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();
		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10949790 // FUNCTION: SHH360 0x82cc4ad0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TFrameRangeCondition condition(0, 103, -1), ) // FUNCTION: SHH 0x109497c0 // FUNCTION: SHH360 0x82cc4b10
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TFrameRangeCondition condition(104, 104, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true); c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x109497e0 // FUNCTION: SHH360 0x82cc4b18



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TFrameRangeCondition condition(105, 121, -1), ) // FUNCTION: SHH 0x10949840 // FUNCTION: SHH360 0x82cc4b78
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TFrameRangeCondition condition(122, 122, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false); c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10949860 // FUNCTION: SHH360 0x82cc4b80



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss, TFrameRangeCondition condition(123, -1, -1), ) // FUNCTION: SHH 0x109498b0 // FUNCTION: SHH360 0x82cc4be0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_ChargeIn, char_script_BloodBoss) // FUNCTION: SHH 0x109498d0 // FUNCTION: SHH360 0x82cc4be8
	if (c.GetSequenceTick(0) < 85)
	{
		TVector vFacing;
		c.AI_GetFacingToTarget(vFacing);
		c.Rotate_TowardsFacing(vFacing, 2000.0f, false, false);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_ChargeIn) // FUNCTION: SHH360 0x82cc9888

short sq_idx_BloodBoss_Quad_ChargeLoop;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_ChargeLoop, char_script_BloodBoss, "BloodBoss_Quad_ChargeLoop", sq_idx_BloodBoss_Quad_ChargeLoop) // FUNCTION: SHH 0x10949950 // FUNCTION: SHH360 0x82cc98d8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_ChargeLoop) // FUNCTION: SHH 0x109499a0 // FUNCTION: SHH360 0x82cc79e8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "BB_Quad_Charge_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_ChargeLoop) // FUNCTION: SHH 0x109499d0 // FUNCTION: SHH360 0x82cc7a10
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeLoop, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10949a70 // FUNCTION: SHH360 0x82cc4c58
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeLoop, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_BloodBoss_Quad_ChargeOut, 0, 10, false);) // FUNCTION: SHH 0x10949a90 // FUNCTION: SHH360 0x82cc4c60


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeLoop, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10949ac0 // FUNCTION: SHH360 0x82cc4c80
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_ChargeLoop, char_script_BloodBoss) // FUNCTION: SHH 0x10949ae0 // FUNCTION: SHH360 0x82cc4c88


SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_ChargeLoop) // FUNCTION: SHH360 0x82cc9940

short sq_idx_BloodBoss_Quad_ChargeOut;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_ChargeOut, char_script_BloodBoss, "BloodBoss_Quad_ChargeOut", sq_idx_BloodBoss_Quad_ChargeOut) // FUNCTION: SHH 0x10949b10 // FUNCTION: SHH360 0x82cc9990

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_ChargeOut) // FUNCTION: SHH 0x10949b60 // FUNCTION: SHH360 0x82cc7ad0
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "BB_Quad_Charge_Out";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_ChargeOut) // FUNCTION: SHH 0x10949b90 // FUNCTION: SHH360 0x82cc7af0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeOut, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x10949c30 // FUNCTION: SHH360 0x82cc4c90
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeOut, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10949c50 // FUNCTION: SHH360 0x82cc4c98
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ChargeOut, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10949c80 // FUNCTION: SHH360 0x82cc4cd8
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_ChargeOut, char_script_BloodBoss) // FUNCTION: SHH 0x10949ca0 // FUNCTION: SHH360 0x82cc4ce0

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_ChargeOut) // FUNCTION: SHH360 0x82cc99f8







short sq_idx_BloodBoss_Quad_IMS_WallCharge;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, "BloodBoss_Quad_IMS_WallCharge", sq_idx_BloodBoss_Quad_IMS_WallCharge) // FUNCTION: SHH 0x10949cd0 // FUNCTION: SHH360 0x82cc9a48

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_IMS_WallCharge) // FUNCTION: SHH 0x10949d20 // FUNCTION: SHH360 0x82cc7bb0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_WallCharge";
	m_speed = 0.9f;

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_IMS_WallCharge) // FUNCTION: SHH 0x10949d60 // FUNCTION: SHH360 0x82cc7be8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094a0d0 // FUNCTION: SHH360 0x82cc4ce8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1094a0f0 // FUNCTION: SHH360 0x82cc4cf0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.IMS_ClearIMS();) // FUNCTION: SHH 0x1094a110 // FUNCTION: SHH360 0x82cc4d00


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1094a130 // FUNCTION: SHH360 0x82cc4d08
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x1094a160 // FUNCTION: SHH360 0x82cc4d48
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(40, 40, 0), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x1094a180 // FUNCTION: SHH360 0x82cc4d50

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(41, 79, -1), ) // FUNCTION: SHH 0x1094a1b0 // FUNCTION: SHH360 0x82cc4d68
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(80, 80, 0), c.Anim_SetSpeed(0.9f, 0);) // FUNCTION: SHH 0x1094a1d0 // FUNCTION: SHH360 0x82cc4d70

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(81, 93, -1), ) // FUNCTION: SHH 0x1094a200 // FUNCTION: SHH360 0x82cc4d88
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(94, 94, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, true);) // FUNCTION: SHH 0x1094a220 // FUNCTION: SHH360 0x82cc4d90


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(95, 103, -1), ) // FUNCTION: SHH 0x1094a260 // FUNCTION: SHH360 0x82cc4dd8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(104, 104, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightForearm, false);) // FUNCTION: SHH 0x1094a280 // FUNCTION: SHH360 0x82cc4de0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss, TFrameRangeCondition condition(105, -1, -1), ) // FUNCTION: SHH 0x1094a2c0 // FUNCTION: SHH360 0x82cc4e28
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_IMS_WallCharge, char_script_BloodBoss) // FUNCTION: SHH 0x1094a2e0 // FUNCTION: SHH360 0x82cc4e30

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_IMS_WallCharge) // FUNCTION: SHH360 0x82cc9ab0
short sq_idx_BloodBoss_Quad_IMS_WallCharge_In;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss, "BloodBoss_Quad_IMS_WallCharge_In", sq_idx_BloodBoss_Quad_IMS_WallCharge_In) // FUNCTION: SHH 0x1094a310 // FUNCTION: SHH360 0x82cc9b00

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_IMS_WallCharge_In) // FUNCTION: SHH 0x1094a360 // FUNCTION: SHH360 0x82cc7f10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_WallCharge";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_IMS_WallCharge_In) // FUNCTION: SHH 0x1094a390 // FUNCTION: SHH360 0x82cc7f38
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094a470 // FUNCTION: SHH360 0x82cc4e38
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x1094a490 // FUNCTION: SHH360 0x82cc4e40


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AHO_StopAlignment();) // FUNCTION: SHH 0x1094a4b0 // FUNCTION: SHH360 0x82cc4e50


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Trans(sq_idx_BloodBoss_Quad_IMS_WallCharge_Loop, 0, 0, 0.0f, false);) // FUNCTION: SHH 0x1094a4d0 // FUNCTION: SHH360 0x82cc4e58


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss, TFrameRangeCondition condition(0, 90, -1), ) // FUNCTION: SHH 0x1094a510 // FUNCTION: SHH360 0x82cc4e80
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_IMS_WallCharge_In, char_script_BloodBoss) // FUNCTION: SHH 0x1094a530 // FUNCTION: SHH360 0x82cc4e88

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_IMS_WallCharge_In) // FUNCTION: SHH360 0x82cc9b68
short sq_idx_BloodBoss_Quad_IMS_WallCharge_Loop;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_IMS_WallCharge_Loop, char_script_BloodBoss, "BloodBoss_Quad_IMS_WallCharge_Loop", sq_idx_BloodBoss_Quad_IMS_WallCharge_Loop) // FUNCTION: SHH 0x1094a560 // FUNCTION: SHH360 0x82cc9bb8

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_IMS_WallCharge_Loop) // FUNCTION: SHH 0x1094a5b0 // FUNCTION: SHH360 0x82cc8030
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_WallCharge_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_IMS_WallCharge_Loop) // FUNCTION: SHH 0x1094a5f0 // FUNCTION: SHH360 0x82cc8ab8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Loop, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094a6b0 // FUNCTION: SHH360 0x82cc4e90
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Loop, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetStickToGround(false); c.Phys_ScaleMyGravity(0.0f); c.Swarm_StartFlyingToCharacter(c.GetPlayerID(), TVector(0.0f, 10.0f, 0.0f), 550.0f); c.Swarm_SetStartOffset(0.0f, 40.0f, 0.0f, 0.0f); c.Swarm_SetStartTangentOffset(0.0f, 100.0f, 0.0f, 0.0f); c.Swarm_SetEndTangentOffset(0.0f, 40.0f, 0.0f, 0.0f); c.SwitchState(1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArm, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArm, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftArm, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightArm, 2.0f, 1.0f); c.CombatBound_SetEnabled(false);) // FUNCTION: SHH 0x1094a6d0 // FUNCTION: SHH360 0x82cc8068


















	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Loop, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Swarm_StopFlying(); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftArm, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightArm, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftArm); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightArm); c.CombatBound_SetEnabled(true);) // FUNCTION: SHH 0x1094a860 // FUNCTION: SHH360 0x82cc4e98












	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Loop, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, 250), ) // FUNCTION: SHH 0x1094a8e0 // FUNCTION: SHH360 0x82cc4f10
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_IMS_WallCharge_Loop, char_script_BloodBoss) // FUNCTION: SHH 0x1094a900 // FUNCTION: SHH360 0x82cc4f18
	if (c.Swarm_HowMuchFlightIsComplete() > 0.95f)
	{
		c.Trans(sq_idx_BloodBoss_Quad_IMS_WallCharge_Out, 0, 0, 0.0f, false);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_IMS_WallCharge_Loop) // FUNCTION: SHH360 0x82cc9c20
short sq_idx_BloodBoss_Quad_IMS_WallCharge_Out;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_IMS_WallCharge_Out, char_script_BloodBoss, "BloodBoss_Quad_IMS_WallCharge_Out", sq_idx_BloodBoss_Quad_IMS_WallCharge_Out) // FUNCTION: SHH 0x1094a960 // FUNCTION: SHH360 0x82cc9c70

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_IMS_WallCharge_Out) // FUNCTION: SHH 0x1094a9b0 // FUNCTION: SHH360 0x82cc81d8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_Quad_WallCharge_Out";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_IMS_WallCharge_Out) // FUNCTION: SHH 0x1094a9e0 // FUNCTION: SHH360 0x82cc81f8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Out, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094aaa0 // FUNCTION: SHH360 0x82cc4f80



	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Out, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x1094aac0 // FUNCTION: SHH360 0x82cc4f88
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Out, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.TriggerAppropriateGoto();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1094aae0 // FUNCTION: SHH360 0x82cc4f90
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallCharge_Out, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1094ab10 // FUNCTION: SHH360 0x82cc4fd0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_IMS_WallCharge_Out, char_script_BloodBoss) // FUNCTION: SHH 0x1094ab30 // FUNCTION: SHH360 0x82cc4fd8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_IMS_WallCharge_Out) // FUNCTION: SHH360 0x82cc9cd8

short sq_idx_BloodBoss_Quad_IMS_WallClimbUp;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss, "BloodBoss_Quad_IMS_WallClimbUp", sq_idx_BloodBoss_Quad_IMS_WallClimbUp) // FUNCTION: SHH 0x1094ab60 // FUNCTION: SHH360 0x82cc9d28

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_IMS_WallClimbUp) // FUNCTION: SHH 0x1094abb0 // FUNCTION: SHH360 0x82cc82d0
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "BB_IMS_WallClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_IMS_WallClimbUp) // FUNCTION: SHH 0x1094abe0 // FUNCTION: SHH360 0x82cc82f8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss, TDummyCondition condition, ) // FUNCTION: SHH 0x1094acc0 // FUNCTION: SHH360 0x82cc4fe0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.IMS_SetInterruptionMode(1);

		c.Immunity(99, 1.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1094ace0 // FUNCTION: SHH360 0x82cc4fe8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.IMS_Interrupt();

		c.ClearImmunity(0);) // FUNCTION: SHH 0x1094ad20 // FUNCTION: SHH360 0x82cc5048
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.SetQuadOnCeiling(true);
		c.Phys_RestoreCollisions();

		c.Blend(sq_idx_BloodBoss_Quad_CeilingTaunt, 0, 10, false);) // FUNCTION: SHH 0x1094ad50 // FUNCTION: SHH360 0x82cc5088
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1094ad90 // FUNCTION: SHH360 0x82cc50e0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_IMS_WallClimbUp, char_script_BloodBoss) // FUNCTION: SHH 0x1094adb0 // FUNCTION: SHH360 0x82cc50e8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_IMS_WallClimbUp) // FUNCTION: SHH360 0x82cc9d90
// FUNCTION: SHH360 0x82cc2e78 ??0TXYZ@@QAA@MMM@Z

// FUNCTION: SHH360 0x831ae228 static ??__Eseq_BloodBoss_Bi_SwingLArm_inst@seq_BloodBoss_Bi_SwingLArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae2a0 static ??__Eseq_BloodBoss_Bi_SwingRArm_inst@seq_BloodBoss_Bi_SwingRArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae318 static ??__Eseq_BloodBoss_Bi_BackhandLArm_inst@seq_BloodBoss_Bi_BackhandLArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae390 static ??__Eseq_BloodBoss_Bi_BackhandRArm_inst@seq_BloodBoss_Bi_BackhandRArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae408 static ??__Eseq_BloodBoss_Bi_BackhandLArm_Trans_inst@seq_BloodBoss_Bi_BackhandLArm_Trans_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae480 static ??__Eseq_BloodBoss_Bi_BackhandRArm_Trans_inst@seq_BloodBoss_Bi_BackhandRArm_Trans_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae4f8 static ??__Eseq_BloodBoss_Bi_LungeSwingLArm_inst@seq_BloodBoss_Bi_LungeSwingLArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae570 static ??__Eseq_BloodBoss_Bi_LungeSwingRArm_inst@seq_BloodBoss_Bi_LungeSwingRArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae5e8 static ??__Eseq_BloodBoss_Bi_OverheadSwing_inst@seq_BloodBoss_Bi_OverheadSwing_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae660 static ??__Eseq_BloodBoss_Quad_PushBackAttack_inst@seq_BloodBoss_Quad_PushBackAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae6d8 static ??__Eseq_BloodBoss_Quad_SpinFierceAttack_inst@seq_BloodBoss_Quad_SpinFierceAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae750 static ??__Eseq_BloodBoss_Quad_DriveByRunUp_inst@seq_BloodBoss_Quad_DriveByRunUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae7c8 static ??__Eseq_BloodBoss_Quad_HopFAttack_In_inst@seq_BloodBoss_Quad_HopFAttack_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae840 static ??__Eseq_BloodBoss_Quad_HopFAttack_Mid_inst@seq_BloodBoss_Quad_HopFAttack_Mid_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae8b8 static ??__Eseq_BloodBoss_Quad_HopFAttack_Out_inst@seq_BloodBoss_Quad_HopFAttack_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae930 static ??__Eseq_BloodBoss_Quad_SwipeLArm_inst@seq_BloodBoss_Quad_SwipeLArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ae9a8 static ??__Eseq_BloodBoss_Quad_SwipeRArm_inst@seq_BloodBoss_Quad_SwipeRArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aea20 static ??__Eseq_BloodBoss_Quad_DriveByR_inst@seq_BloodBoss_Quad_DriveByR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aea98 static ??__Eseq_BloodBoss_Quad_ChargeIn_inst@seq_BloodBoss_Quad_ChargeIn_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aeb10 static ??__Eseq_BloodBoss_Quad_ChargeLoop_inst@seq_BloodBoss_Quad_ChargeLoop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aeb88 static ??__Eseq_BloodBoss_Quad_ChargeOut_inst@seq_BloodBoss_Quad_ChargeOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aec00 static ??__Eseq_BloodBoss_Quad_IMS_WallCharge_inst@seq_BloodBoss_Quad_IMS_WallCharge_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aec78 static ??__Eseq_BloodBoss_Quad_IMS_WallCharge_In_inst@seq_BloodBoss_Quad_IMS_WallCharge_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aecf0 static ??__Eseq_BloodBoss_Quad_IMS_WallCharge_Loop_inst@seq_BloodBoss_Quad_IMS_WallCharge_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aed68 static ??__Eseq_BloodBoss_Quad_IMS_WallCharge_Out_inst@seq_BloodBoss_Quad_IMS_WallCharge_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aede0 static ??__Eseq_BloodBoss_Quad_IMS_WallClimbUp_inst@seq_BloodBoss_Quad_IMS_WallClimbUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec410 static ??__Fseq_BloodBoss_Bi_SwingLArm_inst@seq_BloodBoss_Bi_SwingLArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec468 static ??__Fseq_BloodBoss_Bi_SwingRArm_inst@seq_BloodBoss_Bi_SwingRArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec4c0 static ??__Fseq_BloodBoss_Bi_BackhandLArm_inst@seq_BloodBoss_Bi_BackhandLArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec518 static ??__Fseq_BloodBoss_Bi_BackhandRArm_inst@seq_BloodBoss_Bi_BackhandRArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec570 static ??__Fseq_BloodBoss_Bi_BackhandLArm_Trans_inst@seq_BloodBoss_Bi_BackhandLArm_Trans_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec5c8 static ??__Fseq_BloodBoss_Bi_BackhandRArm_Trans_inst@seq_BloodBoss_Bi_BackhandRArm_Trans_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec620 static ??__Fseq_BloodBoss_Bi_LungeSwingLArm_inst@seq_BloodBoss_Bi_LungeSwingLArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec678 static ??__Fseq_BloodBoss_Bi_LungeSwingRArm_inst@seq_BloodBoss_Bi_LungeSwingRArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec6d0 static ??__Fseq_BloodBoss_Bi_OverheadSwing_inst@seq_BloodBoss_Bi_OverheadSwing_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec728 static ??__Fseq_BloodBoss_Quad_PushBackAttack_inst@seq_BloodBoss_Quad_PushBackAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec780 static ??__Fseq_BloodBoss_Quad_SpinFierceAttack_inst@seq_BloodBoss_Quad_SpinFierceAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec7d8 static ??__Fseq_BloodBoss_Quad_DriveByRunUp_inst@seq_BloodBoss_Quad_DriveByRunUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec830 static ??__Fseq_BloodBoss_Quad_HopFAttack_In_inst@seq_BloodBoss_Quad_HopFAttack_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec888 static ??__Fseq_BloodBoss_Quad_HopFAttack_Mid_inst@seq_BloodBoss_Quad_HopFAttack_Mid_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec8e0 static ??__Fseq_BloodBoss_Quad_HopFAttack_Out_inst@seq_BloodBoss_Quad_HopFAttack_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec938 static ??__Fseq_BloodBoss_Quad_SwipeLArm_inst@seq_BloodBoss_Quad_SwipeLArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec990 static ??__Fseq_BloodBoss_Quad_SwipeRArm_inst@seq_BloodBoss_Quad_SwipeRArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ec9e8 static ??__Fseq_BloodBoss_Quad_DriveByR_inst@seq_BloodBoss_Quad_DriveByR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eca40 static ??__Fseq_BloodBoss_Quad_ChargeIn_inst@seq_BloodBoss_Quad_ChargeIn_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eca98 static ??__Fseq_BloodBoss_Quad_ChargeLoop_inst@seq_BloodBoss_Quad_ChargeLoop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ecaf0 static ??__Fseq_BloodBoss_Quad_ChargeOut_inst@seq_BloodBoss_Quad_ChargeOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ecb48 static ??__Fseq_BloodBoss_Quad_IMS_WallCharge_inst@seq_BloodBoss_Quad_IMS_WallCharge_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ecba0 static ??__Fseq_BloodBoss_Quad_IMS_WallCharge_In_inst@seq_BloodBoss_Quad_IMS_WallCharge_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ecbf8 static ??__Fseq_BloodBoss_Quad_IMS_WallCharge_Loop_inst@seq_BloodBoss_Quad_IMS_WallCharge_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ecc50 static ??__Fseq_BloodBoss_Quad_IMS_WallCharge_Out_inst@seq_BloodBoss_Quad_IMS_WallCharge_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ecca8 static ??__Fseq_BloodBoss_Quad_IMS_WallClimbUp_inst@seq_BloodBoss_Quad_IMS_WallClimbUp_namespace@@YAXXZ
