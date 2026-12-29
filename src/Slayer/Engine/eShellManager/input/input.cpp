// input.cpp -- input polling and frame queues.
#include "input.h"
#include <string.h>



TIF_Input::TIF_Input() : TIF_Standard(0x10000, "Input interface", 0, sizeof(TIF_Input)), m_lFrames(0), m_lQueued(0), m_pCallback(0) // FUNCTION: SHH 0x10f43c60 // FUNCTION: SHH360 0x829dc498
{


}

TIF_Input::~TIF_Input() // FUNCTION: SHH 0x10f43d50 // FUNCTION: SHH360 0x829dc550
{
	for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
		ClearAndDelete(m_rgdlpDevices[device]);


}

bool TIF_Input::Init(void* lpvWindowHandle) // FUNCTION: SHH 0x10f43e30 // FUNCTION: SHH360 0x829dc840
{



	for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
	{
		unsigned char count = GetPortCount(static_cast<INPUT_DEVICE>(device));
		if (count)
		{
			for (int frame = 0; frame < MAX_INPUT_FRAMES; ++frame)
			{
				TInputData data;
				memset(&data, 0, sizeof(data));
				m_rgFrames[frame].m_rgdEvents[device].SetLength(count, data);
			}
		}
	}
	return true;
}




























void TIF_Input::UnBlockAllDevices() // FUNCTION: SHH 0x10f440b0 // FUNCTION: SHH360 0x829dafa8
{
	for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
	{
		for (int id = 0; id < m_rgdlpDevices[device].Length(); ++id)
		{
			if (m_rgdlpDevices[device][id])
				m_rgdlpDevices[device][id]->UnBlock();
		}
	}
}

void TIF_Input::ClearControllers() // FUNCTION: SHH 0x10f44160 // FUNCTION: SHH360 0x829db0d0
{
	for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
	{
		for (int id = 0; id < m_rgdlpDevices[device].Length(); ++id)
		{
			if (device == INPUT_DEVICE_CONTROLLER)
			{
				for (int frame = 0; frame < MAX_INPUT_FRAMES; ++frame)
					m_rgFrames[frame].m_rgdEvents[device][id].ClearController();
			}
		}
	}
}

void TIF_Input::Update(int lMinFrames) // FUNCTION: SHH 0x10f44210 // FUNCTION: SHH360 0x829db1e0
{
#ifndef _XBOX
	m_previousFrame = m_rgFrames[0];
#endif
	if (lMinFrames < 1)
		lMinFrames = 1;
	if (lMinFrames > MAX_INPUT_FRAMES)
		lMinFrames = MAX_INPUT_FRAMES;

	while (m_lQueued < lMinFrames)
		Poll();

	for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
	{

		for (int id = 0; id < m_rgdlpDevices[device].Length(); ++id)
		{
			if (m_rgdlpDevices[device][id])
			{
				m_rgdlpDevices[device][id]->Update();
				m_rgdlpDevices[device][id]->UpdateState(m_rgFrames);
			}


			else if (device == INPUT_DEVICE_CONTROLLER)
			{
				for (int frame = 0; frame < m_lQueued; ++frame)
					m_rgFrames[frame].m_rgdEvents[device][id].ClearController();
			}
			else
			{
				for (int frame = 0; frame < m_lQueued; ++frame)
					MemSet(&m_rgFrames[frame].m_rgdEvents[device][id], 0, sizeof(TInputData));
			}
		}
	}
	m_lFrames = m_lQueued;
	m_lQueued = 0;
}
unsigned int TIF_Input::GetInput(TInputFrame** lplpFrame) // FUNCTION: SHH 0x10f44450 // FUNCTION: SHH360 0x829da828
{
#ifdef _XBOX
	ASSERT(lplpFrame);
#else

	ASSERT(lplpFrame);
#endif
	*lplpFrame = m_rgFrames;
	return m_lFrames;
}











