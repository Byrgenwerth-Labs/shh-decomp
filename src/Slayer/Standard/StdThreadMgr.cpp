#include "StdThreadMgr.h"
#include "StdCriticalSection.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "../StdOS/StdThreading.h"
#include "../StdOS/PC/StdThreading_PCXbox.h"

enum { TMGR_MAX_THREADS = 64, ThreadActive = 1, ThreadOwnedByManager = 2 };

// GLOBAL: SHH 0x11de5468
int TThreadManager::s_numActiveThreads;

// GLOBAL: SHH 0x11de546c
int TThreadManager::s_numThreadSlots;

// GLOBAL: SHH 0x11de5470
bool TThreadManager::s_bInitialized;

// GLOBAL: SHH 0x11de5474
TArray<TThreadManagerNotifyCallback> TThreadManager::s_callbacks;

// GLOBAL: SHH 0x11de5498
TThreadInfo TThreadManager::s_threads[64];















void TThreadManager::Init() // FUNCTION: SHH 0x10cbbbc0 // FUNCTION: SHH360 0x827e87d0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));

	Reset();

	AllocateThreadLocalStorage();

	s_numThreadSlots = 1;
	s_numActiveThreads = 1;
	s_threads[0].SetThreadIndex(0);
	s_threads[0].m_pThread = new TThread("Main Thread", Threading_GetCurrentThreadId());
	s_threads[0].m_threadId = Threading_GetCurrentThreadId();
	s_threads[0].m_flags = ThreadActive | ThreadOwnedByManager;
	SetThreadName(Threading_GetCurrentThreadId(), "Main Thread");
	s_bInitialized = true;







}



void TThreadManager::Shutdown() // FUNCTION: SHH 0x10cbbcd0 // FUNCTION: SHH360 0x827e88a8
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));
	if (s_bInitialized)
	{
		int entry = s_numThreadSlots;
		TThreadInfo* pThreadInfo = s_threads;
		while (entry--)
		{
			if (pThreadInfo->m_pThread && (pThreadInfo->m_flags & ThreadOwnedByManager))
			{
				pThreadInfo->m_pThread->Exit();
				delete pThreadInfo->m_pThread;
				pThreadInfo->m_pThread = NULL;
			}
			pThreadInfo++;
		}
		Reset();
		FreeThreadLocalStorage();
	}
	s_bInitialized = false;






}



void TThreadManager::Reset() // FUNCTION: SHH 0x10cbbde0 // Open. The counter updates and array reset agree, but the retail wrapper has a stack frame. // FUNCTION: SHH360 0x827e86a8
{
	s_numActiveThreads = 0;
	s_numThreadSlots = 0;
	s_callbacks.Reset();



}



void TThreadManager::RegisterNotifyCallback(void (*callback)(const TThreadInfo&, eThreadManagerNotifyType)) // FUNCTION: SHH 0x10cbbe10 // FUNCTION: SHH360 0x827e8c00
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));
	ASSERT(callback != NULL);

	int i = s_callbacks.Length();
	while (i--)
	{
		if (s_callbacks[i] == callback)
			return;
	}

	s_callbacks.Add(callback);

}



void TThreadManager::Remove(TThread* pThread) // FUNCTION: SHH 0x10cbbef0 // FUNCTION: SHH360 0x827e8218
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));
	int i;
	for (i = 0; i < s_numThreadSlots; i++)
	{
		TThreadInfo& info = s_threads[i];
		if (info.m_pThread == pThread)
		{
			s_numActiveThreads--;
			int j = s_callbacks.Length();
			while (j--)
				s_callbacks.At(j)(info, ThreadManager_NotifyThreadExit);
			info.m_pThread = 0;
			info.m_threadId = 0;
			info.m_flags &= ~ThreadActive;
			break;
		}
	}
	if (i == s_numThreadSlots - 1)
		s_numThreadSlots--;

















}



int TThreadManager::Add(TThread* pThread) // FUNCTION: SHH 0x10cbc010 // FUNCTION: SHH360 0x827e8960
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));

	if (!s_bInitialized)
		Init();

	unsigned long threadId = Threading_GetCurrentThreadId();


	for (int i = 0; i < s_numThreadSlots; i++)
	{
		if (s_threads[i].m_threadId == threadId)
			return i;
	}



	int newThreadIndex;
	for (newThreadIndex = 0; newThreadIndex < s_numThreadSlots; newThreadIndex++)
	{
		if (!(s_threads[newThreadIndex].m_flags & ThreadActive))
			break;
	}





	ASSERTMSG(newThreadIndex < TMGR_MAX_THREADS, "Out of thread slots! Please increase.");
	TThreadInfo& threadInfo = s_threads[newThreadIndex];
	threadInfo.m_threadId = threadId;
	threadInfo.SetThreadIndex(newThreadIndex);
	if (!pThread)
	{
		threadInfo.m_pThread = new TThread("Unnamed Thread", threadId);
		threadInfo.m_flags = ThreadActive | ThreadOwnedByManager;
	}
	else
	{
		threadInfo.m_pThread = pThread;
		threadInfo.m_flags = ThreadActive;
	}

	if (newThreadIndex == s_numThreadSlots)
		s_numThreadSlots++;

	s_numActiveThreads++;
	return newThreadIndex;










}

