// include: c:\slayer\PC\Slayer\StdOs
#include <limits.h>
#include "SHV_IXboxPresence.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "XMLDataLoader.h"
#include "StdArchive.h"
#include "StdFileName.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "SHV_TSilentHillLoadSaveInterface.h"

struct TSilentHillRP_LocationEntry;
struct TSilentHillRP_Mode;
struct TXMLPropertyFormatter;

// FUNCTION: SHH 0x10e45900 ??0?$TArray@UTSilentHillRP_LocationEntry@@@@QAE@XZ // FUNCTION: SHH360 0x82b3c260
template TArray<TSilentHillRP_LocationEntry>::TArray();
// FUNCTION: SHH 0x10e45980 ??1?$TArray@UTSilentHillRP_LocationEntry@@@@UAE@XZ // FUNCTION: SHH360 0x82b3d568
template TArray<TSilentHillRP_LocationEntry>::~TArray();
// FUNCTION: SHH 0x10e45a80 ?Clear@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXXZ // FUNCTION: SHH360 0x82b3d610
template void TArray<TSilentHillRP_LocationEntry>::Clear();
// FUNCTION: SHH 0x10e45b10 ?OnHeapSwitch@?$TArray@UTSilentHillRP_LocationEntry@@@@UAEXXZ // FUNCTION: SHH360 0x82b3c2b8
template void TArray<TSilentHillRP_LocationEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10e45b50 ?OnHeapReset@?$TArray@UTSilentHillRP_LocationEntry@@@@UAEXXZ // FUNCTION: SHH360 0x82b3d6a0
template void TArray<TSilentHillRP_LocationEntry>::OnHeapReset();
// FUNCTION: SHH 0x10e45c20 ??0?$TArray@UTSilentHillRP_Mode@@@@QAE@XZ // FUNCTION: SHH360 0x82b3c2e0
template TArray<TSilentHillRP_Mode>::TArray();
// FUNCTION: SHH 0x10e45ca0 ??1?$TArray@UTSilentHillRP_Mode@@@@UAE@XZ // FUNCTION: SHH360 0x82b3d738
template TArray<TSilentHillRP_Mode>::~TArray();
// FUNCTION: SHH 0x10e45da0 ?Clear@?$TArray@UTSilentHillRP_Mode@@@@QAEXXZ // FUNCTION: SHH360 0x82b3d7e0
template void TArray<TSilentHillRP_Mode>::Clear();
// FUNCTION: SHH 0x10e45e30 ?OnHeapSwitch@?$TArray@UTSilentHillRP_Mode@@@@UAEXXZ // FUNCTION: SHH360 0x82b3c338
template void TArray<TSilentHillRP_Mode>::OnHeapSwitch();
// FUNCTION: SHH 0x10e45e70 ?OnHeapReset@?$TArray@UTSilentHillRP_Mode@@@@UAEXXZ // FUNCTION: SHH360 0x82b3d870
template void TArray<TSilentHillRP_Mode>::OnHeapReset();
// FUNCTION: SHH 0x10e47180 ?At@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEAAUTSilentHillRP_LocationEntry@@H@Z // FUNCTION: SHH360 0x82b3c388
template TSilentHillRP_LocationEntry& TArray<TSilentHillRP_LocationEntry>::At(int);
// FUNCTION: SHH 0x10e47270 ??$Destroy@PAUTSilentHillRP_LocationEntry@@@opt@@YAXPAUTSilentHillRP_LocationEntry@@0@Z // FUNCTION: SHH360 0x82b3d200
template void opt::Destroy<TSilentHillRP_LocationEntry*>(TSilentHillRP_LocationEntry*, TSilentHillRP_LocationEntry*);
// FUNCTION: SHH 0x10e472e0 ?At@?$TArray@UTSilentHillRP_Mode@@@@QAEAAUTSilentHillRP_Mode@@H@Z // FUNCTION: SHH360 0x82b3c440
template TSilentHillRP_Mode& TArray<TSilentHillRP_Mode>::At(int);
// FUNCTION: SHH 0x10e473d0 ??$Destroy@PAUTSilentHillRP_Mode@@@opt@@YAXPAUTSilentHillRP_Mode@@0@Z // FUNCTION: SHH360 0x82b3d230
template void opt::Destroy<TSilentHillRP_Mode*>(TSilentHillRP_Mode*, TSilentHillRP_Mode*);
// FUNCTION: SHH 0x10e488d0 ?SetLength@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXHABUTSilentHillRP_LocationEntry@@@Z // FUNCTION: SHH360 0x82b3df60
template void TArray<TSilentHillRP_LocationEntry>::SetLength(int, TSilentHillRP_LocationEntry const&);
// FUNCTION: SHH 0x10e48b20 ?SetLength@?$TArray@UTSilentHillRP_Mode@@@@QAEXHABUTSilentHillRP_Mode@@@Z // FUNCTION: SHH360 0x82b3e050
template void TArray<TSilentHillRP_Mode>::SetLength(int, TSilentHillRP_Mode const&);
void ISilentHillRichPresence::PreCache() // FUNCTION: SHH 0x10e443a0 // FUNCTION: SHH360 0x82b3bc98
{
	TFileName RichPresenceXMLFile("RichPresence.xml", LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(RichPresenceXMLFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(RichPresenceXMLFile, RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(RichPresenceXMLFile, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(RichPresenceXMLFile, RESOURCETYPE_XML, 0);
	}
}








































TSilentHillRichPresenceDatabase ISilentHillRichPresence::m_Database;
TArray<const char*> ISilentHillRichPresence::m_dRichPresenceList;
TArray<const char*> ISilentHillRichPresence::m_dLocationList;

INSTANCE_IMPLEMENT(ISilentHillRichPresence, IEntity) // FUNCTION: SHH 0x10e44270 // FUNCTION: SHH 0x10e44280 // FUNCTION: SHH 0x10e44290 // FUNCTION: SHH 0x10e442a0 // FUNCTION: SHH 0x10e442b0 // FUNCTION: SHH360 0x82b3bbb0 // FUNCTION: SHH360 0x82b3bbc0 // FUNCTION: SHH360 0x82b3bbd0 // FUNCTION: SHH360 0x82b3bbd8 // FUNCTION: SHH360 0x82b3bbe8

ISilentHillRichPresence::ISilentHillRichPresence() // FUNCTION: SHH 0x10e442f0 // FUNCTION: SHH360 0x82b3bc18
{
	m_RichPresenceId = 1;
	m_LocationId = 0;
	m_EnemyId = 0;
	m_bNightmare = false;
}

ISilentHillRichPresence::~ISilentHillRichPresence() // FUNCTION: SHH 0x10e44340 // FUNCTION: SHH360 0x82b3cb68
{
	CleanupSingleton();
}

bool ISilentHillRichPresence::Init() // FUNCTION: SHH 0x10e44480 // FUNCTION: SHH360 0x82b40ee8
{
	if (!Parent::Init())
		return false;
	LoadIfNeeded();
	return true;
}

void ISilentHillRichPresence::Prop_Serialize() // FUNCTION: SHH 0x10e444b0 // FUNCTION: SHH360 0x82b40c80
{
	IObject::Prop_Serialize();
	if (TGO::RunningEditor())
	{
		SlayEd_GetNameList(m_dRichPresenceList);
		if (m_dRichPresenceList.Length() == 0)
			m_dRichPresenceList.Add("(None)");
	}
	GetClassScriptDef()->Prop_AddDrp("RichPresence", m_RichPresenceId, 0, m_dRichPresenceList);
	if (TGO::RunningEditor())
	{
		SlayEd_GetLocationList(m_dLocationList);
		if (m_dLocationList.Length() == 0)
			m_dLocationList.Add("(None)");
	}
	GetClassScriptDef()->Prop_AddDrp("Location", m_LocationId, 0, m_dLocationList);
	GetClassScriptDef()->Prop_AddBool("Nightmare", m_bNightmare, 0);
}

void ISilentHillRichPresence::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10e445c0 // FUNCTION: SHH360 0x82b3bd70
{
	Parent::Serialize(aArchive);
	if (aArchive.version > 0xb0035)
	{
		aArchive << m_RichPresenceId;
		aArchive << m_LocationId;
		aArchive << m_EnemyId;
		aArchive << m_bNightmare;
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Rich Presence for this level may not work correctly.  Please re-export this level."));
	}
}

void ISilentHillRichPresence::LoadIfNeeded() // FUNCTION: SHH 0x10e44700 // FUNCTION: SHH360 0x82b40d98
{
	if (!m_Database.HasLocations())
		LoadXMLFile();
}

bool ISilentHillRichPresence::VerifyPresence(unsigned int nPresenceId) // FUNCTION: SHH 0x10e44730 // FUNCTION: SHH360 0x82b40dc8
{
	if (!m_Database.HasLocations())
		LoadXMLFile();
	if (m_Database.HasLocations())
		return m_Database.VerifyPresence(nPresenceId);
	return false;
}

bool ISilentHillRichPresence::VerifyLocation(unsigned int nLocationId) // FUNCTION: SHH 0x10e44790 // FUNCTION: SHH360 0x82b40e58
{
	if (!m_Database.HasLocations())
		LoadXMLFile();
	if (m_Database.HasLocations())
		return m_Database.VerifyLocation(nLocationId);
	return false;
}

void ISilentHillRichPresence::CleanupSingleton() // FUNCTION: SHH 0x10e447f0 // FUNCTION: SHH360 0x82b3be98
{
}

void ISilentHillRichPresence::LoadXMLFile() // FUNCTION: SHH 0x10e44800 // FUNCTION: SHH360 0x82b408c0
{
	if (m_Database.HasLocations())
		return;

	TFileName xmlFilename(TString("gameinfo\\%s", "RichPresence.xml"), LOWERCASE);
	if (!TXMLDataLoader::XML_Deserialize("RichPresence", m_Database, xmlFilename, true))
		Warning(WARNING_Programming, TString("RichPresence Database %s did not deserialize correctly", "RichPresence.xml"));
}

void ISilentHillRichPresence::SlayEd_GetNameList(TArray<const char*>& aList) // FUNCTION: SHH 0x10e44950 // FUNCTION: SHH360 0x82b409e0
{
	if (!m_Database.HasLocations())
		LoadXMLFile();
	if (m_Database.HasLocations())
	{
		m_Database.SlayEd_GetNameList(aList);
	}
	else
	{
		aList.Add("ERROR!");
		aList.Add("You");
		aList.Add("dont");
		aList.Add("have");
		aList.Add("the");
		aList.Add("RichPresence");
		aList.Add("XML");
		aList.Add("file");
	}
}

void ISilentHillRichPresence::SlayEd_GetLocationList(TArray<const char*>& aList) // FUNCTION: SHH 0x10e44a40 // FUNCTION: SHH360 0x82b40b30
{
	if (!m_Database.HasLocations())
		LoadXMLFile();
	if (m_Database.HasLocations())
	{
		m_Database.SlayEd_GetLocationList(aList);
	}
	else
	{
		aList.Add("ERROR!");
		aList.Add("You");
		aList.Add("dont");
		aList.Add("have");
		aList.Add("the");
		aList.Add("RichPresence");
		aList.Add("XML");
		aList.Add("file");
	}
}

void ISilentHillRichPresence::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e44b30
{
	dList.Add(new TInstRenderDataSprite("InterestPoints", 32.0f));
	Parent::SlayEd_QueryDrawInfo(dList);
}

void ISilentHillRichPresence::Trigger() // FUNCTION: SHH 0x10e44c50 // FUNCTION: SHH360 0x82b3d500
{
	Parent::Trigger();
	if (m_Database.HasLocations())
		m_Database.Set(m_RichPresenceId, m_LocationId, m_bNightmare);
}

TSilentHillRP_Mode::TSilentHillRP_Mode() : m_Name("") // FUNCTION: SHH 0x10e44cb0 // FUNCTION: SHH360 0x82b3bea0
{
	m_Id = 0;
}

void TSilentHillRP_Mode::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e44cf0 // FUNCTION: SHH360 0x82b3e630
{
	f.XML_Attr("Name", m_Name);
	f.XML_Attr("ID", m_Id);
}

void TSilentHillRP_Mode::Set() // FUNCTION: SHH 0x10e44d30 // FUNCTION: SHH360 0x82b3bf00
{
	Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RichPresence(m_Id, 0, false);
}

TSilentHillRP_LocationEntry::TSilentHillRP_LocationEntry() : m_Name("") // FUNCTION: SHH 0x10e44d70 // FUNCTION: SHH360 0x82b3bf30
{
	m_Id = 0;
}

void TSilentHillRP_LocationEntry::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e44db0 // FUNCTION: SHH360 0x82b3e690
{
	f.XML_Attr("Name", m_Name);
	f.XML_Attr("ID", m_Id);
}

TSilentHillRichPresenceDatabase::TSilentHillRichPresenceDatabase() // FUNCTION: SHH 0x10e44e70 // FUNCTION: SHH360 0x82b3deb0
{
	m_dLocation.Clear();
	m_dMode.Clear();
}

void TSilentHillRichPresenceDatabase::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e44ef0 // FUNCTION: SHH360 0x82b3f430
{
	f.XML_ElementList("Presence", m_dMode, INT_MAX);
	f.XML_ElementList("Location", m_dLocation, INT_MAX);
}

bool TSilentHillRichPresenceDatabase::VerifyPresence(unsigned int modeId) // FUNCTION: SHH 0x10e44f50 // FUNCTION: SHH360 0x82b3ce60
{
	for (unsigned int i = 0; i < (unsigned int)m_dMode.Length(); ++i)
	{
		if (m_dMode[i].GetId() == modeId)
			return true;
	}
	return false;
}

bool TSilentHillRichPresenceDatabase::VerifyLocation(unsigned int locationId) // FUNCTION: SHH 0x10e44fb0 // FUNCTION: SHH360 0x82b3cf30
{
	for (unsigned int i = 0; i < (unsigned int)m_dLocation.Length(); ++i)
	{
		if (m_dLocation[i].GetId() == locationId)
			return true;
	}
	return false;
}

void TSilentHillRichPresenceDatabase::Set(unsigned int modeId, unsigned int locationId, bool bNightmare) // FUNCTION: SHH 0x10e45010 // FUNCTION: SHH360 0x82b3d000
{
	unsigned int i = 0;
	for (i = 0; i < (unsigned int)m_dMode.Length(); ++i)
	{
		if (m_dMode[i].GetId() == modeId)
		{
			if (modeId > 0)
			{
				for (unsigned int j = 0; j < (unsigned int)m_dLocation.Length(); ++j)
				{
					if (m_dLocation[j].GetId() == locationId)
					{
						if (modeId == 2)
							bNightmare = true;
						else
							bNightmare = false;
						m_dLocation[j].Set(bNightmare);
						break;
					}
				}
			}
			else
			{
				m_dMode[i].Set();
				break;
			}
		}
	}
}

void TSilentHillRichPresenceDatabase::SlayEd_GetNameList(TArray<const char*>& dEntryNameList) // FUNCTION: SHH 0x10e45110 // FUNCTION: SHH360 0x82b3e3f0
{
	dEntryNameList.Clear();
	for (int i = 0; i < m_dMode.Length(); ++i)
		dEntryNameList.Add(m_dMode[i].GetName());
}

// FUNCTION: SHH 0x10e45740 ?GetTypeInfo@ISilentHillRichPresence@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b3ca68
// FUNCTION: SHH 0x10e45770 ?IsTypeOf@ISilentHillRichPresence@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82b3caa0
void TSilentHillRP_LocationEntry::Set(bool bNightmare) // FUNCTION: SHH 0x10e44df0 // FUNCTION: SHH360 0x82b3bf90
{
	if (bNightmare)
		Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RichPresence(2, m_Id, true);
	else
		Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RichPresence(1, m_Id, false);
}



// FUNCTION: SHH 0x10e4a410 ??$Serialize@UTSilentHillRichPresenceDatabase@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillRichPresenceDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82b3f510
template void TXMLPropertyTextStreamWriter::Serialize<TSilentHillRichPresenceDatabase>(TXMLPropertyFormatter&, char const*, TSilentHillRichPresenceDatabase&, TArchive&);



































































































void TSilentHillRichPresenceDatabase::SlayEd_GetLocationList(TArray<char const *>& dEntryNameList) // FUNCTION: SHH 0x10e45180 // FUNCTION: SHH360 0x82b3e4d0
{
	dEntryNameList.Clear();
	for (int i = 0; i < m_dLocation.Length(); ++i)
		dEntryNameList.Add(m_dLocation[i].GetName());
}

// FUNCTION: SHH 0x10e49110 ?Reset@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXXZ
template void TArray<TSilentHillRP_LocationEntry>::Reset();
// FUNCTION: SHH 0x10e49260 ?Add@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEHABUTSilentHillRP_LocationEntry@@@Z // FUNCTION: SHH360 0x82b3e140
template int TArray<TSilentHillRP_LocationEntry>::Add(TSilentHillRP_LocationEntry const&);
// FUNCTION: SHH 0x10e49480 ?Erase@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXPAUTSilentHillRP_LocationEntry@@0@Z // FUNCTION: SHH360 0x82b3d260
template void TArray<TSilentHillRP_LocationEntry>::Erase(TSilentHillRP_LocationEntry*, TSilentHillRP_LocationEntry*);
// FUNCTION: SHH 0x10e49580 ?SetAllocLength@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXH@Z // FUNCTION: SHH360 0x82b3d9a8
template void TArray<TSilentHillRP_LocationEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10e496f0 ?Expand@?$TArray@UTSilentHillRP_LocationEntry@@@@AAEXH@Z // FUNCTION: SHH360 0x82b3dac8
template void TArray<TSilentHillRP_LocationEntry>::Expand(int);
// FUNCTION: SHH 0x10e49790 ?Reset@?$TArray@UTSilentHillRP_Mode@@@@QAEXXZ
template void TArray<TSilentHillRP_Mode>::Reset();
// FUNCTION: SHH 0x10e498e0 ?Add@?$TArray@UTSilentHillRP_Mode@@@@QAEHABUTSilentHillRP_Mode@@@Z // FUNCTION: SHH360 0x82b3e230
template int TArray<TSilentHillRP_Mode>::Add(TSilentHillRP_Mode const&);
// FUNCTION: SHH 0x10e49b00 ?Erase@?$TArray@UTSilentHillRP_Mode@@@@QAEXPAUTSilentHillRP_Mode@@0@Z // FUNCTION: SHH360 0x82b3d350
template void TArray<TSilentHillRP_Mode>::Erase(TSilentHillRP_Mode*, TSilentHillRP_Mode*);
// FUNCTION: SHH 0x10e49c00 ?SetAllocLength@?$TArray@UTSilentHillRP_Mode@@@@QAEXH@Z // FUNCTION: SHH360 0x82b3db70
template void TArray<TSilentHillRP_Mode>::SetAllocLength(int);
// FUNCTION: SHH 0x10e49d70 ?Expand@?$TArray@UTSilentHillRP_Mode@@@@AAEXH@Z // FUNCTION: SHH360 0x82b3dc90
template void TArray<TSilentHillRP_Mode>::Expand(int);
// FUNCTION: SHH 0x10e4a010 ?Allocate@?$TArray@UTSilentHillRP_LocationEntry@@@@CAPAUTSilentHillRP_LocationEntry@@H@Z // FUNCTION: SHH360 0x82b3c880
template TSilentHillRP_LocationEntry* TArray<TSilentHillRP_LocationEntry>::Allocate(int);
// FUNCTION: SHH 0x10e4a060 ?MoveToNewBuffer@?$TArray@UTSilentHillRP_LocationEntry@@@@AAEXXZ // FUNCTION: SHH360 0x82b3dd38
template void TArray<TSilentHillRP_LocationEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e4a0e0 ??$Add@PBUTSilentHillRP_LocationEntry@@@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXPBUTSilentHillRP_LocationEntry@@0@Z
template void TArray<TSilentHillRP_LocationEntry>::Add<TSilentHillRP_LocationEntry const*>(TSilentHillRP_LocationEntry const*, TSilentHillRP_LocationEntry const*);
// FUNCTION: SHH 0x10e4a210 ?Allocate@?$TArray@UTSilentHillRP_Mode@@@@CAPAUTSilentHillRP_Mode@@H@Z // FUNCTION: SHH360 0x82b3c8b0
template TSilentHillRP_Mode* TArray<TSilentHillRP_Mode>::Allocate(int);
// FUNCTION: SHH 0x10e4a260 ?MoveToNewBuffer@?$TArray@UTSilentHillRP_Mode@@@@AAEXXZ // FUNCTION: SHH360 0x82b3ddd8
template void TArray<TSilentHillRP_Mode>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e4a2e0 ??$Add@PBUTSilentHillRP_Mode@@@?$TArray@UTSilentHillRP_Mode@@@@QAEXPBUTSilentHillRP_Mode@@0@Z
template void TArray<TSilentHillRP_Mode>::Add<TSilentHillRP_Mode const*>(TSilentHillRP_Mode const*, TSilentHillRP_Mode const*);
// FUNCTION: SHH 0x10e47100 ??_G?$TArray@UTSilentHillRP_LocationEntry@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b3d908
// FUNCTION: SHH 0x10e47140 ??_G?$TArray@UTSilentHillRP_Mode@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b3d958
// FUNCTION: SHH 0x10e491d0 ?Add@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXABU1@@Z
template void TArray<TSilentHillRP_LocationEntry>::Add(TArray<TSilentHillRP_LocationEntry> const&);
// FUNCTION: SHH 0x10e49850 ?Add@?$TArray@UTSilentHillRP_Mode@@@@QAEXABU1@@Z
template void TArray<TSilentHillRP_Mode>::Add(TArray<TSilentHillRP_Mode> const&);
// FUNCTION: SHH 0x10e487f0 ??4?$TArray@UTSilentHillRP_LocationEntry@@@@QAEAAU0@ABU0@@Z
template TArray<TSilentHillRP_LocationEntry>& TArray<TSilentHillRP_LocationEntry>::operator=(TArray<TSilentHillRP_LocationEntry> const&);
// FUNCTION: SHH 0x10e48a40 ??4?$TArray@UTSilentHillRP_Mode@@@@QAEAAU0@ABU0@@Z
template TArray<TSilentHillRP_Mode>& TArray<TSilentHillRP_Mode>::operator=(TArray<TSilentHillRP_Mode> const&);
// FUNCTION: SHH 0x10e47eb0 ??$XML_ElementList@UTSilentHillRP_Mode@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_Mode@@@@H@Z // FUNCTION: SHH360 0x82b3e7b0
template void TXMLPropertyTextStreamReader::XML_ElementList<TSilentHillRP_Mode>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillRP_Mode>&, int);
// FUNCTION: SHH 0x10e48040 ??$XML_ElementList@UTSilentHillRP_Mode@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_Mode@@@@H@Z // FUNCTION: SHH360 0x82b3e948
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TSilentHillRP_Mode>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillRP_Mode>&, int);
// FUNCTION: SHH 0x10e48160 ??$XML_ElementList@UTSilentHillRP_Mode@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_Mode@@@@H@Z // FUNCTION: SHH360 0x82b3eaa8
template void TXMLPropertyTextStreamWriter::XML_ElementList<TSilentHillRP_Mode>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillRP_Mode>&, int);
// FUNCTION: SHH 0x10e48330 ??$XML_ElementList@UTSilentHillRP_LocationEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_LocationEntry@@@@H@Z // FUNCTION: SHH360 0x82b3ed50
template void TXMLPropertyTextStreamReader::XML_ElementList<TSilentHillRP_LocationEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillRP_LocationEntry>&, int);
// FUNCTION: SHH 0x10e484c0 ??$XML_ElementList@UTSilentHillRP_LocationEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_LocationEntry@@@@H@Z // FUNCTION: SHH360 0x82b3eee8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TSilentHillRP_LocationEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillRP_LocationEntry>&, int);
// FUNCTION: SHH 0x10e485e0 ??$XML_ElementList@UTSilentHillRP_LocationEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_LocationEntry@@@@H@Z // FUNCTION: SHH360 0x82b3f048
template void TXMLPropertyTextStreamWriter::XML_ElementList<TSilentHillRP_LocationEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillRP_LocationEntry>&, int);










































































































































































































































































































































