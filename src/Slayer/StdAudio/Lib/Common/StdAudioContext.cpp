#ifdef _XBOX
#include "Slayer/Standard/TXMLPropertyFormatter.h" // FUNCTION: SHH360 0x82bb3868 static ValidateName
#endif
#include "StdHashMulti.h"
#include "StdAudioContext.h"
#include <slayer/standard/TXMLPropertyFormatter.hpp>
#include "StdAudioEvent.h"
#include "StdAudioEventPool.h"
#include "StdAudioFactory.h"
#include "StdAudioMemory.h"
#include "StdAudioReaper.h"
#include "StdAudioSpeaker.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../Standard/StdTimer.h"
#include "../PC-Win32/StdAudioClockPCWin32.h"
#include "../../StdAudioFilter.h"
// include: c:\slayer\PC\Slayer\Standard
using namespace StdAudio;
// include: c:\slayer\pc\slayer\stdaudio
StdAudioContext* StdAudio::g_pDefaultStdAudioContext; // GLOBAL: SHH 0x11b7bfc0
// include: c:\slayer\pc
#include "StdAudioLockAuto.h"
namespace {
const int CONTEXT_ID = 0xFF00; const int FIRST_STATIC_ID = 0x10F00;
const int FIRST_DYNAMIC_ID = 0x11F00; const unsigned int NUM_STARTUP_PASSES = 5;
const unsigned int CONTEXT_HASH_DIVISOR = 0x7F80; const char EMPTY_NAME[] = "";
}
namespace StdAudio {
static void* Hash_Allocate(int nSize) // FUNCTION: SHH 0x10c29680 static StdAudio::Hash_Allocate
{
	void* pData = StdAudioMemory::Malloc(nSize);
	return pData;
}
static void Hash_Deallocate(void* pData, int nSize) // FUNCTION: SHH 0x10c296a0 static StdAudio::Hash_Deallocate // FUNCTION: SHH360 0x82bb3940 static StdAudio::Hash_Deallocate
{
	StdAudioMemory::Free(pData);
}
}
#include "../360/StdAudioHeart.h"
#ifdef _XBOX
#include <slayer\standard\StdDynArray.hpp>
#include "../360/StdAudioSpeaker360.h"
#else
#include <StdDynArray.hpp>
#include "../PC-Win32/StdAudioSpeakerPCWin32.h"
#endif
#include "StdAudioRest.h"

StdAudioContext::StdAudioContext() // FUNCTION: SHH 0x10c29090 // FUNCTION: SHH360 0x82bb70f0
	: m_Benchmarks(0), m_ItemHash(Hash_Allocate, Hash_Deallocate, false),
	m_NameHash(Hash_Allocate, Hash_Deallocate, false), m_pgPendingRemovals(0)
{
	m_pReaper = 0;
	m_Type = SA_ITEM_CONTEXT;
	m_bSerializeInContext = false;
	m_bSerializePossessions = false;
	m_bIsPreCaching.Set(false);
	m_Size = sizeof(StdAudioContext);






	SetAsDefaultContext();





	if (m_pContext)
		m_pContext->Remove(this);
	m_pContext = this;
	m_Id = CONTEXT_ID;
	{
#ifndef _XBOX
		StdAudioLockAuto lock(m_pContext->m_IdLock);
#endif
		m_NextAvailableId = m_Id;
	}
	m_ItemHash.SetDivisor(CONTEXT_HASH_DIVISOR);
	m_NameHash.SetDivisor(CONTEXT_HASH_DIVISOR);


	m_ItemHash.Insert(m_Id, this);
	m_NameHash.Insert(m_Name.GetHash(), m_Id);

	m_pDefaultOutput = 0;



	m_pEventPool = new StdAudioEventPool;
	m_pgHasEventsPending = new StdAudioGroup;
	m_pgHasEventsPending->m_bSerializeInContext = false;
#ifdef _XBOX
	m_pDefaultOutput = new StdAudioSpeaker360;
#else
	m_pDefaultOutput = new StdAudioSpeakerPCWin32;
#endif










	CreatePossessions();

	if (m_pDefaultOutput)
		m_pDefaultOutput->Play();

	m_pHeart = new StdAudioHeart;



#ifdef _XBOX
	for (int t = 0; t < NUM_STARTUP_PASSES; t++) Heartbeat();
	if (IsError(m_pHeart->Start()))
		STDAUDIO_DEBUG("Error starting heartbeat; sounds will be unavaible");
#else
	for (int t = 0; t < NUM_STARTUP_PASSES; t++) Heartbeat();
	if (IsError(m_pHeart->Start()))
		STDAUDIO_DEBUG("Error starting heartbeat; sounds will be unavaible");
#endif
	for (int t = 0; t < NUM_STARTUP_PASSES; t++)
		StdAudioRest::Rest();

	m_pgPendingRemovals = new StdAudioGroup;


	m_pReaper = new StdAudioReaper;


	{
#ifndef _XBOX
		StdAudioLockAuto lock(m_pContext->m_IdLock);
#endif
		m_NextAvailableId = FIRST_STATIC_ID;
	}

	for (int t = 0; t < NUM_STARTUP_PASSES; t++)
		StdAudioRest::Rest();

	SetFermata(false);
}
#include "../../StdAudioCoder.h"

StdAudioContext::~StdAudioContext() // FUNCTION: SHH 0x10c296c0 // FUNCTION: SHH360 0x82bb6678
{
	if (m_pHeart)
	{
		delete m_pHeart;
		m_pHeart = 0;
	}

	if (m_pgHasEventsPending)
	{
		m_pgHasEventsPending->Purge();
		delete m_pgHasEventsPending;
		m_pgHasEventsPending = 0;
	}

	if (m_pEventPool)
	{
		delete m_pEventPool;
		m_pEventPool = 0;
	}

	if (!IsError(m_pDefaultOutput))
		delete m_pDefaultOutput;



	if (m_PossessionGroup)
	{
		StdAudioPossessions* pPossessions = LockTurn<StdAudioPossessions>(m_PossessionGroup);
		if (pPossessions)
		{
			pPossessions->Unlock();
			delete pPossessions;
		}
		m_PossessionGroup = 0;
	}





	ExecutePendingRemovals();

	if (m_pgPendingRemovals)
	{




		StdAudioGroup* pOriginalPendingRemovals = m_pgPendingRemovals;
		m_pgPendingRemovals = 0;
		delete m_pgPendingRemovals; // the original deletes the member it has just cleared (R36)
	}

	unsigned int nItems = LengthLockless();
	int idCurrent;
	StdAudioItem* pItem;


	while (LengthLockless())
	{
		idCurrent = GetFirstLockless();
#ifdef _XBOX
		pItem = LockTry<StdAudioItem>(idCurrent);
#else
		pItem = LockTurn<StdAudioItem>(idCurrent, 0x4000);
#endif
		if (!IsError(pItem) && pItem->m_pContext == this)
		{
			if (pItem->m_bIsProcess)
			{
				StdAudioProcess* pProcess = static_cast<StdAudioProcess*>(pItem);
				pProcess->m_bIsAttached = false;
				pProcess->m_bEventsEnqueuedLastTick.Set(false);
				pProcess->m_State = SA_PROCESS_STOP;
			}
			delete pItem;
		}
		else
		{
#ifdef _XBOX
			if (!IsError(idCurrent)) {
				RemoveLockless(idCurrent);
				STDAUDIO_DEBUG(*TString("Could not lock item %d for destruction: item may be leaked if heap is not reset now", idCurrent));
			}
#else
			if (!IsError(idCurrent))
			{
				RemoveLockless(idCurrent);
				// PC destruction diagnostic sits seven lines below X360.
				STDAUDIO_DEBUG(*TString("Could not lock item %d for destruction: item may be leaked if heap is not reset now", idCurrent));
			}
#endif
		}
	}


	StdAudioDecoderOGG::ReleaseAllMemoryPools();

	m_ItemHash.Remove(m_Id, this);








	if (g_pDefaultStdAudioContext == this)
		g_pDefaultStdAudioContext = 0;











}




