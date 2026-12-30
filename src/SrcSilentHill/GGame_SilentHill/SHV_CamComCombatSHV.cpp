// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\StdBitField.h>
#endif
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComCombatSHV.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include <limits.h>
#include "../GScript_SilentHill/SHV_SequenceCategories.h"
#include "StdMathInclude.h"
#ifdef _XBOX
#include "PC/StdMathMatrix_pc.hpp"
#endif
// include: c:\slayer\PC
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
#undef GetObject
#include "GO.h"
#include "ICharacter.h"
#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include <Slayer\standard\StdBitField.h>
#include "../../SrcCore/GCore/TGCoreInterface.h"
#include "StdMathTrig.h"
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "TMeshInfo.h"
#include "GameCharState.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#define EPSILON 0.01f
#include "StdMathLineSeg.h"
#include "StdColor.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "CharacterInventory.h"
#include "ICameraControl.h"
#include "CameraTools.h"
#include "StdCollision.h"
#include "IPickup.h"
#ifdef _XBOX
#define DEFAULT_COLLISION_TRACE_RADIUS 5.0f
#else
#define DEFAULT_COLLISION_TRACE_RADIUS 6.0f
#endif
#include "SHV_Platform.h"

void TCamComCombatSHV::TSHVCamComCombatWaypoint::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0d0f0 // FUNCTION: SHH360 0x82a717c8
{
	f.XML_Attr("Name", m_name);
	f.XML_Element("Offset", m_offset, 0, "id");
	f.XML_Element("TargetOffset", m_targetOffset, 0, "id");
}


