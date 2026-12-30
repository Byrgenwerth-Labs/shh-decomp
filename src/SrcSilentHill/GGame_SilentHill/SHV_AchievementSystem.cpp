#include "SHV_AchievementSystem.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "../../SrcCore/GCore/TGCoreInterface.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "../../Slayer/StdGlobal/StdGlobalLocalizedText.h"
#include "SHV_TSilentHillLoadSaveInterface.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "XMLDataLoader.hpp"
#include "StdAssert.h"
// include: c:\slayer\PC\Slayer\StdOs
// GLOBAL: SHH 0x11dec370
TSilentHillAchievementsDatabase* ISilentHillAchievement::m_pDatabase = 0;
// GLOBAL: SHH 0x11dec754
TArray<const char*> dDescAchievements;
INSTANCE_IMPLEMENT(ISilentHillAchievement, IEntity) // FUNCTION: SHH 0x10e181b0 // FUNCTION: SHH 0x10e181c0 // FUNCTION: SHH 0x10e181d0 // FUNCTION: SHH 0x10e181e0 // FUNCTION: SHH 0x10e181f0 // FUNCTION: SHH360 0x82b1a960 // FUNCTION: SHH360 0x82b1a970 // FUNCTION: SHH360 0x82b1a980 // FUNCTION: SHH360 0x82b1a988 // FUNCTION: SHH360 0x82b1a998
INSTANCE_IMPLEMENT(ISilentHillCostumeUnlockTrigger, IEntity) // FUNCTION: SHH 0x10e18230 // FUNCTION: SHH 0x10e18240 // FUNCTION: SHH 0x10e18250 // FUNCTION: SHH 0x10e18260 // FUNCTION: SHH 0x10e18270 // FUNCTION: SHH360 0x82b1a9d0 // FUNCTION: SHH360 0x82b1a9e0 // FUNCTION: SHH360 0x82b1a9f0 // FUNCTION: SHH360 0x82b1a9f8 // FUNCTION: SHH360 0x82b1aa08
INSTANCE_IMPLEMENT(ISilentHillCreditsTrigger, IEntity) // FUNCTION: SHH 0x10e182b0 // FUNCTION: SHH 0x10e182c0 // FUNCTION: SHH 0x10e182d0 // FUNCTION: SHH 0x10e182e0 // FUNCTION: SHH 0x10e182f0 // FUNCTION: SHH360 0x82b1aa40 // FUNCTION: SHH360 0x82b1aa50 // FUNCTION: SHH360 0x82b1aa60 // FUNCTION: SHH360 0x82b1aa68 // FUNCTION: SHH360 0x82b1aa78
INSTANCE_IMPLEMENT(ISilentHillTriggerSavePrompt, IEntity) // FUNCTION: SHH 0x10e18330 // FUNCTION: SHH 0x10e18340 // FUNCTION: SHH 0x10e18350 // FUNCTION: SHH 0x10e18360 // FUNCTION: SHH 0x10e18370 // FUNCTION: SHH360 0x82b1aab0 // FUNCTION: SHH360 0x82b1aac0 // FUNCTION: SHH360 0x82b1aad0 // FUNCTION: SHH360 0x82b1aad8 // FUNCTION: SHH360 0x82b1aae8
INSTANCE_IMPLEMENT(ISilentHillSubtitleTrigger, IEntity) // FUNCTION: SHH 0x10e183b0 // FUNCTION: SHH 0x10e183c0 // FUNCTION: SHH 0x10e183d0 // FUNCTION: SHH 0x10e183e0 // FUNCTION: SHH 0x10e183f0 // FUNCTION: SHH360 0x82b1ab20 // FUNCTION: SHH360 0x82b1ab30 // FUNCTION: SHH360 0x82b1ab40 // FUNCTION: SHH360 0x82b1ab48 // FUNCTION: SHH360 0x82b1ab58

// GLOBAL: SHH 0x11dec374
ISilentHillCreditsTrigger* ISilentHillCreditsTrigger::m_sCurrentCreditsTrigger = 0;
// GLOBAL: SHH 0x11dec378
ISilentHillTriggerSavePrompt* ISilentHillTriggerSavePrompt::m_sCurrentTriggerSavePrompt = 0;







ISilentHillAchievement::ISilentHillAchievement() // FUNCTION: SHH 0x10e18430 // FUNCTION: SHH360 0x82b1ab88
{
	m_achievementId = 0;
	m_achievementIdxHack = 0;
}

ISilentHillAchievement::~ISilentHillAchievement() // FUNCTION: SHH 0x10e18470 // FUNCTION: SHH360 0x82b1e200
{
	delete m_pDatabase;
	m_pDatabase = 0;
}





