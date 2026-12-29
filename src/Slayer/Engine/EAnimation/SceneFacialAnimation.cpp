#include "SceneFacialAnimation.h"
#include "../../Standard/StdAssert.h"
#include "../../Standard/StdDynArray.hpp"
#include "../../Standard/StdMathTrig.h"
enum { FACIAL_ANIMATION_GROUP_MAX = 5 };

#define HALF_PI 1.5707964f



TFacialAnimation::TFacialAnimation() : m_DoesCurrentAnimationHaveFA(false), m_bAnimIsDirty(false) // FUNCTION: SHH 0x10fd2400 // STUB: SHH360 0x822552e8
{
}














void TFacialAnimation::Set(unsigned int group, unsigned int frame, float interpTime, float duration, bool bIsViseme) // FUNCTION: SHH 0x10fd2440 // FUNCTION: SHH360 0x82255448
{
	ASSERT(group < FACIAL_ANIMATION_GROUP_MAX && group >= 0);
	m_group[group].Set(frame, interpTime, duration, bIsViseme);
}


















void TFacialAnimation::SetVisemePlaying(unsigned int group, bool playing) // FUNCTION: SHH 0x10fd24b0 // FUNCTION: SHH360 0x822554c8
{
	ASSERT(group < FACIAL_ANIMATION_GROUP_MAX && group >= 0);
	m_group[group].SetVisemePlaying(playing);
}




void TFacialAnimation::SetAEToFAEInterp(unsigned int group, float interp, float time) // FUNCTION: SHH 0x10fd2500 // FUNCTION: SHH360 0x82255518
{
	ASSERT(group < FACIAL_ANIMATION_GROUP_MAX && group >= 0);
	m_group[group].SetAEtoAEFInterp(interp, time);
}



float TFacialAnimation::GetAEToFAEInterp(unsigned int group) // FUNCTION: SHH 0x10fd2560 // FUNCTION: SHH360 0x822555c0
{
	ASSERT(group < FACIAL_ANIMATION_GROUP_MAX && group >= 0);
	return m_group[group].GetAEtoFAEInterp();
}

void TFacialAnimation::SetAEToFAEInterp(float interp, float time) // FUNCTION: SHH 0x10fd25c0 // FUNCTION: SHH360 0x82255620
{
	for (unsigned int group = 0; group < FACIAL_ANIMATION_GROUP_MAX; ++group)
		m_group[group].SetAEtoAEFInterp(interp, time);
}

void TFacialAnimation::Tick(float elapsed) // FUNCTION: SHH 0x10fd2610 // FUNCTION: SHH360 0x822556f8
{
	for (unsigned int group = 0; group < FACIAL_ANIMATION_GROUP_MAX; ++group)
		m_group[group].Tick(elapsed);
}

TFacialAnimationGroup::TFacialAnimationGroup() // FUNCTION: SHH 0x10fd2660 // FUNCTION: SHH360 0x82255758
	: m_currentAEtoFAEInterp(0.0f), m_oldAEtoFAEInterp(0.0f), m_desiredAEtoFAEInterp(0.0f),
	  m_AEtoFAEInterp(0.0f), m_AEtoFAEInterpTime(0.0f), m_oldFrame(0), m_frame(0),
	  m_oldInterp(0.0f), m_interp(0.0f), m_fOldMaxWeight(0.0f), m_bDecreaseOldInterp(false),
	  m_fDiff(0.0f), m_fPreInterp(0.0f), m_interpTime(0.0f), m_animationIndex(0), m_numFrames(0),
	  m_isDirty(false), m_bVisemePlaying(false), m_pdBoneIndices(0)
{
}

void TFacialAnimationGroup::Set(unsigned int frame, float interpTime, float maxWeight, bool bIsViseme) // FUNCTION: SHH 0x10fd2770 // FUNCTION: SHH360 0x82255800
{
	m_fOldMaxWeight = m_interp;
	if (frame != m_frame)
	{
		m_oldInterp = m_interp;
		m_fDiff = maxWeight;
		m_interp = 0.0f;
		m_bDecreaseOldInterp = !bIsViseme;
		if (m_bVisemePlaying)
			m_fOldMaxWeight = 0.0f;
	}
	else
	{
		m_fDiff = maxWeight - m_interp;
		m_bDecreaseOldInterp = false;
		m_oldInterp = 0.0f;
	}
	m_oldFrame = m_frame;
	m_frame = frame;
	m_interpTime = interpTime;
	m_fPreInterp = 0.0f;
	m_fMaxWeight = maxWeight;
	m_isDirty = true;
}

void TFacialAnimationGroup::SetAEtoAEFInterp(float interp, float time) // FUNCTION: SHH 0x10fd2870 // STUB: SHH360 0x82255890
{
	m_AEtoFAEInterpTime = time;
	if (m_desiredAEtoFAEInterp != interp)
	{
		m_oldAEtoFAEInterp = m_currentAEtoFAEInterp;
		m_AEtoFAEInterp = 0.0f;
		m_desiredAEtoFAEInterp = interp;
		m_isDirty = true;
	}
}

