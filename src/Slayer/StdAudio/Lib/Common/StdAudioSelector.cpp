// include: c:\slayer\PC
#ifdef _XBOX
#include "Slayer/Standard/TXMLPropertyFormatter.h" // FUNCTION: SHH360 0x82bd7318 static ValidateName
#endif
#include "../../StdAudioGroup.h"
#include "../../StdAudioMath.h"
#include "StdAudioProperty.h"
#include <TXMLPropertyFormatter.hpp>
#include "../../StdAudioContext.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioFilter.h"
static const char* sg_SelTypeNames[] = { "Random", "RandomNoRepeat", "Sequential", 0 };



















StdAudio::StdAudioSelector::StdAudioSelector() // FUNCTION: SHH 0x10c5ce80 // FUNCTION: SHH360 0x82bd73e8
{
	m_Type = SA_ITEM_SELECTOR;
	m_nLastSelection = -1;
	m_Size = sizeof(StdAudioSelector);
	m_SelType = SelType_RandomNoRepeat;
}

StdAudio::StdAudioSelector::~StdAudioSelector() // FUNCTION: SHH 0x10c5ced0 // FUNCTION: SHH360 0x82bd7458
{

}

void StdAudio::StdAudioSelector::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c5cef0 // The existing XML_Attr dispatch expands differently from the retail stream helpers. // FUNCTION: SHH360 0x82bd7920
{
	StdAudioGroup::XML_Serialize(f);
	f.XML_Attr("LastSelection", m_nLastSelection);
	f.XML_EnumAttr("SelectionType", reinterpret_cast<unsigned int&>(m_SelType), sg_SelTypeNames);
}


void StdAudio::StdAudioSelector::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c5cf40 // FUNCTION: SHH360 0x82bd7988
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	if (bReadOrBinary || m_SelType != SelType_RandomNoRepeat)
		f.XML_EnumAttr("SelectionType", reinterpret_cast<unsigned int&>(m_SelType), sg_SelTypeNames);
}




long StdAudio::StdAudioSelector::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c5cfe0 // FUNCTION: SHH360 0x82bd7468
{
	m_SelType = *reinterpret_cast<const SelectionType*>(pProperties);
	return sizeof(SelectionType);

}

long StdAudio::StdAudioSelector::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c5d000 // FUNCTION: SHH360 0x82bd7480
{

	SelectionType* pSelection = reinterpret_cast<SelectionType*>(pProperties);
	*pSelection = m_SelType;
	if (bSwapEndian)
		SA_SWAP_PROPERTY_ENDIAN(reinterpret_cast<char*>(pSelection));
	return sizeof(SelectionType);

}


const char* const* StdAudio::StdAudioSelector::GetSelectionTypeNames() // FUNCTION: SHH 0x10c5d070 // FUNCTION: SHH360 0x82bd74c0
{ // The selector name table contains pointer relocations the comparer cannot verify.
	return sg_SelTypeNames;
}



