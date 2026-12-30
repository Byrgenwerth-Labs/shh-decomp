#include <stdio.h>
#include "SHV_IPersistentData.h"
#include "../../Slayer/Standard/StdAssert.h"
#include "../../Slayer/Standard/StdArchive.h"
#include "../../Slayer/Standard/StdMem_Helper.h"
#include "../../Slayer/Standard/StdString.h"
#include "../../SrcCore/GCore/GObjects/IObject.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "../../SrcCore/GCore/IInstancePtrGOInterface.h"
#include "../../Slayer/Standard/StdFile.h"
#include "../../Slayer/Standard/StdFileHandle.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "SHV_IAlex.h"
#include "SHV_TFlashlight.h"
#include "SHV_ObjectiveSystem.h"
#include "SHV_JournalSystem.h"
#include "SHV_MapSystem.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "SHV_IRadio.h"
#include "SHV_ControllerRemap.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
// include: c:\slayer\PC\Slayer\StdOS
INSTANCE_IMPLEMENT(ISilentHillPersistentData, IEntity) // FUNCTION: SHH 0x10e2f110 // FUNCTION: SHH 0x10e2f120 // FUNCTION: SHH 0x10e2f130 // FUNCTION: SHH 0x10e2f140 // FUNCTION: SHH 0x10e2f150 // FUNCTION: SHH360 0x82b2c838 // FUNCTION: SHH360 0x82b2c848 // FUNCTION: SHH360 0x82b2c858 // FUNCTION: SHH360 0x82b2c860 // FUNCTION: SHH360 0x82b2c870

TSilentHillPersistentDataManager* TSilentHillPersistentDataManager::s_pInstance;
#ifdef _XBOX
enum { PERSISTENT_DATA_LEVEL_SIZE = 0x1C00, PERSISTENT_DATA_SIZE = 0x21C00 };
#else
enum { PERSISTENT_DATA_LEVEL_SIZE = 0x7800, PERSISTENT_DATA_SIZE = 0xA5000 };
unsigned char* TSilentHillPersistentDataManager::s_staticPersistentData;
#endif

ISilentHillPersistentData::ISilentHillPersistentData() // FUNCTION: SHH 0x10e2f190 // FUNCTION: SHH360 0x82b2e378
{
}

void ISilentHillPersistentData::Prop_Serialize() // FUNCTION: SHH 0x10e2f1f0 // FUNCTION: SHH360 0x82b2ea00
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtrList<IObject>("Persistent Object List", m_dPersistentDataList, 0x200, 0)->SetHelpText("The list of objects which have data to persist");
}

