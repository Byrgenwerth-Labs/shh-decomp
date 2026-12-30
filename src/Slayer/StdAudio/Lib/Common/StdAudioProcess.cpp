#include "Slayer/Standard/TXMLPropertyFormatter.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioPlug.h"
#include "StdAudioLockAuto.h"
#include "StdAudioDebug.h"
#include "StdAudioMemory.h"
using namespace StdAudio;
namespace
{
// Inferred names for the unknown time.
const double UNKNOWN_TIME = -1.0;

}
#include "../../../Standard/StdMemory.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioFilter.h"
#include "XMLDataLoader.hpp"
// include: c:\slayer\PC
StdAudioProcess::StdAudioProcess() // FUNCTION: SHH 0x10c53b40 // FUNCTION: SHH360 0x82bd3300
{
	m_Type = SA_ITEM_PROCESS;
	m_Size = sizeof(StdAudioProcess);
	m_InputPlugs = 0;
	m_OutputPlugs = 0;
	m_EventGroup = 0;
	m_PossessionGroup = 0;
	m_State = SA_PROCESS_STOP;
	m_bIsProcess = true;
	m_bIsAttached = false;
	m_bEventsEnqueuedLastTick.Set(false);
}

StdAudioProcess::~StdAudioProcess() // FUNCTION: SHH 0x10c53c20 // FUNCTION: SHH360 0x82bd33a0
{
	while (m_bEventsEnqueuedLastTick.Get())
	{
		StdAudioProcess::ProcessEvents();
		StdAudioRest::Rest();
	}
	if (m_bIsAttached)
		StdAudioProcess::Detach();
	while (m_bEventsEnqueuedLastTick.Get())
	{
		StdAudioProcess::ProcessEvents();
		StdAudioRest::Rest();
	}
	if (m_PossessionGroup)
	{
		StdAudioPossessions* pPossessions = LockTurn<StdAudioPossessions>(m_PossessionGroup);
		if (!IsError(pPossessions))
			delete pPossessions;
	}
}













int StdAudioProcess::MoveToContext(StdAudioContext& context, THashMulti<int>& idHash) // FUNCTION: SHH 0x10c53d50 // FUNCTION: SHH360 0x82bd1af8
{
	StdAudioContext* pNewContext = &context;
	StdAudioContext* pOldContext = m_pContext;
	if (pOldContext != pNewContext)
	{
		StdAudioItem::MoveToContext(context, idHash);
		pNewContext->MapUniqueId(m_InputPlugs, idHash);
		pNewContext->MapUniqueId(m_OutputPlugs, idHash);
		pNewContext->MapUniqueId(m_EventGroup, idHash);
		if (m_PossessionGroup)
		{
			StdAudioPossessions* pPossessions = pOldContext->LockTurn<StdAudioPossessions>(m_PossessionGroup);
			if (!IsError(pPossessions))
			{
				pPossessions->Unlock();
				m_PossessionGroup = pPossessions->MoveToContext(context, idHash);
			}
		}
	}
	return m_Id;
}












SA_ERROR StdAudioProcess::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c53e40 // FUNCTION: SHH360 0x82bd1320
{
	return SA_ERROR_OK;
}


