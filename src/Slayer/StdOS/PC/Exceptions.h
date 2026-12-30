#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#ifdef _XBOX
#include <xtl.h>
#else
#include <windows.h>
#endif
#include "../TExceptionHandlerBase.h"

struct TExceptionHandler : public TExceptionHandlerBase
{
	static unsigned char* GetExceptionHandler();
	static bool IsDebuggerPresent();
};

struct TSlayerDefaultExceptionHandler
{
	static void InitDefaultExceptionHandler();
	static void DeinitDefaultExceptionHandler();
};

#ifdef _XBOX
struct TExceptionHandledEnabled
{
	TExceptionHandledEnabled(bool bEnabled) // FUNCTION: SHH360 0x82c51d88
	{
		m_bEnabled = TExceptionHandlerBase::IsExceptionHandlingEnabled();
		TExceptionHandlerBase::EnableExceptionHandling(bEnabled);
	}

	~TExceptionHandledEnabled() // FUNCTION: SHH360 0x82c51dd8
	{
		TExceptionHandlerBase::EnableExceptionHandling(m_bEnabled);
	}

protected:
	bool m_bEnabled;
};
#endif

void LoadAllMapFiles();
void ReportCallStack();
long WINAPI SlayerExceptionHandler(EXCEPTION_POINTERS* ExceptionInfo);

#endif
