// include: c:\slayer\pc\slayer\engine\eanimation
#include "SceneBoneAnimAPI.h"
#include "StdSequenceOptimizers.hpp"
#include "StdDynArray.hpp"
#include "Slayer/Standard/TXMLPropertyFormatter.h"
#include "TXMLPropertyFormatter.hpp"
#include <BoneGroup.hpp>
#include <HavokAnimationAPI.h>
#include "../../StdGlobal/EGInterface.h"
#include "XMLDataLoader.hpp"
enum { INVALID_BONE_GROUP_INSTANCE = -1, INVALID_BONE_GROUP_SKELETON_DATA = -1 };
TXMLIDSRef::TXMLIDSRef() // FUNCTION: SHH 0x10fa5e60 // FUNCTION: SHH360 0x822215b8
{
}
// include: c:\slayer\PC
TXMLIDSRef::TXMLIDSRef(const TXMLIDSRef& other) // FUNCTION: SHH 0x10fa5e80 // FUNCTION: SHH360 0x822215e8
{
	m_name = other.m_name;
}

void TXMLIDSRef::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10fa5ee0 // Open. The XML attribute call agrees, but the retail frame retains initialization from the inlined formatter // FUNCTION: SHH360 0x82221630
{
	f.XML_Attr("Name", m_name);
}

TXMLStrRef::TXMLStrRef() // FUNCTION: SHH 0x10fa5f10 // FUNCTION: SHH360 0x82221648
{
}

TXMLStrRef::TXMLStrRef(const TXMLStrRef& other) // FUNCTION: SHH 0x10fa5f30 // FUNCTION: SHH360 0x82221678
{
	m_idsName = other.m_idsName;
}

void TXMLStrRef::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10fa5f90 // Open. The XML attribute call agrees, but the retail frame retains initialization from the inlined formatter // FUNCTION: SHH360 0x822216c0
{
	f.XML_Attr("Name", m_idsName);
}

TXMLBoneGroup::TXMLBoneGroup() // FUNCTION: SHH 0x10fa5fc0 // FUNCTION: SHH360 0x822216d8
{
	m_bones.Clear();
	m_excludedBones.Clear();
	m_hierarchicalBones.Clear();
	m_excludedHierarchicalBones.Clear();
	m_boneGroupRefs.Clear();
}

TXMLBoneGroup::TXMLBoneGroup(const TXMLBoneGroup& other) : m_name(other.m_name) // FUNCTION: SHH 0x10fa60d0 // FUNCTION: SHH360 0x82221808
{
	m_bones.Clear();
	m_excludedBones.Clear();
	m_hierarchicalBones.Clear();
	m_excludedHierarchicalBones.Clear();
	m_boneGroupRefs.Clear();
	for (int i = other.m_bones.Length() - 1; i >= 0; --i)
	{
		m_bones.Add(other.m_bones[i]);
	}
	for (int i = other.m_excludedBones.Length() - 1; i >= 0; --i)
	{
		m_excludedBones.Add(other.m_excludedBones[i]);
	}
	for (int i = other.m_hierarchicalBones.Length() - 1; i >= 0; --i)
	{
		m_hierarchicalBones.Add(other.m_hierarchicalBones[i]);
	}
	for (int i = other.m_excludedHierarchicalBones.Length() - 1; i >= 0; --i)
	{
		m_excludedHierarchicalBones.Add(other.m_excludedHierarchicalBones.At(i));
	}
	for (int i = other.m_boneGroupRefs.Length() - 1; i >= 0; --i)
	{
		m_boneGroupRefs.Add(other.m_boneGroupRefs.At(i));
	}
}

void TXMLBoneGroup::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10fa6450 // FUNCTION: SHH360 0x82221be8
{
	f.XML_Attr("Name", m_name);
	f.XML_ElementList("Bone", m_bones, INT_MAX);
	f.XML_ElementList("ExcludedBone", m_excludedBones, INT_MAX);
	f.XML_ElementList("HierarchicalBone", m_hierarchicalBones, INT_MAX);
	f.XML_ElementList("ExcludedHierarchicalBone", m_excludedHierarchicalBones, INT_MAX);
	f.XML_ElementList("BoneGroupRef", m_boneGroupRefs, INT_MAX);
}

void TXMLBoneGroup::GetName(TString& name) const // FUNCTION: SHH 0x10fa6510 // FUNCTION: SHH360 0x82221c98
{
	name.Set(m_name.ToCharPtr());
}

void TXMLBoneGroup::GetBoneNames(TArray<TString>& names) const // FUNCTION: SHH 0x10fa6540 // FUNCTION: SHH360 0x82221cd8
{
	for (int i = m_bones.Length() - 1; i >= 0; --i)
	{
		names.Add(m_bones.At(i).GetName().ToString());
	}
}

void TXMLBoneGroup::GetExcludedBoneNames(TArray<TString>& names) const // FUNCTION: SHH 0x10fa65e0 // FUNCTION: SHH360 0x82221da0
{
	for (int i = m_excludedBones.Length() - 1; i >= 0; --i)
	{
		names.Add(m_excludedBones.At(i).GetName().ToString());
	}
}

void TXMLBoneGroup::GetHierarchicalBoneNames(TArray<TString>& names) const // FUNCTION: SHH 0x10fa6680 // FUNCTION: SHH360 0x82221e68
{
	for (int i = m_hierarchicalBones.Length() - 1; i >= 0; --i)
	{
		names.Add(m_hierarchicalBones.At(i).GetName().ToString());
	}
}

void TXMLBoneGroup::GetExcludedHierarchicalBoneNames(TArray<TString>& names) const // FUNCTION: SHH 0x10fa6720 // FUNCTION: SHH360 0x82221f30
{
	for (int i = m_excludedHierarchicalBones.Length() - 1; i >= 0; --i)
	{
		names.Add(m_excludedHierarchicalBones.At(i).GetName().ToString());
	}
}

void TXMLBoneGroup::GetBoneGroupRefNames(TArray<TString>& names) const // FUNCTION: SHH 0x10fa67c0 // FUNCTION: SHH360 0x82221ff8
{
	for (int i = m_boneGroupRefs.Length() - 1; i >= 0; --i)
	{
		names.Add(m_boneGroupRefs.At(i).GetName().ToString());
	}
}

TXMLBoneGroup& TXMLBoneGroup::operator=(const TXMLBoneGroup& other) // FUNCTION: SHH 0x10fa6870 // FUNCTION: SHH360 0x822220c0
{
	m_name = other.m_name;
	m_bones.Clear();
	m_excludedBones.Clear();
	m_hierarchicalBones.Clear();
	m_excludedHierarchicalBones.Clear();
	m_boneGroupRefs.Clear();
	for (int i = other.m_bones.Length() - 1; i >= 0; --i)
	{
		m_bones.Add(other.m_bones[i]);
	}
	for (int i = other.m_excludedBones.Length() - 1; i >= 0; --i)
	{
		m_excludedBones.Add(other.m_excludedBones[i]);
	}
	for (int i = other.m_hierarchicalBones.Length() - 1; i >= 0; --i)
	{
		m_hierarchicalBones.Add(other.m_hierarchicalBones.At(i));
	}
	for (int i = other.m_excludedHierarchicalBones.Length() - 1; i >= 0; --i)
	{
		m_excludedHierarchicalBones.Add(other.m_excludedHierarchicalBones.At(i));
	}
	for (int i = other.m_boneGroupRefs.Length() - 1; i >= 0; --i)
	{
		m_boneGroupRefs.Add(other.m_boneGroupRefs.At(i));
	}
	return *this;
}

TXMLBoneGroupSkeletonData::TXMLBoneGroupSkeletonData(const char* name) : m_name(name) // FUNCTION: SHH 0x10fa6a70 // FUNCTION: SHH360 0x822223c0
{
	m_dBoneGroups.Clear();
	m_dFileNames.Clear();
	TString fileName("%s_bonegroup", name);
	fileName.ToLower();
	m_dFileNames.Add(fileName);
}

TXMLBoneGroupSkeletonData::TXMLBoneGroupSkeletonData(const TString& name) : m_name(name) // FUNCTION: SHH 0x10fa6b30 // FUNCTION: SHH360 0x82222488
{
	m_dBoneGroups.Clear();
	m_dFileNames.Clear();
	TString fileName = name + TString("_bonegroup");
	fileName.ToLower();
	m_dFileNames.Add(fileName);
}

TXMLBoneGroupSkeletonData::TXMLBoneGroupSkeletonData(const TXMLBoneGroupSkeletonData& other) : m_name(other.m_name) // FUNCTION: SHH 0x10fa6c20 // FUNCTION: SHH360 0x82222568
{
	m_dBoneGroups.Clear();
	for (int i = other.m_dBoneGroups.Length() - 1; i >= 0; --i)
	{
		m_dBoneGroups.Add(other.m_dBoneGroups.At(i));
	}
	m_dFileNames.Clear();
	for (int i = other.m_dFileNames.Length() - 1; i >= 0; --i)
	{
		m_dFileNames.Add(other.m_dFileNames.At(i));
	}
}

TXMLBoneGroupSkeletonData& TXMLBoneGroupSkeletonData::operator=(const TXMLBoneGroupSkeletonData& other) // FUNCTION: SHH 0x10fa6d30 // FUNCTION: SHH360 0x82222768
{
	m_name = other.m_name;
	m_dBoneGroups.Clear();
	for (int i = other.m_dBoneGroups.Length() - 1; i >= 0; --i)
	{
		m_dBoneGroups.Add(other.m_dBoneGroups.At(i));
	}
	m_dFileNames.Clear();
	for (int i = other.m_dFileNames.Length() - 1; i >= 0; --i)
	{
		m_dFileNames.Add(other.m_dFileNames.At(i));
	}
	return *this;
}

bool TXMLBoneGroupSkeletonData::operator==(const TXMLBoneGroupSkeletonData& other) // FUNCTION: SHH 0x10fa6df0 // FUNCTION: SHH360 0x82222900
{
	if (m_name != other.m_name || m_dBoneGroups.Length() != other.m_dBoneGroups.Length() || m_dFileNames.Length() != other.m_dFileNames.Length())
	{
		return false;
	}
	for (int i = other.m_dBoneGroups.Length() - 1; i >= 0; --i)
	{
		if (m_dBoneGroups[i] != other.m_dBoneGroups[i])
		{
			return false;
		}
	}
	for (int i = m_dFileNames.Length() - 1; i >= 0; --i)
	{
		if (m_dFileNames[i] != other.m_dFileNames[i])
		{
			return false;
		}
	}
	return true;
}

bool TXMLBoneGroupSkeletonData::operator!=(const TXMLBoneGroupSkeletonData& other) // FUNCTION: SHH 0x10fa6f70 // FUNCTION: SHH360 0x82222ae8
{
	return !(*this == other);
}

























































void TXMLBoneGroupSkeletonData::AddBoneGroup(const TXMLBoneGroup& boneGroup) // FUNCTION: SHH 0x10fa6fa0 // FUNCTION: SHH360 0x82222b18
{
	ASSERTMSG(m_dBoneGroups.AddUnique(boneGroup) != -1, TString("Bone Group %s is not unique for skeleton %s", boneGroup.GetName().ToCharPtr(), m_name.ToCharPtr()));
}

void TXMLBoneGroupSkeletonData::AddFileName(const char* name) // FUNCTION: SHH 0x10fa70c0 // FUNCTION: SHH360 0x82222bf0
{
	AddFileName(TString(name));
}

void TXMLBoneGroupSkeletonData::AddFileName(const TString& name) // FUNCTION: SHH 0x10fa7130 // STUB: SHH360 0x82222c38
{
	TString file(name);
	file.ToLower();
	file.Path_StripExt();




	ASSERTMSG(m_dFileNames.AddUnique(file)!=-1, TString("File name %s is not unique for skeleton %s", *name, m_name.ToCharPtr()));
}

const int TXMLBoneGroupSkeletonData::GetBoneGroupHandle(const char* name) const // FUNCTION: SHH 0x10fa7280 // FUNCTION: SHH360 0x82222d18
{
	return GetBoneGroupHandle(TIDString(name));
}

const int TXMLBoneGroupSkeletonData::GetBoneGroupHandle(const TString& name) const // FUNCTION: SHH 0x10fa72f0 // FUNCTION: SHH360 0x82222d68
{
	return GetBoneGroupHandle(TIDString(name));
}

const int TXMLBoneGroupSkeletonData::GetBoneGroupHandle(const TIDString& name) const // FUNCTION: SHH 0x10fa7360 // FUNCTION: SHH360 0x82222db8
{
	for (int i = m_dBoneGroups.Length() - 1; i >= 0; --i)
	{
		if (name == m_dBoneGroups.At(i).GetName())
		{
			return i;
		}
	}
	return -1;
}

TBoneInstance::TBoneInstance(const TIDString& name, int index) : m_name(name), m_index(index) // FUNCTION: SHH 0x10fa73d0 // FUNCTION: SHH360 0x82222ea8
{
}

TBoneInstance::TBoneInstance(const TXMLIDSRef& bone, int index) : m_index(index) // FUNCTION: SHH 0x10fa7400 // FUNCTION: SHH360 0x82222ec8
{
	m_name = bone.m_name;
}

TBoneInstance::TBoneInstance(const TBoneInstance& other) : m_name(other.m_name), m_index(other.m_index) // FUNCTION: SHH 0x10fa7460 // FUNCTION: SHH360 0x82222f00
{
}

THierarchicalBoneInstance::THierarchicalBoneInstance(const TIDString& name) : m_root(name, 0), m_bBonesFound(false) // FUNCTION: SHH 0x10fa74a0 // FUNCTION: SHH360 0x82222f28
{
	m_bones.Clear();
}

THierarchicalBoneInstance::THierarchicalBoneInstance(const THierarchicalBoneInstance& other)
	: m_root(other.m_root), m_bBonesFound(other.m_bBonesFound) // FUNCTION: SHH 0x10fa7520 // FUNCTION: SHH360 0x82222fb8
{
	m_bones.Clear();
	for (int i = other.m_bones.Length() - 1; i >= 0; --i)
	{
		m_bones.Add(TBoneInstance(other.m_bones[i]));

	}
}

THierarchicalBoneInstance& THierarchicalBoneInstance::operator=(const THierarchicalBoneInstance& other) // FUNCTION: SHH 0x10fa7610 // FUNCTION: SHH360 0x82223108
{
	// Assignment preserves the destination's m_bBonesFound flag.
	m_root = other.m_root;
	m_bones.Clear();
	for (int i = other.m_bones.Length() - 1; i >= 0; --i)
	{
		m_bones.Add(TBoneInstance(other.m_bones[i]));

	}
	return *this;
}

bool THierarchicalBoneInstance::operator==(const THierarchicalBoneInstance& other) const // FUNCTION: SHH 0x10fa76f0 // STUB: SHH360 0x82223210
{
	if (m_bones.Length() != other.m_bones.Length() || m_root != other.m_root)
	{
		return false;
	}
	for (int i = m_bones.Length() - 1; i >= 0; --i)
	{
		if (!(m_bones[i] == other.m_bones[i]))
		{
			return false;
		}
	}
	return true;
}

bool THierarchicalBoneInstance::operator!=(const THierarchicalBoneInstance& other) const // FUNCTION: SHH 0x10fa7810 // FUNCTION: SHH360 0x822233e8
{
	return !(*this == other);
}
























bool THierarchicalBoneInstance::Init(HavokAnimationAPI::THavokSkeletonData* skeleton) // FUNCTION: SHH 0x10fa7840 // FUNCTION: SHH360 0x82223418
{
	ASSERTMSG(skeleton, TString("THavokSkeletonData pointer is NULL in heirarchical bone instance %s this is not allowed", m_root.GetBoneName().ToCharPtr()));
	m_bBonesFound = true;
	if (skeleton->GetBoneIndex(m_root.GetBoneName()) < 0)
	{
		return false;
	}
	m_root.SetBoneIndex(skeleton->GetBoneIndex(m_root.GetBoneName()));
	for (int i = skeleton->GetNumBones() - 1; i >= 0; --i)
	{
		for (int parent = skeleton->GetBoneParentIndex(i); parent >= 0 && parent < skeleton->GetNumBones(); parent = skeleton->GetBoneParentIndex(parent))
		{
			if (parent == m_root.GetBoneIndex())
			{
				m_bones.Add(TBoneInstance(TIDString(skeleton->GetBoneName(i)), i));
				break;
			}
		}
	}
	return true;
}



















TBoneGroupInstance::TBoneGroupInstance(int boneGroup, HavokAnimationAPI::THavokSkeletonData* skeleton, int skeletonData)
	: m_iBoneGroup(boneGroup), m_pAnimTarget(0), m_pSkeleton(skeleton), m_bBonesFound(false) // FUNCTION: SHH 0x10fa7b10 // FUNCTION: SHH360 0x82223600
{
	ASSERTMSG(m_pSkeleton, TString("THavokSkeletonData pointer is NULL in bone group instance this is not allowed"));
	ASSERTMSG(skeletonData!=INVALID_BONE_GROUP_SKELETON_DATA, TString("Invalid skeleton data this skeleton does not exists in bone group manager"));
	m_iSkeletonData = skeletonData;
	m_dBones.Clear();
	m_dUnfinishedGroups.Clear();
	m_dUnfinishedGroups.Add(NULL);
}




TBoneGroupInstance::TBoneGroupInstance(const TBoneGroupInstance& other)
	: m_iBoneGroup(other.m_iBoneGroup), m_pSkeleton(other.m_pSkeleton), m_bBonesFound(other.m_bBonesFound) // FUNCTION: SHH 0x10fa7d20 // FUNCTION: SHH360 0x82223838
{
	ASSERTMSG(m_pSkeleton, TString("THavokSkeletonData pointer is NULL in bone group instance this is not allowed"));
	m_dBones.Clear();
	m_dUnfinishedGroups.Clear();
	m_dExcludedBones.Clear();
	for (int i = other.m_dBones.Length() - 1; i >= 0; --i)
	{
		m_dBones.Add(TBoneInstance(other.m_dBones[i]));
	}
	for (int i = other.m_dUnfinishedGroups.Length() - 1; i >= 0; --i)
	{
		m_dUnfinishedGroups.Add(other.m_dUnfinishedGroups[i]);
	}
	for (int i = other.m_dExcludedBones.Length() - 1; i >= 0; --i)
	{
		m_dExcludedBones.Add(other.m_dExcludedBones.At(i));
	}
	if (m_pAnimTarget && other.m_pAnimTarget)
	{
		*m_pAnimTarget = *other.m_pAnimTarget;
	}
	else if (!m_pAnimTarget)
	{
		m_pAnimTarget = new TCBoneAnimTarget(*other.m_pAnimTarget);
	}
	else
	{
		delete m_pAnimTarget;
		m_pAnimTarget = 0;
	}
	m_iSkeletonData = other.m_iSkeletonData;
}

