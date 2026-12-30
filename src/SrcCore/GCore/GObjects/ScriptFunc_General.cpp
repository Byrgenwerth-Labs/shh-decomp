#include "../../GScriptCore/ScriptCharacter.h"
#include "ICharacter.h"
#include "GO.h"
#include "IInfoBound.h"
#include "../../GScriptCore/ScriptTimer.h"
#include "../VariableDefinition.h"
#include <stdlib.h>
#include "GameCharState.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../VariableSystem.h"
#include "ICameraControl.h"
#include "AI.h"
#include "../AIBrain.h"
#include "ICharacterPhysics.h"
#include "CharScriptImplement.h"
#include "CharEventManager.h"
#include "GCharGrappling.h"
#include "TargetFinder.h"
#include "TargetProspect.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"
#include "GCoreReal.h"

























bool scripting::TScriptCharacter::GetVariable(const TIDString& varName, int& nValue) // FUNCTION: SHH 0x105b7820 // FUNCTION: SHH360 0x8259fa20
{
	return GetVariable(varName, VARTYPE_Int, &nValue);
}
bool scripting::TScriptCharacter::GetVariable(const TIDString& varName, bool& bValue) // FUNCTION: SHH 0x105b7840 // FUNCTION: SHH360 0x8259fa30
{
	return GetVariable(varName, VARTYPE_Bool, &bValue);
}
bool scripting::TScriptCharacter::GetVariable(const TIDString& varName, float& fValue) // FUNCTION: SHH 0x105b7860 // FUNCTION: SHH360 0x8259fa40
{
	return GetVariable(varName, VARTYPE_Float, &fValue);
}
bool scripting::TScriptCharacter::GetVariable(const TIDString& varName, TString& sValue) // FUNCTION: SHH 0x105b7880 // FUNCTION: SHH360 0x8259fa50
{
	return GetVariable(varName, VARTYPE_String, &sValue);
}
bool scripting::TScriptCharacter::SetVariable(const TIDString& varName, int nValue) // FUNCTION: SHH 0x105b78a0 // FUNCTION: SHH360 0x8259f1d8
{
	return SetVariable(varName, VARTYPE_Int, &nValue);
}
bool scripting::TScriptCharacter::SetVariable(const TIDString& varName, bool bValue) // FUNCTION: SHH 0x105b78c0 // FUNCTION: SHH360 0x8259f208
{
	return SetVariable(varName, VARTYPE_Bool, &bValue);
}
bool scripting::TScriptCharacter::SetVariable(const TIDString& varName, float fValue) // FUNCTION: SHH 0x105b78e0 // FUNCTION: SHH360 0x8259f238
{
	return SetVariable(varName, VARTYPE_Float, &fValue);
}
bool scripting::TScriptCharacter::SetVariable(const TIDString& varName, const TString& sValue) // FUNCTION: SHH 0x105b7900 // FUNCTION: SHH360 0x8259f268
{
	return SetVariable(varName, VARTYPE_String, &sValue);
}

bool scripting::TScriptCharacter::GetVariable(const TIDString& varName, int eVarType, void* pDest) // FUNCTION: SHH 0x105b7920 // FUNCTION: SHH360 0x8259f278
{
	unsigned int id = m_owner->GetID();
	TVariableDefinition varDef;
	if (TVariableSystem::GetInstance()->GetVariableDefinition(varName, varDef))
	{
		if (!varDef.m_bGlobal)
		{
			if (!TVariableSystem::GetInstance()->GetCharacterVariable(id, varName, varDef))
			{
				Warning(WARNING_Scripting, TString("GetVariable() failed. Unable to locate character variable \"%s\".", varName.ToCharPtr()));
				return false;
			}
		}

		if (varDef.m_eType != eVarType)
		{
			Warning(WARNING_Scripting, TString("GetVariable() failed.  Attempted to retrieve variable \"%s\" as wrong type.  Type should be %s", varName.ToCharPtr(), s_varTypeNames[varDef.m_eType]));
			return false;
		}

		switch (eVarType)
		{
		case VARTYPE_Bool:
			*(bool*)pDest = varDef.m_bValue;
			return true;
		case VARTYPE_Int:
			*(int*)pDest = varDef.m_nValue;
			return true;
		case VARTYPE_Float:
			*(float*)pDest = varDef.m_fValue;
			return true;
		case VARTYPE_String:
			*(TString*)pDest = varDef.m_sValue;
			return true;
		}
	}

	Warning(WARNING_Scripting, TString("GetVariable() failed. Unable to locate variable \"%s\".", varName.ToCharPtr()));
	return false;
}

