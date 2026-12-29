#ifndef CONSOLEBASE_H
#define CONSOLEBASE_H

#include "../../../StdGlobal/EGlobalConsoleInterface.h"
#include "../../../Standard/StdDynArray.hpp"
#include "StdHashString.h"

#ifdef _XBOX
#include <xtl.h>
#else
#include <windows.h>
#endif

struct _iobuf;

struct TConsoleBase : public TConsoleInterface
{
	static const unsigned int THashSize = 37;
	typedef THashString<cvar *,37> TVariable;
	typedef THashNode<cvar *> TVariableNode;
	typedef THashString<TConsoleCommand *,37> TCommand;
	typedef THashNode<TConsoleCommand *> TCommandNode;
	typedef THashString<TString,37> TUnprocessedString;
	struct VariableFinalImpl : public TConsoleInterface::TVariableContainer
	{
		VariableFinalImpl();
		virtual ~VariableFinalImpl();
		virtual unsigned int Count() const;
		virtual const cvar* const Get(const char* const name) const;
		virtual bool GetValue(const TString& name, TString* outValue) const;
		virtual void SetDelayed(const char* const name, const char* const value, const bool addToUnprocessed);
		virtual bool AddVariable(const char* const name, bool* varRef, const char* const description, void (*onchange)(void*), const bool pack);
		virtual bool AddVariable(const char* const name, TString* varRef, const char* const description, void (*onchange)(void*), const bool pack);
		virtual bool AddVariable(const char* const name, float* varRef, const char* const description, void (*onchange)(void*), const bool pack, const float low, const float high);
		virtual bool AddVariable(const char* const name, int* varRef, const char* const description, void (*onchange)(void*), const bool pack, const int low, const int high);
		virtual bool AddVariable(const char* const name, TColor* varRef, const char* const description, void (*onchange)(void*), const bool pack);














































		virtual void GetList(TArray<TString>& outList) const {} // FUNCTION: SHH 0x10f58810 // FUNCTION: SHH360 0x829e77c8
		virtual void GetByPattern(const char* const pattern, TArray<TString>& outList) {} // FUNCTION: SHH 0x10f58820 // FUNCTION: SHH360 0x829e77d0
		virtual bool SetOrPrint(const char* const name, const char* const value) { return false; } // FUNCTION: SHH 0x10f58830 // FUNCTION: SHH360 0x829e77d8
		virtual void GetSortedList(TArray<TString>* lpdVariables) const;
		void Insert(const char* const name, cvar* value);
		bool Exists(const char* const name) const;
		void LateUpdate(const char* const name, cvar* variable);
		void ReportUnprocessed();
		void Initialize();
	protected:
		void InitCvar(cvar* variable, const char* const name, const char* const description, void (*onchange)(void*), const bool pack);
		THashString<cvar *,37> m_Variables;
		THashString<TString,37> m_Unprocessed;
	};
	struct CommandFinalImpl : public TConsoleInterface::TCommandContainer
	{
		CommandFinalImpl();
		virtual ~CommandFinalImpl();
		virtual unsigned int Count() const;
		virtual TConsoleCommand* Get(const char* const lpszName);
		virtual void AddCommand(const char* const lpszName, TConsoleCommand* lpCommand);
		virtual void AddCommand(const char* const lpszName, TConsoleCommand* lpCommand, const bool Overwrite, const bool DeleteOld);
		void CreateCommands();












		virtual void GetCommandStrings(TArray<TString>& outStrings) const {} // FUNCTION: SHH 0x10f58740 // FUNCTION: SHH360 0x829e69b8
	protected:
		THashString<TConsoleCommand *,37> m_Commands;
	};
	TConsoleBase();
	virtual ~TConsoleBase();
	virtual void Shutdown();
	virtual void ExecLine(const char* lpszLine, bool fEcho);
	virtual bool ExecFile(const char* lpszFile, const bool dvdErrorTest);


















	virtual void ProcessInput() {} // FUNCTION: SHH 0x10f59580 // FUNCTION: SHH360 0x829df968

