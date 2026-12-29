// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComAim.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
#include "ICameraControl.h"
#include "StdMathTrig.h"
#include "GO.h"
#include "ICharacter.h"
#include "CharacterInventory.h"
#include "IWeapon.h"
#include "CameraTools.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include <limits.h>
// include: c:\slayer\PC
#include "GCoreReal.h"







































float GetPercentageOfRange(const TCamComAim::TSHVCamComAimPath& path, int index) // FUNCTION: SHH 0x10ceeb00 // FUNCTION: SHH360 0x82a51b58
{
	return (path.m_dPath[index + 1].m_locationInRange - path.m_dPath[index].m_locationInRange) / (path.m_rangeMax - path.m_rangeMin);
}

float GetInterpT(const TCamComAim::TSHVCamComAimPath& path, int index) // FUNCTION: SHH 0x10ceeb60 // FUNCTION: SHH360 0x82a51bb0
{
	return path.m_dPath[index + 1].m_locationInRange - path.m_dPath[index].m_locationInRange;
}

void SetUpInterp(TCameraInterpPRF& interp, const TCamComAim::TSHVCamComAimPath& path, const TArray<TCamComAim::TSHVCamComAimWaypoint> dWaypoints, int index) // FUNCTION: SHH 0x10ceebb0 // FUNCTION: SHH360 0x82a53400
{	TCameraPRF start;
	TCameraPRF end;
	TMatrix3 rotationMatrix;

	start.m_pos = dWaypoints[path.m_dPath[index].m_waypointIndex].m_offset;
	Matrix3Construct(rotationMatrix, (float)(dWaypoints[path.m_dPath[index].m_waypointIndex].m_pitch * -GCORE_REAL(1.0)), dWaypoints[path.m_dPath[index].m_waypointIndex].m_yaw, 0.0f);
	start.m_rot = MQuatFromMatrix3(rotationMatrix);

	end.m_pos = dWaypoints[path.m_dPath[index + 1].m_waypointIndex].m_offset;
	Matrix3Construct(rotationMatrix, (float)(dWaypoints[path.m_dPath[index + 1].m_waypointIndex].m_pitch * -GCORE_REAL(1.0)), dWaypoints[path.m_dPath[index + 1].m_waypointIndex].m_yaw, 0.0f);
	end.m_rot = MQuatFromMatrix3(rotationMatrix);

	interp.Init(start, end, path.m_dPath[index].m_eInterpType, GetInterpT(path, index));
}





TINTERPTYPE GetInterpTypeFromString(const TString& interType) // FUNCTION: SHH 0x10ceef20 // FUNCTION: SHH360 0x82a50d90
{
	for (int i = 0; g_pInterpModes[i]; ++i)
	{
		if (StrICmp(interType.GetBufPtr(), g_pInterpModes[i]) == 0)
		{
			return (TINTERPTYPE)i;
		}
	}

	return ITP_NONE;
}


int CompareSHVCamComAimPathEntry(const TCamComAim::TSHVCamComAimPathPoint* path1, const TCamComAim::TSHVCamComAimPathPoint* path2) // FUNCTION: SHH 0x10ceef80 // FUNCTION: SHH360 0x82a50e00
{
	if (path1->m_locationInRange < path2->m_locationInRange)
	{
		return -1;
	}
	else if (path1->m_locationInRange == path2->m_locationInRange)
	{

		ASSERTMSG(FALSE, TString("Invalid TSHVCamComAimPathPoint the location field of two path points cannot be equal"));
		return 0;
	}
	else
	{

		return 1;
	}
}










































TCamComAim::TCamComAim() : m_path(0), m_defaultPath(-1), m_pathPointIndex(0), m_bRotatePlayerToFaceCamera(false), m_playerRotationTime(0.0f), m_timer(0.0f), m_scaledRotationTime(10.0f) // FUNCTION: SHH 0x10cef0a0 // FUNCTION: SHH360 0x82a54830
{
}





TCamComAim::~TCamComAim() // FUNCTION: SHH 0x10cef180 // FUNCTION: SHH360 0x82a54af0
{
}





void TCamComAim::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cef200 // FUNCTION: SHH360 0x82a574a8
{
	f.XML_ElementList("Path", m_dPaths, INT_MAX);
	f.XML_ElementList("Waypoint", m_dWaypoints, INT_MAX);
	f.XML_Attr("PlayerRotationTime", m_playerRotationTime);
	TCameraControlComponentBase::XML_Serialize(f);
}





















// FUNCTION: SHH 0x10cef270 ?ModifyCameraData@TCamComAim@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // MATCH-PENDING: R17, two code-free statements (line 237, after the rotation block) at X360 _d lines 240-244 (no code there; owner ruling 2026-12-11) // STUB: SHH360 0x82a51bf8
void TCamComAim::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime)
{


	ASSERT(m_dPaths.Length() > 0);
	IObject* pObject = TGO::GetPlayer();
	ASSERT(pObject->IsTypeOf( GETID( ICharacter ) ));
	ICharacter* pPlayer = (ICharacter*)pObject;
	if (!pPlayer)
		return;
	IPickup* pPickup = 0;
	if (pPlayer->Inventory())
	{
		pPickup = pPlayer->Inventory()->HeldItem();
	}
	const TSHVCamComAimPath& path = m_dPaths[m_path];
	if (m_bRotatePlayerToFaceCamera && m_timer < m_scaledRotationTime)
	{
		m_timer += modified.m_elapsed;
		float t = m_timer / m_scaledRotationTime;
		t = MClamp(t, 0.0f, 1.0f);
		TMatrix4 newPlayerMat(pPlayer->Mtx_GetWorld());
		newPlayerMat.rz = TGO::Interpolate(m_oldPlayerzForPlayerPositioning, m_oldCameraZForPlayerPositioning, t);
		newPlayerMat.rz.Normalize();
		newPlayerMat.rx = TVector::UNITY % newPlayerMat.rz;
		newPlayerMat.rx.Normalize();
		newPlayerMat.ry = newPlayerMat.rz % newPlayerMat.rx;
		pPlayer->Mtx_SetWorld(newPlayerMat, true);
		TRnd3DPrim::CoordinateSystem(newPlayerMat, TVector(20.0f, 20.0f, 20.0f), TVector(0.0f, 0.0f, 0.0f), 1.0f, false, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), TRGBA(1.0f, 0.0f, 1.0f, 0.0f), TRGBA(1.0f, 0.0f, 0.0f, 1.0f), -1);
	} if (0) {} if (0) {}
	const TMatrix4& playerMatrix = pPlayer->Mtx_GetWorld();
	TMatrix4 offsetMatrix;
	m_interp.GetMat(offsetMatrix);
	{
		TMatrix4 temp;
		Matrix4Mul(&temp, &offsetMatrix, &playerMatrix);
		offsetMatrix = temp;
		offsetMatrix.Normalize();
	}
	{
		float targetYaw = MATan(offsetMatrix.rz.x, offsetMatrix.rz.z);
		float yawDiff = m_currentYaw - targetYaw;
		if (MAbs(yawDiff) > 1.5707963267948966f)
		{
			if (m_currentYaw > 3.1415926535897932f)
				m_currentYaw -= 6.2831853071795865f;
			else
				m_currentYaw += 6.2831853071795865f;
		}
		m_currentYaw = Smooth(m_currentYaw, targetYaw, m_yawSmoothingVelocity, path.m_yawSmoothingTime, modified.m_elapsed);
		yawDiff = m_currentYaw - targetYaw;
		TMatrix4 out = MMatrixFromAxisAng(yawDiff, TVector::UNITY);
		TMatrix4 temp;
		Matrix4Mul(&temp, &out, &offsetMatrix);
		offsetMatrix = temp;
		offsetMatrix.Normalize();
	}
	TVector focusPos = offsetMatrix.rz * path.m_lengthToTarget + offsetMatrix.rl;
	TVector targetCameraPos;
	targetCameraPos.x = offsetMatrix.rl.x;
	targetCameraPos.y = offsetMatrix.rl.y;
	targetCameraPos.z = offsetMatrix.rl.z;
	m_currentCameraPosition = targetCameraPos;
	modified.m_pos = m_currentCameraPosition;
	modified.m_foc = focusPos;
}




































































































































































































































































