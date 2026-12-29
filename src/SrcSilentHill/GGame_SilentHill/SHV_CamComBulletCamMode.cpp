// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComBulletCamMode.h"
#include "StdDynArray.hpp"
#include "InstanceManager.h"
// include: c:\slayer\PC
// include: c:\slayer\pc\slayer\standard
#include <limits.h>
#include <TXMLPropertyFormatter.hpp>
// GLOBAL: SHH 0x11de90a3
bool TCamComBulletCamMode::s_bIsActive;
#ifdef GetObject
#undef GetObject
#endif
#include "GO.h"
#include "ICameraControl.h"
#include "ILetterBox.h"
#include "SHV_IAlex.h"
#include "StdColor.h"
#include "GCoreReal.h"
TCamComBulletCamMode::TCamComBulletCamMode() : m_interpTime(10.0f), m_state(BCS_UNINITIALIZED), m_minDistForBulletCamSq(200.0f * 200.0f), m_deathLingerTime(10.0f) // FUNCTION: SHH 0x10d00f80 // FUNCTION: SHH360 0x82a5dca8
{
}


TCamComBulletCamMode::TDeathCamPos::TDeathCamPos() : m_pos(0.0f, 0.0f, 0.0f) // FUNCTION: SHH 0x10d01050 // FUNCTION: SHH360 0x82a5cf38
{
}

void TCamComBulletCamMode::TDeathCamPos::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d010b0 // FUNCTION: SHH360 0x82a5e1b0
{
	f.XML_Attr("x", m_pos.x);
	f.XML_Attr("y", m_pos.y);
	f.XML_Attr("z", m_pos.z);
	f.XML_Attr("timeScale", m_timeScale);
	f.XML_Attr("lingerSecs", m_lingerSecs);
}





inline TCamComBulletCamMode::TDeathCamPos* TDeathCamPositionController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d03280 // FUNCTION: SHH360 0x82a5e248
{
	if (StrICmp(name, TCamComBulletCamMode::TDeathCamPos::XML_GetName()) == 0)
	{
		TCamComBulletCamMode::TDeathCamPos* pPosition = new TCamComBulletCamMode::TDeathCamPos;
		pPosition->XML_Serialize(f);
		return pPosition;
	}
	return 0;
}



void TCamComBulletCamMode::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d01130 // FUNCTION: SHH360 0x82a5e868
{
	f.XML_Attr("TravelTime", m_interpTime);
	f.XML_Attr("MinDistForBulletCam", m_minDistForBulletCamSq);
	m_minDistForBulletCamSq *= m_minDistForBulletCamSq;
	f.XML_ElementInstanceList(TDeathCamPositionController(this), m_deathCamPositions, INT_MAX);
	TCameraControlComponentBase::XML_Serialize(f);
}


void TCamComBulletCamMode::Trigger() // FUNCTION: SHH 0x10d011c0 // FUNCTION: SHH360 0x82a5cb90
{
	s_bIsActive = true;
}

void TCamComBulletCamMode::UnTrigger() // FUNCTION: SHH 0x10d011e0 // FUNCTION: SHH360 0x82a5cba0
{
	s_bIsActive = false;
}
void TCamComBulletCamMode::GotoState(BulletCamModeState newState) // FUNCTION: SHH 0x10d01200 // FUNCTION: SHH360 0x82a5d0e0
{
	m_state = newState;
	switch (m_state)
	{
	case BCS_TRACINGPATHOFBULLET:
		{
			TCameraPFF cam0;
			TCameraPFF cam1;
			cam0.Set(m_attackerPos, m_bulletImpactPos, 45.0f);
			cam1.Set(m_bulletImpactPos, m_bulletImpactPos, 45.0f);
			m_camInterp.Init(cam0, cam1, ITP_LINEAR, m_interpTime);
		}
		break;
	case BCS_WATCHINGCHARACTERDIE:
		{
			IAlex* pHarry = rtti_cast<IAlex>(TGO::GetPlayer());
			TGO::SetTimeFreezeMode(false);
			TMatrix4 bulletImpactSpaceToWorldSpace;
			bulletImpactSpaceToWorldSpace.rz = m_attackerPos - m_bulletImpactPos;
			bulletImpactSpaceToWorldSpace.rz.Normalize();
			bulletImpactSpaceToWorldSpace.ry = TVector::UNITY;
			bulletImpactSpaceToWorldSpace.rx = bulletImpactSpaceToWorldSpace.rz % bulletImpactSpaceToWorldSpace.ry;
			bulletImpactSpaceToWorldSpace.rx.Normalize();
			bulletImpactSpaceToWorldSpace.rl = m_bulletImpactPos;
			bulletImpactSpaceToWorldSpace.Normalize();
			bool bFindCameraPos = true;
			unsigned int iTest = 0;
			int count = 0;
			TVector worldPos;
			while (bFindCameraPos && count < m_deathCamPositions.Length() * 2)
			{
				iTest = TGO::RandInt(m_deathCamPositions.Length());
				TCollision tCollisionInfo;
				IObject* pLookatObj = TGO::GetObject(m_dyingCharacterObjID, false);
				TVector focVec;
				if (pLookatObj)
				{
					focVec = TGO::GetEyeLocation(pLookatObj);
				}
				worldPos = m_deathCamPositions[iTest]->m_pos + focVec;
				TGO::TestCollision_LineTrace(tCollisionInfo, worldPos, focVec, 0.0f, 0x6001c, 0, 0);
				bFindCameraPos = tCollisionInfo.detected;
				++count;
			}
			Log(TString("TCamComBulletCamMode: death cam found a good position after %d tries.", count));
			TDeathCamPos& deathCamPos = *m_deathCamPositions.At(iTest);
			Matrix4Transform(&m_vantagePoint, &bulletImpactSpaceToWorldSpace, &deathCamPos.m_pos);
			TGO::TimeScalePush(0, deathCamPos.m_timeScale);
			m_lingerCountdown = deathCamPos.m_lingerSecs;
		}
		break;
	}
}











































