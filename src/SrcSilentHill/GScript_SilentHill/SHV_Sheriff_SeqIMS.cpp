// SHV_Sheriff_SeqIMS.cpp
#include "SHV_SheriffCharacter.h"

short sq_idx_IMS_Sheriff_Chair_Idle;






SCRIPT_SEQUENCE(seq_IMS_Sheriff_Chair_Idle, char_script_Sheriff, "IMS_Sheriff_Chair_Idle", sq_idx_IMS_Sheriff_Chair_Idle) // FUNCTION: SHH 0x1091f080 ??0seq_IMS_Sheriff_Chair_Idle@seq_IMS_Sheriff_Chair_Idle_namespace@@QAE@XZ // FUNCTION: SHH360 0x82ca88d0

SCRIPT_SEQUENCE_INIT(seq_IMS_Sheriff_Chair_Idle) // FUNCTION: SHH 0x1091f0d0 ?Init@seq_IMS_Sheriff_Chair_Idle@seq_IMS_Sheriff_Chair_Idle_namespace@@UAEXXZ // FUNCTION: SHH360 0x82ca87b0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Wheeler_TortureChair_Idle_Wheeler_TortureChair_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Sheriff_Chair_Idle) // FUNCTION: SHH 0x1091f100 ?InitEvents@seq_IMS_Sheriff_Chair_Idle@seq_IMS_Sheriff_Chair_Idle_namespace@@UAEXXZ // FUNCTION: SHH360 0x82ca87d8
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Sheriff_Chair_Idle, char_script_Sheriff, TDummyCondition condition, ) // FUNCTION: SHH 0x1091f180 ?func@functor@?4??InitEvents@seq_IMS_Sheriff_Chair_Idle@seq_IMS_Sheriff_Chair_Idle_namespace@@UAEXXZ@SAXPAUTSequence@scripting@@PAUTScriptCharacter@6@@Z // FUNCTION: SHH360 0x82ca8798
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Sheriff_Chair_Idle, char_script_Sheriff, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1091f1a0 ?func@functor@?6??InitEvents@seq_IMS_Sheriff_Chair_Idle@seq_IMS_Sheriff_Chair_Idle_namespace@@UAEXXZ@SAXPAUTSequence@scripting@@PAUTScriptCharacter@6@@Z // FUNCTION: SHH360 0x82ca87a0
SCRIPT_SEQUENCE_TICK(seq_IMS_Sheriff_Chair_Idle, char_script_Sheriff) // FUNCTION: SHH 0x1091f1c0 ?InternalTick@seq_IMS_Sheriff_Chair_Idle@seq_IMS_Sheriff_Chair_Idle_namespace@@UAEXPAUTScriptCharacter@scripting@@M@Z // FUNCTION: SHH360 0x82ca87a8

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Sheriff_Chair_Idle) // FUNCTION: SHH360 0x82ca8880

// FUNCTION: SHH360 0x831aa400 static ??__Eseq_IMS_Sheriff_Chair_Idle_inst@seq_IMS_Sheriff_Chair_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e9758 static ??__Fseq_IMS_Sheriff_Chair_Idle_inst@seq_IMS_Sheriff_Chair_Idle_namespace@@YAXXZ
