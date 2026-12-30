#ifdef _XBOX
#include <xtl.h>
#else
#include <windows.h>
#endif
#include "../StdThreading.h"
#include "../../Standard/StdAssert.h"
#include "../../Standard/StdThreadMgr.h"
#include "../../Standard/StdSimple.h"

struct tagTHREADNAME_INFO
{
	DWORD dwType;
	const char* szName;
	DWORD dwThreadID;
	DWORD dwFlags;
};

#ifdef _XBOX
// GLOBAL: SHH360 0x8377c404
__declspec(thread) TThreadInfo* s_pThreadInfo;
#else
// GLOBAL: SHH 0x11b7bd50
unsigned long s_threadInfoKey;
#endif









TThread::TThread() // FUNCTION: SHH 0x10c16740 // FUNCTION: SHH360 0x82c559c0
	: m_thread(0), m_threadId(0), m_proc(0), m_pData(0), m_pName(0), m_bThreadHasExited(false)
{

}



TThread::TThread(const char* pName, unsigned long threadId) // FUNCTION: SHH 0x10c16790 // FUNCTION: SHH360 0x82c559e0
	: m_thread(0), m_threadId(threadId), m_proc(0), m_pData(0), m_pName(pName), m_bThreadHasExited(false)
{

}



TThread::~TThread() // FUNCTION: SHH 0x10c167e0 // FUNCTION: SHH360 0x82c55a00
{
	if (!m_bThreadHasExited)
	{
#ifdef _XBOX
		if (m_pName)
			IStandard->base.pLog(TErrorString("Destroyed Thread: %s", m_pName).GetBuffer());
		TThreadManager::Remove(this);
#else
		TThreadManager::Remove(this);
		if (m_thread)
			TerminateThread(m_thread, 0);
		else
			CloseHandle(m_thread); // The retail destructor closes the null handle in this branch.
#endif
	}








}











TThread::TThread(unsigned long (*pThreadProc)(void*), void* pData, const char* pName, TThread::ThreadPriority priority, unsigned long createFlags, unsigned int stackSize, unsigned long* pThreadIdentifierVar) // FUNCTION: SHH 0x10c16830 // FUNCTION: SHH360 0x82c56538
	: m_thread(0), m_threadId(0), m_proc(0), m_pData(0), m_pName(0), m_bThreadHasExited(false)
{
	Create(pThreadProc, pData, pName, priority, createFlags, stackSize, pThreadIdentifierVar);
}


void TThread::Create(unsigned long (*pThreadProc)(void*), void* pData, const char* pName, TThread::ThreadPriority priority, unsigned long createFlags, unsigned int stackSize, unsigned long* pThreadIdentifierVar) // FUNCTION: SHH 0x10c168a0 // FUNCTION: SHH360 0x82c562c0
{
	ASSERT(pThreadProc != NULL);
	m_proc = pThreadProc;
	m_pData = pData;
	m_pName = pName;






	m_thread = CreateThread(NULL, stackSize, reinterpret_cast<LPTHREAD_START_ROUTINE>(ThreadLauncher), this,
		(createFlags & CREATE_THREAD_SUSPENDED) ? CREATE_SUSPENDED : 0, &m_threadId);
	if (!m_thread)
	{





#ifdef _XBOX
		DWORD error = GetLastError();



		IStandard->base.pLog("--- Logging active threads---");
		unsigned int numThreads = TThreadManager::GetNumActiveThreads();
		for (unsigned int i = 0; i < numThreads; ++i)
		{
			const char* name = TThreadManager::GetThreadNameByIndex(i);
			IStandard->base.pLog(name);
		}
		IStandard->base.pLog("-----------------------------");



		if (error == ERROR_NO_SYSTEM_RESOURCES)
		{

			ASSERTMSG(0, "Unable to create thread. We probably have not left enough memory for the X360 OS to allocate a stack for this thread.");
		}
		else
#endif
		{
			ASSERTMSG(0, "Unable to create thread.");
		}
	}
	else
	{

#ifdef _XBOX
		if (m_pName)
			IStandard->base.pLog(TErrorString("Created Thread: %s", m_pName).GetBuffer());
#endif


		if (pThreadIdentifierVar)
		{
			*pThreadIdentifierVar = m_threadId;
		}

		if (priority != PRIORITY_NORMAL)
		{
			ChangePriority(priority);
		}
	}
}



