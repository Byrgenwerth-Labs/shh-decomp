// include: c:\slayer\PC
#include "AIAStarNavMeshFace.h"
#include "AIFaceValidators.h"
#include "AIAttributes.h"
#include "AIBrain.h"
#include "GObjects/AI.h"
#include "GObjects/ICharacter.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "StdAssert.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include <limits.h>
#include <math.h>




















void TAIAStarNodeNavMeshFace::Reset() // FUNCTION: SHH 0x105db910 // FUNCTION: SHH360 0x825b7780
{
	TAIAStarNodeBase::Reset();

	m_bActive = false;
	m_Flags = 0;
}







TAIAStarGoalNavMeshFace::TAIAStarGoalNavMeshFace() // FUNCTION: SHH 0x105db940 // FUNCTION: SHH360 0x825b77c0
{
	m_pMap = 0; m_destNodeID = (unsigned int)-1;
}


TAIAStarGoalNavMeshFace::~TAIAStarGoalNavMeshFace() // FUNCTION: SHH 0x105db980 // FUNCTION: SHH360 0x825b7810
{
}

void TAIAStarGoalNavMeshFace::Reset() // FUNCTION: SHH 0x105db9a0 // FUNCTION: SHH360 0x825b7820
{
	m_destNodeID = (unsigned int)-1;
	m_pMap = 0;
}



void TAIAStarGoalNavMeshFace::SetDestNode(unsigned int destNodeID) // FUNCTION: SHH 0x105db9c0 // FUNCTION: SHH360 0x825b7838
{
	m_destNodeID = destNodeID;
}



float TAIAStarGoalNavMeshFace::GetHeuristicDistance(TAIAStarNodeNavMeshFace* pNode) // FUNCTION: SHH 0x105db9e0 // FUNCTION: SHH360 0x825b81d8
{


	float fDist = 0.0f;

	if (m_pMap->m_pNeighborCallback)
	{
		return m_pMap->m_pNeighborCallback->GetHeuristicDistance(pNode);
	}



	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TAIAStarNodeNavMeshFace* pCurNode = m_pMap->GetNodeByID(pNode->m_AStarNodeID);

	TVector vNodePos;
	TVector vDestPos;
	pNavMesh->GetFaceCenter(pCurNode->m_FaceNode, vNodePos);
	m_pMap->GetNodePosition(m_destNodeID, vDestPos);



	fDist = (float)sqrt((vDestPos - vNodePos).LengthSquared());



	return fDist;
}



float TAIAStarGoalNavMeshFace::GetActualCost(TAI* pAI, TAIAStarNodeNavMeshFace* pNode, TAIAStarNodeNavMeshFace* pNeighbor) // FUNCTION: SHH 0x105dbac0 // FUNCTION: SHH360 0x825b82a8
{


	TAIAStarNodeNavMeshFace* pNodeA = m_pMap->GetNodeByID(pNode->m_AStarNodeID);
	TAIAStarNodeNavMeshFace* pNodeB = m_pMap->GetNodeByID(pNeighbor->m_AStarNodeID);

	TNavMesh* pNavMesh = TNavMesh::GetInstance();




	TVector vNodeAPos;
	TVector vNodeBPos;
	pNavMesh->GetFaceCenter(pNodeA->m_FaceNode, vNodeAPos);
	pNavMesh->GetFaceCenter(pNodeB->m_FaceNode, vNodeBPos);



	float fCost = (vNodeBPos - vNodeAPos).Length();
	return fCost;


}



bool TAIAStarGoalNavMeshFace::IsSearchFinished(TAIAStarNodeNavMeshFace* pNode) // FUNCTION: SHH 0x105dbb60 // FUNCTION: SHH360 0x825b7840
{


	if (!pNode)
		return true;

	if (m_pMap->m_pNeighborCallback)
		return m_pMap->m_pNeighborCallback->IsSearchFinished(pNode);

	if (m_destNodeID == pNode->m_AStarNodeID)
		return true;

	return false;
}


















