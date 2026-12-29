#ifndef I_DINPUT_H
#define I_DINPUT_H

#ifndef _XBOX
#include <windows.h>
#include <dinput.h>
#endif
#include "../i_xnainput.h"

struct TIF_Input_Implement : public TIF_Input
{
#ifdef _XBOX
protected:
	bool m_bIsKeyboardOn;
#else
	friend void L_RemapControllers(TIF_Input_Implement* lpInput);
protected:
#endif
	TXNAControllerManager m_XNAControllerManager;
#ifdef _XBOX
	void HandleDeviceChanges();
#else
	unsigned short m_nControllers;

	bool InitKeyboard();
	bool InitMouse();
	bool InitControllers();
#endif
	void UpdateDebugKeys();

public:
	TIF_Input_Implement();
	virtual ~TIF_Input_Implement();
	virtual bool Init(void* lpvWindowHandle);
	virtual void Update(int lMinFrames);
	virtual unsigned int GetDebugKeys(unsigned char** lplpcKeys);
	virtual bool SetMotorSpeed(INPUT_DEVICE device, unsigned char bDevID, float rMotor1, float rMotor2);
#ifndef _XBOX
	bool CreateController(const DIDEVICEINSTANCEA* lpddi);
#else
	virtual void GetControllerChanges(unsigned int* lpulInsertions, unsigned int* lpulRemovals);
	virtual void GetControllerState(unsigned int* lpulState);
	static void PreInit();
#endif
};

#ifndef _XBOX
struct TInputDevice_DI : public TInputDevice
{
protected:
	DIDEVCAPS m_caps;
	IDirectInputDevice8A* m_lpdid;
	GUID m_guidInstance;

	friend struct TIF_Input_Implement;
	friend void L_RemapControllers(TIF_Input_Implement* lpInput);

public:
	TInputDevice_DI(INPUT_DEVICE device, unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid);
	virtual ~TInputDevice_DI();
	virtual bool Poll();
	GUID GetInstanceGUID() { return m_guidInstance; }
	void SetInstanceGUID(GUID guid) { m_guidInstance = guid; }
};
#endif

struct TInputDeviceKeyboard
#ifdef _XBOX
	: public TInputDevice_Xbox
{
protected:
	unsigned char m_rgcState[MAX_NUM_KEYS];

public:
	TInputDeviceKeyboard(unsigned char bDevID, unsigned long dwPort, TIF_Input_Implement* lpInput);
#else
	: public TInputDevice_DI
{
public:
	TInputDeviceKeyboard(unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid);
#endif
	virtual bool Poll();
	virtual void UpdateState(TInputFrame* lpFrame);
	virtual TObjectState* GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier);
#ifndef _XBOX
	virtual bool CanUnblock(TInputData& data);
#endif
};

#ifndef _XBOX
struct TInputDeviceMouse : public TInputDevice_DI
{
public:
	TInputDeviceMouse(unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid);
	virtual bool Poll();
	virtual void UpdateState(TInputFrame* lpFrame);
	virtual TObjectState* GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier);
	virtual bool CanUnblock(TInputData& data);
};

struct TInputDeviceController : public TInputDevice_DI
{
public:
	TInputDeviceController(unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid);
	bool EnumAxes(const DIDEVICEOBJECTINSTANCEA* lpddoi);
	virtual bool Poll();
	virtual void UpdateState(TInputFrame* lpFrame);
	virtual TObjectState* GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier);
	virtual bool CanUnblock(TInputData& data);
};
#endif

#endif