bool scripting::TScriptCharacter::SetVariable(const TIDString& varName, int eVarType, const void* pSrc) // FUNCTION: SHH 0x105b7db0 // FUNCTION: SHH360 0x8259e368
{
	unsigned int id = m_owner->GetID();
	TVariableDefinition varDef;
	if (TVariableSystem::GetInstance()->GetVariableDefinition(varName, varDef))
	{
		if (varDef.m_eType != eVarType)
		{
			Warning(WARNING_Scripting, TString("SetVariable() failed.  Attempted to update variable \"%s\" as wrong type.  Type should be %s", varName.ToCharPtr(), s_varTypeNames[varDef.m_eType]));
			return false;
		}

		switch (eVarType)
		{
		case VARTYPE_Bool:
			varDef.m_bValue = *(const bool*)pSrc;
			break;
		case VARTYPE_Int:
			varDef.m_nValue = *(const int*)pSrc;
			break;
		case VARTYPE_Float:
			varDef.m_fValue = *(const float*)pSrc;
			break;
		case VARTYPE_String:
			varDef.m_sValue = *(const TString*)pSrc;
			break;
		}

		if (varDef.m_bGlobal)
			TVariableSystem::GetInstance()->UpdateGlobalVariable(varDef);
		else
			TVariableSystem::GetInstance()->UpdateCharacterVariable(id, varDef);

		return true;
	}

	Warning(WARNING_Scripting, TString("GetVariable() failed. Unable to locate variable \"%s\".", varName.ToCharPtr()));
	return false;
}




void scripting::TScriptCharacter::VariableListen(const TIDString& varName, const TIDString& scriptName) // FUNCTION: SHH 0x105b80a0 // FUNCTION: SHH360 0x8259e5d0
{
	TVariableSystem::GetInstance()->RegisterVariableScript(varName, scriptName);
}

float scripting::TScriptCharacter::GetElapsed() // FUNCTION: SHH 0x105b80d0 // FUNCTION: SHH360 0x8259e638
{
	return ScriptTimer::GetElapsed();
}

void scripting::TScriptCharacter::GetFacingToTarget(int id, TVector* pDir) // FUNCTION: SHH 0x105b80f0 // FUNCTION: SHH360 0x8259f598
{
	TVector vTargetPos;
	TVector vMyPos = m_owner->Mtx_GetPosition();
	IObject* pObject = TGO::GetObject(id, false);
	if (pObject)
	{
		TAITools::GetObjectChestPosition(id, vTargetPos);
		*pDir = (vTargetPos - vMyPos).Normal();
	}
}

bool scripting::TScriptCharacter::IsCharacterInFrustum(int id) // FUNCTION: SHH 0x105b81b0 // FUNCTION: SHH360 0x8259fa60
{
	ICameraControlManager* pCamManager = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	TRndCamera* pCamera = pCamManager ? pCamManager->GetRenderCamera() : NULL;
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(id, false));
	if (pCamera && pCharacter)
	{
		TBoundSphere boundSphere(pCharacter->Mtx_GetPosition(), pCharacter->GetPrimaryBoundRadius());
		ePlaneClipTest test = pCamera->GetSphereVisibility(boundSphere);
		if (test == VISIBILITY_FULL || test == VISIBILITY_PARTIAL)
			return true;
	}
	return false;
}

















bool scripting::TScriptCharacter::HasTriggerSequence() // FUNCTION: SHH 0x105b8290 // FUNCTION: SHH360 0x8259e648
{
	return m_owner->GetTriggerSequence() != 0;
}

bool scripting::TScriptCharacter::Player_InGodMode() // FUNCTION: SHH 0x105b82c0 // FUNCTION: SHH360 0x8259e660
{
	return TGO::GodMode();
}

int scripting::TScriptCharacter::GetPlayerID() // FUNCTION: SHH 0x105b82d0 // FUNCTION: SHH360 0x8259e668
{
	IObject* pPlayer = TGO::GetPlayer();
	if (pPlayer)
		return pPlayer->GetID();
	return -1;
}



int scripting::TScriptCharacter::GetTargetID() // FUNCTION: SHH 0x105b8300 // FUNCTION: SHH360 0x8259e6b8
{
	ICharacter* pCharacter = m_owner;
	if (pCharacter && pCharacter->GetAI())
		return pCharacter->GetAI()->GetBrain()->Get_TargetObject();

	return -1;
}


int scripting::TScriptCharacter::GetID() // FUNCTION: SHH 0x105b8360 // FUNCTION: SHH360 0x8259e6e8
{
	return m_owner->GetID();
}