StdAudio::SA_ERROR StdAudio::StdAudioSelector::EnqueueEvent(StdAudio::StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c5d080 // FUNCTION: SHH360 0x82bd7788
{
	int id;
	int nSelection;
	StdAudioProcess* pProcess;
	SA_ERROR result;

	if (theEvent.m_EventType != SA_EVENT_START)
	{
		nSelection = m_nLastSelection;
	}
	else
	{
		m_nLastSelection = Select();
		nSelection = m_nLastSelection;
	}

	if (nSelection < 0)
	{
		m_pContext->ReleaseEvent(&theEvent);
		return SA_ERROR_GROUP_EMPTY;
	}

	id = GetLockless(nSelection);
	pProcess = LockTurn<StdAudioProcess>(id);
	if (IsError(pProcess))
		return SA_ERROR_EVENT_GROUP_FULL;

	pProcess->SetParent(this);
	result = pProcess->EnqueueEvent(theEvent);
	if (pProcess->DoesProduceSound())
		m_pFavoriteChild = static_cast<StdAudioTimeline*>(pProcess);
	pProcess->Unlock();

	StdAudioEvent* pEvent = m_pContext->GetFreeEvent();
	if (IsError(pEvent))
		return SA_ERROR_OUT_OF_EVENTS;
	pEvent->m_EventType = theEvent.m_EventType;
	StdAudioProcess::EnqueueEvent(*pEvent);
	return result;
}
























StdAudio::SA_ERROR StdAudio::StdAudioSelector::StopAllExcept(int exceptId) // FUNCTION: SHH 0x10c5d1c0 // FUNCTION: SHH360 0x82bd74d0
{
	StdAudioEvent* pNewEvent = m_pContext->GetFreeEvent();
	if (IsError(pNewEvent))
		return SA_ERROR_OUT_OF_EVENTS;
	pNewEvent->m_EventType = SA_EVENT_STOP;
	StdAudioProcess::EnqueueEvent(*pNewEvent);
	return SA_ERROR_OK;
}







StdAudio::SA_ERROR StdAudio::StdAudioSelector::Attach() // FUNCTION: SHH 0x10c5d210 // FUNCTION: SHH360 0x82bd7540
{
	return StdAudioTimeline::Attach();


}


StdAudio::SA_ERROR StdAudio::StdAudioSelector::Detach() // FUNCTION: SHH 0x10c5d230 // FUNCTION: SHH360 0x82bd7548
{
	return StdAudioTimeline::Detach();


}


void StdAudio::StdAudioSelector::SetSelectionType(StdAudio::StdAudioSelector::SelectionType SelType) // FUNCTION: SHH 0x10c5d250 // FUNCTION: SHH360 0x82bd7550
{
	m_SelType = SelType;
}

StdAudio::StdAudioSelector::SelectionType StdAudio::StdAudioSelector::GetSelectionType() const // FUNCTION: SHH 0x10c5d270 // FUNCTION: SHH360 0x82bd7558
{
	return m_SelType;
}

int StdAudio::StdAudioSelector::Select() // FUNCTION: SHH 0x10c5d290 // FUNCTION: SHH360 0x82bd7768
{
	switch (m_SelType)
	{
	case SelType_RandomNoRepeat:
		return SelectRandomNoRepeat();
	case SelType_Sequential:
		return SelectSequential();
	default:
		return SelectRandom();
	}

}



int StdAudio::StdAudioSelector::SelectRandom() // FUNCTION: SHH 0x10c5d2d0 // FUNCTION: SHH360 0x82bd7660
{
	unsigned int nLength = LengthLockless();
	if (nLength > 0)
		return StdAudioMath::RandomUnsignedInt(nLength);
	return -1;



}

int StdAudio::StdAudioSelector::SelectRandomNoRepeat() // FUNCTION: SHH 0x10c5d320 // FUNCTION: SHH360 0x82bd76d0
{
	unsigned int nLength = LengthLockless();
	if (nLength > 0)
	{
		int nSelection;
		do
		{
			nSelection = SelectRandom();
		} while (nLength > 1 && nSelection == m_nLastSelection);
		return nSelection;
	}
	return -1;


}

int StdAudio::StdAudioSelector::SelectSequential() // FUNCTION: SHH 0x10c5d370 // FUNCTION: SHH360 0x82bd7560
{
	unsigned int nLength = LengthLockless();
	if (nLength > 0)
	{
		int nSelection = m_nLastSelection + 1;
		if (static_cast<unsigned int>(nSelection) >= nLength)
			nSelection = 0;
		return nSelection;
	}
	return -1;
}






// Compiler-generated in this object:
// FUNCTION: SHH 0x10c5d6a0 ??_EStdAudioSelector@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bd7600

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82bd75c8 ?RandomUnsignedInt@StdAudioMath@StdAudio@@SAII@Z

// FUNCTION: SHH360 0x8319d298 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d2d8 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d318 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d358 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d398 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1618 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1628 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1638 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1648 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