TAIAStarMapNavMeshFace::TAIAStarMapNavMeshFace() // FUNCTION: SHH 0x105dbbc0 // FUNCTION: SHH360 0x825b8348
	: m_pNeighborCallback(0), m_pCallbackData(0), m_pCallbackFn(0), m_ePathType(PATHTYPE_Standard), m_pObject(0)
{
}


TAIAStarMapNavMeshFace::~TAIAStarMapNavMeshFace() // FUNCTION: SHH 0x105dbc20 // FUNCTION: SHH360 0x825b87c0
{
	Reset();
}


void TAIAStarMapNavMeshFace::Reset() // FUNCTION: SHH 0x105dbc80 // FUNCTION: SHH360 0x825b83b8
{
	m_dNodes.Reset();
	m_pObject = 0;
}

void TAIAStarMapNavMeshFace::SetStartNode(unsigned int nodeID) // FUNCTION: SHH 0x105dbcb0 // FUNCTION: SHH360 0x825b83f0
{
	if (m_pNeighborCallback)
	{
		if (!m_pNeighborCallback->ValidateStartNode(GetNodeByID(nodeID)))
		{
			m_startNodeID = (unsigned int)-1;
			return;
		}
	}

	m_startNodeID = nodeID;
}



void TAIAStarMapNavMeshFace::UpdatePathData(bool bResetAll) // FUNCTION: SHH 0x105dbd10 // FUNCTION: SHH360 0x825b98b0
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();

	if (!pNavMesh)
		return;

	if (bResetAll)
		Reset();

	if (m_dNodes.Length() == 0)
	{
		m_dNodes.SetLength(pNavMesh->GetTotalFaces(), TAIAStarNodeNavMeshFace());

		unsigned int iCurNode = 0;
		for (unsigned char iArea = 0; iArea < pNavMesh->m_AreaList.Length(); ++iArea)
		{
			TNMArea* pArea = pNavMesh->GetArea(iArea);
			for (unsigned short iFace = 0; iFace < pArea->m_FaceList.Length(); ++iFace)
			{
				TAIAStarNodeNavMeshFace& node = m_dNodes.At(iCurNode);
				node.m_FaceNode.m_area = iArea;
				node.m_FaceNode.m_face = iFace;
				node.m_AStarNodeID = iCurNode;
				++iCurNode;
			}
		}
	}
}



int TAIAStarMapNavMeshFace::GetNumAStarNeighbors(TAI* pAI, TAIAStarNodeNavMeshFace* pNode) // FUNCTION: SHH 0x105dbe60 // FUNCTION: SHH360 0x825b7890
{


	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	return pNavMesh->GetNumConnectedFaces(pNode->m_FaceNode);
}





unsigned int TAIAStarMapNavMeshFace::GetAStarNeighbor(TAI* pAI, TAIAStarNodeNavMeshFace* pNode, int iNeighbor, TAIAStarStorageNavMeshFace* pStorage) // FUNCTION: SHH 0x105dbe90 // FUNCTION: SHH360 0x825b78c0
{
	if (m_pNeighborCallback)
	{
		return m_pNeighborCallback->GetNeighbor(pAI, pNode, iNeighbor);
	}
	return (unsigned int)-1;
}





void TAIAStarMapNavMeshFace::SetAStarFlags(unsigned int nodeID, unsigned int dwFlags, unsigned int dwMask) // FUNCTION: SHH 0x105dbed0 // FUNCTION: SHH360 0x825b8470
{


	TAIAStarNodeNavMeshFace* pNode = GetNodeByID(nodeID);
	if (pNode)
	{
		pNode->m_Flags &= ~dwMask;
		pNode->m_Flags |= dwFlags;
	}
}



unsigned int TAIAStarMapNavMeshFace::GetAStarFlags(unsigned int nodeID) // FUNCTION: SHH 0x105dbf20 // FUNCTION: SHH360 0x825b84c8
{


	if (nodeID != (unsigned int)-1)
	{
		TAIAStarNodeNavMeshFace* pNode = GetNodeByID(nodeID);
		if (pNode)
		{
			return pNode->m_Flags;
		}
	}

	return 0;
}