void TFacialAnimationGroup::Tick(float elapsed) // FUNCTION: SHH 0x10fd28d0 // FUNCTION: SHH360 0x822558b8
{
	const float oldAEtoFAEInterp = m_AEtoFAEInterp;
	const float oldInterp = m_interp;
#ifdef _XBOX
	m_AEtoFAEInterp = MathMin<float>(m_AEtoFAEInterp + (m_AEtoFAEInterpTime != 0.0 ? elapsed / m_AEtoFAEInterpTime : 1.0f), 1.0f);
#else
	m_AEtoFAEInterp = MathMin<float>(m_AEtoFAEInterp + (m_AEtoFAEInterpTime != 0.0 ? elapsed / m_AEtoFAEInterpTime : 1.0), 1.0f);
#endif
	m_currentAEtoFAEInterp = m_oldAEtoFAEInterp + (m_desiredAEtoFAEInterp - m_oldAEtoFAEInterp) * m_AEtoFAEInterp;
#ifdef _XBOX
	m_fPreInterp = MathMin<float>(m_fPreInterp + (m_interpTime != 0.0 ? elapsed / m_interpTime : 1.0f), 1.0f);
#else
	m_fPreInterp = MathMin<float>(m_fPreInterp + (m_interpTime != 0.0 ? elapsed / m_interpTime : 1.0), 1.0f);
#endif
	const float fCurrentInterp = MSin(m_fPreInterp * HALF_PI);
	if (m_bDecreaseOldInterp)
	{
		m_interp = fCurrentInterp * m_fDiff;
		m_oldInterp = (1.0f - fCurrentInterp) * m_fOldMaxWeight;
	}
	else
	{
		m_interp = m_fOldMaxWeight + fCurrentInterp * m_fDiff;
	}
	if (m_oldInterp < 0.0)
		m_oldInterp = 0.0f;
	if (oldAEtoFAEInterp != m_AEtoFAEInterp || oldInterp != m_interp)
		m_isDirty = true;
}
















































void TFacialAnimation::GetFrameDetails(unsigned int group, unsigned int* oldFrame, unsigned int* frame, float* oldInterp, float* interp) // FUNCTION: SHH 0x10fd2b50 // FUNCTION: SHH360 0x822559f8
{
	ASSERT(group < FACIAL_ANIMATION_GROUP_MAX && group >= 0);

	*oldFrame = m_group[group].GetOldFrame();
	*frame = m_group[group].GetFrame();
	*oldInterp = m_group[group].GetOldInterp();
	*interp = m_group[group].GetInterp();
}
float TFacialAnimation::GetOldMaxWeight(unsigned int group) // FUNCTION: SHH 0x10fd2c10 // FUNCTION: SHH360 0x82255a70
{

	ASSERT(group < FACIAL_ANIMATION_GROUP_MAX && group >= 0);
	return m_group[group].GetOldMaxWeight();
}

// FUNCTION: SHH 0x10fd2eb0 // FUNCTION: SHH360 0x82255ad0

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x82255278 ?MMin@@YAMMM@Z
// FUNCTION: SHH360 0x82255288 ??$MathMin@MM@@YAMMM@Z
// FUNCTION: SHH360 0x82255298 ?GetAEtoFAEInterp@TFacialAnimationGroup@@QAAMXZ
// FUNCTION: SHH360 0x822552b0 ?GetOldFrame@TFacialAnimationGroup@@QAAIXZ
// FUNCTION: SHH360 0x822552b8 ?GetFrame@TFacialAnimationGroup@@QAAIXZ
// FUNCTION: SHH360 0x822552c0 ?GetOldInterp@TFacialAnimationGroup@@QAAMXZ
// FUNCTION: SHH360 0x822552c8 ?GetInterp@TFacialAnimationGroup@@QAAMXZ
// FUNCTION: SHH360 0x822552d0 ?GetOldMaxWeight@TFacialAnimationGroup@@QAAMXZ
// FUNCTION: SHH360 0x822552d8 ?SetVisemePlaying@TFacialAnimationGroup@@QAAX_N@Z
// FUNCTION: SHH360 0x82255b28 ??1?$TArray@UTRotTransStore@TFacialAnimationGroup@@@@UAA@XZ
// FUNCTION: SHH360 0x82255ba0 ?OnHeapSwitch@?$TArray@UTRotTransStore@TFacialAnimationGroup@@@@UAAXXZ
// FUNCTION: SHH360 0x82255bc0 ?OnHeapReset@?$TArray@UTRotTransStore@TFacialAnimationGroup@@@@UAAXXZ
// FUNCTION: SHH360 0x82255cc8 ?Begin@?$TArray@UTRotTransStore@TFacialAnimationGroup@@@@QAAPAUTRotTransStore@TFacialAnimationGroup@@XZ
// FUNCTION: SHH360 0x82255cd0 ?End@?$TArray@UTRotTransStore@TFacialAnimationGroup@@@@QAAPAUTRotTransStore@TFacialAnimationGroup@@XZ
// FUNCTION: SHH360 0x82255ce8 ??$Destroy@PAUTRotTransStore@TFacialAnimationGroup@@@opt@@YAXPAUTRotTransStore@TFacialAnimationGroup@@0@Z
// FUNCTION: SHH360 0x82255cf0 ?Length@?$TArray@UTRotTransStore@TFacialAnimationGroup@@@@QBAHXZ
// FUNCTION: SHH360 0x82255cf8 ??$DestroyOpt@PAUTRotTransStore@TFacialAnimationGroup@@@detail@opt@@YAXPAUTRotTransStore@TFacialAnimationGroup@@0U?$IsPODTag@$0A@@01@@Z
