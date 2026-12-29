#ifndef SHV_KEYBOARD_H
#define SHV_KEYBOARD_H

#ifdef _XBOX
// The debug keyboard uses DirectInput scan codes on both platforms.
enum {
	DIK_ESCAPE = 0x01,
	DIK_BACK = 0x0e,
	DIK_RETURN = 0x1c,
	DIK_SLASH = 0x35,
	DIK_SPACE = 0x39
};
#else
#include <dinput.h>
#endif

#endif
