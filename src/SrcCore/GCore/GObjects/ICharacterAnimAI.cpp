// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\StdBitField.h>
#else
#include "Slayer/standard/StdBitField.h"
#endif
#include "../../GScriptCore/Scripting.h"
#include "ICharacterAnimAI.h"
#include "ICharacter.h"
#include "../TGameFacialAnimation.h"
#include <math.h>
// include: c:\slayer\PC
#include "GO.h"
#include "GameCharState.h"
#include "IStreamedCinematicManager.h"
#include "StdMathTransform.h"
#include "StdMathTrig.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "StdDynArray.hpp"
#include "GOTypes.h"
#include "GCoreReal.h"
































float TSimpleADSR::GetValueAtTime(float time) // FUNCTION: SHH 0x1055e870 // FUNCTION: SHH360 0x82562478
{
	if (time < m_attackTime)
		return time / m_attackTime * m_attackValue;
	else if (time < m_decayTime)
		return (time - m_attackTime) / (m_decayTime - m_attackTime) * (m_decayValue - m_attackValue) + m_attackValue;
	else if (time < m_sustainTime)
		return (time - m_decayTime) / (m_sustainTime - m_decayTime) * (m_sustainValue - m_decayValue) + m_decayValue;
	else if (time < m_releaseTime)
		return (m_releaseTime - time) * m_sustainValue / (m_releaseTime - m_sustainTime);
	else
		return 0.0f;
}








































inline float TSimpleLFO::GetValueAtTime(float time) // FUNCTION: SHH 0x1055e9d0 // FUNCTION: SHH360 0x82562588
{
	if (m_type == LFO_NONE)
	{
		return m_median + m_amplitude;
	}
	else
	{
		float phase = time / m_frequency;
		phase -= static_cast<int>(phase);

		switch (m_type)
		{
		case LFO_SINE:
			phase *= 6.28318531f;
			phase = sin(phase);
			break;
		case LFO_SQUARE:
			if (phase < 0.5)
				phase = 1.0f;
			else
				phase = -1.0f;
			break;
		case LFO_TRIANGLE:
			int quadrant = static_cast<int>(phase * GCORE_REAL(4.0));
			switch (quadrant)
			{
			case 1:
			case 2:
				phase = GCORE_REAL(0.5) - phase;
				break;
			case 3:
				phase -= GCORE_REAL(1.0);
				break;
			}
			phase /= GCORE_REAL(0.25);
		}
		return phase * m_amplitude + m_median;
	}
}

















static TSimpleADSR emotionADSR;
static TRotator emotionRot;
static TSimpleLFO emotionLFO;

void SetHeadEmotion() // FUNCTION: SHH 0x1055d920 // STUB: SHH360 0x825626c8
{
	if (!emotionADSR.Tick(0.02f))
	{
		emotionADSR.Set(1.0f, 0.1f, 1.0f, 0.1f, 1.0f, 1.0f, 1.5f);
		emotionLFO.Set(0.35f, 0.5f, TSimpleLFO::LFO_SINE, 0.0f);
	}
	emotionRot.m_yaw = emotionADSR.GetValue() * emotionLFO.GetValueAtTime(emotionADSR.m_time);
}







