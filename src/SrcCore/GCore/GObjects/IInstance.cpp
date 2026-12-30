#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "StdFile.h"
#include "StdSimple.h"
#include "TProperty.h"
#include "InstanceProperties.h"
#include "IInstance.h"
#include "InstanceManager.h"

struct TScriptDef;
namespace InstanceTemplates { struct TXMLPropertyTemplate; }

int IInstance::sm_nLastID = 0;
unsigned int IInstance::sm_nSceneArchiveVersion = Version_GetTech();
const TMatrix4* IInstance::sm_pCameraTransform = 0;
const TMatrix4* IInstance::sm_pPlayerTransform = 0;

static const char* g_szDefaultTemplateName = "[None]";

INSTANCE_IMPLEMENT_ROOT(IInstance) // FUNCTION: SHH 0x10334840 // FUNCTION: SHH 0x10334850 // FUNCTION: SHH 0x10334860 // FUNCTION: SHH 0x10334870 // FUNCTION: SHH 0x10334880 // FUNCTION: SHH360 0x823fb010 // FUNCTION: SHH360 0x823fb020 // FUNCTION: SHH360 0x823fb030 // FUNCTION: SHH360 0x823fb038 // FUNCTION: SHH360 0x823fb048

IInstance::IInstance() // FUNCTION: SHH 0x103348c0 // FUNCTION: SHH360 0x823fbee8
{
	id = -1;
	managerFlags = 0;
	m_templateName = TIDStringLiteral(g_szDefaultTemplateName);
#ifndef _XBOX
	unk24 = 0;
#endif
}

IInstance::~IInstance() // FUNCTION: SHH 0x103349b0 // FUNCTION: SHH360 0x823fb9a0
{
}

void IInstance::SetManagerFlags(unsigned int newManagerFlags) // FUNCTION: SHH 0x10334a30 // FUNCTION: SHH360 0x823fb0f0
{
	managerFlags = newManagerFlags;
}

void* IInstance::Prop_GetPropertyDataPtr() // FUNCTION: SHH 0x10334a50 // FUNCTION: SHH360 0x823fb0f8
{
	return this;
}

void* IInstance::Prop_GetPropertyDataPtrDefault() // FUNCTION: SHH 0x10334a60 // FUNCTION: SHH360 0x823fb100
{
	return GetScriptDef()->GetDefaultInstance();
}

TArray<TProperty *>& IInstance::Prop_GetPropertyArray() // FUNCTION: SHH 0x10334a90 // FUNCTION: SHH360 0x823fb140
{
	return GetScriptDef()->GetPropertyArray();
}

TProperty* IInstance::Prop_FindProperty(const char* pszDesc) // FUNCTION: SHH 0x10334ac0 // FUNCTION: SHH360 0x823fb180
{
	return GetScriptDef()->FindProperty(pszDesc, false);
}

int IInstance::NewID() // FUNCTION: SHH 0x10334b00 // FUNCTION: SHH360 0x823fb1d0
{
	SetID(sm_nLastID + 1);
	ResetNameToDefault();
	return id;
}

void IInstance::SetID(int nID) // FUNCTION: SHH 0x10334b40 // FUNCTION: SHH360 0x823fb230
{
	id = nID;
	if (sm_nLastID < id)
	{
		sm_nLastID = id;
	}
}

void IInstance::ResetNameToDefault() // FUNCTION: SHH 0x10334b70 // FUNCTION: SHH360 0x823fb250
{
	m_instanceName = GetDefaultName();
}

TIDString IInstance::GetDefaultName() // FUNCTION: SHH 0x10334be0 // FUNCTION: SHH360 0x823fb2a8
{
	return GetScriptDef()->BuildDefaultName(id);
}

void IInstance::OnNew() // FUNCTION: SHH 0x10334c30 // FUNCTION: SHH360 0x823fb310
{
}

bool IInstance::IsDefaultTemplateProperty(const TProperty* prop) // FUNCTION: SHH 0x10335500 // FUNCTION: SHH360 0x823fc0c8
{
	const InstanceTemplates::TXMLPropertyTemplate* pTemplate = FindPropertyTemplate(m_templateName);
	if (pTemplate)
	{
		return pTemplate->IsDefaultProperty(prop, Prop_GetPropertyDataPtr());
	}
	return false;
}

#include "GO.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "TXMLPropertyFormatter.hpp"
#include "XMLDataLoader.hpp"












