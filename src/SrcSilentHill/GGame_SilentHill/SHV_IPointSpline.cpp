// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
// include: c:\slayer\PC
#include <Slayer\standard\TPropertySystem.h>
#include "SHV_IPointSpline.h"
#include <SrcCore\GCore\GObjects\InstanceManager.h>
#include "../../SrcCore/GCore/GObjects/GO.h"
#include <limits.h>
#include "TProperty.h"
#include "StdRTTI.h"
#include "StdDynArray.hpp"
#include "SHV_TGSilentHillInterface.h"
#include "SHV_TSilentHillOptions.h"
#include "TInstRenderData.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
struct TControlPoint;
struct TSplineCR;
struct TStrippedIPointSpline;
// FUNCTION: SHH 0x10ebcfa0 ??0?$TArray@PAUTControlPoint@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82b8e548
// FUNCTION: SHH 0x10ebd070 ??0?$TArray@PAUTControlPoint@@@@QAE@XZ // FUNCTION: SHH360 0x82b80be0
// FUNCTION: SHH 0x10ebd0f0 ??1?$TArray@PAUTControlPoint@@@@UAE@XZ // FUNCTION: SHH360 0x82b87438
// FUNCTION: SHH 0x10ebd1e0 ?Clear@?$TArray@PAUTControlPoint@@@@QAEXXZ // FUNCTION: SHH360 0x82b874b0
// FUNCTION: SHH 0x10ebd260 ?Reset@?$TArray@PAUTControlPoint@@@@QAEXXZ // FUNCTION: SHH360 0x82b874f8
// FUNCTION: SHH 0x10ebd310 ?OnHeapSwitch@?$TArray@PAUTControlPoint@@@@UAEXXZ // FUNCTION: SHH360 0x82b80c38
// FUNCTION: SHH 0x10ebd350 ?OnHeapReset@?$TArray@PAUTControlPoint@@@@UAEXXZ // FUNCTION: SHH360 0x82b87560
// FUNCTION: SHH 0x10ebd410 ?Add@?$TArray@PAUTControlPoint@@@@QAEHABQAUTControlPoint@@@Z // FUNCTION: SHH360 0x82b890a8
// FUNCTION: SHH 0x10ebd830 ?Remove@?$TArray@PAUTControlPoint@@@@QAE_NH@Z // FUNCTION: SHH360 0x82b88a00
// FUNCTION: SHH 0x10ebde60 ??0?$TArray@PAUTSplineCR@@@@QAE@XZ // FUNCTION: SHH360 0x82b80ce8
// FUNCTION: SHH 0x10ebdee0 ??1?$TArray@PAUTSplineCR@@@@UAE@XZ // FUNCTION: SHH360 0x82b87710
// FUNCTION: SHH 0x10ebdfd0 ?OnHeapSwitch@?$TArray@PAUTSplineCR@@@@UAEXXZ // FUNCTION: SHH360 0x82b80d40
// FUNCTION: SHH 0x10ebe010 ?OnHeapReset@?$TArray@PAUTSplineCR@@@@UAEXXZ // FUNCTION: SHH360 0x82b87788
// FUNCTION: SHH 0x10ebe0d0 ?Add@?$TArray@PAUTSplineCR@@@@QAEHABQAUTSplineCR@@@Z // FUNCTION: SHH360 0x82b892e8
// FUNCTION: SHH 0x10ebe230 ?Remove@?$TArray@PAUTSplineCR@@@@QAE_NH@Z // FUNCTION: SHH360 0x82b88a60
// FUNCTION: SHH 0x10ebe2a0 ?Contains@?$TArray@PAUTSplineCR@@@@QBE_NABQAUTSplineCR@@@Z // FUNCTION: SHH360 0x82b80d68
// FUNCTION: SHH 0x10ebe3c0 ??0?$TArray@PAUTStrippedIPointSpline@@@@QAE@XZ // FUNCTION: SHH360 0x82b80db0
// FUNCTION: SHH 0x10ebe440 ??1?$TArray@PAUTStrippedIPointSpline@@@@UAE@XZ // FUNCTION: SHH360 0x82b877f0
// FUNCTION: SHH 0x10ebe530 ?OnHeapSwitch@?$TArray@PAUTStrippedIPointSpline@@@@UAEXXZ // FUNCTION: SHH360 0x82b80e08
// FUNCTION: SHH 0x10ebe570 ?OnHeapReset@?$TArray@PAUTStrippedIPointSpline@@@@UAEXXZ // FUNCTION: SHH360 0x82b87868
// FUNCTION: SHH 0x10ebe630 ?Add@?$TArray@PAUTStrippedIPointSpline@@@@QAEHABQAUTStrippedIPointSpline@@@Z // FUNCTION: SHH360 0x82b893c8
// FUNCTION: SHH 0x10ebe790 ?Contains@?$TArray@PAUTStrippedIPointSpline@@@@QBE_NABQAUTStrippedIPointSpline@@@Z // FUNCTION: SHH360 0x82b80e28
// FUNCTION: SHH 0x10ebe890 ??_G?$TArray@PAUTControlPoint@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b87a08
// FUNCTION: SHH 0x10ebea30 ??_E?$TArray@PAUTSplineCR@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b87aa8
// FUNCTION: SHH 0x10ebea70 ??_G?$TArray@PAUTStrippedIPointSpline@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b87af8
// FUNCTION: SHH 0x10ebeab0 ?At@?$TArray@PAUTControlPoint@@@@QAEAAPAUTControlPoint@@H@Z // FUNCTION: SHH360 0x82b80ec0
// FUNCTION: SHH 0x10ebeba0 ?At@?$TArray@PAUTControlPoint@@@@QBEABQAUTControlPoint@@H@Z // FUNCTION: SHH360 0x82b80f48
// FUNCTION: SHH 0x10ebed20 ?Erase@?$TArray@PAUTControlPoint@@@@QAEXPAPAUTControlPoint@@0@Z // FUNCTION: SHH360 0x82b87b48
// FUNCTION: SHH 0x10ebee00 ?Expand@?$TArray@PAUTControlPoint@@@@AAEXH@Z // FUNCTION: SHH360 0x82b88ac0
// FUNCTION: SHH 0x10ebeea0 ?MoveToNewBuffer@?$TArray@PAUTControlPoint@@@@AAEXXZ // FUNCTION: SHH360 0x82b87bf0
// FUNCTION: SHH 0x10ebf160 ?At@?$TArray@PAUTSplineCR@@@@QAEAAPAUTSplineCR@@H@Z // FUNCTION: SHH360 0x82b810a8
// FUNCTION: SHH 0x10ebf250 ?Erase@?$TArray@PAUTSplineCR@@@@QAEXPAPAUTSplineCR@@0@Z // FUNCTION: SHH360 0x82b87c80
// FUNCTION: SHH 0x10ebf330 ?Expand@?$TArray@PAUTSplineCR@@@@AAEXH@Z // FUNCTION: SHH360 0x82b88b68
// FUNCTION: SHH 0x10ebf3d0 ?MoveToNewBuffer@?$TArray@PAUTSplineCR@@@@AAEXXZ // FUNCTION: SHH360 0x82b87d28
// FUNCTION: SHH 0x10ebf7d0 ?Expand@?$TArray@PAUTStrippedIPointSpline@@@@AAEXH@Z // FUNCTION: SHH360 0x82b88c10
// FUNCTION: SHH 0x10ebf870 ?MoveToNewBuffer@?$TArray@PAUTStrippedIPointSpline@@@@AAEXXZ // FUNCTION: SHH360 0x82b87db8
// FUNCTION: SHH 0x10ec0370 ?SetAllocLength@?$TArray@PAUTControlPoint@@@@QAEXH@Z // FUNCTION: SHH360 0x82b87e48
// FUNCTION: SHH 0x10ec0520 ?Allocate@?$TArray@PAUTControlPoint@@@@CAPAPAUTControlPoint@@H@Z // FUNCTION: SHH360 0x82b81158
// FUNCTION: SHH 0x10ec0570 ??$Add@PBQAUTControlPoint@@@?$TArray@PAUTControlPoint@@@@QAEXPBQAUTControlPoint@@0@Z // FUNCTION: SHH360 0x82b899e8
// FUNCTION: SHH 0x10ec09d0 ?SetAllocLength@?$TArray@PAUTSplineCR@@@@QAEXH@Z // FUNCTION: SHH360 0x82b87fc8
// FUNCTION: SHH 0x10ec0b80 ?Allocate@?$TArray@PAUTSplineCR@@@@CAPAPAUTSplineCR@@H@Z // FUNCTION: SHH360 0x82b81240
// FUNCTION: SHH 0x10ec0bd0 ?SetAllocLength@?$TArray@PAUTStrippedIPointSpline@@@@QAEXH@Z // FUNCTION: SHH360 0x82b880e0
// FUNCTION: SHH 0x10ec0d80 ?Allocate@?$TArray@PAUTStrippedIPointSpline@@@@CAPAPAUTStrippedIPointSpline@@H@Z // FUNCTION: SHH360 0x82b81278
// FUNCTION: SHH 0x10ec1010 ?Erase@?$TArray@PAUTStrippedIPointSpline@@@@QAEXPAPAUTStrippedIPointSpline@@0@Z // FUNCTION: SHH360 0x82b83ab8
#include "TInstRenderData.hpp"
template TArray<TControlPoint*>::TArray(TArray<TControlPoint*> const&);
template TArray<TControlPoint*>::TArray();
template TArray<TControlPoint*>::~TArray();
template void TArray<TControlPoint*>::Clear();
template void TArray<TControlPoint*>::Reset();
template void TArray<TControlPoint*>::OnHeapSwitch();
template void TArray<TControlPoint*>::OnHeapReset();
template int TArray<TControlPoint*>::Add(TControlPoint* const&);
template bool TArray<TControlPoint*>::Remove(int);
template TArray<TSplineCR*>::TArray();
template TArray<TSplineCR*>::~TArray();
template void TArray<TSplineCR*>::OnHeapSwitch();
template void TArray<TSplineCR*>::OnHeapReset();
template int TArray<TSplineCR*>::Add(TSplineCR* const&);
template bool TArray<TSplineCR*>::Remove(int);
template bool TArray<TSplineCR*>::Contains(TSplineCR* const&)const ;
template TArray<TStrippedIPointSpline*>::TArray();
template TArray<TStrippedIPointSpline*>::~TArray();
template void TArray<TStrippedIPointSpline*>::OnHeapSwitch();
template void TArray<TStrippedIPointSpline*>::OnHeapReset();
template int TArray<TStrippedIPointSpline*>::Add(TStrippedIPointSpline* const&);
template bool TArray<TStrippedIPointSpline*>::Contains(TStrippedIPointSpline* const&)const ;
// FUNCTION: SHH 0x10ebd570 ?Insert@?$TArray@PAUTControlPoint@@@@QAEPAPAUTControlPoint@@PAPAU2@ABQAU2@@Z // FUNCTION: SHH360 0x82b89188
template TControlPoint*& TArray<TControlPoint*>::At(int);
template TControlPoint* const& TArray<TControlPoint*>::At(int)const ;
template void TArray<TControlPoint*>::Erase(TControlPoint**, TControlPoint**);
template void TArray<TControlPoint*>::Expand(int);
template void TArray<TControlPoint*>::MoveToNewBuffer();
template TSplineCR*& TArray<TSplineCR*>::At(int);
template void TArray<TSplineCR*>::Erase(TSplineCR**, TSplineCR**);
template void TArray<TSplineCR*>::Expand(int);
template void TArray<TSplineCR*>::MoveToNewBuffer();
template void TArray<TStrippedIPointSpline*>::Expand(int);
template void TArray<TStrippedIPointSpline*>::MoveToNewBuffer();
template void TArray<TControlPoint*>::SetAllocLength(int);
template TControlPoint** TArray<TControlPoint*>::Allocate(int);
template void TArray<TControlPoint*>::Add<TControlPoint* const*>(TControlPoint* const*, TControlPoint* const*);
template void TArray<TSplineCR*>::SetAllocLength(int);
template TSplineCR** TArray<TSplineCR*>::Allocate(int);
template void TArray<TStrippedIPointSpline*>::SetAllocLength(int);
template TStrippedIPointSpline** TArray<TStrippedIPointSpline*>::Allocate(int);
template void TArray<TStrippedIPointSpline*>::Erase(TStrippedIPointSpline**, TStrippedIPointSpline**);
// FUNCTION: SHH 0x10ebec90 ?Add@?$TArray@PAUTControlPoint@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82b8cd00
template void TArray<TControlPoint*>::Add(TArray<TControlPoint*> const&);
INSTANCE_IMPLEMENT(IPointSpline, IPoint) // FUNCTION: SHH 0x10ea8380 // FUNCTION: SHH 0x10ea8390 // FUNCTION: SHH 0x10ea83a0 // FUNCTION: SHH 0x10ea83b0 // FUNCTION: SHH 0x10ea83c0
IPointSpline::IPointSpline() // FUNCTION: SHH 0x10ea8400
	: m_bLinear(false), unk231(false), m_deviationUp(0.0f), m_deviationDown(0.0f),
	  m_deviationRight(0.0f), m_deviationLeft(0.0f), m_pNextPoint(0)
{
	m_bNextPointIsNewSpline = false;
	m_bForceDraw = false;
	m_renderIncrement = 0.25f;
	managerFlags |= 0x80000;
}
void IPointSpline::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10ea84d0
{
	IPoint::SlayEd_QueryDrawInfo(dList);
	unk231 = false;
	dList.Add(new TInstRenderDataDirection(3, TMatrix4(true)));
	if (m_pNextPoint.GetPtr())
	{
		dList.Add(new TInstRenderDataLink(this, m_pNextPoint, TRGB(0.0f, 0.2f, 0.0f), true, 1.0f, false));
	}
	if (m_bForceDraw)
	{
		SlayEd_DrawSpline(dList);
	}
}

const char* IPointSpline::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10ea87b0
{
	return "pointspline";
}