SA_ERROR StdAudioProcess::ChangeImpedance(SA_PATCH_MAJOR_TYPE* pMajorType, StdAudioPatchMinorType* pMinorType) // FUNCTION: SHH 0x10c53e50 // FUNCTION: SHH360 0x82bd1328
{
	return SA_ERROR_OK;
}
SA_ERROR StdAudioProcess::EnqueueEvent(StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c53e60 // FUNCTION: SHH360 0x82bd1be8
{
	if (!m_bIsProcess)
	{
		STD_PC_ONLY(STDAUDIO_DEBUG("Attempting to enqueue event to item; releasing event");)
		m_pContext->ReleaseEvent(&theEvent);
		return SA_ERROR_OK;
	}


	// NOTE: The temporary releases the creation lock before the group check.
	StdAudioLockAuto(m_pContext->GetEventQueueCreationLock());
	if (!m_EventGroup)
	{
		Mem_PushCategory("Event queue", MEMORYGROUP_AUDIO);
		StdAudioGroup* pEventGroup = new StdAudioGroup;
		Mem_PopCategory("Event queue");
		pEventGroup->Lock();
		pEventGroup->m_bIsProcess = false;
		pEventGroup->m_bSerializeInContext = false;
		InsertToPossessions(pEventGroup->m_Id);
		m_EventGroup = pEventGroup->m_Id;
		pEventGroup->Unlock();
	}

	theEvent.m_Process = m_Id;
	StdAudioGroup* pEventGroup = 0;
	pEventGroup = LockTurn<StdAudioGroup>(m_EventGroup);
	if (IsError(pEventGroup))
	{


















		STD_XBOX_ONLY(STDAUDIO_DEBUG("StdAudio event group failure; request will be dropped");)
		STD_PC_ONLY(STDAUDIO_DEBUG("StdAudio event group failure; request will be dropped");)
		return SA_ERROR_EVENT_IN_USE;
	}


	pEventGroup->InsertLockless(theEvent.m_Id);
	if (IsError(m_pContext->InsertToEventsPending(m_Id)))
	{
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Could not insert into events pending list");)
		STD_PC_ONLY(STDAUDIO_DEBUG("Could not insert into events pending list");)
	}


	m_bEventsEnqueuedLastTick.Set(true);
	theEvent.Unlock();
	pEventGroup->Unlock();
	return SA_ERROR_OK;
}





SA_ERROR StdAudioProcess::DequeueEvent(StdAudioEvent** theEvent) // FUNCTION: SHH 0x10c54100 // FUNCTION: SHH360 0x82bd1de8
{
	int idEvent;
	StdAudioGroup* pEventGroup = 0;
	pEventGroup = 0; // NOTE: Retail repeats initialization of the event group pointer.
	StdAudioEvent* pEvent = 0;

	if (!m_EventGroup)
	{
		*theEvent = 0;
		return SA_INFORMATION_NOT_ATTACHED;
	}

	pEventGroup = LockTurn<StdAudioGroup>(m_EventGroup);
	if (IsError(pEventGroup) || pEventGroup->m_Type != SA_ITEM_GROUP)
	{








		STD_XBOX_ONLY(STDAUDIO_DEBUG(TString("Event group contention for item %d: processing will be delayed one heartbeat", m_Id).GetBufPtr());)
		STD_PC_ONLY(STDAUDIO_DEBUG(TString("Event group contention for item %d: processing will be delayed one heartbeat", m_Id).GetBufPtr());)
		DumpToDebug();
		*theEvent = 0;
		return SA_WARNING_EVENT_GROUP_BUSY;
	}


	idEvent = pEventGroup->GetFirstLockless();
	if (IsError(idEvent))
	{
		pEventGroup->Unlock();
		*theEvent = 0;
		return static_cast<SA_ERROR>(idEvent);
	}

	pEventGroup->RemoveLockless(idEvent);
	pEvent = LockTurn<StdAudioEvent>(idEvent);
	if (IsError(pEvent))
	{
		pEventGroup->Unlock();
		return SA_ERROR_CANNOT_LOCK;
	}

	*theEvent = pEvent;
	pEventGroup->Unlock();
	return SA_ERROR_OK;
}




SA_ERROR StdAudioProcess::ProcessEvent(StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c542e0 // FUNCTION: SHH360 0x82bd1330
{
	switch (pCurrentEvent->m_EventType)
	{
		case SA_EVENT_START:
			if (m_State == SA_PROCESS_PAUSE)
				m_State = SA_PROCESS_UNPAUSING;
			else
				m_State = SA_PROCESS_PLAY;
			return m_pContext->InsertToPlaylist(m_Id, this);
			break;
		case SA_EVENT_PAUSE:
			m_State = SA_PROCESS_PAUSING;
			break;
		case SA_EVENT_STOP:
			m_State = SA_PROCESS_STOP;
			return m_pContext->RemoveFromPlaylist(m_Id, this);
			break;
		case SA_EVENT_DESTROY:
			break;
		default:
			return SA_WARNING_UNKNOWN_EVENT_TYPE;
	}
	return SA_ERROR_OK;
}








SA_ERROR StdAudioProcess::ProcessEvents() // FUNCTION: SHH 0x10c543c0 // FUNCTION: SHH360 0x82bd1fa0
{
	StdAudioEvent* pCurrentEvent;
	int result;
	unsigned int nEventsProcessed = 0;
	result = SA_ERROR_OK;

	DequeueEvent(&pCurrentEvent);
	while (pCurrentEvent)
	{
#ifndef _XBOX
		if (!StdAudioMemory::IsValid(pCurrentEvent))
		{
			// PC invalid-event diagnostic sits at line 289.
			// X360 omits the StdAudioMemory::IsValid check.
			// Keep both retail __LINE__ values aligned.
			STDAUDIO_DEBUG("Invalid event pointer, discarding; memory may be corrupted");
			return SA_ERROR_OUT_OF_EVENTS;
		}
#endif
		if (!m_bIsAttached && pCurrentEvent->m_EventType != SA_EVENT_STOP)
		{
			SA_ERROR result = Attach(); if (IsError(result)) {
				STD_XBOX_ONLY(STDAUDIO_DEBUG(*TString("Couldn't attach for process %d; event discarded", m_Id));)
				STD_XBOX_ONLY(m_pContext->ReleaseEvent(pCurrentEvent);)
				STD_XBOX_ONLY(return result; })
		STD_XBOX_ONLY(})
		STD_XBOX_ONLY(switch (pCurrentEvent->m_EventType) {})
		STD_XBOX_ONLY(result &= ProcessEvent(pCurrentEvent);)
		STD_XBOX_ONLY(m_pContext->ReleaseEvent(pCurrentEvent);)
		STD_XBOX_ONLY(++nEventsProcessed; DequeueEvent(&pCurrentEvent);)
				STD_PC_ONLY(STDAUDIO_DEBUG(*TString("Couldn't attach for process %d; event discarded", m_Id));)
				STD_PC_ONLY(m_pContext->ReleaseEvent(pCurrentEvent);)
				STD_PC_ONLY(return result; })
		STD_PC_ONLY(})
		STD_PC_ONLY(switch (pCurrentEvent->m_EventType) {})
		STD_PC_ONLY(result &= ProcessEvent(pCurrentEvent);)
		STD_PC_ONLY(m_pContext->ReleaseEvent(pCurrentEvent);)
		STD_PC_ONLY(++nEventsProcessed; DequeueEvent(&pCurrentEvent);)
	}
	m_bEventsEnqueuedLastTick.Set(false);
	return static_cast<SA_ERROR>(result);
}

















SA_ERROR StdAudioProcess::CreatePossessions() // FUNCTION: SHH 0x10c545b0 // FUNCTION: SHH360 0x82bd13d8
{
	return StdAudioItem::CreatePossessions();
}

