#include "console.h"
#include "consolecommands.h"
#include "consolevariables.h"
#include "../../../../SrcCore/GCore/AIDebugCommands.h"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdTimer.h"
#include "../../ENet/networkimplement.h"
#include "../../eGraphics/system/RndDeviceManager.h"
#include "../../eGraphics/Helpers/RndFont.h"
#include <ctype.h>
#include <string.h>
#pragma intrinsic(strcpy, strlen)
void TConsoleInterface::OnMapUnload() // FUNCTION: SHH 0x10f59570 // FUNCTION: SHH360 0x829df948
{
}
#include <stdio.h>
// GLOBAL: SHH 0x11df4d64
TConsoleInterface* g_lpConsole;
// include: c:\slayer\PC\Slayer\standard
// cwd-x360: Slayer\Engine\eShellManager
// include-x360: ..\..\standard
#include "../gamemanager.h"
#include "../gameconstants.h"
#include "../../../Standard/StdTextReader.h"
#include "../../../StdGlobal/StdGlobalParams.h"
#include "../../../Standard/StdFile.h"
#include "../../../StdOS/PC/pcStdFile.h"
#include "../input/input.h"
#include "consoleascii.h"
#ifdef _XBOX
// The console's debug keyboard uses DirectInput scan codes on both platforms.
enum
{
	DIK_ESCAPE = 0x01, DIK_BACK = 0x0e, DIK_TAB = 0x0f,
	DIK_RETURN = 0x1c, DIK_LCONTROL = 0x1d, DIK_GRAVE = 0x29,
	DIK_LSHIFT = 0x2a, DIK_C = 0x2e, DIK_V = 0x2f, DIK_RSHIFT = 0x36,
	DIK_LMENU = 0x38, DIK_CAPITAL = 0x3a, DIK_RCONTROL = 0x9d, DIK_RMENU = 0xb8,
	DIK_HOME = 0xc7, DIK_UP = 0xc8, DIK_PRIOR = 0xc9, DIK_LEFT = 0xcb,
	DIK_RIGHT = 0xcd, DIK_END = 0xcf, DIK_DOWN = 0xd0, DIK_NEXT = 0xd1,
	DIK_INSERT = 0xd2, DIK_DELETE = 0xd3
};
#else
#include <dinput.h>
#endif
#include "../../eGraphics/Helpers/Rnd2DPrim.h"

// The PS3 symbols also record this overload alongside the two in StdString.h.
static inline bool EqualsI(const TString& str1, const char* str2)
{
	return StrICmp(*str1, str2) == 0;
}

#ifdef _XBOX
#define VARS_FILE_NAME "vars_xbox.cfg"
#define WINDOWS_FILE_NAME "windows_xbox360.cfg"
#else
#define VARS_FILE_NAME "vars_pc.cfg"
#define WINDOWS_FILE_NAME "windows_pc.cfg"
#endif








TConsoleInterface* CreateConsole() // FUNCTION: SHH 0x10f4c990 // FUNCTION: SHH360 0x829eb890
{
	TConsoleBase* pConsole = 0;
	pConsole = new TConsole;
	pConsole->Initialize();
	return pConsole;
}





void DestroyConsole(TConsoleInterface* pConsole) // FUNCTION: SHH 0x10f4ca30 // FUNCTION: SHH360 0x829df860
{
	delete static_cast<TConsole*>(pConsole);
}







int AlphaAscendingSortProc(const TString* lpString1, const TString* lpString2) // FUNCTION: SHH 0x10f4ca80 // FUNCTION: SHH360 0x829df890
{
	return StrICmp(**lpString1, **lpString2);
}







TConsoleBase::CommandFinalImpl::CommandFinalImpl() // FUNCTION: SHH 0x10f4cab0 // FUNCTION: SHH360 0x829e6938
{
}

TConsoleBase::CommandFinalImpl::~CommandFinalImpl() // FUNCTION: SHH 0x10f4cb30 // FUNCTION: SHH360 0x829e69c0
{
	m_Commands.ClearAndDelete();
}

void TConsoleBase::CommandFinalImpl::AddCommand(const char* const lpszName, TConsoleCommand* lpCommand) // FUNCTION: SHH 0x10f4cb90 // FUNCTION: SHH360 0x829e41e8
{
	if (!m_Commands.Find(lpszName))
	{
		m_Commands.Insert(lpszName, lpCommand);
	}
}



void TConsoleBase::CommandFinalImpl::AddCommand(const char* const lpszName, TConsoleCommand* lpCommand, const bool Overwrite, const bool DeleteOld) // FUNCTION: SHH 0x10f4cbd0 // FUNCTION: SHH360 0x829e4228
{
	if (Overwrite)
	{
		TConsoleCommand** lppCommand = 0;
		m_Commands.Find(lppCommand, lpszName);
		if (lppCommand)
		{
			TConsoleCommand* lpOld = *lppCommand;
			*lppCommand = lpCommand;
			if (DeleteOld && lpOld)
			{
				delete lpOld;
			}
		}
		else
		{
			m_Commands.Insert(lpszName, lpCommand);
		}
	}
	else if (!m_Commands.Find(lpszName))
	{
		m_Commands.Insert(lpszName, lpCommand);
	}
}






TConsoleCommand* TConsoleBase::CommandFinalImpl::Get(const char* const lpszName) // FUNCTION: SHH 0x10f4ccc0 // FUNCTION: SHH360 0x829e42d0
{
	return m_Commands.Find(lpszName);
}

void TConsoleBase::CommandFinalImpl::CreateCommands() // FUNCTION: SHH 0x10f4cce0 // FUNCTION: SHH360 0x829e42d8
{
	AddCommand("help", new TConsoleCommandHelp);
	AddCommand("listvars", new TConsoleCommandListVars);
	AddCommand("set", new TConsoleCommandSet);
	AddCommand("move_window", new TConsoleCommandMoveWindow);
	AddCommand("size_window", new TConsoleCommandSizeWindow);
	AddCommand("save_prefs", new TConsoleCommandSavePrefs);
	AddCommand("save_vars", new TConsoleCommandSaveVars);
	AddCommand("aidebugcmd", new TConsoleCommandAIDebug);
}



unsigned int TConsoleBase::CommandFinalImpl::Count() const // FUNCTION: SHH 0x10f4d040 // FUNCTION: SHH360 0x829df8b0
{
	return m_Commands.m_iSize;
}






TConsoleBase::VariableFinalImpl::VariableFinalImpl() // FUNCTION: SHH 0x10f4d060 // FUNCTION: SHH360 0x829e7728
{
}

TConsoleBase::VariableFinalImpl::~VariableFinalImpl() // FUNCTION: SHH 0x10f4d170 // FUNCTION: SHH360 0x829e77e8
{
	m_Variables.ClearAndDelete();
}


unsigned int TConsoleBase::VariableFinalImpl::Count() const // FUNCTION: SHH 0x10f4d1f0 // FUNCTION: SHH360 0x829df8c8
{
	return m_Variables.m_iSize;
}

const cvar* const TConsoleBase::VariableFinalImpl::Get(const char* const name) const // FUNCTION: SHH 0x10f4d210 // FUNCTION: SHH360 0x829e45a0
{
	return m_Variables.Find(name);
}

bool TConsoleBase::VariableFinalImpl::GetValue(const TString& name, TString* outValue) const // FUNCTION: SHH 0x10f4d230 // FUNCTION: SHH360 0x829e45a8
{
	const cvar* pVariable = m_Variables.Find(*name);
	if (pVariable)
	{
		pVariable->getstring(outValue);
		return true;
	}
	return false;
}


void TConsoleBase::VariableFinalImpl::SetDelayed(const char* const name, const char* const value, const bool addToUnprocessed) // FUNCTION: SHH 0x10f4d280 // FUNCTION: SHH360 0x829e4618
{
	cvar* variable = m_Variables.Find(name);
	if (variable)
	{
		variable->setstring(TString(value));
	}
	else
	{
		m_Unprocessed.Insert(name, TString(value));
	}
}
void TConsoleBase::VariableFinalImpl::Insert(const char* const name, cvar* value) // FUNCTION: SHH 0x10f4d330 // FUNCTION: SHH360 0x829e4698
{
	m_Variables.Insert(name, value);
}
bool TConsoleBase::VariableFinalImpl::Exists(const char* const name) const // FUNCTION: SHH 0x10f4d360 // FUNCTION: SHH360 0x829e46a0
{
	return m_Variables.Find(name) != 0;
}
void TConsoleBase::VariableFinalImpl::LateUpdate(const char* const name, cvar* variable) // FUNCTION: SHH 0x10f4d390 // FUNCTION: SHH360 0x829e6a08
{
	TString* str;
	if (m_Unprocessed.Find(str, name))
	{
		variable->setstring(*str);
		m_Unprocessed.Remove(name);
	}
}
void TConsoleBase::VariableFinalImpl::ReportUnprocessed() // FUNCTION: SHH 0x10f4d3e0 // FUNCTION: SHH360 0x829eb8f8
{
	TArray<const char*> names;
	m_Unprocessed.AccumulateNames(names);
	if (!names.IsEmpty())
	{
		TArray<TString> values;
		m_Unprocessed.AccumulateData(values);
		
		ASSERTMSG(names.Length()==values.Length(), "This really should not happen!  -KB-");
		Log(TString("You have %d initialization variables that couldn't be parsed:", names.Length()));
		for (int i = 0; i < names.Length(); ++i)
		{
			Log(TString("\t%s:%s", names[i], *values[i]));
		}
		m_Unprocessed.Clear();
	}
}

bool TConsoleBase::VariableFinalImpl::AddVariable(const char* const name, bool* varRef, const char* const description, void (*onchange)(void*), const bool pack) // FUNCTION: SHH 0x10f4d730 // FUNCTION: SHH360 0x829e7840
{
	if (Exists(name))
		return false;
	cvbool* variable = new cvbool(varRef);
	InitCvar(variable, name, description, onchange, pack);
	return true;
}
bool TConsoleBase::VariableFinalImpl::AddVariable(const char* const name, TString* varRef, const char* const description, void (*onchange)(void*), const bool pack) // FUNCTION: SHH 0x10f4d7f0 // FUNCTION: SHH360 0x829e78f0
{
	if (Exists(name))
		return false;
	cvstring* variable = new cvstring(varRef);
	InitCvar(variable, name, description, onchange, pack);
	return true;
}
bool TConsoleBase::VariableFinalImpl::AddVariable(const char* const name, float* varRef, const char* const description, void (*onchange)(void*), const bool pack, const float low, const float high) // FUNCTION: SHH 0x10f4d8b0 // FUNCTION: SHH360 0x829e79a0
{
	if (Exists(name))
		return false;
	cvfloat* variable = new cvfloat(varRef);
	InitCvar(variable, name, description, onchange, pack);
	variable->m_rMin = low;
	variable->m_rMax = high;
	return true;
}
bool TConsoleBase::VariableFinalImpl::AddVariable(const char* const name, int* varRef, const char* const description, void (*onchange)(void*), const bool pack, const int low, const int high) // FUNCTION: SHH 0x10f4d9b0 // FUNCTION: SHH360 0x829e7a98
{
	if (Exists(name))
		return false;
	cvint* variable = new cvint(varRef);
	InitCvar(variable, name, description, onchange, pack);
	variable->m_iMin = low;
	variable->m_iMax = high;
	return true;
}
bool TConsoleBase::VariableFinalImpl::AddVariable(const char* const name, TColor* varRef, const char* const description, void (*onchange)(void*), const bool pack) // FUNCTION: SHH 0x10f4daa0 // FUNCTION: SHH360 0x829e7b78
{
	if (Exists(name))
		return false;
	cvcolor* variable = new cvcolor(varRef);
	InitCvar(variable, name, description, onchange, pack);
	return true;
}
void TConsoleBase::VariableFinalImpl::InitCvar(cvar* variable, const char* const name, const char* const description, void (*onchange)(void*), const bool pack) // FUNCTION: SHH 0x10f4db60 // FUNCTION: SHH360 0x829e6a68
{
	variable->m_fPack = pack;
	variable->OnChange = onchange;
	LateUpdate(name, variable);
	Insert(name, variable);
}
void TConsoleBase::VariableFinalImpl::Initialize() // FUNCTION: SHH 0x10f4dba0 // FUNCTION: SHH360 0x829df8d0
{
	AddVariable("stepping", &static_cast<TConsoleBase*>(g_lpConsole)->m_iStepping, 0, 0, false, INT_MIN + 2, INT_MAX);
}






TConsoleBase::TConsoleBase() // FUNCTION: SHH 0x10f4dbe0 // FUNCTION: SHH360 0x829e2e10
	: m_iStepping(1), m_fInFile(false)
{
}
TConsoleBase::~TConsoleBase() // FUNCTION: SHH 0x10f4dc20 // FUNCTION: SHH360 0x829df950
{
}

void TConsoleBase::Initialize() // FUNCTION: SHH 0x10f4dc40 // FUNCTION: SHH360 0x829e46d0
{
	static_cast<CommandFinalImpl&>(Commands()).CreateCommands();
	static_cast<VariableFinalImpl&>(Variables()).Initialize();
}


void TConsoleBase::Shutdown() // FUNCTION: SHH 0x10f4dc80 // FUNCTION: SHH360 0x829e0260
{
}

void TConsoleBase::ExecLine(const char* lpszLine, bool fEcho) // FUNCTION: SHH 0x10f4dc90 // FUNCTION: SHH360 0x829e7c28
{
	TString strCmd;
	TArray<TString> dArgs;
	if (!lpszLine)
		return;
	strCmd.Set(lpszLine);
	strCmd.GetMultiDelimited(dArgs, 2, " \t", false);
	if (!dArgs.Length())
	{
		TArray<TString> dList;
		strCmd.GetMultiDelimited(dList, 2, ":=", false);
		if (dList.Length())
		{
			strCmd.Set("set %s", lpszLine);
			ExecLine(*strCmd, true);
		}
		return;
	}
	if (fEcho)
	{
		printf(TString("%s%s", "> ", lpszLine));
	}
	TConsoleCommand* lpCommand = Commands().Get(*dArgs[0]);
	if (!lpCommand)
	{
		char buffer[2048];
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		ASSERT(dArgs[0].Length() < 2000);
		StrCpy(buffer, *dArgs[0]);
		StrCat(buffer, ": invalid command");
		printf(buffer);
		return;
	}
	lpCommand->Execute(dArgs);
}


