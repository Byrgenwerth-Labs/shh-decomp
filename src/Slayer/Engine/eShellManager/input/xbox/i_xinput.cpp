#ifdef _XBOX
#include "i_xinput.h"
#include "StdMem_Track.h"

// Virtual keys to keyboard scan codes. Unmapped keys use 0xff.
static unsigned char keyMap[MAX_NUM_KEYS] =
{
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x0e, 0x0f, 0xff, 0xff, 0xff, 0x1c, 0xff, 0xff,
	0x2a, 0x1d, 0xff, 0xff, 0x3a, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x01, 0xff, 0xff, 0xff, 0xff,
	0x39, 0xc9, 0xd1, 0xcf, 0xc7, 0xcb, 0xc8, 0xcd, 0xd0, 0xff, 0xff, 0xff, 0xff, 0xd2, 0xd3, 0xff,
	0x0b, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0x1e, 0x30, 0x2e, 0x20, 0x12, 0x21, 0x22, 0x23, 0x17, 0x24, 0x25, 0x26, 0x32, 0x31, 0x18,
	0x19, 0x10, 0x13, 0x1f, 0x14, 0x16, 0x2f, 0x11, 0x2d, 0x15, 0x2c, 0xdb, 0xdc, 0xdd, 0xff, 0xff,
	0x52, 0x4f, 0x50, 0x51, 0x4b, 0x4c, 0x4d, 0x47, 0x48, 0x49, 0x37, 0x4e, 0x9c, 0x4a, 0x53, 0xb5,
	0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x57, 0x58, 0x64, 0x65, 0x66, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0x45, 0x46, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0x2a, 0x36, 0x1d, 0x9d, 0x38, 0xb8, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x27, 0xff, 0x33, 0x0c, 0x34, 0x35,
	0x29, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x1a, 0x2b, 0x1b, 0x28, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
};

static tagDEBUGINFO debugInfo;

















































































































































































































































































TIF_Input* Input_ConstructInterface() // STUB: SHH360 0x829dec30 // The interface allocation size includes the previous frame.
{
	return new TIF_Input_Implement;
}


TIF_Input_Implement::TIF_Input_Implement() // STUB: SHH360 0x829de838 // The shared input base still includes the previous frame.
{
	m_bIsKeyboardOn = false;
}



TIF_Input_Implement::~TIF_Input_Implement() // STUB: SHH360 0x829de888 // The controller manager offset includes the previous frame.
{
}


bool TIF_Input_Implement::Init(void* lpvWindowHandle) // STUB: SHH360 0x829df2c8 // The controller and keyboard member offsets differ.
{

	m_rgdlpDevices[INPUT_DEVICE_KEYBOARD].SetLength(1, 0);
	m_rgdlpDevices[INPUT_DEVICE_KEYBOARD][0] = 0;





	m_bIsKeyboardOn = false;
	m_XNAControllerManager.Init(m_rgdlpDevices[INPUT_DEVICE_CONTROLLER], this);

	XINPUT_CAPABILITIES cap;
	if (XInputGetCapabilities(0, XINPUT_FLAG_KEYBOARD, &cap) == ERROR_SUCCESS)
	{

		m_rgdlpDevices[INPUT_DEVICE_KEYBOARD][0] = new TInputDeviceKeyboard(0, 0, this);

		m_bIsKeyboardOn = true;
	}
	else
	{
		m_rgdlpDevices[INPUT_DEVICE_KEYBOARD][0] = 0;
		m_bIsKeyboardOn = false;
	}


	for (unsigned int i = m_bIsKeyboardOn ? 1 : 0; i < INPUT_DEVICE_COUNT; ++i)
	{

		m_XNAControllerManager.PreAllocateDevices(m_rgdlpDevices[INPUT_DEVICE_CONTROLLER]);
	}

	return TIF_Input::Init(lpvWindowHandle);
}