void ISilentHillAchievement::PreCache() // FUNCTION: SHH 0x10e18510 // FUNCTION: SHH360 0x82b1abf8
{


	TFileName achievementXMLFile("Achievements.xml");

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(achievementXMLFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(achievementXMLFile, RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(achievementXMLFile, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(achievementXMLFile, RESOURCETYPE_XML, 0);
	}
}




bool ISilentHillAchievement::Init() // FUNCTION: SHH 0x10e185f0 // FUNCTION: SHH360 0x82b20288
{
	if (!IEntity::Init())
		return false;

	LoadIfNeeded();
	return true;
}





void ISilentHillAchievement::Prop_Serialize() // FUNCTION: SHH 0x10e18620 // FUNCTION: SHH360 0x82b1d990
{
	IObject::Prop_Serialize();

	dDescAchievements.Clear();
	dDescAchievements.Add("ACHIEVEMENT_ACHV_ANGELAS_CHOICE");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_FORGIVENESS");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_COMPASSION");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_MERCY");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_LOCK_N_LOAD");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_SCIENCE_FICTION");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_RISING_TENSION");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_SIGHTSEEING");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_JOSHS_GALLERY");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_ALCHEMILLAS_FINEST");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_EDDIES_LEGACY");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_LURK_NO_MORE");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_TO_THE_POINT");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_SPLIT_PERSONALITY");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_SHADES_OF_JAMES");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_CLEAR_THE_AIR");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_CREEPER_REAPER");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_HEAD_ABOVE_WATER");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_OUT_OF_ORDER");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_CATCH_YOUR_BREATH");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_BLOOD_DONOR");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_SIX_FEET_UNDER");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_KAUFMANNS_HANDIWORK");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_HEALTH_JUNKIE");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_IN_WATER");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_SMILE");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_INTENSIVE_CARE");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_JUDGEMENT");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_NO_DOGS_ALLOWED");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_OLD_GODS");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_ABOUT_THOSE_DRINKS");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_NURSERY_RHYMES");

	if (TGO::RunningEditor())
	{






		TScriptDef* pDef = GetClassScriptDef();

		TProperty* pProp = pDef->Prop_AddDrp("Achievement", m_achievementId, 0x44, dDescAchievements);
		pProp->nSlayEdPropType |= 2;

		pProp = pDef->Prop_AddInt("HackAchievementIdx", m_achievementIdxHack, 0x46, INT_MIN, INT_MAX);
	}
	else
	{



		TScriptDef* pDef = GetClassScriptDef();

		pDef->Prop_AddDrp("Achievement", m_achievementId, 0x44, dDescAchievements);

		pDef->Prop_AddInt("HackAchievementIdx", m_achievementIdxHack, 0x46, INT_MIN, INT_MAX);
	}
}

void ISilentHillAchievement::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10e189e0 // FUNCTION: SHH360 0x82b1acd0
{
	IObject::Serialize(aArchive);

	if (aArchive.version >= 0xb0034)
	{
		if (!aArchive.IsReading())
		{
			m_achievementIdxHack = m_achievementId;
		}
		aArchive << m_achievementId;
		aArchive << m_achievementIdxHack;
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Achievements for this level may not work correctly.  Please re-export this level."));
	}
}



void ISilentHillAchievement::LoadIfNeeded() // FUNCTION: SHH 0x10e18b10 // FUNCTION: SHH360 0x82b201d0
{
	if (!m_pDatabase)
		LoadXMLFile();
}




void ISilentHillAchievement::LoadXMLFile() // FUNCTION: SHH 0x10e18b30 // FUNCTION: SHH360 0x82b1ff28
{
	if (m_pDatabase)
	{
		delete m_pDatabase;
		m_pDatabase = 0;
	}

	m_pDatabase = new TSilentHillAchievementsDatabase();

	TFileName xmlFilename(TString("gameinfo\\%s", "Achievements.xml"));
	if (!TXMLDataLoader::XML_Deserialize("Achievements", *m_pDatabase, xmlFilename, true))
	{
		Warning(WARNING_Programming, TString("Achievements Database %s did not deserialize correctly", "Achievements.xml"));
		delete m_pDatabase;
	}
}




void ISilentHillAchievement::SlayEd_GetNameList(TArray<char const *>& dEntryNameList) // FUNCTION: SHH 0x10e18d80 // FUNCTION: SHH360 0x82b200b0
{
	if (!m_pDatabase)
		LoadXMLFile();

	if (m_pDatabase)
		m_pDatabase->SlayEd_GetNameList(dEntryNameList);
	else
	{
		dEntryNameList.Add("ERROR!");
		dEntryNameList.Add("You");
		dEntryNameList.Add("dont");
		dEntryNameList.Add("have");
		dEntryNameList.Add("the");
		dEntryNameList.Add("achievements");
		dEntryNameList.Add("XML");
		dEntryNameList.Add("file");
	}
}




void ISilentHillAchievement::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e18e50
{
	dList.Add(new TInstRenderDataSprite("InterestPoints", 32.0f));

	IEntity::SlayEd_QueryDrawInfo(dList);

	m_achievementIdxHack = m_achievementId;
}





void ISilentHillAchievement::Trigger() // FUNCTION: SHH 0x10e18f80 // FUNCTION: SHH360 0x82b1d220
{
	IObject::Trigger();
	if (m_pDatabase)
	{
		TSilentHillAchievementEntry* pEntry = m_pDatabase->GetEntry(m_achievementIdxHack);
		if (pEntry)
		{
			ASSERTMSG(pEntry->GetId()!=-1, TErrorString("Achievement ID   "));
			Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RegisterAchievement(pEntry->GetId());
		}
	}

}


bool ISilentHillAchievement::VerifyID(unsigned int Id) // FUNCTION: SHH 0x10e19090 // FUNCTION: SHH360 0x82b201e8
{
	LoadIfNeeded();

	if (m_pDatabase)
	{
		unsigned int index = 0;
		TSilentHillAchievementEntry* pEntry = m_pDatabase->GetEntry(index);
		while (pEntry)
		{
			if (pEntry->GetId() == Id)
				return true;

			++index;
			pEntry = m_pDatabase->GetEntry(index);
		}
	}
	return false;
}












