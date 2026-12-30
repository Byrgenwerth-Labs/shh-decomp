#include "FXInstanceManager.h"
#include "FXParticleInstance.h"
#include "FXMeshInstance.h"
#include "StdMem_Track.h"
#include "StdMem_Helper.h"
#include "StdMemory.h"
#include "StdSimple.h"
template <class T>
struct TEffectInstanceFixedPool
{
protected:
	enum { INVALID_INDEX = 0xFFFF };
#ifdef _XBOX
	typedef T TItem;
#else
	struct TDustinIsShit
	{
		T m_instance;
		unsigned short m_prev;
		unsigned short m_next;
		unsigned short Next() const { return m_next; } void SetLinks(unsigned short prev, unsigned short next) { m_prev = prev; m_next = next; }
		TDustinIsShit() : m_prev(INVALID_INDEX), m_next(INVALID_INDEX) {}
		bool Allocated() const { return m_prev == INVALID_INDEX && m_prev == m_next; }
		static void* operator new(unsigned int, TDustinIsShit* pItem) { return pItem; }
		static void operator delete(void*) {}
		static void operator delete(void*, TDustinIsShit*) {}
	};
	typedef TDustinIsShit TItem;
#endif
private:
	TItem* m_pMasterList;
	TItem* m_pFreeList;
	int m_nCount;
	int m_nActive, m_nAllocated, m_nFreed;
public:
#ifdef _XBOX
	T* Free(T* pItem);
#else
	void Free(T* pItem);
protected:
#endif
	TItem* GetItem(unsigned short nIndex);
	int GetIndex(TItem* pItem);
public:
	TEffectInstanceFixedPool(int nCount = 0) : m_pMasterList(0) { Init(nCount); }
	~TEffectInstanceFixedPool() { Clear(); }
	void Init(int nCount);
	void Reset();
	void Clear();
	T* Allocate();
};
#ifdef _XBOX
template <class T>
inline void TEffectInstanceFixedPool<T>::Reset()
{
	ASSERTMSG(m_nCount > 3, TString("TEffectInstanceFixedPool::Reset() - The fixed pool only has %d elements!  Are you CRAZY?!?  Why do you even need a fixed pool?  -DAM", m_nCount));
#else


template <class T>
typename TEffectInstanceFixedPool<T>::TDustinIsShit* TEffectInstanceFixedPool<T>::GetItem(unsigned short nIndex)
{
	if (nIndex == INVALID_INDEX)
		return 0;
	ASSERT((nIndex >= 0) && (nIndex < m_nCount));
	return m_pMasterList + nIndex;
}

template <class T>
inline int TEffectInstanceFixedPool<T>::GetIndex(TDustinIsShit* pItem)
{
	if (pItem)
	{
		ASSERT(((Slong)pItem >= (Slong)m_pMasterList) && ((Slong)pItem < ((Slong)m_pMasterList + (sizeof(TDustinIsShit) * m_nCount))));
		return (reinterpret_cast<unsigned int>(pItem) - reinterpret_cast<unsigned int>(m_pMasterList)) / sizeof(TDustinIsShit);
	}
	else
		return INVALID_INDEX;
}
#endif
#ifdef _XBOX
	T* pItem = m_pMasterList;
	pItem->SetIndices(INVALID_INDEX, 1);
	for (int i = 1; i < m_nCount - 1; ++i)
		pItem[i].SetIndices(static_cast<unsigned short>(i - 1), static_cast<unsigned short>(i + 1));
	pItem[m_nCount - 1].SetIndices(static_cast<unsigned short>(m_nCount - 2), INVALID_INDEX);
	m_nActive = 0;
	m_nAllocated = 0;
	m_nFreed = 0;
}
#include "FXInstancePool_X360.h"
#else
template <class T>
inline void TEffectInstanceFixedPool<T>::Init(int nCount)
{
	Clear();
	m_nCount = nCount;
	if (nCount == 0)
		m_pMasterList = 0;
	else
	{

		m_pMasterList = static_cast<TDustinIsShit*>(__Mem_Allocate(sizeof(TDustinIsShit) * nCount, __alignof(TDustinIsShit), __FILE__, __LINE__));
		MemSet(m_pMasterList, 0, sizeof(TDustinIsShit) * nCount);
		Reset();
	}
	m_pFreeList = m_pMasterList;
}


