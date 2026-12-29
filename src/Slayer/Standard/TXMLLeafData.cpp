// TXMLLeafData.cpp -- initialize XML names.
#include "TXMLLeafData.h"














TXMLLeafData::TXMLLeafData(const char* qName) // FUNCTION: SHH 0x10cb1dd0 // FUNCTION: SHH360 0x827dc5d0
	: m_qualifiedName(qName)
{
}




TXMLLeafData::TXMLLeafData(const char* uri, const char* localName, const char* qName) // FUNCTION: SHH 0x10cb1df0 // FUNCTION: SHH360 0x827dc5d8
	: m_namespaceURI(uri), m_localName(localName), m_qualifiedName(qName)
{
}
