#include "SHV_ControllerRemap.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "CommandManager.h"
#include "StdAssert.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#ifndef _XBOX
#define INPUT_STREAM_INVALID INPUT_STREAM_COUNT // the PC remap assertion uses the past-the-end stream value, as in CommandManager.cpp
#endif

namespace {
	enum
	{
		COMMAND_FORWARD = 0,
		COMMAND_BACKWARD = 1,
		COMMAND_RIGHT = 3,
		COMMAND_LEFT = 2,
		COMMAND_ROLL = 34,
		COMMAND_STALK = 7,
		COMMAND_KICK = 5,
		COMMAND_PUNCH = 4,
		COMMAND_CLIMB_UP = 63,
		COMMAND_EXT_6 = 29,
		COMMAND_EXT_5 = 28,
		COMMAND_RELOAD = 10,
		COMMAND_BLOCK = 8,
		COMMAND_USE = 9,
		COMMAND_EXT_3 = 26,
		COMMAND_RIGHT_THUMBSTICK_BUTTON = 68,
		COMMAND_JUMP = 6,
		COMMAND_CAMERA_X = 19,
		COMMAND_CAMERA_Y = 20,
		COMMAND_SHOWHUD = 37,
		COMMAND_PC_UNK79 = 79,
		COMMAND_PC_UNK80 = 80,
		COMMAND_PC_UNK89 = 89,
		COMMAND_PC_UNK90 = 90,
		COMMAND_PC_UNK91 = 91,
		COMMAND_PC_UNK92 = 92,
		COMMAND_INVENTORY = 11,
		COMMAND_GAME_START = 22,
		COMMAND_EXT_1 = 24,
		COMMAND_UI_STICK_UP = 44,
		COMMAND_UI_STICK_DOWN = 45,
		COMMAND_UI_STICK_RIGHT = 43,
		COMMAND_UI_STICK_LEFT = 42,
		COMMAND_UI_SELECT = 46,
		COMMAND_UI_X = 54,
		COMMAND_UI_BACK = 49,
		COMMAND_UI_TABNEXT = 50,
		COMMAND_UI_TABPREV = 51,
		COMMAND_UI_Y = 55,
		COMMAND_UI_START = 48,
#ifndef _XBOX
		COMMAND_SKIP_CUTSCENE = 69,
		COMMAND_INVALID = 93,
#endif
		REMAPPABLE_STREAMS = 2
	};
}

bool TSilentHillControllerBinding::Serialize(TArchive& arch) // FUNCTION: SHH 0x10e1fb10 // FUNCTION: SHH360 0x82b20310
{
	arch << m_command;
#ifndef _XBOX
	arch << m_stream;
	arch << m_currentDevice;
	arch << m_defaultDevice;
	arch << m_previousDevice;
	arch << m_currentDeviceID;
	arch << m_defaultDeviceID;
	arch << m_previousDeviceID;
	arch << m_currentObject;
	arch << m_previousObject;
	arch << m_defaultObject;
#endif
	arch << m_currentBinding;
	arch << m_defaultBinding;
	arch << m_previousBinding;

	return arch.errorMessage == 0;
}
void TSilentHillControllerBinding::ClearBinding() // FUNCTION: SHH 0x10e1fc40 // FUNCTION: SHH360 0x82b203b0
{
#ifndef _XBOX
	m_previousDevice = m_currentDevice;
	m_currentDevice = m_defaultDevice;
	m_previousDeviceID = m_currentDeviceID;
	m_currentDeviceID = m_defaultDeviceID;
	m_previousObject = m_currentObject;
	m_currentObject = m_defaultObject;
#endif
	m_previousBinding = m_currentBinding;
	m_currentBinding = m_defaultBinding;
}

INSTANCE_IMPLEMENT(ISilentHillControllerRemapManager, IEntity) // FUNCTION: SHH 0x10e1fd20 // FUNCTION: SHH 0x10e1fd30 // FUNCTION: SHH 0x10e1fd40 // FUNCTION: SHH 0x10e1fd50 // FUNCTION: SHH 0x10e1fd60 // FUNCTION: SHH360 0x82b203e0 // FUNCTION: SHH360 0x82b203f0 // FUNCTION: SHH360 0x82b20400 // FUNCTION: SHH360 0x82b20408 // FUNCTION: SHH360 0x82b20418

ISilentHillControllerRemapManager::ISilentHillControllerRemapManager() // FUNCTION: SHH 0x10e1fda0 // FUNCTION: SHH360 0x82b21850
{
	managerFlags |= MANAGERFLAG_SINGLETON;
}

bool ISilentHillControllerRemapManager::SerializePersistentData(TArchive& arch) // FUNCTION: SHH 0x10e1fe10 // FUNCTION: SHH360 0x82b229e8
{
	if (m_dBindingList.Length() < 1)
		CreateBindingList();
#ifndef _XBOX
	int numBindings = m_dBindingList.Length();
	arch << numBindings;
	if (arch.IsReading() && numBindings != m_dBindingList.Length())
	{
		m_dBindingList.Clear();
		m_dBindingList.SetLength(numBindings, TSilentHillControllerBinding());
	}
#endif
	for (int i = 0; i < m_dBindingList.Length(); ++i)
		m_dBindingList.At(i).Serialize(arch);
	return arch.errorMessage == 0;
}

