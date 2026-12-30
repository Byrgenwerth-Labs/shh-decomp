// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "GameCharState.h"
#include "AI.h"
#include "ICharacter.h"
#include "../../GScriptCore/Scripting.h"
#include "AITools.h"
#include "AIMgr.h"
// include: c:\slayer\PC\SrcCore\GCore
#include "GO.h"
#include "../AIAttributes.h"
#include "CommandManager.h"
#include "CharScriptImplement.h"
#include "GCharGrappling.h"
#include "IWeapon.h"
#include "../AIPathKnowledgeMgr.h"
#include "../AIAttackMgr.h"
#include "TNavMeshOccupier.h"
#ifdef GetObject
#undef GetObject
#endif
#include "DodgeTable.h"
#include "../AIPathFinder.h"
#include "CharacterInventory.h"
#include "TCinematics.h"
#include "TCinematic.h"
#include "../../GScriptCore/ScriptCharacter.h"
#ifdef GetObject
#undef GetObject
#endif
// include: c:\slayer\PC
#ifdef _XBOX
#include <Slayer\standard\StdBitField.h>
#else
#include "Slayer/standard/StdBitField.h"
#endif

















































TAI::TAI() // FUNCTION: SHH 0x105d0890 // FUNCTION: SHH360 0x825b3020
: m_bHandledDeath(false)
, m_pAttributes(0)
, m_pEvents(0)
, m_pDialogMgr(0)
, m_pPathKnowledgeMgr(0)
, m_pWeaponMgr(0)
, m_pAttackMgr(0)
, m_pTarget(0)
, m_pMovement(0)
, m_pWorkingMemory(0)
, m_pBrain(0)
, m_pSensorMgr(0)
, m_pWorldState(0)
, m_pGoalMgr(0)
, m_pNavigationMgr(0)
, m_nSenseFlags(0xffffffff)
, m_bRegistered(false)
, m_bExecutingGoto(false)
, m_pCharacter(0)
, m_elapsed(0.0f)
, m_bDisabled(false)
, m_pLastSequence(0)
, m_counterCharacterID(0)
, m_pCounterSequence(0)
, m_bCurrentlyCountering(false)
, m_dodgeCharacterID(0)
, m_pEnemySrcSequence(0)
, m_dDefensePending(-1)
, m_controlSecX(0.0f)
, m_controlSecZ(0.0f)
, m_controlX(0.0f)
, m_controlZ(0.0f)
, m_pSpecialLaunchTarget(0)
{
}

TAI::~TAI() // FUNCTION: SHH 0x105d0b20 // FUNCTION: SHH360 0x825b3278
{
	DestroyObjects();
	m_pCharacter = 0;
}






bool TAI::Initialize(ICharacter* pCharacter) // FUNCTION: SHH 0x105d0c60 // FUNCTION: SHH360 0x825b05d8
{
	ASSERTMSG(pCharacter, "No Character defined for AI.");
	m_pCharacter = pCharacter;
	Mem_PushCategory("AI", MEMORYGROUP_PROGRAMMING);
	ClearControls();
	CreateObjects();
	m_pWorldState->SetWSProp(WSK_TargetFound, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_AtNode, GetHOBJECT(), WST_HObject, 0);
	m_pWorldState->SetWSProp(WSK_AtNodeType, GetHOBJECT(), WST_EnumNodeType, -1);
	m_pWorldState->SetWSProp(WSK_AtTargetPos, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_CoverStatus, GetHOBJECT(), WST_EnumCoverStatus, 0);
	m_pWorldState->SetWSProp(WSK_DisturbanceExists, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_Idling, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_ReactedToWorldStateEvent, GetHOBJECT(), WST_WorldStateEvent, -1);
	m_pWorldState->SetWSProp(WSK_SurveyedArea, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_TargetIsAimingAtMe, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_TargetIsLookingAtMe, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_TargetIsDead, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_TargetIsSuppressed, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_UsingNode, GetHOBJECT(), WST_HObject, 0);
	m_pWorldState->SetWSProp(WSK_WeaponArmed, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_WeaponLoaded, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_ObjectUsed, GetHOBJECT(), WST_HObject, 0);
	m_pWorldState->SetWSProp(WSK_AtObjectPos, GetHOBJECT(), WST_HObject, 0);
	m_pWorldState->SetWSProp(WSK_ObjectDestroyed, GetHOBJECT(), WST_HObject, 0);
	m_pWorldState->SetWSProp(WSK_AmbushedEnemy, GetHOBJECT(), WST_Bool, 0);










	if (!InitObjects())
	{
		ASSERTMSG(0, "Failed to initialize GOAP AI managers.");
	}
	if (!m_pCharacter->Ghosted())
	{
		TAIMgr::RegisterAI(this);
		m_bRegistered = true;
	}
	Mem_PopCategory("AI");
	UpdateOrientationPlane();
	return true;
}

















































void TAI::Tick(float deltaTime) // FUNCTION: SHH 0x105d1120 // FUNCTION: SHH360 0x825b3308
{
	if (!m_pCharacter)
		return;

	m_elapsed += deltaTime;
	if (m_counterCharacterID)
		UpdateCounterStatus(deltaTime);

	UpdateOrientationPlane();
	TickDodgeScripts();

	m_bExecutingGoto = false;
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetFactFlags(FLAG_Scripted, 1.0f);
	TAIWMFact* pFact = m_pWorkingMemory->FindWMFact(factQuery);
	if (pFact)
		m_bExecutingGoto = true;
#ifdef _XBOX
	if (m_pCharacter->inputId != INPUT_STREAM_INVALID && !m_pCharacter->IsAIControlled())
#else
	if (m_pCharacter->inputId < 4 && !m_pCharacter->IsAIControlled())
#endif
		return;
	if (m_pCharacter->m_script->m_scriptData)
	{
		Mem_PushCategory("AI", MEMORYGROUP_PROGRAMMING);
		TickGoap(m_elapsed);
		Mem_PopCategory("AI");
	}
	m_elapsed = 0.0f;
}

