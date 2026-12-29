#include "AIAStarManhattan.h"
#include "StdDynArray.hpp"
#include "StdMap.h"
#include "StdMathVector.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include <math.h>






















TAIAStarGoalManhattan::TAIAStarGoalManhattan() // FUNCTION: SHH 0x105d78e0 // FUNCTION: SHH360 0x825b4328
{
	m_pMap = 0;
	m_destNodeID = (unsigned int)(-1);
}


TAIAStarGoalManhattan::~TAIAStarGoalManhattan() // FUNCTION: SHH 0x105d7910 // FUNCTION: SHH360 0x825b4340
{
}


void TAIAStarGoalManhattan::SetDestNode(unsigned int destNodeID) // FUNCTION: SHH 0x105d7920 // FUNCTION: SHH360 0x825b4348
{
	m_destNodeID = destNodeID;
}


float TAIAStarGoalManhattan::GetHeuristicDistance(TAIAStarNode2D* pNode) // FUNCTION: SHH 0x105d7940 // FUNCTION: SHH360 0x825b4e58
{
	TAIAStarNode2D* pDest = m_pMap->GetNodeByID(m_destNodeID);
	TAIAStarNode2D* pCur = m_pMap->GetNodeByID(pNode->m_AStarNodeID);
	float fCost = fabsf(pDest->X - pCur->X) + fabsf(pDest->Y - pCur->Y);
	return fCost;
}





float TAIAStarGoalManhattan::GetActualCost(TAI* pAI, TAIAStarNode2D* pNode, TAIAStarNode2D* pNeighbor) // FUNCTION: SHH 0x105d7a00 // FUNCTION: SHH360 0x825b4f00
{
	TAIAStarNode2D* pCur = m_pMap->GetNodeByID(pNode->m_AStarNodeID);
	TAIAStarNode2D* pDest = m_pMap->GetNodeByID(pNeighbor->m_AStarNodeID);
	float fCost = fabsf((TVector2(pCur->X, pCur->Y) - TVector2(pDest->X, pDest->Y)).Length());
#ifdef _XBOX
	return (float)((fCost / 2.0f) + pDest->cost);
#else
	return (float)((fCost / 2.0) + pDest->cost);
#endif
}

bool TAIAStarGoalManhattan::IsSearchFinished(TAIAStarNode2D* pNode) // FUNCTION: SHH 0x105d7b10 // FUNCTION: SHH360 0x825b4350
{
	if (!pNode)
	{
		return true;
	}
	if (pNode->m_AStarNodeID == m_destNodeID)
	{
		return true;
	}
	return false;
}








TAIAStarMap2D::TAIAStarMap2D() // FUNCTION: SHH 0x105d7b40 // FUNCTION: SHH360 0x825b4fc8
{
}


TAIAStarMap2D::~TAIAStarMap2D() // FUNCTION: SHH 0x105d7b90 // FUNCTION: SHH360 0x825b5738
{
	ClearNodes();
}


int TAIAStarMap2D::GetNumAStarNeighbors(TAI* pAI, TAIAStarNode2D* pNode) // FUNCTION: SHH 0x105d7bf0 // FUNCTION: SHH360 0x825b4ff8
{
	TAIAStarNode2D* pMapNode = GetNodeByID(pNode->m_AStarNodeID);
	if (pMapNode)
	{
		return pMapNode->m_dNeighbors.Length();
	}
	return 0;
}


unsigned int TAIAStarMap2D::GetAStarNeighbor(TAI* pAI, TAIAStarNode2D* pNode, int iNeighbor, TAIAStarStorageManhattan* pStorage) // FUNCTION: SHH 0x105d7c30 // FUNCTION: SHH360 0x825b5060
{
	TAIAStarNode2D* pMapNode = GetNodeByID(pNode->m_AStarNodeID);
	if (iNeighbor >= 0 && iNeighbor < pMapNode->m_dNeighbors.Length())
	{
		return pMapNode->m_dNeighbors[iNeighbor];
	}
	return (unsigned int)(-1);
}


void TAIAStarMap2D::SetAStarFlags(unsigned int nodeID, unsigned int dwFlags, unsigned int dwMask) // FUNCTION: SHH 0x105d7c80 // FUNCTION: SHH360 0x825b50f8
{
	TAIAStarNode2D* pMapNode = GetNodeByID(nodeID);
	if (pMapNode)
	{
		pMapNode->m_Flags &= ~dwMask;
		pMapNode->m_Flags |= dwFlags;
	}
}


