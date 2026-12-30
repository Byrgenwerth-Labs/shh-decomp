// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#include <Slayer\standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "TInstRenderData.h"
#include "CameraControlComponents.h"
#include "TProperty.h"
#include <Slayer\standard\TXMLPropertyFormatter.h>
#undef GetObject
#include "GO.h"
#include "ICameraControl.h"
// FUNCTION: SHH 0x10481c40 ??0?$TArray@PAUTCameraControlComponentBase@@@@QAE@XZ // FUNCTION: SHH360 0x824c5d90
// FUNCTION: SHH 0x10481cc0 ??1?$TArray@PAUTCameraControlComponentBase@@@@UAE@XZ // FUNCTION: SHH360 0x824cabb8
// FUNCTION: SHH 0x10481db0 ?OnHeapSwitch@?$TArray@PAUTCameraControlComponentBase@@@@UAEXXZ // FUNCTION: SHH360 0x824c5de8
// FUNCTION: SHH 0x10481df0 ?OnHeapReset@?$TArray@PAUTCameraControlComponentBase@@@@UAEXXZ // FUNCTION: SHH360 0x824cac30
// FUNCTION: SHH 0x10482b60 ??_E?$TArray@PAUTCameraControlComponentBase@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824cad10
// FUNCTION: SHH 0x104831f0 ?At@?$TArray@PAUTCameraControlComponentBase@@@@QAEAAPAUTCameraControlComponentBase@@H@Z // FUNCTION: SHH360 0x824c5ff8
template TArray<TCameraControlComponentBase*>::TArray();
template TArray<TCameraControlComponentBase*>::~TArray();
template void TArray<TCameraControlComponentBase*>::OnHeapSwitch();
template void TArray<TCameraControlComponentBase*>::OnHeapReset();
template TCameraControlComponentBase*& TArray<TCameraControlComponentBase*>::At(int);
// FUNCTION: SHH 0x10481830 ??1?$IInstancePtr@UICameraControlHelper@@@@QAE@XZ // FUNCTION: SHH360 0x824c5cb0
template IInstancePtr<ICameraControlHelper>::~IInstancePtr();
// FUNCTION: SHH 0x10483120 ??1?$IInstancePtr@UICameraControl@@@@QAE@XZ // FUNCTION: SHH360 0x824c5bc0
template IInstancePtr<ICameraControl>::~IInstancePtr();
// include: c:\slayer\PC
// FUNCTION: SHH 0x104832e0 ??$Prop_AddGrpList__@UTPrimaryFocus@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTPrimaryFocus@@@@FG0H@Z // FUNCTION: SHH360 0x824d19d0
template TProperty* TPropertySystem::Prop_AddGrpList__<TPrimaryFocus, TScriptDef>(const char*, TArray<TPrimaryFocus>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x10483c40 ??$Prop_AddGrpList__@UTCameraControlBlenderData@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTCameraControlBlenderData@@@@FG0H@Z // FUNCTION: SHH360 0x824d07e8
template TProperty* TPropertySystem::Prop_AddGrpList__<TCameraControlBlenderData, TScriptDef>(const char*, TArray<TCameraControlBlenderData>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x10482520 ??$XML_Element@UTObjectPoint@@@TXMLPropertyFormatter@@QAEXPBDAAUTObjectPoint@@00@Z // FUNCTION: SHH360 0x824d26a8
// FUNCTION: SHH 0x10484870 ??$XML_Element@UTObjectPoint@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTObjectPoint@@11@Z // FUNCTION: SHH360 0x824d24e8
// FUNCTION: SHH 0x10486a80 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@UTCameraControlBlenderData@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x824cd288
// GLOBAL: SHH 0x118e4b08
const char* g_pDescFullscreenEffectType[6] = { "None", "Cross Fade", "Wipe", "Blur", "Radial Blur", 0 };
// GLOBAL: SHH 0x118e4b20
const char* g_pDescWipeDirection[5] = { "Left to Right", "Right to Left", "Top to Bottom", "Bottom to Top", 0 };
// GLOBAL: SHH 0x118e4a54
const char* g_pOffsetType[3] = { "Object Relative", "World Relative", 0 };
#include "PC/StdMathMatrix_pc.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "GCoreReal.h"
























#include "InstanceManager.h"
#include "StdMathTrig.h"
#include "ICharacter.h"
#include "../GCoreTimers.h"
#include "IPoint.h"
#include "StdMathInclude.h"
#include "../../GScriptCore/ScriptAPIDefs.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "TCinematics.h"
#include "TCinematic.h"













TCameraControlComponentBase::TCameraControlComponentBase() : m_pOwner(0) // FUNCTION: SHH 0x10471dd0 // FUNCTION: SHH360 0x824c4a20
{


}

TCameraControlComponentBase::~TCameraControlComponentBase() // FUNCTION: SHH 0x10471e00 // FUNCTION: SHH360 0x824c4a70
{
}


void TCameraControlComponentBase::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10471e20 // FUNCTION: SHH360 0x824c4a80
{
	m_pOwner = pOwner;
}


void TCameraControlComponentBase::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10471e40 // FUNCTION: SHH360 0x824c4a88
{
}




void TCameraControlComponentBase::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x10471e50
{
}





void TCameraControlComponentBase::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10471e60 // FUNCTION: SHH360 0x824cf0d8
{
	dStrings.Add(TColorString("    <UNDEFINED COMPONENT>"));

}







// FUNCTION: SHH 0x1047fdb0 ??_ETCameraControlComponentBase@@UAEPAXI@Z // FUNCTION: SHH360 0x824c6e50






































TCamComPrimaryFocusList::TCamComPrimaryFocusList() // FUNCTION: SHH 0x10471ed0 // FUNCTION: SHH360 0x824cf128
{
}

TCamComPrimaryFocusList::~TCamComPrimaryFocusList() // FUNCTION: SHH 0x10471f80 // FUNCTION: SHH360 0x824cf2d0
{
}


void TCamComPrimaryFocusList::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10471fe0 // FUNCTION: SHH360 0x824d0ff8
{

	TCameraControlComponentBase::Init(pOwner);

	for (int i = m_dFocusList.Length() - 1; i >= 0; --i)
	{
		TPrimaryFocus& focus = m_dFocusList.At(i);
		if (!focus.Init()) { m_dFocusList.Remove(i); }
	}
}

void TCamComPrimaryFocusList::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10472050 // FUNCTION: SHH360 0x824d22d8
{
	pScriptDef->Prop_AddGrpList_("Focus Object", m_dFocusList, 8, 0, __FILE__, __LINE__)->SetHelpText("A list of focal objects. If the player is one of the focal objects, it should be 'Focus Object 0'");
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}





void TCamComPrimaryFocusList::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x104720b0
{
    TCameraControlComponentBase::SlayEd_QueryDrawInfo(dList, pOwner);
}



void TCamComPrimaryFocusList::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x104720d0 // FUNCTION: SHH360 0x824d3920
{
	formatter.XML_ElementList("FocusList", m_dFocusList, m_dFocusList.Length());
}





void TCamComPrimaryFocusList::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10472120 // FUNCTION: SHH360 0x824cafa0
{	GCORE_PUSH_TIMER("CAMCOM_PRIMARYFOCUSLIST_MODIFYCAMERADATA");
	TVector primary;
	for (int i = 0, n = m_dFocusList.Length(); i < n; ++i)
	{
		TPrimaryFocus& focus = m_dFocusList[i];
		if (i == 0)
		{
			focus.Update(NULL);



			if (!focus.IsActive()) { GCORE_POP_TIMER(); return; }
			focus.GetBoundSphere(m_sphere);

			primary = m_sphere.center;
		}
		else
		{
			focus.Update(&primary);
			if (focus.IsActive())
			{
				TVector foc;
				focus.GetFocalPoint(foc);
				TVector delta = foc - TVector(m_sphere.center);
				float dist = delta.Length();
				float total = dist + focus.GetRadius();
				if (total > m_sphere.radius)
				{
#ifdef _XBOX
					delta *= 1.0f / dist;
#else
					delta /= dist;
#endif
					float newRadius = (m_sphere.radius + total) * 0.5f;
					m_sphere.center += TVectorP(delta * (newRadius - m_sphere.radius));
					m_sphere.radius = newRadius;
				}
			}
		}
	}
	modified.m_foc = m_sphere.center; GCORE_POP_TIMER();
}



TObjectPoint* TCamComPrimaryFocusList::GetPrimaryFocusPoint() // FUNCTION: SHH 0x10472600 // FUNCTION: SHH360 0x824c9410
{
	return m_dFocusList.Length() > 0 ? &m_dFocusList[0].m_point : 0;
}


void TCamComPrimaryFocusList::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10472640 // FUNCTION: SHH360 0x824cf318
{

	dStrings.Add(TColorString(g_colorCyan, "    << FOCUS PRIMARY >>"));
	for (int i = 0, numFocus = m_dFocusList.Length(); i < numFocus; i++)
	{
		TString TempString("      %d: %s", i, *m_dFocusList[i].GetDebugString());
		dStrings.Add(TColorString(TempString));
	}

}



void TCamComPrimaryFocusList::RenderCameraDebug() // FUNCTION: SHH 0x104727c0 // FUNCTION: SHH360 0x824c94b0
{

	TMatrix4 mat(true);
	mat.rl = m_sphere.center;
	TRnd3DPrim::Sphere(mat, m_sphere.radius, g_colorCyan, 8, 8, true, false, -1);

	for (int i = 0, numFocus = m_dFocusList.Length(); i < numFocus; i++) {
		TPrimaryFocus& focus = m_dFocusList.At(i);
		mat.rl = focus.m_focalPoint; TRnd3DPrim::Sphere(mat, focus.m_point.GetRadius(), g_colorYellow, 8, 8, true, false, -1);
	}
}





TCamComPositioning::TCamComPositioning() // FUNCTION: SHH 0x10472930 // FUNCTION: SHH360 0x824c6e98
{
    m_type = 1; // Point preset.
    m_helper = static_cast<ICameraControlHelper*>(0);
    m_keyTime = 0.0f;
}


TCamComPositioning::~TCamComPositioning() // FUNCTION: SHH 0x104729f0 // FUNCTION: SHH360 0x824c7040
{
}



void TCamComPositioning::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10472a10 // FUNCTION: SHH360 0x824cf4d0
{	pScriptDef->Prop_AddDrp("Type", m_type, 0, g_pPresetDesc, 9)->SetHelpText("Positioning Type. Anything with 'Tracking' will adjust view vector to look at focal object(s) that were defined with a 'Focus Primary' list");
	pScriptDef->Prop_AddInstPtr("Helper Object", m_helper, 0)->SetHelpText("Set this to a *keyframed* ICameraControlHelper to control rail positioning. The closest ICameraControlHelper keyframe to the player dictates the camera position along the rail. Both must have the same number of keyframes.");
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}














void TCamComPositioning::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10472c00 // FUNCTION: SHH360 0x824d10d8
{


	if (formatter.XML_IsReading())
	{
		TString TypeString;
		formatter.XML_Attr("Type", TypeString);

		for (int i = 0; g_pPresetDesc[i]; ++i)
		{
			if (!StrICmp(g_pPresetDesc[i], TypeString.GetBufPtr()))
			{
				m_type = i;
				break;
			}
		}
	}
	else
	{
		TString TypeString(g_pPresetDesc[m_type]);
		formatter.XML_Attr("Type", TypeString);
	}
}



void TCamComPositioning::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10472d20 // STUB: SHH360 0x824cb250
{	GCORE_PUSH_TIMER("CAMCOM_POSITIONING_MODIFYCAMERADATA");

	const TMatrix4& mat = m_pOwner->Mtx_GetWorld();
	switch (m_type)
	{
	case 1:
	case 2:
	{

		modified.m_pos = mat.rl;
		if (m_type == 1)
			modified.m_foc = modified.m_pos + mat.rz;
		break;
	}
	case 3:
	{

		TVector dir = modified.m_foc - mat.rl;
		dir.Normalize();
		modified.m_pos = modified.m_foc + dir;
		break;
	}
	case 4:
	{

		TVector dir = -mat.rz;
		dir.Normalize();
		modified.m_pos = modified.m_foc + dir;
		break;
	}
	case 5:
	case 6:
	{
		IObject* pObj = m_helper ? rtti_cast<IObject>(m_helper.GetPtr()) : rtti_cast<IObject>(m_pOwner);

		TVector playerPos = modified.m_foc;
		if (m_type == 5)
		{
			IObject* pPlayer = TGO::GetPlayer();
			playerPos = pPlayer->Mtx_GetPosition();
		}
		IObject* pParent = pObj->Hier_GetParent();
		if (pParent)
		{
			TMatrix4 tmWorld = pParent->Mtx_GetWorld();
			TMatrix4 tmWorldInv;
			Matrix4Inverse(&tmWorldInv, &tmWorld);
			playerPos = tmWorldInv * playerPos;
		}
		m_keyTime = pObj->Cine_GetTimeFromClosestPosition(playerPos);
		TMatrix4 keyMat = m_pOwner->Mtx_GetKeyframeWorld(m_keyTime);
		modified.m_pos = keyMat.rl;
		if (m_type == 5)
			modified.m_foc = modified.m_pos + keyMat.rz;
		break;
	}
	case 7:
	case 8:
	{
		TCinematic* pCine = m_pOwner->m_pCinematics->GetCurrentCinematic();
		float maxTime = pCine->GetLastEventTime();
		m_keyTime = m_pOwner->m_elapsed;
		if (m_keyTime > maxTime)
			m_keyTime = maxTime;
		TMatrix4 keyMat = m_pOwner->Mtx_GetKeyframeWorld(m_keyTime);
		modified.m_pos = keyMat.rl;
		if (m_type == 7)
			modified.m_foc = modified.m_pos + keyMat.rz;
		break;
	}
	}
	GCORE_POP_TIMER();
}


void TCamComPositioning::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10473320 // FUNCTION: SHH360 0x824cf550
{

	TString TempString("    << POSITIONING - '%s' >>", g_pPresetDesc[m_type]);
	dStrings.Add(TColorString(g_colorCyan, TempString));
	switch (m_type)
	{
	case 5: // Rail
	case 6: // Rail Tracking
	case 7: // Rail Anim
	case 8: // Rail Anim Tracking
		{
			TString TempString2("      Time:%.2f", m_keyTime);
			dStrings.Add(TColorString(TempString2));
		}
		break;
	case 1: // Point
	case 2: // Point Tracking
	case 3: // Horizon Tracking
	case 4: // Orientation Tracking
		{
			TCamData modified;
			TControlInput input;

			ModifyCameraData(modified, input, false);

			TVector dir = modified.m_foc - modified.m_pos;
			dir.Normalize();

			float yaw = MATan(dir.x, dir.z) * 57.29578f;
			float pitch = MASin(dir.y) * 57.29578f;

			dStrings.Add(TColorString(g_colorWhite, TString("      Yaw: %.3f Pitch: %.3f", yaw, pitch)));
		}
		break;
	}

}





TCamComConstrainDistance::TCamComConstrainDistance() // FUNCTION: SHH 0x104737b0 // FUNCTION: SHH360 0x824c4a90
{
    m_min = 100.0f;
    m_max = 200.0f;
    m_bUseRanged = false;
}


TCamComConstrainDistance::~TCamComConstrainDistance() // FUNCTION: SHH 0x10473800 // FUNCTION: SHH360 0x824c4b00
{
}

void TCamComConstrainDistance::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10473820 // FUNCTION: SHH360 0x824c4b10
{
	pScriptDef->Prop_AddFlt("Minimum Distance", m_min, 0, -1.0e38f, 1.0e38f)->SetHelpText("The minimum distance between the primary focal point and the camera position");
	pScriptDef->Prop_AddFlt("Maximum Distance", m_max, 0, -1.0e38f, 1.0e38f)->SetHelpText("The maximum distance between the primary focal point and the camera position");
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}













void TCamComConstrainDistance::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x104738d0 // FUNCTION: SHH360 0x824d11e0
{
	formatter.XML_Attr("MinimumDistance", m_min);
	formatter.XML_Attr("MaximumDistance", m_max);
}
void TCamComConstrainDistance::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x104738b0
{
    TCameraControlComponentBase::SlayEd_QueryDrawInfo(dList, pOwner);
}
void TCamComConstrainDistance::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10473910 // FUNCTION: SHH360 0x824c7098
{
	GCORE_PUSH_TIMER("CAMCOM_CONSTRAINDISTANCE_MODIFYCAMERADATA");
	TVector v;
	if (m_bUseRanged)
	{
		v = TGO::GetCameraManager()->FindDefaultCamera("ranged")->GetCameraData().m_pos - TGO::GetCameraManager()->FindDefaultCamera("ranged")->GetCameraData().m_foc;
		m_bUseRanged = false;
	}
	else
	{
		v = modified.m_pos - modified.m_foc;
	}
	float dist = v.Length();
	if (dist > 0.0)
	{
#ifdef _XBOX
		v *= 1.0f / dist;
#else
		v /= dist;
#endif
		dist = MClamp(dist, m_min, m_max);
		modified.m_pos = modified.m_foc + v * dist;
	}

	GCORE_POP_TIMER();
}



void TCamComConstrainDistance::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10473af0 // FUNCTION: SHH360 0x824cf7e0
{

	dStrings.Add(TColorString(g_colorCyan, "    << CONSTRAIN DISTANCE >>"));
	TString TempString("      Min:%.2f  Max:%.2f", m_min, m_max);
	dStrings.Add(TColorString(TempString));

}











TCamComConstrainPosition::TCamComConstrainPosition() // FUNCTION: SHH 0x10473c20 // FUNCTION: SHH360 0x824c7258
{
	m_helper = static_cast<ICameraControlHelper*>(0);
}

TCamComConstrainPosition::~TCamComConstrainPosition() // FUNCTION: SHH 0x10473cc0 // FUNCTION: SHH360 0x824c73f0
{
}

void TCamComConstrainPosition::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10473ce0 // FUNCTION: SHH360 0x824cf8b8
{
	pScriptDef->Prop_AddInstPtr("Helper Object", m_helper, 0)->SetHelpText("Set this to a ICameraControlHelper to use it's bound data as a position constraint");
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}














void TCamComConstrainPosition::XML_Serialize(TXMLPropertyFormatter& formatter) {} // FUNCTION: SHH 0x10473ea0 // FUNCTION: SHH360 0x824c4bc0
void TCamComConstrainPosition::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10473eb0 // FUNCTION: SHH360 0x824c96b8
{
	GCORE_PUSH_TIMER("CAMCOM_CONSTRAINPOSITION_MODIFYCAMERADATA");

	if (m_helper != NULL)
		m_helper->m_helperBound.ConstrainPoint(modified.m_pos, &modified.m_foc);

	GCORE_POP_TIMER();
}




void TCamComConstrainPosition::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10473f30 // FUNCTION: SHH360 0x824cf8d8
{

	dStrings.Add(TColorString(g_colorCyan, "    << CONSTRAIN POSITION >>"));
	TString TempString("      Helper:%s", m_helper ? *m_helper->GetDebugString() : "NULL");
	dStrings.Add(TColorString(TempString));

}





TCamComConstrainRotation::TCamComConstrainRotation() // FUNCTION: SHH 0x104740c0 // FUNCTION: SHH360 0x824c7400
{
    m_maxPitch = 45.0f;
    m_maxYaw = 45.0f;
    m_bKeepPositionFixed = true;
    m_helper = static_cast<ICameraControlHelper*>(0);
}







TCamComConstrainRotation::~TCamComConstrainRotation() // FUNCTION: SHH 0x10474190 // FUNCTION: SHH360 0x824c75b0
{
}

void TCamComConstrainRotation::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104741b0 // FUNCTION: SHH360 0x824cf9e0
{
	pScriptDef->Prop_AddFlt("Maximum Pitch", m_maxPitch, 0, -1.0e38f, 1.0e38f)->SetHelpText("The maximum number of degrees the pitch can move away from the designated objects' orientation");
	pScriptDef->Prop_AddFlt("Maximum Yaw", m_maxYaw, 0, -1.0e38f, 1.0e38f)->SetHelpText("The maximum number of degrees the yaw can move away from the designated objects' orientation");
	pScriptDef->Prop_AddBool("Keep Position Fixed?", m_bKeepPositionFixed, 0)->SetHelpText("Whether to keep the position fixed when adjusting rotation (focal point moves) or keep focal point fixed (position moves)");
	pScriptDef->Prop_AddInstPtr("Helper Object", m_helper, 0)->SetHelpText("Set this to a ICameraControlHelper to use it's orientation as the constraint default axis. If this is not set, this component used the orientation of the actual ICameraCOntrol object");
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}







void TCamComConstrainRotation::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10474410 // FUNCTION: SHH360 0x824d1240
{
	formatter.XML_Attr("MaximumPitch", m_maxPitch);
	formatter.XML_Attr("MaximumYaw", m_maxYaw);
	formatter.XML_Attr("KeepPositionFixed", m_bKeepPositionFixed);
}







void TCamComConstrainRotation::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10474460 // FUNCTION: SHH360 0x824c9770
{	GCORE_PUSH_TIMER("CAMCOM_CONSTRAINROTATION_MODIFYCAMERADATA");


	IObject* pObj = m_helper ? static_cast<IObject*>((ICameraControlHelper*)m_helper) : static_cast<IObject*>(m_pOwner);
	TMatrix4 mat = pObj->Mtx_GetWorld();

	TVector dir = modified.m_foc - modified.m_pos;
	float dist = dir.Length();

	TMatrix4 viewMat = ConstructLookatMatrix(modified.m_pos, modified.m_foc, mat, false);


	float yaw = GetVectorAngleOnPlane(mat.rz, viewMat.rz, mat.ry);
	float maxYaw = m_maxYaw * 0.017453292f;
	float yawDelta = 0.0f;
	if (yaw > maxYaw)
		yawDelta = maxYaw - yaw;
	else if (yaw < -maxYaw)
		yawDelta = -maxYaw - yaw;
	if (yawDelta != 0.0f)
		ApplyRotation(viewMat, mat.ry, yawDelta);


	float pitch = GetVectorAngleOnPlane(mat.rz, viewMat.rz, mat.rx);
	float maxPitch = m_maxPitch * 0.017453292f;
	float pitchDelta = 0.0f;
	if (pitch > maxPitch)
		pitchDelta = maxPitch - pitch;
	else if (pitch < -maxPitch)
		pitchDelta = -maxPitch - pitch;
	if (pitchDelta != 0.0f)
		ApplyRotation(viewMat, mat.rx, pitchDelta);


	if (pitchDelta != 0.0f || yawDelta != 0.0f)
	{
		if (m_bKeepPositionFixed)
			modified.m_foc = modified.m_pos + viewMat.rz * dist;
		else
			modified.m_pos = modified.m_foc - viewMat.rz * dist;
	}
	GCORE_POP_TIMER();
}




void TCamComConstrainRotation::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10474810 // FUNCTION: SHH360 0x824cfac8
{

	dStrings.Add(TColorString(g_colorCyan, "    << CONSTRAIN ROTATION >>"));
	TString TempString("      Helper:%s  MaxPitch:%.2f  MaxYaw:%.2f", m_helper ? *m_helper->GetDebugString() : "NULL", m_maxPitch, m_maxYaw);
	dStrings.Add(TColorString(TempString));

}














TCamComConstrainFOV::TCamComConstrainFOV() // FUNCTION: SHH 0x104749c0 // FUNCTION: SHH360 0x824c75c0
    : m_MinFOV(5.0f), m_MaxFOV(170.0f), m_SmoothTime(0.0f)
{
    m_min.Reset(45.0f);
    m_max.Reset(45.0f);
    m_min.SetSmoothTime(m_SmoothTime);
    m_max.SetSmoothTime(m_SmoothTime);
}

TCamComConstrainFOV::~TCamComConstrainFOV() // FUNCTION: SHH 0x10474b30 // FUNCTION: SHH360 0x824c77e8
{
}


void TCamComConstrainFOV::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10474b50 // FUNCTION: SHH360 0x824c4bc8
{
    pScriptDef->Prop_AddFlt("Minimum FOV", m_MinFOV, 0, 5.0f, 170.0f)->SetHelpText("The minimum FOV");
    pScriptDef->Prop_AddFlt("Maximum FOV", m_MaxFOV, 0, 5.0f, 170.0f)->SetHelpText("The maximum FOV");
    pScriptDef->Prop_AddFlt("SmoothTime", m_SmoothTime, 0, -1.0e38f, 1.0e38f)->SetHelpText("The smooth time");

    Parent::Prop_Serialize(pScriptDef);
}












void TCamComConstrainFOV::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10474c40 // FUNCTION: SHH360 0x824d12b0
{
    formatter.XML_Attr("MinimumFOV", m_MinFOV);
    formatter.XML_Attr("MaximumFOV", m_MaxFOV);
    formatter.XML_Attr("SmoothTime", m_SmoothTime);
}





void TCamComConstrainFOV::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10474c90 // FUNCTION: SHH360 0x824c77f8
{
    Parent::Init(pOwner);

    m_min.Reset(m_MinFOV);
    m_max.Reset(m_MaxFOV);
    m_min.SetSmoothTime(m_SmoothTime);
    m_max.SetSmoothTime(m_SmoothTime);
}




void TCamComConstrainFOV::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10474d40 // FUNCTION: SHH360 0x824cb728
{
    modified.m_fov = MClamp(modified.m_fov, m_min.GetAndUpdate(modified.m_elapsed), m_max.GetAndUpdate(modified.m_elapsed));
}


void TCamComConstrainFOV::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10474e20 // FUNCTION: SHH360 0x824cfbe8
{

    dStrings.Add(TColorString(g_colorCyan, "    << CONSTRAIN FOV >>"));
    TString TempString("      Min:%.2f  Max:%.2f", m_min.GetCur(), m_max.GetCur());
    dStrings.Add(TColorString(TempString));
}

void TCamComConstrainFOV::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10474f60 // FUNCTION: SHH360 0x824c7860
{
    if (!pScriptMessage)
        return;

    MessageId = pScriptMessage->m_MessageId;
    switch (MessageId)
    {
    case SCRIPT_MESSAGE_SET_FOV:
        TDualFloatMessage* pMessage = static_cast<TDualFloatMessage*>(pScriptMessage);
        SetNewFOVLimits(pMessage->m_Value1, pMessage->m_Value2);
        break;
    }
}








TCamComControlOrientation::TCamComControlOrientation() // FUNCTION: SHH 0x10474fd0 // FUNCTION: SHH360 0x824c4ca8
{
    m_yawRate = 0.03f;
    m_pitchRate = 0.03f;
}


TCamComControlOrientation::~TCamComControlOrientation() // FUNCTION: SHH 0x10475010 // FUNCTION: SHH360 0x824c4d08
{
}

void TCamComControlOrientation::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10475030 // FUNCTION: SHH360 0x824c4d18
{
	pScriptDef->Prop_AddFlt("Yaw Rate", m_yawRate, 0, -1.0e38f, 1.0e38f)->SetHelpText("The rate that the yaw is affected by input");
	pScriptDef->Prop_AddFlt("Pitch Rate", m_pitchRate, 0, -1.0e38f, 1.0e38f)->SetHelpText("The rate that the pitch is affected by input");
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}













void TCamComControlOrientation::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x104750e0 // FUNCTION: SHH360 0x824d1320
{	formatter.XML_Attr("YawRate", m_yawRate); formatter.XML_Attr("PitchRate", m_pitchRate);
}
void TCamComControlOrientation::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10475120 // FUNCTION: SHH360 0x824c78d0
{	GCORE_PUSH_TIMER("CAMCOM_CONTROLORIENTATION_MODIFYCAMERADATA");
	TVector view = modified.m_pos - modified.m_foc;
	SpinViewAroundY(input.m_rotInput.x * m_yawRate, view);
	TVector pitchVec(0.0f, view.y, view.LengthHoriz());
	SpinViewAroundX(input.m_rotInput.y * m_pitchRate, pitchVec);
	float maxAngle = 15.0f;
	float maxY = pitchVec.Length() * sinf(maxAngle * 0.017453292f);
	if (pitchVec.y > maxY)
	{
		pitchVec.z = maxY / tanf(maxAngle * 0.017453292f);
		pitchVec.y = maxY;
	}
	else if (pitchVec.y < -maxY)
	{
		pitchVec.z = maxY / tanf(maxAngle * 0.017453292f);
		pitchVec.y = -maxY;
	}
	float scale = 1.0f;
	if (pitchVec.z != 0.0)
		scale = view.LengthHoriz() / pitchVec.z;
	view.x *= scale;
	view.z *= scale;
	view.y = pitchVec.y;
	modified.m_pos = modified.m_foc + view;










	GCORE_POP_TIMER();
}





void TCamComControlOrientation::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x104753b0 // FUNCTION: SHH360 0x824cfcc0
{
	dStrings.Add(TColorString(g_colorCyan, "    << CONTROL ORIENTATION >>"));

}


























TCamComControlPivot::TCamComControlPivot() : m_TargetPitch(0.0f), m_TargetYaw(0.0f), m_PitchSmooth(0.0f), m_YawSmooth(0.0f), m_yawRate(90.0f), m_pitchRate(90.0f), m_yawMax(30.0f), m_pitchMax(30.0f), m_yaw(0.0f), m_pitch(0.0f), m_AutoCenter(false) // FUNCTION: SHH 0x10475460 // FUNCTION: SHH360 0x824c4dc8
{
}


TCamComControlPivot::~TCamComControlPivot() // FUNCTION: SHH 0x10475530 // FUNCTION: SHH360 0x824c4e60
{
}

void TCamComControlPivot::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10475550 // FUNCTION: SHH360 0x824c4e70
{
	pScriptDef->Prop_AddFlt("Yaw Rate", m_yawRate, 0, 0.0f, 1.0e38f)->SetHelpText("The rate at which the user pivots the camera left and right in degrees per second (Mouse only).");
	pScriptDef->Prop_AddFlt("Pitch Rate", m_pitchRate, 0, 0.0f, 1.0e38f)->SetHelpText("The rate at which the user pivots the camera up and down in degrees per second (Mouse only).");
	pScriptDef->Prop_AddFlt("Yaw Max", m_yawMax, 0, 0.0f, 90.0f)->SetHelpText("The maxiumum amount of degrees from center the user can rotate the camera left and right.");
	pScriptDef->Prop_AddFlt("Pitch Max", m_pitchMax, 0, 0.0f, 90.0f)->SetHelpText("The maxiumum amount of degrees from center the user can rotate the camera up and down.");
	pScriptDef->Prop_AddBool("Auto Center", m_AutoCenter, 0)->SetHelpText("When TRUE this causes the camera to return to the default view.");
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}










































void TCamComControlPivot::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x104757f0 // FUNCTION: SHH360 0x824c7af8
{	GCORE_PUSH_TIMER("CAMCOM_CONTROLPIVOT_MODIFYCAMERADATA");

	TVector v = modified.m_foc - modified.m_pos;
	float elapsed = TGO::GetElapsedTimeThisFrame();

	if (m_AutoCenter && MAbs(input.m_rotInput.y) <= 0.001f && MAbs(input.m_rotInput.x) <= 0.001f)
	{
		if (m_TargetPitch > 0.0f)
			m_TargetPitch = MClamp(m_TargetPitch - m_pitchRate * elapsed, 0.0f, m_pitchMax);
		else if (m_TargetPitch < 0.0f)
			m_TargetPitch = MClamp(m_TargetPitch + m_pitchRate * elapsed, -m_pitchMax, 0.0f);

		if (m_TargetYaw > 0.0f)
			m_TargetYaw = MClamp(m_TargetYaw - m_yawRate * elapsed, 0.0f, m_yawMax);
		else if (m_TargetYaw < 0.0f)
			m_TargetYaw = MClamp(m_TargetYaw + m_yawRate * elapsed, -m_yawMax, 0.0f);
	}
	else
	{
		m_TargetPitch = MClamp(m_TargetPitch + input.m_rotInput.y * m_pitchRate * elapsed, -m_pitchMax, m_pitchMax);
		m_TargetYaw = MClamp(m_TargetYaw + input.m_rotInput.x * m_yawRate * elapsed, -m_yawMax, m_yawMax);
	}


	m_pitch = Smooth(m_pitch, m_TargetPitch, m_PitchSmooth, 0.1f, elapsed);
	m_yaw = Smooth(m_yaw, m_TargetYaw, m_YawSmooth, 0.1f, elapsed);

	SpinViewAroundX(-m_pitch * 0.017453292f, v);
	SpinViewAroundY(m_yaw * 0.017453292f, v);

	modified.m_foc = modified.m_pos + v;
	GCORE_POP_TIMER();
}



void TCamComControlPivot::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10475f80 // FUNCTION: SHH360 0x824cfd38
{
	dStrings.Add(TColorString(g_colorCyan, "    << CONTROL PIVOT >>"));
	dStrings.Add(TColorString(g_colorWhite, TString("      Yaw: %.3f Pitch: %.3f", m_yaw, m_pitch)));
	dStrings.Add(TColorString(g_colorWhite, TString("      Max Yaw: %.3f Max Pitch: %.3f", m_yawMax, m_pitchMax)));

	const TMatrix4& mat = m_pOwner->Mtx_GetWorld();

	float parentYaw = MATan(mat.rz.x, mat.rz.z) * 57.29578f;
	float parentPitch = MASin(mat.rz.y) * 57.29578f;

	dStrings.Add(TColorString(g_colorWhite, TString("      Parent Yaw: %.3f Parent Pitch: %.3f", parentYaw, parentPitch)));

	const TCamData& worldData = m_pOwner->GetCameraData();

	TRnd3DPrim::Sphere(worldData.m_foc, 2.0f, TRGBA(1.0f, 0.9f, 0.9f, 0.9f), 4, 4, false, false, -1);
	TRnd3DPrim::Sphere(worldData.m_pos, 2.0f, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), 4, 4, false, false, -1);

}














TCamComCollideGeometry::TCamComCollideGeometry() // FUNCTION: SHH 0x10476570 // FUNCTION: SHH360 0x824c4ff0
{
    m_IsColliding = false; m_traceRadius = 0.0f; m_t0to1 = 0.0f;
}

TCamComCollideGeometry::~TCamComCollideGeometry() // FUNCTION: SHH 0x104765c0 // FUNCTION: SHH360 0x824c5058
{
}
void TCamComCollideGeometry::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104765e0 // FUNCTION: SHH360 0x824c5068
{
	pScriptDef->Prop_AddFlt("Trace Radius", m_traceRadius, 0, -1.0e38f, 1.0e38f)->SetHelpText("The radius of the sphere to trace from focus to position");
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}














void TCamComCollideGeometry::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10476660 // FUNCTION: SHH360 0x824d1418
{    formatter.XML_Attr("TraceRadius", m_traceRadius); }
void TCamComCollideGeometry::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10476690 // FUNCTION: SHH360 0x824c7e08
{	GCORE_PUSH_TIMER("CAMCOM_COLLIDEGEOMETRY_MODIFYCAMERADATA");
	m_IsColliding = false;
	TCollision col;
	if (TGO::TestCollision_LineTrace(col, modified.m_foc, modified.m_pos, m_traceRadius, 0x6001c, 0, 0))
	{
		m_t0to1 = MathMax(0.01f, col.t);
		modified.m_pos = modified.m_foc + (modified.m_pos - modified.m_foc) * m_t0to1;
		m_IsColliding = true;
		m_wallNormal = col.normal;
	}

















	GCORE_POP_TIMER();
}





void TCamComCollideGeometry::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x104767f0 // FUNCTION: SHH360 0x824d0028
{

	dStrings.Add(TColorString(g_colorCyan, "    << COLLIDE GEOMETRY >>"));
	TString TempString("      TraceRadius:%.2f", m_traceRadius);
	dStrings.Add(TColorString(TempString));


	if (m_IsColliding) dStrings.Add(TColorString(g_colorCyan, TString("      Is Colliding: YES (t=%.3f)", m_t0to1)));
	else
		dStrings.Add(TColorString(g_colorCyan, TString("      Is Colliding: NO", m_t0to1)));

}










TCamComSmoothing::TCamComSmoothing() // FUNCTION: SHH 0x10476ae0 // FUNCTION: SHH360 0x824c9a28
{
	m_focusSmoothing = 0.15f;
	m_positionSmoothing = 0.15f;
	m_fovSmoothing = 0.15f;
}


TCamComSmoothing::~TCamComSmoothing() // FUNCTION: SHH 0x10476b70 // FUNCTION: SHH360 0x824c50a0
{
}

void TCamComSmoothing::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10476ba0 // FUNCTION: SHH360 0x824c50b0
{
	pScriptDef->Prop_AddFlt("Focus Smoothing", m_focusSmoothing, 0, 0.01f, 1.0f)->SetHelpText("0.0f - 1.0f. The lower the number the more latent and smooth the focal point updates.");
	pScriptDef->Prop_AddFlt("Position Smoothing", m_positionSmoothing, 0, 0.01f, 1.0f)->SetHelpText("0.0f - 1.0f. The lower the number the more latent and smooth the position updates.");
	pScriptDef->Prop_AddFlt("FOV Smoothing", m_fovSmoothing, 0, 0.01f, 1.0f)->SetHelpText("0.0f - 1.0f. The lower the number the more latent and smooth the FOV updates.");
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}













void TCamComSmoothing::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10476c80 // FUNCTION: SHH360 0x824c5188
{
    m_lastData = camData;
}
void TCamComSmoothing::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10476cb0 // FUNCTION: SHH360 0x824d1430
{	formatter.XML_Attr("FocusSmoothing", m_focusSmoothing);
	formatter.XML_Attr("PositionSmoothing", m_positionSmoothing);
	formatter.XML_Attr("FOVSmoothing", m_fovSmoothing);
}
void TCamComSmoothing::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10476d00 // FUNCTION: SHH360 0x824c7f70
{	GCORE_PUSH_TIMER("CAMCOM_SMOOTHING_MODIFYCAMERADATA");
	if (!bFirstTime)
	{	float elapsed = TGO::GetElapsedTimeThisFrame();
		float frameScale = elapsed / (1.0f / 60.0f);
		modified.m_foc = m_lastData.m_foc + (modified.m_foc - m_lastData.m_foc) * MathMin(0.5f, m_focusSmoothing * frameScale);
		modified.m_pos = m_lastData.m_pos + (modified.m_pos - m_lastData.m_pos) * MathMin(0.5f, m_positionSmoothing * frameScale);
		modified.m_fov = m_lastData.m_fov + (modified.m_fov - m_lastData.m_fov) * MathMin(0.5f, m_fovSmoothing * frameScale);
	}
	m_lastData = modified;


	GCORE_POP_TIMER();
}


void TCamComSmoothing::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10476fa0 // FUNCTION: SHH360 0x824d0188
{

	dStrings.Add(TColorString(g_colorCyan, "    << SMOOTHING >>"));
	TString TempString("      Focus:%.2f  Position:%.2f  FOV:%.2f", m_focusSmoothing, m_positionSmoothing, m_fovSmoothing);
	dStrings.Add(TColorString(TempString));

}










TCamComFraming::TCamComFraming() // FUNCTION: SHH 0x104770e0 // FUNCTION: SHH360 0x824c51b0
{

	m_focusList = 0;
	m_frameSize = 0.7f;
	m_distVsFov = 0.5f;
	m_defaultFov = 45.0f;
}

TCamComFraming::~TCamComFraming() // FUNCTION: SHH 0x10477140 // FUNCTION: SHH360 0x824c5228
{
}
void TCamComFraming::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10477160 // FUNCTION: SHH360 0x824cb7a0
{	TCameraControlComponentBase::Init(pOwner);
	TArray<TCameraControlComponentBase*> dList;
	if (pOwner->GetComponents(1, dList)) m_focusList = rtti_cast<TCamComPrimaryFocusList>(dList[0]);
	ASSERTMSG(m_focusList != NULL, TErrorString("Error in Camera Control Component 'Framing'. There must be a 'Focus Primary' component higher in the component list."));
}
void TCamComFraming::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10477270 // FUNCTION: SHH360 0x824c5238
{
	pScriptDef->Prop_AddFlt("Distance vs. FOV", m_distVsFov, 0, 0.0f, 1.0f)->SetHelpText("Ratio to adjust either distance or FOV in order to frame objects. 1.0f = just use distance, 0.0f = just use FOV, in between uses portion of both.");
	pScriptDef->Prop_AddFlt("Default FOV", m_defaultFov, 0, 5.0f, 170.0f)->SetHelpText("The default FOV to base calculations upon.");
	pScriptDef->Prop_AddFlt("Frame Size", m_frameSize, 0, 0.01f, 1.0e38f)->SetHelpText("How large the framing bounds are relative to the screen. 1.0f = full screen (more zoomed in), 0.5f = half screen (more zoomed out)");
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}


















void TCamComFraming::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10477360 // FUNCTION: SHH360 0x824d14a0
{
	formatter.XML_Attr("DistanceVsFOV", m_distVsFov);
	formatter.XML_Attr("DefaultFOV", m_defaultFov);
	formatter.XML_Attr("FrameSize", m_frameSize);
}
void TCamComFraming::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x104773b0 // FUNCTION: SHH360 0x824c9c88
{	GCORE_PUSH_TIMER("CAMCOM_FRAMING_MODIFYCAMERADATA");
	float minAngle = 0.0f;
	float maxAngle = 0.0f;
	TVector look = modified.m_foc - modified.m_pos;
	TArray<TPrimaryFocus>& dList = m_focusList->m_dFocusList;
	float angle;
	for (int i = 0, n = dList.Length(); i < n; ++i)
	{
		TPrimaryFocus& focus = dList[i];
		if (focus.IsActive())
		{
			TVector v;
			focus.GetFocalPoint(v);
			angle = GetVectorAngleOnPlane(look, v - modified.m_pos, TVector(0.0f, 1.0f, 0.0f));
			if (angle < minAngle)
				minAngle = angle;
			else if (angle > maxAngle)
				maxAngle = angle;
		}
	}
	angle = minAngle + (maxAngle - minAngle) * 0.5f;
	SpinViewAroundY(-angle, look);
	modified.m_foc = modified.m_pos + look;
	float radius = m_focusList ? m_focusList->GetRadius() : 0.0f;
	if (radius == 0.0f)
		radius = 20.0f;
#ifdef _XBOX
	radius = (1.0f / m_frameSize) * radius;
#else
	radius *= 1.0f / m_frameSize;
#endif
	TVector dir = modified.m_pos - modified.m_foc;
	float dist = dir.Length();
	if (dist > 0.0f)
	{
		float desiredDist = radius / tanf(m_defaultFov * (0.5f * 0.017453292f));
		float newDist = dist + (desiredDist - dist) * m_distVsFov;
		float newFov = MATan(newDist, radius) * (2.0f * 57.29578f);
		dir /= dist;
		modified.m_pos = modified.m_foc + dir * newDist;
		modified.m_fov = newFov;
	}









	GCORE_POP_TIMER();
}
void TCamComCollideGeometry::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) { TCameraControlComponentBase::SlayEd_QueryDrawInfo(dList, pOwner); } // FUNCTION: SHH 0x10476640
void TCamComSmoothing::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) { TCameraControlComponentBase::SlayEd_QueryDrawInfo(dList, pOwner); } // FUNCTION: SHH 0x10476c60
void TCamComFraming::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10477860 // FUNCTION: SHH360 0x824d0268
{

	dStrings.Add(TColorString(g_colorCyan, "    << FRAMING >>"));
	TString TempString("      Frame Size:%.2f  Def FOV:%.2f  DistVsFOV:%.2f", m_frameSize, m_defaultFov, m_distVsFov);
	dStrings.Add(TColorString(TempString));

}









