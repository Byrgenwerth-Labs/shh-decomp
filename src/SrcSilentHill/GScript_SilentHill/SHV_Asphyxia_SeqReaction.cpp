// SHV_Asphyxia_SeqReaction.cpp
#include "SHV_AsphyxiaCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"








short sq_idx_Asph_R1_Front;
SCRIPT_SEQUENCE(seq_Asph_R1_Front, char_script_Asphyxia, "Asph_R1_Front", sq_idx_Asph_R1_Front) // FUNCTION: SHH 0x10a85410 // FUNCTION: SHH360 0x82dacd00

SCRIPT_SEQUENCE_INIT(seq_Asph_R1_Front) // FUNCTION: SHH 0x10a85460 // FUNCTION: SHH360 0x82daba98
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_R1_Front";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_R1_Front) // FUNCTION: SHH 0x10a854a0 // FUNCTION: SHH360 0x82dabad0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Front, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a85560 // FUNCTION: SHH360 0x82dab418
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Front, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSuccessfulDodges = c.iSuccessfulDodges - 1;) // FUNCTION: SHH 0x10a85580 // FUNCTION: SHH360 0x82dab420


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Front, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bStageScream) { c.Blend(sq_idx_Asph_Taunt, 0, 10, false); } else { if (c.iSuccessfulDodges > 0) { c.Blend(sq_idx_Asph_Idle_Forced, 0, 10, false); } else { if (c.bStageMelee) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); } } }) // FUNCTION: SHH 0x10a855b0 // FUNCTION: SHH360 0x82dab430

















	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Front, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a85640 // FUNCTION: SHH360 0x82dab4b0
SCRIPT_SEQUENCE_TICK(seq_Asph_R1_Front, char_script_Asphyxia) // FUNCTION: SHH 0x10a85660 // FUNCTION: SHH360 0x82dab4b8

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R1_Front) // FUNCTION: SHH360 0x82dac638



short sq_idx_Asph_R2_Front;
SCRIPT_SEQUENCE(seq_Asph_R2_Front, char_script_Asphyxia, "Asph_R2_Front", sq_idx_Asph_R2_Front) // FUNCTION: SHH 0x10a85690 // FUNCTION: SHH360 0x82dac688

SCRIPT_SEQUENCE_INIT(seq_Asph_R2_Front) // FUNCTION: SHH 0x10a856e0 // FUNCTION: SHH360 0x82dabba8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_R2_Front";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_R2_Front) // FUNCTION: SHH 0x10a85720 // FUNCTION: SHH360 0x82dabbe0

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Front, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a857e0 // FUNCTION: SHH360 0x82dab4c0
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Front, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSuccessfulDodges = c.iSuccessfulDodges - 1;) // FUNCTION: SHH 0x10a85800 // FUNCTION: SHH360 0x82dab4c8


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Front, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bStageScream) { c.Blend(sq_idx_Asph_Taunt, 0, 10, false); } else { if (c.iSuccessfulDodges > 0) { c.Blend(sq_idx_Asph_Idle_Forced, 0, 10, false); } else { if (c.bStageMelee) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); } } }) // FUNCTION: SHH 0x10a85830 // FUNCTION: SHH360 0x82dab4d8

















	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Front, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a858c0 // FUNCTION: SHH360 0x82dab558
SCRIPT_SEQUENCE_TICK(seq_Asph_R2_Front, char_script_Asphyxia) // FUNCTION: SHH 0x10a858e0 // FUNCTION: SHH360 0x82dab560

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R2_Front) // FUNCTION: SHH360 0x82dac6f0



short sq_idx_Asph_R1_Left;
SCRIPT_SEQUENCE(seq_Asph_R1_Left, char_script_Asphyxia, "Asph_R1_Left", sq_idx_Asph_R1_Left) // FUNCTION: SHH 0x10a85910 // FUNCTION: SHH360 0x82dac740

