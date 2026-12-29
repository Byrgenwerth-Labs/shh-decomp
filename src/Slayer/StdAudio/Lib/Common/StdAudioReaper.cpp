#include "StdAudioReaper.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioEvent.h"
#include "StdAudioSpeaker.h"
#include "StdAudioDebug.h"
#include "../PC-Win32/StdAudioClockPCWin32.h"
#include "../../StdAudioFilter.h"













StdAudio::StdAudioReaper::StdAudioReaper() // FUNCTION: SHH 0x10c574c0 // FUNCTION: SHH360 0x82bd3bf8
{
	m_Type = SA_ITEM_REAPER;
	m_Size = sizeof(StdAudioReaper);
	m_bSerializeInContext = false;
	m_nMaxReap = 4;
}

StdAudio::StdAudioReaper::~StdAudioReaper() // FUNCTION: SHH 0x10c57510 // FUNCTION: SHH360 0x82bd3c58
{

}

StdAudio::SA_ERROR StdAudio::StdAudioReaper::Reap() // FUNCTION: SHH 0x10c57530 // FUNCTION: SHH360 0x82bd3f90
{
	return StdAudioReaper::ProcessEvents();
}

bool StdAudio::StdAudioReaper::IsSpeakerTooHungry() // FUNCTION: SHH 0x10c57550 // FUNCTION: SHH360 0x82bd3c68
{
	if (!m_pContext)
		return true;


	return m_pContext->GetDefaultOutput()->GetHunger() < 120;
}
StdAudio::SA_ERROR StdAudio::StdAudioReaper::ProcessEvents() // FUNCTION: SHH 0x10c57590 // FUNCTION: SHH360 0x82bd3d98
{
	StdAudioEvent* pCurrentEvent;
	int result;
	unsigned int nEventsProcessed = 0;
	result = SA_ERROR_OK;

	DequeueEvent(&pCurrentEvent);
	while (pCurrentEvent)
	{
		result &= ProcessEvent(pCurrentEvent);
		m_pContext->ReleaseEvent(pCurrentEvent);
		++nEventsProcessed;
		DequeueEvent(&pCurrentEvent);
	}

	m_bEventsEnqueuedLastTick.Set(true);
	m_pContext->ExecutePendingRemovals();
	return static_cast<SA_ERROR>(result);
}






















StdAudio::SA_ERROR StdAudio::StdAudioReaper::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c57630 // FUNCTION: SHH360 0x82bd3e58
{

	StdAudioItem* pItemToDestroy;
	int idItemToDestroy;
	switch (pCurrentEvent->m_EventType)
	{


	case SA_EVENT_DESTROY:
		{
			StdAudioClock clock;

			float fStartTime = clock.Get(); // The original retains the timing read with capture disabled.
			idItemToDestroy = pCurrentEvent->m_idParameter;

			pItemToDestroy = m_pContext->LockTurn<StdAudioItem>(idItemToDestroy);
			if (IsError(pItemToDestroy)) {
				STDAUDIO_DEBUG(*TString("Could not lock item %d for destruction", idItemToDestroy));
				return StdAudioProcess::ProcessEvent(pCurrentEvent);
			}














			float fEndTime; // the timing capture that reads these is compiled out (the X360 debug build keeps both)
			float fDifference;
			bool bCapturing = false;





















			delete pItemToDestroy;
		}
		break;
	}
	return StdAudioProcess::ProcessEvent(pCurrentEvent);
}
StdAudio::SA_ERROR StdAudio::StdAudioReaper::Destroy(int idItemToDestroy) // FUNCTION: SHH 0x10c577c0 // FUNCTION: SHH360 0x82bd3cc8
{


	StdAudioEvent* pEvent = m_pContext->GetFreeEvent();
	if (IsOK(pEvent))
	{
		pEvent->m_EventType = SA_EVENT_DESTROY;
		pEvent->m_idParameter = idItemToDestroy;
		EnqueueEvent(*pEvent);
		return SA_ERROR_OK;
	}
	return SA_ERROR_OUT_OF_EVENTS;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c57900 ??_GStdAudioReaper@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bd3d38

// FUNCTION: SHH360 0x8319ca28 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319ca68 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319caa8 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319cae8 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319cb28 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e14d8 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e14e8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e14f8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1508 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
