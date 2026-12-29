#ifdef _XBOX
#include <xtl.h>
#include <io.h>
#include <string.h>
#include "xmain.h"
#include "../../../StdGlobal/StdGlobalResource.h"
#include "StdContainerManager.h"
#include "../../eShellManager/gamemanager.h"
#include "StdMemory.h"
#include "StdFile.h"
#include "StdFileName.h"
#include "StdDynArray.hpp"
#include "../../../StdGlobal/StdGlobalParams.h"

// GLOBAL: SHH360 0x83602db4
TShellInterface* TShellInterface::s_Interface;
// GLOBAL: SHH360 0x835644a8
TShellImplementation* gShell;
// GLOBAL: SHH360 0x835657b8
TArray<TString> g_dPanic;
// GLOBAL: SHH360 0x835643a8
char logName[256];

static char launchData[1020];
static char launcherName[256];
static int baseMemory;
static bool logDisabled;
static TParameterList launchParameters;

bool TGameManager::Activate(bool active) // STUB: SHH360 0x82808db8 // The shared game manager flags have different linkage.
{
	if (active)
		m_flags &= ~GAME_MANAGEMENT_INACTIVE;
	else
		m_flags |= GAME_MANAGEMENT_INACTIVE;
	return true;
}
#include "StdMem_CallstackHelper.h"
#include "StdTrivialMemoryPool.h"



#include <xbdm.h>
#include <xonline.h>
#include "StdMem_Manager.h"
#include "StdThreadMgr.h"
#include "StdMem_util.h"

static char logFileName[] = "Message.log";
// GLOBAL: SHH360 0x8356429c
bool g_staticallyInitialized;
// GLOBAL: SHH360 0x835642a0
int g_language;

void Mem_SetArtificialCategory(const char* name, const char* displayName, TMemoryGroup group, unsigned int size, int count);
void TestExceptionHandler();






bool ShellDoesPlatformReboot() // FUNCTION: SHH360 0x82808f10
{
	return true;
}
void ShellDisplayQueuedWarnings() // FUNCTION: SHH360 0x82808f18
{
}

void GetLauncherName() // FUNCTION: SHH360 0x82809f18
{
	if (launcherName[0])
		return;




	TArray<TRefFile*> dFile;
	char spec[256];
	sprintf(spec, "%s*.xex", "game:\\");







	_finddata_t info;
	intptr_t handle = _findfirst(spec, &info);
	if (handle != -1)
	{
		do
		{
			if (info.attrib & _A_SUBDIR)
				continue;
			if (StrIStr(info.name, "launch"))
			{
				sprintf(launcherName, "%s", info.name);
				break;
			}
		}
		while (_findnext(handle, &info) == 0);
		_findclose(handle);
	}
}

void LogToDebugger(const char* lpszBuf) // FUNCTION: SHH360 0x82808f20
{


	char buffer[1024];
	int length = strlen(lpszBuf);

	if (length == 0)
		return;

	if (lpszBuf[length - 1] != '\n')
	{
		if (length > 900)
		{
			StrNCpy(buffer, lpszBuf, 900);
			buffer[900] = 0;
			StrCat(buffer, "[[[ Message truncated ]]]");
		}
		else
			sprintf(buffer, "%s\n", lpszBuf);
		lpszBuf = buffer;
	}

	OutputDebugString(lpszBuf);




}

void BootLauncher() // STUB: SHH360 0x8280a020 // Launcher name and launch data use different static bases.
{
	GetLauncherName();
	sprintf(launchData, "error");
	XSetLaunchData(launchData, sizeof(launchData));

	XLaunchNewImage(launcherName, 0);
}



int ShellQueryBaseMemory() // FUNCTION: SHH360 0x82808fe0
{
	return baseMemory;
}

bool ShellPasteToClipboard(const TString& text) // FUNCTION: SHH360 0x82808ff0
{
	return false;
}

void ShellSetFloatingPointState() // FUNCTION: SHH360 0x82808ff8
{
}

bool ShellGetMemory(int& allocated, int& available) // FUNCTION: SHH360 0x82809000
{
	MEMORYSTATUS status;
	GlobalMemoryStatus(&status);
	allocated = status.dwTotalPhys - status.dwAvailPhys;
	available = status.dwAvailPhys;
	return true;
}

void ShellSetTitle(const TString& title) // FUNCTION: SHH360 0x82809058
{
	Log(TString("Game is set to '%s'", *title));
}

const char* ShellGetAttractModeMoviePath() // FUNCTION: SHH360 0x828090f8
{
	return 0;
}









