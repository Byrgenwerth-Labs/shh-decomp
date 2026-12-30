// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#include "StdDynArray.hpp"
#include "StdFileName.h"
#include "../IInstancePtr.hpp"
#include "CamComAnimatedCamera.h"
#include "ICameraControl.h"
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "CameraControlComponents.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "CamComOmniNavigation.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"
// include: c:\slayer\PC
#include "InstanceManager.h"
// FUNCTION: SHH 0x104a1bf0 ?Clear@?$TArray@PAUICameraControl@@@@QAEXXZ // FUNCTION: SHH360 0x824dfd20
// FUNCTION: SHH 0x104a1c70 ?OnHeapSwitch@?$TArray@PAUICameraControl@@@@UAEXXZ // FUNCTION: SHH360 0x824d9918
// FUNCTION: SHH 0x104a1cb0 ?OnHeapReset@?$TArray@PAUICameraControl@@@@UAEXXZ // FUNCTION: SHH360 0x824dfd68
// FUNCTION: SHH 0x104a1d70 ?Add@?$TArray@PAUICameraControl@@@@QAEHABQAUICameraControl@@@Z // FUNCTION: SHH360 0x824e3df8
// FUNCTION: SHH 0x104a2650 ?Add@?$TArray@PAUTCameraControlComponentBase@@@@QAEHABQAUTCameraControlComponentBase@@@Z // FUNCTION: SHH360 0x824e3f70
// FUNCTION: SHH 0x104a3bb0 ??_E?$TArray@PAUICameraControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824dfe70
// FUNCTION: SHH 0x104a4b20 ?At@?$TArray@PAUICameraControl@@@@QAEAAPAUICameraControl@@H@Z // FUNCTION: SHH360 0x824da2e0
// FUNCTION: SHH 0x104a4c10 ?Remove@?$TArray@PAUICameraControl@@@@QAE_NH@Z // FUNCTION: SHH360 0x824dff78
// FUNCTION: SHH 0x104a4c80 ?Idx@?$TArray@PAUICameraControl@@@@QBEHABQAUICameraControl@@@Z // FUNCTION: SHH360 0x824da368
// FUNCTION: SHH 0x104a4ce0 ?Expand@?$TArray@PAUICameraControl@@@@AAEXH@Z // FUNCTION: SHH360 0x824e1d08
// FUNCTION: SHH 0x104a4d80 ?MoveToNewBuffer@?$TArray@PAUICameraControl@@@@AAEXXZ // FUNCTION: SHH360 0x824dffd8
// FUNCTION: SHH 0x104a5260 ?Clear@?$TArray@PAUTCameraControlComponentBase@@@@QAEXXZ // FUNCTION: SHH360 0x824e00a0
// FUNCTION: SHH 0x104a52e0 ?Expand@?$TArray@PAUTCameraControlComponentBase@@@@AAEXH@Z // FUNCTION: SHH360 0x824e1f08
// FUNCTION: SHH 0x104a5380 ?MoveToNewBuffer@?$TArray@PAUTCameraControlComponentBase@@@@AAEXXZ // FUNCTION: SHH360 0x824e00e8
// FUNCTION: SHH 0x104a58a0 ?Expand@?$TArray@UTFileName@@@@AAEXH@Z // FUNCTION: SHH360 0x824e4280
// FUNCTION: SHH 0x104a71e0 ?Erase@?$TArray@PAUICameraControl@@@@QAEXPAPAUICameraControl@@0@Z // FUNCTION: SHH360 0x824dc1a0
// FUNCTION: SHH 0x104a72c0 ?SetAllocLength@?$TArray@PAUICameraControl@@@@QAEXH@Z // FUNCTION: SHH360 0x824e03f8
// FUNCTION: SHH 0x104a7470 ?Allocate@?$TArray@PAUICameraControl@@@@CAPAPAUICameraControl@@H@Z // FUNCTION: SHH360 0x824da6c0
// FUNCTION: SHH 0x104a7900 ?SetAllocLength@?$TArray@PAUTCameraControlComponentBase@@@@QAEXH@Z // FUNCTION: SHH360 0x824e0560
// FUNCTION: SHH 0x104a7ab0 ?Allocate@?$TArray@PAUTCameraControlComponentBase@@@@CAPAPAUTCameraControlComponentBase@@H@Z // FUNCTION: SHH360 0x824da718
// FUNCTION: SHH 0x104a7dc0 ?Allocate@?$TArray@UTFileName@@@@CAPAUTFileName@@H@Z // FUNCTION: SHH360 0x824da750
// FUNCTION: SHH 0x104a9570 ?Reset@?$TArray@PAUTCameraControlComponentBase@@@@QAEXXZ
// FUNCTION: SHH 0x104a96b0 ?Erase@?$TArray@PAUTCameraControlComponentBase@@@@QAEXPAPAUTCameraControlComponentBase@@0@Z // FUNCTION: SHH360 0x824dd008
// FUNCTION: SHH 0x104a9a00 ?Erase@?$TArray@UTFileName@@@@QAEXPAUTFileName@@0@Z // FUNCTION: SHH360 0x824e0708
// FUNCTION: SHH 0x104a9f30 ??$Add@PBQAUTCameraControlComponentBase@@@?$TArray@PAUTCameraControlComponentBase@@@@QAEXPBQAUTCameraControlComponentBase@@0@Z
#include "IScreenShake.h"
template TArray<ICameraControl*>::TArray();
template TArray<ICameraControl*>::~TArray();
template void TArray<ICameraControl*>::Clear();
template void TArray<ICameraControl*>::OnHeapSwitch();
template void TArray<ICameraControl*>::OnHeapReset();
template int TArray<ICameraControl*>::Add(ICameraControl* const&);
template int TArray<TCameraControlComponentBase*>::Add(TCameraControlComponentBase* const&);
template ICameraControl*& TArray<ICameraControl*>::At(int);
template bool TArray<ICameraControl*>::Remove(int);
template int TArray<ICameraControl*>::Idx(ICameraControl* const&)const ;
template void TArray<ICameraControl*>::Expand(int);
template void TArray<ICameraControl*>::MoveToNewBuffer();
template void TArray<TCameraControlComponentBase*>::Clear();
template void TArray<TCameraControlComponentBase*>::Expand(int);
template void TArray<TCameraControlComponentBase*>::MoveToNewBuffer();
template void TArray<TFileName>::Expand(int);
template void TArray<ICameraControl*>::Erase(ICameraControl**, ICameraControl**);
template void TArray<ICameraControl*>::SetAllocLength(int);
template ICameraControl** TArray<ICameraControl*>::Allocate(int);
template void TArray<TCameraControlComponentBase*>::SetAllocLength(int);
template TCameraControlComponentBase** TArray<TCameraControlComponentBase*>::Allocate(int);
template TFileName* TArray<TFileName>::Allocate(int);
template void TArray<TCameraControlComponentBase*>::Reset();
template void TArray<TCameraControlComponentBase*>::Erase(TCameraControlComponentBase**, TCameraControlComponentBase**);
template void TArray<TFileName>::Erase(TFileName*, TFileName*);
template void TArray<TCameraControlComponentBase*>::Add<TCameraControlComponentBase* const*>(TCameraControlComponentBase* const*, TCameraControlComponentBase* const*);
// FUNCTION: SHH 0x104a0bb0 ??0?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAE@XZ // FUNCTION: SHH360 0x824d9798
template TArray<IInstancePtr<IScreenShake> >::TArray();
// FUNCTION: SHH 0x104a0c30 ??1?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAE@XZ // FUNCTION: SHH360 0x824e0fc8
template TArray<IInstancePtr<IScreenShake> >::~TArray();
// FUNCTION: SHH 0x104a0d60 ?Reset@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEXXZ // FUNCTION: SHH360 0x824e1040
template void TArray<IInstancePtr<IScreenShake> >::Reset();
// FUNCTION: SHH 0x104a0e50 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAEXXZ // FUNCTION: SHH360 0x824d97f0
template void TArray<IInstancePtr<IScreenShake> >::OnHeapSwitch();
// FUNCTION: SHH 0x104a0e90 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAEXXZ // FUNCTION: SHH360 0x824e10a8
template void TArray<IInstancePtr<IScreenShake> >::OnHeapReset();
// FUNCTION: SHH 0x104a2890 ??1?$IInstancePtr@UIScreenShake@@@@QAE@XZ // FUNCTION: SHH360 0x824d9a18
template IInstancePtr<IScreenShake>::~IInstancePtr();
// FUNCTION: SHH 0x104a41f0 ?At@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEAAU?$IInstancePtr@UIScreenShake@@@@H@Z // FUNCTION: SHH360 0x824da088
template IInstancePtr<IScreenShake>& TArray<IInstancePtr<IScreenShake> >::At(int);
// FUNCTION: SHH 0x104a42e0 ?Remove@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAE_NH@Z // FUNCTION: SHH360 0x824e1b38
template bool TArray<IInstancePtr<IScreenShake> >::Remove(int);
// FUNCTION: SHH 0x104a43e0 ?Expand@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@AAEXH@Z // FUNCTION: SHH360 0x824e40b8
template void TArray<IInstancePtr<IScreenShake> >::Expand(int);
// FUNCTION: SHH 0x104a6c30 ?Erase@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEXPAU?$IInstancePtr@UIScreenShake@@@@0@Z // FUNCTION: SHH360 0x824e0320
template void TArray<IInstancePtr<IScreenShake> >::Erase(IInstancePtr<IScreenShake>*, IInstancePtr<IScreenShake>*);
// FUNCTION: SHH 0x104a6f20 ?Allocate@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@CAPAU?$IInstancePtr@UIScreenShake@@@@H@Z // FUNCTION: SHH360 0x824da668
template IInstancePtr<IScreenShake>* TArray<IInstancePtr<IScreenShake> >::Allocate(int);
// FUNCTION: SHH 0x104a3b30 ??_G?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824e1960
// FUNCTION: SHH 0x104a9620 ?Add@?$TArray@PAUTCameraControlComponentBase@@@@QAEXABU1@@Z
template void TArray<TCameraControlComponentBase*>::Add(TArray<TCameraControlComponentBase*> const&);
// FUNCTION: SHH 0x104a7820 ??4?$TArray@PAUTCameraControlComponentBase@@@@QAEAAU0@ABU0@@Z
template TArray<TCameraControlComponentBase*>& TArray<TCameraControlComponentBase*>::operator=(TArray<TCameraControlComponentBase*> const&);
// FUNCTION: SHH 0x104a4e30 ??0?$TArray@PBD@@QAE@H@Z // FUNCTION: SHH360 0x824e4160
template TArray<const char*>::TArray(int);
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdMathInclude.h"
#include "ICharacter.h"
#undef GetObject
#include "GO.h"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
#include "GCoreReal.h"
bool ICameraControlManager::s_bBlendToNewCamera = true;
#ifdef _XBOX
static const INPUT_STREAM DEBUG_CAMERA_INPUT_STREAM = INPUT_STREAM_INVALID;
static const float RADIANS_TO_DEGREES = 57.29577951308232f;
#else
static const unsigned char DEBUG_CAMERA_INPUT_STREAM = INPUT_STREAM_COUNT;
static const double RADIANS_TO_DEGREES = 57.29577951308232f;
#endif












// GLOBAL: SHH 0x11a98d78
ICameraControlManager* ICameraControlManager::m_pSingleton = 0;
INSTANCE_IMPLEMENT(ICameraControlManager, IEntity) // FUNCTION: SHH 0x1048d9d0 // FUNCTION: SHH 0x1048d9e0 // FUNCTION: SHH 0x1048d9f0 // FUNCTION: SHH 0x1048da00 // FUNCTION: SHH 0x1048da10 // FUNCTION: SHH360 0x824d7b60 // FUNCTION: SHH360 0x824d7b70 // FUNCTION: SHH360 0x824d7b80 // FUNCTION: SHH360 0x824d7b88 // FUNCTION: SHH360 0x824d7b98
#include "XMLDataLoader.h"
#include "TInstRenderData.h"
// GLOBAL: SHH 0x118e4d00
const char* g_pPresetDesc[10] =
{
	"<Custom>",
	"Point",
	"Point Tracking",
	"Horizon Tracking",
	"Orientation Tracking",
	"Rail",
	"Rail Tracking",
	"Rail Anim",
	"Rail Anim Tracking",
	0
};
// GLOBAL: SHH 0x118e4d28
const char* ICameraControlManager::s_MASTERCAMERA_MODE_NAMES[4] =
{
	0,
	"Slayed Camera",
	"Object Camera",
	0
};
#include "GOTypes.h"
#include "CommandManager.h"
ICameraControlManager::ICameraControlManager() // FUNCTION: SHH 0x1048da50 // FUNCTION: SHH360 0x824e59f0
	: m_CameraMode(0), m_SlayEdCameraSlowMode(false), m_Debug_IsCameraLocked(false),
	  m_Debug_LockedInObjectCamera(false), m_DebugKeyHeld(false), m_LockDebugCameraChange(false),
	  m_InputStreamWasLocked(false), m_Debug_LockedCameraMatrix(true), m_Debug_ObjectCameraFocusId(0),
	  m_Debug_Zoom(10.0f), m_Debug_Pitch(0.0f), m_Debug_Yaw(0.0f),
	  m_MovementScale(1.0f), m_RotationScale(1.0f), m_pDefaultCamera(0),
	  m_bEnableTraceLineFading(true), m_IsCameraCached(false),
	  m_LockedCameraFOV(45.0f), m_IsCameraLocked(false), m_IsCameraInputLocked(false)
{

	managerFlags |= MANAGERFLAG_UNK8;

	managerSortOrder = 3;
	m_timerGroup = 25;
	m_inputSmoothing = 0.1f;
	Sleep_Allow(false);
	mPendingUnTrigger = false;
	m_pRenderCamera = new TRndCamera;
	m_pRenderCamera->SetNearClip(3.0f);

	m_pRenderCamera->SetClearFunction(0x71, TColor(255, 0, 0, 0), 1.0f, 0);

	m_dActiveCameras.SetManagedFlags(TStdContainerManaged::MANAGED_Ignore);
}


ICameraControlManager::~ICameraControlManager() // FUNCTION: SHH 0x1048ddc0 // FUNCTION: SHH360 0x824e2848
{
	m_dActiveCameras.Clear();
	m_dDefaultCameras.Clear();
	if (m_pSingleton == this)
		m_pSingleton = 0;
	m_pRenderCamera->MarkForDeletion();
	m_pRenderCamera = 0;
}







bool ICameraControlManager::Init() // FUNCTION: SHH 0x1048df40 // FUNCTION: SHH360 0x824d7bd8
{

	if (!Mem_IsInLevelHeap())

		AddDefaultCameras();


	return IEntity::Init();
}

void ICameraControlManager::PreCache() // FUNCTION: SHH 0x1048df70 // FUNCTION: SHH360 0x824d7c30
{

	PrecacheDefaultCameras();
}



static inline TEInterface* IEngine() { return IStandard->base.pIF; }

void ICameraControlManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1048df90 // FUNCTION: SHH360 0x824dd2f0
{
	if (mPendingUnTrigger)
	{
		if (mPendingUnTriggerCamera)
			SendTrigger(mPendingUnTriggerCamera, true);
		mPendingUnTrigger = false;
	}
	GetCameraControlData(m_camData);














	static TMatrix4 camMat;

	if (TCamComAnimatedCamera::AnimatedCameraPlaying(true) && m_maxPriority < CAM_PRIO_LD)
	{
		camMat = TCamComAnimatedCamera::GetAnimatedCameraMatrix();


		m_camData.m_pos = camMat.rl;

		m_camData.m_foc = camMat.rl + camMat.rz;
	}
	else
	{
		m_camData.GetMat(camMat);
	}

	unsigned int nShakes = m_activeScreenShakes.Length();
	for (unsigned int i = 0; i < nShakes; ++i)
	{


		m_activeScreenShakes.At(i)->UpdateCamera(camMat);
	}



	Debug_CameraCheck(TGO::Time_GetTrueElapsed());

	if (m_Debug_IsCameraLocked)
	{
		if (m_Debug_LockedInObjectCamera)
		{
			IObject* pObj = TGO::GetObject(m_Debug_ObjectCameraFocusId, false);
			if (pObj)
			{
				Mtx_SetWorld(m_Debug_LockedCameraMatrix * pObj->Mtx_GetWorld(), true);
			}
			else
				m_Debug_LockedInObjectCamera = false;
		}
		else
			Mtx_SetWorld(m_Debug_LockedCameraMatrix, true);
	}
	else if (m_CameraMode == 2)
	{
		TMatrix4 DebugCamera(Mtx_GetWorld());
		Debug_ObjectCameraUpdate(TGO::Time_GetTrueElapsed(), DebugCamera);
		Mtx_SetWorld(DebugCamera, true);
	}
	else if (m_CameraMode == 1)
	{
		TMatrix4 DebugCamera(Mtx_GetWorld());
		Debug_CameraUpdate(TGO::Time_GetTrueElapsed(), DebugCamera);
		Mtx_SetWorld(DebugCamera, true);
	}
	else
	{
		if (m_IsCameraLocked)
		{
		}
		else
		{
			Mtx_SetWorld(camMat, true);
		}
	}
	if (!m_IsCameraCached)
		m_CachedCameraMatrix = Mtx_GetWorld();

	if (m_blender.IsActive() && (!TGO::InTimeFreezeMode() || TGO::IsFrozenTimeStepped()))
	{
		m_blender.Tick(params.elapsed);
		if (!m_blender.IsActive())
		{
			m_blender.m_from->Event_BlendFinal(false);
			m_blender.m_to->Event_BlendFinal(true);
		}
	}

	if (m_effect.IsActive())
		m_effect.Tick(params.elapsed);






}

















void ICameraControlManager::Debug_AdjustFrozenCamera(float time, TMatrix4& mat) // FUNCTION: SHH 0x1048e5a0 // STUB: SHH360 0x824dd780 // Three floating-point operations have reversed operands.
{
	float fScale = time * GCORE_REAL(150.0);
	ICameraControlManager* pManager = TGO::GetCameraManager();
	bool isMouse;
	TVector moveInput;
	TVector2 rotInput;
	TVector2 fovZoom;
	pManager->GetCameraInput(isMouse, moveInput, rotInput, fovZoom, false, false, DEBUG_CAMERA_INPUT_STREAM);
	if (IEngine()->Input()->DebugKeyState(0x2a))
		moveInput *= 10.0f;
	if (IEngine()->Input()->DebugKeyState(0x1d))
	{
		moveInput /= 10.0f;
		rotInput /= 10.0f;
	}
	static bool bSlowMode = false;
	static bool bCapsDown = false;
	if (IEngine()->Input()->DebugKeyState(0x3a))
	{
		if (!bCapsDown)
			bSlowMode = !bSlowMode;
		bCapsDown = true;
	}
	else
		bCapsDown = false;

	TInputStreamId inputStream = static_cast<TInputStreamId>(IStandard->base.pIF->pDynamicParams->inputstream);
	if (TGO::GetButton(TCommandId(8), inputStream, false))
	{
		moveInput *= 0.5f;
		rotInput *= 0.5f;

	}
	if (bSlowMode)
	{
		moveInput /= 10.0f;
		rotInput /= 10.0f;
	}

	TVector pos(mat.rl);

	mat.rl.Zero();
	ApplyRotation(mat, mat.rx, rotInput.y * -0.02f * fScale);





	ApplyRotation(mat, TVector(0.0f, 1.0f, 0.0f), rotInput.x * -0.02f * fScale);
	mat.Normalize();

	mat.rl = pos;

	mat.rl += mat.rx * moveInput.x * fScale;
	mat.rl += mat.ry * moveInput.y * fScale;
	mat.rl += mat.rz * moveInput.z * fScale;
}



#include "../GameInfoManager.h"
#ifdef _XBOX
static const int INVALID_CAMERA_COMMAND = -1;
#else
static const int INVALID_CAMERA_COMMAND = COMMAND_COUNT;
#endif


void ICameraControlManager::Debug_CameraCheck(float elapsed) // FUNCTION: SHH 0x1048eb40 // FUNCTION: SHH360 0x824e7518
{
	m_MovementScale = MClamp(m_MovementScale, 0.0f, 10.0f);
	m_RotationScale = MClamp(m_RotationScale, 0.0f, 10.0f);

	if (elapsed <= 0.0f)
		return;

	TInputStreamId nInputStream = static_cast<TInputStreamId>(IStandard->base.pIF->pDynamicParams->inputstream);
	TGameInfoManager* pGameInfoManager = TGameInfoManager::GetSingleton();
	TCommandManager* pCommandManager = static_cast<TCommandManager*>(TCommandManager::GetSingleton());

	if (pGameInfoManager->m_DEBUG_CameraCommand_MoveUp != INVALID_CAMERA_COMMAND && pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_MoveUp), false, 0).m_Info.m_on &&
		pGameInfoManager->m_DEBUG_CameraCommand_MoveDown != INVALID_CAMERA_COMMAND && pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_MoveDown), false, 0).m_Info.m_on &&
		pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp != INVALID_CAMERA_COMMAND && pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp), false, 0).m_Info.m_on &&
		pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown != INVALID_CAMERA_COMMAND && pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown), false, 0).m_Info.m_on)
	{
		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
		if (pPlayer && !static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsInputStreamLocked(TInputStreamId(pPlayer->inputId)))
		{
			m_InputStreamWasLocked = true;
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(TInputStreamId(pPlayer->inputId), true, true);
		}
		m_LockDebugCameraChange = true;

		if (pGameInfoManager->m_DEBUG_CameraCommand_LightToggle != INVALID_CAMERA_COMMAND && pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_LightToggle), false, 0).m_Info.m_FirstOn)
		{
			Debug_SetCameraLocked(!Debug_IsCameraLocked());
		}
		else if (pGameInfoManager->m_DEBUG_CameraCommand_ShowCollision != INVALID_CAMERA_COMMAND && pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_ShowCollision), false, 0).m_Info.m_FirstOn)
		{
			if (m_CameraMode == 1)
				Debug_SetCameraMode(0);
			else
				Debug_SetCameraMode(1);
		}
		else if (pGameInfoManager->m_DEBUG_CameraCommand_WiredOrShaded != INVALID_CAMERA_COMMAND && pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_WiredOrShaded), false, 0).m_Info.m_FirstOn)
		{
			if (m_CameraMode == 2)
				Debug_SetCameraMode(0);
			else
				Debug_SetCameraMode(2);
		}
	}
	else if (!((pGameInfoManager->m_DEBUG_CameraCommand_MoveUp != INVALID_CAMERA_COMMAND && pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_MoveUp), false, 0).m_Info.m_on) ||
		(pGameInfoManager->m_DEBUG_CameraCommand_MoveDown != INVALID_CAMERA_COMMAND && pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_MoveDown), false, 0).m_Info.m_on) ||
		(pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp != INVALID_CAMERA_COMMAND && pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp), false, 0).m_Info.m_on) ||
		(pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown != INVALID_CAMERA_COMMAND && pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown), false, 0).m_Info.m_on)))
	{
		m_LockDebugCameraChange = false;
		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
		if (pPlayer && m_CameraMode == 0 && m_InputStreamWasLocked)
		{
			m_InputStreamWasLocked = false;
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(TInputStreamId(pPlayer->inputId), false, false);
		}
	}
}



















