// cwd-x360: SrcCore\GCore
// include-x360: ..\..
// include: c:\slayer\PC
#include <Slayer\standard\StdSortedArray.h>
// ICinematicsManager.cpp -- cutscene registration and playback state
#include "ICinematicsManager.h"
#include "GO.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "StdMathInclude.h"
#include "ICharacter.h"
#include "CommandManager.h"
#include "IStreamedCinematicManager.h"
#include "TCinematic.h"
#include "TCine_EventsDef.h"
#include "IProjectileManager.h"
#include "ICutscene.h"
INSTANCE_IMPLEMENT(ICinematicsManager, IEntity) // FUNCTION: SHH 0x10758910 // FUNCTION: SHH 0x10758920 // FUNCTION: SHH 0x10758930 // FUNCTION: SHH 0x10758940 // FUNCTION: SHH 0x10758950 // FUNCTION: SHH360 0x826c3f30 // FUNCTION: SHH360 0x826c3f40 // FUNCTION: SHH360 0x826c3f50 // FUNCTION: SHH360 0x826c3f58 // FUNCTION: SHH360 0x826c3f68
ICinematicsManager::ICinematicsManager() // FUNCTION: SHH 0x10758990 // FUNCTION: SHH360 0x826c5f78
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8;
	m_bPaused = false;
	m_nFadeState = FS_None;
	m_fCurrentCutsceneElapsed = -1.0f;
	m_bSkipCommandOnLastTick = false;
	m_holdFadeTicks = 0;
	m_fFadeTimeLeft = 0.0f;
	m_fadeTime = 0.0f;
	m_timerGroup = 18;
}
bool ICinematicsManager::Init() // FUNCTION: SHH 0x10758ae0 // FUNCTION: SHH360 0x826c4b48
{
	m_dInfo.Reset();
	return IEntity::Init();
}
#include "DialogueEngine.h"
#include "../../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "GCoreReal.h"



bool ICinematicsManager::DoesUserWantToSkip() // FUNCTION: SHH 0x10758b00 // FUNCTION: SHH360 0x826c3f98
{
	if (IsSkipCommandOn() && !m_bSkipCommandOnLastTick)
	{
		ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
		if (pPlayer)
		{
			TCommandState* pCommandState = NULL;
			enum { COMMAND_KICK = 5, COMMAND_GAME_START = 22, COMMAND_UI_START = 48 };
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->FlushStream(static_cast<TInputStreamId>(pPlayer->inputId), true);
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(static_cast<TInputStreamId>(pPlayer->inputId), GetSkipCommand(), true);





			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(static_cast<TInputStreamId>(pPlayer->inputId), TCommandId(COMMAND_GAME_START), true);
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(static_cast<TInputStreamId>(pPlayer->inputId), TCommandId(COMMAND_KICK), true);
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(static_cast<TInputStreamId>(pPlayer->inputId), TCommandId(COMMAND_UI_START), true);
		}

		return true;
	}

	return false;
}
bool ICinematicsManager::IsSkipCommandOn() // FUNCTION: SHH 0x10758bf0 // FUNCTION: SHH360 0x826c4088
{
#ifndef _XBOX
	if (m_fader.IsFading() || m_fader.IsFadedOut())
		return false;
#endif






	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
	if (pPlayer && pPlayer->inputId != -1)
	{
		const TCommandState& CommandState = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(static_cast<TInputStreamId>(pPlayer->inputId), GetSkipCommand(), false, 0);

		if (CommandState.m_Info.m_on)
		{
			return true;
		}
	}
	else
	{
		for (int i = 0; i < INPUT_STREAM_COUNT; i++)
		{
			if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetActive(static_cast<TInputStreamId>(i)))
			{
				const TCommandState& CommandState = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(static_cast<TInputStreamId>(i), GetSkipCommand(), false, 0);
				if (CommandState.m_Info.m_on)
					return true;
			}
		}
	}
	return false;
}

