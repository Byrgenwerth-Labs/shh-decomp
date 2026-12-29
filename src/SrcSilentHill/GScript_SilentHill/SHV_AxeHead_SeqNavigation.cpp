// SHV_AxeHead_SeqNavigation.cpp
#include "SHV_AxeHeadCharacter.h"
#include "AutoGenCharSeq.h"
#include "../../Slayer/Standard/StdDynArray.hpp"








short sq_idx_AxeHead_Idle;
SCRIPT_SEQUENCE(seq_AxeHead_Idle, char_script_AxeHead, "AxeHead_Idle", sq_idx_AxeHead_Idle) // FUNCTION: SHH 0x1099bec0 // FUNCTION: SHH360 0x82d06f28

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Idle) // FUNCTION: SHH 0x1099bf10 // FUNCTION: SHH360 0x82d053b0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "AHD_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Idle) // FUNCTION: SHH 0x1099bf40 // FUNCTION: SHH360 0x82d053d8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099bfe0 // FUNCTION: SHH360 0x82d04f90
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099c000 // FUNCTION: SHH360 0x82d04f98


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099c030 // FUNCTION: SHH360 0x82d04fb8
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Idle, char_script_AxeHead) // FUNCTION: SHH 0x1099c050 // FUNCTION: SHH360 0x82d04fc0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Idle) // FUNCTION: SHH360 0x82d064c8



short sq_idx_AxeHead_Idle_B;
SCRIPT_SEQUENCE(seq_AxeHead_Idle_B, char_script_AxeHead, "AxeHead_Idle_B", sq_idx_AxeHead_Idle_B) // FUNCTION: SHH 0x1099c080 // FUNCTION: SHH360 0x82d06518

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Idle_B) // FUNCTION: SHH 0x1099c0d0 // FUNCTION: SHH360 0x82d05498
	m_defaultCategory.Set(_sqcat_fullycommitted);



	m_animName = "AHD_Idle_V2";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Idle_B) // FUNCTION: SHH 0x1099c100 // FUNCTION: SHH360 0x82d054b8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_B, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099c1c0 // FUNCTION: SHH360 0x82d04fc8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_B, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099c1e0 // FUNCTION: SHH360 0x82d04fd0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_B, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099c210 // FUNCTION: SHH360 0x82d04ff0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_B, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099c240 // FUNCTION: SHH360 0x82d05000
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Idle_B, char_script_AxeHead) // FUNCTION: SHH 0x1099c260 // FUNCTION: SHH360 0x82d05008

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Idle_B) // FUNCTION: SHH360 0x82d06580



short sq_idx_AxeHead_Idle_C;
SCRIPT_SEQUENCE(seq_AxeHead_Idle_C, char_script_AxeHead, "AxeHead_Idle_C", sq_idx_AxeHead_Idle_C) // FUNCTION: SHH 0x1099c290 // FUNCTION: SHH360 0x82d065d0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Idle_C) // FUNCTION: SHH 0x1099c2e0 // FUNCTION: SHH360 0x82d05590
	m_defaultCategory.Set(_sqcat_fullycommitted);



	m_animName = "AHD_Idle_V3";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Idle_C) // FUNCTION: SHH 0x1099c310 // FUNCTION: SHH360 0x82d055b0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_C, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099c3d0 // FUNCTION: SHH360 0x82d05010
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_C, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099c3f0 // FUNCTION: SHH360 0x82d05018


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_C, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099c420 // FUNCTION: SHH360 0x82d05038


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Idle_C, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099c450 // FUNCTION: SHH360 0x82d05048
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Idle_C, char_script_AxeHead) // FUNCTION: SHH 0x1099c470 // FUNCTION: SHH360 0x82d05050

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Idle_C) // FUNCTION: SHH360 0x82d06638




