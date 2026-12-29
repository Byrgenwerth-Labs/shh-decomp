#include "IPatrolPath.h"
#include "GObjects/InstanceManager.h"
#include "GObjects/ICharacter.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "IPatrolNode.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "GObjects/TInstRenderData.h"
#include "StdAssert.h"

static const char* s_onCompleteActionNames[] = { "End Patrol", "Loop", "Reverse" };
inline void TAIBrain::Set_PatrolPath(IPatrolPath* pPath) { m_pPatrolPath = pPath; }






INSTANCE_IMPLEMENT(IPatrolPath, IEntity) // FUNCTION: SHH 0x106d0db0 // FUNCTION: SHH 0x106d0dc0 // FUNCTION: SHH 0x106d0dd0 // FUNCTION: SHH 0x106d0de0 // FUNCTION: SHH 0x106d0df0 // FUNCTION: SHH360 0x82662698 // FUNCTION: SHH360 0x826626a8 // FUNCTION: SHH360 0x826626b8 // FUNCTION: SHH360 0x826626c0 // FUNCTION: SHH360 0x826626d0














IPatrolPath::IPatrolPath() : m_iRecentNode(-1), m_eOnCompleteAction(Reverse), m_pTriggerPatroller(0), m_pCurrentPatroller(0) // FUNCTION: SHH 0x106d0e30 // FUNCTION: SHH360 0x82663838
{


	m_dPatrolNodes.Reserve(8);
}

IPatrolPath::~IPatrolPath() // FUNCTION: SHH 0x106d0f10 // FUNCTION: SHH360 0x826632c8
{

}

void IPatrolPath::Trigger() // FUNCTION: SHH 0x106d0f90 // FUNCTION: SHH360 0x82662d28
{
	if (m_pTriggerPatroller && m_pTriggerPatroller->m_health.current > 0.0)
	{
		OrderPatrol(m_pTriggerPatroller);
	}
}

void IPatrolPath::UnTrigger() // FUNCTION: SHH 0x106d1010 // FUNCTION: SHH360 0x82662da0
{
	if (m_pTriggerPatroller && m_pTriggerPatroller->m_health.current > 0.0)
	{
		CancelPatrol(m_pTriggerPatroller);
	}
}

void IPatrolPath::OrderPatrol(ICharacter* pCharacter) // FUNCTION: SHH 0x106d1090 // FUNCTION: SHH360 0x826629f0
{
	ASSERTMSG(pCharacter, "IPatrolPath::OrderPatrol() Requires a valid AI character.");
	pCharacter->GetAI()->GetBrain()->Set_PatrolPath(this);
	pCharacter->GetAI()->GetBrain()->Set_SelectAction(true);
}

void IPatrolPath::CancelPatrol(ICharacter* pCharacter) // FUNCTION: SHH 0x106d11a0 // FUNCTION: SHH360 0x82662aa0
{
	ASSERTMSG(pCharacter, "IPatrolPath::OrderPatrol() Requires a valid AI character.");
	pCharacter->GetAI()->GetBrain()->Set_PatrolPath(0);
	pCharacter->GetAI()->GetBrain()->Set_SelectAction(true);
}

void IPatrolPath::NotifyStartPatrol(ICharacter* pCharacter, unsigned int iDestNode) // FUNCTION: SHH 0x106d12b0 // FUNCTION: SHH360 0x82662b48
{
	ASSERTMSG(pCharacter, "IPatrolPath::NotifyStartPatrol() Requires a valid AI character.");
	m_pCurrentPatroller = pCharacter;
	m_iRecentNode = iDestNode;
}

void IPatrolPath::NotifyEndPatrol(ICharacter* pCharacter) // FUNCTION: SHH 0x106d1390 // FUNCTION: SHH360 0x82662bf8
{
	ASSERTMSG(pCharacter, "IPatrolPath::NotifyEndPatrol() Requires a valid AI character.");
	m_pCurrentPatroller = (ICharacter*)0;
}

