// flags-x360: /GS-
#define _WIN32_WINNT 0x0501
#include "Exceptions.h"
#ifndef _XBOX
#include <imagehlp.h>
#endif
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include "../../Standard/StdDynArray.hpp"
#include "../../Standard/StdFile.h"
#include "../../Standard/StdSimple.h"
#include "../../Standard/StdTimer.h"
#include "../../StdGlobal/EGInterface.h"
#ifdef _XBOX
#include <xbdm.h>
#include "../../StdGlobal/StdGlobalParams.h"
#include "../../Standard/StdAssert.h"
#include "../../Standard/StdMem_CallstackHelper.h"
#else
struct TDllInfo
{
	TDllInfo(char* name) : Name(name) {}
	TString Name;
};
struct TFunctionInfo
{
	TFunctionInfo(const char* name, unsigned int address, unsigned int dllIndex, unsigned int section, unsigned int offset)
	{
		Address = address;
		DllIndex = dllIndex;
		Section = section;
		Offset = offset;
		StrNCpy(Name, name, sizeof(Name));
		Name[sizeof(Name) - 1] = 0;
	}
	char Name[128];
	unsigned int Address;
	unsigned int DllIndex;
	unsigned int Section;
	unsigned int Offset;
};

TArray<TDllInfo> MapFileModules; // GLOBAL: SHH 0x11b7b74c
TArray<TFunctionInfo> MapFileFunctions; // GLOBAL: SHH 0x11b7b76c

#endif
static LPTOP_LEVEL_EXCEPTION_FILTER s_previousFilter;
#ifdef _XBOX
struct LogEntry
{
	char functionName[128];
	unsigned int baseAddress;
	unsigned int offset;
	unsigned int segment;
	unsigned int address;
};

void BootLauncher();
#else
static BOOL (WINAPI* s_symCleanup)(HANDLE);
static BOOL (WINAPI* s_stackWalk)(DWORD, HANDLE, HANDLE, LPSTACKFRAME, PVOID, PREAD_PROCESS_MEMORY_ROUTINE,
	PFUNCTION_TABLE_ACCESS_ROUTINE, PGET_MODULE_BASE_ROUTINE, PTRANSLATE_ADDRESS_ROUTINE);
static PFUNCTION_TABLE_ACCESS_ROUTINE s_symFunctionTableAccess;
static PGET_MODULE_BASE_ROUTINE s_symGetModuleBase;
static BOOL (WINAPI* s_symGetSymFromAddr)(HANDLE, DWORD, PDWORD, PIMAGEHLP_SYMBOL);
static BOOL (WINAPI* s_symInitialize)(HANDLE, PCSTR, BOOL);
static char s_callStack[4096];
long GetDllModuleIndex(char* moduleName);
long GetFuncIndex(unsigned int section, unsigned int offset, unsigned int dllIndex);
long GetFuncIndex(unsigned long address);
void LoadMapFile(char* filename);
void ImagehlpStackWalk(CONTEXT* context);
#endif
extern "C" void* _ReturnAddress(); // <intrin.h>
#pragma intrinsic(_ReturnAddress)
char* GetExceptionName(unsigned int Code) // FUNCTION: SHH 0x10c0c820 // FUNCTION: SHH360 0x82c51de0
{
	switch (Code)
	{
	case EXCEPTION_ACCESS_VIOLATION: return const_cast<char*>("EXCEPTION_ACCESS_VIOLATION");
	case EXCEPTION_ARRAY_BOUNDS_EXCEEDED: return const_cast<char*>("EXCEPTION_ARRAY_BOUNDS_EXCEEDED");
	case EXCEPTION_BREAKPOINT: return const_cast<char*>("EXCEPTION_BREAKPOINT");
	case EXCEPTION_DATATYPE_MISALIGNMENT: return const_cast<char*>("EXCEPTION_DATATYPE_MISALIGNMENT");
	case EXCEPTION_FLT_DENORMAL_OPERAND: return const_cast<char*>("EXCEPTION_FLT_DENORMAL_OPERAND");
	case EXCEPTION_FLT_DIVIDE_BY_ZERO: return const_cast<char*>("EXCEPTION_FLT_DIVIDE_BY_ZERO");
	case EXCEPTION_FLT_INEXACT_RESULT: return const_cast<char*>("EXCEPTION_FLT_INEXACT_RESULT");
	case EXCEPTION_FLT_INVALID_OPERATION: return const_cast<char*>("EXCEPTION_FLT_INVALID_OPERATION");
	case EXCEPTION_FLT_OVERFLOW: return const_cast<char*>("EXCEPTION_FLT_OVERFLOW");
	case EXCEPTION_FLT_STACK_CHECK: return const_cast<char*>("EXCEPTION_FLT_STACK_CHECK");
	case EXCEPTION_FLT_UNDERFLOW: return const_cast<char*>("EXCEPTION_FLT_UNDERFLOW");
	case EXCEPTION_ILLEGAL_INSTRUCTION: return const_cast<char*>("EXCEPTION_ILLEGAL_INSTRUCTION");
	case EXCEPTION_IN_PAGE_ERROR: return const_cast<char*>("EXCEPTION_IN_PAGE_ERROR");
	case EXCEPTION_INT_DIVIDE_BY_ZERO: return const_cast<char*>("EXCEPTION_INT_DIVIDE_BY_ZERO");
	case EXCEPTION_INT_OVERFLOW: return const_cast<char*>("EXCEPTION_INT_OVERFLOW");
	case EXCEPTION_INVALID_DISPOSITION: return const_cast<char*>("EXCEPTION_INVALID_DISPOSITION");
	case EXCEPTION_NONCONTINUABLE_EXCEPTION: return const_cast<char*>("EXCEPTION_NONCONTINUABLE_EXCEPTION");
	case EXCEPTION_PRIV_INSTRUCTION: return const_cast<char*>("EXCEPTION_PRIV_INSTRUCTION");
	case EXCEPTION_SINGLE_STEP: return const_cast<char*>("EXCEPTION_SINGLE_STEP");
	case EXCEPTION_STACK_OVERFLOW: return const_cast<char*>("EXCEPTION_STACK_OVERFLOW");
	default: return const_cast<char*>("Unknown exception");
	}
}






















