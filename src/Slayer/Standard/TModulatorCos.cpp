// flags: /O2 /Ob2
#include "TModulatorCos.h"
#include "StdDynArray.hpp"
#include "StdArchive.h"
#include "StdMemory.h"





TModulatorCos::TModulatorCos() // FUNCTION: SHH 0x10cacc40 // FUNCTION: SHH360 0x827da5e8
{
	spline.AppendKnot(0, 0.0f, 1.0f, 0.0f);
	spline.AppendKnot(1000, 1.0f, 1.0f, 0.0f);
}

TModulatorCos::~TModulatorCos() // FUNCTION: SHH 0x10cacd00 // FUNCTION: SHH360 0x827da6b8
{

}

void TModulatorCos::GenerateTable() // FUNCTION: SHH 0x10cacfc0 // STUB: SHH360 0x827daa98
{

	spline.InterpolationAxis(2);
	spline.SetTimeToX();
	for (int i = 0; i < (int)sizeof(m_LookupTable) - 1; ++i)
	{
		float fTime = (float)i / (sizeof(m_LookupTable) - 1);

		int nValue = (int)(GetSplineValue(fTime) * 255.0f);

		if (nValue <= 0) nValue = 0;
		else if (nValue >= 255) nValue = 255;
		m_LookupTable[i] = (unsigned char)nValue;
	}
	m_LookupTable[sizeof(m_LookupTable) - 1] = m_LookupTable[sizeof(m_LookupTable) - 2];
}

void TModulatorCos::AppendKnot(int nKnot, float x, float y) // FUNCTION: SHH 0x10cacd70 // FUNCTION: SHH360 0x827da700
{
	spline.AppendKnot(nKnot, x, y, 0.0f);
}


void TModulatorCos::ClearKnots() // FUNCTION: SHH 0x10cad060 // FUNCTION: SHH360 0x827dab50
{
	spline.ClearKnotList();
}

float TModulatorCos::GetSplineValue(float aTime) // FUNCTION: SHH 0x10cace80 // STUB: SHH360 0x827da8d0
{
	float y = 1.0f;

	int nCount = spline.GetKnotListSize();

	if (nCount > 0)
	{

		int nKnot;


		for (nKnot = 0; nKnot < nCount; ++nKnot)
		{
			float x = spline.GetKnot(nKnot)->x;
			if (x == aTime)
				break;

			if (x > aTime)
			{
				--nKnot;
				break;
			}
		}




		if (nKnot >= nCount - 1)

		{
			y = spline.GetKnot(nCount - 1)->y;
		}



		else
		{
			TTCBKnot* pKnot = spline.GetKnot(nKnot);

			TTCBKnot* pNext = spline.GetKnot(nKnot + 1);

			if (!pNext) pNext = pKnot;


			float fPortion = (aTime - pKnot->x) / (pNext->x - pKnot->x);
			y = spline.Interpolate(fPortion, nKnot).y;
		}
	}


	return y;

}

int TModulatorCos::GetKnotCount() // FUNCTION: SHH 0x10cace20 // FUNCTION: SHH360 0x827da800
{
	return spline.GetKnotListSize();
}

bool TModulatorCos::GetKnotPos(int index, TVector& vPos) // FUNCTION: SHH 0x10cace30 // FUNCTION: SHH360 0x827da808
{
	bool bSuccess = false;

	if (index >= 0 && index < spline.GetKnotListSize())
	{
		TTCBKnot* tKnot = spline.GetKnot(index);

		if (tKnot)
		{
			vPos.x = tKnot->x;
			vPos.y = tKnot->y;
			vPos.z = tKnot->z;
			bSuccess = true;
		}
	}
	return bSuccess;
}

bool TModulatorCos::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10cacdb0 // FUNCTION: SHH360 0x827da710
{
	bool bSuccess = TModulatorTable::Serialize(aArchive);
	if (bSuccess)
	{


		spline.Serialize(aArchive);
	}

	return bSuccess;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10cacdf0 ??_ETModulatorCos@@UAEPAXI@Z // FUNCTION: SHH360 0x827da798