SCRIPT_SEQUENCE_INIT(seq_Asph_R1_Left) // FUNCTION: SHH 0x10a85960 // FUNCTION: SHH360 0x82dabcb8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_R1_Left";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_R1_Left) // FUNCTION: SHH 0x10a859a0 // FUNCTION: SHH360 0x82dabcf0

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Left, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a85a60 // FUNCTION: SHH360 0x82dab568
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Left, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSuccessfulDodges = c.iSuccessfulDodges - 1;) // FUNCTION: SHH 0x10a85a80 // FUNCTION: SHH360 0x82dab570


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Left, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bStageScream) { c.Blend(sq_idx_Asph_Taunt, 0, 10, false); } else { if (c.iSuccessfulDodges > 0) { c.Blend(sq_idx_Asph_Idle_Forced, 0, 10, false); } else { if (c.bStageMelee) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); } } }) // FUNCTION: SHH 0x10a85ab0 // FUNCTION: SHH360 0x82dab580

















	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Left, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a85b40 // FUNCTION: SHH360 0x82dab600
SCRIPT_SEQUENCE_TICK(seq_Asph_R1_Left, char_script_Asphyxia) // FUNCTION: SHH 0x10a85b60 // FUNCTION: SHH360 0x82dab608

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R1_Left) // FUNCTION: SHH360 0x82dac7a8



short sq_idx_Asph_R1_Right;
SCRIPT_SEQUENCE(seq_Asph_R1_Right, char_script_Asphyxia, "Asph_R1_Right", sq_idx_Asph_R1_Right) // FUNCTION: SHH 0x10a85b90 // FUNCTION: SHH360 0x82dac7f8

SCRIPT_SEQUENCE_INIT(seq_Asph_R1_Right) // FUNCTION: SHH 0x10a85be0 // FUNCTION: SHH360 0x82dabdc8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_R1_Right";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_R1_Right) // FUNCTION: SHH 0x10a85c20 // FUNCTION: SHH360 0x82dabe00

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Right, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a85ce0 // FUNCTION: SHH360 0x82dab610
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Right, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iSuccessfulDodges = c.iSuccessfulDodges - 1;) // FUNCTION: SHH 0x10a85d00 // FUNCTION: SHH360 0x82dab618


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Right, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bStageScream) { c.Blend(sq_idx_Asph_Taunt, 0, 10, false); } else { if (c.iSuccessfulDodges > 0) { c.Blend(sq_idx_Asph_Idle_Forced, 0, 10, false); } else { if (c.bStageMelee) { c.Blend(sq_idx_Asph_Taunt2, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); } } }) // FUNCTION: SHH 0x10a85d30 // FUNCTION: SHH360 0x82dab628

















	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Right, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a85dc0 // FUNCTION: SHH360 0x82dab6a8
SCRIPT_SEQUENCE_TICK(seq_Asph_R1_Right, char_script_Asphyxia) // FUNCTION: SHH 0x10a85de0 // FUNCTION: SHH360 0x82dab6b0

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R1_Right) // FUNCTION: SHH360 0x82dac860









short sq_idx_Asph_R2_Tail;
SCRIPT_SEQUENCE(seq_Asph_R2_Tail, char_script_Asphyxia, "Asph_R2_Tail", sq_idx_Asph_R2_Tail) // FUNCTION: SHH 0x10a85e10 // FUNCTION: SHH360 0x82dac8b0

SCRIPT_SEQUENCE_INIT(seq_Asph_R2_Tail) // FUNCTION: SHH 0x10a85e60 // FUNCTION: SHH360 0x82dabed8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_R2_Tail";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_R2_Tail) // FUNCTION: SHH 0x10a85ea0 // FUNCTION: SHH360 0x82dabf10

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Tail, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a85f80 // FUNCTION: SHH360 0x82dab6b8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Tail, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.hitsToTail = c.hitsToTail + 1; c.Immunity(5, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a85fa0 // FUNCTION: SHH360 0x82dab6c0



	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Tail, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_Stunned_Loop, 0, 0, false);) // FUNCTION: SHH 0x10a85ff0 // FUNCTION: SHH360 0x82dab6f0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Tail, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a86020 // FUNCTION: SHH360 0x82dab710



	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Tail, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a86040 // FUNCTION: SHH360 0x82dab720