void ISilentHillPersistentData::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e2f240 // FUNCTION: SHH360 0x82b2e6d8
{
	IEntity::SlayEd_QueryDrawInfo(dList);

	for (int i = 0; i < m_dPersistentDataList.Length(); i++)
		dList.Add(new TInstRenderDataLink(this, m_dPersistentDataList.At(i), TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
}

void ISilentHillPersistentData::SerializePersistentDataList(TArchive& aArchive) // FUNCTION: SHH 0x10e2f3e0 // FUNCTION: SHH360 0x82b2dab8
{
	for (int i = 0; i < m_dPersistentDataList.Length(); i++)
	{
		IObject* pObject = m_dPersistentDataList.At(i);
		if (pObject)
		{
			pObject->SerializePersistentData(aArchive);
		}
	}
}

void TSilentHillPersistentDataManager::CreateInstance() // FUNCTION: SHH 0x10e2f460 // FUNCTION: SHH360 0x82b2db88
{
	s_pInstance = new TSilentHillPersistentDataManager();
#ifndef _XBOX
	if (s_staticPersistentData == 0)
	{
		s_staticPersistentData = new unsigned char[PERSISTENT_DATA_SIZE];
	}
#endif
}

void TSilentHillPersistentDataManager::DestroyInstance() // FUNCTION: SHH 0x10e2f510 // FUNCTION: SHH360 0x82b2dbf0
{
	delete s_pInstance;
	s_pInstance = 0;
}

TSilentHillPersistentDataManager* TSilentHillPersistentDataManager::GetInstance() // FUNCTION: SHH 0x10e2f570 // FUNCTION: SHH360 0x82b2c8a0
{
	return s_pInstance;
}

TSilentHillPersistentDataManager::TSilentHillPersistentDataManager() // FUNCTION: SHH 0x10e2f580 // FUNCTION: SHH360 0x82b2d338
{
	m_bDataLoaded = false;
#ifndef _XBOX
	unk175 = false;
#endif
	m_dataSize = PERSISTENT_DATA_SIZE;
	m_persistentData = new unsigned char[m_dataSize];
	MemSet(m_persistentData, 0, m_dataSize);
}

TSilentHillPersistentDataManager::~TSilentHillPersistentDataManager() // FUNCTION: SHH 0x10e2f610 // FUNCTION: SHH360 0x82b2c8b0
{
	delete[] m_persistentData;
#ifndef _XBOX
	m_persistentData = 0;
#endif
}

void TSilentHillPersistentDataManager::SaveCheckpoint() // FUNCTION: SHH 0x10e2f650 // FUNCTION: SHH360 0x82b2ea50
{
	UpdatePlayerInventoryString();
	GatherPersistentData();
}

void TSilentHillPersistentDataManager::ClearCheckpoint() // FUNCTION: SHH 0x10e2f670 // FUNCTION: SHH360 0x82b2c8b8
{
	TVariableSystem::GetInstance()->ReloadVariableDefinitions(0);
	IStandard->base.pIF->pStaticParams->savedPickups = "";
	IStandard->base.pIF->pStaticParams->equippedPickup = "";
	IStandard->base.pIF->pStaticParams->playerHealth = 0.0f;
#ifndef _XBOX
	IAlex::m_sCostumeIndex = 0;
	TFlashlight::m_bOn = false;
#endif
}

void TSilentHillPersistentDataManager::CopySaveGameDataIntoPersistentData(const unsigned char* pData) // FUNCTION: SHH 0x10e2f6f0 // FUNCTION: SHH360 0x82b2c980
{
	MemCpy(m_persistentData, pData, PERSISTENT_DATA_SIZE);
	m_bDataLoaded = true;
}

void TSilentHillPersistentDataManager::ReadInData() // FUNCTION: SHH 0x10e2f730 // FUNCTION: SHH360 0x82b2d3a8
{
	if (IStandard->base.pIF->pStaticParams->loadPersistentData)
	{
		if (Temp_ReadDataFile())
			m_bDataLoaded = true;
	}
	else
	{
		Temp_ClearDataFile();
	}
}

void TSilentHillPersistentDataManager::WriteOutData() // FUNCTION: SHH 0x10e2f780 // FUNCTION: SHH360 0x82b2d420
{
	IStandard->base.pIF->pStaticParams->loadPersistentData = true;
	Temp_WriteDataFile();
}
#include "SHV_TSilentHillLoadSaveInterface.h"
#include "../../SrcCore/GCore/ICinematicLoader.h"
#include "../../SrcCore/GCore/GObjects/WpnComAmmo.h"
#include "../../SrcCore/GCore/GObjects/CharacterInventory.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#undef GetObject
#include "../../SrcCore/GCore/GObjects/GO.h"



void TSilentHillPersistentDataManager::GatherPersistentData() // FUNCTION: SHH 0x10e2f7b0 // FUNCTION: SHH360 0x82b2e868
{
#ifdef _XBOX
	if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 3 || IStandard->base.pIF->pStaticParams->SpecialDemoMode == 4)
		return;
#endif

	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);


	TArchiveWriteFile archive(fileHandle, false);
	SerializeAllData(archive);

	unsigned int archiveLength = fileHandle->m_dMemoryFile.Length();



#ifdef _XBOX // The two builds record different source lines for this assertion.
	ASSERTMSG(archiveLength <= m_dataSize, TString("Serialization data does not fit in Persistent Data, need to increase size."));
#else
	ASSERTMSG(archiveLength <= m_dataSize, TString("Serialization data does not fit in Persistent Data, need to increase size."));
#endif
	MemCpy(m_persistentData, StdFile::MemoryFileQueryData(fileHandle), archiveLength);
	StdFile::MemoryFileClose(fileHandle);
}