unsigned int TAIAStarMap2D::GetAStarFlags(unsigned int nodeID) // FUNCTION: SHH 0x105d7cd0 // FUNCTION: SHH360 0x825b5170
{
	if (nodeID != (unsigned int)(-1))
	{
		TAIAStarNode2D* pMapNode = GetNodeByID(nodeID);
		if (pMapNode)
		{
			return pMapNode->m_Flags;
		}
	}
	return 0;
}




TAIAStarNode2D* TAIAStarMap2D::GetNodeByID(unsigned int nodeID) // FUNCTION: SHH 0x105d7d10 // FUNCTION: SHH360 0x825b4c58
{
	TNode* pNodeDescriptor;
	if (m_dNodes.Get(nodeID, pNodeDescriptor))
	{
		return pNodeDescriptor->pNode;
	}
	return 0;
}




void TAIAStarMap2D::AddNode(unsigned int nodeID, float fX, float fY, float fCost, char* nodeName, TArray<unsigned int>& neighbors) // FUNCTION: SHH 0x105d7d40 // FUNCTION: SHH360 0x825b54b0
{
	Mem_PushCategory("AI_AI_MEMCAT_ASTAR", MEMORYGROUP_PROGRAMMING);
	TAIAStarNode2D* pNewNode = new TAIAStarNode2D();
	pNewNode->X = fX;
	pNewNode->Y = fY;
	pNewNode->cost = fCost;
	pNewNode->m_AStarNodeID = nodeID;

	TNode* pNodeDescriptor = new TNode;
	pNodeDescriptor->nodeID = nodeID;
	pNodeDescriptor->pNode = pNewNode;

	m_dNodes.Add(nodeID, pNodeDescriptor);
	pNewNode->m_dNeighbors = neighbors;
	Mem_PopCategory("AI_AI_MEMCAT_ASTAR");
}



void TAIAStarMap2D::ClearNodes() // FUNCTION: SHH 0x105d7e60 // FUNCTION: SHH360 0x825b55a8
{
	TArray<TNode*> dNodes = m_dNodes.EnumerateData();
	for (int i = 0; i < dNodes.Length(); ++i)
	{
		TNode* pNode = dNodes[i];
		delete pNode->pNode;
		delete pNode;
	}
	m_dNodes.Clear();
}

// FUNCTION: SHH 0x105d80e0 ??1?$TMap@IPAUTNode@TAIAStarMap2D@@@@QAE@XZ // FUNCTION: SHH360 0x825b4c20
// FUNCTION: SHH 0x105d8290 ??_GTAIObjectBase@@UAEPAXI@Z // FUNCTION: SHH360 0x825b4220
// FUNCTION: SHH 0x105d8320 ??_GTAIAStarNodeBase@@UAEPAXI@Z // FUNCTION: SHH360 0x825b42d0
// FUNCTION: SHH 0x105d8370 ??_ETAIAStarNode2D@@UAEPAXI@Z // FUNCTION: SHH360 0x825b4bb0

// FUNCTION: SHH 0x105d8830 ?Get@?$TMap@IPAUTNode@TAIAStarMap2D@@@@QBE_NABIAAPAUTNode@TAIAStarMap2D@@@Z // FUNCTION: SHH360 0x825b47c0
template bool TMap<unsigned int, TAIAStarMap2D::TNode*>::Get(unsigned int const&, TAIAStarMap2D::TNode*&) const;

// FUNCTION: SHH 0x105d8410 ??4?$TArray@I@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x825b53b0
template TArray<unsigned int>& TArray<unsigned int>::operator=(TArray<unsigned int> const&);

