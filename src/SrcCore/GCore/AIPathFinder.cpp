#include "AIPathFinder.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "AIAStarBase.hpp"
#include "AIAStarNavMesh.h"
#include "AIAStarNavMeshFace.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AIPathKnowledgeMgr.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_face.h"
#include "AIDebug.h"
#include "AIAttributes.h"
#include "AIFaceValidators.h"
#include "GCoreTimers.h"
#include "GObjects/GO.h"
#include "GObjects/ICharacter.h"





















void TAIPath::Output() // FUNCTION: SHH 0x106a8010 // FUNCTION: SHH360 0x82649060
{
	Log(ToString().GetBufPtr());
}

TString TAIPath::ToString() const // FUNCTION: SHH 0x106a80b0 // FUNCTION: SHH360 0x82648b78
{
	TString str("Path: ");
	for (int i = 0; i < dPathNodes.Length(); i++)
	{
		const TAIPathNode& node = dPathNodes.At(i);
		str.Append(TString("%d\\%d, ", node.pPathNode->m_data.m_area, node.pPathNode->m_data.m_edge));
	}

	return str;
}













TAIPathFinder::TAIPathFinder() // FUNCTION: SHH 0x106a81a0 // FUNCTION: SHH360 0x82649b30
{
	// Every A* component is a member; their constructors do the work.
}

TAIPathFinder::~TAIPathFinder() // FUNCTION: SHH 0x106a82e0 // FUNCTION: SHH360 0x826490f8
{
}









void TAIPathFinder::Initialize() // FUNCTION: SHH 0x106a83c0 // FUNCTION: SHH360 0x82648c68
{
	m_AStarGoal.Initialize(&m_AStarMap);
	m_AStarStorage.ResetAStarStorage();
	m_AStarStorageStraightPath.ResetAStarStorage();
	m_AStarMap.UpdatePathData(true);
	m_AStarMapStraightPath.UpdatePathData(true);
	m_AStarStorage.SetMap(&m_AStarMap);
	m_AStarMap.SetGoal(&m_AStarGoal);
	m_AStarMap.SetAStar(&m_AStar);
}









void TAIPathFinder::Reset() // FUNCTION: SHH 0x106a8440 // FUNCTION: SHH360 0x82648d00
{
	m_AStarStorage.ResetAStarStorage();
	m_AStarStorageStraightPath.ResetAStarStorage();
	m_AStarStraightPath.Reset();
	m_AStarMap.Reset();
	m_AStarMapStraightPath.Reset();
}










bool TAIPathFinder::GetClosestNodes(TAI* pAI, const TVector& vStart, const TVector& vEnd, int& nStartID, int& nEndID) // FUNCTION: SHH 0x106a8490 // FUNCTION: SHH360 0x82648788
{
	if (!TNavMesh::GetInstance())
		return false;





	// These defaults and the face lookups are dead: the retail body asserts and returns the unset IDs.
	bool bStartFound = true;
	bool bEndFound = true;
	int nStartNodeID = -1;
	int nEndNodeID = -1;


	TAIDebugMgr::IncrementClosestNodesCounter(pAI);

	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TNMFaceLocater closestToTarget, closestToMe;
	float fDist;
	pNavMesh->GetNearestFace(vEnd, closestToTarget, fDist, pAI->GetOrientationPlane().n, false);
	closestToMe = pAI->GetBrain()->Get_NavMeshFace();
	if (!closestToTarget.IsValid() || !closestToMe.IsValid())
		return false;
	ASSERT(0);

	nStartID = nStartNodeID;
	nEndID = nEndNodeID;

	return true;
}









bool TAIPathFinder::GetClosestFace(TAI* pAI, const TVector& vPos, TNMFaceLocater& faceLocator, bool bStrict) // FUNCTION: SHH 0x106a8640 // FUNCTION: SHH360 0x826488a0
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	if (!pNavMesh)
	{
		return false;
	}

	float fDist;
	pNavMesh->GetNearestFace(vPos, faceLocator, fDist, pAI->GetOrientationPlane().n, bStrict);



	if (!faceLocator.IsValid())
	{
		return false;
	}

	TNMFace* pFace = pNavMesh->GetFace(faceLocator);
	if (!pFace)
	{
		return false;
	}




	float fVerticalDisregard = pAI->GetAttributes()->Get_VerticalDisregardDistance();

	TVector vVertical = (pFace->GetCenter() - vPos) * pAI->GetOrientationPlane().n;

	if (vVertical.LengthSquared() > fVerticalDisregard * fVerticalDisregard)
		return false;

	return true;
}