short sq_idx_AxeHead_WalkF_1;
SCRIPT_SEQUENCE(seq_AxeHead_WalkF_1, char_script_AxeHead, "AxeHead_WalkF_1", sq_idx_AxeHead_WalkF_1) // FUNCTION: SHH 0x1099c4a0 // FUNCTION: SHH360 0x82d06688

SCRIPT_SEQUENCE_INIT(seq_AxeHead_WalkF_1) // FUNCTION: SHH 0x1099c4f0 // FUNCTION: SHH360 0x82d05688
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_WalkF";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_WalkF_1) // FUNCTION: SHH 0x1099c530 // FUNCTION: SHH360 0x82d06168
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_1, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099c5f0 // FUNCTION: SHH360 0x82d05058
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_1, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099c610 // FUNCTION: SHH360 0x82d05060


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_1, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), short sWalk = sq_idx_AxeHead_WalkF_1; if (c.Nav_SelectWalkSequence(sWalk) && !c.IsCurSequence(sWalk)) { c.Blend(sWalk, 0, 15, false); }) // FUNCTION: SHH 0x1099c640 // FUNCTION: SHH360 0x82d05f48




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_1, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099c6b0 // FUNCTION: SHH360 0x82d05080
SCRIPT_SEQUENCE_TICK(seq_AxeHead_WalkF_1, char_script_AxeHead) // FUNCTION: SHH 0x1099c6d0 // FUNCTION: SHH360 0x82d05088

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_WalkF_1) // FUNCTION: SHH360 0x82d066f0



short sq_idx_AxeHead_WalkF_2;
SCRIPT_SEQUENCE(seq_AxeHead_WalkF_2, char_script_AxeHead, "AxeHead_WalkF_2", sq_idx_AxeHead_WalkF_2) // FUNCTION: SHH 0x1099c700 // FUNCTION: SHH360 0x82d06740

SCRIPT_SEQUENCE_INIT(seq_AxeHead_WalkF_2) // FUNCTION: SHH 0x1099c750 // FUNCTION: SHH360 0x82d056c0
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_WalkF_v2";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_WalkF_2) // FUNCTION: SHH 0x1099c790 // FUNCTION: SHH360 0x82d06240
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_2, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099c850 // FUNCTION: SHH360 0x82d05090
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_2, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099c870 // FUNCTION: SHH360 0x82d05098


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_2, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), short sWalk = sq_idx_AxeHead_WalkF_1; if (c.Nav_SelectWalkSequence(sWalk) && !c.IsCurSequence(sWalk)) { c.Blend(sWalk, 0, 15, false); }) // FUNCTION: SHH 0x1099c8a0 // FUNCTION: SHH360 0x82d05fd0




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_2, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099c910 // FUNCTION: SHH360 0x82d050b8
SCRIPT_SEQUENCE_TICK(seq_AxeHead_WalkF_2, char_script_AxeHead) // FUNCTION: SHH 0x1099c930 // FUNCTION: SHH360 0x82d050c0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_WalkF_2) // FUNCTION: SHH360 0x82d067a8



short sq_idx_AxeHead_WalkF_3;
SCRIPT_SEQUENCE(seq_AxeHead_WalkF_3, char_script_AxeHead, "AxeHead_WalkF_3", sq_idx_AxeHead_WalkF_3) // FUNCTION: SHH 0x1099c960 // FUNCTION: SHH360 0x82d067f8

SCRIPT_SEQUENCE_INIT(seq_AxeHead_WalkF_3) // FUNCTION: SHH 0x1099c9b0 // FUNCTION: SHH360 0x82d056f8
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_WalkF_v3";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_WalkF_3) // FUNCTION: SHH 0x1099c9f0 // FUNCTION: SHH360 0x82d06318
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_3, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099cab0 // FUNCTION: SHH360 0x82d050c8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_3, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099cad0 // FUNCTION: SHH360 0x82d050d0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_3, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), short sWalk = sq_idx_AxeHead_WalkF_1; if (c.Nav_SelectWalkSequence(sWalk) && !c.IsCurSequence(sWalk)) { c.Blend(sWalk, 0, 15, false); }) // FUNCTION: SHH 0x1099cb00 // FUNCTION: SHH360 0x82d06058




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_3, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099cb70 // FUNCTION: SHH360 0x82d050f0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_WalkF_3, char_script_AxeHead) // FUNCTION: SHH 0x1099cb90 // FUNCTION: SHH360 0x82d050f8

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_WalkF_3) // FUNCTION: SHH360 0x82d06860