unsigned int StdAudioProcess::DetermineFramesToProcess(const double& timeToWork) // FUNCTION: SHH 0x10c545d0 // FUNCTION: SHH360 0x82bd13e0
{
	return DEFAULT_PROCESS_FRAMES;
}

bool StdAudioProcess::HasEventsPending() // FUNCTION: SHH 0x10c545f0 // FUNCTION: SHH360 0x82bd20f0
{
	return m_bEventsEnqueuedLastTick.Get();
}

bool StdAudioProcess::IsPlaying() // FUNCTION: SHH 0x10c54610 // FUNCTION: SHH360 0x82bd13e8
{
	return m_State != SA_PROCESS_STOP;
}

bool StdAudioProcess::IsStopped() // FUNCTION: SHH 0x10c54630 // FUNCTION: SHH360 0x82bd20f8
{
	return m_State == SA_PROCESS_STOP && !HasEventsPending();
}

SA_ERROR StdAudioProcess::Reset() // FUNCTION: SHH 0x10c54670 // FUNCTION: SHH360 0x82bd1400
{
	return SA_ERROR_OK;
}






unsigned int StdAudioProcess::CountPlugs(int idPlugs) // FUNCTION: SHH 0x10c54680 // FUNCTION: SHH360 0x82bd2140
{
	StdAudioGroup* pGroup = LockTurn<StdAudioGroup>(idPlugs);
	if (IsError(pGroup))
		return 0;
#ifdef _XBOX
	if (pGroup->m_Type != SA_ITEM_GROUP) {
		STDAUDIO_DEBUG("Tried to count the number of plugs in a thing that's not a group!");
		return 0; }
	unsigned int nLength = pGroup->LengthLockless();
	pGroup->Unlock();
	return nLength;
#else
	if (pGroup->m_Type != SA_ITEM_GROUP)
	{
		STDAUDIO_DEBUG("Tried to count the number of plugs in a thing that's not a group!");
		return 0;
	}
	unsigned int nLength = pGroup->LengthLockless();
	pGroup->Unlock();
	return nLength;
#endif
}



unsigned int StdAudioProcess::CountInputPlugs() // FUNCTION: SHH 0x10c54730 // FUNCTION: SHH360 0x82bd1408
{
	return CountPlugs(m_InputPlugs);
}

unsigned int StdAudioProcess::CountOutputPlugs() // FUNCTION: SHH 0x10c54760 // FUNCTION: SHH360 0x82bd1420
{
	return CountPlugs(m_OutputPlugs);
}

SA_ERROR StdAudioProcess::GetInputType(SA_PATCH_MAJOR_TYPE** ppMajorType, StdAudioPatchMinorType** ppMinorType) // FUNCTION: SHH 0x10c54790 // FUNCTION: SHH360 0x82bd1438
{
	*ppMajorType = 0;
	*ppMinorType = 0;
	if (CountInputPlugs() != 1)
		return SA_ERROR_CANNOT_ATTACH;
	StdAudioPlug* pPlug = GetFirstPlug(m_InputPlugs);
	if (IsError(pPlug))
		return SA_ERROR_INCORRECT_TYPE;
	*ppMajorType = &pPlug->m_MajorType;
	*ppMinorType = &pPlug->m_MinorType;
	pPlug->Unlock();
	return SA_ERROR_OK;
}








SA_ERROR StdAudioProcess::GetOutputType(SA_PATCH_MAJOR_TYPE** ppMajorType, StdAudioPatchMinorType** ppMinorType) // FUNCTION: SHH 0x10c54820 // FUNCTION: SHH360 0x82bd14e8
{
	if (CountOutputPlugs() != 1)
		return SA_ERROR_CANNOT_ATTACH;
	StdAudioPlug* pPlug = GetFirstPlug(m_OutputPlugs);
	if (IsError(pPlug))
		return SA_ERROR_INCORRECT_TYPE;
	*ppMajorType = &pPlug->m_MajorType;
	*ppMinorType = &pPlug->m_MinorType;
	pPlug->Unlock();
	return SA_ERROR_OK;
}






StdAudioPlug* StdAudioProcess::GetFirstPlug(int idPlugs) // FUNCTION: SHH 0x10c548a0 // FUNCTION: SHH360 0x82bd2208
{
	if (idPlugs)
	{
		StdAudioGroup* pGroup = LockTurn<StdAudioGroup>(idPlugs);
		if (IsError(pGroup))
			return reinterpret_cast<StdAudioPlug*>(SA_ERROR_INCORRECT_TYPE);
		int idFirstPlug = pGroup->GetFirstLockless();
		StdAudioPlug* pPlug = LockTurn<StdAudioPlug>(idFirstPlug);
		if (IsError(pPlug))
		{
			pGroup->Unlock();
			return reinterpret_cast<StdAudioPlug*>(SA_ERROR_INCORRECT_TYPE);
		}
		pGroup->Unlock();
		return pPlug;
	}
	return reinterpret_cast<StdAudioPlug*>(SA_ERROR_INCORRECT_TYPE);
}








