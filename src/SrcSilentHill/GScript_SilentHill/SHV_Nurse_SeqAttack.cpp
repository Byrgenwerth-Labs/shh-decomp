// SHV_Nurse_SeqAttack.cpp
#include "SHV_NurseCharacter.h"
#include "AutoGenCharSeq.h"
#include "SHV_SequenceCategories.h"


short sq_idx_Nurse_SliceLeft;
SCRIPT_SEQUENCE(seq_Nurse_SliceLeft, char_script_Nurse, "Nurse_SliceLeft", sq_idx_Nurse_SliceLeft) // FUNCTION: SHH 0x10a21890 // FUNCTION: SHH360 0x82d6ad50

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceLeft) // FUNCTION: SHH 0x10a218e0 // FUNCTION: SHH360 0x82d66cd8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_slashl";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceLeft) // FUNCTION: SHH 0x10a21930 // FUNCTION: SHH360 0x82d66d20
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a21be0 // FUNCTION: SHH360 0x82d64160
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a21c00 // FUNCTION: SHH360 0x82d64168



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_SliceLeft_Trans, 0, 0, false);) // FUNCTION: SHH 0x10a21c30 // FUNCTION: SHH360 0x82d64178


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10a21c60 // FUNCTION: SHH360 0x82d64198
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(46, 46, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a21c80 // FUNCTION: SHH360 0x82d641a0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(47, 50, -1), ) // FUNCTION: SHH 0x10a21cb0 // FUNCTION: SHH360 0x82d641b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(51, 51, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a21cd0 // FUNCTION: SHH360 0x82d641b8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(52, 59, -1), ) // FUNCTION: SHH 0x10a21d00 // FUNCTION: SHH360 0x82d641c8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(60, 60, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRight, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRight_Step, 0, 10, false, 24); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); }) // FUNCTION: SHH 0x10a21d20 // FUNCTION: SHH360 0x82d641d0








	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft, char_script_Nurse, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10a21e30 // FUNCTION: SHH360 0x82d64340
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceLeft, char_script_Nurse) // FUNCTION: SHH 0x10a21e50 // FUNCTION: SHH360 0x82d64348
	c.Melee_OfferPerfectDefense("Dodge_L", 24, 36, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceLeft) // FUNCTION: SHH360 0x82d6a010



short sq_idx_Nurse_SliceLeft_Trans;
SCRIPT_SEQUENCE(seq_Nurse_SliceLeft_Trans, char_script_Nurse, "Nurse_SliceLeft_Trans", sq_idx_Nurse_SliceLeft_Trans) // FUNCTION: SHH 0x10a21e90 // FUNCTION: SHH360 0x82d6a060

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceLeft_Trans) // FUNCTION: SHH 0x10a21ee0 // FUNCTION: SHH360 0x82d66fa0
	m_defaultCategory.Set(_sqcat_fullycommitted);



	m_animName = "nrs_slashl_idle_trans";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceLeft_Trans) // FUNCTION: SHH 0x10a21f20 // FUNCTION: SHH360 0x82d66fc8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Trans, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a21fc0 // FUNCTION: SHH360 0x82d64390
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Trans, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a21fe0 // FUNCTION: SHH360 0x82d64398


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Trans, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a22010 // FUNCTION: SHH360 0x82d643a8
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceLeft_Trans, char_script_Nurse) // FUNCTION: SHH 0x10a22030 // FUNCTION: SHH360 0x82d643b0

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceLeft_Trans) // FUNCTION: SHH360 0x82d6a0c8


short sq_idx_Nurse_SliceLeft_Step;
SCRIPT_SEQUENCE(seq_Nurse_SliceLeft_Step, char_script_Nurse, "Nurse_SliceLeft_Step", sq_idx_Nurse_SliceLeft_Step) // FUNCTION: SHH 0x10a22060 // FUNCTION: SHH360 0x82d6a118

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceLeft_Step) // FUNCTION: SHH 0x10a220b0 // FUNCTION: SHH360 0x82d67088
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_SlashL_Step";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceLeft_Step) // FUNCTION: SHH 0x10a22100 // FUNCTION: SHH360 0x82d670d0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a224a0 // FUNCTION: SHH360 0x82d643b8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a224c0 // FUNCTION: SHH360 0x82d643c0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_SliceLeft_Trans, 0, 0, false);) // FUNCTION: SHH 0x10a224f0 // FUNCTION: SHH360 0x82d643d0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10a22520 // FUNCTION: SHH360 0x82d643f0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(13, 14, -1), c.Anim_SetSpeed(0.1f, 0);) // FUNCTION: SHH 0x10a22540 // FUNCTION: SHH360 0x82d643f8

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(15, 15, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a22570 // FUNCTION: SHH360 0x82d64410

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(16, 20, -1), ) // FUNCTION: SHH 0x10a225a0 // FUNCTION: SHH360 0x82d64428
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(21, 21, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a225c0 // FUNCTION: SHH360 0x82d64430

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(22, 25, -1), ) // FUNCTION: SHH 0x10a225f0 // FUNCTION: SHH360 0x82d64440
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(26, 26, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a22610 // FUNCTION: SHH360 0x82d64448


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(27, 34, -1), ) // FUNCTION: SHH 0x10a22640 // FUNCTION: SHH360 0x82d64458
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(35, 35, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRight, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRight_Step, 0, 10, false, 24); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); }) // FUNCTION: SHH 0x10a22660 // FUNCTION: SHH360 0x82d64460











	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Step, char_script_Nurse, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x10a22770 // FUNCTION: SHH360 0x82d645d0
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceLeft_Step, char_script_Nurse) // FUNCTION: SHH 0x10a22790 // FUNCTION: SHH360 0x82d645d8
	c.Melee_OfferPerfectDefense("Dodge_L", 5, 16, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceLeft_Step) // FUNCTION: SHH360 0x82d6a180



