// include: c:\slayer\PC
#include "AINavMeshFloodFiller.h"
#include "StdDynArray.hpp"
#include "AIAStarBase.hpp"
#include "AIAStarNavMesh.h"
#include "AIAStarNavMeshFace.h"
#include "StdMap.h"
#include "StdTimer.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"
#include <float.h>

// GLOBAL: SHH 0x11a9dcb8
TAIAStarNavMesh* TAINavMeshFloodFiller::s_pAStar = 0;
// GLOBAL: SHH 0x11a9dcbc
TAIAStarGoalNavMesh* TAINavMeshFloodFiller::s_pAStarGoal = 0;
// GLOBAL: SHH 0x11a9dcc0
TAIAStarMapNavMesh* TAINavMeshFloodFiller::s_pAStarMap = 0;
// GLOBAL: SHH 0x11a9dcc4
TAIAStarStorageNavMesh* TAINavMeshFloodFiller::s_pAStarStorage = 0;

// GLOBAL: SHH 0x11a9dcc8
TAIAStarNavMeshFace* TAINavMeshFaceFloodFiller::s_pAStar = 0;
// GLOBAL: SHH 0x11a9dccc
TAIAStarGoalNavMeshFace* TAINavMeshFaceFloodFiller::s_pAStarGoal = 0;
// GLOBAL: SHH 0x11a9dcd0
TAIAStarMapNavMeshFace* TAINavMeshFaceFloodFiller::s_pAStarMap = 0;
// GLOBAL: SHH 0x11a9dcd4
TAIAStarStorageNavMeshFace* TAINavMeshFaceFloodFiller::s_pAStarStorage = 0;















TAINavMeshFloodFiller::TAINavMeshFloodFiller() // FUNCTION: SHH 0x106a4af0 // FUNCTION: SHH360 0x82645288
{

}

TAINavMeshFloodFiller::~TAINavMeshFloodFiller() // FUNCTION: SHH 0x106a4b00 // FUNCTION: SHH360 0x82645290
{

}

void TAINavMeshFloodFiller::OnMapUnload() // FUNCTION: SHH 0x106a4b10 // FUNCTION: SHH360 0x82645298
{
	delete s_pAStarStorage;
	delete s_pAStarMap;
	delete s_pAStarGoal;
	delete s_pAStar;

	s_pAStarStorage = 0;
	s_pAStarMap = 0;
	s_pAStarGoal = 0;
	s_pAStar = 0;
}

void TAINavMeshFloodFiller::Create() // FUNCTION: SHH 0x106a4c00 // FUNCTION: SHH360 0x826468f8
{
	if (!s_pAStar)
	{
		s_pAStar = new TAIAStarNavMesh;
		s_pAStarGoal = new TAIAStarGoalNavMesh;
		s_pAStarMap = new TAIAStarMapNavMesh;
		s_pAStarStorage = new TAIAStarStorageNavMesh;
		s_pAStarMap->SetAStar(s_pAStar);
	}
}










TAIAStarNodeNavMesh* TAINavMeshFloodFiller::FloodFill(const TVector& vStartPos, float fRadius) // FUNCTION: SHH 0x106a4db0 // FUNCTION: SHH360 0x82647970
{
	int startNode = GetClosestNode(vStartPos);
	if (startNode == -1)
	{
		return 0;
	}

	PrepareForAStar(startNode, fRadius);
	if (s_pAStarMap->GetStartNode() != (unsigned int)-1)
	{
		s_pAStar->RunAStar(0);
	}

	return s_pAStarStorage->GetClosedListHead();
}