template <class T>
inline void TEffectInstanceFixedPool<T>::Reset()
{
	ASSERTMSG(m_nCount > 3, TString("TEffectInstanceFixedPool::Reset() - The fixed pool only has %d elements!  Are you CRAZY?!?  Why do you even need a fixed pool?  -DAM", m_nCount));

	TDustinIsShit* pItem = m_pMasterList;
	if (pItem->Allocated()) delete pItem;
	pItem->SetLinks(INVALID_INDEX, 1);
	++pItem;
	for (int i = 1; i < m_nCount - 1; ++i)
	{
		if (pItem->Allocated()) delete pItem;
		pItem->SetLinks(static_cast<unsigned short>(i - 1), static_cast<unsigned short>(i + 1));
		++pItem;
	}
	if (pItem->Allocated()) delete pItem;
	pItem->SetLinks(static_cast<unsigned short>(m_nCount - 2), INVALID_INDEX);
	m_nActive = 0;
	m_nAllocated = 0;
	m_nFreed = 0;
	m_pFreeList = m_pMasterList;
}
#endif
#ifdef _XBOX
template <class T>
inline T* TEffectInstanceFixedPool<T>::Free(T* pItem)
{
	ASSERT(pItem);
	ASSERT(((Slong)pItem >= (Slong)m_pMasterList) && ((Slong)pItem < ((Slong)m_pMasterList + (sizeof(T) * m_nCount))));

	T* pPrev = GetItem(pItem->GetPrev());
	T* pNext = GetItem(pItem->GetNext());

	if (pPrev)
		pPrev->SetIndices(pPrev->GetPrev(), pItem->GetNext());

	if (pNext)
		pNext->SetIndices(pItem->GetPrev(), pNext->GetNext());

	pItem->SetIndices(INVALID_INDEX, static_cast<unsigned short>(GetIndex(m_pFreeList)));
	pItem->Reset(TMatrix4());
	m_pFreeList = pItem;
	--m_nActive;
	++m_nFreed;

	return pNext;
}
#endif





#ifndef _XBOX
template <class T>
inline T* TEffectInstanceFixedPool<T>::Allocate()
{
	ASSERT((m_nActive >= 0) && (m_nActive <= m_nCount));

	TDustinIsShit* pItem = m_pFreeList;
	if (m_pFreeList)
	{

		m_pFreeList = GetItem(m_pFreeList->Next());
		++m_nActive;
		++m_nAllocated;
		pItem = new (pItem) TDustinIsShit;
		return &pItem->m_instance;
	}
	return 0;
}





template <class T>
inline void TEffectInstanceFixedPool<T>::Free(T* pItem)
{
	ASSERT(pItem);
	ASSERT(((Slong)pItem >= (Slong)m_pMasterList) && ((Slong)pItem < ((Slong)m_pMasterList + (sizeof(TDustinIsShit) * m_nCount))));

	TDustinIsShit* pToDelete = reinterpret_cast<TDustinIsShit*>(pItem);

	ASSERT(pToDelete->Allocated());
	delete pToDelete;
	pToDelete->SetLinks(INVALID_INDEX, static_cast<unsigned short>(GetIndex(m_pFreeList)));


	m_pFreeList = pToDelete;
	--m_nActive;
	++m_nFreed;
}
#endif
struct TEffectsInstanceListData
{
	TEffectsInstanceListData();
	~TEffectsInstanceListData();
	void Reset();
	void SetParticleInstanceSize(unsigned int nSize) { m_aParticleInstList.Init(nSize); }
	void SetMeshInstanceSize(unsigned int nSize) { m_aMeshInstList.Init(nSize); }
	TFXInstance* AllocInstance(TResource<TFXTemplate>& pTemplate);
#ifdef _XBOX
	TFXInstance* FreeInstance(TFXInstance* pFree);
#else
	void FreeInstance(TFXInstance* pFree);
#endif
	int GetInstancePeak(TFXType aInstanceType) { return m_nInstancePeak[aInstanceType]; }
	int GetInstanceActive(TFXType aInstanceType) { return m_nInstanceActive[aInstanceType]; }
	TEffectInstanceFixedPool<TFXParticleInstance> m_aParticleInstList;
	TEffectInstanceFixedPool<TFXMeshInstance> m_aMeshInstList;
private:
	int m_nInstanceActive[FXTOTAL];
	int m_nInstancePeak[FXTOTAL];
};
inline void TEffectsInstanceListData::Reset()
{
#ifndef _XBOX
	for (int i = 0, count = FXTOTAL; i < count; ++i)
	{
		m_nInstanceActive[i] = 0;
		m_nInstancePeak[i] = 0;
	}
#endif
	m_aMeshInstList.Reset();
	m_aParticleInstList.Reset();
}
#ifdef _XBOX