float ICharacter::HowWellCanISeeObject(IObject* pObject, float rangeInInches, float FOVInDegrees, bool bPerformLineOfSightTrace) // FUNCTION: SHH 0x1055da80 // FUNCTION: SHH360 0x82563160
{
	TVector eyePos = m_headtrackmgr.HeadPosition();

	TVector objPos;
	ICharacter* pCharTarget = rtti_cast<ICharacter>(pObject);
	if (pCharTarget)
	{
		objPos = pCharTarget->m_headtrackmgr.HeadPosition();
	}
	else
	{
		objPos = TGO::GetEyeLocation(pObject);
	}

	TVector lineOfSight = objPos - eyePos;
	float distance = lineOfSight.Length();
	if (distance <= rangeInInches)
	{
		TVector normalLOS = lineOfSight / distance;
		float dot = Mtx_GetWorld().rz ^ normalLOS;
		float angle = MACos(dot) * 57.29578f * 2.0f;

		if (angle < FOVInDegrees)
		{
			if (bPerformLineOfSightTrace)
			{






				ASSERTMSG((eyePos).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", eyePos.x, eyePos.y, eyePos.z, __LINE__, __FILE__));
				ASSERTMSG((objPos).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", objPos.x, objPos.y, objPos.z, __LINE__, __FILE__));

				TCollision coll;
				TArray<IObject*> ignore;
				ignore.Add(this);
				ignore.Add(pObject);
				IObject* hit;
				if (TGO::TestCollision_LineTrace(coll, eyePos, objPos, 0.0f, 0x6001c, &hit, &ignore))
				{
					return 0.0f;
				}
			}
			float facing = (normalLOS ^ pObject->Mtx_GetWorld().rz) * -GCORE_REAL(0.5) + GCORE_REAL(0.5);
			return 1.0f - (angle / FOVInDegrees + distance / rangeInInches + facing) * 0.33f;
		}
	}






	return 0.0f;
}



























void ICharacter::AnimateHead(float elapsed) // FUNCTION: SHH 0x1055e0a0 // FUNCTION: SHH360 0x82562c60
{
	if (Ghosted())
		return;

	bool bInCinematic = IStreamedCinematicManager::IsStreamingCinePlaying() != 0;
	bool bDead = !bInCinematic && (!GetAI() || m_health.isDead || m_health.current <= 0.0);

	if (!bInCinematic)
	{
		IObject* camera = TGO::GetCamera();
		float distFromCamSquared = (camera->Mtx_GetWorld().rl - Mtx_GetPosition()).LengthSquared();
		if (distFromCamSquared > m_animateHeadMaxCamDist * m_animateHeadMaxCamDist)
			return;
	}

	if (!bDead && true)
	{
		float time = TGO::GetTotalElapsedGameTime();
		float elapsed = TGO::GetElapsedTimeThisFrame();

		if (!bInCinematic && true && !pState->IsCurCategory(17, 14) && !pState->pLocals->isStunned)
		{
			m_headtrackmgr.Update(this, elapsed);
		}
		else if (GetFA().GetHeadTrackOn())
		{
			GetFA().HeadTrackOff();
		}
	}
	else
	{
		GetFA().DisableHeadTracking();
	}
}










const char* ICharacter::GetExpressionNameFromAnimationCategory() // FUNCTION: SHH 0x1055e2c0 // FUNCTION: SHH360 0x82562f50
{
	bool bStartAnim = m_script->Sequence_GetTick(0) < 4;

	if (pState->pLocals->isStunned)
		return "EXP_DEAD";
#ifdef _XBOX
	if (bStartAnim)
	{
		TBitField<96> pain(_sqcat_reaction, _sqcat_knockdown, _sqcat_knockedfacedown, _sqcat_wallsplat);
		if (m_script->CurSequence_IsCategories(pain, -1))
			return "EXP_PAIN";
	}

	TBitField<96> anger(_sqcat_attack, _sqcat_grab);
	if (m_script->CurSequence_IsCategories(anger, -1))
		return "EXP_ANGER";
	if (m_script->CurSequence_IsCategories(TBitField<96>(_sqcat_grabreact), -1))
		return "EXP_ANGER";
	if (m_script->CurSequence_IsCategories(TBitField<96>(_sqcat_falling), -1))
		return "EXP_SURPRISE";

	TBitField<96> determined(_sqcat_block, _sqcat_stalk, _sqcat_suspended, _sqcat_interaction, _sqcat_inair);
	if (m_script->CurSequence_IsCategories(determined, -1))
		return "EXP_DETERMINED";
#else
	else if (bStartAnim && m_script->CurSequence_IsCategories(TBitField<96>(2, 14, 17, 18), -1))
		return "EXP_PAIN";
	else if (m_script->CurSequence_IsCategories(TBitField<96>(7, 15), -1))
		return "EXP_ANGER";
	else if (m_script->CurSequence_IsCategories(TBitField<96>(16), -1))
		return "EXP_ANGER";
	else if (m_script->CurSequence_IsCategories(TBitField<96>(5), -1))
		return "EXP_SURPRISE";
	else if (m_script->CurSequence_IsCategories(TBitField<96>(4, 6, 10, 13, 9), -1))
		return "EXP_DETERMINED";
#endif

	return 0;
}

void ICharacter::PlayFacialSequence(const char* name, unsigned char iSpeed) // FUNCTION: SHH 0x1055e490 // FUNCTION: SHH360 0x825627d0
{
	GetFA().PlaySequence(name, iSpeed);
}



void ICharacter::PlayExpression(const char* name, float duration, float interpTime) // FUNCTION: SHH 0x1055e500 // FUNCTION: SHH360 0x82562810
{
	GetFA().SetExpression(name, duration, interpTime);
}

void ICharacter::SetMood(const char* moodName) // FUNCTION: SHH 0x1055e530 // FUNCTION: SHH360 0x82562868
{
	GetFA().SetExpression(moodName, 0.0f, 0.2f);
}
// FUNCTION: SHH 0x1055ebb0 ??0?$TBitField@$0GA@@@QAE@I@Z // FUNCTION: SHH360 0x82562dd8
template TBitField<96>::TBitField(unsigned int);
// FUNCTION: SHH 0x1055ec20 ?Set@?$TBitField@$0GA@@@QAEXI@Z // FUNCTION: SHH360 0x825628c8
template void TBitField<96>::Set(unsigned int);

// FUNCTION: SHH360 0x82562428 ??0TRotator@@QAA@XZ
// FUNCTION: SHH360 0x82562430 ?GetHeadTrackOn@TGameFacialAnimation@@QAAAA_NXZ
// FUNCTION: SHH360 0x82562438 ?Reset@TSimpleADSR@@QAAXXZ
// FUNCTION: SHH360 0x82562448 ?Set@TSimpleADSR@@QAAXMMMMMMM@Z
// FUNCTION: SHH360 0x82562528 ?Tick@TSimpleADSR@@QAA_NM@Z
// FUNCTION: SHH360 0x82562550 ?GetValue@TSimpleADSR@@QAAMXZ
// FUNCTION: SHH360 0x82562558 ?Reset@TSimpleLFO@@QAAXXZ
// FUNCTION: SHH360 0x82562568 ?Set@TSimpleLFO@@QAAXMMW4ELFOType@1@M@Z
// FUNCTION: SHH360 0x82562c20 ?HeadPosition@TCharacterHeadTracker@@QBA?AUTVector@@XZ
// FUNCTION: SHH360 0x82562c40 ??0TSimpleADSR@@QAA@XZ
// FUNCTION: SHH360 0x82562c50 ??0TSimpleLFO@@QAA@XZ

// FUNCTION: SHH360 0x82562ad8 ?Set@?$TBitField@$0GA@@@QAAXIIIII@Z
// FUNCTION: SHH360 0x825629c8 ?Set@?$TBitField@$0GA@@@QAAXIIII@Z
// FUNCTION: SHH360 0x82562ef8 ??0?$TBitField@$0GA@@@QAA@IIIII@Z
// FUNCTION: SHH360 0x82562ea8 ??0?$TBitField@$0GA@@@QAA@IIII@Z
// FUNCTION: SHH360 0x82562e68 ??0?$TBitField@$0GA@@@QAA@II@Z
