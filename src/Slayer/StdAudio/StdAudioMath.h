#ifndef STDAUDIOMATH_H
#define STDAUDIOMATH_H

#include <math.h>
#include "../Standard/StdMathInclude.h"

namespace StdAudio
{
class StdAudioMath
{
public:
	static unsigned int RandomUnsignedInt();
	static unsigned int RandomUnsignedInt(unsigned int iMax);
	static float RandomFloat();
	static float RandomFloat(float fMin, float fMax);
	static void NextSeed();
	static float DecibelsToVoltage(float decibels);
	static float VoltageToDecibels(float voltage);
	static float SemitonesToRatio(float fSemitones);
	static unsigned int m_iSeed;
};

inline void StdAudioMath::NextSeed()
{
	// Linear congruential generator constants recovered from the PC audio routines.
	m_iSeed = m_iSeed * 0x0BB38435u + 0x3619636Bu;
}

inline unsigned int StdAudioMath::RandomUnsignedInt(unsigned int iMax)
{
	NextSeed();
	return m_iSeed % iMax;
}

inline float StdAudioMath::RandomFloat() // FUNCTION: SHH360 0x82bc9f48
{
	NextSeed();
#ifdef _XBOX
	return m_iSeed / -2147483648.0f;
#else
	return static_cast<float>(m_iSeed / -2147483648.0);
#endif
}
inline float StdAudioMath::RandomFloat(float fMin, float fMax) // FUNCTION: SHH 0x10c3e9c0 // FUNCTION: SHH360 0x82bc1cf8
{
	float maxF = MMax(fMax, fMin);
	float minF = MMin(fMax, fMin);
	NextSeed();
#ifdef _XBOX
	float temp = m_iSeed / 4294967296.0f;
#else
	float temp = static_cast<float>(m_iSeed / 4294967296.0);
#endif
	return (maxF - minF) * temp + minF;
}

inline float StdAudioMath::DecibelsToVoltage(float decibels) // FUNCTION: SHH360 0x82bb8470
{
	return static_cast<float>(pow(10.0, decibels / 10.0));
}

#ifdef _XBOX
inline float StdAudioMath::VoltageToDecibels(float voltage) // FUNCTION: SHH360 0x82bb84b0
{
	return static_cast<float>(log10(voltage) * 10.0);
}
#endif

inline float StdAudioMath::SemitonesToRatio(float fSemitones)
{
	return static_cast<float>(pow(2.0, fSemitones / 12.0));
}
}

#endif
