#include "SHV_IChangeClipPlane.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICameraControl.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"

INSTANCE_IMPLEMENT(IChangeClipPlane, IEntity) // FUNCTION: SHH 0x10e27e60 // FUNCTION: SHH 0x10e27e70 // FUNCTION: SHH 0x10e27e80 // FUNCTION: SHH 0x10e27e90 // FUNCTION: SHH 0x10e27ea0 // FUNCTION: SHH360 0x82b26760 // FUNCTION: SHH360 0x82b26770 // FUNCTION: SHH360 0x82b26780 // FUNCTION: SHH360 0x82b26788 // FUNCTION: SHH360 0x82b26798






IChangeClipPlane::IChangeClipPlane() : m_fNearClipValue(0.0f), m_fFarClipValue(0.0f), m_fOldNearClipValue(0.0f), m_fOldFarClipValue(0.0f), m_pSetOnCamera(0) // FUNCTION: SHH 0x10e27ee0 // FUNCTION: SHH360 0x82b267c8
{

}

void IChangeClipPlane::Trigger() // FUNCTION: SHH 0x10e27f60 // FUNCTION: SHH360 0x82b26e80
{
	Parent::Trigger();

	ICameraControlManager* pCamera = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	if (pCamera)
	{
		TRndCamera* pRndCamera = pCamera->GetRenderCamera();
		if (pRndCamera)
		{
			if (m_fFarClipValue != 0.0)
			{
				m_fOldFarClipValue = pRndCamera->GetFarClip();
				pRndCamera->SetFarClip(m_fFarClipValue);
			}

			if (m_fNearClipValue != 0.0)
			{
				m_fOldNearClipValue = pRndCamera->GetNearClip();
				pRndCamera->SetNearClip(m_fNearClipValue);
			}

			m_pSetOnCamera = pRndCamera;
		}
	}
}

void IChangeClipPlane::UnTrigger() // FUNCTION: SHH 0x10e28050 // FUNCTION: SHH360 0x82b26850
{
	Parent::UnTrigger();

	if (m_pSetOnCamera)
	{
		if (m_fOldFarClipValue != 0.0)
			m_pSetOnCamera->SetFarClip(m_fOldFarClipValue);

		if (m_fOldNearClipValue != 0.0)
			m_pSetOnCamera->SetNearClip(m_fOldNearClipValue);
	}
}

void IChangeClipPlane::Prop_Serialize() // FUNCTION: SHH 0x10e280e0 // FUNCTION: SHH360 0x82b26978
{
	Parent::Prop_Serialize();


	GetClassScriptDef()->Prop_AddFlt("Near clip value", m_fNearClipValue, 0, -1.0e38f, 1.0e38f)->SetHelpText("If non-zero, the camera's near clip plane will be set to this distance.");


	GetClassScriptDef()->Prop_AddFlt("Far clip value", m_fFarClipValue, 0, -1.0e38f, 1.0e38f)->SetHelpText("If non-zero, the camera's far clip plane will be set to this distance.");
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e28370 ??_GIChangeClipPlane@@UAEPAXI@Z // FUNCTION: SHH360 0x82b26df8
// FUNCTION: SHH 0x10e28700 ??_G?$TScriptDefTemplate@UIChangeClipPlane@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b26c70
// FUNCTION: SHH 0x10e283b0 ?CreateInstance@?$TScriptDefTemplate@UIChangeClipPlane@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b26a78
// FUNCTION: SHH 0x10e28530 ?GetTypeInfo@?$TScriptDefTemplate@UIChangeClipPlane@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b26e48
// FUNCTION: SHH 0x10e28560 ?CreateDefaultInstance@?$TScriptDefTemplate@UIChangeClipPlane@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b26b50

// FUNCTION: SHH360 0x82b26758 ??1?$TScriptDefTemplate@UIChangeClipPlane@@@@UAA@XZ
// FUNCTION: SHH360 0x82b26828 ?GetRTTIName@IChangeClipPlane@@SAPBDXZ
// FUNCTION: SHH360 0x82b26a30 ??0?$TScriptDefTemplate@UIChangeClipPlane@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b26cc0 ?GetRTTI@IChangeClipPlane@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x83197658 static ??__E__s_IChangeClipPlaneScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e07e8 static ??__F__s_IChangeClipPlaneScriptDef@@YAXXZ
