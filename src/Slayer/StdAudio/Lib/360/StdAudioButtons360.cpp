#ifdef _XBOX
#include "StdAudioButtons360.h"
#include <xtl.h>
#include "../../StdAudioFilter.h"

// GLOBAL: SHH360 0x8360c678
StdAudio::StdAudioButtons* StdAudio::StdAudioButtons::m_pInstance_ = 0;

static const int buttonKeys[] =
{
	VK_PAD_A, VK_PAD_B, VK_PAD_X, VK_PAD_Y,
	VK_PAD_RSHOULDER, VK_PAD_LSHOULDER, VK_PAD_LTRIGGER, VK_PAD_RTRIGGER,
	VK_PAD_DPAD_UP, VK_PAD_DPAD_DOWN, VK_PAD_DPAD_LEFT, VK_PAD_DPAD_RIGHT,
	VK_PAD_START, VK_PAD_BACK, VK_PAD_LTHUMB_PRESS, VK_PAD_RTHUMB_PRESS,
	VK_PAD_LTHUMB_UP, VK_PAD_LTHUMB_DOWN, VK_PAD_LTHUMB_RIGHT, VK_PAD_LTHUMB_LEFT,
	VK_PAD_LTHUMB_UPLEFT, VK_PAD_LTHUMB_UPRIGHT, VK_PAD_LTHUMB_DOWNRIGHT, VK_PAD_LTHUMB_DOWNLEFT,
	VK_PAD_RTHUMB_UP, VK_PAD_RTHUMB_DOWN, VK_PAD_RTHUMB_RIGHT, VK_PAD_RTHUMB_LEFT,
	VK_PAD_RTHUMB_UPLEFT, VK_PAD_RTHUMB_UPRIGHT, VK_PAD_RTHUMB_DOWNRIGHT, VK_PAD_RTHUMB_DOWNLEFT
};













































StdAudio::SA_ERROR StdAudio::StdAudioButtons::Get(unsigned long& buttonsChanged, unsigned long& buttonsPressed, unsigned long& buttonsReleased) // FUNCTION: SHH360 0x82beda70
{



	XINPUT_KEYSTROKE xik;

	buttonsPressed = buttonsReleased = 0;

	if (XInputGetKeystroke(XUSER_INDEX_ANY, XINPUT_FLAG_ANYDEVICE, &xik) != ERROR_SUCCESS)
	{
		return SA_ERROR_DAC_REFUSED_PACKET;
	}




	for (int iButton = 0; iButton < 32; ++iButton)
	{
		if (xik.VirtualKey == buttonKeys[iButton])
		{
			if (xik.Flags == XINPUT_KEYSTROKE_KEYDOWN)
			{
				buttonsPressed |= 1u << iButton;
			}
			if (xik.Flags == XINPUT_KEYSTROKE_KEYUP)
			{
				buttonsReleased |= 1u << iButton;
			}
			buttonsChanged = buttonsPressed | buttonsReleased;
			break;
		}
	}

	return SA_ERROR_OK;
}
#endif

// FUNCTION: SHH360 0x8319eff8 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f038 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f078 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f0b8 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f0f8 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1a78 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1a88 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1a98 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1aa8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
