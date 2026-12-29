#ifndef RNDSTATESTACK_DX9_HPP
#define RNDSTATESTACK_DX9_HPP
#include "../../RndAccess.h"
#include "../../system/RndStateStack.hpp"
#include "../../RndColor.h"
#include "../../../../Standard/StdColor.h"

RND_FORCEINLINE void TRndDriver::SeparateAlphaBlendEnable_Set(unsigned int isEnabled) // FUNCTION: SHH 0x1114ed00 // FUNCTION: SHH360 0x8292f610
{
	if (InternalSet(RND_STID_SEPARATEALPHABLENDENABLE, isEnabled))
	{
		gpD3DDevice->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, isEnabled);
	}
}

RND_FORCEINLINE void TRndDriver::StencilFunc_Set(unsigned int testFunc, unsigned int ref, unsigned int refMask) // FUNCTION: SHH 0x1114ee60 // FUNCTION: SHH360 0x8296c670
{
	if (InternalSet(RND_STID_STENCILFUNC, testFunc))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILFUNC, testFunc);
	}
	if (InternalSet(RND_STID_STENCILREF, ref))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILREF, ref);
	}
	if (InternalSet(RND_STID_STENCILMASK, refMask))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILMASK, refMask);
	}
}

RND_FORCEINLINE void TRndDriver::StencilOp_Set(unsigned int stencilFail, unsigned int stencilPassZFail, unsigned int zPass) // FUNCTION: SHH 0x1114efb0 // FUNCTION: SHH360 0x8296c7e0
{
	if (InternalSet(RND_STID_STENCILFAIL, stencilFail))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILFAIL, stencilFail);
	}
	if (InternalSet(RND_STID_STENCILZFAIL, stencilPassZFail))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILZFAIL, stencilPassZFail);
	}
	if (InternalSet(RND_STID_STENCILZPASS, zPass))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILPASS, zPass);
	}
}

inline void TRndDriver::DepthTest_Push() // FUNCTION: SHH 0x1114f100 // FUNCTION: SHH360 0x8296bdb0
{
	InternalPush(RND_STID_ZTESTENABLE);
	InternalPush(RND_STID_ZWRITEENABLE);
	InternalPush(RND_STID_REQUESTED_ZTESTENABLE);
	InternalPush(RND_STID_REQUESTED_ZWRITEENABLE);
}

inline void TRndDriver::BlendFunc_Push() // FUNCTION: SHH 0x1114f140 // FUNCTION: SHH360 0x8296bdf0
{
	InternalPush(RND_STID_SRCBLEND);
	InternalPush(RND_STID_BLENDOP);
	InternalPush(RND_STID_DESTBLEND);
	InternalPush(RND_STID_ALPHASRCBLEND);
	InternalPush(RND_STID_ALPHABLENDOP);
	InternalPush(RND_STID_ALPHADESTBLEND);
}

RND_FORCEINLINE void TRndDriver::DepthFunc_Pop() // FUNCTION: SHH 0x1114f1a0 // FUNCTION: SHH360 0x8296bfc0
{
	if (InternalPop(RND_STID_ZFUNC))
	{
		gpD3DDevice->SetRenderState(D3DRS_ZFUNC, Current(RND_STID_ZFUNC).iValue);
	}
}

RND_FORCEINLINE void TRndDriver::SeparateAlphaBlendEnable_Pop() // FUNCTION: SHH 0x1114f5a0 // FUNCTION: SHH360 0x8296c1e0
{
	if (InternalPop(RND_STID_SEPARATEALPHABLENDENABLE))
	{
		gpD3DDevice->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, Current(RND_STID_SEPARATEALPHABLENDENABLE).iValue);
	}
}