void IInstance::Prop_Serialize() // FUNCTION: SHH 0x10334c40 // MATCH-PENDING: R17, XML_Deserialize uses !StrICmp and nested tests. X360 separates the tests but does not establish the comparison spelling. // FUNCTION: SHH360 0x823fd9e0
{
	GetClassScriptDef()->Prop_AddInt("ID", id, 0x18, -1, 2000000000);
	GetClassScriptDef()->Prop_AddIDStr("Name", m_instanceName, 8);

	const char* scriptName = GetScriptName();
	InstanceTemplates::TXMLPropertyTemplateContainer& container = GetScriptDef()->GetPropertyTemplateContainer();
	container.m_instance = this;

	TString templateFilename;
	templateFilename.Set("gameinfo\\templates\\%sProperties.xml", scriptName);
	TFileName xmlFile(templateFilename, LOWERCASE);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_XML, 0);
		if (TXMLDataLoader::XML_Deserialize(*TString("%sTemplates", scriptName), container, xmlFile, true))
		{
			container.XML_PostSerialize();
			Log(TString("Loaded XML Templates for %s", scriptName));
		}
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_XML, 0);
		if (TXMLDataLoader::XML_Deserialize(*TString("%sTemplates", scriptName), container, xmlFile, true))
		{
			container.XML_PostSerialize();
			Log(TString("Loaded XML Templates for %s", scriptName));
		}
	}

#ifdef _XBOX
	GetClassScriptDef()->Prop_AddIDStr("Template", m_templateName, 0);
#else
	static TArray<TIDString> templateNames;
	static TIDString none_id = TIDStringLiteral(g_szDefaultTemplateName);
	templateNames.Clear();
	templateNames.Add(none_id);

	static TArray<TScriptDef*> scriptDefs;
	scriptDefs.Clear();
	for (TScriptDef* pDef = GetScriptDef(); pDef; pDef = pDef->m_pScriptDefParent)
	{
		scriptDefs.Add(pDef);
	}
	for (int i = scriptDefs.Length() - 1; i >= 0; --i)
	{
		const InstanceTemplates::TXMLPropertyTemplateContainer& c = scriptDefs[i]->GetPropertyTemplateContainer();
		for (int j = 0; j < c.m_templates.Length(); ++j)
		{
			templateNames.Add(c.m_templates.At(j).GetName());
		}
	}

	GetClassScriptDef()->Prop_AddDrpIDStr("Template", m_templateName, 0x40, templateNames)->nSlayEdPropType = 2;
#endif
}





void IInstance::AssignTemplateProperties() // FUNCTION: SHH 0x10335230 // FUNCTION: SHH360 0x823fc658
{
	static TIDString none_id = TIDStringLiteral(g_szDefaultTemplateName);
	if (m_templateName == none_id)
	{
		IInstance* pDefault = GetScriptDef()->GetDefaultInstance();
		for (TScriptDef* pDef = GetScriptDef(); pDef; pDef = pDef->m_pScriptDefParent)
		{
			pDef->GetPropertyTemplateContainer().SetDefaults(this, pDefault);
		}
	}
	if (const InstanceTemplates::TXMLPropertyTemplate* pTemplate = FindPropertyTemplate(m_templateName))
	{
		pTemplate->SetData(Prop_GetPropertyDataPtr());
	}
}

const InstanceTemplates::TXMLPropertyTemplate* IInstance::FindPropertyTemplate(const TIDString& name) // FUNCTION: SHH 0x103353c0 // FUNCTION: SHH360 0x823fbfe8
{
	static TIDString none_id = TIDStringLiteral(g_szDefaultTemplateName);
	if (name == none_id)
		return 0;
	for (TScriptDef* pDef = GetScriptDef(); pDef; pDef = pDef->m_pScriptDefParent)
	{
		const InstanceTemplates::TXMLPropertyTemplate* pTemplate = pDef->GetPropertyTemplateContainer().FindTemplate(name);
		if (pTemplate)
			return pTemplate;
	}
	return 0;
}








void IInstance::Serialize(TArchive& aArchive) { // FUNCTION: SHH 0x10335550 // FUNCTION: SHH360 0x823fb318
	CRASH_TRACE();

	TPropertyHandler::Serialize(aArchive);
	SerializeClass(aArchive);
}


