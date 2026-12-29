// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
#include <TXMLPropertyFormatter.h>
#include "SHV_CamComAnchor.h"
#include "StdDynArray.hpp"
#include "InstanceManager.h"
#ifdef _XBOX
#include "PC/StdMathMatrix_pc.hpp"
#endif
// include: c:\slayer\PC\Slayer\standard
#include <limits.h>
#include "GO.h"
#include "IObject.h"
#include "StdColor.h"
TCamComAnchor::TCamComAnchor() : m_Offset(0.0f, 0.0f, 0.0f), m_bRotateWithCharacter(true) // FUNCTION: SHH 0x10cfb180 // FUNCTION: SHH360 0x82a58c70
{
}
TCamComAnchor::~TCamComAnchor() // FUNCTION: SHH 0x10cfb1e0 // FUNCTION: SHH360 0x82a58af0
{
}
void TCamComAnchor::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cfb200 // FUNCTION: SHH360 0x82a59060
{
	f.XML_Element("Offset", m_Offset, 0, "id");
	f.XML_Attr("RotateWithCharacter", m_bRotateWithCharacter);
	TCameraControlComponentBase::XML_Serialize(f);
}
void TCamComAnchor::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10cfb240 // FUNCTION: SHH360 0x82a58d28
{
	IObject* pPlayer = TGO::GetPlayer(); // Local name reconstructed from its use.
	TMatrix4 world = pPlayer->Mtx_GetWorld();
	if (m_bRotateWithCharacter)
	{
		TVector offsetTransformed;
		Matrix4Transform(&offsetTransformed, &world, &m_Offset);
		modified.m_pos = offsetTransformed;
	}
	else
	{
		world.rl += m_Offset;
		modified.m_pos = world.rl;
	}
}
void TCamComAnchor::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10cfb2f0 // FUNCTION: SHH360 0x82a58e58
{
	dStrings.Add(TColorString(g_colorCyan, "    << ANCHOR >>"));
	TString tStr("      Rotate with character: %s", m_bRotateWithCharacter ? "TRUE" : "FALSE");
	dStrings.Add(TColorString(tStr));

	{
		IObject* player = TGO::GetPlayer();
		TMatrix4 world = player->Mtx_GetWorld();
		TString TempString("      Player = <%.3f, %.3f, %.3f>", world.rl.x, world.rl.y, world.rl.z);
		dStrings.Add(TColorString(TempString));
	}

	{
		TString TempString("      Offset = <%.3f, %.3f, %.3f>", m_Offset.x, m_Offset.y, m_Offset.z);
		dStrings.Add(TColorString(TempString));
	}

	{
		TMatrix4 mat = TGO::GetCamera()->Mtx_GetWorld();
		TString TempString("      World RL = <%.3f, %.3f, %.3f>", mat.rl.x, mat.rl.y, mat.rl.z);
		dStrings.Add(TColorString(TempString));
	}
}

#include <TXMLPropertyFormatter.hpp>
































// FUNCTION: SHH 0x10cfbaf0 ??_ETCamComAnchor@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a58cc8

// FUNCTION: SHH 0x10cfb6e0 static ValidateName // FUNCTION: SHH360 0x82a58a20 static ValidateName

// FUNCTION: SHH360 0x82a58b00 ?GetRTTIName@TCamComAnchor@@SAPBDXZ
// FUNCTION: SHH360 0x82a58b38 ?GetRTTI@TCamComAnchor@@SA?AUTTypeInfoPrim@@XZ
