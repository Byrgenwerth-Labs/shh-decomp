#include "StdDynArray.hpp"
#ifdef _XBOX
// cwd-x360: SrcCore\GCore
// include-x360: ..\..\Slayer\Engine\eShellManager\input
#include <input.h>
#else
#include "Slayer/Engine/eShellManager/input/input.h"
#endif
#include "CommandManager.h"
#include "InstanceManager.h"
#include "GO.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "bindstrings.h"
#include "StdSimple.h"
#include "CharScriptImplement.h"
#include "ICharacter.h"
#include "TInstRenderData.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}

#define MAX_BUFFERED_EVENTS MAX_INPUT_FRAMES
#include "IRumbleRecorder.h"
#include "../../Slayer/Engine/eGraphics/system/rndDeviceManager.h"
#include "GCoreReal.h"
float autoValue1 = 0.0f;
float autoValue2 = 0.0f;

// include: c:\slayer\PC
#include "StdPlatformGuard.h"

#define BIND_JOY_AXIS(index, value) \
case index: { \
	float v = value; \
	if (CommandBinding.IsValid(v)) { \
		pCommandState->m_Info.m_value = v; \
		fBindTriggered = true; \
	} \
	break; \
}

#define BIND_MOUSE_AXIS(index, axis, overrideValue, extent) \
case index: \
	if (axis != 0 || overrideValue != 0.0) \
	{ \
		if (overrideValue != 0.0) \
			pCommandState->m_Info.m_value = overrideValue; \
		else \
			pCommandState->m_Info.m_value = static_cast<float>(axis) * (1.0f / extent) * IStandard->base.pIF->pDynamicParams->rMouseSpeed; \
		if (pCommandState->m_Info.m_value < -1.0) \
			pCommandState->m_Info.m_value = -1.0f; \
		else if (pCommandState->m_Info.m_value > 1.0) \
			pCommandState->m_Info.m_value = 1.0f; \
		fBindTriggered = true; \
	} \
	break;

INSTANCE_IMPLEMENT(TCommandManager, IObject) // FUNCTION: SHH 0x10108970 // FUNCTION: SHH 0x10108980 // FUNCTION: SHH 0x10108990 // FUNCTION: SHH 0x101089a0 // FUNCTION: SHH 0x101089b0 // FUNCTION: SHH360 0x822568b0 // FUNCTION: SHH360 0x822568c0 // FUNCTION: SHH360 0x822568d0 // FUNCTION: SHH360 0x822568d8 // FUNCTION: SHH360 0x822568e8








TCommandManager::TCommandManager() // FUNCTION: SHH 0x101089f0 // FUNCTION: SHH360 0x8225c458
	: m_lastRumbleState(false), m_ulFrame(0), m_rgFrames(0), m_rRepeatDelay(500.0f),
	  m_rRepeatRate(125.0f), m_lastGameSpeed(-1.0f)
{
	managerFlags |= MANAGERFLAG_SINGLETON;
	MemSet(m_InputStream, 0, sizeof(m_InputStream));
	for (int i = 0; i < static_cast<int>(sizeof(m_TicksElapsed) / sizeof(m_TicksElapsed[0])); i++)
		m_TicksElapsed[i] = 1.0f;
}

TCommandManager::~TCommandManager() // FUNCTION: SHH 0x10108b40 // Verify input-stream destruction before member teardown. // FUNCTION: SHH360 0x8225dcd0
{
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		delete m_InputStream[i];
		m_InputStream[i] = 0;
	}
}


void TCommandManager::Tick(float elapsed) // FUNCTION: SHH 0x10108c40 // FUNCTION: SHH360 0x8225eec8
{
	TickRumble();
	if (elapsed > 0.0f)
	{
		UpdateBufferedCommands(elapsed);
	}
}




void TCommandManager::Update(float elapsed) // FUNCTION: SHH 0x10108c80 // FUNCTION: SHH360 0x8225d798
{
	unsigned int frames = IEngine()->Input()->GetInput(&m_rgFrames);
#ifdef _XBOX
	ASSERT(frames != 0);
#else

	ASSERT(frames != 0);
#endif
	UpdateCommands(elapsed);
#ifndef _XBOX
	if (IStandard->base.pIF->pStaticParams->totallySweetHack_CamX) {
		TCommandState& rCamX = const_cast<TCommandState&>(GetCommandState(1, 0x13, false, 0));
		const TCommandState& rCamLeft = GetCommandState(1, 0x59, false, 0);
		const TCommandState& rCamRight = GetCommandState(1, 0x5a, false, 0);
		rCamX.m_Info.m_value = -rCamLeft.m_Info.m_value + rCamRight.m_Info.m_value;
		rCamX.m_Info.m_FirstOn = rCamLeft.m_Info.m_FirstOn | rCamRight.m_Info.m_FirstOn;
		rCamX.m_Info.m_on = rCamLeft.m_Info.m_on | rCamRight.m_Info.m_on;
		rCamX.m_Info.m_device = rCamLeft.m_Info.m_device != INPUT_DEVICE_COUNT ? rCamLeft.m_Info.m_device : rCamRight.m_Info.m_device;
	}
	if (IStandard->base.pIF->pStaticParams->totallySweetHack_CamY) {
		TCommandState& yState = const_cast<TCommandState&>(GetCommandState(1, 0x14, false, 0));
		const TCommandState& upState = GetCommandState(1, 0x5b, false, 0);
		const TCommandState& downState = GetCommandState(1, 0x5c, false, 0);
		yState.m_Info.m_value = upState.m_Info.m_value + (-downState.m_Info.m_value);
		yState.m_Info.m_FirstOn = upState.m_Info.m_FirstOn | downState.m_Info.m_FirstOn;
		yState.m_Info.m_on = upState.m_Info.m_on | downState.m_Info.m_on;
		yState.m_Info.m_device = upState.m_Info.m_device != INPUT_DEVICE_COUNT ? upState.m_Info.m_device : downState.m_Info.m_device;
	}
	TCommandState& rCamX = const_cast<TCommandState&>(GetCommandState(1, 0x13, false, 0));
	TCommandState& rY = const_cast<TCommandState&>(GetCommandState(1, 0x14, false, 0));
	if (rCamX.m_Info.m_value != 0.0f || rY.m_Info.m_value != 0.0f) {
		float fScale = MathMax(fabsf(rCamX.m_Info.m_value), fabsf(rY.m_Info.m_value)) / MSqrt(rCamX.m_Info.m_value * rCamX.m_Info.m_value + rY.m_Info.m_value * rY.m_Info.m_value);
		rCamX.m_Info.m_value *= fScale; rY.m_Info.m_value *= fScale;
	}
#endif
}
void TCommandManager::UpdateCommands(float elapsed) // FUNCTION: SHH 0x10109060 // STUB: SHH360 0x8225c6a0
{
	for (unsigned int ulStream = 0; ulStream < INPUT_STREAM_COUNT; ++ulStream)
	{
		bool bInput = false;
		bool bActive = false;

		if (!m_InputStream[ulStream])
			continue;

		TInputStream* pStream = m_InputStream[ulStream];
		TCommandBinding* pCurBind = pStream->m_CommandBinds.Begin();
		TCommandBinding* pLast = pStream->m_CommandBinds.End();
		for (; pCurBind != pLast; ++pCurBind)
		{
			bool bHit = false;
			TCommandBinding& rBind = *pCurBind;
			TCommandState* pState = &rBind.m_BoundCommandState;
#ifdef _XBOX
			if (rBind.input.device != INPUT_DEVICE_INVALID && rBind.input.bDevID != 0xFF)
#else
			if (rBind.input.device < INPUT_DEVICE_COUNT && rBind.input.bDevID != 0xFF)
#endif
			{
				bHit = GenericTrigger(pStream, rBind, pState, elapsed);
				if (bHit)
				{
					bInput = true;
					if (rBind.input.object != INPUT_OBJECT_AXIS)
						bActive = true;
				}
			}
			rBind.input.bDevID = pStream->m_bDevID;
		}

		if (bInput)
			pStream->m_rLastUnbufferedTriggerTime = TGO::GetTotalElapsedGameTimeWithPause();
		if (bActive)
		{
			IStandard->base.pIF->pStaticParams->demoTimeTotal = 0.0f;
			pStream->m_fUnbufferedTriggerThisFrame = true;
		}
		else
		{
			pStream->m_fUnbufferedTriggerThisFrame = false;
		}

		for (unsigned int ulCmd = 0; ulCmd < COMMAND_COUNT; ++ulCmd)
		{
			TCommandStateContainer* pCmdCont = &pStream->m_CommandBindsIndex[ulCmd];
			TCommandState* pCmdState = &pCmdCont->m_CommandState;
			for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; ++i)
			{
				unsigned char bindIndex = pCmdCont->m_CommandStateIndex[i];
				if (bindIndex == 0xFF)
					break;
				TCommandBinding* pBind = &pStream->m_CommandBinds.At(bindIndex);
				TCommandState* pCurState = &pBind->m_BoundCommandState;
				*pCmdState = *pCurState;
#ifdef _XBOX
				if (pCurState->m_Info.m_device != 0xFF)
#else
				if (pCurState->m_Info.m_device < INPUT_DEVICE_COUNT)
#endif
					break;
			}
			if (pStream->m_buttonIgnore[ulCmd] && !pCmdState->m_Info.m_on)
			{
				pStream->m_buttonIgnore[ulCmd] = false;
				FlushCommand(static_cast<unsigned char>(ulStream), static_cast<unsigned char>(ulCmd), true);
			}
		}
	}
}
void TCommandManager::UpdateBufferedCommands(float elapsed) // FUNCTION: SHH 0x101092c0 // FUNCTION: SHH360 0x8225c938
{
	unsigned int ulFrameLast = m_ulFrame;
	m_ulFrame++;
	if (m_ulFrame >= MAX_BUFFERED_EVENTS)
		m_ulFrame = 0;
	m_TicksElapsed[ulFrameLast] = elapsed;
	for (unsigned int ulStream = 0; ulStream < INPUT_STREAM_COUNT; ++ulStream)
	{
		if (!m_InputStream[ulStream])
			continue;
		TInputStream* pStream = m_InputStream[ulStream];
		ICharacter* pPlayer = rtti_cast<ICharacter>(pStream->m_pConsumer);
		if (pPlayer && pPlayer->m_health.isDead)
			continue;
		bool fValidNonAxis = false;
		TCommandBinding* index = pStream->m_CommandBinds.Begin();
		TCommandBinding* end = pStream->m_CommandBinds.End();
		for (unsigned int i = 0; index != end; ++index, ++i)
		{
			bool fTriggered = false;
			TCommandBinding& CommandBinding = *index;
			TCommandState& CommandState = CommandBinding.m_BoundCommandStateBuffered;
#ifdef _XBOX
			if (CommandBinding.input.device != INPUT_DEVICE_INVALID && CommandBinding.input.bDevID != 0xFF) // The byte promotes to int, so it never equals -1.
#else
			if (CommandBinding.input.device < INPUT_DEVICE_COUNT && CommandBinding.input.bDevID != 0xFF)
#endif
			{
				fTriggered = GenericTrigger(pStream, CommandBinding, &CommandState, elapsed);
				if (fTriggered && CommandBinding.input.object != INPUT_OBJECT_AXIS)
					fValidNonAxis = true;
			}
		}
		if (fValidNonAxis)
		{
			IStandard->base.pIF->pStaticParams->demoTimeTotal = 0.0f;
			pStream->m_rLastBufferedTriggerTime = TGO::TimeGetTotalElapsed();
			pStream->m_fBufferedTriggerThisFrame = true;
		}
		else
		{
			pStream->m_fBufferedTriggerThisFrame = false;
		}
		TCommandState* pCamXState = 0;
		TCommandState* pYState = 0;
		for (unsigned int ulCommand = 0; ulCommand < COMMAND_COUNT; ++ulCommand)
		{
			TCommandStateContainer& CommandMap = pStream->m_CommandBindsIndex[ulCommand];
			TCommandFrame& CommandFrame = CommandMap.m_CommandFrame[m_ulFrame];
			TCommandState& CommandStateBuffered = CommandFrame.m_CommandState;
#ifndef _XBOX
			if (ulStream == 1 && ulCommand == 0x13 && !pCamXState)
			{
				pCamXState = &CommandStateBuffered;
				if (IStandard->base.pIF->pStaticParams->totallySweetHack_CamX) { CommandStateBuffered.Clear(); continue; }
			}
			if (ulStream == 1 && ulCommand == 0x14 && !pYState)
			{
				pYState = &CommandStateBuffered;
				if (IStandard->base.pIF->pStaticParams->totallySweetHack_CamY) { CommandStateBuffered.Clear(); continue; }
			}
#endif
			for (int j = 0; j < TCommandStateContainer::MAX_BINDINGS; ++j)
			{
				unsigned char CommandBindIndex = CommandMap.m_CommandStateIndex[j];
				if (CommandBindIndex == 0xFF) break;
				TCommandBinding& CommandBinding = pStream->m_CommandBinds.At(CommandBindIndex);
				TCommandState& BindCommandState = CommandBinding.m_BoundCommandStateBuffered;
				CommandStateBuffered = BindCommandState;
#ifdef _XBOX
				if (BindCommandState.m_Info.m_device != 0xFF) break;
#else
				if (BindCommandState.m_Info.m_device < INPUT_DEVICE_COUNT) break;
#endif
			}
#ifndef _XBOX
			if (ulStream == 1)
			{
				if (IStandard->base.pIF->pStaticParams->totallySweetHack_CamX)
				{
					if (ulCommand == 0x59 && pCamXState) {
						if (CommandStateBuffered.m_Info.m_device != INPUT_DEVICE_COUNT) {
							pCamXState->m_Info.m_device = CommandStateBuffered.m_Info.m_device;
							pCamXState->m_Info.m_FirstOn |= CommandStateBuffered.m_Info.m_FirstOn;
							pCamXState->m_Info.m_on |= CommandStateBuffered.m_Info.m_on;
							pCamXState->m_Info.m_value += -CommandStateBuffered.m_Info.m_value;
						}
					} else if (ulCommand == 0x5a && pCamXState) {
						if (CommandStateBuffered.m_Info.m_device != INPUT_DEVICE_COUNT) {
							pCamXState->m_Info.m_device = CommandStateBuffered.m_Info.m_device;
							pCamXState->m_Info.m_FirstOn |= CommandStateBuffered.m_Info.m_FirstOn;
							pCamXState->m_Info.m_on |= CommandStateBuffered.m_Info.m_on;
							pCamXState->m_Info.m_value += CommandStateBuffered.m_Info.m_value;
						}
					}
				}
				if (IStandard->base.pIF->pStaticParams->totallySweetHack_CamY)
				{
					if (ulCommand == 0x5b && pYState) {
						if (CommandStateBuffered.m_Info.m_device != INPUT_DEVICE_COUNT) {
							pYState->m_Info.m_device = CommandStateBuffered.m_Info.m_device;
							pYState->m_Info.m_FirstOn |= CommandStateBuffered.m_Info.m_FirstOn;
							pYState->m_Info.m_on |= CommandStateBuffered.m_Info.m_on;
							pYState->m_Info.m_value += CommandStateBuffered.m_Info.m_value;
						}
					} else if (ulCommand == 0x5c && pYState) {
						if (CommandStateBuffered.m_Info.m_device != INPUT_DEVICE_COUNT) {
							pYState->m_Info.m_device = CommandStateBuffered.m_Info.m_device;
							pYState->m_Info.m_FirstOn |= CommandStateBuffered.m_Info.m_FirstOn;
							pYState->m_Info.m_on |= CommandStateBuffered.m_Info.m_on;
							pYState->m_Info.m_value += -CommandStateBuffered.m_Info.m_value;
						}
					}
				}
			}
#endif
			if (pStream->m_buttonIgnore[ulCommand] && !CommandStateBuffered.m_Info.m_on)
				pStream->m_buttonIgnore[ulCommand] = false;
		}
		if (ulStream == 1 && pCamXState && pYState)
		{
			if (pCamXState->m_Info.m_value != 0.0f || pYState->m_Info.m_value != 0.0f)
			{
				float fScale = MathMax(fabsf(pCamXState->m_Info.m_value), fabsf(pYState->m_Info.m_value)) / MSqrt(pCamXState->m_Info.m_value * pCamXState->m_Info.m_value + pYState->m_Info.m_value * pYState->m_Info.m_value);
				pCamXState->m_Info.m_value *= fScale; pYState->m_Info.m_value *= fScale;
			}
		}
		UpdateStickAngle(pStream);
	}
}





void TCommandManager::UpdateStickAngle(TInputStream* pStream) // FUNCTION: SHH 0x10109aa0 // FUNCTION: SHH360 0x82259250
{
	if (!pStream->m_pConsumer)
		return;

	TCommandStateContainer* pUpCont = &pStream->m_CommandBindsIndex[0];
	TCommandState* pUp = &pUpCont->m_CommandFrame[m_ulFrame].m_CommandState;
	TCommandStateContainer* pDownCont = &pStream->m_CommandBindsIndex[1];
	TCommandState* pDown = &pDownCont->m_CommandFrame[m_ulFrame].m_CommandState;
	TCommandStateContainer* pRightCont = &pStream->m_CommandBindsIndex[3];
	TCommandState* pRight = &pRightCont->m_CommandFrame[m_ulFrame].m_CommandState;
	TCommandStateContainer* pLeftCont = &pStream->m_CommandBindsIndex[2];
	TCommandState* pLeft = &pLeftCont->m_CommandFrame[m_ulFrame].m_CommandState;

	float fX = 0.0f;
	float fY = 0.0f;

	if (pUp->m_Info.m_on)
		fY = pUp->m_Info.m_value;
	else if (pDown->m_Info.m_on)
	{
		if (pLeft->m_Info.m_value > 0.0f)
			fY = -pDown->m_Info.m_value;
		else
			fY = pDown->m_Info.m_value;
	}

	if (pRight->m_Info.m_on)
		fX = pRight->m_Info.m_value;
	else if (pLeft->m_Info.m_on)
	{
		if (pLeft->m_Info.m_value > 0.0f)
			fX = -pLeft->m_Info.m_value;
		else
			fX = pLeft->m_Info.m_value;
	}

	float fAngle = 0.0f;
	float fSpeed = 0.0f;

	if (MAbs(fX) > 0.0f || MAbs(fY) > 0.0f)
	{
		fSpeed = MSqrt(fX * fX + fY * fY);
#ifdef _XBOX
		TVector InputVector(fX, 0.0f, fY);
		TVector Facing = *TGO::GetCamera()->Mtx_GetWorld().Get_Matrix3() * InputVector;
		fAngle = MATan(Facing.x, Facing.z) * 57.295780181884766f;
#else
		TVector vInput(fX, 0.0f, fY);
		const TMatrix4& rCamMtx = TGO::GetCamera()->Mtx_GetWorld();
		TVector vWorld;
		Matrix3Transform(&vWorld, rCamMtx.Get_Matrix3(), &vInput);
		fAngle = MATan(vWorld.x, vWorld.z) * 57.295780181884766f;
#endif
	}

	TInputStream::TStickState* pStick = &pStream->m_StickStateArray[m_ulFrame];
	pStick->m_StickAngle = fAngle;
	pStick->m_StickSpeed = fSpeed;
}