void TCamComAim::Trigger() // FUNCTION: SHH 0x10cefba0 // FUNCTION: SHH360 0x82a562e0
{
	ResetVariables();
}










void TCamComAim::UnTrigger() // FUNCTION: SHH 0x10cefbc0 // FUNCTION: SHH360 0x82a50ea8
{
}










void TCamComAim::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10cefbd0 // FUNCTION: SHH360 0x82a562e8
{
	ResetVariables();
}










void TCamComAim::ResetVariables() // FUNCTION: SHH 0x10cefbf0 // FUNCTION: SHH360 0x82a556a0
{
	ASSERT(m_dPaths.Length() > 0);
	IObject* pObject = TGO::GetPlayer();
	ASSERT(pObject->IsTypeOf( GETID( ICharacter ) ));
	ICharacter* pPlayer = (ICharacter*)pObject;
	if (!pPlayer)
		return;
	IPickup* pPickup = 0;
	if (pPlayer->Inventory())
	{
		pPickup = pPlayer->Inventory()->HeldItem();
	}

	if (!pPickup)
	{
		return;
	}

	m_path = -1;
	IWeapon* pWeapon = rtti_cast<IWeapon>(pPickup);
	ASSERT(pWeapon);
	for (int i = m_dPaths.Length() - 1; i >= 0; --i)
	{
		if (pWeapon->m_name == m_dPaths[i].m_weaponName)
		{
			m_path = i;
			break;
		}
	}

	if (m_path < 0)
	{
		ASSERTMSG(m_defaultPath >= 0, TString("SHVCamComAim has no defualt path and there is a weapon %s with no path please supply a default path or a path for all weapons", *pPickup->GetPickupName()));
		m_path = m_defaultPath;
	}

	const TSHVCamComAimPath& path = m_dPaths[m_path];
	ASSERTMSG(path.m_bPathValid, TString("SHVCamComAim trying to use an invalid path for weapon %s", *pPickup->GetPickupName()));

	int j = 1;
	float startingLocation = MASin(TGO::GetCamera()->Mtx_GetWorld().rz.y);
	startingLocation = MClamp(startingLocation, path.m_rangeMin, path.m_rangeMax);
	while (path.m_dPath[j].m_locationInRange < startingLocation && j < path.m_dPath.Length() - 1)
	{
		++j;
	}

	m_pathPointIndex = j - 1;
	SetUpInterp(m_interp, path, m_dWaypoints, m_pathPointIndex);
	m_interp.Tick(startingLocation - path.m_dPath[m_pathPointIndex].m_locationInRange);

	TMatrix4 playerMatrix;
	playerMatrix = pPlayer->Mtx_GetWorld();
	TMatrix4 offsetMatrix;
	m_interp.GetMat(offsetMatrix);
	TMatrix4 temp;
	Matrix4Mul(&temp, &offsetMatrix, &playerMatrix);
	m_currentYaw = MASin(temp.rz.y) * 57.29578f;
	m_currentYaw = MATan(temp.rz.x, temp.rz.z);
	m_currentCameraPosition = temp.rl;
	m_yawSmoothingVelocity = 0.0f;
	m_positionSmoothingVelocity.Zero();
	m_bColliding = false;



	m_oldCameraZForPlayerPositioning = TGO::GetCamera()->Mtx_GetWorld().rz;
	m_oldCameraZForPlayerPositioning.y = 0.0f;
	m_oldPlayerzForPlayerPositioning = pPlayer->Mtx_GetWorld().rz;
	m_scaledRotationTime = (MACos(m_oldCameraZForPlayerPositioning ^ m_oldPlayerzForPlayerPositioning) / 6.2831853071795865f) * m_playerRotationTime;
	m_timer = 0.0f;
}





























































void TCamComAim::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10cf07d0 // FUNCTION: SHH360 0x82a53ee0
{
	IObject* pPlayer = TGO::GetPlayer();
	if (!pPlayer)
		return;
	const TMatrix4& PlayerMatrix = pPlayer->Mtx_GetWorld();
	TMatrix4 offsetMatrix;
	m_interp.GetMat(offsetMatrix);
	offsetMatrix.Normalize();
	TMatrix4 temp;
	Matrix4Mul(&temp, &offsetMatrix, &PlayerMatrix);
	TVector cameraFocus = temp.rz * m_dPaths[m_path].m_lengthToTarget + temp.rl;
	float offsetPitch = MASin(offsetMatrix.rz.y) * 57.29578f;
	float offsetYaw = MATan(offsetMatrix.rz.x, offsetMatrix.rz.z) * 57.29578f;
	dStrings.Add(TColorString(g_colorCyan, "    << CamComAim >>"));
	dStrings.Add(TColorString(g_colorWhite, TString("      weapon name %s", *m_dPaths[m_path].m_weaponName)));
	dStrings.Add(TColorString(g_colorWhite, TString("      current offset: <%.3f %.3f %.3f>", temp.rl.x, temp.rl.y, temp.rl.z)));
	dStrings.Add(TColorString(g_colorWhite, TString("      camera focus:  <%.3f %.3f %.3f>", cameraFocus.x, cameraFocus.y, cameraFocus.z)));
	dStrings.Add(TColorString(g_colorWhite, TString("      camera offset pitch: <%.3f>", offsetPitch)));
	dStrings.Add(TColorString(g_colorWhite, TString("      camera offset yaw: <%.3f>", offsetYaw)));
	dStrings.Add(TColorString(g_colorWhite, TString("      location <%.3f>", (m_interp.m_elapsed + m_dPaths[m_path].m_dPath[m_pathPointIndex].m_locationInRange) * 57.29578f)));
	int waypointIndex = m_dPaths[m_path].m_dPath[m_pathPointIndex].m_waypointIndex;
	dStrings.Add(TColorString(g_colorWhite, TString("      current path point pitch and yaw:  %.3f deg %.3f deg", m_dWaypoints[waypointIndex].m_pitch * 57.29578f, m_dWaypoints[waypointIndex].m_yaw * 57.29578f)));
	waypointIndex = m_dPaths[m_path].m_dPath[m_pathPointIndex + 1].m_waypointIndex;
	dStrings.Add(TColorString(g_colorWhite, TString("      next path point pitch and yaw:  %.3f deg %.3f deg", m_dWaypoints[waypointIndex].m_pitch * 57.29578f, m_dWaypoints[waypointIndex].m_yaw * 57.29578f)));
	TRnd3DPrim::Sphere(temp.rl, 2.0f, TRGBA(0.0f, 0.0f, 1.0f, 1.0f), 12, 12, false, false, -1);
	TRnd3DPrim::Sphere(cameraFocus, 2.0f, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), 12, 12, false, false, -1);
}

















