int TThread::Resume() // FUNCTION: SHH 0x10c169e0 // FUNCTION: SHH360 0x82c55a78
{
	if (m_thread)
		return ResumeThread(m_thread);

	return -1;
}



int TThread::Suspend() // FUNCTION: SHH 0x10c16a10 // FUNCTION: SHH360 0x82c55a90
{
	if (m_thread)
		return SuspendThread(m_thread);

	return -1;
}



void TThread::Exit() // FUNCTION: SHH 0x10c16a40 // FUNCTION: SHH360 0x82c55aa8
{
	if (m_thread)
	{
		unsigned long exitCode;

		if (GetExitCodeThread(m_thread, &exitCode))
			ExitThread(exitCode);
	}


}



void TThread::ChangePriority(TThread::ThreadPriority priority) // FUNCTION: SHH 0x10c16a80 // FUNCTION: SHH360 0x82c55ae8
{
	if (m_thread)
	{
		int platformPriority;
		switch (priority)
		{
		case PRIORITY_HIGHEST:
			platformPriority = THREAD_PRIORITY_TIME_CRITICAL;
			break;
		case PRIORITY_VERY_HIGH:
			platformPriority = THREAD_PRIORITY_HIGHEST;
			break;
		case PRIORITY_HIGH:
			platformPriority = THREAD_PRIORITY_ABOVE_NORMAL;
			break;
		case PRIORITY_NORMAL:
			platformPriority = THREAD_PRIORITY_NORMAL;
			break;
		case PRIORITY_LOW:
			platformPriority = THREAD_PRIORITY_BELOW_NORMAL;
			break;
		case PRIORITY_VERY_LOW:
			platformPriority = THREAD_PRIORITY_LOWEST;
			break;
		case PRIORITY_LOWEST:
			platformPriority = THREAD_PRIORITY_IDLE;
			break;
		}

		SetThreadPriority(m_thread, platformPriority);
	}
}



int TThread::AssignThreadToCPU(CPUAssignment indexCPU) // FUNCTION: SHH 0x10c16b20 // FUNCTION: SHH360 0x82c55c00
{
#ifdef _XBOX
	int previousCPU = XSetThreadProcessor(m_thread, indexCPU);

	if (previousCPU == -1)
	{
		GetLastError();
		return -1;
	}
	return previousCPU;



#else
	return 0;
#endif
}


bool TThread::WaitForThread(unsigned int milliseconds) // FUNCTION: SHH 0x10c16b30 // FUNCTION: SHH360 0x82c55c38
{
	return WaitForSingleObject(m_thread, milliseconds == static_cast<unsigned int>(-1) ? INFINITE : milliseconds) != WAIT_TIMEOUT;
}



#ifndef _XBOX
bool TThread::PostMessageToThread(unsigned int message, unsigned int wParam, unsigned long lParam) // FUNCTION: SHH 0x10c16b70
{
	ASSERTMSG(m_threadId != 0, "Someone is trying to call TThread::PostThreadMessage() for a thread that has not yet been created.");
	BOOL posted = FALSE;
	if (m_thread)
		posted = PostThreadMessage(m_threadId, message, wParam, lParam);
	return posted != FALSE;
}
#endif











const char* TThread::GetName() // FUNCTION: SHH 0x10c16c50 // FUNCTION: SHH360 0x82c55c78
{
	return m_pName;
}