TString LogFunctionName(TString MingleName) // FUNCTION: SHH 0x10c0ca70 // STUB: SHH360 0x82c522f8
{











#ifdef _XBOX
	if (MingleName[0] != '?')
		return MingleName;

	char functionName[256], className[256];
	int length = MingleName.Length();
	int i = 1, j = 0;
	while (i < length && MingleName[i] != '@')
		functionName[j++] = MingleName[i++];
	functionName[j] = 0;

	j = 0;
	if (i < length && MingleName[i + 1] != '@')
	{
		++i;
		while (i < length && MingleName[i] != '@')
			className[j++] = MingleName[i++];
	}
	className[j] = 0;
	if (className[0])
		return TString("%s::%s", className, functionName);
	return TString(functionName);
#else
	char functionName[256];
	return UnDecorateSymbolName(*MingleName, functionName, sizeof(functionName), UNDNAME_COMPLETE)
		? TString(functionName) : MingleName;
#endif





















}







#ifndef _XBOX
long GetDllModuleIndex(char* moduleName) // FUNCTION: SHH 0x10c0cb90
{
	for (int i = 0; i < MapFileModules.Length(); ++i)
	{
		if (MapFileModules[i].Name == moduleName)
			return i;
	}
	return -1;
}

long GetFuncIndex(unsigned int section, unsigned int offset, unsigned int dllIndex) // FUNCTION: SHH 0x10c0cbf0
{
	int i;
	if (MapFileFunctions.Length() > 0)
	{
		unsigned int lowerBound = MapFileFunctions.At(MapFileFunctions.Length() - 1).Offset;
		unsigned int upperBound = MapFileFunctions.At(0).Offset;
		for (i = 0; i < MapFileFunctions.Length() - 1; ++i)
		{
			lowerBound = upperBound;
			upperBound = MapFileFunctions.At(i + 1).Offset;
			if (upperBound == static_cast<unsigned int>(-1))
				continue;
			if (offset >= lowerBound && offset < upperBound && section == MapFileFunctions[i].Section && dllIndex == MapFileFunctions[i].DllIndex)
				return i;
		}
	}
	return -1;
}

long GetFuncIndex(unsigned long address) // FUNCTION: SHH 0x10c0ccf0
{
	int i;
	if (MapFileFunctions.Length() > 0)
	{
		unsigned int lowerBound = MapFileFunctions.At(MapFileFunctions.Length() - 1).Address;
		unsigned int upperBound = MapFileFunctions.At(0).Address;
		for (i = 0; i < MapFileFunctions.Length() - 1; ++i)
		{
			lowerBound = upperBound;
			upperBound = MapFileFunctions.At(i + 1).Address;
			if (upperBound == static_cast<unsigned int>(-1))
				continue;
			if (address >= lowerBound && address < upperBound)
				return i;
		}
	}
	return -1;
}

void LoadMapFile(char* filename) // FUNCTION: SHH 0x10c0cdb0
{
	unsigned int moduleBase = 0;
	FILE* file = fopen(filename, "rb");
	if (!file)
		Abort(TErrorString("LoadMapFile, can't open %s", filename)); // the original goes on reading the unopened file

	char buffer[1024];
	HMODULE handle;
	strncpy(buffer, filename, sizeof(buffer));
	strcpy(buffer + strlen(buffer) - 4, ".dll");
	handle = GetModuleHandleA(buffer);
	if (handle)
	{
		Log(TString("  DLL name is [%s]", buffer));
		Log(TString("  DLL handle is %8x", handle));
		moduleBase = reinterpret_cast<unsigned int>(handle);
		MapFileModules.Add(TDllInfo(buffer));
	}
	else
	{
		strncpy(buffer, filename, sizeof(buffer));
		strcpy(buffer + strlen(buffer) - 4, ".sgl");
		handle = GetModuleHandleA(buffer);
		if (handle)
		{
			Log(TString("  DLL name is [%s]", buffer));
			Log(TString("  DLL handle is %8x", handle));
			moduleBase = reinterpret_cast<unsigned int>(handle);
			MapFileModules.Add(TDllInfo(buffer));
		}
		else
		{
			strncpy(buffer, filename, sizeof(buffer));
			strcpy(buffer + strlen(buffer) - 4, ".mll");
			handle = GetModuleHandleA(buffer);
			if (handle)
			{
				Log(TString("  DLL name is [%s]", buffer));
				Log(TString("  DLL handle is %8x", handle));
				moduleBase = reinterpret_cast<unsigned int>(handle);
				MapFileModules.Add(TDllInfo(buffer));
			}
			else
			{
				char szPath[MAX_PATH];
				char szDrive[_MAX_DRIVE];
				char szDir[_MAX_DIR];
				char szFname[_MAX_FNAME];
				GetModuleFileNameA(reinterpret_cast<HMODULE>(TExceptionHandlerBase::GetExceptionModule()), szPath, sizeof(szPath));
				_splitpath(szPath, szDrive, szDir, szFname, 0);
				_makepath(szPath, szDrive, szDir, szFname, "map");
				Log(TString("  Module not in memory"));
				Log(TString("  Compare %s with %s", filename, szPath));
				if (_stricmp(szPath, filename))
				{
					Log(TString("  Not a DLL or current executable"));
					fclose(file);
					return;
				}
				moduleBase = 0;
				MapFileModules.Add(TDllInfo(filename));
			}
		}
	}

	char tokens[64][256];
	int numTokens;
	int publics = 0;
	int foundStart = 0;
	unsigned int segment, offset, address;
	char* src;
	char* dst;
	while (!feof(file))
	{
		if (fgets(buffer, sizeof(buffer), file))
		{
			src = buffer;
			numTokens = 0;
			while (*src)
			{
				while (*src == ' ' || *src == '\t' || *src == '\r' || *src == '\n')
					src++;
				if (isalpha(*src) || *src == '_' || *src == '\\' || *src == '$' || *src == '?' || *src == '@')
				{
					dst = tokens[numTokens];
					while (*src != ' ' && (isalnum(*src) || *src == '_' || *src == '@' || *src == '\\' || *src == '$' || *src == '?'))
						*dst++ = *src++;
					*dst++ = 0;
					numTokens++;
				}
				else if (isdigit(*src))
				{
					dst = tokens[numTokens];
					while (isalnum(*src))
						*dst++ = *src++;
					*dst++ = 0;
					numTokens++;
				}
				else if (*src)
				{
					dst = tokens[numTokens++];
					*dst++ = *src++;
					*dst++ = 0;
				}
			}
			if (publics)
			{
				if (numTokens == 0)
					publics--;
				else
				{
					sscanf(tokens[0], "%x", &segment);
					sscanf(tokens[2], "%x", &offset);
					sscanf(tokens[4], "%x", &address);
					MapFileFunctions.Add(TFunctionInfo(tokens[3], address, MapFileModules.Length() - 1, segment, offset));
				}
			}
			else if (numTokens > 2)
			{
				if (_stricmp(tokens[0], "Preferred") == 0 && _stricmp(tokens[1], "load") == 0)
				{
					if (moduleBase)
					{
						sscanf(tokens[4], "%x", &address);
						Log(TString("  DLL prefered address %x", address));
						moduleBase -= address; // computed, but the original never applies it to the addresses
					}
				}
				else if (_stricmp(tokens[0], "Address") == 0 && _stricmp(tokens[1], "Publics") == 0)
					publics = 2; // the blank line after the header, then the symbol lines
				else if (_stricmp(tokens[0], "Start") == 0)
					foundStart = 1; // the original never reads it
			}
		}
	}
	MapFileFunctions.Add(TFunctionInfo("***", -1, MapFileModules.Length() - 1, -1, -1));
	fclose(file);
}