void TAINavMeshFloodFiller::PrepareForAStar(int startNode, float fRadius) // FUNCTION: SHH 0x106a4e20 // FUNCTION: SHH360 0x82646a40
{




	s_pAStarMap->UpdatePathData(false);



	s_pAStarMap->SetPathType(PATHTYPE_Standard);
	s_pAStarStorage->SetMap(s_pAStarMap);
	s_pAStarGoal->Initialize(s_pAStarMap);
	s_pAStarGoal->SetFloodDistance(fRadius);
	s_pAStarMap->SetGoal(s_pAStarGoal);
	s_pAStarMap->SetStartNode(startNode);









	s_pAStar->InitAStar(s_pAStarMap, s_pAStarGoal, s_pAStarStorage);
	s_pAStar->SetAStarSource(startNode);
}











int TAINavMeshFloodFiller::GetClosestNode(const TVector& vPos) // FUNCTION: SHH 0x106a4f00 // FUNCTION: SHH360 0x82646b00
{
	unsigned int i = 0;
	float fBestDistSq = FLT_MAX;
	TNMFaceLocater nearestFace;
	TArray<unsigned int> dPathNodeIndices;
	int iBestNode = -1;
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TArray<TNM_PathNode>& dNodeList = TNMPathNodeManager::GetPathNodeList();
	float fNearestDist;






	pNavMesh->GetNearestFace(vPos, nearestFace, fNearestDist, TVector::UNITY, false);
	TNMPathNodeManager::GetPathNodeIdx(nearestFace, dPathNodeIndices);



	for (i = 0; i < (unsigned int)dPathNodeIndices.Length(); ++i)
	{
		float fDistSq = (dNodeList[dPathNodeIndices[i]].m_vLocation - vPos).LengthSquared();
		if (fDistSq < fBestDistSq)
		{
			fBestDistSq = fDistSq;
			iBestNode = dPathNodeIndices.At(i);
		}
	}



	return iBestNode;
}




















TAINavMeshFaceFloodFiller::TAINavMeshFaceFloodFiller() // FUNCTION: SHH 0x106a5140 // FUNCTION: SHH360 0x826479f8
{
	if (!s_pAStar)
	{
		s_pAStar = new TAIAStarNavMeshFace;
		s_pAStarGoal = new TAIAStarGoalNavMeshFace;
		s_pAStarMap = new TAIAStarMapNavMeshFace;
		s_pAStarStorage = new TAIAStarStorageNavMeshFace;
	}
}

TAINavMeshFaceFloodFiller::~TAINavMeshFaceFloodFiller() // FUNCTION: SHH 0x106a52c0 // FUNCTION: SHH360 0x82645350
{

}

void TAINavMeshFaceFloodFiller::OnMapUnload() // FUNCTION: SHH 0x106a52d0 // FUNCTION: SHH360 0x82646288
{
	s_pAStar->Reset();
	s_pAStarGoal->Reset();
	s_pAStarStorage->ResetAStarStorage();
	s_pAStarMap->Reset();
}

void TAINavMeshFaceFloodFiller::Create() // FUNCTION: SHH 0x106a5310 // FUNCTION: SHH360 0x82647b10
{
	if (!s_pAStar)
		s_pAStar = new TAIAStarNavMeshFace;

	if (!s_pAStarGoal)
		s_pAStarGoal = new TAIAStarGoalNavMeshFace;

	if (!s_pAStarMap)
		s_pAStarMap = new TAIAStarMapNavMeshFace;

	if (!s_pAStarStorage)
		s_pAStarStorage = new TAIAStarStorageNavMeshFace;
}

void TAINavMeshFaceFloodFiller::MapSetCallback(void (*pCallback)(TAIAStarNodeNavMeshFace*, void*), void* pData) // FUNCTION: SHH 0x106a54a0 // FUNCTION: SHH360 0x82645358
{
	s_pAStarMap->SetNodeCallback(pCallback, pData);
}

void TAINavMeshFaceFloodFiller::MapSetObject(IObject* pObj) // FUNCTION: SHH 0x106a54d0 // FUNCTION: SHH360 0x82645370
{
	s_pAStarMap->SetObj(pObj);
}