bool ISilentHillControllerRemapManager::Init() // FUNCTION: SHH 0x10e1ff00 // FUNCTION: SHH360 0x82b22ac0
{
	if (!Parent::Init())
		return false;

	if (m_dBindingList.Length() < 1)
		CreateBindingList();

	return true;
}

void ISilentHillControllerRemapManager::InitInLevel() // FUNCTION: SHH 0x10e1ff40 // FUNCTION: SHH360 0x82b219f0
{
	UpdateManager();
}

void ISilentHillControllerRemapManager::Object_Remove() // FUNCTION: SHH 0x10e1ff60 // FUNCTION: SHH360 0x82b20448
{
}

#ifndef _XBOX
unsigned char ISilentHillControllerRemapManager::GetInputStreamID() const // FUNCTION: SHH 0x10e1ff70
{
	return static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
}

TInputStream* ISilentHillControllerRemapManager::GetInputStream() const // FUNCTION: SHH 0x10e1ff90
{
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputStream(GetInputStreamID());
}

void ISilentHillControllerRemapManager::CreateBindingList() // FUNCTION: SHH 0x10e1ffd0
{
	for (unsigned char stream = 0; stream < REMAPPABLE_STREAMS; ++stream)
	{
		CreateBindingByCommand(COMMAND_FORWARD, stream);
		CreateBindingByCommand(COMMAND_BACKWARD, stream);
		CreateBindingByCommand(COMMAND_RIGHT, stream);
		CreateBindingByCommand(COMMAND_LEFT, stream);
		CreateBindingByCommand(COMMAND_ROLL, stream);
		CreateBindingByCommand(COMMAND_STALK, stream);
		CreateBindingByCommand(COMMAND_KICK, stream);
		CreateBindingByCommand(COMMAND_PUNCH, stream);
		CreateBindingByCommand(COMMAND_CLIMB_UP, stream);
		CreateBindingByCommand(COMMAND_EXT_6, stream);
		CreateBindingByCommand(COMMAND_EXT_5, stream);
		CreateBindingByCommand(COMMAND_RELOAD, stream);
		CreateBindingByCommand(COMMAND_BLOCK, stream);
		CreateBindingByCommand(COMMAND_USE, stream);
		CreateBindingByCommand(COMMAND_EXT_3, stream);
		CreateBindingByCommand(COMMAND_RIGHT_THUMBSTICK_BUTTON, stream);
		CreateBindingByCommand(COMMAND_JUMP, stream);
		CreateBindingByCommand(COMMAND_CAMERA_X, stream);
		CreateBindingByCommand(COMMAND_CAMERA_Y, stream);
		CreateBindingByCommand(COMMAND_PC_UNK89, stream);
		CreateBindingByCommand(COMMAND_PC_UNK90, stream);
		CreateBindingByCommand(COMMAND_PC_UNK91, stream);
		CreateBindingByCommand(COMMAND_PC_UNK92, stream);
		CreateBindingByCommand(COMMAND_INVENTORY, stream);
		CreateBindingByCommand(COMMAND_GAME_START, stream);
		CreateBindingByCommand(COMMAND_EXT_1, stream);
		CreateBindingByCommand(COMMAND_UI_STICK_UP, stream);
		CreateBindingByCommand(COMMAND_UI_STICK_DOWN, stream);
		CreateBindingByCommand(COMMAND_UI_STICK_RIGHT, stream);
		CreateBindingByCommand(COMMAND_UI_STICK_LEFT, stream);
		CreateBindingByCommand(COMMAND_UI_SELECT, stream);
		CreateBindingByCommand(COMMAND_UI_X, stream);
		CreateBindingByCommand(COMMAND_UI_BACK, stream);
		CreateBindingByCommand(COMMAND_UI_TABNEXT, stream);
		CreateBindingByCommand(COMMAND_UI_TABPREV, stream);
		CreateBindingByCommand(COMMAND_UI_Y, stream);
		CreateBindingByCommand(COMMAND_UI_START, stream);
		CreateBindingByCommand(COMMAND_SKIP_CUTSCENE, stream);
	}
}



















void ISilentHillControllerRemapManager::CreateBindingByCommand(unsigned char command, unsigned char stream) // FUNCTION: SHH 0x10e20220
{
	ASSERT(stream < INPUT_STREAM_INVALID);
	ASSERT(command < COMMAND_INVALID);
	TInputStream* pStream = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputStream(stream);
	if (!pStream) return;
	TCommandStateContainer* pStateContainer = &pStream->m_CommandBindsIndex[command];
	for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; ++i)
	{
		TSilentHillControllerBinding controllerBinding;
		if (pStateContainer->m_CommandStateIndex[i] != 0xFF)
		{
			int bindingIndex = pStateContainer->m_CommandStateIndex[i];
			TCommandBinding commandBinding = pStream->m_CommandBinds[bindingIndex];
			controllerBinding.Create(command, stream, commandBinding.input.device, commandBinding.input.bDevID, commandBinding.input.object, commandBinding.input.binding);
		}
		else
			controllerBinding.Create(command, stream, INPUT_DEVICE_COUNT, 0, 0, 0);
		m_dBindingList.Add(controllerBinding);
	}
}
#else
void ISilentHillControllerRemapManager::RemapCommand(int command, unsigned char binding) // FUNCTION: SHH360 0x82b21018
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCommand() == command)
		{
			UpdateManagerByCommand(command, m_dBindingList[i].GetCurrentBinding(), binding);
			m_dBindingList[i].UpdateBinding(binding);
			return;
		}
	}
	ASSERT(FALSE);
}
#endif

