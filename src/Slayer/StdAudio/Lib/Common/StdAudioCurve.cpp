// include: c:\slayer\PC
#include "../../StdAudioCurve.h"
#include "StdAudioDebug.h"
#include "Slayer/Standard/TXMLPropertyFormatter.h"
#include <TXMLPropertyFormatter.hpp>
#include "../../../Standard/StdDynArray.hpp"
#include <math.h>
#ifdef _XBOX
#include "../../StdAudioMath.h"
#endif
#include "../../StdAudioFilter.h"
using namespace StdAudio;
namespace StdAudio {
struct CurvePointStruct
{
	float m_fX;
	float m_fY;
	long m_InterpType;
};
}
namespace
{
// Inferred name for the curve-size diagnostic limit.
const int MAX_CURVE_POINTS = 256;
const char* sg_InterpTypeNames[] = { "Linear", "Shelf", "Edge", "EqualPower", "Falloff", 0 };
float (*sg_InterpFuncTable[])(float, float, float, float, float) =
{
	StdAudioCurvePoint::__InterpFunction_Linear,
	StdAudioCurvePoint::__InterpFunction_Shelf,
	StdAudioCurvePoint::__InterpFunction_Edge,
	StdAudioCurvePoint::__InterpFunction_EqualPower,
	StdAudioCurvePoint::__InterpFunction_Falloff
};
}
StdAudioCurvePoint::StdAudioCurvePoint() : m_fX(0.0f), m_fY(0.0f), m_InterpType(InterpType_Linear) // FUNCTION: SHH 0x10c2fca0 // FUNCTION: SHH360 0x82bb84e8
{
}


StdAudioCurvePoint::StdAudioCurvePoint(float fX, float fY, InterpType interpType) : m_fX(fX), m_fY(fY), m_InterpType(interpType) // FUNCTION: SHH 0x10c2fcf0 // FUNCTION: SHH360 0x82bb8510
{
}


StdAudioCurvePoint::~StdAudioCurvePoint() // FUNCTION: SHH 0x10c2fd30 // FUNCTION: SHH360 0x82bb8530
{
}







bool StdAudioCurvePoint::operator==(const StdAudioCurvePoint& ref) const // FUNCTION: SHH 0x10c2fd50 // FUNCTION: SHH360 0x82bb8540
{
	return m_fX == ref.m_fX && m_fY == ref.m_fY && m_InterpType == ref.m_InterpType;
}

bool StdAudioCurvePoint::operator!=(const StdAudioCurvePoint& ref) const // FUNCTION: SHH 0x10c2fdc0 // FUNCTION: SHH360 0x82bb8580
{
	return !(m_fX == ref.m_fX && m_fY == ref.m_fY && m_InterpType == ref.m_InterpType);
}


void StdAudio::StdAudioCurvePoint::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c2fe30 // The existing XML_Attr dispatch expands differently from the retail stream helpers. // FUNCTION: SHH360 0x82bb98b0
{
	f.XML_Attr("X", m_fX);
	f.XML_Attr("Y", m_fY);
	f.XML_EnumAttr("InterpType", reinterpret_cast<unsigned int&>(m_InterpType), sg_InterpTypeNames);
}


float (*StdAudioCurvePoint::GetInterpFunction(InterpType interpType))(float, float, float, float, float) // FUNCTION: SHH 0x10c2fe80 // FUNCTION: SHH360 0x82bb85c0
{
	if (interpType < 0 || interpType >= InterpType_Count)
		interpType = InterpType_Linear;
	return sg_InterpFuncTable[interpType];
}



const char* StdAudioCurvePoint::GetInterpName(InterpType interpType) // FUNCTION: SHH 0x10c2feb0 // FUNCTION: SHH360 0x82bb85e8
{
	if (interpType < 0 || interpType >= InterpType_Count)
		interpType = InterpType_Linear;
	return sg_InterpTypeNames[interpType];
}







StdAudioCurve::StdAudioCurve() // FUNCTION: SHH 0x10c2fee0 // FUNCTION: SHH360 0x82bb8b40
{
	m_Type = SA_ITEM_CURVE;
	m_Size = sizeof(StdAudioCurve);
}