void TCamComAim::BlendFinal(bool BlendingIn) // FUNCTION: SHH 0x10cf1730 // FUNCTION: SHH360 0x82a50eb0
{
}










void TCamComAim::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10cf1740 // FUNCTION: SHH360 0x82a55c10
{
	if (pScriptMessage)
	{
		MessageId = pScriptMessage->m_MessageId;
	}

	if (MessageId == SCRIPT_MESSAGE_SET_PRECISION_CAM_LOCATION)
	{
		TFloatMessage* floatMessage = (TFloatMessage*)pScriptMessage;
		const TSHVCamComAimPath& path = m_dPaths[m_path];
		int j = 1;
		float startingLocation = floatMessage->m_Value;
		startingLocation = MClamp(startingLocation, path.m_rangeMin, path.m_rangeMax);
		while (path.m_dPath[j].m_locationInRange < startingLocation && j < path.m_dPath.Length() - 1)
		{
			++j;
		}
		m_pathPointIndex = j - 1;
		SetUpInterp(m_interp, path, m_dWaypoints, m_pathPointIndex);
		m_interp.Tick(startingLocation - path.m_dPath[m_pathPointIndex].m_locationInRange);
	}
	if (MessageId == SCRIPT_MESSAGE_UPDATE_PRECISION_CAM_LOCATION)
	{
		TFloatMessage* floatMessage = (TFloatMessage*)pScriptMessage;
		const TSHVCamComAimPath& path = m_dPaths[m_path];
		float deltaRange = floatMessage->m_Value - (m_interp.m_elapsed + path.m_dPath[m_pathPointIndex].m_locationInRange);

		if (m_interp.m_elapsed + deltaRange > GetInterpT(path, m_pathPointIndex))
		{
			if (m_pathPointIndex == path.m_dPath.Length() - 2)
			{
				m_interp.m_elapsed = GetInterpT(path, m_pathPointIndex);
			}
			else
			{
				float interpElapsedTime = (m_interp.m_elapsed + deltaRange) - GetInterpT(path, m_pathPointIndex);
				bool bTickToEnd = true;
				++m_pathPointIndex;

				while (m_pathPointIndex < path.m_dPath.Length() - 2)
				{
					if (interpElapsedTime < GetInterpT(path, m_pathPointIndex))
					{
						bTickToEnd = false;
						break;
					}
					interpElapsedTime -= GetInterpT(path, m_pathPointIndex);
					++m_pathPointIndex;
				}
				SetUpInterp(m_interp, path, m_dWaypoints, m_pathPointIndex);

				if (bTickToEnd && interpElapsedTime > GetInterpT(path, m_pathPointIndex))
				{
					m_interp.Tick(GetInterpT(path, m_pathPointIndex));
				}
				else
				{
					m_interp.Tick(interpElapsedTime);
				}
			}
		}
		else if (m_interp.m_elapsed + deltaRange < 0.0f)
		{
			if (m_pathPointIndex == 0)
			{
				m_interp.m_elapsed = 0.0f;
			}
			else
			{
				--m_pathPointIndex;
#ifdef _XBOX
				float interpElapsedTime = GetInterpT(path, m_pathPointIndex) + deltaRange + m_interp.m_elapsed;
#else
				float interpElapsedTime = (m_interp.m_elapsed + deltaRange) + GetInterpT(path, m_pathPointIndex);
#endif
				bool bTickToEnd = true;
				while (m_pathPointIndex > 0)
				{
					if (interpElapsedTime > 0.0f)
					{
						bTickToEnd = false;
						break;
					}
					interpElapsedTime += GetInterpT(path, m_pathPointIndex);
					--m_pathPointIndex;
				}
				SetUpInterp(m_interp, path, m_dWaypoints, m_pathPointIndex);
				if (!bTickToEnd || interpElapsedTime > 0.0f)
				{
					m_interp.Tick(interpElapsedTime);
				}
			}
		}
		else
		{
			m_interp.Tick(deltaRange);
		}
	}
	else if (MessageId == SCRIPT_MESSAGE_SET_PERCESION_CAM_ROTATE_PLAYER_TO_FACE_CAMERA)
	{
		TBoolMessage* pBoolMessage = (TBoolMessage*)pScriptMessage;
		m_bRotatePlayerToFaceCamera = pBoolMessage->m_Value;
		if (m_bRotatePlayerToFaceCamera)
		{
			m_pOwner->SetPriority(CAM_PRIO_SPECIAL);
		}
		else
		{
			m_pOwner->SetPriority(CAM_PRIO_NAV);
		}
	}
}





























































void TCamComAim::SwitchCameraSettings(const TIDString& SettingsName) // FUNCTION: SHH 0x10cf1e00 // FUNCTION: SHH360 0x82a50eb8
{
}




















void TCamComAim::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10cf1e10 // FUNCTION: SHH360 0x82a52bb8
{
	TCameraControlComponentBase::Init(pOwner);
	for (int i = m_dPaths.Length() - 1; i >= 0; --i)
	{
		m_dPaths[i].CheckPath(m_dWaypoints);
		if (m_dPaths[i].m_weaponName == TString("Default"))
		{
			if (m_defaultPath != -1)
			{
				Warning(WARNING_Scripting, TString("SHVCamComAim has multiple default paths specified only one can be used please remove duplicate paths"));
			}
			m_defaultPath = i;
		}
	}
}