RND_FORCEINLINE void TRndDriver::ColorWrite_Pop() // FUNCTION: SHH 0x1114f6d0 // FUNCTION: SHH360 0x8296c2b8
{
	if (InternalPop(RND_STID_COLORWRITEENABLE0))
	{
		unsigned int mask = Current(RND_STID_COLORWRITEENABLE0).iValue;
		gpD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE, Current(RND_STID_COLORWRITEENABLE0).iValue);
	}

	unsigned int disabledTargets = 0;
	if (!Current(RND_STID_COLORWRITEENABLE0).iValue)
		disabledTargets |= 1;
#ifdef _XBOX
	if (InternalPop(RND_STID_COLORWRITEENABLE1))
		gpD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE1, Current(RND_STID_COLORWRITEENABLE1).iValue);
	if (!Current(RND_STID_COLORWRITEENABLE1).iValue)
		disabledTargets |= 2;
	if (InternalPop(RND_STID_COLORWRITEENABLE2))
		gpD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE2, Current(RND_STID_COLORWRITEENABLE2).iValue);
	if (!Current(RND_STID_COLORWRITEENABLE2).iValue)
		disabledTargets |= 4;
	if (InternalPop(RND_STID_COLORWRITEENABLE3))
		gpD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE3, Current(RND_STID_COLORWRITEENABLE3).iValue);
	if (!Current(RND_STID_COLORWRITEENABLE3).iValue)
		disabledTargets |= 8;
#endif

	disabledTargets = ~disabledTargets;
	TRndPlatformDriver::m_frameBufferWriteable &= disabledTargets;
	TRndPlatformDriver::m_frameBufferWriteable |= disabledTargets & 0xF;
	InternalPop(RND_STID_REQUESTED_COLORWRITEENABLE0);
#ifdef _XBOX
	InternalPop(RND_STID_REQUESTED_COLORWRITEENABLE1);
	InternalPop(RND_STID_REQUESTED_COLORWRITEENABLE2);
	InternalPop(RND_STID_REQUESTED_COLORWRITEENABLE3);
#endif
}

RND_FORCEINLINE void TRndDriver::CullMode_Pop() // FUNCTION: SHH 0x1114f7d0 // FUNCTION: SHH360 0x8296c3f8
{
	if (InternalPop(RND_STID_CULLMODE))
	{
		gpD3DDevice->SetRenderState(D3DRS_CULLMODE, Current(RND_STID_CULLMODE).iValue);
	}
}

RND_FORCEINLINE void TRndDriver::BlendColor_Pop() // FUNCTION: SHH 0x1114f900 // FUNCTION: SHH360 0x8296c4c8
{
	if (InternalPop(RND_STID_BLENDFACTOR))
	{
		gpD3DDevice->SetRenderState(D3DRS_BLENDFACTOR, Current(RND_STID_BLENDFACTOR).iValue);
	}
}

RND_FORCEINLINE void TRndDriver::StencilWriteMask_Pop() // FUNCTION: SHH 0x1114fb90 // FUNCTION: SHH360 0x8296c8a8
{
	if (InternalPop(RND_STID_STENCILWRITEMASK))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILWRITEMASK, Current(RND_STID_STENCILWRITEMASK).iValue);
	}
}

RND_FORCEINLINE void TRndDriver::ZBias_Pop() // FUNCTION: SHH 0x1114f840 // FUNCTION: SHH360 0x8296c448
{
	if (InternalPop(RND_STID_ZBIAS))
	{
		gpD3DDevice->SetRenderState(D3DRS_DEPTHBIAS, Current(RND_STID_ZBIAS).iValue);
	}
	if (InternalPop(RND_STID_ZSLOPE))
	{
		gpD3DDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, Current(RND_STID_ZSLOPE).iValue);
	}
}

RND_FORCEINLINE void TRndDriver::StencilFunc_Pop() // FUNCTION: SHH 0x1114f970 // FUNCTION: SHH360 0x8296c5c8
{
	if (InternalPop(RND_STID_STENCILFUNC))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILFUNC, Current(RND_STID_STENCILFUNC).iValue);
	}
	if (InternalPop(RND_STID_STENCILREF))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILREF, Current(RND_STID_STENCILREF).iValue);
	}
	if (InternalPop(RND_STID_STENCILMASK))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILMASK, Current(RND_STID_STENCILMASK).iValue);
	}
}

