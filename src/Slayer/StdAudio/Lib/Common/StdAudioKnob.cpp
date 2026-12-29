// include: c:\slayer\PC
#ifdef _XBOX
#include "Slayer/Standard/TXMLPropertyFormatter.h" // FUNCTION: SHH360 0x82bc9a50 static ValidateName
#endif
#include "../../StdAudioKnob.h"
#include <TXMLPropertyFormatter.hpp>
void StdAudio::StdAudioKnob::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c48130 // The existing XML_Attr dispatch expands differently from the retail stream helpers. // FUNCTION: SHH360 0x82bc9dc8
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Minimum", m_Min);
	f.XML_Attr("Maximum", m_Max);
	f.XML_Attr("Current", m_Current);
	f.XML_Attr("Step", m_Step);
}
#include "../../StdAudioFilter.h"



StdAudio::StdAudioKnob::StdAudioKnob() // FUNCTION: SHH 0x10c47eb0 // FUNCTION: SHH360 0x82bc9c48
{
	m_Min = 0.0f;
	m_Max = 1.0f;
	m_Target = 0.0f;
	m_Step = 0.01f;
	m_Current = 0.0f;
	m_Type = SA_ITEM_KNOB;
	m_tLastHeartbeatStep = 0.0f;
	m_Size = sizeof(StdAudioKnob);
}

StdAudio::StdAudioKnob::~StdAudioKnob() // FUNCTION: SHH 0x10c47f50 // FUNCTION: SHH360 0x82bc9a40
{

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c481c0 ??_EStdAudioKnob@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bc9cc8
// FUNCTION: SHH 0x10c48200 ??_E?$StdAudioKnobBase@M@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bc99f0

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82bc99a8 ??0?$StdAudioKnobBase@M@StdAudio@@QAA@XZ
// FUNCTION: SHH360 0x82bc99e8 ??1?$StdAudioKnobBase@M@StdAudio@@UAA@XZ
// FUNCTION: SHH360 0x82bc9c18 ?Clamp@?$StdAudioKnobBase@M@StdAudio@@QAAMABM00@Z

// FUNCTION: SHH360 0x8319abc8 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319ac08 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319ac48 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319ac88 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319acc8 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1058 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1068 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1078 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1088 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
