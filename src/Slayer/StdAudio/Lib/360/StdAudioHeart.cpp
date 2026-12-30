#define _WIN32_WINNT 0x0400
#include "StdAudioHeart.h"
#include "../Common/StdAudioSpeaker.h"
#include "../Common/StdAudioDebug.h"
#include "../../../StdOS/StdThreading.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../StdAudioFilter.h"
namespace
{
const DWORD MS_VC_EXCEPTION = 0x406D1388;
struct THREADNAME_INFO
{
	DWORD dwType;
	LPCSTR szName;
	DWORD dwThreadID;
	DWORD dwFlags;
};
}

const char* StdAudio::SA_HEARTBEAT_TIMER_NAME = "StdAudioHeartTimer"; // GLOBAL: SHH 0x118f36d0
StdAudio::StdAudioSafeBool StdAudio::StdAudioHeart::m_bForceThreadContinuation; // GLOBAL: SHH 0x11b7c538
#include "../../StdAudioContext.h"
#include "../Common/StdAudioReaper.h"
#include "../PC-Win32/StdAudioClockPCWin32.h"
#include "../../../Standard/StdCriticalSection.h"
#include "../../../Standard/StdTimer.h"












void StdAudio::SetThreadName(unsigned long dwThreadID, const char* szThreadName) // FUNCTION: SHH 0x10c406b0 // STUB: SHH360 0x82bc3e20
{


	THREADNAME_INFO info;
	info.dwType = 0x1000;
	info.szName = szThreadName;
	info.dwThreadID = dwThreadID;
	info.dwFlags = 0;
	__try
	{
		RaiseException(MS_VC_EXCEPTION, 0, sizeof(info) / sizeof(DWORD), reinterpret_cast<const ULONG_PTR*>(&info));
	}
	__except (EXCEPTION_CONTINUE_EXECUTION)
	{
	}
}

StdAudio::StdAudioHeart::StdAudioHeart() // FUNCTION: SHH 0x10c40740 // FUNCTION: SHH360 0x82bc3ee0
{
	m_bIsDying.Set(false);
	m_bIsDead.Set(false);
	m_bForceThreadContinuation.Set(false);
	m_bIsProcess = false;
	m_bSerializeInContext = false;
	m_Thread = 0;
	m_Timer = 0;
	m_pDefaultOutput = 0;
}

StdAudio::StdAudioHeart::~StdAudioHeart() // FUNCTION: SHH 0x10c40830 // FUNCTION: SHH360 0x82bc45f8
{
	Stop();
	m_bIsDying.Set(true);
}

