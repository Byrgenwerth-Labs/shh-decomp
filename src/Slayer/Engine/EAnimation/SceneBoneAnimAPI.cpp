#include "StdDynArray.hpp"
#include "SceneBoneAnimAPI.h"
#include "HavokAnimationAPI.h"
#include <Slayer\Standard\StdHashString.h>
#include <stdio.h>
#include "SceneFacialAnimation.h"
namespace TAnimationAPI
{
TAnimationRep::~TAnimationRep() // FUNCTION: SHH 0x10fcfd40 // FUNCTION: SHH360 0x82251c38
{
}
// include: c:\slayer\PC
TAnimationRep& TAnimationRep::operator=(const TAnimationRep& other) // FUNCTION: SHH 0x10fcfd50 // FUNCTION: SHH360 0x82251c40
{
	m_animation = other.m_animation;
	m_updateTrackMask = other.m_updateTrackMask;
	m_isFacial = other.m_isFacial;
	m_group = other.m_group;
	m_dirty = other.m_dirty;
	m_time = other.m_time;
	m_weight = other.m_weight;
	return *this;
}

bool TAnimationRep::operator==(const TAnimationRep& other) // FUNCTION: SHH 0x10fcfdc0 // FUNCTION: SHH360 0x82251c80
{
	return m_animation == other.m_animation
		&& m_group == other.m_group
		&& m_time == other.m_time
		&& m_weight == other.m_weight
		&& m_updateTrackMask == other.m_updateTrackMask
		&& m_isFacial == other.m_isFacial;
}

TSkeletonState::TSkeletonState(void* pInstanceData, TResource<HavokAnimationAPI::THavokAnimData> animation, void* pGroup) // FUNCTION: SHH 0x10fcfe60 // The inline animation constructor still allocates a different caller frame. // FUNCTION: SHH360 0x82251cf0
{
	m_instanceData = pInstanceData;
	m_dirty = true;
	m_numFacialAnimReps = 0;
	TAnimationRep rep(animation, pGroup, 0.0f, 1.0f);
	AddRep(rep);
}

TSkeletonState::~TSkeletonState() // FUNCTION: SHH 0x10fcff20 // STUB: SHH360 0x82251db0
{
	if (m_instanceData)
	{
		ReleaseSkeletonInstance(m_instanceData);
	}
	m_dAnimation.Clear();
}

int TSkeletonState::FindRep(TResource<HavokAnimationAPI::THavokAnimData> animation) // FUNCTION: SHH 0x10fcff90 // FUNCTION: SHH360 0x82251e78
{
	int count = m_dAnimation.Length();
	for (int i = 0; i < count; ++i)
	{
		if (animation == m_dAnimation[i].GetAnimation())
		{
			return i;
		}
	}
	return -1;
}

void L_EliminateDuplicates(const TArray<const char*>& dSource, TArray<const char*>& dUnique) // FUNCTION: SHH 0x10fd0000 // FUNCTION: SHH360 0x82251f40
{
	THashString<int, 101> hNames(false);
	for (int i = 0; i < dSource.Length(); ++i)
	{
		int nPrevious;
		if (!hNames.Find(nPrevious, dSource[i]))
		{
			hNames.Insert(dSource[i], i);
			dUnique.Add(dSource[i]);
		}
	}
}
}

struct TBoneAnimPackageRef;

// PC-only package cache records. Recovered member names describe their uses.
struct TBoneAnimRef
{
	TBoneAnimPackageRef* m_pPackage;
	unsigned int unk04;

	TBoneAnimRef() : m_pPackage(0), unk04(0) {}
};
struct TBoneAnimPackageRef
{
	THashString<TBoneAnimRef, 101> m_hAnimations;
	bool m_bObsolete;
	TString m_name;
	TString m_path;

