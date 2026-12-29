#ifndef SHV_ITRIGGERKILLSWARMONPLAYER_H
#define SHV_ITRIGGERKILLSWARMONPLAYER_H

#include "IEntity.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct ITriggerKillSwarmOnPlayer : public IEntity
{
	INSTANCE_DECLARE(ITriggerKillSwarmOnPlayer, IEntity, true) // FUNCTION: SHH 0x10e393a0 // FUNCTION: SHH 0x10e393d0 // FUNCTION: SHH 0x10e39460 // FUNCTION: SHH 0x10e39490 // FUNCTION: SHH 0x10e394b0 // FUNCTION: SHH360 0x82afae98 // FUNCTION: SHH360 0x82afaed0 // FUNCTION: SHH360 0x82afaf60 // FUNCTION: SHH360 0x82afa750 // FUNCTION: SHH360 0x82afa760
	ITriggerKillSwarmOnPlayer() {}
	virtual void Trigger(); // override, shv_itriggerkillswarmonplayer.cpp:15
#ifdef _XBOX
	const char* SlayEd_QueryDrawSpriteID();
#else
	virtual const char* SlayEd_QueryDrawSpriteID(); // shv_itriggerkillswarmonplayer.cpp:35
#endif
}; // sizeof 0x210

#endif