short sq_idx_Nurse_SliceLeft_Rotate;
SCRIPT_SEQUENCE(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, "Nurse_SliceLeft_Rotate", sq_idx_Nurse_SliceLeft_Rotate) // FUNCTION: SHH 0x10a227d0 // FUNCTION: SHH360 0x82d6a1d0

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceLeft_Rotate) // FUNCTION: SHH 0x10a22820 // FUNCTION: SHH360 0x82d67430
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_slashl";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceLeft_Rotate) // FUNCTION: SHH 0x10a22870 // FUNCTION: SHH360 0x82d67478
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a22b70 // FUNCTION: SHH360 0x82d64620
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a22b90 // FUNCTION: SHH360 0x82d64628


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_SliceLeft_Trans, 0, 0, false);) // FUNCTION: SHH 0x10a22bc0 // FUNCTION: SHH360 0x82d64638



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(0, 20, -1), c.Rotate_FaceTarget(c.stalkTarget, 1000.0f, 0, 0.0f);) // FUNCTION: SHH 0x10a22bf0 // FUNCTION: SHH360 0x82d64658

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(21, 45, -1), ) // FUNCTION: SHH 0x10a22c30 // FUNCTION: SHH360 0x82d64678
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(46, 46, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a22c50 // FUNCTION: SHH360 0x82d64680

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(47, 50, -1), ) // FUNCTION: SHH 0x10a22c80 // FUNCTION: SHH360 0x82d64690
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(51, 51, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a22ca0 // FUNCTION: SHH360 0x82d64698

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(52, 59, -1), ) // FUNCTION: SHH 0x10a22cd0 // FUNCTION: SHH360 0x82d646a8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(60, 60, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRight, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_Lunge, 0, 10, false, 24); }) // FUNCTION: SHH 0x10a22cf0 // FUNCTION: SHH360 0x82d646b0







	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeft_Rotate, char_script_Nurse, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10a22e00 // FUNCTION: SHH360 0x82d64820
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceLeft_Rotate, char_script_Nurse) // FUNCTION: SHH 0x10a22e20 // FUNCTION: SHH360 0x82d64828

	c.Melee_OfferPerfectDefense("Dodge_L", 24, 36, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceLeft_Rotate) // FUNCTION: SHH360 0x82d6a238



short sq_idx_Nurse_SliceRight;
SCRIPT_SEQUENCE(seq_Nurse_SliceRight, char_script_Nurse, "Nurse_SliceRight", sq_idx_Nurse_SliceRight) // FUNCTION: SHH 0x10a22e60 // FUNCTION: SHH360 0x82d6a288

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceRight) // FUNCTION: SHH 0x10a22eb0 // FUNCTION: SHH360 0x82d67740
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_slashr";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceRight) // FUNCTION: SHH 0x10a22f00 // FUNCTION: SHH360 0x82d67788
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a231b0 // FUNCTION: SHH360 0x82d64870
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a231d0 // FUNCTION: SHH360 0x82d64878


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a23200 // FUNCTION: SHH360 0x82d64888


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10a23230 // FUNCTION: SHH360 0x82d64898
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(21, 21, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a23250 // FUNCTION: SHH360 0x82d648a0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(22, 25, -1), ) // FUNCTION: SHH 0x10a23280 // FUNCTION: SHH360 0x82d648b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(26, 26, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a232a0 // FUNCTION: SHH360 0x82d648b8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(27, 49, -1), ) // FUNCTION: SHH 0x10a232d0 // FUNCTION: SHH360 0x82d648c8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(50, 50, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_Lunge", 0, 10, 1.0f, -1.0f); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_Lunge, 0, 10, false, 24); }) // FUNCTION: SHH 0x10a232f0 // FUNCTION: SHH360 0x82d648d0





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight, char_script_Nurse, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10a233e0 // FUNCTION: SHH360 0x82d64a00
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceRight, char_script_Nurse) // FUNCTION: SHH 0x10a23400 // FUNCTION: SHH360 0x82d64a08
	c.Melee_OfferPerfectDefense("Dodge_R", 7, 17, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceRight) // FUNCTION: SHH360 0x82d6a2f0



short sq_idx_Nurse_SliceRight_Step;
SCRIPT_SEQUENCE(seq_Nurse_SliceRight_Step, char_script_Nurse, "Nurse_SliceRight_Step", sq_idx_Nurse_SliceRight_Step) // FUNCTION: SHH 0x10a23440 // FUNCTION: SHH360 0x82d6a340

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceRight_Step) // FUNCTION: SHH 0x10a23490 // FUNCTION: SHH360 0x82d67a08
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_SlashR_Step";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceRight_Step) // FUNCTION: SHH 0x10a234e0 // FUNCTION: SHH360 0x82d67a50
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a23790 // FUNCTION: SHH360 0x82d64a50
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a237b0 // FUNCTION: SHH360 0x82d64a58


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a237e0 // FUNCTION: SHH360 0x82d64a68


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10a23810 // FUNCTION: SHH360 0x82d64a78
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(30, 30, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a23830 // FUNCTION: SHH360 0x82d64a80


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(31, 32, -1), ) // FUNCTION: SHH 0x10a23860 // FUNCTION: SHH360 0x82d64a90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(33, 33, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a23880 // FUNCTION: SHH360 0x82d64a98


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(34, 59, -1), ) // FUNCTION: SHH 0x10a238b0 // FUNCTION: SHH360 0x82d64aa8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(60, 60, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_Lunge, 0, 10, false, 24); }) // FUNCTION: SHH 0x10a238d0 // FUNCTION: SHH360 0x82d64ab0




	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRight_Step, char_script_Nurse, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10a23950 // FUNCTION: SHH360 0x82d64b60
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceRight_Step, char_script_Nurse) // FUNCTION: SHH 0x10a23970 // FUNCTION: SHH360 0x82d64b68
	c.Melee_OfferPerfectDefense("Dodge_L", 24, 34, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceRight_Step) // FUNCTION: SHH360 0x82d6a3a8