RND_FORCEINLINE void TRndDriver::StencilOp_Pop() // FUNCTION: SHH 0x1114fa80 // FUNCTION: SHH360 0x8296c738
{
	if (InternalPop(RND_STID_STENCILFAIL))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILFUNC, Current(RND_STID_STENCILFAIL).iValue);
	}
	if (InternalPop(RND_STID_STENCILZFAIL))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILREF, Current(RND_STID_STENCILZFAIL).iValue);
	}
	if (InternalPop(RND_STID_STENCILZPASS))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILMASK, Current(RND_STID_STENCILZPASS).iValue);
	}
}

RND_FORCEINLINE void TRndDriver::StencilTestEnable_Pop() // FUNCTION: SHH 0x1114fc00 // FUNCTION: SHH360 0x8296c940
{
	if (InternalPop(RND_STID_STENCILENABLE))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILENABLE, Current(RND_STID_STENCILENABLE).iValue);
	}
	if (Current(RND_STID_STENCILENABLE).iValue != 0)
		{
			TRndPlatformDriver::m_frameBufferWriteable |= 1 << 4;
	}
	InternalPop(RND_STID_REQUESTED_STENCILENABLE);
}

RND_FORCEINLINE void TRndDriver::DepthTest_Pop() // FUNCTION: SHH 0x1114f210 // FUNCTION: SHH360 0x8296c010
{
	if (InternalPop(RND_STID_ZTESTENABLE))
	{
		gpD3DDevice->SetRenderState(D3DRS_ZENABLE, Current(RND_STID_ZTESTENABLE).iValue);
	}
	if (InternalPop(RND_STID_ZWRITEENABLE))
	{
		unsigned int mask = Current(RND_STID_ZWRITEENABLE).iValue;
		gpD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, Current(RND_STID_ZWRITEENABLE).iValue);
	}
	if (!Current(RND_STID_ZWRITEENABLE).iValue)
		TRndPlatformDriver::m_frameBufferWriteable &= ~(1 << 4);
	else
		TRndPlatformDriver::m_frameBufferWriteable |= 1 << 4;




	InternalPop(RND_STID_REQUESTED_ZTESTENABLE);
	InternalPop(RND_STID_REQUESTED_ZWRITEENABLE);
}

RND_FORCEINLINE void TRndDriver::AlphaFunc_Pop() // FUNCTION: SHH 0x1114f610 // FUNCTION: SHH360 0x8296c230
{
	if (InternalPop(RND_STID_ALPHAFUNC) | InternalPop(RND_STID_ALPHAREF))
	{
		gpD3DDevice->SetRenderState(D3DRS_ALPHAFUNC, Current(RND_STID_ALPHAFUNC).iValue);
		gpD3DDevice->SetRenderState(D3DRS_ALPHAREF, Current(RND_STID_ALPHAREF).iValue);
	}
}