#include "PC/StdMathMatrix_pc.hpp"


void ICameraControlManager::Debug_SetCameraLocked(bool Enable) // FUNCTION: SHH 0x1048efe0 // FUNCTION: SHH360 0x824dac28
{
	if (!m_Debug_IsCameraLocked && Enable)
	{
		m_Debug_LockedCameraMatrix = Mtx_GetWorld();
	}


	m_Debug_IsCameraLocked = Enable;
	m_Debug_LockedInObjectCamera = false;
	if (m_Debug_IsCameraLocked && m_CameraMode == 2)
	{
		m_Debug_LockedInObjectCamera = true;

		IObject* pObject = TGO::GetObject(m_Debug_ObjectCameraFocusId, false);
		if (pObject)
		{
			TMatrix4 Inverse;
			Matrix4Inverse(&Inverse, &pObject->Mtx_GetWorld());
			m_Debug_LockedCameraMatrix *= Inverse;
		}
		else
		{
			m_Debug_LockedInObjectCamera = false;
		}
	}
}






void ICameraControlManager::Debug_ObjectCameraUpdate(float elapsed, TMatrix4& CameraMatrix) // FUNCTION: SHH 0x1048f120 // STUB: SHH360 0x824e78a8 // Camera basis calculations differ in operand order.
{
	if (elapsed <= 0.0f)
		return;

	if (m_LockDebugCameraChange)
		return;

	m_MovementScale = 1.0f;
	m_RotationScale = 1.0f;

	if (IEngine()->Input()->DebugKeyState(0x3a))
	{
		if (!m_DebugKeyHeld)
			m_SlayEdCameraSlowMode = !m_SlayEdCameraSlowMode;
		m_DebugKeyHeld = true;
	}
	else
		m_DebugKeyHeld = false;

	if (IEngine()->Input()->DebugKeyState(0x2a))
		m_MovementScale = 10.0f;

	if (IEngine()->Input()->DebugKeyState(0x1d) || m_SlayEdCameraSlowMode)
	{
		m_MovementScale = 0.1f;
		m_RotationScale = 0.1f;
	}

	TVector move(0.0f, 0.0f, 0.0f);
	TVector2 rot(0.0f, 0.0f);

	TInputStreamId nInputStream = static_cast<TInputStreamId>(IStandard->base.pIF->pDynamicParams->inputstream);
	TGameInfoManager* pGameInfoManager = TGameInfoManager::GetSingleton();
	TCommandManager* pCommandManager = static_cast<TCommandManager*>(TCommandManager::GetSingleton());

	if (pGameInfoManager->m_DEBUG_CameraCommand_Forward != INVALID_CAMERA_COMMAND &&
		pGameInfoManager->m_DEBUG_CameraCommand_Back != INVALID_CAMERA_COMMAND &&
		pGameInfoManager->m_DEBUG_CameraCommand_Left != INVALID_CAMERA_COMMAND &&
		pGameInfoManager->m_DEBUG_CameraCommand_Right != INVALID_CAMERA_COMMAND)
	{
		const TCommandState& ComForward = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_Forward), false, 0);
		const TCommandState& ComBack = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_Back), false, 0);
		const TCommandState& ComLeft = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_Left), false, 0);
		const TCommandState& ComRight = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_Right), false, 0);

		if (MAbs(ComForward.m_Info.m_value) > 0.1f)
			move.z = (ComForward.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComForward.m_Info.m_value * ComForward.m_Info.m_value);
		else if (MAbs(ComBack.m_Info.m_value) > 0.1f)
			move.z = (ComBack.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComBack.m_Info.m_value * ComBack.m_Info.m_value);

		if (MAbs(ComLeft.m_Info.m_value) > 0.1f)
			move.x = (ComLeft.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComLeft.m_Info.m_value * ComLeft.m_Info.m_value);
		else if (MAbs(ComRight.m_Info.m_value) > 0.1f)
			move.x = (ComRight.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComRight.m_Info.m_value * ComRight.m_Info.m_value);
	}
	else
	{
		Warning(WARNING_Scripting, TString("Commands in engine\\gameinfo\\GameInfo.xml are missing. Commands: CameraCommand_Forward, CameraCommand_Back, CameraCommand_Left, CameraCommand_Right."));
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_CameraX != INVALID_CAMERA_COMMAND &&
		pGameInfoManager->m_DEBUG_CameraCommand_CameraY != INVALID_CAMERA_COMMAND)
	{
		const TCommandState& ComCameraX = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_CameraX), false, 0);
		const TCommandState& ComCameraY = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_CameraY), false, 0);

		if (MAbs(ComCameraX.m_Info.m_value) > 0.1f)
			rot.x = -((ComCameraX.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComCameraX.m_Info.m_value * ComCameraX.m_Info.m_value));

		if (MAbs(ComCameraY.m_Info.m_value) > 0.1f)
			rot.y = -((ComCameraY.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComCameraY.m_Info.m_value * ComCameraY.m_Info.m_value));
	}
	else
	{
		Warning(WARNING_Scripting, TString("Commands in engine\\gameinfo\\GameInfo.xml are missing. Commands: CameraCommand_CameraX, CameraCommand_CameraY."));
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_MoveUp != INVALID_CAMERA_COMMAND &&
		pGameInfoManager->m_DEBUG_CameraCommand_MoveDown != INVALID_CAMERA_COMMAND)
	{
		const TCommandState& ComMoveUp = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_MoveUp), false, 0);
		const TCommandState& ComMoveDown = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_MoveDown), false, 0);

		if (MAbs(ComMoveUp.m_Info.m_value) > 0.1f)
			move.y = (ComMoveUp.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComMoveUp.m_Info.m_value * ComMoveUp.m_Info.m_value);
		else if (MAbs(ComMoveDown.m_Info.m_value) > 0.1f)
			move.y = -((ComMoveDown.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComMoveDown.m_Info.m_value * ComMoveDown.m_Info.m_value));
	}
	else
	{
		Warning(WARNING_Scripting, TString("Commands in engine\\gameinfo\\GameInfo.xml are missing. Commands: CameraCommand_MoveUp, CameraCommand_MoveDown."));
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp != INVALID_CAMERA_COMMAND &&
		pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp), false, 0).m_Info.m_on)
		m_MovementScale = 10.0f;

	if (pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown != INVALID_CAMERA_COMMAND &&
		pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown), false, 0).m_Info.m_on)
	{
		m_RotationScale = 0.1f;
		m_MovementScale = 0.1f;
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_WiredOrShaded != INVALID_CAMERA_COMMAND &&
		pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_WiredOrShaded), false, 0).m_Info.m_FirstOn)
		IEngine()->pDynamicParams->conRenderOptions.wire = !IEngine()->pDynamicParams->conRenderOptions.wire;

	if (pGameInfoManager->m_DEBUG_CameraCommand_LightToggle != INVALID_CAMERA_COMMAND &&
		pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_LightToggle), false, 0).m_Info.m_FirstOn)
		IEngine()->pDynamicParams->conRenderOptions.lighting = !IEngine()->pDynamicParams->conRenderOptions.lighting;

	if (pGameInfoManager->m_DEBUG_CameraCommand_ShowSectors != INVALID_CAMERA_COMMAND &&
		pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_ShowSectors), false, 0).m_Info.m_FirstOn)
		IEngine()->pDynamicParams->conRenderOptions.sectorBounds = !IEngine()->pDynamicParams->conRenderOptions.sectorBounds;

	if (pGameInfoManager->m_DEBUG_CameraCommand_ShowLightSplitting != INVALID_CAMERA_COMMAND &&
		pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_ShowLightSplitting), false, 0).m_Info.m_FirstOn)
		Debug_UpdateObjectCameraTarget(true);

	if (pGameInfoManager->m_DEBUG_CameraCommand_ShowRealTimeLights != INVALID_CAMERA_COMMAND &&
		pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_ShowRealTimeLights), false, 0).m_Info.m_FirstOn)
		Debug_UpdateObjectCameraTarget(false);

	move *= 40.0f;
	rot *= 90.0f;



	move *= m_MovementScale;
	rot *= m_RotationScale;

	float pitchRad = m_Debug_Pitch * 0.017453292f;
	float yawRad = m_Debug_Yaw * 0.017453292f;
	float cosPitch = MAbs(cosf(pitchRad));
	TVector dir;
	dir.x = cosf(yawRad) * cosPitch;
	dir.y = sinf(pitchRad);
	dir.z = sinf(yawRad) * cosPitch;
	float len = dir.Length();
	float invLen = 1.0f / len;
	dir.x *= invLen;
	dir.y *= invLen;
	dir.z *= invLen;

	CameraMatrix.rz = -dir;
	if (MAbs(CameraMatrix.rz.y) >= 0.99f)
		CameraMatrix.ry.Set(0.0f, 0.0f, 1.0f);
	else
		CameraMatrix.ry.Set(0.0f, 1.0f, 0.0f);

	TVector rx = CameraMatrix.ry % CameraMatrix.rz;
	CameraMatrix.rx = rx;
	CameraMatrix.rx.Normalize();
	TVector ry = CameraMatrix.rz % CameraMatrix.rx;
	CameraMatrix.ry = ry;
	CameraMatrix.Normalize();

	TVector right(CameraMatrix.rx);
	right.y = 0.0f;
	m_Debug_Focus += right * (move.x * elapsed);
	m_Debug_Focus.y += move.y * elapsed;
	m_Debug_Yaw += rot.x * elapsed;
	m_Debug_Pitch += rot.y * elapsed;
	if (m_Debug_Pitch >= 89.0f)
		m_Debug_Pitch = 89.0f;
	else if (m_Debug_Pitch <= -89.0f)
		m_Debug_Pitch = -89.0f;
	m_Debug_Zoom -= move.z * elapsed;
	if (m_Debug_Zoom < 0.0f)
		m_Debug_Zoom = 0.0f;
	CameraMatrix.rl = m_Debug_Focus + CameraMatrix.rz * (-m_Debug_Zoom);
}





















const char* ICameraControlManager::Debug_ObjectCameraUpdate_GetFocusMeshName() // FUNCTION: SHH 0x10490ce0 // FUNCTION: SHH360 0x824dad50
{
	if (!m_Debug_ObjectCameraFocusId)
		return 0;

	IObject* pObject = TGO::GetObject(m_Debug_ObjectCameraFocusId, false);
	if (!pObject)
		return 0;

	TGMMesh* pMesh = pObject->Mesh();
	if (!pMesh)
		return 0;

	if (!pMesh->m_pModel.IsPtrValid())
		return 0;

	return pMesh->m_pModel->GetName();
}








bool ICameraControlManager::Debug_ObjectCameraUpdate_UpdateFocus() // FUNCTION: SHH 0x10490da0 // FUNCTION: SHH360 0x824dadf0
{
	if (!m_Debug_ObjectCameraFocusId)
		return false;

	IObject* pObject = TGO::GetObject(m_Debug_ObjectCameraFocusId, false);
	if (!pObject)
		return false;

	TGMMesh* pMesh = pObject->Mesh();
	if (!pMesh)
		return false;

	if (!pMesh->m_pModel.IsPtrValid())
		return false;

	TRndModel* pModel = pMesh->m_pModel.GetPtr();

#ifdef _XBOX
	m_Debug_Focus = pObject->Mtx_GetWorld() * pModel->GetTemplateBoundSphere().GetCenter();
#else
	m_Debug_Focus = pObject->Mtx_GetWorld() * TVector(pModel->GetTemplateBoundSphere().m_center);
#endif
	m_Debug_Zoom = pModel->GetTemplateBoundSphere().GetRadius();

	m_Debug_Pitch = 0.0f;
	m_Debug_Yaw = MATan(pObject->Mtx_GetWorld().rz.x, pObject->Mtx_GetWorld().rz.z) * RADIANS_TO_DEGREES;

	return true;
}



void ICameraControlManager::Debug_CameraUpdate(float elapsed, TMatrix4& CameraMatrix) // FUNCTION: SHH 0x104910c0 // FUNCTION: SHH360 0x824e8268
{
	if (elapsed <= 0.0f)
		return;

	if (m_LockDebugCameraChange)
		return;

	m_MovementScale = 1.0f;
	m_RotationScale = 1.0f;

	if (IEngine()->Input()->DebugKeyState(0x3a))
	{
		if (!m_DebugKeyHeld)
			m_SlayEdCameraSlowMode = !m_SlayEdCameraSlowMode;
		m_DebugKeyHeld = true;
	}
	else
		m_DebugKeyHeld = false;

	if (IEngine()->Input()->DebugKeyState(0x2a))
		m_MovementScale = 10.0f;

	if (IEngine()->Input()->DebugKeyState(0x1d) || m_SlayEdCameraSlowMode)
	{
		m_MovementScale = 0.1f;
		m_RotationScale = 0.1f;
	}

	TVector move(0.0f, 0.0f, 0.0f);
	TVector2 rot(0.0f, 0.0f);

	TInputStreamId nInputStream = static_cast<TInputStreamId>(IStandard->base.pIF->pDynamicParams->inputstream);
	TGameInfoManager* pGameInfoManager = TGameInfoManager::GetSingleton();
	TCommandManager* pCommandManager = static_cast<TCommandManager*>(TCommandManager::GetSingleton());

	if (pGameInfoManager->m_DEBUG_CameraCommand_Forward != INVALID_CAMERA_COMMAND &&
		pGameInfoManager->m_DEBUG_CameraCommand_Back != INVALID_CAMERA_COMMAND &&
		pGameInfoManager->m_DEBUG_CameraCommand_Left != INVALID_CAMERA_COMMAND &&
		pGameInfoManager->m_DEBUG_CameraCommand_Right != INVALID_CAMERA_COMMAND)
	{
		const TCommandState& ComForward = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_Forward), false, 0);
		const TCommandState& ComBack = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_Back), false, 0);
		const TCommandState& ComLeft = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_Left), false, 0);
		const TCommandState& ComRight = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_Right), false, 0);

		if (MAbs(ComForward.m_Info.m_value) > 0.1f)
			move.z = (ComForward.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComForward.m_Info.m_value * ComForward.m_Info.m_value);
		else if (MAbs(ComBack.m_Info.m_value) > 0.1f)
			move.z = (ComBack.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComBack.m_Info.m_value * ComBack.m_Info.m_value);

		if (MAbs(ComLeft.m_Info.m_value) > 0.1f)
			move.x = (ComLeft.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComLeft.m_Info.m_value * ComLeft.m_Info.m_value);
		else if (MAbs(ComRight.m_Info.m_value) > 0.1f)
			move.x = (ComRight.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComRight.m_Info.m_value * ComRight.m_Info.m_value);
	}
	else
	{
		Warning(WARNING_Scripting, TString("Commands in engine\\gameinfo\\GameInfo.xml are missing. Commands: CameraCommand_Forward, CameraCommand_Back, CameraCommand_Left, CameraCommand_Right."));
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_CameraX != INVALID_CAMERA_COMMAND &&
		pGameInfoManager->m_DEBUG_CameraCommand_CameraY != INVALID_CAMERA_COMMAND)
	{
		const TCommandState& ComCameraX = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_CameraX), false, 0);
		const TCommandState& ComCameraY = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_CameraY), false, 0);

		if (MAbs(ComCameraX.m_Info.m_value) > 0.1f)
			rot.x = -((ComCameraX.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComCameraX.m_Info.m_value * ComCameraX.m_Info.m_value));

		if (MAbs(ComCameraY.m_Info.m_value) > 0.1f)
			rot.y = -((ComCameraY.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComCameraY.m_Info.m_value * ComCameraY.m_Info.m_value));
	}
	else
	{
		Warning(WARNING_Scripting, TString("Commands in engine\\gameinfo\\GameInfo.xml are missing. Commands: CameraCommand_CameraX, CameraCommand_CameraY."));
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_MoveUp != INVALID_CAMERA_COMMAND &&
		pGameInfoManager->m_DEBUG_CameraCommand_MoveDown != INVALID_CAMERA_COMMAND)
	{
		const TCommandState& ComMoveUp = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_MoveUp), false, 0);
		const TCommandState& ComMoveDown = pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_MoveDown), false, 0);

		if (MAbs(ComMoveUp.m_Info.m_value) > 0.1f)
			move.y = (ComMoveUp.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComMoveUp.m_Info.m_value * ComMoveUp.m_Info.m_value);
		else if (MAbs(ComMoveDown.m_Info.m_value) > 0.1f)
			move.y = -((ComMoveDown.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComMoveDown.m_Info.m_value * ComMoveDown.m_Info.m_value));
	}
	else
	{
		Warning(WARNING_Scripting, TString("Commands in engine\\gameinfo\\GameInfo.xml are missing. Commands: CameraCommand_MoveUp, CameraCommand_MoveDown."));
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp != INVALID_CAMERA_COMMAND &&
		pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp), false, 0).m_Info.m_on)
		m_MovementScale = 10.0f;

	if (pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown != INVALID_CAMERA_COMMAND &&
		pCommandManager->GetCommandState(nInputStream, TCommandId(pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown), false, 0).m_Info.m_on)
	{
		m_RotationScale = 0.1f;
		m_MovementScale = 0.1f;
	}

	move *= pGameInfoManager->m_DEBUG_Camera_MoveSpeed;
	rot *= pGameInfoManager->m_DEBUG_Camera_RotateSpeed;
	move *= m_MovementScale;
	rot *= m_RotationScale;

	TVector pos(CameraMatrix.rl);
	CameraMatrix.rl.Zero();
	ApplyRotation(CameraMatrix, CameraMatrix.rx, rot.y * elapsed);
	ApplyRotation(CameraMatrix, TVector(0.0f, 1.0f, 0.0f), rot.x * elapsed);
	CameraMatrix.Normalize();
	CameraMatrix.rl = pos;

	CameraMatrix.rl += CameraMatrix.rx * move.x * elapsed;
	CameraMatrix.rl += CameraMatrix.ry * move.y * elapsed;
	CameraMatrix.rl += CameraMatrix.rz * move.z * elapsed;
}












































const char* ICameraControlManager::Debug_GetCameraModeName() // FUNCTION: SHH 0x10492880 // FUNCTION: SHH360 0x824dafc0
{
	static TString CameraModeName;

	switch (m_CameraMode)
	{
	case 2: // Object Camera
	{
		const char* pMeshName = Debug_ObjectCameraUpdate_GetFocusMeshName();
		if (pMeshName)
		{
			CameraModeName.Set("%s Focus \"%s\"", s_MASTERCAMERA_MODE_NAMES[m_CameraMode], pMeshName);
			return *CameraModeName;
		}
		break;
	}
	}
	return s_MASTERCAMERA_MODE_NAMES[m_CameraMode];
}








void ICameraControlManager::Debug_SetCameraMode(int mode) // FUNCTION: SHH 0x10492950 // FUNCTION: SHH360 0x824e2a38
{
	if (mode == m_CameraMode)
		return;

	if (mode < 0 || mode >= 3)
		return;

	int PreviousMode = m_CameraMode;
	m_CameraMode = mode;

	m_SlayEdCameraSlowMode = false;

	switch (m_CameraMode)
	{
	case 0: break;
	case 2:
		{
			m_Debug_ObjectCameraFocusId = TGO::GetPlayer()->GetID();

			m_dDebug_FocusObjects.Clear();
			TGO::List_GetNearObject(m_dDebug_FocusObjects, TProximity(Mtx_GetPosition(), 500.0f), IObject::GetClassScriptDef(), true, -1, false);
			for (int i = m_dDebug_FocusObjects.Length() - 1; i >= 0; --i)
			{
				IObject* pObject = m_dDebug_FocusObjects[i];
				if (!pObject->Mesh() || !pObject->Mesh()->m_pModel.IsPtrValid())
				{ m_dDebug_FocusObjects.Remove(i); continue; }
			}

			if (!m_dDebug_FocusObjects.IsEmpty())
			{
				TGO::List_SortByDistance(m_dDebug_FocusObjects, Mtx_GetPosition());
				m_Debug_ObjectCameraFocusId = m_dDebug_FocusObjects[0]->GetID();
			}

			Debug_ObjectCameraUpdate_UpdateFocus();
		}
		break;
	}

	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pCharacter)
	{
		if (m_CameraMode == 0)
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(TInputStreamId(pCharacter->inputId), false, false);
		else if (PreviousMode == 0)
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(TInputStreamId(pCharacter->inputId), true, true);
	}
}

















void ICameraControlManager::Debug_SetLockDebugCameraChange(bool LockDebugCameraChange) // FUNCTION: SHH 0x10492c20 // FUNCTION: SHH360 0x824d7c40
{
	m_LockDebugCameraChange = LockDebugCameraChange;
}






void ICameraControlManager::Debug_UpdateObjectCameraTarget(bool Increment) // FUNCTION: SHH 0x10492c40 // FUNCTION: SHH360 0x824ddb18
{
	if (Increment)
	{
		for (int i = 0, nObjects = m_dDebug_FocusObjects.Length(); i < nObjects; i++)
		{
			if (m_Debug_ObjectCameraFocusId == m_dDebug_FocusObjects[i]->GetID())
			{
				if (i == nObjects - 1)
					m_Debug_ObjectCameraFocusId = m_dDebug_FocusObjects[0]->GetID();
				else
					m_Debug_ObjectCameraFocusId = m_dDebug_FocusObjects[i + 1]->GetID();

				Debug_ObjectCameraUpdate_UpdateFocus();
				break;
			}
		}
	}

	else
	{
		for (int i = 0, nObjects = m_dDebug_FocusObjects.Length(); i < nObjects; i++)
		{
			if (m_Debug_ObjectCameraFocusId == m_dDebug_FocusObjects[i]->GetID())
			{
				if (i == 0)
					m_Debug_ObjectCameraFocusId = m_dDebug_FocusObjects[nObjects - 1]->GetID();
				else
					m_Debug_ObjectCameraFocusId = m_dDebug_FocusObjects[i - 1]->GetID();

				Debug_ObjectCameraUpdate_UpdateFocus();
				break;
			}
		}
	}

}







void ICameraControlManager::Debug_UpdateObjectCameraTarget(int& Index) // FUNCTION: SHH 0x10492e40 // FUNCTION: SHH360 0x824ddd40
{	if (!m_dDebug_FocusObjects.Length())
	{
		Index = 0;
		return;
	}

	Index = MClamp(Index, 0, m_dDebug_FocusObjects.Length() - 1);
	m_Debug_ObjectCameraFocusId = m_dDebug_FocusObjects[Index]->GetID();
	Debug_ObjectCameraUpdate_UpdateFocus();
}





int ICameraControlManager::Debug_GetObjectCameraTarget() const // FUNCTION: SHH 0x10492f10 // FUNCTION: SHH360 0x824ddde8
{
	for (int i = 0, nFocusObjects = m_dDebug_FocusObjects.Length(); i < nFocusObjects; ++i)
	{
		if (m_Debug_ObjectCameraFocusId == m_dDebug_FocusObjects[i]->GetID())
		{
			return i;
		}
	}
	return 0;
}