#ifdef _XBOX
COMMAND ICinematicsManager::GetSkipCommand()
{
	return COMMAND_SKIP_CUTSCENE;
}
#else
unsigned char ICinematicsManager::GetSkipCommand() // FUNCTION: SHH 0x10758d60
{
	enum { SKIP_CUTSCENE = 0x45 };
	return SKIP_CUTSCENE;
}
#endif
void ICinematicsManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10758d70 // FUNCTION: SHH360 0x826c6c08
{
	for (int ii = 0; ii < m_dEvent.Length(); ii++)
	{
#ifdef _XBOX
		TCineEventInfo& event = m_dEvent.At(ii);
		event.fTimeSince = params.elapsed + event.fTimeSince;
#else
		m_dEvent.At(ii).fTimeSince += params.elapsed;
#endif

		if (m_dEvent[ii].fTimeSince > 20.0f)
		{
			m_dEvent.Remove(ii);
		}
	}

	switch (m_nFadeState)
	{
	case FS_None:
		{
			ICutscene* pCutscene = ICutscene::GetCurrent();

			if (pCutscene)
			{
				m_fCurrentCutsceneElapsed += params.elapsed;

				if (pCutscene->GetSkipMode() && pCutscene->StreamingEnabledSkip() && m_fCurrentCutsceneElapsed > 1.5f && DoesUserWantToSkip())
				{
					if (pCutscene->FadeUponSkip())
					{
						m_fadeColor = pCutscene->FadeColor();
						m_fadeColor.a = 1.0f;
						m_fadeTime = pCutscene->FadeTime();
						m_fader.SetUpFade(m_fadeTime, m_fadeColor);
						m_nFadeState = FS_Hold;
						m_fFadeTimeLeft = m_fadeTime;
					}
					else
					{
						m_fadeTime = 0.0f;
						m_fadeColor = TRGBA::Black();
						m_fadeColor.a = 1.0f;
						ICutscene::SkipCutscene();
						TGO::Interface_DialogueEngine()->SkipDialog(false);
						TSoundAPI::GetSingleton()->SetMasterVolume(1.0f);
					}
				}
			}
		}
		break;

	case FS_Hold:
		{
			m_fFadeTimeLeft -= TGO::Time_GetTrueElapsed();

			if (m_fFadeTimeLeft < 0.0f)
			{
				m_nFadeState = FS_Out;
				m_fadeTime = 0.5f;
				m_fFadeTimeLeft = 0.5f;
				m_fadeColor = TRGBA::Black();
				m_holdFadeTicks = 0;

				ICutscene* pCutscene = ICutscene::GetCurrent();
				if (pCutscene)
				{
					ICutscene::SkipCutscene();
					m_fadeTime = pCutscene->FadeTime();
					m_fFadeTimeLeft = m_fadeTime;
					m_fadeColor = pCutscene->FadeColor();
					m_holdFadeTicks = pCutscene->FadeHoldTicks();
				}

				m_fadeColor.a = 0.0f;
				TGO::Interface_DialogueEngine()->SkipDialog(false);
				TSoundAPI::GetSingleton()->SetMasterVolume(1.0f);
			}
			else
			{
				float fadeTime = 0.5f;
				ICutscene* pCutscene = ICutscene::GetCurrent();
				if (pCutscene)
					fadeTime = pCutscene->FadeTime();

				float fAlpha = (fadeTime - m_fFadeTimeLeft) / fadeTime;
				TSoundAPI::GetSingleton()->SetMasterVolume(1.0f - fAlpha);
			}
		}
		break;

	case FS_Out:
		{
			if (m_holdFadeTicks > 0)
			{
				m_holdFadeTicks--;
			}
			else
			{
				m_nFadeState = FS_In;
				GetFader().SetUpFade(m_fadeTime, m_fadeColor);
				TGO::Interface_DialogueEngine()->SkipDialog(false);
				TSoundAPI::GetSingleton()->SetMasterVolume(1.0f);
			}
		}
		break;

	case FS_In:
		{
			m_fFadeTimeLeft -= TGO::Time_GetTrueElapsed();

			if (m_fFadeTimeLeft < 0.0f)
			{
				TSoundAPI::GetSingleton()->SetMasterVolume(1.0f);
				m_nFadeState = FS_None;
			}
			else
			{
				float fAlpha = m_fFadeTimeLeft / 0.5f;
				TSoundAPI::GetSingleton()->SetMasterVolume(1.0f - fAlpha);
			}
		}
		break;
	}

	m_fader.Tick(TGO::Time_GetTrueElapsed());
	m_bSkipCommandOnLastTick = IsSkipCommandOn();
}