short sq_idx_Nurse_Lunge;
SCRIPT_SEQUENCE(seq_Nurse_Lunge, char_script_Nurse, "Nurse_Lunge", sq_idx_Nurse_Lunge) // FUNCTION: SHH 0x10a239b0 // FUNCTION: SHH360 0x82d6a3f8

SCRIPT_SEQUENCE_INIT(seq_Nurse_Lunge) // FUNCTION: SHH 0x10a23a00 // FUNCTION: SHH360 0x82d67cd0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_lunge";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Lunge) // FUNCTION: SHH 0x10a23a50 // FUNCTION: SHH360 0x82d67d18
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a23c60 // FUNCTION: SHH360 0x82d64bb0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a23c80 // FUNCTION: SHH360 0x82d64bb8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a23cb0 // FUNCTION: SHH360 0x82d64bc8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10a23ce0 // FUNCTION: SHH360 0x82d64bd8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TFrameRangeCondition condition(49, 49, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a23d00 // FUNCTION: SHH360 0x82d64be0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TFrameRangeCondition condition(50, 52, -1), ) // FUNCTION: SHH 0x10a23d30 // FUNCTION: SHH360 0x82d64bf0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TFrameRangeCondition condition(53, 53, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a23d50 // FUNCTION: SHH360 0x82d64bf8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Lunge, char_script_Nurse, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x10a23d80 // FUNCTION: SHH360 0x82d64c08
SCRIPT_SEQUENCE_TICK(seq_Nurse_Lunge, char_script_Nurse) // FUNCTION: SHH 0x10a23da0 // FUNCTION: SHH360 0x82d64c10
	c.Melee_OfferPerfectDefense("Dodge_L", 29, 39, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Lunge) // FUNCTION: SHH360 0x82d6a460



short sq_idx_Nurse_WalkF_Attack;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_Attack, char_script_Nurse, "Nurse_WalkF_Attack", sq_idx_Nurse_WalkF_Attack) // FUNCTION: SHH 0x10a23de0 // FUNCTION: SHH360 0x82d6a4b0

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_Attack) // FUNCTION: SHH 0x10a23e30 // FUNCTION: SHH360 0x82d67f00
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_animName = "nrs_berserkerwalk";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_Attack) // FUNCTION: SHH 0x10a23e70 // FUNCTION: SHH360 0x82d67f38
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a24090 // FUNCTION: SHH360 0x82d64c58
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iBerserkerWalkHit = 0; c.ScriptOnHit(TIDString("NurseHits"), 0);) // FUNCTION: SHH 0x10a240b0 // FUNCTION: SHH360 0x82d64c60



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Target_DistanceWithin(40.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { c.Blend(sq_idx_Nurse_WalkF_Attack2, 50, 0, false); }) // FUNCTION: SHH 0x10a24130 // FUNCTION: SHH360 0x82d64cb8





	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10a241b0 // FUNCTION: SHH360 0x82d64d68
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10a241e0 // FUNCTION: SHH360 0x82d64da8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TFrameRangeCondition condition(16, 16, 0),
		c.SetLabel("WalkF_Attack1");
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a24200 // FUNCTION: SHH360 0x82d64db0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10a24230 // FUNCTION: SHH360 0x82d64df8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a24250 // FUNCTION: SHH360 0x82d64e00









	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack, char_script_Nurse, TFrameRangeCondition condition(21, 50, -1), ) // FUNCTION: SHH 0x10a24280 // FUNCTION: SHH360 0x82d64e40
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_Attack, char_script_Nurse) // FUNCTION: SHH 0x10a242a0 // FUNCTION: SHH360 0x82d64e48
	c.Melee_OfferPerfectDefense("Dodge_L", 5, 15, 5);
	if (!c.Target_IsSqCat(48, -1))
	{
		TVector vDir;
		if (!c.AI_GetMovementDirection(vDir)) { c.AI_GetFacingToObjectByID(c.stalkTarget, vDir); }
		c.Rotate_TowardsFacing(vDir, 800.0f, false, false);
	}




SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_Attack) // FUNCTION: SHH360 0x82d6a518


short sq_idx_Nurse_WalkF_Attack2;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_Attack2, char_script_Nurse, "Nurse_WalkF_Attack2", sq_idx_Nurse_WalkF_Attack2) // FUNCTION: SHH 0x10a24340 // FUNCTION: SHH360 0x82d6a568

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_Attack2) // FUNCTION: SHH 0x10a24390 // FUNCTION: SHH360 0x82d68140
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_animName = "nrs_berserkerwalk";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_Attack2) // FUNCTION: SHH 0x10a243d0 // FUNCTION: SHH360 0x82d68178
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a24740 // FUNCTION: SHH360 0x82d64ef0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("NurseHits"), 0);) // FUNCTION: SHH 0x10a24760 // FUNCTION: SHH360 0x82d64ef8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Target_DistanceWithin(40.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { c.Blend(sq_idx_Nurse_WalkF_Attack3, 0, 0, false); }) // FUNCTION: SHH 0x10a247d0 // FUNCTION: SHH360 0x82d64f48






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10a24850 // FUNCTION: SHH360 0x82d64ff8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10a24880 // FUNCTION: SHH360 0x82d65038
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(16, 16, 0),
		c.SetLabel("WalkF_Attack1");
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a248a0 // FUNCTION: SHH360 0x82d65040
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10a248d0 // FUNCTION: SHH360 0x82d65088
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a248f0 // FUNCTION: SHH360 0x82d65090
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(21, 69, -1), ) // FUNCTION: SHH 0x10a24920 // FUNCTION: SHH360 0x82d650d0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(70, 70, 0),
		c.SetLabel("WalkF_Attack2");
		c.Coll_ReEnableOffensive();
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a24940 // FUNCTION: SHH360 0x82d650d8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(71, 73, -1), ) // FUNCTION: SHH 0x10a24980 // FUNCTION: SHH360 0x82d65128
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(74, 74, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a249a0 // FUNCTION: SHH360 0x82d65130
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack2, char_script_Nurse, TFrameRangeCondition condition(75, -1, -1), ) // FUNCTION: SHH 0x10a249d0 // FUNCTION: SHH360 0x82d65170
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_Attack2, char_script_Nurse) // FUNCTION: SHH 0x10a249f0 // FUNCTION: SHH360 0x82d65178
	c.Melee_OfferPerfectDefense("Dodge_R", 50, 65, 5);
	if (!c.Target_IsSqCat(48, -1))
	{
		TVector vDir;
		if (!c.AI_GetMovementDirection(vDir)) { c.AI_GetFacingToObjectByID(c.stalkTarget, vDir); }
		c.Rotate_TowardsFacing(vDir, 800.0f, false, false);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_Attack2) // FUNCTION: SHH360 0x82d6a5d0