unsigned int TIF_Input::GetDebugKeys(unsigned char** __formal) // FUNCTION: SHH 0x10f44530 // FUNCTION: SHH360 0x829da888
{
	return 0;
}






void TIF_Input::Poll() // FUNCTION: SHH 0x10f44550 // FUNCTION: SHH360 0x829db600
{
	if (m_lQueued < MAX_INPUT_FRAMES)
		{
		for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
		{
			for (int id = 0; id < m_rgdlpDevices[device].Length(); ++id)
			{
				if (m_rgdlpDevices[device][id])
					m_rgdlpDevices[device][id]->Poll();
			}
		}

		++m_lQueued;
	}

}

void TIF_Input::GetControllerChanges(unsigned int* lpulInsertions, unsigned int* lpulRemovals) // FUNCTION: SHH 0x10f44630 // FUNCTION: SHH360 0x829da898
{
}

void TIF_Input::GetControllerState(unsigned int* lpulState) // FUNCTION: SHH 0x10f44640 // FUNCTION: SHH360 0x829da8a0
{
}
















TInputDevice::TInputDevice(INPUT_DEVICE device, unsigned char bDevID, TIF_Input* lpInput) // FUNCTION: SHH 0x10f44670 // FUNCTION: SHH360 0x829dc110
	: m_lpInput(lpInput), m_device(device), m_bDevID(bDevID), m_lEvents(0), m_fDeadZone(0.0f), m_fSaturationZone(1.0f)
{

#ifndef _XBOX


	ASSERT(m_lpInput);
#endif
	ClearEvents();
	MemSet(m_rgEvents, 0, sizeof(m_rgEvents));
}
TInputDevice::~TInputDevice() // FUNCTION: SHH 0x10f44770 // FUNCTION: SHH360 0x829dc1c8
{
}
void TInputDevice::ClearEvents() // FUNCTION: SHH 0x10f447a0 // FUNCTION: SHH360 0x829da8b0
{
	if (m_device == INPUT_DEVICE_CONTROLLER)
	{
		for (int i = 0; i < MAX_INPUT_FRAMES; ++i)
			m_rgEvents[i].ClearController();
	}
	else
	{
		MemSet(m_rgEvents, 0, sizeof(m_rgEvents));
	}
}
void TInputDevice::ClearEvent(unsigned int event) // FUNCTION: SHH 0x10f44800 // FUNCTION: SHH360 0x829da930
{
	if (m_device == INPUT_DEVICE_CONTROLLER)
		m_rgEvents[event].ClearController();
	else
		MemSet(&m_rgEvents[event], 0, sizeof(m_rgEvents[event]));
}

bool TInputDevice::CanUnblock(TInputData& data) // FUNCTION: SHH 0x10f44850 // FUNCTION: SHH360 0x829da9b8
{
	return true;
}

void TInputDevice::Update() // FUNCTION: SHH 0x10f44860 // FUNCTION: SHH360 0x829db748
{


	int frame = 0;



	if (!m_lpInput)
		return;
	if (m_fBlock)
	{
			while (frame < m_lEvents)
		{
			if (CanUnblock(m_rgEvents[frame]))
			{
				m_lpInput->m_rgFrames[frame].m_rgdEvents[m_device][m_bDevID] = m_rgEvents[frame];
				m_fBlock = false;
				break;
			}




			if (m_device == INPUT_DEVICE_CONTROLLER)
				m_lpInput->m_rgFrames[frame].m_rgdEvents[m_device][m_bDevID].ClearController();

			else


				MemSet(&m_lpInput->m_rgFrames[frame].m_rgdEvents[m_device][m_bDevID], 0, sizeof(TInputData));


			++frame;
		}

	}

	while (frame < m_lEvents && frame < MAX_INPUT_FRAMES)
	{
		m_lpInput->m_rgFrames[frame].m_rgdEvents[m_device][m_bDevID] = m_rgEvents[frame];

		++frame;
	}



	while (frame < m_lpInput->m_lQueued && frame < MAX_INPUT_FRAMES)
	{
		if (m_device == INPUT_DEVICE_CONTROLLER)

			m_lpInput->m_rgFrames[frame].m_rgdEvents[m_device][m_bDevID].ClearController();

		else


			MemSet(&m_lpInput->m_rgFrames[frame].m_rgdEvents[m_device][m_bDevID], 0, sizeof(TInputData));


		++frame;
	}

	m_lEvents = 0;
}

