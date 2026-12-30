#include "SHV_JournalSystem.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "StdFileName.h"
#include "XMLDataLoader.h"
#include "TXMLPropertyFormatter.hpp"
#include "GO.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"

const char* g_JournalStates[2] = { "Locked", "Unlocked" }; // GLOBAL: SHH 0x118f8ab4

const char* g_JournalTypes[5] = { "Clue", "Note", "Combat", "Photo", "Drawing" }; // GLOBAL: SHH 0x118f8abc

TSilentHillJournalDatabase* ISilentHillJournalManager::m_pDatabase; // GLOBAL: SHH 0x11dea428


#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "SHV_TSilentHillLoadSaveInterface.h"
// include: c:\slayer\PC\Slayer\StdOs






















INSTANCE_IMPLEMENT(ISilentHillJournalTrigger, IEntity) // FUNCTION: SHH 0x10d6f520 // FUNCTION: SHH 0x10d6f530 // FUNCTION: SHH 0x10d6f540 // FUNCTION: SHH 0x10d6f550 // FUNCTION: SHH 0x10d6f560 // FUNCTION: SHH360 0x82aad788 // FUNCTION: SHH360 0x82aad798 // FUNCTION: SHH360 0x82aad7a8 // FUNCTION: SHH360 0x82aad7b0 // FUNCTION: SHH360 0x82aad7c0


ISilentHillJournalTrigger::ISilentHillJournalTrigger() : m_eJournalEntryState(JournalEntryState_Locked), m_bShowUIElement(true) // FUNCTION: SHH 0x10d6f5a0 // FUNCTION: SHH360 0x82aad7f0
{

}

void ISilentHillJournalTrigger::Prop_Serialize() // FUNCTION: SHH 0x10d6f620 // FUNCTION: SHH360 0x82ab2158
{
	Parent::Prop_Serialize();

	if (TGO::RunningEditor())
	{
		TArray<TIDString> dJournalEntryNameList;
		ISilentHillJournalManager::SlayEd_GetJournalEntryNameList(dJournalEntryNameList);

		GetClassScriptDef()->Prop_AddDrpIDStr("Entry", m_entryName, 0, dJournalEntryNameList);
	}
	else
	{
		GetClassScriptDef()->Prop_AddIDStr("Entry", m_entryName, 0);
	}

	GetClassScriptDef()->Prop_AddDrp("New State", reinterpret_cast<unsigned int&>(m_eJournalEntryState), 0, g_JournalStates, 2);
	GetClassScriptDef()->Prop_AddBool("Show UI Element", m_bShowUIElement, 0)->SetHelpText("Should the UI Animation play when this object is triggered, to let the player know his journal has been updated.");
}

void ISilentHillJournalTrigger::Trigger() // FUNCTION: SHH 0x10d6f750 // FUNCTION: SHH360 0x82aafbd8
{
	if (m_bShowUIElement)
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->JournalIcon_Activate();

	static_cast<ISilentHillJournalManager*>(ISilentHillJournalManager::GetSingleton())->GetDatabase()->SetJournalEntryState(m_entryName, m_eJournalEntryState);

}





TSilentHillJournalEntry::TSilentHillJournalEntry() : m_eJournalEntryState(JournalEntryState_Locked), m_eJournalEntryType(JournalEntryType_Note) // FUNCTION: SHH 0x10d6f7c0 // FUNCTION: SHH360 0x82aad8a8
{

}

void TSilentHillJournalEntry::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d6f830 // Stack reservation differs: ours sub esp 0x64, retail sub esp 0x50 (open, as the objective XML_Serialize). // FUNCTION: SHH360 0x82ab02f0
{
	f.XML_Attr("Name", m_entryName);
	f.XML_Attr("TextTag", m_textTag);
	f.XML_EnumAttr("Type", reinterpret_cast<int&>(m_eJournalEntryType), g_JournalTypes);
}

bool TSilentHillJournalEntry::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d6f880 // FUNCTION: SHH360 0x82aad920
{
	aArchive << reinterpret_cast<int&>(m_eJournalEntryState);
	return aArchive.errorMessage == 0;
}