bool TConsoleBase::ExecFile(const char* lpszFile, const bool dvdErrorTest) // FUNCTION: SHH 0x10f4dfb0 // FUNCTION: SHH360 0x829e0268
{
	TString file("%s.cfg", lpszFile);
	TTextReaderParams params("", "", " \t", "#;");
	TTextReader reader(file, params);
	m_fInFile = true;
	char buffer[2048];
	for (int i = 0; i < (int)reader.nLines; ++i)
	{
		char* pStart = buffer;
		buffer[0] = 0;
		TTextReader::TTextLine* pLine = &reader.dLine[i];
		if (pLine->indexStringCount)
		{
			
			
			
			
			
			
			
			
			
			
			ASSERT((Slong)pStart - (Slong)buffer < 1024);
			StrCpy(pStart, reader.GetString(pLine->indexFirstString));
			pStart += StrLen(pStart);
			for (int j = 1; j < (int)pLine->indexStringCount; ++j)
			{
				ASSERT((Slong)pStart - (Slong)buffer < 1024);
				*pStart++ = ' ';
				StrCpy(pStart, reader.GetString(pLine->indexFirstString + j));
				pStart += StrLen(pStart);
			}
			ExecLine(buffer, false);
		}
	}
	m_fInFile = false; return true; }

void TConsoleBase::ScriptShutdown() // FUNCTION: SHH 0x10f4e270 // FUNCTION: SHH360 0x829e0420
{
	SavePreferences();
	SaveVariables();
}

void TConsoleBase::ReportUnprocessed() // FUNCTION: SHH 0x10f4e2a0 // The original-unit byte and referent check is pending. // FUNCTION: SHH360 0x829ebc00
{
	TGameManager::Constants().ReportUnprocessed();
	static_cast<VariableFinalImpl&>(Variables()).ReportUnprocessed();
}




void TConsoleBase::ParseCommandLine(const TArray<TString>& dArg) // FUNCTION: SHH 0x10f4e2d0 // STUB: SHH360 0x829e7f18
{
	TGameManager::ParseConstantParams(dArg);
	if (IStandard->base.pIF && IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->execParams.Length())
	{
		TString file;
		Dir_GetCurrent(file);
		file.Append(TString("\\%s", *IStandard->base.pIF->pStaticParams->execParams));
		void* pData;
		int length;
		if (!StdFile::ReadAll(*file, pData, length, 0x2000))
		{
			Warning(WARNING_Programming, TString("Couldn't open file '%s' for command-line parsing!", *IStandard->base.pIF->pStaticParams->execParams));
			return;
		}
		TArray<TString> dAdditionalArgs;
		char* pBuffer = new char[length + 1];
		MemCpy(pBuffer, pData, length);
		pBuffer[length] = 0;
		for (int i = 0; i < length; ++i)
		{
			if (pBuffer[i] == '\n' || pBuffer[i] == '\r')
			{
				pBuffer[i] = 0;
				break;
			}
		}
		TString str(pBuffer);
		str.GetDelimited(dAdditionalArgs, ' ', false);
		TGameManager::ParseConstantParams(dAdditionalArgs);
		delete[] pBuffer;
	}
}















void TConsoleBase::SaveVariables() // FUNCTION: SHH 0x10f4e5b0 // FUNCTION: SHH360 0x829e80e8
{
	TString strBuf;
	TArray<TString> dVars;
	TString strValue;
	int index;
	Variables().GetSortedList(&dVars);
	TFileName fileName(TString("%s%s", *m_relativeVarsPath, VARS_FILE_NAME), LOWERCASE);
	FILE* file = fopen(fileName.GetFullFilePath(), "w+");
	if (!file)
		return;
	for (index = 0; index < dVars.Length(); ++index)
	{
		const cvar* lpcv = Variables().Get(*dVars[index]);
		if (lpcv->m_fPack)
		{
			lpcv->getstring(&strValue);
			fprintf(file, "%s=%s\n", *dVars[index], *strValue);
		}
	}
	fclose(file); }























































































































void TConsoleBase::OnVariableChange(cvar* lpcv) // FUNCTION: SHH 0x10f4e820 // FUNCTION: SHH360 0x829e0470
{
	if (m_fInFile)
	{
		lpcv->m_fPack = true;
	}
}



void TConsoleBase::LoadVariables() // FUNCTION: SHH 0x10f4e840 // FUNCTION: SHH360 0x829e0488
{
	TTextReaderParams params(" :=", "", " \t", "#");
	params.bReturnSeparators = false;
	TFileName fileName(TString("%s%s", *m_relativeVarsPath, VARS_FILE_NAME), LOWERCASE);
	TTextReader reader(fileName, params);
	for (int i = 0; i < (int)reader.nStrings - 1; i += 2)
	{
		const char* lpszName = reader.GetString(i);
		const char* lpszVal = reader.GetString(i + 1);
		Variables().SetDelayed(lpszName, lpszVal, true);
	}
}


































































































void TConsoleBase::ReloadVariables() // FUNCTION: SHH 0x10f4e9e0 // FUNCTION: SHH360 0x829e05a8
{
}





































// GLOBAL: SHH 0x11df4d68
static bool done;

void FileCallback() // FUNCTION: SHH 0x10f4e9f0 // FUNCTION: SHH360 0x829e05b0
{
	done = true;
}

void TConsoleBase::SavePreferences() // FUNCTION: SHH 0x10f4ea00 // FUNCTION: SHH360 0x829e8300
{
	TString strBuf;
	TArray<TString> dPrefs;
	TFileName fileName(WINDOWS_FILE_NAME, LOWERCASE);
	FILE* fp = fopen(fileName.GetFullFilePath(), "w+");
	if (!fp)
		return;
	SaveWindowSettings(fp, GetConsoleWindow());
	for (int i = 0; i < static_cast<TConsole*>(this)->m_dWindows.Length(); ++i)
	{
		SaveWindowSettings(fp, static_cast<TConsole*>(this)->m_dWindows[i]);
	}
	fclose(fp);
}














void Vars_Sign() // FUNCTION: SHH 0x10f4ebc0 // FUNCTION: SHH360 0x829e05c0
{
}




























bool Vars_Verify() // FUNCTION: SHH 0x10f4ebd0 // FUNCTION: SHH360 0x829e05c8
{
	return true;
}























































void TConsole::CommandImpl::GetCommandStrings(TArray<TString>& outStrings) const // FUNCTION: SHH 0x10f4ece0 // FUNCTION: SHH360 0x829e8d88
{
	for (unsigned int i = 0; i < Count(); ++i)
	{

		TCommandNode* lpNode = m_Commands.m_rglpNodes[i];

		while (lpNode)
		{
			TString cmdHelp("%-18s", lpNode->m_lpszKey);
			const char* desc = lpNode->m_lpData->GetDescription();
			const TString& usage = *lpNode->m_lpData->GetUsage();
			if (desc)
				cmdHelp.Append(TString(" - %s", desc));
			if (!usage.IsEmpty())
				cmdHelp.Append(TString(" : %s", *usage));
			outStrings.Add(cmdHelp);
			lpNode = lpNode->m_lpNext;
		}
	}
}







void TConsole::CommandImpl::GetCompletions(TArray<TString>& outArray) const // FUNCTION: SHH 0x10f4eea0 // FUNCTION: SHH360 0x829e8f08
{
	outArray.Clear();
	TCommandNode* lpNode;
	for (int i = 0; i < m_Commands.m_iSize; ++i)
	{
		lpNode = m_Commands.m_rglpNodes[i];
		while (lpNode)
		{
			const char* testString = static_cast<TConsole*>(g_lpConsole)->m_szCmd;
			unsigned int length = strlen(testString);
			if (!StrNICmp(lpNode->m_lpszKey, testString, length))
			{
				TString str(lpNode->m_lpszKey);
				outArray.Add(str);
			}
			lpNode = lpNode->m_lpNext;
		}
	}

	if (outArray.Length())
		outArray.Sort(AlphaAscendingSortProc);
}






void TConsole::VariableImpl::GetList(TArray<TString>& outList) const // FUNCTION: SHH 0x10f4eff0 // FUNCTION: SHH360 0x829e9060
{
	outList.Reserve(Count());

	for (int i = 0, len = Count(); i < len; ++i)
	{
		for (const TVariableNode* walk = m_Variables.m_rglpNodes[i]; walk; walk = walk->m_lpNext)
		{
			TString varHelp("%-23s", walk->m_lpszKey);
			if (const char* type = walk->m_lpData->GetType())
				varHelp.Append(TString("%-10s", *TString("[%s]", type)));
			if (const char* desc = walk->m_lpData->m_description)
				varHelp.Append(TString(" - %s", desc));
			outList.Add(varHelp);
		}
	}
}

void TConsole::VariableImpl::GetByPattern(const char* const pattern, TArray<TString>& outList) // FUNCTION: SHH 0x10f4f1b0 // FUNCTION: SHH360 0x829e91c0
{
	for (unsigned int i = 0; i < Count(); ++i)
	{
		const TVariableNode* lpNode = m_Variables.m_rglpNodes[i];
		while (lpNode)
		{
			if (!StrNICmp(lpNode->m_lpszKey, pattern, StrLen(pattern)))
			{
				TString str(lpNode->m_lpszKey);
				outList.Add(str);
			}
			lpNode = lpNode->m_lpNext;
		}
	}
}


bool TConsole::VariableImpl::SetOrPrint(const char* const name, const char* const value) // FUNCTION: SHH 0x10f4f280 // FUNCTION: SHH360 0x829e4760
{
	cvar* lpVar = m_Variables.Find(name);
	if (!lpVar)
	{
		// The retail diagnostic passes the failed lookup result to the formatter.
		g_lpConsole->printf(TString("Variable \"%s\" not defined", lpVar));
		return false;
	}

	if (value)
	{
		lpVar->setstring(TString(value));
		return true;
	}

	TString strValue;
	lpVar->getstring(&strValue);
	g_lpConsole->printf(TString("%s = %s", name, *strValue));
	return true;
}

void TConsole::VariableImpl::GetSortedList(TArray<TString>* lpdVariables) const // FUNCTION: SHH 0x10f4f3f0 // FUNCTION: SHH360 0x829e9280
{
	const TVariableNode* lpNode;
	for (int i = 0; i < m_Variables.TableSize(); ++i)
	{
		lpNode = m_Variables[i];
		while (lpNode)
		{
			{
				TString str(lpNode->m_lpszKey);
				lpdVariables->Add(str);
			}
			lpNode = lpNode->m_lpNext;
		}
	}
	lpdVariables->Sort(AlphaAscendingSortProc);
}






























TConsole::TConsole() // FUNCTION: SHH 0x10f4f4f0 // FUNCTION: SHH360 0x829e9408
	: TConsoleWindow("Console", 0, DBGWFLAG_SIZE_INTERACTIVE, 0, false, false),
	  m_lpszBuf(0), m_iBufLen(0), m_iCurMatch(0), m_lpszStart(0), m_iHiStart(0), m_iHiEnd(0),
	  m_iTotalLines(0), m_iLinesPerPage(0), m_lpszPos(0), m_fOverwrite(false), m_fCompleting(false),
	  m_iHistOffset(0), m_lpMoving(0), m_movingWindowTimer(0), m_fDrawCursor(true), m_ulLastBlinkTime(0),
	  m_lpSizing(0), m_iCmdIndex(0), m_lpszPrintBuf(0), m_iPrintBufLen(0), m_fMini(false), m_printfCount(0)
{
	m_strName.Set("Console");
	g_lpConsole = this;
	m_vTextExtent.x = 0.1f;
	m_vTextExtent.y = 0.1f;
	m_vExtent.x = 1280.0f;
	m_vExtent.y = 720.0f;
	m_vOffset.x = 0.0f;
	m_vOffset.y = 0.0f;
	m_vScale.x = 0.53333336f;
	m_vScale.y = 0.5f;
	MemSet(m_szCmd, 0, sizeof(m_szCmd));
	strcpy(m_szPrompt, "> ");
	m_lpszPos = m_szCmd;
	m_lpszDraw = m_szCmd;
	m_lpDisplay = new TConsoleDebugDisplay;
	m_iPrintBufLen = sizeof(m_szCmd);
	m_lpszPrintBuf = new char[m_iPrintBufLen];
	m_printfTimer = 0;
}




















TConsole::~TConsole() // FUNCTION: SHH 0x10f4f920 // FUNCTION: SHH360 0x829e8580
{
	ClearAndDelete(m_dWindows);
	delete[] m_lpszPrintBuf;
}




void TConsole::Shutdown() // FUNCTION: SHH 0x10f4faa0 // FUNCTION: SHH360 0x829e8800
{
	ClearAndDelete(m_dWindows);
	TConsoleBase::Shutdown();
}




void TConsole::BestFitWindow(TConsoleWindow* lpWindow, const TVector2& vCanvasOffset, const TVector2& vCanvasExtent) // FUNCTION: SHH 0x10f4fad0 // FUNCTION: SHH360 0x829e05d0
{

	TVector2 vOffset, vExtent;


	vOffset = lpWindow->GetOffset();
	vExtent = lpWindow->GetExtent();


	if (vExtent.y > vCanvasExtent.y)
		vExtent.y = vCanvasExtent.y;
	if (vExtent.x > vCanvasExtent.x)
		vExtent.x = vCanvasExtent.x;


	if (vOffset.x + vExtent.x > float(vCanvasOffset.x + vCanvasExtent.x) || vOffset.x < vCanvasOffset.x)
		vOffset.x = vCanvasOffset.x;
	if (vOffset.y + vExtent.y > float(vCanvasOffset.y + vCanvasExtent.y) || vOffset.y < vCanvasOffset.y)
		vOffset.y = vCanvasOffset.y;

	lpWindow->SetOffset(int(vOffset.x), int(vOffset.y));
	lpWindow->SetExtent(int(vExtent.x), int(vExtent.y));

}

void TConsole::BestFitWindows() // FUNCTION: SHH 0x10f4fc20 // STUB: SHH360 0x829e4888
{






	TVector2 vCanvasExtent;
	TVector2 vCanvasOffset(0.0f, 0.0f);


	TRndDeviceManager::GetCanvasResolution(vCanvasExtent.x, vCanvasExtent.y, 0);

	vCanvasOffset.x = float(vCanvasExtent.x * double(0.075f));
	vCanvasOffset.y = float(vCanvasExtent.y * double(0.075f));
	vCanvasExtent.x = float(vCanvasExtent.x * double(0.925f));
	vCanvasExtent.y = float(vCanvasExtent.y * double(0.925f));
	SetExtent(int(vCanvasExtent.x), int(vCanvasExtent.y * double(0.6f)));

	SetOffset(0, int(double(vCanvasExtent.y) - m_vExtent.y));

	BestFitWindow(this, vCanvasOffset, vCanvasExtent);

	for (int i = 0; i < m_dWindows.Length(); ++i)
		BestFitWindow(m_dWindows[i], vCanvasOffset, vCanvasExtent);

}