unsigned long ThreadLauncher(void* pData) // FUNCTION: SHH 0x10c16c70 // FUNCTION: SHH360 0x82c56070
{
	TThread* pThread = static_cast<TThread*>(pData);


	if (pThread->m_pName)
		TThreadManager::SetThreadName(pThread->m_threadId, pThread->m_pName);
	else
		TThreadManager::SetThreadName(pThread->m_threadId, "TThread");





	TThreadManager::Add(pThread);
	unsigned long result = pThread->m_proc(pThread->m_pData);
	pThread->m_bThreadHasExited = true;

	TThreadManager::Remove(pThread);

	ExitThread(result);





}





TSynchronizationEvent::TSynchronizationEvent(bool initialState, bool keepAlive) // FUNCTION: SHH 0x10c16d00 // FUNCTION: SHH360 0x82c55c80
	: m_event(0)
{
	m_event = CreateEvent(NULL, keepAlive, initialState, NULL);
}


TSynchronizationEvent::~TSynchronizationEvent() // FUNCTION: SHH 0x10c16d40 // FUNCTION: SHH360 0x82c55cd8
{
	if (m_event)
		CloseHandle(m_event);
}





void TSynchronizationEvent::Reset() // FUNCTION: SHH 0x10c16d60 // FUNCTION: SHH360 0x82c55cf0
{
	ResetEvent(m_event);
}



void TSynchronizationEvent::Set() // FUNCTION: SHH 0x10c16d80 // FUNCTION: SHH360 0x82c55cf8
{
	SetEvent(m_event);
}



bool TSynchronizationEvent::IsWaiting(unsigned int milliseconds) // FUNCTION: SHH 0x10c16da0 // FUNCTION: SHH360 0x82c55d00
{
	return WaitForSingleObject(m_event, milliseconds) == WAIT_TIMEOUT;
}



void TSynchronizationEvent::WaitDone() // FUNCTION: SHH 0x10c16dd0 // FUNCTION: SHH360 0x82c55d30
{
	WaitForSingleObject(m_event, INFINITE);
}


unsigned int TSynchronizationEvent::WaitDone(unsigned int milliseconds) // FUNCTION: SHH 0x10c16df0
{
	return WaitForSingleObject(m_event, milliseconds);
}








void TWaitForMultipleObjects::AddWaitObject(const TSynchronizationEvent& event) // FUNCTION: SHH 0x10c16e10 // FUNCTION: SHH360 0x82c55d40
{
	ASSERT(m_numObjs < MAX_EVENT_HANDLES-1);
	m_eventHandles[m_numObjs] = event.m_event;
	++m_numObjs;
}

int TWaitForMultipleObjects::Wait() // FUNCTION: SHH 0x10c16e70 // FUNCTION: SHH360 0x82c55db8
{
	DWORD result = WaitForMultipleObjects(m_numObjs, m_eventHandles, FALSE, INFINITE);
	int index = result - WAIT_OBJECT_0;

	if (index >= 0 && index < m_numObjs)

		return index;


	return -1;
}








TMutex::TMutex() // FUNCTION: SHH 0x10c16ec0 // FUNCTION: SHH360 0x82c55e10
	: m_mutex(0), m_referenceCount(0), m_lastThreadIndex(0), m_lastLineLocked(0), m_lastLineUnlocked(0)
{
	m_mutex = CreateMutex(NULL, FALSE, NULL);
	ASSERTMSG(m_mutex, "Mutex creation failed");
}



TMutex::~TMutex() // FUNCTION: SHH 0x10c16fa0 // FUNCTION: SHH360 0x82c55ec8
{

	ASSERTMSG(m_referenceCount == 0, "Deleted mutex is still referenced!");

	if (m_mutex)
		CloseHandle(m_mutex);
}





void TMutex::Lock(const char* pFile, int line) // FUNCTION: SHH 0x10c17050 // FUNCTION: SHH360 0x82c564d8
{
	Lock();

	m_pStrLastFileLocked = pFile;
	m_lastLineLocked = line;
}



