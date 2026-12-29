#include "TPropertyTemplates.h"
#include "StdSimple.h"
#include "StdAssert.h"
#include "StdMathTrig.h"
#include <stdio.h>
#include "StdMem_Track.h"
static const int MAX_SERIALIZE_STRING_LENGTH = 256;






void TProperty_Bool::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eac30 // FUNCTION: SHH360 0x82c33400
{
	bool bValue = (EqualsI(*strValue, "true") || EqualsI(*strValue, "on") || EqualsI(*strValue, "1")) ? true : false;
	SetValue(aPropertyDataPtr, bValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
TString TProperty_Bool::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ead00 // FUNCTION: SHH360 0x82c334b8
{
	TString str;
	switch (GetValue(pCurrent, nArrayIndex))
	{
	case false: str = "false"; break;
	case true: str = "true"; break;
	}

	return str;
}










void TProperty_Bool::ConstrainItemData(void* aPropertyDataPtr, bool& bData) // FUNCTION: SHH 0x100eadb0 // FUNCTION: SHH360 0x82c33538
{
	bData = bData ? true : false;
}





void TProperty_Integer::SetConstraints(int _nMin, int _nMax) // FUNCTION: SHH 0x100eadd0 // FUNCTION: SHH360 0x82c33550
{
	nMin = _nMin;
	nMax = _nMax;
}

void TProperty_Integer::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100eadf0 // FUNCTION: SHH360 0x82c33560
{
	TProperty::InitProperty(pProperty);
	const TProperty_Integer* pSource = static_cast<const TProperty_Integer*>(pProperty);
	SetConstraints(pSource->nMin, pSource->nMax);
}

bool TProperty_Integer::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100eae30 // FUNCTION: SHH360 0x82c335b8
{
	const TProperty_Integer* pSource = static_cast<const TProperty_Integer*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && nMin == pSource->nMin && nMax == pSource->nMax;
}

void TProperty_Integer::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eae90 // FUNCTION: SHH360 0x82c33628
{
	SetValue(aPropertyDataPtr, strValue.ToInt(), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TProperty_Integer::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100eaee0 // FUNCTION: SHH360 0x82c33690
{
	return TString("%d", GetValue(pCurrent, nArrayIndex));
}

TString TProperty_Integer::GetConstraintsString() const // FUNCTION: SHH 0x100eaf30 // FUNCTION: SHH360 0x82c336f0
{
	return TString("min: %d, max: %d %s", nMin, nMax, TProperty::GetConstraintsString().GetBufPtr());
}

void TProperty_Integer::ConstrainItemData(void* aPropertyDataPtr, int& nData) // FUNCTION: SHH 0x100eafd0 // FUNCTION: SHH360 0x82c37430
{
	if (nData < nMin || nData > nMax)
	{
		int oldValue = nData;
		nData = MathRange(nMin, nData, nMax);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to %d.  Constraining to %d", pszDesc, oldValue, nData));
	}
}






void TProperty_ShortInteger::SetConstraints(short _nMin, short _nMax) // FUNCTION: SHH 0x100eb120 // FUNCTION: SHH360 0x82c33758
{
	nMin = _nMin;
	nMax = _nMax;
}

void TProperty_ShortInteger::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100eb150 // FUNCTION: SHH360 0x82c33768
{
	TProperty::InitProperty(pProperty);
	const TProperty_ShortInteger* pSource = static_cast<const TProperty_ShortInteger*>(pProperty);
	SetConstraints(pSource->nMin, pSource->nMax);
}

bool TProperty_ShortInteger::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100eb1a0 // FUNCTION: SHH360 0x82c337c0
{
	const TProperty_ShortInteger* pSource = static_cast<const TProperty_ShortInteger*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && nMin == pSource->nMin && nMax == pSource->nMax;
}

void TProperty_ShortInteger::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eb210 // FUNCTION: SHH360 0x82c33830
{
	SetValue(aPropertyDataPtr, static_cast<short>(strValue.ToInt()), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TProperty_ShortInteger::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100eb270 // FUNCTION: SHH360 0x82c33898
{
	return TString("%d", GetValue(pCurrent, nArrayIndex));
}

TString TProperty_ShortInteger::GetConstraintsString() const // FUNCTION: SHH 0x100eb2c0 // FUNCTION: SHH360 0x82c338f8
{
	return TString("min: %d, max: %d %s", nMin, nMax, TProperty::GetConstraintsString().GetBufPtr());
}

void TProperty_ShortInteger::ConstrainItemData(void* aPropertyDataPtr, short& nData) // FUNCTION: SHH 0x100eb360 // FUNCTION: SHH360 0x82c37510
{
	if (nData < nMin || nData > nMax)
	{
		short oldValue = nData;
		nData = MathRange(nMin, nData, nMax);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to %d.  Constraining to %d", pszDesc, oldValue, nData));
	}
}






void TProperty_Float::SetConstraints(float _fMin, float _fMax) // FUNCTION: SHH 0x100eb4d0 // FUNCTION: SHH360 0x82c33968
{
	fMin = _fMin;
	fMax = _fMax;
}

void TProperty_Float::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100eb500 // FUNCTION: SHH360 0x82c33978
{
	TProperty::InitProperty(pProperty);
	const TProperty_Float* pSource = static_cast<const TProperty_Float*>(pProperty);
	SetConstraints(pSource->fMin, pSource->fMax);
}

bool TProperty_Float::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100eb550 // FUNCTION: SHH360 0x82c339d0
{
	const TProperty_Float* pSource = static_cast<const TProperty_Float*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && fMin == pSource->fMin && fMax == pSource->fMax;
}

void TProperty_Float::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eb5d0 // FUNCTION: SHH360 0x82c33a40
{
	SetValue(aPropertyDataPtr, strValue.ToFloat(), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TProperty_Float::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100eb620 // FUNCTION: SHH360 0x82c33aa8
{
	return GetValueString(GetValue(pCurrent, nArrayIndex));
}

TString TProperty_Float::GetConstraintsString() const // FUNCTION: SHH 0x100eb680 // FUNCTION: SHH360 0x82c36588
{
	TString str;
	str.Set("min: %s, max: %s %s", *GetValueString(fMin), *GetValueString(fMax), *TProperty::GetConstraintsString());
	return str;
}


TString TProperty_Float::GetValueString(float fValue) const // FUNCTION: SHH 0x100eb7b0 // FUNCTION: SHH360 0x82c33af8
{
	TString str;
#ifdef _XBOX
	str.Set(MAbs(fValue) >= 100000000.0f ? "%0.4e" : "%0.4f", fValue);
#else
	str.Set((fValue < 0.0 ? -fValue : fValue) >= 100000000.0 ? "%0.4e" : "%0.4f", fValue);
#endif
	return str;
}
void TProperty_Float::ConstrainItemData(void* aPropertyDataPtr, float& fData) // FUNCTION: SHH 0x100eb890 // FUNCTION: SHH360 0x82c36638
{
	if (fData < fMin || fData > fMax)
	{
		float oldValue = fData;
		fData = MathRange(fMin, fData, fMax);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to %0.4f.  Constraining to %0.4f", pszDesc, oldValue, fData));
	}
}






void TProperty_Color::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eba40 // FUNCTION: SHH360 0x82c36728
{
	TRGB rgb;
	sscanf(*strValue, "r: %f, g: %f, b: %f", &rgb.r, &rgb.g, &rgb.b);
	SetValue(aPropertyDataPtr, rgb, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}


TString TProperty_Color::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ebae0 // FUNCTION: SHH360 0x82c33b78
{
	TRGB rgb = GetValue(pCurrent, nArrayIndex);
	return TString("r: %0.3f, g: %0.3f, b: %0.3f", rgb.r, rgb.g, rgb.b);
}

void TProperty_Color::ConstrainItemData(void* aPropertyDataPtr, TRGB& rgbData) // FUNCTION: SHH 0x100ebb60 // FUNCTION: SHH360 0x82c33bf0
{
	if (rgbData.r > 1.0 || rgbData.r < 0.0 || rgbData.g > 1.0 || rgbData.g < 0.0 || rgbData.b > 1.0 || rgbData.b < 0.0)
	{
		TRGB rgbOld = rgbData;
		rgbData.Clamp();
		Warning(WARNING_LevelDesign, TString(
			"Unable to set property %s to RGB(%0.3f, %0.3f, %0.3f).  Constraining to RGB(%0.3f, %0.3f, %0.3f)",
			pszDesc, rgbOld.r, rgbOld.g, rgbOld.b, rgbData.r, rgbData.g, rgbData.b));
	}
}






void TProperty_ColorModel::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ebd30 // FUNCTION: SHH360 0x82c33d58
{
	Warning(WARNING_LevelDesign, TString("Unable to set property %s because it is a ColorModel", pszDesc));
}

TString TProperty_ColorModel::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ebe00 // FUNCTION: SHH360 0x82c33df8
{
	const TColorModel& aColorModel = GetValue(pCurrent, nArrayIndex);
	return TString("%d Colors", aColorModel.Count());
}

void TProperty_ColorModel::ConstrainItemData(void* aPropertyDataPtr, TColorModel& aColorModel) // FUNCTION: SHH 0x100ebea0 // FUNCTION: SHH360 0x82c33e58
{
}





TProperty_String::TProperty_String() // FUNCTION: SHH 0x100ebeb0 // FUNCTION: SHH360 0x82c3bae0
	: maxLength(0)
{
}

void TProperty_String::SetConstraints(int _maxLen) // FUNCTION: SHH 0x100ebf10 // FUNCTION: SHH360 0x82c33e60
{
	maxLength = _maxLen;
}

void TProperty_String::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ebf30 // FUNCTION: SHH360 0x82c33e68
{
	TProperty::InitProperty(pProperty);
	const TProperty_String* pSource = static_cast<const TProperty_String*>(pProperty);
	SetConstraints(pSource->maxLength);
}

bool TProperty_String::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ebf70 // FUNCTION: SHH360 0x82c33eb8
{
	const TProperty_String* pSource = static_cast<const TProperty_String*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && maxLength == pSource->maxLength;
}

void TProperty_String::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ebfc0 // FUNCTION: SHH360 0x82c33f18
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TProperty_String::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ec010 // FUNCTION: SHH360 0x82c33f70
{
	return GetValue(pCurrent, nArrayIndex);
}

TString TProperty_String::GetConstraintsString() const // FUNCTION: SHH 0x100ec050 // FUNCTION: SHH360 0x82c33fb0
{
	return maxLength ? TString("max length: %d %s", maxLength, TProperty::GetConstraintsString().GetBufPtr()) : TProperty::GetConstraintsString();
}

void TProperty_String::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x100ec1a0 // FUNCTION: SHH360 0x82c36848
{
	if (strData.Length() > maxLength)
	{
		TString strTemp(strData);

		strData.SetLength(maxLength);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to \"%s\"", pszDesc, *strTemp, *strData));
	}
}





TProperty_LongString::TProperty_LongString() // FUNCTION: SHH 0x100ec2c0 // FUNCTION: SHH360 0x82c3bb28
	: maxLength(0)
{
}

void TProperty_LongString::SetConstraints(int _maxLen) // FUNCTION: SHH 0x100ec320 // FUNCTION: SHH360 0x82c34070
{
	maxLength = _maxLen;
}

void TProperty_LongString::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ec340 // FUNCTION: SHH360 0x82c34078
{
	TProperty::InitProperty(pProperty);
	const TProperty_LongString* pSource = static_cast<const TProperty_LongString*>(pProperty);
	SetConstraints(pSource->maxLength);
}

bool TProperty_LongString::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ec380 // FUNCTION: SHH360 0x82c340c8
{
	const TProperty_LongString* pSource = static_cast<const TProperty_LongString*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && maxLength == pSource->maxLength;
}

void TProperty_LongString::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ec3d0 // FUNCTION: SHH360 0x82c34128
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TProperty_LongString::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ec420 // FUNCTION: SHH360 0x82c34180
{
	return GetValue(pCurrent, nArrayIndex);
}

TString TProperty_LongString::GetConstraintsString() const // FUNCTION: SHH 0x100ec460 // FUNCTION: SHH360 0x82c341c0
{
	return maxLength ? TString("max length: %d %s", maxLength, TProperty::GetConstraintsString().GetBufPtr()) : TProperty::GetConstraintsString();
}

void TProperty_LongString::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x100ec5b0 // FUNCTION: SHH360 0x82c369c0
{
	if (strData.Length() > maxLength)
	{
		TString strTemp(strData);

		strData.SetLength(maxLength);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to \"%s\"", pszDesc, *strTemp, *strData));
	}
}





TProperty_IDString::TProperty_IDString() // FUNCTION: SHH 0x100ec6d0 // FUNCTION: SHH360 0x82c3bb70
	: maxLength(0)
{
}

void TProperty_IDString::SetConstraints(int _maxLen) // FUNCTION: SHH 0x100ec730 // FUNCTION: SHH360 0x82c34280
{
	maxLength = _maxLen;
}

void TProperty_IDString::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ec750 // FUNCTION: SHH360 0x82c34288
{
	TProperty::InitProperty(pProperty);
	const TProperty_IDString* pSource = static_cast<const TProperty_IDString*>(pProperty);
	SetConstraints(pSource->maxLength);
}

bool TProperty_IDString::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ec790 // FUNCTION: SHH360 0x82c342d8
{
	const TProperty_IDString* pSource = static_cast<const TProperty_IDString*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && maxLength == pSource->maxLength;
}

void TProperty_IDString::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ec7e0 // FUNCTION: SHH360 0x82c34338
{
	SetValue(aPropertyDataPtr, TIDString(strValue), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}





TString TProperty_IDString::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ec870 // FUNCTION: SHH360 0x82c343a8
{
	return GetValue(pCurrent, nArrayIndex).ToString();
}






TString TProperty_IDString::GetConstraintsString() const // FUNCTION: SHH 0x100ec900 // FUNCTION: SHH360 0x82c36b38
{
	return maxLength ? TString("max length: %d %s", maxLength, *TProperty::GetConstraintsString()) : TProperty::GetConstraintsString();
}

void TProperty_IDString::ConstrainItemData(void* aPropertyDataPtr, TIDString& strData) // FUNCTION: SHH 0x100eca50 // FUNCTION: SHH360 0x82c36bf8
{

	TString strTemp = strData.ToString();

	if (strTemp.Length() > maxLength)
	{
		TString strPrev(strTemp);

		strTemp.SetLength(maxLength);
		strData = TIDString(strTemp);

		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to \"%s\"", pszDesc, *strPrev, *strTemp));
	}

}





TProperty_LongIDString::TProperty_LongIDString() // FUNCTION: SHH 0x100ecbc0 // FUNCTION: SHH360 0x82c3bbb8
	: maxLength(0)
{
}

void TProperty_LongIDString::SetConstraints(int _maxLen) // FUNCTION: SHH 0x100ecc20 // FUNCTION: SHH360 0x82c34400
{
	maxLength = _maxLen;
}

void TProperty_LongIDString::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ecc40 // FUNCTION: SHH360 0x82c34408
{
	TProperty::InitProperty(pProperty);
	const TProperty_LongIDString* pSource = static_cast<const TProperty_LongIDString*>(pProperty);
	SetConstraints(pSource->maxLength);
}

bool TProperty_LongIDString::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ecc80 // FUNCTION: SHH360 0x82c34458
{
	const TProperty_LongIDString* pSource = static_cast<const TProperty_LongIDString*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && maxLength == pSource->maxLength;
}

void TProperty_LongIDString::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eccd0 // FUNCTION: SHH360 0x82c344b8
{
	SetValue(aPropertyDataPtr, TIDString(strValue), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}





TString TProperty_LongIDString::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ecd60 // FUNCTION: SHH360 0x82c34528
{
	return GetValue(pCurrent, nArrayIndex).ToString();
}






TString TProperty_LongIDString::GetConstraintsString() const // FUNCTION: SHH 0x100ecdf0 // FUNCTION: SHH360 0x82c36da8
{
	return maxLength ? TString("max length: %d %s", maxLength, *TProperty::GetConstraintsString()) : TProperty::GetConstraintsString();
}

void TProperty_LongIDString::ConstrainItemData(void* aPropertyDataPtr, TIDString& strData) // FUNCTION: SHH 0x100ecf40 // FUNCTION: SHH360 0x82c36e68
{

	TString strTemp = strData.ToString();

	if (strTemp.Length() > maxLength)
	{
		TString strPrev(strTemp);

		strTemp.SetLength(maxLength);
		strData = TIDString(strTemp);

		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to \"%s\"", pszDesc, *strPrev, *strTemp));
	}

}





void TProperty_DropList::SetConstraints(const TArray<char const *>& aDropStringArray) // FUNCTION: SHH 0x100ed0b0 // FUNCTION: SHH360 0x82c3c468
{
	dChoose = aDropStringArray;
}

void TProperty_DropList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ed0d0 // FUNCTION: SHH360 0x82c34580
{
	TProperty::InitProperty(pProperty);
	const TProperty_DropList* pSource = static_cast<const TProperty_DropList*>(pProperty);
	SetConstraints(pSource->dChoose);
}

bool TProperty_DropList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ed110 // FUNCTION: SHH360 0x82c37850
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_DropList* pSource = static_cast<const TProperty_DropList*>(pProperty);
		if (dChoose.Length() == pSource->dChoose.Length())
		{
			bEqual = true;
			for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
			{
				if (StrCmp(dChoose[i], pSource->dChoose[i]))
				{
					bEqual = false;
					break;
				}
			}
		}
	}
	return bEqual;
}





void TProperty_DropList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ed1d0 // FUNCTION: SHH360 0x82c37900
{
	int nIndex = -1;
	for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
	{
		if (!StrCmp(dChoose[i], *strValue))
		{
			nIndex = i;
			break;
		}
	}
	SetValue(aPropertyDataPtr, nIndex, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}



TString TProperty_DropList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ed280 // FUNCTION: SHH360 0x82c37a18
{
	int nIndex = GetValue(pCurrent, nArrayIndex);
	ASSERTMSG(nIndex < dChoose.Length(), TString("A class has a drop list of property '%s' value of %d, and there are only %d entries in the list!", pszDesc, nIndex, dChoose.Length()));
	return nIndex >= 0 ? dChoose.At(nIndex) : "{ Undefined }";
}

void TProperty_DropList::SerializeList(TArchive& aArchive, TArray<int>& aDataArray) // FUNCTION: SHH 0x100ed3e0 // Verify the growth loop and virtual item serialization. // FUNCTION: SHH360 0x82c3bc00

{


	int nCount = aDataArray.Length();

	aArchive << nCount;

	if (aArchive.IsReading())
	{
		int nOriginalCount = aDataArray.Length();

		aDataArray.SetLength(nCount, 0);

		for (int i = nOriginalCount; i < nCount; ++i)
			aDataArray[i] = -1;
	}

	for (int i = 0; i < nCount; ++i)

		SerializeItem(aArchive, aDataArray[i]);

}
void TProperty_DropList::SerializeItem(TArchive& aArchive, int& nData) // FUNCTION: SHH 0x100ed4c0 // FUNCTION: SHH360 0x82c37b10
{
	if (aArchive.IsReading())
	{
		char szType[MAX_SERIALIZE_STRING_LENGTH];

		int nLength;
		aArchive << nLength;

		ASSERTMSG(nLength < MAX_SERIALIZE_STRING_LENGTH, TString("Drop list property longer than 255 bytes!"));

		aArchive.Serialize(szType, nLength);
		szType[nLength] = '\0';

		for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
		{
			if (StrCmp(dChoose[i], szType) == 0)
			{
				nData = i;
				break;
			}
		}
	}
	else
	{
		TString strType(nData >= 0 ? dChoose[nData] : "{ Undefined }");
		aArchive << strType;
	}
}

void TProperty_DropList::ConstrainItemData(void* aPropertyDataPtr, int& nData) // FUNCTION: SHH 0x100ed710 // FUNCTION: SHH360 0x82c37d00
{
	if (nData < 0 || nData > dChoose.Length() - 1)
	{
		int nPrev = nData;
		nData = MathRange(0, nData, dChoose.Length() - 1);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to index %d.  Constraining to index %d : \"%s\"", pszDesc, nPrev, nData, *dChoose[nData])); // Original bug: dereferences const char*.
	}
}






