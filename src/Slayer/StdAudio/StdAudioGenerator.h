#ifndef STDAUDIOGENERATOR_H
#define STDAUDIOGENERATOR_H

#include "Lib/Common/StdAudioEmitter.h"
#include "StdAudioError.h"

namespace StdAudio { struct StdAudioKnob; }
struct TXMLPropertyFormatter;

namespace StdAudio
{
struct StdAudioOscillator : public StdAudioEmitter
{
#ifdef _XBOX
	StdAudioOscillator()
	{
		m_kFrequency = 0;
		m_fCurrent = 0;
		m_fStep = 0.03f;
		m_fMax = 0.9f;
	}
#else
	StdAudioOscillator();
#endif
	virtual ~StdAudioOscillator() {}
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioOscillator"; } // FUNCTION: SHH360 0x82bad2e8
	int m_kFrequency;
	float m_fCurrent;
	float m_fMax;
	float m_fStep;
	StdAudioKnob* m_pkFrequency;
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};

struct StdAudioTriangle : public StdAudioOscillator
{
	StdAudioTriangle() {}
	virtual ~StdAudioTriangle() {}
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioTriangle"; } // FUNCTION: SHH360 0x82bad340
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};

struct StdAudioNoise : public StdAudioEmitter
{
	StdAudioNoise() {}
	virtual ~StdAudioNoise() {}
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioNoise"; } // FUNCTION: SHH360 0x82bad330
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};
}

#endif
