#ifndef CONSOLECOMMANDS_H
#define CONSOLECOMMANDS_H

#include "../../../Standard/StdString.h"
#include "../../../StdGlobal/EGlobalConsoleInterface.h"

struct TConsoleCommandHelp : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Get a list of available commands"; } // FUNCTION: SHH 0x10f58790 // FUNCTION: SHH360 0x829e2ce0
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandListVars : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Get a list of available console variables"; } // FUNCTION: SHH 0x10f587b0 // FUNCTION: SHH360 0x829e2d40
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandSet : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Set a console variable"; } // FUNCTION: SHH 0x10f61290 // FUNCTION: SHH360 0x829ecc98
	TConsoleCommandSet();
	virtual bool Execute(const TArray<TString>& dArgs);
	virtual void GetCompletions(char* lpszCmd, TArray<TString>* lpdMatches);
};

struct TConsoleCommandShow : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Set a console variable"; } // FUNCTION: SHH 0x10f612b0 // FUNCTION: SHH360 0x829eca60
	TConsoleCommandShow();
	virtual bool Execute(const TArray<TString>& dArgs);
	virtual void GetCompletions(char* lpszCmd, TArray<TString>* lpdMatches);
};

struct TConsoleCommandMoveWindow : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Move specified console window"; } // FUNCTION: SHH 0x10f612d0 // FUNCTION: SHH360 0x829ecad8
	TConsoleCommandMoveWindow();
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandSizeWindow : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Set specified console window size"; } // FUNCTION: SHH 0x10f612f0 // FUNCTION: SHH360 0x829ecb50
	TConsoleCommandSizeWindow();
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandSavePrefs : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Save out preferences"; } // FUNCTION: SHH 0x10f587d0 // FUNCTION: SHH360 0x829e2da0
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandSaveVars : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Save out console variables"; } // FUNCTION: SHH 0x10f587f0 // FUNCTION: SHH360 0x829e2e00
	virtual bool Execute(const TArray<TString>& dArgs);
};

int AlphaAscendingSortProc(const TString* p1, const TString* p2);

#endif
