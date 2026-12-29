#ifndef IAUDIOBOUND_H
#define IAUDIOBOUND_H

#include "GObjects/IEntity.h"
#include "GObjects/GOTypes.h"












struct IAudioBound : public IEntity
{
	INSTANCE_DECLARE(IAudioBound, IEntity, true)

	IAudioBound();
	virtual ~IAudioBound() {}
	virtual bool Init();
	void SlayEd_Init();
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	bool SlayEd_IsLinkable() const { return true; }
	virtual void Prop_Serialize();
	void DisplayDebugInfo();
	TCollisionBound& GetBound() { return mBound; }

protected:
	TCollisionBound mBound;
};

#endif