void LoadAllMapFiles() // FUNCTION: SHH 0x10c0de50
{
	static bool loaded = false;
	if (loaded)
		return;
	loaded = true;

	Log(TString("\n||||||||||||||||||||||||||||||||||||"));
	Log(TString("===================================="));
	Log(TString("||||||||||||||||||||||||||||||||||||\n"));

	char fullPath[MAX_PATH];
	char szDrive[_MAX_DRIVE];
	char dir[_MAX_DIR];
	GetModuleFileNameA(reinterpret_cast<HMODULE>(TExceptionHandlerBase::GetExceptionModule()), fullPath, sizeof(fullPath));
	_splitpath(fullPath, szDrive, dir, 0, 0);
	_makepath(fullPath, szDrive, dir, "*", "map");

	_finddata64i32_t find;
	int fileHandle = StdFile::FindFirst(fullPath, &find);
	if (fileHandle != -1)
	{
		do
		{
			Log(TString("Loading map file %s", find.name));
			_makepath(fullPath, szDrive, dir, find.name, 0);
			LoadMapFile(fullPath);
		} while (StdFile::FindNext(fileHandle, &find) == 0);
		StdFile::FindClose(fileHandle);
	}
}

void ShowLastError(char* title) // FUNCTION: SHH 0x10c0e5b0
{
	char* message;
	FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
		0, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), reinterpret_cast<char*>(&message), 0, 0);
	if (TExceptionHandlerBase::GetExceptionInterface() ? !TExceptionHandlerBase::GetExceptionInterface()->bIgnoreExceptionMsg : true)
		MessageBoxA(0, message, title, MB_ICONINFORMATION);
	LocalFree(message);
}

void FailInfo() // FUNCTION: SHH 0x10c0e630
{
	char* message;
	FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
		0, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), reinterpret_cast<char*>(&message), 0, 0);
	if (TExceptionHandlerBase::GetExceptionInterface() ? !TExceptionHandlerBase::GetExceptionInterface()->bIgnoreExceptionMsg : true)
		MessageBoxA(0, message, "Error", MB_ICONINFORMATION);
	LocalFree(message);
}

bool InitImagehlpFunctions() // FUNCTION: SHH 0x10c0e6b0
{
	HMODULE imageHelp = LoadLibraryA("IMAGEHLP.DLL");
	if (!imageHelp)
	{
		Log("No ImageHlp.Dll");
		return false;
	}
	s_symInitialize = reinterpret_cast<BOOL (WINAPI*)(HANDLE, PCSTR, BOOL)>(GetProcAddress(imageHelp, "SymInitialize"));
	if (!s_symInitialize)
	{
		Log("No SymInitialize");
		return false;
	}
	s_symCleanup = reinterpret_cast<BOOL (WINAPI*)(HANDLE)>(GetProcAddress(imageHelp, "SymCleanup"));
	if (!s_symCleanup)
	{
		Log("No SymCleanup");
		return false;
	}
	s_stackWalk = reinterpret_cast<BOOL (WINAPI*)(DWORD, HANDLE, HANDLE, LPSTACKFRAME, PVOID, PREAD_PROCESS_MEMORY_ROUTINE,
		PFUNCTION_TABLE_ACCESS_ROUTINE, PGET_MODULE_BASE_ROUTINE, PTRANSLATE_ADDRESS_ROUTINE)>(GetProcAddress(imageHelp, "StackWalk"));
	if (!s_stackWalk)
	{
		Log("No _StackWalk");
		return false;
	}
	s_symFunctionTableAccess = reinterpret_cast<PFUNCTION_TABLE_ACCESS_ROUTINE>(GetProcAddress(imageHelp, "SymFunctionTableAccess"));
	if (!s_symFunctionTableAccess)
	{
		Log("No SymFunctionTableAccess");
		return false;
	}
	s_symGetModuleBase = reinterpret_cast<PGET_MODULE_BASE_ROUTINE>(GetProcAddress(imageHelp, "SymGetModuleBase"));
	if (!s_symGetModuleBase)
	{
		Log("No SynGetModuleBase");
		return false;
	}
	s_symGetSymFromAddr = reinterpret_cast<BOOL (WINAPI*)(HANDLE, DWORD, PDWORD, PIMAGEHLP_SYMBOL)>(GetProcAddress(imageHelp, "SymGetSymFromAddr"));
	if (!s_symGetSymFromAddr)
	{
		Log("No SymGetSymFromAddr");
		return false;
	}
	if (!s_symInitialize(GetCurrentProcess(), ".", TRUE))
	{
		Log("SymInitialize fails");
		FailInfo();
		return false;
	}
	return true;
}