void TAI::Enable(bool bEnabled) // FUNCTION: SHH 0x105d1310 // FUNCTION: SHH360 0x825b0988
{
	m_bDisabled = !bEnabled;
	ClearControls();
}




bool TAI::IsWalkable(const TVector& target, const TVector* pOptionalSource, bool bWalkTo, float clampMax) // FUNCTION: SHH 0x105d1340 // FUNCTION: SHH360 0x825b09a0
{
	ASSERTMSG((target).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (target).x, (target).y, (target).z, __LINE__, __FILE__));
	TAIDebugMgr::IncrementWalkableCounter(this);
	TVector source = pOptionalSource ? *pOptionalSource : m_pCharacter->Mtx_GetPosition();

	float radius = GetCharacter()->GetPrimaryBoundRadius();
	float height = GetCharacter()->GetPrimaryBoundHeight();
	TVector vDelta = target - source;
	m_orientationPlane.ProjectVector(vDelta, vDelta);
	source += vDelta.Normal() * radius;
	radius *= 0.9f;
	float fDistSq = vDelta.LengthSquared();
	if (clampMax > 0.0f && fDistSq > clampMax * clampMax)
		return false;
	return TAIMgr::GetPathFinder()->StraightPathExists(this, target, 0, 0);
}






















bool TAI::GetInfo(const scripting::TSequence* pSequence, TAttackInfo& info) // FUNCTION: SHH 0x105d16c0 // FUNCTION: SHH360 0x825afb20
{
	return m_pCharacter->GetInfo(pSequence, info);
}













bool TAI::Blocking() const // FUNCTION: SHH 0x105d16f0 // FUNCTION: SHH360 0x825b0b78
{
	if (m_pCharacter->pState->IsCurCategory(_sqcat_block) && GetBrain()->Get_IsBlocking())
	{
		return true;
	}

	return false;
}


bool TAI::IsOverriddenSequence(const char* sequence, float* chance) // FUNCTION: SHH 0x105d1750 // FUNCTION: SHH360 0x825b1690
{
	for (int i = 0; i < overrideSequences.Length(); ++i)
	{
		if (!StrCmp(*overrideSequences[i].sequence, sequence))
		{
			if (chance)
				*chance = overrideSequences[i].chance;
			return true;
		}
	}

	return false;
}







bool TAI::Targets(const ICharacter* pTarget, bool bIgnoreState) const // FUNCTION: SHH 0x105d17e0 // FUNCTION: SHH360 0x825afb28
{
	if (!pTarget)
	{
		return false;
	}
	if (pTarget == m_pCharacter)
	{
		return false;
	}
	return TAITools::ShouldAttack(const_cast<TAI*>(this), pTarget->GetID(), true);
}






bool TAI::ExecutingGoto(IObject* pGotoPt) const // FUNCTION: SHH 0x105d1830 // FUNCTION: SHH360 0x825afba0
{
	return m_bExecutingGoto;
}





bool TAI::OfferCounter(ICharacter* pFromCharacter, const char* key, bool bActivate, int coolDownTicks, float chanceToCounterOverride) // FUNCTION: SHH 0x105d1850 // FUNCTION: SHH360 0x825b3440
{
	bool bAccepted = false;
	if (!key && !bActivate)
		ClearCounterStatus();

	for (int n = 0; n < m_dCounterRule.Length(); ++n)
	{
		TAICounterRule& rule = m_dCounterRule[n];
		if (StrICmp(*rule.m_key, key) == 0)
		{
			if (bActivate)
			{
				bool bCounter;
				if (!m_pCharacter->IsAIControlled())
				{
					bCounter = true;
				}
				else if (IsOverriddenSequence(key, &chanceToCounterOverride))
				{
					bCounter = chanceToCounterOverride > 0.0f && TGO::Rand(1.0f) <= chanceToCounterOverride;
				}
				else if (chanceToCounterOverride > 0.0f)
				{
					bCounter = TGO::Rand(1.0f) <= chanceToCounterOverride;
				}
				else
				{
					bCounter = rule.m_chanceUse > 0.0f && TGO::Rand(1.0f) <= rule.m_chanceUse;
				}

				if (bCounter)
				{
					m_pCounterSequence = pFromCharacter->pState->GetCurrentSequence();
					m_dCounterRuleIndex.Add(n);
					m_counterCharacterID = pFromCharacter->GetID();
					m_coolDownTicks = coolDownTicks;
					bAccepted = true;
					m_bPlanningCounter = true;
				}
			}
			else
			{
				for (int i = m_dCounterRuleIndex.Length() - 1; i >= 0; --i)
				{
					if (m_dCounterRuleIndex[i] == n)
						m_dCounterRuleIndex.Remove(i);
				}
				if (m_dCounterRuleIndex.Length() == 0)
					ClearCounterStatus();
			}
		}
	}
	return bAccepted;
}













void TAI::UpdateCounterStatus(float deltaTime) // FUNCTION: SHH 0x105d1ad0 // FUNCTION: SHH360 0x825b2b98
{
	if (m_counterCharacterID)
	{
		ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_counterCharacterID, false));
		if (pCharacter && (pCharacter->pState->GetCurrentSequence() == m_pCounterSequence || m_coolDownTicks > 0))
		{
			if (m_coolDownTicks > 0)
				m_coolDownTicks--;
		}
		else
		{
			ClearCounterStatus();
		}
	}
}














void TAI::ClearCounterStatus() // FUNCTION: SHH 0x105d1b60 // FUNCTION: SHH360 0x825b2360
{
	m_counterCharacterID = 0;
	m_dCounterRuleIndex.Clear();
	m_bPlanningCounter = false;
}





