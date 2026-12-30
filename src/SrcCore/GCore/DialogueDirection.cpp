// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\StdBitField.h>
#else
#include "Slayer/standard/StdBitField.h"
#endif
#include "DialogueEngine.h"
#include "TTargetConditionBase.h"
#include "../GScriptCore/Scripting.h"
#include "StdDynArray.hpp"
#include "StdMem_Helper.h"
// include: c:\slayer\PC
#include "GO.h"
#include "IAnimatedMesh.h"
#include "ICharacter.h"
#include "TGameFacialAnimation.h"
#include "../GMesh/GMMesh.h"
#include "../../Slayer/Standard/StdPhoneme.h"
#include "GObjects/XMLSpecialFXManager.h"
#include "GCoreReal.h"















TString TDialogueEvent::Desc() // FUNCTION: SHH 0x1011df90 // FUNCTION: SHH360 0x82265e90
{
	TDialogueEngine* engine = TGO::Interface_DialogueEngine();


	TString head("Event - [%s] [time: %.2f  dur: %.2f  word: %d  index: %d  tag: %s] ", "---", m_startTime, m_duration, m_startAfterWord, m_index, *m_tag);
	switch (m_type)
	{
	case DD_Camera:
	{
		TCameraDirection& direction = engine->DialogueDirections.m_cameraDirections[m_index];
		return head + direction.Desc();
	}
	case DD_Animation:
	{
		TAnimationDirection& direction = engine->DialogueDirections.m_animationDirections[m_index];
		return head + direction.Desc();
	}
	case DD_Event:
	{
		TEventDirection& direction = engine->DialogueDirections.m_eventDirections[m_index];
		return head + direction.Desc();
	}
	case DD_Sound:
	{
		TSoundDirection& direction = engine->DialogueDirections.m_soundDirections[m_index];
		return head + direction.Desc();
	}
	default:
		return head + TString("UNRECOGNIZED");
	}
}



bool TDialogueEvent::IsEventMoreRecent(const TDialogueEvent* newEvent, const TDialogueEvent* oldEvent, float currentTime) // FUNCTION: SHH 0x1011e280 // FUNCTION: SHH360 0x82265410
{
	if (!newEvent)
		return false;
	if (!oldEvent)
		return true;
	float elapsed = currentTime - oldEvent->m_lastTimeTriggered;
	return elapsed > 0.0 || (elapsed == 0.0 && newEvent->m_count > oldEvent->m_count);
}


static inline int ClampStartWord(unsigned short startAfterWord, int lastWord)
{
	return startAfterWord <= lastWord ? startAfterWord : lastWord;
}

void TDialogueEvent::QueryEvent(int index, float startTime, float currentTime, float delta, TDialogueEngine& engine) // FUNCTION: SHH 0x1011e300 // FUNCTION: SHH360 0x82266e08
{
	float elapsed = currentTime - startTime;




	if (m_startTime == 0.0f && m_startAfterWord != 0)
	{
		int i = engine.FindPlayingIndex(index);
		if (i >= 0)
		{
			TPhonemeData* pPhonemeData = engine.Playing[i].Phonemes;
			if (!pPhonemeData)
				pPhonemeData = engine.GetPhonemeData(*engine.Lines[index].SoundName);

			if (pPhonemeData && pPhonemeData->GetWordCount() > 0)
			{
				unsigned short startAfterWord = ClampStartWord(static_cast<unsigned short>(m_startAfterWord), pPhonemeData->GetWordCount() - 1);
				TPhonemeWord* word = pPhonemeData->GetWord(startAfterWord);
				m_startTime = MMin(static_cast<float>(word->GetStartTime() + GCORE_REAL(1.0)), word->GetFinishTime());
			}

			if (m_startTime == 0.0f)
			{
				TString string = engine.Lines[index].GetLocalizedText().ASCIIString();
				const char* text = *string;
				int wordCount = 1;
				while (*text++)
				{
					if (*text == ' ')
						wordCount++;
				}
				float duration = engine.Playing[i].StopTime - engine.Playing[i].StartTime;
#ifdef _XBOX
				m_startTime = (static_cast<float>(MMin(wordCount, m_startAfterWord)) / wordCount) * duration;
#else
				m_startTime = static_cast<float>((duration / static_cast<float>(wordCount)) * static_cast<float>(MMin(wordCount, m_startAfterWord)));
#endif

				if (!engine.m_bSkipping)
				{
					const char* szRef = engine.Lines[index].GetLocalizedText().ASCIIString().GetBufPtr();
					g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"Unable to find word index '%d' in phoneme data (text reference '%s'), estimating event start time at %.2f seconds.", m_startAfterWord, szRef ? szRef : "Unknown", m_startTime));
				}
			}
		}
		else
		{
			m_startTime = 1.0f;
		}
	}

