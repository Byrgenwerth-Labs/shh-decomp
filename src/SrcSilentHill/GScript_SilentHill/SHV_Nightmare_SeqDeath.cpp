// SHV_Nightmare_SeqDeath.cpp
#include "SHV_NightmareCharacter.h"

short sq_idx_Nightmare_Death;
short sq_idx_Nightmare_DeathShort;



SCRIPT_SEQUENCE(seq_Nightmare_Death, char_script_Nightmare, "Nightmare_Death", sq_idx_Nightmare_Death) // FUNCTION: SHH 0x10bc78f0 // FUNCTION: SHH360 0x82e897c0

SCRIPT_SEQUENCE_INIT(seq_Nightmare_Death) // FUNCTION: SHH 0x10bc7940 // FUNCTION: SHH360 0x82e893a0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_reaction);

	m_animName = "HitRe_Gunshot_Head";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_Death) // FUNCTION: SHH 0x10bc7980 // FUNCTION: SHH360 0x82e893d8
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc7b50 // FUNCTION: SHH360 0x82e89218
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10bc7b70 // FUNCTION: SHH360 0x82e89220
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false;
		c.CharacterBound_ResetParams();) // FUNCTION: SHH 0x10bc7b90 // FUNCTION: SHH360 0x82e89230


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),

		c.Anim_SetSpeed(0.0f, 0);
		c.SwitchState(13, false);) // FUNCTION: SHH 0x10bc7bc0 // FUNCTION: SHH360 0x82e89240








	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TFrameRangeCondition condition(0, 28, -1), ) // FUNCTION: SHH 0x10bc7c00 // FUNCTION: SHH360 0x82e89298

	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TFrameRangeCondition condition(30, 87, -1), ) // FUNCTION: SHH 0x10bc7c20 // FUNCTION: SHH360 0x82e892a0
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TFrameRangeCondition condition(88, 88, 0),

		c.Anim_SetSpeed(0.0f, 0);
		c.SwitchState(13, false);) // FUNCTION: SHH 0x10bc7c40 // FUNCTION: SHH360 0x82e892a8


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_Death, char_script_Nightmare, TFrameRangeCondition condition(89, -1, -1), ) // FUNCTION: SHH 0x10bc7c80 // FUNCTION: SHH360 0x82e89300
SCRIPT_SEQUENCE_TICK(seq_Nightmare_Death, char_script_Nightmare) // FUNCTION: SHH 0x10bc7ca0 // FUNCTION: SHH360 0x82e89308

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_Death) // FUNCTION: SHH360 0x82e896b8




SCRIPT_SEQUENCE(seq_Nightmare_DeathShort, char_script_Nightmare, "Nightmare_DeathShort", sq_idx_Nightmare_DeathShort) // FUNCTION: SHH 0x10bc7cd0 // FUNCTION: SHH360 0x82e89708

SCRIPT_SEQUENCE_INIT(seq_Nightmare_DeathShort) // FUNCTION: SHH 0x10bc7d20 // FUNCTION: SHH360 0x82e89590
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_reaction);

	m_animName = "HitRe_Gunshot_Head";

SCRIPT_SEQUENCE_EVENTS(seq_Nightmare_DeathShort) // FUNCTION: SHH 0x10bc7d60 // FUNCTION: SHH360 0x82e895c8
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_DeathShort, char_script_Nightmare, TDummyCondition condition, ) // FUNCTION: SHH 0x10bc7e40 // FUNCTION: SHH360 0x82e89310
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_DeathShort, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10bc7e60 // FUNCTION: SHH360 0x82e89318
	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_DeathShort, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false;
		c.CharacterBound_ResetParams();) // FUNCTION: SHH 0x10bc7e80 // FUNCTION: SHH360 0x82e89328


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_DeathShort, char_script_Nightmare, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),

		c.Anim_SetSpeed(0.0f, 0);
		c.SwitchState(13, false);) // FUNCTION: SHH 0x10bc7eb0 // FUNCTION: SHH360 0x82e89338


	SCRIPT_SEQUENCE_EVENT(seq_Nightmare_DeathShort, char_script_Nightmare, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10bc7ef0 // FUNCTION: SHH360 0x82e89390
SCRIPT_SEQUENCE_TICK(seq_Nightmare_DeathShort, char_script_Nightmare) // FUNCTION: SHH 0x10bc7f10 // FUNCTION: SHH360 0x82e89398

SCRIPT_SEQUENCE_INSTANCE(seq_Nightmare_DeathShort) // FUNCTION: SHH360 0x82e89770

// FUNCTION: SHH360 0x831e4078 static ??__Eseq_Nightmare_Death_inst@seq_Nightmare_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e40f0 static ??__Eseq_Nightmare_DeathShort_inst@seq_Nightmare_DeathShort_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313a40 static ??__Fseq_Nightmare_Death_inst@seq_Nightmare_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x83313a98 static ??__Fseq_Nightmare_DeathShort_inst@seq_Nightmare_DeathShort_namespace@@YAXXZ