void IInstance::SerializeProperties(TArchive& aArchive) { // FUNCTION: SHH 0x103355e0 // FUNCTION: SHH360 0x823fc790
	CRASH_TRACE();

	TPropertyHandler::SerializeProperties(aArchive);

	if (aArchive.IsReading())
	{
		CRASH_TRACE();

		SetID(GetID());
		AssignTemplateProperties();
	}
}


void IInstance::SerializeClass(TArchive& aArchive) // FUNCTION: SHH 0x103356d0 // FUNCTION: SHH360 0x823fb390
{
}

void IInstance::SerializeHierarchy(TArchive& aArchive) // FUNCTION: SHH 0x103356e0 // FUNCTION: SHH360 0x823fb398
{
}

IInstance* IInstance::Duplicate() // FUNCTION: SHH 0x103356f0 // FUNCTION: SHH360 0x823fb3a0
{
	IInstance* pDuplicate = 0;

	const TStdFileHandle* fileHandle1 = StdFile::MemoryFileOpen(WriteAccess, 0, 0);
	TArchiveWriteFile tempWrite(fileHandle1, false);
	Serialize(tempWrite);

	pDuplicate = GetDuplicationScriptDef()->CreateInstance();

	const TStdFileHandle* fileHandle2 = StdFile::MemoryFileOpen(ReadAccess, StdFile::MemoryFileQueryData(fileHandle1), StdFile::Length(fileHandle1));
	TArchiveReadFile tempRead(fileHandle2, false);
	pDuplicate->Serialize(tempRead);
	pDuplicate->NewID();

	StdFile::MemoryFileClose(fileHandle2);
	StdFile::MemoryFileClose(fileHandle1);

	return pDuplicate;
}

void IInstance::UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes) // FUNCTION: SHH 0x10335870 // FUNCTION: SHH360 0x823fc128
{
	if (nUpdateTypes & 0x10000000)
	{
		if (GetScriptDef()->m_bMayContainPropertyInstances)
		{
			TArray<TProperty*>& aPropertyArray = GetScriptDef()->GetPropertyArray();
			for (int ii = 0, iTotal = aPropertyArray.Length(); ii < iTotal; ++ii)
			{
				aPropertyArray[ii]->UpdateRefLinks(this, (THash<unsigned char*>&)aIDLinkHash, 1);
			}
		}
	}
}

void IInstance::FixupInstancePtrs() // FUNCTION: SHH 0x10335920 // FUNCTION: SHH360 0x823fb4c0
{
}

bool IInstance::IsInstanceRef(IInstance* pInstance, unsigned int nUpdateTypes) // FUNCTION: SHH 0x10335930 // FUNCTION: SHH360 0x823fc1e0
{
	bool bFound = false;
	if (nUpdateTypes & 0x10000000)
	{
		if (GetScriptDef()->m_bMayContainPropertyInstances)
		{
			TArray<TProperty*>& aPropertyArray = GetScriptDef()->GetPropertyArray();
			for (int ii = 0, iTotal = aPropertyArray.Length(); ii < iTotal; ++ii)
			{
				if (aPropertyArray[ii]->IsRef(this, (unsigned char*)pInstance, 1))
				{
					bFound = true;
					break;
				}
			}
		}
	}
	return bFound;
}

void IInstance::UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew, unsigned int nUpdateTypes) // FUNCTION: SHH 0x103359f0 // FUNCTION: SHH360 0x823fc2b8
{
	if (nUpdateTypes & 0x10000000)
	{
		if (GetScriptDef()->m_bMayContainPropertyInstances)
		{
			TArray<TProperty*>& aPropertyArray = GetScriptDef()->GetPropertyArray();
			for (int ii = 0, iTotal = aPropertyArray.Length(); ii < iTotal; ++ii)
			{
				aPropertyArray[ii]->UpdateRef(this, (unsigned char*)pInstanceOld, (unsigned char*)pInstanceNew, 1);
			}
		}
	}
}

void IInstance::AccumulateInstanceRef(TArray<IInstance *>& aInstanceArray, unsigned int nUpdateTypes) // FUNCTION: SHH 0x10335aa0 // FUNCTION: SHH360 0x823fc378
{
	if (nUpdateTypes & 0x10000000)
	{
		if (GetScriptDef()->m_bMayContainPropertyInstances)
		{
			TArray<TProperty*>& aPropertyArray = GetScriptDef()->GetPropertyArray();
			for (int ii = 0, iTotal = aPropertyArray.Length(); ii < iTotal; ++ii)
			{
				aPropertyArray[ii]->AccumulateRef(this, (TArray<unsigned char*>&)aInstanceArray, 1);
			}
		}
	}
}