void ICameraControlManager::SetCameraLocked(bool value) // FUNCTION: SHH 0x10492f90 // FUNCTION: SHH360 0x824db088
{
	if (value && value != m_IsCameraLocked)
	{
		m_LockedCameraMatrix = Mtx_GetWorld();
		m_LockedCameraFOV = m_camData.GetFov();
	}
	else
	{
		TMatrix4 cameraMatrix;

		if (TCamComAnimatedCamera::AnimatedCameraPlaying(true) && m_maxPriority < CAM_PRIO_LD)
		{
			cameraMatrix = TCamComAnimatedCamera::GetAnimatedCameraMatrix();
			m_camData.m_pos = cameraMatrix.rl;

			m_camData.m_foc = cameraMatrix.rl + cameraMatrix.rz;
		}
		else
		{
			m_camData.GetMat(cameraMatrix);
		}
		Mtx_SetWorld(cameraMatrix, true);
	}

	m_IsCameraLocked = value;
}




void ICameraControlManager::SetLockedCameraMatrix(const TMatrix4& LockedMatrix) // FUNCTION: SHH 0x104930d0 // FUNCTION: SHH360 0x824d7c48
{

	m_LockedCameraMatrix = LockedMatrix;

	if (!TGO::Interface_MasterCamera()->Debug_IsCameraLocked() &&
		!TGO::Interface_MasterCamera()->Debug_IsDebugMode())
	{
		if (m_IsCameraLocked)
			Mtx_SetWorld(LockedMatrix, true);
	}
}




float ICameraControlManager::GetFOVForRenderer() // FUNCTION: SHH 0x10493160 // FUNCTION: SHH360 0x824d7ce8
{
	if (m_IsFOVTemp)
	{
		m_IsFOVTemp = false;
		return m_LockedCameraFOV;
	}

	if (m_IsCameraLocked)
		return m_LockedCameraFOV;


	if (TGO::Cine_IsCutsceneRunning() && TGO::InTimeFreezeMode())
		return m_LockedCameraFOV;


	return m_camData.GetFov();
}




float ICameraControlManager::GetFOV() // FUNCTION: SHH 0x104931e0 // FUNCTION: SHH360 0x824d7d88
{
	if (m_IsFOVTemp)
		return m_LockedCameraFOV;

	if (m_IsCameraLocked)
		return m_LockedCameraFOV;

	return m_camData.GetFov();
}




void ICameraControlManager::AddScreenShake(IScreenShake* pShake) // FUNCTION: SHH 0x10493240 // FUNCTION: SHH360 0x824e5d30
{

	if (pShake)
	{
		m_activeScreenShakes.Add(pShake);
	}
}




void ICameraControlManager::RemoveScreenShake(IScreenShake* pShake) // FUNCTION: SHH 0x104932d0 // FUNCTION: SHH360 0x824e4900
{

	if (pShake)
	{
		if (m_activeScreenShakes.Contains(pShake))
		{
			m_activeScreenShakes.RemoveItem(pShake);
		}
	}
}



void ICameraControlManager::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x104933c0 // FUNCTION: SHH360 0x824ddec0
{
	if (IStandard->base.pIF->pDynamicParams->debugTest)
	{
		Log(TString("Changing camera matrix x from %.2f to %.2f (0x%08X)", Mtx_GetWorld().rl.x, input.rl.x, *(unsigned int*)&input.rl.x));
	}








	ASSERTMSG(input.ValidNumbers(), TErrorString("Mtx_SetWorld on object of type %s, id 0x%08x [<%.2f %.2f %.2f> <%.2f %.2f %.2f> <%.2f %.2f %.2f> <%.2f %.2f %.2f>]", GetScriptName(), id, input.rx.x, input.rx.y, input.rx.z, input.ry.x, input.ry.y, input.ry.z, input.rz.x, input.rz.y, input.rz.z, input.rl.x, input.rl.y, input.rl.z));

	const TVector* pVec = &input.rx;
	for (int i = 0; i < 3; ++i)
	{
		float lenSq = pVec->LengthSquared();
		// NOTE: Original uses && instead of || here (R36).
		if (lenSq < 0.96f && lenSq > 1.04f)
		{
			ASSERTMSG(FALSE, "Camera has abnormal scale present");
			TMatrix4 NewInput(input);
			NewInput.Normalize();
			IObject::Mtx_SetWorld(NewInput, bUpdateRigidBodies);
			return;
		}
		++pVec;
	}

	IObject::Mtx_SetWorld(input, bUpdateRigidBodies);
}






void ICameraControlManager::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x104937b0 // FUNCTION: SHH360 0x824de1b8
{

	if (IStandard->base.pIF->pDynamicParams->drawCameras)
	{
		int nCameras = m_dActiveCameras.Length();
		if (nCameras > 0)
		{
			for (int i = 0; i < nCameras; ++i)
				m_dActiveCameras[i].m_camera->RenderCameraDebug();
		}
		else if (m_pDefaultCamera)
			m_pDefaultCamera->RenderCameraDebug();
	}

}





void ICameraControlManager::GetControlInput() // FUNCTION: SHH 0x10493860 // FUNCTION: SHH360 0x824d7db0
{	if (m_IsCameraLocked || m_IsCameraInputLocked)
	{

		m_controlInput.m_bUsingMouse = false;
		m_controlInput.m_moveInput.Zero();
		m_controlInput.m_rotInput.Set(0.0f, 0.0f);
		m_controlInput.m_fovZoom.Set(0.0f, 0.0f);
	}
	else
		m_controlInput.GetInput(m_inputSmoothing);
}





void ICameraControlManager::GetCameraControlData(TCamData& newData) // FUNCTION: SHH 0x10493950 // FUNCTION: SHH360 0x824e2c80
{
	GetControlInput();
	ICameraControl* pPrimary = GetPrimaryCamera();
	m_maxPriority = (ECameraPriority)0;
	if (m_dActiveCameras.Length())
	{
		for (int i = m_dActiveCameras.Length() - 1; i >= 0; --i)
		{
			m_dActiveCameras[i].m_camera->GetCameraData(m_controlInput);
			if (m_maxPriority < m_dActiveCameras[i].m_camera->GetPriority())
				m_maxPriority = m_dActiveCameras[i].m_camera->GetPriority();
		}
	}
	else
	{
		m_pDefaultCamera->GetCameraData(m_controlInput);
		m_maxPriority = m_pDefaultCamera->GetPriority();
	}

	if (m_blender.IsActive() && m_blender.m_from && !m_blender.m_from->m_bTriggered)
	{
		m_blender.m_from->GetCameraData(m_controlInput);
		m_blender.m_from->SetCameraData(m_blender.m_from->GetCameraData());
	}

	ApplyBlending();

	if (m_dActiveCameras.Length())
	{
		for (int i = m_dActiveCameras.Length() - 1; i >= 0; --i)
		{
			m_dActiveCameras[i].m_camera->Event_PostBlendCamera(m_camData);
		}
	}
	else
	{
		m_pDefaultCamera->Event_PostBlendCamera(m_camData);
	}

	if (m_blender.IsActive() && m_blender.m_from && !m_blender.m_from->m_bTriggered)
	{
		m_blender.m_from->Event_PostBlendCamera(m_camData);
	}

	newData = m_camData;

	IObject* pPlayer = TGO::GetPlayer();
	if (pPlayer && m_bEnableTraceLineFading)
	{
		TVector focus = TGO::GetChestLocation(pPlayer);
		TCameraUtility::TraceLineFadeObjects(TGO::GetElapsedTimeThisFrame(), focus, newData.m_pos, 12.0f);
	}
}

























void ICameraControlManager::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10493d20 // FUNCTION: SHH360 0x824e0a38
{
	if (m_dActiveCameras.Length())
	{
		for (int i = m_dActiveCameras.Length() - 1; i >= 0; --i)
		{
			m_dActiveCameras[i].m_camera->ReceiveMessage(MessageId, pScriptMessage);
		}
	}
	else
	{
		m_pDefaultCamera->ReceiveMessage(MessageId, pScriptMessage);
	}
}




void ICameraControlManager::SetBlending(ICameraControl* oldPrimary) // FUNCTION: SHH 0x10493db0 // FUNCTION: SHH360 0x824e0ab0
{
	ICameraControl* newPrimary = GetPrimaryCamera();

	if (oldPrimary != newPrimary)
	{
		int bestScore = 0;
		TCameraControlBlenderData* bestBlender = 0;

		oldPrimary->FindBestBlender(oldPrimary, newPrimary, bestScore, &bestBlender);
		newPrimary->FindBestBlender(oldPrimary, newPrimary, bestScore, &bestBlender);


		bool bInstant = true;
		if (bestBlender) {
			if (m_blender.IsActive() && m_blender.StillTicking()) {

				m_blender.m_from->Event_BlendFinal(false);
				m_blender.m_to->Event_BlendFinal(true);
			}


			m_blender.Set(bestBlender->m_interpTime, oldPrimary, newPrimary, m_camData);

			bestBlender->m_effectData.m_duration = bestBlender->m_interpTime.GetDuration();


			m_effect.Set(bestBlender->m_effectData);

			bInstant = bestBlender->m_interpTime.GetType() == ITP_NONE;
		} if (bInstant) {
			m_blender.m_from->Event_BlendFinal(false);
			m_blender.m_to->Event_BlendFinal(true);
		}
	}



}



void ICameraControlManager::ApplyBlending() // FUNCTION: SHH 0x10493f80 // FUNCTION: SHH360 0x824e0c48
{

	ICameraControl* pCamera = GetPrimaryCamera();
	m_camData = pCamera->GetCameraData();

	if (m_blender.IsActive())
	{
		m_blender.GetData(m_camData);
	}
}



ICameraControl* ICameraControlManager::GetPrimaryCamera() // FUNCTION: SHH 0x10493fe0 // FUNCTION: SHH360 0x824de250
{

	if (m_dActiveCameras.Length())
		return m_dActiveCameras.Back().m_camera;
	else
		return m_pDefaultCamera;

}





bool ICameraControlManager::AddCamera(ICameraControl* pCamera) // FUNCTION: SHH 0x10494040 // FUNCTION: SHH360 0x824ea008
{





	if (pCamera == m_pDefaultCamera)
	{
		ICameraControl* pPrimary = GetPrimaryCamera();
		if (s_bBlendToNewCamera)
			SetBlending(pPrimary);
		else if (pPrimary != pCamera)
		{
			pPrimary->Event_BlendFinal(false);
			pCamera->Event_BlendFinal(true);
		}

		return true;
	}

	ICameraControl* pPrimary = GetPrimaryCamera();








	ECameraPriority priority = pCamera->GetPriority();
	TArray<TActiveCameraControl>::iterator it = m_dActiveCameras.Begin(), end = m_dActiveCameras.End();



	for (; it != end; ++it) {
		TActiveCameraControl& active = *it;
		if (priority < active.m_camera->GetPriority()) break;
	}



	m_dActiveCameras.Insert(it, TActiveCameraControl(pCamera));


	if (s_bBlendToNewCamera)
		SetBlending(pPrimary);
	else if (pPrimary != pCamera)
	{
		pPrimary->Event_BlendFinal(false);
		pCamera->Event_BlendFinal(true);
	}

	return true;
}



int ICameraControlManager::FindCamera(ICameraControl* pCamera) // FUNCTION: SHH 0x10494280 // FUNCTION: SHH360 0x824de2a0
{

	int index = -1;
	for (int i = 0, nCameras = m_dActiveCameras.Length(); i < nCameras; ++i)
	{
		if (m_dActiveCameras[i].m_camera == pCamera)
		{
			index = i;
			break;
		}
	}
	return index;
}


void ICameraControlManager::RemoveCamera(ICameraControl* pCamera) // FUNCTION: SHH 0x104942f0 // FUNCTION: SHH360 0x824e4988
{
	int i = FindCamera(pCamera);
	if (i >= 0)
	{
		ICameraControl* pPrimary = GetPrimaryCamera();

		m_dActiveCameras.Remove(i);

		if (s_bBlendToNewCamera)
		{
			SetBlending(pPrimary);
		}
		else
		{
			pPrimary->Event_BlendFinal(false);
			pCamera->Event_BlendFinal(true);
		}
		GetPrimaryCamera()->Reset(0.0f);
	}
}


void ICameraControlManager::Reset(float resetTime) // FUNCTION: SHH 0x10494390 // FUNCTION: SHH360 0x824e2fa8
{

	for (int i = 0, num = m_dActiveCameras.Length(); i < num; ++i)
		m_dActiveCameras[i].m_camera->Reset(resetTime);

	m_pDefaultCamera->Reset(resetTime);

	if (m_blender.IsActive())
	{
		m_blender.m_bActive = false;
		m_blender.m_from->Event_BlendFinal(false);
		m_blender.m_to->Event_BlendFinal(true);
	}

	m_activeScreenShakes.Reset();
}
void ICameraControlManager::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10494490 // FUNCTION: SHH360 0x824de370
{
	if (!m_dActiveCameras.IsEmpty())
	{
		for (int i = 0, nCameras = m_dActiveCameras.Length(); i < nCameras; ++i)
			m_dActiveCameras[i].m_camera->GetDebugStrings(dStrings);
	}
	else
	{
		m_pDefaultCamera->GetDebugStrings(dStrings);
	}
}
#ifdef _XBOX
void ICameraControlManager::GetCameraInput(bool& isMouse, TVector& move, TVector2& rot, TVector2& fovZoom, bool bFirstPerson, bool bBuffered, INPUT_STREAM eIS) // FUNCTION: SHH360 0x824d7e10
#else
void ICameraControlManager::GetCameraInput(bool& isMouse, TVector& move, TVector2& rot, TVector2& fovZoom, bool bFirstPerson, bool bBuffered, unsigned char eIS) // FUNCTION: SHH 0x10494540
#endif
{
	isMouse = false;

	TInputStreamId CameraInputStream;
#ifdef _XBOX
	if (eIS != INPUT_STREAM_INVALID)
#else
	if (eIS < 4)
#endif
		CameraInputStream = eIS;
	else
		CameraInputStream = (TInputStreamId)IStandard->base.pIF->pDynamicParams->inputstream;

	move.x = 0.0f; move.y = 0.0f; move.z = 0.0f;
	rot.x = 0.0f; rot.y = 0.0f;
	fovZoom.x = 0.0f; fovZoom.y = 0.0f;

	TCommandManager* pComMan = static_cast<TCommandManager*>(TCommandManager::GetSingleton());

	const TCommandState& ComUp = pComMan->GetCommandState(CameraInputStream, TCommandId(0), bBuffered, 0);
	const TCommandState& ComDown = pComMan->GetCommandState(CameraInputStream, TCommandId(1), bBuffered, 0);
	const TCommandState& ComRight = pComMan->GetCommandState(CameraInputStream, TCommandId(3), bBuffered, 0);
	const TCommandState& ComLeft = pComMan->GetCommandState(CameraInputStream, TCommandId(2), bBuffered, 0);
	const TCommandState& CameraX = pComMan->GetCommandState(CameraInputStream, TCommandId(0x13), bBuffered, 0);
	const TCommandState& CameraY = pComMan->GetCommandState(CameraInputStream, TCommandId(0x14), bBuffered, 0);

	if (CameraX.m_Info.m_device == 1 || CameraY.m_Info.m_device == 1)
		isMouse = true;

	if (MAbs(ComUp.m_Info.m_value) > 0.0)
		move.z = ComUp.m_Info.m_value;
	else if (MAbs(ComDown.m_Info.m_value) > 0.0)
		move.z = ComDown.m_Info.m_value;

	if (MAbs(ComRight.m_Info.m_value) > 0.0)
		move.x = ComRight.m_Info.m_value;
	else if (MAbs(ComLeft.m_Info.m_value) > 0.0)
		move.x = ComLeft.m_Info.m_value;

	rot.x = CameraX.m_Info.m_value;
	rot.y = CameraY.m_Info.m_value;

#ifdef _XBOX
	if (IStandard->base.pIF->pDynamicParams->cameraInvertThirdVert)
		rot.y *= -1.0f;

	if (IStandard->base.pIF->pDynamicParams->cameraInvertThirdHoriz)
		rot.x *= -1.0f;
#else
	if (IStandard->base.pIF->pDynamicParams->cameraInvertThirdVert)
		rot.y *= -1.0;

	if (IStandard->base.pIF->pDynamicParams->cameraInvertThirdHoriz)
		rot.x *= -1.0;
#endif
}




void ICameraControlManager::PrecacheDefaultCameras() // FUNCTION: SHH 0x10494870 -- TArray<TFileName> dSearchBinary ctor not inlined by VC8 /Ob1 with pRes // FUNCTION: SHH360 0x824e8960
{
	TArray<TFileName> dSearchBinary;
	TFileName PathFilename("gameinfo\\camera\\*.*", LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
	{
		if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, 0x29, dSearchBinary))
		{
			for (int i = 0; i < dSearchBinary.Length(); ++i)
			{
				IStandard->base.pIF->pRes->PreCache(dSearchBinary[i], 0x29, 0);
				ICameraControl tempCamera;
				TXMLDataLoader::XML_Deserialize("Camera", tempCamera, dSearchBinary.At(i), true);

				tempCamera.PreCache();
			}
		}
	}

	TArray<TFileName> dSearchText;
	if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, 0x15, dSearchText))
	{
		for (int i = 0; i < dSearchText.Length(); ++i)
		{
			bool bFound = false;
			for (int j = 0; j < dSearchBinary.Length(); ++j)
			{
				if (StrICmp(dSearchBinary[j].GetFile(REMOVE_EXT), dSearchText[i].GetFile(REMOVE_EXT)) == 0)
					bFound = true;
			}
			if (!bFound)
			{
				IStandard->base.pIF->pRes->PreCache(dSearchText[i], 0x15, 0);
				ICameraControl tempCamera;
				TXMLDataLoader::XML_Deserialize("Camera", tempCamera, dSearchText.At(i), true);
				tempCamera.PreCache();
			}
		}
	}
}



void ICameraControlManager::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10494c50 // FUNCTION: SHH360 0x824e3110
{
	switch (eEvent)
	{
	case MAPEVENT_Unload:
		SetCameraLocked(false);
		m_dActiveCameras.Reset();
		break;
	}
}


void ICameraControlManager::AddDefaultCameras() // FUNCTION: SHH 0x10494c90 // MATCH-PENDING: R17, the code-free `if (0) {}` stands where X360 _d lines 1741-1743 have no code; without it the registers from the dSearchText query on rotate one step off // FUNCTION: SHH360 0x824e8da0
{
	bool bDefaultCameraFound = false;

	m_dActiveCameras.Clear();
	m_dDefaultCameras.Clear();


	TArray<TFileName> dSearch;
	TFileName PathFilename("gameinfo\\camera\\*.*", LOWERCASE);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
	{
		IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, 0x29, dSearch);
	}
	if (0) {}
	TArray<TFileName> dSearchText;
	if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, 0x15, dSearchText))
	{
		for (int i = 0; i < dSearchText.Length(); ++i)
		{
			bool bFound = false;
			for (int j = 0; j < dSearch.Length(); ++j)
			{
				if (StrICmp(dSearch[j].GetFile(REMOVE_EXT), dSearchText[i].GetFile(REMOVE_EXT)) == 0)
					bFound = true;
			}

			if (!bFound)
			{
				dSearch.Add(dSearchText.At(i));
			}
		}
	}

	for (int i = 0; i < dSearch.Length(); ++i)
	{


		ICameraControl* pNewCamera = static_cast<ICameraControl*>(TGO::Object_SpawnBegin(ICameraControl::GetClassScriptDef()));
		ASSERT(pNewCamera);


		TXMLDataLoader::XML_Deserialize("Camera", *pNewCamera, dSearch.At(i), true);

		if (!TGO::Object_SpawnEnd(pNewCamera, NULL, m4Identity, true))
			continue;


		AddDefaultCamera(pNewCamera);


		if (StrICmp("default", pNewCamera->m_name.GetBufPtr()) == 0)
		{
			m_pDefaultCamera = pNewCamera;
			bDefaultCameraFound = true;
		}
	}



	if (!bDefaultCameraFound)
	{


		m_pDefaultCamera = static_cast<ICameraControl*>(TGO::Object_SpawnBegin(ICameraControl::GetClassScriptDef()));
		ASSERT(m_pDefaultCamera);
		m_pDefaultCamera->m_name.Set("default");
		m_pDefaultCamera->AddDefaultPrimaryFocus();
		m_pDefaultCamera->AddComponent(3);
		m_pDefaultCamera->AddComponent(7);

		m_pDefaultCamera->AddComponent(9);

		if (TGO::Object_SpawnEnd(m_pDefaultCamera, NULL, m4Identity, true))
			AddDefaultCamera(m_pDefaultCamera);
		else
			m_pDefaultCamera = NULL;
	}




	InitCombatEffectCamera();
}



void ICameraControlManager::ReloadDefaultCameras() // FUNCTION: SHH 0x10495130 // FUNCTION: SHH360 0x824e9328
{
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
		return;

	IEngine()->Res()->BeginDebugLock();

	int activeCameraNdx = -1;
	for (int i = 0; i < m_dDefaultCameras.Length(); ++i)
	{
		ICameraControl* pCamera = m_dDefaultCameras[i];
		if (pCamera->m_bTriggered)
		{
			activeCameraNdx = i;
			break;
		}
	}

	for (int i = 0; i < m_dDefaultCameras.Length(); ++i)
	{
		ICameraControl* pCamera = m_dDefaultCameras[i];
		TFileName PathFilename(TString("gameinfo\\camera\\%s.xml", pCamera->m_name.GetBufPtr()), LOWERCASE);
		if (!IEngine()->Res()->QueryResourceExists(PathFilename, 0x15))
			continue;

		pCamera->m_dComponentList.Reset();
		TXMLDataLoader::XML_Deserialize("Camera", *pCamera, PathFilename, false);

		for (int ii = pCamera->m_dComponentList.Length() - 1; ii >= 0; --ii)
		{
			if (pCamera->m_dComponentList[ii].GetData())
				pCamera->m_dComponentList[ii].GetData()->Init(pCamera);
			else
				pCamera->m_dComponentList.Remove(ii);
		}
	}

	for (int i = 0; i < m_dDefaultCameras.Length(); ++i)
	{
		ICameraControl* pCamera = m_dDefaultCameras[i];
		if (i == activeCameraNdx)
		{
			pCamera->UnTrigger();
			pCamera->Trigger();
		}
		else
		{
			pCamera->UnTrigger();
		}
	}

	IEngine()->Res()->EndDebugLock();
}
















void ICameraControlManager::AddDefaultCamera(ICameraControl* pCamera) // FUNCTION: SHH 0x104954a0 // FUNCTION: SHH360 0x824e4a80
{
	m_dDefaultCameras.Add(pCamera);
}




void ICameraControlManager::SetDefaultCamera(ICameraControl* newDefault) // FUNCTION: SHH 0x104954c0 // FUNCTION: SHH360 0x824e3150
{

	if (!newDefault)
		return;


	if (m_pDefaultCamera)
	{
		m_dDefaultCameras.RemoveItem(m_pDefaultCamera);

		if (m_pDefaultCamera == m_blender.m_from)
		{
			m_blender.m_from = 0;
			m_blender.m_bActive = false;
		}

		TGO::Object_Destroy(m_pDefaultCamera, 0, TGDamage(), false);
		m_pDefaultCamera = 0;
	}


	m_pDefaultCamera = newDefault;
	m_pDefaultCamera->m_priority = CAM_PRIO_NAV;
}



