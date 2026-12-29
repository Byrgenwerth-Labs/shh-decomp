#include "SHV_TAlexFlashlight.h"


void TAlexFlashlight::SetTargetModeNormal() // FUNCTION: SHH 0x10dd9010 // FUNCTION: SHH360 0x82aefb70
{
	m_eTargetMode = MODE_NORMAL;
}

void TAlexFlashlight::SetTargetModeReaction() // FUNCTION: SHH 0x10dd9030 // FUNCTION: SHH360 0x82aefb80
{
	m_eTargetMode = MODE_REACTION;
}

void TAlexFlashlight::SetTargetModePrecision() // FUNCTION: SHH 0x10dd9050 // FUNCTION: SHH360 0x82aefb90
{
	m_eTargetMode = MODE_PRECISION;
}

void TAlexFlashlight::SetTargetModeStalk() // FUNCTION: SHH 0x10dd9070 // FUNCTION: SHH360 0x82aefba0
{
	m_eTargetMode = MODE_STALK;
}
