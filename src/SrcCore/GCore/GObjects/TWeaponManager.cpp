#include "TWeaponManager.h"
#include "IWeapon.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdAssert.h"
// GLOBAL: SHH 0x11a9845c
TWeaponManager* TWeaponManager::m_instance;
#include "StdSimple.h"
#include "StdMemory.h"
#include "StdFileName.h"
#include "StdIDString.hpp"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "XMLDataLoader.hpp"
#undef GetObject
#include "GO.h"
#include "WpnComMelee.h"
#include "../gameexec.h"
#include "../GameMapManager.h"
#include "ICharacter.h"
#include "CharacterInventory.h"





TWeaponManager::TWeaponManager() : m_precachedAll(false) // FUNCTION: SHH 0x1044ed80 // FUNCTION: SHH360 0x824afc98
{
}


TWeaponManager::TWeaponManager(const TWeaponManager& copyWpn) // FUNCTION: SHH 0x1044ee10 // FUNCTION: SHH360 0x824afd58
{
	// NOTE: Retail constructs fresh members and leaves m_precachedAll unset.
}

TWeaponManager::~TWeaponManager() // FUNCTION: SHH 0x1044ee90 // FUNCTION: SHH360 0x824afe18
{
}


void TWeaponManager::CreateInstance() // FUNCTION: SHH 0x1044ef10 // FUNCTION: SHH360 0x824afe68
{
	ASSERT(!m_instance);
	m_instance = new TWeaponManager;
}


TWeaponManager* TWeaponManager::GetInstance() // FUNCTION: SHH 0x1044efc0 // FUNCTION: SHH360 0x824ae7f8
{
	ASSERT(m_instance);
	return m_instance;
}


void TWeaponManager::DeleteInstance() // FUNCTION: SHH 0x1044f000 // FUNCTION: SHH360 0x824b01e0
{
	if (m_instance)
	{
		delete m_instance;
		m_instance = 0;
	}
}

void TWeaponManager::PreCache() // FUNCTION: SHH 0x1044f060 // FUNCTION: SHH360 0x824b34a0
{
	TFileName XMLFile("gameinfo\\weapons\\_PickupLoadRules.xml", LOWERCASE);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(XMLFile, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(XMLFile, RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(XMLFile, RESOURCETYPE_XML, 0);

	TString mapName;
	TGO::Map_QueryName(mapName);
	m_WeaponsFoundInDirScan.Clear();
	FindWeaponsToLoad(mapName.GetBufPtr(), m_WeaponsFoundInDirScan);


	for (int i = 0; i < m_WeaponsFoundInDirScan.Length(); i++)
	{
		m_WeaponsFoundInDirScan.At(i).Path_StripExt();
		IWeapon::PreCache(m_WeaponsFoundInDirScan.At(i));
	}
}


void TWeaponManager::PreCache(const char* weaponName) // FUNCTION: SHH 0x1044f1c0 // FUNCTION: SHH360 0x824ae848
{
	if (!weaponName)
		return;

	IWeapon::PreCache(weaponName);
}







void TWeaponManager::CleanupSingleton() // FUNCTION: SHH 0x1044f1f0 // FUNCTION: SHH360 0x824aff70
{
	m_CurrentLevelWeapons.Reset();
	m_WeaponsFoundInDirScan.Reset();
	m_CreatedWeapons.Reset();
}

bool TWeaponManager::Init() // FUNCTION: SHH 0x1044f220 // FUNCTION: SHH360 0x824b3660
{
	Mem_PushCategory("Weapon Manager", MEMORYGROUP_PROGRAMMING);

	if (TGO::RunningEditor())
		return true;

	m_CurrentLevelWeapons.Clear();

	m_CreatedWeapons.Clear();


	TString mapName;
	gGame->m_pManager_Map->Query_Name(mapName);
	if (m_WeaponsFoundInDirScan.IsEmpty())
		FindWeaponsToLoad(mapName.GetBufPtr(), m_WeaponsFoundInDirScan);

	if (!m_WeaponsFoundInDirScan.IsEmpty())
	{
		for (int i = 0; i < m_WeaponsFoundInDirScan.Length(); i++)
		{
			m_WeaponsFoundInDirScan[i].Path_StripExt();

			AddWeapon(*m_WeaponsFoundInDirScan[i], -1);
		}
	}



	TWeaponComponentMelee::s_bUseOldCollisionMethod = false;

	Mem_PopCategory("Weapon Manager");
	return true;
}


int TWeaponManager::AddWeapon(const char* weaponName, int atIndex) // FUNCTION: SHH 0x1044f390 // FUNCTION: SHH360 0x824b0a38
{
	TFileName PickUpLoadRules;
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryPath("_pickuploadrules", RESOURCETYPE_BINARY_XML, PickUpLoadRules))
	{
	}
	else if (IStandard->base.pIF->pRes->QueryPath("_pickuploadrules", RESOURCETYPE_XML, PickUpLoadRules))
	{
	}
	else
		return -1;

	TFileName file;
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryPath(weaponName, RESOURCETYPE_BINARY_XML, file))
	{
	}
	else if (IStandard->base.pIF->pRes->QueryPath(weaponName, RESOURCETYPE_XML, file))
	{
	}
	else
		return -1;

	if (!PickUpLoadRules.ComparePath(file))
		return -1;

	IWeapon* newWeapon = new IWeapon;
	newWeapon->m_fileName = weaponName;
	TString path("gameinfo\\weapons\\%s", weaponName);
	if (!TXMLDataLoader::XML_Deserialize("Weapon", *newWeapon, path, true))
		return -1;

	if (newWeapon->m_components.IsEmpty())
		return -1;

	TWeaponInfo uniqueWeapon;
	uniqueWeapon.m_fileName = weaponName;
	uniqueWeapon.m_name = newWeapon->m_name;
	uniqueWeapon.m_name.ToLower();
	uniqueWeapon.m_equipType = newWeapon->m_EquipType;

	for (int i = 0; i < newWeapon->m_components.Length(); ++i)
		delete newWeapon->m_components.At(i);

	newWeapon->m_components.Reset();
	newWeapon->m_animations.Reset();

	int idx = -1;
	if (atIndex == -1)
		idx = m_CurrentLevelWeapons.Add(uniqueWeapon);
	else
	{
		idx = atIndex;
		m_CurrentLevelWeapons.InsertAtIndex(atIndex, uniqueWeapon);
	}

	delete newWeapon;
	return idx;
}
























