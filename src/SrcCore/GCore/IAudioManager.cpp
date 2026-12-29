#include "IAudioManager.h"
#include "IAudioBound.h"
#include "GObjects/IAudio.h"
#include "GObjects/GO.h"
#include "GObjects/IObject.h"
#include "GSound.h"
#include "StdAssert.h"
#include "StdSimple.h"
#include "StdDynArray.hpp"














IAudioManager::IAudioManager() : mTriggeringItem(PLAYER) // FUNCTION: SHH 0x104b6850 // FUNCTION: SHH360 0x824f2c68
{

}


void IAudioManager::Register(IAudio* pSound) // FUNCTION: SHH 0x104b68b0 // FUNCTION: SHH360 0x824f3560
{
	int index;

	if (maSounds.FindItem(pSound, index))
	{
		Warning(WARNING_Audio, "ERROR IAudio was already registered\n");
	}
	else
		maSounds.Add(pSound);
}


void IAudioManager::UnRegister(IAudio* pSound) // FUNCTION: SHH 0x104b6960 // FUNCTION: SHH360 0x824f2f90
{
	int index;

	if (!maSounds.FindItem(pSound, index))
	{
		Warning(WARNING_Audio, "Trying to unregister a IAudio not registered\n");
		return;
	}
	else

		maSounds.Remove(index);

}


bool IAudioManager::IsRegistered(IAudio* pSound) // FUNCTION: SHH 0x104b6a10 // FUNCTION: SHH360 0x824f21a8
{
	int index;
	return maSounds.FindItem(pSound, index);
}


void IAudioManager::Register(GSound* pSound) // FUNCTION: SHH 0x104b6a30 // STUB: SHH360 0x824f3620
{
	int index;

	if (maGSounds.FindItem(pSound, index))
	{
		Warning(WARNING_Audio, *TString("ERROR GSound: %s was already registered\n", *pSound->GetCueName()));
	}
	else
		maGSounds.Add(pSound);
}


void IAudioManager::UnRegister(GSound* pSound) // FUNCTION: SHH 0x104b6b30 // FUNCTION: SHH360 0x824f3078
{
	int index;

	if (!maGSounds.FindItem(pSound, index))
	{
		Warning(WARNING_Audio, "Trying to unregister a GSound not registered\n");
		return;
	}
	else

		maGSounds.Remove(index);

}


bool IAudioManager::IsRegistered(GSound* pSound) // FUNCTION: SHH 0x104b6bf0 // FUNCTION: SHH360 0x824f21d8
{
	int index;
	return maGSounds.FindItem(pSound, index);
}


void IAudioManager::Update(float fElapsed) // FUNCTION: SHH 0x104b6c20 // FUNCTION: SHH360 0x824f22b8
{
	for (unsigned int i = 0; i < maSounds.Length(); i++)
		maSounds[i]->UpdateTriggers(fElapsed);
	for (unsigned int i = 0; i < maGSounds.Length(); i++)
		maGSounds[i]->Update(fElapsed);
}


void IAudioManager::OnMapLoad() // FUNCTION: SHH 0x104b6cd0 // FUNCTION: SHH360 0x824f2400
{
	for (unsigned int i = 0; i < maGSounds.Length(); i++)
		maGSounds[i]->InvalidateHandle();
}


void IAudioManager::OnHeapReset() // FUNCTION: SHH 0x104b6d20 // FUNCTION: SHH360 0x824f1ce8
{
}


void IAudioManager::OnMapUnload() // FUNCTION: SHH 0x104b6d30 // FUNCTION: SHH360 0x824f3160
{



	for (int i = maSounds.Length() - 1; i >= 0; i--)
	{
		if (maSounds[i] && !Mem_DataIsInGlobalHeap(maSounds[i]))
		{
			maSounds.Remove(i);
		}
	}

	for (int i = maGSounds.Length() - 1; i >= 0; i--)
	{
		if (maGSounds[i] && !Mem_DataIsInGlobalHeap(maGSounds[i]))
		{
			maGSounds.Remove(i);
		}
	}
}