#ifdef _XBOX
	if (m_startTime <= elapsed && ((m_duration <= 0.0f && m_startTime > elapsed - delta) || (m_duration > 0.0f && m_startTime + m_duration > elapsed)))
#else
	if (m_startTime <= elapsed && ((m_duration <= 0.0f && m_startTime > elapsed - delta) || (m_duration > 0.0f && elapsed < m_startTime + m_duration)))
#endif
	{
		switch (m_type)
		{
		case DD_Camera:
			if (engine.m_bSkipping)
				break;
			if (!IsEventMoreRecent(this, engine.CurrentCameraEvent, currentTime))
				break;
			if (index == engine.CurrentLineIndex)
			{
				ASSERTMSG(m_index >= 0 && m_index < engine.DialogueDirections.m_cameraDirections.Length(), TErrorString("Camera direction index %d out of bounds!", m_index));
				const TCameraDirection& CD = engine.DialogueDirections.m_cameraDirections[m_index];
				if (&CD != engine.CurrentCameraDirection)
				{
					engine.CurrentCameraEvent = this;
					m_lastTimeTriggered = currentTime;
					CD.Activate(m_tag, engine);
				}
				engine.CurrentCameraFocusTag = m_tag;
				break;
			}
			break;

		case DD_Animation:
			if (engine.m_bSkipping && !engine.m_bTriggerSkipEvents)
				break;
			if (!IsEventMoreRecent(this, engine.CurrentAnimationEvent, currentTime))
				break;
			if (m_index < engine.DialogueDirections.m_animationDirections.Length())
			{
				const TAnimationDirection& AD = engine.DialogueDirections.m_animationDirections[m_index];
				if (&AD != engine.CurrentAnimationDirection)
				{
					engine.CurrentAnimationEvent = this;
					m_lastTimeTriggered = currentTime;
					AD.Activate(m_tag, engine, m_duration);
				}
			}
			else
			{
				Warning(WARNING_Design, TString((char*)"Animation direction index %d out of bounds (%d entries)!", m_index, engine.DialogueDirections.m_animationDirections.Length()));
			}
			break;

		case DD_Event:
		{
			const TEventDirection& ED = engine.DialogueDirections.m_eventDirections[m_index];
			m_lastTimeTriggered = currentTime;
			ED.Activate(m_tag, engine);
			engine.CurrentEvent = ED.m_event;
		}
		break;

		case DD_Sound:
			if (engine.m_bSkipping)
				break;
			if (!IsEventMoreRecent(this, engine.CurrentSoundEvent, currentTime))
				break;
			{
				const TSoundDirection& SD = engine.DialogueDirections.m_soundDirections[m_index];
				if (&SD != engine.CurrentSoundDirection)
				{
					engine.CurrentSoundEvent = this;
					m_lastTimeTriggered = currentTime;
					SD.Activate(m_tag, engine);
				}
			}
			break;
		}
	}
}






void TDialogueLine::TickDialogueLine(int index, float startTime, float currentTime, float delta, TDialogueEngine& engine) // FUNCTION: SHH 0x1011ecb0 // FUNCTION: SHH360 0x822673b8
{
	for (TSList<TDialogueEvent>::iterator iter = DialogueEvents.begin(); iter != DialogueEvents.end(); ++iter)
		iter.pNode->item.QueryEvent(index, startTime, currentTime, delta, engine);
}




