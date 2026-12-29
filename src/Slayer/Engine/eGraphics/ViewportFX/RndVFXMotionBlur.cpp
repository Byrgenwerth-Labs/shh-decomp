#include "RndVFXMotionBlur.h"
#include "../Scene/RndWorldAgent.h"
TRndVFXMotionBlur::TRndVFXMotionBlur() // FUNCTION: SHH 0x111609a0 // FUNCTION: SHH360 0x8297fcd8
{
	m_type = RND_VFX_MOTIONBLUR;
}

void TRndVFXMotionBlur::SetEnabled(bool enabled) // FUNCTION: SHH 0x111609d0 // FUNCTION: SHH360 0x8297fda0
{
	TRndWorldAgent* pWorldAgent = static_cast<TRndWorldAgent*>(TRndScene::GetAgent(0));
	if (pWorldAgent)
	{
	    pWorldAgent->GetMotionBlurAgent()->SetEnabled(enabled);
	}
}


void TRndVFXMotionBlur::SetCameraBlurMultiplier(float multiplier) // FUNCTION: SHH 0x11160a30 // FUNCTION: SHH360 0x8297fdc0
{
	TRndWorldAgent* pWorldAgent = static_cast<TRndWorldAgent*>(TRndScene::GetAgent(0));
	if (pWorldAgent)
	{
	    pWorldAgent->GetMotionBlurAgent()->SetCameraBlurMultiplier(multiplier);
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11160af0 ??_ETRndVFXMotionBlur@@UAEPAXI@Z // FUNCTION: SHH360 0x8297fd40

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x8297fd20 ??1TRndVFXMotionBlur@@UAA@XZ
