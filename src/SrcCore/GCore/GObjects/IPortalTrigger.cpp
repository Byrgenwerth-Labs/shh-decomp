// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#include "StdDynArray.hpp"
#include <Slayer\standard\TPropertySystem.h>
#include "IPortalTrigger.h"
#include "InstanceManager.h"
#include "StdAssert.h"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRTTI.h"
#include "GO.h"
// include: c:\slayer\PC
void L_ConvertSeparators_MakeLowerCase(char* buffer);
TArray<TString> TSectorPortalEntry::s_dLevelSectorPortalList; // GLOBAL: SHH 0x11a932a8
#include "../../../Slayer/Engine/eGraphics/Scene/RndWorld.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndSector.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndPortal.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
TSectorPortalEntry::TSectorPortalEntry() : m_IsEnabled(true), m_SectorIndex(-1) // FUNCTION: SHH 0x102b3a80 // FUNCTION: SHH360 0x823928a0
{
}
void TSectorPortalEntry::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x102b3af0 // FUNCTION: SHH360 0x82394c78
{
	if (s_dLevelSectorPortalList.Length() == 0)
		s_dLevelSectorPortalList.Add(TString("<None>"));

	if (TGO::RunningEditor())
		pScriptDef->Prop_AddDynDrpStr("Portal", m_PortalName, 0, s_dLevelSectorPortalList);
	else
		pScriptDef->Prop_AddStr("Portal", m_PortalName, 0);
}





void TSectorPortalEntry::ClearLevelSectorPortalList() // FUNCTION: SHH 0x102b3bc0 // Retail reserves additional stack space around the clear call. // FUNCTION: SHH360 0x82393c90
{
	s_dLevelSectorPortalList.Clear();
}



void TSectorPortalEntry::AddLevelSectorPortal(const TString& sectorPortalIDString) // FUNCTION: SHH 0x102b3be0 // FUNCTION: SHH360 0x82394d18
{
	s_dLevelSectorPortalList.Add(sectorPortalIDString);
}


INSTANCE_IMPLEMENT(IPortalTrigger, IEntity) // FUNCTION: SHH 0x102b3c00 // FUNCTION: SHH 0x102b3c10 // FUNCTION: SHH 0x102b3c20 // FUNCTION: SHH 0x102b3c30 // FUNCTION: SHH 0x102b3c40 // FUNCTION: SHH360 0x82392900 // FUNCTION: SHH360 0x82392910 // FUNCTION: SHH360 0x82392920 // FUNCTION: SHH360 0x82392928 // FUNCTION: SHH360 0x82392938


IPortalTrigger::IPortalTrigger() // FUNCTION: SHH 0x102b3c80 // FUNCTION: SHH360 0x82393ca0
{
}


IPortalTrigger::~IPortalTrigger() // FUNCTION: SHH 0x102b3ce0 // FUNCTION: SHH360 0x82393e30
{
}


const char* IPortalTrigger::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x102b3d40
{
	return "PortalTrigger";
}


void IPortalTrigger::Prop_Serialize() // FUNCTION: SHH 0x102b3d50 // FUNCTION: SHH360 0x82395190
{
	Parent::Prop_Serialize();

	TProperty* pProperty = GetClassScriptDef()->Prop_AddGrpList_("Portal List", m_dSectorPortalList, 256, 0, __FILE__, __LINE__);
	pProperty->nSlayEdPropType = 1;
	pProperty->SetHelpText("List of portals that will be triggered/untriggered.");
}



void IPortalTrigger::InitInLevel() // FUNCTION: SHH 0x102b3dc0 // FUNCTION: SHH360 0x82393e78
{
	Parent::InitInLevel();

	LinkSectors();
	UpdatePortals();
}