bool operator<(const IInstance& lhs, const IInstance& rhs) // FUNCTION: SHH 0x10335b50 // FUNCTION: SHH360 0x823fb4c8
{
	return lhs.id < rhs.id;
}

int IInstance::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x103360c0
{
	return 0;
}

void IInstance::SlayEd_PropertyChanged(unsigned int propType) // FUNCTION: SHH 0x103360d0
{
#ifndef _XBOX
	if (propType == 2 && m_templateName != unk28)
	{
		AssignTemplateProperties();
		unk28 = m_templateName;
	}
#endif
}

void IInstance::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10336120
{
}































































TArchive& operator<<(TArchive& aArchive, IInstance*& pInstance) // FUNCTION: SHH 0x10335b70 // FUNCTION: SHH360 0x823fba90
{	CRASH_TRACE();
	TString strName;
	TString strOrig;

	IInstance::SetSceneArchiveVersion(aArchive.version);
	if (aArchive.IsReading())
	{
		aArchive << strName;
		if (TGO::MPDedicatedClient())
		{
			TScriptDef* pDef = TInstanceManager::FindScriptDef(*strName);
			if (pDef && pDef->IsDynamicMultiplayerInstance())
				pInstance = 0;
			else
				pInstance = TInstanceManager::CreateInstance(*strName);
		}
		else
		{
			pInstance = TInstanceManager::CreateInstance(*strName);
		}
		if (!pInstance)
		{
			Warning(WARNING_LevelDesign, TString("Instance type '%s' could not be created. It may be removed from the code base. Tell DaveB or Nathan.", *strName));
		}
	}
	else
	{
		TString temp(pInstance->GetScriptName());
		aArchive << temp;
	}

	if (aArchive.version > 0x20010)
		aArchive.SizePush();























































	if (pInstance)
	{	CRASH_TRACE(); CRASH_TRACE_LABEL(pInstance->GetTypeName());
		pInstance->Serialize(aArchive);
		if (aArchive.IsReading() && pInstance && !strOrig.IsEmpty())
		{
			if (TInstanceManager::BuildName(*strOrig, pInstance->GetID()) == pInstance->m_instanceName)
			{
				pInstance->ResetNameToDefault();
			}
			Log(TString("ID[%d]: Class %s has been changed to %s", pInstance->GetID(), *strOrig, *strName));
		}
	}

	if (aArchive.version > 0x20010)
		aArchive.SizePop();

	return aArchive;
}

// FUNCTION: SHH 0x10336770 ?GetTypeInfo@TDataInterface@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823fb840
// FUNCTION: SHH 0x103367a0 ?GetParentTypeInfo@TDataInterface@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823fb878
// FUNCTION: SHH 0x103367d0 ?GetTypeName@TDataInterface@@UAEPBDXZ // FUNCTION: SHH360 0x823fb088
// FUNCTION: SHH 0x103367f0 ?GetTypeInfo@TPropertyHandler@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823fb8d8
// FUNCTION: SHH 0x10336820 ?GetParentTypeInfo@TPropertyHandler@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823fb910
// FUNCTION: SHH 0x10336850 ?GetTypeName@TPropertyHandler@@UAEPBDXZ // FUNCTION: SHH360 0x823fb8c0
// FUNCTION: SHH 0x10336870 ?IsDefaultTemplateProperty@TPropertyHandler@@UAE_NPBUTProperty@@@Z // FUNCTION: SHH360 0x823fb8d0
// FUNCTION: SHH 0x10336890 ?GetTypeInfo@IInstance@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823fba20
// FUNCTION: SHH 0x103368c0 ?GetParentTypeInfo@IInstance@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823fba58
// FUNCTION: SHH 0x103368f0 ?GetTypeName@IInstance@@UAEPBDXZ // FUNCTION: SHH360 0x823fb9f0
// FUNCTION: SHH 0x10336910 ?IsEditorType@IInstance@@UBE_NXZ // FUNCTION: SHH360 0x823fba00
// FUNCTION: SHH 0x10336920 ?XML_Serialize@IInstance@@UAEXAAUTXMLPropertyTemplate@InstanceTemplates@@@Z // FUNCTION: SHH360 0x823fba08
// FUNCTION: SHH 0x10336930 ?Script_Setup@IInstance@@UAEXXZ // FUNCTION: SHH360 0x823fba10
// FUNCTION: SHH 0x10336940 ?Init@IInstance@@UAE_NXZ // FUNCTION: SHH360 0x823fba18
// FUNCTION: SHH 0x10336950 ?IsExportable@IInstance@@UBE_NXZ
// FUNCTION: SHH 0x10336960 ??_EIInstance@@UAEPAXI@Z // FUNCTION: SHH360 0x823fbf70
// FUNCTION: SHH 0x103369a0 ??1TPropertyHandler@@UAE@XZ // FUNCTION: SHH360 0x823fb948
// FUNCTION: SHH 0x103369c0 ??_GTPropertyHandler@@UAEPAXI@Z // FUNCTION: SHH360 0x823fb958
// FUNCTION: SHH 0x10336a00 ??_GTDataInterface@@UAEPAXI@Z // FUNCTION: SHH360 0x823fb0a8