bool TAIPathFinder::GetClosestNodeOnFace(TAI* pAI, const TVector& vFrom, const TVector& vClosestTo, const TNMFaceLocater& face, int& nID) // FUNCTION: SHH 0x106a8820 // FUNCTION: SHH360 0x82649c88
{
	if (!face.IsValid())
	{
		return false;
	}

	float fBestDistSq = FLT_MAX;
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	nID = -1;

	TNMFaceLocater faceLoc = face;
	TNMFace* pFace = pNavMesh->GetFace(faceLoc);

	if (!TAIFaceValidator_NotDisabled::Validate(pAI, face, true))
	{
		return false;
	}

	static TArray<unsigned int> dPathNodeIndices;
	dPathNodeIndices.Clear();
	TArray<TNM_PathNode>& dPathNodes = TNMPathNodeManager::GetPathNodeList();
	TNMPathNodeManager::GetPathNodeIdx(face, dPathNodeIndices);

	for (unsigned int iNode = 0; iNode < (unsigned int)dPathNodeIndices.Length(); iNode++)
	{
		TNM_PathNode& pathNode = dPathNodes[dPathNodeIndices[iNode]];
		TNMEdge* pEdge = pNavMesh->GetEdge(pathNode.m_data);









		ASSERT(pEdge);
		if ((pathNode.m_flags & 1) > 0 || (pathNode.m_flags & 2) > 0)
		{
			continue;
		}

		float fDistSq = (pathNode.m_vLocation - vClosestTo).LengthSquared();
		if (fDistSq < fBestDistSq)
		{
			if (pFace->GetFaceFlags() & 1)
			{
				TVector vTestFrom = vFrom;
				vTestFrom += pAI->GetOrientationPlane().n * 6.0;
				TVector vTestTo = pathNode.m_vLocation;
				vTestTo += pAI->GetOrientationPlane().n * 6.0;
				TCollision coll;
				IObject* pHitObject = 0;
				if (TGO::TestCollision_LineTrace(coll, vTestFrom, vTestTo, 6.0f, 0x18, &pHitObject, 0) && pHitObject != pAI->m_pCharacter)
				{
					unsigned int iBlocker = 0;
					bool bHitBlocker = false;
					while (IObject* pBlocker = pNavMesh->GetBlocker(faceLoc, static_cast<unsigned char>(iBlocker++)))
					{
						if (pBlocker == pHitObject)
						{
							bHitBlocker = true;
							break;
						}
					}
					if (bHitBlocker)
					{
						continue;
					}
				}
			}
			fBestDistSq = fDistSq;
			nID = dPathNodeIndices[iNode];
		}
	}

	return nID != -1;
}

























bool TAIPathFinder::HasPath(TAI* pAI, const TVector& vDestPos, EAIPathType ePathTypeOverride) // FUNCTION: SHH 0x106a9040 // FUNCTION: SHH360 0x8264b080
{
	TNMFaceLocater endFace;
	GetClosestFace(pAI, vDestPos, endFace, true);
	return HasPath(pAI, vDestPos, endFace, ePathTypeOverride);
}











bool TAIPathFinder::HasPath(TAI* pAI, const TVector& vDestPos, const TNMFaceLocater& destPoly, EAIPathType ePathTypeOverride) // FUNCTION: SHH 0x106a9090 // FUNCTION: SHH360 0x8264abc0
{


	if (ePathTypeOverride == PATHTYPE_INVALID)
		ePathTypeOverride = pAI->GetBrain()->Get_PathType();
	int nStartNodeID = -1;
	int nEndNodeID = -1;






	if (!GetClosestNodeOnFace(pAI, pAI->GetPosition(), vDestPos, pAI->GetBrain()->Get_NavMeshFace(), nStartNodeID))
		return false;

	if (!GetClosestNodeOnFace(pAI, vDestPos, pAI->GetPosition(), destPoly, nEndNodeID))
		return false;

	EAIPathResult ePathResult = pAI->GetPathKnowledgeMgr()->GetPathKnowledge(nStartNodeID, nEndNodeID, ePathTypeOverride);
	if (ePathResult != PATHRESULT_INVALID)

		return ePathResult == PATHRESULT_PathFound;




	TAIPath& knownPath = pAI->GetPathKnowledgeMgr()->GetCachedPath();
	return FindPath(pAI, destPoly, nStartNodeID, nEndNodeID, knownPath, ePathTypeOverride);
}