short sq_idx_Nurse_WalkF_Attack3;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_Attack3, char_script_Nurse, "Nurse_WalkF_Attack3", sq_idx_Nurse_WalkF_Attack3) // FUNCTION: SHH 0x10a24a90 // FUNCTION: SHH360 0x82d6a620

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_Attack3) // FUNCTION: SHH 0x10a24ae0 // FUNCTION: SHH360 0x82d684a0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_animName = "nrs_berserkerwalk";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_Attack3) // FUNCTION: SHH 0x10a24b20 // FUNCTION: SHH360 0x82d684d8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a24d40 // FUNCTION: SHH360 0x82d65220
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("NurseHits"), 0);) // FUNCTION: SHH 0x10a24d60 // FUNCTION: SHH360 0x82d65228


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Target_DistanceWithin(40.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { if (c.iBerserkerWalkHit >= 3) { c.BlendFromCommittedState(-1, -1); } else { c.Blend(sq_idx_Nurse_WalkF_Attack4, 50, 0, false); } }) // FUNCTION: SHH 0x10a24dd0 // FUNCTION: SHH360 0x82d65278







	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10a24e70 // FUNCTION: SHH360 0x82d65338
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10a24ea0 // FUNCTION: SHH360 0x82d65378
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TFrameRangeCondition condition(16, 16, 0),
		c.SetLabel("WalkF_Attack1");
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a24ec0 // FUNCTION: SHH360 0x82d65380
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10a24ef0 // FUNCTION: SHH360 0x82d653c8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a24f10 // FUNCTION: SHH360 0x82d653d0









	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack3, char_script_Nurse, TFrameRangeCondition condition(21, 50, -1), ) // FUNCTION: SHH 0x10a24f40 // FUNCTION: SHH360 0x82d65410
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_Attack3, char_script_Nurse) // FUNCTION: SHH 0x10a24f60 // FUNCTION: SHH360 0x82d65418
	c.Melee_OfferPerfectDefense("Dodge_L", 5, 15, 5);
	if (!c.Target_IsSqCat(48, -1))
	{
		TVector vDir;
		if (!c.AI_GetMovementDirection(vDir)) { c.AI_GetFacingToObjectByID(c.stalkTarget, vDir); }
		c.Rotate_TowardsFacing(vDir, 800.0f, false, false);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_Attack3) // FUNCTION: SHH360 0x82d6a688


short sq_idx_Nurse_WalkF_Attack4;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_Attack4, char_script_Nurse, "Nurse_WalkF_Attack4", sq_idx_Nurse_WalkF_Attack4) // FUNCTION: SHH 0x10a25000 // FUNCTION: SHH360 0x82d6a6d8

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_Attack4) // FUNCTION: SHH 0x10a25050 // FUNCTION: SHH360 0x82d686e0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_animName = "nrs_berserkerwalk";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_Attack4) // FUNCTION: SHH 0x10a25090 // FUNCTION: SHH360 0x82d68718
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a25400 // FUNCTION: SHH360 0x82d654c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("NurseHits"), 0);) // FUNCTION: SHH 0x10a25420 // FUNCTION: SHH360 0x82d654c8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Target_DistanceWithin(40.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { if (c.iBerserkerWalkHit >= 3) { c.BlendFromCommittedState(-1, -1); } else { c.Blend(sq_idx_Nurse_WalkF_Attack5, 0, 0, false); } }) // FUNCTION: SHH 0x10a25490 // FUNCTION: SHH360 0x82d65518








	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10a25530 // FUNCTION: SHH360 0x82d655d8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10a25560 // FUNCTION: SHH360 0x82d65618
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(16, 16, 0),
		c.SetLabel("WalkF_Attack1");
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a25580 // FUNCTION: SHH360 0x82d65620
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10a255b0 // FUNCTION: SHH360 0x82d65668
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a255d0 // FUNCTION: SHH360 0x82d65670
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(21, 69, -1), ) // FUNCTION: SHH 0x10a25600 // FUNCTION: SHH360 0x82d656b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(70, 70, 0),
		c.SetLabel("WalkF_Attack2");
		c.Coll_ReEnableOffensive();
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a25620 // FUNCTION: SHH360 0x82d656b8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(71, 73, -1), ) // FUNCTION: SHH 0x10a25660 // FUNCTION: SHH360 0x82d65708
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(74, 74, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a25680 // FUNCTION: SHH360 0x82d65710
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack4, char_script_Nurse, TFrameRangeCondition condition(75, -1, -1), ) // FUNCTION: SHH 0x10a256b0 // FUNCTION: SHH360 0x82d65750
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_Attack4, char_script_Nurse) // FUNCTION: SHH 0x10a256d0 // FUNCTION: SHH360 0x82d65758
	c.Melee_OfferPerfectDefense("Dodge_R", 50, 65, 5);
	if (!c.Target_IsSqCat(48, -1))
	{
		TVector vDir;
		if (!c.AI_GetMovementDirection(vDir)) { c.AI_GetFacingToObjectByID(c.stalkTarget, vDir); }
		c.Rotate_TowardsFacing(vDir, 800.0f, false, false);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_Attack4) // FUNCTION: SHH360 0x82d6a740