void ICinematicsManager::AddStreamedCinematic(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10759530 // FUNCTION: SHH360 0x826c7220
{
	if (!m_playingStreamedCinematics.Contains(pCine))
		m_playingStreamedCinematics.Add(pCine);
}



void ICinematicsManager::RemoveStreamedCinematic(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10759570 // FUNCTION: SHH360 0x826c6260
{
	m_playingStreamedCinematics.RemoveItem(pCine);
}

void ICinematicsManager::AddObject(IObject* pNew) // FUNCTION: SHH 0x107595a0 // FUNCTION: SHH360 0x826c5280
{
	if (!m_dInfo.Contains(pNew))
	{
		TCinematicInfo aNew;
		m_dInfo.Add(pNew, aNew);

		TCineEventInfo aEventInfo;
		aEventInfo.strDesc.Set("Start : %s(\'%s\')", pNew->GetScriptName(), pNew->m_instanceName.ToCharPtr());
		aEventInfo.nType = TCineEventInfo::CE_Start;
		AddEvent(aEventInfo);
	}
}









void ICinematicsManager::_LogObjEvent(const char* pszDesc, IObject* pObject, TCineEventInfo::EVENTTYPE nType) // FUNCTION: SHH 0x10759680 // FUNCTION: SHH360 0x826c4178
{}










void ICinematicsManager::RemoveObject(IObject* pObject) // FUNCTION: SHH 0x10759690 // FUNCTION: SHH360 0x826c5348
{
	if (m_dInfo.RemoveKey(pObject))
	{
		TCineEventInfo aEventInfo;
		aEventInfo.strDesc.Set("Stop : %s(\'%s\')", pObject->GetScriptName(), pObject->m_instanceName.ToCharPtr());
		aEventInfo.nType = TCineEventInfo::CE_Stop;
		AddEvent(aEventInfo);
	}
}






void ICinematicsManager::Event_CutsceneStart(ICutscene* pCutscene) // FUNCTION: SHH 0x10759770 // FUNCTION: SHH360 0x826c58a8
{
	TCineEventInfo aEventInfo;
	aEventInfo.nType = TCineEventInfo::CE_Cutscene;



	aEventInfo.strDesc.Set("Cutscene Start : %s('%s')", pCutscene->GetScriptName(), pCutscene->m_instanceName.ToCharPtr());

	AddEvent(aEventInfo);

	for (int ii = m_dInfo.Length() - 1; ii >= 0; ii--)
	{
		m_dInfo[ii].bRunningBeforeCurrentCutscene = true;
	}


	TProjectileManager::GetInstance()->Event_CutsceneStart();

	TArray<ICharacter*> dChar;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dChar), TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
	for (int n = 0; n < dChar.Length(); n++)
		dChar[n]->Event_CutSceneStart();

	m_fCurrentCutsceneElapsed = 0.0f;
}

void ICinematicsManager::Event_CutsceneStop(ICutscene* pCutscene) // FUNCTION: SHH 0x10759980 // FUNCTION: SHH360 0x826c6290
{
	TCineEventInfo aEventInfo;
	aEventInfo.nType = TCineEventInfo::CE_Cutscene;



	aEventInfo.strDesc.Set("Cutscene Stop : %s('%s')", pCutscene->GetScriptName(), pCutscene->m_instanceName.ToCharPtr());

	AddEvent(aEventInfo);

	for (int ii = m_dUntriggerAtEndOfCutscene.Length() - 1; ii >= 0; ii--)
	{
		SendTrigger(m_dUntriggerAtEndOfCutscene[ii], true);
	}

	m_dUntriggerAtEndOfCutscene.Clear();

	TArray<ICharacter*> dChar;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dChar), TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
	for (int n = 0; n < dChar.Length(); n++)
		dChar[n]->Event_CutSceneStop();

	m_fCurrentCutsceneElapsed = -1.0f;
}

void ICinematicsManager::GetActiveCinematicObjects(TArray<IObject*>& dObjects) // FUNCTION: SHH 0x10759b80 // FUNCTION: SHH360 0x826c7298
{
	dObjects.Clear();

	for (int i = m_dInfo.Length() - 1; i >= 0; --i)
	{
		IObject* pObject;
		m_dInfo.Get(i, pObject);

		dObjects.Add(pObject);
	}
}