void IPointSpline::SlayEd_DrawSpline(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10ea87c0
{
	if (!m_pNextPoint)
		return;
	bool First = true;
	TArray<TStrippedIPointSpline> dControlPoints;
	TArray<IObject*> dVisited;
	TStrippedIPointSpline startPoint;
	TMatrix4 matWorld = Mtx_GetWorld();
	startPoint.m_position = matWorld.rl + (matWorld.rl - m_pNextPoint->Mtx_GetPosition());
	startPoint.m_up = matWorld.ry;
	startPoint.m_deviationRight = m_deviationRight;
	startPoint.m_deviationLeft = m_deviationLeft;
	startPoint.m_deviationUp = m_deviationUp;
	startPoint.m_deviationDown = m_deviationDown;
	startPoint.m_bLinear = m_bLinear;
	dControlPoints.Add(startPoint);
	startPoint.m_position = Mtx_GetPosition();
	dControlPoints.Add(startPoint);
	dVisited.Add(this);
	IPointSpline* pPoint = m_pNextPoint;
	while (pPoint && pPoint->m_pNextPoint)
	{
		if (dVisited.Contains(pPoint))
			break;
		if (pPoint->m_bNextPointIsNewSpline)
		{
			pPoint->m_pNextPoint->SlayEd_DrawSpline(dList);
			pPoint->m_pNextPoint->m_bForceDraw = false;
			break;
		}
		else
		{
			dVisited.Add(pPoint);
			TStrippedIPointSpline controlPoint;
			controlPoint.m_position = pPoint->Mtx_GetPosition();
			controlPoint.m_up = pPoint->Mtx_GetWorld().ry;
			controlPoint.m_bLinear = pPoint->m_bLinear;
			controlPoint.m_deviationRight = pPoint->m_deviationRight;
			controlPoint.m_deviationLeft = pPoint->m_deviationLeft;
			controlPoint.m_deviationUp = pPoint->m_deviationUp;
			controlPoint.m_deviationDown = pPoint->m_deviationDown;
			dControlPoints.Add(controlPoint);
			pPoint = pPoint->m_pNextPoint;
		}
	}
	TStrippedIPointSpline lastPoint;
	lastPoint.m_position = pPoint->Mtx_GetPosition();
	lastPoint.m_up = pPoint->Mtx_GetWorld().ry;
	lastPoint.m_bLinear = pPoint->m_bLinear;
	lastPoint.m_deviationRight = pPoint->m_deviationRight;
	lastPoint.m_deviationLeft = pPoint->m_deviationLeft;
	lastPoint.m_deviationDown = pPoint->m_deviationDown;
	lastPoint.m_deviationUp = pPoint->m_deviationUp;
	dControlPoints.Add(lastPoint);
	int num = dControlPoints.Length();
	TStrippedIPointSpline endPoint;
	endPoint.m_position = dControlPoints[num - 1].m_position + (dControlPoints[num - 1].m_position - dControlPoints[num - 2].m_position);
	endPoint.m_up = dControlPoints[num - 1].m_up;
	endPoint.m_bLinear = false;
	endPoint.m_deviationRight = dControlPoints[num - 1].m_deviationRight;
	endPoint.m_deviationLeft = dControlPoints[num - 1].m_deviationLeft;
	endPoint.m_deviationDown = dControlPoints[num - 1].m_deviationDown;
	endPoint.m_deviationUp = dControlPoints[num - 1].m_deviationUp;
	dControlPoints.Add(endPoint);

	num = dControlPoints.Length() - 3;
	float increment = m_renderIncrement;
	TRGBA SplineColor(1.0f, 1.0f, 0.0f, 1.0f);
	TRGBA VolumeColor(1.0f, 0.0f, 1.0f, 0.0f);
	TRGBA UpColor(1.0f, 1.0f, 0.0f, 1.0f);
	TVector lastSplinePos, lastUpperRightPos, lastUpperLeftPos, lastLowerRightPos, lastLowerLeftPos;
	float velocity;
	float t = 0.0f;
	while (t <= num)
	{
		if (t == num)
			t -= 0.01f;
		unsigned int seg = (unsigned int)t;
		float segtime = t - seg;
		TMatrix4 mat;
		if (dControlPoints[seg + 1].m_bLinear)
		{
			mat.Set(
				SplineCRMatrix3(segtime,
					dControlPoints[seg].m_position, dControlPoints[seg + 1].m_position,
					dControlPoints[seg + 2].m_position, dControlPoints[seg + 3].m_position,
					velocity, g_vY),
				dControlPoints[seg + 1].m_position + (dControlPoints[seg + 2].m_position - dControlPoints[seg + 1].m_position) * segtime);
		}
		else
		{
			mat = SplineCRMatrix4(segtime,
				dControlPoints[seg].m_position, dControlPoints[seg + 1].m_position,
				dControlPoints[seg + 2].m_position, dControlPoints[seg + 3].m_position,
				dControlPoints[seg].m_up, dControlPoints[seg + 1].m_up,
				dControlPoints[seg + 2].m_up, dControlPoints[seg + 3].m_up,
				velocity);
		}
		float DeviationUp = SplineCRInterp(segtime, dControlPoints[seg].m_deviationUp, dControlPoints[seg + 1].m_deviationUp,
			dControlPoints[seg + 2].m_deviationUp, dControlPoints[seg + 3].m_deviationUp);
		float DeviationRight = SplineCRInterp(segtime, dControlPoints[seg].m_deviationRight, dControlPoints[seg + 1].m_deviationRight,
			dControlPoints[seg + 2].m_deviationRight, dControlPoints[seg + 3].m_deviationRight);
		float DeviationLeft = SplineCRInterp(segtime, dControlPoints[seg].m_deviationLeft, dControlPoints[seg + 1].m_deviationLeft,
			dControlPoints[seg + 2].m_deviationLeft, dControlPoints[seg + 3].m_deviationLeft);
		float DeviationDown = SplineCRInterp(segtime, dControlPoints[seg].m_deviationDown, dControlPoints[seg + 1].m_deviationDown,
			dControlPoints[seg + 2].m_deviationDown, dControlPoints[seg + 3].m_deviationDown);

		TVector NewUpperRightPos = mat.rl + mat.rx * DeviationRight + mat.ry * DeviationUp;
		TVector NewUpperLeftPos = mat.rl - mat.rx * DeviationLeft + mat.ry * DeviationUp;
		TVector NewLowerRightPos = mat.rl + mat.rx * DeviationRight - mat.ry * DeviationDown;
		TVector NewLowerLeftPos = mat.rl - mat.rx * DeviationLeft - mat.ry * DeviationDown;
		if (First != false)
		{
			First = false;
			dList.Add(new TInstRenderDataLink(mat.rl, mat.rl + mat.ry * 10.0, UpColor, false, 1.0f, false));
			dList.Add(new TInstRenderDataLink(NewUpperRightPos, NewUpperLeftPos, VolumeColor, false, 1.0f, false));
			dList.Add(new TInstRenderDataLink(NewUpperLeftPos, NewLowerLeftPos, VolumeColor, false, 1.0f, false));
			dList.Add(new TInstRenderDataLink(NewLowerLeftPos, NewLowerRightPos, VolumeColor, false, 1.0f, false));
			dList.Add(new TInstRenderDataLink(NewLowerRightPos, NewUpperRightPos, VolumeColor, false, 1.0f, false));
		}
		else
		{
			dList.Add(new TInstRenderDataLink(mat.rl, mat.rl + mat.ry * 10.0, UpColor, false, 1.0f, false));
			dList.Add(new TInstRenderDataLink(lastUpperRightPos, NewUpperRightPos, VolumeColor, false, 1.0f, false));
			dList.Add(new TInstRenderDataLink(lastUpperLeftPos, NewUpperLeftPos, VolumeColor, false, 1.0f, false));
			dList.Add(new TInstRenderDataLink(lastLowerRightPos, NewLowerRightPos, VolumeColor, false, 1.0f, false));
			dList.Add(new TInstRenderDataLink(lastLowerLeftPos, NewLowerLeftPos, VolumeColor, false, 1.0f, false));
			dList.Add(new TInstRenderDataLink(NewUpperRightPos, NewUpperLeftPos, VolumeColor, false, 1.0f, false));
			dList.Add(new TInstRenderDataLink(NewUpperLeftPos, NewLowerLeftPos, VolumeColor, false, 1.0f, false));
			dList.Add(new TInstRenderDataLink(NewLowerLeftPos, NewLowerRightPos, VolumeColor, false, 1.0f, false));
			dList.Add(new TInstRenderDataLink(NewLowerRightPos, NewUpperRightPos, VolumeColor, false, 1.0f, false));
			dList.Add(new TInstRenderDataLink(lastSplinePos, mat.rl, SplineColor, false, 1.0f, false));
			SplineColor.g += increment;
			if (SplineColor.g > 1.0)
				SplineColor.g = 0.0f;
		}
		lastSplinePos = mat.rl;
		lastUpperRightPos = NewUpperRightPos;
		lastUpperLeftPos = NewUpperLeftPos;
		lastLowerRightPos = NewLowerRightPos;
		lastLowerLeftPos = NewLowerLeftPos;
		t += increment;
	}
}

void IPointSpline::Prop_Serialize() // FUNCTION: SHH 0x10eab620
{
	IPoint::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("NextPoint", m_pNextPoint, 0)->SetHelpText("This is the next control point for the spline. A spline must have at least 4 points.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("NextPointIsNewSpline", m_bNextPointIsNewSpline, 0)->SetHelpText("This mean the next point is a new spline.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Treat Segment As Line", m_bLinear, 0)->SetHelpText("This is an optimzation that should speed up segments in a spline that should treated as a line. It should be significantly faster for straight line segments.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("DeviationUp", m_deviationUp, 0, 0.0f, 1e38f)->SetHelpText("Maximum deviation in Up from the spline")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("DeviationDown", m_deviationDown, 0, 0.0f, 1e38f)->SetHelpText("Maximum deviation in Down from the spline")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("DeviationRight", m_deviationRight, 0, 0.0f, 1e38f)->SetHelpText("Maximum deviation in Up from the spline")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("DeviationLeft", m_deviationLeft, 0, 0.0f, 1e38f)->SetHelpText("Maximum deviation in Down from the spline")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("RenderIncrement", m_renderIncrement, 0, 0.0f, 1e38f)->SetHelpText("How detailed the render of the spline is in SlayEd. Note: best result are incrment values that is evenly divides 1.0. like .01, .1, .25, .5, etc..")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("ForceDraw", m_bForceDraw, 0x100)->SetHelpText("Forces this spline to be drawn form this point forward.")->nSlayEdPropType = 2;
}

bool IPointSpline::Init() // FUNCTION: SHH 0x10eab880
{
	Parent::Init();
	if (!ISplineManager::s_pSplineManager)
		TGO::Object_Spawn(ISplineManager::GetClassScriptDef(), 0, m4Identity);
	ISplineManager::GetSplineManager()->SlayEd_BorrowData(this);
	return false;
}

int IPointSpline::SlayEd_Tick(float elapsed) // FUNCTION: SHH 0x10eab8e0
{
	if (Mtx_GetWorld() != unk240)
	{
		unk231 = true;
		unk240 = Mtx_GetWorld();
	}
	enum { SLAYED_UPDATE_DRAW_INFO = 2 };
	bool bMoved = unk231;
	if (m_bForceDraw && !unk231)
	{
		IPointSpline* pPoint = m_pNextPoint;
		while (pPoint)
		{
			if (pPoint->unk231)
				bMoved = true;
			pPoint->unk231 = false;
			pPoint = pPoint->m_pNextPoint;
		}
	}

	if (bMoved)
		return IInstance::SlayEd_Tick(elapsed) | SLAYED_UPDATE_DRAW_INFO;
	return IInstance::SlayEd_Tick(elapsed);
}

ISplineManager* ISplineManager::s_pSplineManager = 0;

INSTANCE_IMPLEMENT(ISplineManager, IObject) // FUNCTION: SHH 0x10eab9e0 // FUNCTION: SHH 0x10eab9f0 // FUNCTION: SHH 0x10eaba00 // FUNCTION: SHH 0x10eaba10 // FUNCTION: SHH 0x10eaba20 // FUNCTION: SHH360 0x82b80670 // FUNCTION: SHH360 0x82b80680 // FUNCTION: SHH360 0x82b80690 // FUNCTION: SHH360 0x82b80698 // FUNCTION: SHH360 0x82b806a8

ISplineManager::ISplineManager() // FUNCTION: SHH 0x10eaba60 // FUNCTION: SHH360 0x82b88358
{
	m_nextID = 0;
	managerFlags |= 0x2000000;
	managerFlags |= 8;
	m_timerGroup = 9;
}

ISplineManager::~ISplineManager() // FUNCTION: SHH 0x10eabb10 // FUNCTION: SHH360 0x82b89be8
{
	for (unsigned int i = 0, nSplines = m_dpSplines.Length(); i < nSplines; ++i)
	{
		delete m_dpSplines.At(i);
		m_dpSplines.At(i) = 0;
	}
	if (s_pSplineManager == this)
		s_pSplineManager = 0;
}

// Padding lines so ISplineManager::Prop_Serialize sits on its PDB line (387 = 0x183) for __LINE__.

bool ISplineManager::SlayEd_BorrowData(IObject* pObj) // FUNCTION: SHH 0x10eabc30
{
	s_pSplineManager = this;
	if (pObj->IsTypeOf(IPointSpline::GetRTTI()))
	{
		IPointSpline* pPointSpline = (IPointSpline*)pObj;
		TStrippedIPointSpline& stripped = m_dSlayEdControlPoints.AddAndGet(TStrippedIPointSpline());
		stripped.m_id = pPointSpline->GetID();
		if (pPointSpline->m_pNextPoint.GetPtr())
			stripped.m_nextPointID = pPointSpline->m_pNextPoint->GetID();
		else
			stripped.m_nextPointID = -2;
		stripped.m_bNextPointIsNewSpline = pPointSpline->m_bNextPointIsNewSpline;
		stripped.m_position = pPointSpline->Mtx_GetPosition();
		stripped.m_up = pPointSpline->Mtx_GetWorld().ry;
		stripped.m_bLinear = pPointSpline->m_bLinear;
		stripped.m_deviationUp = pPointSpline->m_deviationUp;
		stripped.m_deviationDown = pPointSpline->m_deviationDown;
		stripped.m_deviationLeft = pPointSpline->m_deviationLeft;
		stripped.m_deviationRight = pPointSpline->m_deviationRight;
		stripped.m_pNext = 0;
		return true;
	}
	return false;
}

void ISplineManager::Prop_Serialize() // FUNCTION: SHH 0x10eabe10 // FUNCTION: SHH360 0x82b8f6d8
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddGrpList_("MGR_StrippedIPointSplines", m_dSlayEdControlPoints, 1000, 6, __FILE__, __LINE__);
}

void ISplineManager::Event_Delete() // FUNCTION: SHH 0x10eac6e0 // FUNCTION: SHH360 0x82b88d80
{
	for (unsigned int i = 0, nSplines = m_dpSplines.Length(); i < nSplines; ++i)
	{
		delete m_dpSplines.At(i);
		m_dpSplines.At(i) = 0;
	}
}

void ISplineManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10eac790 // FUNCTION: SHH360 0x82b88520
{
	if (TGSilentHillInterface::GetInterface()->GetOptions().m_DrawSpline)
	{
		for (unsigned int i = 0, len = m_dpSplines.Length(); i < len; ++i)
		{
			if (m_dpSplines[i]->m_bRenderSpline)
				m_dpSplines[i]->RenderSpline(TGSilentHillInterface::GetInterface()->GetOptions().m_SplineIncrement, false);
			if (m_dpSplines[i]->m_bRenderVolume)
				m_dpSplines[i]->RenderVolume(TGSilentHillInterface::GetInterface()->GetOptions().m_SplineIncrement, false);
		}
	}
}

TSplineCR* ISplineManager::GetSpline(int objectID) // FUNCTION: SHH 0x10eac950 // FUNCTION: SHH360 0x82b847b0
{
	unsigned int i = 0;
	for (unsigned int length = m_dpSplines.Length(); i < length; ++i)
	{
		if (m_dpSplines[i]->m_id == objectID)
			return m_dpSplines[i];
	}
	return 0;
}
int ISplineManager::AddSpline(TSplineCR* pSpline) // FUNCTION: SHH 0x10eac9d0 // FUNCTION: SHH360 0x82b89dd8
{
	if (!pSpline)
		return -1;
	if (m_dpSplines.Contains(pSpline))
		return pSpline->m_id;
	pSpline->m_id = m_nextID++;
	m_dpSplines.Add(pSpline);
	return pSpline->m_id;
}

TSplineCR* ISplineManager::CreateSpline(TArray<TVector>& dControlPoints, const TVector& up, bool bLinear, float DeviationRight, float DeviationLeft, float DeviationUp, float DeviationDown) // FUNCTION: SHH 0x10eaca50 // FUNCTION: SHH360 0x82b8dc50
{
	if (dControlPoints.Length() < 2)
		return 0;
	TSplineCR* pSpline = new TSplineCR(dControlPoints, up, bLinear, DeviationRight, DeviationLeft, DeviationUp, DeviationDown);
	if (pSpline)
	{
		AddSpline(pSpline);
		pSpline->Init();
		pSpline->ComputeArcLengths();
		pSpline->m_numCombinedSegments = pSpline->NumCombinedSegments(); // NOTE: The original writes back the cached segment count.
	}
	else
	{
		return 0;
	}
	return pSpline;
}
TSplineCR* ISplineManager::CreateSpline(TArray<TVector>& dControlPoints, TArray<TVector>& dControlUp, bool bLinear, float DeviationRight, float DeviationLeft, float DeviationUp, float DeviationDown) // FUNCTION: SHH 0x10eacb50 // FUNCTION: SHH360 0x82b8dd20
{
	if (dControlPoints.Length() < 2)
		return 0;
	TSplineCR* pSpline = new TSplineCR(dControlPoints, dControlUp, bLinear, DeviationRight, DeviationLeft, DeviationUp, DeviationDown);
	if (pSpline)
	{
		AddSpline(pSpline);
		pSpline->Init();
		pSpline->ComputeArcLengths();
	}
	else
	{
		return 0;
	}
	return pSpline;
}

TSplineCR* ISplineManager::CreateSpline(TArray<TVector>& dControlPoints, TArray<TVector>& dControlUp, TArray<bool>& dbLinear, TArray<float>& dDeviationRight, TArray<float>& dDeviationLeft, TArray<float>& dDeviationUp, TArray<float>& dDeviationDown) // FUNCTION: SHH 0x10eacc40 // FUNCTION: SHH360 0x82b8ddf0
{
	if (dControlPoints.Length() < 2)
		return 0;
	TSplineCR* pSpline = new TSplineCR(dControlPoints, dControlUp, dbLinear, dDeviationRight, dDeviationLeft, dDeviationUp, dDeviationDown);
	if (pSpline)
	{
		AddSpline(pSpline);
		pSpline->Init();
		pSpline->ComputeArcLengths();
	}
	else
	{
		return 0;
	}
	return pSpline;
}

TSplineCR* ISplineManager::CreateRandomSpline(int id) // FUNCTION: SHH 0x10eacd20 // FUNCTION: SHH360 0x82b8f608
{
	if (id < 0)
		return 0;
	TSplineCR* pSpline = GetSpline(id);
	if (!pSpline)
		return 0;
	return CreateRandomSpline(pSpline);
}

TSplineCR* ISplineManager::CreateRandomSpline(TSplineCR* pSpline) // FUNCTION: SHH 0x10eacd60 // FUNCTION: SHH360 0x82b8eb70
{
	if (!pSpline)
		return 0;
	TSplineCR* pNewSpline = pSpline->GenerateRandomSpline();
	// Original quirk (R36): calls AddSpline, Init and ComputeArcLengths on pSpline instead of pNewSpline
	AddSpline(pSpline);
	pSpline->Init();
	pSpline->ComputeArcLengths();
	return pNewSpline;
}

void ISplineManager::ReleaseSpline(int id) // FUNCTION: SHH 0x10eacdb0 // FUNCTION: SHH360 0x82b89e98
{
	if (id < 0)
		return;
	TSplineCR* pSpline = GetSpline(id);
	if (!pSpline)
		return;
	ReleaseSpline(pSpline);
}

void ISplineManager::ReleaseSpline(TSplineCR* pSpline) // FUNCTION: SHH 0x10eacdf0 // FUNCTION: SHH360 0x82b88e98
{
	if (!pSpline)
		return;
	for (int i = m_dpSplines.Length() - 1; i > -1; --i)
	{
		if (m_dpSplines[i] == pSpline)
			m_dpSplines.Remove(i);
	}
	delete pSpline;
}

TStrippedIPointSpline::TStrippedIPointSpline() // FUNCTION: SHH 0x10eaceb0 // FUNCTION: SHH360 0x82b81b28
{
	m_id = -1;
	m_position.Zero();
	m_up.Set(0.0f, 1.0f, 0.0f);
	m_deviationRight = 0.0f;
	m_deviationLeft = 0.0f;
	m_deviationUp = 0.0f;
	m_deviationDown = 0.0f;
	m_bLinear = false;
	m_nextPointID = -2;
	m_pNext = 0;
	m_bNextPointIsNewSpline = false;
}

void TStrippedIPointSpline::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10eacfa0 // FUNCTION: SHH360 0x82b806d8
{
	pScriptDef->Prop_AddInt("MGR_THE_ID", m_id, 6, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddInt("MGR_NEXTPOINT_ID", m_nextPointID, 6, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddFlt("MGR_POSITION_X", m_position.x, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_POSITION_Y", m_position.y, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_POSITION_Z", m_position.z, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_UP_X", m_up.x, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_UP_Y", m_up.y, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_UP_Z", m_up.z, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_DEV_RIGHT", m_deviationRight, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_DEV_LEFT", m_deviationLeft, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_DEV_UP", m_deviationUp, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_DEV_DOWN", m_deviationDown, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddBool("MGR_LINEAR", m_bLinear, 6);
	pScriptDef->Prop_AddBool("MGR_NEXTPOINTISNEWSPLINE", m_bNextPointIsNewSpline, 6);
}
TControlPoint::TControlPoint() // FUNCTION: SHH 0x10ead200 // FUNCTION: SHH360 0x82b81b88
{
	m_position.Zero();
	m_up.Zero();
	m_bLinear = false;
	m_deviationLeft = 0.0f;
	m_deviationRight = 0.0f;
	m_deviationUp = 0.0f;
	m_deviationDown = 0.0f;
	m_distanceToNextPoint = 0.0f;
	m_firstEighthDistance = 0.0f;
	m_secondEighthDistance = 0.0f;
	m_thirdEighthDistance = 0.0f;
	m_fourthEighthDistance = 0.0f;
	m_fifthEighthDistance = 0.0f;
	m_sixthEighthDistance = 0.0f;
	m_seventhEighthDistance = 0.0f;
	m_eighthEighthDistance = 0.0f;
}
TControlPoint::TControlPoint(const TVector& position, const TVector& up, bool bLinear, float DeviationUp, float DeviationDown, float DeviationRight, float DeviationLeft) // FUNCTION: SHH 0x10ead350 // FUNCTION: SHH360 0x82b80990
{
	m_distanceToNextPoint = 0.0f;
	m_firstEighthDistance = 0.0f;
	m_secondEighthDistance = 0.0f;
	m_thirdEighthDistance = 0.0f;
	m_fourthEighthDistance = 0.0f;
	m_fifthEighthDistance = 0.0f;
	m_sixthEighthDistance = 0.0f;
	m_seventhEighthDistance = 0.0f;
	m_eighthEighthDistance = 0.0f;
	m_position = position;
	m_up = up;
	m_bLinear = bLinear;
	m_deviationUp = DeviationUp;
	m_deviationDown = DeviationDown;
	m_deviationRight = DeviationRight;
	m_deviationLeft = DeviationLeft;
}
static inline int MinInt(int a, int b) { return a <= b ? a : b; }
TSplineCR::TSplineCR() : m_id(-1) // FUNCTION: SHH 0x10ead470 // FUNCTION: SHH360 0x82b88708
{
	m_bInited = false;
	m_bArcLengthsCalculated = false;
	m_totalLength = 0.0f;
	m_bRenderSpline = false;
	m_bRenderVolume = false;
	m_nextSplineID = -2;
	m_pNextSpline = 0;
	m_numCombinedSegments = 0;
}
TSplineCR::TSplineCR(TArray<TVector>& dPosition, const TVector& Up, bool bLinear, float DeviationUp, float DeviationDown, float DeviationRight, float DeviationLeft) : m_id(-1) // FUNCTION: SHH 0x10ead4e0 // FUNCTION: SHH360 0x82b89ee0
{
	m_bInited = false;
	m_bArcLengthsCalculated = false;
	m_totalLength = 0.0f;
	m_bRenderSpline = false;
	m_bRenderVolume = false;
	m_nextSplineID = -2;
	m_pNextSpline = 0;
	m_numCombinedSegments = 0;
	for (unsigned int i = 0, len = dPosition.Length(); i < len; ++i)
	{
		m_dpControlPoints.Add(new TControlPoint(dPosition[i], Up, bLinear, DeviationUp, DeviationDown, DeviationRight, DeviationLeft));
	}
}

TSplineCR::TSplineCR(TArray<TVector>& dPosition, TArray<TVector>& dUp, bool bLinear, float DeviationUp, float DeviationDown, float DeviationRight, float DeviationLeft) : m_id(-1) // FUNCTION: SHH 0x10ead640 // FUNCTION: SHH360 0x82b8a0c0
{
	m_bInited = false;
	m_bArcLengthsCalculated = false;
	m_totalLength = 0.0f;
	m_bRenderSpline = false;
	m_bRenderVolume = false;
	m_nextSplineID = -2;
	m_pNextSpline = 0;
	m_numCombinedSegments = 0;
	for (unsigned int i = 0, len = MinInt(dPosition.Length(), dUp.Length()); i < len; ++i)
	{
		m_dpControlPoints.Add(new TControlPoint(dPosition[i], dUp[i], bLinear, DeviationUp, DeviationDown, DeviationRight, DeviationLeft));
	}
}

TSplineCR::TSplineCR(TArray<TVector>& dPosition, TArray<TVector>& dUp, TArray<bool>& dbLinear, TArray<float>& dDeviationUp, TArray<float>& dDeviationDown, TArray<float>& dDeviationRight, TArray<float>& dDeviationLeft) : m_id(-1) // FUNCTION: SHH 0x10ead7d0 // FUNCTION: SHH360 0x82b8a308
{
	m_bInited = false;
	m_bArcLengthsCalculated = false;
	m_totalLength = 0.0f;
	m_bRenderSpline = false;
	m_bRenderVolume = false;
	m_nextSplineID = -2;
	m_pNextSpline = 0;
	m_numCombinedSegments = 0;
	for (unsigned int i = 0, len = MinInt(dPosition.Length(), dUp.Length()); i < len; ++i)
	{
		m_dpControlPoints.Add(new TControlPoint(dPosition[i], dUp[i], dbLinear[i], dDeviationUp[i], dDeviationDown[i], dDeviationRight[i], dDeviationLeft[i]));
	}
}

void TSplineCR::GetNearestPointByTime(float time, TSplineCRQueryParams& outputParams, bool ignoreDerivatives) // FUNCTION: SHH 0x10eaee30 // FUNCTION: SHH360 0x82b8dea8
{
	outputParams.m_nearestSplinePoint = InterpVector(time);
	outputParams.m_nearestSplinePointTime = time;
	if (!ignoreDerivatives)
	{
		outputParams.m_velocity = FirstDerivative(time);
		outputParams.m_acceleration = SecondDerivative(time);
	}
}

TControlPoint* TSplineCR::GetControlPoint(unsigned int index) // FUNCTION: SHH 0x10eaeef0 // FUNCTION: SHH360 0x82b85940
{
	// guess: the original returns a point only past the end of the array (the compare is unsigned, index > count)
	if (index > m_dpControlPoints.Length())
	{
		return m_dpControlPoints.At(index);
	}
	return 0;
}

TControlPoint* TSplineCR::GetFirstTruControlPoint() // FUNCTION: SHH 0x10eaef30 // FUNCTION: SHH360 0x82b85988
{
	return GetControlPoint(1);
}

TControlPoint* TSplineCR::GetLastTruControlPoint() // FUNCTION: SHH 0x10eaef50 // FUNCTION: SHH360 0x82b859d8
{
	if (m_pNextSpline)
	{
		return m_pNextSpline->GetLastTruControlPoint();
	}
	int nCount = m_dpControlPoints.Length();
	return GetControlPoint(nCount - 2);
}

#ifdef _XBOX
static const float SPLINE_TIME_EPSILON = 0.001f;
#else
static const double SPLINE_TIME_EPSILON = 0.001f;
#endif
float TSplineCR::GetSplineTime() // FUNCTION: SHH 0x10eaef90 // FUNCTION: SHH360 0x82b81be8
{
#ifdef _XBOX
	float fTime = m_dpControlPoints.Length() - 2.00001f;
	fTime = fTime < 0.0f ? 0.0f : fTime;
#else
	float fTime = (float)m_dpControlPoints.Length() - (double)2.00001f;
	fTime = (0.0 > fTime) ? 0.0f : fTime;
#endif
	if (m_pNextSpline)
	{
		fTime = m_pNextSpline->GetSplineTime() + fTime;
	}
	return fTime;
}

bool TSplineCR::PrependControlPoint(TControlPoint* pControlPoint) // FUNCTION: SHH 0x10eaf150 // FUNCTION: SHH360 0x82b8ad38
{
	if (!pControlPoint)
		return false;
	if (!m_bInited || !IsSplineValid())
		return false;
#ifdef _XBOX
	delete m_dpControlPoints[0];
	m_dpControlPoints[0] = pControlPoint;
#else
	delete m_dpControlPoints.At(0);
	m_dpControlPoints.At(0) = pControlPoint;
#endif
	m_dpControlPoints.Insert(m_dpControlPoints.Begin(), new TControlPoint(
		pControlPoint->m_position + (pControlPoint->m_position - m_dpControlPoints[1]->m_position),
		pControlPoint->m_up, pControlPoint->m_bLinear,
		pControlPoint->m_deviationUp, pControlPoint->m_deviationDown,
		pControlPoint->m_deviationRight, pControlPoint->m_deviationLeft));
	CalculateNumCombinedSegments();
	return true;
}

bool TSplineCR::AppendControlPoint(TVector& Position, const TVector& Up, bool bLinear, float DeviationUp, float DeviationDown, float DeviationRight, float DeviationLeft) // FUNCTION: SHH 0x10eaf3d0 // FUNCTION: SHH360 0x82b8afc8
{
	unsigned int nControlPoints = m_dpControlPoints.Length();
	// Original quirk: inverted IsSplineValid() check.
	if (!m_bInited || IsSplineValid())
		return false;
	delete m_dpControlPoints.At(nControlPoints - 1);
	m_dpControlPoints.At(nControlPoints - 1) = 0;
	TControlPoint* pControlPoint = new TControlPoint(Position, Up, bLinear, DeviationUp, DeviationDown, DeviationRight, DeviationLeft);
	m_dpControlPoints.At(nControlPoints - 1) = pControlPoint;
	pControlPoint = new TControlPoint(
		m_dpControlPoints[nControlPoints - 1]->m_position + (m_dpControlPoints[nControlPoints - 1]->m_position - m_dpControlPoints[nControlPoints - 2]->m_position),
		m_dpControlPoints[nControlPoints - 1]->m_up,
		m_dpControlPoints[nControlPoints - 1]->m_bLinear,
		m_dpControlPoints[nControlPoints - 1]->m_deviationUp,
		m_dpControlPoints[nControlPoints - 1]->m_deviationDown,
		m_dpControlPoints[nControlPoints - 1]->m_deviationRight,
		m_dpControlPoints[nControlPoints - 1]->m_deviationLeft);
	m_dpControlPoints.Add(pControlPoint);
	CalculateNumCombinedSegments();
	return true;
}

bool TSplineCR::AppendControlPoint(TControlPoint* pControlPoint) // FUNCTION: SHH 0x10eaf8a0 // FUNCTION: SHH360 0x82b8b308
{
	unsigned int nControlPoints = m_dpControlPoints.Length();
	if (!m_bInited || nControlPoints < 4)
		return false;
	delete m_dpControlPoints.At(nControlPoints - 1);
	m_dpControlPoints.At(nControlPoints - 1) = pControlPoint;
	m_dpControlPoints.Add(new TControlPoint(
		m_dpControlPoints[nControlPoints - 1]->m_position + (m_dpControlPoints[nControlPoints - 1]->m_position - m_dpControlPoints[nControlPoints - 2]->m_position),
		m_dpControlPoints[nControlPoints - 1]->m_up,
		m_dpControlPoints[nControlPoints - 1]->m_bLinear,
		m_dpControlPoints[nControlPoints - 1]->m_deviationUp,
		m_dpControlPoints[nControlPoints - 1]->m_deviationDown,
		m_dpControlPoints[nControlPoints - 1]->m_deviationRight,
		m_dpControlPoints[nControlPoints - 1]->m_deviationLeft));
	CalculateNumCombinedSegments();
	return true;
}

bool TSplineCR::InsertControlPoint(int segmentIndex, TVector& Position, const TVector& Up, bool bLinear, float DeviationUp, float DeviationDown, float DeviationRight, float DeviationLeft) // FUNCTION: SHH 0x10eafc90 // FUNCTION: SHH360 0x82b8e170
{
	unsigned int pointCount = m_dpControlPoints.Length();
	if (pointCount < 4)
	{
		return false;
	}
	// The original passes the left and right deviations in reverse order.
	TControlPoint* pControlPoint = new TControlPoint(Position, Up, bLinear, DeviationUp, DeviationDown, DeviationLeft, DeviationRight);
	if (!InsertControlPoint(segmentIndex, pControlPoint))
	{
		delete pControlPoint;
		return false;
	}
	CalculateNumCombinedSegments();
	return true;
}

bool TSplineCR::InsertControlPoint(int segmentIndex, TControlPoint* pControlPoint) // FUNCTION: SHH 0x10eafd90 // FUNCTION: SHH360 0x82b8b588
{
	if (!IsSplineValid())
	{
		return false;
	}
	if (segmentIndex < 0)
	{
		return PrependControlPoint(pControlPoint);
	}
	else if ((unsigned int)segmentIndex > (unsigned int)(m_dpControlPoints.Length() - 3) && m_pNextSpline)
	{
		return m_pNextSpline->InsertControlPoint(segmentIndex - (m_dpControlPoints.Length() - 3), pControlPoint);
	}
	else if ((unsigned int)segmentIndex > (unsigned int)(m_dpControlPoints.Length() - 3))
	{
		return AppendControlPoint(pControlPoint);
	}
	else
	{
		TControlPoint** ppControlPoint = m_dpControlPoints.Begin();
		for (unsigned int i = 0; i < (unsigned int)(segmentIndex + 1); ++i)
		{
			++ppControlPoint;
		}
		m_dpControlPoints.Insert(ppControlPoint, pControlPoint);
		CalculateNumCombinedSegments();
		return true;
	}
}

void TSplineCR::RemoveAll() // FUNCTION: SHH 0x10eafea0 // FUNCTION: SHH360 0x82b88f90
{
	for (unsigned int i = 0, nPoints = m_dpControlPoints.Length(); i < nPoints; ++i)
	{
		delete m_dpControlPoints.At(i);
	}
	m_dpControlPoints.Reset();
	if (m_pNextSpline)
	{
		ISplineManager::s_pSplineManager->ReleaseSpline(m_pNextSpline);
	}
	m_pNextSpline = 0;
	m_nextSplineID = -2;
	m_numCombinedSegments = 0;
}

TVector TSplineCR::InterpVector(float time) // FUNCTION: SHH 0x10eaff40 // FUNCTION: SHH360 0x82b8b6d0
{
	if (!m_bInited && !Init())
		return TVector::ZERO;

	if (time < 0.0)
		time = 0.0f;

	unsigned int numSegments = NumSegments();
	if (time >= numSegments)
	{
		if (m_pNextSpline)
			return m_pNextSpline->InterpVector(time - numSegments);

		time = numSegments - SPLINE_TIME_EPSILON;
	}

	return SplineCRInterp(time, m_dpControlPoints);
}

TMatrix3 TSplineCR::InterpMatrix3(float time, float& velocity) // FUNCTION: SHH 0x10eb00f0 // FUNCTION: SHH360 0x82b8b7f0
{
	if (!m_bInited && !Init())
		return TMatrix3::IDENTITY;

	if (time < 0.0)
		time = 0.0f;

	unsigned int numSegments = NumSegments();
	if (time >= numSegments)
	{
		if (m_pNextSpline)
			return m_pNextSpline->InterpMatrix3(time - numSegments, velocity);

		time = numSegments - SPLINE_TIME_EPSILON;
	}

	return SplineCRMatrix3(time, m_dpControlPoints, velocity);
}

TMatrix4 TSplineCR::InterpMatrix4(float time, float& velocity) // FUNCTION: SHH 0x10eb02d0 // FUNCTION: SHH360 0x82b8b950
{
	if (!m_bInited && !Init())
		return TMatrix4::IDENTITY;

	if (time < 0.0)
		time = 0.0f;

	unsigned int numSegments = NumSegments();
	if (time >= numSegments)
	{
		if (m_pNextSpline)
			return m_pNextSpline->InterpMatrix4(time - numSegments, velocity);

		time = numSegments - SPLINE_TIME_EPSILON;
	}

	return SplineCRMatrix4(time, m_dpControlPoints, velocity);
}

TVector TSplineCR::FirstDerivative(float time) // FUNCTION: SHH 0x10eb0470 // FUNCTION: SHH360 0x82b8bac0
{
	if (!m_bInited && !Init())
		return TVector::ZERO;

	if (time < 0.0)
		time = 0.0f;

	unsigned int numSegments = NumSegments();
	if (time >= numSegments)
	{
		if (m_pNextSpline)
			return m_pNextSpline->FirstDerivative(time - numSegments);

		time = numSegments - SPLINE_TIME_EPSILON;
	}

	return SplineCRFirstDerivative(time, m_dpControlPoints);
}

TVector TSplineCR::SecondDerivative(float time) // FUNCTION: SHH 0x10eb0620 // FUNCTION: SHH360 0x82b8bbe0
{
	if (!m_bInited && !Init())
		return TVector::ZERO;

	if (time < 0.0)
		time = 0.0f;

	unsigned int numSegments = NumSegments();
	if (time >= numSegments)
	{
		if (m_pNextSpline)
			return m_pNextSpline->SecondDerivative(time - numSegments);

		time = numSegments - SPLINE_TIME_EPSILON;
	}

	return SplineCRSecondDerivative(time, m_dpControlPoints);
}


void TSplineCR::GetNearestPointOnSpline(TVector& inputLocation, TSplineCRQueryParams& outputParams) // FUNCTION: SHH 0x10eae9a0 // FUNCTION: SHH360 0x82b8ebd0
{
	float bestControlPointDistSq = 1e38f;
	int bestControlPointIdx = 0;
	TControlPoint* bestControlPoint = 0;
	int firstControlPt = 1;
	int lastControlPt = m_dpControlPoints.Length() - 2;
	for (int ii = firstControlPt; ii <= lastControlPt; ++ii)
	{
		TControlPoint* currentControlPoint = m_dpControlPoints.At(ii);
		ASSERT(currentControlPoint);
		float currentControlPointDistSq = (inputLocation - currentControlPoint->m_position).LengthSquared();
		if (currentControlPointDistSq < bestControlPointDistSq)
		{
			bestControlPointDistSq = currentControlPointDistSq;
			bestControlPointIdx = ii;
			bestControlPoint = currentControlPoint;
		}
	}

	float intervalExtent_i;
	float intervalExtent_mid;
	float intervalExtent_j;
	if (bestControlPointIdx == firstControlPt)
	{
		intervalExtent_i = 1.0f;
		intervalExtent_mid = 1.5f;
		intervalExtent_j = 2.0f;
	}
	else if (bestControlPointIdx == lastControlPt)
	{
		intervalExtent_i = (float)bestControlPointIdx - 1.0f;
		intervalExtent_mid = (float)bestControlPointIdx - 0.5f;
		intervalExtent_j = (float)bestControlPointIdx;
	}
	else
	{
		intervalExtent_i = (float)bestControlPointIdx - 0.5f;
		intervalExtent_mid = (float)bestControlPointIdx;
		intervalExtent_j = (float)bestControlPointIdx + 0.5f;
	}

	TVector interval_i;
	TVector interval_j;
	for (int ii = 0; ii < 30; ++ii)
	{
		interval_i = InterpVector(intervalExtent_i);
		float distanceSq_i = (inputLocation - interval_i).LengthSquared();
		interval_j = InterpVector(intervalExtent_j);
		float distanceSq_j = (inputLocation - interval_j).LengthSquared();
		if (distanceSq_i < distanceSq_j)
		{
			intervalExtent_j = intervalExtent_mid;
		}
		else
		{
			intervalExtent_i = intervalExtent_mid;
		}
		intervalExtent_mid = (intervalExtent_i + intervalExtent_j) * 0.5f;
	}

	TSplineCRQueryParams iterativeParams;
	GetNearestPointByTime(intervalExtent_mid, iterativeParams, false);
	outputParams.m_distanceToSpline = (inputLocation - iterativeParams.m_nearestSplinePoint).Length();
	outputParams.m_nearestKeyframeIdx = bestControlPointIdx;
	outputParams.m_nearestSplinePointTime = intervalExtent_mid;
	outputParams.m_nearestSplinePoint = iterativeParams.m_nearestSplinePoint;
	outputParams.m_velocity = iterativeParams.m_velocity;
	outputParams.m_acceleration = iterativeParams.m_acceleration;
}

bool TSplineCR::Init() // FUNCTION: SHH 0x10ead9b0 // FUNCTION: SHH360 0x82b8a720
{
	if (m_bInited)
		return true;

	if (m_dpControlPoints.Length() < 2)
		return false;

	m_bInited = true;

	TControlPoint* pControlPoint = new TControlPoint(
		m_dpControlPoints[0]->m_position + (m_dpControlPoints[0]->m_position - m_dpControlPoints[1]->m_position),
		m_dpControlPoints[0]->m_up,
		m_dpControlPoints[0]->m_bLinear,
		m_dpControlPoints[0]->m_deviationUp,
		m_dpControlPoints[0]->m_deviationDown,
		m_dpControlPoints[0]->m_deviationRight,
		m_dpControlPoints[0]->m_deviationLeft);
	m_dpControlPoints.Insert(m_dpControlPoints.Begin(), pControlPoint);

	unsigned int num = m_dpControlPoints.Length();
	pControlPoint = new TControlPoint(
		m_dpControlPoints[num - 1]->m_position + (m_dpControlPoints[num - 1]->m_position - m_dpControlPoints[num - 2]->m_position),
		m_dpControlPoints[num - 1]->m_up,
		m_dpControlPoints[num - 1]->m_bLinear,
		m_dpControlPoints[num - 1]->m_deviationUp,
		m_dpControlPoints[num - 1]->m_deviationDown,
		m_dpControlPoints[num - 1]->m_deviationRight,
		m_dpControlPoints[num - 1]->m_deviationLeft);
	m_dpControlPoints.Add(pControlPoint);

	if (m_pNextSpline && !m_pNextSpline->Init())
	{
		ClearAndDelete(m_dpControlPoints);
		return false;
	}

	CalculateNumCombinedSegments();
	return true;
}

void TSplineCR::ComputeArcLengths() // FUNCTION: SHH 0x10eae110 // FUNCTION: SHH360 0x82b848d0
{
	if (m_bArcLengthsCalculated)
		return;

	m_bArcLengthsCalculated = true;
	m_totalLength = 0.0f;

#ifdef _XBOX
	for (unsigned int i = 0, num = m_dpControlPoints.Length() - 3; i < num; ++i)
#else
	for (unsigned int i = 0, num = NumSegments(); i < num; ++i)
#endif
	{
		m_dpControlPoints[i + 1]->SetFirstEighthDistance(SplineCRArcLength(0.0f, 0.125f, m_dpControlPoints[i]->m_position, m_dpControlPoints[i + 1]->m_position, m_dpControlPoints[i + 2]->m_position, m_dpControlPoints[i + 3]->m_position, 0.00001f));
		m_dpControlPoints[i + 1]->SetSecondEighthDistance(SplineCRArcLength(0.125f, 0.25f, m_dpControlPoints[i]->m_position, m_dpControlPoints[i + 1]->m_position, m_dpControlPoints[i + 2]->m_position, m_dpControlPoints[i + 3]->m_position, 0.00001f));
		m_dpControlPoints[i + 1]->SetThirdEighthDistance(SplineCRArcLength(0.25f, 0.375f, m_dpControlPoints[i]->m_position, m_dpControlPoints[i + 1]->m_position, m_dpControlPoints[i + 2]->m_position, m_dpControlPoints[i + 3]->m_position, 0.00001f));
		m_dpControlPoints[i + 1]->SetFourthEighthDistance(SplineCRArcLength(0.375f, 0.5f, m_dpControlPoints[i]->m_position, m_dpControlPoints[i + 1]->m_position, m_dpControlPoints[i + 2]->m_position, m_dpControlPoints[i + 3]->m_position, 0.00001f));
		m_dpControlPoints[i + 1]->SetFifthEighthDistance(SplineCRArcLength(0.5f, 0.625f, m_dpControlPoints[i]->m_position, m_dpControlPoints[i + 1]->m_position, m_dpControlPoints[i + 2]->m_position, m_dpControlPoints[i + 3]->m_position, 0.00001f));
		m_dpControlPoints[i + 1]->SetSixthEighthDistance(SplineCRArcLength(0.625f, 0.75f, m_dpControlPoints[i]->m_position, m_dpControlPoints[i + 1]->m_position, m_dpControlPoints[i + 2]->m_position, m_dpControlPoints[i + 3]->m_position, 0.00001f));
		m_dpControlPoints[i + 1]->SetSeventhEighthDistance(SplineCRArcLength(0.75f, 0.875f, m_dpControlPoints[i]->m_position, m_dpControlPoints[i + 1]->m_position, m_dpControlPoints[i + 2]->m_position, m_dpControlPoints[i + 3]->m_position, 0.00001f));
		m_dpControlPoints[i + 1]->SetEighthEighthDistance(SplineCRArcLength(0.875f, 1.0f, m_dpControlPoints[i]->m_position, m_dpControlPoints[i + 1]->m_position, m_dpControlPoints[i + 2]->m_position, m_dpControlPoints[i + 3]->m_position, 0.00001f));
		m_dpControlPoints[i + 1]->SetDistanceToNextPoint(m_dpControlPoints[i + 1]->FrontFirstEightEighthsDistance());
		m_totalLength += m_dpControlPoints[i + 1]->m_distanceToNextPoint;
	}
}

bool ISplineManager::Init() // FUNCTION: SHH 0x10eabe70 // FUNCTION: SHH360 0x82b8d360
{
	if (!IObject::Init())
		return false;

	s_pSplineManager = this;

	TArray<int> idList;
	unsigned int num = m_dSlayEdControlPoints.Length();
	for (unsigned int i = 0; i < num; ++i)
	{
		int nid = m_dSlayEdControlPoints[i].m_nextPointID;
		if (nid > 0 && !m_dSlayEdControlPoints[i].m_bNextPointIsNewSpline)
		{
			idList.Add(nid);
			for (unsigned int j = 0; j < num; ++j)
			{
				int id = m_dSlayEdControlPoints[j].m_id;
				if (nid == id)
				{
					m_dSlayEdControlPoints[i].m_pNext = &m_dSlayEdControlPoints[j];
					break;
				}
			}
		}
		else if (m_dSlayEdControlPoints[i].m_bNextPointIsNewSpline)
		{
			for (unsigned int j = 0; j < num; ++j)
			{
				int id = m_dSlayEdControlPoints[j].m_id;
				if (nid == id)
				{
					m_dSlayEdControlPoints[i].m_pNext = &m_dSlayEdControlPoints[j];
					break;
				}
			}
		}
	}

	for (unsigned int i = 0; i < num; ++i)
	{
		int id = m_dSlayEdControlPoints[i].m_id;
		if (!idList.Contains(id))
		{
			TSplineCR* pSpline = new TSplineCR();
			TStrippedIPointSpline* pCur = &m_dSlayEdControlPoints[i];
			pSpline->m_id = pCur->m_id;
			bool LoopFound = false;
			TArray<TStrippedIPointSpline*> dLoopDetection;
			while (pCur)
			{
				if (dLoopDetection.Contains(pCur))
				{
					LoopFound = true;
					break;
				}
				else
				{
					dLoopDetection.Add(pCur);
				}

				TControlPoint* pControlPoint = new TControlPoint(
					pCur->m_position,
					pCur->m_up,
					pCur->m_bLinear,
					pCur->m_deviationUp,
					pCur->m_deviationDown,
					pCur->m_deviationLeft,
					pCur->m_deviationRight);
				pSpline->m_dpControlPoints.Add(pControlPoint);

				if (pCur->m_bNextPointIsNewSpline)
				{
					pSpline->m_nextSplineID = pCur->m_pNext->m_id;
					pCur = 0;
				}
				else
				{
					pCur = pCur->m_pNext;
				}
			}

			if (LoopFound)
			{
				Warning(WARNING_LevelDesign, TString("Spline failed Init! You have a circular link IPointSpline in the level."));
				pSpline->RemoveAll();
				delete pSpline;
			}
			else if (!pSpline->Init())
			{
				Warning(WARNING_LevelDesign, TString("Spline failed Init! You must have a singluar IPointSpline in the level."));
				pSpline->RemoveAll();
				delete pSpline;
			}
			else
			{
				pSpline->ComputeArcLengths();
				m_dpSplines.Add(pSpline);
			}
		}
	}

	m_dSlayEdControlPoints.Reset();

	for (unsigned int i = 0, num = m_dpSplines.Length(); i < num; ++i)
	{
		if (m_dpSplines[i]->m_id > m_nextID)
		{
			m_nextID = m_dpSplines[i]->m_id + 1;
		}
	}

	for (unsigned int i = 0, num = m_dpSplines.Length(); i < num; ++i)
	{
		if (m_dpSplines[i]->m_nextSplineID != -2)
		{
			m_dpSplines[i]->m_pNextSpline = GetSpline(m_dpSplines[i]->m_nextSplineID);
		}
	}

	return true;
}

float TSplineCR::ArcLength(float Time1, float Time2) // FUNCTION: SHH 0x10eb07d0 // FUNCTION: SHH360 0x82b8ef50
{
	if (!m_bInited && !Init())
		return 0.0f;

	if (!m_bArcLengthsCalculated)
		ComputeArcLengths();

	unsigned int numCombinedSegments = NumCombinedSegments();
	if (Time1 < 0.0)
		Time1 = 0.0f;
	if (Time1 >= numCombinedSegments)
		Time1 = numCombinedSegments - SPLINE_TIME_EPSILON;
	if (Time2 < 0.0)
		Time2 = 0.0f;
	if (Time2 >= numCombinedSegments)
		Time2 = numCombinedSegments - SPLINE_TIME_EPSILON;
	return ArcLength(Time2) - ArcLength(Time1);
}
float TSplineCR::ArcLength(float Time) // FUNCTION: SHH 0x10eb08f0 // FUNCTION: SHH360 0x82b8e2c8
{
	if (!m_bInited && !Init())
		return 0.0f;
	if (!m_bArcLengthsCalculated)
		ComputeArcLengths();
	if (Time < 0.0)
		Time = 0.0f;
	unsigned int numSegments = NumSegments();
	if (Time >= numSegments)
	{
		if (m_pNextSpline)
			return ArcLength() + m_pNextSpline->ArcLength(Time - numSegments);
#ifdef _XBOX
		Time = numSegments - 0.001f;
#else
		Time = numSegments - SPLINE_TIME_EPSILON;
#endif
	}
	unsigned int seg = (unsigned int)Time;
	float t = Time - seg;
	float len1 = 0.0f;
	for (unsigned int i = 0; i < seg; ++i)
	{
		len1 += SegmentArcLength(i);
	}
	float len2 = SplineCRArcLength(0.0f, t, seg, m_dpControlPoints, 0.001f);
	return len1 + len2;
}

float TSplineCR::SegmentArcLength(unsigned int seg) // FUNCTION: SHH 0x10eb0aa0 // FUNCTION: SHH360 0x82b8bd00
{
	if (!m_bInited && !Init())
	{
		return 0.0f;
	}
	if (!m_bArcLengthsCalculated)
	{
		ComputeArcLengths();
	}
	if (seg < (unsigned int)(m_dpControlPoints.Length() - 3))
	{
		return m_dpControlPoints[seg + 1]->m_distanceToNextPoint;
	}
	else if (m_pNextSpline)
	{
		return m_pNextSpline->SegmentArcLength(seg - (m_dpControlPoints.Length() - 3));
	}
	return 0.0f;
}

float TSplineCR::FindTime(float dist, float accuracy) // FUNCTION: SHH 0x10eb0b50 // FUNCTION: SHH360 0x82b8bdb0
{
	if (!m_bInited && !Init())
		return 0.0f;
	if (!m_bArcLengthsCalculated)
		ComputeArcLengths();
	if (dist < 0.0f)
		return 0.0f;

	if (dist > m_totalLength)
	{
		if (m_pNextSpline)
			return NumSegments() + m_pNextSpline->FindTime(dist - m_totalLength, accuracy);
		return NumSegments() - SPLINE_TIME_EPSILON;
	}

	float distLeft = dist;
	float time = 0.0f;
	int currPoint = 0;

	while (distLeft > 0.0f && currPoint < m_dpControlPoints.Length())
	{
		float arcLength = m_dpControlPoints[currPoint + 1]->m_distanceToNextPoint;
		float currDist = arcLength;
		if (distLeft > arcLength)
		{
			distLeft -= currDist;
			++currPoint;
			time += 1.0f;
		}
		else
		{
			float t = 0.0f;
			TControlPoint& cp = *m_dpControlPoints.At(currPoint + 1);
			if (cp.m_bLinear)
			{
				time += distLeft / cp.DistanceToNextPoint();
				return time;
			}
			if (distLeft - cp.FirstEighthDistance() > 0.0f)
			{
				t = 0.125f;
				distLeft -= cp.FirstEighthDistance();
				if (distLeft - cp.SecondEighthDistance() > 0.0f)
				{
					t = 0.25f;
					distLeft -= cp.SecondEighthDistance();
					if (distLeft - cp.ThirdEighthDistance() > 0.0f)
					{
						t = 0.375f;
						distLeft -= cp.ThirdEighthDistance();
						if (distLeft - cp.FourthEighthDistance() > 0.0f)
						{
							t = 0.5f;
							distLeft -= cp.FourthEighthDistance();
							if (distLeft - cp.FifthEighthDistance() > 0.0f)
							{
								t = 0.625f;
								distLeft -= cp.FifthEighthDistance();
								if (distLeft - cp.SixthEighthDistance() > 0.0f)
								{
									t = 0.75f;
									distLeft -= cp.SixthEighthDistance();
									if (distLeft - cp.SeventhEighthDistance() > 0.0f)
									{
										t = 0.875f;
										distLeft -= cp.SeventhEighthDistance();
									}
								}
							}
						}
					}
				}
			}

			TVector c0 = m_dpControlPoints[currPoint]->Position();
			TVector c1 = m_dpControlPoints[currPoint + 1]->Position();
			TVector c2 = m_dpControlPoints[currPoint + 2]->Position();
			TVector c3 = m_dpControlPoints[currPoint + 3]->Position();
			TVector p1 = SplineCRInterp(t, c0, c1, c2, c3);
			TVector p2;
			float delta = 0.0f;
			while (distLeft > 0.0f)
			{
				t += accuracy;
				p2 = SplineCRInterp(t, c0, c1, c2, c3);
				delta = (p2 - p1).Length();
				distLeft -= delta;
				p1 = p2;
			}
			if (distLeft != 0.0f)
			{
#ifdef _XBOX
				t -= (0.0f - distLeft) / delta * accuracy;
#else
				t -= (-distLeft / delta) * accuracy;
#endif
			}
			time += t;
		}
	}

	static float lastTime = 0.0f;
	if (time < lastTime)
	{
		int a = 1; // RULE-EXCEPTION: R4, original debug breakpoint trap (confirmed in Slayer_d.pdb)
	}
	lastTime = time;
	return time;
}

void TSplineCR::SetRenderSpline(bool bEnable) // FUNCTION: SHH 0x10eb1590 // FUNCTION: SHH360 0x82b80a00
{
	m_bRenderSpline = bEnable;
	if (m_pNextSpline)
	{
		m_pNextSpline->SetRenderSpline(bEnable);
	}
}

void TSplineCR::SetRenderVolume(bool bEnable) // FUNCTION: SHH 0x10eb15c0 // FUNCTION: SHH360 0x82b80a30
{
	m_bRenderVolume = bEnable;
	if (m_pNextSpline)
	{
		m_pNextSpline->SetRenderVolume(bEnable);
	}
}

void TSplineCR::RenderSpline(float Increment, bool bWholeSpline) // FUNCTION: SHH 0x10eb15f0 // FUNCTION: SHH360 0x82b85a40
{
	bool First = true;
	unsigned int num = NumSegments();
	TRGBA SplineColor(1.0f, 1.0f, 0.0f, 1.0f);
	TRGBA UpColor(1.0f, 1.0f, 0.0f, 1.0f);
	TVector lastSplinePos;
	float velocity;
	float t = 0.0f;
	while (t <= num)
	{
		if (t == num)
			t -= 0.01f;
		unsigned int seg = (unsigned int)t;
		float segtime = t - seg;
		TMatrix4 mat;
		if (m_dpControlPoints[seg + 1]->m_bLinear)
		{
			mat.Set(
				SplineCRMatrix3(segtime,
					m_dpControlPoints[seg]->m_position, m_dpControlPoints[seg + 1]->m_position,
					m_dpControlPoints[seg + 2]->m_position, m_dpControlPoints[seg + 3]->m_position,
					velocity, g_vY),
				m_dpControlPoints[seg + 1]->m_position + (m_dpControlPoints[seg + 2]->m_position - m_dpControlPoints[seg + 1]->m_position) * segtime);
		}
		else
		{
			mat = SplineCRMatrix4(segtime,
				m_dpControlPoints[seg]->m_position, m_dpControlPoints[seg + 1]->m_position,
				m_dpControlPoints[seg + 2]->m_position, m_dpControlPoints[seg + 3]->m_position,
				m_dpControlPoints[seg]->m_up, m_dpControlPoints[seg + 1]->m_up,
				m_dpControlPoints[seg + 2]->m_up, m_dpControlPoints[seg + 3]->m_up,
				velocity);
		}

		if (First != false)
		{
			First = false;
			TRnd3DPrim::RealLine(mat.rl, mat.rl + mat.ry * 10.0f, UpColor, false, -1);
		}
		else
		{
			TRnd3DPrim::RealLine(mat.rl, mat.rl + mat.ry * 10.0f, UpColor, false, -1);
			TRnd3DPrim::RealLine(lastSplinePos, mat.rl, SplineColor, false, -1);
			SplineColor.g += Increment;
			if (SplineColor.g > 1.0f)
				SplineColor.g = 0.0f;
		}
		lastSplinePos = mat.rl;
		t += Increment;
	}

	if (bWholeSpline && m_pNextSpline)
	{
		m_pNextSpline->RenderSpline(Increment, false);
	}
}

void TSplineCR::RenderVolume(float Increment, bool bWholeSpline) // FUNCTION: SHH 0x10eb1f40 // FUNCTION: SHH360 0x82b86308
{
	bool First = true;
	unsigned int num = NumSegments();
	TRGBA VolumeColor(1.0f, 0.0f, 1.0f, 0.0f);
	TRGBA UpColor(1.0f, 1.0f, 0.0f, 1.0f); // R36: unused, as declared in RenderSpline
	TVector lastUpperRightPos;
	TVector lastUpperLeftPos;
	TVector lastLowerRightPos;
	TVector lastLowerLeftPos;
	float velocity;
	float t = 0.0f;
	while (t <= num)
	{
		if (t == num)
			t -= 0.01f;
		unsigned int seg = (unsigned int)t;
		float segtime = t - seg;
		TMatrix4 mat;
		if (m_dpControlPoints[seg + 1]->m_bLinear)
		{
			mat.Set(
				SplineCRMatrix3(segtime,
					m_dpControlPoints[seg]->m_position, m_dpControlPoints[seg + 1]->m_position,
					m_dpControlPoints[seg + 2]->m_position, m_dpControlPoints[seg + 3]->m_position,
					velocity, g_vY),
				m_dpControlPoints[seg + 1]->m_position + (m_dpControlPoints[seg + 2]->m_position - m_dpControlPoints[seg + 1]->m_position) * segtime);
		}
		else
		{
			mat = SplineCRMatrix4(segtime,
				m_dpControlPoints[seg]->m_position, m_dpControlPoints[seg + 1]->m_position,
				m_dpControlPoints[seg + 2]->m_position, m_dpControlPoints[seg + 3]->m_position,
				m_dpControlPoints[seg]->m_up, m_dpControlPoints[seg + 1]->m_up,
				m_dpControlPoints[seg + 2]->m_up, m_dpControlPoints[seg + 3]->m_up,
				velocity);
		}

		float DeviationUp = SplineCRInterp(segtime, m_dpControlPoints[seg]->m_deviationUp, m_dpControlPoints[seg + 1]->m_deviationUp,
			m_dpControlPoints[seg + 2]->m_deviationUp, m_dpControlPoints[seg + 3]->m_deviationUp);
		float DeviationRight = SplineCRInterp(segtime, m_dpControlPoints[seg]->m_deviationRight, m_dpControlPoints[seg + 1]->m_deviationRight,
			m_dpControlPoints[seg + 2]->m_deviationRight, m_dpControlPoints[seg + 3]->m_deviationRight);
		float DeviationLeft = SplineCRInterp(segtime, m_dpControlPoints[seg]->m_deviationLeft, m_dpControlPoints[seg + 1]->m_deviationLeft,
			m_dpControlPoints[seg + 2]->m_deviationLeft, m_dpControlPoints[seg + 3]->m_deviationLeft);
		float DeviationDown = SplineCRInterp(segtime, m_dpControlPoints[seg]->m_deviationDown, m_dpControlPoints[seg + 1]->m_deviationDown,
			m_dpControlPoints[seg + 2]->m_deviationDown, m_dpControlPoints[seg + 3]->m_deviationDown);

		TVector NewUpperRightPos = mat.rl + mat.rx * DeviationRight + mat.ry * DeviationUp;
		TVector NewUpperLeftPos = mat.rl - mat.rx * DeviationLeft + mat.ry * DeviationUp;
		TVector NewLowerRightPos = mat.rl + mat.rx * DeviationRight - mat.ry * DeviationDown;
		TVector NewLowerLeftPos = mat.rl - mat.rx * DeviationLeft - mat.ry * DeviationDown;

		if (First != false)
		{
			First = false;
			TRnd3DPrim::RealLine(NewUpperRightPos, NewUpperLeftPos, VolumeColor, false, -1);
			TRnd3DPrim::RealLine(NewUpperLeftPos, NewLowerLeftPos, VolumeColor, false, -1);
			TRnd3DPrim::RealLine(NewLowerLeftPos, NewLowerRightPos, VolumeColor, false, -1);
			TRnd3DPrim::RealLine(NewLowerRightPos, NewUpperRightPos, VolumeColor, false, -1);
		}
		else
		{
			TRnd3DPrim::RealLine(lastUpperRightPos, NewUpperRightPos, VolumeColor, false, -1);
			TRnd3DPrim::RealLine(lastUpperLeftPos, NewUpperLeftPos, VolumeColor, false, -1);
			TRnd3DPrim::RealLine(lastLowerRightPos, NewLowerRightPos, VolumeColor, false, -1);
			TRnd3DPrim::RealLine(lastLowerLeftPos, NewLowerLeftPos, VolumeColor, false, -1);
			TRnd3DPrim::RealLine(NewUpperRightPos, NewUpperLeftPos, VolumeColor, false, -1);
			TRnd3DPrim::RealLine(NewUpperLeftPos, NewLowerLeftPos, VolumeColor, false, -1);
			TRnd3DPrim::RealLine(NewLowerLeftPos, NewLowerRightPos, VolumeColor, false, -1);
			TRnd3DPrim::RealLine(NewLowerRightPos, NewUpperRightPos, VolumeColor, false, -1);
		}
		lastUpperRightPos = NewUpperRightPos;
		lastUpperLeftPos = NewUpperLeftPos;
		lastLowerRightPos = NewLowerRightPos;
		lastLowerLeftPos = NewLowerLeftPos;
		t += Increment;
	}

	if (bWholeSpline && m_pNextSpline != NULL)
	{
		m_pNextSpline->RenderVolume(Increment, false);
	}
}

void TSplineCR::Deviation(float time, float& DeviationUp, float& DeviationDown, float& DeviationRight, float& DeviationLeft) // FUNCTION: SHH 0x10eb2e80 // FUNCTION: SHH360 0x82b8c1d8
{
	if (!m_bInited && !Init())
		return;

	if (time < 0.0)
		time = 0.0f;

	unsigned int numSegments = NumSegments();
	if (time >= numSegments)
	{
		if (m_pNextSpline)
		{
			m_pNextSpline->Deviation(time - numSegments, DeviationUp, DeviationDown, DeviationRight, DeviationLeft);
			return;
		}

		time = numSegments - SPLINE_TIME_EPSILON;
	}

	SplineCRDeviation(time, m_dpControlPoints, DeviationUp, DeviationDown, DeviationRight, DeviationLeft);
}

unsigned int TSplineCR::CalculateNumCombinedSegments() // FUNCTION: SHH 0x10eb3000 // FUNCTION: SHH360 0x82b81c68
{
	m_numCombinedSegments = 0;
	TSplineCR* pSpline = this;
	while (pSpline)
	{
		m_numCombinedSegments += pSpline->m_dpControlPoints.Length() - 3;
		if (m_pNextSpline)
		{
			pSpline = pSpline->m_pNextSpline;
		}
		else
		{
			pSpline = 0;
		}
	}
	return m_numCombinedSegments;
}

TVector TSplineCR::GenerateRandomPoint(float time) // FUNCTION: SHH 0x10eb3070 // FUNCTION: SHH360 0x82b8c2e8
{
	if (time < 0.0)
		time = TGO::Rand(NumCombinedSegments());

	float velocity;
	TMatrix4 mat = InterpMatrix4(time, velocity);
	float DeviationUp, DeviationDown, DeviationLeft, DeviationRight;
	Deviation(time, DeviationUp, DeviationDown, DeviationRight, DeviationLeft);

	return mat.rx * TGO::Rand(DeviationRight) - mat.rx * TGO::Rand(DeviationLeft)
		+ mat.ry * TGO::Rand(DeviationUp) - mat.ry * TGO::Rand(DeviationDown);
}

TControlPoint TSplineCR::GenerateRandomControlPoint(float time) // FUNCTION: SHH 0x10eb31e0 // FUNCTION: SHH360 0x82b8c450
{
	if (time < 0.0)
		time = TGO::Rand(NumCombinedSegments());

	float velocity;
	TMatrix4 mat = InterpMatrix4(time, velocity);
	TControlPoint ControlPoint;
	ControlPoint.m_position = mat.rl;
	ControlPoint.m_up = mat.ry;
	Deviation(time, ControlPoint.m_deviationUp, ControlPoint.m_deviationDown, ControlPoint.m_deviationRight, ControlPoint.m_deviationLeft);
	return ControlPoint;
}

// FUNCTION: SHH 0x10ebc1f0 ??0TControlPoint@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82b81ca8

TSplineCR::~TSplineCR() // FUNCTION: SHH 0x10eb3ab0 // MATCH-PENDING: R17, one code-free statement (line 1626, after the loop) at X360 _d lines 1890-1895 (no code there; owner ruling 2026-12-11) // FUNCTION: SHH360 0x82b887a8
{
	for (unsigned int i = 0, num = m_dpControlPoints.Length(); i < num; ++i)
	{
		delete m_dpControlPoints.At(i);
		m_dpControlPoints.At(i) = 0;
	} if (0) {}
	m_pNextSpline = 0;
}

TSplineCR* TSplineCR::Reverse() // FUNCTION: SHH 0x10eb3b60 // FUNCTION: SHH360 0x82b8f670
{
	TSplineCR* pReversed = Reverse(0);
	pReversed->CalculateNumCombinedSegments();
	return pReversed;
}

TSplineCR* TSplineCR::Reverse(TSplineCR* pPrevSpline) // FUNCTION: SHH 0x10eb3b90 // FUNCTION: SHH360 0x82b8f048
{
	TSplineCR* pReturnSpline = this;
	TArray<TControlPoint *> dTemp(m_dpControlPoints);
	m_dpControlPoints.Clear();
	while (dTemp.Length())
	{
		m_dpControlPoints.Add(dTemp.At(dTemp.Length() - 1));
		dTemp.Remove(dTemp.Length() - 1);
	}
	if (m_pNextSpline)
	{
		pReturnSpline = m_pNextSpline->Reverse(this);
	}
	if (pPrevSpline)
	{
		m_nextSplineID = pPrevSpline->m_id;
		m_pNextSpline = pPrevSpline;
	}
	else
	{
		m_nextSplineID = -2;
		m_pNextSpline = 0;
	}
	return pReturnSpline;
}

float SplineCRArcLength(const float t1, const float t2, TControlPoint& ControlPoint0, TControlPoint& ControlPoint1, TControlPoint& ControlPoint2, TControlPoint& ControlPoint3, const float Increment) // FUNCTION: SHH 0x10eb3c90 // STUB: SHH360 0x82b81d50
{
	if (t1 == 0.0)
	{
		if (t2 == 0.125)
#ifdef _XBOX
			return ControlPoint1.FrontFirstOneEighthsDistance();
#else
			return ControlPoint1.FirstEighthDistance();
#endif
		else if (t2 == 0.25)
			return ControlPoint1.FrontFirstTwoEighthsDistance();
		else if (t2 == 0.375)
			return ControlPoint1.FrontFirstThreeEighthsDistance();
		else if (t2 == 0.5)
			return ControlPoint1.FrontFirstFourEighthsDistance();
		else if (t2 == 0.625)
			return ControlPoint1.FrontFirstFiveEighthsDistance();
		else if (t2 == 0.75)
			return ControlPoint1.FrontFirstSixEighthsDistance();
		else if (t2 == 0.875)
			return ControlPoint1.FrontFirstSevenEighthsDistance();
		else if (t2 == 1.0)
			return ControlPoint1.FrontFirstEightEighthsDistance();
	}
	else if (t1 == 0.125)
	{
		if (t2 == 0.25)
#ifdef _XBOX
			return ControlPoint1.FrontSecondOneEighthsDistance();
#else
			return ControlPoint1.SecondEighthDistance();
#endif
		else if (t2 == 0.375)
			return ControlPoint1.FrontSecondTwoEighthsDistance();
		else if (t2 == 0.5)
			return ControlPoint1.FrontSecondThreeEighthsDistance();
		else if (t2 == 0.625)
			return ControlPoint1.FrontSecondFourEighthsDistance();
		else if (t2 == 0.75)
			return ControlPoint1.FrontSecondFiveEighthsDistance();
		else if (t2 == 0.875)
			return ControlPoint1.FrontSecondSixEighthsDistance();
		else if (t2 == 1.0)
			return ControlPoint1.FrontSecondSevenEighthsDistance();
	}
	else if (t1 == 0.25)
	{
		if (t2 == 0.375)
#ifdef _XBOX
			return ControlPoint1.FrontThirdOneEighthsDistance();
#else
			return ControlPoint1.ThirdEighthDistance();
#endif
		else if (t2 == 0.5)
			return ControlPoint1.FrontThirdTwoEighthsDistance();
		else if (t2 == 0.625)
			return ControlPoint1.FrontThirdThreeEighthsDistance();
		else if (t2 == 0.75)
			return ControlPoint1.FrontThirdFourEighthsDistance();
		else if (t2 == 0.875)
			return ControlPoint1.FrontThirdFiveEighthsDistance();
		else if (t2 == 1.0)
			return ControlPoint1.FrontThirdSixEighthsDistance();
	}
	else if (t1 == 0.375)
	{
		if (t2 == 0.5)
#ifdef _XBOX
			return ControlPoint1.FrontFourthOneEighthsDistance();
#else
			return ControlPoint1.FourthEighthDistance();
#endif
		else if (t2 == 0.625)
			return ControlPoint1.FrontFourthTwoEighthsDistance();
		else if (t2 == 0.75)
			return ControlPoint1.FrontFourthThreeEighthsDistance();
		else if (t2 == 0.875)
			return ControlPoint1.FrontFourthFourEighthsDistance();
		else if (t2 == 1.0)
			return ControlPoint1.FrontFourthFiveEighthsDistance();
	}
	else if (t1 == 0.5)
	{
		if (t2 == 0.625)
#ifdef _XBOX
			return ControlPoint1.FrontFifthOneEighthsDistance();
#else
			return ControlPoint1.FifthEighthDistance();
#endif
		else if (t2 == 0.75)
			return ControlPoint1.FrontFifthTwoEighthsDistance();
		else if (t2 == 0.875)
			return ControlPoint1.FrontFifthThreeEighthsDistance();
		else if (t2 == 1.0)
			return ControlPoint1.FrontFifthFourEighthsDistance();
	}
	else if (t1 == 0.625)
	{
		if (t2 == 0.75)
#ifdef _XBOX
			return ControlPoint1.FrontSixthOneEighthsDistance();
#else
			return ControlPoint1.SixthEighthDistance();
#endif
		else if (t2 == 0.875)
			return ControlPoint1.FrontSixthTwoEighthsDistance();
		else if (t2 == 1.0)
			return ControlPoint1.FrontSixthThreeEighthsDistance();
	}
	else if (t1 == 0.75)
	{
		if (t2 == 0.875)
#ifdef _XBOX
			return ControlPoint1.FrontSeventhOneEighthsDistance();
#else
			return ControlPoint1.SeventhEighthDistance();
#endif
		else if (t2 == 1.0)
			return ControlPoint1.FrontSeventhTwoEighthsDistance();
	}
	else if (t1 == 0.875 && t2 == 1.0)
#ifdef _XBOX
		return ControlPoint1.FrontEighthOneEighthsDistance();
#else
		return ControlPoint1.EighthEighthDistance();
#endif
	if (ControlPoint1.m_bLinear)
	{
		TVector sub = ControlPoint1.m_position - ControlPoint3.m_position;
		TVector p1 = sub * t1;
		TVector p2 = sub * t2;
		return (p1 - p2).Length();
	}
	else if (t1 > 0.875)
		return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
	else if (t1 > 0.75)
	{
		if (t2 > 0.875 && t2 == 1.0)
#ifdef _XBOX
			return ControlPoint1.BackFirstOneEighthsDistance() + SplineCRArcLength(t1, 0.875f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#else
			return ControlPoint1.EighthEighthDistance() + SplineCRArcLength(t1, 0.875f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#endif
		return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
	}
	else if (t1 > 0.625)
	{
		if (t2 > 0.875)
		{
			if (t2 == 1.0)
				return ControlPoint1.BackFirstTwoEighthsDistance() + SplineCRArcLength(t1, 0.75f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
#ifdef _XBOX
				return SplineCRArcLength(t1, 0.75f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackSecondOneEighthsDistance() + SplineCRArcLength(0.875f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#else
				return SplineCRArcLength(t1, 0.75f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.SeventhEighthDistance() + SplineCRArcLength(0.875f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#endif
		}
		else if (t2 > 0.75)
		{
			if (t2 == 0.875)
#ifdef _XBOX
				return ControlPoint1.BackSecondOneEighthsDistance() + SplineCRArcLength(t1, 0.75f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#else
				return ControlPoint1.SeventhEighthDistance() + SplineCRArcLength(t1, 0.75f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#endif
			else
				return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else
			return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
	}
	else if (t1 > 0.5)
	{
		if (t2 > 0.875)
		{
			if (t2 == 1.0)
				return ControlPoint1.BackFirstThreeEighthsDistance() + SplineCRArcLength(t1, 0.625f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.625f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackSecondTwoEighthsDistance() + SplineCRArcLength(0.875f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.75)
		{
			if (t2 == 0.875)
				return ControlPoint1.BackSecondTwoEighthsDistance() + SplineCRArcLength(t1, 0.625f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
#ifdef _XBOX
				return SplineCRArcLength(t1, 0.625f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackThirdOneEighthsDistance() + SplineCRArcLength(0.75f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#else
				return SplineCRArcLength(t1, 0.625f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.SixthEighthDistance() + SplineCRArcLength(0.75f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#endif
		}
		else if (t2 > 0.625)
		{
			if (t2 == 0.75)
#ifdef _XBOX
				return ControlPoint1.BackThirdOneEighthsDistance() + SplineCRArcLength(t1, 0.625f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#else
				return ControlPoint1.SixthEighthDistance() + SplineCRArcLength(t1, 0.625f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#endif
			else
				return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else
			return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
	}
	else if (t1 > 0.375)
	{
		if (t2 > 0.875)
		{
			if (t2 == 1.0)
				return ControlPoint1.BackFirstFourEighthsDistance() + SplineCRArcLength(t1, 0.5f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.5f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackSecondThreeEighthsDistance() + SplineCRArcLength(0.875f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.75)
		{
			if (t2 == 0.875)
				return ControlPoint1.BackSecondThreeEighthsDistance() + SplineCRArcLength(t1, 0.5f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.5f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackThirdTwoEighthsDistance() + SplineCRArcLength(0.75f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.625)
		{
			if (t2 == 0.75)
				return ControlPoint1.BackThirdTwoEighthsDistance() + SplineCRArcLength(t1, 0.5f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
#ifdef _XBOX
				return SplineCRArcLength(t1, 0.5f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackFourthOneEighthsDistance() + SplineCRArcLength(0.625f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#else
				return SplineCRArcLength(t1, 0.5f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.FifthEighthDistance() + SplineCRArcLength(0.625f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#endif
		}
		else if (t2 > 0.5)
		{
			if (t2 == 0.625)
#ifdef _XBOX
				return ControlPoint1.BackFourthOneEighthsDistance() + SplineCRArcLength(t1, 0.5f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#else
				return ControlPoint1.FifthEighthDistance() + SplineCRArcLength(t1, 0.5f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#endif
			else
				return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else
			return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
	}
	else if (t1 > 0.25)
	{
		if (t2 > 0.875)
		{
			if (t2 == 1.0)
				return ControlPoint1.BackFirstFiveEighthsDistance() + SplineCRArcLength(t1, 0.375f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.375f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackSecondFourEighthsDistance() + SplineCRArcLength(0.875f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.75)
		{
			if (t2 == 0.875)
				return ControlPoint1.BackSecondFourEighthsDistance() + SplineCRArcLength(t1, 0.375f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.375f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackThirdThreeEighthsDistance() + SplineCRArcLength(0.75f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.625)
		{
			if (t2 == 0.75)
				return ControlPoint1.BackThirdThreeEighthsDistance() + SplineCRArcLength(t1, 0.375f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.375f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackFourthTwoEighthsDistance() + SplineCRArcLength(0.625f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.5)
		{
			if (t2 == 0.625)
				return ControlPoint1.BackFourthTwoEighthsDistance() + SplineCRArcLength(t1, 0.375f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
#ifdef _XBOX
				return SplineCRArcLength(t1, 0.375f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackFifthOneEighthsDistance() + SplineCRArcLength(0.5f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#else
				return SplineCRArcLength(t1, 0.375f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.FourthEighthDistance() + SplineCRArcLength(0.5f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#endif
		}
		else if (t2 > 0.375)
		{
			if (t2 == 0.5)
#ifdef _XBOX
				return ControlPoint1.BackFifthOneEighthsDistance() + SplineCRArcLength(t1, 0.375f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#else
				return ControlPoint1.FourthEighthDistance() + SplineCRArcLength(t1, 0.375f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#endif
			else
				return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else
			return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
	}
	else if (t1 > 0.125)
	{
		if (t2 > 0.875)
		{
			if (t2 == 1.0)
				return ControlPoint1.BackFirstSixEighthsDistance() + SplineCRArcLength(t1, 0.25f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.25f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackSecondFiveEighthsDistance() + SplineCRArcLength(0.875f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.75)
		{
			if (t2 == 0.875)
				return ControlPoint1.BackSecondFiveEighthsDistance() + SplineCRArcLength(t1, 0.25f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.25f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackThirdFourEighthsDistance() + SplineCRArcLength(0.75f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.625)
		{
			if (t2 == 0.75)
				return ControlPoint1.BackThirdFourEighthsDistance() + SplineCRArcLength(t1, 0.25f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.25f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackFourthThreeEighthsDistance() + SplineCRArcLength(0.625f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.5)
		{
			if (t2 == 0.625)
				return ControlPoint1.BackFourthThreeEighthsDistance() + SplineCRArcLength(t1, 0.25f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.25f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackFifthTwoEighthsDistance() + SplineCRArcLength(0.5f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.375)
		{
			if (t2 == 0.5)
				return ControlPoint1.BackFifthTwoEighthsDistance() + SplineCRArcLength(t1, 0.25f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
#ifdef _XBOX
				return SplineCRArcLength(t1, 0.25f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackSixthOneEighthsDistance() + SplineCRArcLength(0.375f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#else
				return SplineCRArcLength(t1, 0.25f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.ThirdEighthDistance() + SplineCRArcLength(0.375f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#endif
		}
		else if (t2 > 0.25)
		{
			if (t2 == 0.375)
#ifdef _XBOX
				return ControlPoint1.BackSixthOneEighthsDistance() + SplineCRArcLength(t1, 0.25f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#else
				return ControlPoint1.ThirdEighthDistance() + SplineCRArcLength(t1, 0.25f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#endif
			else
				return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else
			return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
	}
	else
	{
		if (t2 > 0.875)
		{
			if (t2 == 1.0)
				return ControlPoint1.BackFirstSevenEighthsDistance() + SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackSecondSixEighthsDistance() + SplineCRArcLength(0.875f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.75)
		{
			if (t2 == 0.875)
				return ControlPoint1.BackSecondSixEighthsDistance() + SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackThirdFiveEighthsDistance() + SplineCRArcLength(0.75f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.625)
		{
			if (t2 == 0.75)
				return ControlPoint1.BackThirdFiveEighthsDistance() + SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackFourthFourEighthsDistance() + SplineCRArcLength(0.625f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.5)
		{
			if (t2 == 0.625)
				return ControlPoint1.BackFourthFourEighthsDistance() + SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackFifthThreeEighthsDistance() + SplineCRArcLength(0.5f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.375)
		{
			if (t2 == 0.5)
				return ControlPoint1.BackFifthThreeEighthsDistance() + SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
				return SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackSixthTwoEighthsDistance() + SplineCRArcLength(0.375f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else if (t2 > 0.25)
		{
			if (t2 == 0.375)
				return ControlPoint1.BackSixthTwoEighthsDistance() + SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
			else
#ifdef _XBOX
				return SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.BackSeventhOneEighthsDistance() + SplineCRArcLength(0.25f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#else
				return SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment) + ControlPoint1.SecondEighthDistance() + SplineCRArcLength(0.25f, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#endif
		}
		else if (t2 > 0.125)
		{
			if (t2 == 0.25)
#ifdef _XBOX
				return ControlPoint1.BackSeventhOneEighthsDistance() + SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#else
				return ControlPoint1.SecondEighthDistance() + SplineCRArcLength(t1, 0.125f, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
#endif
			else
				return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
		}
		else
			return SplineCRArcLength(t1, t2, ControlPoint0.m_position, ControlPoint1.m_position, ControlPoint2.m_position, ControlPoint3.m_position, Increment);
	}
}

struct TStrippedIPointSpline;
struct TControlPoint;
struct TArchive;
struct TProperty;
struct TRTTI;
// FUNCTION: SHH 0x10ebd8a0 ??0?$TArray@UTStrippedIPointSpline@@@@QAE@XZ // FUNCTION: SHH360 0x82b80c68
template TArray<TStrippedIPointSpline>::TArray();
// FUNCTION: SHH 0x10ebd920 ??1?$TArray@UTStrippedIPointSpline@@@@UAE@XZ // FUNCTION: SHH360 0x82b875c8
template TArray<TStrippedIPointSpline>::~TArray();
// FUNCTION: SHH 0x10ebda30 ?Reset@?$TArray@UTStrippedIPointSpline@@@@QAEXXZ // FUNCTION: SHH360 0x82b87640
template void TArray<TStrippedIPointSpline>::Reset();
// FUNCTION: SHH 0x10ebdb00 ?OnHeapSwitch@?$TArray@UTStrippedIPointSpline@@@@UAEXXZ // FUNCTION: SHH360 0x82b80cc0
template void TArray<TStrippedIPointSpline>::OnHeapSwitch();
// FUNCTION: SHH 0x10ebdb40 ?OnHeapReset@?$TArray@UTStrippedIPointSpline@@@@UAEXXZ // FUNCTION: SHH360 0x82b876a8
template void TArray<TStrippedIPointSpline>::OnHeapReset();
// FUNCTION: SHH 0x10ebdc20 ?Add@?$TArray@UTStrippedIPointSpline@@@@QAEHABUTStrippedIPointSpline@@@Z // FUNCTION: SHH360 0x82b8e9d0
template int TArray<TStrippedIPointSpline>::Add(TStrippedIPointSpline const&);
// FUNCTION: SHH 0x10ebe7f0 ??$ClearAndDelete@U?$TArray@PAUTControlPoint@@@@@@YAXAAU?$TArray@PAUTControlPoint@@@@@Z // FUNCTION: SHH360 0x82b878d0
template void ClearAndDelete<TArray<TControlPoint*> >(TArray<TControlPoint*>&);
// FUNCTION: SHH 0x10ebef50 ?At@?$TArray@UTStrippedIPointSpline@@@@QAEAAUTStrippedIPointSpline@@H@Z // FUNCTION: SHH360 0x82b80ff8
template TStrippedIPointSpline& TArray<TStrippedIPointSpline>::At(int);
// FUNCTION: SHH 0x10ebf040 ?Expand@?$TArray@UTStrippedIPointSpline@@@@AAEXH@Z // FUNCTION: SHH360 0x82b8d268
template void TArray<TStrippedIPointSpline>::Expand(int);
// FUNCTION: SHH 0x10ebf0e0 ?MoveToNewBuffer@?$TArray@UTStrippedIPointSpline@@@@AAEXXZ // FUNCTION: SHH360 0x82b89a28
template void TArray<TStrippedIPointSpline>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ebf920 ??1?$TProperty_GroupList@UTStrippedIPointSpline@@@@UAE@XZ // FUNCTION: SHH360 0x82b8cd68
template TProperty_GroupList<TStrippedIPointSpline>::~TProperty_GroupList();
// FUNCTION: SHH 0x10ebf940 ?GetTypeInfo@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b8d070
template TTypeInfoPrim TProperty_GroupList<TStrippedIPointSpline>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10ebf970 ?IsTypeOf@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82b8d0a8
template bool TProperty_GroupList<TStrippedIPointSpline>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10ebf9f0 ?GetParentTypeInfo@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b8cf70
template TTypeInfoPrim TProperty_GroupList<TStrippedIPointSpline>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10ebfa20 ?GetTypeName@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UAEPBDXZ // FUNCTION: SHH360 0x82b8ce00
template char const* TProperty_GroupList<TStrippedIPointSpline>::GetTypeName();
// FUNCTION: SHH 0x10ebfa40 ?NewProperty@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82b8d138
template TProperty* TProperty_GroupList<TStrippedIPointSpline>::NewProperty()const ;
// FUNCTION: SHH 0x10ebfb20 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x82b8ce10
template void* TProperty_GroupList<TStrippedIPointSpline>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10ebfb50 ?GetValue@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UBEPAUTStrippedIPointSpline@@QAXF@Z // FUNCTION: SHH360 0x82b8ce20
template TStrippedIPointSpline* TProperty_GroupList<TStrippedIPointSpline>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10ebfbf0 ?SetValue@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UAEXPAXABQAUTStrippedIPointSpline@@F@Z // FUNCTION: SHH360 0x82b8cfa8
template void TProperty_GroupList<TStrippedIPointSpline>::SetValue(void*, TStrippedIPointSpline* const&, short);
// FUNCTION: SHH 0x10ebfc70 ?SerializeList@?$TProperty_GroupList@UTStrippedIPointSpline@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x82b8f410
template void TProperty_GroupList<TStrippedIPointSpline>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10ebfd70 ?SerializeItem@?$TProperty_GroupList@UTStrippedIPointSpline@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82b8ceb8
template void TProperty_GroupList<TStrippedIPointSpline>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10ebfdd0 ?ConstrainItem@?$TProperty_GroupList@UTStrippedIPointSpline@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x82b8cf28
template void TProperty_GroupList<TStrippedIPointSpline>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10ebfe10 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82b8e5b8
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::NewProperty()const ;
// FUNCTION: SHH 0x10ebfec0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x82b8f548
template int TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10ebff40 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x82b89900
template void TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10ebff80 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x82b89540
template int TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10ebffc0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x82b89570
template void TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10ec0020 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82b895d0
template void TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10ec00a0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x82b89608
template void TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::Constrain(void*, short);
// FUNCTION: SHH 0x10ec0150 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTStrippedIPointSpline@@@@QAX@Z // FUNCTION: SHH360 0x82b896a8
template TArray<TStrippedIPointSpline>& TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10ec01b0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTStrippedIPointSpline@@QAXF@Z // FUNCTION: SHH360 0x82b89728
template TStrippedIPointSpline& TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10ec0270 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x82b89850
template bool TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10ec05b0 ?SetLength@?$TArray@UTStrippedIPointSpline@@@@QAEXHABUTStrippedIPointSpline@@@Z // FUNCTION: SHH360 0x82b8e630
template void TArray<TStrippedIPointSpline>::SetLength(int, TStrippedIPointSpline const&);
// FUNCTION: SHH 0x10ec06f0 ?Remove@?$TArray@UTStrippedIPointSpline@@@@QAE_NH@Z // FUNCTION: SHH360 0x82b87f60
template bool TArray<TStrippedIPointSpline>::Remove(int);
// FUNCTION: SHH 0x10ec0760 ?SetAllocLength@?$TArray@UTStrippedIPointSpline@@@@QAEXH@Z // FUNCTION: SHH360 0x82b89ac8
template void TArray<TStrippedIPointSpline>::SetAllocLength(int);
// FUNCTION: SHH 0x10ec08c0 ?Allocate@?$TArray@UTStrippedIPointSpline@@@@CAPAUTStrippedIPointSpline@@H@Z // FUNCTION: SHH360 0x82b81350
template TStrippedIPointSpline* TArray<TStrippedIPointSpline>::Allocate(int);
// FUNCTION: SHH 0x10ec0dd0 ??$rtti_cast@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@@@YAPAU?$TProperty_GroupList@UTStrippedIPointSpline@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82b897e0
template TProperty_GroupList<TStrippedIPointSpline>* rtti_cast<TProperty_GroupList<TStrippedIPointSpline> >(TRTTI*);
// FUNCTION: SHH 0x10ec0e40 ?Erase@?$TArray@UTStrippedIPointSpline@@@@QAEXPAUTStrippedIPointSpline@@0@Z // FUNCTION: SHH360 0x82b839c0
template void TArray<TStrippedIPointSpline>::Erase(TStrippedIPointSpline*, TStrippedIPointSpline*);
// FUNCTION: SHH 0x10ebe8d0 ??_G?$TArray@UTStrippedIPointSpline@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b87a58
// FUNCTION: SHH 0x10ec02f0 ??_G?$TProperty_GroupList@UTStrippedIPointSpline@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b8d1a8
bool TSplineCR::PrependControlPoint(TVector& Position, const TVector& Up, bool bLinear, float DeviationUp, float DeviationDown, float DeviationRight, float DeviationLeft) // FUNCTION: SHH 0x10eaf020 // FUNCTION: SHH360 0x82b8df50
{
	if (!m_bInited || IsSplineValid())
		return false;
	// This overload only replaces the leading point before the spline has four points.
#ifdef _XBOX
	delete m_dpControlPoints[0];
	m_dpControlPoints[0] = 0;
#else
	delete m_dpControlPoints.At(0);
	m_dpControlPoints.At(0) = 0;
#endif


	TControlPoint* pControlPoint = new TControlPoint(Position, Up, bLinear, DeviationUp, DeviationDown, DeviationRight, DeviationLeft);
	if (!PrependControlPoint(pControlPoint))
	{
		delete pControlPoint;
		return false;
	}

	CalculateNumCombinedSegments();

	return true;
}
// FUNCTION: SHH 0x10ec1640 ?CreateDefaultInstance@?$TScriptDefTemplate@UISplineManager@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b88908
// FUNCTION: SHH 0x10ec17e0 ??_G?$TScriptDefTemplate@UISplineManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b80b90

// FUNCTION: SHH 0x10eba660 ?GetTypeInfo@IPointSpline@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10eba690 ?IsTypeOf@IPointSpline@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10eba730 ?GetParentTypeInfo@IPointSpline@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10eba760 ?GetTypeName@IPointSpline@@UAEPBDXZ
// FUNCTION: SHH 0x10eba780 ?IsEditorType@IPointSpline@@UBE_NXZ
// FUNCTION: SHH 0x10eba7a0 ??_EIPointSpline@@UAEPAXI@Z
// FUNCTION: SHH 0x10ebb060 ?GetTypeInfo@ISplineManager@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b88420
// FUNCTION: SHH 0x10ebb090 ?IsTypeOf@ISplineManager@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82b88458
// FUNCTION: SHH 0x10ebb110 ?GetParentTypeInfo@ISplineManager@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b884e8
// FUNCTION: SHH 0x10ebb140 ?GetTypeName@ISplineManager@@UAEPBDXZ // FUNCTION: SHH360 0x82b88408
// FUNCTION: SHH 0x10ebb160 ?IsEditorType@ISplineManager@@UBE_NXZ // FUNCTION: SHH360 0x82b88418
// FUNCTION: SHH 0x10ebb170 ??_EISplineManager@@UAEPAXI@Z // FUNCTION: SHH360 0x82b8d310
// FUNCTION: SHH 0x10ebe300 ??$Prop_AddInstPtr@UIPointSpline@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIPointSpline@@@@G@Z
// FUNCTION: SHH 0x10ebe910 ??0TStrippedIPointSpline@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82b83920
// FUNCTION: SHH 0x10ebf480 ??$Prop_AddGrpList__@UTStrippedIPointSpline@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTStrippedIPointSpline@@@@FG0H@Z // FUNCTION: SHH360 0x82b8f1c8
// FUNCTION: SHH 0x10ec0330 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b89968
// FUNCTION: SHH 0x10ec0910 ??$UninitializedCopy@PAUTStrippedIPointSpline@@PAU1@@opt@@YAXPAUTStrippedIPointSpline@@00@Z // FUNCTION: SHH360 0x82b88cd0
// FUNCTION: SHH 0x10ec0f50 ??$Move@PAUTStrippedIPointSpline@@PAU1@@opt@@YAXPAUTStrippedIPointSpline@@00@Z // FUNCTION: SHH360 0x82b88d00
// FUNCTION: SHH 0x10ec10f0 ?CreateInstance@?$TScriptDefTemplate@UIPointSpline@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10ec1270 ?GetTypeInfo@?$TScriptDefTemplate@UIPointSpline@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10ec12a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPointSpline@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10ec1440 ??_G?$TScriptDefTemplate@UIPointSpline@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ec1490 ?CreateInstance@?$TScriptDefTemplate@UISplineManager@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b80ab8
// FUNCTION: SHH 0x10ec1610 ?GetTypeInfo@?$TScriptDefTemplate@UISplineManager@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b837f0













































































































































































































































































































































































































void TSplineCR::GenerateRandomSpline(TArray<TVector>& dControlPoint, TArray<TVector>& dControlUp) // FUNCTION: SHH 0x10eb3300 // FUNCTION: SHH360 0x82b8c560
{
	for (unsigned int i = 1, len = m_dpControlPoints.Length() - 1; i < len; ++i)
	{
		float velocity;
		TMatrix4 m = InterpMatrix4((float)i - 1.0f, velocity);
		TVector offset = m.rx * TGO::Rand(m_dpControlPoints[i]->m_deviationRight)
			- m.rx * TGO::Rand(m_dpControlPoints[i]->m_deviationLeft)
			+ m.ry * TGO::Rand(m_dpControlPoints[i]->m_deviationUp)
			- m.ry * TGO::Rand(m_dpControlPoints[i]->m_deviationDown);
		dControlPoint.Add(m.rl + offset);
		dControlUp.Add(m_dpControlPoints[i]->m_up);
	}
}

void TSplineCR::GenerateRandomSpline(TArray<TVector>& dControlPoint, TArray<TVector>& dControlUp, TVector& startPoint) // FUNCTION: SHH 0x10eb3560 // FUNCTION: SHH360 0x82b8c888
{
	for (unsigned int i = 1, len = m_dpControlPoints.Length() - 1; i < len; ++i)
	{
		float velocity;
		TMatrix4 m = InterpMatrix4((float)i - 1.0f, velocity);
		if (i == 1)
		{
			m.rl = startPoint;
		}
		else
		{
			TVector offset = m.rx * TGO::Rand(m_dpControlPoints[i]->m_deviationRight)
				- m.rx * TGO::Rand(m_dpControlPoints[i]->m_deviationLeft)
				+ m.ry * TGO::Rand(m_dpControlPoints[i]->m_deviationUp)
				- m.ry * TGO::Rand(m_dpControlPoints[i]->m_deviationDown);
			m.rl += offset;
		}
		dControlPoint.Add(m.rl);
		dControlUp.Add(m_dpControlPoints[i]->m_up);
	}
}

TSplineCR* TSplineCR::GenerateRandomSpline() // FUNCTION: SHH 0x10eb37f0 // FUNCTION: SHH360 0x82b8e420
{
	TArray<TVector> dControlPoint;
	TArray<TVector> dControlUp;
	GenerateRandomSpline(dControlPoint, dControlUp);
	TSplineCR* pNewSpline = new TSplineCR(dControlPoint, dControlUp, false, 0.0f, 0.0f, 0.0f, 0.0f);

	if (m_pNextSpline)
	{
		TSplineCR* pNextSpline = m_pNextSpline->GenerateRandomSpline(dControlPoint[dControlPoint.Length() - 1]);
		pNewSpline->m_nextSplineID = ISplineManager::GetSplineManager()->AddSpline(pNextSpline);
		pNewSpline->m_pNextSpline = pNextSpline;
	}
	pNewSpline->Init();
	return pNewSpline;
}


TSplineCR* TSplineCR::GenerateRandomSpline(TVector& startPoint) // FUNCTION: SHH 0x10eb3950 // FUNCTION: SHH360 0x82b8cbd0
{
	TArray<TVector> dControlPoint;
	TArray<TVector> dControlUp;
	GenerateRandomSpline(dControlPoint, dControlUp, startPoint);
	TSplineCR* pNewSpline = new TSplineCR(dControlPoint, dControlUp, false, 0.0f, 0.0f, 0.0f, 0.0f);

	if (m_pNextSpline)
	{
		TSplineCR* pNextSpline = m_pNextSpline->GenerateRandomSpline(dControlPoint[dControlPoint.Length() - 1]);
		pNewSpline->m_nextSplineID = ISplineManager::GetSplineManager()->AddSpline(pNextSpline);
		pNewSpline->m_pNextSpline = pNextSpline;
	}
	pNewSpline->Init();
	return pNewSpline;
}

void SplineCRRender(const float Increment, const TVector& ControlPoint0, const TVector& ControlPoint1, const TVector& ControlPoint2, const TVector& ControlPoint3, const TVector& Up0, const TVector& Up1, const TVector& Up2, const TVector& Up3, const bool bRenderUp) // FUNCTION: SHH 0x10eb68f0 // FUNCTION: SHH360 0x82b835e0
{
	bool first = true;
	TRGBA lineColor(1.0f, 1.0f, 0.0f, 1.0f);
	TRGBA upColor(1.0f, 1.0f, 0.0f, 1.0f);
	float t = 0.0f;
	TMatrix4 m;
	TVector prevPoint;
	while (t <= 1.0)
	{
		m.rl = SplineCRInterp(t, ControlPoint0, ControlPoint1, ControlPoint2, ControlPoint3);
		if (bRenderUp)
		{
			float velocity;
			m.Set(SplineCRMatrix3(t, ControlPoint0, ControlPoint1, ControlPoint2, ControlPoint3, Up0, Up1, Up2, Up3, velocity), m.rl);
		}
		if (first)
		{
			first = false;
		}
		else
		{
			TRnd3DPrim::RealLine(prevPoint, m.rl, lineColor, false, -1);
			lineColor.g += Increment;
			if (lineColor.g > 1.0)
				lineColor.g = 0.0f;
		}
		if (bRenderUp)
		{
			TRnd3DPrim::RealLine(m.rl, m.rl + m.ry * 10.0f, upColor, false, -1);
		}
		prevPoint = m.rl;
		t += Increment;
	}
}

// FUNCTION: SHH360 0x82b7fee8 ?SetDistanceToNextPoint@TControlPoint@@QAAXM@Z
// FUNCTION: SHH360 0x82b7fef0 ?SetFirstEighthDistance@TControlPoint@@QAAXM@Z
// FUNCTION: SHH360 0x82b7fef8 ?SetSecondEighthDistance@TControlPoint@@QAAXM@Z
// FUNCTION: SHH360 0x82b7ff00 ?SetThirdEighthDistance@TControlPoint@@QAAXM@Z
// FUNCTION: SHH360 0x82b7ff08 ?SetFourthEighthDistance@TControlPoint@@QAAXM@Z
// FUNCTION: SHH360 0x82b7ff10 ?SetFifthEighthDistance@TControlPoint@@QAAXM@Z
// FUNCTION: SHH360 0x82b7ff18 ?SetSixthEighthDistance@TControlPoint@@QAAXM@Z
// FUNCTION: SHH360 0x82b7ff20 ?SetSeventhEighthDistance@TControlPoint@@QAAXM@Z
// FUNCTION: SHH360 0x82b7ff28 ?SetEighthEighthDistance@TControlPoint@@QAAXM@Z
// FUNCTION: SHH360 0x82b7ff30 ?DistanceToNextPoint@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b7ff38 ?FirstEighthDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b7ff40 ?SecondEighthDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b7ff48 ?ThirdEighthDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b7ff50 ?FourthEighthDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b7ff58 ?FifthEighthDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b7ff60 ?SixthEighthDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b7ff68 ?SeventhEighthDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b7ff70 ?EighthEighthDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b7ff80 ?FrontFirstTwoEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b7ff90 ?FrontFirstThreeEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b800a0 ?FrontSecondTwoEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b800b0 ?FrontSecondThreeEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b80180 ?FrontThirdTwoEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b80190 ?FrontThirdThreeEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b80228 ?FrontFourthTwoEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b80238 ?FrontFourthThreeEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b802a0 ?FrontFifthTwoEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b802b0 ?FrontFifthThreeEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b802f0 ?FrontSixthTwoEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b80300 ?FrontSixthThreeEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b80320 ?FrontSeventhTwoEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b80340 ?BackFirstTwoEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b80350 ?BackFirstThreeEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b80420 ?BackSecondTwoEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b80430 ?BackSecondThreeEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b804c8 ?BackThirdTwoEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b804d8 ?BackThirdThreeEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b80540 ?BackFourthTwoEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b80550 ?BackFourthThreeEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b80590 ?BackFifthTwoEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b805a0 ?BackFifthThreeEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b805c0 ?BackSixthTwoEighthsDistance@TControlPoint@@QAAMXZ
// FUNCTION: SHH360 0x82b805d8 ?NumCombinedSegments@TSplineCR@@QAAIXZ
// FUNCTION: SHH360 0x82b805e0 ?ArcLength@TSplineCR@@QAAMXZ
// FUNCTION: SHH360 0x82b805e8 ?GetSplineManager@ISplineManager@@SAPAU1@XZ
// FUNCTION: SHH360 0x82b80668 ??1?$TScriptDefTemplate@UISplineManager@@@@UAA@XZ
// FUNCTION: SHH360 0x82b809f8 ??0TSplineCRQueryParams@@QAA@XZ
// FUNCTION: SHH360 0x82b80a60 ??0?$TScriptDefTemplate@UISplineManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b80aa8 ?GetRTTIName@ISplineManager@@SAPBDXZ
// FUNCTION: SHH360 0x82b80c58 ?Length@?$TArray@PAUTControlPoint@@@@QBAHXZ
// FUNCTION: SHH360 0x82b80c60 ?Begin@?$TArray@PAUTControlPoint@@@@QAAPAPAUTControlPoint@@XZ
// FUNCTION: SHH360 0x82b80ce0 ?Length@?$TArray@UTStrippedIPointSpline@@@@QBAHXZ
// FUNCTION: SHH360 0x82b80d60 ?Length@?$TArray@PAUTSplineCR@@@@QBAHXZ
// FUNCTION: SHH360 0x82b80e70 ?IsPtrType@?$type_utils@PAUTControlPoint@@@@SA_NXZ
// FUNCTION: SHH360 0x82b80e78 ?IsInGlobalHeap@?$type_utils@PAUTControlPoint@@@@SA_NPBUTControlPoint@@@Z
// FUNCTION: SHH360 0x82b80e80 ?IsPtrType@?$type_utils@PAUTSplineCR@@@@SA_NXZ
// FUNCTION: SHH360 0x82b80e88 ?IsInGlobalHeap@?$type_utils@PAUTSplineCR@@@@SA_NPBUTSplineCR@@@Z
// FUNCTION: SHH360 0x82b80e90 ?IsPtrType@?$type_utils@PAUTStrippedIPointSpline@@@@SA_NXZ
// FUNCTION: SHH360 0x82b80e98 ?IsInGlobalHeap@?$type_utils@PAUTStrippedIPointSpline@@@@SA_NPBUTStrippedIPointSpline@@@Z
// FUNCTION: SHH360 0x82b80ea0 ?Capacity@?$TArray@PAUTControlPoint@@@@QBAHXZ
// FUNCTION: SHH360 0x82b80ea8 ?End@?$TArray@PAUTControlPoint@@@@QAAPAPAUTControlPoint@@XZ
// FUNCTION: SHH360 0x82b80fd0 ?Begin@?$TArray@UTStrippedIPointSpline@@@@QAAPAUTStrippedIPointSpline@@XZ
// FUNCTION: SHH360 0x82b80fd8 ?End@?$TArray@UTStrippedIPointSpline@@@@QAAPAUTStrippedIPointSpline@@XZ
// FUNCTION: SHH360 0x82b81088 ?Begin@?$TArray@PAUTSplineCR@@@@QAAPAPAUTSplineCR@@XZ
// FUNCTION: SHH360 0x82b81090 ?End@?$TArray@PAUTSplineCR@@@@QAAPAPAUTSplineCR@@XZ
// FUNCTION: SHH360 0x82b81130 ?Begin@?$TArray@PAUTStrippedIPointSpline@@@@QAAPAPAUTStrippedIPointSpline@@XZ
// FUNCTION: SHH360 0x82b81138 ?Begin@?$TArray@PAUTControlPoint@@@@QBAPBQAUTControlPoint@@XZ
// FUNCTION: SHH360 0x82b81140 ?End@?$TArray@PAUTControlPoint@@@@QBAPBQAUTControlPoint@@XZ
// FUNCTION: SHH360 0x82b81180 ??$DestroyOpt@PAPAUTControlPoint@@@detail@opt@@YAXPAPAUTControlPoint@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b81188 ??$MoveBackwardsOpt@PAUTControlPoint@@@detail@opt@@YAXPAPAUTControlPoint@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b81238 ??$DestroyOpt@PAUTStrippedIPointSpline@@@detail@opt@@YAXPAUTStrippedIPointSpline@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b81268 ??$DestroyOpt@PAPAUTSplineCR@@@detail@opt@@YAXPAPAUTSplineCR@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b81270 ?Length@?$TArray@PAUTStrippedIPointSpline@@@@QBAHXZ
// FUNCTION: SHH360 0x82b812a0 ??$DestroyOpt@PAPAUTStrippedIPointSpline@@@detail@opt@@YAXPAPAUTStrippedIPointSpline@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b812a8 ?IsPtrType@?$type_utils@UTStrippedIPointSpline@@@@SA_NXZ
// FUNCTION: SHH360 0x82b812b0 ?IsInGlobalHeap@?$type_utils@UTStrippedIPointSpline@@@@SA_NABUTStrippedIPointSpline@@@Z
// FUNCTION: SHH360 0x82b812b8 ??$UninitializedCopyOpt@PAPAUTControlPoint@@PAPAU1@@detail@opt@@YAXPAPAUTControlPoint@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b812e0 ??$UninitializedCopyOpt@PAPAUTSplineCR@@PAPAU1@@detail@opt@@YAXPAPAUTSplineCR@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b81308 ??$UninitializedCopyOpt@PAPAUTStrippedIPointSpline@@PAPAU1@@detail@opt@@YAXPAPAUTStrippedIPointSpline@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b81330 ??$MoveOpt@PAUTControlPoint@@@detail@opt@@YAXPAPAUTControlPoint@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b81380 ??$MoveOpt@PAUTSplineCR@@@detail@opt@@YAXPAPAUTSplineCR@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b813a0 ??$MoveOpt@PAUTStrippedIPointSpline@@@detail@opt@@YAXPAPAUTStrippedIPointSpline@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b813c0 ?NumSegments@TSplineCR@@QAAIXZ
// FUNCTION: SHH360 0x82b813d0 ?IsSplineValid@TSplineCR@@QAA_NXZ
// FUNCTION: SHH360 0x82b813f0 ?GetRTTI@ISplineManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b81940 ?SplineCRMatrix4@@YA?AUTMatrix4@@MABUTVector@@0000000AAM@Z
// FUNCTION: SHH360 0x82b83828 ??A?$TArray@PAUTControlPoint@@@@QAAAAPAUTControlPoint@@H@Z
// FUNCTION: SHH360 0x82b83830 ??A?$TArray@PAUTControlPoint@@@@QBAABQAUTControlPoint@@H@Z
// FUNCTION: SHH360 0x82b83838 ??A?$TArray@UTStrippedIPointSpline@@@@QAAAAUTStrippedIPointSpline@@H@Z
// FUNCTION: SHH360 0x82b83840 ??A?$TArray@PAUTSplineCR@@@@QAAAAPAUTSplineCR@@H@Z
// FUNCTION: SHH360 0x82b83848 ??$Destroy@PAPAUTControlPoint@@@opt@@YAXPAPAUTControlPoint@@0@Z
// FUNCTION: SHH360 0x82b83850 ??$MoveBackwards@PAPAUTControlPoint@@PAPAU1@@opt@@YAXPAPAUTControlPoint@@00@Z
// FUNCTION: SHH360 0x82b83878 ??$Destroy@PAUTStrippedIPointSpline@@@opt@@YAXPAUTStrippedIPointSpline@@0@Z
// FUNCTION: SHH360 0x82b83880 ??$Destroy@PAPAUTSplineCR@@@opt@@YAXPAPAUTSplineCR@@0@Z
// FUNCTION: SHH360 0x82b83888 ?End@?$TArray@PAUTStrippedIPointSpline@@@@QAAPAPAUTStrippedIPointSpline@@XZ
// FUNCTION: SHH360 0x82b838a0 ??$Destroy@PAPAUTStrippedIPointSpline@@@opt@@YAXPAPAUTStrippedIPointSpline@@0@Z
// FUNCTION: SHH360 0x82b838a8 ??$UninitializedCopy@PAPAUTControlPoint@@PAPAU1@@opt@@YAXPAPAUTControlPoint@@00@Z
// FUNCTION: SHH360 0x82b838d0 ??$UninitializedCopy@PAPAUTSplineCR@@PAPAU1@@opt@@YAXPAPAUTSplineCR@@00@Z
// FUNCTION: SHH360 0x82b838f8 ??$UninitializedCopy@PAPAUTStrippedIPointSpline@@PAPAU1@@opt@@YAXPAPAUTStrippedIPointSpline@@00@Z
// FUNCTION: SHH360 0x82b839a0 ??$Move@PAPAUTControlPoint@@PAPAU1@@opt@@YAXPAPAUTControlPoint@@00@Z
// FUNCTION: SHH360 0x82b83a98 ??$Move@PAPAUTSplineCR@@PAPAU1@@opt@@YAXPAPAUTSplineCR@@00@Z
// FUNCTION: SHH360 0x82b83b60 ??$Move@PAPAUTStrippedIPointSpline@@PAPAU1@@opt@@YAXPAPAUTStrippedIPointSpline@@00@Z
// FUNCTION: SHH360 0x82b83b80 ??$placement_new@UTStrippedIPointSpline@@U1@@@YAPAUTStrippedIPointSpline@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b83d60 ?SplineCRInterp@@YA?AUTVector@@MABU?$TArray@PAUTControlPoint@@@@@Z
// FUNCTION: SHH360 0x82b83ed0 ?SplineCRFirstDerivative@@YA?AUTVector@@MABU?$TArray@PAUTControlPoint@@@@@Z
// FUNCTION: SHH360 0x82b83fc0 ?SplineCRSecondDerivative@@YA?AUTVector@@MABU?$TArray@PAUTControlPoint@@@@@Z
// FUNCTION: SHH360 0x82b84130 ?SplineCRMatrix3@@YA?AUTMatrix3@@MABU?$TArray@PAUTControlPoint@@@@AAM@Z
// FUNCTION: SHH360 0x82b84360 ?SplineCRMatrix4@@YA?AUTMatrix4@@MABU?$TArray@PAUTControlPoint@@@@AAM@Z
// FUNCTION: SHH360 0x82b84750 ?SplineCRDeviation@@YAXMABU?$TArray@PAUTControlPoint@@@@AAM111@Z
// FUNCTION: SHH360 0x82b881f8 ??$UninitializedCopyOpt@PAUTStrippedIPointSpline@@PAU1@@detail@opt@@YAXPAUTStrippedIPointSpline@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b882a8 ??$MoveOpt@PAUTStrippedIPointSpline@@PAU1@@detail@opt@@YAXPAUTStrippedIPointSpline@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b88cb8 ?Reserve@?$TArray@PAUTControlPoint@@@@QAAXH@Z
// FUNCTION: SHH360 0x82b88d30 ??_GTSplineCR@@QAAPAXI@Z
// FUNCTION: SHH360 0x82b894a8 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x82b89500 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x82b89718 ?GetRTTIName@?$TProperty_GroupList@UTStrippedIPointSpline@@@@SAPBDXZ
// FUNCTION: SHH360 0x82b897a8 ?GetRTTI@?$TProperty_GroupList@UTStrippedIPointSpline@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b8cdc0 ??0?$TProperty_GroupList@UTStrippedIPointSpline@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x82b8d228 ??0?$TProperty_GroupList@UTStrippedIPointSpline@@@@QAA@XZ
// FUNCTION: SHH360 0x82b8f6d0 ??$Prop_AddGrpList_@UTStrippedIPointSpline@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTStrippedIPointSpline@@@@FG0H@Z

// FUNCTION: SHH360 0x831985a0 static ??__E__s_ISplineManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0ab8 static ??__F__s_ISplineManagerScriptDef@@YAXXZ

// FUNCTION: SHH360 0x82b7fe98 ?GetOptions@TGSilentHillInterface@@QAAAAUTSilentHillOptions@@XZ
