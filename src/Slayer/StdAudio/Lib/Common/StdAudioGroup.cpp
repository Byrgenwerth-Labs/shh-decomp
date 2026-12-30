#include "Slayer/Standard/TXMLPropertyFormatter.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioEvent.h"
#include "XMLDataLoader.hpp"
#include "StdAudioDebug.h"
#include "../../StdAudioFilter.h"
using namespace StdAudio;
// include: c:\slayer\PC
namespace
{
// Inferred name for the maximum number of item IDs in a group.
const unsigned int MAX_GROUP_LENGTH = 0x100000;
}





StdAudioGroup::StdAudioGroup() // FUNCTION: SHH 0x10c3ea90 // FUNCTION: SHH360 0x82bc2b78
{
	m_Type = SA_ITEM_GROUP;
	m_Size = sizeof(StdAudioGroup);
}




StdAudioGroup::~StdAudioGroup() // FUNCTION: SHH 0x10c3eaf0 // FUNCTION: SHH360 0x82bc2bd8
{
}

int StdAudioGroup::MoveToContext(StdAudioContext& context, THashMulti<int>& idHash) // FUNCTION: SHH 0x10c3eb50 // FUNCTION: SHH360 0x82bc2418
{
	StdAudioContext* pNewContext = &context;
	StdAudioContext* pOldContext = m_pContext;
	if (pOldContext != pNewContext)
	{
		StdAudioProcess::MoveToContext(context, idHash);
		for (int nItem = 0, nNumItems = m_Group.Length(); nItem < nNumItems; ++nItem)
		{
			int& id = m_Group[nItem];
			pNewContext->MapUniqueId(id, idHash);
		}
	}
	return m_Id;
}






SA_ERROR StdAudioGroup::Insert(int itemToInsert) // FUNCTION: SHH 0x10c3ebe0 // FUNCTION: SHH360 0x82bc2490
{
	if (!itemToInsert)
		return SA_ERROR_NOT_AN_ITEM;

	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;

	if (m_Group.Length() >= MAX_GROUP_LENGTH)
	{
		Unlock();
		return SA_ERROR_GROUP_FULL;
	}

	m_Group.Add(itemToInsert);
	Unlock();
	return SA_ERROR_OK;
}



SA_ERROR StdAudioGroup::InsertLockless(int itemToInsert) // FUNCTION: SHH 0x10c3ec50 // FUNCTION: SHH360 0x82bc2530
{
	if (!itemToInsert)
		return SA_ERROR_NOT_AN_ITEM;

	if (m_Group.Length() >= MAX_GROUP_LENGTH)
		return SA_ERROR_GROUP_FULL;

	m_Group.Add(itemToInsert);
	return SA_ERROR_OK;
}


SA_ERROR StdAudioGroup::Insert(StdAudioItem* itemToInsert) // FUNCTION: SHH 0x10c3eca0 // FUNCTION: SHH360 0x82bc25a8
{
	if (!itemToInsert)
		return SA_ERROR_NOT_AN_ITEM;

	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;

	if (m_Group.Length() >= MAX_GROUP_LENGTH)
	{
		Unlock();
		return SA_ERROR_GROUP_FULL;
	}

	m_Group.Add(itemToInsert->m_Id);
	Unlock();
	return SA_ERROR_OK;
}



SA_ERROR StdAudioGroup::InsertLockless(StdAudioItem* itemToInsert) // FUNCTION: SHH 0x10c3ed10 // FUNCTION: SHH360 0x82bc2648
{
	if (!itemToInsert)
		return SA_ERROR_NOT_AN_ITEM;

	if (m_Group.Length() >= MAX_GROUP_LENGTH)
		return SA_ERROR_GROUP_FULL;

	m_Group.Add(itemToInsert->m_Id);
	return SA_ERROR_OK;
}



SA_ERROR StdAudioGroup::Remove(int itemToRemove) // FUNCTION: SHH 0x10c3ed60 // FUNCTION: SHH360 0x82bc26c0
{
	if (!itemToRemove)
		return SA_ERROR_NOT_AN_ITEM;
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	if (m_Group.RemoveItem(itemToRemove))
	{
		Unlock();
		return SA_ERROR_OK;
	}
	Unlock();
	return SA_ERROR_NOT_FOUND;
}




SA_ERROR StdAudioGroup::Purge() // FUNCTION: SHH 0x10c3edc0 // FUNCTION: SHH360 0x82bc2758
{
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	m_Group.Clear();
	Unlock();
	return SA_ERROR_OK;
}


SA_ERROR StdAudioGroup::PurgeLockless() // FUNCTION: SHH 0x10c3ee00 // FUNCTION: SHH360 0x82bc27c0
{
	m_Group.Clear();
	return SA_ERROR_OK;
}