void ICinematicsManager::CleanupSingleton() // FUNCTION: SHH 0x10759bf0 // FUNCTION: SHH360 0x826c6510
{
	static_cast<ICinematicsManager*>(GetSingleton())->m_dInfo.Clear();
	static_cast<ICinematicsManager*>(GetSingleton())->m_bPaused = false;
	static_cast<ICinematicsManager*>(GetSingleton())->m_dUntriggerAtEndOfCutscene.Clear();
	static_cast<ICinematicsManager*>(GetSingleton())->m_dCutscene.Clear();
	static_cast<ICinematicsManager*>(GetSingleton())->m_dEvent.Clear();
	static_cast<ICinematicsManager*>(GetSingleton())->GetFader().Reset();
	static_cast<ICinematicsManager*>(GetSingleton())->ResetFadeState();

	if (!m_playingStreamedCinematics.IsEmpty())
		Warning(WARNING_Programming, "Leaked cinematic is still playing!");

	for (unsigned int i = 0; i < m_playingStreamedCinematics.Length(); i++)
	{
		m_playingStreamedCinematics[i]->StopStreamedCinematic(true, false, true);
	}

	m_playingStreamedCinematics.Clear();

	IStreamedCinematicManager::ClearDeletableMeshes();
}

bool ICinematicsManager::Pause(bool bPause) // FUNCTION: SHH 0x10759de0 // FUNCTION: SHH360 0x826c4180
{
	bool bWasPaused = m_bPaused;
	m_bPaused = bPause;
	return bWasPaused;
}

bool ICinematicsManager::IsPaused(IObject* pObject) // FUNCTION: SHH 0x10759e10 // FUNCTION: SHH360 0x826c5418
{
	bool bReturn = false;

	if (m_bPaused)
	{
		TCinematicInfo aInfo;
		if (m_dInfo.Get(pObject, aInfo))
		{
			bReturn = !aInfo.bRunningBeforeCurrentCutscene;
		}
	}

	return bReturn;
}

void ICinematicsManager::AddCutsceneUntriggerItems(TArray<IInstancePtr<IObject> >& dObjects) // FUNCTION: SHH 0x10759e90 // FUNCTION: SHH360 0x826c75f0
{
	if (TGO::Cine_IsCutsceneRunning())
		m_dUntriggerAtEndOfCutscene.Add(dObjects);
}



void ICinematicsManager::RegisterCutscene(ICutscene* pCutscene) // FUNCTION: SHH 0x10759ec0 // FUNCTION: SHH360 0x826c7360
{
	m_dCutscene.Add(pCutscene);
}

bool ICinematicsManager::GetCutsceneList(TArray<ICutscene *>& dCutscene) // FUNCTION: SHH 0x10759ee0 // FUNCTION: SHH360 0x826c74e8
{
	dCutscene.Add(m_dCutscene);
	return dCutscene.Length() != 0;
}




void ICinematicsManager::_LogEvent(TCine_Event* pEvent, const TCineElapse* pElapse) // FUNCTION: SHH 0x10759f20 // FUNCTION: SHH360 0x826c4190
{
	if (IStandard->base.pIF->pStaticParams && pEvent)

	{
		IObject* pOwner = pElapse->m_pEventData->m_pObject;

		TCineEventInfo aEventInfo;

		aEventInfo.strDesc.Set("%s : %s('%s') : %s", pEvent->GetDescription().GetBufPtr(), pOwner->GetScriptName(), pOwner->m_instanceName.ToCharPtr(), pEvent->GetValue().GetBufPtr());


		aEventInfo.nType = TCineEventInfo::CE_Event;
		AddEvent(aEventInfo);
	}

}



void ICinematicsManager::AddEvent(TCineEventInfo& aEvent) // FUNCTION: SHH 0x1075a060 // FUNCTION: SHH360 0x826c7530
{
	enum { MAX_CINEMATIC_EVENTS = 20 };
	if (IStandard->base.pIF->pStaticParams)
	{
		m_dEvent.Add(aEvent);
		if (m_dEvent.Length() > MAX_CINEMATIC_EVENTS)
			m_dEvent.Remove(0, m_dEvent.Length() - MAX_CINEMATIC_EVENTS);

		if (IStandard->base.pIF->pDynamicParams->bLogCinematics)
		{
			Log(TString("%.2f @C %s", TGO::TimeGetTotalElapsed(), *aEvent.strDesc));
		}
	}
}
void ICinematicsManager::GetEventList(const TArray<TCineEventInfo>*& pdEvent) // FUNCTION: SHH 0x1075a1a0 // FUNCTION: SHH360 0x826c42a0
{
	pdEvent = &m_dEvent;
}