#ifndef _XBOX
void ISilentHillControllerRemapManager::UpdateManager() // FUNCTION: SHH 0x10e20380
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->ModifyBinding(
			m_dBindingList[i].GetStream(), m_dBindingList[i].GetCommand(),
			m_dBindingList[i].GetPreviousDevice(), m_dBindingList[i].GetCurrentDevice(),
			m_dBindingList[i].GetPreviousDeviceID(), m_dBindingList[i].GetCurrentDeviceID(),
			m_dBindingList[i].GetPreviousObject(), m_dBindingList[i].GetCurrentObject(),
			m_dBindingList[i].GetPreviousBinding(), m_dBindingList[i].GetCurrentBinding());
		if (m_dBindingList[i].GetStream() == 1)
		{
			unsigned char command = m_dBindingList[i].GetCommand();
			unsigned char device = m_dBindingList[i].GetCurrentDevice();
			if (command == COMMAND_PC_UNK89 || command == COMMAND_PC_UNK90)
				IStandard->base.pIF->pStaticParams->totallySweetHack_CamX = (device != INPUT_DEVICE_COUNT);
			if (command == COMMAND_PC_UNK91 || command == COMMAND_PC_UNK92)
				IStandard->base.pIF->pStaticParams->totallySweetHack_CamY = (device != INPUT_DEVICE_COUNT);
		}
	}
}
void ISilentHillControllerRemapManager::RemapCommand(unsigned char stream, unsigned char command, unsigned char device,
	unsigned char deviceID, unsigned char object, unsigned char binding) // FUNCTION: SHH 0x10e205f0
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCommand() == command && m_dBindingList[i].GetStream() == stream)
		{
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->ModifyBinding(
				stream, command,
				m_dBindingList[i].GetCurrentDevice(), device,
				m_dBindingList[i].GetCurrentDeviceID(), deviceID,
				m_dBindingList[i].GetCurrentObject(), object,
				m_dBindingList[i].GetCurrentBinding(), binding);
			m_dBindingList[i].UpdateBinding(device, deviceID, object, binding);
			return;
		}
	}





	ASSERT(FALSE);
}

bool ISilentHillControllerRemapManager::AreAllCommandsMapped() const // FUNCTION: SHH 0x10e20790
{
	static unsigned char commands[] =
	{
		COMMAND_FORWARD, COMMAND_BACKWARD, COMMAND_RIGHT, COMMAND_LEFT,
		COMMAND_ROLL, COMMAND_STALK, COMMAND_KICK, COMMAND_PUNCH,
		COMMAND_CLIMB_UP, COMMAND_EXT_6, COMMAND_EXT_5, COMMAND_RELOAD,
		COMMAND_BLOCK, COMMAND_USE, COMMAND_EXT_3, COMMAND_RIGHT_THUMBSTICK_BUTTON,
	};
	unsigned char device = INPUT_DEVICE_COUNT;
	unsigned char devIdx = INPUT_DEVICE_COUNT;
	unsigned char object = INPUT_OBJECT_COUNT;
	const unsigned char UNBOUND = INPUT_OBJECT_INVALID;
	const int commandCount = sizeof(commands) / sizeof(commands[0]);

	// The original returns true on the first required command without a binding.
	for (int i = 0; i < commandCount; ++i)
	{
		if (GetCurrentBinding(GetInputStreamID(), commands[i], device, devIdx, object) == UNBOUND)
			return true;
	}
	return false;
}

bool ISilentHillControllerRemapManager::IsStickCommand(unsigned char command) const // FUNCTION: SHH 0x10e20810
{
	if (command == COMMAND_FORWARD || command == COMMAND_BACKWARD || command == COMMAND_LEFT ||
		command == COMMAND_RIGHT || command == COMMAND_CAMERA_X || command == COMMAND_CAMERA_Y)
		return true;
	return false;
}
#else
void ISilentHillControllerRemapManager::SwapSelectAndBack() // FUNCTION: SHH360 0x82b21ba8
{
	if (!AreSelectAndBackSwapped())
	{
		RemapCommand(COMMAND_UI_BACK, 1);
		RemapCommand(COMMAND_JUMP, 1);
		RemapCommand(COMMAND_UI_SELECT, 2);
		RemapCommand(COMMAND_USE, 2);
	}
	else
	{
		RemapCommand(COMMAND_USE, 1);
		RemapCommand(COMMAND_UI_SELECT, 1);
		RemapCommand(COMMAND_UI_BACK, 2);
		RemapCommand(COMMAND_JUMP, 2);
	}
}

void ISilentHillControllerRemapManager::ResetAllCommandsToDefault() // FUNCTION: SHH360 0x82b222a8
{
	for (int i = 0; i < m_dBindingList.Length(); ++i)
		ResetCommandToDefault(m_dBindingList.At(i).GetCommand());
}

void ISilentHillControllerRemapManager::ResetCommandToDefault(int command) // FUNCTION: SHH360 0x82b211f0
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCommand() == command)
		{
			UpdateManagerByCommand(command, m_dBindingList[i].GetCurrentBinding(), m_dBindingList[i].GetDefaultBinding());
			m_dBindingList[i].ClearBinding();
			return;
		}
	}
	ASSERT(FALSE);
}
#endif

