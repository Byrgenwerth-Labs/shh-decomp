#include "StdNodeGraph.h"
#include "StdDynArray.hpp"


TNodeGraphTypeTreeItem* TNodeGraphTypeTreeItemArray::FindNodeGraphTypeTreeItem(const TString& strNodeGraph) // FUNCTION: SHH 0x10cba100 // FUNCTION: SHH360 0x82c4dca0
{
	TNodeGraphTypeTreeItem* pItem = 0;

	for (int i = 0, n = Length(); i < n && !pItem; ++i)
	{
		TNodeGraphTypeTreeItem& item = At(i);
		pItem = strNodeGraph == item.m_pszCaption ? &item : item.m_aNodeGraphChildrenArray.FindNodeGraphTypeTreeItem(strNodeGraph);
	}
	return pItem;

}

TNodeGraphTypeTreeItem* TNodeGraphManager::AddNodeGraph(TNodeGraph_Base*(*fnGraphNodeConstruct)(), const char* pszCaption) // FUNCTION: SHH 0x10cba190 // FUNCTION: SHH360 0x82c4e800
{
	TNodeGraphTypeTreeItemArray& items = m_aNodeGraphTreeStack.IsEmpty() ? m_aNodeGraphTreeArray : m_aNodeGraphTreeStack.Back()->m_aNodeGraphChildrenArray;
	TNodeGraphTypeTreeItem* pItem = &items.AddAndGet(TNodeGraphTypeTreeItem());
	pItem->m_fnGraphNodeConstruct = fnGraphNodeConstruct;
	pItem->m_pszCaption = pszCaption;
	return pItem;

}

TNodeGraph_Base* TNodeGraphManager::CreateNodeGraph(const TString& strNodeGraph) // FUNCTION: SHH 0x10cba2b0 // FUNCTION: SHH360 0x82c4dd20
{
	TNodeGraphTypeTreeItem* pItem = FindNodeGraphTypeTreeItem(strNodeGraph);
	return pItem ? pItem->m_fnGraphNodeConstruct() : 0;
}

void TNodeGraphManager::PushNodeGraph(TNodeGraph_Base*(*fnGraphNodeConstruct)(), const char* pszCaption) // FUNCTION: SHH 0x10cba2f0 // FUNCTION: SHH360 0x82c4e990
{
	TNodeGraphTypeTreeItem* pItem = AddNodeGraph(fnGraphNodeConstruct, pszCaption);
	m_aNodeGraphTreeStack.Add(pItem);
}
void TNodeGraphManager::PushNodeGraphGroup(const char* pszGroup) // FUNCTION: SHH 0x10cba330 // FUNCTION: SHH360 0x82c4d8b0
{
	PushNodeGraph(0, pszGroup);
}

