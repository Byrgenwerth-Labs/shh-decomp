#include "TColorModel.h"
#include "StdArchive.h"


TColorModel::TColorModel() // FUNCTION: SHH 0x100be030 // FUNCTION: SHH360 0x82c185e8
{
	Clear(TColor::White());
}

TColorModel::~TColorModel() // FUNCTION: SHH 0x100be080 // FUNCTION: SHH360 0x82c18120
{
}

TColorModel::TColorModel(float fRed, float fGreen, float fBlue) // FUNCTION: SHH 0x100be090 // FUNCTION: SHH360 0x82c189f8
{
	Set(fRed, fGreen, fBlue);
}

TColorModel::TColorModel(const TColor& aColor) // FUNCTION: SHH 0x100be0f0 // FUNCTION: SHH360 0x82c18620
{
	Clear(aColor);
}


TColorModel::TColorModel(const TRGB& aColor) // FUNCTION: SHH 0x100be140 // FUNCTION: SHH360 0x82c18a48
{
	Set(aColor);
}

TColorModel::TColorModel(const TRGBA& aColor) // FUNCTION: SHH 0x100be190 // FUNCTION: SHH360 0x82c18a88
{
	Set(aColor);
}

void TColorModel::Set(const TColor& aColor) // FUNCTION: SHH 0x100be1e0 // FUNCTION: SHH360 0x82c18628
{
	Clear(aColor);
}


void TColorModel::Set(float fRed, float fGreen, float fBlue) // FUNCTION: SHH 0x100be200 // FUNCTION: SHH360 0x82c18630
{
	Clear(TColor(TRGB(fRed, fGreen, fBlue)));
}

void TColorModel::Set(const TRGB& aColor) // FUNCTION: SHH 0x100be250 // FUNCTION: SHH360 0x82c18680
{
	Clear(TColor(aColor));
}

void TColorModel::Set(const TRGBA& aColor) // FUNCTION: SHH 0x100be280 // FUNCTION: SHH360 0x82c186c0
{
	Clear(TColor(aColor));
}

void TColorModel::Clear(const TColor& aColor) // FUNCTION: SHH 0x100be2b0 // FUNCTION: SHH360 0x82c18128
{
	m_nCount = 1;
	m_aColorList[0] = aColor;
	m_aColorList[0].a = 255;

	for (int i = 1; i < MAX_COLORS; ++i)
		m_aColorList[i] = TColor::White();

}

bool TColorModel::Add(const TColor& rgbColor, const unsigned char aPos) // FUNCTION: SHH 0x100be310 // FUNCTION: SHH360 0x82c181d8
{
	// The original reports failure even after inserting the color.
	bool bSuccess = false;
	if (m_nCount < MAX_COLORS)
	{
		int nIndex = -1;
		for (int i = 0; i < m_nCount; ++i)
		{
			if (m_aColorList[i].a > aPos)
			{
				nIndex = i;
				break;
			}
		}

		if (nIndex == -1)
			nIndex = m_nCount;
		else
		{
			for (int j = MAX_COLORS - 1; j > nIndex; --j)
				m_aColorList[j] = m_aColorList[j - 1];
		}

		m_aColorList[nIndex] = rgbColor;
		m_aColorList[nIndex].a = aPos;
		++m_nCount;
	}
	return bSuccess;




}

bool TColorModel::Delete(int nIndex) // FUNCTION: SHH 0x100be3e0 // FUNCTION: SHH360 0x82c182d0
{
	// The original leaves m_nCount unchanged after shifting the colors.
	bool bSuccess = false;
	if (nIndex >= 0 && nIndex < m_nCount)
	{
		for (int i = nIndex; i < MAX_COLORS - 1; ++i)
			m_aColorList[i] = m_aColorList[i + 1];
		m_aColorList[MAX_COLORS - 1] = TColor::White();
		bSuccess = true;
	}
	return bSuccess;

}