IAudioManager* IAudioManager::GetSingleton() // FUNCTION: SHH 0x104b6e20 // FUNCTION: SHH360 0x824f2ce8
{
	static IAudioManager* gpIAudioManager = new IAudioManager;
	return gpIAudioManager;
}

bool IAudioManager::IsInBound(const TMatrix4& mat, TCollisionBound& bound) const // FUNCTION: SHH 0x104b6ec0 // FUNCTION: SHH360 0x824f1cf0
{
	return bound.ContainsWorldPoint(mat.GetTranslation());
}


bool IAudioManager::IsBoundTriggered(IAudioBound* pAudioBound) // FUNCTION: SHH 0x104b6ee0 // FUNCTION: SHH360 0x824f1d00
{
	ASSERT(pAudioBound);
	if (mTriggeringItem == NONE)
		return false;
	if (mTriggeringItem == PLAYER)
		return IsInBound(TGO::GetPlayer()->Mtx_GetWorld(), pAudioBound->GetBound());
	else
		return IsInBound(TGO::GetCamera()->Mtx_GetWorld(), pAudioBound->GetBound());
}


void IAudioManager::SetTriggeringItem(IAudioManager::TRIGGERINGITEM item) // FUNCTION: SHH 0x104b6f80 // FUNCTION: SHH360 0x824f1d90
{
	mTriggeringItem = item;
}

























































































void IAudioManager::DisplayDebugInfo() // FUNCTION: SHH 0x104b6fa0 // FUNCTION: SHH360 0x824f24b0
{
	for (unsigned int i = 0; i < maSounds.Length(); i++)

		maSounds[i]->DisplayDebugInfo();

}

#include "StdDynArray.hpp"

struct IAudio;
struct GSound;