StdAudioPlug* StdAudioProcess::LockPlug(int idPlugs, unsigned int nPlug) // FUNCTION: SHH 0x10c54960 // FUNCTION: SHH360 0x82bd22e8
{
	if (idPlugs)
	{
		int idPlug;
		StdAudioGroup* pGroup = LockTurn<StdAudioGroup>(idPlugs);
		if (IsError(pGroup))
			return reinterpret_cast<StdAudioPlug*>(SA_ERROR_INCORRECT_TYPE);
		idPlug = pGroup->GetLockless(nPlug);
		StdAudioPlug* pPlug = LockTurn<StdAudioPlug>(idPlug);
		pGroup->Unlock();
		return pPlug;
	}
	return reinterpret_cast<StdAudioPlug*>(SA_ERROR_INCORRECT_TYPE);
}












StdAudioPlug* StdAudioProcess::GetNamedPlug(const StdAudioString& sPlugName, const int idPlugs) // FUNCTION: SHH 0x10c54a00 // FUNCTION: SHH360 0x82bd23b8
{
	if (!idPlugs)
		return 0;
	StdAudioGroup* pgPlugs = m_pContext->LockTurn<StdAudioGroup>(idPlugs);
	if (IsOK(pgPlugs))
	{
		int idFoundPlug = pgPlugs->Find(sPlugName);
		pgPlugs->Unlock();
		if (IsOK(idFoundPlug))
		{
			StdAudioPlug* pPlug = m_pContext->LockTurn<StdAudioPlug>(idFoundPlug);
			if (IsOK(pPlug))
				return pPlug;
		}
	}
	return 0;
}












SA_ERROR StdAudioProcess::Attach() // FUNCTION: SHH 0x10c54af0 // FUNCTION: SHH360 0x82bd1588
{
	m_bIsAttached = true;
	return SA_ERROR_OK;
}






SA_ERROR StdAudioProcess::AttachToDefaultOutput() // FUNCTION: SHH 0x10c54b10 // FUNCTION: SHH360 0x82bd15a0
{
	int idOutput;
	StdAudioSpeaker* pOutput = 0; // NOTE: The PC path resolves the speaker by ID.
	if (!m_pContext)
		return SA_ERROR_CANNOT_ATTACH;
	idOutput = m_pContext->Find("Default Output");
	if (IsError(idOutput))
		return SA_ERROR_CANNOT_ATTACH;
	return AttachTo(idOutput);
}






SA_ERROR StdAudioProcess::Detach() // FUNCTION: SHH 0x10c54bd0 // FUNCTION: SHH360 0x82bd1648
{
	if (!m_bIsAttached)
		return SA_INFORMATION_NOT_ATTACHED;
	Stop();
	ProcessEvents();
#ifdef _XBOX
	Heartbeat(0.0);
#endif
	m_bIsAttached = false;
	return SA_ERROR_OK;
}



SA_ERROR StdAudioProcess::AttachTo(int idDownstreamProcess) // FUNCTION: SHH 0x10c54c20 // FUNCTION: SHH360 0x82bd24d0
{
	StdAudioPlug* pOutputPlug;
	int idCurrentInputPlug;
	StdAudioProcess* pDownstreamProcess;
	StdAudioPlug* pCurrentInputPlug;
	StdAudioGroup* pInputPlugs;
	unsigned int nLengthInputPlugs;
	SA_ERROR eResult;
	StdAudioGroup* pOutputPlugs;
	int idOutputPlug;

	if (!m_OutputPlugs)
	{
		Mem_PushCategory("Default output plugs", MEMORYGROUP_AUDIO);
		StdAudioGroup* pPlugs = new StdAudioGroup;
		StdAudioPlug* pPlug = new StdAudioPlug;
		Mem_PopCategory("Default output plugs");
		pPlugs->Lock();
		pPlug->Lock();
		InsertToPossessions(pPlug->m_Id);
		InsertToPossessions(pPlugs->m_Id);
		pPlug->SetName(SA_NAME_OUTPUT);
		pPlug->m_Process = m_Id;
		pPlugs->InsertLockless(pPlug->m_Id);
		m_OutputPlugs = pPlugs->m_Id;
		pPlug->Unlock();
		pPlugs->Unlock();
	}

	pOutputPlugs = LockTurn<StdAudioGroup>(m_OutputPlugs);
	if (IsError(pOutputPlugs))
		return SA_ERROR_CANNOT_ATTACH;
	if (!pOutputPlugs->LengthLockless())
	{
		StdAudioPlug* pPlug = new StdAudioPlug;
		pPlug->Lock();
		InsertToPossessions(pPlug->m_Id);
		pPlug->m_Process = m_Id;
		pOutputPlugs->InsertLockless(pPlug->m_Id);
		pPlug->Unlock();
	}

	idOutputPlug = pOutputPlugs->GetFirstLockless();
	if (IsError(idOutputPlug))
	{
		pOutputPlugs->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}
	pOutputPlug = LockTurn<StdAudioPlug>(idOutputPlug);
	if (IsError(pOutputPlug))
	{
		pOutputPlugs->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}

	pDownstreamProcess = LockTurn<StdAudioProcess>(idDownstreamProcess);
	if (IsError(pDownstreamProcess))
	{
		pOutputPlug->Unlock();
		pOutputPlugs->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}
	pDownstreamProcess->Unlock();
	pInputPlugs = LockTurn<StdAudioGroup>(pDownstreamProcess->m_InputPlugs);
	if (IsError(pInputPlugs))
	{
		pOutputPlug->Unlock();
		pOutputPlugs->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}
	pInputPlugs->Unlock();

	nLengthInputPlugs = pInputPlugs->LengthLockless();
	for (int t = 0; t < nLengthInputPlugs; ++t)
	{
		idCurrentInputPlug = pInputPlugs->GetLockless(t);
		pCurrentInputPlug = LockTurn<StdAudioPlug>(idCurrentInputPlug);
		pCurrentInputPlug->Unlock();
		if (pCurrentInputPlug->m_bControlDataRate)
			continue;

		eResult = pOutputPlug->ConnectTo(pCurrentInputPlug);
		if (!IsError(eResult))
		{
			pOutputPlug->Unlock();
			pOutputPlugs->Unlock();
			return SA_ERROR_OK;
		}
	}

	// Failure path unlocks both groups before reporting the attach failure.












#ifdef _XBOX
	pOutputPlug->Unlock();
	pOutputPlugs->Unlock();
	STDAUDIO_DEBUG(*TString("Attach %d to %d failed", m_Id, idDownstreamProcess));
	return SA_ERROR_CANNOT_ATTACH;
#else
	pOutputPlug->Unlock();
	pOutputPlugs->Unlock();
	// PC retail diagnostic sits seven lines below X360.
	// Keep both retail __LINE__ values aligned.
	STDAUDIO_DEBUG(*TString("Attach %d to %d failed", m_Id, idDownstreamProcess));
	return SA_ERROR_CANNOT_ATTACH;
#endif
}






