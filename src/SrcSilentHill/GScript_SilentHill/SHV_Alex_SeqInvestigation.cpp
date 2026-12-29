// SHV_Alex_SeqInvestigation.cpp
#include "SHV_AlexCharacter.h"





short sq_idx_Alex_Investigation_Enter_WorkBench;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_WorkBench, char_script_Alex, "Alex_Investigation_Enter_WorkBench", sq_idx_Alex_Investigation_Enter_WorkBench) // FUNCTION: SHH 0x108f66e0 // FUNCTION: SHH360 0x82c8b780

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_WorkBench) // FUNCTION: SHH 0x108f6730 // FUNCTION: SHH360 0x82c89d18
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);



	m_animName = "INV_WorkBench_Neutral_Idle_v2, INV_WorkBench_13_PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 5;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 5;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_WorkBench) // FUNCTION: SHH 0x108f67b0 // FUNCTION: SHH360 0x82c89d78
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WorkBench, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f6870 // FUNCTION: SHH360 0x82c894f8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WorkBench, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetupNPoseBlendRatios(0.0f, 0.0f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(18, 0);) // FUNCTION: SHH 0x108f6890 // FUNCTION: SHH360 0x82c89500







	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WorkBench, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f68e0 // FUNCTION: SHH360 0x82c89560
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WorkBench, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f6900 // FUNCTION: SHH360 0x82c89568
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_WorkBench, char_script_Alex) // FUNCTION: SHH 0x108f6920 // FUNCTION: SHH360 0x82c89570

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_WorkBench) // FUNCTION: SHH360 0x82c8add8






short sq_idx_Alex_Investigation_Enter_Desk_Slider_Puzzle;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle, char_script_Alex, "Alex_Investigation_Enter_Desk_Slider_Puzzle", sq_idx_Alex_Investigation_Enter_Desk_Slider_Puzzle) // FUNCTION: SHH 0x108f6950 // FUNCTION: SHH360 0x82c8ae28

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle) // FUNCTION: SHH 0x108f69a0 // FUNCTION: SHH360 0x82c89e50
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);



	m_animName = "INV_WorkBench_Neutral_Idle_v2, INV_WorkBench_13_PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 5;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 5;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle) // FUNCTION: SHH 0x108f6a20 // FUNCTION: SHH360 0x82c89eb0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f6ae0 // FUNCTION: SHH360 0x82c89578
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(30.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, -0.6f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(18, 0);) // FUNCTION: SHH 0x108f6b00 // FUNCTION: SHH360 0x82c89580








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f6b70 // FUNCTION: SHH360 0x82c89608
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f6b90 // FUNCTION: SHH360 0x82c89610
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle, char_script_Alex) // FUNCTION: SHH 0x108f6bb0 // FUNCTION: SHH360 0x82c89618

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle) // FUNCTION: SHH360 0x82c8ae90






short sq_idx_Alex_Investigation_Enter_ToiletTub;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_ToiletTub, char_script_Alex, "Alex_Investigation_Enter_ToiletTub", sq_idx_Alex_Investigation_Enter_ToiletTub) // FUNCTION: SHH 0x108f6be0 // FUNCTION: SHH360 0x82c8aee0

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_ToiletTub) // FUNCTION: SHH 0x108f6c30 // FUNCTION: SHH360 0x82c89f88
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);

	m_animName = "inv_toilettub_neutral_idle, INV_Toilet_9_PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_ToiletTub) // FUNCTION: SHH 0x108f6ca0 // FUNCTION: SHH360 0x82c89fd0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_ToiletTub, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f6d60 // FUNCTION: SHH360 0x82c89620
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_ToiletTub, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.InvestigationCamera_SetFOV(40.0f, 0.0f);
		c.SetupNPoseBlendRatios(0.0f, 0.0f);

		c.UpdateBlendRatio(0, 1.0f);) // FUNCTION: SHH 0x108f6d80 // FUNCTION: SHH360 0x82c89628


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_ToiletTub, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f6de0 // FUNCTION: SHH360 0x82c89698
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_ToiletTub, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f6e00 // FUNCTION: SHH360 0x82c896a0
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_ToiletTub, char_script_Alex) // FUNCTION: SHH 0x108f6e20 // FUNCTION: SHH360 0x82c896a8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_ToiletTub) // FUNCTION: SHH360 0x82c8af48





