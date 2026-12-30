#include "TNavMeshOccupier.h"
#include "StdDynArray.hpp"
#include "IObject.h"
#include "ICharacter.h"
#include "IInteractiveMesh.h"
#include "GO.h"
#include "StdRTTI.h"
#include "../GCoreTimers.h"
#include "../AIDatabase.h"
#include "../AITools.h"
#include "../AIBrain.h"
#include "../AIAStarNavMeshFace.h"
#include "AI.h"
#include "../../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "../../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "PC/StdMathMatrix_pc.hpp"
#include <float.h>
#include "../../GMesh/GMAttachment.h"
#include "StdMathLineSeg.h"
static int s_nUnblockTimerOffset = 0;
static int s_nRetestTimerOffset = 0;
struct TObjectOverlapCallbackData // FUNCTION: SHH 0x10332320 ??0TObjectOverlapCallbackData@@QAE@XZ // FUNCTION: SHH360 0x823f7488
{
	IObject* pObj;
	TNavMeshOccupier* pOccupier;
	TVector ObjLoc;
	TBoundBox ObjBound;
	TVector corner[4];
	TPlane planes[4];
	float sideLenSq[4];
	TVector corner2[4];
	TVector AABEdge[4];
	TNMFaceLocater objOnFace;

	void Set(IObject* pObject, TNavMeshOccupier* pOccupier) // FUNCTION: SHH 0x103318c0 // STUB: SHH360 0x823f70d0
	{
		pObj = pObject;
		this->pOccupier = pOccupier;
		ObjLoc.Set(pObj->Mtx_GetPosition());
		pObj->Phys_GetAABB(ObjBound);
		corner[0] = TVector(ObjBound.m_vMin.x, ObjBound.m_vMin.y, ObjBound.m_vMin.z);
		corner[1] = TVector(ObjBound.m_vMin.x, ObjBound.m_vMin.y, ObjBound.m_vMax.z);
		corner[2] = TVector(ObjBound.m_vMax.x, ObjBound.m_vMin.y, ObjBound.m_vMax.z);
		corner[3] = TVector(ObjBound.m_vMax.x, ObjBound.m_vMin.y, ObjBound.m_vMin.z);
		planes[0] = TPlane(corner[1] - corner[0], corner[0]);
		planes[1] = TPlane(corner[2] - corner[1], corner[1]);
		planes[2] = TPlane(corner[3] - corner[2], corner[2]);
		planes[3] = TPlane(corner[0] - corner[3], corner[3]);
		for (unsigned int nPlane = 0; nPlane < 4; ++nPlane)
		{
			unsigned int nCorner1 = nPlane;
			unsigned int nCorner2 = (nPlane == 0) ? 3 : nPlane - 1;
			const TVector& corner1 = corner[nCorner1];
			corner2[nPlane].Set(corner[nCorner2]);
			AABEdge[nPlane].Set(corner1 - corner2[nPlane]);
			sideLenSq[nPlane] = AABEdge[nPlane].Length();
			sideLenSq[nPlane] *= sideLenSq[nPlane];
		}
		objOnFace.Set(0xff, 0xffff);
	}
};

static void NavObjectOnFaceCallback(TAIAStarNodeNavMeshFace* pFaceNode, void* pData) // FUNCTION: SHH 0x1032d1e0 static NavObjectOnFaceCallback // FUNCTION: SHH360 0x823f6828 static NavObjectOnFaceCallback
{
	TObjectOverlapCallbackData* pCallbackdata = static_cast<TObjectOverlapCallbackData*>(pData);
	IObject* pObj = pCallbackdata->pObj;
	if (!pObj)
		return;
	TNavMesh* pNavmesh = TNavMesh::GetInstance();
	TNMArea* pArea = pNavmesh->GetArea(pFaceNode->m_FaceNode);
	float dist;
	if (pNavmesh->PointInFace(pFaceNode->m_FaceNode, pCallbackdata->ObjLoc, dist))
	{
		pCallbackdata->objOnFace = pFaceNode->m_FaceNode;
	}
}