#ifndef _XBOX
const char* ISilentHillControllerRemapManager::GetIconFileNameFromCommand(unsigned char command, bool bStruggleIcon) const // FUNCTION: SHH 0x10e20860
{
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		switch (command)
		{
		case COMMAND_KICK:
		case COMMAND_PC_UNK79:
			if (bStruggleIcon) return "pc_mouseleftflash";
			else return "shv_buttonpcmouseleft_32";
		case COMMAND_PUNCH:
		case COMMAND_PC_UNK80:
			if (bStruggleIcon) return "pc_mouserightflash";
			else return "shv_buttonpcmouseright_32";
		case COMMAND_JUMP:
		case COMMAND_BLOCK:
		case COMMAND_ROLL:
		case COMMAND_UI_SELECT:
			if (bStruggleIcon) return "pc_dodgeflash";
			else return "shv_buttonactionpc";
		}
	}
	else
	{
		if (command == COMMAND_KICK)
		{
			unsigned char dev, devIndex, object;
			unsigned char binding = GetCurrentBinding(GetInputStreamID(), COMMAND_KICK, dev, devIndex, object);
			unsigned char commands[] = { COMMAND_ROLL, COMMAND_JUMP, COMMAND_PUNCH, COMMAND_USE };
			const int count = sizeof(commands) / sizeof(commands[0]);
			for (int i = 0; i < count; ++i)
			{
				unsigned char checkDevice, checkDevID, checkObject;
				unsigned char checkBinding = GetCurrentBinding(GetInputStreamID(), commands[i], checkDevice, checkDevID, checkObject);
				if (binding == checkBinding && dev == checkDevice && devIndex == checkDevID && object == checkObject)
				{
					command = commands[i];
					break;
				}
			}
		}

		switch (command)
		{
		case COMMAND_ROLL:
		case COMMAND_UI_SELECT:
			if (bStruggleIcon) return "pc_1flash";
			else return "shv_buttonpccontrol1";
		case COMMAND_JUMP:
		case COMMAND_UI_BACK:
			if (bStruggleIcon) return "pc_2flash";
			else return "shv_buttonpccontrol2";
		case COMMAND_PUNCH:
		case COMMAND_UI_X:
			if (bStruggleIcon) return "pc_3flash";
			else return "shv_buttonpccontrol3";
		case COMMAND_USE:
		case COMMAND_UI_Y:
			if (bStruggleIcon) return "pc_4flash";
			else return "shv_buttonpccontrol4";
		case COMMAND_BLOCK:
			if (bStruggleIcon) return "pc_dodgeflash";
			else return "shv_buttonactionpc";
		}
	}

	Warning(WARNING_Programming, TString("Command #%d not associated with button icon", command));
	return 0;
}

void ISilentHillControllerRemapManager::ResetAllCommandsToDefault() // FUNCTION: SHH 0x10e20c20
{
	for (int i = 0; i < m_dBindingList.Length(); ++i)
		ResetCommandToDefault(m_dBindingList.At(i).GetCommand());
}

void ISilentHillControllerRemapManager::ResetCommandToDefault(unsigned char command) // FUNCTION: SHH 0x10e20c80
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCommand() == command && m_dBindingList[i].GetStream() == GetInputStreamID())
		{
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->ModifyBinding(
				GetInputStreamID(),
				command,
				m_dBindingList[i].GetCurrentDevice(), m_dBindingList[i].GetDefaultDevice(),
				m_dBindingList[i].GetCurrentDeviceID(), m_dBindingList[i].GetDefaultDeviceID(),
				m_dBindingList[i].GetCurrentObject(), m_dBindingList[i].GetDefaultObject(),
				m_dBindingList[i].GetCurrentBinding(), m_dBindingList[i].GetDefaultBinding());
			m_dBindingList[i].ClearBinding();
			return;
		}
	}



	ASSERT(FALSE);
}

unsigned char ISilentHillControllerRemapManager::FindCommandWithBinding(unsigned char device,
	unsigned char deviceID, unsigned char object, unsigned char binding) const // FUNCTION: SHH 0x10e20ea0
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCurrentBinding() == binding &&
			m_dBindingList[i].GetCurrentDevice() == device &&
			m_dBindingList[i].GetCurrentDeviceID() == deviceID &&
			m_dBindingList[i].GetCurrentObject() == object &&
			m_dBindingList[i].GetStream() == GetInputStreamID())
		{
			return m_dBindingList[i].GetCommand();
		}
	}
	return COMMAND_INVALID;
}

#endif

