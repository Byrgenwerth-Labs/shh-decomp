#include "IPatrolNode.h"
#include "GObjects/InstanceManager.h"
#include "GObjects/AI.h"













INSTANCE_IMPLEMENT(IPatrolNode, IAIHint) // FUNCTION: SHH 0x106d0650 // FUNCTION: SHH 0x106d0660 // FUNCTION: SHH 0x106d0670 // FUNCTION: SHH 0x106d0680 // FUNCTION: SHH 0x106d0690 // FUNCTION: SHH360 0x826620d8 // FUNCTION: SHH360 0x826620e8 // FUNCTION: SHH360 0x826620f8 // FUNCTION: SHH360 0x82662100 // FUNCTION: SHH360 0x82662110





IPatrolNode::IPatrolNode() // FUNCTION: SHH 0x106d06d0 // FUNCTION: SHH360 0x82662140
{





	m_taskFlags |= TASKFLAG_AllowAttacking | TASKFLAG_CancelIfEnemyDetected | TASKFLAG_CancelIfEnemySpotted | TASKFLAG_CancelIfEnemyHeard;

	m_eHintType = HINTTYPE_PatrolNode;
}

IPatrolNode::~IPatrolNode() // FUNCTION: SHH 0x106d0720 // FUNCTION: SHH360 0x826621b8
{

}

bool IPatrolNode::Init() // FUNCTION: SHH 0x106d0740 // FUNCTION: SHH360 0x826621c8
{
	return Parent::Init();
}

void IPatrolNode::HandleArrival(TAI* pAI) // FUNCTION: SHH 0x106d0760 // FUNCTION: SHH360 0x826621d0
{
	Parent::HandleArrival(pAI);
}

void IPatrolNode::HandleDeparture(TAI* pAI) // FUNCTION: SHH 0x106d0780 // FUNCTION: SHH360 0x826621d8
{
	Parent::HandleDeparture(pAI);
}

void IPatrolNode::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x106d07a0 // FUNCTION: SHH360 0x826621e0
{
	Parent::HandleUseComplete(pAI);
	pAI->GetBrain()->Set_SelectAction(true);



}

void IPatrolNode::Prop_Serialize() // FUNCTION: SHH 0x106d07d0 // FUNCTION: SHH360 0x82662218
{
	Parent::Prop_Serialize();
}

void IPatrolNode::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106d07f0 // FUNCTION: SHH360 0x82662220
{
	Parent::SlayEd_QueryDrawInfo(dList);
}

const char* IPatrolNode::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106d0810 // FUNCTION: SHH360 0x82662228
{
	return "patrol_node";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106d09d0 ??_GIPatrolNode@@UAEPAXI@Z // FUNCTION: SHH360 0x826625f8
// FUNCTION: SHH 0x106d0d60 ??_G?$TScriptDefTemplate@UIPatrolNode@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82662470
// FUNCTION: SHH 0x106d0a10 ?CreateInstance@?$TScriptDefTemplate@UIPatrolNode@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82662280
// FUNCTION: SHH 0x106d0b90 ?GetTypeInfo@?$TScriptDefTemplate@UIPatrolNode@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82662658
// FUNCTION: SHH 0x106d0bc0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPatrolNode@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82662358

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x826620d0 ??1?$TScriptDefTemplate@UIPatrolNode@@@@UAA@XZ
// FUNCTION: SHH360 0x82662190 ?GetRTTIName@IPatrolNode@@SAPBDXZ
// FUNCTION: SHH360 0x82662238 ??0?$TScriptDefTemplate@UIPatrolNode@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x826624c0 ?GetRTTI@IPatrolNode@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x83192080 static ??__E__s_IPatrolNodeScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df160 static ??__F__s_IPatrolNodeScriptDef@@YAXXZ