void TProperty_StringDropList::SetConstraints(const TArray<char const *>& aDropStringArray) // FUNCTION: SHH 0x100ed880 // FUNCTION: SHH360 0x82c3c470
{
	dChoose = aDropStringArray;
}

void TProperty_StringDropList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ed8a0 // FUNCTION: SHH360 0x82c345d0
{
	TProperty::InitProperty(pProperty);
	const TProperty_StringDropList* pSource = static_cast<const TProperty_StringDropList*>(pProperty);
	SetConstraints(pSource->dChoose);
}

bool TProperty_StringDropList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ed8e0 // FUNCTION: SHH360 0x82c37df8
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_StringDropList* pSource = static_cast<const TProperty_StringDropList*>(pProperty);
		if (dChoose.Length() == pSource->dChoose.Length())
		{
			bEqual = true;
			for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
			{
				if (StrCmp(dChoose[i], pSource->dChoose[i]))
				{
					bEqual = false;
					break;
				}
			}
		}
	}
	return bEqual;
}





void TProperty_StringDropList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ed9a0 // FUNCTION: SHH360 0x82c34620
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TProperty_StringDropList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ed9f0 // FUNCTION: SHH360 0x82c34678
{
	return GetValue(pCurrent, nArrayIndex);
}

void TProperty_StringDropList::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x100eda30 // FUNCTION: SHH360 0x82c37ea8
{
	if (!dChoose.IsEmpty())
	{
		bool bFound = false;
		for (int ii = 0, iTotal = dChoose.Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(dChoose[ii], *strData))
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, *strData, *dChoose[0])); // Original bug: dereferences const char*.
			strData = dChoose[0];
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to default \"\"", pszDesc, *strData));
		strData.Empty();
	}
}







