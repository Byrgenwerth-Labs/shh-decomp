#ifndef GCORETIMERS_H
#define GCORETIMERS_H

#include "StdTimer.h"

// Reconstructed profiling macros. The timer records the caller's file and line.
#ifdef _XBOX
#define GCORE_PUSH_TIMER(name) TTimerManager::XboxPushTimer(__FILE__, __LINE__, name)
#define GCORE_POP_TIMER() TTimerManager::XboxPopTimer(__FILE__, __LINE__)
#else
#define GCORE_PUSH_TIMER(name) TTimerManager::PushTimer(__FILE__, __LINE__, name)
#define GCORE_POP_TIMER() TTimerManager::PopTimer(__FILE__, __LINE__)
#endif

#endif