RND_FORCEINLINE void TRndDriver::BlendFunc_Pop() // FUNCTION: SHH 0x1114f350 // FUNCTION: SHH360 0x8296c0c8
{
	if (InternalPop(RND_STID_BLENDOP))
	{
		gpD3DDevice->SetRenderState(D3DRS_BLENDOP, Current(RND_STID_BLENDOP).iValue);
	}
	if (InternalPop(RND_STID_ALPHABLENDOP))
	{
		gpD3DDevice->SetRenderState(D3DRS_BLENDOPALPHA, Current(RND_STID_ALPHABLENDOP).iValue);
	}
	if (InternalPop(RND_STID_SRCBLEND) | InternalPop(RND_STID_DESTBLEND))
	{
		const unsigned int srcBlend = Current(RND_STID_SRCBLEND).iValue;
		const unsigned int destBlend = Current(RND_STID_DESTBLEND).iValue;
		gpD3DDevice->SetRenderState(D3DRS_SRCBLEND, srcBlend);
		gpD3DDevice->SetRenderState(D3DRS_DESTBLEND, destBlend);
#ifdef _XBOX
		gpD3DDevice->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, TRUE);
#endif
	}
	if (InternalPop(RND_STID_ALPHASRCBLEND) | InternalPop(RND_STID_ALPHADESTBLEND))
	{
		const unsigned int srcBlend = Current(RND_STID_ALPHASRCBLEND).iValue;
		const unsigned int destBlend = Current(RND_STID_ALPHADESTBLEND).iValue;
		gpD3DDevice->SetRenderState(D3DRS_SRCBLENDALPHA, srcBlend);
		gpD3DDevice->SetRenderState(D3DRS_DESTBLENDALPHA, destBlend);
	}
}

RND_FORCEINLINE void TRndDriver::BlendColor_Set(const TRndColor& color) // FUNCTION: SHH 0x1114ed80 // FUNCTION: SHH360 0x8296c518
{
	TColor packedColor(static_cast<unsigned char>(color.a), static_cast<unsigned char>(color.r),
		static_cast<unsigned char>(color.g), static_cast<unsigned char>(color.b));

	if (InternalSet(RND_STID_BLENDFACTOR, *reinterpret_cast<unsigned int*>(&packedColor)))
	{
		gpD3DDevice->SetRenderState(D3DRS_BLENDFACTOR, packedColor.GetUlong());
	}
}

RND_FORCEINLINE void TRndDriver::BlendEnable_Set(const unsigned int isEnabled) // FUNCTION: SHH 0x11067220 // FUNCTION: SHH360 0x82877ba0
{
	if (InternalSet(RND_STID_ALPHABLENDENABLE, isEnabled))
	{
		gpD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, isEnabled);
	}
}

RND_FORCEINLINE void TRndDriver::AlphaTestEnable_Set(const unsigned int isEnabled)
{
	if (InternalSet(RND_STID_ALPHATESTENABLE, isEnabled))
	{
		gpD3DDevice->SetRenderState(D3DRS_ALPHATESTENABLE, isEnabled);
	}
}

RND_FORCEINLINE void TRndDriver::DepthFunc_Set(const unsigned int val) // FUNCTION: SHH 0x11075bb0 // FUNCTION: SHH360 0x82889a98
{
	if (InternalSet(RND_STID_ZFUNC, val))
	{
		gpD3DDevice->SetRenderState(D3DRS_ZFUNC, val);
	}
}

RND_FORCEINLINE void TRndDriver::FillMode_Pop() // FUNCTION: SHH 0x11067510 // FUNCTION: SHH360 0x82877990
{
	if (InternalPop(RND_STID_FILLMODE))
	{
		gpD3DDevice->SetRenderState(D3DRS_FILLMODE, Current(RND_STID_FILLMODE).iValue);
	}
}

RND_FORCEINLINE void TRndDriver::BlendEnable_Pop() // FUNCTION: SHH 0x11067690 // FUNCTION: SHH360 0x82877b50
{
	if (InternalPop(RND_STID_ALPHABLENDENABLE))
	{
		gpD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, Current(RND_STID_ALPHABLENDENABLE).iValue);
	}
}

RND_FORCEINLINE void TRndDriver::AlphaTestEnable_Pop() // FUNCTION: SHH 0x11067700 // FUNCTION: SHH360 0x82877be8
{
	if (InternalPop(RND_STID_ALPHATESTENABLE))
	{
		gpD3DDevice->SetRenderState(D3DRS_ALPHATESTENABLE, Current(RND_STID_ALPHATESTENABLE).iValue);
	}
}