void TAINavMeshFaceFloodFiller::MapSetNeighborCallback(TAIAStarGetNeighborCallback* pCallback) // FUNCTION: SHH 0x106a54f0 // FUNCTION: SHH360 0x82645380
{
	s_pAStarMap->SetNeighborCallback(pCallback);
}











TAIAStarNodeNavMeshFace* TAINavMeshFaceFloodFiller::FloodFill(const TVector& vStartPos, float fRadius) // FUNCTION: SHH 0x106a5510 // STUB: SHH360 0x82647c48
{
	Create();

	int startNode = GetClosestNode(vStartPos);
	if (startNode == -1)
	{
		return 0;
	}

	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_NavMeshFloodFill_Prepare2");
	PrepareForAStar(startNode, fRadius);
	if (s_pAStarMap->GetStartNode() != (unsigned int)-1)
	{
		s_pAStar->RunAStar(0);
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);

	return s_pAStarStorage->GetClosedListHead();
}










TAIAStarNodeNavMeshFace* TAINavMeshFaceFloodFiller::FloodFill(const TNMFaceLocater& areaface, float fRadius) // FUNCTION: SHH 0x106a55b0 // STUB: SHH360 0x82647d08
{
	int startNode = s_pAStarMap->FaceLocaterToNodeID(areaface);
	if (startNode == -1)
	{
		return 0;
	}

	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_NavMeshFloodFill_Prepare3");
	PrepareForAStar(startNode, fRadius);
	if (s_pAStarMap->GetStartNode() != (unsigned int)-1)
	{
		s_pAStar->RunAStar(0);
	}

	TTimerManager::PopTimer(__FILE__, __LINE__);

	return s_pAStarStorage->GetClosedListHead();
}











void TAINavMeshFaceFloodFiller::PrepareForAStar(int startNode, float fRadius) // FUNCTION: SHH 0x106a5650 // FUNCTION: SHH360 0x82646300
{




	s_pAStarMap->UpdatePathData(false);



	s_pAStarMap->SetPathType(PATHTYPE_Standard);
	s_pAStarStorage->SetMap(s_pAStarMap);
	s_pAStarGoal->Initialize(s_pAStarMap);
	s_pAStarGoal->SetFloodDistance(fRadius);
	s_pAStarMap->SetGoal(s_pAStarGoal);
	s_pAStarMap->SetStartNode(startNode);









	s_pAStar->InitAStar(s_pAStarMap, s_pAStarGoal, s_pAStarStorage);
	s_pAStar->SetAStarSource(s_pAStarMap->GetStartNode());
}











int TAINavMeshFaceFloodFiller::GetClosestNode(const TVector& vPos) // FUNCTION: SHH 0x106a5740 // FUNCTION: SHH360 0x82646d70
{
	unsigned int i = 0; // original unused local (copy-pasted from TAINavMeshFloodFiller::GetClosestNode)
	float fBestDistSq = FLT_MAX; // original unused local
	TNMFaceLocater faceLocater;
	TArray<unsigned int> dPathNodeIndices; // original unused local
	int nodeId = -1; // original unused local
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	float fNearestDist;







	pNavMesh->GetNearestFace(vPos, faceLocater, fNearestDist, TVector::UNITY, false);

	return s_pAStarMap->FaceLocaterToNodeID(faceLocater);
}

// FUNCTION: SHH 0x106a6a30 ??0?$TArray@PAUTAIAStarNodeNavMeshFace@@@@QAE@XZ // FUNCTION: SHH360 0x82645570
// FUNCTION: SHH 0x106a6ab0 ??1?$TArray@PAUTAIAStarNodeNavMeshFace@@@@UAE@XZ // FUNCTION: SHH360 0x826464d8
// FUNCTION: SHH 0x106a6ba0 ?OnHeapSwitch@?$TArray@PAUTAIAStarNodeNavMeshFace@@@@UAEXXZ // FUNCTION: SHH360 0x826455c8
// FUNCTION: SHH 0x106a6be0 ?OnHeapReset@?$TArray@PAUTAIAStarNodeNavMeshFace@@@@UAEXXZ // FUNCTION: SHH360 0x82646550
// FUNCTION: SHH 0x106a7720 ??_E?$TArray@PAUTAIAStarNodeNavMeshFace@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826466c8