bool TWeaponManager::IsWeaponLoaded(const TString& WeaponName) // FUNCTION: SHH 0x1044f8a0 // FUNCTION: SHH360 0x824af0d8
{
	for (int i = 0; i < m_WeaponsFoundInDirScan.Length(); ++i)
	{
		if (StrICmp(*m_WeaponsFoundInDirScan[i], *WeaponName) == 0)
			return true;
	}
	return false;
}



IWeapon* TWeaponManager::GetWeaponClone(int idx) // FUNCTION: SHH 0x1044f910 // FUNCTION: SHH360 0x824b0258
{

	if (idx < 0 || idx >= m_CurrentLevelWeapons.Length())
	{
		Warning(WARNING_Programming, TString("Idx OUT OF RANGE in TWeaponManager"));
		return NULL;
	}


	IWeapon* pWeapon = rtti_cast<IWeapon>(TGO::Object_SpawnBegin(IWeapon::GetClassScriptDef()));
	pWeapon->m_fileName = m_CurrentLevelWeapons.At(idx).m_fileName;
	pWeapon->SetPickupID(idx);


	if (!TGO::Object_SpawnEnd(pWeapon, NULL, m4Identity, true))
	{
		return NULL;
	}







	m_CreatedWeapons.Add(pWeapon->GetID());

	return pWeapon;
}


int TWeaponManager::GetWeaponEquipType(int idx) // FUNCTION: SHH 0x1044fa80 // FUNCTION: SHH360 0x824af1b0
{
	if (idx == -1)
		return 0;

	if (idx < 0 || idx >= m_CurrentLevelWeapons.Length())
		return 0;

	return m_CurrentLevelWeapons[idx].m_equipType;
}





int TWeaponManager::GetWeaponIDAdd(const char* weaponName) // FUNCTION: SHH 0x1044fad0 // FUNCTION: SHH360 0x824b0d48
{

	if (StrLen(weaponName) == 0)
	{
		Warning(WARNING_Programming, TString("There was no name for the weapon ID lookup"));
		return -1;
	}


	TString wpnName(weaponName);
	wpnName.ToLower();

	for (int i = 0; i < m_CurrentLevelWeapons.Length(); i++)
	{
		if (wpnName == m_CurrentLevelWeapons[i].m_name)
			return i;
	}


	int wpn_id = AddWeapon(wpnName.GetBufPtr(), -1);
	if (wpn_id == -1)

		Log(TString("Couldn't find %s weapon. Weapon doesn't Exist?", wpnName.GetBufPtr()));

	return wpn_id;
}

TString TWeaponManager::GetWeaponName(int idx) // FUNCTION: SHH 0x1044fd20 // FUNCTION: SHH360 0x824af208
{
	TString unk1("");
	if (idx > -1 && idx < m_CurrentLevelWeapons.Length())
		unk1 = m_CurrentLevelWeapons.At(idx).m_name;
	return unk1;
}

TIDString TWeaponManager::GetWeaponNameTIDString(int idx) // FUNCTION: SHH 0x1044fdc0 // FUNCTION: SHH360 0x824af268
{
	TIDString unk1;
	if (idx > -1 && idx < m_CurrentLevelWeapons.Length())
		unk1 = TIDStringLiteral(m_CurrentLevelWeapons.At(idx).m_name.GetBufPtr());
	return unk1;
}