void TFullScreenFade::Tick(float elapsed) // FUNCTION: SHH 0x1075a1c0 // FUNCTION: SHH360 0x826c4b58
{
	if (m_time >= m_fadeTime && m_fadeToColor.a == 0.0)
		return;

	float percent = m_time / m_fadeTime;
	percent = MClamp(percent, 0.0f, 1.0f);
	TRGBA color = m_fadeToColor * percent + m_fadeFromColor * (GCORE_REAL(1.0) - percent);
	TRnd2DPrim::FullScreenRectangle(color, true, 0.0f, false, TRndScene::GetDefaultUI2DListID());
	m_time += elapsed;
}

void TFullScreenFade::SetUpFade(float fadeTime, const TRGBA& fadeToColor) // FUNCTION: SHH 0x1075a320 // FUNCTION: SHH360 0x826c42b0
{
	if (fadeTime <= 0.0)
	{
		m_time = 1.0f;
		m_fadeTime = 1.0f;
	}
	else
	{
		m_time = 0.0f;
		m_fadeTime = fadeTime;
	}
	m_fadeFromColor = m_fadeToColor;
	m_fadeToColor = fadeToColor;
}


void TFullScreenFade::Reset() // FUNCTION: SHH 0x1075a3c0 // FUNCTION: SHH360 0x826c54a0
{
	m_time = 0.0f;
	m_fadeTime = 0.0f;
	m_fadeFromColor = TRGBA::Black();
	m_fadeToColor = TRGBA::Black();
}

// FUNCTION: SHH 0x1075abb0 ??0TFullScreenFade@@QAE@XZ // FUNCTION: SHH360 0x826c5110
// FUNCTION: SHH 0x1075acb0 ?GetTypeInfo@ICinematicsManager@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826c60f8
// FUNCTION: SHH 0x1075ace0 ?IsTypeOf@ICinematicsManager@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826c6130
// FUNCTION: SHH 0x1075ad70 ?GetParentTypeInfo@ICinematicsManager@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826c61c0
// FUNCTION: SHH 0x1075ada0 ?GetTypeName@ICinematicsManager@@UAEPBDXZ // FUNCTION: SHH360 0x826c60c0
// FUNCTION: SHH 0x1075adc0 ?IsEditorType@ICinematicsManager@@UBE_NXZ // FUNCTION: SHH360 0x826c60d0
// FUNCTION: SHH 0x1075add0 ?GetCinematicsInfo@ICinematicsManager@@UAEXAAU?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@@Z // FUNCTION: SHH360 0x826c6250
// FUNCTION: SHH 0x1075ae00 ?IsPaused@ICinematicsManager@@UAE_NXZ // FUNCTION: SHH360 0x826c60d8
// FUNCTION: SHH 0x1075ae20 ?GetFadeState@ICinematicsManager@@UAE?AW4CM_FADESTATE@@XZ // FUNCTION: SHH360 0x826c60e0
// FUNCTION: SHH 0x1075ae40 ?ResetFadeState@ICinematicsManager@@UAEXXZ // FUNCTION: SHH360 0x826c60e8
// FUNCTION: SHH 0x1075ae60 ??_EICinematicsManager@@UAEPAXI@Z // FUNCTION: SHH360 0x826c6b88
// FUNCTION: SHH 0x1075aea0 ??1ICinematicsManager@@UAE@XZ // The sorted-array destruction boundary still differs.
// FUNCTION: SHH 0x1075af70 ??1TCineEventInfo@@QAE@XZ
// FUNCTION: SHH 0x1075cc40 ?CreateInstance@?$TScriptDefTemplate@UICinematicsManager@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826c4378
// FUNCTION: SHH 0x1075cdc0 ?GetTypeInfo@?$TScriptDefTemplate@UICinematicsManager@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826c4c78
// FUNCTION: SHH 0x1075cdf0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICinematicsManager@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826c67e0
// FUNCTION: SHH 0x1075cf90 ??_G?$TScriptDefTemplate@UICinematicsManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826c4450

