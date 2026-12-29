#ifndef SHV_SHELL_COSTUMESCRIPT_H
#define SHV_SHELL_COSTUMESCRIPT_H

#include "SHV_UIScript.h"

namespace _UI
{
struct TUICostumeScript : public TUISilentHillScript
{
	TUICostumeScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUICostumeScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("CostumeScript"); } // FUNCTION: SHH 0x10ee3ca0 // FUNCTION: SHH360 0x82ba4a50
	RTTI_DECLARE(TUICostumeScript, TUISilentHillScript) // FUNCTION: SHH 0x10ee3ce0 // FUNCTION: SHH 0x10ee3d10 // FUNCTION: SHH 0x10ee3d90 // FUNCTION: SHH 0x10ee3dc0 // FUNCTION: SHH360 0x82ba5290 // FUNCTION: SHH360 0x82ba52c8 // FUNCTION: SHH360 0x82ba5358 // FUNCTION: SHH360 0x82ba4a98
	virtual void Init();
	virtual bool Call(TIDString);
};
}

#endif