BOOL GetLogicalAddress(void* address, char* moduleName, DWORD length, DWORD& section, DWORD& offset) // FUNCTION: SHH 0x10c0ea20
{
	MEMORY_BASIC_INFORMATION mbi;
	if (!VirtualQuery(address, &mbi, sizeof(mbi)))
		return FALSE;

	DWORD hMod = reinterpret_cast<DWORD>(mbi.AllocationBase);
	if (!GetModuleFileNameA(reinterpret_cast<HMODULE>(hMod), moduleName, length))
		return FALSE;

	IMAGE_DOS_HEADER* pDosHdr = reinterpret_cast<IMAGE_DOS_HEADER*>(hMod);
	if (!pDosHdr)
	{
		TString message("Call stack could not be traced - crash appears to have occurred within system code...(mem at 0x%08X)\n", address);
		if (TTimerManager::GetTimerContext())
		{
			const char* timers[3];
			int count;
			TTimerManager::GetTimerStack(timers, count, 3);
			for (int i = 0; i < count; ++i)
				message.Append(TString("  TMR %s\n", timers[i]));
		}
		{
			const char* memory[2];
			int count;
			G_GetMemoryStack(memory, count, 2);
			for (int i = 0; i < count; ++i)
				message.Append(TString("  MEM %s\n", memory[i]));
		}
		Abort(message);
	}

	IMAGE_NT_HEADERS* pNtHdr = reinterpret_cast<IMAGE_NT_HEADERS*>(hMod + pDosHdr->e_lfanew);
	IMAGE_SECTION_HEADER* pSection = IMAGE_FIRST_SECTION(pNtHdr);
	DWORD rva = reinterpret_cast<DWORD>(address) - hMod;
	for (unsigned int i = 0; i < pNtHdr->FileHeader.NumberOfSections; ++i, ++pSection)
	{
		DWORD sectionStart = pSection->VirtualAddress;
		DWORD sectionEnd = sectionStart + max(pSection->SizeOfRawData, pSection->Misc.VirtualSize);
		if (rva >= sectionStart && rva <= sectionEnd)
		{
			section = i + 1;
			offset = rva - sectionStart;
			return TRUE;
		}
	}
	return FALSE;
}

void ImagehlpStackWalk(CONTEXT* context) // FUNCTION: SHH 0x10c0ece0 // Follows the ImagehlpStackWalk of Matt Pietrek's MSJEXHND sample (MSJ, April 1997).
{
	if (!InitImagehlpFunctions())
		return;

	STACKFRAME sf;
	memset(&sf, 0, sizeof(sf));
	sf.AddrPC.Offset = context->Eip;
	sf.AddrPC.Mode = AddrModeFlat;
	sf.AddrStack.Offset = context->Esp;
	sf.AddrStack.Mode = AddrModeFlat;
	sf.AddrFrame.Offset = context->Ebp;
	sf.AddrFrame.Mode = AddrModeFlat;

	strcat(s_callStack, "\nIMAGE HELP STACK:\n");
	Log(TErrorString("---------------------------------------------------------"));
	Log(TErrorString("IMAGE HELP STACK"));
	Log(TErrorString("---------------------------------------------------------"));

	int nFrames = 0;
	while (true)
	{
		if (!s_stackWalk(IMAGE_FILE_MACHINE_I386, GetCurrentProcess(), GetCurrentThread(), &sf, context,
			0, s_symFunctionTableAccess, s_symGetModuleBase, 0))
			break;

		if (sf.AddrFrame.Offset == 0)
			break;

		BYTE symbolBuffer[sizeof(IMAGEHLP_SYMBOL) + 512];
		PIMAGEHLP_SYMBOL pSymbol = reinterpret_cast<PIMAGEHLP_SYMBOL>(symbolBuffer);
		pSymbol->SizeOfStruct = sizeof(symbolBuffer);
		pSymbol->MaxNameLength = 512;

		DWORD symDisplacement = 0;
		if (s_symGetSymFromAddr(GetCurrentProcess(), sf.AddrPC.Offset, &symDisplacement, pSymbol))
		{
			Log(TErrorString("%hs+%X", pSymbol->Name, symDisplacement));
			strcat(s_callStack, TString("%hs+%X\n", pSymbol->Name, symDisplacement).GetBufPtr());
		}
		else
		{
			char szModule[MAX_PATH] = "";
			DWORD section = 0, offset = 0;
			GetLogicalAddress(reinterpret_cast<void*>(sf.AddrPC.Offset), szModule, sizeof(szModule), section, offset);
			long functionIndex = GetFuncIndex(section, offset, GetDllModuleIndex(szModule));
			if (functionIndex != -1)
			{
				TString line("%04X:%08X %s [%s]", section, offset, szModule, *LogFunctionName(MapFileFunctions[functionIndex].Name));
				Log(line);
				line += "\n";
				strcat(s_callStack, *line);
			}
			else
			{
				Log(TErrorString("%04X:%08X %s", section, offset, szModule));
				strcat(s_callStack, TString("%04X:%08X %s\n", section, offset, szModule).GetBufPtr());
			}
		}
	}
	Log(TErrorString("---------------------------------------------------------"));
	s_symCleanup(GetCurrentProcess());
}


















































































































































































































































































































































































































































































































