bool TAI::OfferDodge(ICharacter* pFromCharacter, const char* key, bool bActivate, int index) // FUNCTION: SHH 0x105d1ba0 // FUNCTION: SHH360 0x825b3b78
{
	ASSERT(pFromCharacter);
	ASSERT(key);

	if (m_dodgeCharacterID && m_dodgeCharacterID != pFromCharacter->GetID())
		return false;

	if (bActivate)
	{



		ASSERTMSG(index > m_dDefensePending, "Attempting to activate a defense that has already been activated!");
		if (index > m_dDefensePending)
		{
			if (m_dEntries.Length() == 0)
			{
				m_dodgeKey = TIDStringLiteral(key);
				m_dodgeCharacterID = pFromCharacter->GetID();
				m_pEnemySrcSequence = pFromCharacter->pState->GetCurrentSequence();
				GenerateDodgeList(m_dEntries, m_dodgeKey);
			}
			m_dDefensePending++;
		}
	}
	else
	{
		if (m_dDefensePending != -1)
		{





			ASSERTMSG(index == m_dDefensePending, "Attempting to deactivate a defense that has already been deactivated!");
			m_dDefensePending--;
		}
	}

	if (m_dDefensePending < 0)
		ClearDodgeStatus();
	return false;
}















void TAI::AttemptAIDodge(int index) // FUNCTION: SHH 0x105d1eb0 // FUNCTION: SHH360 0x825b2420
{
	ASSERTMSG(index > -1, "Somehow we're dodging off an invalid index. See Graeme.");
	if (m_pCharacter->IsAIControlled() && !m_pCharacter->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted))
	{
		for (int i = 0; i < m_dEntries.Length(); ++i)
		{
			TDodgeEntry* pEntry = m_dEntries[i];
			if (ValidateDodgeEntry(pEntry))
			{
				if (TGO::RandInt(100) <= pEntry->aiDefenseEntries[index].aiDefensePercent)
				{
					if (!m_dEntries[i]->commandScript.IsEmpty())
					{
						m_pCurrentDodge = m_dEntries[i];
						m_pCharacter->ExecuteScript(m_dEntries[i]->commandScript, 0.0f, 0);
					}
					else
					{
						scripting::TSequence* dodge = m_pCharacter->m_script->FindSequence(pEntry->aiDefenseEntries[index].dodgeSequence);






						ASSERTMSG(dodge != NULL, TErrorString("Cannot find dodge sequence %s", pEntry->aiDefenseEntries[index].dodgeSequence.ToCharPtr()));
						if (dodge)
							m_pCharacter->m_script->ExecuteTransition(dodge, pEntry->aiDefenseEntries[index].blend, pEntry->aiDefenseEntries[index].skip, 0, 6, pEntry->aiDefenseEntries[index].blendWeight, false, false);
					}
				}
			}
		}
	}
}





void TAI::GenerateDodgeList(TArray<TDodgeEntry*>& dEntries, const TIDString& key) // FUNCTION: SHH 0x105d21b0 // FUNCTION: SHH360 0x825b3740
{
	for (int t = 0; t < m_pCharacter->m_script->m_dodgeTable.Length(); ++t)
	{
		TDodgeTable* pTable = m_pCharacter->m_script->m_dodgeTable[t];

		ASSERTMSG(pTable, "Dodge table resource must not have loaded correctly. Run AssetScan and try again.");
		for (int e = 0; e < pTable->dodgeEntries.Length(); ++e)
		{
			TDodgeEntry* pEntry = pTable->dodgeEntries[e];
			if (pEntry->attackType == key)
				dEntries.Add(pEntry);
		}
	}

	for (int i = 0; i < dEntries.Length(); ++i)
	{
		for (int j = i + 1; j < dEntries.Length(); ++j)
		{
			if (dEntries[i]->priority < dEntries[j]->priority)
			{
				TDodgeEntry* pTemp = dEntries[i];
				dEntries[i] = dEntries[j];
				dEntries[j] = pTemp;
			}
		}
	}
}








bool TAI::ValidateDodgeEntry(TDodgeEntry* pEntry) // FUNCTION: SHH 0x105d2450 // STUB: SHH360 0x825b1788
{
	ASSERT(pEntry);
	ICharacter* pEnemy = rtti_cast<ICharacter>(TGO::GetObject(m_dodgeCharacterID, false));
	if (!pEnemy)
		return false;

	float dist = (pEnemy->Mtx_GetPosition() - m_pCharacter->Mtx_GetPosition()).Length();
	if (dist < pEntry->minRange || dist > pEntry->maxRange)
		return false;

	float targetAngle = (float)((pEntry->targetAngle * 360) / 256);
	float arcLength = (float)pEntry->arcLength;
	TVector vToEnemy = (pEnemy->Mtx_GetPosition() - m_pCharacter->Mtx_GetPosition()).Normal();
	float myAngle = MATan(m_pCharacter->Mtx_GetWorld().rz.x, m_pCharacter->Mtx_GetWorld().rz.z);
	float enemyAngle = MATan(vToEnemy.x, vToEnemy.z);
	float diffAngle = (myAngle - enemyAngle) * 57.29578f;
	float minAngle = targetAngle - arcLength * 0.5f;
	float maxAngle = targetAngle + arcLength * 0.5f;
	while (diffAngle > maxAngle)
		diffAngle -= 360.0f;
	while (diffAngle < minAngle)
		diffAngle += 360.0f;
	if (minAngle > diffAngle || maxAngle < diffAngle)
		return false;

	if (!pEntry->attacker.IsEmpty() && pEntry->attacker != TIDStringLiteral(pEnemy->m_script->GetScriptName()))
		return false;

	if (pEntry->weapon != TIDStringLiteral("!"))
	{
		IPickup* pWeapon = m_pCharacter->Inventory()->HeldItem();
		if (pWeapon)
		{
			if (pEntry->weapon.IsEmpty())
				return false;
			if (pEntry->weapon != TIDStringLiteral(pWeapon->GetName()))
				return false;
		}
	}

	return true;
}




