bool TAIPathFinder::HasSafePath(TAI* pAI, const TVector& vDestPos) // FUNCTION: SHH 0x106a91a0 // FUNCTION: SHH360 0x8264b0d8
{
	TNMFaceLocater endFace;
	GetClosestFace(pAI, vDestPos, endFace, true);
	return HasSafePath(pAI, vDestPos, endFace);
}










bool TAIPathFinder::HasSafePath(TAI* pAI, const TVector& vDestPos, const TNMFaceLocater& destPoly) // FUNCTION: SHH 0x106a91f0 // FUNCTION: SHH360 0x8264acd8
{
	if (!TNavMesh::GetInstance())
		return false;





	int nStartNodeID = -1;
	int nEndNodeID = -1;

	if (!GetClosestNodeOnFace(pAI, pAI->GetPosition(), vDestPos, pAI->GetBrain()->Get_NavMeshFace(), nStartNodeID))
		return false;

	if (!GetClosestNodeOnFace(pAI, vDestPos, pAI->GetPosition(), destPoly, nEndNodeID))
		return false;



	EAIPathResult ePathResult = pAI->GetPathKnowledgeMgr()->GetPathKnowledge(nStartNodeID, nEndNodeID, PATHTYPE_DenyUnsafe);
	if (ePathResult != PATHRESULT_INVALID)
	{
		return ePathResult == PATHRESULT_PathFound;
	}
	else
	{



		ePathResult = pAI->GetPathKnowledgeMgr()->GetPathKnowledge(nStartNodeID, nEndNodeID, PATHTYPE_PenalizeUnsafe);
		if (ePathResult == PATHRESULT_PathNotFound)
		{
			return false;
		}
	}



	TAIPath tempPath;
	bool bFound = FindPath(pAI, destPoly, nStartNodeID, nEndNodeID, tempPath, PATHTYPE_DenyUnsafe);




	if (bFound)
	{
		pAI->GetPathKnowledgeMgr()->RegisterPathKnowledge(nStartNodeID, nEndNodeID, PATHTYPE_DenyUnsafe, PATHRESULT_PathFound);
		pAI->GetPathKnowledgeMgr()->RegisterPathKnowledge(nStartNodeID, nEndNodeID, PATHTYPE_PenalizeUnsafe, PATHRESULT_PathFound);
		pAI->GetPathKnowledgeMgr()->RegisterPathKnowledge(nStartNodeID, nEndNodeID, PATHTYPE_Standard, PATHRESULT_PathFound);
		pAI->GetPathKnowledgeMgr()->GetCachedPath() = tempPath;
	}
	else
	{
		pAI->GetPathKnowledgeMgr()->RegisterPathKnowledge(nStartNodeID, nEndNodeID, PATHTYPE_DenyUnsafe, PATHRESULT_PathNotFound);
	}

	return bFound;
}









bool TAIPathFinder::FindPath(TAI* pAI, const TVector& vDest, TAIPath& path, EAIPathType ePathTypeOverride) // FUNCTION: SHH 0x106a94e0 // FUNCTION: SHH360 0x8264b128
{
	TNMFaceLocater endFace;
	GetClosestFace(pAI, vDest, endFace, true);
	return FindPath(pAI, vDest, endFace, path, ePathTypeOverride);
}









bool TAIPathFinder::FindPath(TAI* pAI, const TVector& vStart, const TVector& vDest, TAIPath& path, EAIPathType ePathTypeOverride) // FUNCTION: SHH 0x106a9530 // FUNCTION: SHH360 0x8264aea0
{
	if (!TNavMesh::GetInstance())
		return false;


	TNMFaceLocater startFace;
	GetClosestFace(pAI, vStart, startFace, false);

	TNMFaceLocater endFace;
	GetClosestFace(pAI, vDest, endFace, true);

	int nStartNodeID;
	int nEndNodeID;


	if (!GetClosestNodeOnFace(pAI, vStart, vDest, startFace, nStartNodeID))
		return false;

	if (!GetClosestNodeOnFace(pAI, vDest, vStart, endFace, nEndNodeID))
		return false;

	return FindPath(pAI, endFace, nStartNodeID, nEndNodeID, path, ePathTypeOverride);
}