StdAudioCurve::StdAudioCurve(StdAudioArray<StdAudioCurvePoint>& points) // FUNCTION: SHH 0x10c2ff40 // FUNCTION: SHH360 0x82bb8bb0
{
	m_Type = SA_ITEM_CURVE;
	m_Size = sizeof(StdAudioCurve);
	// NOTE: Retail initializes an empty curve in this overload.
}
StdAudioCurve::StdAudioCurve(StdAudioCurvePoint* pPoints, unsigned int nNumPoints) // FUNCTION: SHH 0x10c2ffa0 // FUNCTION: SHH360 0x82bb8f38
{
	m_Type = SA_ITEM_CURVE;
	m_Size = sizeof(StdAudioCurve);
	SetPoints(pPoints, nNumPoints);
}
StdAudioCurve::~StdAudioCurve() // FUNCTION: SHH 0x10c30040 // FUNCTION: SHH360 0x82bb8c10
{
	m_Points.Clear();
}


void StdAudioCurve::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c300b0 // FUNCTION: SHH360 0x82bb99c8
{
	StdAudioItem::XML_Serialize(f);
	TArray<StdAudioCurvePoint> points;
	m_Points.ToTArray(points);
	f.XML_ElementList("Point", points, INT_MAX);
	m_Points.FromTArray(points);
}


void StdAudioCurve::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c30150 // FUNCTION: SHH360 0x82bb9a70
{
	TArray<StdAudioCurvePoint> points;
	m_Points.ToTArray(points);
	f.XML_ElementList("Point", points, INT_MAX);
	m_Points.FromTArray(points);
}









long StdAudioCurve::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c301e0 // FUNCTION: SHH360 0x82bb8610
{
	long nSize = 0;
	long nNumPoints = *reinterpret_cast<const long*>(pProperties);
	pProperties += sizeof(nNumPoints);
	nSize += sizeof(nNumPoints);
	const CurvePointStruct* pPoint = reinterpret_cast<const CurvePointStruct*>(pProperties);
	m_Points.Reserve(nNumPoints);
	for (int nPoint = 0; nPoint < nNumPoints; ++nPoint, ++pPoint)
		m_Points.Add(StdAudioCurvePoint(pPoint->m_fX, pPoint->m_fY,
			static_cast<StdAudioCurvePoint::InterpType>(pPoint->m_InterpType)));
	nSize += nNumPoints * sizeof(CurvePointStruct);
	return nSize;
}



// Inferred name for the byte-order conversion used by the serialized property record.
static inline void SwapCurveWord(char* bytes)
{
	char byte = bytes[0];
	bytes[0] = bytes[3];
	bytes[3] = byte;
	byte = bytes[1];
	bytes[1] = bytes[2];
	bytes[2] = byte;
}
long StdAudioCurve::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c30290 // FUNCTION: SHH360 0x82bb8698
{
	long nSize = 0;
	long nNumPoints = m_Points.Length();
	*reinterpret_cast<long*>(pProperties) = nNumPoints;
	if (bSwapEndian)
		SwapCurveWord(pProperties);
	pProperties += sizeof(nNumPoints);
	nSize += sizeof(nNumPoints);
	CurvePointStruct* pPoint = reinterpret_cast<CurvePointStruct*>(pProperties);
	for (int nPoint = 0; nPoint < nNumPoints; ++nPoint, ++pPoint)
	{
		const StdAudioCurvePoint& pt = m_Points[nPoint];
		pPoint->m_fX = pt.m_fX;
		pPoint->m_fY = pt.m_fY;
		pPoint->m_InterpType = pt.m_InterpType;
		if (bSwapEndian)
		{
			SwapCurveWord(reinterpret_cast<char*>(&pPoint->m_fX));

			SwapCurveWord(reinterpret_cast<char*>(&pPoint->m_fY));

			SwapCurveWord(reinterpret_cast<char*>(&pPoint->m_InterpType));
		}
	}
	nSize += nNumPoints * sizeof(CurvePointStruct);
	return nSize;
}


