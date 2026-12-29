#include "SHV_AISilentHill.h"
#include "SHV_AIEnumValues.h"
#include "InstanceManager.h"
#include "SHV_IAlex.h"
#include "GO.h"
#include "../../SrcCore/GCore/GObjects/ICharacter.h"

































TAISilentHill::TAISilentHill() // FUNCTION: SHH 0x10e067a0 // FUNCTION: SHH360 0x82b13508
{
	m_pBrain = &m_AIBrain;
	m_pAttributes = &m_AIAttributes;
	m_pEvents = &m_AIEvents;

	m_AIBrain.Initialize(this);
	m_AIEvents.Initialize(this);

}

bool TAISilentHill::Initialize(ICharacter* pCharacter) // FUNCTION: SHH 0x10e06890 // FUNCTION: SHH360 0x82b12f10
{
	if (!TAI::Initialize(pCharacter))

		return false;


	m_pWorldState->SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_BreakableDestroyed), GetHOBJECT(), WST_HObject, 0);
	m_pWorldState->SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_AtRetreatPosition), GetHOBJECT(), WST_Bool, 0);

	return true;
}

void TAISilentHill::NotifyScript_NoiseHeard(const TVector& pos, int severity, float fVolume) // FUNCTION: SHH 0x10e06900 // FUNCTION: SHH360 0x82b12fa8
{

	Log(TString("Noise: (%2.f,%2.f,%2.f), s=%d, v=%2.f", pos.x, pos.y, pos.z, severity, fVolume));

	m_pCharacter->ExecuteScript(TIDStringLiteral("Notify_NearbyNoise"), 0.0f, 0);
}




void TAISilentHill::NotifyScript_NearMiss(const TVector& pos) // FUNCTION: SHH 0x10e06a40 // FUNCTION: SHH360 0x82b130c8
{
	m_pCharacter->ExecuteScript(TIDStringLiteral("Notify_NearbyBulletHit"), 0.0f, 0);
}




void TAISilentHill::NotifyScript_FirstEnemySighted() // FUNCTION: SHH 0x10e06ac0 // FUNCTION: SHH360 0x82b13130
{
	m_pCharacter->ExecuteScript(TIDStringLiteral("Notify_FirstEnemySighted"), 0.0f, 0);
}

void TAISilentHill::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e06b40 // FUNCTION: SHH360 0x82b13330
{
	pScriptDef->Prop_AddGrp_("AI Attributes", m_AIAttributes, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddGrp_("AI Events", m_AIEvents, 0, __FILE__, __LINE__);
}


float TAISilentHill::GetSightRange() const // FUNCTION: SHH 0x10e06b90 // FUNCTION: SHH360 0x82b13398
{
	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());
	bool flashlightOff = pAlex && !pAlex->m_LightFlashlight.m_bOn;
	float range = (GetBrain()->Get_Awareness() < AWARE_Alert && flashlightOff) ? m_AIAttributes.Get_UnawareSightRadius() : TAI::GetSightRange();

	return range;
}


float TAISilentHill::GetHearingRange() const // FUNCTION: SHH 0x10e06c30 // FUNCTION: SHH360 0x82b13450
{
	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());
	bool flashlightOff = pAlex && !pAlex->m_LightFlashlight.m_bOn;
	float range = (GetBrain()->Get_Awareness() < AWARE_Alert && flashlightOff) ? m_AIAttributes.Get_UnawareHearingRadius() : TAI::GetHearingRange();

	return range;
}






void TAISilentHill::Script_Setup() // FUNCTION: SHH 0x10e06cd0 // FUNCTION: SHH360 0x82b13198
{






























}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e06e30 ??_ETAIBrainSHV@@UAEPAXI@Z // FUNCTION: SHH360 0x82b132d0
// FUNCTION: SHH 0x10e06e70 // FUNCTION: SHH360 0x82b131a0
// FUNCTION: SHH 0x10e06f10 // FUNCTION: SHH360 0x82b13238

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x82b12eb8 ??0TAIBrainSHV@@QAA@XZ
// FUNCTION: SHH360 0x82b12ef8 ?Get_UnawareSightRadius@TAIAttributesSHV@@QBAMXZ
// FUNCTION: SHH360 0x82b12f00 ?Get_UnawareHearingRadius@TAIAttributesSHV@@QBAMXZ
// FUNCTION: SHH360 0x82b12f08 ?GetBrain@TAISilentHill@@QBAPAUTAIBrainSHV@@XZ
// FUNCTION: SHH360 0x82b13320 ??$Prop_AddGrp_@UTAIAttributesSHV@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTAIAttributesSHV@@G0H@Z
// FUNCTION: SHH360 0x82b13328 ??$Prop_AddGrp_@UTAIEvents@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTAIEvents@@G0H@Z