void TSilentHillPersistentDataManager::GatherSettings() // FUNCTION: SHH 0x10e2f950 // FUNCTION: SHH360 0x82b2dc48 // The size assertion uses line 201 on Xbox and 195 on PC.
{
#ifdef _XBOX
	if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 3 || IStandard->base.pIF->pStaticParams->SpecialDemoMode == 4) return;
#endif
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);
	TArchiveWriteFile archive(fileHandle, false);
#ifndef _XBOX
	SerializeSettings(archive);
	unsigned int archiveLength = fileHandle->m_dMemoryFile.Length();
	ASSERTMSG(archiveLength <= m_dataSize, TString("Serialization data does not fit in Persistent Data, need to increase size."));
#else
	SerializeSettings(archive);


	unsigned int archiveLength = fileHandle->m_dMemoryFile.Length();
	ASSERTMSG(archiveLength <= m_dataSize, TString("Serialization data does not fit in Persistent Data, need to increase size."));
#endif
	MemCpy(m_persistentData, StdFile::MemoryFileQueryData(fileHandle), archiveLength);
	StdFile::MemoryFileClose(fileHandle);
}

void TSilentHillPersistentDataManager::DistributePersistentData() // FUNCTION: SHH 0x10e2faf0 // FUNCTION: SHH360 0x82b2e970
{
	if (!m_bDataLoaded)
	{
		GatherPersistentData();
		return;
	}

	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, m_persistentData, m_dataSize);
	TArchiveReadFile archive(fileHandle, false);
	SerializeAllData(archive);
	StdFile::MemoryFileClose(fileHandle);
}

void TSilentHillPersistentDataManager::SerializeAllData(TArchive& archive) // FUNCTION: SHH 0x10e2fbb0 // FUNCTION: SHH360 0x82b2e508
{
	SerializeSettings(archive);
	SerializeRelevantParams(archive);
	SerializePlayerInventory(archive);
	SerializePersistentSingletons(archive);
	SerializeVariableSystem(archive);
	SerializeLevelData(archive);
}

void TSilentHillPersistentDataManager::SerializeSettings(TArchive& archive) // FUNCTION: SHH 0x10e2fc10 // FUNCTION: SHH360 0x82b2d440
{
#ifdef _XBOX
	archive << IStandard->base.pIF->pDynamicParams->soundVolumeFX;
	archive << IStandard->base.pIF->pDynamicParams->soundVolumeMusic;
	archive << IStandard->base.pIF->pDynamicParams->soundVolumeVoice;
	archive << IStandard->base.pIF->pDynamicParams->subTitles;
	archive << IStandard->base.pIF->pDynamicParams->rumble;
	archive << IStandard->base.pIF->pDynamicParams->nDifficultyLevel;
	archive << IStandard->base.pIF->pDynamicParams->cameraInvertFirstVert;
	archive << IStandard->base.pIF->pDynamicParams->gamma;
#endif
	archive << ISilentHillRadio::s_globalRadioVolume;
	static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->SerializePersistentData(archive);

	char loadingScreenTipString[20];
	if (archive.IsReading())
	{
		for (int i = 0; i < 20; i++)
			archive << loadingScreenTipString[i];

		IStandard->base.pIF->pStaticParams->strLoadingScreenTip = TString(loadingScreenTipString);
	}
	else
	{
		StrCpy(loadingScreenTipString, IStandard->base.pIF->pStaticParams->strLoadingScreenTip.GetBufPtr());

		for (int i = 0; i < 20; i++)
			archive << loadingScreenTipString[i];
	}
}