void TAIAStarMapNavMeshFace::GetNodePosition(unsigned int nodeID, TVector& pos) const // FUNCTION: SHH 0x105dbf60 // FUNCTION: SHH360 0x825b7d78
{


	TNavMesh* pNavMesh = TNavMesh::GetInstance();

	pNavMesh->GetFaceCenter(m_dNodes[nodeID].m_FaceNode, pos);
}



TAIAStarNodeNavMeshFace* TAIAStarMapNavMeshFace::GetNodeByID(unsigned int nodeID) // FUNCTION: SHH 0x105dbfa0 // FUNCTION: SHH360 0x825b7dd0
{
	return &m_dNodes[nodeID];
}




unsigned int TAIAStarMapNavMeshFace::FaceLocaterToNodeID(const TNMFaceLocater& areaface) // FUNCTION: SHH 0x105dbfc0 // FUNCTION: SHH360 0x825b7c28
{


	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	unsigned int iNode = 0;

	if (!areaface.IsValid())
	{
		return (unsigned int)-1;
	}

	for (unsigned char iArea = 0; iArea < pNavMesh->m_AreaList.Length() && iArea < areaface.GetAreaIndex(); ++iArea)
	{
		TNMArea* pArea = pNavMesh->GetArea(iArea);
		iNode += pArea->m_FaceList.Length();
	}

	iNode += areaface.GetFaceIndex();
	return iNode;
}



void TAIAStarMapNavMeshFace::FinalizeNeighbor(TAIAStarNodeNavMeshFace* pAStarNodeChild) // FUNCTION: SHH 0x105dc090 // FUNCTION: SHH360 0x825b78e8
{
}



void TAIAStarStorageNavMeshFace::InitAStarStoragePlanner(TAIAStarNavMeshFace* pAStarNM) // FUNCTION: SHH 0x105dc0a0 // FUNCTION: SHH360 0x825b78f0
{
	m_pAIAStarNM = pAStarNM;
}



void TAIAStarMapNavMeshFace::VisitedNode(TAIAStarNodeNavMeshFace* pAStarNode) // FUNCTION: SHH 0x105dc0c0 // FUNCTION: SHH360 0x825b78f8
{
	if (m_pCallbackFn)
		m_pCallbackFn(pAStarNode, m_pCallbackData);
}










void TAIAStarStorageNavMeshFace::ReserveCache(unsigned int nAddRecords) // FUNCTION: SHH 0x105dc0f0 // FUNCTION: SHH360 0x825b9a68
{
	m_dNodeCache.SetLength(nAddRecords, TAIAStarNodeNavMeshFace());
}



TAIAStarNodeNavMeshFace* TAIAStarStorageNavMeshFace::CreateAStarNode(unsigned int AStarNodeID) // FUNCTION: SHH 0x105dc170 // FUNCTION: SHH360 0x825b7dd8
{




	TAIAStarNodeNavMeshFace* pNode = m_pMap->GetNodeByID(AStarNodeID);
	pNode->Reset();

	pNode->m_AStarNodeID = AStarNodeID;
	return pNode;
}










void TAIAStarStorageNavMeshFace::DestroyAStarNode(TAIAStarNodeNavMeshFace* pAStarNode) // FUNCTION: SHH 0x105dc1b0 // FUNCTION: SHH360 0x825b7920
{


	pAStarNode->Reset();
}









void TAIAStarStorageNavMeshFace::ClearVisitedNodeFlags() // FUNCTION: SHH 0x105dc1d0 // FUNCTION: SHH360 0x825b7cd8
{
	TAIAStarNodeNavMeshFace* pNode = m_pClosedListHead;
	while (pNode)
	{
		pNode->m_Flags = 0;
		pNode = (TAIAStarNodeNavMeshFace*)pNode->m_pNext;
	}
	pNode = m_pOpenListHead;
	while (pNode)
	{
		pNode->m_Flags = 0;
		pNode = (TAIAStarNodeNavMeshFace*)pNode->m_pNext;
	}
}