// FUNCTION: SHH 0x1075b080 ?Clear@?$TArray@PAUICutscene@@@@QAEXXZ // FUNCTION: SHH360 0x826c5658
// FUNCTION: SHH 0x1075b190 ?Add@?$TArray@PAUICutscene@@@@QAEHABQAUICutscene@@@Z // FUNCTION: SHH360 0x826c68d8
// FUNCTION: SHH 0x1075b2f0 ?Contains@?$TArray@PAUIStreamedCinematicManager@@@@QBE_NABQAUIStreamedCinematicManager@@@Z // FUNCTION: SHH360 0x826c44a0
// FUNCTION: SHH 0x1075bc80 ?Expand@?$TArray@PAUICutscene@@@@AAEXH@Z // FUNCTION: SHH360 0x826c5c18
// FUNCTION: SHH 0x1075bd20 ?MoveToNewBuffer@?$TArray@PAUICutscene@@@@AAEXXZ // FUNCTION: SHH360 0x826c56a0
// FUNCTION: SHH 0x1075bdd0 ??$Add@PBQAUICutscene@@@?$TArray@PAUICutscene@@@@QAEXPBQAUICutscene@@0@Z // FUNCTION: SHH360 0x826c6aa0
// FUNCTION: SHH 0x1075be10 ?Idx@?$TArray@PAUIStreamedCinematicManager@@@@QBEHABQAUIStreamedCinematicManager@@@Z // FUNCTION: SHH360 0x826c46a8
// FUNCTION: SHH 0x1075c5c0 ?SetAllocLength@?$TArray@PAUICutscene@@@@QAEXH@Z // FUNCTION: SHH360 0x826c5730
// FUNCTION: SHH 0x1075c770 ?Allocate@?$TArray@PAUICutscene@@@@CAPAPAUICutscene@@H@Z // FUNCTION: SHH360 0x826c4a08
// FUNCTION: SHH 0x1075ca70 ?Erase@?$TArray@PAUICutscene@@@@QAEXPAPAUICutscene@@0@Z // FUNCTION: SHH360 0x826c4f78

template void TArray<ICutscene*>::Clear();
template int TArray<ICutscene*>::Add(ICutscene* const&);
template bool TArray<IStreamedCinematicManager*>::Contains(IStreamedCinematicManager* const&)const ;
template void TArray<ICutscene*>::Expand(int);
template void TArray<ICutscene*>::MoveToNewBuffer();
template void TArray<ICutscene*>::Add<ICutscene* const*>(ICutscene* const*, ICutscene* const*);
template int TArray<IStreamedCinematicManager*>::Idx(IStreamedCinematicManager* const&)const ;
template void TArray<ICutscene*>::SetAllocLength(int);
template ICutscene** TArray<ICutscene*>::Allocate(int);
template void TArray<ICutscene*>::Erase(ICutscene**, ICutscene**);
// FUNCTION: SHH 0x1075b100 ?Add@?$TArray@PAUICutscene@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x826c7390
template void TArray<ICutscene*>::Add(TArray<ICutscene*> const&);

