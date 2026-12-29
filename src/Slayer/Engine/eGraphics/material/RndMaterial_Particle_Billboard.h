#ifndef RNDMATERIAL_PARTICLE_BILLBOARD_H
#define RNDMATERIAL_PARTICLE_BILLBOARD_H

#include "RndMaterial_Particle.h"

struct TRndMaterial_Particle_Billboard : public TRndMaterial_Particle
{
	TRndMaterial_Particle_Billboard();
	virtual ~TRndMaterial_Particle_Billboard();
	virtual unsigned int GetVersion();
};







inline unsigned int TRndMaterial_Particle_Billboard::GetVersion() { return 1; } // FUNCTION: SHH 0x110c6c80 // FUNCTION: SHH360 0x828f0178

#endif