void TConsole::OnMapUnload() // FUNCTION: SHH 0x10f4fd60 // FUNCTION: SHH360 0x829e8808
{
	TConsoleWindow* lpWindow;
	for (int i = 0; i < m_dWindows.Length(); ++i)
	{
		lpWindow = m_dWindows[i];
		if (lpWindow && lpWindow->m_lpDisplay)
		{
			lpWindow->m_lpDisplay->OnMapUnload();
		}
	}
	m_iCmdIndex = 0;
	m_dHistory.Reset();
}

void TConsole::ScriptStartup() // FUNCTION: SHH 0x10f4fdf0 // STUB: SHH360 0x829e9768
{
	BestFitWindows();
	LoadPreferences();
	float width, height;
	TRndDeviceManager::GetCanvasResolution(width, height, 0);
	m_vOffset.x = float(int(width * double(0.075f)));
	m_vOffset.y = float(int(height * double(0.075f)));
	m_vExtent.x = float(int(width * double(0.85f)));
	m_vExtent.y = float(int(height * double(0.85f)));
}









bool TConsole::GetActive() // FUNCTION: SHH 0x10f4fea0 // FUNCTION: SHH360 0x829e0718
{
	return GetVisible();
}

bool TConsole::GetMini() // FUNCTION: SHH 0x10f4fec0 // FUNCTION: SHH360 0x829e0730
{
	return m_fMini;
}

void TConsole::SetActive(bool fActive, bool bMini) // FUNCTION: SHH 0x10f4fee0 // FUNCTION: SHH360 0x829e0738
{
	if (!m_lpSizing && !m_lpMoving)
	{
		m_fMini = bMini;
		SetVisible(fActive);
	}
}

void TConsole::SetExtent(int w, int h) // FUNCTION: SHH 0x10f4ff30 // FUNCTION: SHH360 0x829ec040
{
	TConsoleWindow::SetExtent(w, h);
	TRectangle rc;
	GetClientRect(&rc);
	for (int i = 0; i < m_dWraps.Length(); ++i)
	{
		m_dWraps[i].SetWidth(int(rc.width));
	}
	m_iHistOffset = 0;
	GetMeasures();
}









void TConsole::GetMeasures() // FUNCTION: SHH 0x10f50020 // FUNCTION: SHH360 0x829e4a18
{
	TRectangle rc;
	GetClientRect(&rc);
	m_vTextExtent.x = TRndFont::GetASCIIStringWidth(0, " ", m_vScale.x);
	m_vTextExtent.y = TRndFont::GetHeight(0, m_vScale.y);
	m_iTotalLines = 0;
	for (int i = 0; i < m_dWraps.Length(); ++i)
	{
		m_iTotalLines += m_dWraps[i].m_dInfo.Length();
	}
	m_iLinesPerPage = int((rc.height - m_vTextExtent.y * 3.0f) / m_vTextExtent.y);
}









void TConsole::SetPreferences(const TArray<TString>& dPrefs) // FUNCTION: SHH 0x10f50130 // FUNCTION: SHH360 0x829e4b40
{
	TConsoleWindow* lpWindow = 0;
	if (dPrefs.Length() < 7)
		return;
	TVector2 vOffset;
	vOffset.x = static_cast<float>(dPrefs[1].ToInt());
	vOffset.y = static_cast<float>(dPrefs[2].ToInt());
	TVector2 vExtent;
	vExtent.x = static_cast<float>(dPrefs[3].ToInt());
	vExtent.y = static_cast<float>(dPrefs[4].ToInt());
	bool fVisible = dPrefs[5].ToInt() != 0;
	unsigned int ulDocking = dPrefs[6].ToInt();
	if (EqualsI(dPrefs[0], "console"))
	{
		lpWindow = this;
		fVisible = lpWindow->GetVisible();
	}
	else
	{
		for (int i = 0; i < m_dWindows.Length(); ++i)
		{
			if (EqualsI(dPrefs[0], m_dWindows[i]->m_strName))
			{
				lpWindow = m_dWindows[i];
				break;
			}
		}
		if (!lpWindow)
			return;
	}
	lpWindow->SetVisible(fVisible);
	lpWindow->SetOffset(static_cast<int>(vOffset.x), static_cast<int>(vOffset.y));
	lpWindow->SetExtent(static_cast<int>(vExtent.x), static_cast<int>(vExtent.y));
	lpWindow->SetDocking(0);
	lpWindow->SetDocking(ulDocking);
}














void TConsole::LoadPreferences() // FUNCTION: SHH 0x10f50360 // FUNCTION: SHH360 0x829e8950
{
	TArray<TString> dPrefs;
	TTextReader reader(WINDOWS_FILE_NAME, TTextReaderParams("", "", " \t", "#"));
	for (unsigned int i = 0; i < reader.nStrings; ++i)
	{
		TString entry(reader.GetString(i));
		if (!StrNCmp(*entry, "CollisionTrees", StrLen("CollisionTrees")))
			continue;
		dPrefs.Clear();
		entry.GetDelimited(dPrefs, ',', true);
		SetPreferences(dPrefs);
	}
}





void TConsole::SaveWindowSettings(_iobuf* fp, TConsoleWindow* lpCanvas) // FUNCTION: SHH 0x10f50510 // FUNCTION: SHH360 0x829e0770
{








	unsigned int ulDocking = 0;
	if (lpCanvas->m_lpDisplay)
		ulDocking = lpCanvas->m_ulFlags & 0x3c0;




	const char* pszName = lpCanvas->m_strName.GetBufPtr();









	fprintf(fp, "%s,%.0f,%.0f,%.0f,%.0f,%d,%d\n", pszName, lpCanvas->GetOffset().x, lpCanvas->GetOffset().y, lpCanvas->GetExtent().x, lpCanvas->GetExtent().y, lpCanvas->GetVisible(), ulDocking);

}




void TConsole::DoCopy() // FUNCTION: SHH 0x10f505e0 // Verify the clipboard text selection and formatter call. // FUNCTION: SHH360 0x829e0888
{


	if (m_iHiEnd)
	{
		char cSaved = m_szCmd[m_iHiEnd];
		m_szCmd[m_iHiEnd] = '\0';
		m_strClipboard.Set(&m_szCmd[m_iHiStart]);
		m_szCmd[m_iHiEnd] = cSaved;
	}
}

void TConsole::DoPaste() // FUNCTION: SHH 0x10f50660 // FUNCTION: SHH360 0x829e08f8
{
	TString strCmd;

	if (m_strClipboard.IsEmpty())
	{
		return;
	}



	if (strlen(m_szCmd) + m_strClipboard.Length() - (m_iHiEnd - m_iHiStart) >= sizeof(m_szCmd))
	{
		return;
	}


	if (m_iHiEnd)
	{

		m_szCmd[m_iHiStart] = '\0';
		strCmd.Set("%s%s%s", m_szCmd, m_strClipboard.GetBufPtr(), m_szCmd + m_iHiEnd);

		strcpy(m_szCmd, strCmd.GetBufPtr());

		m_lpszPos = m_szCmd + m_iHiStart + m_strClipboard.Length();
		m_iHiStart = 0;
		m_iHiEnd = 0;
	}
	else
	{
		char c = *m_lpszPos;

		*m_lpszPos = '\0';
		strCmd.Set("%s%s%c%s", m_szCmd, m_strClipboard.GetBufPtr(), c, m_lpszPos + 1);
		strcpy(m_szCmd, strCmd.GetBufPtr());
		m_lpszPos += m_strClipboard.Length();
	}
}


