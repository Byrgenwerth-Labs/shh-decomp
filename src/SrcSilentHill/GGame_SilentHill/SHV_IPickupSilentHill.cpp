// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <SrcCore\GCore\GObjects\InstanceManager.h>
#else
#include "InstanceManager.h"
#endif
#include "SHV_IPickupSilentHill.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
INSTANCE_IMPLEMENT(IPickupSilentHill, IPickup) // FUNCTION: SHH 0x10dd6f40 // FUNCTION: SHH 0x10dd6f50 // FUNCTION: SHH 0x10dd6f60 // FUNCTION: SHH 0x10dd6f70 // FUNCTION: SHH 0x10dd6f80 // FUNCTION: SHH360 0x82aee1b8 // FUNCTION: SHH360 0x82aee1c8 // FUNCTION: SHH360 0x82aee1d8 // FUNCTION: SHH360 0x82aee1e0 // FUNCTION: SHH360 0x82aee1f0
IPickupSilentHill::IPickupSilentHill() // FUNCTION: SHH 0x10dd6fc0 // FUNCTION: SHH360 0x82aee220
{

}




bool IPickupSilentHill::Init() // FUNCTION: SHH 0x10dd6fe0 // FUNCTION: SHH360 0x82aee290
{
	if (!Parent::Init())
		return false;

	return true;
}




void IPickupSilentHill::Prop_Serialize() // FUNCTION: SHH 0x10dd7000 // FUNCTION: SHH360 0x82aee2c0
{
	Parent::Prop_Serialize();
}




void IPickupSilentHill::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10dd7020 // FUNCTION: SHH360 0x82aee2c8
{
#ifndef _XBOX
	Parent::SlayEd_QueryDrawInfo(dList);
#endif
}




void IPickupSilentHill::BeHeld(ICharacter* pCharacter, bool bShow) // FUNCTION: SHH 0x10dd7040 // FUNCTION: SHH360 0x82aee2d0
{
	Parent::BeHeld(pCharacter, bShow);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10dd71e0 ??_EIPickupSilentHill@@UAEPAXI@Z // FUNCTION: SHH360 0x82aee680
// FUNCTION: SHH 0x10dd7570 ??_G?$TScriptDefTemplate@UIPickupSilentHill@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82aee4f8

// FUNCTION: SHH 0x10dd7220 // FUNCTION: SHH360 0x82aee320
// FUNCTION: SHH 0x10dd73a0 // FUNCTION: SHH360 0x82aee6d0
// FUNCTION: SHH 0x10dd73d0 // FUNCTION: SHH360 0x82aee3f8

// FUNCTION: SHH360 0x82aee1b0 ??1?$TScriptDefTemplate@UIPickupSilentHill@@@@UAA@XZ
// FUNCTION: SHH360 0x82aee260 ?GetRTTIName@IPickupSilentHill@@SAPBDXZ
// FUNCTION: SHH360 0x82aee288 ??1IPickupSilentHill@@UAA@XZ
// FUNCTION: SHH360 0x82aee2d8 ??0?$TScriptDefTemplate@UIPickupSilentHill@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82aee548 ?GetRTTI@IPickupSilentHill@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x83197078 static ??__E__s_IPickupSilentHillScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0600 static ??__F__s_IPickupSilentHillScriptDef@@YAXXZ
