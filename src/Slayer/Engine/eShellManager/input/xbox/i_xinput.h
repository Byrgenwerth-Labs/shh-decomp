#ifndef I_XINPUT_H
#define I_XINPUT_H

#include "../i_xnainput.h"

#ifdef _XBOX
#include "../Windows/i_dinput.h"
#include "circularqueue.h"

struct tagDEBUGINFO
{
	TCircularQueue<unsigned char, 60> cqKeys;
	unsigned char cLast;
	int lTime;
	unsigned int ulKeys;
	unsigned char rgcKeys[60];
};
#endif
#endif