void TAI::TickDodgeScripts() // FUNCTION: SHH 0x105d2d50 // FUNCTION: SHH360 0x825b2670
{
	if (m_pEnemySrcSequence)
	{
		ICharacter* pEnemy = rtti_cast<ICharacter>(TGO::GetObject(m_dodgeCharacterID, false));
		if (pEnemy && m_pEnemySrcSequence != pEnemy->pState->GetCurrentSequence())
			ClearDodgeStatus();
	}

	if (m_pCharacter->IsAIControlled())
	{
		if (m_dDefensePending >= 0)
			AttemptAIDodge(m_dDefensePending);
		return;
	}

	for (int i = 0; i < m_dEntries.Length(); ++i)
	{
		if (ValidateDodgeEntry(m_dEntries[i]) && !m_dEntries[i]->commandScript.IsEmpty())
		{
			m_pCurrentDodge = m_dEntries[i];
			m_pCharacter->ExecuteScript(m_dEntries[i]->commandScript, 0.0f, 0);
		}
	}
}


















void TAI::AcceptCurrentDodge() // FUNCTION: SHH 0x105d2ef0 // FUNCTION: SHH360 0x825b2838
{
	ASSERTMSG(m_dDefensePending > -1, "Somehow we're dodging off an invalid index. See Graeme.");
	if (m_pCurrentDodge)
	{
		scripting::TSequence* dodge = m_pCharacter->m_script->FindSequence(m_pCurrentDodge->aiDefenseEntries[m_dDefensePending].dodgeSequence);
		ICharacter* attacker;

		ASSERTMSG(dodge != NULL, TErrorString("Cannot find dodge sequence %s", m_pCurrentDodge->aiDefenseEntries[m_dDefensePending].dodgeSequence.ToCharPtr()));
		if (dodge)
		{
			unsigned char blend = m_pCurrentDodge->aiDefenseEntries[m_dDefensePending].blend;
			unsigned char skip = m_pCurrentDodge->aiDefenseEntries[m_dDefensePending].skip;
			float blendWeight = m_pCurrentDodge->aiDefenseEntries[m_dDefensePending].blendWeight;
			m_pCharacter->m_script->ExecuteTransition(dodge, blend, skip, 0, 6, blendWeight, false, false);

			attacker = rtti_cast<ICharacter>(TGO::GetObject(m_dodgeCharacterID, false));
			if (attacker)
			{
				TIDString attackerSequence = m_pCurrentDodge->aiDefenseEntries[m_dDefensePending].attackerSequence;
				if (!attackerSequence.IsEmpty())
				{
					scripting::TSequence* atkSeq = attacker->m_script->FindSequence(attackerSequence);





					ASSERTMSG(atkSeq != NULL, TErrorString("Cannot find attacker sequence %s", attackerSequence.ToCharPtr()));
					attacker->m_script->ExecuteTransition(atkSeq, blend, skip, 0, 6, blendWeight, false, false);
				}
			}

			m_dEntries.Clear();
			m_pCurrentDodge = 0;
		}
	}
}



















bool TAI::IsButton(int button) const // FUNCTION: SHH 0x105d32a0 // FUNCTION: SHH360 0x825afbc8
{
	ASSERTMSG(button >= 0 && button < COMMAND_COUNT, "Bad button");
	return m_buttonState[button];
}


void TAI::PressButton(int button) // FUNCTION: SHH 0x105d3350 // FUNCTION: SHH360 0x825afc48
{
	if (m_bDisabled || TGO::AIDisabled())
		return;

	GetBrain()->Set_LastStickPressTime(TAITools::GetElapsedTime());

	ASSERTMSG(button >= 0 && button < COMMAND_COUNT, "Bad button.");

	// A place for a breakpoint when the AI presses command 7 (COMMAND_STALK in the bind strings).
	if (button == 7)
	{
		int breakHere = 1;
	}

	m_buttonState[button] = true;
}

void TAI::PressMovementSecondary(const TVector& v, float speed) // FUNCTION: SHH 0x105d3450 // FUNCTION: SHH360 0x825b1b98
{
	PressMovementSecondary(v.x, v.z, speed);
}

void TAI::PressMovementSecondary(float x, float z, float speed) // FUNCTION: SHH 0x105d3480 // STUB: SHH360 0x825b0bb0
{
	TVector v;
	v.x = x;
	v.y = 0.0f;
	v.z = z;

	TVector out;
	Matrix3Transform(&out, &m_pCharacter->pScriptData->inverse_charMatrix, &v);

	out.x = MClamp(out.x, -1.0f, 1.0f);
	out.z = MClamp(out.z, -1.0f, 1.0f);

	m_controlSecX = out.x;
	m_controlSecZ = out.z;
}

void TAI::PressStickSecondary(float x, float z) // FUNCTION: SHH 0x105d35e0 // FUNCTION: SHH360 0x825afce0
{
	x = MClamp(x, -1.0f, 1.0f);
	z = MClamp(z, -1.0f, 1.0f);

	m_controlSecX = x;
	m_controlSecZ = z;
}




void TAI::PressMovement(const TVector& v, float speed) // FUNCTION: SHH 0x105d36e0 // FUNCTION: SHH360 0x825b1ba8
{
	PressMovement(v.x, v.z, speed);
}





void TAI::PressMovement(float x, float z, float speed) // FUNCTION: SHH 0x105d3710 // STUB: SHH360 0x825b0c40
{
	TVector v;
	v.x = x;
	v.y = 0.0f;
	v.z = z;

	if (x != 0.0f || z != 0.0f)
	{
		v.Normalize();
		v *= speed;
	}

	TVector out;
	Matrix3Transform(&out, &m_pCharacter->pScriptData->inverse_charMatrix, &v);

	if (out.LengthSquared() > 0.0f)
	{
		if (MAbs(out.x) > MAbs(out.z))
		{
			if (out.x > 0.0f)
				PressButton(3);
			else
				PressButton(2);
		}
		else
		{
			if (out.z > 0.0f)
				PressButton(0);
			else
				PressButton(1);
		}
	}

	out.x = MClamp(out.x, -1.0f, 1.0f);
	out.z = MClamp(out.z, -1.0f, 1.0f);

	m_controlX = out.x;
	m_controlZ = out.z;
}
