#ifdef _XBOX
int ISilentHillControllerRemapManager::GetCommandFromString(const TString& commandString) const // FUNCTION: SHH360 0x82b20558
#else
unsigned char ISilentHillControllerRemapManager::GetCommandFromString(const TString& commandString) const // FUNCTION: SHH 0x10e20ff0
#endif
{
	if (commandString == "COMMAND_KICK")
		return COMMAND_KICK;
	else if (commandString == "COMMAND_JUMP")
		return COMMAND_JUMP;
	else if (commandString == "COMMAND_PUNCH")
		return COMMAND_PUNCH;
	else if (commandString == "COMMAND_USE")
		return COMMAND_USE;
	else if (commandString == "COMMAND_STALK")
		return COMMAND_STALK;
	else if (commandString == "COMMAND_CAMERA_X")
		return COMMAND_CAMERA_X;
	else if (commandString == "COMMAND_FORWARD")
		return COMMAND_FORWARD;
	else if (commandString == "COMMAND_SHOWHUD")
		return COMMAND_SHOWHUD;
	else if (commandString == "COMMAND_MOVEMENT")
		return COMMAND_FORWARD;
	else if (commandString == "COMMAND_CAMERA")
		return COMMAND_CAMERA_X;

	if (commandString == "ACTION")
#ifdef _XBOX
		return COMMAND_KICK;
#else
		return COMMAND_ROLL;
#endif
	else if (commandString == "LIGHT_ATTACK")
		return COMMAND_KICK;
	else if (commandString == "HEAVY_ATTACK")
		return COMMAND_PUNCH;
	else if (commandString == "DEFENSE")
		return COMMAND_JUMP;
	else if (commandString == "TARGETING")
		return COMMAND_STALK;
	else if (commandString == "INVENTORY_WHEEL")
		return COMMAND_BLOCK;
	else if (commandString == "FIRE")
		return COMMAND_EXT_1;
	else if (commandString == "COMBAT_WHEEL")
		return COMMAND_RELOAD;
	else if (commandString == "UI_TOGGLE_MAP")
		return COMMAND_USE;

	if (commandString == "COMMAND_UI_SELECT")
		return COMMAND_UI_SELECT;
	else if (commandString == "COMMAND_UI_BACK")
		return COMMAND_UI_BACK;
	else if (commandString == "COMMAND_RIGHT_THUMBSTICK_BUTTON")
		return COMMAND_RIGHT_THUMBSTICK_BUTTON;
	else if (commandString == "COMMAND_UI_X")
		return COMMAND_UI_X;
	else if (commandString == "COMMAND_UI_Y")
		return COMMAND_UI_Y;

	return COMMAND_INVALID;
}

#ifndef _XBOX
unsigned char ISilentHillControllerRemapManager::GetCurrentBinding(unsigned char stream, unsigned char command,
	unsigned char& device, unsigned char& deviceID, unsigned char& object) const // FUNCTION: SHH 0x10e212c0
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCommand() == command && m_dBindingList[i].GetStream() == stream)
		{
			device = m_dBindingList[i].GetCurrentDevice();
			deviceID = m_dBindingList[i].GetCurrentDeviceID();
			object = m_dBindingList[i].GetCurrentObject();
			return m_dBindingList[i].GetCurrentBinding();
		}
	}
	return INPUT_OBJECT_INVALID;
}

unsigned char ISilentHillControllerRemapManager::GetDefaultBinding(unsigned char command, unsigned char& device,
	unsigned char& deviceID, unsigned char& object) const // FUNCTION: SHH 0x10e213f0
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCommand() == command && m_dBindingList[i].GetStream() == GetInputStreamID())
		{
			device = m_dBindingList[i].GetDefaultDevice();
			deviceID = m_dBindingList[i].GetDefaultDeviceID();
			object = m_dBindingList[i].GetDefaultObject();
			return m_dBindingList[i].GetDefaultBinding();
		}
	}
	return INPUT_OBJECT_INVALID;
}

// FUNCTION: SHH 0x10e21be0 // FUNCTION: SHH360 0x82b218f0
// FUNCTION: SHH 0x10e21c10 // FUNCTION: SHH360 0x82b21928
// FUNCTION: SHH 0x10e21ca0 // FUNCTION: SHH360 0x82b219b8
// FUNCTION: SHH 0x10e21cd0 // FUNCTION: SHH360 0x82b218d8
// FUNCTION: SHH 0x10e21cf0 // FUNCTION: SHH360 0x82b218e8
// FUNCTION: SHH 0x10e21d00 ??_EISilentHillControllerRemapManager@@UAEPAXI@Z // FUNCTION: SHH360 0x82b22640
// FUNCTION: SHH 0x10e21f20
// FUNCTION: SHH 0x10e220e0
// FUNCTION: SHH 0x10e22b00 // FUNCTION: SHH360 0x82b209e8
// FUNCTION: SHH 0x10e22c80 // FUNCTION: SHH360 0x82b20d10
// FUNCTION: SHH 0x10e22cb0 // FUNCTION: SHH360 0x82b22360
// FUNCTION: SHH 0x10e22e50 ??_G?$TScriptDefTemplate@UISilentHillControllerRemapManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b20ac0

void TSilentHillControllerBinding::Create(unsigned char command, unsigned char stream, unsigned char device,
	unsigned char deviceID, unsigned char object, unsigned char binding) // FUNCTION: SHH 0x10e1fa80
{
	m_command = command;
	m_stream = stream;
	m_defaultDevice = device;
	m_currentDevice = device;
	m_previousDevice = device;
	m_defaultDeviceID = deviceID;
	m_currentDeviceID = deviceID;
	m_previousDeviceID = deviceID;
	m_defaultObject = object;
	m_currentObject = object;
	m_previousObject = object;
	m_defaultBinding = binding;
	m_currentBinding = binding;
	m_previousBinding = binding;
}

void TSilentHillControllerBinding::UpdateBinding(unsigned char device, unsigned char deviceID,
	unsigned char object, unsigned char binding) // FUNCTION: SHH 0x10e1fcb0
{
	m_previousDevice = m_currentDevice;
	m_currentDevice = device;
	m_previousDeviceID = m_currentDeviceID;
	m_currentDeviceID = deviceID;
	m_previousObject = m_currentObject;
	m_currentObject = object;
	m_previousBinding = m_currentBinding;
	m_currentBinding = binding;
}

