#include "tnavmesh.h"
#include "nm_pathnode.h"
#include "../SurfaceOptions.h"
#include "../EdgeOptions.h"
#include "StdDynArray.hpp"
#include "StdFile.h"
#include "StdSimple.h"
#include "StdMathLineSeg.h"
#include "PC/StdMathMatrix_pc.hpp"
#include <float.h>

// GLOBAL: SHH 0x11aa5050
TNavMesh* TNavMesh::s_navmesh;

TNMArea* TNavMesh::GetArea(unsigned char areaidx) // FUNCTION: SHH 0x108a65d0 // FUNCTION: SHH360 0x827a7b48
{
	return areaidx < m_AreaList.Length() && areaidx != static_cast<unsigned char>(-1) ? &m_AreaList.At(areaidx) : 0;
}

TNMArea* TNavMesh::GetArea(const TNMFaceLocater& areaface) // FUNCTION: SHH 0x108a6620 // FUNCTION: SHH360 0x827a7b70
{
	return GetArea(areaface.GetAreaIndex());
}



TNMArea* TNavMesh::GetArea(const TNMEdgeLocater& areaedge) // FUNCTION: SHH 0x108a6650 // FUNCTION: SHH360 0x827a7b98
{
	return GetArea(areaedge.GetAreaIndex());
}



TNMFace* TNavMesh::GetFace(const TNMFaceLocater& areaface) // FUNCTION: SHH 0x108a6680 // FUNCTION: SHH360 0x827a7bc0
{
	if (!areaface.IsValid())
		return 0;
	TNMArea* pArea = GetArea(areaface);
	if (pArea)
		return pArea->GetFace(areaface.GetFaceIndex());
	return 0;
}


TNMFaceAtr* TNavMesh::GetFaceAttribute(const TNMFaceLocater& areaface) // FUNCTION: SHH 0x108a6720 // FUNCTION: SHH360 0x827a7c68
{
	if (!areaface.IsValid())
		return 0;
	TNMArea* pArea = GetArea(areaface);
	return pArea->GetFaceAttribute(areaface.GetFaceIndex());
}


void TNavMesh::GetFaceVerts(const TNMFaceLocater& areaface, TArray<TVector>& dVerts) // FUNCTION: SHH 0x108a6790 // STUB: SHH360 0x827abf68
{
	if (!areaface.IsValid())
		return;
	TNMEdge* pEdge[TNMFace::EDGE_COUNT];
	TNMFace* pFace = GetFace(areaface);
	TNMArea* pArea = GetArea(areaface);
	pEdge[0] = pArea->GetEdge(pFace->GetEdgeIdx(0));
	pEdge[1] = pArea->GetEdge(pFace->GetEdgeIdx(1));
	pEdge[2] = pArea->GetEdge(pFace->GetEdgeIdx(2));
	for (unsigned int i = 0; i < TNMFace::EDGE_COUNT; ++i)
	{
		dVerts.Add(pArea->m_VertList[pEdge[i]->m_nV[0]]);
		dVerts.Add(pArea->m_VertList[pEdge[i]->m_nV[1]]);
	}
}


void TNavMesh::GetUniqueFaceVerts(const TNMFaceLocater& areaface, TArray<TVector>& dVerts) // FUNCTION: SHH 0x108a69d0 // FUNCTION: SHH360 0x827ac150
{
	unsigned int vertidxs[TNMFace::EDGE_COUNT];
	GetUniqueFaceVerts(areaface, vertidxs);
	TNMArea* pArea = GetArea(areaface);
	dVerts.Add(pArea->m_VertList[vertidxs[0]]);
	dVerts.Add(pArea->m_VertList[vertidxs[1]]);
	dVerts.Add(pArea->m_VertList[vertidxs[2]]);
}





void TNavMesh::GetUniqueFaceVerts(const TNMFaceLocater& areaface, unsigned int* pVerts) // FUNCTION: SHH 0x108a6a70 // FUNCTION: SHH360 0x827a7d08
{
	if (!areaface.IsValid())
		return;
	TNMFace* pFace = GetFace(areaface); // NOTE: The retail function retrieves the face without using it.
	TNMArea* pArea = GetArea(areaface);
	pArea->GetUniqueFaceVerts(areaface.GetFaceIndex(), pVerts);
}



bool TNavMesh::IsFaceBlocked(const TNMFaceLocater& areaface) // FUNCTION: SHH 0x108a6af0 // FUNCTION: SHH360 0x827a7da8
{
	if (!areaface.IsValid())
		return true;
	TNMFaceBlockerList* pBlockerList = GetFace(areaface)->GetBlockerList();
	if (pBlockerList)
		return pBlockerList->IsBlocked();
	return false;
}



bool TNavMesh::IsBlocker(const TNMFaceLocater& areaface, unsigned int objid) // FUNCTION: SHH 0x108a6b60 // FUNCTION: SHH360 0x827a7e30
{
	if (!areaface.IsValid())
		return true;
	TNMFaceBlockerList* pBlockerList = GetFace(areaface)->GetBlockerList();
	if (pBlockerList)
		return pBlockerList->IsBlocker(objid);
	return false;
}



IObject* TNavMesh::GetBlocker(const TNMFaceLocater& areaface, unsigned char i) // FUNCTION: SHH 0x108a6be0 // FUNCTION: SHH360 0x827a7ed0
{
	if (!areaface.IsValid())
		return 0;
	TNMFaceBlockerList* pBlockerList = GetFace(areaface)->GetBlockerList();
	if (pBlockerList)
		return s_BlockerMgr.GetIObject(pBlockerList->GetBlocker(i));
	return 0;
}



void TNavMesh::BlockFace(const TNMFaceLocater& areaface, unsigned int objid) // FUNCTION: SHH 0x108a6c60 // FUNCTION: SHH360 0x827a7f60
{
	if (!areaface.IsValid())
		return;
	TNMFaceBlockerList* pBlockerList = GetFace(areaface)->GetBlockerList();
	if (pBlockerList)
		pBlockerList->AddBlocker(objid);
}



void TNavMesh::UnBlockFace(const TNMFaceLocater& areaface, unsigned int objid) // FUNCTION: SHH 0x108a6cd0 // FUNCTION: SHH360 0x827a7fd0
{
	if (!areaface.IsValid())
		return;
	TNMFaceBlockerList* pBlockerList = GetFace(areaface)->GetBlockerList();
	if (pBlockerList)
		pBlockerList->ClearBlocker(objid);
}




void TNavMesh::GetFaceBoundBox(const TNMFaceLocater& areaface, TBoundBox& boundbox) // FUNCTION: SHH 0x108a6d40 // FUNCTION: SHH360 0x827a8040
{
	if (!areaface.IsValid())
		return;
	TNMArea* pArea = GetArea(areaface);
	pArea->GetFaceBoundBox(areaface.GetFaceIndex(), boundbox);
}


void TNavMesh::GetFaceCenter(const TNMFaceLocater& areaface, TVector& center) // FUNCTION: SHH 0x108a6db0 // FUNCTION: SHH360 0x827a80d8
{
	if (!areaface.IsValid())
		return;
	TNMArea* pArea = GetArea(areaface);
	pArea->GetFaceCenter(areaface.GetFaceIndex(), center);
}


unsigned char TNavMesh::GetNumConnectedFaces(const TNMFaceLocater& areaface) // FUNCTION: SHH 0x108a6e20 // FUNCTION: SHH360 0x827a8170
{
	unsigned char numConnectedFaces;
	TNMFace* pFace = GetFace(areaface);
	TNMArea* pArea = GetArea(areaface);
	numConnectedFaces = 0;
	for (unsigned char i = 0; i < TNMFace::EDGE_COUNT; ++i)
	{
		unsigned short edgeidx = pFace->GetEdgeIdx(i);
		TNMEdge* pEdge = pArea->GetEdge(edgeidx);
		TNMFaceLocater areafacecnx = pEdge->GetAreaFace1();
		if (areafacecnx.IsValid() && areafacecnx != areaface)
			++numConnectedFaces;
		areafacecnx = pEdge->GetAreaFace2();
		if (areafacecnx.IsValid() && areafacecnx != areaface)
			++numConnectedFaces;
	}
	return numConnectedFaces;
}






void TNavMesh::GetConnectedFaces(const TNMFaceLocater& areaface, TArray<TNMFaceLocater>& dFaceList) // FUNCTION: SHH 0x108a6fc0 // FUNCTION: SHH360 0x827acd98
{
	TNMFace* pFace = GetFace(areaface);
	TNMArea* pArea = GetArea(areaface);
	for (unsigned char i = 0; i < TNMFace::EDGE_COUNT; ++i)
	{
		unsigned short edgeidx = pFace->GetEdgeIdx(i);
		TNMEdge* pEdge = pArea->GetEdge(edgeidx);
		TNMFaceLocater areafacecnx = pEdge->GetAreaFace1();
		if (areafacecnx.IsValid() && areafacecnx != areaface)
			dFaceList.Add(areafacecnx);
		areafacecnx = pEdge->GetAreaFace2();
		if (areafacecnx.IsValid() && areafacecnx != areaface)
			dFaceList.Add(areafacecnx);
	}
}







void TNavMesh::GetConnectedFace(const TNMFaceLocater& areaface, unsigned char iFaceEdge, TNMFaceLocater& face) // FUNCTION: SHH 0x108a7160 // FUNCTION: SHH360 0x827a8308
{
	TNMFace* pFace = GetFace(areaface);
	TNMArea* pArea = GetArea(areaface);
	if (iFaceEdge < TNMFace::EDGE_COUNT)
	{
		unsigned short edgeidx = pFace->GetEdgeIdx(iFaceEdge);
		TNMEdge* pEdge = pArea->GetEdge(edgeidx);
		TNMFaceLocater areafacecnx = pEdge->GetAreaFace1();
		if (areafacecnx.IsValid() && areafacecnx != areaface)
			face = areafacecnx;
		areafacecnx = pEdge->GetAreaFace2();
		if (areafacecnx.IsValid() && areafacecnx != areaface)
			face = areafacecnx;
	}
}







bool TNavMesh::PointInFace(const TNMFaceLocater& areaface, const TVector& point, float& dist) // FUNCTION: SHH 0x108a72e0 // FUNCTION: SHH360 0x827a8480
{
	if (!areaface.IsValid())
		return false;
	TNMArea* pArea = GetArea(areaface);
	return pArea->PointInFace(point, areaface.GetFaceIndex(), dist);
}


