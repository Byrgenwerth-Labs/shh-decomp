#ifndef SHV_SHELL_LOADINGSCREEN_H
#define SHV_SHELL_LOADINGSCREEN_H

#include "SHV_UIScript.h"

namespace _UI { struct TUIScriptInterface; }
struct TString;
struct TTrivialMemoryPool;
struct TTypeInfoPrim;

namespace _UI
{
struct TUILoadingScreenScript : public TUIScript
{
	TUILoadingScreenScript(TUIScriptInterface* pMasterScript);
	virtual ~TUILoadingScreenScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("LoadingScreenScript"); } // FUNCTION: SHH 0x10d99340 // FUNCTION: SHH360 0x82aca0b8
	RTTI_DECLARE(TUILoadingScreenScript, TUIScript) // FUNCTION: SHH 0x10d99380 // FUNCTION: SHH 0x10d993b0 // FUNCTION: SHH 0x10d99430 // FUNCTION: SHH 0x10d99460 // FUNCTION: SHH360 0x82aca148 // FUNCTION: SHH360 0x82aca180 // FUNCTION: SHH360 0x82aca210 // FUNCTION: SHH360 0x82aca100
	virtual void Init();
	virtual void InitInLevel();
	virtual bool Call(TIDString);
	bool IsTitleScreenActive() const { return m_bTitleScreenActive; }
protected:
	void InitializeTips();
	void GetNextTip(TIDString& nextTip);
	void GetTipListFromLevel(TArray<TIDString>& dPossibleTipList, const TString& levelName);
	void LockAllTipsIntoMemoryPool();
	void CleanupMemoryPool();
	void LoadSplashScreenIntoMemoryPool();
	void RemoveSplashScreenFromMemoryPool();
private:
	TArray<TIDString> m_dPossibleTipList;
	TTrivialMemoryPool* m_pLoadingScreenPool;
	TIDString m_lastTip;
	TIDString m_lastTip2;
	bool m_bTitleScreenActive;
};

}

#endif