static void NavFaceObjOverlapCallback(TAIAStarNodeNavMeshFace* pFaceNode, void* pData) // FUNCTION: SHH 0x1032d460 static NavFaceObjOverlapCallback
{
	TObjectOverlapCallbackData* pCallbackdata = static_cast<TObjectOverlapCallbackData*>(pData);
	IObject* pObj = pCallbackdata->pObj;
	if (!pObj)
		return;

	TNavMesh* pNavmesh = TNavMesh::GetInstance();
	TBoundBox ObjBound(pCallbackdata->ObjBound);
	TBoundBox FaceBound;
	pNavmesh->GetFaceBoundBox(pFaceNode->m_FaceNode, FaceBound);

	TNMFace* pFace = pNavmesh->GetFace(pFaceNode->m_FaceNode);
	TNMArea* pArea = pNavmesh->GetArea(pFaceNode->m_FaceNode);
	if (!pFace || !pArea)
		return;

	TVector vFaceCenter = FaceBound.GetCenter();
	float fObjectHeight = ObjBound.GetYLength();

	bool bIntersected = false;
	if (ObjBound.Contains2D_XZ(FaceBound, 0.0f))
	{
		bIntersected = true;
	}

	if (!bIntersected)
	{
		float sideLenSq[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
		static TArray<TVector> faceverts;
		faceverts.Reserve(3);
		faceverts.Clear();
		pNavmesh->GetUniqueFaceVerts(pFaceNode->m_FaceNode, faceverts);

		const TVector& vert1 = faceverts[0];
		const TVector& vert2 = faceverts[1];
		const TVector& vert3 = faceverts[2];
		TVector triedge1 = vert3 - vert2;
		TVector triedge2 = vert1 - vert2;
		TVector vSaveDir = triedge2 % triedge1;
		TPlane FacePlane;
		FacePlane.Set(vSaveDir.Normal(), vert1);

		TVector Corners[4];
		FacePlane.PointOnPlane(Corners[0], pCallbackdata->corner[0]);
		FacePlane.PointOnPlane(Corners[1], pCallbackdata->corner[1]);
		FacePlane.PointOnPlane(Corners[2], pCallbackdata->corner[2]);
		FacePlane.PointOnPlane(Corners[3], pCallbackdata->corner[3]);

		bool bSameSign = false;
		bool bCornerResults[4] = { true, true, true, true };
		for (unsigned int nVert = 0; nVert < 3; ++nVert)
		{
			const TVector& vert1 = faceverts[nVert];
			const TVector& vert2 = faceverts[nVert == 2 ? 0 : nVert + 1];
			TVector triedge = vert2 - vert1;
			for (unsigned int nCorner = 0; nCorner < 4; ++nCorner)
			{
				if (!bCornerResults[nCorner])
					continue;
				TVector toBoxPoint = Corners[nCorner] - vert1;
				TVector cross = toBoxPoint % triedge;
				if ((cross ^ vSaveDir) < 0.0f)
				{
					bCornerResults[nCorner] &= false;
				}
			}
			if (!bCornerResults[0] && !bCornerResults[1] && !bCornerResults[2] && !bCornerResults[3])
				break;
		}
		if (bCornerResults[0] || bCornerResults[1] || bCornerResults[2] || bCornerResults[3])
			bIntersected = true;

		if (!bIntersected)
		{
			for (unsigned int nVert = 0; nVert < 3; ++nVert)
			{
				const TVector& vert1 = faceverts[nVert];
				const TVector& vert2 = faceverts[nVert == 2 ? 0 : nVert + 1];
				for (unsigned int nPlane = 0; nPlane < 4; ++nPlane)
				{
					TVector edgeintersect;
					if (pCallbackdata->planes[nPlane].IntersectLineSegment(&edgeintersect, vert1, vert2))
					{
						TVector tointersect = edgeintersect - pCallbackdata->corner2[nPlane];
						float edgeIntersectDot = tointersect ^ pCallbackdata->AABEdge[nPlane];
						if (edgeIntersectDot >= 0.0f && edgeIntersectDot <= pCallbackdata->sideLenSq[nPlane])
						{
							bIntersected = true;
							break;
						}
					}
					else continue;
				}
				if (bIntersected)
					break;
			}
		}
	}

	if (bIntersected)
	{
		if ((pCallbackdata->ObjBound.m_vMin.y - vFaceCenter.y) > 96.0f || (vFaceCenter.y - pCallbackdata->ObjBound.m_vMax.y) > 12.0f)
		{
			bIntersected = false;
		}
	}

	if (bIntersected)
	{
		pNavmesh->BlockFace(pFaceNode->m_FaceNode, pObj->m_pNavMeshBlocker->GetBlockerID());
		pCallbackdata->pOccupier->m_BlockedFaces.Add(pFaceNode->m_FaceNode);
	}
}




















































































TNavMeshOccupier::TNavMeshOccupier() : // FUNCTION: SHH 0x1032ca40 // FUNCTION: SHH360 0x823f8128
	m_bNMUpdateOnce(false),
	m_bNMUpdateEveryTick(false),
	m_bManagedTick(false),
	m_bFloodFillBlocking(true),
	m_NM_NearestFace(),
	m_NM_NearestEdge(),
	m_NavFaceSearch(),
	m_AStarCallback_FaceBlocked(&m_NavFaceSearch),
	m_AStarCallback_AABBOverlap(&m_NavFaceSearch),
#ifdef _XBOX
	m_TickTimerUnBlock(s_nUnblockTimerOffset == 30u ? (s_nUnblockTimerOffset = 0) : ++s_nUnblockTimerOffset),
#else
	m_TickTimerUnBlock(s_nUnblockTimerOffset == 30 ? (s_nUnblockTimerOffset = 0) : ++s_nUnblockTimerOffset),
#endif
	m_TickTimerReTest(-1),
	m_bDoUnBlocking(false),
	m_bForceUpdateIfMoving(false),
	m_bUseRigidBodyVel(true),
	m_fNodeShiftEdgeBuffer(20.0f),
	m_blockerID(-1),
	m_BlockedFaces()
{
}

TNavMeshOccupier::~TNavMeshOccupier() // FUNCTION: SHH 0x1032cc20 // FUNCTION: SHH360 0x823f8258
{
	m_BlockedFaces.Reset();
}

void TNavMeshOccupier::Reset() // FUNCTION: SHH 0x1032cc80 // FUNCTION: SHH360 0x823f82d8
{
	m_NM_NearestFace = TNMFaceLocater();
	m_NM_NearestEdge = TNMEdgeLocater();
	m_BlockedFaces.Clear();
}

void TNavMeshOccupier::RegisterObject(IObject* pObj) // FUNCTION: SHH 0x1032ccc0 // FUNCTION: SHH360 0x823f6898
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	if (pNavMesh)
	{
		m_blockerID = pNavMesh->RegisterBlocker(pObj);
	}

	TAIDB_ConstantsRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetConstantsRecord();
	if (pRecord)
	{
		m_fNodeShiftEdgeBuffer = pRecord->fDynBlocking_NodeShiftBuffer;
	}
}

void TNavMeshOccupier::UnregisterBlocker() // FUNCTION: SHH 0x1032cd20 // FUNCTION: SHH360 0x823f68f0
{
	if (m_blockerID == -1)
		return;

	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	if (pNavMesh)
	{
		pNavMesh->UnregisterBlocker(GetBlockerID());
	}

	m_blockerID = -1;
}

void TNavMeshOccupier::FindNearestFace(IObject* pObj) // FUNCTION: SHH 0x1032cd70 // FUNCTION: SHH360 0x823f85e0
{
	if (!m_NM_NearestFace.IsValid())
		return;

	TObjectOverlapCallbackData callbackdata;
	callbackdata.Set(pObj, this);
	TNavMesh* pNavmesh = TNavMesh::GetInstance();
	static TArray<TVector> faceverts;
	faceverts.Clear();
	pNavmesh->GetFaceVerts(m_NM_NearestFace, faceverts);

	TVector edge1 = faceverts[0] - faceverts[1];
	TVector edge2 = faceverts[3] - faceverts[2];
	TVector facenorm = edge1 % edge2;
	facenorm.Normalize();
	edge2 = facenorm % edge1;

	TVector width = edge1.Normal();
	TVector depth = edge2.Normal();
	TBoundBox ExpandedObjBound(callbackdata.ObjBound);
	width *= 5.0f;
	depth *= 5.0f;
	TVector scale;
	scale = width + depth + facenorm;
	ExpandedObjBound.Scale(scale);

	m_AStarCallback_AABBOverlap.SetObjBound(ExpandedObjBound);
	m_NavFaceSearch.MapSetObject(pObj);
	m_NavFaceSearch.MapSetNeighborCallback(&m_AStarCallback_AABBOverlap);
	m_NavFaceSearch.MapSetCallback(NavObjectOnFaceCallback, &callbackdata);
	m_NavFaceSearch.FloodFill(m_NM_NearestFace, 0.0f);

	if (callbackdata.objOnFace.IsValid())
	{
		m_NM_NearestFace = callbackdata.objOnFace;
	}
	else
	{
		m_NM_NearestFace.Set(0xff, 0xffff);
	}
}