TNMEdge* TNavMesh::GetEdge(const TNMEdgeLocater& areaedge) // FUNCTION: SHH 0x108a7360 // FUNCTION: SHH360 0x827a8510
{
	if (!areaedge.IsValid())
		return 0;
	TNMArea* pArea = GetArea(areaedge);
	if (pArea)
		return pArea->GetEdge(areaedge.GetEdgeIndex());
	return 0;
}


TNMEdgeAtr* TNavMesh::GetEdgeAttribute(const TNMEdgeLocater& areaedge) // FUNCTION: SHH 0x108a7400 // FUNCTION: SHH360 0x827a85b8
{
	if (!areaedge.IsValid())
		return 0;
	TNMArea* pArea = GetArea(areaedge);
	if (pArea != 0)
		return pArea->GetEdgeAttribute(areaedge.GetEdgeIndex());
	return 0;
}


bool TNavMesh::IsEdgeBlocked(const TNMEdgeLocater& areaedge) // FUNCTION: SHH 0x108a7480 // FUNCTION: SHH360 0x827a59f0
{
	return false;
}





void* TNavMesh::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x108a7490 // FUNCTION: SHH360 0x827b1e78
{
	Mem_PushCategory("NavMesh", MEMORYGROUP_LEVEL_DESIGN);
	if (!s_navmesh)
		s_navmesh = new TNavMesh;
	m_PathNodeMgr.CleanupList();
	LoadFromArchive(archive);
	if (!m_PathNodeMgr.AlreadyGeneratedList())
		m_PathNodeMgr.GeneratePathNodeList();
	Mem_PopCategory("NavMesh");
	return s_navmesh;
}












void TNavMesh::Resource_Init(void* pData) // FUNCTION: SHH 0x108a7560 // FUNCTION: SHH360 0x827a59f8
{
	TNavMesh* pNavMesh = GetInstance(); // NOTE: Resource initialization only reads the singleton in retail.
}



void TNavMesh::Resource_Unload(void* pData) // FUNCTION: SHH 0x108a7570 // FUNCTION: SHH360 0x827b0c38
{
	TNavMesh* pNavMesh = static_cast<TNavMesh*>(pData);
	if (pNavMesh)
		delete pNavMesh;
	s_navmesh = 0;
}







TNavMesh* TNavMesh::New() // FUNCTION: SHH 0x108a75e0 // FUNCTION: SHH360 0x827b0690
{
	s_navmesh = new TNavMesh;
	return s_navmesh;
}



void TNavMesh::Delete() // FUNCTION: SHH 0x108a7660 // FUNCTION: SHH360 0x827b0aa0
{
	if (s_navmesh)
		delete s_navmesh;
	s_navmesh = 0;
}

namespace
{
	const float edgeTolerance = 0.010000001f;
	const unsigned int NAVM_FLAG_NAMES_VERSION = 0x000b0007;
}
bool TNavMesh::EdgesMatch(TVector& Va1, TVector& Va2, TVector& Vb1, TVector& Vb2) // FUNCTION: SHH 0x108a76c0 // FUNCTION: SHH360 0x827a5a00
{
	if ((Va1.Compare(Vb1, edgeTolerance) && Va2.Compare(Vb2, edgeTolerance))
		|| (Va1.Compare(Vb2, edgeTolerance) && Va2.Compare(Vb1, edgeTolerance)))
		return true;
	return false;
}







void TNavMesh::LinkNavAreas() // FUNCTION: SHH 0x108a7750 // FUNCTION: SHH360 0x827a8658
{
	for (unsigned char AreaA = 0; AreaA < m_AreaList.Length(); ++AreaA)
	{
		for (unsigned short EdgeA = 0; EdgeA < m_AreaList[AreaA].m_EdgeList.Length(); ++EdgeA)
		{
			if (m_AreaList[AreaA].m_EdgeList[EdgeA].m_areaface[1].GetFaceIndex() != TNMEdge::INVALID_INDEX)
				continue;
			for (unsigned char AreaB = AreaA + 1; AreaB < m_AreaList.Length(); ++AreaB)
			{
				for (unsigned short EdgeB = 0; EdgeB < m_AreaList[AreaB].m_EdgeList.Length(); ++EdgeB)
				{
					if (m_AreaList[AreaB].m_EdgeList[EdgeB].m_areaface[1].GetFaceIndex() != TNMEdge::INVALID_INDEX)
						continue;
					unsigned int VertIdxA1 = m_AreaList[AreaA].m_EdgeList[EdgeA].m_nV[0];
					unsigned int VertIdxA2 = m_AreaList[AreaA].m_EdgeList[EdgeA].m_nV[1];
					unsigned int VertIdxB1 = m_AreaList[AreaB].m_EdgeList[EdgeB].m_nV[0];
					unsigned int VertIdxB2 = m_AreaList[AreaB].m_EdgeList[EdgeB].m_nV[1];
					TVector& Va1 = m_AreaList[AreaA].m_VertList[VertIdxA1];
					TVector& Va2 = m_AreaList[AreaA].m_VertList[VertIdxA2];
					TVector& Vb1 = m_AreaList[AreaB].m_VertList[VertIdxB1];
					TVector& Vb2 = m_AreaList[AreaB].m_VertList[VertIdxB2];
					if (EdgesMatch(Va1, Va2, Vb1, Vb2))
					{
						m_AreaList[AreaA].m_EdgeList[EdgeA].m_areaface[1].SetAreaIndex(AreaB);
						m_AreaList[AreaA].m_EdgeList[EdgeA].m_areaface[1].SetFaceIndex(m_AreaList[AreaB].m_EdgeList[EdgeB].m_areaface[0].GetFaceIndex());
						m_AreaList[AreaB].m_EdgeList[EdgeB].m_areaface[1].SetAreaIndex(AreaA);
						m_AreaList[AreaB].m_EdgeList[EdgeB].m_areaface[1].SetFaceIndex(m_AreaList[AreaA].m_EdgeList[EdgeA].m_areaface[0].GetFaceIndex());
					}
				}
			}
		}
	}
}













void TNavMesh::CondenseAttributes() // FUNCTION: SHH 0x108a7c10 // FUNCTION: SHH360 0x827b06e0
{
	CondenseFaceAttributes();
	CondenseEdgeAttributes();
}




void TNavMesh::CondenseFaceAttributes() // FUNCTION: SHH 0x108a7c30 // FUNCTION: SHH360 0x827af298
{
	for (unsigned char areaidx = 0; areaidx < m_AreaList.Length(); ++areaidx)
	{
		if (m_AreaList[areaidx].m_FaceAtrList.Length() != m_AreaList[areaidx].m_FaceList.Length())
			continue;
		TArray<TNMFaceAtr> uniqueFaceAtrList;
		TArray<unsigned short> uniqueFaceAtrMap;
		for (unsigned short i = 0; i < m_AreaList[areaidx].m_FaceAtrList.Length(); ++i)
		{
			TNMFaceAtr atr = m_AreaList[areaidx].m_FaceAtrList[i];
			unsigned short index = TNMEdge::INVALID_INDEX;
			for (unsigned short j = 0; j < uniqueFaceAtrList.Length(); ++j)
			{
				if (uniqueFaceAtrList[j] == atr)
				{
					index = j;
					break;
				}
			}
			// Retail compares the promoted unsigned index against signed -1.
			if (index == -1)
				uniqueFaceAtrMap.Add(static_cast<unsigned short>(uniqueFaceAtrList.Add(atr)));
			else
				uniqueFaceAtrMap.Add(index);
		}
		for (unsigned short i = 0; i < m_AreaList[areaidx].m_FaceList.Length(); ++i)
			m_AreaList[areaidx].m_FaceList[i].SetAtrIdx(uniqueFaceAtrMap[i]);
		m_AreaList[areaidx].m_FaceAtrList.Clear();
		m_AreaList[areaidx].m_FaceAtrList = uniqueFaceAtrList;
	}
}










void TNavMesh::CondenseEdgeAttributes() // FUNCTION: SHH 0x108a8050 // FUNCTION: SHH360 0x827af9c0
{
	for (unsigned char areaidx = 0; areaidx < m_AreaList.Length(); ++areaidx)
	{
		if (m_AreaList[areaidx].m_EdgeAtrList.Length() != m_AreaList[areaidx].m_EdgeList.Length())
			continue;
		TArray<TNMEdgeAtr> uniqueEdgeAtrList;
		TArray<unsigned short> uniqueEdgeAtrMap;
		for (unsigned short i = 0; i < m_AreaList[areaidx].m_EdgeAtrList.Length(); ++i)
		{
			TNMEdgeAtr atr = m_AreaList[areaidx].m_EdgeAtrList[i];
			unsigned short index = TNMEdge::INVALID_INDEX;
			for (unsigned short j = 0; j < uniqueEdgeAtrList.Length(); ++j)
			{
				if (uniqueEdgeAtrList[j] == atr)
				{
					index = j;
					break;
				}
			}
			// Retail compares the promoted unsigned index against signed -1.
			if (index == -1)
				uniqueEdgeAtrMap.Add(static_cast<unsigned short>(uniqueEdgeAtrList.Add(atr)));
			else
				uniqueEdgeAtrMap.Add(index);
		}
		for (unsigned short e = 0; e < m_AreaList[areaidx].m_EdgeList.Length(); ++e)
			m_AreaList[areaidx].m_EdgeList[e].SetAtrIdx(uniqueEdgeAtrMap[e]);
		m_AreaList[areaidx].m_EdgeAtrList.Clear();
		m_AreaList[areaidx].m_EdgeAtrList = uniqueEdgeAtrList;
	}
}









void TNavMesh::CacheBounds() // FUNCTION: SHH 0x108a83e0 // FUNCTION: SHH360 0x827a9420
{
	for (unsigned char i = 0; i < m_AreaList.Length(); ++i)
		m_AreaList.At(i).CacheFaceBounds();
}