// FUNCTION: SHH 0x104b71f0 ??0?$TArray@PAUIAudio@@@@QAE@XZ // FUNCTION: SHH360 0x824f1d98
// FUNCTION: SHH 0x104b7270 ??1?$TArray@PAUIAudio@@@@UAE@XZ // FUNCTION: SHH360 0x824f2568
// FUNCTION: SHH 0x104b7360 ?OnHeapSwitch@?$TArray@PAUIAudio@@@@UAEXXZ // FUNCTION: SHH360 0x824f1df0
// FUNCTION: SHH 0x104b73a0 ?OnHeapReset@?$TArray@PAUIAudio@@@@UAEXXZ // FUNCTION: SHH360 0x824f25e0
// FUNCTION: SHH 0x104b7460 ?Add@?$TArray@PAUIAudio@@@@QAEHABQAUIAudio@@@Z // FUNCTION: SHH360 0x824f33a0
// FUNCTION: SHH 0x104b75c0 ?Remove@?$TArray@PAUIAudio@@@@QAE_NH@Z // FUNCTION: SHH360 0x824f2d80
// FUNCTION: SHH 0x104b7630 ?FindItem@?$TArray@PAUIAudio@@@@QBE_NABQAUIAudio@@AAH@Z // FUNCTION: SHH360 0x824f1e18
// FUNCTION: SHH 0x104b76a0 ??0?$TArray@PAUGSound@@@@QAE@XZ // FUNCTION: SHH360 0x824f1e70
// FUNCTION: SHH 0x104b7720 ?OnHeapSwitch@?$TArray@PAUGSound@@@@UAEXXZ // FUNCTION: SHH360 0x824f1ec8
// FUNCTION: SHH 0x104b7760 ?OnHeapReset@?$TArray@PAUGSound@@@@UAEXXZ // FUNCTION: SHH360 0x824f26c0
// FUNCTION: SHH 0x104b7820 ?Add@?$TArray@PAUGSound@@@@QAEHABQAUGSound@@@Z // FUNCTION: SHH360 0x824f3480
// FUNCTION: SHH 0x104b7980 ?Remove@?$TArray@PAUGSound@@@@QAE_NH@Z // FUNCTION: SHH360 0x824f2de0
// FUNCTION: SHH 0x104b79f0 ?FindItem@?$TArray@PAUGSound@@@@QBE_NABQAUGSound@@AAH@Z // FUNCTION: SHH360 0x824f1ef0
// FUNCTION: SHH 0x104b7a60 ??_E?$TArray@PAUIAudio@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824f2728
// FUNCTION: SHH 0x104b7aa0 ??_G?$TArray@PAUGSound@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824f2778
// FUNCTION: SHH 0x104b7ae0 ??1?$TArray@PAUGSound@@@@UAE@XZ // FUNCTION: SHH360 0x824f2648
// FUNCTION: SHH 0x104b7bd0 ?At@?$TArray@PAUIAudio@@@@QAEAAPAUIAudio@@H@Z // FUNCTION: SHH360 0x824f1f88
// FUNCTION: SHH 0x104b7cc0 ?Erase@?$TArray@PAUIAudio@@@@QAEXPAPAUIAudio@@0@Z // FUNCTION: SHH360 0x824f27c8
// FUNCTION: SHH 0x104b7da0 ?Expand@?$TArray@PAUIAudio@@@@AAEXH@Z // FUNCTION: SHH360 0x824f2e40
// FUNCTION: SHH 0x104b7e40 ?MoveToNewBuffer@?$TArray@PAUIAudio@@@@AAEXXZ // FUNCTION: SHH360 0x824f2870
// FUNCTION: SHH 0x104b7ef0 ?At@?$TArray@PAUGSound@@@@QAEAAPAUGSound@@H@Z // FUNCTION: SHH360 0x824f2030
// FUNCTION: SHH 0x104b7fe0 ?Erase@?$TArray@PAUGSound@@@@QAEXPAPAUGSound@@0@Z // FUNCTION: SHH360 0x824f2900
// FUNCTION: SHH 0x104b80c0 ?Expand@?$TArray@PAUGSound@@@@AAEXH@Z // FUNCTION: SHH360 0x824f2ee8
// FUNCTION: SHH 0x104b8160 ?MoveToNewBuffer@?$TArray@PAUGSound@@@@AAEXXZ // FUNCTION: SHH360 0x824f29a8
// FUNCTION: SHH 0x104b8210 ?SetAllocLength@?$TArray@PAUIAudio@@@@QAEXH@Z // FUNCTION: SHH360 0x824f2a38
// FUNCTION: SHH 0x104b83c0 ?Allocate@?$TArray@PAUIAudio@@@@CAPAPAUIAudio@@H@Z // FUNCTION: SHH360 0x824f20b8
// FUNCTION: SHH 0x104b8410 ?SetAllocLength@?$TArray@PAUGSound@@@@QAEXH@Z // FUNCTION: SHH360 0x824f2b50
// FUNCTION: SHH 0x104b85c0 ?Allocate@?$TArray@PAUGSound@@@@CAPAPAUGSound@@H@Z // FUNCTION: SHH360 0x824f20e8

