#ifndef SHV_IINVESTIGATIONFOCUSSTATE_EXAMINE_H
#define SHV_IINVESTIGATIONFOCUSSTATE_EXAMINE_H

#include "SHV_IInvestigationFocusStates.h"

struct IInvestigationFocusState_Examine : public IInvestigationFocusState
{
	IInvestigationFocusState_Examine();
	virtual void StartState() {} // FUNCTION: SHH 0x10e68a60 // FUNCTION: SHH360 0x82b56b18
	virtual void NextState(TInvestigationInputEnum input) {} // FUNCTION: SHH 0x10e68a70 // FUNCTION: SHH360 0x82b56b20
	virtual bool ProcessInterrupt();
	virtual void ProcessState(TInvestigationInputEnum input, float elapsed);
	virtual void Prop_Serialize(TScriptDef* pDef);
};

#endif