unsigned long StdAudio::StdAudioHeartbeat(void* pData) // FUNCTION: SHH 0x10c408c0 // FUNCTION: SHH360 0x82bc3f78
{
	StdAudioHeart* pHeart = reinterpret_cast<StdAudioHeart*>(pData);
	unsigned int nPumpsSoFar = 0;
	Threading_GetCurrentThreadIndex();

	HANDLE m_Timer = OpenWaitableTimerA(TIMER_ALL_ACCESS, FALSE, SA_HEARTBEAT_TIMER_NAME);
	StdAudioClock clock;
	float fLastTime;
	float fCurrentTime;
	float fActualTime;
	float fReapTime;

	while (!pHeart->m_bIsDying.Get())
	{
		TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_HEAPSWITCH_AUDIO));
		fLastTime = static_cast<float>(clock.Get());
		TTimerManager::Update(-1);






















		STD_XBOX_ONLY(TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_AUDIO);)
		STD_XBOX_ONLY(STDAUDIO_PUSH_TIMER("StdAudioMasterHeartbeat");)
		STD_PC_ONLY(TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_AUDIO);)
		STD_PC_ONLY(STDAUDIO_PUSH_TIMER("StdAudioMasterHeartbeat");)
		if (pHeart->m_pContext)
			pHeart->m_pContext->ResetCounters();

		if (pHeart->m_pContext)
			pHeart->m_pContext->Heartbeat();
		nPumpsSoFar = 0;
		while (pHeart->m_pContext
			&& !pHeart->m_bIsDying.Get()
			&& !StdAudioHeart::m_bForceThreadContinuation.Get()
			&& nPumpsSoFar++ < STD_XBOX_ONLY(200) STD_PC_ONLY(100)
			&& pHeart->m_pDefaultOutput->GetHunger() < 111)
		{
			if (pHeart->m_pContext)
			{
				pHeart->m_pContext->Heartbeat();
			}
		}
		STD_XBOX_ONLY(STDAUDIO_POP_TIMER();)
		STD_XBOX_ONLY(STDAUDIO_PUSH_TIMER("StdAudioReaper");)
		STD_PC_ONLY(STDAUDIO_POP_TIMER();)
		STD_PC_ONLY(STDAUDIO_PUSH_TIMER("StdAudioReaper");)
		fReapTime = static_cast<float>(clock.Get());

		if (!pHeart->m_bIsDying.Get() && pHeart->m_pContext && pHeart->m_pContext->m_pReaper)
		{
			pHeart->m_pContext->m_pReaper->Reap();
		}


		STD_XBOX_ONLY(STDAUDIO_POP_TIMER();)
		STD_XBOX_ONLY(TTimerManager::PopGroup(TIMERCAT_AUDIO);)
		STD_PC_ONLY(STDAUDIO_POP_TIMER();)
		STD_PC_ONLY(TTimerManager::PopGroup(TIMERCAT_AUDIO);)
		fCurrentTime = static_cast<float>(clock.Get());
		fActualTime = fCurrentTime - fLastTime;

		fLastTime = static_cast<float>(clock.Get());
		Sleep(1);
		fCurrentTime = static_cast<float>(clock.Get());
		fActualTime = fCurrentTime - fLastTime;


















		STD_XBOX_ONLY(if (fActualTime > 500000.0) STDAUDIO_DEBUG(*TString("Overslept!  Actual wait = %f us", fActualTime));)
		STD_PC_ONLY(if (fActualTime > 500000.0))
			STD_PC_ONLY(STDAUDIO_DEBUG(*TString("Overslept!  Actual wait = %f us", fActualTime));)
	}

	pHeart->m_bIsDead.Set(true);
	return 0;
}








StdAudio::SA_ERROR StdAudio::StdAudioHeart::Start() // FUNCTION: SHH 0x10c40c20 // FUNCTION: SHH360 0x82bc42c8
{
	m_pDefaultOutput = LockTurn<StdAudioSpeaker>(SA_DEFAULT_OUTPUT_ID);
	STD_XBOX_ONLY(if (IsError(m_pDefaultOutput)) STDAUDIO_DEBUG("Could not lock default output; heartbeat will not occur; no sounds will be heard"); else m_pDefaultOutput->Unlock();)
	STD_PC_ONLY(if (IsError(m_pDefaultOutput)))
		STD_PC_ONLY(STDAUDIO_DEBUG("Could not lock default output; heartbeat will not occur; no sounds will be heard");)
	STD_PC_ONLY(else m_pDefaultOutput->Unlock();)
	unsigned long dResult;
	unsigned long dThreadId;
	m_Thread = new TThread(StdAudioHeartbeat, this, "StdAudio Engine", TThread::PRIORITY_HIGH,
		TThread::CREATE_THREAD_SUSPENDED, 0, &dThreadId);
	if (!m_Thread)
		return static_cast<SA_ERROR>(GetLastError());
#ifdef _XBOX
	dResult = m_Thread->AssignThreadToCPU(CPU_StdAudioThread);
#else
	dResult = m_Thread->AssignThreadToCPU(CPU_Main);
#endif
	if (dResult < 0)
		return static_cast<SA_ERROR>(GetLastError());
#ifdef _XBOX
	m_Timer = CreateWaitableTimerA(NULL, FALSE, SA_HEARTBEAT_TIMER_NAME);
#else
	SECURITY_ATTRIBUTES security = {0};
	security.nLength = sizeof(security);
	security.bInheritHandle = TRUE;
	m_Timer = CreateWaitableTimerA(&security, FALSE, SA_HEARTBEAT_TIMER_NAME);
#endif
	if (!m_Timer)
		return static_cast<SA_ERROR>(GetLastError());

	LARGE_INTEGER liStart;
	liStart.QuadPart = 0;
	BOOL bResult = SetWaitableTimer(m_Timer, &liStart, 1, 0, 0, TRUE);
	if (!bResult)
		return static_cast<SA_ERROR>(GetLastError());

	dResult = m_Thread->Resume();
	if (dResult < 0)
		return static_cast<SA_ERROR>(GetLastError());



















	STD_XBOX_ONLY(STDAUDIO_DEBUG("Heartbeat started");)
	STD_XBOX_ONLY(return SA_ERROR_OK;)
	STD_PC_ONLY(STDAUDIO_DEBUG("Heartbeat started");)
	STD_PC_ONLY(return SA_ERROR_OK;)
}