TBoneGroupInstance::~TBoneGroupInstance() // FUNCTION: SHH 0x10fa8130 // STUB: SHH360 0x82223c98
{
	if (m_pAnimTarget)
	{
		delete m_pAnimTarget;
		m_pAnimTarget = 0;
	}
}

TBoneGroupInstance& TBoneGroupInstance::operator=(const TBoneGroupInstance& other) // FUNCTION: SHH 0x10fa81e0 // FUNCTION: SHH360 0x82223d60
{
	m_iSkeletonData = other.m_iSkeletonData;
	m_pSkeleton = other.m_pSkeleton;
	if (m_pAnimTarget && other.m_pAnimTarget)
	{
		*m_pAnimTarget = *other.m_pAnimTarget;
	}
	else if (!m_pAnimTarget)
	{
		m_pAnimTarget = new TCBoneAnimTarget(*other.m_pAnimTarget);
	}
	else
	{
		delete m_pAnimTarget;
		m_pAnimTarget = 0;
	}
	m_dBones.Clear();
	m_dUnfinishedGroups.Clear();
	// The original then shares the other instance's target pointer, dropping the copy made above.
	m_pAnimTarget = other.m_pAnimTarget;
	for (int i = other.m_dBones.Length() - 1; i >= 0; --i)
	{
		m_dBones.Add(other.m_dBones[i]);
	}
	for (int i = other.m_dUnfinishedGroups.Length() - 1; i >= 0; --i)
	{
		m_dUnfinishedGroups.Add(other.m_dUnfinishedGroups.At(i));
	}
	for (int i = other.m_dExcludedBones.Length() - 1; i >= 0; --i)
	{
		m_dExcludedBones.Add(other.m_dExcludedBones.At(i));
	}
	if (m_dUnfinishedGroups.Length() == 0)
	{
		m_dUnfinishedGroups.Shrink();
	}
	m_iBoneGroup = other.m_iBoneGroup;
	return *this;
}



























void TBoneGroupInstance::CreateTCBoneAnimTarget() // FUNCTION: SHH 0x10fa8470 // FUNCTION: SHH360 0x82224008
{
	ASSERTMSG(!m_pAnimTarget, TString("TCBoneAnimTarget already exists in bone group &s for skeleton", TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(m_iBoneGroup).GetName().ToCharPtr()));
	m_pAnimTarget = new TCBoneAnimTarget;
	m_pAnimTarget->m_name = GetName();
	m_pAnimTarget->m_nBones = m_dBones.Length();
	m_pAnimTarget->m_bones = new int[m_pAnimTarget->m_nBones];
	for (int i = m_dBones.Length() - 1; i >= 0; --i)
	{
		m_pAnimTarget->m_bones[i] = m_dBones.At(i).GetBoneIndex();
	}
}




int TBoneGroupInstance::GetBoneIndex(const TIDString& name) const // FUNCTION: SHH 0x10fa86e0 // FUNCTION: SHH360 0x82224238
{
	ASSERTMSG(m_dUnfinishedGroups.Length()==0, TString("Illegal call to GetBoneIndex initialization is not complete"));
	ASSERTMSG(m_bBonesFound, TString("Trying to initialize bone group without calling GetBonesFromSkeleton this is not allowed"));
	for (int i = m_dBones.Length() - 1; i >= 0; --i)
	{
		if (name == m_dBones.At(i).GetBoneName())
		{
			return m_dBones.At(i).GetBoneIndex();
		}
	}
	return -1;
}



void TBoneGroupInstance::GetBoneIndices(TArray<int>& indices) const // FUNCTION: SHH 0x10fa8940 // FUNCTION: SHH360 0x82224460
{
	ASSERTMSG(m_dUnfinishedGroups.Length()==0, TString("Illegal call to GetBoneInstances initialization is not complete"));
	ASSERTMSG(m_bBonesFound, TString("Trying to initialize bone group %s without calling GetBonesFromSkeleton this is not allowed"));
	for (int i = m_dBones.Length() - 1; i >= 0; --i)
	{
		indices.Add(m_dBones.At(i).GetBoneIndex());
	}
}


const int TBoneGroupInstance::GetBoneHandle(const TIDString& name) const // FUNCTION: SHH 0x10fa8b20 // FUNCTION: SHH360 0x822245f8
{
	ASSERTMSG(m_dUnfinishedGroups.Length()==0, TString("Illegal call to GetBoneHandle initialization is not complete"));
	ASSERTMSG(m_bBonesFound, TString("Trying to initialize bone group without calling GetBonesFromSkeleton this is not allowed"));
	for (int i = m_dBones.Length() - 1; i >= 0; --i)
	{
		if (name == m_dBones.At(i).GetBoneName())
		{
			return i;
		}
	}
	return -1;
}

void TBoneGroupInstance::GetBonesFromSkeleton() // FUNCTION: SHH 0x10fa8d70 // FUNCTION: SHH360 0x822247c8
{
	m_bBonesFound = true;
	m_dExcludedBones.Clear();
	GetBonesFromSkeleton(m_iBoneGroup);
}

void TBoneGroupInstance::RemoveReferences() // FUNCTION: SHH 0x10fa8db0 // FUNCTION: SHH360 0x82224818
{
	for (int i = m_dUnfinishedGroups.Length() - 1; i >= 0; --i)
	{
		ResolveReference(m_dUnfinishedGroups[i]);
	}
	m_dUnfinishedGroups.Clear();
	m_dUnfinishedGroups.Shrink();
	m_dExcludedBones.Clear();
	m_dExcludedBones.Shrink();
	CreateTCBoneAnimTarget();
}

void TBoneGroupInstance::GetBonesFromSkeleton(int group) // FUNCTION: SHH 0x10fa8e70 // STUB: SHH360 0x82224970
{
	bool isOwnGroup = (m_iBoneGroup == group);
	TArray<TIDString> exclusions;
	exclusions.Clear();
	if (isOwnGroup)
	{
		for (int i = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedBoneNames().Length() - 1; i >= 0; --i)
		{
			m_dExcludedBones.Add(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedBoneNames()[i].GetName());
		}
	}
	else
	{
		for (int i = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedBoneNames().Length() - 1; i >= 0; --i)
		{
			exclusions.Add(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedBoneNames()[i].GetName());
		}
	}
	TArray<THierarchicalBoneInstance> hierarchicalBones;
	for (int i = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedHierarchicalBoneNames().Length() - 1; i >= 0; --i)
	{
		THierarchicalBoneInstance bone(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedHierarchicalBoneNames()[i].GetName());
		if (bone.Init(m_pSkeleton))
		{
			if (isOwnGroup)
			{
				m_dExcludedBones.Add(bone.GetRootBone().GetBoneName());
				for (int j = bone.GetChildBones().Length() - 1; j >= 0; --j)
				{
					m_dExcludedBones.Add(bone.GetChildBones()[j].GetBoneName());
				}
			}
			else
			{
				exclusions.Add(bone.GetRootBone().GetBoneName());
				for (int j = bone.GetChildBones().Length() - 1; j >= 0; --j)
				{
					exclusions.Add(bone.GetChildBones()[j].GetBoneName());
				}
			}
		}
		else
		{
			Warning(WARNING_Scripting, TString("Invalid excluded hierarchical bone name %s in bone group %s", TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedHierarchicalBoneNames()[i].GetName().ToCharPtr(), TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetName().ToCharPtr()));
		}
	}
	for (int i = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetHierarchicalBoneNames().Length() - 1; i >= 0; --i)
	{
		if (!IsExcluded(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetHierarchicalBoneNames()[i].GetName(), exclusions))
		{
			THierarchicalBoneInstance bone(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetHierarchicalBoneNames()[i].GetName());
			if (bone.Init(m_pSkeleton))
			{
				hierarchicalBones.Add(bone);
			}
			else
			{
				// Original bug: reads exclusions hierarchical bone array instead of hierarchical bones.
				Warning(WARNING_Scripting, TString("Invalid bone name %s in bone group %s", TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedHierarchicalBoneNames()[i].GetName().ToCharPtr(), TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetName().ToCharPtr()));
			}
		}
	}
	for (int i = hierarchicalBones.Length() - 1; i >= 0; --i)
	{
		m_dBones.Add(hierarchicalBones[i].GetRootBone());
		for (int j = hierarchicalBones[i].GetChildBones().Length() - 1; j >= 0; --j)
		{
			if (!IsExcluded(hierarchicalBones[i].GetChildBones()[j].GetBoneName(), exclusions))
			{
				m_dBones.Add(hierarchicalBones[i].GetChildBones()[j]);
			}
		}
	}
	for (int i = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetBoneNames().Length() - 1; i >= 0; --i)
	{
		if (m_pSkeleton->GetBoneIndex(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetBoneNames()[i].GetName()) > 0)
		{
			if (!IsExcluded(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetBoneNames()[i].GetName(), exclusions))
			{
				m_dBones.Add(TBoneInstance(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetBoneNames()[i], m_pSkeleton->GetBoneIndex(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetBoneNames()[i].GetName())));
			}
		}
		else
		{
			Warning(WARNING_Scripting, TString("Unknown Bone %s in bone group %s", TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetBoneNames()[i].GetName().ToCharPtr(), TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetName().ToCharPtr()));
		}
	}
}



































bool TBoneGroupInstance::Init() // FUNCTION: SHH 0x10fa9b40 // STUB: SHH360 0x822279f8
{
	ASSERTMSG(m_bBonesFound, TString("Trying to initialize a bone group without calling GetBonesFromSkeleton this is not allowed"));
	m_dUnfinishedGroups.Clear();
	for (int i = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(m_iBoneGroup).GetBoneGroupRefNames().Length() - 1; i >= 0; --i)
	{
		int handle = TBoneGroupManager::Instance()->GetBoneGroupInstanceHandle(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(m_iBoneGroup).GetBoneGroupRefNames()[i].GetName(), m_pSkeleton);
		if (handle != -1 && !TBoneGroupManager::Instance()->GetBoneGroupInstance(handle)->InitComplete())
		{
			m_dUnfinishedGroups.Add(TBoneGroupManager::Instance()->GetBoneGroupInstance(handle));
		}
		else if (handle != -1)
		{
			for (int j = TBoneGroupManager::Instance()->GetBoneGroupInstance(handle)->GetBoneInstances().Length() - 1; j >= 0; --j)
			{
				if (!IsExcluded(TBoneGroupManager::Instance()->GetBoneGroupInstance(handle)->GetBoneInstances()[j].GetBoneName()))
				{
					m_dBones.Add(TBoneGroupManager::Instance()->GetBoneGroupInstance(handle)->GetBoneInstances()[j]);
				}
			}
		}
	}
	if (m_dUnfinishedGroups.Length() == 0)
	{
		m_dUnfinishedGroups.Shrink();
		m_dExcludedBones.Clear();
		m_dExcludedBones.Shrink();
		CreateTCBoneAnimTarget();
	}
	return m_dUnfinishedGroups.Length() == 0;
}








bool TBoneGroupInstance::FinishInit() // FUNCTION: SHH 0x10fa9ee0 // STUB: SHH360 0x82228360
{
	for (int i = m_dUnfinishedGroups.Length() - 1; i >= 0; --i)
	{
		if (m_dUnfinishedGroups[i]->InitComplete())
		{
			for (int j = m_dUnfinishedGroups[i]->GetBoneInstances().Length() - 1; j >= 0; --j)
			{
				if (!IsExcluded(m_dUnfinishedGroups[i]->GetBoneInstances()[j].GetBoneName()))
				{
					m_dBones.Add(m_dUnfinishedGroups[i]->GetBoneInstances()[j]);
				}
			}
			m_dUnfinishedGroups.Remove(i);
		}
	}
	if (m_dUnfinishedGroups.Length() == 0)
	{
		m_dExcludedBones.Clear();
		m_dUnfinishedGroups.Shrink();
		m_dExcludedBones.Shrink();
		CreateTCBoneAnimTarget();
	}
	return m_dUnfinishedGroups.Length() == 0;
}



void TBoneGroupInstance::CleanupLevelData() // FUNCTION: SHH 0x10faa100 // FUNCTION: SHH360 0x822287b0
{
	m_dUnfinishedGroups.Reset();
	m_dExcludedBones.Reset();
	m_dBones.Reset();
	if (m_pAnimTarget)
	{
		delete m_pAnimTarget;
		m_pAnimTarget = 0;
	}
}











void TBoneGroupInstance::ResolveReference(const TBoneGroupInstance* boneGroup) // FUNCTION: SHH 0x10faa170 // MATCH-PENDING: R17, explicit TBoneGroupManager qualification changes /Ob1 cost but is not established by the X360 calls. // STUB: SHH360 0x82228850
{
	ASSERTMSG(boneGroup, TString("NULL pointer passes into ResolveReference tell Neal this should never happen"));
	Warning(WARNING_Scripting, TString("Bone group instance could not finish init constains a circular reference", boneGroup->GetName().ToCharPtr()));

	TArray<int> queue;
	queue.Clear();
	queue.Add(TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroupHandle(boneGroup->GetName()));

	TArray<int> checkList;
	checkList.Clear();
	checkList.Add(TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroupHandle(boneGroup->GetName()));

	while (queue.Length() > 0)
	{
		int currentGroup = queue.Pop();
		GetBonesFromSkeleton(currentGroup);

		for (int i = TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(currentGroup).GetBoneGroupRefNames().Length() - 1; i >= 0; --i)
		{
			int hnd = TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupInstanceHandle(
				TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(currentGroup).GetBoneGroupRefNames()[i].GetName(),
				m_pSkeleton);

			ASSERTMSG(hnd!=INVALID_BONE_GROUP_INSTANCE, TString("Invalid bone group instance handle in ResolveReference this should never happen the problem is most likely in CreateBoneGroupInstance"));

			if (TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupInstance(hnd)->InitComplete())
			{
				// Original bug: initializes j but tests, decrements and indexes with outer i.
				for (int j = TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupInstance(hnd)->GetBoneInstances().Length() - 1; i >= 0; --i)
				{
					if (!IsExcluded(TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupInstance(hnd)->GetBoneInstances()[i].GetBoneName()))
					{
						m_dBones.Add(TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupInstance(hnd)->GetBoneInstances()[i]);
					}
				}
			}
			else
			{
				int hnd2 = TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroupHandle(
					TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(currentGroup).GetBoneGroupRefNames()[i].GetName());

				if (hnd2 != -1)
				{
					if (checkList.AddUnique(hnd2) == -1)
					{

						ASSERTMSG(FALSE, TString("Creating a possible circular reference in bone group %s referencing bone group %s this can cause an infinite loop in final builds so you have to remove this bone group reference", TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(currentGroup).GetName(), TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(hnd2).GetName()));
					}
					else
					{
						queue.Add(hnd2);
					}
				}
				else
				{
					Warning(WARNING_Scripting, TString("Undefined bone group %s used in bone group %s", TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(currentGroup).GetBoneGroupRefNames()[i].GetName(), TBoneGroupManager::Instance()->TBoneGroupManager::GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(currentGroup).GetName()));
				}
			}
		}
	}
}

TBoneGroupManager::TBoneGroupXmlList::TBoneGroupXmlList() // FUNCTION: SHH 0x10faaa20 // FUNCTION: SHH360 0x8222a0a8
{
	m_dBoneGroups.Clear();
	m_dFiles.Clear();
}

void TBoneGroupManager::TBoneGroupXmlList::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10faaa90 // FUNCTION: SHH360 0x8222a130
{
	f.XML_ElementList("File", m_dFiles, INT_MAX);
	f.XML_ElementList("BoneGroup", m_dBoneGroups, INT_MAX);
}

void TBoneGroupManager::AddSkeleton(const TString& name) // FUNCTION: SHH 0x10faaaf0 // STUB: SHH360 0x8222a1a0
{
	TString skeletonFile = name + TString("_bonegroup");
	bool hasXmb = false;
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(skeletonFile, RESOURCETYPE_BINARY_XML))
	{
		hasXmb = true;
	}
	bool hasXml = false;
	if (IStandard->base.pIF->pRes->QueryResourceExists(skeletonFile, RESOURCETYPE_XML))
	{
		hasXml = true;
	}
	bool bAlreadyExists = false;
	if (GetBoneGroupSkeletonDataHandle(name) != -1)
	{
		bAlreadyExists = true;
	}
	if (bAlreadyExists || (!hasXml && !hasXmb))
	{
		return;
	}
	m_dBoneGroupSkeletonData.Push(TXMLBoneGroupSkeletonData(name));
	int skelIdx = m_dBoneGroupSkeletonData.Length() - 1;
	for (int i = 0; i < m_dBoneGroupSkeletonData[skelIdx].GetFileNames().Length(); ++i)
	{
		TFileName fileName(m_dBoneGroupSkeletonData[skelIdx].GetFileNames()[i].GetBufPtr(), LOWERCASE);
		fileName.SetExt("xml");
		TBoneGroupXmlList list;
		bool bLoaded = false;
		bool found = false;
		TFileName path;
		if ((IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT), RESOURCETYPE_BINARY_XML, path)) || IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT), RESOURCETYPE_XML, path))
		{
			found = true;
			bLoaded = TXMLDataLoader::XML_Deserialize("BoneGroups", list, path, true);
		}
		else
		{
			Warning(WARNING_Scripting, TString("Invalid Bone Group File Name %s", skeletonFile.GetBufPtr()));
		}
		if (found && !bLoaded)
		{
			Warning(WARNING_Scripting, TString("XML Deserialize Failed For Bone Group File Name %s", m_dBoneGroupSkeletonData[skelIdx].GetFileNames()[i].GetBufPtr()));
		}
		else if (bLoaded)
		{
			InsertNewEntries(list, skelIdx);
		}
	}
}