void TProperty_DropIDList::SetConstraints(const TArray<TIDString>& aDropIDStringArray) // FUNCTION: SHH 0x100edc80 // FUNCTION: SHH360 0x82c3c478
{
	dChoose = aDropIDStringArray;
}

void TProperty_DropIDList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100edca0 // FUNCTION: SHH360 0x82c346b8
{
	TProperty::InitProperty(pProperty);
	const TProperty_DropIDList* pSource = static_cast<const TProperty_DropIDList*>(pProperty);
	SetConstraints(pSource->dChoose);
}

bool TProperty_DropIDList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100edce0 // FUNCTION: SHH360 0x82c38148
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_DropIDList* pSource = static_cast<const TProperty_DropIDList*>(pProperty);
		if (dChoose.Length() == pSource->dChoose.Length())
		{
			bEqual = true;
			for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
			{
				if (dChoose[i] != pSource->dChoose[i])
				{
					bEqual = false;
					break;
				}
			}
		}
	}
	return bEqual;
}





void TProperty_DropIDList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100edda0 // FUNCTION: SHH360 0x82c36f88
{
	int nIndex = dChoose.Idx(TIDString(strValue));
	SetValue(aPropertyDataPtr, nIndex, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}






TString TProperty_DropIDList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ede50 // FUNCTION: SHH360 0x82c38220
{




	int nIndex = GetValue(pCurrent, nArrayIndex);
	ASSERTMSG(nIndex < dChoose.Length(), TString("A class has a drop list of property '%s' value of %d, and there are only %d entries in the list!", pszDesc, nIndex, dChoose.Length()));
	return nIndex >= 0 ? dChoose[nIndex].ToString() : TString("{ Undefined }");

}

void TProperty_DropIDList::SerializeList(TArchive& aArchive, TArray<int>& aDataArray) // FUNCTION: SHH 0x100ee030 // Verify the growth loop and virtual item serialization. // FUNCTION: SHH360 0x82c3bda8

{


	int nCount = aDataArray.Length();

	aArchive << nCount;

	if (aArchive.IsReading())
	{
		int nOriginalCount = aDataArray.Length();

		aDataArray.SetLength(nCount, 0);

		for (int i = nOriginalCount; i < nCount; ++i)
			aDataArray[i] = -1;
	}

	for (int i = 0; i < nCount; ++i)

		SerializeItem(aArchive, aDataArray[i]);

}
void TProperty_DropIDList::SerializeItem(TArchive& aArchive, int& nData) // FUNCTION: SHH 0x100ee110 // FUNCTION: SHH360 0x82c38358
{
	if (aArchive.IsReading())
	{
		char szType[MAX_SERIALIZE_STRING_LENGTH];

		int nLength;
		aArchive << nLength;

		ASSERTMSG(nLength < MAX_SERIALIZE_STRING_LENGTH, TString("DropID list property longer than 255 bytes!"));

		aArchive.Serialize(szType, nLength);
		szType[nLength] = '\0';

		TIDString strType(szType);

		for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
		{
			if (dChoose[i] == strType)
			{
				nData = i;
				break;
			}
		}
	}
	else
	{


		TString strType(nData >= 0 ? dChoose[nData].ToString() : TString("{ Undefined }"));
		aArchive << strType;
	}
}



void TProperty_DropIDList::ConstrainItemData(void* aPropertyDataPtr, int& nData) // FUNCTION: SHH 0x100ee4e0 // FUNCTION: SHH360 0x82c38578
{
	if (nData < 0 || nData > dChoose.Length() - 1)
	{
		int nPrev = nData;
		nData = MathRange(0, nData, dChoose.Length() - 1);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to index %d.  Constraining to index %d : \"%s\"", pszDesc, nPrev, nData, dChoose[nData].ToCharPtr()));
	}
}








void TProperty_StringDropIDList::SetConstraints(const TArray<TIDString>& aDropIDStringArray) // FUNCTION: SHH 0x100ee650 // FUNCTION: SHH360 0x82c3c480
{
	dChoose = aDropIDStringArray;
}

void TProperty_StringDropIDList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ee670 // FUNCTION: SHH360 0x82c34708
{
	TProperty::InitProperty(pProperty);
	const TProperty_StringDropIDList* pSource = static_cast<const TProperty_StringDropIDList*>(pProperty);
	SetConstraints(pSource->dChoose);
}

bool TProperty_StringDropIDList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ee6b0 // FUNCTION: SHH360 0x82c38668
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_StringDropIDList* pSource = static_cast<const TProperty_StringDropIDList*>(pProperty);
		if (dChoose.Length() == pSource->dChoose.Length())
		{
			bEqual = true;
			for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
			{
				if (dChoose[i] != pSource->dChoose[i])
				{
					bEqual = false;
					break;
				}
			}
		}
	}
	return bEqual;
}





void TProperty_StringDropIDList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ee770 // FUNCTION: SHH360 0x82c34758
{
	SetValue(aPropertyDataPtr, TIDString(strValue), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}





TString TProperty_StringDropIDList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ee800 // FUNCTION: SHH360 0x82c347c8
{
	return GetValue(pCurrent, nArrayIndex).ToString();
}






void TProperty_StringDropIDList::ConstrainItemData(void* aPropertyDataPtr, TIDString& strData) // FUNCTION: SHH 0x100ee890 // FUNCTION: SHH360 0x82c38740
{
	if (!dChoose.IsEmpty())
	{
		bool bFound = false;
		for (int ii = 0, iTotal = dChoose.Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(dChoose[ii].ToCharPtr(), strData.ToCharPtr()))
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, strData.ToCharPtr(), dChoose[0].ToCharPtr()));
			strData = dChoose[0];
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to default \"\"", pszDesc, strData.ToCharPtr()));
		strData = TIDString("");
	}
}









void TProperty_DynamicDropIDStrList::SetConstraints(const TArray<TIDString>& aDropStringArray) // FUNCTION: SHH 0x100eeb00 // FUNCTION: SHH360 0x82c34820
{
	m_pDropIDStrArray = &aDropStringArray;
}

void TProperty_DynamicDropIDStrList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100eeb20 // FUNCTION: SHH360 0x82c34828
{
	TProperty::InitProperty(pProperty);
	const TProperty_DynamicDropIDStrList* pSource = static_cast<const TProperty_DynamicDropIDStrList*>(pProperty);
	SetConstraints(*pSource->m_pDropIDStrArray);
}

bool TProperty_DynamicDropIDStrList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100eeb60 // FUNCTION: SHH360 0x82c34878
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_DynamicDropIDStrList* pSource = static_cast<const TProperty_DynamicDropIDStrList*>(pProperty);
		if (m_pDropIDStrArray == pSource->m_pDropIDStrArray)
		{
			bEqual = true;
		}
	}
	return bEqual;
}




void TProperty_DynamicDropIDStrList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eebb0 // FUNCTION: SHH360 0x82c348c0
{
	SetValue(aPropertyDataPtr, TIDString(strValue), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}





TString TProperty_DynamicDropIDStrList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100eec40 // FUNCTION: SHH360 0x82c34930
{
	return GetValue(pCurrent, nArrayIndex).ToString();
}






void TProperty_DynamicDropIDStrList::ConstrainItemData(void* aPropertyDataPtr, TIDString& strData) // FUNCTION: SHH 0x100eecd0 // FUNCTION: SHH360 0x82c389d0
{
	if (m_pDropIDStrArray && !m_pDropIDStrArray->IsEmpty())
	{
		bool bFound = false;
		for (int ii = 0, iTotal = m_pDropIDStrArray->Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(m_pDropIDStrArray->At(ii).ToCharPtr(), strData.ToCharPtr()))
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, strData.ToCharPtr(), m_pDropIDStrArray->At(0).ToCharPtr()));
			strData = m_pDropIDStrArray->At(0);
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to default \"\"", pszDesc, strData.ToCharPtr()));
		strData = TIDString("");
	}
}









const TArray<TIDString>* TProperty_DataDropIDStrList::GetDropIDStrArray(void* const aPropertyDataPtr) // FUNCTION: SHH 0x100eef50 // FUNCTION: SHH360 0x82c34988
{
	return reinterpret_cast<const TDropIDStrArray*>(static_cast<const char*>(aPropertyDataPtr) + m_nIDStrArrayOffset);
}