void TSilentHillPersistentDataManager::SerializeRelevantParams(TArchive& archive) // FUNCTION: SHH 0x10e2fd50 // FUNCTION: SHH360 0x82b2c9c0
{
	archive << ISilentHillRadio::s_bToggledOn;
	archive << TFlashlight::m_bOn;
	archive << IAlex::m_sCostumeIndex;
#ifndef _XBOX
	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());
	ASSERT(pAlex);

	TString mapName;
	TGO::Map_QueryName(mapName);
	if (StrICmp(*mapName, "M01_Nightmare") == 0 || StrICmp(*mapName, "shell") == 0)
		pAlex->unk2379 = true;
	else
		pAlex->unk2379 = false;

	if (pAlex->unk2379 || !pAlex->unk2378)
	{
		pAlex->unk237A = false;
		pAlex->unk237B = false;
	}
	else if (!archive.IsReading())
	{
		if (static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->IsPartOn(pAlex, TIDStringLiteral("FlashLight:FlashLight")))
			pAlex->unk237B = true;
		if (static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->IsPartOn(pAlex, TIDStringLiteral("WalkieTalkie_01:polySurface8")))
			pAlex->unk237A = true;
	}

	archive << pAlex->unk237A;
	archive << pAlex->unk237B;

	if (StrIStr(*mapName, "M15"))
	{
		pAlex->unk237B = false;
		TFlashlight::m_bOn = false;
	}
#endif
	Sessions::TSilentHillLoadSaveInterface::Serialize(archive);

	archive << IStandard->base.pIF->pStaticParams->playerHealth;

	char szFixedVarSpace[32];
	MemSet(szFixedVarSpace, 0, sizeof(szFixedVarSpace));
	if (archive.IsReading())
	{
		archive.Serialize(szFixedVarSpace, sizeof(szFixedVarSpace));
		IStandard->base.pIF->pStaticParams->equippedPickup = TString(szFixedVarSpace);
	}
	else
	{
		StrCpy(szFixedVarSpace, *IStandard->base.pIF->pStaticParams->equippedPickup);
		archive.Serialize(szFixedVarSpace, sizeof(szFixedVarSpace));
	}

	int versionMajor = IStandard->base.pIF->pStaticParams->version_major;
	int versionMinor = IStandard->base.pIF->pStaticParams->version_minor;
	archive << versionMinor;
	archive << versionMajor;

#ifdef _XBOX
	if (versionMajor != IStandard->base.pIF->pStaticParams->version_major)
		Abort(TErrorString("Save game build version doesn't match current build version.  Delete your old save game file."));
	if (versionMinor != IStandard->base.pIF->pStaticParams->version_minor)
		Abort(TErrorString("Save game build version doesn't match current build version.  Delete your old save game file."));
#else
	if (versionMajor != IStandard->base.pIF->pStaticParams->version_major)
		Abort(TErrorString("Save game build version (%d.%d) doesn't match current build version (%d.%d).  Delete your old save game file.", versionMajor, versionMinor, IStandard->base.pIF->pStaticParams->version_major, IStandard->base.pIF->pStaticParams->version_minor));
	if (versionMinor != IStandard->base.pIF->pStaticParams->version_minor)
		Abort(TErrorString("Save game build version (%d.%d) doesn't match current build version (%d.%d).  Delete your old save game file.", versionMajor, versionMinor, IStandard->base.pIF->pStaticParams->version_major, IStandard->base.pIF->pStaticParams->version_minor));
#endif
}



enum { MAX_INVENTORY_STRING_LENGTH = 2048 };
enum { MAX_VARIABLESYSTEM_STRING_LENGTH = 4096 };