void TAI::PressStick(float x, float z) // FUNCTION: SHH 0x105d39a0 // FUNCTION: SHH360 0x825afd38
{
	x = MClamp(x, -1.0f, 1.0f);
	z = MClamp(z, -1.0f, 1.0f);

	if (MAbs(x) > MAbs(z))
	{
		if (x > 0.0f)
			PressButton(3);
		else
			PressButton(2);
	}
	else
	{
		if (z > 0.0f)
			PressButton(0);
		else
			PressButton(1);
	}

	m_controlX = x;
	m_controlZ = z;
}

void TAI::ClearControls() // FUNCTION: SHH 0x105d3b60 // FUNCTION: SHH360 0x825afec8
{
	for (int i = 0; i < COMMAND_COUNT; ++i)
		m_buttonState[i] = false;

	m_controlX = 0.0f;
	m_controlZ = 0.0f;
	m_controlSecX = 0.0f;
	m_controlSecZ = 0.0f;

	if (m_pCharacter)
		m_pCharacter->m_intendedFacingDir = m_pCharacter->Mtx_GetWorld().rz;
}



















void TAI::Event_Delete() // FUNCTION: SHH 0x105d3c80 // FUNCTION: SHH360 0x825aff98
{
	TAITools::HandleDeadAI(this, false);
	if (m_bRegistered)
	{
		TAIMgr::UnregisterAI(this);
		m_bRegistered = false;
	}
}

void TAI::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x105d64d0 // FUNCTION: SHH360 0x825b3270
{
}

void TAI::Event_Teleport() // FUNCTION: SHH 0x105d3cc0 // FUNCTION: SHH360 0x825affe8
{
	if (GetPathKnowledgeMgr())
		GetPathKnowledgeMgr()->ClearPathKnowledge();

	if (m_pWorkingMemory)
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);
		m_pWorkingMemory->ClearWMFacts(factQuery);

		GetBrain()->Set_InvalidatePath(true);
		GetBrain()->Set_InvalidatePlan(true);
		GetBrain()->Set_InvalidateTarget(true);

		if (m_pCharacter->m_pNavMeshBlocker)
			m_pCharacter->m_pNavMeshBlocker->Tick(m_pCharacter);

		UpdateNavMeshPoly();
	}
}

void TAI::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x105d3e20 // FUNCTION: SHH360 0x825b1bb8
{
	IObject* pAttacker = params.m_pAttacker;
	if (!pAttacker)
		return;

	TAIStimulusRecordCreateStruct damageDesc(STIMTYPE_DamageBullet, GetPosition(), m_pCharacter->id);
	damageDesc.m_eDamageType = DAMAGETYPE_Character;
	damageDesc.m_fDamageAmount = 0.0f;
	if (params.m_pDamage)
		damageDesc.m_fDamageAmount = params.m_pDamage->damage;

	if (pAttacker)
	{
		int nAttackerID = pAttacker->GetID();
		IWeapon* pWeapon = rtti_cast<IWeapon>(pAttacker);
		if (pWeapon)
			nAttackerID = pWeapon->GetOwnerID();

		damageDesc.m_vDamageDir = pAttacker->Mtx_GetPosition() - m_pCharacter->Mtx_GetPosition();
		damageDesc.m_hStimulusTarget = nAttackerID;
		damageDesc.m_hStimulusSource = TAITools::GetAIObjectID(this);
	}

	TAIMgr::GetStimulusMgr()->RegisterStimulus(damageDesc);
	m_fNextSenseUpdate = 0.0f;
}

void TAI::InformEnteringSequence(const scripting::TSequence* pSequence) // FUNCTION: SHH 0x105d3fc0 // FUNCTION: SHH360 0x825b0e78
{
	bool bWasCommitted = m_pLastSequence ? m_pLastSequence->IsDefaultSequenceCategory(_sqcat_fullycommitted) : 0;
	bool bIsCommitted = pSequence ? pSequence->IsDefaultSequenceCategory(_sqcat_fullycommitted) : 0;
	m_pLastSequence = pSequence;

	if (GetAttackMgr() && m_pCharacter && m_pCharacter->pState && !bWasCommitted && bIsCommitted)
	{
		m_pCharacter->pState->ClearBufferedTrans();
		GetAttackMgr()->ClearAttack();
	}
}

void TAI::DebugGetInfo(TArray<TString>& dList) // FUNCTION: SHH 0x105d40a0 // FUNCTION: SHH360 0x825b3d38
{
	if (m_bDisabled)
		dList.Add("AI Disabled For This Character");
	dList.Add(TString("Enemy visible: %s", Enemy() ? "TRUE" : "FALSE"));
	if (m_pCharacter->IsAICinematicDisabled())
	{
		if (m_pCharacter->m_pCinematics)
		{
			if (m_pCharacter->IsAIGotoAllowed())
				dList.Add(TString("While cinematic plays(%.1f/%.1f) AI is disabled, except gotos.", m_pCharacter->m_pCinematics->GetTime(), m_pCharacter->m_pCinematics->GetCurrentCinematic()->GetLastEventTime()));
			else
				dList.Add(TString("While cinematic plays(%.1f/%.1f) AI is disabled, including gotos.", m_pCharacter->m_pCinematics->GetTime(), m_pCharacter->m_pCinematics->GetCurrentCinematic()->GetLastEventTime()));
		}
		else
		{
			if (m_pCharacter->IsAIGotoAllowed())
				dList.Add(TString("While cinematic plays AI is disabled, except gotos."));
			else
				dList.Add(TString("While cinematic plays AI is disabled, including gotos."));
		}
	}
	dList.Add("");
	dList.Add(TString("Control ( X %.2f ) ( Z %.2f )", m_controlX, m_controlZ));
	dList.Add(TString("Control Angle %.2f", m_pCharacter->pState->pLocals->replicatedControls.ctrlAngle));
	for (int i = 0; i < COMMAND_COUNT; ++i)
	{
		if (m_buttonState[i])
		{
			switch (i)
			{
			case 7: dList.Add(TString("Button: %s", "STALK")); break;
			case 6: dList.Add(TString("Button: %s", "JUMP")); break;
			case 4: dList.Add(TString("Button: %s", "PUNCH")); break;
			case 0: dList.Add(TString("Button: %s", "FORWARD")); break;
			case 1: dList.Add(TString("Button: %s", "BACKWARD")); break;
			case 2: dList.Add(TString("Button: %s", "LEFT")); break;
			case 3: dList.Add(TString("Button: %s", "RIGHT")); break;
			case 5: dList.Add(TString("Button: %s", "KICK")); break;
			case 9: dList.Add(TString("Button: %s", "USE")); break;
			default: dList.Add(TString("Button: Unknown index %i", i)); break;
			}
		}
	}
	dList.Add("");
}



























































