int TWeaponManager::GetWeaponID(const char* weaponName) // FUNCTION: SHH 0x1044fea0 // FUNCTION: SHH360 0x824af2d8
{

	if (StrLen(weaponName) == 0)
	{
		Warning(WARNING_Programming, TString("There was no name for the weapon ID lookup"));
		return -1;
	}


	TString wpnName(weaponName);
	wpnName.ToLower();
	for (int i = 0; i < m_CurrentLevelWeapons.Length(); i++)
	{
		if (wpnName == m_CurrentLevelWeapons[i].m_name)
			return i;
	}


	return -1;
}

int TWeaponManager::GetWeaponID(const TIDString& weaponName) // FUNCTION: SHH 0x10450050 // FUNCTION: SHH360 0x824af408
{

	if (weaponName.IsEmpty())
	{
		Warning(WARNING_Programming, TString("There was no name for the weapon ID lookup"));
		return -1;
	}


	for (int i = 0; i < m_CurrentLevelWeapons.Length(); i++)
	{
		if (weaponName == TIDString(m_CurrentLevelWeapons[i].m_name))
			return i;
	}

	return -1;
}
















inline void TPickupLoadRules::TLevelPickups::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_Attr("Name", levelName);
	f.XML_ChildValueList("PickupFile", dPickupFilenames);
}





inline void TPickupLoadRules::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_ElementList("Level", dLevelPickups, 256);
}




void TWeaponManager::FindWeaponsToLoad(const char* szLevelName, TArray<TString>& weapons) // FUNCTION: SHH 0x10450230 // FUNCTION: SHH360 0x824b3278
{
	TFileName fileName("gameinfo\\weapons\\_PickupLoadRules.xml", LOWERCASE);
	TPickupLoadRules loadRules;
	TXMLDataLoader::XML_Deserialize("LoadRules", loadRules, fileName, true);

	for (unsigned int i = 0; i < loadRules.dLevelPickups.Length(); i++)
	{
		TPickupLoadRules::TLevelPickups& levelPickups = loadRules.dLevelPickups.At(i);

		if (!szLevelName || StrICmp(szLevelName, levelPickups.levelName.GetBufPtr()) == 0 || StrICmp("Global", levelPickups.levelName.GetBufPtr()) == 0)
		{
			weapons.Add(levelPickups.dPickupFilenames);
		}
		else
		{


			TFileName mapFilename;

			if (IStandard->base.pIF->pRes->QueryPath(szLevelName, RESOURCETYPE_SLAYEDSCENE, mapFilename) && StrIStr(mapFilename.GetFullFilePath(), "test_levels"))
				weapons.Add(levelPickups.dPickupFilenames);
		}
	}


}



int TWeaponManager::GetNumWeapons() const // FUNCTION: SHH 0x104503e0 // FUNCTION: SHH360 0x824aeef8
{
	return m_CurrentLevelWeapons.Length();
}

bool TWeaponManager::ReInitialize() // FUNCTION: SHH 0x10450400 // FUNCTION: SHH360 0x824b37a0
{
	m_CurrentLevelWeapons.Reset();
	Init();

	int count = m_CreatedWeapons.Length() - 1;
	for (int i = count; i >= 0; --i)
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(TGO::GetObject(m_CreatedWeapons[i], false));
		if (!pWeapon)
		{
			m_CreatedWeapons.Remove(i);
			continue;
		}

		int j;
		for (j = 0; j < m_CurrentLevelWeapons.Length(); ++j)
		{
			if (pWeapon->m_name == m_CurrentLevelWeapons.At(j).m_name)
				break;
		}

		if (j == m_CurrentLevelWeapons.Length())
		{
			TGO::Object_Delete(pWeapon);
			m_CreatedWeapons.Remove(i);
			continue;
		}

		ICharacter* pOwner = pWeapon->CharacterOwner();
		if (pOwner)
		{
			TGO::Object_Delete(pWeapon);
			m_CreatedWeapons.Remove(i);
			IWeapon* pNewWeapon = GetWeaponClone(j);
			pOwner->Inventory()->Pack(pNewWeapon);
		}
		else
		{
			TMatrix4 createdWTM = pWeapon->Mtx_GetWorld();
			TGO::Object_Delete(pWeapon);
			m_CreatedWeapons.Remove(i);
			IWeapon* pNewWeapon = GetWeaponClone(j);
			pNewWeapon->Mtx_SetWorld(createdWTM, true);
		}
	}

	return true;
}