ICameraControl* ICameraControlManager::FindDefaultCamera(const char* queryName) // FUNCTION: SHH 0x104955a0 // FUNCTION: SHH360 0x824de408
{
	for (int i = 0, nCameras = m_dDefaultCameras.Length(); i < nCameras; ++i)
	{
		if (StrICmp(m_dDefaultCameras[i]->m_name.GetBufPtr(), queryName) == 0)
		{
			return m_dDefaultCameras[i];
		}
	}

	return 0;
}




void ICameraControlManager::TriggerDefaultCamera(const char* queryName, bool shouldUntriggerAllOthers, bool bSmoothTransition) // FUNCTION: SHH 0x10495630 // FUNCTION: SHH360 0x824de530
{
	if (mPendingUnTrigger && StrICmp(queryName, mPendingUnTriggerName) == 0)
	{
		mPendingUnTrigger = false;
		return;
	}





	ICameraControl* pCamera = FindDefaultCamera(queryName);

	s_bBlendToNewCamera = bSmoothTransition;

	if (pCamera)
		SendTrigger(pCamera, false);

	if (shouldUntriggerAllOthers)
	{
		for (int i = 0, num = m_dDefaultCameras.Length(); i < num; ++i)
		{
			if (m_dDefaultCameras[i]->m_bTriggered && m_dDefaultCameras[i] != pCamera)
			{
				SendTrigger(m_dDefaultCameras[i], true);
			}
		}
	}
	else if (mPendingUnTrigger)
	{

		if (mPendingUnTriggerCamera)
		{
			SendTrigger(mPendingUnTriggerCamera, true);
		}
		mPendingUnTrigger = false;
	}



	s_bBlendToNewCamera = true;
}






void ICameraControlManager::UnTriggerDefaultCamera(const char* queryName) // FUNCTION: SHH 0x104957a0 // FUNCTION: SHH360 0x824de6a0
{





	mPendingUnTrigger = true;
	mPendingUnTriggerName = const_cast<char*>(queryName);
	mPendingUnTriggerCamera = FindDefaultCamera(queryName);


}



void ICameraControlManager::PushDefaultCamera(const char* queryName) // FUNCTION: SHH 0x104957e0 // FUNCTION: SHH360 0x824e4ab0
{
	int numActive = 0;
	for (int i = 0, num = m_dDefaultCameras.Length(); i < num; ++i)
	{
		if (m_dDefaultCameras[i]->m_bTriggered)
		{
			++numActive;
			if (numActive == 1)
			{
				const char* cameraName = m_dDefaultCameras[i]->GetName();
				m_cameraStack.Push(cameraName);
			}
		}
	}

	ASSERT(numActive == 1);
	TriggerDefaultCamera(queryName, true, true);
}



void ICameraControlManager::PopDefaultCamera() // FUNCTION: SHH 0x104958f0 // FUNCTION: SHH360 0x824e3200
{
	ASSERT(!m_cameraStack.IsEmpty());
	if (m_cameraStack.Top())
	{
		TriggerDefaultCamera(m_cameraStack.Top(), true, true);
		m_cameraStack.Pop();
	}
}


bool ICameraControlManager::IsDefaultCameraActive(const char* queryName) // FUNCTION: SHH 0x10495980 // FUNCTION: SHH360 0x824de6e0
{
	ICameraControl* pCamera = FindDefaultCamera(queryName);
	return pCamera && pCamera->m_bTriggered;
}



void ICameraControlManager::Prop_SerializeControllerItems(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104959d0 // FUNCTION: SHH360 0x824e32a8
{
	pScriptDef->Prop_Controller_AddNull("None");
	TCamComPrimaryFocusList tCamComPrimaryFocusList;
	TCamComPositioning tCamComPositioning;
	TCamComConstrainDistance tCamComConstrainDistance;
	TCamComConstrainPosition tCamComConstrainPosition;
	TCamComConstrainRotation tCamComConstrainRotation;
	TCamComConstrainFOV tCamComConstrainFOV;
	TCamComControlOrientation tCamComControlOrientation;
	TCamComControlPivot tCamComControlPivot;
	TCamComCollideGeometry tCamComCollideGeometry;
	TCamComSmoothing tCamComSmoothing;
	TCamComFraming tCamComFraming;
	TCamComLookAhead tCamComLookAhead;
	TCamComBlending tCamComBlending;
	TCamComFirstPerson tCamComFirstPerson;
	TCamComAnimatedCamera tCamComAnimatedCamera;
	TCamComOmniNavigation tCamComOmniNavigation;

	pScriptDef->Prop_Controller_Add_("Focus Primary", tCamComPrimaryFocusList, __FILE__, __LINE__)->SetHelpText("List of primary focus objects");
	pScriptDef->Prop_Controller_Add_("Positioning", tCamComPositioning, __FILE__, __LINE__)->SetHelpText("The type of positioning method to use. Most camera controls will use one of these.");
	pScriptDef->Prop_Controller_Add_("Constrain Distance", tCamComConstrainDistance, __FILE__, __LINE__)->SetHelpText("Constrain the distance between the camera and the primary focal point");
	pScriptDef->Prop_Controller_Add_("Constrain Position", tCamComConstrainPosition, __FILE__, __LINE__)->SetHelpText("Constrain the position to any bound type or keyframed rail");
	pScriptDef->Prop_Controller_Add_("Constrain Rotation", tCamComConstrainRotation, __FILE__, __LINE__)->SetHelpText("Constrain the rotation using the orientation of the camera control object or a helper object");
	pScriptDef->Prop_Controller_Add_("Constrain FOV", tCamComConstrainFOV, __FILE__, __LINE__)->SetHelpText("Constrain the FOV");
	pScriptDef->Prop_Controller_Add_("Control Orientation", tCamComControlOrientation, __FILE__, __LINE__)->SetHelpText("Control the orientation using the right stick");
	pScriptDef->Prop_Controller_Add_("Control Pivot", tCamComControlPivot, __FILE__, __LINE__)->SetHelpText("Control the camera pivot using the right stick");
	pScriptDef->Prop_Controller_Add_("Collide Geometry", tCamComCollideGeometry, __FILE__, __LINE__)->SetHelpText("Trace a line from focus to position to check for collision with geometry");
	pScriptDef->Prop_Controller_Add_("Smoothing", tCamComSmoothing, __FILE__, __LINE__)->SetHelpText("Apply smoothing latency to camera motion and fov");
	pScriptDef->Prop_Controller_Add_("Framing", tCamComFraming, __FILE__, __LINE__)->SetHelpText("Frame Focal objects by dollying or fov zooming the camera");
	pScriptDef->Prop_Controller_Add_("Look Ahead", tCamComLookAhead, __FILE__, __LINE__)->SetHelpText("Look ahead of player to reveal more screen space");
	pScriptDef->Prop_Controller_Add_("Blending", tCamComBlending, __FILE__, __LINE__)->SetHelpText("Set blending behavior between two camera control objects");
	pScriptDef->Prop_Controller_Add_("FirstPerson", tCamComFirstPerson, __FILE__, __LINE__)->SetHelpText("First person component");
	pScriptDef->Prop_Controller_Add_("[ignore]", tCamComPrimaryFocusList, __FILE__, __LINE__)->SetHelpText("Do not use.");
	pScriptDef->Prop_Controller_Add_("[AnimatedCamera-ignore]", tCamComAnimatedCamera, __FILE__, __LINE__)->SetHelpText("Component to support camera animations. Do not use.");
	pScriptDef->Prop_Controller_Add_("[OmniNavigation-ignore]", tCamComOmniNavigation, __FILE__, __LINE__)->SetHelpText("Component to support omni navigation camera. Do not use.");
}




#define DESTROY_CAMERA_TRAIT(Id, Component) case Id: if (TraitDestroy.GetData()) Component::Destructor(TraitDestroy.GetData()); TraitDestroy.SetData(0, 0); break;
#define CONSTRUCT_CAMERA_TRAIT(Id, Component) case Id: TraitConstruct.SetData(Id, Component::Constructor()); ASSERT(TraitConstruct.GetData()); break;
void ICameraControlManager::SetTrait(unsigned int nTrait, TCameraControlComponentController& Dst) // FUNCTION: SHH 0x10496030 // FUNCTION: SHH360 0x824db1e8
{
	TCameraControlComponentController& TraitDestroy = Dst;
	switch (TraitDestroy.GetTrait()) {
	case 0: TraitDestroy.SetData(0, 0); break;
		DESTROY_CAMERA_TRAIT(1, TCamComPrimaryFocusList)
		DESTROY_CAMERA_TRAIT(2, TCamComPositioning)
		DESTROY_CAMERA_TRAIT(3, TCamComConstrainDistance)
		DESTROY_CAMERA_TRAIT(4, TCamComConstrainPosition)
		DESTROY_CAMERA_TRAIT(5, TCamComConstrainRotation)
		DESTROY_CAMERA_TRAIT(6, TCamComConstrainFOV)
		DESTROY_CAMERA_TRAIT(7, TCamComControlOrientation)
		DESTROY_CAMERA_TRAIT(8, TCamComControlPivot)
		DESTROY_CAMERA_TRAIT(9, TCamComCollideGeometry)
		DESTROY_CAMERA_TRAIT(10, TCamComSmoothing)
		DESTROY_CAMERA_TRAIT(11, TCamComFraming)
		DESTROY_CAMERA_TRAIT(12, TCamComLookAhead)
		DESTROY_CAMERA_TRAIT(13, TCamComBlending)
		DESTROY_CAMERA_TRAIT(14, TCamComFirstPerson)
		DESTROY_CAMERA_TRAIT(16, TCamComAnimatedCamera)
		DESTROY_CAMERA_TRAIT(17, TCamComOmniNavigation)
	default: TraitDestroy.SetData(0, 0); break;
	}
	TCameraControlComponentController& TraitConstruct = Dst;

	TraitConstruct.SetData(nTrait, 0);

	switch (TraitConstruct.GetTrait()) {
	case 0: TraitConstruct.SetData(0, 0); break;
		CONSTRUCT_CAMERA_TRAIT(1, TCamComPrimaryFocusList)
		CONSTRUCT_CAMERA_TRAIT(2, TCamComPositioning)
		CONSTRUCT_CAMERA_TRAIT(3, TCamComConstrainDistance)
		CONSTRUCT_CAMERA_TRAIT(4, TCamComConstrainPosition)
		CONSTRUCT_CAMERA_TRAIT(5, TCamComConstrainRotation)
		CONSTRUCT_CAMERA_TRAIT(6, TCamComConstrainFOV)
		CONSTRUCT_CAMERA_TRAIT(7, TCamComControlOrientation)
		CONSTRUCT_CAMERA_TRAIT(8, TCamComControlPivot)
		CONSTRUCT_CAMERA_TRAIT(9, TCamComCollideGeometry)
		CONSTRUCT_CAMERA_TRAIT(10, TCamComSmoothing)
		CONSTRUCT_CAMERA_TRAIT(11, TCamComFraming)
		CONSTRUCT_CAMERA_TRAIT(12, TCamComLookAhead)
		CONSTRUCT_CAMERA_TRAIT(13, TCamComBlending)
		CONSTRUCT_CAMERA_TRAIT(14, TCamComFirstPerson)
		CONSTRUCT_CAMERA_TRAIT(16, TCamComAnimatedCamera)
		CONSTRUCT_CAMERA_TRAIT(17, TCamComOmniNavigation)

	default: TraitConstruct.SetData(-1, 0); break;
	} }
#undef CONSTRUCT_CAMERA_TRAIT
#undef DESTROY_CAMERA_TRAIT
// The copy cases repeat the same assertion and typed assignment.
#define COPY_CAMERA_TRAIT(Id, Component) case Id: { ASSERT(CopyTraitDst.GetData()); *static_cast<Component*>(CopyTraitDst.GetData()) = static_cast<const Component&>(CopyTraitSrc); } break;
void ICameraControlManager::CopyTrait(const unsigned int Trait, const TCameraControlComponentBase& Src, TCameraControlComponentController& Dst) // FUNCTION: SHH 0x10496d80 // FUNCTION: SHH360 0x824ea578
{
	const TCameraControlComponentBase& CopyTraitSrc = Src;
	TCameraControlComponentController& CopyTraitDst = Dst;

	// R36: the original has a lone break before the first case (X360 _d line 2148 holds its one branch).
	SetTrait(Trait, CopyTraitDst); switch (Trait) { break;

		COPY_CAMERA_TRAIT(1, TCamComPrimaryFocusList)
		COPY_CAMERA_TRAIT(2, TCamComPositioning)
		COPY_CAMERA_TRAIT(3, TCamComConstrainDistance)
		COPY_CAMERA_TRAIT(4, TCamComConstrainPosition)
		COPY_CAMERA_TRAIT(5, TCamComConstrainRotation)
		COPY_CAMERA_TRAIT(6, TCamComConstrainFOV)
		COPY_CAMERA_TRAIT(7, TCamComControlOrientation)
		COPY_CAMERA_TRAIT(8, TCamComControlPivot)
		COPY_CAMERA_TRAIT(9, TCamComCollideGeometry)
		COPY_CAMERA_TRAIT(10, TCamComSmoothing)
		COPY_CAMERA_TRAIT(11, TCamComFraming)
		COPY_CAMERA_TRAIT(12, TCamComLookAhead)
		COPY_CAMERA_TRAIT(13, TCamComBlending)
		COPY_CAMERA_TRAIT(14, TCamComFirstPerson)
		COPY_CAMERA_TRAIT(16, TCamComAnimatedCamera)
		COPY_CAMERA_TRAIT(17, TCamComOmniNavigation)
	}

}
#undef COPY_CAMERA_TRAIT

void ICameraControlManager::SortCameras() // FUNCTION: SHH 0x10497500 // FUNCTION: SHH360 0x824e0d40
{
	struct TInline
	{
		static int SortCameras(TActiveCameraControl* pCamera1, TActiveCameraControl* pCamera2) // FUNCTION: SHH 0x10497550 // FUNCTION: SHH360 0x824d8000
		{
			return pCamera1->m_camera->m_priority > pCamera2->m_camera->m_priority;
		}
	};

	ICameraControl* pOldPrimary = GetPrimaryCamera();

	if (m_dActiveCameras.Length())
	{
		typedef int (*TCompare)(const TActiveCameraControl*, const TActiveCameraControl*);
		m_dActiveCameras.Sort(reinterpret_cast<TCompare>(TInline::SortCameras));
	}
	SetBlending(pOldPrimary);
}







void ICameraControlManager::InitCombatEffectCamera() // FUNCTION: SHH 0x10497580 // FUNCTION: SHH360 0x824de9b8
{
	ICameraControl* pCamera = FindDefaultCamera("combateffect");
	if (pCamera)
		pCamera->m_priority = CAM_PRIO_SPECIAL;
}





void ICameraControlManager::SetCombatEffectCamera(bool bOn, float zoomLevel, float distVsFOV, float interpTime, bool bIncludePlayer, float playerYOff, ICharacter* pEnemy, float enemyYOff, float maxRelDegrees) // FUNCTION: SHH 0x104975b0 // FUNCTION: SHH360 0x824e9a48
{
	ICameraControl* pCamera = FindDefaultCamera("combateffect");

	if (pCamera && bOn != pCamera->m_bTriggered)
	{



	if (bOn)
	{

		TCameraControlComponentBase* pComp = pCamera->FindComponent(1);

		TCamComPrimaryFocusList* pFocusList = static_cast<TCamComPrimaryFocusList*>(pComp);
		pFocusList->m_dFocusList.Clear();
		if (bIncludePlayer)
		{
			TPrimaryFocus pf;
			IObject* pPlayer = TGO::GetPlayer();
			pf.m_point.m_pObject = pPlayer;
			pf.m_point.m_objId = pPlayer->GetID();
			pf.m_point.m_offset.Get().y = playerYOff;
			pFocusList->m_dFocusList.Add(pf);
		}

		if (pEnemy)
		{
			TPrimaryFocus pf;
			pf.m_point.m_pObject = pEnemy;
			pf.m_point.m_objId = pEnemy->GetID();
			pf.m_point.m_offset.Get().y = enemyYOff;
			pFocusList->m_dFocusList.Add(pf);
		}
		if (bIncludePlayer && pEnemy)
		{
			TPrimaryFocus& pf0 = pFocusList->m_dFocusList[0];
			TPrimaryFocus& pf1 = pFocusList->m_dFocusList[1];
			pf0.m_point.Update();
			pf1.m_point.Update();


			TVector p0; pf0.m_point.GetPoint(p0);
			TVector p1; pf1.m_point.GetPoint(p1);
			TVector camPos = m_camData.m_pos;
			p0.y = p1.y = camPos.y = 0.0f;

			TVector mid = (p0 + p1) * 0.5f;
			TVector toCam = mid - camPos; toCam.Normalize();
			TVector between = p1 - p0; between.Normalize();
#ifdef _XBOX
			float angle = 90.0f - MACos(MAbs(toCam ^ between)) * 57.29578f;
#else
			float dot = between.x * toCam.x + between.y * toCam.y + between.z * toCam.z;
			float angle = 90.0f - (acosf(MClamp(MAbs(dot), -1.0f, 1.0f)) * 57.29578f);
#endif
			if (angle > maxRelDegrees)
				return;
		}

		pComp = pCamera->FindComponent(11);
		TCamComFraming* pFraming = static_cast<TCamComFraming*>(pComp);
		pFraming->m_distVsFov = distVsFOV;
		pFraming->m_frameSize = zoomLevel;
		pComp = pCamera->FindComponent(13);
		TCamComBlending* pBlending = static_cast<TCamComBlending*>(pComp);
		TCameraControlBlenderData& blendData = pBlending->m_dBlenderList[0];
		blendData.m_interpTime.Set(ITP_FASTSLOW, interpTime);
	}
	SendTrigger(pCamera, !bOn); } }




void ICameraControlManager::TickCombatEffectCamera(float elapsed) // FUNCTION: SHH 0x10497d60 // FUNCTION: SHH360 0x824d8028
{
}























// The macro expands one component type per line in the controller.
#define CAMERA_COMPONENT(Name) \
	if (!StrICmp(name, TCamCom##Name::XML_GetName())) \
	{ \
		TCameraControlComponentBase* p = new TCamCom##Name; \
		p->XML_Serialize(f); \
		return p; \
	}
TCameraControlComponentBase* ICameraControlManager::SetupInstanceController(TXMLPropertyFormatter& f, const char* name) // FUNCTION: SHH 0x10497d70 // FUNCTION: SHH360 0x824d8030
{
	CAMERA_COMPONENT(PrimaryFocusList)
	CAMERA_COMPONENT(Positioning)
	CAMERA_COMPONENT(ConstrainDistance)
	CAMERA_COMPONENT(ConstrainPosition)
	CAMERA_COMPONENT(ConstrainRotation)
	CAMERA_COMPONENT(ConstrainFOV)
	CAMERA_COMPONENT(ControlOrientation)
	CAMERA_COMPONENT(ControlPivot)
	CAMERA_COMPONENT(CollideGeometry)
	CAMERA_COMPONENT(Smoothing)
	CAMERA_COMPONENT(Framing)
	CAMERA_COMPONENT(LookAhead)
	CAMERA_COMPONENT(Blending)
	CAMERA_COMPONENT(FirstPerson)
	CAMERA_COMPONENT(AnimatedCamera)
	CAMERA_COMPONENT(OmniNavigation)
	return 0;
}






INSTANCE_IMPLEMENT(ICameraControl, IEntity) // FUNCTION: SHH 0x10498650 // FUNCTION: SHH 0x10498660 // FUNCTION: SHH 0x10498670 // FUNCTION: SHH 0x10498680 // FUNCTION: SHH 0x10498690 // FUNCTION: SHH360 0x824d84d8 // FUNCTION: SHH360 0x824d84e8 // FUNCTION: SHH360 0x824d84f8 // FUNCTION: SHH360 0x824d8500 // FUNCTION: SHH360 0x824d8510




ICameraControl::ICameraControl() // FUNCTION: SHH 0x104986d0 // FUNCTION: SHH360 0x824e36e8
{
	managerFlags |= MANAGERFLAG_UNK80 | 0x80000;
	m_bTriggered = false;
	m_controlledTriggerCount = 0;
	m_preset = 0;
	m_oldPreset = -1;
	m_bFirstTime = true;
	m_priority = CAM_PRIO_LD;

	m_timerGroup = 25;
}

ICameraControl::~ICameraControl() // FUNCTION: SHH 0x104987e0 // FUNCTION: SHH360 0x824e38e8
{
	for (int i = m_dComponentList.Length() - 1; i >= 0; --i)
	{
		if (m_dComponentList[i].GetData())
		{
			ICameraControlManager::GetCameraControlManager()->SetTrait(-1, m_dComponentList[i]);
		}
	}

	m_dComponentList.Clear();




	ClearAndDelete(dComponentList);

}

bool ICameraControl::Init() // FUNCTION: SHH 0x10498930 // FUNCTION: SHH360 0x824e4c78
{




	bool bAddAnimatedCamera = true;

	for (int i = m_dComponentList.Length() - 1; i >= 0; --i)
	{
		TCamComAnimatedCamera* pAnimatedCamera = rtti_cast<TCamComAnimatedCamera>(m_dComponentList[i].GetData());

		if (pAnimatedCamera)
		{
			bAddAnimatedCamera = false;
			break;
		}
	}
	if (bAddAnimatedCamera)

		AddComponent(0x10); // TCamComAnimatedCamera::GetComponentId



	for (int i = m_dComponentList.Length() - 1; i >= 0; --i)
	{
		if (m_dComponentList[i].GetData())
			m_dComponentList[i].GetData()->Init(this);
		else
			m_dComponentList.Remove(i);
	}
	return IEntity::Init();
}

// FUNCTION: SHH 0x1049f830 ??_EICameraControl@@UAEPAXI@Z // FUNCTION: SHH360 0x824e4c28

void ICameraControl::PreCache() // FUNCTION: SHH 0x10498a60 // FUNCTION: SHH360 0x824de9f0
{


	for (int i = m_dComponentList.Length() - 1; i >= 0; --i)
	{
		if (m_dComponentList[i].GetData())
			m_dComponentList[i].GetData()->PreCache(this);
	}
}



void ICameraControl::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10498af0 // FUNCTION: SHH360 0x824d8540
{
	if (m_bTriggered)
		m_elapsed += params.elapsed;
}








int ICameraControl::SlayEd_Tick(float elapsed) // FUNCTION: SHH 0x10498b30
{
	int flags = 0;
	if (CheckForPresetSwitch())
		flags |= 2;
	return IInstance::SlayEd_Tick(elapsed) | flags;
}
bool ICameraControl::ValidTouch(IObject* pObject) // FUNCTION: SHH 0x10498b80 // FUNCTION: SHH360 0x824deb08
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
	return pCharacter == TGO::GetPlayer();
}


void ICameraControl::Trigger() // FUNCTION: SHH 0x10498bb0 // FUNCTION: SHH360 0x824ea408
{
	if (!m_bTriggered)
	{



		bool bAdded = TGO::GetCameraManager()->AddCamera(this);
		if (bAdded)
		{
			TriggerComponents();

			m_bFirstTime = true;
			m_bTriggered = true;
			m_elapsed = 0.0f;
		}
	}
}


void ICameraControl::TriggerComponents() // FUNCTION: SHH 0x10498c20 // FUNCTION: SHH360 0x824deb80
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		m_dComponentList[i].GetData()->Trigger();
	}
}