void IPatrolPath::NotifyPatrolComplete() // FUNCTION: SHH 0x106d1470 // FUNCTION: SHH360 0x82662e18
{
	for (int unk1 = 0; unk1 < m_dTriggerWhenDone.Length(); unk1++)
	{
		SendTrigger(m_dTriggerWhenDone.At(unk1), false);
	}
}
void IPatrolPath::Prop_Serialize() // FUNCTION: SHH 0x106d14f0 // FUNCTION: SHH360 0x82663968
{
	IObject::Prop_Serialize();

	GetClassScriptDef()->Prop_AddInstPtr("Patrol On Trigger", m_pTriggerPatroller, 0)->SetHelpText("Character will be assigned to this patrol path when IPatrolPath is triggered.");
	GetClassScriptDef()->Prop_AddDrp("On Complete", m_eOnCompleteAction, 0, s_onCompleteActionNames, 3)->SetHelpText("What to do when patrol path is complete.");

	TArray<TTypeInfoPrim> focusTypes;
	focusTypes.Add(IPatrolNode::GetRTTI());
	GetClassScriptDef()->Prop_AddInstPtrList("Patrol Nodes", m_dPatrolNodes, 256, 0, focusTypes)->SetHelpText("The patrol nodes to include in this path upon spawning.");
	GetClassScriptDef()->Prop_AddInstPtrList("Trigger When Complete", m_dTriggerWhenDone, 4, 0)->SetHelpText("Triggers when a patrol has been completed. These can trigger multiple times on looping paths.");
}

void IPatrolPath::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106d1650 // FUNCTION: SHH360 0x82663430
{



	IObject* pFrom = this;

	for (unsigned int iNode = 0; iNode < (unsigned int)m_dPatrolNodes.Length(); ++iNode)
	{
		dList.Add(new TInstRenderDataLink(pFrom, m_dPatrolNodes[iNode], TRGB(1.0f, 1.0f, 0.0f), true, 1.0f, false));
		pFrom = m_dPatrolNodes[iNode];
	}


	if (m_pTriggerPatroller)
	{
		dList.Add(new TInstRenderDataLink(this, m_pTriggerPatroller, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	}




	for (int i = 0; i < m_dTriggerWhenDone.Length(); ++i)
	{
		dList.Add(new TInstRenderDataLink(this, m_dTriggerWhenDone[i], TRGB(0.0f, 1.0f, 1.0f), true, 1.0f, false));
	}


	IEntity::SlayEd_QueryDrawInfo(dList);
}

const char* IPatrolPath::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106d1b40
{
	return "patrol_path";
}



// Compiler-generated in this object:
// FUNCTION: SHH 0x106d1fe0 ??_GIPatrolPath@@UAEPAXI@Z // FUNCTION: SHH360 0x826638f8
// FUNCTION: SHH 0x106d2a80 ??_G?$TScriptDefTemplate@UIPatrolPath@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82662840

// FUNCTION: SHH 0x106d2020 ??0?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@QAE@XZ // FUNCTION: SHH360 0x82662890
template TArray<IInstancePtr<IPatrolNode> >::TArray();
// FUNCTION: SHH 0x106d20a0 ??1?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAE@XZ // FUNCTION: SHH360 0x82663060
template TArray<IInstancePtr<IPatrolNode> >::~TArray();
// FUNCTION: SHH 0x106d21d0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAEXXZ // FUNCTION: SHH360 0x826628e8
template void TArray<IInstancePtr<IPatrolNode> >::OnHeapSwitch();
// FUNCTION: SHH 0x106d2210 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAEXXZ // FUNCTION: SHH360 0x826630d8
template void TArray<IInstancePtr<IPatrolNode> >::OnHeapReset();
// FUNCTION: SHH 0x106d2310 ??_E?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82663140

// FUNCTION: SHH 0x106d2350 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@QAEXH@Z // FUNCTION: SHH360 0x82663190
template void TArray<IInstancePtr<IPatrolNode> >::SetAllocLength(int);
// FUNCTION: SHH 0x106d2520 ?Erase@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@QAEXPAU?$IInstancePtr@UIPatrolNode@@@@0@Z // FUNCTION: SHH360 0x82662f58
template void TArray<IInstancePtr<IPatrolNode> >::Erase(IInstancePtr<IPatrolNode>*, IInstancePtr<IPatrolNode>*);
// FUNCTION: SHH 0x106d2640 ?Allocate@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@CAPAU?$IInstancePtr@UIPatrolNode@@@@H@Z // FUNCTION: SHH360 0x82662968
template IInstancePtr<IPatrolNode>* TArray<IInstancePtr<IPatrolNode> >::Allocate(int);
// FUNCTION: SHH 0x106d2690 ??$Move@PAU?$IInstancePtr@UIPatrolNode@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIPatrolNode@@@@00@Z // FUNCTION: SHH360 0x82663030
template void opt::Move<IInstancePtr<IPatrolNode>*, IInstancePtr<IPatrolNode>*>(IInstancePtr<IPatrolNode>*, IInstancePtr<IPatrolNode>*, IInstancePtr<IPatrolNode>*);