#else
void TSilentHillControllerBinding::Create(COMMAND command, unsigned char binding) // FUNCTION: SHH360 0x82b202f8
{
	m_command = command;
	m_defaultBinding = binding;
	m_currentBinding = binding;
	m_previousBinding = binding;
}

void TSilentHillControllerBinding::UpdateBinding(unsigned char binding) // FUNCTION: SHH360 0x82b203c8
{
	m_previousBinding = m_currentBinding;
	m_currentBinding = binding;
}

int ISilentHillControllerRemapManager::GetInputStreamID() const // FUNCTION: SHH360 0x82b20450
{
	return IStandard->base.pIF->pDynamicParams->inputstream;
}

TInputStream* ISilentHillControllerRemapManager::GetInputStream() const // FUNCTION: SHH360 0x82b20468
{
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputStream(INPUT_STREAM(GetInputStreamID()));
}

void ISilentHillControllerRemapManager::CreateBindingList() // FUNCTION: SHH360 0x82b22888
{
	TInputStream* pStream = GetInputStream();
	if (!pStream)
		return;

	CreateBindingByCommand(COMMAND(COMMAND_PUNCH), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_KICK), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_JUMP), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_USE), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_STALK), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_EXT_1), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_BLOCK), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_RELOAD), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_FORWARD), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_BACKWARD), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_RIGHT), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_LEFT), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_CAMERA_X), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_CAMERA_Y), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_UI_SELECT), pStream);
	CreateBindingByCommand(COMMAND(COMMAND_UI_BACK), pStream);
}

void ISilentHillControllerRemapManager::CreateBindingByCommand(COMMAND eCommand, TInputStream* pStream) // FUNCTION: SHH360 0x82b22808
{
	TCommandStateContainer& CommandMap = pStream->m_CommandBindsIndex[eCommand];
	for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; ++i)
	{
		if (CommandMap.m_CommandStateIndex[i] != 0xFF)
		{
			int bindingIndex = CommandMap.m_CommandStateIndex[i];
			TCommandBinding commandBinding = pStream->m_CommandBinds[bindingIndex];
			TSilentHillControllerBinding controllerBinding;
			controllerBinding.Create(eCommand, commandBinding.input.binding);
			m_dBindingList.Add(controllerBinding);
		}
	}
}

void ISilentHillControllerRemapManager::UpdateManagerByCommand(int command, unsigned char oldBinding, unsigned char newBinding) // FUNCTION: SHH360 0x82b204b0 // The input header still declares INPUT_DEVICE as a byte.
{
	INPUT_STREAM stream = INPUT_STREAM(GetInputStreamID());
	TInputStream* pStream = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputStream(stream);
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->ModifyBinding(
		stream, COMMAND(command), pStream->m_device, oldBinding, newBinding);
}

void ISilentHillControllerRemapManager::UpdateManager() // FUNCTION: SHH360 0x82b20e78 // UpdateManagerByCommand inlines the PC device type.
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		UpdateManagerByCommand(m_dBindingList[i].GetCommand(), m_dBindingList[i].GetDefaultBinding(), m_dBindingList[i].GetCurrentBinding());
	}
}

bool ISilentHillControllerRemapManager::AreAllCommandsMapped() const // FUNCTION: SHH360 0x82b21c70
{
	return FindCommandWithBinding(0) == COMMAND_INVALID;
}

bool ISilentHillControllerRemapManager::IsStickCommand(int command) const // FUNCTION: SHH360 0x82b20518
{
	if (command == COMMAND_FORWARD || command == COMMAND_BACKWARD || command == COMMAND_LEFT ||
		command == COMMAND_RIGHT || command == COMMAND_CAMERA_X || command == COMMAND_CAMERA_Y)
		return true;
	return false;
}

bool ISilentHillControllerRemapManager::AreSticksSwapped() const // FUNCTION: SHH360 0x82b219f8
{
	return GetCurrentBinding(COMMAND_FORWARD) != GetDefaultBinding(COMMAND_FORWARD);
}

void ISilentHillControllerRemapManager::SwapSticks() // FUNCTION: SHH360 0x82b21a50
{
	if (!AreSticksSwapped())
	{
		RemapCommand(COMMAND_FORWARD, 5);
		RemapCommand(COMMAND_BACKWARD, 5);
		RemapCommand(COMMAND_LEFT, 4);
		RemapCommand(COMMAND_RIGHT, 4);
		RemapCommand(COMMAND_CAMERA_X, 1);
		RemapCommand(COMMAND_CAMERA_Y, 2);
	}
	else
	{
		ResetCommandToDefault(COMMAND_FORWARD);
		ResetCommandToDefault(COMMAND_BACKWARD);
		ResetCommandToDefault(COMMAND_LEFT);
		ResetCommandToDefault(COMMAND_RIGHT);
		ResetCommandToDefault(COMMAND_CAMERA_X);
		ResetCommandToDefault(COMMAND_CAMERA_Y);
	}
}

bool ISilentHillControllerRemapManager::AreSelectAndBackSwapped() const // FUNCTION: SHH360 0x82b21b50
{
	return GetCurrentBinding(COMMAND_UI_SELECT) != GetDefaultBinding(COMMAND_UI_SELECT);
}