void TProperty_DataDropIDStrList::SetConstraints(int nIDStrArrayOffset) // FUNCTION: SHH 0x100eef70 // FUNCTION: SHH360 0x82c34998
{
	m_nIDStrArrayOffset = nIDStrArrayOffset;
}

void TProperty_DataDropIDStrList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100eef90 // FUNCTION: SHH360 0x82c349a0
{
	TProperty::InitProperty(pProperty);
	const TProperty_DataDropIDStrList* pSource = static_cast<const TProperty_DataDropIDStrList*>(pProperty);
	SetConstraints(pSource->m_nIDStrArrayOffset);
}

bool TProperty_DataDropIDStrList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100eefd0 // FUNCTION: SHH360 0x82c349f0
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_DataDropIDStrList* pSource = static_cast<const TProperty_DataDropIDStrList*>(pProperty);
		if (m_nIDStrArrayOffset == pSource->m_nIDStrArrayOffset)
		{
			bEqual = true;
		}
	}
	return bEqual;
}




void TProperty_DataDropIDStrList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ef020 // FUNCTION: SHH360 0x82c34a38
{
	SetValue(aPropertyDataPtr, TIDString(strValue), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}





TString TProperty_DataDropIDStrList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ef0b0 // FUNCTION: SHH360 0x82c34aa8
{
	return GetValue(pCurrent, nArrayIndex).ToString();
}






void TProperty_DataDropIDStrList::ConstrainItemData(void* aPropertyDataPtr, TIDString& strData) // FUNCTION: SHH 0x100ef140 // FUNCTION: SHH360 0x82c38c68
{
	const TDropIDStrArray* pDropIDStrArray = GetDropIDStrArray(aPropertyDataPtr);
	if (pDropIDStrArray && !pDropIDStrArray->IsEmpty())
	{
		bool bFound = false;
		for (int ii = 0, iTotal = pDropIDStrArray->Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(pDropIDStrArray->At(ii).ToCharPtr(), strData.ToCharPtr()))
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, strData.ToCharPtr(), pDropIDStrArray->At(0).ToCharPtr()));
			strData = pDropIDStrArray->At(0);
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to default \"\"", pszDesc, strData.ToCharPtr()));
		strData = TIDString("");
	}
}










void TProperty_DynamicDropList::SetConstraints(const TArray<TString>& aDropStringArray) // FUNCTION: SHH 0x100ef3c0 // FUNCTION: SHH360 0x82c34b00
{
	m_pDropStringArray = &aDropStringArray;
}

void TProperty_DynamicDropList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ef3e0 // FUNCTION: SHH360 0x82c34b08
{
	TProperty::InitProperty(pProperty);
	const TProperty_DynamicDropList* pSource = static_cast<const TProperty_DynamicDropList*>(pProperty);
	SetConstraints(*pSource->m_pDropStringArray);
}

bool TProperty_DynamicDropList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ef420 // FUNCTION: SHH360 0x82c34b58
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_DynamicDropList* pSource = static_cast<const TProperty_DynamicDropList*>(pProperty);
		if (m_pDropStringArray == pSource->m_pDropStringArray)
		{
			bEqual = true;
		}
	}
	return bEqual;
}




void TProperty_DynamicDropList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ef470 // FUNCTION: SHH360 0x82c34ba0
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TProperty_DynamicDropList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ef4c0 // FUNCTION: SHH360 0x82c34bf8
{
	return GetValue(pCurrent, nArrayIndex);
}

void TProperty_DynamicDropList::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x100ef500 // FUNCTION: SHH360 0x82c38f08
{
	if (m_pDropStringArray && !m_pDropStringArray->IsEmpty())
	{
		bool bFound = false;
		for (int ii = 0, iTotal = m_pDropStringArray->Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(*m_pDropStringArray->At(ii), *strData))
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, *strData, *m_pDropStringArray->At(0)));
			strData = m_pDropStringArray->At(0);
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to default \"\"", pszDesc, *strData));
		strData.Empty();
	}
}







const TArray<TString>* TProperty_DataDropList::GetDropStringArray(void* const aPropertyDataPtr) // FUNCTION: SHH 0x100ef760 // FUNCTION: SHH360 0x82c34c38
{
	return reinterpret_cast<const TDropStringArray*>(static_cast<const char*>(aPropertyDataPtr) + m_nStringArrayOffset);
}

void TProperty_DataDropList::SetConstraints(int nStringArrayOffset) // FUNCTION: SHH 0x100ef780 // FUNCTION: SHH360 0x82c34c48
{
	m_nStringArrayOffset = nStringArrayOffset;
}

void TProperty_DataDropList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ef7a0 // FUNCTION: SHH360 0x82c34c50
{
	TProperty::InitProperty(pProperty);
	const TProperty_DataDropList* pSource = static_cast<const TProperty_DataDropList*>(pProperty);
	SetConstraints(pSource->m_nStringArrayOffset);
}

bool TProperty_DataDropList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ef7e0 // FUNCTION: SHH360 0x82c34ca0
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_DataDropList* pSource = static_cast<const TProperty_DataDropList*>(pProperty);
		if (m_nStringArrayOffset == pSource->m_nStringArrayOffset)
		{
			bEqual = true;
		}
	}
	return bEqual;
}




void TProperty_DataDropList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ef830 // FUNCTION: SHH360 0x82c34ce8
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TProperty_DataDropList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ef880 // FUNCTION: SHH360 0x82c34d40
{
	return GetValue(pCurrent, nArrayIndex);
}

void TProperty_DataDropList::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x100ef8c0 // FUNCTION: SHH360 0x82c39160
{
	const TDropStringArray* pDropStringArray = GetDropStringArray(aPropertyDataPtr);
	if (pDropStringArray && !pDropStringArray->IsEmpty())
	{
		bool bFound = false;
		for (int ii = 0, iTotal = pDropStringArray->Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(*pDropStringArray->At(ii), *strData))
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, *strData, *pDropStringArray->At(0)));
			strData = pDropStringArray->At(0);
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to default \"\"", pszDesc, *strData));
		strData.Empty();
	}
}








TProperty* TProperty_Group::NewProperty() const // FUNCTION: SHH 0x100efb20 // FUNCTION: SHH360 0x82c3b6c8
{
	return new TProperty_Group(pCreatedFile, nCreatedLine);
}

void* TProperty_Group::GetPropertyDataPtrForItem(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100efbf0 // FUNCTION: SHH360 0x82c34d80
{
	return aPropertyDataPtr;
}

void TProperty_Group::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100efc00 // FUNCTION: SHH360 0x82c34d88
{
	SerializeItem(aArchive, GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex),
		GetPropertyDataPtrForItem(aPropertyDataPtrDefault, nArrayIndex));
}
void TProperty_Group::Constrain(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100efc60 // FUNCTION: SHH360 0x82c34e00
{
	ConstrainItem(GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex));
}