	virtual void Render() { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59590 // FUNCTION: SHH360 0x829df970
	virtual void RenderWindows() { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59650 // FUNCTION: SHH360 0x829df9e0

	virtual void ScriptStartup() {} // FUNCTION: SHH 0x10f59710 // FUNCTION: SHH360 0x829dfa50
	virtual void ScriptShutdown();
	virtual void ReportUnprocessed();


	virtual TConsoleWindow* GetDebugWindow(const char*) { ASSERTMSG(FALSE, "Don't want this to hit!"); return 0; } // FUNCTION: SHH 0x10f59720 // FUNCTION: SHH360 0x829dfa58
	virtual TConsoleDebugDisplay* GetDebugWindowDisplay(const char* pWindowName) { ASSERTMSG(FALSE, "Don't want this to hit!"); return 0; } // FUNCTION: SHH 0x10f597e0 // FUNCTION: SHH360 0x829dfad0

	virtual void* AddDebugDisplay(char* lpszName, TConsoleDebugDisplay* lpDisplay, unsigned int ulFlags, unsigned int ulKey1, bool fCtrl, bool fAlt) { ASSERTMSG(FALSE, "Don't want this to hit!"); return 0; } // FUNCTION: SHH 0x10f598a0 // FUNCTION: SHH360 0x829dfb48
	virtual void RemoveDebugDisplayAndFreeMemoryAndFreeMemory(TConsoleDebugDisplay* lpDisplay) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59960 // FUNCTION: SHH360 0x829dfbc0
	virtual bool VisibleDebugDisplay(void*) { ASSERTMSG(FALSE, "Don't want this to hit!"); return false; } // FUNCTION: SHH 0x10f59a20 // FUNCTION: SHH360 0x829dfc30
	virtual void ShowDebugDisplay(void*, bool) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59ae0 // FUNCTION: SHH360 0x829dfca8
	virtual void SizeDebugDisplay(void*, int, int) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59ba0 // FUNCTION: SHH360 0x829dfd18
	virtual void MoveDebugDisplay(void*, int, int) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59c60 // FUNCTION: SHH360 0x829dfd88
	virtual void DockDebugDisplay(void*, unsigned int) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59d20 // FUNCTION: SHH360 0x829dfdf8
	virtual void DrawDebugString(void*, const char*, const TVector2&, const TColor&, DBGALIGN) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59de0 // FUNCTION: SHH360 0x829dfe68
	virtual bool DrawRectangle(const TRectangle* pRect, bool fill, TColor& color, bool alphaBlend, float depth, bool ignoreDepthRead) { ASSERTMSG(FALSE, "Don't want this to hit!"); return false; } // FUNCTION: SHH 0x10f59ea0 // FUNCTION: SHH360 0x829dfed8
	virtual bool DrawRectangles(TRectangle* pRects, TColor* rgColors, int nRects) { ASSERTMSG(FALSE, "Don't want this to hit!"); return false; } // FUNCTION: SHH 0x10f59f60 // FUNCTION: SHH360 0x829dff50
	virtual void SetStyle(void*, unsigned int) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f5a020 // FUNCTION: SHH360 0x829dffc8

	virtual void printf(const char*) {} // FUNCTION: SHH 0x10f5a0e0 // FUNCTION: SHH360 0x829e0038
	virtual void printf(const TString& str) {} // FUNCTION: SHH 0x10f5a0f0 // FUNCTION: SHH360 0x829e0040

	virtual bool GetActive() { return false; } // FUNCTION: SHH 0x10f5a100 // FUNCTION: SHH360 0x829e0048
	virtual bool GetMini() { return false; } // FUNCTION: SHH 0x10f5a110 // FUNCTION: SHH360 0x829e0050
	virtual TVector2 GetTextExtents() const { return TVector2(0.0f, 0.0f); } // FUNCTION: SHH 0x10f5a120 // FUNCTION: SHH360 0x829e0058
	virtual void SetActive(bool, bool bMini) {} // FUNCTION: SHH 0x10f5a160 // FUNCTION: SHH360 0x829e0070
	virtual void SavePreferences();
	virtual void SaveVariables();
	virtual void LoadVariables();
	virtual void ReloadVariables();


	virtual void SetCommandLine(const char* commandLine) {} // FUNCTION: SHH 0x10f5a170 // FUNCTION: SHH360 0x829e0078
	virtual void ParseCommandLine(const TArray<TString>& dArg);
	virtual void OnVariableChange(cvar* lpcv);


	virtual TConsoleWindow* GetMovingWindow() const { ASSERTMSG(FALSE, "Don't want this to hit!"); return 0; } // FUNCTION: SHH 0x10f5a180 // FUNCTION: SHH360 0x829e0080
	virtual void SetMovingWindow(TConsoleWindow* lpControl) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f5a240 // FUNCTION: SHH360 0x829e00f8
	virtual TConsoleWindow* GetSizingWindow() const { ASSERTMSG(FALSE, "Don't want this to hit!"); return 0; } // FUNCTION: SHH 0x10f5a300 // FUNCTION: SHH360 0x829e0168
	virtual void SetSizingWindow(TConsoleWindow* lpControl) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f5a3c0 // FUNCTION: SHH360 0x829e01e0

	virtual TConsoleWindow* GetConsoleWindow() { return 0; } // FUNCTION: SHH 0x10f5a480 // FUNCTION: SHH360 0x829e0250
	void Initialize();
protected:





	virtual void SaveWindowSettings(_iobuf*, TConsoleWindow*) {} // FUNCTION: SHH 0x10f5a490 // FUNCTION: SHH360 0x829e0258
	int m_iStepping;
	bool m_fInFile;
	TString m_relativeVarsPath;
};

#endif