TBoneGroupManager* TBoneGroupManager::ms_pInstance;
#ifndef _XBOX
TBoneGroupManager* TBoneGroupManager::Instance() // FUNCTION: SHH 0x10fab150
{
	if (!ms_pInstance)
	{
		ms_pInstance = new TBoneGroupManager;
	}
	return ms_pInstance;
}
#endif
TBoneGroupInstance* TBoneGroupManager::GetBoneGroupInstance(const TIDString& name, TArray<int>& indices) // FUNCTION: SHH 0x10fab1e0 // STUB: SHH360 0x8222a8a0
{
	for (int i = indices.Length() - 1; i >= 0; --i)
	{
		if (GetBoneGroupInstance(indices[i])->GetName() == name)
		{
			return GetBoneGroupInstance(indices[i]);
		}
	}
	return 0;
}

TBoneGroupManager::TBoneGroupManager() // FUNCTION: SHH 0x10fab270 // FUNCTION: SHH360 0x8222acf8
{
	m_dBoneGroupSkeletonData.Clear();
	m_dBoneGroupInstances.Clear();
	m_dLevelInstances.Clear();
}

TBoneGroupManager::~TBoneGroupManager() // FUNCTION: SHH 0x10fab300 // STUB: SHH360 0x8222ae40
{
	for (int i = m_dBoneGroupInstances.Length() - 1; i >= 0; --i)
	{
		delete m_dBoneGroupInstances.At(i);
	}
}

void TBoneGroupManager::DeleteInstance() // FUNCTION: SHH 0x10fab3f0 // FUNCTION: SHH360 0x8222b020
{
	if (ms_pInstance)
	{
		delete ms_pInstance;
		ms_pInstance = 0;
	}
}









void TBoneGroupManager::AddBoneGroupSkeletonData(const TXMLBoneGroupSkeletonData& skeletonData) // FUNCTION: SHH 0x10fab440 // FUNCTION: SHH360 0x8222b070
{
	ASSERTMSG(GetBoneGroupSkeletonDataHandle(skeletonData.GetName())==INVALID_BONE_GROUP_SKELETON_DATA, TString("Trying to add non unique skeleton data %s to the bone group manager", skeletonData.GetName().ToCharPtr()));
	m_dBoneGroupSkeletonData.Add(skeletonData);
}

const int TBoneGroupManager::GetBoneGroupSkeletonDataHandle(const TIDString& name) const // FUNCTION: SHH 0x10fab540 // FUNCTION: SHH360 0x8222b120
{
	for (int i = m_dBoneGroupSkeletonData.Length() - 1; i >= 0; --i)
	{
		if (name == m_dBoneGroupSkeletonData.At(i).GetName())
		{
			return i;
		}
	}
	return -1;
}

const int TBoneGroupManager::GetBoneGroupInstanceHandle(const TIDString& name, const HavokAnimationAPI::THavokSkeletonData* skeleton) const // FUNCTION: SHH 0x10fab5b0 // STUB: SHH360 0x8222b210
{
	for (int i = m_dBoneGroupInstances.Length() - 1; i >= 0; --i)
	{
		if (m_dBoneGroupInstances[i]->GetSkeletonPtr() == skeleton && m_dBoneGroupInstances[i]->GetName() == name)
		{
			return i;
		}
	}
	return -1;
}

void TBoneGroupManager::GetAttachedBoneGroupInstances(HavokAnimationAPI::THavokSkeletonData* skeleton, TArray<int>& indices) // FUNCTION: SHH 0x10fab650 // Verify the array and skeleton accessor temporaries. // FUNCTION: SHH360 0x8222b3c0
{
	indices.Clear();
	for (int i = m_dBoneGroupInstances.Length() - 1; i >= 0; --i)
	{
		if (m_dBoneGroupInstances[i]->GetSkeletonPtr() == skeleton)
			indices.Add(i);
	}
}

void TBoneGroupManager::InsertNewEntries(TBoneGroupXmlList& groups, int index) // FUNCTION: SHH 0x10fab6d0 // Verify the record and file-name array accessor temporaries. // FUNCTION: SHH360 0x8222b4b8
{
	for (int i = groups.m_dBoneGroups.Length() - 1; i >= 0; --i)
	{
		m_dBoneGroupSkeletonData.At(index).AddBoneGroup(groups.m_dBoneGroups[i]);
	}
	for (int i = groups.m_dFiles.Length() - 1; i >= 0; --i)
	{
		m_dBoneGroupSkeletonData.At(index).AddFileName(groups.m_dFiles[i].GetName());
	}
}


const int TBoneGroupManager::RegisterBoneGroupInstance(const TIDString& name, HavokAnimationAPI::THavokSkeletonData* skeleton, const TString& skeletonName) // FUNCTION: SHH 0x10fab780 // STUB: SHH360 0x8222b690
{
	int handle = GetBoneGroupInstanceHandle(name, skeleton);
	if (handle == -1)
	{
		int skeletonData = GetBoneGroupSkeletonDataHandle(skeletonName);
		if (skeletonData == INVALID_BONE_GROUP_SKELETON_DATA)
		{
			Warning(WARNING_Scripting, TString("Invalid skeleton data %s trying to create a bone group from a skeleton without a bone group xml file", *skeletonName));
		}
		else
		{
			int boneGroup = GetBoneGroupSkeletonData(skeletonData).GetBoneGroupHandle(name);
			if (boneGroup != -1)
			{
				handle = CreateBoneGroupInstance(boneGroup, skeleton, skeletonName, true);
			}
			else
			{
				Warning(WARNING_Scripting, TString("INVALID BONE GROUP REFERENCE: when trying to create bone group %s", name.ToCharPtr()));
				return -1;
			}
		}
	}
	return handle;
}

















void TBoneGroupManager::GetBoneGroupDebugInfo(TArray<TSkeletonBoneGroupsDebugInfo>& debugInfo) // FUNCTION: SHH 0x10fab9b0 // MATCH-PENDING: R17, explicit TBoneGroupManager qualification changes /Ob1 cost but is not established by the X360 calls. // STUB: SHH360 0x8222b828
{
	debugInfo.Clear();
	for (int i = m_dBoneGroupInstances.Length() - 1; i >= 0; --i)
	{
		TBoneGroupDebugInfo boneGroup;
		boneGroup.m_name = m_dBoneGroupInstances[i]->GetName().ToString();
		for (int j = m_dBoneGroupInstances[i]->GetBoneInstances().Length() - 1; j >= 0; --j)
		{
			TBoneDebugInfo bone;
			bone.m_name = m_dBoneGroupInstances[i]->GetBoneInstances()[j].GetBoneName().ToString();
			bone.m_index = m_dBoneGroupInstances[i]->GetBoneInstances()[j].GetBoneIndex();
			boneGroup.m_dBones.Add(bone);
		}
		int index = -1;
		for (int j = debugInfo.Length() - 1; j >= 0; --j)
		{
			if (debugInfo[j].m_name == TBoneGroupManager::GetBoneGroupSkeletonData(m_dBoneGroupInstances[i]->GetBoneGroupSkeletonDataHandle()).GetName().ToString())
			{
				index = j;
			}
		}
		if (index >= 0)
		{
			debugInfo[index].m_dBoneGroups.Add(boneGroup);
		}
		else
		{
			TSkeletonBoneGroupsDebugInfo newSkeleton;
			newSkeleton.m_name = TBoneGroupManager::GetBoneGroupSkeletonData(m_dBoneGroupInstances[i]->GetBoneGroupSkeletonDataHandle()).GetName().ToString();
			newSkeleton.m_dBoneGroups.Add(boneGroup);
			debugInfo.Add(newSkeleton);
		}
	}
}



void TBoneGroupManager::HandleSkeletonDestruction(HavokAnimationAPI::THavokSkeletonData*) // FUNCTION: SHH 0x10fabe30 // Verify the level-heap guard and deleting-destructor dispatch. // FUNCTION: SHH360 0x8222c4f0
{
	// The PC build clears all level-heap instances when a skeleton is destroyed.
	for (int i = m_dBoneGroupInstances.Length() - 1; i >= 0; --i)
	{
		TBoneGroupInstance* pInstance = m_dBoneGroupInstances.At(i);
		if (pInstance && !Mem_DataIsInGlobalHeap(pInstance))
		{
			pInstance->CleanupLevelData();
			delete pInstance;
			m_dBoneGroupInstances.Remove(i);
		}
	}
}
const int TBoneGroupManager::CreateBoneGroupInstance(int group, HavokAnimationAPI::THavokSkeletonData* skeleton, const TString& name, bool recurse) // FUNCTION: SHH 0x10fabee0 // STUB: SHH360 0x8222c5f8
{
	ASSERTMSG(skeleton, TString("Invalid skeleton pointer in CreateBoneGroup tell Neal this should never happen"));
	int skeletonData = GetBoneGroupSkeletonDataHandle(name);

	ASSERTMSG(skeletonData != INVALID_BONE_GROUP_SKELETON_DATA, TString("Invalid skeleton data %s in end registration tell Neal this should never happen", skeleton->GetModelName().GetBufPtr()));
	TArray<int> queue;
	queue.Clear();
	queue.Add(group);
	TArray<TBoneGroupInstance*> created;
	created.Clear();
	while (queue.Length() > 0)
	{
		int current = queue.Pop();
		TBoneGroupInstance* instance = new TBoneGroupInstance(current, skeleton, skeletonData);
		if (recurse)
		{
			instance->GetBonesFromSkeleton();
			created.Add(instance);
		}
		m_dBoneGroupInstances.Add(instance);
		for (int i = GetBoneGroupSkeletonData(skeletonData).GetBoneGroup(current).GetBoneGroupRefNames().Length() - 1; i >= 0; --i)
		{
			if (GetBoneGroupInstanceHandle(GetBoneGroupSkeletonData(skeletonData).GetBoneGroup(current).GetBoneGroupRefNames()[i].GetName(), skeleton) == -1)
			{
				int refGroup = GetBoneGroupSkeletonData(skeletonData).GetBoneGroupHandle(GetBoneGroupSkeletonData(skeletonData).GetBoneGroup(current).GetBoneGroupRefNames()[i].GetName());
				if (refGroup != -1)
				{
					queue.Add(refGroup);
				}
				else
				{
					Warning(WARNING_Scripting, TString("Using undefined bone group %s to create bone group instance %s ", GetBoneGroupSkeletonData(skeletonData).GetBoneGroup(current).GetBoneGroupRefNames()[i].GetName().ToCharPtr(), GetBoneGroupSkeletonData(skeletonData).GetBoneGroup(group).GetName().ToCharPtr()));
				}
			}
		}
	}
	for (int i = created.Length() - 1; i >= 0; --i)
	{
		if (created[i]->Init())
		{
			created.Remove(i);
		}
	}
	while (created.Length() > 0 && recurse)
	{
		bool progress = false;
		for (int i = created.Length() - 1; i >= 0; --i)
		{
			if (created[i]->FinishInit())
			{
				progress = true;
				created.Remove(i);
			}
		}
		if (!progress)
		{
			for (int i = created.Length() - 1; i >= 0; --i)
			{
				created[i]->RemoveReferences();
			}
			break;
		}
	}
	return GetBoneGroupInstanceHandle(GetBoneGroupSkeletonData(skeletonData).GetBoneGroup(group).GetName(), skeleton);
}











void TBoneGroupManager::GetAllBoneGroupFileNames(const char* skeletonName, TArray<TString>& dFileNames) // FUNCTION: SHH 0x10fac650 // STUB: SHH360 0x8222d7d0
{
	dFileNames.Clear();
	TString fileName(skeletonName);
	fileName.Path_StripPath();
	fileName.Path_StripExt();
	fileName.Append(TString("_bonegroup"));
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(fileName, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(fileName, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_XML, 0);
	}
	else
	{
		return;
	}
	dFileNames.Add(skeletonName);
	TArray<TString> fileNameQueue;
	fileNameQueue.Push(fileName);
	TArray<TString> dEnsureUniqueFileNames;
	dEnsureUniqueFileNames.Add(fileName);
	while (fileNameQueue.Length())
	{
		TFileName filePath(fileNameQueue[0].GetBufPtr(), LOWERCASE);
		if ((IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(filePath, RESOURCETYPE_BINARY_XML)) || IStandard->base.pIF->pRes->QueryResourceExists(filePath, RESOURCETYPE_XML))
		{
			TBoneGroupXmlList tmpList;
			filePath.SetExt("xmb");
			bool bOk = false;
			TFileName path;
			if ((IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryPath(filePath.GetFile(REMOVE_EXT), RESOURCETYPE_BINARY_XML, path)) || IStandard->base.pIF->pRes->QueryPath(filePath.GetFile(REMOVE_EXT), RESOURCETYPE_XML, path))
			{
				bOk = TXMLDataLoader::XML_Deserialize("BoneGroups", tmpList, path, true);
			}
			if (!bOk)
			{
				Warning(WARNING_Scripting, TString("Pre Cache XML Deserialize Failed For Bone Group File Name %s", fileNameQueue[0].GetBufPtr()));
			}
			else
			{
				for (int i = tmpList.m_dFiles.Length() - 1; i >= 0; --i)
				{
					// Original quirk: tests AddUnique() as bool rather than >= 0.
					if (dEnsureUniqueFileNames.AddUnique(tmpList.m_dFiles[i].GetName()))
					{
						fileNameQueue.Push(tmpList.m_dFiles[i].GetName());
						dFileNames.Add(tmpList.m_dFiles[i].GetName());
					}
				}
			}
		}
		else
		{
			Warning(WARNING_Scripting, TString("Invalid Bone Group File Name %s", fileName.GetBufPtr()));
		}
		fileNameQueue.Remove(0);
	}
}

// FUNCTION: SHH 0x10facdc0 static ValidateName

// FUNCTION: SHH 0x10faf3e0 ??1TBoneGroupXmlList@TBoneGroupManager@@QAE@XZ // FUNCTION: SHH360 0x8222a800

inline const TIDString& TBoneGroupInstance::GetName() const // FUNCTION: SHH 0x10faecf0 // FUNCTION: SHH360 0x82221198
{
	return TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(m_iBoneGroup).GetName();
}

bool TBoneGroupInstance::IsExcluded(const TIDString& name, const TArray<TIDString>& exclusions) const // FUNCTION: SHH 0x10faef80 // FUNCTION: SHH360 0x82221318
{
	for (int i = exclusions.Length() - 1; i >= 0; --i)
	{
		if (name == exclusions[i])
			return true;
	}
	return IsExcluded(name);
}

inline bool TBoneGroupInstance::IsExcluded(const TIDString& name) const // FUNCTION: SHH 0x10faf010 // FUNCTION: SHH360 0x82221220
{
	for (int i = m_dExcludedBones.Length() - 1; i >= 0; --i)
	{
		if (name == m_dExcludedBones[i])
		{
			return true;
		}
	}
	return false;
}


// FUNCTION: SHH 0x10fb0b50 ??0?$TArray@PAUTBoneGroupInstance@@@@QAE@XZ // FUNCTION: SHH360 0x82230270
// FUNCTION: SHH 0x10fb0bd0 ??1?$TArray@PAUTBoneGroupInstance@@@@UAE@XZ // FUNCTION: SHH360 0x822302c8
// FUNCTION: SHH 0x10fb0cc0 ?Clear@?$TArray@PAUTBoneGroupInstance@@@@QAEXXZ // FUNCTION: SHH360 0x82230340
// FUNCTION: SHH 0x10fb0d40 ?Reset@?$TArray@PAUTBoneGroupInstance@@@@QAEXXZ // FUNCTION: SHH360 0x82230388
// FUNCTION: SHH 0x10fb0df0 ?OnHeapSwitch@?$TArray@PAUTBoneGroupInstance@@@@UAEXXZ // FUNCTION: SHH360 0x822303f0
// FUNCTION: SHH 0x10fb0e30 ?OnHeapReset@?$TArray@PAUTBoneGroupInstance@@@@UAEXXZ // FUNCTION: SHH360 0x82230410
// FUNCTION: SHH 0x10fb0ef0 ?Add@?$TArray@PAUTBoneGroupInstance@@@@QAEHABQAUTBoneGroupInstance@@@Z // FUNCTION: SHH360 0x82230498
// FUNCTION: SHH 0x10fb1050 ?Remove@?$TArray@PAUTBoneGroupInstance@@@@QAE_NH@Z // FUNCTION: SHH360 0x82230578
// FUNCTION: SHH 0x10fb35a0 ??_G?$TArray@PAUTBoneGroupInstance@@@@UAEPAXI@Z // STUB: SHH360 0x82231d88
// FUNCTION: SHH 0x10fb43f0 ?At@?$TArray@PAUTBoneGroupInstance@@@@QAEAAPAUTBoneGroupInstance@@H@Z // FUNCTION: SHH360 0x822337a8
// FUNCTION: SHH 0x10fb44e0 ?At@?$TArray@PAUTBoneGroupInstance@@@@QBEABQAUTBoneGroupInstance@@H@Z // FUNCTION: SHH360 0x82233830
// FUNCTION: SHH 0x10fb45d0 ?Erase@?$TArray@PAUTBoneGroupInstance@@@@QAEXPAPAUTBoneGroupInstance@@0@Z // FUNCTION: SHH360 0x822338b8
// FUNCTION: SHH 0x10fb46b0 ?SetAllocLength@?$TArray@PAUTBoneGroupInstance@@@@QAEXH@Z // FUNCTION: SHH360 0x82233960
// FUNCTION: SHH 0x10fb4860 ?Expand@?$TArray@PAUTBoneGroupInstance@@@@AAEXH@Z // STUB: SHH360 0x82233a78
// FUNCTION: SHH 0x10fb4900 ?MoveToNewBuffer@?$TArray@PAUTBoneGroupInstance@@@@AAEXXZ // FUNCTION: SHH360 0x82233b00
// FUNCTION: SHH 0x10fb7cd0 ?Allocate@?$TArray@PAUTBoneGroupInstance@@@@CAPAPAUTBoneGroupInstance@@H@Z // FUNCTION: SHH360 0x82237398

