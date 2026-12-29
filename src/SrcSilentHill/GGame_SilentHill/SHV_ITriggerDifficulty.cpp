#include "SHV_ITriggerDifficulty.h"
#include "InstanceManager.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"




INSTANCE_IMPLEMENT(ITriggerDifficulty, ITrigger) // FUNCTION: SHH 0x10e38780 // FUNCTION: SHH 0x10e38790 // FUNCTION: SHH 0x10e387a0 // FUNCTION: SHH 0x10e387b0 // FUNCTION: SHH 0x10e387c0 // FUNCTION: SHH360 0x82b33608 // FUNCTION: SHH360 0x82b33618 // FUNCTION: SHH360 0x82b33628 // FUNCTION: SHH360 0x82b33630 // FUNCTION: SHH360 0x82b33640

void ITriggerDifficulty::Prop_Serialize() // FUNCTION: SHH 0x10e38800 // FUNCTION: SHH360 0x82b33670
{
	Parent::Prop_Serialize();
	const char* difficultyNames[] = { "Normal", "Hard" };
	GetClassScriptDef()->Prop_AddDrp("Trigger on Difficulty", m_difficulty, 0, difficultyNames,
		sizeof(difficultyNames) / sizeof(difficultyNames[0]))
		->SetHelpText("Triggers are only sent if the difficulty is equal to this level.\n");
}

bool ITriggerDifficulty::ShouldObjectRespondToTrigger() // FUNCTION: SHH 0x10e38860 // FUNCTION: SHH360 0x82b336f0
{
#ifdef _XBOX
	if (static_cast<int>(m_difficulty) != IStandard->base.pIF->pDynamicParams->nDifficultyLevel)
#else
	if (m_difficulty != static_cast<unsigned int>(IStandard->base.pIF->pDynamicParams->nDifficultyLevel))
#endif
		return false;

	return Parent::ShouldObjectRespondToTrigger();

}


const char* ITriggerDifficulty::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e38890
{
	return "TriggerBound";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e38d90 ??_GITriggerDifficulty@@UAEPAXI@Z
// FUNCTION: SHH 0x10e38dd0 ??_G?$TScriptDefTemplate@UITriggerDifficulty@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b33958
// FUNCTION: SHH 0x10e388f0 ?CreateInstance@?$TScriptDefTemplate@UITriggerDifficulty@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b33778
// FUNCTION: SHH 0x10e38a70 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerDifficulty@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b339a8
// FUNCTION: SHH 0x10e38aa0 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerDifficulty@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b33850

// FUNCTION: SHH360 0x82b33600 ??1?$TScriptDefTemplate@UITriggerDifficulty@@@@UAA@XZ
// FUNCTION: SHH360 0x82b33730 ??0?$TScriptDefTemplate@UITriggerDifficulty@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b33720 ?SlayEd_QueryDrawSpriteID@ITriggerDifficulty@@QAAPBDXZ

// FUNCTION: SHH360 0x83197b98 static ??__E__s_ITriggerDifficultyScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e08e8 static ??__F__s_ITriggerDifficultyScriptDef@@YAXXZ