TCamComCombatSHV::TSHVCamComCombatWaypoint::TSHVCamComCombatWaypoint() : m_name(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_offset(0.0f, 0.0f, 0.0f), m_targetOffset(0.0f, 0.0f, 0.0f) // FUNCTION: SHH 0x10d0d160 // FUNCTION: SHH360 0x82a66490
{
}



void TCamComCombatSHV::TSHVCamComCombatWaypoint::SetTargetOffsetDistance() // FUNCTION: SHH 0x10d0d200 // FUNCTION: SHH360 0x82a664e8
{


	TVector direction = m_targetOffset - m_offset;
	direction.Normalize();
	m_targetOffset = m_offset + direction * 150.0f;
}
void TCamComCombatSHV::TSHVCamComCombatPathPoint::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0d280 // FUNCTION: SHH360 0x82a6f6b0
{
	f.XML_Attr("WaypointName", m_waypointName);
	f.XML_Attr("LoacationInRange", m_locationInRange);
}

bool TCamComCombatSHV::TSHVCamComCombatPathPoint::CheckPathPoint(TArray<TSHVCamComCombatWaypoint>& dWaypoints) // FUNCTION: SHH 0x10d0d2c0 // FUNCTION: SHH360 0x82a66b88
{
	for (int i = dWaypoints.Length() - 1; i >= 0; --i)
	{
		if (m_waypointName == dWaypoints[i].m_name)
		{
			m_waypointIndex = i;
			return true;
		}
	}
	return false;
}


TCamComCombatSHV::TSHVCamComCombatPathPoint::TSHVCamComCombatPathPoint() : m_waypointName(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_locationInRange(-1.0f), m_waypointIndex(-1) // FUNCTION: SHH 0x10d0d330 // FUNCTION: SHH360 0x82a651d8
{
}



int TCamComCombatSHV::TSHVCamComCombatPathPoint::ComparePathPoints(const TSHVCamComCombatPathPoint* p1, const TSHVCamComCombatPathPoint* p2) // FUNCTION: SHH 0x10d0d370 // FUNCTION: SHH360 0x82a65228
{
	if (p1->m_locationInRange < p2->m_locationInRange)
	{
		return -1;
	}
	else if (p1->m_locationInRange > p2->m_locationInRange)
	{
		return 1;
	}
	return 0;
}
void TCamComCombatSHV::TSHVCamComCombatPath::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0d3c0 // FUNCTION: SHH360 0x82a71c08
{
	f.XML_ElementList("PathPoint", m_dPath, INT_MAX);
	f.XML_Attr("Name", m_name);
	f.XML_Attr("RangeMin", m_rangeMin);
	f.XML_Attr("RangeMax", m_rangeMax);
	if (f.XML_IsReading())
		m_dPath.Sort(TSHVCamComCombatPathPoint::ComparePathPoints);
}
#define ASSERT_PATH_LIMIT(location, limit) ASSERTMSG(MathIsEqual(location,limit,EPSILON), TErrorString("Ivalid Path Specified in CamComCombat path locations must occupy the entire path"))
bool TCamComCombatSHV::TSHVCamComCombatPath::CheckPath(TArray<TSHVCamComCombatWaypoint>& dWaypoints) // FUNCTION: SHH 0x10d0d460 // FUNCTION: SHH360 0x82a66c88
{
	for (int i = m_dPath.Length() - 1; i >= 0; --i)
	{
		if (m_dPath[i].m_locationInRange < m_rangeMin || m_dPath[i].m_locationInRange > m_rangeMax || !m_dPath[i].CheckPathPoint(dWaypoints))
		{
			Warning(WARNING_Scripting, TString("Ivalid Path Specified in CamComCombat"));
			return false;
		}
	}

	TSHVCamComCombatPathPoint& pathPoint = m_dPath[m_dPath.Length() - 1];
	TSHVCamComCombatWaypoint& waypoint = dWaypoints[pathPoint.m_waypointIndex];
	SHV_XBOX_ONLY(ASSERT_PATH_LIMIT(pathPoint.m_locationInRange,m_rangeMax);)
	SHV_PC_ONLY(ASSERT_PATH_LIMIT(pathPoint.m_locationInRange,m_rangeMax);) SHV_XBOX_ONLY(ASSERT_PATH_LIMIT(m_dPath[0].m_locationInRange,m_rangeMin);)
	SHV_PC_ONLY(ASSERT_PATH_LIMIT(m_dPath[0].m_locationInRange,m_rangeMin);)
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer()); SHV_XBOX_ONLY(ASSERT(pCharacter);)
	SHV_PC_ONLY(ASSERT(pCharacter);)
	float playerRadiusSquared = pCharacter->GetPrimaryBoundRadius();
	playerRadiusSquared *= playerRadiusSquared;
	float xzDistanceSquared = waypoint.m_offset.x * waypoint.m_offset.x + waypoint.m_offset.z * waypoint.m_offset.z;
	if (xzDistanceSquared > playerRadiusSquared)
	{
		Warning(WARNING_Scripting, TErrorString("CamComCombat path %s does not meet the restriction that all the last path point must be in the players world collision", m_name.ToCharPtr()));
	}
	m_bPathValid = true;
	return true;
}
#undef ASSERT_PATH_LIMIT




TCamComCombatSHV::TSHVCamComCombatPath::TSHVCamComCombatPath() : m_name(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_rangeMin(0.0f), m_rangeMax(0.0f), m_bPathValid(false) // FUNCTION: SHH 0x10d0d940 // FUNCTION: SHH360 0x82a6bf88
{
}


TVector TCamComCombatSHV::TSHVCamComCombatPath::GetTargetPositionByTValue(float t, TArray<TSHVCamComCombatWaypoint>& dWaypoints) // FUNCTION: SHH 0x10d0d9c0 // FUNCTION: SHH360 0x82a69fb0
{
	if (t * GetPathLength() < m_dPath[0].m_locationInRange)
		return dWaypoints[m_dPath[0].m_waypointIndex].m_targetOffset;

	int index = GetStartPointIndexByTValue(t);
	if (index >= 0)
	{
		float localT = (t * GetPathLength() - m_dPath[index].m_locationInRange) / (m_dPath[index + 1].m_locationInRange - m_dPath[index].m_locationInRange);
		return TGO::Interpolate(dWaypoints[m_dPath[index].m_waypointIndex].m_targetOffset, dWaypoints[m_dPath[index + 1].m_waypointIndex].m_targetOffset, localT);
	}

	return dWaypoints[m_dPath[m_dPath.Length() - 1].m_waypointIndex].m_targetOffset;
}





TVector TCamComCombatSHV::TSHVCamComCombatPath::GetPositionByTValue(float t, TArray<TSHVCamComCombatWaypoint>& dWaypoints) // FUNCTION: SHH 0x10d0dc90 // FUNCTION: SHH360 0x82a6a1e8
{
	if (t * GetPathLength() < m_dPath[0].m_locationInRange)
		return dWaypoints[m_dPath[0].m_waypointIndex].m_offset;

	int index = GetStartPointIndexByTValue(t);
	if (index >= 0)
	{
		float localT = (t * GetPathLength() - m_dPath[index].m_locationInRange) / (m_dPath[index + 1].m_locationInRange - m_dPath[index].m_locationInRange);
		return TGO::Interpolate(dWaypoints[m_dPath[index].m_waypointIndex].m_offset, dWaypoints[m_dPath[index + 1].m_waypointIndex].m_offset, localT);
	}

	return dWaypoints[m_dPath[m_dPath.Length() - 1].m_waypointIndex].m_offset;
}





int TCamComCombatSHV::TSHVCamComCombatPath::GetNumberOfPathPoints() // FUNCTION: SHH 0x10d0df60 // FUNCTION: SHH360 0x82a66598
{
	return m_dPath.Length();
}

TVector TCamComCombatSHV::TSHVCamComCombatPath::GetPositionByPathPointIndex(int index, TArray<TSHVCamComCombatWaypoint>& dWaypoint) // FUNCTION: SHH 0x10d0df80 // FUNCTION: SHH360 0x82a67108
{
	return dWaypoint[m_dPath[index].m_waypointIndex].m_offset;
}

TVector TCamComCombatSHV::TSHVCamComCombatPath::GetTargetPositionByPathPointIndex(int index, TArray<TSHVCamComCombatWaypoint>& dWaypoint) // FUNCTION: SHH 0x10d0dff0 // FUNCTION: SHH360 0x82a67180
{
	return dWaypoint[m_dPath[index].m_waypointIndex].m_targetOffset;
}

float TCamComCombatSHV::TSHVCamComCombatPath::GetLocationInRangeByPathPointIndex(int index) // FUNCTION: SHH 0x10d0e060 // FUNCTION: SHH360 0x82a671f8
{
	return m_dPath.At(index).m_locationInRange;
}

int TCamComCombatSHV::TSHVCamComCombatPath::GetStartPointIndexByTValue(float t) // FUNCTION: SHH 0x10d0e090 // FUNCTION: SHH360 0x82a67220
{

	float pathLocation = t * GetPathLength();
	if (pathLocation < m_dPath[0].m_locationInRange)
		return 0;


	for (int i = 1, pathPointCount = m_dPath.Length(); i < pathPointCount; ++i)
	{
		if (pathLocation < m_dPath[i].m_locationInRange)
		{
			return i - 1;
		}
	}

	return -1;
}

void TCamComCombatSHV::TSHVCamComPathSetEntry::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0e150 // FUNCTION: SHH360 0x82a6f710
{
	f.XML_Attr("StartDistance", m_startDistanceToTarget);
	f.XML_Attr("PathName", m_pathName);
}


TCamComCombatSHV::TSHVCamComPathSetEntry::TSHVCamComPathSetEntry() : m_startDistanceToTarget(0.0f), m_pathName(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_pathIndex(-1) // FUNCTION: SHH 0x10d0e190 // FUNCTION: SHH360 0x82a65258
{
}


bool TCamComCombatSHV::TSHVCamComPathSetEntry::CheckPath(TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0e1d0 // FUNCTION: SHH360 0x82a67310
{
	for (int i = 0, nPaths = dPaths.Length(); i < nPaths; ++i)
	{
		if (m_pathName == dPaths[i].m_name)
		{
			m_pathIndex = i;
			return true;
		}
	}
	return false;
}


int TCamComCombatSHV::TSHVCamComPathSetEntry::ComparePaths(const TSHVCamComPathSetEntry* p1, const TSHVCamComPathSetEntry* p2) // FUNCTION: SHH 0x10d0e240 // FUNCTION: SHH360 0x82a652a8
{
	if (p1->m_startDistanceToTarget < p2->m_startDistanceToTarget)
	{
		return -1;
	}
	else if (p1->m_startDistanceToTarget > p2->m_startDistanceToTarget)
	{
		return 1;
	}
	return 0;
}
void TCamComCombatSHV::TSHVCamComCombatPathSet::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0e280 // FUNCTION: SHH360 0x82a71d28
{
	f.XML_Attr("Name", m_name);
	f.XML_ElementList("Path", m_dPaths, INT_MAX);
	if (f.XML_IsReading())
	{
		m_dPaths.Sort(TSHVCamComPathSetEntry::ComparePaths);
	}
}

TVector TCamComCombatSHV::TSHVCamComCombatPathSet::GetPositionByTValue(float t, TArray<TSHVCamComCombatWaypoint>& dWaypoint, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0e300 // FUNCTION: SHH360 0x82a6a420
{

	SHV_XBOX_ONLY(ASSERT(m_bPathSetValid);)
	SHV_PC_ONLY(ASSERT(m_bPathSetValid);)
	return TGO::Interpolate(dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetPositionByTValue(t, dWaypoint), dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetPositionByTValue(t, dWaypoint), m_t);
}

TVector TCamComCombatSHV::TSHVCamComCombatPathSet::GetTargetPositionByTValue(float t, TArray<TSHVCamComCombatWaypoint>& dWaypoint, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0e490 // FUNCTION: SHH360 0x82a6a550
{

	SHV_XBOX_ONLY(ASSERT(m_bPathSetValid);)
	SHV_PC_ONLY(ASSERT(m_bPathSetValid);)
	return TGO::Interpolate(dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetTargetPositionByTValue(t, dWaypoint), dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetTargetPositionByTValue(t, dWaypoint), m_t);
}

TVector TCamComCombatSHV::TSHVCamComCombatPathSet::GetPositionByPathPointIndex(int index, TArray<TSHVCamComCombatWaypoint>& dWaypoint, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0e620 // FUNCTION: SHH360 0x82a67410
{

	SHV_XBOX_ONLY(ASSERT(m_bPathSetValid);)
	SHV_PC_ONLY(ASSERT(m_bPathSetValid);)
	return TGO::Interpolate(dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetPositionByPathPointIndex(index, dWaypoint), dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetPositionByPathPointIndex(index, dWaypoint), m_t);
}

TVector TCamComCombatSHV::TSHVCamComCombatPathSet::GetTargetPositionByPathPointIndex(int index, TArray<TSHVCamComCombatWaypoint>& dWaypoint, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0e7a0 // FUNCTION: SHH360 0x82a67550
{

	SHV_XBOX_ONLY(ASSERT(m_bPathSetValid);)
	SHV_PC_ONLY(ASSERT(m_bPathSetValid);)
	return TGO::Interpolate(dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetTargetPositionByPathPointIndex(index, dWaypoint), dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetTargetPositionByPathPointIndex(index, dWaypoint), m_t);
}

int TCamComCombatSHV::TSHVCamComCombatPathSet::GetNearPathIndexByDistance(float distance, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0e920 // FUNCTION: SHH360 0x82a67690
{

	SHV_XBOX_ONLY(ASSERT(m_bPathSetValid);)
	SHV_PC_ONLY(ASSERT(m_bPathSetValid);)
	if (distance < m_dPaths[0].m_startDistanceToTarget)
	{
		return 0;
	}

	for (int i = 0, end = m_dPaths.Length() - 1; i < end; ++i)
	{
		if (distance < m_dPaths[i + 1].m_startDistanceToTarget && distance > m_dPaths[i].m_startDistanceToTarget)
		{
			return i;
		}
	}


	return m_dPaths.Length() - 1;
}
int TCamComCombatSHV::TSHVCamComCombatPathSet::GetFarPathIndexByDistance(float distance, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0ea20 // FUNCTION: SHH360 0x82a677c0
{

	SHV_XBOX_ONLY(ASSERT(m_bPathSetValid);)
	SHV_PC_ONLY(ASSERT(m_bPathSetValid);)
	if (m_dPaths.Length() == 1 || distance >= m_dPaths[m_dPaths.Length() - 1].m_startDistanceToTarget)
	{
		return m_dPaths.Length() - 1;
	}

	for (int i = 0, end = m_dPaths.Length() - 1; i < end; ++i)
	{
		if (distance < m_dPaths[i + 1].m_startDistanceToTarget)
		{
			return i + 1;
		}
	}


	SHV_XBOX_ONLY(ASSERT(FALSE);)
	SHV_PC_ONLY(ASSERT(FALSE);)
	return m_dPaths.Length() - 1;
}




TCamComCombatSHV::TSHVCamComCombatPathSet::TSHVCamComCombatPathSet() : m_name(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_nearPathIndex(0), m_farPathIndex(0), m_t(0.0f), m_bPathSetValid(false) // FUNCTION: SHH 0x10d0eb50 // FUNCTION: SHH360 0x82a6c010
{
}


bool TCamComCombatSHV::TSHVCamComCombatPathSet::CheckPathSet(TArray<TSHVCamComCombatWaypoint>& dWaypoints, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0ebe0 // FUNCTION: SHH360 0x82a678a0
{
	bool bValid = true;
	SHV_XBOX_ONLY(ASSERTMSG(m_dPaths.Length() > 0, TErrorString("Combat Camera Path Set With no paths this is illegal"));)
	SHV_PC_ONLY(ASSERTMSG(m_dPaths.Length() > 0, TErrorString("Combat Camera Path Set With no paths this is illegal"));)

	for (int i = 0, nPaths = m_dPaths.Length(); i < nPaths; ++i)
	{
		if (!m_dPaths[i].CheckPath(dPaths))
			bValid = false;
		else if (i > 0 && bValid)
		{
			SHV_XBOX_ONLY(ASSERTMSG(dPaths[m_dPaths[i-1].m_pathIndex].GetNumberOfPathPoints() == dPaths[m_dPaths[i].m_pathIndex].GetNumberOfPathPoints(), TErrorString("Combat Camera Path set number of path points differs for paths this is illegal"));)
			SHV_PC_ONLY(ASSERTMSG(dPaths[m_dPaths[i-1].m_pathIndex].GetNumberOfPathPoints() == dPaths[m_dPaths[i].m_pathIndex].GetNumberOfPathPoints(), TErrorString("Combat Camera Path set number of path points differs for paths this is illegal"));)
		}
	}
	m_bPathSetValid = bValid;
	return bValid;
}


float TCamComCombatSHV::TSHVCamComCombatPathSet::GetPathLength(TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0edf0 // FUNCTION: SHH360 0x82a67a80
{

	SHV_XBOX_ONLY(ASSERT(m_bPathSetValid);)
	SHV_PC_ONLY(ASSERT(m_bPathSetValid);)
	return TGO::Interpolate(dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetPathLength(),
		dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetPathLength(), m_t);
}
float TCamComCombatSHV::TSHVCamComCombatPathSet::GetLocationInRangeByPathPointIndex(int index, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0ef00 // FUNCTION: SHH360 0x82a67b38
{

	SHV_XBOX_ONLY(ASSERT(m_bPathSetValid);)
	SHV_PC_ONLY(ASSERT(m_bPathSetValid);)
	return TGO::Interpolate(dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetLocationInRangeByPathPointIndex(index),
		dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetLocationInRangeByPathPointIndex(index), m_t);
}
int TCamComCombatSHV::TSHVCamComCombatPathSet::GetStartPointIndexByTValue(float t, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0eff0 // FUNCTION: SHH360 0x82a67c00
{

	SHV_XBOX_ONLY(ASSERT(m_bPathSetValid);)
	SHV_PC_ONLY(ASSERT(m_bPathSetValid);)
	return (int)TGO::Interpolate((float)dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetStartPointIndexByTValue(t),
		(float)dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetStartPointIndexByTValue(t), m_t);
}
void TCamComCombatSHV::TSHVCamComCombatPathSet::UpdateSetTAndIndices(TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0f110 // FUNCTION: SHH360 0x82a67d08
{

	SHV_XBOX_ONLY(ASSERT(m_bPathSetValid);)
	SHV_PC_ONLY(ASSERT(m_bPathSetValid);)
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
	{
		m_t = 0.0f;
		m_nearPathIndex = m_dPaths.Length() - 1;
		m_farPathIndex = m_dPaths.Length() - 1;
		return;
	}
	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(pPlayer->m_script->stalkTarget, false));
	if (!pTarget)
	{
		m_t = 0.0f;
		m_nearPathIndex = m_dPaths.Length() - 1;
		m_farPathIndex = m_dPaths.Length() - 1;
		return;
	}
	TVector toTarget = pTarget->Mtx_GetWorld().rl - pPlayer->Mtx_GetWorld().rl;
	toTarget.y = 0.0f;
	float dist = toTarget.Normalize();
	m_nearPathIndex = GetNearPathIndexByDistance(dist, dPaths);
	m_farPathIndex = GetFarPathIndexByDistance(dist, dPaths);
	m_t = MClamp((dist - m_dPaths[m_nearPathIndex].m_startDistanceToTarget) / (m_dPaths[m_farPathIndex].m_startDistanceToTarget - m_dPaths[m_nearPathIndex].m_startDistanceToTarget), 0.0f, 1.0f);
}



int TCamComCombatSHV::TSHVCamComCombatPathSet::GetNumberOfPathPoints(TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0f3b0 // FUNCTION: SHH360 0x82a67ed0
{

	SHV_XBOX_ONLY(ASSERT(m_bPathSetValid);)
	SHV_PC_ONLY(ASSERT(m_bPathSetValid);)
	return dPaths[m_dPaths[0].m_pathIndex].GetNumberOfPathPoints();
}

TCamComCombatSHV::TCombatTargetSequenceCategory::TCombatTargetSequenceCategory() : m_pathSetName(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_pathSetIndex(-1), m_collisionTraceRadius(-1.0f) // FUNCTION: SHH 0x10d0f430 // FUNCTION: SHH360 0x82a67f78
{
	m_playerCategory.Set(_SQCAT_SHV_MAX);
	m_targetCategory.Set(_SQCAT_SHV_MAX);
}

void TCamComCombatSHV::TCombatTargetSequenceCategory::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0f500 // FUNCTION: SHH360 0x82a6f770
{
	f.XML_Attr("PlayerCategories", PlayerCategories);
	f.XML_Attr("CollisionTraceRadius", m_collisionTraceRadius);
	if (f.XML_IsReading() && !PlayerCategories.IsEmpty())
	{
		MemSet(&m_playerCategory, 0, sizeof(m_playerCategory));
		char buffer[256];
		StrCpy(buffer, *PlayerCategories);
		TOpCharArray::RemoveCharacter(buffer, ' ');
		const char* pScan = buffer;
		int nString = TOpCharArray::GetDelimited_Count(pScan, ",");
		for (int i = 0; i < nString; ++i)
		{
			char myString[256];
			TOpCharArray::GetDelimited_Value(myString, pScan, ",", 256);
			unsigned int value = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(myString);
			if (value)
				m_playerCategory.Set(value);
		}
	}
	f.XML_Attr("TargetCategories", TargetCategories);
	if (f.XML_IsReading() && !TargetCategories.IsEmpty())
	{
		MemSet(&m_targetCategory, 0, sizeof(m_targetCategory));
		char buffer[256];
		StrCpy(buffer, *TargetCategories);
		TOpCharArray::RemoveCharacter(buffer, ' ');
		const char* pScan = buffer;
		int nString = TOpCharArray::GetDelimited_Count(pScan, ",");
		for (int i = 0; i < nString; ++i)
		{
			char myString[256];
			TOpCharArray::GetDelimited_Value(myString, pScan, ",", 256);
			unsigned int value = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(myString);
			if (value)
				m_targetCategory.Set(value);
		}
	}
	f.XML_Attr("PathName", m_pathSetName);
}










bool TCamComCombatSHV::TCombatTargetSequenceCategory::CheckCombatTargetSeqCat(const TArray<TSHVCamComCombatPathSet>& dPaths) // FUNCTION: SHH 0x10d0f8a0 // FUNCTION: SHH360 0x82a68018
{
	for (int i = dPaths.Length() - 1; i >= 0; --i)
	{
		if (dPaths[i].m_name == m_pathSetName)
		{
			m_pathSetIndex = i;
			return true;
		}
	}
	return false;
}

TCamComCombatSHV::SEQUENCE_CATEGORY_PRIORITY TCamComCombatSHV::TCombatTargetSequenceCategory::CheckCategories(const TBitField<96>& playerCategory, const TBitField<96>& targetCategory) // FUNCTION: SHH 0x10d0f910 // Verify bitfield intersection and wildcard priority. // FUNCTION: SHH360 0x82a665a0
{
	if (m_playerCategory.IsSet(playerCategory))
	{
		if (m_targetCategory.IsSet(targetCategory))
		{
			return MATCHED_BOTH;
		}
		else if (m_targetCategory.IsSet(_SQCAT_SHV_MAX))
		{
			return MATCHED_PLAYER_CATEGORY;
		}
	}

	if (m_playerCategory.IsSet(_SQCAT_SHV_MAX))
	{
		if (m_targetCategory.IsSet(targetCategory))
		{
			return MATCHED_TARGET_CATEGORY;
		}
		else if (m_targetCategory.IsSet(_SQCAT_SHV_MAX))
		{
			return MATCHED_NONE;
		}
	}
	return NO_MATCH;
}

TCamComCombatSHV::TCombatTarget::TCombatTarget() : m_name(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_defaultPathSetName(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_defaultCollisionTraceRadius(DEFAULT_COLLISION_TRACE_RADIUS), m_currentCategoryIndex(-1) // FUNCTION: SHH 0x10d0fa50 // FUNCTION: SHH360 0x82a6c0a0
{
}


void TCamComCombatSHV::TCombatTarget::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0fae0 // FUNCTION: SHH360 0x82a71e20
{
	f.XML_Attr("Name", m_name);
	f.XML_ElementList("CategoryOffset", m_dCategoryOffsets, INT_MAX);
	f.XML_Attr("DefaultPathName", m_defaultPathSetName);
	f.XML_Attr("DefaultCollisionTraceRadius", m_defaultCollisionTraceRadius);
}

bool TCamComCombatSHV::TCombatTarget::CheckCombatTarget(const TArray<TSHVCamComCombatPathSet>& dPaths) // FUNCTION: SHH 0x10d0fb60 // Verify reverse traversal of default and category path sets. // FUNCTION: SHH360 0x82a68110
{
	int pathIndex = -1;
	for (int i = dPaths.Length() - 1; i >= 0; --i)
	{
		if (dPaths[i].m_name == m_defaultPathSetName)
		{
			pathIndex = i;
			break;
		}
	}


	if (pathIndex < 0)
		return false;


	for (int i = m_dCategoryOffsets.Length() - 1; i >= 0; --i)
	{
		if (!m_dCategoryOffsets[i].CheckCombatTargetSeqCat(dPaths))
			return false;
	}




	return true;
}

bool TCamComCombatSHV::TCombatTarget::GetCurrentPath(const TBitField<96>& playerCategory, const TBitField<96>& targetCategory, TIDString& pathName) // FUNCTION: SHH 0x10d0fc30 // FUNCTION: SHH360 0x82a682a0
{
	if (m_currentCategoryIndex >= 0 && m_dCategoryOffsets[m_currentCategoryIndex].CheckCategories(playerCategory, targetCategory) == MATCHED_BOTH)
	{
		pathName = m_dCategoryOffsets[m_currentCategoryIndex].m_pathSetName;
		return true;
	}
	m_currentCategoryIndex = -1;
	pathName = m_defaultPathSetName;
	SEQUENCE_CATEGORY_PRIORITY eMaxPriority = NO_MATCH;
	SEQUENCE_CATEGORY_PRIORITY ePriority;
	for (int i = m_dCategoryOffsets.Length() - 1; i >= 0; --i)
	{
		ePriority = m_dCategoryOffsets[i].CheckCategories(playerCategory, targetCategory);
		if (ePriority > eMaxPriority)
		{
			m_currentCategoryIndex = i;
			pathName = m_dCategoryOffsets[i].m_pathSetName;
			eMaxPriority = ePriority;
		}
		if (eMaxPriority == MATCHED_BOTH)
			return true;
	}
	return eMaxPriority != NO_MATCH || m_defaultPathSetName != TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS");
}








TVector TCamComCombatSHV::TCombatTarget::GetCurrentTargetOffset() // FUNCTION: SHH 0x10d0fe30 // FUNCTION: SHH360 0x82a666d8
{
	return TVector::ZERO;
}

float TCamComCombatSHV::TCombatTarget::GetCollisionTraceRadius() // FUNCTION: SHH 0x10d0fe70 // FUNCTION: SHH360 0x82a68488
{
	if (m_currentCategoryIndex >= 0 && m_dCategoryOffsets[m_currentCategoryIndex].m_collisionTraceRadius >= 0.0)
	{
		return m_dCategoryOffsets[m_currentCategoryIndex].m_collisionTraceRadius;
	}

	return m_defaultCollisionTraceRadius;
}





TCamComCombatSHV::TCamComCombatSHV() // FUNCTION: SHH 0x10d0fee0 // FUNCTION: SHH360 0x82a6fa50
	: m_pathInterpolationTime(0.0f), m_oldPathLocation(0.0f, 0.0f, 0.0f), m_pathInterpolationTimer(0.0f), m_currentTargetIndex(-1), m_offsetSmoothingTime(0.0f), m_targetOffsetSmoothingTime(0.0f), m_defualtPath(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_collisionCoolDownTime(0.0f), m_collisionCoolDownTimer(0.0f), m_playerZSmoothing(0.0f), m_playerZSmoothingVelocity(0.0f, 0.0f, 0.0f), m_bCalculatePlayerZ(true), m_bInterpolateOverTime(false), m_bDoFollowBone(true), m_boneFollowSmoothing(0.0f), m_boneName(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_boneIndex(-1)
{
}

TCamComCombatSHV::~TCamComCombatSHV() // FUNCTION: SHH 0x10d101a0 // FUNCTION: SHH360 0x82a6fd38
{
}



void TCamComCombatSHV::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10d10250 // FUNCTION: SHH360 0x82a652d8
{
	if (pScriptMessage)
		MessageId = pScriptMessage->m_MessageId;

	enum { MESSAGE_CALCULATE_PLAYER_Z = 7 }; // Name inferred from the field updated by this message.
	switch (MessageId)
	{
		case MESSAGE_CALCULATE_PLAYER_Z:
			TBoolMessage* pBoolMessage = static_cast<TBoolMessage*>(pScriptMessage);
			m_bCalculatePlayerZ = pBoolMessage->m_Value;
			break;
	}
}

void TCamComCombatSHV::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d10290 // FUNCTION: SHH360 0x82a74628
{
	f.XML_ElementList("Waypoint", m_dWaypoints, INT_MAX);
	f.XML_ElementList("Path", m_dPaths, INT_MAX);
	f.XML_ElementList("PathSet", m_dPathSets, INT_MAX);
	f.XML_ElementList("Targets", m_dTargets, INT_MAX);
	f.XML_Attr("OffsetSmoothing", m_offsetSmoothingTime);
	f.XML_Attr("TargetOffsetSmoothing", m_targetOffsetSmoothingTime);
	f.XML_Attr("DefaultPath", m_defualtPath);
	f.XML_Attr("CollisionCoolDownTimer", m_collisionCoolDownTime);
	f.XML_Attr("PlayerZSmoothing", m_playerZSmoothing);
	f.XML_Attr("CalculatePlayerZ", m_bCalculatePlayerZ);
	f.XML_Attr("FollowBoneName", m_boneName);
	f.XML_Attr("FollowSmoothing", m_boneFollowSmoothing);
	f.XML_Attr("InterpolateOverTime", m_bInterpolateOverTime);
	f.XML_Attr("FollowBone", m_bDoFollowBone);
	f.XML_Attr("PathInterpolationTme", m_pathInterpolationTime);
	if (f.XML_IsReading())
	{
		m_collisionCoolDownTime = MMax(0.0f, m_collisionCoolDownTime);
		for (int i = m_dWaypoints.Length() - 1; i >= 0; --i)
		{
			m_dWaypoints[i].SetTargetOffsetDistance();
		}
		for (int i = m_dPaths.Length() - 1; i >= 0; --i)
		{
			m_dPaths[i].CheckPath(m_dWaypoints);
		}
		for (int i = m_dPathSets.Length() - 1; i >= 0; --i)
		{
			m_dPathSets[i].CheckPathSet(m_dWaypoints, m_dPaths);
		}
		for (int i = m_dTargets.Length() - 1; i >= 0; --i)
		{
			m_dTargets[i].CheckCombatTarget(m_dPathSets);
		}
	}
}
void TCamComCombatSHV::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10d10590 // FUNCTION: SHH360 0x82a6cde8
{

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
	{
		return;
	}

	TMatrix4 playerMat = pPlayer->Mtx_GetWorld();
	if (m_bCalculatePlayerZ)
	{
		ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(pPlayer->m_script->stalkTarget, false));
		if (pTarget)
		{
			const TMatrix4& targetMat = pTarget->Mtx_GetWorld();
			playerMat.rz = targetMat.rl - playerMat.rl;
			playerMat.rz.Normalize();
			m_smoothedPlayerZ = Smooth(m_smoothedPlayerZ, playerMat.rz, m_playerZSmoothingVelocity, m_playerZSmoothing, modified.m_elapsed);
			m_smoothedPlayerZ.Normalize();
			playerMat.rz = m_smoothedPlayerZ;
			SHV_XBOX_ONLY(playerMat.rx = playerMat.ry % playerMat.rz;)
			SHV_PC_ONLY(playerMat.rx = playerMat.GetRY() % playerMat.GetRZ();)
			playerMat.rx.Normalize();
		}
	}
	else
	{
		m_smoothedPlayerZ = Smooth(m_smoothedPlayerZ, playerMat.rz, m_playerZSmoothingVelocity, m_playerZSmoothing, modified.m_elapsed);
		m_smoothedPlayerZ.Normalize();
		playerMat.rz = m_smoothedPlayerZ;
		SHV_XBOX_ONLY(playerMat.rx = playerMat.ry % playerMat.rz;)
		SHV_PC_ONLY(playerMat.rx = playerMat.GetRY() % playerMat.GetRZ();)
		playerMat.rx.Normalize();
	}

	if (m_bDoFollowBone && m_boneIndex >= 0)
	{
		TMatrix4 followBoneMat;
		TAnimationAPI::Skel_GetBoneTransformInModelSpace(pPlayer->m_pMesh->GetSkelInst(), m_boneIndex, followBoneMat);
		TVector boneOffsetDelta = followBoneMat.rl - m_followBoneOffset;
		m_followBoneDeltaSmoothed = Smooth(m_followBoneDeltaSmoothed, boneOffsetDelta, m_followBoneDeltaVelocity, m_boneFollowSmoothing, modified.m_elapsed);
	}

	UpdateTargetAndPathInfo();
	TArray<IObject*> dIgnoreArray;
	dIgnoreArray.Add(pPlayer);
	IObject* pHeldItem = pPlayer->Inventory()->HeldItem();
	if (pHeldItem)
	{
		dIgnoreArray.Add(pHeldItem);
	}
	IObject* pStalkTarget = TGO::GetObject(pPlayer->m_script->stalkTarget, false);
	if (pStalkTarget)
	{
		dIgnoreArray.Add(pStalkTarget);
	}

	TVector currentPosition;
	TVector currentTargetPosition;
	if (m_bInterpolateOverTime)
	{
		currentPosition = GetCurrentPosition();
		currentTargetPosition = GetCurrentTargetPosition();
		if (m_bColliding)
		{
			TCollision collision;
			if (TGO::TestCollision_LineTrace(collision, playerMat * currentPosition, playerMat * currentTargetPosition, GetCollisionTraceRadius(), 0x2081c, 0, &dIgnoreArray))
			{
				UpdatePathLocation(modified.m_elapsed);
				m_collisionCoolDownTimer = m_collisionCoolDownTime;
			}
			else
			{
				UpdatePathLocation(-modified.m_elapsed);
				TVector newPosition = GetCurrentPosition();
				TVector newTargetPosition = GetCurrentTargetPosition();
				if (TGO::TestCollision_LineTrace(collision, playerMat * newPosition, playerMat * newTargetPosition, GetCollisionTraceRadius(), 0x2081c, 0, &dIgnoreArray))
				{
					UpdatePathLocation(modified.m_elapsed);
					m_collisionCoolDownTimer = m_collisionCoolDownTime;
				}
				else
				{
					m_collisionCoolDownTimer -= modified.m_elapsed;
					if (m_collisionCoolDownTimer <= 0.0f)
					{
						m_bColliding = false;
					}
				}
			}
			currentPosition = GetCurrentPosition();
			currentTargetPosition = GetCurrentTargetPosition();
		}
		else
		{
			TCollision collision;
			if (TGO::TestCollision_LineTrace(collision, playerMat * currentPosition, playerMat * currentTargetPosition, GetCollisionTraceRadius(), 0x2081c, 0, &dIgnoreArray))
			{
				m_bColliding = true;
				m_collisionCoolDownTimer = m_collisionCoolDownTime;
				UpdatePathLocation(modified.m_elapsed);
			}
			else
			{
				UpdatePathLocation(-modified.m_elapsed);
			}
		}
	}
	else
	{
		if (m_collisionCoolDownTimer <= 0.0f || m_pathInterpolationTimer > 0.0f)
		{
			m_t = 0.0f;
		}
		else
		{
			m_collisionCoolDownTimer -= modified.m_elapsed;
		}
		int currentStartIndex = GetCurrentStartPointIndex();
		currentPosition = GetCurrentPosition();
		currentTargetPosition = GetCurrentTargetPosition();
		TCollision collision;
		if (TGO::TestCollision_LineTrace(collision, playerMat * currentPosition, playerMat * currentTargetPosition, GetCollisionTraceRadius(), 0x2081c, 0, &dIgnoreArray))
		{
			TVector collisionPosition = GetCurrentPosition();
			bool bFoundAnotherCollision = false;
#ifdef _XBOX
			int numSegments = GetNumberOfPathPoints() - 1;
			for (int i = currentStartIndex; i < numSegments; ++i)
			{
				TVector startPosition = GetPathPointPositionByIndex(i);
				TVector endPosition = GetPathPointPositionByIndex(i + 1);
				TArray<physics::tests::TWorldTraceOutput> dOutputs;
				if (TGO::ProjectileLineTrace(dOutputs, playerMat * startPosition, playerMat * endPosition, 0.0f, 0x2081c, 0, &dIgnoreArray))
				{
					float maxT = -1.0f;
					for (int j = 0, count = dOutputs.Length(); j < count; ++j)
					{
						if (dOutputs[j].m_details.t > maxT)
						{
							bFoundAnotherCollision = true;
							maxT = dOutputs[j].m_details.t;
							collisionPosition = dOutputs[j].m_details.contactPoint;
						}
					}
				}
			}
#else
			for (int i = GetNumberOfPathPoints() - 2; i >= 0; --i)
			{
				TVector startPosition = GetPathPointPositionByIndex(i);
				TVector endPosition = GetPathPointPositionByIndex(i + 1);
				TCollision pathCollision;
				if (TGO::TestCollision_LineTrace(pathCollision, playerMat * endPosition, playerMat * startPosition, GetCollisionTraceRadius(), 0x2081c, 0, &dIgnoreArray))
				{
					bFoundAnotherCollision = true;
					collisionPosition = pathCollision.contactPoint;
					break;
				}
			}
#endif
			if (bFoundAnotherCollision)
			{
				TMatrix4 playerMatInv;
				Matrix4Inverse(&playerMatInv, &playerMat);
				FindClosestPointOnPathAndSetT(playerMatInv * collisionPosition);
				AddToT(0.1f);
			}
			else
			{
				AddToT(0.1f);
			}
			currentPosition = GetCurrentPosition();
			currentTargetPosition = GetCurrentTargetPosition();
		}
	}

	m_position = Smooth(m_position, currentPosition, m_positionSmoothingVelocity, m_offsetSmoothingTime, modified.m_elapsed);
	m_targetPosition = Smooth(m_targetPosition, currentTargetPosition, m_targetPositionSmoothingVelocity, m_targetOffsetSmoothingTime, modified.m_elapsed);
	modified.m_pos = playerMat * m_position + m_followBoneDeltaSmoothed;
	modified.m_foc = playerMat * m_targetPosition + m_followBoneDeltaSmoothed;
	if (m_pathInterpolationTimer > 0.0f)
	{
		m_pathInterpolationTimer -= modified.m_elapsed;
	}
}




void TCamComCombatSHV::Trigger() // FUNCTION: SHH 0x10d11730 // FUNCTION: SHH360 0x82a6dc38
{
	ResetVariables();
}


void TCamComCombatSHV::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d11750 // FUNCTION: SHH360 0x82a6e338
{
	TCameraControlComponentBase::GetDebugStrings(dStrings);

	if (TGO::InTimeFreezeMode())
	{
		TMatrix4 cameraMat = TGO::GetCamera()->Mtx_GetWorld();
		TMatrix4 playerMat = TGO::GetPlayer()->Mtx_GetWorld();
		TMatrix4 playerMatInverse;
		Matrix4Inverse(&playerMatInverse, &playerMat);
		TVector camFoc = cameraMat.rl + cameraMat.rz * 10.0f;
		TVector dist;
		Matrix4Transform(&dist, &playerMatInverse, &camFoc);
		TString str("  Focus point distance from player: <%.3f %.3f %.3f>", dist.x, dist.y, dist.z);
		dStrings.Add(TColorString(g_colorGreen, str));
	}

	dStrings.Add(TColorString(g_colorCyan, "  << COMBAT >>"));
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Current Path Set Name %s", m_dPathSets[m_currentPathIndex].m_name.ToCharPtr())));
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Position in Path%f", m_dPathSets[m_currentPathIndex].GetPathLength(m_dPaths) * m_t)));
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Current Near Path %s", m_dPathSets[m_currentPathIndex].m_dPaths[m_dPathSets[m_currentPathIndex].m_nearPathIndex].m_pathName.ToCharPtr())));
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Current Far Path %s", m_dPathSets[m_currentPathIndex].m_dPaths[m_dPathSets[m_currentPathIndex].m_farPathIndex].m_pathName.ToCharPtr())));
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Position in Path Set%f", m_dPathSets[m_currentPathIndex].m_t)));

	TVector currentPosition = GetCurrentPosition();
	TVector currentTargetPosition = GetCurrentTargetPosition();
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Current Offset x=%f y=%f z=%f", currentPosition.x, currentPosition.y, currentPosition.z)));
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Current Target Offset x=%f y=%f z=%f", currentTargetPosition.x, currentTargetPosition.y, currentTargetPosition.z)));

	if (m_currentTargetIndex >= 0)
	{
		dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Current Target %s", m_dTargets[m_currentTargetIndex].m_name.ToCharPtr())));
		if (m_dTargets[m_currentTargetIndex].m_currentCategoryIndex >= 0)
		{
			TString playerCategory = TGCoreInterface::GetGCoreInterface()->BitsToSequenceCategoryString(m_dTargets[m_currentTargetIndex].m_dCategoryOffsets[m_dTargets[m_currentTargetIndex].m_currentCategoryIndex].m_playerCategory);
			TString targetCategory = TGCoreInterface::GetGCoreInterface()->BitsToSequenceCategoryString(m_dTargets[m_currentTargetIndex].m_dCategoryOffsets[m_dTargets[m_currentTargetIndex].m_currentCategoryIndex].m_targetCategory);
			if (!playerCategory.IsEmpty())
			{
				dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Player Current Seq Cat %s", *playerCategory)));
			}
			if (!targetCategory.IsEmpty())
			{
				dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Target Current Seq Cat %s", *targetCategory)));
			}
		}
		else
		{
			dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Using Target Default Path")));
		}
	}

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return;

	TMatrix4 playerMat = pPlayer->Mtx_GetWorld();
	playerMat.rz = m_smoothedPlayerZ;
	playerMat.rx = playerMat.ry % playerMat.rz;
	playerMat.rx.Normalize();

	for (int i = m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) - 1; i >= 0; --i)
	{
		TRnd3DPrim::Sphere(playerMat * m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(i, m_dWaypoints, m_dPaths), 2.5f, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), 6, 6, false, false, -1);
	}

	TRnd3DPrim::Sphere(playerMat * currentPosition, 2.5f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 6, 6, false, false, -1);
	TRnd3DPrim::Sphere(playerMat * currentTargetPosition, 2.5f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 6, 6, false, false, -1);
}




void TCamComCombatSHV::UpdateTargetAndPathInfo() // FUNCTION: SHH 0x10d12ff0 // FUNCTION: SHH360 0x82a6c120
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return;

	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(pPlayer->m_script->stalkTarget, false));
	if (!pTarget)
		SetUsePath(m_defualtPath);
	else
	{
		SetTarget(pPlayer, pTarget);
		if (m_currentPathIndex >= 0)
			m_dPathSets[m_currentPathIndex].UpdateSetTAndIndices(m_dPaths);
	}
}







TVector TCamComCombatSHV::GetCurrentPosition() // FUNCTION: SHH 0x10d130a0 // FUNCTION: SHH360 0x82a6a680
{
	if (m_pathInterpolationTimer > 0.0f)
	{
		float t = 1.0f - m_pathInterpolationTimer / m_pathInterpolationTime;
		t = MClamp(t, 0.0f, 1.0f);
		return TGO::Interpolate(m_oldPathLocation, m_dPathSets[m_currentPathIndex].GetPositionByTValue(m_t, m_dWaypoints, m_dPaths), t);
	}
	return m_dPathSets[m_currentPathIndex].GetPositionByTValue(m_t, m_dWaypoints, m_dPaths);
}

TVector TCamComCombatSHV::GetCurrentTargetPosition() // FUNCTION: SHH 0x10d13270 // FUNCTION: SHH360 0x82a6a7b0
{
	if (m_currentTargetIndex >= 0)
	{
		if (m_pathInterpolationTimer > 0.0f)
		{
			float t = 1.0f - m_pathInterpolationTimer / m_pathInterpolationTime;
			t = MClamp(t, 0.0f, 1.0f);
			return TGO::Interpolate(m_oldPathTarget, m_dPathSets[m_currentPathIndex].GetTargetPositionByTValue(m_t, m_dWaypoints, m_dPaths) + m_dTargets[m_currentTargetIndex].GetCurrentTargetOffset(), t);
		}
		return m_dPathSets[m_currentPathIndex].GetTargetPositionByTValue(m_t, m_dWaypoints, m_dPaths) + m_dTargets[m_currentTargetIndex].GetCurrentTargetOffset();
	}
	if (m_pathInterpolationTimer > 0.0f)
	{
		float t = 1.0f - m_pathInterpolationTimer / m_pathInterpolationTime;
		t = MClamp(t, 0.0f, 1.0f);
		return TGO::Interpolate(m_oldPathTarget, m_dPathSets[m_currentPathIndex].GetTargetPositionByTValue(m_t, m_dWaypoints, m_dPaths), t);
	}
	return m_dPathSets[m_currentPathIndex].GetTargetPositionByTValue(m_t, m_dWaypoints, m_dPaths);
}
void TCamComCombatSHV::UpdatePathLocation(float pathDelta) // FUNCTION: SHH 0x10d13760 // FUNCTION: SHH360 0x82a68500
{
	m_t += pathDelta / m_dPathSets[m_currentPathIndex].GetPathLength(m_dPaths);
	m_t = MathRange(m_t, 0.0f, 1.0f);
}

void TCamComCombatSHV::ResetVariables() // FUNCTION: SHH 0x10d13830 // FUNCTION: SHH360 0x82a6c1f0
{
	m_currentPathIndex = -1;
	m_targetPositionSmoothingVelocity = TVector::ZERO;
	m_positionSmoothingVelocity = TVector::ZERO;
	m_t = 0.0f;
	m_bColliding = false;
	UpdateTargetAndPathInfo();
	IObject* pCamera = TGO::GetCamera();
	if (pCamera)
	{
		FindClosestPointOnPathAndSetT(pCamera->Mtx_GetWorld().rl);
	}
	m_position = GetCurrentPosition();
	m_targetPosition = GetCurrentTargetPosition();
	m_smoothedPlayerZ = TVector::ZERO;
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer)
	{
		m_smoothedPlayerZ = pPlayer->Mtx_GetWorld().rz;
	}
	m_boneIndex = TAnimationAPI::Skel_GetBoneIndex(pPlayer->m_pMesh->GetSkelInst(), m_boneName);
	TMatrix4 boneTransform;
	TAnimationAPI::Skel_GetBoneTransformInModelSpace(pPlayer->m_pMesh->GetSkelInst(), m_boneIndex, boneTransform);
	m_followBoneOffset = boneTransform.rl;
	m_followBoneDeltaVelocity = TVector::ZERO;
	m_followBoneDeltaSmoothed = TVector::ZERO;
	m_pathInterpolationTimer = 0.0f;
}

bool TCamComCombatSHV::SetUsePath(const TIDString& pathName) // FUNCTION: SHH 0x10d13ad0 // FUNCTION: SHH360 0x82a6aa30
{
	for (int i = m_dPathSets.Length() - 1; i >= 0; --i)
	{
		if (m_dPathSets[i].m_name == pathName)
		{


#ifdef _XBOX // Keep the distinct __LINE__ values recorded by the two builds.
			ASSERTMSG(m_dPathSets[i].m_bPathSetValid, TString("Invalid Path Being used"));
#else







			ASSERTMSG(m_dPathSets[i].m_bPathSetValid, TString("Invalid Path Being used"));
#endif
			if (m_currentPathIndex >= 0 && m_currentPathIndex != i)
			{
				m_oldPathLocation = GetCurrentPosition();
				m_oldPathTarget = GetCurrentTargetPosition();
				m_pathInterpolationTimer = m_pathInterpolationTime;
			}
			m_currentPathIndex = i;
			return true;
		}
	}
	m_currentPathIndex = -1;
	return false;
}
void TCamComCombatSHV::SetTarget(ICharacter* pPlayer, ICharacter* pTarget) // FUNCTION: SHH 0x10d13d60 // FUNCTION: SHH360 0x82a6ac58
{
	TBitField<96> playerCategory = pPlayer->pState->CurCategoryWithOverrides();
	TBitField<96> targetCategory = pTarget->pState->CurCategoryWithOverrides();
	TIDString currentPath = TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS");
	if (m_currentTargetIndex >= 0)
		if (m_dTargets[m_currentTargetIndex].m_name == TIDString(pTarget->pBaseInformation->m_ScriptName))
			m_dTargets[m_currentTargetIndex].GetCurrentPath(playerCategory, targetCategory, currentPath);
	if (currentPath == TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS"))
	{
		m_currentTargetIndex = -1;
		currentPath = m_defualtPath;
	}
	for (int i = m_dTargets.Length() - 1; i >= 0 && m_currentTargetIndex < 0; --i)
	{
		if (m_dTargets[i].m_name == TIDString(pTarget->pBaseInformation->m_ScriptName))
		{
			if (m_dTargets[i].GetCurrentPath(playerCategory, targetCategory, currentPath))
				m_currentTargetIndex = i;
			else
			{
				currentPath = m_defualtPath;
				break;
			}
		}
	}
#ifdef _XBOX
	if (!SetUsePath(currentPath))
		ASSERT(FALSE);
#else


	if (!SetUsePath(currentPath))
	{



		ASSERT(FALSE);
	}
#endif
}
TVector TCamComCombatSHV::GetPathBasePosition() // FUNCTION: SHH 0x10d14250 // FUNCTION: SHH360 0x82a68588
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		if (m_pathInterpolationTimer > 0.0f)
		{
			float t = 1.0f - m_pathInterpolationTimer / m_pathInterpolationTime;
			t = MClamp(t, 0.0f, 1.0f);
			return TGO::Interpolate(m_oldPathLocation, m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(0, m_dWaypoints, m_dPaths), t);
		}
		return m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(0, m_dWaypoints, m_dPaths);
	}
	return TVector::ZERO;
}

TVector TCamComCombatSHV::GetPathBaseTargetPosition() // FUNCTION: SHH 0x10d14480 // FUNCTION: SHH360 0x82a68700
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		if (m_pathInterpolationTimer > 0.0f)
		{
			float t = 1.0f - m_pathInterpolationTimer / m_pathInterpolationTime;
			t = MClamp(t, 0.0f, 1.0f);
			return TGO::Interpolate(m_oldPathTarget, m_dPathSets[m_currentPathIndex].GetTargetPositionByPathPointIndex(0, m_dWaypoints, m_dPaths), t);
		}
		return m_dPathSets[m_currentPathIndex].GetTargetPositionByPathPointIndex(0, m_dWaypoints, m_dPaths);
	}
	return TVector::ZERO;
}
void TCamComCombatSHV::FindClosestPointOnPathAndSetT(const TVector& position) // FUNCTION: SHH 0x10d146b0 // FUNCTION: SHH360 0x82a68878
{
	int numberOfPathPoints = m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths);
	if (numberOfPathPoints <= 1)
		return;

	int closestIndex = 1;
	TVector closestPoint = m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(0, m_dWaypoints, m_dPaths);

	for (int i = 1; i < numberOfPathPoints; ++i)
	{
		TLineSegment lineSegment(m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(i - 1, m_dWaypoints, m_dPaths),
			m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(i, m_dWaypoints, m_dPaths));
		TVector pos = position;
		TVector closestPointToLineSegment = lineSegment.ClosestPoint(pos);
		float distance = (closestPointToLineSegment - position).LengthSquared();
		float minDistance = (closestPoint - position).LengthSquared();
		if (minDistance > distance)
		{
			closestIndex = i;
			closestPoint = closestPointToLineSegment;
		}
	}

	float distanceFromPathPoint = (m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(closestIndex - 1, m_dWaypoints, m_dPaths) - closestPoint).LengthSquared();
	float pathLineSegmentDistance = (m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(closestIndex, m_dWaypoints, m_dPaths) - m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(closestIndex - 1, m_dWaypoints, m_dPaths)).LengthSquared();
	float pathDistanceMultiplier = MSqrt(distanceFromPathPoint / pathLineSegmentDistance);
	float distanceAlongPath = (m_dPathSets[m_currentPathIndex].GetLocationInRangeByPathPointIndex(closestIndex, m_dPaths) - m_dPathSets[m_currentPathIndex].GetLocationInRangeByPathPointIndex(closestIndex - 1, m_dPaths)) * pathDistanceMultiplier;
	float oldT = m_t;
	m_t = (m_dPathSets[m_currentPathIndex].GetLocationInRangeByPathPointIndex(closestIndex - 1, m_dPaths) + distanceAlongPath) / m_dPathSets[m_currentPathIndex].GetPathLength(m_dPaths);
	m_t = MClamp(m_t, oldT, 1.0f);
}

float TCamComCombatSHV::GetCollisionTraceRadius() // FUNCTION: SHH 0x10d14d00 // FUNCTION: SHH360 0x82a68ed0
{

	if (m_currentTargetIndex >= 0)
	{
		return m_dTargets[m_currentTargetIndex].GetCollisionTraceRadius();
	}

	return DEFAULT_COLLISION_TRACE_RADIUS;
}

TVector TCamComCombatSHV::GetCurrentStartPathPointPosition() // FUNCTION: SHH 0x10d14d50 // FUNCTION: SHH360 0x82a68f20
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		int index = m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths);

		if (index >= 0)
			return m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(index, m_dWaypoints, m_dPaths);

		return m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) - 1, m_dWaypoints, m_dPaths);
	}
	return TVector::ZERO;
}

TVector TCamComCombatSHV::GetCurrentEndPathPointPosition() // FUNCTION: SHH 0x10d14ed0 // FUNCTION: SHH360 0x82a69030
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		int index = m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths);
		if (index >= 0)
			return m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(index + 1, m_dWaypoints, m_dPaths);

		return m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) - 1, m_dWaypoints, m_dPaths);
	}
	return TVector::ZERO;
}

void TCamComCombatSHV::GoToNextPathPosition() // FUNCTION: SHH 0x10d15050 // FUNCTION: SHH360 0x82a69148
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		int index = m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths);
		if (index >= 0)
		{
			m_t = m_dPathSets[m_currentPathIndex].GetLocationInRangeByPathPointIndex(index + 1, m_dPaths);
			m_t /= m_dPathSets[m_currentPathIndex].GetPathLength(m_dPaths);
		}
		else
		{
			m_t = 1.0f;
		}
		while ((index + 1 != m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths) || m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths) == -1) && m_t < 1.0f)
		{
			m_t += EPSILON;
		}
		m_t = MClamp(m_t, 0.0f, 1.0f);
	}
}