void TConsole::ProcessInput() // FUNCTION: SHH 0x10f50920 // FUNCTION: SHH360 0x829e9888
{
	unsigned char* lpcKeys;
	TVector2 vOffset;
	TVector2 vExtent;
	TRectangle rect;
	char c;
	unsigned int ulKeys = IStandard->base.pIF->Input()->GetDebugKeys(&lpcKeys);

	if (ulKeys)
	{
		m_fDrawCursor = true;
		m_ulLastBlinkTime = TTimerManager::GetClocks();
	}

	bool bAltPressed = IStandard->base.pIF->Input()->DebugKeyState(DIK_LMENU) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RMENU);
	bool bCtrlPressed = IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL); // R36: never read; the cases test the keys again.

	for (; ulKeys > 0; ulKeys--, lpcKeys++)
	{
		// Modifier keys and the console toggle are never typed.
		switch (*lpcKeys)
		{
		case DIK_LCONTROL:
		case DIK_RCONTROL:
		case DIK_LSHIFT:
		case DIK_RSHIFT:
		case DIK_GRAVE:

			continue;
		}

		// A window being moved or sized takes the arrow keys.
		if (m_lpMoving || m_lpSizing)
		{
			switch (*lpcKeys)
			{
			case DIK_ESCAPE:
			case DIK_RETURN:
				// R36: while the moving timer runs, the key falls through to DIK_UP.
				if (!m_movingWindowTimer)
				{
					m_lpMoving = 0;
					m_lpSizing = 0;
					TConsoleBase::SavePreferences();
					break;
				}

			case DIK_UP:

				if (m_lpMoving)
				{
					vOffset = m_lpMoving->GetOffset();

					if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
					{
						m_lpMoving->SetDocking(DBGWFLAG_DOCK_TOP);
						break;
					}
					else
					{
						m_lpMoving->SetDocking(0);
						vOffset.y -= m_iStepping;
						if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
						{
							vOffset.y -= m_iStepping * 4;
						}
					}

					m_lpMoving->SetOffset(int(vOffset.x), int(vOffset.y));
					break;
				}

				if (m_lpSizing)
				{
					vExtent = m_lpSizing->GetExtent();
					vExtent.y -= m_iStepping;

					m_lpSizing->SetExtent(int(vExtent.x), int(vExtent.y));
					break;
				}
				break;

			case DIK_DOWN:

				if (m_lpMoving)
				{
					vOffset = m_lpMoving->GetOffset();

					if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
					{
						m_lpMoving->SetDocking(DBGWFLAG_DOCK_BOTTOM);
						break;
					}
					else
					{
						m_lpMoving->SetDocking(0);
						vOffset.y += m_iStepping;
						if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
						{
							vOffset.y += m_iStepping * 4;
						}
					}


					m_lpMoving->SetOffset(int(vOffset.x), int(vOffset.y));
					break;
				}

				if (m_lpSizing)
				{
					vExtent = m_lpSizing->GetExtent();
					vExtent.y += m_iStepping;

					m_lpSizing->SetExtent(int(vExtent.x), int(vExtent.y));
					break;
				}
				break;

			case DIK_LEFT:

				if (m_lpMoving)
				{
					vOffset = m_lpMoving->GetOffset();

					if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
					{
						m_lpMoving->SetDocking(DBGWFLAG_DOCK_LEFT);
						break;
					}
					else
					{
						m_lpMoving->SetDocking(0);
						vOffset.x -= m_iStepping;
						if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
						{
							vOffset.x -= m_iStepping * 4;
						}
					}


					m_lpMoving->SetOffset(int(vOffset.x), int(vOffset.y));
					break;
				}

				if (m_lpSizing)
				{
					vExtent = m_lpSizing->GetExtent();
					vExtent.x -= m_iStepping;

					m_lpSizing->SetExtent(int(vExtent.x), int(vExtent.y));
					break;
				}
				break;

			case DIK_RIGHT:

				if (m_lpMoving)
				{
					vOffset = m_lpMoving->GetOffset();

					if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
					{
						m_lpMoving->SetDocking(DBGWFLAG_DOCK_RIGHT);
						break;
					}
					else
					{
						m_lpMoving->SetDocking(0);
						vOffset.x += m_iStepping;
						if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
						{
							vOffset.x += m_iStepping * 4;
						}
					}


					m_lpMoving->SetOffset(int(vOffset.x), int(vOffset.y));
					break;
				}

				if (m_lpSizing)
				{
					vExtent = m_lpSizing->GetExtent();
					vExtent.x += m_iStepping;

					m_lpSizing->SetExtent(int(vExtent.x), int(vExtent.y));
					break;
				}
				break;
			}

			continue;
		}

		// Any key but TAB ends a completion cycle.
		if (*lpcKeys != DIK_TAB)
		{
			m_fCompleting = false;
		}


		switch (*lpcKeys)
		{
		case DIK_ESCAPE:

			m_iHiStart = 0;
			m_iHiEnd = 0;

			MemSet(m_szCmd, 0, sizeof(m_szCmd));
			m_lpszPos = m_szCmd;
			break;

		case DIK_HOME:

			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
			{
				m_iHistOffset = m_iTotalLines - m_iLinesPerPage + 1;
				break;
			}
			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
			{
				if (!m_iHiEnd)
					m_iHiEnd = m_lpszPos - m_szCmd;
				m_iHiStart = 0;
			}
			else
			{
				m_iHiStart = 0;
				m_iHiEnd = 0;
			}

			m_lpszPos = m_szCmd;
			break;

		case DIK_END:

			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
			{
				m_iHistOffset = 0;
				break;
			}
			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
			{
				if (!m_iHiStart)
					m_iHiStart = m_lpszPos - m_szCmd;
				m_iHiEnd = strlen(m_szCmd);
			}
			else
			{
				m_iHiStart = 0;
				m_iHiEnd = 0;
			}

			m_lpszPos = m_szCmd + strlen(m_szCmd);
			break;

		case DIK_PRIOR:

			m_iHistOffset += m_iLinesPerPage;

			if (m_iHistOffset > m_iTotalLines - m_iLinesPerPage + 1)
			{
				m_iHistOffset = m_iTotalLines - m_iLinesPerPage + 1;
			}
			if (m_iLinesPerPage >= m_iTotalLines)
			{
				m_iHistOffset = 0;
			}
			break;

		case DIK_NEXT:

			m_iHistOffset -= m_iLinesPerPage;

			if (m_iHistOffset < 0)
				m_iHistOffset = 0;
			break;

		case DIK_UP:

			m_iHiStart = 0;
			m_iHiEnd = 0;

			m_iCmdIndex--;

			if (m_iCmdIndex < 0)
			{
				m_iCmdIndex = 0;
			}
			else
			{
				strcpy(m_szCmd, m_dHistory[m_iCmdIndex].GetBufPtr());
				m_lpszPos = m_szCmd + strlen(m_szCmd);
			}
			break;

		case DIK_DOWN:

			m_iHiStart = 0;
			m_iHiEnd = 0;

			m_iCmdIndex++;

			if (m_iCmdIndex >= m_dHistory.Length())
			{
				m_iCmdIndex = m_dHistory.Length();
				MemSet(m_szCmd, 0, sizeof(m_szCmd));
				m_lpszPos = m_szCmd;
			}
			else
			{
				strcpy(m_szCmd, m_dHistory[m_iCmdIndex].GetBufPtr());
				m_lpszPos = m_szCmd + strlen(m_szCmd);
			}
			break;

		case DIK_LEFT:

			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
			{
				if (m_iHiEnd)
				{
					if (&m_szCmd[m_iHiEnd] == m_lpszPos)
						m_iHiEnd--;
					else
						m_iHiStart--;

					if (m_iHiEnd < 0)
					{
						m_iHiEnd = 0;
					}
					if (m_iHiStart < 0)
					{
						m_iHiStart = 0;
					}
					if (m_iHiStart == m_iHiEnd)
					{
						m_iHiStart = 0;
						m_iHiEnd = 0;
					}
				}
				else if (m_lpszPos > m_szCmd)
				{
					m_iHiEnd = m_lpszPos - m_szCmd;
					m_iHiStart = m_iHiEnd - 1;
				}
			}
			else
			{
				m_iHiEnd = 0;
				m_iHiStart = 0;
			}

			if (m_lpszPos > m_szCmd)
			{
				m_lpszPos--;
			}
			break;

		case DIK_RIGHT:

			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
			{
				int iLen = strlen(m_szCmd);

				if (m_iHiEnd)
				{
					if (&m_szCmd[m_iHiEnd] == m_lpszPos)
						m_iHiEnd++;
					else
						m_iHiStart++;

					if (m_iHiEnd > iLen)
					{
						m_iHiEnd = iLen;
					}
					if (m_iHiStart > iLen)
					{
						m_iHiStart = iLen;
					}
					if (m_iHiStart == m_iHiEnd)
					{
						m_iHiStart = 0;
						m_iHiEnd = 0;
					}
				}

				else if (*m_lpszPos)
				{
					m_iHiStart = m_lpszPos - m_szCmd;
					m_iHiEnd = m_iHiStart + 1;
				}
			}
			else
			{
				m_iHiEnd = 0;
				m_iHiStart = 0;
			}

			if (*m_lpszPos)
			{
				m_lpszPos++;
			}
			break;

		case DIK_BACK:

			if (m_iHiEnd)
			{


				char* lpszDst = &m_szCmd[m_iHiStart];
				char* lpszSrc = &m_szCmd[m_iHiEnd];

				while (*lpszSrc)
				{
					*lpszDst++ = *lpszSrc++;
				}

				*lpszDst = '\0';


				m_lpszPos = &m_szCmd[m_iHiStart];


				m_iHiStart = 0;
				m_iHiEnd = 0;
			}
			else if (m_lpszPos > m_szCmd)
			{


				char* lpszTmp = m_lpszPos;

				do
				{

					lpszTmp[-1] = *lpszTmp;
					lpszTmp++;
				} while (*lpszTmp);


				lpszTmp[-1] = '\0';


				m_lpszPos--;

				if (m_lpszDraw > m_szCmd)
					m_lpszDraw--;
			}
			break;

		case DIK_DELETE:

			if (m_iHiEnd)
			{


				char* lpszDst = &m_szCmd[m_iHiStart];
				char* lpszSrc = &m_szCmd[m_iHiEnd];

				while (*lpszSrc)
				{
					*lpszDst++ = *lpszSrc++;
				}

				*lpszDst = '\0';


				m_lpszPos = &m_szCmd[m_iHiStart];


				m_iHiStart = 0;
				m_iHiEnd = 0;
			}
			else if (m_lpszPos)
			{


				char* lpszTmp = m_lpszPos;

				do
				{

					*lpszTmp = lpszTmp[1];
					lpszTmp++;
				} while (*lpszTmp);

				if (m_lpszDraw > m_szCmd)
					m_lpszDraw--;
			}
			break;

		case DIK_RETURN:

			m_iHiStart = 0;
			m_iHiEnd = 0;


			if (*m_szCmd)
			{

				m_dHistory.Add(m_szCmd);
				m_iCmdIndex = m_dHistory.Length();

				ExecLine(m_szCmd, true);
				MemSet(m_szCmd, 0, sizeof(m_szCmd));
				m_lpszPos = m_szCmd;
			}
			break;

		case DIK_INSERT:

			m_fOverwrite = !m_fOverwrite;
			break;

		case DIK_TAB:

			if (bAltPressed)
				break;


			m_iHiStart = 0;
			m_iHiEnd = 0;

			if (!m_fCompleting)
			{
				m_iCurMatch = -1;
				m_dMatches.Clear();


				m_lpszStart = strchr(m_szCmd, ' ');

				if (!m_lpszStart)
				{
					m_lpszStart = m_szCmd;
					m_Commands.GetCompletions(m_dMatches);
				}
				else if (!strchr(m_lpszStart + 1, ' '))
				{


					*m_lpszStart = '\0';
					TConsoleCommand* lpCommand = m_Commands.Get(m_szCmd);
					*m_lpszStart = ' ';

					if (lpCommand)
					{
						m_lpszStart++;
						lpCommand->GetCompletions(m_lpszStart, &m_dMatches);
					}
				}
				else
				{
					break;
				}

				m_fCompleting = true;
			}


			if (m_dMatches.Length())
			{
				if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
				{
					m_iCurMatch--;

					if (m_iCurMatch < 0)
					{
						m_iCurMatch = m_dMatches.Length() - 1;
					}
				}
				else
				{
					m_iCurMatch = (m_iCurMatch + 1) % m_dMatches.Length();
				}


				strcpy(m_lpszStart, m_dMatches[m_iCurMatch].GetBufPtr());
			}

			m_lpszPos = m_szCmd + strlen(m_szCmd);
			// R36: no break; TAB falls through to the default key handling.

		default:



			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
			{
				if (*lpcKeys == DIK_C)
				{
					DoCopy();
					break;
				}
				if (*lpcKeys == DIK_V)
				{
					DoPaste();
					break;
				}
				break;
			}

			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_CAPITAL))
			{
				c = g_rgcASCII_Shifted[*lpcKeys];
			}
			else
			{
				c = g_rgcASCII[*lpcKeys];
			}

			if (c)
			{
				if (m_iHiEnd)
				{


					char* lpszDst = &m_szCmd[m_iHiStart];
					char* lpszSrc = &m_szCmd[m_iHiEnd];
					*lpszDst++ = c;

					while (*lpszSrc)
					{
						*lpszDst++ = *lpszSrc++;
					}

					*lpszDst = '\0';


					m_lpszPos = &m_szCmd[m_iHiStart + 1];


					m_iHiStart = 0;
					m_iHiEnd = 0;

					break;
				}

				if (*m_lpszPos && m_fOverwrite)
				{
					*m_lpszPos++ = c;
				}

				else if (strlen(m_szCmd) < sizeof(m_szCmd))
				{
					char d;
					char* lpszTmp;

					lpszTmp = m_lpszPos;

					do
					{

						d = *lpszTmp;
						*lpszTmp = c;
						c = d;
						lpszTmp++;
					} while (c);


					*lpszTmp = '\0';


					m_lpszPos++;
				}
			}



			break;
		}
	}
	GetClientRect(&rect);

	// Scroll the command line so the cursor stays visible.
	if (m_lpszPos < m_lpszDraw)
	{
		m_lpszDraw = m_lpszPos;
	}
	else if (m_lpszPos != m_lpszDraw)
	{




		int iDiff = m_lpszPos - m_lpszDraw;
		float rWidth = rect.width;
		rWidth -= TRndFont::GetASCIIStringWidth(0, m_szPrompt, m_vScale.x);
		int iNumChars = int(rWidth / m_vTextExtent.x);

		if (iDiff >= iNumChars)
		{
			m_lpszDraw += iDiff - iNumChars;
		}
	}
}

void TConsole::RenderPrompt(TRectangle rcArea) // FUNCTION: SHH 0x10f53cf0 // FUNCTION: SHH360 0x829e2ec0
{
	TVector2 vPos(rcArea.x, rcArea.y + rcArea.height - m_vTextExtent.y);
	TRectangle rect = rcArea;
	rect.x = static_cast<float>(static_cast<int>(vPos.x));
	rect.y = static_cast<float>(static_cast<int>(vPos.y));
	rect.height = static_cast<float>(static_cast<int>(TRndFont::GetHeight(0, m_vScale.y)));
	TRnd2DPrim::Rectangle(rect, true, TColor(TRGBA(0.5f, 0.0f, 0.0f, 0.0f)), true, 0.0f, false, -1);
	TRnd2DPrim::Rectangle(rect, false, TColor(TRGBA(0.5f, 1.0f, 1.0f, 1.0f)), true, 0.0f, false, -1);
	TRndFont::DrawASCIIString(rcArea.x, rcArea.y + rcArea.height - m_vTextExtent.y, m_szPrompt, TColor(TRGBA(1.0f, 1.0f, 1.0f, 0.0f)), m_vScale.x, m_vScale.y, -1, -1);
}









void TConsole::RenderCommand(TRectangle rcArea) // FUNCTION: SHH 0x10f53f10 // FUNCTION: SHH360 0x829e4f98
{

	// R36: The original enlarges a copy of the client rectangle and leaves it unused.


	TRectangle bg = rcArea;
	bg.x -= 20.0;
	bg.y -= 20.0;
	bg.width += 20.0;
	bg.height += 20.0;

	RenderPrompt(rcArea);
	int iPromptWidth = int(TRndFont::GetASCIIStringWidth(0, m_szPrompt, m_vScale.x));

	rcArea.x += iPromptWidth;
	rcArea.width -= iPromptWidth;


	rcArea.y += int(rcArea.height - m_vTextExtent.y);








	int iNumChars = MMin(int(strlen(m_lpszDraw)), int(rcArea.width / m_vTextExtent.x));

	TRndFont::DrawASCIIString(rcArea.x, rcArea.y, m_lpszDraw, TColor(TRGBA(1.0f, 1.0f, 1.0f, 0.0f)), m_vScale.x, m_vScale.y, iNumChars, -1);







	if (m_iHiEnd)
	{

		int iDrawStart = int(m_lpszDraw - m_szCmd);

		int iHiStart;
		int iDrawEnd = iDrawStart + iNumChars; // R36: The original computes the last visible character index without using it.

		iHiStart = MMax(0, m_iHiStart - iDrawStart);
		int iHiEnd = MMin(iNumChars, m_iHiEnd - m_iHiStart + iHiStart);




		TRectangle rect;
		rect.x = float(int(rcArea.x + iHiStart * m_vTextExtent.x));
		rect.y = float(int(rcArea.y));
		rect.width = float(int((iHiEnd - iHiStart) * m_vTextExtent.x));
		rect.height = float(int(m_vTextExtent.y));




		TRnd2DPrim::Rectangle(rect, true, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), false, 0.0f, false, -1);


		TRndFont::DrawASCIIString(rcArea.x + iHiStart * m_vTextExtent.x, rect.y, m_lpszDraw + iHiStart, TColor(TRGBA(1.0f, 0.0f, 0.0f, 0.0f)), m_vScale.x, m_vScale.y, iHiEnd - iHiStart, -1);

	}
	rcArea.x += int((m_lpszPos - m_lpszDraw) * m_vTextExtent.x);

	unsigned __int64 ulTime = TTimerManager::GetClocks();


	float deltaTime = TTimerManager::ConvertDeltaClocksToMs(ulTime, m_ulLastBlinkTime);

	if (deltaTime > 500.0)
	{
		m_ulLastBlinkTime = ulTime;
		m_fDrawCursor = !m_fDrawCursor;
	}
	if (m_fDrawCursor) RenderCursor(rcArea);
}

void TConsole::RenderCursor(TRectangle rcArea) // FUNCTION: SHH 0x10f54530 // FUNCTION: SHH360 0x829e3098
{



	TRectangle rect;
	rect.x = rcArea.x;
	rect.y = rcArea.y;
	rect.width = 1.0f;
	rect.height = float(int(m_vTextExtent.y) - 1);

	TRnd2DPrim::Rectangle(rect, true, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), false, 0.0f, false, -1);

}

void TConsole::RenderSeparator(TRectangle rcArea) // FUNCTION: SHH 0x10f545e0 // FUNCTION: SHH360 0x829e3148
{
	int iNumChars;
#ifdef _XBOX
	float rLineHeight = float(m_vTextExtent.y * 1.25f); // RULE-EXCEPTION: R17, the original computes this line height without using it.
#else
	float rLineHeight = float(m_vTextExtent.y * 1.25); // RULE-EXCEPTION: R17, the original computes this line height without using it.
#endif
	if (m_iHistOffset)
	{
#ifdef _XBOX
		iNumChars = int(float(rcArea.width - 10.0f) / m_vTextExtent.x);
#else
		iNumChars = int(float(rcArea.width - 10.0) / m_vTextExtent.x);
#endif
		char szTmp[256];
		int i;
		for (i = 0; i < iNumChars; ++i)
			szTmp[i] = (i & 3) ? ' ' : '^';
		szTmp[i] = '\0';
#ifdef _XBOX
		TRndFont::DrawASCIIString(rcArea.x + 5.0f, rcArea.y + rcArea.height - m_vTextExtent.y * 1.5f,
#else
		TRndFont::DrawASCIIString(rcArea.x + 5.0, rcArea.y + rcArea.height - m_vTextExtent.y * 1.5,
#endif
			szTmp, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), m_vScale.x, m_vScale.y, -1, -1);
	}
	else
	{
		TRectangle rect;
#ifdef _XBOX
		rect.x = float(rcArea.x + 5.0f);
		rect.y = float(int(rcArea.y + rcArea.height - m_vTextExtent.y - 1.0f));
		rect.width = float(rcArea.width - 10.0f);
#else
		rect.x = float(rcArea.x + 5.0);
		rect.y = float(int(rcArea.y + rcArea.height - m_vTextExtent.y - 1.0));
		rect.width = float(rcArea.width - 10.0);
#endif
		rect.height = 1.0f;
		TRnd2DPrim::Rectangle(rect, true, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), false, 0.0f, false, -1);
	}
}