// FUNCTION: SHH 0x1075b5f0 ??0?$TArray@UTCineEventInfo@@@@QAE@XZ // FUNCTION: SHH360 0x826c45a8
template TArray<TCineEventInfo>::TArray();
// FUNCTION: SHH 0x1075b670 ??1?$TArray@UTCineEventInfo@@@@UAE@XZ
template TArray<TCineEventInfo>::~TArray();
// FUNCTION: SHH 0x1075b770 ?Clear@?$TArray@UTCineEventInfo@@@@QAEXXZ // FUNCTION: SHH360 0x826c5b70
template void TArray<TCineEventInfo>::Clear();
// FUNCTION: SHH 0x1075b800 ?OnHeapSwitch@?$TArray@UTCineEventInfo@@@@UAEXXZ
template void TArray<TCineEventInfo>::OnHeapSwitch();
// FUNCTION: SHH 0x1075b840 ?OnHeapReset@?$TArray@UTCineEventInfo@@@@UAEXXZ
template void TArray<TCineEventInfo>::OnHeapReset();
// FUNCTION: SHH 0x1075b910 ?Add@?$TArray@UTCineEventInfo@@@@QAEHABUTCineEventInfo@@@Z // FUNCTION: SHH360 0x826c73f8
template int TArray<TCineEventInfo>::Add(TCineEventInfo const&);
// FUNCTION: SHH 0x1075bbd0 ?Remove@?$TArray@UTCineEventInfo@@@@QAE_NH@Z // FUNCTION: SHH360 0x826c6a38
template bool TArray<TCineEventInfo>::Remove(int);
// FUNCTION: SHH 0x1075c230 ?At@?$TArray@UTCineEventInfo@@@@QAEAAUTCineEventInfo@@H@Z // FUNCTION: SHH360 0x826c4920
template TCineEventInfo& TArray<TCineEventInfo>::At(int);
// FUNCTION: SHH 0x1075c320 ?Erase@?$TArray@UTCineEventInfo@@@@QAEXPAUTCineEventInfo@@0@Z // FUNCTION: SHH360 0x826c5cc0
template void TArray<TCineEventInfo>::Erase(TCineEventInfo*, TCineEventInfo*);
// FUNCTION: SHH 0x1075c430 ?Expand@?$TArray@UTCineEventInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x826c6ae0
template void TArray<TCineEventInfo>::Expand(int);
// FUNCTION: SHH 0x1075c4d0 ?MoveToNewBuffer@?$TArray@UTCineEventInfo@@@@AAEXXZ // FUNCTION: SHH360 0x826c5db8
template void TArray<TCineEventInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x1075c550 ??$Destroy@PAUTCineEventInfo@@@opt@@YAXPAUTCineEventInfo@@0@Z
template void opt::Destroy<TCineEventInfo*>(TCineEventInfo*, TCineEventInfo*);
// FUNCTION: SHH 0x1075c7c0 ?SetAllocLength@?$TArray@UTCineEventInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x826c5e58
template void TArray<TCineEventInfo>::SetAllocLength(int);
// FUNCTION: SHH 0x1075c930 ?Allocate@?$TArray@UTCineEventInfo@@@@CAPAUTCineEventInfo@@H@Z // FUNCTION: SHH360 0x826c4a30
template TCineEventInfo* TArray<TCineEventInfo>::Allocate(int);
// FUNCTION: SHH 0x1075bc40 ??_G?$TArray@UTCineEventInfo@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1075b350 ?Add@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x826c61f8
template void TArraySorted<TCinematicInfo, IObject*>::Add(const TArraySorted<TCinematicInfo, IObject*>&);
// FUNCTION: SHH 0x1075b3c0 ?Add@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QAEHABQAUIObject@@ABUTCinematicInfo@@@Z // The template instance still differs in its compiled body or referents. // FUNCTION: SHH360 0x826c4d30
template int TArraySorted<TCinematicInfo, IObject*>::Add(IObject* const&, const TCinematicInfo&);
// FUNCTION: SHH 0x1075be70 ?Remove@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QAE_NH@Z // FUNCTION: SHH360 0x826c46f0
template bool TArraySorted<TCinematicInfo, IObject*>::Remove(int);
// FUNCTION: SHH 0x1075bfa0 ?SearchItemIndex@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QBEHABQAUIObject@@@Z // The template instance still differs in its compiled body or referents. // FUNCTION: SHH360 0x826c47b0
template int TArraySorted<TCinematicInfo, IObject*>::SearchItemIndex(IObject* const&) const;
// FUNCTION: SHH 0x1075c100 ?SearchItem@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@IBEHABQAUIObject@@@Z // The template instance still differs in its compiled body or referents. // FUNCTION: SHH360 0x826c4880
template int TArraySorted<TCinematicInfo, IObject*>::SearchItem(IObject* const&) const;













