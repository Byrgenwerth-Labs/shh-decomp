#include "TExceptionHandlerBase.h"
#include "../Standard/StdSimple.h"
#include "../Standard/StdMem_Helper.h"

static TIF_Standard** s_ppStandard;
static unsigned char* s_hModule;
static char s_szBinPath[260];
static bool s_bExit = true;
static bool s_bEnableExceptionHandling = true;





TIF_Standard* TExceptionHandlerBase::GetExceptionStandard() // FUNCTION: SHH 0x10c1da80 // FUNCTION: SHH360 0x82c4fe38
{
	TIF_Standard* pStandard = IStandard;

	if (s_ppStandard && *s_ppStandard)
		pStandard = *s_ppStandard;



	return pStandard;
}

TEInterface* TExceptionHandlerBase::GetExceptionInterface() // FUNCTION: SHH 0x10c1dac0 // FUNCTION: SHH360 0x82c4fe68
{
	return GetExceptionStandard()->base.pIF;
}

void TExceptionHandlerBase::SetExceptionStandard(TIF_Standard** ppStandard) // FUNCTION: SHH 0x10c1dad0 // FUNCTION: SHH360 0x82c4fea0
{
	s_ppStandard = ppStandard;
}

void TExceptionHandlerBase::SetExceptionModule(unsigned char* hModule) // FUNCTION: SHH 0x10c1dae0 // FUNCTION: SHH360 0x82c4feb0
{
	s_hModule = hModule;
}

unsigned char* TExceptionHandlerBase::GetExceptionModule() // FUNCTION: SHH 0x10c1daf0 // FUNCTION: SHH360 0x82c4fec0
{
	return s_hModule;
}

void TExceptionHandlerBase::SetExceptionExit(bool bExit) // FUNCTION: SHH 0x10c1db00 // FUNCTION: SHH360 0x82c4fed0
{
	s_bExit = bExit;
}

bool TExceptionHandlerBase::IsExceptionExit() // FUNCTION: SHH 0x10c1db10 // FUNCTION: SHH360 0x82c4fee0
{
	return s_bExit;
}

void TExceptionHandlerBase::SetExceptionBinPath(const char* pszPath) // FUNCTION: SHH 0x10c1db20 // FUNCTION: SHH360 0x82c4fef0
{
	StrCpy(s_szBinPath, pszPath);
}

const char* TExceptionHandlerBase::GetExceptionBinPath() // FUNCTION: SHH 0x10c1db40 // FUNCTION: SHH360 0x82c4ff00
{
	return s_szBinPath;
}

bool TExceptionHandlerBase::IsExceptionHandlingEnabled() // FUNCTION: SHH 0x10c1db50 // FUNCTION: SHH360 0x82c4ff10
{
	return s_bEnableExceptionHandling;
}

void TExceptionHandlerBase::EnableExceptionHandling(bool bEnable) // FUNCTION: SHH 0x10c1db60 // FUNCTION: SHH360 0x82c4ff20
{
	s_bEnableExceptionHandling = bEnable;
}