RND_FORCEINLINE void TRndDriver::DepthTest_Set(const unsigned int enable, const unsigned int compare) // FUNCTION: SHH 0x11067a40 // FUNCTION: SHH360 0x82877550
{
	unsigned int testEnable = enable & TRndPlatformDriver::m_depthEnableMask;
	unsigned int writeEnable = testEnable ? compare : 0;
	if (InternalSet(RND_STID_ZTESTENABLE, testEnable))
	{
		gpD3DDevice->SetRenderState(D3DRS_ZENABLE, testEnable);
	}
	if (InternalSet(RND_STID_ZWRITEENABLE, writeEnable))
	{
		gpD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, writeEnable);
	}
	if (writeEnable == 0)
	{
		TRndPlatformDriver::m_frameBufferWriteable &= ~(1 << 4);
	}
	else
	{
		TRndPlatformDriver::m_frameBufferWriteable |= 1 << 4;
	}
	// The requested states keep what the caller asked for, before the platform masks.
	InternalSet(RND_STID_REQUESTED_ZTESTENABLE, enable);
	InternalSet(RND_STID_REQUESTED_ZWRITEENABLE, compare);
}

RND_FORCEINLINE void TRndDriver::ColorWrite_Set(unsigned int rtidx, unsigned int mask) // FUNCTION: SHH 0x11075230 // STUB: SHH360 0x82877850
{
#ifndef _XBOX
	if (rtidx != 0)
		return;
#endif
	unsigned int enableMask = 0 - ((TRndPlatformDriver::m_colourEnableMask >> rtidx) & 1);
	unsigned int writeMask = mask & enableMask;
	if (InternalSet(RND_STID_COLORWRITEENABLE0 + rtidx, writeMask))
	{
		switch (rtidx)
		{
		case 0:
			gpD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE, writeMask);
			break;
		case 1:
			gpD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE1, writeMask);
			break;
		case 2:
			gpD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE2, writeMask);
			break;
		case 3:
			gpD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE3, writeMask);
			break;
		}
	}
	if (writeMask == 0)
	{
		TRndPlatformDriver::m_frameBufferWriteable &= ~(1 << rtidx);
	}
	else
	{
		TRndPlatformDriver::m_frameBufferWriteable |= 1 << rtidx;
	}
	InternalSet(RND_STID_REQUESTED_COLORWRITEENABLE0 + rtidx, mask);
}

RND_FORCEINLINE void TRndDriver::StencilTestEnable_Set(unsigned int isEnabled)
{
	unsigned int masked = isEnabled & TRndPlatformDriver::m_depthEnableMask;
	if (InternalSet(RND_STID_STENCILENABLE, masked))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILENABLE, masked);
	}
	InternalSet(RND_STID_REQUESTED_STENCILENABLE, isEnabled);
	if (masked != 0)
	{
		TRndPlatformDriver::m_frameBufferWriteable |= 1 << 4;
	}
}

// With inverted culling (a mirrored view), clockwise and counter-clockwise swap.
RND_FORCEINLINE void TRndDriver::CullMode_Set(const unsigned int mode) // FUNCTION: SHH 0x11067fa0 // FUNCTION: SHH360 0x82877a28
{
	unsigned int cullMode = mode;
	if (TRndPlatformDriver::m_invertCulling)
	{
		if (cullMode == D3DCULL_CCW)
			cullMode = D3DCULL_CW;
		else if (cullMode == D3DCULL_CW)
			cullMode = D3DCULL_CCW;
	}
	if (InternalSet(RND_STID_CULLMODE, cullMode))
	{
		gpD3DDevice->SetRenderState(D3DRS_CULLMODE, cullMode);
	}
}

RND_FORCEINLINE void TRndDriver::FillMode_Set(unsigned int mode) // FUNCTION: SHH 0x110671a0 // FUNCTION: SHH360 0x828779e0
{
	if (InternalSet(RND_STID_FILLMODE, mode))
	{
		gpD3DDevice->SetRenderState(D3DRS_FILLMODE, mode);
	}
}