template TArray<TAIAStarNodeNavMeshFace*>::TArray();
template TArray<TAIAStarNodeNavMeshFace*>::~TArray();
template void TArray<TAIAStarNodeNavMeshFace*>::OnHeapSwitch();
template void TArray<TAIAStarNodeNavMeshFace*>::OnHeapReset();

// FUNCTION: SHH 0x106a5cc0 ??1?$TMap@PAUTAIAStarNodeNavMeshFace@@H@@QAE@XZ // FUNCTION: SHH360 0x826468c0
template TMap<TAIAStarNodeNavMeshFace*, int>::~TMap();

// FUNCTION: SHH 0x106a5e00 ?RenderDebug@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEXXZ // FUNCTION: SHH360 0x826453f0
template void TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::RenderDebug();
// FUNCTION: SHH 0x106a5e10 ?DebugText@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEXAAUTString@@@Z // FUNCTION: SHH360 0x826453f8
template void TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::DebugText(TString&);
// FUNCTION: SHH 0x106a5e20 ?RenderDebug@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEXXZ // FUNCTION: SHH360 0x82645648
template void TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::RenderDebug();
// FUNCTION: SHH 0x106a5e30 ?DebugText@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEXAAUTString@@@Z // FUNCTION: SHH360 0x82645650
template void TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::DebugText(TString&);
// FUNCTION: SHH 0x106a5e40 ??0?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAE@XZ // FUNCTION: SHH360 0x82645ce0
template TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::TAIAStarStorageLinkedList();
// FUNCTION: SHH 0x106a5eb0 ??1?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAE@XZ // FUNCTION: SHH360 0x826463d0
template TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::~TAIAStarStorageLinkedList();
// FUNCTION: SHH 0x106a5f20 ?CreateAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAEPAUTAIAStarNodeNavMesh@@I@Z // FUNCTION: SHH360 0x82645d08
template TAIAStarNodeNavMesh* TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::CreateAStarNode(unsigned int);
// FUNCTION: SHH 0x106a5f40 ?DestroyAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAEXPAUTAIAStarNodeNavMesh@@@Z // FUNCTION: SHH360 0x82645d10
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::DestroyAStarNode(TAIAStarNodeNavMesh*);
// FUNCTION: SHH 0x106a5f50 ??0?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAE@XZ // FUNCTION: SHH360 0x82645390
template TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::TAStarBase();
// FUNCTION: SHH 0x106a6010 ??1?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAE@XZ // FUNCTION: SHH360 0x82645400
template TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::~TAStarBase();
// FUNCTION: SHH 0x106a6080 ?InitAStar@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXPAUTAIAStarMapNavMesh@@PAUTAIAStarGoalNavMesh@@PAUTAIAStarStorageNavMesh@@@Z // FUNCTION: SHH360 0x82645448
template void TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::InitAStar(TAIAStarMapNavMesh*, TAIAStarGoalNavMesh*, TAIAStarStorageNavMesh*);
// FUNCTION: SHH 0x106a6270 ?SetAStarSource@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXI@Z // FUNCTION: SHH360 0x82646430
template void TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::SetAStarSource(unsigned int);
// FUNCTION: SHH 0x106a62a0 ?RunAStar@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXPAUTAI@@@Z // FUNCTION: SHH360 0x82646e98
template void TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::RunAStar(TAI*);
// FUNCTION: SHH 0x106a68d0 ??0?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAE@XZ // FUNCTION: SHH360 0x82645d18
template TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::TAIAStarStorageLinkedList();
// FUNCTION: SHH 0x106a6940 ??1?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAE@XZ // FUNCTION: SHH360 0x82646478
template TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::~TAIAStarStorageLinkedList();
// FUNCTION: SHH 0x106a69b0 ?CreateAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAEPAUTAIAStarNodeNavMeshFace@@I@Z // FUNCTION: SHH360 0x82645d40
template TAIAStarNodeNavMeshFace* TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::CreateAStarNode(unsigned int);
// FUNCTION: SHH 0x106a69d0 ?DestroyAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAEXPAUTAIAStarNodeNavMeshFace@@@Z // FUNCTION: SHH360 0x82645d48
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::DestroyAStarNode(TAIAStarNodeNavMeshFace*);
// FUNCTION: SHH 0x106a69e0 ?ResetAStarStorage@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXXZ // FUNCTION: SHH360 0x82645d50
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::ResetAStarStorage();
// FUNCTION: SHH 0x106a6ca0 ??0?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAE@XZ // FUNCTION: SHH360 0x826455e8
template TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::TAStarBase();
// FUNCTION: SHH 0x106a6d60 ??1?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAE@XZ // FUNCTION: SHH360 0x82645658
template TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::~TAStarBase();
// FUNCTION: SHH 0x106a6dd0 ?InitAStar@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXPAUTAIAStarMapNavMeshFace@@PAUTAIAStarGoalNavMeshFace@@PAUTAIAStarStorageNavMeshFace@@@Z // FUNCTION: SHH360 0x826456a0
template void TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::InitAStar(TAIAStarMapNavMeshFace*, TAIAStarGoalNavMeshFace*, TAIAStarStorageNavMeshFace*);
// FUNCTION: SHH 0x106a6fc0 ?SetAStarSource@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXI@Z // FUNCTION: SHH360 0x82645d98
template void TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::SetAStarSource(unsigned int);
// FUNCTION: SHH 0x106a6ff0 ?RunAStar@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXPAUTAI@@@Z // FUNCTION: SHH360 0x82647310
template void TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::RunAStar(TAI*);
// FUNCTION: SHH 0x106a7620 ??_E?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826465b8
// FUNCTION: SHH 0x106a7660 ??1?$TAIAStarStorageBase@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAE@XZ // FUNCTION: SHH360 0x826457d8
// FUNCTION: SHH 0x106a7680 ??_E?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826457e8
// FUNCTION: SHH 0x106a76c0 ??_E?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82646640
// FUNCTION: SHH 0x106a7700 ??1?$TAIAStarStorageBase@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAE@XZ // FUNCTION: SHH360 0x82645860
// FUNCTION: SHH 0x106a7760 ??_E?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82645870
// FUNCTION: SHH 0x106a77a0 ??_E?$TAIAStarStorageBase@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826458d8
// FUNCTION: SHH 0x106a77e0 ??_E?$TAIAStarStorageBase@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82645920
// FUNCTION: SHH 0x106a7820 ?ResetAStarStorage@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXXZ // FUNCTION: SHH360 0x82645de0
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::ResetAStarStorage();
// FUNCTION: SHH 0x106a7870 ?AddToOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@PAUTAIAStarMapNavMesh@@@Z // FUNCTION: SHH360 0x82645e28
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::AddToOpenList(TAIAStarNodeNavMesh*, TAIAStarMapNavMesh*);
// FUNCTION: SHH 0x106a78f0 ?AddToClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@PAUTAIAStarMapNavMesh@@@Z // FUNCTION: SHH360 0x82645ea0
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::AddToClosedList(TAIAStarNodeNavMesh*, TAIAStarMapNavMesh*);
// FUNCTION: SHH 0x106a7950 ?RemoveFromClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@@Z // FUNCTION: SHH360 0x82645ee0
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::RemoveFromClosedList(TAIAStarNodeNavMesh*);
// FUNCTION: SHH 0x106a7990 ?FindInOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEPAUTAIAStarNodeNavMesh@@I@Z // FUNCTION: SHH360 0x82645f30
template TAIAStarNodeNavMesh* TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::FindInOpenList(unsigned int);
// FUNCTION: SHH 0x106a79c0 ?FindInClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEPAUTAIAStarNodeNavMesh@@I@Z // FUNCTION: SHH360 0x82645f60
template TAIAStarNodeNavMesh* TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::FindInClosedList(unsigned int);
// FUNCTION: SHH 0x106a79f0 ?RemoveCheapestOpenNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEPAUTAIAStarNodeNavMesh@@XZ // FUNCTION: SHH360 0x82646718
template TAIAStarNodeNavMesh* TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::RemoveCheapestOpenNode();
// FUNCTION: SHH 0x106a7a80 ?AddToOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@PAUTAIAStarMapNavMeshFace@@@Z // FUNCTION: SHH360 0x82645f90
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::AddToOpenList(TAIAStarNodeNavMeshFace*, TAIAStarMapNavMeshFace*);
// FUNCTION: SHH 0x106a7b00 ?AddToClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@PAUTAIAStarMapNavMeshFace@@@Z // FUNCTION: SHH360 0x82646008
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::AddToClosedList(TAIAStarNodeNavMeshFace*, TAIAStarMapNavMeshFace*);
// FUNCTION: SHH 0x106a7b60 ?RemoveFromClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@@Z // FUNCTION: SHH360 0x82646048
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::RemoveFromClosedList(TAIAStarNodeNavMeshFace*);
// FUNCTION: SHH 0x106a7ba0 ?FindInOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEPAUTAIAStarNodeNavMeshFace@@I@Z // FUNCTION: SHH360 0x82646098
template TAIAStarNodeNavMeshFace* TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::FindInOpenList(unsigned int);
// FUNCTION: SHH 0x106a7bd0 ?FindInClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEPAUTAIAStarNodeNavMeshFace@@I@Z // FUNCTION: SHH360 0x826460c8
template TAIAStarNodeNavMeshFace* TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::FindInClosedList(unsigned int);
// FUNCTION: SHH 0x106a7c00 ?RemoveCheapestOpenNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEPAUTAIAStarNodeNavMeshFace@@XZ // FUNCTION: SHH360 0x826467a8
template TAIAStarNodeNavMeshFace* TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::RemoveCheapestOpenNode();
// FUNCTION: SHH 0x106a7c90 ?ClearList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@IAEXAAPAUTAIAStarNodeNavMeshFace@@@Z // FUNCTION: SHH360 0x82645968
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::ClearList(TAIAStarNodeNavMeshFace*&);
// FUNCTION: SHH 0x106a7d00 ?RemoveFromOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@@Z // FUNCTION: SHH360 0x82646118
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::RemoveFromOpenList(TAIAStarNodeNavMesh*);
// FUNCTION: SHH 0x106a7d40 ?ClearList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@IAEXAAPAUTAIAStarNodeNavMesh@@@Z // FUNCTION: SHH360 0x826459d8
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::ClearList(TAIAStarNodeNavMesh*&);
// FUNCTION: SHH 0x106a7db0 ?AddToList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@IAEXAAPAUTAIAStarNodeNavMesh@@PAU2@@Z // FUNCTION: SHH360 0x82645a40
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::AddToList(TAIAStarNodeNavMesh*&, TAIAStarNodeNavMesh*);
// FUNCTION: SHH 0x106a7df0 ?RemoveFromList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@IAEXAAPAUTAIAStarNodeNavMesh@@PAU2@@Z // FUNCTION: SHH360 0x82645a60
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::RemoveFromList(TAIAStarNodeNavMesh*&, TAIAStarNodeNavMesh*);
// FUNCTION: SHH 0x106a7e70 ?FindInList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@IAEPAUTAIAStarNodeNavMesh@@PAU2@I@Z // FUNCTION: SHH360 0x82645aa8
template TAIAStarNodeNavMesh* TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::FindInList(TAIAStarNodeNavMesh*, unsigned int);
// FUNCTION: SHH 0x106a7ec0 ?RemoveFromOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@@Z // FUNCTION: SHH360 0x82646168
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::RemoveFromOpenList(TAIAStarNodeNavMeshFace*);
// FUNCTION: SHH 0x106a7f00 ?AddToList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@IAEXAAPAUTAIAStarNodeNavMeshFace@@PAU2@@Z // FUNCTION: SHH360 0x82645ad8
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::AddToList(TAIAStarNodeNavMeshFace*&, TAIAStarNodeNavMeshFace*);
// FUNCTION: SHH 0x106a7f40 ?RemoveFromList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@IAEXAAPAUTAIAStarNodeNavMeshFace@@PAU2@@Z // FUNCTION: SHH360 0x82645af8
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::RemoveFromList(TAIAStarNodeNavMeshFace*&, TAIAStarNodeNavMeshFace*);
// FUNCTION: SHH 0x106a7fc0 ?FindInList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@IAEPAUTAIAStarNodeNavMeshFace@@PAU2@I@Z // FUNCTION: SHH360 0x82645b40
template TAIAStarNodeNavMeshFace* TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::FindInList(TAIAStarNodeNavMeshFace*, unsigned int);