bool scripting::TScriptCharacter::IsInInfoBound(int type, TVector* pvGrabBoundFacing, int* pInfoBoundID, TString* pInfoBoundName) // FUNCTION: SHH 0x105b8390 // FUNCTION: SHH360 0x8259e700
{
	return IInfoBound::IsInInfoBound(m_owner, type, pvGrabBoundFacing, pInfoBoundID, pInfoBoundName);
}





bool scripting::TScriptCharacter::TargetInInfoBound(int target, int type, TVector* pvGrabBoundFacing, int* pInfoBoundID, TString* pInfoBoundName) // FUNCTION: SHH 0x105b83c0 // FUNCTION: SHH360 0x8259fbb0
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(target, false));
	return IInfoBound::IsInInfoBound(pCharacter, type, pvGrabBoundFacing, pInfoBoundID, pInfoBoundName);
}






bool scripting::TScriptCharacter::IsMap(const char* name) // FUNCTION: SHH 0x105b8410 // FUNCTION: SHH360 0x8259f690
{
	if (TGO::RunningEditor())
		return false;

	TString mapName;
	TGO::Map_QueryName(mapName);
	if (StrICmp(mapName.GetBufPtr(), name) == 0)
		return true;
	return false;
}

bool scripting::TScriptCharacter::Player_Controlled() // FUNCTION: SHH 0x105b84c0 // FUNCTION: SHH360 0x8259e708
{
	return m_owner->inputId >= 0 && !m_owner->IsAIControlled();
}

int scripting::TScriptCharacter::GetStalkTarget(bool indexNext) // FUNCTION: SHH 0x105b8510 // FUNCTION: SHH360 0x825a14a8
{
	static TArray<int> s_dPreviousSelections;


	bool bPlayer = (m_owner == TGO::GetPlayer());
	if (bPlayer && !indexNext)
		s_dPreviousSelections.Clear();

	TAI* pAI = m_owner->AI();
	if (pAI)
	{
		if (!TAITools::CanAttackMelee(pAI))
			return 0;
		return pAI->GetBrain()->Get_TargetObject();
	}
	else
	{
		TTargetFinder* pFinder = m_scriptData->m_pTargetFinder;
		pFinder->FindProspects(0, 1);

		TSortProspectsStalk sorter(m_owner);
		pFinder->SortProspects(0, sorter);

		int nProspects = pFinder->NumProspects(0);
		if (indexNext && bPlayer)
		{
			static int s_listIndex = 0;
			for (int n = 0; n < nProspects; ++n)
			{
				const TGTargetProspect* pProspect = pFinder->GetProspect(0, n);
				if (!pProspect || s_dPreviousSelections.Contains(pProspect->id))
					continue;

				if (bPlayer && !s_dPreviousSelections.Contains(pProspect->id))
					s_dPreviousSelections.Add(pProspect->id);
				return pProspect->id;
			}

			for (int n = s_dPreviousSelections.Length() - 1; n > 0; --n)
			{
				bool bValid = false;
				for (int p = 0; p < nProspects; ++p)
				{
					const TGTargetProspect* pProspect = pFinder->GetProspect(0, n); // Original bug: passes n instead of p.
					if (pProspect && pProspect->id == s_dPreviousSelections[n])
						bValid = true;
				}
				if (!bValid)
					s_dPreviousSelections.Remove(n);
			}

			if (s_listIndex >= s_dPreviousSelections.Length())
				s_listIndex = 0;

			if (nProspects && s_listIndex < s_dPreviousSelections.Length())
				return s_dPreviousSelections[s_listIndex++];
			else
				s_dPreviousSelections.Clear();
		}

		if (pFinder->NumProspects(0) > 0)
		{
			const TGTargetProspect* pProspect = pFinder->GetProspect(0, 0);
			if (pProspect)
			{
				if (bPlayer && !s_dPreviousSelections.Contains(pProspect->id))
					s_dPreviousSelections.Add(pProspect->id);
				return pProspect->id;
			}
		}

		return 0;
	}
}





























bool scripting::TScriptCharacter::IsFirstTickPass(float* pTotalTimeElapsed) // FUNCTION: SHH 0x105b8930 // FUNCTION: SHH360 0x8259e750
{
	if (pTotalTimeElapsed)
		*pTotalTimeElapsed = m_owner->m_firstFixedTickPassTimeElapse;

	return m_owner->m_firstFixedTickPassTimeElapse > 0.0;
}