#else
void LogOtherCrashInfo() // FUNCTION: SHH360 0x82c52440
{
	if (TTimerManager::GetTimerContext())
	{
		const char* dDesc[3];
		int count;
		TTimerManager::GetTimerStack(dDesc, count, 3);
		for (int i = 0; i < count; ++i)
		{
			IStandard->base.pLog(TErrorString("TMR %s\r\n", dDesc[i]).GetBuffer());
		}
	}

	{
		const char* dDesc[2];
		int count;
		G_GetMemoryStack(dDesc, count, 2);
		for (int i = 0; i < count; ++i)
		{
			IStandard->base.pLog(TErrorString("MEM %s\r\n", dDesc[i]).GetBuffer());
		}
	}

	if (IStandard->base.pIF->context.m_crashArea == CRASH_UNDEFINED)
	{
		IStandard->base.pLog(TErrorString("[?]\r\n").GetBuffer());
	}
	else
	{
		IStandard->base.pLog(TErrorString("[%d, %s, 0x%08X]\r\n",
			IStandard->base.pIF->context.m_crashArea,
			IStandard->base.pIF->context.m_pCrashData,
			IStandard->base.pIF->context.m_crashId).GetBuffer());
	}

	if (IStandard->base.pIF->tickCrashId)
	{
		IStandard->base.pLog(TErrorString("TCK[%d, %s, 0x%08X]\r\n",
			IStandard->base.pIF->tickCrashArea,
			IStandard->base.pIF->pTickCrashName ? IStandard->base.pIF->pTickCrashName : "?",
			IStandard->base.pIF->tickCrashId).GetBuffer());
	}
}

void ParseMapFile(char* name, int stackCount, unsigned long* stack) // STUB: SHH360 0x82c52630 // The short name copy reverses the indexed load operands.
{
	unsigned int segment, offset, address;
	char buffer[1024];
	char tokenlist[64][256];
	unsigned int update_address = 0;
	char lastName[128];
	char* buf;
	char* tok;
	int tokencount;
	int functionsFound = 0;
	int HereComeSegments = 0;
	LogEntry logEntries[20];
	// LogCallStack captures at most twenty stack entries.
	for (int i = 0; i < stackCount; ++i)
	{
		logEntries[i].functionName[0] = 0;
		logEntries[i].address = stack[i];
	}

	unsigned int lastAddress = 0;

	FILE* f = fopen(name, "rb");
	if (!f)
	{
		IStandard->base.pLog(TErrorString("LoadMapFile, can't open %s", name).GetBuffer());
		return;
	}

	int HereComesAddress = 0;
	// Match each stack address with the preceding public symbol.
	while (!feof(f) && functionsFound < stackCount)
	{
		if (fgets(buffer, sizeof(buffer), f))
		{
			buf = buffer;
			tokencount = 0;
			while (*buf)
			{
				while (*buf == ' ' || *buf == '\t' || *buf == '\r' || *buf == '\n')
					buf++;
				if (isalpha(*buf) || *buf == '_' || *buf == '\\' || *buf == '$' || *buf == '?' || *buf == '@')
				{
					tok = tokenlist[tokencount];
					while (*buf != ' ' && (isalnum(*buf) || *buf == '_' || *buf == '@' || *buf == '\\' || *buf == '$' || *buf == '?'))
						*tok++ = *buf++;
					*tok++ = 0;
					tokencount++;
				}
				else if (isdigit(*buf))
				{
					tok = tokenlist[tokencount];
					while (isalnum(*buf))
						*tok++ = *buf++;
					*tok++ = 0;
					tokencount++;
				}
				else if (*buf)
				{
					tok = tokenlist[tokencount++];
					*tok++ = *buf++;
					*tok++ = 0;
				}
			}
			if (HereComesAddress)
			{
				// The first blank line follows the header, the second ends the list.
				if (tokencount == 0)
				{
					HereComesAddress--;
				}
				else
				{
					sscanf(tokenlist[0], "%x", &segment);
					sscanf(tokenlist[2], "%x", &offset);
					sscanf(tokenlist[4], "%x", &address);

					for (int i = 0; i < stackCount; ++i)
					{
						if (logEntries[i].address >= lastAddress && logEntries[i].address < address)
						{
							// The original records the next symbol's address
							// along with the preceding symbol's name.
							++functionsFound;
							logEntries[i].baseAddress = address;
							logEntries[i].segment = segment;
							logEntries[i].offset = offset;
							strcpy(logEntries[i].functionName, lastName);
						}
					}

					lastAddress = address;
					if (strlen(tokenlist[3]) < sizeof(lastName))
						strcpy(lastName, tokenlist[3]);
					else
					{
						strncpy(lastName, tokenlist[3], sizeof(lastName) - 1);
						lastName[sizeof(lastName) - 1] = 0;
					}
				}
			}
			else if (tokencount > 2)
			{

				if (_stricmp(tokenlist[0], "Preferred") == 0 && _stricmp(tokenlist[1], "load") == 0)
				{
					if (update_address)
					{
						sscanf(tokenlist[4], "%x", &address);
						IStandard->base.pLog(TErrorString("  DLL prefered address %x", address).GetBuffer());
						update_address -= address;
					}
				}
				else if (_stricmp(tokenlist[0], "Address") == 0 && _stricmp(tokenlist[1], "Publics") == 0)
					HereComesAddress = 2;
				else if (_stricmp(tokenlist[0], "Start") == 0)
					HereComeSegments = 1; // The original never tests this flag.
			}
		}
	}
	fclose(f);

	bool mainFound = false;

	for (int i = stackCount - 1; i >= 0; --i)
	{
		if (logEntries[i].functionName[0])
		{
			if (mainFound)
			{
				if (i > 0)
				{
					IStandard->base.pLog(TErrorString("%s + 0x%X", *LogFunctionName(logEntries[i].functionName),
						logEntries[i].baseAddress - logEntries[i].address).GetBuffer());
				}
				else
				{
					IStandard->base.pLog(TErrorString("TOS=>%s + 0x%X", *LogFunctionName(logEntries[i].functionName),
						logEntries[i].baseAddress - logEntries[i].address).GetBuffer());
				}
			}
			else if (!_memicmp(logEntries[i].functionName, "main", 4))
				mainFound = true;
		}
		else
			IStandard->base.pLog(TErrorString("0x%08X <Unknown function>", logEntries[i].address).GetBuffer());
	}
}