void TMutex::Unlock(const char* pFile, int line) // FUNCTION: SHH 0x10c17080 // FUNCTION: SHH360 0x82c56508
{
	Unlock();

	m_pStrLastFileUnlocked = pFile;
	m_lastLineUnlocked = line;
}




void TMutex::Lock() // FUNCTION: SHH 0x10c170b0 // FUNCTION: SHH360 0x82c560d8
{
	if (m_mutex)
	{
		WaitForSingleObject(m_mutex, INFINITE);

		m_lastThreadIndex = Threading_GetCurrentThreadIndex();
		++m_referenceCount;
	}
	else
	{

		ASSERTMSG(FALSE, "NULL Mutex!!");
	}
}



void TMutex::Unlock() // FUNCTION: SHH 0x10c17180 // FUNCTION: SHH360 0x82c561b0
{
	if (m_mutex)
	{

		ASSERTMSG(m_referenceCount > 0, "Trying to release a mutex that was not acquired!");
		ASSERT(Threading_GetCurrentThreadIndex() == m_lastThreadIndex);
		--m_referenceCount;
		ReleaseMutex(m_mutex);
	}
	else
	{

		ASSERTMSG(FALSE, "NULL Mutex!!");
	}
}



void Threading_Sleep(float ms, bool alertable) // FUNCTION: SHH 0x10c172f0 // FUNCTION: SHH360 0x82c55f60
{
	SleepEx(static_cast<DWORD>(ms), alertable);
}



unsigned long Threading_GetCurrentThreadId() // FUNCTION: SHH 0x10c17330 // FUNCTION: SHH360 0x82c55f98
{
	return GetCurrentThreadId();
}










void TThreadManager::SetThreadName(unsigned int dwThreadID, const char* szThreadName) // FUNCTION: SHH 0x10c17340 // STUB: SHH360 0x82c55fa8
{

	tagTHREADNAME_INFO info;
	info.dwType = 0x1000; // Visual C++ debugger thread-name record.
	info.szName = szThreadName;
	info.dwThreadID = dwThreadID;
	info.dwFlags = 0;


	__try
	{
		RaiseException(0x406D1388, 0, sizeof(info) / sizeof(ULONG_PTR), reinterpret_cast<ULONG_PTR*>(&info));
	}
	__except (EXCEPTION_CONTINUE_EXECUTION)
	{
	}
}



void TThreadManager::AllocateThreadLocalStorage() // FUNCTION: SHH 0x10c173d0 // FUNCTION: SHH360 0x82c56020
{
#ifndef _XBOX
	s_threadInfoKey = TlsAlloc();
	if (s_threadInfoKey == TLS_OUT_OF_INDEXES)
		Abort("Couldn't allocate thread local storage, so no multi-threading.");
#endif



}



void TThreadManager::FreeThreadLocalStorage() // FUNCTION: SHH 0x10c17460 // FUNCTION: SHH360 0x82c56028
{

#ifndef _XBOX
	TlsFree(s_threadInfoKey);
#endif
}


void TThreadInfo::SetThreadIndex(int index) // FUNCTION: SHH 0x10c17480 // FUNCTION: SHH360 0x82c56030
{



	m_threadIndex = index;
#ifdef _XBOX
	s_pThreadInfo = this;
#else
	TlsSetValue(s_threadInfoKey, this);
#endif
}


int Threading_GetCurrentThreadIndex() // FUNCTION: SHH 0x10c174b0 // FUNCTION: SHH360 0x82c56048
{



#ifdef _XBOX
	TThreadInfo* pThreadInfo = s_pThreadInfo;
#else
	TThreadInfo* pThreadInfo = static_cast<TThreadInfo*>(TlsGetValue(s_threadInfoKey));
#endif
	if (!pThreadInfo)
	{
		int index = TThreadManager::Add(0);
		return index;
	}
	return pThreadInfo->m_threadIndex;


}