// FUNCTION: SHH 0x105d84f0 ??0?$TArray@PAUTNode@TAIAStarMap2D@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x825b5440
template TArray<TAIAStarMap2D::TNode*>::TArray(TArray<TAIAStarMap2D::TNode*> const&);
// FUNCTION: SHH 0x105d85c0 ??0?$TArray@PAUTNode@TAIAStarMap2D@@@@QAE@XZ // FUNCTION: SHH360 0x825b4378
template TArray<TAIAStarMap2D::TNode*>::TArray();
// FUNCTION: SHH 0x105d8640 ??1?$TArray@PAUTNode@TAIAStarMap2D@@@@UAE@XZ // FUNCTION: SHH360 0x825b46e0
template TArray<TAIAStarMap2D::TNode*>::~TArray();
// FUNCTION: SHH 0x105d8730 ?OnHeapSwitch@?$TArray@PAUTNode@TAIAStarMap2D@@@@UAEXXZ // FUNCTION: SHH360 0x825b43d0
template void TArray<TAIAStarMap2D::TNode*>::OnHeapSwitch();
// FUNCTION: SHH 0x105d8770 ?OnHeapReset@?$TArray@PAUTNode@TAIAStarMap2D@@@@UAEXXZ // FUNCTION: SHH360 0x825b4758
template void TArray<TAIAStarMap2D::TNode*>::OnHeapReset();
// FUNCTION: SHH 0x105d8900 ?Clear@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXXZ // FUNCTION: SHH360 0x825b48e0
template void TArray<TAIAStarMap2D::TNode*>::Clear();
// FUNCTION: SHH 0x105d8980 ?At@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEAAPAUTNode@TAIAStarMap2D@@H@Z // FUNCTION: SHH360 0x825b4420
template TAIAStarMap2D::TNode*& TArray<TAIAStarMap2D::TNode*>::At(int);
// FUNCTION: SHH 0x105d8a70 ?Add@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x825b5348
template void TArray<TAIAStarMap2D::TNode*>::Add(TArray<TAIAStarMap2D::TNode*> const&);
// FUNCTION: SHH 0x105d8b00 ?Add@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEHABQAUTNode@TAIAStarMap2D@@@Z // FUNCTION: SHH360 0x825b51e0
template int TArray<TAIAStarMap2D::TNode*>::Add(TAIAStarMap2D::TNode* const&);
// FUNCTION: SHH 0x105d8c60 ?At@?$TArray@PAUTNode@TAIAStarMap2D@@@@QBEABQAUTNode@TAIAStarMap2D@@H@Z // FUNCTION: SHH360 0x825b44d8
template TAIAStarMap2D::TNode* const& TArray<TAIAStarMap2D::TNode*>::At(int) const;
// FUNCTION: SHH 0x105d8d50 ?Expand@?$TArray@PAUTNode@TAIAStarMap2D@@@@AAEXH@Z // FUNCTION: SHH360 0x825b4db0
template void TArray<TAIAStarMap2D::TNode*>::Expand(int);
// FUNCTION: SHH 0x105d8df0 ?MoveToNewBuffer@?$TArray@PAUTNode@TAIAStarMap2D@@@@AAEXXZ // FUNCTION: SHH360 0x825b4928
template void TArray<TAIAStarMap2D::TNode*>::MoveToNewBuffer();
// FUNCTION: SHH 0x105d8ea0 ??$Add@PBQAUTNode@TAIAStarMap2D@@@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXPBQAUTNode@TAIAStarMap2D@@0@Z // FUNCTION: SHH360 0x825b52c0
template void TArray<TAIAStarMap2D::TNode*>::Add<TAIAStarMap2D::TNode* const*>(TAIAStarMap2D::TNode* const*, TAIAStarMap2D::TNode* const*);
// FUNCTION: SHH 0x105d8ee0 ?SetAllocLength@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXH@Z // FUNCTION: SHH360 0x825b49b8
template void TArray<TAIAStarMap2D::TNode*>::SetAllocLength(int);
// FUNCTION: SHH 0x105d9090 ?Allocate@?$TArray@PAUTNode@TAIAStarMap2D@@@@CAPAPAUTNode@TAIAStarMap2D@@H@Z // FUNCTION: SHH360 0x825b4568
template TAIAStarMap2D::TNode** TArray<TAIAStarMap2D::TNode*>::Allocate(int);
// FUNCTION: SHH 0x105d90e0 ?Erase@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAEXPAPAUTNode@TAIAStarMap2D@@0@Z // FUNCTION: SHH360 0x825b4618
template void TArray<TAIAStarMap2D::TNode*>::Erase(TAIAStarMap2D::TNode**, TAIAStarMap2D::TNode**);
// FUNCTION: SHH 0x105d88c0 ??_E?$TArray@PAUTNode@TAIAStarMap2D@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825b4890

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x825b41c0 ??GTVector2@@QBA?AU0@ABU0@@Z
// FUNCTION: SHH360 0x825b41e8 ??0TAIObjectBase@@QAA@XZ
// FUNCTION: SHH360 0x825b4268 ??0TAIAStarNodeBase@@QAA@XZ
// FUNCTION: SHH360 0x825b43f0 ?Length@?$TArray@PAUTNode@TAIAStarMap2D@@@@QBAHXZ
// FUNCTION: SHH360 0x825b43f8 ?EnumerateData@?$TMap@IPAUTNode@TAIAStarMap2D@@@@QBAABU?$TArray@PAUTNode@TAIAStarMap2D@@@@XZ
// FUNCTION: SHH360 0x825b4400 ?Begin@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAAPAPAUTNode@TAIAStarMap2D@@XZ
// FUNCTION: SHH360 0x825b4408 ?End@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAAPAPAUTNode@TAIAStarMap2D@@XZ
// FUNCTION: SHH360 0x825b44a8 ?IsPtrType@?$type_utils@PAUTNode@TAIAStarMap2D@@@@SA_NXZ
// FUNCTION: SHH360 0x825b44b0 ?IsInGlobalHeap@?$type_utils@PAUTNode@TAIAStarMap2D@@@@SA_NPBUTNode@TAIAStarMap2D@@@Z
// FUNCTION: SHH360 0x825b44b8 ?Begin@?$TArray@PAUTNode@TAIAStarMap2D@@@@QBAPBQAUTNode@TAIAStarMap2D@@XZ
// FUNCTION: SHH360 0x825b44c0 ?End@?$TArray@PAUTNode@TAIAStarMap2D@@@@QBAPBQAUTNode@TAIAStarMap2D@@XZ
// FUNCTION: SHH360 0x825b4560 ??$DestroyOpt@PAPAUTNode@TAIAStarMap2D@@@detail@opt@@YAXPAPAUTNode@TAIAStarMap2D@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825b4590 ??$UninitializedCopyOpt@PAPAUTNode@TAIAStarMap2D@@PAPAU12@@detail@opt@@YAXPAPAUTNode@TAIAStarMap2D@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825b45b8 ??$MoveOpt@PAUTNode@TAIAStarMap2D@@@detail@opt@@YAXPAPAUTNode@TAIAStarMap2D@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825b45d8 ??A?$TArray@PAUTNode@TAIAStarMap2D@@@@QAAAAPAUTNode@TAIAStarMap2D@@H@Z
// FUNCTION: SHH360 0x825b45e0 ??A?$TArray@PAUTNode@TAIAStarMap2D@@@@QBAABQAUTNode@TAIAStarMap2D@@H@Z
// FUNCTION: SHH360 0x825b45e8 ??$Destroy@PAPAUTNode@TAIAStarMap2D@@@opt@@YAXPAPAUTNode@TAIAStarMap2D@@0@Z
// FUNCTION: SHH360 0x825b45f0 ??$UninitializedCopy@PAPAUTNode@TAIAStarMap2D@@PAPAU12@@opt@@YAXPAPAUTNode@TAIAStarMap2D@@00@Z
// FUNCTION: SHH360 0x825b46c0 ??$Move@PAPAUTNode@TAIAStarMap2D@@PAPAU12@@opt@@YAXPAPAUTNode@TAIAStarMap2D@@00@Z
// FUNCTION: SHH360 0x825b4b68 ??1TAIAStarNode2D@@UAA@XZ
// FUNCTION: SHH360 0x825b4cb0 ??0?$TMap@IPAUTNode@TAIAStarMap2D@@@@QAA@XZ
// FUNCTION: SHH360 0x825b4d28 ?Clear@?$TMap@IPAUTNode@TAIAStarMap2D@@@@QAAXXZ
// FUNCTION: SHH360 0x825b4d98 ?Reserve@?$TArray@PAUTNode@TAIAStarMap2D@@@@QAAXH@Z
// FUNCTION: SHH360 0x825b5300 ?Add@?$TMap@IPAUTNode@TAIAStarMap2D@@@@QAAXABIABQAUTNode@TAIAStarMap2D@@@Z