TCamComBlending::TCamComBlending() // FUNCTION: SHH 0x104779a0 // FUNCTION: SHH360 0x824cc360
{
}
TCamComBlending::~TCamComBlending() // FUNCTION: SHH 0x10477a00 // FUNCTION: SHH360 0x824cc530
{
}
void TCamComBlending::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10477a60 // FUNCTION: SHH360 0x824d18d0
{	pScriptDef->Prop_AddGrpList_("Blenders", m_dBlenderList, 8, 0, __FILE__, __LINE__)->SetHelpText("A list of blenders that effect universal or single camera specific ways of blending between cameras.");
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}

















void TCamComBlending::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10477ae0 // FUNCTION: SHH360 0x824d2de0
{
	enum { MAX_CAMERA_BLENDERS = 6 };

	m_dBlenderList.SetAllocLength(MAX_CAMERA_BLENDERS);

	formatter.XML_ElementList("BlenderList", m_dBlenderList, MAX_CAMERA_BLENDERS);
}


void TCamComBlending::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10477b30 // FUNCTION: SHH360 0x824c5308
{
}

void TCamComBlending::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10477b40 // FUNCTION: SHH360 0x824d0348
{
	dStrings.Add(TColorString(g_colorCyan, "    << BLENDING >>"));
}
void TCamComBlending::FindBestBlender(ICameraControl* from, ICameraControl* to, int& bestScore, TCameraControlBlenderData** bestBlender) // FUNCTION: SHH 0x10477bf0 // FUNCTION: SHH360 0x824cb8f8
{
	for (int i = 0, nBlenders = m_dBlenderList.Length(); i < nBlenders; ++i)
	{
		int score = m_dBlenderList[i].ScoreBlender(m_pOwner, from, to);

		if (score >= bestScore)
		{
			bestScore = score;
			*bestBlender = &m_dBlenderList[i];
		}
	}
}