void TSilentHillPersistentDataManager::SerializePlayerInventory(TArchive& archive) // FUNCTION: SHH 0x10e30270 // STUB: SHH360 0x82b2d690
{
	char inventoryString[MAX_INVENTORY_STRING_LENGTH];

	if (archive.IsReading())
	{
		for (int i = 0; i < MAX_INVENTORY_STRING_LENGTH; i++)
			archive << inventoryString[i];

		IStandard->base.pIF->pStaticParams->savedPickups = TString(inventoryString);
	}
	else
	{

		ASSERT(IStandard->base.pIF->pStaticParams->savedPickups.Length() <= MAX_INVENTORY_STRING_LENGTH);

		StrCpy(inventoryString, IStandard->base.pIF->pStaticParams->savedPickups.GetBufPtr());

		for (int i = 0; i < MAX_INVENTORY_STRING_LENGTH; i++)
			archive << inventoryString[i];
	}
}

void TSilentHillPersistentDataManager::SerializePersistentSingletons(TArchive& archive) // FUNCTION: SHH 0x10e30420 // FUNCTION: SHH360 0x82b2cc48
{
	static_cast<ISilentHillObjectiveManager*>(ISilentHillObjectiveManager::GetSingleton())->SerializePersistentData(archive);
	static_cast<ISilentHillJournalManager*>(ISilentHillJournalManager::GetSingleton())->SerializePersistentData(archive);
	static_cast<ISilentHillMapManager*>(ISilentHillMapManager::GetSingleton())->SerializePersistentData(archive);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->SerializePersistentData(archive);
}

void TSilentHillPersistentDataManager::SerializeVariableSystem(TArchive& archive) // FUNCTION: SHH 0x10e304b0 // STUB: SHH360 0x82b2ccd8
{
	TString variableString;
	char szFixedVarSpace[MAX_VARIABLESYSTEM_STRING_LENGTH];



	MemSet(szFixedVarSpace, 0, MAX_VARIABLESYSTEM_STRING_LENGTH);

	if (archive.IsReading())
	{
		archive.Serialize(szFixedVarSpace, MAX_VARIABLESYSTEM_STRING_LENGTH);
		TVariableSystem::GetInstance()->LoadVariablesFromRelaunch(TString(szFixedVarSpace));
	}
	else
	{
		TVariableSystem::GetInstance()->SaveVariablesForRelaunch(variableString);
		ASSERTMSG(variableString.Length() < MAX_VARIABLESYSTEM_STRING_LENGTH, TErrorString("VariableSystem save data is too big!"));
		StrCpy(szFixedVarSpace, variableString.GetBufPtr());
		archive.Serialize(szFixedVarSpace, MAX_VARIABLESYSTEM_STRING_LENGTH);
	}
}