SCRIPT_SEQUENCE_TICK(seq_Asph_R2_Tail, char_script_Asphyxia) // FUNCTION: SHH 0x10a86060 // FUNCTION: SHH360 0x82dab728









SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R2_Tail) // FUNCTION: SHH360 0x82dac918



short sq_idx_Asph_R1_Tail;
SCRIPT_SEQUENCE(seq_Asph_R1_Tail, char_script_Asphyxia, "Asph_R1_Tail", sq_idx_Asph_R1_Tail) // FUNCTION: SHH 0x10a86090 // FUNCTION: SHH360 0x82dac968

SCRIPT_SEQUENCE_INIT(seq_Asph_R1_Tail) // FUNCTION: SHH 0x10a860e0 // FUNCTION: SHH360 0x82dac000
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Asph_R1_Tail";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Asph_R1_Tail) // FUNCTION: SHH 0x10a86120 // FUNCTION: SHH360 0x82dac038

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Tail, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a861e0 // FUNCTION: SHH360 0x82dab730
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Tail, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.hitsToTail = c.hitsToTail + 1;) // FUNCTION: SHH 0x10a86200 // FUNCTION: SHH360 0x82dab738


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Tail, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_Taunt2, 20, 20, false);) // FUNCTION: SHH 0x10a86230 // FUNCTION: SHH360 0x82dab748



	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Tail, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a86260 // FUNCTION: SHH360 0x82dab768
SCRIPT_SEQUENCE_TICK(seq_Asph_R1_Tail, char_script_Asphyxia) // FUNCTION: SHH 0x10a86280 // FUNCTION: SHH360 0x82dab770









SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R1_Tail) // FUNCTION: SHH360 0x82dac9d0


short sq_idx_Asph_Stunned_Loop;
SCRIPT_SEQUENCE(seq_Asph_Stunned_Loop, char_script_Asphyxia, "Asph_Stunned_Loop", sq_idx_Asph_Stunned_Loop) // FUNCTION: SHH 0x10a862b0 // FUNCTION: SHH360 0x82daca20

SCRIPT_SEQUENCE_INIT(seq_Asph_Stunned_Loop) // FUNCTION: SHH 0x10a86300 // FUNCTION: SHH360 0x82dac110
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_vulnerable);
	m_animName = "Asph_Stunned";
	m_speed = 1.0f;




SCRIPT_SEQUENCE_EVENTS(seq_Asph_Stunned_Loop) // FUNCTION: SHH 0x10a86350 // FUNCTION: SHH360 0x82dac158
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Stunned_Loop, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a864b0 // FUNCTION: SHH360 0x82dab778
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Stunned_Loop, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.bFinishAsphyxia = false;) // FUNCTION: SHH 0x10a864d0 // FUNCTION: SHH360 0x82dab780




	SCRIPT_SEQUENCE_EVENT(seq_Asph_Stunned_Loop, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.bFinishAsphyxia = false; c.Hud_UntriggerStrugglePrompt(); c.CurSequence_SetCategory(_sqcat_stunned, false, -1);) // FUNCTION: SHH 0x10a86510 // FUNCTION: SHH360 0x82dab7b8






	SCRIPT_SEQUENCE_EVENT(seq_Asph_Stunned_Loop, char_script_Asphyxia, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10a86550 // FUNCTION: SHH360 0x82dab808
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Stunned_Loop, char_script_Asphyxia, TFrameRangeCondition condition(5, 5, 0), ) // FUNCTION: SHH 0x10a86570 // FUNCTION: SHH360 0x82dab810
	SCRIPT_SEQUENCE_EVENT(seq_Asph_Stunned_Loop, char_script_Asphyxia, TFrameRangeCondition condition(6, -1, -1), ) // FUNCTION: SHH 0x10a86590 // FUNCTION: SHH360 0x82dab818
