#include "StdGlobalLocalizedText.h"
#include "../Standard/StdAssert.h"
#include "../Standard/StdMemory.h"
#include "../Standard/StdMem_Track.h"

namespace localization
{
const unsigned short g_EmptyUnicodeString[1] = { 0 };
enum { HUGE_BUFFER_SIZE = 4096 };
static unsigned short s_buffer[HUGE_BUFFER_SIZE];
namespace { TString Unicode2ASCII(const unsigned short* value, int length) // FUNCTION: SHH 0x10efb6f0
{
	ASSERT(length<1024);
	char buffer[1024];
	for (int i = 0; i != length; i++)
		buffer[i] = static_cast<char>(value[i]);
	buffer[length] = '\0';
	return TString(buffer);
}
}
}

localization::TText::TText(unsigned short* value) // FUNCTION: SHH 0x10efb7b0 // FUNCTION: SHH360 0x82a05aa8
	: m_Value(value), m_ValuePersistent(0)
{
}

TString localization::TText::ASCIIString() const // FUNCTION: SHH 0x10efb7f0 // FUNCTION: SHH360 0x82a05b00
{
	if (m_Value)
		return Unicode2ASCII(m_Value + 1, Length());
	else
		return TString();
}


void localization::TText::OnHeapSwitch() // FUNCTION: SHH 0x10efb870 // FUNCTION: SHH360 0x82a05b50
{
	m_ValuePersistent = m_Value;
}

void localization::TText::OnHeapReset() // FUNCTION: SHH 0x10efb890 // FUNCTION: SHH360 0x82a05b60
{
	if (!Mem_DataIsInGlobalHeap(m_Value))
	{
		delete[] m_Value;
		if (m_Value == m_ValuePersistent)
			m_ValuePersistent = 0;

		m_Value = m_ValuePersistent;
	}
}
































































void localization::TTextModified::Clear() // FUNCTION: SHH 0x10efb8f0 // FUNCTION: SHH360 0x82a05bc8
{
	if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(m_Value))
	{
		delete[] m_Value;
		if (m_Value == m_ValuePersistent)
			m_ValuePersistent = 0;
	}
	m_Value = 0;
}

localization::TTextModified::TTextModified(const unsigned short* value, int length) // FUNCTION: SHH 0x10efb960 // FUNCTION: SHH360 0x82a06320
{
	SetValue(value, length);
}

localization::TTextModified::TTextModified(const localization::TText& copy) // FUNCTION: SHH 0x10efb9e0 // FUNCTION: SHH360 0x82a06370
{
	SetValue(copy.UnicodeString(), copy.Length());
}

void localization::TTextModified::SetValue(const unsigned short* value, int length) // FUNCTION: SHH 0x10efbaa0 // FUNCTION: SHH360 0x82a05c58
{
	if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(m_Value))
	{
		delete[] m_Value;
		if (m_Value == m_ValuePersistent)
			m_ValuePersistent = 0;
	}

	m_Value = new unsigned short[length + 2];
	MemCpy(m_Value + 1, value, length * sizeof(unsigned short));
	m_Value[0] = length;
	m_Value[length + 1] = 0;
}
localization::TTextModified::~TTextModified() // FUNCTION: SHH 0x10efbb80 // FUNCTION: SHH360 0x82a05d20
{
	if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(m_Value))
	{
		delete[] m_Value;
		if (m_Value == m_ValuePersistent)
			m_ValuePersistent = 0;
	}
}





void localization::TTextModified::ReplaceCharacterWithString(char characterToReplace, const TString& stringToInsert) // FUNCTION: SHH 0x10efbc30 // FUNCTION: SHH360 0x82a063f0
{
	ReplaceCharacterWithString(characterToReplace, *stringToInsert);
}






































void localization::TTextModified::ReplaceCharacterWithString(char characterToReplace, const char* stringToInsert) // FUNCTION: SHH 0x10efbc60 // STUB: SHH360 0x82a05db0
{
	if (IsEmpty())
		return;
	int pos = 0;
	for (const unsigned short* p = UnicodeString(); *p; p++)
	{
		if (*p == characterToReplace)
		{
			for (const char* replacement = stringToInsert; *replacement; replacement++)
			{
				s_buffer[pos++] = *replacement;

				ASSERT(pos < HUGE_BUFFER_SIZE);
			}
		}
		else
		{
			s_buffer[pos++] = *p;
			ASSERT(pos < HUGE_BUFFER_SIZE);
		}
	}
	SetValue(s_buffer, pos);
}

void localization::TTextModified::AppendText(const localization::TText& textToAppend) // FUNCTION: SHH 0x10efbdc0 // STUB: SHH360 0x82a05ee8
{
	int pos = 0;
	if (!IsEmpty())
	{
		for (const unsigned short* p = UnicodeString(); *p; p++)
		{
			s_buffer[pos++] = *p;

			ASSERT(pos < HUGE_BUFFER_SIZE);
		}
	}
	for (const unsigned short* suffix = textToAppend.UnicodeString(); *suffix; suffix++)
	{
		s_buffer[pos++] = *suffix;
		ASSERT(pos < HUGE_BUFFER_SIZE);
	}
	SetValue(s_buffer, pos);
}

void localization::TTextModified::AppendText(const char* textToAppend) // FUNCTION: SHH 0x10efbf20 // STUB: SHH360 0x82a06018
{
	int pos = 0;
	if (!IsEmpty())
	{
		for (const unsigned short* p = UnicodeString(); *p; p++)
		{
			s_buffer[pos++] = *p;

			ASSERT(pos < HUGE_BUFFER_SIZE);
		}
	}
	for (const char* suffix = textToAppend; *suffix; suffix++)
	{
		s_buffer[pos++] = *suffix;
		ASSERT(pos < HUGE_BUFFER_SIZE);
	}
	SetValue(s_buffer, pos);
}


void localization::TTextModified::Remove(int startIndex, int numCharacters) // FUNCTION: SHH 0x10efc070 // STUB: SHH360 0x82a06138
{
	ASSERT(startIndex >= 0 && startIndex + numCharacters < Length() && !IsEmpty());

	int pos = 0;
	const unsigned short* value = UnicodeString();
	if (startIndex > 0)
	{
		MemCpy(s_buffer, UnicodeString(), startIndex);
		pos = startIndex;
	}
	for (value += startIndex + numCharacters; *value; value++)
	{
		s_buffer[pos] = *value;
		pos++;
	}
	SetValue(s_buffer, pos);
}

void localization::TTextModified::Trim(int lastChar) // FUNCTION: SHH 0x10efc1c0 // STUB: SHH360 0x82a06258
{
	ASSERT(lastChar >= 0 && lastChar <= Length() && !IsEmpty());

	MemCpy(s_buffer, UnicodeString(), lastChar);
	SetValue(s_buffer, lastChar);
}
// FUNCTION: SHH360 0x82a05a08 ?Unicode2ASCII@?A0x55c2ce8e@localization@@YA?AUTString@@PBGH@Z