int TThreadManager::GetNumActiveThreads() // FUNCTION: SHH 0x10cbc230 // FUNCTION: SHH360 0x827e7ea8
{
	return s_numActiveThreads;
}



const char* TThreadManager::GetThreadNameByIndex(int threadIndex) // FUNCTION: SHH 0x10cbc240 // FUNCTION: SHH360 0x827e7eb8
{
	ASSERTMSG(0 <= threadIndex && threadIndex < s_numThreadSlots, TErrorString("StdOS ThreadManager does not know about any thread with index %d. Perhaps somebody created a thread directly through the OS.", threadIndex));
	if (threadIndex >= 0 && threadIndex < s_numThreadSlots && s_threads[threadIndex].m_pThread)
		return s_threads[threadIndex].m_pThread->GetName();

	return "UNKNOWN THREAD (DELETED?)";





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10cbcda0 ??_G?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@UAEPAXI@Z // FUNCTION: SHH360 0x827e84b0

#include <StdDynArray.hpp>

// FUNCTION: SHH 0x10cbc4f0 ?Reset@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAEXXZ // FUNCTION: SHH360 0x827e83e0
// FUNCTION: SHH 0x10cbc5a0 ?Add@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAEHABQ6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@Z // FUNCTION: SHH360 0x827e8b20
// FUNCTION: SHH 0x10cbc700 ?At@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAEAAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@ZH@Z // FUNCTION: SHH360 0x827e8018
// FUNCTION: SHH 0x10cbc7f0 ?Expand@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@AAEXH@Z // FUNCTION: SHH360 0x827e8728
// FUNCTION: SHH 0x10cbc890 ?MoveToNewBuffer@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@AAEXXZ // FUNCTION: SHH360 0x827e8500
// FUNCTION: SHH 0x10cbc940 ?SetAllocLength@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAEXH@Z // FUNCTION: SHH360 0x827e8590
// FUNCTION: SHH 0x10cbcaf0 ?Allocate@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@CAPAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@ZH@Z // FUNCTION: SHH360 0x827e80a0
// FUNCTION: SHH 0x10cbcb40 ?Erase@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAEXPAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z2@Z // FUNCTION: SHH360 0x827e8150
// FUNCTION: SHH 0x10cbcc20 ??0?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAE@XZ // FUNCTION: SHH360 0x827e7f68
// FUNCTION: SHH 0x10cbcca0 ?OnHeapSwitch@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@UAEXXZ // FUNCTION: SHH360 0x827e7fc0
// FUNCTION: SHH 0x10cbcce0 ?OnHeapReset@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@UAEXXZ // FUNCTION: SHH360 0x827e8448
// FUNCTION: SHH 0x10cbcde0 ??1?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@UAE@XZ // FUNCTION: SHH360 0x827e8368

template TThreadManagerNotifyCallback& TArray<TThreadManagerNotifyCallback>::At(int);
template void TArray<TThreadManagerNotifyCallback>::Erase(TThreadManagerNotifyCallback*, TThreadManagerNotifyCallback*);
// FUNCTION: SHH360 0x827e7e90 ??0TThreadInfo@@QAA@XZ
// FUNCTION: SHH360 0x827e7fe0 ?Length@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QBAHXZ
// FUNCTION: SHH360 0x827e7fe8 ?IsPtrType@?$type_utils@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@SA_NXZ
// FUNCTION: SHH360 0x827e7ff0 ?IsInGlobalHeap@?$type_utils@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@SA_NP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@Z
// FUNCTION: SHH360 0x827e7ff8 ?Begin@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAAPAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@ZXZ
// FUNCTION: SHH360 0x827e8000 ?End@?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAAPAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@ZXZ
// FUNCTION: SHH360 0x827e80c8 ??$DestroyOpt@PAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@detail@opt@@YAXPAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z2U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x827e80d0 ??$UninitializedCopyOpt@PAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@ZPAP6AX01@Z@detail@opt@@YAXPAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z22U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x827e80f8 ??$MoveOpt@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@detail@opt@@YAXPAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z22U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x827e8118 ??A?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@QAAAAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@ZH@Z
// FUNCTION: SHH360 0x827e8120 ??$Destroy@PAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@opt@@YAXPAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z2@Z
// FUNCTION: SHH360 0x827e8128 ??$UninitializedCopy@PAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@ZPAP6AX01@Z@opt@@YAXPAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z22@Z
// FUNCTION: SHH360 0x827e81f8 ??$Move@PAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@ZPAP6AX01@Z@opt@@YAXPAP6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z22@Z

// FUNCTION: SHH360 0x83193b90 static ??__E?s_threads@TThreadManager@@0PAUTThreadInfo@@A@@YAXXZ
// FUNCTION: SHH360 0x83193bc8 static ??__E?s_callbacks@TThreadManager@@0U?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@A@@YAXXZ
// FUNCTION: SHH360 0x832df7e0 static ??__F?s_callbacks@TThreadManager@@0U?$TArray@P6AXABUTThreadInfo@@W4eThreadManagerNotifyType@@@Z@@A@@YAXXZ
