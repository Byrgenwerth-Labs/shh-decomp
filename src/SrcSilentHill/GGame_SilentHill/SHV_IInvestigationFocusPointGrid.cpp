#include "SHV_IInvestigationFocusPointGrid.h"
#include "StdArchive.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdSequenceOptimizers.hpp"
#include <limits.h>
#include "SHV_IInvestigationFocus.h"
#include "SHV_IInvestigationPuzzleController.h"
#include "SHV_IInvestigationFocusStates.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "StdMathTrig.h"
void TXML2DGridLocation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e62500 // Open. The declined integer XML_Attr expansion leaves an extra stack slot and store in retail. // FUNCTION: SHH360 0x82b54800
{
	f.XML_Attr("x", x); f.XML_Attr("y", y);
}
TXML2DGridLocation TXML2DGridLocation::operator-(const TXML2DGridLocation& arg2) // FUNCTION: SHH 0x10e62540 // FUNCTION: SHH360 0x82b51618
{ return TXML2DGridLocation(x - arg2.x, y - arg2.y); }
TXML2DGridLocation TXML2DGridLocation::operator+(const TXML2DGridLocation& arg2) // FUNCTION: SHH 0x10e62580 // FUNCTION: SHH360 0x82b51640
{ return TXML2DGridLocation(x + arg2.x, y + arg2.y); }
// GLOBAL: SHH 0x11deef28
const TXML2DGridLocation TXML2DGridLocation::INVALID(-1, -1);
TArchive& operator<<(TArchive& archive, TXML2DGridLocation& location) // FUNCTION: SHH 0x10e625c0 // FUNCTION: SHH360 0x82b51668
{ archive << location.x; archive << location.y; return archive; }
void TXMLFocusPointref::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e625f0 // FUNCTION: SHH360 0x82b55678
{
	f.XML_Attr("Name", m_name);
	f.XML_Element("puzzles:Location", m_location, 0, "id");
}
bool TXMLFocusPointref::ValidateData(int maxX, int maxY) // FUNCTION: SHH 0x10e62640 // FUNCTION: SHH360 0x82b516c8
{ return m_location.ValidateData(maxX, maxY); }
#ifndef _XBOX
void TXMLFocusPointref::SlayEdRender(TArray<TInstRenderData*>& renderData, const TMatrix4& worldMat, float scaleX, float scaleY) // FUNCTION: SHH 0x10e62690
{
	TVector offset = (worldMat.rx * (float(m_location.x) * -1.0)) * scaleX + (worldMat.ry * float(m_location.y * -1)) * scaleY;
	unk10 = new TInstRenderDataSphere(offset, 0.1f, TRGB(1.0f, 0.0f, 0.0f));
	renderData.Add(unk10);
}
#endif















void TXMLFocusPointref::DebugRender() // FUNCTION: SHH 0x10e62a70 // FUNCTION: SHH360 0x82b51700
{
	ASSERT(m_pFP);
	if (m_pFP->IsActive())
	{
		TRGBA color(g_colorRed);
		bool bRender = false;
		if (IInvestigation::GetActiveInvestigation() && IInvestigation::GetActiveInvestigation()->GetActiveFocusPoint() == m_pFP)
		{
			color = g_colorGreen; color.a = 0.5f; bRender = true;
		}
		if (bRender)
			TRnd3DPrim::Sphere(m_pFP->Mtx_GetWorld().rl, 0.2f, color, 6, 6, false, true, -1);
	}
}





bool TXMLFocusPointref::CreateFocusPoints(EFocusPointTypes eFocusPointType, IInvestigation* pInvestigationObject, const TMatrix4& worldMat) // FUNCTION: SHH 0x10e62b90 // FUNCTION: SHH360 0x82b524c8
{
	m_pFP = rtti_cast<IInvestigationFocusPoint>(TGO::Object_SpawnBegin(IInvestigationFocusPoint::GetClassScriptDef()));
	ASSERT(m_pFP);
	m_pFP->SetAction((IInvestigationFocusPoint::TIPActionEnum)eFocusPointType);
	m_pFP->SetInvestigationObject(pInvestigationObject);

	if (TGO::Object_SpawnEnd(m_pFP, 0, worldMat, true))
	{
		m_pFP->CreateStateMachine();
		pInvestigationObject->AddFocusPoint(m_pFP);


		TFocusPointGridLocationMessage message;
		message.m_location = m_location;
		m_pFP->GetState()->PuzzleControllerMessage(&message);
	}
	else
	{
		ASSERT(NULL);
	}

	return true;
}

void TXMLFocusPointref::SetInvitation(TIDString invitation) // FUNCTION: SHH 0x10e62d40 // FUNCTION: SHH360 0x82b518c8
{
	if (!m_pFP)
		return;

	m_pFP->SetInvitation(invitation);
}





void TMXLFocusPointBlock::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e62dd0 // FUNCTION: SHH360 0x82b556e0
{
	f.XML_Attr("BaseName", m_baseName);
	f.XML_Attr("XStep", m_xStep);
	f.XML_Attr("YStep", m_yStep);
	f.XML_Element("puzzles:UpperLeft", m_upperLeft, 0, "id");
	f.XML_Element("puzzles:LowerRight", m_lowerRight, 0, "id");
	f.XML_ElementList("puzzles:ExcludedLocation", m_dExcludedLocations, INT_MAX);
}

