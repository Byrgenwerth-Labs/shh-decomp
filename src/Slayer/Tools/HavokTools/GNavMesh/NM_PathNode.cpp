#include "nm_pathnode.h"
#include "nm_face.h"
#include "tnavmesh.h"
#include "../../../Standard/StdDynArray.hpp"
bool TNMPathNodeManager::s_bGenerated;
TArray<TNM_PathNode> TNMPathNodeManager::s_dNodeList;
unsigned int TNMPathNodeManager::m_dPathNodeAreaBaseIdx[255];


void TNMPathNodeManager::CleanupList() // FUNCTION: SHH 0x10073f90 // FUNCTION: SHH360 0x829d3e10
{
	s_dNodeList.Clear();
	s_bGenerated = false;
}



void TNMPathNodeManager::GeneratePathNodeList() // FUNCTION: SHH 0x10073fb0 // FUNCTION: SHH360 0x829d43c0
{
	TNavMesh* pNavmesh = TNavMesh::GetSingleton();
	if (!pNavmesh)
		return;


	int nTotalPathNodes = 0;
	for (unsigned char areaidx = 0; areaidx < pNavmesh->m_AreaList.Length(); ++areaidx)
		nTotalPathNodes += pNavmesh->m_AreaList[areaidx].m_EdgeList.Length();

	unsigned char lastareaidx = 0xff;


	s_dNodeList.Reserve(nTotalPathNodes);
	for (unsigned char areaidx = 0; areaidx < pNavmesh->m_AreaList.Length(); ++areaidx)
	{
		TNMArea* pArea = &pNavmesh->m_AreaList[areaidx];

		for (unsigned short edgeidx = 0; edgeidx < pArea->m_EdgeList.Length(); ++edgeidx)
		{
			TNMEdge* pEdge = &pArea->m_EdgeList[edgeidx];
			unsigned short nEdgeAtrIdx = pEdge->GetAtrIdx();
			TNMEdgeAtr* pEdgeAtr = &pArea->m_EdgeAtrList[nEdgeAtrIdx];

			unsigned int pnidx = s_dNodeList.Add(TNM_PathNode());
			TNM_PathNode& pPN = s_dNodeList[pnidx];
			pPN.m_data.m_area = areaidx;
			pPN.m_data.m_edge = edgeidx;
#ifdef _XBOX
			pPN.m_fCost = (float)(pEdgeAtr->m_Cost / 100.0f);
#else
			pPN.m_fCost = (float)(pEdgeAtr->m_Cost / 100.0);
#endif
			pPN.m_nNumConnections = 0;
			pPN.m_fHeat = 0.0f;
			pPN.m_flags = 0;
			TVector& v1 = pArea->m_VertList[pEdge->m_nV[0]];
			TVector& v2 = pArea->m_VertList[pEdge->m_nV[1]];
			pPN.m_vLocation.Set(v1 + ((v2 - v1) * 0.5));




			if (!pEdge->GetAreaFace1().IsValid() || !pEdge->GetAreaFace2().IsValid())

				pPN.m_flags = 2;



			if (lastareaidx != areaidx)
			{
				m_dPathNodeAreaBaseIdx[areaidx] = pnidx;
				lastareaidx = areaidx;
			}
		}
	}


	for (unsigned int pnidx = 0; pnidx < (unsigned int)s_dNodeList.Length(); ++pnidx)
	{
		TNM_PathNode* pPN = &s_dNodeList[pnidx];
		unsigned char PathNodeEdgeAreaIdx = pPN->m_data.GetAreaIndex();
		unsigned short PathNodeEdgeIdx = pPN->m_data.GetEdgeIndex();
		TNMEdgeAtr* pPathNodeEdgeAttr = pNavmesh->GetEdgeAttribute(pPN->m_data);
		TNMArea* pPathNodeArea = &pNavmesh->m_AreaList[PathNodeEdgeAreaIdx];
		TNMEdge* pPathNodeEdge = &pPathNodeArea->m_EdgeList[PathNodeEdgeIdx];
		unsigned short nEdgeAtrIdx = pPathNodeEdge->GetAtrIdx();
		pPN->id = pnidx;

		unsigned int VertIdxA1 = pPathNodeEdge->m_nV[0];
		unsigned int VertIdxA2 = pPathNodeEdge->m_nV[1];
		TVector& Va1 = pPathNodeArea->m_VertList.At(VertIdxA1);
		TVector& Va2 = pPathNodeArea->m_VertList.At(VertIdxA2);


		TNMFaceLocater ConnectedFaces[2] = {
			pPathNodeEdge->m_areaface[0],


			pPathNodeEdge->m_areaface[1] };
		for (unsigned char face = 0; face < 2; ++face)
		{
			unsigned char ConFaceAreaidx = ConnectedFaces[face].GetAreaIndex();
			unsigned short ConFaceFaceidx = ConnectedFaces[face].GetFaceIndex();
			if (ConFaceFaceidx == 0xffff || ConFaceAreaidx == 0xff)
				continue;

			TNMArea* pConnectedFaceArea = &pNavmesh->m_AreaList.At(ConFaceAreaidx);
			TNMFace* pConnectedFace = &pConnectedFaceArea->m_FaceList.At(ConFaceFaceidx);


			unsigned char nMatches = 0;
			for (unsigned char ConFaceEdgeIdx = 0; ConFaceEdgeIdx < 3; ++ConFaceEdgeIdx)
			{
				unsigned short faceedgeidx = pConnectedFace->GetEdgeIdx(ConFaceEdgeIdx);
				TNMEdge* pFaceEdge = &pConnectedFaceArea->m_EdgeList.At(faceedgeidx);

				unsigned int VertIdxB1 = pFaceEdge->m_nV[0];
				unsigned int VertIdxB2 = pFaceEdge->m_nV[1];
				TVector& Vb1 = pConnectedFaceArea->m_VertList.At(VertIdxB1);
				TVector& Vb2 = pConnectedFaceArea->m_VertList.At(VertIdxB2);




				if (pNavmesh->EdgesMatch(Va1, Va2, Vb1, Vb2))
				{
					++nMatches;
					continue;
				}



				if (pPN->m_nNumConnections < 4)
					pPN->m_dConnections[pPN->m_nNumConnections++] = m_dPathNodeAreaBaseIdx[ConFaceAreaidx] + faceedgeidx;


				else
				{
					if (nMatches == 2) ASSERTMSG(0, "A NAVMESH FACE IS DEGENERATE\n\t\t two of three edges are the same");

					if (nMatches == 3)
					{
						ASSERTMSG(0, "A NAVMESH FACE IS DEGENERATE\n\t\t all three edges are the same. Oy!");
					}
					else
					{	ASSERTMSG(0, "A NAVMESH EDGE IS CONNECTED TO 2 FACES THAT DO NOT CONTAIN THE EDGE!\n\tSomeone ignored the export warning:\n\t\tBAD NAV MESH: More than two nav mesh faces are sharing the same edge!!!\n\t\t\t ABORT NOW or crash later.. your choice.");
					}
				}
			}
		}
	}





































	s_bGenerated = true;
}