// FUNCTION: SHH 0x10336a40 ?Clear@?$TArray@UTIDString@@@@QAEXXZ
// FUNCTION: SHH 0x10337890 ?Clear@?$TArray@PAUTScriptDef@@@@QAEXXZ
// FUNCTION: SHH 0x103388e0 ?Reset@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXXZ
// FUNCTION: SHH 0x10338c50 ??$Add@PBUTXMLPropertyTemplate@InstanceTemplates@@@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXPBUTXMLPropertyTemplate@InstanceTemplates@@0@Z
// FUNCTION: SHH 0x10338fd0 ?CreateInstance@?$TScriptDefTemplate@UIInstance@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823fb548
// FUNCTION: SHH 0x10339150 ?GetTypeInfo@?$TScriptDefTemplate@UIInstance@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823fbe48
// FUNCTION: SHH 0x10339180 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInstance@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823fc430

template void TArray<TIDString>::Clear();
template void TArray<TScriptDef*>::Clear();
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::Reset();
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::Add<InstanceTemplates::TXMLPropertyTemplate const*>(InstanceTemplates::TXMLPropertyTemplate const*, InstanceTemplates::TXMLPropertyTemplate const*);
template IInstance* TScriptDefTemplate<IInstance>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IInstance>::GetTypeInfo();
template IInstance* TScriptDefTemplate<IInstance>::CreateDefaultInstance();
// FUNCTION: SHH 0x103389c0 ?Add@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXABU1@@Z
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::Add(TArray<InstanceTemplates::TXMLPropertyTemplate> const&);
// FUNCTION: SHH 0x10338380 ??4?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEAAU0@ABU0@@Z
template TArray<InstanceTemplates::TXMLPropertyTemplate>& TArray<InstanceTemplates::TXMLPropertyTemplate>::operator=(TArray<InstanceTemplates::TXMLPropertyTemplate> const&);