short sq_idx_Alex_Investigation_Enter_Keypad_Standing;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_Keypad_Standing, char_script_Alex, "Alex_Investigation_Enter_Keypad_Standing", sq_idx_Alex_Investigation_Enter_Keypad_Standing) // FUNCTION: SHH 0x108f6e50 // FUNCTION: SHH360 0x82c8af98

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_Keypad_Standing) // FUNCTION: SHH 0x108f6ea0 // FUNCTION: SHH360 0x82c8a0a8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "INV_KeyPad_Idle, INV_KeyPad_9_PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_Keypad_Standing) // FUNCTION: SHH 0x108f6f20 // FUNCTION: SHH360 0x82c8a108
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Keypad_Standing, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f6fe0 // FUNCTION: SHH360 0x82c896b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Keypad_Standing, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(30.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, 0.0f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(16, 0);) // FUNCTION: SHH 0x108f7000 // FUNCTION: SHH360 0x82c896b8








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Keypad_Standing, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f7060 // FUNCTION: SHH360 0x82c89738
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Keypad_Standing, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f7080 // FUNCTION: SHH360 0x82c89740
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_Keypad_Standing, char_script_Alex) // FUNCTION: SHH 0x108f70a0 // FUNCTION: SHH360 0x82c89748

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_Keypad_Standing) // FUNCTION: SHH360 0x82c8b000






short sq_idx_Alex_Investigation_Enter_XRay_Standing;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_XRay_Standing, char_script_Alex, "Alex_Investigation_Enter_XRay_Standing", sq_idx_Alex_Investigation_Enter_XRay_Standing) // FUNCTION: SHH 0x108f70d0 // FUNCTION: SHH360 0x82c8b050

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_XRay_Standing) // FUNCTION: SHH 0x108f7120 // FUNCTION: SHH360 0x82c8a1e0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "INV_Xray_Idle, INV_Xray_blend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_XRay_Standing) // FUNCTION: SHH 0x108f7190 // FUNCTION: SHH360 0x82c8a230
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_XRay_Standing, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f7250 // FUNCTION: SHH360 0x82c89750
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_XRay_Standing, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.SetupNPoseBlendRatios(0.0f, 0.0f);
		c.UpdateBlendRatio(0, 1.0f);) // FUNCTION: SHH 0x108f7270 // FUNCTION: SHH360 0x82c89758




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_XRay_Standing, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f72b0 // FUNCTION: SHH360 0x82c897a8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_XRay_Standing, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f72d0 // FUNCTION: SHH360 0x82c897b0
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_XRay_Standing, char_script_Alex) // FUNCTION: SHH 0x108f72f0 // FUNCTION: SHH360 0x82c897b8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_XRay_Standing) // FUNCTION: SHH360 0x82c8b0b8





short sq_idx_Alex_Investigation_Enter_CoffinPuzzle;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_CoffinPuzzle, char_script_Alex, "Alex_Investigation_Enter_CoffinPuzzle", sq_idx_Alex_Investigation_Enter_CoffinPuzzle) // FUNCTION: SHH 0x108f7320 // FUNCTION: SHH360 0x82c8b108

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_CoffinPuzzle) // FUNCTION: SHH 0x108f7370 // FUNCTION: SHH360 0x82c8a308
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);

	m_animName = "inv_coffinpuzzle_idle, inv_coffinpuzzle_9pointblend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_CoffinPuzzle) // FUNCTION: SHH 0x108f73e0 // FUNCTION: SHH360 0x82c8a350
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_CoffinPuzzle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f74a0 // FUNCTION: SHH360 0x82c897c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_CoffinPuzzle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(45.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, 0.0f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(18, 0);) // FUNCTION: SHH 0x108f74c0 // FUNCTION: SHH360 0x82c897c8








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_CoffinPuzzle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f7520 // FUNCTION: SHH360 0x82c89848
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_CoffinPuzzle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f7540 // FUNCTION: SHH360 0x82c89850
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_CoffinPuzzle, char_script_Alex) // FUNCTION: SHH 0x108f7560 // FUNCTION: SHH360 0x82c89858

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_CoffinPuzzle) // FUNCTION: SHH360 0x82c8b170






