// cwd-x360: SrcCore\GMesh
// include-x360: ..\..
#ifdef _XBOX
#include <slayer\standard\TXMLPropertyFormatter.h> // FUNCTION: SHH360 0x82e97888 static ValidateName
#endif
#include "GMBoneGroup.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
const TIDString& BONE_GROUP_NAMES(int index) // FUNCTION: SHH 0x10bfebb0 // FUNCTION: SHH360 0x82e98598
{
	static const TIDString BONE_GROUP_NAMES[] = {
		TIDStringLiteral("UpperBody"),
		TIDStringLiteral("Head"),
		TIDStringLiteral("BodyNoRightArm"),
		TIDStringLiteral("BodyNoLeftArm"),
		TIDStringLiteral("RightArm"),
		TIDStringLiteral("LeftArm"),
		TIDStringLiteral("BothArms"),
		TIDStringLiteral("Torso"),
		TIDStringLiteral("Coat"),
		TIDStringLiteral("RightHand"),
		TIDStringLiteral("LeftHand"),
		TIDStringLiteral("Hair"),
		TIDStringLiteral("BothHands"),
		TIDStringLiteral("BothArmsTorso"),
		TIDStringLiteral("BothLegs"),
		TIDStringLiteral("TorsoNoSpine"),
		TIDStringLiteral("EntireBody"),
		TIDStringLiteral("UpperBodyNoSpine"),
		TIDStringLiteral("RightArmHead"),
		TIDStringLiteral("LeftArmHead"),
		TIDStringLiteral("Spine"),
		TIDStringLiteral("BothArmsClavs"),
		TIDStringLiteral("AUX1"),
		TIDStringLiteral("AUX2"),
		TIDStringLiteral("AUX3"),
		TIDStringLiteral("AUX4"),
		TIDStringLiteral("AUX5"),
		TIDStringLiteral("AUX6"),
		TIDString()
	};
	ASSERT(index>=0 && index<sizeof(BONE_GROUP_NAMES)/sizeof(BONE_GROUP_NAMES[0]));
	return BONE_GROUP_NAMES[index];
}
#include "XMLDataLoader.h"
TBoneNameSerializer::TBoneGroupList* TGMBoneGroupFactory::m_pBoneGroupList = 0;
TArray<TGMBoneGroupFactory::TBoneGroupsEntry> TGMBoneGroupFactory::m_boneGroups;

void TBoneNameSerializer::TBoneRef::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10bfeed0 // FUNCTION: SHH360 0x82e9a840
{
	formatter.XML_Attr("Name", m_name);
}

void TBoneNameSerializer::TBoneRef::GetBone(void* skelInst, TCBoneAnimTarget& target) const // FUNCTION: SHH 0x10bfef00 // FUNCTION: SHH360 0x82e97998
{
	target.m_bones[target.m_nBones++] = TAnimationAPI::Skel_GetBoneIndex(skelInst, m_name);
}

void TBoneNameSerializer::TBoneGroup::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10bfef40 // FUNCTION: SHH360 0x82e9b270
{
	formatter.XML_Attr("RootRel", m_rootRel);
	formatter.XML_Attr("Name", m_name);
	formatter.XML_ElementList("BoneName", m_boneNames, 0x7fffffff);
	formatter.XML_ElementList("BoneGroupRef", m_boneGroupRefs, 0x7fffffff);
}

int L_FindBoneGroup(const TIDString& name, const TArray<TBoneNameSerializer::TBoneGroup>& groups) // FUNCTION: SHH 0x10bfefc0 // FUNCTION: SHH360 0x82e987f8
{
	for (int i = 0; i < groups.Length(); i++)
		if (name == groups[i].m_name)
			return i;
	return -1;
}

void TBoneNameSerializer::TBoneGroup::LinkRefGroups(const TArray<TBoneNameSerializer::TBoneGroup>& groups) // FUNCTION: SHH 0x10bff020 // FUNCTION: SHH360 0x82e99f18
{
	m_groupRefs.Clear();
	for (int i = 0; i < m_boneGroupRefs.Length(); i++)
	{
		int idx = L_FindBoneGroup(m_boneGroupRefs[i].GetName(), groups);
		if (idx >= 0)
			m_groupRefs.Add(&groups[idx]);
		else
			Warning(WARNING_Programming, TString("BoneGroupRef '%s' not found in BoneGroup '%s'", m_boneGroupRefs[i].GetName(), m_name.ToCharPtr()));
	}
}

void TBoneNameSerializer::TBoneGroup::GetBones(void* skelInst, TCBoneAnimTarget& target) const // FUNCTION: SHH 0x10bff1a0 // FUNCTION: SHH360 0x82e988f0
{
	target.m_bUseRootRel |= m_rootRel;

	for (int i = 0; i < m_boneNames.Length(); i++)
		m_boneNames[i].GetBone(skelInst, target);

	for (int i = 0; i < m_groupRefs.Length(); i++)
		m_groupRefs[i]->GetBones(skelInst, target);
}

void TBoneNameSerializer::TBoneGroupList::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10bff250 // FUNCTION: SHH360 0x82e9bec0
{
	formatter.XML_ElementList("BoneGroup", m_groups, 0x7fffffff);
	if (formatter.XML_IsReading())
		LinkRefGroups();
}

void TBoneNameSerializer::TBoneGroupList::LinkRefGroups() // FUNCTION: SHH 0x10bff2c0 // FUNCTION: SHH360 0x82e9a100
{
	int i;
	for (i = 0; i < m_groups.Length(); i++)
		m_groups[i].LinkRefGroups(m_groups);

	for (int j = 0; j < CBG_MAX; j++)
		m_refList[j] = 0;

	for (int k = 0; k < CBG_MAX && !BONE_GROUP_NAMES(k).IsEmpty(); k++)
	{
		int idx = L_FindBoneGroup(BONE_GROUP_NAMES(k), m_groups);
		if (idx >= 0)
			m_refList[k] = &m_groups[idx];
		else
			Warning(WARNING_Programming, TString("BoneGroup entry for '%s' not found in BoneGroups.xml", BONE_GROUP_NAMES(k).ToCharPtr()));
	}
}



