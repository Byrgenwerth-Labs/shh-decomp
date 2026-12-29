// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
#include <TXMLPropertyFormatter.h>
// include: c:\slayer\PC\Slayer\standard
#include "SHV_CamComPlayerOpacity.h"
#include "StdDynArray.hpp"
#include <TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
#include <limits.h>
#include "GO.h"




TCamComPlayerOpacity::TCamComPlayerOpacity() : m_opacity(1.0f) // FUNCTION: SHH 0x10d31510 // FUNCTION: SHH360 0x82a7e5a0
{
}





TCamComPlayerOpacity::~TCamComPlayerOpacity() // FUNCTION: SHH 0x10d31540 // FUNCTION: SHH360 0x82a7e620
{
}





void TCamComPlayerOpacity::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d31560 // FUNCTION: SHH360 0x82a7e630
{
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}





void TCamComPlayerOpacity::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10d31580 // XML helper locals, stack layout or inline boundaries differ from retail. // FUNCTION: SHH360 0x82a7e8a0
{
	formatter.XML_Attr("Opacity", m_opacity);
}








void TCamComPlayerOpacity::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10d315b0 // FUNCTION: SHH360 0x82a7e638
{

	TCameraUtility::Set_FadeOpacity(TGO::GetPlayer(), m_opacity, modified.m_elapsed);
}





void TCamComPlayerOpacity::Trigger() // FUNCTION: SHH 0x10d315e0 // FUNCTION: SHH360 0x82a7e680
{
}

void TCamComPlayerOpacity::UnTrigger() // FUNCTION: SHH 0x10d315f0 // FUNCTION: SHH360 0x82a7e688
{
}





void TCamComPlayerOpacity::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d31600 // FUNCTION: SHH360 0x82a7e828
{

	dStrings.Add(TColorString(g_colorCyan, "    << PLAYER OPACITY >>"));

}



// FUNCTION: SHH 0x10d319d0 ??_GTCamComPlayerOpacity@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a7e7c8

// FUNCTION: SHH 0x10d316b0 static ValidateName // FUNCTION: SHH360 0x82a7e4d0 static ValidateName

// FUNCTION: SHH360 0x82a7e5e8 ?GetRTTIName@TCamComPlayerOpacity@@SAPBDXZ
// FUNCTION: SHH360 0x82a7e690 ?GetRTTI@TCamComPlayerOpacity@@SA?AUTTypeInfoPrim@@XZ