inline TFXInstance* TEffectsInstanceListData::AllocInstance(TResource<TFXTemplate>& pTemplate)
{
	ASSERTMSG(pTemplate.IsPtrValid(), TString("TEffectsInstanceListData::AllocInstance() - Invalid template passed in!  This should NEVER occur."));

	TFXInstance* pOut;
	TFXType fxType = pTemplate->GetType();
	switch (fxType)
	{
	case FXPARTICLE:
		pOut = m_aParticleInstList.Allocate();
		if (pOut)
			static_cast<TFXParticleInstance*>(pOut)->ClearEmitter();
		if (!pOut)
			Warning(WARNING_FXArt, "Particle instance limit reached! Tell MarkB the where and how this happened.");
		break;
	case FXMESH:
		pOut = m_aMeshInstList.Allocate();
		if (!pOut)
			Warning(WARNING_FXArt, "Mesh instance limit reached! Tell MarkB the where and how this happened.");
		break;
	case FXSTRIP:
		{
		}
	default:
		pOut = 0;
		break;
	}
	if (pOut)
	{
		++m_nInstanceActive[fxType];
		if (m_nInstanceActive[fxType] > m_nInstancePeak[fxType])
			m_nInstancePeak[fxType] = m_nInstanceActive[fxType];
	}
	return pOut;
}
#else



inline TFXInstance* TEffectsInstanceListData::AllocInstance(TResource<TFXTemplate>& pTemplate)
{

	ASSERTMSG(pTemplate.IsPtrValid(), TString("TEffectsInstanceListData::AllocInstance() - Invalid template passed in!  This should NEVER occur."));
	TFXInstance* pOut;
	TFXType fxType = pTemplate->GetType();
	switch (fxType)
	{
	case FXPARTICLE:
		pOut = m_aParticleInstList.Allocate();
		if (pOut) static_cast<TFXParticleInstance*>(pOut)->ClearEmitter();
		if (!pOut) Warning(WARNING_FXArt, "Particle instance limit reached! Tell MarkB the where and how this happened.");
#endif
#ifdef _XBOX
inline TFXInstance* TEffectsInstanceListData::FreeInstance(TFXInstance* pFree) // FUNCTION: SHH360 0x828357b8
{
	ASSERTMSG(pFree, TString("TFXEffectsInstanceManager::FreeInstance() - No instance to delete!"));
	TFXInstance* pNext;
	TFXType type = pFree->GetType();
	switch (type)
	{
	case FXPARTICLE:
		pNext = m_aParticleInstList.Free(static_cast<TFXParticleInstance*>(pFree));
		break;
	case FXMESH:
		pNext = m_aMeshInstList.Free(static_cast<TFXMeshInstance*>(pFree));
		break;
	case FXSTRIP: delete pFree;
	default:
		pNext = 0;
		break;
	}
	--m_nInstanceActive[type];
	return pNext;
}
#else
		break;
	case FXMESH:
		pOut = m_aMeshInstList.Allocate();
		if (!pOut) Warning(WARNING_FXArt, "Mesh instance limit reached! Tell MarkB the where and how this happened.");
		break;
	case FXSTRIP: {}
	default:
		pOut = 0;
		break;
	}
	if (pOut)
	{
		++m_nInstanceActive[fxType];
		if (m_nInstanceActive[fxType] > m_nInstancePeak[fxType])
			m_nInstancePeak[fxType] = m_nInstanceActive[fxType];
	}
	return pOut;
}
inline void TEffectsInstanceListData::FreeInstance(TFXInstance* pFree)
{
	ASSERTMSG(pFree, TString("TFXEffectsInstanceManager::FreeInstance() - No instance to delete!"));
	TFXType type = pFree->GetType();
	switch (type)
	{
	case FXPARTICLE:
		m_aParticleInstList.Free(static_cast<TFXParticleInstance*>(pFree));
		break;
	case FXMESH:
		m_aMeshInstList.Free(static_cast<TFXMeshInstance*>(pFree));
		break;
	case FXSTRIP:
		delete pFree;
		break;
	}
	--m_nInstanceActive[type];
}
#endif

inline TEffectsInstanceListData::TEffectsInstanceListData()
{
	for (int i = 0, count = FXTOTAL; i < count; ++i)
	{
		m_nInstanceActive[i] = 0;
		m_nInstancePeak[i] = 0;
	}
}

inline TEffectsInstanceListData::~TEffectsInstanceListData()
{
	m_aParticleInstList.Clear();
	m_aMeshInstList.Clear();
}

typedef TPersistentData<TEffectsInstanceListData> TEffectsInstanceData;