TCamComLookAhead::TCamComLookAhead() // FUNCTION: SHH 0x10477c80 // FUNCTION: SHH360 0x824c5310
{
	m_lookAngle = 30.0f;
	m_relDot = 0.0f;
	m_accel = 0.0f;
	m_objectPoint = 0;
	m_minPlayerVelocity = 20.0f;
}


TCamComLookAhead::~TCamComLookAhead() // FUNCTION: SHH 0x10477cf0 // FUNCTION: SHH360 0x824c5390
{
}
void TCamComLookAhead::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10477d10 // FUNCTION: SHH360 0x824cb9e8
{	TCameraControlComponentBase::Init(pOwner);
	TArray<TCameraControlComponentBase*> dList;
	if (pOwner->GetComponents(1, dList))
	{	TCamComPrimaryFocusList* pFocusList = rtti_cast<TCamComPrimaryFocusList>(dList[0]);
		m_objectPoint = pFocusList->GetPrimaryFocusPoint();
	}
	ASSERTMSG(m_objectPoint != NULL, TErrorString("Error in Camera Control Component 'Look Ahead'. There must be a 'Focus Primary' component higher in the component list that contains an object to focus on."));
}
void TCamComLookAhead::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10477e20 // FUNCTION: SHH360 0x824c53a0
{
	pScriptDef->Prop_AddFlt("Look Angle", m_lookAngle, 0, 0.0f, 1.0e38f)->SetHelpText("Number of degrees to look ahead of focal object (usually player) when facing fully left or right.");
	pScriptDef->Prop_AddFlt("Min Player Velocity", m_minPlayerVelocity, 0, 0.0f, 1.0e38f)->SetHelpText("The minimum velocity (units moved per second) the player must have to continue interpolation. If the player is moving slower than this the look ahead will stop interpolating. A value of zero means interpolation is always active.");
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}



















void TCamComLookAhead::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10477ed0 // FUNCTION: SHH360 0x824d1510
{
    formatter.XML_Attr("LookAngle", m_lookAngle);
}
void TCamComLookAhead::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10477f00 // FUNCTION: SHH360 0x824c5450
{
    m_accel = 0.0f;
    m_relDot = 0.0f;
}

void TCamComLookAhead::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10477f30 // STUB: SHH360 0x824c9fc8
{	GCORE_PUSH_TIMER("CAMCOM_LOOKAHEAD_MODIFYCAMERADATA");


	IObject* pObj = m_objectPoint->GetObject();
	if (pObj)
	{


		TVector focus;
		m_objectPoint->GetPoint(focus);




		TVector toFocus = focus - modified.m_pos;
		toFocus.y = 0.0f;
		float dist = toFocus.LengthHoriz();
		toFocus /= dist;
		TVector right = g_vY % toFocus;
		TVector objForward = pObj->Mtx_GetWorld().rz;
		float target = m_relDot;
		if (pObj->GetInstantanousVelocity().LengthHorizSquared() > MSqr(m_minPlayerVelocity))
		{
			float relDot = toFocus ^ objForward;
			target = 1.0f - MAbs(relDot);
			if ((objForward ^ right) < 0.0f)
				target *= -1.0f;
		}
		m_relDot = Smooth(m_relDot, target, m_accel, 1.0f, modified.m_elapsed);
		float offset = dist * tanf(m_lookAngle * 0.017453292f);
		offset *= m_relDot;
		right *= offset;
		modified.m_foc += right;
	}




	GCORE_POP_TIMER();
}



void TCamComLookAhead::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x104782f0 // FUNCTION: SHH360 0x824d03c0
{

	dStrings.Add(TColorString(g_colorCyan, "    << LOOK AHEAD >>"));
	TString TempString("      Angle:%.2f  Min Player Vel:%.2f", m_lookAngle, m_minPlayerVelocity);
	dStrings.Add(TColorString(TempString));

}




TCamComFirstPerson::TCamComFirstPerson() // FUNCTION: SHH 0x10478420 // FUNCTION: SHH360 0x824cbb40
{
}








TCamComFirstPerson::~TCamComFirstPerson() // FUNCTION: SHH 0x10478480 // FUNCTION: SHH360 0x824ca1c8
{
}

void TCamComFirstPerson::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x104784b0 // FUNCTION: SHH360 0x824cbd98
{
    TCameraControlComponentBase::Init(pOwner);
    m_Focus.Init();
}
void TCamComFirstPerson::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104784e0 // FUNCTION: SHH360 0x824d2308
{
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
	pScriptDef->Prop_AddGrp_("Focus Object", m_Focus, 0, __FILE__, __LINE__)->SetHelpText("A focal object.");
}












void TCamComFirstPerson::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x104785a0 // FUNCTION: SHH360 0x824d3940
{
    formatter.XML_Element("Focus", m_Focus, 0, "id");
}



void TCamComFirstPerson::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x104785e0 // FUNCTION: SHH360 0x824c5468
{
}


void TCamComFirstPerson::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x104785f0 // FUNCTION: SHH360 0x824cbda8
{
	GCORE_PUSH_TIMER("CAMCOM_FIRSTPERSON_MODIFYCAMERADATA");

	m_Focus.Update(0);

	m_Focus.GetFocalPoint(modified.m_pos);

	IObject* pObject = m_Focus.m_point.GetObject();

	modified.m_foc = modified.m_pos + pObject->Mtx_GetWorld().rz * 5.0f;

	GCORE_POP_TIMER();
}

void TCamComControlOrientation::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x104750c0
{
    TCameraControlComponentBase::SlayEd_QueryDrawInfo(dList, pOwner);
}

void TCamComControlPivot::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x10475670
{
    TCameraControlComponentBase::SlayEd_QueryDrawInfo(dList, pOwner);
}

void TCamComControlPivot::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10475690 // FUNCTION: SHH360 0x824d1380
{
	formatter.XML_Attr("YawRate", m_yawRate);
	formatter.XML_Attr("PitchRate", m_pitchRate);
	formatter.XML_Attr("YawMax", m_yawMax);
	formatter.XML_Attr("PitchMax", m_pitchMax);
	formatter.XML_Attr("Auto Center", m_AutoCenter);
}