bool TMXLFocusPointBlock::ValidateData(int maxX, int maxY) // FUNCTION: SHH 0x10e62e70 // FUNCTION: SHH360 0x82b52628
{
	// The original rejects an invalid upper-left corner only when the lower-right is valid.
	if (!m_upperLeft.ValidateData(maxX, maxY) && m_lowerRight.ValidateData(maxX, maxY))
		return false;

	for (int i = m_dExcludedLocations.Length() - 1; i >= 0; --i)
	{
		if (!m_dExcludedLocations.At(i).ValidateData(maxX, maxY))
			return false;
	}
	return true;
}

void TMXLFocusPointBlock::CreateFocusPointRefs(TArray<TXMLFocusPointref>& focusPoints) // FUNCTION: SHH 0x10e62f90 // FUNCTION: SHH360 0x82b54460
{
	int dy = m_lowerRight.GetYCoord() - m_upperLeft.GetYCoord();
	int yDir;
	if (dy < 0)
		yDir = -1;
	else
		yDir = 1;
	dy = MAbs(dy);
	for (; dy >= 0; dy -= m_yStep)
	{
		int xDir;
		int xDelta = m_lowerRight.GetXCoord() - m_upperLeft.GetXCoord();
		if (xDelta < 0)
			xDir = -1;
		else
			xDir = 1;
		xDelta = MAbs(xDelta);
		for (; xDelta >= 0; xDelta -= m_xStep)
		{
			int y;
			int x = m_upperLeft.GetXCoord() + xDelta * xDir;
			y = m_upperLeft.GetYCoord() + dy * yDir;
			if (!IsProtectedLocation(TXML2DGridLocation(x, y)))
			{
				TXMLFocusPointref newFPRef(x, y, m_baseName + TString("%d_%d", x, y));
				focusPoints.Add(newFPRef);
			}
		}
	}
}










bool TMXLFocusPointBlock::IsProtectedLocation(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e631a0 // FUNCTION: SHH360 0x82b52798
{
	for (int i = m_dExcludedLocations.Length() - 1; i >= 0; --i)
	{
		if (location == m_dExcludedLocations.At(i))
			return true;
	}
	return false;
}









void TXMLFocusPointGrid::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e63220 // FUNCTION: SHH360 0x82b56950
{
	f.XML_Attr("NumberOfXGridPoints", m_gridSizeX);
	f.XML_Attr("NumberOfYGridPoints", m_gridSizeY);
	f.XML_ElementList("puzzles:FocusPoint", m_dFocusPoints, INT_MAX);
	f.XML_ElementList("puzzles:FocusPointBlock", m_dFocusPointBlocks, INT_MAX);
}

bool TXMLFocusPointGrid::ValidateXMLData() // FUNCTION: SHH 0x10e632a0 // FUNCTION: SHH360 0x82b52880
{
	for (int i = m_dFocusPointBlocks.Length() - 1; i >= 0; --i)
	{
		if (!m_dFocusPointBlocks[i].ValidateData(m_gridSizeX, m_gridSizeY))
			return false;
	}

	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		if (!m_dFocusPoints[i].ValidateData(m_gridSizeX, m_gridSizeY))
			return false;

		for (int j = m_dFocusPoints.Length() - 1; j >= 0 && m_bRequiresUniqueFocusPointName; --j)
		{
			if (i != j)
			{
				if ((!m_dFocusPoints[i].CheckName(m_dFocusPoints[j]) && m_bRequiresUniqueFocusPointName)
					|| !m_dFocusPoints[i].CheckLocation(m_dFocusPoints[j]))
					return false;
			}
		}
	}
	return true;
}





void TXMLFocusPointGrid::CreateXMLAssets() // FUNCTION: SHH 0x10e634a0 // FUNCTION: SHH360 0x82b545b8
{
	for (int i = m_dFocusPointBlocks.Length() - 1; i >= 0; --i)
	{
		m_dFocusPointBlocks.At(i).CreateFocusPointRefs(m_dFocusPoints);
	}
}

void TXMLFocusPointGrid::SlayEdRender(TArray<TInstRenderData*>& renderData, const TMatrix4& worldMat) // FUNCTION: SHH 0x10e634f0
{
	if (m_bShowArrow)
	{
		TMatrix4 mat(true);
		mat.rl = TVector(0.0f, 0.0f, 5.0f);
		TInstRenderDataDirection* pDir = new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos, mat);
		renderData.Add(pDir);
	}
#ifndef _XBOX
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		m_dFocusPoints[i].SlayEdRender(renderData, worldMat, m_puzzleScaleX, m_puzzleScaleY);
	}
#endif
}

void TXMLFocusPointGrid::DebugRender() // FUNCTION: SHH 0x10e636c0 // FUNCTION: SHH360 0x82b52be0
{
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		m_dFocusPoints.At(i).DebugRender();
	}
}