template <class T>
T* StdAudioProcess::CacheInputPatch(StdAudioString sPlugName)
{
	if (!m_InputPlugs)
		return 0;

	StdAudioItem* pItem = m_pContext->LockTurn<StdAudioItem>(m_InputPlugs);
	if (!IsError(pItem))
	{
		int idTarget = pItem->Find(sPlugName);
		if (!IsError(idTarget))
		{
			pItem->Unlock();
			StdAudioPlug* pPlug = m_pContext->LockTurn<StdAudioPlug>(idTarget);
			if (!IsError(pPlug))
			{
				if (pPlug->m_Type != SA_ITEM_PLUG)
				{
					pPlug->Unlock();
					return 0;
				}

				T* pPatch = m_pContext->LockTurn<T>(pPlug->m_Patch);
				pPlug->Unlock();
				if (!IsError(pPatch))
				{
					pPatch->Unlock();
					return pPatch;
				}
				return 0;
			}
			return 0;
		}
		pItem->Unlock();
		return 0;
	}
	return 0;
}

template <class T>
T* StdAudioProcess::GetInputPatch()
{
	T* pPatch;
	SA_ERROR eResult;
	if (CountInputPlugs() == 1)
	{
		T* pPatch;
		StdAudioPlug* pPlug = GetFirstPlug(m_InputPlugs);
		if (IsError(pPlug))
			return reinterpret_cast<T*>(SA_ERROR_INCORRECT_TYPE);
		pPatch = LockTurn<T>(pPlug->m_Patch);
		if (IsError(pPatch))
		{
			pPlug->Unlock();
			return reinterpret_cast<T*>(SA_ERROR_INCORRECT_TYPE);
		}
		pPlug->Unlock();
		return pPatch;
	}

	pPatch = CacheInputPatch<T>("Input");
	if (!pPatch)
		return reinterpret_cast<T*>(SA_ERROR_INCORRECT_TYPE);
	while ((eResult = pPatch->Lock()) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	if (IsError(eResult))
		return reinterpret_cast<T*>(eResult);
	return pPatch;
}

template <class T>
T* StdAudioProcess::GetOutputPatch()
{
	T* pPatch;
	StdAudioPlug* pPlug;
	if (CountOutputPlugs() != 1)
		return reinterpret_cast<T*>(SA_ERROR_INCORRECT_TYPE);
	pPlug = GetFirstPlug(m_OutputPlugs);
	if (IsError(pPlug))
		return reinterpret_cast<T*>(SA_ERROR_INCORRECT_TYPE);
	pPatch = LockTurn<T>(pPlug->m_Patch);
	if (IsError(pPatch))
	{
		pPlug->Unlock();
		return reinterpret_cast<T*>(SA_ERROR_INCORRECT_TYPE);
	}
	pPlug->Unlock();
	return pPatch;
}

template StdAudioPatchFloat* StdAudioProcess::CacheInputPatch<StdAudioPatchFloat>(StdAudioString);
template StdAudioPatchByte* StdAudioProcess::CacheInputPatch<StdAudioPatchByte>(StdAudioString);
template StdAudioPatchFloat* StdAudioProcess::GetInputPatch<StdAudioPatchFloat>();
template StdAudioPatchByte* StdAudioProcess::GetInputPatch<StdAudioPatchByte>();
template StdAudioPatchFloat* StdAudioProcess::GetOutputPatch<StdAudioPatchFloat>();
template StdAudioPatchByte* StdAudioProcess::GetOutputPatch<StdAudioPatchByte>();

// FUNCTION: SHH 0x10c56c60 ??$CacheInputPatch@UStdAudioPatchFloat@StdAudio@@@StdAudioProcess@StdAudio@@QAEPAUStdAudioPatchFloat@1@UStdAudioString@1@@Z // FUNCTION: SHH360 0x82bd2f30
// FUNCTION: SHH 0x10c571e0 ??$CacheInputPatch@UStdAudioPatchByte@StdAudio@@@StdAudioProcess@StdAudio@@QAEPAUStdAudioPatchByte@1@UStdAudioString@1@@Z // FUNCTION: SHH360 0x82bd3160
// FUNCTION: SHH 0x10c567a0 ??$GetInputPatch@UStdAudioPatchFloat@StdAudio@@@StdAudioProcess@StdAudio@@QAEPAUStdAudioPatchFloat@1@XZ // FUNCTION: SHH360 0x82bd34d0
// FUNCTION: SHH 0x10c56910 ??$GetInputPatch@UStdAudioPatchByte@StdAudio@@@StdAudioProcess@StdAudio@@QAEPAUStdAudioPatchByte@1@XZ // FUNCTION: SHH360 0x82bd3620
// FUNCTION: SHH 0x10c56a80 ??$GetOutputPatch@UStdAudioPatchFloat@StdAudio@@@StdAudioProcess@StdAudio@@QAEPAUStdAudioPatchFloat@1@XZ // FUNCTION: SHH360 0x82bd2d90
// FUNCTION: SHH 0x10c56b70 ??$GetOutputPatch@UStdAudioPatchByte@StdAudio@@@StdAudioProcess@StdAudio@@QAEPAUStdAudioPatchByte@1@XZ // FUNCTION: SHH360 0x82bd2e60






















SA_ERROR StdAudioProcess::Play() // FUNCTION: SHH 0x10c55170 // FUNCTION: SHH360 0x82bd16f0
{
	StdAudioEvent* pEvent = m_pContext->GetFreeEvent();
	if (IsOK(pEvent))
	{
		pEvent->m_EventType = SA_EVENT_START;
		EnqueueEvent(*pEvent);
		return SA_ERROR_OK;
	}
	return SA_ERROR_OUT_OF_EVENTS;
}














SA_ERROR StdAudioProcess::Play(const int id) // FUNCTION: SHH 0x10c551d0 // FUNCTION: SHH360 0x82bd1770
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

SA_ERROR StdAudioProcess::Play(const StdAudioString) // FUNCTION: SHH 0x10c551f0 // FUNCTION: SHH360 0x82bd1780
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

SA_ERROR StdAudioProcess::Pause() // FUNCTION: SHH 0x10c55220 // FUNCTION: SHH360 0x82bd17b0
{
	if (m_State == SA_PROCESS_PAUSE)
		return SA_ERROR_OK;
	StdAudioEvent* pEvent = m_pContext->GetFreeEvent();
	if (IsError(pEvent))
		return SA_ERROR_OUT_OF_EVENTS;
	pEvent->m_EventType = SA_EVENT_PAUSE;
	EnqueueEvent(*pEvent);
	return SA_ERROR_OK;
}




SA_ERROR StdAudioProcess::Resume() // FUNCTION: SHH 0x10c55290 // FUNCTION: SHH360 0x82bd1838
{
	StdAudioEvent* pEvent = m_pContext->GetFreeEvent();
	if (IsError(pEvent))
		return SA_ERROR_OUT_OF_EVENTS;
	pEvent->m_EventType = SA_EVENT_START;
	EnqueueEvent(*pEvent);
	return SA_ERROR_OK;
}



SA_ERROR StdAudioProcess::Pause(const int id) // FUNCTION: SHH 0x10c552f0 // FUNCTION: SHH360 0x82bd18b8
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

SA_ERROR StdAudioProcess::Pause(const StdAudioString) // FUNCTION: SHH 0x10c55310 // FUNCTION: SHH360 0x82bd18c8
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

SA_ERROR StdAudioProcess::Stop() // FUNCTION: SHH 0x10c55340 // FUNCTION: SHH360 0x82bd18f8
{
	StdAudioEvent* pEvent = m_pContext->GetFreeEvent();
	if (IsError(pEvent))
		return SA_ERROR_OUT_OF_EVENTS;
	pEvent->m_EventType = SA_EVENT_STOP;
	EnqueueEvent(*pEvent);
	return SA_ERROR_OK;
}












SA_ERROR StdAudioProcess::Stop(const int id) // FUNCTION: SHH 0x10c553a0 // FUNCTION: SHH360 0x82bd1978
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

SA_ERROR StdAudioProcess::Stop(const StdAudioString) // FUNCTION: SHH 0x10c553c0 // FUNCTION: SHH360 0x82bd1988
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

SA_ERROR StdAudioProcess::Destroy() // FUNCTION: SHH 0x10c553f0 // FUNCTION: SHH360 0x82bd19b8
{
	if (m_pContext)
		return m_pContext->Destroy(m_Id);
	return SA_ERROR_NOT_AN_ITEM;
}


SA_ERROR StdAudioProcess::Halt() // FUNCTION: SHH 0x10c55430 // FUNCTION: SHH360 0x82bd19f0
{
	return Detach();
}

SA_ERROR StdAudioProcess::CreatePatches() // FUNCTION: SHH 0x10c55450 // FUNCTION: SHH360 0x82bd1a00
{
	return SA_ERROR_OK;
}

SA_ERROR StdAudioProcess::CreatePlugs() // FUNCTION: SHH 0x10c55460 // FUNCTION: SHH360 0x82bd1a08
{
	return SA_ERROR_OK;
}

SA_ERROR StdAudioProcess::InsertToPossessions(int idToInsert) // FUNCTION: SHH 0x10c55470 // FUNCTION: SHH360 0x82bd28e8
{
	StdAudioPossessions* pgPossessions;
	SA_ERROR eResult;
	if (IsError(idToInsert))
		return SA_ERROR_NOT_AN_ITEM;

	{
		StdAudioLockAuto autoLock(m_pContext->GetPossessionCreationLock());
		if (!m_PossessionGroup)
		{
			Mem_PushCategory("Possessions", MEMORYGROUP_AUDIO);
			StdAudioPossessions* pgPossessions = new StdAudioPossessions;
			Mem_PopCategory("Possessions");
			pgPossessions->Lock();
			m_PossessionGroup = pgPossessions->m_Id;
			pgPossessions->m_bSerializeInContext = false;
			pgPossessions->Unlock();
		}
	}
	pgPossessions = LockTurn<StdAudioPossessions>(m_PossessionGroup);
	if (IsError(pgPossessions))
		return SA_ERROR_CANNOT_LOCK;
	if (pgPossessions->m_Type != SA_ITEM_POSSESSIONS)
	{
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Possession group incorrect");)
		STD_XBOX_ONLY(pgPossessions->Unlock();)
		STD_XBOX_ONLY(return SA_ERROR_NOT_AN_ITEM;)
	STD_XBOX_ONLY(})
	STD_XBOX_ONLY(if (pgPossessions->ContainsLockless(idToInsert)))
	STD_XBOX_ONLY({)
		// Keep X360 (971/979/987) and PC (978/986/994) diagnostics aligned.
		STD_PC_ONLY(STDAUDIO_DEBUG("Possession group incorrect"); pgPossessions->Unlock(); return SA_ERROR_NOT_AN_ITEM; })
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Item already exists in possessions, skipping insert");)
		STD_XBOX_ONLY(pgPossessions->Unlock();)
		STD_XBOX_ONLY(return SA_ERROR_OK;)
	STD_XBOX_ONLY(})
	STD_XBOX_ONLY(eResult = pgPossessions->InsertLockless(idToInsert);)
	STD_XBOX_ONLY(if (IsError(eResult)) {)
	STD_PC_ONLY(if (pgPossessions->ContainsLockless(idToInsert)) {)
		STD_PC_ONLY(STDAUDIO_DEBUG("Item already exists in possessions, skipping insert"); pgPossessions->Unlock(); return SA_ERROR_OK; })
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Cannot insert item into possessions");)
		STD_XBOX_ONLY(pgPossessions->Unlock();)
		STD_XBOX_ONLY(return eResult; })
	STD_XBOX_ONLY(pgPossessions->Unlock(); return SA_ERROR_OK;)
	STD_PC_ONLY(eResult = pgPossessions->InsertLockless(idToInsert);)
	STD_PC_ONLY(if (IsError(eResult)))
	STD_PC_ONLY({)
		STD_PC_ONLY(STDAUDIO_DEBUG("Cannot insert item into possessions");)
		STD_PC_ONLY(pgPossessions->Unlock();)
		STD_PC_ONLY(return eResult; })
	STD_PC_ONLY(pgPossessions->Unlock(); return SA_ERROR_OK;)
}