void TCamComControlPivot::Trigger() // FUNCTION: SHH 0x10475710 // FUNCTION: SHH360 0x824c4fa0
{
	m_yaw = 0.0f;
	m_pitch = 0.0f;
	m_TargetPitch = 0.0f;
	m_TargetYaw = 0.0f;
	m_PitchSmooth = 0.0f;
	m_YawSmooth = 0.0f;
}

void TCamComControlPivot::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10475780 // FUNCTION: SHH360 0x824c4fc8
{
	m_yaw = 0.0f;
	m_pitch = 0.0f;
	m_TargetPitch = 0.0f;
	m_TargetYaw = 0.0f;
	m_PitchSmooth = 0.0f;
	m_YawSmooth = 0.0f;
}
TCamData::TCamData() // FUNCTION: SHH 0x10478870 // FUNCTION: SHH360 0x824c82f0
{
	m_pos.Zero();
	m_foc.Set(0.0f, 0.0f, 1.0f);
	m_roll = 0.0f;
	m_fov = 45.0f;
}
TString TCamData::GetDebugString() // FUNCTION: SHH 0x104789d0 // FUNCTION: SHH360 0x824c8370
{	return TString("POS:<%.2f %.2f %.2f>  FOC:<%.2f %.2f %.2f>  Dist:%.2f  FOV:%.2f", m_pos.x, m_pos.y, m_pos.z, m_foc.x, m_foc.y, m_foc.z, (m_pos - m_foc).Length(), m_fov);
}

void TCamComFraming::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x10477340
{
    TCameraControlComponentBase::SlayEd_QueryDrawInfo(dList, pOwner);
}

void TCamComBlending::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x10477ac0
{
    TCameraControlComponentBase::SlayEd_QueryDrawInfo(dList, pOwner);
}

void TCamComLookAhead::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x10477eb0
{
    TCameraControlComponentBase::SlayEd_QueryDrawInfo(dList, pOwner);
}

void TCamComFirstPerson::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x10478580
{
    TCameraControlComponentBase::SlayEd_QueryDrawInfo(dList, pOwner);
}
void TPropVector::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10478b60 // FUNCTION: SHH360 0x824c5488
{
	pScriptDef->Prop_AddFlt("X", m_v.x, 0, -1.0e38f, 1.0e38f)->SetHelpText("The X component (left (-x) to right (+x))");
	pScriptDef->Prop_AddFlt("Y", m_v.y, 0, -1.0e38f, 1.0e38f)->SetHelpText("The Y component (down (-y) to up (+y))");
	pScriptDef->Prop_AddFlt("Z", m_v.z, 0, -1.0e38f, 1.0e38f)->SetHelpText("The Z component (back (-z) to front (+z))");
}
TString TPropVector::GetDebugString() // FUNCTION: SHH 0x10478c20 // FUNCTION: SHH360 0x824c5560
{
	return TString("<X:%.2f Y:%.2f Z:%.2f>", m_v.x, m_v.y, m_v.z);
}














TPropVector::TPropVector() // FUNCTION: SHH 0x10478b20 // FUNCTION: SHH360 0x824c5470
	: m_v(0.0f, 0.0f, 0.0f)
{
}
TObjectPoint::TObjectPoint() // FUNCTION: SHH 0x10478c90 // FUNCTION: SHH360 0x824c8438
{	m_bUsePlayer = true;
	m_pObject = static_cast<IObject*>(0);
	m_objId = 0;
	m_objectOrWorldRelative = 0;
	m_bInitializedObjects = false;
}

void TObjectPoint::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10478e10 // FUNCTION: SHH360 0x824d0510
{
	pScriptDef->Prop_AddBool("Use Player?", m_bUsePlayer, 0)->SetHelpText("Set the player as the object. Either this or 'object' must be set.");
	pScriptDef->Prop_AddInstPtr("Object", m_pObject, 0)->SetHelpText("Set this to use a world object or character. If the object is a IPointSpawnPlayer (or derivative) the spawned player is used. Either this or 'Use Player' must be set.");
	pScriptDef->Prop_AddGrp_("Offset", m_offset, 0, __FILE__, __LINE__)->SetHelpText("Offset from objects origin to required point in space");
	pScriptDef->Prop_AddDrp("Offset Type", m_objectOrWorldRelative, 0, g_pOffsetType, 2)->SetHelpText("Whether offset is relative to the object or the world");
}




void TObjectPoint::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10478f20 // FUNCTION: SHH360 0x824d20a8
{
	formatter.XML_Attr("UsePlayer", m_bUsePlayer);
	formatter.XML_Element("Offset", m_offset.m_v);

	if (formatter.XML_IsReading())
	{
		TString OffsetType;
		formatter.XML_Attr("OffsetType", OffsetType);

		for (int i = 0; g_pOffsetType[i]; ++i)
		{
			if (!StrICmp(g_pOffsetType[i], OffsetType.GetBufPtr()))
			{
				m_objectOrWorldRelative = i;
				break;
			}
		}
	}
	else
	{
		TString OffsetType(g_pOffsetType[m_objectOrWorldRelative]);
		formatter.XML_Attr("OffsetType", OffsetType);
	}


}



bool TObjectPoint::Init() // FUNCTION: SHH 0x10479060 // FUNCTION: SHH360 0x824ca1d8
{
	if (m_bUsePlayer)
		m_pObject = TGO::GetPlayer();

	if (m_pObject != NULL)
		m_objId = m_pObject->GetID();

	return m_objId != 0;
}



void TObjectPoint::InitObjects() // FUNCTION: SHH 0x10479110 // FUNCTION: SHH360 0x824ca270
{
	IObject* pObject = GetObject();
	IPointSpawnPlayer* pSpawnPlayer = rtti_cast<IPointSpawnPlayer>(pObject);

	if (pSpawnPlayer)
	{
		m_pObject = (IObject*)pSpawnPlayer->GetPlayer(); // X360 _d expands operator=(T*) here (rhs copied to an IInstance*), not operator=<ICharacter>
		m_objId = m_pObject->GetID();
	}
}

bool TObjectPoint::Update() // FUNCTION: SHH 0x104791c0 // FUNCTION: SHH360 0x824ca348
{
	if (!m_bInitializedObjects)
	{
		InitObjects();
		m_bInitializedObjects = true;
	}

	IObject* pObj = GetObject();
	if (pObj && !pObj->Ghosted())
	{
		TVector origin;
		origin = pObj->Mtx_GetPosition();
		TVector offset = m_offset.Get();
		if (m_objectOrWorldRelative == 0)
			offset = reinterpret_cast<const TMatrix3&>(pObj->Mtx_GetWorld()) * offset;
		m_sphere.center = origin + offset;
		bool bGetBound = true;
		IObject* pBoundObj = pObj;
		if (bGetBound)
		{
			TGO::GetBoundBox(pObj, m_box);
			m_sphere.radius = m_box.GetRadius();
		}
		return true;
	}
	return false;
}



































TString TObjectPoint::GetDebugString() // FUNCTION: SHH 0x10479410 // FUNCTION: SHH360 0x824ca4f8
{




	return TString("Obj:'%s' Type:'%s' Off:%s", m_bUsePlayer ? "PLAYER" : (m_pObject ? *m_pObject->m_instanceName.ToString() : "NULL"), g_pOffsetType[m_objectOrWorldRelative], *m_offset.GetDebugString());

}