void TNavMesh::LoadFromFile(const char* name) // FUNCTION: SHH 0x108a8430 // FUNCTION: SHH360 0x827b1f18
{
	TString strPath(name);
	{
		const TString extension(".nvm");
		strPath.Path_ReplaceExtension(extension);
	}
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, strPath.GetBufPtr(), false);
	TArchiveReadFile tArchive(fileHandle, false);
	Mem_PushCategory("NavMesh", MEMORYGROUP_LEVEL_DESIGN);
	LoadFromArchive(tArchive);
	Mem_PopCategory("NavMesh");
	StdFile::Close(fileHandle);
}




void TNavMesh::LoadFromArchive(TArchive& archive) // FUNCTION: SHH 0x108a8540 // FUNCTION: SHH360 0x827b1dd8
{
	archive.BeginEIFFMode();
	archive.ChunkBegin("NAVM", -1, 0xff, false);
	LoadFromArchiveLatestVersion(archive);
	archive.ChunkEnd("NAVM");
	archive.EndEIFFMode();
}






void TNavMesh::LoadFromArchiveLatestVersion(TArchive& archive) // FUNCTION: SHH 0x108a85a0 // FUNCTION: SHH360 0x827b1c68
{
	TArray<TNMArea> dAreaList;
	archive << dAreaList;
	for (unsigned int i = 0; i < static_cast<unsigned int>(dAreaList.Length()); ++i)
	{
		TNMArea& area = dAreaList[i];
		if (area.m_FaceList.Length() > 0)
		{
			unsigned char areaidx = static_cast<unsigned char>(s_navmesh->m_AreaList.Add(area));
			s_navmesh->m_AreaList[areaidx].SetAreaIdx(areaidx);
			s_navmesh->m_AreaList[areaidx].FixEdgeListAreaIndexes();
		}
	}
	if (archive.version >= NAVM_FLAG_NAMES_VERSION)
	{
		s_navmesh->m_edgeFlagNames.Binary_Serialize(archive);
		s_navmesh->m_faceFlagNames.Binary_Serialize(archive);
	}
}











void TNavMesh::GetFaceEdgesAndConnectedFaces(const TNMFaceLocater& areaface, TLineSegment* pEdges, unsigned short* pEdgeIdxs, TNMFaceLocater* pFacesIdxs) // FUNCTION: SHH 0x108a86e0 // FUNCTION: SHH360 0x827a94d8
{
	ASSERT(pEdges);
	ASSERT(pEdgeIdxs);
	if (!areaface.IsValid())
	{
		pFacesIdxs[0].Set(static_cast<unsigned char>(-1), TNMEdge::INVALID_INDEX);
		pFacesIdxs[1].Set(static_cast<unsigned char>(-1), TNMEdge::INVALID_INDEX);
		pFacesIdxs[2].Set(static_cast<unsigned char>(-1), TNMEdge::INVALID_INDEX);
		return;
	}
	TNMArea* pArea = GetArea(areaface);
	pArea->GetFaceEdges(areaface.GetFaceIndex(), pEdges, pEdgeIdxs);
	for (unsigned int i = 0; i < TNMFace::EDGE_COUNT; ++i)
	{
		TNMEdge* pEdge = pArea->GetEdge(pEdgeIdxs[i]);
		TNMFaceLocater face1 = pEdge->GetAreaFace1();
		TNMFaceLocater face2 = pEdge->GetAreaFace2();
		if (pFacesIdxs)
		{
			if (face1 == areaface)
				pFacesIdxs[i] = face2;
			else
				pFacesIdxs[i] = face1;
		}
	}
}









void TNavMesh::FindNearestFace(const TVector& location, TNMFaceLocater& nearestface, float& fnearestdist) // FUNCTION: SHH 0x108a88a0 // STUB: SHH360 0x827ac1f0
{
	fnearestdist = FLT_MAX;
	if (!nearestface.IsValid())
	{
		GetNearestFace(location, nearestface, fnearestdist, TVector::UNITY, false);
		return;
	}
	TNMFaceLocater startingface = nearestface;
	TNMArea* pArea = GetArea(startingface.GetAreaIndex()); // NOTE: The retail function collects the area before walking adjacent faces.
	unsigned short edgeidxs[TNMFace::EDGE_COUNT];
	TVector facecenter;
	TLineSegment edges[TNMFace::EDGE_COUNT];
	TNMFaceLocater faceidxs[TNMFace::EDGE_COUNT];
	GetFaceEdgesAndConnectedFaces(startingface, edges, edgeidxs, faceidxs);
	GetFaceCenter(startingface, facecenter);
	TLineSegment FaceCenterToNewLocation(facecenter, location);
	for (unsigned int i = 0; i < TNMFace::EDGE_COUNT; ++i)
	{
		TVector intersectpos;
		if (edges[i].Intersect(FaceCenterToNewLocation, intersectpos) && faceidxs[i].IsValid())
		{
			TNMFaceLocater newface = faceidxs[i];
			float disttoface;
			if (PointInFace(newface, location, disttoface))
			{
				fnearestdist = disttoface;
				nearestface = newface;
				return;
			}
			FindNearestFace(location, newface, fnearestdist);
			if (newface.IsValid() && newface != startingface)
			{
				fnearestdist = disttoface;
				nearestface = newface;
				return;
			}
		}
	}
	GetNearestFace(location, startingface, fnearestdist, TVector::UNITY, false); // BUG: Passes the local copy startingface instead of output nearestface.
}











void TNavMesh::GetNearestFace(const TVector& location, TNMFaceLocater& nearestface, float& fnearestdist, const TVector& vUpVector, bool bStrict) // FUNCTION: SHH 0x108a8c70 // FUNCTION: SHH360 0x827ab4f0
{
	fnearestdist = FLT_MAX;
	nearestface.SetAreaIndex(static_cast<unsigned char>(-1));
	nearestface.SetFaceIndex(TNMEdge::INVALID_INDEX);
	static TArray<unsigned short> dFaceIdxList;
	dFaceIdxList.Clear();
	for (unsigned char i = 0; i < m_AreaList.Length(); ++i)
	{
		dFaceIdxList.Clear();
		TNMArea* pArea = GetArea(i);
		if (!pArea)
			continue;
		unsigned short nearestFaceInArea;
		float fDistToNearestInArea;
		pArea->GetNearestFaces(location, dFaceIdxList, nearestFaceInArea, fDistToNearestInArea, vUpVector, bStrict);
		if (MAbs(fDistToNearestInArea) < fnearestdist)
		{
			fnearestdist = MAbs(fDistToNearestInArea);
			nearestface.Set(i, nearestFaceInArea);
		}
	}
}



void TNavMesh::GetNearestEdge(const TVector& location, TNMEdgeLocater& nearestedge, float& fnearestdist) // FUNCTION: SHH 0x108a8e10 // FUNCTION: SHH360 0x827a9668
{
	fnearestdist = FLT_MAX;
	nearestedge.Set(static_cast<unsigned char>(-1), TNMEdge::INVALID_INDEX);
	for (unsigned char i = 0; i < m_AreaList.Length(); ++i)
	{
		TNMArea* pArea = GetArea(i);
		if (!pArea)
			continue;
		unsigned short nearestEdgeInArea;
		float fDistToNearestInArea;
		pArea->GetNearestEdge(location, nearestEdgeInArea, fDistToNearestInArea);
		if (MAbs(fDistToNearestInArea) < fnearestdist)
		{
			fnearestdist = MAbs(fDistToNearestInArea);
			nearestedge.Set(i, nearestEdgeInArea);
		}
	}
}



bool TNavMesh::FindAreaAndSector(TVector& pos, unsigned char& areaidx, unsigned short& sector) // FUNCTION: SHH 0x108a8f30 // RULE-EXCEPTION: R17, retail assigns the shadowing local sector to itself (the original's bug, kept as the bytes show it) // FUNCTION: SHH360 0x827a9730
{
	areaidx = static_cast<unsigned char>(-1);
	sector = TNMEdge::INVALID_INDEX;
	for (unsigned char i = 0; i < m_AreaList.Length(); ++i)
	{
		unsigned short sector = m_AreaList[i].FindSector(pos);
		if (sector != TNMEdge::INVALID_INDEX)
		{
			areaidx = i;
			sector = sector; // BUG: The local shadows the output sector.
			return true;
		}
	}
	return false;
}




unsigned int TNavMesh::GetTotalFaces() // FUNCTION: SHH 0x108a8fc0 // FUNCTION: SHH360 0x827a9830
{
	unsigned int total = 0;
	for (unsigned char i = 0; i < m_AreaList.Length(); ++i)
		total += GetArea(i)->m_FaceList.Length();
	return total;
}




unsigned int TNavMesh::GetTotalEdges() // FUNCTION: SHH 0x108a9020 // FUNCTION: SHH360 0x827a98a0
{
	unsigned int total = 0;
	for (unsigned char i = 0; i < m_AreaList.Length(); ++i)
		total += GetArea(i)->m_EdgeList.Length();
	return total;
}

void TNavMesh::SetFlagNames(TArray<TSurfaceOptions>& surfaceOptions, TArray<TEdgeOptions>& edgeOptions) // FUNCTION: SHH 0x108a9080
{
	TSurfaceOptions* pSurface = &surfaceOptions.At(0);
	TEdgeOptions* pEdge = &edgeOptions.At(0);

	pSurface->GetNavMeshSurfaceFlagNames(m_faceFlagNames.m_dFlagName);
	pEdge->GetNavMeshEdgeFlagNames(m_edgeFlagNames.m_dFlagName);
}

void TNavMesh::AddSceneSectorForExport(const TArray<TVector>& vertices, TArray<TSurfaceOptions>& surfaceOptions, TArray<TEdgeOptions>& edgeOptions) // FUNCTION: SHH 0x108a90d0
{
	TNMArea area;
	unsigned char areaIdx = static_cast<unsigned char>(m_AreaList.Add(area));
	m_AreaList.At(areaIdx).BuildArea(areaIdx, vertices, surfaceOptions, edgeOptions);
}

bool TNavMesh::HasValidData() // FUNCTION: SHH 0x108a9170
{
	for (int i = 0, nAreas = m_AreaList.Length(); i < nAreas; ++i)
	{
		if (m_AreaList[i].m_FaceList.Length() > 0)
			return true;
	}
	return false;
}