void RebootGameToLoadingScreen() // FUNCTION: SHH360 0x82809100
{
	if (!StrIStr(launchData, "loadparams:type;2"))
		StrCat(launchData, " loadparams:type;2");


	XLaunchNewImage("Slayer_r.xex", 0x10000);








}




void ShellRelaunch(const TString& parameters) // FUNCTION: SHH360 0x82809150
{












	IStandard->base.pIF->pStaticParams->executableName.Set("Slayer_r.xex");

	MEMORYSTATUS status;
	GlobalMemoryStatus(&status);
	Log(TString("CLOSING MAP: MEMORY USAGE: %4.1f MB\n\n", (status.dwTotalPhys - status.dwAvailPhys) / 1048576.0f));
	XSetLaunchData(const_cast<char*>(*parameters), parameters.Length());



	XLaunchNewImage(*IStandard->base.pIF->pStaticParams->executableName, 0);
}


void TShellImplementation::SetLogName(const TString& name, bool clear, bool disable) // STUB: SHH360 0x82809260 // Log name formatting differs in the generated string operations.
{
	StrCpy(logName, TFileName::GetRoot());

	StrCat(logName, logFileName);






	bool opened = false;
	bool mapped = false;



	FILE* file = fopen(logName, clear ? "w" : "a");
	if (!file)
	{
		if (DmMapDevkitDrive() == S_OK)
		{
			mapped = true;
			logName[0] = 'e';

			file = fopen(logName, clear ? "w" : "a");
		}
	}
	if (file)
	{
		MEMORYSTATUS status;
		GlobalMemoryStatus(&status);
		unsigned int allocated = status.dwTotalPhys - status.dwAvailPhys;

		fprintf(file, "[XBOX LOG] Clearing... Memory allocated : %d (%4.1f megs)\n\n", allocated, allocated / 1048576.0f);

		if (mapped)
		{
			fprintf(file, "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
			fprintf(file, "Running off disc, this log should exist on the Xbox DevKit in the Game Development Volume (DEVKIT:) drive, DEVKIT:\\message.log.\n");
			fprintf(file, "Running off hard drive, this log should exist on the Xbox DevKit in the Game Development Volume (DEVKIT:) drive, DEVKIT:\\shv\\message.log.\n");
			fprintf(file, "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n\n");
		}

		if (IStandard && IStandard->base.pIF && IStandard->base.pIF->pStaticParams)
		{
			fprintf(file, "[RELEASE] v%d.%d %s %s\n",
				IStandard->base.pIF->pStaticParams->version_major,
				IStandard->base.pIF->pStaticParams->version_minor,
				IStandard->base.pIF->pStaticParams->pVersion_SubString ? IStandard->base.pIF->pStaticParams->pVersion_SubString : "",
				IStandard->base.pIF->pStaticParams->pVersion_Name ? IStandard->base.pIF->pStaticParams->pVersion_Name : "(Unknown)");
		}
		else
		{
			fprintf(file, "No version info\n");
		}

		fprintf(file, logName);
		fclose(file);

		opened = true;
	}









	logDisabled = disable && !opened;
}

void ShellGetWindowRectangle(TRectangle& rect) // FUNCTION: SHH360 0x82809490
{
}

void* ShellGetWindowHandle() // FUNCTION: SHH360 0x82809498
{
	return 0;
}

void* ShellGetInstanceHandle() // FUNCTION: SHH360 0x828094a0
{
	return 0;
}

void ShellLog(const char* lpszBuf) // STUB: SHH360 0x828094a8 // The shared TStaticParams noLog offset differs.
{
	if (IStandard->base.pIF && IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->noLog)
		return;

	LogToDebugger(lpszBuf);

	if (logName[0] && !logDisabled)
	{
		FILE* file = fopen(logName, "a");
		if (file)
		{
			fprintf(file, "%s\n", lpszBuf);
			fclose(file);
		}
	}
}

void ShellUserMessageDone() // FUNCTION: SHH360 0x82809568
{ ShellLog("Shutting down\n"); }



void ShellWarning(TWarningCategory category, const char* lpszBuf) // STUB: SHH360 0x82809578 // The shared TStaticParams noLog offset differs.
{
	if (IStandard->base.pIF && IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->noLog)
		return;


	if (IStandard->base.pIF->pRes && IStandard->base.pIF->pRes->IsLoadComplete())
		return;





	ShellLog(*TString("<WARNING: %s> %s", WARNING_CATEGORY_NAMES[category], lpszBuf));
}

void ShellNetLog(const char* category, const char* log) // FUNCTION: SHH360 0x82809630
{

}

void ShellHandleBug(const char* lpszBuf, int nID, bool fTerminate) // FUNCTION: SHH360 0x8280a068
{

	ShellLog(*TString("<Bug> ID[%d]: %s", nID, lpszBuf));

	if (fTerminate)
		BootLauncher();
}


bool ShellAbort(const char* lpszBuf) // STUB: SHH360 0x82809638 // The version and noLog fields have different offsets in TStaticParams.
{
	char buffer[4096];
	char version[256];


	TTrivialMemoryPool::PushMemoryPool(0);



	if (IStandard->base.pIF && IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->noLog)
		IStandard->base.pIF->pStaticParams->noLog = logDisabled = false;


	if (IStandard && IStandard->base.pIF && IStandard->base.pIF->pStaticParams)
	{



		sprintf(version, "[RELEASE] v%d.%d %s %s",
			IStandard->base.pIF->pStaticParams->version_major,
			IStandard->base.pIF->pStaticParams->version_minor,
			IStandard->base.pIF->pStaticParams->pVersion_SubString ? IStandard->base.pIF->pStaticParams->pVersion_SubString : "",
			IStandard->base.pIF->pStaticParams->pVersion_Name ? IStandard->base.pIF->pStaticParams->pVersion_Name : "(Unknown)");
	}
	else
	{
		sprintf(version, "No version info");
	}



	sprintf(buffer, "-----------------------------------------\r\nABORTING build %s: %s", version, lpszBuf);

	IStandard->base.pLog(buffer);


	unsigned int aAddr[10];
	char szTemp[512];
	char szBuffer[1024];
	TStdMem_MapFileInterface::TStackEntry entries[10];

	TStdMem_CallstackHelper::Get().GetCurrentCallstackAddresses(aAddr, 10, 2);




	TStdMem_MapFileInterface::GetCallstackInfoForAddresses("d:\\slayer_r.map", aAddr, 10, entries);


	IStandard->base.pLog("----------------------------------------------------");
	IStandard->base.pLog("Retrieving and Logging callstack:");
	IStandard->base.pLog("----------------------------------------------------");

	for (unsigned int i = 0; i < 10; ++i)
	{
		sprintf(szTemp, "<0x%8x> %-30s [+%xh]", aAddr[i], entries[i].m_functionName, entries[i].m_addressOffset);
		sprintf(szBuffer, "%s %30s", szTemp, entries[i].m_moduleName);
		IStandard->base.pLog(szBuffer);
	}
	IStandard->base.pLog("----------------------------------------------------");




	IStandard->base.pIF->pRes->GenerateDummyLoadedFile();




	if (TExceptionHandler::IsDebuggerPresent())
	{
		__debugbreak();
	}
	else
	{
		TestExceptionHandler();
	}

	TTrivialMemoryPool::PopMemoryPool();



	return true;
}

TRectangle ShellGetWindowPlacement() // FUNCTION: SHH360 0x82809960
{

	TRectangle rect;
	ZeroMemory(&rect, sizeof(rect));
	return rect;
}

void ShellMessage(const TString& strMsg) // FUNCTION: SHH360 0x82809978
{
	LogToDebugger(*strMsg);

	ShellLog(*strMsg);
}

void ShellChangedResolution() // STUB: SHH360 0x828099b0 // The shared game manager flags have different linkage.
{
	TGameManager::Activate(true);
}

void ShellSetWindowSize(int lWidth, int lHeight) // FUNCTION: SHH360 0x828099c8
{
}

void ShellRestoreFocus() // FUNCTION: SHH360 0x828099d0
{
}

void ShellQuit() // FUNCTION: SHH360 0x8280a0d0
{
	GetLauncherName();


	char ld[1020];
	ZeroMemory(ld, sizeof(ld));

	StrCpy(ld, "root:");
	StrCat(ld, TFileName::GetRoot());










	ShellLog("Quitting the game manually...(quit call)");
	XSetLaunchData(ld, sizeof(ld));
	XLaunchNewImage(launcherName, 0);
}



void ShellGetDirectory(char* lpszDir, unsigned int ulDirType) // FUNCTION: SHH360 0x828099d8
{
}


void ShellSetLaunchParameterList(const TString& params) // FUNCTION: SHH360 0x82809cd8
{ launchParameters.Set(*params); }




void ShellAddPanicCondition(const TString& string) // FUNCTION: SHH360 0x8280a540
{ g_dPanic.Add(string); }




void Relaunch(const TString& Params) // FUNCTION: SHH360 0x82809cf0
{
	ShellSetLaunchParameterList(Params);
	ShellRelaunch(Params);
}


void ExecuteGame(bool showTitleScreen) // STUB: SHH360 0x82809d20 // Startup helper inlining and global offsets differ.
{
	int allocated, available;
	ShellGetMemory(allocated, available);







	Mem_PushCategory("Game Init", MEMORYGROUP_PROGRAMMING);
	StdFile::Init("");

	if (showTitleScreen)
		TFileName::InitRoot("d:\\", true);

	gShell = new TShellImplementation;

	IStandard->base.pIF = new TEInterface;

	IStandard->base.pIF->pShellInterface = gShell;

	TGameManager::Init(launchParameters.nParam, const_cast<const char**>(launchParameters.dParam));
	Mem_PopCategory("Game Init");

	TGameManager::Load(true, true);

	while (TGameManager::Frame())
	{
	}
	TGameManager::Unload(true);

	int current;
	ShellGetMemory(current, available);

	int lost = current - allocated;
	Log(TString("***** LOST MEMORY FROM REBOOT: %d bytes (%d kb) ******", lost, lost >> 10));

	Log(TString("=== Map closed ===\n\n\n\n"));








	char launch[100];
	sprintf(launch, "%s", "Slayer_r.xex");
	XLaunchNewImage(launch, 0x10000);

}




int main() // STUB: SHH360 0x8280a138 // The startup sequence still differs in global accesses and scheduling.
{



	XNetStartupParams params;
	ZeroMemory(&params, sizeof(params));
	params.cfgSizeOfStruct = sizeof(params);
	params.cfgFlags = XNET_STARTUP_BYPASS_SECURITY;



	XNetStartup(&params);
	XOnlineStartup();
	g_staticallyInitialized = true;










	MEMORYSTATUS status;
	GlobalMemoryStatus(&status);
	baseMemory = status.dwTotalPhys - status.dwAvailPhys;












	Mem_EnableDualHeapScheme();






	StdMem::MemSystemInit(status.dwAvailPhys - 4 * 1024 * 1024, false, 16);
	TStdContainerManager::CreateInstance();

	TThreadManager::Init();
	StdSystemMemTracker::Enable(true);



	GlobalMemoryStatus(&status);

	Mem_SetArtificialCategory("Uncat", "Uncategorized", MEMORYGROUP_UNCATEGORIZED, 0, 1);





	TSlayerDefaultExceptionHandler::InitDefaultExceptionHandler();







	TIF_BaseGlobal bg;



	bg.pLog = ShellLog;
	bg.pWarning = ShellWarning;
	bg.pNetLog = ShellNetLog;
	bg.pAbort = ShellAbort;
	bg.pRelaunch = Relaunch;
	StdInterfaceAssign(bg);
	StdInterfaceLock(true);







	bool titleSpecified = false;
	bool showTitleScreen;



	g_language = XGetLanguage();


	switch (g_language)
	{
	case XC_LANGUAGE_GERMAN:
		launchParameters.AddParam("language:german");
		break;
	case XC_LANGUAGE_FRENCH:
		launchParameters.AddParam("language:french");
		break;
	case XC_LANGUAGE_SPANISH:
		launchParameters.AddParam("language:spanish");
		break;
	case XC_LANGUAGE_ITALIAN:
		launchParameters.AddParam("language:italian");
		break;
	case XC_LANGUAGE_JAPANESE:
		launchParameters.AddParam("language:japanese");
		break;
	default:
		launchParameters.AddParam("language:english");
		break;
	}





	TString strArgs;

	TArray<TString> dArgs;
	bool haveArgs = false;

	if (XGetLaunchData(launchData, sizeof(launchData)) == ERROR_SUCCESS)
	{
		Log(TString("LaunchData=\"%s\"\n", launchData));

		strArgs.Set(launchData);
		haveArgs = true;
	}
	else
	{
		const char* commandLine = GetCommandLine();
		if (commandLine && strlen(commandLine))
		{
			strArgs.Set(commandLine);
			haveArgs = true;
		}
	}

	if (haveArgs == true)
	{
		strArgs.GetDelimited(dArgs, ' ', false);
		for (int i = 0; i < dArgs.Length(); ++i)
			launchParameters.AddParam(*dArgs[i]);
	}

	for (int i = 0; i < launchParameters.nParam; ++i)
	{
		if (strlen(launchParameters.dParam[i]) == 7 && !strnicmp(launchParameters.dParam[i], "title:", 6))
		{
			showTitleScreen = launchParameters.dParam[i][6] != '0';
			titleSpecified = true;
		}
	}

	if (!titleSpecified)
		showTitleScreen = true;






	ExecuteGame(showTitleScreen);



























































}



// FUNCTION: SHH360 0x82808d70 ??_ETEInterface@@UAAPAXI@Z
// FUNCTION: SHH360 0x828099e0 ??0TShellImplementation@@QAA@XZ
#endif
