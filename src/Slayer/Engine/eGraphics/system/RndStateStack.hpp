#ifndef RNDSTATESTACK_HPP
#define RNDSTATESTACK_HPP

#include "RndDriver.h"
#include "../../../Standard/StdAssert.h"

enum { RND_STATE_STACK_SIZE = 5, RND_STATE_ID_MASK = 0x3F };

inline bool TRndDriver::InternalSet(const unsigned int state, const unsigned int value)
{
	TRndStateValue& theState = m_states[state & RND_STATE_ID_MASK];
	bool changed = (theState.m_pValue->iValue != value);
	theState.m_pValue->iValue = value;
	return changed;
}

inline const _StateVal& TRndDriver::Current(const unsigned int state) // FUNCTION: SHH360 0x82877448 ?Current@TRndDriver@@CAABT_StateVal@@I@Z
{
	return m_states[state & RND_STATE_ID_MASK].Current();
}








inline void TRndDriver::InternalPush(const unsigned int state)
{
	TRndStateValue& theState = m_states[state & RND_STATE_ID_MASK];

	ASSERTMSG(((theState.m_pValue-theState.m_values) < (RND_STATE_STACK_SIZE-1)), "state stack overflow");


	theState.m_pValue[1] = theState.m_pValue[0];
	++theState.m_pValue;
}




inline bool TRndDriver::InternalPop(const unsigned int state)
{
	TRndStateValue& theState = m_states[state & RND_STATE_ID_MASK];
	unsigned int oldVal = theState.m_pValue->iValue;
	ASSERTMSG((theState.m_pValue > theState.m_values), "state stack underflow");
	--theState.m_pValue;
	unsigned int newValue = theState.m_pValue->iValue;
	return newValue != oldVal;
}












#ifdef _XBOX
RND_FORCEINLINE void TRndDriver::DepthFunc_Push() { // FUNCTION: SHH360 0x8296bda8
	InternalPush(RND_STID_ZFUNC);
}


















RND_FORCEINLINE void TRndDriver::DepthTest_PushAndSet(const unsigned int isEnabled, const unsigned int isWritable) // FUNCTION: SHH360 0x829839b0
{
	DepthTest_Push();
	DepthTest_Set(isEnabled, isWritable);
}



















RND_FORCEINLINE void TRndDriver::AlphaFunc_Push() // FUNCTION: SHH360 0x8296be40
{
	InternalPush(RND_STID_ALPHAFUNC);
	InternalPush(RND_STID_ALPHAREF);
}








RND_FORCEINLINE void TRndDriver::ColorWrite_Push() // FUNCTION: SHH360 0x8296be70
{
	InternalPush(RND_STID_COLORWRITEENABLE0);
	InternalPush(RND_STID_REQUESTED_COLORWRITEENABLE0);


	InternalPush(RND_STID_COLORWRITEENABLE1);
	InternalPush(RND_STID_COLORWRITEENABLE2);
	InternalPush(RND_STID_COLORWRITEENABLE3);

	InternalPush(RND_STID_REQUESTED_COLORWRITEENABLE1);
	InternalPush(RND_STID_REQUESTED_COLORWRITEENABLE2);
	InternalPush(RND_STID_REQUESTED_COLORWRITEENABLE3);

}

#endif







inline void TRndDriver::FillMode_Push() { InternalPush(RND_STID_FILLMODE); } // FUNCTION: SHH360 0x82877470 ?FillMode_Push@TRndDriver@@SAXXZ









#ifdef _XBOX
RND_FORCEINLINE void TRndDriver::CullMode_Push() { // FUNCTION: SHH360 0x8296bed0
	InternalPush(RND_STID_CULLMODE);
}









RND_FORCEINLINE void TRndDriver::ZBias_Push() // FUNCTION: SHH360 0x8296bed8
{
	InternalPush(RND_STID_ZBIAS);
	InternalPush(RND_STID_ZSLOPE);
}








RND_FORCEINLINE void TRndDriver::BlendColor_Push() { // FUNCTION: SHH360 0x8296bf08
	InternalPush(RND_STID_BLENDFACTOR);
}









RND_FORCEINLINE void TRndDriver::StencilFunc_Push() // FUNCTION: SHH360 0x8296bf10
{
	InternalPush(RND_STID_STENCILFUNC);
	InternalPush(RND_STID_STENCILREF);
	InternalPush(RND_STID_STENCILMASK);
}








RND_FORCEINLINE void TRndDriver::StencilOp_Push() // FUNCTION: SHH360 0x8296bf48
{
	InternalPush(RND_STID_STENCILFAIL);
	InternalPush(RND_STID_STENCILZFAIL);
	InternalPush(RND_STID_STENCILZPASS);
}

#endif






















inline void TRndDriver::BlendEnable_Push() { InternalPush(RND_STID_ALPHABLENDENABLE); } // FUNCTION: SHH360 0x82877478 ?BlendEnable_Push@TRndDriver@@SAXXZ










#ifdef _XBOX
RND_FORCEINLINE void TRndDriver::SeparateAlphaBlendEnable_Push() { // FUNCTION: SHH360 0x8296bf80
	InternalPush(RND_STID_SEPARATEALPHABLENDENABLE);
}

#endif









inline void TRndDriver::AlphaTestEnable_Push() { InternalPush(RND_STID_ALPHATESTENABLE); } // FUNCTION: SHH360 0x82877480 ?AlphaTestEnable_Push@TRndDriver@@SAXXZ









#ifdef _XBOX
RND_FORCEINLINE void TRndDriver::StencilTestEnable_Push() // FUNCTION: SHH360 0x8296bf88
{
	InternalPush(RND_STID_STENCILENABLE);
	InternalPush(RND_STID_REQUESTED_STENCILENABLE);
}








RND_FORCEINLINE void TRndDriver::StencilWriteMask_Push() { // FUNCTION: SHH360 0x8296bfb8
	InternalPush(RND_STID_STENCILWRITEMASK);
}
#endif

#endif
