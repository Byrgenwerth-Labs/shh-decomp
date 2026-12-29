#ifndef SHV_IPICKUPSILENTHILL_H
#define SHV_IPICKUPSILENTHILL_H

#include "IPickup.h"






struct IPickupSilentHill : public IPickup
{
	INSTANCE_DECLARE(IPickupSilentHill, IPickup, true) // FUNCTION: SHH 0x10dd70b0 // FUNCTION: SHH 0x10dd70e0 // FUNCTION: SHH 0x10dd7180 // FUNCTION: SHH 0x10dd71b0 // FUNCTION: SHH 0x10dd71d0 // FUNCTION: SHH360 0x82aee580 // FUNCTION: SHH360 0x82aee5b8 // FUNCTION: SHH360 0x82aee648 // FUNCTION: SHH360 0x82aee270 // FUNCTION: SHH360 0x82aee280

	IPickupSilentHill();
#ifdef _XBOX
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
#else
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
#endif
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void BeHeld(ICharacter* pCharacter, bool bShow);
};

#endif