void scripting::TScriptCharacter::SendTriggerEvent(int index, bool untrigger) // FUNCTION: SHH 0x105b8990 // FUNCTION: SHH360 0x8259e790
{
	m_owner->SendTriggerEvent(index, untrigger);
}



int scripting::TScriptCharacter::giRandom(int min, int max) // FUNCTION: SHH 0x105b89c0 // FUNCTION: SHH360 0x8259e7a8
{


	float randomFloat = (rand() & RAND_MAX) * (1.0f / RAND_MAX);

	int delta = max - min + 1;
	int randomSlong = (int)(delta * randomFloat) + min;
	if (randomSlong > max)
		randomSlong = max;

	return randomSlong;
}

int scripting::TScriptCharacter::giRawRandom() // FUNCTION: SHH 0x105b8a30 // FUNCTION: SHH360 0x8259e840
{
	return rand();
}

void scripting::TScriptCharacter::SetGameSpeed(float timeScale, int rampUpTicks, int holdTicks, int rampDownTicks) // FUNCTION: SHH 0x105b8a50 // FUNCTION: SHH360 0x8259e848
{
	if (ScriptFunc_GetStreamMode())
		return;
	TGO::ScaleTime(timeScale, rampUpTicks, holdTicks, rampDownTicks);
}




int scripting::TScriptCharacter::GetTargetingBoneIndex(int targetID) // FUNCTION: SHH 0x105b8a90 // FUNCTION: SHH360 0x8259fc40
{
	ASSERTMSG(targetID, "Trying to get a bone index for an invalid target.");
	ICharacter* pTarget;

	if (targetID > 0)
	{
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

		ASSERT(pTarget);
	}
	else
	{
		pTarget = m_owner;
	}

	ASSERTMSG(pTarget->GetTargetingBoneIndex() != -1, "Targeting Bone Index not set in xml file.");
	return pTarget->GetTargetingBoneIndex();
}


bool scripting::TScriptCharacter::SetTargetingBone(int BoneIndex, int targetID) // FUNCTION: SHH 0x105b8c20 // FUNCTION: SHH360 0x8259fd48
{
	ASSERTMSG(targetID, "Trying to set the targeting bone for an invalid target!");

	ICharacter* pTarget = NULL;

	if (targetID > 0)
	{
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

		ASSERT(pTarget);
	}
	else
	{
		pTarget = m_owner;
	}

	return pTarget->SetTargetingBone(BoneIndex);
}

bool scripting::TScriptCharacter::SetTargetingBone(const char* name, int targetID) // FUNCTION: SHH 0x105b8d30 // FUNCTION: SHH360 0x8259fe18
{
	ASSERTMSG(targetID, "Trying to set the targeting bone for an invalid target!");

	ICharacter* pTarget = NULL;

	if (targetID > 0)
	{
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

		ASSERT(pTarget);
	}
	else
	{
		pTarget = m_owner;
	}

	return pTarget->SetTargetingBone(name);
}

void scripting::TScriptCharacter::ResetTargetingBone(int targetID) // FUNCTION: SHH 0x105b8e40 // FUNCTION: SHH360 0x8259fee8
{
	ASSERTMSG(targetID, "Trying to reset the targeting bone for an invalid target!");

	ICharacter* pTarget = NULL;

	if (targetID > 0)
	{
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

		ASSERT(pTarget);
	}
	else
	{
		pTarget = m_owner;
	}

	pTarget->ResetTargetingBone();
}

int scripting::TScriptCharacter::GetBoneIndex(const char* name, int targetID) // FUNCTION: SHH 0x105b8f50 // FUNCTION: SHH360 0x8259ffb8
{
	ASSERTMSG(targetID, "Trying to get a bone index for an invalid target.");
	ICharacter* pTarget;

	if (targetID > 0)
	{
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

		ASSERT(pTarget);
	}
	else
	{
		pTarget = m_owner;
	}

	short index;
	pTarget->GetBoneIndex(TIDStringLiteral(name), index);


	ASSERTMSG(index != -1, TErrorString("Bone %s is not on %s character's skeleton!", name, *pTarget->m_className));
	return index;
}
bool scripting::TScriptCharacter::SetLabel(const char* label) // FUNCTION: SHH 0x105b9110 // FUNCTION: SHH360 0x8259e898
{
	m_scriptData->pState->m_label = TString("(") + TString(label) + TString(")");
	return true;
}



bool scripting::TScriptCharacter::ClearLabel() // FUNCTION: SHH 0x105b9220 // FUNCTION: SHH360 0x8259e948
{
	m_scriptData->pState->m_label = TString("");
	return true;
}

