#ifndef RNDVFXMOTIONBLUR_H
#define RNDVFXMOTIONBLUR_H

#include "RndVFXManager.h"

struct TRndVFXMotionBlur : public TRndVFX
{
	TRndVFXMotionBlur();
	virtual ~TRndVFXMotionBlur() {}
	static void Init();
	virtual void Render() {} // FUNCTION: SHH 0x11160ad0 // FUNCTION: SHH360 0x8297fd30
	virtual void Release() {} // FUNCTION: SHH 0x11160ae0 // FUNCTION: SHH360 0x8297fd38
	static void SetEnabled(bool enabled);
	static void SetCameraBlurMultiplier(float multiplier);
};

#endif