template TArray<TBoneGroupInstance*>::TArray();
template TArray<TBoneGroupInstance*>::~TArray();
template void TArray<TBoneGroupInstance*>::Clear();
template void TArray<TBoneGroupInstance*>::Reset();
template void TArray<TBoneGroupInstance*>::OnHeapSwitch();
template void TArray<TBoneGroupInstance*>::OnHeapReset();
template int TArray<TBoneGroupInstance*>::Add(TBoneGroupInstance* const&);
template bool TArray<TBoneGroupInstance*>::Remove(int);
template TBoneGroupInstance*& TArray<TBoneGroupInstance*>::At(int);
template TBoneGroupInstance* const& TArray<TBoneGroupInstance*>::At(int)const ;
template void TArray<TBoneGroupInstance*>::Erase(TBoneGroupInstance**, TBoneGroupInstance**);
template void TArray<TBoneGroupInstance*>::SetAllocLength(int);
template void TArray<TBoneGroupInstance*>::Expand(int);
template void TArray<TBoneGroupInstance*>::MoveToNewBuffer();
template TBoneGroupInstance** TArray<TBoneGroupInstance*>::Allocate(int);


// FUNCTION: SHH 0x10faf560 ??0?$TArray@UTBoneDebugInfo@@@@QAE@XZ // FUNCTION: SHH360 0x8222e9d0
template TArray<TBoneDebugInfo>::TArray();
// FUNCTION: SHH 0x10faf5e0 ?Add@?$TArray@UTBoneDebugInfo@@@@QAEHABUTBoneDebugInfo@@@Z // FUNCTION: SHH360 0x8222eb78
template int TArray<TBoneDebugInfo>::Add(TBoneDebugInfo const&);
// FUNCTION: SHH 0x10faf7d0 ??0?$TArray@UTBoneGroupDebugInfo@@@@QAE@XZ // FUNCTION: SHH360 0x8222ec60
template TArray<TBoneGroupDebugInfo>::TArray();
// FUNCTION: SHH 0x10faf850 ?Add@?$TArray@UTBoneGroupDebugInfo@@@@QAEHABUTBoneGroupDebugInfo@@@Z // STUB: SHH360 0x8222ee18
template int TArray<TBoneGroupDebugInfo>::Add(TBoneGroupDebugInfo const&);
// FUNCTION: SHH 0x10fafa90 ??0?$TArray@UTXMLIDSRef@@@@QAE@XZ // FUNCTION: SHH360 0x8222f6e0
template TArray<TXMLIDSRef>::TArray();
// FUNCTION: SHH 0x10fafb10 ??1?$TArray@UTXMLIDSRef@@@@UAE@XZ // FUNCTION: SHH360 0x8222f738
template TArray<TXMLIDSRef>::~TArray();
// FUNCTION: SHH 0x10fafc10 ?Clear@?$TArray@UTXMLIDSRef@@@@QAEXXZ // FUNCTION: SHH360 0x8222f7e0
template void TArray<TXMLIDSRef>::Clear();
// FUNCTION: SHH 0x10fafca0 ?OnHeapSwitch@?$TArray@UTXMLIDSRef@@@@UAEXXZ // FUNCTION: SHH360 0x8222f870
template void TArray<TXMLIDSRef>::OnHeapSwitch();
// FUNCTION: SHH 0x10fafce0 ?OnHeapReset@?$TArray@UTXMLIDSRef@@@@UAEXXZ // FUNCTION: SHH360 0x8222f890
template void TArray<TXMLIDSRef>::OnHeapReset();
// FUNCTION: SHH 0x10fafdb0 ?Add@?$TArray@UTXMLIDSRef@@@@QAEHABUTXMLIDSRef@@@Z // STUB: SHH360 0x8222f938
template int TArray<TXMLIDSRef>::Add(TXMLIDSRef const&);
// FUNCTION: SHH 0x10faff70 ??0?$TArray@UTXMLBoneGroup@@@@QAE@XZ // FUNCTION: SHH360 0x8222fa80
template TArray<TXMLBoneGroup>::TArray();
// FUNCTION: SHH 0x10fafff0 ??1?$TArray@UTXMLBoneGroup@@@@UAE@XZ // FUNCTION: SHH360 0x8222fad8
template TArray<TXMLBoneGroup>::~TArray();
// FUNCTION: SHH 0x10fb00f0 ?Clear@?$TArray@UTXMLBoneGroup@@@@QAEXXZ // FUNCTION: SHH360 0x8222fb78
template void TArray<TXMLBoneGroup>::Clear();
// FUNCTION: SHH 0x10fb01a0 ?OnHeapSwitch@?$TArray@UTXMLBoneGroup@@@@UAEXXZ // FUNCTION: SHH360 0x8222fc00
template void TArray<TXMLBoneGroup>::OnHeapSwitch();
// FUNCTION: SHH 0x10fb01e0 ?OnHeapReset@?$TArray@UTXMLBoneGroup@@@@UAEXXZ // FUNCTION: SHH360 0x8222fc20
template void TArray<TXMLBoneGroup>::OnHeapReset();
// FUNCTION: SHH 0x10fb02b0 ?Add@?$TArray@UTXMLBoneGroup@@@@QAEHABUTXMLBoneGroup@@@Z // STUB: SHH360 0x8222fcc8
template int TArray<TXMLBoneGroup>::Add(TXMLBoneGroup const&);
// FUNCTION: SHH 0x10fb0520 ?Contains@?$TArray@UTXMLBoneGroup@@@@QBE_NABUTXMLBoneGroup@@@Z // FUNCTION: SHH360 0x8222fe10
template bool TArray<TXMLBoneGroup>::Contains(TXMLBoneGroup const&)const ;
// FUNCTION: SHH 0x10fb05b0 ??0?$TArray@UTBoneInstance@@@@QAE@XZ // FUNCTION: SHH360 0x8222fe88
template TArray<TBoneInstance>::TArray();
// FUNCTION: SHH 0x10fb0630 ??1?$TArray@UTBoneInstance@@@@UAE@XZ // FUNCTION: SHH360 0x8222fee0
template TArray<TBoneInstance>::~TArray();
// FUNCTION: SHH 0x10fb0730 ?Clear@?$TArray@UTBoneInstance@@@@QAEXXZ // FUNCTION: SHH360 0x8222ff80
template void TArray<TBoneInstance>::Clear();
// FUNCTION: SHH 0x10fb07c0 ?Reset@?$TArray@UTBoneInstance@@@@QAEXXZ // FUNCTION: SHH360 0x82230008
template void TArray<TBoneInstance>::Reset();
// FUNCTION: SHH 0x10fb0880 ?OnHeapSwitch@?$TArray@UTBoneInstance@@@@UAEXXZ // FUNCTION: SHH360 0x82230098
template void TArray<TBoneInstance>::OnHeapSwitch();
// FUNCTION: SHH 0x10fb08c0 ?OnHeapReset@?$TArray@UTBoneInstance@@@@UAEXXZ // FUNCTION: SHH360 0x822300b8
template void TArray<TBoneInstance>::OnHeapReset();
// FUNCTION: SHH 0x10fb0990 ?Add@?$TArray@UTBoneInstance@@@@QAEHABUTBoneInstance@@@Z // FUNCTION: SHH360 0x82230160
template int TArray<TBoneInstance>::Add(TBoneInstance const&);
// FUNCTION: SHH 0x10fb10c0 ??0?$TArray@UTXMLStrRef@@@@QAE@XZ // FUNCTION: SHH360 0x822305d8
template TArray<TXMLStrRef>::TArray();
// FUNCTION: SHH 0x10fb1140 ??1?$TArray@UTXMLStrRef@@@@UAE@XZ // FUNCTION: SHH360 0x82230630
template TArray<TXMLStrRef>::~TArray();
// FUNCTION: SHH 0x10fb1240 ?Clear@?$TArray@UTXMLStrRef@@@@QAEXXZ // FUNCTION: SHH360 0x822306d0
template void TArray<TXMLStrRef>::Clear();
// FUNCTION: SHH 0x10fb12d0 ?OnHeapSwitch@?$TArray@UTXMLStrRef@@@@UAEXXZ // FUNCTION: SHH360 0x82230758
template void TArray<TXMLStrRef>::OnHeapSwitch();
// FUNCTION: SHH 0x10fb1310 ?OnHeapReset@?$TArray@UTXMLStrRef@@@@UAEXXZ // FUNCTION: SHH360 0x82230778
template void TArray<TXMLStrRef>::OnHeapReset();
// FUNCTION: SHH 0x10fb13e0 ??0?$TArray@UTXMLBoneGroupSkeletonData@@@@QAE@XZ // FUNCTION: SHH360 0x82230818
template TArray<TXMLBoneGroupSkeletonData>::TArray();
// FUNCTION: SHH 0x10fb1460 ??1?$TArray@UTXMLBoneGroupSkeletonData@@@@UAE@XZ // FUNCTION: SHH360 0x82230870
template TArray<TXMLBoneGroupSkeletonData>::~TArray();
// FUNCTION: SHH 0x10fb1580 ?Clear@?$TArray@UTXMLBoneGroupSkeletonData@@@@QAEXXZ // FUNCTION: SHH360 0x82230910
template void TArray<TXMLBoneGroupSkeletonData>::Clear();
// FUNCTION: SHH 0x10fb1630 ?OnHeapSwitch@?$TArray@UTXMLBoneGroupSkeletonData@@@@UAEXXZ // FUNCTION: SHH360 0x82230998
template void TArray<TXMLBoneGroupSkeletonData>::OnHeapSwitch();
// FUNCTION: SHH 0x10fb1670 ?OnHeapReset@?$TArray@UTXMLBoneGroupSkeletonData@@@@UAEXXZ // FUNCTION: SHH360 0x822309b8
template void TArray<TXMLBoneGroupSkeletonData>::OnHeapReset();
// FUNCTION: SHH 0x10fb1760 ?Add@?$TArray@UTXMLBoneGroupSkeletonData@@@@QAEHABUTXMLBoneGroupSkeletonData@@@Z // FUNCTION: SHH360 0x82230a60
template int TArray<TXMLBoneGroupSkeletonData>::Add(TXMLBoneGroupSkeletonData const&);
// FUNCTION: SHH 0x10fb1bb0 ??1?$TArray@UTHierarchicalBoneInstance@@@@UAE@XZ // FUNCTION: SHH360 0x82230d30
template TArray<THierarchicalBoneInstance>::~TArray();
// FUNCTION: SHH 0x10fb1cb0 ?OnHeapSwitch@?$TArray@UTHierarchicalBoneInstance@@@@UAEXXZ // FUNCTION: SHH360 0x82230dd0
template void TArray<THierarchicalBoneInstance>::OnHeapSwitch();
// FUNCTION: SHH 0x10fb1cf0 ?OnHeapReset@?$TArray@UTHierarchicalBoneInstance@@@@UAEXXZ // FUNCTION: SHH360 0x82230df0
template void TArray<THierarchicalBoneInstance>::OnHeapReset();
// FUNCTION: SHH 0x10fb1dc0 ?Add@?$TArray@UTHierarchicalBoneInstance@@@@QAEHABUTHierarchicalBoneInstance@@@Z // FUNCTION: SHH360 0x82230e90
template int TArray<THierarchicalBoneInstance>::Add(THierarchicalBoneInstance const&);
// FUNCTION: SHH 0x10fb3110 ?Clear@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QAEXXZ // FUNCTION: SHH360 0x82231748
template void TArray<TSkeletonBoneGroupsDebugInfo>::Clear();
// FUNCTION: SHH 0x10fb31a0 ?Add@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QAEHABUTSkeletonBoneGroupsDebugInfo@@@Z // STUB: SHH360 0x822317e8
template int TArray<TSkeletonBoneGroupsDebugInfo>::Add(TSkeletonBoneGroupsDebugInfo const&);
// FUNCTION: SHH 0x10fb33e0 ??_G?$TArray@UTXMLIDSRef@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82231c38
// FUNCTION: SHH 0x10fb3440 ??_E?$TArray@UTXMLBoneGroup@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82231c90
// FUNCTION: SHH 0x10fb3560 ??_G?$TArray@UTBoneInstance@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82231d38
// FUNCTION: SHH 0x10fb35e0 ??_E?$TArray@UTXMLStrRef@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82231e28
// FUNCTION: SHH 0x10fb3620 ??_E?$TArray@UTXMLBoneGroupSkeletonData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82231e78
// FUNCTION: SHH 0x10fb3660 ??_G?$TArray@UTHierarchicalBoneInstance@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82231ec8
// FUNCTION: SHH 0x10fb36a0 ??0?$TArray@UTBoneDebugInfo@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82232660
template TArray<TBoneDebugInfo>::TArray(TArray<TBoneDebugInfo> const&);
// FUNCTION: SHH 0x10fb3770 ?Expand@?$TArray@UTBoneDebugInfo@@@@AAEXH@Z // STUB: SHH360 0x822326f0
template void TArray<TBoneDebugInfo>::Expand(int);
// FUNCTION: SHH 0x10fb3810 ?MoveToNewBuffer@?$TArray@UTBoneDebugInfo@@@@AAEXXZ // FUNCTION: SHH360 0x82232778
template void TArray<TBoneDebugInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb3890 ??0?$TArray@UTBoneGroupDebugInfo@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82232838
template TArray<TBoneGroupDebugInfo>::TArray(TArray<TBoneGroupDebugInfo> const&);
// FUNCTION: SHH 0x10fb3960 ?Expand@?$TArray@UTBoneGroupDebugInfo@@@@AAEXH@Z // STUB: SHH360 0x822328d0
template void TArray<TBoneGroupDebugInfo>::Expand(int);
// FUNCTION: SHH 0x10fb3a00 ?MoveToNewBuffer@?$TArray@UTBoneGroupDebugInfo@@@@AAEXXZ // FUNCTION: SHH360 0x82232958
template void TArray<TBoneGroupDebugInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb3a80 ?At@?$TArray@UTXMLIDSRef@@@@QBEABUTXMLIDSRef@@H@Z // FUNCTION: SHH360 0x82233080
template TXMLIDSRef const& TArray<TXMLIDSRef>::At(int)const ;
// FUNCTION: SHH 0x10fb3b70 ?Expand@?$TArray@UTXMLIDSRef@@@@AAEXH@Z // FUNCTION: SHH360 0x82233110
template void TArray<TXMLIDSRef>::Expand(int);
// FUNCTION: SHH 0x10fb3c10 ?MoveToNewBuffer@?$TArray@UTXMLIDSRef@@@@AAEXXZ // FUNCTION: SHH360 0x822331b8
template void TArray<TXMLIDSRef>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb3c90 ??$Destroy@PAUTXMLIDSRef@@@opt@@YAXPAUTXMLIDSRef@@0@Z // FUNCTION: SHH360 0x82233258
template void opt::Destroy<TXMLIDSRef*>(TXMLIDSRef*, TXMLIDSRef*);
// FUNCTION: SHH 0x10fb3cf0 ?At@?$TArray@UTXMLBoneGroup@@@@QAEAAUTXMLBoneGroup@@H@Z // FUNCTION: SHH360 0x822332a8
template TXMLBoneGroup& TArray<TXMLBoneGroup>::At(int);
// FUNCTION: SHH 0x10fb3df0 ?At@?$TArray@UTXMLBoneGroup@@@@QBEABUTXMLBoneGroup@@H@Z // FUNCTION: SHH360 0x82233330
template TXMLBoneGroup const& TArray<TXMLBoneGroup>::At(int)const ;
// FUNCTION: SHH 0x10fb3ef0 ?Expand@?$TArray@UTXMLBoneGroup@@@@AAEXH@Z // FUNCTION: SHH360 0x822333b8
template void TArray<TXMLBoneGroup>::Expand(int);
// FUNCTION: SHH 0x10fb3f90 ?MoveToNewBuffer@?$TArray@UTXMLBoneGroup@@@@AAEXXZ // FUNCTION: SHH360 0x82233460
template void TArray<TXMLBoneGroup>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb4010 ??$Destroy@PAUTXMLBoneGroup@@@opt@@YAXPAUTXMLBoneGroup@@0@Z // FUNCTION: SHH360 0x822334f0
template void opt::Destroy<TXMLBoneGroup*>(TXMLBoneGroup*, TXMLBoneGroup*);
// FUNCTION: SHH 0x10fb4090 ?At@?$TArray@UTBoneInstance@@@@QAEAAUTBoneInstance@@H@Z // FUNCTION: SHH360 0x82233540
template TBoneInstance& TArray<TBoneInstance>::At(int);
// FUNCTION: SHH 0x10fb4180 ?At@?$TArray@UTBoneInstance@@@@QBEABUTBoneInstance@@H@Z // FUNCTION: SHH360 0x822335c8
template TBoneInstance const& TArray<TBoneInstance>::At(int)const ;
// FUNCTION: SHH 0x10fb4270 ?Expand@?$TArray@UTBoneInstance@@@@AAEXH@Z // STUB: SHH360 0x82233650
template void TArray<TBoneInstance>::Expand(int);
// FUNCTION: SHH 0x10fb4310 ?MoveToNewBuffer@?$TArray@UTBoneInstance@@@@AAEXXZ // FUNCTION: SHH360 0x822336d8
template void TArray<TBoneInstance>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb4390 ??$Destroy@PAUTBoneInstance@@@opt@@YAXPAUTBoneInstance@@0@Z // FUNCTION: SHH360 0x82233758
template void opt::Destroy<TBoneInstance*>(TBoneInstance*, TBoneInstance*);
// FUNCTION: SHH 0x10fb49b0 ?At@?$TArray@UTXMLStrRef@@@@QAEAAUTXMLStrRef@@H@Z // FUNCTION: SHH360 0x82233bb8
template TXMLStrRef& TArray<TXMLStrRef>::At(int);
// FUNCTION: SHH 0x10fb4aa0 ??$Destroy@PAUTXMLStrRef@@@opt@@YAXPAUTXMLStrRef@@0@Z // FUNCTION: SHH360 0x82233c40
template void opt::Destroy<TXMLStrRef*>(TXMLStrRef*, TXMLStrRef*);
// FUNCTION: SHH 0x10fb4b00 ?At@?$TArray@UTXMLBoneGroupSkeletonData@@@@QAEAAUTXMLBoneGroupSkeletonData@@H@Z // FUNCTION: SHH360 0x82233c90
template TXMLBoneGroupSkeletonData& TArray<TXMLBoneGroupSkeletonData>::At(int);
// FUNCTION: SHH 0x10fb4bf0 ?At@?$TArray@UTXMLBoneGroupSkeletonData@@@@QBEABUTXMLBoneGroupSkeletonData@@H@Z // FUNCTION: SHH360 0x82233d18
template TXMLBoneGroupSkeletonData const& TArray<TXMLBoneGroupSkeletonData>::At(int)const ;
// FUNCTION: SHH 0x10fb4ce0 ?Expand@?$TArray@UTXMLBoneGroupSkeletonData@@@@AAEXH@Z // STUB: SHH360 0x82233da0
template void TArray<TXMLBoneGroupSkeletonData>::Expand(int);
// FUNCTION: SHH 0x10fb4d80 ?MoveToNewBuffer@?$TArray@UTXMLBoneGroupSkeletonData@@@@AAEXXZ // FUNCTION: SHH360 0x82233e28
template void TArray<TXMLBoneGroupSkeletonData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb4e00 ??$XML_ElementList@UTXMLIDSRef@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLIDSRef@@@@H@Z // STUB: SHH360 0x82234020
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLIDSRef>(TXMLPropertyFormatter&, char const*, TArray<TXMLIDSRef>&, int);
// FUNCTION: SHH 0x10fb4f90 ??$XML_ElementList@UTXMLIDSRef@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLIDSRef@@@@H@Z // STUB: SHH360 0x82234180
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLIDSRef>(TXMLPropertyFormatter&, char const*, TArray<TXMLIDSRef>&, int);
// FUNCTION: SHH 0x10fb50b0 ??$XML_ElementList@UTXMLIDSRef@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLIDSRef@@@@H@Z // STUB: SHH360 0x822342b0
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLIDSRef>(TXMLPropertyFormatter&, char const*, TArray<TXMLIDSRef>&, int);
// FUNCTION: SHH 0x10fb5280 ?At@?$TArray@UTHierarchicalBoneInstance@@@@QAEAAUTHierarchicalBoneInstance@@H@Z // FUNCTION: SHH360 0x822345b0
template THierarchicalBoneInstance& TArray<THierarchicalBoneInstance>::At(int);
// FUNCTION: SHH 0x10fb5370 ?Expand@?$TArray@UTHierarchicalBoneInstance@@@@AAEXH@Z // STUB: SHH360 0x82234638
template void TArray<THierarchicalBoneInstance>::Expand(int);
// FUNCTION: SHH 0x10fb5410 ?MoveToNewBuffer@?$TArray@UTHierarchicalBoneInstance@@@@AAEXXZ // FUNCTION: SHH360 0x822346c0
template void TArray<THierarchicalBoneInstance>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb5490 ??$Destroy@PAUTHierarchicalBoneInstance@@@opt@@YAXPAUTHierarchicalBoneInstance@@0@Z // FUNCTION: SHH360 0x82234750
template void opt::Destroy<THierarchicalBoneInstance*>(THierarchicalBoneInstance*, THierarchicalBoneInstance*);
// FUNCTION: SHH 0x10fb5540 ??$XML_ElementList@UTXMLStrRef@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLStrRef@@@@H@Z // STUB: SHH360 0x82234780
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLStrRef>(TXMLPropertyFormatter&, char const*, TArray<TXMLStrRef>&, int);
// FUNCTION: SHH 0x10fb56d0 ??$XML_ElementList@UTXMLStrRef@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLStrRef@@@@H@Z // STUB: SHH360 0x822348e0
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLStrRef>(TXMLPropertyFormatter&, char const*, TArray<TXMLStrRef>&, int);
// FUNCTION: SHH 0x10fb57f0 ??$XML_ElementList@UTXMLStrRef@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLStrRef@@@@H@Z // STUB: SHH360 0x82234a08
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLStrRef>(TXMLPropertyFormatter&, char const*, TArray<TXMLStrRef>&, int);
// FUNCTION: SHH 0x10fb59c0 ??$XML_ElementList@UTXMLBoneGroup@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBoneGroup@@@@H@Z // STUB: SHH360 0x82234ce8
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLBoneGroup>&, int);
// FUNCTION: SHH 0x10fb5b90 ??$XML_ElementList@UTXMLBoneGroup@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBoneGroup@@@@H@Z // STUB: SHH360 0x822350c8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLBoneGroup>&, int);
// FUNCTION: SHH 0x10fb5cf0 ??$XML_ElementList@UTXMLBoneGroup@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBoneGroup@@@@H@Z // STUB: SHH360 0x82235218
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLBoneGroup>&, int);
// FUNCTION: SHH 0x10fb5ec0 ??$XML_ElementList@UTXMLBoneGroup@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBoneGroup@@@@H@Z // FUNCTION: SHH360 0x82235410
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TXMLBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLBoneGroup>&, int);
// FUNCTION: SHH 0x10fb69c0 ?Expand@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@AAEXH@Z // STUB: SHH360 0x82235b30
template void TArray<TSkeletonBoneGroupsDebugInfo>::Expand(int);
// FUNCTION: SHH 0x10fb6a60 ?MoveToNewBuffer@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@AAEXXZ // FUNCTION: SHH360 0x82235bb8
template void TArray<TSkeletonBoneGroupsDebugInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb6b00 ?Add@?$TArray@UTBoneDebugInfo@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82236160
template void TArray<TBoneDebugInfo>::Add(TArray<TBoneDebugInfo> const&);
// FUNCTION: SHH 0x10fb6b90 ?SetAllocLength@?$TArray@UTBoneDebugInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x822361c8
template void TArray<TBoneDebugInfo>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb6d00 ?Allocate@?$TArray@UTBoneDebugInfo@@@@CAPAUTBoneDebugInfo@@H@Z // FUNCTION: SHH360 0x822362c0
template TBoneDebugInfo* TArray<TBoneDebugInfo>::Allocate(int);
// FUNCTION: SHH 0x10fb6e20 ?Add@?$TArray@UTBoneGroupDebugInfo@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82236370
template void TArray<TBoneGroupDebugInfo>::Add(TArray<TBoneGroupDebugInfo> const&);
// FUNCTION: SHH 0x10fb6eb0 ?SetAllocLength@?$TArray@UTBoneGroupDebugInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x822363e0
template void TArray<TBoneGroupDebugInfo>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb7020 ?Allocate@?$TArray@UTBoneGroupDebugInfo@@@@CAPAUTBoneGroupDebugInfo@@H@Z // FUNCTION: SHH360 0x82236500
template TBoneGroupDebugInfo* TArray<TBoneGroupDebugInfo>::Allocate(int);
// FUNCTION: SHH 0x10fb7150 ?SetLength@?$TArray@UTXMLIDSRef@@@@QAEXHABUTXMLIDSRef@@@Z // FUNCTION: SHH360 0x82236980
template void TArray<TXMLIDSRef>::SetLength(int, TXMLIDSRef const&);
// FUNCTION: SHH 0x10fb7290 ?SetAllocLength@?$TArray@UTXMLIDSRef@@@@QAEXH@Z // FUNCTION: SHH360 0x82236ab0
template void TArray<TXMLIDSRef>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb7400 ?Allocate@?$TArray@UTXMLIDSRef@@@@CAPAUTXMLIDSRef@@H@Z // FUNCTION: SHH360 0x82236bd0
template TXMLIDSRef* TArray<TXMLIDSRef>::Allocate(int);
// FUNCTION: SHH 0x10fb7510 ??4?$TArray@UTXMLBoneGroup@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLBoneGroup>& TArray<TXMLBoneGroup>::operator=(TArray<TXMLBoneGroup> const&);
// FUNCTION: SHH 0x10fb7620 ?SetLength@?$TArray@UTXMLBoneGroup@@@@QAEXHABUTXMLBoneGroup@@@Z // FUNCTION: SHH360 0x82236c80
template void TArray<TXMLBoneGroup>::SetLength(int, TXMLBoneGroup const&);
// FUNCTION: SHH 0x10fb7770 ?SetAllocLength@?$TArray@UTXMLBoneGroup@@@@QAEXH@Z // FUNCTION: SHH360 0x82236d80
template void TArray<TXMLBoneGroup>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb7930 ?Allocate@?$TArray@UTXMLBoneGroup@@@@CAPAUTXMLBoneGroup@@H@Z // FUNCTION: SHH360 0x82236e98
template TXMLBoneGroup* TArray<TXMLBoneGroup>::Allocate(int);
// FUNCTION: SHH 0x10fb7a50 ?SetAllocLength@?$TArray@UTBoneInstance@@@@QAEXH@Z // FUNCTION: SHH360 0x822371d0
template void TArray<TBoneInstance>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb7bc0 ?Allocate@?$TArray@UTBoneInstance@@@@CAPAUTBoneInstance@@H@Z // FUNCTION: SHH360 0x822372d0
template TBoneInstance* TArray<TBoneInstance>::Allocate(int);
// FUNCTION: SHH 0x10fb7d20 ??4?$TArray@UTXMLStrRef@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLStrRef>& TArray<TXMLStrRef>::operator=(TArray<TXMLStrRef> const&);
// FUNCTION: SHH 0x10fb7e00 ?SetLength@?$TArray@UTXMLStrRef@@@@QAEXHABUTXMLStrRef@@@Z // FUNCTION: SHH360 0x82237410
template void TArray<TXMLStrRef>::SetLength(int, TXMLStrRef const&);
// FUNCTION: SHH 0x10fb7f50 ?SetAllocLength@?$TArray@UTXMLBoneGroupSkeletonData@@@@QAEXH@Z // FUNCTION: SHH360 0x82237570
template void TArray<TXMLBoneGroupSkeletonData>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb8100 ?Allocate@?$TArray@UTXMLBoneGroupSkeletonData@@@@CAPAUTXMLBoneGroupSkeletonData@@H@Z // FUNCTION: SHH360 0x82237688
template TXMLBoneGroupSkeletonData* TArray<TXMLBoneGroupSkeletonData>::Allocate(int);
// FUNCTION: SHH 0x10fb8210 ?SetAllocLength@?$TArray@UTHierarchicalBoneInstance@@@@QAEXH@Z // FUNCTION: SHH360 0x822379a0
template void TArray<THierarchicalBoneInstance>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb8380 ?Allocate@?$TArray@UTHierarchicalBoneInstance@@@@CAPAUTHierarchicalBoneInstance@@H@Z // FUNCTION: SHH360 0x82237ab8
template THierarchicalBoneInstance* TArray<THierarchicalBoneInstance>::Allocate(int);
// FUNCTION: SHH 0x10fb8910 ?SetAllocLength@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x82237f80
template void TArray<TSkeletonBoneGroupsDebugInfo>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb8a80 ?Allocate@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@CAPAUTSkeletonBoneGroupsDebugInfo@@H@Z // FUNCTION: SHH360 0x822380a0
template TSkeletonBoneGroupsDebugInfo* TArray<TSkeletonBoneGroupsDebugInfo>::Allocate(int);
// FUNCTION: SHH 0x10fb8c50 ?Erase@?$TArray@UTBoneDebugInfo@@@@QAEXPAUTBoneDebugInfo@@0@Z // STUB: SHH360 0x82238698
template void TArray<TBoneDebugInfo>::Erase(TBoneDebugInfo*, TBoneDebugInfo*);
// FUNCTION: SHH 0x10fb8d40 ??$Add@PBUTBoneDebugInfo@@@?$TArray@UTBoneDebugInfo@@@@QAEXPBUTBoneDebugInfo@@0@Z // FUNCTION: SHH360 0x82238770
template void TArray<TBoneDebugInfo>::Add<TBoneDebugInfo const*>(TBoneDebugInfo const*, TBoneDebugInfo const*);
// FUNCTION: SHH 0x10fb8d80 ?Erase@?$TArray@UTBoneGroupDebugInfo@@@@QAEXPAUTBoneGroupDebugInfo@@0@Z // FUNCTION: SHH360 0x82238878
template void TArray<TBoneGroupDebugInfo>::Erase(TBoneGroupDebugInfo*, TBoneGroupDebugInfo*);
// FUNCTION: SHH 0x10fb8e80 ??$Add@PBUTBoneGroupDebugInfo@@@?$TArray@UTBoneGroupDebugInfo@@@@QAEXPBUTBoneGroupDebugInfo@@0@Z // FUNCTION: SHH360 0x82238968
template void TArray<TBoneGroupDebugInfo>::Add<TBoneGroupDebugInfo const*>(TBoneGroupDebugInfo const*, TBoneGroupDebugInfo const*);
// FUNCTION: SHH 0x10fb8ec0 ?At@?$TArray@UTXMLIDSRef@@@@QAEAAUTXMLIDSRef@@H@Z // FUNCTION: SHH360 0x82238ba8
template TXMLIDSRef& TArray<TXMLIDSRef>::At(int);
// FUNCTION: SHH 0x10fb8fb0 ?Erase@?$TArray@UTXMLIDSRef@@@@QAEXPAUTXMLIDSRef@@0@Z // STUB: SHH360 0x82238c38
template void TArray<TXMLIDSRef>::Erase(TXMLIDSRef*, TXMLIDSRef*);
// FUNCTION: SHH 0x10fb90a0 ?Reset@?$TArray@UTXMLBoneGroup@@@@QAEXXZ
template void TArray<TXMLBoneGroup>::Reset();
// FUNCTION: SHH 0x10fb9160 ?Add@?$TArray@UTXMLBoneGroup@@@@QAEXABU1@@Z
template void TArray<TXMLBoneGroup>::Add(TArray<TXMLBoneGroup> const&);
// FUNCTION: SHH 0x10fb9200 ?Erase@?$TArray@UTXMLBoneGroup@@@@QAEXPAUTXMLBoneGroup@@0@Z // FUNCTION: SHH360 0x82238dc0
template void TArray<TXMLBoneGroup>::Erase(TXMLBoneGroup*, TXMLBoneGroup*);
// FUNCTION: SHH 0x10fb9300 ?Erase@?$TArray@UTBoneInstance@@@@QAEXPAUTBoneInstance@@0@Z // STUB: SHH360 0x82238f10
template void TArray<TBoneInstance>::Erase(TBoneInstance*, TBoneInstance*);
// FUNCTION: SHH 0x10fb93f0 ?Reset@?$TArray@UTXMLStrRef@@@@QAEXXZ
template void TArray<TXMLStrRef>::Reset();
// FUNCTION: SHH 0x10fb94b0 ?Add@?$TArray@UTXMLStrRef@@@@QAEXABU1@@Z
template void TArray<TXMLStrRef>::Add(TArray<TXMLStrRef> const&);
// FUNCTION: SHH 0x10fb9540 ?Add@?$TArray@UTXMLStrRef@@@@QAEHABUTXMLStrRef@@@Z // STUB: SHH360 0x822390b8
template int TArray<TXMLStrRef>::Add(TXMLStrRef const&);
// FUNCTION: SHH 0x10fb9700 ?Erase@?$TArray@UTXMLStrRef@@@@QAEXPAUTXMLStrRef@@0@Z // STUB: SHH360 0x822391f0
template void TArray<TXMLStrRef>::Erase(TXMLStrRef*, TXMLStrRef*);
// FUNCTION: SHH 0x10fb97e0 ?SetAllocLength@?$TArray@UTXMLStrRef@@@@QAEXH@Z // FUNCTION: SHH360 0x822392c0
template void TArray<TXMLStrRef>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb9950 ?Expand@?$TArray@UTXMLStrRef@@@@AAEXH@Z // FUNCTION: SHH360 0x822393b8
template void TArray<TXMLStrRef>::Expand(int);
// FUNCTION: SHH 0x10fb99f0 ?Erase@?$TArray@UTXMLBoneGroupSkeletonData@@@@QAEXPAUTXMLBoneGroupSkeletonData@@0@Z // FUNCTION: SHH360 0x82239460
template void TArray<TXMLBoneGroupSkeletonData>::Erase(TXMLBoneGroupSkeletonData*, TXMLBoneGroupSkeletonData*);
// FUNCTION: SHH 0x10fb9be0 ?Erase@?$TArray@UTHierarchicalBoneInstance@@@@QAEXPAUTHierarchicalBoneInstance@@0@Z // FUNCTION: SHH360 0x822395b0
template void TArray<THierarchicalBoneInstance>::Erase(THierarchicalBoneInstance*, THierarchicalBoneInstance*);
// FUNCTION: SHH 0x10fb9ed0 ?Erase@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QAEXPAUTSkeletonBoneGroupsDebugInfo@@0@Z // FUNCTION: SHH360 0x82239860
template void TArray<TSkeletonBoneGroupsDebugInfo>::Erase(TSkeletonBoneGroupsDebugInfo*, TSkeletonBoneGroupsDebugInfo*);
// FUNCTION: SHH 0x10fb9fd0 ??4?$TArray@UTBoneDebugInfo@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82239bd8
template TArray<TBoneDebugInfo>& TArray<TBoneDebugInfo>::operator=(TArray<TBoneDebugInfo> const&);
// FUNCTION: SHH 0x10fba190 ??4?$TArray@UTBoneGroupDebugInfo@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82239d20
template TArray<TBoneGroupDebugInfo>& TArray<TBoneGroupDebugInfo>::operator=(TArray<TBoneGroupDebugInfo> const&);
// FUNCTION: SHH 0x10fba440 ??$Add@PBUTXMLBoneGroup@@@?$TArray@UTXMLBoneGroup@@@@QAEXPBUTXMLBoneGroup@@0@Z
template void TArray<TXMLBoneGroup>::Add<TXMLBoneGroup const*>(TXMLBoneGroup const*, TXMLBoneGroup const*);
// FUNCTION: SHH 0x10fba620 ?Allocate@?$TArray@UTXMLStrRef@@@@CAPAUTXMLStrRef@@H@Z // FUNCTION: SHH360 0x8223a428
template TXMLStrRef* TArray<TXMLStrRef>::Allocate(int);
// FUNCTION: SHH 0x10fba670 ?MoveToNewBuffer@?$TArray@UTXMLStrRef@@@@AAEXXZ // FUNCTION: SHH360 0x8223a450
template void TArray<TXMLStrRef>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fba6f0 ??$Add@PBUTXMLStrRef@@@?$TArray@UTXMLStrRef@@@@QAEXPBUTXMLStrRef@@0@Z
template void TArray<TXMLStrRef>::Add<TXMLStrRef const*>(TXMLStrRef const*, TXMLStrRef const*);
// FUNCTION: SHH 0x10fbad30 ?Reset@?$TArray@UTBoneDebugInfo@@@@QAEXXZ // FUNCTION: SHH360 0x8223aca0
template void TArray<TBoneDebugInfo>::Reset();
// FUNCTION: SHH 0x10fbadf0 ?Reset@?$TArray@UTBoneGroupDebugInfo@@@@QAEXXZ // FUNCTION: SHH360 0x8223ad30
template void TArray<TBoneGroupDebugInfo>::Reset();