// FUNCTION: SHH 0x10e45800 ?GetParentTypeInfo@ISilentHillRichPresence@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b3cb30
// FUNCTION: SHH 0x10e45830 ?GetTypeName@ISilentHillRichPresence@@UAEPBDXZ // FUNCTION: SHH360 0x82b3bc80
// FUNCTION: SHH 0x10e45850 ?IsEditorType@ISilentHillRichPresence@@UBE_NXZ // FUNCTION: SHH360 0x82b3bc90
// FUNCTION: SHH 0x10e45860 ??_GISilentHillRichPresence@@UAEPAXI@Z // FUNCTION: SHH360 0x82b3ce00
// FUNCTION: SHH 0x10e4a930 ?CreateInstance@?$TScriptDefTemplate@UISilentHillRichPresence@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b3c020
// FUNCTION: SHH 0x10e4aab0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillRichPresence@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b3cb78
// FUNCTION: SHH 0x10e4aae0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillRichPresence@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b3c0f8
// FUNCTION: SHH 0x10e4ac80 ??_G?$TScriptDefTemplate@UISilentHillRichPresence@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b3c210

// Compiler-generated in this object:
// FUNCTION: SHH 0x10e487b0 ??1TSilentHillRP_Mode@@QAE@XZ // FUNCTION: SHH360 0x82b3c630
// FUNCTION: SHH 0x10e487d0 ??1TSilentHillRP_LocationEntry@@QAE@XZ // FUNCTION: SHH360 0x82b3c638

