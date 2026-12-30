#ifndef FXINSTANCEPOOL_X360_H
#define FXINSTANCEPOOL_X360_H

template <class T>
inline void TEffectInstanceFixedPool<T>::Init(int nCount)
{
	Clear();
	m_nCount = nCount;
	if (nCount == 0)
		m_pMasterList = 0;
	else
	{
		m_pMasterList = new T[nCount];
		Reset();
	}
	m_pFreeList = m_pMasterList;
}

template <class T>
inline void TEffectInstanceFixedPool<T>::Clear()
{
	if (m_pMasterList && !Mem_DataIsInGlobalHeap(m_pMasterList))
		delete[] m_pMasterList;

	m_pMasterList = 0;
	m_pFreeList = 0;
	m_nCount = 0;
	m_nActive = 0;
	m_nAllocated = 0;
	m_nFreed = 0;
}

template <class T>
inline int TEffectInstanceFixedPool<T>::GetIndex(T* pItem)
{
	if (pItem)
	{
		ASSERT(((Slong)pItem >= (Slong)m_pMasterList) && ((Slong)pItem < ((Slong)m_pMasterList + (sizeof(T) * m_nCount))));
		return (reinterpret_cast<unsigned int>(pItem) - reinterpret_cast<unsigned int>(m_pMasterList)) / sizeof(T);
	}
	else
		return INVALID_INDEX;
}

template <class T>
inline T* TEffectInstanceFixedPool<T>::GetItem(unsigned short nIndex)
{
	if (nIndex == INVALID_INDEX)
		return 0;
	ASSERT((nIndex >= 0) && (nIndex < m_nCount));
	return m_pMasterList + nIndex;
}

template <class T>
inline T* TEffectInstanceFixedPool<T>::Allocate()
{
	ASSERT((m_nActive >= 0) && (m_nActive <= m_nCount));

	T* pItem = m_pFreeList;
	GetIndex(pItem);

	if (pItem)
	{
		m_pFreeList = GetItem(m_pFreeList->GetNext());
		pItem->SetIndices(INVALID_INDEX, INVALID_INDEX);
		++m_nActive;
		++m_nAllocated;
	}

	return pItem;
}

#endif
