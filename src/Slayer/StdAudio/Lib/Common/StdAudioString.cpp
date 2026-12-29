#include "../../StdAudioString.h"
#include "../../StdAudioFilter.h"
namespace
{
// Inferred name for the empty string stored in this unit.
const char emptyString[] = "";
}




















StdAudio::StdAudioString::StdAudioString() // FUNCTION: SHH 0x10c62510 // FUNCTION: SHH360 0x82bda4f8
{
	m_pString = emptyString;
}

StdAudio::StdAudioString::StdAudioString(const StdAudio::StdAudioString& s) // FUNCTION: SHH 0x10c62530 // FUNCTION: SHH360 0x82bda538
{
	m_pString = s.m_pString;
}

StdAudio::StdAudioString::StdAudioString(const char* pString) // FUNCTION: SHH 0x10c62560 // FUNCTION: SHH360 0x82bda580
{
	m_pString = pString;
}

StdAudio::StdAudioString::~StdAudioString() // FUNCTION: SHH 0x10c62580 // FUNCTION: SHH360 0x82bda5c0
{

}

const StdAudio::StdAudioString& StdAudio::StdAudioString::operator=(const StdAudio::StdAudioString& s) // FUNCTION: SHH 0x10c625a0 // FUNCTION: SHH360 0x82bda5c8
{
	m_pString = s.m_pString;
	return *this;
}

const StdAudio::StdAudioString& StdAudio::StdAudioString::operator=(const char* pString) // FUNCTION: SHH 0x10c625c0 // FUNCTION: SHH360 0x82bda5d8
{
	m_pString = pString;
	return *this;
}

const StdAudio::StdAudioString& StdAudio::StdAudioString::Set(const StdAudio::StdAudioString& s) // FUNCTION: SHH 0x10c625e0 // FUNCTION: SHH360 0x82bda5e0
{
	m_pString = s.m_pString;
	return *this;
}

const StdAudio::StdAudioString& StdAudio::StdAudioString::Set(const char* pString) // FUNCTION: SHH 0x10c62600 // FUNCTION: SHH360 0x82bda5f0
{
	m_pString = pString;
	return *this;
}

bool StdAudio::StdAudioString::operator==(const char* pString) const // FUNCTION: SHH 0x10c62620 // FUNCTION: SHH360 0x82bda5f8
{
	const char* p = m_pString;

	while (*p == *pString++)
	{
		if (!*p++)
		{
			return true;
		}
	}

	return false;
}

bool StdAudio::StdAudioString::operator==(const StdAudio::StdAudioString& s) const // FUNCTION: SHH 0x10c62670 // FUNCTION: SHH360 0x82bda650
{
	return *this == s.m_pString;
}

bool StdAudio::StdAudioString::operator!=(const StdAudio::StdAudioString& s) const // FUNCTION: SHH 0x10c62690 // FUNCTION: SHH360 0x82bda658
{
	return !(*this == s.m_pString);
}

bool StdAudio::StdAudioString::operator!=(const char* pString) const // FUNCTION: SHH 0x10c626c0 // FUNCTION: SHH360 0x82bda688
{
	return !(*this == pString);
}

unsigned int StdAudio::StdAudioString::GetHash() const // FUNCTION: SHH 0x10c626f0 // FUNCTION: SHH360 0x82bda6b8
{

	unsigned int hash = 0;
	const char* p = m_pString;
	int c;
	while ((c = *p++) != 0)
	{
		hash = c + (hash << 6) + (hash << 16) - hash;
	}
	return hash;
}
int StdAudio::StdAudioString::Compare(const StdAudioString& s) const // FUNCTION: SHH 0x10c62750 // FUNCTION: SHH360 0x82bda6f8
{


	const char* p = m_pString;
	const char* other = s.m_pString;
	while (*p == *other++)
	{
		if (!*p++)
		{
			return 0;
		}
	}

	return static_cast<unsigned char>(*p) - static_cast<unsigned char>(other[-1]);
}
unsigned int StdAudio::StdAudioString::Length() const // FUNCTION: SHH 0x10c627b0 // FUNCTION: SHH360 0x82bda758
{

	unsigned int length = 0;
	const char* p = m_pString;
	// BUG: the PC build walks the string without incrementing the length.
	while (*p++)
	{
	}
	return length;
}
bool StdAudio::StdAudioString::IsEmpty() const // FUNCTION: SHH 0x10c627f0 // FUNCTION: SHH360 0x82bda778
{
	if (!m_pString || !*m_pString)
	{
		return true;
	}
	return false;
}

// FUNCTION: SHH360 0x8319db40 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319db90 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319dbe0 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319dc30 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319dc80 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1768 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1778 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1788 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1798 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