void TAnimationDirection::Activate(TString& tag, TDialogueEngine& engine, float duration) const // FUNCTION: SHH 0x1011ed30 // FUNCTION: SHH360 0x82266028
{
	float boneAnimDuration = 0.0f;

	engine.CurrentAnimationDirection = const_cast<TAnimationDirection*>(this);
	engine.CurrentAnimationDirectionTag = tag;

	IObject* pObject = engine.GetActorFromTag(tag);
	ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
	TGMMesh* pMesh = pObject->Mesh();
	float tweenTime = (m_tweenIn > 0.0f) ? m_tweenIn : 0.2f;

	if (pMesh && pMesh->GetSkelInst() && m_animName.Length() && pCharacter)
	{
		scripting::TSequence* pSequence = pCharacter->FindSequence(*m_animName);
		if (pSequence)
		{
			boneAnimDuration = tweenTime + pSequence->GetAnimDuration();
			if (!engine.m_bSkipping || !pSequence->GetDefaultSequenceCategory().IsSet(_sqcat_idle, _sqcat_idletrans))
			{
				pCharacter->TriggerToSequence(pSequence, tweenTime, 0, false, 1.0f);
			}
		}
		else
		{
			g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"Animation '%s' does not exist on character '%s' [%s]", *m_animName, pCharacter->m_instanceName.ToCharPtr(), *pCharacter->m_SpeakerTag));
		}
	}
	if (duration == 0.0f)
		duration = (boneAnimDuration != 0.0f) ? boneAnimDuration : 1.0f;
	if (pCharacter)
	{
		if (!pCharacter->GetFA().ShouldHeadTrackDuringGestures())
		{
			TTargetConditionBase* pTCB = pCharacter->m_headtrackmgr.GetTargetSelector().GetConditionWithName("TTC_DialogDirectorControl");
			TTC_DialogDirectorControl* pDDC = rtti_cast<TTC_DialogDirectorControl>(pTCB);
			if (pDDC)
			{
#ifdef _XBOX
				float fBlocktime = (duration > 2.0) ? (duration - 2.0f) : duration;
#else
				float fBlocktime = (duration > 2.0) ? (duration - 2.0) : duration;
#endif
				pDDC->DisableForExpressiveHeadMovement(true, fBlocktime);
			}
		}
		for (int i = 0; i < 4; ++i)
		{
			const TMorphDirection& MD = m_morphs[i];
			if (MD.m_weight != 0.0f)
			{
				pCharacter->GetFA().Set(i, MD.m_frame, MD.m_tweenIn, duration, false);
			}
		}

		if (m_expression > 0)
			pCharacter->GetFA().SetExpression(*engine.Expressions[m_expression - 1].Name, duration, tweenTime);
	}
}





























































void TCameraDirection::Activate(TString& tag, TDialogueEngine& engine) const // FUNCTION: SHH 0x1011f120 // FUNCTION: SHH360 0x82265478
{
	engine.CurrentCameraDirection = const_cast<TCameraDirection*>(this);

}



void TSoundDirection::Activate(TString& tag, TDialogueEngine& engine) const // FUNCTION: SHH 0x1011f140 // FUNCTION: SHH360 0x82265480
{
	engine.CurrentSoundDirection = const_cast<TSoundDirection*>(this);


}

float GetFloatValueFromDOFArg(const TString& DOF_args, int& i) // FUNCTION: SHH 0x1011f160 // FUNCTION: SHH360 0x82265488
{
	++i; int startIndex = i;
	int nLength = DOF_args.Length();
	for (; i < nLength && (DOF_args[i] == '.' || IsDigit(DOF_args[i])); ++i) {}
	ASSERTMSG(i>startIndex, TErrorString("Malformed D.O.F. trigger command in dialogue engine"));
	return DOF_args.Mid(startIndex, i - startIndex).ToFloat();
}

int GetSlongValueFromDOFArg(const TString& DOF_args, int& i) // FUNCTION: SHH 0x1011f2d0 // FUNCTION: SHH360 0x82265590
{
	++i; int startIndex = i;
	int nLength = DOF_args.Length();
	for (; i < nLength && IsDigit(DOF_args[i]); ++i) {}
	ASSERTMSG(i>startIndex, TErrorString("Malformed D.O.F. trigger command in dialogue engine"));
	return DOF_args.Mid(startIndex, i - startIndex).ToInt();
}