bool TXMLFocusPointGrid::CreateFocusPoints(EFocusPointTypes eFocusPointType, IInvestigation* pInvestigationObject) // FUNCTION: SHH 0x10e63710 // FUNCTION: SHH360 0x82b52c88
{
	ASSERT(pInvestigationObject->GetPuzzleController());
	TMatrix4 worldMat(pInvestigationObject->GetPuzzleController()->Mtx_GetWorld());
	TVector worldBasePosition(worldMat.rl);
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
#ifdef _XBOX
		worldMat.rl = (worldMat.rx * (float(m_dFocusPoints[i].GetLocation().x) * -1.0f)) * m_puzzleScaleX
			+ (worldMat.ry * float(m_dFocusPoints[i].GetLocation().y * -1)) * m_puzzleScaleY
			+ worldBasePosition;
#else
		float y = float(m_dFocusPoints[i].GetLocation().y * -1);
		float x = float(m_dFocusPoints[i].GetLocation().x) * -1.0;
		worldMat.rl = ((worldMat.rx * x) * m_puzzleScaleX) + ((worldMat.ry * y) * m_puzzleScaleY) + worldBasePosition;
#endif
		if (!m_dFocusPoints[i].CreateFocusPoints(eFocusPointType, pInvestigationObject, worldMat))
			return false;
	}
	return true;
}


void TXMLFocusPointGrid::SetFocusPointParent(IObject* pParent) // FUNCTION: SHH 0x10e63980 // FUNCTION: SHH360 0x82b52f88
{
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
		m_dFocusPoints.At(i).GetFocusPoint()->Hier_SetParent(pParent);
}

TXMLFocusPointref* TXMLFocusPointGrid::GetFocusPointRef(const TString& name) // FUNCTION: SHH 0x10e639e0 // FUNCTION: SHH360 0x82b53038
{
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		if (m_dFocusPoints.At(i).GetName() == name)
			return &m_dFocusPoints.At(i);
	}
	return 0;
}

TXMLFocusPointref* TXMLFocusPointGrid::GetFocusPointRef(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e63a80 // FUNCTION: SHH360 0x82b53160
{
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		if (m_dFocusPoints.At(i).GetLocation() == location)
			return &m_dFocusPoints.At(i);
	}
	return 0;
}

TXMLFocusPointref* TXMLFocusPointGrid::GetFocusPointRef(IInvestigationFocusPoint* m_pFP) // FUNCTION: SHH 0x10e63b10 // FUNCTION: SHH360 0x82b532a0
{
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		if (m_dFocusPoints.At(i).GetFocusPoint() == m_pFP)
			return &m_dFocusPoints.At(i);
	}
	return 0;
}


void TXMLFocusPointGrid::Clear() // FUNCTION: SHH 0x10e63b80 // FUNCTION: SHH360 0x82b54668
{
	m_dFocusPoints.Clear();
	m_dFocusPointBlocks.Clear();
}

void TXMLFocusPointGrid::SetInvitation(TIDString invitation) // FUNCTION: SHH 0x10e63bb0 // FUNCTION: SHH360 0x82b533b8
{
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		m_dFocusPoints[i].SetInvitation(invitation);
	}
}

// FUNCTION: SHH 0x10e63c50 static ValidateName // FUNCTION: SHH360 0x82b51360 static ValidateName


