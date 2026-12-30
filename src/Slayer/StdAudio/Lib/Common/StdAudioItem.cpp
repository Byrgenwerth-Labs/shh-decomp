// include: c:\slayer\PC
#ifdef _XBOX
#include "Slayer/Standard/TXMLPropertyFormatter.h" // FUNCTION: SHH360 0x82bc46b8 static ValidateName
#endif
#include "../../StdAudioContext.h"
#include <TXMLPropertyFormatter.hpp>
#include "../../StdAudioCue.h"
#include "../../StdAudioCurve.h"
#include "../../StdAudioEffect.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioFilter.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioPlayer.h"
#include "../../StdAudioPlug.h"
#include "../../StdAudioPositioner.h"
#include "StdAudioDebug.h"
#include "StdAudioDecoder.h"
#include "StdAudioSpeaker.h"
using namespace StdAudio;
static unsigned int s_nItems; // GLOBAL: SHH 0x11b7c58c
namespace {
const unsigned int ADLER_MODULUS = 65521;
const unsigned int ADLER_BLOCK_LENGTH = 5550;
const unsigned int DEFAULT_ITEM_PRIORITY = 127;
const char s_EmptyName[] = "";
}
namespace StdAudio
{
// GLOBAL: SHH 0x118f36e0
const char* g_ItemTypeMap[] =
{
	"SA_ITEM_NONE",
	"SA_ITEM_ITEM",
	"SA_ITEM_PROCESS",
	"SA_ITEM_CONTEXT",
	"SA_ITEM_KNOB",
	"SA_ITEM_CURVE",
	"SA_ITEM_GROUP",
	"SA_ITEM_POSSESSIONS",
	"SA_ITEM_LIST",
	"SA_ITEM_PATCH",
	"SA_ITEM_PLUG",
	"SA_ITEM_EVENT",
	"SA_ITEM_FUNCTION",
	"SA_ITEM_SAMPLE",
	"SA_ITEM_STREAM",
	"SA_ITEM_SELECTOR",
	"SA_ITEM_PLAYER",
	"SA_ITEM_GAIN",
	"SA_ITEM_PITCH",
	"SA_ITEM_PITCH_GAIN",
	"SA_ITEM_TRIMMER",
	"SA_ITEM_REVERB_SIMPLE",
	"SA_ITEM_REVERB_FREE",
	"SA_ITEM_POSITIONER_MANUAL",
	"SA_ITEM_POSITIONER",
	"SA_ITEM_REAPER",
	"SA_ITEM_TIMELINE",
	"SA_ITEM_CUE",
	"SA_ITEM_LISTENER",
	"SA_ITEM_STATE_VARIABLE_FILTER",
	"SA_ITEM_SPEAKER",
	"SA_ITEM_CLOCK",
	"SA_ITEM_LOGGER",
	"SA_ITEM_USER_DEFINED",
	0
};
}








StdAudioItem::StdAudioItem() // FUNCTION: SHH 0x10c412b0 // FUNCTION: SHH360 0x82bc4788
	: m_Id(0), m_nPriority(DEFAULT_ITEM_PRIORITY), m_bIsProcess(false), m_bPossessionsCreated(false), m_pContext(0)
{
	++s_nItems;
	m_Type = SA_ITEM_ITEM;
	m_Size = sizeof(StdAudioItem);
	m_Name = s_EmptyName;
	m_bSerializeInContext = true;
	StdAudioContext* pContext = StdAudioContext::GetDefaultContext();
	if (pContext)
	{
		m_Id = pContext->FindUnusedID();
		if (IsError(pContext->Insert(this)))
			STDAUDIO_DEBUG("Could not insert item into context!");
		m_pContext = pContext;
	}
}





StdAudioItem::~StdAudioItem() // FUNCTION: SHH 0x10c41420 // FUNCTION: SHH360 0x82bc4d58
{
#ifdef _XBOX
	if (!m_pContext)
		STDAUDIO_DEBUG("Item never associated with a context!");
	if (m_pContext && m_Id > m_pContext->m_NextAvailableId)
	{
		STDAUDIO_DEBUG("m_Id is insane!  Memory stomp?!");
	}
#else
	if (!m_pContext)
	{
		STDAUDIO_DEBUG("Item never associated with a context!");
	}
	if (m_pContext && m_Id > m_pContext->m_NextAvailableId)
		STDAUDIO_DEBUG("m_Id is insane!  Memory stomp?!");
#endif
	if (m_pContext && m_Type != SA_ITEM_CONTEXT)
		m_pContext->HandleRemoval(this);
	Lock();
	// The PC destructor reads the size even though it no longer logs it.
	unsigned int nSize = m_Size;
	m_Id = SA_ERROR_NOT_AN_ITEM;
	m_pContext = 0;
}