void TEventDirection::Activate(TString& tag, TDialogueEngine& engine) const // FUNCTION: SHH 0x1011f420 // FUNCTION: SHH360 0x822662f0
{
	if (m_value == -1)
	{




		if (m_event.Left(7) == TString("SHV_DOF"))
		{
			TString DOF_args(&(*m_event)[7]);
			DOF_args.ToUpper();
			float Near = -1.0f;
			float FocusPoint = -1.0f;
			float Far = -1.0f;
			float Power = -1.0f;
			float rampTime = -1.0f;
			bool bEnabled = true;
			for (int i = 0, strLen = DOF_args.Length() - 1; i < strLen; )
			{
				ASSERTMSG(DOF_args[i] == '_', TErrorString("Malformed D.O.F. trigger command in dialogue engine"));
				i++;
				switch (DOF_args[i])
				{
				case 'E':
				{
					ASSERTMSG(i < strLen, TErrorString("Malformed D.O.F. trigger command in dialogue engine"));
					i++;
					bEnabled = (DOF_args[i] == 'T');
					i++;
					break;
				}
				case 'N':
				{
					Near = GetFloatValueFromDOFArg(DOF_args, i);
					break;
				}
				case 'F':
				{
					Far = GetFloatValueFromDOFArg(DOF_args, i);
					break;
				}
				case 'P':
				{
					Power = GetFloatValueFromDOFArg(DOF_args, i);
					break;
				}
				case 'R':
				{
					rampTime = GetFloatValueFromDOFArg(DOF_args, i);
					break;
				}
				case 'Z':
				{
					FocusPoint = GetFloatValueFromDOFArg(DOF_args, i);
					break;
				}
				default:
				{







					ASSERTMSG(FALSE, TString("Malformed D.O.F. trigger command in dialogue engine"));
					break;
				}
				}
			}
			static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SHVDOFHackFunction(Near, FocusPoint, Far, Power, bEnabled, rampTime, 6);
		}
		else if (m_event.Left(3) == TString("EMO"))
		{
			TArray<TString> args;
			m_event.GetDelimited(args, '_', false);
			if (args.Length() < 3)
			{
				g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid EMO event parameters: \"%s\": should be EMO_TAG_Emotion, no spaces.", *m_event));
			}
			else
			{
				ICharacter* pActorObj = rtti_cast<ICharacter>(engine.GetActorFromTag(args[1]));
				if (!pActorObj)
				{
					g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid EMO event parameters: \"%s\": couldn't find an actor with that speaker tag.", *m_event));
				}
				else
				{
					float duration = (args.Length() >= 4) ? AToF(*args[3]) : 0.0f;
					float interpTime = (args.Length() >= 5) ? AToF(*args[4]) : 0.2f;
					pActorObj->GetFA().SetExpression(*args[2], duration, interpTime);
				}
			}
		}
		else if (m_event.Left(9) == TString("HEADTRACK"))
		{
			TArray<TString> args;
			m_event.GetDelimited(args, '_', false);
			if (args.Length() < 3)
			{
				g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid HEADTRACK event parameters: \"%s\": should be HEADTRACK_TAG_1 or HEADTRACK_TAG_0, no spaces.", *m_event));
			}
			else
			{
				ICharacter* pActorObj = rtti_cast<ICharacter>(engine.GetActorFromTag(args[1]));
				if (!pActorObj)
				{
					g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid HEADTRACK event parameters: \"%s\": couldn't find an actor with that speaker tag.", *m_event));
				}
				else
				{
					bool bDisableHeadTrack = (AToI(*args[2]) == 0);
					TTargetConditionBase* pTCB = pActorObj->m_headtrackmgr.GetTargetSelector().GetConditionWithName("TTC_DialogDirectorControl");
					TTC_DialogDirectorControl* pDDC = rtti_cast<TTC_DialogDirectorControl>(pTCB);
					if (pDDC)
						pDDC->DisableForExpressiveHeadMovement(bDisableHeadTrack, 1.0e38f);
				}
			}
		}
		else if (m_event.Left(11) == TString("TRACKTARGET"))
		{
			TArray<TString> args;
			m_event.GetDelimited(args, '_', false);
			if (args.Length() < 3)
			{
				g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid HEADTRACK event parameters: \"%s\": should be HEADTRACK_TAG_1 or HEADTRACK_TAG_0, no spaces.", *m_event));
			}
			else
			{
				ICharacter* pTalkerObj = rtti_cast<ICharacter>(engine.GetActorFromTag(args[1]));
				if (!pTalkerObj)
				{
					g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid TRACKTARGET event parameters: \"%s\": couldn't find an actor with that speaker tag.", *m_event));
				}
				else
				{
					ICharacter* pTargetObj = rtti_cast<ICharacter>(engine.GetActorFromTag(args[2]));
					if (!pTargetObj)
					{
						g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid TRACKTARGET event parameters: \"%s\": couldn't find an actor with that speaker tag.", *m_event));
					}
					else
					{
						TTargetConditionBase* pTCB = pTalkerObj->m_headtrackmgr.GetTargetSelector().GetConditionWithName("TTC_DialogDirectorControl");
						TTC_DialogDirectorControl* pDDC = rtti_cast<TTC_DialogDirectorControl>(pTCB);
						if (pDDC)
						{
							pDDC->TurnOn(pTargetObj);
							pDDC->DisableForExpressiveHeadMovement(false, 1.0e38f);
						}
					}
				}
			}
		}
		else
		{
			engine.ProcessEvent(*m_event);
		}
	}
	else
	{
		if (!engine.SetConditionValue(*m_event, m_value != 0))
			g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"Could not set condition '%s'", *m_event));
	}
}