void TCamComCombatSHV::GoToPreviousPathPosition() // FUNCTION: SHH 0x10d152c0 // FUNCTION: SHH360 0x82a69318
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		int index = m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths);
		if (index > 0)
		{
			m_t = m_dPathSets[m_currentPathIndex].GetLocationInRangeByPathPointIndex(index - 1, m_dPaths) / m_dPathSets[m_currentPathIndex].GetPathLength(m_dPaths);
		}
		else if (index == 0)
		{
			m_t = 0.0f;
		}
		else
		{
#ifdef _XBOX
			int numberOfPathPoints = m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths);
			ASSERT(numberOfPathPoints != 0);
			if (numberOfPathPoints == 1)
				m_t = 0.0f;
#else

			int numberOfPathPoints = m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths);



			ASSERT(numberOfPathPoints != 0);
			if (numberOfPathPoints == 1)
				m_t = 0.0f;
#endif
			m_t = m_dPathSets[m_currentPathIndex].GetLocationInRangeByPathPointIndex(numberOfPathPoints - 2, m_dPaths) / m_dPathSets[m_currentPathIndex].GetPathLength(m_dPaths);
		}
	}
}
TVector TCamComCombatSHV::GetPathPointPositionByIndex(int index) // FUNCTION: SHH 0x10d154d0 // FUNCTION: SHH360 0x82a69468
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		if (m_pathInterpolationTimer > 0.0f)
		{
			float t = 1.0f - m_pathInterpolationTimer / m_pathInterpolationTime;
			t = MClamp(t, 0.0f, 1.0f);
			return TGO::Interpolate(m_oldPathTarget, m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(index, m_dWaypoints, m_dPaths), t);
		}
		return m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(index, m_dWaypoints, m_dPaths);
	}
	return TVector::ZERO;
}
int TCamComCombatSHV::GetCurrentStartPointIndex() // FUNCTION: SHH 0x10d15700 // FUNCTION: SHH360 0x82a695e0
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		return m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths);
	}
	return -1;
}