short sq_idx_Alex_Investigation_Enter_Bookshelf;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_Bookshelf, char_script_Alex, "Alex_Investigation_Enter_Bookshelf", sq_idx_Alex_Investigation_Enter_Bookshelf) // FUNCTION: SHH 0x108f7590 // FUNCTION: SHH360 0x82c8b1c0

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_Bookshelf) // FUNCTION: SHH 0x108f75e0 // FUNCTION: SHH360 0x82c8a428
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "INV_BookShelf_Idle, INV_BookShelf_9PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_Bookshelf) // FUNCTION: SHH 0x108f7660 // FUNCTION: SHH360 0x82c8a488
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Bookshelf, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f7720 // FUNCTION: SHH360 0x82c89860
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Bookshelf, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetupNPoseBlendRatios(0.0f, 0.0f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(18, 0);) // FUNCTION: SHH 0x108f7740 // FUNCTION: SHH360 0x82c89868







	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Bookshelf, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f7790 // FUNCTION: SHH360 0x82c898c8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Bookshelf, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f77b0 // FUNCTION: SHH360 0x82c898d0
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_Bookshelf, char_script_Alex) // FUNCTION: SHH 0x108f77d0 // FUNCTION: SHH360 0x82c898d8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_Bookshelf) // FUNCTION: SHH360 0x82c8b228





short sq_idx_Alex_Investigation_Enter_FoundCross;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_FoundCross, char_script_Alex, "Alex_Investigation_Enter_FoundCross", sq_idx_Alex_Investigation_Enter_FoundCross) // FUNCTION: SHH 0x108f7800 // FUNCTION: SHH360 0x82c8b278

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_FoundCross) // FUNCTION: SHH 0x108f7850 // FUNCTION: SHH360 0x82c8a560
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "INV_BookShelf_Idle, INV_BookShelf_9PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_FoundCross) // FUNCTION: SHH 0x108f78d0 // FUNCTION: SHH360 0x82c8a5c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_FoundCross, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f7990 // FUNCTION: SHH360 0x82c898e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_FoundCross, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(80.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, 0.0f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(16, 0);) // FUNCTION: SHH 0x108f79b0 // FUNCTION: SHH360 0x82c898e8








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_FoundCross, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f7a10 // FUNCTION: SHH360 0x82c89968
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_FoundCross, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f7a30 // FUNCTION: SHH360 0x82c89970
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_FoundCross, char_script_Alex) // FUNCTION: SHH 0x108f7a50 // FUNCTION: SHH360 0x82c89978

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_FoundCross) // FUNCTION: SHH360 0x82c8b2e0