void IPortalTrigger::LinkSectors() // FUNCTION: SHH 0x102b3df0 // FUNCTION: SHH360 0x82393548
{
	TResource<TRndWorld>& World = TRndWorld::GetWorld();
	if (!World.IsPtrValid())
		return;

	TRndWorld* pWorld = &*World;

	const TArray<TString>& dSectorNames = pWorld->GetSectorFileNames();

	enum { SECTOR_NAME_LENGTH = 256 };
	char SectorName[SECTOR_NAME_LENGTH];
	TIDString SectorString;

	for (int i = 0, Count = m_dSectorPortalList.Length(); i < Count; ++i)
	{
		TSectorPortalEntry& PortalEntry = m_dSectorPortalList[i];

		const char* pPortalName = StrChr(*PortalEntry.m_PortalName, ':');
		if (!pPortalName)
		{
			Warning(WARNING_LevelDesign, TString("IPortalTrigger %s is trying to use a portal that is named incorrectly. Portal name: \"%s\".", *m_instanceName.ToString(), *PortalEntry.m_PortalName));
			continue;
		}

		int SectorNameLength = pPortalName - *PortalEntry.m_PortalName;
		ASSERT(SectorNameLength < SECTOR_NAME_LENGTH);
		StrNCpy(SectorName, *PortalEntry.m_PortalName, SectorNameLength);
		SectorName[SectorNameLength] = '\0';


		L_ConvertSeparators_MakeLowerCase(SectorName);

		SectorString = TIDString(SectorName);

		for (int j = 0; j < pWorld->GetNumOfSectors(); ++j)
		{
			if (SectorString == TIDString(*dSectorNames[j]))
			{
				PortalEntry.m_PortalNameId = TIDString(pPortalName + 1);
				PortalEntry.m_SectorIndex = j;
				break;
			}
		}

		if (PortalEntry.m_SectorIndex != -1)
		{



			int streamGroup = IStandard->base.pIF->Stream()->GetStreamGroupIndexFromSectorName(SectorName);
			IStandard->base.pIF->Res()->BeginStreamGroup(streamGroup);

			TResource_Base* pRes = IStandard->base.pIF->pRes->FindResource(SectorString, 1);

			if (pRes && (pRes->m_flags & 0x20))
			{







				IStandard->base.pIF->pStreamMgr->RegisterInstanceCallback(pRes, this, NULL, StreamingCallbackLoad, StreamingCallbackActivate, StreamingCallbackDeactivate, StreamingCallbackUnload);
			}

			IStandard->base.pIF->Res()->EndStreamGroup();
		}
	}
}



void IPortalTrigger::UpdatePortals() // FUNCTION: SHH 0x102b43b0 // FUNCTION: SHH360 0x82393080
{




	TResource<TRndWorld>& world = TRndWorld::GetWorld();


	if (!world.IsPtrValid())
		return;
	TRndWorld& rndWorld = *world;

	for (unsigned int i = 0; i < m_dSectorPortalList.Length(); i++)
	{

		TSectorPortalEntry& entry = m_dSectorPortalList.At(i);


		if (entry.m_SectorIndex == -1)
			continue;
		const TResource<TRndSector> Sector = rndWorld.GetSector(entry.m_SectorIndex, false);



		if (!Sector.IsPtrValid())
			continue;

		TRndPortal* pPortal = Sector.GetPtr()->GetPortal(entry.m_PortalNameId);
		if (pPortal) pPortal->SetActive(entry.m_IsEnabled);
	}
}



void IPortalTrigger::Trigger() // FUNCTION: SHH 0x102b44f0 // FUNCTION: SHH360 0x82393200
{

	for (unsigned int i = 0; i < m_dSectorPortalList.Length(); ++i)
	{
		TSectorPortalEntry& entry = m_dSectorPortalList.At(i);
		entry.m_IsEnabled = true;
	}

	UpdatePortals();
}


void IPortalTrigger::UnTrigger() // FUNCTION: SHH 0x102b4550 // FUNCTION: SHH360 0x823932c0
{

	for (unsigned int i = 0; i < m_dSectorPortalList.Length(); ++i)
	{
		TSectorPortalEntry& entry = m_dSectorPortalList.At(i);
		entry.m_IsEnabled = false;
	}

	UpdatePortals();
}