void TFXEffectsInstanceManager::Init() // FUNCTION: SHH 0x10ffacc0 // FUNCTION: SHH360 0x82835c48
{
	TEffectsInstanceData::Init();
}

void TFXEffectsInstanceManager::Deinit() // FUNCTION: SHH 0x10ffacd0 // FUNCTION: SHH360 0x82835c50
{
	TEffectsInstanceData::Deinit();
}

void TFXEffectsInstanceManager::Reset() // FUNCTION: SHH 0x10fface0 // FUNCTION: SHH360 0x828358c0
{
	TEffectsInstanceData::Get().Reset();
}

void TFXEffectsInstanceManager::InitParticleInstancePool(unsigned int nSize) // FUNCTION: SHH 0x10ffad20 // FUNCTION: SHH360 0x82835918
{
	TEffectsInstanceData::Get().SetParticleInstanceSize(nSize);
}

void TFXEffectsInstanceManager::InitMeshInstancePool(unsigned int nSize) // FUNCTION: SHH 0x10ffad60 // FUNCTION: SHH360 0x82835978
{
	TEffectsInstanceData::Get().SetMeshInstanceSize(nSize);
}

int TFXEffectsInstanceManager::GetInstancePeak(int aInstanceType) // FUNCTION: SHH 0x10ffada0 // FUNCTION: SHH360 0x82834fa8
{
	return TEffectsInstanceData::FastGet().GetInstancePeak(static_cast<TFXType>(aInstanceType));
}

int TFXEffectsInstanceManager::GetInstanceActive(int aInstanceType) // FUNCTION: SHH 0x10ffadd0 // FUNCTION: SHH360 0x82834fc0
{
	return TEffectsInstanceData::FastGet().GetInstanceActive(static_cast<TFXType>(aInstanceType));
}