// FUNCTION: SHH 0x106a5b30 ??_ETAIAStarStorageNavMesh@@UAEPAXI@Z // FUNCTION: SHH360 0x82647788
// FUNCTION: SHH 0x106a5b70 ??_ETAIAStarNavMesh@@UAEPAXI@Z // FUNCTION: SHH360 0x826461b8
// FUNCTION: SHH 0x106a5c80 ??_ETAIAStarStorageNavMeshFace@@UAEPAXI@Z // FUNCTION: SHH360 0x82647920
// FUNCTION: SHH 0x106a5d20 ??1TAIAStarStorageNavMeshFace@@UAE@XZ // FUNCTION: SHH360 0x82647898
// FUNCTION: SHH 0x106a5dc0 ??_GTAIAStarNavMeshFace@@UAEPAXI@Z // FUNCTION: SHH360 0x82646220

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x826451c8 ?SetFloodDistance@TAIAStarGoalNavMesh@@QAAXM@Z
// FUNCTION: SHH360 0x826451d8 ?IsAStarNodePassable@TAIAStarGoalNavMesh@@QAA_NI@Z
// FUNCTION: SHH360 0x826451e0 ?Initialize@TAIAStarGoalNavMesh@@QAAXPAX@Z
// FUNCTION: SHH360 0x826451e8 ?SetMap@TAIAStarStorageNavMesh@@QAAXPAUTAIAStarMapNavMesh@@@Z
// FUNCTION: SHH360 0x826451f0 ?SetupPotentialNeighbor@TAIAStarMapNavMesh@@QAAXPAUTAIAStarNodeNavMesh@@0@Z
// FUNCTION: SHH360 0x826451f8 ?SetAStar@TAIAStarMapNavMesh@@QAAXPAX@Z
// FUNCTION: SHH360 0x82645200 ?SetPathType@TAIAStarMapNavMesh@@QAAXW4EAIPathType@@@Z
// FUNCTION: SHH360 0x82645208 ?SetGoal@TAIAStarMapNavMesh@@QAAXPAX@Z
// FUNCTION: SHH360 0x82645210 ?SetStartNode@TAIAStarMapNavMesh@@QAAXI@Z
// FUNCTION: SHH360 0x82645218 ?GetStartNode@TAIAStarMapNavMesh@@QAAIXZ
// FUNCTION: SHH360 0x82645220 ?SetFloodDistance@TAIAStarGoalNavMeshFace@@QAAXM@Z
// FUNCTION: SHH360 0x82645230 ?IsAStarNodePassable@TAIAStarGoalNavMeshFace@@QAA_NI@Z
// FUNCTION: SHH360 0x82645238 ?Initialize@TAIAStarGoalNavMeshFace@@QAAXPAUTAIAStarMapNavMeshFace@@@Z
// FUNCTION: SHH360 0x82645240 ?SetMap@TAIAStarStorageNavMeshFace@@QAAXPAUTAIAStarMapNavMeshFace@@@Z
// FUNCTION: SHH360 0x82645248 ?SetupPotentialNeighbor@TAIAStarMapNavMeshFace@@QAAXPAUTAIAStarNodeNavMeshFace@@0@Z
// FUNCTION: SHH360 0x82645250 ?SetPathType@TAIAStarMapNavMeshFace@@QAAXW4EAIPathType@@@Z
// FUNCTION: SHH360 0x82645258 ?SetGoal@TAIAStarMapNavMeshFace@@QAAXPAUTAIAStarGoalNavMeshFace@@@Z
// FUNCTION: SHH360 0x82645260 ?GetStartNode@TAIAStarMapNavMeshFace@@QAAIXZ
// FUNCTION: SHH360 0x82645268 ?SetObj@TAIAStarMapNavMeshFace@@QAAXPAUIObject@@@Z
// FUNCTION: SHH360 0x82645270 ?SetNodeCallback@TAIAStarMapNavMeshFace@@QAAXP6AXPAUTAIAStarNodeNavMeshFace@@PAX@Z1@Z
// FUNCTION: SHH360 0x82645280 ?SetNeighborCallback@TAIAStarMapNavMeshFace@@QAAXPAUTAIAStarGetNeighborCallback@@@Z
// FUNCTION: SHH360 0x826457c8 ??0?$TAIAStarStorageBase@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAA@XZ
// FUNCTION: SHH360 0x82645850 ??0?$TAIAStarStorageBase@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAA@XZ
// FUNCTION: SHH360 0x826459d0 ?Begin@?$TArray@PAUTAIAStarNodeNavMeshFace@@@@QAAPAPAUTAIAStarNodeNavMeshFace@@XZ
// FUNCTION: SHH360 0x82645b70 ?Length@?$TArray@PAUTAIAStarNodeNavMeshFace@@@@QBAHXZ
// FUNCTION: SHH360 0x82645b78 ??$DestroyOpt@PAPAUTAIAStarNodeNavMeshFace@@@detail@opt@@YAXPAPAUTAIAStarNodeNavMeshFace@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82645b80 ??0TAIAStarNavMesh@@QAA@XZ
// FUNCTION: SHH360 0x82645be8 ??1TAIAStarNavMesh@@UAA@XZ
// FUNCTION: SHH360 0x82645c30 ??0TAIAStarNavMeshFace@@QAA@XZ
// FUNCTION: SHH360 0x82645c98 ??1TAIAStarNavMeshFace@@UAA@XZ
// FUNCTION: SHH360 0x826460f8 ?End@?$TArray@PAUTAIAStarNodeNavMeshFace@@@@QAAPAPAUTAIAStarNodeNavMeshFace@@XZ
// FUNCTION: SHH360 0x82646110 ??$Destroy@PAPAUTAIAStarNodeNavMeshFace@@@opt@@YAXPAPAUTAIAStarNodeNavMeshFace@@0@Z
// FUNCTION: SHH360 0x82646838 ??0TAIAStarStorageNavMesh@@QAA@XZ
// FUNCTION: SHH360 0x82646860 ??1TAIAStarStorageNavMesh@@UAA@XZ
// FUNCTION: SHH360 0x82646e20 ??0?$TMap@PAUTAIAStarNodeNavMeshFace@@H@@QAA@XZ