	TBoneAnimPackageRef(THashAllocator<TBoneAnimRef>* pAllocator)
		: m_hAnimations(false, pAllocator)
	{
	}
};
// GLOBAL: SHH 0x11dfc704
THashAllocator<TBoneAnimRef>* m_pNodes;
// GLOBAL: SHH 0x11dfc70c
THashString<TBoneAnimPackageRef*, 37>* h_Packages;
// GLOBAL: SHH 0x11dfc710
TArray<TBoneAnimRef*> s_dTempRefs;
// GLOBAL: SHH 0x11dfc730
TArray<TBoneAnimPackageRef*> m_dPackages;
#include "../../Tools/HavokTools/HavokTimers.h"
#include "../../StdGlobal/EGInterface.h"
namespace TAnimationAPI
{
void L_BuildRefs(const char* pDirectory, const char* pPackageName, const char* pAnimName, void*) // FUNCTION: SHH 0x10fd0140 // STUB: SHH360 0x82252170
{
	if (!pDirectory)
	{
		return;
	}
	TBoneAnimRef* pAnimRef;
	TBoneAnimPackageRef* pPackage = h_Packages->Find(pPackageName);
	if (!pPackage)
	{
		pPackage = new TBoneAnimPackageRef(m_pNodes);
		pPackage->m_name.SetSimple(pPackageName);
		pPackage->m_bObsolete = !StrICmp(*pPackage->m_name, "obsolete");
		if (StrICmp(pDirectory, "animation"))
		{
			pPackage->m_path.Set("animation\\%s\\%s\\", pDirectory, pPackageName);
		}
		else
		{
			pPackage->m_path.Set("animation\\%s\\", pPackageName);
		}
		m_dPackages.Add(pPackage);
		h_Packages->Insert(*pPackage->m_name, pPackage);
	}

	if (!pPackage->m_hAnimations.Find(pAnimRef, pAnimName))
	{
		TBoneAnimRef ref;
		ref.m_pPackage = pPackage;
		pPackage->m_hAnimations.Insert(pAnimName, ref);
	}
}


void* Resource_LoadAnim(TArchive& archive, int bytes, const TFileName&, void*) // FUNCTION: SHH 0x10fd03a0 // FUNCTION: SHH360 0x822523b0
{
	HavokAnimationAPI::THavokAnimData* pAnim = GetAnimation(archive, bytes, 0, 0);
	return pAnim;
}

const char* Resource_StatSkel(void* pData, int, int iter, char* output) // FUNCTION: SHH 0x10fd03d0 // FUNCTION: SHH360 0x822523c0
{
	HavokAnimationAPI::THavokSkeletonData* pSkel = static_cast<HavokAnimationAPI::THavokSkeletonData*>(pData);
	switch (iter)
	{
	case 1:
		sprintf(output, "%d", pSkel->GetNumBones());
		return "BoneCount";
	default:
		return 0;
	}
}

const char* Resource_StatAnim(void* pData, int bytes, int iter, char* output) // FUNCTION: SHH 0x10fd0420 // STUB: SHH360 0x82252418
{
	struct TInline
	{
		static int GetTotalAnimationTrackCount(HavokAnimationAPI::THavokAnimData* pAnim) // FUNCTION: SHH 0x10fd0500 // FUNCTION: SHH360 0x82252590
		{
			int total = 0;
			int numAnimations = pAnim->GetNumAnimations();
			for (int i = 0; i < numAnimations; ++i)
			{
				total += pAnim->GetHKAnimation(i)->m_numberOfTracks;
			}
			return total;
		}
	};
	HavokAnimationAPI::THavokAnimData* pAnim = static_cast<HavokAnimationAPI::THavokAnimData*>(pData);
	switch (iter)
	{
	case 1:
		sprintf(output, "%d", TInline::GetTotalAnimationTrackCount(pAnim));
		return "BoneCount";
	case 2:
		sprintf(output, "%.2f", pAnim->GetAnimationLength());
		return "Duration";
	case 3:
	{
		int numTracks = TInline::GetTotalAnimationTrackCount(pAnim);
		float length = pAnim->GetAnimationLength();
		int bytesPerBonePerSec = (int)((float)bytes / (float)numTracks / length);
		sprintf(output, "%d", bytesPerBonePerSec);
		return "Bytes/Bones/Sec";
	}
	default:
		return 0;
	}
}
void Resource_InitSkel(void*) // FUNCTION: SHH 0x10fd0580 // FUNCTION: SHH360 0x822525e0
{
}

void Resource_InitAnim(void*) // FUNCTION: SHH 0x10fd0590 // FUNCTION: SHH360 0x822525e8
{
}

void Resource_AnimMapUnload(void* pData) // FUNCTION: SHH 0x10fd05a0 // FUNCTION: SHH360 0x822525f0
{
	if (!pData)
	{
		return;
	}

	HavokAnimationAPI::THavokAnimData* pAnim = static_cast<HavokAnimationAPI::THavokAnimData*>(pData);
	Mem_DataIsInGlobalHeap(pAnim); // R36: The original discards the heap query result.
}

void Resource_UnloadSkel(void* pData) // FUNCTION: SHH 0x10fd05d0 // FUNCTION: SHH360 0x82252600
{
	delete static_cast<HavokAnimationAPI::THavokSkeletonData*>(pData);

}


void Resource_UnloadAnim(void* pData) // FUNCTION: SHH 0x10fd0620 // STUB: SHH360 0x82252678
{
	ReleaseAnimation(static_cast<HavokAnimationAPI::THavokAnimData*>(pData));
}




























































































void LoadAnimations(const TArray<const char*>& packages, const TArray<const char*>& animNames, const TArray<bool>* pAnimNamesInUse, TArray<TResource<HavokAnimationAPI::THavokAnimData> >& handles, TArray<const char*>& noMatchesOut, bool) // FUNCTION: SHH 0x10fd0640 // FUNCTION: SHH360 0x822526f8
{
	HAVOK_PUSH_TIMER("GetAnims");
	Mem_PushCategory("BoneAnims", MEMORYGROUP_SCRIPT_ANIMATION);
	for (int i = 0; i < animNames.Length(); ++i)
	{
		TResource<HavokAnimationAPI::THavokAnimData> handle;
		IStandard->base.pIF->Res()->GetResource(handle, TIDString(animNames[i]), RESOURCETYPE_SKELETON_ANIM);
		IStandard->base.pIF->Res()->Lock(handle);
		handles.Add(handle);
		if (!handle.IsPtrValid())
			noMatchesOut.Add(animNames.At(i));
	}
	Mem_PopCategory("BoneAnims");

	HAVOK_POP_TIMER();
}




void Skel_ProcessCallbacks(void* hAnim, float elapsed) // FUNCTION: SHH 0x10fd07b0 // FUNCTION: SHH360 0x822528d0
{
	HavokAnimationAPI::THavokSkeletonInst* pInst = static_cast<HavokAnimationAPI::THavokSkeletonInst*>(hAnim);

	ASSERT(pInst != NULL);
	pInst->ProcessCallbacks(elapsed);
}





void Skel_RegisterCallback(void* hAnim, TAnimationCallback* pCallback) // FUNCTION: SHH 0x10fd0800 // STUB: SHH360 0x82252930
{
	HavokAnimationAPI::THavokSkeletonInst* pInst = static_cast<HavokAnimationAPI::THavokSkeletonInst*>(hAnim);

	ASSERT(pInst != NULL);
	pInst->RegisterCallback(pCallback);
}





void Skel_UnregisterCallback(void* hAnim, TAnimationCallback* pCallback) // FUNCTION: SHH 0x10fd0850 // STUB: SHH360 0x822529b8
{
	HavokAnimationAPI::THavokSkeletonInst* pInst = static_cast<HavokAnimationAPI::THavokSkeletonInst*>(hAnim);

	ASSERT(pInst != NULL);
	pInst->UnregisterCallback(pCallback);
}

bool FacialAnimation_IsValid() // FUNCTION: SHH 0x10fd08a0 // FUNCTION: SHH360 0x82252a40
{
	return true;
}

TFacialAnimation* FacialAnimation_Init() // FUNCTION: SHH 0x10fd08b0 // FUNCTION: SHH360 0x82252a48
{
	return new TFacialAnimation;
}

TFacialAnimation* FacialAnimation_Get() // FUNCTION: SHH 0x10fd0930 // FUNCTION: SHH360 0x82252aa0
{
	return 0;
}
}