void* TProperty_FilterGroupInterface::GetPropertyDataPtrForFilterIndex(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100efca0 // FUNCTION: SHH360 0x82c34e58
{
	return static_cast<char*>(aPropertyDataPtr) + offset;
}

void TProperty_FilterGroupInterface::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100efcc0 // FUNCTION: SHH360 0x82c37008
{
	int nIndex = m_aDropStringArray.Idx(*strValue);

	SetFilterIndex(nIndex, aPropertyDataPtr, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TProperty_FilterGroupInterface::GetString(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100efd30 // FUNCTION: SHH360 0x82c393c0
{
	return TString(m_aDropStringArray[GetFilterIndex(aPropertyDataPtr, nArrayIndex)]);
}

int TProperty_FilterGroupInterface::GetValidChildCount(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100efd90 // FUNCTION: SHH360 0x82c39430
{
	int nFilterIndex = GetFilterIndex(aPropertyDataPtr, nArrayIndex);
	int nFirst = m_aFilterIndexArray[nFilterIndex];
	int nLast = m_aFilterIndexArray[nFilterIndex + 1];

	return nLast - nFirst;
}

bool TProperty_FilterGroupInterface::IsChildValid(int nIndex, void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100efdf0 // FUNCTION: SHH360 0x82c394a0
{
	int nFilterIndex = GetFilterIndex(aPropertyDataPtr, nArrayIndex);

	if (nFilterIndex >= m_aFilterIndexArray.Length() - 2)
	{
		nFilterIndex = m_aFilterIndexArray.Length() - 2;
		SetFilterIndex(nFilterIndex, aPropertyDataPtr, nArrayIndex);
	}

	int nFirst = m_aFilterIndexArray[nFilterIndex];
	int nLast = m_aFilterIndexArray[nFilterIndex + 1];

	return nIndex >= nFirst && nIndex < nLast;
}


bool TProperty_FilterGroupInterface::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100efeb0 // FUNCTION: SHH360 0x82c39558
{
	bool bIsEqual = false;

	TProperty_FilterGroupInterface* pFilterGroup = rtti_cast<TProperty_FilterGroupInterface>(pProperty2);
	if (pFilterGroup)
	{
		if (GetFilterIndex(aPropertyDataPtr, nArrayIndex) == pFilterGroup->GetFilterIndex(aPropertyDataPtr2, nArrayIndex))
		{
			if (TProperty_GroupInterface::IsEqualItem(aPropertyDataPtr, pProperty2, aPropertyDataPtr2, aPropertyDataPtrDefault, nArrayIndex))
				bIsEqual = true;
		}
	}

	return bIsEqual;
}

void TProperty_FilterGroupInterface::Constrain(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eff40 // FUNCTION: SHH360 0x82c39638
{
	int nData = GetFilterIndex(aPropertyDataPtr, nArrayIndex);
	if (nData < 0 || nData > m_aDropStringArray.Length() - 1)
	{
		int nPrev = nData;
		nData = MathRange(0, nData, m_aDropStringArray.Length() - 1);
		SetFilterIndex(nData, aPropertyDataPtr, nArrayIndex);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to index %d.  Constraining to %d : \"%s\"", pszDesc, nPrev, nData, *m_aDropStringArray[nData])); // Original bug: dereferences const char*.
	}
	TProperty_Group::Constrain(aPropertyDataPtr, nArrayIndex);
}








TProperty* TProperty_FilterGroup::NewProperty() const // FUNCTION: SHH 0x100f00f0 // FUNCTION: SHH360 0x82c3b738
{
	return new TProperty_FilterGroup(pCreatedFile, nCreatedLine);
}

int& TProperty_FilterGroup::GetFilterData(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f0190 // FUNCTION: SHH360 0x82c34e68
{
	ASSERT(aPropertyDataPtr);
	return *static_cast<int*>(GetPropertyDataPtrForFilterIndex(aPropertyDataPtr, nArrayIndex));
}

int TProperty_FilterGroup::GetFilterIndex(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f01f0 // FUNCTION: SHH360 0x82c34ec8
{
	bool bUninit = true;

	if (aPropertyDataPtr)
	{
		if (!maxItem || (nArrayIndex >= 0 && nArrayIndex < GetListLength(aPropertyDataPtr)))
			bUninit = false;
	}

	return bUninit ? 0 : GetFilterData(aPropertyDataPtr, nArrayIndex);
}



void TProperty_FilterGroup::SetFilterIndex(int nFilterIndex, void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f0270 // FUNCTION: SHH360 0x82c34f60
{
	GetFilterData(aPropertyDataPtr, nArrayIndex) = nFilterIndex;
}

void TProperty_FilterGroup::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault) // FUNCTION: SHH 0x100f02a0 // FUNCTION: SHH360 0x82c34fa8
{
	if (aPropertyDataPtr)
	{
		aArchive << GetFilterData(aPropertyDataPtr, -1);
	}
	TProperty_GroupInterface::SerializeItem(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault);
}






TProperty* TProperty_FilterGroupBool::NewProperty() const // FUNCTION: SHH 0x100f02f0 // FUNCTION: SHH360 0x82c3b7b0
{
	return new TProperty_FilterGroupBool(pCreatedFile, nCreatedLine);
}

bool& TProperty_FilterGroupBool::GetFilterData(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f0390 // FUNCTION: SHH360 0x82c35018
{
	ASSERT(aPropertyDataPtr);
	return *static_cast<bool*>(GetPropertyDataPtrForFilterIndex(aPropertyDataPtr, nArrayIndex));
}

int TProperty_FilterGroupBool::GetFilterIndex(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f03f0 // FUNCTION: SHH360 0x82c35078
{
	bool bUninit = true;

	if (aPropertyDataPtr)
	{
		if (!maxItem || (nArrayIndex >= 0 && nArrayIndex < GetListLength(aPropertyDataPtr)))
			bUninit = false;
	}



	return bUninit ? 0 : (GetFilterData(aPropertyDataPtr, nArrayIndex) ? 1 : 0);
}

void TProperty_FilterGroupBool::SetFilterIndex(int nFilterIndex, void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f0480 // FUNCTION: SHH360 0x82c35120
{
	GetFilterData(aPropertyDataPtr, nArrayIndex) = nFilterIndex;
}

void TProperty_FilterGroupBool::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault) // FUNCTION: SHH 0x100f04c0 // FUNCTION: SHH360 0x82c35170
{
	if (aPropertyDataPtr)
	{
		aArchive << GetFilterData(aPropertyDataPtr, -1);
	}
	TProperty_GroupInterface::SerializeItem(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault);
}






TProperty* TProperty_IGroup::NewProperty() const // FUNCTION: SHH 0x100f0510 // FUNCTION: SHH360 0x82c3b828
{
	return new TProperty_IGroup;
}

void* TProperty_IGroup::GetPropertyDataPtrForItem(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f0590 // FUNCTION: SHH360 0x82c351e0
{
	return aPropertyDataPtr;
}

void TProperty_IGroup::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100f05a0 // FUNCTION: SHH360 0x82c351e8
{
	SerializeItem(aArchive, GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex),
		GetPropertyDataPtrForItem(aPropertyDataPtrDefault, nArrayIndex));
}
void TProperty_IGroup::Constrain(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f0600 // FUNCTION: SHH360 0x82c35260
{
	ConstrainItem(GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex));
}





TProperty* TProperty_IGroupPtr::NewProperty() const // FUNCTION: SHH 0x100f0640 // FUNCTION: SHH360 0x82c3b8a0
{
	return new TProperty_IGroupPtr;
}

void* TProperty_IGroupPtr::GetPropertyDataPtrForItem(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f06c0 // FUNCTION: SHH360 0x82c352b8
{
	ASSERT(aPropertyDataPtr);
	void* pData = *static_cast<void**>(GetPropertyDataPtr(aPropertyDataPtr));
	return pData;
}

void TProperty_IGroupPtr::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100f0720 // FUNCTION: SHH360 0x82c35328
{
	SerializeItem(aArchive, GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex),
		GetPropertyDataPtrForItem(aPropertyDataPtrDefault, nArrayIndex));
}
void TProperty_IGroupPtr::Constrain(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f0780 // FUNCTION: SHH360 0x82c353a0
{
	ConstrainItem(GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex));
}





void TProperty_FlagBit::SetConstraints(unsigned int _nMask) // FUNCTION: SHH 0x100f07c0 // FUNCTION: SHH360 0x82c353f8
{
	nMask = _nMask;
}

void TProperty_FlagBit::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100f07e0 // FUNCTION: SHH360 0x82c35400
{
	TProperty::InitProperty(pProperty);
	const TProperty_FlagBit* pSource = static_cast<const TProperty_FlagBit*>(pProperty);
	SetConstraints(pSource->nMask);
}

TProperty* TProperty_FlagBit::NewProperty() const // FUNCTION: SHH 0x100f0820 // FUNCTION: SHH360 0x82c35450
{
	return new TProperty_FlagBit;
}

bool TProperty_FlagBit::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100f08a0 // FUNCTION: SHH360 0x82c354c8
{
	const TProperty_FlagBit* pSource = static_cast<const TProperty_FlagBit*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && nMask == pSource->nMask;
}

// FUNCTION: SHH 0x100f08f0 // FUNCTION: SHH360 0x82c35528
int TProperty_FlagBit::GetListLength(void* const aPropertyDataPtr) const {
	ASSERTMSG(false, TString("TProperty_FlagBit - not a list!"));
	return 0;
}

// FUNCTION: SHH 0x100f09d0 // FUNCTION: SHH360 0x82c355b8
unsigned int TProperty_FlagBit::GetValue(void* const aPropertyDataPtr, short nArrayIndex) const {
	ASSERTMSG(!maxItem, TString("TProperty_FlagBit - not a list!"));
	return aPropertyDataPtr ? (GetData(aPropertyDataPtr) & nMask) : 0;
}

// FUNCTION: SHH 0x100f0ae0 // FUNCTION: SHH360 0x82c35680
void TProperty_FlagBit::SetValue(void* aPropertyDataPtr, bool fOn, short nArrayIndex) const {
	ASSERTMSG(!maxItem, TString("TProperty_FlagBit - not a list!"));
	GetData(aPropertyDataPtr) = fOn ? GetData(aPropertyDataPtr) | nMask : GetData(aPropertyDataPtr) & ~nMask;
}

// FUNCTION: SHH 0x100f0c20 // FUNCTION: SHH360 0x82c35770
void TProperty_FlagBit::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) {
	SetValue(aPropertyDataPtr, EqualsI(strValue.GetBufPtr(), "true") || EqualsI(strValue.GetBufPtr(), "on") || EqualsI(strValue.GetBufPtr(), "1"), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TProperty_FlagBit::GetString(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f0cf0 // FUNCTION: SHH360 0x82c35820
{
	return TString((GetValue(aPropertyDataPtr, nArrayIndex) & nMask) == nMask ? "On" : "Off");
}

unsigned int& TProperty_FlagBit::GetData(void* const aPropertyDataPtr) const // FUNCTION: SHH 0x100f0d60 // FUNCTION: SHH360 0x82c358a0
{
	ASSERT(aPropertyDataPtr);
	return *static_cast<unsigned int*>(GetPropertyDataPtr(aPropertyDataPtr));
}

bool TProperty_FlagBit::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100f0db0 // The RTTI-cast receiver and comparison result still reserve a smaller frame. // FUNCTION: SHH360 0x82c39790
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_FlagBit>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);

}
void TProperty_FlagBit::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100f0e10 // FUNCTION: SHH360 0x82c35910
{
	unsigned int nValue = GetValue(aPropertyDataPtr, nArrayIndex);
	aArchive << nValue;
	SetValue(aPropertyDataPtr, (nValue & nMask) != 0, nArrayIndex);
}


void TProperty_FlagBit::Constrain(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f0e80 // FUNCTION: SHH360 0x82c359a0
{
	unsigned int nValue = GetValue(aPropertyDataPtr, nArrayIndex);
	SetValue(aPropertyDataPtr, (nValue & nMask) != 0, nArrayIndex);
}





void TProperty_Flags::SetConstraints(const TArray<TProperty_FlagBit *>& aPropertyFlagBitArray) // FUNCTION: SHH 0x100f0ee0 // FUNCTION: SHH360 0x82c3bf50
{
	for (int i = 0, nCount = aPropertyFlagBitArray.Length(); i < nCount; ++i)
	{
		TProperty_FlagBit* pFlag = static_cast<TProperty_FlagBit*>(aPropertyFlagBitArray[i]->DuplicateProperty());
		dBitList.Add(pFlag);
	}
}
void TProperty_Flags::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100f0f50 // FUNCTION: SHH360 0x82c35a08
{
	TProperty::InitProperty(pProperty);
	const TProperty_Flags* pSource = static_cast<const TProperty_Flags*>(pProperty);
	SetConstraints(pSource->dBitList);
	m_bDestroyChildren = pSource->m_bDestroyChildren;
}

void TProperty_Flags::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f0fa0 // FUNCTION: SHH360 0x82c35a60
{
	Warning(WARNING_LevelDesign, TString("Unable to set property %s because it is a Flags group", pszDesc));
}

TString TProperty_Flags::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100f1070 // FUNCTION: SHH360 0x82c39840
{
	TString strValue("{");
	unsigned int nBits = GetValue(pCurrent, nArrayIndex);


	bool bFirst = true;
	for (int i = 0; i < dBitList.Length(); ++i)
	{
		if ((nBits & dBitList[i]->nMask) == dBitList[i]->nMask)
		{
			if (bFirst)
			{
				bFirst = false;
			}
			else
			{
				strValue += " + ";
			}

			strValue += dBitList[i]->pszDesc;
		}
	}

	strValue += "}";

	return strValue;
}
void TProperty_Flags::ConstrainItemData(void* aPropertyDataPtr, unsigned int& nData) // FUNCTION: SHH 0x100f1210 // FUNCTION: SHH360 0x82c35b00
{
}





void TProperty_Controller::SetConstraints(const TArray<char const *>& aGroupDescArray, const TArray<TProperty_Group *>& aPropertyGroupArray, const TArray<TControllerHandler>& aControllerHandlerArray) // FUNCTION: SHH 0x100f1220 // FUNCTION: SHH360 0x82c39a68
{
	for (int i = 0, nCount = aPropertyGroupArray.Length(); i < nCount; ++i)
	{
		AddChildGroup(aGroupDescArray[i], aPropertyGroupArray[i]
			? static_cast<TProperty_Group*>(aPropertyGroupArray[i]->DuplicateProperty()) : 0, aControllerHandlerArray[i]);
	}
}
void TProperty_Controller::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100f12e0 // FUNCTION: SHH360 0x82c35b08
{
	TProperty::InitProperty(pProperty);
	const TProperty_Controller* pSource = static_cast<const TProperty_Controller*>(pProperty);
	SetConstraints(pSource->dDesc, pSource->dChild, pSource->dControllerHandlers);
	m_bDestroyChildren = pSource->m_bDestroyChildren;
}

bool TProperty_Controller::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100f1340 // FUNCTION: SHH360 0x82c35b68
{
	return false;
}









TArray<TProperty *>* TProperty_Controller::GetChildren() // FUNCTION: SHH 0x100f1350 // FUNCTION: SHH360 0x82c35b70
{
	// The engine exposes the group-pointer array through its property interface.
	return reinterpret_cast<TArray<TProperty*>*>(&dChild);
}
void TProperty_Controller::AddChildGroup(const char* pszDesc, TProperty_Group* pChild, const TControllerHandler& aControllerHandler) // FUNCTION: SHH 0x100f1370 // FUNCTION: SHH360 0x82c3c1f8
{
	dDesc.Add(pszDesc);
	dChild.Add(pChild);
	dControllerHandlers.Add(aControllerHandler);
}

TControllerInterface<int,void>& TProperty_Controller::GetController(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f13b0 // FUNCTION: SHH360 0x82c35b78
{
	return GetData(aPropertyDataPtr, nArrayIndex);
}

TControllerInterface<int,void>* TProperty_Controller::GetSafeControllerPtr(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f13e0 // FUNCTION: SHH360 0x82c35b88
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == -1 ? 0 : &GetController(aPropertyDataPtr, nArrayIndex);
}

void* TProperty_Controller::GetPropertyDataPtrForChildGroup(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f1440 // FUNCTION: SHH360 0x82c370a0
{
	TControllerInterface<int, void>* pController = GetSafeControllerPtr(aPropertyDataPtr, nArrayIndex);
	return pController ? pController->GetData() : 0;
}


int TProperty_Controller::GetValue(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f1490 // FUNCTION: SHH360 0x82c35be8
{
	bool bUninitialized = true;
	if (aPropertyDataPtr && (!maxItem || (nArrayIndex >= 0 && nArrayIndex < GetListLength(aPropertyDataPtr))))
	{
		bUninitialized = false;
	}
	return bUninitialized ? -1 : GetController(aPropertyDataPtr, nArrayIndex).m_nTrait;
}






void TProperty_Controller::SetValue(void* aPropertyDataPtr, const int& nValue, short nArrayIndex) // FUNCTION: SHH 0x100f1510 // FUNCTION: SHH360 0x82c39c60
{
	ASSERT(dControllerHandlers.Length());
	TControllerInterface<int, void>& aController = GetController(aPropertyDataPtr, nArrayIndex);

	if (aController.m_pData)
	{
		dControllerHandlers[aController.m_nTrait].aDestructor(aController.m_pData);
		aController.m_pData = 0;
	}

	aController.m_nTrait = nValue;

	if (aController.m_nTrait < 0 || aController.m_nTrait >= dControllerHandlers.Length())
	{
		Warning(WARNING_LevelDesign, TString("Unable to set %s property to index %d.  Constraining to default index 0", pszDesc, aController.m_nTrait));
		aController.m_nTrait = 0;
	}

	if (dControllerHandlers[aController.m_nTrait].aConstructor)
	{
		aController.m_pData = dControllerHandlers[aController.m_nTrait].aConstructor();
	}
}

void TProperty_Controller::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f1700 // FUNCTION: SHH360 0x82c39dd0
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*strValue);

	int nValue = -1;

	for (int ii = 0, iTotal = dDesc.Length(); ii < iTotal; ++ii)
	{
		if (!StrCmp(dDesc[ii], *strValue))
		{
			nValue = ii;
			break;
		}
	}

	SetValue(aPropertyDataPtr, nValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TProperty_Controller::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100f1850 // FUNCTION: SHH360 0x82c39f50
{
	int nIndex = GetValue(pCurrent, nArrayIndex);
	return TString(nIndex != -1 ? dDesc[nIndex] : "{ Undefined }");
}

bool TProperty_Controller::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100f18c0 // FUNCTION: SHH360 0x82c39fd0
{
	bool bReturn = false;
	TProperty_Controller* pPropertyController2 = rtti_cast<TProperty_Controller>(pProperty2);
	TControllerInterface<int, void>* pController = GetSafeControllerPtr(aPropertyDataPtr, nArrayIndex);
	TControllerInterface<int, void>* pController2 = pPropertyController2->GetSafeControllerPtr(aPropertyDataPtr2, nArrayIndex);
	if (pController == pController2)
	{
		bReturn = true;
	}
	else if (pController && pController2 && pController->m_nTrait == pController2->m_nTrait)
	{
		TProperty_Group* pPropertyGroup = dChild[pController->m_nTrait];
		TProperty_Group* pPropertyGroup2 = pPropertyController2->dChild[pController2->m_nTrait];
		if (!pPropertyGroup && !pPropertyGroup2)
		{
			bReturn = true;
		}
		else if (pPropertyGroup && pPropertyGroup2 && pPropertyGroup->dChild.Length() == pPropertyGroup2->dChild.Length())
		{
			void* aGroupPropertyDataPtr = GetPropertyDataPtrForChildGroup(aPropertyDataPtr, nArrayIndex);
			void* aGroupPropertyDataPtr2 = pPropertyController2->GetPropertyDataPtrForChildGroup(aPropertyDataPtr2, nArrayIndex);
			void* aGroupPropertyDataPtrDefault = GetPropertyDataPtrForChildGroup(aPropertyDataPtrDefault, nArrayIndex);
			if (pPropertyGroup->IsEqual(aGroupPropertyDataPtr, pPropertyGroup2, aGroupPropertyDataPtr2, aGroupPropertyDataPtrDefault, -1))
			{
				bReturn = true;
			}
		}
	}
	return bReturn;
}

void TProperty_Controller::SerializeList(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault) // FUNCTION: SHH 0x100f1a50 // FUNCTION: SHH360 0x82c3c258
{
	int nLength = GetListLength(aPropertyDataPtr);
	aArchive << nLength;
	if (aArchive.IsReading())
	{
		for (int ii = GetListLength(aPropertyDataPtr) - 1; ii >= 0; --ii)
		{
			SetValue(aPropertyDataPtr, -1, (short)ii);
		}
		GetList(aPropertyDataPtr).Clear();
		GetList(aPropertyDataPtr).SetLength(nLength, TControllerInterface<int, void>());
	}
	for (int ii = 0; ii < nLength; ++ii)
	{
		SerializeItem(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, (short)ii);
	}
}

void TProperty_Controller::UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char *>& aHash, int nRefType) // FUNCTION: SHH 0x100f1bb0 // FUNCTION: SHH360 0x82c3a198
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ++ii)
	{
		TControllerInterface<int, void>& aController = GetController(aPropertyDataPtr, (short)ii);
		TProperty_Group* pPropertyGroup = dChild[aController.GetTrait()];
		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			pPropertyGroup->UpdateRefLinks(aController.GetData(), aHash, nRefType);
		}
	}
}

bool TProperty_Controller::IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType) // FUNCTION: SHH 0x100f1c80 // FUNCTION: SHH360 0x82c3a2c0
{
	bool bReturn = false;
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ++ii)
	{
		TControllerInterface<int, void>& aController = GetController(aPropertyDataPtr, (short)ii);
		TProperty_Group* pPropertyGroup = dChild[aController.GetTrait()];
		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			if (pPropertyGroup->IsRef(aController.GetData(), nRef, nRefType))
			{
				bReturn = true;
				break;
			}
		}
	}
	return bReturn;
}

void TProperty_Controller::UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType) // FUNCTION: SHH 0x100f1d70 // FUNCTION: SHH360 0x82c3a408
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ++ii)
	{
		TControllerInterface<int, void>& aController = GetController(aPropertyDataPtr, (short)ii);
		TProperty_Group* pPropertyGroup = dChild[aController.GetTrait()];
		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			pPropertyGroup->UpdateRef(aController.GetData(), nRefOld, nRefNew, nRefType);
		}
	}
}

void TProperty_Controller::AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char *>& aRefArray, int nRefType) // FUNCTION: SHH 0x100f1e40 // FUNCTION: SHH360 0x82c3a538
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ++ii)
	{
		TControllerInterface<int, void>& aController = GetController(aPropertyDataPtr, (short)ii);
		TProperty_Group* pPropertyGroup = dChild[aController.GetTrait()];
		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			pPropertyGroup->AccumulateRef(aController.GetData(), aRefArray, nRefType);
		}
	}
}















