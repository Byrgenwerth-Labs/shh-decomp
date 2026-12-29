#ifndef RNDDRIVER_HPP
#define RNDDRIVER_HPP

#ifndef RNDDRIVER_DX9_HPP
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#endif







inline TRndTexture* TRndDriver::GetRenderTarget(unsigned int rtIdx) // FUNCTION: SHH360 0x828b4f88 ?GetRenderTarget@TRndDriver@@SAPAUTRndTexture@@I@Z
{
	return TRndPlatformDriver::m_frameBuffer.m_buffer[rtIdx].m_pTexture;
}










RND_FORCEINLINE void TRndDriver::SetPixelShaderVPOSToUVScaleConstant(const unsigned int registerID,
	unsigned int bufferHeight, unsigned int windowWidth, unsigned int windowHeight) // FUNCTION: SHH 0x11076500 // FUNCTION: SHH360 0x8288ca18
{
	float screenScale[4] = { 1.0f };
#ifdef _XBOX
	screenScale[0] = 1.0f / (windowWidth - 1.0f);
	screenScale[1] = 1.0f / (windowHeight - 1.0f);
#else
	screenScale[0] = 1.0 / (windowWidth - 1.0);
	screenScale[1] = 1.0 / (windowHeight - 1.0);
#endif
	SetPixelShaderConstant(registerID, screenScale, 0, 1, 1);
}

#endif