int ISilentHillControllerRemapManager::FindCommandWithBinding(unsigned char binding) const // FUNCTION: SHH360 0x82b21420
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCurrentBinding() == binding && !IsStickCommand(m_dBindingList[i].GetCommand()))
			return m_dBindingList[i].GetCommand();
	}
	return COMMAND_INVALID;
}

unsigned char ISilentHillControllerRemapManager::GetCurrentBinding(int command) const // FUNCTION: SHH360 0x82b21590
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCommand() == command)
			return m_dBindingList[i].GetCurrentBinding();
	}
	return 0;
}

unsigned char ISilentHillControllerRemapManager::GetDefaultBinding(int command) const // FUNCTION: SHH360 0x82b216b0
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCommand() == command)
			return m_dBindingList[i].GetDefaultBinding();
	}
	return 0;
}

#endif

#ifdef _XBOX
#include "SHV_ISilentHillGuiManager.h"

#define BUTTON_ICON(ps3, ps3Flash, xbox, xboxFlash) \
	if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetUIPlatform() == _UI::UIPlatform_Playstation_3) \
	{ \
		if (bStruggleIcon) return ps3Flash; \
		else return ps3; \
	} \
	else \
	{ \
		if (bStruggleIcon) return xboxFlash; \
		else return xbox; \
	}

const char* ISilentHillControllerRemapManager::GetIconFileNameFromCommand(int command, bool bStruggleIcon) const // FUNCTION: SHH360 0x82b21ca0
{
	switch (command)
	{
	case COMMAND_UI_X: BUTTON_ICON("shv_buttonps3_square_32", "shv_squareflash", "shv_buttonxbox360_x_32", "shv_x360xflash");
	case COMMAND_UI_Y: BUTTON_ICON("shv_buttonps3_triangle_32", "shv_triangleflash", "shv_buttonxbox360_y_32", "shv_yflash");
	case COMMAND_UI_STICK_LEFT: BUTTON_ICON("shv_buttonps3stickl", "shv_lshake", "shv_buttonstickx360_l", "shv_lshake");
	case COMMAND_UI_STICK_RIGHT: BUTTON_ICON("shv_buttonps3stickl", "shv_lshake", "shv_buttonstickx360_l", "shv_lshake");
	case COMMAND_UI_STICK_UP: BUTTON_ICON("shv_buttonps3stickl", "shv_lshake", "shv_buttonstickx360_l", "shv_lshake");
	case COMMAND_UI_STICK_DOWN: BUTTON_ICON("shv_buttonps3stickl", "shv_lshake", "shv_buttonstickx360_l", "shv_lshake");
	case COMMAND_SHOWHUD: BUTTON_ICON("shv_buttonxbox360_back", "none", "shv_buttonxbox360_back", "none");
	case COMMAND_RIGHT_THUMBSTICK_BUTTON: BUTTON_ICON("shv_buttonps3stickr", "none", "shv_buttonstickx360_r", "none");
	default:
	{
		unsigned char currentBinding = GetCurrentBinding(command);
		if (IsStickCommand(command))
		{
			switch (currentBinding)
			{
			case 1: BUTTON_ICON("shv_buttonps3stickl", "shv_lshake", "shv_buttonstickx360_l", "shv_lshake");
			case 2: BUTTON_ICON("shv_buttonps3stickl", "shv_lshake", "shv_buttonstickx360_l", "shv_lshake");
			case 4: BUTTON_ICON("shv_buttonps3stickr", "shv_rshake", "shv_buttonstickx360_r", "shv_rshake");
			case 5: BUTTON_ICON("shv_buttonps3stickr", "shv_rshake", "shv_buttonstickx360_r", "shv_rshake");
			}
		}
		else
		{
			switch (currentBinding)
			{
			case 1: BUTTON_ICON("shv_buttonps3_x_32", "shv_xflash", "shv_buttonxbox360_a_32", "shv_aflash");
			case 2: BUTTON_ICON("shv_buttonps3_circle_32", "shv_circleflash", "shv_buttonxbox360_b_32", "shv_bflash");
			case 3: BUTTON_ICON("shv_buttonps3_square_32", "shv_squareflash", "shv_buttonxbox360_x_32", "shv_x360xflash");
			case 4: BUTTON_ICON("shv_buttonps3_triangle_32", "shv_triangleflash", "shv_buttonxbox360_y_32", "shv_yflash");
			case 7: BUTTON_ICON("shv_buttonps3l1", "shv_l1flash", "shv_buttonxboxlb", "shv_lbflash");
			case 8: BUTTON_ICON("shv_buttonps3r1", "shv_r1flash", "shv_buttonxboxrb", "shv_rbflash");
			case 17: BUTTON_ICON("shv_buttonps3l2", "shv_l2flash", "shv_buttonxboxlt", "shv_ltflash");
			case 18: BUTTON_ICON("shv_buttonps3r2", "shv_r2flash", "shv_buttonxboxrt", "shv_rtflash");
			}
		}
	}
	}

	Warning(WARNING_Programming, TString("Command #%d not associated with button icon", command));
	return 0;
}
#undef BUTTON_ICON
#endif