int StdAudioItem::MoveToContext(StdAudioContext& context, THashMulti<int>& idHash) // FUNCTION: SHH 0x10c41580 // FUNCTION: SHH360 0x82bc48a0
{
	StdAudioContext* pNewContext = &context;
	StdAudioContext* pOldContext = m_pContext;
	if (pOldContext != pNewContext)
	{
		if (pOldContext)
		{
			pOldContext->Remove(this);
			m_pContext = 0;
		}
		pNewContext->MapUniqueId(m_Id, idHash);
		if (!IsError(pNewContext->Insert(this)))
			m_pContext = pNewContext;
	}
	return m_Id;
}

SA_ERROR StdAudioItem::Lock() // FUNCTION: SHH 0x10c41720 // FUNCTION: SHH360 0x82bc4928
{
	return m_Lock.Lock(m_Id);
}





#ifdef _XBOX
SA_ERROR StdAudioItem::LockTurn() // FUNCTION: SHH360 0x82bc4938
{
	if (!m_Id)
	{
		STDAUDIO_DEBUG("Attempting to lock a null item!");
		return SA_ERROR_NOT_AN_ITEM;
	}
	if (IsError(m_Id))
	{
		// X360 invalid-item diagnostic sits at line 163.
		STDAUDIO_DEBUG("Attempting to lock an invalid item!");
		return static_cast<SA_ERROR>(m_Id);
	}
	SA_ERROR status;
	while ((status = m_Lock.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK)
	{
		if (IsError(m_Id))
		{
			STDAUDIO_DEBUG("Attempting to lock an invalid item!");
			return static_cast<SA_ERROR>(m_Id);
		}
		StdAudioRest::Rest();
	}
	return status;
}
#endif
SA_ERROR StdAudioItem::Unlock() { return m_Lock.Unlock(); } // FUNCTION: SHH 0x10c418e0 // FUNCTION: SHH360 0x82bc4a48
SA_ERROR StdAudioItem::Lock(const StdAudioString nameToFind) // FUNCTION: SHH 0x10c41900 // FUNCTION: SHH360 0x82bc4a50
{
	if (m_Name == nameToFind) return m_Lock.Lock(m_Id);
	return SA_ERROR_NOT_FOUND;
}
int StdAudioItem::Find(const int idToFind) // FUNCTION: SHH 0x10c41990 // FUNCTION: SHH360 0x82bc4ac8
{
	if (m_Id == idToFind) return m_Id;
	return SA_ERROR_NOT_FOUND;
}
int StdAudioItem::Find(const StdAudioString nameToFind) // FUNCTION: SHH 0x10c419c0 // FUNCTION: SHH360 0x82bc4ae0
{
	if (m_Name == nameToFind) return m_Id;
	return SA_ERROR_NOT_FOUND;
}
#ifdef _XBOX
template <class T>
T* StdAudioItem::Lock(int idToFind)
{
	if (!m_pContext)
		return reinterpret_cast<T*>(SA_ERROR_NO_CONTEXT);
	if (IsError(idToFind) || !idToFind)
		return reinterpret_cast<T*>(SA_ERROR_NOT_AN_ITEM);
	T* pItem = m_pContext->Lock<T>(idToFind);
	if (IsError(pItem))
		return pItem;
	if (idToFind != pItem->m_Id)
	{
		STDAUDIO_DEBUG("Id mismatch!");
	}
	return pItem;
}
#endif



#ifndef _XBOX
SA_ERROR StdAudioItem::LockTurn() // FUNCTION: SHH 0x10c41740
{
	if (!m_Id)
	{
		STDAUDIO_DEBUG("Attempting to lock a null item!");
		return SA_ERROR_NOT_AN_ITEM;
	}
	if (IsError(m_Id))
	{
		// PC invalid-item diagnostic sits at line 227.
		STDAUDIO_DEBUG("Attempting to lock an invalid item!");
		return static_cast<SA_ERROR>(m_Id);
	}
	SA_ERROR status;
	// Spin until the lock is acquired or the item becomes invalid.
	while ((status = m_Lock.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK)
	{
		if (IsError(m_Id))
		{
			STDAUDIO_DEBUG("Attempting to lock an invalid item!");
			return static_cast<SA_ERROR>(m_Id);
		}
		StdAudioRest::Rest();
	}
	// Verify the item was not invalidated while waiting on the lock.
	if (IsError(m_Id))
	{
		// PC lock-stomp diagnostic sits at line 245.
		STDAUDIO_DEBUG("Locked an invalid item -- possible stomp on the lock");
		return static_cast<SA_ERROR>(m_Id);
	}
	return status;
}
#else
SA_ERROR StdAudioItem::SetID(int id) // FUNCTION: SHH360 0x82bc4bc8
{
	if (m_Type != SA_ITEM_CONTEXT) { if (IsError(m_pContext->Remove(this))) {
		STDAUDIO_DEBUG("SetID could not remove previous ID from context");
	} }
	m_Id = id;
	if (m_Type != SA_ITEM_CONTEXT)
	{
		if (IsError(m_pContext->Insert(this)))
		{
			STDAUDIO_DEBUG("SetID could not insert new ID into context");
		}
	}
	return SA_ERROR_OK;
}
#endif




#ifndef _XBOX
template <class T>
T* StdAudioItem::Lock(int idToFind)
{
	if (!m_pContext)
		return reinterpret_cast<T*>(SA_ERROR_NO_CONTEXT);
	if (IsError(idToFind) || !idToFind)
		return reinterpret_cast<T*>(SA_ERROR_NOT_AN_ITEM);
	T* pItem = m_pContext->Lock<T>(idToFind);
	if (IsError(pItem))
		return pItem;
	if (idToFind != pItem->m_Id)
	{
		STDAUDIO_DEBUG("Id mismatch!");
	}
	return pItem;
}
#endif
SA_ERROR StdAudioItem::SetName(StdAudioString newName) // FUNCTION: SHH 0x10c41a50 // FUNCTION: SHH360 0x82bc4b48
{
	if (m_Type != SA_ITEM_CONTEXT)
		m_pContext->Remove(this);
	m_Name = newName;
	if (m_Type != SA_ITEM_CONTEXT)
		m_pContext->Insert(this);
	return SA_ERROR_OK;
}
StdAudioString StdAudioItem::GetName() // FUNCTION: SHH 0x10c41bd0 // FUNCTION: SHH360 0x82bc4ca8
{
	if (m_Name.IsEmpty())
		return StdAudioString(s_EmptyName);
	return m_Name;
}
SA_ERROR StdAudioItem::SetPriority(unsigned int nPriority) // FUNCTION: SHH 0x10c41c30 // FUNCTION: SHH360 0x82bc4d10
{
	m_nPriority = static_cast<unsigned char>(nPriority);
	return SA_ERROR_OK;
}
unsigned int StdAudioItem::GetPriority() // FUNCTION: SHH 0x10c41c50 // FUNCTION: SHH360 0x82bc4d20
{
	return m_nPriority;
}
SA_ERROR StdAudioItem::CreatePossessions() // FUNCTION: SHH 0x10c41c70 // FUNCTION: SHH360 0x82bc4d28
{
	m_bPossessionsCreated = true;
	return SA_ERROR_OK;
}
bool StdAudioItem::PossessionsExist() // FUNCTION: SHH 0x10c41c90 // FUNCTION: SHH360 0x82bc4d40
{
	return m_bPossessionsCreated;
}


#ifndef _XBOX
SA_ERROR StdAudioItem::SetID(int id) // FUNCTION: SHH 0x10c41ae0
{
	if (m_Type != SA_ITEM_CONTEXT)
	{
		if (IsError(m_pContext->Remove(this)))
			STDAUDIO_DEBUG("SetID could not remove previous ID from context");
	}
	m_Id = id;
	if (m_Type != SA_ITEM_CONTEXT)
	{
		if (IsError(m_pContext->Insert(this)))
		{
			STDAUDIO_DEBUG("SetID could not insert new ID into context");
		}
	}
	return SA_ERROR_OK;
}
#else
void StdAudioItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH360 0x82bc9748
{
	int oldId = m_Id; if (f.XML_IsReading() && m_Type != SA_ITEM_CONTEXT) m_pContext->Remove(this);
	if (!f.XML_IsReading()) { TString name(*m_Name); f.XML_Attr("Name", name); m_Name = name.GetBufPtr(); }
	if (m_Name == "None") m_Name = s_EmptyName;
	f.XML_Attr("ID", reinterpret_cast<unsigned int&>(m_Id));
	f.XML_Attr("Priority", reinterpret_cast<unsigned int&>(m_nPriority));
	if (f.XML_IsReading() && m_Type != SA_ITEM_CONTEXT) { StdAudioItem* pItem = LockTurn<StdAudioItem>(m_Id);
		if (!IsError(pItem) && pItem != this) { if (m_Type != pItem->m_Type)
			STDAUDIO_DEBUG(*TString("Object type changed during serialization on item %d", m_Id));
			delete pItem;
		}
		else if (!IsError(pItem))
		{
			pItem->Unlock();
		}
		m_pContext->Insert(this);
	}
}
#endif



















#ifdef _XBOX
void StdAudioItem::DumpToDebug() // FUNCTION: SHH360 0x82bc4e70
{
	STDAUDIO_DEBUG(*TString("id %d, name %s, type %s", m_Id, m_Name != "" ? *m_Name : "None", g_ItemTypeMap[m_Type]));
}
#else
unsigned long StdAudio::StdAudioAdlerChecksum(const char* pData, unsigned int length) // FUNCTION: SHH 0x10c41600
{
	unsigned long a = 1;
	unsigned long b = 0;
	while (length > 0)
	{
		unsigned int n = length > ADLER_BLOCK_LENGTH ? ADLER_BLOCK_LENGTH : length;
		length -= n;
		do { a += *pData++; b += a; } while (--n);
		a %= ADLER_MODULUS;
		b %= ADLER_MODULUS;
	}
	return (b << 16) | a;
}
unsigned int StdAudioItem::CalculateChecksum() // FUNCTION: SHH 0x10c416a0
{
	// The original starts the checksum after its own field and uses the recorded item size.
	return StdAudioAdlerChecksum(reinterpret_cast<const char*>(&m_Lock), m_Size);
}
SA_ERROR StdAudioItem::UpdateChecksum() // FUNCTION: SHH 0x10c416d0
{
	m_Checksum = CalculateChecksum();
	return SA_ERROR_OK;
}
SA_ERROR StdAudioItem::VerifyChecksum() // FUNCTION: SHH 0x10c416f0
{
	if (CalculateChecksum() != m_Checksum)
		return SA_ERROR_CHECKSUM_FAILED;
	return SA_ERROR_OK;
}
void StdAudioItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c41cb0 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	int oldId = m_Id; if (f.XML_IsReading() && m_Type != SA_ITEM_CONTEXT) m_pContext->Remove(this);
	if (!f.XML_IsReading()) { TString name(*m_Name); f.XML_Attr("Name", name); m_Name = name.GetBufPtr(); }
	if (m_Name == "None") m_Name = s_EmptyName;
	f.XML_Attr("ID", reinterpret_cast<unsigned int&>(m_Id));
	// The PC serializer passes both fields through the unsigned integer attribute overload.
	f.XML_Attr("Priority", reinterpret_cast<unsigned int&>(m_nPriority));
	if (f.XML_IsReading() && m_Type != SA_ITEM_CONTEXT) { StdAudioItem* pItem = LockTurn<StdAudioItem>(m_Id);
		if (!IsError(pItem) && pItem != this) { if (m_Type != pItem->m_Type)
			STDAUDIO_DEBUG(*TString("Object type changed during serialization on item %d", m_Id));
			delete pItem;
		}
		else if (!IsError(pItem))
		{
			pItem->Unlock();
		}
		m_pContext->Insert(this);
	}
}





















void StdAudioItem::DumpToDebug() // FUNCTION: SHH 0x10c41f60
{
	STDAUDIO_DEBUG(*TString("id %d, name %s, type %s", m_Id, m_Name != "" ? *m_Name : "None", g_ItemTypeMap[m_Type]));
}
#endif

// FUNCTION: SHH 0x10c42530 ??_GStdAudioItem@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bc7f58
// FUNCTION: SHH 0x10c42570 ??$Lock@UStdAudioGroup@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioGroup@1@H@Z // FUNCTION: SHH360 0x82bc7fa8
// FUNCTION: SHH 0x10c42660 ??$Lock@UStdAudioPossessions@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioPossessions@1@H@Z // FUNCTION: SHH360 0x82bc8080
// FUNCTION: SHH 0x10c42750 ??$Lock@UStdAudioPlug@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioPlug@1@H@Z // FUNCTION: SHH360 0x82bc8158
// FUNCTION: SHH 0x10c42840 ??$Lock@UStdAudioProcess@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioProcess@1@H@Z // FUNCTION: SHH360 0x82bc8230
// FUNCTION: SHH 0x10c42930 ??$Lock@UStdAudioEvent@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioEvent@1@H@Z // FUNCTION: SHH360 0x82bc8308
// FUNCTION: SHH 0x10c42a20 ??$Lock@UStdAudioSample@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioSample@1@H@Z // FUNCTION: SHH360 0x82bc83e0
// FUNCTION: SHH 0x10c42b10 ??$Lock@UStdAudioSamplePlayer@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioSamplePlayer@1@H@Z // FUNCTION: SHH360 0x82bc84b8
// FUNCTION: SHH 0x10c42c00 ??$Lock@UStdAudioStreamPlayer@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioStreamPlayer@1@H@Z // FUNCTION: SHH360 0x82bc8590
// FUNCTION: SHH 0x10c42cf0 ??$Lock@UStdAudioStream@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioStream@1@H@Z // FUNCTION: SHH360 0x82bc8668
// FUNCTION: SHH 0x10c42de0 ??$Lock@UStdAudioPatchFloat@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioPatchFloat@1@H@Z // FUNCTION: SHH360 0x82bc8740
// FUNCTION: SHH 0x10c42ed0 ??$Lock@UStdAudioPatchByte@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioPatchByte@1@H@Z // FUNCTION: SHH360 0x82bc8818
// FUNCTION: SHH 0x10c42fc0 ??$Lock@UStdAudioDecoder@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioDecoder@1@H@Z // FUNCTION: SHH360 0x82bc88f0
// FUNCTION: SHH 0x10c430b0 ??$Lock@UStdAudioSelector@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioSelector@1@H@Z // FUNCTION: SHH360 0x82bc89c8
// FUNCTION: SHH 0x10c431a0 ??$Lock@UStdAudioSource@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioSource@1@H@Z // FUNCTION: SHH360 0x82bc8aa0
// FUNCTION: SHH 0x10c43290 ??$Lock@UStdAudioSpeaker@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioSpeaker@1@H@Z // FUNCTION: SHH360 0x82bc8b78
// FUNCTION: SHH 0x10c43380 ??$Lock@UStdAudioPositioner@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioPositioner@1@H@Z // FUNCTION: SHH360 0x82bc8c50
// FUNCTION: SHH 0x10c43470 ??$Lock@UStdAudioPositionerStripped@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioPositionerStripped@1@H@Z // FUNCTION: SHH360 0x82bc8d28
// FUNCTION: SHH 0x10c43560 ??$Lock@UStdAudioPitchGainStripped@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioPitchGainStripped@1@H@Z // FUNCTION: SHH360 0x82bc8e00
// FUNCTION: SHH 0x10c43650 ??$Lock@UStdAudioTrimmer@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioTrimmer@1@H@Z // FUNCTION: SHH360 0x82bc8ed8
// FUNCTION: SHH 0x10c43740 ??$Lock@UStdAudioCurve@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioCurve@1@H@Z // FUNCTION: SHH360 0x82bc8fb0
// FUNCTION: SHH 0x10c43830 ??$Lock@UStdAudioFunction@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioFunction@1@H@Z // FUNCTION: SHH360 0x82bc9088
// FUNCTION: SHH 0x10c43920 ??$Lock@UStdAudioPitchGain@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioPitchGain@1@H@Z // FUNCTION: SHH360 0x82bc9160
// FUNCTION: SHH 0x10c43a10 ??$Lock@UStdAudioGain@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioGain@1@H@Z // FUNCTION: SHH360 0x82bc9238
// FUNCTION: SHH 0x10c43b00 ??$Lock@UStdAudioTimeline@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioTimeline@1@H@Z // FUNCTION: SHH360 0x82bc9310
// FUNCTION: SHH 0x10c43bf0 ??$Lock@UStdAudioCue@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioCue@1@H@Z // FUNCTION: SHH360 0x82bc93e8
// FUNCTION: SHH 0x10c43ce0 ??$Lock@UStdAudioStateVariableFilter@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioStateVariableFilter@1@H@Z // FUNCTION: SHH360 0x82bc94c0
// FUNCTION: SHH 0x10c43dd0 ??$Lock@UStdAudioReverbFree@StdAudio@@@StdAudioItem@StdAudio@@QAEPAUStdAudioReverbFree@1@H@Z // FUNCTION: SHH360 0x82bc9598
// FUNCTION: SHH 0x10c43ec0 ??$Lock@UStdAudioItem@StdAudio@@@StdAudioItem@StdAudio@@QAEPAU01@H@Z // FUNCTION: SHH360 0x82bc9670
// FUNCTION: SHH 0x10c43fb0 ??$Lock@UStdAudioGroup@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioGroup@1@H@Z // FUNCTION: SHH360 0x82bc4f38
// FUNCTION: SHH 0x10c441f0 ??$Lock@UStdAudioPossessions@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioPossessions@1@H@Z // FUNCTION: SHH360 0x82bc50f0
// FUNCTION: SHH 0x10c44430 ??$Lock@UStdAudioPlug@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioPlug@1@H@Z // FUNCTION: SHH360 0x82bc52a8
// FUNCTION: SHH 0x10c44670 ??$Lock@UStdAudioProcess@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioProcess@1@H@Z // FUNCTION: SHH360 0x82bc5460
// FUNCTION: SHH 0x10c448b0 ??$Lock@UStdAudioEvent@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioEvent@1@H@Z // FUNCTION: SHH360 0x82bc5618
// FUNCTION: SHH 0x10c44af0 ??$Lock@UStdAudioSample@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioSample@1@H@Z // FUNCTION: SHH360 0x82bc57d0
// FUNCTION: SHH 0x10c44d30 ??$Lock@UStdAudioSamplePlayer@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioSamplePlayer@1@H@Z // FUNCTION: SHH360 0x82bc5988
// FUNCTION: SHH 0x10c44f70 ??$Lock@UStdAudioStreamPlayer@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioStreamPlayer@1@H@Z // FUNCTION: SHH360 0x82bc5b40
// FUNCTION: SHH 0x10c451b0 ??$Lock@UStdAudioStream@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioStream@1@H@Z // FUNCTION: SHH360 0x82bc5cf8
// FUNCTION: SHH 0x10c453f0 ??$Lock@UStdAudioPatchFloat@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioPatchFloat@1@H@Z // FUNCTION: SHH360 0x82bc5eb0
// FUNCTION: SHH 0x10c45630 ??$Lock@UStdAudioPatchByte@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioPatchByte@1@H@Z // FUNCTION: SHH360 0x82bc6068
// FUNCTION: SHH 0x10c45870 ??$Lock@UStdAudioDecoder@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioDecoder@1@H@Z // FUNCTION: SHH360 0x82bc6220
// FUNCTION: SHH 0x10c45ab0 ??$Lock@UStdAudioSelector@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioSelector@1@H@Z // FUNCTION: SHH360 0x82bc63d8
// FUNCTION: SHH 0x10c45cf0 ??$Lock@UStdAudioSource@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioSource@1@H@Z // FUNCTION: SHH360 0x82bc6590
// FUNCTION: SHH 0x10c45f30 ??$Lock@UStdAudioSpeaker@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioSpeaker@1@H@Z // FUNCTION: SHH360 0x82bc6748
// FUNCTION: SHH 0x10c46170 ??$Lock@UStdAudioPositioner@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioPositioner@1@H@Z // FUNCTION: SHH360 0x82bc6900
// FUNCTION: SHH 0x10c463b0 ??$Lock@UStdAudioPositionerStripped@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioPositionerStripped@1@H@Z // FUNCTION: SHH360 0x82bc6ab8
// FUNCTION: SHH 0x10c465f0 ??$Lock@UStdAudioPitchGainStripped@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioPitchGainStripped@1@H@Z // FUNCTION: SHH360 0x82bc6c70
// FUNCTION: SHH 0x10c46830 ??$Lock@UStdAudioTrimmer@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioTrimmer@1@H@Z // FUNCTION: SHH360 0x82bc6e28
// FUNCTION: SHH 0x10c46a70 ??$Lock@UStdAudioCurve@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioCurve@1@H@Z // FUNCTION: SHH360 0x82bc6fe0
// FUNCTION: SHH 0x10c46cb0 ??$Lock@UStdAudioFunction@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioFunction@1@H@Z // FUNCTION: SHH360 0x82bc7198
// FUNCTION: SHH 0x10c46ef0 ??$Lock@UStdAudioPitchGain@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioPitchGain@1@H@Z // FUNCTION: SHH360 0x82bc7350
// FUNCTION: SHH 0x10c47130 ??$Lock@UStdAudioGain@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioGain@1@H@Z // FUNCTION: SHH360 0x82bc7508
// FUNCTION: SHH 0x10c47370 ??$Lock@UStdAudioTimeline@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioTimeline@1@H@Z // FUNCTION: SHH360 0x82bc76c0
// FUNCTION: SHH 0x10c475b0 ??$Lock@UStdAudioCue@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioCue@1@H@Z // FUNCTION: SHH360 0x82bc7878
// FUNCTION: SHH 0x10c477f0 ??$Lock@UStdAudioStateVariableFilter@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioStateVariableFilter@1@H@Z // FUNCTION: SHH360 0x82bc7a30
// FUNCTION: SHH 0x10c47a30 ??$Lock@UStdAudioReverbFree@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioReverbFree@1@H@Z // FUNCTION: SHH360 0x82bc7be8
// FUNCTION: SHH 0x10c47c70 ??$Lock@UStdAudioItem@StdAudio@@@StdAudioContext@StdAudio@@QAEPAUStdAudioItem@1@H@Z // FUNCTION: SHH360 0x82bc7da0

template StdAudioGroup* StdAudioItem::Lock<StdAudioGroup>(int);
template StdAudioPossessions* StdAudioItem::Lock<StdAudioPossessions>(int);
template StdAudioPlug* StdAudioItem::Lock<StdAudioPlug>(int);
template StdAudioProcess* StdAudioItem::Lock<StdAudioProcess>(int);
template StdAudioEvent* StdAudioItem::Lock<StdAudioEvent>(int);
template StdAudioSample* StdAudioItem::Lock<StdAudioSample>(int);
template StdAudioSamplePlayer* StdAudioItem::Lock<StdAudioSamplePlayer>(int);
template StdAudioStreamPlayer* StdAudioItem::Lock<StdAudioStreamPlayer>(int);
template StdAudioStream* StdAudioItem::Lock<StdAudioStream>(int);
template StdAudioPatchFloat* StdAudioItem::Lock<StdAudioPatchFloat>(int);
template StdAudioPatchByte* StdAudioItem::Lock<StdAudioPatchByte>(int);
template StdAudioDecoder* StdAudioItem::Lock<StdAudioDecoder>(int);
template StdAudioSelector* StdAudioItem::Lock<StdAudioSelector>(int);
template StdAudioSource* StdAudioItem::Lock<StdAudioSource>(int);
template StdAudioSpeaker* StdAudioItem::Lock<StdAudioSpeaker>(int);
template StdAudioPositioner* StdAudioItem::Lock<StdAudioPositioner>(int);
template StdAudioPositionerStripped* StdAudioItem::Lock<StdAudioPositionerStripped>(int);
template StdAudioPitchGainStripped* StdAudioItem::Lock<StdAudioPitchGainStripped>(int);
template StdAudioTrimmer* StdAudioItem::Lock<StdAudioTrimmer>(int);
template StdAudioCurve* StdAudioItem::Lock<StdAudioCurve>(int);
template StdAudioFunction* StdAudioItem::Lock<StdAudioFunction>(int);
template StdAudioPitchGain* StdAudioItem::Lock<StdAudioPitchGain>(int);
template StdAudioGain* StdAudioItem::Lock<StdAudioGain>(int);
template StdAudioTimeline* StdAudioItem::Lock<StdAudioTimeline>(int);
template StdAudioCue* StdAudioItem::Lock<StdAudioCue>(int);
template StdAudioStateVariableFilter* StdAudioItem::Lock<StdAudioStateVariableFilter>(int);
template StdAudioReverbFree* StdAudioItem::Lock<StdAudioReverbFree>(int);
template StdAudioItem* StdAudioItem::Lock<StdAudioItem>(int);

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82bc4d50 ?Length@?$THashMulti@PAUStdAudioItem@StdAudio@@@@QBAIXZ

// FUNCTION: SHH360 0x8319aa18 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319aa58 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319aa98 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319aad8 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319ab18 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1018 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1028 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1038 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1048 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
