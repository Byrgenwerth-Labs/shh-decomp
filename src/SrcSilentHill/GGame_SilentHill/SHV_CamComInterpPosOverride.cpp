#include "SHV_CamComInterpPosOverride.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"

#include <limits.h>
#include "GO.h"
#include "ICameraControl.h"









TCamComInterpPosOverride::TCamComInterpPosOverride() // FUNCTION: SHH 0x10d28e20 // FUNCTION: SHH360 0x82a79868
{
	m_startPos = m_startFoc = TVector(0.0f, 0.0f, 0.0f);
}





TCamComInterpPosOverride::~TCamComInterpPosOverride() // FUNCTION: SHH 0x10d28ec0 // FUNCTION: SHH360 0x82a795f0
{
}






void TCamComInterpPosOverride::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d28ee0 // FUNCTION: SHH360 0x82a79628
{
	TCameraControlComponentBase::Prop_Serialize(pScriptDef);
}




void TCamComInterpPosOverride::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d28f00 // FUNCTION: SHH360 0x82a79630
{
}







void TCamComInterpPosOverride::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10d28f10 // FUNCTION: SHH360 0x82a79638
{
	if (TGO::GetCameraManager()->m_blender.IsActive() && m_pOwner == TGO::GetCameraManager()->m_blender.m_to)
	{
		if (m_startPos.Length() != 0.0)
			modified.m_pos = m_startPos;

		if (m_startFoc.Length() != 0.0)
			modified.m_foc = m_startFoc;
	}
}


void TCamComInterpPosOverride::SetStartPosAndFoc(const TVector& startPos, const TVector& startFoc) // FUNCTION: SHH 0x10d28fd0 // FUNCTION: SHH360 0x82a79708
{
	m_startPos = startPos;
	m_startFoc = startFoc;
}



void TCamComInterpPosOverride::Trigger() // FUNCTION: SHH 0x10d29020 // FUNCTION: SHH360 0x82a79738
{
}

void TCamComInterpPosOverride::UnTrigger() // FUNCTION: SHH 0x10d29030 // FUNCTION: SHH360 0x82a79740
{
	m_startPos.Set(0.0f, 0.0f, 0.0f);
	m_startFoc.Set(0.0f, 0.0f, 0.0f);
}





void TCamComInterpPosOverride::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d290b0 // FUNCTION: SHH360 0x82a79948
{
	dStrings.Add(TColorString(g_colorCyan, "    << INTERP POS OVERRIDE >>"));
	dStrings.Add(TColorString(g_colorWhite, TString("      pos: <%.3f %.3f %.3f> foc: <%.3f %.3f %.3f>",
		m_startPos.x, m_startPos.y, m_startPos.z, m_startFoc.x, m_startFoc.y, m_startFoc.z)));
}




// FUNCTION: SHH 0x10d294c0 ??_ETCamComInterpPosOverride@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a798e8