void TInputDevice::AdjustValueToZones(float& value) // FUNCTION: SHH 0x10f44b10 // FUNCTION: SHH360 0x829da9c0
{
	if (!m_lpInput)
		return;


	float sign;
	if (value < 0.0)
	{
		sign = -1.0f;
		value = -value;
	}
	else
		sign = 1.0f;


	if (value <= m_fDeadZone)
		value = 0.0f;


	else if (value <= m_fSaturationZone)


		value = (value - m_fDeadZone) / (m_fSaturationZone - m_fDeadZone);




	else
		value = 1.0f;

	value *= sign;
}

void TIF_Input::BlockAllDevicesUntilRelease(INPUT_DEVICE device) // FUNCTION: SHH 0x10f43f00 // FUNCTION: SHH360 0x829dad70
{
	for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
	{
		for (int id = 0; id < m_rgdlpDevices[device].Length(); ++id)
		{
			if (m_rgdlpDevices[device][id])
				m_rgdlpDevices[device][id]->BlockUntilRelease();
		}
	}

	for (int frame = 0; frame < m_lFrames; ++frame)
	{
		for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
		{
			if (device == INPUT_DEVICE_CONTROLLER)
			{
				TArray<TInputData>& events = m_rgFrames[frame].m_rgdEvents[device];
				for (int id = 0; id < events.Length(); ++id)
					events[id].ClearController();
			}
			else
			{
				MemSet(m_rgFrames[frame].m_rgdEvents[device].Begin(), 0, m_rgFrames[frame].m_rgdEvents[device].Length() * sizeof(TInputData));
			}
		}
	}
}

unsigned char TIF_Input::GetDeviceCount(INPUT_DEVICE device) // FUNCTION: SHH 0x10f444b0 // FUNCTION: SHH360 0x829db528
{
	unsigned char count = 0;
	for (int id = 0; id < m_rgdlpDevices[device].Length(); ++id)
	{
		if (m_rgdlpDevices[device][id])
			++count;
	}
	return count;
}

bool TIF_Input::SetMotorSpeed(INPUT_DEVICE device, unsigned char bDevID, float rMotor1, float rMotor2) // FUNCTION: SHH 0x10f44540 // FUNCTION: SHH360 0x829da890
{
	return false;
}

void TIF_Input::SetDeviceChangeCallback(void (*pCallback)(INPUT_DEVICE, unsigned char, bool)) // FUNCTION: SHH 0x10f44650 // FUNCTION: SHH360 0x829da8a8
{
	m_pCallback = pCallback;
}


// FUNCTION: SHH 0x10f45300 ??4?$TArray@UTInputData@@@@QAEAAU0@ABU0@@Z // The shared array assignment uses a different temporary order in the element copy.

// FUNCTION: SHH 0x10f45cb0 ?Reset@?$TArray@UTInputData@@@@QAEXXZ

// FUNCTION: SHH 0x10f45d80 ?Add@?$TArray@UTInputData@@@@QAEXABU1@@Z // The shared array Add overload uses different append and copy temporary slots.

// FUNCTION: SHH 0x10f45e10 ?Add@?$TArray@UTInputData@@@@QAEHABUTInputData@@@Z

// FUNCTION: SHH 0x10f463f0 ?MoveToNewBuffer@?$TArray@UTInputData@@@@AAEXXZ