void TCamComBulletCamMode::Abort() // FUNCTION: SHH 0x10d01a80 // FUNCTION: SHH360 0x82a5cbb0
{	if (s_bIsActive)
	{
		Log("TCamComBulletCamMode: Aborting bullet cam.");
		TGO::GetCameraManager()->UnTriggerDefaultCamera("BulletCam");
		TGO::GetCameraManager()->TriggerDefaultCamera(m_pGoBackToCamera, false, true);
		TGO::SetTimeFreezeMode(false);
		TGO::TimeScalePop(0);
		((ILetterBox*)ILetterBox::GetSingleton())->Activate(false, 0.0f, 0.0001f);
		UnTrigger();
	}
}



void TCamComBulletCamMode::Setup(const char* pGoBackToCamera, int dyingCharacterObjID, const TVector& attackerPos, const TVector& bulletImpactPos, bool bForceWatch) // FUNCTION: SHH 0x10d01b70 // FUNCTION: SHH360 0x82a5d568
{	m_playerMatrix = TGO::GetPlayer()->Mtx_GetWorld();
	m_pGoBackToCamera = pGoBackToCamera;
	m_attackerPos = attackerPos;
	m_bulletImpactPos = bulletImpactPos;
	m_dyingCharacterObjID = dyingCharacterObjID;

	((ILetterBox*)ILetterBox::GetSingleton())->Activate(true, 0.0f, 0.0001f);

	if (bForceWatch)
	{
		GotoState(BCS_WATCHINGCHARACTERDIE);
	}
	else
	{
		TVector distance = attackerPos - bulletImpactPos;
		if (distance.LengthSquared() < m_minDistForBulletCamSq)
		{
			GotoState(BCS_WATCHINGCHARACTERDIE);
		}
		else
		{
			GotoState(BCS_TRACINGPATHOFBULLET);
		}
	}
}










