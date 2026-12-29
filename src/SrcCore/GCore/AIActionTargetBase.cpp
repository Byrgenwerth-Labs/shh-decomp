#include "AIActionTargetBase.h"
#include "AITools.h"
#include "StdAssert.h"
#include "StdString.h"
























TAIActionTargetBase::TAIActionTargetBase() // FUNCTION: SHH 0x10680d90 // FUNCTION: SHH360 0x8262ee70
{

}

TAIActionTargetBase::~TAIActionTargetBase() // FUNCTION: SHH 0x10680db0 // FUNCTION: SHH360 0x8262eeb8
{

}









void TAIActionTargetBase::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10680dd0 // FUNCTION: SHH360 0x8262eec8
{

}











bool TAIActionTargetBase::CanSolvePlanWS(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10680de0 // FUNCTION: SHH360 0x8262eed0
{


	ASSERTMSG(0, TString("%s: CanSolvePlanWS() is not valid for target-finding actions.  Target-finding actions should never be used during planning.", TAITools::ActionNameFromEnum(m_eActionType)));

	return false;
}

void TAIActionTargetBase::SolvePlanWSVariable(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10680ed0 // FUNCTION: SHH360 0x8262ef68
{


	ASSERTMSG(0, TString("%s: SolvePlanWSVariable() is not valid for target-finding actions.  Target-finding actions should never be used during planning.", TAITools::ActionNameFromEnum(m_eActionType)));
}

void TAIActionTargetBase::SetPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10680fc0 // FUNCTION: SHH360 0x8262f000
{


	ASSERTMSG(0, TString("%s: SetPlanWSPreconditions() is not valid for target-finding actions.  Target-finding actions should never be used during planning.", TAITools::ActionNameFromEnum(m_eActionType)));
}

void TAIActionTargetBase::ApplyWSEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x106810b0 // FUNCTION: SHH360 0x8262f098
{


	ASSERTMSG(0, TString("%s: ApplyWSEffect() is not valid for target-finding actions.  Target-finding actions should never be used during planning.", TAITools::ActionNameFromEnum(m_eActionType)));
}

bool TAIActionTargetBase::ValidateWSEffects(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x106811a0 // FUNCTION: SHH360 0x8262f130
{


	ASSERTMSG(0, TString("%s: ValidateWSEffects() is not valid for target-finding actions.  Target-finding actions should never be used during planning.", TAITools::ActionNameFromEnum(m_eActionType)));

	return false;

}

bool TAIActionTargetBase::ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK) // FUNCTION: SHH 0x10681290 // FUNCTION: SHH360 0x8262f1c8
{


	ASSERTMSG(0, TString("%s: ValidateWSPreconditions() is not valid for target-finding actions.  Target-finding actions should never be used during planning.", TAITools::ActionNameFromEnum(m_eActionType)));

	return false;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10681510 ??_ETAIActionTargetBase@@UAEPAXI@Z // FUNCTION: SHH360 0x8262f260