// FUNCTION: SHH 0x10fd0c40 ??0TBoneAnimPackageRef@@QAE@PAU?$THashAllocator@UTBoneAnimRef@@@@@Z // STUB: SHH360 0x82251bc8
// FUNCTION: SHH 0x10fd0d20 ??1?$THashString@UTBoneAnimRef@@$0GF@@@UAE@XZ // FUNCTION: SHH360 0x82252b18
// FUNCTION: SHH 0x10fd0de0 ?Find@?$THashString@UTBoneAnimRef@@$0GF@@@QBE_NAAPAUTBoneAnimRef@@PBD@Z // STUB: SHH360 0x82252b98
// FUNCTION: SHH 0x10fd0ea0 ?Insert@?$THashString@UTBoneAnimRef@@$0GF@@@QAEXPBDUTBoneAnimRef@@@Z // STUB: SHH360 0x82252cc0
// FUNCTION: SHH 0x10fd1080 ?Find@?$THashString@PAUTBoneAnimPackageRef@@$0CF@@@QBEPAUTBoneAnimPackageRef@@PBD@Z // STUB: SHH360 0x82253120
// FUNCTION: SHH 0x10fd1140 ?Insert@?$THashString@PAUTBoneAnimPackageRef@@$0CF@@@QAEXPBDPAUTBoneAnimPackageRef@@@Z // STUB: SHH360 0x82253248
// FUNCTION: SHH 0x10fd1300 ??_E?$THashString@UTBoneAnimRef@@$0GF@@@UAEPAXI@Z // STUB: SHH360 0x822533f0
// FUNCTION: SHH 0x10fd1340 ?HashKey@?$THashString@UTBoneAnimRef@@$0GF@@@QBEIPBD@Z // STUB: SHH360 0x822535b8
// FUNCTION: SHH 0x10fd1410 ?Clear@?$THashString@UTBoneAnimRef@@$0GF@@@QAEXXZ // FUNCTION: SHH360 0x82253648
// FUNCTION: SHH 0x10fd1560 ?HashKey@?$THashString@PAUTBoneAnimPackageRef@@$0CF@@@QBEIPBD@Z // STUB: SHH360 0x82253958
// FUNCTION: SHH 0x10fd1630 ??1?$THashAllocator@UTBoneAnimRef@@@@QAE@XZ // FUNCTION: SHH360 0x82253a10
// FUNCTION: SHH 0x10fd1690 ?Allocate@?$THashAllocator@UTBoneAnimRef@@@@QAEPAU?$THashNode@UTBoneAnimRef@@@@XZ // FUNCTION: SHH360 0x82253a68
// FUNCTION: SHH 0x10fd1750 ?Allocate@?$THashAllocator@PAUTBoneAnimPackageRef@@@@QAEPAU?$THashNode@PAUTBoneAnimPackageRef@@@@XZ // FUNCTION: SHH360 0x82253bc8
// FUNCTION: SHH 0x10fd1810 ?Free@?$THashAllocator@UTBoneAnimRef@@@@QAEPAU?$THashNode@UTBoneAnimRef@@@@PAU2@@Z // FUNCTION: SHH360 0x82253c58