// FUNCTION: SHH 0x10e64670 ?Clear@?$TArray@UTXMLFocusPointref@@@@QAEXXZ // FUNCTION: SHH360 0x82b53950
template void TArray<TXMLFocusPointref>::Clear();
// FUNCTION: SHH 0x10e64700 ?Add@?$TArray@UTXMLFocusPointref@@@@QAEHABUTXMLFocusPointref@@@Z // FUNCTION: SHH360 0x82b54208
template int TArray<TXMLFocusPointref>::Add(TXMLFocusPointref const&);
// FUNCTION: SHH 0x10e648c0 ?Clear@?$TArray@UTMXLFocusPointBlock@@@@QAEXXZ // FUNCTION: SHH360 0x82b542f0
template void TArray<TMXLFocusPointBlock>::Clear();
// FUNCTION: SHH 0x10e65150 ?At@?$TArray@UTXML2DGridLocation@@@@QAEAAUTXML2DGridLocation@@H@Z // FUNCTION: SHH360 0x82b51a38
template TXML2DGridLocation& TArray<TXML2DGridLocation>::At(int);
// FUNCTION: SHH 0x10e65240 ?At@?$TArray@UTXMLFocusPointref@@@@QAEAAUTXMLFocusPointref@@H@Z // FUNCTION: SHH360 0x82b51ae0
template TXMLFocusPointref& TArray<TXMLFocusPointref>::At(int);
// FUNCTION: SHH 0x10e65330 ?Expand@?$TArray@UTXMLFocusPointref@@@@AAEXH@Z // FUNCTION: SHH360 0x82b53e88
template void TArray<TXMLFocusPointref>::Expand(int);
// FUNCTION: SHH 0x10e653d0 ?MoveToNewBuffer@?$TArray@UTXMLFocusPointref@@@@AAEXXZ // FUNCTION: SHH360 0x82b539d8
template void TArray<TXMLFocusPointref>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e65450 ??$Destroy@PAUTXMLFocusPointref@@@opt@@YAXPAUTXMLFocusPointref@@0@Z // FUNCTION: SHH360 0x82b53628
template void opt::Destroy<TXMLFocusPointref*>(TXMLFocusPointref*, TXMLFocusPointref*);
// FUNCTION: SHH 0x10e654c0 ?At@?$TArray@UTMXLFocusPointBlock@@@@QAEAAUTMXLFocusPointBlock@@H@Z // FUNCTION: SHH360 0x82b51b88
template TMXLFocusPointBlock& TArray<TMXLFocusPointBlock>::At(int);
// FUNCTION: SHH 0x10e655b0 ??$Destroy@PAUTMXLFocusPointBlock@@@opt@@YAXPAUTMXLFocusPointBlock@@0@Z // FUNCTION: SHH360 0x82b53f30
template void opt::Destroy<TMXLFocusPointBlock*>(TMXLFocusPointBlock*, TMXLFocusPointBlock*);
// FUNCTION: SHH 0x10e65660 ??1?$TArray@UTXML2DGridLocation@@@@UAE@XZ // FUNCTION: SHH360 0x82b534b0
template TArray<TXML2DGridLocation>::~TArray();
// FUNCTION: SHH 0x10e65770 ?OnHeapSwitch@?$TArray@UTXML2DGridLocation@@@@UAEXXZ // FUNCTION: SHH360 0x82b51978
template void TArray<TXML2DGridLocation>::OnHeapSwitch();
// FUNCTION: SHH 0x10e657b0 ?OnHeapReset@?$TArray@UTXML2DGridLocation@@@@UAEXXZ // FUNCTION: SHH360 0x82b53570
template void TArray<TXML2DGridLocation>::OnHeapReset();
// FUNCTION: SHH 0x10e65b70 ??$XML_ElementList@UTXML2DGridLocation@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXML2DGridLocation@@@@H@Z // FUNCTION: SHH360 0x82b54cf0
template void TXMLPropertyTextStreamReader::XML_ElementList<TXML2DGridLocation>(TXMLPropertyFormatter&, char const*, TArray<TXML2DGridLocation>&, int);
// FUNCTION: SHH 0x10e65cc0 ??$XML_ElementList@UTXML2DGridLocation@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXML2DGridLocation@@@@H@Z // FUNCTION: SHH360 0x82b54e58
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXML2DGridLocation>(TXMLPropertyFormatter&, char const*, TArray<TXML2DGridLocation>&, int);
// FUNCTION: SHH 0x10e65da0 ??$XML_ElementList@UTXML2DGridLocation@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXML2DGridLocation@@@@H@Z // FUNCTION: SHH360 0x82b54f90
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXML2DGridLocation>(TXMLPropertyFormatter&, char const*, TArray<TXML2DGridLocation>&, int);
// FUNCTION: SHH 0x10e65f70 ??$XML_ElementList@UTXMLFocusPointref@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFocusPointref@@@@H@Z // FUNCTION: SHH360 0x82b55a58
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLFocusPointref>(TXMLPropertyFormatter&, char const*, TArray<TXMLFocusPointref>&, int);
// FUNCTION: SHH 0x10e66160 ??$XML_ElementList@UTXMLFocusPointref@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFocusPointref@@@@H@Z // FUNCTION: SHH360 0x82b55c08
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLFocusPointref>(TXMLPropertyFormatter&, char const*, TArray<TXMLFocusPointref>&, int);
// FUNCTION: SHH 0x10e662d0 ??$XML_ElementList@UTXMLFocusPointref@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFocusPointref@@@@H@Z // FUNCTION: SHH360 0x82b55d80
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLFocusPointref>(TXMLPropertyFormatter&, char const*, TArray<TXMLFocusPointref>&, int);
// FUNCTION: SHH 0x10e664a0 ??$XML_ElementList@UTMXLFocusPointBlock@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMXLFocusPointBlock@@@@H@Z // FUNCTION: SHH360 0x82b56710
template void TXMLPropertyTextStreamReader::XML_ElementList<TMXLFocusPointBlock>(TXMLPropertyFormatter&, char const*, TArray<TMXLFocusPointBlock>&, int);
// FUNCTION: SHH 0x10e66750 ??0?$TArray@UTXML2DGridLocation@@@@QAE@XZ // FUNCTION: SHH360 0x82b51920
template TArray<TXML2DGridLocation>::TArray();
// FUNCTION: SHH 0x10e667d0 ?Clear@?$TArray@UTXML2DGridLocation@@@@QAEXXZ // FUNCTION: SHH360 0x82b53528
template void TArray<TXML2DGridLocation>::Clear();
// FUNCTION: SHH 0x10e66870 ??$XML_ElementList@UTMXLFocusPointBlock@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMXLFocusPointBlock@@@@H@Z // FUNCTION: SHH360 0x82b565b0
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TMXLFocusPointBlock>(TXMLPropertyFormatter&, char const*, TArray<TMXLFocusPointBlock>&, int);
// FUNCTION: SHH 0x10e669d0 ??$XML_ElementList@UTMXLFocusPointBlock@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMXLFocusPointBlock@@@@H@Z // FUNCTION: SHH360 0x82b560b8
template void TXMLPropertyTextStreamWriter::XML_ElementList<TMXLFocusPointBlock>(TXMLPropertyFormatter&, char const*, TArray<TMXLFocusPointBlock>&, int);
// FUNCTION: SHH 0x10e66c10 ?SetLength@?$TArray@UTXML2DGridLocation@@@@QAEXHABUTXML2DGridLocation@@@Z // FUNCTION: SHH360 0x82b53f60
template void TArray<TXML2DGridLocation>::SetLength(int, TXML2DGridLocation const&);
// FUNCTION: SHH 0x10e66d30 ?SetLength@?$TArray@UTXMLFocusPointref@@@@QAEXHABUTXMLFocusPointref@@@Z // FUNCTION: SHH360 0x82b54028
template void TArray<TXMLFocusPointref>::SetLength(int, TXMLFocusPointref const&);
// FUNCTION: SHH 0x10e66e70 ?SetAllocLength@?$TArray@UTXMLFocusPointref@@@@QAEXH@Z // FUNCTION: SHH360 0x82b53a68
template void TArray<TXMLFocusPointref>::SetAllocLength(int);
// FUNCTION: SHH 0x10e66fe0 ?Allocate@?$TArray@UTXMLFocusPointref@@@@CAPAUTXMLFocusPointref@@H@Z // FUNCTION: SHH360 0x82b51c18
template TXMLFocusPointref* TArray<TXMLFocusPointref>::Allocate(int);
// FUNCTION: SHH 0x10e670f0 ?SetLength@?$TArray@UTMXLFocusPointBlock@@@@QAEXHABUTMXLFocusPointBlock@@@Z // FUNCTION: SHH360 0x82b56378
template void TArray<TMXLFocusPointBlock>::SetLength(int, TMXLFocusPointBlock const&);
// FUNCTION: SHH 0x10e67320 ??0?$TArray@UTXML2DGridLocation@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82b546a0
template TArray<TXML2DGridLocation>::TArray(TArray<TXML2DGridLocation> const&);
// FUNCTION: SHH 0x10e673f0 ?Add@?$TArray@UTXML2DGridLocation@@@@QAEHABUTXML2DGridLocation@@@Z // FUNCTION: SHH360 0x82b54108
template int TArray<TXML2DGridLocation>::Add(TXML2DGridLocation const&);
// FUNCTION: SHH 0x10e67580 ?Erase@?$TArray@UTXML2DGridLocation@@@@QAEXPAUTXML2DGridLocation@@0@Z // FUNCTION: SHH360 0x82b52260
template void TArray<TXML2DGridLocation>::Erase(TXML2DGridLocation*, TXML2DGridLocation*);
// FUNCTION: SHH 0x10e67690 ?SetAllocLength@?$TArray@UTXML2DGridLocation@@@@QAEXH@Z // FUNCTION: SHH360 0x82b53bf8
template void TArray<TXML2DGridLocation>::SetAllocLength(int);
// FUNCTION: SHH 0x10e677f0 ?Expand@?$TArray@UTXML2DGridLocation@@@@AAEXH@Z // FUNCTION: SHH360 0x82b53d40
template void TArray<TXML2DGridLocation>::Expand(int);
// FUNCTION: SHH 0x10e67890 ?Erase@?$TArray@UTXMLFocusPointref@@@@QAEXPAUTXMLFocusPointref@@0@Z // FUNCTION: SHH360 0x82b53720
template void TArray<TXMLFocusPointref>::Erase(TXMLFocusPointref*, TXMLFocusPointref*);
// FUNCTION: SHH 0x10e67980 ?Add@?$TArray@UTMXLFocusPointBlock@@@@QAEHABUTMXLFocusPointBlock@@@Z // FUNCTION: SHH360 0x82b56438
template int TArray<TMXLFocusPointBlock>::Add(TMXLFocusPointBlock const&);
// FUNCTION: SHH 0x10e67bc0 ?Erase@?$TArray@UTMXLFocusPointBlock@@@@QAEXPAUTMXLFocusPointBlock@@0@Z // FUNCTION: SHH360 0x82b552a0
template void TArray<TMXLFocusPointBlock>::Erase(TMXLFocusPointBlock*, TMXLFocusPointBlock*);
// FUNCTION: SHH 0x10e67cb0 ?SetAllocLength@?$TArray@UTMXLFocusPointBlock@@@@QAEXH@Z // FUNCTION: SHH360 0x82b55808
template void TArray<TMXLFocusPointBlock>::SetAllocLength(int);
// FUNCTION: SHH 0x10e67e20 ?Expand@?$TArray@UTMXLFocusPointBlock@@@@AAEXH@Z // FUNCTION: SHH360 0x82b55920
template void TArray<TMXLFocusPointBlock>::Expand(int);
// FUNCTION: SHH 0x10e67fe0 ??4?$TArray@UTXML2DGridLocation@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82b54710
template TArray<TXML2DGridLocation>& TArray<TXML2DGridLocation>::operator=(TArray<TXML2DGridLocation> const&);
// FUNCTION: SHH 0x10e680c0 ?Add@?$TArray@UTXML2DGridLocation@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82b543f8
template void TArray<TXML2DGridLocation>::Add(TArray<TXML2DGridLocation> const&);
// FUNCTION: SHH 0x10e68150 ?Allocate@?$TArray@UTXML2DGridLocation@@@@CAPAUTXML2DGridLocation@@H@Z // FUNCTION: SHH360 0x82b51d40
template TXML2DGridLocation* TArray<TXML2DGridLocation>::Allocate(int);
// FUNCTION: SHH 0x10e681a0 ?MoveToNewBuffer@?$TArray@UTXML2DGridLocation@@@@AAEXXZ // FUNCTION: SHH360 0x82b53de8
template void TArray<TXML2DGridLocation>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e68430 ?Allocate@?$TArray@UTMXLFocusPointBlock@@@@CAPAUTMXLFocusPointBlock@@H@Z // FUNCTION: SHH360 0x82b51de0
template TMXLFocusPointBlock* TArray<TMXLFocusPointBlock>::Allocate(int);
// FUNCTION: SHH 0x10e68480 ?MoveToNewBuffer@?$TArray@UTMXLFocusPointBlock@@@@AAEXXZ // FUNCTION: SHH360 0x82b559c8
template void TArray<TMXLFocusPointBlock>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e685c0 ?Reset@?$TArray@UTXML2DGridLocation@@@@QAEXXZ // FUNCTION: SHH360 0x82b523f0
template void TArray<TXML2DGridLocation>::Reset();
// FUNCTION: SHH 0x10e68690 ??$Add@PBUTXML2DGridLocation@@@?$TArray@UTXML2DGridLocation@@@@QAEXPBUTXML2DGridLocation@@0@Z // FUNCTION: SHH360 0x82b541c8
template void TArray<TXML2DGridLocation>::Add<TXML2DGridLocation const*>(TXML2DGridLocation const*, TXML2DGridLocation const*);
// FUNCTION: SHH 0x10e65890 ??_E?$TArray@UTXML2DGridLocation@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b535d8


