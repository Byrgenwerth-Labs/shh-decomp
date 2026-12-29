#include "SHV_IToggleAIEnabled.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "ICharacter.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIMgr.h"
INSTANCE_IMPLEMENT(IToggleAIEnabled, IEntity) // FUNCTION: SHH 0x10e34920 // FUNCTION: SHH 0x10e34930 // FUNCTION: SHH 0x10e34940 // FUNCTION: SHH 0x10e34950 // FUNCTION: SHH 0x10e34960 // FUNCTION: SHH360 0x82b304b0 // FUNCTION: SHH360 0x82b304c0 // FUNCTION: SHH360 0x82b304d0 // FUNCTION: SHH360 0x82b304d8 // FUNCTION: SHH360 0x82b304e8
#include "TInstRenderData.h"
#include "StdMem_Helper.h"






IToggleAIEnabled::IToggleAIEnabled() : m_bAllCharacters(false), m_bAllCharactersLastValue(true), m_bToggled(false) // FUNCTION: SHH 0x10e349a0 // FUNCTION: SHH360 0x82b309a0
{

}

void IToggleAIEnabled::Prop_Serialize() // FUNCTION: SHH 0x10e34a20 // FUNCTION: SHH360 0x82b30c98
{
	Parent::Prop_Serialize();


	GetClassScriptDef()->Prop_AddBool("Toggle All Characters", m_bAllCharacters, 0)->SetHelpText("If true, all characters will be affected by the trigger.");

	TArray<TTypeInfoPrim> dTypes;
	dTypes.Add(ICharacter::GetRTTI());

	GetClassScriptDef()->Prop_AddInstPtrList("Characters to Toggle", m_dCharacters, 0x100, 0, dTypes)->SetHelpText("A list of characters to toggle.");
}

void IToggleAIEnabled::Trigger() // FUNCTION: SHH 0x10e34b10 // FUNCTION: SHH360 0x82b308f0
{
	Parent::Trigger();
	Toggle();
}

void IToggleAIEnabled::UnTrigger() // FUNCTION: SHH 0x10e34b30 // FUNCTION: SHH360 0x82b30928
{
	Parent::UnTrigger();
	Toggle();
}

void IToggleAIEnabled::InitInLevel() // FUNCTION: SHH 0x10e34b50 // FUNCTION: SHH360 0x82b30960
{
	Parent::InitInLevel();
	if (m_bToggled)
		Toggle();

}

void IToggleAIEnabled::Toggle() // FUNCTION: SHH 0x10e34b80 // FUNCTION: SHH360 0x82b30798
{
	m_bToggled = !m_bToggled;



	if (m_bAllCharacters)
	{
		const TArray<TAI*>* pdAIs = TAIMgr::GetRegisteredAIList();
		if (pdAIs)
		{
			for (unsigned int i = 0; i < pdAIs->Length(); i++)
			{
				(*pdAIs)[i]->Enable(!m_bAllCharactersLastValue);
			}
		}
		m_bAllCharactersLastValue = !m_bAllCharactersLastValue;
	}
	else
	{



		for (unsigned int i = 0; i < m_dCharacters.Length(); i++)
		{
			ICharacter* pCharacter = m_dCharacters.At(i);
			if (pCharacter)
			{
				pCharacter->GetAI()->Enable(!pCharacter->GetAI()->Enabled());
			}
		}
	}
}

bool IToggleAIEnabled::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e34cd0 // FUNCTION: SHH360 0x82b30518
{
	if (!Parent::SerializePersistentData(aArchive))
		return false;
	aArchive << m_bToggled;
	return !aArchive.errorMessage;




}

void IToggleAIEnabled::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e34d20
{
	Parent::SlayEd_QueryDrawInfo(dList);
	for (unsigned int i = 0; i < m_dCharacters.Length(); i++)
	{
		ICharacter* pCharacter = m_dCharacters.At(i);
		if (pCharacter)
			dList.Add(new TInstRenderDataLink(this, pCharacter, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}
}

const char* IToggleAIEnabled::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e34f00
{
	
return "toggleai";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e351b0 ??_EIToggleAIEnabled@@UAEPAXI@Z // FUNCTION: SHH360 0x82b30c38
// FUNCTION: SHH 0x10e35590 ??_E?$TScriptDefTemplate@UIToggleAIEnabled@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b306b8
// FUNCTION: SHH 0x10e35240 ?CreateInstance@?$TScriptDefTemplate@UIToggleAIEnabled@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b305e0
// FUNCTION: SHH 0x10e353c0 ?GetTypeInfo@?$TScriptDefTemplate@UIToggleAIEnabled@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b30760
// FUNCTION: SHH 0x10e353f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIToggleAIEnabled@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b30b40

// FUNCTION: SHH360 0x82b304a8 ??1?$TScriptDefTemplate@UIToggleAIEnabled@@@@UAA@XZ
// FUNCTION: SHH360 0x82b30588 ??0?$TScriptDefTemplate@UIToggleAIEnabled@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b305d0 ?GetRTTIName@IToggleAIEnabled@@SAPBDXZ
// FUNCTION: SHH360 0x82b30708 ??$Prop_AddInstPtrList@UICharacter@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UICharacter@@@@@@FGABU?$TArray@UTTypeInfoPrim@@@@@Z
// FUNCTION: SHH360 0x82b30728 ?GetRTTI@IToggleAIEnabled@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x83197968 static ??__E__s_IToggleAIEnabledScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0898 static ??__F__s_IToggleAIEnabledScriptDef@@YAXXZ