#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10e21d90 ??0?$TArray@UTSilentHillControllerBinding@@@@QAE@XZ // FUNCTION: SHH360 0x82b20b10
template TArray<TSilentHillControllerBinding>::TArray();
// FUNCTION: SHH 0x10e21e10 ??1?$TArray@UTSilentHillControllerBinding@@@@UAE@XZ
template TArray<TSilentHillControllerBinding>::~TArray();
// FUNCTION: SHH 0x10e21fc0 ?OnHeapSwitch@?$TArray@UTSilentHillControllerBinding@@@@UAEXXZ
template void TArray<TSilentHillControllerBinding>::OnHeapSwitch();
// FUNCTION: SHH 0x10e22000 ?OnHeapReset@?$TArray@UTSilentHillControllerBinding@@@@UAEXXZ
template void TArray<TSilentHillControllerBinding>::OnHeapReset();
// FUNCTION: SHH 0x10e22200 ?Add@?$TArray@UTSilentHillControllerBinding@@@@QAEHABUTSilentHillControllerBinding@@@Z // FUNCTION: SHH360 0x82b22748
template int TArray<TSilentHillControllerBinding>::Add(TSilentHillControllerBinding const&);
// FUNCTION: SHH 0x10e223d0 ?At@?$TArray@UTSilentHillControllerBinding@@@@QAEAAUTSilentHillControllerBinding@@H@Z // FUNCTION: SHH360 0x82b20b78
template TSilentHillControllerBinding& TArray<TSilentHillControllerBinding>::At(int);
// FUNCTION: SHH 0x10e224c0 ?At@?$TArray@UTSilentHillControllerBinding@@@@QBEABUTSilentHillControllerBinding@@H@Z // FUNCTION: SHH360 0x82b20c00
template TSilentHillControllerBinding const& TArray<TSilentHillControllerBinding>::At(int)const ;
// FUNCTION: SHH 0x10e225b0 ?Erase@?$TArray@UTSilentHillControllerBinding@@@@QAEXPAUTSilentHillControllerBinding@@0@Z // FUNCTION: SHH360 0x82b20d58
template void TArray<TSilentHillControllerBinding>::Erase(TSilentHillControllerBinding*, TSilentHillControllerBinding*);
// FUNCTION: SHH 0x10e226d0 ?Expand@?$TArray@UTSilentHillControllerBinding@@@@AAEXH@Z // FUNCTION: SHH360 0x82b226a0
template void TArray<TSilentHillControllerBinding>::Expand(int);
// FUNCTION: SHH 0x10e22770 ?MoveToNewBuffer@?$TArray@UTSilentHillControllerBinding@@@@AAEXXZ // FUNCTION: SHH360 0x82b22458
template void TArray<TSilentHillControllerBinding>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e22860 ?SetAllocLength@?$TArray@UTSilentHillControllerBinding@@@@QAEXH@Z // FUNCTION: SHH360 0x82b224f8
template void TArray<TSilentHillControllerBinding>::SetAllocLength(int);
// FUNCTION: SHH 0x10e22ab0 ?Allocate@?$TArray@UTSilentHillControllerBinding@@@@CAPAUTSilentHillControllerBinding@@H@Z // FUNCTION: SHH360 0x82b20c88
template TSilentHillControllerBinding* TArray<TSilentHillControllerBinding>::Allocate(int);
// FUNCTION: SHH 0x10e22390

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x82b203d8 ??1?$TScriptDefTemplate@UISilentHillControllerRemapManager@@@@UAA@XZ
// FUNCTION: SHH360 0x82b20990 ??0?$TScriptDefTemplate@UISilentHillControllerRemapManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b209d8 ?GetRTTIName@ISilentHillControllerRemapManager@@SAPBDXZ
// FUNCTION: SHH360 0x82b20b68 ?IsPtrType@?$type_utils@UTSilentHillControllerBinding@@@@SA_NXZ
// FUNCTION: SHH360 0x82b20b70 ?IsInGlobalHeap@?$type_utils@UTSilentHillControllerBinding@@@@SA_NABUTSilentHillControllerBinding@@@Z
// FUNCTION: SHH360 0x82b20cd8 ?GetRTTI@ISilentHillControllerRemapManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b20d48 ??A?$TArray@UTSilentHillControllerBinding@@@@QAAAAUTSilentHillControllerBinding@@H@Z
// FUNCTION: SHH360 0x82b20d50 ??A?$TArray@UTSilentHillControllerBinding@@@@QBAABUTSilentHillControllerBinding@@H@Z

// FUNCTION: SHH360 0x82b20cb0 ??$placement_new@UTSilentHillControllerBinding@@U1@@@YAPAUTSilentHillControllerBinding@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b20e08 ??$UninitializedCopyOpt@PAUTSilentHillControllerBinding@@PAU1@@detail@opt@@YAXPAUTSilentHillControllerBinding@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b20e40 ??$MoveOpt@PAUTSilentHillControllerBinding@@PAU1@@detail@opt@@YAXPAUTSilentHillControllerBinding@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b217d0 ??$UninitializedCopy@PAUTSilentHillControllerBinding@@PAU1@@opt@@YAXPAUTSilentHillControllerBinding@@00@Z
// FUNCTION: SHH360 0x82b21810 ??$Move@PAUTSilentHillControllerBinding@@PAU1@@opt@@YAXPAUTSilentHillControllerBinding@@00@Z
// FUNCTION: SHH360 0x83197578 static ??__E__s_ISilentHillControllerRemapManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e07c8 static ??__F__s_ISilentHillControllerRemapManagerScriptDef@@YAXXZ