TSilentHillAchievementEntry::TSilentHillAchievementEntry() // FUNCTION: SHH 0x10e19100 // FUNCTION: SHH360 0x82b1adf0
	: Name(""), Desc(""), Id(0), Value(0)
{
}



void TSilentHillAchievementEntry::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e19180 // XML attribute calls agree, but the compiler reserves four additional bytes of stack. // FUNCTION: SHH360 0x82b1e3d0
{
	f.XML_Attr("Name", Name);
	f.XML_Attr("Desc", Desc);
	f.XML_Attr("ID", Id);
	f.XML_Attr("Value", Value);
}







TSilentHillAchievementsDatabase::TSilentHillAchievementsDatabase() // FUNCTION: SHH 0x10e191e0 // FUNCTION: SHH360 0x82b1d6f0
{
}




void TSilentHillAchievementsDatabase::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e19210 // FUNCTION: SHH360 0x82b1eb90
{
	f.XML_ElementList("Entry", m_dEntries, INT_MAX);
}




void TSilentHillAchievementsDatabase::SlayEd_GetNameList(TArray<const char*>& dEntryNameList) // FUNCTION: SHH 0x10e19250 // FUNCTION: SHH360 0x82b1de60
{
	for (int i = 0; i < m_dEntries.Length(); ++i)
	{
		dEntryNameList.Add(m_dEntries[i].GetName());
	}
}




TSilentHillAchievementEntry* TSilentHillAchievementsDatabase::GetEntry(unsigned int index) // FUNCTION: SHH 0x10e192c0 // FUNCTION: SHH360 0x82b1cdb0
{
	if (index >= static_cast<unsigned int>(m_dEntries.Length()))
		return 0;

	return &m_dEntries.At(index);
}



TIDString GetCostumeUnlockMessageFromIndex(int index) // FUNCTION: SHH 0x10e19300 // FUNCTION: SHH360 0x82b1ae70
{
	switch (index)
	{
	case 0: return TIDStringLiteral("IDS_SHELL_COSTUME_YOUNG_ALEX_UNLOCK_MESSAGE");
	case 1: return TIDStringLiteral("IDS_SHELL_COSTUME_SHERIFF_UNLOCK_MESSAGE");
	case 2: return TIDStringLiteral("IDS_SHELL_COSTUME_TRUCKER_UNLOCK_MESSAGE");
	case 3: return TIDStringLiteral("IDS_SHELL_COSTUME_ORDERLY_UNLOCK_MESSAGE");
	case 4: return TIDStringLiteral("IDS_SHELL_COSTUME_ORDER_UNLOCK_MESSAGE");
	case 5: return TIDStringLiteral("IDS_SHELL_COSTUME_PYRAMID_UNLOCK_MESSAGE");
	}

	return TIDStringLiteral("");
}
#include "SHV_TSilentHillLoadSaveInterface.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "SHV_SHELL_GameScript.h"
ISilentHillCostumeUnlockTrigger::ISilentHillCostumeUnlockTrigger() // FUNCTION: SHH 0x10e19420 // FUNCTION: SHH360 0x82b1af30
{
	m_costumeIndexToUnlock = 0;
}



void ISilentHillCostumeUnlockTrigger::Trigger() // FUNCTION: SHH 0x10e19450 // FUNCTION: SHH360 0x82b1c318
{
	Sessions::TSilentHillLoadSaveInterface::Instance()->UnlockCostume(m_costumeIndexToUnlock);

	TPopupMessageData popupMessage;
	popupMessage.activeTime = -1.0f;
	popupMessage.textTag = GetCostumeUnlockMessageFromIndex(m_costumeIndexToUnlock);
	popupMessage.eType = PopupType_Confirmation;

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_Queue(popupMessage, false);
}



void ISilentHillCostumeUnlockTrigger::Prop_Serialize() // FUNCTION: SHH 0x10e19530 // FUNCTION: SHH360 0x82b1afa0
{
	IEntity::Prop_Serialize();

	GetClassScriptDef()->Prop_AddDrp("CostumeIndex", m_costumeIndexToUnlock, 0, UNLOCKABLE_COSTUMES, 6)->SetHelpText("The index of the costume to unlock.");
}






ISilentHillCreditsTrigger::ISilentHillCreditsTrigger() // FUNCTION: SHH 0x10e19580 // FUNCTION: SHH360 0x82b1c3e0
	: m_pTriggerWhenFinished(0)
{
}

void ISilentHillCreditsTrigger::Prop_Serialize() // FUNCTION: SHH 0x10e195c0 // FUNCTION: SHH360 0x82b1e258
{
	IEntity::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;
	pProperty = pDef->Prop_AddInstPtr("Trigger When Finished", m_pTriggerWhenFinished, 0);
	pProperty->nSlayEdPropType = 2; // SlayEd property type name is unknown.
	pProperty->SetHelpText("The object to trigger when the player leaves the save game menu.");
}




bool ISilentHillCreditsTrigger::Init() // FUNCTION: SHH 0x10e19620 // FUNCTION: SHH360 0x82b1b000
{
	if (!IEntity::Init()) return false;
	return true;
}