bool TAIPathFinder::FindPath(TAI* pAI, const TVector& vDest, const TNMFaceLocater& destFace, TAIPath& path, EAIPathType ePathTypeOverride) // FUNCTION: SHH 0x106a9600 // FUNCTION: SHH360 0x8264afa8
{





	int nStartNodeID = -1;
	int nEndNodeID = -1;
	if (!GetClosestNodeOnFace(pAI, pAI->GetPosition(), vDest, pAI->GetBrain()->Get_NavMeshFace(), nStartNodeID))
		return false;
	if (!GetClosestNodeOnFace(pAI, vDest, pAI->GetPosition(), destFace, nEndNodeID))
		return false;

	return FindPath(pAI, destFace, nStartNodeID, nEndNodeID, path, ePathTypeOverride);
}










bool TAIPathFinder::FindPath(TAI* pAI, const TNMFaceLocater& endFace, int nStartID, int nEndID, TAIPath& path, EAIPathType ePathTypeOverride) // FUNCTION: SHH 0x106a96b0 // FUNCTION: SHH360 0x8264aa28
{
	if (!TNavMesh::GetInstance())
		return false;



	int nStartNodeID = -1;
	int nEndNodeID = -1;

	nStartNodeID = nStartID;
	nEndNodeID = nEndID;



	EAIPathType ePathType = ePathTypeOverride;
	if (ePathType == PATHTYPE_INVALID)
	{
		ePathType = pAI->GetBrain()->Get_PathType();
	}




	EAIPathResult ePathResult = pAI->GetPathKnowledgeMgr()->GetPathKnowledge(nStartNodeID, nEndNodeID, ePathType);
	if (ePathResult == PATHRESULT_PathFound)
	{
		int nCachedStartID = -1;
		int nCachedEndID = -1;
		pAI->GetPathKnowledgeMgr()->GetCachedPathInfo(nCachedStartID, nCachedEndID);
		if (nCachedStartID == nStartNodeID && nCachedEndID == nEndNodeID)
		{
			path = pAI->GetPathKnowledgeMgr()->GetCachedPath();
			return true;
		}
	}
	else if (ePathResult == PATHRESULT_PathNotFound)
	{
		return false;
	}


	TAIAStarNodeNavMesh* pAStarHead = 0;
	if (TAIFaceValidator_ValidForPathing::Validate(pAI, endFace, false))
	{



		TAIDebugMgr::IncrementPathCounter(pAI);

		PrepareForAStar(endFace, nStartNodeID, nEndNodeID, ePathType);

		GCORE_PUSH_TIMER("AI_Pathfinder");
		m_AStar.RunAStar(pAI);
		GCORE_POP_TIMER();

		pAStarHead = m_AStar.GetAStarNodeCur();
	}








	if (!pAStarHead)
	{
		pAI->GetPathKnowledgeMgr()->RegisterPathKnowledge(nStartNodeID, nEndNodeID, ePathType, PATHRESULT_PathNotFound);
	}
	else
	{
		pAI->GetPathKnowledgeMgr()->RegisterPathKnowledge(nStartNodeID, nEndNodeID, ePathType, PATHRESULT_PathFound);
	}


	if (!pAStarHead)
	{
		return false;
	}




	if (BuildPath(pAStarHead, path))
	{
		pAI->GetPathKnowledgeMgr()->SetCachedPath(path, nStartNodeID, nEndNodeID);
		return true;
	}

	return false;
}