unsigned int TAIAStarMapNavMeshFaceStraightPath::GetAStarNeighbor(TAI* pAI, TAIAStarNodeNavMeshFace* pNode, int iNeighbor, TAIAStarStorageNavMeshFace* pStorage) // FUNCTION: SHH 0x105dc230 // FUNCTION: SHH360 0x825b8818
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TNMFace* pFace = pNavMesh->GetFace(pNode->m_FaceNode);
	TNMArea* pArea = pNavMesh->GetArea(pNode->m_FaceNode);



	bool bIgnoreDisabled = false;
	TNMFace* pCurFace = pNavMesh->GetFace(pAI->GetBrain()->Get_NavMeshFace());
	if (pCurFace && !pCurFace->IsEnabled())
	{
		bIgnoreDisabled = true;
	}



	const TVector& vStart = ((TAIAStarGoalNavMeshFaceStraightPath*)m_pGoal)->GetStraightPathStart();
	const TVector& vEnd = ((TAIAStarGoalNavMeshFaceStraightPath*)m_pGoal)->GetStraightPathEnd();




	TVector vPathDir = vEnd - vStart;



	if (pFace)
	{
		if (pFace && !bIgnoreDisabled && !pFace->IsEnabled())
		{
			return (unsigned int)-1;
		}








		unsigned int iEdge = INT_MAX;
#ifdef _XBOX
		unsigned int iFound = 0;
#else
		int iFound = 0;
#endif

		for (unsigned int i = 0; i < TNMFace::EDGE_COUNT; ++i)
		{
			unsigned short nEdge = pFace->GetEdgeIdx((unsigned char)i);
			TNMEdge* pEdge = pArea->GetEdge(nEdge);
			if (pEdge && pEdge->GetAreaFace1().IsValid() && pEdge->GetAreaFace2().IsValid())
			{
				if (iFound == iNeighbor)
				{
					iEdge = i;
					break;
				}
				++iFound;
			}
		}
		ASSERT(iEdge < 3);

		unsigned short nEdge = pFace->GetEdgeIdx((unsigned char)iEdge);
		TNMEdge* pEdge = pArea->GetEdge(nEdge);
		if (pEdge)
		{
			TNMFaceLocater prevFace;
			TNMFaceLocater nextFace;


			if (pEdge->GetAreaFace1() == pNode->m_FaceNode)
			{
				prevFace = pEdge->GetAreaFace1();
				nextFace = pEdge->GetAreaFace2();
			}
			else
			{
				prevFace = pEdge->GetAreaFace2();
				nextFace = pEdge->GetAreaFace1();
			}



			if (!TAIFaceValidator_ValidForStraightPathing::Validate(pAI, nextFace, vStart, vEnd))
			{
				return (unsigned int)-1;
			}




			TNMFace* pNextFace = pNavMesh->GetFace(nextFace);
			TNMFace* pPrevFace = pNavMesh->GetFace(prevFace);
			if (pNextFace && pPrevFace)
			{
				TNMEdge* pNextEdge0 = pArea->GetEdge(pNextFace->GetEdgeIdx(0));
				TNMEdge* pNextEdge1 = pArea->GetEdge(pNextFace->GetEdgeIdx(1));

				TVector vNextEdge0 = (pArea->m_VertList[pNextEdge0->m_nV[1]] - pArea->m_VertList[pNextEdge0->m_nV[0]]).Normal();
				TVector vNextEdge1 = (pArea->m_VertList[pNextEdge1->m_nV[1]] - pArea->m_VertList[pNextEdge1->m_nV[0]]).Normal();

				TVector vNextNormal = vNextEdge0 % vNextEdge1;
				vNextNormal.Normalize();

				TNMEdge* pPrevEdge0 = pArea->GetEdge(pPrevFace->GetEdgeIdx(0));
				TNMEdge* pPrevEdge1 = pArea->GetEdge(pPrevFace->GetEdgeIdx(1));

				TVector vPrevEdge0 = (pArea->m_VertList[pPrevEdge0->m_nV[1]] - pArea->m_VertList[pPrevEdge0->m_nV[0]]).Normal();
				TVector vPrevEdge1 = (pArea->m_VertList[pPrevEdge1->m_nV[1]] - pArea->m_VertList[pPrevEdge1->m_nV[0]]).Normal();

				TVector vPrevNormal = vPrevEdge0 % vPrevEdge1;
				vPrevNormal.Normalize();

				float fDot = vPrevNormal ^ vNextNormal;
				if (fDot <= 0.2f && fDot >= -0.2f)
				{


					return (unsigned int)-1;
				}
			}





			unsigned int nV0 = pEdge->m_nV[0];
			unsigned int nV1 = pEdge->m_nV[1];
			TVector v1 = pArea->m_VertList[nV0];
			TVector v2 = pArea->m_VertList[nV1];
			TVector vEdgeDir = (v2 - v1).Normal();





			static TArray<unsigned short> dEdgesAtVert;

			float fRadius = pAI->m_pCharacter->GetPrimaryBoundRadius() * 0.8f;



			for (unsigned int iVert = 0; iVert < 2; ++iVert)
			{
				dEdgesAtVert.Clear();
				pArea->GetConnectedEdgesAtVert(pEdge->m_nV[iVert], dEdgesAtVert);




				TVector& vVert = pArea->m_VertList[pEdge->m_nV[iVert]];
				TVector vToVert = vVert - pAI->GetPosition();
				if ((vToVert.Normal() ^ vPathDir.Normal()) > 0.0f)
				{
					for (unsigned int j = 0; j < (unsigned int)dEdgesAtVert.Length(); ++j)
					{
						TNMEdge* pVertEdge = pArea->GetEdge(dEdgesAtVert[j]);
						if (pVertEdge && (!pVertEdge->GetAreaFace1().IsValid() || !pVertEdge->GetAreaFace2().IsValid()))
						{
							switch (iVert)
							{
							case 0:
								v1 = v1 + vEdgeDir * fRadius;
								break;
							case 1:
								v2 = v2 + vEdgeDir * (-fRadius);
								break;
							}
							break;
						}
					}
				}
			}













			TVector vTo1 = v1 - vStart;
			TVector vTo2 = v2 - vStart;

			float fCross1 = vTo1.x * vPathDir.z - vTo1.z * vPathDir.x;
			float fCross2 = vTo2.x * vPathDir.z - vTo2.z * vPathDir.x;

			if ((fCross1 < 0.0f && fCross2 > 0.0f) || (fCross1 > 0.0f && fCross2 < 0.0f))
			{


				if (nextFace.IsValid())
				{



					if (TAIFaceValidator_NotBlocked::ValidateWithCollision(pAI, vStart, vEnd, nextFace, pAI->GetCharacter()->GetPrimaryBoundRadius(), pAI->GetAttributes()->Get_MinBlockerWeight(), false))
					{
						return FaceLocaterToNodeID(nextFace);
					}
					else
					{
						return (unsigned int)-1;
					}
				}
			}
		}
	}







	return (unsigned int)-1;
}