void TCamComAim::TSHVCamComAimWaypoint::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cf1fc0 // FUNCTION: SHH360 0x82a56128
{
	f.XML_Attr("Name", m_name);
	f.XML_Attr("Pitch", m_pitch);
	f.XML_Element("Offset", m_offset, 0, "id");
	f.XML_Attr("Yaw", m_yaw);
}


TCamComAim::TSHVCamComAimWaypoint::TSHVCamComAimWaypoint() : m_name(""), m_offset(0.0f, 0.0f, 0.0f), m_pitch(0.0f), m_yaw(0.0f) // FUNCTION: SHH 0x10cf2030 // FUNCTION: SHH360 0x82a518a0
{
}


void TCamComAim::TSHVCamComAimPathPoint::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cf20b0 // FUNCTION: SHH360 0x82a54b40
{
	f.XML_Attr("WaypointName", m_waypointName);
	f.XML_Attr("PathLocationInRange", m_locationInRange);
	f.XML_Attr("InterpolationType", m_interpName);
}


TCamComAim::TSHVCamComAimPathPoint::TSHVCamComAimPathPoint() : m_waypointName(""), m_locationInRange(0.0f), m_waypointIndex(-1), m_interpName("Linear"), m_eInterpType(ITP_NONE), m_bAlreadyChecked(false) // FUNCTION: SHH 0x10cf2100 // FUNCTION: SHH360 0x82a50ec0
{
}


bool TCamComAim::TSHVCamComAimPathPoint::CheckPathPoint(TArray<TSHVCamComAimWaypoint>& dWaypoints) // FUNCTION: SHH 0x10cf2190 // FUNCTION: SHH360 0x82a52198
{
	if (m_bAlreadyChecked)
		return true;

	m_bAlreadyChecked = true;

	for (int i = dWaypoints.Length() - 1; i >= 0; --i)
	{
		if (m_waypointName == dWaypoints[i].m_name)
		{
			m_waypointIndex = i;
			dWaypoints[i].m_pitch = dWaypoints[i].m_pitch * (3.14159265f / 180.0f);
			dWaypoints[i].m_yaw = dWaypoints[i].m_yaw * (3.14159265f / 180.0f);
			break;
		}
	}

	m_eInterpType = GetInterpTypeFromString(m_interpName);

	if (m_waypointIndex < 0)
	{
		Warning(WARNING_Scripting, TString("TSHVCamComAimPathPoint has invalid waypoint %s", m_waypointName.GetBufPtr()));
		return false;
	}

	if (m_eInterpType == ITP_NONE)
	{
		Warning(WARNING_Scripting, TString("TSHVCamComAimPathPoint has unknown interpolation type %s", m_interpName.GetBufPtr()));
		return false;
	}

	m_locationInRange *= (3.14159265f / 180.0f);
	return true;
}



void TCamComAim::TSHVCamComAimPath::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cf2470 // FUNCTION: SHH360 0x82a562f0
{
	f.XML_ElementList("PathPoint", m_dPath, INT_MAX);
	f.XML_Attr("WeaponName", m_weaponName);
	f.XML_Attr("YawSmoothingTime", m_yawSmoothingTime);
	f.XML_Attr("ToTargetLength", m_lengthToTarget);
	f.XML_Attr("CollisionSmoothingTime", m_collisionSmoothingTime);
	f.XML_Attr("RangeMin", m_rangeMin);
	f.XML_Attr("RangeMax", m_rangeMax);
}
bool TCamComAim::TSHVCamComAimPath::CheckPath(TArray<TSHVCamComAimWaypoint>& dWaypoints) // FUNCTION: SHH 0x10cf2510 // FUNCTION: SHH360 0x82a523c0
{
	if (m_dPath.Length() == 0)
	{
		Warning(WARNING_Scripting, TString("Camera Control Component Aim Path for weapon %s has no path points precision camera will NOT function for this weapon", m_weaponName.GetBufPtr()));
		m_bPathValid = false;
		return m_bPathValid;
	}

	if (m_yawSmoothingTime < 0.0)
	{
		Warning(WARNING_Scripting, TString("Camera Control Component Aim Path for weapon %s has invalid Yaw Smoothing value", m_weaponName.GetBufPtr()));
		m_bPathValid = false;
	}

	if (m_rangeMin > m_rangeMax)
	{
		Warning(WARNING_Scripting, TString("Camera Control Component Aim Path for weapon %s has invalid Range min > max", m_weaponName.GetBufPtr()));
		m_bPathValid = false;
	}

	if (m_lengthToTarget <= 0.0)
	{
		Warning(WARNING_Scripting, TString("Camera Control Component Aim Path for weapon %s has invalid To Target Length value", m_weaponName.GetBufPtr()));
		m_bPathValid = false;
	}

	if (m_collisionSmoothingTime < 0.0)
	{
		Warning(WARNING_Scripting, TString("Camera Control Component Aim Path for weapon %s has invalid collision smoothing value", m_weaponName.GetBufPtr()));
		m_bPathValid = false;
	}

	for (int i = m_dPath.Length() - 1; i >= 0; --i)
	{
		if (!m_dPath[i].CheckPathPoint(dWaypoints))
		{
			Warning(WARNING_Scripting, TString("Camera Control Component Aim Path for weapon %s has an invalid path point", m_weaponName.GetBufPtr()));
			m_bPathValid = false;
		}
	}

	m_rangeMax *= (3.14159265f / 180.0f);
	m_rangeMin *= (3.14159265f / 180.0f);

	if (m_bPathValid)
	{
		m_dPath.Sort(CompareSHVCamComAimPathEntry);
	}

	return m_bPathValid;
}























TCamComAim::TSHVCamComAimPath::TSHVCamComAimPath() : m_weaponName(""), m_rangeMin(0.0f), m_rangeMax(0.0f), m_lengthToTarget(1.0f), m_yawSmoothingTime(0.0f), m_collisionSmoothingTime(0.0f), m_bPathValid(true) // FUNCTION: SHH 0x10cf2b20 // FUNCTION: SHH360 0x82a53688
{
}