void TPrimaryFocus::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104795d0 // FUNCTION: SHH360 0x824d1900
{
	pScriptDef->Prop_AddGrp_("Focal Point", m_point, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddFlt("Reject Distance", m_rejectDistance, 0, 0.0f, 1e38f)->SetHelpText("The maximum distance this focal point can get from the primary focal point ('Focus Object 0') before releasing (0.0f = never release)");
	pScriptDef->Prop_AddFlt("Clamp Distance", m_clampDistance, 0, 0.0f, 1e38f)->SetHelpText("The maximum distance this focal point can get from the primary focal point ('Focus Object 0') before clamping (0.0f = never clamp)");
}








IObject* TObjectPoint::GetObject() // FUNCTION: SHH 0x10479550 // FUNCTION: SHH360 0x824c55c0
{
	return m_bUsePlayer ? TGO::GetPlayer() : TGO::GetObject(m_objId, false);
}







TPrimaryFocus::TPrimaryFocus() // FUNCTION: SHH 0x10479590 // FUNCTION: SHH360 0x824c84b8
{
	m_bActive = false;
	m_rejectDistance = 0.0f;
	m_clampDistance = 0.0f;
}













void TPrimaryFocus::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x104796c0 // FUNCTION: SHH360 0x824d2cb8
{
	formatter.XML_Element("FocalPoint", m_point, 0, "id");
	formatter.XML_Attr("RejectDistance", m_rejectDistance);
	formatter.XML_Attr("ClampDistance", m_clampDistance);
}



bool TPrimaryFocus::Init() // FUNCTION: SHH 0x10479710 // FUNCTION: SHH360 0x824ca5f0
{
    return m_point.Init();
}
void TPrimaryFocus::Update(TVector* center) // FUNCTION: SHH 0x10479730 // FUNCTION: SHH360 0x824ca5f8
{	m_bActive = m_point.Update();
	if (m_bActive)
	{	m_point.GetPoint(m_focalPoint);
		if (center)
		{	TVector diff = m_focalPoint - *center;
			float dist = diff.Length();
			if (m_clampDistance != 0.0 && dist > m_clampDistance)
				m_focalPoint = *center + diff * (m_clampDistance / dist);
			if (m_rejectDistance != 0.0)
			{	float rejectDist = m_rejectDistance;
				if (m_bActive) rejectDist *= 1.1f;
				m_bActive = (rejectDist > dist);
			}
		}
	}
}
TString TPrimaryFocus::GetDebugString() // FUNCTION: SHH 0x10479910 // FUNCTION: SHH360 0x824ca730
{
    return TString("%s Reject:%.2f Clamp:%.2f <%s>", m_bActive ? "[X]" : "[ ]", m_rejectDistance, m_clampDistance, *m_point.GetDebugString());
}

// GLOBAL: SHH 0x118e4ae0
const char* g_pDescBounds[6] = { "Point", "Cylinder", "Sphere", "Box", "Plane", 0 };
// GLOBAL: SHH 0x118e4af8
const char* g_pDescBlendDir[4] = { "In", "Out", "In and Out", 0 };

























void THelperBound::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10479a70 // FUNCTION: SHH360 0x824c5618
{
	pScriptDef->Prop_AddFlt("Radius", m_radius, 0, 1.0f, 1e38f)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddFlt("Height", m_height, 0, 1.0f, 1e38f)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddFlt("Width", m_width, 0, 1.0f, 1e38f)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddFlt("Length", m_length, 0, 1.0f, 1e38f)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddDrp("Bound Type", reinterpret_cast<unsigned int&>(m_type), 0, g_pDescBounds, 5)->SetHelpText("Determines what geometry to use as the bounding area.")->nSlayEdPropType = 2;
}









THelperBound::THelperBound() // FUNCTION: SHH 0x104799e0 // FUNCTION: SHH360 0x824c55e0
{
	m_radius = 16.0f;
	m_height = 64.0f;
	m_width = 64.0f;
	m_length = 64.0f;
	m_type = HB_POINT;
	m_pOwner = 0;
}


void THelperBound::Init(IObject* pOwner) // FUNCTION: SHH 0x10479a50 // FUNCTION: SHH360 0x824c5610
{
    m_pOwner = pOwner;
}























bool THelperBound::ContainsPoint(const TVector& v) const // FUNCTION: SHH 0x1047a1c0 // FUNCTION: SHH360 0x824c5750
{
	switch (m_type)
	{
	case HB_CYLINDER:
		return v.y >= 0.0f && v.y <= m_height && v.LengthHorizSquared() <= static_cast<float>(m_radius * m_radius);
	case HB_SPHERE:
		return v.LengthSquared() <= m_radius * m_radius;
	case HB_BOX:
		{
			float halfLength = m_length * 0.5f;
			float halfWidth = m_width * 0.5f;


			return v.y >= 0.0f && v.y <= m_height && v.x >= -halfLength && v.x <= halfLength && v.z >= -halfWidth && v.z <= halfWidth;
		}
	}
	return false;
}


void THelperBound::ConstrainPoint(TVector& pos, TVector* foc) // FUNCTION: SHH 0x1047a3a0 // FUNCTION: SHH360 0x824c8540
{	const TMatrix4& mat = m_pOwner->Mtx_GetWorld();
	TVector newPos;
	switch (m_type)
	{
	case HB_POINT:
		newPos = mat.rl;
		break;
	case HB_CYLINDER:
	{
		TVector v = pos - mat.rl;
		v.y = 0.0f;
		float dist = v.LengthHoriz();
		if (dist > m_radius)
		{
			v.Normalize();
			newPos = mat.rl + v * m_radius;
		}
		newPos.y = MClamp(pos.y, mat.rl.y, mat.rl.y + m_height);
		break;
	}
	case HB_SPHERE:
	{
		TVector v = pos - mat.rl;
		float dist = v.Length();
		if (dist > m_radius)
		{
			v.Normalize();
			newPos = mat.rl + v * m_radius;
		}
		break;
	}
	case HB_BOX:
	{
		TVector v = pos - mat.rl;
		const TMatrix3* pMat3 = mat.Get_Matrix3();
		TMatrix3 mat3Inverse;
		Matrix3Inverse(&mat3Inverse, pMat3);
		v = mat3Inverse * v;
		v.x = MClamp(v.x, m_length * -0.5f, m_length * 0.5f);
		v.y = MClamp(v.y, 0.0f, m_height);
		v.z = MClamp(v.z, m_width * -0.5f, m_width * 0.5f);
		v = (*pMat3) * v;
		newPos = mat.rl + v;
		break;
	}
	case HB_PLANE:
	{
		TVector v = pos - mat.rl;
		const TMatrix3* pMat3 = mat.Get_Matrix3();
		TMatrix3 mat3Inverse;
		Matrix3Inverse(&mat3Inverse, pMat3);
		v = mat3Inverse * v;
		v.x = MClamp(v.x, m_length * -0.5f, m_length * 0.5f);
		v.y = 0.0f;
		v.z = MClamp(v.z, m_width * -0.5f, m_width * 0.5f);
		v = (*pMat3) * v;
		newPos = mat.rl + v;
		break;
	}
	}
	pos = newPos; }









TString THelperBound::GetDebugString() // FUNCTION: SHH 0x1047ad60 // FUNCTION: SHH360 0x824c5858
{	return TString("'%s' Rad:%.2f Height:%.2f Wid:%.2f Len:%.2f", g_pDescBounds[m_type], m_radius, m_height, m_width, m_length);
}












void TControlInput::Interpolate(TControlInput& to, float t) // FUNCTION: SHH 0x1047ae80 // FUNCTION: SHH360 0x824ca7b8
{
#ifdef _XBOX
    m_moveInput = TGO::InterpolateArbitrary(m_moveInput, to.m_moveInput, t);
#else
    TVector moveInput = m_moveInput * (1.0 - t) + to.m_moveInput * t;
    m_moveInput = moveInput;
#endif
    m_rotInput = TGO::InterpolateArbitrary(m_rotInput, to.m_rotInput, t);
    m_fovZoom = TGO::InterpolateArbitrary(m_fovZoom, to.m_fovZoom, t);
}

void TControlInput::GetInput(float smooth) // FUNCTION: SHH 0x1047af70 // FUNCTION: SHH360 0x824ca898
{
	TControlInput input;
#ifdef _XBOX
	TGO::GetCameraManager()->GetCameraInput(m_bUsingMouse, input.m_moveInput, input.m_rotInput, input.m_fovZoom, false, !TGO::InTimeFreezeMode(), INPUT_STREAM_INVALID);
#else
	TGO::GetCameraManager()->GetCameraInput(m_bUsingMouse, input.m_moveInput, input.m_rotInput, input.m_fovZoom, false, !TGO::InTimeFreezeMode(), INPUT_STREAM_COUNT);
#endif
	MathRange(smooth, 0.001f, 1.0f); // Original quirk (R36): the clamp result is discarded.
	Interpolate(input, smooth);
}






TControlInput::TControlInput() // FUNCTION: SHH 0x1047ade0 // FUNCTION: SHH360 0x824c58d8
{
	m_bUsingMouse = false;
	m_moveInput.Zero();
	m_rotInput.Set(0.0f, 0.0f);
	m_fovZoom.Set(0.0f, 0.0f);
}










TActiveCameraControl::TActiveCameraControl() // FUNCTION: SHH 0x1047b040 // FUNCTION: SHH360 0x824c8a10
{
    m_weight = 1.0f;
    m_camera = 0;
}


TActiveCameraControl::TActiveCameraControl(ICameraControl* pCamera) // FUNCTION: SHH 0x1047b080 // FUNCTION: SHH360 0x824c8aa0
{
    m_weight = 1.0f;
    m_camera = pCamera;
}







void TCameraControlBlender::Tick(float elapsed) // FUNCTION: SHH 0x1047b0c0 // FUNCTION: SHH360 0x824c5908
{	m_elapsed += elapsed;
	if (m_elapsed > m_time.GetDuration() || m_time.GetType() == ITP_NONE) m_bActive = false;
}
void TCameraControlBlender::Set(TInterpTime& time, ICameraControl* from, ICameraControl* to, TCamData& current) // FUNCTION: SHH 0x1047b130 // FUNCTION: SHH360 0x824c5938
{	m_bCacheActive = m_bActive && m_elapsed != 0.0;
	if (m_bCacheActive) m_cache = current;
	m_time = time; m_from = from; m_to = to;
	m_bActive = m_bCacheActive || m_time.GetType() != ITP_NONE;
	m_elapsed = 0.0f;
}
void TCameraControlBlender::GetData(TCamData& data) // FUNCTION: SHH 0x1047b200 // FUNCTION: SHH360 0x824c59d8
{	float t = m_time.Get(m_elapsed);
	if (m_bCacheActive) m_cache.Interp(m_to->GetCameraData(), t, data);
	else m_from->GetCameraData().Interp(m_to->GetCameraData(), t, data);
}
inline TCameraControlBlenderData::TCameraControlBlenderData() // FUNCTION: SHH 0x10483f90 // FUNCTION: SHH360 0x824c6558
{	m_dir = BLEND_INANDOUT; m_specificCamera = static_cast<ICameraControl*>(0);
	m_bScoreBoost = false; m_specificCameraName.Empty();
}
void TCameraControlBlenderData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1047b290 // FUNCTION: SHH360 0x824d05d8
{	pScriptDef->Prop_AddBool("Priority over next camera", m_bScoreBoost, 0)->SetHelpText("This blender will take priority over the blending of the next camera.");
	pScriptDef->Prop_AddDrp("Direction", reinterpret_cast<unsigned int&>(m_dir), 0, g_pDescBlendDir, 3)->SetHelpText("Whether this blend data applies when tweening in, or out, or both to this camera control object");
	pScriptDef->Prop_AddInstPtr("Specific Camera", m_specificCamera, 0)->SetHelpText("Only use this blend when tweening to or from a *specific* other camera. If not set, this blend data will appply to *any* camera control object");
	m_interpTime.Prop_Serialize(pScriptDef);
	pScriptDef->Prop_AddGrp_("Effect", m_effectData, 0, __FILE__, __LINE__)->SetHelpText("A fullscreen effect to use during blend transition");
}
void TCameraControlBlenderData::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1047b3b0 // FUNCTION: SHH360 0x824d2330
{	if (formatter.XML_IsReading())
	{	TString BlendString;
		formatter.XML_Attr("BlendInOrOutOrBoth", BlendString);
		for (int i = 0; g_pDescBlendDir[i] != 0; ++i)
		{	if (!StrICmp(BlendString.GetBufPtr(), g_pDescBlendDir[i]))
				reinterpret_cast<unsigned int&>(m_dir) = i;
		}
	}
	else
	{	TString BlendString(g_pDescBlendDir[m_dir]);
		formatter.XML_Attr("BlendInOrOutOrBoth", BlendString);
	}
	formatter.XML_Element("InterpolationTime", m_interpTime, 0, "id");
	formatter.XML_Element("EffectData", m_effectData, 0, "id");
	formatter.XML_Attr("TakePriority", m_bScoreBoost);
	formatter.XML_Attr("SpecificCameraName", m_specificCameraName);
}















TString TCameraControlBlenderData::GetDebugString() // FUNCTION: SHH 0x1047b520 // FUNCTION: SHH360 0x824ca940
{




	return TString("Dir:'%s'  Specific:'%s'  Dur:%.2f  Type:'%s'", g_pDescBlendDir[m_dir], m_specificCamera ? m_specificCamera->GetName() : "NULL", m_interpTime.GetDuration(), g_pInterpModes[m_interpTime.GetType()]);

}


int TCameraControlBlenderData::ScoreBlender(ICameraControl* owner, ICameraControl* from, ICameraControl* to) // FUNCTION: SHH 0x1047b5d0 // FUNCTION: SHH360 0x824ca9e8
{
	int score = -1;

	if (!m_specificCameraName.IsEmpty() && !m_specificCamera)
	{
		m_specificCamera = TGO::GetCameraManager()->FindDefaultCamera(*m_specificCameraName);
		m_specificCameraName.Empty();
	}

	if (owner == from)
	{
		if (m_dir == BLEND_OUT || m_dir == BLEND_INANDOUT)
			if (m_specificCamera == to)
				score = 3;
#ifdef _XBOX
			else if (m_specificCamera == 0)
#else
			else if (!m_specificCamera)
#endif
				score = 1;

		if (m_bScoreBoost)
			score += 4;
	}
	else
	{
		if (m_dir == BLEND_IN || m_dir == BLEND_INANDOUT)

			if (m_specificCamera == from)
				score = 4;
#ifdef _XBOX
			else if (m_specificCamera == 0)
#else
			else if (!m_specificCamera)
#endif
				score = 2;
	}



	return score;
}


















void TFullscreenEffect::Set(TFullscreenEffectData& effect) // FUNCTION: SHH 0x1047b7e0 // FUNCTION: SHH360 0x824c8b58
{
	m_data.Toggle(false);
	m_elapsed = 0.0f;
	m_data = effect;
	m_bActive = m_data.Toggle(true);
}












void TFullscreenEffect::Tick(float elapsed) // FUNCTION: SHH 0x1047b780 // FUNCTION: SHH360 0x824c8b28
{
	if (m_bActive)
	{
		m_elapsed += elapsed;
		if (m_elapsed > m_data.m_duration)
		{
			m_data.Toggle(false);
			m_bActive = false;
		}
	}
}


void TFullscreenEffectData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1047b860 // FUNCTION: SHH360 0x824c5aa8
{
	pScriptDef->Prop_AddDrp("Type", reinterpret_cast<unsigned int&>(m_type), 0, g_pDescFullscreenEffectType, 5)->SetHelpText("The type of effect to use");
	pScriptDef->Prop_AddDrp("Wipe Direction", reinterpret_cast<unsigned int&>(m_dir), 0, g_pDescWipeDirection, 4)->SetHelpText("The direction of the wipe if using the wipe effect");
	pScriptDef->Prop_AddStr("Effect Name", m_EffectName, 0)->SetHelpText("The name of the effect to use for radial blurs or sequences.");
}




void TFullscreenEffectData::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1047b900 // FUNCTION: SHH360 0x824d1528
{
	if (formatter.XML_IsReading())
	{
		TString EffectTypeString;
		formatter.XML_Attr("Type", EffectTypeString);

		for (int i = 0; g_pDescFullscreenEffectType[i]; ++i)
		{
			if (!StrICmp(EffectTypeString.GetBufPtr(), g_pDescFullscreenEffectType[i]))
				reinterpret_cast<unsigned int&>(m_type) = i;
		}
	}
	else
	{
		TString EffectTypeString(g_pDescFullscreenEffectType[m_type]);
		formatter.XML_Attr("Type", EffectTypeString);
	}

	if (formatter.XML_IsReading())
	{
		TString WipeDirectionString;
		formatter.XML_Attr("WipeDirection", WipeDirectionString);

		for (int i = 0; g_pDescWipeDirection[i]; ++i)
		{
			if (!StrICmp(WipeDirectionString.GetBufPtr(), g_pDescWipeDirection[i]))
				reinterpret_cast<unsigned int&>(m_dir) = i;
		}
	}
	else
	{
		TString WipeDirectionString(g_pDescWipeDirection[m_dir]);
		formatter.XML_Attr("WipeDirection", WipeDirectionString);
	}
	formatter.XML_Attr("EffectName", m_EffectName);
}










































bool TFullscreenEffectData::Toggle(bool bOn) // FUNCTION: SHH 0x1047bb10 // FUNCTION: SHH360 0x824c5b60
{
    bool bResult = false;
    return bResult;
}















TCameraControlComponentController::TCameraControlComponentController() // FUNCTION: SHH 0x1047bb30 // FUNCTION: SHH360 0x824c8bc0
{
	ICameraControlManager::GetCameraControlManager()->SetTrait(0, *this);
}


TCameraControlComponentController::TCameraControlComponentController(const TCameraControlComponentController& aController) // FUNCTION: SHH 0x1047bba0 // FUNCTION: SHH360 0x824cab20
{
	*this = aController;
}


TCameraControlComponentController::~TCameraControlComponentController() // FUNCTION: SHH 0x1047bc00 // FUNCTION: SHH360 0x824c8c20
{
	if (ICameraControlManager::GetCameraControlManager())
	{
		ICameraControlManager::GetCameraControlManager()->SetTrait(-1, *this);
	}
	else
	{
		m_nTrait = -1;
		m_pData = 0;
	}
}


TCameraControlComponentController& TCameraControlComponentController::operator=(const TCameraControlComponentController& aController) // FUNCTION: SHH 0x1047bc80 // FUNCTION: SHH360 0x824c8c60
{
	if (aController.GetData())
	{
		ICameraControlManager::GetCameraControlManager()->CopyTrait(aController.GetTrait(), *aController.GetData(), *this);
	}
	return *this;
}


void TCameraControlComponentController::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1047bce0 // FUNCTION: SHH360 0x824c8cb8
{
	pScriptDef->Prop_Controller_Begin_("Component", reinterpret_cast<TControllerInterface<int, void>&>(*this), 0, __FILE__, __LINE__);
	ICameraControlManager::GetCameraControlManager()->Prop_SerializeControllerItems(pScriptDef);
	pScriptDef->Prop_Controller_End();
}


void TCameraControlComponentController::SetData(unsigned int Trait, TCameraControlComponentBase* pInfo) // FUNCTION: SHH 0x1047bd50 // FUNCTION: SHH360 0x824c5b68
{

    m_nTrait = Trait;
    m_pData = pInfo;
}







bool TCameraUtility::InterpolateCameraMatrix(float t, const TMatrix4& From, TMatrix4& To) // FUNCTION: SHH 0x1047bd70 // FUNCTION: SHH360 0x824c8d40
{

	TVector pos = From.rl * (1.0f - t) + To.rl * t;

	TQuat q1 = MQuatFromMatrix(From);
	TQuat q2 = MQuatFromMatrix(To);
	TQuat q3 = MQuatSlerp(q1, q2, t, true);
	To = MMatrixFromQuat(q3);
	To.rl = pos;




	bool bSettled = (To.rl - From.rl).LengthSquared() < 0.0004f && MAbs(q1.x - q2.x) < 0.01f && MAbs(q1.y - q2.y) < 0.01f && MAbs(q1.z - q2.z) < 0.01f && MAbs(q1.w - q2.w) < 0.01f;
	return bSettled;
}




void TCameraUtility::Set_FadeOpacity(IObject* pObject, float opacity, float elapsed) // FUNCTION: SHH 0x1047c080 // FUNCTION: SHH360 0x824cc578
{
    static TArray<IObject*> s_dFadedObjects;
    s_dFadedObjects.Clear();
    if (TGO::Cine_IsCutsceneRunning())
        pObject->Set_FadeOpacity(1.0f, &s_dFadedObjects);
    else
        pObject->Set_FadeOpacity(opacity, &s_dFadedObjects);
}





void TCameraUtility::AddFadingObject(float elapsed, IObject* pObject, float opacity) // FUNCTION: SHH 0x1047c130 // FUNCTION: SHH360 0x824cd658
{
    int objId = pObject->GetID();
    if (!m_dFadedObjectIds.Contains(objId))
        m_dFadedObjectIds.Add(objId);

    Set_FadeOpacity(pObject, MMax(opacity, static_cast<float>(pObject->Get_FadeOpacity() - elapsed * GCORE_REAL(4.0))), elapsed);
}





void TCameraUtility::ManageFadingObjects(float elapsed) // FUNCTION: SHH 0x1047c1e0 // FUNCTION: SHH360 0x824cc668
{
    for (int i = m_dFadedObjectIds.Length() - 1; i >= 0; --i)
    {
        IObject* pObject = TGO::GetObject(m_dFadedObjectIds[i], false);
        if (!pObject)
        {
            m_dFadedObjectIds.Remove(i);
        }
        else
        {
            Set_FadeOpacity(pObject, MMin(1.0f, static_cast<float>(pObject->Get_FadeOpacity() + elapsed * GCORE_REAL(2.0))), elapsed);
            if (pObject->Get_FadeOpacity() == 1.0)
                m_dFadedObjectIds.Remove(i);
        }
    }
}
#include "CharScriptImplement.h"
#include "GCharGrappling.h"
#include "IMesh.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
bool TCameraUtility::TraceLineFadeObjects(float elapsed, const TVector& _focus, const TVector& _target, float radius) // FUNCTION: SHH 0x1047c300 // FUNCTION: SHH360 0x824cd738
{
	static TArray<IObject*> dIgnore;

	if (TGO::Cine_IsCutsceneRunning())
		return false;










	TVector focus = _focus;
	TVector target = _target;
	bool bHitOccluder = false;
	IObject* pHitObj;
	TCollision CollisionInfo;

	IObject* pPlayer = TGO::GetPlayer();

	ICharacter* pPlayerCharacter = rtti_cast<ICharacter>(pPlayer);
	ICharacter* pGrappler = pPlayerCharacter->pScriptData->m_grappleManager->GetPartner(0);


	dIgnore.Clear();
	TGO::List_GetNearObject(dIgnore, TProximity(target, 200.0f), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
	for (int i = dIgnore.Length() - 1; i >= 0; i--)
	{
		if (dIgnore[i] != pPlayer)
		{
			ICharacter* pCharacter = rtti_cast<ICharacter>(dIgnore[i]);
			TVector v = target - pCharacter->Mtx_GetPosition();
			float distance2D = v.LengthHoriz() + 0.1f;
			float minDist = pCharacter->GetDefaultRadius() + 35.0f;
			if (distance2D < minDist)
			{
				float a = MathMax(0.0f, distance2D / minDist - 0.5f) * 2.0f * 0.4f;
				AddFadingObject(elapsed, dIgnore[i], a);
			}
		}
	}


	TVector v = focus - target;
	float distance2D = v.LengthHoriz();
	float distance = v.Length();
	v /= distance;
	if (distance > 1000.0f)
		focus = target + v * 1000.0f;

	target -= v * 100.0f;


	ASSERTMSG((focus).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (focus).x, (focus).y, (focus).z, __LINE__, __FILE__));
	ASSERTMSG((target).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (target).x, (target).y, (target).z, __LINE__, __FILE__));
	dIgnore.Clear();
	float playerDist2DSquared = (pPlayerCharacter->Mtx_GetPosition() - target).LengthHorizSquared();
	float playerDefaultHeight = pPlayerCharacter->GetDefaultHeight();
	while (TGO::TestCollision_LineTrace(CollisionInfo, target, focus, radius, 0x280010, &pHitObj, &dIgnore))
	{
		if (pHitObj)
		{
			dIgnore.Add(pHitObj);

			ICharacter* pCharacter = rtti_cast<ICharacter>(pHitObj);
			if (pCharacter)
			{

#ifdef _XBOX
				if (pCharacter != pGrappler && pHitObj != pPlayer && pCharacter->inputId == -1)
#else
				if (pCharacter != pGrappler && pHitObj != pPlayer && pCharacter->inputId >= 4)
#endif
				{

					float dist2DSquared = (pCharacter->Mtx_GetPosition() - target).LengthHorizSquared();
					if (dist2DSquared < playerDist2DSquared)
					{

#ifdef _XBOX
						if (CollisionInfo.t < (1.0f + (45.0f - IStandard->base.pIF->pDynamicParams->fov) * 0.005f) * (pCharacter->GetDefaultHeight() / playerDefaultHeight) * 0.68f)
#else
						if (pCharacter->GetDefaultHeight() / playerDefaultHeight * 0.68f * (1.0f + (45.0f - IStandard->base.pIF->pDynamicParams->fov) * 0.005f) > CollisionInfo.t)
#endif
							AddFadingObject(elapsed, pCharacter, 0.4f);
					}
				}
			}
			else
			{
				IMesh* pMesh = rtti_cast<IMesh>(pHitObj);
				if (pMesh)
				{
					if (pMesh->m_alphaFadeWhenCharIsNear)
						AddFadingObject(elapsed, pMesh, 0.4f);
				}
			}

			continue;
		}
		bHitOccluder = true;
		break;
	}

	return bHitOccluder;
}
















void TCamComPositioning::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x10472a80
{
    if (m_helper && pOwner)
    {
        dList.Add(new TInstRenderDataLink(pOwner, m_helper, g_colorMagenta, true, 1.0f, false));
    }
    TCameraControlComponentBase::SlayEd_QueryDrawInfo(dList, pOwner);
}

void TCamComConstrainPosition::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x10473d20
{
    if (m_helper && pOwner)
    {
        dList.Add(new TInstRenderDataLink(pOwner, m_helper, g_colorMagenta, true, 1.0f, false));
    }
    TCameraControlComponentBase::SlayEd_QueryDrawInfo(dList, pOwner);
}

void TCamComConstrainRotation::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x10474290
{
    if (m_helper && pOwner)
    {
        dList.Add(new TInstRenderDataLink(pOwner, m_helper, g_colorMagenta, true, 1.0f, false));
    }
    TCameraControlComponentBase::SlayEd_QueryDrawInfo(dList, pOwner);
}