bool TCommandManager::IsInputStreamLocked(TInputStreamId stream) // FUNCTION: SHH 0x10109e70 // FUNCTION: SHH360 0x8225ab60
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(m_InputStream[stream]->m_pConsumer);



	if (pCharacter && pCharacter->pScriptData->lCommandLockCount > 0)
		return true;


	return false;
}
















void TCommandManager::ClearLockedInputStream() // FUNCTION: SHH 0x10109fe0
{
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (!m_InputStream[i])
			continue;

		ICharacter* pCharacter = rtti_cast<ICharacter>(m_InputStream[i]->m_pConsumer);

		if (pCharacter && pCharacter->pScriptData)
			pCharacter->pScriptData->lCommandLockCount = 0;
	}
}
void TCommandManager::Reset() // FUNCTION: SHH 0x1010a060 // Verify the stream reset loop. // FUNCTION: SHH360 0x82256918
{
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (m_InputStream[i])
			m_InputStream[i]->m_pConsumer = 0;
	}
}
bool TCommandManager::GetActive(TInputStreamId stream) // FUNCTION: SHH 0x1010a0b0 // Verify the device guards and enabled query. // FUNCTION: SHH360 0x8225acc0
{
#ifdef _XBOX
	if (stream == INPUT_STREAM_INVALID || !m_InputStream[stream] || m_InputStream[stream]->m_device == INPUT_DEVICE_INVALID || m_InputStream[stream]->m_bDevID == 0xFF)
#else
	if (stream >= INPUT_STREAM_COUNT || !m_InputStream[stream] || m_InputStream[stream]->m_device >= INPUT_DEVICE_COUNT || m_InputStream[stream]->m_bDevID == 0xFF)
#endif
		return false;
	TInputDevice* pDevice = IEngine()->Input()->GetDevice(m_InputStream[stream]->m_device, m_InputStream[stream]->m_bDevID);
	return pDevice && pDevice->IsEnabled();
}
#ifdef _XBOX
void TCommandManager::LockInputStream(INPUT_STREAM stream, bool fLock, bool fFlushDevice) // FUNCTION: SHH360 0x8225abe8
#else
void TCommandManager::LockInputStream(unsigned char stream, bool fLock, bool fFlushDevice) // FUNCTION: SHH 0x10109ec0
#endif
{
	if (stream >= 0 && stream < INPUT_STREAM_COUNT && m_InputStream[stream] && m_InputStream[stream]->m_pConsumer)
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(m_InputStream[stream]->m_pConsumer);
		if (pCharacter)
		{
			if (fLock)
			{
				pCharacter->pScriptData->lCommandLockCount++;
			}
			else if (pCharacter->pScriptData->lCommandLockCount > 0)
			{
				pCharacter->pScriptData->lCommandLockCount--;
				// Optionally ignore buttons held through the lock until they are released.
				if (fFlushDevice)
#ifdef _XBOX
					IEngine()->Input()->BlockAllDevicesUntilRelease(INPUT_DEVICE_INVALID);
#else
					IEngine()->Input()->BlockAllDevicesUntilRelease(INPUT_DEVICE_COUNT);
#endif
			}
		}
	}
}














































































#ifdef _XBOX
void TCommandManager::ModifyBinding(INPUT_STREAM stream, COMMAND command, INPUT_DEVICE device, unsigned char bOldBinding, unsigned char bNewBinding) // FUNCTION: SHH360 0x8225ad78
{
	ASSERT(( stream > INPUT_STREAM_INVALID ) && ( stream < INPUT_STREAM_COUNT ));

	if (stream == INPUT_STREAM_INVALID)
		return;

	TInputStream* pStream = m_InputStream[stream];
	if (!pStream || pStream->m_device == INPUT_DEVICE_INVALID)
		return;

	if (bNewBinding == bOldBinding)
		return;

	unsigned char* pBindIndex = pStream->m_CommandBindsIndex[command].m_CommandStateIndex;
	for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; ++i)
	{
		if (pBindIndex[i] == 0xFF)
			continue;

		TCommandBinding& bind = pStream->m_CommandBinds.At(pBindIndex[i]);
		if (bind.input.binding == bOldBinding && bind.input.device == device)
		{
			bind.input.binding = bNewBinding;
			break;
		}
	}
}
#endif












#ifdef _XBOX
void TCommandManager::SetConfigBinding(int deviceUID, int configID, COMMAND cmd, INPUT_DEVICE device, INPUT_OBJECT inputObj, unsigned char binding, float minRange, float maxRange, float scalar) // FUNCTION: SHH360 0x8225f3c0
{
	ASSERTMSG(deviceUID >= 0 && deviceUID < MaxDeviceUIDs, TErrorString("%d device id's are not supported, only %d", deviceUID, MaxDeviceUIDs)); ASSERTMSG(configID >= 0 && configID < MaxConfigs, TErrorString("%d configurations are not supported, only %d", configID, MaxConfigs));

	m_bindConfigs[deviceUID][configID].Add(TCommandConfigRecord(cmd, device, inputObj, binding, minRange, maxRange, scalar));
}
#endif








// The PC command assertions use the past-the-end values for the stream, device and command indices.
#define INPUT_STREAM_INVALID INPUT_STREAM_COUNT
#define INPUT_DEVICE_INVALID INPUT_DEVICE_COUNT

void TCommandManager::SetBinding(unsigned char stream, unsigned char command, unsigned char device, unsigned char bDevID, unsigned char object, unsigned char bBinding, float rMinRange, float rMaxRange, float rScaler) // FUNCTION: SHH 0x1010a190
{
	ASSERT(stream < INPUT_STREAM_INVALID);

	if (stream == INPUT_STREAM_INVALID)
		return;


	if (!m_InputStream[stream])
	{
		Mem_PushCategory("Input", MEMORYGROUP_PROGRAMMING);
		m_InputStream[stream] = new TInputStream();
		Mem_PopCategory("Input");
		ASSERT(m_InputStream[stream]);
	}
	TInputStream* pStream = m_InputStream[stream];
	if (pStream->m_device >= INPUT_DEVICE_COUNT)
	{
#ifdef _XBOX
		pStream->m_device = static_cast<INPUT_DEVICE>(device);
#else
		pStream->m_device = device;
#endif
		pStream->m_bDevID = bDevID;
	}
	TCommandBinding CommandBind;
	CommandBind.input.device = device;
	CommandBind.input.object = object;
	CommandBind.input.bDevID = bDevID;
	CommandBind.input.binding = bBinding;
	CommandBind.minrange = rMinRange;
	CommandBind.maxrange = rMaxRange;
	CommandBind.scaler = rScaler;
#ifndef _XBOX
	// COMMAND_INVENTORY and COMMAND_STALK on the first stream.
	if ((command == 11 || command == 7) && stream == INPUT_STREAM_0)
		CommandBind.unk10 = 1;
#endif
	pStream->m_CommandBinds.Add(CommandBind);
	bool bSlotFound = false;
	unsigned char* pBindIndex = pStream->m_CommandBindsIndex[command].m_CommandStateIndex;
	for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; i++)
	{
		if (pBindIndex[i] == 0xFF)
		{
			bSlotFound = true;
			pBindIndex[i] = pStream->m_CommandBinds.Length() - 1;
			break;
		}
	}
	if (!bSlotFound)
		Warning(WARNING_Scripting, TString("Too many command bindings for command %s, max bindings is %i", CommandToString(command), TCommandStateContainer::MAX_BINDINGS));
}








void TCommandManager::AddBinding(unsigned char stream, unsigned char command, unsigned char device, unsigned char bDevID, unsigned char object, unsigned char bBinding, float rMinRange, float rMaxRange, float rScaler) // FUNCTION: SHH 0x1010a4c0
{
	ASSERT(stream < INPUT_STREAM_INVALID);

	if (stream == INPUT_STREAM_INVALID)
		return;

	if (!m_InputStream[stream])
	{
		m_InputStream[stream] = new TInputStream();
		ASSERT(m_InputStream[stream]);
	}
	TInputStream* pStream = m_InputStream[stream];
	if (pStream->m_device >= INPUT_DEVICE_COUNT)
	{
#ifdef _XBOX
		pStream->m_device = static_cast<INPUT_DEVICE>(device);
#else
		pStream->m_device = device;
#endif
		pStream->m_bDevID = bDevID;
	}
	TCommandBinding CommandBind;
	CommandBind.input.device = device;
	CommandBind.input.object = object;
	CommandBind.input.bDevID = bDevID;
	CommandBind.input.binding = bBinding;
	CommandBind.minrange = rMinRange;
	CommandBind.maxrange = rMaxRange;
	CommandBind.scaler = rScaler;
	pStream->m_CommandBinds.Add(CommandBind);
	bool bSlotFound = false;
	unsigned char* pBindIndex = pStream->m_CommandBindsIndex[command].m_CommandStateIndex;
	for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; i++)
	{
		if (pBindIndex[i] == 0xFF)
		{
			bSlotFound = true;
			pBindIndex[i] = pStream->m_CommandBinds.Length() - 1;
			break;
		}
	}
	if (!bSlotFound)
		Warning(WARNING_Scripting, TString("Too many command bindings for command %s, max bindings is %i", CommandToString(command), TCommandStateContainer::MAX_BINDINGS));
}


void TCommandManager::ModifyBinding(unsigned char stream, unsigned char command, unsigned char oldDevice, unsigned char newDevice, unsigned char oldDevID, unsigned char newDevID, unsigned char oldObject, unsigned char newObject, unsigned char bOldBinding, unsigned char bNewBinding) // FUNCTION: SHH 0x1010a7b0
{
	ASSERT(stream < INPUT_STREAM_INVALID);
	if (stream >= INPUT_STREAM_INVALID)
		return;

	if (!m_InputStream[stream])
		return;

	TInputStream* pStream = m_InputStream[stream];
	if (pStream->m_device >= INPUT_DEVICE_COUNT)
		return;

	if (bNewBinding == bOldBinding)
		return;

	unsigned char* pBindIndex = pStream->m_CommandBindsIndex[command].m_CommandStateIndex;
	bool bSlotFound = false;
	for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; i++)
	{
		if (pBindIndex[i] != 0xFF)
		{
			bSlotFound = true;
			int bindIndex = pBindIndex[i];
			TCommandBinding& rBinding = pStream->m_CommandBinds.At(bindIndex);
			if (rBinding.input.binding == bOldBinding && rBinding.input.device == oldDevice && rBinding.input.bDevID == oldDevID && rBinding.input.object == oldObject)
			{
				rBinding.input.binding = bNewBinding;
				rBinding.input.device = newDevice;
				rBinding.input.bDevID = newDevID;
				rBinding.input.object = newObject;
				return;
			}
		}
	}
}

















#ifndef _XBOX
void TCommandManager::SetConfigBinding(int deviceUID, int configID, unsigned char cmd, unsigned char device, unsigned char inputObj, unsigned char binding, float minRange, float maxRange, float scalar) // FUNCTION: SHH 0x1010a930
{

	ASSERTMSG(deviceUID >= 0 && deviceUID < MaxDeviceUIDs, TErrorString("%d device id's are not supported, only %d", deviceUID, MaxDeviceUIDs)); ASSERTMSG(configID >= 0 && configID < MaxConfigs, TErrorString("%d configurations are not supported, only %d", configID, MaxConfigs));

	m_bindConfigs[deviceUID][configID].Add(TCommandConfigRecord(cmd, device, inputObj, binding, minRange, maxRange, scalar));

}
#endif
void TCommandManager::ActivateConfig(unsigned char inputStream, int deviceUID, int configID) // FUNCTION: SHH 0x1010aaa0
{	ASSERTMSG(deviceUID >= 0 && deviceUID < MaxDeviceUIDs, TErrorString("%d device id's are not supported, only %d", deviceUID, MaxDeviceUIDs)); ASSERTMSG(configID >= 0 && configID < MaxConfigs, TErrorString("%d configurations are not supported, only %d", configID, MaxConfigs));
	if (m_bindConfigs[deviceUID][configID].IsEmpty())
	{
		Warning(WARNING_Programming, TString("Could not set control configuration %d : %d because there are no bindings", deviceUID, configID));
		return;
	}

	TInputStream* pStream = m_InputStream[inputStream];
	if (!pStream)
		return;

	const TArray<TCommandConfigRecord>& rConfig = m_bindConfigs[deviceUID][configID];
	for (int i = 0; i < rConfig.Length(); ++i)
	{
		const TCommandConfigRecord& rRecord = rConfig.At(i);
		TCommandBinding cmdBinding;
		cmdBinding.input.device = rRecord.m_device;
		cmdBinding.input.object = rRecord.m_inputObj;
		cmdBinding.input.bDevID = pStream->m_bDevID;
		cmdBinding.input.binding = rRecord.m_binding;
		cmdBinding.minrange = rRecord.m_minRange;
		cmdBinding.maxrange = rRecord.m_maxRange;
		cmdBinding.scaler = rRecord.m_scalar;

		int nBindIdx = pStream->m_CommandBinds.Add(cmdBinding);
		TCommandStateContainer* pState = &pStream->m_CommandBindsIndex[rRecord.m_cmd];
		for (int j = 0; j < TCommandStateContainer::MAX_BINDINGS; ++j)
			pState->m_CommandStateIndex[j] = 0xFF;
		pState->m_CommandStateIndex[0] = static_cast<unsigned char>(nBindIdx);
	}
}




void TCommandManager::SetStreamDeviceID(unsigned char stream, unsigned char device, unsigned char bDevID) // FUNCTION: SHH 0x1010ade0
{
	ASSERT(stream < INPUT_STREAM_INVALID);
	ASSERT(device < INPUT_DEVICE_INVALID);
	if (!m_InputStream[stream])
		return;
	for (int i = 0; i < m_InputStream[stream]->m_CommandBinds.Length(); i++)
		if (m_InputStream[stream]->m_CommandBinds[i].input.device == device)
			m_InputStream[stream]->m_CommandBinds[i].input.bDevID = bDevID;
#ifdef _XBOX
	m_InputStream[stream]->m_device = static_cast<INPUT_DEVICE>(device);
#else
	m_InputStream[stream]->m_device = device;
#endif
	m_InputStream[stream]->m_bDevID = bDevID;
}
#undef INPUT_STREAM_INVALID
#undef INPUT_DEVICE_INVALID
bool TCommandManager::IsAnyMouseButtonDown() // FUNCTION: SHH 0x1010af30
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_MOUSE);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;
	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_MOUSE, bDevID);
		if (!pDevice)
			continue;
		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_MOUSE][bDevID];
		if (data.MOUSE.ulButtons)
			return true;
	} while (bDevID++ < numDevices);
	return false;
}
unsigned char TCommandManager::GetMouseButtonDown(unsigned char& bDevID) // FUNCTION: SHH 0x1010b010
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_MOUSE);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;

	bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_MOUSE, bDevID);
		if (!pDevice)
			continue;

		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_MOUSE][bDevID];
		for (unsigned char button = 0; button < 4; button++)
		{
			if ((1 << button) & data.MOUSE.ulButtons)
				return button;
		}
	} while (bDevID++ < numDevices);

	return 0xFF;
}

bool TCommandManager::IsAnyControllerButtonDown() // FUNCTION: SHH 0x1010b140
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_CONTROLLER);
	if (!numDevices)
		return false;

	if (!m_rgFrames)
		return false;

	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, bDevID);
		if (!pDevice)
			continue;

		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_CONTROLLER][bDevID];
		for (unsigned char button = 0; button < CONTROLLER_BUTTONS; button++)
		{
			if (data.CONTROLLER.m_rgrButtons[button])
				return true;
		}
	} while (bDevID++ < numDevices);

	return false;
}
static inline bool IsControllerButtonPressed(const TInputData& data, int button) { float value = data.GetControllerButtonValue(button); return MAbs(value) > 0.0001f; }
unsigned char TCommandManager::GetControllerButtonDown(unsigned char& bDevID) // FUNCTION: SHH 0x1010b250
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_CONTROLLER);
	if (!numDevices)
		return false;

	if (!m_rgFrames)
		return false;

	bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, bDevID);
		if (!pDevice)
			continue;

		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_CONTROLLER][bDevID];
		for (unsigned char button = 0; button < CONTROLLER_BUTTONS; button++)
		{
			if (IsControllerButtonPressed(data, button))
				return button;
		}
	} while (bDevID++ < numDevices);

	return 0xFF;
}

#ifndef _XBOX
bool TCommandManager::IsAnyControllerAxisMoving() // FUNCTION: SHH 0x1010b3d0
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_CONTROLLER);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;
	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, bDevID);
		if (!pDevice)
			continue;
		TInputFrame* pLastFrame = &IEngine()->Input()->m_previousFrame;
		if (pLastFrame->m_rgdEvents[INPUT_DEVICE_CONTROLLER].Length() - 1 < bDevID)
			return false;
		const TInputData& prevData = pLastFrame->m_rgdEvents[INPUT_DEVICE_CONTROLLER][bDevID];
		const TInputData& curData = m_rgFrames->m_rgdEvents[INPUT_DEVICE_CONTROLLER][bDevID];
		if (MAbs(prevData.CONTROLLER.m_rJoyLX - curData.CONTROLLER.m_rJoyLX) > 10)
			return true;
		else if (MAbs(prevData.CONTROLLER.m_rJoyLY - curData.CONTROLLER.m_rJoyLY) > 10)
			return true;
		else if (MAbs(prevData.CONTROLLER.m_rJoyLZ - curData.CONTROLLER.m_rJoyLZ) > 10)
			return true;
		else if (MAbs(prevData.CONTROLLER.m_rJoyRX - curData.CONTROLLER.m_rJoyRX) > 10)
			return true;
		else if (MAbs(prevData.CONTROLLER.m_rJoyRY - curData.CONTROLLER.m_rJoyRY) > 10)
			return true;
		else if (MAbs(prevData.CONTROLLER.m_rJoyRZ - curData.CONTROLLER.m_rJoyRZ) > 10)
			return true;
	} while (bDevID++ < numDevices);
	return false;
}
unsigned char TCommandManager::GetControllerAxisMoving(unsigned char& bDevID) // FUNCTION: SHH 0x1010b6f0
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_CONTROLLER);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;
	bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, bDevID);
		if (!pDevice)
			continue;
		TInputFrame* pLastFrame = &IEngine()->Input()->m_previousFrame;
		if (pLastFrame->m_rgdEvents[INPUT_DEVICE_CONTROLLER].Length() - 1 < bDevID)
			return false;
		const TInputData& prevData = pLastFrame->m_rgdEvents[INPUT_DEVICE_CONTROLLER][bDevID];
		const TInputData& curData = m_rgFrames->m_rgdEvents[INPUT_DEVICE_CONTROLLER][bDevID];
		if (MAbs(prevData.CONTROLLER.m_rJoyLX - curData.CONTROLLER.m_rJoyLX) > 10)
			return 0;
		else if (MAbs(prevData.CONTROLLER.m_rJoyLY - curData.CONTROLLER.m_rJoyLY) > 10)
			return 1;
		else if (MAbs(prevData.CONTROLLER.m_rJoyLZ - curData.CONTROLLER.m_rJoyLZ) > 10)
			return 2;
		else if (MAbs(prevData.CONTROLLER.m_rJoyRX - curData.CONTROLLER.m_rJoyRX) > 10)
			return 3;
		else if (MAbs(prevData.CONTROLLER.m_rJoyRY - curData.CONTROLLER.m_rJoyRY) > 10)
			return 4;
		else if (MAbs(prevData.CONTROLLER.m_rJoyRZ - curData.CONTROLLER.m_rJoyRZ) > 10)
			return 5;
	} while (bDevID++ < numDevices);
	return CONTROLLER_AXES;
}
#else