short sq_idx_Nurse_WalkF_Attack5;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_Attack5, char_script_Nurse, "Nurse_WalkF_Attack5", sq_idx_Nurse_WalkF_Attack5) // FUNCTION: SHH 0x10a25770 // FUNCTION: SHH360 0x82d6a790

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_Attack5) // FUNCTION: SHH 0x10a257c0 // FUNCTION: SHH360 0x82d68a40
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_animName = "nrs_berserkerwalk";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_Attack5) // FUNCTION: SHH 0x10a25800 // FUNCTION: SHH360 0x82d68a78
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a25a20 // FUNCTION: SHH360 0x82d65800
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("NurseHits"), 0);) // FUNCTION: SHH 0x10a25a40 // FUNCTION: SHH360 0x82d65808


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Target_DistanceWithin(40.0f, -1) || !c.TargetInFOV(180.0f, 0, false, c.stalkTarget)) { c.BlendFromCommittedState(-1, -1); } else { if (c.iBerserkerWalkHit >= 3) { c.BlendFromCommittedState(-1, -1); } else { c.Blend(sq_idx_Nurse_WalkF_Attack6, 50, 0, false); } }) // FUNCTION: SHH 0x10a25ab0 // FUNCTION: SHH360 0x82d65858







	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10a25b50 // FUNCTION: SHH360 0x82d65918
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10a25b80 // FUNCTION: SHH360 0x82d65958
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TFrameRangeCondition condition(16, 16, 0),
		c.SetLabel("WalkF_Attack1");
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a25ba0 // FUNCTION: SHH360 0x82d65960
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10a25bd0 // FUNCTION: SHH360 0x82d659a8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a25bf0 // FUNCTION: SHH360 0x82d659b0









	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack5, char_script_Nurse, TFrameRangeCondition condition(21, 50, -1), ) // FUNCTION: SHH 0x10a25c20 // FUNCTION: SHH360 0x82d659f0
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_Attack5, char_script_Nurse) // FUNCTION: SHH 0x10a25c40 // FUNCTION: SHH360 0x82d659f8
	c.Melee_OfferPerfectDefense("Dodge_L", 5, 15, 5);
	if (!c.Target_IsSqCat(48, -1))
	{
		TVector vDir;
		if (!c.AI_GetMovementDirection(vDir)) { c.AI_GetFacingToObjectByID(c.stalkTarget, vDir); }
		c.Rotate_TowardsFacing(vDir, 800.0f, false, false);
	}




SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_Attack5) // FUNCTION: SHH360 0x82d6a7f8


short sq_idx_Nurse_WalkF_Attack6;
SCRIPT_SEQUENCE(seq_Nurse_WalkF_Attack6, char_script_Nurse, "Nurse_WalkF_Attack6", sq_idx_Nurse_WalkF_Attack6) // FUNCTION: SHH 0x10a25ce0 // FUNCTION: SHH360 0x82d6a848

SCRIPT_SEQUENCE_INIT(seq_Nurse_WalkF_Attack6) // FUNCTION: SHH 0x10a25d30 // FUNCTION: SHH360 0x82d68c80
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_attack);


	m_animName = "nrs_berserkerwalk";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_WalkF_Attack6) // FUNCTION: SHH 0x10a25d70 // FUNCTION: SHH360 0x82d68cb8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a260c0 // FUNCTION: SHH360 0x82d65aa0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a260e0 // FUNCTION: SHH360 0x82d65aa8






	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10a26110 // FUNCTION: SHH360 0x82d65ab8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10a26140 // FUNCTION: SHH360 0x82d65af8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(16, 16, 0),
		c.SetLabel("WalkF_Attack1");
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a26160 // FUNCTION: SHH360 0x82d65b00
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(17, 19, -1), ) // FUNCTION: SHH 0x10a26190 // FUNCTION: SHH360 0x82d65b48
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(20, 20, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a261b0 // FUNCTION: SHH360 0x82d65b50
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(21, 69, -1), ) // FUNCTION: SHH 0x10a261e0 // FUNCTION: SHH360 0x82d65b90
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(70, 70, 0),
		c.SetLabel("WalkF_Attack2");
		c.Coll_ReEnableOffensive();
		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a26200 // FUNCTION: SHH360 0x82d65b98
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(71, 73, -1), ) // FUNCTION: SHH 0x10a26240 // FUNCTION: SHH360 0x82d65be8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(74, 74, 0),
		c.ClearLabel();
		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a26260 // FUNCTION: SHH360 0x82d65bf0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_WalkF_Attack6, char_script_Nurse, TFrameRangeCondition condition(75, -1, -1), ) // FUNCTION: SHH 0x10a26290 // FUNCTION: SHH360 0x82d65c30
SCRIPT_SEQUENCE_TICK(seq_Nurse_WalkF_Attack6, char_script_Nurse) // FUNCTION: SHH 0x10a262b0 // FUNCTION: SHH360 0x82d65c38
	c.Melee_OfferPerfectDefense("Dodge_R", 50, 65, 5);
	if (!c.Target_IsSqCat(48, -1))
	{
		TVector vDir;
		if (!c.AI_GetMovementDirection(vDir)) { c.AI_GetFacingToObjectByID(c.stalkTarget, vDir); }
		c.Rotate_TowardsFacing(vDir, 800.0f, false, false);
	}





SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_WalkF_Attack6) // FUNCTION: SHH360 0x82d6a8b0


short sq_idx_Nurse_Grapple_Attempt;
SCRIPT_SEQUENCE(seq_Nurse_Grapple_Attempt, char_script_Nurse, "Nurse_Grapple_Attempt", sq_idx_Nurse_Grapple_Attempt) // FUNCTION: SHH 0x10a26350 // FUNCTION: SHH360 0x82d6a900