void TIF_Input_Implement::HandleDeviceChanges() // STUB: SHH360 0x829df4a8 // Device table offsets and the callback type differ.
{
	m_XNAControllerManager.HandleDeviceChanges(m_rgdlpDevices[INPUT_DEVICE_CONTROLLER], this, m_pCallback);



	XINPUT_CAPABILITIES cap;
	if (XInputGetCapabilities(0, XINPUT_FLAG_KEYBOARD, &cap) == ERROR_SUCCESS)
	{
		if (!m_bIsKeyboardOn)
		{

			m_rgdlpDevices[INPUT_DEVICE_KEYBOARD][0] = new TInputDeviceKeyboard(0, 0, this);

			m_bIsKeyboardOn = true;

			if (m_pCallback)
				m_pCallback(INPUT_DEVICE_KEYBOARD, 0, true);
		}
	}
	else
	{
		if (m_bIsKeyboardOn)
		{
			delete m_rgdlpDevices[INPUT_DEVICE_KEYBOARD][0];
			m_rgdlpDevices[INPUT_DEVICE_KEYBOARD][0] = 0;

			if (m_pCallback)
				m_pCallback(INPUT_DEVICE_KEYBOARD, 0, false);

			m_bIsKeyboardOn = false;
		}
	}


}

void TIF_Input_Implement::GetControllerChanges(unsigned int* lpulInsertions, unsigned int* lpulRemovals) // STUB: SHH360 0x829de8d0 // The controller manager offset includes the previous frame.
{
	ASSERT(lpulInsertions && lpulRemovals);
	*lpulInsertions = m_XNAControllerManager.m_ulControllerInsertions;
	*lpulRemovals = m_XNAControllerManager.m_ulControllerRemovals;
}

void TIF_Input_Implement::GetControllerState(unsigned int* lpulState) // STUB: SHH360 0x829df6b8 // The controller manager offset includes the previous frame.
{
	ASSERT(lpulState);



	HandleDeviceChanges();

	*lpulState = m_XNAControllerManager.m_ulControllerState;
}

unsigned int TIF_Input_Implement::GetDebugKeys(unsigned char** lplpcKeys) // FUNCTION: SHH360 0x829de928 // MATCH-PENDING: R13, TIF_Input_Implement needs the Xbox INPUT_DEVICE virtual signatures.
{
	ASSERT(lplpcKeys);

	if (debugInfo.ulKeys)
		*lplpcKeys = debugInfo.rgcKeys;

	return debugInfo.ulKeys;
}


void TIF_Input_Implement::UpdateDebugKeys() // FUNCTION: SHH360 0x829ded20 // MATCH-PENDING: R13, TIF_Input_Implement needs the Xbox INPUT_DEVICE virtual signatures.
{

	debugInfo.ulKeys = debugInfo.cqKeys.GetItemCount();


	for (unsigned int i = 0; i < debugInfo.ulKeys; ++i)
	{
		debugInfo.rgcKeys[i] = debugInfo.cqKeys[i];
	}


	debugInfo.cqKeys.Clear(false);
}

void TIF_Input_Implement::Update(int lMinFrames) // FUNCTION: SHH360 0x829df720 // MATCH-PENDING: R13, TIF_Input_Implement needs the Xbox INPUT_DEVICE virtual signatures.
{
	TIF_Input::Update(lMinFrames);
	HandleDeviceChanges();
	UpdateDebugKeys();
}

TIF_Input* ConstructInterface() // STUB: SHH360 0x829de990 // The interface allocation size includes the previous frame.
{
	return new TIF_Input_Implement;
}



TInputDeviceKeyboard::TInputDeviceKeyboard(unsigned char bDevID, unsigned long dwPort, TIF_Input_Implement* lpInput) : TInputDevice_Xbox(INPUT_DEVICE_KEYBOARD, bDevID, lpInput) // STUB: SHH360 0x829df1f0 // The shared device type still uses byte storage.
{
	m_dStates.SetLength(MAX_NUM_KEYS, TObjectState());
	MemSet(m_rgcState, 0, sizeof(m_rgcState));
}