SA_ERROR StdAudioGroup::RemoveLockless(int itemToRemove) // FUNCTION: SHH 0x10c3ee20 // FUNCTION: SHH360 0x82bc27e8
{
	if (!itemToRemove)
		return SA_ERROR_NOT_AN_ITEM;
	m_Group.RemoveItem(itemToRemove);
	// BUG: Retail reports failure even after removing an item.
	return SA_ERROR_NOT_FOUND;
}


SA_ERROR StdAudioGroup::Remove(StdAudioItem* itemToRemove) // FUNCTION: SHH 0x10c3ee50 // FUNCTION: SHH360 0x82bc2838
{
	if (!itemToRemove)
		return SA_ERROR_NOT_AN_ITEM;
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	if (m_Group.RemoveItem(itemToRemove->m_Id))
	{
		Unlock();
		return SA_ERROR_OK;
	}
	Unlock();
	return SA_ERROR_NOT_FOUND;
}




int StdAudioGroup::Get(int index) // FUNCTION: SHH 0x10c3eeb0 // FUNCTION: SHH360 0x82bc28d0
{
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	if (index < 0 || index >= m_Group.Length())
	{
		Unlock();
		return SA_ERROR_NOT_AN_ITEM;
	}
	int result = m_Group.At(index);
	Unlock();
	return result;
}




int StdAudioGroup::GetLockless(int index) // FUNCTION: SHH 0x10c3ef20 // FUNCTION: SHH360 0x82bc2958
{
	if (index < 0 || index >= m_Group.Length())
		return SA_ERROR_NOT_AN_ITEM;
	int result = m_Group.At(index);
	return result;
}



int StdAudioGroup::GetFirstLockless() // FUNCTION: SHH 0x10c3ef70 // FUNCTION: SHH360 0x82bc29c0
{
	if (m_Group.Length() < 1)
		return SA_ERROR_NOT_AN_ITEM;
	int result = m_Group.At(0);
	return result;
}



int StdAudioGroup::GetFirst() // FUNCTION: SHH 0x10c3efb0 // FUNCTION: SHH360 0x82bc2a20
{
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	if (m_Group.Length() < 1)
	{
		Unlock();
		return SA_ERROR_NOT_AN_ITEM;
	}
	int result = m_Group.At(0);
	Unlock();
	return result;
}




SA_ERROR StdAudioGroup::Sort() // FUNCTION: SHH 0x10c3f010 // FUNCTION: SHH360 0x82bc2ab0
{
	m_Group.QuickSort();
	return SA_ERROR_OK;
}


int StdAudioGroup::Find(const int idToFind) // FUNCTION: SHH 0x10c3f030 // FUNCTION: SHH360 0x82bc2c20
{
	int id = StdAudioItem::Find(idToFind);
	if (!IsError(id))
	{
		Unlock();
		return id;
	}

	StdAudioItem* pItem;
	unsigned int nLength = m_Group.Length();
	for (unsigned int t = 0; t < nLength; ++t)
	{
		pItem = LockTurn<StdAudioItem>(m_Group.At(t));
		if (IsError(pItem))
			continue;
		id = pItem->Find(idToFind);
		if (IsError(id))
		{
			pItem->Unlock();
			continue;
		}
		pItem->Unlock();
		return id;
	}

	return SA_ERROR_NOT_FOUND;
}








int StdAudioGroup::Find(const StdAudioString nameToFind) // FUNCTION: SHH 0x10c3f140 // FUNCTION: SHH360 0x82bc2d40
{
	int id = StdAudioItem::Find(nameToFind);
	if (!IsError(id))
	{
		Unlock();
		return id;
	}

	StdAudioItem* pItem;
	unsigned int nLength = m_Group.Length();
	for (unsigned int t = 0; t < nLength; ++t)
	{
		pItem = LockTurn<StdAudioItem>(m_Group.At(t));
		if (IsError(pItem))
			continue;
		id = pItem->Find(nameToFind);
		if (IsError(id))
		{
			pItem->Unlock();
			continue;
		}
		pItem->Unlock();
		return id;
	}

	Unlock();
	return SA_ERROR_NOT_FOUND;
}








bool StdAudioGroup::ContainsLockless(int id) // FUNCTION: SHH 0x10c3f2e0 // FUNCTION: SHH360 0x82bc2ad8
{
	return m_Group.Contains(id);
}

int StdAudioGroup::operator[](int index) // FUNCTION: SHH 0x10c3f300 // FUNCTION: SHH360 0x82bc2ae0
{
	return Get(index);
}