SA_ERROR StdAudioProcess::RemoveFromPossessions(int idToRemove) // FUNCTION: SHH 0x10c556f0 // FUNCTION: SHH360 0x82bd2b20
{
	StdAudioPossessions* pgPossessions;
	SA_ERROR eResult;
	if (IsError(idToRemove))
		return SA_ERROR_NOT_AN_ITEM;
	if (!m_PossessionGroup)
		return SA_ERROR_NOT_AN_ITEM;
	pgPossessions = LockTurn<StdAudioPossessions>(m_PossessionGroup);
	if (IsError(pgPossessions))
		return SA_ERROR_CANNOT_LOCK;
	if (pgPossessions->m_Type != SA_ITEM_POSSESSIONS)
	{
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Possession group incorrect");)
		STD_XBOX_ONLY(pgPossessions->Unlock();)
		STD_XBOX_ONLY(return SA_ERROR_NOT_AN_ITEM;)
	STD_XBOX_ONLY(})
	STD_XBOX_ONLY(eResult = pgPossessions->RemoveLockless(idToRemove);)
	STD_XBOX_ONLY(if (IsError(eResult)))
	STD_XBOX_ONLY({)
		STD_PC_ONLY(STDAUDIO_DEBUG("Possession group incorrect"); pgPossessions->Unlock(); return SA_ERROR_NOT_AN_ITEM; })
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Cannot remove item from possessions");)
		STD_XBOX_ONLY(pgPossessions->Unlock();)
		STD_XBOX_ONLY(return eResult; })
	STD_XBOX_ONLY(pgPossessions->Unlock(); return SA_ERROR_OK;)
	STD_PC_ONLY(eResult = pgPossessions->RemoveLockless(idToRemove);)
	STD_PC_ONLY(if (IsError(eResult)))
	STD_PC_ONLY({)
		STD_PC_ONLY(STDAUDIO_DEBUG("Cannot remove item from possessions");)
		STD_PC_ONLY(pgPossessions->Unlock();)
		STD_PC_ONLY(return eResult; })
	STD_PC_ONLY(pgPossessions->Unlock(); return SA_ERROR_OK;)
}

