#include "TargetProspect.h"
#include "ICharacter.h"
#include "IPickup.h"
#include "GameCharState.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "../../GScriptCore/Scripting.h"
#include "../../../Slayer/Standard/StdMathTrig.h"
#include <float.h>
#include "GCoreReal.h"
#ifdef _XBOX
#include "StdBitField.h"
#endif
#ifdef GetObject
#undef GetObject
#endif
// FUNCTION: SHH 0x106ef220 ?MAbs@@YAFF@Z // FUNCTION: SHH360 0x82675a78
float TSortProspectsDefault::Score(TGTargetProspect& pTarg) // FUNCTION: SHH 0x106ee360 // FUNCTION: SHH360 0x82675aa8
{
	IObject* pObj = TGO::GetObject(pTarg.id, false);
	float distScore = FLT_MAX;
	float angleScore = 0.0f;
	float stateScore = 0.0f;
	if (pObj)
	{
		distScore = pTarg.xzDistSq;
		float maxDist = 300.0f;
		if (pTarg.xzDistSq > maxDist * maxDist)
		{
			distScore *= GCORE_REAL(2.0);
		}

		if (pTarg.type == GTARGETTYPE_CHARACTER)
		{
			ICharacter* pChar = static_cast<ICharacter*>(pObj);
			if (pChar->pState->pLocals->isStunned)
			{
				stateScore += GCORE_REAL(3000.0);
			}
			else if (pChar->pState->IsCurCategory(_sqcat_reaction))
			{
				stateScore += GCORE_REAL(2000.0);
			}

			if (pChar->pState->IsCurCategory(_sqcat_knockdown, _sqcat_knockedfacedown))
			{
				stateScore += GCORE_REAL(5000.0);
			}

			if (pChar->IsDeathInitiated())
			{
				stateScore += GCORE_REAL(10000.0);
			}

			if (pChar->pState->IsCurCategory(_sqcat_attack))
			{
				stateScore -= GCORE_REAL(1000.0);
			}

			if (pMe == TGO::GetPlayer())
			{
				float ctrlX = pMe->m_script->grCtrl_X(0);
				float ctrlZ = pMe->m_script->grCtrl_Z(0);
				float charX = pMe->m_script->grCtrlToChar_X(ctrlX, ctrlZ);
				float charZ = pMe->m_script->grCtrlToChar_Z(ctrlX, ctrlZ);
				TVector vCtrl(charX, 0.0f, charZ);
				if (vCtrl.LengthSquared() > 0.0f)
				{
					TMatrix4 mtx = pMe->Mtx_GetWorld();
					mtx.rl.Set(0.0f, 0.0f, 0.0f);
					TVector vDir = mtx * vCtrl;
					TVector vToTarget = pChar->Mtx_GetPosition() - pMe->Mtx_GetPosition();
					float dot = vDir.Normal() ^ vToTarget.Normal();
					if (dot > GCORE_REAL(0.0))
					{
						distScore -= dot * GCORE_REAL(4000.0) + GCORE_REAL(4000.0);
						angleScore -= dot * GCORE_REAL(4000.0) + GCORE_REAL(4000.0);
						stateScore = 0.0f;
					}
				}
			}
		}
		else
		{
			stateScore += maxDist * maxDist;
		}

		if (pTarg.type & GTARGETTYPE_PICKUP)
		{
			IPickup* pPickup = static_cast<IPickup*>(pObj);
			if (pPickup->ExceedsMaximum(pMe))
			{
				stateScore += GCORE_REAL(5000.0);
			}
			else
			{
				stateScore -= GCORE_REAL(5000.0);
			}
		}
	}

	return distScore + angleScore + stateScore;
}

float TSortProspectsStalk::Score(TGTargetProspect& pTarg) // FUNCTION: SHH 0x106ee920 // STUB: SHH360 0x82675de0
{
	IObject* pObj = TGO::GetObject(pTarg.id, false);
	float distScore = FLT_MAX;
	float angleScore = 0.0f;
	float stateScore = 0.0f;
	float stalkScore = 0.0f;

	if (pObj)
	{
		distScore = pTarg.xzDistSq;
		float maxDist = 300.0f;
		if (pTarg.xzDistSq > maxDist * maxDist)
		{
			distScore *= 3.0;
		}

		if (pTarg.type == GTARGETTYPE_CHARACTER)
		{
			ICharacter* pChar = static_cast<ICharacter*>(pObj);
			if (pChar->pState->pLocals->isStunned)
			{
				stateScore += 3000.0;
			}
			else if (pChar->pState->IsCurCategory(_sqcat_reaction))
			{
				stateScore += 2000.0;
			}

			if (pChar->pState->IsCurCategory(_sqcat_knockdown, _sqcat_knockedfacedown))
			{
				stateScore += 5000.0;
			}

			if (pChar->IsDeathInitiated())
			{
				stateScore += 10000.0;
			}

			if (pChar->pState->IsCurCategory(_sqcat_attack))
			{
				stateScore -= 1000.0;
			}

			if (pMe == TGO::GetPlayer())
			{
				float ctrlX = pMe->m_script->grCtrl_X(0);
				float ctrlZ = pMe->m_script->grCtrl_Z(0);
				float charX = pMe->m_script->grCtrlToChar_X(ctrlX, ctrlZ);
				float charZ = pMe->m_script->grCtrlToChar_Z(ctrlX, ctrlZ);
				TVector vCtrl(charX, 0.0f, charZ);
				if (vCtrl.LengthSquared() > 0.0f)
				{
					TMatrix4 mtx = pMe->Mtx_GetWorld();
					mtx.rl.Set(0.0f, 0.0f, 0.0f);
					TVector vDir = mtx * vCtrl;
					TVector vToTarget = pChar->Mtx_GetPosition() - pMe->Mtx_GetPosition();
					float dot = vDir.Normal() ^ vToTarget.Normal();
					if (dot > 0.0)
					{
						distScore -= dot * 4000.0 + 4000.0;
						angleScore -= dot * 4000.0 + 4000.0;
						stateScore = 0.0f;
					}
				}
			}
		}

		if (pTarg.type & GTARGETTYPE_PICKUP)
		{
			IPickup* pPickup = static_cast<IPickup*>(pObj);
			if (pPickup->ExceedsMaximum(pMe))
			{
				stateScore += 5000.0;
			}
			else
			{
				stateScore -= 5000.0;
			}
		}

		angleScore = static_cast<float>(MAbs(pTarg.angle)) * 500.0;
		int stalkTarget = pMe->pState->pLocals->stalkTarget;
		if (stalkTarget == pTarg.id)
		{
			stalkScore -= 2000.0;
		}
	}

	return distScore + angleScore + stateScore + stalkScore;
}