void TCamComConstrainFOV::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x10474c20
{
    Parent::SlayEd_QueryDrawInfo(dList, pOwner);
}

// FUNCTION: SHH 0x104806c0 ??_ETCamComConstrainFOV@@UAEPAXI@Z // Emitted by the component vtable. // FUNCTION: SHH360 0x824c99e0

// FUNCTION: SHH 0x104820b0 ??$Prop_AddInstPtr@UICameraControlHelper@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UICameraControlHelper@@@@G@Z // FUNCTION: SHH360 0x824cdfc8
template TProperty* TScriptDef::Prop_AddInstPtr<ICameraControlHelper>(const char*, IInstancePtr<ICameraControlHelper>&, unsigned short);
// FUNCTION: SHH 0x104827a0 ??$Prop_AddInstPtr@UICameraControl@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UICameraControl@@@@G@Z // FUNCTION: SHH360 0x824ce070
template TProperty* TScriptDef::Prop_AddInstPtr<ICameraControl>(const char*, IInstancePtr<ICameraControl>&, unsigned short);

// Template instances and compiler-generated functions emitted by the recovered code.
// FUNCTION: SHH 0x10481eb0 ??$XML_ElementList@UTPrimaryFocus@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTPrimaryFocus@@@@H@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x824d37a0
// FUNCTION: SHH 0x104821e0 ??$XML_ElementList@UTCameraControlBlenderData@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCameraControlBlenderData@@@@H@Z // FUNCTION: SHH360 0x824d2d38
// FUNCTION: SHH 0x104823e0 ??$XML_Element@UTPrimaryFocus@@@TXMLPropertyFormatter@@QAEXPBDAAUTPrimaryFocus@@00@Z // FUNCTION: SHH360 0x824d3840
// FUNCTION: SHH 0x10483130 ??$UninitializedCopy@PAUTCameraControlBlenderData@@PAU1@@opt@@YAXPAUTCameraControlBlenderData@@00@Z // FUNCTION: SHH360 0x824cc148
// FUNCTION: SHH 0x104845d0 ??$XML_Element@UTPrimaryFocus@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTPrimaryFocus@@11@Z // FUNCTION: SHH360 0x824d35e8
// FUNCTION: SHH 0x10485050 ??4TCameraControlBlenderData@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x824c9198
// FUNCTION: SHH 0x10485160 ??1TCameraControlBlenderData@@QAE@XZ // FUNCTION: SHH360 0x824c61a0
// FUNCTION: SHH 0x104851e0 ??4TObjectPoint@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x824c9238
// FUNCTION: SHH 0x104856c0 ??4TPrimaryFocus@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x824cad90
// FUNCTION: SHH 0x10486a40 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPrimaryFocus@@@@UTPrimaryFocus@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x824cd208
// FUNCTION: SHH 0x10487210 ??$MoveOpt@PAUTCameraControlBlenderData@@PAU1@@detail@opt@@YAXPAUTCameraControlBlenderData@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x824cae50
// FUNCTION: SHH 0x10487400 ??0TPrimaryFocus@@QAE@ABU0@@Z // FUNCTION: SHH360 0x824cc238
// FUNCTION: SHH 0x104874a0 ??0TCameraControlBlenderData@@QAE@ABU0@@Z // FUNCTION: SHH360 0x824c9338
// FUNCTION: SHH 0x104875c0 ??0TObjectPoint@@QAE@ABU0@@Z // FUNCTION: SHH360 0x824caef0
// FUNCTION: SHH 0x10487b20 ??$UninitializedCopy@PAUTPrimaryFocus@@PAU1@@opt@@YAXPAUTPrimaryFocus@@00@Z // FUNCTION: SHH360 0x824cf078
// FUNCTION: SHH 0x10487be0 ??$Move@PAUTPrimaryFocus@@PAU1@@opt@@YAXPAUTPrimaryFocus@@00@Z // FUNCTION: SHH360 0x824cf0a8



void TCamComFirstPerson::Trigger() // FUNCTION: SHH 0x104786c0 // FUNCTION: SHH360 0x824c81b0
{
	IObject* pObject = m_Focus.m_point.GetObject();
	if (pObject->IsTypeOf(ICharacter::GetRTTI()))
	{
		ICharacter* pCharacter = static_cast<ICharacter*>(pObject);
		pCharacter->Render_InitiateFadeSequence(1.0f, 0.0f, 0.4f, 1);
	}
}

void TCamComFirstPerson::UnTrigger() // FUNCTION: SHH 0x10478740 // FUNCTION: SHH360 0x824c8250
{
	IObject* pObject = m_Focus.m_point.GetObject();
	if (pObject->IsTypeOf(ICharacter::GetRTTI()))
	{
		ICharacter* pCharacter = static_cast<ICharacter*>(pObject);
		pCharacter->Render_InitiateFadeSequence(0.0f, 1.0f, 0.8f, 0);
	}
}


void TCamComFirstPerson::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x104787c0 // FUNCTION: SHH360 0x824d0498
{
	dStrings.Add(TColorString(g_colorCyan, "    << FIRST PERSON >>"));
}


// FUNCTION: SHH 0x10482660 ??$InterpolateArbitrary@UTVector2@@@TGO@@SA?AUTVector2@@ABU1@0M@Z // FUNCTION: SHH360 0x824c5e10

// GLOBAL: SHH 0x11a98bb8
TArray<int> TCameraUtility::m_dFadedObjectIds;



// FUNCTION: SHH 0x104814c0 ??1?$TControllerInterface@IUTCameraControlComponentBase@@@@QAE@XZ // FUNCTION: SHH360 0x824c5b90
template TControllerInterface<unsigned int, TCameraControlComponentBase>::~TControllerInterface();
// FUNCTION: SHH 0x104814d0 ??0?$TArray@UTPrimaryFocus@@@@QAE@XZ // FUNCTION: SHH360 0x824c5c20
template TArray<TPrimaryFocus>::TArray();
// FUNCTION: SHH 0x10481550 ??1?$TArray@UTPrimaryFocus@@@@UAE@XZ // FUNCTION: SHH360 0x824cdee8
template TArray<TPrimaryFocus>::~TArray();
// FUNCTION: SHH 0x10481680 ?OnHeapSwitch@?$TArray@UTPrimaryFocus@@@@UAEXXZ // FUNCTION: SHH360 0x824c5c78
template void TArray<TPrimaryFocus>::OnHeapSwitch();
// FUNCTION: SHH 0x104816c0 ?OnHeapReset@?$TArray@UTPrimaryFocus@@@@UAEXXZ // FUNCTION: SHH360 0x824cdf60
template void TArray<TPrimaryFocus>::OnHeapReset();
// FUNCTION: SHH 0x104817c0 ?Remove@?$TArray@UTPrimaryFocus@@@@QAE_NH@Z // FUNCTION: SHH360 0x824d06a8
template bool TArray<TPrimaryFocus>::Remove(int);
// FUNCTION: SHH 0x10482ba0 ?At@?$TArray@UTPrimaryFocus@@@@QAEAAUTPrimaryFocus@@H@Z // FUNCTION: SHH360 0x824c5e78
template TPrimaryFocus& TArray<TPrimaryFocus>::At(int);
// FUNCTION: SHH 0x10482c90 ?Erase@?$TArray@UTPrimaryFocus@@@@QAEXPAUTPrimaryFocus@@0@Z // FUNCTION: SHH360 0x824ce168
template void TArray<TPrimaryFocus>::Erase(TPrimaryFocus*, TPrimaryFocus*);
// FUNCTION: SHH 0x104836a0 ??$XML_ElementList@UTPrimaryFocus@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTPrimaryFocus@@@@H@Z // FUNCTION: SHH360 0x824d2e38
template void TXMLPropertyTextStreamReader::XML_ElementList<TPrimaryFocus>(TXMLPropertyFormatter&, char const*, TArray<TPrimaryFocus>&, int);
// FUNCTION: SHH 0x104838e0 ??$XML_ElementList@UTPrimaryFocus@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTPrimaryFocus@@@@H@Z // FUNCTION: SHH360 0x824d3050
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TPrimaryFocus>(TXMLPropertyFormatter&, char const*, TArray<TPrimaryFocus>&, int);
// FUNCTION: SHH 0x10483a70 ??$XML_ElementList@UTPrimaryFocus@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTPrimaryFocus@@@@H@Z // FUNCTION: SHH360 0x824d3218
template void TXMLPropertyTextStreamWriter::XML_ElementList<TPrimaryFocus>(TXMLPropertyFormatter&, char const*, TArray<TPrimaryFocus>&, int);
// FUNCTION: SHH 0x10485120 ??1?$TProperty_GroupList@UTPrimaryFocus@@@@UAE@XZ // FUNCTION: SHH360 0x824ce480
template TProperty_GroupList<TPrimaryFocus>::~TProperty_GroupList();
// FUNCTION: SHH 0x104852e0 ?GetTypeInfo@?$TProperty_GroupList@UTPrimaryFocus@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x824ce718
template TTypeInfoPrim TProperty_GroupList<TPrimaryFocus>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10485310 ?IsTypeOf@?$TProperty_GroupList@UTPrimaryFocus@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x824ce750
template bool TProperty_GroupList<TPrimaryFocus>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10485390 ?GetParentTypeInfo@?$TProperty_GroupList@UTPrimaryFocus@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x824ce6e0
template TTypeInfoPrim TProperty_GroupList<TPrimaryFocus>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x104853c0 ?GetTypeName@?$TProperty_GroupList@UTPrimaryFocus@@@@UAEPBDXZ // FUNCTION: SHH360 0x824ce570
template char const* TProperty_GroupList<TPrimaryFocus>::GetTypeName();
// FUNCTION: SHH 0x104853e0 ?NewProperty@?$TProperty_GroupList@UTPrimaryFocus@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x824ce8f0
template TProperty* TProperty_GroupList<TPrimaryFocus>::NewProperty()const ;
// FUNCTION: SHH 0x104854c0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTPrimaryFocus@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x824ce580
template void* TProperty_GroupList<TPrimaryFocus>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x104854f0 ?GetValue@?$TProperty_GroupList@UTPrimaryFocus@@@@UBEPAUTPrimaryFocus@@QAXF@Z // FUNCTION: SHH360 0x824ce590
template TPrimaryFocus* TProperty_GroupList<TPrimaryFocus>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10482860 ??$XML_Element@UTInterpTime@@@TXMLPropertyFormatter@@QAEXPBDAAUTInterpTime@@00@Z // FUNCTION: SHH360 0x824d0708
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_Element<TInterpTime>(char const*, TInterpTime&, char const*, char const*);
// FUNCTION: SHH 0x104829a0 ??$XML_Element@UTFullscreenEffectData@@@TXMLPropertyFormatter@@QAEXPBDAAUTFullscreenEffectData@@00@Z // FUNCTION: SHH360 0x824d21f0
template void TXMLPropertyFormatter::XML_Element<TFullscreenEffectData>(char const*, TFullscreenEffectData&, char const*, char const*);
// FUNCTION: SHH 0x10484b10 ??$XML_Element@UTInterpTime@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTInterpTime@@11@Z // FUNCTION: SHH360 0x824ce2d0
template void TXMLPropertyTextStreamWriter::XML_Element<TInterpTime>(TXMLPropertyFormatter&, char const*, TInterpTime&, char const*, char const*);
// FUNCTION: SHH 0x10484db0 ??$XML_Element@UTFullscreenEffectData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTFullscreenEffectData@@11@Z // FUNCTION: SHH360 0x824d1cb8
template void TXMLPropertyTextStreamWriter::XML_Element<TFullscreenEffectData>(TXMLPropertyFormatter&, char const*, TFullscreenEffectData&, char const*, char const*);

void THelperBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, unsigned int flags) // FUNCTION: SHH 0x10479b80
{
	unsigned int f = flags;
	if (!f)
		f = 5;
	switch (m_type)
	{
	case HB_CYLINDER:
	{
		TInstRenderDataCylinder* pData = new TInstRenderDataCylinder(TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, m_height, 0.0f), m_radius, 4, false);
		pData->m_nFilter = static_cast<ERenderFilter>(f);
		dList.Add(pData);
		break;
	}
	case HB_SPHERE:
	{
		TInstRenderDataSphere* pData = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_radius);
		pData->m_nFilter = static_cast<ERenderFilter>(f);
		dList.Add(pData);
		break;
	}
	case HB_BOX:
	{
		TInstRenderDataBox* pData = new TInstRenderDataBox(TVector(m_length, m_height, m_width), false, TVector(0.0f, 0.0f, 0.0f));
		pData->m_nFilter = static_cast<ERenderFilter>(f);
		pData->originaAtBase = true;
		dList.Add(pData);
		break;
	}
	case HB_PLANE:
	{
		TInstRenderDataPlane* pData = new TInstRenderDataPlane(TVector2(m_length, m_height));
		pData->m_nFilter = static_cast<ERenderFilter>(f);
		dList.Add(pData);
		break;
	}
	}
}
// FUNCTION: SHH 0x10481470 ??_GTInstRenderDataPlane@@UAEPAXI@Z
// FUNCTION: SHH 0x10485590 ?SetValue@?$TProperty_GroupList@UTPrimaryFocus@@@@UAEXPAXABQAUTPrimaryFocus@@F@Z // FUNCTION: SHH360 0x824ce7e0
template void TProperty_GroupList<TPrimaryFocus>::SetValue(void*, TPrimaryFocus* const&, short);
// FUNCTION: SHH 0x10485740 ?SerializeList@?$TProperty_GroupList@UTPrimaryFocus@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x824d1e70
template void TProperty_GroupList<TPrimaryFocus>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x104858c0 ?SerializeItem@?$TProperty_GroupList@UTPrimaryFocus@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x824ce628
template void TProperty_GroupList<TPrimaryFocus>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10485920 ?ConstrainItem@?$TProperty_GroupList@UTPrimaryFocus@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x824ce698
template void TProperty_GroupList<TPrimaryFocus>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10485960 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPrimaryFocus@@@@UTPrimaryFocus@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x824d0a80
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TPrimaryFocus>, TPrimaryFocus, TProperty_GroupInterface, TPrimaryFocus*>::NewProperty()const ;
// FUNCTION: SHH 0x10485a10 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPrimaryFocus@@@@UTPrimaryFocus@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x824d1fc8
template int TPropertyTemplateBase<TProperty_GroupList<TPrimaryFocus>, TPrimaryFocus, TProperty_GroupInterface, TPrimaryFocus*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10485b00 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPrimaryFocus@@@@UTPrimaryFocus@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x824d0af8
template void TPropertyTemplateBase<TProperty_GroupList<TPrimaryFocus>, TPrimaryFocus, TProperty_GroupInterface, TPrimaryFocus*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10485b40 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPrimaryFocus@@@@UTPrimaryFocus@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x824cc9e0
template int TPropertyTemplateBase<TProperty_GroupList<TPrimaryFocus>, TPrimaryFocus, TProperty_GroupInterface, TPrimaryFocus*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10485b80 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPrimaryFocus@@@@UTPrimaryFocus@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x824cca10
template void TPropertyTemplateBase<TProperty_GroupList<TPrimaryFocus>, TPrimaryFocus, TProperty_GroupInterface, TPrimaryFocus*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10485be0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPrimaryFocus@@@@UTPrimaryFocus@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x824cca70
template void TPropertyTemplateBase<TProperty_GroupList<TPrimaryFocus>, TPrimaryFocus, TProperty_GroupInterface, TPrimaryFocus*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10485c60 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPrimaryFocus@@@@UTPrimaryFocus@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x824ccaa8
template void TPropertyTemplateBase<TProperty_GroupList<TPrimaryFocus>, TPrimaryFocus, TProperty_GroupInterface, TPrimaryFocus*>::Constrain(void*, short);
// FUNCTION: SHH 0x10485d10 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPrimaryFocus@@@@UTPrimaryFocus@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTPrimaryFocus@@@@QAX@Z // FUNCTION: SHH360 0x824ccb48
template TArray<TPrimaryFocus>& TPropertyTemplateBase<TProperty_GroupList<TPrimaryFocus>, TPrimaryFocus, TProperty_GroupInterface, TPrimaryFocus*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10485d70 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPrimaryFocus@@@@UTPrimaryFocus@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTPrimaryFocus@@QAXF@Z // FUNCTION: SHH360 0x824ccbc8
template TPrimaryFocus& TPropertyTemplateBase<TProperty_GroupList<TPrimaryFocus>, TPrimaryFocus, TProperty_GroupInterface, TPrimaryFocus*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10485e30 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPrimaryFocus@@@@UTPrimaryFocus@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x824cccf0
template bool TPropertyTemplateBase<TProperty_GroupList<TPrimaryFocus>, TPrimaryFocus, TProperty_GroupInterface, TPrimaryFocus*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10486ac0 ?SetLength@?$TArray@UTPrimaryFocus@@@@QAEXHABUTPrimaryFocus@@@Z // FUNCTION: SHH360 0x824d1708
template void TArray<TPrimaryFocus>::SetLength(int, TPrimaryFocus const&);
// FUNCTION: SHH 0x10486c00 ?Add@?$TArray@UTPrimaryFocus@@@@QAEHABUTPrimaryFocus@@@Z // FUNCTION: SHH360 0x824d17c8
template int TArray<TPrimaryFocus>::Add(TPrimaryFocus const&);
// FUNCTION: SHH 0x10487320 ??$rtti_cast@U?$TProperty_GroupList@UTPrimaryFocus@@@@@@YAPAU?$TProperty_GroupList@UTPrimaryFocus@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x824ccc80
template TProperty_GroupList<TPrimaryFocus>* rtti_cast<TProperty_GroupList<TPrimaryFocus> >(TRTTI*);
// FUNCTION: SHH 0x10487730 ?SetAllocLength@?$TArray@UTPrimaryFocus@@@@QAEXH@Z // The TPrimaryFocus allocator path differs. // FUNCTION: SHH360 0x824d0d58
template void TArray<TPrimaryFocus>::SetAllocLength(int);
// FUNCTION: SHH 0x10487890 ?Expand@?$TArray@UTPrimaryFocus@@@@AAEXH@Z // FUNCTION: SHH360 0x824d0e50
template void TArray<TPrimaryFocus>::Expand(int);
// FUNCTION: SHH 0x10487930 ?MoveToNewBuffer@?$TArray@UTPrimaryFocus@@@@AAEXXZ // FUNCTION: SHH360 0x824d0ef8
template void TArray<TPrimaryFocus>::MoveToNewBuffer();
// FUNCTION: SHH 0x10487ad0 ?Allocate@?$TArray@UTPrimaryFocus@@@@CAPAUTPrimaryFocus@@H@Z // FUNCTION: SHH360 0x824c6440
template TPrimaryFocus* TArray<TPrimaryFocus>::Allocate(int);
// FUNCTION: SHH 0x10482ae0 ??_E?$TArray@UTPrimaryFocus@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824ce118
// FUNCTION: SHH 0x104869c0 ??_G?$TProperty_GroupList@UTPrimaryFocus@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824ced10