SCRIPT_SEQUENCE_TICK(seq_Asph_Stunned_Loop, char_script_Asphyxia) // FUNCTION: SHH 0x10a865b0 // FUNCTION: SHH360 0x82dab820
	if ((c.hitsToTail > 4 || c.Health_Critical() || c.iTotalFaceHits >= 6) && c.Target_Distance(-1, 0.0f, 0.0f, 0.0f) <= 200.0f) { c.Hud_TriggerStrugglePrompt(4); c.bFinishAsphyxia = true; } else { c.Hud_UntriggerStrugglePrompt(); c.bFinishAsphyxia = false; } c.tTicksSpentInSeq++; if ((c.tTicksSpentInSeq > 400)) { c.Blend(sq_idx_Asph_Taunt2, 20, 20, false); }


















SCRIPT_SEQUENCE_INSTANCE(seq_Asph_Stunned_Loop) // FUNCTION: SHH360 0x82daca88


short sq_idx_Asph_R1_Face;
SCRIPT_SEQUENCE(seq_Asph_R1_Face, char_script_Asphyxia, "Asph_R1_Face", sq_idx_Asph_R1_Face) // FUNCTION: SHH 0x10a86690 // FUNCTION: SHH360 0x82dacad8

SCRIPT_SEQUENCE_INIT(seq_Asph_R1_Face) // FUNCTION: SHH 0x10a866e0 // FUNCTION: SHH360 0x82dac2b0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_vulnerable);
	m_animName = "Asph_R1_Face";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Asph_R1_Face) // FUNCTION: SHH 0x10a86740 // FUNCTION: SHH360 0x82dac300

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Face, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a86800 // FUNCTION: SHH360 0x82dab920
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Face, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iFaceHits = c.iFaceHits + 1; c.iTotalFaceHits = c.iTotalFaceHits + 1;) // FUNCTION: SHH 0x10a86820 // FUNCTION: SHH360 0x82dab928



	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Face, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iFaceHits < 3) { c.Blend(sq_idx_Asph_Stunned_Loop, 0, 10, false); } else { c.Blend(sq_idx_Asph_Taunt2, 20, 20, false); c.iFaceHits = 0; }) // FUNCTION: SHH 0x10a86860 // FUNCTION: SHH360 0x82dab948










	SCRIPT_SEQUENCE_EVENT(seq_Asph_R1_Face, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a868c0 // FUNCTION: SHH360 0x82dab9c8
SCRIPT_SEQUENCE_TICK(seq_Asph_R1_Face, char_script_Asphyxia) // FUNCTION: SHH 0x10a868e0 // FUNCTION: SHH360 0x82dab9d0

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R1_Face) // FUNCTION: SHH360 0x82dacb40




short sq_idx_Asph_R_Stunned;
SCRIPT_SEQUENCE(seq_Asph_R_Stunned, char_script_Asphyxia, "Asph_R_Stunned", sq_idx_Asph_R_Stunned) // FUNCTION: SHH 0x10a86910 // FUNCTION: SHH360 0x82dacb90

SCRIPT_SEQUENCE_INIT(seq_Asph_R_Stunned) // FUNCTION: SHH 0x10a86960 // FUNCTION: SHH360 0x82dac3d8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_defaultCategory.Set(_sqcat_vulnerable);
	m_animName = "Asph_R1_Face";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Asph_R_Stunned) // FUNCTION: SHH 0x10a869c0 // FUNCTION: SHH360 0x82dac428

	SCRIPT_SEQUENCE_EVENT(seq_Asph_R_Stunned, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a86aa0 // FUNCTION: SHH360 0x82dab9d8
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R_Stunned, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a86ac0 // FUNCTION: SHH360 0x82dab9e0


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R_Stunned, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a86b00 // FUNCTION: SHH360 0x82daba08


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R_Stunned, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Asph_Stunned_Loop, 0, 10, false);) // FUNCTION: SHH 0x10a86b20 // FUNCTION: SHH360 0x82daba18


	SCRIPT_SEQUENCE_EVENT(seq_Asph_R_Stunned, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a86b50 // FUNCTION: SHH360 0x82daba38
SCRIPT_SEQUENCE_TICK(seq_Asph_R_Stunned, char_script_Asphyxia) // FUNCTION: SHH 0x10a86b70 // FUNCTION: SHH360 0x82daba40

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R_Stunned) // FUNCTION: SHH360 0x82dacbf8