bool TAI::IsMoveSafe(const TVector& target, bool bCheckGround, float radiusOfCheck) const // FUNCTION: SHH 0x105d4a00 // STUB: SHH360 0x825b0f28
{
	TVector start = m_pCharacter->Mtx_GetPosition();
	TVector finish = target;
	m_orientationPlane.ProjectPoint(finish);
	TVector vUp = TVector(m_orientationPlane.n * (radiusOfCheck + 16.0f));
	start += vUp;
	finish += vUp;
	TCollision coll;





	ASSERTMSG((start).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (start).x, (start).y, (start).z, __LINE__, __FILE__));
	ASSERTMSG((finish).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (finish).x, (finish).y, (finish).z, __LINE__, __FILE__));
	if (TGO::TestCollision_LineTrace(coll, start, finish, radiusOfCheck, GetCollisionFlags(true), 0, 0))
		return false;
	if (bCheckGround)
	{
		coll.Reset();
		if (!TGO::TestCollision_LineTrace(coll, finish, finish - TVector(m_orientationPlane.n * 72.0f), 0.0f, GetCollisionFlags(true), 0, 0))
			return false;
	}
	return true;
}

bool TAI::IsEnemyDown() const // FUNCTION: SHH 0x105d4870 // FUNCTION: SHH360 0x825b1d40
{
	ICharacter* pEnemy = Enemy();
	if (!pEnemy)
		return false;

	if (pEnemy->m_health.isDead)
		return true;

	if (Enemy()->pScriptData->m_grappleManager->IsFollower())
		return !Enemy()->pScriptData->m_grappleManager->IsPartner(m_pCharacter->GetID());

	if (IsEnemySequenceCat(_sqcat_reaction) && Enemy()->DLG.m_lastHitBy != m_pCharacter->GetID())
		return true;

	return IsEnemySequenceCat(_sqcat_knockdown, _sqcat_knockedfacedown);
}

bool TAI::IsEnemySequenceCat(const TBitField<96>& seq) const // FUNCTION: SHH 0x105d5070 // FUNCTION: SHH360 0x825b12e8
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq))
		return true;
	return false;
}

bool TAI::IsEnemySequenceCat(unsigned int seq) const // FUNCTION: SHH 0x105d50f0 // FUNCTION: SHH360 0x825b1380
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq))
		return true;
	return false;
}

bool TAI::IsEnemySequenceCat(unsigned int seq, unsigned int seq2) const // FUNCTION: SHH 0x105d5140 // FUNCTION: SHH360 0x825b13e0
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq, seq2))
		return true;
	return false;
}

bool TAI::IsEnemySequenceCat(unsigned int seq, unsigned int seq2, unsigned int seq3) const // FUNCTION: SHH 0x105d51c0 // FUNCTION: SHH360 0x825b1450
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq, seq2, seq3))
		return true;
	return false;
}

bool TAI::IsEnemySequenceCat(unsigned int seq, unsigned int seq2, unsigned int seq3, unsigned int seq4) const // FUNCTION: SHH 0x105d5210 // FUNCTION: SHH360 0x825b14b0
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq, seq2, seq3, seq4))
		return true;
	return false;
}

unsigned int TAI::GetCollisionFlags(bool bIncludeObjects) const // FUNCTION: SHH 0x105d10c0 // FUNCTION: SHH360 0x825afac0
{
	unsigned int flags = 1 << PHYSICS_CLASS_SCENE;
	if (m_pCharacter == TGO::GetPlayer())
		flags |= 1 << PHYSICS_CLASS_PLAYER_ONLY;
	else
		flags |= 1 << PHYSICS_CLASS_AI_ONLY;

	if (bIncludeObjects)
		flags |= 1 << PHYSICS_CLASS_DYNAMIC;

	return flags;
}

void TAI::ClearDodgeStatus() // FUNCTION: SHH 0x105d1e60 // FUNCTION: SHH360 0x825b23b8
{
	m_dodgeCharacterID = 0;
	m_dDefensePending = -1;
	m_pEnemySrcSequence = 0;
	m_pCurrentDodge = 0;
	m_dEntries.Clear();
}

void TAI::ModifyAccuracy(float& accuracy) // FUNCTION: SHH 0x105d3240 // FUNCTION: SHH360 0x825afba8
{
	accuracy *= m_pCharacter->GetAI()->GetAttributes()->Get_Accuracy();
}

void TAI::Event_UnGhost() // FUNCTION: SHH 0x105d3c30 // FUNCTION: SHH360 0x825aff58
{
#ifdef _XBOX
	if (!m_bRegistered)
#else
	if (!m_bRegistered && !TAITools::CharacterIsDead(m_pCharacter))
#endif
	{
		TAIMgr::RegisterAI(this);
		m_bRegistered = true;
	}
}

ICharacter* TAI::Enemy() const // FUNCTION: SHH 0x105d49a0 // FUNCTION: SHH360 0x825b00a0
{
	return TAITools::FastCharacterCast(GetBrain()->Get_TargetObject());
}


struct TAIStateBase;
struct TDodgeEntry;