StdAudio::SA_ERROR StdAudio::StdAudioHeart::Stop() // FUNCTION: SHH 0x10c40e50 // FUNCTION: SHH360 0x82bc4468
{
	Lock();
	m_bIsDying.Set(true);
	Unlock();
	unsigned int nDeathWatch = 0;
	enum { maxTries = 1024 };
	while (!m_bIsDead.Get() && nDeathWatch++ < maxTries)
		Sleep(1);
	if (nDeathWatch >= maxTries)
	{
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Death knell timeout; heartbeat thread was externally terminated");)
		STD_XBOX_ONLY(return SA_ERROR_OK;)
		STD_PC_ONLY(STDAUDIO_DEBUG("Death knell timeout; heartbeat thread was externally terminated");)
		STD_PC_ONLY(return SA_ERROR_OK;)
	}
	if (m_Thread)
	{
		delete m_Thread;
		m_Thread = 0;
	}

	if (m_Timer)
	{
		CloseHandle(m_Timer);
		m_Timer = 0;
	}
	STD_XBOX_ONLY(if (!m_bIsDying.Get()) STDAUDIO_DEBUG("Heartbeat terminated");)
	STD_PC_ONLY(if (!m_bIsDying.Get()))
		STD_PC_ONLY(STDAUDIO_DEBUG("Heartbeat terminated");)
	return SA_ERROR_OK;
}









StdAudio::SA_ERROR StdAudio::StdAudioHeart::FreezeHeartbeat() // FUNCTION: SHH 0x10c40fd0 // FUNCTION: SHH360 0x82bc4588
{
	m_bForceThreadContinuation.Set(true);
	return SA_ERROR_OK;
}

StdAudio::SA_ERROR StdAudio::StdAudioHeart::ThawHeartbeat() // FUNCTION: SHH 0x10c40ff0 // FUNCTION: SHH360 0x82bc45c0
{
	m_bForceThreadContinuation.Set(false);
	return SA_ERROR_OK;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c41270 ??_GStdAudioHeart@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bc4668

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82bc3e08 ?ResetCounters@StdAudioContext@StdAudio@@QAAXXZ
// FUNCTION: SHH360 0x82bc3e98 ??$LockTurn@UStdAudioSpeaker@StdAudio@@@StdAudioItem@StdAudio@@QAAPAUStdAudioSpeaker@1@H@Z

// FUNCTION: SHH360 0x8319a830 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319a870 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319a8b0 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319a8f0 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319a930 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319a9e0 static ??__E?m_bForceThreadContinuation@StdAudioHeart@StdAudio@@2UStdAudioSafeBool@2@A@@YAXXZ
// FUNCTION: SHH360 0x832e0fc8 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0fd8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0fe8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0ff8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1008 static ??__F?m_bForceThreadContinuation@StdAudioHeart@StdAudio@@2UStdAudioSafeBool@2@A@@YAXXZ