bool StdAudioProcess::DoesProduceSound() { return false; } // FUNCTION: SHH 0x10c55850 // FUNCTION: SHH360 0x82bd1a10




STD_XBOX_ONLY(float StdAudioProcess::GetPlugControlVariable(StdAudioString plugName) const { STDAUDIO_DEBUG(*TString("Unable to find control variable for plug '%s'", *plugName)); return 0.0f; }) // FUNCTION: SHH360 0x82bd2c88





STD_XBOX_ONLY(void StdAudioProcess::SetPlugControlVariable(StdAudioString plugName, float value) { STDAUDIO_DEBUG(*TString("Unable to find control variable for plug '%s'", *plugName)); }) // FUNCTION: SHH360 0x82bd2d10
STD_PC_ONLY(float StdAudioProcess::GetPlugControlVariable(StdAudioString plugName) const { STDAUDIO_DEBUG(*TString("Unable to find control variable for plug '%s'", *plugName)); return 0.0f; }) // FUNCTION: SHH 0x10c55860





STD_PC_ONLY(void StdAudioProcess::SetPlugControlVariable(StdAudioString plugName, float value) { STDAUDIO_DEBUG(*TString("Unable to find control variable for plug '%s'", *plugName)); }) // FUNCTION: SHH 0x10c55930