bool scripting::TScriptCharacter::ObjectValid(int id) // FUNCTION: SHH 0x105b9290 // FUNCTION: SHH360 0x8259e9a0
{
	if (TGO::GetObject(id, false))
		return true;
	else
		return false;
}


void scripting::TScriptCharacter::SendMessageToCamera(int MessageId, TScriptMessage* pMessage) // FUNCTION: SHH 0x105b92c0 // FUNCTION: SHH360 0x8259e9d8
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->ReceiveMessage(MessageId, pMessage);
}

void scripting::TScriptCharacter::SendMessageFromEnemyToCamera(int MessageId, TScriptMessage* pMessage) // FUNCTION: SHH 0x105b92f0 // FUNCTION: SHH360 0x8259ea30
{
	TGO::GetCameraManager()->ReceiveMessage(MessageId, pMessage);
}

void scripting::TScriptCharacter::ResetCamera(float resetTime) // FUNCTION: SHH 0x105b9320 // FUNCTION: SHH360 0x8259ea78
{
	TGO::ResetCamera(resetTime);
}

bool scripting::TScriptCharacter::IsCameraActive(const char* CameraName) // FUNCTION: SHH 0x105b9340 // FUNCTION: SHH360 0x8259ea80
{
	if (AI_Controlled())
	{
		return false;
	}

	return TGO::GetCameraManager()->IsDefaultCameraActive(CameraName);
}

void scripting::TScriptCharacter::TriggerCamera(const char* CameraName, bool bUntriggerAllOthers, bool bSmoothTransition) // FUNCTION: SHH 0x105b9370 // FUNCTION: SHH360 0x8259eae0
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->TriggerDefaultCamera(CameraName, bUntriggerAllOthers, bSmoothTransition);
}


void scripting::TScriptCharacter::UnTriggerCamera(const char* CameraName) // FUNCTION: SHH 0x105b93b0 // FUNCTION: SHH360 0x8259eb28
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->UnTriggerDefaultCamera(CameraName);
}

void scripting::TScriptCharacter::PushCamera(const char* CameraName) // FUNCTION: SHH 0x105b93e0 // FUNCTION: SHH360 0x8259eb70
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->PushDefaultCamera(CameraName);
}

void scripting::TScriptCharacter::PopCamera() // FUNCTION: SHH 0x105b9410 // FUNCTION: SHH360 0x8259ebb8
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->PopDefaultCamera();
}

bool scripting::TScriptCharacter::IsLDCamera() // FUNCTION: SHH 0x105b9440 // FUNCTION: SHH360 0x8259ebf0
{
	ASSERT(TGO::Interface_MasterCamera() && TGO::Interface_MasterCamera()->GetPrimaryCamera());
	return TGO::Interface_MasterCamera()->GetPrimaryCamera()->GetPriority() == CAM_PRIO_LD;
}

bool scripting::TScriptCharacter::IsCameraLocked() // FUNCTION: SHH 0x105b94c0 // FUNCTION: SHH360 0x8259ec58
{
	ASSERT(TGO::Interface_MasterCamera());


	return TGO::Interface_MasterCamera()->IsCameraLocked() || TGO::Interface_MasterCamera()->Debug_IsCameraLocked();



}

void scripting::TScriptCharacter::SetCameraLocked(bool bCameraLocked) // FUNCTION: SHH 0x105b9550 ?SetCameraLocked@TScriptCharacter@scripting@@QAEX_N@Z // FUNCTION: SHH360 0x8259ecc8
{
	ASSERT(TGO::Interface_MasterCamera());
	TGO::Interface_MasterCamera()->SetCameraLocked(bCameraLocked);
}




bool scripting::TScriptCharacter::InThreat() // FUNCTION: SHH 0x105b95a0 // FUNCTION: SHH360 0x8259ed20
{
	return false;
}









float scripting::TScriptCharacter::TimeSinceLostEnemy() // FUNCTION: SHH 0x105b95b0 ?TimeSinceLostEnemy@TScriptCharacter@scripting@@QAEMXZ // FUNCTION: SHH360 0x8259ed28
{
	TAI* unk2 = m_owner->GetAI(); TAIBrain* unk1 = unk2->GetBrain();
	return TAITools::GetElapsedTime() - unk1->Get_TargetLastVisibleTime();
}
void scripting::TScriptCharacter::SendMessageToCharacter(TScriptMessage* pMessage) // FUNCTION: SHH 0x105b9600 // FUNCTION: SHH360 0x8259ed68
{


	ICharacter* pCharacter = m_owner;
	ASSERT(pCharacter);

	pCharacter->Event_ReceivedMessage_Script(pMessage);
}

