// flags: /O2 /Ob2
#include "StdSeparator.h"
bool IsSeparator(char c) // FUNCTION: SHH 0x10097bd0 // FUNCTION: SHH360 0x827cb450
{
	return c == '\\' || c == '/';
}

char GetSeparator() // FUNCTION: SHH 0x10097bf0 // FUNCTION: SHH360 0x827cb478
{

	return '\\';



}