// FUNCTION: SHH 0x10339320 ??_G?$TScriptDefTemplate@UIInstance@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823fb620
// FUNCTION: SHH 0x10338c90 ??$Serialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTArchive@@@Z // FUNCTION: SHH360 0x823fc938
template void TXMLPropertyTextStreamWriter::Serialize<InstanceTemplates::TXMLPropertyTemplateContainer>(TXMLPropertyFormatter&, char const*, InstanceTemplates::TXMLPropertyTemplateContainer&, TArchive&);
// FUNCTION: SHH 0x10337910 ??$Res_DeserializeBinary@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x823fcef8
template void* TXMLDataLoader::Res_DeserializeBinary<InstanceTemplates::TXMLPropertyTemplateContainer>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10337e50 ??$Res_DeserializeText@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x823fcb70
template void* TXMLDataLoader::Res_DeserializeText<InstanceTemplates::TXMLPropertyTemplateContainer>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10338460 ??$XML_DeserializeBinary@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTArchive@@@Z // FUNCTION: SHH360 0x823fcc90
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<InstanceTemplates::TXMLPropertyTemplateContainer>(InstanceTemplates::TXMLPropertyTemplateContainer&, TArchive&);
// FUNCTION: SHH 0x103386b0 ??$XML_DeserializeText@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x823fca10
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<InstanceTemplates::TXMLPropertyTemplateContainer>(char const*, InstanceTemplates::TXMLPropertyTemplateContainer&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x103387e0 ??$XML_SerializeBinary@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTArchive@@@Z // FUNCTION: SHH360 0x823fce18
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<InstanceTemplates::TXMLPropertyTemplateContainer>(InstanceTemplates::TXMLPropertyTemplateContainer&, TArchive&);
// FUNCTION: SHH 0x10338a50 ??$Serialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTArchive@@@Z // FUNCTION: SHH360 0x823fcad8
template void TXMLPropertyFormatter::Serialize<InstanceTemplates::TXMLPropertyTemplateContainer>(char const*, InstanceTemplates::TXMLPropertyTemplateContainer&, TArchive&);
// FUNCTION: SHH 0x10338b60 ??$XML_DeserializeText@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x823fc878
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<InstanceTemplates::TXMLPropertyTemplateContainer>(char const*, InstanceTemplates::TXMLPropertyTemplateContainer&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10338df0 ??$Deserialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x823fc528
template void TXMLPropertyFormatter::Deserialize<InstanceTemplates::TXMLPropertyTemplateContainer>(char const*, InstanceTemplates::TXMLPropertyTemplateContainer&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10336ad0 ??$XML_Deserialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLDataLoader@@SA_NPBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x823fd208
template bool TXMLDataLoader::XML_Deserialize<InstanceTemplates::TXMLPropertyTemplateContainer>(const char*, InstanceTemplates::TXMLPropertyTemplateContainer&, const TFileName&, bool);
// FUNCTION: SHH 0x10337ab0 ??$XML_DeserializeDelegate@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLDataLoader@@SA_NPBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x823fb670
template bool TXMLDataLoader::XML_DeserializeDelegate<InstanceTemplates::TXMLPropertyTemplateContainer>(const char*, InstanceTemplates::TXMLPropertyTemplateContainer&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x10338010 ??$XML_SerializeBinaryOnlyIfNeeded@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLDataLoader@@SAXAAUTXMLPropertyTemplateContainer@InstanceTemplates@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x823fcff8
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<InstanceTemplates::TXMLPropertyTemplateContainer>(InstanceTemplates::TXMLPropertyTemplateContainer&, const TFileName&, unsigned int);

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x823faf88 ??0TCrashDescriptionHelper@@QAA@PBD_N@Z
// FUNCTION: SHH360 0x823fafc8 ??1TCrashDescriptionHelper@@QAA@XZ
// FUNCTION: SHH360 0x823faff0 ?SetSceneArchiveVersion@IInstance@@SAXI@Z
// FUNCTION: SHH360 0x823fb008 ??1?$TScriptDefTemplate@UIInstance@@@@UAA@XZ
// FUNCTION: SHH360 0x823fb078 ??0TDataInterface@@QAA@XZ
// FUNCTION: SHH360 0x823fb098 ??1TDataInterface@@UAA@XZ
// FUNCTION: SHH360 0x823fb4e8 ?SlayEd_Tick@IInstance@@QAAHM@Z
// FUNCTION: SHH360 0x823fb4f0 ?SlayEd_PropertyChanged@IInstance@@QAAXI@Z
// FUNCTION: SHH360 0x823fb4f8 ?SlayEd_QueryDrawInfo@IInstance@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z
// FUNCTION: SHH360 0x823fb500 ??0?$TScriptDefTemplate@UIInstance@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x823fb7d0 ??$Serialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x823fb7e8 ??$Serialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x823fb7f0 ??$Serialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x823fb7f8 ??$Deserialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x823fb810 ??$Deserialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x823fb828 ??$Deserialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x823fb8b0 ??0TPropertyHandler@@QAA@XZ
// FUNCTION: SHH360 0x823fbe80 ??$Deserialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH360 0x8318f3a8 static ??__E?sm_nSceneArchiveVersion@IInstance@@1IA@@YAXXZ
// FUNCTION: SHH360 0x8318f3d0 static ??__E__s_IInstanceScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de650 static ??__Fnone_id@?1??AssignTemplateProperties@IInstance@@QAAXXZ@YAXXZ
// FUNCTION: SHH360 0x832de660 static ??__Fnone_id@?1??FindPropertyTemplate@IInstance@@QAAPBUTXMLPropertyTemplate@InstanceTemplates@@ABUTIDString@@@Z@YAXXZ
// FUNCTION: SHH360 0x832de670 static ??__F__s_IInstanceScriptDef@@YAXXZ