RND_FORCEINLINE void TRndDriver::BlendFunc_Set(unsigned int srcColEquation, unsigned int colOp, unsigned int destColEquation, unsigned int srcAlphaEquation, unsigned int alphaOp, unsigned int destAlphaEquation) // FUNCTION: SHH 0x11067bf0 // FUNCTION: SHH360 0x82877628
{
	if (InternalSet(RND_STID_BLENDOP, colOp))
		gpD3DDevice->SetRenderState(D3DRS_BLENDOP, colOp);
	if (InternalSet(RND_STID_ALPHABLENDOP, alphaOp))
	{
		gpD3DDevice->SetRenderState(D3DRS_BLENDOPALPHA, alphaOp);
	}
	if (InternalSet(RND_STID_SRCBLEND, srcColEquation) | InternalSet(RND_STID_DESTBLEND, destColEquation))
	{
		gpD3DDevice->SetRenderState(D3DRS_SRCBLEND, srcColEquation);
		gpD3DDevice->SetRenderState(D3DRS_DESTBLEND, destColEquation);
#ifdef _XBOX
		gpD3DDevice->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, TRUE);
#endif
	}
	if (InternalSet(RND_STID_ALPHASRCBLEND, srcAlphaEquation) | InternalSet(RND_STID_ALPHADESTBLEND, destAlphaEquation))
	{
		gpD3DDevice->SetRenderState(D3DRS_SRCBLENDALPHA, srcAlphaEquation);
		gpD3DDevice->SetRenderState(D3DRS_DESTBLENDALPHA, destAlphaEquation);
	}
}
// The reference arrives as 0..1 and Direct3D wants 0..255.
RND_FORCEINLINE void TRndDriver::AlphaFunc_Set(unsigned int compareMode, float ref) // FUNCTION: SHH 0x11067e90 // FUNCTION: SHH360 0x82877798
{
#ifdef _XBOX
	unsigned int hwRef = (unsigned int)(ref * 255.0f);
#else
	unsigned int hwRef = (unsigned int)(ref * 255.0);
#endif
	if (InternalSet(RND_STID_ALPHAFUNC, compareMode) | InternalSet(RND_STID_ALPHAREF, hwRef))
	{
		gpD3DDevice->SetRenderState(D3DRS_ALPHAFUNC, compareMode);
		gpD3DDevice->SetRenderState(D3DRS_ALPHAREF, hwRef);
	}
}

// Direct3D takes both biases as float bits in a DWORD render state.
RND_FORCEINLINE void TRndDriver::ZBias_Set(float offset, float slope) // FUNCTION: SHH 0x11068050 // FUNCTION: SHH360 0x82877a98
{
#ifdef _XBOX
	float offsetScale = -0.000001f;
	float adjustedSlope = -slope;
#else
	float offsetScale = 0.00001f;
	float adjustedSlope = slope;
#endif
	float depthBias = offset * offsetScale;
	unsigned int hwBias = *reinterpret_cast<unsigned int*>(&depthBias);
	if (InternalSet(RND_STID_ZBIAS, hwBias))
	{
		gpD3DDevice->SetRenderState(D3DRS_DEPTHBIAS, hwBias);
	}
	unsigned int hwSlope = *reinterpret_cast<unsigned int*>(&adjustedSlope);
	if (InternalSet(RND_STID_ZSLOPE, hwSlope))
	{
		gpD3DDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, hwSlope);
	}
}












































































































































inline void TRndDriver::PointSpriteEnable_Set(const unsigned int isEnabled) // FUNCTION: SHH 0x110c7760 // FUNCTION: SHH360 0x828f07c8
{
	if (InternalSet(RND_STID_POINTSPRITEENABLE, isEnabled))
		gpD3DDevice->SetRenderState(D3DRS_POINTSPRITEENABLE, isEnabled);
}

#endif
