#ifndef HAVOKTIMERS_H
#define HAVOKTIMERS_H

#include "StdTimer.h"

// The macro names are inferred from the profiling calls in physics and animation.
#ifdef _XBOX
#define HAVOK_PUSH_TIMER(name) TTimerManager::XboxPushTimer(__FILE__, __LINE__, name)
#define HAVOK_POP_TIMER() TTimerManager::XboxPopTimer(__FILE__, __LINE__)
#else
#define HAVOK_PUSH_TIMER(name) TTimerManager::PushTimer(__FILE__, __LINE__, name)
#define HAVOK_POP_TIMER() TTimerManager::PopTimer(__FILE__, __LINE__)
#endif

#endif
