#include "../../StdAudioArray.h"
#include "../../StdAudioCue.h"
#include "../../StdAudioCurve.h"
#include "StdAudioMemory.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../../StdAudioFilter.h"
using namespace StdAudio;

namespace
{
// The audio heap allocates raw storage. Its arrays construct every reserved element.
const bool CONSTRUCT_ARRAY_ELEMENTS = true;
}




template <class T>
const T& StdAudioArray<T>::operator[](unsigned int i) const
{
	return m_pData[i];
}











template <class T>
T& StdAudioArray<T>::operator[](unsigned int i)
{
	return m_pData[i];
}











template <class T>
T StdAudioArray<T>::At(unsigned int i)
{
	return m_pData[i];
}
template <class T>
T* StdAudioArray<T>::Begin() const
{
	return m_pData;
}
template <class T>
T* StdAudioArray<T>::End() const
{
	return m_pData + m_nActualLength;
}
template <class T>
T* StdAudioArray<T>::Begin()
{
	return m_pData;
}
template <class T>
T* StdAudioArray<T>::End()
{
	return m_pData + m_nActualLength;
}
template <class T>
bool StdAudioArray<T>::Contains(T itemToCheck)
{
	if (!m_pData)
		return false;

	for (T* pCurrent = m_pData + m_nActualLength - 1; pCurrent >= m_pData; --pCurrent)
	{
		if (itemToCheck == *pCurrent)
			return true;
	}
	return false;
}

template <class T>
unsigned int StdAudioArray<T>::Length() const
{
	return m_nActualLength;
}
template <class T>
void StdAudioArray<T>::Add(T itemToInsert)
{
	Reserve(m_nActualLength + 1);
	m_pData[m_nActualLength++] = itemToInsert;
}
template <class T> T* StdAudioArray<T>::Insert(T* where, const T& value)
{
	Reserve(m_nActualLength + 1);
	// NOTE: Retail begins the shift one element beyond the old end.
	T* pEnd = m_pData + m_nActualLength + 1;
	T* pCurrent = pEnd;
	while (pCurrent > where)
	{
		*pCurrent = *(pCurrent - 1);
		--pCurrent;
	}

	*where = value;
	++m_nActualLength;
	return where;
}







template <class T>
void StdAudioArray<T>::Erase(T* first, T* last)
{
	unsigned int nTotalErasures = last - first;
	T* pEnd = m_pData + m_nActualLength;







	while (last < pEnd)
		*first++ = *last++;

	m_nActualLength -= nTotalErasures;
}



