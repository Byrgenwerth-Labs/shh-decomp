// path: Slayer\Engine\EAnimation\TPoseSelector.cpp
#include "TPoseSelector.h"
#include "../../Standard/StdMathTrig.h"
#include "../../Standard/StdAssert.h"

TPoseSelector::TPoseSelector() : m_fFPSConversion(1.0f) // FUNCTION: SHH 0x10fd2f30 // FUNCTION: SHH360 0x82255d58
{
	SetPoseCounts_2Axis(2, 2);
}

void TPoseSelector::SetFPS(int nFPS) // FUNCTION: SHH 0x10fd2f60 // FUNCTION: SHH360 0x82255d80
{
#ifdef _XBOX
	m_fFPSConversion = static_cast<float>(nFPS) / 30.0f;
#else
	m_fFPSConversion = static_cast<float>(nFPS) / 30.0;
#endif
}

void TPoseSelector::SetPoseCounts_2Axis(int nHoriz, int nVert) // FUNCTION: SHH 0x10fd2f90 // FUNCTION: SHH360 0x82255da8
{
	m_dPosesCounts[2] = nHoriz;
	m_dPosesCounts[0] = nHoriz;
	m_dPosesCounts[3] = nVert;
	m_dPosesCounts[1] = nVert;
}

void TPoseSelector::SetPoseCounts_Perimiter(int nTop, int nRight, int nBottom, int nLeft) // FUNCTION: SHH 0x10fd2fd0 // FUNCTION: SHH360 0x82255dc0
{
	m_dPosesCounts[0] = nTop;
	m_dPosesCounts[2] = nBottom;
	m_dPosesCounts[1] = nRight;
	m_dPosesCounts[3] = nLeft;
}

void TPoseSelector::GetPoseSelector(TPoseResults& result, TPoseWeights& weights) // FUNCTION: SHH 0x10fd3010 // FUNCTION: SHH360 0x82255dd8
{
	result.fFrame = 0.0f;
	result.fWeight = 0.0f;

	float xMag = MAbs(weights.xWeight);
	float yMag = MAbs(weights.yWeight);


	if (xMag == 0.0f && yMag == 0.0f)
	{
	}
	else
	{
		if (weights.yWeight >= xMag)
		{
#ifdef _XBOX
			result.fFrame = ((float)(m_dPosesCounts[0] - 1) * 0.5f) * ((weights.xWeight / yMag) + 1.0f);

			result.fFrame += 1.0f;
#else
			result.fFrame = ((float)(m_dPosesCounts[0] - 1) * 0.5) * ((weights.xWeight / yMag) + 1.0);

			result.fFrame += 1.0;
#endif
			result.fWeight = sqrtf(xMag * xMag + yMag * yMag);
		}
		else if (weights.xWeight >= yMag)
		{


#ifdef _XBOX
			result.fFrame = ((float)(m_dPosesCounts[1] - 1) * 0.5f) * (2.0f - ((weights.yWeight / xMag) + 1.0f));
#else
			result.fFrame = ((float)(m_dPosesCounts[1] - 1) * 0.5) * (2.0 - ((weights.yWeight / xMag) + 1.0));
#endif

			result.fFrame += (float)m_dPosesCounts[0];

			result.fWeight = sqrtf(xMag * xMag + yMag * yMag);
		}
		else if (weights.yWeight <= -xMag)
		{
#ifdef _XBOX
			result.fFrame = ((float)(m_dPosesCounts[2] - 1) * 0.5f) * (2.0f - ((weights.xWeight / yMag) + 1.0f));
#else
			result.fFrame = ((float)(m_dPosesCounts[2] - 1) * 0.5) * (2.0 - ((weights.xWeight / yMag) + 1.0));
#endif

			result.fFrame += (float)(m_dPosesCounts[0] + m_dPosesCounts[1] - 1);
			result.fWeight = sqrtf(xMag * xMag + yMag * yMag);
			result.fWeight = yMag;
		}
		else if (weights.xWeight <= -yMag)
		{
#ifdef _XBOX
			result.fFrame = ((float)(m_dPosesCounts[3] - 1) * 0.5f) * ((weights.yWeight / xMag) + 1.0f);
#else
			result.fFrame = ((float)(m_dPosesCounts[3] - 1) * 0.5) * ((weights.yWeight / xMag) + 1.0);
#endif

			result.fFrame += (float)(m_dPosesCounts[0] + m_dPosesCounts[2] + m_dPosesCounts[1] - 2);


			result.fWeight = sqrtf(xMag * xMag + yMag * yMag);
		}
		else
		{


			ASSERT(0);
		}
	}





	result.fWeight = MClamp(result.fWeight, 0.0f, 1.0f);

	float totalFrameTime;
	int rangelow;
	int rangehigh;
	if (result.fWeight == 0.0f)
	{
		result.fFrame = 0.0f;
	}
	else
	{
		totalFrameTime = (float)((m_dPosesCounts[0] + m_dPosesCounts[1] + (m_dPosesCounts[2] - 1)) + (m_dPosesCounts[3] - 2));

		rangelow = (int)m_fFPSConversion;
		rangehigh = (int)(totalFrameTime * m_fFPSConversion);

		result.fFrame = MClamp(result.fFrame * m_fFPSConversion, (float)rangelow, (float)rangehigh);
	}
}

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x82255d18 ?MMax@@YAMMM@Z
// FUNCTION: SHH360 0x82255d28 ?MClamp@@YAMMMM@Z
