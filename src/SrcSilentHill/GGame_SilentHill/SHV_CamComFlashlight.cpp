#include "SHV_CamComFlashlight.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"

#include <limits.h>
#include "GO.h"
#include "ICharacter.h"
#include "../GScript_SilentHill/SHV_AlexCharacter.h"
#include "SHV_IAlex.h"
#include "IPoint.h"
#include "TInstRenderData.h"
#include "ICameraControl.h"
TSHVCamComFlashlight::TSHVCamComFlashlight() : m_pointSource(0), m_pointTarget(0) // FUNCTION: SHH 0x10d233e0 // FUNCTION: SHH360 0x82a757f0
{
}


TSHVCamComFlashlight::~TSHVCamComFlashlight() // FUNCTION: SHH 0x10d23430 // FUNCTION: SHH360 0x82a759b0
{
}


void TSHVCamComFlashlight::Trigger() // FUNCTION: SHH 0x10d23450 // FUNCTION: SHH360 0x82a75a28
{
	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());
	if (!pAlex)
		return;

	TFlashlight* pFlashlight = &pAlex->m_LightFlashlight;
	if (m_pointSource)
		pFlashlight->SetSourceTrackObject(m_pointSource, TVector::ZERO);

	if (m_pointTarget)
	{
		pFlashlight->SetInterpTargetMode(false);
		// The original checks the target point and then passes the source point.
		pFlashlight->SetTargetTrackObject(m_pointSource, TVector::ZERO);
	}
}


void TSHVCamComFlashlight::UnTrigger() // FUNCTION: SHH 0x10d234f0 // FUNCTION: SHH360 0x82a75790
{
	char_script_Alex* pAlexScript = static_cast<char_script_Alex*>(static_cast<ICharacter*>(TGO::GetPlayer())->m_script);
	pAlexScript->Flashlight_SetSourceAndTargetToDefault();
}



void TSHVCamComFlashlight::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d23520 // FUNCTION: SHH360 0x82a757c8
{
	Parent::Prop_Serialize(pScriptDef);
}












void TSHVCamComFlashlight::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d23830 // FUNCTION: SHH360 0x82a757d0
{
}


void TSHVCamComFlashlight::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d23840 // FUNCTION: SHH360 0x82a75af0
{
	dStrings.Add(TColorString(g_colorCyan, "    << Flashlight >>"));
}



void TSHVCamComFlashlight::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList, ICameraControl* pOwner) // FUNCTION: SHH 0x10d23540
{
	if (m_pointSource && pOwner)
	{
		dList.Add(new TInstRenderDataLink(pOwner, m_pointSource, g_colorMagenta, true, 1.0f, false));
	}
	if (m_pointTarget && pOwner)
	{
		dList.Add(new TInstRenderDataLink(pOwner, m_pointTarget, g_colorMagenta, true, 1.0f, false));
	}
	Parent::SlayEd_QueryDrawInfo(dList, pOwner);
}



// FUNCTION: SHH 0x10d23b90 ??_GTSHVCamComFlashlight@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a759c8

// FUNCTION: SHH360 0x82a757d8 ??0?$IInstancePtr@UIPoint@@@@QAA@H@Z
// FUNCTION: SHH360 0x82a757e0 ??1?$IInstancePtr@UIPoint@@@@QAA@XZ
// FUNCTION: SHH360 0x82a757e8 ?GetPtr@?$IInstancePtr@UIPoint@@@@QBAPAUIPoint@@XZ
// FUNCTION: SHH360 0x82a75838 ?GetRTTIName@TSHVCamComFlashlight@@SAPBDXZ
// FUNCTION: SHH360 0x82a75878 ?GetRTTI@TSHVCamComFlashlight@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a759c0 ??B?$IInstancePtr@UIPoint@@@@QBAPAUIPoint@@XZ