void TCamComCombatSHV::AddToT(float t) // FUNCTION: SHH 0x10d15790 // FUNCTION: SHH360 0x82a652f8
{
	m_t += t;
	m_t = MathRange(m_t, 0.0f, 1.0f);
}

int TCamComCombatSHV::GetNumberOfPathPoints() // FUNCTION: SHH 0x10d15840 // FUNCTION: SHH360 0x82a69648
{
	if (m_currentPathIndex >= 0)
	{
		return m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths);
	}
	return 0;
}



// FUNCTION: SHH 0x10d17d30 ??_ETCamComCombatSHV@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a701b8
// FUNCTION: SHH 0x10d19a40 ??_G?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a6b420
// FUNCTION: SHH 0x10d19b80 ??_E?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a6b470
// FUNCTION: SHH 0x10d19cc0 ??_E?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a6b4c0
// FUNCTION: SHH 0x10d19d00 ??_G?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a6b510
// FUNCTION: SHH 0x10d19d40 ??_G?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a6f260
// FUNCTION: SHH 0x10d19d80 ??_G?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a6f2b0
// FUNCTION: SHH 0x10d19dc0 ??_E?$TArray@UTCombatTarget@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a6f300
// FUNCTION: SHH 0x10d1cb80 ??1TSHVCamComCombatPathPoint@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction.  // FUNCTION: SHH360 0x82a65d68
// FUNCTION: SHH 0x10d1cba0 ??1TSHVCamComPathSetEntry@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction.  // FUNCTION: SHH360 0x82a65d70
// FUNCTION: SHH 0x10d1cbc0 ??1TCombatTargetSequenceCategory@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction.  // FUNCTION: SHH360 0x82a65d78
// FUNCTION: SHH 0x10d1cc40 ??1TSHVCamComCombatWaypoint@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction.  // FUNCTION: SHH360 0x82a65db8
// FUNCTION: SHH 0x10d1cc60 ??1TSHVCamComCombatPath@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction.  // FUNCTION: SHH360 0x82a6b560
// FUNCTION: SHH 0x10d1ccc0 ??1TSHVCamComCombatPathSet@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction.  // FUNCTION: SHH360 0x82a6b598
// FUNCTION: SHH 0x10d1cd20 ??1TCombatTarget@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction.  // FUNCTION: SHH360 0x82a6b5d0
// FUNCTION: SHH 0x10d1d730 ??0TCombatTargetSequenceCategory@TCamComCombatSHV@@QAE@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a65e68
// FUNCTION: SHH 0x10d1d870 ??_GTCombatTargetSequenceCategory@TCamComCombatSHV@@QAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a65f18
// FUNCTION: SHH 0x10d1d910 ??0TSHVCamComCombatWaypoint@TCamComCombatSHV@@QAE@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a668b0
// FUNCTION: SHH 0x10d1d9d0 ??0TSHVCamComCombatPathSet@TCamComCombatSHV@@QAE@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a6fe70
// FUNCTION: SHH 0x10d1da90 ??_GTCombatTarget@TCamComCombatSHV@@QAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a6b6d0
// FUNCTION: SHH 0x10d205b0 ??4TCombatTargetSequenceCategory@TCamComCombatSHV@@QAEAAU01@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a660e8
// FUNCTION: SHH 0x10d206b0 ??4TSHVCamComCombatPathSet@TCamComCombatSHV@@QAEAAU01@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a70040
// FUNCTION: SHH 0x10d20730 ??4TSHVCamComCombatPath@TCamComCombatSHV@@QAEAAU01@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a700a8
// FUNCTION: SHH 0x10d207a0 ??4TCombatTarget@TCamComCombatSHV@@QAEAAU01@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a70108
// FUNCTION: SHH 0x10d183c0 ??1?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@UAE@XZ // FUNCTION: SHH360 0x82a6b2e0
template TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::~TArray();
// FUNCTION: SHH 0x10d184c0 ?OnHeapSwitch@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a65510
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::OnHeapSwitch();
// FUNCTION: SHH 0x10d18500 ?OnHeapReset@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a6b388
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::OnHeapReset();
// FUNCTION: SHH 0x10d1a3c0 ?At@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEAAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a65a58
template TCamComCombatSHV::TSHVCamComCombatWaypoint& TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::At(int);
// FUNCTION: SHH 0x10d1d140 ?SetLength@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXHABUTSHVCamComCombatWaypoint@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a6dd90
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::SetLength(int, TCamComCombatSHV::TSHVCamComCombatWaypoint const&);
// FUNCTION: SHH 0x10d1edd0 ?Add@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEHABUTSHVCamComCombatWaypoint@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a6e058
template int TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Add(TCamComCombatSHV::TSHVCamComCombatWaypoint const&);
// FUNCTION: SHH 0x10d1efe0 ?Erase@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@0@Z // FUNCTION: SHH360 0x82a69a28
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Erase(TCamComCombatSHV::TSHVCamComCombatWaypoint*, TCamComCombatSHV::TSHVCamComCombatWaypoint*);
// FUNCTION: SHH 0x10d1f120 ?SetAllocLength@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXH@Z // Record move/copy helper stack layout differs from retail. // FUNCTION: SHH360 0x82a6cac0
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::SetAllocLength(int);
// FUNCTION: SHH 0x10d1f2d0 ?Expand@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@AAEXH@Z // FUNCTION: SHH360 0x82a6cbe0
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Expand(int);
// FUNCTION: SHH 0x10d212c0 ?Allocate@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@CAPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a662f0
template TCamComCombatSHV::TSHVCamComCombatWaypoint* TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Allocate(int);
// FUNCTION: SHH 0x10d21310 ?MoveToNewBuffer@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@AAEXXZ // FUNCTION: SHH360 0x82a6cc88
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d17d70 ??0?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAE@XZ // FUNCTION: SHH360 0x82a65338
template TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::TArray();
// FUNCTION: SHH 0x10d17df0 ?OnHeapSwitch@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a65390
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::OnHeapSwitch();
// FUNCTION: SHH 0x10d17e30 ?OnHeapReset@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a6afd8
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::OnHeapReset();
// FUNCTION: SHH 0x10d17f00 ?Sort@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXP6AHPBUTSHVCamComCombatPathPoint@TCamComCombatSHV@@0@Z@Z // FUNCTION: SHH360 0x82a66708
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Sort(int (*)(const TCamComCombatSHV::TSHVCamComCombatPathPoint*, const TCamComCombatSHV::TSHVCamComCombatPathPoint*));
// FUNCTION: SHH 0x10d19a80 ??1?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@UAE@XZ // FUNCTION: SHH360 0x82a6af30
template TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::~TArray();
// FUNCTION: SHH 0x10d19e00 ?At@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEAAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a656e0
template TCamComCombatSHV::TSHVCamComCombatPathPoint& TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::At(int);
// FUNCTION: SHH 0x10d19ef0 ?Sort@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXHHP6AHPBUTSHVCamComCombatPathPoint@TCamComCombatSHV@@0@Z@Z // FUNCTION: SHH360 0x82a65770
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Sort(int, int, int (*)(const TCamComCombatSHV::TSHVCamComCombatPathPoint*, const TCamComCombatSHV::TSHVCamComCombatPathPoint*));
// FUNCTION: SHH 0x10d1cda0 ?SetLength@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXHABUTSHVCamComCombatPathPoint@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a6c3e0
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::SetLength(int, TCamComCombatSHV::TSHVCamComCombatPathPoint const&);
// FUNCTION: SHH 0x10d1db30 ??0?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82a6f390
template TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::TArray(TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint> const&);
// FUNCTION: SHH 0x10d1dc00 ?Add@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEHABUTSHVCamComCombatPathPoint@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a6c790
template int TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Add(TCamComCombatSHV::TSHVCamComCombatPathPoint const&);
// FUNCTION: SHH 0x10d1dde0 ?Erase@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@0@Z // FUNCTION: SHH360 0x82a69768
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Erase(TCamComCombatSHV::TSHVCamComCombatPathPoint*, TCamComCombatSHV::TSHVCamComCombatPathPoint*);
// FUNCTION: SHH 0x10d1dee0 ?SetAllocLength@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXH@Z // FUNCTION: SHH360 0x82a6b738
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::SetAllocLength(int);
// FUNCTION: SHH 0x10d1e0c0 ?Expand@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@AAEXH@Z // FUNCTION: SHH360 0x82a6b8a0
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Expand(int);
// FUNCTION: SHH 0x10d20810 ??4?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a6f4e0
template TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>& TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::operator=(TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint> const&);
// FUNCTION: SHH 0x10d208f0 ?Add@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a6e1f0
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Add(TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint> const&);
// FUNCTION: SHH 0x10d20980 ?Allocate@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@CAPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a66268
template TCamComCombatSHV::TSHVCamComCombatPathPoint* TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Allocate(int);
// FUNCTION: SHH 0x10d209d0 ?MoveToNewBuffer@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@AAEXXZ // FUNCTION: SHH360 0x82a6bd18
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d219b0 ?Reset@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXXZ // FUNCTION: SHH360 0x82a69cd0
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Reset();
// FUNCTION: SHH 0x10d187e0 ??1?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@UAE@XZ // FUNCTION: SHH360 0x82a6f000
template TArray<TCamComCombatSHV::TSHVCamComCombatPath>::~TArray();
// FUNCTION: SHH 0x10d188e0 ?OnHeapSwitch@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a65610
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::OnHeapSwitch();
// FUNCTION: SHH 0x10d18920 ?OnHeapReset@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a6f0a0
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::OnHeapReset();
// FUNCTION: SHH 0x10d1a7a0 ?At@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEAAUTSHVCamComCombatPath@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a65c38
template TCamComCombatSHV::TSHVCamComCombatPath& TArray<TCamComCombatSHV::TSHVCamComCombatPath>::At(int);
// FUNCTION: SHH 0x10d1d3c0 ?SetLength@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXHABUTSHVCamComCombatPath@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a73638
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::SetLength(int, TCamComCombatSHV::TSHVCamComCombatPath const&);
// FUNCTION: SHH 0x10d1f8b0 ?Add@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEHABUTSHVCamComCombatPath@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a73890
template int TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Add(TCamComCombatSHV::TSHVCamComCombatPath const&);
// FUNCTION: SHH 0x10d1fbf0 ?Erase@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXPAUTSHVCamComCombatPath@TCamComCombatSHV@@0@Z // FUNCTION: SHH360 0x82a713d0
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Erase(TCamComCombatSHV::TSHVCamComCombatPath*, TCamComCombatSHV::TSHVCamComCombatPath*);
// FUNCTION: SHH 0x10d1fce0 ?SetAllocLength@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXH@Z // FUNCTION: SHH360 0x82a72708
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::SetAllocLength(int);
// FUNCTION: SHH 0x10d1fe80 ?Expand@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@AAEXH@Z // FUNCTION: SHH360 0x82a72820
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Expand(int);
// FUNCTION: SHH 0x10d215e0 ?Allocate@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@CAPAUTSHVCamComCombatPath@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a66348
template TCamComCombatSHV::TSHVCamComCombatPath* TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Allocate(int);
// FUNCTION: SHH 0x10d21630 ?MoveToNewBuffer@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@AAEXXZ // FUNCTION: SHH360 0x82a72b18
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d17f30 ??0?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAE@XZ // FUNCTION: SHH360 0x82a653b8
template TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::TArray();
// FUNCTION: SHH 0x10d17fb0 ?OnHeapSwitch@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a65410
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10d17ff0 ?OnHeapReset@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a6b118
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::OnHeapReset();
// FUNCTION: SHH 0x10d180c0 ?Sort@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXP6AHPBUTSHVCamComPathSetEntry@TCamComCombatSHV@@0@Z@Z // FUNCTION: SHH360 0x82a66720
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Sort(int (*)(const TCamComCombatSHV::TSHVCamComPathSetEntry*, const TCamComCombatSHV::TSHVCamComPathSetEntry*));
// FUNCTION: SHH 0x10d19bc0 ??1?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@UAE@XZ // FUNCTION: SHH360 0x82a6b070
template TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::~TArray();
// FUNCTION: SHH 0x10d1a060 ?At@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEAAUTSHVCamComPathSetEntry@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a65848
template TCamComCombatSHV::TSHVCamComPathSetEntry& TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::At(int);
// FUNCTION: SHH 0x10d1a150 ?Sort@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXHHP6AHPBUTSHVCamComPathSetEntry@TCamComCombatSHV@@0@Z@Z // FUNCTION: SHH360 0x82a658d8
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Sort(int, int, int (*)(const TCamComCombatSHV::TSHVCamComPathSetEntry*, const TCamComCombatSHV::TSHVCamComPathSetEntry*));
// FUNCTION: SHH 0x10d1ced0 ?SetLength@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXHABUTSHVCamComPathSetEntry@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a6c4d0
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::SetLength(int, TCamComCombatSHV::TSHVCamComPathSetEntry const&);
// FUNCTION: SHH 0x10d1e160 ??0?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82a6f400
template TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::TArray(TArray<TCamComCombatSHV::TSHVCamComPathSetEntry> const&);
// FUNCTION: SHH 0x10d1e230 ?Add@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEHABUTSHVCamComPathSetEntry@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a6c8b8
template int TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Add(TCamComCombatSHV::TSHVCamComPathSetEntry const&);
// FUNCTION: SHH 0x10d1e410 ?Erase@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@0@Z // FUNCTION: SHH360 0x82a69860
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Erase(TCamComCombatSHV::TSHVCamComPathSetEntry*, TCamComCombatSHV::TSHVCamComPathSetEntry*);
// FUNCTION: SHH 0x10d1e520 ?SetAllocLength@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXH@Z // FUNCTION: SHH360 0x82a6b948
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10d1e700 ?Expand@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@AAEXH@Z // FUNCTION: SHH360 0x82a6bab0
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Expand(int);
// FUNCTION: SHH 0x10d20b80 ??4?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a6f580
template TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>& TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::operator=(TArray<TCamComCombatSHV::TSHVCamComPathSetEntry> const&);
// FUNCTION: SHH 0x10d20c60 ?Add@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a6e260
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Add(TArray<TCamComCombatSHV::TSHVCamComPathSetEntry> const&);
// FUNCTION: SHH 0x10d20cf0 ?Allocate@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@CAPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a66298
template TCamComCombatSHV::TSHVCamComPathSetEntry* TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Allocate(int);
// FUNCTION: SHH 0x10d20d40 ?MoveToNewBuffer@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@AAEXXZ // FUNCTION: SHH360 0x82a6bdd8
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d21ab0 ?Reset@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXXZ // FUNCTION: SHH360 0x82a69d68
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Reset();
// FUNCTION: SHH 0x10d185d0 ??1?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@UAE@XZ // FUNCTION: SHH360 0x82a6eed0
template TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::~TArray();
// FUNCTION: SHH 0x10d186d0 ?OnHeapSwitch@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a65590
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::OnHeapSwitch();
// FUNCTION: SHH 0x10d18710 ?OnHeapReset@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a6ef70
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::OnHeapReset();
// FUNCTION: SHH 0x10d1a510 ?At@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEAAUTSHVCamComCombatPathSet@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a65b08
template TCamComCombatSHV::TSHVCamComCombatPathSet& TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::At(int);
// FUNCTION: SHH 0x10d1a600 ?At@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QBEABUTSHVCamComCombatPathSet@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a65b90
template TCamComCombatSHV::TSHVCamComCombatPathSet const& TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::At(int) const;
// FUNCTION: SHH 0x10d1d280 ?SetLength@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXHABUTSHVCamComCombatPathSet@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a73578
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::SetLength(int, TCamComCombatSHV::TSHVCamComCombatPathSet const&);
// FUNCTION: SHH 0x10d1f370 ?Add@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEHABUTSHVCamComCombatPathSet@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a737b8
template int TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Add(TCamComCombatSHV::TSHVCamComCombatPathSet const&);
// FUNCTION: SHH 0x10d1f5b0 ?Erase@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@0@Z // FUNCTION: SHH360 0x82a712d8
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Erase(TCamComCombatSHV::TSHVCamComCombatPathSet*, TCamComCombatSHV::TSHVCamComCombatPathSet*);
// FUNCTION: SHH 0x10d1f6a0 ?SetAllocLength@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXH@Z // FUNCTION: SHH360 0x82a72548
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::SetAllocLength(int);
// FUNCTION: SHH 0x10d1f810 ?Expand@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@AAEXH@Z // FUNCTION: SHH360 0x82a72660
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Expand(int);
// FUNCTION: SHH 0x10d21450 ?Allocate@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@CAPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a66320
template TCamComCombatSHV::TSHVCamComCombatPathSet* TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Allocate(int);
// FUNCTION: SHH 0x10d214a0 ?MoveToNewBuffer@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@AAEXXZ // FUNCTION: SHH360 0x82a72a88
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d180f0 ??0?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAE@XZ // FUNCTION: SHH360 0x82a65438
template TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::TArray();
// FUNCTION: SHH 0x10d18170 ??1?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@UAE@XZ // FUNCTION: SHH360 0x82a6b1b0
template TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::~TArray();
// FUNCTION: SHH 0x10d18290 ?OnHeapSwitch@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a65490
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::OnHeapSwitch();
// FUNCTION: SHH 0x10d182d0 ?OnHeapReset@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a6b250
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::OnHeapReset();
// FUNCTION: SHH 0x10d1a2d0 ?At@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEAAUTCombatTargetSequenceCategory@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a659a8
template TCamComCombatSHV::TCombatTargetSequenceCategory& TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::At(int);
// FUNCTION: SHH 0x10d1d000 ?SetLength@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEXHABUTCombatTargetSequenceCategory@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a6c5c0
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::SetLength(int, TCamComCombatSHV::TCombatTargetSequenceCategory const&);
// FUNCTION: SHH 0x10d1e7a0 ??0?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82a6f470
template TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::TArray(TArray<TCamComCombatSHV::TCombatTargetSequenceCategory> const&);
// FUNCTION: SHH 0x10d1e870 ?Add@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEHABUTCombatTargetSequenceCategory@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a6c9e0
template int TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::Add(TCamComCombatSHV::TCombatTargetSequenceCategory const&);
// FUNCTION: SHH 0x10d1eab0 ?Erase@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEXPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@0@Z // FUNCTION: SHH360 0x82a69958
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::Erase(TCamComCombatSHV::TCombatTargetSequenceCategory*, TCamComCombatSHV::TCombatTargetSequenceCategory*);
// FUNCTION: SHH 0x10d1ebd0 ?SetAllocLength@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEXH@Z // FUNCTION: SHH360 0x82a6bb58
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::SetAllocLength(int);
// FUNCTION: SHH 0x10d1ed30 ?Expand@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@AAEXH@Z // FUNCTION: SHH360 0x82a6bc70
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::Expand(int);
// FUNCTION: SHH 0x10d20ef0 ??4?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a6f620
template TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>& TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::operator=(TArray<TCamComCombatSHV::TCombatTargetSequenceCategory> const&);
// FUNCTION: SHH 0x10d20fd0 ?Add@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a6e2d0
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::Add(TArray<TCamComCombatSHV::TCombatTargetSequenceCategory> const&);
// FUNCTION: SHH 0x10d21060 ?Allocate@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@CAPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a662c8
template TCamComCombatSHV::TCombatTargetSequenceCategory* TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::Allocate(int);
// FUNCTION: SHH 0x10d210b0 ?MoveToNewBuffer@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@AAEXXZ // FUNCTION: SHH360 0x82a6be98
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d21bb0 ?Reset@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEXXZ // FUNCTION: SHH360 0x82a69e00
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::Reset();
// FUNCTION: SHH 0x10d189f0 ??1?$TArray@UTCombatTarget@TCamComCombatSHV@@@@UAE@XZ // FUNCTION: SHH360 0x82a6f130
template TArray<TCamComCombatSHV::TCombatTarget>::~TArray();
// FUNCTION: SHH 0x10d18b10 ?OnHeapSwitch@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a65690
template void TArray<TCamComCombatSHV::TCombatTarget>::OnHeapSwitch();
// FUNCTION: SHH 0x10d18b50 ?OnHeapReset@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@UAEXXZ // FUNCTION: SHH360 0x82a6f1d0
template void TArray<TCamComCombatSHV::TCombatTarget>::OnHeapReset();
// FUNCTION: SHH 0x10d1a940 ?At@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEAAUTCombatTarget@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a65ce0
template TCamComCombatSHV::TCombatTarget& TArray<TCamComCombatSHV::TCombatTarget>::At(int);
// FUNCTION: SHH 0x10d1d570 ?SetLength@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXHABUTCombatTarget@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a736f8
template void TArray<TCamComCombatSHV::TCombatTarget>::SetLength(int, TCamComCombatSHV::TCombatTarget const&);
// FUNCTION: SHH 0x10d1ff20 ?Add@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEHABUTCombatTarget@TCamComCombatSHV@@@Z // FUNCTION: SHH360 0x82a73968
template int TArray<TCamComCombatSHV::TCombatTarget>::Add(TCamComCombatSHV::TCombatTarget const&);
// FUNCTION: SHH 0x10d202a0 ?Erase@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXPAUTCombatTarget@TCamComCombatSHV@@0@Z // FUNCTION: SHH360 0x82a714c0
template void TArray<TCamComCombatSHV::TCombatTarget>::Erase(TCamComCombatSHV::TCombatTarget*, TCamComCombatSHV::TCombatTarget*);
// FUNCTION: SHH 0x10d203b0 ?SetAllocLength@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXH@Z // FUNCTION: SHH360 0x82a728c8
template void TArray<TCamComCombatSHV::TCombatTarget>::SetAllocLength(int);
// FUNCTION: SHH 0x10d20510 ?Expand@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@AAEXH@Z // FUNCTION: SHH360 0x82a729e0
template void TArray<TCamComCombatSHV::TCombatTarget>::Expand(int);
// FUNCTION: SHH 0x10d217c0 ?Allocate@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@CAPAUTCombatTarget@TCamComCombatSHV@@H@Z // FUNCTION: SHH360 0x82a66370
template TCamComCombatSHV::TCombatTarget* TArray<TCamComCombatSHV::TCombatTarget>::Allocate(int);
// FUNCTION: SHH 0x10d21810 ?MoveToNewBuffer@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@AAEXXZ // FUNCTION: SHH360 0x82a72ba8
template void TArray<TCamComCombatSHV::TCombatTarget>::MoveToNewBuffer();