void scripting::TScriptCharacter::SendMessageToPhysics(TScriptMessage* pMessage) // FUNCTION: SHH 0x105b9660 // FUNCTION: SHH360 0x8259edd8
{


	ICharacter* pCharacter = m_owner;
	if (!pCharacter || !pCharacter->m_pPhysicsControl)
		return;

	pCharacter->m_pPhysicsControl->Event_ReceivedMessage_Script(pMessage);
}

void scripting::TScriptCharacter::Death_Begin(int delayTicks) // FUNCTION: SHH 0x105b96b0 // FUNCTION: SHH360 0x8259ee08
{

	ASSERT(delayTicks>0);

	if (ScriptFunc_GetStreamMode())
		return;

	if (m_owner->m_bInvincible)
		return;

	m_owner->DeathBegin(TTickTime::TicksToTime(delayTicks));
}

int scripting::TScriptCharacter::Self() // FUNCTION: SHH 0x105b9740 // FUNCTION: SHH360 0x8259eeb8
{
	return m_owner->GetID();
}

void scripting::TScriptCharacter::ScriptOnHit(const TIDString& pString, int optionalTarget) // FUNCTION: SHH 0x105b9770 // FUNCTION: SHH360 0x8259eed0
{
	m_owner->m_hitScriptExecute = pString;
	m_owner->m_hitScriptTarget = optionalTarget;
}


void scripting::TScriptCharacter::CharEventManager_OverrideSequence(const char* sequenceName, int slot) // FUNCTION: SHH 0x105b97b0 // FUNCTION: SHH360 0x825a00e0
{
	for (int i = 0; i < m_owner->m_eventManagers.Length(); i++)
		m_owner->m_eventManagers[i]->EnterSequence(sequenceName, m_owner->pState->GetCurrentSequence()->GetAnimName(), slot);
}

void scripting::TScriptCharacter::CharEventManager_OverrideAnimation(const char* animName, int slot) // FUNCTION: SHH 0x105b9840 // FUNCTION: SHH360 0x825a01c0
{
	for (int i = 0; i < m_owner->m_eventManagers.Length(); i++)
		m_owner->m_eventManagers[i]->EnterSequence(m_owner->pState->GetCurrentSequence()->GetName(), animName, slot);
}

void scripting::TScriptCharacter::CharEventManager_OverrideSequenceAndAnimation(const char* sequenceName, const char* animName, int slot) // FUNCTION: SHH 0x105b98d0 // FUNCTION: SHH360 0x825a02a0
{
	for (int i = 0; i < m_owner->m_eventManagers.Length(); i++)
		m_owner->m_eventManagers[i]->EnterSequence(sequenceName, animName, slot);
}


void scripting::TScriptCharacter::ScriptDebug_Sphere(const TVector& vPos, float fRadius, const TRGBA& rgbColor) // FUNCTION: SHH 0x105b9940 // FUNCTION: SHH360 0x8259ef18
{
	TRnd3DPrim::Sphere(vPos, fRadius, rgbColor, 6, 6, false, false, -1);
}



void scripting::TScriptCharacter::ScriptDebug_Tube(const TVector& vFrom, const TVector& vTo, float fRadius, const TRGBA& rgbColor) // FUNCTION: SHH 0x105b9970 // FUNCTION: SHH360 0x8259ef38
{
	TRnd3DPrim::Tube(vFrom, vTo, fRadius, rgbColor, false, -1);
}



void scripting::TScriptCharacter::ScriptDebug_Line(const TVector& vFrom, const TVector& vTo, float fRadius, const TRGBA& rgbColor) // FUNCTION: SHH 0x105b99a0 // FUNCTION: SHH360 0x8259ef50
{
	TRnd3DPrim::Line(vFrom, vTo, fRadius, rgbColor, false, -1);
}



void scripting::TScriptCharacter::ScriptDebug_Barbell(const TVector& vFrom, const TVector& vTo, float fRadius, const TRGBA& rgbFrom, const TRGBA& rgbTo, const TRGBA& rgbLine) // FUNCTION: SHH 0x105b99d0 // FUNCTION: SHH360 0x8259ef68
{
	float fSphereRadius = fRadius * GCORE_REAL(2.0);
	TRnd3DPrim::Sphere(vFrom, fSphereRadius, rgbFrom, 6, 6, false, false, -1);
	TRnd3DPrim::Sphere(vTo, fSphereRadius, rgbTo, 6, 6, false, false, -1);
	TRnd3DPrim::Line(vFrom, vTo, fRadius, rgbLine, false, -1);
}




