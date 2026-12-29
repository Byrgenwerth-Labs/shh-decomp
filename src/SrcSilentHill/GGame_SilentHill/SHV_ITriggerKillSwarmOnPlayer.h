#ifndef SHV_ITRIGGERKILLSWARMONPLAYER_H
#define SHV_ITRIGGERKILLSWARMONPLAYER_H

#include "IEntity.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct ITriggerKillSwarmOnPlayer : public IEntity
{
	INSTANCE_DECLARE(ITriggerKillSwarmOnPlayer, IEntity, true) // FUNCTION: SHH 0x10e393a0 // FUNCTION: SHH 0x10e393d0 // FUNCTION: SHH 0x10e39460 // FUNCTION: SHH 0x10e39490 // FUNCTION: SHH 0x10e394b0 // STUB: SHH360 0x82afae98 // STUB: SHH360 0x82afaed0 // STUB: SHH360 0x82afaf60 // STUB: SHH360 0x82afa750 // STUB: SHH360 0x82afa760
	ITriggerKillSwarmOnPlayer() {}
	virtual void Trigger(); // override, shv_itriggerkillswarmonplayer.cpp:15
	virtual const char* SlayEd_QueryDrawSpriteID(); // shv_itriggerkillswarmonplayer.cpp:35
}; // sizeof 0x210

#endif