void TProperty_Controller::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100f1f10 // FUNCTION: SHH360 0x82c3a660
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(pszDesc);

	TControllerInterface<int, void>& aController = GetController(aPropertyDataPtr, nArrayIndex);

	bool bContinue = true;

	if (aArchive.IsReading())
	{
		TString strType;

		aArchive << strType;

		CRASH_TRACE(); CRASH_TRACE_LABEL(*strType);

		if (aController.m_pData)
		{
			ASSERTMSG(aController.m_nTrait != -1, TString("Property controller trait equal to -1, but data is not null.  strType = %s, m_pData = %p", *strType, aController.m_pData));
			dControllerHandlers[aController.m_nTrait].aDestructor(aController.m_pData);
			aController.m_pData = 0;
		}

		aController.m_nTrait = -1;

		for (int ii = 0, iTotal = dDesc.Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(dDesc[ii], *strType))
			{
				aController.m_nTrait = ii;
				break;
			}
		}

		if (aController.m_nTrait < 0)
		{
			if (dDesc.IsEmpty())
			{
				Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"\"", pszDesc, *strType));
			}
			else
			{
				Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, *strType, dDesc[0]));
			}
			aController.m_nTrait = 0;
			bContinue = false;
		}

		int nPos = aArchive.Pos();
		nPos = aArchive.SizePush() - nPos;
		if (nPos <= 4)
		{
			bContinue = false;
		}
	}
	else
	{
		TString strTemp(aController.m_nTrait != -1 ? dDesc[aController.m_nTrait] : "{ Undefined }");
		aArchive << strTemp;
		aArchive.SizePush();
	}

	if (aController.m_nTrait != -1)
	{
		TProperty_Group* pPropertyGroup = dChild[aController.m_nTrait];
		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			if (aArchive.IsReading())
			{
				aController.m_pData = dControllerHandlers[aController.m_nTrait].aConstructor ? dControllerHandlers[aController.m_nTrait].aConstructor() : 0;
			}
			if (bContinue)
			{
				TControllerInterface<int, void>* pControllerDefault = GetSafeControllerPtr(aPropertyDataPtrDefault, nArrayIndex);
				void* aGroupPropertyDataPtr = GetPropertyDataPtrForChildGroup(aPropertyDataPtr, nArrayIndex);
				void* aGroupPropertyDataPtrDefault = (pControllerDefault && aController.m_nTrait == pControllerDefault->m_nTrait) ? GetPropertyDataPtrForChildGroup(aPropertyDataPtrDefault, nArrayIndex) : 0;
				pPropertyGroup->SerializeProperty(aArchive, aGroupPropertyDataPtr, aGroupPropertyDataPtrDefault, -1);
			}
		}
		else if (aArchive.IsReading())
		{
			aController.m_pData = 0;
		}
	}
	aArchive.SizePop();
}