void scripting::TScriptCharacter::SetUnlimitedAmmo(bool unlimited) // FUNCTION: SHH 0x105b9a60 // FUNCTION: SHH360 0x8259f010
{
	if (m_owner)
	{
		m_owner->SetUnlimitedAmmo(unlimited);
	}
}



void scripting::TScriptCharacter::Stun_Setup(float fCurStun, float fMaxStun) // FUNCTION: SHH 0x105b9a90 // FUNCTION: SHH360 0x8259f028
{
	if (m_owner)
	{
		m_owner->Stun_Setup(fCurStun, fMaxStun);
	}
}
void scripting::TScriptCharacter::Stun_Change(float amount) // FUNCTION: SHH 0x105b9ae0 // FUNCTION: SHH360 0x8259f040
{
	if (m_owner)
		m_owner->Stun_Change(amount);
}

void scripting::TScriptCharacter::Stun_ChangeTarget(float amount, int optionalTargetID) // FUNCTION: SHH 0x105b9b10 // FUNCTION: SHH360 0x825a0370
{
	ICharacter* pTarget = NULL;

	if (optionalTargetID <= 0)
	{


		pTarget = m_scriptData->m_grappleManager->GetPartner(0);

		if (!pTarget)
			pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));
	}
	else
	{

		pTarget = rtti_cast<ICharacter>(TGO::GetObject(optionalTargetID, false));
		if (!pTarget) return;
	}

	if (pTarget)
		pTarget->Stun_Change(amount);
}

float scripting::TScriptCharacter::Stun_GetCurrent() // FUNCTION: SHH 0x105b9bb0 // FUNCTION: SHH360 0x8259f058
{
	if (m_owner)
	{
		return m_owner->Stun_GetCurrent();
	}
	return 0.0f;
}
float scripting::TScriptCharacter::Stun_GetTargetCurrent() // FUNCTION: SHH 0x105b9be0 // FUNCTION: SHH360 0x825a03f8
{
	ICharacter* pTarget = NULL;

	pTarget = m_scriptData->m_grappleManager->GetPartner(0);

	if (!pTarget)
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));

	if (!pTarget)
		return HUGE_VAL;
	else

		return pTarget->Stun_GetCurrent();

}



float scripting::TScriptCharacter::Stun_GetPercent() // FUNCTION: SHH 0x105b9c70 // FUNCTION: SHH360 0x8259f078
{
	if (m_owner)
	{
		return m_owner->Stun_GetPercent();
	}
	return 0.0f;
}
void scripting::TScriptCharacter::Stun_SetRegenRate(float regen) // FUNCTION: SHH 0x105b9cb0 // FUNCTION: SHH360 0x8259f0a0
{
	if (m_owner)
	{
		m_owner->Stun_SetRegenRate(regen);
	}
}
float scripting::TScriptCharacter::Stun_GetMaximum() // FUNCTION: SHH 0x105b9cf0 // FUNCTION: SHH360 0x8259f0b8
{
	if (m_owner)
	{
		return m_owner->Stun_GetMax();
	}
	return 0.0f;
}
void scripting::TScriptCharacter::Stun_SetBlockDamagePercent(float percent) // FUNCTION: SHH 0x105b9d20 // FUNCTION: SHH360 0x8259f0d8
{
	if (m_owner)
	{
		m_owner->Stun_SetBlockDamagePercent(percent);
	}
}
void scripting::TScriptCharacter::Stun_SetDamageMultiplier(float multi) // FUNCTION: SHH 0x105b9d60 // FUNCTION: SHH360 0x8259f0f0
{
	if (m_owner)
	{
		m_owner->Stun_SetDamageMultiplier(multi);
	}
}
void scripting::TScriptCharacter::Stun_SetTargetDamageMultiplier(float multi, int optionalTargetID) // FUNCTION: SHH 0x105b9da0 // FUNCTION: SHH360 0x825a0480
{
	ICharacter* pTarget = NULL;

	if (optionalTargetID <= 0)
	{


		pTarget = m_scriptData->m_grappleManager->GetPartner(0);

		if (!pTarget)
			pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));
	}
	else
	{

		pTarget = rtti_cast<ICharacter>(TGO::GetObject(optionalTargetID, false));
		if (!pTarget) return;
	}

	if (pTarget)
		pTarget->Stun_SetDamageMultiplier(multi);
}







































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