bool TCommandManager::PlayRumble(INPUT_STREAM stream, TRumble* pRumble) // FUNCTION: SHH360 0x8225de40
{
	// The prototype accepts INPUT_STREAM_COUNT itself.
	if (!IStandard->base.pIF->pDynamicParams->rumble || IStandard->base.pIF->pDynamicParams->rumbleScale == 0.0f || stream < 0 || stream > INPUT_STREAM_COUNT)
		return false;

	ASSERT(pRumble);
	INPUT_DEVICE device = m_InputStream[stream]->m_device;
	unsigned char bDevID = m_InputStream[stream]->m_bDevID;
	pRumble->m_stream = stream;
	pRumble->m_device = device;
	pRumble->m_bDevID = bDevID;
	pRumble->Init();
	m_dEffects.Add(pRumble);
	return true;
}

#endif
bool TCommandManager::StopRumble(TInputStreamId stream, const char* pName) // FUNCTION: SHH 0x1010cb80 // FUNCTION: SHH360 0x8225d820
{
	for (int i = m_dEffects.Length() - 1; i >= 0; --i)
	{
		if (!StrICmp(*m_dEffects[i]->m_name, pName))
		{
			delete m_dEffects[i];
			m_dEffects.Remove(i);
		}
	}

	return true;
}

void TCommandManager::StopAllRumble() // FUNCTION: SHH 0x1010cc60 // FUNCTION: SHH360 0x8225d970
{
	ClearAndDelete(m_dEffects);
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (m_InputStream[i])
		{
			IEngine()->pInput->SetMotorSpeed(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID, 0.0f, 0.0f);


		}
	}
}

#ifdef _XBOX





void TCommandManager::BindToStream(ICharacter* pPlayer, INPUT_STREAM stream) // FUNCTION: SHH360 0x8225cbd8
{
	if (stream == INPUT_STREAM_INVALID)
	{
		if (pPlayer->inputId != INPUT_STREAM_INVALID && m_InputStream[pPlayer->inputId])
			m_InputStream[pPlayer->inputId]->m_pConsumer = 0;
		pPlayer->inputId = INPUT_STREAM_INVALID;
		return;
	}

	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (m_InputStream[i] && m_InputStream[i]->m_pConsumer == pPlayer)
		{
			m_InputStream[i]->m_pConsumer = 0;
			break;
		}
	}

	if (!m_InputStream[stream])
	{
		m_InputStream[stream] = new TInputStream();

		ASSERT(m_InputStream[stream]);
	}

	m_InputStream[stream]->m_pConsumer = pPlayer;
	pPlayer->inputId = stream;
}
#else
bool TCommandManager::IsMouseMovingLeft() // FUNCTION: SHH 0x1010ba40
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_MOUSE);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;
	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_MOUSE, bDevID);
		if (!pDevice)
			continue;
		TInputFrame* pLastFrame = &IEngine()->Input()->m_previousFrame;
		if (pLastFrame->m_rgdEvents[INPUT_DEVICE_MOUSE].Length() - 1 < bDevID)
			return false;
		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_MOUSE][bDevID];
		if (data.MOUSE.lAxisX < 0)
			return true;
	} while (bDevID++ < numDevices);
	return false;
}
bool TCommandManager::IsMouseMovingRight() // FUNCTION: SHH 0x1010bb70
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_MOUSE);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;
	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_MOUSE, bDevID);
		if (!pDevice)
			continue;
		TInputFrame* pLastFrame = &IEngine()->Input()->m_previousFrame;
		if (pLastFrame->m_rgdEvents[INPUT_DEVICE_MOUSE].Length() - 1 < bDevID)
			return false;
		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_MOUSE][bDevID];
		if (data.MOUSE.lAxisX > 0)
			return true;
	} while (bDevID++ < numDevices);
	return false;
}
#endif
bool TCommandManager::IsKeyBoardKeyDown(unsigned char key) // FUNCTION: SHH 0x1010bca0
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_KEYBOARD);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;
	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_KEYBOARD, bDevID);
		if (!pDevice)
			continue;
		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_KEYBOARD][bDevID];
		if (data.IsKeyDown(key))
			return true;
	} while (bDevID++ < numDevices);
	return false;
}
bool TCommandManager::IsAnyKeyboardKeyDown() // FUNCTION: SHH 0x1010bdc0
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_KEYBOARD);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;
	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_KEYBOARD, bDevID);
		if (!pDevice)
			continue;
		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_KEYBOARD][bDevID];
		for (unsigned char i = 0; i < 32; i++)
		{
			if (data.KEYBOARD.m_rgcKeys[i])
				return true;
		}
	} while (bDevID++ < numDevices);
	return false;
}
unsigned char TCommandManager::GetKeyboardKeyDown(unsigned char& bDevID) // FUNCTION: SHH 0x1010bec0
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_KEYBOARD);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;
	bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_KEYBOARD, bDevID);
		if (!pDevice)
			continue;
		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_KEYBOARD][bDevID];
		// An unsigned char key is always below MAX_NUM_KEYS, so this loop only ends through the return.
		for (unsigned char key = 0; key < MAX_NUM_KEYS; key++)
		{
			if (data.IsKeyDown(key))
				return key;
		}
	} while (bDevID++ < numDevices);
	return 0xFF;
}
void TCommandManager::FlushCommand(unsigned char stream, unsigned char command, bool fBlock) // FUNCTION: SHH 0x1010d1d0
{
	if (stream >= INPUT_STREAM_COUNT)
		return;
	TInputStream* pInputStream = m_InputStream[stream];
	if (!pInputStream)
		return;
	TCommandStateContainer* pState = &pInputStream->m_CommandBindsIndex[command];
	TCommandFrame* pFrame = pState->m_CommandFrame;
	pState->m_CommandState.Clear();
	for (int i = 0; i < MAX_INPUT_FRAMES; ++i, ++pFrame)
		pFrame->m_CommandState.Clear();
}
void TCommandManager::LockCommand(TInputStreamId stream, TCommandId command, bool fLock) // FUNCTION: SHH 0x1010d260 // Verify bounds and the stream's command lock flag. // FUNCTION: SHH360 0x82256a30
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT)
		return;
	if (!m_InputStream[stream])
		return;
	m_InputStream[stream]->m_CommandLocks[command] = fLock;
}
int SortEffectsByForce(TRumble* const* pOne, TRumble* const* pTwo) // FUNCTION: SHH 0x1010d2b0 // FUNCTION: SHH360 0x82256a60
{
	if ((*pOne)->GetForce() > (*pTwo)->GetForce())
		return -1;
	if ((*pOne)->GetForce() < (*pTwo)->GetForce())
		return 1;
	return 0;
}
#ifdef _XBOX
void TCommandManager::SetRumbleDirect(INPUT_STREAM stream, float motor1, float motor2) // FUNCTION: SHH360 0x82256a98
#else
void TCommandManager::SetRumbleDirect(unsigned char stream, float motor1, float motor2) // FUNCTION: SHH 0x1010d320
#endif
{
	if (!IStandard->base.pIF->pDynamicParams->rumble || IStandard->base.pIF->pDynamicParams->rumbleScale <= 0.0)
		return;
	IEngine()->pInput->SetMotorSpeed(m_InputStream[stream]->m_device, m_InputStream[stream]->m_bDevID, motor1, motor2);
}