// FUNCTION: SHH 0x10e64650 ??1TXMLFocusPointref@@QAE@XZ // FUNCTION: SHH360 0x82b51918
// FUNCTION: SHH 0x10e64950 ??$XML_Element@UTXML2DGridLocation@@@TXMLPropertyFormatter@@QAEXPBDAAUTXML2DGridLocation@@00@Z // FUNCTION: SHH360 0x82b554a8
// FUNCTION: SHH 0x10e64b00 ??$XML_ElementList@UTXML2DGridLocation@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXML2DGridLocation@@@@H@Z // FUNCTION: SHH360 0x82b55558
// FUNCTION: SHH 0x10e64ce0 ??$XML_ElementList@UTXMLFocusPointref@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLFocusPointref@@@@H@Z // FUNCTION: SHH360 0x82b56510
// FUNCTION: SHH 0x10e64ee0 ??$XML_ElementList@UTMXLFocusPointBlock@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTMXLFocusPointBlock@@@@H@Z // FUNCTION: SHH360 0x82b568b0
// FUNCTION: SHH 0x10e650e0 ??0TXMLFocusPointref@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82b519b0
// FUNCTION: SHH 0x10e658d0 ??$XML_Element@UTXML2DGridLocation@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXML2DGridLocation@@11@Z // FUNCTION: SHH360 0x82b54ac8
// FUNCTION: SHH 0x10e66670 ??0TMXLFocusPointBlock@@QAE@XZ // FUNCTION: SHH360 0x82b538b0
// FUNCTION: SHH 0x10e66ba0 ??1TMXLFocusPointBlock@@QAE@XZ // FUNCTION: SHH360 0x82b53658
// FUNCTION: SHH 0x10e67030 ??$UninitializedCopy@PAUTXMLFocusPointref@@PAU1@@opt@@YAXPAUTXMLFocusPointref@@00@Z // FUNCTION: SHH360 0x82b53690
// FUNCTION: SHH 0x10e67230 ??0TMXLFocusPointBlock@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82b548c0
// FUNCTION: SHH 0x10e67ec0 ??4TXMLFocusPointref@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82b51cc8
// FUNCTION: SHH 0x10e67f30 ??4TMXLFocusPointBlock@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82b54960
// FUNCTION: SHH 0x10e68220 ??$UninitializedCopy@PAUTXML2DGridLocation@@PAU1@@opt@@YAXPAUTXML2DGridLocation@@00@Z // FUNCTION: SHH360 0x82b53830
// FUNCTION: SHH 0x10e682c0 ??$Move@PAUTXML2DGridLocation@@PAU1@@opt@@YAXPAUTXML2DGridLocation@@00@Z // FUNCTION: SHH360 0x82b53870
// FUNCTION: SHH 0x10e68360 ??$MoveOpt@PAUTXMLFocusPointref@@PAU1@@detail@opt@@YAXPAUTXMLFocusPointref@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82b52378
// FUNCTION: SHH 0x10e68500 ??$UninitializedCopy@PAUTMXLFocusPointBlock@@PAU1@@opt@@YAXPAUTMXLFocusPointBlock@@00@Z // FUNCTION: SHH360 0x82b555f8
// FUNCTION: SHH 0x10e686d0 ??$MoveOpt@PAUTMXLFocusPointBlock@@PAU1@@detail@opt@@YAXPAUTMXLFocusPointBlock@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82b553f8