// FUNCTION: SHH 0x10f464d0 ??$Add@PBUTInputData@@@?$TArray@UTInputData@@@@QAEXPBUTInputData@@0@Z


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f45010 ??_ETIF_Input@@UAEPAXI@Z // FUNCTION: SHH360 0x829dc730
// FUNCTION: SHH 0x10f45050 ??0TInputFrame@@QAE@XZ // FUNCTION: SHH360 0x829dc028
// FUNCTION: SHH 0x10f45080 ??1TInputFrame@@QAE@XZ // FUNCTION: SHH360 0x829dc090
// FUNCTION: SHH 0x10f45130 ??_GTInputDevice@@UAEPAXI@Z // FUNCTION: SHH360 0x829dc628
// FUNCTION: SHH 0x10f45bf0 ??_G?$TArray@UTInputData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x829dbd88
// FUNCTION: SHH 0x10f45c30 ??_G?$TArray@UTObjectState@@@@UAEPAXI@Z // FUNCTION: SHH360 0x829dbdd8
// FUNCTION: SHH 0x10f45c70 ??_G?$TArray@PAUTInputDevice@@@@UAEPAXI@Z // FUNCTION: SHH360 0x829dbe28
// FUNCTION: SHH 0x10f45170 ??0?$TArray@UTInputData@@@@QAE@XZ // FUNCTION: SHH360 0x829daa68
// FUNCTION: SHH 0x10f451f0 ??1?$TArray@UTInputData@@@@UAE@XZ // FUNCTION: SHH360 0x829dbae8
// FUNCTION: SHH 0x10f453e0 ?OnHeapSwitch@?$TArray@UTInputData@@@@UAEXXZ // FUNCTION: SHH360 0x829daac0
// FUNCTION: SHH 0x10f45420 ?OnHeapReset@?$TArray@UTInputData@@@@UAEXXZ // FUNCTION: SHH360 0x829dbb60
// FUNCTION: SHH 0x10f45500 ?SetLength@?$TArray@UTInputData@@@@QAEXHABUTInputData@@@Z // FUNCTION: SHH360 0x829dc780
// FUNCTION: SHH 0x10f45610 ??0?$TArray@UTObjectState@@@@QAE@XZ // FUNCTION: SHH360 0x829daaf0
// FUNCTION: SHH 0x10f45690 ??1?$TArray@UTObjectState@@@@UAE@XZ // FUNCTION: SHH360 0x829dbbc8
// FUNCTION: SHH 0x10f457a0 ?OnHeapSwitch@?$TArray@UTObjectState@@@@UAEXXZ // FUNCTION: SHH360 0x829dab48
// FUNCTION: SHH 0x10f457e0 ?OnHeapReset@?$TArray@UTObjectState@@@@UAEXXZ // FUNCTION: SHH360 0x829dbc40
// FUNCTION: SHH 0x10f458c0 ??0?$TArray@PAUTInputDevice@@@@QAE@XZ // FUNCTION: SHH360 0x829dab68
// FUNCTION: SHH 0x10f45940 ??1?$TArray@PAUTInputDevice@@@@UAE@XZ // FUNCTION: SHH360 0x829dbca8
// FUNCTION: SHH 0x10f45a30 ?OnHeapSwitch@?$TArray@PAUTInputDevice@@@@UAEXXZ // FUNCTION: SHH360 0x829dabc0
// FUNCTION: SHH 0x10f45a70 ?OnHeapReset@?$TArray@PAUTInputDevice@@@@UAEXXZ // FUNCTION: SHH360 0x829dbd20
// FUNCTION: SHH 0x10f45b30 ??$ClearAndDelete@U?$TArray@PAUTInputDevice@@@@@@YAXAAU?$TArray@PAUTInputDevice@@@@@Z // FUNCTION: SHH360 0x829dc1e0
// FUNCTION: SHH 0x10f45f90 ?Erase@?$TArray@UTInputData@@@@QAEXPAUTInputData@@0@Z // FUNCTION: SHH360 0x829dbe78
// FUNCTION: SHH 0x10f460a0 ?Expand@?$TArray@UTInputData@@@@AAEXH@Z // FUNCTION: SHH360 0x829dc688
// FUNCTION: SHH 0x10f46140 ?Clear@?$TArray@PAUTInputDevice@@@@QAEXXZ // FUNCTION: SHH360 0x829dbf40
// FUNCTION: SHH 0x10f461c0 ?SetAllocLength@?$TArray@UTInputData@@@@QAEXH@Z // FUNCTION: SHH360 0x829dc330
// FUNCTION: SHH 0x10f46510 ?Allocate@?$TArray@UTInputData@@@@CAPAUTInputData@@H@Z // FUNCTION: SHH360 0x829dac48