void TSilentHillPersistentDataManager::SerializeLevelData(TArchive& archive) // FUNCTION: SHH 0x10e30660 // STUB: SHH360 0x82b2dd50
{
	TString fullLevelName;
	if (!TGO::Map_QueryName(fullLevelName) || fullLevelName.IsEmpty())
		return;
	if (StrICmp(*fullLevelName, "shell") == 0)
		return;
	if (StrICmp(*fullLevelName, "m09_050b_lake") == 0)
		return;
	if (StrICmp(*fullLevelName, "m15_010_010") == 0)
		return;
	else if (StrICmp(*fullLevelName, "m15_020") == 0)
		return;
	else if (StrICmp(*fullLevelName, "m15_030_010") == 0)
		return;
	else if (StrICmp(*fullLevelName, "m15_040") == 0)
		return;
	else if (StrICmp(*fullLevelName, "m15_045_010") == 0)
		return;
	else if (StrICmp(*fullLevelName, "m15_060") == 0)
		return;

	int levelIndex = m_levelList.GetIndex(fullLevelName);
	if (!archive.IsReading() && levelIndex == -1)
		m_levelList.AddLevel(fullLevelName);

	m_levelList.Serialize(archive);
	levelIndex = m_levelList.GetIndex(fullLevelName);
	if (levelIndex == -1)
		return;

	int levelArchivePosition = archive.Pos() + levelIndex * PERSISTENT_DATA_LEVEL_SIZE;
	if (!archive.IsReading())
	{

































		ASSERTMSG(levelArchivePosition + PERSISTENT_DATA_LEVEL_SIZE < PERSISTENT_DATA_SIZE, "Level will write beyond persistent data buffer! Increase PERSISTENT_DATA_SIZE! levelArchivePosition %d");

		const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, m_persistentData, m_dataSize);
		TArchiveReadFile readArchive(fileHandle, false);
		readArchive.SeekPosition(archive.Pos());
		while (archive.Pos() < levelArchivePosition)
		{
			unsigned char temp;
			readArchive << temp;
			archive << temp;
		}
		StdFile::MemoryFileClose(fileHandle);
	}

	archive.SeekPosition(levelArchivePosition);




	ASSERTMSG(archive.Pos() == levelArchivePosition, "archive.Pos() %d levelArchivePosition %d");

	TArray<IObject*> dPersistentDataList;
	TGO::List_GetNearObject(dPersistentDataList, TProximity(), ISilentHillPersistentData::GetClassScriptDef(), true, -1, false);
	for (int i = 0; i < dPersistentDataList.Length(); i++)
	{
		ISilentHillPersistentData* pData = rtti_cast<ISilentHillPersistentData>(dPersistentDataList[i]);
		if (!pData)
			continue;
		pData->SerializePersistentDataList(archive);
	}

	static_cast<ICinematicLoader*>(ICinematicLoader::GetSingleton())->SerializePersistentData(archive);

	Log(TString("Using %d bytes for persistent level data.", archive.Pos() - levelArchivePosition));






	ASSERTMSG(archive.Pos() < levelArchivePosition + PERSISTENT_DATA_LEVEL_SIZE, "archive.Pos() %d levelArchivePosition %d");
}

void TSilentHillPersistentDataManager::UpdatePlayerInventoryString() // FUNCTION: SHH 0x10e30e50 // FUNCTION: SHH360 0x82b2e150
{
	TString fullLevelName;
	TGO::Map_QueryName(fullLevelName);
	if (StrICmp(*fullLevelName, "shell") == 0)
		return;

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer)
	{
		IStandard->base.pIF->pStaticParams->playerHealth = TGO::GetPlayer()->m_health.current;

		TCharacterInventory* pInventory = pPlayer->Inventory();
		if (pInventory)
		{
			TString PickupsString;
			const TArray<IPickup*>& dItems = pInventory->Items();
			for (int i = 0, nItems = dItems.Length(); i < nItems; i++)
			{
				int ammoInClip = 0;
				int unloadedAmmo = 0;
				int maxClipAmmo = 0;
				IWeapon* pWeapon = rtti_cast<IWeapon>(dItems[i]);
				if (pWeapon && pWeapon->Weapon_HasRangedComponent())
				{
					TArray<TWeaponComponentBase*> dComponentList;
					pWeapon->GetComponents("Ammo", dComponentList);
					if (dComponentList.Length() > 0)
					{
						TWeaponComponentAmmo* pAmmo = (TWeaponComponentAmmo*)dComponentList[0];
						ammoInClip = pAmmo->GetCurrentAmmoInClip();
						unloadedAmmo = pAmmo->GetUnloadedAmmo();
						maxClipAmmo = pAmmo->GetAmmoPerClip();
					}
				}
				PickupsString.Append(TString("%s:%d:%d:%d,", dItems[i]->GetName(), ammoInClip, unloadedAmmo, maxClipAmmo));
			}

			IStandard->base.pIF->pStaticParams->savedPickups = PickupsString;

			if (pInventory->HeldItem())
			{
				IStandard->base.pIF->pStaticParams->equippedPickup = pInventory->HeldItem()->GetName();
			}
			else if (pInventory->GetLastHeld())
			{
				IPickup* pLastHeld = rtti_cast<IPickup>(TGO::GetObject(pInventory->GetLastHeld(), false));
				if (pLastHeld)
					IStandard->base.pIF->pStaticParams->equippedPickup = pLastHeld->GetName();
			}
		}
	}
}