void TNavMeshOccupier::BlockNavMesh(IObject* pObj) // FUNCTION: SHH 0x1032d250 // FUNCTION: SHH360 0x823fa560
{
	if (!m_NM_NearestFace.IsValid())
		return;
	if (pObj->m_bDisallowBlocking)
		return;

	TNavMesh* pNavmesh = TNavMesh::GetInstance();



	GCORE_PUSH_TIMER("__Blocknavmesh");
	if (m_bFloodFillBlocking)
	{
		TObjectOverlapCallbackData callbackdata;
		callbackdata.Set(pObj, this);
		ResetBlockedFaces(pObj);
		m_AStarCallback_AABBOverlap.SetObjBound(callbackdata.ObjBound);
		m_NavFaceSearch.MapSetNeighborCallback(&m_AStarCallback_AABBOverlap);
		m_NavFaceSearch.MapSetCallback(NavFaceObjOverlapCallback, &callbackdata);
		m_NavFaceSearch.MapSetObject(pObj);
		m_NavFaceSearch.FloodFill(m_NM_NearestFace, 0.0f);
	}
	else
	{
		pNavmesh->BlockFace(m_NM_NearestFace, pObj->m_pNavMeshBlocker->GetBlockerID());
		ResetBlockedFaces(pObj);
		m_BlockedFaces.Add(m_NM_NearestFace);
	}
	ProcessBlockedNodes(pObj);




	GCORE_POP_TIMER();
}