// FUNCTION: SHH 0x1075bb40 ?Remove@?$TArray@UTCineEventInfo@@@@QAE_NHH@Z // FUNCTION: SHH360 0x826c69b8
// FUNCTION: SHH 0x1075c980 ??$UninitializedCopy@PAUTCineEventInfo@@PAU1@@opt@@YAXPAUTCineEventInfo@@00@Z // FUNCTION: SHH360 0x826c5848
// FUNCTION: SHH 0x1075cb50 ??$MoveOpt@PAUTCineEventInfo@@PAU1@@detail@opt@@YAXPAUTCineEventInfo@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x826c50a0

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x826c3ee8 ??0TCineEventInfo@@QAA@XZ
// FUNCTION: SHH360 0x826c3f28 ??1?$TScriptDefTemplate@UICinematicsManager@@@@UAA@XZ
// FUNCTION: SHH360 0x826c4170 ?GetSkipCommand@ICinematicsManager@@UAA?AW4COMMAND@@XZ
// FUNCTION: SHH360 0x826c4320 ??0?$TScriptDefTemplate@UICinematicsManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x826c4368 ?GetRTTIName@ICinematicsManager@@SAPBDXZ
// FUNCTION: SHH360 0x826c4600 ??0TNode@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QAA@XZ
// FUNCTION: SHH360 0x826c4610 ??0TCineEventInfo@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x826c4668 ?IsPtrType@?$type_utils@PAUICutscene@@@@SA_NXZ
// FUNCTION: SHH360 0x826c4670 ?IsInGlobalHeap@?$type_utils@PAUICutscene@@@@SA_NPBUICutscene@@@Z
// FUNCTION: SHH360 0x826c4678 ?IsPtrType@?$type_utils@UTCineEventInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x826c4680 ?IsInGlobalHeap@?$type_utils@UTCineEventInfo@@@@SA_NABUTCineEventInfo@@@Z
// FUNCTION: SHH360 0x826c4688 ?Begin@?$TArray@PAUICutscene@@@@QBAPBQAUICutscene@@XZ
// FUNCTION: SHH360 0x826c4690 ?End@?$TArray@PAUICutscene@@@@QBAPBQAUICutscene@@XZ
// FUNCTION: SHH360 0x826c49b0 ??4TCineEventInfo@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x826c4a60 ??$UninitializedCopyOpt@PAPAUICutscene@@PAPAU1@@detail@opt@@YAXPAPAUICutscene@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x826c4a88 ??$MoveOpt@PAUICutscene@@@detail@opt@@YAXPAPAUICutscene@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x826c4aa8 ??$placement_new@UTCineEventInfo@@U1@@@YAPAUTCineEventInfo@@PAXABU0@@Z
// FUNCTION: SHH360 0x826c4b10 ?GetRTTI@ICinematicsManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826c4cb0 ?IsEmpty@?$TArray@PAUIStreamedCinematicManager@@@@QBA_NXZ
// FUNCTION: SHH360 0x826c4cd0 ?Get@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QBA_NABQAUIObject@@AAUTCinematicInfo@@@Z
// FUNCTION: SHH360 0x826c4eb8 ?RemoveKey@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QAA_NABQAUIObject@@@Z
// FUNCTION: SHH360 0x826c4f18 ?Contains@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QBA_NABQAUIObject@@@Z
// FUNCTION: SHH360 0x826c4f48 ??A?$TArray@UTCineEventInfo@@@@QAAAAUTCineEventInfo@@H@Z
// FUNCTION: SHH360 0x826c4f50 ??$UninitializedCopy@PAPAUICutscene@@PAPAU1@@opt@@YAXPAPAUICutscene@@00@Z
// FUNCTION: SHH360 0x826c5020 ??$Move@PAPAUICutscene@@PAPAU1@@opt@@YAXPAPAUICutscene@@00@Z
// FUNCTION: SHH360 0x826c5040 ??$UninitializedCopyOpt@PAUTCineEventInfo@@PAU1@@detail@opt@@YAXPAUTCineEventInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x826c5878 ??$Move@PAUTCineEventInfo@@PAU1@@opt@@YAXPAUTCineEventInfo@@00@Z
// FUNCTION: SHH360 0x826c5ae0 ?RemoveItem@?$TArray@PAUIStreamedCinematicManager@@@@QAA_NABQAUIStreamedCinematicManager@@@Z
// FUNCTION: SHH360 0x826c5c00 ?Reserve@?$TArray@PAUICutscene@@@@QAAXH@Z

// FUNCTION: SHH360 0x83192f60 static ??__E__s_ICinematicsManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df470 static ??__F__s_ICinematicsManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x826c44e8 ??A?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QAAAAUTCinematicInfo@@H@Z