template <class T>
bool StdAudioArray<T>::RemoveItem(T itemToRemove)
{

	if (!m_nActualLength)
		return false;


	for (T* pCurrent = m_pData + m_nActualLength - 1; pCurrent >= m_pData; --pCurrent)
	{
		if (itemToRemove == *pCurrent)
		{
			Erase(pCurrent, pCurrent + 1);
			return true;
		}
	}

	return false;
}
template <class T>
void StdAudioArray<T>::QuickSort()
{
	if (m_nActualLength)
		QuickSort_Recurse(0, m_nActualLength - 1);
}
template <class T>
void StdAudioArray<T>::QuickSort_Recurse(unsigned int start, unsigned int end)
{
	if (start < end)
	{
		T pivotvalue = m_pData[(start + end) / 2];
		unsigned int left = start - 1;
		unsigned int right = end + 1;
		for (;;)
		{
			while (m_pData[--right] > pivotvalue) {}

			while (m_pData[++left] < pivotvalue) {}

			if (left >= right)
				break;

			T temp = m_pData[right];
			m_pData[right] = m_pData[left];
			m_pData[left] = temp;
		}

		int pivot = right;
		QuickSort_Recurse(start, pivot);
		QuickSort_Recurse(pivot + 1, end);
	}
}
template <class T>
void StdAudioArray<T>::Clear()
{
	Destroy();

	m_nActualLength = 0;
}
template <class T>
void StdAudioArray<T>::Reserve(unsigned int nNewSize)
{
	if (nNewSize > m_nAllocatedLength)
	{


		unsigned int nNewBufferSize = (nNewSize * 3 / 2 + 7) & ~7u;


		char* pNewBuffer = static_cast<char*>(StdAudioMemory::Malloc(nNewBufferSize * sizeof(T)));

		if (CONSTRUCT_ARRAY_ELEMENTS)
		{
			T* pCurrent = reinterpret_cast<T*>(pNewBuffer);
			for (unsigned int t = 0; t < nNewBufferSize; ++t)
				new (pCurrent++) T;
		}















		T* pNewData = reinterpret_cast<T*>(pNewBuffer);
		for (unsigned int t = 0; t < m_nActualLength; ++t)
			pNewData[t] = m_pData[t];

		Destroy();


		m_nAllocatedLength = nNewBufferSize;
		m_pData = pNewData;
	}
}
template <class T>
void StdAudioArray<T>::Destroy()
{
	if (m_pData)
	{
		if (CONSTRUCT_ARRAY_ELEMENTS)
		{
			unsigned int t = m_nAllocatedLength;
			while (t)
			{
				--t;
				T& objectToDestroy = m_pData[t];
				objectToDestroy.~T();
			}
		}

		StdAudioMemory::Free(m_pData);

		m_pData = 0;
		m_nAllocatedLength = 0;
	}
}
template <class T>
void StdAudioArray<T>::ToTArray(TArray<T>& otherArray)
{

	otherArray.Clear();

	for (unsigned int t = 0; t < m_nActualLength; ++t)
		otherArray.Add(m_pData[t]);
}
template <class T>
void StdAudioArray<T>::FromTArray(TArray<T>& otherArray)
{
	unsigned int nNewLength = otherArray.Length();
	Reserve(nNewLength);
	m_nActualLength = nNewLength;

	for (unsigned int t = 0; t < m_nActualLength; ++t)
		m_pData[t] = otherArray[t];
}

template int StdAudioArray<int>::At(unsigned int);
template int* StdAudioArray<int>::Begin();
template int* StdAudioArray<int>::Begin() const;
template int* StdAudioArray<int>::End();
template int* StdAudioArray<int>::End() const;
template bool StdAudioArray<int>::Contains(int);
template unsigned int StdAudioArray<int>::Length() const;
template void StdAudioArray<int>::Add(int);
template void StdAudioArray<int>::Erase(int*, int*);
template bool StdAudioArray<int>::RemoveItem(int);
template void StdAudioArray<int>::QuickSort();
template void StdAudioArray<int>::Clear();
template void StdAudioArray<int>::Reserve(unsigned int);
template void StdAudioArray<int>::ToTArray(TArray<int>&);
template void StdAudioArray<int>::FromTArray(TArray<int>&);
template void StdAudioArray<int>::Destroy();
template void StdAudioArray<int>::QuickSort_Recurse(unsigned int, unsigned int);
template StdAudioCurvePoint* StdAudioArray<StdAudioCurvePoint>::Begin();
template unsigned int StdAudioArray<StdAudioCurvePoint>::Length() const;
template void StdAudioArray<StdAudioCurvePoint>::Add(StdAudioCurvePoint);
template StdAudioCurvePoint* StdAudioArray<StdAudioCurvePoint>::Insert(StdAudioCurvePoint*, const StdAudioCurvePoint&);
template void StdAudioArray<StdAudioCurvePoint>::Clear();
template void StdAudioArray<StdAudioCurvePoint>::Reserve(unsigned int);
template void StdAudioArray<StdAudioCurvePoint>::Destroy();
template unsigned int StdAudioArray<StdAudioItem*>::Length() const;
template void StdAudioArray<StdAudioItem*>::Add(StdAudioItem*);
template void StdAudioArray<StdAudioItem*>::Clear();
template void StdAudioArray<StdAudioItem*>::Reserve(unsigned int);
template void StdAudioArray<StdAudioItem*>::Destroy();
template unsigned int StdAudioArray<TString>::Length() const;
template void StdAudioArray<TString>::Add(TString);
template void StdAudioArray<TString>::Reserve(unsigned int);
template void StdAudioArray<TString>::Destroy();
template void StdAudioArray<StdAudioCue*>::Add(StdAudioCue*);
template void StdAudioArray<StdAudioCue*>::Destroy();
template void StdAudioArray<StdAudioCue*>::Reserve(unsigned int);
template int& StdAudioArray<int>::operator[](unsigned int);
template const int& StdAudioArray<int>::operator[](unsigned int) const;
template StdAudioCurvePoint& StdAudioArray<StdAudioCurvePoint>::operator[](unsigned int);
template const StdAudioCurvePoint& StdAudioArray<StdAudioCurvePoint>::operator[](unsigned int) const;
template StdAudioItem*& StdAudioArray<StdAudioItem*>::operator[](unsigned int);
template TString& StdAudioArray<TString>::operator[](unsigned int);
template const TString& StdAudioArray<TString>::operator[](unsigned int) const;
template void StdAudioArray<StdAudioCurvePoint>::ToTArray(TArray<StdAudioCurvePoint>&);
template void StdAudioArray<StdAudioCurvePoint>::FromTArray(TArray<StdAudioCurvePoint>&);
template void StdAudioArray<StdAudioItem*>::ToTArray(TArray<StdAudioItem*>&);
template void StdAudioArray<StdAudioItem*>::FromTArray(TArray<StdAudioItem*>&);
template void StdAudioArray<StdAudioCue*>::ToTArray(TArray<StdAudioCue*>&);
template void StdAudioArray<StdAudioCue*>::FromTArray(TArray<StdAudioCue*>&);
template void TArray<StdAudioCurvePoint>::Erase(StdAudioCurvePoint*, StdAudioCurvePoint*);
template void TArray<StdAudioItem*>::Erase(StdAudioItem**, StdAudioItem**);
template void TArray<StdAudioCue*>::Erase(StdAudioCue**, StdAudioCue**);