void TBoneNameSerializer::TBoneGroupList::GetBones(void* skelInst, TCBoneGroup group, TCBoneAnimTarget& target) const // FUNCTION: SHH 0x10bff4a0 // FUNCTION: SHH360 0x82e98a68
{
	if (m_refList[group])
		m_refList[group]->GetBones(skelInst, target);
}


void TGMBoneGroupFactory::InitializeTree() // FUNCTION: SHH 0x10bff4e0 // FUNCTION: SHH360 0x82e9d250
{
	Mem_PushCategory("Bone Group Trees", MEMORYGROUP_CHARACTER_ART);
	ASSERTMSG(!m_pBoneGroupList, TErrorString("Bone group list already created!"));
	m_pBoneGroupList = new TBoneNameSerializer::TBoneGroupList;

	if (!TXMLDataLoader::XML_Deserialize("BoneGroupList", *m_pBoneGroupList, "GameInfo\\BoneGroups", true))
	{
		Abort(TErrorString("Couldn't open bone groups file %s!", "GameInfo\\BoneGroups"));
		delete m_pBoneGroupList;
		m_pBoneGroupList = 0;
	}
	Mem_PopCategory("Bone Group Trees");
}
#include "StdTextReader.h"
bool TGMBoneGroupFactory::GetBoneGroup(const char* boneGroupTextFile, void* skelInst, TCBoneAnimTarget& group) // FUNCTION: SHH 0x10bff700 // STUB: SHH360 0x82e98a90
{

	TTextReaderParams params("", "'\"", " \t", "#");
	params.bReturnSeparators = false;

	TResource<TTextReader> pReader;

	IStandard->base.pIF->pRes->GetResource(pReader, boneGroupTextFile, RESOURCETYPE_STANDARDTEXT);
	IStandard->base.pIF->Res()->Lock(pReader, &params);



	if (!pReader.IsPtrValid())
	{
		Warning(WARNING_Animation, TString("WARNING: Couldn't open bone group text file '%s'", boneGroupTextFile));
		return false;
	}
	group.m_name = TIDString(boneGroupTextFile);
	group.m_nBones = 0;
	for (int i = 0; i < static_cast<int>(pReader->nLines); ++i)
	{
		if (pReader->dLine[i].indexFirstString >= 0 && pReader->dLine[i].indexStringCount > 0)
			++group.m_nBones;
	}
	group.m_bones = new int[group.m_nBones];
	int iBone = 0;




	for (int i = 0; i < static_cast<int>(pReader->nLines); ++i)
	{
		if (pReader->dLine[i].indexFirstString >= 0 && pReader->dLine[i].indexStringCount > 0)
		{
			const char* pBoneName = pReader->GetString(pReader->dLine[i].indexFirstString);
			group.m_bones[iBone] = TAnimationAPI::Skel_GetBoneIndex(skelInst, pBoneName);
			if (group.m_bones[iBone] < 0)
				Warning(WARNING_Animation, TString("Bone %s from bone group file %s is missing from skeleton.", pBoneName, boneGroupTextFile));
			iBone++;
		}
	}

	return true;
}

void TGMBoneGroupFactory::GetBoneGroup(void* skelInst, TCBoneGroup group, TCBoneAnimTarget& out) // FUNCTION: SHH 0x10bffb70 // FUNCTION: SHH360 0x82e98e00
{
	m_pBoneGroupList->GetBones(skelInst, group, out);
}

// FUNCTION: SHH 0x10c00100 ?Clear@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXXZ // FUNCTION: SHH360 0x82e98ea8
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Clear();
// FUNCTION: SHH 0x10c00180 ?Add@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEHABQBUTBoneGroup@TBoneNameSerializer@@@Z // FUNCTION: SHH360 0x82e99b20
template int TArray<TBoneNameSerializer::TBoneGroup const*>::Add(TBoneNameSerializer::TBoneGroup const* const&);
// FUNCTION: SHH 0x10c01950 ?At@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QBEABQBUTBoneGroup@TBoneNameSerializer@@H@Z // FUNCTION: SHH360 0x82e97d60
template TBoneNameSerializer::TBoneGroup const* const& TArray<TBoneNameSerializer::TBoneGroup const*>::At(int)const ;
// FUNCTION: SHH 0x10c01a40 ?Expand@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@AAEXH@Z // FUNCTION: SHH360 0x82e99650
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Expand(int);
// FUNCTION: SHH 0x10c01ae0 ?MoveToNewBuffer@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@AAEXXZ // FUNCTION: SHH360 0x82e99108
template void TArray<TBoneNameSerializer::TBoneGroup const*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10c02750 ??0?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAE@XZ // FUNCTION: SHH360 0x82e97a70
template TArray<TBoneNameSerializer::TBoneGroup const*>::TArray();
// FUNCTION: SHH 0x10c027d0 ?OnHeapSwitch@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@UAEXXZ // FUNCTION: SHH360 0x82e97ac8
template void TArray<TBoneNameSerializer::TBoneGroup const*>::OnHeapSwitch();
// FUNCTION: SHH 0x10c02810 ?OnHeapReset@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@UAEXXZ // FUNCTION: SHH360 0x82e98ef0
template void TArray<TBoneNameSerializer::TBoneGroup const*>::OnHeapReset();
// FUNCTION: SHH 0x10c02950 ??1?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@UAE@XZ // FUNCTION: SHH360 0x82e98e30
template TArray<TBoneNameSerializer::TBoneGroup const*>::~TArray();
// FUNCTION: SHH 0x10c03a40 ?SetAllocLength@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXH@Z // FUNCTION: SHH360 0x82e99198
template void TArray<TBoneNameSerializer::TBoneGroup const*>::SetAllocLength(int);
// FUNCTION: SHH 0x10c03bf0 ?Allocate@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@CAPAPBUTBoneGroup@TBoneNameSerializer@@H@Z // FUNCTION: SHH360 0x82e98088
template TBoneNameSerializer::TBoneGroup const** TArray<TBoneNameSerializer::TBoneGroup const*>::Allocate(int);
// FUNCTION: SHH 0x10c049c0 ??0?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82e9a648
template TArray<TBoneNameSerializer::TBoneGroup const*>::TArray(TArray<TBoneNameSerializer::TBoneGroup const*> const&);
// FUNCTION: SHH 0x10c04a90 ?Erase@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXPAPBUTBoneGroup@TBoneNameSerializer@@0@Z // FUNCTION: SHH360 0x82e983c8
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Erase(TBoneNameSerializer::TBoneGroup const**, TBoneNameSerializer::TBoneGroup const**);
// FUNCTION: SHH 0x10c05f60 ?Reset@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXXZ // FUNCTION: SHH360 0x82e98530
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Reset();
// FUNCTION: SHH 0x10c06010 ??$Add@PBQBUTBoneGroup@TBoneNameSerializer@@@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXPBQBUTBoneGroup@TBoneNameSerializer@@0@Z // FUNCTION: SHH360 0x82e99ed8
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Add<TBoneNameSerializer::TBoneGroup const* const*>(TBoneNameSerializer::TBoneGroup const* const*, TBoneNameSerializer::TBoneGroup const* const*);