SCRIPT_SEQUENCE_INIT(seq_Nurse_Grapple_Attempt) // FUNCTION: SHH 0x10a263a0 // FUNCTION: SHH360 0x82d68fc8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "NRS_StabGrapple_Attempt";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Grapple_Attempt) // FUNCTION: SHH 0x10a263e0 // FUNCTION: SHH360 0x82d69000
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a265f0 // FUNCTION: SHH360 0x82d65ce0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a26610 // FUNCTION: SHH360 0x82d65ce8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a26640 // FUNCTION: SHH360 0x82d65cf8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TFrameRangeCondition condition(0, 36, -1), ) // FUNCTION: SHH 0x10a26670 // FUNCTION: SHH360 0x82d65d08
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TFrameRangeCondition condition(37, 37, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10a26690 // FUNCTION: SHH360 0x82d65d10

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TFrameRangeCondition condition(38, 40, -1), ) // FUNCTION: SHH 0x10a266c0 // FUNCTION: SHH360 0x82d65d20
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TFrameRangeCondition condition(41, 41, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a266e0 // FUNCTION: SHH360 0x82d65d28

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_Attempt, char_script_Nurse, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10a26710 // FUNCTION: SHH360 0x82d65d38
SCRIPT_SEQUENCE_TICK(seq_Nurse_Grapple_Attempt, char_script_Nurse) // FUNCTION: SHH 0x10a26730 // FUNCTION: SHH360 0x82d65d40
	if (c.Anim_GetTick(0) >= 37) { c.Phys_Nudge(0.0f, 0.0f, 1.0f); } c.Melee_OfferPerfectDefense("Dodge_L", 20, 30, 5);



SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Grapple_Attempt) // FUNCTION: SHH360 0x82d6a968




short sq_idx_Nurse_SliceLeftM13;
SCRIPT_SEQUENCE(seq_Nurse_SliceLeftM13, char_script_Nurse, "Nurse_SliceLeftM13", sq_idx_Nurse_SliceLeftM13) // FUNCTION: SHH 0x10a267a0 // FUNCTION: SHH360 0x82d6a9b8

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceLeftM13) // FUNCTION: SHH 0x10a267f0 // FUNCTION: SHH360 0x82d691e8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_slashl";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceLeftM13) // FUNCTION: SHH 0x10a26840 // FUNCTION: SHH360 0x82d69230
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a26af0 // FUNCTION: SHH360 0x82d65db8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a26b10 // FUNCTION: SHH360 0x82d65dc0



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_SliceLeft_Trans, 0, 0, false);) // FUNCTION: SHH 0x10a26b40 // FUNCTION: SHH360 0x82d65dd0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10a26b70 // FUNCTION: SHH360 0x82d65df0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(46, 46, 0),
		c.Inventory_EnableOffensive(true, false);

		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a26b90 // FUNCTION: SHH360 0x82d65df8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(47, 50, -1), ) // FUNCTION: SHH 0x10a26bd0 // FUNCTION: SHH360 0x82d65e48
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(51, 51, 0),
		c.Inventory_EnableOffensive(false, false);

		c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10a26bf0 // FUNCTION: SHH360 0x82d65e50
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(52, 59, -1), ) // FUNCTION: SHH 0x10a26c30 // FUNCTION: SHH360 0x82d65ea0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(60, 60, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRightM13, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRightM13_Step, 0, 10, false, 24); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_LungeM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_SliceLeft_StepM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_SliceLeftM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_LungeM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_SliceLeft_StepM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_SliceLeftM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); }) // FUNCTION: SHH 0x10a26c50 // FUNCTION: SHH360 0x82d65ea8

















	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13, char_script_Nurse, TFrameRangeCondition condition(61, -1, -1), ) // FUNCTION: SHH 0x10a26ea0 // FUNCTION: SHH360 0x82d660f0
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceLeftM13, char_script_Nurse) // FUNCTION: SHH 0x10a26ec0 // FUNCTION: SHH360 0x82d660f8
	c.Melee_OfferPerfectDefense("Dodge_L", 24, 36, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceLeftM13) // FUNCTION: SHH360 0x82d6aa20



short sq_idx_Nurse_SliceLeftM13_Step;
SCRIPT_SEQUENCE(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, "Nurse_SliceLeftM13_Step", sq_idx_Nurse_SliceLeftM13_Step) // FUNCTION: SHH 0x10a26f00 // FUNCTION: SHH360 0x82d6aa70

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceLeftM13_Step) // FUNCTION: SHH 0x10a26f50 // FUNCTION: SHH360 0x82d694b0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_SlashL_Step";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceLeftM13_Step) // FUNCTION: SHH 0x10a26fa0 // FUNCTION: SHH360 0x82d694f8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a27340 // FUNCTION: SHH360 0x82d66140
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a27360 // FUNCTION: SHH360 0x82d66148


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Nurse_SliceLeft_Trans, 0, 0, false);) // FUNCTION: SHH 0x10a27390 // FUNCTION: SHH360 0x82d66158



	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10a273c0 // FUNCTION: SHH360 0x82d66178
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(13, 14, -1), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10a273e0 // FUNCTION: SHH360 0x82d66180

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(15, 15, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a27410 // FUNCTION: SHH360 0x82d66198

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(16, 20, -1), ) // FUNCTION: SHH 0x10a27440 // FUNCTION: SHH360 0x82d661b0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(21, 21, 0),
		c.Inventory_EnableOffensive(true, false);
		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a27460 // FUNCTION: SHH360 0x82d661b8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(22, 25, -1), ) // FUNCTION: SHH 0x10a274a0 // FUNCTION: SHH360 0x82d66208
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(26, 26, 0),
		c.Inventory_EnableOffensive(false, false);
		c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10a274c0 // FUNCTION: SHH360 0x82d66210
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(27, 34, -1), ) // FUNCTION: SHH 0x10a27500 // FUNCTION: SHH360 0x82d66260
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(35, 35, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Log(TString("35")); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRightM13, 0, 0, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceRightM13_Step, 0, 0, false, 24); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_LungeM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_SliceLeft_StepM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_SliceLeftM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_LungeM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_SliceLeft_StepM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_SliceLeftM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); }) // FUNCTION: SHH 0x10a27520 // FUNCTION: SHH360 0x82d66268




















	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceLeftM13_Step, char_script_Nurse, TFrameRangeCondition condition(36, -1, -1), ) // FUNCTION: SHH 0x10a277d0 // FUNCTION: SHH360 0x82d664d0
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceLeftM13_Step, char_script_Nurse) // FUNCTION: SHH 0x10a277f0 // FUNCTION: SHH360 0x82d664d8
	c.Melee_OfferPerfectDefense("Dodge_L", 5, 16, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceLeftM13_Step) // FUNCTION: SHH360 0x82d6aad8