void TInputDeviceKeyboard::UpdateState(TInputFrame* lpFrame) // STUB: SHH360 0x829deed8 // The shared keyboard state offset differs.
{
	for (int i = 0; i < m_dStates.Length(); ++i)
	{

		m_dStates[i].Update(lpFrame->m_rgdEvents[m_device][m_bDevID].IsKeyDown(i));
	}
}

TObjectState* TInputDeviceKeyboard::GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier) // FUNCTION: SHH360 0x829df078
{
	if (object < 0 || object >= INPUT_OBJECT_COUNT)
		return 0;
	if (ulIdentifier >= MAX_NUM_KEYS || ulIdentifier >= m_dStates.Length())
		return 0;
	return &m_dStates.At(ulIdentifier);

}


bool TInputDeviceKeyboard::Poll() // FUNCTION: SHH360 0x829deda0
{




	TInputData* lpie = &m_rgEvents[m_lEvents++];
	XINPUT_KEYSTROKE xdk;

	if (XInputGetKeystroke(0, XINPUT_FLAG_KEYBOARD, &xdk) == ERROR_SUCCESS)
	{
		unsigned char cKey = keyMap[xdk.VirtualKey];

		if (cKey == 0xff)
			return true;

		if (xdk.Flags & XINPUT_KEYSTROKE_KEYUP)
		{
			m_rgcState[cKey] = 0;
		}
		else
		{
			if (xdk.Flags & XINPUT_KEYSTROKE_REPEAT)
				return true;

			debugInfo.cLast = cKey;









			if (xdk.Flags & XINPUT_KEYSTROKE_ALT)
			{
				m_rgcState[0xb8] = m_rgcState[0x38] = 1;
			}
			else
			{

				m_rgcState[0xb8] = m_rgcState[0x38] = 0;
			}


			debugInfo.cqKeys.Add(cKey);
			m_rgcState[cKey] = 1;
		}
	}
	else
	{
		debugInfo.cLast = 0;
		debugInfo.lTime = 0;
	}


	for (int i = 0; i < MAX_NUM_KEYS; ++i)
		lpie->SetKeyState(i, m_rgcState[i] != 0);


	return true;

}

bool TIF_Input_Implement::SetMotorSpeed(INPUT_DEVICE device, unsigned char bDevID, float rMotor1, float rMotor2) // STUB: SHH360 0x829df0a8 // The virtual signature needs the INPUT_DEVICE enum.
{





	if (device != INPUT_DEVICE_CONTROLLER || bDevID == INPUT_DEVID_INVALID ||
		bDevID >= m_rgdlpDevices[device].Length() || !m_rgdlpDevices[device][bDevID])
		return false;


	TInputDeviceXboxController* lpController = static_cast<TInputDeviceXboxController*>(m_rgdlpDevices[device][bDevID]);
	ASSERT(lpController);





	if (rMotor1 < 0.0f)
		rMotor1 = 0.0f;
	else if (rMotor1 > 1.0f)
		rMotor1 = 1.0f;

	lpController->m_vibrationInfo.wLeftMotorSpeed = static_cast<WORD>(rMotor1 * 65535.0f);

	if (rMotor2 < 0.0f)
		rMotor2 = 0.0f;
	else if (rMotor2 > 1.0f)
		rMotor2 = 1.0f;

	lpController->m_vibrationInfo.wRightMotorSpeed = static_cast<WORD>(rMotor2 * 65535.0f);


	return XInputSetState(lpController->GetID(), &lpController->m_vibrationInfo) == ERROR_SUCCESS;





}

void TIF_Input_Implement::PreInit() // FUNCTION: SHH360 0x829dea18 // MATCH-PENDING: R13, TIF_Input_Implement needs the Xbox INPUT_DEVICE virtual signatures.
{
}



// FUNCTION: SHH360 0x829debd8 ??0tagDEBUGINFO@@QAA@XZ
// STUB: SHH360 0x829decb8 // The deleting destructor uses a different controller manager offset.
// FUNCTION: SHH360 0x829df270 ??1TInputDeviceKeyboard@@UAA@XZ
// FUNCTION: SHH360 0x829df278 ??_ETInputDeviceKeyboard@@UAAPAXI@Z
#endif
