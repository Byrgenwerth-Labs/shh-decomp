// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
#include <TXMLPropertyFormatter.h>
// include: c:\slayer\PC\Slayer\standard
#include "SHV_CamComUnroller.h"
#include "StdDynArray.hpp"
#include <TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
#include <limits.h>
#include "StdMathTrig.h"
TCamComUnroller::TCamComUnroller() : m_divisor(1.01f), m_curRoll(0.0f) // FUNCTION: SHH 0x10d32550 // FUNCTION: SHH360 0x82a7f030
{
}
TCamComUnroller::~TCamComUnroller() // FUNCTION: SHH 0x10d32590 // FUNCTION: SHH360 0x82a7f0c0
{
}
void TCamComUnroller::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d325b0 // FUNCTION: SHH360 0x82a7f3f8
{
	f.XML_Attr("Divisor", m_divisor);
	TCameraControlComponentBase::XML_Serialize(f);
}

void TCamComUnroller::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10d325e0 // FUNCTION: SHH360 0x82a7f0d0
{
	if (modified.m_roll != 0.0f)
	{
		modified.m_roll /= m_divisor;
		if (MAbs(modified.m_roll) < 0.01f)
			modified.m_roll = 0.0f;
	}
	m_curRoll = modified.m_roll;
}
void TCamComUnroller::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d326a0 // FUNCTION: SHH360 0x82a7f2b0
{
	dStrings.Add(TColorString(g_colorCyan, "    << UNROLLER >>"));
	{
		TString tStr("      Divisor: %.3f", m_divisor);
		dStrings.Add(TColorString(g_colorWhite, tStr));
	}
	{
		TString tStr("      Current roll: %.3f", m_curRoll);
		dStrings.Add(TColorString(g_colorWhite, tStr));
	}
}












// FUNCTION: SHH 0x10d32c50 ??_GTCamComUnroller@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a7f250

// FUNCTION: SHH 0x10d328c0 static ValidateName // FUNCTION: SHH360 0x82a7ef60 static ValidateName

// FUNCTION: SHH360 0x82a7f088 ?GetRTTIName@TCamComUnroller@@SAPBDXZ
// FUNCTION: SHH360 0x82a7f118 ?GetRTTI@TCamComUnroller@@SA?AUTTypeInfoPrim@@XZ
