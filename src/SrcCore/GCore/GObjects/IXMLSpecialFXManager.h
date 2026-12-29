#ifndef IXMLSPECIALFXMANAGER_H
#define IXMLSPECIALFXMANAGER_H

#include "IEntity.h"

struct IXMLSpecialFXTrigger : public IEntity
{
















	INSTANCE_DECLARE(IXMLSpecialFXTrigger, IEntity, true) // FUNCTION: SHH 0x1073cf10 // FUNCTION: SHH 0x1073cf40 // FUNCTION: SHH 0x1073cfd0 // FUNCTION: SHH 0x1073d000 // FUNCTION: SHH 0x1073d020 // FUNCTION: SHH360 0x823ed3e0 // FUNCTION: SHH360 0x823ed418 // FUNCTION: SHH360 0x823ed4a8 // FUNCTION: SHH360 0x823ecf28 // FUNCTION: SHH360 0x823ecf38
	virtual void Prop_Serialize();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& list);

protected:
	TString m_xmlEffectName[4];
};

#endif