bool TNavMesh::SaveToFile(const char* name) // FUNCTION: SHH 0x108a91d0
{
	if (!HasValidData())
	{
		Log(TString("No navmesh data to export."));
		return false;
	}
	TString filename(name);
	filename.Path_ReplaceExtension(".nvm");
	if (const TStdFileHandle* pFile = StdFile::Open(CreateAccess, filename.GetBufPtr(), false))
	{
		Log(TString("Exporting nav mesh file: %s", filename.GetBufPtr()));
		TArchiveWriteFile tArchive(pFile, false);
		SaveToArchive(tArchive);
		StdFile::Close(pFile);
		return true;
	}
	return false;
}

void TNavMesh::SaveToArchive(TArchive& archive) // FUNCTION: SHH 0x108a9470
{
	archive.BeginEIFFMode();
	archive.ChunkBegin("NAVM", -1, 0xff, false);
	SaveToArchiveLatestVersion(archive);
	archive.ChunkEnd("NAVM");
	archive.EndEIFFMode();
}

void TNavMesh::SaveToArchiveLatestVersion(TArchive& archive) // FUNCTION: SHH 0x108a94d0
{
	archive << m_AreaList;
	if (archive.version >= NAVM_FLAG_NAMES_VERSION)
	{
		s_navmesh->m_edgeFlagNames.Binary_Serialize(archive);
		s_navmesh->m_faceFlagNames.Binary_Serialize(archive);
	}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x108aa1c0 ??0TNavMesh@@QAE@XZ // FUNCTION: SHH360 0x827b0570
// FUNCTION: SHH 0x108aa270 ??1TNMBlockerObjectMgr@@QAE@XZ // FUNCTION: SHH360 0x827aaaa0
// FUNCTION: SHH 0x108aa290 ??1TNavFlags@@QAE@XZ // FUNCTION: SHH360 0x827ab4e8
// FUNCTION: SHH 0x108aa2b0 ??1TNavMesh@@QAE@XZ // FUNCTION: SHH360 0x827b0648
// FUNCTION: SHH 0x108aa350 ??0TNMArea@@QAE@XZ // FUNCTION: SHH360 0x827ad6d0
// FUNCTION: SHH 0x108aa4e0 ??1TNMArea@@QAE@XZ // FUNCTION: SHH360 0x827ad660
// FUNCTION: SHH 0x108acbd0 ??_E?$TArray@UTNMFaceSector@@@@UAEPAXI@Z // The deleting destructor differs in its cleanup sequence. // FUNCTION: SHH360 0x827ad610
// FUNCTION: SHH 0x108acc10 ??_G?$TArray@UTNMEdge@@@@UAEPAXI@Z // FUNCTION: SHH360 0x827a9d78
// FUNCTION: SHH 0x108acc50 ??_E?$TArray@UTNMFace@@@@UAEPAXI@Z // FUNCTION: SHH360 0x827aada0
// FUNCTION: SHH 0x108acc90 ??_G?$TArray@UTNMFaceAtr@@@@UAEPAXI@Z // FUNCTION: SHH360 0x827a9dc8
// FUNCTION: SHH 0x108accd0 ??_G?$TArray@UTNMEdgeAtr@@@@UAEPAXI@Z // FUNCTION: SHH360 0x827aadf0
// FUNCTION: SHH 0x108acd10 ??_G?$TArray@U?$TArray@G@@@@UAEPAXI@Z // FUNCTION: SHH360 0x827a9e18
// FUNCTION: SHH 0x108acd50 ??_E?$TArray@UTNMArea@@@@UAEPAXI@Z // FUNCTION: SHH360 0x827b0290
// FUNCTION: SHH 0x108acd90 ??0TNMArea@@QAE@ABU0@@Z // FUNCTION: SHH360 0x827b1088
// FUNCTION: SHH 0x108aeaa0 ??4TNMArea@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x827b0fb0

// FUNCTION: SHH 0x108aa110 ?GetFaceAttribute@TNMArea@@QAEPAUTNMFaceAtr@@G@Z // FUNCTION: SHH360 0x827a7ae0
// FUNCTION: SHH 0x108aa610 ??0?$TBitField@$0EA@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x827a5ca8
// FUNCTION: SHH 0x108aa660 ??0?$TArray@UTBoundBox@@@@QAE@XZ // FUNCTION: SHH360 0x827a5ec8
// FUNCTION: SHH 0x108aa6e0 ??0?$TArray@UTNMFaceSector@@@@QAE@XZ // FUNCTION: SHH360 0x827a5f48
// FUNCTION: SHH 0x108aa760 ??1?$TArray@UTNMFaceSector@@@@UAE@XZ // The generated destructor differs in cleanup or unwind code. // FUNCTION: SHH360 0x827acf30
// FUNCTION: SHH 0x108aa860 ?OnHeapSwitch@?$TArray@UTNMFaceSector@@@@UAEXXZ // FUNCTION: SHH360 0x827a5fa0
// FUNCTION: SHH 0x108aa8a0 ?OnHeapReset@?$TArray@UTNMFaceSector@@@@UAEXXZ // The shared heap reset differs in destruction and restoration code. // FUNCTION: SHH360 0x827acfd0
// FUNCTION: SHH 0x108aa970 ??0?$TArray@UTNMEdge@@@@QAE@XZ // FUNCTION: SHH360 0x827a5fc8
// FUNCTION: SHH 0x108aa9f0 ??1?$TArray@UTNMEdge@@@@UAE@XZ // FUNCTION: SHH360 0x827a99f0
// FUNCTION: SHH 0x108aab00 ?OnHeapSwitch@?$TArray@UTNMEdge@@@@UAEXXZ // FUNCTION: SHH360 0x827a6020
// FUNCTION: SHH 0x108aab40 ?OnHeapReset@?$TArray@UTNMEdge@@@@UAEXXZ // FUNCTION: SHH360 0x827a9a68
// FUNCTION: SHH 0x108aac20 ??0?$TArray@UTNMFace@@@@QAE@XZ // FUNCTION: SHH360 0x827a6068
// FUNCTION: SHH 0x108aaca0 ??1?$TArray@UTNMFace@@@@UAE@XZ // FUNCTION: SHH360 0x827aaaa8
// FUNCTION: SHH 0x108aada0 ?OnHeapSwitch@?$TArray@UTNMFace@@@@UAEXXZ // FUNCTION: SHH360 0x827a60c0
// FUNCTION: SHH 0x108aade0 ?OnHeapReset@?$TArray@UTNMFace@@@@UAEXXZ // FUNCTION: SHH360 0x827aab50
// FUNCTION: SHH 0x108aaeb0 ??0?$TArray@UTNMFaceAtr@@@@QAE@XZ // FUNCTION: SHH360 0x827a5d20
// FUNCTION: SHH 0x108aaf30 ??1?$TArray@UTNMFaceAtr@@@@UAE@XZ // FUNCTION: SHH360 0x827a9ad0
// FUNCTION: SHH 0x108ab040 ??4?$TArray@UTNMFaceAtr@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion. // FUNCTION: SHH360 0x827aed08
// FUNCTION: SHH 0x108ab120 ?Clear@?$TArray@UTNMFaceAtr@@@@QAEXXZ // FUNCTION: SHH360 0x827a9b48
// FUNCTION: SHH 0x108ab1c0 ?OnHeapSwitch@?$TArray@UTNMFaceAtr@@@@UAEXXZ // FUNCTION: SHH360 0x827a5d78
// FUNCTION: SHH 0x108ab200 ?OnHeapReset@?$TArray@UTNMFaceAtr@@@@UAEXXZ // FUNCTION: SHH360 0x827a9b90
// FUNCTION: SHH 0x108ab2e0 ??0?$TArray@UTNMEdgeAtr@@@@QAE@XZ // FUNCTION: SHH360 0x827a5da0
// FUNCTION: SHH 0x108ab360 ??1?$TArray@UTNMEdgeAtr@@@@UAE@XZ // FUNCTION: SHH360 0x827aabe8
// FUNCTION: SHH 0x108ab460 ??4?$TArray@UTNMEdgeAtr@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion. // FUNCTION: SHH360 0x827aeda8
// FUNCTION: SHH 0x108ab540 ?Clear@?$TArray@UTNMEdgeAtr@@@@QAEXXZ // FUNCTION: SHH360 0x827aac88
// FUNCTION: SHH 0x108ab5d0 ?OnHeapSwitch@?$TArray@UTNMEdgeAtr@@@@UAEXXZ // FUNCTION: SHH360 0x827a5df8
// FUNCTION: SHH 0x108ab610 ?OnHeapReset@?$TArray@UTNMEdgeAtr@@@@UAEXXZ // FUNCTION: SHH360 0x827aad10
// FUNCTION: SHH 0x108ab6e0 ??0?$TArray@U?$TArray@G@@@@QAE@XZ // FUNCTION: SHH360 0x827a6228
// FUNCTION: SHH 0x108ab760 ??1?$TArray@U?$TArray@G@@@@UAE@XZ // FUNCTION: SHH360 0x827a9bf8
// FUNCTION: SHH 0x108ab890 ?OnHeapSwitch@?$TArray@U?$TArray@G@@@@UAEXXZ // FUNCTION: SHH360 0x827a6280
// FUNCTION: SHH 0x108ab8d0 ?OnHeapReset@?$TArray@U?$TArray@G@@@@UAEXXZ // FUNCTION: SHH360 0x827a9c98
// FUNCTION: SHH 0x108ab9d0 ??0?$TArray@UTNMArea@@@@QAE@XZ // FUNCTION: SHH360 0x827a5e20
// FUNCTION: SHH 0x108aba50 ??1?$TArray@UTNMArea@@@@UAE@XZ // FUNCTION: SHH360 0x827b0150
// FUNCTION: SHH 0x108abb50 ?OnHeapSwitch@?$TArray@UTNMArea@@@@UAEXXZ // FUNCTION: SHH360 0x827a5e78
// FUNCTION: SHH 0x108abb90 ?OnHeapReset@?$TArray@UTNMArea@@@@UAEXXZ // FUNCTION: SHH360 0x827b01f8
// FUNCTION: SHH 0x108abc60 ?Add@?$TArray@UTNMArea@@@@QAEHABUTNMArea@@@Z // FUNCTION: SHH360 0x827b1970
// FUNCTION: SHH 0x108abed0 ??$?6UTNMArea@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTNMArea@@@@@Z // FUNCTION: SHH360 0x827b1b10
// FUNCTION: SHH 0x108ac090 ?Binary_Serialize@TNMArea@@QAEXAAUTArchive@@@Z // FUNCTION: SHH360 0x827aec30
// FUNCTION: SHH 0x108ac160 ??$?6UTNMEdge@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTNMEdge@@@@@Z // FUNCTION: SHH360 0x827ad340
// FUNCTION: SHH 0x108ac290 ??0TNMEdge@@QAE@XZ // FUNCTION: SHH360 0x827a5758
// FUNCTION: SHH 0x108ac310 ?Binary_Serialize@TNMEdge@@QAEXAAUTArchive@@@Z // FUNCTION: SHH360 0x827a5790
// FUNCTION: SHH 0x108ac3e0 ??$?6UTNMFace@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTNMFace@@@@@Z // STUB: SHH360 0x827adf50
// FUNCTION: SHH 0x108ac590 ?Binary_Serialize@TNMFace@@QAEXAAUTArchive@@@Z // FUNCTION: SHH360 0x827a58b8
// FUNCTION: SHH 0x108ac670 ??$?6UTNMFaceAtr@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTNMFaceAtr@@@@@Z // FUNCTION: SHH360 0x827ae0a8
// FUNCTION: SHH 0x108ac7b0 ??0TNMFaceAtr@@QAE@XZ // FUNCTION: SHH360 0x827a7930
// FUNCTION: SHH 0x108ac8b0 ?Binary_Serialize@TNMFaceAtr@@QAEXAAUTArchive@@@Z // STUB: SHH360 0x827a79b0
// FUNCTION: SHH 0x108ac9a0 ??$?6UTNMEdgeAtr@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTNMEdgeAtr@@@@@Z // STUB: SHH360 0x827ae1f8
// FUNCTION: SHH 0x108acb40 ?Binary_Serialize@TNMEdgeAtr@@QAEXAAUTArchive@@@Z // STUB: SHH360 0x827a7880
// FUNCTION: SHH 0x108acf70 ??0?$TArray@UTBoundBox@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x827ad8c8
// FUNCTION: SHH 0x108ad040 ??0?$TArray@UTNMFaceSector@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x827b0f40
// FUNCTION: SHH 0x108ad110 ??0?$TArray@UTNMEdge@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x827ae4e8
// FUNCTION: SHH 0x108ad1e0 ?SetLength@?$TArray@UTNMEdge@@@@QAEXHABUTNMEdge@@@Z // FUNCTION: SHH360 0x827ac758
// FUNCTION: SHH 0x108ad310 ??0?$TArray@UTNMFace@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x827aee38
// FUNCTION: SHH 0x108ad3e0 ?SetLength@?$TArray@UTNMFace@@@@QAEXHABUTNMFace@@@Z // FUNCTION: SHH360 0x827ad938
// FUNCTION: SHH 0x108ad520 ??0?$TArray@UTNMFaceAtr@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x827aeea8
// FUNCTION: SHH 0x108ad5f0 ?Reset@?$TArray@UTNMFaceAtr@@@@QAEXXZ // FUNCTION: SHH360 0x827a9e98
// FUNCTION: SHH 0x108ad6c0 ?SetLength@?$TArray@UTNMFaceAtr@@@@QAEXHABUTNMFaceAtr@@@Z // FUNCTION: SHH360 0x827ad9f8
// FUNCTION: SHH 0x108ad800 ?Add@?$TArray@UTNMFaceAtr@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path. // FUNCTION: SHH360 0x827ae558
// FUNCTION: SHH 0x108ad890 ??0?$TArray@UTNMEdgeAtr@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x827aef18
// FUNCTION: SHH 0x108ad960 ?Reset@?$TArray@UTNMEdgeAtr@@@@QAEXXZ // FUNCTION: SHH360 0x827aae40
// FUNCTION: SHH 0x108ada20 ?SetLength@?$TArray@UTNMEdgeAtr@@@@QAEXHABUTNMEdgeAtr@@@Z // FUNCTION: SHH360 0x827adb10
// FUNCTION: SHH 0x108adb60 ?Add@?$TArray@UTNMEdgeAtr@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path. // FUNCTION: SHH360 0x827ae5c8
// FUNCTION: SHH 0x108adbf0 ??0?$TArray@U?$TArray@G@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x827b0dd8
// FUNCTION: SHH 0x108adcc0 ??$WriteArrayHeader@UTNMEdge@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTNMEdge@@@@@Z // FUNCTION: SHH360 0x827a6bf8
// FUNCTION: SHH 0x108add80 ??$WriteArrayHeader@UTNMFace@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTNMFace@@@@@Z // FUNCTION: SHH360 0x827a6cc0
// FUNCTION: SHH 0x108ade40 ??$WriteArrayHeader@UTNMFaceAtr@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTNMFaceAtr@@@@@Z // FUNCTION: SHH360 0x827a6d88
// FUNCTION: SHH 0x108adf00 ??$WriteArrayHeader@UTNMEdgeAtr@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTNMEdgeAtr@@@@@Z // FUNCTION: SHH360 0x827a6e50
// FUNCTION: SHH 0x108adfc0 ?SetLength@?$TArray@UTNMArea@@@@QAEXHABUTNMArea@@@Z // FUNCTION: SHH360 0x827b1a50
// FUNCTION: SHH 0x108ae110 ?Expand@?$TArray@UTNMArea@@@@AAEXH@Z // FUNCTION: SHH360 0x827b18c8
// FUNCTION: SHH 0x108ae1b0 ?MoveToNewBuffer@?$TArray@UTNMArea@@@@AAEXXZ // FUNCTION: SHH360 0x827b16e8
// FUNCTION: SHH 0x108ae230 ??$Destroy@PAUTNMArea@@@opt@@YAXPAUTNMArea@@0@Z // FUNCTION: SHH360 0x827aef88
// FUNCTION: SHH 0x108ae2b0 ??$WriteArrayHeader@UTNMArea@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTNMArea@@@@@Z // FUNCTION: SHH360 0x827a6fe0
// FUNCTION: SHH 0x108ae370 ?Add@?$TArray@UTBoundBox@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path. // FUNCTION: SHH360 0x827ac980
// FUNCTION: SHH 0x108ae400 ?Add@?$TArray@UTNMFaceSector@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path. // FUNCTION: SHH360 0x827b0e48
// FUNCTION: SHH 0x108ae490 ?Add@?$TArray@UTNMEdge@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path. // FUNCTION: SHH360 0x827adbd8
// FUNCTION: SHH 0x108ae520 ?Add@?$TArray@UTNMFace@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path. // FUNCTION: SHH360 0x827ae630
// FUNCTION: SHH 0x108ae5b0 ??$Add@PBUTNMFaceAtr@@@?$TArray@UTNMFaceAtr@@@@QAEXPBUTNMFaceAtr@@0@Z // FUNCTION: SHH360 0x827adc48
// FUNCTION: SHH 0x108ae5f0 ??$Add@PBUTNMEdgeAtr@@@?$TArray@UTNMEdgeAtr@@@@QAEXPBUTNMEdgeAtr@@0@Z // FUNCTION: SHH360 0x827adc88
// FUNCTION: SHH 0x108ae630 ?Add@?$TArray@U?$TArray@G@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path. // FUNCTION: SHH360 0x827b0ca0
// FUNCTION: SHH 0x108ae6c0 ?Erase@?$TArray@UTNMArea@@@@QAEXPAUTNMArea@@0@Z // FUNCTION: SHH360 0x827b1310
// FUNCTION: SHH 0x108ae7c0 ?SetAllocLength@?$TArray@UTNMArea@@@@QAEXH@Z // FUNCTION: SHH360 0x827b1788
// FUNCTION: SHH 0x108ae980 ?Allocate@?$TArray@UTNMArea@@@@CAPAUTNMArea@@H@Z // FUNCTION: SHH360 0x827a63f8
// FUNCTION: SHH 0x108ae9d0 ??$UninitializedCopy@PAUTNMArea@@PAU1@@opt@@YAXPAUTNMArea@@00@Z // FUNCTION: SHH360 0x827b1668
// FUNCTION: SHH 0x108aec00 ??4?$TArray@UTBoundBox@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x827acac8
// FUNCTION: SHH 0x108aece0 ??$Add@PBUTBoundBox@@@?$TArray@UTBoundBox@@@@QAEXPBUTBoundBox@@0@Z // FUNCTION: SHH360 0x827abc90
// FUNCTION: SHH 0x108aed20 ??4?$TArray@UTNMFaceSector@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion. // FUNCTION: SHH360 0x827b0eb0
// FUNCTION: SHH 0x108aee00 ??$Add@PBUTNMFaceSector@@@?$TArray@UTNMFaceSector@@@@QAEXPBUTNMFaceSector@@0@Z // FUNCTION: SHH360 0x827b0d08
// FUNCTION: SHH 0x108aee40 ??4?$TArray@UTNMEdge@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion. // FUNCTION: SHH360 0x827add18
// FUNCTION: SHH 0x108aef20 ??$Add@PBUTNMEdge@@@?$TArray@UTNMEdge@@@@QAEXPBUTNMEdge@@0@Z // FUNCTION: SHH360 0x827acb68
// FUNCTION: SHH 0x108aef60 ??4?$TArray@UTNMFace@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion. // FUNCTION: SHH360 0x827ae888
// FUNCTION: SHH 0x108af040 ??$Add@PBUTNMFace@@@?$TArray@UTNMFace@@@@QAEXPBUTNMFace@@0@Z // FUNCTION: SHH360 0x827addb8
// FUNCTION: SHH 0x108af080 ??4?$TArray@U?$TArray@G@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion. // FUNCTION: SHH360 0x827b0d48
// FUNCTION: SHH 0x108af160 ??$Add@PBU?$TArray@G@@@?$TArray@U?$TArray@G@@@@QAEXPBU?$TArray@G@@0@Z // FUNCTION: SHH360 0x827b0b28
// FUNCTION: SHH 0x108af1a0 ?Reset@?$TArray@UTNMFaceSector@@@@QAEXXZ // The shared reset differs in its destroy and free sequence. // FUNCTION: SHH360 0x827acbc0
// FUNCTION: SHH 0x108af260 ?Reset@?$TArray@UTNMEdge@@@@QAEXXZ // FUNCTION: SHH360 0x827a74c8
// FUNCTION: SHH 0x108af330 ?Reset@?$TArray@UTNMFace@@@@QAEXXZ // FUNCTION: SHH360 0x827aa468
// FUNCTION: SHH 0x108af3f0 ?Reset@?$TArray@U?$TArray@G@@@@QAEXXZ // FUNCTION: SHH360 0x827a7620
// FUNCTION: SHH 0x108af4e0 ??$MoveOpt@PAUTNMArea@@PAU1@@detail@opt@@YAXPAUTNMArea@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x827b1460

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x827a5648 ?Binary_Serialize@TNMFaceLocater@@QAAXAAUTArchive@@@Z
// FUNCTION: SHH360 0x827a5710 ?Set@TNMEdgeLocater@@QAAXEG@Z
// FUNCTION: SHH360 0x827a5720 ?GetEdgeIndex@TNMEdgeLocater@@QBAGXZ
// FUNCTION: SHH360 0x827a5728 ?GetAreaIndex@TNMEdgeLocater@@QBAEXZ
// FUNCTION: SHH360 0x827a5730 ?IsValid@TNMEdgeLocater@@QBA_NXZ
// FUNCTION: SHH360 0x827a5788 ?SetAtrIdx@TNMEdge@@QAAXG@Z
// FUNCTION: SHH360 0x827a5860 ??6@YAAAUTArchive@@AAU0@AAUTNMEdge@@@Z
// FUNCTION: SHH360 0x827a5898 ??1TNMFace@@QAA@XZ
// FUNCTION: SHH360 0x827a58a0 ?GetBlockerList@TNMFace@@QAAPAUTNMFaceBlockerList@@XZ
// FUNCTION: SHH360 0x827a58a8 ?SetAtrIdx@TNMFace@@QAAXG@Z
// FUNCTION: SHH360 0x827a58b0 ?GetAtrIdx@TNMFace@@QAAGXZ
// FUNCTION: SHH360 0x827a59b0 ??6@YAAAUTArchive@@AAU0@AAUTNMFace@@@Z
// FUNCTION: SHH360 0x827a59e8 ?SetAreaIdx@TNMArea@@QAAXE@Z
// FUNCTION: SHH360 0x827a5ca0 ??1TNMEdgeAtr@@QAA@XZ
// FUNCTION: SHH360 0x827a5cd8 ?Binary_Serialize@?$TBitField@$0EA@@@QAAXAAUTArchive@@@Z
// FUNCTION: SHH360 0x827a5d98 ?Length@?$TArray@UTNMFaceAtr@@@@QBAHXZ
// FUNCTION: SHH360 0x827a5e18 ?Length@?$TArray@UTNMEdgeAtr@@@@QBAHXZ
// FUNCTION: SHH360 0x827a5e98 ?IsPtrType@?$type_utils@UTNMFaceAtr@@@@SA_NXZ
// FUNCTION: SHH360 0x827a5ea0 ?IsInGlobalHeap@?$type_utils@UTNMFaceAtr@@@@SA_NABUTNMFaceAtr@@@Z
// FUNCTION: SHH360 0x827a5ea8 ?IsPtrType@?$type_utils@UTNMEdgeAtr@@@@SA_NXZ
// FUNCTION: SHH360 0x827a5eb0 ?IsInGlobalHeap@?$type_utils@UTNMEdgeAtr@@@@SA_NABUTNMEdgeAtr@@@Z
// FUNCTION: SHH360 0x827a5eb8 ?IsPtrType@?$type_utils@UTNMArea@@@@SA_NXZ
// FUNCTION: SHH360 0x827a5ec0 ?IsInGlobalHeap@?$type_utils@UTNMArea@@@@SA_NABUTNMArea@@@Z
// FUNCTION: SHH360 0x827a5f20 ?OnHeapSwitch@?$TArray@UTBoundBox@@@@UAAXXZ
// FUNCTION: SHH360 0x827a5f40 ?Begin@?$TArray@UTBoundBox@@@@QAAPAUTBoundBox@@XZ
// FUNCTION: SHH360 0x827a5fc0 ?Begin@?$TArray@UTNMFaceSector@@@@QAAPAUTNMFaceSector@@XZ
// FUNCTION: SHH360 0x827a6040 ?Begin@?$TArray@UTNMEdge@@@@QAAPAUTNMEdge@@XZ
// FUNCTION: SHH360 0x827a6048 ?End@?$TArray@UTNMEdge@@@@QAAPAUTNMEdge@@XZ
// FUNCTION: SHH360 0x827a60e0 ?Begin@?$TArray@UTNMFace@@@@QAAPAUTNMFace@@XZ
// FUNCTION: SHH360 0x827a60e8 ?End@?$TArray@UTNMFace@@@@QAAPAUTNMFace@@XZ
// FUNCTION: SHH360 0x827a6108 ?Begin@?$TArray@UTNMFaceAtr@@@@QAAPAUTNMFaceAtr@@XZ
// FUNCTION: SHH360 0x827a6110 ?Begin@?$TArray@UTNMFaceAtr@@@@QBAPBUTNMFaceAtr@@XZ
// FUNCTION: SHH360 0x827a6118 ?End@?$TArray@UTNMFaceAtr@@@@QAAPAUTNMFaceAtr@@XZ
// FUNCTION: SHH360 0x827a6138 ?End@?$TArray@UTNMFaceAtr@@@@QBAPBUTNMFaceAtr@@XZ
// FUNCTION: SHH360 0x827a6158 ?At@?$TArray@UTNMFaceAtr@@@@QAAAAUTNMFaceAtr@@H@Z
// FUNCTION: SHH360 0x827a61e8 ?Begin@?$TArray@UTNMEdgeAtr@@@@QAAPAUTNMEdgeAtr@@XZ
// FUNCTION: SHH360 0x827a61f0 ?Begin@?$TArray@UTNMEdgeAtr@@@@QBAPBUTNMEdgeAtr@@XZ
// FUNCTION: SHH360 0x827a61f8 ?End@?$TArray@UTNMEdgeAtr@@@@QAAPAUTNMEdgeAtr@@XZ
// FUNCTION: SHH360 0x827a6210 ?End@?$TArray@UTNMEdgeAtr@@@@QBAPBUTNMEdgeAtr@@XZ
// FUNCTION: SHH360 0x827a62a0 ?Begin@?$TArray@U?$TArray@G@@@@QAAPAU?$TArray@G@@XZ
// FUNCTION: SHH360 0x827a62a8 ?Begin@?$TArray@UTNMArea@@@@QAAPAUTNMArea@@XZ
// FUNCTION: SHH360 0x827a62b0 ?End@?$TArray@UTNMArea@@@@QAAPAUTNMArea@@XZ
// FUNCTION: SHH360 0x827a62d0 ??4?$TBitField@$0EA@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x827a62e8 ??$DestroyOpt@PAUTBoundBox@@@detail@opt@@YAXPAUTBoundBox@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x827a62f0 ?Length@?$TArray@UTNMFaceSector@@@@QBAHXZ
// FUNCTION: SHH360 0x827a62f8 ?Capacity@?$TArray@UTNMEdge@@@@QBAHXZ
// FUNCTION: SHH360 0x827a6300 ??$DestroyOpt@PAUTNMEdge@@@detail@opt@@YAXPAUTNMEdge@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827a6308 ?Capacity@?$TArray@UTNMFace@@@@QBAHXZ
// FUNCTION: SHH360 0x827a6310 ?Capacity@?$TArray@UTNMFaceAtr@@@@QBAHXZ
// FUNCTION: SHH360 0x827a6318 ?Allocate@?$TArray@UTNMFaceAtr@@@@CAPAUTNMFaceAtr@@H@Z
// FUNCTION: SHH360 0x827a6348 ??$DestroyOpt@PAUTNMFaceAtr@@@detail@opt@@YAXPAUTNMFaceAtr@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827a6350 ?Capacity@?$TArray@UTNMEdgeAtr@@@@QBAHXZ
// FUNCTION: SHH360 0x827a6358 ?Allocate@?$TArray@UTNMEdgeAtr@@@@CAPAUTNMEdgeAtr@@H@Z
// FUNCTION: SHH360 0x827a6380 ?Length@?$TArray@U?$TArray@G@@@@QBAHXZ
// FUNCTION: SHH360 0x827a6388 ??$DestroyOpt@PAU?$TArray@G@@@detail@opt@@YAXPAU?$TArray@G@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827a63e8 ?Capacity@?$TArray@UTIDString@@@@QBAHXZ
// FUNCTION: SHH360 0x827a63f0 ?Capacity@?$TArray@UTNMArea@@@@QBAHXZ
// FUNCTION: SHH360 0x827a6428 ??_GTNMFace@@QAAPAXI@Z
// FUNCTION: SHH360 0x827a6480 ??_GTNMEdgeAtr@@QAAPAXI@Z
// FUNCTION: SHH360 0x827a64d8 ?Begin@?$TArray@UTBoundBox@@@@QBAPBUTBoundBox@@XZ
// FUNCTION: SHH360 0x827a64e0 ?End@?$TArray@UTBoundBox@@@@QBAPBUTBoundBox@@XZ
// FUNCTION: SHH360 0x827a6500 ?Begin@?$TArray@UTNMFaceSector@@@@QBAPBUTNMFaceSector@@XZ
// FUNCTION: SHH360 0x827a6508 ?End@?$TArray@UTNMFaceSector@@@@QBAPBUTNMFaceSector@@XZ
// FUNCTION: SHH360 0x827a6520 ?Begin@?$TArray@UTNMEdge@@@@QBAPBUTNMEdge@@XZ
// FUNCTION: SHH360 0x827a6528 ?End@?$TArray@UTNMEdge@@@@QBAPBUTNMEdge@@XZ
// FUNCTION: SHH360 0x827a6548 ?Begin@?$TArray@UTNMFace@@@@QBAPBUTNMFace@@XZ
// FUNCTION: SHH360 0x827a6550 ?End@?$TArray@UTNMFace@@@@QBAPBUTNMFace@@XZ
// FUNCTION: SHH360 0x827a6570 ?Begin@?$TArray@U?$TArray@G@@@@QBAPBU?$TArray@G@@XZ
// FUNCTION: SHH360 0x827a6578 ?End@?$TArray@U?$TArray@G@@@@QBAPBU?$TArray@G@@XZ
// FUNCTION: SHH360 0x827a6590 ?Allocate@?$TArray@UTNMEdge@@@@CAPAUTNMEdge@@H@Z
// FUNCTION: SHH360 0x827a65c0 ?Allocate@?$TArray@UTNMFace@@@@CAPAUTNMFace@@H@Z
// FUNCTION: SHH360 0x827a65f0 ?IsPtrType@?$type_utils@UTBoundBox@@@@SA_NXZ
// FUNCTION: SHH360 0x827a65f8 ?IsInGlobalHeap@?$type_utils@UTBoundBox@@@@SA_NABUTBoundBox@@@Z
// FUNCTION: SHH360 0x827a6600 ?IsPtrType@?$type_utils@UTNMFaceSector@@@@SA_NXZ
// FUNCTION: SHH360 0x827a6608 ?IsInGlobalHeap@?$type_utils@UTNMFaceSector@@@@SA_NABUTNMFaceSector@@@Z
// FUNCTION: SHH360 0x827a6610 ?IsPtrType@?$type_utils@UTNMEdge@@@@SA_NXZ
// FUNCTION: SHH360 0x827a6618 ?IsInGlobalHeap@?$type_utils@UTNMEdge@@@@SA_NABUTNMEdge@@@Z
// FUNCTION: SHH360 0x827a6620 ?IsPtrType@?$type_utils@UTNMFace@@@@SA_NXZ
// FUNCTION: SHH360 0x827a6628 ?IsInGlobalHeap@?$type_utils@UTNMFace@@@@SA_NABUTNMFace@@@Z
// FUNCTION: SHH360 0x827a6630 ?IsPtrType@?$type_utils@U?$TArray@G@@@@SA_NXZ
// FUNCTION: SHH360 0x827a6638 ?IsInGlobalHeap@?$type_utils@U?$TArray@G@@@@SA_NABU?$TArray@G@@@Z
// FUNCTION: SHH360 0x827a6640 ?Allocate@?$TArray@UTBoundBox@@@@CAPAUTBoundBox@@H@Z
// FUNCTION: SHH360 0x827a6670 ?Allocate@?$TArray@UTNMFaceSector@@@@CAPAUTNMFaceSector@@H@Z
// FUNCTION: SHH360 0x827a6698 ?Allocate@?$TArray@U?$TArray@G@@@@CAPAU?$TArray@G@@H@Z
// FUNCTION: SHH360 0x827a66c0 ??$UninitializedCopyOpt@PAUTBoundBox@@PAU1@@detail@opt@@YAXPAUTBoundBox@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x827a6700 ??$MoveOpt@UTBoundBox@@@detail@opt@@YAXPAUTBoundBox@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x827a6728 ??$placement_new@UTNMEdge@@U1@@@YAPAUTNMEdge@@PAXABU0@@Z
// FUNCTION: SHH360 0x827a6760 ?Begin@?$TArray@G@@QBAPBGXZ
// FUNCTION: SHH360 0x827a6768 ?End@?$TArray@G@@QBAPBGXZ
// FUNCTION: SHH360 0x827a6780 ??8@YA_NABUTNMEdgeAtr@@0@Z
// FUNCTION: SHH360 0x827a67d8 ??8@YA_NABUTNMFaceAtr@@0@Z
// FUNCTION: SHH360 0x827a6980 ??0TNMFaceAtr@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x827a69e8 ??0TNMEdgeAtr@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x827a6a90 ??A?$TArray@UTNMFaceAtr@@@@QAAAAUTNMFaceAtr@@H@Z
// FUNCTION: SHH360 0x827a6a98 ?End@?$TArray@UTBoundBox@@@@QAAPAUTBoundBox@@XZ
// FUNCTION: SHH360 0x827a6ab8 ??$Destroy@PAUTBoundBox@@@opt@@YAXPAUTBoundBox@@0@Z
// FUNCTION: SHH360 0x827a6ac0 ?End@?$TArray@UTNMFaceSector@@@@QAAPAUTNMFaceSector@@XZ
// FUNCTION: SHH360 0x827a6ad8 ??$Destroy@PAUTNMEdge@@@opt@@YAXPAUTNMEdge@@0@Z
// FUNCTION: SHH360 0x827a6ae0 ??$Destroy@PAUTNMFaceAtr@@@opt@@YAXPAUTNMFaceAtr@@0@Z
// FUNCTION: SHH360 0x827a6ae8 ?End@?$TArray@U?$TArray@G@@@@QAAPAU?$TArray@G@@XZ
// FUNCTION: SHH360 0x827a6b00 ??$Destroy@PAU?$TArray@G@@@opt@@YAXPAU?$TArray@G@@0@Z
// FUNCTION: SHH360 0x827a6b30 ??$WriteArrayHeader@UTVector@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTVector@@@@@Z
// FUNCTION: SHH360 0x827a6f18 ??$WriteArrayHeader@UTIDString@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTIDString@@@@@Z
// FUNCTION: SHH360 0x827a70a8 ??0TNMFace@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x827a7150 ??4TNMFaceAtr@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x827a71b8 ??4TNMEdgeAtr@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x827a7210 ?Erase@?$TArray@UTNMEdge@@@@QAAXPAUTNMEdge@@0@Z
// FUNCTION: SHH360 0x827a72e8 ??$DestroyOpt@PAUTNMFace@@@detail@opt@@YAXPAUTNMFace@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827a7338 ??$DestroyOpt@PAUTNMEdgeAtr@@@detail@opt@@YAXPAUTNMEdgeAtr@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827a7388 ?Reset@?$TArray@UTBoundBox@@@@QAAXXZ
// FUNCTION: SHH360 0x827a73f0 ?Erase@?$TArray@UTBoundBox@@@@QAAXPAUTBoundBox@@0@Z
// FUNCTION: SHH360 0x827a7530 ??$placement_new@UTNMFaceAtr@@U1@@@YAPAUTNMFaceAtr@@PAXABU0@@Z
// FUNCTION: SHH360 0x827a75a8 ??$placement_new@UTNMEdgeAtr@@U1@@@YAPAUTNMEdgeAtr@@PAXABU0@@Z
// FUNCTION: SHH360 0x827a76b0 ??$UninitializedCopy@PAUTBoundBox@@PAU1@@opt@@YAXPAUTBoundBox@@00@Z
// FUNCTION: SHH360 0x827a76f8 ??$Move@PAUTBoundBox@@PAU1@@opt@@YAXPAUTBoundBox@@00@Z
// FUNCTION: SHH360 0x827a7720 ??$UninitializedCopyOpt@PAUTNMEdge@@PAU1@@detail@opt@@YAXPAUTNMEdge@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827a7768 ??$MoveOpt@PAUTNMEdge@@PAU1@@detail@opt@@YAXPAUTNMEdge@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827a77b0 ??$placement_new@UTNMFace@@U1@@@YAPAUTNMFace@@PAXABU0@@Z
// FUNCTION: SHH360 0x827a77c8 ?Reset@?$TArray@G@@QAAXXZ
// FUNCTION: SHH360 0x827a7830 ??0TNMEdgeAtr@@QAA@XZ
// FUNCTION: SHH360 0x827a78f8 ??6@YAAAUTArchive@@AAU0@AAUTNMEdgeAtr@@@Z
// FUNCTION: SHH360 0x827a7a40 ??6@YAAAUTArchive@@AAU0@AAUTNMFaceAtr@@@Z
// FUNCTION: SHH360 0x827a7a78 ?GetEdgeAttribute@TNMArea@@QAAPAUTNMEdgeAtr@@G@Z
// FUNCTION: SHH360 0x827a9910 ??1?$TArray@UTBoundBox@@@@UAA@XZ
// FUNCTION: SHH360 0x827a9988 ?OnHeapReset@?$TArray@UTBoundBox@@@@UAAXXZ
// FUNCTION: SHH360 0x827a9d28 ??_G?$TArray@UTBoundBox@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x827a9e68 ??$Destroy@PAUTNMFace@@@opt@@YAXPAUTNMFace@@0@Z
// FUNCTION: SHH360 0x827a9f00 ?Erase@?$TArray@UTNMFaceAtr@@@@QAAXPAUTNMFaceAtr@@0@Z
// FUNCTION: SHH360 0x827aa018 ??$Destroy@PAUTNMEdgeAtr@@@opt@@YAXPAUTNMEdgeAtr@@0@Z
// FUNCTION: SHH360 0x827aa048 ?Erase@?$TArray@UTNMFace@@@@QAAXPAUTNMFace@@0@Z
// FUNCTION: SHH360 0x827aa158 ??1TNMFaceSector@@QAA@XZ
// FUNCTION: SHH360 0x827aa160 ??$UninitializedCopyOpt@PAUTNMFaceAtr@@PAU1@@detail@opt@@YAXPAUTNMFaceAtr@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827aa1f8 ??$UninitializedCopyOpt@PAUTNMEdgeAtr@@PAU1@@detail@opt@@YAXPAUTNMEdgeAtr@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827aa260 ?SetAllocLength@?$TArray@UTBoundBox@@@@QAAXH@Z
// FUNCTION: SHH360 0x827aa3c8 ??$UninitializedCopy@PAUTNMEdge@@PAU1@@opt@@YAXPAUTNMEdge@@00@Z
// FUNCTION: SHH360 0x827aa418 ??$Move@PAUTNMEdge@@PAU1@@opt@@YAXPAUTNMEdge@@00@Z
// FUNCTION: SHH360 0x827aa500 ??$MoveOpt@PAUTNMFaceAtr@@PAU1@@detail@opt@@YAXPAUTNMFaceAtr@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827aa598 ??$MoveOpt@PAUTNMEdgeAtr@@PAU1@@detail@opt@@YAXPAUTNMEdgeAtr@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827aa620 ?Expand@?$TArray@UTBoundBox@@@@AAAXH@Z
// FUNCTION: SHH360 0x827aa6c8 ?MoveToNewBuffer@?$TArray@UTBoundBox@@@@AAAXXZ
// FUNCTION: SHH360 0x827aa780 ?MoveToNewBuffer@?$TArray@UTNMEdge@@@@AAAXXZ
// FUNCTION: SHH360 0x827aa840 ??$UninitializedCopyOpt@PAUTNMFace@@PAU1@@detail@opt@@YAXPAUTNMFace@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827aa928 ??$MoveOpt@PAUTNMFace@@PAU1@@detail@opt@@YAXPAUTNMFace@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827aaa28 ?Reserve@?$TArray@G@@QAAXH@Z
// FUNCTION: SHH360 0x827aaa40 ??0TNMBlockerObjectMgr@@QAA@XZ
// FUNCTION: SHH360 0x827aaed0 ?Erase@?$TArray@UTNMEdgeAtr@@@@QAAXPAUTNMEdgeAtr@@0@Z
// FUNCTION: SHH360 0x827aafb0 ??$UninitializedCopy@PAUTNMFaceAtr@@PAU1@@opt@@YAXPAUTNMFaceAtr@@00@Z
// FUNCTION: SHH360 0x827aafe0 ??$UninitializedCopy@PAUTNMEdgeAtr@@PAU1@@opt@@YAXPAUTNMEdgeAtr@@00@Z
// FUNCTION: SHH360 0x827ab010 ??_GTNMFaceSector@@QAAPAXI@Z
// FUNCTION: SHH360 0x827ab060 ?Reserve@?$TArray@UTBoundBox@@@@QAAXH@Z
// FUNCTION: SHH360 0x827ab078 ?SetAllocLength@?$TArray@UTNMEdge@@@@QAAXH@Z
// FUNCTION: SHH360 0x827ab210 ??$Move@PAUTNMFaceAtr@@PAU1@@opt@@YAXPAUTNMFaceAtr@@00@Z
// FUNCTION: SHH360 0x827ab240 ??$Move@PAUTNMEdgeAtr@@PAU1@@opt@@YAXPAUTNMEdgeAtr@@00@Z
// FUNCTION: SHH360 0x827ab270 ?Add@?$TArray@UTBoundBox@@@@QAAHABUTBoundBox@@@Z
// FUNCTION: SHH360 0x827ab390 ??$UninitializedCopy@PAUTNMFace@@PAU1@@opt@@YAXPAUTNMFace@@00@Z
// FUNCTION: SHH360 0x827ab3c0 ??$Move@PAUTNMFace@@PAU1@@opt@@YAXPAUTNMFace@@00@Z
// FUNCTION: SHH360 0x827ab3f0 ?MoveToNewBuffer@?$TArray@UTNMFace@@@@AAAXXZ
// FUNCTION: SHH360 0x827ab490 ??0TNavFlags@@QAA@XZ
// FUNCTION: SHH360 0x827ab678 ?SetLength@?$TArray@UTVector@@@@QAAXHABUTVector@@@Z
// FUNCTION: SHH360 0x827ab818 ?MoveToNewBuffer@?$TArray@UTNMFaceAtr@@@@AAAXXZ
// FUNCTION: SHH360 0x827ab8b8 ?MoveToNewBuffer@?$TArray@UTNMEdgeAtr@@@@AAAXXZ
// FUNCTION: SHH360 0x827ab948 ??$DestroyOpt@PAUTNMFaceSector@@@detail@opt@@YAXPAUTNMFaceSector@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827ab9d0 ?Expand@?$TArray@UTNMEdge@@@@AAAXH@Z
// FUNCTION: SHH360 0x827aba78 ?SetAllocLength@?$TArray@UTNMFaceAtr@@@@QAAXH@Z
// FUNCTION: SHH360 0x827abb98 ?SetAllocLength@?$TArray@UTNMEdgeAtr@@@@QAAXH@Z
// FUNCTION: SHH360 0x827abcd0 ?Reserve@?$TArray@UTNMEdge@@@@QAAXH@Z
// FUNCTION: SHH360 0x827abce8 ?SetAllocLength@?$TArray@UTNMFace@@@@QAAXH@Z
// FUNCTION: SHH360 0x827abe08 ?Add@?$TArray@UTNMEdge@@@@QAAHABUTNMEdge@@@Z
// FUNCTION: SHH360 0x827abf28 ??$Add@PBG@?$TArray@G@@QAAXPBG0@Z
// FUNCTION: SHH360 0x827ac4a8 ??$?6UTVector@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTVector@@@@@Z
// FUNCTION: SHH360 0x827ac728 ??$Destroy@PAUTNMFaceSector@@@opt@@YAXPAUTNMFaceSector@@0@Z
// FUNCTION: SHH360 0x827ac830 ?Expand@?$TArray@UTNMFaceAtr@@@@AAAXH@Z
// FUNCTION: SHH360 0x827ac8d8 ?Expand@?$TArray@UTNMEdgeAtr@@@@AAAXH@Z
// FUNCTION: SHH360 0x827ac9f0 ?Expand@?$TArray@UTNMFace@@@@AAAXH@Z
// FUNCTION: SHH360 0x827aca98 ?Reserve@?$TArray@UTNMFaceAtr@@@@QAAXH@Z
// FUNCTION: SHH360 0x827acab0 ?Reserve@?$TArray@UTNMEdgeAtr@@@@QAAXH@Z
// FUNCTION: SHH360 0x827acba8 ?Reserve@?$TArray@UTNMFace@@@@QAAXH@Z
// FUNCTION: SHH360 0x827acd30 ?Add@?$TArray@G@@QAAXABU1@@Z
// FUNCTION: SHH360 0x827ad060 ?Add@?$TArray@UTNMFaceAtr@@@@QAAHABUTNMFaceAtr@@@Z
// FUNCTION: SHH360 0x827ad258 ?Add@?$TArray@UTNMEdgeAtr@@@@QAAHABUTNMEdgeAtr@@@Z
// FUNCTION: SHH360 0x827ad4b0 ??$?6UTIDString@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTIDString@@@@@Z
// FUNCTION: SHH360 0x827adcc8 ??_GTNMArea@@QAAPAXI@Z
// FUNCTION: SHH360 0x827addf8 ??0?$TArray@G@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x827ade68 ??4?$TArray@G@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x827adef8 ??$placement_new@U?$TArray@G@@U1@@@YAPAU?$TArray@G@@PAXABU0@@Z
// FUNCTION: SHH360 0x827adf10 ?Binary_Serialize@TNavFlags@@QAAXAAUTArchive@@@Z
// FUNCTION: SHH360 0x827ae6a0 ??$DestroyOpt@PAUTNMArea@@@detail@opt@@YAXPAUTNMArea@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827ae928 ?Erase@?$TArray@U?$TArray@G@@@@QAAXPAU?$TArray@G@@0@Z
// FUNCTION: SHH360 0x827ae9f0 ??0TNMFaceSector@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x827aea60 ??4TNMFaceSector@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x827aea90 ??$UninitializedCopyOpt@PAU?$TArray@G@@PAU1@@detail@opt@@YAXPAU?$TArray@G@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827aeb48 ??$MoveOpt@PAU?$TArray@G@@PAU1@@detail@opt@@YAXPAU?$TArray@G@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827aec18 ??$placement_new@UTNMFaceSector@@U1@@@YAPAUTNMFaceSector@@PAXABU0@@Z
// FUNCTION: SHH360 0x827aecd0 ??6@YAAAUTArchive@@AAU0@AAUTNMArea@@@Z
// FUNCTION: SHH360 0x827aefb8 ?Erase@?$TArray@UTNMFaceSector@@@@QAAXPAUTNMFaceSector@@0@Z
// FUNCTION: SHH360 0x827af080 ??$UninitializedCopy@PAU?$TArray@G@@PAU1@@opt@@YAXPAU?$TArray@G@@00@Z
// FUNCTION: SHH360 0x827af0b0 ??$Move@PAU?$TArray@G@@PAU1@@opt@@YAXPAU?$TArray@G@@00@Z
// FUNCTION: SHH360 0x827af0e0 ??$UninitializedCopyOpt@PAUTNMFaceSector@@PAU1@@detail@opt@@YAXPAUTNMFaceSector@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827af198 ??$MoveOpt@PAUTNMFaceSector@@PAU1@@detail@opt@@YAXPAUTNMFaceSector@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827b02e0 ?SetAllocLength@?$TArray@U?$TArray@G@@@@QAAXH@Z
// FUNCTION: SHH360 0x827b03d8 ??$UninitializedCopy@PAUTNMFaceSector@@PAU1@@opt@@YAXPAUTNMFaceSector@@00@Z
// FUNCTION: SHH360 0x827b0408 ??$Move@PAUTNMFaceSector@@PAU1@@opt@@YAXPAUTNMFaceSector@@00@Z
// FUNCTION: SHH360 0x827b0438 ?Expand@?$TArray@U?$TArray@G@@@@AAAXH@Z
// FUNCTION: SHH360 0x827b04e0 ?MoveToNewBuffer@?$TArray@U?$TArray@G@@@@AAAXXZ
// FUNCTION: SHH360 0x827b0718 ?Reserve@?$TArray@U?$TArray@G@@@@QAAXH@Z
// FUNCTION: SHH360 0x827b0730 ?SetAllocLength@?$TArray@UTNMFaceSector@@@@QAAXH@Z
// FUNCTION: SHH360 0x827b0828 ?Add@?$TArray@U?$TArray@G@@@@QAAHABU?$TArray@G@@@Z
// FUNCTION: SHH360 0x827b08f8 ?Expand@?$TArray@UTNMFaceSector@@@@AAAXH@Z
// FUNCTION: SHH360 0x827b09a0 ?MoveToNewBuffer@?$TArray@UTNMFaceSector@@@@AAAXXZ
// FUNCTION: SHH360 0x827b0a30 ??_GTNavMesh@@QAAPAXI@Z
// FUNCTION: SHH360 0x827b0b10 ?Reserve@?$TArray@UTNMFaceSector@@@@QAAXH@Z
// FUNCTION: SHH360 0x827b0b68 ?Add@?$TArray@UTNMFaceSector@@@@QAAHABUTNMFaceSector@@@Z
// FUNCTION: SHH360 0x827b13f8 ??$placement_new@UTNMArea@@U1@@@YAPAUTNMArea@@PAXABU0@@Z
// FUNCTION: SHH360 0x827b1410 ??$UninitializedCopyOpt@PAUTNMArea@@PAU1@@detail@opt@@YAXPAUTNMArea@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827b16b8 ??$Move@PAUTNMArea@@PAU1@@opt@@YAXPAUTNMArea@@00@Z

// FUNCTION: SHH360 0x832df630 static ??__FdFaceIdxList@?1??GetNearestFace@TNavMesh@@QAAXABUTVector@@AAUTNMFaceLocater@@AAM0_N@Z@YAXXZ