void ICameraControl::UnTrigger() // FUNCTION: SHH 0x10498c90 // FUNCTION: SHH360 0x824e4ea8
{
	if (m_bTriggered)
	{



		TGO::GetCameraManager()->RemoveCamera(this);
		UnTriggerComponents();
		m_bTriggered = false;
	}
}



void ICameraControl::UnTriggerComponents() // FUNCTION: SHH 0x10498ce0 // FUNCTION: SHH360 0x824dec40
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		m_dComponentList[i].GetData()->UnTrigger();
	}
}



void ICameraControl::ControlledTrigger(ICameraControlTriggerBound* pCameraControlTriggerBound) // FUNCTION: SHH 0x10498d50 // FUNCTION: SHH360 0x824d8560
{
	++m_controlledTriggerCount;
	if (m_controlledTriggerCount == 1)
		Trigger();
}


void ICameraControl::ControlledUnTrigger(ICameraControlTriggerBound* pCameraControlTriggerBound) // FUNCTION: SHH 0x10498d90 // FUNCTION: SHH360 0x824d8588
{
	--m_controlledTriggerCount;
	if (m_controlledTriggerCount == 0)
		UnTrigger();
}


void ICameraControl::Prop_Serialize() // FUNCTION: SHH 0x10498dd0 // FUNCTION: SHH360 0x824d85b0
{

	GetClassScriptDef()->Prop_AddDrp("Preset", reinterpret_cast<unsigned int&>(m_preset), 0, g_pPresetDesc, 9)->SetHelpText("Switch to a preset (all current settings will be lost when you switch this)")->nSlayEdPropType = 0x102;


	GetClassScriptDef()->Prop_ControllerList_Begin_("Component", reinterpret_cast<TArray<TControllerInterface<int, void> >&>(m_dComponentList), ICameraControlManager::GetCameraControlManager()->Prop_SerializeNumberOfControllerItems(), 0, __FILE__, __LINE__);
	ICameraControlManager::GetCameraControlManager()->Prop_SerializeControllerItems(GetClassScriptDef());
	GetClassScriptDef()->Prop_Controller_End();

	IObject::Prop_Serialize();















}


struct TCameraControlController
{
	TCameraControlComponentBase* operator()(TXMLPropertyFormatter& f, const char* name) const { return ICameraControlManager::GetCameraControlManager()->SetupInstanceController(f, name); }
};





void ICameraControl::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10498eb0 // FUNCTION: SHH360 0x824e6868
{








	formatter.XML_Attr("Name", m_name);
	formatter.XML_Attr("Priority", priority);


	formatter.XML_ElementInstanceList(TCameraControlController(), dComponentList, INT_MAX);

	if (formatter.XML_IsReading())
	{
		m_priority = GetPriorityByString(priority.GetBufPtr());

		for (int i = 0; i < dComponentList.Length(); ++i)
		{
			m_dComponentList.Add(TCameraControlComponentController());
			ICameraControlManager::GetCameraControlManager()->CopyTrait(dComponentList[i]->GetComponentId(), *dComponentList[i], m_dComponentList.Back());
		}
	}






}




void ICameraControl::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10499070 // FUNCTION: SHH360 0x824ded00
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		if (m_dComponentList[i].GetData())
			m_dComponentList[i].GetData()->ReceiveMessage(MessageId, pScriptMessage);
	}
}





void ICameraControl::AddDefaultPrimaryFocus() // FUNCTION: SHH 0x10499110 // FUNCTION: SHH360 0x824e9d98
{
	TCamComPrimaryFocusList* pFocusList = rtti_cast<TCamComPrimaryFocusList>(AddComponent(1));
	TPrimaryFocus foc;
	foc.m_point.m_offset.m_v.y = 60.0f;
	pFocusList->m_dFocusList.Add(foc);
}




void ICameraControl::AddDefaultPositioning(int type) // FUNCTION: SHH 0x104991b0 // FUNCTION: SHH360 0x824dee30
{
	TCamComPositioning* pPositioning = rtti_cast<TCamComPositioning>(AddComponent(2));
	pPositioning->m_type = type;
}




bool ICameraControl::CheckForPresetSwitch() // FUNCTION: SHH 0x104991f0 // FUNCTION: SHH360 0x824e3af8
{
	bool bSwitched = false;
	if (m_preset != m_oldPreset && (m_dComponentList.IsEmpty() || m_oldPreset != -1))
	{


		m_dComponentList.Clear();

		switch (m_preset) {
		case 0: break; // <Custom>
		case 1: // Point
			AddDefaultPositioning(m_preset);
			break;

		case 2: // Point Tracking
			AddDefaultPrimaryFocus();
			AddDefaultPositioning(m_preset);
			break;








		case 3: // Horizon Tracking
			AddDefaultPrimaryFocus();
			AddDefaultPositioning(m_preset);
			AddComponent(3);
			break;

		case 4: // Orientation Tracking
			AddDefaultPrimaryFocus();
			AddDefaultPositioning(m_preset);
			AddComponent(3);
			break;

		case 5: // Rail
			AddDefaultPositioning(m_preset);
			break;

		case 6: // Rail Tracking
			AddDefaultPrimaryFocus();
			AddDefaultPositioning(m_preset);
			break;

		case 7: // Rail Anim
			AddDefaultPositioning(m_preset);
			break;






		case 8: // Rail Anim Tracking
			AddDefaultPrimaryFocus();
			AddDefaultPositioning(m_preset);
			break;
		}

		bSwitched = true;
	}
	m_oldPreset = m_preset;
	return bSwitched;
}

void ICameraControl::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10499420
{
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_all));
	dList.Add(new TInstRenderDataSprite("Camera", 32.0f));
	for (int i = 0, len = m_dComponentList.Length(); i < len; ++i)
	{
		if (m_dComponentList[i].GetData())
			m_dComponentList[i].GetData()->SlayEd_QueryDrawInfo(dList, this);
	}
	IEntity::SlayEd_QueryDrawInfo(dList);
}





bool ICameraControl::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x10499700 // FUNCTION: SHH360 0x824d86a8
{
	bool bResult = IEntity::GetDebugWatchInfo(dList, mode, worldOrigin);
	return bResult;
}














void ICameraControl::GetCameraData(TControlInput& input) // FUNCTION: SHH 0x10499730 // FUNCTION: SHH360 0x824deec8
{ ASSERT(m_camData.m_foc.ValidNumbers() && m_camData.m_pos.ValidNumbers());

	static bool s_bDebugLog = false;
	if (s_bDebugLog)
	{


		Log(TString("ICameraControl::GetCameraData: original camData: pos=<%.3f %.3f %.3f> fov=%.3f", m_camData.m_pos.x, m_camData.m_pos.y, m_camData.m_pos.z, m_camData.m_fov));
	}

	m_camData.m_elapsed = TGO::InTimeFreezeMode() ? TGO::Time_GetModifiedElapsed() : TGO::GetElapsedTimeThisFrame();
	if (TGO::IsGameFrozen() && !TGO::IsFrozenTimeStepped())
	{
		input.m_moveInput.Zero();
		input.m_rotInput.Set(0.0f, 0.0f);
		input.m_fovZoom.Set(0.0f, 0.0f);
		input.m_bUsingMouse = false;

		m_camData.m_elapsed = 0.0f;
	}

	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		if (m_dComponentList[i].GetData())
		{
			m_dComponentList[i].GetData()->ModifyCameraData(m_camData, input, m_bFirstTime);
			ASSERT(m_camData.m_foc.ValidNumbers() && m_camData.m_pos.ValidNumbers());


			if (s_bDebugLog)
			{




				Log(TString("  ICameraControl::GetCameraData: after %s: pos=<%.3f %.3f %.3f> foc=<%.3f %.3f %.3f> fov=%.3f", m_dComponentList[i].GetData()->XML_GetInstName(), m_camData.m_pos.x, m_camData.m_pos.y, m_camData.m_pos.z, m_camData.m_foc.x, m_camData.m_foc.y, m_camData.m_foc.z, m_camData.m_fov));
			}
		}
	}


	if (s_bDebugLog)
	{


		Log(TString("ICameraControl::GetCameraData: final camData: pos=<%.3f %.3f %.3f> fov=%.3f", m_camData.m_pos.x, m_camData.m_pos.y, m_camData.m_pos.z, m_camData.m_fov));
	}


	ASSERT(m_camData.m_foc.ValidNumbers() && m_camData.m_pos.ValidNumbers());



	NormalizeCameraData();

















	m_bFirstTime = false;
}


void ICameraControl::Event_PostBlendCamera(const TCamData& camData) // FUNCTION: SHH 0x10499d90 // FUNCTION: SHH360 0x824df500
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		if (m_dComponentList[i].GetData())
		{
			m_dComponentList[i].GetData()->PostBlendCameraData(camData);
		}
	}
}



void ICameraControl::Event_BlendFinal(bool BlendingIn) // FUNCTION: SHH 0x10499e20 // FUNCTION: SHH360 0x824df628
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		if (m_dComponentList[i].GetData())
		{
			m_dComponentList[i].GetData()->BlendFinal(BlendingIn);
		}
	}
}



TCameraControlComponentBase* ICameraControl::AddComponent(unsigned int trait) // FUNCTION: SHH 0x10499eb0 // FUNCTION: SHH360 0x824e5d88
{

	m_dComponentList.Add(TCameraControlComponentController());
	ICameraControlManager::GetCameraControlManager()->SetTrait(trait, m_dComponentList.Back());
	return m_dComponentList.Back().GetData();
}


void ICameraControl::AddComponent(unsigned int Trait, TCameraControlComponentBase* pComponent) // FUNCTION: SHH 0x10499fa0 // FUNCTION: SHH360 0x824e5e10
{
	m_dComponentList.Add(TCameraControlComponentController());
	m_dComponentList.Back().SetData(Trait, pComponent);
}



bool ICameraControl::GetComponents(unsigned int trait, TArray<TCameraControlComponentBase*>& dList) // FUNCTION: SHH 0x1049a040 // FUNCTION: SHH360 0x824e4f08
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
		if (m_dComponentList[i].GetTrait() == trait)
			dList.Add(m_dComponentList[i].GetData());
	return !dList.IsEmpty();
}



void ICameraControl::Reset(float resetTime) // FUNCTION: SHH 0x1049a0f0 // FUNCTION: SHH360 0x824df750
{
	m_bFirstTime = true;

	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
		m_dComponentList[i].GetData()->Reset(m_camData, resetTime);
}


void ICameraControl::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x1049a180 // FUNCTION: SHH360 0x824e5e70
{



	TString str("  %s - '%s'", GetName(), g_pPresetDesc[m_preset]);
	dStrings.Add(TColorString(g_colorYellow, str));

	{
		TVector camPos = TGO::GetCamera()->Mtx_GetWorld().rl;
		TMatrix4 mtxPlayer = TGO::GetPlayer()->Mtx_GetWorld();


		TMatrix4 mtxInverse; Matrix4Inverse(&mtxInverse, &mtxPlayer);
		TVector dist; Matrix4Transform(&dist, &mtxInverse, &camPos);

		TString TempString("  Distance from player: <%.3f %.3f %.3f>", dist.x, dist.y, dist.z);
		dStrings.Add(TColorString(g_colorGreen, TempString));
	}

	str.Set("  %s", *m_camData.GetDebugString());
	dStrings.Add(TColorString(g_colorYellow, str));
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
		m_dComponentList[i].GetData()->GetDebugStrings(dStrings);

}



void ICameraControl::RenderCameraDebug() // FUNCTION: SHH 0x1049a5c0 // FUNCTION: SHH360 0x824df830
{

	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
		m_dComponentList[i].GetData()->RenderCameraDebug();

}




void ICameraControl::FindBestBlender(ICameraControl* from, ICameraControl* to, int& bestScore, TCameraControlBlenderData** bestBlender) // FUNCTION: SHH 0x1049a630 // FUNCTION: SHH360 0x824e0e18
{
	TArray<TCameraControlComponentBase*> dList;
	GetComponents(13, dList);
	for (int i = 0, nComponents = dList.Length(); i < nComponents; ++i)
	{
		TCamComBlending* pBlender = rtti_cast<TCamComBlending>(dList[i]);
		pBlender->FindBestBlender(from, to, bestScore, bestBlender);
	}
}



TCameraControlComponentBase* ICameraControl::FindComponent(int CameraId) // FUNCTION: SHH 0x1049a6f0 // FUNCTION: SHH360 0x824df8f0
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		if (CameraId == m_dComponentList[i].GetData()->GetComponentId())
			return m_dComponentList[i].GetData();
	}

	return 0;
}



const char* ICameraControl::GetName() // FUNCTION: SHH 0x1049a790 // FUNCTION: SHH360 0x824db720
{

	if (m_name.IsEmpty())
	{
		return m_instanceName.ToCharPtr();
	}
	else
	{
		return m_name.GetBufPtr();
	}


}

ECameraPriority ICameraControl::GetPriorityByString(const char* priority) // FUNCTION: SHH 0x1049a800 // FUNCTION: SHH360 0x824d86b0
{
	static const char* const priorityNames[] = { "Default", "Navigation", "Level Designer", "Special", 0 }; // Name reconstructed from the table's use.
	for (int i = 0; priorityNames[i]; ++i)
	{
		if (StrICmp(priority, priorityNames[i]) == 0)
			return static_cast<ECameraPriority>(i);
	}

	return CAM_PRIO_NAV;
}
void ICameraControl::NormalizeCameraData() // FUNCTION: SHH 0x1049a850 // FUNCTION: SHH360 0x824db798
{
	TVector direction = m_camData.m_foc - m_camData.m_pos; // Local name reconstructed from its use.
	direction.Normalize();
	m_camData.m_foc = m_camData.m_pos + direction;
}







INSTANCE_IMPLEMENT(ICameraControlHelper, IEntity) // FUNCTION: SHH 0x1049a8d0 // FUNCTION: SHH 0x1049a8e0 // FUNCTION: SHH 0x1049a8f0 // FUNCTION: SHH 0x1049a900 // FUNCTION: SHH 0x1049a910 // FUNCTION: SHH360 0x824d8728 // FUNCTION: SHH360 0x824d8738 // FUNCTION: SHH360 0x824d8748 // FUNCTION: SHH360 0x824d8750 // FUNCTION: SHH360 0x824d8760




ICameraControlHelper::ICameraControlHelper() // FUNCTION: SHH 0x1049a950 // FUNCTION: SHH360 0x824d8790
{
	m_pCameraControl = 0;
	m_timerGroup = 25;
}



ICameraControlHelper::~ICameraControlHelper() // FUNCTION: SHH 0x1049a9d0 // FUNCTION: SHH360 0x824d8800
{
}


bool ICameraControlHelper::Init() // FUNCTION: SHH 0x1049a9f0 // FUNCTION: SHH360 0x824d8810
{
    m_helperBound.Init(this);
    return IObject::Init();
}

void ICameraControlHelper::Prop_Serialize() // FUNCTION: SHH 0x1049aa20 // FUNCTION: SHH360 0x824dfa20
{
	GetClassScriptDef()->Prop_AddGrp_("Helper Bound", m_helperBound, 0, __FILE__, __LINE__);

	IObject::Prop_Serialize();
}



bool ICameraControlHelper::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1049aab0 // FUNCTION: SHH360 0x824d8850
{
    return IObject::GetDebugWatchInfo(dList, mode, worldOrigin);
}


















TString ICameraControlHelper::GetDebugString() // FUNCTION: SHH 0x1049ac10 // FUNCTION: SHH360 0x824d8858
{
    return m_helperBound.GetDebugString();
}

#include "TProperty.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdSequenceOptimizers.hpp"

// FUNCTION: SHH 0x104a0930 ??4?$TArray@UTPrimaryFocus@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x824ea480
template TArray<TPrimaryFocus>& TArray<TPrimaryFocus>::operator=(TArray<TPrimaryFocus> const&);
// FUNCTION: SHH 0x104a0a10 ?Clear@?$TArray@UTPrimaryFocus@@@@QAEXXZ // FUNCTION: SHH360 0x824e5048
template void TArray<TPrimaryFocus>::Clear();
// FUNCTION: SHH 0x104a0ad0 ??4?$TArray@UTCameraControlBlenderData@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x824e9758
template TArray<TCameraControlBlenderData>& TArray<TCameraControlBlenderData>::operator=(TArray<TCameraControlBlenderData> const&);
// FUNCTION: SHH 0x104a0f90 ?Add@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEHABU?$IInstancePtr@UIScreenShake@@@@@Z // FUNCTION: SHH360 0x824e5090
template int TArray<IInstancePtr<IScreenShake> >::Add(IInstancePtr<IScreenShake> const&);
// FUNCTION: SHH 0x104a1130 ?Contains@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QBE_NABU?$IInstancePtr@UIScreenShake@@@@@Z // The IInstancePtr array equality path differs. // FUNCTION: SHH360 0x824dbc68
template bool TArray<IInstancePtr<IScreenShake> >::Contains(IInstancePtr<IScreenShake> const&)const ;
// FUNCTION: SHH 0x104a2040 ??0?$TArray@UTCameraControlComponentController@@@@QAE@XZ // FUNCTION: SHH360 0x824d9940
template TArray<TCameraControlComponentController>::TArray();
// FUNCTION: SHH 0x104a20c0 ??1?$TArray@UTCameraControlComponentController@@@@UAE@XZ // FUNCTION: SHH360 0x824e13c8
template TArray<TCameraControlComponentController>::~TArray();
// FUNCTION: SHH 0x104a21c0 ?Clear@?$TArray@UTCameraControlComponentController@@@@QAEXXZ // FUNCTION: SHH360 0x824e1468
template void TArray<TCameraControlComponentController>::Clear();
// FUNCTION: SHH 0x104a2250 ?Reset@?$TArray@UTCameraControlComponentController@@@@QAEXXZ // FUNCTION: SHH360 0x824e14f0
template void TArray<TCameraControlComponentController>::Reset();
// FUNCTION: SHH 0x104a2310 ?OnHeapSwitch@?$TArray@UTCameraControlComponentController@@@@UAEXXZ // FUNCTION: SHH360 0x824d9998
template void TArray<TCameraControlComponentController>::OnHeapSwitch();
// FUNCTION: SHH 0x104a2350 ?OnHeapReset@?$TArray@UTCameraControlComponentController@@@@UAEXXZ // FUNCTION: SHH360 0x824e1580
template void TArray<TCameraControlComponentController>::OnHeapReset();
// FUNCTION: SHH 0x104a2420 ?Add@?$TArray@UTCameraControlComponentController@@@@QAEHABUTCameraControlComponentController@@@Z // FUNCTION: SHH360 0x824e5190
template int TArray<TCameraControlComponentController>::Add(TCameraControlComponentController const&);
// FUNCTION: SHH 0x104a25e0 ?Remove@?$TArray@UTCameraControlComponentController@@@@QAE_NH@Z // FUNCTION: SHH360 0x824e3f10
template bool TArray<TCameraControlComponentController>::Remove(int);
// FUNCTION: SHH 0x104a28a0 ?Add@?$TArray@UTFileName@@@@QAEHABUTFileName@@@Z // The retail TFileName insertion move and unwind path differs. // FUNCTION: SHH360 0x824e5260
template int TArray<TFileName>::Add(TFileName const&);
// FUNCTION: SHH 0x104a3830 ??$ClearAndDelete@U?$TArray@PAUTCameraControlComponentBase@@@@@@YAXAAU?$TArray@PAUTCameraControlComponentBase@@@@@Z // FUNCTION: SHH360 0x824e1810
template void ClearAndDelete<TArray<TCameraControlComponentBase*> >(TArray<TCameraControlComponentBase*>&);
// FUNCTION: SHH 0x104a3a50 ??$rtti_cast@UTCamComPositioning@@@@YAPAUTCamComPositioning@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x824dbd90
template TCamComPositioning* rtti_cast<TCamComPositioning>(TRTTI*);
// FUNCTION: SHH 0x104a3ac0 ??$rtti_cast@UTCamComBlending@@@@YAPAUTCamComBlending@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x824dbe00
template TCamComBlending* rtti_cast<TCamComBlending>(TRTTI*);
// FUNCTION: SHH 0x104a3f20 ?Reset@?$TArray@UTPrimaryFocus@@@@QAEXXZ // FUNCTION: SHH360 0x824e53f0
template void TArray<TPrimaryFocus>::Reset();
// FUNCTION: SHH 0x104a4010 ?Add@?$TArray@UTPrimaryFocus@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x824e9fa0
template void TArray<TPrimaryFocus>::Add(TArray<TPrimaryFocus> const&);
// FUNCTION: SHH 0x104a40a0 ?Reset@?$TArray@UTCameraControlBlenderData@@@@QAEXXZ // FUNCTION: SHH360 0x824e1aa0
template void TArray<TCameraControlBlenderData>::Reset();
// FUNCTION: SHH 0x104a4160 ?Add@?$TArray@UTCameraControlBlenderData@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x824e7280
template void TArray<TCameraControlBlenderData>::Add(TArray<TCameraControlBlenderData> const&);
// FUNCTION: SHH 0x104a4350 ?Idx@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QBEHABU?$IInstancePtr@UIScreenShake@@@@@Z // The IInstancePtr array lookup comparison differs. // FUNCTION: SHH360 0x824dbef0
template int TArray<IInstancePtr<IScreenShake> >::Idx(IInstancePtr<IScreenShake> const&)const ;
// FUNCTION: SHH 0x104a4480 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@AAEXXZ // FUNCTION: SHH360 0x824e1b98
template void TArray<IInstancePtr<IScreenShake> >::MoveToNewBuffer();
// FUNCTION: SHH 0x104a4f10 ?At@?$TArray@UTCameraControlComponentController@@@@QAEAAUTCameraControlComponentController@@H@Z // FUNCTION: SHH360 0x824da3d0
template TCameraControlComponentController& TArray<TCameraControlComponentController>::At(int);
// FUNCTION: SHH 0x104a5000 ?Erase@?$TArray@UTCameraControlComponentController@@@@QAEXPAUTCameraControlComponentController@@0@Z // FUNCTION: SHH360 0x824e1db0
template void TArray<TCameraControlComponentController>::Erase(TCameraControlComponentController*, TCameraControlComponentController*);
// FUNCTION: SHH 0x104a50e0 ?Expand@?$TArray@UTCameraControlComponentController@@@@AAEXH@Z // FUNCTION: SHH360 0x824e41d8
template void TArray<TCameraControlComponentController>::Expand(int);
// FUNCTION: SHH 0x104a5180 ?MoveToNewBuffer@?$TArray@UTCameraControlComponentController@@@@AAEXXZ // FUNCTION: SHH360 0x824e1e78
template void TArray<TCameraControlComponentController>::MoveToNewBuffer();
// FUNCTION: SHH 0x104a5200 ??$Destroy@PAUTCameraControlComponentController@@@opt@@YAXPAUTCameraControlComponentController@@0@Z // FUNCTION: SHH360 0x824e0070
template void opt::Destroy<TCameraControlComponentController*>(TCameraControlComponentController*, TCameraControlComponentController*);
// FUNCTION: SHH 0x104a5940 ?MoveToNewBuffer@?$TArray@UTFileName@@@@AAEXXZ // The retail TFileName element movement path differs. // FUNCTION: SHH360 0x824e1fb0
template void TArray<TFileName>::MoveToNewBuffer();
// FUNCTION: SHH 0x104a6bb0 ??$Add@PBUTPrimaryFocus@@@?$TArray@UTPrimaryFocus@@@@QAEXPBUTPrimaryFocus@@0@Z // FUNCTION: SHH360 0x824e9930
template void TArray<TPrimaryFocus>::Add<TPrimaryFocus const*>(TPrimaryFocus const*, TPrimaryFocus const*);
// FUNCTION: SHH 0x104a6bf0 ??$Add@PBUTCameraControlBlenderData@@@?$TArray@UTCameraControlBlenderData@@@@QAEXPBUTCameraControlBlenderData@@0@Z // FUNCTION: SHH360 0x824e67b8
template void TArray<TCameraControlBlenderData>::Add<TCameraControlBlenderData const*>(TCameraControlBlenderData const*, TCameraControlBlenderData const*);
// FUNCTION: SHH 0x104a6d50 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEXH@Z // FUNCTION: SHH360 0x824e2250
template void TArray<IInstancePtr<IScreenShake> >::SetAllocLength(int);
// FUNCTION: SHH 0x104a74c0 ??4?$TArray@UTCameraControlComponentController@@@@QAEAAU0@ABU0@@Z
template TArray<TCameraControlComponentController>& TArray<TCameraControlComponentController>::operator=(TArray<TCameraControlComponentController> const&);
// FUNCTION: SHH 0x104a75a0 ?SetAllocLength@?$TArray@UTCameraControlComponentController@@@@QAEXH@Z // FUNCTION: SHH360 0x824e2430
template void TArray<TCameraControlComponentController>::SetAllocLength(int);
// FUNCTION: SHH 0x104a7710 ?Allocate@?$TArray@UTCameraControlComponentController@@@@CAPAUTCameraControlComponentController@@H@Z // FUNCTION: SHH360 0x824da6f0
template TCameraControlComponentController* TArray<TCameraControlComponentController>::Allocate(int);
// FUNCTION: SHH 0x104a7c60 ?SetAllocLength@?$TArray@UTFileName@@@@QAEXH@Z // The retail TFileName element construction path differs. // FUNCTION: SHH360 0x824e2548
template void TArray<TFileName>::SetAllocLength(int);
// FUNCTION: SHH 0x104a9360 ??$Move@PAU?$IInstancePtr@UIScreenShake@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIScreenShake@@@@00@Z // FUNCTION: SHH360 0x824e06a8
template void opt::Move<IInstancePtr<IScreenShake>*, IInstancePtr<IScreenShake>*>(IInstancePtr<IScreenShake>*, IInstancePtr<IScreenShake>*, IInstancePtr<IScreenShake>*);
// FUNCTION: SHH 0x104a94e0 ?Add@?$TArray@UTCameraControlComponentController@@@@QAEXABU1@@Z
template void TArray<TCameraControlComponentController>::Add(TArray<TCameraControlComponentController> const&);
// FUNCTION: SHH 0x104a9e30 ??$Add@PBUTCameraControlComponentController@@@?$TArray@UTCameraControlComponentController@@@@QAEXPBUTCameraControlComponentController@@0@Z
template void TArray<TCameraControlComponentController>::Add<TCameraControlComponentController const*>(TCameraControlComponentController const*, TCameraControlComponentController const*);
// FUNCTION: SHH 0x104aa710 ?CreateInstance@?$TScriptDefTemplate@UICameraControl@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824d9208
template IInstance* TScriptDefTemplate<ICameraControl>::CreateInstance();
// FUNCTION: SHH 0x104aa890 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControl@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x824dbac0
template TTypeInfoPrim TScriptDefTemplate<ICameraControl>::GetTypeInfo();
// FUNCTION: SHH 0x104aa8c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControl@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824e3c20
template IInstance* TScriptDefTemplate<ICameraControl>::CreateDefaultInstance();
// FUNCTION: SHH 0x104a3c40 ??_G?$TArray@UTCameraControlComponentController@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824e1a00