void TAIAStarNavMeshFace::Reset() // FUNCTION: SHH 0x105ddab0 // FUNCTION: SHH360 0x825b7960
{

}

void TAIAStarNavMeshFaceStraightPath::Reset() // FUNCTION: SHH 0x105ddac0 // FUNCTION: SHH360 0x825b7968
{

}

// FUNCTION: SHH 0x105de520 ??0?$TArray@G@@QAE@XZ
// FUNCTION: SHH 0x105de5a0 ??1?$TArray@G@@UAE@XZ
// FUNCTION: SHH 0x105de690 ?Clear@?$TArray@G@@QAEXXZ
// FUNCTION: SHH 0x105de710 ?OnHeapSwitch@?$TArray@G@@UAEXXZ
// FUNCTION: SHH 0x105de750 ?OnHeapReset@?$TArray@G@@UAEXXZ
// FUNCTION: SHH 0x105ded30 ??_E?$TArray@G@@UAEPAXI@Z
// FUNCTION: SHH 0x105dedb0 ?At@?$TArray@G@@QAEAAGH@Z

template TArray<unsigned short>::TArray();
template TArray<unsigned short>::~TArray();
template void TArray<unsigned short>::Clear();
template void TArray<unsigned short>::OnHeapSwitch();
template void TArray<unsigned short>::OnHeapReset();
template unsigned short& TArray<unsigned short>::At(int);

