#include "StdThreading.h"
#include "PC/StdThreading_PCXbox.h"
#include "../Standard/StdMem_Track.h"
















TMutex* Threading_CreateMutex() // FUNCTION: SHH 0x10cc0570 // FUNCTION: SHH360 0x82c4fda0
{
	return new TMutex;
}



void Threading_KillMutex(TMutex* pMutex) // FUNCTION: SHH 0x10cc05e0 // FUNCTION: SHH360 0x82c4fdf8
{
	delete pMutex;
}