TSilentHillJournalDatabase::TSilentHillJournalDatabase() // FUNCTION: SHH 0x10d6f8b0 // FUNCTION: SHH360 0x82aafc38
{

}

void TSilentHillJournalDatabase::SetJournalEntryState(TIDString entryName, EJournalEntryState eState) // FUNCTION: SHH 0x10d6f8e0 // FUNCTION: SHH360 0x82aaf5a8
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		if (m_dEntries[i].GetEntryName() == entryName)
		{
			m_dEntries[i].SetJournalEntryState(eState);

			TriggerJournalAchievements(&m_dEntries[i], eState);
		}
	}
}

EJournalEntryState TSilentHillJournalDatabase::GetJournalEntryState(TIDString entryName) const // FUNCTION: SHH 0x10d6fa30 // FUNCTION: SHH360 0x82aaf088
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		if (m_dEntries[i].GetEntryName() == entryName)
		{
			return m_dEntries[i].GetJournalEntryState();
		}
	}

	return JournalEntryState_Locked;
}

int TSilentHillJournalDatabase::GetJournalEntryTypeCount(EJournalEntryType eType, int& nUnlocked) // FUNCTION: SHH 0x10d6fb80 // FUNCTION: SHH360 0x82aaf1d0
{
	int nCount = 0;
	nUnlocked = 0;
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		if (m_dEntries[i].GetJournalEntryType() == eType)
		{
			nCount++;
			if (m_dEntries[i].GetJournalEntryState() == JournalEntryState_Unlocked)
			{
				nUnlocked++;
			}
		}
	}
	return nCount;
}

void TSilentHillJournalDatabase::GetJournalEntryList(TArray<TSilentHillJournalEntry>& dJournalEntryList) // FUNCTION: SHH 0x10d6fc30 // FUNCTION: SHH360 0x82ab0410
{
	dJournalEntryList = m_dEntries; }


void TSilentHillJournalDatabase::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d6fc50 // FUNCTION: SHH360 0x82ab0b10
{
	f.XML_ElementList<TSilentHillJournalEntry>("Entry", m_dEntries, 0x7fffffff); }


bool TSilentHillJournalDatabase::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d6fc90 // FUNCTION: SHH360 0x82aaf2c8
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].SerializePersistentData(aArchive);
	}

	return aArchive.errorMessage == 0;
}

void TSilentHillJournalDatabase::SlayEd_GetJournalEntryNameList(TArray<TIDString>& dJournalEntryNameList) // FUNCTION: SHH 0x10d6fcf0 // FUNCTION: SHH360 0x82ab0148
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		dJournalEntryNameList.Add(m_dEntries[i].GetEntryName());
	}
}

void TSilentHillJournalDatabase::Reset() // FUNCTION: SHH 0x10d6fd90 // FUNCTION: SHH360 0x82aaf3a0
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].SetJournalEntryState(JournalEntryState_Locked);
	}
}




INSTANCE_IMPLEMENT(ISilentHillJournalManager, IEntity) // FUNCTION: SHH 0x10d6fde0 // FUNCTION: SHH 0x10d6fdf0 // FUNCTION: SHH 0x10d6fe00 // FUNCTION: SHH 0x10d6fe10 // FUNCTION: SHH 0x10d6fe20 // FUNCTION: SHH360 0x82aad978 // FUNCTION: SHH360 0x82aad988 // FUNCTION: SHH360 0x82aad998 // FUNCTION: SHH360 0x82aad9a0 // FUNCTION: SHH360 0x82aad9b0




ISilentHillJournalManager::ISilentHillJournalManager() : m_bInitialized(false) // FUNCTION: SHH 0x10d6fe60 // FUNCTION: SHH360 0x82aad9e0
{
	managerFlags |= MANAGERFLAG_SINGLETON;
}