// FUNCTION: SHH 0x10cf3f50 ??_GTCamComAim@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a54db8
// FUNCTION: SHH 0x10cf4d40 ??_G?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a53000
// FUNCTION: SHH 0x10cf4e80 ??_E?$TArray@UTSHVCamComAimPath@TCamComAim@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a54650
// FUNCTION: SHH 0x10cf4ec0 ??_E?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a53050
// FUNCTION: SHH 0x10cf6570 ??1TSHVCamComAimPath@TCamComAim@@QAE@XZ // Body requires reconstruction.  // FUNCTION: SHH360 0x82a530a0
// FUNCTION: SHH 0x10cf65d0 ??1TSHVCamComAimWaypoint@TCamComAim@@QAE@XZ // Body requires reconstruction.  // FUNCTION: SHH360 0x82a51490
// FUNCTION: SHH 0x10cf65f0 ??1TSHVCamComAimPathPoint@TCamComAim@@QAE@XZ // Body requires reconstruction.  // FUNCTION: SHH360 0x82a51498
// FUNCTION: SHH 0x10cf6a50 ??0TSHVCamComAimPathPoint@TCamComAim@@QAE@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a514f8
// FUNCTION: SHH 0x10cf6b00 ??0TSHVCamComAimPath@TCamComAim@@QAE@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a54c90
// FUNCTION: SHH 0x10cf6bd0 ??0TSHVCamComAimWaypoint@TCamComAim@@QAE@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a519d8
// FUNCTION: SHH 0x10cf7ca0 ??4TSHVCamComAimPathPoint@TCamComAim@@QAEAAU01@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a51640
// FUNCTION: SHH 0x10cf7d20 ??4TSHVCamComAimPath@TCamComAim@@QAEAAU01@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a54d28
// FUNCTION: SHH 0x10cf43e0 ??0?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82a54e28
template TArray<TCamComAim::TSHVCamComAimWaypoint>::TArray(TArray<TCamComAim::TSHVCamComAimWaypoint> const&);
// FUNCTION: SHH 0x10cf44b0 ??0?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAE@XZ // FUNCTION: SHH360 0x82a51028
template TArray<TCamComAim::TSHVCamComAimWaypoint>::TArray();
// FUNCTION: SHH 0x10cf4530 ??1?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@UAE@XZ // FUNCTION: SHH360 0x82a52ec0
template TArray<TCamComAim::TSHVCamComAimWaypoint>::~TArray();
// FUNCTION: SHH 0x10cf4630 ?OnHeapSwitch@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@UAEXXZ // FUNCTION: SHH360 0x82a51080
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::OnHeapSwitch();
// FUNCTION: SHH 0x10cf4670 ?OnHeapReset@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@UAEXXZ // FUNCTION: SHH360 0x82a52f68
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::OnHeapReset();
// FUNCTION: SHH 0x10cf5440 ?At@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEAAUTSHVCamComAimWaypoint@TCamComAim@@H@Z // FUNCTION: SHH360 0x82a51370
template TCamComAim::TSHVCamComAimWaypoint& TArray<TCamComAim::TSHVCamComAimWaypoint>::At(int);
// FUNCTION: SHH 0x10cf5530 ?At@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QBEABUTSHVCamComAimWaypoint@TCamComAim@@H@Z // FUNCTION: SHH360 0x82a51400
template TCamComAim::TSHVCamComAimWaypoint const& TArray<TCamComAim::TSHVCamComAimWaypoint>::At(int) const;
// FUNCTION: SHH 0x10cf5620 ?Add@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a54bb0
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::Add(TArray<TCamComAim::TSHVCamComAimWaypoint> const&);
// FUNCTION: SHH 0x10cf68d0 ?SetLength@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEXHABUTSHVCamComAimWaypoint@TCamComAim@@@Z // FUNCTION: SHH360 0x82a53c88
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::SetLength(int, TCamComAim::TSHVCamComAimWaypoint const&);
// FUNCTION: SHH 0x10cf7750 ?Add@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEHABUTSHVCamComAimWaypoint@TCamComAim@@@Z // FUNCTION: SHH360 0x82a53d90
template int TArray<TCamComAim::TSHVCamComAimWaypoint>::Add(TCamComAim::TSHVCamComAimWaypoint const&);
// FUNCTION: SHH 0x10cf7960 ?Erase@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEXPAUTSHVCamComAimWaypoint@TCamComAim@@0@Z // FUNCTION: SHH360 0x82a52898
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::Erase(TCamComAim::TSHVCamComAimWaypoint*, TCamComAim::TSHVCamComAimWaypoint*);
// FUNCTION: SHH 0x10cf7a90 ?SetAllocLength@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEXH@Z // Record move/copy helper stack layout differs from retail. // FUNCTION: SHH360 0x82a53970
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::SetAllocLength(int);
// FUNCTION: SHH 0x10cf7c00 ?Expand@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@AAEXH@Z // FUNCTION: SHH360 0x82a53a90
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::Expand(int);
// FUNCTION: SHH 0x10cf8250 ?Allocate@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@CAPAUTSHVCamComAimWaypoint@TCamComAim@@H@Z // FUNCTION: SHH360 0x82a51798
template TCamComAim::TSHVCamComAimWaypoint* TArray<TCamComAim::TSHVCamComAimWaypoint>::Allocate(int);
// FUNCTION: SHH 0x10cf82a0 ?MoveToNewBuffer@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@AAEXXZ // FUNCTION: SHH360 0x82a53b38
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::MoveToNewBuffer();
// FUNCTION: SHH 0x10cf3f90 ??0?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAE@XZ // FUNCTION: SHH360 0x82a50f28
template TArray<TCamComAim::TSHVCamComAimPathPoint>::TArray();
// FUNCTION: SHH 0x10cf4010 ?OnHeapSwitch@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@UAEXXZ // FUNCTION: SHH360 0x82a50f80
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::OnHeapSwitch();
// FUNCTION: SHH 0x10cf4050 ?OnHeapReset@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@UAEXXZ // FUNCTION: SHH360 0x82a52e28
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::OnHeapReset();
// FUNCTION: SHH 0x10cf4120 ?Sort@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXP6AHPBUTSHVCamComAimPathPoint@TCamComAim@@0@Z@Z // FUNCTION: SHH360 0x82a51908
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::Sort(int (*)(const TCamComAim::TSHVCamComAimPathPoint*, const TCamComAim::TSHVCamComAimPathPoint*));
// FUNCTION: SHH 0x10cf4d80 ??1?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@UAE@XZ // FUNCTION: SHH360 0x82a52d80
template TArray<TCamComAim::TSHVCamComAimPathPoint>::~TArray();
// FUNCTION: SHH 0x10cf4f00 ?At@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEAAUTSHVCamComAimPathPoint@TCamComAim@@H@Z // FUNCTION: SHH360 0x82a510d0
template TCamComAim::TSHVCamComAimPathPoint& TArray<TCamComAim::TSHVCamComAimPathPoint>::At(int);
// FUNCTION: SHH 0x10cf4ff0 ?At@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QBEABUTSHVCamComAimPathPoint@TCamComAim@@H@Z // FUNCTION: SHH360 0x82a51160
template TCamComAim::TSHVCamComAimPathPoint const& TArray<TCamComAim::TSHVCamComAimPathPoint>::At(int) const;
// FUNCTION: SHH 0x10cf50e0 ?Sort@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXHHP6AHPBUTSHVCamComAimPathPoint@TCamComAim@@0@Z@Z // FUNCTION: SHH360 0x82a511f0
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::Sort(int, int, int (*)(const TCamComAim::TSHVCamComAimPathPoint*, const TCamComAim::TSHVCamComAimPathPoint*));
// FUNCTION: SHH 0x10cf6650 ?SetLength@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXHABUTSHVCamComAimPathPoint@TCamComAim@@@Z // FUNCTION: SHH360 0x82a53728
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::SetLength(int, TCamComAim::TSHVCamComAimPathPoint const&);
// FUNCTION: SHH 0x10cf6c60 ??0?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82a54720
template TArray<TCamComAim::TSHVCamComAimPathPoint>::TArray(TArray<TCamComAim::TSHVCamComAimPathPoint> const&);
// FUNCTION: SHH 0x10cf6d30 ?Add@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEHABUTSHVCamComAimPathPoint@TCamComAim@@@Z // FUNCTION: SHH360 0x82a53888
template int TArray<TCamComAim::TSHVCamComAimPathPoint>::Add(TCamComAim::TSHVCamComAimPathPoint const&);
// FUNCTION: SHH 0x10cf6f10 ?Erase@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXPAUTSHVCamComAimPathPoint@TCamComAim@@0@Z // FUNCTION: SHH360 0x82a52788
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::Erase(TCamComAim::TSHVCamComAimPathPoint*, TCamComAim::TSHVCamComAimPathPoint*);
// FUNCTION: SHH 0x10cf7000 ?SetAllocLength@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXH@Z // FUNCTION: SHH360 0x82a53138
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::SetAllocLength(int);
// FUNCTION: SHH 0x10cf7170 ?Expand@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@AAEXH@Z // FUNCTION: SHH360 0x82a53258
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::Expand(int);
// FUNCTION: SHH 0x10cf7dc0 ??4?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a54790
template TArray<TCamComAim::TSHVCamComAimPathPoint>& TArray<TCamComAim::TSHVCamComAimPathPoint>::operator=(TArray<TCamComAim::TSHVCamComAimPathPoint> const&);
// FUNCTION: SHH 0x10cf7ea0 ?Add@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a53e70
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::Add(TArray<TCamComAim::TSHVCamComAimPathPoint> const&);
// FUNCTION: SHH 0x10cf7f30 ?Allocate@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@CAPAUTSHVCamComAimPathPoint@TCamComAim@@H@Z // FUNCTION: SHH360 0x82a51740
template TCamComAim::TSHVCamComAimPathPoint* TArray<TCamComAim::TSHVCamComAimPathPoint>::Allocate(int);
// FUNCTION: SHH 0x10cf7f80 ?MoveToNewBuffer@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@AAEXXZ // FUNCTION: SHH360 0x82a53300
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::MoveToNewBuffer();
// FUNCTION: SHH 0x10cf83e0 ?Reset@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXXZ // FUNCTION: SHH360 0x82a52a08
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::Reset();
// FUNCTION: SHH 0x10cf4150 ??0?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAE@XZ // FUNCTION: SHH360 0x82a50fa8
template TArray<TCamComAim::TSHVCamComAimPath>::TArray();
// FUNCTION: SHH 0x10cf41d0 ??1?$TArray@UTSHVCamComAimPath@TCamComAim@@@@UAE@XZ // FUNCTION: SHH360 0x82a54520
template TArray<TCamComAim::TSHVCamComAimPath>::~TArray();
// FUNCTION: SHH 0x10cf42d0 ?OnHeapSwitch@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@UAEXXZ // FUNCTION: SHH360 0x82a51000
template void TArray<TCamComAim::TSHVCamComAimPath>::OnHeapSwitch();
// FUNCTION: SHH 0x10cf4310 ?OnHeapReset@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@UAEXXZ // FUNCTION: SHH360 0x82a545c0
template void TArray<TCamComAim::TSHVCamComAimPath>::OnHeapReset();
// FUNCTION: SHH 0x10cf52a0 ?At@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEAAUTSHVCamComAimPath@TCamComAim@@H@Z // FUNCTION: SHH360 0x82a512c0
template TCamComAim::TSHVCamComAimPath& TArray<TCamComAim::TSHVCamComAimPath>::At(int);
// FUNCTION: SHH 0x10cf6790 ?SetLength@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXHABUTSHVCamComAimPath@TCamComAim@@@Z // FUNCTION: SHH360 0x82a56fc0
template void TArray<TCamComAim::TSHVCamComAimPath>::SetLength(int, TCamComAim::TSHVCamComAimPath const&);
// FUNCTION: SHH 0x10cf7210 ?Add@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEHABUTSHVCamComAimPath@TCamComAim@@@Z // FUNCTION: SHH360 0x82a57080
template int TArray<TCamComAim::TSHVCamComAimPath>::Add(TCamComAim::TSHVCamComAimPath const&);
// FUNCTION: SHH 0x10cf7450 ?Erase@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXPAUTSHVCamComAimPath@TCamComAim@@0@Z // FUNCTION: SHH360 0x82a554e8
template void TArray<TCamComAim::TSHVCamComAimPath>::Erase(TCamComAim::TSHVCamComAimPath*, TCamComAim::TSHVCamComAimPath*);
// FUNCTION: SHH 0x10cf7540 ?SetAllocLength@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXH@Z // FUNCTION: SHH360 0x82a56a10
template void TArray<TCamComAim::TSHVCamComAimPath>::SetAllocLength(int);
// FUNCTION: SHH 0x10cf76b0 ?Expand@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@AAEXH@Z // FUNCTION: SHH360 0x82a56b28
template void TArray<TCamComAim::TSHVCamComAimPath>::Expand(int);
// FUNCTION: SHH 0x10cf80c0 ?Allocate@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@CAPAUTSHVCamComAimPath@TCamComAim@@H@Z // FUNCTION: SHH360 0x82a51770
template TCamComAim::TSHVCamComAimPath* TArray<TCamComAim::TSHVCamComAimPath>::Allocate(int);
// FUNCTION: SHH 0x10cf8110 ?MoveToNewBuffer@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@AAEXXZ // FUNCTION: SHH360 0x82a56bd0
template void TArray<TCamComAim::TSHVCamComAimPath>::MoveToNewBuffer();


