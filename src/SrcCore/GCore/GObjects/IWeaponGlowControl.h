#ifndef IWEAPONGLOWCONTROL_H
#define IWEAPONGLOWCONTROL_H

#include "IEntity.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct IWeapon;
struct TInstRenderData;

struct IWeaponGlowControl : public IEntity
{
	INSTANCE_DECLARE(IWeaponGlowControl, IEntity, true) // FUNCTION: SHH 0x1044e200 // FUNCTION: SHH 0x1044e230 // FUNCTION: SHH 0x1044e2c0 // FUNCTION: SHH 0x1044e2f0 // FUNCTION: SHH 0x1044e310 // FUNCTION: SHH360 0x824ae020 // FUNCTION: SHH360 0x824ae058 // FUNCTION: SHH360 0x824ae0e8 // FUNCTION: SHH360 0x824ae008 // FUNCTION: SHH360 0x824ae018
protected:
	TArray<IInstancePtr<IWeapon> > m_dPickups;
	TArray<bool> m_dSaveBlockingState;
public:
	IWeaponGlowControl(); // iweaponglowcontrol.cpp:9
#ifdef _XBOX
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
#else
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // iweaponglowcontrol.cpp:15
#endif
	virtual void Prop_Serialize(); // override, iweaponglowcontrol.cpp:29
	virtual void Trigger(); // override, iweaponglowcontrol.cpp:40
	virtual void UnTrigger(); // override, iweaponglowcontrol.cpp:58

};

#endif