short sq_idx_Alex_Investigation_Enter_IronCurtain;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_IronCurtain, char_script_Alex, "Alex_Investigation_Enter_IronCurtain", sq_idx_Alex_Investigation_Enter_IronCurtain) // FUNCTION: SHH 0x108f7a80 // FUNCTION: SHH360 0x82c8b330

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_IronCurtain) // FUNCTION: SHH 0x108f7ad0 // FUNCTION: SHH360 0x82c8a698
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "inv_coffinpuzzle_idle, inv_coffinpuzzle_9pointblend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_IronCurtain) // FUNCTION: SHH 0x108f7b50 // FUNCTION: SHH360 0x82c8a6f8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_IronCurtain, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f7c10 // FUNCTION: SHH360 0x82c89980
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_IronCurtain, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(80.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, -0.6f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(17, 0);) // FUNCTION: SHH 0x108f7c30 // FUNCTION: SHH360 0x82c89988








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_IronCurtain, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f7ca0 // FUNCTION: SHH360 0x82c89a10
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_IronCurtain, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f7cc0 // FUNCTION: SHH360 0x82c89a18
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_IronCurtain, char_script_Alex) // FUNCTION: SHH 0x108f7ce0 // FUNCTION: SHH360 0x82c89a20

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_IronCurtain) // FUNCTION: SHH360 0x82c8b398







short sq_idx_Alex_Investigation_Enter_Table;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_Table, char_script_Alex, "Alex_Investigation_Enter_Table", sq_idx_Alex_Investigation_Enter_Table) // FUNCTION: SHH 0x108f7d10 // FUNCTION: SHH360 0x82c8b3e8

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_Table) // FUNCTION: SHH 0x108f7d60 // FUNCTION: SHH360 0x82c8a7d0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "INV_WorkBench_Neutral_Idle_v2, INV_WorkBench_13_PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_Table) // FUNCTION: SHH 0x108f7de0 // FUNCTION: SHH360 0x82c8a830
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Table, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f7ea0 // FUNCTION: SHH360 0x82c89a28
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Table, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(30.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, 0.0f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(16, 0);) // FUNCTION: SHH 0x108f7ec0 // FUNCTION: SHH360 0x82c89a30








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Table, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f7f20 // FUNCTION: SHH360 0x82c89ab0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Table, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f7f40 // FUNCTION: SHH360 0x82c89ab8
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_Table, char_script_Alex) // FUNCTION: SHH 0x108f7f60 // FUNCTION: SHH360 0x82c89ac0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_Table) // FUNCTION: SHH360 0x82c8b450







short sq_idx_Alex_Investigation_Enter_WallLook;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_WallLook, char_script_Alex, "Alex_Investigation_Enter_WallLook", sq_idx_Alex_Investigation_Enter_WallLook) // FUNCTION: SHH 0x108f7f90 // FUNCTION: SHH360 0x82c8b4a0

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_WallLook) // FUNCTION: SHH 0x108f7fe0 // FUNCTION: SHH360 0x82c8a908
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "INV_Xray_Idle, INV_Xray_blend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_WallLook) // FUNCTION: SHH 0x108f8060 // FUNCTION: SHH360 0x82c8a968
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WallLook, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f8120 // FUNCTION: SHH360 0x82c89ac8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WallLook, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(80.0f, 0.1f); c.SetupNPoseBlendRatios(0.0f, 0.5f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(17, 0);) // FUNCTION: SHH 0x108f8140 // FUNCTION: SHH360 0x82c89ad0








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WallLook, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f81b0 // FUNCTION: SHH360 0x82c89b50
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WallLook, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f81d0 // FUNCTION: SHH360 0x82c89b58
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_WallLook, char_script_Alex) // FUNCTION: SHH 0x108f81f0 // FUNCTION: SHH360 0x82c89b60

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_WallLook) // FUNCTION: SHH360 0x82c8b508





short sq_idx_Alex_Investigation_Enter_KnifeBench;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_KnifeBench, char_script_Alex, "Alex_Investigation_Enter_KnifeBench", sq_idx_Alex_Investigation_Enter_KnifeBench) // FUNCTION: SHH 0x108f8220 // FUNCTION: SHH360 0x82c8b558

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_KnifeBench) // FUNCTION: SHH 0x108f8270 // FUNCTION: SHH360 0x82c8aa40
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);



	m_animName = "INV_WorkBench_Neutral_Idle_v2, INV_WorkBench_13_PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 5;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 5;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_KnifeBench) // FUNCTION: SHH 0x108f82f0 // FUNCTION: SHH360 0x82c8aaa0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f83b0 // FUNCTION: SHH360 0x82c89b68
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.SetupNPoseBlendRatios(0.0f, 0.0f);
		c.UpdateBlendRatio(0, 1.0f);) // FUNCTION: SHH 0x108f83d0 // FUNCTION: SHH360 0x82c89b70




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f8410 // FUNCTION: SHH360 0x82c89bc0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f8430 // FUNCTION: SHH360 0x82c89bc8
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_KnifeBench, char_script_Alex) // FUNCTION: SHH 0x108f8450 // FUNCTION: SHH360 0x82c89bd0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_KnifeBench) // FUNCTION: SHH360 0x82c8b5c0