// FUNCTION: SHH 0x10481840 ??0?$TArray@UTCameraControlBlenderData@@@@QAE@XZ // FUNCTION: SHH360 0x824c5d10
template TArray<TCameraControlBlenderData>::TArray();
// FUNCTION: SHH 0x104818c0 ??1?$TArray@UTCameraControlBlenderData@@@@UAE@XZ // FUNCTION: SHH360 0x824cbed0
template TArray<TCameraControlBlenderData>::~TArray();
// FUNCTION: SHH 0x104819c0 ?OnHeapSwitch@?$TArray@UTCameraControlBlenderData@@@@UAEXXZ // FUNCTION: SHH360 0x824c5d68
template void TArray<TCameraControlBlenderData>::OnHeapSwitch();
// FUNCTION: SHH 0x10481a00 ?OnHeapReset@?$TArray@UTCameraControlBlenderData@@@@UAEXXZ // FUNCTION: SHH360 0x824cbf78
template void TArray<TCameraControlBlenderData>::OnHeapReset();
// FUNCTION: SHH 0x10481ad0 ?SetAllocLength@?$TArray@UTCameraControlBlenderData@@@@QAEXH@Z // FUNCTION: SHH360 0x824cc7a8
template void TArray<TCameraControlBlenderData>::SetAllocLength(int);
// FUNCTION: SHH 0x10482170 ??$rtti_cast@UTCamComPrimaryFocusList@@@@YAPAUTCamComPrimaryFocusList@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x824c8fb8
template TCamComPrimaryFocusList* rtti_cast<TCamComPrimaryFocusList>(TRTTI*);
// FUNCTION: SHH 0x10482e10 ?At@?$TArray@UTCameraControlBlenderData@@@@QAEAAUTCameraControlBlenderData@@H@Z // FUNCTION: SHH360 0x824c5f30
template TCameraControlBlenderData& TArray<TCameraControlBlenderData>::At(int);
// FUNCTION: SHH 0x10482f00 ?Erase@?$TArray@UTCameraControlBlenderData@@@@QAEXPAUTCameraControlBlenderData@@0@Z // FUNCTION: SHH360 0x824cc060
template void TArray<TCameraControlBlenderData>::Erase(TCameraControlBlenderData*, TCameraControlBlenderData*);
// FUNCTION: SHH 0x10482ff0 ?Allocate@?$TArray@UTCameraControlBlenderData@@@@CAPAUTCameraControlBlenderData@@H@Z // FUNCTION: SHH360 0x824c5fc0
template TCameraControlBlenderData* TArray<TCameraControlBlenderData>::Allocate(int);
// FUNCTION: SHH 0x10483040 ??$Destroy@PAUTCameraControlBlenderData@@@opt@@YAXPAUTCameraControlBlenderData@@0@Z // FUNCTION: SHH360 0x824cad60
template void opt::Destroy<TCameraControlBlenderData*>(TCameraControlBlenderData*, TCameraControlBlenderData*);
// FUNCTION: SHH 0x104840f0 ??$XML_ElementList@UTCameraControlBlenderData@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraControlBlenderData@@@@H@Z // FUNCTION: SHH360 0x824d2788
template void TXMLPropertyTextStreamReader::XML_ElementList<TCameraControlBlenderData>(TXMLPropertyFormatter&, char const*, TArray<TCameraControlBlenderData>&, int);
// FUNCTION: SHH 0x104842b0 ??$XML_ElementList@UTCameraControlBlenderData@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraControlBlenderData@@@@H@Z // FUNCTION: SHH360 0x824d2938
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCameraControlBlenderData>(TXMLPropertyFormatter&, char const*, TArray<TCameraControlBlenderData>&, int);
// FUNCTION: SHH 0x10484400 ??$XML_ElementList@UTCameraControlBlenderData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraControlBlenderData@@@@H@Z // FUNCTION: SHH360 0x824d2a60
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCameraControlBlenderData>(TXMLPropertyFormatter&, char const*, TArray<TCameraControlBlenderData>&, int);
// FUNCTION: SHH 0x10485140 ??1?$TProperty_GroupList@UTCameraControlBlenderData@@@@UAE@XZ // FUNCTION: SHH360 0x824ce4d8
template TProperty_GroupList<TCameraControlBlenderData>::~TProperty_GroupList();
// FUNCTION: SHH 0x10485eb0 ?GetTypeInfo@?$TProperty_GroupList@UTCameraControlBlenderData@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x824cebd8
template TTypeInfoPrim TProperty_GroupList<TCameraControlBlenderData>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10485ee0 ?IsTypeOf@?$TProperty_GroupList@UTCameraControlBlenderData@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x824cec10
template bool TProperty_GroupList<TCameraControlBlenderData>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10485f60 ?GetParentTypeInfo@?$TProperty_GroupList@UTCameraControlBlenderData@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x824ceb10
template TTypeInfoPrim TProperty_GroupList<TCameraControlBlenderData>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10485f90 ?GetTypeName@?$TProperty_GroupList@UTCameraControlBlenderData@@@@UAEPBDXZ // FUNCTION: SHH360 0x824ce9a0
template char const* TProperty_GroupList<TCameraControlBlenderData>::GetTypeName();
// FUNCTION: SHH 0x10485fb0 ?NewProperty@?$TProperty_GroupList@UTCameraControlBlenderData@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x824ceca0
template TProperty* TProperty_GroupList<TCameraControlBlenderData>::NewProperty()const ;
// FUNCTION: SHH 0x10486090 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTCameraControlBlenderData@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x824ce9b0
template void* TProperty_GroupList<TCameraControlBlenderData>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x104860c0 ?GetValue@?$TProperty_GroupList@UTCameraControlBlenderData@@@@UBEPAUTCameraControlBlenderData@@QAXF@Z // FUNCTION: SHH360 0x824ce9c0
template TCameraControlBlenderData* TProperty_GroupList<TCameraControlBlenderData>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10486160 ?SetValue@?$TProperty_GroupList@UTCameraControlBlenderData@@@@UAEXPAXABQAUTCameraControlBlenderData@@F@Z // FUNCTION: SHH360 0x824ceb48
template void TProperty_GroupList<TCameraControlBlenderData>::SetValue(void*, TCameraControlBlenderData* const&, short);
// FUNCTION: SHH 0x10486270 ?SerializeList@?$TProperty_GroupList@UTCameraControlBlenderData@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x824d0b58
template void TProperty_GroupList<TCameraControlBlenderData>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x104863d0 ?SerializeItem@?$TProperty_GroupList@UTCameraControlBlenderData@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x824cea58
template void TProperty_GroupList<TCameraControlBlenderData>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10486430 ?ConstrainItem@?$TProperty_GroupList@UTCameraControlBlenderData@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x824ceac8
template void TProperty_GroupList<TCameraControlBlenderData>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10486470 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@UTCameraControlBlenderData@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x824d0c58
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TCameraControlBlenderData>, TCameraControlBlenderData, TProperty_GroupInterface, TCameraControlBlenderData*>::NewProperty()const ;
// FUNCTION: SHH 0x10486520 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@UTCameraControlBlenderData@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x824d0cd0
template int TPropertyTemplateBase<TProperty_GroupList<TCameraControlBlenderData>, TCameraControlBlenderData, TProperty_GroupInterface, TCameraControlBlenderData*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10486610 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@UTCameraControlBlenderData@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x824cd1a0
template void TPropertyTemplateBase<TProperty_GroupList<TCameraControlBlenderData>, TCameraControlBlenderData, TProperty_GroupInterface, TCameraControlBlenderData*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10486650 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@UTCameraControlBlenderData@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x824ccde0
template int TPropertyTemplateBase<TProperty_GroupList<TCameraControlBlenderData>, TCameraControlBlenderData, TProperty_GroupInterface, TCameraControlBlenderData*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10486690 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@UTCameraControlBlenderData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x824cce10
template void TPropertyTemplateBase<TProperty_GroupList<TCameraControlBlenderData>, TCameraControlBlenderData, TProperty_GroupInterface, TCameraControlBlenderData*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x104866f0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@UTCameraControlBlenderData@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x824cce70
template void TPropertyTemplateBase<TProperty_GroupList<TCameraControlBlenderData>, TCameraControlBlenderData, TProperty_GroupInterface, TCameraControlBlenderData*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10486770 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@UTCameraControlBlenderData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x824ccea8
template void TPropertyTemplateBase<TProperty_GroupList<TCameraControlBlenderData>, TCameraControlBlenderData, TProperty_GroupInterface, TCameraControlBlenderData*>::Constrain(void*, short);
// FUNCTION: SHH 0x10486820 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@UTCameraControlBlenderData@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTCameraControlBlenderData@@@@QAX@Z // FUNCTION: SHH360 0x824ccf48
template TArray<TCameraControlBlenderData>& TPropertyTemplateBase<TProperty_GroupList<TCameraControlBlenderData>, TCameraControlBlenderData, TProperty_GroupInterface, TCameraControlBlenderData*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10486880 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@UTCameraControlBlenderData@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTCameraControlBlenderData@@QAXF@Z // FUNCTION: SHH360 0x824ccfc8
template TCameraControlBlenderData& TPropertyTemplateBase<TProperty_GroupList<TCameraControlBlenderData>, TCameraControlBlenderData, TProperty_GroupInterface, TCameraControlBlenderData*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10486940 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@UTCameraControlBlenderData@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x824cd0f0
template bool TPropertyTemplateBase<TProperty_GroupList<TCameraControlBlenderData>, TCameraControlBlenderData, TProperty_GroupInterface, TCameraControlBlenderData*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10486e50 ?SetLength@?$TArray@UTCameraControlBlenderData@@@@QAEXHABUTCameraControlBlenderData@@@Z // FUNCTION: SHH360 0x824cee90
template void TArray<TCameraControlBlenderData>::SetLength(int, TCameraControlBlenderData const&);
// FUNCTION: SHH 0x10486f90 ?Add@?$TArray@UTCameraControlBlenderData@@@@QAEHABUTCameraControlBlenderData@@@Z // FUNCTION: SHH360 0x824cef50
template int TArray<TCameraControlBlenderData>::Add(TCameraControlBlenderData const&);
// FUNCTION: SHH 0x104871a0 ?Remove@?$TArray@UTCameraControlBlenderData@@@@QAE_NH@Z // FUNCTION: SHH360 0x824cc1d0
template bool TArray<TCameraControlBlenderData>::Remove(int);
// FUNCTION: SHH 0x10487390 ??$rtti_cast@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@@@YAPAU?$TProperty_GroupList@UTCameraControlBlenderData@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x824cd080
template TProperty_GroupList<TCameraControlBlenderData>* rtti_cast<TProperty_GroupList<TCameraControlBlenderData> >(TRTTI*);
// FUNCTION: SHH 0x104879b0 ?Expand@?$TArray@UTCameraControlBlenderData@@@@AAEXH@Z // FUNCTION: SHH360 0x824cd320
template void TArray<TCameraControlBlenderData>::Expand(int);
// FUNCTION: SHH 0x10487a50 ?MoveToNewBuffer@?$TArray@UTCameraControlBlenderData@@@@AAEXXZ // FUNCTION: SHH360 0x824cc2a8
template void TArray<TCameraControlBlenderData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10482b20 ??_E?$TArray@UTCameraControlBlenderData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824cc010
// FUNCTION: SHH 0x10486a00 ??_E?$TProperty_GroupList@UTCameraControlBlenderData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824ced90
// FUNCTION: SHH 0x1047cf10 static ValidateName // FUNCTION: SHH360 0x824c4818 static ValidateName