void TNavMeshOccupier::ProcessBlockedNodes(IObject* pObj) // FUNCTION: SHH 0x1032ddc0 // FUNCTION: SHH360 0x823f91b0
{
	GCORE_PUSH_TIMER("ProcessBlockedNodes");
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TCollision coll;
#ifdef _XBOX
	TVector vMidPoint;
	TVector vEdgeDir;
#endif
	bool bFoundValid = false;
	static TArray<unsigned int> dFacePathNodes;
	TArray<TNM_PathNode>& dPathNodes = TNMPathNodeManager::GetPathNodeList();
	static TArray<TNMEdge*> dUniqueEdges;
	dUniqueEdges.Clear();
	for (TNMFaceLocater* pFaceLoc = m_BlockedFaces.Begin(); pFaceLoc != m_BlockedFaces.End(); ++pFaceLoc)
	{
		TNMFaceLocater& faceLoc = *pFaceLoc;
		if (faceLoc.IsValid())
		{
		TNMArea* pArea = pNavMesh->GetArea(faceLoc);
		if (pArea)
		{
		unsigned short pEdgeIndices[3];
		pArea->GetFaceEdges(faceLoc.m_face, 0, pEdgeIndices);
		TNMFace* pFace = pArea->GetFace(faceLoc.m_face);
		dFacePathNodes.Clear();
		TNMPathNodeManager::GetPathNodeIdx(faceLoc, dFacePathNodes);
		unsigned int flags = pFace->GetFaceFlags();
		flags &= ~2;
		flags |= 1;
		pFace->SetBlockerStatusChangeTime(TAITools::GetElapsedTime());
		pFace->SetFaceFlags(flags);
		for (unsigned int iEdge = 0; iEdge < 3; ++iEdge)
		{
			unsigned short nEdgeIdx = pEdgeIndices[iEdge];
			TNMEdge& edge = pArea->m_EdgeList.At(nEdgeIdx);
			if (dUniqueEdges.Contains(&edge))
				continue;
			dUniqueEdges.Add(&edge);
			TNM_PathNode* pNode = 0;
			for (unsigned int iNode = 0; iNode < 3; ++iNode)
			{
				TNM_PathNode& node = dPathNodes[dFacePathNodes[iNode]];
				if (node.m_data.m_area == faceLoc.m_area && node.m_data.m_edge == nEdgeIdx)
				{
					pNode = &node;
					break;
				}
			}
			pNode->m_flags &= ~1;
#ifdef _XBOX
			const TVector& v1 = pArea->m_VertList[edge.m_nV[0]];
			const TVector& v2 = pArea->m_VertList[edge.m_nV[1]];
			vMidPoint = v1 + (v2 - v1) * 0.5f;
			bool bAllowNodeBlockage = true;
			IObject* pHitObj = 0;
			int testPhysicsFlags = 0x18;
			if (TGO::TestCollision_LineTrace(coll, vMidPoint, vMidPoint + TVector(0.0f, 36.0f, 0.0f), m_fNodeShiftEdgeBuffer, testPhysicsFlags, &pHitObj, 0))
			{
				bFoundValid = false;
				vEdgeDir = (v2 - v1).Normal();
				TVector vPoint1 = v1 + vEdgeDir * m_fNodeShiftEdgeBuffer;
				TVector vPoint2 = v2 + (-vEdgeDir) * m_fNodeShiftEdgeBuffer;
				TVector vPointAux = TVector::ZERO;
				if (pObj->managerFlags & 0x4000)
				{
					static TIDString idsStateOpenLeft = TIDStringLiteral("OpenLeft");
					static TIDString idsStateOpenRight = TIDStringLiteral("OpenRight");
					IInteractiveMesh* pIMS = rtti_cast<IInteractiveMesh>(pObj);
					if (pIMS && pIMS->m_pMeshAttachment &&
						(pIMS->m_idsState == idsStateOpenLeft || pIMS->m_idsState == idsStateOpenRight))
					{
						bAllowNodeBlockage = false;
						TMatrix4 mIMSWorld = pIMS->m_pMeshAttachment->GetWorld();
						TVector vEdge1 = v1;
						TVector vEdge2 = v2;
						vEdge1.y = vEdge2.y = 0.0f;
						TVector vIMS1 = mIMSWorld.rl - mIMSWorld.rx * 500.0f;
						TVector vIMS2 = mIMSWorld.rl + mIMSWorld.rx * 500.0f;
						vIMS1.y = vIMS2.y = 0.0f;
						TLineSegment segEdge(vEdge1, vEdge2);
						TLineSegment segIMS(vIMS1, vIMS2);
						TVector vIntersectPos;
						if (segEdge.Intersect(segIMS, vIntersectPos))
						{
							vIntersectPos.y = v1.y;
							vPointAux = vIntersectPos;
						}
					}
				}
				TVector vValidPos;
				if (vPointAux.IsNonZero() && !TGO::TestCollision_LineTrace(coll, vPointAux, vPointAux + TVector(0.0f, 36.0f, 0.0f), m_fNodeShiftEdgeBuffer, testPhysicsFlags, &pHitObj, 0))
#else
			unsigned int nV1 = edge.m_nV[0];
			TVector& v1 = pArea->m_VertList.At(nV1);
			unsigned int nV2 = edge.m_nV[1];
			TVector& v2 = pArea->m_VertList.At(nV2);
			TVector vMidPoint;
			TVector vEdgeDir;
			vMidPoint = v1 + (v2 - v1) * 0.5f;
			bool bOpenDoor = false;
			IInteractiveMesh* pIMS = 0;
			if (pObj->managerFlags & 0x4000)
			{
				static TIDString idsStateOpenLeft = TIDStringLiteral("OpenLeft");
				static TIDString idsStateOpenRight = TIDStringLiteral("OpenRight");
				pIMS = rtti_cast<IInteractiveMesh>(pObj);
				if (pIMS && pIMS->m_pMeshAttachment)
				{
					if (pIMS->m_idsState == idsStateOpenLeft || pIMS->m_idsState == idsStateOpenRight)
					{
						bOpenDoor = true;
					}
				}
			}
			bool bAllowNodeBlockage = true;
			IObject* pHitObj = 0;
			unsigned int testPhysicsFlags = 0x18;
			if (bOpenDoor || TGO::TestCollision_LineTrace(coll, vMidPoint, vMidPoint + TVector(0.0f, 36.0f, 0.0f), m_fNodeShiftEdgeBuffer, testPhysicsFlags, &pHitObj, 0))
			{
				bFoundValid = false;
				vEdgeDir = (v2 - v1).Normal();
				TVector vPoint1 = v1 + vEdgeDir * m_fNodeShiftEdgeBuffer;
				TVector vPoint2 = v2 + (-vEdgeDir) * m_fNodeShiftEdgeBuffer;
				TVector vPointAux = TVector::ZERO;
				if (bOpenDoor)
				{
					bAllowNodeBlockage = false;
					TMatrix4 mIMSWorld = pIMS->m_pMeshAttachment->GetWorld();
					TVector vEdge1 = v1;
					TVector vEdge2 = v2;
					vEdge1.y = vEdge2.y = 0.0f;
					TVector vIMS1 = mIMSWorld.rl - mIMSWorld.rx * 500.0f;
					TVector vIMS2 = mIMSWorld.rl + mIMSWorld.rx * 500.0f;
					vIMS1.y = vIMS2.y = 0.0f;
					TLineSegment segEdge(vEdge1, vEdge2);
					TLineSegment segIMS(vIMS1, vIMS2);
					TVector vIntersectPos;
					if (segEdge.Intersect(segIMS, vIntersectPos))
					{
						vIntersectPos.y = v1.y;
						vPointAux = vIntersectPos;
					}
				}
				TVector vValidPos;
				if (vPointAux.IsNonZero() && !TGO::TestCollision_LineTrace(coll, vPointAux, vPointAux + TVector(0.0f, 36.0f, 0.0f), m_fNodeShiftEdgeBuffer * 0.5f, testPhysicsFlags, &pHitObj, 0))
#endif
				{
					bFoundValid = true;
					vValidPos = vPointAux;
				}
				else if (!TGO::TestCollision_LineTrace(coll, vPoint1, vPoint1 + TVector(0.0f, 36.0f, 0.0f), m_fNodeShiftEdgeBuffer, testPhysicsFlags, &pHitObj, 0))
				{
					bFoundValid = true;
					vValidPos = vPoint1;
				}
				else if (!TGO::TestCollision_LineTrace(coll, vPoint2, vPoint2 + TVector(0.0f, 36.0f, 0.0f), m_fNodeShiftEdgeBuffer, testPhysicsFlags, &pHitObj, 0))
				{
					bFoundValid = true;
					vValidPos = vPoint2;
				}
				if (bFoundValid)
				{
					pNode->m_vLocation = vValidPos;
					pNode->m_flags |= 4;
				}
				else if (bAllowNodeBlockage)
				{
					pNode->m_flags |= 1;
				}
			}
		}
		unsigned int nBlockedCount = 0;
		for (unsigned int iNode = 0; iNode < 3; ++iNode)
		{
			TNM_PathNode& node = dPathNodes[dFacePathNodes[iNode]];
			if (node.m_flags & 1)
				++nBlockedCount;
		}
		if (nBlockedCount >= 2)
		{
			flags = pFace->GetFaceFlags();
			flags |= 2;
			pFace->SetFaceFlags(flags);
		}
		}
		}
	}









#ifdef _XBOX
	GCORE_POP_TIMER();
}




void TNavMeshOccupier::ResetBlockedFaces(IObject* pObj) // FUNCTION: SHH360 0x823f8a88
{
	GCORE_PUSH_TIMER("ResetBlockedFaces");
#else



	GCORE_POP_TIMER();

}



void TNavMeshOccupier::ResetBlockedFaces(IObject* pObj) // FUNCTION: SHH 0x1032f4c0
{
	GCORE_PUSH_TIMER("ResetBlockedFaces");
#endif
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TNMArea* pArea = 0;
	static TArray<unsigned int> dNodes;
	TArray<TNM_PathNode>& dPathNodes = TNMPathNodeManager::GetPathNodeList();
	for (TNMFaceLocater* pFaceLoc = m_BlockedFaces.Begin(); pFaceLoc != m_BlockedFaces.End(); ++pFaceLoc)
	{
		TNMFaceLocater& faceLoc = *pFaceLoc;
		pArea = pNavMesh->GetArea(faceLoc);
		TNMFace* pFace = pArea->GetFace(faceLoc.m_face);
		unsigned int flags = pFace->GetFaceFlags();
		flags &= ~1;
		flags &= ~2;
		pFace->SetBlockerStatusChangeTime(TAITools::GetElapsedTime());
		pFace->SetFaceFlags(flags);
		dNodes.Clear();
		TNMPathNodeManager::GetPathNodeIdx(faceLoc, dNodes);
		unsigned short pEdgeIndices[3];
		pArea->GetFaceEdges(faceLoc.m_face, 0, pEdgeIndices);
		for (unsigned int iEdge = 0; iEdge < 3; ++iEdge)
		{
			unsigned short nEdgeIdx = pEdgeIndices[iEdge];
			TNMEdge& edge = pArea->m_EdgeList.At(nEdgeIdx);
			unsigned int nV1 = edge.m_nV[0];
			TVector& v1 = pArea->m_VertList.At(nV1);
			unsigned int nV2 = edge.m_nV[1];
			TVector& v2 = pArea->m_VertList.At(nV2);
			for (unsigned int iNode = 0; iNode < 3; ++iNode)
			{
				TNM_PathNode& node = dPathNodes[dNodes[iNode]];
				node.m_flags &= ~1;
				if ((node.m_flags & 4) > 0 && node.m_data.m_area == faceLoc.m_area && node.m_data.m_edge == nEdgeIdx)
				{
					node.m_vLocation = v1 + (v2 - v1) * 0.5f;
					node.m_flags &= ~4;
					break;
				}
			}
		}
	}
	m_BlockedFaces.Clear();
#ifdef _XBOX
	GCORE_POP_TIMER();
#else











	GCORE_POP_TIMER();
#endif
}

void TNavMeshOccupier::UnBlockNavMesh(IObject* pObj) // FUNCTION: SHH 0x1032fa90 // STUB: SHH360 0x823f8ef8
{
	if (!m_NM_NearestFace.IsValid())
		return;

	GCORE_PUSH_TIMER("__UnBlocknavmesh");
	TNavMesh* pNavMesh = TNavMesh::GetInstance();

	for (unsigned int i = 0; i < (unsigned int)m_BlockedFaces.Length(); ++i)
	{
		pNavMesh->UnBlockFace(m_BlockedFaces.At(i), pObj->m_pNavMeshBlocker->GetBlockerID());
	}

	ResetBlockedFaces(pObj);


	GCORE_POP_TIMER();
}

void TNavMeshOccupier::UpdateCurrentFace(IObject* pObj) // FUNCTION: SHH 0x1032fb70 // STUB: SHH360 0x823f79b8
{
	m_NM_NearestFace.Set(-1, -1);
	TNavMesh* pNavMesh = TNavMesh::GetInstance();

	TVector vPos;
	GetObjectPosition(pObj, vPos);
	vPos += pObj->Mtx_GetWorld().ry * 1.0f;

	float dist;

	GCORE_PUSH_TIMER("_Blocker_NearestFace3");
	pNavMesh->GetNearestFace(vPos, m_NM_NearestFace, dist, TVector::UNITY, false);
	GCORE_POP_TIMER();
}


void TNavMeshOccupier::GetObjectPosition(IObject* pObj, TVector& vPos) // FUNCTION: SHH 0x1032fc30 // FUNCTION: SHH360 0x823f74c8
{
	TBoundBox ObjBound;
	if (!(pObj->managerFlags & MANAGERFLAG_UNK100) && pObj->Phys_GetAABB(ObjBound))
	{
		vPos = ObjBound.GetCenter();
		vPos.y = pObj->Mtx_GetPosition().y;
	}
	else
	{
		vPos = pObj->Mtx_GetPosition();
	}
}





void TNavMeshOccupier::UpdateNavmesh(IObject* pObj) // FUNCTION: SHH 0x1032fcd0 // STUB: SHH360 0x823fa6f0
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	if (!pNavMesh)
		return;
	GCORE_PUSH_TIMER("__TIckInternal");
	float dist = 0.0f;
	TVector pos;
	GetObjectPosition(pObj, pos);
	bool bDoBlock = false;
	if (!m_NM_NearestFace.IsValid())
	{
		TNMFaceLocater newFace;





		GCORE_PUSH_TIMER("_Blocker_NearestFace1");
		pNavMesh->GetNearestFace(pos, newFace, dist, TVector::UNITY, false);
		GCORE_POP_TIMER();
		if (newFace.IsValid() && MAbs(dist) > 80.0)
		{
			m_NM_NearestFace = newFace;
			if (MAbs(dist) <= 80.0)
				bDoBlock = true;
		}
		else if (newFace.IsValid())
		{
			m_NM_NearestFace = newFace;
			bDoBlock = true;
		}
		else
		{
			if (TGO::GetPlayer()->GetID() != pObj->GetID())
			{
				if ((pObj->managerFlags & MANAGERFLAG_UNK100) > 0)
				{









					GCORE_POP_TIMER();
					return;
				}
				m_bNMUpdateEveryTick = false;
				m_bNMUpdateOnce = false;
			}
		}
	}
	else
	{
		TNMArea* pArea = pNavMesh->GetArea(m_NM_NearestFace);
		if (pArea)
		{
			bool bForceUpdate = false;
			if (IsMoving(pObj))
			{
				if (m_TickTimerReTest < 0)
				{
					m_TickTimerReTest = (s_nRetestTimerOffset == 4 ? (s_nRetestTimerOffset = 0) : ++s_nRetestTimerOffset);
				}
				m_TickTimerUnBlock = 30;
			}
			if (m_TickTimerReTest == 0)
			{
				bForceUpdate = true;
				m_TickTimerReTest = -1;
			}
			if (m_TickTimerReTest >= 0)
			{
				--m_TickTimerReTest;
			}
			if (pObj->managerFlags & MANAGERFLAG_UNK100)
			{
				ICharacter* pChar = static_cast<ICharacter*>(pObj);
				if (pChar->IsAIControlled() && pChar->GetAI()->GetBrain()->Get_InvalidatePath())
				{
					bForceUpdate = true;
				}
			}
			if (bForceUpdate || !pArea->PointInFace(pos, m_NM_NearestFace.GetFaceIndex(), dist))
			{
				UnBlockNavMesh(pObj);
				m_TickTimerUnBlock = 30;


				GCORE_PUSH_TIMER("_Blocker_NearestFace2");
				pNavMesh->GetNearestFace(pos, m_NM_NearestFace, dist, TVector::UNITY, false);
				GCORE_POP_TIMER();
				if (m_NM_NearestFace.IsValid() && MAbs(dist) <= 80.0)
				{
					bDoBlock = true;
				}
			}
		}
	}
	if (bDoBlock && !pObj->Ghosted())
	{
		BlockNavMesh(pObj);
	}
	--m_TickTimerUnBlock;








	GCORE_POP_TIMER();
}