TString TEventDirection::Desc() // FUNCTION: SHH 0x101202c0 // FUNCTION: SHH360 0x82265688
{
	return TString("Event Direction: %s", *m_event);
}



TString TSoundDirection::Desc() // FUNCTION: SHH 0x10120300 // FUNCTION: SHH360 0x822656c8
{
	return TString("Sound Direction:  volume:%.2f  range:%.2f  centered:%d", m_volume, m_range, m_bCentered);
}



TString TCameraDirection::Desc() // FUNCTION: SHH 0x10120360 // FUNCTION: SHH360 0x82265720
{
	enum { kCameraDirectionValid = 0x10 };
	return TString("Camera Direction: %4X V:%d P:(%.2f,%.2f,%.2f) R:(%.2f,%.2f,%.2f,%.2f) F:%.2f Z:%.2f D:%.2f T:(%.2f,%.2f,%.2f)", Flags, Flags & kCameraDirectionValid, Pos.x, Pos.y, Pos.z, Rot.x, Rot.y, Rot.z, Rot.w, FOV, Zoom, Dolly, TiltPanRoll.x, TiltPanRoll.y, TiltPanRoll.z);
}


TString TAnimationDirection::Desc() // FUNCTION: SHH 0x10120480 // FUNCTION: SHH360 0x82265d50
{
	return TString("Animation Direction: B:%s E:%d A:%d 1:%d 2:%d 3:%d 4:%d H:%s:%.2f", *m_animName, m_expression, m_action, m_morphs[0].m_frame, m_morphs[1].m_frame, m_morphs[2].m_frame, m_morphs[3].m_frame, *m_headTrackTag, m_headTrackTime);
}


// FUNCTION: SHH 0x10120e70 ??1TText@localization@@UAE@XZ // FUNCTION: SHH360 0x82265388
// FUNCTION: SHH 0x10120ea0 ??_ETText@localization@@UAEPAXI@Z // FUNCTION: SHH360 0x82265398