template THashString<TBoneAnimRef, 101>::~THashString();
template bool THashString<TBoneAnimRef, 101>::Find(TBoneAnimRef*&, const char*) const;
template void THashString<TBoneAnimRef, 101>::Insert(const char*, TBoneAnimRef);
template TBoneAnimPackageRef* THashString<TBoneAnimPackageRef*, 37>::Find(const char*) const;
template void THashString<TBoneAnimPackageRef*, 37>::Insert(const char*, TBoneAnimPackageRef*);
template unsigned int THashString<TBoneAnimRef, 101>::HashKey(const char*) const;
template void THashString<TBoneAnimRef, 101>::Clear();
template unsigned int THashString<TBoneAnimPackageRef*, 37>::HashKey(const char*) const;
template THashAllocator<TBoneAnimRef>::~THashAllocator();
template THashNode<TBoneAnimRef>* THashAllocator<TBoneAnimRef>::Allocate();
template THashNode<TBoneAnimPackageRef*>* THashAllocator<TBoneAnimPackageRef*>::Allocate();
template THashNode<TBoneAnimRef>* THashAllocator<TBoneAnimRef>::Free(THashNode<TBoneAnimRef>*);

// FUNCTION: SHH 0x10fd1890 ?Clear@?$TArray@PAUTBoneAnimPackageRef@@@@QAEXXZ // STUB: SHH360 0x82253ed0
// FUNCTION: SHH 0x10fd1910 ?Add@?$TArray@PAUTBoneAnimPackageRef@@@@QAEHABQAUTBoneAnimPackageRef@@@Z // STUB: SHH360 0x82253fc8
// FUNCTION: SHH 0x10fd1a70 ?Expand@?$TArray@PAUTBoneAnimPackageRef@@@@AAEXH@Z // STUB: SHH360 0x822546e8
// FUNCTION: SHH 0x10fd1b10 ?MoveToNewBuffer@?$TArray@PAUTBoneAnimPackageRef@@@@AAEXXZ // STUB: SHH360 0x82254778
// FUNCTION: SHH 0x10fd1bc0 ?SetAllocLength@?$TArray@PAUTBoneAnimPackageRef@@@@QAEXH@Z // STUB: SHH360 0x82254bc0
// FUNCTION: SHH 0x10fd1d70 ?Allocate@?$TArray@PAUTBoneAnimPackageRef@@@@CAPAPAUTBoneAnimPackageRef@@H@Z // FUNCTION: SHH360 0x82254cd8
// FUNCTION: SHH 0x10fd1dc0 ?Erase@?$TArray@PAUTBoneAnimPackageRef@@@@QAEXPAPAUTBoneAnimPackageRef@@0@Z // STUB: SHH360 0x82254fb8
// FUNCTION: SHH 0x10fd1ea0 ??0?$TArray@PAUTBoneAnimRef@@@@QAE@XZ // STUB: SHH360 0x82254100
// FUNCTION: SHH 0x10fd1f20 ?OnHeapSwitch@?$TArray@PAUTBoneAnimRef@@@@UAEXXZ // FUNCTION: SHH360 0x822541e0
// FUNCTION: SHH 0x10fd1f60 ?OnHeapReset@?$TArray@PAUTBoneAnimRef@@@@UAEXXZ // FUNCTION: SHH360 0x82254200
// FUNCTION: SHH 0x10fd2020 ??_E?$TArray@PAUTBoneAnimRef@@@@UAEPAXI@Z // STUB: SHH360 0x82254490
// FUNCTION: SHH 0x10fd2060 ??1?$TArray@PAUTBoneAnimRef@@@@UAE@XZ // FUNCTION: SHH360 0x82254168
// FUNCTION: SHH 0x10fd2150 ??0?$TArray@PAUTBoneAnimPackageRef@@@@QAE@XZ // STUB: SHH360 0x82253df0
// FUNCTION: SHH 0x10fd21d0 ?OnHeapSwitch@?$TArray@PAUTBoneAnimPackageRef@@@@UAEXXZ // FUNCTION: SHH360 0x82253f40
// FUNCTION: SHH 0x10fd2210 ?OnHeapReset@?$TArray@PAUTBoneAnimPackageRef@@@@UAEXXZ // FUNCTION: SHH360 0x82253f60
// FUNCTION: SHH 0x10fd22d0 ??_G?$TArray@PAUTBoneAnimPackageRef@@@@UAEPAXI@Z // STUB: SHH360 0x822543f0
// FUNCTION: SHH 0x10fd2310 ??1?$TArray@PAUTBoneAnimPackageRef@@@@UAE@XZ // FUNCTION: SHH360 0x82253e58