// FUNCTION: SHH 0x10cf4740 ??$XML_ElementList@UTSHVCamComAimPath@TCamComAim@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComAimPath@TCamComAim@@@@H@Z // FUNCTION: SHH360 0x82a57408
// FUNCTION: SHH 0x10cf4940 ??$XML_ElementList@UTSHVCamComAimWaypoint@TCamComAim@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@H@Z // Waypoint list formatter dispatch reserves 96 fewer frame bytes than retail. // FUNCTION: SHH360 0x82a56c60
// FUNCTION: SHH 0x10cf4b40 ??$XML_ElementList@UTSHVCamComAimPathPoint@TCamComAim@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@H@Z // FUNCTION: SHH360 0x82a561b8
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TCamComAim::TSHVCamComAimPathPoint>(char const*, TArray<TCamComAim::TSHVCamComAimPathPoint>&, int);
// FUNCTION: SHH 0x10cf51f0 ??$Destroy@PAUTSHVCamComAimPathPoint@TCamComAim@@@opt@@YAXPAUTSHVCamComAimPathPoint@TCamComAim@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a52728
// FUNCTION: SHH 0x10cf5390 ??$Destroy@PAUTSHVCamComAimPath@TCamComAim@@@opt@@YAXPAUTSHVCamComAimPath@TCamComAim@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a53c18
// FUNCTION: SHH 0x10cf56b0 ??$Destroy@PAUTSHVCamComAimWaypoint@TCamComAim@@@opt@@YAXPAUTSHVCamComAimWaypoint@TCamComAim@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a52758
// FUNCTION: SHH 0x10cf5710 ??$XML_ElementList@UTSHVCamComAimPath@TCamComAim@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPath@TCamComAim@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a572b8
// FUNCTION: SHH 0x10cf58d0 ??$XML_ElementList@UTSHVCamComAimPath@TCamComAim@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPath@TCamComAim@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a57158
// FUNCTION: SHH 0x10cf5a10 ??$XML_ElementList@UTSHVCamComAimPath@TCamComAim@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPath@TCamComAim@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a56d00
// FUNCTION: SHH 0x10cf5be0 ??$XML_ElementList@UTSHVCamComAimWaypoint@TCamComAim@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a563b8
// FUNCTION: SHH 0x10cf5db0 ??$XML_ElementList@UTSHVCamComAimWaypoint@TCamComAim@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a565a0
// FUNCTION: SHH 0x10cf5f00 ??$XML_ElementList@UTSHVCamComAimWaypoint@TCamComAim@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a56748
// FUNCTION: SHH 0x10cf60d0 ??$XML_ElementList@UTSHVCamComAimPathPoint@TCamComAim@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@H@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a54e98
template void TXMLPropertyTextStreamReader::XML_ElementList<TCamComAim::TSHVCamComAimPathPoint>(TXMLPropertyFormatter&, char const*, TArray<TCamComAim::TSHVCamComAimPathPoint>&, int);
// FUNCTION: SHH 0x10cf6270 ??$XML_ElementList@UTSHVCamComAimPathPoint@TCamComAim@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@H@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a55078
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCamComAim::TSHVCamComAimPathPoint>(TXMLPropertyFormatter&, char const*, TArray<TCamComAim::TSHVCamComAimPathPoint>&, int);
// FUNCTION: SHH 0x10cf63a0 ??$XML_ElementList@UTSHVCamComAimPathPoint@TCamComAim@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@H@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a55210
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCamComAim::TSHVCamComAimPathPoint>(TXMLPropertyFormatter&, char const*, TArray<TCamComAim::TSHVCamComAimPathPoint>&, int);
// FUNCTION: SHH 0x10cf6a10 ??$Add@PBUTSHVCamComAimWaypoint@TCamComAim@@@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEXPBUTSHVCamComAimWaypoint@TCamComAim@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a546e0
// FUNCTION: SHH 0x10cf8000 ??$UninitializedCopy@PAUTSHVCamComAimPathPoint@TCamComAim@@PAU12@@opt@@YAXPAUTSHVCamComAimPathPoint@TCamComAim@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a529a8
// FUNCTION: SHH 0x10cf8190 ??$UninitializedCopy@PAUTSHVCamComAimPath@TCamComAim@@PAU12@@opt@@YAXPAUTSHVCamComAimPath@TCamComAim@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a56260
// FUNCTION: SHH 0x10cf8320 ??$UninitializedCopy@PAUTSHVCamComAimWaypoint@TCamComAim@@PAU12@@opt@@YAXPAUTSHVCamComAimWaypoint@TCamComAim@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a533a0
// FUNCTION: SHH 0x10cf84a0 ??$Add@PBUTSHVCamComAimPathPoint@TCamComAim@@@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXPBUTSHVCamComAimPathPoint@TCamComAim@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a53bd8
// FUNCTION: SHH 0x10cf84e0 ??$MoveOpt@PAUTSHVCamComAimPathPoint@TCamComAim@@PAU12@@detail@opt@@YAXPAUTSHVCamComAimPathPoint@TCamComAim@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a51ab8
// FUNCTION: SHH 0x10cf85d0 ??$MoveOpt@PAUTSHVCamComAimPath@TCamComAim@@PAU12@@detail@opt@@YAXPAUTSHVCamComAimPath@TCamComAim@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a55640
// FUNCTION: SHH 0x10cf86c0 ??$MoveOpt@PAUTSHVCamComAimWaypoint@TCamComAim@@PAU12@@detail@opt@@YAXPAUTSHVCamComAimWaypoint@TCamComAim@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a52b28

