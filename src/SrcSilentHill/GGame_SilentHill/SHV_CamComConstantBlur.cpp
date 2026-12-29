// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
#include <TXMLPropertyFormatter.h>
// include: c:\slayer\PC\Slayer\standard
#include "SHV_CamComConstantBlur.h"
#include "StdDynArray.hpp"
#include <TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
#include "GO.h"
#include <limits.h>
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
TCamComConstantBlur::TCamComConstantBlur() // FUNCTION: SHH 0x10d220d0 // FUNCTION: SHH360 0x82a74d78
{
	m_curBlur = 0.0f;
	m_maxBlur = 1.02f;
	m_blurFadeInTime = 1.0f;
}
TCamComConstantBlur::~TCamComConstantBlur() // FUNCTION: SHH 0x10d22170 // FUNCTION: SHH360 0x82a74a60
{
	TGO::RunningEditor(); // R36: retail queries editor state and discards the result.
}

void TCamComConstantBlur::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d221d0 // FUNCTION: SHH360 0x82a74ae0
{
	pScriptDef->Prop_AddFlt("BlurAmount", m_maxBlur, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddStr("BlurTexture", m_textureName, 0);
	pScriptDef->Prop_AddFlt("BlurFadeInTime", m_blurFadeInTime, 0, -1.0e38f, 1.0e38f);
	Parent::Prop_Serialize(pScriptDef);
}

void TCamComConstantBlur::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10d22270 // XML helper locals, stack layout or inline boundaries differ from retail. // FUNCTION: SHH360 0x82a74f30
{
	formatter.XML_Attr("BlurAmount", m_maxBlur);
	formatter.XML_Attr("BlurTexture", m_textureName);
	formatter.XML_Attr("BlurFadeInTime", m_blurFadeInTime);
}


void TCamComConstantBlur::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10d222c0 // FUNCTION: SHH360 0x82a74bc0
{
	TCameraControlComponentBase::Init(pOwner);
	m_hTexture = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_textureName, false);
}









void TCamComConstantBlur::Trigger() // FUNCTION: SHH 0x10d22320 // FUNCTION: SHH360 0x82a74c20
{
	m_elapsed = 0.0f;
}




void TCamComConstantBlur::UnTrigger() // FUNCTION: SHH 0x10d22340 // FUNCTION: SHH360 0x82a74c30
{
}





void TCamComConstantBlur::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10d22350 // FUNCTION: SHH360 0x82a74c38
{
}









void TCamComConstantBlur::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d22360 // FUNCTION: SHH360 0x82a74e58
{
	dStrings.Add(TColorString(g_colorCyan, "    << BLUR >>"));
	TString tStr("      Blur Amount: %0.4f", m_curBlur);
	dStrings.Add(TColorString(g_colorCyan, tStr));
}






// FUNCTION: SHH 0x10d22880 ??_ETCamComConstantBlur@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a74de8

// FUNCTION: SHH 0x10d224d0 static ValidateName // FUNCTION: SHH360 0x82a74990 static ValidateName

// FUNCTION: SHH360 0x82a74aa8 ?GetRTTIName@TCamComConstantBlur@@SAPBDXZ
// FUNCTION: SHH360 0x82a74c40 ?GetRTTI@TCamComConstantBlur@@SA?AUTTypeInfoPrim@@XZ