// FUNCTION: SHH 0x10d18c40 ??$XML_ElementList@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a71838
// FUNCTION: SHH 0x10d18e40 ??$XML_ElementList@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a718d8
// FUNCTION: SHH 0x10d19040 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a71978
// FUNCTION: SHH 0x10d19240 ??$XML_ElementList@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@H@Z // Waypoint list formatter dispatch reserves 96 fewer frame bytes than retail. // FUNCTION: SHH360 0x82a72c38
// FUNCTION: SHH 0x10d19440 ??$XML_ElementList@UTSHVCamComCombatPath@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a74448
// FUNCTION: SHH 0x10d19640 ??$XML_ElementList@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a744e8
// FUNCTION: SHH 0x10d19840 ??$XML_ElementList@UTCombatTarget@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCombatTarget@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a74588
// FUNCTION: SHH 0x10d1a000 ??$Destroy@PAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@@opt@@YAXPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a696a8
// FUNCTION: SHH 0x10d1a260 ??$Destroy@PAUTSHVCamComPathSetEntry@TCamComCombatSHV@@@opt@@YAXPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a696d8
// FUNCTION: SHH 0x10d1a4b0 ??$Destroy@PAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@@opt@@YAXPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a69738
// FUNCTION: SHH 0x10d1a6f0 ??$Destroy@PAUTSHVCamComCombatPathSet@TCamComCombatSHV@@@opt@@YAXPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a6dc40
// FUNCTION: SHH 0x10d1a890 ??$Destroy@PAUTSHVCamComCombatPath@TCamComCombatSHV@@@opt@@YAXPAUTSHVCamComCombatPath@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a6dc70
// FUNCTION: SHH 0x10d1aa30 ??$XML_ElementList@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a70248
// FUNCTION: SHH 0x10d1abc0 ??$XML_ElementList@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a703e8
// FUNCTION: SHH 0x10d1ace0 ??$XML_ElementList@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a70548
// FUNCTION: SHH 0x10d1aeb0 ??$XML_ElementList@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a707f0
// FUNCTION: SHH 0x10d1b040 ??$XML_ElementList@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a70990
// FUNCTION: SHH 0x10d1b160 ??$XML_ElementList@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a70af0
// FUNCTION: SHH 0x10d1b330 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a70d98
// FUNCTION: SHH 0x10d1b4e0 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a70ef0
// FUNCTION: SHH 0x10d1b620 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a71018
// FUNCTION: SHH 0x10d1b7f0 ??$XML_ElementList@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a71eb0
// FUNCTION: SHH 0x10d1b9c0 ??$XML_ElementList@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a72088
// FUNCTION: SHH 0x10d1bb10 ??$XML_ElementList@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a72228
// FUNCTION: SHH 0x10d1bce0 ??$XML_ElementList@UTSHVCamComCombatPath@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a73ed0
// FUNCTION: SHH 0x10d1bea0 ??$XML_ElementList@UTSHVCamComCombatPath@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a73a48
// FUNCTION: SHH 0x10d1bfe0 ??$XML_ElementList@UTSHVCamComCombatPath@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a72cd8
// FUNCTION: SHH 0x10d1c1b0 ??$XML_ElementList@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a74078
// FUNCTION: SHH 0x10d1c370 ??$XML_ElementList@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a73b68
// FUNCTION: SHH 0x10d1c4b0 ??$XML_ElementList@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a72f98
// FUNCTION: SHH 0x10d1c680 ??$XML_ElementList@UTCombatTarget@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a74228
// FUNCTION: SHH 0x10d1c850 ??$XML_ElementList@UTCombatTarget@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a73c88
// FUNCTION: SHH 0x10d1c9b0 ??$XML_ElementList@UTCombatTarget@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatSHV@@@@H@Z // FUNCTION: SHH360 0x82a73258
// FUNCTION: SHH 0x10d20ac0 ??$Move@PAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a69ba0
// FUNCTION: SHH 0x10d20e30 ??$Move@PAUTSHVCamComPathSetEntry@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a69c20
// FUNCTION: SHH 0x10d21130 ??$UninitializedCopy@PAUTCombatTargetSequenceCategory@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a69c50
// FUNCTION: SHH 0x10d211f0 ??$Move@PAUTCombatTargetSequenceCategory@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a69ca0
// FUNCTION: SHH 0x10d21390 ??$UninitializedCopy@PAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a6bf28
// FUNCTION: SHH 0x10d21520 ??$UninitializedCopy@PAUTSHVCamComCombatPathSet@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a71a88
// FUNCTION: SHH 0x10d216f0 ??$Move@PAUTSHVCamComCombatPath@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComCombatPath@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a71b58
// FUNCTION: SHH 0x10d218d0 ??$UninitializedCopy@PAUTCombatTarget@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTCombatTarget@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a71b88
// FUNCTION: SHH 0x10d21940 ??$Move@PAUTCombatTarget@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTCombatTarget@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a71bd8
// FUNCTION: SHH 0x10d21a70 ??$Add@PBUTSHVCamComCombatPathPoint@TCamComCombatSHV@@@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXPBUTSHVCamComCombatPathPoint@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a6cd28
// FUNCTION: SHH 0x10d21b70 ??$Add@PBUTSHVCamComPathSetEntry@TCamComCombatSHV@@@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXPBUTSHVCamComPathSetEntry@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a6cd68
// FUNCTION: SHH 0x10d21c90 ??$Add@PBUTCombatTargetSequenceCategory@TCamComCombatSHV@@@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEXPBUTCombatTargetSequenceCategory@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a6cda8
// FUNCTION: SHH 0x10d21cd0 ??$MoveOpt@PAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a69f10
// FUNCTION: SHH 0x10d21d90 ??$MoveOpt@PAUTSHVCamComCombatPathSet@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a71600
// FUNCTION: SHH 0x10d21e80 ??$placement_new@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@U12@@@YAPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@PAXABU01@@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a66b28
// FUNCTION: SHH 0x10d21f00 ??$placement_new@UTSHVCamComCombatPath@TCamComCombatSHV@@U12@@@YAPAUTSHVCamComCombatPath@TCamComCombatSHV@@PAXABU01@@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a70188
// FUNCTION: SHH 0x10d21fe0 ??$placement_new@UTCombatTarget@TCamComCombatSHV@@U12@@@YAPAUTCombatTarget@TCamComCombatSHV@@PAXABU01@@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a701a0