// FUNCTION: SHH 0x10cf2bd0 static ValidateName // FUNCTION: SHH360 0x82a50c98 static ValidateName

// FUNCTION: SHH360 0x82a50d68 ??1TCameraInterpPRF@@QAA@XZ
// FUNCTION: SHH360 0x82a50d70 ?Tick@TCameraInterpPRF@@QAAXM@Z
// FUNCTION: SHH360 0x82a50d80 ?SetPriority@ICameraControl@@QAAXW4ECameraPriority@@@Z
// FUNCTION: SHH360 0x82a50d88 ?GetPickupName@IPickup@@QAAAAUTString@@XZ
// FUNCTION: SHH360 0x82a50fa0 ?Length@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QBAHXZ
// FUNCTION: SHH360 0x82a51020 ?Length@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QBAHXZ
// FUNCTION: SHH360 0x82a510a0 ?Length@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QBAHXZ
// FUNCTION: SHH360 0x82a510a8 ?Begin@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAAPAUTSHVCamComAimPathPoint@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a510b0 ?End@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAAPAUTSHVCamComAimPathPoint@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a512a0 ?Begin@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAAPAUTSHVCamComAimPath@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a512a8 ?End@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAAPAUTSHVCamComAimPath@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a51348 ?Begin@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAAPAUTSHVCamComAimWaypoint@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a51350 ?End@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAAPAUTSHVCamComAimWaypoint@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a514d0 ?Begin@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QBAPBUTSHVCamComAimWaypoint@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a514d8 ?End@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QBAPBUTSHVCamComAimWaypoint@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a51560 ??_GTSHVCamComAimPathPoint@TCamComAim@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a515c0 ??_GTSHVCamComAimWaypoint@TCamComAim@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a51610 ?Back@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAAAAUTSHVCamComAimPathPoint@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a51620 ?Back@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAAAAUTSHVCamComAimPath@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a51630 ?Back@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAAAAUTSHVCamComAimWaypoint@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a516a8 ??4TSHVCamComAimWaypoint@TCamComAim@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82a51710 ?IsPtrType@?$type_utils@UTSHVCamComAimPathPoint@TCamComAim@@@@SA_NXZ
// FUNCTION: SHH360 0x82a51718 ?IsInGlobalHeap@?$type_utils@UTSHVCamComAimPathPoint@TCamComAim@@@@SA_NABUTSHVCamComAimPathPoint@TCamComAim@@@Z
// FUNCTION: SHH360 0x82a51720 ?IsPtrType@?$type_utils@UTSHVCamComAimPath@TCamComAim@@@@SA_NXZ
// FUNCTION: SHH360 0x82a51728 ?IsInGlobalHeap@?$type_utils@UTSHVCamComAimPath@TCamComAim@@@@SA_NABUTSHVCamComAimPath@TCamComAim@@@Z
// FUNCTION: SHH360 0x82a51730 ?IsPtrType@?$type_utils@UTSHVCamComAimWaypoint@TCamComAim@@@@SA_NXZ
// FUNCTION: SHH360 0x82a51738 ?IsInGlobalHeap@?$type_utils@UTSHVCamComAimWaypoint@TCamComAim@@@@SA_NABUTSHVCamComAimWaypoint@TCamComAim@@@Z
// FUNCTION: SHH360 0x82a517c8 ?Begin@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QBAPBUTSHVCamComAimPathPoint@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a517d0 ?End@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QBAPBUTSHVCamComAimPathPoint@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a517f0 ??$placement_new@UTSHVCamComAimPathPoint@TCamComAim@@U12@@@YAPAUTSHVCamComAimPathPoint@TCamComAim@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a518f8 ??A?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAAAAUTSHVCamComAimPathPoint@TCamComAim@@H@Z
// FUNCTION: SHH360 0x82a51900 ??A?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QBAABUTSHVCamComAimPathPoint@TCamComAim@@H@Z
// FUNCTION: SHH360 0x82a51918 ??A?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAAAAUTSHVCamComAimPath@TCamComAim@@H@Z
// FUNCTION: SHH360 0x82a51920 ??A?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAAAAUTSHVCamComAimWaypoint@TCamComAim@@H@Z
// FUNCTION: SHH360 0x82a51928 ??A?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QBAABUTSHVCamComAimWaypoint@TCamComAim@@H@Z
// FUNCTION: SHH360 0x82a51930 ??$DestroyOpt@PAUTSHVCamComAimPathPoint@TCamComAim@@@detail@opt@@YAXPAUTSHVCamComAimPathPoint@TCamComAim@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a51988 ??$DestroyOpt@PAUTSHVCamComAimWaypoint@TCamComAim@@@detail@opt@@YAXPAUTSHVCamComAimWaypoint@TCamComAim@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a51a40 ??$UninitializedCopyOpt@PAUTSHVCamComAimPathPoint@TCamComAim@@PAU12@@detail@opt@@YAXPAUTSHVCamComAimPathPoint@TCamComAim@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a51b40 ??$placement_new@UTSHVCamComAimWaypoint@TCamComAim@@U12@@@YAPAUTSHVCamComAimWaypoint@TCamComAim@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a529d8 ??$Move@PAUTSHVCamComAimPathPoint@TCamComAim@@PAU12@@opt@@YAXPAUTSHVCamComAimPathPoint@TCamComAim@@00@Z
// FUNCTION: SHH360 0x82a52aa0 ??$UninitializedCopyOpt@PAUTSHVCamComAimWaypoint@TCamComAim@@PAU12@@detail@opt@@YAXPAUTSHVCamComAimWaypoint@TCamComAim@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a530d8 ??_GTSHVCamComAimPath@TCamComAim@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a533d0 ??$Move@PAUTSHVCamComAimWaypoint@TCamComAim@@PAU12@@opt@@YAXPAUTSHVCamComAimWaypoint@TCamComAim@@00@Z
// FUNCTION: SHH360 0x82a53818 ?Reserve@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a53830 ??$DestroyOpt@PAUTSHVCamComAimPath@TCamComAim@@@detail@opt@@YAXPAUTSHVCamComAimPath@TCamComAim@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a53c48 ?AddAndGet@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAAAAUTSHVCamComAimPathPoint@TCamComAim@@ABU23@@Z
// FUNCTION: SHH360 0x82a53d78 ?Reserve@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a546a0 ?AddAndGet@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAAAAUTSHVCamComAimWaypoint@TCamComAim@@ABU23@@Z
// FUNCTION: SHH360 0x82a54980 ?GetRTTIName@TCamComAim@@SAPBDXZ
// FUNCTION: SHH360 0x82a549b8 ?GetRTTI@TCamComAim@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a54c20 ??$XML_SerializationDelegate@UTSHVCamComAimPathPoint@TCamComAim@@@@YAXAAUTSHVCamComAimPathPoint@TCamComAim@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a54da0 ??$placement_new@UTSHVCamComAimPath@TCamComAim@@U12@@@YAPAUTSHVCamComAimPath@TCamComAim@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a553d0 ??$XML_ElementList@UTSHVCamComAimPathPoint@TCamComAim@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@H@Z
// FUNCTION: SHH360 0x82a555f0 ??$UninitializedCopyOpt@PAUTSHVCamComAimPath@TCamComAim@@PAU12@@detail@opt@@YAXPAUTSHVCamComAimPath@TCamComAim@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a56258 ??$XML_SerializationDelegate@UTSHVCamComAimWaypoint@TCamComAim@@@@YAXAAUTSHVCamComAimWaypoint@TCamComAim@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a562b0 ??$Move@PAUTSHVCamComAimPath@TCamComAim@@PAU12@@opt@@YAXPAUTSHVCamComAimPath@TCamComAim@@00@Z
// FUNCTION: SHH360 0x82a568c8 ??$XML_ElementList@UTSHVCamComAimWaypoint@TCamComAim@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@H@Z
// FUNCTION: SHH360 0x82a56a08 ??$XML_SerializationDelegate@UTSHVCamComAimPath@TCamComAim@@@@YAXAAUTSHVCamComAimPath@TCamComAim@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a56ee8 ??$XML_ElementList@UTSHVCamComAimPath@TCamComAim@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPath@TCamComAim@@@@H@Z
// FUNCTION: SHH360 0x82a57068 ?Reserve@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a57278 ?AddAndGet@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAAAAUTSHVCamComAimPath@TCamComAim@@ABU23@@Z