#endif
void LogCallStack(unsigned long CrashPtr, void* ESP_MAX, unsigned int ExceptionCode) // FUNCTION: SHH 0x10c0e230 // ORIGINAL-ASM: original PC inline __asm reading esp (checked _alloca(0), _AddressOfReturnAddress and VC8 intrin.h under /Od /Ob1: none emits mov [ebp-1ch],esp; X360 Exceptions.cpp:1330-1364 captures PPC r1 for PPC frame walk); needs owner ruling on counting ORIGINAL-ASM functions // FUNCTION: SHH360 0x82c52c68 // ORIGINAL-ASM: PPC frame walk saves r1 at entry.
{
#ifdef _XBOX
	unsigned long* stack_ptr;
	// The PPC stack back chain starts at r1.
	__asm { stw r1, stack_ptr }
	unsigned long* currStackPtr = stack_ptr;
	int traceDepth = 0;
	unsigned long stackList[20];
	int foundCrashFunction = 0;
	while (traceDepth < 20 && currStackPtr)
	{
		unsigned long currInstructionPtr = currStackPtr[-2];
		unsigned long* prevStackPtr = reinterpret_cast<unsigned long*>(*currStackPtr);
		if (currInstructionPtr == CrashPtr)
			foundCrashFunction = 1;
		if (foundCrashFunction)
			stackList[traceDepth++] = currInstructionPtr;
		currStackPtr = prevStackPtr;
	}
	ParseMapFile("d:\\slayer_r.map", traceDepth, stackList);
#else
	unsigned long* stack_ptr;
	__asm mov stack_ptr, esp
	unsigned long* stackTop = static_cast<unsigned long*>(ESP_MAX);
	int linesToAdd = 2;
	bool firstHit = true;
	long crash_index = GetFuncIndex(CrashPtr);
	if (crash_index == -1)
	{
		Log(TString("EXCEPTION AT UNDEFINED FUNCTION!!!"));
	}

	int frames = 0;
	long funcIdx;
	while (stack_ptr < stackTop)
	{
		funcIdx = GetFuncIndex(*stack_ptr);
		if (funcIdx != -1)
		{
			if (funcIdx == crash_index)
			{
				if (firstHit)
					firstHit = false;
				else
					crash_index = -1;
			}
			if (crash_index == -1)
			{
				Log(TString("[%8x] %s {%s} [%s]", MapFileFunctions[funcIdx].Address, *LogFunctionName(MapFileFunctions[funcIdx].Name),
					MapFileFunctions[funcIdx].Name, *MapFileModules[MapFileFunctions[funcIdx].DllIndex].Name));
				if (--linesToAdd > 0)
				{
					strncat(s_callStack, *LogFunctionName(MapFileFunctions[funcIdx].Name), sizeof(s_callStack));
					strncat(s_callStack, "\n", sizeof(s_callStack));
				}
				if (++frames == 5)
					break;
				if (_memicmp(MapFileFunctions[funcIdx].Name, "_WinMain", 8) == 0)
					break;
			}
		}
		stack_ptr++;
	}
#endif
}

#ifdef _XBOX
EXCEPTION_DISPOSITION _except_handler(EXCEPTION_RECORD* ExceptionRecord, void* EstablisherFrame, CONTEXT* ContextRecord, void* DispatcherContext) // FUNCTION: SHH360 0x82c52de0
{
	IStandard->base.pLog(TErrorString("-------------------------------------").GetBuffer());
	IStandard->base.pLog(TErrorString("<MSG TYPE=3>").GetBuffer());

	IStandard->base.pLog(TErrorString("EXCEPTION: 0x%X - %s", ExceptionRecord->ExceptionCode, GetExceptionName(ExceptionRecord->ExceptionCode)).GetBuffer());
	IStandard->base.pLog(TErrorString("-------------------------------------").GetBuffer());
	IStandard->base.pLog(TErrorString("MAP FILE STACK").GetBuffer());
	IStandard->base.pLog(TErrorString("-------------------------------------").GetBuffer());

	LogCallStack(reinterpret_cast<unsigned long>(ExceptionRecord->ExceptionAddress), EstablisherFrame, ExceptionRecord->ExceptionCode);
	IStandard->base.pLog(TErrorString("-------------------------------------").GetBuffer());
	IStandard->base.pLog(TErrorString("SLAYER MAP STACK").GetBuffer());
	IStandard->base.pLog(TErrorString("-------------------------------------").GetBuffer());

	unsigned int aAddr[10];
	char szTemp[512];
	char szBuffer[1024];
	TStdMem_MapFileInterface::TStackEntry entries[10];

	aAddr[0] = ContextRecord->Iar;
	unsigned int* frame = reinterpret_cast<unsigned int*>(ContextRecord->Gpr1);
	frame = reinterpret_cast<unsigned int*>(*frame);

	// The saved link register is eight bytes below the caller's stack pointer.
	for (int i = 1; i < 10 && frame; ++i)
	{
		aAddr[i] = frame[-2];
		frame = reinterpret_cast<unsigned int*>(*frame);
	}

	TStdMem_MapFileInterface::GetCallstackInfoForAddresses("d:\\slayer_r.map", aAddr, 10, entries);

	for (unsigned int i = 0; i < 10; ++i)
	{
		sprintf(szTemp, "<0x%8x> %-30s [+%xh]", aAddr[i], entries[i].m_functionName, entries[i].m_addressOffset);
		sprintf(szBuffer, "%s %30s", szTemp, entries[i].m_moduleName);
		IStandard->base.pLog(szBuffer);
		printf(szBuffer); // The original passes the formatted stack entry as the format string.
	}
	IStandard->base.pLog(TErrorString("-------------------------------------").GetBuffer());

	LogOtherCrashInfo();

	BootLauncher();
	return ExceptionContinueSearch;
}
#endif





