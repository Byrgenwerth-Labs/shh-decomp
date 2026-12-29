// flags: /O2 /Ob2
#include "StdArchive.h"
#define TECH_VERSION ((11 << 16) | 56) // the macro's name and its major/minor split are not recorded; invented
unsigned int Version_GetTech() // FUNCTION: SHH 0x100a7850 // FUNCTION: SHH360 0x827d0490
{
	return TECH_VERSION;
}