bool TWeaponManager::ReloadWeaponXML(const char* weaponName) // FUNCTION: SHH 0x104506b0 // FUNCTION: SHH360 0x824b3af0
{
	TString fileName(weaponName);
	fileName.ToLower();

	if (StrCmp("all", fileName.GetBufPtr()) == 0)
	{
		return ReInitialize();
	}
	else
	{
		bool bFound = false;
		for (int i = 0; i < m_CurrentLevelWeapons.Length(); ++i)
		{
			if (fileName == m_CurrentLevelWeapons[i].m_fileName)
			{
				bFound = true;
				m_CurrentLevelWeapons.Remove(i);
				int idx = AddWeapon(fileName.GetBufPtr(), i);

				int count = m_CreatedWeapons.Length() - 1;
				for (int j = count; j >= 0; --j)
				{
					IWeapon* pWeapon = rtti_cast<IWeapon>(TGO::GetObject(m_CreatedWeapons[j], false));
					if (!pWeapon)
					{
						m_CreatedWeapons.Remove(j);
						continue;
					}

					if (fileName == pWeapon->m_fileName)
					{
						ICharacter* pOwner = pWeapon->CharacterOwner();
						if (pOwner)
						{
							TGO::Object_Delete(pWeapon);
							m_CreatedWeapons.Remove(j);
							IWeapon* pNewWeapon = GetWeaponClone(idx);
							pOwner->Inventory()->Pack(pNewWeapon);
						}
						else
						{
							TMatrix4 createdWTM = pWeapon->Mtx_GetWorld();
							TGO::Object_Delete(pWeapon);
							m_CreatedWeapons.Remove(j);
							IWeapon* pNewWeapon = GetWeaponClone(idx);
							pNewWeapon->Mtx_SetWorld(createdWTM, true);
						}
					}
				}
				break;
			}
		}
		return bFound;
	}
}










































TArray<TString>& TWeaponManager::GetAllWeaponsList() // FUNCTION: SHH 0x10450ac0
{
	if (m_WeaponsFoundInDirScan.IsEmpty())
	{
		TString mapName;
		TGO::Map_QueryName(mapName);
		FindWeaponsToLoad(mapName.GetBufPtr(), m_WeaponsFoundInDirScan);
		if (m_WeaponsFoundInDirScan.IsEmpty())
			m_WeaponsFoundInDirScan.Add(TString("None"));
	}
	return m_WeaponsFoundInDirScan;
}

// FUNCTION: SHH 0x10451cd0 ?Reset@?$TArray@UTWeaponAnimationData@@@@QAEXXZ // FUNCTION: SHH360 0x824b0050
template void TArray<TWeaponAnimationData>::Reset();