void IPortalTrigger::StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x102b45b0 // FUNCTION: SHH360 0x82392978
{
}



void IPortalTrigger::StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x102b45c0 // FUNCTION: SHH360 0x82393380
{
	IPortalTrigger* pPortalTrigger = static_cast<IPortalTrigger*>(pThisInstance);
	ASSERT(pPortalTrigger);

	pPortalTrigger->UpdatePortals();
}



void IPortalTrigger::StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x102b4610 // FUNCTION: SHH360 0x82392980
{
}



void IPortalTrigger::StreamingCallbackUnload(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x102b4620 // FUNCTION: SHH360 0x82392988
{
}













struct TArchive;
struct TProperty;
struct TRTTI;

struct TSectorPortalEntry;

// FUNCTION: SHH 0x102b4a70 ??0?$TArray@UTSectorPortalEntry@@@@QAE@XZ // FUNCTION: SHH360 0x82392b10
template TArray<TSectorPortalEntry>::TArray();
// FUNCTION: SHH 0x102b4af0 ??1?$TArray@UTSectorPortalEntry@@@@UAE@XZ // FUNCTION: SHH360 0x82393928
template TArray<TSectorPortalEntry>::~TArray();
// FUNCTION: SHH 0x102b4bf0 ?OnHeapSwitch@?$TArray@UTSectorPortalEntry@@@@UAEXXZ // FUNCTION: SHH360 0x82392b68
template void TArray<TSectorPortalEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x102b4c30 ?OnHeapReset@?$TArray@UTSectorPortalEntry@@@@UAEXXZ // FUNCTION: SHH360 0x823939c8
template void TArray<TSectorPortalEntry>::OnHeapReset();
// FUNCTION: SHH 0x102b4d40 ?At@?$TArray@UTSectorPortalEntry@@@@QAEAAUTSectorPortalEntry@@H@Z // FUNCTION: SHH360 0x82392bb0
template TSectorPortalEntry& TArray<TSectorPortalEntry>::At(int);
// FUNCTION: SHH 0x102b4e30 ??$Destroy@PAUTSectorPortalEntry@@@opt@@YAXPAUTSectorPortalEntry@@0@Z // FUNCTION: SHH360 0x823933d0
template void opt::Destroy<TSectorPortalEntry*>(TSectorPortalEntry*, TSectorPortalEntry*);
// FUNCTION: SHH 0x102b5e70 ?SetLength@?$TArray@UTSectorPortalEntry@@@@QAEXHABUTSectorPortalEntry@@@Z // FUNCTION: SHH360 0x82394af8
template void TArray<TSectorPortalEntry>::SetLength(int, TSectorPortalEntry const&);
// FUNCTION: SHH 0x102b5fb0 ?Add@?$TArray@UTSectorPortalEntry@@@@QAEHABUTSectorPortalEntry@@@Z // FUNCTION: SHH360 0x82394ba0
template int TArray<TSectorPortalEntry>::Add(TSectorPortalEntry const&);
// FUNCTION: SHH 0x102b6190 ?Remove@?$TArray@UTSectorPortalEntry@@@@QAE_NH@Z // FUNCTION: SHH360 0x82393aa8
template bool TArray<TSectorPortalEntry>::Remove(int);
// FUNCTION: SHH 0x102b62f0 ?Erase@?$TArray@UTSectorPortalEntry@@@@QAEXPAUTSectorPortalEntry@@0@Z // FUNCTION: SHH360 0x82393400
template void TArray<TSectorPortalEntry>::Erase(TSectorPortalEntry*, TSectorPortalEntry*);
// FUNCTION: SHH 0x102b63e0 ?Expand@?$TArray@UTSectorPortalEntry@@@@AAEXH@Z // FUNCTION: SHH360 0x823944e8
template void TArray<TSectorPortalEntry>::Expand(int);
// FUNCTION: SHH 0x102b6480 ?MoveToNewBuffer@?$TArray@UTSectorPortalEntry@@@@AAEXXZ // FUNCTION: SHH360 0x82393b08
template void TArray<TSectorPortalEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x102b6500 ?SetAllocLength@?$TArray@UTSectorPortalEntry@@@@QAEXH@Z // FUNCTION: SHH360 0x82393b98
template void TArray<TSectorPortalEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x102b6670 ?Allocate@?$TArray@UTSectorPortalEntry@@@@CAPAUTSectorPortalEntry@@H@Z // FUNCTION: SHH360 0x82392e48
template TSectorPortalEntry* TArray<TSectorPortalEntry>::Allocate(int);
// FUNCTION: SHH 0x102b4d00 ??_G?$TArray@UTSectorPortalEntry@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82393a58

// FUNCTION: SHH 0x102b5240 ??1?$TProperty_GroupList@UTSectorPortalEntry@@@@UAE@XZ // FUNCTION: SHH360 0x823945f8
template TProperty_GroupList<TSectorPortalEntry>::~TProperty_GroupList();
// FUNCTION: SHH 0x102b52d0 ?GetTypeInfo@?$TProperty_GroupList@UTSectorPortalEntry@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82394900
template TTypeInfoPrim TProperty_GroupList<TSectorPortalEntry>::GetTypeInfo()const ;
// FUNCTION: SHH 0x102b5300 ?IsTypeOf@?$TProperty_GroupList@UTSectorPortalEntry@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82394938
template bool TProperty_GroupList<TSectorPortalEntry>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x102b5380 ?GetParentTypeInfo@?$TProperty_GroupList@UTSectorPortalEntry@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82394800
template TTypeInfoPrim TProperty_GroupList<TSectorPortalEntry>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x102b53b0 ?GetTypeName@?$TProperty_GroupList@UTSectorPortalEntry@@@@UAEPBDXZ // FUNCTION: SHH360 0x82394690
template char const* TProperty_GroupList<TSectorPortalEntry>::GetTypeName();
// FUNCTION: SHH 0x102b53d0 ?NewProperty@?$TProperty_GroupList@UTSectorPortalEntry@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823949c8
template TProperty* TProperty_GroupList<TSectorPortalEntry>::NewProperty()const ;
// FUNCTION: SHH 0x102b54b0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTSectorPortalEntry@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x823946a0
template void* TProperty_GroupList<TSectorPortalEntry>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x102b54e0 ?GetValue@?$TProperty_GroupList@UTSectorPortalEntry@@@@UBEPAUTSectorPortalEntry@@QAXF@Z // FUNCTION: SHH360 0x823946b0
template TSectorPortalEntry* TProperty_GroupList<TSectorPortalEntry>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x102b5580 ?SetValue@?$TProperty_GroupList@UTSectorPortalEntry@@@@UAEXPAXABQAUTSectorPortalEntry@@F@Z // FUNCTION: SHH360 0x82394838
template void TProperty_GroupList<TSectorPortalEntry>::SetValue(void*, TSectorPortalEntry* const&, short);
// FUNCTION: SHH 0x102b5680 ?SerializeList@?$TProperty_GroupList@UTSectorPortalEntry@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x82394f48
template void TProperty_GroupList<TSectorPortalEntry>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x102b57c0 ?SerializeItem@?$TProperty_GroupList@UTSectorPortalEntry@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82394748
template void TProperty_GroupList<TSectorPortalEntry>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102b5820 ?ConstrainItem@?$TProperty_GroupList@UTSectorPortalEntry@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x823947b8
template void TProperty_GroupList<TSectorPortalEntry>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x102b5860 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82395068
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TSectorPortalEntry>, TSectorPortalEntry, TProperty_GroupInterface, TSectorPortalEntry*>::NewProperty()const ;
// FUNCTION: SHH 0x102b5910 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x823950e0
template int TPropertyTemplateBase<TProperty_GroupList<TSectorPortalEntry>, TSectorPortalEntry, TProperty_GroupInterface, TSectorPortalEntry*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x102b59e0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x82394408
template void TPropertyTemplateBase<TProperty_GroupList<TSectorPortalEntry>, TSectorPortalEntry, TProperty_GroupInterface, TSectorPortalEntry*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x102b5a20 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x82394048
template int TPropertyTemplateBase<TProperty_GroupList<TSectorPortalEntry>, TSectorPortalEntry, TProperty_GroupInterface, TSectorPortalEntry*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x102b5a60 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x82394078
template void TPropertyTemplateBase<TProperty_GroupList<TSectorPortalEntry>, TSectorPortalEntry, TProperty_GroupInterface, TSectorPortalEntry*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x102b5ac0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823940d8
template void TPropertyTemplateBase<TProperty_GroupList<TSectorPortalEntry>, TSectorPortalEntry, TProperty_GroupInterface, TSectorPortalEntry*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102b5b40 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x82394110
template void TPropertyTemplateBase<TProperty_GroupList<TSectorPortalEntry>, TSectorPortalEntry, TProperty_GroupInterface, TSectorPortalEntry*>::Constrain(void*, short);
// FUNCTION: SHH 0x102b5bf0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTSectorPortalEntry@@@@QAX@Z // FUNCTION: SHH360 0x823941b0
template TArray<TSectorPortalEntry>& TPropertyTemplateBase<TProperty_GroupList<TSectorPortalEntry>, TSectorPortalEntry, TProperty_GroupInterface, TSectorPortalEntry*>::GetList(void* const)const ;
// FUNCTION: SHH 0x102b5c50 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTSectorPortalEntry@@QAXF@Z // FUNCTION: SHH360 0x82394230
template TSectorPortalEntry& TPropertyTemplateBase<TProperty_GroupList<TSectorPortalEntry>, TSectorPortalEntry, TProperty_GroupInterface, TSectorPortalEntry*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x102b5d10 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x82394358
template bool TPropertyTemplateBase<TProperty_GroupList<TSectorPortalEntry>, TSectorPortalEntry, TProperty_GroupInterface, TSectorPortalEntry*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x102b6200 ??$rtti_cast@U?$TProperty_GroupList@UTSectorPortalEntry@@@@@@YAPAU?$TProperty_GroupList@UTSectorPortalEntry@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823942e8
template TProperty_GroupList<TSectorPortalEntry>* rtti_cast<TProperty_GroupList<TSectorPortalEntry> >(TRTTI*);

// FUNCTION: SHH 0x102b5d90 ??_G?$TProperty_GroupList@UTSectorPortalEntry@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82394a38

// FUNCTION: SHH 0x102b5260 ??1TSectorPortalEntry@@QAE@XZ // FUNCTION: SHH360 0x82392c38
// FUNCTION: SHH 0x102b5dd0 ??4TSectorPortalEntry@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82392c70
// FUNCTION: SHH 0x102b5e30 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82394468
// FUNCTION: SHH 0x102b6270 ??0TSectorPortalEntry@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82392d58
// FUNCTION: SHH 0x102b66c0 ??$UninitializedCopy@PAUTSectorPortalEntry@@PAU1@@opt@@YAXPAUTSectorPortalEntry@@00@Z // FUNCTION: SHH360 0x823934e8
// FUNCTION: SHH 0x102b6780 ??$MoveOpt@PAUTSectorPortalEntry@@PAU1@@detail@opt@@YAXPAUTSectorPortalEntry@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82392fe0
// FUNCTION: SHH 0x102b6870 ?CreateInstance@?$TScriptDefTemplate@UIPortalTrigger@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823929e8
// FUNCTION: SHH 0x102b69f0 ?GetTypeInfo@?$TScriptDefTemplate@UIPortalTrigger@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82392ec0
// FUNCTION: SHH 0x102b6a20 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPortalTrigger@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82393eb8
// FUNCTION: SHH 0x102b6bc0 ??_E?$TScriptDefTemplate@UIPortalTrigger@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82392ac0

// FUNCTION: SHH 0x102b4a30 ??_EIPortalTrigger@@UAEPAXI@Z // FUNCTION: SHH360 0x82394590
// FUNCTION: SHH 0x102b4ee0 ??$Prop_AddGrpList__@UTSectorPortalEntry@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTSectorPortalEntry@@@@FG0H@Z // FUNCTION: SHH360 0x82394d28

// FUNCTION: SHH360 0x823928f8 ??1?$TScriptDefTemplate@UIPortalTrigger@@@@UAA@XZ
// FUNCTION: SHH360 0x82392990 ??0?$TScriptDefTemplate@UIPortalTrigger@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x823929d8 ?GetRTTIName@IPortalTrigger@@SAPBDXZ
// FUNCTION: SHH360 0x82392b88 ?Length@?$TArray@UTSectorPortalEntry@@@@QBAHXZ
// FUNCTION: SHH360 0x82392b90 ?Begin@?$TArray@UTSectorPortalEntry@@@@QAAPAUTSectorPortalEntry@@XZ
// FUNCTION: SHH360 0x82392b98 ?End@?$TArray@UTSectorPortalEntry@@@@QAAPAUTSectorPortalEntry@@XZ
// FUNCTION: SHH360 0x82392dd8 ??_GTSectorPortalEntry@@QAAPAXI@Z
// FUNCTION: SHH360 0x82392e38 ?IsPtrType@?$type_utils@UTSectorPortalEntry@@@@SA_NXZ
// FUNCTION: SHH360 0x82392e40 ?IsInGlobalHeap@?$type_utils@UTSectorPortalEntry@@@@SA_NABUTSectorPortalEntry@@@Z
// FUNCTION: SHH360 0x82392e70 ??$placement_new@UTSectorPortalEntry@@U1@@@YAPAUTSectorPortalEntry@@PAXABU0@@Z
// FUNCTION: SHH360 0x82392e88 ?GetRTTI@IPortalTrigger@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82392ef8 ??A?$TArray@UTSectorPortalEntry@@@@QAAAAUTSectorPortalEntry@@H@Z
// FUNCTION: SHH360 0x82392f00 ??$DestroyOpt@PAUTSectorPortalEntry@@@detail@opt@@YAXPAUTSectorPortalEntry@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82392f58 ??$UninitializedCopyOpt@PAUTSectorPortalEntry@@PAU1@@detail@opt@@YAXPAUTSectorPortalEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82393518 ??$Move@PAUTSectorPortalEntry@@PAU1@@opt@@YAXPAUTSectorPortalEntry@@00@Z
// FUNCTION: SHH360 0x82393fb0 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x82394008 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x82394220 ?GetRTTIName@?$TProperty_GroupList@UTSectorPortalEntry@@@@SAPBDXZ
// FUNCTION: SHH360 0x823942b0 ?GetRTTI@?$TProperty_GroupList@UTSectorPortalEntry@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82394650 ??0?$TProperty_GroupList@UTSectorPortalEntry@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x82394ab8 ??0?$TProperty_GroupList@UTSectorPortalEntry@@@@QAA@XZ
// FUNCTION: SHH360 0x82395188 ??$Prop_AddGrpList_@UTSectorPortalEntry@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTSectorPortalEntry@@@@FG0H@Z
// FUNCTION: SHH360 0x82392968 ?SlayEd_QueryDrawSpriteID@IPortalTrigger@@QAAPBDXZ

// FUNCTION: SHH360 0x8318dd98 static ??__E?s_dLevelSectorPortalList@TSectorPortalEntry@@2U?$TArray@UTString@@@@A@@YAXXZ
// FUNCTION: SHH360 0x8318de08 static ??__E__s_IPortalTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de0e0 static ??__F__s_IPortalTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de0f0 static ??__F?s_dLevelSectorPortalList@TSectorPortalEntry@@2U?$TArray@UTString@@@@A@@YAXXZ
