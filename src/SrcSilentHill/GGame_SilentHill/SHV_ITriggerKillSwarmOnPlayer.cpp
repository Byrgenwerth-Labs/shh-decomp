#include "SHV_ITriggerKillSwarmOnPlayer.h"
#include "InstanceManager.h"
#include "SHV_IAlex.h"
#include "SHV_Swarm.h"
#include "GO.h"
#include "StdRTTI.h"





INSTANCE_IMPLEMENT(ITriggerKillSwarmOnPlayer, IEntity) // FUNCTION: SHH 0x10e38e20 // FUNCTION: SHH 0x10e38e30 // FUNCTION: SHH 0x10e38e40 // FUNCTION: SHH 0x10e38e50 // FUNCTION: SHH 0x10e38e60 // FUNCTION: SHH360 0x82b339e8 // FUNCTION: SHH360 0x82b339f8 // FUNCTION: SHH360 0x82b33a08 // FUNCTION: SHH360 0x82b33a10 // FUNCTION: SHH360 0x82b33a20

void ITriggerKillSwarmOnPlayer::Trigger() // FUNCTION: SHH 0x10e38ea0 // FUNCTION: SHH360 0x82b33d08
{
	Parent::Trigger();

	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());

	if (pAlex)
	{
		for (int i = 0; i < pAlex->GetSwarmAttachmentManager()->GetNumAttachmentPoints(); i++)
		{
			ICharacterSilentHill* pBug = rtti_cast<ICharacterSilentHill>(TGO::GetObject(pAlex->GetSwarmAttachmentManager()->GetBugOnClaimedAttachment(i), false));

			if (pBug)
			{
				pBug->ExecuteScript(TIDStringLiteral("ExplodeBug"), i * (TGO::Rand(0.1f) + 0.1f), 0);
			}
		}
	}
}

const char* ITriggerKillSwarmOnPlayer::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e38fc0
{
	return "TriggerBound";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e394c0 ??_EITriggerKillSwarmOnPlayer@@UAEPAXI@Z
// FUNCTION: SHH 0x10e39500 ??_E?$TScriptDefTemplate@UITriggerKillSwarmOnPlayer@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b33c80
// FUNCTION: SHH 0x10e39040 ?CreateInstance@?$TScriptDefTemplate@UITriggerKillSwarmOnPlayer@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b33aa8
// FUNCTION: SHH 0x10e391c0 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerKillSwarmOnPlayer@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b33cd0
// FUNCTION: SHH 0x10e391f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerKillSwarmOnPlayer@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b33b80

// FUNCTION: SHH360 0x82b339e0 ??1?$TScriptDefTemplate@UITriggerKillSwarmOnPlayer@@@@UAA@XZ
// FUNCTION: SHH360 0x82b33a60 ??0?$TScriptDefTemplate@UITriggerKillSwarmOnPlayer@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b33a50 ?SlayEd_QueryDrawSpriteID@ITriggerKillSwarmOnPlayer@@QAAPBDXZ

// FUNCTION: SHH360 0x83197c08 static ??__E__s_ITriggerKillSwarmOnPlayerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e08f8 static ??__F__s_ITriggerKillSwarmOnPlayerScriptDef@@YAXXZ