void ISilentHillCreditsTrigger::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e19640 // FUNCTION: SHH360 0x82b1b030
{
	IEntity::Tick(params);
}


void ISilentHillCreditsTrigger::Trigger() // FUNCTION: SHH 0x10e19660 // FUNCTION: SHH360 0x82b1b038
{
	m_sCurrentCreditsTrigger = this;

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetScreenList()->ChangeCurrentScreen(TIDStringLiteral("CreditsScreen"));
}

void ISilentHillCreditsTrigger::FinishCredits() // FUNCTION: SHH 0x10e19700 // FUNCTION: SHH360 0x82b1ce20
{
	m_sCurrentCreditsTrigger = 0;

	if (m_pTriggerWhenFinished.GetPtr())
		GlobalSendTrigger(m_pTriggerWhenFinished, false, 0, false, 0, false);
}







ISilentHillTriggerSavePrompt::ISilentHillTriggerSavePrompt() // FUNCTION: SHH 0x10e19750 // FUNCTION: SHH360 0x82b1c540
	: m_pTriggerWhenFinished(0)
{
}
void ISilentHillTriggerSavePrompt::Prop_Serialize() // FUNCTION: SHH 0x10e19790 // FUNCTION: SHH360 0x82b1e2a8
{
	IEntity::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;
	pProperty = pDef->Prop_AddInstPtr("Trigger When Finished", m_pTriggerWhenFinished, 0);
	pProperty->nSlayEdPropType = 2; // SlayEd property type name is unknown.
	pProperty->SetHelpText("The object to trigger when the player leaves the save game menu.");
}





void ISilentHillTriggerSavePrompt::Trigger() // FUNCTION: SHH 0x10e197f0 // FUNCTION: SHH360 0x82b1c6a0
{




	TGO::OverrideFreezeState(true, true, true, false);

	m_sCurrentTriggerSavePrompt = this;


	Sessions::TSilentHillLoadSaveInterface::Instance()->SetGameBeaten();


	TVariableDefinition variableDef;
	TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("Got_UFO"), variableDef);
	if (variableDef.m_bValue == true)
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->SetHaveSeenUFOEnding();
	}


	TPopupMessageData popupMessage;
	popupMessage.activeTime = -1.0f;
	popupMessage.textTag = TIDStringLiteral("IDS_SHELL_END_GAME_SAVE_PROMPT");
	popupMessage.eType = PopupType_Decision;
	popupMessage.eState = PopupState_Confirmed;
	popupMessage.triggerScriptOnConfirmed = TIDStringLiteral("SaveGameScript");
	popupMessage.triggerScriptOnDenied = TIDStringLiteral("SaveGameScript");
	popupMessage.triggerScriptMessageOnConfirmed = TIDStringLiteral("PlayerWantedToSave");
	popupMessage.triggerScriptMessageOnDenied = TIDStringLiteral("PlayerDidntWantToSave");

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_Queue(popupMessage, false);
}

void ISilentHillTriggerSavePrompt::FinishSavePrompt() // FUNCTION: SHH 0x10e19ac0 // FUNCTION: SHH360 0x82b1ced8
{
	m_sCurrentTriggerSavePrompt = 0;

	if (m_pTriggerWhenFinished.GetPtr())
		GlobalSendTrigger(m_pTriggerWhenFinished, false, 0, false, 0, false);
}





ISilentHillSubtitleTrigger::ISilentHillSubtitleTrigger() // FUNCTION: SHH 0x10e19b10 // FUNCTION: SHH360 0x82b1df28
{
}
void ISilentHillSubtitleTrigger::Prop_Serialize() // FUNCTION: SHH 0x10e19ba0 // FUNCTION: SHH360 0x82b1b0a0
{
	IEntity::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;
	pProperty = pDef->Prop_AddStr("Subtitle Entry Name", m_subtitleEntryName, 0);
	pProperty->nSlayEdPropType = 2; // SlayEd property type name is unknown.
	pProperty->SetHelpText("The name of the entry in the subtitle file.");
}





bool ISilentHillSubtitleTrigger::Init() // FUNCTION: SHH 0x10e19c00 // FUNCTION: SHH360 0x82b1b100
{
	if (!IEntity::Init()) return false;
	return true;
}

void ISilentHillSubtitleTrigger::UnTrigger() // FUNCTION: SHH 0x10e19ca0 // FUNCTION: SHH360 0x82b1b130
{
	IObject::UnTrigger();
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}


#include "SHV_AchievementSystem.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"