short sq_idx_Nurse_SliceRightM13;
SCRIPT_SEQUENCE(seq_Nurse_SliceRightM13, char_script_Nurse, "Nurse_SliceRightM13", sq_idx_Nurse_SliceRightM13) // FUNCTION: SHH 0x10a27830 // FUNCTION: SHH360 0x82d6ab28

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceRightM13) // FUNCTION: SHH 0x10a27880 // FUNCTION: SHH360 0x82d69858
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_slashr";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceRightM13) // FUNCTION: SHH 0x10a278d0 // FUNCTION: SHH360 0x82d698a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a27b80 // FUNCTION: SHH360 0x82d66520
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a27ba0 // FUNCTION: SHH360 0x82d66528


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a27bd0 // FUNCTION: SHH360 0x82d66538


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10a27c00 // FUNCTION: SHH360 0x82d66548
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(21, 21, 0),
		c.Inventory_EnableOffensive(true, false);

		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a27c20 // FUNCTION: SHH360 0x82d66550
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(22, 25, -1), ) // FUNCTION: SHH 0x10a27c60 // FUNCTION: SHH360 0x82d665a0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(26, 26, 0),
		c.Inventory_EnableOffensive(false, false);

		c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10a27c80 // FUNCTION: SHH360 0x82d665a8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(27, 49, -1), ) // FUNCTION: SHH 0x10a27cc0 // FUNCTION: SHH360 0x82d665f8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(50, 50, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceLeftM13, 0, 0, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceLeftM13_Step, 0, 0, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_LungeM13, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_Grapple_Attempt, 0, 10, false, 24); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_LungeM13", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_LungeM13", 0, 10, 1.0f, -1.0f); }) // FUNCTION: SHH 0x10a27ce0 // FUNCTION: SHH360 0x82d66600










	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13, char_script_Nurse, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10a27eb0 // FUNCTION: SHH360 0x82d66840
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceRightM13, char_script_Nurse) // FUNCTION: SHH 0x10a27ed0 // FUNCTION: SHH360 0x82d66848
	c.Melee_OfferPerfectDefense("Dodge_R", 7, 17, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceRightM13) // FUNCTION: SHH360 0x82d6ab90



short sq_idx_Nurse_SliceRightM13_Step;
SCRIPT_SEQUENCE(seq_Nurse_SliceRightM13_Step, char_script_Nurse, "Nurse_SliceRightM13_Step", sq_idx_Nurse_SliceRightM13_Step) // FUNCTION: SHH 0x10a27f10 // FUNCTION: SHH360 0x82d6abe0

SCRIPT_SEQUENCE_INIT(seq_Nurse_SliceRightM13_Step) // FUNCTION: SHH 0x10a27f60 // FUNCTION: SHH360 0x82d69b20
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "NRS_SlashR_Step";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_SliceRightM13_Step) // FUNCTION: SHH 0x10a27fb0 // FUNCTION: SHH360 0x82d69b68
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a28260 // FUNCTION: SHH360 0x82d66890
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a28280 // FUNCTION: SHH360 0x82d66898


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a282b0 // FUNCTION: SHH360 0x82d668a8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10a282e0 // FUNCTION: SHH360 0x82d668b8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(30, 30, 0),
		c.Inventory_EnableOffensive(true, false);

		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a28300 // FUNCTION: SHH360 0x82d668c0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(31, 32, -1), ) // FUNCTION: SHH 0x10a28340 // FUNCTION: SHH360 0x82d66910
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(33, 33, 0),
		c.Inventory_EnableOffensive(false, false);

		c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10a28360 // FUNCTION: SHH360 0x82d66918
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(34, 46, -1), ) // FUNCTION: SHH 0x10a283a0 // FUNCTION: SHH360 0x82d66968
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(47, 47, 0), if (!c.Target_IsSqCat(_sqcat_perfectDefense, -1) && !c.AI_FriendlyInWayOfTarget(c.stalkTarget, 5.0f)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceLeftM13, 0, 0, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_SliceLeftM13_Step, 0, 0, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_LungeM13, 0, 10, false, 24); c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Nurse_Grapple_Attempt, 0, 10, false, 24); c.AI_BuddyBlend(90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); c.AI_BuddyBlend(-90.0f, 90.0f, "Nurse_WalkF_Attack", 0, 10, 1.0f, -1.0f); }) // FUNCTION: SHH 0x10a283c0 // FUNCTION: SHH360 0x82d66970









	SCRIPT_SEQUENCE_EVENT(seq_Nurse_SliceRightM13_Step, char_script_Nurse, TFrameRangeCondition condition(-1, -1, 0), ) // FUNCTION: SHH 0x10a28520 // FUNCTION: SHH360 0x82d66b60
SCRIPT_SEQUENCE_TICK(seq_Nurse_SliceRightM13_Step, char_script_Nurse) // FUNCTION: SHH 0x10a28540 // FUNCTION: SHH360 0x82d66b68
	c.Melee_OfferPerfectDefense("Dodge_L", 24, 34, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_SliceRightM13_Step) // FUNCTION: SHH360 0x82d6ac48


short sq_idx_Nurse_LungeM13;
SCRIPT_SEQUENCE(seq_Nurse_LungeM13, char_script_Nurse, "Nurse_LungeM13", sq_idx_Nurse_LungeM13) // FUNCTION: SHH 0x10a28580 // FUNCTION: SHH360 0x82d6ac98

SCRIPT_SEQUENCE_INIT(seq_Nurse_LungeM13) // FUNCTION: SHH 0x10a285d0 // FUNCTION: SHH360 0x82d69de0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "nrs_lunge";
	m_speed = 1.5f;