// FUNCTION: SHH 0x105de810 ??0?$TArray@UTAIAStarNodeNavMeshFace@@@@QAE@XZ // FUNCTION: SHH360 0x825b7980
template TArray<TAIAStarNodeNavMeshFace>::TArray();
// FUNCTION: SHH 0x105de890 ??1?$TArray@UTAIAStarNodeNavMeshFace@@@@UAE@XZ // FUNCTION: SHH360 0x825b7e48
template TArray<TAIAStarNodeNavMeshFace>::~TArray();
// FUNCTION: SHH 0x105de9c0 ?Reset@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEXXZ // FUNCTION: SHH360 0x825b7ee8
template void TArray<TAIAStarNodeNavMeshFace>::Reset();
// FUNCTION: SHH 0x105deab0 ?OnHeapSwitch@?$TArray@UTAIAStarNodeNavMeshFace@@@@UAEXXZ // FUNCTION: SHH360 0x825b79d8
template void TArray<TAIAStarNodeNavMeshFace>::OnHeapSwitch();
// FUNCTION: SHH 0x105deaf0 ?OnHeapReset@?$TArray@UTAIAStarNodeNavMeshFace@@@@UAEXXZ // FUNCTION: SHH360 0x825b7f78
template void TArray<TAIAStarNodeNavMeshFace>::OnHeapReset();
// FUNCTION: SHH 0x105debf0 ?SetLength@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEXHABUTAIAStarNodeNavMeshFace@@@Z // FUNCTION: SHH360 0x825b9570
template void TArray<TAIAStarNodeNavMeshFace>::SetLength(int, TAIAStarNodeNavMeshFace const&);
// FUNCTION: SHH 0x105deea0 ?At@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEAAUTAIAStarNodeNavMeshFace@@H@Z // FUNCTION: SHH360 0x825b7a30
template TAIAStarNodeNavMeshFace& TArray<TAIAStarNodeNavMeshFace>::At(int);
// FUNCTION: SHH 0x105def90 ?At@?$TArray@UTAIAStarNodeNavMeshFace@@@@QBEABUTAIAStarNodeNavMeshFace@@H@Z // FUNCTION: SHH360 0x825b7ab8
template TAIAStarNodeNavMeshFace const& TArray<TAIAStarNodeNavMeshFace>::At(int) const;
// FUNCTION: SHH 0x105df080 ?Erase@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@0@Z // FUNCTION: SHH360 0x825b8518
template void TArray<TAIAStarNodeNavMeshFace>::Erase(TAIAStarNodeNavMeshFace*, TAIAStarNodeNavMeshFace*);
// FUNCTION: SHH 0x105df1d0 ?Expand@?$TArray@UTAIAStarNodeNavMeshFace@@@@AAEXH@Z // FUNCTION: SHH360 0x825b94c8
template void TArray<TAIAStarNodeNavMeshFace>::Expand(int);
// FUNCTION: SHH 0x105df270 ?SetAllocLength@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEXH@Z // FUNCTION: SHH360 0x825b93d0
template void TArray<TAIAStarNodeNavMeshFace>::SetAllocLength(int);
// FUNCTION: SHH 0x105df410 ?Allocate@?$TArray@UTAIAStarNodeNavMeshFace@@@@CAPAUTAIAStarNodeNavMeshFace@@H@Z // FUNCTION: SHH360 0x825b7ba0
template TAIAStarNodeNavMeshFace* TArray<TAIAStarNodeNavMeshFace>::Allocate(int);
// FUNCTION: SHH 0x105ded70 ??_G?$TArray@UTAIAStarNodeNavMeshFace@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825b8008
// FUNCTION: SHH 0x105de340 ??_ETAIAStarGoalNavMeshFace@@UAEPAXI@Z // FUNCTION: SHH360 0x825b7bc8
// FUNCTION: SHH 0x105de380 ??_GTAIAStarMapNavMeshFace@@UAEPAXI@Z // FUNCTION: SHH360 0x825b9370
// FUNCTION: SHH 0x105de4d0 ??_ETAIAStarNodeNavMeshFace@@UAEPAXI@Z // FUNCTION: SHH360 0x825b76f8
// FUNCTION: SHH 0x105df460 ??$Move@PAUTAIAStarNodeNavMeshFace@@PAU1@@opt@@YAXPAUTAIAStarNodeNavMeshFace@@00@Z // FUNCTION: SHH360 0x825b9340
// FUNCTION: SHH 0x105df4e0 ??$placement_new@UTAIAStarNodeNavMeshFace@@U1@@@YAPAUTAIAStarNodeNavMeshFace@@PAXABU0@@Z // FUNCTION: SHH360 0x825b8148

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x825b7608 ?sqrt@@YAMM@Z
// FUNCTION: SHH360 0x825b7610 ?MMin@@YAEEE@Z
// FUNCTION: SHH360 0x825b7628 ?MMax@@YAEEE@Z
// FUNCTION: SHH360 0x825b7640 ?MClamp@@YAEEEE@Z
// FUNCTION: SHH360 0x825b7740 ?GetStraightPathStart@TAIAStarGoalNavMeshFaceStraightPath@@QAAABUTVector@@XZ
// FUNCTION: SHH360 0x825b7748 ?GetStraightPathEnd@TAIAStarGoalNavMeshFaceStraightPath@@QAAABUTVector@@XZ
// FUNCTION: SHH360 0x825b7750 ?GetEdgeIdx@TNMFace@@QBAGE@Z
// FUNCTION: SHH360 0x825b79f8 ?Length@?$TArray@UTAIAStarNodeNavMeshFace@@@@QBAHXZ
// FUNCTION: SHH360 0x825b7a00 ?Length@?$TArray@UTNMFace@@@@QBAHXZ
// FUNCTION: SHH360 0x825b7a08 ?Length@?$TArray@UTNMArea@@@@QBAHXZ
// FUNCTION: SHH360 0x825b7a10 ?Begin@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAAPAUTAIAStarNodeNavMeshFace@@XZ
// FUNCTION: SHH360 0x825b7a18 ?End@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAAPAUTAIAStarNodeNavMeshFace@@XZ
// FUNCTION: SHH360 0x825b7b40 ??$DestroyOpt@PAUTAIAStarNodeNavMeshFace@@@detail@opt@@YAXPAUTAIAStarNodeNavMeshFace@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825b7d18 ??A?$TArray@UTAIAStarNodeNavMeshFace@@@@QAAAAUTAIAStarNodeNavMeshFace@@H@Z
// FUNCTION: SHH360 0x825b7d20 ??A?$TArray@UTAIAStarNodeNavMeshFace@@@@QBAABUTAIAStarNodeNavMeshFace@@H@Z
// FUNCTION: SHH360 0x825b7d28 ??$Destroy@PAUTAIAStarNodeNavMeshFace@@@opt@@YAXPAUTAIAStarNodeNavMeshFace@@0@Z
// FUNCTION: SHH360 0x825b7d58 ?GetEdge@TNMArea@@QAAPAUTNMEdge@@G@Z
// FUNCTION: SHH360 0x825b8058 ??0TAIAStarNodeNavMeshFace@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x825b80e0 ??4TAIAStarNodeNavMeshFace@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825b8650 ??$UninitializedCopyOpt@PAUTAIAStarNodeNavMeshFace@@PAU1@@detail@opt@@YAXPAUTAIAStarNodeNavMeshFace@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825b86f0 ??$MoveOpt@PAUTAIAStarNodeNavMeshFace@@PAU1@@detail@opt@@YAXPAUTAIAStarNodeNavMeshFace@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825b9310 ??$UninitializedCopy@PAUTAIAStarNodeNavMeshFace@@PAU1@@opt@@YAXPAUTAIAStarNodeNavMeshFace@@00@Z

// FUNCTION: SHH360 0x832ded00 static ??__FdEdgesAtVert@?CH@??GetAStarNeighbor@TAIAStarMapNavMeshFaceStraightPath@@QAAIPAUTAI@@PAUTAIAStarNodeNavMeshFace@@HPAUTAIAStarStorageNavMeshFace@@@Z@YAXXZ