short sq_idx_AxeHead_WalkF_4;
SCRIPT_SEQUENCE(seq_AxeHead_WalkF_4, char_script_AxeHead, "AxeHead_WalkF_4", sq_idx_AxeHead_WalkF_4) // FUNCTION: SHH 0x1099cbc0 // FUNCTION: SHH360 0x82d068b0

SCRIPT_SEQUENCE_INIT(seq_AxeHead_WalkF_4) // FUNCTION: SHH 0x1099cc10 // FUNCTION: SHH360 0x82d05730
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_WalkF_v4";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_WalkF_4) // FUNCTION: SHH 0x1099cc50 // FUNCTION: SHH360 0x82d063f0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_4, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099cd10 // FUNCTION: SHH360 0x82d05100
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_4, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099cd30 // FUNCTION: SHH360 0x82d05108


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_4, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), short sWalk = sq_idx_AxeHead_WalkF_1; if (c.Nav_SelectWalkSequence(sWalk) && !c.IsCurSequence(sWalk)) { c.Blend(sWalk, 0, 15, false); }) // FUNCTION: SHH 0x1099cd60 // FUNCTION: SHH360 0x82d060e0




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_WalkF_4, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099cdd0 // FUNCTION: SHH360 0x82d05128
SCRIPT_SEQUENCE_TICK(seq_AxeHead_WalkF_4, char_script_AxeHead) // FUNCTION: SHH 0x1099cdf0 // FUNCTION: SHH360 0x82d05130

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_WalkF_4) // FUNCTION: SHH360 0x82d06918



short sq_idx_AxeHead_RunF;
SCRIPT_SEQUENCE(seq_AxeHead_RunF, char_script_AxeHead, "AxeHead_RunF", sq_idx_AxeHead_RunF) // FUNCTION: SHH 0x1099ce20 // FUNCTION: SHH360 0x82d06968

SCRIPT_SEQUENCE_INIT(seq_AxeHead_RunF) // FUNCTION: SHH 0x1099ce70 // FUNCTION: SHH360 0x82d05768
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_RunF";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_RunF) // FUNCTION: SHH 0x1099ceb0 // FUNCTION: SHH360 0x82d057a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_RunF, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099cf50 // FUNCTION: SHH360 0x82d05138
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_RunF, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099cf70 // FUNCTION: SHH360 0x82d05140


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_RunF, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099cfa0 // FUNCTION: SHH360 0x82d05160
SCRIPT_SEQUENCE_TICK(seq_AxeHead_RunF, char_script_AxeHead) // FUNCTION: SHH 0x1099cfc0 // FUNCTION: SHH360 0x82d05168

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_RunF) // FUNCTION: SHH360 0x82d069d0




short sq_idx_AxeHead_Omni_Walk;
SCRIPT_SEQUENCE(seq_AxeHead_Omni_Walk, char_script_AxeHead, "AxeHead_Omni_Walk", sq_idx_AxeHead_Omni_Walk) // FUNCTION: SHH 0x1099cff0 // FUNCTION: SHH360 0x82d06a20

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Omni_Walk) // FUNCTION: SHH 0x1099d040 // FUNCTION: SHH360 0x82d05860
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_WalkF, AHD_TurnR90, AHD_WalkB, AHD_TurnL90, AHD_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Omni_Walk) // FUNCTION: SHH 0x1099d090 // FUNCTION: SHH360 0x82d058a0

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Walk, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099d130 // FUNCTION: SHH360 0x82d05170
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Walk, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099d150 // FUNCTION: SHH360 0x82d05178


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Walk, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099d180 // FUNCTION: SHH360 0x82d05198
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Omni_Walk, char_script_AxeHead) // FUNCTION: SHH 0x1099d1a0 // FUNCTION: SHH360 0x82d051a0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Omni_Walk) // FUNCTION: SHH360 0x82d06a88



