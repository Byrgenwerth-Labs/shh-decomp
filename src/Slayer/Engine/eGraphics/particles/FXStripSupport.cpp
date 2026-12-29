// FXStripSupport.cpp -- wave deformation for particle strips

#include "FXStripSupport.h"
#include "StdDynArray.hpp"


















// TFXStripWaveDeformer::TFXStripWaveDeformer
TFXStripWaveDeformer::TFXStripWaveDeformer() : m_waveModifier(1.0f), m_upDir(g_vY) // FUNCTION: SHH 0x11027270 // FUNCTION: SHH360 0x8284dfa0
{
}
// TFXStripWaveDeformer::AddWave
void TFXStripWaveDeformer::AddWave(const TStripFXSineWave& waveForm) // FUNCTION: SHH 0x110272e0 // FUNCTION: SHH360 0x8284e460
{
	if (waveForm.m_valid)
		m_waveList.Add(waveForm);
}


// TFXStripWaveDeformer::DeformStripForward
void TFXStripWaveDeformer::DeformStripForward(const TCircularArray<TFXStripSegment>::iterator& begin, const TCircularArray<TFXStripSegment>::iterator& end, float totalTimeElapsed) // FUNCTION: SHH 0x11027310 // FUNCTION: SHH360 0x8284e038
{
	TVector up = CalcUp((end->m_tip - begin->m_tip).Normal());
	float len = 0.0f;

	TVector dirtyDir = end->m_tip - begin->m_tip;
	float dirtyLen = dirtyDir.Length();
	dirtyDir.Normalize();

	for (TCircularArray<TFXStripSegment>::iterator walk(begin); walk != end; ++walk)
	{
		float ratio = (dirtyDir ^ (walk->m_tip - begin->m_tip)) / dirtyLen;
		len = DeformSegment(*walk, *walk.GetNext(), up, len, ratio, totalTimeElapsed);
	}
}
// TFXStripWaveDeformer::DeformStripBackward
void TFXStripWaveDeformer::DeformStripBackward(const TCircularArray<TFXStripSegment>::iterator& begin, const TCircularArray<TFXStripSegment>::iterator& end, float totalTimeElapsed) // FUNCTION: SHH 0x11027550 // FUNCTION: SHH360 0x8284e250
{
	TVector up = CalcUp((end->m_tip - begin->m_tip).Normal());
	float len = 0.0f;

	TVector dirtyDir = end->m_tip - begin->m_tip;
	float dirtyLen = dirtyDir.Length();
	dirtyDir.Normalize();

	for (TCircularArray<TFXStripSegment>::iterator walk(begin); walk != end; --walk)
	{
		float ratio = (dirtyDir ^ (walk->m_tip - begin->m_tip)) / dirtyLen;
		len = DeformSegment(*walk, *walk.GetPrev(), up, len, ratio, totalTimeElapsed);
	}
}
// TFXStripWaveDeformer::DeformSegment
float TFXStripWaveDeformer::DeformSegment(TFXStripSegment& thisSeg, const TFXStripSegment& nextSeg, const TVector& up, float lenFromStart, float dirtyT, float totalTimeElapsed) // FUNCTION: SHH 0x11027940 // STUB: SHH360 0x8284ddd0
{
	float height = 0.0f;
	for (int i = 0, len = m_waveList.Length(); i < len; ++i)
	{
		const TStripFXSineWave& wave = m_waveList[i];
		float phase = totalTimeElapsed * wave.m_phaseSpeed;
		float cycles = lenFromStart / wave.m_frequency;
		float amplitude = wave.m_amplitude * m_waveModifier;
		if (dirtyT < wave.m_attackRatio)
			amplitude *= dirtyT / wave.m_attackRatio;
		else if (dirtyT > 1.0f - wave.m_decayRatio)
			amplitude *= (1.0f - dirtyT) / wave.m_decayRatio;
		height += amplitude * static_cast<float>(sin(cycles * 6.2831855f + phase));
	}
	thisSeg.m_tip = thisSeg.m_base + up * height;
	TVector delta = nextSeg.m_base - thisSeg.m_base;
	return delta.Length() + lenFromStart;
}
// FUNCTION: SHH 0x11027bc0 ??Fiterator@?$TCircularArray@UTFXStripSegment@@@@QAE?AU01@XZ // FUNCTION: SHH360 0x8284dd98
// FUNCTION: SHH 0x11027c30 ??0?$TArray@UTStripFXSineWave@@@@QAE@XZ // FUNCTION: SHH360 0x8284dbb8
// FUNCTION: SHH 0x11027cb0 ?At@?$TArray@UTStripFXSineWave@@@@QAEAAUTStripFXSineWave@@H@Z // FUNCTION: SHH360 0x8284dc10

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x8284dd70 ?GetPrev@iterator@?$TCircularArray@UTFXStripSegment@@@@QBA?AU12@XZ
// FUNCTION: SHH360 0x8284ddc8 ??A?$TArray@UTStripFXSineWave@@@@QAAAAUTStripFXSineWave@@H@Z