// FUNCTION: SHH 0x10faeb30 ??1TBoneInstance@@QAE@XZ // FUNCTION: SHH360 0x82222fb0
// FUNCTION: SHH 0x10faf090 ??1THierarchicalBoneInstance@@QAE@XZ // FUNCTION: SHH360 0x822279c0
// FUNCTION: SHH 0x10faf360 ??1TXMLBoneGroupSkeletonData@@QAE@XZ // FUNCTION: SHH360 0x8222a7c0
// FUNCTION: SHH 0x10faf440 ??_GTBoneGroupManager@@MAEPAXI@Z // FUNCTION: SHH360 0x8222adf0
// FUNCTION: SHH 0x10faf480 ??1TBoneGroupDebugInfo@@QAE@XZ // FUNCTION: SHH360 0x8222c3d8
// FUNCTION: SHH 0x10faf4e0 ??1TBoneDebugInfo@@QAE@XZ // FUNCTION: SHH360 0x8222c440
// FUNCTION: SHH 0x10faf500 ??1TSkeletonBoneGroupsDebugInfo@@QAE@XZ // FUNCTION: SHH360 0x8222c4b8
// FUNCTION: SHH 0x10fb19b0 ??$XML_ElementList@UTXMLIDSRef@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLIDSRef@@@@H@Z // STUB: SHH360 0x82230c28
// FUNCTION: SHH 0x10fb2000 ??$XML_ElementList@UTXMLStrRef@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLStrRef@@@@H@Z // STUB: SHH360 0x82230f68
// FUNCTION: SHH 0x10fb21e0 ??$XML_ElementList@UTXMLBoneGroup@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLBoneGroup@@@@H@Z // STUB: SHH360 0x82231020
// FUNCTION: SHH 0x10fb3420 ??1TXMLIDSRef@@QAE@XZ // FUNCTION: SHH360 0x82231c88
// FUNCTION: SHH 0x10fb3480 ??1TXMLBoneGroup@@QAE@XZ // FUNCTION: SHH360 0x82231ce0
// FUNCTION: SHH 0x10fb6ae0 ??1TXMLStrRef@@QAE@XZ // FUNCTION: SHH360 0x82235c88
// FUNCTION: SHH 0x10fb6d50 ??$UninitializedCopy@PAUTBoneDebugInfo@@PAU1@@opt@@YAXPAUTBoneDebugInfo@@00@Z // FUNCTION: SHH360 0x822362e8
// FUNCTION: SHH 0x10fb7070 ??$UninitializedCopy@PAUTBoneGroupDebugInfo@@PAU1@@opt@@YAXPAUTBoneGroupDebugInfo@@00@Z // FUNCTION: SHH360 0x82236530
// FUNCTION: SHH 0x10fb7450 ??$UninitializedCopy@PAUTXMLIDSRef@@PAU1@@opt@@YAXPAUTXMLIDSRef@@00@Z // FUNCTION: SHH360 0x82236c00
// FUNCTION: SHH 0x10fb7980 ??$UninitializedCopy@PAUTXMLBoneGroup@@PAU1@@opt@@YAXPAUTXMLBoneGroup@@00@Z // FUNCTION: SHH360 0x82236ec0
// FUNCTION: SHH 0x10fb7c10 ??$UninitializedCopy@PAUTBoneInstance@@PAU1@@opt@@YAXPAUTBoneInstance@@00@Z // FUNCTION: SHH360 0x822372f8
// FUNCTION: SHH 0x10fb8150 ??$UninitializedCopy@PAUTXMLBoneGroupSkeletonData@@PAU1@@opt@@YAXPAUTXMLBoneGroupSkeletonData@@00@Z // FUNCTION: SHH360 0x822376b0
// FUNCTION: SHH 0x10fb83d0 ??$UninitializedCopy@PAUTHierarchicalBoneInstance@@PAU1@@opt@@YAXPAUTHierarchicalBoneInstance@@00@Z // FUNCTION: SHH360 0x82237ae0
// FUNCTION: SHH 0x10fb8ad0 ??$UninitializedCopy@PAUTSkeletonBoneGroupsDebugInfo@@PAU1@@opt@@YAXPAUTSkeletonBoneGroupsDebugInfo@@00@Z // FUNCTION: SHH360 0x822380d0
// FUNCTION: SHH 0x10fb8bb0 ??_GTXMLBoneGroupSkeletonData@@QAEPAXI@Z // STUB: SHH360 0x82238408
// FUNCTION: SHH 0x10fb9b10 ??$Move@PAUTXMLBoneGroupSkeletonData@@PAU1@@opt@@YAXPAUTXMLBoneGroupSkeletonData@@00@Z // FUNCTION: SHH360 0x82239530
// FUNCTION: SHH 0x10fba0b0 ??$MoveOpt@PAUTBoneDebugInfo@@PAU1@@detail@opt@@YAXPAUTBoneDebugInfo@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82239c68
// FUNCTION: SHH 0x10fba270 ??$MoveOpt@PAUTBoneGroupDebugInfo@@PAU1@@detail@opt@@YAXPAUTBoneGroupDebugInfo@@00U?$IsPODTag@$0A@@01@@Z // STUB: SHH360 0x82239dc0
// FUNCTION: SHH 0x10fba380 ??$MoveOpt@PAUTXMLIDSRef@@PAU1@@detail@opt@@YAXPAUTXMLIDSRef@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82239fe0
// FUNCTION: SHH 0x10fba480 ??$MoveOpt@PAUTXMLBoneGroup@@PAU1@@detail@opt@@YAXPAUTXMLBoneGroup@@00U?$IsPODTag@$0A@@01@@Z // STUB: SHH360 0x8223a098
// FUNCTION: SHH 0x10fba560 ??$MoveOpt@PAUTBoneInstance@@PAU1@@detail@opt@@YAXPAUTBoneInstance@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8223a388
// FUNCTION: SHH 0x10fba730 ??$UninitializedCopy@PAUTXMLStrRef@@PAU1@@opt@@YAXPAUTXMLStrRef@@00@Z // FUNCTION: SHH360 0x8223a4e0
// FUNCTION: SHH 0x10fba7f0 ??$MoveOpt@PAUTHierarchicalBoneInstance@@PAU1@@detail@opt@@YAXPAUTHierarchicalBoneInstance@@00U?$IsPODTag@$0A@@01@@Z // STUB: SHH360 0x8223a6a8
// FUNCTION: SHH 0x10fbac20 ??$MoveOpt@PAUTSkeletonBoneGroupsDebugInfo@@PAU1@@detail@opt@@YAXPAUTSkeletonBoneGroupsDebugInfo@@00U?$IsPODTag@$0A@@01@@Z // STUB: SHH360 0x8223aac8
// FUNCTION: SHH 0x10fbaeb0 ??$MoveOpt@PAUTXMLStrRef@@PAU1@@detail@opt@@YAXPAUTXMLStrRef@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8223ae20
// FUNCTION: SHH 0x10faeb80 ??_GTBoneGroupInstance@@UAEPAXI@Z // FUNCTION: SHH360 0x822237e8
// FUNCTION: SHH 0x10fba8e0 ??$Serialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTArchive@@@Z // STUB: SHH360 0x8223a828
template void TXMLPropertyTextStreamWriter::Serialize<TBoneGroupManager::TBoneGroupXmlList>(TXMLPropertyFormatter&, const char*, TBoneGroupManager::TBoneGroupXmlList&, TArchive&);
// FUNCTION: SHH 0x10fb5f50 ??$Res_DeserializeBinary@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x822354f8
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TBoneGroupManager::TBoneGroupXmlList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10fb6490 ??$Res_DeserializeText@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82235760
template void* TXMLDataLoader::Res_DeserializeText<TBoneGroupManager::TBoneGroupXmlList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10fb8490 ??$XML_DeserializeBinary@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTArchive@@@Z // STUB: SHH360 0x82237c20
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TBoneGroupManager::TBoneGroupXmlList>(TBoneGroupManager::TBoneGroupXmlList&, TArchive&);
// FUNCTION: SHH 0x10fb86e0 ??$XML_DeserializeText@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // STUB: SHH360 0x82237dd0
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TBoneGroupManager::TBoneGroupXmlList>(char const*, TBoneGroupManager::TBoneGroupXmlList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10fb8810 ??$XML_SerializeBinary@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82237ea0
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TBoneGroupManager::TBoneGroupXmlList>(TBoneGroupManager::TBoneGroupXmlList&, TArchive&);
// FUNCTION: SHH 0x10fb9cd0 ??$Serialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTArchive@@@Z // STUB: SHH360 0x82239700
template void TXMLPropertyFormatter::Serialize<TBoneGroupManager::TBoneGroupXmlList>(char const*, TBoneGroupManager::TBoneGroupXmlList&, TArchive&);
// FUNCTION: SHH 0x10fb9de0 ??$XML_DeserializeText@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x822397a0
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TBoneGroupManager::TBoneGroupXmlList>(char const*, TBoneGroupManager::TBoneGroupXmlList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10fbaa40 ??$Deserialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTBoneGroupXmlList@TBoneGroupManager@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x8223a998
template void TXMLPropertyFormatter::Deserialize<TBoneGroupManager::TBoneGroupXmlList>(char const*, TBoneGroupManager::TBoneGroupXmlList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10fb2350 ??$XML_Deserialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLDataLoader@@SA_NPBDAAUTBoneGroupXmlList@TBoneGroupManager@@ABUTFileName@@_N@Z // STUB: SHH360 0x822310d8
template bool TXMLDataLoader::XML_Deserialize<TBoneGroupManager::TBoneGroupXmlList>(const char*, TBoneGroupManager::TBoneGroupXmlList&, const TFileName&, bool);
// FUNCTION: SHH 0x10fb60f0 ??$XML_DeserializeDelegate@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLDataLoader@@SA_NPBDAAUTBoneGroupXmlList@TBoneGroupManager@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // STUB: SHH360 0x822355f8
template bool TXMLDataLoader::XML_DeserializeDelegate<TBoneGroupManager::TBoneGroupXmlList>(const char*, TBoneGroupManager::TBoneGroupXmlList&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x10fb6650 ??$XML_SerializeBinaryOnlyIfNeeded@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLDataLoader@@SAXAAUTBoneGroupXmlList@TBoneGroupManager@@ABUTFileName@@I@Z // STUB: SHH360 0x82235880
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TBoneGroupManager::TBoneGroupXmlList>(TBoneGroupManager::TBoneGroupXmlList&, const TFileName&, unsigned int);

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x82220000 ??2@YAPAXIPAX@Z
// FUNCTION: SHH360 0x82220020 ??_U@YAPAXI@Z
// FUNCTION: SHH360 0x82220038 ??3@YAXPAX@Z
// FUNCTION: SHH360 0x82220040 ??_V@YAXPAX@Z
// FUNCTION: SHH360 0x82220048 ??DTString@@QBAPBDXZ
// FUNCTION: SHH360 0x82220160 ?SetManagedFlags@TStdContainerManaged@@UAAXG@Z
// FUNCTION: SHH360 0x822201b0 ?OnHeapResetComplete@TStdContainerManaged@@MAAXXZ
// FUNCTION: SHH360 0x822201b8 ??0TArrayManaged@@QAA@XZ
// FUNCTION: SHH360 0x82220208 ??1TArrayManaged@@UAA@XZ
// FUNCTION: SHH360 0x82220218 ??_GTArrayManaged@@UAAPAXI@Z
// FUNCTION: SHH360 0x822202c0 ??9@YA_NABUTIDString@@0@Z
// FUNCTION: SHH360 0x82220378 ??0TXMLPropNodeLink@@QAA@ABUTString@@@Z
// FUNCTION: SHH360 0x822203f0 ?GetName@TXMLPropNodeLink@@QBAABUTString@@XZ
// FUNCTION: SHH360 0x822203f8 ?GetSibling@TXMLPropNodeLink@@QBAPBU1@XZ
// FUNCTION: SHH360 0x82220400 ?GetChild@TXMLPropNodeLink@@QBAPBU1@XZ
// FUNCTION: SHH360 0x82220408 ??_GTXMLPropNodeLink@@UAAPAXI@Z
// FUNCTION: SHH360 0x82220458 ?AddChild@TXMLPropNodeLink@@QAAXPAU1@@Z
// FUNCTION: SHH360 0x822204a8 ??0TXMLPropDataLink@@QAA@ABUTString@@@Z
// FUNCTION: SHH360 0x822204d8 ?GetValue@TXMLPropDataLink@@QAAAAUTString@@XZ
// FUNCTION: SHH360 0x822204e0 ??1TXMLPropDataLink@@QAA@XZ
// FUNCTION: SHH360 0x822204e8 ??0TXMLPropAttrLink@@QAA@ABUTString@@0@Z
// FUNCTION: SHH360 0x822206a0 ?GetCurrentNode@TXMLPropertyTextStream@@IAAPAUTXMLPropNodeLink@@XZ
// FUNCTION: SHH360 0x822206f0 ?GetCurrentNode@TXMLPropertyTextStream@@IBAPBUTXMLPropNodeLink@@XZ
// FUNCTION: SHH360 0x82220740 ??0TXMLPropertyBinaryStream@@QAA@PAUTArchive@@@Z
// FUNCTION: SHH360 0x82220748 ??0TXMLPropertyBinaryStreamReader@@QAA@PAUTArchive@@@Z
// FUNCTION: SHH360 0x82220750 ??0TXMLPropertyBinaryStreamWriter@@QAA@PAUTArchive@@@Z
// FUNCTION: SHH360 0x82220758 ??0TXMLPropertyFormatter@@QAA@_N@Z
// FUNCTION: SHH360 0x82220778 ??0TXMLPropertyFormatter@@QAA@AAUTArchive@@@Z
// FUNCTION: SHH360 0x822207f0 ?XML_SerializationDelegate@@YAXAAUTString@@ABU1@@Z
// FUNCTION: SHH360 0x822207f8 ?XML_SerializationDelegate@@YAXAAUTString@@ABUTIDString@@@Z
// FUNCTION: SHH360 0x82220840 ?XML_DeserializationDelegate@@YAXAAUTString@@ABU1@@Z
// FUNCTION: SHH360 0x82220848 ?XML_DeserializationDelegate@@YAXAAUTIDString@@ABUTString@@@Z
// FUNCTION: SHH360 0x82220890 ?GetResource@TResourceManager@@QAAPAUTResource_Base@@ABUTFileName@@I@Z
// FUNCTION: SHH360 0x82220948 ??0TCBoneAnimTarget@@QAA@XZ
// FUNCTION: SHH360 0x82220990 ??0TCBoneAnimTarget@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82220a60 ??4TCBoneAnimTarget@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82220b38 ??1TCBoneAnimTarget@@QAA@XZ
// FUNCTION: SHH360 0x82220b80 ?GetNumBones@THavokSkeletonData@HavokAnimationAPI@@QBAHXZ
// FUNCTION: SHH360 0x82220b88 ?GetModelName@THavokSkeletonData@HavokAnimationAPI@@QBAABUTString@@XZ
// FUNCTION: SHH360 0x82220b90 ?GetBoneName@THavokSkeletonData@HavokAnimationAPI@@QBAPBDH@Z
// FUNCTION: SHH360 0x82220c00 ?GetBoneParentIndex@THavokSkeletonData@HavokAnimationAPI@@QBAHH@Z
// FUNCTION: SHH360 0x82220c80 ??0TXMLTextReaderParams@@QAA@XZ
// FUNCTION: SHH360 0x82220ce0 ??_GTXMLTextReaderParams@@UAAPAXI@Z
// FUNCTION: SHH360 0x82220d30 ??1TXMLTextReaderParams@@UAA@XZ
// FUNCTION: SHH360 0x82220d38 ??8TXMLBoneGroup@@QBA_NABU0@@Z
// FUNCTION: SHH360 0x82220d70 ??9TXMLBoneGroup@@QBA_NABU0@@Z
// FUNCTION: SHH360 0x82220da8 ?GetName@TXMLBoneGroup@@QBAABUTIDString@@XZ
// FUNCTION: SHH360 0x82220e78 ?GetFileNames@TXMLBoneGroupSkeletonData@@QBAABU?$TArray@UTString@@@@XZ
// FUNCTION: SHH360 0x82220e80 ?GetName@TXMLBoneGroupSkeletonData@@QBAABUTIDString@@XZ
// FUNCTION: SHH360 0x82220e88 ?GetName@TXMLIDSRef@@QBAABUTIDString@@XZ
// FUNCTION: SHH360 0x82220e90 ??4TXMLIDSRef@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82220ec0 ?GetName@TXMLStrRef@@QBAABUTString@@XZ
// FUNCTION: SHH360 0x82220ec8 ??4TXMLStrRef@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82220ef8 ??4TBoneInstance@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82220f40 ??8TBoneInstance@@QBA_NABU0@@Z
// FUNCTION: SHH360 0x82220fa0 ??9TBoneInstance@@QBA_NABU0@@Z
// FUNCTION: SHH360 0x82221190 ?GetBoneGroupSkeletonDataHandle@TBoneGroupInstance@@QBA?BHXZ
// FUNCTION: SHH360 0x82221568 ?GetBoneGroupSkeletonDataHandle@TBoneGroupManager@@QBA?BHABUTString@@@Z
// FUNCTION: SHH360 0x82223c28 ??_GTCBoneAnimTarget@@QAAPAXI@Z
// FUNCTION: SHH360 0x8222c368 ??0TBoneGroupDebugInfo@@QAA@XZ
// FUNCTION: SHH360 0x8222c410 ??0TBoneDebugInfo@@QAA@XZ
// FUNCTION: SHH360 0x8222c448 ??0TSkeletonBoneGroupsDebugInfo@@QAA@XZ
// FUNCTION: SHH360 0x8222e190 ?AddUnique@?$TArray@H@@QAAHABH@Z
// FUNCTION: SHH360 0x8222e1e8 ?AddUnique@?$TArray@UTXMLBoneGroup@@@@QAAHABUTXMLBoneGroup@@@Z
// FUNCTION: SHH360 0x8222e240 ??0?$TArray@PAUTXMLPropAttrLink@@@@QAA@XZ
// FUNCTION: SHH360 0x8222e298 ??1?$TArray@PAUTXMLPropAttrLink@@@@UAA@XZ
// FUNCTION: SHH360 0x8222e310 ?OnHeapSwitch@?$TArray@PAUTXMLPropAttrLink@@@@UAAXXZ
// FUNCTION: SHH360 0x8222e330 ?OnHeapReset@?$TArray@PAUTXMLPropAttrLink@@@@UAAXXZ
// FUNCTION: SHH360 0x8222e4d0 ??$XML_Attr@UTIDString@@@TXMLPropertyFormatter@@QAA_NPBDAAUTIDString@@@Z
// FUNCTION: SHH360 0x8222e5b0 ??0?$TArray@UTString@@@@QAA@XZ
// FUNCTION: SHH360 0x8222e608 ??1?$TArray@UTString@@@@UAA@XZ
// FUNCTION: SHH360 0x8222e6a8 ?Clear@?$TArray@UTString@@@@QAAXXZ
// FUNCTION: SHH360 0x8222e730 ?OnHeapSwitch@?$TArray@UTString@@@@UAAXXZ
// FUNCTION: SHH360 0x8222e750 ?OnHeapReset@?$TArray@UTString@@@@UAAXXZ
// FUNCTION: SHH360 0x8222e7e8 ??A?$TArray@UTString@@@@QAAAAUTString@@H@Z
// FUNCTION: SHH360 0x8222e7f0 ??A?$TArray@UTString@@@@QBAABUTString@@H@Z
// FUNCTION: SHH360 0x8222e918 ?Remove@?$TArray@UTString@@@@QAA_NH@Z
// FUNCTION: SHH360 0x8222e9c8 ?Push@?$TArray@UTString@@@@QAAXABUTString@@@Z
// FUNCTION: SHH360 0x8222ea28 ??1?$TArray@UTBoneDebugInfo@@@@UAA@XZ
// FUNCTION: SHH360 0x8222eac8 ?OnHeapSwitch@?$TArray@UTBoneDebugInfo@@@@UAAXXZ
// FUNCTION: SHH360 0x8222eae8 ?OnHeapReset@?$TArray@UTBoneDebugInfo@@@@UAAXXZ
// FUNCTION: SHH360 0x8222ecb8 ??1?$TArray@UTBoneGroupDebugInfo@@@@UAA@XZ
// FUNCTION: SHH360 0x8222ed60 ?OnHeapSwitch@?$TArray@UTBoneGroupDebugInfo@@@@UAAXXZ
// FUNCTION: SHH360 0x8222ed80 ?OnHeapReset@?$TArray@UTBoneGroupDebugInfo@@@@UAAXXZ
// FUNCTION: SHH360 0x8222ef38 ??0?$TArray@H@@QAA@XZ
// FUNCTION: SHH360 0x8222ef90 ??1?$TArray@H@@UAA@XZ
// FUNCTION: SHH360 0x8222f008 ?Clear@?$TArray@H@@QAAXXZ
// FUNCTION: SHH360 0x8222f050 ?OnHeapSwitch@?$TArray@H@@UAAXXZ
// FUNCTION: SHH360 0x8222f070 ?OnHeapReset@?$TArray@H@@UAAXXZ
// FUNCTION: SHH360 0x8222f0d8 ?Length@?$TArray@H@@QBAHXZ
// FUNCTION: SHH360 0x8222f0e0 ??A?$TArray@H@@QAAAAHH@Z
// FUNCTION: SHH360 0x8222f1f8 ?Contains@?$TArray@H@@QBA_NABH@Z
// FUNCTION: SHH360 0x8222f240 ?Pop@?$TArray@H@@QAAHXZ
// FUNCTION: SHH360 0x8222f288 ??0?$TArray@UTIDString@@@@QAA@XZ
// FUNCTION: SHH360 0x8222f2e0 ??1?$TArray@UTIDString@@@@UAA@XZ
// FUNCTION: SHH360 0x8222f388 ?Clear@?$TArray@UTIDString@@@@QAAXXZ
// FUNCTION: SHH360 0x8222f418 ?Reset@?$TArray@UTIDString@@@@QAAXXZ
// FUNCTION: SHH360 0x8222f4b0 ?OnHeapSwitch@?$TArray@UTIDString@@@@UAAXXZ
// FUNCTION: SHH360 0x8222f4d0 ?OnHeapReset@?$TArray@UTIDString@@@@UAAXXZ
// FUNCTION: SHH360 0x8222f568 ?Length@?$TArray@UTIDString@@@@QBAHXZ
// FUNCTION: SHH360 0x8222f570 ?Shrink@?$TArray@UTIDString@@@@QAAXXZ
// FUNCTION: SHH360 0x8222f578 ??A?$TArray@UTIDString@@@@QBAABUTIDString@@H@Z
// FUNCTION: SHH360 0x8222f928 ?Length@?$TArray@UTXMLIDSRef@@@@QBAHXZ
// FUNCTION: SHH360 0x8222f930 ??A?$TArray@UTXMLIDSRef@@@@QBAABUTXMLIDSRef@@H@Z
// FUNCTION: SHH360 0x8222fcb0 ?Length@?$TArray@UTXMLBoneGroup@@@@QBAHXZ
// FUNCTION: SHH360 0x8222fcb8 ??A?$TArray@UTXMLBoneGroup@@@@QAAAAUTXMLBoneGroup@@H@Z
// FUNCTION: SHH360 0x8222fcc0 ??A?$TArray@UTXMLBoneGroup@@@@QBAABUTXMLBoneGroup@@H@Z
// FUNCTION: SHH360 0x82230148 ?Length@?$TArray@UTBoneInstance@@@@QBAHXZ
// FUNCTION: SHH360 0x82230150 ??A?$TArray@UTBoneInstance@@@@QAAAAUTBoneInstance@@H@Z
// FUNCTION: SHH360 0x82230158 ??A?$TArray@UTBoneInstance@@@@QBAABUTBoneInstance@@H@Z
// FUNCTION: SHH360 0x82230478 ?Length@?$TArray@PAUTBoneGroupInstance@@@@QBAHXZ
// FUNCTION: SHH360 0x82230480 ?Shrink@?$TArray@PAUTBoneGroupInstance@@@@QAAXXZ
// FUNCTION: SHH360 0x82230488 ??A?$TArray@PAUTBoneGroupInstance@@@@QAAAAPAUTBoneGroupInstance@@H@Z
// FUNCTION: SHH360 0x82230490 ??A?$TArray@PAUTBoneGroupInstance@@@@QBAABQAUTBoneGroupInstance@@H@Z
// FUNCTION: SHH360 0x82230808 ?Length@?$TArray@UTXMLStrRef@@@@QBAHXZ
// FUNCTION: SHH360 0x82230810 ??A?$TArray@UTXMLStrRef@@@@QAAAAUTXMLStrRef@@H@Z
// FUNCTION: SHH360 0x82230a48 ?Length@?$TArray@UTXMLBoneGroupSkeletonData@@@@QBAHXZ
// FUNCTION: SHH360 0x82230a50 ??A?$TArray@UTXMLBoneGroupSkeletonData@@@@QAAAAUTXMLBoneGroupSkeletonData@@H@Z
// FUNCTION: SHH360 0x82230b40 ?Push@?$TArray@UTXMLBoneGroupSkeletonData@@@@QAAXABUTXMLBoneGroupSkeletonData@@@Z
// FUNCTION: SHH360 0x82230b48 ??$XML_Attr@UTString@@@TXMLPropertyFormatter@@QAA_NPBDAAUTString@@@Z
// FUNCTION: SHH360 0x82230cd8 ??0?$TArray@UTHierarchicalBoneInstance@@@@QAA@XZ
// FUNCTION: SHH360 0x82230e80 ?Length@?$TArray@UTHierarchicalBoneInstance@@@@QBAHXZ
// FUNCTION: SHH360 0x82230e88 ??A?$TArray@UTHierarchicalBoneInstance@@@@QAAAAUTHierarchicalBoneInstance@@H@Z
// FUNCTION: SHH360 0x822317d8 ?Length@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x822317e0 ??A?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QAAAAUTSkeletonBoneGroupsDebugInfo@@H@Z
// FUNCTION: SHH360 0x822319a8 ??_G?$TArray@UTString@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x822319f8 ??_G?$TArray@UTBoneDebugInfo@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82231a48 ??0TBoneDebugInfo@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82231a90 ??_G?$TArray@UTBoneGroupDebugInfo@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82231ae0 ??0TBoneGroupDebugInfo@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82231be8 ??_G?$TArray@UTIDString@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82231f18 ??0TSkeletonBoneGroupsDebugInfo@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82231f80 ?IsPtrType@?$type_utils@PAUTXMLPropAttrLink@@@@SA_NXZ
// FUNCTION: SHH360 0x82231f88 ?IsInGlobalHeap@?$type_utils@PAUTXMLPropAttrLink@@@@SA_NPBUTXMLPropAttrLink@@@Z
// FUNCTION: SHH360 0x82231fa0 ?IsPtrType@?$type_utils@UTBoneDebugInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x82231fa8 ?IsInGlobalHeap@?$type_utils@UTBoneDebugInfo@@@@SA_NABUTBoneDebugInfo@@@Z
// FUNCTION: SHH360 0x82231fb0 ?IsPtrType@?$type_utils@UTBoneGroupDebugInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x82231fb8 ?IsInGlobalHeap@?$type_utils@UTBoneGroupDebugInfo@@@@SA_NABUTBoneGroupDebugInfo@@@Z
// FUNCTION: SHH360 0x82231fc0 ?IsPtrType@?$type_utils@H@@SA_NXZ
// FUNCTION: SHH360 0x82231fc8 ?IsInGlobalHeap@?$type_utils@H@@SA_NABH@Z
// FUNCTION: SHH360 0x82231fd0 ?IsPtrType@?$type_utils@UTIDString@@@@SA_NXZ
// FUNCTION: SHH360 0x82231fd8 ?IsInGlobalHeap@?$type_utils@UTIDString@@@@SA_NABUTIDString@@@Z
// FUNCTION: SHH360 0x82231fe0 ?IsPtrType@?$type_utils@UTXMLIDSRef@@@@SA_NXZ
// FUNCTION: SHH360 0x82231fe8 ?IsInGlobalHeap@?$type_utils@UTXMLIDSRef@@@@SA_NABUTXMLIDSRef@@@Z
// FUNCTION: SHH360 0x82231ff0 ?IsPtrType@?$type_utils@UTXMLBoneGroup@@@@SA_NXZ
// FUNCTION: SHH360 0x82231ff8 ?IsInGlobalHeap@?$type_utils@UTXMLBoneGroup@@@@SA_NABUTXMLBoneGroup@@@Z
// FUNCTION: SHH360 0x82232000 ?IsPtrType@?$type_utils@UTBoneInstance@@@@SA_NXZ
// FUNCTION: SHH360 0x82232008 ?IsInGlobalHeap@?$type_utils@UTBoneInstance@@@@SA_NABUTBoneInstance@@@Z
// FUNCTION: SHH360 0x82232010 ?IsPtrType@?$type_utils@PAUTBoneGroupInstance@@@@SA_NXZ
// FUNCTION: SHH360 0x82232018 ?IsInGlobalHeap@?$type_utils@PAUTBoneGroupInstance@@@@SA_NPBUTBoneGroupInstance@@@Z
// FUNCTION: SHH360 0x82232020 ?IsPtrType@?$type_utils@UTXMLBoneGroupSkeletonData@@@@SA_NXZ
// FUNCTION: SHH360 0x82232028 ?IsInGlobalHeap@?$type_utils@UTXMLBoneGroupSkeletonData@@@@SA_NABUTXMLBoneGroupSkeletonData@@@Z
// FUNCTION: SHH360 0x82232030 ?IsPtrType@?$type_utils@UTHierarchicalBoneInstance@@@@SA_NXZ
// FUNCTION: SHH360 0x82232038 ?IsInGlobalHeap@?$type_utils@UTHierarchicalBoneInstance@@@@SA_NABUTHierarchicalBoneInstance@@@Z
// FUNCTION: SHH360 0x82232040 ?IsPtrType@?$type_utils@UTSkeletonBoneGroupsDebugInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x82232048 ?IsInGlobalHeap@?$type_utils@UTSkeletonBoneGroupsDebugInfo@@@@SA_NABUTSkeletonBoneGroupsDebugInfo@@@Z
// FUNCTION: SHH360 0x82232050 ?Begin@?$TArray@PAUTXMLPropAttrLink@@@@QAAPAPAUTXMLPropAttrLink@@XZ
// FUNCTION: SHH360 0x82232058 ?End@?$TArray@PAUTXMLPropAttrLink@@@@QAAPAPAUTXMLPropAttrLink@@XZ
// FUNCTION: SHH360 0x82232070 ?Expand@?$TArray@PAUTXMLPropAttrLink@@@@AAAXH@Z
// FUNCTION: SHH360 0x82232118 ?MoveToNewBuffer@?$TArray@PAUTXMLPropAttrLink@@@@AAAXXZ
// FUNCTION: SHH360 0x822321a8 ??$Destroy@PAPAUTXMLPropAttrLink@@@opt@@YAXPAPAUTXMLPropAttrLink@@0@Z
// FUNCTION: SHH360 0x822321b0 ??$XML_Attr@UTIDString@@@TXMLPropertyTextStreamReader@@QAA_NAAUTXMLPropertyFormatter@@PBDAAUTIDString@@@Z
// FUNCTION: SHH360 0x82232240 ??$XML_Attr@UTIDString@@@TXMLPropertyTextStreamWriter@@QAA_NAAUTXMLPropertyFormatter@@PBDAAUTIDString@@@Z
// FUNCTION: SHH360 0x82232298 ??$XML_Attr@UTIDString@@@TXMLPropertyBinaryStreamReader@@QAA_NAAUTXMLPropertyFormatter@@PBDAAUTIDString@@@Z
// FUNCTION: SHH360 0x822322c8 ??$XML_Attr@UTIDString@@@TXMLPropertyBinaryStreamWriter@@QAA_NAAUTXMLPropertyFormatter@@PBDAAUTIDString@@@Z
// FUNCTION: SHH360 0x82232318 ?At@?$TArray@UTString@@@@QAAAAUTString@@H@Z
// FUNCTION: SHH360 0x822323a0 ?At@?$TArray@UTString@@@@QBAABUTString@@H@Z
// FUNCTION: SHH360 0x822324f8 ?Expand@?$TArray@UTString@@@@AAAXH@Z
// FUNCTION: SHH360 0x822325a0 ?MoveToNewBuffer@?$TArray@UTString@@@@AAAXXZ
// FUNCTION: SHH360 0x82232630 ??$Destroy@PAUTString@@@opt@@YAXPAUTString@@0@Z
// FUNCTION: SHH360 0x822326d0 ?Begin@?$TArray@UTBoneDebugInfo@@@@QAAPAUTBoneDebugInfo@@XZ
// FUNCTION: SHH360 0x822326d8 ?End@?$TArray@UTBoneDebugInfo@@@@QAAPAUTBoneDebugInfo@@XZ
// FUNCTION: SHH360 0x82232808 ??$Destroy@PAUTBoneDebugInfo@@@opt@@YAXPAUTBoneDebugInfo@@0@Z
// FUNCTION: SHH360 0x822328a8 ?Begin@?$TArray@UTBoneGroupDebugInfo@@@@QAAPAUTBoneGroupDebugInfo@@XZ
// FUNCTION: SHH360 0x822328b0 ?End@?$TArray@UTBoneGroupDebugInfo@@@@QAAPAUTBoneGroupDebugInfo@@XZ
// FUNCTION: SHH360 0x822329f8 ??$Destroy@PAUTBoneGroupDebugInfo@@@opt@@YAXPAUTBoneGroupDebugInfo@@0@Z
// FUNCTION: SHH360 0x82232a28 ?Begin@?$TArray@H@@QAAPAHXZ
// FUNCTION: SHH360 0x82232a30 ?End@?$TArray@H@@QAAPAHXZ
// FUNCTION: SHH360 0x82232a48 ?At@?$TArray@H@@QAAAAHH@Z
// FUNCTION: SHH360 0x82232ad0 ?Erase@?$TArray@H@@QAAXPAH0@Z
// FUNCTION: SHH360 0x82232b78 ?Expand@?$TArray@H@@AAAXH@Z
// FUNCTION: SHH360 0x82232c20 ?MoveToNewBuffer@?$TArray@H@@AAAXXZ
// FUNCTION: SHH360 0x82232cb0 ??$Destroy@PAH@opt@@YAXPAH0@Z
// FUNCTION: SHH360 0x82232cb8 ?Begin@?$TArray@UTIDString@@@@QAAPAUTIDString@@XZ
// FUNCTION: SHH360 0x82232cc0 ?End@?$TArray@UTIDString@@@@QAAPAUTIDString@@XZ
// FUNCTION: SHH360 0x82232ce0 ?At@?$TArray@UTIDString@@@@QBAABUTIDString@@H@Z
// FUNCTION: SHH360 0x82232d70 ?SetAllocLength@?$TArray@UTIDString@@@@QAAXH@Z
// FUNCTION: SHH360 0x82232ec8 ?Expand@?$TArray@UTIDString@@@@AAAXH@Z
// FUNCTION: SHH360 0x82232f70 ?MoveToNewBuffer@?$TArray@UTIDString@@@@AAAXXZ
// FUNCTION: SHH360 0x82233028 ??$Destroy@PAUTIDString@@@opt@@YAXPAUTIDString@@0@Z
// FUNCTION: SHH360 0x82233058 ?Begin@?$TArray@UTXMLIDSRef@@@@QAAPAUTXMLIDSRef@@XZ
// FUNCTION: SHH360 0x82233060 ?End@?$TArray@UTXMLIDSRef@@@@QAAPAUTXMLIDSRef@@XZ
// FUNCTION: SHH360 0x82233288 ?Begin@?$TArray@UTXMLBoneGroup@@@@QAAPAUTXMLBoneGroup@@XZ
// FUNCTION: SHH360 0x82233290 ?End@?$TArray@UTXMLBoneGroup@@@@QAAPAUTXMLBoneGroup@@XZ
// FUNCTION: SHH360 0x82233520 ?Begin@?$TArray@UTBoneInstance@@@@QAAPAUTBoneInstance@@XZ
// FUNCTION: SHH360 0x82233528 ?End@?$TArray@UTBoneInstance@@@@QAAPAUTBoneInstance@@XZ
// FUNCTION: SHH360 0x82233788 ?Begin@?$TArray@PAUTBoneGroupInstance@@@@QAAPAPAUTBoneGroupInstance@@XZ
// FUNCTION: SHH360 0x82233790 ?End@?$TArray@PAUTBoneGroupInstance@@@@QAAPAPAUTBoneGroupInstance@@XZ
// FUNCTION: SHH360 0x82233b90 ??$Destroy@PAPAUTBoneGroupInstance@@@opt@@YAXPAPAUTBoneGroupInstance@@0@Z
// FUNCTION: SHH360 0x82233b98 ?Begin@?$TArray@UTXMLStrRef@@@@QAAPAUTXMLStrRef@@XZ
// FUNCTION: SHH360 0x82233ba0 ?End@?$TArray@UTXMLStrRef@@@@QAAPAUTXMLStrRef@@XZ
// FUNCTION: SHH360 0x82233c70 ?Begin@?$TArray@UTXMLBoneGroupSkeletonData@@@@QAAPAUTXMLBoneGroupSkeletonData@@XZ
// FUNCTION: SHH360 0x82233c78 ?End@?$TArray@UTXMLBoneGroupSkeletonData@@@@QAAPAUTXMLBoneGroupSkeletonData@@XZ
// FUNCTION: SHH360 0x82233eb8 ??$Destroy@PAUTXMLBoneGroupSkeletonData@@@opt@@YAXPAUTXMLBoneGroupSkeletonData@@0@Z
// FUNCTION: SHH360 0x82233ee8 ??$XML_Attr@UTString@@@TXMLPropertyTextStreamReader@@QAA_NAAUTXMLPropertyFormatter@@PBDAAUTString@@@Z
// FUNCTION: SHH360 0x82233f68 ??$XML_Attr@UTString@@@TXMLPropertyTextStreamWriter@@QAA_NAAUTXMLPropertyFormatter@@PBDAAUTString@@@Z
// FUNCTION: SHH360 0x82233fc0 ??$XML_Attr@UTString@@@TXMLPropertyBinaryStreamReader@@QAA_NAAUTXMLPropertyFormatter@@PBDAAUTString@@@Z
// FUNCTION: SHH360 0x82233ff0 ??$XML_Attr@UTString@@@TXMLPropertyBinaryStreamWriter@@QAA_NAAUTXMLPropertyFormatter@@PBDAAUTString@@@Z
// FUNCTION: SHH360 0x822344a8 ??$XML_ElementList@UTXMLIDSRef@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLIDSRef@@@@H@Z
// FUNCTION: SHH360 0x82234590 ?Begin@?$TArray@UTHierarchicalBoneInstance@@@@QAAPAUTHierarchicalBoneInstance@@XZ
// FUNCTION: SHH360 0x82234598 ?End@?$TArray@UTHierarchicalBoneInstance@@@@QAAPAUTHierarchicalBoneInstance@@XZ
// FUNCTION: SHH360 0x82234c00 ??$XML_ElementList@UTXMLStrRef@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLStrRef@@@@H@Z
// FUNCTION: SHH360 0x82235a78 ?Begin@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QAAPAUTSkeletonBoneGroupsDebugInfo@@XZ
// FUNCTION: SHH360 0x82235a80 ?End@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QAAPAUTSkeletonBoneGroupsDebugInfo@@XZ
// FUNCTION: SHH360 0x82235aa0 ?At@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QAAAAUTSkeletonBoneGroupsDebugInfo@@H@Z
// FUNCTION: SHH360 0x82235c58 ??$Destroy@PAUTSkeletonBoneGroupsDebugInfo@@@opt@@YAXPAUTSkeletonBoneGroupsDebugInfo@@0@Z
// FUNCTION: SHH360 0x82235c90 ?Length@?$TArray@PAUTXMLPropAttrLink@@@@QBAHXZ
// FUNCTION: SHH360 0x82235c98 ?SetAllocLength@?$TArray@PAUTXMLPropAttrLink@@@@QAAXH@Z
// FUNCTION: SHH360 0x82235db0 ?Allocate@?$TArray@PAUTXMLPropAttrLink@@@@CAPAPAUTXMLPropAttrLink@@H@Z
// FUNCTION: SHH360 0x82235dd8 ??$UninitializedCopy@PAPAUTXMLPropAttrLink@@PAPAU1@@opt@@YAXPAPAUTXMLPropAttrLink@@00@Z
// FUNCTION: SHH360 0x82235e00 ??$DestroyOpt@PAPAUTXMLPropAttrLink@@@detail@opt@@YAXPAPAUTXMLPropAttrLink@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82235e08 ??$DeserializeAttribute@UTIDString@@@TXMLPropNodeLink@@QBA_NPBDAAUTIDString@@@Z
// FUNCTION: SHH360 0x82235e78 ??$SerializeAttribute@UTIDString@@@TXMLPropNodeLink@@QAAXPBDABUTIDString@@@Z
// FUNCTION: SHH360 0x82235f78 ?SetAllocLength@?$TArray@UTString@@@@QAAXH@Z
// FUNCTION: SHH360 0x82236090 ?Allocate@?$TArray@UTString@@@@CAPAUTString@@H@Z
// FUNCTION: SHH360 0x822360b8 ??$UninitializedCopy@PAUTString@@PAU1@@opt@@YAXPAUTString@@00@Z
// FUNCTION: SHH360 0x82236158 ?Length@?$TArray@UTBoneDebugInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x82236318 ??$DestroyOpt@PAUTBoneDebugInfo@@@detail@opt@@YAXPAUTBoneDebugInfo@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82236368 ?Length@?$TArray@UTBoneGroupDebugInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x82236628 ?SetAllocLength@?$TArray@H@@QAAXH@Z
// FUNCTION: SHH360 0x82236740 ?Allocate@?$TArray@H@@CAPAHH@Z
// FUNCTION: SHH360 0x82236768 ??$UninitializedCopy@PAHPAH@opt@@YAXPAH00@Z
// FUNCTION: SHH360 0x82236790 ??$DestroyOpt@PAH@detail@opt@@YAXPAH0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82236888 ?Allocate@?$TArray@UTIDString@@@@CAPAUTIDString@@H@Z
// FUNCTION: SHH360 0x822368b8 ??$UninitializedCopy@PAUTIDString@@PAU1@@opt@@YAXPAUTIDString@@00@Z
// FUNCTION: SHH360 0x82236900 ??$Move@PAUTIDString@@PAU1@@opt@@YAXPAUTIDString@@00@Z
// FUNCTION: SHH360 0x82236930 ??$DestroyOpt@PAUTIDString@@@detail@opt@@YAXPAUTIDString@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82236a50 ?Reserve@?$TArray@UTXMLIDSRef@@@@QAAXH@Z
// FUNCTION: SHH360 0x82236a68 ??A?$TArray@UTXMLIDSRef@@@@QAAAAUTXMLIDSRef@@H@Z
// FUNCTION: SHH360 0x82236a70 ?AddAndGet@?$TArray@UTXMLIDSRef@@@@QAAAAUTXMLIDSRef@@ABU2@@Z
// FUNCTION: SHH360 0x82236c30 ??$DestroyOpt@PAUTXMLIDSRef@@@detail@opt@@YAXPAUTXMLIDSRef@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82236d28 ?Reserve@?$TArray@UTXMLBoneGroup@@@@QAAXH@Z
// FUNCTION: SHH360 0x82236d40 ?AddAndGet@?$TArray@UTXMLBoneGroup@@@@QAAAAUTXMLBoneGroup@@ABU2@@Z
// FUNCTION: SHH360 0x82237348 ??$DestroyOpt@PAUTBoneInstance@@@detail@opt@@YAXPAUTBoneInstance@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x822373c0 ??$UninitializedCopy@PAPAUTBoneGroupInstance@@PAPAU1@@opt@@YAXPAPAUTBoneGroupInstance@@00@Z
// FUNCTION: SHH360 0x822373e8 ??$Move@PAPAUTBoneGroupInstance@@PAPAU1@@opt@@YAXPAPAUTBoneGroupInstance@@00@Z
// FUNCTION: SHH360 0x82237408 ??$DestroyOpt@PAPAUTBoneGroupInstance@@@detail@opt@@YAXPAPAUTBoneGroupInstance@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822374c8 ?Reserve@?$TArray@UTXMLStrRef@@@@QAAXH@Z
// FUNCTION: SHH360 0x822374e0 ?AddAndGet@?$TArray@UTXMLStrRef@@@@QAAAAUTXMLStrRef@@ABU2@@Z
// FUNCTION: SHH360 0x82237520 ??$DestroyOpt@PAUTXMLStrRef@@@detail@opt@@YAXPAUTXMLStrRef@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82237838 ??$DeserializeAttribute@UTString@@@TXMLPropNodeLink@@QBA_NPBDAAUTString@@@Z
// FUNCTION: SHH360 0x82237898 ??$SerializeAttribute@UTString@@@TXMLPropNodeLink@@QAAXPBDABUTString@@@Z
// FUNCTION: SHH360 0x82237988 ??$XML_SerializationDelegate@UTXMLIDSRef@@@@YAXAAUTXMLIDSRef@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82237bf8 ??$XML_SerializationDelegate@UTXMLStrRef@@@@YAXAAUTXMLStrRef@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82237c10 ??$XML_SerializationDelegate@UTXMLBoneGroup@@@@YAXAAUTXMLBoneGroup@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x822381c8 ??_GTString@@QAAPAXI@Z
// FUNCTION: SHH360 0x82238218 ??_GTBoneDebugInfo@@QAAPAXI@Z
// FUNCTION: SHH360 0x82238268 ??_GTBoneGroupDebugInfo@@QAAPAXI@Z
// FUNCTION: SHH360 0x822382c8 ??_GTIDString@@QAAPAXI@Z
// FUNCTION: SHH360 0x82238490 ??_GTSkeletonBoneGroupsDebugInfo@@QAAPAXI@Z
// FUNCTION: SHH360 0x822384f0 ?Erase@?$TArray@PAUTXMLPropAttrLink@@@@QAAXPAPAUTXMLPropAttrLink@@0@Z
// FUNCTION: SHH360 0x82238598 ??$Move@PAPAUTXMLPropAttrLink@@PAPAU1@@opt@@YAXPAPAUTXMLPropAttrLink@@00@Z
// FUNCTION: SHH360 0x822385b8 ??$UninitializedCopyOpt@PAPAUTXMLPropAttrLink@@PAPAU1@@detail@opt@@YAXPAPAUTXMLPropAttrLink@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82238660 ?Reserve@?$TArray@UTBoneDebugInfo@@@@QAAXH@Z
// FUNCTION: SHH360 0x82238678 ?Begin@?$TArray@UTBoneDebugInfo@@@@QBAPBUTBoneDebugInfo@@XZ
// FUNCTION: SHH360 0x82238680 ?End@?$TArray@UTBoneDebugInfo@@@@QBAPBUTBoneDebugInfo@@XZ
// FUNCTION: SHH360 0x822387b0 ??$Move@PAUTBoneDebugInfo@@PAU1@@opt@@YAXPAUTBoneDebugInfo@@00@Z
// FUNCTION: SHH360 0x822387e0 ??$UninitializedCopyOpt@PAUTBoneDebugInfo@@PAU1@@detail@opt@@YAXPAUTBoneDebugInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82238838 ?Reserve@?$TArray@UTBoneGroupDebugInfo@@@@QAAXH@Z
// FUNCTION: SHH360 0x82238850 ?Begin@?$TArray@UTBoneGroupDebugInfo@@@@QBAPBUTBoneGroupDebugInfo@@XZ
// FUNCTION: SHH360 0x82238858 ?End@?$TArray@UTBoneGroupDebugInfo@@@@QBAPBUTBoneGroupDebugInfo@@XZ
// FUNCTION: SHH360 0x822389a8 ??$Move@PAUTBoneGroupDebugInfo@@PAU1@@opt@@YAXPAUTBoneGroupDebugInfo@@00@Z
// FUNCTION: SHH360 0x822389d8 ??$UninitializedCopyOpt@PAUTBoneGroupDebugInfo@@PAU1@@detail@opt@@YAXPAUTBoneGroupDebugInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82238ab0 ??$Move@PAHPAH@opt@@YAXPAH00@Z
// FUNCTION: SHH360 0x82238ad0 ??$UninitializedCopyOpt@PAHPAH@detail@opt@@YAXPAH00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82238af8 ??$UninitializedCopyOpt@PAUTIDString@@PAU1@@detail@opt@@YAXPAUTIDString@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82238b38 ??$MoveOpt@PAUTIDString@@PAU1@@detail@opt@@YAXPAUTIDString@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82238b98 ?Back@?$TArray@UTXMLIDSRef@@@@QAAAAUTXMLIDSRef@@XZ
// FUNCTION: SHH360 0x82238d28 ??$Move@PAUTXMLIDSRef@@PAU1@@opt@@YAXPAUTXMLIDSRef@@00@Z
// FUNCTION: SHH360 0x82238d58 ??$UninitializedCopyOpt@PAUTXMLIDSRef@@PAU1@@detail@opt@@YAXPAUTXMLIDSRef@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82238db0 ?Back@?$TArray@UTXMLBoneGroup@@@@QAAAAUTXMLBoneGroup@@XZ
// FUNCTION: SHH360 0x82238e90 ??$Move@PAUTXMLBoneGroup@@PAU1@@opt@@YAXPAUTXMLBoneGroup@@00@Z
// FUNCTION: SHH360 0x82238ec0 ??$UninitializedCopyOpt@PAUTXMLBoneGroup@@PAU1@@detail@opt@@YAXPAUTXMLBoneGroup@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82238fe8 ??$Move@PAUTBoneInstance@@PAU1@@opt@@YAXPAUTBoneInstance@@00@Z
// FUNCTION: SHH360 0x82239018 ??$UninitializedCopyOpt@PAUTBoneInstance@@PAU1@@detail@opt@@YAXPAUTBoneInstance@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82239060 ??$UninitializedCopyOpt@PAPAUTBoneGroupInstance@@PAPAU1@@detail@opt@@YAXPAPAUTBoneGroupInstance@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82239088 ??$MoveOpt@PAUTBoneGroupInstance@@@detail@opt@@YAXPAPAUTBoneGroupInstance@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822390a8 ?Back@?$TArray@UTXMLStrRef@@@@QAAAAUTXMLStrRef@@XZ
// FUNCTION: SHH360 0x82239560 ??$UninitializedCopyOpt@PAUTXMLBoneGroupSkeletonData@@PAU1@@detail@opt@@YAXPAUTXMLBoneGroupSkeletonData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82239680 ??$Move@PAUTHierarchicalBoneInstance@@PAU1@@opt@@YAXPAUTHierarchicalBoneInstance@@00@Z
// FUNCTION: SHH360 0x822396b0 ??$UninitializedCopyOpt@PAUTHierarchicalBoneInstance@@PAU1@@detail@opt@@YAXPAUTHierarchicalBoneInstance@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82239950 ??$Move@PAUTSkeletonBoneGroupsDebugInfo@@PAU1@@opt@@YAXPAUTSkeletonBoneGroupsDebugInfo@@00@Z
// FUNCTION: SHH360 0x82239980 ??$UninitializedCopyOpt@PAUTSkeletonBoneGroupsDebugInfo@@PAU1@@detail@opt@@YAXPAUTSkeletonBoneGroupsDebugInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82239a60 ??4TBoneDebugInfo@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82239aa8 ??4TBoneGroupDebugInfo@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82239af0 ??4TSkeletonBoneGroupsDebugInfo@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82239b38 ?IsPtrType@?$type_utils@UTXMLStrRef@@@@SA_NXZ
// FUNCTION: SHH360 0x82239b40 ?IsInGlobalHeap@?$type_utils@UTXMLStrRef@@@@SA_NABUTXMLStrRef@@@Z
// FUNCTION: SHH360 0x82239b48 ??$MoveOpt@PAUTXMLPropAttrLink@@@detail@opt@@YAXPAPAUTXMLPropAttrLink@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82239b68 ??$MoveOpt@PAUTString@@PAU1@@detail@opt@@YAXPAUTString@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82239cc8 ??$placement_new@UTBoneDebugInfo@@U1@@@YAPAUTBoneDebugInfo@@PAXABU0@@Z
// FUNCTION: SHH360 0x82239f90 ??$MoveOpt@H@detail@opt@@YAXPAH00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82239fb0 ??$placement_new@UTIDString@@U1@@@YAPAUTIDString@@PAXABU0@@Z
// FUNCTION: SHH360 0x8223a040 ??$placement_new@UTXMLIDSRef@@U1@@@YAPAUTXMLIDSRef@@PAXABU0@@Z
// FUNCTION: SHH360 0x8223a370 ??$placement_new@UTXMLBoneGroup@@U1@@@YAPAUTXMLBoneGroup@@PAXABU0@@Z
// FUNCTION: SHH360 0x8223a3f0 ??$placement_new@UTBoneInstance@@U1@@@YAPAUTBoneInstance@@PAXABU0@@Z
// FUNCTION: SHH360 0x8223a510 ??$Move@PAUTXMLStrRef@@PAU1@@opt@@YAXPAUTXMLStrRef@@00@Z
// FUNCTION: SHH360 0x8223a690 ??$placement_new@UTXMLBoneGroupSkeletonData@@U1@@@YAPAUTXMLBoneGroupSkeletonData@@PAXABU0@@Z
// FUNCTION: SHH360 0x8223a788 ??$placement_new@UTHierarchicalBoneInstance@@U1@@@YAPAUTHierarchicalBoneInstance@@PAXABU0@@Z
// FUNCTION: SHH360 0x8223a7a0 ??$Serialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8223a7b8 ??$Serialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8223a928 ??$Serialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8223adc8 ??$UninitializedCopyOpt@PAUTXMLStrRef@@PAU1@@detail@opt@@YAXPAUTXMLStrRef@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8223ae80 ??$Deserialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupXmlList@TBoneGroupManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8223aee8 ??$Deserialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupXmlList@TBoneGroupManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8223af00 ??$Deserialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupXmlList@TBoneGroupManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8223af18 ??$Deserialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupXmlList@TBoneGroupManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8223af30 ??$placement_new@UTXMLStrRef@@U1@@@YAPAUTXMLStrRef@@PAXABU0@@Z
// FUNCTION: SHH360 0x82220050 ??8TString@@QBA_NABU0@@Z
// FUNCTION: SHH360 0x82220068 ??9TString@@QBA_NABU0@@Z
// FUNCTION: SHH360 0x8222e978 ?Contains@?$TArray@UTString@@@@QBA_NABUTString@@@Z