// FUNCTION: SHH 0x10c1dbb0 ??A?$StdAudioArray@H@StdAudio@@QAEAAHI@Z // FUNCTION: SHH360 0x82baabd0
// FUNCTION: SHH 0x10c1dbd0 ??A?$StdAudioArray@H@StdAudio@@QBEABHI@Z // FUNCTION: SHH360 0x82baabe0
// FUNCTION: SHH 0x10c1dbf0 ?At@?$StdAudioArray@H@StdAudio@@QAEHI@Z // FUNCTION: SHH360 0x82baabf0
// FUNCTION: SHH 0x10c1dc10 ?Begin@?$StdAudioArray@H@StdAudio@@QAEPAHXZ // FUNCTION: SHH360 0x82baac00
// FUNCTION: SHH 0x10c1dc30 ?Begin@?$StdAudioArray@H@StdAudio@@QBEPAHXZ // FUNCTION: SHH360 0x82baac08
// FUNCTION: SHH 0x10c1dc50 ?End@?$StdAudioArray@H@StdAudio@@QAEPAHXZ // FUNCTION: SHH360 0x82baac10
// FUNCTION: SHH 0x10c1dc70 ?End@?$StdAudioArray@H@StdAudio@@QBEPAHXZ // FUNCTION: SHH360 0x82baac28
// FUNCTION: SHH 0x10c1dc90 ?Contains@?$StdAudioArray@H@StdAudio@@QAE_NH@Z // FUNCTION: SHH360 0x82baac40
// FUNCTION: SHH 0x10c1dd00 ?Length@?$StdAudioArray@H@StdAudio@@QBEIXZ // FUNCTION: SHH360 0x82baac90
// FUNCTION: SHH 0x10c1dd20 ?Add@?$StdAudioArray@H@StdAudio@@QAEXH@Z // FUNCTION: SHH360 0x82babce8
// FUNCTION: SHH 0x10c1dd70 ?Erase@?$StdAudioArray@H@StdAudio@@QAEXPAH0@Z // FUNCTION: SHH360 0x82baac98
// FUNCTION: SHH 0x10c1ddf0 ?RemoveItem@?$StdAudioArray@H@StdAudio@@QAE_NH@Z // FUNCTION: SHH360 0x82baace0
// FUNCTION: SHH 0x10c1de80 ?QuickSort@?$StdAudioArray@H@StdAudio@@QAEXXZ // FUNCTION: SHH360 0x82bab528
// FUNCTION: SHH 0x10c1dec0 ?Clear@?$StdAudioArray@H@StdAudio@@QAEXXZ // FUNCTION: SHH360 0x82bab548
// FUNCTION: SHH 0x10c1def0 ?Reserve@?$StdAudioArray@H@StdAudio@@QAEXI@Z // FUNCTION: SHH360 0x82bab598
// FUNCTION: SHH 0x10c1e000 ?ToTArray@?$StdAudioArray@H@StdAudio@@QAEXAAU?$TArray@H@@@Z // FUNCTION: SHH360 0x82bace38
// FUNCTION: SHH 0x10c1e060 ?FromTArray@?$StdAudioArray@H@StdAudio@@QAEXAAU?$TArray@H@@@Z // FUNCTION: SHH360 0x82babd48
// FUNCTION: SHH 0x10c1e0f0 ?Destroy@?$StdAudioArray@H@StdAudio@@IAEXXZ // FUNCTION: SHH360 0x82baad70
// FUNCTION: SHH 0x10c1e170 ?QuickSort_Recurse@?$StdAudioArray@H@StdAudio@@IAEXII@Z // FUNCTION: SHH360 0x82baadb8
// FUNCTION: SHH 0x10c1e290 ??A?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@QAEAAUStdAudioCurvePoint@1@I@Z // FUNCTION: SHH360 0x82baae78
// FUNCTION: SHH 0x10c1e2b0 ??A?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@QBEABUStdAudioCurvePoint@1@I@Z // FUNCTION: SHH360 0x82baae88
// FUNCTION: SHH 0x10c1e2d0 ?Begin@?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@QAEPAUStdAudioCurvePoint@2@XZ // FUNCTION: SHH360 0x82baae98
// FUNCTION: SHH 0x10c1e2f0 ?Length@?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@QBEIXZ // FUNCTION: SHH360 0x82baaea0
// FUNCTION: SHH 0x10c1e310 ?Add@?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@QAEXUStdAudioCurvePoint@2@@Z // FUNCTION: SHH360 0x82babe10
// FUNCTION: SHH 0x10c1e3d0 ?Insert@?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@QAEPAUStdAudioCurvePoint@2@PAU32@ABU32@@Z // FUNCTION: SHH360 0x82babe88
// FUNCTION: SHH 0x10c1e4b0 ?Clear@?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@QAEXXZ // FUNCTION: SHH360 0x82bab638
// FUNCTION: SHH 0x10c1e4e0 ?Reserve@?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@QAEXI@Z // FUNCTION: SHH360 0x82bab670
// FUNCTION: SHH 0x10c1e680 ?ToTArray@?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@QAEXAAU?$TArray@UStdAudioCurvePoint@StdAudio@@@@@Z // FUNCTION: SHH360 0x82bad098
// FUNCTION: SHH 0x10c1e6e0 ?FromTArray@?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@QAEXAAU?$TArray@UStdAudioCurvePoint@StdAudio@@@@@Z // FUNCTION: SHH360 0x82babfd8
// FUNCTION: SHH 0x10c1e7a0 ?Destroy@?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@IAEXXZ // FUNCTION: SHH360 0x82baaea8
// FUNCTION: SHH 0x10c1e840 ??A?$StdAudioArray@PAUStdAudioItem@StdAudio@@@StdAudio@@QAEAAPAUStdAudioItem@1@I@Z // FUNCTION: SHH360 0x82baaf20
// FUNCTION: SHH 0x10c1e860 ?Length@?$StdAudioArray@PAUStdAudioItem@StdAudio@@@StdAudio@@QBEIXZ // FUNCTION: SHH360 0x82baaf30
// FUNCTION: SHH 0x10c1e880 ?Add@?$StdAudioArray@PAUStdAudioItem@StdAudio@@@StdAudio@@QAEXPAUStdAudioItem@2@@Z // FUNCTION: SHH360 0x82bac0b8
// FUNCTION: SHH 0x10c1e8d0 ?Clear@?$StdAudioArray@PAUStdAudioItem@StdAudio@@@StdAudio@@QAEXXZ // FUNCTION: SHH360 0x82bab748
// FUNCTION: SHH 0x10c1e900 ?Reserve@?$StdAudioArray@PAUStdAudioItem@StdAudio@@@StdAudio@@QAEXI@Z // FUNCTION: SHH360 0x82bab798
// FUNCTION: SHH 0x10c1ea10 ?ToTArray@?$StdAudioArray@PAUStdAudioItem@StdAudio@@@StdAudio@@QAEXAAU?$TArray@PAUStdAudioItem@StdAudio@@@@@Z // FUNCTION: SHH360 0x82bacea8
// FUNCTION: SHH 0x10c1ea70 ?FromTArray@?$StdAudioArray@PAUStdAudioItem@StdAudio@@@StdAudio@@QAEXAAU?$TArray@PAUStdAudioItem@StdAudio@@@@@Z // FUNCTION: SHH360 0x82bac118
// FUNCTION: SHH 0x10c1eb00 ?Destroy@?$StdAudioArray@PAUStdAudioItem@StdAudio@@@StdAudio@@IAEXXZ // FUNCTION: SHH360 0x82baaf38
// FUNCTION: SHH 0x10c1eb80 ??A?$StdAudioArray@UTString@@@StdAudio@@QAEAAUTString@@I@Z // FUNCTION: SHH360 0x82baaf80
// FUNCTION: SHH 0x10c1eba0 ??A?$StdAudioArray@UTString@@@StdAudio@@QBEABUTString@@I@Z // FUNCTION: SHH360 0x82baaf90
// FUNCTION: SHH 0x10c1ebc0 ?Length@?$StdAudioArray@UTString@@@StdAudio@@QBEIXZ // FUNCTION: SHH360 0x82baafa0
// FUNCTION: SHH 0x10c1ebe0 ?Add@?$StdAudioArray@UTString@@@StdAudio@@QAEXUTString@@@Z // FUNCTION: SHH360 0x82bac898
// FUNCTION: SHH 0x10c1ec90 ?Reserve@?$StdAudioArray@UTString@@@StdAudio@@QAEXI@Z // FUNCTION: SHH360 0x82bac1e0
// FUNCTION: SHH 0x10c1ee00 ?Destroy@?$StdAudioArray@UTString@@@StdAudio@@IAEXXZ // FUNCTION: SHH360 0x82bab838
// FUNCTION: SHH 0x10c1eeb0 ?Add@?$StdAudioArray@PAUStdAudioCue@StdAudio@@@StdAudio@@QAEXPAUStdAudioCue@2@@Z // FUNCTION: SHH360 0x82bab8a0
// FUNCTION: SHH 0x10c1ef00 ?ToTArray@?$StdAudioArray@PAUStdAudioCue@StdAudio@@@StdAudio@@QAEXAAU?$TArray@PAUStdAudioCue@StdAudio@@@@@Z // FUNCTION: SHH360 0x82bacf18
// FUNCTION: SHH 0x10c1ef60 ?FromTArray@?$StdAudioArray@PAUStdAudioCue@StdAudio@@@StdAudio@@QAEXAAU?$TArray@PAUStdAudioCue@StdAudio@@@@@Z // FUNCTION: SHH360 0x82bac2e0
// FUNCTION: SHH 0x10c1eff0 ?Destroy@?$StdAudioArray@PAUStdAudioCue@StdAudio@@@StdAudio@@IAEXXZ // FUNCTION: SHH360 0x82baafa8
// FUNCTION: SHH 0x10c1f070 ?Clear@?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAEXXZ // FUNCTION: SHH360 0x82bac3a8
// FUNCTION: SHH 0x10c1f130 ?Add@?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAEHABUStdAudioCurvePoint@StdAudio@@@Z // FUNCTION: SHH360 0x82bacf88
// FUNCTION: SHH 0x10c1f360 ?Clear@?$TArray@PAUStdAudioItem@StdAudio@@@@QAEXXZ // FUNCTION: SHH360 0x82bac430
// FUNCTION: SHH 0x10c1f3e0 ?Add@?$TArray@PAUStdAudioItem@StdAudio@@@@QAEHABQAUStdAudioItem@StdAudio@@@Z // FUNCTION: SHH360 0x82bacbd0
// FUNCTION: SHH 0x10c1f540 ?Reserve@?$StdAudioArray@PAUStdAudioCue@StdAudio@@@StdAudio@@QAEXI@Z // FUNCTION: SHH360 0x82bab040
// FUNCTION: SHH 0x10c1f650 ?Clear@?$TArray@PAUStdAudioCue@StdAudio@@@@QAEXXZ // FUNCTION: SHH360 0x82bac478
// FUNCTION: SHH 0x10c1f6d0 ?Add@?$TArray@PAUStdAudioCue@StdAudio@@@@QAEHABQAUStdAudioCue@StdAudio@@@Z // FUNCTION: SHH360 0x82baccb0
// FUNCTION: SHH 0x10c1f830 ??_EStdAudioCurvePoint@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bab120
// FUNCTION: SHH 0x10c1f870 ?At@?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAEAAUStdAudioCurvePoint@StdAudio@@H@Z // FUNCTION: SHH360 0x82bab1c0
// FUNCTION: SHH 0x10c1f960 ?Expand@?$TArray@UStdAudioCurvePoint@StdAudio@@@@AAEXH@Z // FUNCTION: SHH360 0x82bacd90
// FUNCTION: SHH 0x10c1fa00 ?MoveToNewBuffer@?$TArray@UStdAudioCurvePoint@StdAudio@@@@AAEXXZ // FUNCTION: SHH360 0x82bac900
// FUNCTION: SHH 0x10c1fa80 ?At@?$TArray@PAUStdAudioItem@StdAudio@@@@QAEAAPAUStdAudioItem@StdAudio@@H@Z // FUNCTION: SHH360 0x82bab248
// FUNCTION: SHH 0x10c1fb70 ?Expand@?$TArray@PAUStdAudioItem@StdAudio@@@@AAEXH@Z // FUNCTION: SHH360 0x82bac980
// FUNCTION: SHH 0x10c1fc10 ?MoveToNewBuffer@?$TArray@PAUStdAudioItem@StdAudio@@@@AAEXXZ // FUNCTION: SHH360 0x82bac4c0
// FUNCTION: SHH 0x10c1fcc0 ?At@?$TArray@PAUStdAudioCue@StdAudio@@@@QAEAAPAUStdAudioCue@StdAudio@@H@Z // FUNCTION: SHH360 0x82bab2f8
// FUNCTION: SHH 0x10c1fdb0 ?Expand@?$TArray@PAUStdAudioCue@StdAudio@@@@AAEXH@Z // FUNCTION: SHH360 0x82baca28
// FUNCTION: SHH 0x10c1fe50 ?MoveToNewBuffer@?$TArray@PAUStdAudioCue@StdAudio@@@@AAEXXZ // FUNCTION: SHH360 0x82bac550
// FUNCTION: SHH 0x10c1ff00 ?SetAllocLength@?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAEXH@Z // FUNCTION: SHH360 0x82bacad0
// FUNCTION: SHH 0x10c20070 ?Allocate@?$TArray@UStdAudioCurvePoint@StdAudio@@@@CAPAUStdAudioCurvePoint@StdAudio@@H@Z // FUNCTION: SHH360 0x82bab380
// FUNCTION: SHH 0x10c200c0 ??$UninitializedCopy@PAUStdAudioCurvePoint@StdAudio@@PAU12@@opt@@YAXPAUStdAudioCurvePoint@StdAudio@@00@Z // FUNCTION: SHH360 0x82bac5e0
// FUNCTION: SHH 0x10c20170 ?SetAllocLength@?$TArray@PAUStdAudioItem@StdAudio@@@@QAEXH@Z // FUNCTION: SHH360 0x82bac638
// FUNCTION: SHH 0x10c20320 ?Allocate@?$TArray@PAUStdAudioItem@StdAudio@@@@CAPAPAUStdAudioItem@StdAudio@@H@Z // FUNCTION: SHH360 0x82bab408
// FUNCTION: SHH 0x10c20370 ?SetAllocLength@?$TArray@PAUStdAudioCue@StdAudio@@@@QAEXH@Z // FUNCTION: SHH360 0x82bac750
// FUNCTION: SHH 0x10c20520 ?Allocate@?$TArray@PAUStdAudioCue@StdAudio@@@@CAPAPAUStdAudioCue@StdAudio@@H@Z // FUNCTION: SHH360 0x82bab430
// FUNCTION: SHH 0x10c20570 ?Erase@?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAEXPAUStdAudioCurvePoint@StdAudio@@0@Z // FUNCTION: SHH360 0x82bab9a8
// FUNCTION: SHH 0x10c206a0 ?Erase@?$TArray@PAUStdAudioItem@StdAudio@@@@QAEXPAPAUStdAudioItem@StdAudio@@0@Z // FUNCTION: SHH360 0x82babad8
// FUNCTION: SHH 0x10c20780 ?Erase@?$TArray@PAUStdAudioCue@StdAudio@@@@QAEXPAPAUStdAudioCue@StdAudio@@0@Z // FUNCTION: SHH360 0x82babba0
// FUNCTION: SHH 0x10c20860 ??$MoveOpt@PAUStdAudioCurvePoint@StdAudio@@PAU12@@detail@opt@@YAXPAUStdAudioCurvePoint@StdAudio@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82babc68

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82baaff0 ??4StdAudioCurvePoint@StdAudio@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82bab010 ?Length@?$TArray@UStdAudioCurvePoint@StdAudio@@@@QBAHXZ
// FUNCTION: SHH360 0x82bab018 ?Length@?$TArray@PAUStdAudioItem@StdAudio@@@@QBAHXZ
// FUNCTION: SHH360 0x82bab020 ?Begin@?$TArray@PAUStdAudioItem@StdAudio@@@@QAAPAPAUStdAudioItem@StdAudio@@XZ
// FUNCTION: SHH360 0x82bab028 ?End@?$TArray@PAUStdAudioItem@StdAudio@@@@QAAPAPAUStdAudioItem@StdAudio@@XZ
// FUNCTION: SHH360 0x82bab0e0 ?Length@?$TArray@PAUStdAudioCue@StdAudio@@@@QBAHXZ
// FUNCTION: SHH360 0x82bab0e8 ??0StdAudioCurvePoint@StdAudio@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82bab170 ?IsPtrType@?$type_utils@UStdAudioCurvePoint@StdAudio@@@@SA_NXZ
// FUNCTION: SHH360 0x82bab178 ?IsInGlobalHeap@?$type_utils@UStdAudioCurvePoint@StdAudio@@@@SA_NABUStdAudioCurvePoint@StdAudio@@@Z
// FUNCTION: SHH360 0x82bab180 ?IsPtrType@?$type_utils@PAUStdAudioItem@StdAudio@@@@SA_NXZ
// FUNCTION: SHH360 0x82bab188 ?IsInGlobalHeap@?$type_utils@PAUStdAudioItem@StdAudio@@@@SA_NPBUStdAudioItem@StdAudio@@@Z
// FUNCTION: SHH360 0x82bab190 ?IsPtrType@?$type_utils@PAUStdAudioCue@StdAudio@@@@SA_NXZ
// FUNCTION: SHH360 0x82bab198 ?IsInGlobalHeap@?$type_utils@PAUStdAudioCue@StdAudio@@@@SA_NPBUStdAudioCue@StdAudio@@@Z
// FUNCTION: SHH360 0x82bab1a0 ?Begin@?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAAPAUStdAudioCurvePoint@StdAudio@@XZ
// FUNCTION: SHH360 0x82bab1a8 ?End@?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAAPAUStdAudioCurvePoint@StdAudio@@XZ
// FUNCTION: SHH360 0x82bab2d0 ??$DestroyOpt@PAPAUStdAudioItem@StdAudio@@@detail@opt@@YAXPAPAUStdAudioItem@StdAudio@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82bab2d8 ?Begin@?$TArray@PAUStdAudioCue@StdAudio@@@@QAAPAPAUStdAudioCue@StdAudio@@XZ
// FUNCTION: SHH360 0x82bab2e0 ?End@?$TArray@PAUStdAudioCue@StdAudio@@@@QAAPAPAUStdAudioCue@StdAudio@@XZ
// FUNCTION: SHH360 0x82bab3a8 ??$DestroyOpt@PAUStdAudioCurvePoint@StdAudio@@@detail@opt@@YAXPAUStdAudioCurvePoint@StdAudio@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82bab458 ??$DestroyOpt@PAPAUStdAudioCue@StdAudio@@@detail@opt@@YAXPAPAUStdAudioCue@StdAudio@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82bab460 ??$UninitializedCopyOpt@PAPAUStdAudioItem@StdAudio@@PAPAU12@@detail@opt@@YAXPAPAUStdAudioItem@StdAudio@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82bab488 ??$UninitializedCopyOpt@PAPAUStdAudioCue@StdAudio@@PAPAU12@@detail@opt@@YAXPAPAUStdAudioCue@StdAudio@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82bab4b0 ??$placement_new@UStdAudioCurvePoint@StdAudio@@U12@@@YAPAUStdAudioCurvePoint@StdAudio@@PAXABU01@@Z
// FUNCTION: SHH360 0x82bab4e8 ??$MoveOpt@PAUStdAudioItem@StdAudio@@@detail@opt@@YAXPAPAUStdAudioItem@StdAudio@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82bab508 ??$MoveOpt@PAUStdAudioCue@StdAudio@@@detail@opt@@YAXPAPAUStdAudioCue@StdAudio@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82bab900 ??A?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAAAAUStdAudioCurvePoint@StdAudio@@H@Z
// FUNCTION: SHH360 0x82bab908 ??A?$TArray@PAUStdAudioItem@StdAudio@@@@QAAAAPAUStdAudioItem@StdAudio@@H@Z
// FUNCTION: SHH360 0x82bab910 ??$Destroy@PAPAUStdAudioItem@StdAudio@@@opt@@YAXPAPAUStdAudioItem@StdAudio@@0@Z
// FUNCTION: SHH360 0x82bab918 ??A?$TArray@PAUStdAudioCue@StdAudio@@@@QAAAAPAUStdAudioCue@StdAudio@@H@Z
// FUNCTION: SHH360 0x82bab920 ??$Destroy@PAUStdAudioCurvePoint@StdAudio@@@opt@@YAXPAUStdAudioCurvePoint@StdAudio@@0@Z
// FUNCTION: SHH360 0x82bab950 ??$Destroy@PAPAUStdAudioCue@StdAudio@@@opt@@YAXPAPAUStdAudioCue@StdAudio@@0@Z
// FUNCTION: SHH360 0x82bab958 ??$UninitializedCopy@PAPAUStdAudioItem@StdAudio@@PAPAU12@@opt@@YAXPAPAUStdAudioItem@StdAudio@@00@Z
// FUNCTION: SHH360 0x82bab980 ??$UninitializedCopy@PAPAUStdAudioCue@StdAudio@@PAPAU12@@opt@@YAXPAPAUStdAudioCue@StdAudio@@00@Z
// FUNCTION: SHH360 0x82baba90 ??$UninitializedCopyOpt@PAUStdAudioCurvePoint@StdAudio@@PAU12@@detail@opt@@YAXPAUStdAudioCurvePoint@StdAudio@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82babb80 ??$Move@PAPAUStdAudioItem@StdAudio@@PAPAU12@@opt@@YAXPAPAUStdAudioItem@StdAudio@@00@Z
// FUNCTION: SHH360 0x82babc48 ??$Move@PAPAUStdAudioCue@StdAudio@@PAPAU12@@opt@@YAXPAPAUStdAudioCue@StdAudio@@00@Z
// FUNCTION: SHH360 0x82bac868 ??$Move@PAUStdAudioCurvePoint@StdAudio@@PAU12@@opt@@YAXPAUStdAudioCurvePoint@StdAudio@@00@Z

// FUNCTION: SHH360 0x83198920 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83198960 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x831989a0 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x831989e0 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x83198a20 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0b48 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0b58 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0b68 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0b78 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
