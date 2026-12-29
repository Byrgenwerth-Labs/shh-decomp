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































































































inline void TRndDriver::FillMode_Push() { InternalPush(RND_STID_FILLMODE); } // FUNCTION: SHH360 0x82877470 ?FillMode_Push@TRndDriver@@SAXXZ



























































































inline void TRndDriver::BlendEnable_Push() { InternalPush(RND_STID_ALPHABLENDENABLE); } // FUNCTION: SHH360 0x82877478 ?BlendEnable_Push@TRndDriver@@SAXXZ

























inline void TRndDriver::AlphaTestEnable_Push() { InternalPush(RND_STID_ALPHATESTENABLE); } // FUNCTION: SHH360 0x82877480 ?AlphaTestEnable_Push@TRndDriver@@SAXXZ

#endif