void TSilentHillPersistentDataManager::Temp_ClearDataFile() // FUNCTION: SHH 0x10e311a0 // FUNCTION: SHH360 0x82b2ce28
{
#ifdef _XBOX
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, "persistentData.per", false);
	if (!fileHandle)
	{
		fileHandle = StdFile::Open(ReadAccess, "e:\\persistentData.per", false);
		if (fileHandle)
		{
			StdFile::Close(fileHandle);
			StdFile::Delete("e:\\persistentData.per");
			return;
		}
	}
	else
	{
		StdFile::Close(fileHandle);
	}

	StdFile::Delete("persistentData.per"); // Also attempted when neither path opened.
#else
	// The PC build keeps the persistent data in memory, so the file is never deleted.
	if (true)
		return;

	StdFile::Delete("persistentData.per");
#endif
}

bool TSilentHillPersistentDataManager::Temp_ReadDataFile() // FUNCTION: SHH 0x10e311d0 // FUNCTION: SHH360 0x82b2cea8
{
#ifdef _XBOX
	if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 3 || IStandard->base.pIF->pStaticParams->SpecialDemoMode == 4)
		return false;
#endif
	bool bLoaded = false;
#ifndef _XBOX
	// The PC build keeps the persistent data in a static buffer rather than a file.
	MemCpy(m_persistentData, s_staticPersistentData, m_dataSize);
	bLoaded = true;

	if (!bLoaded)
#endif
	{
		const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, "persistentData.per", true);
#ifdef _XBOX
		if (!fileHandle)
			fileHandle = StdFile::Open(ReadAccess, "e:\\persistentData.per", false);
#endif
		if (fileHandle)
		{
			if (StdFile::Serialize(fileHandle, m_dataSize, m_persistentData) == 0)
				bLoaded = true;
			StdFile::Close(fileHandle);
		}
	}

	if (!bLoaded)
		Warning(WARNING_Programming, TString("SAVE DATA was not loaded!"));

	return bLoaded;
}

void TSilentHillPersistentDataManager::Temp_WriteDataFile() // FUNCTION: SHH 0x10e31320 // FUNCTION: SHH360 0x82b2cfb8
{
#ifdef _XBOX
	if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 3 || IStandard->base.pIF->pStaticParams->SpecialDemoMode == 4)
		return;
#else
	bool bSaved = false;

	// The PC build keeps the persistent data in a static buffer rather than a file.
	MemCpy(s_staticPersistentData, m_persistentData, m_dataSize);
	bSaved = true;

	if (!bSaved)
#endif
	{
		const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, "persistentData.per", true);
#ifdef _XBOX
		if (!fileHandle)
			fileHandle = StdFile::Open(CreateAccess, "e:\\persistentData.per", false);
#endif
		if (fileHandle)
		{
			StdFile::Serialize(fileHandle, m_dataSize, m_persistentData);
			StdFile::Close(fileHandle);
		}
	}
}

TLevelData::TLevelData() // FUNCTION: SHH 0x10e313b0 // FUNCTION: SHH360 0x82b2d068
{
}

TLevelData::TLevelData(const TString& levelName) // FUNCTION: SHH 0x10e313c0 // FUNCTION: SHH360 0x82b2d7d0
{
	TString modifiedLevelName(levelName);

	if (modifiedLevelName.Length() >= 20)
	{
		modifiedLevelName = modifiedLevelName.Mid(0, 19);
	}
	StrCpy(m_levelName, *modifiedLevelName);
}

bool TLevelData::IsLevel(const TString& levelName) // FUNCTION: SHH 0x10e31470 // FUNCTION: SHH360 0x82b2d850
{
#ifdef _XBOX
	TString modifiedLevelName(levelName);
	if (modifiedLevelName.Length() >= 20)
	{
		modifiedLevelName = modifiedLevelName.Mid(0, 19);
	}
	return StrICmp(m_levelName, *modifiedLevelName) == 0;
#else
	return StrNICmp(m_levelName, *levelName, sizeof(m_levelName)) == 0;
#endif
}