template void TArray<TBoneAnimPackageRef*>::Clear();
template int TArray<TBoneAnimPackageRef*>::Add(TBoneAnimPackageRef* const&);
template void TArray<TBoneAnimPackageRef*>::Expand(int);
template void TArray<TBoneAnimPackageRef*>::MoveToNewBuffer();
template void TArray<TBoneAnimPackageRef*>::SetAllocLength(int);
template TBoneAnimPackageRef** TArray<TBoneAnimPackageRef*>::Allocate(int);
template void TArray<TBoneAnimPackageRef*>::Erase(TBoneAnimPackageRef**, TBoneAnimPackageRef**);
template TArray<TBoneAnimRef*>::TArray();
template void TArray<TBoneAnimRef*>::OnHeapSwitch();
template void TArray<TBoneAnimRef*>::OnHeapReset();
template TArray<TBoneAnimRef*>::~TArray();
template TArray<TBoneAnimPackageRef*>::TArray();
template void TArray<TBoneAnimPackageRef*>::OnHeapSwitch();
template void TArray<TBoneAnimPackageRef*>::OnHeapReset();
template TArray<TBoneAnimPackageRef*>::~TArray();

// GLOBAL: SHH 0x11900718
bool m_mustResourceScan = true;

void TAnimationAPI::Initialize() // FUNCTION: SHH 0x10fd02f0 // FUNCTION: SHH360 0x822522b0
{
	m_dPackages.Clear();
	m_mustResourceScan = true;
	Mem_PushCategory("Havok_System", MEMORYGROUP_PROGRAMMING);
	HavokAnimationAPI::Init();
	Mem_PopCategory("Havok_System");
}