// FUNCTION: SHH 0x10e1aee0 ??0?$TArray@UTSilentHillAchievementEntry@@@@QAE@XZ // FUNCTION: SHH360 0x82b1bae8
template TArray<TSilentHillAchievementEntry>::TArray();
// FUNCTION: SHH 0x10e1af60 ??1?$TArray@UTSilentHillAchievementEntry@@@@UAE@XZ // FUNCTION: SHH360 0x82b1d2f0
template TArray<TSilentHillAchievementEntry>::~TArray();
// FUNCTION: SHH 0x10e1b060 ?OnHeapSwitch@?$TArray@UTSilentHillAchievementEntry@@@@UAEXXZ // FUNCTION: SHH360 0x82b1bb40
template void TArray<TSilentHillAchievementEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10e1b0a0 ?OnHeapReset@?$TArray@UTSilentHillAchievementEntry@@@@UAEXXZ // FUNCTION: SHH360 0x82b1d398
template void TArray<TSilentHillAchievementEntry>::OnHeapReset();
void ISilentHillSubtitleTrigger::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e19cd0 // FUNCTION: SHH360 0x82b1cf40
{
	if (m_currentSubtitle == m_dSubtitleLines.Length())
	{
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
		return;
	}


	m_elapsedTime += params.elapsed;

	if (m_elapsedTime > m_dSubtitleLines[m_currentSubtitle].m_startTime)
	{
		TMovieSubtitleManager::TLineEntry& thisLine = m_dSubtitleLines[m_currentSubtitle];
		TGCoreInterface::GetGCoreInterface()->DisplayDialogText(0, IStandard->base.pIF->pStringTable->GetLocalText(TIDString(IStandard->base.pIF->pMovieSubtitleManager->String(thisLine.m_speaker)), 0), IStandard->base.pIF->pStringTable->GetLocalText(thisLine.m_stringID, 0), 0, 0, 0, thisLine.m_duration);
		m_currentSubtitle++;
	}
}






















// FUNCTION: SHH 0x10e1d210 ??1TSilentHillAchievementEntry@@QAE@XZ // FUNCTION: SHH360 0x82b1bd80
// FUNCTION: SHH 0x10e1d920 ??0TSilentHillAchievementEntry@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82b1bdb8
// FUNCTION: SHH 0x10e1e200 ??4TSilentHillAchievementEntry@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82b1be98
// FUNCTION: SHH 0x10e1ebb0 ??_E?$TScriptDefTemplate@UISilentHillAchievement@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b1b958
// FUNCTION: SHH 0x10e1ef50 ??_G?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b1b9a8
// FUNCTION: SHH 0x10e1f2f0 ??_G?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b1b9f8
// FUNCTION: SHH 0x10e1f690 ??_G?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b1ba48
// FUNCTION: SHH 0x10e1fa30 ??_E?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b1ba98

// Explicit instantiations emitted by this unit.
// FUNCTION: SHH 0x10e1e860 ?CreateInstance@?$TScriptDefTemplate@UISilentHillAchievement@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b1b1b8
template IInstance* TScriptDefTemplate<ISilentHillAchievement>::CreateInstance();
// FUNCTION: SHH 0x10e1e9e0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillAchievement@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b1c920
template TTypeInfoPrim TScriptDefTemplate<ISilentHillAchievement>::GetTypeInfo();
// FUNCTION: SHH 0x10e1ea10 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillAchievement@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b1b290
template IInstance* TScriptDefTemplate<ISilentHillAchievement>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e1ec00 ?CreateInstance@?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b1b3e8
template IInstance* TScriptDefTemplate<ISilentHillCostumeUnlockTrigger>::CreateInstance();
// FUNCTION: SHH 0x10e1ed80 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b1c958
template TTypeInfoPrim TScriptDefTemplate<ISilentHillCostumeUnlockTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x10e1edb0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b1b4c0
template IInstance* TScriptDefTemplate<ISilentHillCostumeUnlockTrigger>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e1efa0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b1b620
template IInstance* TScriptDefTemplate<ISilentHillCreditsTrigger>::CreateInstance();
// FUNCTION: SHH 0x10e1f120 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b1c990
template TTypeInfoPrim TScriptDefTemplate<ISilentHillCreditsTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x10e1f150 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b1c9c8
template IInstance* TScriptDefTemplate<ISilentHillCreditsTrigger>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e1f340 ?CreateInstance@?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b1b750
template IInstance* TScriptDefTemplate<ISilentHillTriggerSavePrompt>::CreateInstance();
// FUNCTION: SHH 0x10e1f4c0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b1cad0
template TTypeInfoPrim TScriptDefTemplate<ISilentHillTriggerSavePrompt>::GetTypeInfo();
// FUNCTION: SHH 0x10e1f4f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b1cb08
template IInstance* TScriptDefTemplate<ISilentHillTriggerSavePrompt>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e1f6e0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b1b880
template IInstance* TScriptDefTemplate<ISilentHillSubtitleTrigger>::CreateInstance();
// FUNCTION: SHH 0x10e1f860 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b1cc10
template TTypeInfoPrim TScriptDefTemplate<ISilentHillSubtitleTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x10e1f890 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b1e0c8
template IInstance* TScriptDefTemplate<ISilentHillSubtitleTrigger>::CreateDefaultInstance();

// FUNCTION: SHH 0x10e1e430 ??$Serialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82b1ebd0
template void TXMLPropertyTextStreamWriter::Serialize<TSilentHillAchievementsDatabase>(TXMLPropertyFormatter&, char const*, TSilentHillAchievementsDatabase&, TArchive&);