void TNavMeshOccupier::Tick(IObject* pObj) // FUNCTION: SHH 0x10330210 // FUNCTION: SHH360 0x823faae0
{
	if (m_bManagedTick)
		return;
	if (!TNavMesh::GetInstance())
		return;

	ManagedTick(pObj);
}

void TNavMeshOccupier::ManagedTick(IObject* pObj) // FUNCTION: SHH 0x10330250 // FUNCTION: SHH360 0x823faaa8
{
	if (m_bNMUpdateOnce)
	{
		m_bNMUpdateOnce = false;
		UpdateNavmesh(pObj);
	}
	else if (m_bNMUpdateEveryTick || pObj->Ghosted())
	{
		UpdateNavmesh(pObj);
	}
}



float TNavMeshOccupier::GetObjectMass(IObject* pObj) // FUNCTION: SHH 0x103302b0 // STUB: SHH360 0x823f7a78
{
	ASSERT(pObj);
	if (!pObj || !pObj->m_physicsRep)
		return FLT_MAX;

	if ((pObj->managerFlags & 0x4000) > 0)
		return FLT_MAX;

	float fMass = 0.0f;
	const TArray<physics::TRigidBody*>& dBodies = pObj->m_physicsRep->GetRigidBodies();
	for (unsigned int i = 0; i < (unsigned int)dBodies.Length(); ++i)
	{
		physics::TRigidBody* pBody = dBodies.At(i);
		if (pBody && pBody->GetRigidBody())
		{
			fMass += MMax(pBody->GetMass(), pBody->GetProps().m_data.m_mass);
		}
	}

	if (fMass == 0.0f)
		return FLT_MAX;

	return fMass;
}
#ifdef _XBOX
bool TNavMeshOccupier::IsMoving(IObject* pObj) // FUNCTION: SHH360 0x823f7b80
{
	ASSERT(pObj);
#else









bool TNavMeshOccupier::IsMoving(IObject* pObj) // FUNCTION: SHH 0x10330410
{
	ASSERT(pObj);
#endif
	if (!m_bUseRigidBodyVel)
	{
		return pObj->GetVelocity().LengthSquared() > 0.1f;
	}
	if (!pObj || !pObj->m_physicsRep)
		return false;

	const TArray<physics::TRigidBody*>& dBodies = pObj->m_physicsRep->GetRigidBodies();
	for (unsigned int i = 0; i < (unsigned int)dBodies.Length(); ++i)
	{
		physics::TRigidBody* pBody = dBodies.At(i);
		if (pBody)
		{
			if (pBody->GetLinearVelocity().LengthSquared() > 0.1f || pBody->GetAngularVelocity().LengthSquared() > 0.1f)
				return true;
		}
	}
	return false;
}














// FUNCTION: SHH 0x10331420 ?ValidateStartNode@TAIAStarGetNeighborCallback@@UAE_NPAUTAIAStarNodeBase@@@Z // FUNCTION: SHH360 0x823f6760
// FUNCTION: SHH 0x10331440 ?GetHeuristicDistance@TFaceNode_FloodFill_FaceAABBToObjectAABB_Overlap@@UAEMPAUTAIAStarNodeBase@@@Z // FUNCTION: SHH360 0x823f7080
// FUNCTION: SHH 0x10331460 ?IsSearchFinished@TFaceNode_FloodFill_FaceAABBToObjectAABB_Overlap@@UAE_NPAUTAIAStarNodeBase@@@Z // FUNCTION: SHH360 0x823f7090
// FUNCTION: SHH 0x10331480 ?GetHeuristicDistance@TFaceNode_FloodFill_FaceBlockedByObject@@UAEMPAUTAIAStarNodeBase@@@Z // FUNCTION: SHH360 0x823f67a8
// FUNCTION: SHH 0x103314a0 ?IsSearchFinished@TFaceNode_FloodFill_FaceBlockedByObject@@UAE_NPAUTAIAStarNodeBase@@@Z // FUNCTION: SHH360 0x823f67b8

struct TNMEdge;

// FUNCTION: SHH 0x10332930 ??0?$TArray@UTNMFaceLocater@@@@QAE@XZ // FUNCTION: SHH360 0x823f6940
// FUNCTION: SHH 0x103329b0 ??1?$TArray@UTNMFaceLocater@@@@UAE@XZ
// FUNCTION: SHH 0x10332ac0 ?Clear@?$TArray@UTNMFaceLocater@@@@QAEXXZ // FUNCTION: SHH360 0x823f7cd8
// FUNCTION: SHH 0x10332b60 ?Reset@?$TArray@UTNMFaceLocater@@@@QAEXXZ // FUNCTION: SHH360 0x823f7d20
// FUNCTION: SHH 0x10332c30 ?OnHeapSwitch@?$TArray@UTNMFaceLocater@@@@UAEXXZ
// FUNCTION: SHH 0x10332c70 ?OnHeapReset@?$TArray@UTNMFaceLocater@@@@UAEXXZ
// FUNCTION: SHH 0x10332d50 ?Add@?$TArray@UTNMFaceLocater@@@@QAEHABUTNMFaceLocater@@@Z // FUNCTION: SHH360 0x823f9d68
// FUNCTION: SHH 0x10332ea0 ??1?$TArray@PAUTNMEdge@@@@UAE@XZ // FUNCTION: SHH360 0x823f7d88
// FUNCTION: SHH 0x10332f90 ?Clear@?$TArray@PAUTNMEdge@@@@QAEXXZ // FUNCTION: SHH360 0x823f7e00
// FUNCTION: SHH 0x10333010 ?OnHeapSwitch@?$TArray@PAUTNMEdge@@@@UAEXXZ // FUNCTION: SHH360 0x823f69f0
// FUNCTION: SHH 0x10333050 ?OnHeapReset@?$TArray@PAUTNMEdge@@@@UAEXXZ // FUNCTION: SHH360 0x823f7e48
// FUNCTION: SHH 0x10333110 ?Add@?$TArray@PAUTNMEdge@@@@QAEHABQAUTNMEdge@@@Z // FUNCTION: SHH360 0x823f9028
// FUNCTION: SHH 0x10333270 ?Contains@?$TArray@PAUTNMEdge@@@@QBE_NABQAUTNMEdge@@@Z // FUNCTION: SHH360 0x823f6a10
// FUNCTION: SHH 0x10333340 ??_E?$TArray@UTNMFaceLocater@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10333380 ??_E?$TArray@PAUTNMEdge@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823f7eb0
// FUNCTION: SHH 0x103333c0 ?At@?$TArray@UTNMFaceLocater@@@@QAEAAUTNMFaceLocater@@H@Z // FUNCTION: SHH360 0x823f6a78
// FUNCTION: SHH 0x103334b0 ?Expand@?$TArray@UTNMFaceLocater@@@@AAEXH@Z // FUNCTION: SHH360 0x823f9108
// FUNCTION: SHH 0x10333550 ?MoveToNewBuffer@?$TArray@UTNMFaceLocater@@@@AAEXXZ // FUNCTION: SHH360 0x823f8350
// FUNCTION: SHH 0x10333620 ?Expand@?$TArray@PAUTNMEdge@@@@AAEXH@Z // FUNCTION: SHH360 0x823f83f0
// FUNCTION: SHH 0x103336c0 ?MoveToNewBuffer@?$TArray@PAUTNMEdge@@@@AAEXXZ // FUNCTION: SHH360 0x823f7f00
// FUNCTION: SHH 0x10333770 ?SetAllocLength@?$TArray@UTNMFaceLocater@@@@QAEXH@Z // FUNCTION: SHH360 0x823f8498
// FUNCTION: SHH 0x10333990 ?Allocate@?$TArray@UTNMFaceLocater@@@@CAPAUTNMFaceLocater@@H@Z // FUNCTION: SHH360 0x823f6cb8
// FUNCTION: SHH 0x103339e0 ?SetAllocLength@?$TArray@PAUTNMEdge@@@@QAEXH@Z // FUNCTION: SHH360 0x823f7fd0
// FUNCTION: SHH 0x10333b90 ?Allocate@?$TArray@PAUTNMEdge@@@@CAPAPAUTNMEdge@@H@Z // FUNCTION: SHH360 0x823f6ce8
// FUNCTION: SHH 0x10333be0 ?Erase@?$TArray@UTNMFaceLocater@@@@QAEXPAUTNMFaceLocater@@0@Z // FUNCTION: SHH360 0x823f76a8
// FUNCTION: SHH 0x10333ce0 ?Erase@?$TArray@PAUTNMEdge@@@@QAEXPAPAUTNMEdge@@0@Z // FUNCTION: SHH360 0x823f7798

template TArray<TNMFaceLocater>::TArray();
template TArray<TNMFaceLocater>::~TArray();
template void TArray<TNMFaceLocater>::Clear();
template void TArray<TNMFaceLocater>::Reset();
template void TArray<TNMFaceLocater>::OnHeapSwitch();
template void TArray<TNMFaceLocater>::OnHeapReset();
template int TArray<TNMFaceLocater>::Add(TNMFaceLocater const&);
template TArray<TNMEdge*>::~TArray();
template void TArray<TNMEdge*>::Clear();
template void TArray<TNMEdge*>::OnHeapSwitch();
template void TArray<TNMEdge*>::OnHeapReset();
template int TArray<TNMEdge*>::Add(TNMEdge* const&);
template bool TArray<TNMEdge*>::Contains(TNMEdge* const&)const ;
template TNMFaceLocater& TArray<TNMFaceLocater>::At(int);
template void TArray<TNMFaceLocater>::Expand(int);
template void TArray<TNMFaceLocater>::MoveToNewBuffer();
template void TArray<TNMEdge*>::Expand(int);
template void TArray<TNMEdge*>::MoveToNewBuffer();
template void TArray<TNMFaceLocater>::SetAllocLength(int);
template TNMFaceLocater* TArray<TNMFaceLocater>::Allocate(int);
template void TArray<TNMEdge*>::SetAllocLength(int);
template TNMEdge** TArray<TNMEdge*>::Allocate(int);
template void TArray<TNMFaceLocater>::Erase(TNMFaceLocater*, TNMFaceLocater*);
template void TArray<TNMEdge*>::Erase(TNMEdge**, TNMEdge**);

// FUNCTION: SHH 0x103332d0 ??$rtti_cast@UIInteractiveMesh@@@@YAPAUIInteractiveMesh@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823f75f0
template IInteractiveMesh* rtti_cast<IInteractiveMesh>(TRTTI*);

// FUNCTION: SHH360 0x823f6460 ?Set@TNMFaceLocater@@QAAXEG@Z
// FUNCTION: SHH360 0x823f6470 ?GetFaceIndex@TNMFaceLocater@@QBAGXZ
// FUNCTION: SHH360 0x823f6478 ??0TNMEdgeLocater@@QAA@XZ
// FUNCTION: SHH360 0x823f65c0 ??0TPlane@@QAA@XZ
// FUNCTION: SHH360 0x823f65c8 ?GetYLength@TBoundBox@@QBAMXZ
// FUNCTION: SHH360 0x823f6748 ??0TAIAStarGetNeighborCallback@@QAA@PAX@Z
// FUNCTION: SHH360 0x823f6768 ?SetObjBound@TFaceNode_FloodFill_FaceAABBToObjectAABB_Overlap@@QAAXAAUTBoundBox@@@Z
// FUNCTION: SHH360 0x823f6790 ??0TFaceNode_FloodFill_FaceBlockedByObject@@QAA@PAX@Z
// FUNCTION: SHH360 0x823f67c0 ?GetBlockerID@TNavMeshOccupier@@QAAIXZ
// FUNCTION: SHH360 0x823f67c8 ?GetFaceFlags@TNMFace@@QAAIXZ
// FUNCTION: SHH360 0x823f67d0 ?SetFaceFlags@TNMFace@@QAAXI@Z
// FUNCTION: SHH360 0x823f67d8 ?SetBlockerStatusChangeTime@TNMFace@@QAAXM@Z
// FUNCTION: SHH360 0x823f67e0 ?GetPathNodeList@TNMPathNodeManager@@SAAAU?$TArray@UTNM_PathNode@@@@XZ
// FUNCTION: SHH360 0x823f67f0 ?RegisterBlocker@TNavMesh@@QAAIPAUIObject@@@Z
// FUNCTION: SHH360 0x823f67f8 ?UnregisterBlocker@TNavMesh@@QAAXI@Z
// FUNCTION: SHH360 0x823f6800 ?GetProps@TRigidBody@physics@@QBAABUTRigidBodyProps@2@XZ
// FUNCTION: SHH360 0x823f6810 ?Get_InvalidatePath@TAIBrain@@QBA_NXZ
// FUNCTION: SHH360 0x823f6818 ?GetRTTIName@IInteractiveMesh@@SAPBDXZ
// FUNCTION: SHH360 0x823f6998 ??0?$TArray@PAUTNMEdge@@@@QAA@XZ
// FUNCTION: SHH360 0x823f6a58 ?IsPtrType@?$type_utils@UTNMFaceLocater@@@@SA_NXZ
// FUNCTION: SHH360 0x823f6a60 ?IsInGlobalHeap@?$type_utils@UTNMFaceLocater@@@@SA_NABUTNMFaceLocater@@@Z
// FUNCTION: SHH360 0x823f6a68 ?IsPtrType@?$type_utils@PAUTNMEdge@@@@SA_NXZ
// FUNCTION: SHH360 0x823f6a70 ?IsInGlobalHeap@?$type_utils@PAUTNMEdge@@@@SA_NPBUTNMEdge@@@Z
// FUNCTION: SHH360 0x823f6b90 ?At@?$TArray@UTNMFace@@@@QAAAAUTNMFace@@H@Z
// FUNCTION: SHH360 0x823f6c20 ?At@?$TArray@UTNM_PathNode@@@@QAAAAUTNM_PathNode@@H@Z
// FUNCTION: SHH360 0x823f6cb0 ?Begin@?$TArray@PAUTNMEdge@@@@QAAPAPAUTNMEdge@@XZ
// FUNCTION: SHH360 0x823f6ce0 ?Length@?$TArray@PAUTNMEdge@@@@QBAHXZ
// FUNCTION: SHH360 0x823f6d10 ??$DestroyOpt@PAPAUTNMEdge@@@detail@opt@@YAXPAPAUTNMEdge@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x823f6d18 ??$UninitializedCopyOpt@PAPAUTNMEdge@@PAPAU1@@detail@opt@@YAXPAPAUTNMEdge@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x823f6d40 ??$placement_new@UTNMFaceLocater@@U1@@@YAPAUTNMFaceLocater@@PAXABU0@@Z
// FUNCTION: SHH360 0x823f6d68 ??$MoveOpt@PAUTNMEdge@@@detail@opt@@YAXPAPAUTNMEdge@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x823f6d88 ??0TPlane@@QAA@ABUTVector@@0@Z
// FUNCTION: SHH360 0x823f6de8 ?DistanceToPlane@TPlane@@QBAMABUTVector@@@Z
// FUNCTION: SHH360 0x823f7040 ??0TFaceNode_FloodFill_FaceAABBToObjectAABB_Overlap@@QAA@PAX@Z
// FUNCTION: SHH360 0x823f7098 ?GetRTTI@IInteractiveMesh@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823f75e8 ??A?$TArray@UTNM_PathNode@@@@QAAAAUTNM_PathNode@@H@Z
// FUNCTION: SHH360 0x823f7660 ?End@?$TArray@PAUTNMEdge@@@@QAAPAPAUTNMEdge@@XZ
// FUNCTION: SHH360 0x823f7678 ??$Destroy@PAPAUTNMEdge@@@opt@@YAXPAPAUTNMEdge@@0@Z
// FUNCTION: SHH360 0x823f7680 ??$UninitializedCopy@PAPAUTNMEdge@@PAPAU1@@opt@@YAXPAPAUTNMEdge@@00@Z
// FUNCTION: SHH360 0x823f7760 ??$UninitializedCopyOpt@PAUTNMFaceLocater@@PAU1@@detail@opt@@YAXPAUTNMFaceLocater@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823f7840 ??$Move@PAPAUTNMEdge@@PAPAU1@@opt@@YAXPAPAUTNMEdge@@00@Z
// FUNCTION: SHH360 0x823f7860 ??$MoveOpt@PAUTNMFaceLocater@@PAU1@@detail@opt@@YAXPAUTNMFaceLocater@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823f7998 ?GetFace@TNMArea@@QAAPAUTNMFace@@G@Z
// FUNCTION: SHH360 0x823f7f90 ??$UninitializedCopy@PAUTNMFaceLocater@@PAU1@@opt@@YAXPAUTNMFaceLocater@@00@Z
// FUNCTION: SHH360 0x823f80e8 ??$Move@PAUTNMFaceLocater@@PAU1@@opt@@YAXPAUTNMFaceLocater@@00@Z

// FUNCTION: SHH360 0x832de5d0 static ??__FidsStateOpenRight@?BJ@??ProcessBlockedNodes@TNavMeshOccupier@@QAAXPAUIObject@@@Z@YAXXZ
// FUNCTION: SHH360 0x832de5e0 static ??__FidsStateOpenLeft@?BJ@??ProcessBlockedNodes@TNavMeshOccupier@@QAAXPAUIObject@@@Z@YAXXZ
// FUNCTION: SHH360 0x832de5f0 static ??__Ffaceverts@?M@??NavFaceObjOverlapCallback@@YAXPAUTAIAStarNodeNavMeshFace@@PAX@Z@YAXXZ
// FUNCTION: SHH360 0x832de600 static ??__Ffaceverts@?3??FindNearestFace@TNavMeshOccupier@@QAAXPAUIObject@@@Z@YAXXZ
// FUNCTION: SHH360 0x832de610 static ??__FdUniqueEdges@?1??ProcessBlockedNodes@TNavMeshOccupier@@QAAXPAUIObject@@@Z@YAXXZ
// FUNCTION: SHH360 0x832de620 static ??__FdFacePathNodes@?1??ProcessBlockedNodes@TNavMeshOccupier@@QAAXPAUIObject@@@Z@YAXXZ
// FUNCTION: SHH360 0x832de630 static ??__FdNodes@?1??ResetBlockedFaces@TNavMeshOccupier@@QAAXPAUIObject@@@Z@YAXXZ

#ifdef _XBOX
// FUNCTION: SHH360 0x823f75d0 ??A?$TArray@UTNMFaceLocater@@@@QAAAAUTNMFaceLocater@@H@Z
template TNMFaceLocater& TArray<TNMFaceLocater>::operator[](int);
// FUNCTION: SHH360 0x823f75d8 ??A?$TArray@UTNMEdge@@@@QAAAAUTNMEdge@@H@Z
template TNMEdge& TArray<TNMEdge>::operator[](int);
// FUNCTION: SHH360 0x823f75e0 ??A?$TArray@UTNMFace@@@@QAAAAUTNMFace@@H@Z
template TNMFace& TArray<TNMFace>::operator[](int);
#endif