void TAnimationAPI::Shutdown() // FUNCTION: SHH 0x10fd0330 // STUB: SHH360 0x82252330
{
	HavokAnimationAPI::Shutdown();
}

#include "../../StdGlobal/EGInterface.h"
#include "../../StdGlobal/StdGlobalParams.h"

void* TAnimationAPI::Resource_LoadSkel(TArchive& archive, int bytes, const TFileName& filename, void*) // FUNCTION: SHH 0x10fd0340 // FUNCTION: SHH360 0x82252380
{
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->setPackMode)
		return CreateNativeSkeletonData(archive, bytes, filename);
	else
		return CreateNonNativeSkeletonData(archive, bytes, filename);
}

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x82251bb8 ??0TBoneAnimRef@@QAA@XZ
// FUNCTION: SHH360 0x82252aa8 ??8?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@QBA_NABU0@@Z
// FUNCTION: SHH360 0x82252e60 ??0?$THashString@H$0GF@@@QAA@_NPAU?$THashAllocator@H@@@Z
// FUNCTION: SHH360 0x82252f80 ?Find@?$THashString@H$0GF@@@QBA_NAAHPBD@Z
// FUNCTION: SHH360 0x82253018 ?Insert@?$THashString@H$0GF@@@QAAXPBDH@Z
// FUNCTION: SHH360 0x822534f0 ??_G?$THashString@H$0GF@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82253540 ??_G?$THashAllocator@H@@QAAPAXI@Z
// FUNCTION: SHH360 0x82253750 ?HashKey@?$THashString@H$0GF@@@QBAIPBD@Z
// FUNCTION: SHH360 0x822537f0 ?Compare@?$THashString@H$0GF@@@QBA_NPBD0@Z
// FUNCTION: SHH360 0x82253850 ?Clear@?$THashString@H$0GF@@@QAAXXZ
// FUNCTION: SHH360 0x822539f0 ??0?$THashNode@UTBoneAnimRef@@@@QAA@XZ
// FUNCTION: SHH360 0x82253ae0 ??0?$THashNode@H@@QAA@XZ
// FUNCTION: SHH360 0x82253af8 ??1?$THashAllocator@H@@QAA@XZ
// FUNCTION: SHH360 0x82253b50 ?Allocate@?$THashAllocator@H@@QAAPAU?$THashNode@H@@XZ
// FUNCTION: SHH360 0x82253c40 ??0?$THashNode@PAUTBoneAnimPackageRef@@@@QAA@XZ
// FUNCTION: SHH360 0x82253c98 ?Free@?$THashAllocator@H@@QAAPAU?$THashNode@H@@PAU2@@Z
// FUNCTION: SHH360 0x82253cd8 ?Length@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QBAHXZ
// FUNCTION: SHH360 0x822540b8 ?Clear@?$TArray@UTAnimationRep@TAnimationAPI@@@@QAAXXZ
// FUNCTION: SHH360 0x82254268 ?Length@?$TArray@PBD@@QBAHXZ
// FUNCTION: SHH360 0x82254270 ??A?$TArray@PBD@@QBAABQBDH@Z
// FUNCTION: SHH360 0x822543b0 ??$GetResource@UTHavokAnimData@HavokAnimationAPI@@@TResourceManager@@QAAXAAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@ABUTIDString@@I@Z
// FUNCTION: SHH360 0x822543e8 ??$Lock@UTHavokAnimData@HavokAnimationAPI@@@TResourceManager@@QAA_NAAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@PAUTTextReaderParams@@@Z
// FUNCTION: SHH360 0x82254530 ?IsPtrType@?$type_utils@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@SA_NXZ
// FUNCTION: SHH360 0x82254538 ?IsInGlobalHeap@?$type_utils@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@SA_NABU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@Z
// FUNCTION: SHH360 0x82254540 ?IsPtrType@?$type_utils@PAUTBoneAnimPackageRef@@@@SA_NXZ
// FUNCTION: SHH360 0x82254548 ?IsInGlobalHeap@?$type_utils@PAUTBoneAnimPackageRef@@@@SA_NPBUTBoneAnimPackageRef@@@Z
// FUNCTION: SHH360 0x82254550 ?IsPtrType@?$type_utils@PBD@@SA_NXZ
// FUNCTION: SHH360 0x82254558 ?IsInGlobalHeap@?$type_utils@PBD@@SA_NPBD@Z
// FUNCTION: SHH360 0x82254560 ?Begin@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAAPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@XZ
// FUNCTION: SHH360 0x82254568 ?End@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAAPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@XZ
// FUNCTION: SHH360 0x82254580 ?Expand@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@AAAXH@Z
// FUNCTION: SHH360 0x82254628 ?MoveToNewBuffer@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@AAAXXZ
// FUNCTION: SHH360 0x822546c0 ??$Destroy@PAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@opt@@YAXPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@0@Z
// FUNCTION: SHH360 0x822546c8 ?Begin@?$TArray@PAUTBoneAnimPackageRef@@@@QAAPAPAUTBoneAnimPackageRef@@XZ
// FUNCTION: SHH360 0x822546d0 ?End@?$TArray@PAUTBoneAnimPackageRef@@@@QAAPAPAUTBoneAnimPackageRef@@XZ
// FUNCTION: SHH360 0x82254808 ??$Destroy@PAPAUTBoneAnimPackageRef@@@opt@@YAXPAPAUTBoneAnimPackageRef@@0@Z
// FUNCTION: SHH360 0x82254810 ?Begin@?$TArray@PAUTBoneAnimRef@@@@QAAPAPAUTBoneAnimRef@@XZ
// FUNCTION: SHH360 0x82254818 ?End@?$TArray@PAUTBoneAnimRef@@@@QAAPAPAUTBoneAnimRef@@XZ
// FUNCTION: SHH360 0x82254830 ??$Destroy@PAPAUTBoneAnimRef@@@opt@@YAXPAPAUTBoneAnimRef@@0@Z
// FUNCTION: SHH360 0x82254838 ?Begin@?$TArray@PBD@@QAAPAPBDXZ
// FUNCTION: SHH360 0x82254840 ?End@?$TArray@PBD@@QAAPAPBDXZ
// FUNCTION: SHH360 0x822548e0 ?Expand@?$TArray@PBD@@AAAXH@Z
// FUNCTION: SHH360 0x82254988 ?MoveToNewBuffer@?$TArray@PBD@@AAAXXZ
// FUNCTION: SHH360 0x82254a18 ??$Destroy@PAPBD@opt@@YAXPAPBD0@Z
// FUNCTION: SHH360 0x82254a20 ?SetAllocLength@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAAXH@Z
// FUNCTION: SHH360 0x82254b58 ?Allocate@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@CAPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@H@Z
// FUNCTION: SHH360 0x82254b80 ??$UninitializedCopy@PAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@PAU1@@opt@@YAXPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@00@Z
// FUNCTION: SHH360 0x82254bb0 ??$DestroyOpt@PAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@detail@opt@@YAXPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82254bb8 ?Length@?$TArray@PAUTBoneAnimPackageRef@@@@QBAHXZ
// FUNCTION: SHH360 0x82254d00 ??$UninitializedCopy@PAPAUTBoneAnimPackageRef@@PAPAU1@@opt@@YAXPAPAUTBoneAnimPackageRef@@00@Z
// FUNCTION: SHH360 0x82254d28 ??$DestroyOpt@PAPAUTBoneAnimPackageRef@@@detail@opt@@YAXPAPAUTBoneAnimPackageRef@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82254d30 ?Length@?$TArray@PAUTBoneAnimRef@@@@QBAHXZ
// FUNCTION: SHH360 0x82254d38 ??$DestroyOpt@PAPAUTBoneAnimRef@@@detail@opt@@YAXPAPAUTBoneAnimRef@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82254d40 ?SetAllocLength@?$TArray@PBD@@QAAXH@Z
// FUNCTION: SHH360 0x82254e58 ?Allocate@?$TArray@PBD@@CAPAPBDH@Z
// FUNCTION: SHH360 0x82254e80 ??$UninitializedCopy@PAPBDPAPBD@opt@@YAXPAPBD00@Z
// FUNCTION: SHH360 0x82254ea8 ??$DestroyOpt@PAPBD@detail@opt@@YAXPAPBD0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82254eb0 ?Erase@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAAXPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@0@Z
// FUNCTION: SHH360 0x82254f58 ??$Move@PAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@PAU1@@opt@@YAXPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@00@Z
// FUNCTION: SHH360 0x82254f88 ??$UninitializedCopyOpt@PAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@PAU1@@detail@opt@@YAXPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82255060 ??$Move@PAPAUTBoneAnimPackageRef@@PAPAU1@@opt@@YAXPAPAUTBoneAnimPackageRef@@00@Z
// FUNCTION: SHH360 0x82255080 ??$UninitializedCopyOpt@PAPAUTBoneAnimPackageRef@@PAPAU1@@detail@opt@@YAXPAPAUTBoneAnimPackageRef@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822550a8 ?Erase@?$TArray@PBD@@QAAXPAPBD0@Z
// FUNCTION: SHH360 0x82255150 ??$Move@PAPBDPAPBD@opt@@YAXPAPBD00@Z
// FUNCTION: SHH360 0x82255170 ??$UninitializedCopyOpt@PAPBDPAPBD@detail@opt@@YAXPAPBD00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82255198 ??$MoveOpt@PAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@PAU1@@detail@opt@@YAXPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x822551c8 ??$placement_new@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@U1@@@YAPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@PAXABU0@@Z
// FUNCTION: SHH360 0x822551e8 ??$MoveOpt@PAUTBoneAnimPackageRef@@@detail@opt@@YAXPAPAUTBoneAnimPackageRef@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82255208 ??$MoveOpt@PBD@detail@opt@@YAXPAPBD00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82254858 ?At@?$TArray@PBD@@QBAABQBDH@Z