// FUNCTION: SHH 0x104a11c0 ??0?$TArray@UTActiveCameraControl@@@@QAE@XZ // FUNCTION: SHH360 0x824d9818
template TArray<TActiveCameraControl>::TArray();
// FUNCTION: SHH 0x104a1240 ??1?$TArray@UTActiveCameraControl@@@@UAE@XZ // FUNCTION: SHH360 0x824e1110
template TArray<TActiveCameraControl>::~TArray();
// FUNCTION: SHH 0x104a1340 ?Clear@?$TArray@UTActiveCameraControl@@@@QAEXXZ // FUNCTION: SHH360 0x824e1188
template void TArray<TActiveCameraControl>::Clear();
// FUNCTION: SHH 0x104a13d0 ?Reset@?$TArray@UTActiveCameraControl@@@@QAEXXZ // FUNCTION: SHH360 0x824e11d0
template void TArray<TActiveCameraControl>::Reset();
// FUNCTION: SHH 0x104a1490 ?OnHeapSwitch@?$TArray@UTActiveCameraControl@@@@UAEXXZ // FUNCTION: SHH360 0x824d9870
template void TArray<TActiveCameraControl>::OnHeapSwitch();
// FUNCTION: SHH 0x104a14d0 ?OnHeapReset@?$TArray@UTActiveCameraControl@@@@UAEXXZ // FUNCTION: SHH360 0x824e1238
template void TArray<TActiveCameraControl>::OnHeapReset();
// FUNCTION: SHH 0x104a19e0 ?Remove@?$TArray@UTActiveCameraControl@@@@QAE_NH@Z // FUNCTION: SHH360 0x824e3d90
template bool TArray<TActiveCameraControl>::Remove(int);
// FUNCTION: SHH 0x104a1a50 ?Sort@?$TArray@UTActiveCameraControl@@@@QAEXP6AHPBUTActiveCameraControl@@0@Z@Z // FUNCTION: SHH360 0x824dbd18
template void TArray<TActiveCameraControl>::Sort(int (__cdecl*)(TActiveCameraControl const*, TActiveCameraControl const*));
// FUNCTION: SHH 0x104a4560 ?At@?$TArray@UTActiveCameraControl@@@@QAEAAUTActiveCameraControl@@H@Z // FUNCTION: SHH360 0x824da180
template TActiveCameraControl& TArray<TActiveCameraControl>::At(int);
// FUNCTION: SHH 0x104a4650 ?Erase@?$TArray@UTActiveCameraControl@@@@QAEXPAUTActiveCameraControl@@0@Z // FUNCTION: SHH360 0x824e1c30
template void TArray<TActiveCameraControl>::Erase(TActiveCameraControl*, TActiveCameraControl*);
// FUNCTION: SHH 0x104a4740 ?Sort@?$TArray@UTActiveCameraControl@@@@QAEXHHP6AHPBUTActiveCameraControl@@0@Z@Z // FUNCTION: SHH360 0x824da210
template void TArray<TActiveCameraControl>::Sort(int, int, int (__cdecl*)(TActiveCameraControl const*, TActiveCameraControl const*));
// FUNCTION: SHH 0x104a4850 ?Expand@?$TArray@UTActiveCameraControl@@@@AAEXH@Z // FUNCTION: SHH360 0x824e9888
template void TArray<TActiveCameraControl>::Expand(int);
// FUNCTION: SHH 0x104a48f0 ?MoveToNewBuffer@?$TArray@UTActiveCameraControl@@@@AAEXXZ // FUNCTION: SHH360 0x824e72f0
template void TArray<TActiveCameraControl>::MoveToNewBuffer();
// FUNCTION: SHH 0x104a4970 ??$Destroy@PAUTActiveCameraControl@@@opt@@YAXPAUTActiveCameraControl@@0@Z // FUNCTION: SHH360 0x824dff70
template void opt::Destroy<TActiveCameraControl*>(TActiveCameraControl*, TActiveCameraControl*);
// FUNCTION: SHH 0x104a49d0 ??$MoveBackwards@PAUTActiveCameraControl@@PAU1@@opt@@YAXPAUTActiveCameraControl@@00@Z // FUNCTION: SHH360 0x824e6328
// FUNCTION: SHH 0x104a6f70 ?SetAllocLength@?$TArray@UTActiveCameraControl@@@@QAEXH@Z // FUNCTION: SHH360 0x824e73f8
template void TArray<TActiveCameraControl>::SetAllocLength(int);
// FUNCTION: SHH 0x104a70d0 ?Allocate@?$TArray@UTActiveCameraControl@@@@CAPAUTActiveCameraControl@@H@Z // FUNCTION: SHH360 0x824da690
template TActiveCameraControl* TArray<TActiveCameraControl>::Allocate(int);
// FUNCTION: SHH 0x104aaab0 ?CreateInstance@?$TScriptDefTemplate@UICameraControlHelper@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824d9328
template IInstance* TScriptDefTemplate<ICameraControlHelper>::CreateInstance();
// FUNCTION: SHH 0x104aac30 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControlHelper@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x824dbaf8
template TTypeInfoPrim TScriptDefTemplate<ICameraControlHelper>::GetTypeInfo();
// FUNCTION: SHH 0x104aac60 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControlHelper@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824d9400
template IInstance* TScriptDefTemplate<ICameraControlHelper>::CreateDefaultInstance();
// FUNCTION: SHH 0x104a3b70 ??_E?$TArray@UTActiveCameraControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824e19b0

// FUNCTION: SHH 0x1049ecf0 ??_EICameraControlManager@@UAEPAXI@Z // FUNCTION: SHH360 0x824e48b0

// FUNCTION: SHH 0x104a27b0 ??4?$TArray@UTEnemyFocus@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x824e97f8
template TArray<TEnemyFocus>& TArray<TEnemyFocus>::operator=(TArray<TEnemyFocus> const&);
// FUNCTION: SHH 0x104a5430 ?Reset@?$TArray@UTEnemyFocus@@@@QAEXXZ // FUNCTION: SHH360 0x824e0178
template void TArray<TEnemyFocus>::Reset();
// FUNCTION: SHH 0x104a5500 ?Add@?$TArray@UTEnemyFocus@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x824e7390
template void TArray<TEnemyFocus>::Add(TArray<TEnemyFocus> const&);
// FUNCTION: SHH 0x104a5590 ?Add@?$TArray@UTEnemyFocus@@@@QAEHABUTEnemyFocus@@@Z // FUNCTION: SHH360 0x824e6358
template int TArray<TEnemyFocus>::Add(TEnemyFocus const&);
// FUNCTION: SHH 0x104a57a0 ?Erase@?$TArray@UTEnemyFocus@@@@QAEXPAUTEnemyFocus@@0@Z // FUNCTION: SHH360 0x824e01e0
template void TArray<TEnemyFocus>::Erase(TEnemyFocus*, TEnemyFocus*);
// FUNCTION: SHH 0x104a7b00 ?Expand@?$TArray@UTEnemyFocus@@@@AAEXH@Z // FUNCTION: SHH360 0x824e5620
template void TArray<TEnemyFocus>::Expand(int);
// FUNCTION: SHH 0x104a7ba0 ?MoveToNewBuffer@?$TArray@UTEnemyFocus@@@@AAEXXZ // FUNCTION: SHH360 0x824e44a8
template void TArray<TEnemyFocus>::MoveToNewBuffer();
// FUNCTION: SHH 0x104a7c20 ??$Add@PBUTEnemyFocus@@@?$TArray@UTEnemyFocus@@@@QAEXPBUTEnemyFocus@@0@Z // FUNCTION: SHH360 0x824e6828
template void TArray<TEnemyFocus>::Add<TEnemyFocus const*>(TEnemyFocus const*, TEnemyFocus const*);
// FUNCTION: SHH 0x104a9790 ?SetAllocLength@?$TArray@UTEnemyFocus@@@@QAEXH@Z // The TEnemyFocus allocation cleanup path differs. // FUNCTION: SHH360 0x824e4678
template void TArray<TEnemyFocus>::SetAllocLength(int);
// FUNCTION: SHH 0x104a98f0 ?Allocate@?$TArray@UTEnemyFocus@@@@CAPAUTEnemyFocus@@H@Z // FUNCTION: SHH360 0x824da8a8
template TEnemyFocus* TArray<TEnemyFocus>::Allocate(int);
// FUNCTION: SHH 0x104aa370 ?CreateInstance@?$TScriptDefTemplate@UICameraControlManager@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824d90e8
template IInstance* TScriptDefTemplate<ICameraControlManager>::CreateInstance();
// FUNCTION: SHH 0x104aa4f0 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControlManager@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x824dba88
template TTypeInfoPrim TScriptDefTemplate<ICameraControlManager>::GetTypeInfo();
// FUNCTION: SHH 0x104aa520 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControlManager@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824e6230
template IInstance* TScriptDefTemplate<ICameraControlManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x104a6970 ??0TEnemyFocus@@QAE@ABU0@@Z // FUNCTION: SHH360 0x824dc128
// FUNCTION: SHH 0x104aa6c0 ??_G?$TScriptDefTemplate@UICameraControlManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824d9648

// FUNCTION: SHH 0x104a15a0 ?Insert@?$TArray@UTActiveCameraControl@@@@QAEPAUTActiveCameraControl@@PAU2@ABU2@@Z // FUNCTION: SHH360 0x824e9e38
template TActiveCameraControl* TArray<TActiveCameraControl>::Insert(TActiveCameraControl*, const TActiveCameraControl&);
// FUNCTION: SHH 0x104a4ab0 ??0TActiveCameraControl@@QAE@ABU0@@Z // FUNCTION: SHH360 0x824e4050
// FUNCTION: SHH 0x104a1ed0 ??1?$TStack@PBD@@UAE@XZ // FUNCTION: SHH360 0x824dfdd0
template TStack<const char*>::~TStack();
// FUNCTION: SHH 0x104a1f00 ?Pop@?$TStack@PBD@@QAEXXZ // FUNCTION: SHH360 0x824e1330
template void TStack<const char*>::Pop();
// FUNCTION: SHH 0x104a1fc0 ?Top@?$TStack@PBD@@QBEABQBDXZ // FUNCTION: SHH360 0x824dfe00
template const char* const& TStack<const char*>::Top() const;
// FUNCTION: SHH 0x104a3bf0 ??_G?$TStack@PBD@@UAEPAXI@Z // FUNCTION: SHH360 0x824dfec0

INSTANCE_IMPLEMENT(ICameraControlTriggerBound, IEntity) // FUNCTION: SHH 0x1049ac50 // FUNCTION: SHH 0x1049ac60 // FUNCTION: SHH 0x1049ac70 // FUNCTION: SHH 0x1049ac80 // FUNCTION: SHH 0x1049ac90 // FUNCTION: SHH360 0x824d8898 // FUNCTION: SHH360 0x824d88a8 // FUNCTION: SHH360 0x824d88b8 // FUNCTION: SHH360 0x824d88c0 // FUNCTION: SHH360 0x824d88d0

ICameraControlTriggerBound::ICameraControlTriggerBound() // FUNCTION: SHH 0x1049acd0 // FUNCTION: SHH360 0x824db890
{
	managerFlags |= MANAGERFLAG_UNK40;
	m_timerGroup = 25;
	m_pCameraControl = static_cast<ICameraControl*>(0);
	m_bTriggerOnceOnly = false;
	m_triggerCount = 0;
}

ICameraControlTriggerBound::~ICameraControlTriggerBound() // FUNCTION: SHH 0x1049adc0 // FUNCTION: SHH360 0x824dba20
{
}

bool ICameraControlTriggerBound::Init() // FUNCTION: SHH 0x1049ade0 // FUNCTION: SHH360 0x824dba30
{
	m_bound.Init(this, PHYSICS_CLASS_PLAYER, TVector(0.0f, 0.0f, 0.0f));
	return IEntity::Init();
}

bool ICameraControlTriggerBound::ValidTouch(IObject* pObject) // FUNCTION: SHH 0x1049ae40 // FUNCTION: SHH360 0x824dfad8
{
	if (m_pCameraControl)
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
		if (pCharacter == TGO::GetPlayer())
			return true;
	}
	return false;
}

void ICameraControlTriggerBound::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x1049ae90 // FUNCTION: SHH360 0x824dfb30
{
	static bool bBlockReentry = false;
	if (!bBlockReentry && (!m_bTriggerOnceOnly || m_triggerCount == 0) && ValidTouch(params.m_pObject))
	{
		bBlockReentry = true;
		++m_triggerCount;
		m_pCameraControl->ControlledTrigger(this);
		Resize(40.0f);
		bBlockReentry = false;
	}
}

void ICameraControlTriggerBound::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x1049af50 // FUNCTION: SHH360 0x824dfc00
{
	static bool bBlockReentry = false;
	if (!bBlockReentry && ValidTouch(params.m_pObject))
	{
		bBlockReentry = true;
		m_pCameraControl->ControlledUnTrigger(this);
		Resize(-40.0f);
		bBlockReentry = false;
	}
}

void ICameraControlTriggerBound::Prop_Serialize() // FUNCTION: SHH 0x1049afe0 // FUNCTION: SHH360 0x824e61a8
{
	GetClassScriptDef()->Prop_AddInstPtr("Camera Control Object", m_pCameraControl, 0)->SetHelpText("Link this to a Camera Control Object");
	GetClassScriptDef()->Prop_AddBool("Trigger Once Only?", m_bTriggerOnceOnly, 0)->SetHelpText("Whether this trigger bound can only be triggered once.");
	m_bound.Prop_Serialize(GetClassScriptDef());
	IObject::Prop_Serialize();
}

bool ICameraControlTriggerBound::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1049b070 // FUNCTION: SHH360 0x824d8900
{
	return IEntity::GetDebugWatchInfo(dList, mode, worldOrigin);
}

void ICameraControlTriggerBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1049b0a0
{
	dList.Add(new TInstRenderDataSprite("triggercamera", 32.0f));
	m_bound.SlayEd_QueryDrawInfo(dList, 0);
	if (m_pCameraControl)
		dList.Add(new TInstRenderDataLink(this, m_pCameraControl, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	IEntity::SlayEd_QueryDrawInfo(dList);
}

void ICameraControlTriggerBound::Resize(float units) // FUNCTION: SHH 0x1049b300 // FUNCTION: SHH360 0x824d8908
{
	m_bound.Resize(units);
}

// FUNCTION: SHH 0x1049faf0 ??_GICameraControlTriggerBound@@UAEPAXI@Z // FUNCTION: SHH360 0x824dfa78
// FUNCTION: SHH 0x104aae50 ?CreateInstance@?$TScriptDefTemplate@UICameraControlTriggerBound@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824d9570
// FUNCTION: SHH 0x104aafd0 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControlTriggerBound@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x824dbb30
// FUNCTION: SHH 0x104ab000 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControlTriggerBound@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824dbb68
// FUNCTION: SHH 0x104ab1a0 ??_E?$TScriptDefTemplate@UICameraControlTriggerBound@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824d9738

// FUNCTION: SHH 0x104aaa60 ??_E?$TScriptDefTemplate@UICameraControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824d9698
// FUNCTION: SHH 0x104aae00 ??_E?$TScriptDefTemplate@UICameraControlHelper@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824d96e8


// FUNCTION: SHH 0x1049fb30 ?Constructor@?$TControllerItemInterface@UTCamComPrimaryFocusList@@@@SAPAUTCamComPrimaryFocusList@@XZ // FUNCTION: SHH360 0x824d8910
template TCamComPrimaryFocusList* TControllerItemInterface<TCamComPrimaryFocusList>::Constructor();
// FUNCTION: SHH 0x1049fbc0 ?Destructor@?$TControllerItemInterface@UTCamComPrimaryFocusList@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d8968
template void TControllerItemInterface<TCamComPrimaryFocusList>::Destructor(void*);
// FUNCTION: SHH 0x1049fc10 ?Constructor@?$TControllerItemInterface@UTCamComPositioning@@@@SAPAUTCamComPositioning@@XZ // FUNCTION: SHH360 0x824d8988
template TCamComPositioning* TControllerItemInterface<TCamComPositioning>::Constructor();
// FUNCTION: SHH 0x1049fca0 ?Destructor@?$TControllerItemInterface@UTCamComPositioning@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d89e0
template void TControllerItemInterface<TCamComPositioning>::Destructor(void*);
// FUNCTION: SHH 0x1049fcf0 ?Constructor@?$TControllerItemInterface@UTCamComConstrainDistance@@@@SAPAUTCamComConstrainDistance@@XZ // FUNCTION: SHH360 0x824d8a00
template TCamComConstrainDistance* TControllerItemInterface<TCamComConstrainDistance>::Constructor();
// FUNCTION: SHH 0x1049fd80 ?Destructor@?$TControllerItemInterface@UTCamComConstrainDistance@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d8a58
template void TControllerItemInterface<TCamComConstrainDistance>::Destructor(void*);
// FUNCTION: SHH 0x1049fdd0 ?Constructor@?$TControllerItemInterface@UTCamComConstrainPosition@@@@SAPAUTCamComConstrainPosition@@XZ // FUNCTION: SHH360 0x824d8a78
template TCamComConstrainPosition* TControllerItemInterface<TCamComConstrainPosition>::Constructor();
// FUNCTION: SHH 0x1049fe60 ?Destructor@?$TControllerItemInterface@UTCamComConstrainPosition@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d8ad0
template void TControllerItemInterface<TCamComConstrainPosition>::Destructor(void*);
// FUNCTION: SHH 0x1049feb0 ?Constructor@?$TControllerItemInterface@UTCamComConstrainRotation@@@@SAPAUTCamComConstrainRotation@@XZ // FUNCTION: SHH360 0x824d8af0
template TCamComConstrainRotation* TControllerItemInterface<TCamComConstrainRotation>::Constructor();
// FUNCTION: SHH 0x1049ff40 ?Destructor@?$TControllerItemInterface@UTCamComConstrainRotation@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d8b48
template void TControllerItemInterface<TCamComConstrainRotation>::Destructor(void*);
// FUNCTION: SHH 0x1049ff90 ?Constructor@?$TControllerItemInterface@UTCamComConstrainFOV@@@@SAPAUTCamComConstrainFOV@@XZ // FUNCTION: SHH360 0x824d8b68
template TCamComConstrainFOV* TControllerItemInterface<TCamComConstrainFOV>::Constructor();
// FUNCTION: SHH 0x104a0020 ?Destructor@?$TControllerItemInterface@UTCamComConstrainFOV@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d8bc0
template void TControllerItemInterface<TCamComConstrainFOV>::Destructor(void*);
// FUNCTION: SHH 0x104a0070 ?Constructor@?$TControllerItemInterface@UTCamComControlOrientation@@@@SAPAUTCamComControlOrientation@@XZ // FUNCTION: SHH360 0x824d8be0
template TCamComControlOrientation* TControllerItemInterface<TCamComControlOrientation>::Constructor();
// FUNCTION: SHH 0x104a0100 ?Destructor@?$TControllerItemInterface@UTCamComControlOrientation@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d8c38
template void TControllerItemInterface<TCamComControlOrientation>::Destructor(void*);
// FUNCTION: SHH 0x104a0150 ?Constructor@?$TControllerItemInterface@UTCamComControlPivot@@@@SAPAUTCamComControlPivot@@XZ // FUNCTION: SHH360 0x824d8c58
template TCamComControlPivot* TControllerItemInterface<TCamComControlPivot>::Constructor();
// FUNCTION: SHH 0x104a01e0 ?Destructor@?$TControllerItemInterface@UTCamComControlPivot@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d8cb0
template void TControllerItemInterface<TCamComControlPivot>::Destructor(void*);
// FUNCTION: SHH 0x104a0230 ?Constructor@?$TControllerItemInterface@UTCamComCollideGeometry@@@@SAPAUTCamComCollideGeometry@@XZ // FUNCTION: SHH360 0x824d8cd0
template TCamComCollideGeometry* TControllerItemInterface<TCamComCollideGeometry>::Constructor();
// FUNCTION: SHH 0x104a02c0 ?Destructor@?$TControllerItemInterface@UTCamComCollideGeometry@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d8d28
template void TControllerItemInterface<TCamComCollideGeometry>::Destructor(void*);
// FUNCTION: SHH 0x104a0310 ?Constructor@?$TControllerItemInterface@UTCamComSmoothing@@@@SAPAUTCamComSmoothing@@XZ // FUNCTION: SHH360 0x824d8d48
template TCamComSmoothing* TControllerItemInterface<TCamComSmoothing>::Constructor();
// FUNCTION: SHH 0x104a03a0 ?Destructor@?$TControllerItemInterface@UTCamComSmoothing@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d8da0
template void TControllerItemInterface<TCamComSmoothing>::Destructor(void*);
// FUNCTION: SHH 0x104a03f0 ?Constructor@?$TControllerItemInterface@UTCamComFraming@@@@SAPAUTCamComFraming@@XZ // FUNCTION: SHH360 0x824d8dc0
template TCamComFraming* TControllerItemInterface<TCamComFraming>::Constructor();
// FUNCTION: SHH 0x104a0480 ?Destructor@?$TControllerItemInterface@UTCamComFraming@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d8e18
template void TControllerItemInterface<TCamComFraming>::Destructor(void*);
// FUNCTION: SHH 0x104a04d0 ?Constructor@?$TControllerItemInterface@UTCamComBlending@@@@SAPAUTCamComBlending@@XZ // FUNCTION: SHH360 0x824d8e38
template TCamComBlending* TControllerItemInterface<TCamComBlending>::Constructor();
// FUNCTION: SHH 0x104a0560 ?Destructor@?$TControllerItemInterface@UTCamComBlending@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d8e90
template void TControllerItemInterface<TCamComBlending>::Destructor(void*);
// FUNCTION: SHH 0x104a05b0 ?Constructor@?$TControllerItemInterface@UTCamComLookAhead@@@@SAPAUTCamComLookAhead@@XZ // FUNCTION: SHH360 0x824d8eb0
template TCamComLookAhead* TControllerItemInterface<TCamComLookAhead>::Constructor();
// FUNCTION: SHH 0x104a0640 ?Destructor@?$TControllerItemInterface@UTCamComLookAhead@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d8f08
template void TControllerItemInterface<TCamComLookAhead>::Destructor(void*);
// FUNCTION: SHH 0x104a0690 ?Constructor@?$TControllerItemInterface@UTCamComFirstPerson@@@@SAPAUTCamComFirstPerson@@XZ // FUNCTION: SHH360 0x824d8f28
template TCamComFirstPerson* TControllerItemInterface<TCamComFirstPerson>::Constructor();
// FUNCTION: SHH 0x104a0720 ?Destructor@?$TControllerItemInterface@UTCamComFirstPerson@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d8f80
template void TControllerItemInterface<TCamComFirstPerson>::Destructor(void*);
// FUNCTION: SHH 0x104a0770 ?Constructor@?$TControllerItemInterface@UTCamComAnimatedCamera@@@@SAPAUTCamComAnimatedCamera@@XZ // FUNCTION: SHH360 0x824d8fb0
template TCamComAnimatedCamera* TControllerItemInterface<TCamComAnimatedCamera>::Constructor();
// FUNCTION: SHH 0x104a0800 ?Destructor@?$TControllerItemInterface@UTCamComAnimatedCamera@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d9008
template void TControllerItemInterface<TCamComAnimatedCamera>::Destructor(void*);
// FUNCTION: SHH 0x104a0850 ?Constructor@?$TControllerItemInterface@UTCamComOmniNavigation@@@@SAPAUTCamComOmniNavigation@@XZ // FUNCTION: SHH360 0x824d9028
template TCamComOmniNavigation* TControllerItemInterface<TCamComOmniNavigation>::Constructor();
// FUNCTION: SHH 0x104a08e0 ?Destructor@?$TControllerItemInterface@UTCamComOmniNavigation@@@@SAXPAX@Z // FUNCTION: SHH360 0x824d9080
template void TControllerItemInterface<TCamComOmniNavigation>::Destructor(void*);
// FUNCTION: SHH 0x104a3d20 ?PropConstructor@?$TControllerItemInterface@UTCamComPrimaryFocusList@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9a78
template void* TControllerItemInterface<TCamComPrimaryFocusList>::PropConstructor();
// FUNCTION: SHH 0x104a3d40 ?PropConstructor@?$TControllerItemInterface@UTCamComPositioning@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9ad0
template void* TControllerItemInterface<TCamComPositioning>::PropConstructor();
// FUNCTION: SHH 0x104a3d60 ?PropConstructor@?$TControllerItemInterface@UTCamComConstrainDistance@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9b28
template void* TControllerItemInterface<TCamComConstrainDistance>::PropConstructor();
// FUNCTION: SHH 0x104a3d80 ?PropConstructor@?$TControllerItemInterface@UTCamComConstrainPosition@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9b80
template void* TControllerItemInterface<TCamComConstrainPosition>::PropConstructor();
// FUNCTION: SHH 0x104a3da0 ?PropConstructor@?$TControllerItemInterface@UTCamComConstrainRotation@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9bd8
template void* TControllerItemInterface<TCamComConstrainRotation>::PropConstructor();
// FUNCTION: SHH 0x104a3dc0 ?PropConstructor@?$TControllerItemInterface@UTCamComConstrainFOV@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9c30
template void* TControllerItemInterface<TCamComConstrainFOV>::PropConstructor();
// FUNCTION: SHH 0x104a3de0 ?PropConstructor@?$TControllerItemInterface@UTCamComControlOrientation@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9c88
template void* TControllerItemInterface<TCamComControlOrientation>::PropConstructor();
// FUNCTION: SHH 0x104a3e00 ?PropConstructor@?$TControllerItemInterface@UTCamComControlPivot@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9ce0
template void* TControllerItemInterface<TCamComControlPivot>::PropConstructor();
// FUNCTION: SHH 0x104a3e20 ?PropConstructor@?$TControllerItemInterface@UTCamComCollideGeometry@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9d38
template void* TControllerItemInterface<TCamComCollideGeometry>::PropConstructor();
// FUNCTION: SHH 0x104a3e40 ?PropConstructor@?$TControllerItemInterface@UTCamComSmoothing@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9d90
template void* TControllerItemInterface<TCamComSmoothing>::PropConstructor();
// FUNCTION: SHH 0x104a3e60 ?PropConstructor@?$TControllerItemInterface@UTCamComFraming@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9de8
template void* TControllerItemInterface<TCamComFraming>::PropConstructor();
// FUNCTION: SHH 0x104a3e80 ?PropConstructor@?$TControllerItemInterface@UTCamComBlending@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9e40
template void* TControllerItemInterface<TCamComBlending>::PropConstructor();
// FUNCTION: SHH 0x104a3ea0 ?PropConstructor@?$TControllerItemInterface@UTCamComLookAhead@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9e98
template void* TControllerItemInterface<TCamComLookAhead>::PropConstructor();
// FUNCTION: SHH 0x104a3ec0 ?PropConstructor@?$TControllerItemInterface@UTCamComFirstPerson@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9ef0
template void* TControllerItemInterface<TCamComFirstPerson>::PropConstructor();
// FUNCTION: SHH 0x104a3ee0 ?PropConstructor@?$TControllerItemInterface@UTCamComAnimatedCamera@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9f48
template void* TControllerItemInterface<TCamComAnimatedCamera>::PropConstructor();
// FUNCTION: SHH 0x104a3f00 ?PropConstructor@?$TControllerItemInterface@UTCamComOmniNavigation@@@@SAPAXXZ // FUNCTION: SHH360 0x824d9fa0
template void* TControllerItemInterface<TCamComOmniNavigation>::PropConstructor();

// Template instances and compiler-generated functions emitted by the recovered code.
// FUNCTION: SHH 0x1049ed30 ??1TCameraControlBlender@@QAE@XZ // FUNCTION: SHH360 0x824d7bc8
// FUNCTION: SHH 0x1049ed50 ??1TFullscreenEffect@@QAE@XZ // FUNCTION: SHH360 0x824d7bd0
// FUNCTION: SHH 0x104a3c80 ??0TCameraPFFR@@QAE@ABU0@@Z // FUNCTION: SHH360 0x824dff20
// FUNCTION: SHH 0x104a7120 ??$UninitializedCopy@PAUTActiveCameraControl@@PAU1@@opt@@YAXPAUTActiveCameraControl@@00@Z // FUNCTION: SHH360 0x824e67f8
// FUNCTION: SHH 0x104a7760 ??$UninitializedCopy@PAUTCameraControlComponentController@@PAU1@@opt@@YAXPAUTCameraControlComponentController@@00@Z // FUNCTION: SHH360 0x824e0510
// FUNCTION: SHH 0x104a9400 ??$Move@PAUTActiveCameraControl@@PAU1@@opt@@YAXPAUTActiveCameraControl@@00@Z // FUNCTION: SHH360 0x824e5930
// FUNCTION: SHH 0x104a9940 ??$UninitializedCopy@PAUTEnemyFocus@@PAU1@@opt@@YAXPAUTEnemyFocus@@00@Z // FUNCTION: SHH360 0x824e2640
// FUNCTION: SHH 0x104a9b30 ??$Move@PAUTFileName@@PAU1@@opt@@YAXPAUTFileName@@00@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x824e07a8
// FUNCTION: SHH 0x104a9e70 ??$MoveOpt@PAUTCameraControlComponentController@@PAU1@@detail@opt@@YAXPAUTCameraControlComponentController@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x824dd158
// FUNCTION: SHH 0x104a9f70 ??$Move@PAUTEnemyFocus@@PAU1@@opt@@YAXPAUTEnemyFocus@@00@Z // FUNCTION: SHH360 0x824e2730
// FUNCTION: SHH 0x104aa030 ??$Serialize@UICameraControl@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUICameraControl@@AAUTArchive@@@Z // FUNCTION: SHH360 0x824e2760
template void TXMLPropertyTextStreamWriter::Serialize<ICameraControl>(TXMLPropertyFormatter&, const char*, ICameraControl&, TArchive&);


#include "TInstRenderData.h"

void ICameraControlHelper::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1049aae0
{
	dList.Add(new TInstRenderDataSprite("target", 32.0f));
	m_helperBound.SlayEd_QueryDrawInfo(dList, 0);
	IEntity::SlayEd_QueryDrawInfo(dList);
}

// FUNCTION: SHH 0x104a8360 ??$Prop_Controller_Add__@UTCamComPrimaryFocusList@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComPrimaryFocusList@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dc2e8
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComPrimaryFocusList, TScriptDef>(const char*, TCamComPrimaryFocusList&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8460 ??$Prop_Controller_Add__@UTCamComPositioning@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComPositioning@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dc3b0
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComPositioning, TScriptDef>(const char*, TCamComPositioning&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8560 ??$Prop_Controller_Add__@UTCamComConstrainDistance@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstrainDistance@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dc478
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComConstrainDistance, TScriptDef>(const char*, TCamComConstrainDistance&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8660 ??$Prop_Controller_Add__@UTCamComConstrainPosition@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstrainPosition@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dc540
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComConstrainPosition, TScriptDef>(const char*, TCamComConstrainPosition&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8760 ??$Prop_Controller_Add__@UTCamComConstrainRotation@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstrainRotation@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dc608
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComConstrainRotation, TScriptDef>(const char*, TCamComConstrainRotation&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8860 ??$Prop_Controller_Add__@UTCamComConstrainFOV@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstrainFOV@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dc6d0
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComConstrainFOV, TScriptDef>(const char*, TCamComConstrainFOV&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8960 ??$Prop_Controller_Add__@UTCamComControlOrientation@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComControlOrientation@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dc798
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComControlOrientation, TScriptDef>(const char*, TCamComControlOrientation&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8a60 ??$Prop_Controller_Add__@UTCamComControlPivot@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComControlPivot@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dc860
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComControlPivot, TScriptDef>(const char*, TCamComControlPivot&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8b60 ??$Prop_Controller_Add__@UTCamComCollideGeometry@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComCollideGeometry@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dc928
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComCollideGeometry, TScriptDef>(const char*, TCamComCollideGeometry&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8c60 ??$Prop_Controller_Add__@UTCamComSmoothing@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComSmoothing@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dc9f0
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComSmoothing, TScriptDef>(const char*, TCamComSmoothing&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8d60 ??$Prop_Controller_Add__@UTCamComFraming@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComFraming@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dcab8
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComFraming, TScriptDef>(const char*, TCamComFraming&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8e60 ??$Prop_Controller_Add__@UTCamComLookAhead@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComLookAhead@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dcb80
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComLookAhead, TScriptDef>(const char*, TCamComLookAhead&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8f60 ??$Prop_Controller_Add__@UTCamComBlending@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComBlending@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dcc48
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComBlending, TScriptDef>(const char*, TCamComBlending&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a9060 ??$Prop_Controller_Add__@UTCamComFirstPerson@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComFirstPerson@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dcd10
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComFirstPerson, TScriptDef>(const char*, TCamComFirstPerson&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a9160 ??$Prop_Controller_Add__@UTCamComAnimatedCamera@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComAnimatedCamera@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dcdd8
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComAnimatedCamera, TScriptDef>(const char*, TCamComAnimatedCamera&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a9260 ??$Prop_Controller_Add__@UTCamComOmniNavigation@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComOmniNavigation@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x824dcea0
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComOmniNavigation, TScriptDef>(const char*, TCamComOmniNavigation&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a38f0 ??$XML_ElementInstanceList@UTCameraControlComponentBase@@UTCameraControlController@@@TXMLPropertyFormatter@@QAEXABUTCameraControlController@@AAU?$TArray@PAUTCameraControlComponentBase@@@@H@Z // FUNCTION: SHH360 0x824e5350
#include "XMLDataLoader.hpp"
// FUNCTION: SHH 0x104a59c0 ??$Res_DeserializeBinary@UICameraControl@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x824e64a8
template void* TXMLDataLoader::Res_DeserializeBinary<ICameraControl>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x104a5ed0 ??$Res_DeserializeText@UICameraControl@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x824e5458
template void* TXMLDataLoader::Res_DeserializeText<ICameraControl>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x104a7ee0 ??$XML_DeserializeBinary@UICameraControl@@@TXMLPropertyArchiveHandler@@QAE_NAAUICameraControl@@AAUTArchive@@@Z // FUNCTION: SHH360 0x824e56c8
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<ICameraControl>(ICameraControl&, TArchive&);
// FUNCTION: SHH 0x104a8130 ??$XML_DeserializeText@UICameraControl@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUICameraControl@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x824e4538
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<ICameraControl>(char const*, ICameraControl&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x104a8260 ??$XML_SerializeBinary@UICameraControl@@@TXMLPropertyArchiveHandler@@QAE_NAAUICameraControl@@AAUTArchive@@@Z // FUNCTION: SHH360 0x824e5850
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<ICameraControl>(ICameraControl&, TArchive&);
// FUNCTION: SHH 0x104a9c10 ??$Serialize@UICameraControl@@@TXMLPropertyFormatter@@AAEXPBDAAUICameraControl@@AAUTArchive@@@Z // FUNCTION: SHH360 0x824e4770
template void TXMLPropertyFormatter::Serialize<ICameraControl>(char const*, ICameraControl&, TArchive&);
// FUNCTION: SHH 0x104a9d40 ??$XML_DeserializeText@UICameraControl@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUICameraControl@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x824e2670
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<ICameraControl>(char const*, ICameraControl&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x104aa190 ??$Deserialize@UICameraControl@@@TXMLPropertyFormatter@@AAEXPBDAAUICameraControl@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x824e0870
template void TXMLPropertyFormatter::Deserialize<ICameraControl>(char const*, ICameraControl&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1049ee20 ??4TCamComConstrainRotation@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x824de788
// FUNCTION: SHH 0x1049ee90 ??4TCamComConstrainFOV@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x824de7b8
// FUNCTION: SHH 0x1049ef50 ??4TCamComControlPivot@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x824de848
// FUNCTION: SHH 0x1049f020 ??4TCamComLookAhead@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x824de968
// FUNCTION: SHH 0x1049f140 ??4TCamComOmniNavigation@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x824ea178
// FUNCTION: SHH 0x1049f660 ??4TEnemyArray@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x824e99b0
// FUNCTION: SHH 0x104a2a70 ??$XML_Deserialize@UICameraControl@@@TXMLDataLoader@@SA_NPBDAAUICameraControl@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x824e6aa8
template bool TXMLDataLoader::XML_Deserialize<ICameraControl>(const char*, ICameraControl&, const TFileName&, bool);
// FUNCTION: SHH 0x104a5b60 ??$XML_DeserializeDelegate@UICameraControl@@@TXMLDataLoader@@SA_NPBDAAUICameraControl@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x824da468
template bool TXMLDataLoader::XML_DeserializeDelegate<ICameraControl>(const char*, ICameraControl&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x104a6090 ??$XML_SerializeBinaryOnlyIfNeeded@UICameraControl@@@TXMLDataLoader@@SAXAAUICameraControl@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x824e65a8
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<ICameraControl>(ICameraControl&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x104a6400 ??$XML_ElementInstanceList@UTCameraControlComponentBase@@UTCameraControlController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTCameraControlController@@AAU?$TArray@PAUTCameraControlComponentBase@@@@H@Z // FUNCTION: SHH360 0x824e4328
// FUNCTION: SHH 0x104a6510 ??$XML_ElementInstanceList@UTCameraControlComponentBase@@UTCameraControlController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTCameraControlController@@AAU?$TArray@PAUTCameraControlComponentBase@@@@H@Z // FUNCTION: SHH360 0x824e43e0
// FUNCTION: SHH 0x104a6640 ??$XML_ElementInstanceList@UTCameraControlComponentBase@@UTCameraControlController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTCameraControlController@@AAU?$TArray@PAUTCameraControlComponentBase@@@@H@Z // FUNCTION: SHH360 0x824e2040
// FUNCTION: SHH 0x104a6840 ??$XML_ElementInstanceList@UTCameraControlComponentBase@@UTCameraControlController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTCameraControlController@@AAU?$TArray@PAUTCameraControlComponentBase@@@@H@Z // FUNCTION: SHH360 0x824dbfb8
// FUNCTION: SHH 0x104a6a50 ??4ICameraControl@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x104a7e10 ??$UninitializedCopy@PAUTFileName@@PAU1@@opt@@YAXPAUTFileName@@00@Z // FUNCTION: SHH360 0x824e0678

// FUNCTION: SHH 0x1049ed80 ??_0TVector2@@QAEAAU0@M@Z // STUB: SHH360 0x824d78f0
// FUNCTION: SHH 0x104a1a80 ??0?$TArray@PAUICameraControl@@@@QAE@XZ // FUNCTION: SHH360 0x824d98c0
// FUNCTION: SHH 0x104a1b00 ??1?$TArray@PAUICameraControl@@@@UAE@XZ // FUNCTION: SHH360 0x824dfca8
// FUNCTION: SHH 0x1049b330 static ValidateName // FUNCTION: SHH360 0x824d7918 static ValidateName

// FUNCTION: SHH360 0x824d78d0 ??XTVector2@@QAAAAU0@M@Z
// FUNCTION: SHH360 0x824d79e8 ?GetFov@TCameraPFF@@QBAMXZ
// FUNCTION: SHH360 0x824d79f0 ?IsActive@TFullscreenEffect@@QAA_NXZ
// FUNCTION: SHH360 0x824d79f8 ?IsActive@TCameraControlBlender@@QAA_NXZ
// FUNCTION: SHH360 0x824d7a00 ?StillTicking@TCameraControlBlender@@QAA_NXZ
// FUNCTION: SHH360 0x824d7a20 ?XML_GetName@TCamComPrimaryFocusList@@SAPBDXZ
// FUNCTION: SHH360 0x824d7a30 ?XML_GetName@TCamComPositioning@@SAPBDXZ
// FUNCTION: SHH360 0x824d7a40 ?XML_GetName@TCamComConstrainDistance@@SAPBDXZ
// FUNCTION: SHH360 0x824d7a50 ?XML_GetName@TCamComConstrainPosition@@SAPBDXZ
// FUNCTION: SHH360 0x824d7a60 ?XML_GetName@TCamComConstrainRotation@@SAPBDXZ
// FUNCTION: SHH360 0x824d7a70 ?XML_GetName@TCamComConstrainFOV@@SAPBDXZ
// FUNCTION: SHH360 0x824d7a80 ?XML_GetName@TCamComControlOrientation@@SAPBDXZ
// FUNCTION: SHH360 0x824d7a90 ?XML_GetName@TCamComControlPivot@@SAPBDXZ
// FUNCTION: SHH360 0x824d7aa0 ?XML_GetName@TCamComCollideGeometry@@SAPBDXZ
// FUNCTION: SHH360 0x824d7ab0 ?XML_GetName@TCamComSmoothing@@SAPBDXZ
// FUNCTION: SHH360 0x824d7ac0 ?XML_GetName@TCamComFraming@@SAPBDXZ
// FUNCTION: SHH360 0x824d7ad0 ?XML_GetName@TCamComBlending@@SAPBDXZ
// FUNCTION: SHH360 0x824d7ae0 ?XML_GetName@TCamComLookAhead@@SAPBDXZ
// FUNCTION: SHH360 0x824d7af0 ?XML_GetName@TCamComFirstPerson@@SAPBDXZ
// FUNCTION: SHH360 0x824d7b00 ?SetCameraData@ICameraControl@@QAAXABUTCamData@@@Z
// FUNCTION: SHH360 0x824d7b28 ?GetPriority@ICameraControl@@QAA?AW4ECameraPriority@@XZ
// FUNCTION: SHH360 0x824d7b30 ?GetTemplateBoundSphere@TRndDynamicRenderable@@QBAABUTBoundSphere@@XZ
// FUNCTION: SHH360 0x824d7b38 ?XML_GetName@TCamComAnimatedCamera@@SAPBDXZ
// FUNCTION: SHH360 0x824d7b48 ?XML_GetName@TCamComOmniNavigation@@SAPBDXZ
// FUNCTION: SHH360 0x824d7b58 ??1?$TScriptDefTemplate@UICameraControlManager@@@@UAA@XZ
// FUNCTION: SHH360 0x824d84d0 ??1?$TScriptDefTemplate@UICameraControl@@@@UAA@XZ
// FUNCTION: SHH360 0x824d8690 ??RTCameraControlController@@QBAPAUTCameraControlComponentBase@@AAUTXMLPropertyFormatter@@PBD@Z
// FUNCTION: SHH360 0x824d8720 ??1?$TScriptDefTemplate@UICameraControlHelper@@@@UAA@XZ
// FUNCTION: SHH360 0x824d8890 ??1?$TScriptDefTemplate@UICameraControlTriggerBound@@@@UAA@XZ
// FUNCTION: SHH360 0x824d8fa0 ?GetTrait@?$TControllerInterface@IUTCameraControlComponentBase@@@@QAAIXZ
// FUNCTION: SHH360 0x824d8fa8 ?GetData@?$TControllerInterface@IUTCameraControlComponentBase@@@@QAAPAUTCameraControlComponentBase@@XZ
// FUNCTION: SHH360 0x824d90a0 ??0?$TScriptDefTemplate@UICameraControlManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x824d91c0 ??0?$TScriptDefTemplate@UICameraControl@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x824d92e0 ??0?$TScriptDefTemplate@UICameraControlHelper@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x824d9518 ??0?$TScriptDefTemplate@UICameraControlTriggerBound@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x824d9560 ?GetRTTIName@ICameraControlTriggerBound@@SAPBDXZ
// FUNCTION: SHH360 0x824d9788 ??4?$IInstancePtr@UICameraControlHelper@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824d9810 ?Length@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QBAHXZ
// FUNCTION: SHH360 0x824d9890 ?Length@?$TArray@UTActiveCameraControl@@@@QBAHXZ
// FUNCTION: SHH360 0x824d9898 ?Begin@?$TArray@UTActiveCameraControl@@@@QAAPAUTActiveCameraControl@@XZ
// FUNCTION: SHH360 0x824d98a0 ?End@?$TArray@UTActiveCameraControl@@@@QAAPAUTActiveCameraControl@@XZ
// FUNCTION: SHH360 0x824d9938 ?Length@?$TArray@PAUICameraControl@@@@QBAHXZ
// FUNCTION: SHH360 0x824d99b8 ?Length@?$TArray@UTCameraControlComponentController@@@@QBAHXZ
// FUNCTION: SHH360 0x824d99c0 ??0?$IInstancePtr@UIScreenShake@@@@QAA@PAUIScreenShake@@@Z
// FUNCTION: SHH360 0x824d9a20 ??$?4UICharacter@@@?$IInstancePtr@UIObject@@@@QAAAAU0@PAUICharacter@@@Z
// FUNCTION: SHH360 0x824d9ff8 ?IsPtrType@?$type_utils@U?$IInstancePtr@UIScreenShake@@@@@@SA_NXZ
// FUNCTION: SHH360 0x824da000 ?IsInGlobalHeap@?$type_utils@U?$IInstancePtr@UIScreenShake@@@@@@SA_NABU?$IInstancePtr@UIScreenShake@@@@@Z
// FUNCTION: SHH360 0x824da008 ?IsPtrType@?$type_utils@UTActiveCameraControl@@@@SA_NXZ
// FUNCTION: SHH360 0x824da010 ?IsInGlobalHeap@?$type_utils@UTActiveCameraControl@@@@SA_NABUTActiveCameraControl@@@Z
// FUNCTION: SHH360 0x824da018 ?IsPtrType@?$type_utils@PAUICameraControl@@@@SA_NXZ
// FUNCTION: SHH360 0x824da020 ?IsInGlobalHeap@?$type_utils@PAUICameraControl@@@@SA_NPBUICameraControl@@@Z
// FUNCTION: SHH360 0x824da028 ?IsPtrType@?$type_utils@UTCameraControlComponentController@@@@SA_NXZ
// FUNCTION: SHH360 0x824da030 ?IsInGlobalHeap@?$type_utils@UTCameraControlComponentController@@@@SA_NABUTCameraControlComponentController@@@Z
// FUNCTION: SHH360 0x824da038 ?IsPtrType@?$type_utils@PAUTCameraControlComponentBase@@@@SA_NXZ
// FUNCTION: SHH360 0x824da040 ?IsInGlobalHeap@?$type_utils@PAUTCameraControlComponentBase@@@@SA_NPBUTCameraControlComponentBase@@@Z
// FUNCTION: SHH360 0x824da048 ?IsPtrType@?$type_utils@UTFileName@@@@SA_NXZ
// FUNCTION: SHH360 0x824da050 ?IsInGlobalHeap@?$type_utils@UTFileName@@@@SA_NABUTFileName@@@Z
// FUNCTION: SHH360 0x824da058 ?Begin@?$TArray@UTPrimaryFocus@@@@QBAPBUTPrimaryFocus@@XZ
// FUNCTION: SHH360 0x824da060 ?Begin@?$TArray@UTCameraControlBlenderData@@@@QBAPBUTCameraControlBlenderData@@XZ
// FUNCTION: SHH360 0x824da068 ?Begin@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAAPAU?$IInstancePtr@UIScreenShake@@@@XZ
// FUNCTION: SHH360 0x824da070 ?End@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAAPAU?$IInstancePtr@UIScreenShake@@@@XZ
// FUNCTION: SHH360 0x824da110 ??0?$IInstancePtr@UIScreenShake@@@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x824da120 ?GetPtr@?$IInstancePtr@UIScreenShake@@@@QBAPAUIScreenShake@@XZ
// FUNCTION: SHH360 0x824da128 ??$?8UIScreenShake@@U0@@@YA_NABU?$IInstancePtr@UIScreenShake@@@@0@Z
// FUNCTION: SHH360 0x824da178 ?Capacity@?$TArray@UTActiveCameraControl@@@@QBAHXZ
// FUNCTION: SHH360 0x824da2c0 ?Begin@?$TArray@PAUICameraControl@@@@QAAPAPAUICameraControl@@XZ
// FUNCTION: SHH360 0x824da2c8 ?End@?$TArray@PAUICameraControl@@@@QAAPAPAUICameraControl@@XZ
// FUNCTION: SHH360 0x824da3b0 ?Begin@?$TArray@UTCameraControlComponentController@@@@QAAPAUTCameraControlComponentController@@XZ
// FUNCTION: SHH360 0x824da3b8 ?End@?$TArray@UTCameraControlComponentController@@@@QAAPAUTCameraControlComponentController@@XZ
// FUNCTION: SHH360 0x824da458 ?Begin@?$TArray@UTEnemyFocus@@@@QAAPAUTEnemyFocus@@XZ
// FUNCTION: SHH360 0x824da460 ?Begin@?$TArray@UTEnemyFocus@@@@QBAPBUTEnemyFocus@@XZ
// FUNCTION: SHH360 0x824da5c8 ??$Prop_AddGrp__@UTHelperBound@@UTScriptDef@@@TPropertySystem@@IAAPAUTProperty@@PBDAAUTHelperBound@@G0H@Z
// FUNCTION: SHH360 0x824da658 ?IsPtrType@?$type_utils@UTEnemyFocus@@@@SA_NXZ
// FUNCTION: SHH360 0x824da660 ?IsInGlobalHeap@?$type_utils@UTEnemyFocus@@@@SA_NABUTEnemyFocus@@@Z
// FUNCTION: SHH360 0x824da6e8 ??$DestroyOpt@PAPAUICameraControl@@@detail@opt@@YAXPAPAUICameraControl@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824da740 ?Length@?$TArray@UTEnemyFocus@@@@QBAHXZ
// FUNCTION: SHH360 0x824da748 ??$DestroyOpt@PAUTEnemyFocus@@@detail@opt@@YAXPAUTEnemyFocus@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824da778 ??_G?$IInstancePtr@UIScreenShake@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x824da7b8 ??_GTActiveCameraControl@@QAAPAXI@Z
// FUNCTION: SHH360 0x824da7f8 ??_GTCameraControlComponentController@@QAAPAXI@Z
// FUNCTION: SHH360 0x824da848 ??4?$IInstancePtr@UIScreenShake@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824da858 ??$UninitializedCopyOpt@PAPAUICameraControl@@PAPAU1@@detail@opt@@YAXPAPAUICameraControl@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824da880 ??$UninitializedCopyOpt@PAPAUTCameraControlComponentBase@@PAPAU1@@detail@opt@@YAXPAPAUTCameraControlComponentBase@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824da8d0 ??$placement_new@U?$IInstancePtr@UIScreenShake@@@@U1@@@YAPAU?$IInstancePtr@UIScreenShake@@@@PAXABU0@@Z
// FUNCTION: SHH360 0x824da8f0 ??$MoveOpt@PAUICameraControl@@@detail@opt@@YAXPAPAUICameraControl@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824da910 ??$placement_new@UTCameraControlComponentController@@U1@@@YAPAUTCameraControlComponentController@@PAXABU0@@Z
// FUNCTION: SHH360 0x824da928 ??$MoveOpt@PAUTCameraControlComponentBase@@@detail@opt@@YAXPAPAUTCameraControlComponentBase@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824da948 ??$placement_new@UTFileName@@U1@@@YAPAUTFileName@@PAXABU0@@Z
// FUNCTION: SHH360 0x824da9a0 ??$Serialize@UICameraControl@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUICameraControl@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x824da9e8 ??$Deserialize@UICameraControl@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUICameraControl@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x824daa00 ??$Deserialize@UICameraControl@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUICameraControl@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x824daa18 ??$Deserialize@UICameraControl@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUICameraControl@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x824daa30 ??0TFullscreenEffect@@QAA@XZ
// FUNCTION: SHH360 0x824dabf0 ?GetRTTI@ICameraControlTriggerBound@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824db710 ??4TCameraControlComponentBase@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824dbce0 ?IsEmpty@?$TArray@UTActiveCameraControl@@@@QBA_NXZ
// FUNCTION: SHH360 0x824dbd00 ?Back@?$TArray@UTActiveCameraControl@@@@QAAAAUTActiveCameraControl@@XZ
// FUNCTION: SHH360 0x824dbd10 ??A?$TArray@UTActiveCameraControl@@@@QAAAAUTActiveCameraControl@@H@Z
// FUNCTION: SHH360 0x824dbd28 ??A?$TArray@PAUICameraControl@@@@QAAAAPAUICameraControl@@H@Z
// FUNCTION: SHH360 0x824dbd30 ?IsEmpty@?$TArray@UTCameraControlComponentController@@@@QBA_NXZ
// FUNCTION: SHH360 0x824dbd50 ?Back@?$TArray@UTCameraControlComponentController@@@@QAAAAUTCameraControlComponentController@@XZ
// FUNCTION: SHH360 0x824dbd60 ??A?$TArray@UTCameraControlComponentController@@@@QAAAAUTCameraControlComponentController@@H@Z
// FUNCTION: SHH360 0x824dbd68 ?IsEmpty@?$TArray@PAUTCameraControlComponentBase@@@@QBA_NXZ
// FUNCTION: SHH360 0x824dbd88 ??C?$IInstancePtr@UIScreenShake@@@@QBAPAUIScreenShake@@XZ
// FUNCTION: SHH360 0x824dbe70 ??$Prop_AddGrp_@UTHelperBound@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTHelperBound@@G0H@Z
// FUNCTION: SHH360 0x824dbe78 ??0TCameraPFF@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x824dbeb8 ?End@?$TArray@UTPrimaryFocus@@@@QBAPBUTPrimaryFocus@@XZ
// FUNCTION: SHH360 0x824dbed0 ?End@?$TArray@UTCameraControlBlenderData@@@@QBAPBUTCameraControlBlenderData@@XZ
// FUNCTION: SHH360 0x824dbf68 ??$Destroy@PAPAUICameraControl@@@opt@@YAXPAPAUICameraControl@@0@Z
// FUNCTION: SHH360 0x824dbf70 ?Back@?$TArray@PBD@@QBAABQBDXZ
// FUNCTION: SHH360 0x824dbf80 ?End@?$TArray@UTEnemyFocus@@@@QAAPAUTEnemyFocus@@XZ
// FUNCTION: SHH360 0x824dbf98 ?End@?$TArray@UTEnemyFocus@@@@QBAPBUTEnemyFocus@@XZ
// FUNCTION: SHH360 0x824dbfb0 ??$Destroy@PAUTEnemyFocus@@@opt@@YAXPAUTEnemyFocus@@0@Z
// FUNCTION: SHH360 0x824dc190 ??$DestroyOpt@PAU?$IInstancePtr@UIScreenShake@@@@@detail@opt@@YAXPAU?$IInstancePtr@UIScreenShake@@@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824dc198 ??$DestroyOpt@PAUTActiveCameraControl@@@detail@opt@@YAXPAUTActiveCameraControl@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824dc248 ??$UninitializedCopy@PAPAUICameraControl@@PAPAU1@@opt@@YAXPAPAUICameraControl@@00@Z
// FUNCTION: SHH360 0x824dc270 ??$DestroyOpt@PAUTCameraControlComponentController@@@detail@opt@@YAXPAUTCameraControlComponentController@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824dc2c0 ??$UninitializedCopy@PAPAUTCameraControlComponentBase@@PAPAU1@@opt@@YAXPAPAUTCameraControlComponentBase@@00@Z
// FUNCTION: SHH360 0x824dcf68 ??$UninitializedCopyOpt@PAU?$IInstancePtr@UIScreenShake@@@@PAU1@@detail@opt@@YAXPAU?$IInstancePtr@UIScreenShake@@@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824dcf98 ??$Move@PAPAUICameraControl@@PAPAU1@@opt@@YAXPAPAUICameraControl@@00@Z
// FUNCTION: SHH360 0x824dcfb8 ??$UninitializedCopyOpt@PAUTCameraControlComponentController@@PAU1@@detail@opt@@YAXPAUTCameraControlComponentController@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824dd0b0 ??$Move@PAPAUTCameraControlComponentBase@@PAPAU1@@opt@@YAXPAPAUTCameraControlComponentBase@@00@Z
// FUNCTION: SHH360 0x824dd0d0 ??$UninitializedCopyOpt@PAUTFileName@@PAU1@@detail@opt@@YAXPAUTFileName@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824dd128 ??$MoveOpt@PAU?$IInstancePtr@UIScreenShake@@@@PAU1@@detail@opt@@YAXPAU?$IInstancePtr@UIScreenShake@@@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824dd1b0 ??$MoveOpt@PAUTFileName@@PAU1@@detail@opt@@YAXPAUTFileName@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824dd208 ??$placement_new@UTEnemyFocus@@U1@@@YAPAUTEnemyFocus@@PAXABU0@@Z
// FUNCTION: SHH360 0x824de720 ??4TCamComPositioning@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824de748 ??4TCamComConstrainDistance@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824de770 ??4TCamComConstrainPosition@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824de828 ??4TCamComControlOrientation@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824de8b0 ??4TCamComCollideGeometry@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824de8f0 ??4TCamComSmoothing@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824de938 ??4TCamComFraming@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824de9a0 ??4TCamComAnimatedCamera@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824dfde0 ?IsEmpty@?$TStack@PBD@@QBA_NXZ
// FUNCTION: SHH360 0x824dff68 ??$Destroy@PAU?$IInstancePtr@UIScreenShake@@@@@opt@@YAXPAU?$IInstancePtr@UIScreenShake@@@@0@Z
// FUNCTION: SHH360 0x824e0068 ?Erase@?$TArray@PBD@@QAAXPAPBD@Z
// FUNCTION: SHH360 0x824e03c8 ??$UninitializedCopy@PAU?$IInstancePtr@UIScreenShake@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIScreenShake@@@@00@Z
// FUNCTION: SHH360 0x824e06d8 ??$Move@PAUTCameraControlComponentController@@PAU1@@opt@@YAXPAUTCameraControlComponentController@@00@Z
// FUNCTION: SHH360 0x824e07d8 ??$UninitializedCopyOpt@PAUTEnemyFocus@@PAU1@@detail@opt@@YAXPAUTEnemyFocus@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824e09a0 ??$MoveOpt@PAUTEnemyFocus@@PAU1@@detail@opt@@YAXPAUTEnemyFocus@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824e0cd8 ??4TCamComFirstPerson@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824e12a0 ?RemoveItem@?$TArray@PAUICameraControl@@@@QAA_NABQAUICameraControl@@@Z
// FUNCTION: SHH360 0x824e1610 ??$Prop_Controller_Add_@UTCamComPrimaryFocusList@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComPrimaryFocusList@@0H@Z
// FUNCTION: SHH360 0x824e1630 ??$Prop_Controller_Add_@UTCamComPositioning@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComPositioning@@0H@Z
// FUNCTION: SHH360 0x824e1650 ??$Prop_Controller_Add_@UTCamComConstrainDistance@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComConstrainDistance@@0H@Z
// FUNCTION: SHH360 0x824e1670 ??$Prop_Controller_Add_@UTCamComConstrainPosition@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComConstrainPosition@@0H@Z
// FUNCTION: SHH360 0x824e1690 ??$Prop_Controller_Add_@UTCamComConstrainRotation@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComConstrainRotation@@0H@Z
// FUNCTION: SHH360 0x824e16b0 ??$Prop_Controller_Add_@UTCamComConstrainFOV@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComConstrainFOV@@0H@Z
// FUNCTION: SHH360 0x824e16d0 ??$Prop_Controller_Add_@UTCamComControlOrientation@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComControlOrientation@@0H@Z
// FUNCTION: SHH360 0x824e16f0 ??$Prop_Controller_Add_@UTCamComControlPivot@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComControlPivot@@0H@Z
// FUNCTION: SHH360 0x824e1710 ??$Prop_Controller_Add_@UTCamComCollideGeometry@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComCollideGeometry@@0H@Z
// FUNCTION: SHH360 0x824e1730 ??$Prop_Controller_Add_@UTCamComSmoothing@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComSmoothing@@0H@Z
// FUNCTION: SHH360 0x824e1750 ??$Prop_Controller_Add_@UTCamComFraming@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComFraming@@0H@Z
// FUNCTION: SHH360 0x824e1770 ??$Prop_Controller_Add_@UTCamComLookAhead@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComLookAhead@@0H@Z
// FUNCTION: SHH360 0x824e1790 ??$Prop_Controller_Add_@UTCamComBlending@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComBlending@@0H@Z
// FUNCTION: SHH360 0x824e17b0 ??$Prop_Controller_Add_@UTCamComFirstPerson@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComFirstPerson@@0H@Z
// FUNCTION: SHH360 0x824e17d0 ??$Prop_Controller_Add_@UTCamComAnimatedCamera@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComAnimatedCamera@@0H@Z
// FUNCTION: SHH360 0x824e17f0 ??$Prop_Controller_Add_@UTCamComOmniNavigation@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComOmniNavigation@@0H@Z
// FUNCTION: SHH360 0x824e1a50 ??0TCamData@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x824e2388 ?SetLength@?$TArray@PBD@@QAAXHABQBD@Z
// FUNCTION: SHH360 0x824e3d18 ?RemoveItem@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAA_NABU?$IInstancePtr@UIScreenShake@@@@@Z
// FUNCTION: SHH360 0x824e3ed8 ?Push@?$TStack@PBD@@QAAXABQBD@Z
// FUNCTION: SHH360 0x824e4600 ??$placement_new@UTActiveCameraControl@@U1@@@YAPAUTActiveCameraControl@@PAXABU0@@Z
// FUNCTION: SHH360 0x824e4820 ??$MoveOpt@PAUTActiveCameraControl@@PAU1@@detail@opt@@YAXPAUTActiveCameraControl@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824e5148 ??0?$TStack@PBD@@QAA@XZ
// FUNCTION: SHH360 0x824e5578 ??$MoveBackwardsOpt@PAUTActiveCameraControl@@PAU1@@detail@opt@@YAXPAUTActiveCameraControl@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824e5608 ?Reserve@?$TArray@UTEnemyFocus@@@@QAAXH@Z
// FUNCTION: SHH360 0x824e5960 ??$UninitializedCopyOpt@PAUTActiveCameraControl@@PAU1@@detail@opt@@YAXPAUTActiveCameraControl@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824e9970 ??4TCamComBlending@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824ea510 ??4TCamComPrimaryFocusList@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824da9b8 ??$Serialize@UICameraControl@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUICameraControl@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x824da9d0 ??$Serialize@UICameraControl@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUICameraControl@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x824dd280 ??$Deserialize@UICameraControl@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUICameraControl@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH360 0x83190178 static ??__E__s_ICameraControlManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x831901e8 static ??__E__s_ICameraControlScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83190258 static ??__E__s_ICameraControlHelperScriptDef@@YAXXZ
// FUNCTION: SHH360 0x831902c8 static ??__E__s_ICameraControlTriggerBoundScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de980 static ??__FCameraModeName@?1??Debug_GetCameraModeName@ICameraControlManager@@QAAPBDXZ@YAXXZ
// FUNCTION: SHH360 0x832de990 static ??__F__s_ICameraControlManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de9a0 static ??__F__s_ICameraControlScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de9b0 static ??__F__s_ICameraControlHelperScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de9c0 static ??__F__s_ICameraControlTriggerBoundScriptDef@@YAXXZ

#ifdef _XBOX
// FUNCTION: SHH360 0x824e02a0 ??$Prop_Controller_Add_@UTCamComPrimaryFocusList@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComPrimaryFocusList@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComPrimaryFocusList&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e02a8 ??$Prop_Controller_Add_@UTCamComPositioning@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComPositioning@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComPositioning&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e02b0 ??$Prop_Controller_Add_@UTCamComConstrainDistance@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComConstrainDistance@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComConstrainDistance&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e02b8 ??$Prop_Controller_Add_@UTCamComConstrainPosition@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComConstrainPosition@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComConstrainPosition&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e02c0 ??$Prop_Controller_Add_@UTCamComConstrainRotation@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComConstrainRotation@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComConstrainRotation&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e02c8 ??$Prop_Controller_Add_@UTCamComConstrainFOV@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComConstrainFOV@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComConstrainFOV&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e02d0 ??$Prop_Controller_Add_@UTCamComControlOrientation@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComControlOrientation@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComControlOrientation&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e02d8 ??$Prop_Controller_Add_@UTCamComControlPivot@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComControlPivot@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComControlPivot&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e02e0 ??$Prop_Controller_Add_@UTCamComCollideGeometry@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComCollideGeometry@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComCollideGeometry&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e02e8 ??$Prop_Controller_Add_@UTCamComSmoothing@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComSmoothing@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComSmoothing&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e02f0 ??$Prop_Controller_Add_@UTCamComFraming@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComFraming@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComFraming&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e02f8 ??$Prop_Controller_Add_@UTCamComLookAhead@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComLookAhead@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComLookAhead&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e0300 ??$Prop_Controller_Add_@UTCamComBlending@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComBlending@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComBlending&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e0308 ??$Prop_Controller_Add_@UTCamComFirstPerson@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComFirstPerson@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComFirstPerson&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e0310 ??$Prop_Controller_Add_@UTCamComAnimatedCamera@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComAnimatedCamera@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComAnimatedCamera&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824e0318 ??$Prop_Controller_Add_@UTCamComOmniNavigation@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComOmniNavigation@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComOmniNavigation&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x824dbc60 ??A?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAAAAU?$IInstancePtr@UIScreenShake@@@@H@Z
template IInstancePtr<IScreenShake>& TArray<IInstancePtr<IScreenShake> >::operator[](int);
#endif