// FUNCTION: SHH 0x105bbd90 ??$_Push_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@HHU1@UTSortProspectsStalk@@@Z // FUNCTION: SHH360 0x8259f108


































































































// FUNCTION: SHH 0x105bbbf0 ??$_Adjust_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@HHU1@UTSortProspectsStalk@@@Z // FUNCTION: SHH360 0x8259f8d0

























































































// FUNCTION: SHH 0x105bb3d0 ??$make_heap@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@@Z // FUNCTION: SHH360 0x825a1028

























// FUNCTION: SHH 0x105bb840 ??$_Sort_heap@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@@Z // FUNCTION: SHH360 0x825a1148
















































































































































































































































































































































































































































































































































































































































































































































































































































































































// FUNCTION: SHH 0x105bb4d0 ??$_Insertion_sort@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@@Z // FUNCTION: SHH360 0x825a1050
























// FUNCTION: SHH 0x105bb980 ??$_Med3@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@00UTSortProspectsStalk@@@Z // FUNCTION: SHH360 0x8259f718











// FUNCTION: SHH 0x105bb700 ??$_Median@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@00UTSortProspectsStalk@@@Z // FUNCTION: SHH360 0x825a0500
















// FUNCTION: SHH 0x105baa70 ??$_Unguarded_partition@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YA?AU?$pair@PAUTGTargetProspect@@PAU1@@0@PAUTGTargetProspect@@0UTSortProspectsStalk@@@Z // FUNCTION: SHH360 0x825a06d0


























































// FUNCTION: SHH 0x105ba8e0 ??$_Sort@PAUTGTargetProspect@@HUTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0HUTSortProspectsStalk@@@Z // FUNCTION: SHH360 0x825a1208



// FUNCTION: SHH 0x105ba7c0 ??$SortProspects@UTSortProspectsStalk@@@TTargetFinder@@IAEXAAU?$TArray@UTGTargetProspect@@@@AAUTSortProspectsStalk@@@Z // FUNCTION: SHH360 0x825a1360

// FUNCTION: SHH360 0x8259e2d8 ??0TSortProspectsStalk@@QAA@PAUICharacter@@@Z
// FUNCTION: SHH360 0x8259e2e0 ??RTSortProspectsStalk@@QAA_NAAUTGTargetProspect@@0@Z
// FUNCTION: SHH360 0x8259e300 ?Get_TargetLastVisibleTime@TAIBrain@@QBAMXZ
// FUNCTION: SHH360 0x8259e308 ?GetTriggerSequence@ICharacter@@QAAPBUITriggerSequence@@XZ
// FUNCTION: SHH360 0x8259e310 ?Stun_GetCurrent@ICharacter@@QAAMXZ
// FUNCTION: SHH360 0x8259e318 ?Stun_GetPercent@ICharacter@@QAAMXZ
// FUNCTION: SHH360 0x8259e328 ?Stun_GetMax@ICharacter@@QAAMXZ
// FUNCTION: SHH360 0x8259e330 ?Stun_Setup@ICharacter@@QAAXMM@Z
// FUNCTION: SHH360 0x8259e340 ?Stun_SetRegenRate@ICharacter@@QAAXM@Z
// FUNCTION: SHH360 0x8259e348 ?Stun_SetBlockDamagePercent@ICharacter@@QAAXM@Z
// FUNCTION: SHH360 0x8259e350 ?Stun_SetDamageMultiplier@ICharacter@@QAAXM@Z
// FUNCTION: SHH360 0x8259e358 ?GetElapsed@ScriptTimer@@SAMXZ
// FUNCTION: SHH360 0x8259f9e8 ??$_Pop_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@00U1@UTSortProspectsStalk@@PAH@Z
// FUNCTION: SHH360 0x825a05c0 ??$_Make_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@PAH0@Z
// FUNCTION: SHH360 0x825a0640 ??$_Pop_heap_0@PAUTGTargetProspect@@U1@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@0@Z
// FUNCTION: SHH360 0x825a1128 ??$pop_heap@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@@Z
// FUNCTION: SHH360 0x825a1200 ??$sort_heap@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@@Z
// FUNCTION: SHH360 0x825a1330 ??$sort@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@@Z
// FUNCTION: SHH360 0x825a1498 ??$SortProspects@UTSortProspectsStalk@@@TTargetFinder@@QAAXIAAUTSortProspectsStalk@@@Z

// FUNCTION: SHH360 0x832dece0 static ??__Fs_dPreviousSelections@?1??GetStalkTarget@TScriptCharacter@scripting@@QAAH_N@Z@YAXXZ