void TLevelData::Serialize(TArchive& archive) // FUNCTION: SHH 0x10e314a0 // FUNCTION: SHH360 0x82b2d070
{
#ifdef _XBOX
	for (int i = 0; i < 20; ++i)
	{
		archive << m_levelName[i];
	}
#else
	unsigned int offset = archive.Pos();

	archive.Serialize(m_levelName, sizeof(m_levelName));
	if (archive.IsReading())
	{
		printf("Read level name at offset 0x%x as '%s'", offset, m_levelName);
	}
#endif
}

TLevelList::TLevelList() // FUNCTION: SHH 0x10e31500 // FUNCTION: SHH360 0x82b2d0b8
{
	nextLevelData = 0;
}

int TLevelList::GetIndex(const TString& levelName) // FUNCTION: SHH 0x10e31550 // FUNCTION: SHH360 0x82b2d8e0
{
	for (int i = 0; i < MAX_SILENT_HILL_LEVELS; i++)
	{
		if (dLevelData[i].IsLevel(levelName))
		{
			return i;
		}
	}
	return -1;
}







void TLevelList::AddLevel(const TString& levelName) // FUNCTION: SHH 0x10e315a0 // STUB: SHH360 0x82b2d990
{
	dLevelData[nextLevelData] = TLevelData(levelName);
	nextLevelData++;
	ASSERT(nextLevelData < MAX_SILENT_HILL_LEVELS);
}

void TLevelList::Serialize(TArchive& archive) // FUNCTION: SHH 0x10e31630 // FUNCTION: SHH360 0x82b2d0c8
{
	archive << nextLevelData;
	for (int i = 0; i < MAX_SILENT_HILL_LEVELS; i++)
	{
		dLevelData[i].Serialize(archive);
	}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10e32100 ??_EISilentHillPersistentData@@UAEPAXI@Z // FUNCTION: SHH360 0x82b2e678
// FUNCTION: SHH 0x10e32550 ??_E?$TScriptDefTemplate@UISilentHillPersistentData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b2d258

// FUNCTION: SHH 0x10e32200 ?CreateInstance@?$TScriptDefTemplate@UISilentHillPersistentData@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b2d180
template IInstance* TScriptDefTemplate<ISilentHillPersistentData>::CreateInstance();
// FUNCTION: SHH 0x10e32380 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillPersistentData@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b2da10
template TTypeInfoPrim TScriptDefTemplate<ISilentHillPersistentData>::GetTypeInfo();
// FUNCTION: SHH 0x10e323b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillPersistentData@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b2e580
template IInstance* TScriptDefTemplate<ISilentHillPersistentData>::CreateDefaultInstance();

#include "StdRTTI.h"

// FUNCTION: SHH 0x10e32190 ??$rtti_cast@UISilentHillPersistentData@@@@YAPAUISilentHillPersistentData@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82b2da48
template ISilentHillPersistentData* rtti_cast<ISilentHillPersistentData>(TRTTI*);

// FUNCTION: SHH360 0x82b2c820 ?GetRTTIName@ISilentHillPersistentData@@SAPBDXZ
// FUNCTION: SHH360 0x82b2c830 ??1?$TScriptDefTemplate@UISilentHillPersistentData@@@@UAA@XZ
// FUNCTION: SHH360 0x82b2d138 ??0?$TScriptDefTemplate@UISilentHillPersistentData@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b2d2a8 ?GetRTTI@ISilentHillPersistentData@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x831977a8 static ??__E__s_ISilentHillPersistentDataScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0858 static ??__F__s_ISilentHillPersistentDataScriptDef@@YAXXZ

// FUNCTION: SHH360 0x82b2d2e0 ??_GTSilentHillPersistentDataManager@@QAAPAXI@Z