bool TColorModel::Get(int nIndex, TColor& aColor) const // FUNCTION: SHH 0x100be450 // FUNCTION: SHH360 0x82c18350
{
	bool bSuccess = false;
	if (nIndex >= 0 && nIndex < m_nCount)
	{
		aColor = m_aColorList[nIndex];
		bSuccess = true;
	}
	return bSuccess;
}

bool TColorModel::GetAt(unsigned char aPos, TColor& aColor) const // FUNCTION: SHH 0x100be490 // FUNCTION: SHH360 0x82c183a0
{
	bool bSuccess = false;
	for (int i = 0; i < m_nCount; ++i)
	{
		if (aPos == m_aColorList[i].a)
		{
			aColor = m_aColorList[i];
			bSuccess = true;
			break;
		}
	}
	return bSuccess;
}

bool TColorModel::CanAdd(unsigned char nIndex) // FUNCTION: SHH 0x100be4f0 // FUNCTION: SHH360 0x82c18410
{
	bool bSuccess = true;
	for (int i = 0; i < m_nCount; ++i)
	{
		if (m_aColorList[i].a == nIndex)
			bSuccess = false;
	}
	return bSuccess;


}


bool TColorModel::GetColorAt(float fPosition, TRGBA& rgbColor) // FUNCTION: SHH 0x100be540 // FUNCTION: SHH360 0x82c18700
{
	struct TInline
	{
		static void RGBLerp(TRGBA& dst, const TColor& c1, const TColor& c2, float weight) // FUNCTION: SHH 0x100be730 // STUB: SHH360 0x82c18450
		{
			dst.r = c1.r * (1.0f / 255.0f) * (1.0f - weight) + c2.r * (1.0f / 255.0f) * weight;
			dst.g = c1.g * (1.0f / 255.0f) * (1.0f - weight) + c2.g * (1.0f / 255.0f) * weight;
			dst.b = c1.b * (1.0f / 255.0f) * (1.0f - weight) + c2.b * (1.0f / 255.0f) * weight;
		}
	};

	if (m_nCount == 1)
	{
		rgbColor.Set(m_aColorList[0]);
		rgbColor.a = 1.0f;
		return true;
	}

	int nKnotFirst = 0;
	bool bReturn = false;
	for (int ii = 0; ii < m_nCount; ++ii)
	{
		float fKnotTime = m_aColorList[ii].a * (1.0f / 255.0f);
		if (fKnotTime > fPosition)
		{
			if (ii == 0)
			{
				rgbColor = m_aColorList[ii];
				rgbColor.a = 1.0f;
			}
			else
			{
				float fPrevKnotTime = m_aColorList[ii - 1].a * (1.0f / 255.0f);
				float fRange = fKnotTime - fPrevKnotTime;
				float fDist = fPosition - fPrevKnotTime;
				float fPortion = fDist / fRange;

				TInline::RGBLerp(rgbColor, m_aColorList[ii - 1], m_aColorList[ii], fPortion);
				rgbColor.a = 1.0f;
			}
			bReturn = true;
			break;
		}
		else if (ii == m_nCount - 1)
		{
			rgbColor = m_aColorList[ii];
			rgbColor.a = 1.0f;
			bReturn = true;
			break;
		}
	}
	return bReturn;
}




bool TColorModel::operator==(const TColorModel& aColorModel) // FUNCTION: SHH 0x100be850 // FUNCTION: SHH360 0x82c18520
{
	bool bEqual = m_nCount == aColorModel.m_nCount;
	if (bEqual)
	{
		for (int i = 0; i < m_nCount; ++i)
		{
			if (m_aColorList[i] != aColorModel.m_aColorList[i])
			{
				bEqual = false;
				break;
			}
		}
	}
	return bEqual;


}

TArchive& operator<<(TArchive& aArchive, TColorModel& aColorModel) // FUNCTION: SHH 0x100be8d0 // FUNCTION: SHH360 0x82c18580
{
	aArchive << aColorModel.m_nCount;
	for (int i = 0; i < aColorModel.m_nCount; ++i)
		aArchive << aColorModel.m_aColorList[i];

	return aArchive;



}