#ifndef _XBOX
EXCEPTION_DISPOSITION __cdecl _except_handler(EXCEPTION_RECORD* record, void*, CONTEXT* context, void*) // FUNCTION: SHH 0x10c0f550
{
	LoadAllMapFiles();
	Log("---------------------------------------------------------");
	Log(TErrorString("EXCEPTION %x %s", record->ExceptionCode, GetExceptionName(record->ExceptionCode)));
	Log("---------------------------------------------------------");
	ImagehlpStackWalk(context);
	Log("---------------------------------------------------------");
	MessageBoxA(0, "Exception encountered!  Make sure you send the message.log file to the developers.", "Error", MB_ICONERROR);
	Sleep(1000);
	exit(1);
	return ExceptionContinueSearch;
}
#endif


long WINAPI SlayerExceptionHandler(EXCEPTION_POINTERS* ExceptionInfo) // FUNCTION: SHH 0x10c0f680 // STUB: SHH360 0x82c53230
{
#ifndef _XBOX
	static bool active = false;
	if (active)
	{
		printf("!!! EXCEPTION HANDLER LOOP !!!");
		while (true) {}
	}
	active = true;
	printf("!!! EXCEPTION HANDLER STARTED !!!");
	IStandard->base.pLog(TErrorString("!!! EXCEPTION HANDLER STARTED !!!").GetBuffer());
#endif

	if (!TExceptionHandler::IsDebuggerPresent() && TExceptionHandler::IsExceptionHandlingEnabled())
	{
#ifdef _XBOX
		TExceptionHandledEnabled handling(false);
#else
		bool wasEnabled = TExceptionHandler::IsExceptionHandlingEnabled();
		TExceptionHandler::EnableExceptionHandling(false);
#endif
		switch (ExceptionInfo->ExceptionRecord->ExceptionCode)
		{
		case EXCEPTION_ACCESS_VIOLATION:
		case EXCEPTION_ARRAY_BOUNDS_EXCEEDED:
		case EXCEPTION_DATATYPE_MISALIGNMENT:
		case EXCEPTION_FLT_DENORMAL_OPERAND:
		case EXCEPTION_FLT_DIVIDE_BY_ZERO:
		case EXCEPTION_FLT_INEXACT_RESULT:
		case EXCEPTION_FLT_INVALID_OPERATION:
		case EXCEPTION_FLT_OVERFLOW:
		case EXCEPTION_FLT_STACK_CHECK:
		case EXCEPTION_FLT_UNDERFLOW:
		case EXCEPTION_GUARD_PAGE:
		case EXCEPTION_ILLEGAL_INSTRUCTION:
		case EXCEPTION_IN_PAGE_ERROR:
		case EXCEPTION_INT_DIVIDE_BY_ZERO:
		case EXCEPTION_INT_OVERFLOW:
		case EXCEPTION_INVALID_DISPOSITION:
		case EXCEPTION_NONCONTINUABLE_EXCEPTION:
		case EXCEPTION_INVALID_HANDLE:
		case EXCEPTION_PRIV_INSTRUCTION:
		case EXCEPTION_SINGLE_STEP:
		case EXCEPTION_STACK_OVERFLOW:
			_except_handler(ExceptionInfo->ExceptionRecord, ExceptionInfo->ExceptionRecord->ExceptionAddress, ExceptionInfo->ContextRecord, 0);
			break;
		}
#ifndef _XBOX
		TExceptionHandler::EnableExceptionHandling(wasEnabled);
#endif
	}
	return EXCEPTION_CONTINUE_SEARCH;
}

void TestExceptionHandler() // FUNCTION: SHH 0x10c0fa10 // ORIGINAL-ASM: original PC inline __asm reading esp/ebp with uninitialized ctx bug (checked _alloca(0), _AddressOfReturnAddress and VC8 intrin.h under /Od /Ob1: none emits mov [ebp-18h],esp or mov [ebp-8],ebp; X360 Exceptions.cpp:1508-1537 uses GetThreadContext); needs owner ruling on counting ORIGINAL-ASM functions // FUNCTION: SHH360 0x82c536e8
{
	EXCEPTION_RECORD* record = new EXCEPTION_RECORD;
#ifdef _XBOX
	record->ExceptionAddress = _ReturnAddress();
	record->ExceptionCode = EXCEPTION_ACCESS_VIOLATION;
	record->ExceptionFlags = 0;
	CONTEXT* ctx = new CONTEXT;
	memset(ctx, 0, sizeof(CONTEXT));
	_except_handler(record, record->ExceptionAddress, ctx, 0);
	ASSERT(0);
	delete record;
	delete ctx;
#else
	DWORD callSite = reinterpret_cast<DWORD>(_ReturnAddress());
	DWORD faultAddress = callSite;
	DWORD savedEsp;
	DWORD savedEbp;
	__asm mov savedEsp, esp
	__asm mov savedEbp, ebp
	CONTEXT* ctx;
	record->ExceptionAddress = reinterpret_cast<void*>(callSite);
	record->ExceptionCode = EXCEPTION_ACCESS_VIOLATION;
	record->ExceptionFlags = 0;
	ctx->Ebp = savedEbp;
	ctx->Eip = reinterpret_cast<DWORD>(record->ExceptionAddress);
	ctx->Esp = savedEsp;
	_except_handler(record, record->ExceptionAddress, ctx, 0);
	delete record;
#endif
}


