template TArray<IAudio*>::TArray();
template TArray<IAudio*>::~TArray();
template void TArray<IAudio*>::OnHeapSwitch();
template void TArray<IAudio*>::OnHeapReset();
template int TArray<IAudio*>::Add(IAudio* const&);
template bool TArray<IAudio*>::Remove(int);
template bool TArray<IAudio*>::FindItem(IAudio* const&, int&)const ;
template TArray<GSound*>::TArray();
template void TArray<GSound*>::OnHeapSwitch();
template void TArray<GSound*>::OnHeapReset();
template int TArray<GSound*>::Add(GSound* const&);
template bool TArray<GSound*>::Remove(int);
template bool TArray<GSound*>::FindItem(GSound* const&, int&)const ;
template TArray<GSound*>::~TArray();
template IAudio*& TArray<IAudio*>::At(int);
template void TArray<IAudio*>::Erase(IAudio**, IAudio**);
template void TArray<IAudio*>::Expand(int);
template void TArray<IAudio*>::MoveToNewBuffer();
template GSound*& TArray<GSound*>::At(int);
template void TArray<GSound*>::Erase(GSound**, GSound**);
template void TArray<GSound*>::Expand(int);
template void TArray<GSound*>::MoveToNewBuffer();
template void TArray<IAudio*>::SetAllocLength(int);
template IAudio** TArray<IAudio*>::Allocate(int);
template void TArray<GSound*>::SetAllocLength(int);
template GSound** TArray<GSound*>::Allocate(int);

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x824f1ce0 ?GetBound@IAudioBound@@QAAAAUTCollisionBound@@XZ
// FUNCTION: SHH360 0x824f1e10 ?Length@?$TArray@PAUIAudio@@@@QBAHXZ
// FUNCTION: SHH360 0x824f1ee8 ?Length@?$TArray@PAUGSound@@@@QBAHXZ
// FUNCTION: SHH360 0x824f1f48 ?IsPtrType@?$type_utils@PAUIAudio@@@@SA_NXZ
// FUNCTION: SHH360 0x824f1f50 ?IsInGlobalHeap@?$type_utils@PAUIAudio@@@@SA_NPBUIAudio@@@Z
// FUNCTION: SHH360 0x824f1f58 ?IsPtrType@?$type_utils@PAUGSound@@@@SA_NXZ
// FUNCTION: SHH360 0x824f1f60 ?IsInGlobalHeap@?$type_utils@PAUGSound@@@@SA_NPBUGSound@@@Z
// FUNCTION: SHH360 0x824f1f68 ?Begin@?$TArray@PAUIAudio@@@@QAAPAPAUIAudio@@XZ
// FUNCTION: SHH360 0x824f1f70 ?End@?$TArray@PAUIAudio@@@@QAAPAPAUIAudio@@XZ
// FUNCTION: SHH360 0x824f2010 ?Begin@?$TArray@PAUGSound@@@@QAAPAPAUGSound@@XZ
// FUNCTION: SHH360 0x824f2018 ?End@?$TArray@PAUGSound@@@@QAAPAPAUGSound@@XZ
// FUNCTION: SHH360 0x824f20e0 ??$DestroyOpt@PAPAUIAudio@@@detail@opt@@YAXPAPAUIAudio@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824f2110 ??$DestroyOpt@PAPAUGSound@@@detail@opt@@YAXPAPAUGSound@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824f2118 ??$UninitializedCopyOpt@PAPAUIAudio@@PAPAU1@@detail@opt@@YAXPAPAUIAudio@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824f2140 ??$UninitializedCopyOpt@PAPAUGSound@@PAPAU1@@detail@opt@@YAXPAPAUGSound@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824f2168 ??$MoveOpt@PAUIAudio@@@detail@opt@@YAXPAPAUIAudio@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824f2188 ??$MoveOpt@PAUGSound@@@detail@opt@@YAXPAPAUGSound@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x824f2208 ??A?$TArray@PAUIAudio@@@@QAAAAPAUIAudio@@H@Z
// FUNCTION: SHH360 0x824f2210 ??A?$TArray@PAUGSound@@@@QAAAAPAUGSound@@H@Z
// FUNCTION: SHH360 0x824f2218 ??$Destroy@PAPAUIAudio@@@opt@@YAXPAPAUIAudio@@0@Z
// FUNCTION: SHH360 0x824f2220 ??$Destroy@PAPAUGSound@@@opt@@YAXPAPAUGSound@@0@Z
// FUNCTION: SHH360 0x824f2228 ??$UninitializedCopy@PAPAUIAudio@@PAPAU1@@opt@@YAXPAPAUIAudio@@00@Z
// FUNCTION: SHH360 0x824f2250 ??$UninitializedCopy@PAPAUGSound@@PAPAU1@@opt@@YAXPAPAUGSound@@00@Z
// FUNCTION: SHH360 0x824f2278 ??$Move@PAPAUIAudio@@PAPAU1@@opt@@YAXPAPAUIAudio@@00@Z
// FUNCTION: SHH360 0x824f2298 ??$Move@PAPAUGSound@@PAPAU1@@opt@@YAXPAPAUGSound@@00@Z