short sq_idx_Asph_R2_Face;
SCRIPT_SEQUENCE(seq_Asph_R2_Face, char_script_Asphyxia, "Asph_R2_Face", sq_idx_Asph_R2_Face) // FUNCTION: SHH 0x10a86ba0 // FUNCTION: SHH360 0x82dacc48

SCRIPT_SEQUENCE_INIT(seq_Asph_R2_Face) // FUNCTION: SHH 0x10a86bf0 // FUNCTION: SHH360 0x82dac518
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_low);
	m_animName = "Asph_R2_Face";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Asph_R2_Face) // FUNCTION: SHH 0x10a86c40 // FUNCTION: SHH360 0x82dac560
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Face, char_script_Asphyxia, TDummyCondition condition, ) // FUNCTION: SHH 0x10a86d20 // FUNCTION: SHH360 0x82daba48
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Face, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iTotalFaceHits = c.iTotalFaceHits + 1;) // FUNCTION: SHH360 0x82daba50
#else
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Face, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iTotalFaceHits = c.iTotalFaceHits + 1; c.Immunity(5, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10a86d40
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Face, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);) // FUNCTION: SHH 0x10a86d90
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Face, char_script_Asphyxia, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iFaceHits = 0; c.Blend(sq_idx_Asph_Taunt2, 20, 20, false);) // FUNCTION: SHH 0x10a86db0 // FUNCTION: SHH360 0x82daba60
	SCRIPT_SEQUENCE_EVENT(seq_Asph_R2_Face, char_script_Asphyxia, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a86df0 // FUNCTION: SHH360 0x82daba88










SCRIPT_SEQUENCE_TICK(seq_Asph_R2_Face, char_script_Asphyxia) // FUNCTION: SHH 0x10a86e10 // FUNCTION: SHH360 0x82daba90

SCRIPT_SEQUENCE_INSTANCE(seq_Asph_R2_Face) // FUNCTION: SHH360 0x82daccb0

// FUNCTION: SHH360 0x831ca920 static ??__Eseq_Asph_R1_Front_inst@seq_Asph_R1_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ca998 static ??__Eseq_Asph_R2_Front_inst@seq_Asph_R2_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831caa10 static ??__Eseq_Asph_R1_Left_inst@seq_Asph_R1_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831caa88 static ??__Eseq_Asph_R1_Right_inst@seq_Asph_R1_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cab00 static ??__Eseq_Asph_R2_Tail_inst@seq_Asph_R2_Tail_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cab78 static ??__Eseq_Asph_R1_Tail_inst@seq_Asph_R1_Tail_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cabf0 static ??__Eseq_Asph_Stunned_Loop_inst@seq_Asph_Stunned_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cac68 static ??__Eseq_Asph_R1_Face_inst@seq_Asph_R1_Face_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cace0 static ??__Eseq_Asph_R_Stunned_inst@seq_Asph_R_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cad58 static ??__Eseq_Asph_R2_Face_inst@seq_Asph_R2_Face_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301020 static ??__Fseq_Asph_R1_Front_inst@seq_Asph_R1_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301078 static ??__Fseq_Asph_R2_Front_inst@seq_Asph_R2_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x833010d0 static ??__Fseq_Asph_R1_Left_inst@seq_Asph_R1_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301128 static ??__Fseq_Asph_R1_Right_inst@seq_Asph_R1_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301180 static ??__Fseq_Asph_R2_Tail_inst@seq_Asph_R2_Tail_namespace@@YAXXZ
// FUNCTION: SHH360 0x833011d8 static ??__Fseq_Asph_R1_Tail_inst@seq_Asph_R1_Tail_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301230 static ??__Fseq_Asph_Stunned_Loop_inst@seq_Asph_Stunned_Loop_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301288 static ??__Fseq_Asph_R1_Face_inst@seq_Asph_R1_Face_namespace@@YAXXZ
// FUNCTION: SHH360 0x833012e0 static ??__Fseq_Asph_R_Stunned_inst@seq_Asph_R_Stunned_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301338 static ??__Fseq_Asph_R2_Face_inst@seq_Asph_R2_Face_namespace@@YAXXZ