void TNodeGraphManager::PopNodeGraph() // FUNCTION: SHH 0x10cba350 // FUNCTION: SHH360 0x82c4e628
{
	m_aNodeGraphTreeStack.Pop();
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10cba410 ??1TNodeGraphTypeTreeItem@@QAE@XZ // FUNCTION: SHH360 0x82c4e318
// FUNCTION: SHH 0x10cba440 ??_ETNodeGraphTypeTreeItemArray@@UAEPAXI@Z // FUNCTION: SHH360 0x82c4df78
// FUNCTION: SHH 0x10cba860 ??_E?$TArray@UTNodeGraphTypeTreeItem@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82c4de38
// FUNCTION: SHH 0x10cba480 ??0?$TArray@UTNodeGraphTypeTreeItem@@@@QAE@XZ // FUNCTION: SHH360 0x82c4d8c8
// FUNCTION: SHH 0x10cba500 ??1?$TArray@UTNodeGraphTypeTreeItem@@@@UAE@XZ // FUNCTION: SHH360 0x82c4dd70
// FUNCTION: SHH 0x10cba600 ?OnHeapSwitch@?$TArray@UTNodeGraphTypeTreeItem@@@@UAEXXZ // FUNCTION: SHH360 0x82c4d920
// FUNCTION: SHH 0x10cba640 ?OnHeapReset@?$TArray@UTNodeGraphTypeTreeItem@@@@UAEXXZ // FUNCTION: SHH360 0x82c4e9d8
// FUNCTION: SHH 0x10cba710 ?At@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEAAUTNodeGraphTypeTreeItem@@H@Z // FUNCTION: SHH360 0x82c4d948
// FUNCTION: SHH 0x10cba800 ?Pop@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEPAUTNodeGraphTypeTreeItem@@XZ // FUNCTION: SHH360 0x82c4e320
// FUNCTION: SHH 0x10cba8a0 ?Add@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEHABUTNodeGraphTypeTreeItem@@@Z // FUNCTION: SHH360 0x82c4e368
// FUNCTION: SHH 0x10cbab60 ??$Destroy@PAUTNodeGraphTypeTreeItem@@@opt@@YAXPAUTNodeGraphTypeTreeItem@@0@Z // FUNCTION: SHH360 0x82c4e8c8
// FUNCTION: SHH 0x10cbabd0 ?At@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEAAPAUTNodeGraphTypeTreeItem@@H@Z // FUNCTION: SHH360 0x82c4da38
// FUNCTION: SHH 0x10cbacc0 ?Add@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEHABQAUTNodeGraphTypeTreeItem@@@Z // FUNCTION: SHH360 0x82c4e688
// FUNCTION: SHH 0x10cbae20 ?Erase@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEXPAPAUTNodeGraphTypeTreeItem@@0@Z // FUNCTION: SHH360 0x82c4dfc8
// FUNCTION: SHH 0x10cbaf00 ??0?$TArray@UTNodeGraphTypeTreeItem@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82c4ee60
// FUNCTION: SHH 0x10cbafd0 ?Expand@?$TArray@UTNodeGraphTypeTreeItem@@@@AAEXH@Z // FUNCTION: SHH360 0x82c4dae0
// FUNCTION: SHH 0x10cbb070 ?MoveToNewBuffer@?$TArray@UTNodeGraphTypeTreeItem@@@@AAEXXZ // FUNCTION: SHH360 0x82c4e070
// FUNCTION: SHH 0x10cbb130 ?Expand@?$TArray@PAUTNodeGraphTypeTreeItem@@@@AAEXH@Z // FUNCTION: SHH360 0x82c4e498
// FUNCTION: SHH 0x10cbb1d0 ?MoveToNewBuffer@?$TArray@PAUTNodeGraphTypeTreeItem@@@@AAEXXZ // FUNCTION: SHH360 0x82c4e108
// FUNCTION: SHH 0x10cbb280 ?Add@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXABU1@@Z // The current caller and inline paths do not emit this template instance out of line. // FUNCTION: SHH360 0x82c4edf0
// FUNCTION: SHH 0x10cbb310 ?SetAllocLength@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXH@Z // FUNCTION: SHH360 0x82c4ec88
// FUNCTION: SHH 0x10cbb4c0 ?Allocate@?$TArray@UTNodeGraphTypeTreeItem@@@@CAPAUTNodeGraphTypeTreeItem@@H@Z // FUNCTION: SHH360 0x82c4db90
// FUNCTION: SHH 0x10cbb510 ??$UninitializedCopy@PAUTNodeGraphTypeTreeItem@@PAU1@@opt@@YAXPAUTNodeGraphTypeTreeItem@@00@Z // FUNCTION: SHH360 0x82c4de90
// FUNCTION: SHH 0x10cbb580 ?SetAllocLength@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEXH@Z // FUNCTION: SHH360 0x82c4e198
// FUNCTION: SHH 0x10cbb730 ?Allocate@?$TArray@PAUTNodeGraphTypeTreeItem@@@@CAPAPAUTNodeGraphTypeTreeItem@@H@Z // FUNCTION: SHH360 0x82c4dbc0
// FUNCTION: SHH 0x10cbb780 ?Erase@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXPAUTNodeGraphTypeTreeItem@@0@Z // FUNCTION: SHH360 0x82c4eb90
// FUNCTION: SHH 0x10cbb890 ??$Add@PBUTNodeGraphTypeTreeItem@@@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXPBUTNodeGraphTypeTreeItem@@0@Z // FUNCTION: SHH360 0x82c4e598
// FUNCTION: SHH 0x10cbb8d0 ??$Move@PAUTNodeGraphTypeTreeItem@@PAU1@@opt@@YAXPAUTNodeGraphTypeTreeItem@@00@Z // FUNCTION: SHH360 0x82c4e7b8
// FUNCTION: SHH 0x10cbb960 ??4?$TArray@UTNodeGraphTypeTreeItem@@@@QAEAAU0@ABU0@@Z // The current caller and inline paths do not emit this template instance out of line. // FUNCTION: SHH360 0x82c4ea70
// FUNCTION: SHH 0x10cbba40 ??$placement_new@UTNodeGraphTypeTreeItem@@U1@@@YAPAUTNodeGraphTypeTreeItem@@PAXABU0@@Z // FUNCTION: SHH360 0x82c4efa0
// FUNCTION: SHH 0x10cbbb00 ?Reset@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXXZ // FUNCTION: SHH360 0x82c4e8f8
// FUNCTION: SHH360 0x82c4d940 ?Length@?$TArray@UTNodeGraphTypeTreeItem@@@@QBAHXZ
// FUNCTION: SHH360 0x82c4d9d8 ?Begin@?$TArray@UTNodeGraphTypeTreeItem@@@@QAAPAUTNodeGraphTypeTreeItem@@XZ
// FUNCTION: SHH360 0x82c4d9e0 ?End@?$TArray@UTNodeGraphTypeTreeItem@@@@QAAPAUTNodeGraphTypeTreeItem@@XZ
// FUNCTION: SHH360 0x82c4da00 ?Back@?$TArray@UTNodeGraphTypeTreeItem@@@@QAAAAUTNodeGraphTypeTreeItem@@XZ
// FUNCTION: SHH360 0x82c4da10 ?Length@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QBAHXZ
// FUNCTION: SHH360 0x82c4da18 ?Begin@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAAPAPAUTNodeGraphTypeTreeItem@@XZ
// FUNCTION: SHH360 0x82c4da20 ?End@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAAPAPAUTNodeGraphTypeTreeItem@@XZ
// FUNCTION: SHH360 0x82c4dac0 ?IsPtrType@?$type_utils@UTNodeGraphTypeTreeItem@@@@SA_NXZ
// FUNCTION: SHH360 0x82c4dac8 ?IsInGlobalHeap@?$type_utils@UTNodeGraphTypeTreeItem@@@@SA_NABUTNodeGraphTypeTreeItem@@@Z
// FUNCTION: SHH360 0x82c4dad0 ?IsPtrType@?$type_utils@PAUTNodeGraphTypeTreeItem@@@@SA_NXZ
// FUNCTION: SHH360 0x82c4dad8 ?IsInGlobalHeap@?$type_utils@PAUTNodeGraphTypeTreeItem@@@@SA_NPBUTNodeGraphTypeTreeItem@@@Z
// FUNCTION: SHH360 0x82c4db88 ??$DestroyOpt@PAPAUTNodeGraphTypeTreeItem@@@detail@opt@@YAXPAPAUTNodeGraphTypeTreeItem@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c4dbe8 ?Begin@?$TArray@UTNodeGraphTypeTreeItem@@@@QBAPBUTNodeGraphTypeTreeItem@@XZ
// FUNCTION: SHH360 0x82c4dbf0 ?End@?$TArray@UTNodeGraphTypeTreeItem@@@@QBAPBUTNodeGraphTypeTreeItem@@XZ
// FUNCTION: SHH360 0x82c4dc10 ??$UninitializedCopyOpt@PAUTNodeGraphTypeTreeItem@@PAU1@@detail@opt@@YAXPAUTNodeGraphTypeTreeItem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82c4dc58 ??$UninitializedCopyOpt@PAPAUTNodeGraphTypeTreeItem@@PAPAU1@@detail@opt@@YAXPAPAUTNodeGraphTypeTreeItem@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c4dc80 ??$MoveOpt@PAUTNodeGraphTypeTreeItem@@@detail@opt@@YAXPAPAUTNodeGraphTypeTreeItem@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82c4de08 ?IsEmpty@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QBA_NXZ
// FUNCTION: SHH360 0x82c4de28 ?Back@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAAAAPAUTNodeGraphTypeTreeItem@@XZ
// FUNCTION: SHH360 0x82c4de88 ??$Destroy@PAPAUTNodeGraphTypeTreeItem@@@opt@@YAXPAPAUTNodeGraphTypeTreeItem@@0@Z
// FUNCTION: SHH360 0x82c4ded0 ??$UninitializedCopy@PAPAUTNodeGraphTypeTreeItem@@PAPAU1@@opt@@YAXPAPAUTNodeGraphTypeTreeItem@@00@Z
// FUNCTION: SHH360 0x82c4def8 ??$Move@PAPAUTNodeGraphTypeTreeItem@@PAPAU1@@opt@@YAXPAPAUTNodeGraphTypeTreeItem@@00@Z
// FUNCTION: SHH360 0x82c4df18 ??0TNodeGraphTypeTreeItemArray@@QAA@XZ
// FUNCTION: SHH360 0x82c4df70 ??1TNodeGraphTypeTreeItemArray@@UAA@XZ
// FUNCTION: SHH360 0x82c4e2b0 ??0TNodeGraphTypeTreeItem@@QAA@XZ
// FUNCTION: SHH360 0x82c4e540 ??_GTNodeGraphTypeTreeItem@@QAAPAXI@Z
// FUNCTION: SHH360 0x82c4e5d8 ??$MoveOpt@PAUTNodeGraphTypeTreeItem@@PAU1@@detail@opt@@YAXPAUTNodeGraphTypeTreeItem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82c4e648 ?AddAndGet@?$TArray@UTNodeGraphTypeTreeItem@@@@QAAAAUTNodeGraphTypeTreeItem@@ABU2@@Z
// FUNCTION: SHH360 0x82c4e768 ??$DestroyOpt@PAUTNodeGraphTypeTreeItem@@@detail@opt@@YAXPAUTNodeGraphTypeTreeItem@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82c4eb10 ??4TNodeGraphTypeTreeItemArray@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82c4eb40 ??4TNodeGraphTypeTreeItem@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82c4edd8 ?Reserve@?$TArray@UTNodeGraphTypeTreeItem@@@@QAAXH@Z
// FUNCTION: SHH360 0x82c4eed0 ??0TNodeGraphTypeTreeItemArray@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82c4ef50 ??0TNodeGraphTypeTreeItem@@QAA@ABU0@@Z