// FUNCTION: SHH 0x10451520 ??0?$TArray@UTWeaponInfo@@@@QAE@XZ // FUNCTION: SHH360 0x824ae8d0
template TArray<TWeaponInfo>::TArray();
// FUNCTION: SHH 0x104515a0 ??1?$TArray@UTWeaponInfo@@@@UAE@XZ // FUNCTION: SHH360 0x824af620
template TArray<TWeaponInfo>::~TArray();
// FUNCTION: SHH 0x104516a0 ?Clear@?$TArray@UTWeaponInfo@@@@QAEXXZ // FUNCTION: SHH360 0x824af6c8
template void TArray<TWeaponInfo>::Clear();
// FUNCTION: SHH 0x10451730 ?Reset@?$TArray@UTWeaponInfo@@@@QAEXXZ // FUNCTION: SHH360 0x824af758
template void TArray<TWeaponInfo>::Reset();
// FUNCTION: SHH 0x104517f0 ?OnHeapSwitch@?$TArray@UTWeaponInfo@@@@UAEXXZ // FUNCTION: SHH360 0x824ae928
template void TArray<TWeaponInfo>::OnHeapSwitch();
// FUNCTION: SHH 0x10451830 ?OnHeapReset@?$TArray@UTWeaponInfo@@@@UAEXXZ // FUNCTION: SHH360 0x824af7f0
template void TArray<TWeaponInfo>::OnHeapReset();
// FUNCTION: SHH 0x10451900 ?Add@?$TArray@UTWeaponInfo@@@@QAEHABUTWeaponInfo@@@Z // FUNCTION: SHH360 0x824b0388
template int TArray<TWeaponInfo>::Add(TWeaponInfo const&);
// FUNCTION: SHH 0x10451b60 ?InsertAtIndex@?$TArray@UTWeaponInfo@@@@QAEXHABUTWeaponInfo@@@Z // FUNCTION: SHH360 0x824b0620
template void TArray<TWeaponInfo>::InsertAtIndex(int, TWeaponInfo const&);
// FUNCTION: SHH 0x10451c60 ?Remove@?$TArray@UTWeaponInfo@@@@QAE_NH@Z // FUNCTION: SHH360 0x824affe8
template bool TArray<TWeaponInfo>::Remove(int);
// FUNCTION: SHH 0x10451d90 ??1?$TArray@UTLevelPickups@TPickupLoadRules@@@@UAE@XZ // FUNCTION: SHH360 0x824b06c0
template TArray<TPickupLoadRules::TLevelPickups>::~TArray();
// FUNCTION: SHH 0x10451e90 ?OnHeapSwitch@?$TArray@UTLevelPickups@TPickupLoadRules@@@@UAEXXZ // FUNCTION: SHH360 0x824ae9a8
template void TArray<TPickupLoadRules::TLevelPickups>::OnHeapSwitch();
// FUNCTION: SHH 0x10451ed0 ?OnHeapReset@?$TArray@UTLevelPickups@TPickupLoadRules@@@@UAEXXZ // FUNCTION: SHH360 0x824b0768
template void TArray<TPickupLoadRules::TLevelPickups>::OnHeapReset();
// FUNCTION: SHH 0x10452de0 ?At@?$TArray@UTWeaponInfo@@@@QAEAAUTWeaponInfo@@H@Z // FUNCTION: SHH360 0x824aea58
template TWeaponInfo& TArray<TWeaponInfo>::At(int);
// FUNCTION: SHH 0x10453200 ?Erase@?$TArray@UTWeaponInfo@@@@QAEXPAUTWeaponInfo@@0@Z // FUNCTION: SHH360 0x824af8d8
template void TArray<TWeaponInfo>::Erase(TWeaponInfo*, TWeaponInfo*);
// FUNCTION: SHH 0x10453310 ?Expand@?$TArray@UTWeaponInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x824b00e0
template void TArray<TWeaponInfo>::Expand(int);
// FUNCTION: SHH 0x104533b0 ?MoveToNewBuffer@?$TArray@UTWeaponInfo@@@@AAEXXZ // FUNCTION: SHH360 0x824af9d0
template void TArray<TWeaponInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x10453470 ??$Destroy@PAUTWeaponInfo@@@opt@@YAXPAUTWeaponInfo@@0@Z // FUNCTION: SHH360 0x824af560
template void opt::Destroy<TWeaponInfo*>(TWeaponInfo*, TWeaponInfo*);
// FUNCTION: SHH 0x10453520 ?At@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEAAUTLevelPickups@TPickupLoadRules@@H@Z // FUNCTION: SHH360 0x824aeb10
template TPickupLoadRules::TLevelPickups& TArray<TPickupLoadRules::TLevelPickups>::At(int);
// FUNCTION: SHH 0x10453610 ??$Destroy@PAUTLevelPickups@TPickupLoadRules@@@opt@@YAXPAUTLevelPickups@TPickupLoadRules@@0@Z // FUNCTION: SHH360 0x824b05f0
template void opt::Destroy<TPickupLoadRules::TLevelPickups*>(TPickupLoadRules::TLevelPickups*, TPickupLoadRules::TLevelPickups*);
// FUNCTION: SHH 0x10454110 ?SetAllocLength@?$TArray@UTWeaponInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x824afb18
template void TArray<TWeaponInfo>::SetAllocLength(int);
// FUNCTION: SHH 0x104542b0 ?Allocate@?$TArray@UTWeaponInfo@@@@CAPAUTWeaponInfo@@H@Z // FUNCTION: SHH360 0x824aed58
template TWeaponInfo* TArray<TWeaponInfo>::Allocate(int);
// FUNCTION: SHH 0x10454300 ??4?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEAAU0@ABU0@@Z
template TArray<TPickupLoadRules::TLevelPickups>& TArray<TPickupLoadRules::TLevelPickups>::operator=(TArray<TPickupLoadRules::TLevelPickups> const&);
// FUNCTION: SHH 0x10454a00 ?Reset@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEXXZ
template void TArray<TPickupLoadRules::TLevelPickups>::Reset();
// FUNCTION: SHH 0x10454ac0 ?Add@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEXABU1@@Z
template void TArray<TPickupLoadRules::TLevelPickups>::Add(TArray<TPickupLoadRules::TLevelPickups> const&);
// FUNCTION: SHH 0x10454b50 ?Add@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEHABUTLevelPickups@TPickupLoadRules@@@Z // FUNCTION: SHH360 0x824b18e8
template int TArray<TPickupLoadRules::TLevelPickups>::Add(TPickupLoadRules::TLevelPickups const&);
// FUNCTION: SHH 0x10454df0 ?Erase@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEXPAUTLevelPickups@TPickupLoadRules@@0@Z // FUNCTION: SHH360 0x824b1250
template void TArray<TPickupLoadRules::TLevelPickups>::Erase(TPickupLoadRules::TLevelPickups*, TPickupLoadRules::TLevelPickups*);
// FUNCTION: SHH 0x10454ef0 ?SetAllocLength@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEXH@Z // FUNCTION: SHH360 0x824b1560
template void TArray<TPickupLoadRules::TLevelPickups>::SetAllocLength(int);
// FUNCTION: SHH 0x10455060 ?Expand@?$TArray@UTLevelPickups@TPickupLoadRules@@@@AAEXH@Z // FUNCTION: SHH360 0x824b1680
template void TArray<TPickupLoadRules::TLevelPickups>::Expand(int);
// FUNCTION: SHH 0x104553d0 ??$XML_ElementList@UTLevelPickups@TPickupLoadRules@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTLevelPickups@TPickupLoadRules@@@@H@Z // FUNCTION: SHH360 0x824b1c28
// blocked: TXMLPropertyTextStreamReader::XML_ElementList<TPickupLoadRules::TLevelPickups> at 13.7% (352 vs 395 bytes)
template void TXMLPropertyTextStreamReader::XML_ElementList<TPickupLoadRules::TLevelPickups>(TXMLPropertyFormatter&, char const*, TArray<TPickupLoadRules::TLevelPickups>&, int);
// FUNCTION: SHH 0x104555c0 ??$XML_ElementList@UTLevelPickups@TPickupLoadRules@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTLevelPickups@TPickupLoadRules@@@@H@Z // FUNCTION: SHH360 0x824b19d0
// blocked: TXMLPropertyBinaryStreamReader::XML_ElementList<TPickupLoadRules::TLevelPickups> at 9.3% (259 vs 311 bytes)
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TPickupLoadRules::TLevelPickups>(TXMLPropertyFormatter&, char const*, TArray<TPickupLoadRules::TLevelPickups>&, int);
// FUNCTION: SHH 0x10455750 ??$XML_ElementList@UTLevelPickups@TPickupLoadRules@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTLevelPickups@TPickupLoadRules@@@@H@Z // FUNCTION: SHH360 0x824b0f10
// blocked: TXMLPropertyTextStreamWriter::XML_ElementList<TPickupLoadRules::TLevelPickups> at 8.7% (362 vs 423 bytes)
template void TXMLPropertyTextStreamWriter::XML_ElementList<TPickupLoadRules::TLevelPickups>(TXMLPropertyFormatter&, char const*, TArray<TPickupLoadRules::TLevelPickups>&, int);
// FUNCTION: SHH 0x10455960 ??$XML_ElementList@UTLevelPickups@TPickupLoadRules@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTLevelPickups@TPickupLoadRules@@@@H@Z // FUNCTION: SHH360 0x824b10b8
// blocked: TXMLPropertyBinaryStreamWriter::XML_ElementList<TPickupLoadRules::TLevelPickups> at 4.4% (106 vs 159 bytes)
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TPickupLoadRules::TLevelPickups>(TXMLPropertyFormatter&, char const*, TArray<TPickupLoadRules::TLevelPickups>&, int);
// FUNCTION: SHH 0x10455a30 ?SetLength@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEXHABUTLevelPickups@TPickupLoadRules@@@Z // FUNCTION: SHH360 0x824b17c8
template void TArray<TPickupLoadRules::TLevelPickups>::SetLength(int, TPickupLoadRules::TLevelPickups const&);
// FUNCTION: SHH 0x10455d40 ?Allocate@?$TArray@UTLevelPickups@TPickupLoadRules@@@@CAPAUTLevelPickups@TPickupLoadRules@@H@Z // FUNCTION: SHH360 0x824aee68
template TPickupLoadRules::TLevelPickups* TArray<TPickupLoadRules::TLevelPickups>::Allocate(int);
// FUNCTION: SHH 0x10455d90 ?MoveToNewBuffer@?$TArray@UTLevelPickups@TPickupLoadRules@@@@AAEXXZ // FUNCTION: SHH360 0x824b1728
template void TArray<TPickupLoadRules::TLevelPickups>::MoveToNewBuffer();
// FUNCTION: SHH 0x10455e10 ??$Add@PBUTLevelPickups@TPickupLoadRules@@@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEXPBUTLevelPickups@TPickupLoadRules@@0@Z
template void TArray<TPickupLoadRules::TLevelPickups>::Add<TPickupLoadRules::TLevelPickups const*>(TPickupLoadRules::TLevelPickups const*, TPickupLoadRules::TLevelPickups const*);
// FUNCTION: SHH 0x10452d60 ??_G?$TArray@UTWeaponInfo@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824af888
// FUNCTION: SHH 0x10452da0 ??_G?$TArray@UTLevelPickups@TPickupLoadRules@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824b0800

