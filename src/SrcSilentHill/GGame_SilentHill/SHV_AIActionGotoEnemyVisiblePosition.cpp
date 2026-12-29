// include: c:\slayer\PC
#include "SHV_AIActionGotoEnemyVisiblePosition.h"
#include "SrcCore/GCore/GObjects/AI.h"
#include "SHV_AIEnumValues.h"
#include "SHV_AISensorEnemyVisiblePosition.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"
#include "../../SrcCore/GCore/AISensorMgr.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/AIMgr.h"
#include "../../SrcCore/GCore/AIPathFinder.h"
#include "../../SrcCore/GCore/AITriggers.h"
#include "../../SrcCore/GCore/AIEvents.h"
#include "../../SrcCore/GCore/AIStateGoto.h"













TAIActionGotoEnemyVisiblePosition::TAIActionGotoEnemyVisiblePosition() // FUNCTION: SHH 0x10e01d50 // FUNCTION: SHH360 0x82b0f880
{

}

TAIActionGotoEnemyVisiblePosition::~TAIActionGotoEnemyVisiblePosition() // FUNCTION: SHH 0x10e01d70 // FUNCTION: SHH360 0x82b0f8c0
{

}

void TAIActionGotoEnemyVisiblePosition::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e01d90 // FUNCTION: SHH360 0x82b0f8d0
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Bool, 1);










}

bool TAIActionGotoEnemyVisiblePosition::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e01dc0 // FUNCTION: SHH360 0x82b0f918
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	if (pAI->GetWorkingMemory()->FindWMFact(factQuery))
		return false;

	IAIHint* pCurrentHint = pAI->GetCurrentHint(false);
	if (pCurrentHint)
		return false;

	TAISensorEnemyVisiblePosition* pSensor = (TAISensorEnemyVisiblePosition*)pAI->GetSensorMgr()->FindSensor(static_cast<EAISensorType>(SENSORTYPE_EnemyVisiblePosition));
	if (pSensor && pSensor->IsPositionValid())
	{
#ifdef _XBOX
		if (TAITools::CanMoveTo(pAI, pSensor->GetEnemyVisibleFromPosition()))
#else
		if (TAITools::CanMoveTo(pAI, pSensor->GetEnemyVisibleFromPosition(), 6.0f))
#endif
		{
			if (pSensor->GetEnemyVisibleFromPosition() != pAI->GetPosition())
			{
				if (TAIMgr::GetPathFinder()->HasPath(pAI, pSensor->GetEnemyVisibleFromPosition(), PATHTYPE_INVALID))
				{
					pAI->GetEvents()->HandleEvent(AIEVENT_CantPathToEnemy, 0);
					return true;
				}
			}
		}
	}

	return false;











}

void TAIActionGotoEnemyVisiblePosition::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10e02070 // FUNCTION: SHH360 0x82b0fa88
{
	TAISensorEnemyVisiblePosition* pSensor = (TAISensorEnemyVisiblePosition*)pAI->GetSensorMgr()->FindSensor(static_cast<EAISensorType>(SENSORTYPE_EnemyVisiblePosition));
	if (pSensor && pSensor->IsPositionValid())
	{
		pAI->LayerState(STATE_Goto);
		TAIStateGoto* pStateGoto = (TAIStateGoto*)pAI->GetActiveState(STATE_Goto);
		if (pStateGoto)
		{
			pSensor->ResetPosition();
			pStateGoto->SetDestPosition(pSensor->GetEnemyVisibleFromPosition(), TVector::ZERO, false);
			pStateGoto->SetDistanceThreshold(12.0f);

			pAI->GetBrain()->Set_HeadTrackTarget(true);
			pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);
		}
	}

	Parent::ActivateAction(pAI, worldState);

}

bool TAIActionGotoEnemyVisiblePosition::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e02140 // FUNCTION: SHH360 0x82b0fb48
{
	if (!Parent::ValidateAction(pAI))
		return false;
	return true;



}

bool TAIActionGotoEnemyVisiblePosition::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e02170 // FUNCTION: SHH360 0x82b0fb78
{
	if (StateFailed(pAI, STATE_Goto) || StateComplete(pAI, STATE_Goto))
		return true;
	return false;
}





// Compiler-generated in this object:
// FUNCTION: SHH 0x10e022d0 ??_GTAIActionGotoEnemyVisiblePosition@@UAEPAXI@Z // FUNCTION: SHH360 0x82b0fbe8

// FUNCTION: SHH360 0x82b0f870 ?IsPositionValid@TAISensorEnemyVisiblePosition@@QAA_NXZ
// FUNCTION: SHH360 0x82b0f878 ?GetEnemyVisibleFromPosition@TAISensorEnemyVisiblePosition@@QAAABUTVector@@XZ