// FUNCTION: SHH 0x105d6590 ??0?$TArray@PAUTAIStateBase@@@@QAE@XZ // FUNCTION: SHH360 0x825b00c0
ICharacter* TAI::LastEnemy() const // FUNCTION: SHH 0x105d49d0 // FUNCTION: SHH360 0x825b00b0
{
	return TAITools::FastCharacterCast(GetBrain()->Get_PreviousTargetObject());
}
// FUNCTION: SHH 0x105d6610 ??1?$TArray@PAUTAIStateBase@@@@UAE@XZ // FUNCTION: SHH360 0x825b1ec0
// FUNCTION: SHH 0x105d6700 ?OnHeapSwitch@?$TArray@PAUTAIStateBase@@@@UAEXXZ // FUNCTION: SHH360 0x825b0118
// FUNCTION: SHH 0x105d6740 ?OnHeapReset@?$TArray@PAUTAIStateBase@@@@UAEXXZ // FUNCTION: SHH360 0x825b1f38
// FUNCTION: SHH 0x105d6d20 ??0?$TArray@PAUTDodgeEntry@@@@QAE@XZ // FUNCTION: SHH360 0x825b0230
// FUNCTION: SHH 0x105d6da0 ??1?$TArray@PAUTDodgeEntry@@@@UAE@XZ // FUNCTION: SHH360 0x825b1fa0
// FUNCTION: SHH 0x105d6e90 ?Clear@?$TArray@PAUTDodgeEntry@@@@QAEXXZ // FUNCTION: SHH360 0x825b2018
// FUNCTION: SHH 0x105d6f10 ?OnHeapSwitch@?$TArray@PAUTDodgeEntry@@@@UAEXXZ // FUNCTION: SHH360 0x825b0288
// FUNCTION: SHH 0x105d6f50 ?OnHeapReset@?$TArray@PAUTDodgeEntry@@@@UAEXXZ // FUNCTION: SHH360 0x825b2060
// FUNCTION: SHH 0x105d7010 ?Add@?$TArray@PAUTDodgeEntry@@@@QAEHABQAUTDodgeEntry@@@Z // FUNCTION: SHH360 0x825b2ea0
// FUNCTION: SHH 0x105d7170 ??_G?$TArray@PAUTAIStateBase@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825b20c8
// FUNCTION: SHH 0x105d7230 ??_E?$TArray@PAUTDodgeEntry@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825b2118
// FUNCTION: SHH 0x105d73c0 ?At@?$TArray@PAUTDodgeEntry@@@@QAEAAPAUTDodgeEntry@@H@Z // FUNCTION: SHH360 0x825b0390
// FUNCTION: SHH 0x105d74b0 ?Expand@?$TArray@PAUTDodgeEntry@@@@AAEXH@Z // FUNCTION: SHH360 0x825b2af0
// FUNCTION: SHH 0x105d7550 ?MoveToNewBuffer@?$TArray@PAUTDodgeEntry@@@@AAEXXZ // FUNCTION: SHH360 0x825b2168
// FUNCTION: SHH 0x105d7600 ?SetAllocLength@?$TArray@PAUTDodgeEntry@@@@QAEXH@Z // FUNCTION: SHH360 0x825b2248
// FUNCTION: SHH 0x105d77b0 ?Allocate@?$TArray@PAUTDodgeEntry@@@@CAPAPAUTDodgeEntry@@H@Z // FUNCTION: SHH360 0x825b0428
// FUNCTION: SHH 0x105d7800 ?Erase@?$TArray@PAUTDodgeEntry@@@@QAEXPAPAUTDodgeEntry@@0@Z // FUNCTION: SHH360 0x825b15c8

template TArray<TAIStateBase*>::TArray();
template TArray<TAIStateBase*>::~TArray();
template void TArray<TAIStateBase*>::OnHeapSwitch();
template void TArray<TAIStateBase*>::OnHeapReset();
template TArray<TDodgeEntry*>::TArray();
template TArray<TDodgeEntry*>::~TArray();
template void TArray<TDodgeEntry*>::Clear();
template void TArray<TDodgeEntry*>::OnHeapSwitch();
template void TArray<TDodgeEntry*>::OnHeapReset();
template int TArray<TDodgeEntry*>::Add(TDodgeEntry* const&);
template TDodgeEntry*& TArray<TDodgeEntry*>::At(int);
template void TArray<TDodgeEntry*>::Expand(int);
template void TArray<TDodgeEntry*>::MoveToNewBuffer();
template void TArray<TDodgeEntry*>::SetAllocLength(int);
template TDodgeEntry** TArray<TDodgeEntry*>::Allocate(int);
template void TArray<TDodgeEntry*>::Erase(TDodgeEntry**, TDodgeEntry**);

// FUNCTION: SHH 0x105d6a90 ??0?$TArray@UTAICounterRule@@@@QAE@XZ // FUNCTION: SHH360 0x825b01b8
template TArray<TAICounterRule>::TArray();
// FUNCTION: SHH 0x105d6b10 ??1?$TArray@UTAICounterRule@@@@UAE@XZ // FUNCTION: SHH360 0x825b2d60
template TArray<TAICounterRule>::~TArray();
// FUNCTION: SHH 0x105d6c10 ?OnHeapSwitch@?$TArray@UTAICounterRule@@@@UAEXXZ // FUNCTION: SHH360 0x825b0210
template void TArray<TAICounterRule>::OnHeapSwitch();
// FUNCTION: SHH 0x105d6c50 ?OnHeapReset@?$TArray@UTAICounterRule@@@@UAEXXZ // FUNCTION: SHH360 0x825b2e08
template void TArray<TAICounterRule>::OnHeapReset();
// FUNCTION: SHH 0x105d71f0 ??_G?$TArray@UTAICounterRule@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825b2fd0