void TCamComBulletCamMode::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10d01c80 // FUNCTION: SHH360 0x82a5d700
{	if (firstTime)
	{
		m_OriginalModified = modified;
	}
	switch (m_state)
	{
	case BCS_TRACINGPATHOFBULLET:
		{
			IAlex* pHarry = rtti_cast<IAlex>(TGO::GetPlayer());
			m_camInterp.Tick(TGO::Time_GetTrueElapsed());
			TGO::GetCameraManager()->m_blender.m_elapsed += TGO::Time_GetTrueElapsed();
			TMatrix4 m;
			m_camInterp.GetMat(m);
			if (m_camInterp.m_elapsed > 0.05)
			{
				TGO::SetTimeFreezeMode(true);
			}
			if (m.rl == m_camInterp.m_end.m_foc || m_camInterp.m_elapsed >= 1.0)
			{
				GotoState(BCS_WATCHINGCHARACTERDIE);
			}
			else
			{
				modified.m_pos = m.rl;
				modified.m_foc = m_camInterp.m_end.m_foc;
			}
		}
		break;
	case BCS_WATCHINGCHARACTERDIE:
		{
			IAlex* pHarry = rtti_cast<IAlex>(TGO::GetPlayer());
			modified.m_pos = m_vantagePoint;
			IObject* pLookatObj = TGO::GetObject(m_dyingCharacterObjID, false);
			if (pLookatObj)
			{
				modified.m_foc = TGO::GetEyeLocation(pLookatObj);
			}
			m_lingerCountdown -= modified.m_elapsed;
			if (m_lingerCountdown < 0.0)
			{
				modified = m_OriginalModified;
				m_lingerCountdown = -1.0f;
				GotoState(BCS_DONE);
			}
		}
		break;
	case BCS_DONE:
		{
			if (m_lingerCountdown < -GCORE_REAL(5.0))
			{
				TGO::GetCameraManager()->UnTriggerDefaultCamera("BulletCam");
				TGO::GetCameraManager()->TriggerDefaultCamera(m_pGoBackToCamera, false, true);
				TGO::SetTimeFreezeMode(false);
				IAlex* pHarry = rtti_cast<IAlex>(TGO::GetPlayer());
				TGO::TimeScalePop(0);
				((ILetterBox*)ILetterBox::GetSingleton())->Activate(false, 0.0f, 0.0001f);
			}
			else
			{
				m_lingerCountdown -= GCORE_REAL(1.0);
			}
		}
		break;
	}
}






































void TCamComBulletCamMode::RenderCameraDebug() // FUNCTION: SHH 0x10d02050 // FUNCTION: SHH360 0x82a5ccb0
{
}



void TCamComBulletCamMode::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d02060 // FUNCTION: SHH360 0x82a5e0e8
{
	dStrings.Add(TColorString(g_colorCyan, "    << RANGED MODE >>"));
	TMatrix4 mat = TGO::GetCamera()->Mtx_GetWorld();
	TString TempString("Camera height = %f", mat.rl.y);
	dStrings.Add(TColorString(TempString));
}







// FUNCTION: SHH 0x10d02b50 ??_ETCamComBulletCamMode@@UAEPAXI@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5dfa8
// FUNCTION: SHH 0x10d03060 ??_E?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a5dab0
#include "SHV_CamComBulletCamMode.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10d02c20 ??0?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAE@XZ // FUNCTION: SHH360 0x82a5ccb8
template TArray<TCamComBulletCamMode::TDeathCamPos*>::TArray();
// FUNCTION: SHH 0x10d02ca0 ??1?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@UAE@XZ // FUNCTION: SHH360 0x82a5d9d0
template TArray<TCamComBulletCamMode::TDeathCamPos*>::~TArray();
// FUNCTION: SHH 0x10d02d90 ?OnHeapSwitch@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@UAEXXZ // FUNCTION: SHH360 0x82a5cd10
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::OnHeapSwitch();
// FUNCTION: SHH 0x10d02dd0 ?OnHeapReset@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@UAEXXZ // FUNCTION: SHH360 0x82a5da48
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::OnHeapReset();
// FUNCTION: SHH 0x10d030a0 ?At@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEAAPAUTDeathCamPos@TCamComBulletCamMode@@H@Z // FUNCTION: SHH360 0x82a5cd58
template TCamComBulletCamMode::TDeathCamPos*& TArray<TCamComBulletCamMode::TDeathCamPos*>::At(int);
// FUNCTION: SHH 0x10d03780 ?Add@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEHABQAUTDeathCamPos@TCamComBulletCamMode@@@Z // FUNCTION: SHH360 0x82a5e008
template int TArray<TCamComBulletCamMode::TDeathCamPos*>::Add(TCamComBulletCamMode::TDeathCamPos* const&);
// FUNCTION: SHH 0x10d038e0 ?Expand@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@AAEXH@Z // FUNCTION: SHH360 0x82a5df00
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::Expand(int);
// FUNCTION: SHH 0x10d03980 ?MoveToNewBuffer@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@AAEXXZ // FUNCTION: SHH360 0x82a5db00
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d03a30 ?SetAllocLength@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXH@Z // FUNCTION: SHH360 0x82a5db90
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::SetAllocLength(int);
// FUNCTION: SHH 0x10d03be0 ?Allocate@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@CAPAPAUTDeathCamPos@TCamComBulletCamMode@@H@Z // FUNCTION: SHH360 0x82a5cdf8
template TCamComBulletCamMode::TDeathCamPos** TArray<TCamComBulletCamMode::TDeathCamPos*>::Allocate(int);
// FUNCTION: SHH 0x10d03c30 ?Erase@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXPAPAUTDeathCamPos@TCamComBulletCamMode@@0@Z // FUNCTION: SHH360 0x82a5d018
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::Erase(TCamComBulletCamMode::TDeathCamPos**, TCamComBulletCamMode::TDeathCamPos**);