unsigned char* TExceptionHandler::GetExceptionHandler() // FUNCTION: SHH 0x10c0fac0 // FUNCTION: SHH360 0x82c537b0
{
	return reinterpret_cast<unsigned char*>(_except_handler);
}


bool TExceptionHandler::IsDebuggerPresent() // FUNCTION: SHH 0x10c0fad0 // FUNCTION: SHH360 0x82c52d40
{
#ifdef _XBOX
	if (IStandard->base.pIF->pDynamicParams->debuggerAbsent)
		return false;
	return DmIsDebuggerPresent() != FALSE;
#else
	return ::IsDebuggerPresent();
#endif



}






void TSlayerDefaultExceptionHandler::InitDefaultExceptionHandler() // FUNCTION: SHH 0x10c0fae0 // FUNCTION: SHH360 0x82c537c0
{
	s_previousFilter = SetUnhandledExceptionFilter(SlayerExceptionHandler);
}

void TSlayerDefaultExceptionHandler::DeinitDefaultExceptionHandler() // FUNCTION: SHH 0x10c0fb00 // FUNCTION: SHH360 0x82c52da0
{
	if (s_previousFilter)
	{
		SetUnhandledExceptionFilter(s_previousFilter);
		s_previousFilter = 0;
	}
}

























// FUNCTION: SHH 0x10c107f0 (no PDB evidence: ??1TDllInfo@@QAE@XZ)

// FUNCTION: SHH 0x10c10810 ?Add@?$TArray@UTFunctionInfo@@@@QAEHABUTFunctionInfo@@@Z

// FUNCTION: SHH 0x10c109e0 ?Add@?$TArray@UTDllInfo@@@@QAEHABUTDllInfo@@@Z

// FUNCTION: SHH 0x10c10bb0 (no PDB evidence: ?At@?$TArray@UTFunctionInfo@@@@QAEAAUTFunctionInfo@@H@Z)

// FUNCTION: SHH 0x10c10cb0 (no PDB evidence: ?Expand@?$TArray@UTFunctionInfo@@@@AAEXH@Z)

// FUNCTION: SHH 0x10c10d50 (no PDB evidence: ?MoveToNewBuffer@?$TArray@UTFunctionInfo@@@@AAEXXZ)

// FUNCTION: SHH 0x10c10e30 (no PDB evidence: ?At@?$TArray@UTDllInfo@@@@QAEAAUTDllInfo@@H@Z)

// FUNCTION: SHH 0x10c10f20 (no PDB evidence: ?Expand@?$TArray@UTDllInfo@@@@AAEXH@Z)

// FUNCTION: SHH 0x10c10fc0 (no PDB evidence: ?MoveToNewBuffer@?$TArray@UTDllInfo@@@@AAEXXZ)

// FUNCTION: SHH 0x10c11040 ?SetAllocLength@?$TArray@UTFunctionInfo@@@@QAEXH@Z

// FUNCTION: SHH 0x10c11290 ?Allocate@?$TArray@UTFunctionInfo@@@@CAPAUTFunctionInfo@@H@Z

// FUNCTION: SHH 0x10c112e0 ?SetAllocLength@?$TArray@UTDllInfo@@@@QAEXH@Z

// FUNCTION: SHH 0x10c11450 ?Allocate@?$TArray@UTDllInfo@@@@CAPAUTDllInfo@@H@Z

// FUNCTION: SHH 0x10c114a0 (no PDB evidence: ??$UninitializedCopy@PAUTDllInfo@@PAU1@@opt@@YAXPAUTDllInfo@@00@Z)

// FUNCTION: SHH 0x10c11560 (no PDB evidence: ?Erase@?$TArray@UTFunctionInfo@@@@QAEXPAUTFunctionInfo@@0@Z)

// FUNCTION: SHH 0x10c11680 (no PDB evidence: ?Erase@?$TArray@UTDllInfo@@@@QAEXPAUTDllInfo@@0@Z)

// FUNCTION: SHH 0x10c11760 (no PDB evidence: ??$Destroy@PAUTDllInfo@@@opt@@YAXPAUTDllInfo@@0@Z)

// FUNCTION: SHH 0x10c117c0 (no PDB evidence: ??$MoveOpt@PAUTDllInfo@@PAU1@@detail@opt@@YAXPAUTDllInfo@@00U?$IsPODTag@$0A@@01@@Z)

// FUNCTION: SHH 0x10c11890 (no PDB evidence: ??0?$TArray@UTFunctionInfo@@@@QAE@XZ)

// FUNCTION: SHH 0x10c11910 (no PDB evidence: ?OnHeapSwitch@?$TArray@UTFunctionInfo@@@@UAEXXZ)

// FUNCTION: SHH 0x10c11950 ?OnHeapReset@?$TArray@UTFunctionInfo@@@@UAEXXZ

// FUNCTION: SHH 0x10c11a70 ??1?$TArray@UTFunctionInfo@@@@UAE@XZ

// FUNCTION: SHH 0x10c11b80 (no PDB evidence: ??0?$TArray@UTDllInfo@@@@QAE@XZ)

// FUNCTION: SHH 0x10c11c00 (no PDB evidence: ?OnHeapSwitch@?$TArray@UTDllInfo@@@@UAEXXZ)

// FUNCTION: SHH 0x10c11c40 ?OnHeapReset@?$TArray@UTDllInfo@@@@UAEXXZ

// FUNCTION: SHH 0x10c11d50 ??1?$TArray@UTDllInfo@@@@UAE@XZ


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c11a30 ??_E?$TArray@UTFunctionInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c11d10 ??_G?$TArray@UTDllInfo@@@@UAEPAXI@Z
#ifndef _XBOX
void ReportCallStack() // FUNCTION: SHH 0x10c0f900
{
	CONTEXT context;
	RtlCaptureContext(&context);
	LoadAllMapFiles();
	Log(TErrorString("---------------------------------------------------------"));
	ImagehlpStackWalk(&context);
	Log(TErrorString("---------------------------------------------------------"));
}
#endif