void TProperty_Controller::ConstrainItem(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f26a0 // FUNCTION: SHH360 0x82c35c80
{
}




void TProperty_Vector::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f26b0 // FUNCTION: SHH360 0x82c35c88
{
	Warning(WARNING_LevelDesign, TString("Unable to set property %s because it is a Vector", pszDesc));
}

TString TProperty_Vector::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100f2780 // FUNCTION: SHH360 0x82c35d28
{
	return TString("{ Many numbers! }");
}

void TProperty_Vector::ConstrainItemData(void* aPropertyDataPtr, TVector& tvData) // FUNCTION: SHH 0x100f27b0 // FUNCTION: SHH360 0x82c35d60
{
}




void TProperty_Transform::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f27c0 // FUNCTION: SHH360 0x82c35d68
{
	Warning(WARNING_LevelDesign, TString("Unable to set property %s because it is a Transform", pszDesc));
}

TString TProperty_Transform::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100f2890 // FUNCTION: SHH360 0x82c35e08
{
	return TString("{ Many numbers! }");
}

void TProperty_Transform::ConstrainItemData(void* aPropertyDataPtr, TMatrix4& tmData) // FUNCTION: SHH 0x100f28c0 // FUNCTION: SHH360 0x82c35e40
{
}





void TProperty_Resource::SetConstraints(const char* _pszPath, const char* _pszInitialFolder, const char* _pszExt) // FUNCTION: SHH 0x100f28d0 // FUNCTION: SHH360 0x82c35e48
{
	pszPath = _pszPath;
	pszInitialFolder = _pszInitialFolder;
	pszExt = _pszExt;
}

void TProperty_Resource::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100f2900 // FUNCTION: SHH360 0x82c35e58
{
	TProperty::InitProperty(pProperty);
	const TProperty_Resource* pSource = static_cast<const TProperty_Resource*>(pProperty);
	SetConstraints(pSource->pszPath, pSource->pszInitialFolder, pSource->pszExt);
}

bool TProperty_Resource::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100f2950 // FUNCTION: SHH360 0x82c35eb0
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_Resource* pSource = static_cast<const TProperty_Resource*>(pProperty);
		if (!StrCmp(pszPath, pSource->pszPath) && !StrCmp(pszInitialFolder, pSource->pszInitialFolder)
			&& !StrCmp(pszExt, pSource->pszExt))
		{
			bEqual = true;
		}
	}
	return bEqual;
}





void TProperty_Resource::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f29e0 // FUNCTION: SHH360 0x82c35f28
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TProperty_Resource::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100f2a30 // FUNCTION: SHH360 0x82c35f80
{
	return GetValue(pCurrent, nArrayIndex);
}

TString TProperty_Resource::GetConstraintsString() const // FUNCTION: SHH 0x100f2a70 // FUNCTION: SHH360 0x82c370f0
{
	return TString("Path: %s %s", !*pszPath ? "{}" : pszPath, *TProperty::GetConstraintsString());
}





void TProperty_ResourceString::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x100f2b20 // FUNCTION: SHH360 0x82c35fc0
{
}

void TProperty_ResourceString::SerializeList(TArchive& aArchive, TArray<TString>& aDataArray) // FUNCTION: SHH 0x100f2b30 // FUNCTION: SHH360 0x82c3c488
{
	aArchive << aDataArray;
	if (aArchive.IsReading())
	{
		for (int i = 0, nCount = aDataArray.Length(); i < nCount; ++i)
		{
			RemapResource(aDataArray[i]);
		}
	}
}


void TProperty_ResourceString::SerializeItem(TArchive& aArchive, TString& strData) // FUNCTION: SHH 0x100f2bb0 // FUNCTION: SHH360 0x82c37168
{
	aArchive << strData;
	if (aArchive.IsReading())
	{
		RemapResource(strData);
	}
}






void TProperty_EngineResource::RemapResource(TString& strData) // FUNCTION: SHH 0x100f2c00 // FUNCTION: SHH360 0x82c35fc8
{
	strData.Path_GetName();
}

// FUNCTION: SHH 0x100f5130 ??9@YA_NABUTIDString@@0@Z