// FUNCTION: SHH 0x10d15890 static ValidateName // FUNCTION: SHH360 0x82a650f8 static ValidateName

// FUNCTION: SHH360 0x82a651c8 ?GetPathLength@TSHVCamComCombatPath@TCamComCombatSHV@@QAAMXZ
// FUNCTION: SHH360 0x82a653b0 ?Length@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QBAHXZ
// FUNCTION: SHH360 0x82a65430 ?Length@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QBAHXZ
// FUNCTION: SHH360 0x82a654b0 ?Length@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QBAHXZ
// FUNCTION: SHH360 0x82a654b8 ??0?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAA@XZ
// FUNCTION: SHH360 0x82a65530 ?Length@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QBAHXZ
// FUNCTION: SHH360 0x82a65538 ??0?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAA@XZ
// FUNCTION: SHH360 0x82a655b0 ?Length@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QBAHXZ
// FUNCTION: SHH360 0x82a655b8 ??0?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAA@XZ
// FUNCTION: SHH360 0x82a65630 ?Length@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QBAHXZ
// FUNCTION: SHH360 0x82a65638 ??0?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAA@XZ
// FUNCTION: SHH360 0x82a656b0 ?Length@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QBAHXZ
// FUNCTION: SHH360 0x82a656b8 ?Begin@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAAPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a656c0 ?End@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAAPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65820 ?Begin@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAAPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65828 ?End@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAAPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65988 ?Begin@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAAPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65990 ?End@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAAPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65a30 ?Begin@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAAPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65a38 ?End@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAAPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65ae8 ?Begin@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAAPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65af0 ?End@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAAPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65c18 ?Begin@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAAPAUTSHVCamComCombatPath@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65c20 ?End@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAAPAUTSHVCamComCombatPath@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65cc0 ?Begin@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAAPAUTCombatTarget@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65cc8 ?End@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAAPAUTCombatTarget@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65dc0 ??_GTSHVCamComCombatPathPoint@TCamComCombatSHV@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a65e10 ??_GTSHVCamComPathSetEntry@TCamComCombatSHV@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a65f80 ??_GTSHVCamComCombatWaypoint@TCamComCombatSHV@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a65fd0 ?Back@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAAAAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65fe0 ?Back@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAAAAUTSHVCamComPathSetEntry@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a65ff0 ?Back@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAAAAUTCombatTargetSequenceCategory@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a66000 ?Back@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAAAAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a66010 ?Back@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAAAAUTSHVCamComCombatPathSet@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a66020 ?Back@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAAAAUTSHVCamComCombatPath@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a66030 ?Back@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAAAAUTCombatTarget@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a66040 ??4TSHVCamComCombatPathPoint@TCamComCombatSHV@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82a66090 ??4TSHVCamComPathSetEntry@TCamComCombatSHV@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82a66188 ??4TSHVCamComCombatWaypoint@TCamComCombatSHV@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82a661f8 ?IsPtrType@?$type_utils@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@SA_NXZ
// FUNCTION: SHH360 0x82a66200 ?IsInGlobalHeap@?$type_utils@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@SA_NABUTSHVCamComCombatPathPoint@TCamComCombatSHV@@@Z
// FUNCTION: SHH360 0x82a66208 ?IsPtrType@?$type_utils@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@SA_NXZ
// FUNCTION: SHH360 0x82a66210 ?IsInGlobalHeap@?$type_utils@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@SA_NABUTSHVCamComPathSetEntry@TCamComCombatSHV@@@Z
// FUNCTION: SHH360 0x82a66218 ?IsPtrType@?$type_utils@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@SA_NXZ
// FUNCTION: SHH360 0x82a66220 ?IsInGlobalHeap@?$type_utils@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@SA_NABUTCombatTargetSequenceCategory@TCamComCombatSHV@@@Z
// FUNCTION: SHH360 0x82a66228 ?IsPtrType@?$type_utils@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@SA_NXZ
// FUNCTION: SHH360 0x82a66230 ?IsInGlobalHeap@?$type_utils@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@SA_NABUTSHVCamComCombatWaypoint@TCamComCombatSHV@@@Z
// FUNCTION: SHH360 0x82a66238 ?IsPtrType@?$type_utils@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@SA_NXZ
// FUNCTION: SHH360 0x82a66240 ?IsInGlobalHeap@?$type_utils@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@SA_NABUTSHVCamComCombatPathSet@TCamComCombatSHV@@@Z
// FUNCTION: SHH360 0x82a66248 ?IsPtrType@?$type_utils@UTSHVCamComCombatPath@TCamComCombatSHV@@@@SA_NXZ
// FUNCTION: SHH360 0x82a66250 ?IsInGlobalHeap@?$type_utils@UTSHVCamComCombatPath@TCamComCombatSHV@@@@SA_NABUTSHVCamComCombatPath@TCamComCombatSHV@@@Z
// FUNCTION: SHH360 0x82a66258 ?IsPtrType@?$type_utils@UTCombatTarget@TCamComCombatSHV@@@@SA_NXZ
// FUNCTION: SHH360 0x82a66260 ?IsInGlobalHeap@?$type_utils@UTCombatTarget@TCamComCombatSHV@@@@SA_NABUTCombatTarget@TCamComCombatSHV@@@Z
// FUNCTION: SHH360 0x82a66398 ?Begin@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QBAPBUTSHVCamComCombatPathPoint@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a663a0 ?End@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QBAPBUTSHVCamComCombatPathPoint@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a663c0 ?Begin@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QBAPBUTSHVCamComPathSetEntry@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a663c8 ?End@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QBAPBUTSHVCamComPathSetEntry@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a663e8 ?Begin@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QBAPBUTCombatTargetSequenceCategory@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a663f0 ?End@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QBAPBUTCombatTargetSequenceCategory@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a66408 ??$placement_new@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@U12@@@YAPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a66440 ??$placement_new@UTSHVCamComPathSetEntry@TCamComCombatSHV@@U12@@@YAPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a66478 ??$placement_new@UTCombatTargetSequenceCategory@TCamComCombatSHV@@U12@@@YAPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a66700 ??A?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAAAAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@H@Z
// FUNCTION: SHH360 0x82a66718 ??A?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAAAAUTSHVCamComPathSetEntry@TCamComCombatSHV@@H@Z
// FUNCTION: SHH360 0x82a66730 ??A?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAAAAUTCombatTargetSequenceCategory@TCamComCombatSHV@@H@Z
// FUNCTION: SHH360 0x82a66738 ??A?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAAAAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@H@Z
// FUNCTION: SHH360 0x82a66740 ??A?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAAAAUTSHVCamComCombatPathSet@TCamComCombatSHV@@H@Z
// FUNCTION: SHH360 0x82a66748 ??A?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QBAABUTSHVCamComCombatPathSet@TCamComCombatSHV@@H@Z
// FUNCTION: SHH360 0x82a66750 ??A?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAAAAUTSHVCamComCombatPath@TCamComCombatSHV@@H@Z
// FUNCTION: SHH360 0x82a66758 ??A?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAAAAUTCombatTarget@TCamComCombatSHV@@H@Z
// FUNCTION: SHH360 0x82a66760 ??$DestroyOpt@PAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@@detail@opt@@YAXPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a667b0 ??$DestroyOpt@PAUTSHVCamComPathSetEntry@TCamComCombatSHV@@@detail@opt@@YAXPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a66800 ??$DestroyOpt@PAUTCombatTargetSequenceCategory@TCamComCombatSHV@@@detail@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a66860 ??$DestroyOpt@PAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@@detail@opt@@YAXPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a66900 ??$UninitializedCopyOpt@PAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a66948 ??$MoveOpt@PAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a669b8 ??$UninitializedCopyOpt@PAUTSHVCamComPathSetEntry@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a66a00 ??$MoveOpt@PAUTSHVCamComPathSetEntry@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a66a70 ??$UninitializedCopyOpt@PAUTCombatTargetSequenceCategory@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a66ac0 ??$MoveOpt@PAUTCombatTargetSequenceCategory@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a69708 ??$Destroy@PAUTCombatTargetSequenceCategory@TCamComCombatSHV@@@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@0@Z
// FUNCTION: SHH360 0x82a69b50 ??$UninitializedCopy@PAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@00@Z
// FUNCTION: SHH360 0x82a69bd0 ??$UninitializedCopy@PAUTSHVCamComPathSetEntry@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@00@Z
// FUNCTION: SHH360 0x82a69e90 ??$UninitializedCopyOpt@PAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a6b610 ??_GTSHVCamComCombatPathSet@TCamComCombatSHV@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a6b670 ??_GTSHVCamComCombatPath@TCamComCombatSHV@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a6bf58 ??$Move@PAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@00@Z
// FUNCTION: SHH360 0x82a6c4b8 ?Reserve@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a6c5a8 ?Reserve@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a6c668 ?Reserve@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a6c680 ??$DestroyOpt@PAUTSHVCamComCombatPathSet@TCamComCombatSHV@@@detail@opt@@YAXPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a6c6d8 ??$DestroyOpt@PAUTSHVCamComCombatPath@TCamComCombatSHV@@@detail@opt@@YAXPAUTSHVCamComCombatPath@TCamComCombatSHV@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a6c730 ??$DestroyOpt@PAUTCombatTarget@TCamComCombatSHV@@@detail@opt@@YAXPAUTCombatTarget@TCamComCombatSHV@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a6dca0 ??$Destroy@PAUTCombatTarget@TCamComCombatSHV@@@opt@@YAXPAUTCombatTarget@TCamComCombatSHV@@0@Z
// FUNCTION: SHH360 0x82a6dcd0 ?AddAndGet@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAAAAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@ABU23@@Z
// FUNCTION: SHH360 0x82a6dd10 ?AddAndGet@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAAAAUTSHVCamComPathSetEntry@TCamComCombatSHV@@ABU23@@Z
// FUNCTION: SHH360 0x82a6dd50 ?AddAndGet@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAAAAUTCombatTargetSequenceCategory@TCamComCombatSHV@@ABU23@@Z
// FUNCTION: SHH360 0x82a6e040 ?Reserve@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a6f350 ?AddAndGet@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAAAAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@ABU23@@Z
// FUNCTION: SHH360 0x82a6fbc8 ?GetRTTIName@TCamComCombatSHV@@SAPBDXZ
// FUNCTION: SHH360 0x82a6fc00 ?GetRTTI@TCamComCombatSHV@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a6fda8 ??$XML_SerializationDelegate@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@YAXAAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a6fe08 ??$XML_SerializationDelegate@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@YAXAAUTSHVCamComPathSetEntry@TCamComCombatSHV@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a6fe68 ??$XML_SerializationDelegate@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@YAXAAUTCombatTargetSequenceCategory@TCamComCombatSHV@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a6ff08 ??0TSHVCamComCombatPath@TCamComCombatSHV@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82a6ff98 ??0TCombatTarget@TCamComCombatSHV@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82a70170 ??$placement_new@UTSHVCamComCombatPathSet@TCamComCombatSHV@@U12@@@YAPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a706f0 ??$XML_ElementList@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH360 0x82a70c98 ??$XML_ElementList@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH360 0x82a71200 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH360 0x82a715b0 ??$UninitializedCopyOpt@PAUTSHVCamComCombatPathSet@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a71660 ??$UninitializedCopyOpt@PAUTSHVCamComCombatPath@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTSHVCamComCombatPath@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a716b0 ??$MoveOpt@PAUTSHVCamComCombatPath@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTSHVCamComCombatPath@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a71710 ??$UninitializedCopyOpt@PAUTCombatTarget@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTCombatTarget@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a71760 ??$MoveOpt@PAUTCombatTarget@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTCombatTarget@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a71a18 ??$XML_SerializationDelegate@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@YAXAAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a71ad8 ??$Move@PAUTSHVCamComCombatPathSet@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@00@Z
// FUNCTION: SHH360 0x82a71b08 ??$UninitializedCopy@PAUTSHVCamComCombatPath@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComCombatPath@TCamComCombatSHV@@00@Z
// FUNCTION: SHH360 0x82a72400 ??$XML_ElementList@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH360 0x82a72530 ??$XML_SerializationDelegate@UTSHVCamComCombatPath@TCamComCombatSHV@@@@YAXAAUTSHVCamComCombatPath@TCamComCombatSHV@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a72538 ??$XML_SerializationDelegate@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@YAXAAUTSHVCamComCombatPathSet@TCamComCombatSHV@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a72540 ??$XML_SerializationDelegate@UTCombatTarget@TCamComCombatSHV@@@@YAXAAUTCombatTarget@TCamComCombatSHV@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a72ec0 ??$XML_ElementList@UTSHVCamComCombatPath@TCamComCombatSHV@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH360 0x82a73180 ??$XML_ElementList@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH360 0x82a73440 ??$XML_ElementList@UTCombatTarget@TCamComCombatSHV@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH360 0x82a73620 ?Reserve@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a736e0 ?Reserve@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a737a0 ?Reserve@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a73e10 ?AddAndGet@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAAAAUTSHVCamComCombatPathSet@TCamComCombatSHV@@ABU23@@Z
// FUNCTION: SHH360 0x82a73e50 ?AddAndGet@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAAAAUTSHVCamComCombatPath@TCamComCombatSHV@@ABU23@@Z
// FUNCTION: SHH360 0x82a73e90 ?AddAndGet@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAAAAUTCombatTarget@TCamComCombatSHV@@ABU23@@Z