// FUNCTION: SHH 0x10d027f0 ??0TCameraInterpPFF@@QAE@XZ // FUNCTION: SHH360 0x82a5ce68
// FUNCTION: SHH 0x10d02a00 ??1TCameraInterpPFF@@QAE@XZ // FUNCTION: SHH360 0x82a5cb70

// FUNCTION: SHH 0x10d02e90 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyFormatter@@QAEXABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z // FUNCTION: SHH360 0x82a5e7c8
// FUNCTION: SHH 0x10d02ff0 ??$rtti_cast@UIAlex@@@@YAPAUIAlex@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82a5cf78
// FUNCTION: SHH 0x10d03190 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z // FUNCTION: SHH360 0x82a5e300
// FUNCTION: SHH 0x10d03350 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z // FUNCTION: SHH360 0x82a5e3b0
// FUNCTION: SHH 0x10d03470 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z // FUNCTION: SHH360 0x82a5e468
// FUNCTION: SHH 0x10d03660 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z // FUNCTION: SHH360 0x82a5e668

// FUNCTION: SHH 0x10d021e0 static ValidateName // FUNCTION: SHH360 0x82a5ca70 static ValidateName

// FUNCTION: SHH360 0x82a5cb40 ?Set@TCameraPFF@@QAAXABUTVector@@0M@Z
// FUNCTION: SHH360 0x82a5cb78 ?Tick@TCameraInterpPFF@@QAAXM@Z
// FUNCTION: SHH360 0x82a5cb88 ??0TDeathCamPositionController@@QAA@PAUTCamComBulletCamMode@@@Z
// FUNCTION: SHH360 0x82a5cd30 ?Length@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QBAHXZ
// FUNCTION: SHH360 0x82a5cd38 ?Begin@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAAPAPAUTDeathCamPos@TCamComBulletCamMode@@XZ
// FUNCTION: SHH360 0x82a5cd40 ?End@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAAPAPAUTDeathCamPos@TCamComBulletCamMode@@XZ
// FUNCTION: SHH360 0x82a5cde0 ??$DestroyOpt@PAPAUTDeathCamPos@TCamComBulletCamMode@@@detail@opt@@YAXPAPAUTDeathCamPos@TCamComBulletCamMode@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a5cde8 ?IsPtrType@?$type_utils@PAUTDeathCamPos@TCamComBulletCamMode@@@@SA_NXZ
// FUNCTION: SHH360 0x82a5cdf0 ?IsInGlobalHeap@?$type_utils@PAUTDeathCamPos@TCamComBulletCamMode@@@@SA_NPBUTDeathCamPos@TCamComBulletCamMode@@@Z
// FUNCTION: SHH360 0x82a5ce20 ??$UninitializedCopyOpt@PAPAUTDeathCamPos@TCamComBulletCamMode@@PAPAU12@@detail@opt@@YAXPAPAUTDeathCamPos@TCamComBulletCamMode@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a5ce48 ??$MoveOpt@PAUTDeathCamPos@TCamComBulletCamMode@@@detail@opt@@YAXPAPAUTDeathCamPos@TCamComBulletCamMode@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a5cf70 ??A?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAAAAPAUTDeathCamPos@TCamComBulletCamMode@@H@Z
// FUNCTION: SHH360 0x82a5cfe8 ??$Destroy@PAPAUTDeathCamPos@TCamComBulletCamMode@@@opt@@YAXPAPAUTDeathCamPos@TCamComBulletCamMode@@0@Z
// FUNCTION: SHH360 0x82a5cff0 ??$UninitializedCopy@PAPAUTDeathCamPos@TCamComBulletCamMode@@PAPAU12@@opt@@YAXPAPAUTDeathCamPos@TCamComBulletCamMode@@00@Z
// FUNCTION: SHH360 0x82a5d0c0 ??$Move@PAPAUTDeathCamPos@TCamComBulletCamMode@@PAPAU12@@opt@@YAXPAPAUTDeathCamPos@TCamComBulletCamMode@@00@Z
// FUNCTION: SHH360 0x82a5dd58 ?GetRTTIName@TCamComBulletCamMode@@SAPBDXZ
// FUNCTION: SHH360 0x82a5dd90 ?GetRTTI@TCamComBulletCamMode@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a5dec8 ??1TCamComBulletCamMode@@UAA@XZ