short sq_idx_AxeHead_Omni_Run;
SCRIPT_SEQUENCE(seq_AxeHead_Omni_Run, char_script_AxeHead, "AxeHead_Omni_Run", sq_idx_AxeHead_Omni_Run) // FUNCTION: SHH 0x1099d1d0 // FUNCTION: SHH360 0x82d06ad8

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Omni_Run) // FUNCTION: SHH 0x1099d220 // FUNCTION: SHH360 0x82d05960
	m_defaultCategory.Set(_sqcat_walk);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_RunF, AHD_RunF, AHD_RunF, AHD_RunF, AHD_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Omni_Run) // FUNCTION: SHH 0x1099d270 // FUNCTION: SHH360 0x82d059a0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Run, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099d330 // FUNCTION: SHH360 0x82d051a8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Run, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBH", 0, true, true, 0);) // FUNCTION: SHH 0x1099d350 // FUNCTION: SHH360 0x82d051b0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Run, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x1099d380 // FUNCTION: SHH360 0x82d051d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Run, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099d3a0 // FUNCTION: SHH360 0x82d051d8
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Omni_Run, char_script_AxeHead) // FUNCTION: SHH 0x1099d3c0 // FUNCTION: SHH360 0x82d051e0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Omni_Run) // FUNCTION: SHH360 0x82d06b40




short sq_idx_AxeHead_TurnL;
SCRIPT_SEQUENCE(seq_AxeHead_TurnL, char_script_AxeHead, "AxeHead_TurnL", sq_idx_AxeHead_TurnL) // FUNCTION: SHH 0x1099d3f0 // FUNCTION: SHH360 0x82d06b90

SCRIPT_SEQUENCE_INIT(seq_AxeHead_TurnL) // FUNCTION: SHH 0x1099d440 // FUNCTION: SHH360 0x82d05a78
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "AHD_TurnL90";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_TurnL) // FUNCTION: SHH 0x1099d470 // FUNCTION: SHH360 0x82d05a98

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099d510 // FUNCTION: SHH360 0x82d051e8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099d530 // FUNCTION: SHH360 0x82d051f0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099d560 // FUNCTION: SHH360 0x82d05210
SCRIPT_SEQUENCE_TICK(seq_AxeHead_TurnL, char_script_AxeHead) // FUNCTION: SHH 0x1099d580 // FUNCTION: SHH360 0x82d05218

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_TurnL) // FUNCTION: SHH360 0x82d06bf8



short sq_idx_AxeHead_TurnR;
SCRIPT_SEQUENCE(seq_AxeHead_TurnR, char_script_AxeHead, "AxeHead_TurnR", sq_idx_AxeHead_TurnR) // FUNCTION: SHH 0x1099d5b0 // FUNCTION: SHH360 0x82d06c48

SCRIPT_SEQUENCE_INIT(seq_AxeHead_TurnR) // FUNCTION: SHH 0x1099d600 // FUNCTION: SHH360 0x82d05b58
	m_defaultCategory.Set(_sqcat_idle);

	m_animName = "AHD_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_TurnR) // FUNCTION: SHH 0x1099d630 // FUNCTION: SHH360 0x82d05b78

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099d6d0 // FUNCTION: SHH360 0x82d05220
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099d6f0 // FUNCTION: SHH360 0x82d05228


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099d720 // FUNCTION: SHH360 0x82d05248
SCRIPT_SEQUENCE_TICK(seq_AxeHead_TurnR, char_script_AxeHead) // FUNCTION: SHH 0x1099d740 // FUNCTION: SHH360 0x82d05250

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_TurnR) // FUNCTION: SHH360 0x82d06cb0