bool TAIPathFinder::StraightPathExists(TAI* pAI, const TVector& vEndPos, const TVector* pvStartPos, const TNMFaceLocater* pEndPoly) // FUNCTION: SHH 0x106a9950 // FUNCTION: SHH360 0x8264a028
{

	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	ASSERTMSG(pNavMesh, TString("This level is missing a nav mesh but something is trying to use it."));
	if (!pNavMesh)
		return false;

	TNMFaceLocater faceStart;
	TNMFaceLocater faceEnd;
#ifndef _XBOX
	float fDistStart = 0.0f;
	float fDist = 0.0f;
#else
	float fDist;
#endif
	TVector vStartPos = pvStartPos ? *pvStartPos : pAI->GetPosition();
#ifdef _XBOX
	pNavMesh->GetNearestFace(vStartPos, faceStart, fDist, pAI->GetOrientationPlane().n, true);
#else
	pNavMesh->GetNearestFace(vStartPos, faceStart, fDistStart, pAI->GetOrientationPlane().n, true);
#endif
	if (pEndPoly)
	{
		faceEnd = *pEndPoly;
	}
	else
	{
		pNavMesh->GetNearestFace(vEndPos, faceEnd, fDist, pAI->GetOrientationPlane().n, true);
	}
#ifndef _XBOX
	if (fDist > pAI->GetAttributes()->Get_VerticalDisregardDistance())
		return false;
#endif

	if (!faceStart.IsValid() || !faceEnd.IsValid())
	{
		return false;
	}
	unsigned int nStartID = m_AStarMapStraightPath.FaceLocaterToNodeID(faceStart);
	unsigned int nEndID = m_AStarMapStraightPath.FaceLocaterToNodeID(faceEnd);

	EAIPathResult ePathResult = pAI->GetPathKnowledgeMgr()->GetPathKnowledge(nStartID, nEndID, PATHTYPE_Straight);
	if (ePathResult == PATHRESULT_PathFound)
	{
		return true;
	}
	else if (ePathResult == PATHRESULT_PathNotFound)
	{
		return false;
	}

	PrepareForAStarStraightPath(vStartPos, vEndPos, nStartID, nEndID);

























#ifdef _XBOX
	GCORE_PUSH_TIMER("AI_StraightPathfinder");
	m_AStarStraightPath.RunAStar(pAI);
	GCORE_POP_TIMER();
#else






	GCORE_PUSH_TIMER("AI_StraightPathfinder");
	m_AStarStraightPath.RunAStar(pAI);
	GCORE_POP_TIMER();
#endif
	TAIAStarNodeNavMeshFace* pAStarNode = m_AStarStraightPath.GetAStarNodeCur();
	if (!pAStarNode)
	{
		pAI->GetPathKnowledgeMgr()->RegisterPathKnowledge(nStartID, nEndID, PATHTYPE_Straight, PATHRESULT_PathNotFound);
	}
	else
	{
		pAI->GetPathKnowledgeMgr()->RegisterPathKnowledge(nStartID, nEndID, PATHTYPE_Straight, PATHRESULT_PathFound);
	}

	return (pAStarNode != 0);
}










bool TAIPathFinder::BuildPath(TAIAStarNodeNavMesh* pStartNode, TAIPath& path) // FUNCTION: SHH 0x106a9e60 // FUNCTION: SHH360 0x8264a7f0
{



	path.dPathNodes.Clear();
	path.currentStepIndex = -1;

	if (!pStartNode)
		return false;

	while (pStartNode)
	{
		TAIAStarNodeNavMesh* pNode = m_AStarMap.GetNodeByID(pStartNode->m_AStarNodeID);
		TAIPathNode newNode;
		newNode.pPathNode = pNode->m_pPathNode;
		newNode.vUsePos = pNode->m_pPathNode->m_vLocation;
		path.dPathNodes.InsertAtIndex(0, newNode);
		pStartNode = (TAIAStarNodeNavMesh*)pStartNode->m_pAStarParent;
	}









	return true;
}









void TAIPathFinder::PrepareForAStar(const TNMFaceLocater& endFace, int nodeStart, int nodeEnd, EAIPathType ePathType) // FUNCTION: SHH 0x106a9f00 // FUNCTION: SHH360 0x82648d80
{
	m_AStarMap.ResetVisited();
	m_AStarMap.UpdatePathData(false);
	m_AStarMap.SetPathType(ePathType);
	m_AStarStorage.ClearVisitedNodeFlags();
	m_AStar.InitAStar(&m_AStarMap, &m_AStarGoal, &m_AStarStorage);
	m_AStar.SetAStarSource(nodeStart);
	m_AStar.SetAStarDest(nodeEnd);
	m_AStarGoal.SetCachedGoalFace(endFace);
}

