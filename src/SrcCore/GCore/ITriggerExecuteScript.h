#ifndef ITRIGGEREXECUTESCRIPT_H
#define ITRIGGEREXECUTESCRIPT_H

#include "IEntity.h"
#include "IInstancePtr.hpp"

struct ICharacter;

struct ITriggerExecuteScript : public IEntity
{














	INSTANCE_DECLARE(ITriggerExecuteScript, IEntity, true) // FUNCTION: SHH 0x1084c960 // FUNCTION: SHH 0x1084c990 // FUNCTION: SHH 0x1084ca20 // FUNCTION: SHH 0x1084ca50 // FUNCTION: SHH 0x1084ca70 // FUNCTION: SHH360 0x82771fa8 // FUNCTION: SHH360 0x82771fe0 // FUNCTION: SHH360 0x82772070 // FUNCTION: SHH360 0x82771f90 // FUNCTION: SHH360 0x82771fa0
protected:
	IInstancePtr<ICharacter> m_pCharacter;
	TString m_ScriptName;

public:
	ITriggerExecuteScript();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void Prop_Serialize();
	virtual void Trigger();
};

#endif
