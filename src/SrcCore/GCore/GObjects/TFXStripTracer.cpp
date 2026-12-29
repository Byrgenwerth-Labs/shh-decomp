#include "TFXStripTracer.h"
#include "StdMem_Track.h"
#include "StdAssert.h"
#include "StdMathVector.h"
#include <math.h>













TFXStripInstance* TFXStripTracerTemplate::CreateInstance(TResource<TFXStripTemplate>& pTemplate) const // FUNCTION: SHH 0x107c90f0 // FUNCTION: SHH360 0x82704fa0
{
	return new TFXStripTracer(TResource<TFXStripTracerTemplate>(pTemplate.GetResourceBase()));
}



TFXStripTracer::TFXStripTracer(const TResource<TFXStripTracerTemplate>& pTemplate) : Parent(reinterpret_cast<TResource<TFXStripTemplate>&>(const_cast<TResource<TFXStripTracerTemplate>&>(pTemplate))), m_tracerProps(pTemplate) // FUNCTION: SHH 0x107c9180 // FUNCTION: SHH360 0x82704b58
{
}



bool TFXStripTracer::Init(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x107c91c0 // FUNCTION: SHH360 0x827053f0
{
	if (!Parent::Init(pTemplate))
		return false;
	ResetTracer();
	return true;

}



void TFXStripTracer::UpdateStrip(float elapsed) // FUNCTION: SHH 0x107c91f0 // FUNCTION: SHH360 0x82705128
{
	bool anyAlive = false;
	for (TCircularArray<TFXStripSegment>::iterator it = m_segList.Begin(); it != m_segList.End(); ++it)
	{
		TFXStripSegment& seg = *it;
		seg.m_lifetime -= elapsed;
		seg.m_color.a = MClamp(seg.m_lifetime / m_StripTemplate->m_segLifetime, 0.0f, 1.0f);
		if (seg.m_lifetime > 0.0f)
			anyAlive = true;
	}

	if (!anyAlive)
	{
		UnTrigger();
	}

}

void TFXStripTracer::Reset() // FUNCTION: SHH 0x107c9370 // FUNCTION: SHH360 0x82705450
{
	Parent::Reset();
	ResetTracer();
}



bool TFXStripTracer::ResetTracer() // FUNCTION: SHH 0x107c9390 // FUNCTION: SHH360 0x82705228
{
	while (!m_segList.IsEmpty())
		m_segList.Pop();
	int numSegments = m_tracerProps->m_numSegments;
	ASSERT(numSegments > 1);
	for (int i = 0; i < numSegments; ++i)
	{
		float t = (float)i / (float)(numSegments - 1);
		TVector pos;
		MVectorLerp(pos, m_tracerProps->m_startPos, m_tracerProps->m_endPos, t);

		TFXStripSegment newPoint;
		newPoint.m_tip = pos;
		newPoint.m_color = TRGBA(1.0f, 1.0f, 1.0f, 1.0f);
		newPoint.m_width = m_tracerProps->m_stripWidth;
		newPoint.m_lifetime = sqrtf(t) * m_StripTemplate->m_segLifetime;

		PushNewSegment(newPoint);
	}

	return true;
}

// FUNCTION: SHH 0x107c9720 (no PDB evidence: ?FreeData@TFXInstance@@UAEXXZ)


// Compiler-generated in this object:
// FUNCTION: SHH 0x107c9a30 ??_GTFXStripTracer@@UAEPAXI@Z // FUNCTION: SHH360 0x82705028
// FUNCTION: SHH 0x107c9730 ?SetRenderOptions@TFXInstance@@UAEXI@Z // FUNCTION: SHH360 0x82704bb8
// FUNCTION: SHH 0x107c9740 ?FreeDependents@TFXInstance@@UAEXXZ // FUNCTION: SHH360 0x82704bc0
// FUNCTION: SHH 0x107c9750 ?GetType@TFXStripInstance@@UBE?AW4TFXType@@XZ // FUNCTION: SHH360 0x82704bd8
// FUNCTION: SHH 0x107c9770 ?GetEndFrameSegment@TFXStripInstance@@UBE_NAAUTFXStripSegment@@@Z // FUNCTION: SHH360 0x82704be0
// FUNCTION: SHH 0x107c9790 ?RequiresFixedTick@TFXStripInstance@@UBE_NXZ // FUNCTION: SHH360 0x82704be8
// FUNCTION: SHH 0x107c97a0 ?toString@TFXStripInstance@@UBE?AUTString@@XZ // FUNCTION: SHH360 0x82704bf0
// FUNCTION: SHH 0x107c97e0 ?GetOptionsList@TFXStripInstance@@UAEXAAUTOptionsList@@@Z // FUNCTION: SHH360 0x82704c28
// FUNCTION: SHH 0x107c97f0 ?GetAge@TFXStripInstance@@UAEMXZ // FUNCTION: SHH360 0x82704c30
// FUNCTION: SHH 0x107c9800 ?GetNormalizedAge@TFXStripInstance@@UAEMXZ // FUNCTION: SHH360 0x82704c40
// FUNCTION: SHH 0x107c98c0 ?IsTypeOf@TFXStripInstance@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82704e10
// FUNCTION: SHH 0x107c9940 ?IsTypeOf@TFXInstance@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82704d40
// FUNCTION: SHH 0x107c9a70 ??Eiterator@?$TCircularArray@UTFXStripSegment@@@@QAE?AU01@XZ // FUNCTION: SHH360 0x82705098
// FUNCTION: SHH 0x107c9af0 ?Pop@?$TCircularArray@UTFXStripSegment@@@@QAEXXZ // FUNCTION: SHH360 0x827050d8

// FUNCTION: SHH360 0x82704b50 ??0TFXStripSegment@@QAA@XZ
// FUNCTION: SHH360 0x82704ba8 ?GetRTTIName@TFXInstance@@SAPBDXZ
// FUNCTION: SHH360 0x82704bc8 ?GetRTTIName@TFXStripInstance@@SAPBDXZ
// FUNCTION: SHH360 0x82704c60 ??1TFXStripTracer@@UAA@XZ
// FUNCTION: SHH360 0x82704c68 ??Diterator@?$TCircularArray@UTFXStripSegment@@@@QBAAAUTFXStripSegment@@XZ
// FUNCTION: SHH360 0x82704c88 ??9iterator@?$TCircularArray@UTFXStripSegment@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x82704ca8 ??0iterator@?$TCircularArray@UTFXStripSegment@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82704cc0 ??0iterator@?$TCircularArray@UTFXStripSegment@@@@QAA@PBU1@H@Z
// FUNCTION: SHH360 0x82704cd0 ?IsEmpty@?$TCircularArray@UTFXStripSegment@@@@QBA_NXZ
// FUNCTION: SHH360 0x82704ce8 ?_NextIndex@?$TCircularArray@UTFXStripSegment@@@@ABAII@Z
// FUNCTION: SHH360 0x82704d08 ?GetRTTI@TFXInstance@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82704dd8 ?GetRTTI@TFXStripInstance@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82705078 ?Begin@?$TCircularArray@UTFXStripSegment@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82705088 ?End@?$TCircularArray@UTFXStripSegment@@@@QBA?AUiterator@1@XZ