short sq_idx_Alex_Investigation_Enter_KnifeBench2;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_KnifeBench2, char_script_Alex, "Alex_Investigation_Enter_KnifeBench2", sq_idx_Alex_Investigation_Enter_KnifeBench2) // FUNCTION: SHH 0x108f8480 // FUNCTION: SHH360 0x82c8b610

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_KnifeBench2) // FUNCTION: SHH 0x108f84d0 // FUNCTION: SHH360 0x82c8ab78
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);

	m_animName = "INV_BookShelf_Idle, INV_BookShelf_9PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;



SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_KnifeBench2) // FUNCTION: SHH 0x108f8540 // FUNCTION: SHH360 0x82c8abc8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench2, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f8600 // FUNCTION: SHH360 0x82c89bd8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench2, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(60.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, -0.8f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(17, 0);) // FUNCTION: SHH 0x108f8620 // FUNCTION: SHH360 0x82c89be0








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench2, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f8690 // FUNCTION: SHH360 0x82c89c68
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench2, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f86b0 // FUNCTION: SHH360 0x82c89c70
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_KnifeBench2, char_script_Alex) // FUNCTION: SHH 0x108f86d0 // FUNCTION: SHH360 0x82c89c78

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_KnifeBench2) // FUNCTION: SHH360 0x82c8b678




short sq_idx_Alex_Investigation_Enter_WheelOfFate;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_WheelOfFate, char_script_Alex, "Alex_Investigation_Enter_WheelOfFate", sq_idx_Alex_Investigation_Enter_WheelOfFate) // FUNCTION: SHH 0x108f8700 // FUNCTION: SHH360 0x82c8b6c8

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_WheelOfFate) // FUNCTION: SHH 0x108f8750 // FUNCTION: SHH360 0x82c8aca0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "INV_BookShelf_Idle, INV_BookShelf_9PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_WheelOfFate) // FUNCTION: SHH 0x108f87d0 // FUNCTION: SHH360 0x82c8ad00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WheelOfFate, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f8890 // FUNCTION: SHH360 0x82c89c80
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WheelOfFate, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.InvestigationCamera_SetFOV(80.0f, 0.0f);
		c.SetupNPoseBlendRatios(0.0f, -0.6f);


		c.UpdateBlendRatio(0, 1.0f);) // FUNCTION: SHH 0x108f88b0 // FUNCTION: SHH360 0x82c89c88


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WheelOfFate, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f8910 // FUNCTION: SHH360 0x82c89d00
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WheelOfFate, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f8930 // FUNCTION: SHH360 0x82c89d08
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_WheelOfFate, char_script_Alex) // FUNCTION: SHH 0x108f8950 // FUNCTION: SHH360 0x82c89d10

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_WheelOfFate) // FUNCTION: SHH360 0x82c8b730