// FUNCTION: SHH 0x10c02910 ??_G?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82e99038
// FUNCTION: SHH 0x10c058c0 ?Add@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82e9a3f0
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Add(TArray<TBoneNameSerializer::TBoneGroup const*> const&);
// FUNCTION: SHH 0x10c057e0 ??4?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82e9a758
template TArray<TBoneNameSerializer::TBoneGroup const*>& TArray<TBoneNameSerializer::TBoneGroup const*>::operator=(TArray<TBoneNameSerializer::TBoneGroup const*> const&);

// FUNCTION: SHH 0x10c002e0 ??0?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAE@XZ // FUNCTION: SHH360 0x82e97af0
template TArray<TBoneNameSerializer::TBoneGroup>::TArray();
// FUNCTION: SHH 0x10c00360 ??1?$TArray@UTBoneGroup@TBoneNameSerializer@@@@UAE@XZ // FUNCTION: SHH360 0x82e9a458
template TArray<TBoneNameSerializer::TBoneGroup>::~TArray();
// FUNCTION: SHH 0x10c00460 ?OnHeapSwitch@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@UAEXXZ // FUNCTION: SHH360 0x82e97b48
template void TArray<TBoneNameSerializer::TBoneGroup>::OnHeapSwitch();
// FUNCTION: SHH 0x10c004a0 ?OnHeapReset@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@UAEXXZ // FUNCTION: SHH360 0x82e9a4f8
template void TArray<TBoneNameSerializer::TBoneGroup>::OnHeapReset();
// FUNCTION: SHH 0x10c01770 ?At@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEAAUTBoneRef@TBoneNameSerializer@@H@Z // FUNCTION: SHH360 0x82e97c20
template TBoneNameSerializer::TBoneRef& TArray<TBoneNameSerializer::TBoneRef>::At(int);
// FUNCTION: SHH 0x10c01860 ?At@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QBEABUTBoneRef@TBoneNameSerializer@@H@Z // FUNCTION: SHH360 0x82e97cb0
template TBoneNameSerializer::TBoneRef const& TArray<TBoneNameSerializer::TBoneRef>::At(int)const ;
// FUNCTION: SHH 0x10c01b90 ?At@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEAAUTBoneGroup@TBoneNameSerializer@@H@Z // FUNCTION: SHH360 0x82e97e08
template TBoneNameSerializer::TBoneGroup& TArray<TBoneNameSerializer::TBoneGroup>::At(int);
// FUNCTION: SHH 0x10c01c80 ?At@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QBEABUTBoneGroup@TBoneNameSerializer@@H@Z // FUNCTION: SHH360 0x82e97e90
template TBoneNameSerializer::TBoneGroup const& TArray<TBoneNameSerializer::TBoneGroup>::At(int)const ;
// FUNCTION: SHH 0x10c01d70 ??$Destroy@PAUTBoneGroup@TBoneNameSerializer@@@opt@@YAXPAUTBoneGroup@TBoneNameSerializer@@0@Z // FUNCTION: SHH360 0x82e9a310
template void opt::Destroy<TBoneNameSerializer::TBoneGroup*>(TBoneNameSerializer::TBoneGroup*, TBoneNameSerializer::TBoneGroup*);
// FUNCTION: SHH 0x10c01dd0 ??$XML_ElementList@UTBoneRef@TBoneNameSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneRef@TBoneNameSerializer@@@@H@Z // FUNCTION: SHH360 0x82e9aa48
template void TXMLPropertyTextStreamReader::XML_ElementList<TBoneNameSerializer::TBoneRef>(TXMLPropertyFormatter&, char const*, TArray<TBoneNameSerializer::TBoneRef>&, int);
// FUNCTION: SHH 0x10c01f60 ??$XML_ElementList@UTBoneRef@TBoneNameSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneRef@TBoneNameSerializer@@@@H@Z // FUNCTION: SHH360 0x82e9aba8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TBoneNameSerializer::TBoneRef>(TXMLPropertyFormatter&, char const*, TArray<TBoneNameSerializer::TBoneRef>&, int);
// FUNCTION: SHH 0x10c02080 ??$XML_ElementList@UTBoneRef@TBoneNameSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneRef@TBoneNameSerializer@@@@H@Z // FUNCTION: SHH360 0x82e9acd0
template void TXMLPropertyTextStreamWriter::XML_ElementList<TBoneNameSerializer::TBoneRef>(TXMLPropertyFormatter&, char const*, TArray<TBoneNameSerializer::TBoneRef>&, int);
// FUNCTION: SHH 0x10c02250 ??$XML_ElementList@UTBoneGroup@TBoneNameSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneGroup@TBoneNameSerializer@@@@H@Z // FUNCTION: SHH360 0x82e9bc08
template void TXMLPropertyTextStreamReader::XML_ElementList<TBoneNameSerializer::TBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TBoneNameSerializer::TBoneGroup>&, int);
// FUNCTION: SHH 0x10c024c0 ??0?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAE@XZ // FUNCTION: SHH360 0x82e979f0
template TArray<TBoneNameSerializer::TBoneRef>::TArray();
// FUNCTION: SHH 0x10c02540 ??1?$TArray@UTBoneRef@TBoneNameSerializer@@@@UAE@XZ // FUNCTION: SHH360 0x82e994c0
template TArray<TBoneNameSerializer::TBoneRef>::~TArray();
// FUNCTION: SHH 0x10c02640 ?OnHeapSwitch@?$TArray@UTBoneRef@TBoneNameSerializer@@@@UAEXXZ // FUNCTION: SHH360 0x82e97a48
template void TArray<TBoneNameSerializer::TBoneRef>::OnHeapSwitch();
// FUNCTION: SHH 0x10c02680 ?OnHeapReset@?$TArray@UTBoneRef@TBoneNameSerializer@@@@UAEXXZ // FUNCTION: SHH360 0x82e99568
template void TArray<TBoneNameSerializer::TBoneRef>::OnHeapReset();
// FUNCTION: SHH 0x10c02a40 ??$Destroy@PAUTBoneRef@TBoneNameSerializer@@@opt@@YAXPAUTBoneRef@TBoneNameSerializer@@0@Z // FUNCTION: SHH360 0x82e990d8
template void opt::Destroy<TBoneNameSerializer::TBoneRef*>(TBoneNameSerializer::TBoneRef*, TBoneNameSerializer::TBoneRef*);
// FUNCTION: SHH 0x10c02aa0 ??$XML_ElementList@UTBoneGroup@TBoneNameSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneGroup@TBoneNameSerializer@@@@H@Z // FUNCTION: SHH360 0x82e9ba30
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TBoneNameSerializer::TBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TBoneNameSerializer::TBoneGroup>&, int);
// FUNCTION: SHH 0x10c02c00 ??$XML_ElementList@UTBoneGroup@TBoneNameSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneGroup@TBoneNameSerializer@@@@H@Z // FUNCTION: SHH360 0x82e9b560
template void TXMLPropertyTextStreamWriter::XML_ElementList<TBoneNameSerializer::TBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TBoneNameSerializer::TBoneGroup>&, int);
// FUNCTION: SHH 0x10c03930 ?SetLength@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEXHABUTBoneRef@TBoneNameSerializer@@@Z // FUNCTION: SHH360 0x82e99c00
template void TArray<TBoneNameSerializer::TBoneRef>::SetLength(int, TBoneNameSerializer::TBoneRef const&);
// FUNCTION: SHH 0x10c03c40 ??4?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEAAU0@ABU0@@Z
template TArray<TBoneNameSerializer::TBoneGroup>& TArray<TBoneNameSerializer::TBoneGroup>::operator=(TArray<TBoneNameSerializer::TBoneGroup> const&);
// FUNCTION: SHH 0x10c03d50 ?SetLength@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEXHABUTBoneGroup@TBoneNameSerializer@@@Z // FUNCTION: SHH360 0x82e9b888
template void TArray<TBoneNameSerializer::TBoneGroup>::SetLength(int, TBoneNameSerializer::TBoneGroup const&);
// FUNCTION: SHH 0x10c043e0 ??0?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82e9a5d8
template TArray<TBoneNameSerializer::TBoneRef>::TArray(TArray<TBoneNameSerializer::TBoneRef> const&);
// FUNCTION: SHH 0x10c044b0 ?Add@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEHABUTBoneRef@TBoneNameSerializer@@@Z // FUNCTION: SHH360 0x82e99d90
template int TArray<TBoneNameSerializer::TBoneRef>::Add(TBoneNameSerializer::TBoneRef const&);
// FUNCTION: SHH 0x10c04660 ?Erase@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEXPAUTBoneRef@TBoneNameSerializer@@0@Z // FUNCTION: SHH360 0x82e992b0
template void TArray<TBoneNameSerializer::TBoneRef>::Erase(TBoneNameSerializer::TBoneRef*, TBoneNameSerializer::TBoneRef*);
// FUNCTION: SHH 0x10c04750 ?SetAllocLength@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEXH@Z // FUNCTION: SHH360 0x82e997b0
template void TArray<TBoneNameSerializer::TBoneRef>::SetAllocLength(int);
// FUNCTION: SHH 0x10c04920 ?Expand@?$TArray@UTBoneRef@TBoneNameSerializer@@@@AAEXH@Z // FUNCTION: SHH360 0x82e99908
template void TArray<TBoneNameSerializer::TBoneRef>::Expand(int);
// FUNCTION: SHH 0x10c04b70 ?Reset@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup>::Reset();
// FUNCTION: SHH 0x10c04c30 ?Add@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEXABU1@@Z
template void TArray<TBoneNameSerializer::TBoneGroup>::Add(TArray<TBoneNameSerializer::TBoneGroup> const&);
// FUNCTION: SHH 0x10c04cc0 ?Add@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEHABUTBoneGroup@TBoneNameSerializer@@@Z // FUNCTION: SHH360 0x82e9b948
template int TArray<TBoneNameSerializer::TBoneGroup>::Add(TBoneNameSerializer::TBoneGroup const&);
// FUNCTION: SHH 0x10c04f10 ?Erase@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEXPAUTBoneGroup@TBoneNameSerializer@@0@Z // FUNCTION: SHH360 0x82e9af48
template void TArray<TBoneNameSerializer::TBoneGroup>::Erase(TBoneNameSerializer::TBoneGroup*, TBoneNameSerializer::TBoneGroup*);
// FUNCTION: SHH 0x10c05000 ?SetAllocLength@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEXH@Z // FUNCTION: SHH360 0x82e9b310
template void TArray<TBoneNameSerializer::TBoneGroup>::SetAllocLength(int);
// FUNCTION: SHH 0x10c05170 ?Expand@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@AAEXH@Z // FUNCTION: SHH360 0x82e9b428
template void TArray<TBoneNameSerializer::TBoneGroup>::Expand(int);
// FUNCTION: SHH 0x10c05490 ??4?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82e9a6b8
template TArray<TBoneNameSerializer::TBoneRef>& TArray<TBoneNameSerializer::TBoneRef>::operator=(TArray<TBoneNameSerializer::TBoneRef> const&);
// FUNCTION: SHH 0x10c05570 ?Add@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82e9a380
template void TArray<TBoneNameSerializer::TBoneRef>::Add(TArray<TBoneNameSerializer::TBoneRef> const&);
// FUNCTION: SHH 0x10c05600 ?Allocate@?$TArray@UTBoneRef@TBoneNameSerializer@@@@CAPAUTBoneRef@TBoneNameSerializer@@H@Z // FUNCTION: SHH360 0x82e981b0
template TBoneNameSerializer::TBoneRef* TArray<TBoneNameSerializer::TBoneRef>::Allocate(int);
// FUNCTION: SHH 0x10c05650 ?MoveToNewBuffer@?$TArray@UTBoneRef@TBoneNameSerializer@@@@AAEXXZ // FUNCTION: SHH360 0x82e999b0
template void TArray<TBoneNameSerializer::TBoneRef>::MoveToNewBuffer();
// FUNCTION: SHH 0x10c05950 ?Allocate@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@CAPAUTBoneGroup@TBoneNameSerializer@@H@Z // FUNCTION: SHH360 0x82e98200
template TBoneNameSerializer::TBoneGroup* TArray<TBoneNameSerializer::TBoneGroup>::Allocate(int);
// FUNCTION: SHH 0x10c059a0 ?MoveToNewBuffer@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@AAEXXZ // FUNCTION: SHH360 0x82e9b4d0
template void TArray<TBoneNameSerializer::TBoneGroup>::MoveToNewBuffer();
// FUNCTION: SHH 0x10c05a20 ??$Add@PBUTBoneGroup@TBoneNameSerializer@@@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEXPBUTBoneGroup@TBoneNameSerializer@@0@Z
template void TArray<TBoneNameSerializer::TBoneGroup>::Add<TBoneNameSerializer::TBoneGroup const*>(TBoneNameSerializer::TBoneGroup const*, TBoneNameSerializer::TBoneGroup const*);
// FUNCTION: SHH 0x10c05e60 ?Reset@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEXXZ // FUNCTION: SHH360 0x82e99410
template void TArray<TBoneNameSerializer::TBoneRef>::Reset();
// FUNCTION: SHH 0x10c05f20 ??$Add@PBUTBoneRef@TBoneNameSerializer@@@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEXPBUTBoneRef@TBoneNameSerializer@@0@Z // FUNCTION: SHH360 0x82e99e98
template void TArray<TBoneNameSerializer::TBoneRef>::Add<TBoneNameSerializer::TBoneRef const*>(TBoneNameSerializer::TBoneRef const*, TBoneNameSerializer::TBoneRef const*);
// FUNCTION: SHH 0x10c06110 ??0?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@QAE@XZ // FUNCTION: SHH360 0x82e97b70
template TArray<TGMBoneGroupFactory::TBoneGroupsEntry>::TArray();
// FUNCTION: SHH 0x10c06190 ?OnHeapSwitch@?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@UAEXXZ // FUNCTION: SHH360 0x82e97bc8
template void TArray<TGMBoneGroupFactory::TBoneGroupsEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10c061d0 ?OnHeapReset@?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@UAEXXZ // FUNCTION: SHH360 0x82e98fd0
template void TArray<TGMBoneGroupFactory::TBoneGroupsEntry>::OnHeapReset();
// FUNCTION: SHH 0x10c062f0 ??1?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@UAE@XZ // FUNCTION: SHH360 0x82e98f58
template TArray<TGMBoneGroupFactory::TBoneGroupsEntry>::~TArray();
// FUNCTION: SHH 0x10c01730 ??_G?$TArray@UTBoneGroup@TBoneNameSerializer@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82e9a588
// FUNCTION: SHH 0x10c028d0 ??_E?$TArray@UTBoneRef@TBoneNameSerializer@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82e99600
// FUNCTION: SHH 0x10c062b0 ??_G?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82e99088
// FUNCTION: SHH 0x10c02420 ??0TBoneGroup@TBoneNameSerializer@@QAE@XZ // FUNCTION: SHH360 0x82e99a68
// FUNCTION: SHH 0x10c03880 ??1TBoneRef@TBoneNameSerializer@@QAE@XZ // FUNCTION: SHH360 0x82e98080
// FUNCTION: SHH 0x10c038a0 ??1TBoneGroup@TBoneNameSerializer@@QAE@XZ // FUNCTION: SHH360 0x82e996f8
// FUNCTION: SHH 0x10c04310 ??0TBoneGroup@TBoneNameSerializer@@QAE@ABU01@@Z // FUNCTION: SHH360 0x82e9a878
// FUNCTION: SHH 0x10c05410 ??4TBoneGroup@TBoneNameSerializer@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x82e9a970
// FUNCTION: SHH 0x10c05730 ??$Move@PAUTBoneRef@TBoneNameSerializer@@PAU12@@opt@@YAXPAUTBoneRef@TBoneNameSerializer@@00@Z // FUNCTION: SHH360 0x82e993e0
// FUNCTION: SHH 0x10c05a60 ??$UninitializedCopy@PAUTBoneGroup@TBoneNameSerializer@@PAU12@@opt@@YAXPAUTBoneGroup@TBoneNameSerializer@@00@Z // FUNCTION: SHH360 0x82e9b1f0
// FUNCTION: SHH 0x10c06050 ??$MoveOpt@PAUTBoneGroup@TBoneNameSerializer@@PAU12@@detail@opt@@YAXPAUTBoneGroup@TBoneNameSerializer@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82e9b090