void TNMPathNodeManager::GetPathNodeIdx(TNMEdgeLocater areaedge, unsigned int& pathnodeidx) // FUNCTION: SHH 0x10074aa0 // FUNCTION: SHH360 0x829d3848
{
	pathnodeidx = m_dPathNodeAreaBaseIdx[areaedge.GetAreaIndex()] + areaedge.GetEdgeIndex();


}

void TNMPathNodeManager::GetPathNodeIdx(TNMFaceLocater areaface, TArray<unsigned int>& pathnodeidx) // FUNCTION: SHH 0x10074ad0 // FUNCTION: SHH360 0x829d3ed8
{
	unsigned short edgeidx[3];
	TNavMesh* pNavMesh = TNavMesh::GetSingleton();
	TNMFace* pNMFace = pNavMesh->GetFace(areaface);
	unsigned char ucAreaIdx = areaface.GetAreaIndex();
	edgeidx[0] = pNMFace->GetEdgeIdx(0);
	edgeidx[1] = pNMFace->GetEdgeIdx(1);
	edgeidx[2] = pNMFace->GetEdgeIdx(2);
	pathnodeidx.Add(m_dPathNodeAreaBaseIdx[ucAreaIdx] + edgeidx[0]);
	pathnodeidx.Add(m_dPathNodeAreaBaseIdx[ucAreaIdx] + edgeidx[1]);
	pathnodeidx.Add(m_dPathNodeAreaBaseIdx[ucAreaIdx] + edgeidx[2]);
}

// FUNCTION: SHH 0x10075230 ??3@YAXPAX0@Z