// FUNCTION: SHH 0x105d6800 ??0?$TArray@USequenceWithChance@TAI@@@@QAE@XZ // FUNCTION: SHH360 0x825b0138
template TArray<TAI::SequenceWithChance>::TArray();
// FUNCTION: SHH 0x105d6880 ??1?$TArray@USequenceWithChance@TAI@@@@UAE@XZ // FUNCTION: SHH360 0x825b2c30
template TArray<TAI::SequenceWithChance>::~TArray();
// FUNCTION: SHH 0x105d6980 ?OnHeapSwitch@?$TArray@USequenceWithChance@TAI@@@@UAEXXZ // FUNCTION: SHH360 0x825b0190
template void TArray<TAI::SequenceWithChance>::OnHeapSwitch();
// FUNCTION: SHH 0x105d69c0 ?OnHeapReset@?$TArray@USequenceWithChance@TAI@@@@UAEXXZ // FUNCTION: SHH360 0x825b2cd0
template void TArray<TAI::SequenceWithChance>::OnHeapReset();
// FUNCTION: SHH 0x105d71b0 ??_G?$TArray@USequenceWithChance@TAI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825b2f80
// FUNCTION: SHH 0x105d7270 ?At@?$TArray@USequenceWithChance@TAI@@@@QAEAAUSequenceWithChance@TAI@@H@Z // FUNCTION: SHH360 0x825b02e8
template TAI::SequenceWithChance& TArray<TAI::SequenceWithChance>::At(int);
// FUNCTION: SHH 0x105d7360 ??$Destroy@PAUSequenceWithChance@TAI@@@opt@@YAXPAUSequenceWithChance@TAI@@0@Z // FUNCTION: SHH360 0x825b2ac0
template void opt::Destroy<TAI::SequenceWithChance*>(TAI::SequenceWithChance*, TAI::SequenceWithChance*);
// FUNCTION: SHH 0x105d64e0 ?IsCurCategory@TCharState@@QBE_NIIII@Z // STUB: SHH360 0x825b0510

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x825afa88 ?Set_InvalidateTarget@TAIBrain@@QAAX_N@Z
// FUNCTION: SHH360 0x825afa90 ?Get_PreviousTargetObject@TAIBrain@@QBAIXZ
// FUNCTION: SHH360 0x825afa98 ?Get_IsBlocking@TAIBrain@@QBA_NXZ
// FUNCTION: SHH360 0x825afaa0 ?Set_LastStickPressTime@TAIBrain@@QAAXM@Z
// FUNCTION: SHH360 0x825afaa8 ?GetPathKnowledgeMgr@TAI@@QBAPAUTAIPathKnowledgeMgr@@XZ
// FUNCTION: SHH360 0x825afab8 ?GetCharacter@TAI@@QBAPAUICharacter@@XZ
// FUNCTION: SHH360 0x825b01b0 ?Length@?$TArray@USequenceWithChance@TAI@@@@QBAHXZ
// FUNCTION: SHH360 0x825b02a8 ?Length@?$TArray@PAUTDodgeEntry@@@@QBAHXZ
// FUNCTION: SHH360 0x825b02b0 ?IsPtrType@?$type_utils@PAUTDodgeEntry@@@@SA_NXZ
// FUNCTION: SHH360 0x825b02b8 ?IsInGlobalHeap@?$type_utils@PAUTDodgeEntry@@@@SA_NPBUTDodgeEntry@@@Z
// FUNCTION: SHH360 0x825b02c0 ?Begin@?$TArray@PAUTAIStateBase@@@@QAAPAPAUTAIStateBase@@XZ
// FUNCTION: SHH360 0x825b02c8 ?Begin@?$TArray@USequenceWithChance@TAI@@@@QAAPAUSequenceWithChance@TAI@@XZ
// FUNCTION: SHH360 0x825b02d0 ?End@?$TArray@USequenceWithChance@TAI@@@@QAAPAUSequenceWithChance@TAI@@XZ
// FUNCTION: SHH360 0x825b0370 ?Begin@?$TArray@PAUTDodgeEntry@@@@QAAPAPAUTDodgeEntry@@XZ
// FUNCTION: SHH360 0x825b0378 ?End@?$TArray@PAUTDodgeEntry@@@@QAAPAPAUTDodgeEntry@@XZ
// FUNCTION: SHH360 0x825b0418 ?Length@?$TArray@PAUTAIStateBase@@@@QBAHXZ
// FUNCTION: SHH360 0x825b0420 ??$DestroyOpt@PAPAUTAIStateBase@@@detail@opt@@YAXPAPAUTAIStateBase@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825b0450 ??$DestroyOpt@PAPAUTDodgeEntry@@@detail@opt@@YAXPAPAUTDodgeEntry@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825b0458 ??1SequenceWithChance@TAI@@QAA@XZ
// FUNCTION: SHH360 0x825b0460 ??$UninitializedCopyOpt@PAPAUTDodgeEntry@@PAPAU1@@detail@opt@@YAXPAPAUTDodgeEntry@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825b0488 ??$MoveOpt@PAUTDodgeEntry@@@detail@opt@@YAXPAPAUTDodgeEntry@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825b1518 ??A?$TArray@USequenceWithChance@TAI@@@@QAAAAUSequenceWithChance@TAI@@H@Z
// FUNCTION: SHH360 0x825b1520 ??A?$TArray@PAUTDodgeEntry@@@@QAAAAPAUTDodgeEntry@@H@Z
// FUNCTION: SHH360 0x825b1528 ?End@?$TArray@PAUTAIStateBase@@@@QAAPAPAUTAIStateBase@@XZ
// FUNCTION: SHH360 0x825b1540 ??$Destroy@PAPAUTAIStateBase@@@opt@@YAXPAPAUTAIStateBase@@0@Z
// FUNCTION: SHH360 0x825b1548 ??$Destroy@PAPAUTDodgeEntry@@@opt@@YAXPAPAUTDodgeEntry@@0@Z
// FUNCTION: SHH360 0x825b1550 ??$UninitializedCopy@PAPAUTDodgeEntry@@PAPAU1@@opt@@YAXPAPAUTDodgeEntry@@00@Z
// FUNCTION: SHH360 0x825b1578 ??_GSequenceWithChance@TAI@@QAAPAXI@Z
// FUNCTION: SHH360 0x825b1670 ??$Move@PAPAUTDodgeEntry@@PAPAU1@@opt@@YAXPAPAUTDodgeEntry@@00@Z
// FUNCTION: SHH360 0x825b21f8 ??$DestroyOpt@PAUSequenceWithChance@TAI@@@detail@opt@@YAXPAUSequenceWithChance@TAI@@0U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH360 0x825b04a8 ?IsDefaultSequenceCategory@TSequence@scripting@@QBA_NI@Z
