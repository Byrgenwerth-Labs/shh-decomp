#include "../../StdAudioGroup.h"
#include <TXMLPropertyFormatter.hpp>
#include <StdDynArray.hpp>
#include "StdAudioFactory.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioFilter.h"












StdAudio::StdAudioPossessions::StdAudioPossessions() // FUNCTION: SHH 0x10c533c0 // FUNCTION: SHH360 0x82bd0c40
{
	m_Type = SA_ITEM_POSSESSIONS;
	m_bSerializeInContext = false;
	m_bSerializeAsGroup = false;
	m_Size = sizeof(StdAudioPossessions);
}

StdAudio::StdAudioPossessions::~StdAudioPossessions() // FUNCTION: SHH 0x10c53410 // FUNCTION: SHH360 0x82bd0e28
{
	StdAudioArray<StdAudioItem*> items;
	FillLockedPtrArray(items);
	for (unsigned int i = 0; i < items.Length(); i++)
		delete items[i];
	items.Clear();



}

int StdAudio::StdAudioPossessions::MoveToContext(StdAudio::StdAudioContext& context, THashMulti<int>& idHash) // FUNCTION: SHH 0x10c534f0 // FUNCTION: SHH360 0x82bd0ee8
{
	StdAudioContext* pNewContext = &context;
	StdAudioContext* pOldContext = m_pContext;
	if (pOldContext != pNewContext)
	{
		StdAudioArray<StdAudioItem*> itemList;
		FillPtrArray(itemList);
		StdAudioGroup::MoveToContext(context, idHash);
		for (int nItem = 0, nNumItems = itemList.Length(); nItem < nNumItems; nItem++)
		{
			StdAudioItem* pItem = itemList[nItem];
			pItem->MoveToContext(context, idHash);
		}
	}
	return m_Id;















}





void StdAudio::StdAudioPossessions::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c535e0 // FUNCTION: SHH360 0x82bd0fe0
{
	StdAudioGroup::XML_Serialize(f);

	TArray<StdAudioItem*> itemListTArray;

	StdAudioArray<StdAudioItem*> itemListStdAudioArray;
	if (!f.XML_IsReading())
		FillPtrArray(itemListStdAudioArray);


	itemListTArray.Reserve(itemListStdAudioArray.Length());

	for (unsigned int i = 0; i < itemListStdAudioArray.Length(); ++i)
		itemListTArray[i] = itemListStdAudioArray[i];

	f.XML_ElementInstanceList(StdAudioController(), itemListTArray, 0x100000);

	itemListStdAudioArray.Clear();
	itemListStdAudioArray.Reserve(itemListTArray.Length());

	for (int i = 0; i < itemListTArray.Length(); ++i)
		itemListStdAudioArray[i] = itemListTArray[i];
}




void StdAudio::StdAudioPossessions::FillPtrArray(StdAudio::StdAudioArray<StdAudio::StdAudioItem*>& itemList) // FUNCTION: SHH 0x10c53790 // FUNCTION: SHH360 0x82bd0cb0
{
	int nNumItems = LengthLockless();
	itemList.Reserve(nNumItems);
	for (int nItem = 0; nItem < nNumItems; ++nItem)
	{
		StdAudioItem* pItem = LockTurn<StdAudioItem>(GetLockless(nItem));
		if (!IsError(pItem))
		{
			itemList.Add(pItem);
			pItem->Unlock();
		}
	}
}





void StdAudio::StdAudioPossessions::FillLockedPtrArray(StdAudio::StdAudioArray<StdAudio::StdAudioItem*>& itemList) // FUNCTION: SHH 0x10c53830 // FUNCTION: SHH360 0x82bd0d70
{
	int nNumItems = LengthLockless();
	itemList.Reserve(nNumItems);
#ifndef _XBOX
	if (m_pContext->IsDying())
	{
		for (int nItem = 0; nItem < nNumItems; ++nItem)
		{
			StdAudioItem* pItem = LockTurn<StdAudioItem>(GetLockless(nItem), 0x4000);
			if (!IsError(pItem))
				itemList.Add(pItem);
		}
	}
	else
#endif
	{
		for (int nItem = 0; nItem < nNumItems; ++nItem)
		{
			StdAudioItem* pItem = LockTurn<StdAudioItem>(GetLockless(nItem));
			if (!IsError(pItem))
				itemList.Add(pItem);
		}
	}
}// Compiler-generated in this object:
// FUNCTION: SHH 0x10c53b00 ??_EStdAudioPossessions@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bd0f90

// FUNCTION: SHH360 0x8319c6c8 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c708 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c748 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c788 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c7c8 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1458 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1468 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1478 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1488 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