void ISilentHillJournalManager::PreCache() // FUNCTION: SHH 0x10d6fea0 // FUNCTION: SHH360 0x82aada60
{


	TFileName journalXMLFile("JournalDatabase.xml", LOWERCASE);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(journalXMLFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(journalXMLFile, RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(journalXMLFile, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(journalXMLFile, RESOURCETYPE_XML, 0);
	}
}

bool ISilentHillJournalManager::Init() // FUNCTION: SHH 0x10d6ff80 // FUNCTION: SHH360 0x82ab2030
{
	if (!Parent::Init())
		return false;

	if (m_bInitialized)
		return true;

	LoadXMLFile();
	m_bInitialized = true;

	return true;
}


void ISilentHillJournalManager::ResetDatabase() // FUNCTION: SHH 0x10d6ffd0 // FUNCTION: SHH360 0x82aaf458
{
	if (m_pDatabase) m_pDatabase->Reset();
}


bool ISilentHillJournalManager::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d6fff0 // FUNCTION: SHH360 0x82ab20a0
{
	if (!m_pDatabase)
		LoadXMLFile();

	return m_pDatabase->SerializePersistentData(aArchive);
}

void ISilentHillJournalManager::SlayEd_GetJournalEntryNameList(TArray<TIDString>& dJournalEntryNameList) // FUNCTION: SHH 0x10d70020 // FUNCTION: SHH360 0x82ab20f0
{
	if (TGO::RunningEditor() && !m_pDatabase)
		LoadXMLFile();

	if (m_pDatabase)
		m_pDatabase->SlayEd_GetJournalEntryNameList(dJournalEntryNameList);
}

void ISilentHillJournalManager::Object_Remove() // FUNCTION: SHH 0x10d70060 // FUNCTION: SHH360 0x82ab0228
{
	delete m_pDatabase;
	m_pDatabase = 0;
}

void ISilentHillJournalManager::LoadXMLFile() // FUNCTION: SHH 0x10d700c0 // FUNCTION: SHH360 0x82ab1ea8
{
	if (m_pDatabase)
	{
		delete m_pDatabase;
		m_pDatabase = 0;
	}

	m_pDatabase = new TSilentHillJournalDatabase;

	TFileName xmlfile(TString("gameinfo\\%s", "JournalDatabase.xml"), LOWERCASE);
	if (!TXMLDataLoader::XML_Deserialize(TSilentHillJournalDatabase::XML_GetName(), *m_pDatabase, xmlfile, true))
	{
		Warning(WARNING_Programming, TString("Journal Database %s did not deserialize correctly", "JournalDatabase.xml"));
		delete m_pDatabase;
	}
}




INSTANCE_IMPLEMENT(ISilentHillTriggerJournalScreen, IEntity) // FUNCTION: SHH 0x10d70310 // FUNCTION: SHH 0x10d70320 // FUNCTION: SHH 0x10d70330 // FUNCTION: SHH 0x10d70340 // FUNCTION: SHH 0x10d70350 // FUNCTION: SHH360 0x82aadb40 // FUNCTION: SHH360 0x82aadb50 // FUNCTION: SHH360 0x82aadb60 // FUNCTION: SHH360 0x82aadb68 // FUNCTION: SHH360 0x82aadb78

ISilentHillTriggerJournalScreen::ISilentHillTriggerJournalScreen() // FUNCTION: SHH 0x10d70390 // FUNCTION: SHH360 0x82aadba8
{

}

void ISilentHillTriggerJournalScreen::Trigger() // FUNCTION: SHH 0x10d703b0 // FUNCTION: SHH360 0x82aadc18
{
	IObject::Trigger();
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->JournalScreen_Activate();
}






void TriggerJournalAchievements(TSilentHillJournalEntry* pEntry, EJournalEntryState eState) // FUNCTION: SHH 0x10d703e0 // FUNCTION: SHH360 0x82aaf470
{
	if (pEntry->GetJournalEntryType() == JournalEntryType_Photo && eState == JournalEntryState_Unlocked)
	{
		int nUnlockedPhotos;
		int nTotalPhotos = static_cast<ISilentHillJournalManager*>(ISilentHillJournalManager::GetSingleton())->GetDatabase()->GetJournalEntryTypeCount(JournalEntryType_Photo, nUnlockedPhotos);

		if (nUnlockedPhotos == nTotalPhotos)
			Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RegisterAchievement(17);

		if (nUnlockedPhotos == 1)
			Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RegisterAchievement(16);
	}


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10d70af0 ??_GISilentHillJournalTrigger@@UAEPAXI@Z // FUNCTION: SHH360 0x82aaed38
// FUNCTION: SHH 0x10d70d20 ??_GISilentHillJournalManager@@UAEPAXI@Z // FUNCTION: SHH360 0x82aaed98
// FUNCTION: SHH 0x10d70e80 ??_GISilentHillTriggerJournalScreen@@UAEPAXI@Z // FUNCTION: SHH360 0x82aaede8
// FUNCTION: SHH 0x10d721f0 ??_G?$TArray@UTSilentHillJournalEntry@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82aaf830
// FUNCTION: SHH 0x10d738b0 ??1TSilentHillJournalEntry@@QAE@XZ // FUNCTION: SHH360 0x82aae778
// FUNCTION: SHH 0x10d73920 ??4TSilentHillJournalEntry@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82aae7b0
// FUNCTION: SHH 0x10d74d50 ??_G?$TScriptDefTemplate@UISilentHillJournalTrigger@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82aae2d8
// FUNCTION: SHH 0x10d750f0 ??_G?$TScriptDefTemplate@UISilentHillJournalManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82aae328
// FUNCTION: SHH 0x10d75490 ??_G?$TScriptDefTemplate@UISilentHillTriggerJournalScreen@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82aae378

// FUNCTION: SHH 0x10d70ec0 ??0?$TArray@UTSilentHillJournalEntry@@@@QAE@XZ // FUNCTION: SHH360 0x82aae3c8
template TArray<TSilentHillJournalEntry>::TArray();
// FUNCTION: SHH 0x10d70f40 ??1?$TArray@UTSilentHillJournalEntry@@@@UAE@XZ // FUNCTION: SHH360 0x82aaf6f0
template TArray<TSilentHillJournalEntry>::~TArray();
// FUNCTION: SHH 0x10d71040 ??4?$TArray@UTSilentHillJournalEntry@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82ab0368
template TArray<TSilentHillJournalEntry>& TArray<TSilentHillJournalEntry>::operator=(TArray<TSilentHillJournalEntry> const&);
// FUNCTION: SHH 0x10d71120 ?OnHeapSwitch@?$TArray@UTSilentHillJournalEntry@@@@UAEXXZ // FUNCTION: SHH360 0x82aae420
template void TArray<TSilentHillJournalEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10d71160 ?OnHeapReset@?$TArray@UTSilentHillJournalEntry@@@@UAEXXZ // FUNCTION: SHH360 0x82aaf798
template void TArray<TSilentHillJournalEntry>::OnHeapReset();
// FUNCTION: SHH 0x10d72230 ?Reset@?$TArray@UTSilentHillJournalEntry@@@@QAEXXZ // FUNCTION: SHH360 0x82aaf880
template void TArray<TSilentHillJournalEntry>::Reset();
// FUNCTION: SHH 0x10d722f0 ?At@?$TArray@UTSilentHillJournalEntry@@@@QAEAAUTSilentHillJournalEntry@@H@Z // FUNCTION: SHH360 0x82aae498
template TSilentHillJournalEntry& TArray<TSilentHillJournalEntry>::At(int);
// FUNCTION: SHH 0x10d723e0 ?At@?$TArray@UTSilentHillJournalEntry@@@@QBEABUTSilentHillJournalEntry@@H@Z // FUNCTION: SHH360 0x82aae528
template TSilentHillJournalEntry const& TArray<TSilentHillJournalEntry>::At(int)const ;
// FUNCTION: SHH 0x10d724d0 ?Add@?$TArray@UTSilentHillJournalEntry@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82ab0280
template void TArray<TSilentHillJournalEntry>::Add(TArray<TSilentHillJournalEntry> const&);
// FUNCTION: SHH 0x10d72560 ?Add@?$TArray@UTSilentHillJournalEntry@@@@QAEHABUTSilentHillJournalEntry@@@Z // FUNCTION: SHH360 0x82aafdf0
template int TArray<TSilentHillJournalEntry>::Add(TSilentHillJournalEntry const&);
// FUNCTION: SHH 0x10d72810 ?Erase@?$TArray@UTSilentHillJournalEntry@@@@QAEXPAUTSilentHillJournalEntry@@0@Z // FUNCTION: SHH360 0x82aaf918
template void TArray<TSilentHillJournalEntry>::Erase(TSilentHillJournalEntry*, TSilentHillJournalEntry*);
// FUNCTION: SHH 0x10d72900 ??$Destroy@PAUTSilentHillJournalEntry@@@opt@@YAXPAUTSilentHillJournalEntry@@0@Z // FUNCTION: SHH360 0x82aaf518
template void opt::Destroy<TSilentHillJournalEntry*>(TSilentHillJournalEntry*, TSilentHillJournalEntry*);
// FUNCTION: SHH 0x10d729b0 ??$XML_ElementList@UTSilentHillJournalEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillJournalEntry@@@@H@Z // FUNCTION: SHH360 0x82ab0420
template void TXMLPropertyTextStreamReader::XML_ElementList<TSilentHillJournalEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillJournalEntry>&, int);
// FUNCTION: SHH 0x10d72b50 ??$XML_ElementList@UTSilentHillJournalEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillJournalEntry@@@@H@Z // FUNCTION: SHH360 0x82ab05e8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TSilentHillJournalEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillJournalEntry>&, int);
// FUNCTION: SHH 0x10d72c80 ??$XML_ElementList@UTSilentHillJournalEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillJournalEntry@@@@H@Z // FUNCTION: SHH360 0x82ab0778
template void TXMLPropertyTextStreamWriter::XML_ElementList<TSilentHillJournalEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillJournalEntry>&, int);
// FUNCTION: SHH 0x10d73980 ?SetLength@?$TArray@UTSilentHillJournalEntry@@@@QAEXHABUTSilentHillJournalEntry@@@Z // FUNCTION: SHH360 0x82aaffb0
template void TArray<TSilentHillJournalEntry>::SetLength(int, TSilentHillJournalEntry const&);
// FUNCTION: SHH 0x10d73af0 ?Expand@?$TArray@UTSilentHillJournalEntry@@@@AAEXH@Z // FUNCTION: SHH360 0x82aafcf0
template void TArray<TSilentHillJournalEntry>::Expand(int);
// FUNCTION: SHH 0x10d73b90 ?MoveToNewBuffer@?$TArray@UTSilentHillJournalEntry@@@@AAEXXZ // FUNCTION: SHH360 0x82aafa18
template void TArray<TSilentHillJournalEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d73c10 ??$Add@PBUTSilentHillJournalEntry@@@?$TArray@UTSilentHillJournalEntry@@@@QAEXPBUTSilentHillJournalEntry@@0@Z // FUNCTION: SHH360 0x82ab0108
template void TArray<TSilentHillJournalEntry>::Add<TSilentHillJournalEntry const*>(TSilentHillJournalEntry const*, TSilentHillJournalEntry const*);
// FUNCTION: SHH 0x10d740d0 ?SetAllocLength@?$TArray@UTSilentHillJournalEntry@@@@QAEXH@Z // FUNCTION: SHH360 0x82aafab8
template void TArray<TSilentHillJournalEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10d74240 ?Allocate@?$TArray@UTSilentHillJournalEntry@@@@CAPAUTSilentHillJournalEntry@@H@Z // FUNCTION: SHH360 0x82aae890
template TSilentHillJournalEntry* TArray<TSilentHillJournalEntry>::Allocate(int);
// FUNCTION: SHH 0x10d74a00 ?CreateInstance@?$TScriptDefTemplate@UISilentHillJournalTrigger@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82aadc90
template IInstance* TScriptDefTemplate<ISilentHillJournalTrigger>::CreateInstance();
// FUNCTION: SHH 0x10d74b80 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillJournalTrigger@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82aaee38
template TTypeInfoPrim TScriptDefTemplate<ISilentHillJournalTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x10d74bb0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillJournalTrigger@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82aadd68
template IInstance* TScriptDefTemplate<ISilentHillJournalTrigger>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d74da0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillJournalManager@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82aadec8
template IInstance* TScriptDefTemplate<ISilentHillJournalManager>::CreateInstance();
// FUNCTION: SHH 0x10d74f20 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillJournalManager@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82aaee70
template TTypeInfoPrim TScriptDefTemplate<ISilentHillJournalManager>::GetTypeInfo();
// FUNCTION: SHH 0x10d74f50 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillJournalManager@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82aadfa0
template IInstance* TScriptDefTemplate<ISilentHillJournalManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d75140 ?CreateInstance@?$TScriptDefTemplate@UISilentHillTriggerJournalScreen@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82aae100
template IInstance* TScriptDefTemplate<ISilentHillTriggerJournalScreen>::CreateInstance();
// FUNCTION: SHH 0x10d752c0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillTriggerJournalScreen@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82aaeea8
template TTypeInfoPrim TScriptDefTemplate<ISilentHillTriggerJournalScreen>::GetTypeInfo();
// FUNCTION: SHH 0x10d752f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillTriggerJournalScreen@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82aae1d8
template IInstance* TScriptDefTemplate<ISilentHillTriggerJournalScreen>::CreateDefaultInstance();

// FUNCTION: SHH 0x10d74580 ??$Serialize@UTSilentHillJournalDatabase@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillJournalDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82ab0b50
template void TXMLPropertyTextStreamWriter::Serialize<TSilentHillJournalDatabase>(TXMLPropertyFormatter&, char const*, TSilentHillJournalDatabase&, TArchive&);
// FUNCTION: SHH 0x10d74290 ??$UninitializedCopy@PAUTSilentHillJournalEntry@@PAU1@@opt@@YAXPAUTSilentHillJournalEntry@@00@Z // FUNCTION: SHH360 0x82aaf548
// FUNCTION: SHH 0x10d748c0 ??$MoveOpt@PAUTSilentHillJournalEntry@@PAU1@@detail@opt@@YAXPAUTSilentHillJournalEntry@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82aaefd0
// FUNCTION: SHH 0x10d71230 ??$XML_ElementList@UTSilentHillJournalEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSilentHillJournalEntry@@@@H@Z // FUNCTION: SHH360 0x82ab0a70
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TSilentHillJournalEntry>(char const*, TArray<TSilentHillJournalEntry>&, int);
// FUNCTION: SHH 0x10d72e50 ??$Res_DeserializeBinary@UTSilentHillJournalDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82ab11d8
template void* TXMLDataLoader::Res_DeserializeBinary<TSilentHillJournalDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10d73380 ??$Res_DeserializeText@UTSilentHillJournalDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82ab15b0
template void* TXMLDataLoader::Res_DeserializeText<TSilentHillJournalDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10d73c50 ??$XML_DeserializeBinary@UTSilentHillJournalDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillJournalDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82ab0eb0
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TSilentHillJournalDatabase>(TSilentHillJournalDatabase&, TArchive&);
// FUNCTION: SHH 0x10d73ea0 ??$XML_DeserializeText@UTSilentHillJournalDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillJournalDatabase@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82ab14e8
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillJournalDatabase>(char const*, TSilentHillJournalDatabase&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10d73fd0 ??$XML_SerializeBinary@UTSilentHillJournalDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillJournalDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82ab1038
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TSilentHillJournalDatabase>(TSilentHillJournalDatabase&, TArchive&);
// FUNCTION: SHH 0x10d74380 ??$Serialize@UTSilentHillJournalDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillJournalDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82ab0cd0
template void TXMLPropertyFormatter::Serialize<TSilentHillJournalDatabase>(char const*, TSilentHillJournalDatabase&, TArchive&);
// FUNCTION: SHH 0x10d74490 ??$XML_DeserializeText@UTSilentHillJournalDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillJournalDatabase@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82ab1118
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillJournalDatabase>(char const*, TSilentHillJournalDatabase&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10d746e0 ??$Deserialize@UTSilentHillJournalDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillJournalDatabase@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82ab0d80
template void TXMLPropertyFormatter::Deserialize<TSilentHillJournalDatabase>(char const*, TSilentHillJournalDatabase&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10d71430 ??$XML_Deserialize@UTSilentHillJournalDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillJournalDatabase@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x82ab16d0
// FUNCTION: SHH 0x10d72ff0 ??$XML_DeserializeDelegate@UTSilentHillJournalDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillJournalDatabase@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x82aae5b8
// FUNCTION: SHH 0x10d73540 ??$XML_SerializeBinaryOnlyIfNeeded@UTSilentHillJournalDatabase@@@TXMLDataLoader@@SAXAAUTSilentHillJournalDatabase@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82ab12d8

// FUNCTION: SHH360 0x82aad720 ?SetJournalEntryState@TSilentHillJournalEntry@@QAAXW4EJournalEntryState@@@Z
// FUNCTION: SHH360 0x82aad728 ?GetJournalEntryState@TSilentHillJournalEntry@@QBA?AW4EJournalEntryState@@XZ
// FUNCTION: SHH360 0x82aad730 ?GetJournalEntryType@TSilentHillJournalEntry@@QBA?AW4EJournalEntryType@@XZ
// FUNCTION: SHH360 0x82aad758 ?GetDatabase@ISilentHillJournalManager@@QBAPAUTSilentHillJournalDatabase@@XZ
// FUNCTION: SHH360 0x82aad768 ?GetStorageManager@TLoadSaveInterface@Sessions@@QAAPAUTSessionStorageManager@2@XZ
// FUNCTION: SHH360 0x82aad770 ?Instance@TSilentHillLoadSaveInterface@Sessions@@SAPAU12@XZ
// FUNCTION: SHH360 0x82aad780 ??1?$TScriptDefTemplate@UISilentHillJournalTrigger@@@@UAA@XZ
// FUNCTION: SHH360 0x82aad848 ?GetRTTIName@ISilentHillJournalTrigger@@SAPBDXZ
// FUNCTION: SHH360 0x82aad870 ??1ISilentHillJournalTrigger@@UAA@XZ
// FUNCTION: SHH360 0x82aad900 ?XML_GetName@TSilentHillJournalEntry@@SAPBDXZ
// FUNCTION: SHH360 0x82aad970 ??1?$TScriptDefTemplate@UISilentHillJournalManager@@@@UAA@XZ
// FUNCTION: SHH360 0x82aada30 ?GetRTTIName@ISilentHillJournalManager@@SAPBDXZ
// FUNCTION: SHH360 0x82aada58 ??1ISilentHillJournalManager@@UAA@XZ
// FUNCTION: SHH360 0x82aadb38 ??1?$TScriptDefTemplate@UISilentHillTriggerJournalScreen@@@@UAA@XZ
// FUNCTION: SHH360 0x82aadbe8 ?GetRTTIName@ISilentHillTriggerJournalScreen@@SAPBDXZ
// FUNCTION: SHH360 0x82aadc10 ??1ISilentHillTriggerJournalScreen@@UAA@XZ
// FUNCTION: SHH360 0x82aadc48 ??0?$TScriptDefTemplate@UISilentHillJournalTrigger@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82aade80 ??0?$TScriptDefTemplate@UISilentHillJournalManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82aae0b8 ??0?$TScriptDefTemplate@UISilentHillTriggerJournalScreen@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82aae440 ?Length@?$TArray@UTSilentHillJournalEntry@@@@QBAHXZ
// FUNCTION: SHH360 0x82aae448 ?Begin@?$TArray@UTSilentHillJournalEntry@@@@QAAPAUTSilentHillJournalEntry@@XZ
// FUNCTION: SHH360 0x82aae450 ?Begin@?$TArray@UTSilentHillJournalEntry@@@@QBAPBUTSilentHillJournalEntry@@XZ
// FUNCTION: SHH360 0x82aae458 ?End@?$TArray@UTSilentHillJournalEntry@@@@QAAPAUTSilentHillJournalEntry@@XZ
// FUNCTION: SHH360 0x82aae478 ?End@?$TArray@UTSilentHillJournalEntry@@@@QBAPBUTSilentHillJournalEntry@@XZ
// FUNCTION: SHH360 0x82aae718 ??0TSilentHillJournalEntry@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82aae810 ?IsPtrType@?$type_utils@UTSilentHillJournalEntry@@@@SA_NXZ
// FUNCTION: SHH360 0x82aae818 ?IsInGlobalHeap@?$type_utils@UTSilentHillJournalEntry@@@@SA_NABUTSilentHillJournalEntry@@@Z
// FUNCTION: SHH360 0x82aae820 ??_GTSilentHillJournalEntry@@QAAPAXI@Z
// FUNCTION: SHH360 0x82aae880 ?Back@?$TArray@UTSilentHillJournalEntry@@@@QAAAAUTSilentHillJournalEntry@@XZ
// FUNCTION: SHH360 0x82aae8c0 ??$Serialize@UTSilentHillJournalDatabase@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillJournalDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82aae8d8 ??$placement_new@UTSilentHillJournalEntry@@U1@@@YAPAUTSilentHillJournalEntry@@PAXABU0@@Z
// FUNCTION: SHH360 0x82aae948 ??$Deserialize@UTSilentHillJournalDatabase@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillJournalDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82aae960 ??$Deserialize@UTSilentHillJournalDatabase@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillJournalDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82aae978 ??$Deserialize@UTSilentHillJournalDatabase@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillJournalDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82aae990 ?GetRTTI@ISilentHillJournalTrigger@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82aaeac8 ?GetRTTI@ISilentHillJournalManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82aaec00 ?GetRTTI@ISilentHillTriggerJournalScreen@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82aaeee0 ??A?$TArray@UTSilentHillJournalEntry@@@@QAAAAUTSilentHillJournalEntry@@H@Z
// FUNCTION: SHH360 0x82aaeee8 ??A?$TArray@UTSilentHillJournalEntry@@@@QBAABUTSilentHillJournalEntry@@H@Z
// FUNCTION: SHH360 0x82aaeef0 ??$DestroyOpt@PAUTSilentHillJournalEntry@@@detail@opt@@YAXPAUTSilentHillJournalEntry@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82aaef48 ??$UninitializedCopyOpt@PAUTSilentHillJournalEntry@@PAU1@@detail@opt@@YAXPAUTSilentHillJournalEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82aaf578 ??$Move@PAUTSilentHillJournalEntry@@PAU1@@opt@@YAXPAUTSilentHillJournalEntry@@00@Z
// FUNCTION: SHH360 0x82aafcb0 ?XML_GetName@TSilentHillJournalDatabase@@SAPBDXZ
// FUNCTION: SHH360 0x82aafcd0 ??1TSilentHillJournalDatabase@@QAA@XZ
// FUNCTION: SHH360 0x82aafcd8 ?Reserve@?$TArray@UTSilentHillJournalEntry@@@@QAAXH@Z
// FUNCTION: SHH360 0x82aafd98 ??_GTSilentHillJournalDatabase@@QAAPAXI@Z
// FUNCTION: SHH360 0x82ab00c8 ?AddAndGet@?$TArray@UTSilentHillJournalEntry@@@@QAAAAUTSilentHillJournalEntry@@ABU2@@Z
// FUNCTION: SHH360 0x82ab0408 ??$XML_SerializationDelegate@UTSilentHillJournalEntry@@@@YAXAAUTSilentHillJournalEntry@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82ab0948 ??$XML_ElementList@UTSilentHillJournalEntry@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillJournalEntry@@@@H@Z
// FUNCTION: SHH360 0x82ab0b30 ??$Serialize@UTSilentHillJournalDatabase@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillJournalDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82ab0c38 ??$Serialize@UTSilentHillJournalDatabase@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillJournalDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82ab0c58 ??$Deserialize@UTSilentHillJournalDatabase@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillJournalDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82aad650 static ValidateName

// FUNCTION: SHH360 0x83196b38 static ??__E__s_ISilentHillJournalTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83196ba8 static ??__E__s_ISilentHillJournalManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83196c18 static ??__E__s_ISilentHillTriggerJournalScreenScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0540 static ??__F__s_ISilentHillJournalTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0550 static ??__F__s_ISilentHillJournalManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0560 static ??__F__s_ISilentHillTriggerJournalScreenScriptDef@@YAXXZ
