// SHV_Nurse_SeqGrapple.cpp
#include "SHV_NurseCharacter.h"

short sq_idx_Nurse_Grapple_GA;



SCRIPT_SEQUENCE(seq_Nurse_Grapple_GA, char_script_Nurse, "Nurse_Grapple_GA", sq_idx_Nurse_Grapple_GA) // FUNCTION: SHH 0x10a2a620 ??0seq_Nurse_Grapple_GA@seq_Nurse_Grapple_GA_namespace@@QAE@XZ // FUNCTION: SHH360 0x82d6af90

SCRIPT_SEQUENCE_INIT(seq_Nurse_Grapple_GA) // FUNCTION: SHH 0x10a2a670 ?Init@seq_Nurse_Grapple_GA@seq_Nurse_Grapple_GA_namespace@@UAEXXZ // FUNCTION: SHH360 0x82d6ae28
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);


	m_animName = "GA_NRS_StabGrapple";
	m_speed = 1.0f;
SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Grapple_GA) // FUNCTION: SHH 0x10a2a6c0 ?InitEvents@seq_Nurse_Grapple_GA@seq_Nurse_Grapple_GA_namespace@@UAEXXZ // FUNCTION: SHH360 0x82d6ae68
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_GA, char_script_Nurse, TDummyCondition condition, ) // FUNCTION: SHH 0x10a2a780 ?func@functor@?4??InitEvents@seq_Nurse_Grapple_GA@seq_Nurse_Grapple_GA_namespace@@UAEXXZ@SAXPAUTSequence@scripting@@PAUTScriptCharacter@6@@Z // FUNCTION: SHH360 0x82d6adb8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_GA, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false);) // FUNCTION: SHH 0x10a2a7a0 ?func@functor@?6??InitEvents@seq_Nurse_Grapple_GA@seq_Nurse_Grapple_GA_namespace@@UAEXXZ@SAXPAUTSequence@scripting@@PAUTScriptCharacter@6@@Z // FUNCTION: SHH360 0x82d6adc0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_GA, char_script_Nurse, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();
		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a2a7d0 ?func@functor@?8??InitEvents@seq_Nurse_Grapple_GA@seq_Nurse_Grapple_GA_namespace@@UAEXXZ@SAXPAUTSequence@scripting@@PAUTScriptCharacter@6@@Z // FUNCTION: SHH360 0x82d6add8

	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_GA, char_script_Nurse, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a2a800 ?func@functor@?L@??InitEvents@seq_Nurse_Grapple_GA@seq_Nurse_Grapple_GA_namespace@@UAEXXZ@SAXPAUTSequence@scripting@@PAUTScriptCharacter@6@@Z // FUNCTION: SHH360 0x82d6ae18
SCRIPT_SEQUENCE_TICK(seq_Nurse_Grapple_GA, char_script_Nurse) // FUNCTION: SHH 0x10a2a820 ?InternalTick@seq_Nurse_Grapple_GA@seq_Nurse_Grapple_GA_namespace@@UAEXPAUTScriptCharacter@scripting@@M@Z // FUNCTION: SHH360 0x82d6ae20

SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Grapple_GA) // FUNCTION: SHH360 0x82d6af40

// FUNCTION: SHH360 0x831c3000 static ??__Eseq_Nurse_Grapple_GA_inst@seq_Nurse_Grapple_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fb7e0 static ??__Fseq_Nurse_Grapple_GA_inst@seq_Nurse_Grapple_GA_namespace@@YAXXZ