SA_ERROR StdAudioProcess::SetParent(StdAudioProcess* pParent) // FUNCTION: SHH 0x10c559f0 // FUNCTION: SHH360 0x82bd1a18
{
	return SA_WARNING_NOT_IMPLEMENTED;
}

StdAudioProcess* StdAudioProcess::GetParent() // FUNCTION: SHH 0x10c55a10 // FUNCTION: SHH360 0x82bd1a28
{
	return 0;
}

SA_ERROR StdAudioProcess::BecomeBusProcess() // FUNCTION: SHH 0x10c55a20 // FUNCTION: SHH360 0x82bd1a30
{
	return SA_ERROR_OK;
}

void StdAudioProcess::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c55a30 // FUNCTION: SHH360 0x82bd3a28
{
	if (!f.XML_IsReading())
		Halt();

	StdAudioItem::XML_Serialize(f);
	f.XML_Attr("InputPlugs", reinterpret_cast<unsigned int&>(m_InputPlugs));
	f.XML_Attr("OutputPlugs", reinterpret_cast<unsigned int&>(m_OutputPlugs));
	f.XML_Attr("PossessionGroup", reinterpret_cast<unsigned int&>(m_PossessionGroup));

	if (m_pContext->GetSerializePossessions() && m_PossessionGroup && !IsError(m_PossessionGroup))
	{
		StdAudioPossessions* pPossessions;
		if (f.XML_IsReading())
		{
			pPossessions = new StdAudioPossessions;
			f.XML_Element("Possessions", *pPossessions, 0, "id");
		}
		else
		{
			pPossessions = LockTurn<StdAudioPossessions>(m_PossessionGroup);
			if (!IsError(pPossessions))
			{
				f.XML_Element("Possessions", *pPossessions, 0, "id");
				pPossessions->Unlock();
			}
		}
	}

	m_bIsAttached = false;
}









double StdAudioProcess::GetOffset() // FUNCTION: SHH 0x10c55c10 // FUNCTION: SHH360 0x82bd1a38
{
	return UNKNOWN_TIME;
}

double StdAudioProcess::GetLength() // FUNCTION: SHH 0x10c55c30 // FUNCTION: SHH360 0x82bd1a48
{
	return UNKNOWN_TIME;
}
// The map extent also covers the following XML name validator.

// FUNCTION: SHH 0x10c56600 ??_GStdAudioProcess@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bd3770
// Verify the compiler-generated deleting destructor with the process vtable.

// FUNCTION: SHH 0x10c56640 ??$XML_Element@UStdAudioPossessions@StdAudio@@@TXMLPropertyFormatter@@QAEXPBDAAUStdAudioPossessions@StdAudio@@00@Z // FUNCTION: SHH360 0x82bd3978

template void TXMLPropertyFormatter::XML_Element<StdAudio::StdAudioPossessions>(char const*, StdAudio::StdAudioPossessions&, char const*, char const*);
// Needs the XML formatter element template.

// FUNCTION: SHH 0x10c56f40 ??$XML_Element@UStdAudioPossessions@StdAudio@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUStdAudioPossessions@StdAudio@@11@Z // FUNCTION: SHH360 0x82bd37c0
template void TXMLPropertyTextStreamWriter::XML_Element<StdAudio::StdAudioPossessions>(TXMLPropertyFormatter&, char const*, StdAudio::StdAudioPossessions&, char const*, char const*);
// Needs the XML text-writer element template.

// FUNCTION: SHH 0x10c55c50 static ValidateName // FUNCTION: SHH360 0x82bd1250 static ValidateName
// Needs the Standard XML name validator at its original header path.

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82bd1a58 ??$LockTurn@UStdAudioEvent@StdAudio@@@StdAudioItem@StdAudio@@QAAPAUStdAudioEvent@1@H@Z
// FUNCTION: SHH360 0x82bd1aa0 ??$LockTurn@UStdAudioPatchByte@StdAudio@@@StdAudioItem@StdAudio@@QAAPAUStdAudioPatchByte@1@H@Z
// FUNCTION: SHH360 0x82bd1ae8 ??$XML_SerializationDelegate@UStdAudioPossessions@StdAudio@@@@YAXAAUStdAudioPossessions@StdAudio@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82bd30d0 ??$XML_Element@UStdAudioPossessions@StdAudio@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUStdAudioPossessions@StdAudio@@11@Z
// FUNCTION: SHH360 0x82bd3130 ??$XML_Element@UStdAudioPossessions@StdAudio@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUStdAudioPossessions@StdAudio@@11@Z
// FUNCTION: SHH360 0x82bd3148 ??$XML_Element@UStdAudioPossessions@StdAudio@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUStdAudioPossessions@StdAudio@@11@Z

// FUNCTION: SHH360 0x8319c878 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c8b8 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c8f8 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c938 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c978 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1498 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e14a8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e14b8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e14c8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