void TConsole::RenderHistory(TRectangle rcArea) // FUNCTION: SHH 0x10f54860 // FUNCTION: SHH360 0x829e5380
{
	TTextWrap::TWrapInfo* lpInfo;
	int iLine = 0;
	float rY = rcArea.height;
	for (int i = m_dWraps.Length() - 1; i >= 0; --i)
	{
		for (int j = m_dWraps[i].m_dInfo.Length() - 1; j >= 0; --j)
		{
			iLine++;
			if (iLine < m_iHistOffset)
				continue;
			lpInfo = &m_dWraps[i].m_dInfo[j];
			rY -= m_vTextExtent.y;
			if (rY >= 0.0f)
			{
				TColor color(TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
				TRndFont::DrawASCIIString(rcArea.x, rcArea.y + rY, (*m_dWraps[i].m_strText) + lpInfo->m_iStart, color, m_vScale.x, m_vScale.y, lpInfo->m_iLength, -1);
			}
		}
	}
}















void TConsole::RenderWindows() // FUNCTION: SHH 0x10f54a20 // FUNCTION: SHH360 0x829e6bc0
{
	TRectangle rect;
	TConsoleWindow* lpWindow;
	for (int i = 0; i < m_dWindows.Length(); ++i)
	{
		lpWindow = m_dWindows[i];
		if (lpWindow->m_ulKey1 &&
			IStandard->base.pIF->Input()->DebugKeyState(lpWindow->m_ulKey1) == 1 &&
			!IStandard->base.pIF->Input()->DebugKeyState(0x2a) &&
			!IStandard->base.pIF->Input()->DebugKeyState(0x36) &&
			!IStandard->base.pIF->pStaticParams->noControl)
		{
			if (lpWindow->m_fCtrl == (IStandard->base.pIF->Input()->DebugKeyState(0x1d) > 0 || IStandard->base.pIF->Input()->DebugKeyState(0x9d) > 0))
			{
				if (lpWindow->m_fAlt == (IStandard->base.pIF->Input()->DebugKeyState(0x38) || IStandard->base.pIF->Input()->DebugKeyState(0xb8)))
				{
					lpWindow->SetVisible(!lpWindow->GetVisible());
				}
			}
		}
		if (lpWindow->GetVisible() && lpWindow->m_lpDisplay->CanDisplay() && lpWindow != m_lpMoving && lpWindow != m_lpSizing)
		{
			lpWindow->GetClientRect(&rect);
			m_dDebugStrings.Clear();
			m_vDbgWinExtent.Set(0.0f, 0.0f);
			lpWindow->m_lpDisplay->DrawDebugInfo(rect, m_vTextExtent);
			if (lpWindow->m_ulFlags & 2)
			{
				lpWindow->m_lpDisplay->GetExtent(&m_vDbgWinExtent, m_vTextExtent);
				lpWindow->SetClientExtent(m_vDbgWinExtent);
			}
			if (lpWindow->m_ulFlags & 0x3c)
			{
				lpWindow->SetClientExtent(m_vDbgWinExtent);
			}
			lpWindow->Dock();
			lpWindow->Render();
			for (int j = 0; j < m_dDebugStrings.Length(); ++j)
			{
				PositionString(&m_dDebugStrings[j], lpWindow);
			}
			if (lpWindow->m_lpDisplay)
				lpWindow->m_lpDisplay->PostRender();
		}
	}
}


















void TConsole::Render() // FUNCTION: SHH 0x10f54ff0 // FUNCTION: SHH360 0x829e55e8
{
	if (!m_fMini)
		TConsoleWindow::Render();
	TRectangle rcArea;
	GetClientRect(&rcArea);
	RenderCommand(rcArea);
	if (!m_fMini)
	{
		rcArea.height -= static_cast<int>(m_vTextExtent.y);
		RenderSeparator(rcArea);
#ifdef _XBOX
		rcArea.height -= static_cast<int>(m_vTextExtent.y * 2.0f);
#else
		rcArea.height -= static_cast<int>(m_vTextExtent.y * 2.0);
#endif
		RenderHistory(rcArea);
	}
	else
	{
		if (m_printfTimer && TTimerManager::GetClocksDeltaAndConvertMs(m_printfTimer) < 3000.0)
		{
			int h = static_cast<int>(m_vTextExtent.y) * m_printfCount;
			if (h > rcArea.height)
				h = static_cast<int>(rcArea.height);
			rcArea.y = rcArea.y + rcArea.height - static_cast<int>(m_vTextExtent.y) - h;
			rcArea.height = static_cast<float>(h);
			RenderHistory(rcArea);
		}
		else
		{
			m_printfTimer = 0;
			m_printfCount = 0;
		}
	}
	// Original quirk: checks m_movingWindowTimer but passes m_printfTimer to GetClocksDeltaAndConvertMs.
	if (m_movingWindowTimer && TTimerManager::GetClocksDeltaAndConvertMs(m_printfTimer) > 500.0)
		m_movingWindowTimer = 0;
	TConsoleWindow* lpWindow;
	if (m_lpMoving && m_lpMoving != this)
	{
		lpWindow = m_lpMoving;
		lpWindow->Render();
		lpWindow->GetClientRect(&rcArea);
		lpWindow->m_lpDisplay->DrawDebugInfo(rcArea, m_vTextExtent);
	}
	if (m_lpSizing && m_lpSizing != this)
	{
		lpWindow = m_lpSizing;
		lpWindow->Render();
		lpWindow->GetClientRect(&rcArea);
		lpWindow->m_lpDisplay->DrawDebugInfo(rcArea, m_vTextExtent);
	}
}










void TConsole::printf(const char* buffer) // FUNCTION: SHH 0x10f553a0 // FUNCTION: SHH360 0x829ec8a8
{




	int iLen = StrLen(buffer);
	if (iLen >= m_iPrintBufLen)
	{
		m_iPrintBufLen = StrLen(buffer) + 1;
		delete m_lpszPrintBuf; // The original uses scalar delete for its character buffer.
		m_lpszPrintBuf = new char[m_iPrintBufLen];
	}
	StrCpy(m_lpszPrintBuf, buffer);

	TRectangle rect;
	GetClientRect(&rect);

	TTextWrap& tw = m_dWraps[m_dWraps.Add(TTextWrap(0, 0.0f))];
	tw.SetScale(m_vScale.x);
	tw.SetWidth(static_cast<int>(rect.width));
	tw.SetText(m_lpszPrintBuf);

	m_iTotalLines += tw.m_dInfo.Length();

	m_printfCount++;
	m_printfTimer = TTimerManager::GetClocks();

}
void TConsole::printf(const TString& str) // FUNCTION: SHH 0x10f555f0 // FUNCTION: SHH360 0x829e0a80
{
	printf(*str);
	TNetwork::LogToConsole("TConsole", *str);
}






















TConsoleWindow* TConsole::GetDebugWindow(const char* lpszName) // FUNCTION: SHH 0x10f55640 // STUB: SHH360 0x829e5908
{
	ASSERT(lpszName);
	if (!StrICmp(lpszName, "console"))
		return this;
	for (int i = 0; i < m_dWindows.Length(); ++i)
	{
		if (!StrICmp(lpszName, *m_dWindows[i]->m_strName))
			return m_dWindows[i];
	}
	return 0;
}
TConsoleDebugDisplay* TConsole::GetDebugWindowDisplay(const char* pWindowName) // FUNCTION: SHH 0x10f55710 // FUNCTION: SHH360 0x829e0ad0
{
	TConsoleWindow* lpWindow = GetDebugWindow(pWindowName);
	if (lpWindow)
	{
		return lpWindow->GetDisplay();
	}
	return 0;
}
void* TConsole::AddDebugDisplay(char* lpszName, TConsoleDebugDisplay* lpDisplay, unsigned int ulFlags, unsigned int ulKey1, bool fCtrl, bool fAlt) // FUNCTION: SHH 0x10f55750 // FUNCTION: SHH360 0x829eb510
{
	TConsoleWindow* lpWindow = new TConsoleWindow(lpszName, lpDisplay, ulFlags, ulKey1, fCtrl, fAlt);
	lpDisplay->m_hDbgWnd = lpWindow;
	m_dWindows.Add(lpWindow);
	return lpWindow;
}




bool TConsole::VisibleDebugDisplay(void* wnd) // FUNCTION: SHH 0x10f55800 // FUNCTION: SHH360 0x829e5a30
{
	for (int i = 0; i < m_dWindows.Length(); ++i)
	{
		if (m_dWindows[i]->m_lpDisplay->m_hDbgWnd == wnd)
			return m_dWindows[i]->m_fVisible;
	}
	return false;
}



















void TConsole::ShowDebugDisplay(void* hDbgWnd, bool fShow) // FUNCTION: SHH 0x10f55880 // STUB: SHH360 0x829e0b20
{
	ASSERT(hDbgWnd);
	static_cast<TConsoleWindow*>(hDbgWnd)->SetVisible(fShow);
}

void TConsole::SizeDebugDisplay(void* hDbgWnd, int lSizeX, int lSizeY) // FUNCTION: SHH 0x10f558d0 // STUB: SHH360 0x829e0b90
{
	ASSERT(hDbgWnd);
	static_cast<TConsoleWindow*>(hDbgWnd)->SetExtent(lSizeX, lSizeY);
}

void TConsole::MoveDebugDisplay(void* hDbgWnd, int lPosX, int lPosY) // FUNCTION: SHH 0x10f55930 // STUB: SHH360 0x829e0bf0
{
	ASSERT(hDbgWnd);
	static_cast<TConsoleWindow*>(hDbgWnd)->SetOffset(lPosX, lPosY);
}

void TConsole::DockDebugDisplay(void* hDbgWnd, unsigned int ulDocking) // FUNCTION: SHH 0x10f55990 // STUB: SHH360 0x829e0c50
{
	ASSERT(hDbgWnd);
	static_cast<TConsoleWindow*>(hDbgWnd)->SetDocking(0);
	static_cast<TConsoleWindow*>(hDbgWnd)->SetDocking(ulDocking);
}

void TConsole::SetStyle(void* hDbgWnd, unsigned int style) // FUNCTION: SHH 0x10f559f0 // STUB: SHH360 0x829e0cd8
{
	ASSERT(hDbgWnd);
	static_cast<TConsoleWindow*>(hDbgWnd)->SetStyle(style);
}
void TConsole::PositionString(TDebugString* lpdbs, TConsoleWindow* lpWindow) // FUNCTION: SHH 0x10f55a40 // FUNCTION: SHH360 0x829e0d48
{
	TRectangle rcArea; lpWindow->GetClientRect(&rcArea);
	float x, y, w;
	switch (lpdbs->dbga)
	{
	case DBGALIGN_LEFT:
		x = rcArea.x + lpdbs->vOffset.x; y = rcArea.y + lpdbs->vOffset.y;
		break;
	case DBGALIGN_CENTER:
		w = TRndFont::GetASCIIStringWidth(0, lpdbs->string, m_vScale.x);
#ifdef _XBOX
		x = rcArea.x + lpdbs->vOffset.x + (rcArea.width + w) * 0.5f;
#else
		x = rcArea.x + lpdbs->vOffset.x + (rcArea.width + w) * 0.5;
#endif
		y = rcArea.y + lpdbs->vOffset.y;
		break;
	case DBGALIGN_RIGHT:
		w = TRndFont::GetASCIIStringWidth(0, lpdbs->string, m_vScale.x);
		x = rcArea.x + lpdbs->vOffset.x + (rcArea.width - w);
		y = rcArea.y + lpdbs->vOffset.y;
		break;
	}
	TRndFont::DrawASCIIString(x, y, lpdbs->string, lpdbs->color, m_vScale.x, m_vScale.y, -1, -1); }
void TConsole::SetRelativeVarsPath(const TString& relative) // FUNCTION: SHH 0x10f55be0 // FUNCTION: SHH360 0x829e0e68
{
	m_relativeVarsPath = relative;
}

const TArray<TString>& TConsole::GetHistory() // FUNCTION: SHH 0x10f55c00 // FUNCTION: SHH360 0x829e0e70
{
	return m_dHistory;
}

void TConsole::DrawDebugString(void* hDbgWnd, const char* lpszBuf, const TVector2& vOffset, const TColor& color, DBGALIGN dbga) // FUNCTION: SHH 0x10f55c20 // FUNCTION: SHH360 0x829ebc50
{
	TDebugString* lpdbs = &m_dDebugStrings[m_dDebugStrings.Add(TDebugString())];
	lpdbs->vOffset.x = vOffset.x; lpdbs->vOffset.y = vOffset.y;
	lpdbs->color = color;
	lpdbs->dbga = dbga;
	StrNCpy(lpdbs->string, lpszBuf, 128);
	lpdbs->string[127] = 0;
	m_vDbgWinExtent.x = MMax(m_vDbgWinExtent.x, vOffset.x + m_vTextExtent.x * strlen(lpszBuf));
	m_vDbgWinExtent.y = MMax(m_vDbgWinExtent.y, vOffset.y + m_vTextExtent.y);
}














void TConsole::SetCommandLine(const char* commandLine) // FUNCTION: SHH 0x10f55e30 // FUNCTION: SHH360 0x829e0e80
{
	strcpy(m_szCmd, commandLine);
	int iLength = StrLen(commandLine);
	m_lpszPos = m_szCmd + iLength;
}






int TConsole::GetCommandLength() // FUNCTION: SHH 0x10f55ec0 // FUNCTION: SHH360 0x829e0ee8
{
	return strlen(m_szCmd);
}






void TConsole::TTextWrap::WrapText() // FUNCTION: SHH 0x10f55f00 // FUNCTION: SHH360 0x829ebd68
{
	int iStart = 0;
	int iLength = 0;
	const char* pText = m_strText.GetBufPtr();
	int iRemaining = m_strText.Length();
	int iNumChars = int(m_iWidth / TRndFont::GetASCIIStringWidth(0, " ", m_rScale));
	TWrapInfo* lpInfo;

	while (iRemaining > 0)
	{
		while (isspace(*pText) && iRemaining > 0)
		{
			++pText;
			--iRemaining;
			++iStart;
		}

		if (!iRemaining)
			break;

		iLength = MMin(iNumChars, iRemaining);





		lpInfo = &m_dInfo[m_dInfo.Add(TWrapInfo())];
		lpInfo->m_iStart = iStart;

		if (iRemaining > iLength)
		{
			for (const char* pSpace = pText + iLength; pSpace > pText; --pSpace)
			{
				if (*pSpace != ' ')
					continue;
				iLength = pSpace - pText;
				break;
			}
		}

		lpInfo->m_iLength = iLength;
		iRemaining -= iLength;
		iStart += iLength;
		pText += iLength;
	}
}









void TConsole::TTextWrap::SetText(char* lpszBuf) // FUNCTION: SHH 0x10f56060 // FUNCTION: SHH360 0x829ebf18
{
	m_strText.Set(lpszBuf);
	WrapText();
}


void TConsole::SetMovingWindow(TConsoleWindow* lpControl) // FUNCTION: SHH 0x10f56090 // FUNCTION: SHH360 0x829e0f10
{
	if (lpControl->GetVisible())
	{
		m_lpMoving = lpControl;
		m_movingWindowTimer = TTimerManager::GetClocks();
	}
}

void TConsole::RemoveDebugDisplayAndFreeMemoryAndFreeMemory(TConsoleDebugDisplay* lpDisplay) // FUNCTION: SHH 0x10f560e0 // FUNCTION: SHH360 0x829e8a88
{
	if (lpDisplay)
	{
		TConsoleWindow* lpWindow = static_cast<TConsoleWindow*>(lpDisplay->m_hDbgWnd);
		m_dWindows.RemoveItem(lpWindow);
		delete lpWindow;
	}
}

const char* TConsole::GetCommandLine() // FUNCTION: SHH 0x10f55ea0
{
	return m_szCmd;
}

// FUNCTION: SHH 0x10f5fb90 (no PDB evidence: ?OnMapUnload@TConsole@@WFE@AEXXZ)
// FUNCTION: SHH 0x10f5fba0 (no PDB evidence: ?Render@TConsole@@WFE@AEXXZ)

// Compiler-generated in this object:
// FUNCTION: SHH 0x10f58750 ??_GCommandFinalImpl@TConsoleBase@@UAEPAXI@Z // FUNCTION: SHH360 0x829e76d0
// FUNCTION: SHH 0x10f58850 ??_EVariableFinalImpl@TConsoleBase@@UAEPAXI@Z // FUNCTION: SHH360 0x829e8d28
// FUNCTION: SHH 0x10f5a4a0 ??_GTConsoleBase@@UAEPAXI@Z // FUNCTION: SHH360 0x829e2e60
// FUNCTION: SHH 0x10f5a820 ??_GTConsole@@UAEPAXI@Z // FUNCTION: SHH360 0x829e9718
// FUNCTION: SHH 0x10f5a860 ??1VariableImpl@TConsole@@UAE@XZ // FUNCTION: SHH360 0x829e84c8
// FUNCTION: SHH 0x10f5a880 ??1CommandImpl@TConsole@@UAE@XZ // FUNCTION: SHH360 0x829e6b20
// FUNCTION: SHH 0x10f5a8a0 ??_GVariableImpl@TConsole@@UAEPAXI@Z // FUNCTION: SHH360 0x829e8520
// FUNCTION: SHH 0x10f5a8e0 ??_ECommandImpl@TConsole@@UAEPAXI@Z // FUNCTION: SHH360 0x829e6b68
// FUNCTION: SHH 0x10f5aa10 ??_ETTextWrap@TConsole@@UAEPAXI@Z // FUNCTION: SHH360 0x829e68d0
// FUNCTION: SHH 0x10f5bb20 ??_E?$THashString@PAUcvar@@$0CF@@@UAEPAXI@Z // FUNCTION: SHH360 0x829e5e78
// FUNCTION: SHH 0x10f5bb60 ??_G?$THashString@PAUTConsoleCommand@@$0CF@@@UAEPAXI@Z // FUNCTION: SHH360 0x829e5ec8
// FUNCTION: SHH 0x10f5bba0 ??_G?$THashString@UTString@@$0CF@@@UAEPAXI@Z // FUNCTION: SHH360 0x829e7038
// FUNCTION: SHH 0x10f5c4e0 ??_E?$THashNode@UTString@@@@QAEPAXI@Z
// FUNCTION: SHH 0x10f5c570 ??1?$THashNode@UTString@@@@QAE@XZ
// FUNCTION: SHH 0x10f5db90 ??_E?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@UAEPAXI@Z // FUNCTION: SHH360 0x829e6390
// FUNCTION: SHH 0x10f5dbd0 ??_E?$TArray@PAUTConsoleWindow@@@@UAEPAXI@Z // FUNCTION: SHH360 0x829e63e0
// FUNCTION: SHH 0x10f5dc10 ??_E?$TArray@UTTextWrap@TConsole@@@@UAEPAXI@Z // FUNCTION: SHH360 0x829e6430
// FUNCTION: SHH 0x10f5dc50 ??0TTextWrap@TConsole@@QAE@ABU01@@Z // FUNCTION: SHH360 0x829ec258
// FUNCTION: SHH 0x10f5dd00 ??_E?$TArray@UTDebugString@TConsole@@@@UAEPAXI@Z // FUNCTION: SHH360 0x829e6480
// FUNCTION: SHH 0x10f5fb80 ??_ETConsole@@WFE@AEPAXI@Z
void TConsoleBase::VariableFinalImpl::GetSortedList(TArray<TString>* lpdVariables) const // FUNCTION: SHH 0x10f4ebe0 // FUNCTION: SHH360 0x829e77e0
{
#ifndef _XBOX
	const TVariableNode* lpNode;
	for (int i = 0; i < m_Variables.TableSize(); ++i)
	{
		lpNode = m_Variables[i];
		while (lpNode)
		{
			{
				TString str(lpNode->m_lpszKey);
				lpdVariables->Add(str);
			}
			lpNode = lpNode->m_lpNext;
		}
	}
	lpdVariables->Sort(AlphaAscendingSortProc);
#endif
}
// cvcolor::setstring is defined in consolevariables.h.
// FUNCTION: SHH 0x10f5a4e0 ?GetClientRect@TConsoleWindow@@UAEXPAUTRectangle@@@Z // FUNCTION: SHH360 0x829e8668
// FUNCTION: SHH 0x10f5a5c0 ?SetOffset@TConsoleWindow@@UAEXHH@Z // FUNCTION: SHH360 0x829e86d0
// FUNCTION: SHH 0x10f5a5f0 ?SetStyle@TConsoleWindow@@UAEXI@Z // FUNCTION: SHH360 0x829e8708
// FUNCTION: SHH 0x10f5a610 ?GetOffset@TConsoleWindow@@UBEABUTVector2@@XZ // FUNCTION: SHH360 0x829e8710
// FUNCTION: SHH 0x10f5a630 ?GetExtent@TConsoleWindow@@UBEABUTVector2@@XZ // FUNCTION: SHH360 0x829e8718
// FUNCTION: SHH 0x10f5a650 ?ResizeWindow@TConsoleWindow@@UAEXHHHH@Z // FUNCTION: SHH360 0x829e8720
// FUNCTION: SHH 0x10f5a6a0 ?SetVisible@TConsoleWindow@@UAEX_N@Z // FUNCTION: SHH360 0x829e8770
// FUNCTION: SHH 0x10f5a700 ?GetVisible@TConsoleWindow@@UAE_NXZ // FUNCTION: SHH360 0x829e87a0
// FUNCTION: SHH 0x10f5aaa0 ??1?$THashString@PAUcvar@@$0CF@@@UAE@XZ // FUNCTION: SHH360 0x829e5b58
// FUNCTION: SHH 0x10f5ab60 ?Find@?$THashString@PAUcvar@@$0CF@@@QBEPAUcvar@@PBD@Z // FUNCTION: SHH360 0x829e3330
// FUNCTION: SHH 0x10f5ac20 ?Insert@?$THashString@PAUcvar@@$0CF@@@QAEXPBDPAUcvar@@@Z // FUNCTION: SHH360 0x829e33b8
// FUNCTION: SHH 0x10f5ade0 ??1?$THashString@PAUTConsoleCommand@@$0CF@@@UAE@XZ // FUNCTION: SHH360 0x829e5bd8
// FUNCTION: SHH 0x10f5aea0 ?Find@?$THashString@PAUTConsoleCommand@@$0CF@@@QBEPAUTConsoleCommand@@PBD@Z // FUNCTION: SHH360 0x829e34c0
// FUNCTION: SHH 0x10f5af60 ?Find@?$THashString@PAUTConsoleCommand@@$0CF@@@QBE_NAAPAPAUTConsoleCommand@@PBD@Z // FUNCTION: SHH360 0x829e3548
// FUNCTION: SHH 0x10f5b020 ?Insert@?$THashString@PAUTConsoleCommand@@$0CF@@@QAEXPBDPAUTConsoleCommand@@@Z // FUNCTION: SHH360 0x829e35e0
// FUNCTION: SHH 0x10f5b1e0 ??1?$THashString@UTString@@$0CF@@@UAE@XZ // FUNCTION: SHH360 0x829e6fb0
// FUNCTION: SHH 0x10f5b2a0 ?AccumulateNames@?$THashString@UTString@@$0CF@@@QBEXAAU?$TArray@PBD@@@Z // FUNCTION: SHH360 0x829eb5a0
// FUNCTION: SHH 0x10f5b310 ?Find@?$THashString@UTString@@$0CF@@@QBE_NAAPAUTString@@PBD@Z // FUNCTION: SHH360 0x829e36e8
// FUNCTION: SHH 0x10f5b3d0 ?Remove@?$THashString@UTString@@$0CF@@@QAE_NPBD@Z // FUNCTION: SHH360 0x829e5c58
// FUNCTION: SHH 0x10f5b5a0 ?Insert@?$THashString@UTString@@$0CF@@@QAEXPBDUTString@@@Z // FUNCTION: SHH360 0x829e3780
// FUNCTION: SHH 0x10f5b7c0 ?Clear@?$THashString@UTString@@$0CF@@@QAEXXZ // FUNCTION: SHH360 0x829e5d68
// FUNCTION: SHH 0x10f5b940 ?setstring@?$cvar_type@M@@UAEXABUTString@@@Z // FUNCTION: SHH360 0x829e1178
// FUNCTION: SHH 0x10f5b9a0 ?setstring@?$cvar_type@H@@UAEXABUTString@@@Z // FUNCTION: SHH360 0x829e1208
// FUNCTION: SHH 0x10f5ba00 ?setstring@?$cvar_type@_N@@UAEXABUTString@@@Z // FUNCTION: SHH360 0x829e1298
// FUNCTION: SHH 0x10f5ba60 ?setstring@?$cvar_type@UTString@@@@UAEXABUTString@@@Z // FUNCTION: SHH360 0x829e1328
// FUNCTION: SHH 0x10f5bac0 ?setstring@?$cvar_type@UTColor@@@@UAEXABUTString@@@Z // FUNCTION: SHH360 0x829e13b8
// FUNCTION: SHH 0x10f5bbe0 ?HashKey@?$THashString@PAUcvar@@$0CF@@@QBEIPBD@Z // FUNCTION: SHH360 0x829e1420
// FUNCTION: SHH 0x10f5bcb0 ?Clear@?$THashString@PAUcvar@@$0CF@@@QAEXXZ // FUNCTION: SHH360 0x829e39a0
// FUNCTION: SHH 0x10f5be00 ?HashKey@?$THashString@PAUTConsoleCommand@@$0CF@@@QBEIPBD@Z // FUNCTION: SHH360 0x829e1520
// FUNCTION: SHH 0x10f5bed0 ?Clear@?$THashString@PAUTConsoleCommand@@$0CF@@@QAEXXZ // FUNCTION: SHH360 0x829e3aa8
// FUNCTION: SHH 0x10f5c020 ?HashKey@?$THashString@UTString@@$0CF@@@QBEIPBD@Z // FUNCTION: SHH360 0x829e1620
// FUNCTION: SHH 0x10f5c0f0 ??1?$THashAllocator@PAUcvar@@@@QAE@XZ // FUNCTION: SHH360 0x829e1750
// FUNCTION: SHH 0x10f5c150 ?Allocate@?$THashAllocator@PAUcvar@@@@QAEPAU?$THashNode@PAUcvar@@@@XZ // FUNCTION: SHH360 0x829e17a8
// FUNCTION: SHH 0x10f5c210 ??1?$THashAllocator@PAUTConsoleCommand@@@@QAE@XZ // FUNCTION: SHH360 0x829e1820
// FUNCTION: SHH 0x10f5c270 ?Allocate@?$THashAllocator@PAUTConsoleCommand@@@@QAEPAU?$THashNode@PAUTConsoleCommand@@@@XZ // FUNCTION: SHH360 0x829e1878
// FUNCTION: SHH 0x10f5c330 ??1?$THashAllocator@UTString@@@@QAE@XZ
// FUNCTION: SHH 0x10f5c3a0 ?Allocate@?$THashAllocator@UTString@@@@QAEPAU?$THashNode@UTString@@@@XZ
// FUNCTION: SHH 0x10f5c460 ?Free@?$THashAllocator@UTString@@@@QAEPAU?$THashNode@UTString@@@@PAU2@@Z
// FUNCTION: SHH 0x10f5c590 ?Free@?$THashAllocator@PAUcvar@@@@QAEPAU?$THashNode@PAUcvar@@@@PAU2@@Z // FUNCTION: SHH360 0x829e18f0
// FUNCTION: SHH 0x10f5c610 ?Free@?$THashAllocator@PAUTConsoleCommand@@@@QAEPAU?$THashNode@PAUTConsoleCommand@@@@PAU2@@Z // FUNCTION: SHH360 0x829e1930
// FUNCTION: SHH 0x10f5c690 ??0?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAE@XZ // FUNCTION: SHH360 0x829e1970
// FUNCTION: SHH 0x10f5c710 ??1?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@UAE@XZ // FUNCTION: SHH360 0x829e5f18
// FUNCTION: SHH 0x10f5c820 ?Clear@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEXXZ // FUNCTION: SHH360 0x829e5f90
// FUNCTION: SHH 0x10f5c8c0 ?OnHeapSwitch@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@UAEXXZ // FUNCTION: SHH360 0x829e19c8
// FUNCTION: SHH 0x10f5c900 ?OnHeapReset@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@UAEXXZ // FUNCTION: SHH360 0x829e5fd8
// FUNCTION: SHH 0x10f5c9e0 ?Add@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEHABUTWrapInfo@TTextWrap@TConsole@@@Z // FUNCTION: SHH360 0x829eb650
// FUNCTION: SHH 0x10f5cb40 ??0?$TArray@PAUTConsoleWindow@@@@QAE@XZ // FUNCTION: SHH360 0x829e19f0
// FUNCTION: SHH 0x10f5cbc0 ??1?$TArray@PAUTConsoleWindow@@@@UAE@XZ // FUNCTION: SHH360 0x829e6040
// FUNCTION: SHH 0x10f5ccb0 ?OnHeapSwitch@?$TArray@PAUTConsoleWindow@@@@UAEXXZ // FUNCTION: SHH360 0x829e1a48
// FUNCTION: SHH 0x10f5ccf0 ?OnHeapReset@?$TArray@PAUTConsoleWindow@@@@UAEXXZ // FUNCTION: SHH360 0x829e60b8
// FUNCTION: SHH 0x10f5cdb0 ?Add@?$TArray@PAUTConsoleWindow@@@@QAEHABQAUTConsoleWindow@@@Z // FUNCTION: SHH360 0x829e8af0
// FUNCTION: SHH 0x10f5cf10 ??0?$TArray@UTTextWrap@TConsole@@@@QAE@XZ // FUNCTION: SHH360 0x829e1a70
// FUNCTION: SHH 0x10f5cf90 ??1?$TArray@UTTextWrap@TConsole@@@@UAE@XZ // FUNCTION: SHH360 0x829e6120
// FUNCTION: SHH 0x10f5d0c0 ?OnHeapSwitch@?$TArray@UTTextWrap@TConsole@@@@UAEXXZ // FUNCTION: SHH360 0x829e1ac8
// FUNCTION: SHH 0x10f5d100 ?OnHeapReset@?$TArray@UTTextWrap@TConsole@@@@UAEXXZ // FUNCTION: SHH360 0x829e61c8
// FUNCTION: SHH 0x10f5d200 ?Add@?$TArray@UTTextWrap@TConsole@@@@QAEHABUTTextWrap@TConsole@@@Z // FUNCTION: SHH360 0x829ec7b8
// FUNCTION: SHH 0x10f5d3f0 ??0?$TArray@UTDebugString@TConsole@@@@QAE@XZ // FUNCTION: SHH360 0x829e1af0
// FUNCTION: SHH 0x10f5d470 ??1?$TArray@UTDebugString@TConsole@@@@UAE@XZ // FUNCTION: SHH360 0x829e6260
// FUNCTION: SHH 0x10f5d580 ?Clear@?$TArray@UTDebugString@TConsole@@@@QAEXXZ // FUNCTION: SHH360 0x829e62d8
// FUNCTION: SHH 0x10f5d620 ?OnHeapSwitch@?$TArray@UTDebugString@TConsole@@@@UAEXXZ // FUNCTION: SHH360 0x829e1b48
// FUNCTION: SHH 0x10f5d660 ?OnHeapReset@?$TArray@UTDebugString@TConsole@@@@UAEXXZ // FUNCTION: SHH360 0x829e6320
// FUNCTION: SHH 0x10f5d740 ?Add@?$TArray@UTDebugString@TConsole@@@@QAEHABUTDebugString@TConsole@@@Z // FUNCTION: SHH360 0x829eb710
// FUNCTION: SHH 0x10f5dad0 ??$ClearAndDelete@U?$TArray@PAUTConsoleWindow@@@@@@YAXAAU?$TArray@PAUTConsoleWindow@@@@@Z // FUNCTION: SHH360 0x829e7118
// FUNCTION: SHH 0x10f5dd40 ?ClearAndDelete@?$THashString@PAUcvar@@$0CF@@@QAEXXZ // FUNCTION: SHH360 0x829e1bd8
// FUNCTION: SHH 0x10f5dea0 ?ClearAndDelete@?$THashString@PAUTConsoleCommand@@$0CF@@@QAEXXZ // FUNCTION: SHH360 0x829e3bd8
// FUNCTION: SHH 0x10f5e090 ??0?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x829ec1e8
// FUNCTION: SHH 0x10f5e160 ?At@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEAAUTWrapInfo@TTextWrap@TConsole@@H@Z // FUNCTION: SHH360 0x829e1d48
// FUNCTION: SHH 0x10f5e250 ?Expand@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@AAEXH@Z // FUNCTION: SHH360 0x829e8bd0
// FUNCTION: SHH 0x10f5e2f0 ?MoveToNewBuffer@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@AAEXXZ // FUNCTION: SHH360 0x829e7268
// FUNCTION: SHH 0x10f5e3d0 ?Clear@?$TArray@PAUTConsoleWindow@@@@QAEXXZ // FUNCTION: SHH360 0x829e64d0
// FUNCTION: SHH 0x10f5e450 ?At@?$TArray@PAUTConsoleWindow@@@@QAEAAPAUTConsoleWindow@@H@Z // FUNCTION: SHH360 0x829e1df0
// FUNCTION: SHH 0x10f5e540 ?Remove@?$TArray@PAUTConsoleWindow@@@@QAE_NH@Z // FUNCTION: SHH360 0x829e6518
// FUNCTION: SHH 0x10f5e5b0 ?Idx@?$TArray@PAUTConsoleWindow@@@@QBEHABQAUTConsoleWindow@@@Z // FUNCTION: SHH360 0x829e1e78
// FUNCTION: SHH 0x10f5e610 ?Expand@?$TArray@PAUTConsoleWindow@@@@AAEXH@Z // FUNCTION: SHH360 0x829e7308
// FUNCTION: SHH 0x10f5e6b0 ?MoveToNewBuffer@?$TArray@PAUTConsoleWindow@@@@AAEXXZ // FUNCTION: SHH360 0x829e6578
// FUNCTION: SHH 0x10f5e760 ?At@?$TArray@UTTextWrap@TConsole@@@@QAEAAUTTextWrap@TConsole@@H@Z // FUNCTION: SHH360 0x829e1ee8
// FUNCTION: SHH 0x10f5e850 ?Expand@?$TArray@UTTextWrap@TConsole@@@@AAEXH@Z // FUNCTION: SHH360 0x829ec710
// FUNCTION: SHH 0x10f5e8f0 ?MoveToNewBuffer@?$TArray@UTTextWrap@TConsole@@@@AAEXXZ // FUNCTION: SHH360 0x829ec550
// FUNCTION: SHH 0x10f5e970 ?At@?$TArray@UTDebugString@TConsole@@@@QAEAAUTDebugString@TConsole@@H@Z // FUNCTION: SHH360 0x829e1fa0
// FUNCTION: SHH 0x10f5ea70 ?Expand@?$TArray@UTDebugString@TConsole@@@@AAEXH@Z // FUNCTION: SHH360 0x829e8c78
// FUNCTION: SHH 0x10f5eb10 ?MoveToNewBuffer@?$TArray@UTDebugString@TConsole@@@@AAEXXZ // FUNCTION: SHH360 0x829e73b0
// FUNCTION: SHH 0x10f5ebd0 ?Add@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x829ebf50
// FUNCTION: SHH 0x10f5ec60 ?SetAllocLength@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEXH@Z // FUNCTION: SHH360 0x829e7450
// FUNCTION: SHH 0x10f5ee90 ?Allocate@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@CAPAUTWrapInfo@TTextWrap@TConsole@@H@Z // FUNCTION: SHH360 0x829e2030
// FUNCTION: SHH 0x10f5eee0 ?Erase@?$TArray@PAUTConsoleWindow@@@@QAEXPAPAUTConsoleWindow@@0@Z // FUNCTION: SHH360 0x829e3d40
// FUNCTION: SHH 0x10f5efc0 ?SetAllocLength@?$TArray@PAUTConsoleWindow@@@@QAEXH@Z // FUNCTION: SHH360 0x829e6648
// FUNCTION: SHH 0x10f5f170 ?Allocate@?$TArray@PAUTConsoleWindow@@@@CAPAPAUTConsoleWindow@@H@Z // FUNCTION: SHH360 0x829e2060
// FUNCTION: SHH 0x10f5f1c0 ?SetAllocLength@?$TArray@UTTextWrap@TConsole@@@@QAEXH@Z // FUNCTION: SHH360 0x829ec5f0
// FUNCTION: SHH 0x10f5f320 ?Allocate@?$TArray@UTTextWrap@TConsole@@@@CAPAUTTextWrap@TConsole@@H@Z // FUNCTION: SHH360 0x829e2090
// FUNCTION: SHH 0x10f5f370 ??$UninitializedCopy@PAUTTextWrap@TConsole@@PAU12@@opt@@YAXPAUTTextWrap@TConsole@@00@Z // FUNCTION: SHH360 0x829ec4f0
// FUNCTION: SHH 0x10f5f430 ?SetAllocLength@?$TArray@UTDebugString@TConsole@@@@QAEXH@Z // FUNCTION: SHH360 0x829e7598
// FUNCTION: SHH 0x10f5f630 ?Allocate@?$TArray@UTDebugString@TConsole@@@@CAPAUTDebugString@TConsole@@H@Z // FUNCTION: SHH360 0x829e2120
// FUNCTION: SHH 0x10f5f680 ?Erase@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEXPAUTWrapInfo@TTextWrap@TConsole@@0@Z // FUNCTION: SHH360 0x829e3e10
// FUNCTION: SHH 0x10f5f780 ??$Add@PBUTWrapInfo@TTextWrap@TConsole@@@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEXPBUTWrapInfo@TTextWrap@TConsole@@0@Z // FUNCTION: SHH360 0x829eb850
// FUNCTION: SHH 0x10f5f7c0 ?Erase@?$TArray@UTTextWrap@TConsole@@@@QAEXPAUTTextWrap@TConsole@@0@Z // FUNCTION: SHH360 0x829e3f18
// FUNCTION: SHH 0x10f5f8e0 ??$Move@PAUTTextWrap@TConsole@@PAU12@@opt@@YAXPAUTTextWrap@TConsole@@00@Z // FUNCTION: SHH360 0x829ec520
// FUNCTION: SHH 0x10f5f9b0 ?Erase@?$TArray@UTDebugString@TConsole@@@@QAEXPAUTDebugString@TConsole@@0@Z // FUNCTION: SHH360 0x829e4000
// FUNCTION: SHH 0x10f5fad0 ??$placement_new@UTDebugString@TConsole@@U12@@@YAPAUTDebugString@TConsole@@PAXABU01@@Z // FUNCTION: SHH360 0x829e21e8
template TArray<TConsole::TTextWrap::TWrapInfo>::TArray<TConsole::TTextWrap::TWrapInfo>();
template TArray<TConsole::TTextWrap::TWrapInfo>::~TArray<TConsole::TTextWrap::TWrapInfo>();
template void TArray<TConsole::TTextWrap::TWrapInfo>::Clear();
template void TArray<TConsole::TTextWrap::TWrapInfo>::OnHeapSwitch();
template void TArray<TConsole::TTextWrap::TWrapInfo>::OnHeapReset();
template int TArray<TConsole::TTextWrap::TWrapInfo>::Add(const TConsole::TTextWrap::TWrapInfo& value);
template TArray<TConsoleWindow *>::TArray<TConsoleWindow *>();
template TArray<TConsoleWindow *>::~TArray<TConsoleWindow *>();
template void TArray<TConsoleWindow *>::OnHeapSwitch();
template void TArray<TConsoleWindow *>::OnHeapReset();
template int TArray<TConsoleWindow *>::Add(TConsoleWindow* const& value);
template TArray<TConsole::TTextWrap>::TArray<TConsole::TTextWrap>();
template TArray<TConsole::TTextWrap>::~TArray<TConsole::TTextWrap>();
template void TArray<TConsole::TTextWrap>::OnHeapSwitch();
template void TArray<TConsole::TTextWrap>::OnHeapReset();
template int TArray<TConsole::TTextWrap>::Add(const TConsole::TTextWrap& value);
template TArray<TConsole::TDebugString>::TArray<TConsole::TDebugString>();
template TArray<TConsole::TDebugString>::~TArray<TConsole::TDebugString>();
template void TArray<TConsole::TDebugString>::Clear();
template void TArray<TConsole::TDebugString>::OnHeapSwitch();
template void TArray<TConsole::TDebugString>::OnHeapReset();
template int TArray<TConsole::TDebugString>::Add(const TConsole::TDebugString& value);
template void ClearAndDelete<TArray<TConsoleWindow *> >(TArray<TConsoleWindow *>& c);
template TArray<TConsole::TTextWrap::TWrapInfo>::TArray<TConsole::TTextWrap::TWrapInfo>(const TArray<TConsole::TTextWrap::TWrapInfo>& srcArray);
template TConsole::TTextWrap::TWrapInfo& TArray<TConsole::TTextWrap::TWrapInfo>::At(int _idx);
template void TArray<TConsole::TTextWrap::TWrapInfo>::Expand(int newCount);
template void TArray<TConsole::TTextWrap::TWrapInfo>::MoveToNewBuffer();
template void TArray<TConsoleWindow *>::Clear();
template TConsoleWindow*& TArray<TConsoleWindow *>::At(int _idx);
template bool TArray<TConsoleWindow *>::Remove(int i);
template int TArray<TConsoleWindow *>::Idx(TConsoleWindow* const& value) const;
template void TArray<TConsoleWindow *>::Expand(int newCount);
template void TArray<TConsoleWindow *>::MoveToNewBuffer();
template TConsole::TTextWrap& TArray<TConsole::TTextWrap>::At(int _idx);
template void TArray<TConsole::TTextWrap>::Expand(int newCount);
template void TArray<TConsole::TTextWrap>::MoveToNewBuffer();
template TConsole::TDebugString& TArray<TConsole::TDebugString>::At(int _idx);
template void TArray<TConsole::TDebugString>::Expand(int newCount);
template void TArray<TConsole::TDebugString>::MoveToNewBuffer();
template void TArray<TConsole::TTextWrap::TWrapInfo>::Add(const TArray<TConsole::TTextWrap::TWrapInfo>& other);
template void TArray<TConsole::TTextWrap::TWrapInfo>::SetAllocLength(int nElement);
template TConsole::TTextWrap::TWrapInfo* TArray<TConsole::TTextWrap::TWrapInfo>::Allocate(int numElements);
template void TArray<TConsoleWindow *>::Erase(TConsoleWindow** first, TConsoleWindow** last);
template void TArray<TConsoleWindow *>::SetAllocLength(int nElement);
template TConsoleWindow** TArray<TConsoleWindow *>::Allocate(int numElements);
template void TArray<TConsole::TTextWrap>::SetAllocLength(int nElement);
template TConsole::TTextWrap* TArray<TConsole::TTextWrap>::Allocate(int numElements);
template void opt::UninitializedCopy<TConsole::TTextWrap *,TConsole::TTextWrap *>(TConsole::TTextWrap* first, TConsole::TTextWrap* last, TConsole::TTextWrap* where);
template void TArray<TConsole::TDebugString>::SetAllocLength(int nElement);
template TConsole::TDebugString* TArray<TConsole::TDebugString>::Allocate(int numElements);
template void TArray<TConsole::TTextWrap::TWrapInfo>::Erase(TConsole::TTextWrap::TWrapInfo* first, TConsole::TTextWrap::TWrapInfo* last);
template void TArray<TConsole::TTextWrap::TWrapInfo>::Add<TConsole::TTextWrap::TWrapInfo const *>(const TConsole::TTextWrap::TWrapInfo* first, const TConsole::TTextWrap::TWrapInfo* last);
template void TArray<TConsole::TTextWrap>::Erase(TConsole::TTextWrap* first, TConsole::TTextWrap* last);
template void opt::Move<TConsole::TTextWrap *,TConsole::TTextWrap *>(TConsole::TTextWrap* first, TConsole::TTextWrap* last, TConsole::TTextWrap* where);
template void TArray<TConsole::TDebugString>::Erase(TConsole::TDebugString* first, TConsole::TDebugString* last);
template void THashString<TString, 37>::AccumulateNames(TArray<const char*>& dName) const;
// FUNCTION: SHH360 0x829df760 ?strchr@@YAPADPADH@Z
// FUNCTION: SHH360 0x829df7d8 ?GetDisplay@TConsoleWindow@@QAAPAUTConsoleDebugDisplay@@XZ
// FUNCTION: SHH360 0x829df7e0 ?SetScale@TTextWrap@TConsole@@QAAXM@Z
// FUNCTION: SHH360 0x829df7e8 ??4TTextWrap@TConsole@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x829df820 ??0cvar@@QAA@XZ
// FUNCTION: SHH360 0x829df850 ?Constants@TGameManager@@SAAAUTConstantContainer@@XZ
// FUNCTION: SHH360 0x829df8a0 ??0TCommandContainer@TConsoleInterface@@QAA@XZ
// FUNCTION: SHH360 0x829df8b8 ??0TVariableContainer@TConsoleInterface@@QAA@XZ
// FUNCTION: SHH360 0x829df938 ??0TConsoleInterface@@QAA@XZ
// FUNCTION: SHH360 0x829e0e78 ??0TDebugString@TConsole@@QAA@XZ
// FUNCTION: SHH360 0x829e0f70 ??0?$THashString@PAUcvar@@$0CF@@@QAA@_NPAU?$THashAllocator@PAUcvar@@@@@Z
// FUNCTION: SHH360 0x829e0fe8 ?TableSize@?$THashString@PAUcvar@@$0CF@@@QBAHXZ
// FUNCTION: SHH360 0x829e0ff0 ??A?$THashString@PAUcvar@@$0CF@@@QBAPBU?$THashNode@PAUcvar@@@@H@Z
// FUNCTION: SHH360 0x829e1060 ??0?$THashString@PAUTConsoleCommand@@$0CF@@@QAA@_NPAU?$THashAllocator@PAUTConsoleCommand@@@@@Z
// FUNCTION: SHH360 0x829e10d8 ??0?$THashString@UTString@@$0CF@@@QAA@_NPAU?$THashAllocator@UTString@@@@@Z
// FUNCTION: SHH360 0x829e1150 ??0?$cvar_type@M@@QAA@PAM@Z
// FUNCTION: SHH360 0x829e11e0 ??0?$cvar_type@H@@QAA@PAH@Z
// FUNCTION: SHH360 0x829e1270 ??0?$cvar_type@_N@@QAA@PA_N@Z
// FUNCTION: SHH360 0x829e1300 ??0?$cvar_type@UTString@@@@QAA@PAUTString@@@Z
// FUNCTION: SHH360 0x829e1390 ??0?$cvar_type@UTColor@@@@QAA@PAUTColor@@@Z
// FUNCTION: SHH360 0x829e14c0 ?Compare@?$THashString@PAUcvar@@$0CF@@@QBA_NPBD0@Z
// FUNCTION: SHH360 0x829e15c0 ?Compare@?$THashString@PAUTConsoleCommand@@$0CF@@@QBA_NPBD0@Z
// FUNCTION: SHH360 0x829e16c0 ?Compare@?$THashString@UTString@@$0CF@@@QBA_NPBD0@Z
// FUNCTION: SHH360 0x829e1720 ??0?$THashNode@PAUTConsoleCommand@@@@QAA@XZ
// FUNCTION: SHH360 0x829e1738 ??0?$THashNode@PAUcvar@@@@QAA@XZ
// FUNCTION: SHH360 0x829e19e8 ?Length@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QBAHXZ
// FUNCTION: SHH360 0x829e1a68 ?Length@?$TArray@PAUTConsoleWindow@@@@QBAHXZ
// FUNCTION: SHH360 0x829e1ae8 ?Length@?$TArray@UTTextWrap@TConsole@@@@QBAHXZ
// FUNCTION: SHH360 0x829e1b68 ?Length@?$TArray@UTDebugString@TConsole@@@@QBAHXZ
// FUNCTION: SHH360 0x829e1b70 ??0TDebugString@TConsole@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x829e1ce8 ?IsPtrType@?$type_utils@UTWrapInfo@TTextWrap@TConsole@@@@SA_NXZ
// FUNCTION: SHH360 0x829e1cf0 ?IsInGlobalHeap@?$type_utils@UTWrapInfo@TTextWrap@TConsole@@@@SA_NABUTWrapInfo@TTextWrap@TConsole@@@Z
// FUNCTION: SHH360 0x829e1cf8 ?IsPtrType@?$type_utils@PAUTConsoleWindow@@@@SA_NXZ
// FUNCTION: SHH360 0x829e1d00 ?IsInGlobalHeap@?$type_utils@PAUTConsoleWindow@@@@SA_NPBUTConsoleWindow@@@Z
// FUNCTION: SHH360 0x829e1d08 ?IsPtrType@?$type_utils@UTTextWrap@TConsole@@@@SA_NXZ
// FUNCTION: SHH360 0x829e1d10 ?IsInGlobalHeap@?$type_utils@UTTextWrap@TConsole@@@@SA_NABUTTextWrap@TConsole@@@Z
// FUNCTION: SHH360 0x829e1d18 ?IsPtrType@?$type_utils@UTDebugString@TConsole@@@@SA_NXZ
// FUNCTION: SHH360 0x829e1d20 ?IsInGlobalHeap@?$type_utils@UTDebugString@TConsole@@@@SA_NABUTDebugString@TConsole@@@Z
// FUNCTION: SHH360 0x829e1d28 ?Begin@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAAPAUTWrapInfo@TTextWrap@TConsole@@XZ
// FUNCTION: SHH360 0x829e1d30 ?End@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAAPAUTWrapInfo@TTextWrap@TConsole@@XZ
// FUNCTION: SHH360 0x829e1dd0 ?Begin@?$TArray@PAUTConsoleWindow@@@@QAAPAPAUTConsoleWindow@@XZ
// FUNCTION: SHH360 0x829e1dd8 ?End@?$TArray@PAUTConsoleWindow@@@@QAAPAPAUTConsoleWindow@@XZ
// FUNCTION: SHH360 0x829e1ec0 ?Begin@?$TArray@UTTextWrap@TConsole@@@@QAAPAUTTextWrap@TConsole@@XZ
// FUNCTION: SHH360 0x829e1ec8 ?End@?$TArray@UTTextWrap@TConsole@@@@QAAPAUTTextWrap@TConsole@@XZ
// FUNCTION: SHH360 0x829e1f78 ?Begin@?$TArray@UTDebugString@TConsole@@@@QAAPAUTDebugString@TConsole@@XZ
// FUNCTION: SHH360 0x829e1f80 ?End@?$TArray@UTDebugString@TConsole@@@@QAAPAUTDebugString@TConsole@@XZ
// FUNCTION: SHH360 0x829e2058 ??$DestroyOpt@PAUTWrapInfo@TTextWrap@TConsole@@@detail@opt@@YAXPAUTWrapInfo@TTextWrap@TConsole@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829e2088 ??$DestroyOpt@PAPAUTConsoleWindow@@@detail@opt@@YAXPAPAUTConsoleWindow@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829e20c0 ??$DestroyOpt@PAUTTextWrap@TConsole@@@detail@opt@@YAXPAUTTextWrap@TConsole@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829e2150 ??$DestroyOpt@PAUTDebugString@TConsole@@@detail@opt@@YAXPAUTDebugString@TConsole@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829e2158 ?Begin@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QBAPBUTWrapInfo@TTextWrap@TConsole@@XZ
// FUNCTION: SHH360 0x829e2160 ?End@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QBAPBUTWrapInfo@TTextWrap@TConsole@@XZ
// FUNCTION: SHH360 0x829e2178 ??$UninitializedCopyOpt@PAPAUTConsoleWindow@@PAPAU1@@detail@opt@@YAXPAPAUTConsoleWindow@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829e21a0 ??$placement_new@UTWrapInfo@TTextWrap@TConsole@@U123@@@YAPAUTWrapInfo@TTextWrap@TConsole@@PAXABU012@@Z
// FUNCTION: SHH360 0x829e21c8 ??$MoveOpt@PAUTConsoleWindow@@@detail@opt@@YAXPAPAUTConsoleWindow@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829e2260 ??0cvfloat@@QAA@PAM@Z
// FUNCTION: SHH360 0x829e2420 ??0cvint@@QAA@PAH@Z
// FUNCTION: SHH360 0x829e2588 ??0cvbool@@QAA@PA_N@Z
// FUNCTION: SHH360 0x829e2758 ??0cvstring@@QAA@PAUTString@@@Z
// FUNCTION: SHH360 0x829e2898 ??0cvcolor@@QAA@PAUTColor@@@Z
// FUNCTION: SHH360 0x829e2c38 ??_GTConsoleCommand@@QAAPAXI@Z
// FUNCTION: SHH360 0x829e2c90 ??0TConsoleCommandHelp@@QAA@XZ
// FUNCTION: SHH360 0x829e2cf0 ??0TConsoleCommandListVars@@QAA@XZ
// FUNCTION: SHH360 0x829e2d50 ??0TConsoleCommandSavePrefs@@QAA@XZ
// FUNCTION: SHH360 0x829e2db0 ??0TConsoleCommandSaveVars@@QAA@XZ
// FUNCTION: SHH360 0x829e38b0 ??_G?$THashAllocator@PAUcvar@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x829e3928 ??_G?$THashAllocator@PAUTConsoleCommand@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x829e3bb0 ??A?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAAAAUTWrapInfo@TTextWrap@TConsole@@H@Z
// FUNCTION: SHH360 0x829e3bb8 ??A?$TArray@PAUTConsoleWindow@@@@QAAAAPAUTConsoleWindow@@H@Z
// FUNCTION: SHH360 0x829e3bc0 ??A?$TArray@UTTextWrap@TConsole@@@@QAAAAUTTextWrap@TConsole@@H@Z
// FUNCTION: SHH360 0x829e3bc8 ??A?$TArray@UTDebugString@TConsole@@@@QAAAAUTDebugString@TConsole@@H@Z
// FUNCTION: SHH360 0x829e3cf8 ??$Destroy@PAUTWrapInfo@TTextWrap@TConsole@@@opt@@YAXPAUTWrapInfo@TTextWrap@TConsole@@0@Z
// FUNCTION: SHH360 0x829e3d00 ??$Destroy@PAPAUTConsoleWindow@@@opt@@YAXPAPAUTConsoleWindow@@0@Z
// FUNCTION: SHH360 0x829e3d08 ??$Destroy@PAUTTextWrap@TConsole@@@opt@@YAXPAUTTextWrap@TConsole@@0@Z
// FUNCTION: SHH360 0x829e3d38 ??$Destroy@PAUTDebugString@TConsole@@@opt@@YAXPAUTDebugString@TConsole@@0@Z
// FUNCTION: SHH360 0x829e3de8 ??$UninitializedCopy@PAPAUTConsoleWindow@@PAPAU1@@opt@@YAXPAPAUTConsoleWindow@@00@Z
// FUNCTION: SHH360 0x829e3ec0 ??$UninitializedCopyOpt@PAUTWrapInfo@TTextWrap@TConsole@@PAU123@@detail@opt@@YAXPAUTWrapInfo@TTextWrap@TConsole@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829e3ef8 ??$Move@PAPAUTConsoleWindow@@PAPAU1@@opt@@YAXPAPAUTConsoleWindow@@00@Z
// FUNCTION: SHH360 0x829e40b0 ??$UninitializedCopyOpt@PAUTDebugString@TConsole@@PAU12@@detail@opt@@YAXPAUTDebugString@TConsole@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829e4130 ??$MoveOpt@PAUTWrapInfo@TTextWrap@TConsole@@PAU123@@detail@opt@@YAXPAUTWrapInfo@TTextWrap@TConsole@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829e4168 ??$MoveOpt@PAUTDebugString@TConsole@@PAU12@@detail@opt@@YAXPAUTDebugString@TConsole@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829e6608 ??$UninitializedCopy@PAUTWrapInfo@TTextWrap@TConsole@@PAU123@@opt@@YAXPAUTWrapInfo@TTextWrap@TConsole@@00@Z
// FUNCTION: SHH360 0x829e6760 ??$UninitializedCopy@PAUTDebugString@TConsole@@PAU12@@opt@@YAXPAUTDebugString@TConsole@@00@Z
// FUNCTION: SHH360 0x829e6790 ??$Move@PAUTWrapInfo@TTextWrap@TConsole@@PAU123@@opt@@YAXPAUTWrapInfo@TTextWrap@TConsole@@00@Z
// FUNCTION: SHH360 0x829e67d0 ??$Move@PAUTDebugString@TConsole@@PAU12@@opt@@YAXPAUTDebugString@TConsole@@00@Z
// FUNCTION: SHH360 0x829e6800 ??0TTextWrap@TConsole@@QAA@HM@Z
// FUNCTION: SHH360 0x829e6ae0 ??0CommandImpl@TConsole@@QAA@XZ
// FUNCTION: SHH360 0x829e7088 ?RemoveItem@?$TArray@PAUTConsoleWindow@@@@QAA_NABQAUTConsoleWindow@@@Z
// FUNCTION: SHH360 0x829e76b8 ?Reserve@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAAXH@Z
// FUNCTION: SHH360 0x829e8488 ??0VariableImpl@TConsole@@QAA@XZ
// FUNCTION: SHH360 0x829e87f0 ??_ETConsole@@WFE@AAPAXI@Z
// FUNCTION: SHH360 0x829e87f8 ?Render@TConsole@@WFE@AAXXZ
// FUNCTION: SHH360 0x829e8d20 ?OnMapUnload@TConsole@@WFE@AAXXZ
// FUNCTION: SHH360 0x829eb5f8 ?AccumulateData@?$THashString@UTString@@$0CF@@@QBAXAAU?$TArray@UTString@@@@@Z
// FUNCTION: SHH360 0x829ec2e0 ??$placement_new@UTTextWrap@TConsole@@U12@@@YAPAUTTextWrap@TConsole@@PAXABU01@@Z
// FUNCTION: SHH360 0x829ec2f8 ??$UninitializedCopyOpt@PAUTTextWrap@TConsole@@PAU12@@detail@opt@@YAXPAUTTextWrap@TConsole@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829ec3e8 ??$MoveOpt@PAUTTextWrap@TConsole@@PAU12@@detail@opt@@YAXPAUTTextWrap@TConsole@@00U?$IsPODTag@$0A@@01@@Z