void StdAudioCurve::SetPoints(const StdAudioArray<StdAudioCurvePoint>& points) // FUNCTION: SHH 0x10c30460 // FUNCTION: SHH360 0x82bb87b8
{
	m_Points = points;
}
void StdAudioCurve::SetPoints(const StdAudioCurvePoint* pPoints, unsigned int nNumPoints) // FUNCTION: SHH 0x10c30490 // FUNCTION: SHH360 0x82bb8c68
{
	m_Points.Reserve(nNumPoints);
	for (unsigned int nPoint = 0; nPoint < nNumPoints; ++nPoint, ++pPoints)
		m_Points.Add(*pPoints);
}
int StdAudioCurve::AddPoint(float fX, float fY, StdAudioCurvePoint::InterpType interpType) // FUNCTION: SHH 0x10c30520 // FUNCTION: SHH360 0x82bb8ce0
{
	int nIndex = GetPosition(fX);
	m_Points.Insert(m_Points.Begin() + nIndex + 1, StdAudioCurvePoint(fX, fY, interpType));
	return nIndex;
}
SA_ERROR StdAudioCurve::SetPoint(int nIndex, float fX, float fY, StdAudioCurvePoint::InterpType interpType) // FUNCTION: SHH 0x10c305d0 // FUNCTION: SHH360 0x82bb87d8
{
	if (nIndex < 0 || nIndex >= m_Points.Length())
		return SA_ERROR_OUT_OF_RANGE;
	StdAudioCurvePoint& pt = m_Points[nIndex];
	pt.m_fX = fX;
	pt.m_fY = fY;
	pt.m_InterpType = interpType;
	return SA_ERROR_OK;
}
float StdAudioCurve::GetValue(float fX) const // FUNCTION: SHH 0x10c30640 // FUNCTION: SHH360 0x82bb8d68
{
	int nNumPoints = m_Points.Length();
	if (nNumPoints > MAX_CURVE_POINTS)
	{
		STDAUDIO_DEBUG("Insane curve size!");
		return 0.0f;
	}

	if (nNumPoints > 0)
	{
		int nIndex = GetPosition(fX);
		if (nIndex < 0)
			return m_Points[0].m_fY;
		else if (nIndex >= nNumPoints - 1)
			return m_Points[nNumPoints - 1].m_fY;

		const StdAudioCurvePoint& pt1 = m_Points[nIndex];
		if (fX == pt1.m_fX)
			return pt1.m_fY;

		const StdAudioCurvePoint& pt2 = m_Points[nIndex + 1];
		float (*pInterpFunc)(float, float, float, float, float) = StdAudioCurvePoint::GetInterpFunction(pt1.m_InterpType);
		return pInterpFunc(pt1.m_fX, pt1.m_fY, pt2.m_fX, pt2.m_fY, fX);
	}

	return fX;
}




int StdAudioCurve::GetPosition(float fX) const // FUNCTION: SHH 0x10c307a0 // FUNCTION: SHH360 0x82bb8860
{
	int nNumPoints = m_Points.Length();
	for (int nPoint = nNumPoints - 1; nPoint >= 0; --nPoint)
	{
		const StdAudioCurvePoint& pt = m_Points[nPoint];
		if (pt.m_fX <= fX)
			return nPoint;
	}
	return -1;
}






float StdAudioCurvePoint::__InterpFunction_Linear(float fX1, float fY1, float fX2, float fY2, float fX) // FUNCTION: SHH 0x10c30810 // FUNCTION: SHH360 0x82bb88e0
{
	if (fX1 == fX2)
		return fY1;

	if (fY1 == fY2)
		return fY1;

	float fWeight = (fX - fX1) / (fX2 - fX1);
	float fDeltaY = fY2 - fY1;

	return fDeltaY * fWeight + fY1;
}




float StdAudioCurvePoint::__InterpFunction_Shelf(float fX1, float fY1, float fX2, float fY2, float fX) // FUNCTION: SHH 0x10c308a0 // FUNCTION: SHH360 0x82bb8910
{
	return fY1;
}




float StdAudioCurvePoint::__InterpFunction_Edge(float fX1, float fY1, float fX2, float fY2, float fX) // FUNCTION: SHH 0x10c308b0 // FUNCTION: SHH360 0x82bb8918
{
	return fY2;
}




float StdAudioCurvePoint::__InterpFunction_EqualPower(float fX1, float fY1, float fX2, float fY2, float fX) // FUNCTION: SHH 0x10c308c0 // FUNCTION: SHH360 0x82bb8920
{
	if (fX1 == fX2)
		return fY1;

	if (fY1 == fY2)
		return fY1;

#ifdef _XBOX
	float fPower1 = StdAudioMath::DecibelsToVoltage(fY1);
	float fPower2 = StdAudioMath::DecibelsToVoltage(fY2);
#else
	float fPower1 = static_cast<float>(pow(10.0, fY1 / 10.0));
	float fPower2 = static_cast<float>(pow(10.0, fY2 / 10.0));
#endif
	float fWeight = (fX - fX1) / (fX2 - fX1);
	float fDeltaPower = fPower2 - fPower1;

	float fPower = fPower1 + fDeltaPower * fWeight;

#ifdef _XBOX
	return StdAudioMath::VoltageToDecibels(fPower);
#else
	return log10(fPower) * 10.0f;
#endif
}