#include "SHV_IInvestigationFocus.h"
#include "StdRTTI.h"

// FUNCTION: SHH 0x10e64a90 ??$rtti_cast@UIInvestigationFocusPoint@@@@YAPAUIInvestigationFocusPoint@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82b52198
template IInvestigationFocusPoint* rtti_cast<IInvestigationFocusPoint>(TRTTI*);

// FUNCTION: SHH 0x10e645b0 ??1TFocusPointGridLocationMessage@@UAE@XZ // FUNCTION: SHH360 0x82b52128
// FUNCTION: SHH 0x10e645d0 ??_GTFocusPointGridLocationMessage@@UAEPAXI@Z // FUNCTION: SHH360 0x82b52138
// FUNCTION: SHH 0x10e64610 ??_GTPuzzleControllerMessage@@UAEPAXI@Z // FUNCTION: SHH360 0x82b51880

// FUNCTION: SHH360 0x82b51430 ?ValidateData@TXML2DGridLocation@@QAA_NHH@Z
// FUNCTION: SHH360 0x82b51468 ??8TXML2DGridLocation@@QBA_NABU0@@Z
// FUNCTION: SHH360 0x82b51498 ??4TXML2DGridLocation@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82b514b0 ??0TXML2DGridLocation@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82b514c8 ??0TXML2DGridLocation@@QAA@HH@Z
// FUNCTION: SHH360 0x82b51520 ?GetXCoord@TXML2DGridLocation@@QBAHXZ
// FUNCTION: SHH360 0x82b51528 ?GetYCoord@TXML2DGridLocation@@QBAHXZ
// FUNCTION: SHH360 0x82b515c8 ?CheckLocation@TXMLFocusPointref@@QBA_NABU1@@Z
// FUNCTION: SHH360 0x82b51600 ?GetLocation@TXMLFocusPointref@@QBAABUTXML2DGridLocation@@XZ
// FUNCTION: SHH360 0x82b51608 ?GetName@TXMLFocusPointref@@QAAABUTString@@XZ
// FUNCTION: SHH360 0x82b51610 ?GetFocusPoint@TXMLFocusPointref@@QBAPAUIInvestigationFocusPoint@@XZ
// FUNCTION: SHH360 0x82b51840 ??0TPuzzleControllerMessage@@QAA@XZ
// FUNCTION: SHH360 0x82b51850 ?GetRTTIName@TPuzzleControllerMessage@@SAPBDXZ
// FUNCTION: SHH360 0x82b51870 ??1TPuzzleControllerMessage@@UAA@XZ
// FUNCTION: SHH360 0x82b51998 ?Length@?$TArray@UTXML2DGridLocation@@@@QBAHXZ
// FUNCTION: SHH360 0x82b519a0 ?Length@?$TArray@UTXMLFocusPointref@@@@QBAHXZ
// FUNCTION: SHH360 0x82b519a8 ?Length@?$TArray@UTMXLFocusPointBlock@@@@QBAHXZ
// FUNCTION: SHH360 0x82b51a08 ?IsPtrType@?$type_utils@UTXMLFocusPointref@@@@SA_NXZ
// FUNCTION: SHH360 0x82b51a10 ?IsInGlobalHeap@?$type_utils@UTXMLFocusPointref@@@@SA_NABUTXMLFocusPointref@@@Z
// FUNCTION: SHH360 0x82b51a18 ?Begin@?$TArray@UTXML2DGridLocation@@@@QAAPAUTXML2DGridLocation@@XZ
// FUNCTION: SHH360 0x82b51a20 ?End@?$TArray@UTXML2DGridLocation@@@@QAAPAUTXML2DGridLocation@@XZ
// FUNCTION: SHH360 0x82b51ac0 ?Begin@?$TArray@UTXMLFocusPointref@@@@QAAPAUTXMLFocusPointref@@XZ
// FUNCTION: SHH360 0x82b51b68 ?Begin@?$TArray@UTMXLFocusPointBlock@@@@QAAPAUTMXLFocusPointBlock@@XZ
// FUNCTION: SHH360 0x82b51b70 ?End@?$TArray@UTMXLFocusPointBlock@@@@QAAPAUTMXLFocusPointBlock@@XZ
// FUNCTION: SHH360 0x82b51c10 ??$DestroyOpt@PAUTXML2DGridLocation@@@detail@opt@@YAXPAUTXML2DGridLocation@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b51c40 ??_GTXMLFocusPointref@@QAAPAXI@Z
// FUNCTION: SHH360 0x82b51c98 ?Back@?$TArray@UTXML2DGridLocation@@@@QAAAAUTXML2DGridLocation@@XZ
// FUNCTION: SHH360 0x82b51ca8 ?Back@?$TArray@UTXMLFocusPointref@@@@QAAAAUTXMLFocusPointref@@XZ
// FUNCTION: SHH360 0x82b51cb8 ?Back@?$TArray@UTMXLFocusPointBlock@@@@QAAAAUTMXLFocusPointBlock@@XZ
// FUNCTION: SHH360 0x82b51d20 ?IsPtrType@?$type_utils@UTXML2DGridLocation@@@@SA_NXZ
// FUNCTION: SHH360 0x82b51d28 ?IsInGlobalHeap@?$type_utils@UTXML2DGridLocation@@@@SA_NABUTXML2DGridLocation@@@Z
// FUNCTION: SHH360 0x82b51d30 ?IsPtrType@?$type_utils@UTMXLFocusPointBlock@@@@SA_NXZ
// FUNCTION: SHH360 0x82b51d38 ?IsInGlobalHeap@?$type_utils@UTMXLFocusPointBlock@@@@SA_NABUTMXLFocusPointBlock@@@Z
// FUNCTION: SHH360 0x82b51e08 ?Begin@?$TArray@UTXML2DGridLocation@@@@QBAPBUTXML2DGridLocation@@XZ
// FUNCTION: SHH360 0x82b51e10 ?End@?$TArray@UTXML2DGridLocation@@@@QBAPBUTXML2DGridLocation@@XZ
// FUNCTION: SHH360 0x82b51e28 ??$placement_new@UTXML2DGridLocation@@U1@@@YAPAUTXML2DGridLocation@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b51e70 ?GetRTTI@TPuzzleControllerMessage@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b51fb0 ??0TFocusPointGridLocationMessage@@QAA@XZ
// FUNCTION: SHH360 0x82b51fd0 ?GetRTTIName@TFocusPointGridLocationMessage@@SAPBDXZ
// FUNCTION: SHH360 0x82b51ff0 ?GetRTTI@TFocusPointGridLocationMessage@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b52180 ??A?$TArray@UTXML2DGridLocation@@@@QAAAAUTXML2DGridLocation@@H@Z
// FUNCTION: SHH360 0x82b52188 ??A?$TArray@UTXMLFocusPointref@@@@QAAAAUTXMLFocusPointref@@H@Z
// FUNCTION: SHH360 0x82b52190 ??A?$TArray@UTMXLFocusPointBlock@@@@QAAAAUTMXLFocusPointBlock@@H@Z
// FUNCTION: SHH360 0x82b52208 ??$Destroy@PAUTXML2DGridLocation@@@opt@@YAXPAUTXML2DGridLocation@@0@Z
// FUNCTION: SHH360 0x82b52458 ??$UninitializedCopyOpt@PAUTXML2DGridLocation@@PAU1@@detail@opt@@YAXPAUTXML2DGridLocation@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b52490 ??$MoveOpt@PAUTXML2DGridLocation@@PAU1@@detail@opt@@YAXPAUTXML2DGridLocation@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b536c0 ??_GTMXLFocusPointBlock@@QAAPAXI@Z
// FUNCTION: SHH360 0x82b53800 ??$Move@PAUTXMLFocusPointref@@PAU1@@opt@@YAXPAUTXMLFocusPointref@@00@Z
// FUNCTION: SHH360 0x82b53b60 ??$DestroyOpt@PAUTMXLFocusPointBlock@@@detail@opt@@YAXPAUTMXLFocusPointBlock@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b54010 ?Reserve@?$TArray@UTXML2DGridLocation@@@@QAAXH@Z
// FUNCTION: SHH360 0x82b540f0 ?Reserve@?$TArray@UTXMLFocusPointref@@@@QAAXH@Z
// FUNCTION: SHH360 0x82b54378 ?AddAndGet@?$TArray@UTXML2DGridLocation@@@@QAAAAUTXML2DGridLocation@@ABU2@@Z
// FUNCTION: SHH360 0x82b543b8 ?AddAndGet@?$TArray@UTXMLFocusPointref@@@@QAAAAUTXMLFocusPointref@@ABU2@@Z
// FUNCTION: SHH360 0x82b54860 ??$XML_SerializationDelegate@UTXML2DGridLocation@@@@YAXAAUTXML2DGridLocation@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82b549e0 ??$placement_new@UTMXLFocusPointBlock@@U1@@@YAPAUTMXLFocusPointBlock@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b549f8 ??$XML_Element@UTXML2DGridLocation@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXML2DGridLocation@@11@Z
// FUNCTION: SHH360 0x82b54a68 ??$XML_Element@UTXML2DGridLocation@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXML2DGridLocation@@11@Z
// FUNCTION: SHH360 0x82b54c90 ??$XML_Element@UTXML2DGridLocation@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXML2DGridLocation@@11@Z
// FUNCTION: SHH360 0x82b551a0 ??$XML_ElementList@UTXML2DGridLocation@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXML2DGridLocation@@@@H@Z
// FUNCTION: SHH360 0x82b553a8 ??$UninitializedCopyOpt@PAUTMXLFocusPointBlock@@PAU1@@detail@opt@@YAXPAUTMXLFocusPointBlock@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b55648 ??$Move@PAUTMXLFocusPointBlock@@PAU1@@opt@@YAXPAUTMXLFocusPointBlock@@00@Z
// FUNCTION: SHH360 0x82b55798 ??$XML_SerializationDelegate@UTXMLFocusPointref@@@@YAXAAUTXMLFocusPointref@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82b55800 ??$XML_SerializationDelegate@UTMXLFocusPointBlock@@@@YAXAAUTMXLFocusPointBlock@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82b562a0 ??$XML_ElementList@UTMXLFocusPointBlock@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMXLFocusPointBlock@@@@H@Z
// FUNCTION: SHH360 0x82b56420 ?Reserve@?$TArray@UTMXLFocusPointBlock@@@@QAAXH@Z
// FUNCTION: SHH360 0x82b566d0 ?AddAndGet@?$TArray@UTMXLFocusPointBlock@@@@QAAAAUTMXLFocusPointBlock@@ABU2@@Z
// FUNCTION: SHH360 0x82b51e50 ?CheckName@TXMLFocusPointref@@QBA_NABU1@@Z
// FUNCTION: SHH360 0x82b51ac8 ?End@?$TArray@UTXMLFocusPointref@@@@QAAPAUTXMLFocusPointref@@XZ
// FUNCTION: SHH360 0x82b51d68 ??$placement_new@UTXMLFocusPointref@@U1@@@YAPAUTXMLFocusPointref@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b52210 ??$DestroyOpt@PAUTXMLFocusPointref@@@detail@opt@@YAXPAUTXMLFocusPointref@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b52310 ??$UninitializedCopyOpt@PAUTXMLFocusPointref@@PAU1@@detail@opt@@YAXPAUTXMLFocusPointref@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b55fa8 ??$XML_ElementList@UTXMLFocusPointref@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFocusPointref@@@@H@Z
