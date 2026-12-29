#ifndef RNDMATERIAL_PARTICLE_NORMAL_H
#define RNDMATERIAL_PARTICLE_NORMAL_H

#include "RndMaterial_Particle.h"

struct TRndMaterial_Particle_Normal : public TRndMaterial_Particle
{
	TRndMaterial_Particle_Normal();
	virtual ~TRndMaterial_Particle_Normal();
	virtual unsigned int GetVersion();
};







inline unsigned int TRndMaterial_Particle_Normal::GetVersion() { return 1; } // FUNCTION: SHH 0x110c6dd0 // FUNCTION: SHH360 0x828f0260

#endif