// FUNCTION: SHH 0x10e1c170 ?At@?$TArray@UTSilentHillAchievementEntry@@@@QAEAAUTSilentHillAchievementEntry@@H@Z // FUNCTION: SHH360 0x82b1bb90
template TSilentHillAchievementEntry& TArray<TSilentHillAchievementEntry>::At(int);
// FUNCTION: SHH 0x10e1c260 ??$Destroy@PAUTSilentHillAchievementEntry@@@opt@@YAXPAUTSilentHillAchievementEntry@@0@Z // FUNCTION: SHH360 0x82b1d090
template void opt::Destroy<TSilentHillAchievementEntry*>(TSilentHillAchievementEntry*, TSilentHillAchievementEntry*);
// FUNCTION: SHH 0x10e1d360 ?SetLength@?$TArray@UTSilentHillAchievementEntry@@@@QAEXHABUTSilentHillAchievementEntry@@@Z // FUNCTION: SHH360 0x82b1d778
template void TArray<TSilentHillAchievementEntry>::SetLength(int, TSilentHillAchievementEntry const&);
// FUNCTION: SHH 0x10e1d9d0 ?Reset@?$TArray@UTSilentHillAchievementEntry@@@@QAEXXZ
template void TArray<TSilentHillAchievementEntry>::Reset();
// FUNCTION: SHH 0x10e1db20 ?Add@?$TArray@UTSilentHillAchievementEntry@@@@QAEHABUTSilentHillAchievementEntry@@@Z // FUNCTION: SHH360 0x82b1d850
template int TArray<TSilentHillAchievementEntry>::Add(TSilentHillAchievementEntry const&);
// FUNCTION: SHH 0x10e1dd00 ?Erase@?$TArray@UTSilentHillAchievementEntry@@@@QAEXPAUTSilentHillAchievementEntry@@0@Z // FUNCTION: SHH360 0x82b1d0c0
template void TArray<TSilentHillAchievementEntry>::Erase(TSilentHillAchievementEntry*, TSilentHillAchievementEntry*);
// FUNCTION: SHH 0x10e1ddf0 ?SetAllocLength@?$TArray@UTSilentHillAchievementEntry@@@@QAEXH@Z // FUNCTION: SHH360 0x82b1d480
template void TArray<TSilentHillAchievementEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10e1df60 ?Expand@?$TArray@UTSilentHillAchievementEntry@@@@AAEXH@Z // FUNCTION: SHH360 0x82b1d5a0
template void TArray<TSilentHillAchievementEntry>::Expand(int);
// FUNCTION: SHH 0x10e1e260 ?Allocate@?$TArray@UTSilentHillAchievementEntry@@@@CAPAUTSilentHillAchievementEntry@@H@Z // FUNCTION: SHH360 0x82b1bf08
template TSilentHillAchievementEntry* TArray<TSilentHillAchievementEntry>::Allocate(int);
// FUNCTION: SHH 0x10e1e2b0 ?MoveToNewBuffer@?$TArray@UTSilentHillAchievementEntry@@@@AAEXXZ // FUNCTION: SHH360 0x82b1d648
template void TArray<TSilentHillAchievementEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e1e330 ??$Add@PBUTSilentHillAchievementEntry@@@?$TArray@UTSilentHillAchievementEntry@@@@QAEXPBUTSilentHillAchievementEntry@@0@Z
template void TArray<TSilentHillAchievementEntry>::Add<TSilentHillAchievementEntry const*>(TSilentHillAchievementEntry const*, TSilentHillAchievementEntry const*);
// FUNCTION: SHH 0x10e1c130 ??_E?$TArray@UTSilentHillAchievementEntry@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b1d430
// FUNCTION: SHH 0x10e1da90 ?Add@?$TArray@UTSilentHillAchievementEntry@@@@QAEXABU1@@Z
template void TArray<TSilentHillAchievementEntry>::Add(TArray<TSilentHillAchievementEntry> const&);
// FUNCTION: SHH 0x10e1d280 ??4?$TArray@UTSilentHillAchievementEntry@@@@QAEAAU0@ABU0@@Z
template TArray<TSilentHillAchievementEntry>& TArray<TSilentHillAchievementEntry>::operator=(TArray<TSilentHillAchievementEntry> const&);
// FUNCTION: SHH 0x10e1cd70 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z // FUNCTION: SHH360 0x82b1e460
template void TXMLPropertyTextStreamReader::XML_ElementList<TSilentHillAchievementEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillAchievementEntry>&, int);
// FUNCTION: SHH 0x10e1cf10 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z // FUNCTION: SHH360 0x82b1e640
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TSilentHillAchievementEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillAchievementEntry>&, int);
// FUNCTION: SHH 0x10e1d040 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z // FUNCTION: SHH360 0x82b1e7e8
template void TXMLPropertyTextStreamWriter::XML_ElementList<TSilentHillAchievementEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillAchievementEntry>&, int);
// FUNCTION: SHH 0x10e1a880 ??_GISilentHillAchievement@@UAEPAXI@Z // FUNCTION: SHH360 0x82b1e360
// FUNCTION: SHH 0x10e1aa20 ??_EISilentHillCostumeUnlockTrigger@@UAEPAXI@Z // FUNCTION: SHH360 0x82b1c2c8
// FUNCTION: SHH 0x10e1ab80 ??_EISilentHillCreditsTrigger@@UAEPAXI@Z // FUNCTION: SHH360 0x82b1cdd0
// FUNCTION: SHH 0x10e1ace0 ??_GISilentHillTriggerSavePrompt@@UAEPAXI@Z // FUNCTION: SHH360 0x82b1ce88
// FUNCTION: SHH 0x10e1ae40 ??_EISilentHillSubtitleTrigger@@UAEPAXI@Z // FUNCTION: SHH360 0x82b1e2f8