// FUNCTION: SHH360 0x831a4dc0 static ??__Eseq_Alex_Investigation_Enter_WorkBench_inst@seq_Alex_Investigation_Enter_WorkBench_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4e38 static ??__Eseq_Alex_Investigation_Enter_Desk_Slider_Puzzle_inst@seq_Alex_Investigation_Enter_Desk_Slider_Puzzle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4eb0 static ??__Eseq_Alex_Investigation_Enter_ToiletTub_inst@seq_Alex_Investigation_Enter_ToiletTub_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4f28 static ??__Eseq_Alex_Investigation_Enter_Keypad_Standing_inst@seq_Alex_Investigation_Enter_Keypad_Standing_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4fa0 static ??__Eseq_Alex_Investigation_Enter_XRay_Standing_inst@seq_Alex_Investigation_Enter_XRay_Standing_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5018 static ??__Eseq_Alex_Investigation_Enter_CoffinPuzzle_inst@seq_Alex_Investigation_Enter_CoffinPuzzle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5090 static ??__Eseq_Alex_Investigation_Enter_Bookshelf_inst@seq_Alex_Investigation_Enter_Bookshelf_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5108 static ??__Eseq_Alex_Investigation_Enter_FoundCross_inst@seq_Alex_Investigation_Enter_FoundCross_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5180 static ??__Eseq_Alex_Investigation_Enter_IronCurtain_inst@seq_Alex_Investigation_Enter_IronCurtain_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a51f8 static ??__Eseq_Alex_Investigation_Enter_Table_inst@seq_Alex_Investigation_Enter_Table_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5270 static ??__Eseq_Alex_Investigation_Enter_WallLook_inst@seq_Alex_Investigation_Enter_WallLook_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a52e8 static ??__Eseq_Alex_Investigation_Enter_KnifeBench_inst@seq_Alex_Investigation_Enter_KnifeBench_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a5360 static ??__Eseq_Alex_Investigation_Enter_KnifeBench2_inst@seq_Alex_Investigation_Enter_KnifeBench2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a53d8 static ??__Eseq_Alex_Investigation_Enter_WheelOfFate_inst@seq_Alex_Investigation_Enter_WheelOfFate_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e58d0 static ??__Fseq_Alex_Investigation_Enter_WorkBench_inst@seq_Alex_Investigation_Enter_WorkBench_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5928 static ??__Fseq_Alex_Investigation_Enter_Desk_Slider_Puzzle_inst@seq_Alex_Investigation_Enter_Desk_Slider_Puzzle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5980 static ??__Fseq_Alex_Investigation_Enter_ToiletTub_inst@seq_Alex_Investigation_Enter_ToiletTub_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e59d8 static ??__Fseq_Alex_Investigation_Enter_Keypad_Standing_inst@seq_Alex_Investigation_Enter_Keypad_Standing_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5a30 static ??__Fseq_Alex_Investigation_Enter_XRay_Standing_inst@seq_Alex_Investigation_Enter_XRay_Standing_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5a88 static ??__Fseq_Alex_Investigation_Enter_CoffinPuzzle_inst@seq_Alex_Investigation_Enter_CoffinPuzzle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5ae0 static ??__Fseq_Alex_Investigation_Enter_Bookshelf_inst@seq_Alex_Investigation_Enter_Bookshelf_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5b38 static ??__Fseq_Alex_Investigation_Enter_FoundCross_inst@seq_Alex_Investigation_Enter_FoundCross_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5b90 static ??__Fseq_Alex_Investigation_Enter_IronCurtain_inst@seq_Alex_Investigation_Enter_IronCurtain_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5be8 static ??__Fseq_Alex_Investigation_Enter_Table_inst@seq_Alex_Investigation_Enter_Table_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5c40 static ??__Fseq_Alex_Investigation_Enter_WallLook_inst@seq_Alex_Investigation_Enter_WallLook_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5c98 static ??__Fseq_Alex_Investigation_Enter_KnifeBench_inst@seq_Alex_Investigation_Enter_KnifeBench_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5cf0 static ??__Fseq_Alex_Investigation_Enter_KnifeBench2_inst@seq_Alex_Investigation_Enter_KnifeBench2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5d48 static ??__Fseq_Alex_Investigation_Enter_WheelOfFate_inst@seq_Alex_Investigation_Enter_WheelOfFate_namespace@@YAXXZ