SCRIPT_SEQUENCE_EVENTS(seq_Nurse_LungeM13) // FUNCTION: SHH 0x10a28620 // FUNCTION: SHH360 0x82d69e28
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a28830 // FUNCTION: SHH360 0x82d66bb0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10a28850 // FUNCTION: SHH360 0x82d66bb8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a28880 // FUNCTION: SHH360 0x82d66bc8


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10a288b0 // FUNCTION: SHH360 0x82d66bd8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TFrameRangeCondition condition(49, 49, 0),
		c.Inventory_EnableOffensive(true, false);

		c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a288d0 // FUNCTION: SHH360 0x82d66be0
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TFrameRangeCondition condition(50, 52, -1), ) // FUNCTION: SHH 0x10a28910 // FUNCTION: SHH360 0x82d66c30
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TFrameRangeCondition condition(53, 53, 0),
		c.Inventory_EnableOffensive(false, false);

		c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10a28930 // FUNCTION: SHH360 0x82d66c38
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_LungeM13, char_script_Nurse, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x10a28970 // FUNCTION: SHH360 0x82d66c88
SCRIPT_SEQUENCE_TICK(seq_Nurse_LungeM13, char_script_Nurse) // FUNCTION: SHH 0x10a28990 // FUNCTION: SHH360 0x82d66c90
	c.Melee_OfferPerfectDefense("Dodge_L", 29, 39, 5);

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_LungeM13) // FUNCTION: SHH360 0x82d6ad00

// FUNCTION: SHH360 0x831c2718 static ??__Eseq_Nurse_SliceLeft_inst@seq_Nurse_SliceLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2790 static ??__Eseq_Nurse_SliceLeft_Trans_inst@seq_Nurse_SliceLeft_Trans_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2808 static ??__Eseq_Nurse_SliceLeft_Step_inst@seq_Nurse_SliceLeft_Step_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2880 static ??__Eseq_Nurse_SliceLeft_Rotate_inst@seq_Nurse_SliceLeft_Rotate_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c28f8 static ??__Eseq_Nurse_SliceRight_inst@seq_Nurse_SliceRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2970 static ??__Eseq_Nurse_SliceRight_Step_inst@seq_Nurse_SliceRight_Step_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c29e8 static ??__Eseq_Nurse_Lunge_inst@seq_Nurse_Lunge_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2a60 static ??__Eseq_Nurse_WalkF_Attack_inst@seq_Nurse_WalkF_Attack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2ad8 static ??__Eseq_Nurse_WalkF_Attack2_inst@seq_Nurse_WalkF_Attack2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2b50 static ??__Eseq_Nurse_WalkF_Attack3_inst@seq_Nurse_WalkF_Attack3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2bc8 static ??__Eseq_Nurse_WalkF_Attack4_inst@seq_Nurse_WalkF_Attack4_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2c40 static ??__Eseq_Nurse_WalkF_Attack5_inst@seq_Nurse_WalkF_Attack5_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2cb8 static ??__Eseq_Nurse_WalkF_Attack6_inst@seq_Nurse_WalkF_Attack6_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2d30 static ??__Eseq_Nurse_Grapple_Attempt_inst@seq_Nurse_Grapple_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2da8 static ??__Eseq_Nurse_SliceLeftM13_inst@seq_Nurse_SliceLeftM13_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2e20 static ??__Eseq_Nurse_SliceLeftM13_Step_inst@seq_Nurse_SliceLeftM13_Step_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2e98 static ??__Eseq_Nurse_SliceRightM13_inst@seq_Nurse_SliceRightM13_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2f10 static ??__Eseq_Nurse_SliceRightM13_Step_inst@seq_Nurse_SliceRightM13_Step_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c2f88 static ??__Eseq_Nurse_LungeM13_inst@seq_Nurse_LungeM13_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb158 static ??__Fseq_Nurse_SliceLeft_inst@seq_Nurse_SliceLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb1b0 static ??__Fseq_Nurse_SliceLeft_Trans_inst@seq_Nurse_SliceLeft_Trans_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb208 static ??__Fseq_Nurse_SliceLeft_Step_inst@seq_Nurse_SliceLeft_Step_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb260 static ??__Fseq_Nurse_SliceLeft_Rotate_inst@seq_Nurse_SliceLeft_Rotate_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb2b8 static ??__Fseq_Nurse_SliceRight_inst@seq_Nurse_SliceRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb310 static ??__Fseq_Nurse_SliceRight_Step_inst@seq_Nurse_SliceRight_Step_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb368 static ??__Fseq_Nurse_Lunge_inst@seq_Nurse_Lunge_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb3c0 static ??__Fseq_Nurse_WalkF_Attack_inst@seq_Nurse_WalkF_Attack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb418 static ??__Fseq_Nurse_WalkF_Attack2_inst@seq_Nurse_WalkF_Attack2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb470 static ??__Fseq_Nurse_WalkF_Attack3_inst@seq_Nurse_WalkF_Attack3_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb4c8 static ??__Fseq_Nurse_WalkF_Attack4_inst@seq_Nurse_WalkF_Attack4_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb520 static ??__Fseq_Nurse_WalkF_Attack5_inst@seq_Nurse_WalkF_Attack5_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb578 static ??__Fseq_Nurse_WalkF_Attack6_inst@seq_Nurse_WalkF_Attack6_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb5d0 static ??__Fseq_Nurse_Grapple_Attempt_inst@seq_Nurse_Grapple_Attempt_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb628 static ??__Fseq_Nurse_SliceLeftM13_inst@seq_Nurse_SliceLeftM13_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb680 static ??__Fseq_Nurse_SliceLeftM13_Step_inst@seq_Nurse_SliceLeftM13_Step_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb6d8 static ??__Fseq_Nurse_SliceRightM13_inst@seq_Nurse_SliceRightM13_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb730 static ??__Fseq_Nurse_SliceRightM13_Step_inst@seq_Nurse_SliceRightM13_Step_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb788 static ??__Fseq_Nurse_LungeM13_inst@seq_Nurse_LungeM13_namespace@@YAXXZ