// Template instances and helpers emitted by this object:
// FUNCTION: SHH 0x10e1e370 ??$UninitializedCopy@PAUTSilentHillAchievementEntry@@PAU1@@opt@@YAXPAUTSilentHillAchievementEntry@@00@Z // FUNCTION: SHH360 0x82b1d1c0
// FUNCTION: SHH 0x10e1e770 ??$MoveOpt@PAUTSilentHillAchievementEntry@@PAU1@@detail@opt@@YAXPAUTSilentHillAchievementEntry@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82b1cd20

#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalMovieSubtitles.h"

void ISilentHillSubtitleTrigger::Trigger() // FUNCTION: SHH 0x10e19c20 // FUNCTION: SHH360 0x82b1c8b0
{
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	m_elapsedTime = 0.0f;
	m_currentSubtitle = 0;
	if (IStandard->base.pIF->pMovieSubtitleManager)
		IStandard->base.pIF->pMovieSubtitleManager->Query(m_subtitleEntryName.GetBufPtr(), m_dSubtitleLines);
}
// FUNCTION: SHH 0x10e1bf30 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z // FUNCTION: SHH360 0x82b1eaf0
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TSilentHillAchievementEntry>(char const*, TArray<TSilentHillAchievementEntry>&, int);
// FUNCTION: SHH 0x10e1c310 ??$Res_DeserializeBinary@UTSilentHillAchievementsDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82b1f258
template void* TXMLDataLoader::Res_DeserializeBinary<TSilentHillAchievementsDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10e1c840 ??$Res_DeserializeText@UTSilentHillAchievementsDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82b1f630
template void* TXMLDataLoader::Res_DeserializeText<TSilentHillAchievementsDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10e1d4a0 ??$XML_DeserializeBinary@UTSilentHillAchievementsDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82b1ef30
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TSilentHillAchievementsDatabase>(TSilentHillAchievementsDatabase&, TArchive&);
// FUNCTION: SHH 0x10e1d6f0 ??$XML_DeserializeText@UTSilentHillAchievementsDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillAchievementsDatabase@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82b1f568
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillAchievementsDatabase>(char const*, TSilentHillAchievementsDatabase&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10e1d820 ??$XML_SerializeBinary@UTSilentHillAchievementsDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82b1f0b8
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TSilentHillAchievementsDatabase>(TSilentHillAchievementsDatabase&, TArchive&);
// FUNCTION: SHH 0x10e1e000 ??$Serialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82b1ed50
template void TXMLPropertyFormatter::Serialize<TSilentHillAchievementsDatabase>(char const*, TSilentHillAchievementsDatabase&, TArchive&);
// FUNCTION: SHH 0x10e1e110 ??$XML_DeserializeText@UTSilentHillAchievementsDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillAchievementsDatabase@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82b1f198
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillAchievementsDatabase>(char const*, TSilentHillAchievementsDatabase&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10e1e590 ??$Deserialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillAchievementsDatabase@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82b1ee00
template void TXMLPropertyFormatter::Deserialize<TSilentHillAchievementsDatabase>(char const*, TSilentHillAchievementsDatabase&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10e1b170 ??$XML_Deserialize@UTSilentHillAchievementsDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillAchievementsDatabase@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x82b1f750
template bool TXMLDataLoader::XML_Deserialize<TSilentHillAchievementsDatabase>(const char*, TSilentHillAchievementsDatabase&, const TFileName&, bool);
// FUNCTION: SHH 0x10e1c4b0 ??$XML_DeserializeDelegate@UTSilentHillAchievementsDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillAchievementsDatabase@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x82b1bc20
template bool TXMLDataLoader::XML_DeserializeDelegate<TSilentHillAchievementsDatabase>(const char*, TSilentHillAchievementsDatabase&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x10e1ca00 ??$XML_SerializeBinaryOnlyIfNeeded@UTSilentHillAchievementsDatabase@@@TXMLDataLoader@@SAXAAUTSilentHillAchievementsDatabase@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82b1f358
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TSilentHillAchievementsDatabase>(TSilentHillAchievementsDatabase&, const TFileName&, unsigned int);

// FUNCTION: SHH360 0x82b1a928 ?GetName@TSilentHillAchievementEntry@@QAAPBDXZ
// FUNCTION: SHH360 0x82b1a930 ?GetId@TSilentHillAchievementEntry@@QBAIXZ
// FUNCTION: SHH360 0x82b1a938 ?SetGameBeaten@TSilentHillLoadSaveInterface@Sessions@@QAAXXZ
// FUNCTION: SHH360 0x82b1a948 ?SetHaveSeenUFOEnding@TSilentHillLoadSaveInterface@Sessions@@QAAXXZ
// FUNCTION: SHH360 0x82b1a958 ??1?$TScriptDefTemplate@UISilentHillAchievement@@@@UAA@XZ
// FUNCTION: SHH360 0x82b1a9c8 ??1?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@UAA@XZ
// FUNCTION: SHH360 0x82b1aa38 ??1?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@UAA@XZ
// FUNCTION: SHH360 0x82b1aaa8 ??1?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@UAA@XZ
// FUNCTION: SHH360 0x82b1ab18 ??1?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@UAA@XZ
// FUNCTION: SHH360 0x82b1abd0 ?GetRTTIName@ISilentHillAchievement@@SAPBDXZ
// FUNCTION: SHH360 0x82b1af78 ?GetRTTIName@ISilentHillCostumeUnlockTrigger@@SAPBDXZ
// FUNCTION: SHH360 0x82b1b170 ??0?$TScriptDefTemplate@UISilentHillAchievement@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b1b3a0 ??0?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b1b5c8 ??0?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b1b610 ?GetRTTIName@ISilentHillCreditsTrigger@@SAPBDXZ
// FUNCTION: SHH360 0x82b1b6f8 ??0?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b1b740 ?GetRTTIName@ISilentHillTriggerSavePrompt@@SAPBDXZ
// FUNCTION: SHH360 0x82b1b828 ??0?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b1b870 ?GetRTTIName@ISilentHillSubtitleTrigger@@SAPBDXZ
// FUNCTION: SHH360 0x82b1bb60 ?Length@?$TArray@UTSilentHillAchievementEntry@@@@QBAHXZ
// FUNCTION: SHH360 0x82b1bb68 ?Begin@?$TArray@UTSilentHillAchievementEntry@@@@QAAPAUTSilentHillAchievementEntry@@XZ
// FUNCTION: SHH360 0x82b1bb70 ?End@?$TArray@UTSilentHillAchievementEntry@@@@QAAPAUTSilentHillAchievementEntry@@XZ
// FUNCTION: SHH360 0x82b1be28 ??_GTSilentHillAchievementEntry@@QAAPAXI@Z
// FUNCTION: SHH360 0x82b1be88 ?Back@?$TArray@UTSilentHillAchievementEntry@@@@QAAAAUTSilentHillAchievementEntry@@XZ
// FUNCTION: SHH360 0x82b1bef8 ?IsPtrType@?$type_utils@UTSilentHillAchievementEntry@@@@SA_NXZ
// FUNCTION: SHH360 0x82b1bf00 ?IsInGlobalHeap@?$type_utils@UTSilentHillAchievementEntry@@@@SA_NABUTSilentHillAchievementEntry@@@Z
// FUNCTION: SHH360 0x82b1bf38 ??$Serialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82b1bf50 ??$Deserialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillAchievementsDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82b1bf68 ??$Deserialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillAchievementsDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82b1bf80 ??$Deserialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillAchievementsDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82b1bf98 ??$placement_new@UTSilentHillAchievementEntry@@U1@@@YAPAUTSilentHillAchievementEntry@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b1bfb0 ?GetRTTI@ISilentHillAchievement@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b1c0e8 ?GetRTTI@ISilentHillCostumeUnlockTrigger@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b1c220 ?GetRTTI@ISilentHillCreditsTrigger@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b1c258 ?GetRTTI@ISilentHillTriggerSavePrompt@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b1c290 ?GetRTTI@ISilentHillSubtitleTrigger@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b1cc48 ??A?$TArray@UTSilentHillAchievementEntry@@@@QAAAAUTSilentHillAchievementEntry@@H@Z
// FUNCTION: SHH360 0x82b1cc50 ??$DestroyOpt@PAUTSilentHillAchievementEntry@@@detail@opt@@YAXPAUTSilentHillAchievementEntry@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b1cca8 ??$UninitializedCopyOpt@PAUTSilentHillAchievementEntry@@PAU1@@detail@opt@@YAXPAUTSilentHillAchievementEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b1d1f0 ??$Move@PAUTSilentHillAchievementEntry@@PAU1@@opt@@YAXPAUTSilentHillAchievementEntry@@00@Z
// FUNCTION: SHH360 0x82b1d6e8 ??1TSilentHillAchievementsDatabase@@QAA@XZ
// FUNCTION: SHH360 0x82b1d838 ?Reserve@?$TArray@UTSilentHillAchievementEntry@@@@QAAXH@Z
// FUNCTION: SHH360 0x82b1d938 ??_GTSilentHillAchievementsDatabase@@QAAPAXI@Z
// FUNCTION: SHH360 0x82b1dd88 ?SlayEd_QueryDrawInfo@ISilentHillAchievement@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z
// FUNCTION: SHH360 0x82b1e1c0 ?AddAndGet@?$TArray@UTSilentHillAchievementEntry@@@@QAAAAUTSilentHillAchievementEntry@@ABU2@@Z
// FUNCTION: SHH360 0x82b1e458 ??$XML_SerializationDelegate@UTSilentHillAchievementEntry@@@@YAXAAUTSilentHillAchievementEntry@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82b1e9c0 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z
// FUNCTION: SHH360 0x82b1ebb0 ??$Serialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82b1ecb8 ??$Serialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82b1ecd8 ??$Deserialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillAchievementsDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82b1a858 static ValidateName

// FUNCTION: SHH360 0x831972d8 static ??__E__s_ISilentHillAchievementScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83197348 static ??__E__s_ISilentHillCostumeUnlockTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x831973b8 static ??__E__s_ISilentHillCreditsTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83197428 static ??__E__s_ISilentHillTriggerSavePromptScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83197498 static ??__E__s_ISilentHillSubtitleTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83197508 static ??__EdDescAchievements@@YAXXZ
// FUNCTION: SHH360 0x832e0768 static ??__F__s_ISilentHillAchievementScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0778 static ??__F__s_ISilentHillCostumeUnlockTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0788 static ??__F__s_ISilentHillCreditsTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0798 static ??__F__s_ISilentHillTriggerSavePromptScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e07a8 static ??__F__s_ISilentHillSubtitleTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e07b8 static ??__FdDescAchievements@@YAXXZ