// Compiler-generated in this object:
// FUNCTION: SHH 0x100f4d30 ??_E?$TPropertyTemplate@UTProperty_String@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c3b4c8
// FUNCTION: SHH 0x100f4d70 ??_E?$TPropertyValueTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_String@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c3af30
// FUNCTION: SHH 0x100f4db0 ??_G?$TPropertyTemplateSerialize@UTProperty_String@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c37650
// FUNCTION: SHH 0x100f4df0 ??_G?$TPropertySerializeTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c367f8
// FUNCTION: SHH 0x100f4e30 ??_G?$TPropertyTemplate@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c3b558
// FUNCTION: SHH 0x100f4e70 ??_E?$TPropertyValueTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c3afc0
// FUNCTION: SHH 0x100f4eb0 ??_E?$TPropertyTemplateSerialize@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c376e0
// FUNCTION: SHH 0x100f4ef0 ??_G?$TPropertySerializeTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c36970
// FUNCTION: SHH 0x100f4f30 ??_G?$TPropertyTemplate@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c3b5e8
// FUNCTION: SHH 0x100f4f70 ??_G?$TPropertyValueTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c3b050
// FUNCTION: SHH 0x100f4fb0 ??_E?$TPropertyTemplateSerialize@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c37770
// FUNCTION: SHH 0x100f4ff0 ??_G?$TPropertySerializeTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c36ae8
// FUNCTION: SHH 0x100f5030 ??_G?$TPropertyTemplate@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c3b678
// FUNCTION: SHH 0x100f5070 ??_E?$TPropertyValueTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c3b0e0
// FUNCTION: SHH 0x100f50b0 ??_E?$TPropertyTemplateSerialize@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c37800
// FUNCTION: SHH 0x100f50f0 ??_G?$TPropertySerializeTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c36d58
// FUNCTION: SHH 0x100f5270 ??_E?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c360e0
// FUNCTION: SHH 0x100f52b0 ??_E?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c36130
// FUNCTION: SHH 0x100f52f0 ??_E?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c36180
// FUNCTION: SHH 0x100f5330 ??_E?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c361d0
// FUNCTION: SHH 0x100f5370 ??4?$TArray@PBD@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82c3c3d8
// FUNCTION: SHH 0x100f5450 ?Idx@?$TArray@PBD@@QBEHABQBD@Z // FUNCTION: SHH360 0x82c36220
// FUNCTION: SHH 0x100f54b0 ?Idx@?$TArray@UTIDString@@@@QBEHABUTIDString@@@Z // FUNCTION: SHH360 0x82c36268
// FUNCTION: SHH 0x100f5520 ?Add@?$TArray@PAUTProperty_Group@@@@QAEHABQAUTProperty_Group@@@Z // FUNCTION: SHH360 0x82c3b918
// FUNCTION: SHH 0x100f5680 ?Add@?$TArray@UTControllerHandler@@@@QAEHABUTControllerHandler@@@Z // FUNCTION: SHH360 0x82c3c020
// FUNCTION: SHH 0x100f5810 ?Clear@?$TArray@U?$TControllerInterface@HX@@@@QAEXXZ // FUNCTION: SHH360 0x82c3b130
// FUNCTION: SHH 0x100f58d0 ?SetLength@?$TArray@U?$TControllerInterface@HX@@@@QAEXHABU?$TControllerInterface@HX@@@Z // FUNCTION: SHH360 0x82c3c0e0
// FUNCTION: SHH 0x100f59e0 ?Reset@?$TArray@PBD@@QAEXXZ // FUNCTION: SHH360 0x82c3ac60
// FUNCTION: SHH 0x100f5a90 ?Add@?$TArray@PBD@@QAEXABU1@@Z // FUNCTION: SHH360 0x82c3c190
// FUNCTION: SHH 0x100f5b20 ?At@?$TArray@H@@QBEABHH@Z
// FUNCTION: SHH 0x100f5c10 ?At@?$TArray@PAUTProperty_FlagBit@@@@QBEABQAUTProperty_FlagBit@@H@Z // FUNCTION: SHH360 0x82c36318
// FUNCTION: SHH 0x100f5d00 ?At@?$TArray@PAUTProperty_Group@@@@QBEABQAUTProperty_Group@@H@Z // FUNCTION: SHH360 0x82c363a0
// FUNCTION: SHH 0x100f5df0 ?Expand@?$TArray@PAUTProperty_Group@@@@AAEXH@Z // FUNCTION: SHH360 0x82c3b178
// FUNCTION: SHH 0x100f5e90 ?MoveToNewBuffer@?$TArray@PAUTProperty_Group@@@@AAEXXZ // FUNCTION: SHH360 0x82c3acc8
// FUNCTION: SHH 0x100f5f40 ?At@?$TArray@UTControllerHandler@@@@QAEAAUTControllerHandler@@H@Z // FUNCTION: SHH360 0x82c36428
// FUNCTION: SHH 0x100f6030 ?At@?$TArray@UTControllerHandler@@@@QBEABUTControllerHandler@@H@Z
// FUNCTION: SHH 0x100f6120 ?Expand@?$TArray@UTControllerHandler@@@@AAEXH@Z // FUNCTION: SHH360 0x82c3b9f8
// FUNCTION: SHH 0x100f61c0 ?MoveToNewBuffer@?$TArray@UTControllerHandler@@@@AAEXXZ // FUNCTION: SHH360 0x82c3b220
// FUNCTION: SHH 0x100f6240 ??$Add@PBQBD@?$TArray@PBD@@QAEXPBQBD0@Z // FUNCTION: SHH360 0x82c3baa0
// FUNCTION: SHH 0x100f6280 ?SetAllocLength@?$TArray@PAUTProperty_Group@@@@QAEXH@Z // FUNCTION: SHH360 0x82c3ad58
// FUNCTION: SHH 0x100f6430 ?Allocate@?$TArray@PAUTProperty_Group@@@@CAPAPAUTProperty_Group@@H@Z // FUNCTION: SHH360 0x82c364c8
// FUNCTION: SHH 0x100f6480 ?SetAllocLength@?$TArray@UTControllerHandler@@@@QAEXH@Z // FUNCTION: SHH360 0x82c3b2c0
// FUNCTION: SHH 0x100f65e0 ?Allocate@?$TArray@UTControllerHandler@@@@CAPAUTControllerHandler@@H@Z // FUNCTION: SHH360 0x82c364f0
// FUNCTION: SHH 0x100f6630 ??$UninitializedCopy@PAUTControllerHandler@@PAU1@@opt@@YAXPAUTControllerHandler@@00@Z // FUNCTION: SHH360 0x82c3ae70
// FUNCTION: SHH 0x100f66d0 ?Erase@?$TArray@PAUTProperty_Group@@@@QAEXPAPAUTProperty_Group@@0@Z // FUNCTION: SHH360 0x82c37248
// FUNCTION: SHH 0x100f67b0 ?Erase@?$TArray@UTControllerHandler@@@@QAEXPAUTControllerHandler@@0@Z // FUNCTION: SHH360 0x82c37310
// FUNCTION: SHH 0x100f68b0 ??$Move@PAUTControllerHandler@@PAU1@@opt@@YAXPAUTControllerHandler@@00@Z // FUNCTION: SHH360 0x82c3aeb0
template TArray<char const *>& TArray<char const *>::operator=(const TArray<char const *>& srcArray);
template int TArray<char const *>::Idx(const char* const& value) const;
template int TArray<TIDString>::Idx(const TIDString& value) const;
template int TArray<TProperty_Group *>::Add(TProperty_Group* const& value);
template int TArray<TControllerHandler>::Add(const TControllerHandler& value);
template void TArray<TControllerInterface<int,void> >::Clear();
template void TArray<TControllerInterface<int,void> >::SetLength(int nElement, const TControllerInterface<int,void>& value);
template void TArray<char const *>::Reset();
template void TArray<char const *>::Add(const TArray<char const *>& other);
template const int& TArray<int>::At(int _idx) const;
template TProperty_FlagBit* const& TArray<TProperty_FlagBit *>::At(int _idx) const;
template TProperty_Group* const& TArray<TProperty_Group *>::At(int _idx) const;
template void TArray<TProperty_Group *>::Expand(int newCount);
template void TArray<TProperty_Group *>::MoveToNewBuffer();
template TControllerHandler& TArray<TControllerHandler>::At(int _idx);
template const TControllerHandler& TArray<TControllerHandler>::At(int _idx) const;
template void TArray<TControllerHandler>::Expand(int newCount);
template void TArray<TControllerHandler>::MoveToNewBuffer();
template void TArray<char const *>::Add<char const * const *>(const char* const* first, const char* const* last);
template void TArray<TProperty_Group *>::SetAllocLength(int nElement);
template TProperty_Group** TArray<TProperty_Group *>::Allocate(int numElements);
template void TArray<TControllerHandler>::SetAllocLength(int nElement);
template TControllerHandler* TArray<TControllerHandler>::Allocate(int numElements);
template void opt::UninitializedCopy<TControllerHandler *,TControllerHandler *>(TControllerHandler* first, TControllerHandler* last, TControllerHandler* where);
template void TArray<TProperty_Group *>::Erase(TProperty_Group** first, TProperty_Group** last);
template void TArray<TControllerHandler>::Erase(TControllerHandler* first, TControllerHandler* last);
template void opt::Move<TControllerHandler *,TControllerHandler *>(TControllerHandler* first, TControllerHandler* last, TControllerHandler* where);
// FUNCTION: SHH360 0x82c33368 ??0TControllerHandler@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82c333f8 ?Count@TColorModel@@QBAHXZ
// FUNCTION: SHH360 0x82c35fd0 ?GetTrait@?$TControllerInterface@HX@@QAAHXZ
// FUNCTION: SHH360 0x82c35fd8 ?GetData@?$TControllerInterface@HX@@QAAPAXXZ
// FUNCTION: SHH360 0x82c35fe0 ??0?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x82c36020 ??0?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x82c36060 ??0?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x82c360a0 ??0?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x82c362d8 ?IsPtrType@?$type_utils@PAUTProperty_Group@@@@SA_NXZ
// FUNCTION: SHH360 0x82c362e0 ?IsInGlobalHeap@?$type_utils@PAUTProperty_Group@@@@SA_NPBUTProperty_Group@@@Z
// FUNCTION: SHH360 0x82c362e8 ?IsPtrType@?$type_utils@UTControllerHandler@@@@SA_NXZ
// FUNCTION: SHH360 0x82c362f0 ?IsInGlobalHeap@?$type_utils@UTControllerHandler@@@@SA_NABUTControllerHandler@@@Z
// FUNCTION: SHH360 0x82c362f8 ?Begin@?$TArray@PBD@@QBAPBQBDXZ
// FUNCTION: SHH360 0x82c36300 ?End@?$TArray@PBD@@QBAPBQBDXZ
// FUNCTION: SHH360 0x82c364b0 ??$MathMax@FF@@YAFFF@Z
// FUNCTION: SHH360 0x82c36518 ??$UninitializedCopyOpt@PAPAUTProperty_Group@@PAPAU1@@detail@opt@@YAXPAPAUTProperty_Group@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c36540 ??$MoveOpt@PAUTProperty_Group@@@detail@opt@@YAXPAPAUTProperty_Group@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c36560 ??$placement_new@UTControllerHandler@@U1@@@YAPAUTControllerHandler@@PAXABU0@@Z
// FUNCTION: SHH360 0x82c367b8 ??0?$TPropertySerializeTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x82c36930 ??0?$TPropertySerializeTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x82c36aa8 ??0?$TPropertySerializeTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x82c36d18 ??0?$TPropertySerializeTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x82c371d0 ??A?$TArray@PAUTProperty_FlagBit@@@@QBAABQAUTProperty_FlagBit@@H@Z
// FUNCTION: SHH360 0x82c371d8 ??A?$TArray@PAUTProperty_Group@@@@QBAABQAUTProperty_Group@@H@Z
// FUNCTION: SHH360 0x82c371e0 ??A?$TArray@UTControllerHandler@@@@QAAAAUTControllerHandler@@H@Z
// FUNCTION: SHH360 0x82c371e8 ??$MathRange@FFF@@YAFFFF@Z
// FUNCTION: SHH360 0x82c37220 ??$UninitializedCopy@PAPAUTProperty_Group@@PAPAU1@@opt@@YAXPAPAUTProperty_Group@@00@Z
// FUNCTION: SHH360 0x82c372f0 ??$Move@PAPAUTProperty_Group@@PAPAU1@@opt@@YAXPAPAUTProperty_Group@@00@Z
// FUNCTION: SHH360 0x82c373c0 ??$UninitializedCopyOpt@PAUTControllerHandler@@PAU1@@detail@opt@@YAXPAUTControllerHandler@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82c373f8 ??$MoveOpt@PAUTControllerHandler@@PAU1@@detail@opt@@YAXPAUTControllerHandler@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82c37610 ??0?$TPropertyTemplateSerialize@UTProperty_String@@UTString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x82c376a0 ??0?$TPropertyTemplateSerialize@UTProperty_LongString@@UTString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x82c37730 ??0?$TPropertyTemplateSerialize@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x82c377c0 ??0?$TPropertyTemplateSerialize@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x82c3aef0 ??0?$TPropertyValueTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_String@@UTString@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x82c3af80 ??0?$TPropertyValueTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x82c3b010 ??0?$TPropertyValueTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x82c3b0a0 ??0?$TPropertyValueTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x82c3b408 ??0TProperty_IGroup@@QAA@XZ
// FUNCTION: SHH360 0x82c3b448 ??0TProperty_IGroupPtr@@QAA@XZ
// FUNCTION: SHH360 0x82c3b488 ??0?$TPropertyTemplate@UTProperty_String@@UTString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x82c3b518 ??0?$TPropertyTemplate@UTProperty_LongString@@UTString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x82c3b5a8 ??0?$TPropertyTemplate@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x82c3b638 ??0?$TPropertyTemplate@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@QAA@XZ