#ifndef _XBOX
bool TCommandManager::GenericTrigger(TInputStream* pStream, TCommandBinding& CommandBinding, TCommandState* pCommandState, float elapsed) // FUNCTION: SHH 0x1010c010
{
	ASSERT(pCommandState);
#else
void TCommandManager::TickRumble() // FUNCTION: SHH360 0x8225df10
{
	bool rumbleState = IStandard->base.pIF->pDynamicParams->rumble;
	if (m_lastRumbleState != rumbleState)
	{
		m_lastRumbleState = rumbleState;
		if (!rumbleState)
		{
			for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
			{
				if (m_InputStream[i])
					IEngine()->pInput->SetMotorSpeed(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID, 0.0f, 0.0f);
			}
			return;
		}
	}
	float currentGameSpeed = TGO::IsGameFrozen() ? 0.0f : 1.0f;
	if (currentGameSpeed == 0.0f && m_lastGameSpeed != 0.0f)
	{
		for (int n = 0; n < m_dEffects.Length(); ++n)
			m_dEffects[n]->m_bPaused = true;
	} else if (currentGameSpeed != 0.0f && m_lastGameSpeed == 0.0f)
	{
		for (int n = 0; n < m_dEffects.Length(); ++n)
			m_dEffects[n]->m_bPaused = false;
	}
	m_lastGameSpeed = currentGameSpeed;
	if (m_dEffects.Length() != 0)
	{
		for (int i = 0; i < m_dEffects.Length(); ++i)
		{
			if (!m_dEffects[i]->Tick())
			{
				delete m_dEffects[i];
				m_dEffects.Remove(i--);
				continue;
			}
			m_dEffects[i]->ApplyEnvelope();
			m_dEffects[i]->ComputeForce();
		}
	}
	TArray<TRumble*> dTemp;
	if (!TGO::GetPlayer())
	{
		for (int i = 0; i < INPUT_STREAM_COUNT; ++i) {
			if (!m_InputStream[i])
				continue;
			m_InputStream[i]->m_fRumbling = false;
			for (int x = 0; x < m_dEffects.Length(); ++x) {
				if (m_dEffects[x]->m_bPaused)
					continue;
				if (m_dEffects[x]->GetStream() == i) {
					m_InputStream[i]->m_fRumbling = true;
					dTemp.Add(m_dEffects[x]);
				}
			}
			if (dTemp.Length() != 0) {
				dTemp.Sort(SortEffectsByForce);
				dTemp[0]->Play();
			} else {
				IEngine()->Input()->SetMotorSpeed(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID, 0.0f, 0.0f);
			}
		}
	} else {
		static int tempHack = 0;
		for (int curStream = 0; curStream < INPUT_STREAM_COUNT; ++curStream) {
			int useRumble = 0;
			if (!m_InputStream[curStream])
				continue;
			if (m_dEffects.Length() != 0) {
				m_dEffects.Sort(SortEffectsByForce);
				while (useRumble < m_dEffects.Length()) {
					if (m_dEffects[useRumble]->m_bPaused || m_dEffects[useRumble]->m_bDevID != m_InputStream[curStream]->m_bDevID || m_dEffects[useRumble]->m_device != m_InputStream[curStream]->m_device)
						useRumble++;
					else
						break;
				}
			}
			if (useRumble < m_dEffects.Length()) {
				m_dEffects[useRumble]->Play();
				ASSERTMSG(m_dEffects[useRumble]->GetStream() >= 0 && m_dEffects[useRumble]->GetStream() < INPUT_STREAM_COUNT, TErrorString("Bad stream!"));
				m_InputStream[m_dEffects[useRumble]->GetStream()]->m_fRumbling = true;
			} else {
				if (!m_InputStream[curStream] || !m_InputStream[curStream]->m_fRumbling)
					continue;
				if (IEngine()->Input()->SetMotorSpeed(m_InputStream[curStream]->m_device, m_InputStream[curStream]->m_bDevID, 0.0f, 0.0f))
					m_InputStream[curStream]->m_fRumbling = false;
			}
		}
		if (TGO::GetPlayer()) {
			TInputStreamId playerInputStream = static_cast<TInputStreamId>(static_cast<ICharacter*>(TGO::GetPlayer())->inputId);
			if (playerInputStream >= 0 && playerInputStream < INPUT_STREAM_COUNT && m_InputStream[playerInputStream]) {
				tempHack++;
				if (tempHack > 30) {
					tempHack = 0;
					if (!m_InputStream[playerInputStream]->m_fRumbling)
						IEngine()->Input()->SetMotorSpeed(m_InputStream[playerInputStream]->m_device, m_InputStream[playerInputStream]->m_bDevID, 0.0f, 0.0f);
				}
			}
		}
	}
}

bool TCommandManager::GenericTrigger(TInputStream* pStream, TCommandBinding& CommandBinding, TCommandState* pCommandState, float elapsed) // STUB: SHH360 0x8225af40 // The Xbox mouse axes and MapChar expansion differ.
{
	ASSERT(pCommandState);
#endif
	if (!m_rgFrames) return false;
	pCommandState->m_Info.m_value = 0.0f;
	unsigned char bCount = IEngine()->Input()->GetPortCount(static_cast<INPUT_DEVICE>(CommandBinding.input.device));
	if (!bCount) return false;
	float x, y;
	TRndDeviceManager::GetDisplayResolution(x, y, 0);
	unsigned char bDevID = (CommandBinding.input.bDevID == 0xFE) ? 0 : CommandBinding.input.bDevID;
	do {
		if (!IEngine()->Input()->GetDevice(static_cast<INPUT_DEVICE>(CommandBinding.input.device), bDevID)) continue;
		const TInputData& ie = m_rgFrames->m_rgdEvents[CommandBinding.input.device][bDevID];
		bool fBindTriggered = false;
		bool triggered = false; // Original dead store on controller buttons 0 and 8.
		switch (CommandBinding.input.device) {
		case INPUT_DEVICE_KEYBOARD:
			if (ie.IsKeyDown(CommandBinding.input.binding)) {
				pCommandState->m_Info.m_value = 1.0f;
				fBindTriggered = true;
			}
			break;
		case INPUT_DEVICE_CONTROLLER:
			switch (CommandBinding.input.object) {
			case INPUT_OBJECT_AXIS:
				switch (CommandBinding.input.binding) {
				BIND_JOY_AXIS(0, ie.JoyLX())
				BIND_JOY_AXIS(1, ie.JoyLY())
				BIND_JOY_AXIS(2, ie.JoyLZ())
				BIND_JOY_AXIS(3, ie.JoyRX())
				BIND_JOY_AXIS(4, ie.JoyRY())
				BIND_JOY_AXIS(5, ie.JoyRZ())
				}
				break;
			case INPUT_OBJECT_BUTTON:
#ifdef _XBOX
				if (CommandBinding.IsValid(ie.GetButtonValue(CommandBinding.input.binding))) {
					pCommandState->m_Info.m_value = ie.GetButtonValue(CommandBinding.input.binding);
					fBindTriggered = true;
				}
#else
				if (CommandBinding.IsValid(ie.GetControllerButtonValue(CommandBinding.input.binding))) {
					pCommandState->m_Info.m_value = ie.GetControllerButtonValue(CommandBinding.input.binding);
					fBindTriggered = true;
					if (CommandBinding.input.binding == 8 || CommandBinding.input.binding == 0)
						triggered = true;
				}
#endif
				break;
			}
			break;
		case INPUT_DEVICE_MOUSE:
			switch (CommandBinding.input.object) {
			case INPUT_OBJECT_AXIS:
				switch (CommandBinding.input.binding) {
				BIND_MOUSE_AXIS(0, ie.MOUSE.lAxisX, autoValue1, x)
				BIND_MOUSE_AXIS(1, ie.MOUSE.lAxisY, autoValue2, y)
				}
				break;
			case INPUT_OBJECT_BUTTON:
				if ((1 << CommandBinding.input.binding) & ie.MOUSE.ulButtons) {
					pCommandState->m_Info.m_value = 1.0f;
					fBindTriggered = true;
				}
				break;
			}
			break;
		}
		if (fBindTriggered) {
#ifndef _XBOX
			if (CommandBinding.unk10 && CommandBinding.unk10_1)
				CommandBinding.unk10_1 = 0;
#endif
			pCommandState->Pressed(elapsed, m_rRepeatDelay);
			pCommandState->m_Info.m_device = CommandBinding.input.device;
			pCommandState->m_Info.m_value *= CommandBinding.scaler;
			if (CommandBinding.input.device == INPUT_DEVICE_CONTROLLER && pStream->m_pConsumer == TGO::GetPlayer())
				IStandard->base.pIF->pStaticParams->idxController = bDevID;
			CommandBinding.input.bDevID = bDevID;
			pStream->m_bDevID = bDevID;
			pStream->m_device = static_cast<INPUT_DEVICE>(CommandBinding.input.device);
			return true;
		}
	} while (CommandBinding.input.bDevID == 0xFE && bDevID++ < bCount);
#ifdef _XBOX
	pCommandState->Released(elapsed);
	return false;
}
const TCommandState& TCommandManager::GetCommandStateDirect(INPUT_STREAM stream, COMMAND command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH360 0x82256ce0
{
	ASSERT(( INPUT_STREAM_INVALID != stream ) && ( COMMAND_INVALID != command ) && m_InputStream[stream] && ( ulBackTicks < MAX_BUFFERED_EVENTS ));

	TInputStream& inputStream = *m_InputStream[stream];
	TCommandStateContainer& commandState = inputStream.m_CommandBindsIndex[command];

	if (fBuffered)
	{
		int historyIndex = m_ulFrame - ulBackTicks;
		while (historyIndex < 0)
			historyIndex += MAX_INPUT_FRAMES;
		while (historyIndex >= MAX_INPUT_FRAMES)
			historyIndex -= MAX_INPUT_FRAMES;

		return commandState.m_CommandFrame[historyIndex].m_CommandState;
	}
	return commandState.m_CommandState;
}



const TCommandState& TCommandManager::GetCommandState(INPUT_STREAM stream, COMMAND command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH360 0x82256dc8
{
	ASSERT(( INPUT_STREAM_INVALID != stream ) && ( COMMAND_INVALID != command ) && m_InputStream[stream] && ( ulBackTicks < MAX_BUFFERED_EVENTS ));

	TInputStream& inputStream = *m_InputStream[stream];
	TCommandStateContainer& commandState = inputStream.m_CommandBindsIndex[command];

	if (inputStream.m_buttonIgnore[command])
		return m_BlankCommandState;

	if (fBuffered)
	{
		int NumberOfFrames;
		int HistoryIndex;
		OffsetPosition(ulBackTicks, 0, NumberOfFrames, HistoryIndex);
		return commandState.m_CommandFrame[HistoryIndex].m_CommandState;
	}
	return commandState.m_CommandState;
}
#else
	if (CommandBinding.unk10)
	{
		if (!CommandBinding.unk10_1 && CommandBinding.m_BoundCommandState.m_Info.m_on && CommandBinding.m_BoundCommandState.m_Info.m_Time < 0.5)
			CommandBinding.unk10_1 = 1;

		if (CommandBinding.unk10_1)
		{
			pCommandState->Pressed(elapsed, m_rRepeatDelay);
			return true;
		}
	}

	pCommandState->Released(elapsed);
	return false;
}
#endif
#ifdef _XBOX
unsigned int TCommandManager::CommandOn(INPUT_STREAM stream, COMMAND command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH360 0x82256ea8
{
	if (stream == INPUT_STREAM_INVALID || command == COMMAND_INVALID || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
#else
unsigned int TCommandManager::CommandOn(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e270 // Verify the query bounds and on-bit return.
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
#endif
		return 0;
	const TCommandState& state = GetCommandState(stream, command, fBuffered, ulBackTicks);
	if (state.m_Info.m_on)
		return 1;
	return 0;
}
#ifdef _XBOX
unsigned int TCommandManager::CommandOff(INPUT_STREAM stream, COMMAND command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH360 0x82256f18
{
	if (stream == INPUT_STREAM_INVALID || command == COMMAND_INVALID || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
#else
unsigned int TCommandManager::CommandOff(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e2e0 // Verify the query bounds and off-bit return.
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
#endif
		return 0;
	const TCommandState& state = GetCommandState(stream, command, fBuffered, ulBackTicks);
	if (state.m_Info.m_on)
		return 0;
	return 1;
}
#ifdef _XBOX
float TCommandManager::CommandAmount(INPUT_STREAM stream, COMMAND command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH360 0x82257080
{
	if (stream == INPUT_STREAM_INVALID || command == COMMAND_INVALID || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
#else
float TCommandManager::CommandAmount(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e440 // Verify the bounded analog value query.
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
#endif
		return 0.0f;
	const TCommandState& state = GetCommandState(stream, command, fBuffered, ulBackTicks);
	return state.m_Info.m_value;
}
#ifdef _XBOX
unsigned int TCommandManager::CommandTaps(INPUT_STREAM stream, COMMAND command, unsigned int ulTapTicks, unsigned int ulTickBegin, unsigned int ulTickEnd) // FUNCTION: SHH360 0x822570e8
{
	ASSERT(ulTickBegin <= MAX_BUFFERED_EVENTS);
	ASSERT(ulTickEnd <= MAX_BUFFERED_EVENTS);
	ASSERT(ulTickBegin >= ulTickEnd);

	TInputStream* pInputStream = m_InputStream[stream];
	if (stream == INPUT_STREAM_INVALID || !pInputStream)
		return 0;

	float TapTime = static_cast<float>(ulTapTicks) * (1.0f / 60.0f);
	unsigned int ulTaps = 0;
	unsigned int ulHiTaps = 0;
	float ulLastOn = 0.0f;

	int ulTicks;
	int ulTick;
	OffsetPosition(ulTickBegin, 0, ulTicks, ulTick);

	TCommandStateContainer& CommandMap = pInputStream->m_CommandBindsIndex[command];
	TCommandFrame* pCommandFrame = &CommandMap.m_CommandFrame[ulTick];

	while (ulTicks)
	{
		TCommandState& CommandState = pCommandFrame->m_CommandState;
		if (CommandState.m_Info.m_on)
		{
			if (CommandState.m_Info.m_Time >= TapTime)
			{
				if (ulHiTaps < ulTaps)
					ulHiTaps = ulTaps;
				ulTaps = 0;
			}
			ulLastOn = CommandState.m_Info.m_Time;
		}
		else
		{
			if (ulLastOn != 0.0f && ulLastOn < TapTime)
				++ulTaps;
			else if (CommandState.m_Info.m_Time >= TapTime)
			{
				if (ulHiTaps < ulTaps)
					ulHiTaps = ulTaps;
				ulTaps = 0;
			}
			ulLastOn = 0.0f;
		}

		++ulTick;
		++pCommandFrame;
		if (ulTick == MAX_BUFFERED_EVENTS)
		{
			ulTick = 0;
			pCommandFrame = &CommandMap.m_CommandFrame[ulTick];
		}
		--ulTicks;
	}

	if (ulHiTaps < ulTaps)
		ulHiTaps = ulTaps;
	return ulHiTaps;
}
#else
bool TCommandManager::PlayRumble(TInputStreamId stream, TRumble* pRumble) // FUNCTION: SHH 0x1010ca90
{
	if (!IStandard->base.pIF->pDynamicParams->rumble || IStandard->base.pIF->pDynamicParams->rumbleScale == 0.0f || stream >= INPUT_STREAM_COUNT)
		return false;
#endif
#undef BIND_MOUSE_AXIS
#undef BIND_JOY_AXIS







#ifdef _XBOX
bool TCommandManager::CommandWasOn(INPUT_STREAM stream, COMMAND Command, bool Buffered, unsigned int BackTicks) // FUNCTION: SHH360 0x822572c8
{
	ASSERT(stream < INPUT_STREAM_COUNT);
	ASSERT(Command < COMMAND_COUNT);
	ASSERT(BackTicks <= MAX_BUFFERED_EVENTS);
	if (stream == INPUT_STREAM_INVALID || Command == COMMAND_INVALID)
		return false;
	TInputStream* pInputStream = m_InputStream[stream];
	if (!pInputStream)
		return false;
	TCommandStateContainer* pContainer = &pInputStream->m_CommandBindsIndex[Command];
	bool* pButtonIgnore = &pInputStream->m_buttonIgnore[Command];
	if (Buffered) {
		int NumberOfFrames, HistoryIndex;
#else
	ASSERT(pRumble);
	unsigned char device = m_InputStream[stream]->m_device;
	unsigned char bDevID = m_InputStream[stream]->m_bDevID;
	pRumble->m_stream = stream;
	pRumble->m_device = device;
	pRumble->m_bDevID = bDevID;
	pRumble->Init();
	m_dEffects.Add(pRumble);
	return true;
}
#endif
#ifdef _XBOX
		OffsetPosition(BackTicks, 0, NumberOfFrames, HistoryIndex);
		HistoryIndex = m_ulFrame;
		TCommandFrame* pCurFrame = &pContainer->m_CommandFrame[HistoryIndex];
		while (NumberOfFrames > 0) {
			ASSERT(( HistoryIndex >= 0 ) && ( HistoryIndex < MAX_BUFFERED_EVENTS ));


			TCommandState* pState = &pCurFrame->m_CommandState;
			if (pState->m_Info.m_on && *pButtonIgnore)
				return false;
			if (pState->m_Info.m_on && pState->m_Info.m_FirstOn)
				return true;
			--pCurFrame;
			--HistoryIndex;
			--NumberOfFrames;
			if (HistoryIndex < 0)
			{
				HistoryIndex += MAX_BUFFERED_EVENTS;
				pCurFrame = &pContainer->m_CommandFrame[HistoryIndex];
			}
		}
	}
	else
	{
		TCommandState* pState = &pContainer->m_CommandState;
		if (pState->m_Info.m_on && *pButtonIgnore)
			return false;
		if (pState->m_Info.m_on && pState->m_Info.m_FirstOn)
			return true;
	}
	return false;
}
#endif

void TCommandManager::BindToStream(ICharacter* pPlayer, unsigned char stream) // FUNCTION: SHH 0x1010cd00
{
	if (stream >= INPUT_STREAM_COUNT)
	{
		if (pPlayer->inputId < INPUT_STREAM_COUNT && m_InputStream[pPlayer->inputId])
			m_InputStream[pPlayer->inputId]->m_pConsumer = 0;
		pPlayer->inputId = INPUT_STREAM_COUNT;
		return;
	}

	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (m_InputStream[i] && m_InputStream[i]->m_pConsumer == pPlayer)
		{
			m_InputStream[i]->m_pConsumer = 0;
			break;
		}
	}

	if (!m_InputStream[stream])
	{
		m_InputStream[stream] = new TInputStream();

		ASSERT(m_InputStream[stream]);
	}

	m_InputStream[stream]->m_pConsumer = pPlayer;
	pPlayer->inputId = stream;
}




#ifndef _XBOX
void TCommandManager::BindToStream(IObject* pChar, unsigned char stream) // FUNCTION: SHH 0x1010ceb0
{
	if (stream >= INPUT_STREAM_COUNT && pChar) {
		if (pChar->m_nInputID < INPUT_STREAM_COUNT && m_InputStream[pChar->m_nInputID])
			m_InputStream[pChar->m_nInputID]->m_pConsumer = 0;
		pChar->m_nInputID = INPUT_STREAM_COUNT;
		return;
	}
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i) {
		if (m_InputStream[i] && m_InputStream[i]->m_pConsumer == pChar && m_InputStream[i]->m_pConsumer) {
			m_InputStream[i]->m_pConsumer = 0;
			break;
		}
	}
	if (!m_InputStream[stream]) {
		m_InputStream[stream] = new TInputStream();

#else
unsigned int TCommandManager::StickTaps(INPUT_STREAM stream, float Angle, float AngleRange, int HoldTicks, int MaxHoldTicks, int MaxReleaseTicks, int TickBegin, bool CountHeldButtonAtBegin, bool CountHeldButtonAtEnd, int FrameOffset) // FUNCTION: SHH360 0x822594f8
{
#endif

	STD_XBOX_ONLY(ASSERT(TickBegin < MAX_BUFFERED_EVENTS);)
	STD_XBOX_ONLY(if (stream == INPUT_STREAM_INVALID || !m_InputStream[stream]) return 0;)
		STD_PC_ONLY(ASSERT(m_InputStream[stream]);)
#ifdef _XBOX
	TInputStream* pInputStream = m_InputStream[stream];


	ASSERT(pInputStream->m_pConsumer && pInputStream->m_pConsumer->IsTypeOf( GETID( ICharacter ) ));
#else
	}

	m_InputStream[stream]->m_pConsumer = pChar;
	if (pChar)
		pChar->m_nInputID = stream;
}
#endif
#ifdef _XBOX
	ICharacter* pCharacter = static_cast<ICharacter*>(pInputStream->m_pConsumer);
	const TVector& Facing = pCharacter->Mtx_GetWorld().rz;
	float FacingAngle = MATan(Facing.x, Facing.z) * 57.295780181884766f;
	float TapAngle = FacingAngle + Angle;
	if (TapAngle > 360.0f)
		TapAngle -= 360.0f;
	else if (TapAngle < 0.0f)
		TapAngle += 360.0f;
	bool WasOn = false;
	bool FoundOff = CountHeldButtonAtBegin;
	unsigned int NumberOfTaps = 0;
	int NumberOfFrames;
	int InputFrame;
	OffsetPosition(TickBegin, FrameOffset, NumberOfFrames, InputFrame);
	float TicksStickAngleCorrect = 0.0f;
	float TicksSincePress = 0.0f;
	float RealHoldTicks = HoldTicks * (1.0f / 60.0f);
	float RealMaxHoldTicks = MaxHoldTicks * (1.0f / 60.0f);
	float RealMaxReleaseTicks = MaxReleaseTicks * (1.0f / 60.0f);
	const TInputStream::TStickState* pStickState = &pInputStream->m_StickStateArray[InputFrame];
	const float* pTicksElapsed = &m_TicksElapsed[InputFrame];
	if (CountHeldButtonAtEnd)
		NumberOfFrames--;
	while (NumberOfFrames > 0) {
		const float& StickAngle = pStickState->m_StickAngle;
		const float& StickSpeed = pStickState->m_StickSpeed;
		bool StickCorrect = false;
		if (StickSpeed > 0.9f) {
			float AngleDiff = MAbs(StickAngle - TapAngle);
			if (AngleDiff > 180.0f)
				AngleDiff = 360.0f - AngleDiff;
			if (MAbs(AngleDiff) < AngleRange)
				StickCorrect = true;
		}
		if (StickCorrect) {
			if (FoundOff) {
				TicksStickAngleCorrect += *pTicksElapsed;
				if (TicksStickAngleCorrect >= RealHoldTicks)
					WasOn = true;
				if (TicksStickAngleCorrect > RealMaxHoldTicks)
					WasOn = false;
			}
		} else if (StickSpeed < 0.8f) {
			TicksStickAngleCorrect = 0.0f;
			if (!FoundOff)
				FoundOff = true;
			if (WasOn) {
				TicksSincePress = 0.0f;
				NumberOfTaps++;
				WasOn = false;
			}
			TicksSincePress += *pTicksElapsed;
			if (TicksSincePress >= RealMaxReleaseTicks)
				NumberOfTaps = 0;
		}
		NumberOfFrames--;
		InputFrame++;
		pStickState++;
		pTicksElapsed++;
		if (InputFrame >= MAX_BUFFERED_EVENTS) {
			InputFrame = 0;
			pStickState = &pInputStream->m_StickStateArray[InputFrame];
			pTicksElapsed = &m_TicksElapsed[InputFrame];
		}
	}
	if (CountHeldButtonAtEnd) {
		const float& StickAngle = pStickState->m_StickAngle;
		const float& StickSpeed = pStickState->m_StickSpeed;
		if (StickSpeed > 0.01f) {
			float AngleDiff = MAbs(StickAngle - TapAngle);
			if (AngleDiff > 180.0f)
				AngleDiff = 360.0f - AngleDiff;
			bool StickCorrect = false;
			if (MAbs(AngleDiff) < AngleRange)
				StickCorrect = true;
			if (StickCorrect) {
				TicksStickAngleCorrect += *pTicksElapsed;
				if (TicksStickAngleCorrect >= RealHoldTicks && TicksStickAngleCorrect <= RealMaxHoldTicks)
					NumberOfTaps++;
			}
		}
	}
	return NumberOfTaps;
}
#endif















#ifndef _XBOX
void TCommandManager::TickRumble() // FUNCTION: SHH 0x1010d3d0
{
	bool rumbleState = IStandard->base.pIF->pDynamicParams->rumble;
	if (m_lastRumbleState != rumbleState)
	{
		m_lastRumbleState = rumbleState;
		if (!rumbleState)
		{
			for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
			{
				if (m_InputStream[i])
					IEngine()->pInput->SetMotorSpeed(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID, 0.0f, 0.0f);
			}
			return;
		}
	}

	float currentGameSpeed = TGO::IsGameFrozen() ? 0.0f : 1.0f;
	if (currentGameSpeed == 0.0f && m_lastGameSpeed != 0.0f)
	{
		for (int n = 0; n < m_dEffects.Length(); ++n)
			m_dEffects[n]->m_bPaused = true;
	}
	else if (currentGameSpeed != 0.0f && m_lastGameSpeed == 0.0f)
	{
		for (int n = 0; n < m_dEffects.Length(); ++n)
			m_dEffects[n]->m_bPaused = false;
	}
	m_lastGameSpeed = currentGameSpeed;

	if (m_dEffects.Length() != 0)
	{
		for (int i = 0; i < m_dEffects.Length(); ++i)
		{
			if (!m_dEffects[i]->Tick())
			{
				delete m_dEffects[i];
				m_dEffects.Remove(i--);
				continue;
			}
			m_dEffects[i]->ApplyEnvelope();
			m_dEffects[i]->ComputeForce();


		}
	}

	TArray<TRumble*> dTemp;
	if (!TGO::GetPlayer())
	{
		for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
		{
			if (!m_InputStream[i])
				continue;
			m_InputStream[i]->m_fRumbling = false;
			for (int x = 0; x < m_dEffects.Length(); ++x)
			{
				if (m_dEffects[x]->m_bPaused)
					continue;
				if (m_dEffects[x]->GetStream() == i)
				{
					m_InputStream[i]->m_fRumbling = true;
					dTemp.Add(m_dEffects[x]);
				}
			}
			if (dTemp.Length() != 0)
			{
				dTemp.Sort(SortEffectsByForce);
				dTemp[0]->Play();
			}
			else
			{
				IEngine()->Input()->SetMotorSpeed(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID, 0.0f, 0.0f);
			}
		}
	}
	else
	{
		static int tempHack = 0;
		for (int curStream = 0; curStream < INPUT_STREAM_COUNT; ++curStream) {
			int useRumble = 0;
			if (!m_InputStream[curStream])
				continue;
			if (m_dEffects.Length() != 0) {
				m_dEffects.Sort(SortEffectsByForce);
				while (useRumble < m_dEffects.Length()) {
					if (m_dEffects[useRumble]->m_bPaused || m_dEffects[useRumble]->m_bDevID != m_InputStream[curStream]->m_bDevID || m_dEffects[useRumble]->m_device != m_InputStream[curStream]->m_device)
						useRumble++;
					else
						break;
				}
			}
			if (useRumble < m_dEffects.Length()) {
				m_dEffects[useRumble]->Play();
#else
unsigned int TCommandManager::CommandTaps(INPUT_STREAM stream, COMMAND command, int HoldTicks, int ReleaseTicks, int TickBegin, bool CountHeldButton, int FrameOffset) // FUNCTION: SHH360 0x82257490
{
#endif
				STD_PC_ONLY(ASSERTMSG(m_dEffects[useRumble]->GetStream() >= 0 && m_dEffects[useRumble]->GetStream() < INPUT_STREAM_COUNT, TErrorString("Bad stream!"));)
#ifdef _XBOX
	ASSERT(TickBegin <= MAX_BUFFERED_EVENTS);
	if (stream == INPUT_STREAM_INVALID || !m_InputStream[stream]) return 0;
	TCommandState* pComandState = 0;
	bool WasOn = false;
	bool FoundOff = false;
	unsigned int NumberOfTaps = 0;
	float HoldTime = HoldTicks * (1.0f / 60.0f);
	float ReleaseTime = ReleaseTicks * (1.0f / 60.0f);
	int NumberOfFrames, InputFrame;
	OffsetPosition(TickBegin, FrameOffset, NumberOfFrames, InputFrame);
	TInputStream* pInputStream = m_InputStream[stream];
	TCommandStateContainer& CommandMap = pInputStream->m_CommandBindsIndex[command];
	TCommandFrame* pCommandFrame = &CommandMap.m_CommandFrame[InputFrame];
	if (CountHeldButton) --NumberOfFrames;
	while (NumberOfFrames > 0) {
		pComandState = &pCommandFrame->m_CommandState;
		if (pComandState->m_Info.m_on) {
			if (FoundOff && pComandState->m_Info.m_Time >= HoldTime) WasOn = true;
		} else {
			if (!FoundOff) FoundOff = true;
			if (pComandState->m_Info.m_Time >= ReleaseTime && WasOn) {
				++NumberOfTaps;
				WasOn = false;
			}
		}
		--NumberOfFrames;
		++InputFrame;
		++pCommandFrame;
		if (InputFrame >= MAX_BUFFERED_EVENTS) {
			InputFrame = 0;
			pCommandFrame = &CommandMap.m_CommandFrame[InputFrame];
		}
	}
	if (CountHeldButton && pComandState && pComandState->m_Info.m_on && WasOn) ++NumberOfTaps;
	return NumberOfTaps;
}
#else
				m_InputStream[m_dEffects[useRumble]->GetStream()]->m_fRumbling = true;
			} else {
				if (!m_InputStream[curStream] || !m_InputStream[curStream]->m_fRumbling)
					continue;
				if (IEngine()->Input()->SetMotorSpeed(m_InputStream[curStream]->m_device, m_InputStream[curStream]->m_bDevID, 0.0f, 0.0f))
					m_InputStream[curStream]->m_fRumbling = false;
			}
		}
		if (TGO::GetPlayer()) {
			TInputStreamId playerInputStream = static_cast<TInputStreamId>(static_cast<ICharacter*>(TGO::GetPlayer())->inputId);
			if (playerInputStream >= 0 && playerInputStream < INPUT_STREAM_COUNT && m_InputStream[playerInputStream]) {
				tempHack++;
				if (tempHack > 30) {
					tempHack = 0;
					if (!m_InputStream[playerInputStream]->m_fRumbling)
						IEngine()->Input()->SetMotorSpeed(m_InputStream[playerInputStream]->m_device, m_InputStream[playerInputStream]->m_bDevID, 0.0f, 0.0f);
				}
			}
		}
	}
}
#endif
void TCommandManager::OffsetPosition(int BackTicks, int FrameOffset, int& NumberOfFrames, int& InputFrame) // FUNCTION: SHH 0x1010de70 // STUB: SHH360 0x82256af8
{
	ASSERT(( BackTicks < MAX_BUFFERED_EVENTS ) && ( BackTicks >= 0.0f ));

	int InputFrameEnd = m_ulFrame;

	if (FrameOffset != 0)
	{
		float OffsetTime = FrameOffset * (1.0f / 60.0f);

		while (OffsetTime > 0.0f)
		{

			ASSERT(InputFrameEnd < MAX_BUFFERED_EVENTS);
			OffsetTime -= m_TicksElapsed[InputFrameEnd];
			if (--InputFrameEnd < 0)
				InputFrameEnd = MAX_BUFFERED_EVENTS - 1;
		}
	}

	float BackTime = BackTicks * (1.0f / 60.0f);
	InputFrame = InputFrameEnd;

	while (BackTime > 0.0f)
	{

		ASSERT(InputFrame < MAX_BUFFERED_EVENTS);
		BackTime -= m_TicksElapsed[InputFrame];
		InputFrame--;
		if (InputFrame < 0)
			InputFrame = MAX_BUFFERED_EVENTS - 1;
	}

	NumberOfFrames = InputFrameEnd - InputFrame + 1;
	if (NumberOfFrames < 0)
		NumberOfFrames += MAX_BUFFERED_EVENTS;
	if (NumberOfFrames > MAX_BUFFERED_EVENTS - 1)
		NumberOfFrames = MAX_BUFFERED_EVENTS - 1;


	ASSERT(InputFrame < MAX_BUFFERED_EVENTS);
	ASSERT(NumberOfFrames < MAX_BUFFERED_EVENTS);
}





#define INPUT_STREAM_INVALID INPUT_STREAM_COUNT
#define COMMAND_INVALID COMMAND_COUNT

const TCommandState& TCommandManager::GetCommandStateDirect(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e0b0
{
	ASSERT(( stream < INPUT_STREAM_INVALID ) && ( command < COMMAND_INVALID ) && m_InputStream[stream] && ( ulBackTicks < MAX_BUFFERED_EVENTS ));

	TInputStream& inputStream = *m_InputStream[stream];
	TCommandStateContainer& commandState = inputStream.m_CommandBindsIndex[command];

	if (fBuffered)
	{
		int historyIndex = m_ulFrame - ulBackTicks;
		while (historyIndex < 0)
			historyIndex += MAX_INPUT_FRAMES;
		while (historyIndex >= MAX_INPUT_FRAMES)
			historyIndex -= MAX_INPUT_FRAMES;

		return commandState.m_CommandFrame[historyIndex].m_CommandState;
	}
	return commandState.m_CommandState;
}



const TCommandState& TCommandManager::GetCommandState(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e190
{
	ASSERT(( stream < INPUT_STREAM_INVALID ) && ( command < COMMAND_INVALID ) && m_InputStream[stream] && ( ulBackTicks < MAX_BUFFERED_EVENTS ));

	TInputStream& inputStream = *m_InputStream[stream];
	TCommandStateContainer& commandState = inputStream.m_CommandBindsIndex[command];

	if (inputStream.m_buttonIgnore[command])
		return m_BlankCommandState;

	if (fBuffered)
	{
		int NumberOfFrames;
		int HistoryIndex;
		OffsetPosition(ulBackTicks, 0, NumberOfFrames, HistoryIndex);

		return commandState.m_CommandFrame[HistoryIndex].m_CommandState;
	}
	return commandState.m_CommandState;
}
#undef INPUT_STREAM_INVALID
#undef COMMAND_INVALID


void TCommandManager::FlushStream(TInputStreamId stream, bool fBlock) // FUNCTION: SHH 0x1010d090 // FUNCTION: SHH360 0x822593e8
{
#ifdef _XBOX
	if (stream < 0 || stream >= INPUT_STREAM_COUNT)
#else
	if (stream >= INPUT_STREAM_COUNT)
#endif
		return;

	TInputStream* pInputStream = m_InputStream[stream];
	if (!pInputStream)
		return;

	TCommandBinding* it = pInputStream->m_CommandBinds.Begin();
	TCommandBinding* itEnd = pInputStream->m_CommandBinds.End();
	for (; it != itEnd; ++it)
	{
		TCommandBinding* pCur = it;
		pCur->m_BoundCommandState.Clear();
		pCur->m_BoundCommandStateBuffered.Clear();
	}

	for (int i = 0; i < COMMAND_COUNT; ++i)
	{
		TCommandStateContainer* pState = &pInputStream->m_CommandBindsIndex[i];
		TCommandFrame* pFrame = pState->m_CommandFrame;
		pState->m_CommandState.Clear();

		for (int j = 0; j < MAX_INPUT_FRAMES; ++j, ++pFrame)
			pFrame->m_CommandState.Clear();
	}

	if (fBlock)
#ifdef _XBOX
		IEngine()->Input()->BlockAllDevicesUntilRelease(INPUT_DEVICE_INVALID);
#else
		IEngine()->Input()->BlockAllDevicesUntilRelease(INPUT_DEVICE_COUNT);
#endif
}
unsigned int TCommandManager::CommandRepeats(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e350 // Verify the tick conversion.
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
		return 0;

	const TCommandState& state = GetCommandState(stream, command, fBuffered, ulBackTicks);
	return static_cast<unsigned int>(state.m_Info.m_Time * 60.0);
}

bool TCommandManager::CommandRepeated(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e3d0 // Verify the repeat flag return.
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
		return false;
	const TCommandState& state = GetCommandState(stream, command, fBuffered, ulBackTicks);
	return state.m_Info.m_repeated != 0;
}
unsigned int TCommandManager::CommandTaps(unsigned char stream, unsigned char command, unsigned int ulTapTicks, unsigned int ulTickBegin, unsigned int ulTickEnd) // FUNCTION: SHH 0x1010e4a0
{
	ASSERT(ulTickBegin <= MAX_BUFFERED_EVENTS);
	ASSERT(ulTickEnd <= MAX_BUFFERED_EVENTS);
	ASSERT(ulTickBegin >= ulTickEnd);

	TInputStream* pInputStream = m_InputStream[stream];
	if (stream >= INPUT_STREAM_COUNT || !pInputStream)
		return 0;

	float TapTime = static_cast<float>(ulTapTicks) * (1.0f / 60.0f);
	unsigned int ulTaps = 0;
	unsigned int ulHiTaps = 0;
	float ulLastOn = 0.0f;

	int ulTicks;
	int ulTick;
	OffsetPosition(ulTickBegin, 0, ulTicks, ulTick);

	TCommandStateContainer& CommandMap = pInputStream->m_CommandBindsIndex[command];
	TCommandFrame* pCommandFrame = &CommandMap.m_CommandFrame[ulTick];

	while (ulTicks)
	{
		TCommandState& CommandState = pCommandFrame->m_CommandState;
		if (CommandState.m_Info.m_on)
		{
			if (CommandState.m_Info.m_Time >= TapTime)
			{
				if (ulHiTaps < ulTaps)
					ulHiTaps = ulTaps;
				ulTaps = 0;
			}
			ulLastOn = CommandState.m_Info.m_Time;
		}
		else
		{
			if (ulLastOn != 0.0f && ulLastOn < TapTime)
				++ulTaps;
			else if (CommandState.m_Info.m_Time >= TapTime)
			{
				if (ulHiTaps < ulTaps)
					ulHiTaps = ulTaps;
				ulTaps = 0;
			}
			ulLastOn = 0.0f;
		}

		++ulTick;
		++pCommandFrame;
		if (ulTick == MAX_BUFFERED_EVENTS)
		{
			ulTick = 0;
			pCommandFrame = &CommandMap.m_CommandFrame[ulTick];
		}
		--ulTicks;
	}

	if (ulHiTaps < ulTaps)
		ulHiTaps = ulTaps;
	return ulHiTaps;
}

























bool TCommandManager::CommandWasOn(unsigned char stream, unsigned char Command, bool Buffered, unsigned int BackTicks) // FUNCTION: SHH 0x1010e6e0
{
	if (stream >= INPUT_STREAM_COUNT || Command >= COMMAND_COUNT)
		return false;

	TInputStream* pInputStream = m_InputStream[stream];
	if (!pInputStream)
		return false;

	TCommandStateContainer* pContainer = &pInputStream->m_CommandBindsIndex[Command];
	bool* pButtonIgnore = &pInputStream->m_buttonIgnore[Command];

	if (Buffered)
	{
		int NumberOfFrames;
		int HistoryIndex;
		OffsetPosition(BackTicks, 0, NumberOfFrames, HistoryIndex);

		HistoryIndex = m_ulFrame;
		TCommandFrame* pCurFrame = &pContainer->m_CommandFrame[HistoryIndex];
		while (NumberOfFrames > 0)
		{
			ASSERT(( HistoryIndex >= 0 ) && ( HistoryIndex < MAX_BUFFERED_EVENTS ));
			TCommandState* pState = &pCurFrame->m_CommandState;
			if (pState->m_Info.m_on && *pButtonIgnore)
				return false;
			if (pState->m_Info.m_on && pState->m_Info.m_FirstOn)
				return true;
			--pCurFrame;
			--HistoryIndex;
			--NumberOfFrames;
			if (HistoryIndex < 0)
			{
				HistoryIndex += MAX_BUFFERED_EVENTS;
				pCurFrame = &pContainer->m_CommandFrame[HistoryIndex];
			}
		}
	}
	else
	{
		TCommandState* pState = &pContainer->m_CommandState;
		if (pState->m_Info.m_on && *pButtonIgnore)
			return false;
		if (pState->m_Info.m_on && pState->m_Info.m_FirstOn)
			return true;
	}
	return false;
}
void TCommandManager::IgnoreCommandUntilRelease(TInputStreamId stream, TCommandId command, bool ignore) // FUNCTION: SHH 0x1010c8c0 // FUNCTION: SHH360 0x8225b478
{
#ifdef _XBOX
	if (stream == INPUT_STREAM_INVALID || stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT)
#else
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT)
#endif
		return;

	TInputStream* pInputStream = m_InputStream[stream];
	if (!pInputStream)
		return;

	pInputStream->m_buttonIgnore[command] = ignore;

	unsigned char rgBindings[TCommandStateContainer::MAX_BINDINGS];
	int nBindings = 0;

	TCommandStateContainer* pState = &pInputStream->m_CommandBindsIndex[command];
	for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; ++i)
	{
		if (pState->m_CommandStateIndex[i] != 0xFF)
		{
			int bindIndex = pState->m_CommandStateIndex[i];
			TCommandBinding* pCur = &pInputStream->m_CommandBinds.At(bindIndex);
			rgBindings[i] = pCur->input.binding;
			++nBindings;
		}
	}

	for (int j = 0; j < nBindings; ++j)
	{
		for (int cmd = 0; cmd < COMMAND_COUNT; ++cmd)
		{
			TCommandStateContainer* pOtherState = &pInputStream->m_CommandBindsIndex[cmd];
			for (int k = 0; k < TCommandStateContainer::MAX_BINDINGS; ++k)
			{
				if (pOtherState->m_CommandStateIndex[k] != 0xFF)
				{
					int bindIndex = pOtherState->m_CommandStateIndex[k];
					TCommandBinding* pCur = &pInputStream->m_CommandBinds.At(bindIndex);
					if (pCur->input.binding == rgBindings[j])
					{
#ifdef _XBOX
						if (cmd == 0 || cmd == 1 || cmd == 2 || cmd == 3 || cmd == 0x13 || cmd == 0x14)
#else
						if (cmd == 0 || cmd == 1 || cmd == 2 || cmd == 3 || cmd == 0x13 || cmd == 0x14 || cmd == 0x4d || cmd == 0x4e)
#endif
							;
						else
							pInputStream->m_buttonIgnore[cmd] = ignore;
					}
				}
			}
		}
	}
}

unsigned int TCommandManager::StickTaps(unsigned char stream, float Angle, float AngleRange, int HoldTicks, int MaxHoldTicks, int MaxReleaseTicks, int TickBegin, bool CountHeldButtonAtBegin, bool CountHeldButtonAtEnd, int FrameOffset) // FUNCTION: SHH 0x1010e8b0
{
	ASSERT(TickBegin < MAX_BUFFERED_EVENTS);

	if (stream >= INPUT_STREAM_COUNT || !m_InputStream[stream])
		return 0;

	TInputStream* pInputStream = m_InputStream[stream];

	ASSERT(pInputStream->m_pConsumer && pInputStream->m_pConsumer->IsTypeOf( GETID( ICharacter ) ));
	ICharacter* pCharacter = static_cast<ICharacter*>(pInputStream->m_pConsumer);

	const TVector& Facing = pCharacter->Mtx_GetWorld().rz;
	float FacingAngle = MATan(Facing.x, Facing.z) * 57.295780181884766f;
	float TapAngle = FacingAngle + Angle;

	if (TapAngle > 360.0f)
		TapAngle -= 360.0f;
	else if (TapAngle < 0.0f)
		TapAngle += 360.0f;

	bool WasOn = false;
	bool FoundOff = CountHeldButtonAtBegin;
	unsigned int NumberOfTaps = 0;

	int NumberOfFrames;
	int InputFrame;
	OffsetPosition(TickBegin, FrameOffset, NumberOfFrames, InputFrame);

	float TicksStickAngleCorrect = 0.0f;
	float TicksSincePress = 0.0f;
	float RealHoldTicks = HoldTicks * (1.0f / 60.0f);
	float RealMaxHoldTicks = MaxHoldTicks * (1.0f / 60.0f);
	float RealMaxReleaseTicks = MaxReleaseTicks * (1.0f / 60.0f);

	const TInputStream::TStickState* pStickState = &pInputStream->m_StickStateArray[InputFrame];
	const float* pTicksElapsed = &m_TicksElapsed[InputFrame];

	if (CountHeldButtonAtEnd)
		NumberOfFrames--;

	while (NumberOfFrames > 0)
	{
		const float& StickAngle = pStickState->m_StickAngle;
		const float& StickSpeed = pStickState->m_StickSpeed;

		bool StickCorrect = false;
		if (StickSpeed > 0.9f)
		{
			float AngleDiff = MAbs(StickAngle - TapAngle);
			if (AngleDiff > 180.0f)
				AngleDiff = 360.0f - AngleDiff;

			if (MAbs(AngleDiff) < AngleRange)
				StickCorrect = true;
		}

		if (StickCorrect)
		{
			if (FoundOff)
			{
				TicksStickAngleCorrect += *pTicksElapsed;
				if (TicksStickAngleCorrect >= RealHoldTicks)
					WasOn = true;
				if (TicksStickAngleCorrect > RealMaxHoldTicks)
					WasOn = false;
			}
		}
		else if (StickSpeed < 0.8f)
		{
			TicksStickAngleCorrect = 0.0f;
			if (!FoundOff)
				FoundOff = true;

			if (WasOn)
			{
				TicksSincePress = 0.0f;
				NumberOfTaps++;
				WasOn = false;
			}

			TicksSincePress += *pTicksElapsed;
			if (TicksSincePress >= RealMaxReleaseTicks)
				NumberOfTaps = 0;
		}

		NumberOfFrames--;
		InputFrame++;
		pStickState++;
		pTicksElapsed++;

		if (InputFrame >= MAX_BUFFERED_EVENTS)
		{
			InputFrame = 0;
			pStickState = &pInputStream->m_StickStateArray[InputFrame];
			pTicksElapsed = &m_TicksElapsed[InputFrame];
		}
	}

	if (CountHeldButtonAtEnd)
	{
		const float& StickAngle = pStickState->m_StickAngle;
		const float& StickSpeed = pStickState->m_StickSpeed;

		if (StickSpeed > 0.01f)
		{
			float AngleDiff = MAbs(StickAngle - TapAngle);
			if (AngleDiff > 180.0f)
				AngleDiff = 360.0f - AngleDiff;

			bool StickCorrect = false;
			if (MAbs(AngleDiff) < AngleRange)
				StickCorrect = true;

			if (StickCorrect)
			{
				TicksStickAngleCorrect += *pTicksElapsed;
				if (TicksStickAngleCorrect >= RealHoldTicks && TicksStickAngleCorrect <= RealMaxHoldTicks)
					NumberOfTaps++;
			}
		}
	}
	return NumberOfTaps;
}
#ifdef _XBOX
bool TCommandManager::StickTaps(INPUT_STREAM stream, int TapAmount, float Angle, float AngleRange, int HoldTicks, int MaxHoldTicks, int MaxReleaseTicks, int BackTicks, bool CountHeldButtonAtBegin, bool CountHeldButtonAtEnd, int FrameOffset) // FUNCTION: SHH360 0x82259890
#else
bool TCommandManager::StickTaps(unsigned char stream, int TapAmount, float Angle, float AngleRange, int HoldTicks, int MaxHoldTicks, int MaxReleaseTicks, int BackTicks, bool CountHeldButtonAtBegin, bool CountHeldButtonAtEnd, int FrameOffset) // FUNCTION: SHH 0x1010ef10 // Verify the count overload and argument order.
#endif
{
	return TapAmount == StickTaps(stream, Angle, AngleRange, HoldTicks, MaxHoldTicks, MaxReleaseTicks, BackTicks, CountHeldButtonAtBegin, CountHeldButtonAtEnd, FrameOffset);
}






















































































unsigned int TCommandManager::CommandTaps(unsigned char stream, unsigned char command, int HoldTicks, int ReleaseTicks, int TickBegin, bool CountHeldButton, int FrameOffset) // FUNCTION: SHH 0x1010ef60
{
	ASSERT(TickBegin <= MAX_BUFFERED_EVENTS);
	if (stream >= INPUT_STREAM_COUNT || !m_InputStream[stream])
		return 0;

	TCommandState* pComandState = 0;
	bool WasOn = false;
	bool FoundOff = false;
	unsigned int NumberOfTaps = 0;

	float HoldTime = HoldTicks * (1.0f / 60.0f);
	float ReleaseTime = ReleaseTicks * (1.0f / 60.0f);

	int NumberOfFrames;
	int InputFrame;
	OffsetPosition(TickBegin, FrameOffset, NumberOfFrames, InputFrame);

	TInputStream* pInputStream = m_InputStream[stream];
	TCommandStateContainer& CommandMap = pInputStream->m_CommandBindsIndex[command];
	TCommandFrame* pCommandFrame = &CommandMap.m_CommandFrame[InputFrame];

	if (CountHeldButton)
		--NumberOfFrames;

	while (NumberOfFrames > 0)
	{
		pComandState = &pCommandFrame->m_CommandState;
		if (pComandState->m_Info.m_on)
		{
			if (FoundOff && pComandState->m_Info.m_Time >= HoldTime)
				WasOn = true;
		}
		else
		{
			if (!FoundOff)
				FoundOff = true;
			if (pComandState->m_Info.m_Time >= ReleaseTime && WasOn)
			{
				++NumberOfTaps;
				WasOn = false;
			}
		}
		--NumberOfFrames;
		++InputFrame;
		++pCommandFrame;
		if (InputFrame >= MAX_BUFFERED_EVENTS)
		{
			InputFrame = 0;
			pCommandFrame = &CommandMap.m_CommandFrame[InputFrame];
		}
	}

	if (CountHeldButton && pComandState && pComandState->m_Info.m_on && WasOn)
		++NumberOfTaps;
	return NumberOfTaps;
}











// The eight 45-degree stick sectors GetSector sorts an angle into; sector 0 wraps through zero degrees.
struct TSector
{
	float rAngleMin;
	float rAngleMax;
};

// GLOBAL: SHH 0x118e2ef0
static TSector g_rgSectorTable[8] =
{
	{ 337.5f, 22.5f }, { 22.5f, 67.5f }, { 67.5f, 112.5f }, { 112.5f, 157.5f },
	{ 157.5f, 202.5f }, { 202.5f, 247.5f }, { 247.5f, 292.5f }, { 292.5f, 337.5f },
};

bool TCommandManager::GetStreamDeviceInfo(unsigned char stream, unsigned char* pDevice, unsigned char* pbDevID) // FUNCTION: SHH 0x1010f150
{
	ASSERT(pDevice);
	ASSERT(pbDevID);
	ASSERT(stream < INPUT_STREAM_COUNT);

	if (!m_InputStream[stream])
		return false;

	*pDevice = m_InputStream[stream]->m_device;
	*pbDevID = m_InputStream[stream]->m_bDevID;

	return true;
}

unsigned int TCommandManager::GetSector(float rAngle) // FUNCTION: SHH 0x1010f240 // STUB: SHH360 0x82257730
{

	if (rAngle > g_rgSectorTable[0].rAngleMin)
		return 0;

	for (int i = 0; i < 8; ++i)
	{
		if (rAngle <= g_rgSectorTable[i].rAngleMax)
			return i;
	}

	// Every angle from 0 to 360 falls in a sector, so only a bad angle gets here.

	ASSERT(0);
	return 0;
}


// Each binding-name table ends in an invalid entry, which an out-of-range binding reads.
const char* TCommandManager::GetObjectBindString(unsigned char eObject, unsigned char bBinding) // FUNCTION: SHH 0x1010f3f0
{
	if (eObject == INPUT_OBJECT_KEY)
	{
		if (bBinding >= 222)
			return GetBindKeysStringArray()[222];
		return GetBindKeysStringArray()[bBinding];
	}
	else if (eObject == INPUT_OBJECT_AXIS)
	{
		if (bBinding >= CONTROLLER_AXES)
			return GetBindAxesStringArray()[CONTROLLER_AXES];
		return GetBindAxesStringArray()[bBinding];
	}
	else if (eObject == INPUT_OBJECT_BUTTON)
	{
		if (bBinding >= CONTROLLER_BUTTONS)
			return GetBindButtonsStringArray()[CONTROLLER_BUTTONS];
		return GetBindButtonsStringArray()[bBinding];
	}

	return 0;
}

const char* TCommandManager::GetPrettyObjectBindString(unsigned char eObject, unsigned char bBinding) // FUNCTION: SHH 0x1010f490
{
	if (eObject == INPUT_OBJECT_KEY)
	{
		if (bBinding >= 222)
			return GetBindPrettyKeysStringArray()[222];
		return GetBindPrettyKeysStringArray()[bBinding];
	}
	else if (eObject == INPUT_OBJECT_AXIS)
	{
		if (bBinding >= CONTROLLER_AXES)
			return GetBindPrettyAxesStringArray()[CONTROLLER_AXES];
		return GetBindPrettyAxesStringArray()[bBinding];
	}
	else if (eObject == INPUT_OBJECT_BUTTON)
	{
		if (bBinding >= CONTROLLER_BUTTONS)
			return GetBindPrettyButtonsStringArray()[CONTROLLER_BUTTONS];
		return GetBindPrettyButtonsStringArray()[bBinding];
	}

	return 0;
}

bool TCommandManager::StringToBindTarget(unsigned char* pbBind, unsigned char* pObject, unsigned char device, const char* pszBuf) // FUNCTION: SHH 0x1010f530
{
	int count;
	switch (device)
	{
	case INPUT_DEVICE_KEYBOARD:
		count = GetSizeOfBindKeysStringArray() / sizeof(const char*);
		for (int i = 0; i < count; ++i)
		{
			if (GetBindKeysStringArray()[i] && StrICmp(pszBuf, GetBindKeysStringArray()[i]) == 0)
			{
				*pbBind = static_cast<unsigned char>(i);
				*pObject = INPUT_OBJECT_KEY;
				return true;
			}
		}
		break;
	case INPUT_DEVICE_MOUSE:
	case INPUT_DEVICE_CONTROLLER:
		count = GetSizeOfBindAxesStringArray() / sizeof(const char*);
		for (int i = 0; i < count; ++i)
		{
			if (StrICmp(pszBuf, GetBindAxesStringArray()[i]) == 0)
			{
				*pbBind = static_cast<unsigned char>(i);
				*pObject = INPUT_OBJECT_AXIS;
				return true;
			}
		}
		count = GetSizeOfBindButtonsStringArray() / sizeof(const char*);
		for (int i = 0; i < count; ++i)
		{
			if (StrICmp(pszBuf, GetBindButtonsStringArray()[i]) == 0)
			{
				*pbBind = static_cast<unsigned char>(i);
				*pObject = INPUT_OBJECT_BUTTON;
				return true;
			}
		}
		break;
	}
	return false;
}


































































































































































void TRumbleRamp::Init() // FUNCTION: SHH 0x1010f990 // STUB: SHH360 0x82257ce8
{
	ASSERT(m_ulDuration);
	ASSERT(m_ulSamplePeriod);

	TRumble::Init();

	m_rForceStep = (m_rEnd - m_rStart) / (static_cast<float>(m_ulDuration) / m_ulSamplePeriod);
	m_rForce = m_rStart;
}
bool TCommandManager::StringToInputDevice(unsigned char* pid, const char* pszBuf) // FUNCTION: SHH 0x1010f2d0 // Verify the PC string-table search.
{
	int count = GetSizeOfInpuDevicesStringArray() / sizeof(const char*);
	for (int i = 0; i < count; ++i)
	{
		if (StrICmp(pszBuf, GetInpuDevicesStringArray()[i]) == 0)
		{
			*pid = static_cast<unsigned char>(i);
			return true;
		}
	}
	return false;
}
const char* TCommandManager::InputDeviceToString(unsigned char eDevice) // FUNCTION: SHH 0x1010f330 // Verify the PC input-device bound.
{
	if (eDevice < INPUT_DEVICE_COUNT)
		return GetInpuDevicesStringArray()[eDevice];
	return 0;
}
#ifdef _XBOX
bool TCommandManager::StringToCommand(COMMAND* pcmd, const char* pszBuf) // FUNCTION: SHH360 0x82257878
#else
bool TCommandManager::StringToCommand(unsigned char* pcmd, const char* pszBuf) // FUNCTION: SHH 0x1010f360 // Verify the PC string-table search.
#endif
{
	int count = GetSizeOfInpuCommandsStringArray() / sizeof(const char*);
	for (int i = 0; i < count; ++i)
	{
		if (StrICmp(pszBuf, GetInpuCommandsStringArray()[i]) == 0)
		{
#ifdef _XBOX
			*pcmd = static_cast<COMMAND>(i);
#else
			*pcmd = static_cast<unsigned char>(i);
#endif
			return true;
		}
	}
	return false;
}
const char* TCommandManager::CommandToString(unsigned char cmd) // FUNCTION: SHH 0x1010f3c0 // Verify the two retail bounds checks.
{
	// Retail checks both strict bounds against COMMAND_COUNT, so no command enters this branch.
	if (cmd > COMMAND_COUNT && cmd < COMMAND_COUNT)
		return GetInpuCommandsStringArray()[cmd];
	return 0;
}
const char* TCommandManager::BindTargetToString(unsigned char eObject, unsigned char bBind) // FUNCTION: SHH 0x1010f680 // Verify the switch and per-device bounds.
{
	switch (eObject)
	{
	case INPUT_OBJECT_KEY:
		return GetBindKeysStringArray()[bBind];
	case INPUT_OBJECT_BUTTON:
		if (bBind < CONTROLLER_BUTTONS)
			return GetBindButtonsStringArray()[bBind];
		break;
	case INPUT_OBJECT_AXIS:
		if (bBind < CONTROLLER_AXES)
			return GetBindAxesStringArray()[bBind];
		break;
	}
	return 0;
}






void TRumble::Init() // FUNCTION: SHH 0x1010f6f0 // Verify the motor-scale setter expansion. // FUNCTION: SHH360 0x82257b40
{
	m_rMag = m_rMagnitude;
	m_rForce = m_rMag;
	TEInterface* pInterface = IStandard->base.pIF;
	pInterface->Input()->SetMotorScale(IStandard->base.pIF->pDynamicParams->rumbleScale);
}

bool TRumble::Tick() // FUNCTION: SHH 0x1010f760 // Verify the duration decrement and return paths. // FUNCTION: SHH360 0x82257b70
{
	if (!m_ulDuration)
		return false;

	--m_ulDuration;
	if (!m_ulDuration)
		return false;
	return true;
}

void TRumbleConstant::ComputeForce() // FUNCTION: SHH 0x1010f7a0 // Verify the force assignment. // FUNCTION: SHH360 0x82257ba0
{
	m_rForce = m_rMag;
}

void TRumble::ApplyEnvelope() // FUNCTION: SHH 0x1010f7c0 // Verify the attack and fade interpolation. // FUNCTION: SHH360 0x82257bb0
{
	m_rMag = m_rMagnitude;

	if (m_ulAttackStep < m_ulAttackTime)
	{
#ifdef _XBOX
		m_rMag += (1.0f - static_cast<float>(m_ulAttackStep) / m_ulAttackTime) * (m_rAttackLevel - m_rMagnitude);
#else
		m_rMag += (1.0 - static_cast<float>(m_ulAttackStep) / m_ulAttackTime) * (m_rAttackLevel - m_rMagnitude);
#endif
		++m_ulAttackStep;
	}
	else if (m_ulDuration <= m_ulFadeTime && m_ulFadeStep < m_ulFadeTime)
	{
		++m_ulFadeStep;

		m_rMag += (static_cast<float>(m_ulFadeStep) / m_ulFadeTime) * (m_rFadeLevel - m_rMagnitude);
	}
}

void TRumble::Play() // FUNCTION: SHH 0x1010f8b0 // FUNCTION: SHH360 0x82257c80
{
	float rMotor1 = m_rForce;
	float rMotor2 = m_rForce;



	if (m_rPan > 0.0)
		rMotor1 *= GCORE_REAL(1.0) - m_rPan;
	if (m_rPan < 0.0)
		rMotor2 *= GCORE_REAL(1.0) + m_rPan;

	IEngine()->Input()->SetMotorSpeed(m_device, m_bDevID, rMotor1, rMotor2);
}















void TRumbleRamp::ComputeForce() // FUNCTION: SHH 0x1010fa60 // Verify the clamp branches. // FUNCTION: SHH360 0x82257dd0
{
	++m_ulSampleTick;
	if (m_ulSampleTick >= m_ulSamplePeriod)
	{
		m_rForce += m_rForceStep;


		if (m_rForceStep > 0.0)
		{
			if (m_rForce > m_rEnd)
				m_rForce = m_rEnd;
		}
		else
		{
			if (m_rForce < m_rEnd)
				m_rForce = m_rEnd;
		}

		m_ulSampleTick = 0;
	}
}

TRumbleRecorded::TRumbleRecorded(const char* pName, int index, float time, float fadeUpTime,
	float fadeDownTime, bool bLoop, int rumbleSource, float range) // FUNCTION: SHH 0x1010fb10 // Verify base construction and cleanup. // FUNCTION: SHH360 0x82257e40
{
	m_bLoop = bLoop;
	if (bLoop)
		m_timeToPlay = 1.0e38f;
	else
		m_timeToPlay = time;

	m_name = pName;
	m_range = range;
	m_rumbleSource = rumbleSource;
	m_index = index;
	m_readRight = 0.0f;
	m_readLeft = 0.0f;
	m_timeElapsed = 0.0f;
	m_fadeUpTime = fadeUpTime;
	m_fadeDownTime = fadeDownTime;
}

void TRumbleRecorded::ComputeForce() // FUNCTION: SHH 0x1010fc10 // Verify the recorded effect's no-op force callback. // FUNCTION: SHH360 0x82257ef8
{
}

void TRumbleRecorded::Play() // FUNCTION: SHH 0x1010fc20 // FUNCTION: SHH360 0x82257f00
{
	IEngine()->Input()->SetMotorSpeed(m_device, m_bDevID, m_readLeft, m_readRight);
	if (IStandard->base.pIF->pDynamicParams->logRumble)
	{
		Log(TString("Rumbling: %.2f, %.2f FadeUp: %.2f FadeDown %.2f TimeElapsed: %.2f TimeToPlay: %.2f",
			m_readLeft, m_readRight, m_fadeUpTime, m_fadeDownTime, m_timeElapsed, m_timeToPlay));
	}
}

bool TRumbleRecorded::Tick() // FUNCTION: SHH 0x1010fd90 // FUNCTION: SHH360 0x822598f0
{
	m_timeElapsed += TTickTime::m_tickTime;
	bool bReturn = static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->Read(m_index, m_timeElapsed, m_timeToPlay, m_readLeft, m_readRight);

	float percent = 1.0f;
	if (m_timeElapsed < m_fadeUpTime)
		percent = m_timeElapsed / m_fadeUpTime;
	if (m_timeElapsed > m_timeToPlay - m_fadeDownTime)
		percent = 1.0f - (m_timeToPlay - m_timeElapsed) / m_fadeDownTime;
	percent = MClamp(percent, 0.0f, 1.0f);

	if (m_rumbleSource != 0 && m_range > 0.0f)
	{
		IObject* pRumbleSource = TGO::GetObject(m_rumbleSource, false);
		if (pRumbleSource && TGO::GetPlayer())
		{
			float playerRange = (TGO::GetPlayer()->Mtx_GetPosition() - pRumbleSource->Mtx_GetPosition()).Length();
			if (playerRange > m_range)
				percent = 0.0f;
			else if (playerRange > m_range * 0.5f)
			{
				float r = m_range - m_range * 0.5f;
				float d = playerRange - m_range * 0.5f;
				float factor = d / r;
				percent *= 1.0f - factor;
			}
			if (IStandard->base.pIF->pDynamicParams->logRumble)
			{
				Log(TString("Percent: %.2f Player Range: %.2f RumbleRange %.2f", percent, playerRange, m_range));
			}
		}
		else
		{
			m_rumbleSource = 0;
		}
	}

	m_readLeft *= percent;
	m_readRight *= percent;
	m_rForce = MathMax(m_readLeft, m_readRight);
	return bReturn;
}















































void TRumblePeriodic::Init() // FUNCTION: SHH 0x10110350 // Verify the period fallback. // FUNCTION: SHH360 0x82258010
{

	TRumble::Init();
	if (!m_ulPeriod) m_ulPeriod = m_ulDuration;
}
bool TRumblePeriodic::Tick() // FUNCTION: SHH 0x10110380 // Verify phase conversion and return paths. // FUNCTION: SHH360 0x82258050
{
	if (TRumble::Tick())
	{
		++m_ulPeriodStep;
		if (m_ulPeriodStep >= m_ulPeriod)
			m_ulPeriodStep = 0;
#ifdef _XBOX
		m_rAngle = (static_cast<float>(m_ulPeriodStep) / m_ulPeriod) * 360.0f;
#else
		m_rAngle = (static_cast<float>(m_ulPeriodStep) / m_ulPeriod) * 360.0;
#endif
		return true;
	}
	return false;
}

void TRumbleSquare::ComputeForce() // FUNCTION: SHH 0x10110400 // Verify the half-period comparison. // FUNCTION: SHH360 0x822580f0
{
	m_rForce = m_rAngle < 180.0 ? m_rMag : 0.0f;
}

void TRumbleTriangle::ComputeForce() // FUNCTION: SHH 0x10110450 // FUNCTION: SHH360 0x82258120
{

#ifdef _XBOX
	float rHalf = m_rMag / 2.0f;
	float rFraction = m_rAngle / 90.0f;
#else
	float rHalf = m_rMag / 2.0;
	float rFraction = m_rAngle / 90.0;
#endif
	unsigned int lSector = static_cast<unsigned int>(rFraction);
	rFraction -= lSector;

	switch (lSector)
	{
	case 0:
		m_rForce = m_rMag - rFraction * rHalf;
		break;
	case 1:
		m_rForce = rHalf - rFraction * rHalf;
		break;
	case 2:
		m_rForce = rFraction * rHalf;
		break;
	case 3:
		m_rForce = rHalf + rFraction * rHalf;
		break;
	}
}

void TRumbleSawToothUp::ComputeForce() // FUNCTION: SHH 0x10110580 // Verify the rising phase expression. // FUNCTION: SHH360 0x822581c8
{
	m_rForce = (static_cast<float>(m_ulPeriodStep) / m_ulPeriod) * m_rMag;
}

void TRumbleSawToothDown::ComputeForce() // FUNCTION: SHH 0x101105d0 // Verify the falling phase expression. // FUNCTION: SHH360 0x82258208
{

	m_rForce = m_rMag - (static_cast<float>(m_ulPeriodStep) / m_ulPeriod) * m_rMag;
}
void TRumbleSine::ComputeForce() // FUNCTION: SHH 0x10110620 // FUNCTION: SHH360 0x82258248
{
#ifdef _XBOX
	float rHalf = m_rMag / 2.0f;
	float rFraction = m_rAngle / 90.0f;
#else
	float rHalf = m_rMag / 2.0;
	float rFraction = m_rAngle / 90.0;
#endif
	unsigned int lSector = static_cast<unsigned int>(rFraction);
	rFraction -= lSector;
	// The original approximates the wave with four linear segments.
	switch (lSector)
	{
	case 0:
		m_rForce = rHalf + rFraction * rHalf;
		break;
	case 1:
		m_rForce = m_rMag - rFraction * rHalf;
		break;
	case 2:
		m_rForce = rHalf - rFraction * rHalf;
		break;
	case 3:
		m_rForce = rFraction * rHalf;
		break;
	}
}
void TCommandManager::SetSaturationZone(float SaturationZone) // FUNCTION: SHH 0x10110750 // Verify input accessor expansion and the guarded setter. // FUNCTION: SHH360 0x8225b630
{
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
#ifdef _XBOX
		if (m_InputStream[i] && m_InputStream[i]->m_device != INPUT_DEVICE_INVALID && m_InputStream[i]->m_bDevID != 0xFF)
#else
		if (m_InputStream[i] && m_InputStream[i]->m_device < INPUT_DEVICE_COUNT && m_InputStream[i]->m_bDevID != 0xFF)
#endif
		{
			TInputDevice* pDevice = IEngine()->Input()->GetDevice(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID);
			if (pDevice)
				pDevice->SetSaturationZone(SaturationZone);
		}
	}
}
void TCommandManager::SetDeadZone(float DeadZone) // FUNCTION: SHH 0x10110830 // Verify input accessor expansion and the guarded setter. // FUNCTION: SHH360 0x8225b6e8
{
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
#ifdef _XBOX
		if (m_InputStream[i] && m_InputStream[i]->m_device != INPUT_DEVICE_INVALID && m_InputStream[i]->m_bDevID != 0xFF)
#else
		if (m_InputStream[i] && m_InputStream[i]->m_device < INPUT_DEVICE_COUNT && m_InputStream[i]->m_bDevID != 0xFF)
#endif
		{
			TInputDevice* pDevice = IEngine()->Input()->GetDevice(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID);
			if (pDevice)
				pDevice->SetDeadZone(DeadZone);
		}
	}
}
void TCommandManager::SetSaturationZone(void* pFloat) // FUNCTION: SHH 0x10110910 // FUNCTION: SHH360 0x8225b7a0
{
	if (!pFloat)
	{
		return;
	}
	float SaturationZone = *static_cast<float*>(pFloat);
	static_cast<TCommandManager*>(GetSingleton())->SetSaturationZone(SaturationZone);
}
void TCommandManager::SetDeadZone(void* pFloat) // FUNCTION: SHH 0x10110940 // FUNCTION: SHH360 0x8225b7e0
{
	if (!pFloat)
	{
		return;
	}
	float DeadZone = *static_cast<float*>(pFloat);
	static_cast<TCommandManager*>(GetSingleton())->SetDeadZone(DeadZone);
}


INSTANCE_IMPLEMENT(IToggleCharacterInputDisable, IEntity) // FUNCTION: SHH 0x10110970 // FUNCTION: SHH 0x10110980 // FUNCTION: SHH 0x10110990 // FUNCTION: SHH 0x101109a0 // FUNCTION: SHH 0x101109b0 // FUNCTION: SHH360 0x822582f8 // FUNCTION: SHH360 0x82258308 // FUNCTION: SHH360 0x82258318 // FUNCTION: SHH360 0x82258320 // FUNCTION: SHH360 0x82258330


// IToggleCharacterInputDisable::IToggleCharacterInputDisable
IToggleCharacterInputDisable::IToggleCharacterInputDisable() // FUNCTION: SHH 0x101109f0 // FUNCTION: SHH360 0x82259b30
{
	m_bUsePlayerAsTarget = false;
	m_bLockInput = true;
}
bool IToggleCharacterInputDisable::Init() // FUNCTION: SHH 0x10110a40 // FUNCTION: SHH360 0x8225a2e8
{
	if (!Parent::Init())
		return false;

	if (m_bUsePlayerAsTarget)
		m_pTarget = TGO::GetPlayer();

	return true;
}

void IToggleCharacterInputDisable::Trigger() // FUNCTION: SHH 0x10110ac0 // FUNCTION: SHH360 0x8225ce38
{
	Parent::Trigger();
	ToggleCharacterInput();
}

void IToggleCharacterInputDisable::ToggleCharacterInput() // FUNCTION: SHH 0x10110ae0 // FUNCTION: SHH360 0x8225b870
{
	if (m_pTarget.GetPtr() == 0)
	{
		Warning(WARNING_LevelDesign, TString("%s not linked to a valid target.", m_instanceName.ToCharPtr()));
		return;
	}

	ICharacter* pCharacter = static_cast<ICharacter*>(m_pTarget.GetPtr());

	if (!pCharacter)
	{
		Warning(WARNING_LevelDesign, TString("%s not linked to an ICharacter.", m_instanceName.ToCharPtr()));
		return;
	}


	TInputStreamId stream = static_cast<TInputStreamId>(pCharacter->inputId);
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(stream, m_bLockInput, true);

	if (m_bLockInput)
		m_bLockInput = false;
	else
		m_bLockInput = true;
}
// IToggleCharacterInputDisable::Prop_Serialize
void IToggleCharacterInputDisable::Prop_Serialize() // FUNCTION: SHH 0x10110ce0 // FUNCTION: SHH360 0x8225f7a0
{
	Parent::Prop_Serialize();

	TProperty* pProp = 0;
	pProp = GetScriptDef()->Prop_AddBool("Lock Input", m_bLockInput, 0);
	pProp->SetHelpText("Will the first trigger to this entity lock the character's input.  After the first trigger it will function like an on/off toggle.");

	pProp = GetScriptDef()->Prop_AddInstPtr("Target", m_pTarget, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("The target who's input we're going to toggle. If using the player, ignore this property and set 'Use Player' property to true.");

	pProp = GetScriptDef()->Prop_AddBool("Use Player as Target", m_bUsePlayerAsTarget, 0);
	pProp->SetHelpText("Should the player be the target of this toggle.");

}

void IToggleCharacterInputDisable::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10110dc0 // FUNCTION: SHH360 0x82258360
{
#ifndef _XBOX
	IEntity::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataLink(this, m_pTarget, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
#endif
}
// IToggleCharacterInputDisable::SlayEd_QueryDrawSpriteID
const char* IToggleCharacterInputDisable::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10110f20 // FUNCTION: SHH360 0x82258368
{
	return "toggleinput";
}


#include "StdDynArray.hpp"
#include "IInstance.h"
#include "IInstancePtr.hpp"
#include "ICharacter.h"
#include "StdRTTI.h"

struct TInstRenderData;
struct TRumble;
struct TRTTI;
struct TTypeInfoPrim;
struct TInputDevice;

// FUNCTION: SHH 0x10114700 ?Add@?$TArray@PAUTInstRenderData@@@@QAEHABQAUTInstRenderData@@@Z
// FUNCTION: SHH 0x10114860 ??1?$IInstancePtr@UIInstance@@@@QAE@XZ
// FUNCTION: SHH 0x10114c70 ??0?$TArray@PAUTRumble@@@@QAE@XZ // FUNCTION: SHH360 0x822588c8
// FUNCTION: SHH 0x10114cf0 ??1?$TArray@PAUTRumble@@@@UAE@XZ // FUNCTION: SHH360 0x8225bbd0
// FUNCTION: SHH 0x10114de0 ?OnHeapSwitch@?$TArray@PAUTRumble@@@@UAEXXZ // FUNCTION: SHH360 0x82258920
// FUNCTION: SHH 0x10114e20 ?OnHeapReset@?$TArray@PAUTRumble@@@@UAEXXZ // FUNCTION: SHH360 0x8225bc48
// FUNCTION: SHH 0x10114ee0 ?Add@?$TArray@PAUTRumble@@@@QAEHABQAUTRumble@@@Z // FUNCTION: SHH360 0x8225d9f8
// FUNCTION: SHH 0x10115040 ?Remove@?$TArray@PAUTRumble@@@@QAE_NH@Z // FUNCTION: SHH360 0x8225cf68
// FUNCTION: SHH 0x101150b0 ?Sort@?$TArray@PAUTRumble@@@@QAEXP6AHPBQAUTRumble@@0@Z@Z // FUNCTION: SHH360 0x8225a500
// FUNCTION: SHH 0x10115510 ??$rtti_cast@UICharacter@@@@YAPAUICharacter@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x8225a538
// FUNCTION: SHH 0x10115580 ??$ClearAndDelete@U?$TArray@PAUTRumble@@@@@@YAXAAU?$TArray@PAUTRumble@@@@@Z // Verify the nonvirtual TRumble destructor recovered from the retail loop. // FUNCTION: SHH360 0x8225cfc8
// FUNCTION: SHH 0x10115720 ??1?$TArray@UTTypeInfoPrim@@@@UAE@XZ // FUNCTION: SHH360 0x8225ba10
// FUNCTION: SHH 0x10115830 ?OnHeapSwitch@?$TArray@UTTypeInfoPrim@@@@UAEXXZ // FUNCTION: SHH360 0x82258a68
// FUNCTION: SHH 0x10115870 ?OnHeapReset@?$TArray@UTTypeInfoPrim@@@@UAEXXZ // FUNCTION: SHH360 0x8225ba88
// FUNCTION: SHH 0x10115950 ?Add@?$TArray@UTTypeInfoPrim@@@@QAEHABUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x8225eb28
// FUNCTION: SHH 0x10115b00 ??_E?$TArray@UTTypeInfoPrim@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8225bd90
// FUNCTION: SHH 0x10115b80 ??_G?$TArray@PAUTRumble@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8225be30
// FUNCTION: SHH 0x10115c00 ??0?$TArray@UTTypeInfoPrim@@@@QAE@XZ // FUNCTION: SHH360 0x82258a10
// FUNCTION: SHH 0x10115c80 ?Expand@?$TArray@UTTypeInfoPrim@@@@AAEXH@Z // FUNCTION: SHH360 0x8225dad8
// FUNCTION: SHH 0x10115d20 ?MoveToNewBuffer@?$TArray@UTTypeInfoPrim@@@@AAEXXZ // FUNCTION: SHH360 0x8225d110
// FUNCTION: SHH 0x10115da0 ?Expand@?$TArray@PAUTInstRenderData@@@@AAEXH@Z
// FUNCTION: SHH 0x10115e40 ?MoveToNewBuffer@?$TArray@PAUTInstRenderData@@@@AAEXXZ
// FUNCTION: SHH 0x10115fe0 ?At@?$TArray@PAUTInputDevice@@@@QAEAAPAUTInputDevice@@H@Z // FUNCTION: SHH360 0x82258b18
// FUNCTION: SHH 0x10116340 ?Clear@?$TArray@PAUTRumble@@@@QAEXXZ // FUNCTION: SHH360 0x8225bed0
// FUNCTION: SHH 0x101163c0 ?At@?$TArray@PAUTRumble@@@@QAEAAPAUTRumble@@H@Z // FUNCTION: SHH360 0x82258c50
// FUNCTION: SHH 0x101164b0 ?Erase@?$TArray@PAUTRumble@@@@QAEXPAPAUTRumble@@0@Z // FUNCTION: SHH360 0x8225bf18
// FUNCTION: SHH 0x10116590 ?Sort@?$TArray@PAUTRumble@@@@QAEXHHP6AHPBQAUTRumble@@0@Z@Z // FUNCTION: SHH360 0x82258cd8
// FUNCTION: SHH 0x101166a0 ?Expand@?$TArray@PAUTRumble@@@@AAEXH@Z // FUNCTION: SHH360 0x8225d230
// FUNCTION: SHH 0x10116740 ?MoveToNewBuffer@?$TArray@PAUTRumble@@@@AAEXXZ // FUNCTION: SHH360 0x8225bfc0
// FUNCTION: SHH 0x10116a70 ?SetAllocLength@?$TArray@UTTypeInfoPrim@@@@QAEXH@Z // FUNCTION: SHH360 0x8225d388
// FUNCTION: SHH 0x10116bd0 ?Allocate@?$TArray@UTTypeInfoPrim@@@@CAPAUTTypeInfoPrim@@H@Z // FUNCTION: SHH360 0x82258e38
// FUNCTION: SHH 0x10116ce0 ?SetAllocLength@?$TArray@PAUTInstRenderData@@@@QAEXH@Z
// FUNCTION: SHH 0x10116e90 ?Allocate@?$TArray@PAUTInstRenderData@@@@CAPAPAUTInstRenderData@@H@Z
// FUNCTION: SHH 0x10117160 ?SetAllocLength@?$TArray@PAUTRumble@@@@QAEXH@Z // FUNCTION: SHH360 0x8225c0f0
// FUNCTION: SHH 0x10117310 ?Allocate@?$TArray@PAUTRumble@@@@CAPAPAUTRumble@@H@Z // FUNCTION: SHH360 0x82258ea0
// FUNCTION: SHH 0x10117600 ?Erase@?$TArray@UTTypeInfoPrim@@@@QAEXPAUTTypeInfoPrim@@0@Z // FUNCTION: SHH360 0x8225a608
// FUNCTION: SHH 0x101177d0 ?Erase@?$TArray@PAUTInstRenderData@@@@QAEXPAPAUTInstRenderData@@0@Z

template int TArray<TInstRenderData*>::Add(TInstRenderData* const&);
template IInstancePtr<IInstance>::~IInstancePtr();
template void ClearAndDelete<TArray<TRumble*> >(TArray<TRumble*>&);
template TArray<TRumble*>::TArray();
template TArray<TRumble*>::~TArray();
template void TArray<TRumble*>::OnHeapSwitch();
template void TArray<TRumble*>::OnHeapReset();
template int TArray<TRumble*>::Add(TRumble* const&);
template bool TArray<TRumble*>::Remove(int);
template void TArray<TRumble*>::Sort(int (__cdecl*)(TRumble* const*, TRumble* const*));
template ICharacter* rtti_cast<ICharacter>(TRTTI*);
template TArray<TTypeInfoPrim>::~TArray();
template void TArray<TTypeInfoPrim>::OnHeapSwitch();
template void TArray<TTypeInfoPrim>::OnHeapReset();
template int TArray<TTypeInfoPrim>::Add(TTypeInfoPrim const&);
template TArray<TTypeInfoPrim>::TArray();
template void TArray<TTypeInfoPrim>::Expand(int);
template void TArray<TTypeInfoPrim>::MoveToNewBuffer();
template void TArray<TInstRenderData*>::Expand(int);
template void TArray<TInstRenderData*>::MoveToNewBuffer();
template TInputDevice*& TArray<TInputDevice*>::At(int);
template void TArray<TRumble*>::Clear();
template TRumble*& TArray<TRumble*>::At(int);
template void TArray<TRumble*>::Erase(TRumble**, TRumble**);
template void TArray<TRumble*>::Sort(int, int, int (__cdecl*)(TRumble* const*, TRumble* const*));
template void TArray<TRumble*>::Expand(int);
template void TArray<TRumble*>::MoveToNewBuffer();
template void TArray<TTypeInfoPrim>::SetAllocLength(int);
template TTypeInfoPrim* TArray<TTypeInfoPrim>::Allocate(int);
template void TArray<TInstRenderData*>::SetAllocLength(int);
template TInstRenderData** TArray<TInstRenderData*>::Allocate(int);
template void TArray<TRumble*>::SetAllocLength(int);
template TRumble** TArray<TRumble*>::Allocate(int);
template void TArray<TTypeInfoPrim>::Erase(TTypeInfoPrim*, TTypeInfoPrim*);
template void TArray<TInstRenderData*>::Erase(TInstRenderData**, TInstRenderData**);

// FUNCTION: SHH 0x10114870 ??0?$TArray@UTCommandBinding@@@@QAE@XZ // FUNCTION: SHH360 0x82258820
template TArray<TCommandBinding>::TArray();
// FUNCTION: SHH 0x101148f0 ??1?$TArray@UTCommandBinding@@@@UAE@XZ // FUNCTION: SHH360 0x8225baf0
template TArray<TCommandBinding>::~TArray();
// FUNCTION: SHH 0x10114a00 ?OnHeapSwitch@?$TArray@UTCommandBinding@@@@UAEXXZ // FUNCTION: SHH360 0x82258878
template void TArray<TCommandBinding>::OnHeapSwitch();
// FUNCTION: SHH 0x10114a40 ?OnHeapReset@?$TArray@UTCommandBinding@@@@UAEXXZ // FUNCTION: SHH360 0x8225bb68
template void TArray<TCommandBinding>::OnHeapReset();
// FUNCTION: SHH 0x10114b20 ?Add@?$TArray@UTCommandBinding@@@@QAEHABUTCommandBinding@@@Z // FUNCTION: SHH360 0x8225ebe8
template int TArray<TCommandBinding>::Add(TCommandBinding const&);
// FUNCTION: SHH 0x101150e0 ??0?$TArray@UTCommandConfigRecord@@@@QAE@XZ // FUNCTION: SHH360 0x82258948
template TArray<TCommandConfigRecord>::TArray();
// FUNCTION: SHH 0x10115160 ??1?$TArray@UTCommandConfigRecord@@@@UAE@XZ // FUNCTION: SHH360 0x8225bcb0
template TArray<TCommandConfigRecord>::~TArray();
// FUNCTION: SHH 0x10115270 ?OnHeapSwitch@?$TArray@UTCommandConfigRecord@@@@UAEXXZ // FUNCTION: SHH360 0x822589a0
template void TArray<TCommandConfigRecord>::OnHeapSwitch();
// FUNCTION: SHH 0x101152b0 ?OnHeapReset@?$TArray@UTCommandConfigRecord@@@@UAEXXZ // FUNCTION: SHH360 0x8225bd28
template void TArray<TCommandConfigRecord>::OnHeapReset();
// FUNCTION: SHH 0x10115390 ?Add@?$TArray@UTCommandConfigRecord@@@@QAEHABUTCommandConfigRecord@@@Z // FUNCTION: SHH360 0x8225ecc0
template int TArray<TCommandConfigRecord>::Add(TCommandConfigRecord const&);
// FUNCTION: SHH 0x10115b40 ??_G?$TArray@UTCommandBinding@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8225bde0
// FUNCTION: SHH 0x10115bc0 ??_G?$TArray@UTCommandConfigRecord@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8225be80
// FUNCTION: SHH 0x10115ef0 ?At@?$TArray@UTInputData@@@@QAEAAUTInputData@@H@Z // Verify the PC input-record stride and assertion. // FUNCTION: SHH360 0x82258a90
template TInputData& TArray<TInputData>::At(int);
// FUNCTION: SHH 0x101160d0 ?At@?$TArray@UTCommandBinding@@@@QAEAAUTCommandBinding@@H@Z // FUNCTION: SHH360 0x82258ba0
template TCommandBinding& TArray<TCommandBinding>::At(int);
// FUNCTION: SHH 0x101161c0 ?Expand@?$TArray@UTCommandBinding@@@@AAEXH@Z // FUNCTION: SHH360 0x8225db80
template void TArray<TCommandBinding>::Expand(int);
// FUNCTION: SHH 0x10116260 ?MoveToNewBuffer@?$TArray@UTCommandBinding@@@@AAEXXZ // FUNCTION: SHH360 0x8225d1a0
template void TArray<TCommandBinding>::MoveToNewBuffer();
// FUNCTION: SHH 0x101167f0 ?At@?$TArray@UTCommandConfigRecord@@@@QBEABUTCommandConfigRecord@@H@Z // FUNCTION: SHH360 0x82258da8
template TCommandConfigRecord const& TArray<TCommandConfigRecord>::At(int)const ;
// FUNCTION: SHH 0x101168e0 ?Expand@?$TArray@UTCommandConfigRecord@@@@AAEXH@Z // FUNCTION: SHH360 0x8225dc28
template void TArray<TCommandConfigRecord>::Expand(int);
// FUNCTION: SHH 0x10116980 ?MoveToNewBuffer@?$TArray@UTCommandConfigRecord@@@@AAEXXZ // FUNCTION: SHH360 0x8225d2d8
template void TArray<TCommandConfigRecord>::MoveToNewBuffer();
// FUNCTION: SHH 0x10116ee0 ?SetAllocLength@?$TArray@UTCommandBinding@@@@QAEXH@Z // FUNCTION: SHH360 0x8225d4b8
template void TArray<TCommandBinding>::SetAllocLength(int);
// FUNCTION: SHH 0x10117110 ?Allocate@?$TArray@UTCommandBinding@@@@CAPAUTCommandBinding@@H@Z // FUNCTION: SHH360 0x82258e68
template TCommandBinding* TArray<TCommandBinding>::Allocate(int);
// FUNCTION: SHH 0x10117360 ?SetAllocLength@?$TArray@UTCommandConfigRecord@@@@QAEXH@Z // FUNCTION: SHH360 0x8225d5d0
template void TArray<TCommandConfigRecord>::SetAllocLength(int);
// FUNCTION: SHH 0x101175b0 ?Allocate@?$TArray@UTCommandConfigRecord@@@@CAPAUTCommandConfigRecord@@H@Z // FUNCTION: SHH360 0x82258ed0
template TCommandConfigRecord* TArray<TCommandConfigRecord>::Allocate(int);
// FUNCTION: SHH 0x101178b0 ?Erase@?$TArray@UTCommandBinding@@@@QAEXPAUTCommandBinding@@0@Z // STUB: SHH360 0x8225a700
template void TArray<TCommandBinding>::Erase(TCommandBinding*, TCommandBinding*);
// FUNCTION: SHH 0x101179c0 ?Erase@?$TArray@UTCommandConfigRecord@@@@QAEXPAUTCommandConfigRecord@@0@Z // FUNCTION: SHH360 0x8225a8b0
template void TArray<TCommandConfigRecord>::Erase(TCommandConfigRecord*, TCommandConfigRecord*);


// FUNCTION: SHH 0x10114130 ??1TRumble@@QAE@XZ // Verify the implicit rumble destructor emitted by the derived effects. // FUNCTION: SHH360 0x82256710

// FUNCTION: SHH 0x101141a0 ?GetTypeInfo@IToggleCharacterInputDisable@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8225a1e0
// FUNCTION: SHH 0x101141d0 ?IsTypeOf@IToggleCharacterInputDisable@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x8225a218
// FUNCTION: SHH 0x101142e0 ?GetParentTypeInfo@IToggleCharacterInputDisable@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8225a2a8
// FUNCTION: SHH 0x10114310 ?GetTypeName@IToggleCharacterInputDisable@@UAEPBDXZ // FUNCTION: SHH360 0x82259d90
// FUNCTION: SHH 0x10114330 ?IsEditorType@IToggleCharacterInputDisable@@UBE_NXZ // FUNCTION: SHH360 0x82259da0
// FUNCTION: SHH 0x10114340 ??_EIToggleCharacterInputDisable@@UAEPAXI@Z // FUNCTION: SHH360 0x8225b820
// FUNCTION: SHH 0x10115660 ??$Prop_AddInstPtr@UIObject@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIObject@@@@G@Z // FUNCTION: SHH360 0x8225edd0
// FUNCTION: SHH 0x10117fe0 ?CreateInstance@?$TScriptDefTemplate@UIToggleCharacterInputDisable@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82258628
// FUNCTION: SHH 0x10118160 ?GetTypeInfo@?$TScriptDefTemplate@UIToggleCharacterInputDisable@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8225a390
// FUNCTION: SHH 0x10118190 ?CreateDefaultInstance@?$TScriptDefTemplate@UIToggleCharacterInputDisable@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x8225a3c8
// FUNCTION: SHH 0x10118330 ??_G?$TScriptDefTemplate@UIToggleCharacterInputDisable@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82258750

// FUNCTION: SHH 0x10113580 ?GetTypeInfo@TCommandManager@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8225c598
// FUNCTION: SHH 0x101135b0 ?IsTypeOf@TCommandManager@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x8225c5d0
// FUNCTION: SHH 0x10113850 ?GetParentTypeInfo@TCommandManager@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8225c660
// FUNCTION: SHH 0x10113880 ?GetTypeName@TCommandManager@@UAEPBDXZ // FUNCTION: SHH360 0x8225c580
// FUNCTION: SHH 0x101138a0 ?IsEditorType@TCommandManager@@UBE_NXZ // FUNCTION: SHH360 0x8225c590
// FUNCTION: SHH 0x101138b0 ??_ETCommandManager@@UAEPAXI@Z // FUNCTION: SHH360 0x8225ee78
// FUNCTION: SHH 0x10117c40 ?CreateInstance@?$TScriptDefTemplate@UTCommandManager@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x822584f8
// FUNCTION: SHH 0x10117dc0 ?GetTypeInfo@?$TScriptDefTemplate@UTCommandManager@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8225a358
// FUNCTION: SHH 0x10117df0 ?CreateDefaultInstance@?$TScriptDefTemplate@UTCommandManager@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x8225ce70
// FUNCTION: SHH 0x10117f90 ??_E?$TScriptDefTemplate@UTCommandManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82258700

// Inherited inline virtuals and helpers owned by CommandManager.obj:


















































// FUNCTION: SHH 0x10113630 ?IsTypeOf@IObject@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x8225a088
// FUNCTION: SHH 0x101136b0 ?IsTypeOf@IInstance@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82259ff8
// FUNCTION: SHH 0x10113730 ?IsTypeOf@TPropertyHandler@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82259f30
// FUNCTION: SHH 0x101137b0 ?IsTypeOf@TDataInterface@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82259e60
// FUNCTION: SHH 0x10113bf0 ??0TCommandFrame@@QAE@XZ // FUNCTION: SHH360 0x82259188




// FUNCTION: SHH 0x10114260 ?IsTypeOf@IEntity@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x8225a150
// FUNCTION: SHH 0x101145c0 ?IsTypeOf@TInstRenderData@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10116c20 ??$UninitializedCopy@PAUTTypeInfoPrim@@PAU1@@opt@@YAXPAUTTypeInfoPrim@@00@Z // FUNCTION: SHH360 0x8225c050
// FUNCTION: SHH 0x10117710 ??$Move@PAUTTypeInfoPrim@@PAU1@@opt@@YAXPAUTTypeInfoPrim@@00@Z // FUNCTION: SHH360 0x8225c258


// FUNCTION: SHH 0x101146b0 ??_GTInstRenderDataLink@@UAEPAXI@Z

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82256248 ?MATan@@YAMMM@Z
// FUNCTION: SHH360 0x822562c0 ?Get_Matrix3@TMatrix4@@QBAPBUTMatrix3@@XZ
// FUNCTION: SHH360 0x82256380 ?Input@TEInterface@@QAAPAUTIF_Input@@XZ
// FUNCTION: SHH360 0x82256388 ?GetRTTIName@IObject@@SAPBDXZ
// FUNCTION: SHH360 0x82256398 ?Mtx_GetPosition@IObject@@QBAABUTVector@@XZ
// STUB: SHH360 0x822563a0 ?MapChar@TInputData@@SAME@Z
// FUNCTION: SHH360 0x82256618 ?IsKeyDown@TInputData@@QBA_NE@Z
// FUNCTION: SHH360 0x82256648 ?SetDeadZone@TInputDevice@@QAAXM@Z
// FUNCTION: SHH360 0x82256650 ?SetSaturationZone@TInputDevice@@QAAXM@Z
// FUNCTION: SHH360 0x82256658 ?SetMotorScale@TIF_Input@@QAAXM@Z
// FUNCTION: SHH360 0x82256700 ?GetForce@TRumble@@QAAMXZ
// FUNCTION: SHH360 0x82256898 ?GetRTTIName@ICharacter@@SAPBDXZ
// FUNCTION: SHH360 0x822568a8 ??1?$TScriptDefTemplate@UTCommandManager@@@@UAA@XZ
// FUNCTION: SHH360 0x82256960 ??_GTRumble@@QAAPAXI@Z
// FUNCTION: SHH360 0x822582f0 ??1?$TScriptDefTemplate@UIToggleCharacterInputDisable@@@@UAA@XZ
// FUNCTION: SHH360 0x82258378 ??0?$TScriptDefTemplate@UTCommandManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x822583c0 ?IsDefaultTemplateProperty@TPropertySystem@@UBA_NPBUTProperty@@@Z
// FUNCTION: SHH360 0x822583c8 ?Prop_AddGrpEnd@TPropertySystem@@UAAXXZ
// FUNCTION: SHH360 0x822584e8 ?GetRTTIName@TCommandManager@@SAPBDXZ
// FUNCTION: SHH360 0x822585d0 ??0?$TScriptDefTemplate@UIToggleCharacterInputDisable@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82258618 ?GetRTTIName@IToggleCharacterInputDisable@@SAPBDXZ
// FUNCTION: SHH360 0x822587a0 ??0?$IInstancePtr@UIObject@@@@QAA@XZ
// FUNCTION: SHH360 0x822587b0 ??1?$IInstancePtr@UIObject@@@@QAA@XZ
// FUNCTION: SHH360 0x822587b8 ??4?$IInstancePtr@UIObject@@@@QAAAAU0@PAUIObject@@@Z
// FUNCTION: SHH360 0x82258810 ?GetPtr@?$IInstancePtr@UIObject@@@@QBAPAUIObject@@XZ
// FUNCTION: SHH360 0x82258818 ?Length@?$TArray@PAUTInputDevice@@@@QBAHXZ
// FUNCTION: SHH360 0x82258898 ?Length@?$TArray@UTCommandBinding@@@@QBAHXZ
// FUNCTION: SHH360 0x822588a0 ?Begin@?$TArray@UTCommandBinding@@@@QAAPAUTCommandBinding@@XZ
// FUNCTION: SHH360 0x822588a8 ?End@?$TArray@UTCommandBinding@@@@QAAPAUTCommandBinding@@XZ
// FUNCTION: SHH360 0x82258940 ?Length@?$TArray@PAUTRumble@@@@QBAHXZ
// FUNCTION: SHH360 0x822589c0 ?Length@?$TArray@UTCommandConfigRecord@@@@QBAHXZ
// FUNCTION: SHH360 0x822589d0 ?IsPtrType@?$type_utils@UTTypeInfoPrim@@@@SA_NXZ
// FUNCTION: SHH360 0x822589d8 ?IsInGlobalHeap@?$type_utils@UTTypeInfoPrim@@@@SA_NABUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x822589e0 ?IsPtrType@?$type_utils@UTCommandBinding@@@@SA_NXZ
// FUNCTION: SHH360 0x822589e8 ?IsInGlobalHeap@?$type_utils@UTCommandBinding@@@@SA_NABUTCommandBinding@@@Z
// FUNCTION: SHH360 0x822589f0 ?IsPtrType@?$type_utils@PAUTRumble@@@@SA_NXZ
// FUNCTION: SHH360 0x822589f8 ?IsInGlobalHeap@?$type_utils@PAUTRumble@@@@SA_NPBUTRumble@@@Z
// FUNCTION: SHH360 0x82258a00 ?IsPtrType@?$type_utils@UTCommandConfigRecord@@@@SA_NXZ
// FUNCTION: SHH360 0x82258a08 ?IsInGlobalHeap@?$type_utils@UTCommandConfigRecord@@@@SA_NABUTCommandConfigRecord@@@Z
// FUNCTION: SHH360 0x82258a88 ?Begin@?$TArray@UTTypeInfoPrim@@@@QAAPAUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82258c30 ?Begin@?$TArray@PAUTRumble@@@@QAAPAPAUTRumble@@XZ
// FUNCTION: SHH360 0x82258c38 ?End@?$TArray@PAUTRumble@@@@QAAPAPAUTRumble@@XZ
// FUNCTION: SHH360 0x82258d88 ?Begin@?$TArray@UTCommandConfigRecord@@@@QAAPAUTCommandConfigRecord@@XZ
// FUNCTION: SHH360 0x82258d90 ?End@?$TArray@UTCommandConfigRecord@@@@QAAPAUTCommandConfigRecord@@XZ
// FUNCTION: SHH360 0x82258e30 ?Length@?$TArray@UTTypeInfoPrim@@@@QBAHXZ
// FUNCTION: SHH360 0x82258e60 ??$DestroyOpt@PAUTTypeInfoPrim@@@detail@opt@@YAXPAUTTypeInfoPrim@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82258e98 ??$DestroyOpt@PAUTCommandBinding@@@detail@opt@@YAXPAUTCommandBinding@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82258ec8 ??$DestroyOpt@PAPAUTRumble@@@detail@opt@@YAXPAPAUTRumble@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82258ef8 ??$DestroyOpt@PAUTCommandConfigRecord@@@detail@opt@@YAXPAUTCommandConfigRecord@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82258f00 ??$UninitializedCopyOpt@PAPAUTRumble@@PAPAU1@@detail@opt@@YAXPAPAUTRumble@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82258fa8 ??$placement_new@UTTypeInfoPrim@@U1@@@YAPAUTTypeInfoPrim@@PAXABU0@@Z
// FUNCTION: SHH360 0x82258fc0 ??$placement_new@UTCommandBinding@@U1@@@YAPAUTCommandBinding@@PAXABU0@@Z
// FUNCTION: SHH360 0x82259018 ??$MoveOpt@PAUTRumble@@@detail@opt@@YAXPAPAUTRumble@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82259038 ??$placement_new@UTCommandConfigRecord@@U1@@@YAPAUTCommandConfigRecord@@PAXABU0@@Z
// FUNCTION: SHH360 0x82259070 ??GTVector@@QBA?AU0@ABU0@@Z
// FUNCTION: SHH360 0x822590a8 ?GetRTTI@IObject@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82259108 ??0TCommandState@@QAA@XZ
// FUNCTION: SHH360 0x822591a8 ?GetRTTI@TCommandManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x822591e0 ?GetRTTI@IToggleCharacterInputDisable@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82259218 ?GetRTTI@ICharacter@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82259b88 ??0TRGBA@@QAA@MMMM@Z
// FUNCTION: SHH360 0x82259bb0 ?GetRTTIName@TDataInterface@@SAPBDXZ
// FUNCTION: SHH360 0x82259bc0 ?GetRTTIName@TPropertyHandler@@SAPBDXZ
// FUNCTION: SHH360 0x82259bd0 ?GetRTTIName@IInstance@@SAPBDXZ
// FUNCTION: SHH360 0x82259d78 ?GetRTTIName@IEntity@@SAPBDXZ
// FUNCTION: SHH360 0x82259da8 ?GetRTTI@TRTTI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82259de0 ?IsTypeOf@TRTTI@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x82259e28 ?GetRTTI@TDataInterface@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82259ef8 ?GetRTTI@TPropertyHandler@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82259fc0 ?GetRTTI@IInstance@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8225a118 ?GetRTTI@IEntity@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8225a2e0 ??1IToggleCharacterInputDisable@@UAA@XZ
// FUNCTION: SHH360 0x8225a4e0 ??A?$TArray@UTInputData@@@@QAAAAUTInputData@@H@Z
// FUNCTION: SHH360 0x8225a4f0 ??A?$TArray@UTCommandBinding@@@@QAAAAUTCommandBinding@@H@Z
// FUNCTION: SHH360 0x8225a4f8 ??A?$TArray@PAUTRumble@@@@QAAAAPAUTRumble@@H@Z
// FUNCTION: SHH360 0x8225a510 ?IsEmpty@?$TArray@UTCommandConfigRecord@@@@QBA_NXZ
// FUNCTION: SHH360 0x8225a5a8 ?End@?$TArray@UTTypeInfoPrim@@@@QAAPAUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8225a5c0 ??$Destroy@PAUTTypeInfoPrim@@@opt@@YAXPAUTTypeInfoPrim@@0@Z
// FUNCTION: SHH360 0x8225a5c8 ??$Destroy@PAUTCommandBinding@@@opt@@YAXPAUTCommandBinding@@0@Z
// FUNCTION: SHH360 0x8225a5d0 ??$Destroy@PAPAUTRumble@@@opt@@YAXPAPAUTRumble@@0@Z
// FUNCTION: SHH360 0x8225a5d8 ??$Destroy@PAUTCommandConfigRecord@@@opt@@YAXPAUTCommandConfigRecord@@0@Z
// FUNCTION: SHH360 0x8225a5e0 ??$UninitializedCopy@PAPAUTRumble@@PAPAU1@@opt@@YAXPAPAUTRumble@@00@Z
// FUNCTION: SHH360 0x8225a6b0 ??$UninitializedCopyOpt@PAUTTypeInfoPrim@@PAU1@@detail@opt@@YAXPAUTTypeInfoPrim@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8225a840 ??$UninitializedCopyOpt@PAUTCommandBinding@@PAU1@@detail@opt@@YAXPAUTCommandBinding@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8225a890 ??$Move@PAPAUTRumble@@PAPAU1@@opt@@YAXPAPAUTRumble@@00@Z
// FUNCTION: SHH360 0x8225a978 ??$UninitializedCopyOpt@PAUTCommandConfigRecord@@PAU1@@detail@opt@@YAXPAUTCommandConfigRecord@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8225a9c0 ??$MoveOpt@PAUTTypeInfoPrim@@PAU1@@detail@opt@@YAXPAUTTypeInfoPrim@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8225aa10 ??$MoveOpt@PAUTCommandBinding@@PAU1@@detail@opt@@YAXPAUTCommandBinding@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8225aa60 ??$MoveOpt@PAUTCommandConfigRecord@@PAU1@@detail@opt@@YAXPAUTCommandConfigRecord@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8225ab10 ??0TCommandStateContainer@@QAA@XZ
// FUNCTION: SHH360 0x8225c0a0 ??$UninitializedCopy@PAUTCommandBinding@@PAU1@@opt@@YAXPAUTCommandBinding@@00@Z
// FUNCTION: SHH360 0x8225c208 ??$UninitializedCopy@PAUTCommandConfigRecord@@PAU1@@opt@@YAXPAUTCommandConfigRecord@@00@Z
// FUNCTION: SHH360 0x8225c2a8 ??$Move@PAUTCommandBinding@@PAU1@@opt@@YAXPAUTCommandBinding@@00@Z
// FUNCTION: SHH360 0x8225c2f8 ??$Move@PAUTCommandConfigRecord@@PAU1@@opt@@YAXPAUTCommandConfigRecord@@00@Z
// FUNCTION: SHH360 0x8225c698 ??1TInputStream@@QAA@XZ
// FUNCTION: SHH360 0x8225d740 ??_GTInputStream@@QAAPAXI@Z

// FUNCTION: SHH360 0x8318cd10 static ??__E__s_TCommandManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x8318cd80 static ??__E__s_IToggleCharacterInputDisableScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832ddbf8 static ??__F__s_IToggleCharacterInputDisableScriptDef@@YAXXZ