// FUNCTION: SHH360 0x824c4768 ?MASin@@YAMM@Z
// FUNCTION: SHH360 0x824c47f8 ??0TSphere@@QAA@XZ
// FUNCTION: SHH360 0x824c48e8 ?GetType@TInterpTime@@QBA?AW4TINTERPTYPE@@XZ
// FUNCTION: SHH360 0x824c48f0 ?GetDuration@TInterpTime@@QBAMXZ
// FUNCTION: SHH360 0x824c48f8 ??1TCameraPFF@@QAA@XZ
// FUNCTION: SHH360 0x824c4900 ??1TCameraPFFR@@QAA@XZ
// FUNCTION: SHH360 0x824c4908 ?Get@TPropVector@@QAAAAUTVector@@XZ
// FUNCTION: SHH360 0x824c4910 ?GetRadius@TObjectPoint@@QAAMXZ
// FUNCTION: SHH360 0x824c4918 ?GetFocalPoint@TPrimaryFocus@@QAAXAAUTVector@@@Z
// FUNCTION: SHH360 0x824c4930 ?GetRadius@TPrimaryFocus@@QAAMXZ
// FUNCTION: SHH360 0x824c4938 ?GetBoundSphere@TPrimaryFocus@@QAAXAAUTSphere@@@Z
// FUNCTION: SHH360 0x824c4978 ?IsActive@TPrimaryFocus@@QAA_NXZ
// FUNCTION: SHH360 0x824c4980 ??0TFullscreenEffectData@@QAA@XZ
// FUNCTION: SHH360 0x824c49e0 ?GetRTTIName@TCamComPrimaryFocusList@@SAPBDXZ
// FUNCTION: SHH360 0x824c49f0 ?GetRadius@TCamComPrimaryFocusList@@QAAMXZ
// FUNCTION: SHH360 0x824c49f8 ?GetRTTIName@ICameraControl@@SAPBDXZ
// FUNCTION: SHH360 0x824c4a08 ?GetCameraData@ICameraControl@@QBAABUTCamData@@XZ
// FUNCTION: SHH360 0x824c4a10 ?GetRTTIName@ICameraControlHelper@@SAPBDXZ
// FUNCTION: SHH360 0x824c4ac8 ?GetRTTIName@TCamComConstrainDistance@@SAPBDXZ
// FUNCTION: SHH360 0x824c4cd0 ?GetRTTIName@TCamComControlOrientation@@SAPBDXZ
// FUNCTION: SHH360 0x824c4e28 ?GetRTTIName@TCamComControlPivot@@SAPBDXZ
// FUNCTION: SHH360 0x824c5020 ?GetRTTIName@TCamComCollideGeometry@@SAPBDXZ
// FUNCTION: SHH360 0x824c51f0 ?GetRTTIName@TCamComFraming@@SAPBDXZ
// FUNCTION: SHH360 0x824c5358 ?GetRTTIName@TCamComLookAhead@@SAPBDXZ
// FUNCTION: SHH360 0x824c5a50 ??4TFullscreenEffectData@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824c5b78 ??0?$TControllerInterface@IUTCameraControlComponentBase@@@@QAA@XZ
// FUNCTION: SHH360 0x824c5ba0 ?GetTrait@?$TControllerInterface@IUTCameraControlComponentBase@@@@QBAIXZ
// FUNCTION: SHH360 0x824c5ba8 ?GetData@?$TControllerInterface@IUTCameraControlComponentBase@@@@QBAPAUTCameraControlComponentBase@@XZ
// FUNCTION: SHH360 0x824c5bb0 ??0?$IInstancePtr@UICameraControl@@@@QAA@XZ
// FUNCTION: SHH360 0x824c5bc8 ??4?$IInstancePtr@UICameraControl@@@@QAAAAU0@PAUICameraControl@@@Z
// FUNCTION: SHH360 0x824c5c98 ?Length@?$TArray@UTPrimaryFocus@@@@QBAHXZ
// FUNCTION: SHH360 0x824c5ca0 ??0?$IInstancePtr@UICameraControlHelper@@@@QAA@XZ
// FUNCTION: SHH360 0x824c5cb8 ??4?$IInstancePtr@UICameraControlHelper@@@@QAAAAU0@PAUICameraControlHelper@@@Z
// FUNCTION: SHH360 0x824c5d88 ?Length@?$TArray@UTCameraControlBlenderData@@@@QBAHXZ
// FUNCTION: SHH360 0x824c5e50 ?GetPtr@?$IInstancePtr@UICameraControl@@@@QBAPAUICameraControl@@XZ
// FUNCTION: SHH360 0x824c5e58 ?Begin@?$TArray@UTPrimaryFocus@@@@QAAPAUTPrimaryFocus@@XZ
// FUNCTION: SHH360 0x824c5e60 ?End@?$TArray@UTPrimaryFocus@@@@QAAPAUTPrimaryFocus@@XZ
// FUNCTION: SHH360 0x824c5f00 ?GetPtr@?$IInstancePtr@UICameraControlHelper@@@@QBAPAUICameraControlHelper@@XZ
// FUNCTION: SHH360 0x824c5f08 ?Begin@?$TArray@UTCameraControlBlenderData@@@@QAAPAUTCameraControlBlenderData@@XZ
// FUNCTION: SHH360 0x824c5f10 ?End@?$TArray@UTCameraControlBlenderData@@@@QAAPAUTCameraControlBlenderData@@XZ
// FUNCTION: SHH360 0x824c5ff0 ?Begin@?$TArray@PAUTCameraControlComponentBase@@@@QAAPAPAUTCameraControlComponentBase@@XZ
// FUNCTION: SHH360 0x824c6080 ??$Prop_AddGrp__@UTPropVector@@UTScriptDef@@@TPropertySystem@@IAAPAUTProperty@@PBDAAUTPropVector@@G0H@Z
// FUNCTION: SHH360 0x824c6110 ??$Prop_AddGrp__@UTFullscreenEffectData@@UTScriptDef@@@TPropertySystem@@IAAPAUTProperty@@PBDAAUTFullscreenEffectData@@G0H@Z
// FUNCTION: SHH360 0x824c61d8 ??4?$IInstancePtr@UICameraControl@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824c62f8 ?Length@?$TArray@PAUTCameraControlComponentBase@@@@QBAHXZ
// FUNCTION: SHH360 0x824c6300 ??$DestroyOpt@PAPAUTCameraControlComponentBase@@@detail@opt@@YAXPAPAUTCameraControlComponentBase@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824c6308 ??$XML_SerializationDelegate@UTInterpTime@@@@YAXAAUTInterpTime@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x824c6310 ??_GTCameraControlBlenderData@@QAAPAXI@Z
// FUNCTION: SHH360 0x824c6370 ??0TFullscreenEffectData@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x824c63c8 ??0TSphere@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x824c63f0 ?IsPtrType@?$type_utils@UTPrimaryFocus@@@@SA_NXZ
// FUNCTION: SHH360 0x824c63f8 ?IsInGlobalHeap@?$type_utils@UTPrimaryFocus@@@@SA_NABUTPrimaryFocus@@@Z
// FUNCTION: SHH360 0x824c6400 ?IsPtrType@?$type_utils@UTCameraControlBlenderData@@@@SA_NXZ
// FUNCTION: SHH360 0x824c6408 ?IsInGlobalHeap@?$type_utils@UTCameraControlBlenderData@@@@SA_NABUTCameraControlBlenderData@@@Z
// FUNCTION: SHH360 0x824c6410 ??0?$IInstancePtr@UICameraControl@@@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x824c6420 ?Back@?$TArray@UTPrimaryFocus@@@@QAAAAUTPrimaryFocus@@XZ
// FUNCTION: SHH360 0x824c6430 ?Back@?$TArray@UTCameraControlBlenderData@@@@QAAAAUTCameraControlBlenderData@@XZ
// FUNCTION: SHH360 0x824c6468 ??0TCameraPFF@@QAA@XZ
// FUNCTION: SHH360 0x824c64c8 ??0TCameraPFFR@@QAA@XZ
// FUNCTION: SHH360 0x824c6528 ?GetPoint@TObjectPoint@@QAAXAAUTVector@@@Z
// FUNCTION: SHH360 0x824c6648 ?GetRTTI@TCamComPrimaryFocusList@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824c6680 ?GetRTTI@TCamComConstrainDistance@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824c67b8 ?SetNewFOVLimits@TCamComConstrainFOV@@QAAXMM@Z
// FUNCTION: SHH360 0x824c67c8 ?GetRTTI@TCamComControlOrientation@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824c6900 ?GetRTTI@TCamComControlPivot@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824c6a38 ?GetRTTI@TCamComCollideGeometry@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824c6b70 ?GetRTTI@TCamComFraming@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824c6ca8 ?GetRTTI@TCamComLookAhead@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824c6de0 ?GetRTTI@ICameraControl@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824c6e18 ?GetRTTI@ICameraControlHelper@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824c6ed0 ?GetRTTIName@TCamComPositioning@@SAPBDXZ
// FUNCTION: SHH360 0x824c6f08 ?GetRTTI@TCamComPositioning@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824c7280 ?GetRTTIName@TCamComConstrainPosition@@SAPBDXZ
// FUNCTION: SHH360 0x824c72b8 ?GetRTTI@TCamComConstrainPosition@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824c7440 ?GetRTTIName@TCamComConstrainRotation@@SAPBDXZ
// FUNCTION: SHH360 0x824c7478 ?GetRTTI@TCamComConstrainRotation@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824c7678 ?GetRTTIName@TCamComConstrainFOV@@SAPBDXZ
// FUNCTION: SHH360 0x824c76b0 ?GetRTTI@TCamComConstrainFOV@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824c81a8 ??1TObjectPoint@@QAA@XZ
// FUNCTION: SHH360 0x824c8f08 ??B?$IInstancePtr@UICameraControl@@@@QBAPAUICameraControl@@XZ
// FUNCTION: SHH360 0x824c8f40 ??C?$IInstancePtr@UICameraControl@@@@QBAPAUICameraControl@@XZ
// FUNCTION: SHH360 0x824c8f48 ??A?$TArray@UTPrimaryFocus@@@@QAAAAUTPrimaryFocus@@H@Z
// FUNCTION: SHH360 0x824c8f50 ??B?$IInstancePtr@UICameraControlHelper@@@@QBAPAUICameraControlHelper@@XZ
// FUNCTION: SHH360 0x824c8f58 ??C?$IInstancePtr@UICameraControlHelper@@@@QBAPAUICameraControlHelper@@XZ
// FUNCTION: SHH360 0x824c8f60 ??A?$TArray@UTCameraControlBlenderData@@@@QAAAAUTCameraControlBlenderData@@H@Z
// FUNCTION: SHH360 0x824c8f68 ??A?$TArray@PAUTCameraControlComponentBase@@@@QAAAAPAUTCameraControlComponentBase@@H@Z
// FUNCTION: SHH360 0x824c8f70 ??$?9UICameraControlHelper@@@@YA_NABU?$IInstancePtr@UICameraControlHelper@@@@H@Z
// FUNCTION: SHH360 0x824c9028 ??$Prop_AddGrp_@UTPropVector@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTPropVector@@G0H@Z
// FUNCTION: SHH360 0x824c9088 ??$Prop_AddGrp_@UTFullscreenEffectData@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTFullscreenEffectData@@G0H@Z
// FUNCTION: SHH360 0x824c9090 ??$?8UICameraControl@@@@YA_NABU?$IInstancePtr@UICameraControl@@@@PAUICameraControl@@@Z
// FUNCTION: SHH360 0x824c9110 ?End@?$TArray@PAUTCameraControlComponentBase@@@@QAAPAPAUTCameraControlComponentBase@@XZ
// FUNCTION: SHH360 0x824c9128 ??$Destroy@PAPAUTCameraControlComponentBase@@@opt@@YAXPAPAUTCameraControlComponentBase@@0@Z
// FUNCTION: SHH360 0x824c9130 ??$XML_Element@UTInterpTime@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTInterpTime@@11@Z
// FUNCTION: SHH360 0x824c9188 ??$XML_Element@UTInterpTime@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTInterpTime@@11@Z
// FUNCTION: SHH360 0x824c9190 ??$XML_Element@UTInterpTime@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTInterpTime@@11@Z
// FUNCTION: SHH360 0x824c92e0 ??$DestroyOpt@PAUTCameraControlBlenderData@@@detail@opt@@YAXPAUTCameraControlBlenderData@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824c93d8 ??0TPropVector@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x824c93f8 ??$placement_new@UTCameraControlBlenderData@@U1@@@YAPAUTCameraControlBlenderData@@PAXABU0@@Z
// FUNCTION: SHH360 0x824c9ad0 ?GetRTTIName@TCamComSmoothing@@SAPBDXZ
// FUNCTION: SHH360 0x824c9b08 ?GetRTTI@TCamComSmoothing@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824cab88 ?GetAndUpdate@?$TSmoother@M@@QAAMM@Z
// FUNCTION: SHH360 0x824cae00 ??$UninitializedCopyOpt@PAUTCameraControlBlenderData@@PAU1@@detail@opt@@YAXPAUTCameraControlBlenderData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824caeb0 ??_GTPrimaryFocus@@QAAPAXI@Z
// FUNCTION: SHH360 0x824cbbe0 ?GetRTTIName@TCamComFirstPerson@@SAPBDXZ
// FUNCTION: SHH360 0x824cbc18 ?GetRTTI@TCamComFirstPerson@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824cc198 ??$Move@PAUTCameraControlBlenderData@@PAU1@@opt@@YAXPAUTCameraControlBlenderData@@00@Z
// FUNCTION: SHH360 0x824cc1c8 ??$DestroyOpt@PAUTPrimaryFocus@@@detail@opt@@YAXPAUTPrimaryFocus@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824cc348 ??$placement_new@UTPrimaryFocus@@U1@@@YAPAUTPrimaryFocus@@PAXABU0@@Z
// FUNCTION: SHH360 0x824cc3c0 ?GetRTTIName@TCamComBlending@@SAPBDXZ
// FUNCTION: SHH360 0x824cc3f8 ?GetRTTI@TCamComBlending@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824cc8e8 ??$Destroy@PAUTPrimaryFocus@@@opt@@YAXPAUTPrimaryFocus@@0@Z
// FUNCTION: SHH360 0x824cc8f0 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPrimaryFocus@@@@UTPrimaryFocus@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x824cc948 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@UTCameraControlBlenderData@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x824cc9a0 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPrimaryFocus@@@@UTPrimaryFocus@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x824ccbb8 ?GetRTTIName@?$TProperty_GroupList@UTPrimaryFocus@@@@SAPBDXZ
// FUNCTION: SHH360 0x824ccc48 ?GetRTTI@?$TProperty_GroupList@UTPrimaryFocus@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824ccda0 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraControlBlenderData@@@@UTCameraControlBlenderData@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x824ccfb8 ?GetRTTIName@?$TProperty_GroupList@UTCameraControlBlenderData@@@@SAPBDXZ
// FUNCTION: SHH360 0x824cd048 ?GetRTTI@?$TProperty_GroupList@UTCameraControlBlenderData@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824cd308 ?Reserve@?$TArray@UTCameraControlBlenderData@@@@QAAXH@Z
// FUNCTION: SHH360 0x824cd3c8 ??$UninitializedCopyOpt@PAUTPrimaryFocus@@PAU1@@detail@opt@@YAXPAUTPrimaryFocus@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824cd4d8 ??$MoveOpt@PAUTPrimaryFocus@@PAU1@@detail@opt@@YAXPAUTPrimaryFocus@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824ce530 ??0?$TProperty_GroupList@UTPrimaryFocus@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x824ce960 ??0?$TProperty_GroupList@UTCameraControlBlenderData@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x824cee10 ??0?$TProperty_GroupList@UTPrimaryFocus@@@@QAA@XZ
// FUNCTION: SHH360 0x824cee50 ??0?$TProperty_GroupList@UTCameraControlBlenderData@@@@QAA@XZ
// FUNCTION: SHH360 0x824cf038 ?AddAndGet@?$TArray@UTCameraControlBlenderData@@@@QAAAAUTCameraControlBlenderData@@ABU2@@Z
// FUNCTION: SHH360 0x824d09f0 ??$Prop_AddGrp__@UTObjectPoint@@UTScriptDef@@@TPropertySystem@@IAAPAUTProperty@@PBDAAUTObjectPoint@@G0H@Z
// FUNCTION: SHH360 0x824d16f8 ??$Prop_AddGrpList_@UTCameraControlBlenderData@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTCameraControlBlenderData@@@@FG0H@Z
// FUNCTION: SHH360 0x824d1700 ??$Prop_AddGrp_@UTObjectPoint@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTObjectPoint@@G0H@Z
// FUNCTION: SHH360 0x824d17b0 ?Reserve@?$TArray@UTPrimaryFocus@@@@QAAXH@Z
// FUNCTION: SHH360 0x824d1888 ?AddAndGet@?$TArray@UTPrimaryFocus@@@@QAAAAUTPrimaryFocus@@ABU2@@Z
// FUNCTION: SHH360 0x824d18c8 ??$XML_SerializationDelegate@UTFullscreenEffectData@@@@YAXAAUTFullscreenEffectData@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x824d1bc8 ??$Prop_AddGrp__@UTPrimaryFocus@@UTScriptDef@@@TPropertySystem@@IAAPAUTProperty@@PBDAAUTPrimaryFocus@@G0H@Z
// FUNCTION: SHH360 0x824d1c58 ??$XML_Element@UTFullscreenEffectData@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTFullscreenEffectData@@11@Z
// FUNCTION: SHH360 0x824d1cb0 ??$XML_Element@UTFullscreenEffectData@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTFullscreenEffectData@@11@Z
// FUNCTION: SHH360 0x824d1e68 ??$XML_Element@UTFullscreenEffectData@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTFullscreenEffectData@@11@Z
// FUNCTION: SHH360 0x824d21e0 ??$Prop_AddGrpList_@UTPrimaryFocus@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTPrimaryFocus@@@@FG0H@Z
// FUNCTION: SHH360 0x824d21e8 ??$Prop_AddGrp_@UTPrimaryFocus@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTPrimaryFocus@@G0H@Z
// FUNCTION: SHH360 0x824d22d0 ??$XML_SerializationDelegate@UTObjectPoint@@@@YAXAAUTObjectPoint@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x824d2488 ??$XML_Element@UTObjectPoint@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTObjectPoint@@11@Z
// FUNCTION: SHH360 0x824d24e0 ??$XML_Element@UTObjectPoint@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTObjectPoint@@11@Z
// FUNCTION: SHH360 0x824d2698 ??$XML_Element@UTObjectPoint@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTObjectPoint@@11@Z
// FUNCTION: SHH360 0x824d26a0 ??$XML_SerializationDelegate@UTCameraControlBlenderData@@@@YAXAAUTCameraControlBlenderData@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x824d2be0 ??$XML_ElementList@UTCameraControlBlenderData@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraControlBlenderData@@@@H@Z
// FUNCTION: SHH360 0x824d2dd8 ??$XML_SerializationDelegate@UTPrimaryFocus@@@@YAXAAUTPrimaryFocus@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x824d3460 ??$XML_ElementList@UTPrimaryFocus@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTPrimaryFocus@@@@H@Z
// FUNCTION: SHH360 0x824d3588 ??$XML_Element@UTPrimaryFocus@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPrimaryFocus@@11@Z
// FUNCTION: SHH360 0x824d35e0 ??$XML_Element@UTPrimaryFocus@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPrimaryFocus@@11@Z
// FUNCTION: SHH360 0x824d3798 ??$XML_Element@UTPrimaryFocus@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPrimaryFocus@@11@Z

// FUNCTION: SHH360 0x83190098 static ??__E?m_dFadedObjectIds@TCameraUtility@@2U?$TArray@H@@A@@YAXXZ
// FUNCTION: SHH360 0x832de940 static ??__F?m_dFadedObjectIds@TCameraUtility@@2U?$TArray@H@@A@@YAXXZ
// FUNCTION: SHH360 0x832de950 static ??__Fs_dFadedObjects@?1??Set_FadeOpacity@TCameraUtility@@SAXPAUIObject@@MM@Z@YAXXZ
// FUNCTION: SHH360 0x832de960 static ??__FdIgnore@?1??TraceLineFadeObjects@TCameraUtility@@SA_NMABUTVector@@0M@Z@YAXXZ

// FUNCTION: SHH360 0x824c9030 ??$InterpolateArbitrary@UTVector@@@TGO@@SA?AUTVector@@ABU1@0M@Z

// FUNCTION: SHH360 0x824c90d0 ??$?8UICameraControl@@@@YA_NABU?$IInstancePtr@UICameraControl@@@@H@Z

#ifdef _XBOX
// FUNCTION: SHH360 0x824cac98 ??$rtti_cast@UIObject@@UICameraControlHelper@@@@YAPAUIObject@@AAU?$IInstancePtr@UICameraControlHelper@@@@@Z
template IObject* rtti_cast<IObject, ICameraControlHelper>(IInstancePtr<ICameraControlHelper>&);
#endif