short sq_idx_AxeHead_TurnL_Stalk;
SCRIPT_SEQUENCE(seq_AxeHead_TurnL_Stalk, char_script_AxeHead, "AxeHead_TurnL_Stalk", sq_idx_AxeHead_TurnL_Stalk) // FUNCTION: SHH 0x1099d770 // FUNCTION: SHH360 0x82d06d00

SCRIPT_SEQUENCE_INIT(seq_AxeHead_TurnL_Stalk) // FUNCTION: SHH 0x1099d7c0 // FUNCTION: SHH360 0x82d05c38
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_TurnL90";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_TurnL_Stalk) // FUNCTION: SHH 0x1099d800 // FUNCTION: SHH360 0x82d05c70
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL_Stalk, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099d8c0 // FUNCTION: SHH360 0x82d05258
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL_Stalk, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1099d8e0 // FUNCTION: SHH360 0x82d05260
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL_Stalk, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1099d920 // FUNCTION: SHH360 0x82d052c0


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnL_Stalk, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099d950 // FUNCTION: SHH360 0x82d052d8
SCRIPT_SEQUENCE_TICK(seq_AxeHead_TurnL_Stalk, char_script_AxeHead) // FUNCTION: SHH 0x1099d970 // FUNCTION: SHH360 0x82d052e0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_TurnL_Stalk) // FUNCTION: SHH360 0x82d06d68



short sq_idx_AxeHead_TurnR_Stalk;
SCRIPT_SEQUENCE(seq_AxeHead_TurnR_Stalk, char_script_AxeHead, "AxeHead_TurnR_Stalk", sq_idx_AxeHead_TurnR_Stalk) // FUNCTION: SHH 0x1099d9a0 // FUNCTION: SHH360 0x82d06db8

SCRIPT_SEQUENCE_INIT(seq_AxeHead_TurnR_Stalk) // FUNCTION: SHH 0x1099d9f0 // FUNCTION: SHH360 0x82d05d48
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_smoothinterp);

	m_animName = "AHD_TurnR90";

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_TurnR_Stalk) // FUNCTION: SHH 0x1099da30 // FUNCTION: SHH360 0x82d05d80
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR_Stalk, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099daf0 // FUNCTION: SHH360 0x82d052e8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR_Stalk, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.PlayDialogLine("EBL", 0, true, true, 0);

		c.Anim_Translate(false, false, false);) // FUNCTION: SHH 0x1099db10 // FUNCTION: SHH360 0x82d052f0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR_Stalk, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Anim_Translate(true, false, false);) // FUNCTION: SHH 0x1099db50 // FUNCTION: SHH360 0x82d05350


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_TurnR_Stalk, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099db80 // FUNCTION: SHH360 0x82d05368
SCRIPT_SEQUENCE_TICK(seq_AxeHead_TurnR_Stalk, char_script_AxeHead) // FUNCTION: SHH 0x1099dba0 // FUNCTION: SHH360 0x82d05370

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_TurnR_Stalk) // FUNCTION: SHH360 0x82d06e20



short sq_idx_AxeHead_Omni_Stalk;
SCRIPT_SEQUENCE(seq_AxeHead_Omni_Stalk, char_script_AxeHead, "AxeHead_Omni_Stalk", sq_idx_AxeHead_Omni_Stalk) // FUNCTION: SHH 0x1099dbd0 // FUNCTION: SHH360 0x82d06e70

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Omni_Stalk) // FUNCTION: SHH 0x1099dc20 // FUNCTION: SHH360 0x82d05e58
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_stalk);


	m_animName = "AHD_WalkF_v3, AHD_StalkR, AHD_WalkB, AHD_StalkL, AHD_Idle";
	m_style = 7;

SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Omni_Stalk) // FUNCTION: SHH 0x1099dc60 // FUNCTION: SHH360 0x82d05e88

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Stalk, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x1099dd00 // FUNCTION: SHH360 0x82d05378
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Stalk, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBL", 0, true, true, 0);) // FUNCTION: SHH 0x1099dd20 // FUNCTION: SHH360 0x82d05380


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Omni_Stalk, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099dd50 // FUNCTION: SHH360 0x82d053a0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Omni_Stalk, char_script_AxeHead) // FUNCTION: SHH 0x1099dd70 // FUNCTION: SHH360 0x82d053a8

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Omni_Stalk) // FUNCTION: SHH360 0x82d06ed8

// FUNCTION: SHH360 0x831b6e68 static ??__Eseq_AxeHead_Idle_inst@seq_AxeHead_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6ee0 static ??__Eseq_AxeHead_Idle_B_inst@seq_AxeHead_Idle_B_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6f58 static ??__Eseq_AxeHead_Idle_C_inst@seq_AxeHead_Idle_C_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6fd0 static ??__Eseq_AxeHead_WalkF_1_inst@seq_AxeHead_WalkF_1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7048 static ??__Eseq_AxeHead_WalkF_2_inst@seq_AxeHead_WalkF_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b70c0 static ??__Eseq_AxeHead_WalkF_3_inst@seq_AxeHead_WalkF_3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7138 static ??__Eseq_AxeHead_WalkF_4_inst@seq_AxeHead_WalkF_4_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b71b0 static ??__Eseq_AxeHead_RunF_inst@seq_AxeHead_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7228 static ??__Eseq_AxeHead_Omni_Walk_inst@seq_AxeHead_Omni_Walk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b72a0 static ??__Eseq_AxeHead_Omni_Run_inst@seq_AxeHead_Omni_Run_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7318 static ??__Eseq_AxeHead_TurnL_inst@seq_AxeHead_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7390 static ??__Eseq_AxeHead_TurnR_inst@seq_AxeHead_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7408 static ??__Eseq_AxeHead_TurnL_Stalk_inst@seq_AxeHead_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b7480 static ??__Eseq_AxeHead_TurnR_Stalk_inst@seq_AxeHead_TurnR_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b74f8 static ??__Eseq_AxeHead_Omni_Stalk_inst@seq_AxeHead_Omni_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2aa0 static ??__Fseq_AxeHead_Idle_inst@seq_AxeHead_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2af8 static ??__Fseq_AxeHead_Idle_B_inst@seq_AxeHead_Idle_B_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2b50 static ??__Fseq_AxeHead_Idle_C_inst@seq_AxeHead_Idle_C_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2ba8 static ??__Fseq_AxeHead_WalkF_1_inst@seq_AxeHead_WalkF_1_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2c00 static ??__Fseq_AxeHead_WalkF_2_inst@seq_AxeHead_WalkF_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2c58 static ??__Fseq_AxeHead_WalkF_3_inst@seq_AxeHead_WalkF_3_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2cb0 static ??__Fseq_AxeHead_WalkF_4_inst@seq_AxeHead_WalkF_4_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2d08 static ??__Fseq_AxeHead_RunF_inst@seq_AxeHead_RunF_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2d60 static ??__Fseq_AxeHead_Omni_Walk_inst@seq_AxeHead_Omni_Walk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2db8 static ??__Fseq_AxeHead_Omni_Run_inst@seq_AxeHead_Omni_Run_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2e10 static ??__Fseq_AxeHead_TurnL_inst@seq_AxeHead_TurnL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2e68 static ??__Fseq_AxeHead_TurnR_inst@seq_AxeHead_TurnR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2ec0 static ??__Fseq_AxeHead_TurnL_Stalk_inst@seq_AxeHead_TurnL_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2f18 static ??__Fseq_AxeHead_TurnR_Stalk_inst@seq_AxeHead_TurnR_Stalk_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2f70 static ??__Fseq_AxeHead_Omni_Stalk_inst@seq_AxeHead_Omni_Stalk_namespace@@YAXXZ