SA_ERROR StdAudioGroup::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c3f320 // FUNCTION: SHH360 0x82bc2ae8
{
	return SA_ERROR_OK;
}



unsigned int StdAudioGroup::Length() // FUNCTION: SHH 0x10c3f330 // FUNCTION: SHH360 0x82bc2af0
{
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	unsigned int result = m_Group.Length();
	Unlock();
	return result;
}



unsigned int StdAudioGroup::LengthLockless() // FUNCTION: SHH 0x10c3f370 // FUNCTION: SHH360 0x82bc2b50
{
	unsigned int result = m_Group.Length();
	return result;
}




SA_ERROR StdAudioGroup::EnqueueEventToChildren(StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c3f390 // FUNCTION: SHH360 0x82bc2e98
{
	int id;
	unsigned int nLength;
	SA_ERROR result;
	if (!m_bIsAttached)
	{
		SA_ERROR result = Attach();
		if (IsError(result))
			return result;
	}

	nLength = LengthLockless();
	if (!nLength)
		return SA_ERROR_OK;

	for (int t = 0; t < nLength; ++t)
	{
		id = GetLockless(t);
		StdAudioProcess* pProcess = LockTurn<StdAudioProcess>(id);
		if (IsError(pProcess))
			return SA_ERROR_EVENT_GROUP_FULL;
		StdAudioEvent* pNewEvent = m_pContext->GetFreeEvent();
		if (IsError(pNewEvent))
		{
			pProcess->Unlock();















			STDAUDIO_DEBUG("Group cannot get free event to duplicate for children");


			return SA_ERROR_EVENT_GROUP_FULL;
		}
		pNewEvent->m_bActive = theEvent.m_bActive;
		pNewEvent->m_Callback = theEvent.m_Callback;
		pNewEvent->m_CallbackParameter = theEvent.m_CallbackParameter;
		pNewEvent->m_DispatchTime = theEvent.m_DispatchTime;
		pNewEvent->m_EventType = theEvent.m_EventType;
		pNewEvent->m_Process = theEvent.m_Process;
		result = pProcess->EnqueueEvent(*pNewEvent);
		pProcess->SetParent(this);
		pProcess->Unlock();
		if (IsError(result))
			break;
	}
	return result;
}









SA_ERROR StdAudioGroup::EnqueueEvent(StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c3f570 // FUNCTION: SHH360 0x82bc30a8
{
	SA_ERROR result = EnqueueEventToChildren(theEvent);
	m_pContext->ReleaseEvent(&theEvent);
	m_bEventsEnqueuedLastTick.Set(false);
	return result;
}








SA_ERROR StdAudioGroup::Attach() // FUNCTION: SHH 0x10c3f5c0 // FUNCTION: SHH360 0x82bc3118
{
	int id;
	unsigned int nLength;
	SA_ERROR result;
	SA_ERROR eLast = SA_ERROR_OK;

	nLength = LengthLockless();
	if (!nLength)
		return SA_ERROR_OK;

	for (int t = 0; t < nLength; ++t)
	{
		id = GetLockless(t);
		StdAudioProcess* pProcess = LockTurn<StdAudioProcess>(id);
		if (IsError(pProcess))
			return SA_ERROR_CANNOT_ATTACH;
		if (pProcess->m_bIsProcess)
			result = pProcess->Attach();
		// Retail checks the previous result for a non-process item.
		if (IsError(result))
			eLast = result;

		pProcess->Unlock();
	}
	if (IsError(eLast))
		return eLast;
	return StdAudioProcess::Attach();
}














SA_ERROR StdAudioGroup::AttachTo(int idDownstreamProcess) // FUNCTION: SHH 0x10c3f6c0 // FUNCTION: SHH360 0x82bc3278
{
	int id;
	unsigned int nLength;
	SA_ERROR result = SA_ERROR_OK;
	SA_ERROR eLast = result;

	nLength = LengthLockless();
	if (!nLength)
		return SA_ERROR_OK;

	for (int t = 0; t < nLength; ++t)
	{
		id = GetLockless(t);
		StdAudioProcess* pProcess = LockTurn<StdAudioProcess>(id);
		if (IsError(pProcess))
		{
			eLast = SA_ERROR_CANNOT_ATTACH;
			continue;
		}
		if (pProcess->m_bIsProcess)
			result = pProcess->AttachTo(idDownstreamProcess);
		if (IsError(result))
			eLast = result;


		pProcess->Unlock();
	}
	if (IsError(eLast))
		return eLast;
	return StdAudioProcess::Attach();
}













SA_ERROR StdAudioGroup::Detach() // FUNCTION: SHH 0x10c3f7d0 // FUNCTION: SHH360 0x82bc33d8
{
	int id;
	unsigned int nLength = LengthLockless();
	SA_ERROR result;
	if (!nLength)
		return SA_ERROR_OK;

	for (int t = 0; t < nLength; ++t)
	{
		id = GetLockless(t);
		StdAudioProcess* pProcess = LockTurn<StdAudioProcess>(id);
		StdAudioItem* pItem = pProcess; // unused: retail keeps the store
		if (IsError(pProcess))
			return SA_ERROR_CANNOT_ATTACH;

		if (pProcess->m_bIsProcess)
			result = pProcess->Detach();
		pProcess->Unlock();
		if (IsError(result))
			break;
	}
	return StdAudioProcess::Detach();
}









#ifdef _XBOX
void StdAudioGroup::DeleteDependents() // FUNCTION: SHH360 0x82bc3510
#else
SA_ERROR StdAudioGroup::DeleteDependents() // FUNCTION: SHH 0x10c3f8b0
#endif
{
	int id;
	unsigned int nLength = LengthLockless();
	for (int t = 0; t < nLength; ++t)
	{
		id = GetLockless(t);
		StdAudioItem* pItem = LockTurn<StdAudioProcess>(id);
		if (!IsError(pItem))
		{
#ifdef _XBOX
			if (id != pItem->m_Id) STDAUDIO_DEBUG("Incorrect id lookup -- hash table corrupted?!");
			pItem->DeleteDependents();
#else
			if (id != pItem->m_Id) STDAUDIO_DEBUG("Incorrect id lookup -- hash table corrupted?!");
			SA_ERROR result = pItem->DeleteDependents();
			if (result == SA_INFORMATION_ALREADY_INITIALIZED)
			{
				pItem->Unlock();
				return SA_ERROR_OK;
			}
#endif
			delete pItem;
		}
	}
	m_Group.Clear();
#ifndef _XBOX
	return SA_ERROR_OK;
#endif
}



void StdAudioGroup::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c3f9e0 // FUNCTION: SHH360 0x82bc3d58
{
	int nItems = m_Group.Length();
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Length", nItems);
	TArray<int> tempArray;
	m_Group.ToTArray(tempArray);
	f.XML_ChildValueList("GroupEntry", tempArray);
	m_Group.FromTArray(tempArray);
}




// FUNCTION: SHH 0x10c40010 ??_EStdAudioGroup@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bc3658
// Verify the compiler-generated deleting destructor with the group vtable.

// FUNCTION: SHH 0x10c40050 ??$XML_ChildValueList@H@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@H@@@Z // FUNCTION: SHH360 0x82bc3cc8

template void TXMLPropertyFormatter::XML_ChildValueList<int>(char const*, TArray<int>&);
// Needs the XML formatter value-list template.

// FUNCTION: SHH 0x10c401a0 ??$XML_ChildValueList@H@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@H@@@Z // FUNCTION: SHH360 0x82bc39a0
template void TXMLPropertyTextStreamReader::XML_ChildValueList<int>(TXMLPropertyFormatter&, char const*, TArray<int>&);
// Needs the XML text-reader value-list template.

// FUNCTION: SHH 0x10c403a0 ??$XML_ChildValueList@H@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@H@@@Z // FUNCTION: SHH360 0x82bc3bc8
template void TXMLPropertyBinaryStreamReader::XML_ChildValueList<int>(TXMLPropertyFormatter&, char const*, TArray<int>&);
// Needs the XML binary-reader value-list template.

// FUNCTION: SHH 0x10c40450 ??$XML_ChildValueList@H@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@H@@@Z // FUNCTION: SHH360 0x82bc37a8
template void TXMLPropertyTextStreamWriter::XML_ChildValueList<int>(TXMLPropertyFormatter&, char const*, TArray<int>&);
// Needs the XML text-writer value-list template.

// FUNCTION: SHH 0x10c40620 ??$XML_ChildValueList@H@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@H@@@Z // FUNCTION: SHH360 0x82bc36c0
template void TXMLPropertyBinaryStreamWriter::XML_ChildValueList<int>(TXMLPropertyFormatter&, char const*, TArray<int>&);
// Needs the XML binary-writer value-list template.

// FUNCTION: SHH 0x10c3faa0 static ValidateName // FUNCTION: SHH360 0x82bc2348 static ValidateName
// Needs the Standard XML name validator at its original header path.

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82bc2b58 ??0?$StdAudioArray@H@StdAudio@@QAA@XZ
// FUNCTION: SHH360 0x82bc2b70 ??1?$StdAudioArray@H@StdAudio@@QAA@XZ

// FUNCTION: SHH360 0x8319a680 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319a6c0 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319a700 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319a740 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319a780 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0f88 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0f98 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0fa8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e0fb8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