// FUNCTION: SHH 0x10455f30 ??$Serialize@UTPickupLoadRules@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTPickupLoadRules@@AAUTArchive@@@Z // The inlined record serializer has different temporary slots. // FUNCTION: SHH360 0x824b1f40
template void TXMLPropertyTextStreamWriter::Serialize<TPickupLoadRules>(TXMLPropertyFormatter&, char const*, TPickupLoadRules&, TArchive&);

// FUNCTION: SHH 0x104514a0 ??1TWeaponInfo@@QAE@XZ // FUNCTION: SHH360 0x824ae898
// FUNCTION: SHH 0x10454880 ??$Move@PAUTWeaponInfo@@PAU1@@opt@@YAXPAUTWeaponInfo@@00@Z // FUNCTION: SHH360 0x824af5f0
// FUNCTION: SHH 0x10454d90 ??1TLevelPickups@TPickupLoadRules@@QAE@XZ // FUNCTION: SHH360 0x824afae0
// FUNCTION: SHH 0x10455c90 ??$placement_new@UTWeaponInfo@@U1@@@YAPAUTWeaponInfo@@PAXABU0@@Z // FUNCTION: SHH360 0x824aee08
// FUNCTION: SHH 0x10455e50 ??$UninitializedCopy@PAUTLevelPickups@TPickupLoadRules@@PAU12@@opt@@YAXPAUTLevelPickups@TPickupLoadRules@@00@Z // FUNCTION: SHH360 0x824b1500
// FUNCTION: SHH 0x10456290 ??$MoveOpt@PAUTLevelPickups@TPickupLoadRules@@PAU12@@detail@opt@@YAXPAUTLevelPickups@TPickupLoadRules@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x824b1418

