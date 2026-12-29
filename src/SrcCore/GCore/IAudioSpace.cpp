#include "IAudioSpace.h"
#include "GObjects/InstanceManager.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "StdDynArray.hpp"
#include "GObjects/TInstRenderData.h"










INSTANCE_IMPLEMENT(IAudioSpace, IEntity) // FUNCTION: SHH 0x104b9730 // FUNCTION: SHH 0x104b9740 // FUNCTION: SHH 0x104b9750 // FUNCTION: SHH 0x104b9760 // FUNCTION: SHH 0x104b9770 // FUNCTION: SHH360 0x824f40f0 // FUNCTION: SHH360 0x824f4100 // FUNCTION: SHH360 0x824f4110 // FUNCTION: SHH360 0x824f4118 // FUNCTION: SHH360 0x824f4128



IAudioSpace::IAudioSpace() // FUNCTION: SHH 0x104b97b0 // FUNCTION: SHH360 0x824f4158
	: m_ReverbPreset("")
{
#ifndef _XBOX
	unk24C = false;
	m_dReverbPresets.Clear();
	m_dReverbPresets.Add(TIDString());
#endif
}

void IAudioSpace::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104b9880 // FUNCTION: SHH360 0x824f41d0
{
#ifndef _XBOX
	dList.Add(new TInstRenderDataSprite("reverbsource", 32.0f));
	IEntity::SlayEd_QueryDrawInfo(dList);
	if (!unk24C)
	{
		m_dReverbPresets.Clear();
		for (int i = 0, len = TSoundAPI::GetSingleton()->GetReverbPresetNameStringIds().Length(); i < len; ++i)
		{
			m_dReverbPresets.Add(TSoundAPI::GetSingleton()->GetReverbPresetNameStringIds()[i]);
		}
		if (m_dReverbPresets.Length() > 0)
			unk24C = true;
		else
			m_dReverbPresets.Add(TIDString());
	}
#endif
}

void IAudioSpace::Prop_Serialize() // FUNCTION: SHH 0x104b9a70 // FUNCTION: SHH360 0x824f41d8
{
	IObject::Prop_Serialize();
#ifdef _XBOX
	GetClassScriptDef()->Prop_AddIDStr("Reverb Preset Name", m_ReverbPreset, 0);
#else
	GetClassScriptDef()->Prop_AddDataDrpIDStr("Reverb Preset Name", m_ReverbPreset, 0, m_dReverbPresets)->SetHelpText("Reverb Preset")->nSlayEdPropType = 2;
#endif


}

void IAudioSpace::Trigger() // FUNCTION: SHH 0x104b9ad0 // FUNCTION: SHH360 0x824f4230
{
	IEntity::Trigger();
	TSoundAPI::GetSingleton()->SetReverbPreset(m_ReverbPreset);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x104b9d10 ??_EIAudioSpace@@UAEPAXI@Z // FUNCTION: SHH360 0x824f4628
// FUNCTION: SHH 0x104ba100 ??_E?$TScriptDefTemplate@UIAudioSpace@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824f44a0
// FUNCTION: SHH 0x104b9bf0 ?GetTypeInfo@IAudioSpace@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller. // FUNCTION: SHH360 0x824f4528
// FUNCTION: SHH 0x104b9c20 ?IsTypeOf@IAudioSpace@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller. // FUNCTION: SHH360 0x824f4560
// FUNCTION: SHH 0x104b9cb0 ?GetParentTypeInfo@IAudioSpace@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller. // FUNCTION: SHH360 0x824f45f0
// FUNCTION: SHH 0x104b9ce0 ?GetTypeName@IAudioSpace@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller. // FUNCTION: SHH360 0x824f41b8
// FUNCTION: SHH 0x104b9d00 ?IsEditorType@IAudioSpace@@UBE_NXZ // Needs the corresponding declaration, inline body or caller. // FUNCTION: SHH360 0x824f41c8
// FUNCTION: SHH 0x104b9db0 ?CreateInstance@?$TScriptDefTemplate@UIAudioSpace@@@@UAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller. // FUNCTION: SHH360 0x824f42b8
// FUNCTION: SHH 0x104b9f30 ?GetTypeInfo@?$TScriptDefTemplate@UIAudioSpace@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller. // FUNCTION: SHH360 0x824f4688
// FUNCTION: SHH 0x104b9f60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAudioSpace@@@@MAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller. // FUNCTION: SHH360 0x824f4390

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x824f40e8 ??1?$TScriptDefTemplate@UIAudioSpace@@@@UAA@XZ
// FUNCTION: SHH360 0x824f41a8 ?GetRTTIName@IAudioSpace@@SAPBDXZ
// FUNCTION: SHH360 0x824f4270 ??0?$TScriptDefTemplate@UIAudioSpace@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x824f44f0 ?GetRTTI@IAudioSpace@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x83190648 static ??__E__s_IAudioSpaceScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832dea40 static ??__F__s_IAudioSpaceScriptDef@@YAXXZ