// FUNCTION: SHH 0x10120ef0 ?IsSet@?$TBitField@$0GA@@@QBE_NI@Z // FUNCTION: SHH360 0x822657e0
template bool TBitField<96>::IsSet(unsigned int)const ;
// FUNCTION: SHH 0x10120f70 ??$rtti_cast@UTTC_DialogDirectorControl@@@@YAPAUTTC_DialogDirectorControl@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82265e20
template TTC_DialogDirectorControl* rtti_cast<TTC_DialogDirectorControl>(TRTTI*);
// FUNCTION: SHH 0x10120fe0 ?At@?$TArray@UTCameraDirection@@@@QAEAAUTCameraDirection@@H@Z // FUNCTION: SHH360 0x82265940
template TCameraDirection& TArray<TCameraDirection>::At(int);
// FUNCTION: SHH 0x101210d0 ?At@?$TArray@UTAnimationDirection@@@@QAEAAUTAnimationDirection@@H@Z // FUNCTION: SHH360 0x822659d0
template TAnimationDirection& TArray<TAnimationDirection>::At(int);
// FUNCTION: SHH 0x101211c0 ?At@?$TArray@UTEventDirection@@@@QAEAAUTEventDirection@@H@Z // FUNCTION: SHH360 0x82265a60
template TEventDirection& TArray<TEventDirection>::At(int);
// FUNCTION: SHH 0x101212b0 ?At@?$TArray@UTSoundDirection@@@@QAEAAUTSoundDirection@@H@Z // FUNCTION: SHH360 0x82265ae8
template TSoundDirection& TArray<TSoundDirection>::At(int);
// FUNCTION: SHH 0x101213a0 ?At@?$TArray@UTDialogueName@@@@QAEAAUTDialogueName@@H@Z // FUNCTION: SHH360 0x82265b78
template TDialogueName& TArray<TDialogueName>::At(int);
// FUNCTION: SHH 0x10121490 ?At@?$TArray@UTDialogueLine@@@@QAEAAUTDialogueLine@@H@Z // FUNCTION: SHH360 0x82265c00
template TDialogueLine& TArray<TDialogueLine>::At(int);
// FUNCTION: SHH 0x10121580 ?At@?$TArray@UTDialoguePlaying@@@@QAEAAUTDialoguePlaying@@H@Z // FUNCTION: SHH360 0x82265c88
template TDialoguePlaying& TArray<TDialoguePlaying>::At(int);

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x822652f8 ?GetStartTime@TPhonemeWord@@QAAMXZ
// FUNCTION: SHH360 0x82265320 ?GetFinishTime@TPhonemeWord@@QAAMXZ
// FUNCTION: SHH360 0x82265348 ?GetWordCount@TPhonemeData@@QAAGXZ
// FUNCTION: SHH360 0x82265370 ?ShouldHeadTrackDuringGestures@TGameFacialAnimation@@QBA_NXZ
// FUNCTION: SHH360 0x82265378 ?GetDefaultSequenceCategory@TSequence@scripting@@QBAABU?$TBitField@$0GA@@@XZ
// FUNCTION: SHH360 0x82265380 ?GetAnimDuration@TSequence@scripting@@QBAMXZ
// FUNCTION: SHH360 0x822653f8 ?GetRTTIName@TTC_DialogDirectorControl@@SAPBDXZ
// FUNCTION: SHH360 0x82265408 ?GetTargetSelector@TCharacterHeadTracker@@QAAAAUTTargetSelector@@XZ
// FUNCTION: SHH360 0x82265848 ?IsSet@?$TBitField@$0GA@@@QBA_NII@Z
// FUNCTION: SHH360 0x822658e0 ??9iterator@?$TSList@UTDialogueEvent@@@@QBAHU01@@Z
// FUNCTION: SHH360 0x82265900 ??0iterator@?$TSList@UTDialogueEvent@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82265910 ??0iterator@?$TSList@UTDialogueEvent@@@@QAA@PAU?$TNodeS_@UTDialogueEvent@@@@@Z
// FUNCTION: SHH360 0x82265918 ?Length@?$TArray@UTCameraDirection@@@@QBAHXZ
// FUNCTION: SHH360 0x82265920 ?Length@?$TArray@UTAnimationDirection@@@@QBAHXZ
// FUNCTION: SHH360 0x82265d18 ?GetRTTI@TTC_DialogDirectorControl@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82265db0 ?begin@?$TSList@UTDialogueEvent@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82265dc0 ?end@?$TSList@UTDialogueEvent@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82265dd0 ??Eiterator@?$TSList@UTDialogueEvent@@@@QAA?AU01@XZ
// FUNCTION: SHH360 0x82265de8 ??A?$TArray@UTCameraDirection@@@@QAAAAUTCameraDirection@@H@Z
// FUNCTION: SHH360 0x82265df0 ??A?$TArray@UTAnimationDirection@@@@QAAAAUTAnimationDirection@@H@Z
// FUNCTION: SHH360 0x82265df8 ??A?$TArray@UTEventDirection@@@@QAAAAUTEventDirection@@H@Z
// FUNCTION: SHH360 0x82265e00 ??A?$TArray@UTSoundDirection@@@@QAAAAUTSoundDirection@@H@Z
// FUNCTION: SHH360 0x82265e08 ??A?$TArray@UTDialogueName@@@@QAAAAUTDialogueName@@H@Z
// FUNCTION: SHH360 0x82265e10 ??A?$TArray@UTDialogueLine@@@@QAAAAUTDialogueLine@@H@Z
// FUNCTION: SHH360 0x82265e18 ??A?$TArray@UTDialoguePlaying@@@@QAAAAUTDialoguePlaying@@H@Z