// Compiler-generated in this object:
// FUNCTION: SHH 0x10075240 ??0TNM_PathNode@@QAE@ABU0@@Z // FUNCTION: SHH360 0x829d3958
// FUNCTION: SHH 0x10075df0 ??_E?$TArray@UTNM_PathNode@@@@UAEPAXI@Z // FUNCTION: SHH360 0x829d3c60
// FUNCTION: SHH 0x10074f50 ?Clear@?$TArray@UTNM_PathNode@@@@QAEXXZ // FUNCTION: SHH360 0x829d3bb0
// FUNCTION: SHH 0x10074ff0 ?Add@?$TArray@UTNM_PathNode@@@@QAEHABUTNM_PathNode@@@Z // FUNCTION: SHH360 0x829d41f0
// FUNCTION: SHH 0x10075320 ?At@?$TArray@UTNM_PathNode@@@@QAEAAUTNM_PathNode@@H@Z
// FUNCTION: SHH 0x10075410 ?SetAllocLength@?$TArray@UTNM_PathNode@@@@QAEXH@Z // FUNCTION: SHH360 0x829d3f70
// FUNCTION: SHH 0x10075570 ?Expand@?$TArray@UTNM_PathNode@@@@AAEXH@Z // FUNCTION: SHH360 0x829d4090
// FUNCTION: SHH 0x10075610 ?MoveToNewBuffer@?$TArray@UTNM_PathNode@@@@AAEXXZ // FUNCTION: SHH360 0x829d4138
// FUNCTION: SHH 0x10075690 ?At@?$TArray@UTNMFace@@@@QAEAAUTNMFace@@H@Z
// FUNCTION: SHH 0x10075780 ?At@?$TArray@UTNMEdgeAtr@@@@QAEAAUTNMEdgeAtr@@H@Z
// FUNCTION: SHH 0x10075870 ?At@?$TArray@UTNMArea@@@@QAEAAUTNMArea@@H@Z
// FUNCTION: SHH 0x10075970 ?Erase@?$TArray@UTNM_PathNode@@@@QAEXPAUTNM_PathNode@@0@Z // FUNCTION: SHH360 0x829d39d8
// FUNCTION: SHH 0x10075a80 ?Allocate@?$TArray@UTNM_PathNode@@@@CAPAUTNM_PathNode@@H@Z // FUNCTION: SHH360 0x829d3920
// FUNCTION: SHH 0x10075ad0 ??$UninitializedCopy@PAUTNM_PathNode@@PAU1@@opt@@YAXPAUTNM_PathNode@@00@Z // FUNCTION: SHH360 0x829d3e78
// FUNCTION: SHH 0x10075b90 ??$Move@PAUTNM_PathNode@@PAU1@@opt@@YAXPAUTNM_PathNode@@00@Z // FUNCTION: SHH360 0x829d3ea8
// FUNCTION: SHH 0x10075c50 ??0?$TArray@UTNM_PathNode@@@@QAE@XZ // FUNCTION: SHH360 0x829d3870
// FUNCTION: SHH 0x10075cd0 ?OnHeapSwitch@?$TArray@UTNM_PathNode@@@@UAEXXZ // FUNCTION: SHH360 0x829d38c8
// FUNCTION: SHH 0x10075d10 ?OnHeapReset@?$TArray@UTNM_PathNode@@@@UAEXXZ // FUNCTION: SHH360 0x829d3bf8
// FUNCTION: SHH 0x10075e30 ??1?$TArray@UTNM_PathNode@@@@UAE@XZ // FUNCTION: SHH360 0x829d3b38

template int TArray<TNM_PathNode>::Add(TNM_PathNode const&);
template TNM_PathNode& TArray<TNM_PathNode>::At(int);
template void TArray<TNM_PathNode>::SetAllocLength(int);
template void TArray<TNM_PathNode>::Expand(int);
template void TArray<TNM_PathNode>::MoveToNewBuffer();
template void TArray<TNM_PathNode>::Erase(TNM_PathNode*, TNM_PathNode*);
template TNM_PathNode* TArray<TNM_PathNode>::Allocate(int);
template void opt::UninitializedCopy<TNM_PathNode*, TNM_PathNode*>(TNM_PathNode*, TNM_PathNode*, TNM_PathNode*);
template void opt::Move<TNM_PathNode*, TNM_PathNode*>(TNM_PathNode*, TNM_PathNode*, TNM_PathNode*);
template TNMFace& TArray<TNMFace>::At(int);
template TNMEdgeAtr& TArray<TNMEdgeAtr>::At(int);
template TNMArea& TArray<TNMArea>::At(int);

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x829d3830 ??0TNM_PathNode@@QAA@XZ
// FUNCTION: SHH360 0x829d38e8 ?IsPtrType@?$type_utils@UTNM_PathNode@@@@SA_NXZ
// FUNCTION: SHH360 0x829d38f0 ?IsInGlobalHeap@?$type_utils@UTNM_PathNode@@@@SA_NABUTNM_PathNode@@@Z
// FUNCTION: SHH360 0x829d38f8 ?Begin@?$TArray@UTNM_PathNode@@@@QAAPAUTNM_PathNode@@XZ
// FUNCTION: SHH360 0x829d3900 ?End@?$TArray@UTNM_PathNode@@@@QAAPAUTNM_PathNode@@XZ
// FUNCTION: SHH360 0x829d3950 ??$DestroyOpt@PAUTNM_PathNode@@@detail@opt@@YAXPAUTNM_PathNode@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829d39d0 ??$Destroy@PAUTNM_PathNode@@@opt@@YAXPAUTNM_PathNode@@0@Z
// FUNCTION: SHH360 0x829d3ab0 ??$placement_new@UTNM_PathNode@@U1@@@YAPAUTNM_PathNode@@PAXABU0@@Z
// FUNCTION: SHH360 0x829d3cb0 ??$UninitializedCopyOpt@PAUTNM_PathNode@@PAU1@@detail@opt@@YAXPAUTNM_PathNode@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829d3d60 ??$MoveOpt@PAUTNM_PathNode@@PAU1@@detail@opt@@YAXPAUTNM_PathNode@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829d41d8 ?Reserve@?$TArray@UTNM_PathNode@@@@QAAXH@Z

// FUNCTION: SHH360 0x83195708 static ??__E?s_dNodeList@TNMPathNodeManager@@1U?$TArray@UTNM_PathNode@@@@A@@YAXXZ
// FUNCTION: SHH360 0x832e0168 static ??__F?s_dNodeList@TNMPathNodeManager@@1U?$TArray@UTNM_PathNode@@@@A@@YAXXZ