// Template instances and helpers emitted by this object:
// FUNCTION: SHH 0x10e4a120 ??$UninitializedCopy@PAUTSilentHillRP_LocationEntry@@PAU1@@opt@@YAXPAUTSilentHillRP_LocationEntry@@00@Z // FUNCTION: SHH360 0x82b3d440
// FUNCTION: SHH 0x10e4a320 ??$UninitializedCopy@PAUTSilentHillRP_Mode@@PAU1@@opt@@YAXPAUTSilentHillRP_Mode@@00@Z // FUNCTION: SHH360 0x82b3d4a0
// FUNCTION: SHH 0x10e4a750 ??$MoveOpt@PAUTSilentHillRP_LocationEntry@@PAU1@@detail@opt@@YAXPAUTSilentHillRP_LocationEntry@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82b3ccc0
// FUNCTION: SHH 0x10e4a840 ??$MoveOpt@PAUTSilentHillRP_Mode@@PAU1@@detail@opt@@YAXPAUTSilentHillRP_Mode@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82b3cd90
// FUNCTION: SHH 0x10e46d00 ??$XML_ElementList@UTSilentHillRP_Mode@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSilentHillRP_Mode@@@@H@Z // FUNCTION: SHH360 0x82b3f2f0
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TSilentHillRP_Mode>(char const*, TArray<TSilentHillRP_Mode>&, int);
// FUNCTION: SHH 0x10e46f00 ??$XML_ElementList@UTSilentHillRP_LocationEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSilentHillRP_LocationEntry@@@@H@Z // FUNCTION: SHH360 0x82b3f390
template void TXMLPropertyFormatter::XML_ElementList<TSilentHillRP_LocationEntry>(char const*, TArray<TSilentHillRP_LocationEntry>&, int);
// FUNCTION: SHH 0x10e47440 ??$Res_DeserializeBinary@UTSilentHillRichPresenceDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82b3fbf0
template void* TXMLDataLoader::Res_DeserializeBinary<TSilentHillRichPresenceDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10e47980 ??$Res_DeserializeText@UTSilentHillRichPresenceDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82b3ffc8
template void* TXMLDataLoader::Res_DeserializeText<TSilentHillRichPresenceDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10e48c90 ??$XML_DeserializeBinary@UTSilentHillRichPresenceDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillRichPresenceDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82b3f8c8
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TSilentHillRichPresenceDatabase>(TSilentHillRichPresenceDatabase&, TArchive&);
// FUNCTION: SHH 0x10e48ee0 ??$XML_DeserializeText@UTSilentHillRichPresenceDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillRichPresenceDatabase@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82b3ff00
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillRichPresenceDatabase>(char const*, TSilentHillRichPresenceDatabase&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10e49010 ??$XML_SerializeBinary@UTSilentHillRichPresenceDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillRichPresenceDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82b3fa50
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TSilentHillRichPresenceDatabase>(TSilentHillRichPresenceDatabase&, TArchive&);
// FUNCTION: SHH 0x10e49e10 ??$Serialize@UTSilentHillRichPresenceDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillRichPresenceDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82b3f6f0
template void TXMLPropertyFormatter::Serialize<TSilentHillRichPresenceDatabase>(char const*, TSilentHillRichPresenceDatabase&, TArchive&);
// FUNCTION: SHH 0x10e49f20 ??$XML_DeserializeText@UTSilentHillRichPresenceDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillRichPresenceDatabase@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82b3fb30
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillRichPresenceDatabase>(char const*, TSilentHillRichPresenceDatabase&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10e4a570 ??$Deserialize@UTSilentHillRichPresenceDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillRichPresenceDatabase@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82b3f798
template void TXMLPropertyFormatter::Deserialize<TSilentHillRichPresenceDatabase>(char const*, TSilentHillRichPresenceDatabase&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10e45f40 ??$XML_Deserialize@UTSilentHillRichPresenceDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillRichPresenceDatabase@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x82b400e8
// FUNCTION: SHH 0x10e475e0 ??$XML_DeserializeDelegate@UTSilentHillRichPresenceDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillRichPresenceDatabase@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x82b3c4d0
// FUNCTION: SHH 0x10e47b40 ??$XML_SerializeBinaryOnlyIfNeeded@UTSilentHillRichPresenceDatabase@@@TXMLDataLoader@@SAXAAUTSilentHillRichPresenceDatabase@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82b3fcf0

// FUNCTION: SHH360 0x82b3bb88 ?GetName@TSilentHillRP_LocationEntry@@QAAPBDXZ
// FUNCTION: SHH360 0x82b3bb90 ?GetId@TSilentHillRP_LocationEntry@@QBAIXZ
// FUNCTION: SHH360 0x82b3bb98 ?GetName@TSilentHillRP_Mode@@QAAPBDXZ
// FUNCTION: SHH360 0x82b3bba0 ?GetId@TSilentHillRP_Mode@@QBAIXZ
// FUNCTION: SHH360 0x82b3bba8 ??1?$TScriptDefTemplate@UISilentHillRichPresence@@@@UAA@XZ
// FUNCTION: SHH360 0x82b3bc70 ?GetRTTIName@ISilentHillRichPresence@@SAPBDXZ
// FUNCTION: SHH360 0x82b3bfd8 ??0?$TScriptDefTemplate@UISilentHillRichPresence@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b3c2d8 ?Length@?$TArray@UTSilentHillRP_LocationEntry@@@@QBAHXZ
// FUNCTION: SHH360 0x82b3c358 ?Length@?$TArray@UTSilentHillRP_Mode@@@@QBAHXZ
// FUNCTION: SHH360 0x82b3c360 ?Begin@?$TArray@UTSilentHillRP_LocationEntry@@@@QAAPAUTSilentHillRP_LocationEntry@@XZ
// FUNCTION: SHH360 0x82b3c368 ?End@?$TArray@UTSilentHillRP_LocationEntry@@@@QAAPAUTSilentHillRP_LocationEntry@@XZ
// FUNCTION: SHH360 0x82b3c418 ?Begin@?$TArray@UTSilentHillRP_Mode@@@@QAAPAUTSilentHillRP_Mode@@XZ
// FUNCTION: SHH360 0x82b3c420 ?End@?$TArray@UTSilentHillRP_Mode@@@@QAAPAUTSilentHillRP_Mode@@XZ
// FUNCTION: SHH360 0x82b3c640 ??0TSilentHillRP_LocationEntry@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82b3c698 ??_GTSilentHillRP_LocationEntry@@QAAPAXI@Z
// FUNCTION: SHH360 0x82b3c6f0 ??0TSilentHillRP_Mode@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82b3c748 ??_GTSilentHillRP_Mode@@QAAPAXI@Z
// FUNCTION: SHH360 0x82b3c7a0 ?Back@?$TArray@UTSilentHillRP_LocationEntry@@@@QAAAAUTSilentHillRP_LocationEntry@@XZ
// FUNCTION: SHH360 0x82b3c7b0 ?Back@?$TArray@UTSilentHillRP_Mode@@@@QAAAAUTSilentHillRP_Mode@@XZ
// FUNCTION: SHH360 0x82b3c7c0 ??4TSilentHillRP_LocationEntry@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82b3c810 ??4TSilentHillRP_Mode@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82b3c860 ?IsPtrType@?$type_utils@UTSilentHillRP_LocationEntry@@@@SA_NXZ
// FUNCTION: SHH360 0x82b3c868 ?IsInGlobalHeap@?$type_utils@UTSilentHillRP_LocationEntry@@@@SA_NABUTSilentHillRP_LocationEntry@@@Z
// FUNCTION: SHH360 0x82b3c870 ?IsPtrType@?$type_utils@UTSilentHillRP_Mode@@@@SA_NXZ
// FUNCTION: SHH360 0x82b3c878 ?IsInGlobalHeap@?$type_utils@UTSilentHillRP_Mode@@@@SA_NABUTSilentHillRP_Mode@@@Z
// FUNCTION: SHH360 0x82b3c8e0 ??$Serialize@UTSilentHillRichPresenceDatabase@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillRichPresenceDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82b3c8f8 ??$Deserialize@UTSilentHillRichPresenceDatabase@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillRichPresenceDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82b3c910 ??$Deserialize@UTSilentHillRichPresenceDatabase@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillRichPresenceDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82b3c928 ??$Deserialize@UTSilentHillRichPresenceDatabase@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillRichPresenceDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82b3c940 ??$placement_new@UTSilentHillRP_LocationEntry@@U1@@@YAPAUTSilentHillRP_LocationEntry@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b3c9a8 ??$placement_new@UTSilentHillRP_Mode@@U1@@@YAPAUTSilentHillRP_Mode@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b3ca10 ?HasLocations@TSilentHillRichPresenceDatabase@@QAA_NXZ
// FUNCTION: SHH360 0x82b3ca30 ?GetRTTI@ISilentHillRichPresence@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b3cbb0 ??A?$TArray@UTSilentHillRP_LocationEntry@@@@QAAAAUTSilentHillRP_LocationEntry@@H@Z
// FUNCTION: SHH360 0x82b3cbb8 ??A?$TArray@UTSilentHillRP_Mode@@@@QAAAAUTSilentHillRP_Mode@@H@Z
// FUNCTION: SHH360 0x82b3cbc0 ??$DestroyOpt@PAUTSilentHillRP_LocationEntry@@@detail@opt@@YAXPAUTSilentHillRP_LocationEntry@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b3cc10 ??$DestroyOpt@PAUTSilentHillRP_Mode@@@detail@opt@@YAXPAUTSilentHillRP_Mode@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b3cc60 ??$UninitializedCopyOpt@PAUTSilentHillRP_LocationEntry@@PAU1@@detail@opt@@YAXPAUTSilentHillRP_LocationEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b3cd30 ??$UninitializedCopyOpt@PAUTSilentHillRP_Mode@@PAU1@@detail@opt@@YAXPAUTSilentHillRP_Mode@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b3d470 ??$Move@PAUTSilentHillRP_LocationEntry@@PAU1@@opt@@YAXPAUTSilentHillRP_LocationEntry@@00@Z
// FUNCTION: SHH360 0x82b3d4d0 ??$Move@PAUTSilentHillRP_Mode@@PAU1@@opt@@YAXPAUTSilentHillRP_Mode@@00@Z
// FUNCTION: SHH360 0x82b3de78 ??1TSilentHillRichPresenceDatabase@@QAA@XZ
// FUNCTION: SHH360 0x82b3e038 ?Reserve@?$TArray@UTSilentHillRP_LocationEntry@@@@QAAXH@Z
// FUNCTION: SHH360 0x82b3e128 ?Reserve@?$TArray@UTSilentHillRP_Mode@@@@QAAXH@Z
// FUNCTION: SHH360 0x82b3e5b0 ?AddAndGet@?$TArray@UTSilentHillRP_LocationEntry@@@@QAAAAUTSilentHillRP_LocationEntry@@ABU2@@Z
// FUNCTION: SHH360 0x82b3e5f0 ?AddAndGet@?$TArray@UTSilentHillRP_Mode@@@@QAAAAUTSilentHillRP_Mode@@ABU2@@Z
// FUNCTION: SHH360 0x82b3e6f0 ??$XML_SerializationDelegate@UTSilentHillRP_Mode@@@@YAXAAUTSilentHillRP_Mode@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82b3e750 ??$XML_SerializationDelegate@UTSilentHillRP_LocationEntry@@@@YAXAAUTSilentHillRP_LocationEntry@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82b3ec50 ??$XML_ElementList@UTSilentHillRP_Mode@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_Mode@@@@H@Z
// FUNCTION: SHH360 0x82b3f1f0 ??$XML_ElementList@UTSilentHillRP_LocationEntry@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_LocationEntry@@@@H@Z
// FUNCTION: SHH360 0x82b3f4a0 ??$Serialize@UTSilentHillRichPresenceDatabase@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillRichPresenceDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82b3f618 ??$Serialize@UTSilentHillRichPresenceDatabase@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillRichPresenceDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82b3f688 ??$Deserialize@UTSilentHillRichPresenceDatabase@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillRichPresenceDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82b3e320 ?SlayEd_QueryDrawInfo@ISilentHillRichPresence@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z
// FUNCTION: SHH360 0x82b3bab8 static ValidateName

// FUNCTION: SHH360 0x83197e38 static ??__E__s_ISilentHillRichPresenceScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83197ea8 static ??__E?m_Database@ISilentHillRichPresence@@0UTSilentHillRichPresenceDatabase@@A@@YAXXZ
// FUNCTION: SHH360 0x83197ee0 static ??__E?m_dRichPresenceList@ISilentHillRichPresence@@0U?$TArray@PBD@@A@@YAXXZ
// FUNCTION: SHH360 0x83197f50 static ??__E?m_dLocationList@ISilentHillRichPresence@@0U?$TArray@PBD@@A@@YAXXZ
// FUNCTION: SHH360 0x832e0948 static ??__F__s_ISilentHillRichPresenceScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0958 static ??__F?m_dRichPresenceList@ISilentHillRichPresence@@0U?$TArray@PBD@@A@@YAXXZ
// FUNCTION: SHH360 0x832e0968 static ??__F?m_dLocationList@ISilentHillRichPresence@@0U?$TArray@PBD@@A@@YAXXZ
// FUNCTION: SHH360 0x832e0978 static ??__F?m_Database@ISilentHillRichPresence@@0UTSilentHillRichPresenceDatabase@@A@@YAXXZ
