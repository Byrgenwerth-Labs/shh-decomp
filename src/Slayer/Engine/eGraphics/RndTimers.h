#ifndef RNDTIMERS_H
#define RNDTIMERS_H

#include "../../Standard/StdTimer.h"

// Renderer profiling macros, names inferred from the paired timer calls.
#ifdef _XBOX
#define RND_PUSH_TIMER(name) TTimerManager::XboxPushTimer(__FILE__, __LINE__, name)
#define RND_POP_TIMER() TTimerManager::XboxPopTimer(__FILE__, __LINE__)
#else
#define RND_PUSH_TIMER(name) TTimerManager::PushTimer(__FILE__, __LINE__, name)
#define RND_POP_TIMER() TTimerManager::PopTimer(__FILE__, __LINE__)
#endif

#endif