void TAIPathFinder::PrepareForAStarStraightPath(const TVector& vStart, const TVector& vEnd, int nodeStart, int nodeEnd) // FUNCTION: SHH 0x106a9f80 // FUNCTION: SHH360 0x82648e30
{


	m_AStarMapStraightPath.UpdatePathData(false);


	m_AStarMapStraightPath.SetPathType(PATHTYPE_Straight);







	m_AStarStorageStraightPath.ClearVisitedNodeFlags();
	m_AStarStorageStraightPath.SetMap(&m_AStarMapStraightPath);



	m_AStarGoalStraightPath.Initialize(&m_AStarMapStraightPath, vStart, vEnd, nodeStart, nodeEnd);
	m_AStarMapStraightPath.SetGoal(&m_AStarGoalStraightPath);
	m_AStarMapStraightPath.SetStartNode(nodeStart);

	m_AStarStraightPath.InitAStar(&m_AStarMapStraightPath, &m_AStarGoalStraightPath, &m_AStarStorageStraightPath);
	m_AStarStraightPath.SetAStarSource(nodeStart);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106aa8c0 ??1TAIAStarStorageNavMesh@@UAE@XZ
// FUNCTION: SHH 0x106aa8e0 ??_GTAIAStarNavMeshPathFind@@UAEPAXI@Z // FUNCTION: SHH360 0x82648aa8
// FUNCTION: SHH 0x106aa920 ??1TAIAStarNavMeshPathFind@@UAE@XZ // FUNCTION: SHH360 0x826485a0
// FUNCTION: SHH 0x106aa940 ??_GTAIAStarMapNavMeshPathFind@@UAEPAXI@Z // FUNCTION: SHH360 0x826485e8
// FUNCTION: SHH 0x106aa980 ??1TAIAStarMapNavMeshPathFind@@UAE@XZ // FUNCTION: SHH360 0x82647e18
// FUNCTION: SHH 0x106aa9a0 ??_ETAIAStarGoalNavMeshPathFind@@UAEPAXI@Z // FUNCTION: SHH360 0x82648638
// FUNCTION: SHH 0x106aa9e0 ??1TAIAStarGoalNavMeshPathFind@@UAE@XZ // FUNCTION: SHH360 0x82647e88
// FUNCTION: SHH 0x106aaad0 ??_ETAIAStarGoalNavMeshFaceStraightPath@@UAEPAXI@Z // FUNCTION: SHH360 0x82648688
// FUNCTION: SHH 0x106aab10 ??1TAIAStarGoalNavMeshFaceStraightPath@@UAE@XZ // FUNCTION: SHH360 0x82647f30
// FUNCTION: SHH 0x106aab30 ??_ETAIAStarNavMeshFaceStraightPath@@UAEPAXI@Z // FUNCTION: SHH360 0x82648b10
// FUNCTION: SHH 0x106aab70 ??1TAIAStarNavMeshFaceStraightPath@@UAE@XZ // FUNCTION: SHH360 0x82648740
// FUNCTION: SHH 0x106aab90 ??1TAIAStarMapNavMeshFaceStraightPath@@UAE@XZ // FUNCTION: SHH360 0x82647f98
// FUNCTION: SHH 0x106aabb0 ??_ETAIAStarMapNavMeshFaceStraightPath@@UAEPAXI@Z // FUNCTION: SHH360 0x82647fa0

struct TAIPathNode;

// FUNCTION: SHH 0x106abf60 ?Clear@?$TArray@UTAIPathNode@@@@QAEXXZ // FUNCTION: SHH360 0x82648f10
template void TArray<TAIPathNode>::Clear();
// FUNCTION: SHH 0x106ac000 ?Add@?$TArray@UTAIPathNode@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x8264a908
template void TArray<TAIPathNode>::Add(TArray<TAIPathNode> const&);
// FUNCTION: SHH 0x106ac090 ?InsertAtIndex@?$TArray@UTAIPathNode@@@@QAEXHABUTAIPathNode@@@Z // FUNCTION: SHH360 0x8264a718
template void TArray<TAIPathNode>::InsertAtIndex(int, TAIPathNode const&);
// FUNCTION: SHH 0x106ac210 ?Insert@?$TArray@UTAIPathNode@@@@QAEPAUTAIPathNode@@PAU2@ABU2@@Z // FUNCTION: SHH360 0x8264a510
template TAIPathNode* TArray<TAIPathNode>::Insert(TAIPathNode*, TAIPathNode const&);
// FUNCTION: SHH 0x106ac590 ??$Add@PBUTAIPathNode@@@?$TArray@UTAIPathNode@@@@QAEXPBUTAIPathNode@@0@Z // FUNCTION: SHH360 0x8264a7b0
template void TArray<TAIPathNode>::Add<TAIPathNode const*>(TAIPathNode const*, TAIPathNode const*);
// FUNCTION: SHH 0x106ac5d0 ?Add@?$TArray@UTAIPathNode@@@@QAEHABUTAIPathNode@@@Z // FUNCTION: SHH360 0x8264a630
template int TArray<TAIPathNode>::Add(TAIPathNode const&);
// FUNCTION: SHH 0x106ac860 ?SetAllocLength@?$TArray@UTAIPathNode@@@@QAEXH@Z // FUNCTION: SHH360 0x8264a2c8
template void TArray<TAIPathNode>::SetAllocLength(int);
// FUNCTION: SHH 0x106aca40 ?Expand@?$TArray@UTAIPathNode@@@@AAEXH@Z // FUNCTION: SHH360 0x8264a3c0
template void TArray<TAIPathNode>::Expand(int);
// FUNCTION: SHH 0x106acae0 ?MoveToNewBuffer@?$TArray@UTAIPathNode@@@@AAEXXZ // FUNCTION: SHH360 0x8264a468
template void TArray<TAIPathNode>::MoveToNewBuffer();
// FUNCTION: SHH 0x106acba0 ??$MoveBackwards@PAUTAIPathNode@@PAU1@@opt@@YAXPAUTAIPathNode@@00@Z // FUNCTION: SHH360 0x82649aa0
template void opt::MoveBackwards<TAIPathNode*, TAIPathNode*>(TAIPathNode*, TAIPathNode*, TAIPathNode*);
// FUNCTION: SHH 0x106acc00 ?Allocate@?$TArray@UTAIPathNode@@@@CAPAUTAIPathNode@@H@Z // FUNCTION: SHH360 0x82648510
template TAIPathNode* TArray<TAIPathNode>::Allocate(int);
// FUNCTION: SHH 0x106acc50 ??$placement_new@UTAIPathNode@@U1@@@YAPAUTAIPathNode@@PAXABU0@@Z // FUNCTION: SHH360 0x82648a70
template TAIPathNode* placement_new<TAIPathNode, TAIPathNode>(void*, TAIPathNode const&);

// FUNCTION: SHH 0x106aabf0 ?RenderDebug@?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEXXZ // FUNCTION: SHH360 0x82648068
template void TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::RenderDebug();
// FUNCTION: SHH 0x106aac00 ?DebugText@?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEXAAUTString@@@Z // FUNCTION: SHH360 0x82648070
template void TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::DebugText(TString&);
// FUNCTION: SHH 0x106aac10 ?RenderDebug@?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEXXZ // FUNCTION: SHH360 0x82648288
template void TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::RenderDebug();
// FUNCTION: SHH 0x106aac20 ?DebugText@?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEXAAUTString@@@Z // FUNCTION: SHH360 0x82648290
template void TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::DebugText(TString&);
// FUNCTION: SHH 0x106aac30 ??0?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAE@XZ // FUNCTION: SHH360 0x82648008
template TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::TAStarBase();
// FUNCTION: SHH 0x106aacf0 ??1?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAE@XZ // FUNCTION: SHH360 0x82648078
template TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::~TAStarBase();
// FUNCTION: SHH 0x106aad60 ?InitAStar@?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXPAUTAIAStarMapNavMeshPathFind@@PAUTAIAStarGoalNavMeshPathFind@@PAUTAIAStarStorageNavMesh@@@Z // FUNCTION: SHH360 0x826480c0
template void TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::InitAStar(TAIAStarMapNavMeshPathFind*, TAIAStarGoalNavMeshPathFind*, TAIAStarStorageNavMesh*);
// FUNCTION: SHH 0x106aaf50 ?SetAStarSource@?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXI@Z // FUNCTION: SHH360 0x826489b8
template void TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::SetAStarSource(unsigned int);
// FUNCTION: SHH 0x106aaf80 ?SetAStarDest@?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXI@Z // FUNCTION: SHH360 0x826481e8
template void TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::SetAStarDest(unsigned int);
// FUNCTION: SHH 0x106aafb0 ?RunAStar@?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXPAUTAI@@@Z // FUNCTION: SHH360 0x826491b0
template void TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::RunAStar(TAI*);
// FUNCTION: SHH 0x106ab5e0 ??0?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAE@XZ // FUNCTION: SHH360 0x82648228
template TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::TAStarBase();
// FUNCTION: SHH 0x106ab6a0 ??1?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAE@XZ // FUNCTION: SHH360 0x82648298
template TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::~TAStarBase();
// FUNCTION: SHH 0x106ab710 ?InitAStar@?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXPAUTAIAStarMapNavMeshFaceStraightPath@@PAUTAIAStarGoalNavMeshFaceStraightPath@@PAUTAIAStarStorageNavMeshFace@@@Z // FUNCTION: SHH360 0x826482e0
template void TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::InitAStar(TAIAStarMapNavMeshFaceStraightPath*, TAIAStarGoalNavMeshFaceStraightPath*, TAIAStarStorageNavMeshFace*);
// FUNCTION: SHH 0x106ab900 ?SetAStarSource@?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXI@Z // FUNCTION: SHH360 0x82648a00
template void TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::SetAStarSource(unsigned int);
// FUNCTION: SHH 0x106ab930 ?RunAStar@?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXPAUTAI@@@Z // FUNCTION: SHH360 0x82649628
template void TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::RunAStar(TAI*);
// FUNCTION: SHH 0x106ac190 ??_G?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82648408
// FUNCTION: SHH 0x106ac1d0 ??_G?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82648470

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82647db8 ?ResetVisited@TAIAStarMapNavMesh@@QAAXXZ
// FUNCTION: SHH360 0x82647dc8 ??0TAIAStarMapNavMeshPathFind@@QAA@XZ
// FUNCTION: SHH360 0x82647e10 ?SetAStar@TAIAStarMapNavMeshPathFind@@QAAXPAUTAIAStarNavMeshPathFind@@@Z
// FUNCTION: SHH360 0x82647e20 ??0TAIAStarGoalNavMeshPathFind@@QAA@XZ
// FUNCTION: SHH360 0x82647e70 ?SetCachedGoalFace@TAIAStarGoalNavMeshPathFind@@QAAXABUTNMFaceLocater@@@Z
// FUNCTION: SHH360 0x82647ef8 ?Initialize@TAIAStarGoalNavMeshFaceStraightPath@@QAAXPAUTAIAStarMapNavMeshFace@@ABUTVector@@1HH@Z
// FUNCTION: SHH360 0x82647f38 ?GetCachedPath@TAIPathKnowledgeMgr@@QAAAAUTAIPath@@XZ
// FUNCTION: SHH360 0x82647f40 ?GetCachedPathInfo@TAIPathKnowledgeMgr@@QAAXAAH0@Z
// FUNCTION: SHH360 0x82647f58 ??0TAIAStarMapNavMeshFaceStraightPath@@QAA@XZ
// FUNCTION: SHH360 0x82647ff0 ??0TAIPathNode@@QAA@XZ
// FUNCTION: SHH360 0x82647ff8 ?GetAStarNodeCur@?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAAPAUTAIAStarNodeNavMesh@@XZ
// FUNCTION: SHH360 0x82648000 ?GetAStarNodeCur@?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAAPAUTAIAStarNodeNavMeshFace@@XZ
// FUNCTION: SHH360 0x826484d8 ?Begin@?$TArray@UTAIPathNode@@@@QBAPBUTAIPathNode@@XZ
// FUNCTION: SHH360 0x826484e0 ?End@?$TArray@UTAIPathNode@@@@QBAPBUTAIPathNode@@XZ
// FUNCTION: SHH360 0x826484f8 ?IsPtrType@?$type_utils@UTAIPathNode@@@@SA_NXZ
// FUNCTION: SHH360 0x82648500 ?IsInGlobalHeap@?$type_utils@UTAIPathNode@@@@SA_NABUTAIPathNode@@@Z
// FUNCTION: SHH360 0x82648508 ?Capacity@?$TArray@UTAIPathNode@@@@QBAHXZ
// FUNCTION: SHH360 0x82648538 ??0TAIAStarNavMeshPathFind@@QAA@XZ
// FUNCTION: SHH360 0x826486d8 ??0TAIAStarNavMeshFaceStraightPath@@QAA@XZ
// FUNCTION: SHH360 0x82648a48 ??0TAIPathNode@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82648f58 ??$MoveBackwardsOpt@PAUTAIPathNode@@PAU1@@detail@opt@@YAXPAUTAIPathNode@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82648fb0 ??$UninitializedCopyOpt@PAUTAIPathNode@@PAU1@@detail@opt@@YAXPAUTAIPathNode@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82649008 ??$MoveOpt@PAUTAIPathNode@@PAU1@@detail@opt@@YAXPAUTAIPathNode@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82649ad0 ??$UninitializedCopy@PAUTAIPathNode@@PAU1@@opt@@YAXPAUTAIPathNode@@00@Z
// FUNCTION: SHH360 0x82649b00 ??$Move@PAUTAIPathNode@@PAU1@@opt@@YAXPAUTAIPathNode@@00@Z
// FUNCTION: SHH360 0x8264a4f8 ?Reserve@?$TArray@UTAIPathNode@@@@QAAXH@Z
// FUNCTION: SHH360 0x8264a970 ??4TAIPath@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x8264a9f8 ?SetCachedPath@TAIPathKnowledgeMgr@@QAAXAAUTAIPath@@HH@Z

// FUNCTION: SHH360 0x832df050 static ??__FdPathNodeIndices@?7??GetClosestNodeOnFace@TAIPathFinder@@IAA_NPAUTAI@@ABUTVector@@1ABUTNMFaceLocater@@AAH@Z@YAXXZ