// FUNCTION: SHH 0x10455260 ??$XML_ElementList@UTLevelPickups@TPickupLoadRules@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTLevelPickups@TPickupLoadRules@@@@H@Z // FUNCTION: SHH360 0x824b1e70
template void TXMLPropertyFormatter::XML_ElementList<TPickupLoadRules::TLevelPickups>(const char*, TArray<TPickupLoadRules::TLevelPickups>&, int);

struct TWeaponInfo;
// FUNCTION: SHH 0x10452ed0 ?Insert@?$TArray@UTWeaponInfo@@@@QAEPAUTWeaponInfo@@PAU2@ABU2@@Z // FUNCTION: SHH360 0x824b04a8
template TWeaponInfo* TArray<TWeaponInfo>::Insert(TWeaponInfo*, TWeaponInfo const&);
// FUNCTION: SHH 0x104536c0 ??$Res_DeserializeBinary@UTPickupLoadRules@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x824b25a8
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TPickupLoadRules>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10453be0 ??$Res_DeserializeText@UTPickupLoadRules@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x824b2980
template void* TXMLDataLoader::Res_DeserializeText<TPickupLoadRules>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x104543e0 ??$XML_DeserializeBinary@UTPickupLoadRules@@@TXMLPropertyArchiveHandler@@QAE_NAAUTPickupLoadRules@@AAUTArchive@@@Z // FUNCTION: SHH360 0x824b2280
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TPickupLoadRules>(TPickupLoadRules&, TArchive&);
// FUNCTION: SHH 0x10454640 ??$XML_DeserializeText@UTPickupLoadRules@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTPickupLoadRules@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x824b28b8
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TPickupLoadRules>(char const*, TPickupLoadRules&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10454770 ??$XML_SerializeBinary@UTPickupLoadRules@@@TXMLPropertyArchiveHandler@@QAE_NAAUTPickupLoadRules@@AAUTArchive@@@Z // FUNCTION: SHH360 0x824b2408
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TPickupLoadRules>(TPickupLoadRules&, TArchive&);
// FUNCTION: SHH 0x10455100 ??$Serialize@UTPickupLoadRules@@@TXMLPropertyFormatter@@AAEXPBDAAUTPickupLoadRules@@AAUTArchive@@@Z // FUNCTION: SHH360 0x824b20b0
template void TXMLPropertyFormatter::Serialize<TPickupLoadRules>(char const*, TPickupLoadRules&, TArchive&);
// FUNCTION: SHH 0x10455ba0 ??$XML_DeserializeText@UTPickupLoadRules@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTPickupLoadRules@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x824b24e8
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TPickupLoadRules>(char const*, TPickupLoadRules&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x104560b0 ??$Deserialize@UTPickupLoadRules@@@TXMLPropertyFormatter@@AAEXPBDAAUTPickupLoadRules@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x824b2150
template void TXMLPropertyFormatter::Deserialize<TPickupLoadRules>(char const*, TPickupLoadRules&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10451500 ??1TPickupLoadRules@@QAE@XZ // FUNCTION: SHH360 0x824b0908
// FUNCTION: SHH 0x10451fa0 ??$XML_Deserialize@UTPickupLoadRules@@@TXMLDataLoader@@SA_NPBDAAUTPickupLoadRules@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x824b2aa0
// FUNCTION: SHH 0x10453860 ??$XML_DeserializeDelegate@UTPickupLoadRules@@@TXMLDataLoader@@SA_NPBDAAUTPickupLoadRules@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x824aeba0
// FUNCTION: SHH 0x10453da0 ??$XML_SerializeBinaryOnlyIfNeeded@UTPickupLoadRules@@@TXMLDataLoader@@SAXAAUTPickupLoadRules@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x824b26a8
// FUNCTION: SHH 0x10454950 ??$MoveBackwardsOpt@PAUTWeaponInfo@@PAU1@@detail@opt@@YAXPAUTWeaponInfo@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x824aef88

// FUNCTION: SHH360 0x824ae7f0 ?SetPickupID@IPickup@@QAAXH@Z
// FUNCTION: SHH360 0x824ae860 ??0TWeaponInfo@@QAA@XZ
// FUNCTION: SHH360 0x824ae948 ?Length@?$TArray@UTWeaponInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x824ae950 ??0?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAA@XZ
// FUNCTION: SHH360 0x824ae9c8 ?Length@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QBAHXZ
// FUNCTION: SHH360 0x824ae9d0 ??0TWeaponInfo@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x824aea20 ?IsPtrType@?$type_utils@UTWeaponInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x824aea28 ?IsInGlobalHeap@?$type_utils@UTWeaponInfo@@@@SA_NABUTWeaponInfo@@@Z
// FUNCTION: SHH360 0x824aea30 ?Begin@?$TArray@UTWeaponInfo@@@@QAAPAUTWeaponInfo@@XZ
// FUNCTION: SHH360 0x824aea38 ?End@?$TArray@UTWeaponInfo@@@@QAAPAUTWeaponInfo@@XZ
// FUNCTION: SHH360 0x824aeae8 ?Begin@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAAPAUTLevelPickups@TPickupLoadRules@@XZ
// FUNCTION: SHH360 0x824aeaf0 ?End@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAAPAUTLevelPickups@TPickupLoadRules@@XZ
// FUNCTION: SHH360 0x824aed00 ??4TWeaponInfo@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x824aed50 ?Capacity@?$TArray@UTWeaponInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x824aed88 ??_GTWeaponInfo@@QAAPAXI@Z
// FUNCTION: SHH360 0x824aede8 ?Back@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAAAAUTLevelPickups@TPickupLoadRules@@XZ
// FUNCTION: SHH360 0x824aedf8 ?IsPtrType@?$type_utils@UTLevelPickups@TPickupLoadRules@@@@SA_NXZ
// FUNCTION: SHH360 0x824aee00 ?IsInGlobalHeap@?$type_utils@UTLevelPickups@TPickupLoadRules@@@@SA_NABUTLevelPickups@TPickupLoadRules@@@Z
// FUNCTION: SHH360 0x824aee98 ??$Serialize@UTPickupLoadRules@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPickupLoadRules@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x824aeeb0 ??$Deserialize@UTPickupLoadRules@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPickupLoadRules@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x824aeec8 ??$Deserialize@UTPickupLoadRules@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPickupLoadRules@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x824aeee0 ??$Deserialize@UTPickupLoadRules@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPickupLoadRules@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x824aef00 ??A?$TArray@UTWeaponInfo@@@@QAAAAUTWeaponInfo@@H@Z
// FUNCTION: SHH360 0x824aef08 ?IsEmpty@?$TArray@PAUTWeaponComponentBase@@@@QBA_NXZ
// FUNCTION: SHH360 0x824aef28 ??A?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAAAAUTLevelPickups@TPickupLoadRules@@H@Z
// FUNCTION: SHH360 0x824aef30 ??$DestroyOpt@PAUTWeaponInfo@@@detail@opt@@YAXPAUTWeaponInfo@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824af000 ??$UninitializedCopyOpt@PAUTWeaponInfo@@PAU1@@detail@opt@@YAXPAUTWeaponInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824af060 ??$MoveOpt@PAUTWeaponInfo@@PAU1@@detail@opt@@YAXPAUTWeaponInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824af590 ??$MoveBackwards@PAUTWeaponInfo@@PAU1@@opt@@YAXPAUTWeaponInfo@@00@Z
// FUNCTION: SHH360 0x824af5c0 ??$UninitializedCopy@PAUTWeaponInfo@@PAU1@@opt@@YAXPAUTWeaponInfo@@00@Z
// FUNCTION: SHH360 0x824afa70 ??0TLevelPickups@TPickupLoadRules@@QAA@XZ
// FUNCTION: SHH360 0x824afc38 ??_GTLevelPickups@TPickupLoadRules@@QAAPAXI@Z
// FUNCTION: SHH360 0x824afef8 ??_GTWeaponManager@@AAAPAXI@Z
// FUNCTION: SHH360 0x824b0188 ??$DestroyOpt@PAUTLevelPickups@TPickupLoadRules@@@detail@opt@@YAXPAUTLevelPickups@TPickupLoadRules@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824b0850 ?XML_Serialize@TLevelPickups@TPickupLoadRules@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x824b08b0 ??0TPickupLoadRules@@QAA@XZ
// FUNCTION: SHH360 0x824b0910 ??$XML_SerializationDelegate@UTLevelPickups@TPickupLoadRules@@@@YAXAAUTLevelPickups@TPickupLoadRules@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x824b0970 ??0TLevelPickups@TPickupLoadRules@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x824b09d8 ??4TLevelPickups@TPickupLoadRules@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x824b0a20 ??$placement_new@UTLevelPickups@TPickupLoadRules@@U12@@@YAPAUTLevelPickups@TPickupLoadRules@@PAXABU01@@Z
// FUNCTION: SHH360 0x824b1340 ??$UninitializedCopyOpt@PAUTLevelPickups@TPickupLoadRules@@PAU12@@detail@opt@@YAXPAUTLevelPickups@TPickupLoadRules@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x824b1530 ??$Move@PAUTLevelPickups@TPickupLoadRules@@PAU12@@opt@@YAXPAUTLevelPickups@TPickupLoadRules@@00@Z
// FUNCTION: SHH360 0x824b18d0 ?Reserve@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAAXH@Z
// FUNCTION: SHH360 0x824b1be8 ?AddAndGet@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAAAAUTLevelPickups@TPickupLoadRules@@ABU23@@Z
// FUNCTION: SHH360 0x824b1f10 ?XML_Serialize@TPickupLoadRules@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x824b1f28 ??$Serialize@UTPickupLoadRules@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPickupLoadRules@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x824b2028 ??$Serialize@UTPickupLoadRules@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPickupLoadRules@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x824b2040 ??$Deserialize@UTPickupLoadRules@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPickupLoadRules@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x824ae720 static ValidateName