float StdAudioCurvePoint::__InterpFunction_Falloff(float fX1, float fY1, float fX2, float fY2, float fX) // FUNCTION: SHH 0x10c309b0 // FUNCTION: SHH360 0x82bb89d0
{
	if (fX1 == fX2)
		return fY1;

	if (fY1 == fY2)
		return fY1;

	if (fX1 <= 0.0f)
		return fY1;

#ifdef _XBOX
	float fPower1 = StdAudioMath::DecibelsToVoltage(fY1);
	float fPower2 = StdAudioMath::DecibelsToVoltage(fY2);
#else
	float fPower1 = static_cast<float>(pow(10.0, fY1 / 10.0));
	float fPower2 = static_cast<float>(pow(10.0, fY2 / 10.0));
#endif

	float fScale1 = fPower1 * fX1;
	float fScale2 = fPower2 * fX2;

	float fWeight = (fX - fX1) / (fX2 - fX1);
	float fDeltaScale = fScale2 - fScale1;
	float fScale = fScale1 + fDeltaScale * fWeight;

	float fPower = fScale / fX;

#ifdef _XBOX
	return StdAudioMath::VoltageToDecibels(fPower);
#else
	return log10(fPower) * 10.0f;
#endif
}



// FUNCTION: SHH 0x10c30b00 static ValidateName // FUNCTION: SHH360 0x82bb83a0 static ValidateName




// FUNCTION: SHH 0x10c31030 ??_EStdAudioCurve@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bb8ed8
// Verify the compiler-generated deleting destructor with the curve vtable.

// FUNCTION: SHH 0x10c31070 ??1?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@QAE@XZ // FUNCTION: SHH360 0x82bb8ab0
// Needs the emitted array destructor used in serialization.

// FUNCTION: SHH 0x10c31090 ??0?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAE@XZ // FUNCTION: SHH360 0x82bb8ab8
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c31110 ??1?$TArray@UStdAudioCurvePoint@StdAudio@@@@UAE@XZ // FUNCTION: SHH360 0x82bb8fa0
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c31240 ?OnHeapSwitch@?$TArray@UStdAudioCurvePoint@StdAudio@@@@UAEXXZ // FUNCTION: SHH360 0x82bb8b10
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c31280 ?OnHeapReset@?$TArray@UStdAudioCurvePoint@StdAudio@@@@UAEXXZ // FUNCTION: SHH360 0x82bb9040
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c31380 ??$XML_ElementList@UStdAudioCurvePoint@StdAudio@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UStdAudioCurvePoint@StdAudio@@@@H@Z // FUNCTION: SHH360 0x82bb9928
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c314f0 ??_G?$TArray@UStdAudioCurvePoint@StdAudio@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82bb90d0
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c31530 ??$XML_ElementList@UStdAudioCurvePoint@StdAudio@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioCurvePoint@StdAudio@@@@H@Z // FUNCTION: SHH360 0x82bb9740
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c316d0 ??$XML_ElementList@UStdAudioCurvePoint@StdAudio@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioCurvePoint@StdAudio@@@@H@Z // FUNCTION: SHH360 0x82bb95d0
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c317f0 ??$XML_ElementList@UStdAudioCurvePoint@StdAudio@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioCurvePoint@StdAudio@@@@H@Z // FUNCTION: SHH360 0x82bb9208
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c319c0 ??$XML_ElementList@UStdAudioCurvePoint@StdAudio@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioCurvePoint@StdAudio@@@@H@Z // FUNCTION: SHH360 0x82bb9120
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c31a50 ?SetLength@?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAEXHABUStdAudioCurvePoint@StdAudio@@@Z // FUNCTION: SHH360 0x82bb93f8
// Needs the array or XML instance emitted by curve serialization.

template TArray<StdAudioCurvePoint>::TArray();
template void TArray<StdAudioCurvePoint>::SetLength(int, const StdAudioCurvePoint&);
template StdAudioArray<StdAudioCurvePoint>::~StdAudioArray();

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82bb8a98 ??0?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@QAA@XZ
// FUNCTION: SHH360 0x82bb8b30 ??$XML_SerializationDelegate@UStdAudioCurvePoint@StdAudio@@@@YAXAAUStdAudioCurvePoint@StdAudio@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82bb95b8 ?Reserve@?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAAXH@Z
// FUNCTION: SHH360 0x82bb9700 ?AddAndGet@?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAAAAUStdAudioCurvePoint@StdAudio@@ABU23@@Z
// FUNCTION: SHH360 0x82bb8ec8 ?Back@?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAAAAUStdAudioCurvePoint@StdAudio@@XZ

// FUNCTION: SHH360 0x83199090 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x831990d0 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83199110 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83199150 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83199190 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0c48 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0c58 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0c68 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0c78 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
