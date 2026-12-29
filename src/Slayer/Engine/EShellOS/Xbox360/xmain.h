
#ifndef XMAIN_H
#define XMAIN_H
#ifdef _XBOX
#include "../ShellInclude.h"
#include "../../../StdGlobal/StdGlobalShell.h"
struct TRefFile;
char* StrIStr(const char* pStr, const char* pSubStr);
struct TShellImplementation;
extern TShellImplementation* gShell;
#include "../../../StdOS/PC/Exceptions.h"

inline bool TShellInterface::DoesPlatformReboot() { return true; } // FUNCTION: SHH360 0x82808bf0
inline int TShellInterface::QueryBaseMemory() { return 0; } // FUNCTION: SHH360 0x82808bf8
inline bool TShellInterface::PasteToClipboard(const TString& text) { return true; } // FUNCTION: SHH360 0x82808c00
inline void TShellInterface::DisplayQueuedWarnings() { } // FUNCTION: SHH360 0x82808c08
inline void TShellInterface::SetFloatingPointState() { } // FUNCTION: SHH360 0x82808c10
inline bool TShellInterface::GetMemory(int& allocated, int& available) { return true; } // FUNCTION: SHH360 0x82808c18
inline void TShellInterface::SetTitle(const TString& title) { } // FUNCTION: SHH360 0x82808c20
inline void TShellInterface::Relaunch(const TString& parameters) { } // FUNCTION: SHH360 0x82808c28
inline void TShellInterface::SetLogName(const TString& name, bool clear, bool disable) { } // FUNCTION: SHH360 0x82808c30
inline void* TShellInterface::GetWindowHandle() { return 0; } // FUNCTION: SHH360 0x82808c38
inline void TShellInterface::GetWindowRectangle(TRectangle& rectangle) { } // FUNCTION: SHH360 0x82808c40
inline void* TShellInterface::GetInstanceHandle() { return 0; } // FUNCTION: SHH360 0x82808c48
inline void TShellInterface::GetDirectory(char* pDst, unsigned int pDirType) { } // FUNCTION: SHH360 0x82808c50
inline TRectangle TShellInterface::GetWindowPlacement() { return TRectangle(0.0f, 0.0f, 0.0f, 0.0f); } // FUNCTION: SHH360 0x82808c58
inline void TShellInterface::Message(const TString& name) { } // FUNCTION: SHH360 0x82808c78
inline void TShellInterface::SetWindowSize(int width, int height) { } // FUNCTION: SHH360 0x82808c80
inline void TShellInterface::ChangedResolution() { } // FUNCTION: SHH360 0x82808c88
inline void TShellInterface::RestoreFocus() { } // FUNCTION: SHH360 0x82808c90
inline void TShellInterface::Quit() { } // FUNCTION: SHH360 0x82808c98
inline const char* TShellInterface::GetAttractModeMoviePath() { return 0; } // FUNCTION: SHH360 0x82808ca0
inline void TShellInterface::SetLaunchParameterList(const TString& params) { } // FUNCTION: SHH360 0x82808ca8
inline void TShellInterface::AddPanicCondition(const TString& string) { } // FUNCTION: SHH360 0x82808cb0
inline void TShellInterface::LostContext() { } // FUNCTION: SHH360 0x82808cb8





struct TShellImplementation : public TShellInterface
{
	virtual void GetEngineWindowHandle(void* pwnd) { } // FUNCTION: SHH360 0x828099f8
	virtual void SetMode(ShellModeType mode) { } // FUNCTION: SHH360 0x82809a00
	virtual void GetEngineWindowPos(long& X, long& Y) { } // FUNCTION: SHH360 0x82809a08
	virtual void GetEngineWindowRect(long& X, long& Y, long& width, long& height) { } // FUNCTION: SHH360 0x82809a10

	virtual bool DoesPlatformReboot() { return true; } // FUNCTION: SHH360 0x82809a18
	virtual int QueryBaseMemory() { return 0; } // FUNCTION: SHH360 0x82809a20
	virtual bool PasteToClipboard(const TString& text) { return true; } // FUNCTION: SHH360 0x82809a28
	virtual void DisplayQueuedWarnings() { } // FUNCTION: SHH360 0x82809a30
	virtual void SetFloatingPointState() { } // FUNCTION: SHH360 0x82809a38
	virtual bool GetMemory(int& allocated, int& available) { return false; } // FUNCTION: SHH360 0x82809a40
	virtual void SetTitle(const TString& title) { } // FUNCTION: SHH360 0x82809a48
	virtual void Relaunch(const TString& parameters) { } // FUNCTION: SHH360 0x82809a50
	virtual void SetLogName(const TString& name, bool clear, bool disable);
	virtual void* GetWindowHandle() { return 0; } // FUNCTION: SHH360 0x82809a58
	virtual void GetWindowRectangle(TRectangle& rectangle) { } // FUNCTION: SHH360 0x82809a60
	virtual void* GetInstanceHandle() { return 0; } // FUNCTION: SHH360 0x82809a68
	virtual TRectangle GetWindowPlacement() { return TRectangle(0.0f, 0.0f, 0.0f, 0.0f); } // FUNCTION: SHH360 0x82809a70
	virtual void Message(const TString& name) { } // FUNCTION: SHH360 0x82809a90
	virtual void SetWindowSize(int width, int height) { } // FUNCTION: SHH360 0x82809a98
	virtual void ChangedResolution() { } // FUNCTION: SHH360 0x82809aa0
	virtual void RestoreFocus() { } // FUNCTION: SHH360 0x82809aa8
	virtual void Quit() { } // FUNCTION: SHH360 0x82809ab0
	virtual void LostContext() { } // FUNCTION: SHH360 0x82809ab8
};
#endif
#endif