// FUNCTION: SHH 0x10c05b20 ??$Serialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupList@TBoneNameSerializer@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82e9bf48
template void TXMLPropertyTextStreamWriter::Serialize<TBoneNameSerializer::TBoneGroupList>(TXMLPropertyFormatter&, char const*, TBoneNameSerializer::TBoneGroupList&, TArchive&);
// FUNCTION: SHH 0x10c00570 ??$XML_ElementList@UTBoneRef@TBoneNameSerializer@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTBoneRef@TBoneNameSerializer@@@@H@Z // FUNCTION: SHH360 0x82e9b150
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TBoneNameSerializer::TBoneRef>(char const*, TArray<TBoneNameSerializer::TBoneRef>&, int);
// FUNCTION: SHH 0x10c00770 ??$XML_ElementList@UTBoneGroup@TBoneNameSerializer@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTBoneGroup@TBoneNameSerializer@@@@H@Z // FUNCTION: SHH360 0x82e9be20
template void TXMLPropertyFormatter::XML_ElementList<TBoneNameSerializer::TBoneGroup>(char const*, TArray<TBoneNameSerializer::TBoneGroup>&, int);
// FUNCTION: SHH 0x10c02dd0 ??$Res_DeserializeBinary@UTBoneGroupList@TBoneNameSerializer@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82e9c580
template void* TXMLDataLoader::Res_DeserializeBinary<TBoneNameSerializer::TBoneGroupList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10c03350 ??$Res_DeserializeText@UTBoneGroupList@TBoneNameSerializer@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82e9c958
template void* TXMLDataLoader::Res_DeserializeText<TBoneNameSerializer::TBoneGroupList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10c03e90 ??$XML_DeserializeBinary@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyArchiveHandler@@QAE_NAAUTBoneGroupList@TBoneNameSerializer@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82e9c258
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TBoneNameSerializer::TBoneGroupList>(TBoneNameSerializer::TBoneGroupList&, TArchive&);
// FUNCTION: SHH 0x10c040e0 ??$XML_DeserializeText@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTBoneGroupList@TBoneNameSerializer@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82e9c890
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TBoneNameSerializer::TBoneGroupList>(char const*, TBoneNameSerializer::TBoneGroupList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10c04210 ??$XML_SerializeBinary@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyArchiveHandler@@QAE_NAAUTBoneGroupList@TBoneNameSerializer@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82e9c3e0
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TBoneNameSerializer::TBoneGroupList>(TBoneNameSerializer::TBoneGroupList&, TArchive&);
// FUNCTION: SHH 0x10c05210 ??$Serialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyFormatter@@AAEXPBDAAUTBoneGroupList@TBoneNameSerializer@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82e9c090
template void TXMLPropertyFormatter::Serialize<TBoneNameSerializer::TBoneGroupList>(char const*, TBoneNameSerializer::TBoneGroupList&, TArchive&);
// FUNCTION: SHH 0x10c05320 ??$XML_DeserializeText@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTBoneGroupList@TBoneNameSerializer@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82e9c4c0
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TBoneNameSerializer::TBoneGroupList>(char const*, TBoneNameSerializer::TBoneGroupList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10c05c80 ??$Deserialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyFormatter@@AAEXPBDAAUTBoneGroupList@TBoneNameSerializer@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82e9c128
template void TXMLPropertyFormatter::Deserialize<TBoneNameSerializer::TBoneGroupList>(char const*, TBoneNameSerializer::TBoneGroupList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10c00970 ??$XML_Deserialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLDataLoader@@SA_NPBDAAUTBoneGroupList@TBoneNameSerializer@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x82e9ca78
template bool TXMLDataLoader::XML_Deserialize<TBoneNameSerializer::TBoneGroupList>(const char*, TBoneNameSerializer::TBoneGroupList&, const TFileName&, bool);
// FUNCTION: SHH 0x10c02f70 ??$XML_DeserializeDelegate@UTBoneGroupList@TBoneNameSerializer@@@TXMLDataLoader@@SA_NPBDAAUTBoneGroupList@TBoneNameSerializer@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x82e97f20
template bool TXMLDataLoader::XML_DeserializeDelegate<TBoneNameSerializer::TBoneGroupList>(const char*, TBoneNameSerializer::TBoneGroupList&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x10c03510 ??$XML_SerializeBinaryOnlyIfNeeded@UTBoneGroupList@TBoneNameSerializer@@@TXMLDataLoader@@SAXAAUTBoneGroupList@TBoneNameSerializer@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82e9c680
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TBoneNameSerializer::TBoneGroupList>(TBoneNameSerializer::TBoneGroupList&, const TFileName&, unsigned int);
// FUNCTION: SHH360 0x82e97958 ??0TBoneRef@TBoneNameSerializer@@QAA@XZ
// FUNCTION: SHH360 0x82e97988 ?GetName@TBoneRef@TBoneNameSerializer@@QBAABUTIDString@@XZ
// FUNCTION: SHH360 0x82e97a68 ?Length@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QBAHXZ
// FUNCTION: SHH360 0x82e97ae8 ?Length@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QBAHXZ
// FUNCTION: SHH360 0x82e97b68 ?Length@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QBAHXZ
// FUNCTION: SHH360 0x82e97be8 ?IsPtrType@?$type_utils@PBUTBoneGroup@TBoneNameSerializer@@@@SA_NXZ
// FUNCTION: SHH360 0x82e97bf0 ?IsInGlobalHeap@?$type_utils@PBUTBoneGroup@TBoneNameSerializer@@@@SA_NPBUTBoneGroup@TBoneNameSerializer@@@Z
// FUNCTION: SHH360 0x82e97bf8 ?Begin@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAAPAUTBoneRef@TBoneNameSerializer@@XZ
// FUNCTION: SHH360 0x82e97c00 ?End@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAAPAUTBoneRef@TBoneNameSerializer@@XZ
// FUNCTION: SHH360 0x82e97d40 ?Begin@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAAPAPBUTBoneGroup@TBoneNameSerializer@@XZ
// FUNCTION: SHH360 0x82e97d48 ?End@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAAPAPBUTBoneGroup@TBoneNameSerializer@@XZ
// FUNCTION: SHH360 0x82e97de8 ?Begin@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAAPAUTBoneGroup@TBoneNameSerializer@@XZ
// FUNCTION: SHH360 0x82e97df0 ?End@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAAPAUTBoneGroup@TBoneNameSerializer@@XZ
// FUNCTION: SHH360 0x82e97f18 ?Begin@?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@QAAPAUTBoneGroupsEntry@TGMBoneGroupFactory@@XZ
// FUNCTION: SHH360 0x82e980b0 ??$DestroyOpt@PAPBUTBoneGroup@TBoneNameSerializer@@@detail@opt@@YAXPAPBUTBoneGroup@TBoneNameSerializer@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82e980b8 ?Length@?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@QBAHXZ
// FUNCTION: SHH360 0x82e980c0 ??$DestroyOpt@PAUTBoneGroupsEntry@TGMBoneGroupFactory@@@detail@opt@@YAXPAUTBoneGroupsEntry@TGMBoneGroupFactory@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82e980c8 ??_GTBoneRef@TBoneNameSerializer@@QAAPAXI@Z
// FUNCTION: SHH360 0x82e98118 ?Back@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAAAAUTBoneRef@TBoneNameSerializer@@XZ
// FUNCTION: SHH360 0x82e98128 ??$UninitializedCopyOpt@PAPBUTBoneGroup@TBoneNameSerializer@@PAPBU12@@detail@opt@@YAXPAPBUTBoneGroup@TBoneNameSerializer@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82e98150 ?Back@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAAAAUTBoneGroup@TBoneNameSerializer@@XZ
// FUNCTION: SHH360 0x82e98160 ??4TBoneRef@TBoneNameSerializer@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82e98190 ?IsPtrType@?$type_utils@UTBoneRef@TBoneNameSerializer@@@@SA_NXZ
// FUNCTION: SHH360 0x82e98198 ?IsInGlobalHeap@?$type_utils@UTBoneRef@TBoneNameSerializer@@@@SA_NABUTBoneRef@TBoneNameSerializer@@@Z
// FUNCTION: SHH360 0x82e981a0 ?IsPtrType@?$type_utils@UTBoneGroup@TBoneNameSerializer@@@@SA_NXZ
// FUNCTION: SHH360 0x82e981a8 ?IsInGlobalHeap@?$type_utils@UTBoneGroup@TBoneNameSerializer@@@@SA_NABUTBoneGroup@TBoneNameSerializer@@@Z
// FUNCTION: SHH360 0x82e981e0 ??$MoveOpt@PBUTBoneGroup@TBoneNameSerializer@@@detail@opt@@YAXPAPBUTBoneGroup@TBoneNameSerializer@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82e98228 ??$Serialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupList@TBoneNameSerializer@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82e98240 ?Begin@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QBAPBUTBoneRef@TBoneNameSerializer@@XZ
// FUNCTION: SHH360 0x82e98248 ?End@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QBAPBUTBoneRef@TBoneNameSerializer@@XZ
// FUNCTION: SHH360 0x82e98268 ?Begin@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QBAPBQBUTBoneGroup@TBoneNameSerializer@@XZ
// FUNCTION: SHH360 0x82e98270 ?End@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QBAPBQBUTBoneGroup@TBoneNameSerializer@@XZ
// FUNCTION: SHH360 0x82e98288 ??$Deserialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupList@TBoneNameSerializer@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82e982a0 ??$Deserialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupList@TBoneNameSerializer@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82e982b8 ??$Deserialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupList@TBoneNameSerializer@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82e982d0 ??$placement_new@UTBoneRef@TBoneNameSerializer@@U12@@@YAPAUTBoneRef@TBoneNameSerializer@@PAXABU01@@Z
// FUNCTION: SHH360 0x82e98300 ??A?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAAAAUTBoneRef@TBoneNameSerializer@@H@Z
// FUNCTION: SHH360 0x82e98308 ??A?$TArray@UTBoneRef@TBoneNameSerializer@@@@QBAABUTBoneRef@TBoneNameSerializer@@H@Z
// FUNCTION: SHH360 0x82e98310 ??A?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QBAABQBUTBoneGroup@TBoneNameSerializer@@H@Z
// FUNCTION: SHH360 0x82e98318 ??A?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAAAAUTBoneGroup@TBoneNameSerializer@@H@Z
// FUNCTION: SHH360 0x82e98320 ??A?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QBAABUTBoneGroup@TBoneNameSerializer@@H@Z
// FUNCTION: SHH360 0x82e98328 ??$Destroy@PAPBUTBoneGroup@TBoneNameSerializer@@@opt@@YAXPAPBUTBoneGroup@TBoneNameSerializer@@0@Z
// FUNCTION: SHH360 0x82e98330 ?End@?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@QAAPAUTBoneGroupsEntry@TGMBoneGroupFactory@@XZ
// FUNCTION: SHH360 0x82e98348 ??$Destroy@PAUTBoneGroupsEntry@TGMBoneGroupFactory@@@opt@@YAXPAUTBoneGroupsEntry@TGMBoneGroupFactory@@0@Z
// FUNCTION: SHH360 0x82e98350 ??$DestroyOpt@PAUTBoneRef@TBoneNameSerializer@@@detail@opt@@YAXPAUTBoneRef@TBoneNameSerializer@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82e983a0 ??$UninitializedCopy@PAPBUTBoneGroup@TBoneNameSerializer@@PAPBU12@@opt@@YAXPAPBUTBoneGroup@TBoneNameSerializer@@00@Z
// FUNCTION: SHH360 0x82e98470 ??$Move@PAPBUTBoneGroup@TBoneNameSerializer@@PAPBU12@@opt@@YAXPAPBUTBoneGroup@TBoneNameSerializer@@00@Z
// FUNCTION: SHH360 0x82e98490 ??$UninitializedCopyOpt@PAUTBoneRef@TBoneNameSerializer@@PAU12@@detail@opt@@YAXPAUTBoneRef@TBoneNameSerializer@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82e984d0 ??$MoveOpt@PAUTBoneRef@TBoneNameSerializer@@PAU12@@detail@opt@@YAXPAUTBoneRef@TBoneNameSerializer@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82e99398 ??$UninitializedCopy@PAUTBoneRef@TBoneNameSerializer@@PAU12@@opt@@YAXPAUTBoneRef@TBoneNameSerializer@@00@Z
// FUNCTION: SHH360 0x82e994a8 ?Reserve@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAAXH@Z
// FUNCTION: SHH360 0x82e99740 ??_GTBoneGroup@TBoneNameSerializer@@QAAPAXI@Z
// FUNCTION: SHH360 0x82e99cd0 ?Reserve@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAAXH@Z
// FUNCTION: SHH360 0x82e99ce8 ??$DestroyOpt@PAUTBoneGroup@TBoneNameSerializer@@@detail@opt@@YAXPAUTBoneGroup@TBoneNameSerializer@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82e9a340 ?AddAndGet@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAAAAUTBoneRef@TBoneNameSerializer@@ABU23@@Z
// FUNCTION: SHH360 0x82e9a7e8 ??0TBoneGroupList@TBoneNameSerializer@@QAA@XZ
// FUNCTION: SHH360 0x82e9a858 ??1TBoneGroupList@TBoneNameSerializer@@QAA@XZ
// FUNCTION: SHH360 0x82e9a860 ??$XML_SerializationDelegate@UTBoneRef@TBoneNameSerializer@@@@YAXAAUTBoneRef@TBoneNameSerializer@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82e9a9e0 ??$placement_new@UTBoneGroup@TBoneNameSerializer@@U12@@@YAPAUTBoneGroup@TBoneNameSerializer@@PAXABU01@@Z
// FUNCTION: SHH360 0x82e9a9f8 ??_GTBoneGroupList@TBoneNameSerializer@@QAAPAXI@Z
// FUNCTION: SHH360 0x82e9ae60 ??$XML_ElementList@UTBoneRef@TBoneNameSerializer@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneRef@TBoneNameSerializer@@@@H@Z
// FUNCTION: SHH360 0x82e9b040 ??$UninitializedCopyOpt@PAUTBoneGroup@TBoneNameSerializer@@PAU12@@detail@opt@@YAXPAUTBoneGroup@TBoneNameSerializer@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82e9b240 ??$Move@PAUTBoneGroup@TBoneNameSerializer@@PAU12@@opt@@YAXPAUTBoneGroup@TBoneNameSerializer@@00@Z
// FUNCTION: SHH360 0x82e9b308 ??$XML_SerializationDelegate@UTBoneGroup@TBoneNameSerializer@@@@YAXAAUTBoneGroup@TBoneNameSerializer@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82e9b748 ??$XML_ElementList@UTBoneGroup@TBoneNameSerializer@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneGroup@TBoneNameSerializer@@@@H@Z
// FUNCTION: SHH360 0x82e9b930 ?Reserve@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAAXH@Z
// FUNCTION: SHH360 0x82e9bbc8 ?AddAndGet@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAAAAUTBoneGroup@TBoneNameSerializer@@ABU23@@Z
// FUNCTION: SHH360 0x82e9bf40 ??$Serialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupList@TBoneNameSerializer@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82e9c020 ??$Serialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupList@TBoneNameSerializer@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82e9c028 ??$Deserialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupList@TBoneNameSerializer@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH360 0x831e4a50 static ??__E?m_boneGroups@TGMBoneGroupFactory@@0U?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@A@@YAXXZ
// FUNCTION: SHH360 0x83314178 static ??__FBONE_GROUP_NAMES@?1??BONE_GROUP_NAMES@@YAABUTIDString@@H@Z@YAXXZ
// FUNCTION: SHH360 0x833141d0 static ??__F?m_boneGroups@TGMBoneGroupFactory@@0U?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@A@@YAXXZ