SA_ERROR StdAudioContext::SetPreCaching(bool bIsPreCaching) // FUNCTION: SHH 0x10c29c70 // FUNCTION: SHH360 0x82bb47c8
{
	m_bIsPreCaching.Set(bIsPreCaching);
	return SA_ERROR_OK;
}

bool StdAudioContext::GetPreCaching() // FUNCTION: SHH 0x10c29ca0 // FUNCTION: SHH360 0x82bb47f8
{
	return m_bIsPreCaching.Get();
}
SA_ERROR StdAudioContext::EnqueueEvent(StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c29cc0 // FUNCTION: SHH360 0x82bb5790
{
#ifdef _XBOX
	m_pContext->ReleaseEvent(&theEvent); STDAUDIO_DEBUG("Context cannot process events");
	m_bEventsEnqueuedLastTick.Set(false);
	return SA_ERROR_CANNOT_ATTACH;
#else
	m_pContext->ReleaseEvent(&theEvent);
	// PC diagnostic sits seven lines below X360.
	// Keep both retail __LINE__ values aligned.
	STDAUDIO_DEBUG("Context cannot process events");
	m_bEventsEnqueuedLastTick.Set(false);
	return SA_ERROR_CANNOT_ATTACH;
#endif
}


SA_ERROR StdAudioContext::Insert(StdAudioItem* itemToInsert) // FUNCTION: SHH 0x10c29d40 // FUNCTION: SHH360 0x82bb5cf0
{
	SA_ERROR status;
	while ((status = m_HashLock.Lock(itemToInsert->m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();

	while (IsError(status = StdAudioGroup::Insert(itemToInsert)))
	{
		if (status != SA_ERROR_CANNOT_LOCK)
		{



			STD_XBOX_ONLY(STDAUDIO_DEBUG("Could not insert item into context");)
			STD_XBOX_ONLY(m_HashLock.Unlock();)
			STD_XBOX_ONLY(return status;)
		STD_XBOX_ONLY(})
		STD_XBOX_ONLY(StdAudioRest::Rest();)
	STD_XBOX_ONLY(})
	STD_XBOX_ONLY(if (IsError(status)))
			STD_PC_ONLY(STDAUDIO_DEBUG("Could not insert item into context"); m_HashLock.Unlock(); return status; })
		STD_PC_ONLY(StdAudioRest::Rest(); })
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Could not lock hash table for insert");)
	STD_XBOX_ONLY(Mem_PushCategory("Hash table", MEMORYGROUP_AUDIO);)
	STD_XBOX_ONLY(m_ItemHash.Insert(itemToInsert->m_Id, itemToInsert);)
	STD_XBOX_ONLY(StdAudioString name = itemToInsert->GetName();)
	STD_XBOX_ONLY(if (name != EMPTY_NAME && name != "Input" && name != "Output" && name != "None"))
		STD_XBOX_ONLY(m_NameHash.Insert(itemToInsert->GetName().GetHash(), itemToInsert->m_Id);)
	STD_PC_ONLY(if (IsError(status)))
		STD_PC_ONLY(STDAUDIO_DEBUG("Could not lock hash table for insert");)
	STD_PC_ONLY(Mem_PushCategory("Hash table", MEMORYGROUP_AUDIO);)
	STD_PC_ONLY(m_ItemHash.Insert(itemToInsert->m_Id, itemToInsert);)
	STD_PC_ONLY(StdAudioString name = itemToInsert->GetName();)
	STD_PC_ONLY(if (name != EMPTY_NAME && name != "Input" && name != "Output" && name != "None"))
		STD_PC_ONLY(m_NameHash.Insert(itemToInsert->GetName().GetHash(), itemToInsert->m_Id);)
	Mem_PopCategory("Hash table");
	m_HashLock.Unlock();
	return SA_ERROR_OK;
}



SA_ERROR StdAudioContext::Remove(StdAudioItem* itemToRemove) // FUNCTION: SHH 0x10c29f70 // FUNCTION: SHH360 0x82bb69e0
{
	SA_ERROR status;


	while ((status = m_HashLock.Lock(itemToRemove->m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();








	STD_XBOX_ONLY(if (IsError(status)))
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Could not lock hash table for remove");)
	STD_XBOX_ONLY(while (IsError(status = StdAudioGroup::Remove(itemToRemove))))
	STD_XBOX_ONLY({)
		STD_XBOX_ONLY(if (status != SA_ERROR_CANNOT_LOCK))
		STD_XBOX_ONLY({)
	STD_PC_ONLY(if (IsError(status)))
			STD_XBOX_ONLY(STDAUDIO_DEBUG("Could not remove item from context"); m_HashLock.Unlock(); return status; })
		STD_PC_ONLY(STDAUDIO_DEBUG("Could not lock hash table for remove");)
		STD_XBOX_ONLY(StdAudioRest::Rest(); })
	STD_PC_ONLY(while (IsError(status = StdAudioGroup::Remove(itemToRemove))))
	STD_PC_ONLY({)
		STD_PC_ONLY(if (status != SA_ERROR_CANNOT_LOCK))
		STD_PC_ONLY({)
			STD_PC_ONLY(STDAUDIO_DEBUG("Could not remove item from context"); m_HashLock.Unlock(); return status; })
		STD_PC_ONLY(StdAudioRest::Rest(); })
	if (m_ItemHash.Contains(itemToRemove->m_Id))
	{
		StdAudioItem* pItem = m_ItemHash.Find(itemToRemove->m_Id)->Get();
		STD_XBOX_ONLY(if (pItem != itemToRemove) STDAUDIO_DEBUG("Item hash table collision: multiple items with same ID");)
		STD_XBOX_ONLY(if (pItem) m_ItemHash.Remove(itemToRemove->m_Id, itemToRemove); })
	STD_XBOX_ONLY(if (m_NameHash.Contains(itemToRemove->GetName().GetHash(), itemToRemove->m_Id)))
		STD_XBOX_ONLY(m_NameHash.Remove(itemToRemove->GetName().GetHash(), itemToRemove->m_Id);)
	STD_XBOX_ONLY(m_HashLock.Unlock();)
	STD_XBOX_ONLY(return SA_ERROR_OK;)
		STD_PC_ONLY(if (pItem != itemToRemove))
			STD_PC_ONLY(STDAUDIO_DEBUG("Item hash table collision: multiple items with same ID");)
		STD_PC_ONLY(if (pItem) m_ItemHash.Remove(itemToRemove->m_Id, itemToRemove); })
	STD_PC_ONLY(if (m_NameHash.Contains(itemToRemove->GetName().GetHash(), itemToRemove->m_Id)))
		STD_PC_ONLY(m_NameHash.Remove(itemToRemove->GetName().GetHash(), itemToRemove->m_Id);)
	STD_PC_ONLY(m_HashLock.Unlock();)
	STD_PC_ONLY(return SA_ERROR_OK;)
}


SA_ERROR StdAudioContext::RemoveFromHashLockless(int id) // FUNCTION: SHH 0x10c2a2a0 // FUNCTION: SHH360 0x82bb6c30
{
	StdAudioItem* pItem = 0;
	if (m_ItemHash.Contains(id))
	{
		pItem = m_ItemHash.Find(id)->Get();
		if (pItem)
			m_ItemHash.Remove(id, pItem);
	}
	unsigned int hash;
	if (pItem)
		hash = pItem->GetName().GetHash();
	if (pItem && m_NameHash.Contains(hash, id))
		m_NameHash.Remove(hash, id);
	return SA_ERROR_OK;
}








SA_ERROR StdAudioContext::ScheduleIDForRemoval(int id) // FUNCTION: SHH 0x10c2a3e0 // FUNCTION: SHH360 0x82bb6d10
{
	if (!m_pgPendingRemovals)
	{
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Cannot schedule ID for removal; shutting down context now?"); return SA_ERROR_NOT_AN_ITEM; })
	STD_XBOX_ONLY(SA_ERROR eResult = SA_ERROR_OK;)
	STD_XBOX_ONLY(while ((eResult = m_HashLock.Lock(id)) == SA_ERROR_CANNOT_LOCK))
		STD_XBOX_ONLY(StdAudioRest::Rest();)
	// Keep X360 (424/434/445) and PC (431/441/452) diagnostics aligned.
	// Both branches execute the same lock-and-schedule sequence.
	// PC shutdown diagnostic sits at line 431.
		STD_PC_ONLY(STDAUDIO_DEBUG("Cannot schedule ID for removal; shutting down context now?"); return SA_ERROR_NOT_AN_ITEM; })
	STD_PC_ONLY(SA_ERROR eResult = SA_ERROR_OK;)
	STD_XBOX_ONLY(if (IsError(eResult)))
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Could not lock hash table for remove");)
	STD_XBOX_ONLY(while ((eResult = m_pgPendingRemovals->Insert(id)) == SA_ERROR_CANNOT_LOCK))
		STD_XBOX_ONLY(StdAudioRest::Rest();)
	STD_PC_ONLY(while ((eResult = m_HashLock.Lock(id)) == SA_ERROR_CANNOT_LOCK))
		STD_PC_ONLY(StdAudioRest::Rest();)
	STD_XBOX_ONLY(StdAudioItem* pItem = 0;)
	STD_PC_ONLY(if (IsError(eResult)))
		STD_PC_ONLY(STDAUDIO_DEBUG("Could not lock hash table for remove");)
	STD_XBOX_ONLY(if (m_ItemHash.Contains(id)) { pItem = m_ItemHash.Find(id)->Get();)
	STD_PC_ONLY(while ((eResult = m_pgPendingRemovals->Insert(id)) == SA_ERROR_CANNOT_LOCK) StdAudioRest::Rest();)
	STD_XBOX_ONLY(if (pItem->m_Id != id))
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Item hash table collision: multiple items with same ID");)
	STD_XBOX_ONLY(if (pItem) m_ItemHash.Remove(id, pItem); })
	STD_XBOX_ONLY(if (pItem && m_NameHash.Contains(pItem->GetName().GetHash(), id)) m_NameHash.Remove(pItem->GetName().GetHash(), id);)
	STD_XBOX_ONLY(m_HashLock.Unlock(); return SA_ERROR_OK;)
	STD_PC_ONLY(StdAudioItem* pItem = 0;)
	STD_PC_ONLY(if (m_ItemHash.Contains(id)) { pItem = m_ItemHash.Find(id)->Get();)
		STD_PC_ONLY(if (pItem->m_Id != id))
			STD_PC_ONLY(STDAUDIO_DEBUG("Item hash table collision: multiple items with same ID");)
		STD_PC_ONLY(if (pItem) m_ItemHash.Remove(id, pItem); })
	STD_PC_ONLY(if (pItem && m_NameHash.Contains(pItem->GetName().GetHash(), id)) m_NameHash.Remove(pItem->GetName().GetHash(), id);)
	STD_PC_ONLY(m_HashLock.Unlock(); return SA_ERROR_OK;)
}






SA_ERROR StdAudioContext::ExecutePendingRemovals() // FUNCTION: SHH 0x10c2a720 // MATCH-PENDING: R17, one code-free statement (line 569) at X360 _d lines 561-565 (no code there; owner ruling 2026-12-11) // FUNCTION: SHH360 0x82bb4800
{
	if (!m_pgPendingRemovals)
	{


		STD_XBOX_ONLY(STDAUDIO_DEBUG("Cannot execute pending removals -- context shutting down?"); return SA_ERROR_NOT_AN_ITEM; })
	STD_XBOX_ONLY(SA_ERROR eResult;)
	STD_XBOX_ONLY(while ((eResult = m_HashLock.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK))
		STD_XBOX_ONLY(StdAudioRest::Rest();)
	// Keep X360 (469/477/481) and PC (476/484/488) diagnostics aligned.
	// Both branches acquire m_HashLock and lock m_pgPendingRemovals.
	// PC shutdown diagnostic sits at line 476.
		STD_PC_ONLY(STDAUDIO_DEBUG("Cannot execute pending removals -- context shutting down?"); return SA_ERROR_NOT_AN_ITEM; })
	STD_XBOX_ONLY(if (IsError(eResult)) STDAUDIO_DEBUG("Could not lock hash table for remove");)
	STD_PC_ONLY(SA_ERROR eResult;)
	STD_XBOX_ONLY(if (IsError(m_pgPendingRemovals->LockTurn())))
	STD_XBOX_ONLY({)
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Could not hard lock pending removals group"); return SA_ERROR_CANNOT_LOCK; })
	STD_PC_ONLY(while ((eResult = m_HashLock.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK) StdAudioRest::Rest();)
	STD_PC_ONLY(if (IsError(eResult)))
		STD_PC_ONLY(STDAUDIO_DEBUG("Could not lock hash table for remove");)
	STD_PC_ONLY(if (IsError(m_pgPendingRemovals->LockTurn())))
	STD_PC_ONLY({)
		// PC pending-removals lock diagnostic sits at line 488.
		STD_PC_ONLY(STDAUDIO_DEBUG("Could not hard lock pending removals group");)
		STD_PC_ONLY(return SA_ERROR_CANNOT_LOCK;)
	STD_PC_ONLY(})
	m_pgPendingRemovals->Sort();
	unsigned int nContextReadIndex = 0;
	unsigned int nContextWriteIndex = 0;
	unsigned int nPendingRemovalsIndex = 0;
	unsigned int nTotalRemovals = 0;
	int idCurrentPendingRemoval = 0;
	int idContextCurrent = 0;
	int idContextLast = 0;


	unsigned int nContextLength = LengthLockless();
	unsigned int nPendingRemovalsLength = m_pgPendingRemovals->LengthLockless();

	if (nPendingRemovalsLength != 0)
	{
		m_Group.QuickSort();


		while (nContextReadIndex < nContextLength)
		{


			if (nPendingRemovalsIndex < nPendingRemovalsLength)
				idCurrentPendingRemoval = m_pgPendingRemovals->GetLockless(nPendingRemovalsIndex++);
			else
				idCurrentPendingRemoval = 0;

			while (idCurrentPendingRemoval > (idContextCurrent = GetLockless(nContextReadIndex)))
			{
				STD_XBOX_ONLY(if (idContextCurrent < idContextLast))
					STD_XBOX_ONLY(STDAUDIO_DEBUG("Context not in sorted order -- apparently need to call Sort() on context before executing pending removals!");)
				STD_XBOX_ONLY(idContextLast = idContextCurrent;)
				STD_XBOX_ONLY(if (nContextReadIndex != nContextWriteIndex))
					STD_XBOX_ONLY(m_Group[nContextWriteIndex] = m_Group[nContextReadIndex];)
				STD_XBOX_ONLY(++nContextWriteIndex;)
				STD_XBOX_ONLY(++nContextReadIndex;)
				STD_PC_ONLY(if (idContextCurrent < idContextLast))
					STD_PC_ONLY(STDAUDIO_DEBUG("Context not in sorted order -- apparently need to call Sort() on context before executing pending removals!");)
				STD_PC_ONLY(idContextLast = idContextCurrent;)
				STD_PC_ONLY(if (nContextReadIndex != nContextWriteIndex))
					STD_PC_ONLY(m_Group[nContextWriteIndex] = m_Group[nContextReadIndex];)
				STD_PC_ONLY(++nContextWriteIndex; ++nContextReadIndex;)
				STD_XBOX_ONLY(if (nContextReadIndex >= nContextLength))
				STD_XBOX_ONLY({)
					STD_XBOX_ONLY(STDAUDIO_DEBUG("Walked off the edge of the context; apparently couldn't find certain IDs to destroy"); break; })
			STD_XBOX_ONLY(})
			STD_XBOX_ONLY(if (idCurrentPendingRemoval != 0))
			STD_XBOX_ONLY({)
				STD_XBOX_ONLY(if (idCurrentPendingRemoval != idContextCurrent))
				STD_PC_ONLY(if (nContextReadIndex >= nContextLength))
				STD_PC_ONLY({)
					STD_PC_ONLY(STDAUDIO_DEBUG("Walked off the edge of the context; apparently couldn't find certain IDs to destroy"); break; })
					STD_XBOX_ONLY(STDAUDIO_DEBUG(*TString("Could not find item %d in context; ignoring removal request", idCurrentPendingRemoval));)
				STD_XBOX_ONLY(else { ++nTotalRemovals; ++nContextReadIndex; } })
			STD_XBOX_ONLY(else { if (nContextReadIndex != nContextWriteIndex) m_Group[nContextWriteIndex] = m_Group[nContextReadIndex]; ++nContextWriteIndex; ++nContextReadIndex; })
			STD_PC_ONLY(})
			STD_PC_ONLY(if (idCurrentPendingRemoval != 0))
			STD_PC_ONLY({)
				STD_PC_ONLY(if (idCurrentPendingRemoval != idContextCurrent))
					STD_PC_ONLY(STDAUDIO_DEBUG(*TString("Could not find item %d in context; ignoring removal request", idCurrentPendingRemoval));)
				STD_PC_ONLY(else)
				STD_PC_ONLY({)
					STD_PC_ONLY(++nTotalRemovals;)
					STD_PC_ONLY(++nContextReadIndex;)
				STD_PC_ONLY(})
			STD_PC_ONLY(})
			STD_PC_ONLY(else)
			STD_PC_ONLY({)
				STD_PC_ONLY(if (nContextReadIndex != nContextWriteIndex))
					STD_PC_ONLY(m_Group[nContextWriteIndex] = m_Group[nContextReadIndex];)
				STD_PC_ONLY(++nContextWriteIndex;)
				STD_PC_ONLY(++nContextReadIndex;)
			STD_PC_ONLY(})
#ifndef _XBOX
			if (0) {}
#endif
		}
	}
	// Keep X360 (571) and PC (578) removal-count diagnostics aligned.
#ifdef _XBOX
	if (nTotalRemovals != nPendingRemovalsLength) STDAUDIO_DEBUG(*TString("Couldn't delete pending removals from context (wanted %d, got %d)", nPendingRemovalsLength, nTotalRemovals));
	if (nTotalRemovals != 0) { m_Group.Erase(m_Group.End() - nTotalRemovals, m_Group.End()); m_pgPendingRemovals->PurgeLockless(); }
	m_pgPendingRemovals->Unlock();
	m_HashLock.Unlock();
	return SA_ERROR_OK;
#else
	if (nTotalRemovals != nPendingRemovalsLength)
		STDAUDIO_DEBUG(*TString("Couldn't delete pending removals from context (wanted %d, got %d)", nPendingRemovalsLength, nTotalRemovals));
	if (nTotalRemovals != 0) { m_Group.Erase(m_Group.End() - nTotalRemovals, m_Group.End()); m_pgPendingRemovals->PurgeLockless(); }
	m_pgPendingRemovals->Unlock();
	m_HashLock.Unlock();
	return SA_ERROR_OK;
#endif
}



















SA_ERROR StdAudioContext::HandleRemoval(StdAudioItem* pItem) // FUNCTION: SHH 0x10c2ac70 // FUNCTION: SHH360 0x82bb6f70
{
	if (m_pgPendingRemovals)
		return ScheduleIDForRemoval(pItem->m_Id);
	else
		return Remove(pItem);
	return SA_ERROR_OK;
}
bool StdAudioContext::IsDying() // FUNCTION: SHH 0x10c2acb0 // FUNCTION: SHH360 0x82bb3948
{
#ifdef _XBOX
	// The prototype reports true while the heartbeat object exists.
	return m_pHeart != 0;
#else
	return m_pHeart == 0;
#endif
}
StdAudioLock& StdAudioContext::GetPossessionCreationLock() // FUNCTION: SHH 0x10c2acd0 // FUNCTION: SHH360 0x82bb3960
{
	return m_PossessionCreationLock;
}
StdAudioLock& StdAudioContext::GetTimelineCreationLock() // FUNCTION: SHH 0x10c2acf0 // FUNCTION: SHH360 0x82bb3968
{
	return m_TimelineCreationLock;
}
StdAudioLock& StdAudioContext::GetEventQueueCreationLock() // FUNCTION: SHH 0x10c2ad10 // FUNCTION: SHH360 0x82bb3970
{
	return m_EventQueueCreationLock;
}
int StdAudioContext::Find(const StdAudioString& nameToFind) // FUNCTION: SHH 0x10c2ad30 // FUNCTION: SHH360 0x82bb4bd8
{
	if (nameToFind.IsEmpty())
		return SA_ERROR_NOT_AN_ITEM;
	StdAudioString nonConstName(nameToFind);
	unsigned int key = nonConstName.GetHash();
	SA_ERROR status;
	while ((status = m_HashLock.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
#ifdef _XBOX
	if (IsError(status)) STDAUDIO_DEBUG("Could not lock hash table for find");
	if (!m_NameHash.Contains(key)) { m_HashLock.Unlock(); return SA_ERROR_NOT_FOUND; }
	int id = m_NameHash.Find(key)->Get();
	m_HashLock.Unlock();
	return id;
#else
	if (IsError(status))
		STDAUDIO_DEBUG("Could not lock hash table for find");
	if (!m_NameHash.Contains(key)) { m_HashLock.Unlock(); return SA_ERROR_NOT_FOUND; }
	int id = m_NameHash.Find(key)->Get();
	m_HashLock.Unlock();
	return id;
#endif
}






SA_ERROR StdAudioContext::FindAll(const StdAudioString& nameToFind, StdAudioArray<int>& idList) // FUNCTION: SHH 0x10c2aeb0 // FUNCTION: SHH360 0x82bb4d20
{
	if (nameToFind.IsEmpty())
		return SA_ERROR_NOT_AN_ITEM;
	StdAudioString nonConstName(nameToFind);
	unsigned int key = nonConstName.GetHash();
	SA_ERROR status;
	while ((status = m_HashLock.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
#ifdef _XBOX
	if (IsError(status)) {
		STDAUDIO_DEBUG("Could not lock hash table for find"); return SA_ERROR_CANNOT_LOCK; }
	THashNodeMulti<int>* pNode = m_NameHash.Find(key);
	while (pNode) { idList.Add(pNode->Get()); pNode = pNode->GetNextWithKey(key); }
	m_HashLock.Unlock();
	return idList.Length() > 0 ? SA_ERROR_OK : SA_ERROR_NOT_FOUND;
#else
	if (IsError(status)) {
		STDAUDIO_DEBUG("Could not lock hash table for find"); return SA_ERROR_CANNOT_LOCK; }
	THashNodeMulti<int>* pNode = m_NameHash.Find(key);
	while (pNode) { idList.Add(pNode->Get()); pNode = pNode->GetNextWithKey(key); }
	m_HashLock.Unlock();
	return idList.Length() > 0 ? SA_ERROR_OK : SA_ERROR_NOT_FOUND;
#endif
}





















int StdAudioContext::FindUnusedID() // FUNCTION: SHH 0x10c2b030 // FUNCTION: SHH360 0x82bb4ea0
{
#ifdef _XBOX
	while (m_HashLock.Lock(m_Id) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
#else
	StdAudioLockAuto lock(m_IdLock);
#endif
	while (m_ItemHash.Contains(++m_NextAvailableId))
	{
		if (static_cast<unsigned int>(m_NextAvailableId) >= static_cast<unsigned int>(SA_INFORMATION_PATCH_FULL))
			m_NextAvailableId = FIRST_DYNAMIC_ID;
	}
#ifdef _XBOX
	m_HashLock.Unlock();
#endif
	return m_NextAvailableId;
}










unsigned int StdAudioContext::GetPreferredChannels() const // FUNCTION: SHH 0x10c2b0f0 // FUNCTION: SHH360 0x82bb3978
{
	if (m_pDefaultOutput)
		return m_pDefaultOutput->GetPreferredChannels();
	return 2;
}



void StdAudioContext::MapUniqueId(int& id, THashMulti<int>& idHash) // FUNCTION: SHH 0x10c2b130 // FUNCTION: SHH360 0x82bb5f08
{
	SA_ERROR status;
	while ((status = m_HashLock.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();

	if (id)
	{
		THashNodeMulti<int>* pNode = idHash.Find(id);
		if (pNode)
			id = pNode->Get();
		else
		{
			int newId = id;
			if (m_ItemHash.Contains(id))
				newId = FindUnusedID();
			idHash.Insert(id, newId);
			id = newId;
		}
	}
	m_HashLock.Unlock();
}





StdAudioEvent* StdAudioContext::GetFreeEvent() // FUNCTION: SHH 0x10c2b210 // FUNCTION: SHH360 0x82bb4f50
{
	if (!m_pEventPool)
		return reinterpret_cast<StdAudioEvent*>(SA_ERROR_OUT_OF_EVENTS);
	return m_pEventPool->Acquire();
}
SA_ERROR StdAudioContext::ReleaseEvent(StdAudioEvent* pEvent) // FUNCTION: SHH 0x10c2b240 // FUNCTION: SHH360 0x82bb4f70
{
	if (m_pEventPool)
		return m_pEventPool->Release(pEvent);
	return SA_ERROR_OUT_OF_EVENTS;
}
SA_ERROR StdAudioContext::InsertToEventsPending(int id) // FUNCTION: SHH 0x10c2b280 // FUNCTION: SHH360 0x82bb39a0
{
#ifdef _XBOX
	SA_ERROR eResult;
#endif
	{
		StdAudioLockAuto autoLock(m_pgHasEventsPending->m_Lock);
		if (m_pgHasEventsPending->ContainsLockless(id))
			return SA_ERROR_OK;
		m_pgHasEventsPending->InsertLockless(id);
	}
#ifdef _XBOX
	// R36: The prototype returns eResult without assigning the group operation's result.
	return eResult;
#else
	return SA_ERROR_OK;
#endif
}
SA_ERROR StdAudioContext::RemoveFromEventsPending(int id) // FUNCTION: SHH 0x10c2b330 // FUNCTION: SHH360 0x82bb3a28
{
	SA_ERROR eResult;
	{
		StdAudioLockAuto autoLock(m_pgHasEventsPending->m_Lock);
		if (!m_pgHasEventsPending->ContainsLockless(id))
			return SA_ERROR_OK;
		m_pgHasEventsPending->RemoveLockless(id);
	}
#ifdef _XBOX
	// R36: The prototype returns eResult without assigning the group operation's result.
	return eResult;
#else
	return SA_ERROR_OK;
#endif
}
SA_ERROR StdAudioContext::Heartbeat() // FUNCTION: SHH 0x10c2b3e0 // FUNCTION: SHH360 0x82bb4f90
{
	STDAUDIO_PUSH_TIMER("StdAudioEventsProcessing");
	StdAudioClock clock;
	unsigned int curItem;
	unsigned int qLength;
	float fLastTime = static_cast<float>(clock.Get());
	StdAudioProcess* pProcess;
	unsigned int curIndex;
	float fCurrentTime;
	float fActualTime;
	while (!IsError(curItem = m_pgHasEventsPending->GetFirst()))
	{
		fCurrentTime = static_cast<float>(clock.Get());
		pProcess = LockTurn<StdAudioProcess>(curItem);
		RemoveFromEventsPending(curItem);
		if (!IsError(pProcess))
		{
#ifdef _XBOX
			if (pProcess->m_Id != curItem)
#else
			if (pProcess->m_Id != static_cast<int>(curItem))
#endif




















				STDAUDIO_DEBUG("Events-pending queue id mismatch");
			if (pProcess->m_bIsProcess && pProcess->HasEventsPending())
			{
				pProcess->ProcessEvents();
				++m_nEventsProcessed;
			}
			pProcess->Unlock();
		}
		fLastTime = fCurrentTime;
		fCurrentTime = static_cast<float>(clock.Get());
		fActualTime = fCurrentTime - fLastTime;
	}










































	STDAUDIO_POP_TIMER();
	if (!m_pgNowPlaying || IsError(m_pgNowPlaying))
		return SA_ERROR_OK;
	if (IsError(m_pgNowPlaying->m_Id))




		STDAUDIO_DEBUG("WTF?");
	while ((qLength = m_pgNowPlaying->Length()) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	if (IsError(qLength))
		return static_cast<SA_ERROR>(qLength);





	STDAUDIO_PUSH_TIMER("StdAudioHeartbeat");
	for (curIndex = 0; curIndex < qLength; ++curIndex)
	{
		curItem = m_pgNowPlaying->Get(curIndex);
		if (!IsError(curItem))
		{
			fLastTime = static_cast<float>(clock.Get());
			pProcess = LockTurn<StdAudioProcess>(curItem);
			if (!IsError(pProcess) && pProcess->m_bIsProcess && pProcess->IsPlaying())
			{
				pProcess->Heartbeat(1.0);
				++m_nHeartbeatsProcessed;
			}
			if (!IsError(pProcess))
				pProcess->Unlock();
			fCurrentTime = static_cast<float>(clock.Get());
			fActualTime = fCurrentTime - fLastTime;
		}
	}









































	STDAUDIO_POP_TIMER();
	return SA_ERROR_OK;
}




StdAudioProcess* StdAudioContext::ValidateProcess(const int id) // FUNCTION: SHH 0x10c2b7e0 // FUNCTION: SHH360 0x82bb5340
{
	if (IsError(id))
		return reinterpret_cast<StdAudioProcess*>(SA_ERROR_NOT_FOUND);
	StdAudioItem* pItem = LockTurn<StdAudioItem>(id);
	if (IsError(pItem))
		return reinterpret_cast<StdAudioProcess*>(SA_ERROR_NOT_FOUND);
	if (!pItem->m_bIsProcess)
		return reinterpret_cast<StdAudioProcess*>(SA_ERROR_NOT_A_PROCESS);
	return static_cast<StdAudioProcess*>(pItem);
}


SA_ERROR StdAudioContext::Play(const int id) // FUNCTION: SHH 0x10c2b870 // FUNCTION: SHH360 0x82bb53f8
{
	StdAudioProcess* pProcess = ValidateProcess(id);

	if (IsError(pProcess))
	{
		STDAUDIO_DEBUG(*TString("Invalid process ID for play request"));
		return SA_ERROR_NOT_FOUND;
	}

	pProcess->Play();
	pProcess->Unlock();

	return SA_ERROR_OK;
}
SA_ERROR StdAudioContext::Play(const StdAudioString name) // FUNCTION: SHH 0x10c2b950 // FUNCTION: SHH360 0x82bb3ab0
{
	return Play(Find(name));
}
SA_ERROR StdAudioContext::Pause(const int id) // FUNCTION: SHH 0x10c2b9c0 // FUNCTION: SHH360 0x82bb54c0
{
	StdAudioProcess* pProcess = ValidateProcess(id);
	if (IsError(pProcess))
		return SA_ERROR_NOT_FOUND;
	pProcess->Pause();
	pProcess->Unlock();
	return SA_ERROR_OK;
}




SA_ERROR StdAudioContext::Pause(const StdAudioString name) // FUNCTION: SHH 0x10c2ba10 // FUNCTION: SHH360 0x82bb3b00
{
	return Pause(Find(name));
}

SA_ERROR StdAudioContext::Stop(const int id) // FUNCTION: SHH 0x10c2ba80 // FUNCTION: SHH360 0x82bb5538
{
	StdAudioProcess* pProcess = ValidateProcess(id);
	if (IsError(pProcess))
		return SA_ERROR_NOT_FOUND;
	pProcess->Stop();
	pProcess->Unlock();
	return SA_ERROR_OK;
}




SA_ERROR StdAudioContext::Stop(const StdAudioString name) // FUNCTION: SHH 0x10c2bad0 // FUNCTION: SHH360 0x82bb3b50
{
	return Stop(Find(name));
}

SA_ERROR StdAudioContext::Destroy(int idItemToDestroy) // FUNCTION: SHH 0x10c2bb40 // FUNCTION: SHH360 0x82bb3ba0
{
	if (m_pReaper)
		return m_pReaper->Destroy(idItemToDestroy);
	return SA_ERROR_NOT_FOUND;
}


StdAudioSpeaker* StdAudioContext::GetDefaultOutput() // FUNCTION: SHH 0x10c2bb80 // FUNCTION: SHH360 0x82bb3bd0
{
	return m_pDefaultOutput;
}

SA_FILE_ACCESS_METHOD StdAudioContext::GetFileAccessMethod() // FUNCTION: SHH 0x10c2bba0 // FUNCTION: SHH360 0x82bb3bd8
{
	if (IStandard->base.pIF && IStandard->base.pIF->pRes)
		return SA_USING_RESOURCE_MANAGER;
	else
		return SA_USING_STD_FILE;
}













void StdAudioContext::FillPtrArray(StdAudioArray<StdAudioItem*>& itemList) // FUNCTION: SHH 0x10c2bbd0 // FUNCTION: SHH360 0x82bb55b0
{
	unsigned int nItems = LengthLockless();
	itemList.Reserve(nItems);
	for (unsigned int i = 0; i < nItems; ++i)
	{
		StdAudioItem* pItem = LockTurn<StdAudioItem>(GetLockless(i));
		if (!IsError(pItem))
		{
			if (pItem->m_bSerializeInContext)
				itemList.Add(pItem);
			pItem->Unlock();
		}
	}
}


void StdAudioContext::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c2bc80 // FUNCTION: SHH360 0x82bb74f0
{
	Halt();

















	// R36: The retail build retains the pre-serialization bookkeeping as dead stores.
	int nOriginalGroupLength = LengthLockless();
	int nItems = nOriginalGroupLength;
	StdAudioItem::XML_Serialize(f);

	f.XML_Attr("NextAvailableID", reinterpret_cast<unsigned int&>(m_NextAvailableId));

	StdAudioItem* pCurrentItem = 0;
	TArray<StdAudioItem*> arrayOfOne;
	TArray<StdAudioItem*> itemList;

	StdAudioArray<StdAudioItem*> itemArray;
	if (!f.XML_IsReading())
	{
		FillPtrArray(itemArray);
		itemArray.ToTArray(itemList);
	}



	f.XML_ElementInstanceList(StdAudioController(), itemList, 0x100000);

}













SA_ERROR StdAudioContext::SetSerializePossessions(bool bSerializePossessions) // FUNCTION: SHH 0x10c2bdf0 // FUNCTION: SHH360 0x82bb3c40
{
	m_bSerializePossessions = bSerializePossessions;
	return SA_ERROR_OK;
}

bool StdAudioContext::GetSerializePossessions() // FUNCTION: SHH 0x10c2be10 // FUNCTION: SHH360 0x82bb3c50
{
	return m_bSerializePossessions;
}

void StdAudioContext::SetAsDefaultContext() // FUNCTION: SHH 0x10c2be30 // FUNCTION: SHH360 0x82bb3c58
{
	g_pDefaultStdAudioContext = this;
}

StdAudioContext* StdAudioContext::GetDefaultContext() // FUNCTION: SHH 0x10c2be50 // FUNCTION: SHH360 0x82bb3c68
{
	return g_pDefaultStdAudioContext;
}

SA_ERROR StdAudioContext::Load(StdAudioString name) // FUNCTION: SHH 0x10c2be60 // FUNCTION: SHH360 0x82bb3c78
{
	return SA_ERROR_SERIALIZATION_FAILED;
}


























SA_ERROR StdAudioContext::Save(StdAudioString name) // FUNCTION: SHH 0x10c2be90 // FUNCTION: SHH360 0x82bb3ca8
{
	return SA_ERROR_SERIALIZATION_FAILED;
}





















// FUNCTION: SHH 0x10c2cbc0 ?XML_GetInstName@StdAudioGroup@StdAudio@@UBEPBDXZ // FUNCTION: SHH360 0x82bb3d70
// FUNCTION: SHH 0x10c2cbe0 ??_GStdAudioEventPool@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bb4768
// FUNCTION: SHH 0x10c2cc30 ?XML_GetInstName@StdAudioContext@StdAudio@@UBEPBDXZ // FUNCTION: SHH360 0x82bb69d0
// FUNCTION: SHH 0x10c2cc50 ??_EStdAudioContext@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bb7400
// FUNCTION: SHH 0x10c2cc90 ??1StdAudioController@StdAudio@@QAE@XZ // FUNCTION: SHH360 0x82bb3c38
// FUNCTION: SHH 0x10c2ccb0 ??0?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@QAE@XZ // FUNCTION: SHH360 0x82bb3cd8
// FUNCTION: SHH 0x10c2cde0 ??1?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@UAE@XZ // FUNCTION: SHH360 0x82bb3d80
// FUNCTION: SHH 0x10c2cf50 ?Acquire@?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@QAEPAUStdAudioEvent@2@XZ // FUNCTION: SHH360 0x82bb3e68
// FUNCTION: SHH 0x10c2d0f0 ?Release@?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@QAE?AW4SA_ERROR@2@PAUStdAudioEvent@2@@Z // FUNCTION: SHH360 0x82bb3f80
// FUNCTION: SHH 0x10c2d150 ??1?$StdAudioArray@PAUStdAudioItem@StdAudio@@@StdAudio@@QAE@XZ // FUNCTION: SHH360 0x82bb4020
// FUNCTION: SHH 0x10c2d170 ??_G?$StdAudioPool@UStdAudioEvent@StdAudio@@@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bb4028
// FUNCTION: SHH 0x10c2d1b0 ??0?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAE@P6APAXH@ZP6AXPAXH@Z_N@Z // FUNCTION: SHH360 0x82bb4078
// FUNCTION: SHH 0x10c2d2d0 ??1?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAE@XZ // FUNCTION: SHH360 0x82bb6588
// FUNCTION: SHH 0x10c2d320 ?SetDivisor@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAEXI@Z // FUNCTION: SHH360 0x82bb4118
// FUNCTION: SHH 0x10c2d460 ?Find@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QBEPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@I@Z // FUNCTION: SHH360 0x82bb41d0
// FUNCTION: SHH 0x10c2d500 ?Insert@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAEXIPAUStdAudioItem@StdAudio@@@Z // FUNCTION: SHH360 0x82bb5820
// FUNCTION: SHH 0x10c2d5c0 ??0?$THashMulti@H@@QAE@P6APAXH@ZP6AXPAXH@Z_N@Z // FUNCTION: SHH360 0x82bb42a0
// FUNCTION: SHH 0x10c2d6e0 ??1?$THashMulti@H@@QAE@XZ // FUNCTION: SHH360 0x82bb6600
// FUNCTION: SHH 0x10c2d730 ?SetDivisor@?$THashMulti@H@@QAEXI@Z // FUNCTION: SHH360 0x82bb4340
// FUNCTION: SHH 0x10c2d870 ?Find@?$THashMulti@H@@QBEPAU?$THashNodeMulti@H@@I@Z // FUNCTION: SHH360 0x82bb43f8
// FUNCTION: SHH 0x10c2d910 ?Insert@?$THashMulti@H@@QAEXIH@Z // FUNCTION: SHH360 0x82bb58d8
// FUNCTION: SHH 0x10c2d9d0 ?GetNextWithKey@?$THashNodeMulti@H@@QAEPAU1@I@Z // FUNCTION: SHH360 0x82bb4568
// FUNCTION: SHH 0x10c2da20 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyFormatter@@QAEXABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z // FUNCTION: SHH360 0x82bb7450
// FUNCTION: SHH 0x10c2db80 ?GetNewNode@?$THashMulti@PAUStdAudioItem@StdAudio@@@@AAEPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@XZ // FUNCTION: SHH360 0x82bb56b0
// FUNCTION: SHH 0x10c2dc30 ?Find@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QBEPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@IPAUStdAudioItem@StdAudio@@@Z // FUNCTION: SHH360 0x82bb45e0
// FUNCTION: SHH 0x10c2dce0 ?Remove@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAEXPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@@Z // FUNCTION: SHH360 0x82bb5fe8
// FUNCTION: SHH 0x10c2df00 ?GetNewNode@?$THashMulti@H@@AAEPAU?$THashNodeMulti@H@@XZ // FUNCTION: SHH360 0x82bb56e0
// FUNCTION: SHH 0x10c2dfb0 ?Find@?$THashMulti@H@@QBEPAU?$THashNodeMulti@H@@IH@Z // FUNCTION: SHH360 0x82bb4668
// FUNCTION: SHH 0x10c2e060 ?Remove@?$THashMulti@H@@QAEXPAU?$THashNodeMulti@H@@@Z // FUNCTION: SHH360 0x82bb61b0
// FUNCTION: SHH 0x10c2e280 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z // Recover text-reader instance-list element traversal. // FUNCTION: SHH360 0x82bb6f88
// FUNCTION: SHH 0x10c2e370 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z // Recover binary-reader instance-list count and object construction. // FUNCTION: SHH360 0x82bb7038
// FUNCTION: SHH 0x10c2e490 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z // FUNCTION: SHH360 0x82bb6378
// FUNCTION: SHH 0x10c2e690 ??$XML_ElementInstanceList@UStdAudioItem@StdAudio@@UStdAudioController@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUStdAudioController@StdAudio@@AAU?$TArray@PAUStdAudioItem@StdAudio@@@@H@Z // FUNCTION: SHH360 0x82bb5990
// FUNCTION: SHH 0x10c2e7c0 ?FreeNode@?$THashMulti@PAUStdAudioItem@StdAudio@@@@AAEXPAU?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@@Z // FUNCTION: SHH360 0x82bb5b00
// FUNCTION: SHH 0x10c2e860 ?Clear@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAEXXZ // FUNCTION: SHH360 0x82bb5b40
// FUNCTION: SHH 0x10c2e910 ?FreeNode@?$THashMulti@H@@AAEXPAU?$THashNodeMulti@H@@@Z // FUNCTION: SHH360 0x82bb5bf8
// FUNCTION: SHH 0x10c2e9b0 ?Clear@?$THashMulti@H@@QAEXXZ // FUNCTION: SHH360 0x82bb5c38

template struct THashMulti<int>;
template struct THashMulti<StdAudioItem*>;
template THashNodeMulti<int>* THashNodeMulti<int>::GetNextWithKey(unsigned int);

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82bb3c08 ??0StdAudioController@StdAudio@@QAA@XZ
// FUNCTION: SHH360 0x82bb3ff8 ?Get@?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@QAAPAUStdAudioItem@StdAudio@@XZ
// FUNCTION: SHH360 0x82bb4000 ?Get@?$THashNodeMulti@H@@QAAHXZ
// FUNCTION: SHH360 0x82bb4008 ??0?$StdAudioArray@PAUStdAudioItem@StdAudio@@@StdAudio@@QAA@XZ
// FUNCTION: SHH360 0x82bb4270 ?Contains@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QBA_NI@Z
// FUNCTION: SHH360 0x82bb4498 ?Contains@?$THashMulti@H@@QBA_NI@Z
// FUNCTION: SHH360 0x82bb44c8 ??$LockTurn@UStdAudioPossessions@StdAudio@@@StdAudioItem@StdAudio@@QAAPAUStdAudioPossessions@1@H@Z
// FUNCTION: SHH360 0x82bb4598 ??$LockTurn@UStdAudioItem@StdAudio@@@StdAudioItem@StdAudio@@QAAPAU01@H@Z
// FUNCTION: SHH360 0x82bb46f0 ??0?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@AAA@XZ
// FUNCTION: SHH360 0x82bb46f8 ??0?$THashNodeMulti@H@@AAA@XZ
// FUNCTION: SHH360 0x82bb4700 ??1?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@AAA@XZ
// FUNCTION: SHH360 0x82bb4708 ??1?$THashNodeMulti@H@@AAA@XZ
// FUNCTION: SHH360 0x82bb4710 ??0StdAudioEventPool@StdAudio@@QAA@XZ
// FUNCTION: SHH360 0x82bb4758 ??1StdAudioEventPool@StdAudio@@UAA@XZ
// FUNCTION: SHH360 0x82bb5680 ?Contains@?$THashMulti@H@@QBA_NIH@Z
// FUNCTION: SHH360 0x82bb5710 ??_G?$THashNodeMulti@PAUStdAudioItem@StdAudio@@@@AAAPAXI@Z
// FUNCTION: SHH360 0x82bb5750 ??_G?$THashNodeMulti@H@@AAAPAXI@Z
// FUNCTION: SHH360 0x82bb6170 ?Purge@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAAXXZ
// FUNCTION: SHH360 0x82bb6338 ?Purge@?$THashMulti@H@@QAAXXZ
// FUNCTION: SHH360 0x82bb65c8 ?Remove@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QAAXIPAUStdAudioItem@StdAudio@@@Z
// FUNCTION: SHH360 0x82bb6640 ?Remove@?$THashMulti@H@@QAAXIH@Z

// FUNCTION: SHH360 0x83198d30 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83198d70 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83198db0 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83198df0 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83198e30 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0bc8 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0bd8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0be8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0bf8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