TFXInstance* TFXEffectsInstanceManager::AllocDynamicInstance(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x10ffae00 // Recover the inline frame for persistent-data and allocation dispatch. // FUNCTION: SHH360 0x828359d8
{
	return TEffectsInstanceData::FastGet().AllocInstance(pTemplate);
}
#ifndef _XBOX
void TFXEffectsInstanceManager::FreeDynamicInstance(TFXInstance* pInstance) // FUNCTION: SHH 0x10ffae20
{
	TEffectsInstanceData::FastGet().FreeInstance(pInstance);
}

template <class T>
inline void TEffectInstanceFixedPool<T>::Clear()
{
	if (m_pMasterList)
	{
		Reset();
		if (!Mem_DataIsInGlobalHeap(m_pMasterList))
			Mem_Free(m_pMasterList);
	}
	m_pMasterList = 0;
	m_pFreeList = 0;
	m_nCount = 0;
	m_nActive = 0;
	m_nAllocated = 0;
	m_nFreed = 0;
}
#else
TFXInstance* TFXEffectsInstanceManager::FreeDynamicInstance(TFXInstance* pInstance) // FUNCTION: SHH360 0x828359e8
{
	return TEffectsInstanceData::FastGet().FreeInstance(pInstance);
}
#endif

// FUNCTION: SHH 0x10ffaea0 ?Reset@TEffectsInstanceListData@@QAEXXZ // FUNCTION: SHH360 0x82834f70
// FUNCTION: SHH 0x10ffaf20 ?AllocInstance@TEffectsInstanceListData@@QAEPAUTFXInstance@@AAU?$TResource@UTFXTemplate@@@@@Z // FUNCTION: SHH360 0x828355d0
// FUNCTION: SHH 0x10ffb240 ?FreeInstance@TEffectsInstanceListData@@QAEXPAUTFXInstance@@@Z
// FUNCTION: SHH 0x10ffb400 ?Init@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEXH@Z // FUNCTION: SHH360 0x82834fe0
// FUNCTION: SHH 0x10ffb4a0 ?Reset@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEXXZ // FUNCTION: SHH360 0x82834828
// FUNCTION: SHH 0x10ffb850 ?Clear@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEXXZ // FUNCTION: SHH360 0x82834958
// FUNCTION: SHH 0x10ffb8f0 ?Allocate@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEPAUTFXParticleInstance@@XZ // STUB: SHH360 0x828350b8
// FUNCTION: SHH 0x10ffba60 ?Free@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEXPAUTFXParticleInstance@@@Z
// FUNCTION: SHH 0x10ffbc30 ?Init@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEXH@Z // FUNCTION: SHH360 0x82835288
// FUNCTION: SHH 0x10ffbcd0 ?Reset@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEXXZ // FUNCTION: SHH360 0x828349f8
// FUNCTION: SHH 0x10ffc080 ?Clear@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEXXZ // FUNCTION: SHH360 0x82834b28
// FUNCTION: SHH 0x10ffc120 ?Allocate@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEPAUTFXMeshInstance@@XZ // STUB: SHH360 0x82835360
// FUNCTION: SHH 0x10ffc290 ?Free@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEXPAUTFXMeshInstance@@@Z
// FUNCTION: SHH 0x10ffc460 ?Init@?$TPersistentData@UTEffectsInstanceListData@@@@SA_NXZ // FUNCTION: SHH360 0x82835b30
// FUNCTION: SHH 0x10ffc540 ??0TEffectsInstanceListData@@QAE@XZ // FUNCTION: SHH360 0x82835ac0
// FUNCTION: SHH 0x10ffc620 ??1?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAE@XZ // FUNCTION: SHH360 0x82834fd8
// FUNCTION: SHH 0x10ffc640 ?Deinit@?$TPersistentData@UTEffectsInstanceListData@@@@SA_NXZ // STUB: SHH360 0x82835bc8
// FUNCTION: SHH 0x10ffc6d0 ??1TEffectsInstanceListData@@QAE@XZ // FUNCTION: SHH360 0x82835570
// FUNCTION: SHH 0x10ffc750 ??1?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAE@XZ // FUNCTION: SHH360 0x82835280
// FUNCTION: SHH 0x10ffc770 ?GetItem@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@IAEPAUTDustinIsShit@1@G@Z
// FUNCTION: SHH 0x10ffc7f0 ?GetIndex@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@IAEHPAUTDustinIsShit@1@@Z
// FUNCTION: SHH 0x10ffc880 ?GetItem@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@IAEPAUTDustinIsShit@1@G@Z
// FUNCTION: SHH 0x10ffc900 ?GetIndex@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@IAEHPAUTDustinIsShit@1@@Z
// FUNCTION: SHH 0x10ffc990 ??3TDustinIsShit@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@SAXPAXPAU01@@Z
// FUNCTION: SHH 0x10ffc9a0 ??3TDustinIsShit@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@SAXPAXPAU01@@Z

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82834808 ?GetInstancePeak@TEffectsInstanceListData@@QAAHW4TFXType@@@Z
// FUNCTION: SHH360 0x82834818 ?GetInstanceActive@TEffectsInstanceListData@@QAAHW4TFXType@@@Z
// FUNCTION: SHH360 0x82834bc8 ?FastGet@?$TPersistentData@UTEffectsInstanceListData@@@@SAAAUTEffectsInstanceListData@@XZ
// FUNCTION: SHH360 0x82834f28 ?Get_@?$TPersistentData@UTEffectsInstanceListData@@@@SAAAUTEffectsInstanceListData@@PBDH@Z
// FUNCTION: SHH360 0x82835528 ?Get@?$TPersistentData@UTEffectsInstanceListData@@@@SAAAUTEffectsInstanceListData@@XZ
// FUNCTION: SHH360 0x828355c0 ?SetParticleInstanceSize@TEffectsInstanceListData@@QAAXI@Z
// FUNCTION: SHH360 0x828355c8 ?SetMeshInstanceSize@TEffectsInstanceListData@@QAAXI@Z
// FUNCTION: SHH360 0x828359f8 ??0?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAA@H@Z
// FUNCTION: SHH360 0x82835a30 ??0?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAA@H@Z
// FUNCTION: SHH360 0x82835a68 ??_GTEffectsInstanceListData@@QAAPAXI@Z
// FUNCTION: SHH360 0x82834bd8 ??_ETFXParticleInstance@@UAAPAXI@Z
// FUNCTION: SHH360 0x82834c78 ??_ETFXMeshInstance@@UAAPAXI@Z
// GetIndex and GetItem assert on lines 98 and 111 of the prototype unit, inside the PC pool implementation.
// STUB: SHH360 0x82834d18 ?GetIndex@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAAHPAUTFXParticleInstance@@@Z
// STUB: SHH360 0x82834da8 ?GetItem@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAAPAUTFXParticleInstance@@G@Z
// STUB: SHH360 0x82834e20 ?GetIndex@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAAHPAUTFXMeshInstance@@@Z
// STUB: SHH360 0x82834eb0 ?GetItem@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAAPAUTFXMeshInstance@@G@Z
// FUNCTION: SHH360 0x82835178 ?Free@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAAPAUTFXParticleInstance@@PAU2@@Z
// FUNCTION: SHH360 0x82835420 ?Free@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAAPAUTFXMeshInstance@@PAU2@@Z
