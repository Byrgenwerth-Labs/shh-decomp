#ifndef SHV_IMASTERCAMERASILENTHILL_H
#define SHV_IMASTERCAMERASILENTHILL_H

#include "../../SrcCore/GCore/GObjects/ICameraControl.h"


























































struct ICameraControlManagerSilentHill : public ICameraControlManager
{
	INSTANCE_DECLARE(ICameraControlManagerSilentHill, ICameraControlManager, false) // FUNCTION: SHH 0x10d38b50 // FUNCTION: SHH 0x10d38b80 // FUNCTION: SHH 0x10d38c20 // FUNCTION: SHH 0x10d38c50 // FUNCTION: SHH 0x10d38c70 // FUNCTION: SHH360 0x82a82ae0 // FUNCTION: SHH360 0x82a82b18 // FUNCTION: SHH360 0x82a82ba8 // FUNCTION: SHH360 0x82a80fe8 // FUNCTION: SHH360 0x82a80ff8


	ICameraControlManagerSilentHill();
	virtual ~ICameraControlManagerSilentHill();



	virtual short Prop_SerializeNumberOfControllerItems() { return 40; } // FUNCTION: SHH 0x10d38c80 // FUNCTION: SHH360 0x82a81000
	virtual void Prop_SerializeControllerItems(TScriptDef* pScriptDef);
	virtual void SetTrait(unsigned int nTrait, TCameraControlComponentController& Dst);
	virtual void CopyTrait(const unsigned int Trait, const TCameraControlComponentBase& Src, TCameraControlComponentController& Dst);
	virtual TCameraControlComponentBase* SetupInstanceController(TXMLPropertyFormatter& f, const char* name);
	virtual void AddDefaultCameras();
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags);
};



#endif