// FUNCTION: SHH360 0x829da808 ?BlockUntilRelease@TInputDevice@@QAAXXZ
// FUNCTION: SHH360 0x829da818 ?UnBlock@TInputDevice@@QAAXXZ
// FUNCTION: SHH360 0x829daae0 ?Length@?$TArray@UTInputData@@@@QBAHXZ
// FUNCTION: SHH360 0x829dabe0 ?Begin@?$TArray@UTInputData@@@@QAAPAUTInputData@@XZ
// FUNCTION: SHH360 0x829dabe8 ?End@?$TArray@UTInputData@@@@QAAPAUTInputData@@XZ
// FUNCTION: SHH360 0x829dac00 ?Begin@?$TArray@UTObjectState@@@@QAAPAUTObjectState@@XZ
// FUNCTION: SHH360 0x829dac08 ?Begin@?$TArray@PAUTInputDevice@@@@QAAPAPAUTInputDevice@@XZ
// FUNCTION: SHH360 0x829dac10 ?End@?$TArray@PAUTInputDevice@@@@QAAPAPAUTInputDevice@@XZ
// FUNCTION: SHH360 0x829dac28 ??$DestroyOpt@PAUTInputData@@@detail@opt@@YAXPAUTInputData@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829dac30 ?Length@?$TArray@UTObjectState@@@@QBAHXZ
// FUNCTION: SHH360 0x829dac38 ??$DestroyOpt@PAUTObjectState@@@detail@opt@@YAXPAUTObjectState@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829dac40 ??$DestroyOpt@PAPAUTInputDevice@@@detail@opt@@YAXPAPAUTInputDevice@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x829dac70 ??$placement_new@UTInputData@@U1@@@YAPAUTInputData@@PAXABU0@@Z
// FUNCTION: SHH360 0x829daca8 ??$Destroy@PAUTInputData@@@opt@@YAXPAUTInputData@@0@Z
// FUNCTION: SHH360 0x829dacb0 ?End@?$TArray@UTObjectState@@@@QAAPAUTObjectState@@XZ
// FUNCTION: SHH360 0x829dacd0 ??$Destroy@PAUTObjectState@@@opt@@YAXPAUTObjectState@@0@Z
// FUNCTION: SHH360 0x829dacd8 ??$Destroy@PAPAUTInputDevice@@@opt@@YAXPAPAUTInputDevice@@0@Z
// FUNCTION: SHH360 0x829dace0 ??$UninitializedCopyOpt@PAUTInputData@@PAU1@@detail@opt@@YAXPAUTInputData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829dad28 ??$MoveOpt@PAUTInputData@@PAU1@@detail@opt@@YAXPAUTInputData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829dbf88 ??$UninitializedCopy@PAUTInputData@@PAU1@@opt@@YAXPAUTInputData@@00@Z
// FUNCTION: SHH360 0x829dbfd8 ??$Move@PAUTInputData@@PAU1@@opt@@YAXPAUTInputData@@00@Z
